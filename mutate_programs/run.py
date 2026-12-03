import argparse
import csv
import hashlib
import json
import os
from pathlib import Path

from .config import (
    SOURCE_DIRS,
    OUTPUT_DIR,
    METADATA_DIR,
    KEY_PATH,
    CSV_HEADER,
    MODEL,
)

from .node import mutation_agent


PENDING_DIR = METADATA_DIR / "pending"
FAILED_DIR = METADATA_DIR / "failed"
APPROVED_DIR = METADATA_DIR / "approved"


def atomic_write(path, content):
    path = Path(path)

    temporary = path.with_name(path.name + ".tmp")

    temporary.write_text(content)

    os.replace(temporary, path)


def initialize():
    for directory in (
        OUTPUT_DIR,
        METADATA_DIR,
        PENDING_DIR,
        FAILED_DIR,
        APPROVED_DIR,
    ):
        directory.mkdir(parents=True, exist_ok=True)

    if not KEY_PATH.exists():
        with KEY_PATH.open("w", newline="") as f:
            csv.writer(f).writerow(CSV_HEADER)


def read_seeds(dataset):

    directory = SOURCE_DIRS[dataset]
    key_path = directory / "key.csv"

    if not key_path.is_file():
        raise FileNotFoundError(
            f"Missing dataset key: {key_path}"
        )

    with key_path.open(
        newline="", encoding="utf-8-sig"
    ) as f:

        reader = csv.DictReader(f)

        headers = set(reader.fieldnames or [])

        if dataset == "dataracebench":

            required = {"File", "Label"}

        elif dataset == "drd_programs":

            required = {"file", "label", "Model"}

        else:

            raise ValueError(
                f"Unsupported dataset: {dataset}"
            )

        if not required.issubset(headers):
            raise ValueError(
                f"Unsupported CSV schema: {key_path}\n"
                f"Expected: {required}\n"
                f"Found: {headers}"
            )

        for row in reader:

            if dataset == "dataracebench":

                filename = (row.get("File") or "").strip()

                label = (
                    row.get("Label") or ""
                ).strip().lower()

                model = "OpenMP"

                program = Path(filename).stem

                benchmark = "DataRaceBench"

                gpu_offload = (
                    row.get("GPU offload (target/teams)") or ""
                ).strip().lower()

                original_metadata = {
                    "race_location": row.get("Race location", ""),
                    "race_pair": row.get(
                        "Race pair (as written in DataRaceBench)", ""
                    ),
                    "category": row.get("Category (P-label)", ""),
                    "description": row.get(
                        "Description (DataRaceBench)", ""
                    ),
                    "gpu_offload": gpu_offload,
                }

            else:

                filename = (row.get("file") or "").strip()

                label = (
                    row.get("label") or ""
                ).strip().lower()

                model = (row.get("Model") or "").strip()

                program = (
                    row.get("program") or Path(filename).stem
                )

                benchmark = (
                    row.get("benchmark") or "DRD"
                )

                gpu_offload = ""

                original_metadata = {
                    "race_lines": row.get("race_lines", ""),
                    "race_kind": row.get("race_kind", ""),
                    "mutation_description": row.get("", ""),
                    "variable": row.get("variable", ""),
                }

            if not filename:
                continue

            label = label.replace("_", " ").replace("-", " ")
            label = " ".join(label.split())

            if label not in {"race", "no race"}:

                print(
                    f"[SKIPPED] {dataset}/{filename}: "
                    f"Unsupported label '{label}'"
                )

                continue

            model_mapping = {
                "openmp": "OpenMP",
                "pthreads": "Pthreads",
                "pthread": "Pthreads",
            }

            model = model_mapping.get(model.lower())

            if model is None:

                print(
                    f"[SKIPPED] {dataset}/{filename}: "
                    "Unsupported concurrency model"
                )

                continue

            path = (directory / filename).resolve()

            if not path.is_relative_to(directory.resolve()):

                print(f"[SKIPPED] Invalid path: {filename}")

                continue

            if not path.is_file():

                print(f"[MISSING] {path}")

                continue

            if path.suffix.lower() not in {
                ".c", ".cpp", ".cc", ".cxx"
            }:

                print(f"[SKIPPED] Unsupported file: {filename}")

                continue

            yield {
                "dataset": dataset,
                "path": path,
                "label": label,
                "model": model,
                "program": program,
                "benchmark": benchmark,
                "gpu_offload": gpu_offload,
                "original_metadata": original_metadata,
            }


def mutation_id(seed, level, mode, variant):

    source_hash = hashlib.sha256(
        seed["path"].read_bytes()
    ).hexdigest()

    identity = (
        f"{seed['dataset']}|"
        f"{seed['path'].name}|"
        f"{source_hash}|"
        f"{level}|{mode}|{variant}|{MODEL}"
    )

    return hashlib.sha256(
        identity.encode()
    ).hexdigest()[:20]


def existing_hashes():

    hashes = set()

    for path in OUTPUT_DIR.iterdir():
        if path.suffix in {".c", ".cpp", ".cc", ".cxx"}:

            hashes.add(
                hashlib.sha256(
                    path.read_bytes()
                ).hexdigest()
            )

    for path in PENDING_DIR.glob("*.json"):
        data = json.loads(path.read_text())

        if data.get("mutated_sha256"):
            hashes.add(data["mutated_sha256"])

    return hashes


def save_result(seed, result, identifier):

    result.update({
        "mutation_id": identifier,
        "parent_dataset": seed["dataset"],
        "parent_file": seed["path"].name,
        "parent_label": seed["label"],
        "concurrency_model": seed["model"],
        "program": seed["program"],
        "benchmark": seed["benchmark"],
    })

    directory = (
        PENDING_DIR
        if result["status"] == "COMPILED_PENDING_REVIEW"
        else FAILED_DIR
    )

    destination = directory / f"{identifier}.json"

    atomic_write(
        destination,
        json.dumps(result, indent=2),
    )


def main():

    parser = argparse.ArgumentParser()

    parser.add_argument(
        "--dataset",
        choices=["all", "dataracebench", "drd_programs"],
        default="all",
    )

    parser.add_argument(
        "--model",
        choices=["all", "OpenMP", "Pthreads"],
        default="all",
    )

    parser.add_argument(
        "--levels",
        nargs="+",
        type=int,
        choices=range(1, 6),
        default=[1, 2, 3, 4, 5],
    )

    parser.add_argument(
        "--mode",
        choices=[
            "race-injection",
            "race-preserving",
            "safe-preserving",
        ],
        default="race-injection",
    )

    parser.add_argument(
        "--variants",
        type=int,
        default=1,
    )

    parser.add_argument(
        "--limit",
        type=int,
        default=None,
    )

    parser.add_argument(
        "--seed",
        type=str,
        default=None,
    )

    parser.add_argument(
        "--retry-failed",
        action="store_true",
    )

    parser.add_argument(
        "--dry-run",
        action="store_true",
    )

    args = parser.parse_args()

    if args.variants < 1:
        parser.error("--variants must be positive")

    if args.limit is not None and args.limit < 1:
        parser.error("--limit must be positive")

    initialize()

    hashes = existing_hashes()

    datasets = (
        list(SOURCE_DIRS)
        if args.dataset == "all"
        else [args.dataset]
    )

    attempted = 0
    accepted = 0

    for dataset in datasets:

        for seed in read_seeds(dataset):

            if args.seed and seed["path"].name != args.seed:
                continue

            if (
                args.model != "all"
                and seed["model"].lower() != args.model.lower()
            ):
                continue

            required_label = (
                "race"
                if args.mode == "race-preserving"
                else "no race"
            )

            if seed["label"] != required_label:
                continue

            for level in args.levels:

                for variant in range(args.variants):

                    identifier = mutation_id(
                        seed, level, args.mode, variant
                    )

                    if (
                        (PENDING_DIR / f"{identifier}.json").exists()
                        or (APPROVED_DIR / f"{identifier}.json").exists()
                    ):
                        continue

                    if (
                        not args.retry_failed
                        and (FAILED_DIR / f"{identifier}.json").exists()
                    ):
                        continue

                    if args.limit is not None and attempted >= args.limit:
                        print(
                            f"Attempted: {attempted}, "
                            f"Pending review: {accepted}"
                        )
                        return

                    attempted += 1

                    print(
                        f"[{attempted}] {dataset}/"
                        f"{seed['path'].name} "
                        f"L{level} V{variant + 1}"
                    )

                    if args.dry_run:
                        continue

                    result = mutation_agent(
                        source_path=seed["path"],
                        original_label=seed["label"],
                        concurrency_model=seed["model"],
                        level=level,
                        mode=args.mode,
                        variant=variant,
                    )

                    if result["status"] == "COMPILED_PENDING_REVIEW":

                        digest = result["mutated_sha256"]

                        if digest in hashes:
                            result["status"] = "DUPLICATE"
                        else:
                            hashes.add(digest)
                            accepted += 1

                    save_result(seed, result, identifier)

                    print(f"  -> {result['status']}")

    print(
        f"Attempted: {attempted}, "
        f"Pending review: {accepted}"
    )


if __name__ == "__main__":
    main()
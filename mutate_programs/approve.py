import argparse
import csv
import json

from pathlib import Path

from .config import (
    OUTPUT_DIR,
    KEY_PATH,
    CSV_HEADER,
)

from .run import (
    PENDING_DIR,
    APPROVED_DIR,
    initialize,
    atomic_write,
)


def next_filename(extension):

    existing = [
        int(path.stem[1:])
        for path in OUTPUT_DIR.iterdir()
        if path.stem.startswith("M")
        and path.stem[1:].isdigit()
    ]

    number = max(existing, default=0) + 1

    return f"M{number:06d}{extension}"


def main():

    parser = argparse.ArgumentParser()

    parser.add_argument("mutation_id")

    parser.add_argument(
        "--label",
        required=True,
        choices=["race", "no race"],
    )

    parser.add_argument(
        "--lines",
        nargs="*",
        type=int,
        default=[],
    )

    parser.add_argument(
        "--variables",
        default="",
    )

    parser.add_argument(
        "--kind",
        default="",
    )

    parser.add_argument(
        "--evidence",
        required=True,
    )

    args = parser.parse_args()

    initialize()

    path = PENDING_DIR / f"{args.mutation_id}.json"

    if not path.exists():
        raise FileNotFoundError(path)

    data = json.loads(path.read_text())

    source = data["source"]

    if args.label == "race":
        if not args.lines or not args.variables or not args.kind:
            parser.error(
                "Race approval requires lines, variables and kind."
            )

        if any(
            line < 1 or line > len(source.splitlines())
            for line in args.lines
        ):
            parser.error("Race line outside source.")

    elif args.lines or args.variables or args.kind:
        parser.error("No-race approval requires empty race metadata.")

    extension = Path(data["parent_file"]).suffix

    filename = next_filename(extension)

    race_lines = ", ".join(
        f"{filename}:{line}"
        for line in sorted(set(args.lines))
    )

    row = [
        filename,
        args.label,
        data["concurrency_model"],
        race_lines,
        args.kind,
        data["description"],
        args.variables,
        data["program"],
        data["benchmark"],
    ]

    destination = OUTPUT_DIR / filename

    atomic_write(destination, source)

    with KEY_PATH.open("a", newline="") as f:
        csv.writer(f).writerow(row)

    data["final_file"] = filename
    data["final_label"] = args.label
    data["final_race_lines"] = args.lines
    data["final_variables"] = args.variables
    data["final_race_kind"] = args.kind
    data["approval_evidence"] = args.evidence
    data["status"] = "APPROVED"

    atomic_write(
        APPROVED_DIR / path.name,
        json.dumps(data, indent=2),
    )

    path.unlink()

    print(f"Published {filename}")


if __name__ == "__main__":
    main()
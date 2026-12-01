"""Read-only audit of directory and ZIP run artifacts; no best-result picking."""
from __future__ import annotations

import json
import re
import zipfile
from collections import Counter
from pathlib import Path

CONCLUSIVE = {"RACE", "NO_RACE"}


def audit_runs(root: str | Path, programs_root: str | Path) -> dict:
    root, programs_root = Path(root).resolve(), Path(programs_root).resolve()
    records, problems, inventory, seen_records = [], [], [], set()

    def ingest(text, location):
        for lineno, line in enumerate(text.splitlines(), 1):
            if not line.strip():
                continue
            try:
                result = json.loads(line)
                if not {"program_id", "final_verdict", "timestamp_utc"} <= result.keys():
                    continue
            except (ValueError, TypeError) as exc:
                problems.append(f"{location}:{lineno}: {exc}")
                continue
            # result.json duplicates results.jsonl. Preserve the first (direct
            # disk is preferred to ZIP), while counting each actual run once.
            identity = (result.get("experiment_id"), result["program_id"], result["timestamp_utc"])
            if identity in seen_records:
                continue
            seen_records.add(identity)
            records.append((result, location))

    # Visit all files, including artifacts of interrupted runs without results.
    # Read logs once to retain searchable diagnostic counts and provenance.
    log_signatures = Counter()
    diagnostic_re = re.compile(
        r"context.?length|token.{0,25}(?:limit|exceed)|MemoryError|out of memory|"
        r"RESOURCE_EXHAUSTED|COMPILE_FAILED|Segmentation fault", re.I)
    for path in sorted(root.rglob("*")):
        if not path.is_file() or ".source_index" in path.parts:
            continue
        rel = str(path.relative_to(root))
        inventory.append(rel)
        if path.name == "results.jsonl" or path.name == "result.json":
            text = path.read_text(errors="replace")
            try:
                ingest(text if path.suffix == ".jsonl" else json.dumps(json.loads(text)), str(path))
            except ValueError as exc:
                problems.append(f"{path}: {exc}")
        elif path.suffix in {".log", ".txt"}:
            for match in diagnostic_re.finditer(path.read_text(errors="replace")):
                log_signatures[match.group(0).lower()] += 1
    for path in sorted(root.rglob("*.zip")):
        try:
            with zipfile.ZipFile(path) as archive:
                for info in archive.infolist():
                    name = info.filename
                    if name.startswith("__MACOSX/") or info.is_dir():
                        continue
                    inventory.append(f"{path.relative_to(root)}!{name}")
                    if info.file_size > 100_000_000:
                        problems.append(f"Skipped oversized archive member: {path}!{name}")
                        continue
                    if name.endswith(("results.jsonl", "/result.json")):
                        text = archive.read(info).decode(errors="replace")
                        ingest(text if name.endswith(".jsonl") else json.dumps(json.loads(text)),
                               f"{path}!{name}")
                    elif name.endswith((".log", ".txt")):
                        for match in diagnostic_re.finditer(archive.read(info).decode(errors="replace")):
                            log_signatures[match.group(0).lower()] += 1
        except (ValueError, zipfile.BadZipFile) as exc:
            problems.append(f"{path}: {exc}")

    latest = {}
    for result, location in records:
        # Never combine oracle-guided results with blind measurements.
        key = (result.get("evaluation_mode"), result["program_id"])
        if key not in latest or result["timestamp_utc"] > latest[key][0]["timestamp_utc"]:
            latest[key] = (result, location)
    rows, manifest = [], []
    for (mode, pid), (result, location) in sorted(latest.items()):
        attempts = result.get("attempts", [])
        last = attempts[-1] if attempts else {}
        diagnostics = ((last.get("compile_result") or {}).get("stderr", "")
                       or (last.get("detector_result") or {}).get("error_reason", "")
                       or "\n".join((last.get("validation_report") or {}).get("all_errors", [])))
        candidates = [p for p in programs_root.rglob(pid + ".*") if p.suffix in {".c", ".cpp", ".cc", ".cxx"}]
        source = candidates[0] if len(candidates) == 1 else None
        if "PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP" in diagnostics:
            cause = "platform_compatibility"
        elif re.search(r"unexpected OpenMP clause|unexpected 'enter' clause", diagnostics):
            cause = "unsupported_openmp"
        elif result["final_verdict"] == "VALIDATION_ERROR":
            cause = "instrumentation_validation"
        elif "signal 11" in diagnostics:
            cause = "segfault_requires_replay"
        else:
            cause = result["final_verdict"].lower()
        row = dict(program_id=pid, mode=mode, verdict=result["final_verdict"],
                   cause=cause, provenance=location, timestamp=result["timestamp_utc"],
                   source_path=str(source) if source else None,
                   source_bytes=source.stat().st_size if source else None,
                   diagnostics=diagnostics[:12000])
        rows.append(row)
        if mode == "blind_evaluation" and result["final_verdict"] not in CONCLUSIVE and source:
            gt = result.get("ground_truth") or {}
            manifest.append({"program_id": pid, "source_path": str(source), **{
                k: gt[k] for k in ("expected_verdict", "expected_phase", "expected_lines",
                                  "race_location_text", "what_changed", "benchmark_suite") if k in gt},
                "tags": ["recovery", f"previous:{result['final_verdict']}"]})
    observed = {pid for mode,pid in latest if mode == "blind_evaluation"}
    missing = [dict(program_id=p.stem,source_path=str(p),source_bytes=p.stat().st_size,
                    cause="missing_result") for p in sorted(programs_root.rglob("*"))
               if p.suffix in {".c", ".cpp", ".cc", ".cxx"} and p.stem not in observed]
    return dict(records=len(records), inventory=inventory, problems=problems, missing_results=missing,
                log_signatures=dict(log_signatures), programs=rows,
                verdict_counts=dict(Counter(f"{r['mode']}:{r['verdict']}" for r in rows)),
                retry_manifest={"manifest_id": "selective_recovery", "programs": manifest})


def write_audit(report: dict, output: str | Path):
    output = Path(output)
    output.mkdir(parents=True, exist_ok=True)
    (output / "audit.json").write_text(json.dumps(report, indent=2))
    (output / "retry_manifest.json").write_text(json.dumps(report["retry_manifest"], indent=2))
    lines = ["# Run failure audit", "", f"Distinct run results: {report['records']}",
             f"Files/archive members inspected: {len(report['inventory'])}", "",
             "Latest result is selected by timestamp within each evaluation mode; no best-verdict selection.",
             "", "| Program | Mode | Verdict | Cause | Source bytes |", "|---|---|---|---|---:|"]
    for r in report["programs"]:
        if r["verdict"] not in CONCLUSIVE:
            lines.append(f"| {r['program_id']} | {r['mode']} | {r['verdict']} | {r['cause']} | {r['source_bytes']} |")
    lines.extend(["", "Retry manifest contains only inconclusive blind results with an unambiguous local source.",
                  "Original runs remain unchanged. Source/semantic validation and fresh execution are required",
                  "before updating any result. These repairs do not establish superiority over Archer."])
    lines.extend(["", "Programs with no completed result: " + ", ".join(r["program_id"] for r in report.get("missing_results",[]))])
    (output / "AUDIT.md").write_text("\n".join(lines) + "\n")

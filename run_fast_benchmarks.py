#!/usr/bin/env python3
"""Fresh LLM evaluation with wall-clock accounting and an overall time limit.

This does not guarantee conclusive results or completion of every selected case.
No saved results/instrumentation are reused. P138 remains explicitly excluded.
"""
from __future__ import annotations

import argparse
import json
import math
import os
from pathlib import Path
import signal
import subprocess
import sys
import time
from datetime import datetime, timezone
from zoneinfo import ZoneInfo

ROOT = Path(__file__).resolve().parent


def positive_float(value):
    number = float(value)
    if not math.isfinite(number) or number <= 0:
        raise argparse.ArgumentTypeError("must be finite and positive")
    return number


def positive_int(value):
    number = int(value)
    if number <= 0:
        raise argparse.ArgumentTypeError("must be positive")
    return number


def timed_run(command, *, cwd, seconds, report=None, started=None):
    """Interrupt the runner early enough for its existing worker cleanup.

    SIGINT reaches only the parent. Its parallel worker manager then requests
    graceful worker termination and cleans up owned native subprocesses.
    A process-group kill is a last resort if that cleanup does not finish.
    """
    started = time.monotonic() if started is None else started
    deadline = started + seconds
    reserve = min(15.0, seconds / 4)
    reason = "finished"
    forced = False
    process = subprocess.Popen(command, cwd=cwd, start_new_session=True)
    try:
        while process.poll() is None:
            remaining = deadline - reserve - time.monotonic()
            if remaining <= 0:
                reason = "deadline"
                break
            try:
                process.wait(timeout=min(30, remaining))
            except subprocess.TimeoutExpired:
                if report:
                    report(time.monotonic() - started)
    except KeyboardInterrupt:
        reason = "interrupted"
    finally:
        if process.poll() is None:
            process.send_signal(signal.SIGINT)
            try:
                process.wait(timeout=max(0.01, min(reserve, deadline - time.monotonic())))
            except (subprocess.TimeoutExpired, KeyboardInterrupt):
                forced = True
                try:
                    os.killpg(process.pid, signal.SIGKILL)
                except ProcessLookupError:
                    pass
                process.wait()
    return dict(stop_reason=reason, runner_exit_code=process.returncode,
                forced_termination=forced, elapsed_sec=round(time.monotonic() - started, 3))


def completion_summary(directory, selected):
    rows = {}
    path = directory / "results.jsonl"
    if path.exists():
        for line in path.read_text().splitlines():
            try:
                row = json.loads(line)
                if row["program_id"] in selected:
                    rows[row["program_id"]] = row
            except (ValueError, KeyError):
                continue  # A forced interruption may leave an incomplete last line.
    conclusive = sum(row.get("final_verdict") in {"RACE", "NO_RACE"} for row in rows.values())
    missing = sorted(set(selected) - rows.keys(), key=lambda pid: int(pid[1:]))
    return dict(selected=len(selected), completed=len(rows), conclusive=conclusive,
                inconclusive=len(rows) - conclusive, unfinished_program_ids=missing,
                all_selected_completed=not missing)


def main(argv=None):
    started = time.monotonic()
    started_utc = datetime.now(timezone.utc).isoformat()
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--experiment-id", default="drd_434_fast45_fresh_" +
                        datetime.now(ZoneInfo("America/Los_Angeles")).strftime("%Y%m%d_%H%M%S"))
    parser.add_argument("--minutes", type=positive_float, default=45)
    parser.add_argument("--workers", type=positive_int, default=8)
    parser.add_argument("--omp-threads", type=positive_int, default=2)
    args = parser.parse_args(argv)
    if Path(args.experiment_id).name != args.experiment_id or args.experiment_id in {".", ".."}:
        parser.error("--experiment-id must be a directory name, not a path")
    directory = ROOT / "runs" / args.experiment_id
    try:
        directory.mkdir(parents=True, exist_ok=False)
    except FileExistsError:
        parser.error("Experiment already exists. Use a new ID for fresh instrumentation.")

    from phasec.experiments import load_manifest_from_csv
    programs = ROOT / "programs/drd_programs"
    manifest = load_manifest_from_csv(programs / "key.csv", programs, subset_selector="all")
    selected = [entry.program_id for entry in manifest.programs if entry.program_id != "P138"]
    if not selected:
        parser.error("No programs selected")
    command = [sys.executable, "-u", str(ROOT / "run_drd_benchmarks.py"),
               "--select", ",".join(selected), "--experiment-id", args.experiment_id,
               "--mode", "blind_evaluation", "--no-offline-fallback",
               "--config-file", str(ROOT / "config/experiments/fast45_fresh.yaml"),
               "--workers", str(args.workers), "--omp-threads", str(args.omp_threads)]
    timing_path = directory / "timing.json"
    timing = dict(started_utc=started_utc, wall_limit_sec=args.minutes * 60,
                  fresh_instrumentation=True, excluded_program_ids=["P138"],
                  selected_program_ids=selected, command=command, status="running")
    timing_path.write_text(json.dumps(timing, indent=2) + "\n")
    print(f"Fresh evaluation: {len(selected)} programs; wall limit {args.minutes:g} minutes.\n"
          "40s/program; 5s/native sample; saved completions and deterministic fallback disabled.\n"
          "Tight budgets can produce inconclusives. Unfinished cases will be reported separately.", flush=True)

    def report(elapsed):
        print(f"[batch timer] {elapsed / 60:.1f}/{args.minutes:g} min | "
              f"{completion_summary(directory, selected)['completed']}/{len(selected)} completed", flush=True)

    try:
        outcome = timed_run(command, cwd=ROOT, seconds=args.minutes * 60, report=report, started=started)
    except OSError as exc:
        outcome = dict(stop_reason="launch_error", error=str(exc), runner_exit_code=None,
                       forced_termination=False, elapsed_sec=round(time.monotonic()-started, 3))
    timing.update(outcome, **completion_summary(directory, selected),
                  finished_utc=datetime.now(timezone.utc).isoformat(), status="stopped")
    timing_path.write_text(json.dumps(timing, indent=2) + "\n")
    print(f"\nElapsed: {timing['elapsed_sec'] / 60:.2f} min | "
          f"Completed: {timing['completed']}/{timing['selected']} | "
          f"Conclusive: {timing['conclusive']} | Inconclusive: {timing['inconclusive']} | "
          f"Unfinished: {len(timing['unfinished_program_ids'])}\nTiming: {timing_path}", flush=True)
    if outcome["stop_reason"] == "deadline":
        return 124
    if outcome["stop_reason"] == "interrupted":
        return 130
    return outcome["runner_exit_code"] or (0 if timing["all_selected_completed"] else 1)


if __name__ == "__main__":
    raise SystemExit(main())

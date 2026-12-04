#!/usr/bin/env python3
"""Re-run saved instrumented programs under libdrace, with no LLM calls.

For every program in a saved experiment that has `artifacts/<ID>/final_instrumented.c`,
compile it with the same flags as Phase C and run it under libdrace. Use it to
check that detection gives the same verdict on another machine, or to measure
the effect of a Phase B phase change (`--phases fixed`) without new instrumentation.

Labels are never read. Output: a CSV with one row per program (verdict, runs,
exit codes, seconds). Score it against the key separately.

    python tools/replay_detection.py RUN_DIR --out replay.csv \
        --drace runtime/drace/build/libdrace.so --include runtime/drace/src \
        [--cc clang --cxx clang++] [--phases fixed] [--only P10,DRB013] [--jobs 2]
"""
from __future__ import annotations

import argparse
import csv
import json
import os
import re
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))

_CALL = re.compile(r"(drace_(?:atomic_)?(?:read|write)\s*\()([^;]*?),\s*(-?\d+)\s*,\s*(\d+)\s*\)")
_PHASE = re.compile(r"\s*//phase id:(\d+)$")


def _phase_lines(text):
    out = {}
    for number, line in enumerate(text.splitlines(), 1):
        m = _PHASE.search(line)
        if m:
            out[number] = int(m.group(1))
    return out


def refreshed_phase_args(directory: Path, instrumented: str):
    """Rewrite drace phase arguments with phases from the fixed barrier analysis.

    A call keeps its phase unless its callID (Phase B line) maps, through exact
    tokens, to a Phase A line whose old phase equals the call's phase argument.
    Returns (source, number_of_calls_changed) or (None, 0) when not applicable.
    """
    from phasec.config import load_config
    from phasec.extensions.barrier_phases import analyze_openmp
    from phasec.integrations.phase_b import PhaseAPriAnalyzer
    from phasec.source import build_source_line_map

    aug_a = (directory / "phase_a_augmented.c").read_text()
    phase_b = (directory / "phase_b_augmented.c").read_text()
    source_a = "\n".join(_PHASE.sub("", l) for l in aug_a.splitlines()) + "\n"
    analyzer = PhaseAPriAnalyzer(source_a, load_config())
    analyzer.trace_log = (directory / "phase_a_trace.log").read_text()
    analyzer.fetch()
    if not analyzer.t0_list or analyzer.uses_pthreads():
        return None, 0
    phases = analyze_openmp(analyzer)
    if not phases:
        return None, 0
    new_a = _phase_lines(analyzer.augment_source_with_phases(phases))
    old_a = _phase_lines(aug_a)
    mapping, status = build_source_line_map(source_a, phase_b)
    if status != "exact_tokens":
        return None, 0
    changed = 0

    def swap(m):
        nonlocal changed
        phase, call_id = int(m.group(3)), int(m.group(4))
        lines = mapping.get(call_id, [])
        olds = {old_a.get(l) for l in lines}
        news = {new_a.get(l) for l in lines}
        if len(olds) == 1 and len(news) == 1 and olds == {phase} and None not in news:
            new = news.pop()
            if new != phase:
                changed += 1
                return f"{m.group(1)}{m.group(2)}, {new}, {call_id})"
        return m.group(0)

    return _CALL.sub(swap, instrumented), changed


def run_one(directory: Path, args):
    pid = directory.name
    row = dict(program_id=pid, verdict="", runs=0, exit_codes="", phase_calls_changed="", seconds="", note="")
    final = directory / "final_instrumented.c"
    if not final.exists():
        row["note"] = "no final_instrumented.c"
        return row
    source = final.read_text()
    if args.phases == "fixed":
        new, changed = refreshed_phase_args(directory, source)
        if new is None:
            row["note"] = "phases not applicable"
            row["phase_calls_changed"] = 0
        else:
            source = new
            row["phase_calls_changed"] = changed
    cpp = (directory / "original_source.cpp").exists() or "#include <iostream>" in source
    workload = {}
    if (directory / "workload.json").exists():
        workload = json.loads((directory / "workload.json").read_text())
    program_args = workload.get("program_args") or []
    started = time.monotonic()
    with tempfile.TemporaryDirectory(prefix=f"replay_{pid}_") as tmp:
        src = Path(tmp) / ("prog.cpp" if cpp else "prog.c")
        src.write_text(source)
        exe = Path(tmp) / "prog"
        drace = os.path.abspath(args.drace)
        cmd = [args.cxx if cpp else args.cc, "-g", "-O0", "-fopenmp", "-w", f"-I{os.path.abspath(args.include)}",
               str(src), drace, f"-Wl,-rpath,{os.path.dirname(drace)}", "-lm", "-lpthread", "-o", str(exe)]
        comp = subprocess.run(cmd, capture_output=True, text=True, timeout=args.compile_timeout)
        if comp.returncode != 0:
            row.update(verdict="COMPILE_ERROR", note=comp.stderr.strip().splitlines()[-1][:200] if comp.stderr.strip() else "")
            return row
        env = dict(os.environ, OMP_TOOL_LIBRARIES=drace, OMP_NUM_THREADS=str(args.threads))
        codes = []
        verdict = "NO_RACE"
        for _ in range(args.runs):
            with tempfile.TemporaryDirectory(prefix="run_") as work:
                try:
                    p = subprocess.run([str(exe), *program_args], cwd=work, env=env, capture_output=True,
                                       text=True, timeout=args.run_timeout)
                    codes.append(p.returncode)
                except subprocess.TimeoutExpired:
                    codes.append("timeout")
                    verdict = "TIMEOUT"
                    break
            if codes[-1] == 80:
                verdict = "RACE"
                break
            if codes[-1] != 0:
                verdict = "RUNTIME_ERROR"
                break
    row.update(verdict=verdict, runs=len(codes), exit_codes=" ".join(map(str, codes)),
               seconds=round(time.monotonic() - started, 2))
    return row


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("run_dir")
    ap.add_argument("--out", required=True)
    ap.add_argument("--drace", default=str(ROOT / "runtime/drace/build/libdrace.so"))
    ap.add_argument("--include", default=str(ROOT / "runtime/drace/src"))
    ap.add_argument("--cc", default="clang")
    ap.add_argument("--cxx", default="clang++")
    ap.add_argument("--phases", choices=["saved", "fixed"], default="saved")
    ap.add_argument("--only", default="")
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--runs", type=int, default=3)
    ap.add_argument("--threads", type=int, default=4)
    ap.add_argument("--run-timeout", type=float, default=120)
    ap.add_argument("--compile-timeout", type=float, default=60)
    args = ap.parse_args()
    dirs = sorted(p for p in (Path(args.run_dir) / "artifacts").iterdir() if p.is_dir())
    if args.only:
        keep = set(args.only.split(","))
        dirs = [d for d in dirs if d.name in keep]
    with ThreadPoolExecutor(args.jobs) as pool:
        rows = list(pool.map(lambda d: run_one(d, args), dirs))
    with open(args.out, "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]))
        w.writeheader()
        w.writerows(rows)
    counts = {}
    for r in rows:
        counts[r["verdict"] or "SKIPPED"] = counts.get(r["verdict"] or "SKIPPED", 0) + 1
    print(f"{len(rows)} programs: {counts}")


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Interactive and CLI Runner for the 221-Program `drd-programs` Benchmark Suite.

Runs selected program(s) (`single`, `subset/range/filter`, or `all`) through the
complete end-to-end pipeline:
  Phase A (`pri.so` dynamic trace & `//phase id:N` augmentation)
  -> Phase B (comment cleaning & formatting preserving `//phase id:N`)
  -> Phase C (Google ADK Multi-Agent Instrumentation, Review, 6-Category Validation,
              Clang/Clang++ Compilation, `libdrace.so` Dynamic Race Detection, and Bounded Repair)

Produces per-program logs, intermediate sources, and individual Markdown/JSON summary
reports as well as aggregate experiment summaries (Markdown, CSV, JSON, JSONL).
"""

from __future__ import annotations

import argparse
import math
import re
import sys
import time
from pathlib import Path
from typing import List, Optional

from phasec.config import load_config
from phasec.experiments import (
    ExperimentStorageManager,
)
from phasec.models.schemas import (
    ConcurrencyModel,
    ProgramExperimentResult,
    RaceVerdict,
)
from phasec.orchestration import BatchExperimentRunner
from phasec.extensions.manifest_aliases import load_manifest_from_csv
from phasec.locations import format_race_pair

# ==============================================================================
# USER CONFIGURATION
# Put your benchmark folder path and ground-truth .csv file path here.
# You can also override these at runtime with `--programs-dir` and `--csv`.
# ==============================================================================
DEFAULT_PROGRAMS_DIR = "/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs"
DEFAULT_GROUND_TRUTH_CSV = "/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/key.csv"


def _default_experiment_id_for_selector(selector: str, mode: str) -> str:
    clean_sel = re.sub(r"[^A-Za-z0-9_-]+", "_", selector.strip()).strip("_") or "all"
    if len(clean_sel) > 32:
        clean_sel = clean_sel[:32]
    suffix = "oracle" if mode == "oracle_guided" else "blind"
    return f"drd_{clean_sel}_{suffix}"


def _prompt_interactive_selection(
    programs_dir: str,
    csv_path: str,
    default_mode: str,
) -> tuple[str, str, str, str, str]:
    """Interactively prompt the user for paths, program selection, mode, and experiment ID."""
    print("=" * 78)
    print("  Phase A -> Phase B -> Phase C Multi-Agent Data Race Detection Pipeline")
    print("  Benchmark Suite Runner (drd-programs)")
    print("=" * 78)

    # 1. Confirm or enter benchmark directory
    pdir_input = input(f"\n1. Benchmark programs directory [{programs_dir}]: ").strip()
    resolved_pdir = pdir_input if pdir_input else programs_dir

    # 2. Confirm or enter ground-truth CSV path
    csv_input = input(f"2. Ground-truth CSV file path [{csv_path}]: ").strip()
    resolved_csv = csv_input if csv_input else csv_path

    # Load full manifest to display dataset stats
    full_manifest = load_manifest_from_csv(resolved_csv, resolved_pdir, subset_selector="all")
    total_cnt = len(full_manifest.programs)
    omp_cnt = sum(1 for p in full_manifest.programs if p.concurrency_model == ConcurrencyModel.OPENMP)
    pth_cnt = sum(1 for p in full_manifest.programs if p.concurrency_model == ConcurrencyModel.PTHREADS)
    race_cnt = sum(1 for p in full_manifest.programs if p.expected_verdict == RaceVerdict.RACE)
    norace_cnt = sum(1 for p in full_manifest.programs if p.expected_verdict == RaceVerdict.NO_RACE)

    print(
        f"\nLoaded ground-truth CSV with {total_cnt} programs "
        f"(OpenMP: {omp_cnt}, Pthreads: {pth_cnt} | Race: {race_cnt}, No Race: {norace_cnt})."
    )
    print("\n3. Which program(s) would you like to run?")
    print("   Examples you can enter:")
    print("     - Single program : P4   (or P4.c, P5.cpp, 4)")
    print("     - Range / list   : P1-P10   or   P1, P4, P5, P10, P12")
    print("     - Filter by type : openmp   |   pthreads   |   race   |   no race")
    print("     - Filter by suite: SCTBench |   Archer     |   PolyBench | Rodinia | LLVM")
    print(f"     - All programs   : all      (runs all {total_cnt} available programs)")
    selector = input("\n   Enter selection [all]: ").strip() or "all"

    print("\n4. Select evaluation mode:")
    print("     [1] blind_evaluation (default - ground truth isolated from agents)")
    print("     [2] oracle_guided    (refines instrumentation if verdict disagrees with oracle)")
    mode_choice = input(f"   Enter mode [1 / {default_mode}]: ").strip()
    if mode_choice in ("2", "oracle", "oracle_guided"):
        resolved_mode = "oracle_guided"
    elif mode_choice in ("1", "blind", "blind_evaluation", ""):
        resolved_mode = default_mode
    else:
        resolved_mode = mode_choice

    suggested_exp_id = _default_experiment_id_for_selector(selector, resolved_mode)
    exp_input = input(f"\n5. Experiment ID under runs/ [{suggested_exp_id}]: ").strip()
    resolved_exp_id = exp_input if exp_input else suggested_exp_id

    return resolved_pdir, resolved_csv, selector, resolved_mode, resolved_exp_id


def _print_program_progress(idx: int, total: int, res: ProgramExperimentResult) -> None:
    gt_str = res.ground_truth.expected_verdict.value if res.ground_truth else "UNLABELED"
    cls_str = (
        res.final_comparison.classification
        if res.final_comparison and res.final_comparison.classification
        else "N/A"
    )
    races_str = (
        ", ".join(format_race_pair(e) for e in res.races_detected)
        if res.races_detected
        else "-"
    )
    print(
        f"[{idx:3d}/{total:3d}] {res.program_id:<5} ({Path(res.source_path).name:<8} | "
        f"{res.concurrency_model.value:<8} | GT: {gt_str:<7}) -> "
        f"Verdict: {res.final_verdict.value:<14} [{cls_str:<12}] | "
        f"Attempts: {res.total_attempts} | Races: {races_str} | {res.total_duration_sec:.2f}s",
        flush=True,
    )


def _positive_seconds(value: str) -> float:
    seconds = float(value)
    if not math.isfinite(seconds) or seconds <= 0:
        raise argparse.ArgumentTypeError("Timeout must be a positive, finite number of seconds.")
    return seconds


def _positive_count(value: str) -> int:
    count = int(value)
    if count < 1:
        raise argparse.ArgumentTypeError("Count must be a positive integer.")
    return count


def _stage_printer():
    recent = {}
    def show(event):
        pid = event["program_id"]
        last_stage,last_time = recent.get(pid,(None,0.0))
        now = time.monotonic()
        if event["stage"] == last_stage and now-last_time < 15:
            return
        recent[pid] = (event["stage"],now)
        window = (f" | window {event['window']}/{event['windows']}"
                  if "window" in event else "")
        remaining = (f" | {event['remaining_sec']:.0f}s budget left"
                     if "remaining_sec" in event else "")
        print(f"  {event['program_id']}: {event['stage']}{window}"
              f" | {event['elapsed_sec']:.0f}s elapsed{remaining}", flush=True)
    return show


def main(argv: Optional[List[str]] = None) -> int:
    parser = argparse.ArgumentParser(
        description="Run the complete Phase A -> Phase B -> Phase C pipeline on drd-programs benchmarks."
    )
    parser.add_argument(
        "--programs-dir",
        default=DEFAULT_PROGRAMS_DIR,
        help=f"Path to benchmark source directory (default: {DEFAULT_PROGRAMS_DIR}).",
    )
    parser.add_argument(
        "--csv",
        default=DEFAULT_GROUND_TRUTH_CSV,
        help=f"Path to ground-truth CSV/TSV file (default: {DEFAULT_GROUND_TRUTH_CSV}).",
    )
    parser.add_argument(
        "--select",
        "-s",
        default=None,
        help="Program selector: e.g. 'P4', 'P1-P10', 'P1,P4,P12', 'pthreads', 'openmp', 'SCTBench', or 'all'. If omitted, prompts interactively.",
    )
    parser.add_argument(
        "--experiment-id",
        "-e",
        default=None,
        help="Experiment ID under runs/ (auto-generated if omitted).",
    )
    parser.add_argument(
        "--mode",
        "-m",
        choices=["blind_evaluation", "oracle_guided"],
        default="blind_evaluation",
        help="Evaluation mode (default: blind_evaluation).",
    )
    parser.add_argument(
        "--resume",
        action="store_true",
        help="Resume an existing experiment, skipping already completed programs.",
    )
    parser.add_argument(
        "--retry-failed",
        action="store_true",
        help="Re-run only inconclusive/failed programs in an existing experiment.",
    )
    parser.add_argument(
        "--retry-from", metavar="EXPERIMENT_ID", default=None,
        help="Run only recorded inconclusive programs from another experiment; write results under --experiment-id.",
    )
    parser.add_argument(
        "--config-file",
        default=None,
        help="Optional YAML config file override.",
    )
    parser.add_argument(
        "--execution-timeout",
        type=_positive_seconds,
        default=None,
        metavar="SECONDS",
        help="Native-run timeout for Phase A and Phase C (default: configuration, upstream default 10 seconds).",
    )
    parser.add_argument(
        "--program-timeout", type=_positive_seconds, default=None, metavar="SECONDS",
        help="Optional total per-program budget; disabled by default to preserve the upstream pipeline.",
    )
    parser.add_argument("--workload-profile", choices=["standard", "bounded"], default=None,
                        help="Use documented bounded inputs for FFT, SparseLU, LULESH and RSBench; keep comparisons in a separate experiment.")
    parser.add_argument("--workers",type=_positive_count,default=None,
                        help="Programs to analyze concurrently in isolated worker processes (default: 1).")
    parser.add_argument("--omp-threads",type=_positive_count,default=None,
                        help="Default OMP_NUM_THREADS per program (default: 4); source/CLI thread counts may override it.")
    parser.add_argument("--large-source-context",action="store_true",
                        help="Opt in to source windows/retrieval only for files above source_context.inline_max_chars.")
    parser.add_argument("--trim-lines",action="store_true",
                        help="Opt in to trimming blank lines and trailing whitespace after upstream Phase B preparation.")
    parser.add_argument(
        "--runs-dir",
        default=None,
        help="Optional custom root directory for experiment outputs (default: runs/).",
    )
    parser.add_argument(
        "--offline-fallback",
        action=argparse.BooleanOptionalAction,
        default=True,
        help="Enable deterministic fallback when live LLM endpoint is unavailable (default: True).",
    )

    args = parser.parse_args(argv)
    if args.retry_from and args.retry_failed:
        parser.error("Use --retry-from for a separate experiment or --retry-failed for the current one.")

    if args.select is None and not args.retry_from and sys.stdin.isatty():
        programs_dir, csv_path, selector, mode, experiment_id = _prompt_interactive_selection(
            programs_dir=args.programs_dir,
            csv_path=args.csv,
            default_mode=args.mode,
        )
    else:
        programs_dir = args.programs_dir
        csv_path = args.csv
        selector = args.select or "all"
        mode = args.mode
        experiment_id = args.experiment_id or _default_experiment_id_for_selector(selector, mode)

    manifest = load_manifest_from_csv(
        csv_path=csv_path,
        programs_dir=programs_dir,
        subset_selector=selector,
        manifest_id=experiment_id,
    )

    if not manifest.programs:
        print(f"No programs matched selector '{selector}'. Exiting.", file=sys.stderr)
        return 1

    cfg = load_config(
        config_path=args.config_file,
        evaluation_mode=mode,
        allow_deterministic_fallback=args.offline_fallback,
    )
    if args.execution_timeout is not None:
        cfg.detector.execution_timeout_sec = args.execution_timeout
    if args.program_timeout is not None:
        cfg.program_timeout_sec = args.program_timeout
    if args.workload_profile is not None:
        cfg.detector.workload_profile = args.workload_profile
    if args.workers is not None:
        cfg.batch_workers = args.workers
    if args.omp_threads is not None:
        cfg.detector.default_omp_num_threads = args.omp_threads
    if args.large_source_context:
        cfg.source_context.enabled = True
    if args.trim_lines:
        cfg.phase_b.trim_blank_lines = cfg.phase_b.trim_trailing_whitespace = True
    if args.runs_dir:
        cfg.storage.runs_root_dir = str(Path(args.runs_dir).resolve())

    storage = ExperimentStorageManager(experiment_id, cfg)
    if args.retry_from:
        prior_storage = ExperimentStorageManager(args.retry_from, cfg)
        if prior_storage.experiment_dir == storage.experiment_dir:
            parser.error("--retry-from needs a different --experiment-id to preserve the original results.")
        if not prior_storage.results_jsonl_path.is_file():
            parser.error(f"No saved results found: {prior_storage.results_jsonl_path}")
        previous = prior_storage.load_existing_results()
        selected = [entry for entry in manifest.programs
                    if entry.program_id in previous and not previous[entry.program_id].final_verdict.is_conclusive]
        if any(previous[entry.program_id].evaluation_mode.value != mode for entry in selected):
            parser.error("--mode differs from the saved inconclusive results. Keep evaluation modes separate.")
        manifest.programs = [entry.model_copy(update={"tags": [*entry.tags, f"retry_from:{args.retry_from}"]})
                             for entry in selected]
        if not manifest.programs:
            print(f"No recorded inconclusive programs match '{selector}' in '{args.retry_from}'.")
            return 0

    missing_files = [e for e in manifest.programs if not Path(e.source_path).exists()]
    if missing_files:
        print(
            f"ERROR: {len(missing_files)} selected source file(s) not found in '{programs_dir}': "
            f"{[e.source_path for e in missing_files[:5]]}",
            file=sys.stderr,
        )
        return 1

    print("\n" + "-" * 78)
    print(f"Starting Experiment : {experiment_id}")
    print(f"Programs Selected   : {len(manifest.programs)} (selector: '{selector}')")
    if args.retry_from:
        print(f"Retry Source        : {args.retry_from} (recorded inconclusive programs only)")
    print(f"Evaluation Mode     : {cfg.evaluation_mode.value}")
    print(f"Benchmarks Folder   : {Path(programs_dir).resolve()}")
    print(f"Ground-Truth CSV    : {Path(csv_path).resolve()}")
    print(f"Output Directory    : {storage.experiment_dir}")
    print(f"Execution Timeout   : {cfg.detector.execution_timeout_sec:g}s per native run (Phase A and Phase C)")
    print(f"Native Runs/Attempt : {cfg.detector.runs_per_attempt}")
    print(f"Upstream Baseline   : {cfg.baseline_commit[:8]}")
    print(f"Pipeline Revision   : {cfg.pipeline_revision}")
    print(f"Total Program Budget: {str(cfg.program_timeout_sec)+'s' if cfg.program_timeout_sec is not None else 'disabled (upstream default)'}")
    print(f"Workload Profile    : {cfg.detector.workload_profile}")
    print(f"Parallel Workers    : {cfg.batch_workers} (default native OpenMP threads/program: {cfg.detector.default_omp_num_threads})")
    print("-" * 78 + "\n", flush=True)

    runner = BatchExperimentRunner(cfg)
    try:
        results, summary = runner.run_batch(
            manifest=manifest,
            experiment_id=experiment_id,
            resume=args.resume,
            retry_failed_only=args.retry_failed,
            program_callback=_print_program_progress,
            progress_callback=_stage_printer(),
        )
    except KeyboardInterrupt:
        print("\nInterrupted. Completed results and a partial summary have been saved.", flush=True)
        print(f"Resume with --experiment-id {experiment_id} --resume and the same selection.")
        return 130
    except ValueError as exc:
        parser.error(str(exc))

    fin_all = summary.final_all_programs_metrics
    fin_exe = summary.final_executable_metrics

    print("\n" + "=" * 78)
    print(f"  EXPERIMENT COMPLETE: {experiment_id}")
    print("=" * 78)
    print(f"  Total Programs      : {summary.total_programs} (OpenMP: {summary.openmp_programs}, Pthreads: {summary.pthreads_programs})")
    print(f"  Compile Success     : {summary.final_compile_success_count}/{summary.total_programs} ({summary.final_compile_success_rate * 100:.1f}%)")
    print(f"  Validation Pass     : {summary.validation_pass_count}/{summary.total_programs} ({summary.validation_pass_rate * 100:.1f}%)")
    print(f"  Runtime Success     : {summary.runtime_success_count}/{summary.total_programs} ({summary.runtime_success_rate * 100:.1f}%)")
    print(
        f"  Final Confusion     : TP={fin_all.tp}  TN={fin_all.tn}  FP={fin_all.fp}  FN={fin_all.fn}  Inconclusive={fin_all.inconclusive}"
    )
    print(
        f"  Final (all_programs): Accuracy={fin_all.accuracy:.4f}  Precision={fin_all.precision:.4f}  Recall={fin_all.recall:.4f}  F1={fin_all.f1_score:.4f}"
    )
    print(
        f"  Final (executable)  : Accuracy={fin_exe.accuracy:.4f}  Precision={fin_exe.precision:.4f}  Recall={fin_exe.recall:.4f}  F1={fin_exe.f1_score:.4f}"
    )
    print("-" * 78)
    print("  Generated Summary & Log Locations:")
    print(f"    - Aggregate Markdown Report : {storage.summary_md_path}")
    print(f"    - Aggregate CSV Table       : {storage.summary_csv_path}")
    print(f"    - Detected Race Locations   : {storage.race_locations_csv_path}")
    print(f"    - Aggregate Summary JSON    : {storage.summary_json_path}")
    print(f"    - Per-Program Reports Dir   : {storage.reports_dir}/")
    print(f"    - Per-Program Artifacts Dir : {storage.artifacts_dir}/<ID>/")
    print(f"    - JSONL Results & Attempts  : {storage.results_jsonl_path}")
    print("=" * 78)

    return 0


if __name__ == "__main__":
    raise SystemExit(main())

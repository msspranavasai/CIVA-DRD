# CIVA: From Happens-Before to What Happens Next in Data Race Detection

A hybrid **Google Agent Development Kit (ADK)** multi-agent and deterministic compiler/runtime pipeline for dynamic data race detection in **OpenMP** and **Pthreads** C/C++ programs.

---

## 1. Overview

The CIVA pipeline detects data races across three stages:

1. **Phase A (Dynamic Phase-ID Augmentation)**:
   - Compiles the input C/OpenMP/Pthreads program with debug symbols (`-g`) and executes it with `runtime/pri/build/pri.so` (OMPT callbacks + `pthread_create`/`pthread_join` interposition).
   - Analyzes the runtime synchronization trace (`PE`, `PL`, `WS`, `WE`, `BS`, `BE` for OpenMP; `CS`, `TF`, `JN` for Pthreads) and annotates source lines with `//phase id:N`.
2. **Phase B (Source Cleaning & Prompt Construction)**:
   - Strips regular comments while strictly preserving `//phase id:N` annotations (incorporating Rupa's `CIVA_latest` fix).
   - Formats blocks with braces where needed and constructs a phase-aware instrumentation prompt.
3. **Phase C (Multi-Agent Instrumentation, Validation, Compilation, Execution & Repair)**:
   - Uses **Google ADK** (`google-adk`) with four specialized agent roles orchestrated by a deterministic Python controller (`phasec/orchestration/controller.py`):
     1. **`ProgramContextAgent`** ([`phasec/agents/context_agent.py`](phasec/agents/context_agent.py)): Identifies concurrency model (`openmp`, `pthreads`, `hybrid`), synchronization constructs, shared vs. private variables, phase IDs, and candidate memory accesses.
     2. **`InstrumentationAgent`** ([`phasec/agents/instrumentation_agent.py`](phasec/agents/instrumentation_agent.py)): Inserts `drace_c.h` calls (`drace_read`, `drace_write`, `drace_atomic_read`, `drace_atomic_write`, `drace_tid`).
     3. **`InstrumentationReviewAgent`** ([`phasec/agents/review_agent.py`](phasec/agents/review_agent.py)): Performs pre-compilation verification across API signatures, phase-ID preservation, semantic preservation, and instrumentation coverage.
     4. **`RepairAgent`** ([`phasec/agents/repair_agent.py`](phasec/agents/repair_agent.py)): Iteratively repairs validation errors, compiler errors, runtime errors, or (in `oracle_guided` mode) detector discrepancies.
   - Compiles instrumented programs with Clang and executes them against `runtime/drace/build/libdrace.so` (exit code `80` on data race).

---

## 2. Project Layout

```text
CIVA-DRD/
├── agent.py                          # Top-level Google ADK root_agent export
├── civa/
│   ├── __init__.py
│   └── agent.py                      # ADK CLI/Web root_agent with 4 sub-agents & tools
├── config/
│   ├── default.yaml                  # Default compiler, detector, model, and retry config
│   └── experiments/
│       ├── blind_eval.yaml           # Blind evaluation mode (ground truth hidden from agents)
│       └── oracle_refinement.yaml    # Oracle-guided refinement mode
├── runtime/
│   ├── drace/                        # Rupa's v2 vector-clock + lockset + OMPT race detector
│   │   ├── src/                      # drace_c.h, drace.hpp, drace_c.cpp, drace_ompt.cpp, Makefile
│   │   └── build/libdrace.so
│   └── pri/                          # Rupa's v2 OpenMP + Pthreads parallel region identifier
│       ├── src/                      # ompt_init.cpp, ompt_callbacks.cpp, pthread_wrappers.cpp, ...
│       └── build/pri.so
├── phasec/
│   ├── config.py                     # Configuration loader and environment resolver
│   ├── cli.py                        # Click CLI (inspect, instrument, run, batch, resume, retry, summarize)
│   ├── models/schemas.py             # Pydantic models for all contracts, attempts, and metrics
│   ├── integrations/                 # drace_c.h API spec, runtime builder, Phase A/B integration
│   ├── tools/                        # Source inspection, compiler, isolated executor, detector parser
│   ├── validation/                   # 6-category instrumentation & runtime validation suite
│   ├── prompts/                      # Versioned agent prompts + legacy prompts
│   ├── agents/                       # 4 Google ADK agents + isolated runner helpers
│   ├── orchestration/                # Workflow state, retry policy, controller, batch runner
│   └── experiments/                  # Manifest loader, JSONL storage manager, denominator metrics
├── benchmarks/
│   ├── civa_tests/                   # 21 pre-instrumented OpenMP & Pthreads reference tests
│   ├── openmp/                       # Un-instrumented & Phase-B-augmented OpenMP benchmarks
│   ├── pthreads/                     # Un-instrumented & Phase-B-augmented Pthreads benchmarks
│   └── manifests/                    # smoke_manifest.json, full_manifest.json
├── tests/
│   ├── unit/                         # Unit tests (Phase B, validators, parser, metrics)
│   ├── integration/                  # Integration tests (compiler/detector, repair/isolation, batch)
│   └── e2e/                          # End-to-end CLI and pipeline tests
└── docs/
    ├── REPOSITORY_AUDIT.md
    ├── IMPLEMENTATION_PLAN.md
    ├── ARCHITECTURE.md
    ├── INTEGRATION.md
    ├── EXPERIMENTS.md
    └── LIMITATIONS.md
```

---

## 3. Quick Start

### 3.1 Verify Runtime Libraries & Compiler Environment

```bash
.civa_env/bin/python -m phasec.cli validate-runtime
```

To rebuild `libdrace.so` and `pri.so` from source manually:

```bash
make -C runtime/drace/src
make -C runtime/pri/src
```

### 3.2 Inspect a Program (Phase A + Phase B + `ProgramContextAgent`)

```bash
.civa_env/bin/python -m phasec.cli inspect benchmarks/openmp/omp_norace_barrier_phases.c
.civa_env/bin/python -m phasec.cli inspect benchmarks/pthreads/pthread_norace_create_join_phases.c
```

### 3.3 Instrument a Program

```bash
.civa_env/bin/python -m phasec.cli instrument benchmarks/openmp/omp_race_shared_sum.c
```

### 3.4 Run Single-Program Race Detection

```bash
.civa_env/bin/python -m phasec.cli run benchmarks/openmp/omp_race_shared_sum.c \
  --experiment-id demo_single \
  --expected-verdict RACE
```

### 3.5 Run Batch Evaluation, Resume, Retry & Summarize

```bash
# Run smoke benchmark manifest in blind evaluation mode
.civa_env/bin/python -m phasec.cli batch \
  --manifest benchmarks/manifests/smoke_manifest.json \
  --experiment-id smoke_blind_01 \
  --mode blind_evaluation

# Recompute summary metrics
.civa_env/bin/python -m phasec.cli summarize --experiment-id smoke_blind_01

# Resume an interrupted batch run
.civa_env/bin/python -m phasec.cli resume \
  --manifest benchmarks/manifests/smoke_manifest.json \
  --experiment-id smoke_blind_01

# Retry only failed/inconclusive programs
.civa_env/bin/python -m phasec.cli retry \
  --manifest benchmarks/manifests/smoke_manifest.json \
  --experiment-id smoke_blind_01
```

### 3.6 Run the Local `drd_programs` Benchmark Suite (`run_drd_benchmarks.py`)

The repository includes the full 641-program ground-truth manifest at [`benchmarks/manifests/drd_programs_ground_truth.csv`](benchmarks/manifests/drd_programs_ground_truth.csv) (Programs across DataRaceBench, LLVM, SCTBench, Archer, PolyBench, Rodinia, NAS, BOTS, PARSEC, Phoenix, and OpenMP Examples) and the interactive/CLI runner [`run_drd_benchmarks.py`](run_drd_benchmarks.py).

You can configure the default paths directly at the top of [`run_drd_benchmarks.py`](run_drd_benchmarks.py):
- `DEFAULT_PROGRAMS_DIR = PROJECT_ROOT / "programs" / "drd_programs"`
- `DEFAULT_GROUND_TRUTH_CSV = DEFAULT_PROGRAMS_DIR / "key.csv"`

#### A. Interactive Mode (Prompts for Single Program, Subset/Range/Filter, or All)

```bash
python run_drd_benchmarks.py
```

#### B. Direct CLI Mode (`--select`)

```bash
# 1. Run a single program (by ID, number, or filename)
python run_drd_benchmarks.py --select P4 --experiment-id drd_single_P4

# 2. Run a range or comma-separated subset of programs
python run_drd_benchmarks.py --select "P1-P10" --experiment-id drd_p1_to_p10
python run_drd_benchmarks.py --select "P2,P4,P5,P10,P12,P15" --experiment-id drd_custom_subset

# 3. Run by concurrency model, ground-truth label, or benchmark suite
python run_drd_benchmarks.py --select pthreads --experiment-id drd_all_pthreads
python run_drd_benchmarks.py --select SCTBench --experiment-id drd_sctbench
python run_drd_benchmarks.py --select "pthreads+race" --experiment-id drd_pthreads_race

# 4. Run all programs in the selected local key.csv (435 in this workspace)
python run_drd_benchmarks.py --select all --experiment-id drd_upstream_blind_20261130 --mode blind_evaluation
```

#### C. Generated Outputs & Summary Reports (`runs/<experiment_id>/`)

Each run executes **Phase A -> Phase B -> Phase C** and saves:
- `runs/<experiment_id>/SUMMARY_REPORT.md`: Aggregate Markdown report (dataset breakdown, confusion matrix, `all_programs` and `executable_programs` accuracy/precision/recall/F1, per-benchmark-suite breakdown, and full program-by-program table).
- `runs/<experiment_id>/summary_table.csv`: Spreadsheet-ready CSV comparing ground-truth labels & race locations against predicted verdicts & detected lines.
- `runs/<experiment_id>/summary.json`, `results.jsonl`, `attempts.jsonl`: Structured JSON/JSONL records.
- `runs/<experiment_id>/reports/<ID>_summary.md`: Individual Markdown report for each program.
- `runs/<experiment_id>/artifacts/<ID>/`: Full per-program logs and sources (`phase_a_trace.log`, `phase_a_augmented.c`, `phase_b_augmented.c`, `context_report.json`, `attempt_N_instrumented.c`, `attempt_N_compile.log`, `attempt_N_detector.log`, `final_instrumented.c`, `result.json`, `summary_report.md`).

### 3.7 Run Google ADK CLI / Web Interface

```bash
.civa_env/bin/adk run civa
# or
.civa_env/bin/adk web
```

### 3.8 Run the Automated Test Suite

```bash
.civa_env/bin/python -m unittest discover -s tests -v
```


## Compatibility with the working repository

The pipeline is based on GitHub commit
`16e3ae8517ea2b39553765987c834032db9e0fdc`, with the small `native-teardown-v1`
revision described below. Default execution retains the original agents,
prompts, validators, and retry policy. `config/default.yaml` is unchanged: native
runs retain the upstream 10-second timeout and no new total program budget.
The original controller can still be imported as
`phasec.orchestration.controller.PhaseCPipelineController`.

`phasec/extensions/controller.py` delegates detection to that controller and adds
original-source locations to saved reports. `summary_table.csv` includes
`Detected_Original_Line_Pairs`, `Detected_Source_Files`, and
`Location_Mapping_Status`. `race_locations.csv` has one row per race with numeric
`Original_Line_1` and `Original_Line_2`, source excerpts, and the original Phase B
callIDs in separate columns. Ambiguous mappings retain all candidate lines;
unavailable mappings are marked explicitly.

Start with a new experiment ID after the baseline restoration. Old experimental
results remain intact; the runner prevents resuming them into a baseline run.

```bash
# Original detection settings, all local programs, sequential execution
python run_drd_benchmarks.py --select all --experiment-id drd_upstream_blind_20261130

# Optional: four independent program worker processes
python run_drd_benchmarks.py --select all --workers 4 --omp-threads 4 \
  --experiment-id drd_upstream_parallel_20261130

# Resume only that new experiment, with the same options
python run_drd_benchmarks.py --select all --workers 4 --omp-threads 4 \
  --experiment-id drd_upstream_parallel_20261130 --resume
```

Each worker has its own ADK event loop and artifact directory; the parent writes
aggregate results. `--workers` controls simultaneous programs. `--omp-threads`
sets the native OpenMP thread default, which individual programs can override.

Additional opt-ins are `--trim-lines` and `--large-source-context`. The latter
uses bounded source windows only above `source_context.inline_max_chars`, visiting
every window and applying exact-match edits. Embeddings retrieve supporting code;
they do not replace examining the program. To enable semantic embeddings, pass
`--config-file config/experiments/embedding_context.yaml`. This can incur model
API calls. `config/experiments/optional_extensions.yaml` also opts into the ZIP's
partial pthread join-group analysis. These options leave short-file agent prompts
unchanged. Compatibility tests exercise source windows with a stub responder;
they do not establish live-model accuracy for all large benchmarks.

`--workload-profile bounded` changes inputs for selected heavy benchmarks. Keep
those results in a separate experiment and use the same inputs for Archer when
comparing tools. Longer native timeouts and total budgets require explicit
`--execution-timeout SECONDS` and `--program-timeout SECONDS` options.

The pre-restoration workspace is preserved in
`reconcile/baseline_restore_20261130/workspace_before_restore.tar.gz`, with a
patch, source hashes, and diagnostic comparisons alongside it. The compatibility
tests check 51 unchanged upstream core files plus five explicitly documented
hotfix paths in `tests/fixtures/native_teardown_v1.json`, and compare native outcomes:

```bash
.civa_env/bin/python -m unittest tests.integration.test_upstream_compatibility -v
```

### Targeted native and compiler fixes

Revision `native-teardown-v1` avoids initializing libomp merely to obtain a
Pthreads display ID and retains the initial-task context for late OMPT teardown
callbacks. It also keeps Pthreads access history across source phase changes;
existing create/join/lock ordering still decides whether accesses race. OpenMP
task/region ordering is unchanged. Phase C now uses the same Darwin pthread
initializer flags already used by Phase A. Phase B leaves OpenMP tile/unroll
loop nests intact rather than inserting braces that break their association.
Saved checkpoints are replayed without reformatting their line numbers.

The explicit `config/experiments/compatibility_recovery.yaml` profile enables
OpenMP 6.0 syntax, a 45-second native timeout, and the existing large-source
window support. It leaves program source and workload arguments intact.

For the completed `drd_all_435` run, a separate replay experiment
`drd_native_compatibility_replay_v1` records 15 formerly inconclusive cases
without LLM calls: 14 agree with their labels and P84 is a false positive. The
original run remains intact. A manifest/audit for the 16 unresolved cases is in
`reconcile/drd_all_435_failures/`; retry only those in a new experiment:

```bash
python -m phasec.cli recover \
  --audit reconcile/drd_all_435_failures/remaining_audit.json \
  --experiment-id drd_remaining_native_v1 \
  --config-file config/experiments/compatibility_recovery.yaml --repair
```

`--repair` invokes the model only after checkpoint replay is inconclusive.
The runner rejects resuming measurements from a different pipeline revision.

To rerun the original experiment's inconclusive cases from scratch in parallel,
use the same suite runner with `--retry-from`. Selection uses each saved
program's latest verdict, excludes conclusive and unattempted programs, and
preserves the source experiment. Ground-truth labels do not affect this selection.

```bash
python run_drd_benchmarks.py --select all --workers 4 --omp-threads 4 \
  --mode blind_evaluation --retry-from drd_all_435 \
  --experiment-id drd_all_435_inconclusive_v1 \
  --config-file config/experiments/compatibility_recovery.yaml
```

Add `--resume` to the same command if this new experiment is interrupted.

### Precision recovery v2

`config/experiments/precision_recovery_v2.yaml` adds two opt-in corrections to
the v1 compatibility profile. V1 defaults, runtime, compiler, general validators
and agent prompts remain unchanged.

- Clang scope evidence removes erroneous scalar/array access candidates in
  `default(firstprivate)` regions. Facts apply to specific reference locations,
  following the [OpenMP default rules](https://www.openmp.org/spec-html/5.2/openmpsu35.html).
  Shared variables, pointer pointees, unknown types, nested directives and
  regions containing calls retain their candidates. Compiler errors, ambiguous
  definitions, non-ASCII offsets and analysis limits leave the report unchanged.
- A review-requested scalar read can be inserted without another model call
  only when Clang proves a global primitive read and its source coordinates.
  The event is inserted before the complete statement, including multiline
  assignments. Local shadows, side-effecting addresses, conditional evaluation,
  wrong phase IDs and partial proofs are rejected. Existing static validation
  and original-token preservation must pass. Saved rejected reviews cannot be
  approved by checkpoint replay unless their specific errors are resolved.

`drd_precision_v2_verified` replays P62 and P276 from their saved failing
instrumentation with no new model calls or workload changes. P62 reports RACE
after three missing read events are added; P276 reports NO_RACE after five
compiler-proven private candidates are corrected. The 24 previously conclusive
cases retained their native verdicts, including the three existing false positives.
These are incremental recovery/regression checks, not a new full-suite accuracy
measurement. Five unresolved cases remain: P21, P55, P138, P172 and P310.

Evidence and a retry manifest for only those five cases are in
`reconcile/precision_recovery_v2/`. New full-pipeline retries can use the usual
runner with `--retry-from` and the v2 profile; checkpoint replay can use:

```bash
python -m phasec.cli recover \
  --audit reconcile/precision_recovery_v2/remaining_audit.json \
  --experiment-id drd_precision_v2_remaining \
  --config-file config/experiments/precision_recovery_v2.yaml --repair
```

The eight targeted compiler-evidence tests pass. The full 55-test suite has
53 passes and the same two upstream repair-fixture failures, with no new failures.

### Versioned result snapshots

The `civa-recovery-v2` checkpoint includes a copied November 30 experiment
snapshot in [`runs/civa-recovery-v2/`](runs/civa-recovery-v2/README.md), with the
morning runs, later recovery experiments, and v2 test evidence kept separately.
Its manifest records source folders, settings, timestamps and file hashes.
Original run folders remain intact. Only this curated snapshot is tracked;
ordinary runs and caches remain ignored.

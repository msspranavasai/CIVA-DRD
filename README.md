# Phase C Multi-Agent OpenMP/Pthreads Data Race Detection Pipeline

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
PhaseC-Agentic-Pipeline/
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

### 3.6 Run the 221-Program `drd-programs` Benchmark Suite (`run_drd_benchmarks.py`)

The repository includes the full 221-program ground-truth manifest at [`benchmarks/manifests/drd_programs_ground_truth.csv`](benchmarks/manifests/drd_programs_ground_truth.csv) (206 OpenMP and 15 Pthreads C/C++ programs across DataRaceBench, LLVM, SCTBench, Archer, PolyBench, Rodinia, NAS, BOTS, PARSEC, Phoenix, and OpenMP Examples) and the interactive/CLI runner [`run_drd_benchmarks.py`](run_drd_benchmarks.py).

You can configure the default paths directly at the top of [`run_drd_benchmarks.py`](run_drd_benchmarks.py):
- `DEFAULT_PROGRAMS_DIR = "/Users/pranava/Downloads/drd-programs"`
- `DEFAULT_GROUND_TRUTH_CSV = "benchmarks/manifests/drd_programs_ground_truth.csv"`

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

# 4. Run all 221 programs (with --resume support)
python run_drd_benchmarks.py --select all --experiment-id drd_full_221 --mode blind_evaluation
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


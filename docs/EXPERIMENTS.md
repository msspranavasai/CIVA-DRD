# Running & Evaluating Phase C Experiments

## 1. Evaluation Modes

The Phase C pipeline supports two strictly separated evaluation modes configured via `evaluation_mode` in YAML or `--mode` on the CLI:

### 1.1 `blind_evaluation` (Default — Independent Evaluation)
- Ground-truth labels (`expected_verdict`, `expected_phase`, `expected_lines`) are **never** exposed to any agent (`ProgramContextAgent`, `InstrumentationAgent`, `InstrumentationReviewAgent`, or `RepairAgent`).
- `RepairAgent` is invoked **only** on objective pre-execution or runtime failures:
  - `VALIDATION_ERROR` (e.g., missing `#include "drace_c.h"`, hallucinated API, wrong argument count, missing coverage, broken `#pragma omp atomic`, deleted pragma/statement)
  - `COMPILE_ERROR` (Clang compiler failure)
  - `RUNTIME_ERROR` / `TIMEOUT` (binary crash or timeout)
- Once the compiled binary executes cleanly with `libdrace.so` and produces a conclusive verdict (`RACE` or `NO_RACE`), the loop terminates and ground truth is used strictly for post-hoc metric calculation.

### 1.2 `oracle_guided` (Ground-Truth-Guided Refinement)
- Used for controlled ablation studies of iterative LLM instrumentation refinement.
- If the compiled binary executes cleanly with `libdrace.so` and produces a conclusive verdict (`RACE` or `NO_RACE`) that disagrees with the ground-truth label (`FP` or `FN`), the controller passes a structured diagnostic (`RepairTriggerReason.ORACLE_DISCREPANCY`) to `RepairAgent`.
- **Critical Integrity Rule**: `RepairAgent` can **only** output repaired C source code; it cannot set the race verdict directly. Every repaired C program must pass `InstrumentationReviewAgent`, static validation, Clang compilation, and dynamic execution with `libdrace.so` to produce its verdict.

---

## 2. Explicit Denominator Metrics

[`compute_experiment_summary`](file:///Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/phasec/experiments/metrics.py) reports metrics across two explicit denominators for both **First Attempt** and **Final Attempt**:

1. **`all_programs` Denominator**:
   - Includes every benchmark program in the manifest (`total_count = N`).
   - Any program ending in `COMPILE_ERROR`, `VALIDATION_ERROR`, `RUNTIME_ERROR`, or `TIMEOUT` is counted as `INCONCLUSIVE` and penalizes `accuracy` and `recall`.
2. **`executable_programs` Denominator**:
   - Includes only programs that compiled, passed validation, and terminated with a conclusive detector verdict (`RACE` or `NO_RACE`).

---

## 3. Output Artifacts Structure

Every experiment writes structured, reproducible artifacts under `runs/<experiment_id>/`:

```text
runs/<experiment_id>/
├── config_snapshot.json              # Full PipelineConfig snapshot
├── results.jsonl                     # One ProgramExperimentResult JSON object per program
├── attempts.jsonl                    # One AttemptRecord JSON object per attempt
├── summary.json                      # ExperimentSummary with both denominator metrics
└── artifacts/
    └── <program_id>/
        ├── original_source.c
        ├── phase_b_augmented.c
        ├── context_report.json
        ├── attempt_1_instrumented.c
        ├── final_instrumented.c
        └── result.json
```


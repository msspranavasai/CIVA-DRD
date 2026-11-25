# Implementation Plan: Phase C Multi-Agent Data Race Detection Pipeline

## 1. Existing Project & Environment Discovery

- **Workspace Root**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline`
- **Virtual Environment**: `.civa_env` (Python `3.14.5`)
- **Installed Packages**:
  - `google-adk==2.13.0`
  - `google-genai==2.34.0`
  - `pydantic==2.14.2`
  - `PyYAML==6.0.3`
  - `click==8.5.0`
  - `python-dotenv==1.2.4`
  - `pycparser==3.12`
  - `aiosqlite==0.22.1`
- **Existing ADK Entrypoint**: `civa/agent.py` (defines `root_agent` using `google.adk.agents.llm_agent.Agent` with model `gemini-4-argon`).
- **Local Compiler Toolchain**:
  - Homebrew LLVM 22.1.6 at `/opt/homebrew/opt/llvm/bin/clang` and `/opt/homebrew/opt/llvm/bin/clang++`
  - OpenMP runtime (`libomp.dylib`) at `/opt/homebrew/opt/llvm/lib/libomp.dylib`
  - OpenMP & OMPT headers (`omp.h`, `ompt.h`, `omp-tools.h`) at `/opt/homebrew/opt/llvm/lib/clang/22/include`
  - Formatter: `/opt/homebrew/opt/llvm/bin/clang-format`
  - Symbolizer: `/opt/homebrew/opt/llvm/bin/llvm-symbolizer` and `/usr/bin/atos`

---

## 2. Architecture Overview

We implement a **hybrid multi-agent architecture**:
- **Google ADK (`google-adk 2.13.0`)** provides four specialized `LlmAgent` (`Agent`) instances with structured Pydantic output schemas, explicit versioned system instructions, and isolated per-program sessions via `InMemorySessionService` (or `DatabaseSessionService` when configured).
- **Deterministic Python Orchestration (`phasec/orchestration/controller.py`)** controls all workflow state transitions, Phase A/B preprocessing, static validation, compilation, `libdrace` detector execution, ground-truth visibility enforcement, bounded repair retries, and JSONL artifact persistence.
- **ADK Root Agent Compatibility (`civa/agent.py` and `agent.py`)**: Preserves compatibility with `adk web` / `adk run` by exposing `root_agent` wired with deterministic Phase C tools (`inspect_program`, `validate_instrumentation`, `compile_program`, `execute_instrumented_program`, `run_phasec_pipeline_tool`) and sub-agents.

```mermaid
flowchart TD
    A["Input Program (Raw Source or Phase B Augmented Source)"] --> B["Phase A/B Integration (phase_b.py)"]
    B --> C["Program Context Agent (ADK LlmAgent)"]
    C --> D["Instrumentation Agent (ADK LlmAgent)"]
    D --> E["Instrumentation Review Agent (ADK LlmAgent)"]
    E --> F["Deterministic Static Validation (validation/*)"]
    F -->|"Validation Failed & Retries Left"| R["Repair Agent (ADK LlmAgent)"]
    F -->|"Valid"| G["Deterministic Compilation (tools/compiler.py)"]
    G -->|"Compile Error & Retries Left"| R
    G -->|"Compiled"| H["Detector Execution with libdrace (tools/executor.py)"]
    H -->|"Runtime Error / Timeout & Retries Left"| R
    H -->|"Completed"| I["Parse Detector Output (tools/detector_parser.py)"]
    I --> J{"Evaluation Mode?"}
    J -->|"Blind Evaluation"| K["Compare with Ground Truth Post-Prediction Only"]
    J -->|"Oracle-Guided & Verdict Mismatch & Retries Left"| R
    R --> E
    K --> L["Persist Artifacts, JSONL Records & Summary Metrics"]
```

---

## 3. Reusable Components & Required Adaptations

1. **`runtime/drace/` (Adapted from `CIVA_latest/drace/src/`)**:
   - Preserve 100% of Rupa's Linux implementation (`drace.hpp`, `drace_c.h`, `drace_c.cpp`, `drace_ompt.cpp`).
   - Add `#ifdef __APPLE__` support so `libdrace.so` builds and runs natively on macOS (`arm64-apple-darwin`) as well as Linux:
     - Mach-O main executable segment bounds (`_dyld_get_image_header`, `LC_SEGMENT_64` `__TEXT`) in `drace_c.cpp`.
     - Stack bounds (`pthread_get_stackaddr_np`, `pthread_get_stacksize_np`) in `drace.hpp`.
     - Portable `pthread_barrier_t` and POSIX unnamed semaphore (`sem_init`/`sem_wait`/`sem_post`) shims on macOS where Darwin's libc omits `pthread_barrier_t` and returns `ENOSYS` for `sem_init`.
     - OpenMP runtime weak/dynamic symbol resolution on macOS (`-Wl,-flat_namespace -Wl,-undefined,dynamic_lookup` or interpose support) so `__kmpc_*`, `omp_*_lock`, `pthread_*`, and OMPT callbacks work seamlessly.
2. **`runtime/pri/` (Adapted from `CIVA_latest/parallel_region_identifier/src/`)**:
   - Preserve 100% of Rupa's Linux implementation (`ompt_init.cpp`, `ompt_callbacks.cpp`, `ompt_util.cpp`, `ompt_globals.hpp`, `ompt_globals.cpp`, `pthread_wrappers.cpp`).
   - Add `#ifdef __APPLE__` fallback in `ompt_util.cpp` and `pthread_wrappers.cpp` using `llvm-symbolizer` / `atos` and standard C++ thread-safe containers when `libdwfl` / `oneapi/tbb` are not installed on macOS, enabling full Phase A execution locally.
3. **`phasec/integrations/phase_b.py` (Adapted from `CIVA_latest/pipeline/retrieve_parallel_region_ids.py`, `tv.py`, `trace_code.py`)**:
   - Reuses Rupa's `PRI` logic (`construct_block`, `fetch`, `analyze`, `analyze_pthreads`, `propagate_to_callees`, `augment_code`), comment stripping that preserves `//phase id:N` (`tv.py`), `clang-format` brace insertion (`{BasedOnStyle: LLVM, InsertBraces: true}`), and Phase B prompt construction (`DATARACE_DETECT`).
   - Replaces hardcoded `/lustre/hdd/LAS/...` paths with configurable isolated working directories.

---

## 4. Multi-Agent Contracts & Schemas (`phasec/models/schemas.py`)

### 4.1 Program Context Agent (`phasec/agents/context_agent.py`)
- **Input**: Phase-augmented source (with line numbers), detected execution model (`openmp`, `pthreads`, `mixed`, `serial`), discovered phase IDs, and `drace_c.h` API specification.
- **Output (`ProgramContextReport`)**:
  - `program_id`: `str`
  - `language`: `Literal["c", "cpp"]`
  - `execution_model`: `Literal["openmp", "pthreads", "mixed", "serial", "unsupported"]`
  - `phase_ids`: `list[int]`
  - `memory_access_sites`: `list[MemoryAccessSite]` (line, variable/expression, access_type `read`/`write`/`atomic_read`/`atomic_write`, address_expr, phase_id, is_shared_candidate, confidence, exemption_reason)
  - `synchronization_sites`: `list[SynchronizationSite]` (line, construct_type, details)
  - `instrumentation_plan`: `list[InstrumentationAction]` (line, call_type, address_expr, tid_expr, phase_id, original_line, placement)
  - `assumptions`: `list[str]`
  - `unsupported_constructs`: `list[str]`
  - `warnings`: `list[str]`

### 4.2 Instrumentation Agent (`phasec/agents/instrumentation_agent.py`)
- **Input**: Phase-augmented source, `ProgramContextReport`, `drace_c.h` API rules, Phase B constraints, compiler constraints.
- **Output (`InstrumentationOutput`)**:
  - `instrumented_source`: `str`
  - `inserted_calls`: `list[InsertedCallRecord]`
  - `preserved_phase_ids`: `list[int]`
  - `unsupported_constructs`: `list[str]`
  - `notes`: `list[str]`

### 4.3 Instrumentation Review Agent (`phasec/agents/review_agent.py`)
- **Input**: Original/phase-augmented source, instrumented source, `ProgramContextReport`, API contracts.
- **Output (`ReviewReport`)**:
  - `review_status`: `Literal["pass", "fail", "needs_repair"]`
  - `issues`: `list[ReviewIssue]` (with stable issue codes: `REV_MISSING_ACCESS`, `REV_INVALID_API`, `REV_PHASE_MISMATCH`, `REV_SEMANTIC_CHANGE`, `REV_SYNC_ALTERED`, `REV_SIDE_EFFECT_IN_ADDR`, `REV_PRIVATE_INSTRUMENTED`, `REV_SYNTAX_RISK`)
  - `suspected_missing_accesses`: `list[str]`
  - `suspected_semantic_changes`: `list[str]`
  - `recommendations`: `list[str]`

### 4.4 Repair Agent (`phasec/agents/repair_agent.py`)
- **Input**: Original/phase-augmented source, latest instrumented source, `ProgramContextReport`, reviewer findings, deterministic validation failures, compiler diagnostics, runtime errors, and (ONLY in `oracle_guided` mode) structured oracle discrepancy feedback, plus bounded repair history summary.
- **Output (`RepairOutput`)**:
  - `repaired_source`: `str`
  - `root_cause`: `str`
  - `changes_made`: `list[str]`
  - `addressed_issue_codes`: `list[str]`
  - `is_unsupported`: `bool`
  - `failure_explanation`: `Optional[str]`

---

## 5. Deterministic Validation & Ground-Truth Policy

### 5.1 Six Validation Categories (`phasec/validation/`)
1. **Compilation Validity (`compiler.py`)**: Compiles with `clang`/`clang++`, links `libdrace.so` and OpenMP/Pthreads, verifies binary exists and is executable.
2. **Runtime Validity (`executor.py`, `detector_parser.py`)**: Executes within timeout and resource limits, captures exit code (`0` vs `80` vs error), stdout, stderr, duration, and multi-run aggregation.
3. **Instrumentation API Correctness (`validation/instrumentation.py`)**: Verifies `#include "drace_c.h"`, valid function names (`drace_read`, `drace_write`, `drace_atomic_read`, `drace_atomic_write`), 4-argument signatures, absence of side-effects (`++`, `--`, assignment) inside `<addr>` arguments, and no instrumentation between an OpenMP `#pragma` and its governed statement.
4. **Phase-ID Preservation (`validation/phase_ids.py`)**: Extracts line-to-phase mappings from the phase-augmented source and verifies that generated `drace_*` calls at corresponding access sites use the preserved phase IDs.
5. **Semantic Preservation (`validation/semantics.py`)**: Checks structural invariants (pragmas, synchronization primitives, thread counts, control-flow headers unchanged) and, when feasible, compares non-race baseline exit code / deterministic stdout against instrumented execution (reporting `VERIFIED`, `UNVERIFIED`, or `VIOLATED`).
6. **Instrumentation Coverage (`validation/coverage.py`)**: Compares required access sites from static inspection + `ProgramContextReport` against actual `drace_*` calls, reporting `required_count`, `instrumented_count`, `exempt_count`, `missing_sites`, `duplicate_sites`, and explicit coverage ratio denominator.

### 5.2 Ground-Truth Isolation Policy
- **`blind_evaluation` Mode**:
  - Ground-truth labels (`expected_label`) are stripped before constructing any agent prompt or state visible to ADK agents.
  - Only compiler errors, deterministic validation failures, review issues, and runtime crashes/timeouts trigger the `RepairAgent`.
  - Ground truth is compared strictly after the final detector verdict is locked.
- **`oracle_guided` Mode**:
  - If the binary executes cleanly (`RACE` or `NO_RACE`) and disagrees with `expected_label`, the controller constructs an `OracleFeedback` object stating the discrepancy without allowing the agent to override the detector directly; the `RepairAgent` must adjust the source instrumentation and re-run compilation and `libdrace` execution.
  - All artifacts and metrics tag `mode="oracle_guided"` separately from `mode="blind_evaluation"`.

---

## 6. Implementation Order

1. **Stage 1**: Complete `docs/REPOSITORY_AUDIT.md` and `docs/IMPLEMENTATION_PLAN.md`.
2. **Stage 2**: Build `runtime/drace/` and `runtime/pri/`, compile `libdrace.so` and `pri.so`, and verify against known OpenMP and Pthreads test programs from `CIVA_latest/tests/`.
3. **Stage 3**: Implement Pydantic schemas (`phasec/models/schemas.py`), configuration loader (`config/default.yaml`), source inspection (`phasec/tools/source_inspection.py`), Phase A/B integration (`phasec/integrations/phase_b.py`), compiler/executor/parser tools (`phasec/tools/`), and the 6 validators (`phasec/validation/`).
4. **Stage 4**: Implement the 4 ADK agents (`phasec/agents/`), versioned prompts (`phasec/prompts/`), ADK runner/session wrapper, and `civa/agent.py` + `agent.py` integration.
5. **Stage 5**: Implement the deterministic workflow controller (`phasec/orchestration/controller.py`), retry policy (`retry_policy.py`), batch runner (`batch_runner.py`), JSONL storage (`phasec/experiments/storage.py`), manifests (`manifests.py`), metrics (`metrics.py`), and CLI (`phasec/cli.py`).
6. **Stage 6**: Implement unit, integration, repair-loop, batch, and end-to-end tests in `tests/`; execute all tests and a real end-to-end smoke batch.
7. **Stage 7**: Complete documentation (`README.md`, `docs/ARCHITECTURE.md`, `docs/INTEGRATION.md`, `docs/EXPERIMENTS.md`, `docs/LIMITATIONS.md`).


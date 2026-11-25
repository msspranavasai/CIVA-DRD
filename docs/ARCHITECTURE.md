# Phase C Multi-Agent Architecture

## 1. Hybrid Design Philosophy

The Phase C pipeline separates **probabilistic code reasoning** (handled by specialized Google ADK LLM agents) from **deterministic systems execution** (handled by Python workflow control, static validators, Clang compilation, and the `libdrace.so` C++ dynamic race detector).

- **Deterministic Python Runtime (`PhaseCPipelineController`)**:
  - Input loading and Phase A (`pri.so`) / Phase B (`//phase id:N` comment preservation) preparation
  - Static 6-category validation
  - Compiler invocation (`clang -fopenmp ... libdrace.so`)
  - Isolated process-group execution (`os.setsid` / `os.killpg`) with hard timeouts
  - Detector output parsing (exit code `80` and `datarace detected at parallel region: <phase> (line <l1> and line <l2>)`)
  - Ground-truth comparison and strict isolation between `blind_evaluation` and `oracle_guided` modes
  - Bounded retry policy and JSON/JSONL artifact persistence
- **Google ADK Agents (`google.adk.agents.Agent`)**:
  - **`ProgramContextAgent`**: Analyzes concurrency model (`openmp`, `pthreads`, `hybrid`), synchronization constructs, shared vs. private variables, phase IDs, and candidate shared accesses.
  - **`InstrumentationAgent`**: Generates `drace_c.h`-instrumented C source code preserving program semantics and `//phase id:N` annotations.
  - **`InstrumentationReviewAgent`**: Audits candidate instrumented code against the `drace_c.h` API contract, phase IDs, semantic invariants, and access coverage before compilation.
  - **`RepairAgent`**: Diagnoses and repairs validation failures, compiler diagnostics, runtime crashes/timeouts, or (in `oracle_guided` mode only) detector discrepancies.

---

## 2. End-to-End Workflow Diagram

```mermaid
flowchart TD
    In["Raw or Phase-B C Source"] --> PhaseAB["Phase A (pri.so) & Phase B Preparation\n(Clean comments, keep //phase id:N)"]
    PhaseAB --> Context["Role 1: ProgramContextAgent (ADK)\nProduce ProgramContextReport"]
    Context --> Inst["Role 2: InstrumentationAgent (ADK)\nGenerate Instrumented C Source"]
    Inst --> Review["Role 3: InstrumentationReviewAgent (ADK)\n+ Pre-Compile Validation (Categories 3-6)"]
    Review -- "Validation Failed" --> RetryCheck{"Retry Policy\nPermits Repair?"}
    Review -- "Approved" --> Compile["Deterministic Compiler Tool\n(Clang + libomp + libdrace.so)"]
    Compile -- "COMPILE_ERROR" --> RetryCheck
    Compile -- "Succeeded" --> Execute["Deterministic Executor Tool\n(Isolated tempdir, process-group timeout)"]
    Execute --> Parse["Detector Parser Tool\n(Exit code 80 -> RACE, 0 -> NO_RACE,\nsignal/non-zero -> RUNTIME_ERROR, timeout -> TIMEOUT)"]
    Parse -- "RUNTIME_ERROR / TIMEOUT" --> RetryCheck
    Parse -- "Conclusive (RACE / NO_RACE)" --> ModeCheck{"Evaluation Mode?"}
    ModeCheck -- "blind_evaluation" --> Persist["Save Artifacts, AttemptRecord,\nand ProgramExperimentResult"]
    ModeCheck -- "oracle_guided\n(Mismatch with Ground Truth)" --> RetryCheck
    ModeCheck -- "oracle_guided\n(Matches Ground Truth)" --> Persist
    RetryCheck -- "Yes" --> Repair["Role 4: RepairAgent (ADK)\nGenerate Repaired Instrumented C Source"]
    Repair --> Review
    RetryCheck -- "No (Budget Exhausted)" --> Persist
```

---

## 3. Session & Process Isolation

1. **ADK Session Isolation**: Every agent invocation in [`phasec/agents/base.py`](file:///Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/phasec/agents/base.py) creates a fresh `InMemorySessionService` and unique `session_id` (`session_<uuid4>`), preventing context contamination across programs or attempts.
2. **Filesystem & Process Isolation**: Every compilation and binary execution runs in its own `tempfile.TemporaryDirectory` with `start_new_session=True`, ensuring child threads/processes are terminated via `os.killpg(..., signal.SIGKILL)` on timeout and `output_log.txt` files never collide.
3. **Ground-Truth Isolation**: [`ProgramWorkflowState`](file:///Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/phasec/orchestration/state.py) stores ground truth in a private attribute (`_ground_truth`) and blocks agent-facing feedback whenever `evaluation_mode == EvaluationMode.BLIND`.


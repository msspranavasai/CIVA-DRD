# Program Summary Report: `P426`

## 1. Program & Ground-Truth Metadata

| Field | Value |
| :--- | :--- |
| **Program ID** | `P426` |
| **Source Path** | `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P426.c` |
| **Concurrency Model** | `pthreads` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt** | `gemini-4-argon` (`v1.0`) |
| **Expected Verdict (Ground Truth)** | `NO_RACE` |
| **Expected Race Location** | `N/A` |
| **What Changed** | N/A |
| **Benchmark Suite** | `SV-COMP` |

## 2. Pipeline Execution & Detection Outcome

| Metric | Value |
| :--- | :--- |
| **First-Attempt Verdict** | `NO_RACE` |
| **Final Verdict** | **`NO_RACE`** |
| **Classification** | **`TN`** |
| **Matches Ground Truth** | `True` |
| **Total Attempts** | `1` (Repairs used: `0`) |
| **Compilation Succeeded** | `True` |
| **6-Category Validation Passed** | `True` |
| **Runtime Completed Validly** | `True` |
| **Total Wall-Clock Duration** | `65.513s` |

### Detected Data Race Events (`libdrace.so`)

- None (`0` race events reported).

## 3. Phase A (`pri.so`) & Phase B Preparation

- **Phase A Dynamic Trace Executed**: `True`
- **Phase B Augmented & Cleaned Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435_inconclusive_v1/artifacts/P426/phase_b_augmented.c`
- **Discovered Phase IDs (`//phase id:N`)**: `[1, 0, 2]`

## 4. Phase C `ProgramContextAgent` Analysis

- **Thread ID Expression**: `drace_tid()`
- **Shared Variables Identified (5)**: `['x', 'y', 'b1', 'b2', 'X']`
- **Private Variables Identified (9)**: `['_', 'y1', 'x1', 'b21', 'y2', 'x2', 'b12', 't1', 't2']`
- **Synchronization Constructs**: `['pthread_mutex_lock', 'pthread_mutex_unlock', 'pthread_create', 'pthread_join']`
- **Parallel Regions (2)**: `pthread_worker` (L25-L94, phases=[1]), `pthread_worker` (L95-L164, phases=[1])
- **Candidate Shared Memory Accesses**: `36`

## 5. Attempt-by-Attempt Orchestration History

| Attempt | Trigger | Review Approved | Validation Passed | Compile Succeeded | Detector Verdict | Classification | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `1` | `initial` | `True` | `True` | `True` | **`NO_RACE`** | `TN` | `0.341s` |

## 6. Saved Artifacts & Logs

- **Final Instrumented Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435_inconclusive_v1/artifacts/P426/attempt_1_instrumented.c`
- **Phase B Augmented Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435_inconclusive_v1/artifacts/P426/phase_b_augmented.c`
- **Original Source Line Map**: `N/A`

# Program Summary Report: `P184`

## 1. Program & Ground-Truth Metadata

| Field | Value |
| :--- | :--- |
| **Program ID** | `P184` |
| **Source Path** | `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P184.c` |
| **Concurrency Model** | `pthreads` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt** | `gemini-4-argon` (`v1.0`) |
| **Expected Verdict (Ground Truth)** | `RACE` |
| **Expected Race Location** | `N/A` |
| **What Changed** | N/A |
| **Benchmark Suite** | `Phoenix` |

## 2. Pipeline Execution & Detection Outcome

| Metric | Value |
| :--- | :--- |
| **First-Attempt Verdict** | `RACE` |
| **Final Verdict** | **`RACE`** |
| **Classification** | **`TP`** |
| **Matches Ground Truth** | `True` |
| **Total Attempts** | `1` (Repairs used: `0`) |
| **Compilation Succeeded** | `True` |
| **6-Category Validation Passed** | `True` |
| **Runtime Completed Validly** | `True` |
| **Total Wall-Clock Duration** | `74.124s` |

### Detected Data Race Events (`libdrace.so`)

| Phase ID | Original Source Access 1 | Original Source Access 2 | Phase B CallIDs | Mapping |
| :--- | :--- | :--- | :--- | :--- |
| `2` | `Phase B line 157 (original location unavailable)` | `Phase B line 156 (original location unavailable)` | `157, 156` | `unavailable_tokens_changed` |

## 3. Phase A (`pri.so`) & Phase B Preparation

- **Phase A Dynamic Trace Executed**: `True`
- **Phase B Augmented & Cleaned Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P184/phase_b_augmented.c`
- **Discovered Phase IDs (`//phase id:N`)**: `[3, 0, 2, 1]`

## 4. Phase C `ProgramContextAgent` Analysis

- **Thread ID Expression**: `drace_tid()`
- **Shared Variables Identified (6)**: `['num_rows', 'num_cols', 'grid_size', 'num_procs', 'next_row', 'mean']`
- **Private Variables Identified (24)**: `['size', 'num', 'ptr', 'envstr', 't', 'argc', 'argv', 'c', 'vals', 'rows', 'cols', 'i', 'j', 'pts', 'arg', 'sum', 'mean_arg', 'k', 'attr', 'tid', 'mean_args', 'rows_per_thread', 'excess', 'curr_row']`
- **Synchronization Constructs**: `['pthread_mutex_init', 'pthread_mutex_lock', 'pthread_mutex_unlock', 'pthread_create', 'pthread_join']`
- **Parallel Regions (2)**: `pthread_worker` (L140-L152, phases=[0]), `pthread_worker` (L153-L172, phases=[2])
- **Candidate Shared Memory Accesses**: `15`

## 5. Attempt-by-Attempt Orchestration History

| Attempt | Trigger | Review Approved | Validation Passed | Compile Succeeded | Detector Verdict | Classification | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `1` | `initial` | `True` | `True` | `True` | **`RACE`** | `TP` | `0.479s` |

## 6. Saved Artifacts & Logs

- **Final Instrumented Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P184/attempt_1_instrumented.c`
- **Phase B Augmented Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P184/phase_b_augmented.c`
- **Original Source Line Map**: `N/A`

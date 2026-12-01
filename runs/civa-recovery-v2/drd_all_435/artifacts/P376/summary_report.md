# Program Summary Report: `P376`

## 1. Program & Ground-Truth Metadata

| Field | Value |
| :--- | :--- |
| **Program ID** | `P376` |
| **Source Path** | `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P376.c` |
| **Concurrency Model** | `pthreads` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt** | `gemini-4-argon` (`v1.0`) |
| **Expected Verdict (Ground Truth)** | `RACE` |
| **Expected Race Location** | `N/A` |
| **What Changed** | N/A |
| **Benchmark Suite** | `Goblint` |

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
| **Total Wall-Clock Duration** | `45.557s` |

### Detected Data Race Events (`libdrace.so`)

| Phase ID | Original Source Access 1 | Original Source Access 2 | Phase B CallIDs | Mapping |
| :--- | :--- | :--- | :--- | :--- |
| `1` | `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P376.c:51` | `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P376.c:20` | `40, 16` | `mapped_original` |

#### Race 1 source excerpts

```c
51:   printf("%d\n", p->datum);
```

```c
20:   A->next->datum++;
```

## 3. Phase A (`pri.so`) & Phase B Preparation

- **Phase A Dynamic Trace Executed**: `True`
- **Phase B Augmented & Cleaned Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P376/phase_b_augmented.c`
- **Discovered Phase IDs (`//phase id:N`)**: `[0, 1, 2]`

## 4. Phase C `ProgramContextAgent` Analysis

- **Thread ID Expression**: `drace_tid()`
- **Shared Variables Identified (7)**: `['A', 'B', 'A->next', 'B->next', 'A->next->datum', 'B->next->datum', 'p->datum']`
- **Private Variables Identified (4)**: `['arg', 't1', 'p', 'x']`
- **Synchronization Constructs**: `['pthread_mutex_lock', 'pthread_mutex_unlock', 'pthread_create', 'pthread_join']`
- **Parallel Regions (2)**: `pthread_worker` (L14-L22, phases=[1]), `pthread_main_concurrent` (L33-L42, phases=[1])
- **Candidate Shared Memory Accesses**: `14`

## 5. Attempt-by-Attempt Orchestration History

| Attempt | Trigger | Review Approved | Validation Passed | Compile Succeeded | Detector Verdict | Classification | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `1` | `initial` | `True` | `True` | `True` | **`RACE`** | `TP` | `0.282s` |

## 6. Saved Artifacts & Logs

- **Final Instrumented Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P376/attempt_1_instrumented.c`
- **Phase B Augmented Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P376/phase_b_augmented.c`
- **Original Source Line Map**: `N/A`

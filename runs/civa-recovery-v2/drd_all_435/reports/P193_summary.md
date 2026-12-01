# Program Summary Report: `P193`

## 1. Program & Ground-Truth Metadata

| Field | Value |
| :--- | :--- |
| **Program ID** | `P193` |
| **Source Path** | `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P193.c` |
| **Concurrency Model** | `openmp` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt** | `gemini-4-argon` (`v1.0`) |
| **Expected Verdict (Ground Truth)** | `RACE` |
| **Expected Race Location** | `N/A` |
| **What Changed** | N/A |
| **Benchmark Suite** | `LLVM (latest)` |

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
| **Total Wall-Clock Duration** | `36.903s` |

### Detected Data Race Events (`libdrace.so`)

| Phase ID | Original Source Access 1 | Original Source Access 2 | Phase B CallIDs | Mapping |
| :--- | :--- | :--- | :--- | :--- |
| `1` | `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P193.c:67` | `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P193.c:67` | `50, 50` | `mapped_original` |

#### Race 1 source excerpts

```c
67:       global++;
```

```c
67:       global++;
```

## 3. Phase A (`pri.so`) & Phase B Preparation

- **Phase A Dynamic Trace Executed**: `True`
- **Phase B Augmented & Cleaned Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P193/phase_b_augmented.c`
- **Discovered Phase IDs (`//phase id:N`)**: `[0, 1, 2, 3]`

## 4. Phase C `ProgramContextAgent` Analysis

- **Thread ID Expression**: `omp_get_thread_num()`
- **Shared Variables Identified (4)**: `['global', 'err', 'chunk', 'sched0']`
- **Private Variables Identified (9)**: `['i', 'tid', 'n_outer_set', 'n_outer_get', 'c_outer', 'n_inner_set', 'n_inner_get', 'c_inner_set', 'c_inner_get']`
- **Synchronization Constructs**: `['omp_atomic', 'omp_barrier', 'omp_for']`
- **Parallel Regions (2)**: `omp_parallel` (L40-L80, phases=[0, 1, 2, 3]), `omp_parallel` (L52-L74, phases=[1, 2, 3])
- **Candidate Shared Memory Accesses**: `2`

## 5. Attempt-by-Attempt Orchestration History

| Attempt | Trigger | Review Approved | Validation Passed | Compile Succeeded | Detector Verdict | Classification | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `1` | `initial` | `True` | `True` | `True` | **`RACE`** | `TP` | `0.413s` |

## 6. Saved Artifacts & Logs

- **Final Instrumented Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P193/attempt_1_instrumented.c`
- **Phase B Augmented Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P193/phase_b_augmented.c`
- **Original Source Line Map**: `N/A`

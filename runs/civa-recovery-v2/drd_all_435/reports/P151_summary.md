# Program Summary Report: `P151`

## 1. Program & Ground-Truth Metadata

| Field | Value |
| :--- | :--- |
| **Program ID** | `P151` |
| **Source Path** | `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P151.c` |
| **Concurrency Model** | `pthreads` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt** | `gemini-4-argon` (`v1.0`) |
| **Expected Verdict (Ground Truth)** | `RACE` |
| **Expected Race Location** | `N/A` |
| **What Changed** | N/A |
| **Benchmark Suite** | `SCTBench` |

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
| **Total Wall-Clock Duration** | `53.542s` |

### Detected Data Race Events (`libdrace.so`)

| Phase ID | Original Source Access 1 | Original Source Access 2 | Phase B CallIDs | Mapping |
| :--- | :--- | :--- | :--- | :--- |
| `1` | `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P151.c:17` | `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P151.c:16` | `12, 11` | `mapped_original` |

#### Race 1 source excerpts

```c
17:     tab[h] = new_val;
```

```c
16:   if (tab[h] == val) {
```

## 3. Phase A (`pri.so`) & Phase B Preparation

- **Phase A Dynamic Trace Executed**: `True`
- **Phase B Augmented & Cleaned Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P151/phase_b_augmented.c`
- **Discovered Phase IDs (`//phase id:N`)**: `[1, 0, 2]`

## 4. Phase C `ProgramContextAgent` Analysis

- **Thread ID Expression**: `drace_tid()`
- **Shared Variables Identified (1)**: `['table']`
- **Private Variables Identified (9)**: `['h', 'val', 'new_val', 'ret_val', 'arg', 'tid', 'm', 'w', 'i']`
- **Synchronization Constructs**: `['pthread_create', 'pthread_join']`
- **Parallel Regions (1)**: `pthread_worker` (L17-L32, phases=[1])
- **Candidate Shared Memory Accesses**: `0`

## 5. Attempt-by-Attempt Orchestration History

| Attempt | Trigger | Review Approved | Validation Passed | Compile Succeeded | Detector Verdict | Classification | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `1` | `initial` | `True` | `True` | `True` | **`RACE`** | `TP` | `0.620s` |

## 6. Saved Artifacts & Logs

- **Final Instrumented Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P151/attempt_1_instrumented.c`
- **Phase B Augmented Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P151/phase_b_augmented.c`
- **Original Source Line Map**: `N/A`

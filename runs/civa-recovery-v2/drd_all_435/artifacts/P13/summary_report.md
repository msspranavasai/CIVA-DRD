# Program Summary Report: `P13`

## 1. Program & Ground-Truth Metadata

| Field | Value |
| :--- | :--- |
| **Program ID** | `P13` |
| **Source Path** | `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P13.c` |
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
| **Total Wall-Clock Duration** | `47.421s` |

### Detected Data Race Events (`libdrace.so`)

| Phase ID | Original Source Access 1 | Original Source Access 2 | Phase B CallIDs | Mapping |
| :--- | :--- | :--- | :--- | :--- |
| `1` | `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P13.c:152` | `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P13.c:152` | `129, 129` | `mapped_original` |

#### Race 1 source excerpts

```c
152:     { sum = sum + sum0; }
```

```c
152:     { sum = sum + sum0; }
```

## 3. Phase A (`pri.so`) & Phase B Preparation

- **Phase A Dynamic Trace Executed**: `True`
- **Phase B Augmented & Cleaned Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P13/phase_b_augmented.c`
- **Discovered Phase IDs (`//phase id:N`)**: `[0, 1, 2, 3, 4]`

## 4. Phase C `ProgramContextAgent` Analysis

- **Thread ID Expression**: `omp_get_thread_num()`
- **Shared Variables Identified (6)**: `['sum', 'known_sum', 'iter', 'data', 'size', 'my_random']`
- **Private Variables Identified (5)**: `['i', 'sum0', 'myvalue', 'rank', 'num_failed']`
- **Synchronization Constructs**: `['omp_for', 'omp_master', 'omp_barrier']`
- **Parallel Regions (4)**: `omp_parallel` (L121-L131, phases=[0, 1]), `omp_parallel` (L137-L144, phases=[2]), `omp_parallel` (L148-L153, phases=[3]), `omp_parallel` (L154-L162, phases=[4])
- **Candidate Shared Memory Accesses**: `10`

## 5. Attempt-by-Attempt Orchestration History

| Attempt | Trigger | Review Approved | Validation Passed | Compile Succeeded | Detector Verdict | Classification | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `1` | `initial` | `True` | `True` | `True` | **`RACE`** | `TP` | `0.371s` |

## 6. Saved Artifacts & Logs

- **Final Instrumented Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P13/attempt_1_instrumented.c`
- **Phase B Augmented Source**: `/Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/runs/drd_all_435/artifacts/P13/phase_b_augmented.c`
- **Original Source Line Map**: `N/A`

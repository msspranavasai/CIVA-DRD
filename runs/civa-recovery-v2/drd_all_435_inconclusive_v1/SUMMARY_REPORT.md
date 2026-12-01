# Experiment Summary Report: `drd_all_435_inconclusive_v1`

## 1. Experiment Configuration & Aggregate Metrics

| Metric | Value |
| :--- | :--- |
| **Experiment ID** | `drd_all_435_inconclusive_v1` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt Version** | `gemini-4-argon` (`v1.0`) |
| **Total Programs Evaluated** | `31` (OpenMP: `19`, Pthreads: `11`) |
| **First-Attempt Compile Success** | `25/31` (`80.65%`) |
| **Final Compile Success** | `26/31` (`83.87%`) |
| **6-Category Validation Pass Rate** | `25/31` (`80.65%`) |
| **Runtime Execution Success Rate** | `24/31` (`77.42%`) |
| **Timeout Count** | `2` (`6.45%`) |
| **Average Attempts / Program** | `1.61` (Average repairs: `0.61`) |
| **Generated At (UTC)** | `2026-12-01T02:53:06.774435+00:00` |

## 2. Classification & Accuracy Metrics (Both Denominators)

| Stage & Denominator | Total | Labeled | TP | TN | FP | FN | Inconclusive | Accuracy | Precision | Recall | F1 Score |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **First Attempt (`all_programs`)** | 31 | 31 | 3 | 16 | 3 | 0 | 9 | `0.6129` | `0.5000` | `0.5000` | `0.5000` |
| **First Attempt (`executable_programs`)** | 22 | 22 | 3 | 16 | 3 | 0 | 0 | `0.8636` | `0.5000` | `1.0000` | `0.6667` |
| **Final Attempt (`all_programs`)** | 31 | 31 | **3** | **18** | **3** | **0** | **7** | **`0.6774`** | **`0.5000`** | **`0.5000`** | **`0.5000`** |
| **Final Attempt (`executable_programs`)** | 24 | 24 | **3** | **18** | **3** | **0** | **0** | **`0.8750`** | **`0.5000`** | **`1.0000`** | **`0.6667`** |

## 3. Per-Program Results Table

| ID | File | Model | Ground Truth | First Verdict | Final Verdict | Class | Attempts | Detected Race Locations | Benchmark | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `P21` | `P21.c` | `openmp` | `RACE` | `TIMEOUT` | **`TIMEOUT`** | **`INCONCLUSIVE`** | `3` | `-` | `Proxy` | `532.45s` |
| `P55` | `P55.c` | `openmp` | `NO_RACE` | `TIMEOUT` | **`TIMEOUT`** | **`INCONCLUSIVE`** | `3` | `-` | `OpenMP Examples` | `428.70s` |
| `P57` | `P57.c` | `openmp` | `NO_RACE` | `TIMEOUT` | **`NO_RACE`** | **`TN`** | `3` | `-` | `PolyBench` | `481.78s` |
| `P62` | `P62.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`VALIDATION_ERROR`** | **`INCONCLUSIVE`** | `3` | `-` | `NAS` | `1099.57s` |
| `P73` | `P73.cpp` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Proxy` | `302.17s` |
| `P83` | `P83.cpp` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `LLVM (latest)` | `24.96s` |
| `P84` | `P84.c` | `openmp` | `NO_RACE` | `RACE` | **`RACE`** | **`FP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P84.c:10 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P84.c:10` | `OpenMP Examples` | `44.51s` |
| `P111` | `P111.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `LLVM tasking` | `57.49s` |
| `P129` | `P129.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP Examples` | `33.59s` |
| `P130` | `P130.c` | `openmp` | `NO_RACE` | `RACE` | **`RACE`** | **`FP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P130.c:29 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P130.c:29` | `OpenMP Examples` | `43.92s` |
| `P138` | `P138.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`VALIDATION_ERROR`** | **`INCONCLUSIVE`** | `4` | `-` | `BOTS` | `1983.95s` |
| `P152` | `P152.cpp` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `LLVM tasking` | `99.07s` |
| `P172` | `P172.cpp` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`COMPILE_ERROR`** | **`INCONCLUSIVE`** | `4` | `-` | `Proxy` | `947.56s` |
| `P175` | `P175.c` | `openmp` | `NO_RACE` | `RACE` | **`RACE`** | **`FP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P175.c:167 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P175.c:165` | `KASTORS` | `116.82s` |
| `P196` | `P196.c` | `hybrid` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 2: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P196.c:147 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P196.c:147` | `LLVM (latest)` | `25.90s` |
| `P205` | `P205.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP Examples` | `40.98s` |
| `P272` | `P272.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `31.64s` |
| `P276` | `P276.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`VALIDATION_ERROR`** | **`INCONCLUSIVE`** | `3` | `-` | `OpenMP V&V` | `65.76s` |
| `P288` | `P288.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `2` | `-` | `OpenMP V&V` | `54.93s` |
| `P293` | `P293.c` | `pthreads` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P293.c:27 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P293.c:40` | `Goblint` | `21.12s` |
| `P309` | `P309.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `17.42s` |
| `P310` | `P310.c` | `openmp` | `NO_RACE` | `COMPILE_ERROR` | **`COMPILE_ERROR`** | **`INCONCLUSIVE`** | `3` | `-` | `OpenMP V&V` | `240.37s` |
| `P316` | `P316.c` | `pthreads` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P316.c:18 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P316.c:31` | `Goblint` | `18.46s` |
| `P318` | `P318.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP V&V` | `34.36s` |
| `P333` | `P333.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `18.84s` |
| `P334` | `P334.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `20.42s` |
| `P356` | `P356.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `26.50s` |
| `P395` | `P395.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `21.05s` |
| `P404` | `P404.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `22.92s` |
| `P423` | `P423.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `15.23s` |
| `P426` | `P426.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `SV-COMP` | `65.51s` |

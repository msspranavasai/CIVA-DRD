# Experiment Summary Report: `drd_native_compatibility_replay_v1`

## 1. Experiment Configuration & Aggregate Metrics

| Metric | Value |
| :--- | :--- |
| **Experiment ID** | `drd_native_compatibility_replay_v1` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt Version** | `gemini-4-argon` (`v1.0`) |
| **Total Programs Evaluated** | `15` (OpenMP: `4`, Pthreads: `10`) |
| **First-Attempt Compile Success** | `15/15` (`100.00%`) |
| **Final Compile Success** | `15/15` (`100.00%`) |
| **6-Category Validation Pass Rate** | `15/15` (`100.00%`) |
| **Runtime Execution Success Rate** | `15/15` (`100.00%`) |
| **Timeout Count** | `0` (`0.00%`) |
| **Average Attempts / Program** | `1.00` (Average repairs: `0.00`) |
| **Generated At (UTC)** | `2026-11-30T20:54:01.905955+00:00` |

## 2. Classification & Accuracy Metrics (Both Denominators)

| Stage & Denominator | Total | Labeled | TP | TN | FP | FN | Inconclusive | Accuracy | Precision | Recall | F1 Score |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **First Attempt (`all_programs`)** | 15 | 15 | 3 | 11 | 1 | 0 | 0 | `0.9333` | `0.7500` | `1.0000` | `0.8571` |
| **First Attempt (`executable_programs`)** | 15 | 15 | 3 | 11 | 1 | 0 | 0 | `0.9333` | `0.7500` | `1.0000` | `0.8571` |
| **Final Attempt (`all_programs`)** | 15 | 15 | **3** | **11** | **1** | **0** | **0** | **`0.9333`** | **`0.7500`** | **`1.0000`** | **`0.8571`** |
| **Final Attempt (`executable_programs`)** | 15 | 15 | **3** | **11** | **1** | **0** | **0** | **`0.9333`** | **`0.7500`** | **`1.0000`** | **`0.8571`** |

## 3. Per-Program Results Table

| ID | File | Model | Ground Truth | First Verdict | Final Verdict | Class | Attempts | Detected Race Locations | Benchmark | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `P129` | `P129.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP Examples` | `0.30s` |
| `P196` | `P196.c` | `hybrid` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 2: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P196.c:147 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P196.c:147` | `LLVM (latest)` | `0.32s` |
| `P205` | `P205.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP Examples` | `0.30s` |
| `P272` | `P272.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `0.30s` |
| `P293` | `P293.c` | `pthreads` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P293.c:27 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P293.c:40` | `Goblint` | `0.35s` |
| `P309` | `P309.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `0.32s` |
| `P316` | `P316.c` | `pthreads` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P316.c:18 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P316.c:31` | `Goblint` | `0.30s` |
| `P318` | `P318.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP V&V` | `0.32s` |
| `P334` | `P334.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `0.32s` |
| `P356` | `P356.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `0.38s` |
| `P395` | `P395.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `0.32s` |
| `P404` | `P404.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `0.31s` |
| `P423` | `P423.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Goblint` | `0.32s` |
| `P426` | `P426.c` | `pthreads` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `SV-COMP` | `0.31s` |
| `P84` | `P84.c` | `openmp` | `NO_RACE` | `RACE` | **`RACE`** | **`FP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P84.c:10 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P84.c:10` | `OpenMP Examples` | `0.30s` |

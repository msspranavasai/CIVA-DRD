# Experiment Summary Report: `drd_checkpoint_v3_combined_verified`

## 1. Experiment Configuration & Aggregate Metrics

| Metric | Value |
| :--- | :--- |
| **Experiment ID** | `drd_checkpoint_v3_combined_verified` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt Version** | `gemini-4-argon` (`v1.0`) |
| **Total Programs Evaluated** | `3` (OpenMP: `3`, Pthreads: `0`) |
| **First-Attempt Compile Success** | `3/3` (`100.00%`) |
| **Final Compile Success** | `3/3` (`100.00%`) |
| **6-Category Validation Pass Rate** | `3/3` (`100.00%`) |
| **Runtime Execution Success Rate** | `3/3` (`100.00%`) |
| **Timeout Count** | `0` (`0.00%`) |
| **Average Attempts / Program** | `1.00` (Average repairs: `0.00`) |
| **Generated At (UTC)** | `2026-12-01T06:27:02.661309+00:00` |

## 2. Classification & Accuracy Metrics (Both Denominators)

| Stage & Denominator | Total | Labeled | TP | TN | FP | FN | Inconclusive | Accuracy | Precision | Recall | F1 Score |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **First Attempt (`all_programs`)** | 3 | 3 | 2 | 1 | 0 | 0 | 0 | `1.0000` | `1.0000` | `1.0000` | `1.0000` |
| **First Attempt (`executable_programs`)** | 3 | 3 | 2 | 1 | 0 | 0 | 0 | `1.0000` | `1.0000` | `1.0000` | `1.0000` |
| **Final Attempt (`all_programs`)** | 3 | 3 | **2** | **1** | **0** | **0** | **0** | **`1.0000`** | **`1.0000`** | **`1.0000`** | **`1.0000`** |
| **Final Attempt (`executable_programs`)** | 3 | 3 | **2** | **1** | **0** | **0** | **0** | **`1.0000`** | **`1.0000`** | **`1.0000`** | **`1.0000`** |

## 3. Per-Program Results Table

| ID | File | Model | Ground Truth | First Verdict | Final Verdict | Class | Attempts | Detected Race Locations | Benchmark | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `P172` | `P172.cpp` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 32: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P172.cpp:2578 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P172.cpp:2577` | `Proxy` | `42.38s` |
| `P276` | `P276.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP V&V` | `0.31s` |
| `P62` | `P62.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P62.c:461 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P62.c:497` | `NAS` | `1.02s` |

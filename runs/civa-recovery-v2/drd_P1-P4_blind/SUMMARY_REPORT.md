# Experiment Summary Report: `drd_P1-P4_blind`

## 1. Experiment Configuration & Aggregate Metrics

| Metric | Value |
| :--- | :--- |
| **Experiment ID** | `drd_P1-P4_blind` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt Version** | `gemini-4-argon` (`v1.0`) |
| **Total Programs Evaluated** | `4` (OpenMP: `4`, Pthreads: `0`) |
| **First-Attempt Compile Success** | `4/4` (`100.00%`) |
| **Final Compile Success** | `4/4` (`100.00%`) |
| **6-Category Validation Pass Rate** | `4/4` (`100.00%`) |
| **Runtime Execution Success Rate** | `4/4` (`100.00%`) |
| **Timeout Count** | `0` (`0.00%`) |
| **Average Attempts / Program** | `1.00` (Average repairs: `0.00`) |
| **Generated At (UTC)** | `2026-11-30T18:06:16.738964+00:00` |

## 2. Classification & Accuracy Metrics (Both Denominators)

| Stage & Denominator | Total | Labeled | TP | TN | FP | FN | Inconclusive | Accuracy | Precision | Recall | F1 Score |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **First Attempt (`all_programs`)** | 4 | 4 | 1 | 2 | 1 | 0 | 0 | `0.7500` | `0.5000` | `1.0000` | `0.6667` |
| **First Attempt (`executable_programs`)** | 4 | 4 | 1 | 2 | 1 | 0 | 0 | `0.7500` | `0.5000` | `1.0000` | `0.6667` |
| **Final Attempt (`all_programs`)** | 4 | 4 | **1** | **2** | **1** | **0** | **0** | **`0.7500`** | **`0.5000`** | **`1.0000`** | **`0.6667`** |
| **Final Attempt (`executable_programs`)** | 4 | 4 | **1** | **2** | **1** | **0** | **0** | **`0.7500`** | **`0.5000`** | **`1.0000`** | **`0.6667`** |

## 3. Per-Program Results Table

| ID | File | Model | Ground Truth | First Verdict | Final Verdict | Class | Attempts | Detected Race Locations | Benchmark | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `P1` | `P1.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `LLVM (latest)` | `133.29s` |
| `P2` | `P2.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP Examples` | `20.90s` |
| `P3` | `P3.c` | `openmp` | `NO_RACE` | `RACE` | **`RACE`** | **`FP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P3.c:188 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P3.c:175` | `LLVM tasking` | `63.66s` |
| `P4` | `P4.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P4.c:41 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P4.c:49` | `Archer` | `0.71s` |

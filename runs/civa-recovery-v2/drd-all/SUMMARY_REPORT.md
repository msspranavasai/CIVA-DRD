# Experiment Summary Report: `drd-all`

## 1. Experiment Configuration & Aggregate Metrics

| Metric | Value |
| :--- | :--- |
| **Experiment ID** | `drd-all` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt Version** | `gemini-4-argon` (`v1.1-windowed`) |
| **Total Programs Evaluated** | `4` (OpenMP: `4`, Pthreads: `0`) |
| **First-Attempt Compile Success** | `2/4` (`50.00%`) |
| **Final Compile Success** | `3/4` (`75.00%`) |
| **6-Category Validation Pass Rate** | `2/4` (`50.00%`) |
| **Runtime Execution Success Rate** | `2/4` (`50.00%`) |
| **Timeout Count** | `1` (`25.00%`) |
| **Average Attempts / Program** | `1.25` (Average repairs: `0.25`) |
| **Generated At (UTC)** | `2026-11-30T17:29:10.870749+00:00` |

## 2. Classification & Accuracy Metrics (Both Denominators)

| Stage & Denominator | Total | Labeled | TP | TN | FP | FN | Inconclusive | Accuracy | Precision | Recall | F1 Score |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **First Attempt (`all_programs`)** | 4 | 4 | 1 | 1 | 0 | 0 | 2 | `0.5000` | `1.0000` | `1.0000` | `1.0000` |
| **First Attempt (`executable_programs`)** | 2 | 2 | 1 | 1 | 0 | 0 | 0 | `1.0000` | `1.0000` | `1.0000` | `1.0000` |
| **Final Attempt (`all_programs`)** | 4 | 4 | **1** | **1** | **0** | **0** | **2** | **`0.5000`** | **`1.0000`** | **`1.0000`** | **`1.0000`** |
| **Final Attempt (`executable_programs`)** | 2 | 2 | **1** | **1** | **0** | **0** | **0** | **`1.0000`** | **`1.0000`** | **`1.0000`** | **`1.0000`** |

## 3. Per-Program Results Table

| ID | File | Model | Ground Truth | First Verdict | Final Verdict | Class | Attempts | Detected Race Locations | Benchmark | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `P1` | `P1.c` | `openmp` | `NO_RACE` | `COMPILE_ERROR` | **`COMPILE_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `LLVM (latest)` | `0.23s` |
| `P2` | `P2.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP Examples` | `17.75s` |
| `P3` | `P3.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`TIMEOUT`** | **`INCONCLUSIVE`** | `2` | `-` | `LLVM tasking` | `153.44s` |
| `P4` | `P4.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P4.c:41 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P4.c:49` | `Archer` | `30.85s` |

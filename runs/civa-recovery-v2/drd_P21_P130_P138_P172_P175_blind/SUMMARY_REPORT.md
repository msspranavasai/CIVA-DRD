# Experiment Summary Report: `drd_P21_P130_P138_P172_P175_blind`

## 1. Experiment Configuration & Aggregate Metrics

| Metric | Value |
| :--- | :--- |
| **Experiment ID** | `drd_P21_P130_P138_P172_P175_blind` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt Version** | `gemini-4-argon` (`v1.1-windowed`) |
| **Total Programs Evaluated** | `5` (OpenMP: `5`, Pthreads: `0`) |
| **First-Attempt Compile Success** | `2/5` (`40.00%`) |
| **Final Compile Success** | `5/5` (`100.00%`) |
| **6-Category Validation Pass Rate** | `1/5` (`20.00%`) |
| **Runtime Execution Success Rate** | `1/5` (`20.00%`) |
| **Timeout Count** | `3` (`60.00%`) |
| **Average Attempts / Program** | `2.20` (Average repairs: `1.20`) |
| **Generated At (UTC)** | `2026-11-30T16:43:12.866497+00:00` |

## 2. Classification & Accuracy Metrics (Both Denominators)

| Stage & Denominator | Total | Labeled | TP | TN | FP | FN | Inconclusive | Accuracy | Precision | Recall | F1 Score |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **First Attempt (`all_programs`)** | 5 | 5 | 0 | 0 | 0 | 0 | 5 | `0.0000` | `0.0000` | `0.0000` | `0.0000` |
| **First Attempt (`executable_programs`)** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | `0.0000` | `0.0000` | `0.0000` | `0.0000` |
| **Final Attempt (`all_programs`)** | 5 | 5 | **1** | **0** | **0** | **0** | **4** | **`0.2000`** | **`1.0000`** | **`0.5000`** | **`0.6667`** |
| **Final Attempt (`executable_programs`)** | 1 | 1 | **1** | **0** | **0** | **0** | **0** | **`1.0000`** | **`1.0000`** | **`1.0000`** | **`1.0000`** |

## 3. Per-Program Results Table

| ID | File | Model | Ground Truth | First Verdict | Final Verdict | Class | Attempts | Detected Race Locations | Benchmark | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `P21` | `P21.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`TIMEOUT`** | **`INCONCLUSIVE`** | `2` | `-` | `Proxy` | `286.83s` |
| `P130` | `P130.c` | `openmp` | `NO_RACE` | `RUNTIME_ERROR` | **`RUNTIME_ERROR`** | **`INCONCLUSIVE`** | `3` | `-` | `OpenMP Examples` | `45.05s` |
| `P138` | `P138.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`TIMEOUT`** | **`INCONCLUSIVE`** | `3` | `-` | `BOTS` | `52.93s` |
| `P172` | `P172.cpp` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 32: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P172.cpp:2578 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P172.cpp:2577` | `Proxy` | `98.41s` |
| `P175` | `P175.c` | `openmp` | `NO_RACE` | `TIMEOUT` | **`TIMEOUT`** | **`INCONCLUSIVE`** | `1` | `-` | `KASTORS` | `59.12s` |

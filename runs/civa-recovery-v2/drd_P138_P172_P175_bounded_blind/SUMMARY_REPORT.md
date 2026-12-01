# Experiment Summary Report: `drd_P138_P172_P175_bounded_blind`

## 1. Experiment Configuration & Aggregate Metrics

| Metric | Value |
| :--- | :--- |
| **Experiment ID** | `drd_P138_P172_P175_bounded_blind` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt Version** | `gemini-4-argon` (`v1.1-windowed`) |
| **Total Programs Evaluated** | `3` (OpenMP: `3`, Pthreads: `0`) |
| **First-Attempt Compile Success** | `1/3` (`33.33%`) |
| **Final Compile Success** | `3/3` (`100.00%`) |
| **6-Category Validation Pass Rate** | `3/3` (`100.00%`) |
| **Runtime Execution Success Rate** | `3/3` (`100.00%`) |
| **Timeout Count** | `0` (`0.00%`) |
| **Average Attempts / Program** | `2.00` (Average repairs: `1.00`) |
| **Generated At (UTC)** | `2026-11-30T16:45:14.114476+00:00` |

## 2. Classification & Accuracy Metrics (Both Denominators)

| Stage & Denominator | Total | Labeled | TP | TN | FP | FN | Inconclusive | Accuracy | Precision | Recall | F1 Score |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **First Attempt (`all_programs`)** | 3 | 3 | 0 | 1 | 0 | 0 | 2 | `0.3333` | `0.0000` | `0.0000` | `0.0000` |
| **First Attempt (`executable_programs`)** | 1 | 1 | 0 | 1 | 0 | 0 | 0 | `1.0000` | `0.0000` | `0.0000` | `0.0000` |
| **Final Attempt (`all_programs`)** | 3 | 3 | **1** | **2** | **0** | **0** | **0** | **`1.0000`** | **`1.0000`** | **`1.0000`** | **`1.0000`** |
| **Final Attempt (`executable_programs`)** | 3 | 3 | **1** | **2** | **0** | **0** | **0** | **`1.0000`** | **`1.0000`** | **`1.0000`** | **`1.0000`** |

## 3. Per-Program Results Table

| ID | File | Model | Ground Truth | First Verdict | Final Verdict | Class | Attempts | Detected Race Locations | Benchmark | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `P138` | `P138.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `3` | `-` | `BOTS` | `6.54s` |
| `P172` | `P172.cpp` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 32: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P172.cpp:2578 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P172.cpp:2577` | `Proxy` | `39.11s` |
| `P175` | `P175.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `KASTORS` | `16.79s` |

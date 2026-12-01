# Experiment Summary Report: `drd`

## 1. Experiment Configuration & Aggregate Metrics

| Metric | Value |
| :--- | :--- |
| **Experiment ID** | `drd` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt Version** | `gemini-4-argon` (`v1.1-windowed`) |
| **Total Programs Evaluated** | `2` (OpenMP: `2`, Pthreads: `0`) |
| **First-Attempt Compile Success** | `1/2` (`50.00%`) |
| **Final Compile Success** | `1/2` (`50.00%`) |
| **6-Category Validation Pass Rate** | `1/2` (`50.00%`) |
| **Runtime Execution Success Rate** | `1/2` (`50.00%`) |
| **Timeout Count** | `0` (`0.00%`) |
| **Average Attempts / Program** | `1.00` (Average repairs: `0.00`) |
| **Generated At (UTC)** | `2026-11-30T17:24:28.357627+00:00` |

## 2. Classification & Accuracy Metrics (Both Denominators)

| Stage & Denominator | Total | Labeled | TP | TN | FP | FN | Inconclusive | Accuracy | Precision | Recall | F1 Score |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **First Attempt (`all_programs`)** | 2 | 2 | 0 | 1 | 0 | 0 | 1 | `0.5000` | `0.0000` | `0.0000` | `0.0000` |
| **First Attempt (`executable_programs`)** | 1 | 1 | 0 | 1 | 0 | 0 | 0 | `1.0000` | `0.0000` | `0.0000` | `0.0000` |
| **Final Attempt (`all_programs`)** | 2 | 2 | **0** | **1** | **0** | **0** | **1** | **`0.5000`** | **`0.0000`** | **`0.0000`** | **`0.0000`** |
| **Final Attempt (`executable_programs`)** | 1 | 1 | **0** | **1** | **0** | **0** | **0** | **`1.0000`** | **`0.0000`** | **`0.0000`** | **`0.0000`** |

## 3. Per-Program Results Table

| ID | File | Model | Ground Truth | First Verdict | Final Verdict | Class | Attempts | Detected Race Locations | Benchmark | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `P1` | `P1.c` | `openmp` | `NO_RACE` | `COMPILE_ERROR` | **`COMPILE_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `LLVM (latest)` | `0.24s` |
| `P2` | `P2.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP Examples` | `14.29s` |

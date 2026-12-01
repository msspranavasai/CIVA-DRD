# Experiment Summary Report: `drd_P172_checkpoint_completed_20261130`

## 1. Experiment Configuration & Aggregate Metrics

| Metric | Value |
| :--- | :--- |
| **Experiment ID** | `drd_P172_checkpoint_completed_20261130` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt Version** | `gemini-4-argon` (`v1.1-windowed`) |
| **Total Programs Evaluated** | `1` (OpenMP: `1`, Pthreads: `0`) |
| **First-Attempt Compile Success** | `0/1` (`0.00%`) |
| **Final Compile Success** | `1/1` (`100.00%`) |
| **6-Category Validation Pass Rate** | `1/1` (`100.00%`) |
| **Runtime Execution Success Rate** | `1/1` (`100.00%`) |
| **Timeout Count** | `0` (`0.00%`) |
| **Average Attempts / Program** | `3.00` (Average repairs: `2.00`) |
| **Generated At (UTC)** | `2026-11-30T15:40:04.418876+00:00` |

## 2. Classification & Accuracy Metrics (Both Denominators)

| Stage & Denominator | Total | Labeled | TP | TN | FP | FN | Inconclusive | Accuracy | Precision | Recall | F1 Score |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **First Attempt (`all_programs`)** | 1 | 1 | 0 | 0 | 0 | 0 | 1 | `0.0000` | `0.0000` | `0.0000` | `0.0000` |
| **First Attempt (`executable_programs`)** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | `0.0000` | `0.0000` | `0.0000` | `0.0000` |
| **Final Attempt (`all_programs`)** | 1 | 1 | **1** | **0** | **0** | **0** | **0** | **`1.0000`** | **`1.0000`** | **`1.0000`** | **`1.0000`** |
| **Final Attempt (`executable_programs`)** | 1 | 1 | **1** | **0** | **0** | **0** | **0** | **`1.0000`** | **`1.0000`** | **`1.0000`** | **`1.0000`** |

## 3. Per-Program Results Table

| ID | File | Model | Ground Truth | First Verdict | Final Verdict | Class | Attempts | Detected Race Locations | Benchmark | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `P172` | `P172.cpp` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `3` | `phase 32: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P172.cpp:2577 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P172.cpp:2578` | `Proxy` | `199.98s` |

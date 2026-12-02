# Experiment Summary Report: `dataracebench_retry109_20261201_175151`

## 1. Experiment Configuration & Aggregate Metrics

| Metric | Value |
| :--- | :--- |
| **Experiment ID** | `dataracebench_retry109_20261201_175151` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt Version** | `gemini-4-argon` (`v1.0`) |
| **Total Programs Evaluated** | `109` (OpenMP: `106`, Pthreads: `0`) |
| **First-Attempt Compile Success** | `92/109` (`84.40%`) |
| **Final Compile Success** | `104/109` (`95.41%`) |
| **6-Category Validation Pass Rate** | `104/109` (`95.41%`) |
| **Runtime Execution Success Rate** | `104/109` (`95.41%`) |
| **Timeout Count** | `0` (`0.00%`) |
| **Average Attempts / Program** | `1.15` (Average repairs: `0.15`) |
| **Generated At (UTC)** | `2026-12-02T02:24:36.212806+00:00` |

## 2. Classification & Accuracy Metrics (Both Denominators)

| Stage & Denominator | Total | Labeled | TP | TN | FP | FN | Inconclusive | Accuracy | Precision | Recall | F1 Score |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **First Attempt (`all_programs`)** | 106 | 106 | 32 | 48 | 4 | 8 | 14 | `0.7547` | `0.8889` | `0.6531` | `0.7529` |
| **First Attempt (`executable_programs`)** | 92 | 92 | 32 | 48 | 4 | 8 | 0 | `0.8696` | `0.8889` | `0.8000` | `0.8421` |
| **Final Attempt (`all_programs`)** | 109 | 109 | **38** | **52** | **5** | **9** | **5** | **`0.8257`** | **`0.8837`** | **`0.7755`** | **`0.8261`** |
| **Final Attempt (`executable_programs`)** | 104 | 104 | **38** | **52** | **5** | **9** | **0** | **`0.8654`** | **`0.8837`** | **`0.8085`** | **`0.8444`** |

## 3. Per-Program Results Table

| ID | File | Model | Ground Truth | First Verdict | Final Verdict | Class | Attempts | Detected Race Locations | Benchmark | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `DRB041` | `DRB041.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `181.36s` |
| `DRB042` | `DRB042.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `186.15s` |
| `DRB056` | `DRB056.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `180.97s` |
| `DRB084` | `DRB084.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB084.c:{59,61} & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB084.c:{59,61}` | `N/A` | `26.48s` |
| `DRB085` | `DRB085.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `22.84s` |
| `DRB086` | `DRB086.cpp` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`VALIDATION_ERROR`** | **`INCONCLUSIVE`** | `3` | `-` | `N/A` | `49.00s` |
| `DRB087` | `DRB087.cpp` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`VALIDATION_ERROR`** | **`INCONCLUSIVE`** | `3` | `-` | `N/A` | `49.73s` |
| `DRB088` | `DRB088.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB088.c:{61,63} & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB088.c:{61,63}` | `N/A` | `21.03s` |
| `DRB089` | `DRB089.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB089.c:73 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB089.c:73` | `N/A` | `19.50s` |
| `DRB090` | `DRB090.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB090.c:73 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB090.c:73` | `N/A` | `33.13s` |
| `DRB091` | `DRB091.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `20.38s` |
| `DRB092` | `DRB092.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB092.c:68 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB092.c:68` | `N/A` | `29.30s` |
| `DRB093` | `DRB093.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `19.37s` |
| `DRB094` | `DRB094.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `26.79s` |
| `DRB095` | `DRB095.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB095.c:69 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB095.c:69` | `N/A` | `33.45s` |
| `DRB096` | `DRB096.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `23.23s` |
| `DRB097` | `DRB097.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `34.45s` |
| `DRB098` | `DRB098.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `20.23s` |
| `DRB099` | `DRB099.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `22.50s` |
| `DRB100` | `DRB100.cpp` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `38.05s` |
| `DRB101` | `DRB101.cpp` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `22.58s` |
| `DRB102` | `DRB102.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `37.48s` |
| `DRB103` | `DRB103.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `20.67s` |
| `DRB104` | `DRB104.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `26.72s` |
| `DRB105` | `DRB105.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `47.86s` |
| `DRB106` | `DRB106.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB106.c:65 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB106.c:63` | `N/A` | `29.01s` |
| `DRB108` | `DRB108.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `23.41s` |
| `DRB109` | `DRB109.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB109.c:56 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB109.c:56` | `N/A` | `19.47s` |
| `DRB110` | `DRB110.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `21.82s` |
| `DRB111` | `DRB111.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB111.c:70 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB111.c:70` | `N/A` | `28.77s` |
| `DRB112` | `DRB112.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `2` | `-` | `N/A` | `37.65s` |
| `DRB113` | `DRB113.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `27.01s` |
| `DRB114` | `DRB114.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB114.c:66 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB114.c:66` | `N/A` | `38.01s` |
| `DRB115` | `DRB115.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB115.c:66 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB115.c:66` | `N/A` | `24.17s` |
| `DRB116` | `DRB116.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB116.c:66 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB116.c:66` | `N/A` | `26.90s` |
| `DRB117` | `DRB117.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 2: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB117.c:47 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB117.c:41` | `N/A` | `31.64s` |
| `DRB118` | `DRB118.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `43.59s` |
| `DRB119` | `DRB119.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB119.c:31-32 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB119.c:31-32` | `N/A` | `60.04s` |
| `DRB120` | `DRB120.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `27.86s` |
| `DRB121` | `DRB121.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `28.24s` |
| `DRB122` | `DRB122.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `25.83s` |
| `DRB123` | `DRB123.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB123.c:30 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB123.c:30` | `N/A` | `21.63s` |
| `DRB124` | `DRB124.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0 (Phase B lines 11 & 9; original source unavailable)` | `N/A` | `23.54s` |
| `DRB125` | `DRB125.c` | `openmp` | `NO_RACE` | `RACE` | **`RACE`** | **`FP`** | `1` | `phase 1 (Phase B lines 9 & 11; original source unavailable)` | `N/A` | `18.92s` |
| `DRB126` | `DRB126.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `36.74s` |
| `DRB127` | `DRB127.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`RACE`** | **`FP`** | `2` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB127.c:34 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB127.c:39` | `N/A` | `55.54s` |
| `DRB128` | `DRB128.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `21.27s` |
| `DRB130` | `DRB130.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `21.89s` |
| `DRB131` | `DRB131.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB131.c:28 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB131.c:34` | `N/A` | `40.32s` |
| `DRB132` | `DRB132.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `2` | `-` | `N/A` | `39.65s` |
| `DRB133` | `DRB133.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `2` | `-` | `N/A` | `40.81s` |
| `DRB134` | `DRB134.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB134.c:28 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB134.c:34` | `N/A` | `43.46s` |
| `DRB135` | `DRB135.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `35.84s` |
| `DRB136` | `DRB136.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB136.c:26 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB136.c:34` | `N/A` | `37.50s` |
| `DRB137` | `DRB137.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `21.02s` |
| `DRB138` | `DRB138.c` | `openmp` | `RACE` | `NO_RACE` | **`NO_RACE`** | **`FN`** | `1` | `-` | `N/A` | `23.19s` |
| `DRB139` | `DRB139.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `18.06s` |
| `DRB140` | `DRB140.c` | `openmp` | `RACE` | `NO_RACE` | **`NO_RACE`** | **`FN`** | `1` | `-` | `N/A` | `34.53s` |
| `DRB141` | `DRB141.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `22.22s` |
| `DRB142` | `DRB142.c` | `openmp` | `RACE` | `NO_RACE` | **`NO_RACE`** | **`FN`** | `1` | `-` | `N/A` | `31.13s` |
| `DRB143` | `DRB143.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `25.88s` |
| `DRB144` | `DRB144.c` | `openmp` | `RACE` | `NO_RACE` | **`NO_RACE`** | **`FN`** | `1` | `-` | `N/A` | `25.60s` |
| `DRB145` | `DRB145.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `46.96s` |
| `DRB146` | `DRB146.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `22.13s` |
| `DRB147` | `DRB147.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `20.23s` |
| `DRB149` | `DRB149.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `25.42s` |
| `DRB150` | `DRB150.c` | `openmp` | `RACE` | `NO_RACE` | **`NO_RACE`** | **`FN`** | `1` | `-` | `N/A` | `22.34s` |
| `DRB151` | `DRB151.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB151.c:26 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB151.c:26` | `N/A` | `19.98s` |
| `DRB152` | `DRB152.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `37.18s` |
| `DRB153` | `DRB153.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB153.c:28 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB153.c:28` | `N/A` | `21.86s` |
| `DRB154` | `DRB154.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `44.62s` |
| `DRB155` | `DRB155.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `19.14s` |
| `DRB156` | `DRB156.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB156.c:28 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB156.c:28` | `N/A` | `21.18s` |
| `DRB157` | `DRB157.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB157.c:33 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB157.c:33` | `N/A` | `20.16s` |
| `DRB158` | `DRB158.c` | `openmp` | `NO_RACE` | `RACE` | **`RACE`** | **`FP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB158.c:35 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB158.c:45` | `N/A` | `26.59s` |
| `DRB159` | `DRB159.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `27.01s` |
| `DRB160` | `DRB160.c` | `openmp` | `RACE` | `NO_RACE` | **`NO_RACE`** | **`FN`** | `1` | `-` | `N/A` | `24.82s` |
| `DRB161` | `DRB161.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB161.c:33 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB161.c:33` | `N/A` | `28.06s` |
| `DRB162` | `DRB162.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `35.67s` |
| `DRB163` | `DRB163.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `35.69s` |
| `DRB164` | `DRB164.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB164.c:35 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB164.c:35` | `N/A` | `22.66s` |
| `DRB165` | `DRB165.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB165.c:28 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB165.c:33` | `N/A` | `38.95s` |
| `DRB167` | `DRB167.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `2` | `-` | `N/A` | `40.69s` |
| `DRB168` | `DRB168.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB168.c:28 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB168.c:33` | `N/A` | `38.79s` |
| `DRB169` | `DRB169.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB169.c:38 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB169.c:38` | `N/A` | `27.95s` |
| `DRB170` | `DRB170.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `21.05s` |
| `DRB171` | `DRB171.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `24.73s` |
| `DRB172` | `DRB172.c` | `openmp` | `NO_RACE` | `RACE` | **`RACE`** | **`FP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB172.c:29 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB172.c:33` | `N/A` | `25.41s` |
| `DRB173` | `DRB173.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB173.c:30 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB173.c:36` | `N/A` | `27.40s` |
| `DRB174` | `DRB174.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `43.45s` |
| `DRB175` | `DRB175.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB175.c:28 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB175.c:28` | `N/A` | `22.81s` |
| `DRB176` | `DRB176.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `31.49s` |
| `DRB177` | `DRB177.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB177.c:29 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB177.c:25` | `N/A` | `29.37s` |
| `DRB178` | `DRB178.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`FN`** | `2` | `-` | `N/A` | `38.60s` |
| `DRB179` | `DRB179.c` | `openmp` | `RACE` | `NO_RACE` | **`NO_RACE`** | **`FN`** | `1` | `-` | `N/A` | `20.59s` |
| `DRB180` | `DRB180.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB180.c:60 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB180.c:60` | `N/A` | `59.94s` |
| `DRB181` | `DRB181.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB181.c:173 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB181.c:135` | `N/A` | `59.94s` |
| `DRB182` | `DRB182.c` | `openmp` | `NO_RACE` | `RACE` | **`RACE`** | **`FP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB182.c:24 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB182.c:36` | `N/A` | `24.75s` |
| `DRB183` | `DRB183.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB183.c:26 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB183.c:34` | `N/A` | `27.55s` |
| `DRB184` | `DRB184.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `37.79s` |
| `DRB185` | `DRB185.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `-` | `N/A` | `34.00s` |
| `DRB186` | `DRB186.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `60.09s` |
| `DRB187` | `DRB187.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB187.c:39 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB187.c:51` | `N/A` | `27.23s` |
| `DRB188` | `DRB188.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `35.51s` |
| `DRB189` | `DRB189.c` | `openmp` | `RACE` | `NO_RACE` | **`NO_RACE`** | **`FN`** | `1` | `-` | `N/A` | `147.30s` |
| `DRB205` | `DRB205.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `25.42s` |
| `DRB206` | `DRB206.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB206.c:33 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB206.c:33` | `N/A` | `27.79s` |
| `DRB207` | `DRB207.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB207.c:33 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB207.c:33` | `N/A` | `24.59s` |
| `DRB208` | `DRB208.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `25.61s` |

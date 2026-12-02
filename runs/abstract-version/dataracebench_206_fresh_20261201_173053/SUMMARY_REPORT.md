# Experiment Summary Report: `dataracebench_206_fresh_20261201_173053`

## 1. Experiment Configuration & Aggregate Metrics

| Metric | Value |
| :--- | :--- |
| **Experiment ID** | `dataracebench_206_fresh_20261201_173053` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt Version** | `gemini-4-argon` (`v1.0`) |
| **Total Programs Evaluated** | `206` (OpenMP: `97`, Pthreads: `0`) |
| **First-Attempt Compile Success** | `89/206` (`43.20%`) |
| **Final Compile Success** | `97/206` (`47.09%`) |
| **6-Category Validation Pass Rate** | `97/206` (`47.09%`) |
| **Runtime Execution Success Rate** | `97/206` (`47.09%`) |
| **Timeout Count** | `0` (`0.00%`) |
| **Average Attempts / Program** | `1.05` (Average repairs: `0.05`) |
| **Generated At (UTC)** | `2026-12-02T01:46:43.887984+00:00` |

## 2. Classification & Accuracy Metrics (Both Denominators)

| Stage & Denominator | Total | Labeled | TP | TN | FP | FN | Inconclusive | Accuracy | Precision | Recall | F1 Score |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **First Attempt (`all_programs`)** | 97 | 97 | 44 | 38 | 1 | 6 | 8 | `0.8454` | `0.9778` | `0.8302` | `0.8980` |
| **First Attempt (`executable_programs`)** | 89 | 89 | 44 | 38 | 1 | 6 | 0 | `0.9213` | `0.9778` | `0.8800` | `0.9263` |
| **Final Attempt (`all_programs`)** | 206 | 206 | **46** | **42** | **2** | **7** | **109** | **`0.4272`** | **`0.9583`** | **`0.4510`** | **`0.6133`** |
| **Final Attempt (`executable_programs`)** | 97 | 97 | **46** | **42** | **2** | **7** | **0** | **`0.9072`** | **`0.9583`** | **`0.8679`** | **`0.9109`** |

## 3. Per-Program Results Table

| ID | File | Model | Ground Truth | First Verdict | Final Verdict | Class | Attempts | Detected Race Locations | Benchmark | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `DRB001` | `DRB001.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB001.c:64 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB001.c:64` | `N/A` | `23.00s` |
| `DRB002` | `DRB002.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB002.c:67 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB002.c:67` | `N/A` | `23.89s` |
| `DRB003` | `DRB003.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB003.c:67 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB003.c:67` | `N/A` | `28.47s` |
| `DRB004` | `DRB004.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB004.c:70 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB004.c:70` | `N/A` | `30.73s` |
| `DRB005` | `DRB005.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB005.c:129 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB005.c:128` | `N/A` | `37.52s` |
| `DRB006` | `DRB006.c` | `openmp` | `RACE` | `NO_RACE` | **`NO_RACE`** | **`FN`** | `1` | `-` | `N/A` | `34.38s` |
| `DRB007` | `DRB007.c` | `openmp` | `RACE` | `NO_RACE` | **`NO_RACE`** | **`FN`** | `1` | `-` | `N/A` | `32.84s` |
| `DRB008` | `DRB008.c` | `openmp` | `RACE` | `NO_RACE` | **`NO_RACE`** | **`FN`** | `1` | `-` | `N/A` | `34.27s` |
| `DRB009` | `DRB009.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB009.c:59 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB009.c:59` | `N/A` | `22.61s` |
| `DRB010` | `DRB010.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB010.c:63 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB010.c:63` | `N/A` | `24.21s` |
| `DRB011` | `DRB011.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB011.c:74 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB011.c:74` | `N/A` | `27.60s` |
| `DRB012` | `DRB012.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB012.c:74 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB012.c:74` | `N/A` | `25.06s` |
| `DRB013` | `DRB013.c` | `openmp` | `RACE` | `NO_RACE` | **`NO_RACE`** | **`FN`** | `1` | `-` | `N/A` | `24.50s` |
| `DRB014` | `DRB014.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB014.c:75 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB014.c:75` | `N/A` | `23.05s` |
| `DRB015` | `DRB015.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB015.c:80 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB015.c:80` | `N/A` | `21.11s` |
| `DRB016` | `DRB016.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB016.c:73 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB016.c:74` | `N/A` | `25.79s` |
| `DRB017` | `DRB017.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB017.c:71 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB017.c:72` | `N/A` | `27.03s` |
| `DRB018` | `DRB018.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB018.c:73 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB018.c:73` | `N/A` | `30.51s` |
| `DRB019` | `DRB019.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB019.c:73 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB019.c:73` | `N/A` | `28.87s` |
| `DRB020` | `DRB020.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB020.c:65 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB020.c:65` | `N/A` | `28.24s` |
| `DRB021` | `DRB021.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB021.c:70 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB021.c:70` | `N/A` | `43.70s` |
| `DRB022` | `DRB022.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB022.c:72 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB022.c:72` | `N/A` | `24.16s` |
| `DRB023` | `DRB023.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB023.c:58 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB023.c:60` | `N/A` | `19.58s` |
| `DRB024` | `DRB024.c` | `openmp` | `RACE` | `NO_RACE` | **`NO_RACE`** | **`FN`** | `1` | `-` | `N/A` | `24.65s` |
| `DRB025` | `DRB025.c` | `openmp` | `RACE` | `NO_RACE` | **`NO_RACE`** | **`FN`** | `1` | `-` | `N/A` | `20.26s` |
| `DRB026` | `DRB026.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB026.c:64 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB026.c:64` | `N/A` | `29.87s` |
| `DRB027` | `DRB027.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB027.c:61 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB027.c:63` | `N/A` | `25.47s` |
| `DRB028` | `DRB028.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB028.c:65 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB028.c:65` | `N/A` | `30.18s` |
| `DRB029` | `DRB029.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB029.c:64 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB029.c:64` | `N/A` | `22.86s` |
| `DRB030` | `DRB030.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB030.c:68 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB030.c:68` | `N/A` | `21.19s` |
| `DRB031` | `DRB031.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB031.c:66 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB031.c:66` | `N/A` | `28.04s` |
| `DRB032` | `DRB032.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB032.c:69 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB032.c:69` | `N/A` | `25.90s` |
| `DRB033` | `DRB033.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB033.c:64 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB033.c:64` | `N/A` | `26.26s` |
| `DRB034` | `DRB034.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB034.c:66 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB034.c:66` | `N/A` | `22.37s` |
| `DRB035` | `DRB035.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB035.c:66 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB035.c:67` | `N/A` | `27.49s` |
| `DRB036` | `DRB036.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB036.c:68 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB036.c:67` | `N/A` | `27.69s` |
| `DRB037` | `DRB037.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB037.c:63 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB037.c:63` | `N/A` | `27.68s` |
| `DRB038` | `DRB038.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB038.c:65 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB038.c:65` | `N/A` | `34.37s` |
| `DRB039` | `DRB039.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB039.c:62 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB039.c:62` | `N/A` | `22.08s` |
| `DRB040` | `DRB040.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB040.c:63 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB040.c:63` | `N/A` | `22.53s` |
| `DRB041` | `DRB041.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `91.16s` |
| `DRB042` | `DRB042.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `96.09s` |
| `DRB043` | `DRB043.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `159.80s` |
| `DRB044` | `DRB044.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `190.89s` |
| `DRB045` | `DRB045.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `17.85s` |
| `DRB046` | `DRB046.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `24.03s` |
| `DRB047` | `DRB047.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `22.16s` |
| `DRB048` | `DRB048.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `24.65s` |
| `DRB049` | `DRB049.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`RACE`** | **`FP`** | `2` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB049.c:72 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB049.c:72` | `N/A` | `37.00s` |
| `DRB050` | `DRB050.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `39.98s` |
| `DRB051` | `DRB051.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `24.70s` |
| `DRB052` | `DRB052.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `30.28s` |
| `DRB053` | `DRB053.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `21.40s` |
| `DRB054` | `DRB054.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `24.11s` |
| `DRB055` | `DRB055.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `2` | `-` | `N/A` | `138.15s` |
| `DRB056` | `DRB056.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `90.92s` |
| `DRB057` | `DRB057.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `36.93s` |
| `DRB058` | `DRB058.c` | `openmp` | `NO_RACE` | `RACE` | **`RACE`** | **`FP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB058.c:112 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB058.c:117-118` | `N/A` | `55.45s` |
| `DRB059` | `DRB059.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `3` | `-` | `N/A` | `58.37s` |
| `DRB060` | `DRB060.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `28.35s` |
| `DRB061` | `DRB061.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `26.29s` |
| `DRB062` | `DRB062.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `28.00s` |
| `DRB063` | `DRB063.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `26.92s` |
| `DRB064` | `DRB064.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `27.25s` |
| `DRB065` | `DRB065.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `135.69s` |
| `DRB066` | `DRB066.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `24.95s` |
| `DRB067` | `DRB067.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `45.42s` |
| `DRB068` | `DRB068.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `20.79s` |
| `DRB069` | `DRB069.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `29.31s` |
| `DRB070` | `DRB070.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `18.29s` |
| `DRB071` | `DRB071.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `23.36s` |
| `DRB072` | `DRB072.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `25.17s` |
| `DRB073` | `DRB073.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB073.c:61 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB073.c:61` | `N/A` | `37.94s` |
| `DRB074` | `DRB074.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB074.c:71 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB074.c:60` | `N/A` | `28.29s` |
| `DRB075` | `DRB075.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB075.c:60 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB075.c:64` | `N/A` | `21.84s` |
| `DRB076` | `DRB076.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `47.26s` |
| `DRB077` | `DRB077.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `24.72s` |
| `DRB078` | `DRB078.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `33.10s` |
| `DRB079` | `DRB079.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `63.41s` |
| `DRB080` | `DRB080.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB080.c:67 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB080.c:67` | `N/A` | `30.75s` |
| `DRB081` | `DRB081.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `21.59s` |
| `DRB082` | `DRB082.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB082.c:57 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB082.c:57` | `N/A` | `38.06s` |
| `DRB083` | `DRB083.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `2` | `-` | `N/A` | `40.92s` |
| `DRB084` | `DRB084.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `6.60s` |
| `DRB085` | `DRB085.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.48s` |
| `DRB086` | `DRB086.cpp` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.75s` |
| `DRB087` | `DRB087.cpp` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.68s` |
| `DRB088` | `DRB088.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.39s` |
| `DRB089` | `DRB089.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.42s` |
| `DRB090` | `DRB090.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.55s` |
| `DRB091` | `DRB091.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.47s` |
| `DRB092` | `DRB092.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.49s` |
| `DRB093` | `DRB093.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.43s` |
| `DRB094` | `DRB094.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.43s` |
| `DRB095` | `DRB095.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.53s` |
| `DRB096` | `DRB096.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.52s` |
| `DRB097` | `DRB097.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.55s` |
| `DRB098` | `DRB098.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.36s` |
| `DRB099` | `DRB099.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.45s` |
| `DRB100` | `DRB100.cpp` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.47s` |
| `DRB101` | `DRB101.cpp` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.53s` |
| `DRB102` | `DRB102.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.50s` |
| `DRB103` | `DRB103.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.46s` |
| `DRB104` | `DRB104.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.51s` |
| `DRB105` | `DRB105.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.76s` |
| `DRB106` | `DRB106.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.47s` |
| `DRB107` | `DRB107.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `27.08s` |
| `DRB108` | `DRB108.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.43s` |
| `DRB109` | `DRB109.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.47s` |
| `DRB110` | `DRB110.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.42s` |
| `DRB111` | `DRB111.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.44s` |
| `DRB112` | `DRB112.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.45s` |
| `DRB113` | `DRB113.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.47s` |
| `DRB114` | `DRB114.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.45s` |
| `DRB115` | `DRB115.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.44s` |
| `DRB116` | `DRB116.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.41s` |
| `DRB117` | `DRB117.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.52s` |
| `DRB118` | `DRB118.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.43s` |
| `DRB119` | `DRB119.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.43s` |
| `DRB120` | `DRB120.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.52s` |
| `DRB121` | `DRB121.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.53s` |
| `DRB122` | `DRB122.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.43s` |
| `DRB123` | `DRB123.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.45s` |
| `DRB124` | `DRB124.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.40s` |
| `DRB125` | `DRB125.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.50s` |
| `DRB126` | `DRB126.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.52s` |
| `DRB127` | `DRB127.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.53s` |
| `DRB128` | `DRB128.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.43s` |
| `DRB129` | `DRB129.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`FN`** | `3` | `-` | `N/A` | `51.30s` |
| `DRB130` | `DRB130.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.40s` |
| `DRB131` | `DRB131.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.46s` |
| `DRB132` | `DRB132.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.46s` |
| `DRB133` | `DRB133.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.46s` |
| `DRB134` | `DRB134.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.48s` |
| `DRB135` | `DRB135.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.50s` |
| `DRB136` | `DRB136.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.51s` |
| `DRB137` | `DRB137.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.44s` |
| `DRB138` | `DRB138.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.45s` |
| `DRB139` | `DRB139.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.50s` |
| `DRB140` | `DRB140.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.52s` |
| `DRB141` | `DRB141.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.57s` |
| `DRB142` | `DRB142.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.41s` |
| `DRB143` | `DRB143.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.41s` |
| `DRB144` | `DRB144.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.51s` |
| `DRB145` | `DRB145.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.48s` |
| `DRB146` | `DRB146.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.44s` |
| `DRB147` | `DRB147.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.51s` |
| `DRB148` | `DRB148.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB148.c:34 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB148.c:31` | `N/A` | `24.75s` |
| `DRB149` | `DRB149.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.52s` |
| `DRB150` | `DRB150.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.51s` |
| `DRB151` | `DRB151.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.52s` |
| `DRB152` | `DRB152.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.53s` |
| `DRB153` | `DRB153.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.51s` |
| `DRB154` | `DRB154.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.49s` |
| `DRB155` | `DRB155.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.49s` |
| `DRB156` | `DRB156.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.51s` |
| `DRB157` | `DRB157.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.59s` |
| `DRB158` | `DRB158.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.41s` |
| `DRB159` | `DRB159.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.59s` |
| `DRB160` | `DRB160.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.53s` |
| `DRB161` | `DRB161.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.54s` |
| `DRB162` | `DRB162.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.51s` |
| `DRB163` | `DRB163.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.53s` |
| `DRB164` | `DRB164.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.52s` |
| `DRB165` | `DRB165.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.50s` |
| `DRB166` | `DRB166.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `2` | `-` | `N/A` | `39.55s` |
| `DRB167` | `DRB167.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.52s` |
| `DRB168` | `DRB168.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.52s` |
| `DRB169` | `DRB169.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.49s` |
| `DRB170` | `DRB170.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.51s` |
| `DRB171` | `DRB171.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.45s` |
| `DRB172` | `DRB172.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.62s` |
| `DRB173` | `DRB173.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.52s` |
| `DRB174` | `DRB174.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.55s` |
| `DRB175` | `DRB175.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.43s` |
| `DRB176` | `DRB176.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.50s` |
| `DRB177` | `DRB177.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.52s` |
| `DRB178` | `DRB178.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.49s` |
| `DRB179` | `DRB179.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.52s` |
| `DRB180` | `DRB180.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.57s` |
| `DRB181` | `DRB181.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.61s` |
| `DRB182` | `DRB182.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.46s` |
| `DRB183` | `DRB183.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.52s` |
| `DRB184` | `DRB184.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.43s` |
| `DRB185` | `DRB185.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.42s` |
| `DRB186` | `DRB186.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.43s` |
| `DRB187` | `DRB187.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.43s` |
| `DRB188` | `DRB188.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.47s` |
| `DRB189` | `DRB189.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `120.28s` |
| `DRB190` | `DRB190.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `24.00s` |
| `DRB192` | `DRB192.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `26.53s` |
| `DRB193` | `DRB193.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB193.c:30 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB193.c:40` | `N/A` | `27.82s` |
| `DRB194` | `DRB194.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `27.95s` |
| `DRB196` | `DRB196.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `30.72s` |
| `DRB197` | `DRB197.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB197.c:38 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB197.c:38` | `N/A` | `30.09s` |
| `DRB198` | `DRB198.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `31.37s` |
| `DRB199` | `DRB199.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB199.c:43 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB199.c:33` | `N/A` | `27.72s` |
| `DRB200` | `DRB200.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `23.88s` |
| `DRB201` | `DRB201.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB201.c:42 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB201.c:35` | `N/A` | `17.64s` |
| `DRB202` | `DRB202.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB202.c:30 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB202.c:30` | `N/A` | `24.39s` |
| `DRB203` | `DRB203.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `N/A` | `22.50s` |
| `DRB204` | `DRB204.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB204.c:33 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/dataracebench/DRB204.c:33` | `N/A` | `24.82s` |
| `DRB205` | `DRB205.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.48s` |
| `DRB206` | `DRB206.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.46s` |
| `DRB207` | `DRB207.c` | `serial` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.43s` |
| `DRB208` | `DRB208.c` | `serial` | `NO_RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `N/A` | `0.44s` |

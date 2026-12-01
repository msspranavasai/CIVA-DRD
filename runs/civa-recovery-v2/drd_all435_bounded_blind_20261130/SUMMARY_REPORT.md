# Experiment Summary Report: `drd_all435_bounded_blind_20261130`

## 1. Experiment Configuration & Aggregate Metrics

| Metric | Value |
| :--- | :--- |
| **Experiment ID** | `drd_all435_bounded_blind_20261130` |
| **Evaluation Mode** | `blind_evaluation` |
| **Model / Prompt Version** | `gemini-4-argon` (`v1.1-windowed`) |
| **Total Programs Evaluated** | `61` (OpenMP: `58`, Pthreads: `3`) |
| **First-Attempt Compile Success** | `32/61` (`52.46%`) |
| **Final Compile Success** | `49/61` (`80.33%`) |
| **6-Category Validation Pass Rate** | `45/61` (`73.77%`) |
| **Runtime Execution Success Rate** | `45/61` (`73.77%`) |
| **Timeout Count** | `4` (`6.56%`) |
| **Average Attempts / Program** | `1.48` (Average repairs: `0.48`) |
| **Generated At (UTC)** | `2026-11-30T17:22:16.266201+00:00` |

## 2. Classification & Accuracy Metrics (Both Denominators)

| Stage & Denominator | Total | Labeled | TP | TN | FP | FN | Inconclusive | Accuracy | Precision | Recall | F1 Score |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **First Attempt (`all_programs`)** | 61 | 61 | 17 | 13 | 0 | 0 | 31 | `0.4918` | `1.0000` | `0.5312` | `0.6939` |
| **First Attempt (`executable_programs`)** | 30 | 30 | 17 | 13 | 0 | 0 | 0 | `1.0000` | `1.0000` | `1.0000` | `1.0000` |
| **Final Attempt (`all_programs`)** | 61 | 61 | **25** | **19** | **1** | **0** | **16** | **`0.7213`** | **`0.9615`** | **`0.7812`** | **`0.8621`** |
| **Final Attempt (`executable_programs`)** | 45 | 45 | **25** | **19** | **1** | **0** | **0** | **`0.9778`** | **`0.9615`** | **`1.0000`** | **`0.9804`** |

## 3. Per-Program Results Table

| ID | File | Model | Ground Truth | First Verdict | Final Verdict | Class | Attempts | Detected Race Locations | Benchmark | Duration |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `P1` | `P1.c` | `openmp` | `NO_RACE` | `COMPILE_ERROR` | **`COMPILE_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `LLVM (latest)` | `0.22s` |
| `P2` | `P2.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP Examples` | `26.18s` |
| `P3` | `P3.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`TIMEOUT`** | **`INCONCLUSIVE`** | `2` | `-` | `LLVM tasking` | `158.32s` |
| `P4` | `P4.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P4.c:41 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P4.c:49` | `Archer` | `28.74s` |
| `P5` | `P5.cpp` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `4` | `-` | `Rodinia` | `172.60s` |
| `P6` | `P6.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`VALIDATION_ERROR`** | **`INCONCLUSIVE`** | `3` | `-` | `LLVM tasking` | `62.60s` |
| `P7` | `P7.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`VALIDATION_ERROR`** | **`INCONCLUSIVE`** | `3` | `-` | `LLVM tasking` | `91.86s` |
| `P8` | `P8.c` | `openmp` | `NO_RACE` | `COMPILE_ERROR` | **`COMPILE_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `LLVM (latest)` | `0.22s` |
| `P9` | `P9.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `LLVM (latest)` | `24.57s` |
| `P10` | `P10.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P10.c:142 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P10.c:142` | `LLVM (latest)` | `39.92s` |
| `P11` | `P11.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `LLVM tasking` | `44.73s` |
| `P12` | `P12.c` | `pthreads` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P12.c:31 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P12.c:67` | `SCTBench` | `45.12s` |
| `P13` | `P13.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P13.c:152 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P13.c:152` | `LLVM (latest)` | `54.29s` |
| `P14` | `P14.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P14.c:142 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P14.c:142` | `LLVM (latest)` | `41.24s` |
| `P15` | `P15.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P15.c:10 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P15.c:8` | `OpenMP Examples` | `36.32s` |
| `P16` | `P16.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P16.c:142 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P16.c:142` | `LLVM (latest)` | `69.52s` |
| `P17` | `P17.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`VALIDATION_ERROR`** | **`INCONCLUSIVE`** | `3` | `-` | `LLVM tasking` | `79.13s` |
| `P18` | `P18.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P18.c:142 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P18.c:162` | `LLVM (latest)` | `45.37s` |
| `P19` | `P19.c` | `openmp` | `RACE` | `AGENT_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `NAS` | `300.01s` |
| `P20` | `P20.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Archer` | `20.79s` |
| `P21` | `P21.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`TIMEOUT`** | **`INCONCLUSIVE`** | `2` | `-` | `Proxy` | `133.48s` |
| `P22` | `P22.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P22.c:38 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P22.c:50` | `Archer tests` | `112.35s` |
| `P23` | `P23.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `LLVM (latest)` | `53.14s` |
| `P24` | `P24.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP Examples` | `24.24s` |
| `P25` | `P25.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`VALIDATION_ERROR`** | **`INCONCLUSIVE`** | `3` | `-` | `PolyBench` | `214.97s` |
| `P26` | `P26.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`AGENT_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `Proxy` | `300.01s` |
| `P27` | `P27.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP Examples` | `51.63s` |
| `P28` | `P28.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P28.c:130 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P28.c:131` | `LLVM (latest)` | `34.22s` |
| `P29` | `P29.c` | `pthreads` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P29.c:14 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P29.c:25` | `SCTBench` | `27.16s` |
| `P30` | `P30.cpp` | `openmp` | `NO_RACE` | `COMPILE_ERROR` | **`COMPILE_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `Rodinia` | `0.56s` |
| `P31` | `P31.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P31.c:14 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P31.c:14` | `OpenMP Examples` | `38.55s` |
| `P32` | `P32.c` | `openmp` | `NO_RACE` | `COMPILE_ERROR` | **`COMPILE_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `LLVM (latest)` | `0.21s` |
| `P33` | `P33.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP Examples` | `14.90s` |
| `P34` | `P34.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Archer tests` | `24.50s` |
| `P35` | `P35.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P35.c:7 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P35.c:10` | `OpenMP Examples` | `36.48s` |
| `P36` | `P36.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P36.c:9 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P36.c:9` | `OpenMP Examples` | `30.27s` |
| `P37` | `P37.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP Examples` | `20.71s` |
| `P38` | `P38.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `2` | `-` | `OpenMP Examples` | `42.18s` |
| `P39` | `P39.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P39.c:140 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P39.c:140` | `LLVM (latest)` | `38.49s` |
| `P40` | `P40.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P40.c:136 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P40.c:136` | `LLVM (latest)` | `33.62s` |
| `P41` | `P41.c` | `openmp` | `NO_RACE` | `COMPILE_ERROR` | **`COMPILE_ERROR`** | **`INCONCLUSIVE`** | `1` | `-` | `LLVM (latest)` | `0.22s` |
| `P42` | `P42.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `2` | `-` | `OpenMP Examples` | `28.07s` |
| `P43` | `P43.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `2` | `-` | `OpenMP Examples` | `55.79s` |
| `P44` | `P44.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`VALIDATION_ERROR`** | **`INCONCLUSIVE`** | `3` | `-` | `LLVM (latest)` | `73.58s` |
| `P45` | `P45.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `2` | `-` | `OpenMP Examples` | `33.96s` |
| `P46` | `P46.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`RACE`** | **`FP`** | `2` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P46.c:38 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P46.c:18` | `OpenMP Examples` | `49.27s` |
| `P47` | `P47.c` | `openmp` | `RACE` | `TIMEOUT` | **`TIMEOUT`** | **`INCONCLUSIVE`** | `1` | `-` | `PolyBench` | `138.64s` |
| `P48` | `P48.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P48.c:142 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P48.c:142` | `LLVM (latest)` | `31.76s` |
| `P49` | `P49.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `Archer tests` | `19.44s` |
| `P50` | `P50.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P50.c:146 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P50.c:141` | `LLVM (latest)` | `42.34s` |
| `P51` | `P51.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P51.c:13 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P51.c:13` | `Archer` | `16.78s` |
| `P52` | `P52.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P52.c:16 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P52.c:16` | `LLVM tasking` | `27.11s` |
| `P53` | `P53.c` | `openmp` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P53.c:358 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P53.c:358` | `BOTS` | `144.98s` |
| `P54` | `P54.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `OpenMP Examples` | `32.20s` |
| `P55` | `P55.c` | `openmp` | `NO_RACE` | `TIMEOUT` | **`TIMEOUT`** | **`INCONCLUSIVE`** | `1` | `-` | `OpenMP Examples` | `115.58s` |
| `P56` | `P56.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P56.c:130 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P56.c:130` | `LLVM (latest)` | `39.39s` |
| `P58` | `P58.c` | `openmp` | `NO_RACE` | `VALIDATION_ERROR` | **`NO_RACE`** | **`TN`** | `2` | `-` | `OpenMP Examples` | `34.51s` |
| `P59` | `P59.c` | `pthreads` | `RACE` | `VALIDATION_ERROR` | **`RACE`** | **`TP`** | `2` | `-` | `Phoenix` | `111.92s` |
| `P60` | `P60.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 0: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P60.c:140 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P60.c:146` | `LLVM (latest)` | `53.79s` |
| `P61` | `P61.c` | `openmp` | `RACE` | `RACE` | **`RACE`** | **`TP`** | `1` | `phase 1: /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P61.c:151 & /Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/programs/drd_programs/P61.c:151` | `LLVM (latest)` | `44.84s` |
| `P63` | `P63.c` | `openmp` | `NO_RACE` | `NO_RACE` | **`NO_RACE`** | **`TN`** | `1` | `-` | `LLVM (latest)` | `46.32s` |

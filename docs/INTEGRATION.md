# Phase A, Phase B, and Runtime Integration Guide

## 1. Runtime Library Integration (`runtime/drace/` & `runtime/pri/`)

### 1.1 `libdrace.so` Dynamic Race Detector (`runtime/drace/`)

Adapted from Rupa's `CIVA_latest/drace/src/` implementation with cross-platform Linux and macOS (`__APPLE__`) compatibility:

- **Header (`runtime/drace/src/drace_c.h`)**:
  ```c
  void drace_read(void* addr, int tid, int phase, int callID);
  void drace_write(void* addr, int tid, int phase, int callID);
  void drace_atomic_read(void* addr, int tid, int phase, int callID);
  void drace_atomic_write(void* addr, int tid, int phase, int callID);
  int  drace_tid(void);
  ```
- **Detection Engine (`runtime/drace/src/drace.hpp`)**:
  - Per-thread/per-task execution contexts (`DraceCtx`) with dynamic vector clocks (`DraceVC`).
  - Interned locksets (`DraceHeld`) tracking held mutexes, OpenMP critical sections, OpenMP locks, OpenMP ordered regions, and a pseudo-lock for `#pragma omp atomic`.
  - Release/acquire synchronization channels (`drace_sync_p`) for `pthread_cond_*`, `sem_*`, `pthread_barrier_*`, and OpenMP `doacross` (`depend(source)` / `depend(sink:...)`).
  - Stack-reuse shadow purge (`purge_dead_stack`) on `pthread_join`.
  - Reports races via `datarace detected at parallel region: <phase> (line <l1> and line <l2>)` on `stdout` and exits with code `80` (`DRACE_DETECTED`).
- **OMPT Callbacks (`runtime/drace/src/drace_ompt.cpp`)**:
  - Registers via `ompt_start_tool` (`OMP_TOOL_LIBRARIES=/path/to/libdrace.so`).
  - Tracks OpenMP parallel regions, explicit tasks (`task_create`, `task_schedule`), `taskwait`, `taskgroup`, and task dependences (`in`, `out`, `inout`, `inoutset`, `mutexinoutset`), plus undeferred/included (`if(0)`, `final`) tasks.

### 1.2 `pri.so` Parallel Region Identifier (`runtime/pri/`)

Adapted from Rupa's `CIVA_latest/parallel_region_identifier/src/` implementation:

- **OpenMP Events (`ompt_callbacks.cpp`)**:
  - `T0-PE<line>` / `T0-PL<line>`: Parallel region begin / end.
  - `T0-WS<line>` / `T0-WE<line>`: Worksharing region begin / end.
  - `T0-BS<line>` / `T0-BE<line>`: Explicit and implicit barrier begin / end.
- **Pthreads Events (`pthread_wrappers.cpp`)**:
  - `T0-CS<line>`: `pthread_create` call-site line number.
  - `T0-TF<line>`: Thread worker function declaration line number.
  - `T0-JN<line>`: `pthread_join` call-site line number.

---

## 2. Phase A and Phase B Integration (`phasec/integrations/phase_b.py`)

[`prepare_phase_b_input`](file:///Users/pranava/Documents/ISU/PhD_Iowa_State/03_Projects/Active/OpenMP-Data-Race-Detection/Code/PhaseC-Agentic-Pipeline/phasec/integrations/phase_b.py) accepts either:
1. **Unaugmented C/OpenMP/Pthreads source**:
   - Formats blocks with braces (`clang-format --style={InsertBraces: true}`).
   - Compiles with `-g` and executes with `pri.so` in an isolated temporary directory (`PhaseAPriAnalyzer.run_phase_a()`).
   - Analyzes OpenMP (`analyze_openmp`) or Pthreads (`analyze_pthreads` create/join grouping + `propagate_to_callees`) event traces and appends `//phase id:N` comments to source lines.
2. **Pre-augmented Phase B source** (already containing `//phase id:N` comments):
   - Directly cleans non-phase comments via `clean_comments_preserve_phase_ids()` while preserving every `//phase id:N` annotation (incorporating Rupa's `CIVA_latest/pipeline/tv.py` fix).


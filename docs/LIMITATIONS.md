# Known Limitations & Technical Notes

1. **Dynamic Analysis Input Coverage**:
   - Both Phase A (`pri.so`) and Phase C (`libdrace.so`) perform dynamic execution analysis. Code paths that are not executed by the supplied program inputs at runtime will not emit dynamic synchronization or memory access events.
2. **Coarse-Grained Phase IDs Across Nested Helper Functions**:
   - Following Rupa's `propagate_to_callees` design in `CIVA_latest/pipeline/retrieve_parallel_region_ids.py`, helper functions called from inside a single parallel phase inherit that phase ID, whereas a helper function called from multiple distinct phases cannot be assigned a single static `//phase id:N` comment without call-site cloning or dynamic phase passing.
3. **Granularity of Shadow Memory in `libdrace.so`**:
   - `runtime/drace/src/drace.hpp` keys its shadow memory table (`drace_table`) by the `void* addr` passed to `drace_read` / `drace_write`. Instrumenting base pointers rather than element addresses (`&arr[i]`) would cause false sharing in the shadow table; the `InstrumentationAgent` prompt and static analyzer explicitly pass element lvalue addresses (`&arr[i]`).
4. **Platform-Specific Linking Details (macOS Darwin vs. Linux ELF)**:
   - On Linux, `pri.so` uses `libdwfl` + `tbb` and `libdrace.so` uses `/proc/self/maps` + glibc POSIX barriers/semaphores.
   - On macOS (`__APPLE__`), `pri.so` uses `dladdr` + `llvm-symbolizer` (with automatic `.dSYM` generation when compiling with `clang -g`) and `libdrace.so` uses Mach-O `_dyld_get_image_header` bounds + POSIX barrier/semaphore shims. Both code paths are preserved via `#ifdef __APPLE__` guards.


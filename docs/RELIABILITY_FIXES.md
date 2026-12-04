# Reliability fixes (reliability-fixes-v1)

Opt-in corrections for the problems found in the abstract-version runs
(`drd_434_fresh_compat_20261201_141934`, `dataracebench_206_fresh_*`,
`dataracebench_retry109_*`). Every fix is a flag under `fixes:`; all are off by
default, so existing profiles and results are unchanged. No protected file
(`tests/fixtures/upstream_16e3ae8.json`) was edited, and no agent prompt or agent
file was changed.

| Profile | What it enables |
|---|---|
| `config/experiments/reliability_fixes.yaml` | `dataracebench_resilient.yaml` settings + all bug fixes |
| `config/experiments/reliability_fixes_methodology.yaml` | the same + the two methodology changes (agent retries, window fallback) |

## Bugs

| Flag | Problem | Evidence | Fix |
|---|---|---|---|
| `member_access_coverage` | The coverage validator rejected `drace_write(&a.counter, ...)` because the context names the access `counter` | DRB086, DRB087 inconclusive after 3 correct attempts | A bare name also matches a target ending in `.name` (`a.counter`, `s.inner.x`); `counters` and `b.counter` vs `a.counter` still do not match |
| `unannotated_phase_one` | The instrumentation prompt says "phase `1` for unannotated OpenMP regions"; the phase validator rejected phase 1 when Phase B has only phase 0 | P26 (region at line 280 not executed in Phase A) | Phase 1 is accepted only for calls whose callID line has no annotation, in OpenMP/hybrid programs |
| `callid_feedback` | When the callID argument was a counter (1, 2, 3...), the feedback only said "instrument every listed access", so repairs repeated the mistake | P288, 3 identical failures | The validator adds: "`test_num` is instrumented with callID 2, 3 but its access is on line 180 ..." |
| `worksharing_barrier_at_end` | On macOS, OMPT reports the implicit barrier of `single`/`for` at the pragma line; Phase B split the phase there, so the construct body moved into the next phase | DRB013 (FN), DRB085 (loop body grouped with code after its barrier) | The barrier is placed after the construct body; entering a `single` no longer splits a phase. `EB`, `PS`, `PE` unchanged |
| `record_agent_errors` | The upstream controller catches Instrumentation Agent exceptions and returns AGENT_ERROR with no message | P30, P163: `agent_error = None` | The exception text is kept in `agent_error` and a tag `agent_error:<role>` |
| `min_request_sec` | A request was sent with whatever budget was left, down to 0.03 s, and was certain to fail | P19 `TimeoutError: LLM request exceeded 0.029s` | Below the minimum (10 s in the profile), stop with a clear "budget exhausted" error |
| `location_mapping_v2` | Line mapping gave up when clang-format split a long string literal or removed a duplicate `#include` | 32 TPs had `unavailable_tokens_changed` | Adjacent plain literals are merged and includes compared as a set before comparing; any other token change still gives no mapping |
| `darwin_pthread_barrier` | macOS has no `pthread_barrier_t`, so Phase A did not compile | P30 | `runtime/compat/pthread_barrier_darwin.h` is added with `-include`, only on macOS and only for sources using `pthread_barrier_*` |
| `linux_dwarf_aranges` | On Linux, clang omits `.debug_aranges`, so libdw in `pri.so` resolves no lines and Phase A writes an empty trace (found while testing on Linux) | Every OpenMP program: `EMPTY_TRACE` | Add `-gdwarf-aranges` when compiling with clang on Linux |
| (always on) | The 434 key calls its location column `race_lines`; the loader only reads `race location`, so no expected locations were loaded | 0 of 210 locations loaded | `phasec/extensions/manifest_aliases.py`, used by `run_drd_benchmarks.py` and `phasec.cli`. Reporting only; in blind mode the agents never see it |

## Time budget for large programs

`context_budget_per_window_sec` (60 s in the profiles): every context window
starts with at least this much context time. Before, all windows (4 to 30) shared
one 90 s budget, which caused 10 of the 16 inconclusives (P19, P57, P62, P73,
P132, P172, P219, DRB041, DRB042, DRB056); raising the total to 180 s did not
fix DRB041/042/056. The per-program limit (`program_timeout_sec`) still applies,
so a 30-window program may need a larger limit.

## Methodology changes (decide before reporting)

| Flag | Change | Why it is a methodology decision |
|---|---|---|
| `agent_failure_retries` | A Context or Instrumentation Agent call that raises is made again (1 time in the profile). Each retry is tagged `agent_retry:<role>:<n>:<error>` | It spends more LLM calls than the 4-attempt limit suggests; report it |
| `window_fallback` | A failed context window keeps the deterministic accesses for that window; other windows keep the LLM result. Tagged `window_fallback:<error>` | `allow_deterministic_fallback: false` was chosen so the LLM always does the analysis |

## Location scoring

`tools/score_locations.py` scores whether each TP reported the labelled lines
(`all`, `some`, `none`, `unknown`, `no_label`) for CIVA and the baselines, per
suite and per model, with `any` and `all` location-aware accuracies. Which rule
counts as "correct location" (one labelled line, or all of them) is a
methodology choice. Run it where the labels are, never on a shared cluster.

## Detection replay (no LLM)

`tools/replay_detection.py RUN_DIR` recompiles every saved
`artifacts/<ID>/final_instrumented.c` and runs it under libdrace. `--phases fixed`
rewrites only the phase arguments with the `worksharing_barrier_at_end` phases.
It reads no labels, so it can run on another machine.

## Correction to the earlier analysis

`request_json` does retry once after a JSON or schema error, with the error in
the prompt. "Broken JSON is not retried" was wrong, and no change was made there.

## Verification (December 3, 2026, Linux, clang 18, no LLM calls)

* Protected files: all hashes in `tests/fixtures/upstream_16e3ae8.json` unchanged.
* Test suite with Linux compiler paths: original 112 passed / 12 failed; with
  this patch 130 passed / 12 failed: the same failures plus 17 new tests passing
  (one of the original failures, `test_creator_delay_explores_interleavings...`,
  is flaky on the original code too). With the default macOS paths, the
  same 50 failures and 34 errors occur on both versions.
* Phase B replay: upstream `analyze_openmp` reproduced all 443 saved OpenMP
  Phase A outputs exactly from their traces. With `worksharing_barrier_at_end`,
  111 programs group their lines differently.
* Detection replay of those 111 programs (saved instrumentation, only phase
  arguments rewritten): the saved instrumentation gave the Mac verdict on 99 of
  99 decided programs on Linux. With the new phases: DRB125, DRB172 and P411
  change from FP to TN; DRB058 also becomes TN but needs 280 s on this 2-core machine
  (over the 120 s run limit). No TP, TN or FN changes. DRB013 is reported only when the `single` runs on a thread other than
  the one that wrote `a[9]` (1 of 6 runs here).
* `linux_dwarf_aranges`: DRB013 Phase A gives `EMPTY_TRACE` without the flag and
  `OK` with it. On Linux, OMPT reports DRB013's barrier at the end of the
  `single` (line 77), not at its pragma (line 75) as on macOS, so the upstream
  phases are already correct there: Phase A output depends on the platform.
* Location scoring with mapping v2 on the saved runs: the 32 unmapped TPs map,
  so no CIVA TP on the 434 set is left with an unknown location.

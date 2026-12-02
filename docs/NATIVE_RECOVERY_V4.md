# Native recovery v4

**Status, December 1, 2026:** this experimental profile failed the subsequent
fresh 434-program evaluation: 120 programs were inconclusive. The targeted
replay checks below did not validate fresh full-suite generation with eight
workers. Do not use this profile as the recommended full-suite configuration.
The original profile and tagged results remain for reproducibility. See
[the regression audit and corrected selective recovery](V4_REGRESSION_RECOVERY.md).

This opt-in profile builds on `civa-recovery-v3`. It leaves the original runtime
library, benchmark source files, v1-v3 profiles and default behavior unchanged.
It replays saved reviewed instrumentation instead of regenerating all 435 cases.
Ground-truth labels are used for metrics after execution, never for repairs,
compiler compatibility, runtime ordering or selection of additional inputs.

P138 is **deferred at the user's request**. Its full-size trial was stopped during
the second native sample; no final recovered verdict is claimed. The completed
targeted results are P21 `RACE` (original line 805), P55 `NO_RACE`, and P310
`NO_RACE`. All 24 previously recovered regression cases retained their verdicts.
The 51 focused tests pass. The full 92-test suite has the two pre-existing
repair-attempt-count failures documented in the verification log.

## Changes

* **P21 / CLI coverage:** optimization lets the original history-mode input
  finish. A separately recorded event-mode input exercises a parallel branch
  the history input does not reach. Both sets of actual arguments appear in
  `workload.json`, per-sample execution records and compatibility provenance.
  Explicit user-supplied arguments disable this automatic expansion.
* **P55 / Darwin AIO:** XNU delivers an AIO completion signal but discards the
  `sigev_value` and `SI_ASYNCIO` metadata expected by the program. A force-included
  header restores this metadata for the supported single-submission subset.
  It checks the real request's completion status and invokes the original
  callback on the delivered signal. It does not poll for completion or fulfill
  the event itself. A compiler-proven store to the request's completion value
  is instrumented, so recovery does not rely on an empty unmonitored context.
* **P310 / leaf transparent tasks:** Clang 22.1.6 hangs parsing this test's
  `transparent` clauses. A build-only lowering accepts only literal impex values
  on directly verifiable leaf atomic-increment tasks. OpenMP transparency affects
  child-task dependence matching; these tasks have no children. Nested tasks,
  opaque callees, macros and evaluated argument expressions are refused. Original
  pragmas remain in saved source, Phase B, prompts and validation artifacts.
* **P138 / full FFT (experimental, deferred):** the original default of **33,554,432 points** is retained,
  with no `-n` override. A separate runtime accounts for all completed descendant
  tasks at a parallel-region barrier. It does not add descendant ordering to
  ordinary `taskwait`. Compact exact-address shadow pages, inline event storage
  and shared immutable histories reduce allocation overhead. Access ordering and
  source locations are stored separately, preserving precise race locations while
  sharing identical histories. Reference counts reclaim unused histories.
  Happens-before dominated events are pruned only
  with matching locksets and sufficient access strength: a read cannot replace
  a prior write. Darwin uses an OS-backed internal metadata lock to avoid busy
  waiting under contention; other platforms use a read-only spin phase. Eligible
  adjacent instrumentation calls are batched under that lock. Every event retains
  its address, access type, phase and source line; batches cross only independent
  scalar arithmetic, with guards for address dependencies and opaque operations.
  Neither addresses nor memory events are sampled.
* **Pthread schedule coverage:** the second sample yields the creator briefly
  after successful thread creation. This gives unjoined children an opportunity
  to execute without adding a join, application happens-before edge or deferred
  cancellation point. The first sample uses the ordinary schedule. Both variants
  retain the original arguments and are recorded in compatibility provenance.

The optional runtime is generated from reviewed v3 patch sites under
`runs/.native_v4/`. Builds use temporary outputs and atomic installation.
`native_compatibility.json` records runtime and build-source hashes, compatibility
proofs and executed inputs. Ordinary native crashes, timeouts and output limits
remain inconclusive. The profile uses `-O2`, two samples, a 3600-second cap per
native execution and a 7500-second total program budget.

## Test without rerunning all 435 programs

From the project directory with its Python environment active:

```sh
python -m unittest tests.integration.test_native_recovery_v4 tests.integration.test_checkpoint_recovery tests.integration.test_precision_recovery tests.integration.test_upstream_compatibility -v

python -m phasec.cli recover \
  --audit "$PWD/runs/civa-recovery-v2/verification/audit.json" \
  --select P21,P55,P310 \
  --experiment-id drd_native_v4_test_no_p138 \
  --config-file "$PWD/config/experiments/native_recovery_v4.yaml"
```

Use a fresh experiment ID for each recovery invocation. No new model calls are
made unless `--repair` is added. Recovery runs these programs sequentially; native
OpenMP execution uses the existing thread settings. The command excludes P138.
If explicitly selected in a future experiment, full-size P138 is expensive:
allow up to an hour per sample. Progress prints every 15 seconds, including the active sample.
Inspect `summary_table.csv`, `race_locations.csv`, per-program `workload.json`,
`native_compatibility.json` and the detector logs in the new experiment.

This command preserves previous experiments. It also preserves failed diagnostic
runs as separate evidence; their counts must not be added to completed recovery
results. A timeout in a prior diagnostic is not evidence of race freedom.

## Comparison and source references

Use the same input scenarios, compiler optimization, compatibility transformations
and thread settings for Archer when comparing results. P21's event case expands
input coverage relative to a history-only experiment, and must be labeled as such.
The v4 measurements should not be presented as an unchanged v3 configuration.

The [OpenMP transparent-clause semantics](https://www.openmp.org/spec-html/6.0/openmpsu166.html)
define its effect on child-task dependences. Clang's
[support table](https://clang.llvm.org/docs/OpenMPSupport.html) lists partial support.
Apple's [XNU AIO implementation](https://github.com/apple-oss-distributions/xnu/blob/main/bsd/kern/kern_aio.c)
documents the ignored completion metadata in `aio_sigev_validate`.

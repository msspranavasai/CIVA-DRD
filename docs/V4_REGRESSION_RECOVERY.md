# V4 regression audit and selective recovery

The fresh experiment `drd_434_v4_w8_no_P138_20261201` regressed to 120
inconclusives. Recommending that full run from targeted checkpoint-replay
validation was a mistake: replay success did not establish that fresh generation,
experimental runtime settings and eight workers would work together.

The correction recovered only those 120 failures, without new LLM calls, using
reviewed saved instrumentation and the original trusted runtime. The original
experiment is unchanged. Its 314 conclusive records are retained unchanged in
the combined export. P138 remains excluded.

| Metric | Original fresh run | After selective recovery |
| --- | ---: | ---: |
| TP | 141 | 204 |
| TN | 161 | 213 |
| FP | 6 | 11 |
| FN | 6 | 6 |
| Inconclusive | 120 | 0 |

These are **recovery-overlay results**, not a new fresh 434-program evaluation.
False positives and false negatives remain. P212's original false negative is
retained; its long runtime was not fixed by this recovery. Zero inconclusives in
this saved-artifact replay does not guarantee that future fresh runs have none.

## Findings

The 120 failures comprised 108 compilation errors, 11 validation errors and one
agent error. Of the compilation errors:

* 99 reached the 15-second compilation timeout. All 99 unchanged generated
  sources compiled in under 0.5 seconds during controlled compiler preflight.
  Resource contention is plausible, but eight workers alone is not established
  as the cause. Cloud-only source/environment files and two orphaned Phase A
  compiler processes were also observed; neither establishes a sole cause.
* Seven used legacy OpenMP syntax rejected by the blanket OpenMP 6.0 setting.
  Other benchmarks require newer syntax, so globally dropping that setting also
  causes regressions.
* One C++ source needed compatibility with its original `register` declaration;
  another generated an invalid address of an atomic-store expression.

Saved contexts and instrumentation also contained invalid assignment-address
expressions and added helper code. Validation errors were kept as errors until
compiler evidence or an eligible reviewed checkpoint resolved them. The agent
error was bypassed with a valid saved checkpoint; no general permission-system
fix is claimed.

## Corrected replay

`config/experiments/baseline_compat_replay.yaml` is opt-in. It uses the original
runtime, without experimental FFT shadow storage, event batching or barrier
changes. It uses `-O0` except for the source-recognized RSBench workload, which
retains its recorded optimization compatibility rule. Source inspection selects
OpenMP 5.1 for legacy syntax and 6.0 for other OpenMP sources; C++ `register`
compatibility is likewise source-specific. No benchmark IDs or ground-truth
labels choose these rules.

Compiler AST evidence can correct a plain global scalar assignment candidate
to its actual stored lvalue. Checkpoint normalization can remove or inline
instrumentation-added helpers only when the original prepared-program token
stream is restored exactly. Independent unresolved review errors still reject
the candidate. Original benchmark files, arguments and ground-truth labels are
not rewritten. All 436 benchmark/key file hashes remained unchanged.

The final replay, `drd_120_baseline_compat_v2_verified_20261201`, completed all
120 programs with compilation, validation and native execution successful. It
ran sequentially and used one replay attempt, with no LLM calls. Limits are:

| Setting | Corrected replay limit |
| --- | --- |
| Native samples | Up to 3 per input scenario; stop early on a detected race |
| Native execution | 120 seconds per sample |
| Phase C compilation | 60 seconds |
| Total program budget | 1,200 seconds |
| Default native OpenMP threads | 4; source/explicit settings retained |

The configured four batch workers apply to batch execution, not this sequential
`recover` command. Fresh pipeline attempt defaults remain four total attempts;
that is separate from the single saved-checkpoint replay attempt.

Pthreads samples explore ordinary, creator-delay and worker-delay schedules
without adding an application join or happens-before edge. P21 runs its recorded
additional event-input case first; positive race evidence permits early stopping.
This additional scenario is labeled in the workload artifacts, and inputs were
not reduced. An Archer comparison must match input scenarios, optimization,
compatibility transformations, thread settings and trial counts. These results
do not establish superiority over Archer. Missing source coordinates remain
missing rather than being inferred from ground truth.

## Evidence and repeat command

Audit files are under `reconcile/v4_regression_audit_20261201/`:

* `recovered_434_summary_table.csv`: combined results, original verdicts and
  per-row recovery/experiment provenance.
* `RECOVERY_SUMMARY.json`: original results hash, runtime hash, checkpoint
  provenance and native exit statuses for every recovered program.
* `compile_preflight.json`, `failure_breakdown.json`, `SOURCE_IDENTITY.json`:
  failure classification, compiler checks and unchanged input identities.
* `TEST_VERIFICATION.json`, `working_regression.json`: all 62 focused tests
  passed, two supplemental guards passed, and all 24 native regression cases
  retained their prior verdicts. A broader earlier correction iteration ran 99
  tests with two existing repair-attempt-count failures and no errors; its live
  CLI E2E test was excluded. The full suite is not claimed green.

The completed native replay artifacts remain under
`runs/drd_120_baseline_compat_v2_verified_20261201/`. To repeat only the original
120 failures, from the project directory, use a fresh experiment ID:

```sh
.civa_env/bin/python -m phasec.cli recover \
  --audit "$PWD/reconcile/v4_regression_audit_20261201/audit.json" \
  --checkpoint-from "$PWD/runs/drd_120_baseline_compat_v2_verified_20261201" \
  --prefer-checkpoints \
  --config-file "$PWD/config/experiments/baseline_compat_replay.yaml" \
  --experiment-id drd_120_baseline_compat_repeat_20261201
```

This repeat is optional; the recovery and verification above have already run.
Do not add diagnostic-run counts to the exported results. The export generator
is retained beside the audit as `build_recovery_overlay.py` and is run from the
project directory. Code corrections are local; no new tag or push is included.

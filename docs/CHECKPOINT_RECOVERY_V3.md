# Checkpoint recovery v3

This opt-in recovery change reuses an explicitly supplied historical checkpoint
when the current saved instrumentation fails validation or compilation. It runs
the existing compiler before selecting a candidate, then compiles and executes
the selected checkpoint through the existing pipeline. It makes no LLM calls
unless `--repair` is also supplied.

Default execution and the v1/v2 profiles retain their behavior. The new option is
`python -m phasec.cli recover --checkpoint-from EXPERIMENT_FOLDER`; it is not a
flag on `run_drd_benchmarks.py`. Repeat the option to search additional folders
in the order supplied. Existing valid primary checkpoints take priority.

Historical candidates must have identical original source, blind evaluation,
the same workload profile, program arguments and OpenMP thread count, an approved
review without unresolved errors, preserved original program tokens, valid
instrumentation and successful compilation. Selection does not use saved
detector verdicts or ground-truth labels. Missing or incompatible evidence is
refused. Native failures and timeouts remain inconclusive.

## Quick test

From the repository root, using the project's Python environment:

```sh
python -m unittest tests.integration.test_checkpoint_recovery tests.integration.test_precision_recovery tests.integration.test_upstream_compatibility -v

python -m phasec.cli recover \
  --audit "$PWD/runs/civa-recovery-v2/verification/audit.json" \
  --select P62,P276,P172 \
  --experiment-id drd_checkpoint_v3_test \
  --config-file "$PWD/config/experiments/checkpoint_recovery_v3.yaml" \
  --checkpoint-from "$PWD/runs/civa-recovery-v2/drd_P172_standard_native_verified_20261130"
```

Use a new experiment ID for each invocation. Expected native results: P62 RACE,
P276 NO_RACE, P172 RACE, `Recovered 3/3; checkpoint errors: 0`.
This reuses the saved Phase A/B preparation, context and instrumentation; it does
not rerun all 435 programs. It leaves earlier experiments untouched.

Inspect `summary_table.csv` and `race_locations.csv` inside the new experiment.
P172 was verified at its original full standard workload (30³ elements, no CLI
arguments, four OpenMP threads), with mapped source locations at P172.cpp lines
2577 and 2578. `checkpoints/P172/provenance.json` records the selected historical
result, attempt, source hashes and rejected compiler diagnostics.

## Scope

P172's newer candidates attempted to address private C++ members or take addresses
of value-returning getters. This recovery reuses approved instrumentation that
already handles those cases; it does not change getter APIs or program behavior.
The prior v2 recoveries for P62 and P276 remain available.

One of the five remaining audited inconclusives is now recovered. P21, P55,
P138 and P310 remain unresolved. This is saved-checkpoint recovery, not evidence
that a fresh LLM run will generate better instrumentation. Historical checkpoints
are re-executed; their old verdicts are never copied into the new result.

## Verification

The 27 focused recovery/compatibility tests passed. All 24 previously conclusive
v1 checkpoints retained their native verdicts with identical instrumentation,
including their existing false positives. P62, P276 and P172 were recovered
together in `drd_checkpoint_v3_combined_verified` without new model calls.
The full test suite ran 68 tests: 66 passed, with the same two pre-existing
repair-attempt-count failures documented for v2 (expected 2 attempts, observed 3).
Verification records are in `reconcile/checkpoint_recovery_v3/`.

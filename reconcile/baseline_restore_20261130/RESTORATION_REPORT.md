# Working baseline restoration — November 30, 2026

GitHub `main` and local HEAD both resolve to
`16e3ae8517ea2b39553765987c834032db9e0fdc`. Remote identity was verified with
`git ls-remote origin HEAD refs/heads/main`. The clean comparison copy was
exported from that exact local commit, without changing Git history.

The earlier local changes went beyond the requested extensions: stricter
coverage and token validation, different native exit-code handling, altered
compiler flags and detector runtime, different prompts, and new time budgets.
Passing tests for those changes did not establish compatibility with upstream.

There is direct evidence of a regression: the saved candidates for P7, P17, and
P44 were rejected by the experimental validators but pass the upstream static
validator unchanged. See `validator_comparison.json`. P6 and P25 still fail the
upstream checks; this restoration does not assert that every inconclusive result
was caused by the local changes.

## Restored behavior

All 56 protected paths in `restored_paths.json` match upstream byte for byte,
including the agents, prompts, Phase A/B integration, compiler, executor,
validators, retry policy, controller, runtime source/libraries, and default YAML.
Original schema field defaults and agent JSON/prompt contracts are preserved.
Default native timeout is 10 seconds, compiler flags are `-g -O0 -fopenmp`, prompt
version is `v1.0`, and no new total program budget is imposed.

The additive reporting adapter delegates to the original controller. It maps
runtime Phase B callIDs to original source locations after detection, keeping
the verdict and callIDs unchanged. Original phase/context report sections are
retained. CSV exports include numeric original line columns and mapping status.
Mapping failures leave detection results intact.

Large-source handling, line trimming, bounded workloads, total budgets,
parallel workers, and the ZIP's partial pthread join analysis require explicit
options/configuration. Short sources use original agent behavior even with
large-source support enabled. All source windows are visited; optional embeddings
retrieve supporting code rather than replacing examination of the program.

Old experimental results are preserved and cannot be resumed into the restored
baseline experiment. Use a new experiment ID to keep these results distinct.

## Verification

- 39 tests executed: 37 pass, 2 fail, 0 errors.
- The same two repair tests fail in the clean upstream copy (26 pass of 28).
  Both expect two attempts and receive three. Original tests and core logic
  were retained; no assertions were weakened to make the suite green.
- No additional failures relative to the clean baseline.
- Added compatibility tests compare native RACE and NO_RACE examples before and
  after the adapter: verdicts, attempt counts, compilation, validation, execution,
  and instrumented-source hashes agree. Original-line CSV coordinates are mapped.
- Large-file opt-in visits every source window with a stub responder; short-file
  prompts remain identical. Scoped trimming preserves original coordinates.
- Parallel integration tests cover overlapping workers, parent-owned exports,
  resume, interruption, locking, program budgets, and native child cleanup.
- All 435 local benchmark source files and `key.csv` retain their initial hashes.
- `git diff --check` passes. No full 435-program rerun was started. Live-model
  accuracy and superiority to Archer have not been established by these checks.

Detailed test output is in `verification_tests.log` and `verification_tests.json`.
The verification helper `verify.py` returns nonzero for additional failures or
errors; the original two failing assertions are still recorded explicitly.

## Preservation

`workspace_before_restore.tar.gz` contains the pre-restoration pipeline,
configuration, runtime, tests, runner, README, and reconciliation script;
`workspace_before_restore.patch` preserves their Git diff. Experimental tests
are retained in `experimental_tests/` outside active discovery. The existing
benchmark directory rename, mutation directories, user reconciliation edit,
and previous run data were preserved.

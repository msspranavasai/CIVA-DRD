# Fresh evaluation with a 45-minute time limit

From the project directory, run:

```sh
.civa_env/bin/python run_fast_benchmarks.py
```

This creates a new experiment ID automatically and selects every CSV program
except P138. It uses fresh LLM instrumentation, disables saved LLM completions
and deterministic fallback, and uses the original runtime. Inputs retain the
standard workload profile. Prior experiments and the verified replay profile
are unchanged.

The defaults are eight workers, two default native OpenMP threads per program,
40 seconds total per program, 20 seconds per model request, up to four model
calls, up to two pipeline attempts and two native samples capped at five
seconds each. All phases and attempts share the 40-second program budget.
Source/CLI thread overrides still apply. Reducing the default thread count and
native time changes coverage relative to the four-thread recovery experiment.

The budget arithmetic is approximately `ceil(434 / 8) * 40 = 2,200 seconds`
(36 minutes 40 seconds), before worker initialization, cleanup, filesystem,
reporting and compatibility preparation. This is a planning estimate, not an
observed fresh-run duration. Global timing includes startup. The wrapper requests
interruption at 44 minutes 45 seconds, reserving 15 seconds for cleanup. It
force-stops an unresponsive runner at the deadline. Ordinary OS/filesystem
scheduling can add small reporting overhead.

**A time limit does not guarantee all 434 programs finish or become conclusive.**
Fresh model latency, rate limits and expensive programs can produce more
inconclusives. This is a screening configuration, not an equivalent replacement
for the recovery measurements or evidence of superiority over Archer. Never
count unfinished or timed-out programs as race-free.

The runner prints per-program timings plus a batch elapsed-time update every
30 seconds. Its normal summaries, race locations and logs are under the new
`runs/<experiment-id>/` directory. `timing.json` records the command, timestamps,
elapsed seconds, completed/conclusive/inconclusive counts and every unfinished
program ID. A deadline returns exit status 124 and retains partial results.
An interrupted aggregate report may cover only completed cases; consult
`timing.json` for the full selected count.

Optional explicit name:

```sh
.civa_env/bin/python run_fast_benchmarks.py \
  --experiment-id drd_434_fast45_fresh_20261201
```

Use a new ID each time. `--workers`, `--omp-threads` and `--minutes` are available
but alter the timing or coverage assumptions above. Increasing workers further
has not been validated and can increase contention.

The wrapper's normal-exit, deadline-cleanup, forced-stop and partial-result
accounting tests run without any model calls:

```sh
.civa_env/bin/python -m unittest tests.unit.test_fast_runner -v
```

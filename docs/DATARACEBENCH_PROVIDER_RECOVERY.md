# DataRaceBench: recover from a temporary model outage

The fresh run `dataracebench_206_fresh_20261201_173053` finished in 950.20
seconds with TP=46, TN=42, FP=2, FN=7 and 109 inconclusives. All 109 final
inconclusives were `AGENT_ERROR`, not compilation failures:

* Three exhausted the context-analysis time budget.
* DRB084 received Gemini HTTP 503, reporting temporary high demand.
* 105 later programs were skipped because the upstream short-source helper
  cached that exception as a permanently unreachable model for its worker.

The original helper and tagged checkpoints remain intact. The explicit
`model.transient_request_retries` option routes all four short-source and
windowed agent roles through the existing bounded request helper. Only HTTP
404 is cached as an invalid model. Temporary HTTP 429/500/502/503/504 and
transport failures get up to the configured number of additional attempts.
Backoff and retries share the original request, context and program deadlines.
Cancellation bypasses retries, and nontransient request/authentication errors
are not retried. Exhausting a transient failure leaves the next program free
to make a real request. Prompts, response parsing and detection rules are
unchanged. The default retry option is zero, preserving default behavior.

`config/experiments/dataracebench_resilient.yaml` enables two additional request
attempts, uses two program workers, and raises the context budget to 180 seconds.
Its compiler and native detector settings exactly match the recorded fresh run.
No saved LLM completions or deterministic fallback are enabled. Ongoing provider
unavailability can still produce inconclusives; none are relabeled as no race.

From the project directory, retry only the 109 inconclusives:

```sh
/usr/bin/time -p .civa_env/bin/python run_drd_benchmarks.py \
  --programs-dir "$PWD/programs/dataracebench" \
  --csv "$PWD/programs/dataracebench/key.csv" \
  --select all \
  --retry-from dataracebench_206_fresh_20261201_173053 \
  --config-file config/experiments/dataracebench_resilient.yaml \
  --workers 2 --omp-threads 4 \
  --mode blind_evaluation \
  --no-offline-fallback \
  --experiment-id "dataracebench_retry109_$(date +%Y%m%d_%H%M%S)"
```

This creates a separate failed-only experiment. Its aggregate summary covers
the retried programs; it does not automatically combine the original 97
conclusive records. Keep the original experiment for provenance. The two false
positives and seven false negatives are conclusive and therefore are not
selected by this command. DRB006/007/008's documented higher-thread conditions
and the suite's GPU offload cases require separate coverage analysis.

Verification: 18 tests passed without paid model calls, covering transient
outages followed by success in one worker, persistent outages followed by a
healthy next program, invalid-model guards, authentication/request errors,
deadline sharing, cancellation, scoped helper restoration, failed-only
selection and upstream compatibility (including native control cases):

```sh
.civa_env/bin/python -m unittest tests.unit.test_resilient_requests tests.unit.test_retry_from_runner tests.integration.test_upstream_compatibility -v
```

The observed failure breakdown and source results hash are saved locally in
`reconcile/dataracebench_provider_failure_20261201/audit.json`. No fresh recovery
outcome is claimed until the retry command has actually completed.

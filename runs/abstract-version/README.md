# Abstract version

Annotated Git tag: `abstract-version`.

This checkpoint preserves the current CSV-combination utility, the opt-in
provider-resilience change, and the exact existing results used for this snapshot.
It does not change, relabel or rerun benchmark outcomes.

## Primary combined results

The table is `results/combined_civa_640_results.csv`: 640 distinct program IDs
and 640 unique entry IDs. Every source result field matches the corresponding
run's summary CSV; only the combined-table metadata columns are additional.

| Dataset | Source experiment | Programs | TP | TN | FP | FN | Inconclusive |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| DRD | drd_434_fresh_compat_20261201_141934 | 434 | 199 | 198 | 22 | 4 | 11 |
| DataRaceBench | dataracebench_206_fresh_20261201_190210 | 206 | 82 | 94 | 7 | 18 | 5 |
| Combined | Those two experiments only | 640 | 281 | 292 | 29 | 22 | 16 |

P138 is excluded from the DRD run. DRB138 is a different program and is included.
False positives, false negatives and inconclusives remain in the saved table.
These measurements do not establish superiority over Archer. GPU/offload and
thread-count coverage limits for DataRaceBench still apply.

The primary DataRaceBench run used `fresh-compat-eval-v1`, four workers and four
default native OpenMP threads, with transient request retries disabled. The
resilience code is included in this checkpoint but was not enabled for that
primary run; `dataracebench_resilient.yaml` opts in explicitly.

## Archived run evidence

`dataracebench_experiments.tar.gz` contains full source/context/instrumentation,
compile/detector logs, attempt records and reports for all three DataRaceBench
experiments listed in `MANIFEST.json`. Only transient `run.lock` files are
excluded. The per-experiment directories beside the archive expose summaries,
configurations, CSVs and final result records directly. Historical absolute paths
inside artifacts are preserved verbatim. Every archived file was read back and
SHA-256 checked against its source.

The initial DataRaceBench run and failed-only retry are historical evidence.
They are not extra benchmark cases and are not added to the 640-row primary
result table. The DRD full-run archive is already preserved in the inherited
`runs/civa-fresh-434-tp199-tn198-fp22-fn4-inc11/` checkpoint directory.

`combine_csv.py` and the identical copy `results/combine.py` keep every supplied
row, create unique entry IDs, and annotate repeated IDs in Notes. Recombining
an initial run with its retry therefore keeps historical outcomes as separate
rows; that history is not automatically a latest-result-per-program summary.

All 25 focused tests passed without paid model calls; `TEST_VERIFICATION.json`
records the command and scope. Native detection rules and the original runtime
are unchanged by the provider-resilience fix. Unrelated local reconciliation
edits, mutation datasets and scratch diagnostics are outside this checkpoint.

The commit records the working code after the runs completed. Recorded run
configurations and original generated artifacts are authoritative; there was no
clean committed code identity captured at each run's launch.

Verify this snapshot from its directory:

```sh
shasum -a 256 -c CHECKSUMS.sha256
```

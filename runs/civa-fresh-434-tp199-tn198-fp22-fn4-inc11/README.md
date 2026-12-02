# Fresh 434-program checkpoint: TP199 TN198 FP22 FN4 INC11

Tag: `civa-fresh-434-tp199-tn198-fp22-fn4-inc11`
Experiment: `drd_434_fresh_compat_20261201_141934`

This is a fresh blind-evaluation run, not the earlier selective-recovery overlay.
P138 is excluded. All 434 selected programs have result records; 423 are
conclusive. The original experiment files are unchanged.

| TP | TN | FP | FN | Inconclusive |
| ---: | ---: | ---: | ---: | ---: |
| 199 | 198 | 22 | 4 | 11 |

Overall accuracy: 0.9147; conclusive-only accuracy: 0.9385; precision: 0.9005;
overall recall: 0.9476; overall F1: 0.9234. Reported elapsed wall time was
5,576.39 seconds (1 hour 32 minutes 56.39 seconds). The eleven inconclusives
comprise nine agent errors and two validation errors. Seven have race ground
truth and four have no-race ground truth. Passing validation is not proof of
correct detection. P2/P3 false positives and the other detection errors remain;
no production atomic/barrier correction is claimed in this checkpoint.

`summary_table.csv`, `race_locations.csv`, `summary.json`, `SUMMARY_REPORT.md`,
`config_snapshot.json`, `run_progress.json` and `results.jsonl` are browsable here.
`experiment.tar.gz` preserves all experiment files except the transient
`run.lock`: per-program source, context, instrumentation, compile/detector logs,
reports and attempt records. Historical absolute paths are retained verbatim.
`MANIFEST.json` records every archived file's SHA-256 and size. The archive was
read back and every member checked against its source before committing.
`CHECKSUMS.sha256` verifies the snapshot files themselves.

The code checkpoint was created after the completed run. The original dirty
working tree had not been committed at run start; its recorded experiment
configuration and generated artifacts are preserved. Unrelated local edits and
mutation datasets are not included. Existing tags remain unchanged.

The run used `config/experiments/fresh_compat_eval.yaml`, four program workers,
four default native OpenMP threads, up to four attempts, three native samples,
120 seconds per native sample and a 1,200-second total program budget. Fresh
model calls and deterministic-fallback disabling were requested. The recorded
configuration is authoritative; this checkpoint is not a 45-minute guarantee
or a claim of superiority over Archer.

Verify from this directory with `shasum -a 256 -c CHECKSUMS.sha256`.
Extract the full experiment into a separate directory with
`tar -xzf experiment.tar.gz -C /path/to/existing/destination`.

`verification/` preserves the prior focused-test/native-regression checks and
the broader test report with its two known failures. These checks predate this
fresh experiment and do not assert that its false positives or negatives are fixed.

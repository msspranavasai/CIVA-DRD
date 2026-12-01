# CIVA recovery v3 results snapshot

The code and these results are checkpointed together under `civa-recovery-v3`.
The reference version is `civa-recovery-v2`.

This snapshot preserves the three v3 recovery experiments, including the user's
`drd_checkpoint_v3_test`, with their summaries, CSV race locations, native logs,
instrumented source, context and checkpoint provenance. Original run folders are
unchanged. Historical absolute paths inside the copied records are preserved.

| Experiment | Verified results |
| --- | --- |
| `drd_checkpoint_v3_verified` | P172 RACE |
| `drd_checkpoint_v3_combined_verified` | P172 RACE, P276 NO_RACE, P62 RACE |
| `drd_checkpoint_v3_test` | P172 RACE, P276 NO_RACE, P62 RACE |

These are repeated recoveries of overlapping programs; do not add their counts
to calculate overall benchmark accuracy. All use the standard workload and four
OpenMP threads. The historical checkpoint dependency is already archived under
`runs/civa-recovery-v2/drd_P172_standard_native_verified_20261130`.

`verification/` preserves 24/24 retained native regression verdicts and the test
records: 27 focused tests passed; the full suite ran 68 tests with the same two
pre-existing repair-attempt-count failures. No new LLM calls were needed for
recovery. Four audited cases remain unresolved: P21, P55, P138 and P310.

`MANIFEST.json` lists source/destination paths, sizes and SHA-256 hashes.
`CHECKSUMS.sha256` verifies the copied experiment and verification data.
Environment files, locks, caches and temporary regression executables are not
included. See `docs/CHECKPOINT_RECOVERY_V3.md` for the repeatable test command.

# CIVA recovery v2 results snapshot

Copied experiment folders containing results recorded on November 30, 2026 (America/Los_Angeles), including morning experiments and later recovery/verification runs. Original folders remain untouched.

Each experiment remains separate, including partial runs, different workload profiles and repeated programs. Counts must not be summed into a single benchmark accuracy. Existing summaries and records are preserved verbatim, including any differences in partial-summary counts.

The code checkpoint is tagged `civa-recovery-v2`; its reference is `civa-recovery-v1`.

## Experiments

| Folder | Recorded unique programs | Last result (Pacific time) | Workload |
| --- | ---: | --- | --- |
| `drd` | 3 | 2026-11-30T09:24:27.090310-08:00 | standard |
| `drd-all` | 4 | 2026-11-30T09:28:10.315506-08:00 | bounded |
| `drd_P1-P4_blind` | 4 | 2026-11-30T10:06:16.734438-08:00 | standard |
| `drd_P138_P172_P175_bounded_blind` | 3 | 2026-11-30T08:45:14.110721-08:00 | bounded |
| `drd_P138_task_join_verified_20261130` | 1 | 2026-11-30T05:21:49.836029-08:00 | standard |
| `drd_P172_checkpoint_completed_20261130` | 1 | 2026-11-30T07:40:04.277636-08:00 | standard |
| `drd_P172_checkpoint_continuation_20261130` | 1 | 2026-11-30T05:23:35.653438-08:00 | standard |
| `drd_P172_standard_native_verified_20261130` | 1 | 2026-11-30T07:41:44.592897-08:00 | standard |
| `drd_P175_task_join_verified_20261130` | 1 | 2026-11-30T05:29:01.783206-08:00 | standard |
| `drd_P21_P130_P138_P172_P175_blind` | 5 | 2026-11-30T08:43:12.864386-08:00 | standard |
| `drd_all435_bounded_blind_20261130` | 61 | 2026-11-30T09:22:12.694079-08:00 | bounded |
| `drd_all_435` | 435 | 2026-11-30T12:25:23.052463-08:00 | standard |
| `drd_all_435_inconclusive_v1` | 31 | 2026-11-30T18:53:06.445182-08:00 | standard |
| `drd_all_blind_nov30` | 1 | 2026-11-30T09:22:48.774976-08:00 | standard |
| `drd_all_bounded_blind_20261130` | 2 | 2026-11-30T08:48:24.368041-08:00 | bounded |
| `drd_bounded_verified_20261130` | 3 | 2026-11-30T07:40:45.120335-08:00 | bounded |
| `drd_native_compatibility_replay_v1` | 15 | 2026-11-30T12:54:01.902289-08:00 | standard |
| `drd_precision_v2_saved` | 2 | 2026-11-30T21:12:39.372057-08:00 | standard |
| `drd_precision_v2_test` | 2 | 2026-11-30T21:32:16.336819-08:00 | standard |
| `drd_precision_v2_verified` | 2 | 2026-11-30T21:13:44.077438-08:00 | standard |

## V2 evidence

`drd_precision_v2_verified` and `drd_precision_v2_test` record P62=RACE and P276=NO_RACE. The verification directory records 24/24 preserved native regression verdicts and 55 tests: 53 pass, with two pre-existing upstream failures. Five unresolved cases remain: P21, P55, P138, P172, P310.

`MANIFEST.json` records source/destination mapping, configuration summaries, file sizes and SHA-256 hashes. `CHECKSUMS.sha256` verifies the copied data. Historical absolute paths inside artifacts are preserved.

Local lock files, environment files and caches are excluded. Ordinary experiment outputs outside this curated folder stay ignored by Git.

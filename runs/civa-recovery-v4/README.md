# CIVA recovery v4 results snapshot

Code and results are checkpointed together under `civa-recovery-v4`, building on
`civa-recovery-v3`. Original experiment folders are unchanged; historical absolute
paths inside copied records are preserved.

| Program | Verified verdict | Original race location |
| --- | --- | --- |
| P21 | RACE | P21.c:805 & P21.c:805 |
| P55 | NO_RACE | — |
| P310 | NO_RACE | — |

P21 includes an explicitly recorded additional event-mode input. Comparisons
with Archer require the same input scenarios and compiler/thread settings.
Repeated runs of the same programs must not be added together as independent
benchmark outcomes.

P138 is deferred at the user's request. Its original 33,554,432-point trial was
stopped during the second sample. `deferred/P138.json` records the exclusion;
no recovered verdict or completed result is claimed for P138. Its experimental
runtime work remains opt-in and is described in `docs/NATIVE_RECOVERY_V4.md`.

`verification/` preserves all 24 prior native regression verdicts, 51 passing
focused tests, and the full 92-test report with the two pre-existing repair-attempt
count failures. All 435 benchmark sources and the ground-truth CSV retained their
original hashes. The original runtime library and v1-v3 profiles are unchanged.

`MANIFEST.json` lists the copied files, source paths, sizes and SHA-256 hashes.
`CHECKSUMS.sha256` checks the archived files. Environment files, locks, caches,
temporary executables and incomplete FFT artifacts are excluded.

To repeat the three-program recovery, follow `docs/NATIVE_RECOVERY_V4.md`.

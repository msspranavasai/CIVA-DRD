# Selective recovery report — November 28, 2026

**15 of the 21 previously inconclusive programs now have conclusive results with their existing inputs; 15 agree with the recorded labels.**
P21 and P175 additionally complete under separate, explicitly recorded smaller input profiles.
P310 had no completed historical result and is now recorded as an unsupported-source compile failure.

This is an incremental recovery exercise, not a fresh benchmark of one pipeline version. Historical successes were not rerun or overwritten. No superiority over Archer is established: comparable Archer outputs and identical compiler/input/platform settings were not supplied.

## Evidence and selection

The initial audit inspected 13,191 file/archive entries and 789 distinct result records, including ZIP-only artifacts. It selected the latest result by timestamp within each evaluation mode, never the best verdict. Oracle-guided results remain separate. The retry manifest contains the 21 inconclusive blind results.
The attached Numbers workbook was read with numbers-parser. Its combined sheet has 640 labeled programs plus a blank row. The individual and combined sheets disagree on four DRB verdicts (DRB184, DRB188, DRB192, DRB200). The combined sheet's original tally is 571 correct, 48 incorrect and 21 inconclusive. P310 is absent from completed results and ground-truth metadata and must not silently become a labeled success.

The original workbook and original run folders remain unchanged. The CSV beside this report records source hashes, result paths, labels, diagnostics, and supplemental arguments. Detected callIDs refer to saved Phase B source lines, not necessarily the original benchmark's physical line numbers.

## Recovered and remaining programs

| Program | Historical | Existing-input result | Label comparison | Supplemental result |
|---|---|---|---|---|
| DRB042 | VALIDATION_ERROR | AGENT_ERROR | INCONCLUSIVE |  |
| P111 | TIMEOUT | NO_RACE | TN |  |
| P130 | COMPILE_ERROR | RUNTIME_ERROR | INCONCLUSIVE |  |
| P138 | VALIDATION_ERROR | AGENT_ERROR | INCONCLUSIVE |  |
| P172 | VALIDATION_ERROR | AGENT_ERROR | INCONCLUSIVE |  |
| P175 | COMPILE_ERROR | AGENT_ERROR | INCONCLUSIVE | NO_RACE |
| P196 | RUNTIME_ERROR | RACE | TP |  |
| P205 | COMPILE_ERROR | NO_RACE | TN |  |
| P21 | TIMEOUT | TIMEOUT | INCONCLUSIVE | RACE |
| P293 | RUNTIME_ERROR | RACE | TP |  |
| P309 | RUNTIME_ERROR | NO_RACE | TN |  |
| P310 | MISSING_RESULT | COMPILE_ERROR | UNLABELED |  |
| P316 | RUNTIME_ERROR | RACE | TP |  |
| P318 | COMPILE_ERROR | NO_RACE | TN |  |
| P333 | RUNTIME_ERROR | NO_RACE | TN |  |
| P334 | RUNTIME_ERROR | NO_RACE | TN |  |
| P356 | RUNTIME_ERROR | NO_RACE | TN |  |
| P395 | VALIDATION_ERROR | NO_RACE | TN |  |
| P404 | RUNTIME_ERROR | NO_RACE | TN |  |
| P423 | RUNTIME_ERROR | NO_RACE | TN |  |
| P426 | RUNTIME_ERROR | NO_RACE | TN |  |
| P83 | COMPILE_ERROR | NO_RACE | TN |  |

## Failure causes and implemented changes

- Large-file instrumentation previously duplicated the source in its prompt and asked the model to regenerate the entire file. The configured Gemini model reports a 1,048,576-token input limit but only 32,768 output tokens. The new path examines every bounded source window and applies exact-match edits to the local original; omitted text is retained. Full-file phase, semantic, API and coverage checks still gate compilation.
- Optional Gemini embeddings index source windows by content/model/chunk hash. Retrieved exact excerpts support each window; embeddings do not replace source or prove coverage. Lexical retrieval remains the default. A live gemini-embedding-001 check verified indexing, query retrieval and cache reuse. Enable it with config/experiments/embedding_context.yaml. [Google retrieval background](https://blog.google/innovation-and-ai/technology/developers-tools/file-search-gemini-api/).
- Validated window completions are cached, so retries can reuse completed work. One bounded retry handles malformed JSON or transient transport/provider errors. Request deadlines and ADK call limits apply. A per-request context/transport failure no longer disables the model for all following programs.
- Both compilation stages use consistent OpenMP 6.0 flags; Phase C now applies the same macOS pthread compatibility definitions as Phase A. Formatting preserves tiled/collapsed loop structure. Deterministic placement keeps instrumentation outside multiline expressions and wraps complete task bodies.
- AddressSanitizer reproduced an OMPT initial-task teardown use-after-free. Initial-task end now uses the detector's retained context; drace_tid no longer initializes OpenMP merely to identify a Pthreads worker. Pthreads accesses across source phase IDs are checked with create/join/lock happens-before ordering. Parallel-region snapshot storage is released after joining.
- Compiler/execution output is captured to disk with bounded reads; output overflow and deadlines terminate the process group. Phase A trace reads are capped. Nonzero application exits and output-budget failures stay inconclusive. Previous crashes are not replaced by a later successful sample.
- Validation now checks read/write kind per location and line, rejects added/reordered program statements and side effects repeated by address instrumentation, and recognizes automatic scalar copies in orphaned tasks. These checks supplement a heuristic analyzer; they are not a complete C/C++ proof or an exhaustive memory instrumentation pass. [OpenMP data-sharing rules](https://www.openmp.org/spec-html/6.0/openmpsu54.html).
- Exceptions are persisted per program instead of aborting the batch. Selective retries preserve unrelated results; recovery verifies saved originals before reusing checkpoints and writes new experiments.

## Cases that still need attention

- DRB042, P138 and P172: live windowed repairs progressed but ended in Gemini 504 deadlines or transport ReadError. Completed windows are cached. These are still inconclusive; no complete repaired-source success is claimed.
- P130: moving atomic acquire instrumentation after the actual load removed a misleading race report, then the original application's check failed with exit code 1. Its local array a is uninitialized before a[i] += b[i]. Initializing it or deleting a directive would change the benchmark; neither was done.
- P21: historical arguments select history mode and time out. The changed racing pragma is in event mode. A separate event profile with 4,000 lookups covers four dynamic scheduling chunks and produces a real race report. It is not substituted into the existing-input tally.
- P175: the default 64-by-64 task workload remains expensive. Saved LLM instrumentation passes deterministic review and completes without a detected race under a separate 8-by-8 profile. This profile is recorded separately and must also be used for Archer if compared.
- P310: the original log records a >500-second compiler hang. task transparent is an OpenMP 6.1 construct while the configured language level is 6.0. A preflight diagnostic preserves the directive and avoids the hang. A supporting compiler/runtime is required. [OpenMP 6.1 task construct](https://www.openmp.org/spec-html/6.1/openmpse121.html).

## Verification

All 44 tests passed: 32 unit, 11 integration and one CLI end-to-end test. Integration model calls were mocked to force deterministic fallback; these do not establish live LLM quality. Native curated OpenMP/Pthreads race/no-race cases, cross-phase Pthreads races, hybrid teardown, batch resume/repair and blind-versus-oracle isolation were tested. Live model metadata and embedding retrieval were separately verified. The repaired hybrid teardown also completed two AddressSanitizer runs with exit code 0 and no sanitizer report.

## Targeted commands

```sh
.civa_env/bin/python -m phasec.cli audit-runs --output reconcile/new_audit
.civa_env/bin/python -m phasec.cli recover --audit reconcile/new_audit/audit.json --experiment-id next_recovery --select DRB042,P138,P172 --repair --config-file config/experiments/embedding_context.yaml
.civa_env/bin/python -m phasec.cli recover --audit reconcile/recovery/audit.json --experiment-id rsbench_event_repeat --select P21 --config-file config/experiments/recovery_rsbench_event.yaml
```

Use a new experiment ID each time. Source, prompt and model changes invalidate affected completion-cache entries; changing the request timeout alone preserves completed windows. New manifests can specify program_args per entry; actual execution arguments are recorded in run records.

## References

- [OpenMP 6.0 data-sharing rules](https://www.openmp.org/spec-html/6.0/openmpsu54.html)
- [OpenMP 6.1 task construct](https://www.openmp.org/spec-html/6.1/openmpse121.html)
- [Google: File Search and retrieval](https://blog.google/innovation-and-ai/technology/developers-tools/file-search-gemini-api/)

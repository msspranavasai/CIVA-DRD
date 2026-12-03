"""Build an evidence table without changing historical runs or the Numbers file."""
from __future__ import annotations

import csv
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "reconcile" / "recovery"


def main():
    audit = json.loads((OUT / "audit.json").read_text())
    baseline = {r["program_id"]: r for r in audit["programs"]
                if r["mode"] == "blind_evaluation" and r["verdict"] not in {"RACE","NO_RACE"}}
    latest, supplemental = {}, {}
    for path in sorted((ROOT / "runs").glob("recovery_20261128*/results.jsonl")):
        for line in path.read_text().splitlines():
            result = json.loads(line)
            pid = result["program_id"]
            if pid not in baseline and pid != "P310":
                continue
            target = supplemental if path.parent.name.endswith(("_event","_small")) else latest
            if pid not in target or result["timestamp_utc"] > target[pid][0]["timestamp_utc"]:
                target[pid] = (result,path)
    fields = ["program_id","historical_verdict","current_same_input_verdict","expected_verdict",
              "same_input_classification","supplemental_verdict","supplemental_arguments",
              "source_sha256","result_file","diagnostic"]
    rows = []
    for pid in sorted(set(baseline) | {"P310"}):
        result,path = latest[pid]
        source = Path(result["source_path"])
        gt = result.get("ground_truth") or {}
        comparison = result.get("final_comparison") or {}
        diagnostic = result.get("agent_error") or ""
        if not diagnostic and result.get("attempts"):
            last = result["attempts"][-1]
            diagnostic = ((last.get("detector_result") or {}).get("error_reason") or
                          (last.get("compile_result") or {}).get("stderr") or
                          "\n".join((last.get("validation_report") or {}).get("all_errors",[])))
        supplement,args = "",[]
        if pid in supplemental:
            extra, extra_path = supplemental[pid]
            supplement = extra["final_verdict"]
            args = json.loads((extra_path.parent/"config_snapshot.json").read_text())["detector"]["program_args"]
        rows.append(dict(program_id=pid,historical_verdict=baseline.get(pid,{}).get("verdict","MISSING_RESULT"),
                         current_same_input_verdict=result["final_verdict"],expected_verdict=gt.get("expected_verdict",""),
                         same_input_classification=comparison.get("classification") or "UNLABELED",
                         supplemental_verdict=supplement,supplemental_arguments=json.dumps(args) if args else "",
                         source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),
                         result_file=str(path),diagnostic=diagnostic))
    with (OUT/"recovery_table.csv").open("w",newline="") as stream:
        writer = csv.DictWriter(stream,fieldnames=fields)
        writer.writeheader()
        writer.writerows(rows)
    conclusive = [r for r in rows if r["program_id"] in baseline and r["current_same_input_verdict"] in {"RACE","NO_RACE"}]
    correct = sum(r["same_input_classification"] in {"TP","TN"} for r in conclusive)
    report = ["# Selective recovery report — November 28, 2026", "",
        f"**{len(conclusive)} of the {len(baseline)} previously inconclusive programs now have conclusive results with their existing inputs; {correct} agree with the recorded labels.**",
        "P21 and P175 additionally complete under separate, explicitly recorded smaller input profiles.",
        "P310 had no completed historical result and is now recorded as an unsupported-source compile failure.", "",
        "This is an incremental recovery exercise, not a fresh benchmark of one pipeline version. Historical successes were not rerun or overwritten. No superiority over Archer is established: comparable Archer outputs and identical compiler/input/platform settings were not supplied.", "",
        "## Evidence and selection", "",
        f"The initial audit inspected {len(audit['inventory']):,} file/archive entries and {audit['records']} distinct result records, including ZIP-only artifacts. It selected the latest result by timestamp within each evaluation mode, never the best verdict. Oracle-guided results remain separate. The retry manifest contains the 21 inconclusive blind results.",
        "The attached Numbers workbook was read with numbers-parser. Its combined sheet has 640 labeled programs plus a blank row. The individual and combined sheets disagree on four DRB verdicts (DRB184, DRB188, DRB192, DRB200). The combined sheet's original tally is 571 correct, 48 incorrect and 21 inconclusive. P310 is absent from completed results and ground-truth metadata and must not silently become a labeled success.", "",
        "The original workbook and original run folders remain unchanged. The CSV beside this report records source hashes, result paths, labels, diagnostics, and supplemental arguments. Detected callIDs refer to saved Phase B source lines, not necessarily the original benchmark's physical line numbers.", "",
        "## Recovered and remaining programs", "",
        "| Program | Historical | Existing-input result | Label comparison | Supplemental result |",
        "|---|---|---|---|---|"]
    for row in rows:
        report.append(f"| {row['program_id']} | {row['historical_verdict']} | {row['current_same_input_verdict']} | {row['same_input_classification']} | {row['supplemental_verdict']} |")
    report += ["", "## Failure causes and implemented changes", "",
        "- Large-file instrumentation previously duplicated the source in its prompt and asked the model to regenerate the entire file. The configured Gemini model reports a 1,048,576-token input limit but only 32,768 output tokens. The new path examines every bounded source window and applies exact-match edits to the local original; omitted text is retained. Full-file phase, semantic, API and coverage checks still gate compilation.",
        "- Optional Gemini embeddings index source windows by content/model/chunk hash. Retrieved exact excerpts support each window; embeddings do not replace source or prove coverage. Lexical retrieval remains the default. A live gemini-embedding-001 check verified indexing, query retrieval and cache reuse. Enable it with config/experiments/embedding_context.yaml. [Google retrieval background](https://blog.google/innovation-and-ai/technology/developers-tools/file-search-gemini-api/).",
        "- Validated window completions are cached, so retries can reuse completed work. One bounded retry handles malformed JSON or transient transport/provider errors. Request deadlines and ADK call limits apply. A per-request context/transport failure no longer disables the model for all following programs.",
        "- Both compilation stages use consistent OpenMP 6.0 flags; Phase C now applies the same macOS pthread compatibility definitions as Phase A. Formatting preserves tiled/collapsed loop structure. Deterministic placement keeps instrumentation outside multiline expressions and wraps complete task bodies.",
        "- AddressSanitizer reproduced an OMPT initial-task teardown use-after-free. Initial-task end now uses the detector's retained context; drace_tid no longer initializes OpenMP merely to identify a Pthreads worker. Pthreads accesses across source phase IDs are checked with create/join/lock happens-before ordering. Parallel-region snapshot storage is released after joining.",
        "- Compiler/execution output is captured to disk with bounded reads; output overflow and deadlines terminate the process group. Phase A trace reads are capped. Nonzero application exits and output-budget failures stay inconclusive. Previous crashes are not replaced by a later successful sample.",
        "- Validation now checks read/write kind per location and line, rejects added/reordered program statements and side effects repeated by address instrumentation, and recognizes automatic scalar copies in orphaned tasks. These checks supplement a heuristic analyzer; they are not a complete C/C++ proof or an exhaustive memory instrumentation pass. [OpenMP data-sharing rules](https://www.openmp.org/spec-html/6.0/openmpsu54.html).",
        "- Exceptions are persisted per program instead of aborting the batch. Selective retries preserve unrelated results; recovery verifies saved originals before reusing checkpoints and writes new experiments.", "",
        "## Cases that still need attention", "",
        "- DRB042, P138 and P172: live windowed repairs progressed but ended in Gemini 504 deadlines or transport ReadError. Completed windows are cached. These are still inconclusive; no complete repaired-source success is claimed.",
        "- P130: moving atomic acquire instrumentation after the actual load removed a misleading race report, then the original application's check failed with exit code 1. Its local array a is uninitialized before a[i] += b[i]. Initializing it or deleting a directive would change the benchmark; neither was done.",
        "- P21: historical arguments select history mode and time out. The changed racing pragma is in event mode. A separate event profile with 4,000 lookups covers four dynamic scheduling chunks and produces a real race report. It is not substituted into the existing-input tally.",
        "- P175: the default 64-by-64 task workload remains expensive. Saved LLM instrumentation passes deterministic review and completes without a detected race under a separate 8-by-8 profile. This profile is recorded separately and must also be used for Archer if compared.",
        "- P310: the original log records a >500-second compiler hang. task transparent is an OpenMP 6.1 construct while the configured language level is 6.0. A preflight diagnostic preserves the directive and avoids the hang. A supporting compiler/runtime is required. [OpenMP 6.1 task construct](https://www.openmp.org/spec-html/6.1/openmpse121.html).", "",
        "## Verification", "",
        "All 44 tests passed: 32 unit, 11 integration and one CLI end-to-end test. Integration model calls were mocked to force deterministic fallback; these do not establish live LLM quality. Native curated OpenMP/Pthreads race/no-race cases, cross-phase Pthreads races, hybrid teardown, batch resume/repair and blind-versus-oracle isolation were tested. Live model metadata and embedding retrieval were separately verified. The repaired hybrid teardown also completed two AddressSanitizer runs with exit code 0 and no sanitizer report.", "",
        "## Targeted commands", "",
        "```sh",
        ".civa_env/bin/python -m phasec.cli audit-runs --output reconcile/new_audit",
        ".civa_env/bin/python -m phasec.cli recover --audit reconcile/new_audit/audit.json --experiment-id next_recovery --select DRB042,P138,P172 --repair --config-file config/experiments/embedding_context.yaml",
        ".civa_env/bin/python -m phasec.cli recover --audit reconcile/recovery/audit.json --experiment-id rsbench_event_repeat --select P21 --config-file config/experiments/recovery_rsbench_event.yaml",
        "```", "",
        "Use a new experiment ID each time. Source, prompt and model changes invalidate affected completion-cache entries; changing the request timeout alone preserves completed windows. New manifests can specify program_args per entry; actual execution arguments are recorded in run records.", "",
        "## References", "",
        "- [OpenMP 6.0 data-sharing rules](https://www.openmp.org/spec-html/6.0/openmpsu54.html)",
        "- [OpenMP 6.1 task construct](https://www.openmp.org/spec-html/6.1/openmpse121.html)",
        "- [Google: File Search and retrieval](https://blog.google/innovation-and-ai/technology/developers-tools/file-search-gemini-api/)",
    ]
    (OUT/"RECOVERY_REPORT.md").write_text("\n".join(report)+"\n")
    print(f"same_input_conclusive={len(conclusive)}, matching_labels={correct}, supplemental={len(supplemental)}")


if __name__ == "__main__":
    main()

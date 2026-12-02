"""Selective recovery from immutable historical artifacts.

Replay validated saved instrumentation first, without an LLM call. Opt-in repair
uses the current pipeline only for programs still inconclusive after replay.
"""
from __future__ import annotations

import hashlib
import json
import re
import zipfile
from datetime import datetime, timezone
from pathlib import Path, PurePosixPath

from phasec.experiments.metrics import compute_experiment_summary
from phasec.experiments.storage import ExperimentStorageManager
from phasec.models.schemas import (
    EvaluationMode, GroundTruthLabel, InstrumentationOutput, PipelineConfig, ProgramContextReport,
    ProgramExperimentResult, RaceVerdict, ReviewReport,
)
from phasec.extensions.controller import ReportingController as PhaseCPipelineController
from phasec.validation import run_pre_compile_validation
from phasec.extensions.adk import normalize_atomic_read_placement
from phasec.orchestration.state import evaluate_ground_truth
from phasec.locations import localize_program_result, locate_race_events, write_location_report
from phasec.experiments.reporting import generate_program_summary_markdown


def artifact_reader(provenance):
    """Read explicit members; never extract ZIP paths onto the filesystem."""
    if "!" in provenance:
        archive_path, member = provenance.split("!", 1)
        parent = PurePosixPath(member).parent
        root = parent if parent.name != "artifacts" else parent
        def read(pid, filename):
            base = parent if PurePosixPath(member).name == "result.json" else root / "artifacts" / pid
            with zipfile.ZipFile(archive_path) as archive:
                return archive.read(str(base / filename)).decode()
    else:
        path = Path(provenance)
        def read(pid, filename):
            base = path.parent if path.name == "result.json" else path.parent / "artifacts" / pid
            return (base / filename).read_text()
    return read


class _Context:
    def __init__(self, context):
        self.context = context

    def analyze(self, *args, **kwargs):
        return self.context.model_copy(deep=True)


class _Instrumentation:
    def __init__(self, source):
        self.source = source

    def instrument(self, *args, **kwargs):
        return InstrumentationOutput(instrumented_source=self.source,
                                     rationale="Replayed saved instrumentation; no LLM call.")


class _Review:
    def review(self, original_phase_b_source, instrumented_source, context_report):
        report = run_pre_compile_validation(original_phase_b_source, instrumented_source, context_report)
        return ReviewReport(approved=report.passed, suggested_fixes=report.all_errors,
                            summary="Full deterministic validation of saved instrumentation.")


def _only_resolved_scalar_findings(review, original, candidate):
    """A saved rejected review cannot silently become an approved replay."""
    from phasec.integrations.instrumentation_api import extract_drace_calls
    calls = extract_drace_calls("\n".join(review.get("suggested_fixes", [])))
    errors = [f for f in review.get("findings", []) if f.get("severity", "").lower() == "error"]
    source_lines, lines = original.splitlines(), candidate.splitlines()
    for finding in errors:
        match = re.match(r"Missing drace_read instrumentation for shared variable ['`]?([A-Za-z_]\w*)",
                         finding.get("message", ""))
        line = finding.get("line_number")
        if (finding.get("category") not in {"coverage", "instrumentation_coverage"}
                or not match or not line or not 0 < line <= len(lines)):
            return False
        if not any(len(c.args) == 4 and c.args[0].replace(" ", "") == "&"+match[1]
                   and c.args[3].isdigit() and 0 < int(c.args[3]) <= len(source_lines)
                   and lines[line-1].strip() == source_lines[int(c.args[3])-1].strip() for c in calls):
            return False
    return bool(errors)


def _private_only_coverage_findings(review, context, scope_corrected):
    errors = [f for f in review.get("findings", []) if f.get("severity", "").lower() == "error"]
    return bool(scope_corrected and not context.candidate_accesses and errors and all(
        f.get("category") == "instrumentation_coverage" and
        f.get("message", "").startswith("Zero `drace_*` memory event calls found") for f in errors))


def _resolved_context_coverage_findings(review, original, previous_candidate, candidate, before, after):
    from phasec.extensions.preservation import _only_instrumentation_added
    errors = [f for f in review.get('findings', []) if f.get('severity', '').lower() == 'error']
    previous = run_pre_compile_validation(original, previous_candidate, before)
    known = set(previous.categories['instrumentation_coverage'].errors)
    return bool(errors and known and all(f.get('category') == 'instrumentation_coverage'
        and f.get('message') in known for f in errors)
        and _only_instrumentation_added(original, candidate)
        and run_pre_compile_validation(original, candidate, after).passed)


def recover_from_audit(audit_path, config: PipelineConfig, experiment_id,
                       select=None, repair=False, callback=None, checkpoint_from=(), progress_callback=None,
                       prefer_checkpoints=False):
    if prefer_checkpoints and not checkpoint_from:
        raise ValueError('prefer_checkpoints requires explicit checkpoint_from directories.')
    audit = json.loads(Path(audit_path).read_text())
    if config.source_context.task_barrier_joins:
        from phasec.extensions.native_v4 import native_runtime_config
        config = native_runtime_config(config)
    storage = ExperimentStorageManager(experiment_id, config)
    if storage.results_jsonl_path.exists():
        raise ValueError("Recovery needs a new experiment ID to preserve prior results.")
    storage.initialize()
    rows = [r for r in audit["programs"] if r["mode"] == "blind_evaluation"
            and r["verdict"] not in {"RACE", "NO_RACE"}
            and (not select or r["program_id"] in select)]
    if select and set(select) - {r["program_id"] for r in rows}:
        raise ValueError("Selection contains IDs absent from the inconclusive blind audit results.")
    if isinstance(select,(list,tuple)):
        order = {pid:i for i,pid in enumerate(select)}
        rows.sort(key=lambda row:order[row['program_id']])
    results, recovery_notes = [], []
    for row in rows:
        pid = row["program_id"]
        read = artifact_reader(row["provenance"])
        checkpoint_rejections = []
        try:
            original = read(pid, "original_source.c")
            current = Path(row["source_path"]).read_text()
            if original != current:
                raise ValueError("Saved original differs from current source; checkpoint reuse refused.")
            phase_b = read(pid, "phase_b_augmented.c")
            context = (ProgramContextReport(program_id=pid, concurrency_model='serial') if prefer_checkpoints else
                       ProgramContextReport.model_validate_json(read(pid, "context_report.json")))
            recorded_context = context.model_copy(deep=True)
            assignment_corrections = []
            changes = []
            scope_corrected = False
            if config.source_context.compiler_private_scopes:
                from phasec.extensions.compiler_evidence import refine_firstprivate_context
                refined = refine_firstprivate_context(phase_b, context, config)
                if len(refined.candidate_accesses) != len(context.candidate_accesses):
                    scope_corrected = True
                    changes.append("Removed compiler-proven private access candidates.")
                context = refined
            if config.source_context.normalize_assignment_candidates and not prefer_checkpoints:
                from phasec.extensions.compiler_evidence import normalize_assignment_candidates
                context, assignment_corrections = normalize_assignment_candidates(phase_b, context, config)
                if assignment_corrections:
                    changes.append('Normalized compiler-proven scalar assignment candidates to their lvalues.')
            saved_attempts = {}
            if config.source_context.deterministic_read_repairs or checkpoint_from:
                saved = json.loads(read(pid, "result.json"))
                saved_attempts = {a["attempt_number"]: a for a in saved.get("attempts", [])}
            # Select by preservation/coverage checks, never by expected label.
            source = '' if prefer_checkpoints else read(pid, "attempt_1_instrumented.c")
            selected_checkpoint = False
            selected_provenance = row["provenance"]
            selected_attempt = None
            # A failed first attempt may have been repaired legitimately later.
            order = () if prefer_checkpoints else range(1, config.retry_policy.max_total_attempts+1)
            if config.source_context.deterministic_read_repairs:
                # Use the latest checkpoint, never select by label or verdict.
                order = reversed(order)
            for attempt in order:
                try:
                    candidate = read(pid, f"attempt_{attempt}_instrumented.c")
                except (KeyError, FileNotFoundError):
                    continue
                recorded_candidate = candidate
                if assignment_corrections:
                    from phasec.extensions.compiler_evidence import repair_assignment_addresses
                    candidate, address_repairs = repair_assignment_addresses(candidate, assignment_corrections)
                    if address_repairs:
                        changes.append('Corrected compiler-proven scalar assignment addresses in memory-event calls.')
                if config.source_context.native_compatibility:
                    from phasec.extensions.aio_events import aio_request_events
                    candidate, context, aio_notes = aio_request_events(phase_b, candidate, context, config)
                    if aio_notes:
                        changes.append('Added a compiler-proven AIO completion-value memory event.')
                review = saved_attempts.get(attempt, {}).get("review_report") or {}
                if checkpoint_from and (
                        "approved" not in review
                        or (not config.source_context.deterministic_read_repairs and not review["approved"])
                        or (review["approved"] and any(f.get("severity", "").lower() == "error"
                                                       for f in review.get("findings", [])))):
                    checkpoint_rejections.append({"checkpoint": row["provenance"], "attempt": attempt,
                                                  "reason": "Missing approval or unresolved review errors."})
                    continue
                if config.source_context.deterministic_read_repairs:
                    from phasec.extensions.read_repairs import repair_scalar_reads
                    repaired = repair_scalar_reads(phase_b, candidate, context,
                                                   review.get("suggested_fixes", []), config)
                    if review.get("approved") is False and (
                            not _private_only_coverage_findings(review, context, scope_corrected) and
                            not (assignment_corrections and _resolved_context_coverage_findings(
                                review, phase_b, recorded_candidate, candidate, recorded_context, context)) and
                            (repaired is None or not _only_resolved_scalar_findings(review, phase_b, candidate))):
                        continue
                    if repaired is not None:
                        candidate = repaired
                        changes.append("Inserted compiler-verified review-requested scalar reads.")
                if run_pre_compile_validation(phase_b, candidate, context).passed:
                    source = normalize_atomic_read_placement(candidate)
                    if checkpoint_from:
                        from phasec.extensions.checkpoints import compile_error
                        error = compile_error(source, config, row["source_path"])
                        if error:
                            checkpoint_rejections.append({"checkpoint": row["provenance"],
                                                          "attempt": attempt, "reason": error})
                            continue
                    selected_checkpoint = True
                    selected_attempt = attempt
                    break
            if checkpoint_from and not selected_checkpoint:
                from phasec.extensions.checkpoints import historical_checkpoint
                phase_b, context, source, selected_provenance, selected_attempt = historical_checkpoint(
                    row, read, config, checkpoint_from, checkpoint_rejections)
                selected_checkpoint = True
                changes = ["Reused an approved historical checkpoint after preservation, workload and compiler checks."]
                saved_source = Path(selected_provenance).with_name(f'attempt_{selected_attempt}_instrumented.c').read_text()
                if source != saved_source:
                    changes.append('Normalized instrumentation-added code; exact prepared-program token preservation verified.')
            if (config.source_context.deterministic_read_repairs or checkpoint_from) and not selected_checkpoint:
                raise ValueError("No saved candidate has both valid instrumentation and a resolved review.")
            replay_cfg = config.model_copy(deep=True)
            replay_cfg.evaluation_mode = EvaluationMode.BLIND
            replay_cfg.phase_b.auto_run_phase_a_if_unaugmented = False
            replay_cfg.phase_b.clean_comments = False
            replay_cfg.phase_b.format_with_braces = False
            replay_cfg.phase_b.trim_blank_lines = False
            replay_cfg.phase_b.trim_trailing_whitespace = False
            replay_cfg.retry_policy.max_total_attempts = 1
            replay_cfg.compiler.extra_cflags.append(f"-I{Path(row['source_path']).parent}")
            checkpoint = storage.experiment_dir / "checkpoints" / pid
            checkpoint.mkdir(parents=True, exist_ok=True)
            phase_path = checkpoint / (pid + Path(row["source_path"]).suffix)
            phase_path.write_text(phase_b)
            (checkpoint / "provenance.json").write_text(json.dumps({
                "source_path": row["source_path"], "historical_result": row["provenance"],
                "original_sha256": hashlib.sha256(original.encode()).hexdigest(),
                "phase_b_sha256": hashlib.sha256(phase_b.encode()).hexdigest(),
                "deterministic_repairs": changes,
                "selected_checkpoint": selected_provenance,
                "selected_attempt": selected_attempt,
                "checkpoint_rejections": checkpoint_rejections,
                "replay_only": True}, indent=2))
            entry = next((e for e in audit["retry_manifest"]["programs"] if e["program_id"] == pid), {})
            gt = GroundTruthLabel.model_validate(entry) if entry.get("expected_verdict") else None
            controller = PhaseCPipelineController(replay_cfg, context_agent=_Context(context),
                                                  instrumentation_agent=_Instrumentation(source),
                                                  review_agent=_Review())
            result_directory = storage.artifacts_dir / pid
            def record_replay_attempt(attempt):
                if attempt.detector_result:
                    locate_race_events(attempt.detector_result.races_detected,original,phase_b,row["source_path"])
                storage.append_attempt(attempt)
            result = controller.run_program(phase_path, program_id=pid, experiment_id=experiment_id,
                                            ground_truth=gt, artifacts_dir=storage.artifacts_dir,
                                            tags=["recovery:replay", f"previous:{row['verdict']}"],
                                            attempt_callback=record_replay_attempt, progress_callback=progress_callback)
            result.source_path = row["source_path"]
            localize_program_result(result,original,phase_b,row["source_path"],
                                    map_output=result_directory/"source_map.json")
            (result_directory/"original_source.c").write_text(original)
            if Path(row["source_path"]).suffix != ".c":
                (result_directory/("original_source"+Path(row["source_path"]).suffix)).write_text(original)
            if repair and not result.final_verdict.is_conclusive:
                # A fresh run is kept separately from replay artifacts/attempts.
                repair_cfg = config.model_copy(deep=True)
                repair_cfg.evaluation_mode = EvaluationMode.BLIND
                result_directory = storage.experiment_dir / "repairs" / pid
                result = PhaseCPipelineController(repair_cfg).run_program(
                    row["source_path"], program_id=pid, experiment_id=experiment_id,
                    ground_truth=gt, artifacts_dir=storage.experiment_dir / "repairs",
                    tags=["recovery:repair", f"previous:{row['verdict']}"],
                    attempt_callback=storage.append_attempt)
            (result_directory / "result.json").write_text(result.model_dump_json(indent=2))
            summary_md = generate_program_summary_markdown(result)
            (result_directory/"summary_report.md").write_text(summary_md)
            (storage.reports_dir/(pid+"_summary.md")).write_text(summary_md)
            storage.append_program_result(result)
            results.append(result)
            if callback:
                callback(pid, result.final_verdict.value)
        except Exception as exc:
            # A bad checkpoint cannot abort recovery of unrelated programs.
            recovery_notes.append({"program_id": pid, "error": f"{type(exc).__name__}: {exc}",
                                   "checkpoint_rejections": checkpoint_rejections})
            entry = next((e for e in audit["retry_manifest"]["programs"] if e["program_id"] == pid), {})
            gt = GroundTruthLabel.model_validate(entry) if entry.get("expected_verdict") else None
            if (repair and isinstance(exc,(FileNotFoundError,KeyError,ValueError))
                    and row.get("source_path") and Path(row["source_path"]).is_file()):
                # Interrupted generation may have no candidate source at all.
                # Refuse that checkpoint, then use the authorized fresh repair
                # path rather than making --repair permanently unretryable.
                fresh_cfg = config.model_copy(deep=True)
                fresh_cfg.evaluation_mode = EvaluationMode.BLIND
                result = PhaseCPipelineController(fresh_cfg).run_program(
                    row["source_path"],program_id=pid,experiment_id=experiment_id,
                    ground_truth=gt,artifacts_dir=storage.experiment_dir/"repairs",
                    tags=["recovery:fresh_after_checkpoint_failure"],
                    attempt_callback=storage.append_attempt)
                results.append(result)
                storage.append_program_result(result)
                if callback:
                    callback(pid,result.final_verdict.value)
                continue
            comparison = evaluate_ground_truth(None,RaceVerdict.AGENT_ERROR,gt)
            result = ProgramExperimentResult(
                experiment_id=experiment_id, program_id=pid, source_path=row.get("source_path") or "",
                concurrency_model="serial", evaluation_mode=EvaluationMode.BLIND,
                model_name=config.model.model_name, prompt_version=config.model.prompt_version,
                first_attempt_verdict=RaceVerdict.AGENT_ERROR, final_verdict=RaceVerdict.AGENT_ERROR,
                total_attempts=1, agent_error=f"Checkpoint error: {type(exc).__name__}: {exc}",
                ground_truth=gt,first_attempt_comparison=comparison,final_comparison=comparison,
                timestamp_utc=datetime.now(timezone.utc).isoformat(),tags=["recovery:checkpoint_error"])
            results.append(result)
            storage.append_program_result(result)
            if callback:
                callback(pid, "CHECKPOINT_ERROR")
    (storage.experiment_dir / "recovery_errors.json").write_text(json.dumps(recovery_notes, indent=2))
    summary = compute_experiment_summary(experiment_id, results, config)
    storage.save_summary(summary, results)
    write_location_report(results,storage.experiment_dir)
    return results, recovery_notes

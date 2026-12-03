"""Deterministic Python Orchestration Controller for the Phase C Multi-Agent Pipeline."""

from __future__ import annotations

import tempfile
import time
from datetime import datetime, timezone
from pathlib import Path
from typing import Callable, List, Optional

from phasec.agents import (
    InstrumentationAgent,
    InstrumentationReviewAgent,
    ProgramContextAgent,
    RepairAgent,
)
from phasec.experiments.reporting import generate_program_summary_markdown
from phasec.integrations.phase_b import prepare_phase_b_input
from phasec.models.schemas import (
    AttemptRecord,
    GroundTruthLabel,
    PipelineConfig,
    ProgramExperimentResult,
    RaceVerdict,
    RepairTriggerReason,
)
from phasec.orchestration.retry_policy import decide_next_step
from phasec.orchestration.state import (
    ProgramWorkflowState,
    compute_source_hash,
    evaluate_ground_truth,
)
from phasec.tools import (
    compile_instrumented_source,
    execute_instrumented_binary,
    parse_detector_execution,
)
from phasec.validation import (
    run_post_execution_validation,
    run_pre_compile_validation,
)



_MAX_SEGV_RUNS = 5


def _is_segfault(exit_codes) -> bool:
    """True if any detection run ended with SIGSEGV (-11, or 139 via a shell)."""
    return any(code in (-11, 139) for code in (exit_codes or []))


_CONCURRENCY_RE = None


def _is_concurrent_program(source: str) -> bool:
    """True if the program creates threads or OpenMP parallel/task regions."""
    import re as _re

    global _CONCURRENCY_RE
    if _CONCURRENCY_RE is None:
        _CONCURRENCY_RE = _re.compile(
            r"\bpthread_create\s*\(|#\s*pragma\s+omp\s+(?:parallel|task|taskloop|target|teams)\b"
        )
    return bool(_CONCURRENCY_RE.search(source))

class PhaseCPipelineController:
    """Orchestrates the 4 ADK agents and deterministic compiler/detector tools for a program."""

    def __init__(
        self,
        config: PipelineConfig,
        context_agent: Optional[ProgramContextAgent] = None,
        instrumentation_agent: Optional[InstrumentationAgent] = None,
        review_agent: Optional[InstrumentationReviewAgent] = None,
        repair_agent: Optional[RepairAgent] = None,
    ):
        self.config = config
        self.context_agent = context_agent or ProgramContextAgent(config)
        self.instrumentation_agent = instrumentation_agent or InstrumentationAgent(config)
        self.review_agent = review_agent or InstrumentationReviewAgent(config)
        self.repair_agent = repair_agent or RepairAgent(config)

    def run_program(
        self,
        source_path: str | Path,
        program_id: Optional[str] = None,
        experiment_id: str = "single_run",
        ground_truth: Optional[GroundTruthLabel] = None,
        artifacts_dir: Optional[str | Path] = None,
        tags: Optional[List[str]] = None,
        attempt_callback: Optional[Callable[[AttemptRecord], None]] = None,
    ) -> ProgramExperimentResult:
        """Execute the full Phase A -> Phase B -> Phase C workflow for a single C/C++/OpenMP/Pthreads program."""
        start_wall = time.monotonic()
        src_p = Path(source_path).resolve()
        prog_id = program_id or src_p.stem
        raw_source = src_p.read_text(encoding="utf-8", errors="ignore")
        src_ext = src_p.suffix if src_p.suffix.lower() in (".c", ".cpp", ".cc", ".cxx") else ".c"

        prog_artifacts_dir: Optional[Path] = None
        if artifacts_dir is not None:
            prog_artifacts_dir = Path(artifacts_dir).resolve() / prog_id
            prog_artifacts_dir.mkdir(parents=True, exist_ok=True)
            (prog_artifacts_dir / "original_source.c").write_text(raw_source, encoding="utf-8")
            if src_ext != ".c":
                (prog_artifacts_dir / f"original_source{src_ext}").write_text(
                    raw_source, encoding="utf-8"
                )

        state = ProgramWorkflowState(
            experiment_id=experiment_id,
            program_id=prog_id,
            source_path=str(src_p),
            original_source=raw_source,
            evaluation_mode=self.config.evaluation_mode,
            ground_truth=ground_truth,
            tags=tags,
        )

        # Step 1: Phase A / Phase B preparation
        phase_b_res = prepare_phase_b_input(raw_source, self.config, source_path=src_p)
        state.phase_b_result = phase_b_res
        phase_b_source = phase_b_res.cleaned_source
        if phase_b_res.phase_a_status not in ("OK", "NOT_RUN"):
            tags = list(tags or []) + [f"phase_a:{phase_b_res.phase_a_status}"]
            state.tags = tags

        phase_b_saved_path: Optional[str] = None
        if prog_artifacts_dir is not None:
            (prog_artifacts_dir / "phase_a_trace.log").write_text(
                phase_b_res.phase_a_trace_log or "",
                encoding="utf-8",
            )
            (prog_artifacts_dir / "phase_a_augmented.c").write_text(
                phase_b_res.phase_augmented_source,
                encoding="utf-8",
            )
            # Make Phase A problems visible instead of silently continuing with default phases.
            (prog_artifacts_dir / "phase_a_status.txt").write_text(
                f"STATUS: {phase_b_res.phase_a_status}\n"
                + "".join(f"WARNING: {w}\n" for w in phase_b_res.warnings),
                encoding="utf-8",
            )
            pb_file = prog_artifacts_dir / "phase_b_augmented.c"
            pb_file.write_text(phase_b_source, encoding="utf-8")
            phase_b_saved_path = str(pb_file)

        # Step 2: Role 1 — Program Context Agent
        context_report = self.context_agent.analyze(phase_b_source, program_id=prog_id)
        # An empty access list for a program that creates threads or parallel regions
        # means nothing would be monitored, so any "no race" verdict would be unchecked
        # (P434 false negative). Ask the Context Agent again before giving up.
        if _is_concurrent_program(phase_b_source) and not context_report.candidate_accesses:
            for _ in range(2):
                retry_report = self.context_agent.analyze(phase_b_source, program_id=prog_id)
                if retry_report.candidate_accesses:
                    context_report = retry_report
                    break
            if not context_report.candidate_accesses:
                tags = list(tags or []) + ["context:empty_unmonitored"]
                state.tags = tags
        state.context_report = context_report
        if prog_artifacts_dir is not None:
            (prog_artifacts_dir / "context_report.json").write_text(
                context_report.model_dump_json(indent=2),
                encoding="utf-8",
            )

        # Step 3: Role 2 — Initial Instrumentation Agent
        try:
            inst_output = self.instrumentation_agent.instrument(phase_b_source, context_report)
            candidate_source = inst_output.instrumented_source
        except Exception:
            total_dur = time.monotonic() - start_wall
            comp_gt = evaluate_ground_truth(None, RaceVerdict.AGENT_ERROR, state.ground_truth_for_metrics)
            return ProgramExperimentResult(
                experiment_id=experiment_id,
                program_id=prog_id,
                source_path=str(src_p),
                concurrency_model=context_report.concurrency_model,
                evaluation_mode=self.config.evaluation_mode,
                model_name=self.config.model.model_name,
                prompt_version=self.config.model.prompt_version,
                phase_a_executed=phase_b_res.phase_a_executed,
                phase_b_source_path=phase_b_saved_path,
                first_attempt_verdict=RaceVerdict.AGENT_ERROR,
                final_verdict=RaceVerdict.AGENT_ERROR,
                total_attempts=1,
                repair_attempts_used=0,
                ground_truth=state.ground_truth_for_metrics,
                first_attempt_comparison=comp_gt,
                final_comparison=comp_gt,
                attempts=[],
                total_duration_sec=round(total_dur, 4),
                timestamp_utc=datetime.now(timezone.utc).isoformat(),
                tags=state.tags,
            )

        current_trigger: Optional[RepairTriggerReason] = None
        final_instrumented_path: Optional[str] = None

        # Step 4: Bounded Review -> Validate -> Compile -> Execute -> Repair loop
        for attempt_num in range(1, self.config.retry_policy.max_total_attempts + 1):
            att_start = time.monotonic()
            src_hash = compute_source_hash(candidate_source)

            att_src_path: Optional[str] = None
            if prog_artifacts_dir is not None:
                att_file = prog_artifacts_dir / f"attempt_{attempt_num}_instrumented.c"
                att_file.write_text(candidate_source, encoding="utf-8")
                att_src_path = str(att_file)
                final_instrumented_path = att_src_path

            # Check for repeated identical source code across repair attempts
            repeated_source = (
                attempt_num > 1
                and self.config.retry_policy.stop_on_repeated_identical_source
                and src_hash in state.seen_source_hashes
            )
            state.seen_source_hashes.add(src_hash)

            # Role 3 — Instrumentation Review Agent + Static Pre-Compile Validation
            review_rep = self.review_agent.review(
                original_phase_b_source=phase_b_source,
                instrumented_source=candidate_source,
                context_report=context_report,
            )
            pre_val_rep = run_pre_compile_validation(
                original_phase_b_source=phase_b_source,
                instrumented_source=candidate_source,
                context=context_report,
            )

            if not pre_val_rep.passed or not review_rep.approved:
                diagnostics = list(pre_val_rep.all_errors) or list(review_rep.suggested_fixes)
                gt_comp = evaluate_ground_truth(
                    None, RaceVerdict.VALIDATION_ERROR, state.ground_truth_for_metrics
                )
                att_record = AttemptRecord(
                    experiment_id=experiment_id,
                    program_id=prog_id,
                    attempt_number=attempt_num,
                    evaluation_mode=self.config.evaluation_mode,
                    trigger_reason=current_trigger,
                    instrumented_source_hash=src_hash,
                    instrumented_source_path=att_src_path,
                    review_report=review_rep,
                    validation_report=pre_val_rep,
                    ground_truth_comparison=gt_comp,
                    verdict=RaceVerdict.VALIDATION_ERROR,
                    duration_sec=round(time.monotonic() - att_start, 4),
                )
                state.attempts.append(att_record)
                if attempt_callback:
                    attempt_callback(att_record)

                if repeated_source:
                    break
                decision = decide_next_step(
                    state=state,
                    policy=self.config.retry_policy,
                    attempt_number=attempt_num,
                    verdict=RaceVerdict.VALIDATION_ERROR,
                    diagnostics=diagnostics,
                    comparison=gt_comp,
                )
                if not decision.should_retry or decision.trigger_reason is None:
                    break
                current_trigger = decision.trigger_reason
                repair_out = self.repair_agent.repair(
                    original_phase_b_source=phase_b_source,
                    failed_instrumented_source=candidate_source,
                    context_report=context_report,
                    trigger_reason=decision.trigger_reason,
                    diagnostics=decision.diagnostics,
                )
                candidate_source = repair_out.repaired_source
                continue

            # Deterministic Compilation & Execution in isolated directory
            with tempfile.TemporaryDirectory(prefix=f"phasec_build_{prog_id}_a{attempt_num}_") as build_dir:
                bin_path = Path(build_dir) / f"{prog_id}.out"
                build_src_path = Path(build_dir) / f"{prog_id}{src_ext}"
                extra_inc = [str(src_p.parent)]
                compile_res = compile_instrumented_source(
                    source_code=candidate_source,
                    output_binary_path=bin_path,
                    config=self.config,
                    source_file_path=build_src_path,
                    extra_include_dirs=extra_inc,
                )

                if prog_artifacts_dir is not None:
                    comp_log_text = (
                        f"COMMAND: {' '.join(compile_res.command)}\n"
                        f"RETURN_CODE: {compile_res.return_code}\n"
                        f"SUCCEEDED: {compile_res.succeeded}\n"
                        f"DURATION_SEC: {compile_res.duration_sec}\n"
                        f"--- STDOUT ---\n{compile_res.stdout}\n"
                        f"--- STDERR ---\n{compile_res.stderr}\n"
                    )
                    (prog_artifacts_dir / f"attempt_{attempt_num}_compile.log").write_text(
                        comp_log_text,
                        encoding="utf-8",
                    )

                if not compile_res.succeeded:
                    full_val = run_post_execution_validation(pre_val_rep, compile_result=compile_res)
                    gt_comp = evaluate_ground_truth(
                        None, RaceVerdict.COMPILE_ERROR, state.ground_truth_for_metrics
                    )
                    att_record = AttemptRecord(
                        experiment_id=experiment_id,
                        program_id=prog_id,
                        attempt_number=attempt_num,
                        evaluation_mode=self.config.evaluation_mode,
                        trigger_reason=current_trigger,
                        instrumented_source_hash=src_hash,
                        instrumented_source_path=att_src_path,
                        review_report=review_rep,
                        validation_report=full_val,
                        compile_result=compile_res,
                        ground_truth_comparison=gt_comp,
                        verdict=RaceVerdict.COMPILE_ERROR,
                        duration_sec=round(time.monotonic() - att_start, 4),
                    )
                    state.attempts.append(att_record)
                    if attempt_callback:
                        attempt_callback(att_record)

                    if repeated_source:
                        break
                    decision = decide_next_step(
                        state=state,
                        policy=self.config.retry_policy,
                        attempt_number=attempt_num,
                        verdict=RaceVerdict.COMPILE_ERROR,
                        diagnostics=[compile_res.stderr.strip() or "Compilation failed."],
                        comparison=gt_comp,
                    )
                    if not decision.should_retry or decision.trigger_reason is None:
                        break
                    current_trigger = decision.trigger_reason
                    repair_out = self.repair_agent.repair(
                        original_phase_b_source=phase_b_source,
                        failed_instrumented_source=candidate_source,
                        context_report=context_report,
                        trigger_reason=decision.trigger_reason,
                        diagnostics=decision.diagnostics,
                    )
                    candidate_source = repair_out.repaired_source
                    continue

                # Execute compiled binary with libdrace.so
                # A segfault in the detection run is retried with the SAME binary (up to
                # 5 runs in total, as for the baseline tools). The crashes are not
                # reproducible from run to run (e.g. P260: same binary gave [0, -11]), which
                # points at libdrace.so rather than the instrumentation. Previously the first
                # crash went straight to the Repair Agent, which then changed the program
                # (extra pthread_join / mutex calls in P293, P316, P334).
                segv_runs = 0
                for _run in range(_MAX_SEGV_RUNS):
                    exec_res = execute_instrumented_binary(
                        bin_path,
                        self.config,
                        source_code=raw_source,
                    )
                    det_res = parse_detector_execution(exec_res, self.config)
                    if not _is_segfault(det_res.exit_codes) or det_res.verdict in (
                        RaceVerdict.RACE,
                        RaceVerdict.NO_RACE,
                    ):
                        break
                    segv_runs += 1
                if segv_runs:
                    tag = f"detector_segv_runs:{segv_runs}"
                    tags = [t for t in (tags or []) if not t.startswith("detector_segv_runs:")] + [tag]
                    state.tags = tags

                if prog_artifacts_dir is not None:
                    det_log_text = (
                        f"VERDICT: {det_res.verdict.value}\n"
                        f"EXIT_CODES: {det_res.exit_codes}\n"
                        f"ERROR_REASON: {det_res.error_reason or 'None'}\n"
                        f"RACES_DETECTED ({len(det_res.races_detected)}):\n"
                        + "\n".join(f"  - {ev.raw_message}" for ev in det_res.races_detected)
                        + f"\n--- STDOUT ---\n{det_res.raw_stdout}\n"
                        f"--- STDERR ---\n{det_res.raw_stderr}\n"
                    )
                    (prog_artifacts_dir / f"attempt_{attempt_num}_detector.log").write_text(
                        det_log_text,
                        encoding="utf-8",
                    )

                full_val = run_post_execution_validation(
                    pre_val_rep,
                    compile_result=compile_res,
                    execution_result=exec_res,
                    detector_result=det_res,
                )
                gt_comp = evaluate_ground_truth(
                    det_res, det_res.verdict, state.ground_truth_for_metrics
                )

                att_record = AttemptRecord(
                    experiment_id=experiment_id,
                    program_id=prog_id,
                    attempt_number=attempt_num,
                    evaluation_mode=self.config.evaluation_mode,
                    trigger_reason=current_trigger,
                    instrumented_source_hash=src_hash,
                    instrumented_source_path=att_src_path,
                    review_report=review_rep,
                    validation_report=full_val,
                    compile_result=compile_res,
                    execution_result=exec_res,
                    detector_result=det_res,
                    ground_truth_comparison=gt_comp,
                    verdict=det_res.verdict,
                    duration_sec=round(time.monotonic() - att_start, 4),
                )
                state.attempts.append(att_record)
                if attempt_callback:
                    attempt_callback(att_record)

                if repeated_source:
                    break

                diag_list: List[str] = []
                if det_res.error_reason:
                    diag_list.append(det_res.error_reason)
                if det_res.raw_stderr:
                    diag_list.append(det_res.raw_stderr.strip())

                decision = decide_next_step(
                    state=state,
                    policy=self.config.retry_policy,
                    attempt_number=attempt_num,
                    verdict=det_res.verdict,
                    diagnostics=diag_list,
                    comparison=gt_comp,
                )
                if not decision.should_retry or decision.trigger_reason is None:
                    break

                current_trigger = decision.trigger_reason
                repair_out = self.repair_agent.repair(
                    original_phase_b_source=phase_b_source,
                    failed_instrumented_source=candidate_source,
                    context_report=context_report,
                    trigger_reason=decision.trigger_reason,
                    diagnostics=decision.diagnostics,
                )
                candidate_source = repair_out.repaired_source

        first_att = state.attempts[0]
        last_att = state.attempts[-1]
        total_dur = time.monotonic() - start_wall

        result = ProgramExperimentResult(
            experiment_id=experiment_id,
            program_id=prog_id,
            source_path=str(src_p),
            concurrency_model=context_report.concurrency_model,
            evaluation_mode=self.config.evaluation_mode,
            model_name=self.config.model.model_name,
            prompt_version=self.config.model.prompt_version,
            phase_a_executed=phase_b_res.phase_a_executed,
            phase_b_source_path=phase_b_saved_path,
            final_instrumented_source_path=final_instrumented_path,
            first_attempt_verdict=first_att.verdict,
            final_verdict=last_att.verdict,
            total_attempts=len(state.attempts),
            repair_attempts_used=max(0, len(state.attempts) - 1),
            compile_succeeded=bool(last_att.compile_result and last_att.compile_result.succeeded),
            validation_passed=bool(last_att.validation_report and last_att.validation_report.passed),
            runtime_succeeded=last_att.verdict.is_conclusive,
            races_detected=(
                last_att.detector_result.races_detected if last_att.detector_result else []
            ),
            ground_truth=state.ground_truth_for_metrics,
            first_attempt_comparison=first_att.ground_truth_comparison,
            final_comparison=last_att.ground_truth_comparison,
            attempts=state.attempts,
            total_duration_sec=round(total_dur, 4),
            timestamp_utc=datetime.now(timezone.utc).isoformat(),
            tags=state.tags,
        )

        if prog_artifacts_dir is not None:
            (prog_artifacts_dir / "result.json").write_text(
                result.model_dump_json(indent=2),
                encoding="utf-8",
            )
            if final_instrumented_path and Path(final_instrumented_path).exists():
                (prog_artifacts_dir / "final_instrumented.c").write_text(
                    Path(final_instrumented_path).read_text(encoding="utf-8"),
                    encoding="utf-8",
                )
            summary_md = generate_program_summary_markdown(
                result=result,
                phase_b_result=phase_b_res,
                context_report=context_report,
            )
            (prog_artifacts_dir / "summary_report.md").write_text(
                summary_md,
                encoding="utf-8",
            )
            reports_dir = prog_artifacts_dir.parent.parent / "reports"
            reports_dir.mkdir(parents=True, exist_ok=True)
            (reports_dir / f"{prog_id}_summary.md").write_text(
                summary_md,
                encoding="utf-8",
            )

        return result

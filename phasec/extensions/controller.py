"""Reporting and explicit opt-ins around the unchanged upstream controller.

The default delegates to upstream agents, compiler, validators, executor and
runtime. Optional preparation/argument adapters are scoped to one program in
one worker process; they never replace the default detection rules.
"""
from __future__ import annotations

import asyncio
import json
import os
import signal
import subprocess
import time
from contextlib import ExitStack, contextmanager
from datetime import datetime, timezone
from pathlib import Path
from unittest.mock import patch

from phasec.agents import ProgramContextAgent, InstrumentationAgent, InstrumentationReviewAgent, RepairAgent
from phasec.budget import program_budget, ProgramBudgetExceeded, progress
from phasec.locations import localize_program_result
from phasec.models.schemas import ProgramExperimentResult, RaceVerdict
from phasec.orchestration.controller import PhaseCPipelineController as UpstreamController
from phasec.orchestration.state import evaluate_ground_truth


def bounded_arguments(source):
    if '#define BOTS_APP_NAME "FFT"' in source and "BOTS_APP_USES_ARG_SIZE" in source:
        return ["-n","4096"]
    if "sparselu_par_call" in source and "submatrix_size" in source:
        return ["-n","8","-m","8","-i","1"]
    if "ParseCommandLineOptions" in source and "VolumeError" in source:
        return ["-s","5","-i","2"]
    if "RSBench" in source and "simulation_method" in source:
        return ["-m","event","-s","small","-l","4000","-t","4"]
    return None


def _large(config, *sources):
    return config.source_context.enabled and max(map(len,sources),default=0)>config.source_context.inline_max_chars


class ContextAdapter(ProgramContextAgent):
    def analyze(self,source,program_id="program"):
        if not _large(self.config,source):
            report=super().analyze(source,program_id)
        else:
            from phasec.extensions.agents.context_agent import ProgramContextAgent as Windowed
            report=Windowed(self.config,self.llm_responder).analyze(source,program_id)
        if self.config.source_context.compiler_private_scopes:
            from phasec.extensions.compiler_evidence import refine_firstprivate_context
            report=refine_firstprivate_context(source,report,self.config)
        if self.config.source_context.normalize_assignment_candidates:
            from phasec.extensions.compiler_evidence import normalize_assignment_candidates
            report,_=normalize_assignment_candidates(source,report,self.config)
        if self.config.source_context.native_compatibility:
            from phasec.extensions.aio_events import aio_request_events
            _,report,_=aio_request_events(source,'#include "drace_c.h"\n'+source,report,self.config)
        return report


class InstrumentationAdapter(InstrumentationAgent):
    def instrument(self,source,context):
        if not _large(self.config,source):
            result=super().instrument(source,context)
        else:
            from phasec.extensions.agents.instrumentation_agent import InstrumentationAgent as Windowed
            result=Windowed(self.config,self.llm_responder).instrument(source,context)
        if self.config.source_context.native_compatibility:
            from phasec.extensions.aio_events import aio_request_events
            result.instrumented_source,_,_=aio_request_events(source,result.instrumented_source,context,self.config)
        return result


class ReviewAdapter(InstrumentationReviewAgent):
    def review(self,original_phase_b_source,instrumented_source,context_report):
        if not _large(self.config,original_phase_b_source,instrumented_source):
            return super().review(original_phase_b_source,instrumented_source,context_report)
        from phasec.extensions.agents.review_agent import InstrumentationReviewAgent as Windowed
        report=Windowed(self.config,self.llm_responder).review(
            original_phase_b_source,instrumented_source,context_report)
        if report.incomplete and not report.used_fallback:
            raise RuntimeError(report.agent_error or "Optional windowed review unavailable")
        return report


class RepairAdapter(RepairAgent):
    def repair(self,original_phase_b_source,failed_instrumented_source,context_report,trigger_reason,diagnostics):
        if (self.config.source_context.deterministic_read_repairs
                and trigger_reason.value=="validation_error"):
            from phasec.extensions.read_repairs import repair_scalar_reads
            from phasec.models.schemas import RepairOutput
            repaired=repair_scalar_reads(original_phase_b_source,failed_instrumented_source,
                                         context_report,diagnostics,self.config)
            if repaired is not None:
                return RepairOutput(repaired_source=repaired,trigger_reason=trigger_reason,
                    root_cause_diagnosis="Review-requested scalar reads verified against Clang bindings and original source coordinates.",
                    changes_made=["Inserted proven drace_read events; original program tokens unchanged."])
        if not _large(self.config,original_phase_b_source,failed_instrumented_source):
            return super().repair(original_phase_b_source,failed_instrumented_source,context_report,trigger_reason,diagnostics)
        from phasec.extensions.agents.repair_agent import RepairAgent as Windowed
        return Windowed(self.config,self.llm_responder).repair(
            original_phase_b_source,failed_instrumented_source,context_report,trigger_reason,diagnostics)


@contextmanager
def optional_preparation(config,explicit_args):
    from phasec.integrations import phase_b
    from phasec.orchestration import controller
    from phasec.tools import executor
    with ExitStack() as stack:
        if config.model.transient_request_retries:
            from phasec.extensions.resilient_requests import resilient_transport
            stack.enter_context(resilient_transport(config))
        selected=explicit_args if explicit_args is not None else config.detector.program_args
        if selected is not None or config.detector.workload_profile=="bounded":
            original=executor.infer_program_cli_args
            def infer(source):
                if selected is not None:
                    return list(selected)
                bounded=bounded_arguments(source)
                return bounded if bounded is not None else original(source)
            stack.enter_context(patch.object(executor,"infer_program_cli_args",infer))
        if config.phase_b.partial_join_groups:
            from phasec.extensions.partial_joins import analyze_pthreads
            stack.enter_context(patch.object(phase_b.PhaseAPriAnalyzer,"analyze_pthreads",analyze_pthreads))
        stack.enter_context(reliability_fixes(config))
        if config.phase_b.trim_blank_lines or config.phase_b.trim_trailing_whitespace:
            from phasec.source import trim_source_lines
            original_prepare=controller.prepare_phase_b_input
            def prepare(*args,**kwargs):
                prepared=original_prepare(*args,**kwargs)
                prepared.cleaned_source=trim_source_lines(prepared.cleaned_source,
                    trim_blank_lines=config.phase_b.trim_blank_lines,
                    trim_trailing_whitespace=config.phase_b.trim_trailing_whitespace)
                return prepared
            stack.enter_context(patch.object(controller,"prepare_phase_b_input",prepare))
        yield


@contextmanager
def reliability_fixes(config):
    """Opt-in corrections from docs/RELIABILITY_FIXES.md; each flag is off by default."""
    fixes = config.fixes
    with ExitStack() as stack:
        from phasec.extensions.validator_fixes import validator_fixes
        stack.enter_context(validator_fixes(config))
        if fixes.min_request_sec or fixes.context_budget_per_window_sec:
            from phasec.budget import llm_budget_options
            stack.enter_context(llm_budget_options(fixes.min_request_sec, fixes.context_budget_per_window_sec))
        if fixes.worksharing_barrier_at_end:
            from phasec.extensions.barrier_phases import analyze_openmp
            from phasec.integrations import phase_b
            stack.enter_context(patch.object(phase_b.PhaseAPriAnalyzer, "analyze_openmp", analyze_openmp))
        if fixes.darwin_pthread_barrier or fixes.linux_dwarf_aranges:
            import re
            import sys
            from phasec.config import PROJECT_ROOT
            from phasec.integrations import phase_b
            from phasec.tools import compiler
            from phasec.extensions import compiler_evidence
            original_flags = phase_b.platform_compat_flags
            header = str(PROJECT_ROOT / "runtime/compat/pthread_barrier_darwin.h")
            uses_clang = "clang" in Path(config.compiler.c_compiler).name
            def flags(source):
                result = list(original_flags(source))
                if (fixes.darwin_pthread_barrier and sys.platform == "darwin"
                        and re.search(r"\bpthread_barrier_", source)):
                    result += ["-include", header]
                if fixes.linux_dwarf_aranges and sys.platform.startswith("linux") and uses_clang:
                    # libdw finds a compile unit through .debug_aranges, which clang omits by default;
                    # without it pri.so resolves no lines and Phase A writes an empty trace.
                    result += ["-gdwarf-aranges"]
                return result
            for module in (phase_b, compiler, compiler_evidence):
                stack.enter_context(patch.object(module, "platform_compat_flags", flags))
        yield


@contextmanager
def owned_subprocesses(enabled):
    """Cancellation cleanup for explicitly selected parallel/budgeted runs."""
    if not enabled:
        yield
        return
    original=subprocess.Popen
    children=[]
    def start(*args,**kwargs):
        process=original(*args,**kwargs)
        children.append((process,kwargs.get("start_new_session",False)))
        return process
    with patch.object(subprocess,"Popen",start):
        try:
            yield
        except BaseException:
            for process,group in children:
                if process.poll() is None:
                    try:
                        os.killpg(process.pid,signal.SIGKILL) if group else process.kill()
                    except ProcessLookupError:
                        pass
                    process.wait(timeout=5)
            raise


def _cancel_pending_adk():
    from phasec.agents import base
    loop=base._PERSISTENT_LOOP
    if loop is not None and not loop.is_closed() and not loop.is_running():
        pending=[task for task in asyncio.all_tasks(loop) if not task.done()]
        for task in pending:
            task.cancel()
        if pending:
            try:
                loop.run_until_complete(asyncio.wait_for(asyncio.gather(*pending,return_exceptions=True),5))
            except BaseException:
                pass


class ReportingController(UpstreamController):
    def __init__(self,config,context_agent=None,instrumentation_agent=None,review_agent=None,repair_agent=None):
        if config.source_context.task_barrier_joins:
            from phasec.extensions.native_v4 import native_runtime_config
            config=native_runtime_config(config)
        if config.source_context.enabled:
            context_agent=context_agent or ContextAdapter(config)
            instrumentation_agent=instrumentation_agent or InstrumentationAdapter(config)
            review_agent=review_agent or ReviewAdapter(config)
            repair_agent=repair_agent or RepairAdapter(config)
        super().__init__(config,context_agent,instrumentation_agent,review_agent,repair_agent)
        from phasec.extensions.agent_reliability import install_agent_wrappers
        self._agent_failures=install_agent_wrappers(self)

    def run_program(self,source_path,program_id=None,experiment_id="single_run",ground_truth=None,
                    artifacts_dir=None,tags=None,attempt_callback=None,program_args=None,progress_callback=None):
        started=time.monotonic()
        pid=program_id or Path(source_path).stem
        directory=Path(artifacts_dir)/pid if artifacts_dir else None
        attempts=[]
        compatibility=[]
        def emit(event):
            if directory:
                directory.mkdir(parents=True,exist_ok=True)
                (directory/"progress.json").write_text(json.dumps(dict(program_id=pid,**event),indent=2))
            if progress_callback:
                progress_callback(dict(program_id=pid,**event))
        def record(attempt):
            attempts.append(attempt)
            emit(dict(stage="attempt complete",attempt=attempt.attempt_number,elapsed_sec=round(time.monotonic()-started,2)))
            if attempt_callback:
                attempt_callback(attempt)
        emit(dict(stage="upstream pipeline",elapsed_sec=0))
        from phasec.extensions.agent_reliability import AgentFailureLog, annotate_result, window_fallback
        failures=self._agent_failures
        if failures is not None:
            failures.clear()
        elif self.config.fixes.window_fallback:
            failures=AgentFailureLog()
        try:
            with ExitStack() as stack:
                if failures is not None:
                    stack.enter_context(window_fallback(self.config,failures.tags))
                stack.enter_context(owned_subprocesses(self.config.batch_workers>1 or self.config.program_timeout_sec is not None))
                stack.enter_context(optional_preparation(self.config,program_args))
                if self.config.source_context.native_compatibility:
                    from phasec.extensions.native_v4 import native_compatibility
                    compatibility=stack.enter_context(native_compatibility(self.config,program_args))
                if self.config.program_timeout_sec is not None:
                    stack.enter_context(program_budget(self.config.program_timeout_sec,emit))
                    progress("upstream pipeline")
                result=super().run_program(source_path,pid,experiment_id,ground_truth,artifacts_dir,tags,record)
        except KeyboardInterrupt:
            _cancel_pending_adk()
            emit(dict(stage="interrupted",elapsed_sec=round(time.monotonic()-started,2)))
            raise
        except (Exception,ProgramBudgetExceeded) as exc:
            _cancel_pending_adk()
            comparison=evaluate_ground_truth(None,RaceVerdict.AGENT_ERROR,ground_truth)
            result=ProgramExperimentResult(experiment_id=experiment_id,program_id=pid,source_path=str(Path(source_path).resolve()),
                concurrency_model="serial",evaluation_mode=self.config.evaluation_mode,model_name=self.config.model.model_name,
                prompt_version=self.config.model.prompt_version,first_attempt_verdict=attempts[0].verdict if attempts else RaceVerdict.AGENT_ERROR,
                final_verdict=RaceVerdict.AGENT_ERROR,total_attempts=max(1,len(attempts)),attempts=attempts,
                ground_truth=ground_truth,final_comparison=comparison,
                agent_error=f"{type(exc).__name__}: {exc}",tags=list(tags or [])+(["budget:exhausted"] if isinstance(exc,ProgramBudgetExceeded) else []),
                total_duration_sec=round(time.monotonic()-started,4),timestamp_utc=datetime.now(timezone.utc).isoformat())
        result=annotate_result(result,failures,self.config)
        if directory:
            if self.config.source_context.native_compatibility:
                (directory/"native_compatibility.json").write_text(json.dumps(compatibility,indent=2))
            prepared=directory/"phase_b_augmented.c"
            if prepared.exists():
                from phasec.extensions.location_mapping import location_mapping
                try:
                    with location_mapping(self.config):
                        localize_program_result(result,Path(source_path).read_text(),prepared.read_text(),str(Path(source_path).resolve()),
                            map_output=directory/"source_map.json")
                except (OSError,ValueError) as exc:
                    # Reporting must never turn a successful detection into a failure.
                    result.tags.append("source_mapping:unavailable")
                    emit(dict(stage="location mapping unavailable",error=str(exc)))
            from phasec.tools.executor import infer_program_cli_args
            selected=program_args if program_args is not None else self.config.detector.program_args
            if selected is None:
                selected=(bounded_arguments(Path(source_path).read_text()) if self.config.detector.workload_profile=="bounded" else None)
            if selected is None:
                selected=infer_program_cli_args(Path(source_path).read_text())
            workload=dict(profile=self.config.detector.workload_profile,program_args=selected)
            if compatibility:
                workload['execution_scenarios']=[event for event in compatibility if event['kind']=='native_input']
            (directory/"workload.json").write_text(json.dumps(workload,indent=2))
            (directory/"result.json").write_text(result.model_dump_json(indent=2))
            from phasec.experiments.reporting import generate_program_summary_markdown
            report=generate_program_summary_markdown(result)
            saved_report=directory/"summary_report.md"
            marker="## 3. Phase A (`pri.so`) & Phase B Preparation"
            if saved_report.exists():
                previous=saved_report.read_text()
                if marker in previous and marker in report:
                    # Keep the original phase/context notes and attempt history.
                    report=report.split(marker,1)[0]+marker+previous.split(marker,1)[1]
            (directory/"summary_report.md").write_text(report)
            reports=directory.parent.parent/"reports"
            reports.mkdir(parents=True,exist_ok=True)
            (reports/(pid+"_summary.md")).write_text(report)
        emit(dict(stage="complete",elapsed_sec=round(time.monotonic()-started,2),verdict=result.final_verdict.value))
        return result

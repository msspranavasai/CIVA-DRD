"""Role 1: Program Context Agent (`ProgramContextAgent`) built with Google ADK."""

from __future__ import annotations

import json
from typing import Callable, Optional

from google.adk.agents import Agent

from phasec.agents.base import (
    create_adk_agent,
    extract_json_from_response,
    run_adk_agent_sync,
)
from phasec.models.schemas import PipelineConfig, ProgramContextReport
from phasec.prompts import load_prompt_template
from phasec.tools.source_inspection import inspect_program_source


def static_source_inspection_tool(source_code: str, program_id: str = "program") -> str:
    """ADK Tool: Deterministically inspect C/OpenMP/Pthreads source code and return JSON report."""
    report = inspect_program_source(source_code, program_id=program_id)
    return report.model_dump_json(indent=2)


def build_context_adk_agent(config: PipelineConfig) -> Agent:
    """Construct the Google ADK `ProgramContextAgent`."""
    instruction = load_prompt_template("context_agent.md")
    return create_adk_agent(
        name="program_context_agent",
        description="Analyzes OpenMP and Pthreads source code, phase IDs, and shared memory access candidates.",
        instruction=instruction,
        config=config,
        tools=[static_source_inspection_tool],
    )


class ProgramContextAgent:
    """Hybrid ADK + deterministic Program Context Agent."""

    def __init__(
        self,
        config: PipelineConfig,
        llm_responder: Optional[Callable[[str], str]] = None,
    ):
        self.config = config
        self.adk_agent = build_context_adk_agent(config)
        self.llm_responder = llm_responder

    def _sanitize_report(
        self,
        report: ProgramContextReport,
        baseline: ProgramContextReport,
    ) -> ProgramContextReport:
        """Ensure deterministic line_to_phase_map and filter out private/unannotated/harness accesses."""
        if baseline.line_to_phase_map:
            report.line_to_phase_map = dict(baseline.line_to_phase_map)
            report.phase_ids_present = list(baseline.phase_ids_present)

        private_set = set(report.private_variables) | set(baseline.private_variables)
        baseline_shared = set(baseline.shared_variables)
        skip_funcs = {"ompt_signal", "ompt_wait"}

        filtered_accesses = []
        for acc in report.candidate_accesses:
            if acc.variable in private_set:
                continue
            if acc.function_name in skip_funcs:
                continue
            if baseline_shared and acc.variable not in baseline_shared:
                continue
            if baseline.line_to_phase_map and acc.line_number not in baseline.line_to_phase_map:
                continue
            if acc.line_number in baseline.line_to_phase_map:
                acc.phase_id = baseline.line_to_phase_map[acc.line_number]
            filtered_accesses.append(acc)

        report.candidate_accesses = filtered_accesses or list(baseline.candidate_accesses)
        if baseline_shared:
            report.shared_variables = [
                v for v in report.shared_variables if v in baseline_shared and v not in private_set
            ] or list(baseline.shared_variables)
        return report

    def analyze(
        self,
        phase_b_source: str,
        program_id: str = "program",
    ) -> ProgramContextReport:
        """Analyze Phase B source code and return a validated `ProgramContextReport`."""
        baseline_report = inspect_program_source(phase_b_source, program_id=program_id)

        user_prompt = (
            f"Analyze the following Phase B C/OpenMP/Pthreads program (`{program_id}`) and "
            f"verify or refine its `ProgramContextReport` JSON:\n\n"
            f"```c\n{phase_b_source}\n```\n\n"
            f"Baseline deterministic analysis:\n```json\n{baseline_report.model_dump_json(indent=2)}\n```"
        )

        if self.llm_responder is not None:
            raw = self.llm_responder(user_prompt)
            parsed = extract_json_from_response(raw)
            if parsed:
                try:
                    return self._sanitize_report(
                        ProgramContextReport.model_validate(parsed), baseline_report
                    )
                except Exception:
                    pass
            return baseline_report

        if self.config.model.allow_deterministic_fallback:
            try:
                raw = run_adk_agent_sync(self.adk_agent, user_prompt)
                parsed = extract_json_from_response(raw)
                if parsed:
                    return self._sanitize_report(
                        ProgramContextReport.model_validate(parsed), baseline_report
                    )
            except Exception:
                return baseline_report
            return baseline_report

        raw = run_adk_agent_sync(self.adk_agent, user_prompt)
        parsed = extract_json_from_response(raw)
        if parsed:
            try:
                report = ProgramContextReport.model_validate(parsed)
                return self._sanitize_report(report, baseline_report)
            except Exception:
                return baseline_report
        return baseline_report


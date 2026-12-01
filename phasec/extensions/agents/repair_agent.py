"""Role 4: Repair Agent (`RepairAgent`) built with Google ADK."""

from __future__ import annotations

import re
from typing import Callable, List, Optional

from google.adk.agents import Agent

from phasec.extensions.adk import (
    create_adk_agent,
    extract_c_code_from_response,
    run_adk_agent_sync,
)
from phasec.models.schemas import (
    PipelineConfig,
    ProgramContextReport,
    RepairOutput,
    RepairTriggerReason,
)
from phasec.prompts import load_prompt_template
from phasec.tools.source_inspection import deterministic_instrument_source
from phasec.tools.source_context import needs_windows, windowed_edit, context_summary


def coverage_repair_lines(original: str, candidate: str, diagnostics: List[str]):
    """Locate complete candidate windows for precise coverage-only diagnostics.

    Other errors retain a full repair pass. Ambiguous/deleted source anchors
    also fall back to that pass; never infer offsets after instrumentation.
    """
    if diagnostics and all(re.match(r"Candidate line \d+: ", d) for d in diagnostics):
        lines = {int(re.match(r"Candidate line (\d+):", d)[1]) for d in diagnostics}
        for diagnostic in diagnostics:
            for start, end in re.findall(r"\blines? (\d+)-(\d+)\b", diagnostic):
                if int(end)-int(start) > 100:
                    return None
                lines.update(range(int(start), int(end)+1))
        return lines if all(0 < n <= len(candidate.splitlines()) for n in lines) else None
    if diagnostics and any(re.match(r"Line \d+: address ", d) for d in diagnostics):
        direct, coverage = set(), []
        for diagnostic in diagnostics:
            match = re.match(r"Line (\d+): address ", diagnostic)
            if match:
                direct.add(int(match[1]))
            elif diagnostic.startswith("These shared accesses have no `drace_*` call for that location and line:"):
                coverage.append(diagnostic)
            else:
                return None
        if coverage:
            other = coverage_repair_lines(original, candidate, coverage)
            if other is None:
                return None
            direct.update(other)
        return direct if all(0 < n <= len(candidate.splitlines()) for n in direct) else None
    if not diagnostics or not all(d.startswith(
            "These shared accesses have no `drace_*` call for that location and line:") for d in diagnostics):
        return None
    numbers = {int(n) for d in diagnostics for n in re.findall(r"\bline (\d+)\)", d)}
    original_lines = original.splitlines()
    candidate_lines = candidate.splitlines()
    result = set()
    for number in numbers:
        if not 0 < number <= len(original_lines):
            return None
        anchor = original_lines[number-1].strip()
        matches = [n for n, line in enumerate(candidate_lines, 1) if line.strip() == anchor]
        if len(matches) != 1:
            return None
        result.add(matches[0])
    return result or None


def build_repair_adk_agent(config: PipelineConfig) -> Agent:
    """Construct the Google ADK `RepairAgent`."""
    instruction = load_prompt_template("repair_agent.md")
    instruction += "\nWhen the request asks for exact-match edit JSON, use that output contract instead of complete source.\n"
    return create_adk_agent(
        name="repair_agent",
        description="Repairs compilation errors, validation errors, runtime crashes, or oracle-guided instrumentation discrepancies.",
        instruction=instruction,
        config=config,
    )


class RepairAgent:
    """Google ADK Repair Agent for iterative compilation, validation, runtime, and oracle-guided repair."""

    def __init__(
        self,
        config: PipelineConfig,
        llm_responder: Optional[Callable[[str], str]] = None,
    ):
        self.config = config
        self.adk_agent = build_repair_adk_agent(config)
        self.llm_responder = llm_responder

    def build_repair_prompt(
        self,
        original_phase_b_source: str,
        failed_instrumented_source: str,
        context_report: ProgramContextReport,
        trigger_reason: RepairTriggerReason,
        diagnostics: List[str],
    ) -> str:
        diag_text = "\n".join(f"- {d}" for d in diagnostics)[:6000]
        return (
            f"Repair the instrumented C/OpenMP/Pthreads program.\n\n"
            f"### Repair Trigger Reason: `{trigger_reason.value}`\n"
            f"### Diagnostic Feedback\n{diag_text}\n\n"
            f"### Program Context Summary\n"
            f"- Concurrency model: `{context_report.concurrency_model.value}`\n"
            f"- Recommended thread ID expression: `{context_report.thread_id_expression}`\n"
            f"- Shared variables: `{context_report.shared_variables}`\n"
            f"- Candidate accesses:\n```json\n"
            + context_summary(context_report)
            + "\n```\n\n"
            f"### Original Phase B Source (preserve all statements and `//phase id:N` comments)\n"
            f"```c\n{original_phase_b_source}```\n\n"
            f"### Failed Instrumented Source\n"
            f"```c\n{failed_instrumented_source}```\n\n"
            "Output the complete, repaired C program inside a ```c ... ``` code block."
        )

    def repair(
        self,
        original_phase_b_source: str,
        failed_instrumented_source: str,
        context_report: ProgramContextReport,
        trigger_reason: RepairTriggerReason,
        diagnostics: List[str],
    ) -> RepairOutput:
        """Generate a repaired instrumented C source."""
        if needs_windows(self.config, original_phase_b_source, failed_instrumented_source):
            respond = self.llm_responder or (lambda p: run_adk_agent_sync(
                self.adk_agent, p, timeout_sec=self.config.model.request_timeout_sec,
                max_llm_calls=self.config.model.max_llm_calls))
            repaired = windowed_edit(
                failed_instrumented_source, context_report, self.config, respond,
                "Repair instrumentation only. Trigger: " + trigger_reason.value +
                "\nDiagnostics (excerpt): " + "\n".join(diagnostics)[:6000],
                reference=original_phase_b_source,
                owned_lines=coverage_repair_lines(original_phase_b_source,
                                                 failed_instrumented_source, diagnostics))
            return RepairOutput(repaired_source=repaired, trigger_reason=trigger_reason,
                                changes_made=["Applied exact-match edits to bounded source windows."])
        prompt = self.build_repair_prompt(
            original_phase_b_source=original_phase_b_source,
            failed_instrumented_source=failed_instrumented_source,
            context_report=context_report,
            trigger_reason=trigger_reason,
            diagnostics=diagnostics,
        )

        if self.llm_responder is not None:
            raw_resp = self.llm_responder(prompt)
            repaired_code = extract_c_code_from_response(raw_resp)
            return RepairOutput(
                repaired_source=repaired_code,
                trigger_reason=trigger_reason,
                root_cause_diagnosis="; ".join(diagnostics[:2]),
                changes_made=["Applied repair from custom LLM responder."],
                used_fallback=False,
            )

        try:
            raw_resp = run_adk_agent_sync(self.adk_agent, prompt, timeout_sec=self.config.model.request_timeout_sec, max_llm_calls=self.config.model.max_llm_calls)
            repaired_code = extract_c_code_from_response(raw_resp)
            if not repaired_code.strip():
                raise ValueError("ADK RepairAgent returned empty source.")
            return RepairOutput(
                repaired_source=repaired_code,
                trigger_reason=trigger_reason,
                root_cause_diagnosis="; ".join(diagnostics[:2]),
                changes_made=["Applied repair via Google ADK RepairAgent."],
                used_fallback=False,
            )
        except Exception as exc:
            if not self.config.model.allow_deterministic_fallback:
                raise
            fallback_src = deterministic_instrument_source(original_phase_b_source, context_report)
            return RepairOutput(
                repaired_source=fallback_src,
                trigger_reason=trigger_reason,
                root_cause_diagnosis=f"Deterministic repair fallback ({type(exc).__name__}): {'; '.join(diagnostics[:2])}",
                changes_made=["Re-instrumented from clean Phase B source using deterministic reference analyzer."],
                used_fallback=True,
            )


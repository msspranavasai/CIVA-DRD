"""Role 4: Repair Agent (`RepairAgent`) built with Google ADK."""

from __future__ import annotations

from typing import Callable, List, Optional

from google.adk.agents import Agent

from phasec.agents.base import (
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


def build_repair_adk_agent(config: PipelineConfig) -> Agent:
    """Construct the Google ADK `RepairAgent`."""
    instruction = load_prompt_template("repair_agent.md")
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
        diag_text = "\n".join(f"- {d}" for d in diagnostics)
        return (
            f"Repair the instrumented C/OpenMP/Pthreads program.\n\n"
            f"### Repair Trigger Reason: `{trigger_reason.value}`\n"
            f"### Diagnostic Feedback\n{diag_text}\n\n"
            f"### Program Context Summary\n"
            f"- Concurrency model: `{context_report.concurrency_model.value}`\n"
            f"- Recommended thread ID expression: `{context_report.thread_id_expression}`\n"
            f"- Shared variables: `{context_report.shared_variables}`\n"
            f"- Candidate accesses:\n```json\n"
            + "\n".join(a.model_dump_json() for a in context_report.candidate_accesses)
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
            raw_resp = run_adk_agent_sync(self.adk_agent, prompt)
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


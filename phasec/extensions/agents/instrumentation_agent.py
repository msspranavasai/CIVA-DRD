"""Role 2: Instrumentation Agent (`InstrumentationAgent`) built with Google ADK."""

from __future__ import annotations

from typing import Callable, Optional

from google.adk.agents import Agent

from phasec.extensions.adk import (
    create_adk_agent,
    extract_c_code_from_response,
    run_adk_agent_sync,
)
from phasec.integrations.instrumentation_api import extract_drace_calls
from phasec.models.schemas import (
    InstrumentationOutput,
    PipelineConfig,
    ProgramContextReport,
)
from phasec.prompts import load_prompt_template
from phasec.tools.source_inspection import deterministic_instrument_source
from phasec.tools.source_context import needs_windows, windowed_edit


def build_instrumentation_adk_agent(config: PipelineConfig) -> Agent:
    """Construct the Google ADK `InstrumentationAgent`."""
    instruction = load_prompt_template("instrumentation_agent.md")
    instruction += "\nWhen the request asks for exact-match edit JSON, use that output contract instead of complete source.\n"
    return create_adk_agent(
        name="instrumentation_agent",
        description="Generates drace_c.h instrumentation for OpenMP and Pthreads C programs.",
        instruction=instruction,
        config=config,
    )


class InstrumentationAgent:
    """Google ADK Instrumentation Agent with structured prompt construction."""

    def __init__(
        self,
        config: PipelineConfig,
        llm_responder: Optional[Callable[[str], str]] = None,
    ):
        self.config = config
        self.adk_agent = build_instrumentation_adk_agent(config)
        self.llm_responder = llm_responder

    def build_instrumentation_prompt(
        self,
        phase_b_source: str,
        context_report: ProgramContextReport,
    ) -> str:
        """Construct the Phase B/C instrumentation prompt preserving `//phase id:N` comments."""
        numbered_lines = "\n".join(
            f"{idx:4d}: {line}"
            for idx, line in enumerate(phase_b_source.splitlines(), start=1)
        )
        return (
            "Instrument the following C/OpenMP/Pthreads program using `drace_c.h` (`drace_read`, "
            "`drace_write`, `drace_atomic_read`, `drace_atomic_write`, `drace_tid`).\n\n"
            f"### Program Context Summary\n"
            f"- Concurrency model: `{context_report.concurrency_model.value}`\n"
            f"- Recommended thread ID expression: `{context_report.thread_id_expression}`\n"
            f"- Phase IDs present: `{context_report.phase_ids_present}`\n"
            f"- Shared variables to instrument: `{context_report.shared_variables}`\n"
            f"- Private variables (do NOT instrument): `{context_report.private_variables}`\n"
            f"- Candidate shared accesses:\n```json\n"
            + "\n".join(a.model_dump_json() for a in context_report.candidate_accesses)
            + "\n```\n\n"
            f"### Line-Numbered Reference (use exact line numbers as `callID` argument 4)\n"
            f"```c\n{numbered_lines}\n```\n\n"
            "Output the complete, compilable instrumented C program inside a ```c ... ``` code block."
        )

    def instrument(
        self,
        phase_b_source: str,
        context_report: ProgramContextReport,
    ) -> InstrumentationOutput:
        """Generate instrumented C source using the ADK InstrumentationAgent."""
        prompt = self.build_instrumentation_prompt(phase_b_source, context_report)
        if needs_windows(self.config, prompt):
            try:
                respond = self.llm_responder or (lambda p: run_adk_agent_sync(
                    self.adk_agent, p, timeout_sec=self.config.model.request_timeout_sec))
                source = windowed_edit(
                    phase_b_source, context_report, self.config, respond,
                    "Instrument every shared access using drace_c.h. Each window must be examined, "
                    "including accesses not found by the deterministic candidate analyzer.")
                calls = [c for c in extract_drace_calls(source) if c.is_memory_event]
                return InstrumentationOutput(
                    instrumented_source=source, inserted_calls_count=len(calls),
                    rationale="Instrumented all source windows with exact-match edits and bounded retrieval.",
                    agent_model=self.config.model.model_name)
            except Exception:
                if not self.config.model.allow_deterministic_fallback:
                    raise
                source = deterministic_instrument_source(phase_b_source, context_report)
                return InstrumentationOutput(
                    instrumented_source=source, used_fallback=True,
                    rationale="Windowed instrumentation failed; deterministic fallback.",
                    agent_model=self.config.model.model_name + "+fallback")
        if self.llm_responder is not None:
            raw_resp = self.llm_responder(prompt)
            c_code = extract_c_code_from_response(raw_resp)
            calls = [c for c in extract_drace_calls(c_code) if c.is_memory_event]
            return InstrumentationOutput(
                instrumented_source=c_code,
                inserted_calls_count=len(calls),
                rationale="Generated via custom LLM responder.",
                used_fallback=False,
                agent_model=self.config.model.model_name,
            )

        try:
            raw_resp = run_adk_agent_sync(self.adk_agent, prompt, timeout_sec=self.config.model.request_timeout_sec, max_llm_calls=self.config.model.max_llm_calls)
            c_code = extract_c_code_from_response(raw_resp)
            if not c_code.strip():
                raise ValueError("ADK InstrumentationAgent returned empty source.")
            calls = [c for c in extract_drace_calls(c_code) if c.is_memory_event]
            return InstrumentationOutput(
                instrumented_source=c_code,
                inserted_calls_count=len(calls),
                rationale="Generated via Google ADK InstrumentationAgent.",
                used_fallback=False,
                agent_model=self.config.model.model_name,
            )
        except Exception as exc:
            if not self.config.model.allow_deterministic_fallback:
                raise
            fallback_src = deterministic_instrument_source(phase_b_source, context_report)
            calls = [c for c in extract_drace_calls(fallback_src) if c.is_memory_event]
            return InstrumentationOutput(
                instrumented_source=fallback_src,
                inserted_calls_count=len(calls),
                rationale=f"Deterministic fallback instrumentation (ADK call exception: {type(exc).__name__}).",
                used_fallback=True,
                agent_model=f"{self.config.model.model_name}+fallback",
            )


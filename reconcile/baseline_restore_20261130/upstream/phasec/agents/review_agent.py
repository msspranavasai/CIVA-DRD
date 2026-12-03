"""Role 3: Instrumentation Review Agent (`InstrumentationReviewAgent`) built with Google ADK."""

from __future__ import annotations

from typing import Callable, List, Optional

from google.adk.agents import Agent

from phasec.agents.base import (
    create_adk_agent,
    extract_json_from_response,
    run_adk_agent_sync,
)
from phasec.models.schemas import (
    PipelineConfig,
    ProgramContextReport,
    ReviewFinding,
    ReviewReport,
)
from phasec.prompts import load_prompt_template
from phasec.validation.coverage import run_pre_compile_validation


def build_review_adk_agent(config: PipelineConfig) -> Agent:
    """Construct the Google ADK `InstrumentationReviewAgent`."""
    instruction = load_prompt_template("review_agent.md")
    return create_adk_agent(
        name="instrumentation_review_agent",
        description="Reviews instrumented C/OpenMP/Pthreads code for drace_c.h API, phase ID, semantic, and coverage correctness.",
        instruction=instruction,
        config=config,
    )


class InstrumentationReviewAgent:
    """Hybrid ADK + deterministic static verification review agent."""

    def __init__(
        self,
        config: PipelineConfig,
        llm_responder: Optional[Callable[[str], str]] = None,
    ):
        self.config = config
        self.adk_agent = build_review_adk_agent(config)
        self.llm_responder = llm_responder

    def review(
        self,
        original_phase_b_source: str,
        instrumented_source: str,
        context_report: ProgramContextReport,
    ) -> ReviewReport:
        """Review candidate instrumented C source before compilation."""
        pre_val = run_pre_compile_validation(
            original_phase_b_source=original_phase_b_source,
            instrumented_source=instrumented_source,
            context=context_report,
        )

        findings: List[ReviewFinding] = []
        for cat_name, cat_res in pre_val.categories.items():
            for err in cat_res.errors:
                findings.append(
                    ReviewFinding(
                        severity="error",
                        category=cat_name,
                        message=err,
                    )
                )
            for warn in cat_res.warnings:
                findings.append(
                    ReviewFinding(
                        severity="warning",
                        category=cat_name,
                        message=warn,
                    )
                )

        deterministic_report = ReviewReport(
            approved=pre_val.passed,
            findings=findings,
            summary=(
                "All pre-compilation instrumentation checks passed."
                if pre_val.passed
                else f"Found {len(pre_val.all_errors)} validation error(s): {'; '.join(pre_val.all_errors[:3])}"
            ),
            suggested_fixes=pre_val.all_errors,
        )

        prompt = (
            "Review the following candidate instrumented C source against the original Phase B source.\n\n"
            f"### Original Phase B Source\n```c\n{original_phase_b_source}\n```\n\n"
            f"### Candidate Instrumented Source\n```c\n{instrumented_source}\n```\n\n"
            f"### Deterministic Static Check Findings\n```json\n{deterministic_report.model_dump_json(indent=2)}\n```"
        )

        if self.llm_responder is not None:
            raw = self.llm_responder(prompt)
            parsed = extract_json_from_response(raw)
            if parsed:
                try:
                    llm_rep = ReviewReport.model_validate(parsed)
                    if not pre_val.passed:
                        llm_rep.approved = False
                        llm_rep.findings.extend(findings)
                    return llm_rep
                except Exception:
                    pass
            return deterministic_report

        if not self.config.model.allow_deterministic_fallback:
            try:
                raw = run_adk_agent_sync(self.adk_agent, prompt)
                parsed = extract_json_from_response(raw)
                if parsed:
                    llm_rep = ReviewReport.model_validate(parsed)
                    if not pre_val.passed:
                        llm_rep.approved = False
                        for f in findings:
                            if f not in llm_rep.findings:
                                llm_rep.findings.append(f)
                    return llm_rep
            except Exception:
                return deterministic_report

        return deterministic_report


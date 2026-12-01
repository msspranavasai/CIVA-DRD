"""Role 3: Instrumentation Review Agent (`InstrumentationReviewAgent`) built with Google ADK."""

from __future__ import annotations

from typing import Callable, List, Optional

from google.adk.agents import Agent

from phasec.extensions.adk import (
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
from phasec.extensions.validation import field_access_macros
from phasec.validation.accessors import pure_accessor_calls
from phasec.tools.source_context import SourceIndex, needs_windows, request_json
from phasec.budget import progress

_REVIEW_CONTRACT = ('\nReturn JSON only: {"approved": true, "findings": '
    '[{"severity": "error", "category": "coverage", "line_number": 1, '
    '"message": "description"}], "summary": "text", "suggested_fixes": ["text"]}. '
    'Use an empty findings array if there are no findings. Set approved=false for any error.')


def _parse_review(data):
    report = ReviewReport.model_validate(data)
    report.incomplete = False
    report.used_fallback = False
    report.agent_error = None
    if any(f.severity.lower() == "error" for f in report.findings):
        report.approved = False
    return report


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

        # A rejected candidate already has actionable diagnostics. Spending a
        # full LLM pass over every window cannot make that candidate valid.
        if not pre_val.passed:
            return deterministic_report

        if needs_windows(self.config, original_phase_b_source, instrumented_source):
            # Full-file deterministic checks above remain authoritative. Examine
            # every candidate window; do not expand both full sources in a prompt.
            index = SourceIndex(instrumented_source, self.config)
            original_index = SourceIndex(original_phase_b_source, self.config)
            macro_context = ("\nSingle-evaluation field macros (these are valid lvalues, not function calls):\n"
                             + "\n".join(field_access_macros(instrumented_source).values()))
            accessors = pure_accessor_calls(original_phase_b_source)
            if accessors:
                macro_context += ("\nProven side-effect-free reference/pointer accessors from original source "
                                  "(arguments must still be free of side effects):\n" + ", ".join(sorted(accessors)))
            for number, window in enumerate(index.windows, 1):
                progress(window=number, windows=len(index.windows),
                         source_lines=f"{window.start}-{window.end}")
                prompt = (
                    "Review drace instrumentation in the numbered source window. Return "
                    "ReviewReport JSON. Check pragma adjacency, addresses, access kinds and "
                    "thread IDs. Do not approve missing instrumentation.\n" + _REVIEW_CONTRACT + "\n"
                    + index.numbered(window.start-self.config.source_context.overlap_lines,
                                     window.end+self.config.source_context.overlap_lines)
                    + "\nOriginal Phase B excerpts (read only):\n"
                    + original_index.supporting_context(window, exclude_owned=False)
                    + macro_context
                    + "\nStatic findings (excerpt): " + deterministic_report.model_dump_json(
                        exclude={"incomplete","used_fallback","agent_error"})[:4000])
                try:
                    respond = self.llm_responder or (lambda p: run_adk_agent_sync(
                        self.adk_agent, p, timeout_sec=self.config.model.request_timeout_sec,
                        max_llm_calls=self.config.model.max_llm_calls))
                    def parse_review(data):
                        report = _parse_review(data)
                        for finding in report.findings:
                            if (finding.severity.lower() == "error" and finding.line_number is not None
                                    and not window.start <= finding.line_number <= window.end):
                                raise ValueError(f"Report only errors on owned candidate lines {window.start}-{window.end}; "
                                                 "finding.line_number must use candidate coordinates, not callIDs.")
                        return report
                    review = request_json(self.config, prompt, respond, "review-v2", parse_review)
                    deterministic_report.approved &= review.approved
                    deterministic_report.findings.extend(review.findings)
                    deterministic_report.suggested_fixes.extend(review.suggested_fixes)
                    if not review.approved:
                        # A repair invalidates this candidate. Further windows
                        # are reviewed on its successor, reusing approved cache.
                        return deterministic_report
                except Exception as exc:
                    diagnostic = f"Review unavailable for lines {window.start}-{window.end}: {type(exc).__name__}: {exc}"
                    deterministic_report.agent_error = diagnostic
                    deterministic_report.incomplete = True
                    deterministic_report.used_fallback = self.config.model.allow_deterministic_fallback
                    deterministic_report.approved = bool(pre_val.passed and deterministic_report.used_fallback)
                    deterministic_report.findings.append(ReviewFinding(severity="warning",category="review_service",
                                                                     message=diagnostic))
                    deterministic_report.summary = ("Deterministic validation fallback; live review incomplete."
                                                    if deterministic_report.used_fallback else diagnostic)
                    return deterministic_report
            return deterministic_report

        prompt = (
            "Review the following candidate instrumented C source against the original Phase B source.\n\n" + _REVIEW_CONTRACT + "\n"
            f"### Original Phase B Source\n```c\n{original_phase_b_source}\n```\n\n"
            f"### Candidate Instrumented Source\n```c\n{instrumented_source}\n```\n\n"
            f"### Deterministic Static Check Findings\n```json\n{deterministic_report.model_dump_json(indent=2, exclude={'incomplete','used_fallback','agent_error'})}\n```"
        )

        if self.llm_responder is not None:
            raw = self.llm_responder(prompt)
            parsed = extract_json_from_response(raw)
            if parsed:
                try:
                    llm_rep = _parse_review(parsed)
                    if not pre_val.passed:
                        llm_rep.approved = False
                        llm_rep.findings.extend(findings)
                    return llm_rep
                except Exception:
                    pass
            return deterministic_report

        if not self.config.model.allow_deterministic_fallback:
            try:
                raw = run_adk_agent_sync(self.adk_agent, prompt, timeout_sec=self.config.model.request_timeout_sec, max_llm_calls=self.config.model.max_llm_calls)
                parsed = extract_json_from_response(raw)
                if parsed:
                    llm_rep = _parse_review(parsed)
                    if not pre_val.passed:
                        llm_rep.approved = False
                        for f in findings:
                            if f not in llm_rep.findings:
                                llm_rep.findings.append(f)
                    return llm_rep
            except Exception as exc:
                deterministic_report.approved = False
                deterministic_report.incomplete = True
                deterministic_report.agent_error = f"Review unavailable: {type(exc).__name__}: {exc}"
                return deterministic_report

        return deterministic_report


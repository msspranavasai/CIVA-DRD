"""Bounded retry policy for the Phase C repair and oracle refinement loop."""

from __future__ import annotations

from dataclasses import dataclass, field
from typing import List, Optional

from phasec.models.schemas import (
    EvaluationMode,
    GroundTruthComparison,
    RaceVerdict,
    RepairTriggerReason,
    RetryPolicyConfig,
)
from phasec.orchestration.state import ProgramWorkflowState


@dataclass
class RetryDecision:
    should_retry: bool
    trigger_reason: Optional[RepairTriggerReason] = None
    diagnostics: List[str] = field(default_factory=list)
    stop_reason: str = ""


def decide_next_step(
    state: ProgramWorkflowState,
    policy: RetryPolicyConfig,
    attempt_number: int,
    verdict: RaceVerdict,
    diagnostics: List[str],
    comparison: Optional[GroundTruthComparison] = None,
) -> RetryDecision:
    """Determine whether the controller should invoke RepairAgent for another attempt."""
    if attempt_number >= policy.max_total_attempts:
        return RetryDecision(
            should_retry=False,
            stop_reason=f"Reached maximum total attempts ({policy.max_total_attempts}).",
        )

    if verdict == RaceVerdict.VALIDATION_ERROR:
        if state.validation_repairs_used >= policy.max_validation_repairs:
            return RetryDecision(
                should_retry=False,
                stop_reason=f"Reached max validation repairs ({policy.max_validation_repairs}).",
            )
        state.validation_repairs_used += 1
        return RetryDecision(
            should_retry=True,
            trigger_reason=RepairTriggerReason.VALIDATION_ERROR,
            diagnostics=diagnostics,
        )

    if verdict == RaceVerdict.COMPILE_ERROR:
        if state.compile_repairs_used >= policy.max_compile_repairs:
            return RetryDecision(
                should_retry=False,
                stop_reason=f"Reached max compile repairs ({policy.max_compile_repairs}).",
            )
        state.compile_repairs_used += 1
        return RetryDecision(
            should_retry=True,
            trigger_reason=RepairTriggerReason.COMPILE_ERROR,
            diagnostics=diagnostics,
        )

    if verdict in (RaceVerdict.RUNTIME_ERROR, RaceVerdict.TIMEOUT):
        if state.runtime_repairs_used >= policy.max_runtime_repairs:
            return RetryDecision(
                should_retry=False,
                stop_reason=f"Reached max runtime repairs ({policy.max_runtime_repairs}).",
            )
        state.runtime_repairs_used += 1
        reason = (
            RepairTriggerReason.TIMEOUT
            if verdict == RaceVerdict.TIMEOUT
            else RepairTriggerReason.RUNTIME_ERROR
        )
        return RetryDecision(
            should_retry=True,
            trigger_reason=reason,
            diagnostics=diagnostics,
        )

    # Verdict is conclusive (RACE or NO_RACE)
    if state.evaluation_mode == EvaluationMode.BLIND:
        return RetryDecision(
            should_retry=False,
            stop_reason="Conclusive detector verdict reached in blind_evaluation mode.",
        )

    # In ORACLE_GUIDED mode, check if ground truth disagrees with the conclusive verdict
    if (
        state.evaluation_mode == EvaluationMode.ORACLE_GUIDED
        and comparison is not None
        and comparison.has_ground_truth
        and not comparison.verdict_matches
    ):
        if state.oracle_refinements_used >= policy.max_oracle_refinements:
            return RetryDecision(
                should_retry=False,
                stop_reason=f"Reached max oracle refinements ({policy.max_oracle_refinements}).",
            )
        feedback = state.get_oracle_feedback_for_agent(comparison)
        if feedback:
            state.oracle_refinements_used += 1
            return RetryDecision(
                should_retry=True,
                trigger_reason=RepairTriggerReason.ORACLE_DISCREPANCY,
                diagnostics=[feedback],
            )

    return RetryDecision(
        should_retry=False,
        stop_reason="Conclusive detector verdict reached.",
    )


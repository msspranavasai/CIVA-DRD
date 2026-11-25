"""Per-program workflow state and strict ground-truth access control."""

from __future__ import annotations

import hashlib
from typing import List, Optional, Set

from phasec.integrations.phase_b import PhaseBPreparationResult
from phasec.models.schemas import (
    AttemptRecord,
    DetectorResult,
    EvaluationMode,
    GroundTruthComparison,
    GroundTruthLabel,
    ProgramContextReport,
    RaceVerdict,
)


def compute_source_hash(source_code: str) -> str:
    normalized = "\n".join(line.rstrip() for line in source_code.strip().splitlines())
    return hashlib.sha256(normalized.encode("utf-8")).hexdigest()[:16]


def evaluate_ground_truth(
    detector_result: Optional[DetectorResult],
    verdict: RaceVerdict,
    ground_truth: Optional[GroundTruthLabel],
) -> GroundTruthComparison:
    """Compare a predicted verdict and detected race events against ground truth."""
    if ground_truth is None:
        return GroundTruthComparison(
            has_ground_truth=False,
            predicted_verdict=verdict,
        )

    expected = ground_truth.expected_verdict
    detected_phases = (
        sorted({e.phase_id for e in detector_result.races_detected})
        if detector_result is not None
        else []
    )

    if not verdict.is_conclusive:
        classification = "INCONCLUSIVE"
        verdict_matches = False
    elif expected == RaceVerdict.RACE and verdict == RaceVerdict.RACE:
        classification = "TP"
        verdict_matches = True
    elif expected == RaceVerdict.NO_RACE and verdict == RaceVerdict.NO_RACE:
        classification = "TN"
        verdict_matches = True
    elif expected == RaceVerdict.NO_RACE and verdict == RaceVerdict.RACE:
        classification = "FP"
        verdict_matches = False
    elif expected == RaceVerdict.RACE and verdict == RaceVerdict.NO_RACE:
        classification = "FN"
        verdict_matches = False
    else:
        classification = "INCONCLUSIVE"
        verdict_matches = expected == verdict

    phase_matches: Optional[bool] = None
    if ground_truth.expected_phase is not None and detected_phases:
        phase_matches = ground_truth.expected_phase in detected_phases

    discrepancy: Optional[str] = None
    if not verdict_matches:
        if expected == RaceVerdict.RACE and verdict == RaceVerdict.NO_RACE:
            discrepancy = (
                "Dynamic detector (`libdrace.so`) reported NO_RACE, but ground truth expects RACE (False Negative). "
                "Inspect the candidate shared variables in parallel regions: ensure every concurrent read/write "
                "to shared memory is instrumented with `drace_read`/`drace_write`, the phase ID matches `//phase id:N`, "
                "and each thread passes its distinct thread ID (`omp_get_thread_num()` or `drace_tid()`)."
            )
        elif expected == RaceVerdict.NO_RACE and verdict == RaceVerdict.RACE:
            discrepancy = (
                f"Dynamic detector (`libdrace.so`) reported RACE at phases {detected_phases}, "
                "but ground truth expects NO_RACE (False Positive). "
                "Check whether thread-private/local variables were erroneously instrumented as shared, "
                "whether `#pragma omp atomic` accesses used `drace_read`/`drace_write` instead of `drace_atomic_read`/`drace_atomic_write`, "
                "or whether accesses separated by barriers/create-join were given the same phase ID instead of their distinct `//phase id:N` values."
            )
        else:
            discrepancy = (
                f"Attempt ended with non-conclusive verdict `{verdict.value}` whereas expected verdict is `{expected.value}`."
            )

    return GroundTruthComparison(
        has_ground_truth=True,
        expected_verdict=expected,
        predicted_verdict=verdict,
        verdict_matches=verdict_matches,
        expected_phase=ground_truth.expected_phase,
        detected_phases=detected_phases,
        phase_matches=phase_matches,
        classification=classification,
        discrepancy_feedback=discrepancy,
    )


class ProgramWorkflowState:
    """Isolated per-program workflow state enforcing ground-truth access policy."""

    def __init__(
        self,
        experiment_id: str,
        program_id: str,
        source_path: str,
        original_source: str,
        evaluation_mode: EvaluationMode,
        ground_truth: Optional[GroundTruthLabel] = None,
        tags: Optional[List[str]] = None,
    ):
        self.experiment_id = experiment_id
        self.program_id = program_id
        self.source_path = source_path
        self.original_source = original_source
        self.evaluation_mode = evaluation_mode
        # Private ground truth: never exposed to agents in BLIND mode
        self._ground_truth = ground_truth
        self.tags = tags or []

        self.phase_b_result: Optional[PhaseBPreparationResult] = None
        self.context_report: Optional[ProgramContextReport] = None
        self.attempts: List[AttemptRecord] = []
        self.seen_source_hashes: Set[str] = set()

        self.compile_repairs_used = 0
        self.validation_repairs_used = 0
        self.runtime_repairs_used = 0
        self.oracle_refinements_used = 0

    @property
    def ground_truth_for_metrics(self) -> Optional[GroundTruthLabel]:
        """Access ground truth strictly for post-execution deterministic metrics."""
        return self._ground_truth

    def get_oracle_feedback_for_agent(
        self,
        comparison: GroundTruthComparison,
    ) -> Optional[str]:
        """Return oracle discrepancy feedback ONLY if evaluation_mode is ORACLE_GUIDED."""
        if self.evaluation_mode == EvaluationMode.BLIND:
            return None
        if not comparison.has_ground_truth or comparison.verdict_matches:
            return None
        return comparison.discrepancy_feedback


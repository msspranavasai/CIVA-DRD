"""Metrics and explicit-denominator evaluation summary computation."""

from __future__ import annotations

from datetime import datetime, timezone
from typing import List

from phasec.models.schemas import (
    ConcurrencyModel,
    DenominatorMetrics,
    ExperimentSummary,
    GroundTruthComparison,
    PipelineConfig,
    ProgramExperimentResult,
    RaceVerdict,
)


def _compute_denominator_metrics(
    denominator_name: str,
    comparisons: List[GroundTruthComparison],
) -> DenominatorMetrics:
    total_count = len(comparisons)
    labeled = [c for c in comparisons if c.has_ground_truth]
    labeled_count = len(labeled)

    tp = sum(1 for c in labeled if c.classification == "TP")
    tn = sum(1 for c in labeled if c.classification == "TN")
    fp = sum(1 for c in labeled if c.classification == "FP")
    fn = sum(1 for c in labeled if c.classification == "FN")
    inconclusive = sum(1 for c in labeled if c.classification == "INCONCLUSIVE")

    accuracy = (tp + tn) / labeled_count if labeled_count > 0 else 0.0
    precision = tp / (tp + fp) if (tp + fp) > 0 else 0.0
    # In all_programs denominator, inconclusive RACE programs count in the recall denominator
    expected_positives = sum(1 for c in labeled if c.expected_verdict == RaceVerdict.RACE)
    recall = tp / expected_positives if expected_positives > 0 else 0.0
    f1 = (
        (2.0 * precision * recall) / (precision + recall)
        if (precision + recall) > 0
        else 0.0
    )

    return DenominatorMetrics(
        denominator_name=denominator_name,
        total_count=total_count,
        labeled_count=labeled_count,
        tp=tp,
        tn=tn,
        fp=fp,
        fn=fn,
        inconclusive=inconclusive,
        accuracy=round(accuracy, 4),
        precision=round(precision, 4),
        recall=round(recall, 4),
        f1_score=round(f1, 4),
    )


def compute_experiment_summary(
    experiment_id: str,
    results: List[ProgramExperimentResult],
    config: PipelineConfig,
) -> ExperimentSummary:
    """Compute comprehensive metrics across all_programs and executable_programs denominators."""
    n = len(results)
    omp_count = sum(1 for r in results if r.concurrency_model == ConcurrencyModel.OPENMP)
    pthread_count = sum(1 for r in results if r.concurrency_model == ConcurrencyModel.PTHREADS)

    first_compile_ok = sum(
        1
        for r in results
        if r.attempts and r.attempts[0].compile_result and r.attempts[0].compile_result.succeeded
    )
    final_compile_ok = sum(1 for r in results if r.compile_succeeded)
    val_ok = sum(1 for r in results if r.validation_passed)
    rt_ok = sum(1 for r in results if r.runtime_succeeded)
    timeouts = sum(1 for r in results if r.final_verdict == RaceVerdict.TIMEOUT)

    avg_attempts = sum(r.total_attempts for r in results) / n if n > 0 else 0.0
    avg_repairs = sum(r.repair_attempts_used for r in results) / n if n > 0 else 0.0

    first_all_comps = [
        r.first_attempt_comparison
        for r in results
        if r.first_attempt_comparison is not None
    ]
    first_exec_comps = [
        r.first_attempt_comparison
        for r in results
        if r.first_attempt_comparison is not None and r.first_attempt_verdict.is_conclusive
    ]
    final_all_comps = [
        r.final_comparison
        for r in results
        if r.final_comparison is not None
    ]
    final_exec_comps = [
        r.final_comparison
        for r in results
        if r.final_comparison is not None and r.final_verdict.is_conclusive
    ]

    return ExperimentSummary(
        experiment_id=experiment_id,
        evaluation_mode=config.evaluation_mode,
        model_name=config.model.model_name,
        prompt_version=config.model.prompt_version,
        total_programs=n,
        openmp_programs=omp_count,
        pthreads_programs=pthread_count,
        first_attempt_compile_success_count=first_compile_ok,
        first_attempt_compile_success_rate=round(first_compile_ok / n, 4) if n > 0 else 0.0,
        final_compile_success_count=final_compile_ok,
        final_compile_success_rate=round(final_compile_ok / n, 4) if n > 0 else 0.0,
        validation_pass_count=val_ok,
        validation_pass_rate=round(val_ok / n, 4) if n > 0 else 0.0,
        runtime_success_count=rt_ok,
        runtime_success_rate=round(rt_ok / n, 4) if n > 0 else 0.0,
        timeout_count=timeouts,
        timeout_rate=round(timeouts / n, 4) if n > 0 else 0.0,
        average_attempts=round(avg_attempts, 4),
        average_repairs=round(avg_repairs, 4),
        first_attempt_all_programs_metrics=_compute_denominator_metrics("all_programs", first_all_comps),
        first_attempt_executable_metrics=_compute_denominator_metrics("executable_programs", first_exec_comps),
        final_all_programs_metrics=_compute_denominator_metrics("all_programs", final_all_comps),
        final_executable_metrics=_compute_denominator_metrics("executable_programs", final_exec_comps),
        generated_at_utc=datetime.now(timezone.utc).isoformat(),
    )


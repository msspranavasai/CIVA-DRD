"""Per-program and aggregate experiment summary report generators (Markdown & CSV)."""

from __future__ import annotations

import csv
import io
from pathlib import Path
from typing import List, Optional

from phasec.integrations.phase_b import PhaseBPreparationResult
from phasec.models.schemas import (
    ExperimentSummary,
    ProgramContextReport,
    ProgramExperimentResult,
)


def generate_program_summary_markdown(
    result: ProgramExperimentResult,
    phase_b_result: Optional[PhaseBPreparationResult] = None,
    context_report: Optional[ProgramContextReport] = None,
) -> str:
    """Generate a detailed Markdown summary report for a single benchmark program run."""
    gt = result.ground_truth
    comp = result.final_comparison

    lines: List[str] = [
        f"# Program Summary Report: `{result.program_id}`",
        "",
        "## 1. Program & Ground-Truth Metadata",
        "",
        "| Field | Value |",
        "| :--- | :--- |",
        f"| **Program ID** | `{result.program_id}` |",
        f"| **Source Path** | `{result.source_path}` |",
        f"| **Concurrency Model** | `{result.concurrency_model.value}` |",
        f"| **Evaluation Mode** | `{result.evaluation_mode.value}` |",
        f"| **Model / Prompt** | `{result.model_name}` (`{result.prompt_version}`) |",
    ]

    if gt is not None:
        lines.extend(
            [
                f"| **Expected Verdict (Ground Truth)** | `{gt.expected_verdict.value}` |",
                f"| **Expected Race Location** | `{gt.race_location_text or (', '.join(map(str, gt.expected_lines)) if gt.expected_lines else 'N/A')}` |",
                f"| **What Changed** | {gt.what_changed or 'N/A'} |",
                f"| **Benchmark Suite** | `{gt.benchmark_suite or 'N/A'}` |",
            ]
        )
    else:
        lines.append("| **Expected Verdict (Ground Truth)** | `Unlabeled` |")

    lines.extend(
        [
            "",
            "## 2. Pipeline Execution & Detection Outcome",
            "",
            "| Metric | Value |",
            "| :--- | :--- |",
            f"| **First-Attempt Verdict** | `{result.first_attempt_verdict.value}` |",
            f"| **Final Verdict** | **`{result.final_verdict.value}`** |",
            f"| **Classification** | **`{comp.classification if comp and comp.classification else 'N/A'}`** |",
            f"| **Matches Ground Truth** | `{comp.verdict_matches if comp and comp.verdict_matches is not None else 'N/A'}` |",
            f"| **Total Attempts** | `{result.total_attempts}` (Repairs used: `{result.repair_attempts_used}`) |",
            f"| **Compilation Succeeded** | `{result.compile_succeeded}` |",
            f"| **6-Category Validation Passed** | `{result.validation_passed}` |",
            f"| **Runtime Completed Validly** | `{result.runtime_succeeded}` |",
            f"| **Total Wall-Clock Duration** | `{result.total_duration_sec:.3f}s` |",
            "",
        ]
    )

    if result.races_detected:
        lines.extend(
            [
                "### Detected Data Race Events (`libdrace.so`)",
                "",
                "| Phase ID | Line 1 | Line 2 | Raw Detector Output |",
                "| :--- | :--- | :--- | :--- |",
            ]
        )
        for ev in result.races_detected:
            lines.append(
                f"| `{ev.phase_id}` | `{ev.line1}` | `{ev.line2}` | `{ev.raw_message}` |"
            )
        lines.append("")
    else:
        lines.extend(
            [
                "### Detected Data Race Events (`libdrace.so`)",
                "",
                "- None (`0` race events reported).",
                "",
            ]
        )

    lines.extend(
        [
            "## 3. Phase A (`pri.so`) & Phase B Preparation",
            "",
            f"- **Phase A Dynamic Trace Executed**: `{result.phase_a_executed}`",
            f"- **Phase B Augmented & Cleaned Source**: `{result.phase_b_source_path or 'N/A'}`",
        ]
    )
    if phase_b_result is not None:
        lines.append(
            f"- **Discovered Phase IDs (`//phase id:N`)**: `{phase_b_result.phase_ids_found or 'default'}`"
        )
        if phase_b_result.warnings:
            for w in phase_b_result.warnings:
                lines.append(f"- **Phase A/B Note**: {w}")
    lines.append("")

    if context_report is not None:
        lines.extend(
            [
                "## 4. Phase C `ProgramContextAgent` Analysis",
                "",
                f"- **Thread ID Expression**: `{context_report.thread_id_expression}`",
                f"- **Shared Variables Identified ({len(context_report.shared_variables)})**: `{context_report.shared_variables}`",
                f"- **Private Variables Identified ({len(context_report.private_variables)})**: `{context_report.private_variables[:25]}`",
                f"- **Synchronization Constructs**: `{context_report.synchronization_constructs}`",
                f"- **Parallel Regions ({len(context_report.parallel_regions)})**: "
                + (
                    ", ".join(
                        f"`{pr.construct_type}` (L{pr.start_line}-L{pr.end_line}, phases={pr.phase_ids})"
                        for pr in context_report.parallel_regions
                    )
                    or "None"
                ),
                f"- **Candidate Shared Memory Accesses**: `{len(context_report.candidate_accesses)}`",
                "",
            ]
        )

    lines.extend(
        [
            "## 5. Attempt-by-Attempt Orchestration History",
            "",
            "| Attempt | Trigger | Review Approved | Validation Passed | Compile Succeeded | Detector Verdict | Classification | Duration |",
            "| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |",
        ]
    )
    for att in result.attempts:
        trig = att.trigger_reason.value if att.trigger_reason else "initial"
        rev_ok = str(att.review_report.approved) if att.review_report else "N/A"
        val_ok = str(att.validation_report.passed) if att.validation_report else "N/A"
        comp_ok = str(att.compile_result.succeeded) if att.compile_result else "N/A"
        cls_str = (
            att.ground_truth_comparison.classification
            if att.ground_truth_comparison and att.ground_truth_comparison.classification
            else "N/A"
        )
        lines.append(
            f"| `{att.attempt_number}` | `{trig}` | `{rev_ok}` | `{val_ok}` | `{comp_ok}` | **`{att.verdict.value}`** | `{cls_str}` | `{att.duration_sec:.3f}s` |"
        )
    lines.append("")

    # Include any diagnostics from failed attempts if repairs occurred
    for att in result.attempts:
        if att.validation_report and att.validation_report.all_errors:
            lines.append(f"### Attempt {att.attempt_number} Diagnostics")
            for err in att.validation_report.all_errors:
                lines.append(f"- {err}")
            lines.append("")

    lines.extend(
        [
            "## 6. Saved Artifacts & Logs",
            "",
            f"- **Final Instrumented Source**: `{result.final_instrumented_source_path or 'N/A'}`",
            f"- **Phase B Augmented Source**: `{result.phase_b_source_path or 'N/A'}`",
            "",
        ]
    )

    return "\n".join(lines)


def generate_experiment_summary_csv(results: List[ProgramExperimentResult]) -> str:
    """Generate a CSV table summarizing all programs in an experiment."""
    buf = io.StringIO()
    writer = csv.writer(buf)
    writer.writerow(
        [
            "ID",
            "File",
            "Model",
            "Expected_Label",
            "Predicted_First_Attempt",
            "Predicted_Final",
            "Classification",
            "Matches_Ground_Truth",
            "Detected_Race_Locations",
            "Expected_Race_Location",
            "Benchmark_Suite",
            "Phase_A_Executed",
            "Compile_Succeeded",
            "Validation_Passed",
            "Runtime_Succeeded",
            "Total_Attempts",
            "Repairs_Used",
            "Duration_Sec",
        ]
    )
    for r in results:
        gt = r.ground_truth
        comp = r.final_comparison
        det_locs = "; ".join(
            f"phase {ev.phase_id} (line {ev.line1} & line {ev.line2})"
            for ev in r.races_detected
        )
        writer.writerow(
            [
                r.program_id,
                Path(r.source_path).name,
                r.concurrency_model.value,
                gt.expected_verdict.value if gt else "",
                r.first_attempt_verdict.value,
                r.final_verdict.value,
                comp.classification if comp and comp.classification else "",
                comp.verdict_matches if comp and comp.verdict_matches is not None else "",
                det_locs,
                gt.race_location_text if gt and gt.race_location_text else "",
                gt.benchmark_suite if gt and gt.benchmark_suite else "",
                r.phase_a_executed,
                r.compile_succeeded,
                r.validation_passed,
                r.runtime_succeeded,
                r.total_attempts,
                r.repair_attempts_used,
                f"{r.total_duration_sec:.4f}",
            ]
        )
    return buf.getvalue()


def generate_experiment_summary_markdown(
    summary: ExperimentSummary,
    results: List[ProgramExperimentResult],
) -> str:
    """Generate an aggregate Markdown summary report (`SUMMARY_REPORT.md`) for an experiment."""
    fa_all = summary.first_attempt_all_programs_metrics
    fa_exe = summary.first_attempt_executable_metrics
    fin_all = summary.final_all_programs_metrics
    fin_exe = summary.final_executable_metrics

    lines: List[str] = [
        f"# Experiment Summary Report: `{summary.experiment_id}`",
        "",
        "## 1. Experiment Configuration & Aggregate Metrics",
        "",
        "| Metric | Value |",
        "| :--- | :--- |",
        f"| **Experiment ID** | `{summary.experiment_id}` |",
        f"| **Evaluation Mode** | `{summary.evaluation_mode.value}` |",
        f"| **Model / Prompt Version** | `{summary.model_name}` (`{summary.prompt_version}`) |",
        f"| **Total Programs Evaluated** | `{summary.total_programs}` (OpenMP: `{summary.openmp_programs}`, Pthreads: `{summary.pthreads_programs}`) |",
        f"| **First-Attempt Compile Success** | `{summary.first_attempt_compile_success_count}/{summary.total_programs}` (`{summary.first_attempt_compile_success_rate * 100:.2f}%`) |",
        f"| **Final Compile Success** | `{summary.final_compile_success_count}/{summary.total_programs}` (`{summary.final_compile_success_rate * 100:.2f}%`) |",
        f"| **6-Category Validation Pass Rate** | `{summary.validation_pass_count}/{summary.total_programs}` (`{summary.validation_pass_rate * 100:.2f}%`) |",
        f"| **Runtime Execution Success Rate** | `{summary.runtime_success_count}/{summary.total_programs}` (`{summary.runtime_success_rate * 100:.2f}%`) |",
        f"| **Timeout Count** | `{summary.timeout_count}` (`{summary.timeout_rate * 100:.2f}%`) |",
        f"| **Average Attempts / Program** | `{summary.average_attempts:.2f}` (Average repairs: `{summary.average_repairs:.2f}`) |",
        f"| **Generated At (UTC)** | `{summary.generated_at_utc}` |",
        "",
        "## 2. Classification & Accuracy Metrics (Both Denominators)",
        "",
        "| Stage & Denominator | Total | Labeled | TP | TN | FP | FN | Inconclusive | Accuracy | Precision | Recall | F1 Score |",
        "| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |",
        f"| **First Attempt (`all_programs`)** | {fa_all.total_count} | {fa_all.labeled_count} | {fa_all.tp} | {fa_all.tn} | {fa_all.fp} | {fa_all.fn} | {fa_all.inconclusive} | `{fa_all.accuracy:.4f}` | `{fa_all.precision:.4f}` | `{fa_all.recall:.4f}` | `{fa_all.f1_score:.4f}` |",
        f"| **First Attempt (`executable_programs`)** | {fa_exe.total_count} | {fa_exe.labeled_count} | {fa_exe.tp} | {fa_exe.tn} | {fa_exe.fp} | {fa_exe.fn} | {fa_exe.inconclusive} | `{fa_exe.accuracy:.4f}` | `{fa_exe.precision:.4f}` | `{fa_exe.recall:.4f}` | `{fa_exe.f1_score:.4f}` |",
        f"| **Final Attempt (`all_programs`)** | {fin_all.total_count} | {fin_all.labeled_count} | **{fin_all.tp}** | **{fin_all.tn}** | **{fin_all.fp}** | **{fin_all.fn}** | **{fin_all.inconclusive}** | **`{fin_all.accuracy:.4f}`** | **`{fin_all.precision:.4f}`** | **`{fin_all.recall:.4f}`** | **`{fin_all.f1_score:.4f}`** |",
        f"| **Final Attempt (`executable_programs`)** | {fin_exe.total_count} | {fin_exe.labeled_count} | **{fin_exe.tp}** | **{fin_exe.tn}** | **{fin_exe.fp}** | **{fin_exe.fn}** | **{fin_exe.inconclusive}** | **`{fin_exe.accuracy:.4f}`** | **`{fin_exe.precision:.4f}`** | **`{fin_exe.recall:.4f}`** | **`{fin_exe.f1_score:.4f}`** |",
        "",
        "## 3. Per-Program Results Table",
        "",
        "| ID | File | Model | Ground Truth | First Verdict | Final Verdict | Class | Attempts | Detected Race Locations | Benchmark | Duration |",
        "| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |",
    ]

    for r in results:
        gt_str = r.ground_truth.expected_verdict.value if r.ground_truth else "N/A"
        suite_str = r.ground_truth.benchmark_suite if r.ground_truth and r.ground_truth.benchmark_suite else "N/A"
        cls_str = (
            r.final_comparison.classification
            if r.final_comparison and r.final_comparison.classification
            else "N/A"
        )
        det_str = (
            "; ".join(f"P{ev.phase_id}:L{ev.line1}/L{ev.line2}" for ev in r.races_detected)
            if r.races_detected
            else "-"
        )
        lines.append(
            f"| `{r.program_id}` | `{Path(r.source_path).name}` | `{r.concurrency_model.value}` | `{gt_str}` | `{r.first_attempt_verdict.value}` | **`{r.final_verdict.value}`** | **`{cls_str}`** | `{r.total_attempts}` | `{det_str}` | `{suite_str}` | `{r.total_duration_sec:.2f}s` |"
        )

    lines.append("")
    return "\n".join(lines)


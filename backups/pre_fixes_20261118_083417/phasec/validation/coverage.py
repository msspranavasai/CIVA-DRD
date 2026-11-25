"""Category 6: Instrumentation coverage validator + full 6-category ValidationReport builder."""

from __future__ import annotations

import re
from typing import Dict, List, Optional

from phasec.integrations.instrumentation_api import extract_drace_calls
from phasec.models.schemas import (
    CompileResult,
    DetectorResult,
    ExecutionResult,
    ProgramContextReport,
    RaceVerdict,
    ValidationCategoryResult,
    ValidationReport,
)
from phasec.validation.instrumentation import validate_instrumentation_api
from phasec.validation.phase_ids import validate_phase_id_preservation
from phasec.validation.semantics import validate_semantic_preservation


def validate_instrumentation_coverage(
    instrumented_source: str,
    context: ProgramContextReport,
) -> ValidationCategoryResult:
    """Validate that shared memory accesses in parallel regions are instrumented."""
    errors: List[str] = []
    warnings: List[str] = []

    memory_calls = [c for c in extract_drace_calls(instrumented_source) if c.is_memory_event]

    if context.candidate_accesses and len(memory_calls) == 0:
        errors.append(
            f"Zero `drace_*` memory event calls found in instrumented source, "
            f"but {len(context.candidate_accesses)} shared memory access candidates were identified."
        )
    elif context.candidate_accesses:
        # Check which candidate shared variables are referenced in drace_* address arguments
        instrumented_vars = set()
        for call in memory_calls:
            if call.args:
                addr_expr = call.args[0]
                for v in re.findall(r"\b([A-Za-z_]\w*)\b", addr_expr):
                    instrumented_vars.add(v)

        private_set = set(context.private_variables)
        expected_accesses = [
            acc
            for acc in context.candidate_accesses
            if acc.variable not in private_set
            and (not context.line_to_phase_map or acc.line_number in context.line_to_phase_map)
        ] or list(context.candidate_accesses)

        expected_shared_vars = {acc.variable for acc in expected_accesses}
        missing_vars = sorted(expected_shared_vars - instrumented_vars)
        if missing_vars:
            if expected_shared_vars and not (instrumented_vars & expected_shared_vars):
                errors.append(
                    f"Shared variables {missing_vars} accessed in parallel regions are not instrumented by any `drace_*` call."
                )
            else:
                warnings.append(
                    f"Secondary shared variable candidates {missing_vars} were not instrumented."
                )

        # Check read vs write coverage for instrumented variables
        active_accesses = [
            acc for acc in expected_accesses if acc.variable in instrumented_vars
        ] or expected_accesses
        has_expected_write = any("write" in acc.access_type for acc in active_accesses)
        has_actual_write = any("write" in c.func_name for c in memory_calls)
        if has_expected_write and not has_actual_write:
            errors.append(
                "Program writes to shared memory in a parallel region, but no `drace_write` or `drace_atomic_write` call was inserted."
            )

        # Check atomic API usage when in_atomic_region is true on an instrumented variable
        has_atomic_candidate = any(acc.in_atomic_region for acc in active_accesses)
        has_atomic_call = any("atomic" in c.func_name for c in memory_calls)
        if has_atomic_candidate and not has_atomic_call:
            warnings.append(
                "Program contains `#pragma omp atomic` shared memory access, but `drace_atomic_read`/`drace_atomic_write` was not used."
            )

    return ValidationCategoryResult(
        category="instrumentation_coverage",
        passed=len(errors) == 0,
        errors=errors,
        warnings=warnings,
        metadata={
            "candidate_access_count": len(context.candidate_accesses),
            "inserted_memory_calls_count": len(memory_calls),
        },
    )


def run_pre_compile_validation(
    original_phase_b_source: str,
    instrumented_source: str,
    context: ProgramContextReport,
) -> ValidationReport:
    """Run the 4 static pre-compilation validation categories (API, Phase IDs, Semantics, Coverage)."""
    cat_api = validate_instrumentation_api(instrumented_source)
    cat_phase = validate_phase_id_preservation(original_phase_b_source, instrumented_source, context)
    cat_sem = validate_semantic_preservation(original_phase_b_source, instrumented_source)
    cat_cov = validate_instrumentation_coverage(instrumented_source, context)

    categories: Dict[str, ValidationCategoryResult] = {
        cat_api.category: cat_api,
        cat_phase.category: cat_phase,
        cat_sem.category: cat_sem,
        cat_cov.category: cat_cov,
    }
    all_errors = [e for c in categories.values() for e in c.errors]
    all_warnings = [w for c in categories.values() for w in c.warnings]
    passed = all(c.passed for c in categories.values())

    return ValidationReport(
        passed=passed,
        categories=categories,
        all_errors=all_errors,
        all_warnings=all_warnings,
    )


def run_post_execution_validation(
    pre_report: ValidationReport,
    compile_result: Optional[CompileResult] = None,
    execution_result: Optional[ExecutionResult] = None,
    detector_result: Optional[DetectorResult] = None,
) -> ValidationReport:
    """Combine pre-compile validation with Category 1 (Compilation validity) and Category 2 (Runtime validity)."""
    categories = dict(pre_report.categories)

    # Category 1: Compilation validity
    if compile_result is not None:
        comp_errors: List[str] = []
        if not compile_result.succeeded:
            comp_errors.append(
                f"Compilation failed (rc={compile_result.return_code}): {compile_result.stderr.strip()}"
            )
        categories["compilation_validity"] = ValidationCategoryResult(
            category="compilation_validity",
            passed=compile_result.succeeded,
            errors=comp_errors,
            metadata={"return_code": compile_result.return_code},
        )

    # Category 2: Runtime validity
    if execution_result is not None and detector_result is not None:
        rt_errors: List[str] = []
        rt_passed = detector_result.verdict in (RaceVerdict.RACE, RaceVerdict.NO_RACE)
        if not rt_passed:
            rt_errors.append(
                detector_result.error_reason
                or f"Runtime execution did not complete validly (verdict={detector_result.verdict.value})."
            )
        categories["runtime_validity"] = ValidationCategoryResult(
            category="runtime_validity",
            passed=rt_passed,
            errors=rt_errors,
            metadata={
                "exit_codes": detector_result.exit_codes,
                "verdict": detector_result.verdict.value,
            },
        )

    all_errors = [e for c in categories.values() for e in c.errors]
    all_warnings = [w for c in categories.values() for w in c.warnings]
    passed = all(c.passed for c in categories.values())

    return ValidationReport(
        passed=passed,
        categories=categories,
        all_errors=all_errors,
        all_warnings=all_warnings,
    )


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
from phasec.validation.access_match import (
    address_target,
    base_identifier,
    has_self_cancelling_term,
    is_covered,
    sync_object_names,
)
from phasec.validation.instrumentation import validate_instrumentation_api
from phasec.validation.phase_ids import validate_phase_id_preservation
from phasec.validation.semantics import validate_semantic_preservation


def validate_instrumentation_coverage(
    instrumented_source: str,
    context: ProgramContextReport,
    original_source: Optional[str] = None,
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
        # Resolve every drace_* address argument to the lvalue it points at.
        # (Previously the address was split into bare identifiers, so expected
        # names such as `s->myint`, `data.x` or `*d` could never match.)
        targets = set()
        for call in memory_calls:
            if call.args:
                addr_expr = call.args[0]
                if has_self_cancelling_term(addr_expr):
                    errors.append(
                        f"Line {call.line_number}: address `{addr_expr}` contains a dummy term "
                        f"such as `(x - x)` or `0 ? &y : &x`. Pass the real address of the accessed location."
                    )
                targets.add(address_target(addr_expr))
        # (target, source line passed as the 4th drace_* argument)
        targets_by_line = []
        for call in memory_calls:
            if len(call.args) >= 4:
                digits = re.sub(r"\D", "", call.args[3])
                if digits:
                    targets_by_line.append((address_target(call.args[0]), int(digits)))

        private_set = set(context.private_variables)
        sync_names = sync_object_names(original_source or instrumented_source)
        expected_accesses = [
            acc
            for acc in context.candidate_accesses
            if acc.variable not in private_set
            and base_identifier(acc.variable) not in sync_names
            and (not context.line_to_phase_map or acc.line_number in context.line_to_phase_map)
        ] or [
            acc for acc in context.candidate_accesses
            if base_identifier(acc.variable) not in sync_names
        ]

        expected_shared_vars = {acc.variable for acc in expected_accesses}
        # A variable counts as instrumented if any of its accesses is covered, matched
        # either by its `variable` name or by the access `expression` (handles aliases
        # such as variable `cache` accessed as `entry->refs`).
        instrumented_vars = {
            acc.variable
            for acc in expected_accesses
            if is_covered(acc.variable, targets)
            or (getattr(acc, "expression", None) and is_covered(acc.expression, targets))
        }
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

        # Per-access check: every listed access that is written directly on its source
        # line must have a drace_* call for that location carrying that line number.
        # Previously one instrumented access of `g` was enough to accept the program,
        # so a racing access of `g` elsewhere could stay unmonitored (P285).
        # Accesses made indirectly (the line only calls a function that touches the
        # variable) are satisfied by the variable-level check above.
        src_lines = (original_source or "").splitlines()
        uncovered_lines: List[str] = []
        for acc in expected_accesses:
            if acc.variable not in instrumented_vars:
                continue  # already reported above
            ln = acc.line_number
            line_text = src_lines[ln - 1].split("//")[0] if 0 < ln <= len(src_lines) else ""
            base = base_identifier(getattr(acc, "expression", None) or acc.variable)
            if not base or not re.search(rf"\b{re.escape(base)}\b", line_text):
                continue
            here = [t for t, l in targets_by_line if l == ln]
            if not (
                is_covered(acc.variable, here)
                or (getattr(acc, "expression", None) and is_covered(acc.expression, here))
            ):
                uncovered_lines.append(f"{acc.expression or acc.variable} (line {ln})")
        if uncovered_lines:
            errors.append(
                "These shared accesses have no `drace_*` call for that location and line: "
                + ", ".join(sorted(set(uncovered_lines)))
                + ". Instrument every listed access, including accesses inside locked regions."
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
    cat_cov = validate_instrumentation_coverage(
        instrumented_source, context, original_source=original_phase_b_source
    )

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


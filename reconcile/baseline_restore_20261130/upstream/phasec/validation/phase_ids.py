"""Category 4: Phase-ID preservation validator."""

from __future__ import annotations

import re
from typing import List, Set

from phasec.integrations.instrumentation_api import extract_drace_calls
from phasec.integrations.phase_b import extract_line_phase_map
from phasec.models.schemas import ProgramContextReport, ValidationCategoryResult


def validate_phase_id_preservation(
    original_phase_b_source: str,
    instrumented_source: str,
    context: ProgramContextReport,
) -> ValidationCategoryResult:
    """Validate that phase IDs from Phase B are preserved and not corrupted by instrumentation."""
    errors: List[str] = []
    warnings: List[str] = []

    orig_phases, _ = extract_line_phase_map(original_phase_b_source)
    inst_phases, _ = extract_line_phase_map(instrumented_source)

    calls = [c for c in extract_drace_calls(instrumented_source) if c.is_memory_event and len(c.args) == 4]
    call_phases: Set[int] = set()
    for c in calls:
        p_arg = c.args[2].strip()
        if re.match(r"^-?\d+$", p_arg):
            call_phases.add(int(p_arg))

    if orig_phases:
        allowed_phases = set(orig_phases) | {0}
        # Any phase ID used in a drace_* call should come from the Phase B source's phase IDs
        invented = sorted(p for p in call_phases if p not in allowed_phases)
        if invented:
            errors.append(
                f"Instrumented calls use phase IDs {invented} that do not exist in Phase B source phases { sorted(orig_phases) }."
            )

        # Check that phase IDs where candidate shared accesses occur are represented in drace_* calls
        expected_access_phases = {acc.phase_id for acc in context.candidate_accesses}
        missing_access_phases = sorted(expected_access_phases - call_phases)
        if missing_access_phases and calls:
            if expected_access_phases and call_phases.isdisjoint(expected_access_phases):
                errors.append(
                    f"Candidate shared accesses in phase IDs {missing_access_phases} are missing from `drace_*` call phase arguments (found {sorted(call_phases)})."
                )
            else:
                warnings.append(
                    f"Candidate shared accesses in phase IDs {missing_access_phases} are not present in `drace_*` call phase arguments (found {sorted(call_phases)})."
                )

        # Warn if `//phase id:N` comments were stripped from the source
        missing_comments = sorted(set(orig_phases) - set(inst_phases))
        if missing_comments:
            warnings.append(
                f"Phase-ID comments `//phase id:...` for phases {missing_comments} were removed from source comments."
            )

    return ValidationCategoryResult(
        category="phase_id_preservation",
        passed=len(errors) == 0,
        errors=errors,
        warnings=warnings,
        metadata={
            "original_phases": orig_phases,
            "instrumented_comment_phases": inst_phases,
            "call_phase_arguments": sorted(call_phases),
        },
    )


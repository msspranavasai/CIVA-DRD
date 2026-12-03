"""Category 3: Instrumentation API correctness validator."""

from __future__ import annotations

import re
from typing import List

from phasec.integrations.instrumentation_api import (
    ALLOWED_DRACE_FUNCTIONS,
    DRACE_API_FUNCTIONS,
    DRACE_MEMORY_FUNCTIONS,
    extract_drace_calls,
)
from phasec.models.schemas import ValidationCategoryResult


def validate_instrumentation_api(instrumented_source: str) -> ValidationCategoryResult:
    """Validate that instrumented source uses only valid drace_c.h APIs and signatures."""
    errors: List[str] = []
    warnings: List[str] = []

    if not re.search(r'#\s*include\s*[<"]drace_c\.h[>"]', instrumented_source):
        errors.append('Missing `#include "drace_c.h"` header in instrumented source.')

    calls = extract_drace_calls(instrumented_source)
    memory_calls = [c for c in calls if c.is_memory_event]

    for call in calls:
        if call.func_name not in ALLOWED_DRACE_FUNCTIONS:
            errors.append(
                f"Line {call.line_number}: Hallucinated or unsupported API `{call.func_name}` in `{call.raw_call}`. "
                f"Allowed functions: {sorted(ALLOWED_DRACE_FUNCTIONS)}."
            )
            continue

        expected_n = DRACE_API_FUNCTIONS[call.func_name]
        if len(call.args) != expected_n:
            errors.append(
                f"Line {call.line_number}: `{call.func_name}` expects {expected_n} arguments, "
                f"got {len(call.args)} in `{call.raw_call}`."
            )
            continue

        if call.func_name in DRACE_MEMORY_FUNCTIONS:
            addr_arg, tid_arg, phase_arg, line_arg = call.args
            if not addr_arg:
                errors.append(f"Line {call.line_number}: Empty address argument in `{call.raw_call}`.")
            elif re.match(r"^-?\d+$", addr_arg):
                errors.append(
                    f"Line {call.line_number}: First argument `{addr_arg}` to `{call.func_name}` must be a pointer/address (`&var`), not an integer literal."
                )
            if not tid_arg:
                errors.append(f"Line {call.line_number}: Empty thread ID argument in `{call.raw_call}`.")
            if not re.match(r"^-?\d+$", phase_arg.strip()):
                warnings.append(
                    f"Line {call.line_number}: Phase ID argument `{phase_arg}` in `{call.raw_call}` is not an integer literal."
                )
            if not re.match(r"^-?\d+$", line_arg.strip()):
                warnings.append(
                    f"Line {call.line_number}: Call/line ID argument `{line_arg}` in `{call.raw_call}` is not an integer literal."
                )

    # Check that `#pragma omp atomic` is not followed immediately by a `drace_*` call
    # (which would make the `drace_*` call the target of `#pragma omp atomic` and fail compilation!)
    lines = instrumented_source.splitlines()
    for idx, line in enumerate(lines):
        code = line.split("//", 1)[0].strip()
        if re.match(r"^#\s*pragma\s+omp\s+atomic\b", code):
            for next_idx in range(idx + 1, len(lines)):
                next_code = lines[next_idx].split("//", 1)[0].strip()
                if not next_code:
                    continue
                if re.match(r"^drace_(?:read|write|atomic_read|atomic_write)\s*\(", next_code):
                    errors.append(
                        f"Line {next_idx + 1}: `drace_*` call placed immediately after `#pragma omp atomic` (line {idx + 1}); "
                        "instrumentation for atomic statements must be placed BEFORE `#pragma omp atomic`."
                    )
                break

    return ValidationCategoryResult(
        category="instrumentation_api",
        passed=len(errors) == 0,
        errors=errors,
        warnings=warnings,
        metadata={
            "total_drace_calls": len(calls),
            "memory_event_calls": len(memory_calls),
        },
    )


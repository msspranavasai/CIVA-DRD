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
from phasec.validation.accessors import pure_accessor_calls


def field_access_macros(source: str) -> dict[str, str]:
    """Recognize only single-evaluation member-access macros, never arbitrary calls.

    For example `#define c_re(c) ((c).re)` returns an lvalue without invoking
    a function. Unknown, redefined and undefined macros remain conservative.
    """
    definitions = {}
    for match in re.finditer(r"^\s*#\s*define\s+(\w+)([^\n]*)", source, re.MULTILINE):
        definitions.setdefault(match[1], []).append(match[2])
    result = {}
    for name, bodies in definitions.items():
        if len(bodies) != 1 or re.search(rf"^\s*#\s*undef\s+{re.escape(name)}\b", source, re.MULTILINE):
            continue
        match = re.fullmatch(r"\((\w+)\)\s+(.+)", bodies[0])
        if not match:
            continue
        param, body = match.groups()
        # Deliberately narrow: only parenthesized parameter/member chains.
        compact = re.sub(r"\s", "", body)
        if (re.fullmatch(r"\(*" + re.escape(param) + r"\)*(?:\.[A-Za-z_]\w*)+\)*", compact)
                and compact.count("(") == compact.count(")")):
            result[name] = f"#define {name}{bodies[0]}"
    return result


def field_macro_uses(expression: str, macros: dict[str, str]):
    """Yield exact argument and expanded field lvalue for known member macros."""
    if not macros:
        return
    pattern = r"\b(" + "|".join(map(re.escape, macros)) + r")\s*\("
    for match in re.finditer(pattern, expression):
        start = match.end()
        depth, end = 1, start
        while end < len(expression) and depth:
            depth += (expression[end] == "(") - (expression[end] == ")")
            end += 1
        if depth:
            continue
        argument = expression[start:end-1]
        definition = macros[match[1]]
        body = re.match(r"#define \w+\((\w+)\)\s+(.+)", definition)
        members = re.sub(r"[\s()]", "", body[2])[len(body[1]):]
        expanded = f"({argument}){members}"
        yield match.start(), end, argument, expanded


def expand_field_macros(expression: str, macros: dict[str, str]) -> str:
    uses = list(field_macro_uses(expression, macros))
    for start, end, _, replacement in reversed(uses):
        expression = expression[:start] + replacement + expression[end:]
    return expression


def validate_instrumentation_api(instrumented_source: str, original_source: str | None = None) -> ValidationCategoryResult:
    """Validate that instrumented source uses only valid drace_c.h APIs and signatures."""
    errors: List[str] = []
    warnings: List[str] = []

    if not re.search(r'#\s*include\s*[<"]drace_c\.h[>"]', instrumented_source):
        errors.append('Missing `#include "drace_c.h"` header in instrumented source.')

    calls = extract_drace_calls(instrumented_source)
    memory_calls = [c for c in calls if c.is_memory_event]
    safe_macros = field_access_macros(instrumented_source)
    accessors = pure_accessor_calls(original_source or instrumented_source)
    pure_calls = pure_accessor_calls(original_source or instrumented_source, include_values=True)
    receivers = {re.split(r"\.|->", call)[0] for call in accessors}
    original_lines = (original_source or "").splitlines()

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
            if re.search(r"\+\+|--|(?<![=!<>])=(?!=)", addr_arg):
                errors.append(f"Line {call.line_number}: address instrumentation repeats a side effect in `{addr_arg}`.")
            functions = re.findall(r"\b((?:[A-Za-z_]\w*(?:\.|->))*[A-Za-z_]\w*)\s*\(",addr_arg)
            if any(fn not in {"sizeof", "drace_tid", "omp_get_thread_num", "omp_get_num_threads", *safe_macros, *pure_calls} for fn in functions):
                errors.append(f"Line {call.line_number}: address `{addr_arg}` re-evaluates a function call; preserve single evaluation.")
            for fn in set(functions) & (pure_calls-accessors):
                if re.match(r"^(?:\s*\([^)]*\))?\s*&\s*\(*\s*"+re.escape(fn)+r"\s*\(",addr_arg):
                    errors.append(f"Line {call.line_number}: address `{addr_arg}` takes the address of a value-returning accessor.")
            bare = re.sub(r"\(\s*void\s*\*\s*\)|\s", "", addr_arg).lstrip("&(").rstrip(")")
            if bare in receivers and line_arg.strip().isdigit():
                number = int(line_arg)
                text = original_lines[number-1] if 0 < number <= len(original_lines) else ""
                if re.search(r"\b"+re.escape(bare)+r"\s*(?:\.|->)\s*\w+\s*\(",text):
                    errors.append(f"Line {call.line_number}: address `{addr_arg}` monitors a whole C++ object on a member-access line; use the precise member/accessor address.")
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


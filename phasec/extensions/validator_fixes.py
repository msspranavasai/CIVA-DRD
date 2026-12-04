"""Opt-in corrections to the pre-compile validators (protected files stay unchanged).

* `member_access_coverage` (DRB086, DRB087): the Context Agent can name a
  member access by its member name only (`counter` for `a.counter`). The
  coverage validator then rejects the correct `drace_write(&a.counter, ...)`.
  A bare name now also matches a target that ends in that member.
* `unannotated_phase_one` (P26): the instrumentation prompt says to use phase
  `1` for unannotated OpenMP parallel code, but the phase validator rejected
  every phase that has no `//phase id` annotation except `0`. Phase `1` is now
  accepted for calls whose callID line has no annotation, in OpenMP programs.
* `callid_feedback` (P288): when a variable is instrumented, but its calls
  carry a callID that is not the access line, the validator now says so,
  so the Repair Agent can correct the argument instead of repeating it.
"""
from __future__ import annotations

import re
from contextlib import ExitStack, contextmanager
from unittest.mock import patch

_BARE = re.compile(r"^[A-Za-z_]\w*$")
_UNCOVERED = re.compile(r"([^,]+?) \(line (\d+)\)")
_INVENTED = re.compile(r"^Instrumented calls use phase IDs \[")


def member_aware_is_covered(original):
    from phasec.validation.access_match import expected_target

    def is_covered(expected, targets):
        targets = list(targets)
        if original(expected, targets):
            return True
        e = expected_target(expected)
        if not _BARE.match(e):
            return False
        return any(t.endswith("." + e) or t.endswith("." + e + "[]") for t in targets)
    return is_covered


def phase_one_validator(original):
    from phasec.integrations.instrumentation_api import extract_drace_calls
    from phasec.integrations.phase_b import extract_line_phase_map

    def validate(original_phase_b_source, instrumented_source, context):
        result = original(original_phase_b_source, instrumented_source, context)
        model = str(getattr(context.concurrency_model, "value", context.concurrency_model)).lower()
        if result.passed or not ("openmp" in model or "hybrid" in model):
            return result
        phases, line_map = extract_line_phase_map(original_phase_b_source)
        allowed = set(phases) | {0}
        invented_on_annotated = set()
        for call in extract_drace_calls(instrumented_source):
            if not call.is_memory_event or len(call.args) != 4:
                continue
            phase, call_id = call.args[2].strip(), re.sub(r"\D", "", call.args[3])
            if not re.fullmatch(r"-?\d+", phase) or int(phase) in allowed:
                continue
            if int(phase) != 1 or not call_id or int(call_id) in line_map:
                invented_on_annotated.add(int(phase))
        if invented_on_annotated:
            return result
        errors = [e for e in result.errors if not _INVENTED.match(e)]
        if len(errors) == len(result.errors):
            return result
        warnings = list(result.warnings) + [
            "Phase 1 used for unannotated OpenMP lines, as the instrumentation prompt specifies."]
        return result.model_copy(update=dict(errors=errors, warnings=warnings, passed=not errors))
    return validate


def callid_feedback_validator(original):
    from phasec.integrations.instrumentation_api import extract_drace_calls
    from phasec.validation.access_match import address_target

    def validate(instrumented_source, context, original_source=None):
        from phasec.validation import coverage
        result = original(instrumented_source, context, original_source=original_source)
        message = next((e for e in result.errors if "have no `drace_*` call for that location and line" in e), None)
        if message is None:
            return result
        calls = []
        for call in extract_drace_calls(instrumented_source):
            if call.is_memory_event and len(call.args) >= 4:
                digits = re.sub(r"\D", "", call.args[3])
                if digits:
                    calls.append((address_target(call.args[0]), int(digits)))
        hints = []
        listed = message.split(": ", 1)[1].rsplit(". Instrument", 1)[0]
        for expr, line in _UNCOVERED.findall(listed):
            expr, line = expr.strip(), int(line)
            ids = sorted({cid for target, cid in calls if coverage.is_covered(expr, [target]) and cid != line})
            if ids:
                hints.append(f"`{expr}` is instrumented with callID {', '.join(map(str, ids))} but its access is on line {line}")
        if not hints:
            return result
        hint = ("; ".join(hints) + ". The 4th `drace_*` argument (callID) must be the Phase B source line number of "
                "the access, not a counter. Keep the calls and change only that argument.")
        return result.model_copy(update=dict(errors=list(result.errors) + [hint]))
    return validate


@contextmanager
def validator_fixes(config):
    from phasec.validation import coverage
    fixes = config.fixes
    with ExitStack() as stack:
        if fixes.member_access_coverage:
            stack.enter_context(patch.object(coverage, "is_covered", member_aware_is_covered(coverage.is_covered)))
        if fixes.unannotated_phase_one:
            stack.enter_context(patch.object(coverage, "validate_phase_id_preservation",
                                             phase_one_validator(coverage.validate_phase_id_preservation)))
        if fixes.callid_feedback:
            stack.enter_context(patch.object(coverage, "validate_instrumentation_coverage",
                                             callid_feedback_validator(coverage.validate_instrumentation_coverage)))
        yield

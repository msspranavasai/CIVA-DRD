"""Category 5: Semantic preservation validator."""

from __future__ import annotations

import re
from typing import Counter, List

from phasec.models.schemas import ValidationCategoryResult

_PRAGMA_RE = re.compile(r"#\s*pragma\s+omp\s+([A-Za-z0-9_]+)")
_SYNC_CALL_RE = re.compile(
    r"\b(pthread_create|pthread_join|pthread_mutex_lock|pthread_mutex_trylock|pthread_mutex_unlock|"
    r"pthread_cond_wait|pthread_cond_timedwait|pthread_cond_signal|pthread_cond_broadcast|"
    r"pthread_barrier_init|pthread_barrier_wait|pthread_barrier_destroy|"
    r"sem_init|sem_wait|sem_trywait|sem_timedwait|sem_post|"
    r"omp_set_lock|omp_unset_lock)\s*\("
)


def _strip_drace_instrumentation(source_code: str) -> List[str]:
    """Return normalized non-empty code lines with `drace_c.h` and `drace_*` calls removed."""
    normalized: List[str] = []
    stmt_drace_re = re.compile(
        r"\bdrace_(?:read|write|atomic_read|atomic_write)\s*\([^;]*\)\s*;"
    )
    for line in source_code.splitlines():
        code = line.split("//", 1)[0]
        if re.match(r'^\s*#\s*include\s*[<"]drace_c\.h[>"]', code):
            continue
        code = stmt_drace_re.sub("", code)
        # Normalize whitespace
        compact = re.sub(r"\s+", " ", code).strip()
        if compact:
            normalized.append(compact)
    return normalized


def validate_semantic_preservation(
    original_source: str,
    instrumented_source: str,
) -> ValidationCategoryResult:
    """Validate that instrumentation did not delete or alter OpenMP pragmas, Pthreads sync calls, or program statements."""
    errors: List[str] = []
    warnings: List[str] = []

    orig_pragmas = Counter(_PRAGMA_RE.findall(original_source))
    inst_pragmas = Counter(_PRAGMA_RE.findall(instrumented_source))
    if orig_pragmas != inst_pragmas:
        errors.append(
            f"OpenMP pragma mismatch between original ({dict(orig_pragmas)}) and instrumented ({dict(inst_pragmas)}) source."
        )

    orig_syncs = Counter(_SYNC_CALL_RE.findall(original_source))
    inst_syncs = Counter(_SYNC_CALL_RE.findall(instrumented_source))
    if orig_syncs != inst_syncs:
        errors.append(
            f"Synchronization call mismatch between original ({dict(orig_syncs)}) and instrumented ({dict(inst_syncs)}) source."
        )

    orig_lines = _strip_drace_instrumentation(original_source)
    inst_lines = _strip_drace_instrumentation(instrumented_source)

    # Check that every original statement still appears in the instrumented program.
    # Compare with all whitespace and line breaks removed, so that splitting a
    # one-line body such as `void f(T *s) { s->x = s->x + 1; }` across several
    # lines to insert drace_* calls is not reported as a deleted statement.
    inst_joined = "".join(re.sub(r"\s+", "", l) for l in inst_lines)
    missing_statements: List[str] = []
    for stmt in orig_lines:
        if stmt in ("{", "}") or stmt.startswith("#include"):
            continue
        compact = re.sub(r"\s+", "", stmt)
        if compact not in inst_joined:
            # Also check brace-stripped version in case braces were added/formatted
            compact_nobraces = compact.strip("{}")
            if compact_nobraces and compact_nobraces not in inst_joined:
                missing_statements.append(stmt)

    # Dead-code wrappers (`if (0) { drace_*(...); }`) satisfy name checks without
    # ever recording an access at run time.
    dead_re = re.compile(r"\bif\s*\(\s*(?:0|false)\s*\)")
    if len(dead_re.findall(instrumented_source)) > len(dead_re.findall(original_source)):
        errors.append(
            "Instrumentation inserted dead code such as `if (0)`; drace_* calls inside it never execute."
        )

    if missing_statements:
        errors.append(
            f"Original program statements were deleted or mutated during instrumentation: {missing_statements[:5]}"
        )

    return ValidationCategoryResult(
        category="semantic_preservation",
        passed=len(errors) == 0,
        errors=errors,
        warnings=warnings,
        metadata={
            "original_pragmas": dict(orig_pragmas),
            "instrumented_pragmas": dict(inst_pragmas),
            "original_sync_calls": dict(orig_syncs),
            "instrumented_sync_calls": dict(inst_syncs),
        },
    )


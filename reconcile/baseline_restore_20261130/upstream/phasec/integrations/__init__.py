"""Integrations with Phase A, Phase B, and the libdrace.so runtime."""

from phasec.integrations.instrumentation_api import (
    ALLOWED_DRACE_FUNCTIONS,
    DRACE_API_FUNCTIONS,
    DRACE_HEADER_INCLUDE,
    DraceCallSite,
    extract_drace_calls,
)
from phasec.integrations.detector_runtime import (
    ensure_runtime_libraries_built,
    validate_runtime_environment,
)
from phasec.integrations.phase_b import (
    PhaseAPriAnalyzer,
    PhaseBPreparationResult,
    clean_comments_preserve_phase_ids,
    format_source_preserve_phase_ids,
    has_phase_id_annotations,
    prepare_phase_b_input,
)

__all__ = [
    "ALLOWED_DRACE_FUNCTIONS",
    "DRACE_API_FUNCTIONS",
    "DRACE_HEADER_INCLUDE",
    "DraceCallSite",
    "PhaseAPriAnalyzer",
    "PhaseBPreparationResult",
    "clean_comments_preserve_phase_ids",
    "ensure_runtime_libraries_built",
    "extract_drace_calls",
    "format_source_preserve_phase_ids",
    "has_phase_id_annotations",
    "prepare_phase_b_input",
    "validate_runtime_environment",
]


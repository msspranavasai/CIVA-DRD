"""Validation checks for instrumented C/OpenMP/Pthreads programs across all 6 mandatory categories."""

from phasec.validation.coverage import (
    run_post_execution_validation,
    run_pre_compile_validation,
    validate_instrumentation_coverage,
)
from phasec.validation.instrumentation import validate_instrumentation_api
from phasec.validation.phase_ids import validate_phase_id_preservation
from phasec.validation.semantics import validate_semantic_preservation

__all__ = [
    "run_post_execution_validation",
    "run_pre_compile_validation",
    "validate_instrumentation_api",
    "validate_instrumentation_coverage",
    "validate_phase_id_preservation",
    "validate_semantic_preservation",
]


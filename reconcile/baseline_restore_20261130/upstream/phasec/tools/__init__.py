"""Deterministic tools for source inspection, compilation, execution, and detector parsing."""

from phasec.tools.compiler import compile_instrumented_source
from phasec.tools.detector_parser import parse_detector_execution
from phasec.tools.executor import execute_instrumented_binary
from phasec.tools.source_inspection import (
    deterministic_instrument_source,
    inspect_program_source,
)

__all__ = [
    "compile_instrumented_source",
    "deterministic_instrument_source",
    "execute_instrumented_binary",
    "inspect_program_source",
    "parse_detector_execution",
]


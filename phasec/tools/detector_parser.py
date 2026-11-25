"""Parser and classifier for libdrace.so execution outputs.

CRITICAL INVARIANT:
Failed compilations, runtime crashes, signals, timeouts, or malformed outputs are
NEVER classified as `NO_RACE`.
"""

from __future__ import annotations

import re
from typing import List

from phasec.models.schemas import (
    DetectedRaceEvent,
    DetectorResult,
    ExecutionResult,
    PipelineConfig,
    RaceVerdict,
)

# Matches: `datarace detected at parallel region: <phase> (line <l1> and line <l2>)`
_DRACE_OUTPUT_RE = re.compile(
    r"datarace\s+detected\s+at\s+parallel\s+region:\s*(-?\d+)\s*\(\s*line\s+(-?\d+)\s+and\s+line\s+(-?\d+)\s*\)",
    re.IGNORECASE,
)


def parse_race_events_from_text(text: str) -> List[DetectedRaceEvent]:
    """Parse all `datarace detected at parallel region: ...` messages from stdout/stderr."""
    events: List[DetectedRaceEvent] = []
    seen = set()
    for match in _DRACE_OUTPUT_RE.finditer(text):
        phase_id = int(match.group(1))
        line1 = int(match.group(2))
        line2 = int(match.group(3))
        raw = match.group(0).strip()
        key = (phase_id, min(line1, line2), max(line1, line2))
        if key not in seen:
            seen.add(key)
            events.append(
                DetectedRaceEvent(
                    phase_id=phase_id,
                    line1=line1,
                    line2=line2,
                    raw_message=raw,
                )
            )
    return events


def parse_detector_execution(
    execution_result: ExecutionResult,
    config: PipelineConfig,
) -> DetectorResult:
    """Classify an ExecutionResult into a structured DetectorResult."""
    if not execution_result.runs:
        return DetectorResult(
            verdict=RaceVerdict.RUNTIME_ERROR,
            error_reason="No execution runs were recorded.",
        )

    combined_stdout = "\n".join(r.stdout for r in execution_result.runs if r.stdout)
    combined_stderr = "\n".join(r.stderr for r in execution_result.runs if r.stderr)
    exit_codes = [r.return_code for r in execution_result.runs]

    races = parse_race_events_from_text(combined_stdout + "\n" + combined_stderr)
    race_rc = config.detector.race_exit_code

    # 1. If any run reported a race via exit code 80 or explicit detector message -> RACE
    if any(rc == race_rc for rc in exit_codes) or races:
        return DetectorResult(
            verdict=RaceVerdict.RACE,
            races_detected=races,
            raw_stdout=combined_stdout,
            raw_stderr=combined_stderr,
            exit_codes=exit_codes,
        )

    # 2. If any run timed out -> TIMEOUT (never NO_RACE)
    if execution_result.any_timed_out or any(r.timed_out for r in execution_result.runs):
        return DetectorResult(
            verdict=RaceVerdict.TIMEOUT,
            races_detected=[],
            raw_stdout=combined_stdout,
            raw_stderr=combined_stderr,
            exit_codes=exit_codes,
            error_reason="Instrumented binary timed out during execution.",
        )

    # 3. If any run crashed, terminated by signal, or aborted -> RUNTIME_ERROR (never NO_RACE)
    if (
        execution_result.any_crashed
        or any(r.crashed or r.return_code < 0 or r.return_code >= 128 for r in execution_result.runs)
    ):
        bad_run = next(
            (r for r in execution_result.runs if r.crashed or r.return_code < 0 or r.return_code >= 128),
            execution_result.runs[0],
        )
        if bad_run.signal_num is not None:
            reason = f"Process terminated by signal {bad_run.signal_num} (return code {bad_run.return_code})."
        else:
            reason = f"Process failed with return code {bad_run.return_code}."
        return DetectorResult(
            verdict=RaceVerdict.RUNTIME_ERROR,
            races_detected=[],
            raw_stdout=combined_stdout,
            raw_stderr=combined_stderr,
            exit_codes=exit_codes,
            error_reason=reason,
        )

    # 4. All runs completed normally without crash, timeout, or race -> NO_RACE
    return DetectorResult(
        verdict=RaceVerdict.NO_RACE,
        races_detected=[],
        raw_stdout=combined_stdout,
        raw_stderr=combined_stderr,
        exit_codes=exit_codes,
    )

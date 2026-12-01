"""Resolve detector callIDs to verified original source coordinates, without LLMs."""
from __future__ import annotations

import hashlib
import json
from pathlib import Path

from phasec.models.schemas import DetectedRaceEvent, ProgramExperimentResult
from phasec.source import build_source_line_map


def source_map_document(original, prepared, source_path, mapping=None, status=None):
    if mapping is None:
        mapping,status = build_source_line_map(original,prepared)
    return dict(schema_version=1,line_number_base=1,source_path=str(source_path),
                original_sha256=hashlib.sha256(original.encode()).hexdigest(),
                phase_b_sha256=hashlib.sha256(prepared.encode()).hexdigest(),
                mapping_status=status,phase_b_to_original_lines=mapping)


def locate_race_events(events, original_source, phase_b_source, source_path,
                       *, mapping=None, status=None):
    """Enrich events while retaining legacy line1/line2 as Phase B callIDs."""
    if mapping is None:
        mapping,status = build_source_line_map(original_source,phase_b_source)
    original_lines = original_source.splitlines()
    for event in events:
        event.source_path = str(source_path)
        left = mapping.get(event.line1,[])
        right = mapping.get(event.line2,[])
        event.original_lines1 = left
        event.original_lines2 = right
        event.original_line1 = left[0] if len(left) == 1 else None
        event.original_line2 = right[0] if len(right) == 1 else None
        def snippet(numbers):
            text = "\n".join(f"{n}: {original_lines[n-1]}" for n in numbers[:40]
                             if 1 <= n <= len(original_lines))
            if len(numbers)>40:
                text += f"\n... ({len(numbers)-40} additional source lines)"
            return text
        event.source_snippet1 = snippet(left)
        event.source_snippet2 = snippet(right)
        event.location_status = ("mapped_original" if left and right else
                                 "partially_mapped" if left or right else
                                 status if status and status != "exact_tokens" else "unmapped_call_id")
    return events


def format_race_location(event: DetectedRaceEvent, side: int) -> str:
    numbers = event.original_lines1 if side == 1 else event.original_lines2
    call_id = event.line1 if side == 1 else event.line2
    if not numbers or not event.source_path:
        return f"Phase B line {call_id} (original location unavailable)"
    if len(numbers) == 1:
        suffix = str(numbers[0])
    elif numbers == list(range(numbers[0],numbers[-1]+1)):
        suffix = f"{numbers[0]}-{numbers[-1]}"
    else:
        suffix = "{"+",".join(map(str,numbers))+"}"
    return f"{event.source_path}:{suffix}"


def format_race_pair(event: DetectedRaceEvent) -> str:
    if event.original_lines1 or event.original_lines2:
        return f"phase {event.phase_id}: {format_race_location(event,1)} & {format_race_location(event,2)}"
    if event.location_status != "phase_b_only":
        return f"phase {event.phase_id} (Phase B lines {event.line1} & {event.line2}; original source unavailable)"
    # Backward-compatible representation for historical records without maps.
    return f"phase {event.phase_id} (line {event.line1} & line {event.line2})"


def localize_program_result(result: ProgramExperimentResult, original, prepared, source_path,
                            *, map_output=None):
    mapping,status = build_source_line_map(original,prepared)
    for attempt in result.attempts:
        if attempt.detector_result:
            locate_race_events(attempt.detector_result.races_detected,original,prepared,source_path,
                               mapping=mapping,status=status)
    locate_race_events(result.races_detected,original,prepared,source_path,mapping=mapping,status=status)
    if map_output:
        path = Path(map_output)
        path.parent.mkdir(parents=True,exist_ok=True)
        path.write_text(json.dumps(source_map_document(original,prepared,source_path,mapping,status),indent=2))
        result.source_map_path = str(path)
    return result


def localize_saved_result(result: ProgramExperimentResult, experiment_dir):
    """Read historical sources; never map a changed current file by guesswork."""
    root = Path(experiment_dir)
    phase_path = Path(result.phase_b_source_path) if result.phase_b_source_path else None
    if phase_path is None or not phase_path.is_file():
        phase_path = root/"artifacts"/result.program_id/"phase_b_augmented.c"
    prepared = phase_path.read_text()
    snapshot = phase_path.parent/"original_source.c"
    original = snapshot.read_text()
    current = Path(result.source_path)
    source_path = snapshot
    if current.is_file():
        current_source = current.read_text()
        if current_source == original:
            source_path = current
        else:
            # Recovery's stage input is a Phase B checkpoint. Its provenance
            # authenticates the actual original, whose line numbers we need.
            provenance = root/"checkpoints"/result.program_id/"provenance.json"
            if provenance.is_file():
                metadata = json.loads(provenance.read_text())
                if (hashlib.sha256(current_source.encode()).hexdigest() == metadata.get("original_sha256")
                        and hashlib.sha256(prepared.encode()).hexdigest() == metadata.get("phase_b_sha256")):
                    original,source_path = current_source,current
    return localize_program_result(result,original,prepared,str(source_path.resolve()))


def write_location_report(results, experiment_dir):
    """Add location sidecars to an existing experiment without rerunning it."""
    root = Path(experiment_dir)
    records,errors = [],[]
    lines = ["# Original-source race locations", "",
             "Mapped from saved runtime evidence and source snapshots. No compilation, execution, or LLM calls.",
             "Internal line1/line2 remain Phase B callIDs. Multiple original lines are reported as a set/range, without guessing.", ""]
    for saved in results:
        if saved.final_verdict.value != "RACE" and not saved.races_detected:
            continue
        result = saved.model_copy(deep=True)
        try:
            localize_saved_result(result,root)
        except (OSError,ValueError) as exc:
            errors.append(dict(program_id=result.program_id,error=f"{type(exc).__name__}: {exc}"))
            # Do not retain possibly stale location metadata from a prior run.
            for event in result.races_detected:
                event.source_path=None
                event.original_lines1=[]
                event.original_lines2=[]
                event.original_line1=event.original_line2=None
                event.source_snippet1=event.source_snippet2=""
                event.location_status="unavailable_source_snapshot"
        records.append(dict(program_id=result.program_id,verdict=result.final_verdict.value,
                            source_path=result.source_path,
                            races=[e.model_dump() for e in result.races_detected]))
        lines.extend([f"## {result.program_id}", ""])
        if not result.races_detected:
            lines.extend(["The runtime reported a race without parseable location coordinates.", ""])
        for event in result.races_detected:
            lines.extend([f"- {format_race_location(event,1)}",f"- {format_race_location(event,2)}",
                          f"- Phase {event.phase_id}; Phase B callIDs {event.line1}, {event.line2}; {event.location_status}.",
                          "", "```c",event.source_snippet1,"```", "", "```c",event.source_snippet2,"```", ""])
    root.mkdir(parents=True,exist_ok=True)
    (root/"race_locations.json").write_text(json.dumps(dict(programs=records,errors=errors),indent=2))
    (root/"RACE_LOCATIONS.md").write_text("\n".join(lines)+"\n")
    return records,errors

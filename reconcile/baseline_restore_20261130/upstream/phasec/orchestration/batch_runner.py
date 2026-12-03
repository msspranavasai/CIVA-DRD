"""Batch experiment runner with resume and retry support."""

from __future__ import annotations

from typing import Callable, Dict, List, Optional, Tuple

from phasec.experiments.metrics import compute_experiment_summary
from phasec.experiments.storage import ExperimentStorageManager
from phasec.models.schemas import (
    BatchManifest,
    ExperimentSummary,
    GroundTruthLabel,
    PipelineConfig,
    ProgramExperimentResult,
)
from phasec.orchestration.controller import PhaseCPipelineController


class BatchExperimentRunner:
    """Executes batch experiments over a BatchManifest with resume and failed-retry capabilities."""

    def __init__(
        self,
        config: PipelineConfig,
        controller: Optional[PhaseCPipelineController] = None,
    ):
        self.config = config
        self.controller = controller or PhaseCPipelineController(config)

    def run_batch(
        self,
        manifest: BatchManifest,
        experiment_id: str,
        resume: bool = False,
        retry_failed_only: bool = False,
        program_callback: Optional[Callable[[int, int, ProgramExperimentResult], None]] = None,
    ) -> Tuple[List[ProgramExperimentResult], ExperimentSummary]:
        storage = ExperimentStorageManager(experiment_id, self.config)
        storage.initialize()

        existing: Dict[str, ProgramExperimentResult] = {}
        if resume or retry_failed_only:
            existing = storage.load_existing_results()

        results_map: Dict[str, ProgramExperimentResult] = dict(existing)
        total_programs = len(manifest.programs)

        for idx, entry in enumerate(manifest.programs, start=1):
            pid = entry.program_id
            if resume and pid in existing:
                if program_callback is not None:
                    program_callback(idx, total_programs, existing[pid])
                continue
            if retry_failed_only and pid in existing and existing[pid].final_verdict.is_conclusive:
                if program_callback is not None:
                    program_callback(idx, total_programs, existing[pid])
                continue

            gt: Optional[GroundTruthLabel] = None
            if entry.expected_verdict is not None:
                gt = GroundTruthLabel(
                    expected_verdict=entry.expected_verdict,
                    expected_phase=entry.expected_phase,
                    expected_lines=entry.expected_lines,
                    race_location_text=entry.race_location_text,
                    what_changed=entry.what_changed,
                    benchmark_suite=entry.benchmark_suite,
                )

            prog_res = self.controller.run_program(
                source_path=entry.source_path,
                program_id=pid,
                experiment_id=experiment_id,
                ground_truth=gt,
                artifacts_dir=storage.artifacts_dir,
                tags=entry.tags,
                attempt_callback=storage.append_attempt,
            )
            results_map[pid] = prog_res
            storage.append_program_result(prog_res)
            if program_callback is not None:
                program_callback(idx, total_programs, prog_res)

        ordered_results = [
            results_map[e.program_id]
            for e in manifest.programs
            if e.program_id in results_map
        ]
        if retry_failed_only:
            storage.rewrite_results(ordered_results)

        summary = compute_experiment_summary(experiment_id, ordered_results, self.config)
        storage.save_summary(summary, ordered_results)
        return ordered_results, summary


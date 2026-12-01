"""Batch experiment runner with resume and retry support."""

from __future__ import annotations

import json
from contextlib import closing
from typing import Callable, Dict, List, Optional, Tuple

from phasec.experiments.metrics import compute_experiment_summary
from phasec.experiments.storage import ExperimentStorageManager
from phasec.models.schemas import (
    BatchManifest,
    ExperimentSummary,
    GroundTruthLabel,
    PipelineConfig,
    ProgramExperimentResult,
    AttemptRecord,
)
from phasec.orchestration.controller import PhaseCPipelineController
from phasec.orchestration.parallel import experiment_lock, parallel_events


class BatchExperimentRunner:
    """Executes batch experiments over a BatchManifest with resume and failed-retry capabilities."""

    def __init__(
        self,
        config: PipelineConfig,
        controller: Optional[PhaseCPipelineController] = None,
    ):
        self.config = config
        self._custom_controller = controller is not None
        if controller is None:
            from phasec.extensions.controller import ReportingController
            controller = ReportingController(config)
        self.controller = controller

    def run_batch(
        self, manifest: BatchManifest, experiment_id: str, resume: bool = False,
        retry_failed_only: bool = False, program_callback=None, progress_callback=None,
        workers: Optional[int] = None, controller_factory=None,
    ) -> Tuple[List[ProgramExperimentResult], ExperimentSummary]:
        count = self.config.batch_workers if workers is None else workers
        if type(count) is not int or count < 1:
            raise ValueError("workers must be a positive integer")
        if count > 1 and self._custom_controller and controller_factory is None:
            raise ValueError("Parallel custom controllers require a spawn-safe controller_factory.")
        self.config.batch_workers = count
        directory = ExperimentStorageManager(experiment_id,self.config).experiment_dir
        with experiment_lock(directory):
            return self._run_batch_impl(manifest,experiment_id,resume,retry_failed_only,
                                        program_callback,progress_callback,count,controller_factory)

    def _run_batch_impl(
        self,
        manifest: BatchManifest,
        experiment_id: str,
        resume: bool = False,
        retry_failed_only: bool = False,
        program_callback: Optional[Callable[[int, int, ProgramExperimentResult], None]] = None,
        progress_callback: Optional[Callable[[dict], None]] = None,
        workers: int = 1,
        controller_factory=None,
    ) -> Tuple[List[ProgramExperimentResult], ExperimentSummary]:
        storage = ExperimentStorageManager(experiment_id, self.config)
        if storage.config_snapshot_path.exists() and storage.results_jsonl_path.exists():
            previous = json.loads(storage.config_snapshot_path.read_text())
            if previous.get("baseline_commit") != self.config.baseline_commit:
                raise ValueError("Saved results predate the restored upstream baseline. Use a new experiment ID; old results are preserved.")
            if previous.get("pipeline_revision") != self.config.pipeline_revision:
                raise ValueError("Saved results use a different pipeline revision. Use a new experiment ID to preserve the original measurements.")
            previous_profile = previous.get("detector", {}).get("workload_profile", "standard")
            if previous_profile != self.config.detector.workload_profile:
                raise ValueError("Workload profile differs from saved results. Use a new experiment ID to keep input profiles separate.")
        storage.initialize()

        existing: Dict[str, ProgramExperimentResult] = {}
        if resume or retry_failed_only:
            existing = storage.load_existing_results()

        results_map: Dict[str, ProgramExperimentResult] = dict(existing)
        total_programs = len(manifest.programs)
        completed_ids = set()
        storage.save_progress_tables(list(results_map.values()))
        storage.save_run_progress(list(results_map.values()),total_programs,"running",completed_ids=completed_ids)

        if workers > 1:
            return self._run_parallel(manifest,experiment_id,storage,existing,results_map,
                                      completed_ids,resume,retry_failed_only,program_callback,
                                      progress_callback,workers,controller_factory)

        for idx, entry in enumerate(manifest.programs, start=1):
            pid = entry.program_id
            if resume and pid in existing:
                completed_ids.add(pid)
                if program_callback is not None:
                    program_callback(idx, total_programs, existing[pid])
                continue
            if retry_failed_only and pid in existing and existing[pid].final_verdict.is_conclusive:
                completed_ids.add(pid)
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

            storage.save_run_progress(list(results_map.values()),total_programs,"running",pid,completed_ids)
            try:
                prog_res = self.controller.run_program(
                    source_path=entry.source_path,
                    program_id=pid,
                    experiment_id=experiment_id,
                    ground_truth=gt,
                    artifacts_dir=storage.artifacts_dir,
                    tags=entry.tags,
                    attempt_callback=storage.append_attempt,
                    **({"progress_callback": progress_callback} if progress_callback else {}),
                    **({"program_args": entry.program_args} if entry.program_args is not None else {}),
                )
            except KeyboardInterrupt:
                completed = (list(results_map.values()) if retry_failed_only else
                             [results_map[e.program_id] for e in manifest.programs
                              if e.program_id in results_map])
                summary = compute_experiment_summary(experiment_id, completed, self.config)
                storage.save_summary(summary, completed)
                storage.save_run_progress(completed,total_programs,"interrupted",pid,completed_ids)
                raise
            results_map[pid] = prog_res
            storage.append_program_result(prog_res)
            completed_ids.add(pid)
            storage.save_progress_tables(list(results_map.values()))
            storage.save_run_progress(list(results_map.values()),total_programs,"running",completed_ids=completed_ids)
            if program_callback is not None:
                program_callback(idx, total_programs, prog_res)

        ordered_results = [
            results_map[e.program_id]
            for e in manifest.programs
            if e.program_id in results_map
        ]
        if retry_failed_only:
            # A selective manifest must not erase unrelated completed programs.
            ordered_results = list(results_map.values())
            storage.rewrite_results(ordered_results)

        summary = compute_experiment_summary(experiment_id, ordered_results, self.config)
        storage.save_summary(summary, ordered_results)
        storage.save_run_progress(ordered_results,total_programs,"complete",completed_ids=completed_ids)
        return ordered_results, summary

    def _run_parallel(self,manifest,experiment_id,storage,existing,results_map,completed_ids,
                      resume,retry_failed_only,program_callback,progress_callback,workers,factory):
        from phasec.integrations.detector_runtime import ensure_runtime_libraries_built
        if factory is None:
            status = ensure_runtime_libraries_built(self.config)
            if status["errors"]:
                raise ValueError("; ".join(status["errors"]))
        total = len(manifest.programs)
        pending = []
        for index,entry in enumerate(manifest.programs,1):
            previous = existing.get(entry.program_id)
            if previous is not None and (resume or (retry_failed_only and previous.final_verdict.is_conclusive)):
                completed_ids.add(entry.program_id)
                if program_callback:
                    program_callback(len(completed_ids),total,previous)
            else:
                pending.append((index,entry))
        active = set()
        def ordered():
            selected = [results_map[e.program_id] for e in manifest.programs if e.program_id in results_map]
            if retry_failed_only:
                ids = {e.program_id for e in manifest.programs}
                selected += [r for pid,r in results_map.items() if pid not in ids]
            return selected
        def save_progress(status="running"):
            storage.save_run_progress(ordered(),total,status,completed_ids=completed_ids,active_program_ids=active)
        save_progress()
        try:
            with closing(parallel_events(pending,self.config,experiment_id,storage.artifacts_dir,workers,factory)) as events:
                for kind,payload in events:
                    if kind == "started":
                        active.add(payload)
                        save_progress()
                    elif kind == "progress":
                        if progress_callback:
                            progress_callback(payload)
                    elif kind == "attempt":
                        storage.append_attempt(AttemptRecord.model_validate_json(payload))
                    elif kind == "result":
                        _,data = payload
                        result = ProgramExperimentResult.model_validate_json(data)
                        active.discard(result.program_id)
                        results_map[result.program_id] = result
                        storage.append_program_result(result)
                        completed_ids.add(result.program_id)
                        storage.save_progress_tables(ordered())
                        save_progress()
                        if program_callback:
                            program_callback(len(completed_ids),total,result)
        except (KeyboardInterrupt,Exception) as exc:
            results = ordered()
            storage.save_summary(compute_experiment_summary(experiment_id,results,self.config),results)
            active.clear()
            save_progress("interrupted" if isinstance(exc,KeyboardInterrupt) else "error")
            raise
        results = ordered()
        if retry_failed_only:
            storage.rewrite_results(results)
        summary = compute_experiment_summary(experiment_id,results,self.config)
        storage.save_summary(summary,results)
        save_progress("complete")
        return results,summary


"""Structured JSON, JSONL, CSV, and Markdown storage manager for Phase C experiments."""

from __future__ import annotations

from pathlib import Path
import json
import tempfile
from typing import Dict, List, Optional

from phasec.experiments.reporting import (
    generate_experiment_summary_csv,
    generate_experiment_summary_markdown,
    generate_race_locations_csv,
)
from phasec.models.schemas import (
    AttemptRecord,
    ExperimentSummary,
    PipelineConfig,
    ProgramExperimentResult,
)


class ExperimentStorageManager:
    """Persists per-program JSONL results, per-attempt JSONL records, and summary JSON/MD/CSV."""

    def __init__(self, experiment_id: str, config: PipelineConfig):
        self.experiment_id = experiment_id
        self.config = config
        self.experiment_dir = Path(config.storage.runs_root_dir).resolve() / experiment_id
        self.artifacts_dir = self.experiment_dir / "artifacts"
        self.reports_dir = self.experiment_dir / "reports"
        self.results_jsonl_path = self.experiment_dir / "results.jsonl"
        self.attempts_jsonl_path = self.experiment_dir / "attempts.jsonl"
        self.summary_json_path = self.experiment_dir / "summary.json"
        self.summary_md_path = self.experiment_dir / "SUMMARY_REPORT.md"
        self.summary_csv_path = self.experiment_dir / "summary_table.csv"
        self.race_locations_csv_path = self.experiment_dir / "race_locations.csv"
        self.run_progress_path = self.experiment_dir / "run_progress.json"
        self.config_snapshot_path = self.experiment_dir / "config_snapshot.json"

    def initialize(self) -> None:
        self.experiment_dir.mkdir(parents=True, exist_ok=True)
        self.artifacts_dir.mkdir(parents=True, exist_ok=True)
        self.reports_dir.mkdir(parents=True, exist_ok=True)
        self.config_snapshot_path.write_text(
            self.config.model_dump_json(indent=2),
            encoding="utf-8",
        )

    def append_attempt(self, attempt: AttemptRecord) -> None:
        self.experiment_dir.mkdir(parents=True, exist_ok=True)
        with open(self.attempts_jsonl_path, "a", encoding="utf-8") as f:
            f.write(attempt.model_dump_json() + "\n")

    def append_program_result(self, result: ProgramExperimentResult) -> None:
        self.experiment_dir.mkdir(parents=True, exist_ok=True)
        with open(self.results_jsonl_path, "a", encoding="utf-8") as f:
            f.write(result.model_dump_json() + "\n")

    def load_existing_results(self) -> Dict[str, ProgramExperimentResult]:
        """Load latest ProgramExperimentResult per program_id from results.jsonl."""
        results: Dict[str, ProgramExperimentResult] = {}
        if not self.results_jsonl_path.exists():
            return results
        with open(self.results_jsonl_path, "r", encoding="utf-8") as f:
            for line in f:
                s = line.strip()
                if not s:
                    continue
                res = ProgramExperimentResult.model_validate_json(s)
                results[res.program_id] = res
        return results

    def rewrite_results(self, results: List[ProgramExperimentResult]) -> None:
        self.experiment_dir.mkdir(parents=True, exist_ok=True)
        with open(self.results_jsonl_path, "w", encoding="utf-8") as f:
            for res in results:
                f.write(res.model_dump_json() + "\n")

    def save_summary(
        self,
        summary: ExperimentSummary,
        results: Optional[List[ProgramExperimentResult]] = None,
    ) -> None:
        self.experiment_dir.mkdir(parents=True, exist_ok=True)
        self.summary_json_path.write_text(
            summary.model_dump_json(indent=2),
            encoding="utf-8",
        )
        if results is None:
            results = list(self.load_existing_results().values())
        if results is not None:
            self.summary_md_path.write_text(
                generate_experiment_summary_markdown(summary, results),
                encoding="utf-8",
            )
            self.save_progress_tables(results)

    def _atomic_text(self, path: Path, value: str) -> None:
        self.experiment_dir.mkdir(parents=True, exist_ok=True)
        with tempfile.NamedTemporaryFile(mode="w",encoding="utf-8",dir=self.experiment_dir,delete=False) as stream:
            stream.write(value)
            temporary = Path(stream.name)
        temporary.replace(path)

    def save_progress_tables(self, results: List[ProgramExperimentResult]) -> None:
        self._atomic_text(self.summary_csv_path, generate_experiment_summary_csv(results))
        self._atomic_text(self.race_locations_csv_path, generate_race_locations_csv(results))

    def save_run_progress(self, results: List[ProgramExperimentResult], total: int,
                          status: str, current_program_id: Optional[str] = None,
                          completed_ids: Optional[set[str]] = None,
                          active_program_ids: Optional[set[str]] = None) -> None:
        self._atomic_text(self.run_progress_path,json.dumps(dict(
            experiment_id=self.experiment_id,status=status,total_selected=total,
            completed_selected=len(completed_ids) if completed_ids is not None else len(results),
            recorded_programs=len(results),current_program_id=current_program_id,
            workers=self.config.batch_workers,
            active_program_ids=sorted(active_program_ids) if active_program_ids is not None else
                               ([current_program_id] if current_program_id else []),
            verdict_counts={verdict:sum(r.final_verdict.value==verdict for r in results)
                            for verdict in sorted({r.final_verdict.value for r in results})}),indent=2))

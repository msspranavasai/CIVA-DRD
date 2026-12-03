"""Integration tests for BatchExperimentRunner, JSONL persistence, resume, and retry."""

import tempfile
import unittest

from phasec.config import PROJECT_ROOT, load_config
from phasec.experiments import ExperimentStorageManager, load_manifest
from phasec.models.schemas import BatchManifest, RaceVerdict
from phasec.orchestration import BatchExperimentRunner


class TestBatchRunnerIntegration(unittest.TestCase):
    def test_batch_run_and_resume_skips_completed_programs(self) -> None:
        full_manifest = load_manifest(PROJECT_ROOT / "benchmarks" / "manifests" / "smoke_manifest.json")
        partial_manifest = BatchManifest(
            manifest_id="partial_smoke",
            programs=full_manifest.programs[:2],
        )
        expanded_manifest = BatchManifest(
            manifest_id="expanded_smoke",
            programs=full_manifest.programs[:4],
        )

        with tempfile.TemporaryDirectory() as tmp_runs:
            cfg = load_config(allow_deterministic_fallback=True)
            cfg.storage.runs_root_dir = tmp_runs

            runner = BatchExperimentRunner(cfg)
            res1, sum1 = runner.run_batch(partial_manifest, experiment_id="test_exp")
            self.assertEqual(len(res1), 2)
            self.assertEqual(sum1.total_programs, 2)
            self.assertEqual(sum1.final_all_programs_metrics.accuracy, 1.0)

            # Now resume with expanded_manifest (4 programs): first 2 should be reused
            res2, sum2 = runner.run_batch(
                expanded_manifest,
                experiment_id="test_exp",
                resume=True,
            )
            self.assertEqual(len(res2), 4)
            self.assertEqual(sum2.total_programs, 4)
            self.assertEqual(sum2.final_all_programs_metrics.accuracy, 1.0)

            storage = ExperimentStorageManager("test_exp", cfg)
            self.assertTrue(storage.results_jsonl_path.exists())
            self.assertTrue(storage.attempts_jsonl_path.exists())
            self.assertTrue(storage.summary_json_path.exists())
            self.assertTrue(storage.config_snapshot_path.exists())
            loaded = storage.load_existing_results()
            self.assertEqual(len(loaded), 4)
            for r in loaded.values():
                self.assertIn(r.final_verdict, (RaceVerdict.RACE, RaceVerdict.NO_RACE))


if __name__ == "__main__":
    unittest.main()


import tempfile
import unittest
from pathlib import Path

from phasec.config import PROJECT_ROOT, load_config
from phasec.models.schemas import BatchManifest
from phasec.orchestration.batch_runner import BatchExperimentRunner
from phasec.tools.executor import infer_program_cli_args


class WorkloadProfileTests(unittest.TestCase):
    def test_bounded_profiles_are_explicit_and_standard_inputs_stay_unchanged(self):
        for filename,args in (
            ("P138.c",["-n","4096"]),
            ("P175.c",["-n","8","-m","8","-i","1"]),
            ("P172.cpp",["-s","5","-i","2"]),
        ):
            source=(PROJECT_ROOT/"programs/drd_programs"/filename).read_text()
            self.assertEqual(infer_program_cli_args(source,"bounded"),args)
            self.assertEqual(infer_program_cli_args(source,"standard"),[])
        self.assertEqual(infer_program_cli_args("int main(){return 0;}","bounded"),[])

    def test_changed_workload_cannot_overwrite_existing_experiment(self):
        from phasec.experiments.storage import ExperimentStorageManager
        from unittest.mock import Mock
        cfg=load_config()
        with tempfile.TemporaryDirectory() as tmp:
            cfg.storage.runs_root_dir=tmp
            storage=ExperimentStorageManager("old",cfg)
            storage.initialize()
            storage.results_jsonl_path.write_text("{}\n")
            before=storage.config_snapshot_path.read_text()
            cfg.detector.workload_profile="bounded"
            with self.assertRaisesRegex(ValueError,"new experiment ID"):
                BatchExperimentRunner(cfg,Mock()).run_batch(
                    BatchManifest(manifest_id="none",programs=[]),"old",retry_failed_only=True)
            self.assertEqual(storage.config_snapshot_path.read_text(),before)


if __name__ == "__main__":
    unittest.main()

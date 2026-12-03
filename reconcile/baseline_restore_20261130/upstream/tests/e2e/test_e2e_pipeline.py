"""End-to-end tests for the Phase C CLI and complete Phase A -> Phase B -> Phase C pipeline."""

import json
import subprocess
import sys
import tempfile
import unittest

from phasec.config import PROJECT_ROOT


class TestEndToEndPipeline(unittest.TestCase):
    def test_cli_validate_runtime_and_inspect_and_run(self) -> None:
        py = sys.executable

        # 1. validate-runtime
        r_val = subprocess.run(
            [py, "-m", "phasec.cli", "validate-runtime"],
            cwd=str(PROJECT_ROOT),
            capture_output=True,
            text=True,
            check=True,
        )
        val_data = json.loads(r_val.stdout)
        self.assertTrue(val_data["ready"])

        # 2. inspect on Pthreads benchmark
        r_insp = subprocess.run(
            [
                py,
                "-m",
                "phasec.cli",
                "inspect",
                "benchmarks/pthreads/pthread_norace_create_join_phases.c",
            ],
            cwd=str(PROJECT_ROOT),
            capture_output=True,
            text=True,
            check=True,
        )
        insp_data = json.loads(r_insp.stdout)
        self.assertEqual(insp_data["concurrency_model"], "pthreads")
        self.assertIn(2, insp_data["phase_ids_present"])

        # 3. single-program run on OpenMP race benchmark
        with tempfile.TemporaryDirectory() as tmpdir:
            cfg_file = f"{tmpdir}/test_cfg.yaml"
            with open(cfg_file, "w", encoding="utf-8") as f:
                f.write(f'storage:\n  runs_root_dir: "{tmpdir}/runs"\n')

            r_run = subprocess.run(
                [
                    py,
                    "-m",
                    "phasec.cli",
                    "run",
                    "benchmarks/openmp/omp_race_shared_sum.c",
                    "--experiment-id",
                    "e2e_single",
                    "--expected-verdict",
                    "RACE",
                    "--config-file",
                    cfg_file,
                ],
                cwd=str(PROJECT_ROOT),
                capture_output=True,
                text=True,
                check=True,
            )
            run_data = json.loads(r_run.stdout)
            self.assertEqual(run_data["final_verdict"], "RACE")
            self.assertEqual(run_data["final_comparison"]["classification"], "TP")


if __name__ == "__main__":
    unittest.main()


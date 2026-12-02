"""Actual process cancellation and honest partial-result accounting."""
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest
from contextlib import redirect_stdout
import io
from types import SimpleNamespace
from unittest.mock import patch

import run_fast_benchmarks as cli
from run_fast_benchmarks import completion_summary, timed_run
from phasec.config import load_config


class FastRunnerTests(unittest.TestCase):
    def test_normal_nonzero_exit_is_preserved(self):
        outcome = timed_run([sys.executable, "-c", "raise SystemExit(7)"], cwd=Path.cwd(), seconds=5)
        self.assertEqual(outcome["runner_exit_code"], 7)
        self.assertEqual(outcome["stop_reason"], "finished")
        self.assertFalse(outcome["forced_termination"])

    def test_deadline_requests_cleanup_of_owned_child(self):
        with tempfile.TemporaryDirectory() as tmp:
            marker = Path(tmp) / "cleanup.json"
            code = '''import json,signal,subprocess,sys,time
from pathlib import Path
child=subprocess.Popen([sys.executable,"-c","import time; time.sleep(30)"])
def stop(*args):
    child.terminate()
    child.wait()
    Path(sys.argv[1]).write_text(json.dumps({"child":child.pid,"cleaned":True}))
    raise SystemExit(0)
signal.signal(signal.SIGINT,stop)
time.sleep(30)
'''
            outcome = timed_run([sys.executable, "-c", code, str(marker)], cwd=tmp, seconds=1)
            self.assertEqual(outcome["stop_reason"], "deadline")
            self.assertFalse(outcome["forced_termination"])
            self.assertLess(outcome["elapsed_sec"], 2)
            data = json.loads(marker.read_text())
            self.assertTrue(data["cleaned"])
            with self.assertRaises(ProcessLookupError):
                os.kill(data["child"], 0)

    def test_stuck_runner_is_forcibly_stopped(self):
        outcome = timed_run([sys.executable, "-c",
                             "import signal,time; signal.signal(signal.SIGINT,signal.SIG_IGN); time.sleep(30)"],
                            cwd=Path.cwd(), seconds=0.6)
        self.assertEqual(outcome["stop_reason"], "deadline")
        self.assertTrue(outcome["forced_termination"])
        self.assertLess(outcome["elapsed_sec"], 2)

    def test_latest_results_and_unfinished_cases_are_separate(self):
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp)
            rows = [dict(program_id="P1", final_verdict="NO_RACE"),
                    dict(program_id="P1", final_verdict="TIMEOUT"),
                    dict(program_id="P2", final_verdict="RACE"),
                    dict(program_id="P999", final_verdict="NO_RACE")]
            (directory / "results.jsonl").write_text("\n".join(map(json.dumps, rows)) + '\n{"program_id":')
            summary = completion_summary(directory, ["P1", "P2", "P3"])
            self.assertEqual(summary["completed"], 2)
            self.assertEqual(summary["conclusive"], 1)
            self.assertEqual(summary["inconclusive"], 1)
            self.assertEqual(summary["unfinished_program_ids"], ["P3"])
            self.assertFalse(summary["all_selected_completed"])

    def test_fresh_profile_disables_reuse_fallback_and_experimental_runtime(self):
        cfg = load_config("config/experiments/fast45_fresh.yaml")
        self.assertFalse(cfg.model.allow_deterministic_fallback)
        self.assertFalse(cfg.source_context.cache_completions)
        self.assertFalse(cfg.source_context.task_barrier_joins)
        self.assertFalse(cfg.source_context.intern_shadow_states)
        self.assertFalse(cfg.source_context.batch_memory_events)
        self.assertEqual(cfg.detector.workload_profile, "standard")
        self.assertEqual(cfg.program_timeout_sec, 40)
        self.assertEqual(cfg.detector.execution_timeout_sec, 5)
        self.assertEqual(cfg.detector.default_omp_num_threads, 2)

    def test_cli_excludes_p138_and_records_unfinished_without_reusing_results(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            manifest = SimpleNamespace(programs=[SimpleNamespace(program_id=pid)
                                                 for pid in ("P1", "P138", "P2")])
            def run(command, **kwargs):
                self.assertEqual(command[command.index("--select") + 1], "P1,P2")
                self.assertIn("--no-offline-fallback", command)
                self.assertNotIn("--resume", command)
                self.assertNotIn("--retry-from", command)
                self.assertEqual(kwargs["seconds"], 2700)
                (root / "runs/test/results.jsonl").write_text(json.dumps(
                    dict(program_id="P1", final_verdict="TIMEOUT")) + "\n")
                return dict(stop_reason="deadline", runner_exit_code=130,
                            forced_termination=False, elapsed_sec=2690)
            with patch.object(cli, "ROOT", root), \
                 patch("phasec.experiments.load_manifest_from_csv", return_value=manifest), \
                 patch.object(cli, "timed_run", side_effect=run), redirect_stdout(io.StringIO()):
                self.assertEqual(cli.main(["--experiment-id", "test"]), 124)
            data = json.loads((root / "runs/test/timing.json").read_text())
            self.assertEqual(data["selected"], 2)
            self.assertEqual(data["inconclusive"], 1)
            self.assertEqual(data["unfinished_program_ids"], ["P2"])
            self.assertTrue(data["fresh_instrumentation"])


if __name__ == "__main__":
    unittest.main()

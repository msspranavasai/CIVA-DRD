"""Integration tests for full Phase A -> Phase B -> Phase C execution on DRD C/C++ benchmarks."""

from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

from phasec.config import load_config
from phasec.experiments.manifests import load_manifest_from_csv
from phasec.models.schemas import EvaluationMode
from phasec.orchestration.batch_runner import BatchExperimentRunner


class TestDrdBenchmarksRunnerIntegration(unittest.TestCase):
    def setUp(self) -> None:
        self.repo_root = Path(__file__).resolve().parent.parent.parent
        self.csv_path = self.repo_root / "benchmarks" / "manifests" / "drd_programs_ground_truth.csv"

    def _populate_sample_drd_dir(self, target_dir: Path) -> None:
        """Create faithful copies of P2.c, P4.c, P5.cpp, P10.c, P12.c, and P15.c in target_dir."""
        # P2.c: OpenMP No Race with #pragma omp atomic write release / read acquire + printf
        (target_dir / "P2.c").write_text(
            "#include <stdio.h>\n"
            "#include <omp.h>\n"
            "int main() {\n"
            "  int x = 0, y = 0;\n"
            "#pragma omp parallel num_threads(2)\n"
            "  {\n"
            "    int thrd = omp_get_thread_num();\n"
            "    if (thrd == 0) {\n"
            "      x = 10;\n"
            "#pragma omp atomic write release\n"
            "      y = 1;\n"
            "    } else {\n"
            "      int tmp = 0;\n"
            "      while (tmp == 0) {\n"
            "#pragma omp atomic read acquire\n"
            "        tmp = y;\n"
            "      }\n"
            "      printf(\"x = %d\\n\", x);\n"
            "    }\n"
            "  }\n"
            "  return 0;\n"
            "}\n",
            encoding="utf-8",
        )

        # P4.c: Pthreads Race (mutex removed on i++)
        (target_dir / "P4.c").write_text(
            "#include <pthread.h>\n"
            "int i = 0;\n"
            "void *t1(void *arg) { i++; return 0; }\n"
            "void *t2(void *arg) { i += 2; return 0; }\n"
            "int main() {\n"
            "  pthread_t id1, id2;\n"
            "  pthread_create(&id1, NULL, t1, NULL);\n"
            "  pthread_create(&id2, NULL, t2, NULL);\n"
            "  pthread_join(id1, NULL);\n"
            "  pthread_join(id2, NULL);\n"
            "  return 0;\n"
            "}\n",
            encoding="utf-8",
        )

        # P5.cpp: OpenMP C++ No Race requiring CLI args (argc == 4)
        (target_dir / "P5.cpp").write_text(
            "#include <cstdlib>\n"
            "#include <omp.h>\n"
            "int shared_accum = 0;\n"
            "int main(int argc, char **argv) {\n"
            "  if (argc != 4) return 1;\n"
            "  int n = std::atoi(argv[3]);\n"
            "#pragma omp parallel num_threads(n)\n"
            "  {\n"
            "#pragma omp critical\n"
            "    {\n"
            "      int tmp = shared_accum;\n"
            "      shared_accum = tmp + 1;\n"
            "    }\n"
            "  }\n"
            "  return 0;\n"
            "}\n",
            encoding="utf-8",
        )

        # P10.c: OpenMP Race (missing reduction on sum)
        (target_dir / "P10.c").write_text(
            "#include <omp.h>\n"
            "int sum = 0;\n"
            "int main() {\n"
            "  int i;\n"
            "#pragma omp parallel for num_threads(4)\n"
            "  for (i = 0; i < 16; i++) {\n"
            "    sum = sum + 1;\n"
            "  }\n"
            "  return 0;\n"
            "}\n",
            encoding="utf-8",
        )

        # P12.c: Pthreads Race including <malloc.h>
        (target_dir / "P12.c").write_text(
            "#include <pthread.h>\n"
            "#include <malloc.h>\n"
            "int shared_val = 0;\n"
            "void *worker(void *arg) {\n"
            "  shared_val = shared_val + 1;\n"
            "  return NULL;\n"
            "}\n"
            "int main() {\n"
            "  pthread_t t1, t2;\n"
            "  pthread_create(&t1, NULL, worker, NULL);\n"
            "  pthread_create(&t2, NULL, worker, NULL);\n"
            "  pthread_join(t1, NULL);\n"
            "  pthread_join(t2, NULL);\n"
            "  return 0;\n"
            "}\n",
            encoding="utf-8",
        )

        # P93.c: Pthreads No Race including <malloc.h> and mutex protection
        (target_dir / "P93.c").write_text(
            "#include <pthread.h>\n"
            "#include <malloc.h>\n"
            "pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;\n"
            "int shared_val = 0;\n"
            "void *worker(void *arg) {\n"
            "  pthread_mutex_lock(&m);\n"
            "  shared_val = shared_val + 1;\n"
            "  pthread_mutex_unlock(&m);\n"
            "  return NULL;\n"
            "}\n"
            "int main() {\n"
            "  pthread_t t1, t2;\n"
            "  pthread_create(&t1, NULL, worker, NULL);\n"
            "  pthread_create(&t2, NULL, worker, NULL);\n"
            "  pthread_join(t1, NULL);\n"
            "  pthread_join(t2, NULL);\n"
            "  return 0;\n"
            "}\n",
            encoding="utf-8",
        )

        # P15.c: OpenMP Task Race where second task reads shared `x` inside `printf` without `{}` braces
        (target_dir / "P15.c").write_text(
            "#include <stdio.h>\n"
            "#include <omp.h>\n"
            "int main() {\n"
            "  int x = 1;\n"
            "#pragma omp parallel num_threads(2)\n"
            "#pragma omp single\n"
            "  {\n"
            "#pragma omp task shared(x) depend(out : x)\n"
            "    x = 2;\n"
            "#pragma omp task shared(x)\n"
            "    printf(\"x = %d\\n\", x);\n"
            "  }\n"
            "  return 0;\n"
            "}\n",
            encoding="utf-8",
        )

    def test_drd_subset_pipeline_and_cli_script(self) -> None:
        with tempfile.TemporaryDirectory() as tmpdir:
            tmp_path = Path(tmpdir)
            drd_dir = tmp_path / "drd-programs"
            drd_dir.mkdir(parents=True, exist_ok=True)
            self._populate_sample_drd_dir(drd_dir)

            runs_dir = tmp_path / "runs"
            cfg = load_config(
                evaluation_mode=EvaluationMode.BLIND,
                allow_deterministic_fallback=True,
            )
            cfg.storage.runs_root_dir = str(runs_dir)

            manifest = load_manifest_from_csv(
                csv_path=self.csv_path,
                programs_dir=drd_dir,
                subset_selector="P2,P4,P5,P10,P12,P15,P93",
            )
            self.assertEqual(len(manifest.programs), 7)

            runner = BatchExperimentRunner(config=cfg)
            results, summary = runner.run_batch(
                manifest=manifest,
                experiment_id="drd_subset_test",
            )

            self.assertEqual(len(results), 7)
            self.assertEqual(summary.total_programs, 7)
            self.assertEqual(summary.final_compile_success_count, 7)
            self.assertEqual(summary.final_all_programs_metrics.accuracy, 1.0)
            self.assertEqual(summary.final_all_programs_metrics.f1_score, 1.0)

            exp_dir = runs_dir / "drd_subset_test"
            self.assertTrue((exp_dir / "SUMMARY_REPORT.md").is_file())
            self.assertTrue((exp_dir / "summary_table.csv").is_file())
            self.assertTrue((exp_dir / "summary.json").is_file())
            self.assertTrue((exp_dir / "results.jsonl").is_file())
            self.assertTrue((exp_dir / "attempts.jsonl").is_file())

            for pid in ("P2", "P4", "P5", "P10", "P12", "P15", "P93"):
                prog_dir = exp_dir / "artifacts" / pid
                self.assertTrue((prog_dir / "phase_a_augmented.c").is_file())
                self.assertTrue((prog_dir / "phase_b_augmented.c").is_file())
                self.assertTrue((prog_dir / "context_report.json").is_file())
                self.assertTrue((prog_dir / "attempt_1_instrumented.c").is_file())
                self.assertTrue((prog_dir / "attempt_1_compile.log").is_file())
                self.assertTrue((prog_dir / "attempt_1_detector.log").is_file())
                self.assertTrue((prog_dir / "final_instrumented.c").is_file())
                self.assertTrue((prog_dir / "result.json").is_file())
                self.assertTrue((prog_dir / "summary_report.md").is_file())
                self.assertTrue((exp_dir / "reports" / f"{pid}_summary.md").is_file())

            # Also verify `run_drd_benchmarks.py` CLI script execution
            script_path = self.repo_root / "run_drd_benchmarks.py"
            proc = subprocess.run(
                [
                    sys.executable,
                    str(script_path),
                    "--csv",
                    str(self.csv_path),
                    "--programs-dir",
                    str(drd_dir),
                    "--select",
                    "P2,P4",
                    "--experiment-id",
                    "drd_cli_script_test",
                    "--runs-dir",
                    str(runs_dir),
                    "--offline-fallback",
                ],
                cwd=str(self.repo_root),
                capture_output=True,
                text=True,
                check=False,
            )
            self.assertEqual(proc.returncode, 0, msg=proc.stderr or proc.stdout)
            self.assertIn("EXPERIMENT COMPLETE: drd_cli_script_test", proc.stdout)
            self.assertTrue((runs_dir / "drd_cli_script_test" / "SUMMARY_REPORT.md").is_file())


if __name__ == "__main__":
    unittest.main()

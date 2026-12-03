"""Integration tests for compiler, executor, process-group timeouts, crashes, and libdrace.so detection."""

import os
from pathlib import Path
import tempfile
import unittest

from phasec.config import PROJECT_ROOT, load_config
from phasec.models.schemas import RaceVerdict
from phasec.tools import (
    compile_instrumented_source,
    execute_instrumented_binary,
    parse_detector_execution,
)


class TestCompilerAndDetectorIntegration(unittest.TestCase):
    def setUp(self) -> None:
        self.config = load_config()
        self.civa_tests_dir = PROJECT_ROOT / "benchmarks" / "civa_tests"

    def _compile_and_detect(self, filename: str) -> RaceVerdict:
        src_path = self.civa_tests_dir / filename
        code = src_path.read_text(encoding="utf-8")
        with tempfile.TemporaryDirectory() as tmpdir:
            bin_path = os.path.join(tmpdir, f"{src_path.stem}.out")
            comp = compile_instrumented_source(
                source_code=code,
                output_binary_path=bin_path,
                config=self.config,
                extra_include_dirs=[str(self.civa_tests_dir)],
            )
            self.assertTrue(comp.succeeded, f"Failed to compile {filename}: {comp.stderr}")
            exec_res = execute_instrumented_binary(bin_path, self.config)
            det_res = parse_detector_execution(exec_res, self.config)
            return det_res.verdict

    def test_openmp_race_and_norace_suite(self) -> None:
        expectations = {
            "o1_norace.c": RaceVerdict.NO_RACE,
            "o2_race.c": RaceVerdict.RACE,
            "o3_barrier.c": RaceVerdict.NO_RACE,
            "o4_critical.c": RaceVerdict.NO_RACE,
            "o6_lock.c": RaceVerdict.NO_RACE,
            "o9_atomic.c": RaceVerdict.NO_RACE,
            "k01_sibling_race.c": RaceVerdict.RACE,
            "k03_depend.c": RaceVerdict.NO_RACE,
            "d1_doacross.c": RaceVerdict.NO_RACE,
            "d2_doacross_race.c": RaceVerdict.RACE,
        }
        for fname, exp in expectations.items():
            with self.subTest(program=fname):
                self.assertEqual(self._compile_and_detect(fname), exp)

    def test_pthreads_race_and_norace_suite(self) -> None:
        expectations = {
            "t1_race.c": RaceVerdict.RACE,
            "t2_mutex.c": RaceVerdict.NO_RACE,
            "t4_twolocks.c": RaceVerdict.RACE,
            "t5_halflock.c": RaceVerdict.RACE,
            "p1_cond_order.c": RaceVerdict.NO_RACE,
            "p2_cond_race.c": RaceVerdict.RACE,
            "p3_barrier.c": RaceVerdict.NO_RACE,
            "p4_barrier_race.c": RaceVerdict.RACE,
            "p5_sem.c": RaceVerdict.NO_RACE,
            "p6_create_join_same_phase.c": RaceVerdict.NO_RACE,
            "p7_create_race.c": RaceVerdict.RACE,
        }
        for fname, exp in expectations.items():
            with self.subTest(program=fname):
                self.assertEqual(self._compile_and_detect(fname), exp)

    def test_hanging_binary_is_killed_and_classified_as_timeout(self) -> None:
        cfg = load_config()
        cfg.detector.execution_timeout_sec = 0.6
        hang_code = (
            '#include "drace_c.h"\n'
            'int main() {\n'
            '    volatile int x = 1;\n'
            '    while (x) { }\n'
            '    return 0;\n'
            '}\n'
        )
        with tempfile.TemporaryDirectory() as tmpdir:
            bin_path = os.path.join(tmpdir, "hang.out")
            comp = compile_instrumented_source(hang_code, bin_path, cfg)
            self.assertTrue(comp.succeeded)
            exec_res = execute_instrumented_binary(bin_path, cfg)
            self.assertTrue(exec_res.any_timed_out)
            det = parse_detector_execution(exec_res, cfg)
            self.assertEqual(det.verdict, RaceVerdict.TIMEOUT)

    def test_crashing_binary_is_classified_as_runtime_error(self) -> None:
        crash_code = (
            '#include "drace_c.h"\n'
            'int main() {\n'
            '    __builtin_trap();\n'
            '    return 0;\n'
            '}\n'
        )
        with tempfile.TemporaryDirectory() as tmpdir:
            bin_path = os.path.join(tmpdir, "crash.out")
            comp = compile_instrumented_source(crash_code, bin_path, self.config)
            self.assertTrue(comp.succeeded)
            exec_res = execute_instrumented_binary(bin_path, self.config)
            self.assertTrue(exec_res.any_crashed)
            det = parse_detector_execution(exec_res, self.config)
            self.assertEqual(det.verdict, RaceVerdict.RUNTIME_ERROR)


if __name__ == "__main__":
    unittest.main()


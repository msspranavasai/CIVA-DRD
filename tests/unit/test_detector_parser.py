"""Unit tests for detector output parsing and non-NO_RACE failure invariants."""

import unittest

from phasec.config import load_config
from phasec.models.schemas import ExecutionResult, RaceVerdict, SingleRunExecution
from phasec.tools.detector_parser import parse_detector_execution


class TestDetectorParser(unittest.TestCase):
    def setUp(self) -> None:
        self.config = load_config()

    def test_race_detected_exit_code_80(self) -> None:
        exec_res = ExecutionResult(
            runs=[
                SingleRunExecution(
                    run_index=1,
                    return_code=80,
                    stdout="datarace detected at parallel region: 2 (line 14 and line 12)\n",
                    stderr="",
                    timed_out=False,
                    crashed=False,
                )
            ]
        )
        det = parse_detector_execution(exec_res, self.config)
        self.assertEqual(det.verdict, RaceVerdict.RACE)
        self.assertEqual(len(det.races_detected), 1)
        self.assertEqual(det.races_detected[0].phase_id, 2)
        self.assertEqual({det.races_detected[0].line1, det.races_detected[0].line2}, {12, 14})

    def test_clean_exit_code_0_is_no_race(self) -> None:
        exec_res = ExecutionResult(
            runs=[
                SingleRunExecution(run_index=1, return_code=0, stdout="ok\n", stderr=""),
                SingleRunExecution(run_index=2, return_code=0, stdout="ok\n", stderr=""),
            ]
        )
        det = parse_detector_execution(exec_res, self.config)
        self.assertEqual(det.verdict, RaceVerdict.NO_RACE)
        self.assertEqual(len(det.races_detected), 0)

    def test_crash_is_runtime_error_never_no_race(self) -> None:
        exec_res = ExecutionResult(
            runs=[
                SingleRunExecution(
                    run_index=1,
                    return_code=-11,
                    stdout="",
                    stderr="Segmentation fault",
                    crashed=True,
                    signal_num=11,
                )
            ],
            any_crashed=True,
        )
        det = parse_detector_execution(exec_res, self.config)
        self.assertEqual(det.verdict, RaceVerdict.RUNTIME_ERROR)
        self.assertNotEqual(det.verdict, RaceVerdict.NO_RACE)

    def test_timeout_is_timeout_never_no_race(self) -> None:
        exec_res = ExecutionResult(
            runs=[
                SingleRunExecution(
                    run_index=1,
                    return_code=-9,
                    stdout="",
                    stderr="Execution timed out",
                    timed_out=True,
                    signal_num=9,
                )
            ],
            any_timed_out=True,
        )
        det = parse_detector_execution(exec_res, self.config)
        self.assertEqual(det.verdict, RaceVerdict.TIMEOUT)
        self.assertNotEqual(det.verdict, RaceVerdict.NO_RACE)


if __name__ == "__main__":
    unittest.main()


"""Unit tests for explicit denominator metrics (all_programs vs executable_programs)."""

import unittest

from phasec.config import load_config
from phasec.experiments.metrics import compute_experiment_summary
from phasec.models.schemas import (
    ConcurrencyModel,
    EvaluationMode,
    GroundTruthLabel,
    ProgramExperimentResult,
    RaceVerdict,
)
from phasec.orchestration.state import evaluate_ground_truth


class TestMetricsAndDenominators(unittest.TestCase):
    def test_all_programs_vs_executable_programs_denominators(self) -> None:
        cfg = load_config()
        gt_race = GroundTruthLabel(expected_verdict=RaceVerdict.RACE)
        gt_norace = GroundTruthLabel(expected_verdict=RaceVerdict.NO_RACE)

        # Program 1: TP (RACE -> RACE)
        c1 = evaluate_ground_truth(None, RaceVerdict.RACE, gt_race)
        r1 = ProgramExperimentResult(
            experiment_id="exp1",
            program_id="p1",
            source_path="p1.c",
            concurrency_model=ConcurrencyModel.OPENMP,
            evaluation_mode=EvaluationMode.BLIND,
            model_name="gemini-4-argon",
            prompt_version="v1.0",
            first_attempt_verdict=RaceVerdict.RACE,
            final_verdict=RaceVerdict.RACE,
            total_attempts=1,
            compile_succeeded=True,
            validation_passed=True,
            runtime_succeeded=True,
            ground_truth=gt_race,
            first_attempt_comparison=c1,
            final_comparison=c1,
        )

        # Program 2: TN (NO_RACE -> NO_RACE)
        c2 = evaluate_ground_truth(None, RaceVerdict.NO_RACE, gt_norace)
        r2 = ProgramExperimentResult(
            experiment_id="exp1",
            program_id="p2",
            source_path="p2.c",
            concurrency_model=ConcurrencyModel.PTHREADS,
            evaluation_mode=EvaluationMode.BLIND,
            model_name="gemini-4-argon",
            prompt_version="v1.0",
            first_attempt_verdict=RaceVerdict.NO_RACE,
            final_verdict=RaceVerdict.NO_RACE,
            total_attempts=1,
            compile_succeeded=True,
            validation_passed=True,
            runtime_succeeded=True,
            ground_truth=gt_norace,
            first_attempt_comparison=c2,
            final_comparison=c2,
        )

        # Program 3: COMPILE_ERROR on a RACE program (inconclusive)
        c3 = evaluate_ground_truth(None, RaceVerdict.COMPILE_ERROR, gt_race)
        r3 = ProgramExperimentResult(
            experiment_id="exp1",
            program_id="p3",
            source_path="p3.c",
            concurrency_model=ConcurrencyModel.OPENMP,
            evaluation_mode=EvaluationMode.BLIND,
            model_name="gemini-4-argon",
            prompt_version="v1.0",
            first_attempt_verdict=RaceVerdict.COMPILE_ERROR,
            final_verdict=RaceVerdict.COMPILE_ERROR,
            total_attempts=2,
            repair_attempts_used=1,
            compile_succeeded=False,
            validation_passed=False,
            runtime_succeeded=False,
            ground_truth=gt_race,
            first_attempt_comparison=c3,
            final_comparison=c3,
        )

        summary = compute_experiment_summary("exp1", [r1, r2, r3], cfg)

        # In executable_programs (only r1 and r2): accuracy = 2/2 = 1.0, recall = 1/1 = 1.0
        self.assertEqual(summary.final_executable_metrics.total_count, 2)
        self.assertEqual(summary.final_executable_metrics.accuracy, 1.0)
        self.assertEqual(summary.final_executable_metrics.recall, 1.0)

        # In all_programs (r1, r2, r3): accuracy = 2/3 = 0.6667, recall = 1/2 = 0.5, inconclusive = 1
        self.assertEqual(summary.final_all_programs_metrics.total_count, 3)
        self.assertEqual(summary.final_all_programs_metrics.inconclusive, 1)
        self.assertAlmostEqual(summary.final_all_programs_metrics.accuracy, 0.6667, places=4)
        self.assertAlmostEqual(summary.final_all_programs_metrics.recall, 0.5, places=4)


if __name__ == "__main__":
    unittest.main()


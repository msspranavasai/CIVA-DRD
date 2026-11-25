"""Unit tests for the 221-program CSV manifest loader, selector filtering, and Markdown/CSV reporting."""

from pathlib import Path
import unittest

from phasec.experiments.manifests import (
    filter_manifest_entries,
    load_manifest_from_csv,
    parse_expected_lines,
)
from phasec.experiments.reporting import (
    generate_experiment_summary_csv,
    generate_experiment_summary_markdown,
    generate_program_summary_markdown,
)
from phasec.models.schemas import (
    AttemptRecord,
    CompileResult,
    ConcurrencyModel,
    DenominatorMetrics,
    DetectedRaceEvent,
    DetectorResult,
    EvaluationMode,
    ExperimentSummary,
    GroundTruthComparison,
    GroundTruthLabel,
    ProgramExperimentResult,
    RaceVerdict,
    ValidationReport,
)


class TestCsvManifestAndReporting(unittest.TestCase):
    def setUp(self) -> None:
        self.repo_root = Path(__file__).resolve().parent.parent.parent
        self.csv_path = self.repo_root / "benchmarks" / "manifests" / "drd_programs_ground_truth.csv"

    def test_load_all_221_programs_from_csv(self) -> None:
        manifest = load_manifest_from_csv(
            csv_path=self.csv_path,
            programs_dir=self.repo_root / "benchmarks",
        )
        entries = manifest.programs
        self.assertEqual(len(entries), 221)
        self.assertEqual(entries[0].program_id, "P1")
        self.assertEqual(entries[-1].program_id, "P221")

        openmp_entries = [e for e in entries if e.concurrency_model == ConcurrencyModel.OPENMP]
        pthread_entries = [e for e in entries if e.concurrency_model == ConcurrencyModel.PTHREADS]
        self.assertEqual(len(openmp_entries), 206)
        self.assertEqual(len(pthread_entries), 15)

        race_entries = [e for e in entries if e.expected_verdict == RaceVerdict.RACE]
        norace_entries = [e for e in entries if e.expected_verdict == RaceVerdict.NO_RACE]
        self.assertEqual(len(race_entries) + len(norace_entries), 221)
        self.assertGreater(len(race_entries), 100)
        self.assertGreater(len(norace_entries), 100)

    def test_parse_expected_lines(self) -> None:
        self.assertEqual(parse_expected_lines(""), [])
        self.assertEqual(parse_expected_lines("line 49"), [49])
        self.assertEqual(parse_expected_lines("line 8 and line 10"), [8, 10])
        self.assertEqual(
            parse_expected_lines("lines 303 to 308 and lines 310 to 311"),
            [303, 304, 305, 306, 307, 308, 310, 311],
        )

    def test_filter_manifest_entries_selectors(self) -> None:
        manifest = load_manifest_from_csv(
            csv_path=self.csv_path,
            programs_dir=self.repo_root / "benchmarks",
        )
        entries = manifest.programs

        # Single program selectors
        self.assertEqual([e.program_id for e in filter_manifest_entries(entries, "P4")], ["P4"])
        self.assertEqual([e.program_id for e in filter_manifest_entries(entries, "4")], ["P4"])
        self.assertEqual([e.program_id for e in filter_manifest_entries(entries, "P5.cpp")], ["P5"])

        # Range and comma-separated selectors
        r10 = filter_manifest_entries(entries, "P1-P10")
        self.assertEqual(len(r10), 10)
        self.assertEqual(r10[0].program_id, "P1")
        self.assertEqual(r10[-1].program_id, "P10")

        subset = filter_manifest_entries(entries, "P2,P4,P5,P10-P12")
        self.assertEqual([e.program_id for e in subset], ["P2", "P4", "P5", "P10", "P11", "P12"])

        # Model, label, and combined selectors
        pthreads_only = filter_manifest_entries(entries, "pthreads")
        self.assertTrue(all(e.concurrency_model == ConcurrencyModel.PTHREADS for e in pthreads_only))

        pthreads_race = filter_manifest_entries(entries, "pthreads+race")
        self.assertTrue(
            all(
                e.concurrency_model == ConcurrencyModel.PTHREADS
                and e.expected_verdict == RaceVerdict.RACE
                for e in pthreads_race
            )
        )
        self.assertGreater(len(pthreads_race), 0)

        # Benchmark suite substring
        rodinia = filter_manifest_entries(entries, "Rodinia")
        self.assertGreater(len(rodinia), 0)
        self.assertTrue(all("rodinia" in (e.benchmark_suite or "").lower() for e in rodinia))

    def test_markdown_and_csv_report_generation(self) -> None:
        gt = GroundTruthLabel(
            expected_verdict=RaceVerdict.RACE,
            expected_lines=[49],
            race_location_text="line 49",
            what_changed="line 50: pthread_mutex_lock -> removed",
            benchmark_suite="SCTBench",
        )
        ev = DetectedRaceEvent(
            phase_id=0,
            line1=49,
            line2=49,
            raw_message="datarace detected at parallel region: 0 (line 49 and line 49)",
        )
        det = DetectorResult(
            verdict=RaceVerdict.RACE,
            races_detected=[ev],
            raw_stdout="datarace detected at parallel region: 0 (line 49 and line 49)\n",
            exit_codes=[80],
        )
        comp = GroundTruthComparison(
            has_ground_truth=True,
            expected_verdict=RaceVerdict.RACE,
            predicted_verdict=RaceVerdict.RACE,
            verdict_matches=True,
            classification="TP",
        )
        att = AttemptRecord(
            experiment_id="test_exp",
            program_id="P4",
            attempt_number=1,
            evaluation_mode=EvaluationMode.BLIND,
            instrumented_source_hash="abc123",
            validation_report=ValidationReport(passed=True),
            compile_result=CompileResult(
                succeeded=True,
                command=["clang", "P4.c"],
                return_code=0,
                duration_sec=0.04,
            ),
            detector_result=det,
            ground_truth_comparison=comp,
            verdict=RaceVerdict.RACE,
            duration_sec=0.1,
        )
        res = ProgramExperimentResult(
            experiment_id="test_exp",
            program_id="P4",
            source_path="/tmp/P4.c",
            concurrency_model=ConcurrencyModel.PTHREADS,
            evaluation_mode=EvaluationMode.BLIND,
            model_name="gemini-2.5-flash",
            prompt_version="v1.0",
            phase_a_executed=True,
            first_attempt_verdict=RaceVerdict.RACE,
            final_verdict=RaceVerdict.RACE,
            total_attempts=1,
            repair_attempts_used=0,
            compile_succeeded=True,
            validation_passed=True,
            runtime_succeeded=True,
            races_detected=[ev],
            ground_truth=gt,
            first_attempt_comparison=comp,
            final_comparison=comp,
            attempts=[att],
            total_duration_sec=0.1,
        )

        prog_md = generate_program_summary_markdown(res)
        self.assertIn("# Program Summary Report: `P4`", prog_md)
        self.assertIn("SCTBench", prog_md)
        self.assertIn("line 49", prog_md)

        dm = DenominatorMetrics(
            denominator_name="all_programs",
            total_count=1,
            labeled_count=1,
            tp=1,
            accuracy=1.0,
            precision=1.0,
            recall=1.0,
            f1_score=1.0,
        )
        summary = ExperimentSummary(
            experiment_id="test_exp",
            evaluation_mode=EvaluationMode.BLIND,
            model_name="gemini-2.5-flash",
            prompt_version="v1.0",
            total_programs=1,
            pthreads_programs=1,
            first_attempt_compile_success_count=1,
            first_attempt_compile_success_rate=1.0,
            final_compile_success_count=1,
            final_compile_success_rate=1.0,
            validation_pass_count=1,
            validation_pass_rate=1.0,
            runtime_success_count=1,
            runtime_success_rate=1.0,
            average_attempts=1.0,
            first_attempt_all_programs_metrics=dm,
            first_attempt_executable_metrics=dm,
            final_all_programs_metrics=dm,
            final_executable_metrics=dm,
        )
        exp_md = generate_experiment_summary_markdown(summary, [res])
        self.assertIn("# Experiment Summary Report: `test_exp`", exp_md)
        self.assertIn("| `P4` |", exp_md)

        csv_text = generate_experiment_summary_csv([res])
        self.assertIn("ID,File,Model,Expected_Label,Predicted_First_Attempt,Predicted_Final", csv_text)
        self.assertIn("P4,P4.c,pthreads,RACE,RACE,RACE,TP,True", csv_text)


if __name__ == "__main__":
    unittest.main()

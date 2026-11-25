"""Integration tests for multi-agent repair loops and blind vs oracle-guided ground-truth isolation."""

import unittest

from phasec.agents import (
    InstrumentationAgent,
    InstrumentationReviewAgent,
    ProgramContextAgent,
    RepairAgent,
)
from phasec.config import PROJECT_ROOT, load_config
from phasec.models.schemas import EvaluationMode, GroundTruthLabel, RaceVerdict
from phasec.orchestration import PhaseCPipelineController


class TestRepairAndGroundTruthIsolation(unittest.TestCase):
    def setUp(self) -> None:
        self.omp_race_path = PROJECT_ROOT / "benchmarks" / "openmp" / "omp_race_shared_sum.c"
        self.omp_barrier_norace_path = (
            PROJECT_ROOT / "benchmarks" / "openmp" / "omp_norace_barrier_phases.c"
        )

    def test_compile_error_triggers_repair_agent_and_recovers(self) -> None:
        cfg = load_config(evaluation_mode=EvaluationMode.BLIND, allow_deterministic_fallback=True)

        # InstrumentationAgent emits code that passes static validation (all original statements intact,
        # valid drace_* signatures) but references an undeclared C identifier `undeclared_tid` inside drace_read.
        def broken_inst_responder(prompt: str) -> str:
            return (
                "```c\n"
                '#include <omp.h>\n'
                '#include <stdio.h>\n'
                '#include "drace_c.h"\n'
                "int shared_sum = 0;\n"
                "int main() {\n"
                "#pragma omp parallel num_threads(4)\n"
                "  { //phase id:0\n"
                "    int t = omp_get_thread_num(); //phase id:0\n"
                "    drace_read(&shared_sum, undeclared_tid, 0, 9); //phase id:0\n"
                "    int local = shared_sum; //phase id:0\n"
                "    drace_write(&shared_sum, omp_get_thread_num(), 0, 10); //phase id:0\n"
                "    shared_sum = local + t + 1; //phase id:0\n"
                "  } //phase id:0\n"
                '  printf("sum=%d\\n", shared_sum);\n'
                "  return 0;\n"
                "}\n"
                "```"
            )

        repair_prompts_received = []

        def working_repair_responder(prompt: str) -> str:
            repair_prompts_received.append(prompt)
            return broken_inst_responder(prompt).replace("undeclared_tid", "omp_get_thread_num()")

        controller = PhaseCPipelineController(
            config=cfg,
            context_agent=ProgramContextAgent(cfg),
            instrumentation_agent=InstrumentationAgent(cfg, llm_responder=broken_inst_responder),
            review_agent=InstrumentationReviewAgent(cfg),
            repair_agent=RepairAgent(cfg, llm_responder=working_repair_responder),
        )

        res = controller.run_program(
            source_path=self.omp_race_path,
            ground_truth=GroundTruthLabel(expected_verdict=RaceVerdict.RACE),
        )
        self.assertEqual(res.total_attempts, 2)
        self.assertEqual(res.first_attempt_verdict, RaceVerdict.COMPILE_ERROR)
        self.assertEqual(res.final_verdict, RaceVerdict.RACE)
        self.assertEqual(len(repair_prompts_received), 1)
        self.assertIn("compile_error", repair_prompts_received[0])

    def test_validation_error_triggers_repair_agent_and_recovers(self) -> None:
        cfg = load_config(evaluation_mode=EvaluationMode.BLIND, allow_deterministic_fallback=True)

        # InstrumentationAgent emits hallucinated API call `drace_invalid_write`
        def hallucinated_inst_responder(prompt: str) -> str:
            return (
                "```c\n"
                '#include <omp.h>\n'
                '#include <stdio.h>\n'
                '#include "drace_c.h"\n'
                "int shared_sum = 0;\n"
                "int main() {\n"
                "#pragma omp parallel num_threads(4)\n"
                "  { //phase id:0\n"
                "    int t = omp_get_thread_num(); //phase id:0\n"
                "    drace_invalid_write(&shared_sum, t, 0, 9); //phase id:0\n"
                "    int local = shared_sum; //phase id:0\n"
                "    shared_sum = local + t + 1; //phase id:0\n"
                "  } //phase id:0\n"
                '  printf("sum=%d\\n", shared_sum);\n'
                "  return 0;\n"
                "}\n"
                "```"
            )

        def valid_repair_responder(prompt: str) -> str:
            return (
                "```c\n"
                '#include <omp.h>\n'
                '#include <stdio.h>\n'
                '#include "drace_c.h"\n'
                "int shared_sum = 0;\n"
                "int main() {\n"
                "#pragma omp parallel num_threads(4)\n"
                "  { //phase id:0\n"
                "    int t = omp_get_thread_num(); //phase id:0\n"
                "    drace_read(&shared_sum, omp_get_thread_num(), 0, 9); //phase id:0\n"
                "    int local = shared_sum; //phase id:0\n"
                "    drace_write(&shared_sum, omp_get_thread_num(), 0, 10); //phase id:0\n"
                "    shared_sum = local + t + 1; //phase id:0\n"
                "  } //phase id:0\n"
                '  printf("sum=%d\\n", shared_sum);\n'
                "  return 0;\n"
                "}\n"
                "```"
            )

        controller = PhaseCPipelineController(
            config=cfg,
            context_agent=ProgramContextAgent(cfg),
            instrumentation_agent=InstrumentationAgent(cfg, llm_responder=hallucinated_inst_responder),
            review_agent=InstrumentationReviewAgent(cfg),
            repair_agent=RepairAgent(cfg, llm_responder=valid_repair_responder),
        )

        res = controller.run_program(source_path=self.omp_race_path)
        self.assertEqual(res.total_attempts, 2)
        self.assertEqual(res.first_attempt_verdict, RaceVerdict.VALIDATION_ERROR)
        self.assertEqual(res.final_verdict, RaceVerdict.RACE)

    def test_blind_vs_oracle_guided_ground_truth_isolation(self) -> None:
        # Scenario on `omp_norace_barrier_phases.c` (expected NO_RACE):
        # Initial instrumentation passes static validation and compiles, but mistakenly tags
        # `drace_read(&buf[(t + 1) % 4], t, 0, 11)` with phase 0 instead of phase 1 (while tagging
        # `drace_write(&out[t], t, 1, 11)` with phase 1), causing libdrace.so to report a False Positive RACE!
        def wrong_barrier_phase_inst_responder(prompt: str) -> str:
            return (
                "```c\n"
                '#include <omp.h>\n'
                '#include <stdio.h>\n'
                '#include "drace_c.h"\n'
                "int buf[4];\n"
                "int out[4];\n"
                "int main() {\n"
                "#pragma omp parallel num_threads(4)\n"
                "  { //phase id:0\n"
                "    int t = omp_get_thread_num(); //phase id:0\n"
                "    drace_write(&buf[t], omp_get_thread_num(), 0, 9); //phase id:0\n"
                "    buf[t] = t + 10; //phase id:0\n"
                "#pragma omp barrier\n"
                "    drace_read(&buf[(t + 1) % 4], omp_get_thread_num(), 0, 11); //phase id:1\n"
                "    drace_write(&out[t], omp_get_thread_num(), 1, 11); //phase id:1\n"
                "    out[t] = buf[(t + 1) % 4]; //phase id:1\n"
                "  } //phase id:1\n"
                '  printf("out[0]=%d\\n", out[0]);\n'
                "  return 0;\n"
                "}\n"
                "```"
            )

        repair_calls_in_blind = []

        def repair_responder(prompt: str) -> str:
            repair_calls_in_blind.append(prompt)
            return wrong_barrier_phase_inst_responder(prompt).replace(
                "drace_read(&buf[(t + 1) % 4], omp_get_thread_num(), 0, 11);",
                "drace_read(&buf[(t + 1) % 4], omp_get_thread_num(), 1, 11);",
            )

        # 1. In BLIND mode: ground truth is NEVER revealed to RepairAgent; stops after 1 attempt with RACE (FP)
        blind_cfg = load_config(evaluation_mode=EvaluationMode.BLIND, allow_deterministic_fallback=True)
        blind_controller = PhaseCPipelineController(
            config=blind_cfg,
            context_agent=ProgramContextAgent(blind_cfg),
            instrumentation_agent=InstrumentationAgent(
                blind_cfg, llm_responder=wrong_barrier_phase_inst_responder
            ),
            review_agent=InstrumentationReviewAgent(blind_cfg),
            repair_agent=RepairAgent(blind_cfg, llm_responder=repair_responder),
        )
        blind_res = blind_controller.run_program(
            source_path=self.omp_barrier_norace_path,
            ground_truth=GroundTruthLabel(expected_verdict=RaceVerdict.NO_RACE),
        )
        self.assertEqual(blind_res.total_attempts, 1)
        self.assertEqual(len(repair_calls_in_blind), 0)
        self.assertEqual(blind_res.final_verdict, RaceVerdict.RACE)
        self.assertEqual(blind_res.final_comparison.classification, "FP")

        # 2. In ORACLE_GUIDED mode: discrepancy triggers RepairAgent, which fixes the phase ID on
        #    `drace_read(&buf[(t + 1) % 4], ..., 1, 11)`, and re-running libdrace.so genuinely produces NO_RACE (TN)!
        oracle_calls = []

        def oracle_repair_responder(prompt: str) -> str:
            oracle_calls.append(prompt)
            return wrong_barrier_phase_inst_responder(prompt).replace(
                "drace_read(&buf[(t + 1) % 4], omp_get_thread_num(), 0, 11);",
                "drace_read(&buf[(t + 1) % 4], omp_get_thread_num(), 1, 11);",
            )

        oracle_cfg = load_config(
            evaluation_mode=EvaluationMode.ORACLE_GUIDED,
            allow_deterministic_fallback=True,
        )
        oracle_controller = PhaseCPipelineController(
            config=oracle_cfg,
            context_agent=ProgramContextAgent(oracle_cfg),
            instrumentation_agent=InstrumentationAgent(
                oracle_cfg, llm_responder=wrong_barrier_phase_inst_responder
            ),
            review_agent=InstrumentationReviewAgent(oracle_cfg),
            repair_agent=RepairAgent(oracle_cfg, llm_responder=oracle_repair_responder),
        )
        oracle_res = oracle_controller.run_program(
            source_path=self.omp_barrier_norace_path,
            ground_truth=GroundTruthLabel(expected_verdict=RaceVerdict.NO_RACE),
        )
        self.assertEqual(oracle_res.total_attempts, 2)
        self.assertEqual(len(oracle_calls), 1)
        self.assertIn("oracle_discrepancy", oracle_calls[0])
        self.assertEqual(oracle_res.first_attempt_verdict, RaceVerdict.RACE)
        self.assertEqual(oracle_res.final_verdict, RaceVerdict.NO_RACE)
        self.assertEqual(oracle_res.final_comparison.classification, "TN")


if __name__ == "__main__":
    unittest.main()

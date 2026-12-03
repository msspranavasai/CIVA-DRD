import argparse
import tempfile
import unittest
from pathlib import Path

from phasec.config import load_config
from phasec.models.schemas import EvaluationMode, PipelineConfig, RaceVerdict, RepairTriggerReason
from phasec.orchestration.retry_policy import decide_next_step
from phasec.orchestration.state import ProgramWorkflowState
from run_drd_benchmarks import _positive_seconds


class TimeoutPolicyTests(unittest.TestCase):
    def state(self):
        return ProgramWorkflowState(
            experiment_id="timeout",program_id="test",source_path="test.c",
            original_source="int main(){return 0;}\n",evaluation_mode=EvaluationMode.BLIND)

    def test_normal_defaults_allow_the_deliberate_ten_second_sleep_test(self):
        self.assertEqual(PipelineConfig().detector.execution_timeout_sec,45.0)
        self.assertEqual(load_config().detector.execution_timeout_sec,45.0)

    def test_explicit_config_budget_is_respected(self):
        with tempfile.TemporaryDirectory() as tmp:
            config=Path(tmp)/"config.yaml"
            config.write_text("detector:\n  execution_timeout_sec: 3.0\n")
            self.assertEqual(load_config(config).detector.execution_timeout_sec,3.0)

    def test_timeout_does_not_trigger_agent_or_use_runtime_repair_budget(self):
        state=self.state()
        decision=decide_next_step(state,PipelineConfig().retry_policy,1,RaceVerdict.TIMEOUT,["timeout"])
        self.assertFalse(decision.should_retry)
        self.assertIsNone(decision.trigger_reason)
        self.assertIn("time budget",decision.stop_reason)
        self.assertEqual(state.runtime_repairs_used,0)

    def test_timeout_repairs_can_be_enabled_explicitly(self):
        cfg=PipelineConfig()
        cfg.retry_policy.repair_timeouts_with_agent=True
        state=self.state()
        decision=decide_next_step(state,cfg.retry_policy,1,RaceVerdict.TIMEOUT,["timeout"])
        self.assertTrue(decision.should_retry)
        self.assertEqual(decision.trigger_reason,RepairTriggerReason.TIMEOUT)
        self.assertEqual(state.runtime_repairs_used,1)

    def test_real_runtime_errors_still_have_repair_support(self):
        decision=decide_next_step(self.state(),PipelineConfig().retry_policy,1,RaceVerdict.RUNTIME_ERROR,["invalid address"])
        self.assertTrue(decision.should_retry)
        self.assertEqual(decision.trigger_reason,RepairTriggerReason.RUNTIME_ERROR)

    def test_timeout_override_rejects_invalid_budgets(self):
        self.assertEqual(_positive_seconds("60"),60.0)
        for value in ("0","-1","nan","inf","-inf"):
            with self.subTest(value=value), self.assertRaises(argparse.ArgumentTypeError):
                _positive_seconds(value)


if __name__ == "__main__":
    unittest.main()

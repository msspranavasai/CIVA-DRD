import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import Mock

from phasec.agents.review_agent import InstrumentationReviewAgent
from phasec.config import load_config
from phasec.models.schemas import ProgramContextReport, RaceVerdict
from phasec.orchestration.controller import PhaseCPipelineController
from phasec.orchestration.recovery import _Instrumentation


class ReviewServiceFailureTests(unittest.TestCase):
    def setUp(self):
        self.source="".join(f"int value_{i};\n" for i in range(150))+"int main(){return 0;}\n"
        self.context=ProgramContextReport(program_id="service",concurrency_model="serial")
        self.cfg=load_config(allow_deterministic_fallback=False)
        self.cfg.phase_b.auto_run_phase_a_if_unaugmented=False
        self.cfg.phase_b.format_with_braces=False
        self.cfg.source_context.inline_max_chars=1000
        self.cfg.source_context.cache_completions=False
        self.responder=Mock(side_effect=RuntimeError("Review service disconnected"))

    def test_strict_review_failure_never_invokes_source_repair(self):
        repair=Mock()
        repair.repair.side_effect=AssertionError("A network failure cannot authorize source edits")
        controller=PhaseCPipelineController(self.cfg,
            context_agent=SimpleNamespace(analyze=lambda *a,**k:self.context),
            instrumentation_agent=_Instrumentation('#include "drace_c.h"\n'+self.source),
            review_agent=InstrumentationReviewAgent(self.cfg,llm_responder=self.responder),
            repair_agent=repair)
        with tempfile.TemporaryDirectory() as tmp:
            source=Path(tmp)/"service.c"
            source.write_text(self.source)
            result=controller.run_program(source,artifacts_dir=Path(tmp)/"artifacts")
            self.assertEqual(result.final_verdict,RaceVerdict.AGENT_ERROR)
            self.assertEqual(result.total_attempts,1)
            self.assertIn("Review service disconnected",result.agent_error)
            self.assertTrue(result.attempts[0].review_report.incomplete)
            self.assertFalse(result.validation_passed)
            repair.repair.assert_not_called()
            self.assertEqual(source.read_text(),self.source)

    def test_enabled_fallback_is_recorded_without_a_code_repair_suggestion(self):
        self.cfg.model.allow_deterministic_fallback=True
        result=InstrumentationReviewAgent(self.cfg,llm_responder=self.responder).review(
            self.source,'#include "drace_c.h"\n'+self.source,self.context)
        self.assertTrue(result.approved)
        self.assertTrue(result.incomplete)
        self.assertTrue(result.used_fallback)
        self.assertEqual(result.suggested_fixes,[])
        self.assertIn("Review service disconnected",result.agent_error)


if __name__ == "__main__":
    unittest.main()

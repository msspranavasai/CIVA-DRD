import asyncio
import json
import sys
import tempfile
import time
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import Mock, patch

from phasec.budget import ProgramBudgetExceeded, program_budget
from phasec.config import load_config
from phasec.models.schemas import BatchManifest, ProgramContextReport, RaceVerdict
from phasec.orchestration.controller import PhaseCPipelineController
from phasec.orchestration.batch_runner import BatchExperimentRunner
from phasec.process import run_bounded


class ProgramBudgetTests(unittest.TestCase):
    def test_interrupted_instrumentation_reuses_context_only_for_identical_sources(self):
        cfg=load_config()
        cfg.phase_b.auto_run_phase_a_if_unaugmented=False
        cfg.phase_b.format_with_braces=False
        cfg.phase_b.clean_comments=False
        context=Mock()
        context.analyze.return_value=ProgramContextReport(program_id="resume",concurrency_model="serial")
        instrument=Mock()
        instrument.instrument.side_effect=ProgramBudgetExceeded("Program budget exhausted during instrumentation.")
        controller=PhaseCPipelineController(cfg,context_agent=context,instrumentation_agent=instrument)
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)/"resume.c"
            path.write_text("int main(){return 0;}\n")
            artifacts=Path(tmp)/"artifacts"
            first=controller.run_program(path,artifacts_dir=artifacts)
            self.assertEqual(first.final_verdict,RaceVerdict.AGENT_ERROR)
            instrument.instrument.side_effect=RuntimeError("continued instrumentation")
            second=controller.run_program(path,artifacts_dir=artifacts)
            self.assertEqual(context.analyze.call_count,1)
            self.assertIn("context:checkpoint_reused",second.tags)
            provenance=json.loads((artifacts/"resume/context_provenance.json").read_text())
            self.assertTrue(provenance["reused"])
            path.write_text("int main(){return 1;}\n")
            controller.run_program(path,artifacts_dir=artifacts)
            self.assertEqual(context.analyze.call_count,2)

    def test_cancellation_during_runner_close_leaves_no_unawaited_cleanup(self):
        from phasec.agents import base
        async def exercise():
            closing=asyncio.Event()
            async def events(**kwargs):
                await asyncio.sleep(10)
                yield SimpleNamespace(content=None)
            async def close():
                closing.set()
                await asyncio.sleep(10)
            runner=SimpleNamespace(run_async=events,close=close)
            with patch.object(base,"Runner",return_value=runner):
                task=asyncio.create_task(base._run_adk_agent_async(SimpleNamespace(model="close-test"),"input"))
                await asyncio.sleep(0)
                task.cancel()
                await closing.wait()
                task.cancel()
                await asyncio.gather(task,return_exceptions=True)
                await asyncio.sleep(0)
                self.assertFalse([t for t in asyncio.all_tasks()
                                  if t is not asyncio.current_task() and not t.done()])
        asyncio.run(exercise())

    def test_server_deadline_has_minimum_but_local_timeout_remains_short(self):
        from phasec.agents import base
        from unittest.mock import AsyncMock
        configs = []
        async def events(**kwargs):
            configs.append(kwargs["run_config"])
            yield SimpleNamespace(content=None)
        runner = SimpleNamespace(run_async=events,close=AsyncMock())
        with patch.object(base,"Runner",return_value=runner):
            asyncio.run(base._run_adk_agent_async(SimpleNamespace(model="deadline-test"),
                                                  "input",timeout_sec=0.02))
        self.assertEqual(configs[0].http_options.timeout,10000)
        async def delayed(*args,**kwargs):
            await asyncio.sleep(1)
        started = time.monotonic()
        with patch.object(base,"_run_adk_agent_async",side_effect=delayed):
            with self.assertRaises(TimeoutError):
                base.run_adk_agent_sync(SimpleNamespace(),"input",timeout_sec=0.02)
        self.assertLess(time.monotonic()-started,0.5)

    def test_context_budget_keeps_completed_work_and_stops_provider_retries(self):
        from phasec.agents import base
        from phasec.agents.context_agent import ProgramContextAgent
        cfg = load_config(allow_deterministic_fallback=True)
        cfg.source_context.context_llm_budget_sec=0.03
        cfg.source_context.cache_completions=False
        cfg.source_context.chunk_max_chars=500
        cfg.source_context.inline_max_chars=1000
        async def delayed(*args,**kwargs):
            await asyncio.sleep(1)
        started=time.monotonic()
        with patch("phasec.agents.context_agent.run_adk_agent_sync",base.run_adk_agent_sync), \
             patch.object(base,"_run_adk_agent_async",side_effect=delayed) as call:
            report=ProgramContextAgent(cfg).analyze("int shared;\n"*300)
        self.assertEqual(call.call_count,1)
        self.assertLess(time.monotonic()-started,0.5)
        self.assertTrue(any("deterministic analysis" in n for n in report.instrumentation_notes))

    def test_stalled_agent_is_inconclusive_and_next_program_continues(self):
        cfg = load_config()
        cfg.phase_b.auto_run_phase_a_if_unaugmented = False
        cfg.program_timeout_sec = 0.1
        context = Mock()
        def stalled(source, program_id):
            time.sleep(2)
        context.analyze.side_effect = stalled
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp)/"input.c"
            path.write_text("int main(){return 0;}\n")
            controller = PhaseCPipelineController(cfg, context_agent=context)
            started = time.monotonic()
            result = controller.run_program(path, artifacts_dir=Path(tmp)/"artifacts")
            self.assertLess(time.monotonic()-started, 1)
            self.assertEqual(result.final_verdict, RaceVerdict.AGENT_ERROR)
            self.assertIn("budget:exhausted", result.tags)
            self.assertIn("context analysis", result.agent_error)
            progress = json.loads((Path(tmp)/"artifacts/input/progress.json").read_text())
            self.assertEqual(progress["stage"], "budget_exhausted")
            # A new program receives a fresh deadline, rather than inheriting
            # the expired deadline of the previous program.
            context.analyze.side_effect = RuntimeError("next program reached")
            result = controller.run_program(path)
            self.assertIn("next program reached", result.agent_error)
            self.assertNotIn("budget:exhausted", result.tags)

    def test_deadline_kills_native_children(self):
        with tempfile.TemporaryDirectory() as tmp:
            marker = Path(tmp)/"orphan"
            code = "import time,pathlib;time.sleep(.5);pathlib.Path(" + repr(str(marker)) + ").touch()"
            with self.assertRaises(ProgramBudgetExceeded), program_budget(0.1):
                run_bounded([sys.executable, "-c", code], timeout=10, max_output_bytes=1024)
            time.sleep(0.6)
            self.assertFalse(marker.exists())

    def test_llm_task_is_cancelled_before_next_invocation(self):
        from phasec.agents import base
        cancelled = []
        async def delayed(*args, **kwargs):
            try:
                await asyncio.sleep(2)
            finally:
                cancelled.append(True)
        with patch.object(base, "_run_adk_agent_async", side_effect=delayed):
            with self.assertRaises(ProgramBudgetExceeded), program_budget(0.1):
                base.run_adk_agent_sync(SimpleNamespace(), "input", timeout_sec=10)
        self.assertTrue(cancelled)
        loop = base._get_persistent_event_loop()
        self.assertFalse([t for t in asyncio.all_tasks(loop) if not t.done()])

    def test_interrupt_saves_partial_summary_without_fabricating_result(self):
        cfg = load_config()
        with tempfile.TemporaryDirectory() as tmp:
            cfg.storage.runs_root_dir = tmp
            controller = Mock()
            controller.run_program.side_effect = KeyboardInterrupt
            runner = BatchExperimentRunner(cfg, controller)
            manifest = BatchManifest(manifest_id="stop", programs=[dict(
                program_id="P138", source_path="not-read.c")])
            with self.assertRaises(KeyboardInterrupt):
                runner.run_batch(manifest, "stop")
            summary = json.loads((Path(tmp)/"stop/summary.json").read_text())
            self.assertEqual(summary["total_programs"], 0)


if __name__ == "__main__":
    unittest.main()

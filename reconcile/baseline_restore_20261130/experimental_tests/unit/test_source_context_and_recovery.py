import asyncio
import json
import sys
import tempfile
import unittest
import zipfile
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import AsyncMock, patch

from phasec.models.schemas import PipelineConfig, ProgramContextReport, ExecutionResult, SingleRunExecution
from phasec.tools.source_context import SourceIndex, apply_source_edits, windowed_edit, request_json
from phasec.process import run_bounded
from phasec.tools.detector_parser import parse_detector_execution
from phasec.validation.semantics import validate_semantic_preservation
from phasec.experiments.audit import audit_runs


class SourceContextTests(unittest.TestCase):
    def test_review_candidate_coordinates_target_repair_windows(self):
        from phasec.agents.repair_agent import coverage_repair_lines
        candidate="int x;\n"*300
        lines=coverage_repair_lines("",candidate,[
            "Candidate line 250: Missing reads on lines 250-254."])
        self.assertEqual(lines,set(range(250,255)))
        self.assertIsNone(coverage_repair_lines("",candidate,["Candidate line 400: outside source"]))

    def test_invalid_cached_response_is_regenerated_under_stronger_validation(self):
        cfg=PipelineConfig()
        with tempfile.TemporaryDirectory() as tmp:
            cfg.source_context.cache_dir=tmp
            request_json(cfg,"old weakly validated prompt",lambda _: '{"value":0}',"test",lambda x:x)
            def validate(data):
                if data["value"]!=1:
                    raise ValueError("Stronger validation")
                return data
            calls=[]
            def respond(prompt):
                calls.append(prompt)
                return '{"value":1}'
            result=request_json(cfg,"old weakly validated prompt",respond,"test",validate)
            self.assertEqual(result,{"value":1})
            self.assertEqual(len(calls),1)

    def test_mutating_nonempty_edit_is_corrected_before_completion_is_cached(self):
        cfg=PipelineConfig()
        cfg.source_context.cache_completions=False
        report=ProgramContextReport(program_id="preserve",concurrency_model="serial")
        calls=[]
        def respond(prompt):
            calls.append(prompt)
            if len(calls)==1:
                return json.dumps({"edits":[dict(start_line=1,end_line=1,
                    original="int value=1;\n",replacement="int value=2;\n")]})
            return '{"edits":[]}'
        result=windowed_edit("int value=1;\n",report,cfg,respond,"Instrument")
        self.assertEqual(result,'#include "drace_c.h"\nint value=1;\n')
        self.assertEqual(len(calls),2)

    def test_precise_coverage_repair_visits_only_the_affected_window(self):
        from phasec.agents.repair_agent import coverage_repair_lines
        cfg = PipelineConfig()
        cfg.source_context.chunk_max_chars = 500
        cfg.source_context.cache_completions = False
        original = "".join(f"value_{i}++;\n" for i in range(100))
        candidate = '#include "drace_c.h"\n' + original
        diagnostics = ['These shared accesses have no `drace_*` call for that location and line: value_80 (write, line 81).']
        selected = coverage_repair_lines(original, candidate, diagnostics)
        self.assertEqual(selected, {82})
        prompts = []
        def respond(prompt):
            prompts.append(prompt)
            return '{"edits": []}'
        report = ProgramContextReport(program_id="target",concurrency_model="serial")
        result = windowed_edit(candidate,report,cfg,respond,"Repair.",owned_lines=selected)
        self.assertEqual(result, candidate)
        self.assertEqual(len(prompts),1)
        self.assertIsNone(coverage_repair_lines(original,candidate,["Unlocalized semantic error"]))
        self.assertIsNone(coverage_repair_lines(original,candidate+"value_80++;\n",diagnostics))

    def test_repair_can_restart_after_interruption_without_candidate(self):
        from phasec.orchestration.recovery import recover_from_audit
        from phasec.models.schemas import ProgramExperimentResult
        cfg = PipelineConfig()
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            source = root/"P1.c"
            source.write_text("int main(){return 0;}\n")
            cfg.storage.runs_root_dir = str(root/"runs")
            audit = root/"audit.json"
            audit.write_text(json.dumps(dict(programs=[dict(
                program_id="P1",mode="blind_evaluation",verdict="AGENT_ERROR",source_path=str(source),
                provenance=str(root/"old"/"results.jsonl"))],retry_manifest={"programs":[]})))
            expected = ProgramExperimentResult(
                experiment_id="fresh",program_id="P1",source_path=str(source),concurrency_model="serial",
                evaluation_mode="blind_evaluation",model_name="test",prompt_version="test",
                first_attempt_verdict="NO_RACE",final_verdict="NO_RACE",total_attempts=1)
            with patch("phasec.orchestration.recovery.PhaseCPipelineController") as controller:
                controller.return_value.run_program.return_value = expected
                results,notes = recover_from_audit(audit,cfg,"fresh",repair=True)
                controller.return_value.run_program.assert_called_once()
                self.assertEqual(results[0].final_verdict.value,"NO_RACE")
                self.assertEqual(len(notes),1)

    def test_unsupported_original_source_does_not_reach_llm(self):
        from phasec.orchestration.controller import PhaseCPipelineController
        from unittest.mock import Mock
        context = Mock()
        context.analyze.side_effect = AssertionError("Unsupported source reached LLM")
        cfg = PipelineConfig()
        with tempfile.TemporaryDirectory() as tmp:
            source = Path(tmp)/"unsupported.c"
            source.write_text("int main(){\n#pragma omp task transparent\n{}\nreturn 0;\n}\n")
            controller = PhaseCPipelineController(cfg,context_agent=context)
            result = controller.run_program(source,artifacts_dir=Path(tmp)/"artifacts")
            self.assertEqual(result.final_verdict.value,"COMPILE_ERROR")
            context.analyze.assert_not_called()
            self.assertTrue((Path(tmp)/"artifacts"/"unsupported"/"result.json").exists())

    def test_completed_windows_resume_without_another_model_call(self):
        cfg = PipelineConfig()
        with tempfile.TemporaryDirectory() as tmp:
            cfg.source_context.cache_dir = tmp
            calls = []
            def respond(prompt):
                calls.append(prompt)
                return '{"edits": []}'
            for _ in range(2):
                request_json(cfg,"same source window",respond,"edit",lambda x:x)
            self.assertEqual(len(calls),1)
            cfg.model.request_timeout_sec *= 2
            request_json(cfg,"same source window",respond,"edit",lambda x:x)
            self.assertEqual(len(calls),1)
            request_json(cfg,"changed source window",respond,"edit",lambda x:x)
            self.assertEqual(len(calls),2)

    def test_private_scalars_of_orphaned_tasks_keep_shared_pointees(self):
        from phasec.tools.source_inspection import inspect_program_source
        source = '''void worker(int *shared) {
  int scratch;
#pragma omp task shared(shared)
  {
    scratch = 1;
    shared[0] = scratch;
  }
}
'''
        report = inspect_program_source(source)
        self.assertIn("scratch",report.line_private_variables[5])
        self.assertNotIn("shared",report.line_private_variables[5])
        self.assertFalse(any(a.variable == "scratch" for a in report.candidate_accesses))
        self.assertTrue(any(a.expression == "shared[0]" for a in report.candidate_accesses))

    def test_context_windows_accept_narrow_access_schema(self):
        from phasec.agents.context_agent import ProgramContextAgent
        cfg = PipelineConfig()
        cfg.source_context.inline_max_chars = 1000
        cfg.source_context.chunk_max_chars = 500
        cfg.source_context.cache_completions = False
        agent = ProgramContextAgent(cfg,llm_responder=lambda p:'{"candidate_accesses": [], "parallel_regions": [{"construct": "unused"}]}')
        report = agent.analyze("int global;\n"*100)
        self.assertEqual(report.program_id,"program")

    def test_address_side_effect_is_rejected(self):
        from phasec.validation.instrumentation import validate_instrumentation_api
        report = validate_instrumentation_api('#include "drace_c.h"\nvoid f(){drace_read(&a[i++],drace_tid(),0,1);}')
        self.assertFalse(report.passed)

    def test_repair_may_remove_incorrect_drace_calls(self):
        source = 'drace_read(&a,drace_tid(),0,1);\nint a;\n'
        result = apply_source_edits(source,[dict(start_line=1,end_line=1,original=source.splitlines(keepends=True)[0],replacement="")])
        self.assertEqual(result,"int a;\n")

    def test_all_windows_visited_and_exact_edits_keep_full_source(self):
        cfg = PipelineConfig()
        cfg.source_context.chunk_max_chars = 500
        cfg.source_context.cache_completions = False
        source = "".join(f"int value_{i} = {i};\n" for i in range(100))
        prompts = []
        def responder(prompt):
            prompts.append(prompt)
            return '{"edits": []}'
        context = ProgramContextReport(program_id="test", concurrency_model="serial")
        result = windowed_edit(source, context, cfg, responder, "Instrument.")
        index = SourceIndex(source, cfg)
        self.assertEqual(len(prompts), len(index.windows))
        self.assertEqual("".join(w.text for w in index.windows), source)
        self.assertEqual(result, '#include "drace_c.h"\n'+source)
        self.assertTrue(all(len(p) < 14000 for p in prompts))

    def test_edits_reject_stale_overlapping_deleted_and_cross_window_spans(self):
        source = "int a;\nint b;\n"
        with self.assertRaises(ValueError):
            apply_source_edits(source, [dict(start_line=1,end_line=1,original="wrong\n",replacement="int c;\n")])
        edit = dict(start_line=1,end_line=1,original="int a;\n",replacement="int c;\n")
        with self.assertRaises(ValueError):
            apply_source_edits(source,[edit,edit])
        with self.assertRaises(ValueError):
            apply_source_edits(source,[dict(edit,replacement="")])

    def test_embeddings_are_cached_and_invalidated_on_source_change(self):
        cfg = PipelineConfig()
        cfg.source_context.embedding_model = "test-embedding"
        calls = []
        def embed(texts, task):
            calls.append((texts,task))
            return [[1.0,0.5] for _ in texts]
        with tempfile.TemporaryDirectory() as tmp:
            cfg.source_context.cache_dir = tmp
            first = SourceIndex("int a;\n", cfg, embed)
            again = SourceIndex("int a;\n", cfg, embed)
            self.assertEqual(first.vectors, again.vectors)
            self.assertEqual(len(calls),1)
            SourceIndex("int b;\n",cfg,embed)
            self.assertEqual(len(calls),2)

    def test_added_or_reordered_program_statements_fail_semantics(self):
        source = "int main(){int a=1; a++; return a;}\n"
        altered = '#include "drace_c.h"\n' + source.replace("a++;", "a++; a=0;")
        self.assertFalse(validate_semantic_preservation(source,altered).passed)

    def test_process_output_is_bounded_and_nonzero_exit_is_inconclusive(self):
        output = run_bounded([sys.executable,"-c", "while True: print('x'*4096,flush=True)"],
                             timeout=2,max_output_bytes=1024)
        self.assertTrue(output.output_limited)
        self.assertLessEqual(len(output.stdout.encode())+len(output.stderr.encode()),1024)
        result = parse_detector_execution(ExecutionResult(runs=[
            SingleRunExecution(run_index=1,return_code=1)]),PipelineConfig())
        self.assertEqual(result.verdict.value,"RUNTIME_ERROR")

    def test_audit_includes_archives_deduplicates_and_separates_oracle(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root/"programs").mkdir()
            (root/"programs"/"P1.c").write_text("int main(){}")
            runs = root/"runs"
            runs.mkdir()
            record = dict(program_id="P1",experiment_id="one",timestamp_utc="2026-01-01",
                          final_verdict="COMPILE_ERROR",evaluation_mode="blind_evaluation")
            (runs/"results.jsonl").write_text(json.dumps(record)+"\n")
            oracle = dict(record,experiment_id="oracle",evaluation_mode="oracle_guided",final_verdict="NO_RACE")
            with zipfile.ZipFile(runs/"logs.zip","w") as z:
                z.writestr("one/results.jsonl",json.dumps(record)+"\n"+json.dumps(oracle))
            (runs/"incomplete.log").write_text("context length exceeded")
            report = audit_runs(runs,root/"programs")
            self.assertEqual(report["records"],2)
            self.assertEqual(len(report["retry_manifest"]["programs"]),1)
            self.assertEqual(len(report["programs"]),2)
            self.assertTrue(report["log_signatures"])

    def test_request_error_does_not_poison_next_program(self):
        from phasec.agents import base
        async def fail(**kwargs):
            raise ValueError("request context too long")
            yield
        async def succeed(**kwargs):
            yield SimpleNamespace(content=SimpleNamespace(parts=[SimpleNamespace(text="ok")]))
        runner = SimpleNamespace(run_async=fail,close=AsyncMock())
        agent = SimpleNamespace(model="test-model")
        with patch.object(base,"Runner",return_value=runner):
            with self.assertRaises(ValueError):
                asyncio.run(base._run_adk_agent_async(agent,"long input"))
            self.assertNotIn("test-model",base._UNREACHABLE_MODELS)
            runner.run_async = succeed
            self.assertEqual(asyncio.run(base._run_adk_agent_async(agent,"small input")),"ok")


if __name__ == "__main__":
    unittest.main()

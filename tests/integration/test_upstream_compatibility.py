"""Compare extensions against the verified upstream pipeline without live LLM calls."""
import csv
import hashlib
import io
import json
import tempfile
import unittest
from contextlib import ExitStack
from pathlib import Path
from unittest.mock import patch

from phasec.agents import InstrumentationAgent
from phasec.config import PROJECT_ROOT, load_config
from phasec.experiments.reporting import generate_race_locations_csv
from phasec.extensions.controller import ReportingController, InstrumentationAdapter, optional_preparation
from phasec.models.schemas import PipelineConfig, ProgramContextReport, ReviewReport
from phasec.orchestration.controller import PhaseCPipelineController


class UpstreamCompatibilityTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.baseline=json.loads((PROJECT_ROOT/'tests/fixtures/upstream_16e3ae8.json').read_text())

    def test_core_matches_verified_commit_except_documented_hotfixes(self):
        hotfix=json.loads((PROJECT_ROOT/'tests/fixtures/native_teardown_v1.json').read_text())
        self.assertEqual(hotfix['upstream_commit'],self.baseline['commit'])
        self.assertEqual(hotfix['revision'],PipelineConfig().pipeline_revision)
        self.assertTrue(set(hotfix['files'])<=set(self.baseline['protected_sha256']))
        for name,digest in self.baseline['protected_sha256'].items():
            with self.subTest(path=name):
                if name in hotfix['files']:
                    self.assertTrue(hotfix['files'][name]['reason'])
                    digest=hotfix['files'][name]['sha256']
                self.assertEqual(hashlib.sha256((PROJECT_ROOT/name).read_bytes()).hexdigest(),digest)

    def test_original_config_defaults_and_agent_contracts_are_preserved(self):
        def compare(original,current):
            for name,value in original.items():
                if isinstance(value,dict):
                    compare(value,current[name])
                else:
                    self.assertEqual(current[name],value,name)
        cfg=PipelineConfig()
        compare(self.baseline['defaults'],cfg.model_dump(mode='json'))
        self.assertIsNone(cfg.program_timeout_sec)
        self.assertEqual(cfg.batch_workers,1)
        self.assertFalse(cfg.source_context.enabled)
        self.assertFalse(cfg.phase_b.partial_join_groups)
        self.assertFalse(cfg.phase_b.trim_blank_lines)
        ctx=ProgramContextReport(program_id='baseline',concurrency_model='serial')
        self.assertEqual(ctx.model_dump_json(),self.baseline['context_json'])
        self.assertEqual(ReviewReport(approved=True).model_dump_json(),self.baseline['review_json'])
        prompt=InstrumentationAgent(cfg).build_instrumentation_prompt('int main(){return 0;}\n',ctx)
        self.assertEqual(hashlib.sha256(prompt.encode()).hexdigest(),self.baseline['instrumentation_prompt_sha256'])

    def test_enabling_large_source_support_preserves_short_source_prompt_and_output(self):
        cfg=load_config()
        cfg.source_context.enabled=True
        source='int main(){return 0;}\n'
        ctx=ProgramContextReport(program_id='baseline',concurrency_model='serial')
        original_prompts=[]
        adapter_prompts=[]
        original=InstrumentationAgent(cfg,lambda p: original_prompts.append(p) or source).instrument(source,ctx)
        extended=InstrumentationAdapter(cfg,lambda p: adapter_prompts.append(p) or source).instrument(source,ctx)
        self.assertEqual(original_prompts,adapter_prompts)
        self.assertEqual(original,extended)

    def test_large_file_opt_in_visits_all_windows_and_retains_source(self):
        from phasec.tools.source_context import SourceIndex
        cfg=load_config()
        cfg.source_context.enabled=True
        cfg.source_context.inline_max_chars=1000
        cfg.source_context.chunk_max_chars=500
        cfg.source_context.cache_completions=False
        source=''.join(f'int value_{i}={i};\n' for i in range(150))
        ctx=ProgramContextReport(program_id='large',concurrency_model='serial')
        prompts=[]
        output=InstrumentationAdapter(cfg,lambda p: prompts.append(p) or '{"edits":[]}').instrument(source,ctx)
        self.assertEqual(len(prompts),len(SourceIndex(source,cfg).windows))
        self.assertEqual(output.instrumented_source,'#include "drace_c.h"\n'+source)
        self.assertTrue(all(len(p)<14000 for p in prompts))
        self.assertFalse(output.used_fallback)

    def test_native_pipeline_and_verdicts_match_before_and_after_reporting_adapter(self):
        cases=[('openmp/omp_race_shared_sum.c','RACE'),
               ('pthreads/pthread_norace_create_join_phases.c','NO_RACE')]
        with ExitStack() as stack, tempfile.TemporaryDirectory() as tmp:
            # Deliberately exercise the same upstream deterministic fallback in both runs.
            for module in ('context_agent','instrumentation_agent','review_agent','repair_agent'):
                stack.enter_context(patch('phasec.agents.'+module+'.run_adk_agent_sync',
                                           side_effect=RuntimeError('offline compatibility test')))
            for filename,expected in cases:
                with self.subTest(program=filename):
                    cfg=load_config(allow_deterministic_fallback=True)
                    source=PROJECT_ROOT/'benchmarks'/filename
                    before=source.read_bytes()
                    baseline=PhaseCPipelineController(cfg).run_program(source)
                    extended=ReportingController(cfg).run_program(source,artifacts_dir=Path(tmp)/'artifacts')
                    self.assertEqual(baseline.final_verdict.value,expected)
                    for field in ('final_verdict','first_attempt_verdict','total_attempts',
                                  'compile_succeeded','validation_passed','runtime_succeeded','phase_a_executed'):
                        self.assertEqual(getattr(baseline,field),getattr(extended,field),field)
                    self.assertEqual([a.instrumented_source_hash for a in baseline.attempts],
                                     [a.instrumented_source_hash for a in extended.attempts])
                    self.assertEqual(before,source.read_bytes())
                    report=(Path(tmp)/'artifacts'/source.stem/'summary_report.md').read_text()
                    self.assertIn('ProgramContextAgent',report)
                    if expected=='RACE':
                        rows=list(csv.DictReader(io.StringIO(generate_race_locations_csv([extended]))))
                        self.assertTrue(rows)
                        self.assertTrue(all(r['Mapping_Status']=='mapped_original' for r in rows))
                        self.assertTrue(all(r['Original_Line_1'] and r['Original_Line_2'] for r in rows))

    def test_line_trimming_is_scoped_and_keeps_original_source_coordinates(self):
        from phasec.orchestration import controller
        from phasec.locations import locate_race_events
        from phasec.models.schemas import DetectedRaceEvent
        cfg=load_config()
        cfg.phase_b.auto_run_phase_a_if_unaugmented=False
        cfg.phase_b.clean_comments=False
        cfg.phase_b.format_with_braces=False
        original='int shared;   \n\nvoid f(){shared++;} //phase id:0\n'
        prepare=controller.prepare_phase_b_input
        baseline=prepare(original,cfg).cleaned_source
        cfg.phase_b.trim_blank_lines=True
        cfg.phase_b.trim_trailing_whitespace=True
        with optional_preparation(cfg,None):
            trimmed=controller.prepare_phase_b_input(original,cfg).cleaned_source
        self.assertIs(controller.prepare_phase_b_input,prepare)
        self.assertNotEqual(trimmed,baseline)
        self.assertNotIn('\n\n',trimmed)
        event=DetectedRaceEvent(phase_id=0,line1=2,line2=2,raw_message='race')
        locate_race_events([event],original,trimmed,'/source.c')
        self.assertEqual(event.original_line1,3)
        self.assertEqual(event.line1,2)


if __name__=='__main__':
    unittest.main()

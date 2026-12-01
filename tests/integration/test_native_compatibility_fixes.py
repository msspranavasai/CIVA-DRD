"""Regressions reproduced from saved failures, without model calls."""
import json
import sys
import tempfile
import unittest
from pathlib import Path

from phasec.config import PROJECT_ROOT, load_config
from phasec.experiments.storage import ExperimentStorageManager
from phasec.integrations.phase_b import format_source_preserve_phase_ids, prepare_phase_b_input
from phasec.models.schemas import BatchManifest
from phasec.orchestration.batch_runner import BatchExperimentRunner
from phasec.source import source_tokens
from phasec.tools.compiler import compile_instrumented_source
from phasec.tools.detector_parser import parse_detector_execution
from phasec.tools.executor import execute_instrumented_binary


class NativeCompatibilityFixTests(unittest.TestCase):
    def test_saved_teardown_regressions_keep_race_and_norace_verdicts(self):
        cfg=load_config()
        cfg.detector.execution_timeout_sec=3
        with tempfile.TemporaryDirectory() as tmp:
            for pid,expected in [('P196','RACE'),('P293','RACE'),('P334','NO_RACE')]:
                with self.subTest(program=pid):
                    source=(PROJECT_ROOT/'tests/fixtures/native_teardown'/(pid+'.c')).read_text()
                    out=Path(tmp)/pid
                    comp=compile_instrumented_source(source,out,cfg)
                    self.assertTrue(comp.succeeded,comp.stderr)
                    execution=execute_instrumented_binary(out,cfg,num_runs=5)
                    self.assertFalse(execution.any_crashed)
                    self.assertEqual(parse_detector_execution(execution,cfg).verdict.value,expected)

    def test_recovery_profile_compiles_openmp_syntax_without_changing_source(self):
        cfg=load_config(config_path='config/experiments/compatibility_recovery.yaml')
        self.assertEqual(cfg.detector.execution_timeout_sec,45)
        self.assertTrue(cfg.source_context.enabled)
        source=('#include "drace_c.h"\nint main(){int a[4];\n'
                '#pragma omp metadirective otherwise(parallel for)\n'
                'for(int i=0;i<4;i++)a[i]=i;return 0;}\n')
        with tempfile.TemporaryDirectory() as tmp:
            comp=compile_instrumented_source(source,Path(tmp)/'metadirective',cfg)
            self.assertTrue(comp.succeeded,comp.stderr)
            self.assertIn('-fopenmp-version=60',comp.command)
            self.assertEqual((Path(tmp)/'metadirective.c').read_text(),source)

    @unittest.skipUnless(sys.platform=='darwin','Darwin initializer compatibility')
    def test_phase_c_uses_same_pthread_initializer_mapping_as_phase_a(self):
        cfg=load_config()
        source=('#include <pthread.h>\n#include "drace_c.h"\n'
                'pthread_mutex_t m=PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;\n'
                'int main(){pthread_mutex_lock(&m);pthread_mutex_unlock(&m);return 0;}\n')
        with tempfile.TemporaryDirectory() as tmp:
            out=Path(tmp)/'initializer'
            comp=compile_instrumented_source(source,out,cfg)
            self.assertTrue(comp.succeeded,comp.stderr)
            self.assertIn('-DPTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP=PTHREAD_RECURSIVE_MUTEX_INITIALIZER',comp.command)
            self.assertEqual((Path(tmp)/'initializer.c').read_text(),source)
            execution=execute_instrumented_binary(out,cfg,num_runs=1)
            self.assertEqual(parse_detector_execution(execution,cfg).verdict.value,'NO_RACE')

    def test_tile_collapse_loop_nest_survives_phase_b_and_compiles(self):
        cfg=load_config()
        cfg.phase_b.auto_run_phase_a_if_unaugmented=False
        source=('#include <stdio.h>\nint main(){\n'
                '#pragma omp parallel for collapse(3) num_threads(1)\n'
                '#pragma omp tile sizes(4)\n'
                'for(int i=0;i<6;i++)\nfor(int j=0;j<2;j++)\nprintf("%d %d\\n",i,j);\nreturn 0;}\n')
        self.assertEqual(format_source_preserve_phase_ids(source,cfg.compiler.clang_format),source)
        prepared=prepare_phase_b_input(source,cfg).cleaned_source
        self.assertEqual([t.value for t in source_tokens(prepared)],[t.value for t in source_tokens(source)])
        with tempfile.TemporaryDirectory() as tmp:
            comp=compile_instrumented_source(prepared,Path(tmp)/'tile',cfg)
            self.assertTrue(comp.succeeded,comp.stderr)

    def test_resume_refuses_pre_fix_measurements_and_preserves_them(self):
        cfg=load_config()
        with tempfile.TemporaryDirectory() as tmp:
            cfg.storage.runs_root_dir=tmp
            storage=ExperimentStorageManager('old',cfg)
            storage.initialize()
            previous=json.loads(storage.config_snapshot_path.read_text())
            previous.pop('pipeline_revision')
            storage.config_snapshot_path.write_text(json.dumps(previous))
            storage.results_jsonl_path.write_text('')
            before=storage.config_snapshot_path.read_bytes()
            with self.assertRaisesRegex(ValueError,'different pipeline revision'):
                BatchExperimentRunner(cfg).run_batch(BatchManifest(manifest_id='old',programs=[]),'old',resume=True)
            self.assertEqual(storage.config_snapshot_path.read_bytes(),before)
            self.assertEqual(storage.results_jsonl_path.read_bytes(),b'')


if __name__=='__main__':
    unittest.main()

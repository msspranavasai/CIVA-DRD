"""Historical fallback must not change workloads or bypass rejected reviews."""
import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from phasec.config import load_config
from phasec.extensions.checkpoints import historical_checkpoint, compile_error
from phasec.models.schemas import ProgramContextReport
from phasec.orchestration.recovery import recover_from_audit


class CheckpointRecoveryTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name).resolve()
        self.cfg = load_config(config_path='config/experiments/checkpoint_recovery_v3.yaml')
        self.cfg.storage.runs_root_dir = str(self.root / 'runs')
        self.original = ('#include <omp.h>\n#include <vector>\n'
                         'class Box { int a; public: int value(){return a;} };\n'
                         'Box box; int x;\nint main(){\n'
                         '#pragma omp parallel num_threads(4)\n{\n'
                         'x++; //phase id:1\n}\nreturn 0;}\n')
        self.source_path = self.root / 'P1.cpp'
        self.source_path.write_text(self.original)
        self.context = ProgramContextReport(program_id='P1', concurrency_model='openmp',
                                            phase_ids_present=[1], line_to_phase_map={8: 1})
        self.good = '#include "drace_c.h"\n' + self.original.replace(
            'x++;', 'drace_read(&x, omp_get_thread_num(), 1, 8);\n'
                    'drace_write(&x, omp_get_thread_num(), 1, 8);\nx++;')
        # Static name checks accept this; the C++ compiler correctly rejects it.
        self.bad = self.good.replace('&x,', '&box.value(),')
        self.primary = self.fixture('primary', self.bad)
        self.fallback = self.fixture('historical', self.good)
        self.row = dict(program_id='P1', source_path=str(self.source_path),
                        provenance=str(self.primary / 'artifacts/P1/result.json'),
                        mode='blind_evaluation', verdict='COMPILE_ERROR')
        self.audit = self.root / 'audit.json'
        self.audit.write_text(json.dumps(dict(programs=[self.row], retry_manifest=dict(programs=[]))))

    def fixture(self, name, source):
        root = self.root / name
        base = root / 'artifacts/P1'
        base.mkdir(parents=True)
        (root / 'config_snapshot.json').write_text(self.cfg.model_dump_json())
        for name, text in {'original_source.c': self.original, 'phase_b_augmented.c': self.original,
                           'attempt_1_instrumented.c': source,
                           'context_report.json': self.context.model_dump_json(),
                           'workload.json': json.dumps(dict(profile='standard', program_args=[])),
                           'result.json': json.dumps(dict(evaluation_mode='blind_evaluation',
                               final_verdict='AGENT_ERROR', attempts=[dict(attempt_number=1,
                                   review_report=dict(approved=True, findings=[]))]))}.items():
            (base / name).write_text(text)
        return root

    def read_primary(self, pid, filename):
        return (self.primary / 'artifacts' / pid / filename).read_text()

    def select(self, directories=None):
        return historical_checkpoint(self.row, self.read_primary, self.cfg,
                                     directories or [self.fallback], [])

    def modify_json(self, path, update):
        data = json.loads(path.read_text())
        update(data)
        path.write_text(json.dumps(data))

    def test_compiler_catches_value_getter_addresses_and_accepts_precise_reads(self):
        self.assertIsNone(compile_error(self.good, self.cfg, self.source_path))
        self.assertIn('rvalue', compile_error(self.bad, self.cfg, self.source_path))

    def test_preflight_retains_existing_c_compiler_compatibility_flags(self):
        legacy = '#include "drace_c.h"\nint main(){return omp_get_thread_num();}\n'
        self.assertIsNone(compile_error(legacy, self.cfg, self.root / 'legacy.c'))
        self.assertIsNone(compile_error('class Box {}; int main(){Box b; return 0;}\n',
                                        self.cfg, self.root / 'minimal.cpp'))

    def test_selection_ignores_saved_verdict_and_expected_label(self):
        self.row['expected_verdict'] = 'NO_RACE'
        first = self.select()
        path = self.fallback / 'artifacts/P1/result.json'
        self.modify_json(path, lambda d: d.update(final_verdict='NO_RACE'))
        self.row['expected_verdict'] = 'RACE'
        self.assertEqual(first, self.select())

    def test_different_original_and_mutated_preparation_are_refused(self):
        base = self.fallback / 'artifacts/P1'
        for filename in ['original_source.c', 'phase_b_augmented.c']:
            with self.subTest(filename=filename):
                (base / filename).write_text(self.original.replace('x++;', 'x=0;'))
                with self.assertRaises(ValueError):
                    self.select()
                (base / filename).write_text(self.original)

    def test_workload_arguments_profile_thread_count_and_mode_must_match(self):
        configs = [lambda d: d.update(evaluation_mode='oracle_guided'),
                   lambda d: d['detector'].update(default_omp_num_threads=2)]
        for update in configs:
            with self.subTest(update=update):
                path = self.fallback / 'config_snapshot.json'
                self.modify_json(path, update)
                with self.assertRaises(ValueError):
                    self.select()
                path.write_text(self.cfg.model_dump_json())
        path = self.fallback / 'artifacts/P1/workload.json'
        for workload in [dict(profile='bounded', program_args=[]),
                         dict(profile='standard', program_args=['-s', '5'])]:
            path.write_text(json.dumps(workload))
            with self.assertRaises(ValueError):
                self.select()

    def test_current_explicit_arguments_cannot_silently_replace_saved_workload(self):
        self.cfg.detector.program_args = ['-s', '5']
        with self.assertRaises(ValueError):
            self.select()

    def test_rejected_reviews_and_unresolved_errors_are_refused(self):
        path = self.fallback / 'artifacts/P1/result.json'
        for review in [dict(approved=False, findings=[]), dict(approved=True, findings=[
                dict(severity='error', category='coverage', message='Missing read')])]:
            self.modify_json(path, lambda d: d['attempts'][0].update(review_report=review))
            with self.assertRaises(ValueError):
                self.select()

    def test_program_mutations_and_failed_compiler_proofs_are_refused(self):
        path = self.fallback / 'artifacts/P1/attempt_1_instrumented.c'
        path.write_text(self.good.replace('x++;', 'x=0;'))
        with self.assertRaises(ValueError):
            self.select()
        path.write_text(self.good)
        with patch('phasec.extensions.checkpoints.compile_error', return_value='compiler unavailable'):
            with self.assertRaises(ValueError):
                self.select()

    def test_search_continues_after_invalid_history_without_using_saved_verdicts(self):
        invalid = self.fixture('invalid', self.bad)
        self.assertEqual(self.select([invalid, self.fallback])[2], self.good)

    def test_native_recovery_backtracks_without_model_calls_and_records_provenance(self):
        from phasec.agents import InstrumentationAgent, ProgramContextAgent, RepairAgent
        with patch.object(InstrumentationAgent, 'instrument', side_effect=AssertionError('LLM call')), \
             patch.object(ProgramContextAgent, 'analyze', side_effect=AssertionError('LLM call')), \
             patch.object(RepairAgent, 'repair', side_effect=AssertionError('LLM call')):
            results, errors = recover_from_audit(self.audit, self.cfg, 'recovered',
                                                checkpoint_from=[self.fallback])
        self.assertEqual(errors, [])
        self.assertEqual(results[0].final_verdict.value, 'RACE')
        provenance = json.loads((self.root / 'runs/recovered/checkpoints/P1/provenance.json').read_text())
        self.assertEqual(provenance['selected_checkpoint'], str(self.fallback / 'artifacts/P1/result.json'))
        self.assertIn('rvalue', provenance['checkpoint_rejections'][0]['reason'])

    def test_working_primary_never_enters_historical_fallback(self):
        (self.primary / 'artifacts/P1/attempt_1_instrumented.c').write_text(self.good)
        with patch('phasec.extensions.checkpoints.historical_checkpoint', side_effect=AssertionError('fallback')):
            results, errors = recover_from_audit(self.audit, self.cfg, 'unchanged',
                                                checkpoint_from=[self.fallback])
        self.assertEqual(errors, [])
        self.assertEqual(results[0].final_verdict.value, 'RACE')

    def test_explicit_checkpoint_preference_replays_history_without_model_calls(self):
        (self.primary / 'artifacts/P1/attempt_1_instrumented.c').write_text(self.good)
        results, errors = recover_from_audit(self.audit,self.cfg,'preferred',
            checkpoint_from=[self.fallback],prefer_checkpoints=True)
        self.assertEqual(errors,[])
        self.assertEqual(results[0].final_verdict.value,'RACE')
        provenance=json.loads((self.root/'runs/preferred/checkpoints/P1/provenance.json').read_text())
        self.assertEqual(provenance['selected_checkpoint'],str(self.fallback/'artifacts/P1/result.json'))
        with self.assertRaises(ValueError):
            recover_from_audit(self.audit,self.cfg,'missing_history',prefer_checkpoints=True)

    def test_existing_recovery_does_not_enable_new_preflight_or_fallback(self):
        (self.primary / 'artifacts/P1/attempt_1_instrumented.c').write_text(self.good)
        with patch('phasec.extensions.checkpoints.compile_error', side_effect=AssertionError('preflight')), \
             patch('phasec.extensions.checkpoints.historical_checkpoint', side_effect=AssertionError('fallback')):
            results, errors = recover_from_audit(self.audit, self.cfg, 'legacy')
        self.assertEqual(errors, [])
        self.assertEqual(results[0].final_verdict.value, 'RACE')

    def test_explicit_history_requires_primary_review_even_without_v2_repairs(self):
        self.cfg.source_context.deterministic_read_repairs = False
        (self.primary / 'artifacts/P1/attempt_1_instrumented.c').write_text(self.good)
        path = self.primary / 'artifacts/P1/result.json'
        self.modify_json(path, lambda d: d['attempts'][0].update(review_report=dict(approved=False)))
        results, errors = recover_from_audit(self.audit, self.cfg, 'review_gate',
                                            checkpoint_from=[self.fallback])
        self.assertEqual(errors, [])
        self.assertEqual(results[0].final_verdict.value, 'RACE')
        provenance = json.loads((self.root / 'runs/review_gate/checkpoints/P1/provenance.json').read_text())
        self.assertEqual(provenance['selected_checkpoint'], str(self.fallback / 'artifacts/P1/result.json'))


if __name__ == '__main__':
    unittest.main()

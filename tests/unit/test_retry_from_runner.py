"""CLI selection of saved inconclusive results across pipeline revisions."""
import io
import tempfile
import unittest
from contextlib import redirect_stdout, redirect_stderr
from pathlib import Path
from unittest.mock import patch

import run_drd_benchmarks as cli
from phasec.experiments.metrics import compute_experiment_summary
from phasec.models.schemas import BatchManifest, ProgramExperimentResult


def result(pid,verdict):
    return ProgramExperimentResult(experiment_id='original',program_id=pid,source_path=pid+'.c',
        concurrency_model='serial',evaluation_mode='blind_evaluation',model_name='test',
        prompt_version='v1.0',first_attempt_verdict=verdict,final_verdict=verdict,total_attempts=1)


class RetryFromRunnerTests(unittest.TestCase):
    def test_only_latest_recorded_inconclusive_cases_are_rerun_with_workers_preserved(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            original=root/'original'
            original.mkdir()
            # P3 was conclusive once, then failed. P4 was never attempted.
            saved=[result('P1','NO_RACE'),result('P2','RACE'),result('P3','NO_RACE'),result('P3','TIMEOUT')]
            data=''.join(r.model_dump_json()+'\n' for r in saved)
            (original/'results.jsonl').write_text(data)
            (root/'P3.c').write_text('int main(){return 0;}\n')
            manifest=BatchManifest(manifest_id='retry',programs=[dict(program_id=pid,
                source_path=str(root/(pid+'.c'))) for pid in ('P1','P2','P3','P4')])
            calls=[]
            class ProbeRunner:
                def __init__(self,cfg):
                    self.cfg=cfg
                def run_batch(self,**kwargs):
                    calls.append((self.cfg,kwargs))
                    rows=[result(e.program_id,'NO_RACE') for e in kwargs['manifest'].programs]
                    return rows,compute_experiment_summary('retry',rows,self.cfg)
            output=io.StringIO()
            with patch.object(cli,'load_manifest_from_csv',return_value=manifest), \
                 patch.object(cli,'BatchExperimentRunner',ProbeRunner),redirect_stdout(output):
                code=cli.main(['--select','all','--workers','4','--omp-threads','4',
                    '--retry-from','original','--experiment-id','retry','--runs-dir',str(root)])
            self.assertEqual(code,0)
            cfg,kwargs=calls[0]
            self.assertEqual(cfg.batch_workers,4)
            self.assertEqual(cfg.detector.default_omp_num_threads,4)
            self.assertEqual([e.program_id for e in kwargs['manifest'].programs],['P3'])
            self.assertIn('retry_from:original',kwargs['manifest'].programs[0].tags)
            self.assertFalse(kwargs['retry_failed_only'])
            self.assertEqual((original/'results.jsonl').read_text(),data)
            self.assertIn('Programs Selected   : 1',output.getvalue())

    def test_retry_from_cannot_write_into_the_original_experiment(self):
        manifest=BatchManifest(manifest_id='test',programs=[dict(program_id='P1',source_path='missing.c')])
        with patch.object(cli,'load_manifest_from_csv',return_value=manifest), \
             patch.object(cli,'BatchExperimentRunner') as runner,redirect_stderr(io.StringIO()):
            with self.assertRaises(SystemExit) as raised:
                cli.main(['--select','all','--retry-from','original','--experiment-id','original'])
        self.assertEqual(raised.exception.code,2)
        runner.assert_not_called()

    def test_retry_from_does_nothing_when_selected_records_are_conclusive(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            (root/'original').mkdir()
            (root/'original/results.jsonl').write_text(result('P1','NO_RACE').model_dump_json()+'\n')
            manifest=BatchManifest(manifest_id='test',programs=[dict(program_id='P1',source_path='missing.c')])
            with patch.object(cli,'load_manifest_from_csv',return_value=manifest), \
                 patch.object(cli,'BatchExperimentRunner') as runner,redirect_stdout(io.StringIO()):
                code=cli.main(['--select','all','--retry-from','original','--experiment-id','retry',
                               '--runs-dir',str(root)])
            self.assertEqual(code,0)
            self.assertFalse((root/'retry').exists())
            runner.assert_not_called()


if __name__=='__main__':
    unittest.main()

"""Compiler-backed corrections must retain genuinely shared accesses."""
import unittest
from unittest.mock import patch

from phasec.config import load_config
from phasec.extensions.compiler_evidence import refine_firstprivate_context
from phasec.extensions.controller import ContextAdapter, RepairAdapter
from phasec.extensions.preservation import _only_instrumentation_added
from phasec.extensions.read_repairs import repair_scalar_reads
from phasec.models.schemas import MemoryAccessCandidate, ProgramContextReport, RepairTriggerReason


def access(source, text, variable, expression=None):
    line=source.splitlines().index(text)+1
    return MemoryAccessCandidate(variable=variable,expression=expression or variable,
                                 access_type='write',line_number=line,phase_id=1)


class PrecisionRecoveryTests(unittest.TestCase):
    def setUp(self):
        self.cfg=load_config(config_path='config/experiments/precision_recovery_v2.yaml')

    def private_fixture(self):
        source=('int shared_x;\nint main(){\nint local=0; int arr[4]={0};\n'
                'int *p=&shared_x; static int static_x;\n'
                '#pragma omp parallel default(firstprivate) shared(shared_x,static_x)\n{\n'
                'local++;\narr[0]++;\n(*p)++;\nshared_x++;\nstatic_x++;\n'
                'for(int i=0;i<4;i++){\narr[i]++;\n}\n}\nreturn 0;}\n')
        ctx=ProgramContextReport(program_id='scope',concurrency_model='openmp',candidate_accesses=[
            access(source,'local++;','local'),access(source,'arr[0]++;','arr','arr[0]'),
            access(source,'(*p)++;','p','*p'),access(source,'shared_x++;','shared_x'),
            access(source,'static_x++;','static_x'),access(source,'arr[i]++;','arr','arr[i]'),
            access(source,'arr[i]++;','i')])
        return source,ctx

    def test_private_scalars_arrays_and_loop_indices_do_not_hide_shared_storage(self):
        source,ctx=self.private_fixture()
        result=refine_firstprivate_context(source,ctx,self.cfg)
        self.assertEqual({a.variable for a in result.candidate_accesses},{'p','shared_x','static_x'})
        self.assertEqual(len(ctx.candidate_accesses),7)

    def test_unproven_or_nested_constructs_retain_candidates(self):
        source,ctx=self.private_fixture()
        nested=source.replace('local++;','#pragma omp parallel shared(local)\n{local++;}')
        self.assertIs(refine_firstprivate_context(nested,ctx,self.cfg),ctx)
        escaped='void publish(int *);\n'+source.replace('local++;','local++; publish(arr);')
        self.assertIs(refine_firstprivate_context(escaped,ctx,self.cfg),ctx)
        with patch('phasec.extensions.compiler_evidence.function_ast',return_value=None):
            self.assertIs(refine_firstprivate_context(source,ctx,self.cfg),ctx)
        self.assertIs(refine_firstprivate_context('// Unicode: λ\n'+source,ctx,self.cfg),ctx)

    def test_replay_cannot_ignore_unresolved_saved_review_errors(self):
        from phasec.orchestration.recovery import _only_resolved_scalar_findings, _private_only_coverage_findings
        original,candidate,ctx,diagnostic=self.read_fixture()
        rejected=dict(approved=False,findings=[dict(severity='error',category='semantics',
            line_number=1,message='Original statement was changed.')],suggested_fixes=[diagnostic])
        self.assertFalse(_only_resolved_scalar_findings(rejected,original,candidate))
        self.assertFalse(_private_only_coverage_findings(rejected,ctx,True))
        rejected['findings'][0].update(category='instrumentation_coverage',
            message='Zero `drace_*` memory event calls found in instrumented source')
        self.assertFalse(_private_only_coverage_findings(rejected,ctx,False))
        self.assertTrue(_private_only_coverage_findings(rejected,ctx,True))

    def read_fixture(self,expression='scale + 1',shadow=False):
        prefix='double scale=3;\n' if shadow else ''
        source=('#include <omp.h>\ndouble scale=2, out[2];\nint main(){\n'
                '#pragma omp parallel num_threads(2)\n{\n'+prefix+
                'int t=omp_get_thread_num(); //phase id:1\n'
                'out[t] = //phase id:1\n'+expression+'; //phase id:1\n}\nreturn 0;}\n')
        lines=source.splitlines()
        target=lines.index(expression+'; //phase id:1')+1
        store=lines.index('out[t] = //phase id:1')+1
        candidate='#include "drace_c.h"\n'+source.replace('out[t] =',
            f'drace_write(&out[t], omp_get_thread_num(), 1, {store});\nout[t] =')
        ctx=ProgramContextReport(program_id='reads',concurrency_model='openmp',
            phase_ids_present=[1],line_to_phase_map={i:1 for i,s in enumerate(lines,1) if '//phase id:1' in s})
        diagnostic=f'Add drace_read(&scale, omp_get_thread_num(), 1, {target});'
        return source,candidate,ctx,diagnostic

    def test_multiline_read_is_logged_before_complete_statement_with_original_callid(self):
        original,candidate,ctx,diagnostic=self.read_fixture()
        repaired=repair_scalar_reads(original,candidate,ctx,[diagnostic],self.cfg)
        self.assertIsNotNone(repaired)
        self.assertTrue(_only_instrumentation_added(original,repaired))
        self.assertLess(repaired.index('drace_read(&scale'),repaired.index('out[t] ='))
        self.assertIn('out[t] = //phase id:1\nscale + 1;',repaired)

    def test_wrong_phase_local_shadow_and_conditional_reads_are_not_guessed(self):
        original,candidate,ctx,diagnostic=self.read_fixture()
        wrong=diagnostic.replace(', 1,',', 9,')
        self.assertIsNone(repair_scalar_reads(original,candidate,ctx,[wrong],self.cfg))
        self.assertIsNone(repair_scalar_reads(original,candidate,ctx,[diagnostic,wrong],self.cfg))
        for kwargs in [dict(shadow=True),dict(expression='t ? scale : 0')]:
            original,candidate,ctx,diagnostic=self.read_fixture(**kwargs)
            self.assertIsNone(repair_scalar_reads(original,candidate,ctx,[diagnostic],self.cfg))

    def test_added_program_changes_and_side_effecting_addresses_are_rejected(self):
        original,candidate,ctx,diagnostic=self.read_fixture()
        self.assertIsNone(repair_scalar_reads(original,candidate.replace('return 0;','scale++; return 0;'),
                                               ctx,[diagnostic],self.cfg))
        self.assertIsNone(repair_scalar_reads(original,candidate,ctx,
                                               [diagnostic.replace('&scale','&scale++')],self.cfg))

    def test_adapter_uses_proven_repair_without_calling_model(self):
        original,candidate,ctx,diagnostic=self.read_fixture()
        agent=RepairAdapter(self.cfg,llm_responder=lambda _:self.fail('Unnecessary model call'))
        result=agent.repair(original,candidate,ctx,RepairTriggerReason.VALIDATION_ERROR,[diagnostic])
        self.assertIn('drace_read(&scale',result.repaired_source)

    def test_v1_configuration_keeps_both_new_features_disabled(self):
        cfg=load_config(config_path='config/experiments/compatibility_recovery.yaml')
        self.assertFalse(cfg.source_context.compiler_private_scopes)
        self.assertFalse(cfg.source_context.deterministic_read_repairs)
        source,ctx=self.private_fixture()
        with patch('phasec.extensions.compiler_evidence.refine_firstprivate_context') as proof, \
             patch('phasec.agents.context_agent.ProgramContextAgent.analyze',return_value=ctx):
            self.assertIs(ContextAdapter(cfg).analyze(source),ctx)
            proof.assert_not_called()


if __name__=='__main__':
    unittest.main()

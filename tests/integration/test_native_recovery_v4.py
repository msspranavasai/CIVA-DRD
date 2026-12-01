"""Native compatibility proofs and task ordering must not hide real races."""
import hashlib
import json
import random
import sys
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from unittest.mock import patch

from phasec.config import PROJECT_ROOT, load_config
from phasec.extensions.aio_events import aio_request_events
from phasec.extensions.batch_events import batch_adjacent_events
from phasec.extensions.native_execution import execute_native
from phasec.extensions.native_v4 import (aio_signal_eligible, lower_leaf_transparent,
                                         native_compatibility, native_runtime_config)
from phasec.models.schemas import ProgramContextReport
from phasec.process import ProcessOutput, run_bounded
from phasec.tools.compiler import compile_instrumented_source
from phasec.tools.detector_parser import parse_detector_execution


class NativeRecoveryV4Tests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.cfg = native_runtime_config(load_config(config_path='config/experiments/native_recovery_v4.yaml'))
        cls.cfg.detector.execution_timeout_sec = 3
        cls.cfg.detector.runs_per_attempt = 1

    def native(self, source, args=None):
        with tempfile.TemporaryDirectory() as tmp:
            with native_compatibility(self.cfg):
                from phasec.orchestration import controller
                compiled = controller.compile_instrumented_source(source, Path(tmp)/'program', self.cfg)
                self.assertTrue(compiled.succeeded, compiled.stderr)
                executed = execute_native(compiled.binary_path, self.cfg, program_args=args, source_code=source)
            return executed

    def test_leaf_lowering_keeps_lines_and_rejects_nested_or_opaque_tasks(self):
        prefix = '#include <omp.h>\nint main(){int x=0;\n'
        task = '#pragma omp task transparent(omp_impex)\n{\n#pragma omp atomic\n++x;\n}\n'
        source = prefix+task+'return 0;}\n'
        lowered, notes = lower_leaf_transparent(source)
        self.assertEqual(len(notes), 1)
        self.assertEqual(source.count('\n'), lowered.count('\n'))
        self.assertNotIn('transparent', lowered)
        for replacement in ['f();', '#pragma omp task\n{++x;}', 'MACRO(x);',
                            'drace_read(&x,spawn(),1,10);\n++x;']:
            with self.subTest(body=replacement), self.assertRaises(ValueError):
                lower_leaf_transparent(source.replace('++x;', replacement))
        for argument in ['mode', 'next()', 'omp_impex + 1']:
            with self.subTest(argument=argument), self.assertRaises(ValueError):
                lower_leaf_transparent(source.replace('omp_impex', argument))
        with self.assertRaises(ValueError):
            lower_leaf_transparent('#define x hidden()\n'+source)

    def test_event_batching_preserves_the_trace_and_independent_scalar_computation(self):
        source = '''#include <stdio.h>
#include <omp.h>
int cells[2];
void drace_read(void *a,int t,int p,int n){printf("R%d:%d:%d;",a==&cells[0]?0:1,p,n);}
void drace_write(void *a,int t,int p,int n){printf("W%d:%d:%d;",a==&cells[0]?0:1,p,n);}
void civa_batch_events(const civa_memory_event *events,int count){
 for(int i=0;i<count;i++){
  if(events[i].write)drace_write(events[i].address,0,events[i].phase,events[i].line);
  else drace_read(events[i].address,0,events[i].phase,events[i].line);
 }
}
int main(){int i=0,t;
drace_read(&cells[i],omp_get_thread_num(),1,10);
t = cells[i] + 2;
drace_write(&cells[1],omp_get_thread_num(),1,20);
cells[1] = t;
printf("VAL=%d",cells[1]);return 0;}
'''
        transformed, notes = batch_adjacent_events(source)
        self.assertEqual(sum(n['events'] for n in notes),2)
        self.assertEqual(source.count('\n'),transformed.count('\n'))
        config = self.cfg.model_copy(deep=True)
        config.compiler.extra_cflags += ['-include',str(PROJECT_ROOT/'runtime/compat/drace_batch.h')]
        with tempfile.TemporaryDirectory() as tmp:
            outputs=[]
            for i,code in enumerate([source,transformed]):
                compiled=compile_instrumented_source(code,Path(tmp)/str(i),config)
                self.assertTrue(compiled.succeeded,compiled.stderr)
                result=execute_native(compiled.binary_path,config)
                self.assertEqual(result.runs[0].return_code,0)
                outputs.append(result.runs[0].stdout)
            self.assertEqual(outputs[0],outputs[1])
            self.assertEqual(outputs[0],'R0:1:10;W1:1:20;VAL=2')

    def test_batching_respects_address_dependencies_and_control_boundaries(self):
        first='drace_read(&a[i],omp_get_thread_num(),1,10);\n'
        last='drace_write(&b[i],omp_get_thread_num(),1,20);\n'
        for between in ['i = 1;\n','t = opaque();\n','t = x / y;\n',
                        '#pragma omp taskwait\n','}\n{\n']:
            source=first+between+last
            with self.subTest(between=between):self.assertEqual(batch_adjacent_events(source)[0],source)
        conditional='if (flag)\n'+first+last
        self.assertEqual(batch_adjacent_events(conditional)[0],conditional)
        for bad in ['&a[i++]','&a[__LINE__]','&opaque()']:
            source=first.replace('&a[i]',bad)+last
            with self.subTest(address=bad):self.assertEqual(batch_adjacent_events(source)[0],source)
        macro='#define ACTION opaque()\n'+first+'t = ACTION;\n'+last
        self.assertEqual(batch_adjacent_events(macro)[0],macro)
        self.assertEqual(batch_adjacent_events(first+last,'minimal.cpp')[0],first+last)

    def test_batched_read_modify_write_still_detects_races_and_respects_critical_sections(self):
        source='''#include <omp.h>
#include "drace_c.h"
int x;
int main(){
#pragma omp parallel num_threads(2) shared(x)
{
CRITICAL
{
int t;
drace_read(&x,omp_get_thread_num(),1,10);
t = x + 1;
drace_write(&x,omp_get_thread_num(),1,20);
x = t;
}
}
return 0;}
'''
        for directive,expected in [('', 'RACE'),('#pragma omp critical','NO_RACE')]:
            code=source.replace('CRITICAL',directive)
            self.assertTrue(batch_adjacent_events(code)[1])
            with self.subTest(directive=directive):
                self.assertEqual(parse_detector_execution(self.native(code),self.cfg).verdict.value,expected)

    def test_transparent_benchmark_builds_and_passes_without_modifying_original_pragmas(self):
        path = PROJECT_ROOT/'programs/drd_programs/P310.c'
        original = path.read_bytes()
        source = original.decode()
        executed = self.native(source)
        self.assertEqual([r.return_code for r in executed.runs], [0])
        self.assertIn('Test passed', executed.runs[0].stdout)
        self.assertEqual(path.read_bytes(), original)
        self.assertEqual(len(lower_leaf_transparent(source)[1]), 5)

    def test_phase_a_uses_compatibility_and_restores_original_transparent_clauses(self):
        from phasec.integrations.phase_b import prepare_phase_b_input
        config = self.cfg.model_copy(deep=True)
        config.phase_b.clean_comments = False
        config.phase_b.format_with_braces = False
        source = (PROJECT_ROOT/'programs/drd_programs/P310.c').read_text()
        with native_compatibility(config):
            result = prepare_phase_b_input(source,config,source_path=PROJECT_ROOT/'programs/drd_programs/P310.c')
        self.assertEqual(result.phase_a_status, 'OK', result.phase_a_trace_log)
        self.assertEqual(result.cleaned_source.count('transparent'), source.count('transparent'))
        self.assertIn('shared(x) transparent\n', result.cleaned_source)

    def test_parallel_end_joins_completed_descendants_that_parent_did_not_wait_for(self):
        source = '''#include <omp.h>
#include "drace_c.h"
int x;
int main(){
#pragma omp parallel num_threads(2)
#pragma omp single
{
#pragma omp task
{
#pragma omp task
{drace_write(&x,omp_get_thread_num(),1,10);x=1;}
}
}
drace_read(&x,omp_get_thread_num(),1,20);
return x!=1;}
'''
        result = self.native(source)
        self.assertEqual(parse_detector_execution(result, self.cfg).verdict.value, 'NO_RACE')
        self.assertEqual(result.runs[0].return_code, 0)

    def test_sibling_tasks_remain_unordered(self):
        source = '''#include <omp.h>
#include "drace_c.h"
int x;
int main(){
#pragma omp parallel num_threads(2)
#pragma omp single
{
#pragma omp task
{drace_write(&x,omp_get_thread_num(),1,10);x=1;}
#pragma omp task
{drace_write(&x,omp_get_thread_num(),1,20);x=2;}
}
return 0;}
'''
        self.assertEqual(parse_detector_execution(self.native(source), self.cfg).verdict.value, 'RACE')

    def test_reads_and_changed_locksets_cannot_erase_prior_unprotected_writes(self):
        for later in ['drace_read(&x,0,1,11);',
                      'Drace::on_lock((void*)1234);drace_write(&x,0,1,11);Drace::on_unlock((void*)1234);']:
            source = '''#include <pthread.h>
#include <unistd.h>
#include <vector>
#include "RUNTIME_HEADER"
#include "drace_c.h"
int x;
void *a(void *arg){drace_write(&x,0,1,10);LATER return 0;}
// Set lockset metadata directly: this tests dominance without introducing the
// acquire/release HB that real mutex wrappers correctly add.
void *b(void *arg){usleep(20000);Drace::on_lock((void*)1234);drace_read(&x,1,1,20);Drace::on_unlock((void*)1234);return 0;}
int main(){pthread_t a_id,b_id;pthread_create(&a_id,0,a,0);pthread_create(&b_id,0,b,0);
pthread_join(a_id,0);pthread_join(b_id,0);return 0;}
'''.replace('LATER', later).replace('RUNTIME_HEADER', str(Path(self.cfg.compiler.drace_lib_path).parent/'drace.hpp'))
            with self.subTest(later=later):
                self.assertEqual(parse_detector_execution(self.native(source), self.cfg).verdict.value, 'RACE')

    def test_compact_records_preserve_exact_addresses_eviction_and_stack_forgetting(self):
        # Include the generated runtime header to inspect representation changes
        # independently of the detection tests above.
        header = Path(self.cfg.compiler.drace_lib_path).parent/'drace.hpp'
        source = '''#include <vector>
#include "HEADER"
#include <cassert>
int main(){
Drace::lock();
alignas(8) char bytes[24];
accessRecord a,b,c;a.pid=b.pid=c.pid=7;
for(int i=0;i<64;i++)a.push_back({i,1,0,true,i});
a.erase(a.begin()); assert(a.size()==63 && a.begin()->ctx==1);
a.erase(a.begin()+1,a.end()); assert(a.size()==1 && a.begin()->ctx==1);
b.push_back({100,1,0,true,100});c.push_back({101,1,0,true,101});
drace_v4_assign(bytes,a);drace_v4_assign(bytes+4,b);drace_v4_assign(bytes+8,c);
assert(drace_v4_state(bytes)->begin()->ctx==1 && drace_v4_state(bytes+4)->begin()->ctx==100);
drace_v4_forget(bytes);assert(!drace_v4_state(bytes) && drace_v4_state(bytes+4)->size()==1 && drace_v4_state(bytes+8)->size()==1);
assert(drace_v4_record(bytes,9)->pid==9);
// Equal histories may share a node, but modifying one address must not mutate
// the other address's history. Released IDs and transition caches cannot alias.
drace_v4_assign(bytes,b);drace_v4_assign(bytes+8,b);
assert(drace_v4_slot(bytes).order==drace_v4_slot(bytes+8).order && drace_v4_slot(bytes).locations==drace_v4_slot(bytes+8).locations);
drace_v4_assign(bytes,c);
assert(drace_v4_state(bytes)->begin()->ctx==101 && drace_v4_state(bytes+8)->begin()->ctx==100);
accessRecord different_line;different_line.pid=7;different_line.push_back({100,1,0,true,200});
drace_v4_assign(bytes,different_line);
assert(drace_v4_slot(bytes).order==drace_v4_slot(bytes+8).order);
assert(drace_v4_slot(bytes).locations!=drace_v4_slot(bytes+8).locations);
assert(drace_v4_state(bytes)->begin()->line==200 && drace_v4_state(bytes+8)->begin()->line==100);
for(int i=0;i<10000;i++){
 accessRecord changing;changing.pid=7;changing.push_back({200,1,0,true,i});
 drace_v4_assign(bytes,changing);drace_v4_forget(bytes);
 assert(drace_v4_state(bytes+8)->begin()->line==100);
}
assert(drace_v4_nodes->size()<256); // obsolete snapshots are reclaimed
Drace::unlock();return 0;}
'''.replace('HEADER', str(header))
        result = self.native(source)
        self.assertEqual(result.runs[0].return_code, 0)

    def test_shared_ordering_states_keep_the_correct_per_address_race_location(self):
        source = '''#include <pthread.h>
#include <unistd.h>
#include "drace_c.h"
long cells[2];
void *a(void *arg){drace_write(&cells[0],0,1,10);drace_write(&cells[1],0,1,20);return 0;}
void *b(void *arg){usleep(20000);drace_read(&cells[0],1,1,30);return 0;}
int main(){pthread_t a_id,b_id;pthread_create(&a_id,0,a,0);pthread_create(&b_id,0,b,0);
pthread_join(a_id,0);pthread_join(b_id,0);return 0;}
'''
        result = self.native(source)
        detector = parse_detector_execution(result,self.cfg)
        self.assertEqual(detector.verdict.value,'RACE')
        self.assertEqual({detector.races_detected[0].line1,detector.races_detected[0].line2},{10,30})

    def test_transition_cache_reclaims_histories_without_reusing_live_location_ids(self):
        header = Path(self.cfg.compiler.drace_lib_path).parent/'drace.hpp'
        source = '''#include <vector>
#include <cassert>
#include "HEADER"
#include "drace_c.h"
int main(){
 long cells[256];
 for(int i=0;i<100000;i++)drace_write(&cells[i%256],0,1,1000+i);
 Drace::lock();
 for(int j=0;j<256;j++){
  int last=99999-((99999-j)%256);
  const auto *record=drace_v4_state(&cells[j]);
  assert(record && record->size()==1 && record->begin()->line==1000+last);
 }
 assert(drace_v4_nodes->size()<1500);
 Drace::unlock();return 0;}
'''.replace('HEADER',str(header))
        result = self.native(source)
        self.assertEqual(result.runs[0].return_code,0)

    def test_interned_transitions_match_an_independent_vector_clock_oracle(self):
        header = Path(self.cfg.compiler.drace_lib_path).parent/'drace.hpp'
        source = '''#include <fstream>
#include "HEADER"
#include "drace_c.h"
long cells[16];
int main(int argc,char **argv){
 Drace::lock();DraceCtx *contexts[3];
 for(int i=0;i<3;i++)contexts[i]=drace_new_ctx(nullptr);
 Drace::unlock();
 std::ifstream input(argv[1]);char op;int c,a,p,l,n;
 while(input>>op>>c>>a>>p>>l>>n){
  if(op=='J'){contexts[c]->join(contexts[a]);if(p)contexts[c]->tick();continue;}
  drace_cur=contexts[c];
  if(l)Drace::on_lock((void*)1234);
  if(op=='W')drace_write(&cells[a],c,p,n);else drace_read(&cells[a],c,p,n);
  if(l)Drace::on_unlock((void*)1234);
 }
 return 0;}
'''.replace('HEADER',str(header))
        with tempfile.TemporaryDirectory() as tmp:
            binary = Path(tmp)/'oracle'
            compiled = compile_instrumented_source(source,binary,self.cfg)
            self.assertTrue(compiled.succeeded,compiled.stderr)
            for seed in range(4):
                rng = random.Random(seed)
                operations = []
                for i in range(12000):
                    c = i%2
                    # Some joins deliberately do not tick: ordering knowledge
                    # can grow within an epoch, which the transition cache must
                    # handle conservatively.
                    operations.append(('J',c,1-c,i%3!=0,0,0))
                    operations.append((rng.choice(['R','W']),c,rng.randrange(16),
                                       1+i//4000,rng.randrange(2),1000+i))
                if seed%2:
                    # An independent context after an ordered prefix must still
                    # observe a race with the most recent write to this cell.
                    operations += [('W',0,0,3,0,20000),('R',2,0,3,0,20001)]
                clocks = [{i:1} for i in range(3)]
                records = {}
                expected = 'NO_RACE'
                for op,c,a,phase,held,line in operations:
                    if op=='J':
                        for owner,clock in clocks[a].items():
                            clocks[c][owner]=max(clocks[c].get(owner,0),clock)
                        if phase:clocks[c][c]+=1
                        continue
                    old_phase, events = records.get(a,(phase,[]))
                    if old_phase != phase:events=[]
                    write=op=='W'
                    if any((e['write'] or write) and clocks[c].get(e['ctx'],0)<e['clock']
                           and not(e['held'] and held) for e in events):
                        expected='RACE';break
                    existing=next((e for e in events if e['ctx']==c and e['write']==write),None)
                    if existing:
                        existing.update(clock=clocks[c][c],held=existing['held'] & held)
                    else:events.append(dict(ctx=c,clock=clocks[c][c],held=held,write=write))
                    records[a]=(phase,events)
                data = Path(tmp)/f'trace{seed}.txt'
                data.write_text(''.join(' '.join(map(lambda x:str(int(x)) if isinstance(x,bool) else str(x),row))+'\n' for row in operations))
                executed = execute_native(binary,self.cfg,program_args=[str(data)])
                with self.subTest(seed=seed):
                    self.assertEqual(parse_detector_execution(executed,self.cfg).verdict.value,expected)

    @unittest.skipUnless(sys.platform == 'darwin', 'Darwin AIO scope evidence')
    def test_fresh_agent_path_adds_the_same_compiler_proven_aio_event(self):
        from phasec.extensions.controller import ContextAdapter, InstrumentationAdapter
        source = (PROJECT_ROOT/'programs/drd_programs/P55.c').read_text()
        empty = ProgramContextReport(program_id='aio',concurrency_model='openmp')
        with patch('phasec.agents.context_agent.ProgramContextAgent.analyze',return_value=empty):
            context = ContextAdapter(self.cfg).analyze(source,'aio')
        self.assertEqual(len(context.candidate_accesses),1)
        agent = InstrumentationAdapter(self.cfg,llm_responder=lambda _: '#include "drace_c.h"\n'+source)
        output = agent.instrument(source,context)
        self.assertIn('drace_write(&cb.aio_sigevent.sigev_value.sival_ptr',output.instrumented_source)

    def test_ordinary_taskwait_does_not_order_unfinished_grandchildren(self):
        source = '''#include <omp.h>
#include <unistd.h>
#include "drace_c.h"
int x;
int main(){
#pragma omp parallel num_threads(2)
#pragma omp single
{
#pragma omp task
{
#pragma omp task
{usleep(20000);drace_write(&x,omp_get_thread_num(),1,10);x=1;}
}
#pragma omp taskwait
drace_read(&x,omp_get_thread_num(),1,20);
}
return 0;}
'''
        self.assertEqual(parse_detector_execution(self.native(source), self.cfg).verdict.value, 'RACE')

    @unittest.skipUnless(sys.platform == 'darwin', 'Darwin AIO signal metadata')
    def test_aio_metadata_restores_real_completion_and_original_payload(self):
        source = (PROJECT_ROOT/'programs/drd_programs/P55.c').read_text()
        context = ProgramContextReport(program_id='aio', concurrency_model='openmp')
        instrumented, context, notes = aio_request_events(source, '#include "drace_c.h"\n'+source,
                                                         context, self.cfg)
        self.assertEqual(len(context.candidate_accesses), 1)
        self.assertEqual(len(notes), 1)
        self.assertIn('drace_write(&cb.aio_sigevent.sigev_value.sival_ptr', instrumented)
        result = self.native(instrumented)
        self.assertEqual(parse_detector_execution(result, self.cfg).verdict.value, 'NO_RACE')
        self.assertIn('I/O completion signal received', result.runs[0].stdout)
        self.assertEqual(result.runs[0].return_code, 0)

    @unittest.skipUnless(sys.platform == 'darwin', 'Darwin AIO signal metadata')
    def test_aio_requires_single_submission_and_compiler_proven_store(self):
        source = (PROJECT_ROOT/'programs/drd_programs/P55.c').read_text()
        self.assertTrue(aio_signal_eligible(source))
        self.assertFalse(aio_signal_eligible(source.replace('aio_write(&cb);', 'aio_write(&cb);aio_write(&cb);')))
        self.assertFalse(aio_signal_eligible(source.replace('aio_write(&cb);', 'raise(SIGUSR1);aio_write(&cb);')))
        context = ProgramContextReport(program_id='aio', concurrency_model='openmp')
        with patch('phasec.extensions.aio_events.function_ast', return_value=None), self.assertRaises(ValueError):
            aio_request_events(source, '#include "drace_c.h"\n'+source, context, self.cfg)

    @unittest.skipUnless(sys.platform == 'darwin', 'Darwin AIO signal metadata')
    def test_failed_aio_submission_does_not_manufacture_completion(self):
        source = (PROJECT_ROOT/'programs/drd_programs/P55.c').read_text()
        source = source.replace('int fd = open("async_data", O_CREAT | O_RDWR | O_TRUNC, 0664);', 'int fd = -1;')
        result = self.native(source)
        self.assertEqual(parse_detector_execution(result,self.cfg).verdict.value, 'TIMEOUT')

    def test_original_runtime_and_old_profiles_remain_unchanged(self):
        v3 = load_config(config_path='config/experiments/checkpoint_recovery_v3.yaml')
        self.assertIs(native_runtime_config(v3), v3)
        self.assertFalse(v3.source_context.native_compatibility)
        self.assertFalse(v3.source_context.task_barrier_joins)
        self.assertFalse(v3.source_context.explore_cli_branches)
        from phasec.orchestration import controller
        original = controller.compile_instrumented_source
        with native_compatibility(v3) as journal:
            self.assertIs(controller.compile_instrumented_source, original)
            self.assertEqual(journal, [])
        fixture = json.loads((PROJECT_ROOT/'tests/fixtures/native_teardown_v1.json').read_text())
        for name, data in fixture['files'].items():
            self.assertEqual(hashlib.sha256((PROJECT_ROOT/name).read_bytes()).hexdigest(), data['sha256'])
        self.assertNotEqual(self.cfg.compiler.drace_lib_path, v3.compiler.drace_lib_path)

    def test_parallel_first_builds_install_a_usable_runtime(self):
        with tempfile.TemporaryDirectory() as tmp:
            config = self.cfg.model_copy(deep=True)
            config.storage.runs_root_dir = tmp
            with ThreadPoolExecutor(max_workers=4) as pool:
                built = list(pool.map(native_runtime_config, [config] * 4))
            libraries = {item.compiler.drace_lib_path for item in built}
            self.assertEqual(len(libraries), 1)
            source = '''#include <omp.h>
#include "drace_c.h"
int main(){int x=0;
#pragma omp parallel num_threads(2) shared(x)
{
drace_write(&x,omp_get_thread_num(),1,17);
x++;
}
return 0;}
'''
            compiled = compile_instrumented_source(source, Path(tmp)/'program', built[0])
            self.assertTrue(compiled.succeeded, compiled.stderr)
            result = execute_native(compiled.binary_path, built[0], source_code=source)
            self.assertEqual(parse_detector_execution(result, built[0]).verdict.value, 'RACE')

    def test_explicit_inputs_are_preserved_and_expanded_inputs_are_recorded(self):
        source = 'calculate_macro_xs n_nuclides run_event_based_simulation HISTORY_BASED strcmp(sim_type, "event")'
        calls = []
        def run(command, **kwargs):
            calls.append(command[1:])
            return ProcessOutput(0, '', '')
        with patch('phasec.extensions.native_execution.run_bounded', side_effect=run):
            result = execute_native('/bin/true', self.cfg, source_code=source, program_args=['custom'])
            self.assertEqual(calls, [['custom']])
            calls.clear()
            result = execute_native('/bin/true', self.cfg, source_code=source)
            self.assertEqual(len(calls), 2)
            self.assertEqual(result.runs[0].program_args, calls[0])
            self.assertEqual(result.runs[1].program_args, ['-m','event','-s','small','-l','4000','-t','4'])

    def test_timeouts_and_output_limits_cannot_become_no_race(self):
        for output in [ProcessOutput(-9, '', '', timed_out=True),
                       ProcessOutput(-9, 'x'*100, '', output_limited=True)]:
            with self.subTest(output=output), patch('phasec.extensions.native_execution.run_bounded', return_value=output):
                result = execute_native('/bin/true', self.cfg)
                self.assertFalse(parse_detector_execution(result, self.cfg).verdict.is_conclusive)

    def test_creator_delay_explores_interleavings_without_joining_the_unjoined_worker(self):
        source = (PROJECT_ROOT/'tests/fixtures/native_teardown/P293.c').read_text()
        source = source.replace('int main() {',
            'int main() { setenv("CIVA_EXPLORE_PTHREAD_SCHEDULE","1",1);')
        self.assertEqual(parse_detector_execution(self.native(source),self.cfg).verdict.value,'RACE')
        joined = source.replace('pthread_join(id1, NULL);',
                                'pthread_join(id1, NULL); pthread_join(id2, NULL);')
        self.assertEqual(parse_detector_execution(self.native(joined),self.cfg).verdict.value,'NO_RACE')

    def test_second_pthread_sample_records_schedule_exploration_without_changing_inputs(self):
        environments = []
        def run(command, **kwargs):
            environments.append(dict(kwargs['env']))
            return ProcessOutput(0,'','')
        config = self.cfg.model_copy(deep=True)
        config.detector.runs_per_attempt = 2
        journal = []
        with patch('phasec.extensions.native_execution.run_bounded',side_effect=run):
            result = execute_native('/bin/true',config,source_code='pthread_create(',journal=journal)
        self.assertEqual([r.program_args for r in result.runs],[[],[]])
        self.assertNotIn('CIVA_EXPLORE_PTHREAD_SCHEDULE',environments[0])
        self.assertEqual(environments[1]['CIVA_EXPLORE_PTHREAD_SCHEDULE'],'1')
        self.assertEqual([e['variant'] for e in journal if e['kind']=='pthread_schedule'],
                         ['creator_delay_after_create'])


if __name__ == '__main__':
    unittest.main()

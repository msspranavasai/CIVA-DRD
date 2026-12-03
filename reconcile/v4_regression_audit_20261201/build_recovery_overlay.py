import collections,csv,hashlib,json
from pathlib import Path
root=Path.cwd();out=root/'reconcile/v4_regression_audit_20261201'
base_name='drd_434_v4_w8_no_P138_20261201'
replays=['drd_120_baseline_compat_v2_verified_20261201']
def read_results(name):
 return {r['program_id']:r for s in (root/'runs'/name/'results.jsonl').read_text().splitlines() if s.strip() for r in [json.loads(s)]}
def table(name):
 with (root/'runs'/name/'summary_table.csv').open(newline='') as stream:return {r['ID']:r for r in csv.DictReader(stream)}
original=read_results(base_name);merged=dict(original);rows=table(base_name)
failed={pid for pid,r in original.items() if r['final_verdict'] not in {'RACE','NO_RACE'}}
assert len(original)==434 and len(failed)==120 and 'P138' not in original
sources={pid:base_name for pid in original};proofs={};configs=[]
reference_runtime=json.loads((root/'tests/fixtures/native_teardown_v1.json').read_text())['files']['runtime/drace/build/libdrace.so']['sha256']
for name in replays:
 config=json.loads((root/'runs'/name/'config_snapshot.json').read_text());configs.append(config)
 assert config['pipeline_revision']=='baseline-compat-replay-v2'
 assert not any(config['source_context'][k] for k in ['task_barrier_joins','intern_shadow_states','batch_memory_events'])
 data=read_results(name);csv_rows=table(name)
 for pid,result in data.items():
  if pid not in failed or result['final_verdict'] not in {'RACE','NO_RACE'} or sources[pid]!=base_name:continue
  assert all(result[k] for k in ['compile_succeeded','validation_passed','runtime_succeeded']),pid
  artifact=root/'runs'/name/'artifacts'/pid
  journal=json.loads((artifact/'native_compatibility.json').read_text())
  runtime=next(event for event in journal if event['kind']=='native_runtime')
  assert runtime['sha256']==reference_runtime and not runtime['experimental'],pid
  executions=[run for attempt in result['attempts'] for run in (attempt.get('execution_result') or {}).get('runs',[])]
  assert executions and not any(run['timed_out'] or run['crashed'] or run['output_limited'] for run in executions),pid
  # Normal exit statuses can be nonzero by benchmark design (P412 returns a pointer).
  # Preserve actual statuses and reject crashes/timeouts above; never rewrite the program.
  old_work=json.loads((root/'runs'/base_name/'artifacts'/pid/'workload.json').read_text())
  work=json.loads((artifact/'workload.json').read_text())
  assert old_work['program_args']==work['program_args'] and old_work['profile']==work['profile'],pid
  merged[pid]=result;sources[pid]=name;rows[pid]=csv_rows[pid]
  proofs[pid]=dict(experiment=name,result_sha256=hashlib.sha256((artifact/'result.json').read_bytes()).hexdigest(),
     checkpoint=json.loads((root/'runs'/name/'checkpoints'/pid/'provenance.json').read_text()),
     native_exit_codes=[run['return_code'] for run in executions])
assert all(config==configs[0] for config in configs)
assert len(proofs)==120,(len(proofs),failed-set(proofs))
assert all(merged[pid]==r for pid,r in original.items() if pid not in failed)
counts=dict(collections.Counter(r['final_comparison']['classification'] for r in merged.values()))
fields=['ID','Result_Experiment','Original_Fresh_Verdict','Recovery_Applied',*[k for k in next(iter(rows.values())) if k!='ID']]
with (out/'recovered_434_summary_table.csv').open('w',newline='') as stream:
 writer=csv.DictWriter(stream,fieldnames=fields);writer.writeheader()
 for pid in sorted(merged,key=lambda p:int(p[1:])):
  writer.writerow(dict(rows[pid],Result_Experiment=sources[pid],Original_Fresh_Verdict=original[pid]['final_verdict'],Recovery_Applied=pid in failed))
summary=dict(scope='Recovery overlay, not a fresh 434-program evaluation.',original_experiment=base_name,
 original_results_sha256=hashlib.sha256((root/'runs'/base_name/'results.jsonl').read_bytes()).hexdigest(),
 original_inconclusive=120,recovered=120,remaining_inconclusive=0,original_conclusive_results_retained=314,
 counts=counts,accuracy=(counts.get('TP',0)+counts.get('TN',0))/434,
 native_runtime_sha256=reference_runtime,replay_experiments=replays,
 replay_profile='config/experiments/baseline_compat_replay.yaml',
 replay_profile_sha256=hashlib.sha256((root/'config/experiments/baseline_compat_replay.yaml').read_bytes()).hexdigest(),
 sources=sources,proofs=proofs,
 notes=['P138 excluded; benchmark inputs were not reduced.',
        'P21 executes the recorded additional event input first; positive race evidence permits early stopping.',
        'No LLM calls were used in selective recovery.',
        'All 314 originally conclusive records are retained unchanged.',
        'Three native samples per input scenario, with early stopping on a race; Pthreads samples explore ordinary, creator-delay and worker-delay schedules.',
        'False positives and false negatives remain; no superiority claim over Archer is established.',
        'Original experiment files and existing Git tags are unchanged.'])
(out/'RECOVERY_SUMMARY.json').write_text(json.dumps(summary,indent=2)+'\n')
print(json.dumps({key:summary[key] for key in ['scope','recovered','remaining_inconclusive','counts','accuracy']},indent=2))

"""Collect completed v4 verification runs without changing their artifacts."""
import csv
import hashlib
import json
from datetime import datetime, timezone
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
OUTPUT = Path(__file__).resolve().parent
EXPERIMENTS = {
    'P21': 'drd_native_v4_latest_three_verified',
    'P55': 'drd_native_v4_latest_three_verified',
    'P310': 'drd_native_v4_latest_three_verified',
}


def read(path):
    return json.loads((ROOT / path).read_text())


def sha(path):
    return hashlib.sha256((ROOT / path).read_bytes()).hexdigest()


def verify():
    snapshots = [read(Path('runs') / experiment / 'config_snapshot.json')
                 for experiment in set(EXPERIMENTS.values())]
    assert all(snapshot == snapshots[0] for snapshot in snapshots)
    identity = read('reconcile/baseline_restore_20261130/baseline_identity.json')
    changed = [name for name, digest in identity['program_sha256'].items()
               if sha(name) != digest]
    assert not changed, changed
    regression = read('reconcile/native_recovery_v4/working_regression.json')
    assert len(regression) == 24 and all(row['matches_previous'] for row in regression)
    records, table = [], []
    for pid, experiment in EXPERIMENTS.items():
        base = Path('runs') / experiment
        artifact = base / 'artifacts' / pid
        path = artifact / 'result.json'
        if not (ROOT / path).exists():
            print(pid, 'pending:', read(artifact / 'progress.json'))
            return False
        result = read(path)
        assert result['final_verdict'] in {'RACE', 'NO_RACE'}, (pid, result['final_verdict'])
        assert all(result[field] for field in ['compile_succeeded', 'validation_passed', 'runtime_succeeded'])
        executions = [run for attempt in result['attempts']
                      if attempt.get('execution_result')
                      for run in attempt['execution_result']['runs']]
        assert executions and not any(run['timed_out'] or run['crashed'] or run['output_limited']
                                      for run in executions)
        record = dict(program_id=pid, experiment_id=experiment, result_path=str(path),
                      verdict=result['final_verdict'], duration_sec=result['total_duration_sec'],
                      executions=[{key: run[key] for key in ['program_args', 'return_code', 'duration_sec']}
                                  for run in executions],
                      result_sha256=sha(path), workload=read(artifact / 'workload.json'),
                      compatibility_sha256=sha(artifact / 'native_compatibility.json'))
        records.append(record)
        with (ROOT / base / 'summary_table.csv').open(newline='') as stream:
            row = next(row for row in csv.DictReader(stream) if row['ID'] == pid)
        table.append(dict(Verification_Experiment=experiment, **row))
    report = dict(created_utc=datetime.now(timezone.utc).isoformat(),
                  scope='Three targeted inconclusives; P138 deferred at user request.',
                  profile='config/experiments/native_recovery_v4.yaml',
                  profile_sha256=sha('config/experiments/native_recovery_v4.yaml'),
                  unchanged_benchmark_and_key_hashes=len(identity['program_sha256']),
                  retained_regression_verdicts=len(regression),
                  full_suite=read('reconcile/native_recovery_v4/tests.json'),
                  focused_tests=dict(passed=51, native_v4=24, existing_recovery_and_compatibility=27),
                  excluded_programs=[dict(program_id='P138', status='deferred_by_user',
                      interrupted_experiment='drd_native_v4_fft_full_batched_verified',
                      recovered_verdict=None, original_input_size_preserved=33554432)],
                  notes=['P21 includes a separately recorded event-mode input; Archer comparisons require the same scenarios.',
                         'P138 was stopped at user request during sample two; it is not counted as recovered.',
                         'Historical diagnostic failures are preserved and excluded from this table.'],
                  results=records)
    (OUTPUT / 'VERIFICATION.json').write_text(json.dumps(report, indent=2) + '\n')
    with (OUTPUT / 'summary_table.csv').open('w', newline='') as stream:
        writer = csv.DictWriter(stream, fieldnames=list(table[0]))
        writer.writeheader()
        writer.writerows(table)
    print('Verified three conclusive cases and 24 retained regression verdicts; P138 excluded.')
    return True


if __name__ == '__main__':
    verify()

"""Offline suite and preservation checks for native-teardown-v1."""
import hashlib
import io
import json
import sys
import unittest
from contextlib import ExitStack
from pathlib import Path
from unittest.mock import patch

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT))


def main():
    stream=io.StringIO()
    with ExitStack() as stack:
        for name in ('context_agent','instrumentation_agent','review_agent','repair_agent'):
            stack.enter_context(patch('phasec.agents.'+name+'.run_adk_agent_sync',
                                       side_effect=RuntimeError('offline regression check')))
        result=unittest.TextTestRunner(stream=stream,verbosity=1).run(
            unittest.defaultTestLoader.discover(str(ROOT/'tests'),top_level_dir=str(ROOT)))
    known={'tests.integration.test_repair_and_isolation.TestRepairAndGroundTruthIsolation.'+name
           for name in ('test_compile_error_triggers_repair_agent_and_recovers',
                        'test_validation_error_triggers_repair_agent_and_recovers')}
    reference=json.loads((ROOT/'reconcile/baseline_restore_20261130/baseline_identity.json').read_text())
    changed_sources=[p for p,d in reference['program_sha256'].items()
                     if hashlib.sha256((ROOT/p).read_bytes()).hexdigest()!=d]
    historical=json.loads((ROOT/'reconcile/drd_all_435_failures/original_run_hashes.json').read_text())
    changed_results=[p for p,d in historical.items()
                     if hashlib.sha256((ROOT/'runs/drd_all_435'/p).read_bytes()).hexdigest()!=d]
    failures=[test.id() for test,_ in result.failures]
    report=dict(tests=result.testsRun,failures=failures,errors=[test.id() for test,_ in result.errors],
                additional_failures_vs_upstream=sorted(set(failures)-known),
                changed_benchmark_files=changed_sources,changed_historical_results=changed_results)
    (ROOT/'reconcile/native_fixes_verification.log').write_text(stream.getvalue())
    (ROOT/'reconcile/native_fixes_verification.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report,indent=2))
    return bool(report['additional_failures_vs_upstream'] or report['errors'] or changed_sources or changed_results)


if __name__=='__main__':
    raise SystemExit(main())

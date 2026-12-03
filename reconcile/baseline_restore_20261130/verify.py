"""Offline regression verification; guard main so spawned workers can import safely."""
import io,json,sys,unittest
from pathlib import Path
from contextlib import ExitStack
from unittest.mock import patch

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT))

def verify():
    output=io.StringIO()
    with ExitStack() as stack:
        for name in ('context_agent','instrumentation_agent','review_agent','repair_agent'):
            stack.enter_context(patch('phasec.agents.'+name+'.run_adk_agent_sync',side_effect=RuntimeError('offline baseline comparison')))
        result=unittest.TextTestRunner(stream=output,verbosity=1).run(unittest.defaultTestLoader.discover(str(ROOT/'tests'),top_level_dir=str(ROOT)))
    root=Path(__file__).parent
    (root/'verification_tests.log').write_text(output.getvalue())
    expected=['tests.integration.test_repair_and_isolation.TestRepairAndGroundTruthIsolation.test_compile_error_triggers_repair_agent_and_recovers','tests.integration.test_repair_and_isolation.TestRepairAndGroundTruthIsolation.test_validation_error_triggers_repair_agent_and_recovers']
    report=dict(tests=result.testsRun,failures=[test.id() for test,_ in result.failures],errors=[test.id() for test,_ in result.errors],clean_upstream_tests=28,clean_upstream_failures=expected,live_llm_accuracy_tested=False,full_435_suite_rerun=False)
    report['additional_failures_vs_upstream']=sorted(set(report['failures'])-set(expected))
    (root/'verification_tests.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report,indent=2))
    return bool(report['errors'] or report['additional_failures_vs_upstream'])

if __name__=='__main__':
    raise SystemExit(verify())

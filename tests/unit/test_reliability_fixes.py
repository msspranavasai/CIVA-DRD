"""Tests for the opt-in fixes in docs/RELIABILITY_FIXES.md (no LLM calls)."""
import os
import shutil
import subprocess
import tempfile
import time
import unittest
from pathlib import Path

from phasec.config import PROJECT_ROOT, load_config
from phasec.models.schemas import (MemoryAccessCandidate, PipelineConfig, ProgramContextReport,
                                   ProgramExperimentResult, RaceVerdict)


def _config(**fixes):
    cfg = load_config()
    for name, value in fixes.items():
        setattr(cfg.fixes, name, value)
    return cfg


def _context(model, *accesses):
    return ProgramContextReport(program_id="t", concurrency_model=model, candidate_accesses=[
        MemoryAccessCandidate(variable=v, expression=e, access_type=a, line_number=l, phase_id=p)
        for v, e, a, l, p in accesses])


MEMBER_PHASE_B = """class A {
public:
  static int counter;
};
int A::counter = 0;
A a;
int main() {
#pragma omp parallel
  {
    a.counter++; //phase id:0
  }
  return 0;
}
"""
MEMBER_INSTRUMENTED = MEMBER_PHASE_B.replace(
    "    a.counter++; //phase id:0",
    "    drace_read(&a.counter, omp_get_thread_num(), 0, 10);\n"
    "    drace_write(&a.counter, omp_get_thread_num(), 0, 10);\n"
    "    a.counter++; //phase id:0")


class DefaultsTests(unittest.TestCase):
    def test_every_fix_is_off_by_default(self):
        fixes = PipelineConfig().fixes.model_dump()
        self.assertTrue(all(v in (False, 0, 0.0) for v in fixes.values()), fixes)

    def test_experiment_profiles_load(self):
        for name in ("reliability_fixes.yaml", "reliability_fixes_methodology.yaml"):
            cfg = load_config(config_path=str(PROJECT_ROOT / "config/experiments" / name))
            self.assertTrue(cfg.fixes.member_access_coverage)
            self.assertTrue(cfg.fixes.worksharing_barrier_at_end)
        full = load_config(config_path=str(PROJECT_ROOT / "config/experiments/reliability_fixes_methodology.yaml"))
        base = load_config(config_path=str(PROJECT_ROOT / "config/experiments/reliability_fixes.yaml"))
        self.assertTrue(full.fixes.window_fallback and full.fixes.agent_failure_retries)
        self.assertFalse(base.fixes.window_fallback or base.fixes.agent_failure_retries)


class ValidatorFixTests(unittest.TestCase):
    def run_validation(self, cfg, phase_b, instrumented, context):
        from phasec.extensions.validator_fixes import validator_fixes
        from phasec.validation import run_pre_compile_validation
        with validator_fixes(cfg):
            return run_pre_compile_validation(phase_b, instrumented, context)

    def test_member_access_matches_bare_member_name(self):
        ctx = _context("openmp", ("counter", "counter", "write", 10, 0))
        before = self.run_validation(_config(), MEMBER_PHASE_B, MEMBER_INSTRUMENTED, ctx)
        after = self.run_validation(_config(member_access_coverage=True), MEMBER_PHASE_B, MEMBER_INSTRUMENTED, ctx)
        self.assertFalse(before.categories["instrumentation_coverage"].passed)
        self.assertTrue(after.categories["instrumentation_coverage"].passed, after.all_errors)

    def test_member_rule_does_not_accept_a_different_member(self):
        from phasec.extensions.validator_fixes import member_aware_is_covered
        from phasec.validation.access_match import is_covered
        covered = member_aware_is_covered(is_covered)
        self.assertTrue(covered("counter", ["a.counter"]))
        self.assertTrue(covered("x", ["s.inner.x"]))
        self.assertFalse(covered("counter", ["a.counters"]))
        self.assertFalse(covered("a.counter", ["b.counter"]))

    def test_phase_one_allowed_only_on_unannotated_openmp_lines(self):
        phase_b = ("int x;\nint main() {\n#pragma omp parallel\n  {\n    x = 1; //phase id:0\n  }\n"
                   "#pragma omp parallel\n  {\n    x = 2;\n  }\n  return 0;\n}\n")
        unannotated = phase_b.replace("    x = 2;\n", "    drace_write(&x, omp_get_thread_num(), 1, 9);\n    x = 2;\n")
        unannotated = unannotated.replace("    x = 1; //phase id:0\n",
                                          "    drace_write(&x, omp_get_thread_num(), 0, 5);\n    x = 1; //phase id:0\n")
        ctx = _context("openmp", ("x", "x", "write", 5, 0))
        cat = lambda r: r.categories["phase_id_preservation"]
        self.assertFalse(cat(self.run_validation(_config(), phase_b, unannotated, ctx)).passed)
        self.assertTrue(cat(self.run_validation(_config(unannotated_phase_one=True), phase_b, unannotated, ctx)).passed)
        annotated = unannotated.replace("(&x, omp_get_thread_num(), 0, 5)", "(&x, omp_get_thread_num(), 1, 5)")
        self.assertFalse(cat(self.run_validation(_config(unannotated_phase_one=True), phase_b, annotated, ctx)).passed)
        pth = _context("pthreads", ("x", "x", "write", 5, 0))
        self.assertFalse(cat(self.run_validation(_config(unannotated_phase_one=True), phase_b, unannotated, pth)).passed)

    def test_callid_feedback_names_the_wrong_argument(self):
        phase_b = ("int test_num = 1;\nint main() {\n#pragma omp parallel\n  {\n"
                   "    test_num += 1; //phase id:0\n  }\n  return 0;\n}\n")
        inst = phase_b.replace("    test_num += 1; //phase id:0\n",
                               "    drace_read(&test_num, omp_get_thread_num(), 0, 2);\n"
                               "    drace_write(&test_num, omp_get_thread_num(), 0, 3);\n"
                               "    test_num += 1; //phase id:0\n")
        ctx = _context("openmp", ("test_num", "test_num", "write", 5, 0))
        before = self.run_validation(_config(), phase_b, inst, ctx)
        after = self.run_validation(_config(callid_feedback=True), phase_b, inst, ctx)
        self.assertFalse(before.passed)
        self.assertFalse(after.passed)
        self.assertFalse(any("callID 2, 3" in e for e in before.all_errors))
        self.assertTrue(any("callID 2, 3" in e and "line 5" in e for e in after.all_errors), after.all_errors)


DRB013_SOURCE = "\n" * 67 + """#pragma omp parallel shared(b, error)
  {
#pragma omp for nowait
    for (i = 0; i < len; i++) {
      a[i] = b + a[i] * 5;
    }

#pragma omp single
    error = a[9] + 1;
  }

  printf("error = %d\\n", error);
  return 0;
}
"""
DRB013_TRACE = ("Thread 1: T1-WS70,T1-WE70,T1-WS75,T1-WE75,T1-IB75,\n"
                "Thread 0: T0-PS68,T0-WS70,T0-WE70,T0-WS75,T0-WE76,T0-IB75,T0-IB68,T0-PE68,\n")
FOR_BARRIER_SOURCE = "\n" * 9 + """#pragma omp parallel
  {
#pragma omp for
    for (i = 0; i < n; i++) {
      a[i] = i;
    }
    b = a[0];
  }
  return 0;
}
"""
FOR_BARRIER_TRACE = ("Thread 1: T1-WS12,T1-WE12,T1-IB12,\n"
                     "Thread 0: T0-PS10,T0-WS12,T0-WE12,T0-IB12,T0-IB10,T0-PE10,\n")  # as in DRB085


class BarrierPhaseTests(unittest.TestCase):
    def phases(self, source, trace, fixed):
        from phasec.extensions.barrier_phases import analyze_openmp
        from phasec.integrations.phase_b import PhaseAPriAnalyzer
        a = PhaseAPriAnalyzer(source, load_config())
        a.trace_log = trace
        a.fetch()
        spans = analyze_openmp(a) if fixed else a.analyze_openmp()
        return {line: pid for pid, ranges in spans.items() for s, e in ranges for line in range(s, e + 1)}

    def test_single_after_nowait_loop_shares_the_loop_phase(self):
        upstream = self.phases(DRB013_SOURCE, DRB013_TRACE, fixed=False)
        fixed = self.phases(DRB013_SOURCE, DRB013_TRACE, fixed=True)
        self.assertNotEqual(upstream[72], upstream[76])   # the DRB013 false negative
        self.assertEqual(fixed[72], fixed[76])

    def test_loop_barrier_separates_loop_body_from_following_code(self):
        upstream = self.phases(FOR_BARRIER_SOURCE, FOR_BARRIER_TRACE, fixed=False)
        fixed = self.phases(FOR_BARRIER_SOURCE, FOR_BARRIER_TRACE, fixed=True)
        self.assertEqual(upstream[14], upstream[16])      # body and post-barrier code compared
        self.assertNotEqual(fixed[14], fixed[16])

    def test_explicit_barrier_unchanged(self):
        source = "\n" * 9 + "#pragma omp parallel\n  {\n    a = 1;\n#pragma omp barrier\n    b = a;\n  }\n"
        trace = "Thread 0: T0-PS10,T0-EB13,T0-IB10,T0-PE10,\n"
        self.assertEqual(self.phases(source, trace, False), self.phases(source, trace, True))


class LocationMappingTests(unittest.TestCase):
    def test_split_literal_and_deduplicated_includes_map(self):
        from phasec.extensions.location_mapping import build_source_line_map_v2
        from phasec.source import build_source_line_map
        original = ('#include <stdio.h>\n#include <stdlib.h>\n#include <stdio.h>\nint x;\n'
                    'int main() {\n  printf("a long message that is split");\n  x = 1;\n}\n')
        prepared = ('#include <stdio.h>\n#include <stdlib.h>\nint x;\nint main() {\n'
                    '  printf("a long message "\n         "that is split");\n  x = 1;\n}\n')
        self.assertEqual(build_source_line_map(original, prepared)[1], "unavailable_tokens_changed")
        mapping, status = build_source_line_map_v2(original, prepared)
        self.assertEqual(status, "equivalent_tokens")
        self.assertEqual(mapping[7], [7])
        self.assertEqual(mapping[3], [4])
        self.assertEqual(mapping[6], [6])

    def test_other_token_changes_stay_unmapped(self):
        from phasec.extensions.location_mapping import build_source_line_map_v2
        self.assertEqual(build_source_line_map_v2("int x = 1;\n", "int x = 2;\n"), ({}, "unavailable_tokens_changed"))


class BudgetTests(unittest.TestCase):
    def test_minimum_request_time(self):
        from phasec.budget import llm_budget, llm_budget_options, llm_timeout
        with llm_budget(0.5):
            self.assertLessEqual(llm_timeout(100), 0.5)
        with llm_budget_options(min_request_sec=5), llm_budget(0.5):
            with self.assertRaisesRegex(TimeoutError, "minimum"):
                llm_timeout(100)

    def test_each_window_gets_its_own_time(self):
        from phasec.budget import llm_budget, llm_budget_options, llm_timeout, progress
        with llm_budget_options(per_window_sec=30), llm_budget(1):
            progress(window=1, windows=2)
            self.assertGreater(llm_timeout(100), 25)
        with llm_budget(1):
            progress(window=1, windows=2)
            self.assertLessEqual(llm_timeout(100), 1)


class AgentReliabilityTests(unittest.TestCase):
    def test_retry_and_error_text(self):
        from phasec.extensions.agent_reliability import AgentFailureLog, annotate_result, wrap_agent_call
        log, calls = AgentFailureLog(), []
        def flaky(x):
            calls.append(x)
            if len(calls) < 2:
                raise RuntimeError("provider 503")
            return "ok"
        self.assertEqual(wrap_agent_call(log, "instrumentation", flaky, 1)("p"), "ok")
        self.assertEqual(log.tags, ["agent_retry:instrumentation:1:RuntimeError"])
        never = wrap_agent_call(AgentFailureLog(), "context", lambda: (_ for _ in ()).throw(ValueError("bad")), 0)
        with self.assertRaises(ValueError):
            never()
        result = ProgramExperimentResult(experiment_id="e", program_id="P1", source_path="x.c", concurrency_model="openmp",
                                         evaluation_mode="blind_evaluation", model_name="m", prompt_version="v",
                                         first_attempt_verdict=RaceVerdict.AGENT_ERROR, final_verdict=RaceVerdict.AGENT_ERROR,
                                         total_attempts=1, total_duration_sec=1, timestamp_utc="t")
        log.errors.append(("instrumentation", "RuntimeError: provider 503"))
        annotate_result(result, log, _config(record_agent_errors=True))
        self.assertEqual(result.agent_error, "instrumentation agent: RuntimeError: provider 503")
        self.assertIn("agent_error:instrumentation", result.tags)

    def test_window_fallback_keeps_deterministic_window(self):
        from phasec.extensions.agent_reliability import window_fallback
        from phasec.extensions.agents import context_agent
        original = context_agent.request_json
        def failing(*args, **kwargs):
            raise TimeoutError("budget")
        notes = []
        context_agent.request_json = failing
        try:
            with window_fallback(_config(window_fallback=True), notes):
                report = context_agent.request_json(None, "p", None, "context-v2", lambda parsed: parsed)
            self.assertEqual(report, {"candidate_accesses": []})
            self.assertEqual(notes, ["window_fallback:TimeoutError"])
            with window_fallback(_config(), notes), self.assertRaises(TimeoutError):
                context_agent.request_json(None, "p", None, "context-v2", lambda parsed: parsed)
        finally:
            context_agent.request_json = original


class ManifestAliasTests(unittest.TestCase):
    def test_race_lines_column_is_read(self):
        from phasec.extensions.manifest_aliases import load_manifest_from_csv
        with tempfile.TemporaryDirectory() as tmp:
            Path(tmp, "P4.c").write_text("int main(){return 0;}\n")
            Path(tmp, "key.csv").write_text("file,label,Model,race_lines\nP4.c,race,OpenMP,\"P4.c:41, P4.c:49\"\n")
            entry = load_manifest_from_csv(Path(tmp, "key.csv"), tmp, "all").programs[0]
        self.assertEqual(entry.expected_lines, [41, 49])


@unittest.skipUnless(shutil.which("cc"), "needs a C compiler")
class DarwinBarrierShimTests(unittest.TestCase):
    def test_shim_synchronizes_threads(self):
        program = r"""
#include <pthread.h>
#include <stdio.h>
pthread_barrier_t barrier; int arrived = 0, bad = 0; pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
void *work(void *arg) { for (int r = 0; r < 200; r++) { pthread_mutex_lock(&m); arrived++; pthread_mutex_unlock(&m);
  pthread_barrier_wait(&barrier); pthread_mutex_lock(&m); if (arrived < 4 * (r + 1)) bad = 1; pthread_mutex_unlock(&m);
  pthread_barrier_wait(&barrier); } return arg; }
int main(void) { pthread_t t[4]; pthread_barrier_init(&barrier, 0, 4);
  for (int i = 0; i < 4; i++) pthread_create(&t[i], 0, work, 0);
  for (int i = 0; i < 4; i++) pthread_join(t[i], 0);
  pthread_barrier_destroy(&barrier); printf("%d %d\n", arrived, bad); return bad; }
"""
        header = PROJECT_ROOT / "runtime/compat/pthread_barrier_darwin.h"
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp, "b.c")
            src.write_text(program)
            exe = Path(tmp, "b")
            subprocess.run(["cc", "-std=c99", "-D_POSIX_C_SOURCE=199506L", "-DCIVA_BARRIER_SHIM_TEST",
                            "-include", str(header), str(src), "-o", str(exe), "-lpthread"], check=True)
            out = subprocess.run([str(exe)], capture_output=True, text=True, timeout=30)
        self.assertEqual(out.returncode, 0)
        self.assertEqual(out.stdout.split(), ["800", "0"])


if __name__ == "__main__":
    unittest.main()

"""Unit tests for all static validation categories (API, Phase IDs, Semantics, Coverage)."""

import unittest

from phasec.tools.source_inspection import (
    deterministic_instrument_source,
    inspect_program_source,
)
from phasec.validation import (
    run_pre_compile_validation,
    validate_instrumentation_api,
    validate_instrumentation_coverage,
    validate_phase_id_preservation,
    validate_semantic_preservation,
)


class TestInstrumentationValidator(unittest.TestCase):
    def setUp(self) -> None:
        self.phase_b_omp = (
            "#include <omp.h>\n"
            "int shared_sum = 0;\n"
            "int main() {\n"
            "    #pragma omp parallel num_threads(4)\n"
            "    { //phase id:1\n"
            "        int t = omp_get_thread_num(); //phase id:1\n"
            "        int local = shared_sum; //phase id:1\n"
            "        shared_sum = local + t + 1; //phase id:1\n"
            "    } //phase id:1\n"
            "    return 0;\n"
            "}\n"
        )
        self.context = inspect_program_source(self.phase_b_omp, "omp_test")

    def test_valid_instrumentation_passes_all_categories(self) -> None:
        inst = deterministic_instrument_source(self.phase_b_omp, self.context)
        report = run_pre_compile_validation(self.phase_b_omp, inst, self.context)
        self.assertTrue(report.passed, f"Expected pass, got errors: {report.all_errors}")

    def test_missing_header_and_hallucinated_api_fail(self) -> None:
        bad_code = (
            "#include <omp.h>\n"
            "int shared_sum = 0;\n"
            "int main() {\n"
            "    drace_log_write(&shared_sum, 0, 1);\n"
            "    drace_read(123, 0, 1, 5);\n"
            "    return 0;\n"
            "}\n"
        )
        res = validate_instrumentation_api(bad_code)
        self.assertFalse(res.passed)
        joined = " ".join(res.errors)
        self.assertIn('Missing `#include "drace_c.h"`', joined)
        self.assertIn("drace_log_write", joined)
        self.assertIn("pointer/address", joined)

    def test_atomic_pragma_separation_fails(self) -> None:
        bad_atomic = (
            '#include <omp.h>\n'
            '#include "drace_c.h"\n'
            'int x = 0;\n'
            'int main() {\n'
            '    #pragma omp parallel\n'
            '    {\n'
            '        #pragma omp atomic\n'
            '        drace_atomic_write(&x, omp_get_thread_num(), 1, 8);\n'
            '        x++;\n'
            '    }\n'
            '    return 0;\n'
            '}\n'
        )
        res = validate_instrumentation_api(bad_atomic)
        self.assertFalse(res.passed)
        self.assertIn("immediately after `#pragma omp atomic`", " ".join(res.errors))

    def test_invented_phase_id_fails(self) -> None:
        inst = deterministic_instrument_source(self.phase_b_omp, self.context)
        corrupted = inst.replace(", 1, ", ", 99, ")
        res = validate_phase_id_preservation(self.phase_b_omp, corrupted, self.context)
        self.assertFalse(res.passed)
        self.assertIn("99", " ".join(res.errors))

    def test_semantic_deletion_of_pragma_or_statement_fails(self) -> None:
        inst = deterministic_instrument_source(self.phase_b_omp, self.context)
        no_pragma = inst.replace("#pragma omp parallel num_threads(4)", "")
        res = validate_semantic_preservation(self.phase_b_omp, no_pragma)
        self.assertFalse(res.passed)
        self.assertIn("OpenMP pragma mismatch", " ".join(res.errors))

    def test_missing_coverage_fails(self) -> None:
        uninstrumented = '#include "drace_c.h"\n' + self.phase_b_omp
        res = validate_instrumentation_coverage(uninstrumented, self.context)
        self.assertFalse(res.passed)
        self.assertIn("Zero `drace_*` memory event calls", " ".join(res.errors))


if __name__ == "__main__":
    unittest.main()


"""Unit tests for Phase B comment cleaning and phase-ID preservation."""

import unittest

from phasec.integrations.phase_b import (
    clean_comments_preserve_phase_ids,
    extract_line_phase_map,
    has_phase_id_annotations,
)


class TestPhaseBCleaning(unittest.TestCase):
    def test_preserves_phase_id_comments_and_strips_regular_comments(self) -> None:
        raw = (
            "#include <omp.h>\n"
            "/* Multi-line header comment\n"
            "   that should be removed */\n"
            "int shared_x = 0; // global comment\n"
            "int main() {\n"
            "    #pragma omp parallel num_threads(4)\n"
            "    { //phase id:1\n"
            "        // regular inline comment to remove\n"
            "        shared_x++; //phase id:1\n"
            "        #pragma omp barrier\n"
            "        int y = shared_x; //phase id:2\n"
            "    } //phase id:2\n"
            '    printf("url://not-a-comment /* still string */\\n");\n'
            "    return 0;\n"
            "}\n"
        )
        cleaned = clean_comments_preserve_phase_ids(raw)
        self.assertNotIn("Multi-line header comment", cleaned)
        self.assertNotIn("global comment", cleaned)
        self.assertNotIn("regular inline comment to remove", cleaned)
        self.assertIn("//phase id:1", cleaned)
        self.assertIn("//phase id:2", cleaned)
        self.assertIn("url://not-a-comment /* still string */", cleaned)
        self.assertTrue(has_phase_id_annotations(cleaned))

        phases, line_map = extract_line_phase_map(cleaned)
        self.assertEqual(phases, [1, 2])
        self.assertTrue(any(v == 1 for v in line_map.values()))
        self.assertTrue(any(v == 2 for v in line_map.values()))

    def test_persistent_event_loop_and_safe_async_client_aclose(self) -> None:
        from google.genai import client as genai_client
        from phasec.agents.base import _get_persistent_event_loop

        loop1 = _get_persistent_event_loop()
        loop2 = _get_persistent_event_loop()
        self.assertIs(loop1, loop2)
        self.assertFalse(loop1.is_closed())
        self.assertTrue(
            getattr(genai_client.AsyncClient.aclose, "_phasec_patched", False)
        )

    def test_multi_region_ps_pe_trace_and_ompt_harness_stripping(self) -> None:
        from phasec.agents.base import extract_c_code_from_response
        from phasec.config import load_config
        from phasec.integrations.phase_b import PhaseAPriAnalyzer

        src = (
            "#include <omp.h>\n"
            "int helper_test() {\n"
            "#pragma omp parallel sections\n"
            "  {\n"
            "    int a = 1;\n"
            "  }\n"
            "#pragma omp parallel sections\n"
            "  {\n"
            "    int b = 2;\n"
            "  }\n"
            "  return 0;\n"
            "}\n"
            "int main() {\n"
            "  return helper_test();\n"
            "}\n"
        )
        analyzer = PhaseAPriAnalyzer(src, load_config())
        analyzer.t0_list = ["T0-PS3", "T0-WS3", "T0-WE3", "T0-PE3", "T0-PS7", "T0-WS7", "T0-WE7", "T0-PE7"]
        phases = analyzer.analyze_openmp()
        self.assertEqual(sorted(phases.keys()), [0, 1])
        augmented = analyzer.augment_source_with_phases(phases)
        self.assertIn("//phase id:0", augmented)
        self.assertIn("//phase id:1", augmented)

        harness_code = (
            "```c\n"
            "void ompt_signal(int *s) {\n"
            "  drace_atomic_write(s, omp_get_thread_num(), 0, 14);\n"
            "#pragma omp atomic\n"
            "  (*s)++;\n"
            "}\n"
            "```\n"
        )
        cleaned_code = extract_c_code_from_response(harness_code)
        self.assertNotIn("drace_atomic_write", cleaned_code)
        self.assertIn("(*s)++;", cleaned_code)



if __name__ == "__main__":
    unittest.main()


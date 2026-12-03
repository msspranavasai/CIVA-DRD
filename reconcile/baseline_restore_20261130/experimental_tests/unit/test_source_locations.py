import hashlib
import json
import tempfile
import unittest
from pathlib import Path

from click.testing import CliRunner

from phasec.config import load_config
from phasec.integrations.phase_b import PhaseAPriAnalyzer, extract_line_phase_map, prepare_phase_b_input
from phasec.locations import locate_race_events, format_race_location, format_race_pair, localize_saved_result
from phasec.models.schemas import DetectedRaceEvent, ProgramExperimentResult
from phasec.source import clean_source, build_source_line_map


class SourceLocationTests(unittest.TestCase):
    def test_trim_comments_and_whitespace_with_original_lines(self):
        raw = "// file note\n\nint shared;   \n\nshared++; // note\n"
        cleaned = clean_source(raw)
        self.assertEqual(cleaned,"int shared;\nshared++;\n")
        mapping,status = build_source_line_map(raw,cleaned)
        self.assertEqual(status,"exact_tokens")
        self.assertEqual(mapping,{1:[3],2:[5]})
        event = DetectedRaceEvent(phase_id=1,line1=2,line2=2,raw_message="race")
        locate_race_events([event],raw,cleaned,"/source/test.c")
        self.assertEqual(event.original_line1,5)
        self.assertEqual(event.original_line2,5)
        self.assertEqual(event.line1,2)
        self.assertIn("shared++;",event.source_snippet1)
        self.assertEqual(format_race_location(event,1),"/source/test.c:5")

    def test_trimming_can_preserve_physical_lines(self):
        cfg = load_config()
        cfg.phase_b.auto_run_phase_a_if_unaugmented=False
        cfg.phase_b.trim_blank_lines=False
        cfg.phase_b.trim_trailing_whitespace=False
        raw="// note\n\nint a;   \n"
        result=prepare_phase_b_input(raw,cfg)
        self.assertEqual(len(result.cleaned_source.splitlines()),3)
        self.assertTrue(result.cleaned_source.endswith("int a;   \n"))
        self.assertEqual(result.source_line_map[3],[3])

    def test_literals_macro_boundaries_and_phase_comments_are_preserved(self):
        literal='R"tag(first\n   \n// literal comment\n/* literal block */\nlast)tag"'
        raw='const char *text = '+literal+';  \n\nint x; //phase id:3\n'
        cleaned=clean_source(raw)
        self.assertIn(literal,cleaned)
        self.assertIn("//phase id:3",cleaned)
        self.assertEqual(clean_source("x++; // existing note //phase id:4\n"),
                         "x++; //phase id:4\n")
        macro="#define VALUE /* first\n second */ 3\nint x=VALUE;\n"
        self.assertEqual(clean_source(macro),macro)
        spliced="#define EMPTY \\\n\nint x;\n"
        self.assertEqual(clean_source(spliced),spliced)
        trailing_backslash="int value; \\  \n\n"
        self.assertEqual(clean_source(trailing_backslash),trailing_backslash)
        digits="int n=1'000; const char *url=\"http://example\"; char c='a'; // note\n"
        self.assertIn('"http://example"',clean_source(digits))
        self.assertNotIn("// note",clean_source(digits))

    def test_joined_lines_report_all_original_candidates(self):
        raw="int x;\nvoid f(){\n x =\n  x + 1;\n}\n"
        prepared="int x;\nvoid f() { x = x + 1; }\n"
        event=DetectedRaceEvent(phase_id=0,line1=2,line2=2,raw_message="race")
        locate_race_events([event],raw,prepared,"/test.c")
        self.assertEqual(event.original_lines1,[2,3,4])
        self.assertIsNone(event.original_line1)
        self.assertEqual(format_race_location(event,1),"/test.c:2-4")

    def test_header_sorting_is_supported_but_changed_statements_are_not_guessed(self):
        raw="#include <z.h>\n#include <a.h>\nint x;\nx++;\n"
        prepared="#include <a.h>\n#include <z.h>\nint x;\nx++;\n"
        self.assertEqual(build_source_line_map(raw,prepared)[0][4],[4])
        event=DetectedRaceEvent(phase_id=0,line1=4,line2=4,raw_message="race")
        locate_race_events([event],raw,prepared.replace("x++;","x+=2;"),"/test.c")
        self.assertEqual(event.location_status,"unavailable_tokens_changed")
        self.assertEqual(event.original_lines1,[])
        self.assertIn("Phase B lines",format_race_pair(event))

    def test_zip_partial_join_group_stays_live_until_all_workers_join(self):
        raw=("#include <pthread.h>\nint shared;\nvoid *worker(void *arg) {\n"
             "shared++;\nreturn 0;\n}\nint main() {\npthread_t a,b,c;\n"
             "pthread_create(&a,0,worker,0);\npthread_create(&b,0,worker,0);\n"
             "pthread_join(a,0);\npthread_create(&c,0,worker,0);\nshared++;\n"
             "pthread_join(b,0);\npthread_join(c,0);\nreturn 0;\n}\n")
        analyzer=PhaseAPriAnalyzer(raw,load_config())
        trace="T0-CS9,T0-TF3,T0-CS10,T0-TF3,T0-JN11,T0-CS12,T0-TF3,T0-JN14,T0-JN15"
        phases=analyzer.analyze_pthreads(trace)
        _,mapping=extract_line_phase_map(analyzer.augment_source_with_phases(phases))
        self.assertEqual(mapping[4],mapping[13])
        self.assertNotEqual(mapping[4],mapping[16])
        phases=analyzer.analyze_pthreads("T0-CS9,T0-TF3,T0-CS10,T0-TF3,T0-JN11")
        _,mapping=extract_line_phase_map(analyzer.augment_source_with_phases(phases))
        self.assertEqual(mapping[4],mapping[16])

    def test_saved_locations_use_snapshot_if_current_source_changed(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            current=root/"program.c"
            current.write_text("int changed;\n")
            artifact=root/"artifacts"/"P1"
            artifact.mkdir(parents=True)
            original="// note\nint shared;\nshared++;\n"
            (artifact/"original_source.c").write_text(original)
            phase=artifact/"phase_b_augmented.c"
            phase.write_text(clean_source(original))
            event=DetectedRaceEvent(phase_id=0,line1=2,line2=2,raw_message="race")
            result=ProgramExperimentResult(
                experiment_id="exp",program_id="P1",source_path=str(current),
                phase_b_source_path=str(phase),concurrency_model="pthreads",
                evaluation_mode="blind_evaluation",model_name="test",prompt_version="test",
                first_attempt_verdict="RACE",final_verdict="RACE",total_attempts=1,races_detected=[event])
            localize_saved_result(result,root)
            self.assertEqual(result.races_detected[0].source_path,str((artifact/"original_source.c").resolve()))
            self.assertEqual(result.races_detected[0].original_line1,3)

    def test_cli_localizes_existing_results_without_changing_them(self):
        from phasec.cli import cli
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            experiment=root/"runs"/"exp"
            artifact=experiment/"artifacts"/"P1"
            artifact.mkdir(parents=True)
            original="// note\nint shared;\nshared++;\n"
            current=root/"test.c"
            current.write_text(original)
            (artifact/"original_source.c").write_text(original)
            phase=artifact/"phase_b_augmented.c"
            phase.write_text(clean_source(original))
            result=ProgramExperimentResult(
                experiment_id="exp",program_id="P1",source_path=str(current),phase_b_source_path=str(phase),
                concurrency_model="pthreads",evaluation_mode="blind_evaluation",model_name="test",prompt_version="test",
                first_attempt_verdict="RACE",final_verdict="RACE",total_attempts=1,
                races_detected=[DetectedRaceEvent(phase_id=0,line1=2,line2=2,raw_message="race")])
            results=experiment/"results.jsonl"
            results.write_text(result.model_dump_json()+"\n")
            before=hashlib.sha256(results.read_bytes()).hexdigest()
            config=root/"config.yaml"
            config.write_text("storage:\n  runs_root_dir: "+json.dumps(str(root/"runs"))+"\n")
            response=CliRunner().invoke(cli,["locate-races","--experiment-id","exp","--config-file",str(config)])
            self.assertEqual(response.exit_code,0,response.output)
            self.assertIn(str(current)+":3",response.output)
            self.assertEqual(hashlib.sha256(results.read_bytes()).hexdigest(),before)
            saved=json.loads((experiment/"race_locations.json").read_text())
            self.assertEqual(saved["programs"][0]["races"][0]["original_line1"],3)


if __name__ == "__main__":
    unittest.main()

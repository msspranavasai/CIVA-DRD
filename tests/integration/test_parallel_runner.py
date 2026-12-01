"""Spawned-process isolation, parent-owned exports, deadlines and cancellation."""
import csv
import json
import os
import tempfile
import time
import unittest
from pathlib import Path
from types import SimpleNamespace

from phasec.config import load_config
from phasec.models.schemas import (AttemptRecord,BatchManifest,DetectedRaceEvent,
                                  InstrumentationOutput,ProgramExperimentResult)
from phasec.orchestration.batch_runner import BatchExperimentRunner
from phasec.orchestration.parallel import experiment_lock,parallel_events
from phasec.orchestration.state import evaluate_ground_truth


class ProbeController:
    def run_program(self,**kwargs):
        pid=kwargs["program_id"]
        directory=Path(kwargs["artifacts_dir"])/pid
        directory.mkdir(parents=True,exist_ok=True)
        start=time.monotonic()
        kwargs["progress_callback"](dict(program_id=pid,stage="probe",elapsed_sec=0))
        time.sleep(0.3 if pid=="P1" else 0.15)
        (directory/"worker.json").write_text(json.dumps(dict(pid=os.getpid(),start=start,end=time.monotonic())))
        verdict="RACE" if pid=="P2" else "NO_RACE"
        # Fixtures exercise process/IO isolation without invoking an LLM.
        from phasec.models.schemas import RaceVerdict
        comparison=evaluate_ground_truth(None,RaceVerdict(verdict),kwargs["ground_truth"])
        attempt=AttemptRecord(experiment_id=kwargs["experiment_id"],program_id=pid,attempt_number=1,
            evaluation_mode="blind_evaluation",instrumented_source_hash="probe",verdict=verdict)
        kwargs["attempt_callback"](attempt)
        races=[DetectedRaceEvent(phase_id=0,line1=3,line2=4,original_lines1=[10],original_lines2=[20],
                original_line1=10,original_line2=20,source_path=kwargs["source_path"],location_status="mapped_original",raw_message="probe")]
        return ProgramExperimentResult(experiment_id=kwargs["experiment_id"],program_id=pid,
            source_path=kwargs["source_path"],concurrency_model="serial",evaluation_mode="blind_evaluation",
            model_name="test",prompt_version="test",first_attempt_verdict=verdict,final_verdict=verdict,
            total_attempts=1,attempts=[attempt],races_detected=races if pid=="P2" else [],
            ground_truth=kwargs["ground_truth"],final_comparison=comparison)


def probe_factory(config):
    return ProbeController()


def native_factory(config):
    from phasec.extensions.controller import ReportingController as PhaseCPipelineController
    from phasec.orchestration.recovery import _Review
    from phasec.tools.source_inspection import inspect_program_source
    return PhaseCPipelineController(config,
        context_agent=SimpleNamespace(analyze=lambda source,program_id:inspect_program_source(source,program_id)),
        instrumentation_agent=SimpleNamespace(instrument=lambda source,context:InstrumentationOutput(
            instrumented_source='#include "drace_c.h"\n'+source)),review_agent=_Review())


class ParallelRunnerTests(unittest.TestCase):
    def test_interrupted_parallel_batch_keeps_completed_results_and_can_resume(self):
        from phasec.experiments.storage import ExperimentStorageManager
        with tempfile.TemporaryDirectory() as tmp:
            cfg=load_config()
            cfg.storage.runs_root_dir=tmp
            manifest=BatchManifest(manifest_id="interrupt",programs=[dict(program_id=p,source_path=p+".c")
                for p in ("P1","P2","P3","P4")])
            def interrupt(*args):
                raise KeyboardInterrupt
            with self.assertRaises(KeyboardInterrupt):
                BatchExperimentRunner(cfg).run_batch(manifest,"interrupt",workers=2,
                    controller_factory=probe_factory,program_callback=interrupt)
            storage=ExperimentStorageManager("interrupt",cfg)
            self.assertEqual(len(storage.load_existing_results()),1)
            self.assertEqual(json.loads(storage.run_progress_path.read_text())["status"],"interrupted")
            results,_=BatchExperimentRunner(cfg).run_batch(manifest,"interrupt",workers=2,
                controller_factory=probe_factory,resume=True)
            self.assertEqual(len(results),4)
            self.assertEqual(len(storage.load_existing_results()),4)

    def test_workers_overlap_and_merge_results_attempts_and_location_exports(self):
        with tempfile.TemporaryDirectory() as tmp:
            cfg=load_config()
            cfg.storage.runs_root_dir=tmp
            entries=[dict(program_id=p,source_path=str(Path(tmp)/(p+".c")),
                          expected_verdict="RACE" if p=="P2" else "NO_RACE") for p in ("P1","P2","P3","P4")]
            manifest=BatchManifest(manifest_id="parallel",programs=entries)
            results,summary=BatchExperimentRunner(cfg).run_batch(manifest,"parallel",workers=2,
                                                               controller_factory=probe_factory)
            self.assertEqual([r.program_id for r in results],["P1","P2","P3","P4"])
            self.assertEqual(summary.total_programs,4)
            root=Path(tmp)/"parallel"
            marks=[json.loads((root/"artifacts"/p/"worker.json").read_text()) for p in ("P1","P2")]
            self.assertNotEqual(marks[0]["pid"],marks[1]["pid"])
            self.assertLess(max(m["start"] for m in marks),min(m["end"] for m in marks))
            attempts=[json.loads(line) for line in (root/"attempts.jsonl").read_text().splitlines()]
            self.assertEqual(sorted(a["program_id"] for a in attempts),["P1","P2","P3","P4"])
            with (root/"race_locations.csv").open() as stream:
                races=list(csv.DictReader(stream))
            self.assertEqual([(r["ID"],r["Original_Line_1"]) for r in races],[("P2","10")])
            progress=json.loads((root/"run_progress.json").read_text())
            self.assertEqual(progress["completed_selected"],4)
            self.assertEqual(progress["workers"],2)
            self.assertEqual(progress["active_program_ids"],[])
            before=(root/"artifacts/P1/worker.json").read_text()
            BatchExperimentRunner(cfg).run_batch(manifest,"parallel",resume=True,workers=2,controller_factory=probe_factory)
            self.assertEqual((root/"artifacts/P1/worker.json").read_text(),before)

    def test_worker_main_thread_deadlines_stop_native_programs(self):
        with tempfile.TemporaryDirectory() as tmp:
            cfg=load_config()
            cfg.storage.runs_root_dir=tmp
            cfg.phase_b.auto_run_phase_a_if_unaugmented=False
            cfg.phase_b.format_with_braces=False
            cfg.program_timeout_sec=0.8
            entries=[]
            for pid in ("P1","P2"):
                path=Path(tmp)/(pid+".c")
                path.write_text('#include <unistd.h>\nint main(){usleep(3000000);return 0;}\n')
                entries.append(dict(program_id=pid,source_path=str(path)))
            results,_=BatchExperimentRunner(cfg).run_batch(BatchManifest(manifest_id="deadline",programs=entries),
                    "deadline",workers=2,controller_factory=native_factory)
            self.assertTrue(all("budget:exhausted" in r.tags for r in results))

    def test_cancelling_workers_reaps_running_native_processes(self):
        with tempfile.TemporaryDirectory() as tmp:
            cfg=load_config()
            cfg.phase_b.auto_run_phase_a_if_unaugmented=False
            cfg.phase_b.format_with_braces=False
            entries=[]
            for index,pid in enumerate(("P1","P2"),1):
                path=Path(tmp)/(pid+".c")
                marker=Path(tmp)/(pid+".pid")
                path.write_text('#include <unistd.h>\n#include <stdio.h>\nint main(){FILE*f=fopen('
                    +json.dumps(str(marker))+',"w");fprintf(f,"%d",getpid());fclose(f);usleep(10000000);return 0;}\n')
                from phasec.models.schemas import ManifestProgramEntry
                entries.append((index,ManifestProgramEntry(program_id=pid,source_path=str(path))))
            stream=parallel_events(entries,cfg,"cancel",Path(tmp)/"artifacts",2,native_factory)
            try:
                for kind,payload in stream:
                    if kind=="progress" and list(Path(tmp).glob("*.pid")):
                        break
            finally:
                stream.close()
            markers=list(Path(tmp).glob("*.pid"))
            self.assertTrue(markers)
            for marker in markers:
                with self.assertRaises(ProcessLookupError):
                    os.kill(int(marker.read_text()),0)

    def test_experiment_cannot_have_two_aggregate_writers(self):
        with tempfile.TemporaryDirectory() as tmp:
            with experiment_lock(Path(tmp)):
                with self.assertRaisesRegex(ValueError,"active runner"):
                    with experiment_lock(Path(tmp)):
                        self.fail("Second writer acquired the lock")


if __name__ == "__main__":
    unittest.main()

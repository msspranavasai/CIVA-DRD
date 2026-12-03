"""Targeted continuation of authenticated saved P172 source/context windows.

Uses a separately labelled small native workload; never replaces original runs.
"""
import hashlib
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from phasec.config import load_config
from phasec.experiments.manifests import load_manifest_from_csv
from phasec.experiments.metrics import compute_experiment_summary
from phasec.experiments.storage import ExperimentStorageManager
from phasec.locations import localize_program_result
from phasec.models.schemas import GroundTruthLabel, ProgramContextReport
from phasec.orchestration.controller import PhaseCPipelineController
from phasec.orchestration.recovery import _Context, _Instrumentation
from phasec.validation import run_pre_compile_validation
from run_drd_benchmarks import _stage_printer


def main():
    saved = ROOT / "runs/drd_P21_P130_P138_P172_P175_blind/artifacts/P172"
    source = ROOT / "programs/drd_programs/P172.cpp"
    original = source.read_text()
    if original != (saved / "original_source.cpp").read_text():
        raise ValueError("P172 source changed; checkpoint continuation refused.")
    prepared = (saved / "phase_b_augmented.c").read_text()
    context = ProgramContextReport.model_validate_json((saved / "context_report.json").read_text())
    cfg = load_config(allow_deterministic_fallback=True)
    cfg.program_timeout_sec = 900
    cfg.model.request_timeout_sec = 45
    cfg.phase_b.auto_run_phase_a_if_unaugmented = False
    cfg.phase_b.clean_comments = False
    cfg.phase_b.trim_blank_lines = False
    cfg.phase_b.trim_trailing_whitespace = False
    cfg.phase_b.format_with_braces = False
    cfg.detector.program_args = ["-s", "5", "-i", "2"]
    storage = ExperimentStorageManager("drd_P172_checkpoint_completed_20261130", cfg)
    storage.initialize()
    entry = load_manifest_from_csv(ROOT / "programs/drd_programs/key.csv", source.parent,
                                   subset_selector="P172").programs[0]
    gt = GroundTruthLabel.model_validate(entry.model_dump())
    provenance = dict(original_source=str(source),
                      original_sha256=hashlib.sha256(original.encode()).hexdigest(),
                      phase_b_checkpoint=str(saved / "phase_b_augmented.c"),
                      phase_b_sha256=hashlib.sha256(prepared.encode()).hexdigest(),
                      context_checkpoint=str(saved / "context_report.json"),
                      workload="supplemental -s 5 -i 2; saved Phase A trace")
    (storage.experiment_dir / "provenance.json").write_text(json.dumps(provenance, indent=2))
    reusable = None
    directory = storage.artifacts_dir / "P172"
    for checkpoint in sorted(directory.glob("attempt_*_instrumented.c"), reverse=True):
        candidate = checkpoint.read_text()
        if run_pre_compile_validation(prepared, candidate, context).passed:
            reusable = _Instrumentation(candidate)
            break
        report = run_pre_compile_validation(prepared, candidate, context)
        if (report.categories["semantic_preservation"].passed and report.all_errors
                and all("monitors a whole C++ object" in e for e in report.all_errors)):
            reusable = _Instrumentation(candidate)
            break
    result = PhaseCPipelineController(cfg, context_agent=_Context(context),
                                     instrumentation_agent=reusable).run_program(
        saved / "phase_b_augmented.c", program_id="P172", experiment_id=storage.experiment_id,
        ground_truth=gt, artifacts_dir=storage.artifacts_dir,
        tags=["checkpoint:context_reused", "workload:supplemental"],
        attempt_callback=storage.append_attempt, progress_callback=_stage_printer())
    localize_program_result(result, original, prepared, str(source),
                           map_output=storage.artifacts_dir / "P172/source_map.json")
    result.source_path = str(source)
    (storage.artifacts_dir / "P172/original_source.c").write_text(original)
    (storage.artifacts_dir / "P172/original_source.cpp").write_text(original)
    (storage.artifacts_dir / "P172/result.json").write_text(result.model_dump_json(indent=2))
    storage.append_program_result(result)
    storage.save_summary(compute_experiment_summary(storage.experiment_id, [result], cfg), [result])
    print(result.final_verdict.value, result.agent_error or "")


if __name__ == "__main__":
    main()

"""Fresh Phase A/native checks with bounded inputs and authenticated saved LLM code."""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from phasec.config import load_config
from phasec.experiments.manifests import load_manifest_from_csv
from phasec.models.schemas import ProgramContextReport
from phasec.orchestration.batch_runner import BatchExperimentRunner
from phasec.orchestration.controller import PhaseCPipelineController
from phasec.orchestration.recovery import _Context, _Instrumentation, _Review
from run_drd_benchmarks import _stage_printer, _print_program_progress


class VerifiedCheckpointController:
    def __init__(self, config):
        self.config = config

    def run_program(self, **kwargs):
        pid = kwargs["program_id"]
        origin = ("drd_P172_checkpoint_completed_20261130" if pid == "P172" else
                  "drd_P21_P130_P138_P172_P175_blind")
        saved = ROOT / "runs" / origin / "artifacts" / pid
        if Path(kwargs["source_path"]).read_text() != (saved / "original_source.c").read_text():
            raise ValueError("Original changed; checkpoint replay refused.")
        result = json.loads((saved / "result.json").read_text())
        attempt = result["attempts"][-1]
        if (not attempt["review_report"]["approved"]
                or attempt["review_report"].get("incomplete", False)):
            raise ValueError("Checkpoint's last LLM review did not approve instrumentation.")
        prepared = (saved / "phase_b_augmented.c").read_text()
        context = ProgramContextReport.model_validate_json((saved / "context_report.json").read_text())
        candidate = Path(attempt["instrumented_source_path"]).read_text()
        class Context(_Context):
            def analyze(self, source, **options):
                if source != prepared:
                    raise ValueError("Fresh bounded-input Phase A differs from checkpoint; reuse refused.")
                return super().analyze(source, **options)
        kwargs["tags"] = list(kwargs.get("tags") or []) + [
            "instrumentation:saved_llm", "review:checkpoint_static", "phase_a:fresh_bounded"]
        return PhaseCPipelineController(self.config, context_agent=Context(context),
            instrumentation_agent=_Instrumentation(candidate), review_agent=_Review()).run_program(**kwargs)


def main():
    config = load_config(allow_deterministic_fallback=False)
    config.detector.workload_profile = "bounded"
    manifest = load_manifest_from_csv(ROOT / "programs/drd_programs/key.csv", ROOT / "programs/drd_programs",
                                      subset_selector="P138,P172,P175")
    results, summary = BatchExperimentRunner(config, VerifiedCheckpointController(config)).run_batch(
        manifest, "drd_bounded_verified_20261130", program_callback=_print_program_progress,
        progress_callback=_stage_printer())
    print("Verified:", [(r.program_id, r.final_verdict.value) for r in results])


if __name__ == "__main__":
    main()

"""Opt-in, compile-aware reuse of explicitly supplied historical checkpoints."""
import json
import tempfile
from contextlib import nullcontext
from pathlib import Path

from phasec.extensions.preservation import _only_instrumentation_added
from phasec.extensions.validation import validate_instrumentation_api
from phasec.models.schemas import ProgramContextReport
from phasec.tools.compiler import compile_instrumented_source
from phasec.tools.executor import infer_program_cli_args
from phasec.validation import run_pre_compile_validation


def compile_error(source, config, source_path):
    """Use the existing compiler, flags, timeout and linker without executing code."""
    compatibility = nullcontext()
    if config.source_context.native_compatibility:
        from phasec.extensions.native_v4 import lower_leaf_transparent, native_compatibility
        source, _ = lower_leaf_transparent(source)
        compatibility = native_compatibility(config)
    with tempfile.TemporaryDirectory(prefix="civa_checkpoint_") as tmp, compatibility:
        result = compile_instrumented_source(source, Path(tmp) / "program", config,
                                            source_file_path=Path(tmp) / ("source" + Path(source_path).suffix),
                                            extra_include_dirs=[str(Path(source_path).parent)])
        if result.timed_out:
            return "Checkpoint compilation timed out."
        if not result.succeeded:
            return (result.stderr or result.stdout or "Checkpoint compilation failed.")[-2000:]
    return None


def historical_checkpoint(row, primary_read, config, directories, rejections):
    """Reuse only approved, unchanged-source, identical-workload blind checkpoints.

    Search order is explicit directory order, then newest attempt first. Neither
    expected labels nor saved detector verdicts participate in selection.
    """
    original = primary_read(row["program_id"], "original_source.c")
    workload = json.loads(primary_read(row["program_id"], "workload.json"))
    for directory in directories:
        root = Path(directory).resolve()
        base = root / "artifacts" / row["program_id"]
        try:
            saved_config = json.loads((root / "config_snapshot.json").read_text())
            saved_workload = json.loads((base / "workload.json").read_text())
            if (saved_config.get("evaluation_mode") != "blind_evaluation"
                    or saved_config["detector"]["default_omp_num_threads"] != config.detector.default_omp_num_threads
                    or workload["profile"] != saved_workload["profile"]
                    or workload["program_args"] != saved_workload["program_args"]
                    or saved_workload["profile"] != config.detector.workload_profile):
                raise ValueError("Checkpoint mode, workload or thread count differs.")
            if (base / "original_source.c").read_text() != original:
                raise ValueError("Checkpoint original source differs.")
            phase_b = (base / "phase_b_augmented.c").read_text()
            if not _only_instrumentation_added(original, phase_b):
                raise ValueError("Checkpoint preparation changed original program tokens.")
            if config.detector.program_args is not None:
                args = list(config.detector.program_args)
            elif config.detector.workload_profile == "bounded":
                from phasec.extensions.controller import bounded_arguments
                args = bounded_arguments(phase_b)
                if args is None:
                    args = infer_program_cli_args(phase_b)
            else:
                args = infer_program_cli_args(phase_b)
            if args != saved_workload["program_args"]:
                raise ValueError("Current execution arguments differ from the checkpoint.")
            context = ProgramContextReport.model_validate_json((base / "context_report.json").read_text())
            saved = json.loads((base / "result.json").read_text())
            if saved.get("evaluation_mode") != "blind_evaluation":
                raise ValueError("Checkpoint result is not a blind evaluation.")
            for attempt in sorted(saved.get("attempts", []), key=lambda a: a["attempt_number"], reverse=True):
                review = attempt.get("review_report") or {}
                if not review.get("approved") or any(
                        f.get("severity", "").lower() == "error" for f in review.get("findings", [])):
                    continue
                number = attempt["attempt_number"]
                source = (base / f"attempt_{number}_instrumented.c").read_text()
                if (not _only_instrumentation_added(phase_b, source)
                        or not validate_instrumentation_api(source, phase_b).passed
                        or not run_pre_compile_validation(phase_b, source, context).passed):
                    rejections.append({"checkpoint": str(base), "attempt": number,
                                       "reason": "Instrumentation preservation or validation failed."})
                    continue
                error = compile_error(source, config, row["source_path"])
                if error:
                    rejections.append({"checkpoint": str(base), "attempt": number, "reason": error})
                    continue
                return phase_b, context, source, str(base / "result.json"), number
            raise ValueError("No approved, valid, compilable checkpoint attempt.")
        except (OSError, ValueError, KeyError, TypeError) as exc:
            rejections.append({"checkpoint": str(base), "reason": str(exc)})
    raise ValueError("No eligible historical checkpoint; see checkpoint rejection diagnostics.")

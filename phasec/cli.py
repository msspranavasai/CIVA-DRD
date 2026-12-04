"""Command-line interface (`python -m phasec.cli`) for the Phase C Multi-Agent Pipeline."""

from __future__ import annotations

import json
from pathlib import Path
from typing import Optional
import click

from phasec.agents import InstrumentationAgent, ProgramContextAgent
from phasec.config import load_config
from phasec.experiments import (
    ExperimentStorageManager,
    build_manifest_from_directory,
    compute_experiment_summary,
    load_manifest,
)
from phasec.integrations.detector_runtime import validate_runtime_environment
from phasec.extensions.manifest_aliases import load_manifest_from_csv
from phasec.integrations.phase_b import prepare_phase_b_input
from phasec.models.schemas import EvaluationMode, GroundTruthLabel, RaceVerdict
from phasec.orchestration import BatchExperimentRunner
from phasec.extensions.controller import ReportingController as PhaseCPipelineController


@click.group(help="Phase C Multi-Agent OpenMP/Pthreads Data Race Detection Pipeline CLI.")
def cli() -> None:
    pass


@cli.command("config", help="Print resolved PipelineConfig JSON.")
@click.option("--config-file", type=click.Path(exists=True), default=None, help="Path to YAML config file.")
@click.option("--mode", type=click.Choice(["blind_evaluation", "oracle_guided"]), default=None)
@click.option("--model", type=str, default=None, help="Override LLM model name.")
def cmd_config(config_file: Optional[str], mode: Optional[str], model: Optional[str]) -> None:
    cfg = load_config(config_path=config_file, evaluation_mode=mode, model_name=model)
    click.echo(cfg.model_dump_json(indent=2))


@cli.command("validate-runtime", help="Verify compilers, headers, libdrace.so, and pri.so.")
@click.option("--config-file", type=click.Path(exists=True), default=None)
def cmd_validate_runtime(config_file: Optional[str]) -> None:
    cfg = load_config(config_path=config_file)
    status = validate_runtime_environment(cfg)
    click.echo(json.dumps(status, indent=2))
    if not status["ready"]:
        raise SystemExit(1)


@cli.command("inspect", help="Run Phase A/B preparation and ProgramContextAgent on a C/C++ source file.")
@click.argument("source_path", type=click.Path(exists=True))
@click.option("--config-file", type=click.Path(exists=True), default=None)
@click.option("--offline-fallback/--no-offline-fallback", default=True)
def cmd_inspect(source_path: str, config_file: Optional[str], offline_fallback: bool) -> None:
    cfg = load_config(config_path=config_file, allow_deterministic_fallback=offline_fallback)
    src = Path(source_path).read_text(encoding="utf-8")
    pb = prepare_phase_b_input(src, cfg, source_path=source_path)
    from phasec.extensions.controller import ContextAdapter
    agent = ContextAdapter(cfg) if cfg.source_context.enabled else ProgramContextAgent(cfg)
    report = agent.analyze(pb.cleaned_source, program_id=Path(source_path).stem)
    click.echo(report.model_dump_json(indent=2))


@cli.command("instrument", help="Instrument a C/C++/OpenMP/Pthreads source file using ProgramContextAgent + InstrumentationAgent.")
@click.argument("source_path", type=click.Path(exists=True))
@click.option("--output", "-o", type=click.Path(), default=None, help="Optional output file path.")
@click.option("--config-file", type=click.Path(exists=True), default=None)
@click.option("--offline-fallback/--no-offline-fallback", default=True)
def cmd_instrument(
    source_path: str,
    output: Optional[str],
    config_file: Optional[str],
    offline_fallback: bool,
) -> None:
    cfg = load_config(config_path=config_file, allow_deterministic_fallback=offline_fallback)
    src = Path(source_path).read_text(encoding="utf-8")
    pb = prepare_phase_b_input(src, cfg, source_path=source_path)
    from phasec.extensions.controller import ContextAdapter,InstrumentationAdapter
    context_agent=ContextAdapter(cfg) if cfg.source_context.enabled else ProgramContextAgent(cfg)
    instrument_agent=InstrumentationAdapter(cfg) if cfg.source_context.enabled else InstrumentationAgent(cfg)
    ctx = context_agent.analyze(pb.cleaned_source, program_id=Path(source_path).stem)
    inst = instrument_agent.instrument(pb.cleaned_source, ctx)
    if output:
        Path(output).write_text(inst.instrumented_source, encoding="utf-8")
    click.echo(inst.instrumented_source, nl=False)


@cli.command("run", help="Run the full Phase C multi-agent pipeline on a single program.")
@click.argument("source_path", type=click.Path(exists=True))
@click.option("--experiment-id", default="single_run", help="Experiment ID under runs/.")
@click.option("--mode", type=click.Choice(["blind_evaluation", "oracle_guided"]), default=None)
@click.option("--expected-verdict", type=click.Choice(["RACE", "NO_RACE"]), default=None)
@click.option("--expected-phase", type=int, default=None)
@click.option("--config-file", type=click.Path(exists=True), default=None)
@click.option("--offline-fallback/--no-offline-fallback", default=True)
def cmd_run(
    source_path: str,
    experiment_id: str,
    mode: Optional[str],
    expected_verdict: Optional[str],
    expected_phase: Optional[int],
    config_file: Optional[str],
    offline_fallback: bool,
) -> None:
    cfg = load_config(
        config_path=config_file,
        evaluation_mode=mode,
        allow_deterministic_fallback=offline_fallback,
    )
    storage = ExperimentStorageManager(experiment_id, cfg)
    storage.initialize()
    gt: Optional[GroundTruthLabel] = None
    if expected_verdict:
        gt = GroundTruthLabel(
            expected_verdict=RaceVerdict(expected_verdict),
            expected_phase=expected_phase,
        )
    controller = PhaseCPipelineController(cfg)
    res = controller.run_program(
        source_path=source_path,
        experiment_id=experiment_id,
        ground_truth=gt,
        artifacts_dir=storage.artifacts_dir,
        attempt_callback=storage.append_attempt,
    )
    storage.append_program_result(res)
    click.echo(res.model_dump_json(indent=2))


@cli.command("batch", help="Run a batch experiment from a manifest file, CSV + directory, or directory.")
@click.option("--manifest", type=click.Path(exists=True), default=None, help="JSON/YAML manifest path.")
@click.option("--csv", "csv_path", type=click.Path(exists=True), default=None, help="Ground-truth CSV/TSV file path.")
@click.option("--directory", type=click.Path(exists=True), default=None, help="Benchmark directory path.")
@click.option("--select", default=None, help="Optional subset selector when using --csv (e.g., 'P4', 'P1-P10', 'pthreads', 'all').")
@click.option("--experiment-id", required=True, help="Experiment ID under runs/.")
@click.option("--mode", type=click.Choice(["blind_evaluation", "oracle_guided"]), default=None)
@click.option("--config-file", type=click.Path(exists=True), default=None)
@click.option("--offline-fallback/--no-offline-fallback", default=True)
def cmd_batch(
    manifest: Optional[str],
    csv_path: Optional[str],
    directory: Optional[str],
    select: Optional[str],
    experiment_id: str,
    mode: Optional[str],
    config_file: Optional[str],
    offline_fallback: bool,
) -> None:
    if not manifest and not directory and not csv_path:
        raise click.UsageError("Provide --manifest, or (--csv and --directory), or --directory.")
    cfg = load_config(
        config_path=config_file,
        evaluation_mode=mode,
        allow_deterministic_fallback=offline_fallback,
    )
    if csv_path:
        prog_dir = directory or "/Users/pranava/Downloads/drd-programs"
        batch_manifest = load_manifest_from_csv(csv_path, prog_dir, subset_selector=select, manifest_id=experiment_id)
    elif manifest:
        batch_manifest = load_manifest(manifest)
    else:
        batch_manifest = build_manifest_from_directory(directory)  # type: ignore[arg-type]

    runner = BatchExperimentRunner(cfg)
    _, summary = runner.run_batch(batch_manifest, experiment_id=experiment_id)
    click.echo(summary.model_dump_json(indent=2))


@cli.command("resume", help="Resume an interrupted batch experiment, skipping completed programs.")
@click.option("--manifest", type=click.Path(exists=True), required=True)
@click.option("--experiment-id", required=True)
@click.option("--config-file", type=click.Path(exists=True), default=None)
@click.option("--offline-fallback/--no-offline-fallback", default=True)
def cmd_resume(
    manifest: str,
    experiment_id: str,
    config_file: Optional[str],
    offline_fallback: bool,
) -> None:
    cfg = load_config(config_path=config_file, allow_deterministic_fallback=offline_fallback)
    batch_manifest = load_manifest(manifest)
    runner = BatchExperimentRunner(cfg)
    _, summary = runner.run_batch(
        batch_manifest,
        experiment_id=experiment_id,
        resume=True,
    )
    click.echo(summary.model_dump_json(indent=2))


@cli.command("retry", help="Re-run only failed/inconclusive programs in an existing experiment.")
@click.option("--manifest", type=click.Path(exists=True), required=True)
@click.option("--experiment-id", required=True)
@click.option("--config-file", type=click.Path(exists=True), default=None)
@click.option("--offline-fallback/--no-offline-fallback", default=True)
def cmd_retry(
    manifest: str,
    experiment_id: str,
    config_file: Optional[str],
    offline_fallback: bool,
) -> None:
    cfg = load_config(config_path=config_file, allow_deterministic_fallback=offline_fallback)
    batch_manifest = load_manifest(manifest)
    runner = BatchExperimentRunner(cfg)
    _, summary = runner.run_batch(
        batch_manifest,
        experiment_id=experiment_id,
        retry_failed_only=True,
    )
    click.echo(summary.model_dump_json(indent=2))


@cli.command("summarize", help="Recompute and display ExperimentSummary from runs/<experiment_id>/results.jsonl.")
@click.option("--experiment-id", required=True)
@click.option("--config-file", type=click.Path(exists=True), default=None)
def cmd_summarize(experiment_id: str, config_file: Optional[str]) -> None:
    cfg = load_config(config_path=config_file)
    storage = ExperimentStorageManager(experiment_id, cfg)
    existing = list(storage.load_existing_results().values())
    summary = compute_experiment_summary(experiment_id, existing, cfg)
    storage.save_summary(summary, existing)
    click.echo(summary.model_dump_json(indent=2))


def main() -> None:
    cli()


@cli.command("audit-runs", help="Audit all run folders and ZIPs and write a selective retry manifest.")
@click.option("--runs-root", type=click.Path(exists=True), default="runs")
@click.option("--programs-root", type=click.Path(exists=True), default="programs")
@click.option("--output", type=click.Path(), default="reconcile/recovery")
def cmd_audit_runs(runs_root, programs_root, output):
    from phasec.experiments.audit import audit_runs, write_audit
    report = audit_runs(runs_root, programs_root)
    write_audit(report, output)
    click.echo(json.dumps({"records": report["records"], "verdict_counts": report["verdict_counts"],
                           "retry_count": len(report["retry_manifest"]["programs"])}))


@cli.command("locate-races", help="Resolve saved race callIDs to original source without rerunning programs.")
@click.option("--experiment-id",required=True)
@click.option("--select",default=None,help="Optional comma-separated program IDs.")
@click.option("--config-file",type=click.Path(exists=True),default=None)
def cmd_locate_races(experiment_id,select,config_file):
    from phasec.locations import write_location_report
    cfg = load_config(config_path=config_file)
    storage = ExperimentStorageManager(experiment_id,cfg)
    if not storage.results_jsonl_path.is_file():
        raise click.ClickException(f"No results found: {storage.results_jsonl_path}")
    results = storage.load_existing_results()
    selected = {s.strip() for s in select.split(",")} if select else set(results)
    if selected-set(results):
        raise click.ClickException("Unknown program IDs: "+", ".join(sorted(selected-set(results))))
    from phasec.extensions.location_mapping import location_mapping
    with location_mapping(cfg):
        records,errors = write_location_report([r for pid,r in results.items() if pid in selected],storage.experiment_dir)
    for record in records:
        from phasec.locations import format_race_pair
        from phasec.models.schemas import DetectedRaceEvent
        for event in record["races"]:
            click.echo(record["program_id"]+": "+format_race_pair(DetectedRaceEvent.model_validate(event)))
    mapped = sum(e["location_status"] == "mapped_original" for r in records for e in r["races"])
    total = sum(len(r["races"]) for r in records)
    click.echo(f"Saved {len(records)} race-program location reports; mapped events: {mapped}/{total}; source errors: {len(errors)}")
    click.echo(str(storage.experiment_dir/"RACE_LOCATIONS.md"))


@cli.command("recover", help="Replay only inconclusive programs from saved artifacts, in a new experiment.")
@click.option("--audit", "audit_path", type=click.Path(exists=True), required=True)
@click.option("--experiment-id", required=True)
@click.option("--select", default=None, help="Optional comma-separated program IDs.")
@click.option("--repair", is_flag=True, help="Use LLM repairs only for programs still inconclusive after replay.")
@click.option("--checkpoint-from", multiple=True, type=click.Path(exists=True, file_okay=False),
              help="Explicit historical experiment folder to try if saved candidates fail validation/compilation. Repeatable; identical source/workload required.")
@click.option("--prefer-checkpoints", is_flag=True,
              help="Use the explicitly supplied historical checkpoints before the primary candidate, retaining all safety checks.")
@click.option("--config-file", type=click.Path(exists=True), default=None)
def cmd_recover(audit_path, experiment_id, select, repair, checkpoint_from, prefer_checkpoints, config_file):
    if prefer_checkpoints and not checkpoint_from:
        raise click.UsageError('--prefer-checkpoints requires --checkpoint-from.')
    from phasec.orchestration.recovery import recover_from_audit
    cfg = load_config(config_path=config_file, evaluation_mode="blind_evaluation")
    import time
    last_progress = {}
    def progress(event):
        pid = event['program_id']
        now = time.monotonic()
        if now - last_progress.get(pid, 0) >= 15:
            click.echo(f"  {pid}: {event['stage']} | {event.get('elapsed_sec', 0):g}s elapsed", err=True)
            last_progress[pid] = now
    results, errors = recover_from_audit(
        audit_path, cfg, experiment_id,
        (select.split(",") if cfg.source_context.native_compatibility else set(select.split(","))) if select else None, repair,
        callback=lambda pid, verdict: click.echo(f"{pid}: {verdict}"), checkpoint_from=checkpoint_from,
        progress_callback=progress if cfg.source_context.native_compatibility else None,
        prefer_checkpoints=prefer_checkpoints)
    click.echo(f"Recovered {sum(r.final_verdict.is_conclusive for r in results)}/{len(results)}; "
               f"checkpoint errors: {len(errors)}")


if __name__ == "__main__":
    main()

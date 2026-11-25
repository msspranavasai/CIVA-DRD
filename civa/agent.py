"""Google ADK root_agent entrypoint for CIVA Phase C Multi-Agent Pipeline.

Preserves compatibility with `adk run civa` and `adk web` while integrating the
4 specialized Phase C ADK sub-agents and deterministic pipeline tools.
"""

from __future__ import annotations

from pathlib import Path
from google.adk.agents import Agent

from phasec.agents import (
    build_context_adk_agent,
    build_instrumentation_adk_agent,
    build_repair_adk_agent,
    build_review_adk_agent,
)
from phasec.config import load_config
from phasec.integrations.detector_runtime import validate_runtime_environment
from phasec.orchestration.controller import PhaseCPipelineController
from phasec.tools.source_inspection import inspect_program_source


def inspect_c_program_tool(source_code: str, program_id: str = "program") -> str:
    """Inspect an OpenMP or Pthreads C program and return a JSON ProgramContextReport."""
    return inspect_program_source(source_code, program_id=program_id).model_dump_json(indent=2)


def run_phasec_pipeline_on_file_tool(source_path: str) -> str:
    """Run the full Phase C Multi-Agent instrumentation, compilation, and libdrace.so race detection pipeline on a C file path."""
    cfg = load_config(allow_deterministic_fallback=True)
    controller = PhaseCPipelineController(cfg)
    res = controller.run_program(source_path=Path(source_path))
    return res.model_dump_json(indent=2)


def check_phasec_runtime_tool() -> str:
    """Verify compiler, OpenMP runtime, libdrace.so, and pri.so status."""
    import json
    cfg = load_config()
    return json.dumps(validate_runtime_environment(cfg), indent=2)


_default_cfg = load_config()

context_subagent = build_context_adk_agent(_default_cfg)
instrumentation_subagent = build_instrumentation_adk_agent(_default_cfg)
review_subagent = build_review_adk_agent(_default_cfg)
repair_subagent = build_repair_adk_agent(_default_cfg)

root_agent = Agent(
    model=_default_cfg.model.model_name,
    name="CIVA Root Agent",
    description=(
        "Phase C Multi-Agent OpenMP/Pthreads Data Race Detection Pipeline orchestrator "
        "with specialized ProgramContextAgent, InstrumentationAgent, InstrumentationReviewAgent, "
        "and RepairAgent sub-agents."
    ),
    instruction=(
        "You are the root coordinator for the CIVA Phase C OpenMP/Pthreads Data Race Detection Pipeline. "
        "Use `inspect_c_program_tool` to inspect C source code, `run_phasec_pipeline_on_file_tool` to execute "
        "full Phase A/B/C instrumentation and dynamic race detection via `libdrace.so`, or delegate to "
        "your specialized sub-agents (`program_context_agent`, `instrumentation_agent`, "
        "`instrumentation_review_agent`, `repair_agent`). Never classify a compile error, runtime error, "
        "or timeout as NO_RACE."
    ),
    sub_agents=[
        context_subagent,
        instrumentation_subagent,
        review_subagent,
        repair_subagent,
    ],
    tools=[
        inspect_c_program_tool,
        run_phasec_pipeline_on_file_tool,
        check_phasec_runtime_tool,
    ],
)

"""Runtime library verification and on-demand building for libdrace.so and pri.so."""

from __future__ import annotations

import os
import subprocess
from pathlib import Path
from typing import Any, Dict

from phasec.config import PROJECT_ROOT
from phasec.models.schemas import PipelineConfig


def ensure_runtime_libraries_built(config: PipelineConfig) -> Dict[str, Any]:
    """Ensure libdrace.so and pri.so exist; build them with make if missing."""
    drace_lib = Path(config.compiler.drace_lib_path)
    pri_lib = Path(config.compiler.pri_lib_path)

    status: Dict[str, Any] = {
        "drace_lib_path": str(drace_lib),
        "pri_lib_path": str(pri_lib),
        "drace_built": drace_lib.exists(),
        "pri_built": pri_lib.exists(),
        "errors": [],
    }

    if not drace_lib.exists():
        drace_src_dir = PROJECT_ROOT / "runtime" / "drace" / "src"
        res = subprocess.run(
            ["make", "-C", str(drace_src_dir)],
            capture_output=True,
            text=True,
            timeout=30,
        )
        status["drace_built"] = res.returncode == 0 and drace_lib.exists()
        if not status["drace_built"]:
            status["errors"].append(f"Failed to build libdrace.so: {res.stderr}")

    if not pri_lib.exists():
        pri_src_dir = PROJECT_ROOT / "runtime" / "pri" / "src"
        res = subprocess.run(
            ["make", "-C", str(pri_src_dir)],
            capture_output=True,
            text=True,
            timeout=30,
        )
        status["pri_built"] = res.returncode == 0 and pri_lib.exists()
        if not status["pri_built"]:
            status["errors"].append(f"Failed to build pri.so: {res.stderr}")

    return status


def validate_runtime_environment(config: PipelineConfig) -> Dict[str, Any]:
    """Validate compilers, headers, and shared libraries required by Phase A/B/C."""
    build_status = ensure_runtime_libraries_built(config)

    c_compiler_ok = os.path.isfile(config.compiler.c_compiler) and os.access(
        config.compiler.c_compiler, os.X_OK
    )
    drace_header = Path(config.compiler.drace_include_dir) / "drace_c.h"
    drace_header_ok = drace_header.exists()
    omp_lib_dir_ok = Path(config.compiler.omp_lib_dir).exists()

    all_ok = (
        c_compiler_ok
        and drace_header_ok
        and omp_lib_dir_ok
        and bool(build_status["drace_built"])
        and bool(build_status["pri_built"])
    )

    return {
        "ready": all_ok,
        "c_compiler": config.compiler.c_compiler,
        "c_compiler_ok": c_compiler_ok,
        "drace_header": str(drace_header),
        "drace_header_ok": drace_header_ok,
        "omp_lib_dir": config.compiler.omp_lib_dir,
        "omp_lib_dir_ok": omp_lib_dir_ok,
        **build_status,
    }


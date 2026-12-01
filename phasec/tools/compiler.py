"""Deterministic compiler execution tool for instrumented C/C++/OpenMP/Pthreads programs."""

from __future__ import annotations

import os
import re
import signal
import subprocess
import time
from pathlib import Path
from typing import List, Optional

from phasec.integrations.detector_runtime import ensure_runtime_libraries_built
from phasec.integrations.phase_b import platform_compat_flags
from phasec.models.schemas import CompileResult, PipelineConfig

_CPP_INDICATOR_RE = re.compile(
    r"#\s*include\s*<(?:chrono|iostream|fstream|sstream|vector|string|algorithm|cmath|cstdio|cstdlib|cstddef|thread|mutex|atomic|map|set|memory)>"
    r"|\bstd::\w+"
    r"|\busing\s+namespace\s+std\b"
    r"|\bnew\s+\w+\s*\["
    r"|\bdelete\s*\[\s*\]"
    r"|\btemplate\s*<",
    re.MULTILINE,
)


def is_cpp_source(
    source_code: str,
    source_file_path: Optional[str | Path] = None,
) -> bool:
    """Return True if the program is C++ (by file extension or C++ language constructs)."""
    if source_file_path is not None:
        ext = Path(source_file_path).suffix.lower()
        if ext in (".cpp", ".cc", ".cxx", ".hpp"):
            return True
    return bool(_CPP_INDICATOR_RE.search(source_code))


def compile_instrumented_source(
    source_code: str,
    output_binary_path: str | Path,
    config: PipelineConfig,
    source_file_path: Optional[str | Path] = None,
    extra_include_dirs: Optional[List[str]] = None,
) -> CompileResult:
    """Compile instrumented C/C++ source code and link against libdrace.so and OpenMP/Pthreads."""
    ensure_runtime_libraries_built(config)

    out_bin = Path(output_binary_path).resolve()
    out_bin.parent.mkdir(parents=True, exist_ok=True)

    use_cpp = is_cpp_source(source_code, source_file_path)
    default_ext = ".cpp" if use_cpp else ".c"

    if source_file_path is not None:
        src_path = Path(source_file_path).resolve()
        if use_cpp and src_path.suffix.lower() == ".c":
            src_path = src_path.with_suffix(".cpp")
        src_path.parent.mkdir(parents=True, exist_ok=True)
        src_path.write_text(source_code, encoding="utf-8")
    else:
        src_path = out_bin.with_suffix(default_ext)
        src_path.write_text(source_code, encoding="utf-8")

    drace_lib = os.path.abspath(config.compiler.drace_lib_path)
    drace_dir = os.path.dirname(drace_lib)
    drace_inc = os.path.abspath(config.compiler.drace_include_dir)
    omp_lib = os.path.abspath(config.compiler.omp_lib_dir)

    compiler_bin = config.compiler.cxx_compiler if use_cpp else config.compiler.c_compiler
    compat_warnings = (
        [
            "-Wno-return-type",
            "-Wno-deprecated-declarations",
            "-Wno-writable-strings",
        ]
        if use_cpp
        else [
            "-Wno-return-type",
            "-Wno-int-conversion",
            "-Wno-implicit-function-declaration",
            "-Wno-incompatible-pointer-types",
            "-Wno-implicit-int",
            "-Wno-deprecated-declarations",
        ]
    )

    cmd: List[str] = [
        compiler_bin,
        *config.compiler.extra_cflags,
        *platform_compat_flags(source_code),
        *compat_warnings,
        f"-I{drace_inc}",
    ]
    if extra_include_dirs:
        for inc_dir in extra_include_dirs:
            cmd.append(f"-I{os.path.abspath(inc_dir)}")

    ldflags = list(config.compiler.extra_ldflags)
    if "-lm" not in ldflags:
        ldflags.append("-lm")

    cmd.extend(
        [
            str(src_path),
            drace_lib,
            f"-L{omp_lib}",
            f"-Wl,-rpath,{omp_lib}",
            f"-Wl,-rpath,{drace_dir}",
            *ldflags,
            "-o",
            str(out_bin),
        ]
    )

    t0 = time.monotonic()
    try:
        proc = subprocess.Popen(
            cmd,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
            start_new_session=True,
        )
        try:
            stdout, stderr = proc.communicate(timeout=config.detector.compilation_timeout_sec)
            duration = time.monotonic() - t0
            rc = proc.returncode
            succeeded = rc == 0 and out_bin.exists()
            return CompileResult(
                succeeded=succeeded,
                command=cmd,
                return_code=rc,
                stdout=stdout,
                stderr=stderr,
                binary_path=str(out_bin) if succeeded else None,
                duration_sec=round(duration, 4),
                timed_out=False,
            )
        except subprocess.TimeoutExpired:
            try:
                os.killpg(os.getpgid(proc.pid), signal.SIGKILL)
            except ProcessLookupError:
                pass
            proc.communicate()
            duration = time.monotonic() - t0
            return CompileResult(
                succeeded=False,
                command=cmd,
                return_code=-9,
                stdout="",
                stderr=f"Compilation timed out after {config.detector.compilation_timeout_sec}s",
                binary_path=None,
                duration_sec=round(duration, 4),
                timed_out=True,
            )
    except Exception as exc:
        duration = time.monotonic() - t0
        return CompileResult(
            succeeded=False,
            command=cmd,
            return_code=-1,
            stdout="",
            stderr=f"Compiler invocation error: {exc}",
            binary_path=None,
            duration_sec=round(duration, 4),
            timed_out=False,
        )

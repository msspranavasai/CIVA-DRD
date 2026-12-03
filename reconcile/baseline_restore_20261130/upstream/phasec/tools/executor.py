"""Isolated process-group execution tool for compiled instrumented binaries."""

from __future__ import annotations

import os
import re
import signal
import subprocess
import tempfile
import time
from pathlib import Path
from typing import List, Optional

from phasec.models.schemas import ExecutionResult, PipelineConfig, SingleRunExecution

_FATAL_RUNTIME_ERROR_RE = re.compile(
    r"Segmentation fault|Bus error|Abort trap|Assertion failed|AddressSanitizer|dyld\[|USAGE:|Usage:\s+\S+|usage:\s+\S+",
    re.IGNORECASE,
)


def infer_program_cli_args(source_code: str) -> List[str]:
    """Infer lightweight command-line arguments for standard benchmark suites (Rodinia, PARSEC, Phoenix, etc.)."""
    if "Usage: pathfiner width num_of_steps" in source_code:
        return ["64", "10"]
    if "k1 k2 d n chunksize clustersize infile outfile nproc" in source_code:
        return ["2", "5", "4", "64", "64", "10", "none", "output.txt", "4"]
    if "[side of matrix] [size of Row block]" in source_code:
        return ["16", "1"]
    if "usage: backprop <num of input elements>" in source_code:
        return ["64"]
    if "-x <dimX> -y <dimY> -z <Nfr> -np <Nparticles>" in source_code:
        return ["-x", "16", "-y", "16", "-z", "2", "-np", "32"]
    if "-ns [number of swaptions" in source_code:
        return ["-ns", "16", "-sm", "10", "-nt", "4"]
    if "<max_rows/max_cols> <penalty> <num_threads>" in source_code:
        return ["64", "10", "4"]
    if "<rows> <cols> <y1> <y2> <x1> <x2>" in source_code:
        return ["32", "32", "0", "15", "0", "15", "4", "0.5", "2"]
    if '"-boxes1d"' in source_code and '"-cores"' in source_code:
        return ["-cores", "4", "-boxes1d", "2"]
    if "[-s matrix_size|-i input_file]" in source_code:
        return ["-n", "4", "-s", "64"]
    if "RSBench" in source_code or ("calculate_macro_xs" in source_code and "n_nuclides" in source_code):
        return ["-s", "small", "-l", "100", "-t", "4"]
    if "__XSBENCH_HEADER_H__" in source_code:
        return ["-s", "small", "-l", "100", "-t", "4"]
    return []


def _is_fatal_crash(rc: int, stdout: str, stderr: str, race_exit_code: int) -> bool:
    if rc == 0 or rc == race_exit_code:
        return False
    if rc < 0 or rc >= 128:
        return True
    combined = f"{stdout}\n{stderr}"
    if _FATAL_RUNTIME_ERROR_RE.search(combined):
        return True
    return False


def execute_instrumented_binary(
    binary_path: str | Path,
    config: PipelineConfig,
    num_runs: Optional[int] = None,
    omp_num_threads: Optional[int] = None,
    program_args: Optional[List[str]] = None,
    source_code: Optional[str] = None,
) -> ExecutionResult:
    """Execute a compiled binary linked with libdrace.so in an isolated working directory."""
    exe = os.path.abspath(str(binary_path))
    runs_count = num_runs if num_runs is not None else config.detector.runs_per_attempt
    threads = omp_num_threads if omp_num_threads is not None else config.detector.default_omp_num_threads
    drace_lib = os.path.abspath(config.compiler.drace_lib_path)

    cli_args: List[str] = list(program_args) if program_args is not None else (
        infer_program_cli_args(source_code) if source_code else []
    )

    runs: List[SingleRunExecution] = []
    any_timed_out = False
    any_crashed = False
    total_start = time.monotonic()

    env = os.environ.copy()
    env["OMP_TOOL_LIBRARIES"] = drace_lib
    env["OMP_NUM_THREADS"] = str(threads)

    for run_idx in range(1, runs_count + 1):
        with tempfile.TemporaryDirectory(prefix=f"phasec_exec_r{run_idx}_") as work_dir:
            t0 = time.monotonic()
            try:
                proc = subprocess.Popen(
                    [exe, *cli_args],
                    cwd=work_dir,
                    env=env,
                    stdout=subprocess.PIPE,
                    stderr=subprocess.PIPE,
                    text=True,
                    start_new_session=True,
                )
                try:
                    stdout, stderr = proc.communicate(timeout=config.detector.execution_timeout_sec)
                    dur = time.monotonic() - t0
                    rc = proc.returncode
                    crashed = _is_fatal_crash(rc, stdout, stderr, config.detector.race_exit_code)
                    sig_num = -rc if rc < 0 else (rc - 128 if rc >= 128 else None)
                    if crashed:
                        any_crashed = True
                    runs.append(
                        SingleRunExecution(
                            run_index=run_idx,
                            return_code=rc,
                            stdout=stdout,
                            stderr=stderr,
                            timed_out=False,
                            crashed=crashed,
                            signal_num=sig_num,
                            duration_sec=round(dur, 4),
                        )
                    )
                    # If a race is detected (exit code 80) or it crashed, we don't need redundant runs
                    if rc == config.detector.race_exit_code or crashed:
                        break
                except subprocess.TimeoutExpired:
                    try:
                        os.killpg(os.getpgid(proc.pid), signal.SIGKILL)
                    except ProcessLookupError:
                        pass
                    out_after, err_after = proc.communicate()
                    dur = time.monotonic() - t0
                    any_timed_out = True
                    runs.append(
                        SingleRunExecution(
                            run_index=run_idx,
                            return_code=-9,
                            stdout=out_after or "",
                            stderr=(err_after or "") + f"\nExecution timed out after {config.detector.execution_timeout_sec}s",
                            timed_out=True,
                            crashed=False,
                            signal_num=signal.SIGKILL,
                            duration_sec=round(dur, 4),
                        )
                    )
                    break
            except Exception as exc:
                dur = time.monotonic() - t0
                any_crashed = True
                runs.append(
                    SingleRunExecution(
                        run_index=run_idx,
                        return_code=-1,
                        stdout="",
                        stderr=f"Process execution failed: {exc}",
                        timed_out=False,
                        crashed=True,
                        signal_num=None,
                        duration_sec=round(dur, 4),
                    )
                )
                break

    total_dur = time.monotonic() - total_start
    return ExecutionResult(
        runs=runs,
        any_timed_out=any_timed_out,
        any_crashed=any_crashed,
        total_duration_sec=round(total_dur, 4),
    )

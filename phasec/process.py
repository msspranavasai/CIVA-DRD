"""Process-group execution shared by Phase A and Phase C without import cycles."""
from __future__ import annotations

import os
import signal
import subprocess
import tempfile
import time
from dataclasses import dataclass
from phasec.budget import bounded_timeout, progress


@dataclass
class ProcessOutput:
    returncode: int
    stdout: str
    stderr: str
    timed_out: bool = False
    output_limited: bool = False


def run_bounded(command, *, timeout, max_output_bytes, cwd=None, env=None):
    timeout = bounded_timeout(timeout)
    # Child output goes to disk rather than an unbounded communicate() buffer.
    # Poll and terminate the entire group when the combined output budget is hit.
    with tempfile.TemporaryFile() as out, tempfile.TemporaryFile() as err:
        proc = subprocess.Popen(command, cwd=cwd, env=env, stdout=out, stderr=err,
                                start_new_session=True)
        deadline = time.monotonic() + timeout
        timed_out = limited = False
        try:
            while proc.poll() is None:
                size = os.fstat(out.fileno()).st_size + os.fstat(err.fileno()).st_size
                limited = size > max_output_bytes
                timed_out = time.monotonic() >= deadline
                if limited or timed_out:
                    break
                time.sleep(0.02)
                progress()
        finally:
            # Also kill surviving descendants after their parent exits so they
            # cannot keep writing output or running after the attempt completes.
            try:
                os.killpg(proc.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
            proc.wait()
        limited |= os.fstat(out.fileno()).st_size + os.fstat(err.fileno()).st_size > max_output_bytes
        out.seek(0)
        stdout = out.read(max_output_bytes)
        err.seek(0)
        stderr = err.read(max(0, max_output_bytes-len(stdout)))
        return ProcessOutput(proc.returncode, stdout.decode(errors="replace"),
                             stderr.decode(errors="replace"), timed_out, limited)

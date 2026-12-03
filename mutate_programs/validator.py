import subprocess
import tempfile
from pathlib import Path

from .config import (
    CC,
    CXX,
    CFLAGS,
    CXXFLAGS,
    TIMEOUT,
)


def validate_source(source, original_path, model):
    original_path = Path(original_path)

    is_cpp = original_path.suffix.lower() in {
        ".cpp", ".cc", ".cxx"
    }

    compiler = CXX if is_cpp else CC
    flags = CXXFLAGS if is_cpp else CFLAGS

    with tempfile.TemporaryDirectory() as directory:

        temp_dir = Path(directory)

        source_path = temp_dir / original_path.name

        source_path.write_text(source)

        command = [
            compiler,
            "-fsyntax-only",
            "-I",
            str(original_path.parent.resolve()),
            *flags,
        ]

        if "openmp" in model.lower():
            command.append("-fopenmp")

        elif "pthread" in model.lower():
            command.append("-pthread")

        command.append(str(source_path))

        try:
            result = subprocess.run(
                command,
                capture_output=True,
                text=True,
                timeout=TIMEOUT,
            )

            return {
                "valid": result.returncode == 0,
                "returncode": result.returncode,
                "stdout": result.stdout,
                "stderr": result.stderr,
                "command": command,
            }

        except FileNotFoundError as exc:
            raise RuntimeError(
                f"Compiler not available: {compiler}"
            ) from exc

        except subprocess.TimeoutExpired:
            return {
                "valid": False,
                "returncode": None,
                "stderr": "Compilation timed out.",
                "command": command,
            }
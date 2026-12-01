"""Phase A and Phase B integration for the Phase C Multi-Agent Pipeline.

Incorporates Rupa's updated Phase A parallel region identifier (`PRI`) with full
OpenMP + Pthreads support from `CIVA_latest/pipeline/retrieve_parallel_region_ids.py`,
and Rupa's fixed Phase B comment cleaning from `CIVA_latest/pipeline/tv.py` that
preserves `//phase id:` annotations.
"""

from __future__ import annotations

import os
import re
import subprocess
import sys
import tempfile
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, List, Optional, Tuple

from phasec.models.schemas import PipelineConfig

PHASE_ID_COMMENT_RE = re.compile(r"//\s*phase\s+id\s*:\s*(\d+)", re.IGNORECASE)


@dataclass
class PhaseBPreparationResult:
    original_source: str
    phase_augmented_source: str
    cleaned_source: str
    phase_a_executed: bool
    phase_ids_found: List[int] = field(default_factory=list)
    line_to_phase_map: Dict[int, int] = field(default_factory=dict)
    phase_a_trace_log: str = ""
    phase_a_status: str = "NOT_RUN"
    warnings: List[str] = field(default_factory=list)


# Linux-only (glibc `_NP`) initializers that macOS spells without the suffix.
_DARWIN_COMPAT_MACROS = {
    "PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP": "PTHREAD_RECURSIVE_MUTEX_INITIALIZER",
    "PTHREAD_ERRORCHECK_MUTEX_INITIALIZER_NP": "PTHREAD_ERRORCHECK_MUTEX_INITIALIZER",
}


_PHASE_A_ABORT_HOOK = r"""
#include <signal.h>
#include <stdlib.h>

static void phase_a_abort_to_exit(int sig) {
    (void)sig;
    exit(134); /* runs atexit handlers, so the OMPT tool (pri.so) can flush its trace */
}

__attribute__((constructor)) static void phase_a_install_abort_hook(void) {
    signal(SIGABRT, phase_a_abort_to_exit);
}
"""


def platform_compat_flags(source_code: str) -> List[str]:
    """Compiler -D flags that let Linux-only pthread macros build on macOS.

    The benchmark source is never edited; the mapping is applied on the command line
    and only when compiling on macOS. Use the same flags for the Phase C compile.
    """
    if sys.platform != "darwin":
        return []
    return [
        f"-D{linux_name}={mac_name}"
        for linux_name, mac_name in _DARWIN_COMPAT_MACROS.items()
        if linux_name in source_code
    ]


def has_phase_id_annotations(source_code: str) -> bool:
    """Return True if the source already contains `//phase id:N` annotations."""
    return bool(PHASE_ID_COMMENT_RE.search(source_code))


def extract_line_phase_map(source_code: str) -> Tuple[List[int], Dict[int, int]]:
    """Extract ordered unique phase IDs and a 1-indexed line->phase_id mapping."""
    line_map: Dict[int, int] = {}
    phases_seen: List[int] = []
    for idx, line in enumerate(source_code.splitlines(), start=1):
        m = PHASE_ID_COMMENT_RE.search(line)
        if m:
            pid = int(m.group(1))
            line_map[idx] = pid
            if pid not in phases_seen:
                phases_seen.append(pid)
    return phases_seen, line_map


def clean_comments_preserve_phase_ids(source_code: str) -> str:
    """Strip non-phase comments while preserving `//phase id:N` comments (Rupa's Phase B fix)."""

    def replacer(match: re.Match[str]) -> str:
        s = match.group(0)
        if s.startswith("/"):
            if s.startswith("//phase id:") or PHASE_ID_COMMENT_RE.match(s):
                return s
            return " "
        return s

    pattern = re.compile(
        r'//.*?$|/\*.*?\*/|\'(?:\\.|[^\\\'])*\'|"(?:\\.|[^\\"])*"',
        re.DOTALL | re.MULTILINE,
    )
    cleaned_lines: List[str] = []
    for line in re.sub(pattern, replacer, source_code).splitlines():
        if line.strip():
            cleaned_lines.append(line.rstrip())
    return "\n".join(cleaned_lines) + "\n"


def format_source_preserve_phase_ids(
    source_code: str,
    clang_format_bin: str = "/opt/homebrew/opt/llvm/bin/clang-format",
) -> str:
    """Format C/C++ code with braces via clang-format while preserving `//phase id:N` comments."""
    if has_phase_id_annotations(source_code):
        return "\n".join(line.rstrip() for line in source_code.splitlines()) + "\n"

    # InsertBraces can break the loop association of OpenMP transformations
    # (P83: tile + collapse). Keep these already-valid loop nests intact.
    if re.search(r"^\s*#\s*pragma\s+omp\s+(?:tile|unroll)\b", source_code, re.MULTILINE):
        return source_code

    if not os.path.isfile(clang_format_bin) or not os.access(clang_format_bin, os.X_OK):
        return source_code

    try:
        res = subprocess.run(
            [clang_format_bin, "--style={InsertBraces: true}"],
            input=source_code,
            capture_output=True,
            text=True,
            timeout=5,
        )
        if res.returncode == 0 and res.stdout.strip():
            return res.stdout
    except Exception:
        pass
    return source_code


class PhaseAPriAnalyzer:
    """Adapted from Rupa's `PRI` class in `CIVA_latest/pipeline/retrieve_parallel_region_ids.py`.

    Supports both OpenMP (`PS`, `PE`, `WS`, `WE`, `EB`, `IB`) and Pthreads (`CS`, `TF`, `JN`)
    event traces emitted by `pri.so`.
    """

    def __init__(
        self,
        source_code: str,
        config: PipelineConfig,
        source_path: Optional[str | Path] = None,
    ):
        self.source_code = source_code
        self.config = config
        self.source_path = source_path
        self.trace_log = ""
        self.t0_list: List[str] = []
        self.t1_list: List[str] = []
        self.t2_list: List[str] = []
        self.t3_list: List[str] = []
        self.parallelRegions: Dict[int, List[Tuple[int, int]]] = {}
        self.parallelRegionCounter: int = 0
        # Outcome of the last run_phase_a() call, e.g. OK, COMPILE_FAILED,
        # COMPILE_TIMEOUT, EXECUTION_TIMEOUT, NO_TRACE_FILE, EMPTY_TRACE, NO_PHASES.
        self.status: str = "NOT_RUN"
        self.status_detail: str = ""

    def uses_pthreads(self) -> bool:
        has_omp = bool(re.search(r"#\s*pragma\s+omp\b", self.source_code))
        return ("pthread_create" in self.source_code) and not has_omp

    def _clean_source_lines(self) -> List[str]:
        """Blank out comments and string/char literals while preserving line count and `{`, `}`, `;`."""

        def blank(match: re.Match[str]) -> str:
            return re.sub(r"[^\n]", " ", match.group(0))

        pattern = re.compile(
            r'//.*?$|/\*.*?\*/|\'(?:\\.|[^\\\'])*\'|"(?:\\.|[^\\"])*"',
            re.DOTALL | re.MULTILINE,
        )
        cleaned = re.sub(pattern, blank, self.source_code)
        return cleaned.splitlines()

    def find_brace_block(self, start_idx: int, lines: Optional[List[str]] = None) -> int:
        if lines is None:
            lines = self._clean_source_lines()
        brace_stack: List[str] = []
        for idx in range(start_idx, len(lines)):
            for ch in lines[idx]:
                if ch == "{":
                    brace_stack.append("{")
                elif ch == "}":
                    if brace_stack:
                        brace_stack.pop()
                    if not brace_stack:
                        return idx + 1
        return -1

    def construct_block(self, line_num: int) -> Tuple[int, int]:
        lines = self._clean_source_lines()
        idx = max(0, line_num - 1)
        n = len(lines)

        while idx < n:
            stripped = lines[idx].strip()
            if not stripped:
                idx += 1
                continue
            if stripped.startswith("#"):
                while idx < n and lines[idx].rstrip().endswith("\\"):
                    idx += 1
                idx += 1
                continue
            break

        while idx < n:
            stripped = lines[idx].strip()
            if not stripped:
                idx += 1
                continue

            if stripped.startswith("#"):
                while idx < n and lines[idx].rstrip().endswith("\\"):
                    idx += 1
                idx += 1
                continue

            if "{" in stripped:
                end_line = self.find_brace_block(idx, lines)
                if end_line == -1:
                    end_line = min(len(lines), max(1, line_num))
                return (line_num, end_line)

            if re.match(r"^(for|while|if)\s*\(", stripped):
                paren_depth = 0
                while idx < n:
                    for ch in lines[idx]:
                        if ch == "(":
                            paren_depth += 1
                        elif ch == ")":
                            paren_depth -= 1
                    if paren_depth <= 0:
                        after_close = lines[idx][lines[idx].rfind(")") + 1 :].strip()
                        if "{" in after_close:
                            end_line = self.find_brace_block(idx, lines)
                            return (
                                line_num,
                                end_line if end_line != -1 else min(len(lines), max(1, line_num)),
                            )
                        elif after_close.endswith(";"):
                            return (line_num, idx + 1)
                        else:
                            idx += 1
                            break
                    idx += 1
                continue

            while idx < n and ";" not in lines[idx]:
                if "{" in lines[idx]:
                    end_line = self.find_brace_block(idx, lines)
                    return (
                        line_num,
                        end_line if end_line != -1 else min(len(lines), max(1, line_num)),
                    )
                idx += 1
            return (line_num, min(idx + 1, n))

        return (line_num, min(line_num, n))

    def _find_function_bounds(self) -> Dict[str, Tuple[int, int]]:
        lines = self.source_code.splitlines()
        func_re = re.compile(
            r"^\s*(?:static\s+|inline\s+)*(?:void|int|long|double|float|char|bool|unsigned|struct\s+\w+)\s*\*?\s*([A-Za-z_]\w*)\s*\([^;]*\)\s*\{"
        )
        keywords = {"if", "for", "while", "switch", "return", "sizeof"}
        bounds: Dict[str, Tuple[int, int]] = {}
        for idx, line in enumerate(lines, start=1):
            m = func_re.match(line)
            if m:
                fname = m.group(1)
                if fname not in keywords:
                    start, end = self.construct_block(idx)
                    if end >= start:
                        bounds[fname] = (start, end)
        return bounds

    def propagate_to_callees(
        self, phases: Optional[Dict[int, List[Tuple[int, int]]]] = None
    ) -> Dict[int, List[Tuple[int, int]]]:
        """Propagate phase IDs to helper functions called exclusively from a single phase (Rupa's algorithm)."""
        target = phases if phases is not None else self.parallelRegions
        lines = self.source_code.splitlines()
        func_defs = self._find_function_bounds()
        skip_funcs = {"main", "ompt_signal", "ompt_wait"}

        changed = True
        while changed:
            changed = False
            line_to_phases: Dict[int, set[int]] = {}
            for phase_id, intervals in target.items():
                for start_line, end_line in intervals:
                    for lno in range(start_line, end_line + 1):
                        line_to_phases.setdefault(lno, set()).add(phase_id)

            for func_name, (f_start, f_end) in func_defs.items():
                if func_name in skip_funcs:
                    continue
                if any(lno in line_to_phases for lno in range(f_start, f_end + 1)):
                    continue

                calling_phases: set[int] = set()
                conflict = False
                call_pattern = re.compile(r"\b" + re.escape(func_name) + r"\s*\(")
                for idx, line in enumerate(lines):
                    call_line = idx + 1
                    if f_start <= call_line <= f_end:
                        continue
                    clean = line.split("//", 1)[0]
                    if not call_pattern.search(clean):
                        continue
                    call_phases = line_to_phases.get(call_line, set())
                    if not call_phases:
                        conflict = True
                        break
                    calling_phases.update(call_phases)
                    if len(calling_phases) > 1:
                        conflict = True
                        break

                if not conflict and len(calling_phases) == 1:
                    phase_id = next(iter(calling_phases))
                    target.setdefault(phase_id, []).append((f_start, f_end))
                    changed = True

        return target

    def fetch(self) -> None:
        self.t0_list = []
        self.t1_list = []
        self.t2_list = []
        self.t3_list = []
        for raw in self.trace_log.splitlines():
            line = raw.strip()
            if not line or ":" not in line:
                continue
            prefix, rest = line.split(":", 1)
            events = [e.strip() for e in rest.rstrip(",").split(",") if e.strip()]
            if prefix.startswith("Thread 0"):
                self.t0_list = events
            elif prefix.startswith("Thread 1"):
                self.t1_list = events
            elif prefix.startswith("Thread 2"):
                self.t2_list = events
            elif prefix.startswith("Thread 3"):
                self.t3_list = events

    def analyze_pthreads(self, thread_zero_trace: Optional[str] = None) -> Dict[int, List[Tuple[int, int]]]:
        """Group consecutive CS/TF/JN events into create/join phases (Rupa's grouping)."""
        if thread_zero_trace is not None:
            tokens = [t.strip() for t in thread_zero_trace.split(",") if t.strip()]
        else:
            tokens = list(self.t0_list)
        func_bounds = self._find_function_bounds()
        main_start, main_end = func_bounds.get("main", (1, len(self.source_code.splitlines())))

        groups: List[Dict[str, List[int]]] = []
        for ev in tokens:
            key = ev.split("-", 1)[1] if "-" in ev else ev
            if len(key) < 3:
                continue
            kind, num = key[:2], key[2:]
            if kind not in ("CS", "JN", "TF") or not num.isdigit():
                continue
            line = int(num)
            if kind == "CS":
                if not groups or groups[-1]["jn"]:
                    groups.append({"cs": [], "jn": [], "tf": []})
                groups[-1]["cs"].append(line)
            elif kind == "JN" and groups:
                groups[-1]["jn"].append(line)
            elif kind == "TF" and groups:
                groups[-1]["tf"].append(line)

        if not groups:
            return {}

        self.parallelRegions = {}
        self.parallelRegionCounter = 0
        cursor = main_start
        seen_functions: set[int] = set()

        for g in groups:
            start_cs = min(g["cs"])
            # A thread that is never joined stays alive until main ends. Previously the
            # group ended at the create line, so code after pthread_create got a new
            # phase and was treated as ordered with the thread (P425 false negative).
            end_jn = max(g["jn"]) if g["jn"] else main_end
            if start_cs > cursor:
                self.parallelRegions.setdefault(self.parallelRegionCounter, []).append(
                    (cursor, start_cs - 1)
                )
                self.parallelRegionCounter += 1
            self.parallelRegions.setdefault(self.parallelRegionCounter, []).append(
                (start_cs, end_jn)
            )
            for tf in g["tf"]:
                if tf in seen_functions:
                    continue
                seen_functions.add(tf)
                f_start, f_end = self.construct_block(tf)
                span = (f_start, f_end)
                if span not in self.parallelRegions[self.parallelRegionCounter]:
                    self.parallelRegions[self.parallelRegionCounter].append(span)
            self.parallelRegionCounter += 1
            cursor = end_jn + 1

        if cursor <= main_end:
            self.parallelRegions.setdefault(self.parallelRegionCounter, []).append(
                (cursor, main_end)
            )

        return self.propagate_to_callees(self.parallelRegions)

    def analyze_openmp(self, thread_zero_trace: Optional[str] = None) -> Dict[int, List[Tuple[int, int]]]:
        """Analyze OpenMP OMPT trace (`PS`, `PE`, `EB`, `IB`, `WS`, `WE`) into phase spans."""
        if thread_zero_trace is not None and not self.t0_list:
            self.t0_list = [t.strip() for t in thread_zero_trace.split(",") if t.strip()]

        # Legacy trace fallback if trace contains `PL` instead of `PS`
        has_ps = any("PS" in tok for tok in self.t0_list)
        has_pl = any("PL" in tok for tok in self.t0_list)
        if has_pl and not has_ps:
            phases: Dict[int, List[Tuple[int, int]]] = {}
            current_phase = 0
            region_end = -1
            cursor = -1
            for tok in self.t0_list:
                m_pe = re.search(r"PE(\d+)", tok)
                m_bs = re.search(r"(?:BS|EB)(\d+)", tok)
                m_pl = re.search(r"PL(\d+)", tok)
                if m_pe:
                    pe_line = int(m_pe.group(1))
                    region_start, region_end = self.construct_block(pe_line)
                    current_phase += 1
                    cursor = region_start
                elif m_bs and cursor != -1:
                    bs_line = int(m_bs.group(1))
                    if bs_line > cursor and bs_line < region_end:
                        phases.setdefault(current_phase, []).append((cursor, bs_line - 1))
                        current_phase += 1
                        cursor = bs_line + 1
                elif m_pl and cursor != -1:
                    if cursor <= region_end:
                        phases.setdefault(current_phase, []).append((cursor, region_end))
                    cursor = -1
            self.parallelRegions = phases
            return self.propagate_to_callees(self.parallelRegions)

        self.parallelRegions = {}
        self.parallelRegionCounter = 0

        ps_pattern = re.compile(r"T0-PS(\d+)$")
        pe_pattern = re.compile(r"T0-PE(\d+)$")
        eb_pattern = re.compile(r"T0-EB(\d+)$")
        ib_pattern = re.compile(r"T0-IB(\d+)$")
        ws_pattern = re.compile(r"T0-WS(\d+)$")
        we_pattern = re.compile(r"T0-WE(\d+)$")

        all_ws_lines: Dict[int, set[str]] = {}
        for tid_label, tlist in [
            ("T0", self.t0_list),
            ("T1", self.t1_list),
            ("T2", self.t2_list),
            ("T3", self.t3_list),
        ]:
            for item in tlist:
                m = re.match(r"T\d+-WS(\d+)$", item)
                if m:
                    lno = int(m.group(1))
                    all_ws_lines.setdefault(lno, set()).add(tid_label)

        current_block_end: Optional[int] = None
        current_start: Optional[int] = None
        in_workshare = False
        ws_is_single = False
        ws_block_end: Optional[int] = None
        last_barrier_was_ws_end = False

        for event in self.t0_list:
            m_ps = ps_pattern.match(event)
            m_pe = pe_pattern.match(event)
            m_eb = eb_pattern.match(event)
            m_ib = ib_pattern.match(event)
            m_ws = ws_pattern.match(event)
            m_we = we_pattern.match(event)

            if m_ps:
                ps_line = int(m_ps.group(1))
                if ps_line == 0:
                    continue
                _, block_end = self.construct_block(ps_line)
                if block_end == -1:
                    continue
                current_block_end = block_end
                current_start = ps_line
                in_workshare = False
                last_barrier_was_ws_end = False

            elif m_ws and current_start is not None:
                ws_line = int(m_ws.group(1))
                if ws_line == 0:
                    continue
                if ws_line != current_start:
                    _, ws_end = self.construct_block(ws_line)
                    ws_block_end = ws_end if ws_end != -1 else None
                    threads_with_ws = all_ws_lines.get(ws_line, set())
                    ws_is_single = len(threads_with_ws) == 1
                    in_workshare = True
                    if ws_is_single and ws_line > current_start:
                        self.parallelRegions.setdefault(self.parallelRegionCounter, []).append(
                            (current_start, ws_line - 1)
                        )
                        self.parallelRegionCounter += 1
                        current_start = ws_line
                last_barrier_was_ws_end = False

            elif m_we and current_start is not None:
                in_workshare = False

            elif m_eb and current_start is not None:
                eb_line = int(m_eb.group(1))
                if eb_line == 0 or eb_line == current_start:
                    continue
                if eb_line >= current_start:
                    self.parallelRegions.setdefault(self.parallelRegionCounter, []).append(
                        (current_start, eb_line)
                    )
                    self.parallelRegionCounter += 1
                    current_start = eb_line + 1
                ws_is_single = False
                ws_block_end = None
                last_barrier_was_ws_end = False

            elif m_ib and current_start is not None:
                ib_line = int(m_ib.group(1))
                if ib_line == 0 or ib_line == current_start:
                    if ws_block_end is not None and not last_barrier_was_ws_end:
                        if ws_block_end >= current_start:
                            self.parallelRegions.setdefault(self.parallelRegionCounter, []).append(
                                (current_start, ws_block_end)
                            )
                            self.parallelRegionCounter += 1
                            current_start = ws_block_end + 1
                        ws_block_end = None
                        ws_is_single = False
                        last_barrier_was_ws_end = True
                    continue
                if current_block_end is not None and ib_line >= current_block_end:
                    continue
                if ib_line >= current_start:
                    self.parallelRegions.setdefault(self.parallelRegionCounter, []).append(
                        (current_start, ib_line)
                    )
                    self.parallelRegionCounter += 1
                    current_start = ib_line + 1
                ws_is_single = False
                ws_block_end = None
                last_barrier_was_ws_end = False

            elif m_pe and current_start is not None and current_block_end is not None:
                if current_start <= current_block_end:
                    self.parallelRegions.setdefault(self.parallelRegionCounter, []).append(
                        (current_start, current_block_end)
                    )
                    self.parallelRegionCounter += 1
                current_start = None
                current_block_end = None
                in_workshare = False
                ws_is_single = False
                ws_block_end = None
                last_barrier_was_ws_end = False

        if current_start is not None and current_block_end is not None:
            if current_start <= current_block_end:
                self.parallelRegions.setdefault(self.parallelRegionCounter, []).append(
                    (current_start, current_block_end)
                )
                self.parallelRegionCounter += 1

        return self.propagate_to_callees(self.parallelRegions)

    def augment_source_with_phases(self, phases: Dict[int, List[Tuple[int, int]]]) -> str:
        lines = self.source_code.splitlines()
        line_phase: Dict[int, int] = {}
        for pid, spans in phases.items():
            for start_l, end_l in spans:
                for lno in range(max(1, start_l), min(len(lines), end_l) + 1):
                    line_phase[lno] = pid

        out_lines: List[str] = []
        prev_continued = False
        for idx, line in enumerate(lines, start=1):
            stripped = line.strip()
            ends_with_backslash = stripped.endswith("\\")
            is_directive_or_cont = stripped.startswith("#") or prev_continued or ends_with_backslash
            if (
                idx in line_phase
                and stripped
                and not is_directive_or_cont
                and not PHASE_ID_COMMENT_RE.search(line)
            ):
                out_lines.append(f"{line} //phase id:{line_phase[idx]}")
            else:
                out_lines.append(line)
            prev_continued = ends_with_backslash
        return "\n".join(out_lines) + "\n"

    def run_phase_a(self) -> Tuple[str, str]:
        """Compile source with -g and pri.so, execute in an isolated tempdir, and return (augmented_source, trace_log)."""
        from phasec.tools.compiler import is_cpp_source
        from phasec.tools.executor import infer_program_cli_args

        pri_so = os.path.abspath(self.config.compiler.pri_lib_path)
        pri_dir = os.path.dirname(pri_so)
        omp_lib = self.config.compiler.omp_lib_dir
        use_cpp = is_cpp_source(self.source_code, self.source_path)
        compiler_bin = (
            self.config.compiler.cxx_compiler if use_cpp else self.config.compiler.c_compiler
        )
        drace_inc = self.config.compiler.drace_include_dir
        ext = ".cpp" if use_cpp else ".c"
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

        with tempfile.TemporaryDirectory(prefix="phasea_pri_") as tmpdir:
            src_file = os.path.join(tmpdir, f"prog{ext}")
            exe_file = os.path.join(tmpdir, "prog.out")
            with open(src_file, "w", encoding="utf-8") as f:
                f.write(self.source_code)
            # Phase A only: turn abort()/failed assert() into a normal exit so pri.so still
            # writes output_log.txt (it only flushes on a normal exit). Without this,
            # programs that abort near the end of main (P261, P303, P335) gave an empty
            # trace and no phase IDs. The benchmark source and the Phase C run are unchanged.
            abort_hook_file = os.path.join(tmpdir, f"phase_a_abort_hook{ext}")
            with open(abort_hook_file, "w", encoding="utf-8") as f:
                f.write(_PHASE_A_ABORT_HOOK)

            cmd = [
                compiler_bin,
                "-g",
                "-O0",
                "-fopenmp",
                *compat_warnings,
                *platform_compat_flags(self.source_code),
                f"-I{drace_inc}",
                src_file,
                abort_hook_file,
                pri_so,
                f"-L{omp_lib}",
                f"-Wl,-rpath,{omp_lib}",
                f"-Wl,-rpath,{pri_dir}",
                "-lpthread",
                "-lm",
                "-o",
                exe_file,
            ]
            # comp = subprocess.run(cmd, cwd=tmpdir, capture_output=True, text=True, timeout=15)
            compile_timeout = getattr(self.config.compiler, "phase_a_compile_timeout_sec", 120)
            try:
                comp = subprocess.run(
                    cmd, cwd=tmpdir, capture_output=True, text=True, timeout=compile_timeout
                )
            except subprocess.TimeoutExpired:
                # Previously uncaught: the exception aborted the whole program run.
                self.status = "COMPILE_TIMEOUT"
                self.status_detail = f"Phase A compile exceeded {compile_timeout}s"
                return self.source_code, f"COMPILE_TIMEOUT after {compile_timeout}s"
            if comp.returncode != 0:
                self.status = "COMPILE_FAILED"
                self.status_detail = comp.stderr.strip()[:2000]
                return self.source_code, f"COMPILE_FAILED: {comp.stderr}"

            env = os.environ.copy()
            env["OMP_TOOL_LIBRARIES"] = pri_so
            env["OMP_NUM_THREADS"] = str(self.config.detector.default_omp_num_threads)

            cli_args = infer_program_cli_args(self.source_code)
            try:
                run = subprocess.run(
                    [exe_file, *cli_args],
                    cwd=tmpdir,
                    env=env,
                    capture_output=True,
                    text=True,
                    timeout=self.config.detector.execution_timeout_sec,
                )
            except subprocess.TimeoutExpired:
                self.status = "EXECUTION_TIMEOUT"
                self.status_detail = (
                    f"Phase A run exceeded {self.config.detector.execution_timeout_sec}s"
                )
                return self.source_code, "EXECUTION_TIMEOUT"

            exit_note = f"exit code {run.returncode}"
            if run.returncode < 0 or run.returncode == 134:
                exit_note += " (program aborted/crashed; pri.so may not have flushed its trace)"

            log_path = os.path.join(tmpdir, "output_log.txt")
            if not os.path.exists(log_path):
                self.status = "NO_TRACE_FILE"
                self.status_detail = f"pri.so wrote no output_log.txt; {exit_note}"
                return self.source_code, ""

            with open(log_path, "r", encoding="utf-8") as f:
                self.trace_log = f.read()
            if not self.trace_log.strip():
                self.status = "EMPTY_TRACE"
                self.status_detail = f"output_log.txt is empty; {exit_note}"
                return self.source_code, self.trace_log

        self.fetch()
        if not self.t0_list and self.trace_log.splitlines():
            first_line = self.trace_log.splitlines()[0]
            if ":" in first_line:
                self.t0_list = [
                    e.strip()
                    for e in first_line.split(":", 1)[1].rstrip(",").split(",")
                    if e.strip()
                ]

        if not self.t0_list:
            self.status = "EMPTY_TRACE"
            self.status_detail = "trace has no Thread 0 events"
            return self.source_code, self.trace_log

        if self.uses_pthreads():
            phases = self.analyze_pthreads()
        else:
            phases = self.analyze_openmp()

        if not phases:
            self.status = "NO_PHASES"
            self.status_detail = "trace parsed but no create/join or parallel-region events matched"
            return self.source_code, self.trace_log

        self.status = "OK"
        return self.augment_source_with_phases(phases), self.trace_log


def prepare_phase_b_input(
    source_code: str,
    config: PipelineConfig,
    force_phase_a: bool = False,
    source_path: Optional[str | Path] = None,
) -> PhaseBPreparationResult:
    """Prepare Phase B source code from either raw C/C++ source or already phase-augmented source."""
    warnings: List[str] = []
    phase_a_executed = False
    trace_log = ""

    phase_a_status = "NOT_RUN"
    already_augmented = has_phase_id_annotations(source_code)
    working_source = source_code

    if (not already_augmented and config.phase_b.auto_run_phase_a_if_unaugmented) or force_phase_a:
        if config.phase_b.format_with_braces:
            working_source = format_source_preserve_phase_ids(
                working_source, config.compiler.clang_format
            )
        analyzer = PhaseAPriAnalyzer(working_source, config, source_path=source_path)
        augmented, trace_log = analyzer.run_phase_a()
        phase_a_executed = True
        phase_a_status = analyzer.status
        if has_phase_id_annotations(augmented):
            working_source = augmented
        else:
            if phase_a_status == "OK":
                phase_a_status = "NO_PHASES"
            warnings.append(
                f"Phase A failed ({phase_a_status}: {analyzer.status_detail[:300]}). "
                "No //phase id:N annotations were produced; defaulting unannotated regions to "
                "phase 1 (OpenMP) or phase 0 (Pthreads)."
            )

    if config.phase_b.clean_comments:
        cleaned = clean_comments_preserve_phase_ids(working_source)
    else:
        cleaned = working_source

    phase_ids, line_map = extract_line_phase_map(cleaned)

    return PhaseBPreparationResult(
        original_source=source_code,
        phase_augmented_source=working_source,
        cleaned_source=cleaned,
        phase_a_executed=phase_a_executed,
        phase_ids_found=phase_ids,
        line_to_phase_map=line_map,
        phase_a_trace_log=trace_log,
        phase_a_status=phase_a_status,
        warnings=warnings,
    )

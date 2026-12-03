"""Authoritative specification and parser for the drace_c.h instrumentation API."""

from __future__ import annotations

import re
from dataclasses import dataclass
from typing import Dict, List, Set

DRACE_HEADER_NAME = "drace_c.h"
DRACE_HEADER_INCLUDE = '#include "drace_c.h"'

# Memory event logging APIs accepting 4 arguments: (void* addr, int tid, int phase, int callID)
DRACE_MEMORY_FUNCTIONS: Dict[str, int] = {
    "drace_read": 4,
    "drace_write": 4,
    "drace_atomic_read": 4,
    "drace_atomic_write": 4,
}

# Helper APIs accepting 0 arguments
DRACE_HELPER_FUNCTIONS: Dict[str, int] = {
    "drace_tid": 0,
}

DRACE_API_FUNCTIONS: Dict[str, int] = {
    **DRACE_MEMORY_FUNCTIONS,
    **DRACE_HELPER_FUNCTIONS,
}

ALLOWED_DRACE_FUNCTIONS: Set[str] = set(DRACE_API_FUNCTIONS.keys())


@dataclass
class DraceCallSite:
    func_name: str
    args: List[str]
    line_number: int
    raw_call: str

    @property
    def is_memory_event(self) -> bool:
        return self.func_name in DRACE_MEMORY_FUNCTIONS

    @property
    def expected_arg_count(self) -> int:
        return DRACE_API_FUNCTIONS.get(self.func_name, -1)


def _split_top_level_args(arg_str: str) -> List[str]:
    """Split a C function call argument string on top-level commas."""
    s = arg_str.strip()
    if not s:
        return []
    args: List[str] = []
    cur: List[str] = []
    depth_paren = 0
    depth_bracket = 0
    depth_brace = 0
    in_str: str | None = None
    escape = False

    for ch in s:
        if escape:
            cur.append(ch)
            escape = False
            continue
        if ch == "\\":
            cur.append(ch)
            escape = True
            continue
        if in_str:
            cur.append(ch)
            if ch == in_str:
                in_str = None
            continue
        if ch in ('"', "'"):
            in_str = ch
            cur.append(ch)
            continue
        if ch == "(":
            depth_paren += 1
            cur.append(ch)
        elif ch == ")":
            depth_paren = max(0, depth_paren - 1)
            cur.append(ch)
        elif ch == "[":
            depth_bracket += 1
            cur.append(ch)
        elif ch == "]":
            depth_bracket = max(0, depth_bracket - 1)
            cur.append(ch)
        elif ch == "{":
            depth_brace += 1
            cur.append(ch)
        elif ch == "}":
            depth_brace = max(0, depth_brace - 1)
            cur.append(ch)
        elif ch == "," and depth_paren == 0 and depth_bracket == 0 and depth_brace == 0:
            args.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)

    if cur:
        args.append("".join(cur).strip())
    return args


_DRACE_IDENT_RE = re.compile(r"\b(drace_[A-Za-z0-9_]*)\s*\(")


def extract_drace_calls(source_code: str) -> List[DraceCallSite]:
    """Extract all `drace_*` call sites (both valid and invalid/hallucinated) from C source."""
    calls: List[DraceCallSite] = []
    lines = source_code.splitlines()

    for line_idx, line in enumerate(lines, start=1):
        # Strip inline // comments before scanning for calls
        code_part = line.split("//", 1)[0]
        for match in _DRACE_IDENT_RE.finditer(code_part):
            func_name = match.group(1)
            open_paren_idx = match.end() - 1
            depth = 0
            end_paren_idx = -1
            for i in range(open_paren_idx, len(code_part)):
                if code_part[i] == "(":
                    depth += 1
                elif code_part[i] == ")":
                    depth -= 1
                    if depth == 0:
                        end_paren_idx = i
                        break
            if end_paren_idx != -1:
                inner = code_part[open_paren_idx + 1 : end_paren_idx]
                raw_call = code_part[match.start() : end_paren_idx + 1]
                args = _split_top_level_args(inner)
                calls.append(
                    DraceCallSite(
                        func_name=func_name,
                        args=args,
                        line_number=line_idx,
                        raw_call=raw_call,
                    )
                )
    return calls


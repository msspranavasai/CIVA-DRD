"""Opt-in Phase B to original line mapping that tolerates two formatting changes.

Upstream `build_source_line_map` gives up when any token differs. On the saved
runs that happened for 32 detected races, from two harmless clang-format edits:

* a long string literal split into adjacent literals (`"ab"` -> `"a" "b"`),
  which C and C++ treat as one literal;
* duplicate `#include` lines removed (and includes sorted).

This version merges adjacent plain string literals before comparing and
compares `#include` lines as a set. Any other token difference still makes
the map unavailable, as upstream does. Enabled by `fixes.location_mapping_v2`.
"""
from __future__ import annotations

from contextlib import contextmanager
from dataclasses import dataclass
from unittest.mock import patch


@dataclass(frozen=True)
class _Token:
    value: str
    line: int
    end_line: int


def _plain_string(value):
    return len(value) >= 2 and value[0] == '"' and value[-1] == '"'


def _program_tokens(source):
    from phasec.source import source_tokens
    tokens = source_tokens(source)
    by_line = {}
    for t in tokens:
        by_line.setdefault(t.line, []).append(t.value)
    includes = {line for line, values in by_line.items() if values[:2] == ["#", "include"]}
    include_set = {tuple(by_line[line]) for line in includes}
    merged = []
    for t in tokens:
        if t.line in includes or t.value in {"{", "}"}:
            continue
        if merged and _plain_string(t.value) and _plain_string(merged[-1].value):
            last = merged[-1]
            merged[-1] = _Token(last.value[:-1] + t.value[1:], last.line, t.end_line)
        else:
            merged.append(_Token(t.value, t.line, t.end_line))
    return merged, include_set


def build_source_line_map_v2(original, prepared):
    from phasec.source import build_source_line_map
    mapping, status = build_source_line_map(original, prepared)
    if status == "exact_tokens":
        return mapping, status
    before, inc_before = _program_tokens(original)
    after, inc_after = _program_tokens(prepared)
    if inc_before != inc_after or len(before) != len(after) or any(a.value != b.value for a, b in zip(before, after)):
        return {}, status
    lines = {}
    for raw, clean in zip(before, after):
        raw_span = raw.end_line - raw.line
        clean_span = clean.end_line - clean.line
        if raw_span == clean_span:
            for offset in range(clean_span + 1):
                lines.setdefault(clean.line + offset, set()).add(raw.line + offset)
        else:
            for c in range(clean.line, clean.end_line + 1):
                lines.setdefault(c, set()).update(range(raw.line, raw.end_line + 1))
    return {line: sorted(origins) for line, origins in lines.items()}, "equivalent_tokens"


@contextmanager
def location_mapping(config):
    if not config.fixes.location_mapping_v2:
        yield
        return
    from phasec import locations
    with patch.object(locations, "build_source_line_map", build_source_line_map_v2):
        yield

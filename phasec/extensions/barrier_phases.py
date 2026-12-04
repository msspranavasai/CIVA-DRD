"""Opt-in OpenMP phase splitting that places worksharing barriers at the construct end.

OMPT reports the implicit barrier of a worksharing construct (`single`, `for`,
`sections`) with the line of the construct's pragma. Upstream `analyze_openmp`
splits the phase at that line, so the construct body lands in the *next*
phase. Two consequences:

* `for nowait` + `single` (DRB013): the single body is moved after a barrier
  that does not exist before it, so a real race with the loop is never
  compared (false negative).
* `for` with its barrier: the loop body is grouped with code *after* the
  barrier, so accesses that are ordered by that barrier are compared
  (possible false positive).

This version changes only where barriers fall:

* an implicit barrier reported at the start line of a worksharing construct
  is placed after that construct's body;
* a phase is never split when a `single` begins, because entering a
  `single` is not a barrier.

All other events (`PS`, `PE`, `EB`) are handled as upstream does. Enabled
by `fixes.worksharing_barrier_at_end`.
"""
from __future__ import annotations

import re
from typing import Dict, List, Optional, Tuple

_PS = re.compile(r"T0-PS(\d+)$")
_PE = re.compile(r"T0-PE(\d+)$")
_EB = re.compile(r"T0-EB(\d+)$")
_IB = re.compile(r"T0-IB(\d+)$")
_WS = re.compile(r"T0-WS(\d+)$")


def analyze_openmp(self, thread_zero_trace: Optional[str] = None) -> Dict[int, List[Tuple[int, int]]]:
    from phasec.integrations.phase_b import PhaseAPriAnalyzer

    if thread_zero_trace is not None and not self.t0_list:
        self.t0_list = [t.strip() for t in thread_zero_trace.split(",") if t.strip()]
    # Legacy `PL` traces keep the upstream algorithm.
    if any("PL" in t for t in self.t0_list) and not any("PS" in t for t in self.t0_list):
        return PhaseAPriAnalyzer.analyze_openmp(self, thread_zero_trace)

    self.parallelRegions = {}
    self.parallelRegionCounter = 0
    phases = self.parallelRegions

    def close(start: int, end: int) -> None:
        if end >= start:
            phases.setdefault(self.parallelRegionCounter, []).append((start, end))
            self.parallelRegionCounter += 1

    block_end: Optional[int] = None
    start: Optional[int] = None
    region_line: Optional[int] = None
    construct_end: Dict[int, int] = {}  # worksharing pragma line -> end of its body

    for event in self.t0_list:
        m_ps, m_pe = _PS.match(event), _PE.match(event)
        m_eb, m_ib, m_ws = _EB.match(event), _IB.match(event), _WS.match(event)
        if m_ps:
            line = int(m_ps.group(1))
            if line == 0:
                continue
            _, end = self.construct_block(line)
            if end == -1:
                continue
            start, block_end, region_line = line, end, line
            construct_end = {}
        elif m_ws and start is not None:
            line = int(m_ws.group(1))
            if line and line != region_line:
                _, end = self.construct_block(line)
                if end != -1:
                    construct_end[line] = end
        elif m_eb and start is not None:
            line = int(m_eb.group(1))
            if line == 0 or line == start:
                continue
            if line >= start:
                close(start, line)
                start = line + 1
        elif m_ib and start is not None:
            line = int(m_ib.group(1))
            if line == 0 or line == region_line:
                continue  # the region's own closing barrier
            barrier = construct_end.get(line, line)
            if block_end is not None and barrier >= block_end:
                continue
            if barrier >= start:
                close(start, barrier)
                start = barrier + 1
        elif m_pe and start is not None and block_end is not None:
            close(start, block_end)
            start = block_end = region_line = None
            construct_end = {}

    if start is not None and block_end is not None:
        close(start, block_end)
    return self.propagate_to_callees(self.parallelRegions)

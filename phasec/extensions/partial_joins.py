"""Opt-in partial-join grouping from the supplied Phase C ZIP."""
from typing import Dict,List,Tuple,Set,Optional
import re

def analyze_pthreads(self, thread_zero_trace: Optional[str] = None) -> Dict[int, List[Tuple[int, int]]]:
        """Group consecutive CS/TF/JN events into create/join phases (Rupa's grouping)."""
        if thread_zero_trace is not None:
            tokens = [t.strip() for t in thread_zero_trace.split(",") if t.strip()]
        else:
            tokens = list(self.t0_list)
        func_bounds = self._find_function_bounds()
        main_start, main_end = func_bounds.get("main", (1, len(self.source_code.splitlines())))

        groups: List[Dict[str, List[int]]] = []
        # ZIP update: do not split phases while any earlier worker is unjoined.
        running = 0
        for ev in tokens:
            key = ev.split("-", 1)[1] if "-" in ev else ev
            if len(key) < 3:
                continue
            kind, num = key[:2], key[2:]
            if kind not in ("CS", "JN", "TF") or not num.isdigit():
                continue
            line = int(num)
            if kind == "CS":
                if not groups or (groups[-1]["jn"] and running == 0):
                    groups.append({"cs": [], "jn": [], "tf": []})
                groups[-1]["cs"].append(line)
                running += 1
            elif kind == "JN" and groups:
                groups[-1]["jn"].append(line)
                running = max(0, running - 1)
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
            # Partial joins leave other workers live through the end of main.
            end_jn = max(g["jn"]) if g["jn"] and len(g["jn"]) >= len(g["cs"]) else main_end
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

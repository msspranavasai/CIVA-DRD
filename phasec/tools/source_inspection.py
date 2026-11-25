"""Deterministic C/C++/OpenMP/Pthreads source inspection and reference instrumentation."""

from __future__ import annotations

import re
from typing import Dict, List, Optional, Set, Tuple

from phasec.integrations.instrumentation_api import (
    DRACE_HEADER_INCLUDE,
    extract_drace_calls,
)
from phasec.integrations.phase_b import PHASE_ID_COMMENT_RE, extract_line_phase_map
from phasec.models.schemas import (
    ConcurrencyModel,
    MemoryAccessCandidate,
    ParallelRegionSpan,
    ProgramContextReport,
)

_C_KEYWORDS: Set[str] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "inline", "int", "long", "register", "restrict", "return", "short",
    "signed", "sizeof", "static", "struct", "switch", "typedef", "union",
    "unsigned", "void", "volatile", "while", "NULL", "true", "false",
    "bool", "size_t", "uint64_t", "int64_t", "uint32_t", "int32_t",
}

_SYNC_TYPES: Set[str] = {
    "pthread_t",
    "pthread_mutex_t",
    "pthread_cond_t",
    "pthread_barrier_t",
    "pthread_rwlock_t",
    "sem_t",
    "omp_lock_t",
    "omp_nest_lock_t",
    "omp_event_handle_t",
}

_SYNC_FUNCS: Set[str] = {
    "pthread_create",
    "pthread_join",
    "pthread_mutex_init",
    "pthread_mutex_lock",
    "pthread_mutex_trylock",
    "pthread_mutex_unlock",
    "pthread_mutex_destroy",
    "pthread_cond_init",
    "pthread_cond_wait",
    "pthread_cond_timedwait",
    "pthread_cond_signal",
    "pthread_cond_broadcast",
    "pthread_cond_destroy",
    "pthread_barrier_init",
    "pthread_barrier_wait",
    "pthread_barrier_destroy",
    "sem_init",
    "sem_wait",
    "sem_trywait",
    "sem_timedwait",
    "sem_post",
    "sem_destroy",
    "omp_init_lock",
    "omp_set_lock",
    "omp_unset_lock",
    "omp_test_lock",
    "omp_destroy_lock",
    "omp_init_nest_lock",
    "omp_set_nest_lock",
    "omp_unset_nest_lock",
    "omp_test_nest_lock",
    "omp_destroy_nest_lock",
    "omp_get_thread_num",
    "omp_get_num_threads",
    "omp_fulfill_event",
    "ompt_signal",
    "ompt_wait",
    "OMPT_SIGNAL",
    "OMPT_WAIT",
    "fflush",
    "assert",
    "exit",
    "malloc",
    "calloc",
    "free",
    "spin_all",
    "__sync_fetch_and_add",
    "drace_read",
    "drace_write",
    "drace_atomic_read",
    "drace_atomic_write",
    "drace_tid",
}


def _strip_win32_blocks(source_code: str) -> str:
    """Remove `#ifdef _WIN32 ... (#else | #endif)` dead code blocks before concurrency detection."""
    return re.sub(
        r"#\s*(?:ifdef\s+_WIN32|if\s+defined\s*\(\s*_*WIN32\s*\)).*?(?=#\s*(?:else|endif))",
        "",
        source_code,
        flags=re.DOTALL,
    )


def detect_concurrency_model(source_code: str) -> ConcurrencyModel:
    active_code = _strip_win32_blocks(source_code)
    has_omp = bool(
        re.search(
            r"#\s*pragma\s+omp\b|\bomp_set_lock\b|\bomp_set_nest_lock\b|\bomp_get_thread_num\b",
            active_code,
        )
    )
    has_pthread = bool(
        re.search(
            r"\bpthread_create\b|\bpthread_mutex_lock\b|\bpthread_barrier_wait\b",
            active_code,
        )
    )
    if has_omp and not has_pthread:
        return ConcurrencyModel.OPENMP
    if has_omp and has_pthread:
        # Check if `#pragma omp` is actually used; LLVM OpenMP headers include `<pthread.h>`
        if re.search(r"#\s*pragma\s+omp\b", active_code):
            return ConcurrencyModel.OPENMP
        return ConcurrencyModel.HYBRID
    if has_pthread:
        return ConcurrencyModel.PTHREADS
    return ConcurrencyModel.SERIAL


def _has_semicolon_outside_parens(code: str) -> bool:
    paren_depth = 0
    for ch in code:
        if ch == "(":
            paren_depth += 1
        elif ch == ")":
            paren_depth = max(0, paren_depth - 1)
        elif ch == ";" and paren_depth == 0:
            return True
    return False


def _find_matching_brace_line(lines: List[str], start_line: int) -> int:
    depth = 0
    found_open = False
    for idx in range(max(0, start_line - 1), len(lines)):
        code = lines[idx].split("//", 1)[0]
        stripped = code.strip()
        for ch in code:
            if ch == "{":
                depth += 1
                found_open = True
            elif ch == "}":
                depth -= 1
                if found_open and depth <= 0:
                    return idx + 1
        if (
            not found_open
            and _has_semicolon_outside_parens(code)
            and not stripped.startswith("#")
            and not re.match(r"^(?:for|while|if)\s*\(", stripped)
        ):
            return idx + 1
    return min(len(lines), start_line)


def _extract_clause_vars(pragma_text: str, clause_names: Tuple[str, ...]) -> Set[str]:
    """Extract variable names from OpenMP clauses like `private(a, b)`, `reduction(+: sum)`."""
    found: Set[str] = set()
    pattern = re.compile(
        r"\b(?:" + "|".join(clause_names) + r")\s*\(([^)]*)\)"
    )
    for m in pattern.finditer(pragma_text):
        inner = m.group(1)
        # For `reduction(+: a, b)` or `linear(j:1)`, handle `:`
        if ":" in inner:
            parts = inner.split(":")
            # In `reduction(task, + : a, b)` or `reduction(+ : a)`, vars are after the last `:`
            # In `linear(j : 1)`, var is before `:` if after `:` is a number
            rhs = parts[-1].strip()
            if re.match(r"^\d+$", rhs):
                inner = parts[0]
            else:
                inner = rhs
        for tok in re.findall(r"\b([A-Za-z_]\w*)\b", inner):
            if tok not in _C_KEYWORDS and tok != "task" and tok != "inscan":
                found.add(tok)
    return found


def _collect_full_pragma(lines: List[str], one_based_line: int) -> Tuple[str, int]:
    """Collect a `#pragma omp ...` directive across backslash continuation lines.

    Returns `(combined_pragma_text, last_pragma_line_1based)`.
    """
    parts: List[str] = []
    idx = one_based_line - 1
    while idx < len(lines):
        raw = lines[idx].split("//", 1)[0].rstrip()
        if raw.endswith("\\"):
            parts.append(raw[:-1].strip())
            idx += 1
        else:
            parts.append(raw.strip())
            break
    return " ".join(parts), idx + 1


def _extract_globals_and_locals(source_code: str) -> Tuple[List[str], List[str], Set[str], Set[str]]:
    """Return `(shared_candidate_vars, private_local_vars, sync_or_spin_vars, threadprivate_vars)`."""
    lines = source_code.splitlines()
    concurrency_model = detect_concurrency_model(source_code)
    brace_depth = 0
    in_omp_parallel_depth: Optional[int] = None

    shared_vars: List[str] = []
    private_vars: List[str] = []
    sync_vars: Set[str] = set()
    threadprivate_vars: Set[str] = set()
    explicit_omp_shared: Set[str] = set()

    # First pass: collect `#pragma omp threadprivate(...)`, `shared(...)` clauses, and OMPT signal/wait vars
    idx = 0
    while idx < len(lines):
        code = lines[idx].split("//", 1)[0].strip()
        for m_ompt in re.finditer(
            r"\b(?:OMPT_SIGNAL|OMPT_WAIT|ompt_signal|ompt_wait)\s*\(\s*&?\s*([A-Za-z_]\w*)",
            code,
        ):
            sync_vars.add(m_ompt.group(1))
        if re.match(r"^#\s*pragma\s+omp\b", code):
            full_pragma, last_l = _collect_full_pragma(lines, idx + 1)
            if re.search(r"#\s*pragma\s+omp\s+threadprivate\b", full_pragma):
                for m in re.finditer(r"threadprivate\s*\(([^)]*)\)", full_pragma):
                    for tok in re.findall(r"\b([A-Za-z_]\w*)\b", m.group(1)):
                        threadprivate_vars.add(tok)
            explicit_omp_shared.update(_extract_clause_vars(full_pragma, ("shared", "lastprivate")))
            idx = last_l
            continue
        idx += 1

    decl_re = re.compile(
        r"^\s*(?P<static>static\s+)?(?P<volatile>volatile\s+)?(?P<type>(?:unsigned\s+|signed\s+)?(?:int|long|short|char|float|double|bool|size_t|FTYPE|fp|pthread_\w+_t|sem_t|omp_\w+_t))\s+(?P<rest>[^;()]+);"
    )
    for_init_re = re.compile(
        r"\bfor\s*\(\s*(?:int|long|unsigned|size_t)\s+([A-Za-z_]\w*)\s*="
    )
    func_param_re = re.compile(
        r"^\s*(?:static\s+|inline\s+)*(?:void|int|long|double|float|char|bool|unsigned)\s*\*?\s*([A-Za-z_]\w*)\s*\((?P<params>[^;{}]*)\)\s*\{"
    )

    pending_omp_parallel = False
    for line in lines:
        code = line.split("//", 1)[0]
        stripped = code.strip()
        if re.match(r"^#\s*pragma\s+omp\s+parallel\b", stripped):
            pending_omp_parallel = True
        if stripped.startswith("#"):
            continue

        for ch in code:
            if ch == "{":
                brace_depth += 1
                if pending_omp_parallel and in_omp_parallel_depth is None:
                    in_omp_parallel_depth = brace_depth
                    pending_omp_parallel = False
            elif ch == "}":
                if in_omp_parallel_depth is not None and brace_depth == in_omp_parallel_depth:
                    in_omp_parallel_depth = None
                brace_depth = max(0, brace_depth - 1)

        m_func = func_param_re.match(code)
        if m_func:
            params = m_func.group("params")
            for p in params.split(","):
                p_tokens = re.findall(r"[A-Za-z_]\w*", p)
                if len(p_tokens) >= 2:
                    pname = p_tokens[-1]
                    if pname not in private_vars:
                        private_vars.append(pname)

        for m_for in for_init_re.finditer(code):
            iv = m_for.group(1)
            if iv not in private_vars:
                private_vars.append(iv)

        m_decl = decl_re.match(code)
        if m_decl:
            is_static = bool(m_decl.group("static"))
            is_vol = bool(m_decl.group("volatile"))
            vtype = m_decl.group("type").strip()
            rest = m_decl.group("rest")
            for part in rest.split(","):
                lhs = part.split("=", 1)[0].strip()
                m_name = re.match(r"^\*?\s*([A-Za-z_]\w*)", lhs)
                if not m_name:
                    continue
                vname = m_name.group(1)
                if vname in _C_KEYWORDS:
                    continue
                if vname in threadprivate_vars:
                    if vname not in private_vars:
                        private_vars.append(vname)
                    continue
                if vtype in _SYNC_TYPES or is_vol:
                    sync_vars.add(vname)
                elif brace_depth == 0 or is_static:
                    if vname not in shared_vars:
                        shared_vars.append(vname)
                elif (
                    concurrency_model == ConcurrencyModel.OPENMP
                    and in_omp_parallel_depth is None
                    and not pending_omp_parallel
                ):
                    # In OpenMP, function-local variables declared BEFORE `#pragma omp parallel`
                    # are shared by default inside `#pragma omp parallel` (unless privatized by clauses).
                    if vname not in shared_vars:
                        shared_vars.append(vname)
                else:
                    if vname not in private_vars:
                        private_vars.append(vname)

    for sv in sorted(explicit_omp_shared):
        if sv not in threadprivate_vars and sv not in sync_vars and sv not in shared_vars:
            shared_vars.append(sv)

    return shared_vars, private_vars, sync_vars, threadprivate_vars


def _build_omp_line_private_map(lines: List[str], threadprivate_vars: Set[str]) -> Dict[int, Set[str]]:
    """Map each 1-based line number to the set of variables that are private on that line due to OpenMP clauses or `#pragma omp for` loop headers."""
    line_privates: Dict[int, Set[str]] = {}
    for lno in range(1, len(lines) + 1):
        if threadprivate_vars:
            line_privates[lno] = set(threadprivate_vars)

    idx = 0
    while idx < len(lines):
        line_num = idx + 1
        code = lines[idx].split("//", 1)[0].strip()
        if re.match(r"^#\s*pragma\s+omp\b", code):
            full_pragma, last_pragma_line = _collect_full_pragma(lines, line_num)
            end_l = _find_matching_brace_line(lines, last_pragma_line + 1)
            clause_privs = _extract_clause_vars(
                full_pragma,
                ("private", "firstprivate", "reduction", "in_reduction", "linear"),
            )
            # If this is a worksharing/simd loop (`#pragma omp for`, `#pragma omp parallel for`, `#pragma omp simd`, `#pragma omp loop`, `#pragma omp taskloop`),
            # the immediately associated `for (iv = ...)` loop variable(s) are private.
            if re.search(r"#\s*pragma\s+omp\s+(?:parallel\s+)?(?:for|simd|loop|taskloop)\b", full_pragma):
                m_col = re.search(r"\bcollapse\s*\(\s*(\d+)\s*\)", full_pragma)
                collapse_count = int(m_col.group(1)) if m_col else 1
                found_loops = 0
                for scan_l in range(last_pragma_line + 1, min(len(lines), end_l) + 1):
                    scan_code = lines[scan_l - 1].split("//", 1)[0]
                    m_for_iv = re.search(
                        r"\bfor\s*\(\s*(?:(?:int|long|unsigned|size_t)\s+)?([A-Za-z_]\w*)\s*=",
                        scan_code,
                    )
                    if m_for_iv:
                        clause_privs.add(m_for_iv.group(1))
                        found_loops += 1
                        if found_loops >= collapse_count:
                            break

            if clause_privs:
                for lno in range(line_num, min(len(lines), end_l) + 1):
                    line_privates.setdefault(lno, set()).update(clause_privs)
            idx = last_pragma_line
            continue
        idx += 1

    return line_privates


def inspect_program_source(
    source_code: str,
    program_id: str = "program",
) -> ProgramContextReport:
    """Perform deterministic static inspection of C/C++/OpenMP/Pthreads source code."""
    lines = source_code.splitlines()
    concurrency_model = detect_concurrency_model(source_code)

    headers: List[str] = []
    for line in lines:
        m = re.match(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', line)
        if m:
            headers.append(m.group(1))

    phase_ids, line_to_phase = extract_line_phase_map(source_code)
    shared_vars, private_vars, sync_vars, threadprivate_vars = _extract_globals_and_locals(source_code)
    omp_line_privates = _build_omp_line_private_map(lines, threadprivate_vars)

    parallel_regions: List[ParallelRegionSpan] = []
    sync_constructs: List[str] = []

    idx = 0
    while idx < len(lines):
        line_num = idx + 1
        code = lines[idx].split("//", 1)[0].strip()
        if re.match(r"^#\s*pragma\s+omp\s+parallel\b", code):
            full_pragma, last_p = _collect_full_pragma(lines, line_num)
            end_l = _find_matching_brace_line(lines, last_p + 1)
            pids = sorted({line_to_phase[l] for l in range(line_num, end_l + 1) if l in line_to_phase})
            parallel_regions.append(
                ParallelRegionSpan(
                    construct_type="omp_parallel",
                    start_line=line_num,
                    end_line=end_l,
                    phase_ids=pids or [1],
                    clauses=re.findall(
                        r"\b(num_threads|private|firstprivate|lastprivate|shared|reduction|ordered)\b",
                        full_pragma,
                    ),
                )
            )
        elif re.match(r"^#\s*pragma\s+omp\s+task(?:loop)?\b", code):
            full_pragma, last_p = _collect_full_pragma(lines, line_num)
            end_l = _find_matching_brace_line(lines, last_p + 1)
            pids = sorted({line_to_phase[l] for l in range(line_num, end_l + 1) if l in line_to_phase})
            parallel_regions.append(
                ParallelRegionSpan(
                    construct_type="omp_task",
                    start_line=line_num,
                    end_line=end_l,
                    phase_ids=pids or [1 if concurrency_model == ConcurrencyModel.OPENMP else 0],
                    clauses=re.findall(
                        r"\b(depend|shared|private|firstprivate|if|final|untied|detach)\b",
                        full_pragma,
                    ),
                )
            )
            if "omp_task" not in sync_constructs:
                sync_constructs.append("omp_task")
        elif re.match(r"^#\s*pragma\s+omp\s+(barrier|critical|atomic|ordered|taskwait|taskgroup|single|master)\b", code):
            m_kind = re.search(r"#\s*pragma\s+omp\s+(\w+)", code)
            if m_kind:
                cname = f"omp_{m_kind.group(1)}"
                if cname not in sync_constructs:
                    sync_constructs.append(cname)
        elif re.match(r"^\s*void\s*\*\s*([A-Za-z_]\w*)\s*\(", code) and not code.endswith(";"):
            m_fn = re.match(r"^\s*void\s*\*\s*([A-Za-z_]\w*)\s*\(", code)
            fname = m_fn.group(1) if m_fn else "worker"
            end_l = _find_matching_brace_line(lines, line_num)
            pids = sorted({line_to_phase[l] for l in range(line_num, end_l + 1) if l in line_to_phase})
            parallel_regions.append(
                ParallelRegionSpan(
                    construct_type="pthread_worker",
                    start_line=line_num,
                    end_line=end_l,
                    phase_ids=pids or [0],
                    function_name=fname,
                )
            )

        for sfn in (
            "pthread_create",
            "pthread_join",
            "pthread_mutex_lock",
            "pthread_cond_wait",
            "pthread_cond_signal",
            "pthread_barrier_wait",
            "sem_wait",
            "sem_post",
            "omp_set_lock",
            "omp_set_nest_lock",
        ):
            if re.search(rf"\b{sfn}\s*\(", code) and sfn not in sync_constructs:
                sync_constructs.append(sfn)
        idx += 1

    # Determine candidate shared memory accesses
    candidate_accesses: List[MemoryAccessCandidate] = []
    shared_set = set(shared_vars)
    next_line_is_atomic = False
    in_critical = False
    critical_end_line = -1

    # Map lines inside parallel regions or worker functions or annotated lines
    explicit_region_lines: Set[int] = set()
    for pr in parallel_regions:
        for lno in range(pr.start_line, pr.end_line + 1):
            explicit_region_lines.add(lno)
    if line_to_phase:
        parallel_lines: Set[int] = set(line_to_phase.keys())
    else:
        parallel_lines = explicit_region_lines

    prev_ended_with_backslash = False
    for idx, line in enumerate(lines, start=1):
        raw_no_comment = line.split("//", 1)[0].rstrip()
        ends_with_backslash = raw_no_comment.endswith("\\")
        code = raw_no_comment.strip()
        if not code:
            prev_ended_with_backslash = ends_with_backslash
            continue
        if prev_ended_with_backslash or ends_with_backslash:
            prev_ended_with_backslash = ends_with_backslash
            continue
        if idx > critical_end_line:
            in_critical = False
        if re.match(r"^#\s*pragma\s+omp\s+atomic\b", code):
            next_line_is_atomic = True
            continue
        if re.match(r"^#\s*pragma\s+omp\s+critical\b", code):
            in_critical = True
            critical_end_line = _find_matching_brace_line(lines, idx + 1)
            continue
        if code.startswith("#"):
            continue
        if idx not in parallel_lines:
            continue
        if re.match(r"^(?:printf|fprintf|puts)\s*\(", code) and not (
            idx in explicit_region_lines
            or (concurrency_model == ConcurrencyModel.OPENMP and idx in line_to_phase)
        ):
            next_line_is_atomic = False
            continue
        if re.match(r"^drace_(?:read|write|atomic_read|atomic_write)\s*\(", code):
            continue

        default_phase = 1 if concurrency_model == ConcurrencyModel.OPENMP else 0
        pid = line_to_phase.get(idx, default_phase)

        # Exclude variables that are private on this line (e.g. `private(...)`, `firstprivate(...)`, `reduction(...)`, `#pragma omp for` loop var)
        priv_on_line = omp_line_privates.get(idx, set())
        effective_shared_on_line = shared_set - priv_on_line

        accesses_on_line = _analyze_statement_shared_accesses(
            code, effective_shared_on_line, sync_vars, is_atomic=next_line_is_atomic
        )
        for var_name, expr, acc_type in accesses_on_line:
            candidate_accesses.append(
                MemoryAccessCandidate(
                    variable=var_name,
                    expression=expr,
                    access_type=acc_type,
                    line_number=idx,
                    phase_id=pid,
                    in_atomic_region=next_line_is_atomic,
                    in_critical_or_lock=in_critical,
                    is_shared_candidate=True,
                )
            )
        next_line_is_atomic = False

    if concurrency_model == ConcurrencyModel.OPENMP:
        tid_expr = "omp_get_thread_num()"
    else:
        tid_expr = "drace_tid()"

    notes: List[str] = [
        f"Concurrency model: {concurrency_model.value}",
        f"Recommended thread ID expression: {tid_expr}",
    ]
    if "omp_atomic" in sync_constructs:
        notes.append(
            "Program contains `#pragma omp atomic`: use `drace_atomic_read` / `drace_atomic_write` BEFORE the `#pragma omp atomic` directive so the pragma stays immediately attached to its target statement."
        )
    if phase_ids:
        notes.append(f"Explicit phase IDs present on source lines: {phase_ids}")
    else:
        notes.append(
            f"No explicit `//phase id:N` comments found; use default phase {1 if concurrency_model == ConcurrencyModel.OPENMP else 0}."
        )

    # Filter `shared_vars` reported in `ProgramContextReport` to variables actually accessed as shared or declared global
    accessed_shared_vars = {acc.variable for acc in candidate_accesses}
    filtered_shared_vars = [v for v in shared_vars if v in accessed_shared_vars or v not in private_vars]

    return ProgramContextReport(
        program_id=program_id,
        concurrency_model=concurrency_model,
        detected_headers=headers,
        thread_id_expression=tid_expr,
        phase_ids_present=phase_ids,
        line_to_phase_map=line_to_phase,
        parallel_regions=parallel_regions,
        synchronization_constructs=sync_constructs,
        shared_variables=filtered_shared_vars,
        private_variables=private_vars,
        candidate_accesses=candidate_accesses,
        instrumentation_notes=notes,
    )


def _extract_var_ref(token_start: str, text: str, start_pos: int) -> Tuple[str, int]:
    """Given a variable name starting at start_pos in text, include any `[...]` subscript or `.field`."""
    end_pos = start_pos + len(token_start)
    n = len(text)
    while end_pos < n:
        if text[end_pos] == "[":
            depth = 0
            i = end_pos
            while i < n:
                if text[i] == "[":
                    depth += 1
                elif text[i] == "]":
                    depth -= 1
                    if depth == 0:
                        end_pos = i + 1
                        break
                i += 1
            else:
                break
        elif text[end_pos] == "." and end_pos + 1 < n and (text[end_pos + 1].isalpha() or text[end_pos + 1] == "_"):
            m_field = re.match(r"^\.[A-Za-z_]\w*", text[end_pos:])
            if m_field:
                end_pos += len(m_field.group(0))
            else:
                break
        else:
            break
    return text[start_pos:end_pos], end_pos


def _find_var_occurrences(stmt: str, shared_vars: Set[str]) -> List[Tuple[str, str]]:
    """Return ordered list of `(var_name, full_lvalue_expr)` for `shared_vars` in `stmt`."""
    results: List[Tuple[str, str]] = []
    ident_re = re.compile(r"\b([A-Za-z_]\w*)\b")
    pos = 0
    while pos < len(stmt):
        m = ident_re.search(stmt, pos)
        if not m:
            break
        name = m.group(1)
        # Skip if preceded by `->` or `.` (struct member name, not variable name) or followed by `(` (function call)
        start_idx = m.start()
        if start_idx > 0 and stmt[start_idx - 1] in (".", ">"):
            pos = m.end()
            continue
        after_idx = m.end()
        while after_idx < len(stmt) and stmt[after_idx].isspace():
            after_idx += 1
        if after_idx < len(stmt) and stmt[after_idx] == "(":
            pos = m.end()
            continue

        if name in shared_vars:
            expr, next_pos = _extract_var_ref(name, stmt, m.start())
            results.append((name, expr))
            pos = next_pos
        else:
            pos = m.end()
    return results


def _analyze_statement_shared_accesses(
    code_line: str,
    shared_vars: Set[str],
    sync_vars: Set[str],
    is_atomic: bool = False,
) -> List[Tuple[str, str, str]]:
    """Analyze a single C/C++ statement line for reads and writes to `shared_vars`."""
    raw = code_line.strip()
    # Never instrument lines starting with `}` + `else`/`while`, or `else`/`case`/`default`/`for`/`while`/`do`/`switch`/`return`
    if re.match(r"^(?:\}\s*)*(?:else|for|while|do|switch|case|default|return|typedef|struct|extern)\b", raw):
        return []
    # Skip multi-statement lines that contain control keywords or unclosed parens/braces
    stmt = raw
    if stmt.startswith("{") and stmt.endswith("}") and stmt.count("{") == 1 and stmt.count("}") == 1:
        stmt = stmt[1:-1].strip()
    elif stmt.startswith("{") or stmt.endswith("{") or stmt.startswith("}"):
        return []

    if not stmt or stmt.startswith("//") or stmt.startswith("#"):
        return []
    if re.match(r"^(?:for|while|switch|return|else|do|case|default)\b", stmt):
        return []
    # Skip lines without a statement terminator `;` (e.g. multi-line expressions or function headers)
    if not stmt.endswith(";"):
        return []
    # Skip declarations with type keywords at the start unless they initialize from a shared var
    if re.match(
        r"^(?:static\s+|const\s+|volatile\s+|unsigned\s+|signed\s+|struct\s+\w+\s+)*(?:int|long|short|char|float|double|bool|void|size_t|FTYPE|fp|omp_\w+_t|pthread_\w+_t)\b",
        stmt,
    ) and "=" not in stmt:
        return []

    for sfn in _SYNC_FUNCS:
        if re.match(rf"^{sfn}\s*\(", stmt):
            return []

    # Strip string and character literals before scanning for shared variable identifiers
    stmt = re.sub(r'"(?:\\.|[^"\\])*"', '""', stmt)
    stmt = re.sub(r"'(?:\\.|[^'\\])*'", "''", stmt)

    read_kind = "atomic_read" if is_atomic else "read"
    write_kind = "atomic_write" if is_atomic else "write"
    accesses: List[Tuple[str, str, str]] = []

    # 1. Check for increment/decrement: `var++`, `++var`, `var--`, `--var`
    inc_dec_re = re.compile(
        r"(?:\+\+|--)\s*([A-Za-z_]\w*(?:\[[^\]]+\])*)|([A-Za-z_]\w*(?:\[[^\]]+\])*)\s*(?:\+\+|--)"
    )
    m_inc = inc_dec_re.search(stmt)
    if m_inc and "=" not in stmt:
        expr = (m_inc.group(1) or m_inc.group(2)).strip()
        base_var = expr.split("[", 1)[0].split(".", 1)[0].strip()
        if base_var in shared_vars and base_var not in sync_vars:
            accesses.append((base_var, expr, read_kind))
            accesses.append((base_var, expr, write_kind))
            return accesses

    # 2. Check for compound assignment: `+=`, `-=`, `*=`, `/=`, `|=`, `&=`, `^=`
    comp_re = re.compile(r"^(?P<lhs>[^=;]+?)\s*(?:\+=|-=|\*=|/=|\|=|&=|\^=)\s*(?P<rhs>.+);$")
    m_comp = comp_re.match(stmt)
    if m_comp:
        lhs = m_comp.group("lhs").strip()
        rhs = m_comp.group("rhs").strip()
        for rvar, rexpr in _find_var_occurrences(rhs, shared_vars):
            if rvar not in sync_vars:
                accesses.append((rvar, rexpr, read_kind))
        for lvar, lexpr in _find_var_occurrences(lhs, shared_vars):
            if lvar not in sync_vars:
                accesses.append((lvar, lexpr, read_kind))
                accesses.append((lvar, lexpr, write_kind))
        return accesses

    # 3. Check for standard assignment (avoiding `==`, `!=`, `<=`, `>=`)
    assign_re = re.compile(r"^(?P<lhs>[^=!<>]+?)\s*=\s*(?!=)(?P<rhs>.+);$")
    m_assign = assign_re.match(stmt)
    if m_assign:
        lhs = m_assign.group("lhs").strip()
        rhs = m_assign.group("rhs").strip()
        for rvar, rexpr in _find_var_occurrences(rhs, shared_vars):
            if rvar not in sync_vars:
                accesses.append((rvar, rexpr, read_kind))
        lhs_tokens = re.findall(r"[A-Za-z_]\w*", lhs.split("[", 1)[0])
        is_local_decl = len(lhs_tokens) >= 2 and lhs_tokens[0] in {
            "int", "long", "short", "char", "float", "double", "bool", "unsigned", "signed", "size_t", "FTYPE", "fp"
        }
        if not is_local_decl:
            if "[" in lhs:
                sub_part = lhs[lhs.find("[") + 1 : lhs.rfind("]")]
                for svar, sexpr in _find_var_occurrences(sub_part, shared_vars):
                    if svar not in sync_vars:
                        accesses.append((svar, sexpr, read_kind))
            for lvar, lexpr in _find_var_occurrences(lhs, shared_vars):
                if lvar not in sync_vars:
                    accesses.append((lvar, lexpr, write_kind))
                    break
        return accesses

    # 4. General expression (e.g., `if (ready) break;`)
    for rvar, rexpr in _find_var_occurrences(stmt, shared_vars):
        if rvar not in sync_vars:
            accesses.append((rvar, rexpr, read_kind))
    return accesses


def deterministic_instrument_source(
    source_code: str,
    context: Optional[ProgramContextReport] = None,
) -> str:
    """Deterministically instrument C/C++/OpenMP/Pthreads source code with `drace_c.h` calls."""
    existing_calls = [c for c in extract_drace_calls(source_code) if c.is_memory_event]
    if existing_calls:
        if "drace_c.h" not in source_code:
            return f"{DRACE_HEADER_INCLUDE}\n{source_code}"
        return source_code

    if context is None:
        context = inspect_program_source(source_code)

    lines = source_code.splitlines()
    accesses_by_line: Dict[int, List[MemoryAccessCandidate]] = {}
    for acc in context.candidate_accesses:
        accesses_by_line.setdefault(acc.line_number, []).append(acc)

    tid_expr = context.thread_id_expression
    out_lines: List[str] = []
    header_inserted = "drace_c.h" in source_code

    idx = 0
    while idx < len(lines):
        line_num = idx + 1
        line = lines[idx]
        code_stripped = line.split("//", 1)[0].strip()

        if not header_inserted and code_stripped.startswith("#include"):
            out_lines.append(line)
            out_lines.append(DRACE_HEADER_INCLUDE)
            header_inserted = True
            idx += 1
            continue

        # Handle `#pragma omp atomic`: place `drace_atomic_write` BEFORE the pragma
        # and `drace_atomic_read` AFTER the statement for `#pragma omp atomic read`
        # so release/acquire synchronization orders prior writes before subsequent reads.
        if re.match(r"^#\s*pragma\s+omp\s+atomic\b", code_stripped) and (line_num + 1) in accesses_by_line:
            indent = line[: len(line) - len(line.lstrip())]
            next_line_num = line_num + 1
            next_line = lines[idx + 1]
            phase_comment_match = PHASE_ID_COMMENT_RE.search(next_line) or PHASE_ID_COMMENT_RE.search(line)
            phase_suffix = f" //phase id:{phase_comment_match.group(1)}" if phase_comment_match else ""
            is_atomic_read_only = bool(re.search(r"\bread\b", code_stripped))
            if not is_atomic_read_only:
                for acc in accesses_by_line[next_line_num]:
                    fn = "drace_atomic_read" if "read" in acc.access_type else "drace_atomic_write"
                    out_lines.append(
                        f"{indent}{fn}(&{acc.expression}, {tid_expr}, {acc.phase_id}, {next_line_num});{phase_suffix}"
                    )
            out_lines.append(line)
            out_lines.append(next_line)
            if is_atomic_read_only:
                for acc in accesses_by_line[next_line_num]:
                    fn = "drace_atomic_read" if "read" in acc.access_type else "drace_atomic_write"
                    out_lines.append(
                        f"{indent}{fn}(&{acc.expression}, {tid_expr}, {acc.phase_id}, {next_line_num});{phase_suffix}"
                    )
            idx += 2
            continue

        if line_num in accesses_by_line:
            indent = line[: len(line) - len(line.lstrip())]
            phase_comment_match = PHASE_ID_COMMENT_RE.search(line)
            phase_suffix = f" //phase id:{phase_comment_match.group(1)}" if phase_comment_match else ""
            # Check if the immediately preceding non-empty line is a `#pragma omp` block construct
            # without braces (e.g., `#pragma omp task`, `#pragma omp critical`, `#pragma omp single`, `#pragma omp master`).
            prev_non_empty = ""
            for p_idx in range(idx - 1, -1, -1):
                p_code = lines[p_idx].split("//", 1)[0].strip()
                if p_code:
                    prev_non_empty = p_code
                    break
            needs_brace_wrap = (
                not code_stripped.startswith("{")
                and bool(
                    re.match(
                        r"^#\s*pragma\s+omp\s+(?!atomic\b|barrier\b|taskwait\b|taskyield\b|flush\b|threadprivate\b|declare\b)",
                        prev_non_empty,
                    )
                )
            )
            if needs_brace_wrap:
                out_lines.append(f"{indent}{{")
            for acc in accesses_by_line[line_num]:
                if acc.access_type == "atomic_read":
                    fn = "drace_atomic_read"
                elif acc.access_type == "atomic_write":
                    fn = "drace_atomic_write"
                elif acc.access_type == "read":
                    fn = "drace_read"
                else:
                    fn = "drace_write"
                out_lines.append(
                    f"{indent}{fn}(&{acc.expression}, {tid_expr}, {acc.phase_id}, {line_num});{phase_suffix}"
                )
            out_lines.append(line)
            if needs_brace_wrap:
                out_lines.append(f"{indent}}}")
        else:
            out_lines.append(line)

        idx += 1

    if not header_inserted:
        out_lines.insert(0, DRACE_HEADER_INCLUDE)

    return "\n".join(out_lines) + "\n"

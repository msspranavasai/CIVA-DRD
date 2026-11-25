"""Address-expression matching used by the coverage validator.

The Context Agent names shared accesses as C expressions (`s->myint`, `data.x`,
`*d`, `c.slots[i]->next`), while the instrumented code passes addresses
(`&(s->myint)`, `(void*)&data.x`, `d`, `&c.slots[k]->next`). Comparing the two as
plain identifiers never matches anything that has a field, pointer or index in it,
so both sides are first reduced to one canonical form:

* casts, whitespace, redundant parentheses and a leading `&` are removed;
* `(*p).f` and `p->f` are written as `p.f` (field access through a pointer and
  through a value are treated alike);
* every index expression becomes `[]` (`a[i]`, `a[k+1]` -> `a[]`);
* an address without `&` (`d`, `arr`, `p + i`) denotes the object it points to,
  i.e. `*d`, `*arr`, `p[]`.
"""

from __future__ import annotations

import re
from typing import Iterable, Optional, Set

_CAST_RE = re.compile(
    r"\(\s*(?:const\s+|volatile\s+)*(?:struct\s+|union\s+|unsigned\s+|signed\s+)?"
    r"[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*\s*\*+\s*\)"
)
_SELF_CANCEL_RE = re.compile(r"\(\s*([A-Za-z_]\w*)\s*-\s*\1\s*\)")
SYNC_TYPE_DECL_RE = re.compile(
    r"\b(?:pthread_(?:mutex|cond|once|barrier|rwlock|spinlock|mutexattr|condattr|attr|key)_t|"
    r"pthread_t|sem_t|omp_lock_t|omp_nest_lock_t)\s*\*?\s*([A-Za-z_]\w*)"
)


def _strip_outer_parens(expr: str) -> str:
    while expr.startswith("(") and expr.endswith(")"):
        depth = 0
        for i, ch in enumerate(expr):
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
            if depth == 0 and i < len(expr) - 1:
                return expr
        expr = expr[1:-1]
    return expr


def _canon_lvalue(expr: str) -> str:
    e = re.sub(r"\s+", "", _CAST_RE.sub("", expr))
    e = _strip_outer_parens(e)
    e = re.sub(r"\[[^\[\]]*\]", "[]", e)  # innermost indices first
    e = re.sub(r"\[[^\]]*\]", "[]", e)
    e = re.sub(r"\(\*([A-Za-z_][\w.\[\]]*)\)\.", r"\1.", e)  # (*p).f -> p.f
    e = e.replace("->", ".")
    e = re.sub(r"\(([A-Za-z_][\w.\[\]]*)\)", r"\1", e)  # (a.b) -> a.b
    e = e.replace("*&", "")
    return e


def address_target(addr_expr: str) -> str:
    """Canonical lvalue that a drace_* address argument refers to."""
    a = re.sub(r"\s+", "", _CAST_RE.sub("", addr_expr))
    a = _strip_outer_parens(a)
    a = re.sub(r"\s+", "", _CAST_RE.sub("", a))
    if a.startswith("&"):
        return _canon_lvalue(a[1:])
    m = re.match(r"^(.+?)\+[^+]+$", a)  # p + i  ->  p[]
    if m:
        return _canon_lvalue(m.group(1)) + "[]"
    if a.startswith("*"):
        return "*" + _canon_lvalue(a)
    return "*" + _canon_lvalue(a)


def _lvalue_part(expr: str) -> str:
    """`a.b->c++` -> `a.b->c`; `x = y + 1` -> `x`; `x += 2` -> `x`."""
    e = expr.strip().rstrip(";")
    m = re.match(r"^(.*?[^=!<>+\-*/%&|^])\s*(?:[+\-*/%&|^]|<<|>>)?=(?!=)", e)
    if m:
        e = m.group(1)
    e = re.sub(r"^\s*(\+\+|--)", "", e)
    e = re.sub(r"(\+\+|--)\s*$", "", e)
    return e.strip()


def expected_target(variable: str) -> str:
    """Canonical lvalue for a Context Agent `variable` or `expression` string."""
    v = re.sub(r"\s+", "", _lvalue_part(variable))
    if v.startswith("*"):
        return "*" + _canon_lvalue(v[1:])
    return _canon_lvalue(v)


def is_covered(expected: str, targets: Iterable[str]) -> bool:
    """True if some instrumented address refers to the expected access."""
    e = expected_target(expected)
    for t in targets:
        if (
            t == e
            or t.startswith(e + "[")             # a  vs  a[]  (whole array listed)
            or t == "*" + e                      # array name passed as address
            or t == "*" + e + "[]"
            or (e.startswith("*") and t in (e[1:], e[1:] + "[]"))
            or "*" + t == e
        ):
            return True
    return False


def base_identifier(expr: str) -> Optional[str]:
    m = re.match(r"[\s*&(]*([A-Za-z_]\w*)", expr)
    return m.group(1) if m else None


def sync_object_names(source: str) -> Set[str]:
    """Names declared with a synchronization type (mutexes, once controls, ...)."""
    return {m.group(1) for m in SYNC_TYPE_DECL_RE.finditer(source)}


_CONST_COND_RE = re.compile(r"(?:^|[(,?:]|\(\s*void\s*\*\s*\))\s*(?:0|1|false|true)\s*\?")


def has_self_cancelling_term(addr_expr: str) -> bool:
    """Padding used only to mention a variable name.

    Catches `&x + (y - y)` and constant conditionals such as `0 ? &y : &x`.
    """
    return bool(_SELF_CANCEL_RE.search(addr_expr) or _CONST_COND_RE.search(addr_expr))

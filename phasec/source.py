"""Syntax-aware source trimming and exact token-based original line mapping."""
from __future__ import annotations

import re
from dataclasses import dataclass
from collections import Counter


# Match literals before comments: comment-looking text inside a literal is data.
_LEXER = re.compile(
    r'(?P<raw>(?:u8|u|U|L)?R"(?P<delimiter>[^\s()\\"]{0,16})\(.*?\)(?P=delimiter)")'
    r'|(?P<string>(?:u8|u|U|L)?"(?:\\[\s\S]|[^"\r\n\\])*")'
    r"|(?P<char>(?<!\w)(?:u8|u|U|L)?'(?:\\[\s\S]|[^'\r\n\\])*')"
    r'|(?P<line_comment>//(?:\\\r?\n|[^\r\n])*)'
    r'|(?P<block_comment>/\*.*?\*/)'
    r'|(?P<splice>\\\r?\n)'
    r'|(?P<space>\s+)'
    r'|(?P<identifier>[A-Za-z_]\w*)'
    r'|(?P<number>\d+(?:\.\d*)?(?:[eEpP][+-]?\d+)?[A-Za-z0-9_]*)'
    r'|(?P<punctuation>.)', re.DOTALL,
)
_PHASE_COMMENT = re.compile(r"//\s*phase\s+id\s*:\s*\d+", re.I)


@dataclass(frozen=True)
class SourceToken:
    value: str
    line: int
    end_line: int


def source_tokens(source: str) -> list[SourceToken]:
    tokens = []
    line = 1
    for match in _LEXER.finditer(source):
        value = match.group()
        end_line = line + value.count("\n")
        if match.lastgroup not in {"space", "splice", "line_comment", "block_comment"}:
            tokens.append(SourceToken(value, line, end_line))
        line = end_line
    return tokens


def trim_source_lines(source: str, *, trim_blank_lines=True,
                      trim_trailing_whitespace=True) -> str:
    """Trim presentation whitespace without changing literals or line splices."""
    protected = set()
    line = 1
    for match in _LEXER.finditer(source):
        end_line = line + match.group().count("\n")
        if match.lastgroup in {"raw", "string", "char"} and end_line > line:
            protected.update(range(line, end_line+1))
        line = end_line
    lines = source.splitlines(keepends=True)
    for number, value in enumerate(lines, 1):
        # Removing spaces after a backslash can create a new splice. Removing
        # an empty continuation line can accidentally extend a macro's body.
        if re.search(r"\\[ \t]*(?:\r?\n|$)$", value):
            protected.update((number, number+1))
    out = []
    for number, value in enumerate(lines, 1):
        if number in protected:
            out.append(value)
            continue
        body = value.rstrip("\r\n")
        if trim_blank_lines and not body.strip():
            continue
        if trim_trailing_whitespace:
            body = body.rstrip(" \t")
        ending = value[len(value.rstrip("\r\n")):]
        out.append(body + ending)
    result = "".join(out)
    return result + "\n" if result and not result.endswith("\n") else result


def clean_source(source: str, *, clean_comments=True, trim_blank_lines=True,
                 trim_trailing_whitespace=True) -> str:
    if clean_comments:
        in_directive = False
        def replace(match):
            nonlocal in_directive
            if match.lastgroup == "punctuation" and match.group() == "#":
                prefix = source[source.rfind("\n",0,match.start())+1:match.start()]
                if not prefix.strip():
                    in_directive = True
            if match.lastgroup == "space" and "\n" in match.group():
                in_directive = False
            if match.lastgroup in {"line_comment", "block_comment"}:
                if match.lastgroup == "line_comment":
                    markers = list(_PHASE_COMMENT.finditer(match.group()))
                    if markers:
                        # Phase A appends its annotation after any existing
                        # inline comment. Keep that metadata, remove prose.
                        return markers[-1].group()
                if in_directive and match.lastgroup == "block_comment" and "\n" in match.group():
                    return match.group()  # a multiline macro comment is one whitespace unit
                # Keep physical newlines until the explicit trimming pass. In
                # particular, a comment inside a macro cannot eat its boundary.
                return re.sub(r"[^\r\n]", " ", match.group())
            return match.group()
        source = _LEXER.sub(replace, source)
    return trim_source_lines(source, trim_blank_lines=trim_blank_lines,
                             trim_trailing_whitespace=trim_trailing_whitespace)


def build_source_line_map(original: str, prepared: str) -> tuple[dict[int, list[int]], str]:
    """Map prepared lines only when all non-brace program tokens match in order.

    clang-format can add body braces. Other token changes make the map
    unavailable rather than producing a plausible but incorrect location.
    A formatted line can map to several original lines; retain that ambiguity.
    """
    def without_includes(tokens):
        by_line = {}
        for token in tokens:
            by_line.setdefault(token.line,[]).append(token.value)
        includes = {line: tuple(values) for line,values in by_line.items()
                    if values[:2] == ["#", "include"]}
        return ([t for t in tokens if t.line not in includes and t.value not in {"{", "}"}],
                Counter(includes.values()))
    before,includes_before = without_includes(source_tokens(original))
    after,includes_after = without_includes(source_tokens(prepared))
    if (includes_before != includes_after or len(before) != len(after)
            or any(a.value != b.value for a,b in zip(before,after))):
        return {}, "unavailable_tokens_changed"
    mapping: dict[int, set[int]] = {}
    for raw, clean in zip(before, after):
        for offset in range(clean.end_line-clean.line+1):
            mapping.setdefault(clean.line+offset,set()).add(raw.line+offset)
    return {line: sorted(origins) for line,origins in mapping.items()}, "exact_tokens"

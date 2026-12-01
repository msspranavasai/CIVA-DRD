"""Conservative source proofs for C++ reference/pointer accessor addresses."""
import re

from phasec.source import _LEXER


def pure_accessor_calls(source: str, *, include_values: bool = False) -> set[str]:
    # Mask comments and literals while preserving offsets and brace structure.
    code = _LEXER.sub(lambda m: " " * len(m[0]) if m.lastgroup in {
        "raw", "string", "char", "line_comment", "block_comment"} else m[0], source)
    classes = {}
    scalar_types = {"int", "long", "short", "signed", "unsigned", "float", "double", "size_t",
                    "char", "bool", "int32_t", "int64_t", "uint32_t", "uint64_t"}
    aliases = list(re.finditer(r"\btypedef\s+([^;{}]+)\s+([A-Za-z_]\w*)\s*;", code))
    for _ in aliases:
        for alias in aliases:
            if all(t in scalar_types for t in alias[1].split()):
                scalar_types.add(alias[2])
    for match in re.finditer(r"\b(?:class|struct)\s+([A-Za-z_]\w*)\s*\{", code):
        start, depth, end = match.end(), 1, match.end()
        while end < len(code) and depth:
            depth += (code[end] == "{") - (code[end] == "}")
            end += 1
        body = code[start:end-1]
        members = set()
        scalar = "(?:" + "|".join(map(re.escape, scalar_types)) + ")"
        for member in re.finditer(r"\b(?:std\s*::\s*vector\s*<\s*"+scalar+r"\s*>|"+scalar+
                                  r")\s*[*\s]*\b(m_[A-Za-z_]\w*)\s*(?:\[[^\]]+\]\s*)*;", body):
            members.add(member[1])
        pure = set()
        definitions = {}
        # Only inline definitions with one side-effect-free member return.
        # Primitive value getters are opt-in for nested address calculations;
        # they are never valid address-of targets themselves.
        for method in re.finditer(r"\b([A-Za-z_]\w*)\s*([&*]?)\s*([A-Za-z_]\w*)\s*"
                                  r"\(([^(){};]*)\)\s*(?:const\s*)?\{([^{}]*)\}", body):
            name = method[3]
            definitions.setdefault(name, []).append(method)
        for name, methods in definitions.items():
            safe = True
            for method in methods:
                returned = re.fullmatch(r"\s*return\s+(&?\s*m_[A-Za-z_]\w*(?:\s*\[[\w\s+*()\[\]-]+\])*)\s*;\s*", method[5])
                if (not returned or (not method[2] and (not include_values or method[1] not in scalar_types))):
                    safe = False
                    break
                calls = re.findall(r"\b([A-Za-z_]\w*)\s*\(", returned[1])
                if (any(c not in scalar_types for c in calls)
                        or any(m not in members for m in re.findall(r"\bm_[A-Za-z_]\w*", returned[1]))
                        or re.search(r"\+\+|--|=", returned[1])):
                    safe = False
                    break
            if safe:
                pure.add(name)
        classes[match[1]] = pure
    bindings = {}
    for match in re.finditer(r"\b([A-Za-z_]\w*)\s*(?:[*&]\s*|\s+)([A-Za-z_]\w*)\b(?=\s*[,;)=\[])" , code):
        if match[1] not in {"return", "delete", "new", "class", "struct", "const", "typename"}:
            bindings.setdefault(match[2], set()).add(match[1])
    # Resolve receiver names from explicit class declarations/parameters.
    for name in classes:
        for match in re.finditer(r"\b"+re.escape(name)+r"\s+(?:[*&]\s*)?([A-Za-z_]\w*)\b|"
                                  r"\b"+re.escape(name)+r"\s*[*&]\s*([A-Za-z_]\w*)\b", code):
            receiver = match[1] or match[2]
            bindings.setdefault(receiver, set()).add(name)
    result = set()
    for receiver, types in bindings.items():
        if len(types) != 1:
            continue
        for method in classes.get(next(iter(types)), set()):
            result.update((f"{receiver}.{method}", f"{receiver}->{method}"))
    return result

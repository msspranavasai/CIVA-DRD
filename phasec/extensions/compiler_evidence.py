"""Bounded, fail-closed C scope evidence from the configured Clang compiler.

Only function definitions from the supplied source are examined. Unknown types,
macro locations, nested OpenMP constructs and failed parses retain all accesses.
"""
from __future__ import annotations

import json
import re
import tempfile
from pathlib import Path

from phasec.integrations.phase_b import platform_compat_flags
from phasec.process import run_bounded
from phasec.tools.compiler import is_cpp_source


def walk(node, parents=()):
    yield node, parents
    for child in node.get("inner", []):
        yield from walk(child, (*parents, node))


def offset(location):
    # Macro spelling and expansion locations require a different proof.
    return location.get("offset") if not location.get("expansionLoc") else None


def line_at(source, position):
    return source.count("\n", 0, position) + 1


def primitive_type(declaration):
    kind = declaration.get("type", {})
    text = kind.get("desugaredQualType", kind.get("qualType", ""))
    return bool(re.fullmatch(
        r"(?:const\s+)?(?:(?:unsigned|signed)\s+)?"
        r"(?:int|long(?:\s+long)?|short|float|double|char|_Bool|bool)(?:\s+int)?"
        r"(?:\s*\[\d+\])*", text))


def enclosing_function(source, position):
    # A name is only a dump filter. Clang subsequently verifies the definition
    # and its exact source range; this regex never establishes scope itself.
    names = list(re.finditer(
        r"(?m)^[ \t]*(?:[A-Za-z_]\w*[ \t*]+)+([A-Za-z_]\w*)"
        r"[ \t]*\([^;{}]*\)[ \t\r\n]*\{", source[:position]))
    return names[-1][1] if names else None


def function_ast(source, name, config):
    if not name or not source.isascii() or is_cpp_source(source):
        return None
    with tempfile.TemporaryDirectory(prefix="civa_scope_") as tmp:
        path = Path(tmp) / "source.c"
        path.write_text(source)
        compatibility = []
        if config.source_context.native_compatibility:
            from phasec.extensions.native_v4 import source_compiler_flags
            compatibility = source_compiler_flags(source)
        command = [config.compiler.c_compiler, *config.compiler.extra_cflags,
                   *platform_compat_flags(source), *compatibility, f"-I{config.compiler.drace_include_dir}",
                   "-fsyntax-only", "-Xclang", "-ast-dump=json", "-Xclang",
                   "-ast-dump-filter", "-Xclang", name, str(path)]
        try:
            result = run_bounded(command, timeout=min(15, config.detector.compilation_timeout_sec),
                                 max_output_bytes=16 * 1024 * 1024)
            if result.returncode or result.output_limited or result.timed_out:
                return None
            decoder, index, definitions = json.JSONDecoder(), 0, []
            while result.stdout[index:].strip():
                index += len(result.stdout[index:]) - len(result.stdout[index:].lstrip())
                node, index = decoder.raw_decode(result.stdout, index)
                if (node.get("kind") == "FunctionDecl" and node.get("name") == name
                        and not node.get("loc", {}).get("includedFrom")
                        and node.get("loc", {}).get("file", str(path)) == str(path)
                        and any(c.get("kind") == "CompoundStmt" for c in node.get("inner", []))):
                    definitions.append(node)
            return definitions[0] if len(definitions) == 1 else None
        except (OSError, ValueError, TypeError, KeyError):
            return None


def normalize_assignment_candidates(source, report, config):
    """Repair a whole-assignment spelling only for a compiler-proven scalar store.

    The program and its instrumentation are unchanged. Unknown scopes, locals,
    pointers, arrays, nonconstant assignments and ambiguous sites are retained.
    """
    result = report.model_copy(deep=True)
    lines = source.splitlines(keepends=True)
    trees, notes = {}, []
    for candidate in result.candidate_accesses:
        if (candidate.access_type != 'write' or candidate.in_atomic_region or not 0 < candidate.line_number <= len(lines)
                or not re.fullmatch(re.escape(candidate.variable) + r'\s*=\s*[-+]?\d+', candidate.expression.strip())):
            continue
        position = sum(map(len, lines[:candidate.line_number]))
        name = enclosing_function(source, position)
        if name not in trees:
            trees[name] = function_ast(source, name, config)
        tree = trees[name]
        if tree is None:
            continue
        local_ids = {node['id'] for node, _ in walk(tree)
                     if node.get('kind') == 'VarDecl' and 'id' in node}
        proven = []
        for node, parents in walk(tree):
            if node.get('kind') != 'BinaryOperator' or node.get('opcode') != '=':
                continue
            if any(parent.get('kind') == 'OMPAtomicDirective' for parent in parents):
                continue
            lhs = node.get('inner', [{}])[0]
            declaration = lhs.get('referencedDecl', {})
            begin = offset(node.get('range', {}).get('begin', {}))
            end_location = node.get('range', {}).get('end', {})
            end = offset(end_location)
            if (lhs.get('kind') != 'DeclRefExpr' or declaration.get('kind') != 'VarDecl'
                    or declaration.get('id') in local_ids or not primitive_type(declaration)
                    or declaration.get('name') != candidate.variable or begin is None or end is None
                    or line_at(source, begin) != candidate.line_number):
                continue
            expression = source[begin:end + end_location.get('tokLen', 0)]
            if re.sub(r'\s+', '', expression) == re.sub(r'\s+', '', candidate.expression):
                proven.append(declaration['name'])
        if len(proven) == 1:
            notes.append(dict(line=candidate.line_number, before=candidate.expression,
                              after=proven[0], phase_id=candidate.phase_id,
                              proof='Clang global primitive DeclRefExpr store at the recorded source site.'))
            candidate.expression = proven[0]
    return result, notes


def repair_assignment_addresses(candidate, proofs):
    """Repair only event addresses covered by the corresponding Clang store proof."""
    from phasec.integrations.instrumentation_api import extract_drace_calls
    known = {(p['line'], str(p['phase_id']), re.sub(r'\s+', '', '&'+p['before'])):p['after'] for p in proofs}
    lines, notes = candidate.splitlines(keepends=True), []
    for call in extract_drace_calls(candidate):
        if call.func_name != 'drace_write' or len(call.args) != 4 or not call.args[3].isdigit():
            continue
        key = (int(call.args[3]), call.args[2], re.sub(r'\s+', '', call.args[0]))
        variable = known.get(key)
        if variable is None or call.raw_call not in lines[call.line_number-1]:
            continue
        args = ['&'+variable, *call.args[1:]]
        replacement = call.func_name+'('+', '.join(args)+')'
        lines[call.line_number-1] = lines[call.line_number-1].replace(call.raw_call,replacement,1)
        notes.append(dict(line=int(call.args[3]),variable=variable))
    return ''.join(lines), notes


def refine_firstprivate_context(source, report, config):
    """Remove only access sites whose automatic primitive storage is private.

    Pointer pointees and explicit shared variables are retained. Facts are scoped
    to reference locations, never added to a program-wide private-name blacklist.
    OpenMP 5.2 default/data-sharing rules: https://www.openmp.org/spec-html/5.2/openmpsu35.html
    """
    markers = list(re.finditer(r"default\s*\(\s*firstprivate\s*\)", source))
    if not markers or not report.candidate_accesses:
        return report
    proven, uncertain = set(), set()
    names = {enclosing_function(source, m.start()) for m in markers}
    for name in names:
        tree = function_ast(source, name, config)
        if tree is None:
            continue
        declarations = {n["id"]: n for n, _ in walk(tree)
                        if n.get("kind") == "VarDecl" and "id" in n}
        for directive, _ in walk(tree):
            if directive.get("kind") != "OMPParallelDirective":
                continue
            begin = offset(directive.get("range", {}).get("begin", {}))
            end = offset(directive.get("range", {}).get("end", {}))
            if begin is None or end is None:
                continue
            pragma = source[begin:end]
            if not re.search(r"default\s*\(\s*firstprivate\s*\)", pragma):
                continue
            bodies = [c for c in directive.get("inner", []) if c.get("kind") == "CapturedStmt"]
            if len(bodies) != 1:
                continue
            body = bodies[0]
            # A callee can publish private storage to other threads. Without
            # interprocedural escape evidence, retain the original candidates.
            if any(n.get("kind") == "CallExpr" for n, _ in walk(body)):
                continue
            if any(n.get("kind", "").startswith("OMP") and n.get("kind", "").endswith("Directive")
                   for n, _ in walk(body)):
                continue
            shared = {v.strip() for clause in re.findall(r"\bshared\s*\(([^)]*)\)", pragma)
                      for v in clause.split(",")}
            for node, _ in walk(body):
                ref = node.get("referencedDecl", {})
                if node.get("kind") != "DeclRefExpr" or not ref.get("name"):
                    continue
                position = offset(node.get("range", {}).get("begin", {}))
                if position is None:
                    continue
                key = (line_at(source, position), ref["name"])
                decl = declarations.get(ref.get("id"), {})
                if (decl and not decl.get("storageClass") and primitive_type(decl)
                        and ref["name"] not in shared):
                    proven.add(key)
                else:
                    uncertain.add(key)
    proven -= uncertain
    kept = [a for a in report.candidate_accesses if (a.line_number, a.variable) not in proven]
    if len(kept) == len(report.candidate_accesses):
        return report
    result = report.model_copy(deep=True)
    result.candidate_accesses = kept
    for line, name in sorted(proven):
        result.line_private_variables.setdefault(line, []).append(name)
    result.instrumentation_notes.append(
        f"Clang scope evidence removed {len(report.candidate_accesses)-len(kept)} private access candidates; shared/pointer accesses retained.")
    return result

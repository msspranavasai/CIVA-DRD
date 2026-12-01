"""Insert review-requested scalar reads only where Clang proves their binding."""
import re

from phasec.extensions.compiler_evidence import enclosing_function, function_ast, line_at, offset, primitive_type, walk
from phasec.extensions.preservation import _only_instrumentation_added
from phasec.integrations.instrumentation_api import extract_drace_calls
from phasec.validation import run_pre_compile_validation


def repair_scalar_reads(original, candidate, context, diagnostics, config):
    if not _only_instrumentation_added(original, candidate):
        return None
    if not run_pre_compile_validation(original, candidate, context).passed:
        return None
    requests = set()
    for call in extract_drace_calls("\n".join(diagnostics)):
        if call.func_name != "drace_read" or len(call.args) != 4:
            return None
        address, tid, phase, call_id = call.args
        match = re.fullmatch(r"&\s*([A-Za-z_]\w*)", address)
        if (match and tid in {"omp_get_thread_num()", "drace_tid()"}
                and phase.isdigit() and call_id.isdigit()):
            requests.add((match[1], int(phase), int(call_id), tid))
        else:
            return None
    if not requests:
        return None
    original_lines, candidate_lines = original.splitlines(), candidate.splitlines(keepends=True)
    functions = {}
    additions = {}
    fulfilled = set()
    existing = {(c.func_name, tuple(c.args)) for c in extract_drace_calls(candidate)}
    for variable, phase, call_id, tid in sorted(requests):
        if not 0 < call_id <= len(original_lines) or context.line_to_phase_map.get(call_id) != phase:
            continue
        anchor = original_lines[call_id-1].strip()
        if sum(line.strip() == anchor for line in original_lines) != 1:
            continue
        fn = enclosing_function(original, sum(len(s)+1 for s in original_lines[:call_id-1]))
        if fn not in functions:
            functions[fn] = function_ast(candidate, fn, config)
        tree = functions[fn]
        if tree is None:
            continue
        locals_ = {n.get("id") for n, _ in walk(tree) if n.get("kind") == "VarDecl"}
        for node, parents in walk(tree):
            ref = node.get("referencedDecl", {})
            if (node.get("kind") != "DeclRefExpr" or ref.get("name") != variable
                    or ref.get("kind") != "VarDecl" or ref.get("id") in locals_
                    or not primitive_type(ref) or "[" in ref.get("type", {}).get("qualType", "")
                    or not parents or parents[-1].get("castKind") != "LValueToRValue"):
                continue
            position = offset(node.get("range", {}).get("begin", {}))
            if position is None or candidate[position:position+len(variable)] != variable:
                continue
            line = line_at(candidate, position)
            if candidate_lines[line-1].strip() != anchor:
                continue
            if any(p.get("kind") in {"ConditionalOperator", "OMPAtomicDirective"}
                   or p.get("opcode") in {"&&", "||"} for p in parents):
                continue
            statements = [p for i, p in enumerate(parents) if i and
                          parents[i-1].get("kind") == "CompoundStmt" and
                          p.get("kind") in {"BinaryOperator", "CompoundAssignOperator", "DeclStmt"}]
            if not statements:
                continue
            start = offset(statements[-1].get("range", {}).get("begin", {}))
            if start is None:
                continue
            line_start = candidate.rfind("\n", 0, start)+1
            indent = candidate[line_start:start]
            if indent.strip():
                continue
            args = ("&"+variable, tid, str(phase), str(call_id))
            if ("drace_read", args) in existing:
                fulfilled.add((variable, phase, call_id, tid))
                continue
            text = indent+"drace_read("+", ".join(args)+");\n"
            additions.setdefault(line_at(candidate, start), set()).add(text)
            fulfilled.add((variable, phase, call_id, tid))
    if not additions or fulfilled != requests:
        return None
    for line in sorted(additions, reverse=True):
        candidate_lines[line-1:line-1] = sorted(additions[line])
    repaired = "".join(candidate_lines)
    if not _only_instrumentation_added(original, repaired):
        return None
    if not run_pre_compile_validation(original, repaired, context).passed:
        return None
    return repaired

"""Monitor compiler-proven stores to an asynchronous request's completion value."""
import re

from phasec.extensions.compiler_evidence import function_ast, offset, walk
from phasec.extensions.native_v4 import aio_signal_eligible
from phasec.extensions.preservation import _only_instrumentation_added
from phasec.models.schemas import MemoryAccessCandidate


def aio_request_events(original, candidate, context, config):
    if not aio_signal_eligible(original) or not _only_instrumentation_added(original, candidate):
        return candidate, context, []
    tree = function_ast(original, 'main', config)
    if tree is None:
        raise ValueError('Cannot prove AIO completion-value store; refusing unmonitored recovery.')
    stores = set()
    for node, parents in walk(tree):
        if (node.get('kind') != 'BinaryOperator' or node.get('opcode') != '='
                or not any(p.get('kind') == 'OMPTaskDirective' for p in parents)
                or not any(p.get('kind') in {'OMPSingleDirective', 'OMPMaskedDirective'} for p in parents)):
            continue
        lhs = node.get('inner', [{}])[0]
        begin = offset(lhs.get('range', {}).get('begin', {}))
        end_loc = lhs.get('range', {}).get('end', {})
        end = offset(end_loc)
        if begin is None or end is None:
            continue
        expression = original[begin:end + end_loc.get('tokLen', 0)]
        match = re.fullmatch(r'([A-Za-z_]\w*)\.aio_sigevent\.sigev_value\.sival_ptr', expression)
        if match:
            line = original.count('\n', 0, begin) + 1
            stores.add((line, expression, match[1]))
    if len(stores) != 1:
        raise ValueError('AIO completion-value write is ambiguous or absent.')
    result = context.model_copy(deep=True)
    lines = candidate.splitlines(keepends=True)
    notes = []
    for line, expression, variable in stores:
        anchor = original.splitlines()[line-1].strip()
        indices = [i for i, text in enumerate(lines) if text.strip() == anchor]
        if len(indices) != 1:
            raise ValueError('Cannot locate the compiler-proven AIO write in instrumentation.')
        phase = context.line_to_phase_map.get(line, 1)
        event = f'drace_write(&{expression}, omp_get_thread_num(), {phase}, {line});'
        if not any(c.expression == expression and c.line_number == line for c in result.candidate_accesses):
            result.candidate_accesses.append(MemoryAccessCandidate(variable=variable, expression=expression,
                access_type='write', line_number=line, phase_id=phase))
            if variable not in result.shared_variables:
                result.shared_variables.append(variable)
        if phase not in result.phase_ids_present:
            result.phase_ids_present.append(phase)
        result.line_to_phase_map[line] = phase
        if event not in candidate:
            i = indices[0]
            indent = re.match(r'\s*', lines[i])[0]
            lines.insert(i, indent + event + '\n')
            notes.append(dict(kind='aio_memory_event', line=line, expression=expression,
                              proof='Clang MemberExpr assignment inside an OpenMP task.'))
    repaired = ''.join(lines)
    if not _only_instrumentation_added(original, repaired):
        raise ValueError('AIO event insertion changed program tokens.')
    return repaired, result, notes

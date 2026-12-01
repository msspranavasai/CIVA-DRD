"""Coalesce adjacent instrumentation calls, preserving every event and its order."""
import re

from phasec.extensions.validation import field_access_macros
from phasec.integrations.instrumentation_api import extract_drace_calls
from phasec.source import _LEXER
from phasec.tools.compiler import is_cpp_source


def batch_adjacent_events(source, source_path=None):
    # C99 compound literals; opaque/volatile evaluation and signal handlers are
    # excluded. We never cross an application statement or synchronization call.
    if (is_cpp_source(source,source_path) or re.search(r'\b(?:volatile|__volatile__|__asm__|_Atomic|sigaction|signal|pthread_\w+|omp_fulfill_event|detach|atomic_\w+|feenableexcept|fesetenv)\b',source)
            or re.search(r'#\s*pragma\s+omp\s+atomic\b',source)):
        return source, []
    if any(name != 'drace_c.h' for name in re.findall(r'#\s*include\s*"([^"]+)"',source)):
        return source, []
    masked = _LEXER.sub(lambda m: ''.join('\n' if c=='\n' else ' ' for c in m[0])
        if m.lastgroup in {'raw','string','char','line_comment','block_comment'} else m[0],source)
    macros = field_access_macros(masked)
    defined = set(re.findall(r'(?m)^\s*#\s*define\s+([A-Za-z_]\w*)',source))
    tid_overrides = [source.count('\n',0,m.start())+1 for m in re.finditer(
        r'(?m)^\s*#\s*define\s+(?:omp_get_thread_num|drace_tid)\b',source)]
    lines = source.splitlines(keepends=True)
    code_lines = masked.splitlines()
    eligible = {}
    for call in extract_drace_calls(masked):
        if (call.func_name not in {'drace_read','drace_write'} or len(call.args)!=4
                or call.args[1] not in {'omp_get_thread_num()','drace_tid()'}
                or not all(arg.isdigit() for arg in call.args[2:])
                or code_lines[call.line_number-1].strip()!=call.raw_call+';'):
            continue
        # Later macro definitions cannot affect an already preprocessed function
        # body. BOTS has serial fallback definitions near the end of the file.
        if any(line <= call.line_number for line in tid_overrides):
            continue
        before = next((text.strip() for text in reversed(code_lines[:call.line_number-1]) if text.strip()),'')
        if (re.match(r'(?:if|else|for|while|do)\b',before)
                or before.endswith(')') or before.startswith('#')):
            continue
        address = call.args[0]
        if (re.search(r'\+\+|--|[=,{};?:]|\b(?:errno|stdin|stdout|stderr|__LINE__|__COUNTER__|__FILE__)\b',address)
                or not re.match(r'(?:\(\s*void\s*\*\s*\)\s*)?&',address)):
            continue
        names = set(re.findall(r'\b([A-Za-z_]\w*)\s*\(',address))
        identifiers = set(re.findall(r'\b[A-Za-z_]\w*\b',address))
        if names-set(macros) or (identifiers & defined)-set(macros):
            continue
        eligible[call.line_number-1] = call
    groups, active = [], []
    modified, dependencies = set(), set()
    def finish():
        if len(active)>1:groups.append(list(active))
        active.clear();modified.clear();dependencies.clear()
    for index,line in enumerate(code_lines):
        if index in eligible:
            names = set(re.findall(r'\b[A-Za-z_]\w*\b',eligible[index].args[0]))
            if names & modified or len(active)>=64:finish()
            active.append(index);dependencies.update(names)
        elif active:
            text=line.strip()
            if not text:continue
            # Move logging across only simple, side-effect-free scalar
            # arithmetic. If a scalar can affect any logged address, end the
            # batch before its assignment (or before the later dependent call).
            assignment = re.fullmatch(r'([A-Za-z_]\w*)\s*=\s*([^;{}]+);',text)
            if assignment:
                name,rhs=assignment.groups()
                functions=set(re.findall(r'\b([A-Za-z_]\w*)\s*\(',rhs))
                rhs_names=set(re.findall(r'\b[A-Za-z_]\w*\b',rhs))
                opaque=(functions-set(macros) or re.search(r'\+\+|--|[=,/%]|[)\]]\s*\(',rhs)
                        or (rhs_names & defined)-set(macros)
                        or name in defined or name in dependencies)
                if not opaque:
                    modified.add(name)
                    continue
            finish()
    finish()
    notes = []
    for group in groups:
        if len(group)<2:continue
        events = []
        for index in group:
            call = eligible[index]
            address,_,phase,line = call.args
            events.append('{'+f'{address}, {phase}, {line}, {int(call.func_name=="drace_write")}'+'}')
        indent = re.match(r'\s*',lines[group[0]])[0]
        lines[group[0]] = indent+'civa_batch_events((const civa_memory_event[]){'+', '.join(events)+'}, '+str(len(events))+');\n'
        for index in group[1:]:lines[index]='\n'
        notes.append(dict(kind='batched_memory_events',line=group[0]+1,events=len(group),
                          proof='Standalone non-atomic calls; only independent pure scalar arithmetic between events; unchanged addresses, event order and source lines.'))
    return ''.join(lines), notes

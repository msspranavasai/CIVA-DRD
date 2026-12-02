"""Explicit native compatibility; the v1-v3 compiler and runtime stay intact."""
import hashlib
import json
import re
import sys
import tempfile
from contextlib import ExitStack, contextmanager
from pathlib import Path
from unittest.mock import patch

from phasec.config import PROJECT_ROOT
from phasec.process import run_bounded
from phasec.source import _LEXER


def lower_leaf_transparent(source):
    """Transparent changes child dependence matching, so it is inert on a leaf.

    Only literal impex constants and direct atomic scalar increments are accepted.
    Calls, macros, nested tasks and arbitrary argument expressions are refused.
    OpenMP 6.0 17.9.6: https://www.openmp.org/spec-html/6.0/openmpsu166.html
    """
    code = _LEXER.sub(lambda m: ''.join('\n' if c == '\n' else ' ' for c in m[0]) if m.lastgroup in {
        'raw', 'string', 'char', 'line_comment', 'block_comment'} else m[0], source)
    edits, notes = [], []
    for directive in re.finditer(r'(?m)^[ \t]*#\s*pragma\s+omp\s+task\b[^\n]*\btransparent\b[^\n]*', code):
        clause = re.search(r'\btransparent(?:\s*\(\s*(omp_not_impex|omp_import|omp_export|omp_impex)\s*\))?\s*$', directive[0])
        if not clause:
            raise ValueError('Unproven transparent argument or directive syntax; lowering refused.')
        begin = directive.end()
        while begin < len(code) and code[begin].isspace():
            begin += 1
        if begin >= len(code) or code[begin] != '{':
            raise ValueError('Transparent task is not a directly verifiable leaf block.')
        end, depth = begin + 1, 1
        while end < len(code) and depth:
            depth += (code[end] == '{') - (code[end] == '}')
            end += 1
        body = code[begin + 1:end - 1]
        from phasec.integrations.instrumentation_api import extract_drace_calls
        for call in extract_drace_calls(body):
            if (call.func_name not in {'drace_read','drace_write','drace_atomic_read','drace_atomic_write'}
                    or len(call.args) != 4
                    or not re.fullmatch(r'(?:\(\s*void\s*\*\s*\)\s*)?&\s*[A-Za-z_]\w*', call.args[0])
                    or call.args[1] not in {'omp_get_thread_num()', 'drace_tid()'}
                    or not all(arg.isdigit() for arg in call.args[2:])):
                raise ValueError('Opaque instrumentation inside a transparent task; lowering refused.')
        body = re.sub(r'\bdrace_(?:atomic_)?(?:read|write)\s*\([^;{}]*\)\s*;', '', body)
        matched = re.fullmatch(r'\s*#\s*pragma\s+omp\s+atomic\s*\n\s*(?:\+\+\s*([A-Za-z_]\w*)|([A-Za-z_]\w*)\s*\+\+)\s*;\s*', body)
        if not matched or depth:
            raise ValueError('Transparent task may create children or call opaque code; lowering refused.')
        variable = matched[1] or matched[2]
        if re.search(r'(?m)^\s*#\s*define\s+' + re.escape(variable) + r'\b', code):
            raise ValueError('Macro-generated leaf body is not proven.')
        start = directive.start() + clause.start()
        stop = directive.start() + clause.end()
        edits.append((start, stop))
        notes.append(dict(kind='leaf_transparent', line=source.count('\n', 0, start) + 1,
                          proof='Direct atomic increment; no child tasks, callees or evaluated impex expression.'))
    for start, stop in reversed(edits):
        source = source[:start] + ' ' * (stop-start) + source[stop:]
    return source, notes


def aio_signal_eligible(source):
    if sys.platform != 'darwin' or not all(s in source for s in ['SIGEV_SIGNAL', 'SI_ASYNCIO', 'SA_SIGINFO']):
        return False
    calls = list(re.finditer(r'\baio_write\s*\(', source))
    if len(calls) != 1 or re.search(r'\b(?:aio_read|lio_listio|raise|kill|pthread_kill|sigqueue|signal)\s*\(', source):
        return False
    from phasec.extensions.compiler_evidence import enclosing_function
    if enclosing_function(source, calls[0].start()) != 'main':
        return False
    main = list(re.finditer(r'\bmain\s*\([^;{}]*\)\s*\{', source[:calls[0].start()]))
    return bool(main and not re.search(r'\b(?:for|while|do)\b', source[main[-1].end():calls[0].start()]))


def source_compiler_flags(source):
    """Choose compatibility by actual syntax, without a suite-wide dialect change."""
    code = _LEXER.sub(lambda m: ''.join('\n' if c == '\n' else ' ' for c in m[0])
        if m.lastgroup in {'raw', 'string', 'char', 'line_comment', 'block_comment'} else m[0], source)
    flags = []
    # Keep support for newer directives (metadirective/otherwise, declare
    # target enter, assume clauses), while accepting legacy syntax that 6.0
    # removed. Both decisions depend on source constructs, not benchmark IDs.
    if re.search(r'(?m)^\s*#\s*pragma\s+omp\b', code):
        legacy_reduction = re.search(r'\breduction\s*\(\s*-\s*:', code)
        legacy_destroy = re.search(r'(?m)^\s*#\s*pragma\s+omp\s+depobj\s*\([^()\n]*\)\s+destroy[ \t]*$', code)
        flags.append('-fopenmp-version=51' if legacy_reduction or legacy_destroy
                     else '-fopenmp-version=60')
    from phasec.tools.compiler import is_cpp_source
    if is_cpp_source(source) and re.search(r'\bregister\b', code):
        flags.append('-Wno-register')
    # Keep optimization local to the CLI workload that requires it. Other
    # programs can retain the trusted O0 compilation settings.
    from phasec.extensions.native_execution import branch_arguments
    if branch_arguments(source) is not None:
        flags.append('-O2')
    return flags


def native_runtime_config(config):
    if not config.source_context.task_barrier_joins:
        return config
    base = PROJECT_ROOT / 'runtime/drace/src'
    sources = {name: (base / name).read_text() for name in ['drace.hpp', 'drace_c.cpp', 'drace_c.h', 'drace_ompt.cpp']}
    old = '        for (DraceCtx *c : p->implicit) enc->join(c);   // region end: all implicit tasks done'
    new = '''        // A parallel-region barrier waits for all descendant tasks, including
        // descendants of a task that returned without its own taskwait. This
        // ordering is deliberately NOT added at an ordinary taskwait.
        for (DraceCtx *c : p->implicit) {
            std::vector<DraceCtx *> descendants{c};
            for (size_t i = 0; i < descendants.size(); ++i)
                for (DraceCtx *child : descendants[i]->children)
                    if (child->complete) descendants.push_back(child);
            for (auto it = descendants.rbegin(); it != descendants.rend(); ++it)
                if (*it != c && (*it)->parent) drace_lazy_join((*it)->parent, *it);
            enc->join(c);
        }'''
    if sources['drace_ompt.cpp'].count(old) != 1:
        raise ValueError('Runtime source differs from the reviewed v3 join site; refusing an ambiguous patch.')
    sources['drace_ompt.cpp'] = sources['drace_ompt.cpp'].replace(old, new)
    anchor = '        // remember this access: one entry per (context, read/write)'
    pruning = '''        // Forget only events dominated by this event. A read cannot replace
        // a write, and differing locksets (including atomic vs plain accesses)
        // are retained. For every future conflicting event, either this new
        // event also conflicts, or transitivity orders the old event before it.
        r->acc.erase(std::remove_if(r->acc.begin(), r->acc.end(), [&](const DraceAccess &a) {
            return a.ls == held && (isWrite || !a.write) && hb(a, cur);
        }), r->acc.end());
'''
    if sources['drace.hpp'].count(anchor) != 1:
        raise ValueError('Runtime access-record site differs; safe pruning patch refused.')
    sources['drace.hpp'] = sources['drace.hpp'].replace(anchor, pruning + anchor)
    record = '''struct accessRecord {
    int pid;                          // phase id of the current record
    std::vector<DraceAccess> acc;     // one entry per (context, read/write)
};'''
    get_record = '''        accessRecord *&r = (*drace_table_p)[addr];
        if (!r) { r = new accessRecord(); r->pid = phase; }'''
    forget = '''            auto rt = drace_table_p->find((void *)*it);
            if (rt != drace_table_p->end()) { delete rt->second; drace_table_p->erase(rt); }'''
    shadow_anchor = 'inline char drace_atomic_key;'
    for expected in [record, get_record, forget, shadow_anchor]:
        if sources['drace.hpp'].count(expected) != 1:
            raise ValueError('Reviewed compact shadow patch site differs; build refused.')
    compat = PROJECT_ROOT / 'runtime/compat'
    sources['drace.hpp'] = sources['drace.hpp'].replace(record, (compat/'compact_record.hpp.inc').read_text())
    lookup = '        accessRecord *r = drace_v4_record(addr, phase);'
    if config.source_context.intern_shadow_states:
        lookup = '''        if (drace_v4_cached(addr, cur->id, cur->clock(), held, phase, isWrite, line, drace_cur != nullptr)) {
            unlock(); drace_in_runtime--; return;
        }
''' + lookup
        commit_site = '        unlock();\n        drace_in_runtime--;\n    }\n\npublic:'
        if sources['drace.hpp'].count(commit_site) != 1:
            raise ValueError('Reviewed shadow commit patch site differs; build refused.')
        sources['drace.hpp'] = sources['drace.hpp'].replace(commit_site,
            '        drace_v4_commit(addr, *r);\n' + commit_site)
    sources['drace.hpp'] = sources['drace.hpp'].replace(get_record, lookup)
    sources['drace.hpp'] = sources['drace.hpp'].replace(forget, '            drace_v4_forget((void *)*it);')
    sources['drace.hpp'] = sources['drace.hpp'].replace('r->acc', '(*r)')
    shadow_file = 'interned_shadow.hpp.inc' if config.source_context.intern_shadow_states else 'compact_shadow.hpp.inc'
    sources['drace.hpp'] = sources['drace.hpp'].replace(shadow_anchor,
        (compat/shadow_file).read_text() + '\n' + shadow_anchor)
    # Preserve acquire/release mutual exclusion while avoiding a write to the
    # same cache line on every failed spin attempt by every worker.
    lock_changes = {
        'inline std::atomic_flag drace_spin_flag = ATOMIC_FLAG_INIT;':
            'inline std::atomic<bool> drace_spin_flag{false};',
        'while (drace_spin_flag.test_and_set(std::memory_order_acquire)) { }':
            'while (drace_spin_flag.exchange(true, std::memory_order_acquire)) { while (drace_spin_flag.load(std::memory_order_relaxed)) { } }',
        'drace_spin_flag.clear(std::memory_order_release);':
            'drace_spin_flag.store(false, std::memory_order_release);',
    }
    for old_lock, new_lock in lock_changes.items():
        if sources['drace.hpp'].count(old_lock) != 1:
            raise ValueError('Reviewed runtime lock patch site differs; build refused.')
        sources['drace.hpp'] = sources['drace.hpp'].replace(old_lock, new_lock)
    if sys.platform == 'darwin':
        sources['drace.hpp'] = '#include <os/lock.h>\n' + sources['drace.hpp']
        sources['drace.hpp'] = sources['drace.hpp'].replace(
            'inline std::atomic<bool> drace_spin_flag{false};',
            'inline os_unfair_lock drace_v4_gate = OS_UNFAIR_LOCK_INIT;')
        sources['drace.hpp'] = sources['drace.hpp'].replace(
            lock_changes['while (drace_spin_flag.test_and_set(std::memory_order_acquire)) { }'],
            'os_unfair_lock_lock(&drace_v4_gate);')
        sources['drace.hpp'] = sources['drace.hpp'].replace(
            'drace_spin_flag.store(false, std::memory_order_release);',
            'os_unfair_lock_unlock(&drace_v4_gate);')
    if config.source_context.batch_memory_events:
        sources['drace_batch.h'] = (compat/'drace_batch.h').read_text()
        sources['drace.hpp'] = sources['drace.hpp'].replace('class Drace {',
            'inline thread_local bool drace_v4_batch_locked = false;\nclass Drace {')
        begin = sources['drace.hpp'].index('    static void access(')
        end = sources['drace.hpp'].index('\npublic:',begin)
        body = sources['drace.hpp'][begin:end]
        body = re.sub(r'\block\(\);','if (!drace_v4_batch_locked) lock();',body)
        body = re.sub(r'\bunlock\(\);','if (!drace_v4_batch_locked) unlock();',body)
        sources['drace.hpp'] = sources['drace.hpp'][:begin]+body+sources['drace.hpp'][end:]
        sources['drace_c.cpp'] += '''
#include "drace_batch.h"
extern "C" void civa_batch_events(const civa_memory_event *events, int count) {
    drace_in_runtime++;
    bool outer = !drace_v4_batch_locked;
    if (outer) { Drace::lock(); drace_v4_batch_locked = true; }
    for (int i = 0; i < count; ++i) {
        const auto &e = events[i];
        if (e.write) Drace::write(e.address, 0, e.phase, e.line);
        else Drace::read(e.address, 0, e.phase, e.line);
    }
    if (outer) { drace_v4_batch_locked = false; Drace::unlock(); }
    drace_in_runtime--;
}
'''
    compiler_identity = str(Path(config.compiler.cxx_compiler).resolve())
    identity = hashlib.sha256(json.dumps(sources, sort_keys=True).encode() + compiler_identity.encode()).hexdigest()
    build = Path(config.storage.runs_root_dir) / '.native_v4' / identity
    build.mkdir(parents=True, exist_ok=True)
    library = build / 'libdrace-v4.so'
    if not library.exists():
        with tempfile.TemporaryDirectory(prefix='link_', dir=build) as tmp:
            # Independent workers can build the same cache entry together.
            # Publish complete, identical source files before any compiler can
            # read them; never truncate a file another builder may be using.
            for name, source in sources.items():
                staged = Path(tmp) / name
                staged.write_text(source)
                staged.replace(build / name)
            output = Path(tmp) / library.name
            command = [config.compiler.cxx_compiler, '-shared', '-std=c++17', '-O2', '-fPIC',
                       '-Wno-deprecated-declarations', str(build/'drace_c.cpp'), str(build/'drace_ompt.cpp'),
                       '-ldl', '-o', str(output)]
            if sys.platform == 'darwin':
                command += [f'-L{config.compiler.omp_lib_dir}', '-lomp', f'-Wl,-rpath,{config.compiler.omp_lib_dir}',
                            '-Wl,-install_name,@rpath/libdrace-v4.so', '-Wl,-undefined,dynamic_lookup']
            result = run_bounded(command, timeout=30, max_output_bytes=20000)
            if result.returncode or result.timed_out or not output.exists():
                raise RuntimeError('Opt-in runtime build failed: ' + result.stderr[-2000:])
            output.replace(library)
    updated = config.model_copy(deep=True)
    updated.compiler.drace_lib_path = str(library.resolve())
    return updated


@contextmanager
def native_compatibility(config, explicit_args=None):
    if not config.source_context.native_compatibility:
        yield []
        return
    from phasec.integrations import phase_b
    from phasec.orchestration import controller
    from phasec.tools import compiler
    journal = []
    library = Path(config.compiler.drace_lib_path)
    journal.append(dict(kind='native_runtime', path=str(library),
                        sha256=hashlib.sha256(library.read_bytes()).hexdigest(),
                        experimental=config.source_context.task_barrier_joins))
    original_flags = phase_b.platform_compat_flags
    original_compile = controller.compile_instrumented_source
    original_phase_a = phase_b.PhaseAPriAnalyzer.run_phase_a
    phase_a_active = False
    from phasec.extensions.native_execution import execute_native
    def execute(*args, **kwargs):
        if explicit_args is not None and kwargs.get('program_args') is None:
            kwargs['program_args'] = explicit_args
        return execute_native(*args, **kwargs, journal=journal)

    def flags(source):
        result = original_flags(source)
        if config.source_context.batch_memory_events and 'civa_batch_events(' in source:
            result += ['-include',str(PROJECT_ROOT/'runtime/compat/drace_batch.h')]
        if aio_signal_eligible(source):
            header = PROJECT_ROOT / 'runtime/compat/aio_signal_darwin.h'
            result += ['-include', str(header)]
            journal.append(dict(kind='darwin_aio_signal', header=str(header),
                                proof='Single AIO submission from main; restore completion metadata ignored by XNU.'))
        if (not phase_a_active and config.source_context.explore_pthread_schedules
                and re.search(r'\bpthread_create\s*\(',source)
                and not re.search(r'#\s*pragma\s+omp\b',source)):
            header = PROJECT_ROOT / 'runtime/compat/pthread_schedule.h'
            result += ['-include',str(header)]
            journal.append(dict(kind='pthread_schedule_header',header=str(header),
                                sha256=hashlib.sha256(header.read_bytes()).hexdigest()))
        # Phase A hardcodes O0. Use the explicitly selected optimization there too.
        result += [f for f in config.compiler.extra_cflags if re.fullmatch(r'-O[0-3s]', f)]
        scoped_flags = source_compiler_flags(source)
        if scoped_flags:
            result += scoped_flags
            journal.append(dict(kind='source_compiler_compatibility', flags=scoped_flags,
                                proof='Source syntax/CLI features; no benchmark labels or program IDs.'))
        return result

    def compile_source(source_code, *args, **kwargs):
        lowered, notes = lower_leaf_transparent(source_code)
        journal.extend(notes)
        if config.source_context.batch_memory_events:
            from phasec.extensions.batch_events import batch_adjacent_events
            source_path=kwargs.get('source_file_path',args[2] if len(args)>2 else None)
            lowered, batch_notes = batch_adjacent_events(lowered,source_path)
            journal.extend(batch_notes)
        journal.append(dict(kind='build_source',
            input_sha256=hashlib.sha256(source_code.encode()).hexdigest(),
            compiled_sha256=hashlib.sha256(lowered.encode()).hexdigest()))
        return original_compile(lowered, *args, **kwargs)

    def phase_a(analyzer):
        nonlocal phase_a_active
        original = analyzer.source_code
        lowered, notes = lower_leaf_transparent(original)
        analyzer.source_code = lowered
        journal.extend(notes)
        try:
            phase_a_active = True
            augmented, log = original_phase_a(analyzer)
        finally:
            phase_a_active = False
            analyzer.source_code = original
        # Keep original pragmas in Phase B, the prompts and validation artifacts.
        lines = augmented.splitlines(keepends=True)
        originals = original.splitlines(keepends=True)
        for note in notes:
            i = note['line'] - 1
            lines[i] = originals[i]
        return ''.join(lines), log

    with ExitStack() as stack:
        stack.enter_context(patch.object(phase_b, 'platform_compat_flags', flags))
        stack.enter_context(patch.object(compiler, 'platform_compat_flags', flags))
        stack.enter_context(patch.object(controller, 'compile_instrumented_source', compile_source))
        stack.enter_context(patch.object(controller, 'execute_instrumented_binary', execute))
        stack.enter_context(patch.object(phase_b.PhaseAPriAnalyzer, 'run_phase_a', phase_a))
        yield journal

"""Opt-in, compile-aware reuse of explicitly supplied historical checkpoints."""
import json
import re
import tempfile
from contextlib import nullcontext
from pathlib import Path

from phasec.extensions.preservation import _only_instrumentation_added
from phasec.extensions.validation import validate_instrumentation_api
from phasec.models.schemas import ProgramContextReport
from phasec.tools.compiler import compile_instrumented_source
from phasec.tools.executor import infer_program_cli_args
from phasec.validation import run_pre_compile_validation
from phasec.source import _LEXER
from phasec.integrations.instrumentation_api import extract_drace_calls


def normalize_tid_temporaries(original, candidate):
    """Inline instrumentation-only thread-ID queries, then prove token preservation."""
    def masked(source):
        return _LEXER.sub(lambda m: ''.join('\n' if c == '\n' else ' ' for c in m[0])
            if m.lastgroup in {'raw','string','char','line_comment','block_comment'} else m[0],source)
    code, expected = masked(candidate), masked(original)
    if re.search(r'(?m)^\s*#\s*define\s+(?:omp_get_thread_num|drace_tid)\b',code):
        return None
    if re.search(r'\b(?:omp_get_thread_num|drace_tid)\s*\([^;{}]*\)[^;{}]*\{',code):
        return None
    declarations, queries = [], {}
    for match in re.finditer(r'\b(?:const[ \t]+)?int[ \t]+([A-Za-z_]\w*)[ \t]*=[ \t]*(omp_get_thread_num|drace_tid)\([ \t]*\)[ \t]*;',code):
        name,query=match.groups()
        if re.search(r'\b'+re.escape(name)+r'\b',expected) or (name in queries and queries[name]!=query):
            return None
        queries[name]=query;declarations.append((match.start(),match.end()))
    if not declarations:return None
    lines=code.splitlines(keepends=True)
    edits=[(start,end,''.join('\n' if c=='\n' else ' ' for c in candidate[start:end]))
           for start,end in declarations]
    for call in extract_drace_calls(code):
        if len(call.args)!=4 or call.args[1] not in queries:continue
        if not call.is_memory_event or call.raw_call not in lines[call.line_number-1]:return None
        args=[call.args[0],queries[call.args[1]]+'()',*call.args[2:]]
        replacement=call.func_name+'('+', '.join(args)+')'
        start=sum(map(len,lines[:call.line_number-1]))+lines[call.line_number-1].index(call.raw_call)
        edits.append((start,start+len(call.raw_call),replacement))
    normalized=candidate
    for start,end,replacement in sorted(edits,reverse=True):
        normalized=normalized[:start]+replacement+normalized[end:]
    if any(re.search(r'\b'+re.escape(name)+r'\b',masked(normalized)) for name in queries):return None
    return normalized if _only_instrumentation_added(original,normalized) else None


def remove_added_compatibility_code(original, candidate):
    """Undo an added header wrapper/return only if the original tokens are restored."""
    code = _LEXER.sub(lambda m: ''.join('\n' if c=='\n' else ' ' for c in m[0])
        if m.lastgroup in {'raw','string','char','line_comment','block_comment'} else m[0], candidate)
    patterns = [r'(?m)^[ \t]*#[ \t]*ifdef[ \t]+_OPENMP[ \t]*\n[ \t]*#[ \t]*include[ \t]*<omp\.h>[ \t]*\n[ \t]*#[ \t]*endif[ \t]*$',
                r'(?m)^[ \t]*return[ \t]+NULL[ \t]*;[ \t]*$']
    for pattern in patterns:
        for match in re.finditer(pattern,code):
            normalized = candidate[:match.start()] + ''.join('\n' if c=='\n' else ' ' for c in candidate[match.start():match.end()]) + candidate[match.end():]
            if _only_instrumentation_added(original,normalized):
                return normalized
            inlined = normalize_tid_temporaries(original, normalized)
            if inlined is not None:
                return inlined
    return None


def same_prepared_input(left, right):
    """Ignore only generated phase-ID comments; preserve all other input bytes."""
    def normalize(source):
        edits = []
        for match in _LEXER.finditer(source):
            if (match.lastgroup != 'line_comment'
                    or not re.fullmatch(r'//phase id:\d+[ \t]*', match[0])):
                continue
            start = match.start()
            while start and source[start-1] in ' \t':
                start -= 1
            # Removing a comment after a backslash would re-enable C line
            # splicing. Refuse that input instead of changing preprocessing.
            if start and source[start-1] == '\\':
                return None
            edits.append((start, match.end()))
        for start, end in reversed(edits):
            source = source[:start] + source[end:]
        return source
    left_key, right_key = normalize(left), normalize(right)
    return left_key is not None and left_key == right_key


def compile_error(source, config, source_path):
    """Use the existing compiler, flags, timeout and linker without executing code."""
    compatibility = nullcontext()
    if config.source_context.native_compatibility:
        from phasec.extensions.native_v4 import lower_leaf_transparent, native_compatibility
        source, _ = lower_leaf_transparent(source)
        compatibility = native_compatibility(config)
    with tempfile.TemporaryDirectory(prefix="civa_checkpoint_") as tmp, compatibility:
        result = compile_instrumented_source(source, Path(tmp) / "program", config,
                                            source_file_path=Path(tmp) / ("source" + Path(source_path).suffix),
                                            extra_include_dirs=[str(Path(source_path).parent)])
        if result.timed_out:
            return "Checkpoint compilation timed out."
        if not result.succeeded:
            return (result.stderr or result.stdout or "Checkpoint compilation failed.")[-2000:]
    return None


def historical_checkpoint(row, primary_read, config, directories, rejections):
    """Reuse only approved, unchanged-source, identical-workload blind checkpoints.

    Search order is explicit directory order, then newest attempt first. Neither
    expected labels nor saved detector verdicts participate in selection.
    """
    original = primary_read(row["program_id"], "original_source.c")
    workload = json.loads(primary_read(row["program_id"], "workload.json"))
    for directory in directories:
        root = Path(directory).resolve()
        base = root / "artifacts" / row["program_id"]
        try:
            saved_config = json.loads((root / "config_snapshot.json").read_text())
            saved_workload = json.loads((base / "workload.json").read_text())
            if (saved_config.get("evaluation_mode") != "blind_evaluation"
                    or saved_config["detector"]["default_omp_num_threads"] != config.detector.default_omp_num_threads
                    or workload["profile"] != saved_workload["profile"]
                    or workload["program_args"] != saved_workload["program_args"]
                    or saved_workload["profile"] != config.detector.workload_profile):
                raise ValueError("Checkpoint mode, workload or thread count differs.")
            if (base / "original_source.c").read_text() != original:
                raise ValueError("Checkpoint original source differs.")
            phase_b = (base / "phase_b_augmented.c").read_text()
            if not _only_instrumentation_added(original, phase_b):
                # The trusted upstream formatter can sort includes. Reuse is
                # still exact when both runs prepared the same original file
                # into byte-identical input. Never accept a different prepared
                # program, and still validate every instrumentation token below.
                if (not config.source_context.native_compatibility
                        or not same_prepared_input(phase_b, primary_read(row['program_id'], 'phase_b_augmented.c'))):
                    raise ValueError("Checkpoint preparation changed original program tokens.")
            if config.detector.program_args is not None:
                args = list(config.detector.program_args)
            elif config.detector.workload_profile == "bounded":
                from phasec.extensions.controller import bounded_arguments
                args = bounded_arguments(phase_b)
                if args is None:
                    args = infer_program_cli_args(phase_b)
            else:
                args = infer_program_cli_args(phase_b)
            if args != saved_workload["program_args"]:
                raise ValueError("Current execution arguments differ from the checkpoint.")
            context = ProgramContextReport.model_validate_json((base / "context_report.json").read_text())
            saved = json.loads((base / "result.json").read_text())
            if saved.get("evaluation_mode") != "blind_evaluation":
                raise ValueError("Checkpoint result is not a blind evaluation.")
            for attempt in sorted(saved.get("attempts", []), key=lambda a: a["attempt_number"], reverse=True):
                review = attempt.get("review_report") or {}
                if not review.get("approved") or any(
                        f.get("severity", "").lower() == "error" for f in review.get("findings", [])):
                    continue
                number = attempt["attempt_number"]
                source = (base / f"attempt_{number}_instrumented.c").read_text()
                if config.source_context.native_compatibility and not _only_instrumentation_added(phase_b,source):
                    normalized=normalize_tid_temporaries(phase_b,source)
                    if normalized is None:normalized=remove_added_compatibility_code(phase_b,source)
                    if normalized is not None:source=normalized
                if (not _only_instrumentation_added(phase_b, source)
                        or not validate_instrumentation_api(source, phase_b).passed
                        or not run_pre_compile_validation(phase_b, source, context).passed):
                    rejections.append({"checkpoint": str(base), "attempt": number,
                                       "reason": "Instrumentation preservation or validation failed."})
                    continue
                error = compile_error(source, config, row["source_path"])
                if error:
                    rejections.append({"checkpoint": str(base), "attempt": number, "reason": error})
                    continue
                return phase_b, context, source, str(base / "result.json"), number
            raise ValueError("No approved, valid, compilable checkpoint attempt.")
        except (OSError, ValueError, KeyError, TypeError) as exc:
            rejections.append({"checkpoint": str(base), "reason": str(exc)})
    raise ValueError("No eligible historical checkpoint; see checkpoint rejection diagnostics.")

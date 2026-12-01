"""Bounded source windows with optional cached semantic retrieval.

Embeddings retrieve supporting declarations; they never replace the source being
instrumented. Every source window is visited, even if semantic search misses it.
"""
from __future__ import annotations

import hashlib
import json
import math
import re
from dataclasses import dataclass
from pathlib import Path
from typing import Callable

from phasec.models.schemas import PipelineConfig, ProgramContextReport
from phasec.budget import progress


def request_json(config, prompt, respond, namespace, validate):
    """Resume completed windows after interruption; cache only validated JSON."""
    from phasec.agents.base import extract_json_from_response
    progress(operation=namespace)
    identity = config.model.model_dump(include={"provider","model_name","temperature","prompt_version"})
    payload = json.dumps(["window-cache-v1", namespace, identity, prompt], sort_keys=True)
    key = hashlib.sha256(payload.encode()).hexdigest()
    cache = Path(config.source_context.cache_dir) / f"completion-{key}.json"
    legacy_payload = json.dumps(["window-cache-v1",namespace,config.model.model_dump(),prompt],sort_keys=True)
    legacy_key = hashlib.sha256(legacy_payload.encode()).hexdigest()
    legacy_cache = cache.parent / f"completion-{legacy_key}.json"
    if config.source_context.cache_completions and not cache.exists() and legacy_cache.exists():
        try:
            parsed = json.loads(legacy_cache.read_text())
            result = validate(parsed)
        except (ValueError, KeyError, TypeError):
            pass  # Previously accepted responses may fail stronger validation.
        else:
            cache.write_text(json.dumps(parsed))
            return result
    if config.source_context.cache_completions and cache.exists():
        try:
            result = validate(json.loads(cache.read_text()))
        except (ValueError, KeyError, TypeError):
            pass
        else:
            progress(operation=namespace, cached=True)
            return result
    retry_prompt = prompt
    for attempt in range(2):
        progress(operation=namespace, request_attempt=attempt+1)
        try:
            parsed = extract_json_from_response(respond(retry_prompt))
            progress(operation=namespace, response_received=True)
        except Exception as exc:
            code = getattr(exc,"code",None)
            transient = code in {429,500,502,503,504} or type(exc).__name__ in {
                "ReadError", "ConnectError", "ReadTimeout", "ConnectTimeout", "TimeoutError"}
            if attempt == 0 and transient:
                continue
            raise
        try:
            if parsed is None:
                raise ValueError(f"Missing {namespace} JSON response.")
            result = validate(parsed)
            break
        except (ValueError, KeyError, TypeError) as exc:
            if attempt:
                raise
            retry_prompt = prompt + "\nYour previous response failed validation: " + str(exc)[:2000] + ". Return corrected JSON."
    if config.source_context.cache_completions:
        import tempfile
        cache.parent.mkdir(parents=True, exist_ok=True)
        with tempfile.NamedTemporaryFile(mode="w", dir=cache.parent, delete=False) as stream:
            json.dump(parsed, stream)
            temp = Path(stream.name)
        temp.replace(cache)
    return result


@dataclass(frozen=True)
class SourceWindow:
    start: int
    end: int
    text: str


class SourceIndex:
    def __init__(self, source: str, config: PipelineConfig, embed: Callable | None = None):
        self.source = source
        self.config = config.source_context
        self.timeout_sec = config.model.request_timeout_sec
        self.lines = source.splitlines(keepends=True)
        self.windows: list[SourceWindow] = []
        start, size = 1, 0
        for number, line in enumerate(self.lines, 1):
            if len(line) > self.config.chunk_max_chars:
                raise ValueError(f"Source line {number} exceeds chunk_max_chars; format the source first.")
            if size + len(line) > self.config.chunk_max_chars and number > start:
                self.windows.append(SourceWindow(start, number - 1, "".join(self.lines[start-1:number-1])))
                start, size = number, 0
            size += len(line)
        if self.lines:
            self.windows.append(SourceWindow(start, len(self.lines), "".join(self.lines[start-1:])))
        self.vectors = None
        self._embed = embed
        if self.config.embedding_model:
            self._load_embeddings()

    def _load_embeddings(self):
        # Cache keys include source, model and window boundaries. Never reuse a
        # vector for a source revision or chunking configuration it did not encode.
        payload = json.dumps([self.config.embedding_model, self.source,
                              [(w.start, w.end) for w in self.windows]])
        key = hashlib.sha256(payload.encode()).hexdigest()
        cache = Path(self.config.cache_dir) / f"{key}.json"
        if cache.exists():
            vectors = json.loads(cache.read_text())
        else:
            vectors = self._embed_texts([w.text for w in self.windows], "RETRIEVAL_DOCUMENT")
            cache.parent.mkdir(parents=True, exist_ok=True)
            import tempfile
            with tempfile.NamedTemporaryFile(mode="w",dir=cache.parent,delete=False) as stream:
                json.dump(vectors,stream)
                temp = Path(stream.name)
            temp.replace(cache)
        if len(vectors) != len(self.windows) or any(not v for v in vectors):
            raise ValueError("Embedding count does not match source windows.")
        self.vectors = vectors

    def _embed_texts(self, texts, task_type):
        if self._embed:
            return self._embed(texts, task_type)
        from google import genai
        from google.genai import types
        vectors = []
        with genai.Client(http_options=types.HttpOptions(timeout=int(self.timeout_sec*1000),
                         retry_options=types.HttpRetryOptions(attempts=1))) as client:
            for start in range(0, len(texts), 32):
                response = client.models.embed_content(
                    model=self.config.embedding_model,
                    contents=texts[start:start+32],
                    config=types.EmbedContentConfig(task_type=task_type),
                )
                vectors.extend(e.values for e in response.embeddings)
        return vectors

    def numbered(self, start: int, end: int) -> str:
        return "".join(str(n)+": "+self.lines[n-1].rstrip("\r\n")+"\n"
                       for n in range(max(1, start), min(end, len(self.lines))+1))

    def supporting_context(self, window: SourceWindow, exclude_owned=True) -> str:
        budget = self.config.retrieval_max_chars
        if not budget:
            return ""
        words = set(re.findall(r"[A-Za-z_]\w*", window.text))
        if self.vectors is not None:
            query = self._embed_texts([window.text], "RETRIEVAL_QUERY")[0]
            def score(i):
                v = self.vectors[i]
                return sum(a*b for a,b in zip(query,v)) / max(
                    1e-12, math.sqrt(sum(a*a for a in query)*sum(b*b for b in v)))
        else:
            def score(i):
                return len(words & set(re.findall(r"[A-Za-z_]\w*", self.windows[i].text)))
        out = ""
        for i in sorted(range(len(self.windows)), key=score, reverse=True):
            other = self.windows[i]
            if exclude_owned and other == window:
                continue
            snippet = self.numbered(other.start, other.end)
            # Retain complete lines so a retrieved excerpt is never mistaken for
            # an entire declaration/function when its tail has been cut off.
            for line in snippet.splitlines(keepends=True):
                if len(out) + len(line) > budget:
                    return out
                out += line
        return out


def context_summary(report: ProgramContextReport, start=1, end=2**63) -> str:
    """Omit the unbounded global line map and irrelevant per-access details."""
    private_scopes = []
    for line,names in sorted(report.line_private_variables.items()):
        if not start <= line <= end:
            continue
        if private_scopes and private_scopes[-1][1]+1 == line and private_scopes[-1][2] == names:
            private_scopes[-1][1] = line
        else:
            private_scopes.append([line,line,names])
    data = {
        "program_id": report.program_id,
        "concurrency_model": report.concurrency_model.value,
        "thread_id_expression": report.thread_id_expression,
        "candidate_accesses": [a.model_dump() for a in report.candidate_accesses
                               if start <= a.line_number <= end],
        "private_scopes_start_end_names": private_scopes,
    }
    # Candidates remain complete in the controller's deterministic report; the
    # prompt gets a bounded excerpt so dense access maps cannot overflow it.
    total = len(data["candidate_accesses"])
    while len(json.dumps(data)) > 6000 and data["candidate_accesses"]:
        data["candidate_accesses"].pop()
    while len(json.dumps(data)) > 6000 and data["private_scopes_start_end_names"]:
        data["private_scopes_start_end_names"].pop()
    data["candidate_access_count_in_window"] = total
    data["candidate_list_is_partial"] = total > len(data["candidate_accesses"])
    return json.dumps(data, separators=(",", ":"))


def needs_windows(config: PipelineConfig, *sources: str) -> bool:
    return sum(map(len, sources)) > config.source_context.inline_max_chars


def apply_source_edits(source: str, edits: list[dict]) -> str:
    """Apply exact-match, non-overlapping line edits to a local copy only.

    Replacements must quote the original lines exactly. Full-source semantic,
    phase and coverage validation still gates compilation after assembly.
    """
    lines = source.splitlines(keepends=True)
    spans = []
    for edit in edits:
        start, end = edit["start_line"], edit["end_line"]
        if type(start) is not int or type(end) is not int or not 1 <= start <= end <= len(lines):
            raise ValueError("Edit line range is outside the source.")
        original = "".join(lines[start-1:end])
        if edit["original"] != original:
            raise ValueError(f"Edit does not exactly match source lines {start}-{end}.")
        replacement = edit["replacement"]
        if not isinstance(replacement, str):
            raise ValueError("Replacement must be text.")
        if not replacement.strip():
            from phasec.extensions.preservation import _program_tokens
            if any(t not in {"{", "}"} for t in _program_tokens(original)):
                raise ValueError("Source edits cannot delete program statements.")
        spans.append((start, end, replacement))
    spans.sort()
    for prev, cur in zip(spans, spans[1:]):
        if prev[1] >= cur[0]:
            raise ValueError("Overlapping source edits.")
    for start, end, replacement in reversed(spans):
        lines[start-1:end] = [replacement if replacement.endswith("\n") else replacement+"\n"] if replacement else []
    return "".join(lines)


EDIT_CONTRACT = """
Return JSON only: {"edits": [{"start_line": 1, "end_line": 1,
"original": "exact original line including newline\\n", "replacement": "replacement\\n"}]}.
Return only changed spans, never the full program or omissions/placeholders.
Line numbers are absolute in the supplied source. Quote original lines EXACTLY,
without the displayed line-number prefix. Edits must stay within the owned range.
Preserve every original statement, phase annotation, and synchronization operation.
Do not add locks, joins, barriers, or change workload sizes to silence a race.
Instrumentation may add braces around single-statement bodies, but never separate
an OpenMP pragma from its statement or break collapsed loop nests, expressions,
preprocessor continuations, declarations or multiline function calls. Never add
OpenMP runtime API calls in order(concurrent) regions; use drace_tid() there.
Use original Phase B source line numbers as callID, including in repairs.
"""


def windowed_edit(source: str, report: ProgramContextReport, config: PipelineConfig,
                  respond: Callable[[str], str], task: str, reference: str = "",
                  owned_lines: set[int] | None = None) -> str:
    from phasec.agents.base import extract_json_from_response
    index = SourceIndex(source, config)
    ref_index = SourceIndex(reference, config) if reference else None
    edits = []
    windows = [w for w in index.windows if owned_lines is None
               or any(w.start <= line <= w.end for line in owned_lines)]
    for number, window in enumerate(windows, 1):
        progress(window=number, windows=len(windows),
                 source_lines=f"{window.start}-{window.end}")
        overlap = config.source_context.overlap_lines
        prompt = (
            task + "\n" + EDIT_CONTRACT +
            f"\nOwned source lines: {window.start}-{window.end}.\n"
            + "Context: " + context_summary(report, window.start, window.end) +
            "\nSource (numbered):\n" + index.numbered(window.start-overlap, window.end+overlap) +
            "\nSupporting source excerpts (read only):\n" + index.supporting_context(window)
        )
        if ref_index is not None:
            # Repair line numbers in the candidate need not match Phase B lines.
            # Retrieve the original statement by callID or exact text through a
            # bounded index, rather than pretending candidate offsets are Phase B.
            prompt += "\nOriginal Phase B excerpts (read only):\n" + ref_index.supporting_context(window, exclude_owned=False)
        def validate(parsed):
            if not isinstance(parsed.get("edits"), list):
                raise ValueError(f"Missing edit JSON for source lines {window.start}-{window.end}.")
            for edit in parsed["edits"]:
                if not window.start <= edit["start_line"] <= edit["end_line"] <= window.end:
                    raise ValueError("Edit crosses its owned source window.")
            result = apply_source_edits(source, parsed["edits"])
            from phasec.extensions.preservation import _only_instrumentation_added, normalize_duplicate_include
            result = normalize_duplicate_include(source, result)
            if not reference and not _only_instrumentation_added(source, result):
                raise ValueError("Edits changed original program tokens. Only drace calls, drace_c.h and body braces may be added.")
            return parsed
        parsed = request_json(config, prompt, respond, "edit", validate)
        edits.extend(parsed["edits"])
    result = apply_source_edits(source, edits)
    from phasec.extensions.preservation import normalize_duplicate_include
    result = normalize_duplicate_include(reference or source, result)
    if '"drace_c.h"' not in result and '<drace_c.h>' not in result:
        result = '#include "drace_c.h"\n' + result
    return result

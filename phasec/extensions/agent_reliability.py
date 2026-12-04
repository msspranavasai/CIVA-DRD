"""Opt-in handling of agent failures. Agent prompts and agent code are unchanged.

* `record_agent_errors` (P30, P163): the upstream controller catches any
  Instrumentation Agent exception and returns AGENT_ERROR without the
  exception. The text is now kept in `agent_error` and in the tags.
* `agent_failure_retries` (methodology change): a Context or Instrumentation
  Agent call that raises is made again, up to N more times, before the
  program is given up as AGENT_ERROR. Each retry is recorded as a tag
  `agent_retry:<role>:<n>:<error type>`, so the cost is visible.
* `window_fallback` (methodology change): with the deterministic fallback
  disabled, one failed context window made the whole program fail. A failed
  window now keeps the deterministic accesses for that window only, and the
  window is listed in the report notes and tags. Windows that succeeded keep
  the LLM result.

`ProgramBudgetExceeded` is never retried or absorbed.
"""
from __future__ import annotations

from contextlib import contextmanager
from unittest.mock import patch


class AgentFailureLog:
    def __init__(self):
        self.errors = []   # (role, "Type: message")
        self.tags = []

    def clear(self):
        self.errors.clear()
        self.tags.clear()


def wrap_agent_call(log, role, function, retries):
    def call(*args, **kwargs):
        for attempt in range(retries + 1):
            try:
                return function(*args, **kwargs)
            except Exception as exc:
                text = f"{type(exc).__name__}: {exc}"
                log.errors.append((role, text))
                if attempt == retries:
                    raise
                log.tags.append(f"agent_retry:{role}:{attempt + 1}:{type(exc).__name__}")
    return call


def install_agent_wrappers(controller):
    fixes = controller.config.fixes
    if not (fixes.record_agent_errors or fixes.agent_failure_retries):
        return None
    log = AgentFailureLog()
    retries = fixes.agent_failure_retries
    controller.context_agent.analyze = wrap_agent_call(log, "context", controller.context_agent.analyze, retries)
    controller.instrumentation_agent.instrument = wrap_agent_call(
        log, "instrumentation", controller.instrumentation_agent.instrument, retries)
    return log


def annotate_result(result, log, config):
    if log is None:
        return result
    tags = list(result.tags or [])
    tags += [t for t in log.tags if t not in tags]
    if config.fixes.record_agent_errors and log.errors and result.final_verdict.value == "AGENT_ERROR":
        role, text = log.errors[-1]
        if not result.agent_error:
            result.agent_error = f"{role} agent: {text}"
        tag = f"agent_error:{role}"
        if tag not in tags:
            tags.append(tag)
    result.tags = tags
    return result


@contextmanager
def window_fallback(config, notes):
    """Patch the windowed Context Agent's request helper for this program only."""
    if not config.fixes.window_fallback:
        yield
        return
    from phasec.extensions.agents import context_agent

    original = context_agent.request_json

    def request(config_, prompt, respond, namespace, validate):
        try:
            return original(config_, prompt, respond, namespace, validate)
        except Exception as exc:
            if namespace != "context-v2":
                raise
            notes.append(f"window_fallback:{type(exc).__name__}")
            # An empty LLM list keeps the deterministic accesses already collected for this window.
            return validate({"candidate_accesses": []})

    with patch.object(context_agent, "request_json", request):
        yield

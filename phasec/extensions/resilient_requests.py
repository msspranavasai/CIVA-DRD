"""Opt-in bounded request retries for both short-source and windowed agents.

The upstream helper marks a model unreachable after any exception. Route only
explicitly enabled runs through the bounded helper, which caches only HTTP 404.
Prompts, responses, native execution and verdict rules are unchanged.
"""
from __future__ import annotations

from contextlib import ExitStack, contextmanager
import importlib
import time
from unittest.mock import patch

import httpx

from phasec.budget import llm_timeout, progress
from phasec.extensions import adk


def transient_failure(error):
    code = getattr(error, "code", None)
    if code is None:
        code = getattr(error, "status_code", None)
    if code is None:
        code = getattr(getattr(error, "response", None), "status_code", None)
    if code is not None:
        return code in {429, 500, 502, 503, 504}
    return isinstance(error, (ConnectionError, TimeoutError, httpx.TransportError))


def run_request(config, agent, user_prompt, app_name="phasec_pipeline", *,
                timeout_sec=None, max_llm_calls=None):
    # One deadline covers every retry and backoff, including context/program
    # deadlines. A timeout does not give the next attempt a fresh full budget.
    timeout = config.model.request_timeout_sec if timeout_sec is None else timeout_sec
    deadline = time.monotonic() + llm_timeout(timeout)
    calls = config.model.max_llm_calls if max_llm_calls is None else max_llm_calls
    for attempt in range(config.model.transient_request_retries + 1):
        remaining = llm_timeout(deadline - time.monotonic())
        if remaining <= 0:
            raise TimeoutError("LLM request retry budget exhausted.")
        progress(operation="LLM request", request_attempt=attempt + 1)
        try:
            return adk.run_adk_agent_sync(agent, user_prompt, app_name=app_name,
                                          timeout_sec=remaining, max_llm_calls=calls)
        except Exception as exc:
            if not transient_failure(exc) or attempt == config.model.transient_request_retries:
                raise
            remaining = llm_timeout(deadline - time.monotonic())
            delay = 2.0 ** attempt
            if remaining <= delay:
                raise
            progress(operation="LLM transient retry", request_attempt=attempt + 1,
                     retry_delay_sec=delay, error_type=type(exc).__name__)
            time.sleep(delay)


@contextmanager
def resilient_transport(config):
    """Scoped to one program in its isolated worker; default helpers stay intact."""
    def invoke(agent, user_prompt, app_name="phasec_pipeline", **kwargs):
        return run_request(config, agent, user_prompt, app_name, **kwargs)

    with ExitStack() as stack:
        for namespace in ("phasec.agents", "phasec.extensions.agents"):
            for role in ("context_agent", "instrumentation_agent", "review_agent", "repair_agent"):
                module = importlib.import_module(f"{namespace}.{role}")
                stack.enter_context(patch.object(module, "run_adk_agent_sync", invoke))
        yield

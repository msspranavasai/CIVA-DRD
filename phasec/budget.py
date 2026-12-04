"""Shared per-program deadline and progress, including nested agent/window work."""
from __future__ import annotations

import signal
import threading
import time
from contextlib import contextmanager
from contextvars import ContextVar
from dataclasses import dataclass, field
from typing import Callable


class ProgramBudgetExceeded(BaseException):
    """Bypass agent fallback/retry handlers when the entire budget is exhausted."""


@dataclass
class ProgramBudget:
    seconds: float
    started: float
    callback: Callable | None = None
    stage: str = "starting"
    last_report: float = 0.0
    details: dict = field(default_factory=dict)

    def remaining(self):
        return self.seconds - (time.monotonic() - self.started)

    def check(self):
        if self.remaining() <= 0:
            raise ProgramBudgetExceeded(
                f"Program exceeded its {self.seconds:g}s total budget during {self.stage}.")

    def report(self, stage=None, **details):
        self.check()
        if stage is not None:
            self.stage = stage
            self.details.clear()
        self.details.update(details)
        if stage is None and time.monotonic() - self.last_report < 1:
            return
        self.last_report = time.monotonic()
        if self.callback:
            self.callback(dict(stage=self.stage,
                               elapsed_sec=round(time.monotonic()-self.started, 2),
                               remaining_sec=round(max(0, self.remaining()), 2), **self.details))


_CURRENT = ContextVar("phasec_program_budget", default=None)
_LLM_DEADLINE = ContextVar("phasec_llm_deadline", default=None)
# Opt-in (fixes.min_request_sec / fixes.context_budget_per_window_sec); 0 keeps upstream behaviour.
_MIN_REQUEST_SEC = ContextVar("phasec_min_request_sec", default=0.0)
_PER_WINDOW_SEC = ContextVar("phasec_per_window_sec", default=0.0)


@contextmanager
def llm_budget_options(min_request_sec=0.0, per_window_sec=0.0):
    tokens = (_MIN_REQUEST_SEC.set(min_request_sec), _PER_WINDOW_SEC.set(per_window_sec))
    try:
        yield
    finally:
        _PER_WINDOW_SEC.reset(tokens[1])
        _MIN_REQUEST_SEC.reset(tokens[0])


@contextmanager
def llm_budget(seconds):
    """Reserve the remaining program time for instrumentation and native work."""
    deadline = time.monotonic() + seconds
    parent = _LLM_DEADLINE.get()
    token = _LLM_DEADLINE.set(min(parent, deadline) if parent else deadline)
    try:
        yield
    finally:
        _LLM_DEADLINE.reset(token)


def llm_timeout(seconds):
    seconds = bounded_timeout(seconds)
    deadline = _LLM_DEADLINE.get()
    if deadline is not None:
        remaining = deadline-time.monotonic()
        if remaining <= 0:
            raise TimeoutError("Context LLM time budget exhausted; use cached or deterministic analysis.")
        minimum = _MIN_REQUEST_SEC.get()
        if minimum and remaining < minimum:
            raise TimeoutError(f"Context LLM time budget exhausted: {remaining:.1f}s left, below the "
                               f"{minimum:g}s minimum for one request.")
        seconds = min(seconds, remaining)
    return seconds


def progress(stage=None, **details):
    per_window = _PER_WINDOW_SEC.get()
    deadline = _LLM_DEADLINE.get()
    if per_window and deadline is not None and "window" in details:
        # Each window starts with at least `per_window` seconds of context budget.
        _LLM_DEADLINE.set(max(deadline, time.monotonic() + per_window))
    budget = _CURRENT.get()
    if budget:
        budget.report(stage, **details)


def bounded_timeout(seconds):
    budget = _CURRENT.get()
    if budget:
        budget.check()
        return min(seconds, budget.remaining())
    return seconds


@contextmanager
def program_budget(seconds, callback=None):
    budget = ProgramBudget(seconds, time.monotonic(), callback)
    token = _CURRENT.set(budget)
    # Native processes and async calls also share this deadline. On the main
    # POSIX runner, the timer bounds synchronous analysis and injected responders.
    use_alarm = (hasattr(signal, "setitimer")
                 and threading.current_thread() is threading.main_thread()
                 and signal.getitimer(signal.ITIMER_REAL)[0] == 0)
    old_handler = None
    def expire(signum, frame):
        raise ProgramBudgetExceeded(
            f"Program exceeded its {seconds:g}s total budget during {budget.stage}.")
    try:
        if use_alarm:
            old_handler = signal.signal(signal.SIGALRM, expire)
            signal.setitimer(signal.ITIMER_REAL, seconds)
        yield budget
        budget.check()
    finally:
        if use_alarm:
            signal.setitimer(signal.ITIMER_REAL, 0)
            signal.signal(signal.SIGALRM, old_handler)
        _CURRENT.reset(token)

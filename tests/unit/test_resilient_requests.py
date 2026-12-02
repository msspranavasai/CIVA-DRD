"""Provider outage recovery across requests in one persistent benchmark worker."""
import asyncio
from contextlib import contextmanager
import importlib
from types import SimpleNamespace
import unittest
from unittest.mock import patch

from phasec.agents import base
from phasec.budget import llm_budget, ProgramBudgetExceeded
from phasec.extensions import adk
from phasec.extensions.controller import optional_preparation
from phasec.extensions.resilient_requests import resilient_transport, run_request
from phasec.models.schemas import PipelineConfig


class ProviderError(Exception):
    def __init__(self, code):
        self.code = code
        super().__init__(f"Provider status {code}")


@contextmanager
def provider(outcomes):
    state = SimpleNamespace(started=[], closed=0)
    pending = iter(outcomes)

    class Runner:
        def __init__(self, **kwargs):
            pass

        async def run_async(self, **kwargs):
            state.started.append(kwargs)
            outcome = next(pending)
            if isinstance(outcome, BaseException):
                raise outcome
            if callable(outcome):
                outcome = await outcome()
            yield SimpleNamespace(content=SimpleNamespace(parts=[SimpleNamespace(text=outcome)]))

        async def close(self):
            state.closed += 1

    with patch.object(adk, "Runner", Runner), \
         patch.object(adk, "_UNREACHABLE_MODELS", set()), \
         patch("phasec.extensions.resilient_requests.time.sleep"):
        yield state


class ResilientRequestTests(unittest.TestCase):
    def setUp(self):
        self.cfg = PipelineConfig()
        self.cfg.model.transient_request_retries = 2
        self.cfg.model.request_timeout_sec = 4
        self.agent = SimpleNamespace(model="test-model")

    def test_503_then_success_does_not_use_old_poisoned_cache(self):
        with provider([ProviderError(503), "fresh result"]) as state, \
             patch.object(base, "_UNREACHABLE_MODELS", {"test-model"}):
            with resilient_transport(self.cfg):
                module = importlib.import_module("phasec.agents.context_agent")
                result = module.run_adk_agent_sync(self.agent, "original prompt")
            self.assertEqual(result, "fresh result")
            self.assertEqual(len(state.started), 2)
            self.assertEqual(state.closed, 2)
            self.assertTrue(all(k["new_message"].parts[0].text == "original prompt" for k in state.started))
            self.assertNotIn("test-model", adk._UNREACHABLE_MODELS)

    def test_exhausted_outage_does_not_disable_next_program(self):
        with provider([ProviderError(503)] * 3 + ["next program"]) as state:
            with self.assertRaises(ProviderError):
                run_request(self.cfg, self.agent, "program A")
            self.assertEqual(len(state.started), 3)
            self.assertEqual(run_request(self.cfg, self.agent, "program B"), "next program")
            self.assertEqual(len(state.started), 4)
            self.assertEqual(state.closed, 4)

    def test_404_is_not_retried_and_retains_invalid_model_guard(self):
        with provider([ProviderError(404)]) as state:
            with self.assertRaises(ProviderError):
                run_request(self.cfg, self.agent, "A")
            with self.assertRaisesRegex(RuntimeError, "previously unreachable"):
                run_request(self.cfg, self.agent, "B")
            self.assertEqual(len(state.started), 1)

    def test_transient_statuses_retry_but_auth_and_invalid_requests_do_not(self):
        for status in [429, 500, 502, 504]:
            with self.subTest(status=status), provider([ProviderError(status), "OK"]) as state:
                self.assertEqual(run_request(self.cfg, self.agent, "source"), "OK")
                self.assertEqual(len(state.started), 2)
        for error in [ProviderError(400), ProviderError(401), ProviderError(403), ValueError("bad tool")]:
            with self.subTest(error=error), provider([error]) as state:
                with self.assertRaises(type(error)):
                    run_request(self.cfg, self.agent, "source")
                self.assertEqual(len(state.started), 1)

    def test_expired_context_cancels_request_without_poisoning_following_call(self):
        async def slow():
            await asyncio.sleep(30)
            return "late"
        with provider([slow, "next context"]) as state:
            with self.assertRaises(TimeoutError), llm_budget(0.02):
                run_request(self.cfg, self.agent, "first")
            self.assertEqual(len(state.started), 1)
            self.assertEqual(run_request(self.cfg, self.agent, "second"), "next context")
            self.assertEqual(state.closed, 2)

    def test_backoff_and_retries_share_one_total_request_deadline(self):
        elapsed = [0.0]
        timeouts = []
        def fail(*args, **kwargs):
            timeouts.append(kwargs["timeout_sec"])
            elapsed[0] += 0.4
            raise ProviderError(503)
        def sleep(seconds):
            elapsed[0] += seconds
        with patch("phasec.extensions.resilient_requests.time.monotonic", side_effect=lambda: elapsed[0]), \
             patch("phasec.extensions.resilient_requests.time.sleep", side_effect=sleep), \
             patch.object(adk, "run_adk_agent_sync", side_effect=fail):
            with self.assertRaises(ProviderError):
                run_request(self.cfg, self.agent, "source", timeout_sec=2)
        self.assertEqual(len(timeouts), 2)
        self.assertAlmostEqual(timeouts[0], 2)
        self.assertAlmostEqual(timeouts[1], 0.6)
        self.assertLess(elapsed[0], 2)

    def test_program_cancellation_bypasses_retries(self):
        with patch.object(adk, "run_adk_agent_sync", side_effect=ProgramBudgetExceeded()) as call:
            with self.assertRaises(ProgramBudgetExceeded):
                run_request(self.cfg, self.agent, "source")
            self.assertEqual(call.call_count, 1)

    def test_all_agent_helpers_are_scoped_and_restored_on_failure(self):
        modules = [importlib.import_module(f"{namespace}.{role}_agent")
                   for namespace in ("phasec.agents", "phasec.extensions.agents")
                   for role in ("context", "instrumentation", "review", "repair")]
        originals = [m.run_adk_agent_sync for m in modules]
        with self.assertRaisesRegex(ValueError, "exit program"):
            with optional_preparation(self.cfg, None):
                invoke = modules[0].run_adk_agent_sync
                self.assertTrue(all(m.run_adk_agent_sync is invoke for m in modules))
                raise ValueError("exit program")
        self.assertEqual([m.run_adk_agent_sync for m in modules], originals)

    def test_default_profile_keeps_original_helpers(self):
        cfg = PipelineConfig()
        module = importlib.import_module("phasec.agents.context_agent")
        original = module.run_adk_agent_sync
        with optional_preparation(cfg, None):
            self.assertIs(module.run_adk_agent_sync, original)


if __name__ == "__main__":
    unittest.main()

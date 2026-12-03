"""Base Google ADK execution helper and response parsers for Phase C agents."""

from __future__ import annotations

import asyncio
import json
import logging
import re
import uuid
from typing import Any, Callable, Dict, List, Optional, Set

from google.adk.agents import Agent
from google.adk.runners import Runner
from google.adk.sessions import InMemorySessionService
from google.genai import client as _genai_client
from google.genai import types

from phasec.models.schemas import PipelineConfig

# Avoid noisy stacktraces from google_adk internal logger when network fallback is caught
logging.getLogger("google_adk").setLevel(logging.CRITICAL)
logging.getLogger("google_genai").setLevel(logging.WARNING)
logging.getLogger("httpx").setLevel(logging.WARNING)

# Guard google.genai.client.AsyncClient.aclose against RuntimeError('Event loop is closed')
# when garbage collection invokes AsyncClient.__del__ after an event loop has closed.
_orig_async_client_aclose = getattr(_genai_client.AsyncClient, "aclose", None)
if _orig_async_client_aclose is not None and not getattr(
    _genai_client.AsyncClient.aclose, "_phasec_patched", False
):

    async def _safe_async_client_aclose(self: Any) -> None:
        try:
            await _orig_async_client_aclose(self)
        except RuntimeError as exc:
            if "Event loop is closed" not in str(exc):
                raise
        except Exception:
            pass

    _safe_async_client_aclose._phasec_patched = True  # type: ignore[attr-defined]
    _genai_client.AsyncClient.aclose = _safe_async_client_aclose  # type: ignore[method-assign]


_PERSISTENT_LOOP: Optional[asyncio.AbstractEventLoop] = None
_UNREACHABLE_MODELS: Set[str] = set()


def _get_persistent_event_loop() -> asyncio.AbstractEventLoop:
    """Return a single persistent event loop for synchronous ADK agent invocations.

    Reusing a single event loop prevents `httpx.AsyncClient` TLS streams cached inside
    `google-adk` / `google-genai` from being bound to closed loops across sequential agent calls.
    """
    global _PERSISTENT_LOOP
    if _PERSISTENT_LOOP is None or _PERSISTENT_LOOP.is_closed():
        _PERSISTENT_LOOP = asyncio.new_event_loop()
        asyncio.set_event_loop(_PERSISTENT_LOOP)
    return _PERSISTENT_LOOP


def create_adk_agent(
    name: str,
    description: str,
    instruction: str,
    config: PipelineConfig,
    tools: Optional[List[Callable[..., Any]]] = None,
) -> Agent:
    """Create a Google ADK Agent with configured model, temperature, instruction, and tools."""
    gen_cfg = types.GenerateContentConfig(temperature=config.model.temperature)
    return Agent(
        name=name,
        model=config.model.model_name,
        description=description,
        instruction=instruction,
        tools=tools or [],
        generate_content_config=gen_cfg,
    )


async def _run_adk_agent_async(
    agent: Agent,
    user_prompt: str,
    app_name: str = "phasec_pipeline",
) -> str:
    """Execute an ADK Agent in a fresh, isolated InMemorySessionService session."""
    model_key = str(agent.model)
    if model_key in _UNREACHABLE_MODELS:
        raise RuntimeError(f"Model '{model_key}' previously unreachable or invalid; skipping redundant network call.")

    session_service = InMemorySessionService()
    user_id = "phasec_controller"
    session_id = f"session_{uuid.uuid4().hex}"
    await session_service.create_session(
        app_name=app_name,
        user_id=user_id,
        session_id=session_id,
    )
    runner = Runner(
        agent=agent,
        app_name=app_name,
        session_service=session_service,
    )
    content = types.Content(
        role="user",
        parts=[types.Part.from_text(text=user_prompt)],
    )
    text_chunks: List[str] = []
    try:
        async for event in runner.run_async(
            user_id=user_id,
            session_id=session_id,
            new_message=content,
        ):
            if event.content and event.content.parts:
                for part in event.content.parts:
                    if getattr(part, "text", None):
                        text_chunks.append(part.text)
    except Exception:
        _UNREACHABLE_MODELS.add(model_key)
        raise
    finally:
        try:
            await runner.close()
        except Exception:
            pass
    return "\n".join(text_chunks).strip()


def run_adk_agent_sync(
    agent: Agent,
    user_prompt: str,
    app_name: str = "phasec_pipeline",
) -> str:
    """Synchronously invoke an ADK Agent in an isolated session on the persistent event loop."""
    loop = _get_persistent_event_loop()
    return loop.run_until_complete(_run_adk_agent_async(agent, user_prompt, app_name=app_name))


_CODE_FENCE_RE = re.compile(r"```(?:c|cpp|c\+\+)?\s*\n(.*?)```", re.DOTALL | re.IGNORECASE)
_JSON_FENCE_RE = re.compile(r"```(?:json)?\s*\n(\{.*?\})\s*```", re.DOTALL | re.IGNORECASE)


def _strip_ompt_harness_drace_calls(c_code: str) -> str:
    """Remove any `drace_*` calls inserted inside Archer `ompt_signal` or `ompt_wait` helpers."""
    lines = c_code.splitlines()
    out: List[str] = []
    in_harness_fn = False
    brace_depth = 0
    harness_fn_re = re.compile(r"^\s*(?:static\s+|inline\s+)*void\s+ompt_(?:signal|wait)\s*\(")
    drace_call_re = re.compile(r"^\s*drace_(?:read|write|atomic_read|atomic_write)\s*\(")

    for line in lines:
        code = line.split("//", 1)[0]
        if not in_harness_fn and harness_fn_re.match(code):
            in_harness_fn = True
            brace_depth = 0

        if in_harness_fn:
            if drace_call_re.match(code):
                continue
            for ch in code:
                if ch == "{":
                    brace_depth += 1
                elif ch == "}":
                    brace_depth -= 1
                    if brace_depth <= 0:
                        in_harness_fn = False
                        break
        out.append(line)
    return "\n".join(out) + ("\n" if c_code.endswith("\n") else "")


def extract_c_code_from_response(text: str) -> str:
    """Extract C source code from an LLM response (either fenced code block or raw C source)."""
    m_json = _JSON_FENCE_RE.search(text)
    if m_json:
        try:
            data = json.loads(m_json.group(1))
            for key in ("instrumented_source", "repaired_source", "source_code", "code"):
                if isinstance(data.get(key), str) and data[key].strip():
                    return _strip_ompt_harness_drace_calls(data[key].strip() + "\n")
        except Exception:
            pass

    if text.strip().startswith("{") and text.strip().endswith("}"):
        try:
            data = json.loads(text.strip())
            for key in ("instrumented_source", "repaired_source", "source_code", "code"):
                if isinstance(data.get(key), str) and data[key].strip():
                    return _strip_ompt_harness_drace_calls(data[key].strip() + "\n")
        except Exception:
            pass

    matches = _CODE_FENCE_RE.findall(text)
    if matches:
        # Return the longest code block that looks like C code
        best = max(matches, key=len)
        return _strip_ompt_harness_drace_calls(best.strip() + "\n")

    return _strip_ompt_harness_drace_calls(text.strip() + "\n")


def extract_json_from_response(text: str) -> Optional[Dict[str, Any]]:
    """Extract a JSON object from an LLM response."""
    m = _JSON_FENCE_RE.search(text)
    if m:
        try:
            return json.loads(m.group(1))
        except Exception:
            pass
    first_brace = text.find("{")
    last_brace = text.rfind("}")
    if first_brace != -1 and last_brace > first_brace:
        try:
            return json.loads(text[first_brace : last_brace + 1])
        except Exception:
            pass
    return None


import json
from typing import Literal

from google import genai
from google.genai import types
from pydantic import BaseModel, model_validator

from .config import (
    API_KEY,
    MODEL,
    THINKING_LEVEL,
    MAX_OUTPUT_TOKENS,
    PROMPTS_DIR,
)


class MutationResponse(BaseModel):

    status: Literal[
        "SUCCESS",
        "NOT_APPLICABLE",
    ]

    source: str

    expected_label: Literal[
        "race",
        "no race",
        "not applicable",
    ]

    race_kind: str
    race_lines: list[int]
    variables: list[str]
    description: str
    validation_rationale: str

    @model_validator(mode="after")
    def validate_response(self):

        if self.status == "NOT_APPLICABLE":

            if self.expected_label != "not applicable":
                raise ValueError(
                    "NOT_APPLICABLE requires the "
                    "'not applicable' label."
                )

            if self.source.strip():
                raise ValueError(
                    "NOT_APPLICABLE must not contain source code."
                )

            if self.race_lines or self.variables or self.race_kind:
                raise ValueError(
                    "NOT_APPLICABLE must not contain race metadata."
                )

        elif self.status == "SUCCESS":

            if not self.source.strip():
                raise ValueError(
                    "SUCCESS requires complete source code."
                )

            if self.expected_label not in {"race", "no race"}:
                raise ValueError(
                    "SUCCESS requires a valid race label."
                )

        return self


_client = None


def create_mutation_client():

    global _client

    if not API_KEY:
        raise RuntimeError(
            "GEMINI_API_KEY or GOOGLE_API_KEY is not configured."
        )

    if _client is None:

        _client = genai.Client(
            api_key=API_KEY
        )

    return _client


def generate_mutation(payload):

    client = create_mutation_client()

    system_prompt = (
        PROMPTS_DIR / "system_prompt.txt"
    ).read_text(encoding="utf-8")

    response = client.models.generate_content(
        model=MODEL,

        contents=json.dumps(
            payload,
            ensure_ascii=False,
        ),

        config=types.GenerateContentConfig(

            system_instruction=system_prompt,

            thinking_config=types.ThinkingConfig(
                thinking_level=THINKING_LEVEL
            ),

            max_output_tokens=MAX_OUTPUT_TOKENS,

            response_mime_type="application/json",

            response_schema=MutationResponse,
        ),
    )

    if not response.text:

        finish_reasons = [
            str(candidate.finish_reason)
            for candidate in (response.candidates or [])
        ]

        raise RuntimeError(
            "Empty Gemini response. "
            f"Finish reasons: {finish_reasons}"
        )

    result = MutationResponse.model_validate_json(
        response.text
    )

    output = result.model_dump()

    output["generation_model"] = MODEL

    output["model_version"] = getattr(
        response,
        "model_version",
        None,
    )

    usage = response.usage_metadata

    output["usage"] = (
        usage.model_dump(mode="json")
        if usage
        else {}
    )

    return output

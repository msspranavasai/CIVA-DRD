
import hashlib
import difflib
import time
import re
from pathlib import Path

from .config import MAX_ATTEMPTS, MODEL
from .llm import generate_mutation
from .selector import pick_requirement
from .validator import validate_source


def log(message):
    """Print progress immediately."""
    print(f"    {message}", flush=True)


def sha256(source):
    """Generate a reproducible source fingerprint."""
    return hashlib.sha256(
        source.encode("utf-8")
    ).hexdigest()


def redact_error(error):
    """Prevent API credentials from appearing in logs."""

    message = str(error)

    message = re.sub(
        r"AIza[0-9A-Za-z_-]{20,}",
        "[REDACTED_API_KEY]",
        message,
    )

    return message


def validate_candidate(result, original_source, expected_label):
    """Validate the generated mutation and its metadata."""

    candidate = result.get("source", "")

    if not isinstance(candidate, str):
        raise ValueError("Generated source is not a string.")

    if not candidate.strip():
        raise ValueError("Generated source is empty.")

    if candidate.strip() == original_source.strip():
        raise ValueError("Generated source is unchanged.")

    if candidate.strip().startswith("```"):
        raise ValueError("Generated source contains Markdown fences.")

    predicted_label = result.get("expected_label", "")

    if predicted_label != expected_label:
        raise ValueError(
            f"Expected label '{expected_label}', "
            f"received '{predicted_label}'."
        )

    lines = candidate.splitlines()
    race_lines = result.get("race_lines", [])
    variables = result.get("variables", [])

    if not isinstance(race_lines, list):
        raise ValueError("Race lines must be a list.")

    if not isinstance(variables, list):
        raise ValueError("Variables must be a list.")

    for line in race_lines:

        if type(line) is not int:
            raise ValueError(
                f"Non-integer race line: {line}"
            )

        if line < 1 or line > len(lines):
            raise ValueError(
                f"Invalid race line {line}. "
                f"Source contains {len(lines)} lines."
            )

    if expected_label == "race":

        if not race_lines:
            raise ValueError(
                "Missing predicted race locations."
            )

        if not variables:
            raise ValueError(
                "Missing predicted race variables."
            )

        if not result.get("race_kind"):
            raise ValueError(
                "Missing predicted race classification."
            )

    else:

        if race_lines or variables or result.get("race_kind"):
            raise ValueError(
                "Race-free mutation contains race metadata."
            )

    if not result.get("description", "").strip():
        raise ValueError("Missing mutation description.")

    return candidate


def generate_diff(original_source, mutated_source):
    """Generate a unified diff for provenance and review."""

    return "\n".join(
        difflib.unified_diff(
            original_source.splitlines(),
            mutated_source.splitlines(),
            fromfile="original",
            tofile="mutated",
            lineterm="",
        )
    )


def mutation_agent(
    source_path,
    original_label,
    concurrency_model,
    level,
    mode,
    variant=0,
):
    """
    Generate and compile a controlled concurrency mutation.

    A compiler-accepted mutation is marked as pending
    independent ground-truth validation.

    Compilation does not establish race presence or absence.
    """

    started_at = time.perf_counter()

    source_path = Path(source_path)

    original_label = original_label.strip().lower()

    history = []

    # --------------------------------------------------
    # 1. Validate input
    # --------------------------------------------------

    if not source_path.is_file():
        raise FileNotFoundError(source_path)

    if level not in range(1, 6):
        raise ValueError(
            f"Unsupported mutation level: {level}"
        )

    source = source_path.read_text(encoding="utf-8")

    original_hash = sha256(source)

    mode_config = {
        "race-injection": {
            "required_seed_label": "no race",
            "expected_label": "race",
        },
        "race-preserving": {
            "required_seed_label": "race",
            "expected_label": "race",
        },
        "safe-preserving": {
            "required_seed_label": "no race",
            "expected_label": "no race",
        },
    }

    if mode not in mode_config:
        raise ValueError(f"Unknown mutation mode: {mode}")

    required_seed_label = mode_config[mode][
        "required_seed_label"
    ]

    expected_label = mode_config[mode][
        "expected_label"
    ]

    log(f"[SOURCE] {source_path.name}")
    log(f"[MODEL] {MODEL}")
    log(f"[CONCURRENCY] {concurrency_model}")
    log(f"[MODE] {mode}")
    log(f"[LEVEL] L{level}")
    log(f"[VARIANT] {variant + 1}")
    log(f"[LABEL] {original_label} -> {expected_label}")
    log(f"[SOURCE SIZE] {len(source.splitlines())} lines")

    if original_label != required_seed_label:

        log(
            "[SKIPPED] Original label is incompatible "
            "with the requested mutation mode."
        )

        return {
            "status": "INCOMPATIBLE_SEED",
            "original_label": original_label,
            "expected_label": expected_label,
            "history": [],
        }

    # --------------------------------------------------
    # 2. Validate the original program
    # --------------------------------------------------

    log("[BASELINE] Checking original program...")

    try:

        baseline = validate_source(
            source,
            source_path,
            concurrency_model,
        )

    except Exception as exc:

        error = redact_error(exc)

        log(
            f"[BASELINE ERROR] "
            f"{type(exc).__name__}: {error}"
        )

        return {
            "status": "BASELINE_VALIDATION_ERROR",
            "error": error,
            "history": [],
        }

    if not baseline["valid"]:

        log("[BASELINE] FAILED")

        log(
            "[COMPILER ERROR]\n"
            + baseline.get("stderr", "")[-4000:]
        )

        return {
            "status": "BASELINE_COMPILATION_FAILED",
            "validation": baseline,
            "history": [],
        }

    log("[BASELINE] PASSED")

    # --------------------------------------------------
    # 3. Select mutation requirement
    # --------------------------------------------------

    requirement = pick_requirement(
        source,
        concurrency_model,
        level,
        variant,
    )

    log(f"[RULE ID] {requirement['id']}")
    log(f"[RULE KIND] {requirement['kind']}")
    log(f"[RULE] {requirement['instruction']}")

    payload = {
        "source": source,
        "language": source_path.suffix,
        "concurrency_model": concurrency_model,
        "original_label": original_label,
        "expected_label": expected_label,
        "mode": mode,
        "level": level,
        "variant": variant,
        "requirement": requirement,
    }

    last_failure = "GENERATION_FAILED"

    # --------------------------------------------------
    # 4. Generate and validate mutations
    # --------------------------------------------------

    for attempt in range(1, MAX_ATTEMPTS + 1):

        attempt_started = time.perf_counter()

        stage = "GENERATION"

        log("-" * 60)

        log(
            f"[ATTEMPT {attempt}/{MAX_ATTEMPTS}] "
            f"{requirement['id']}"
        )

        try:

            # ------------------------------------------
            # Gemini generation
            # ------------------------------------------

            log(f"[GEMINI] Sending request to {MODEL}...")

            result = generate_mutation(payload)

            generation_time = (
                time.perf_counter() - attempt_started
            )

            log(
                f"[GEMINI] Response received in "
                f"{generation_time:.2f}s"
            )

            log(
                f"[GEMINI STATUS] "
                f"{result.get('status', 'UNKNOWN')}"
            )

            usage = result.get("usage") or {}

            if usage:

                log(
                    f"[TOKENS] "
                    f"Input: {usage.get('prompt_token_count', 'N/A')} | "
                    f"Output: {usage.get('candidates_token_count', 'N/A')} | "
                    f"Thinking: {usage.get('thoughts_token_count', 'N/A')} | "
                    f"Total: {usage.get('total_token_count', 'N/A')}"
                )

            # ------------------------------------------
            # Handle inapplicable mutation rules
            # ------------------------------------------

            if result.get("status") == "NOT_APPLICABLE":

                log(
                    "[NOT APPLICABLE] Selected mutation "
                    "rule cannot be applied to this seed."
                )

                history.append({
                    "attempt": attempt,
                    "status": "NOT_APPLICABLE",
                    "generation_time_seconds": round(
                        generation_time, 3
                    ),
                    "description": result.get(
                        "description", ""
                    ),
                    "validation_rationale": result.get(
                        "validation_rationale", ""
                    ),
                    "usage": usage,
                })

                return {
                    "status": "NOT_APPLICABLE",
                    "requirement": requirement,
                    "original_sha256": original_hash,
                    "generation_model": MODEL,
                    "level": level,
                    "mode": mode,
                    "variant": variant,
                    "history": history,
                }

            if result.get("status") != "SUCCESS":

                raise ValueError(
                    f"Unexpected generation status: "
                    f"{result.get('status')}"
                )

            # ------------------------------------------
            # Validate generated source and metadata
            # ------------------------------------------

            stage = "CANDIDATE_VALIDATION"

            log("[CANDIDATE] Validating generated response...")

            candidate = validate_candidate(
                result,
                source,
                expected_label,
            )

            candidate_hash = sha256(candidate)

            log("[CANDIDATE] PASSED")

            log(
                f"[MUTATED SIZE] "
                f"{len(candidate.splitlines())} lines"
            )

            log(
                f"[PREDICTED LABEL] "
                f"{result['expected_label']}"
            )

            log(
                f"[PREDICTED RACE KIND] "
                f"{result.get('race_kind') or 'N/A'}"
            )

            log(
                f"[PREDICTED RACE LINES] "
                f"{result.get('race_lines', [])}"
            )

            log(
                f"[PREDICTED VARIABLES] "
                f"{result.get('variables', [])}"
            )

            log(
                f"[MUTATION] "
                f"{result.get('description', '')}"
            )

            # ------------------------------------------
            # Compiler validation
            # ------------------------------------------

            stage = "COMPILER_VALIDATION"

            log("[COMPILER] Validating mutated program...")

            compile_started = time.perf_counter()

            validation = validate_source(
                candidate,
                source_path,
                concurrency_model,
            )

            compile_time = (
                time.perf_counter() - compile_started
            )

            attempt_time = (
                time.perf_counter() - attempt_started
            )

            history.append({
                "attempt": attempt,
                "status": (
                    "COMPILED"
                    if validation["valid"]
                    else "COMPILATION_FAILED"
                ),
                "candidate_sha256": candidate_hash,
                "candidate_source": candidate,
                "generation_time_seconds": round(
                    generation_time, 3
                ),
                "compilation_time_seconds": round(
                    compile_time, 3
                ),
                "attempt_time_seconds": round(
                    attempt_time, 3
                ),
                "validation": validation,
                "usage": usage,
            })

            if not validation["valid"]:

                last_failure = "COMPILATION_FAILED"

                log(
                    f"[COMPILER] FAILED "
                    f"({compile_time:.2f}s)"
                )

                compiler_error = redact_error(
                    validation.get("stderr", "")
                )

                log(
                    "[COMPILER ERROR]\n"
                    + compiler_error[-4000:]
                )

                payload["previous_compiler_error"] = (
                    compiler_error[-8000:]
                )

                payload["previous_candidate"] = candidate

                payload["retry_instruction"] = (
                    "The previous candidate failed compiler "
                    "validation. Correct the compiler errors "
                    "while preserving the requested mutation "
                    "rule and expected concurrency behavior. "
                    "Return the complete corrected program."
                )

            else:

                # --------------------------------------
                # Successful compiler validation
                # --------------------------------------

                log(
                    f"[COMPILER] PASSED "
                    f"({compile_time:.2f}s)"
                )

                diff = generate_diff(
                    source,
                    candidate,
                )

                total_time = (
                    time.perf_counter() - started_at
                )

                log("-" * 60)
                log("[RESULT] COMPILED_PENDING_REVIEW")
                log("[GROUND TRUTH] Not yet established")
                log(f"[SHA256] {candidate_hash}")
                log(f"[TOTAL TIME] {total_time:.2f}s")

                return {
                    "status": "COMPILED_PENDING_REVIEW",

                    "requirement": requirement,

                    "original_sha256": original_hash,
                    "mutated_sha256": candidate_hash,

                    "level": level,
                    "mode": mode,
                    "variant": variant,

                    "original_label": original_label,

                    "baseline_validation": baseline,
                    "validation": validation,

                    "ground_truth": {
                        "status": "PENDING",
                        "label": None,
                        "validator": None,
                        "race_lines": [],
                        "variables": [],
                    },

                    "attempts": attempt,
                    "history": history,
                    "diff": diff,

                    "total_time_seconds": round(
                        total_time, 3
                    ),

                    **{
                        key: value
                        for key, value in result.items()
                        if key != "status"
                    },
                }

        # ----------------------------------------------
        # Handle exceptions
        # ----------------------------------------------

        except Exception as exc:

            error = redact_error(exc)

            last_failure = {
                "GENERATION": "GENERATION_FAILED",
                "CANDIDATE_VALIDATION": "INVALID_CANDIDATE",
                "COMPILER_VALIDATION": "COMPILER_VALIDATION_ERROR",
            }.get(stage, "GENERATION_FAILED")

            log(
                f"[ERROR] Stage: {stage}"
            )

            log(
                f"[ERROR] {type(exc).__name__}: "
                f"{error}"
            )

            history.append({
                "attempt": attempt,
                "status": last_failure,
                "stage": stage,
                "error_type": type(exc).__name__,
                "error": error,
                "attempt_time_seconds": round(
                    time.perf_counter() - attempt_started,
                    3,
                ),
            })

            if stage == "CANDIDATE_VALIDATION":

                payload["previous_validation_error"] = (
                    error
                )

                payload["retry_instruction"] = (
                    "Correct the previous response validation "
                    "error. Follow the required JSON schema "
                    "and return a complete valid mutation."
                )

        # ----------------------------------------------
        # Retry
        # ----------------------------------------------

        if attempt < MAX_ATTEMPTS:

            delay = min(2 ** attempt, 10)

            log(
                f"[RETRY] Retrying in {delay}s..."
            )

            time.sleep(delay)

    # --------------------------------------------------
    # 5. All attempts exhausted
    # --------------------------------------------------

    total_time = time.perf_counter() - started_at

    log("-" * 60)
    log(f"[RESULT] {last_failure}")
    log(f"[ATTEMPTS] {MAX_ATTEMPTS}")
    log(f"[TOTAL TIME] {total_time:.2f}s")

    return {
        "status": last_failure,

        "requirement": requirement,

        "original_sha256": original_hash,
        "original_label": original_label,
        "expected_label": expected_label,

        "generation_model": MODEL,

        "level": level,
        "mode": mode,
        "variant": variant,

        "baseline_validation": baseline,

        "attempts": MAX_ATTEMPTS,
        "history": history,

        "total_time_seconds": round(
            total_time, 3
        ),
    }

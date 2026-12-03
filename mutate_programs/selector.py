import json
import hashlib

from .config import REQUIREMENTS_DIR


def normalize_model(model):
    model = model.strip().lower()

    if "openmp" in model:
        return "openmp"

    if "pthread" in model:
        return "pthreads"

    raise ValueError(f"Unsupported concurrency model: {model}")


def load_requirements(model, level):
    model = normalize_model(model)

    path = REQUIREMENTS_DIR / f"{model}.json"

    with path.open() as f:
        requirements = json.load(f)

    return requirements[f"level_{level}"]


def pick_requirement(source, model, level, variant=0):
    requirements = load_requirements(model, level)

    digest = hashlib.sha256(
        source.encode("utf-8")
    ).hexdigest()

    index = (int(digest, 16) + variant) % len(requirements)

    return requirements[index]


def get_requirement_by_id(model, level, requirement_id):
    for requirement in load_requirements(model, level):
        if requirement["id"] == requirement_id:
            return requirement

    raise ValueError(
        f"Requirement not found: {requirement_id}"
    )
import os
import shlex
from pathlib import Path

from dotenv import load_dotenv


AGENT_DIR = Path(__file__).resolve().parent
ROOT_DIR = AGENT_DIR.parent

load_dotenv(ROOT_DIR / ".env")
load_dotenv(AGENT_DIR / ".env")

PROGRAMS_DIR = ROOT_DIR / "programs"

SOURCE_DIRS = {
    "dataracebench": PROGRAMS_DIR / "dataracebench",
    "drd_programs": PROGRAMS_DIR / "drd_programs",
}

OUTPUT_DIR = PROGRAMS_DIR / "mutated_programs"
KEY_PATH = OUTPUT_DIR / "key.csv"

METADATA_DIR = AGENT_DIR / "metadata"
PROMPTS_DIR = AGENT_DIR / "prompts"
REQUIREMENTS_DIR = AGENT_DIR / "requirements"

API_KEY = os.getenv("GEMINI_API_KEY") or os.getenv("GOOGLE_API_KEY")

MODEL = os.getenv("MUTATION_MODEL", "gemini-4-neon")
DETECTION_MODEL = os.getenv(
    "DETECTION_MODEL", "gemini-4-argon"
)

THINKING_LEVEL = os.getenv(
    "MUTATION_THINKING_LEVEL", "HIGH"
)

MAX_OUTPUT_TOKENS = int(
    os.getenv("MUTATION_MAX_OUTPUT_TOKENS", "32768")
)

MAX_ATTEMPTS = int(
    os.getenv("MUTATION_MAX_ATTEMPTS", "3")
)

CC = os.getenv("MUTATION_CC", "clang")
CXX = os.getenv("MUTATION_CXX", "clang++")

CFLAGS = shlex.split(os.getenv("MUTATION_CFLAGS", ""))
CXXFLAGS = shlex.split(os.getenv("MUTATION_CXXFLAGS", ""))

TIMEOUT = int(os.getenv("MUTATION_TIMEOUT", "60"))

CSV_HEADER = [
    "file",
    "label",
    "Model",
    "race_lines",
    "race_kind",
    "",
    "variable",
    "program",
    "benchmark",
]

if MODEL.removeprefix("models/") == DETECTION_MODEL.removeprefix("models/"):
    raise RuntimeError(
        "Mutation and detection models must be different."
    )
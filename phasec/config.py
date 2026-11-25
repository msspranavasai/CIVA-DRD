"""Configuration loading and environment resolution for the Phase C pipeline."""

from __future__ import annotations

import os
from pathlib import Path
from typing import Any, Dict, Optional
import yaml
from dotenv import load_dotenv

from phasec.models.schemas import EvaluationMode, PipelineConfig

PROJECT_ROOT = Path(__file__).resolve().parent.parent


def load_environment(env_path: Optional[Path] = None) -> None:
    """Load environment variables from .env or civa/.env without logging secrets."""
    if env_path and env_path.exists():
        load_dotenv(env_path, override=False)
        return
    root_env = PROJECT_ROOT / ".env"
    civa_env = PROJECT_ROOT / "civa" / ".env"
    if root_env.exists():
        load_dotenv(root_env, override=False)
    if civa_env.exists():
        load_dotenv(civa_env, override=False)


def _deep_merge(base: Dict[str, Any], override: Dict[str, Any]) -> Dict[str, Any]:
    merged = dict(base)
    for k, v in override.items():
        if k in merged and isinstance(merged[k], dict) and isinstance(v, dict):
            merged[k] = _deep_merge(merged[k], v)
        else:
            merged[k] = v
    return merged


def load_config(
    config_path: Optional[str | Path] = None,
    evaluation_mode: Optional[str | EvaluationMode] = None,
    model_name: Optional[str] = None,
    allow_deterministic_fallback: Optional[bool] = None,
) -> PipelineConfig:
    """Load PipelineConfig from default.yaml, optional override YAML, and env/CLI overrides."""
    load_environment()

    default_yaml = PROJECT_ROOT / "config" / "default.yaml"
    data: Dict[str, Any] = {}
    if default_yaml.exists():
        with open(default_yaml, "r", encoding="utf-8") as f:
            data = yaml.safe_load(f) or {}

    if config_path is not None:
        cp = Path(config_path)
        if not cp.is_absolute():
            cp = (PROJECT_ROOT / cp).resolve() if (PROJECT_ROOT / cp).exists() else cp.resolve()
        if cp.exists():
            with open(cp, "r", encoding="utf-8") as f:
                override_data = yaml.safe_load(f) or {}
            data = _deep_merge(data, override_data)

    cfg = PipelineConfig.model_validate(data)

    # Apply environment variable overrides if present
    env_mode = os.environ.get("PHASEC_EVALUATION_MODE")
    if env_mode:
        cfg.evaluation_mode = EvaluationMode(env_mode)
    env_model = os.environ.get("PHASEC_MODEL_NAME")
    if env_model:
        cfg.model.model_name = env_model
    env_clang = os.environ.get("PHASEC_CLANG_BINARY")
    if env_clang:
        cfg.compiler.c_compiler = env_clang
    env_clang_fmt = os.environ.get("PHASEC_CLANG_FORMAT_BINARY")
    if env_clang_fmt:
        cfg.compiler.clang_format = env_clang_fmt

    # Apply explicit function arguments
    if evaluation_mode is not None:
        cfg.evaluation_mode = (
            evaluation_mode
            if isinstance(evaluation_mode, EvaluationMode)
            else EvaluationMode(evaluation_mode)
        )
    if model_name is not None:
        cfg.model.model_name = model_name
    if allow_deterministic_fallback is not None:
        cfg.model.allow_deterministic_fallback = allow_deterministic_fallback

    # Resolve relative paths against PROJECT_ROOT
    drace_inc = Path(cfg.compiler.drace_include_dir)
    if not drace_inc.is_absolute():
        cfg.compiler.drace_include_dir = str((PROJECT_ROOT / drace_inc).resolve())
    drace_lib = Path(cfg.compiler.drace_lib_path)
    if not drace_lib.is_absolute():
        cfg.compiler.drace_lib_path = str((PROJECT_ROOT / drace_lib).resolve())
    pri_lib = Path(cfg.compiler.pri_lib_path)
    if not pri_lib.is_absolute():
        cfg.compiler.pri_lib_path = str((PROJECT_ROOT / pri_lib).resolve())
    runs_dir = Path(cfg.storage.runs_root_dir)
    if not runs_dir.is_absolute():
        cfg.storage.runs_root_dir = str((PROJECT_ROOT / runs_dir).resolve())

    return cfg


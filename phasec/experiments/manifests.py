"""Manifest loading, CSV ground-truth parsing, subset filtering, and directory discovery for Phase C experiments."""

from __future__ import annotations

import csv
import io
import json
import re
from pathlib import Path
from typing import Dict, List, Optional, Set
import yaml

from phasec.config import PROJECT_ROOT
from phasec.models.schemas import (
    BatchManifest,
    ConcurrencyModel,
    ManifestProgramEntry,
    RaceVerdict,
)
from phasec.tools.source_inspection import detect_concurrency_model

_EXPECT_COMMENT_RE = re.compile(r"//\s*EXPECT\s*:\s*(NO\s+RACE|RACE)", re.IGNORECASE)
_LINE_RANGE_RE = re.compile(r"lines?\s+(\d+)\s*(?:to|-)\s*(\d+)", re.IGNORECASE)
_SINGLE_LINE_RE = re.compile(r"\bline\s+(\d+)\b", re.IGNORECASE)
_PROG_NUM_RE = re.compile(r"^P?(\d+)$", re.IGNORECASE)
_PROG_RANGE_RE = re.compile(r"^P?(\d+)\s*-\s*P?(\d+)$", re.IGNORECASE)


def _resolve_source_path(raw_path: str, base_dir: Path) -> str:
    p = Path(raw_path)
    if p.is_absolute() and p.exists():
        return str(p.resolve())
    cand1 = (base_dir / p).resolve()
    if cand1.exists():
        return str(cand1)
    cand2 = (PROJECT_ROOT / p).resolve()
    if cand2.exists():
        return str(cand2)
    return str(p.resolve())


def parse_expected_lines(race_location_str: Optional[str]) -> List[int]:
    """Parse line numbers and ranges from a CSV 'Race location' field.

    Examples:
      - 'line 41 and line 49' -> [41, 49]
      - 'lines 303 to 308 and lines 310 to 311' -> [303, 304, 305, 306, 307, 308, 310, 311]
      - 'line 140, line 142, line 148 and line 156' -> [140, 142, 148, 156]
    """
    if not race_location_str or not race_location_str.strip():
        return []

    lines_set: Set[int] = set()
    text = race_location_str.strip()

    for m_range in _LINE_RANGE_RE.finditer(text):
        start_l = int(m_range.group(1))
        end_l = int(m_range.group(2))
        if start_l <= end_l and (end_l - start_l) <= 500:
            for lno in range(start_l, end_l + 1):
                lines_set.add(lno)

    # Remove matched ranges before scanning individual numbers
    remaining = _LINE_RANGE_RE.sub(" ", text)
    for m_single in _SINGLE_LINE_RE.finditer(remaining):
        lines_set.add(int(m_single.group(1)))

    # Fallback: if the cell just contains comma-separated numbers
    if not lines_set:
        for m_num in re.finditer(r"\b(\d+)\b", text):
            lines_set.add(int(m_num.group(1)))

    return sorted(lines_set)


def _program_sort_key(entry: ManifestProgramEntry) -> tuple[int, str]:
    m = re.match(r"^P(\d+)$", entry.program_id, re.IGNORECASE)
    if m:
        return (0, f"{int(m.group(1)):06d}")
    return (1, entry.program_id.lower())


def filter_manifest_entries(
    entries: List[ManifestProgramEntry],
    selector: Optional[str],
) -> List[ManifestProgramEntry]:
    """Filter a list of ManifestProgramEntry objects using a flexible selector string.

    Supported selector formats:
      - None, '', 'all', '*': all programs
      - Single ID/file/number: 'P4', 'p4', '4', 'P4.c', 'P5.cpp'
      - Ranges & comma/space lists: 'P1-P10', '1-10', 'P1, P4, P5, P10, P12', 'P1-P5,P12'
      - Keyword filters: 'openmp', 'pthreads', 'race', 'no race', 'norace',
        or benchmark suite substring ('SCTBench', 'Archer', 'PolyBench', 'Rodinia', 'LLVM', 'NAS', 'BOTS')
      - Combined filters with '+': e.g. 'pthreads+race', 'openmp+archer'
    """
    if selector is None:
        return list(entries)
    sel = selector.strip()
    if not sel or sel.lower() in ("all", "*"):
        return list(entries)

    # Handle combined '+' filters like 'pthreads+race' or 'openmp+archer'
    if "+" in sel and "," not in sel:
        current = list(entries)
        for sub in sel.split("+"):
            current = filter_manifest_entries(current, sub.strip())
        return current

    low = sel.lower()
    if low in ("openmp", "omp"):
        return [e for e in entries if e.concurrency_model == ConcurrencyModel.OPENMP]
    if low in ("pthreads", "pthread"):
        return [e for e in entries if e.concurrency_model == ConcurrencyModel.PTHREADS]
    if low == "race":
        return [e for e in entries if e.expected_verdict == RaceVerdict.RACE]
    if low in ("no race", "no_race", "norace"):
        return [e for e in entries if e.expected_verdict == RaceVerdict.NO_RACE]

    # Try parsing as IDs / ranges / filenames (comma or whitespace separated)
    tokens = [t.strip() for t in re.split(r"[,\s]+", sel) if t.strip()]
    wanted_ids: Set[str] = set()
    wanted_files: Set[str] = set()
    all_tokens_are_id_or_range = True

    for tok in tokens:
        m_range = _PROG_RANGE_RE.match(tok)
        if m_range:
            lo, hi = int(m_range.group(1)), int(m_range.group(2))
            if lo > hi:
                lo, hi = hi, lo
            for num in range(lo, hi + 1):
                wanted_ids.add(f"p{num}")
            continue

        m_prog = _PROG_NUM_RE.match(tok)
        if m_prog:
            wanted_ids.add(f"p{int(m_prog.group(1))}")
            wanted_ids.add(tok.lower())
            continue

        if tok.lower().endswith((".c", ".cpp", ".cc", ".cxx")):
            wanted_files.add(tok.lower())
            wanted_ids.add(Path(tok).stem.lower())
            continue

        # Check if exact program_id exists
        if any(e.program_id.lower() == tok.lower() for e in entries):
            wanted_ids.add(tok.lower())
            continue

        all_tokens_are_id_or_range = False

    if all_tokens_are_id_or_range and (wanted_ids or wanted_files):
        matched = [
            e
            for e in entries
            if e.program_id.lower() in wanted_ids
            or Path(e.source_path).name.lower() in wanted_files
            or Path(e.source_path).stem.lower() in wanted_ids
        ]
        return sorted(matched, key=_program_sort_key)

    # Otherwise, treat selector as a benchmark suite / tag / substring filter
    matched_by_tag = [
        e
        for e in entries
        if (e.benchmark_suite and low in e.benchmark_suite.lower())
        or any(low in t.lower() for t in e.tags)
        or low in e.program_id.lower()
    ]
    return sorted(matched_by_tag, key=_program_sort_key)


def load_manifest_from_csv(
    csv_path: str | Path,
    programs_dir: str | Path,
    subset_selector: Optional[str] = None,
    manifest_id: Optional[str] = None,
) -> BatchManifest:
    """Load a BatchManifest from a ground-truth CSV/TSV file and a benchmark programs directory."""
    cp = Path(csv_path).expanduser().resolve()
    if not cp.exists():
        alt = (PROJECT_ROOT / csv_path).resolve()
        if alt.exists():
            cp = alt
        else:
            raise FileNotFoundError(f"Ground-truth CSV file not found: {csv_path}")

    pdir = Path(programs_dir).expanduser().resolve()
    if not pdir.exists():
        alt_dir = (PROJECT_ROOT / programs_dir).resolve()
        if alt_dir.exists():
            pdir = alt_dir
        else:
            raise FileNotFoundError(f"Benchmark programs directory not found: {programs_dir}")

    raw_text = cp.read_text(encoding="utf-8-sig")
    first_line = raw_text.splitlines()[0] if raw_text.splitlines() else ""
    delimiter = "\t" if "\t" in first_line and first_line.count("\t") >= first_line.count(",") else ","

    reader = csv.DictReader(io.StringIO(raw_text), delimiter=delimiter)
    entries: List[ManifestProgramEntry] = []

    for row in reader:
        # Normalize keys case-insensitively
        norm: Dict[str, str] = {
            (k.strip().lower() if k else ""): (v.strip() if v else "")
            for k, v in row.items()
        }
        prog_id = norm.get("id") or norm.get("program_id") or ""
        file_col = norm.get("file") or norm.get("filename") or ""
        model_col = norm.get("model") or norm.get("concurrency_model") or ""
        label_col = norm.get("label") or norm.get("expected_verdict") or norm.get("ground_truth") or ""
        loc_col = norm.get("race location") or norm.get("race_location") or ""
        changed_col = norm.get("what changed") or norm.get("what_changed") or ""
        bench_col = norm.get("benchmark") or norm.get("suite") or ""

        if not prog_id and not file_col:
            continue
        if not prog_id:
            prog_id = Path(file_col).stem

        # Resolve source file inside programs_dir
        src_candidate: Optional[Path] = None
        if file_col:
            c1 = pdir / file_col
            if c1.exists():
                src_candidate = c1
        if src_candidate is None:
            for ext in (".c", ".cpp", ".cc", ".cxx"):
                c2 = pdir / f"{prog_id}{ext}"
                if c2.exists():
                    src_candidate = c2
                    break
        if src_candidate is None:
            # Keep expected path so error reporting is explicit if file is missing
            src_candidate = pdir / (file_col or f"{prog_id}.c")

        # Map concurrency model
        c_model: Optional[ConcurrencyModel] = None
        m_low = model_col.lower()
        if "openmp" in m_low or m_low == "omp":
            c_model = ConcurrencyModel.OPENMP
        elif "pthread" in m_low:
            c_model = ConcurrencyModel.PTHREADS
        elif src_candidate.exists():
            c_model = detect_concurrency_model(src_candidate.read_text(encoding="utf-8", errors="ignore"))

        # Map ground-truth label
        exp_verdict: Optional[RaceVerdict] = None
        l_low = label_col.lower().strip()
        if l_low in ("no race", "no_race", "norace", "no", "false", "0", "tn"):
            exp_verdict = RaceVerdict.NO_RACE
        elif l_low in ("race", "yes", "true", "1", "tp"):
            exp_verdict = RaceVerdict.RACE

        exp_lines = parse_expected_lines(loc_col)
        tags: List[str] = []
        if c_model:
            tags.append(c_model.value)
        if exp_verdict:
            tags.append(exp_verdict.value.lower())
        if bench_col:
            tags.append(bench_col)
        if src_candidate.suffix.lower() in (".cpp", ".cc", ".cxx"):
            tags.append("cpp")
        else:
            tags.append("c")

        entries.append(
            ManifestProgramEntry(
                program_id=prog_id,
                source_path=str(src_candidate.resolve()),
                concurrency_model=c_model,
                expected_verdict=exp_verdict,
                expected_lines=exp_lines,
                race_location_text=loc_col or None,
                what_changed=changed_col or None,
                benchmark_suite=bench_col or None,
                tags=tags,
            )
        )

    entries = sorted(entries, key=_program_sort_key)
    filtered = filter_manifest_entries(entries, subset_selector)

    return BatchManifest(
        manifest_id=manifest_id or f"csv_{cp.stem}",
        description=f"CSV-loaded benchmark manifest from {cp.name} ({len(filtered)}/{len(entries)} programs selected)",
        programs=filtered,
    )


def load_manifest(manifest_path: str | Path) -> BatchManifest:
    """Load a BatchManifest from a JSON or YAML file."""
    mp = Path(manifest_path).resolve()
    if not mp.exists():
        alt = (PROJECT_ROOT / manifest_path).resolve()
        if alt.exists():
            mp = alt
        else:
            raise FileNotFoundError(f"Manifest file not found: {manifest_path}")

    raw_text = mp.read_text(encoding="utf-8")
    if mp.suffix.lower() in (".yaml", ".yml"):
        data = yaml.safe_load(raw_text)
    else:
        data = json.loads(raw_text)

    manifest = BatchManifest.model_validate(data)
    for entry in manifest.programs:
        entry.source_path = _resolve_source_path(entry.source_path, mp.parent)
        if entry.phase_b_source_path:
            entry.phase_b_source_path = _resolve_source_path(entry.phase_b_source_path, mp.parent)
        if entry.concurrency_model is None and Path(entry.source_path).exists():
            src = Path(entry.source_path).read_text(encoding="utf-8")
            entry.concurrency_model = detect_concurrency_model(src)
    return manifest


def build_manifest_from_directory(
    directory_path: str | Path,
    pattern: str = "*.c*",
    manifest_id: Optional[str] = None,
) -> BatchManifest:
    """Discover C/C++ programs in a directory and construct a BatchManifest."""
    dp = Path(directory_path).resolve()
    if not dp.exists():
        alt = (PROJECT_ROOT / directory_path).resolve()
        if alt.exists():
            dp = alt
        else:
            raise FileNotFoundError(f"Benchmark directory not found: {directory_path}")

    entries: List[ManifestProgramEntry] = []
    for c_file in sorted(dp.glob(pattern)):
        if not c_file.is_file() or c_file.suffix.lower() not in (".c", ".cpp", ".cc", ".cxx"):
            continue
        code = c_file.read_text(encoding="utf-8", errors="ignore")
        c_model = detect_concurrency_model(code)
        exp_verdict: Optional[RaceVerdict] = None
        m_exp = _EXPECT_COMMENT_RE.search(code)
        if m_exp:
            tok = m_exp.group(1).upper().replace(" ", "_")
            exp_verdict = RaceVerdict.NO_RACE if tok == "NO_RACE" else RaceVerdict.RACE
        elif "norace" in c_file.stem.lower():
            exp_verdict = RaceVerdict.NO_RACE
        elif "race" in c_file.stem.lower():
            exp_verdict = RaceVerdict.RACE

        entries.append(
            ManifestProgramEntry(
                program_id=c_file.stem,
                source_path=str(c_file.resolve()),
                concurrency_model=c_model,
                expected_verdict=exp_verdict,
                tags=[c_model.value, dp.name],
            )
        )

    entries = sorted(entries, key=_program_sort_key)
    return BatchManifest(
        manifest_id=manifest_id or f"dir_{dp.name}",
        description=f"Directory-discovered benchmark manifest from {dp}",
        programs=entries,
    )

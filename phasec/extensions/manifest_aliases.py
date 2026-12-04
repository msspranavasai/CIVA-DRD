"""Read the 434-program key's `race_lines` column as the expected race location.

`load_manifest_from_csv` (protected) reads `race location` / `race_location`
only, so `programs/drd_programs/key.csv`, which calls the column `race_lines`
(`P4.c:41, P4.c:49`), produced no expected locations at all. The CSV is read
unchanged; a normalized copy is passed to the upstream loader. Expected
locations are reporting metadata: in blind evaluation they never reach the agents.
"""
from __future__ import annotations

import csv
import io
import tempfile
from pathlib import Path

ALIASES = ("race_lines", "race lines", "race_line")


def load_manifest_from_csv(csv_path, programs_dir, subset_selector=None, manifest_id=None):
    from phasec.config import PROJECT_ROOT
    from phasec.experiments.manifests import load_manifest_from_csv as upstream
    path = Path(csv_path).expanduser()
    if not path.exists() and (PROJECT_ROOT / csv_path).exists():
        path = PROJECT_ROOT / csv_path
    if not path.exists():
        return upstream(csv_path, programs_dir, subset_selector=subset_selector, manifest_id=manifest_id)
    text = path.read_text(encoding="utf-8-sig")
    first = text.splitlines()[0] if text.splitlines() else ""
    delimiter = "\t" if "\t" in first and first.count("\t") >= first.count(",") else ","
    rows = list(csv.reader(io.StringIO(text), delimiter=delimiter))
    if not rows:
        return upstream(csv_path, programs_dir, subset_selector=subset_selector, manifest_id=manifest_id)
    header = [h.strip().lower() for h in rows[0]]
    if "race location" in header or "race_location" in header or not any(a in header for a in ALIASES):
        return upstream(csv_path, programs_dir, subset_selector=subset_selector, manifest_id=manifest_id)
    column = next(i for i, h in enumerate(header) if h in ALIASES)
    rows[0] = list(rows[0])
    rows[0][column] = "race location"
    if programs_dir is not None and not Path(programs_dir).is_absolute() and not Path(programs_dir).exists():
        programs_dir = PROJECT_ROOT / programs_dir
    with tempfile.TemporaryDirectory(prefix="civa_manifest_") as tmp:
        normalized = Path(tmp) / path.name
        with open(normalized, "w", newline="", encoding="utf-8") as stream:
            csv.writer(stream, delimiter=delimiter).writerows(rows)
        return upstream(normalized, programs_dir, subset_selector=subset_selector, manifest_id=manifest_id)

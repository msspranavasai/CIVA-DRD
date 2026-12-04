#!/usr/bin/env python3
"""Score whether each tool reported the labelled race location, not only the verdict.

Run this where the labels are (never on a shared cluster). For every program a tool
calls RACE and the key also calls race (a TP), the reported lines are compared with
the key's race lines:

  all      every labelled line was reported
  some     at least one labelled line was reported, but not all
  none     lines were reported, none of them labelled
  unknown  the tool reported a race without usable lines
  no_label the key has no race location for this program

`--tolerance N` accepts a reported line within N lines of a labelled one (default 0).
Two location-aware accuracies are given, because which rule to use is a methodology
choice: `any` counts a TP as correct with all/some, `all` only with all.

CIVA locations come from the results CSV (`Detected_Original_Line_Pairs`). With
`--civa-runs`, programs whose mapping was unavailable are mapped again from the saved
artifacts with the v2 mapping (split literals, deduplicated includes).

    python tools/score_locations.py \
        --key programs/drd_programs/key.csv --key programs/dataracebench/key.csv \
        --civa results/combined_civa_640_results.csv --civa-runs RUN_DIR [RUN_DIR ...] \
        --tool Archer=archer_641_results.csv --tool TSan=tsan_641_results.csv \
        --tool ROMP=romp_641_results.csv --exclude P138 --out-dir location_scores
"""
from __future__ import annotations

import argparse
import csv
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))


def numbers(text):
    return [int(n) for n in re.findall(r"(?<![\w.])(\d+)(?![\w.])", text or "")]


def key_lines(text):
    text = text or ""
    if re.search(r"\.\w+:\d+", text):          # P4.c:41, P4.c:49
        return sorted({int(n) for n in re.findall(r":(\d+)", text)})
    return sorted(set(numbers(text)))          # line 33 and line 36


def load_keys(paths):
    keys = {}
    for path in paths:
        with open(path, encoding="utf-8-sig") as f:
            for row in csv.DictReader(f):
                r = {k.strip().lower(): (v or "").strip() for k, v in row.items() if k}
                pid = Path(r.get("file") or r.get("filename") or r.get("id")).stem
                label = "race" if r.get("label", "").lower() in ("race", "yes", "true", "1") else "no race"
                loc = r.get("race location") or r.get("race_location") or r.get("race_lines") or ""
                model = r.get("model") or ("OpenMP" if pid.startswith("DRB") else "")
                keys[pid] = dict(label=label, lines=key_lines(loc), model=model or "OpenMP",
                                 suite="DataRaceBench" if pid.startswith("DRB") else "434")
    return keys


def remap_civa(pid, row, run_dirs):
    """Lines for a CIVA result whose saved mapping was unavailable, using mapping v2."""
    from phasec.extensions.location_mapping import build_source_line_map_v2
    want = row.get("Duration_Sec", "")
    candidates = []
    for run in run_dirs:
        d = Path(run) / "artifacts" / pid
        if (d / "result.json").exists():
            candidates.append(d)
    for d in candidates:
        result = json.loads((d / "result.json").read_text())
        if want and abs(float(result.get("total_duration_sec") or 0) - float(want)) > 0.01 and len(candidates) > 1:
            continue
        original = next((d / n for n in ("original_source.cpp", "original_source.c") if (d / n).exists()), None)
        if original is None or not (d / "phase_b_augmented.c").exists():
            return None
        mapping, status = build_source_line_map_v2(original.read_text(), (d / "phase_b_augmented.c").read_text())
        if not mapping:
            return None
        lines = set()
        for ev in result.get("races_detected", []):
            lines.update(mapping.get(ev.get("line1"), []))
            lines.update(mapping.get(ev.get("line2"), []))
        return sorted(lines) or None
    return None


def classify(expected, reported, tolerance):
    if not expected:
        return "no_label", 0
    if not reported:
        return "unknown", 0
    hit = {e for e in expected if any(abs(e - r) <= tolerance for r in reported)}
    good = sum(1 for r in reported if any(abs(e - r) <= tolerance for e in expected))
    cls = "all" if len(hit) == len(expected) else "some" if hit else "none"
    return cls, good / len(reported)


def verdict_class(label, verdict):
    if verdict == "race":
        return "TP" if label == "race" else "FP"
    if verdict == "no race":
        return "FN" if label == "race" else "TN"
    return "No verdict"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--key", action="append", required=True)
    ap.add_argument("--civa")
    ap.add_argument("--civa-runs", nargs="*", default=[])
    ap.add_argument("--tool", action="append", default=[], help="NAME=results.csv (file,result_label,<x>_race_lines)")
    ap.add_argument("--exclude", default="")
    ap.add_argument("--tolerance", type=int, default=0)
    ap.add_argument("--out-dir", required=True)
    args = ap.parse_args()
    keys = load_keys(args.key)
    exclude = {x for x in args.exclude.split(",") if x}
    rows = []

    def add(tool, pid, verdict, reported, note=""):
        if pid in exclude or pid not in keys:
            return
        k = keys[pid]
        vc = verdict_class(k["label"], verdict)
        loc, precision = classify(k["lines"], reported, args.tolerance) if vc == "TP" else ("", "")
        rows.append(dict(tool=tool, program_id=pid, suite=k["suite"], model=k["model"], label=k["label"],
                         verdict=verdict, verdict_class=vc, location=loc,
                         line_precision=round(precision, 3) if precision != "" else "",
                         expected_lines=" ".join(map(str, k["lines"])),
                         reported_lines=" ".join(map(str, reported or [])), note=note))

    if args.civa:
        with open(args.civa, encoding="utf-8-sig") as f:
            for r in csv.DictReader(f):
                pid = r["ID"]
                verdict = {"RACE": "race", "NO_RACE": "no race"}.get(r["Predicted_Final"], "inconclusive")
                reported = sorted(set(numbers(r.get("Detected_Original_Line_Pairs", ""))))
                note = r.get("Location_Mapping_Status", "")
                if verdict == "race" and not reported and args.civa_runs:
                    again = remap_civa(pid, r, args.civa_runs)
                    if again:
                        reported, note = again, "remapped_v2"
                add("CIVA", pid, verdict, reported, note)
    for spec in args.tool:
        name, path = spec.split("=", 1)
        with open(path, encoding="utf-8-sig") as f:
            for r in csv.DictReader(f):
                col = next((c for c in r if c.endswith("race_lines")), None)
                add(name, Path(r["file"]).stem, r["result_label"].strip().lower(),
                    sorted(set(numbers(r.get(col, "")))) if col else [])

    out = Path(args.out_dir)
    out.mkdir(parents=True, exist_ok=True)
    with open(out / "location_per_program.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]))
        w.writeheader()
        w.writerows(rows)

    groups = []
    tools = list(dict.fromkeys(r["tool"] for r in rows))
    for suite in ("434", "DataRaceBench"):
        models = ["All", "OpenMP", "Pthreads"] if suite == "434" else ["All"]
        for model in models:
            for tool in tools:
                sel = [r for r in rows if r["tool"] == tool and r["suite"] == suite and (model == "All" or r["model"] == model)]
                if not sel:
                    continue
                c = lambda key, val: sum(1 for r in sel if r[key] == val)
                tp, tn, fp, fn = (c("verdict_class", x) for x in ("TP", "TN", "FP", "FN"))
                loc = {x: sum(1 for r in sel if r["verdict_class"] == "TP" and r["location"] == x)
                       for x in ("all", "some", "none", "unknown", "no_label")}
                decided = tp + tn + fp + fn
                scored = tp - loc["no_label"]
                prec = [r["line_precision"] for r in sel if r["line_precision"] != ""]
                groups.append(dict(
                    suite=suite, model=model, tool=tool, programs=len(sel), TP=tp, TN=tn, FP=fp, FN=fn,
                    TP_loc_all=loc["all"], TP_loc_some=loc["some"], TP_loc_none=loc["none"],
                    TP_loc_unknown=loc["unknown"], TP_no_label=loc["no_label"],
                    loc_match_all=round(loc["all"] / scored, 4) if scored else "",
                    loc_match_any=round((loc["all"] + loc["some"]) / scored, 4) if scored else "",
                    mean_line_precision=round(sum(prec) / len(prec), 4) if prec else "",
                    accuracy_decided=round((tp + tn) / decided, 4) if decided else "",
                    loc_accuracy_any=round((loc["all"] + loc["some"] + loc["no_label"] + tn) / decided, 4) if decided else "",
                    loc_accuracy_all=round((loc["all"] + loc["no_label"] + tn) / decided, 4) if decided else "",
                ))
    with open(out / "location_summary.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(groups[0]))
        w.writeheader()
        w.writerows(groups)
    for g in groups:
        print(g["suite"], g["model"], g["tool"], "TP", g["TP"], "all/some/none/unknown",
              g["TP_loc_all"], g["TP_loc_some"], g["TP_loc_none"], g["TP_loc_unknown"],
              "match_any", g["loc_match_any"], "match_all", g["loc_match_all"], "precision", g["mean_line_precision"])


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Combine two CSVs, keeping every row with unique entry IDs and duplicate notes.

Run without arguments for prompts, or:
  python combine_csv.py first.csv second.csv -o combined.csv
  python combine_csv.py first.csv second.csv -o combined.csv --key ID

Original ID values and existing notes are preserved. Repeated IDs stay as
separate rows; this is a history table, not a latest-result-per-program summary.
Uses only the Python standard library.
"""
from __future__ import annotations

import argparse
from collections import Counter
import csv
import os
from pathlib import Path
import sys
import tempfile


def input_path(value):
    value = value.strip()
    if len(value) >= 2 and value[0] == value[-1] and value[0] in "\"'":
        value = value[1:-1]
    if not value:
        raise ValueError("A file path is required.")
    return Path(value).expanduser().resolve()


def read_csv(path):
    with path.open("r", encoding="utf-8-sig", newline="") as stream:
        reader = csv.DictReader(stream)
        headers = reader.fieldnames
        if not headers or any(not name.strip() for name in headers):
            raise ValueError(f"{path.name}: a nonempty header is required for each column.")
        if len(set(headers)) != len(headers):
            raise ValueError(f"{path.name}: duplicate column headers would lose data.")
        rows = []
        for row in reader:
            if None in row:
                raise ValueError(f"{path.name}, line {reader.line_num}: more values than column headers.")
            rows.append({name: value if value is not None else "" for name, value in row.items()})
        return headers, rows


def matching_column(headers, name):
    if name in headers:
        return name
    matches = [header for header in headers if header.strip().casefold() == name.casefold()]
    if len(matches) > 1:
        raise ValueError(f"Ambiguous column name {name!r}; use its exact spelling with --key.")
    return matches[0] if matches else None


def choose_key(first_headers, second_headers, requested):
    for name in ([requested] if requested else ["ID", "program_id", "File", "filename"]):
        first = matching_column(first_headers, name)
        second = matching_column(second_headers, name)
        if first and second:
            return first, second
    if requested:
        raise ValueError(f"Duplicate key {requested!r} must exist in both CSVs.")
    return None


def combine_csv(first, second, output, key=None):
    first, second, output = map(input_path, (str(first), str(second), str(output)))
    if output in {first, second}:
        raise ValueError("The output must be different from both input files.")
    if output.exists():
        raise FileExistsError(f"Output already exists; choose a new filename: {output}")
    first_headers, first_rows = read_csv(first)
    second_headers, second_rows = read_csv(second)
    headers = list(dict.fromkeys([*first_headers, *second_headers]))
    keys = choose_key(first_headers, second_headers, key)

    # Preserve any preexisting entry-ID column instead of overwriting it.
    entry_column = "Entry_ID"
    suffix = 1
    while entry_column in headers:
        entry_column = "Combined_Entry_ID" + (f"_{suffix}" if suffix > 1 else "")
        suffix += 1
    notes_column = matching_column(headers, "Notes") or "Notes"
    output_headers = [entry_column, *headers]
    if notes_column not in output_headers:
        output_headers.append(notes_column)

    entries = []
    for source_number, (path, rows) in enumerate(((first, first_rows), (second, second_rows)), 1):
        for record_number, row in enumerate(rows, 1):
            entry_id = f"CSV{source_number}_{record_number:06d}"
            identifier = row.get(keys[source_number - 1], "").strip() if keys else ""
            # Blank IDs do not establish identity. Compare full rows instead.
            group = ("id", identifier) if identifier else ("row", tuple(row.get(h, "") for h in headers))
            entries.append((row, entry_id, group, source_number, path.name, record_number))

    counts = Counter(entry[2] for entry in entries)
    first_entry = {}
    for _, entry_id, group, *_ in entries:
        first_entry.setdefault(group, entry_id)
    occurrences = Counter()
    combined = []
    for original, entry_id, group, source_number, source_name, record_number in entries:
        row = dict(original)
        row[entry_column] = entry_id
        if counts[group] > 1:
            occurrences[group] += 1
            label = f"ID {group[1]!r}" if group[0] == "id" else "row content"
            note = (f"Duplicate {label}: occurrence {occurrences[group]} of {counts[group]}; "
                    f"first {entry_column}={first_entry[group]}; "
                    f"source CSV{source_number} ({source_name}), record {record_number}.")
            previous = row.get(notes_column, "")
            row[notes_column] = previous + (" | " if previous else "") + note
        combined.append(row)

    output.parent.mkdir(parents=True, exist_ok=True)
    # Publish only a complete output; never replace an existing file, even if
    # another process creates it after the initial existence check.
    with tempfile.NamedTemporaryFile("w", encoding="utf-8", newline="", dir=output.parent) as stream:
        writer = csv.DictWriter(stream, fieldnames=output_headers, restval="")
        writer.writeheader()
        writer.writerows(combined)
        stream.flush()
        os.link(stream.name, output)
    return dict(first_rows=len(first_rows), second_rows=len(second_rows), total_rows=len(combined),
                duplicate_groups=sum(count > 1 for count in counts.values()),
                duplicate_rows=sum(count for count in counts.values() if count > 1),
                duplicate_key=" / ".join(keys) if keys else "identical row content",
                entry_column=entry_column, notes_column=notes_column, output=str(output))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("first", nargs="?", help="First input CSV")
    parser.add_argument("second", nargs="?", help="Second input CSV")
    parser.add_argument("-o", "--output", help="New combined CSV path")
    parser.add_argument("--key", help="Column identifying duplicates; auto-detects ID/program_id/File/filename")
    args = parser.parse_args(argv)
    try:
        first = args.first or input("First CSV file path: ")
        second = args.second or input("Second CSV file path: ")
        output = args.output or input("Output CSV file path [combined_results.csv]: ").strip() or "combined_results.csv"
        summary = combine_csv(first, second, output, args.key)
    except KeyboardInterrupt:
        print("\nCancelled.", file=sys.stderr)
        return 130
    except (OSError, ValueError, csv.Error, EOFError) as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1
    print(f"\nCombined {summary['first_rows']} + {summary['second_rows']} = {summary['total_rows']} rows.")
    print(f"Duplicate groups: {summary['duplicate_groups']} ({summary['duplicate_rows']} rows marked in Notes).")
    print(f"Duplicate key: {summary['duplicate_key']}; unique row column: {summary['entry_column']}.")
    print(f"Saved: {summary['output']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())


#!/usr/bin/env python3

import json
import shutil
import subprocess
from pathlib import Path
from datetime import datetime

CSV_PATH = Path(
    "/Users/pranava/Documents/ISU/PhD_Iowa_State/"
    "03_Projects/Active/OpenMP-Data-Race-Detection/"
    "Code/PhaseC-Agentic-Pipeline/runs/"
    "drd_P21_P83_P111_P129_P130_P138_P172_blind/"
    "summary_table.csv"
)

NUMBERS_PATH = Path(
    "/Users/pranava/Documents/ISU/PhD_Iowa_State/"
    "03_Projects/Active/OpenMP-Data-Race-Detection/"
    "Results/Data Race Detection - CIVA Results.numbers"
)

# Adjust these if your files use different column names.
ID_CANDIDATES = [
    "program_id", "program", "test_id",
    "test", "benchmark", "id"
]

# True = preview changes without modifying Numbers.
DRY_RUN = False


def run_applescript(script, args):
    result = subprocess.run(
        ["osascript", "-l", "AppleScript", "-e", script, *args],
        capture_output=True,
        text=True,
    )

    if result.returncode:
        raise RuntimeError(result.stderr.strip())

    return result.stdout.strip()


def normalize(value):
    return str(value).strip().lower().replace(" ", "_")


def find_id_column(columns):
    normalized = {normalize(c): c for c in columns}

    for candidate in ID_CANDIDATES:
        if candidate in normalized:
            return normalized[candidate]

    raise ValueError(
        f"Cannot identify program ID column: {list(columns)}"
    )


import csv

def load_csv():
    with CSV_PATH.open("r", encoding="utf-8-sig", newline="") as f:
        reader = csv.DictReader(f)

        if not reader.fieldnames:
            raise ValueError("CSV has no headers")

        id_column = find_id_column(reader.fieldnames)
        records = {}

        for row in reader:
            program_id = str(row[id_column] or "").strip().upper()

            if not program_id:
                continue

            if program_id in records:
                raise ValueError(f"Duplicate program ID: {program_id}")

            records[program_id] = {
                normalize(col): str(value or "")
                for col, value in row.items()
                if col != id_column and col is not None
            }

        return records


# AppleScript scans all sheets and tables.
# Row 1 is assumed to contain column headers.
# Data rows start at row 2.
APPLE_SCRIPT = r'''
on run argv
    set filePath to item 1 of argv
    set inputData to item 2 of argv
    set dryRun to (item 3 of argv is "true")

    set oldDelimiters to AppleScript's text item delimiters
    set AppleScript's text item delimiters to linefeed
    set inputLines to text items of inputData
    set AppleScript's text item delimiters to oldDelimiters

   tell application "Numbers"
    activate

    set targetFile to POSIX file filePath as alias
    open targetFile

    delay 2

    set targetDoc to missing value

    repeat with d in documents
        if (file of d as alias) is targetFile then
            set targetDoc to d
            exit repeat
        end if
    end repeat

    if targetDoc is missing value then
        error "Could not locate the opened Numbers document."
    end if

        set updateLog to {}
        set matchedIDs to {}

        repeat with currentSheet in sheets of targetDoc
            set sheetName to name of currentSheet

            repeat with currentTable in tables of currentSheet
                set tableName to name of currentTable
                set rowCount to count of rows of currentTable
                set colCount to count of columns of currentTable

                if rowCount > 1 then
                    set headerNames to {}

                    repeat with c from 1 to colCount
                        set headerValue to value of cell c of row 1 of currentTable

                        if headerValue is missing value then
                            set end of headerNames to ""
                        else
                            set end of headerNames to my normalizeText(headerValue as text)
                        end if
                    end repeat

                    repeat with r from 2 to rowCount
                        set rowID to ""

                        repeat with c from 1 to colCount
                            set headerName to item c of headerNames

                            if headerName is in {"program_id", "program", "test_id", "test", "benchmark", "id"} then
                                set cellValue to value of cell c of row r of currentTable

                                if cellValue is not missing value then
                                    set rowID to my upperText(cellValue as text)
                                end if

                                exit repeat
                            end if
                        end repeat

                        if rowID is not "" then
                            repeat with recordLine in inputLines
                                set fields to my splitText(recordLine as text, tab)

                                if (count of fields) > 0 then
                                    if item 1 of fields is rowID then
                                        set end of matchedIDs to rowID

                                        repeat with entryText in items 2 thru -1 of fields
                                            set pair to my splitText(entryText, "§")

                                            if (count of pair) is 2 then
                                                set targetHeader to item 1 of pair
                                                set newValue to item 2 of pair

                                                repeat with c from 1 to colCount
                                                    if item c of headerNames is targetHeader then
                                                        if not dryRun then
                                                            set value of cell c of row r of currentTable to newValue
                                                        end if

                                                        set end of updateLog to ¬
                                                            rowID & " | " & sheetName & " | " & tableName & " | " & targetHeader

                                                        exit repeat
                                                    end if
                                                end repeat
                                            end if
                                        end repeat
                                    end if
                                end if
                            end repeat
                        end if
                    end repeat
                end if
            end repeat
        end repeat

        if not dryRun then save targetDoc

        return "MATCHED:" & (count of matchedIDs) & linefeed & ¬
            "UPDATES:" & (count of updateLog) & linefeed & ¬
            my joinText(updateLog, linefeed)
    end tell
end run

on normalizeText(t)
    set t to my lowerText(t)
    set t to my replaceText(" ", "_", t)
    return t
end normalizeText

on lowerText(t)
    return do shell script "printf %s " & quoted form of t & " | tr '[:upper:]' '[:lower:]'"
end lowerText

on upperText(t)
    return do shell script "printf %s " & quoted form of t & " | tr '[:lower:]' '[:upper:]'"
end upperText

on splitText(t, delimiter)
    set oldDelimiters to AppleScript's text item delimiters
    set AppleScript's text item delimiters to delimiter
    set resultList to text items of t
    set AppleScript's text item delimiters to oldDelimiters
    return resultList
end splitText

on joinText(itemsList, delimiter)
    set oldDelimiters to AppleScript's text item delimiters
    set AppleScript's text item delimiters to delimiter
    set resultText to itemsList as text
    set AppleScript's text item delimiters to oldDelimiters
    return resultText
end joinText

on replaceText(searchText, replacementText, sourceText)
    set parts to my splitText(sourceText, searchText)
    return my joinText(parts, replacementText)
end replaceText
'''


def main():
    if not CSV_PATH.exists():
        raise FileNotFoundError(CSV_PATH)

    if not NUMBERS_PATH.exists():
        raise FileNotFoundError(NUMBERS_PATH)

    records = load_csv()

    print(f"Loaded {len(records)} CSV records")

    lines = []
    for program_id, values in records.items():
        fields = [program_id]

        for key, value in values.items():
            # Protect the simple AppleScript transfer format.
            safe_value = value.replace("\t", " ").replace("\n", " ")
            safe_value = safe_value.replace("§", " ")
            fields.append(f"{key}§{safe_value}")

        lines.append("\t".join(fields))

    payload = "\n".join(lines)

    if not DRY_RUN:
        timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
        backup_path = NUMBERS_PATH.with_name(
            f"{NUMBERS_PATH.stem}_backup_{timestamp}.numbers"
        )

        if NUMBERS_PATH.is_dir():
            shutil.copytree(NUMBERS_PATH, backup_path)
        else:
            shutil.copy2(NUMBERS_PATH, backup_path)

        print(f"Backup created: {backup_path}")

    result = run_applescript(
        APPLE_SCRIPT,
        [str(NUMBERS_PATH), payload, str(DRY_RUN).lower()],
    )

    print("\n=== UPDATE RESULTS ===")
    print(result)

    if DRY_RUN:
        print("\nDRY RUN: No changes were saved.")
        print("Set DRY_RUN = False to apply updates.")
    else:
        print("\nNumbers document updated successfully.")


if __name__ == "__main__":
    main()

"""Round-trip CSV preservation, duplicate annotations and input protection."""
import csv
import io
from pathlib import Path
import tempfile
import unittest
from contextlib import redirect_stdout
from unittest.mock import patch

from combine_csv import combine_csv, main


class CombineCsvTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)

    def write(self, name, headers, rows):
        path = self.root / name
        with path.open("w", encoding="utf-8-sig", newline="") as stream:
            writer = csv.DictWriter(stream, fieldnames=headers)
            writer.writeheader()
            writer.writerows(rows)
        return path

    def read(self, path):
        with path.open(newline="", encoding="utf-8") as stream:
            return list(csv.DictReader(stream))

    def test_keeps_both_results_and_union_columns_with_existing_multiline_notes(self):
        first = self.write("first.csv", ["ID", "Verdict", "Notes", "Original"], [
            dict(ID="001", Verdict="AGENT_ERROR", Notes='before, "quoted"\nsecond line', Original="α"),
            dict(ID="002", Verdict="RACE", Notes="", Original="β")])
        second = self.write("second.csv", ["ID", "Verdict", "New"], [
            dict(ID="001", Verdict="NO_RACE", New="new value")])
        original = first.read_bytes(), second.read_bytes()
        output = self.root / "combined.csv"
        summary = combine_csv(first, second, output)
        rows = self.read(output)
        self.assertEqual(len(rows), 3)
        self.assertEqual(len({row["Entry_ID"] for row in rows}), 3)
        self.assertEqual([r["ID"] for r in rows], ["001", "002", "001"])
        self.assertEqual([r["Verdict"] for r in rows], ["AGENT_ERROR", "RACE", "NO_RACE"])
        self.assertEqual(rows[0]["Original"], "α")
        self.assertEqual(rows[2]["New"], "new value")
        self.assertEqual(rows[2]["Original"], "")
        self.assertTrue(rows[0]["Notes"].startswith('before, "quoted"\nsecond line | '))
        self.assertIn("occurrence 2 of 2", rows[2]["Notes"])
        self.assertIn(rows[0]["Entry_ID"], rows[2]["Notes"])
        self.assertEqual(summary["duplicate_groups"], 1)
        self.assertEqual(summary["duplicate_rows"], 2)
        self.assertEqual((first.read_bytes(), second.read_bytes()), original)

    def test_duplicates_inside_one_file_are_kept_and_blank_ids_do_not_identify_different_rows(self):
        first = self.write("first.csv", ["ID", "Value"], [dict(ID="A", Value="1"), dict(ID="A", Value="2"), dict(ID="", Value="x")])
        second = self.write("second.csv", ["ID", "Value"], [dict(ID="A", Value="3"), dict(ID="", Value="y")])
        output = self.root / "out.csv"
        summary = combine_csv(first, second, output)
        self.assertEqual(summary["total_rows"], 5)
        self.assertEqual(summary["duplicate_rows"], 3)
        self.assertEqual(summary["duplicate_groups"], 1)
        self.assertTrue(all(not r["Notes"] for r in self.read(output) if not r["ID"]))

    def test_without_id_only_identical_rows_are_marked(self):
        first = self.write("first.csv", ["Name"], [dict(Name="same"), dict(Name="other")])
        second = self.write("second.csv", ["Name"], [dict(Name="same")])
        output = self.root / "out.csv"
        summary = combine_csv(first, second, output)
        self.assertEqual(summary["duplicate_key"], "identical row content")
        self.assertEqual(summary["duplicate_groups"], 1)
        self.assertEqual(len(self.read(output)), 3)

    def test_existing_entry_id_values_are_preserved(self):
        first = self.write("first.csv", ["ID", "Entry_ID"], [dict(ID="A", Entry_ID="old1")])
        second = self.write("second.csv", ["ID", "Entry_ID"], [dict(ID="A", Entry_ID="old2")])
        output = self.root / "out.csv"
        summary = combine_csv(first, second, output)
        self.assertEqual(summary["entry_column"], "Combined_Entry_ID")
        rows = self.read(output)
        self.assertEqual([r["Entry_ID"] for r in rows], ["old1", "old2"])
        self.assertIn("first Combined_Entry_ID=", rows[1]["Notes"])

    def test_never_overwrites_inputs_or_existing_outputs(self):
        first = self.write("first.csv", ["ID"], [dict(ID="A")])
        second = self.write("second.csv", ["ID"], [dict(ID="B")])
        before = first.read_bytes()
        with self.assertRaises(ValueError):
            combine_csv(first, second, first)
        output = self.root / "out.csv"
        output.write_text("keep me")
        with self.assertRaises(FileExistsError):
            combine_csv(first, second, output)
        self.assertEqual(output.read_text(), "keep me")
        self.assertEqual(first.read_bytes(), before)

    def test_bad_csv_or_missing_explicit_key_does_not_create_output(self):
        first = self.write("first.csv", ["ID"], [dict(ID="A")])
        second = self.root / "bad.csv"
        second.write_text("ID\nA,unexpected\n")
        output = self.root / "out.csv"
        with self.assertRaises(ValueError):
            combine_csv(first, second, output)
        self.assertFalse(output.exists())
        second.write_text("Name\nB\n")
        with self.assertRaises(ValueError):
            combine_csv(first, second, output, key="ID")
        self.assertFalse(output.exists())

    def test_interactive_prompts_accept_quoted_paths(self):
        first = self.write("first file.csv", ["ID"], [dict(ID="A")])
        second = self.write("second.csv", ["ID"], [dict(ID="B")])
        output = self.root / "new directory/out.csv"
        with patch("builtins.input", side_effect=[f'"{first}"', str(second), str(output)]), redirect_stdout(io.StringIO()):
            self.assertEqual(main([]), 0)
        self.assertEqual(len(self.read(output)), 2)


if __name__ == "__main__":
    unittest.main()

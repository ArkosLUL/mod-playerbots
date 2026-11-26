"""Tests for pblint's boss folder layout check.

    python -m unittest discover -s tools/botobs/tests
"""
from __future__ import annotations

import importlib.util
import pathlib
import tempfile
import unittest
from unittest import mock

REPO = pathlib.Path(__file__).resolve().parents[3]
_spec = importlib.util.spec_from_file_location("pblint", REPO / "tools" / "pblint" / "pblint.py")
pblint = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(pblint)

PLACED = {
    "Pack.h": "",
    "PackDefinition.cpp": "",
    "State/PackState.h": "",
    "State/PackStateWrite.h": "",
    "State/PackTick.cpp": "",
    "Classes/PackActions.h": "",
    "Jobs/PackCommon.h": "",
    "Jobs/PackHowl.cpp": "",
    "Wolf/WolfDefinition.cpp": "",
    "Wolf/State/WolfState.cpp": "",
    "Wolf/Classes/WolfTriggers.cpp": "",
    "Wolf/Jobs/WolfBite.cpp": "",
}


class LayoutTest(unittest.TestCase):
    def run_check(self, files: dict[str, str]) -> list:
        with tempfile.TemporaryDirectory() as tmp:
            root = pathlib.Path(tmp).resolve()
            for rel, text in files.items():
                path = root / "src" / "Ai" / "Raid" / "ToC" / "Pack" / rel
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(text, encoding="utf-8")
            for cached in (pblint._split_folder, pblint.definition_stems, pblint.folder_names):
                cached.cache_clear()
            try:
                with mock.patch.object(pblint, "REPO", root), mock.patch.object(pblint, "SRC", root / "src"):
                    return pblint.check_boss_layout(pblint.collect([root / "src"]))
            finally:
                for cached in (pblint._split_folder, pblint.definition_stems, pblint.folder_names):
                    cached.cache_clear()

    def test_files_where_the_rule_puts_them_pass(self):
        self.assertEqual(self.run_check(PLACED), [])

    def test_a_stem_file_outside_its_stem_folder_is_reported(self):
        files = {rel: text for rel, text in PLACED.items() if rel != "Wolf/Jobs/WolfBite.cpp"}
        files["Jobs/WolfBite.cpp"] = ""
        findings = self.run_check(files)
        self.assertEqual([f.rel.rsplit("/", 1)[-1] for f in findings], ["WolfBite.cpp"])
        self.assertIn("ToC/Pack/Wolf/Jobs/WolfBite.cpp", findings[0].message)

    def test_a_job_at_the_folder_root_is_reported(self):
        files = {rel: text for rel, text in PLACED.items() if rel != "Jobs/PackHowl.cpp"}
        files["PackHowl.cpp"] = ""
        self.assertEqual(len(self.run_check(files)), 1)

    def test_an_include_with_a_path_is_reported(self):
        files = dict(PLACED)
        files["Jobs/PackHowl.cpp"] = '#include "State/PackState.h"\n'
        findings = self.run_check(files)
        self.assertEqual([(f.line, "path" in f.message) for f in findings], [(1, True)])


if __name__ == "__main__":
    unittest.main()

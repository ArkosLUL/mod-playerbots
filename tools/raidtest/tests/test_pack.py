"""The page an agent starts a boss from.

    python -m unittest discover -s tools/raidtest/tests
"""
from __future__ import annotations

import contextlib
import io
import pathlib
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

import pack  # noqa: E402

SOURCE = """#include "Stands.h"

constexpr float YARDS = 3.0f;

static bool Near(Unit const* unit)
{
    return Reach(unit);
}

void Declared(Unit* unit);

bool LongOne(Unit* unit,
             Position const& at)
{
    return true;
}

bool StandAction::Execute(Event /*event*/)
{
    if (Near(bot))
        return false;

    return Walk(bot);
}

void LichKing::Tick()
{
}
"""
DOC = "# Title\n\nintro words\n\n## First\n\none two\n\n```\n# no heading\n```\n\n### Deeper\n\n## Second\n\nlast\n"


class Pack(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = pathlib.Path(folder.name)
        self.boss = self.root / "src/Ai/Raid/ICC/LichKing"
        self.write(self.boss / "Jobs/Stands.cpp", SOURCE)
        self.write(self.boss / "Classes/Actions.h", 'Name = "icc stand";\n')
        self.write(self.boss / "Definition.cpp", 'def.slug = "the-lich-king";\n')
        self.write(self.root / "src/Ai/Raid/Uld/Freya/Freya.h", 'Name = "set behind"; // "the-other-king"\n')
        self.write(self.root / "docs/raids/icc/the-lich-king.md", DOC)
        for name, value in (("ROOT", self.root), ("RAIDS", self.root / "src/Ai/Raid")):
            patch = mock.patch.object(pack, name, value)
            patch.start()
            self.addCleanup(patch.stop)

    @staticmethod
    def write(path: pathlib.Path, text: str) -> None:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")

    def test_functions_carry_their_line_and_a_node_its_class(self):
        self.assertEqual(pack.functions_of(self.boss / "Jobs/Stands.cpp"),
                         ["Near:5", "LongOne:12", "StandAction:18", "Tick:26"])

    def test_the_outline_skips_fences_and_deeper_headings(self):
        self.assertEqual(pack.docs_of("the-lich-king"), [
            "- `docs/raids/icc/the-lich-king.md` (raid doc)", "  - lines 1-4, 4 words: Title",
            "  - lines 5-14, 11 words: First", "  - lines 15-17, 3 words: Second"])

    def test_rules_point_into_the_bosss_folder_only(self):
        lines = pack.code_of("the-lich-king", ["icc stand", "set behind"])
        self.assertEqual(lines[:2], ["- `icc stand`: `src/Ai/Raid/ICC/LichKing/Classes/Actions.h:1`",
                                     "- `set behind`: a class or shared rule"])
        self.assertIn("- `Jobs/Stands.cpp`: Near:5, LongOne:12, StandAction:18, Tick:26", lines)
        self.assertEqual(len(pack.code_of("nobody", [])), 1)

    def test_a_raid_of_one_boss_is_his_folder(self):
        self.write(self.root / "src/Ai/Raid/EoE/Definition/Malygos.cpp", 'def.slug = "malygos";\n')
        self.assertEqual(pack.folder_of("malygos"), self.root / "src/Ai/Raid/EoE")
        self.assertEqual(pack.folder_of("the-lich-king"), self.boss)


class Arguments(unittest.TestCase):
    def test_it_wants_reports_or_a_boss(self):
        with contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(pack.main([]), 2)


if __name__ == "__main__":
    unittest.main()

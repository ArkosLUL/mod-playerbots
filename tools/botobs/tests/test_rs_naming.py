"""Tests for how the trace readers name and gate the Ruby Sanctum.

    python -m unittest discover -s tools/botobs/tests

Each fight files under its contract slug, so the prefix tables have to agree with the trigger names the
C++ registers, with the note and cheat keys it writes and with the slugs it names its boss states.
"""
from __future__ import annotations

import pathlib
import re
import sys
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from raidobs.encounter import (  # noqa: E402
    BOSS_ALIASES, ICC_PREFIXES, MAP_SLUGS, OS_PREFIXES, RS_PREFIXES, TOC_PREFIXES, ULD_PREFIXES, canonical_boss,
    node_encounter, prefix_matches_boss,
)
from raidobs.paths import RAID_ROOT  # noqa: E402
from raidobs.probes import declared_keys  # noqa: E402

RS_ROOT = RAID_ROOT / "RS"
DEFINITIONS = sorted(RS_ROOT.rglob("*Definition.cpp"))
assert DEFINITIONS, f"no *Definition.cpp under {RS_ROOT}"

CLASS_OPEN = re.compile(r"^class (\w+)\b")
NAME_CONSTANT = re.compile(r'static constexpr char const\* Name = "([^"]+)"')
ROW_TRIGGER_CLASS = re.compile(r"\bNode<\s*(\w+)\s*(?:,|>)")
KEY = re.compile(r'"((?:bal|sav|zar|hal|rs)\.[a-z]+)"')
READER_KEY = re.compile(r'^\w+_KEY = "((?:bal|sav|zar|hal|rs)\.[a-z]+)"', re.M)
MARKED_SLUG = re.compile(r'MarkPull\([^;]*"([a-z-]+)"\)')
BOSS_STATE_SLUG = re.compile(r'\{RS_BOSS_\w+, "([a-z-]+)"\}')

TRASH = "rs-trash"
KEY_OWNERS = {
    "bal": "baltharus-the-warborn", "sav": "saviana-ragefire", "zar": "general-zarithrian", "hal": "halion",
    "rs": TRASH,
}
READERS = [BOTOBS / "bosses" / f"{slug.replace('-', '_')}.py" for slug in KEY_OWNERS.values()]
FOLDER_PREFIXES = {"Baltharus": "bal", "Saviana": "sav", "Zarithrian": "zar", "Halion": "hal", "Trash": "rs"}


def text_of(path: pathlib.Path) -> str:
    return path.read_text(encoding="utf-8", errors="replace")


def registered_triggers() -> set[str]:
    names: dict[str, str] = {}
    for path in RS_ROOT.rglob("*.h"):
        current = None
        for line in text_of(path).splitlines():
            opened = CLASS_OPEN.match(line)
            if opened:
                current = opened.group(1)
            named = NAME_CONSTANT.search(line)
            if named and current:
                names[current] = named.group(1)
    return {names[cls] for path in DEFINITIONS for cls in ROW_TRIGGER_CLASS.findall(text_of(path))}


class NodeOwners(unittest.TestCase):
    def test_every_trigger_has_an_owner(self):
        keys = registered_triggers()
        self.assertTrue(keys, f"no definition rows in {RS_ROOT}")
        for key in sorted(keys):
            self.assertIn(node_encounter(key), KEY_OWNERS.values(), key)
            self.assertEqual(node_encounter(key) == TRASH, key.startswith("rs trash"), key)

    def test_every_prefix_leads_a_registered_trigger(self):
        keys = registered_triggers()
        for prefix in RS_PREFIXES:
            self.assertTrue(any(key.startswith(prefix) for key in keys), prefix)

    def test_no_other_raids_table_claims_an_rs_trigger(self):
        for key in registered_triggers():
            for table in (ULD_PREFIXES, TOC_PREFIXES, ICC_PREFIXES, OS_PREFIXES):
                self.assertFalse(any(key.startswith(prefix) for prefix in table), key)


class Slugs(unittest.TestCase):
    def test_every_slug_is_its_own_encounter(self):
        self.assertEqual(set(RS_PREFIXES.values()), set(KEY_OWNERS.values()))
        for slug in KEY_OWNERS.values():
            self.assertEqual(canonical_boss(slug), slug)
            self.assertNotIn(slug, BOSS_ALIASES)
            self.assertNotIn(slug, MAP_SLUGS.values())

    def test_the_recorder_names_the_same_slugs(self):
        sources = [text_of(path) for path in RS_ROOT.rglob("*.cpp")]
        self.assertEqual({slug for text in sources for slug in BOSS_STATE_SLUG.findall(text)},
                         set(KEY_OWNERS.values()) - {TRASH})
        self.assertEqual({slug for text in sources for slug in MARKED_SLUG.findall(text)}, {TRASH})


class Keys(unittest.TestCase):
    def test_a_key_prefix_claims_its_own_fight_only(self):
        others = {slug for table in (ULD_PREFIXES, TOC_PREFIXES, ICC_PREFIXES, OS_PREFIXES)
                  for slug in table.values()}
        for prefix, owner in KEY_OWNERS.items():
            claimed = {slug for slug in others | set(KEY_OWNERS.values()) if prefix_matches_boss(prefix, slug)}
            self.assertEqual(claimed, {owner}, prefix)


    def test_a_folder_writes_its_own_prefix(self):
        for folder, prefix in FOLDER_PREFIXES.items():
            keys = {key for path in (RS_ROOT / folder).rglob("*.*") for key in KEY.findall(text_of(path))}
            self.assertTrue(keys, folder)
            self.assertEqual({key.split(".")[0] for key in keys}, {prefix}, folder)

    def test_every_encounter_probes_its_phase(self):
        declared = declared_keys()
        for prefix in KEY_OWNERS:
            self.assertIn(f"{prefix}.phase", declared)

    def test_every_key_a_reader_reads_is_declared(self):
        declared = declared_keys()
        for path in READERS:
            keys = READER_KEY.findall(text_of(path))
            self.assertTrue(keys, path.name)
            for key in keys:
                self.assertIn(key, declared, path.name)


if __name__ == "__main__":
    unittest.main()

"""Tests for how the trace readers name and gate the Obsidian Sanctum.

    python -m unittest discover -s tools/botobs/tests

Each OS fight files under its contract slug, so the prefix table has to agree with the trigger names
the C++ registers and with the note keys it writes.
"""
from __future__ import annotations

import pathlib
import re
import sys
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from raidobs.encounter import (  # noqa: E402
    BOSS_ALIASES, ICC_PREFIXES, MAP_SLUGS, OS_PREFIXES, TOC_PREFIXES, ULD_PREFIXES, canonical_boss,
    node_encounter, prefix_matches_boss,
)
from raidobs.paths import RAID_ROOT  # noqa: E402

OS_ROOT = RAID_ROOT / "OS"
DEFINITIONS = sorted(OS_ROOT.rglob("*Definition.cpp"))
assert DEFINITIONS, f"no *Definition.cpp under {OS_ROOT}"

CLASS_OPEN = re.compile(r"^class (\w+)\b")
NAME_CONSTANT = re.compile(r'static constexpr char const\* Name = "([^"]+)"')
ROW_TRIGGER_CLASS = re.compile(r"\bNode<\s*(\w+)\s*(?:,|>)")
ROW_TRIGGER_NAME = re.compile(r'\.Node\(\s*"([^"]+)"')
NOTE_KEY = re.compile(r'"((?:sartharion|tenebron|shadron|vesperon|os)\.[a-z]+)"')

ENCOUNTERS = ("sartharion", "tenebron", "shadron", "vesperon")
RAID_WIDE_TRIGGERS: frozenset[str] = frozenset({"os opener swing", "os opener redirect", "os stale redirect"})


def registered_triggers() -> set[str]:
    names: dict[str, str] = {}
    for path in OS_ROOT.rglob("*.h"):
        current = None
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            opened = CLASS_OPEN.match(line)
            if opened:
                current = opened.group(1)
            named = NAME_CONSTANT.search(line)
            if named and current:
                names[current] = named.group(1)

    keys: set[str] = set()
    for path in DEFINITIONS:
        text = path.read_text(encoding="utf-8", errors="replace")
        keys |= {names[cls] for cls in ROW_TRIGGER_CLASS.findall(text)}
        keys |= set(ROW_TRIGGER_NAME.findall(text))
    return keys


def written_note_keys() -> set[str]:
    keys: set[str] = set()
    for path in OS_ROOT.rglob("*.*"):
        keys |= set(NOTE_KEY.findall(path.read_text(encoding="utf-8", errors="replace")))
    return keys


class NodeOwners(unittest.TestCase):
    def test_every_registered_trigger_has_an_owner(self):
        keys = registered_triggers()
        self.assertTrue(keys, f"no definition rows in {OS_ROOT}")
        for key in sorted(keys - RAID_WIDE_TRIGGERS):
            self.assertIn(node_encounter(key), ENCOUNTERS, key)

    def test_raid_wide_triggers_belong_to_no_encounter(self):
        for key in RAID_WIDE_TRIGGERS:
            self.assertIn(key, registered_triggers())
            self.assertIsNone(node_encounter(key), key)

    def test_every_prefix_leads_a_registered_trigger(self):
        keys = registered_triggers()
        for prefix in OS_PREFIXES:
            self.assertTrue(any(key.startswith(prefix) for key in keys), prefix)

    def test_no_other_raids_table_claims_an_os_trigger(self):
        for key in registered_triggers():
            for table in (ULD_PREFIXES, TOC_PREFIXES, ICC_PREFIXES):
                self.assertFalse(any(key.startswith(prefix) for prefix in table), key)

    def test_each_drake_has_its_own_rows(self):
        keys = registered_triggers()
        for drake in ("tenebron", "shadron", "vesperon"):
            self.assertIn(f"{drake} target", keys)
            self.assertIn(f"{drake} fissure", keys)
        for drake in ("shadron", "vesperon"):
            self.assertIn(f"{drake} portal enter", keys)
            self.assertIn(f"{drake} realm exit", keys)
        self.assertNotIn("tenebron portal enter", keys)


class Slugs(unittest.TestCase):
    def test_every_slug_is_its_own_encounter(self):
        for slug in ENCOUNTERS:
            self.assertEqual(canonical_boss(slug), slug)
            self.assertNotIn(slug, BOSS_ALIASES)
            self.assertNotIn(slug, MAP_SLUGS.values())

    def test_every_note_key_names_the_fight_that_writes_it(self):
        for key in written_note_keys():
            prefix = key.split(".", 1)[0]
            owners = ENCOUNTERS if prefix == "os" else (prefix,)
            for slug in owners:
                self.assertTrue(prefix_matches_boss(prefix, slug), key)

    def test_os_keys_claim_no_other_raids_slug(self):
        others = set(ULD_PREFIXES.values()) | set(TOC_PREFIXES.values()) | set(ICC_PREFIXES.values())
        for slug in others:
            self.assertFalse(prefix_matches_boss("os", slug), slug)


if __name__ == "__main__":
    unittest.main()

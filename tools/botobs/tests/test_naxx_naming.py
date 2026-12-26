"""Tests for how the trace readers name and gate Naxxramas.

    python -m unittest discover -s tools/botobs/tests

Each fight files under its contract slug, so the prefix tables have to agree with the trigger names the
C++ registers, with the note keys it writes and with the slugs it names its boss states.
"""
from __future__ import annotations

import importlib
import pathlib
import re
import sys
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from raidobs.encounter import (  # noqa: E402
    BOSS_ALIASES, ICC_PREFIXES, MAP_SLUGS, NAXX_PREFIXES, OS_PREFIXES, RS_PREFIXES, TOC_PREFIXES, ULD_PREFIXES,
    canonical_boss, node_encounter, prefix_matches_boss,
)
from raidobs.paths import RAID_ROOT  # noqa: E402
from raidobs.probes import declared_keys  # noqa: E402

NAXX_ROOT = RAID_ROOT / "Naxx"
DEFINITIONS = sorted(NAXX_ROOT.rglob("*Definition.cpp"))
assert DEFINITIONS, f"no *Definition.cpp under {NAXX_ROOT}"

CLASS_OPEN = re.compile(r"^class (\w+)\b")
NAME_CONSTANT = re.compile(r'static constexpr char const\* Name = "([^"]+)"')
ROW_TRIGGER_CLASS = re.compile(r"\bNode<\s*(\w+)\s*(?:,|>)")
ROW_TRIGGER_NAME = re.compile(r'\.Node\(\s*"([^"]+)"')
READER_KEY = re.compile(r'^\w+_KEY = "([a-z]+\.[a-z]+)"', re.M)
BOSS_STATE_SLUG = re.compile(r'\{NAXX_BOSS_\w+, "([a-z-]+)"\}')
OTHER_TABLES = (ULD_PREFIXES, TOC_PREFIXES, ICC_PREFIXES, OS_PREFIXES, RS_PREFIXES)

# folder: slug, note prefix, whether the fight has phases
CONTRACT = {
    "Patchwerk": ("patchwerk", "patchwerk", False),
    "Grobbulus": ("grobbulus", "grobbulus", False),
    "Gluth": ("gluth", "gluth", True),
    "Noth": ("noth-the-plaguebringer", "noth", True),
    "Heigan": ("heigan-the-unclean", "heigan", True),
    "Loatheb": ("loatheb", "loatheb", False),
    "Anubrekhan": ("anub-rekhan", "rekhan", True),
    "Faerlina": ("grand-widow-faerlina", "faerlina", True),
    "Maexxna": ("maexxna", "maexxna", True),
    "Thaddius": ("thaddius", "thaddius", True),
    "Razuvious": ("instructor-razuvious", "razuvious", False),
    "Gothik": ("gothik-the-harvester", "gothik", True),
    "FourHorsemen": ("four-horsemen", "horsemen", False),
    "Sapphiron": ("sapphiron", "sapphiron", True),
    "Kelthuzad": ("kel-thuzad", "kel", True),
}
SLUGS = {slug for slug, _, _ in CONTRACT.values()}
PREFIXES = {prefix: slug for slug, prefix, _ in CONTRACT.values()}
UNPROBED = {"Patchwerk"}


def text_of(path: pathlib.Path) -> str:
    return path.read_text(encoding="utf-8", errors="replace")


def registered_triggers() -> set[str]:
    names: dict[str, str] = {}
    for path in NAXX_ROOT.rglob("*.h"):
        current = None
        for line in text_of(path).splitlines():
            opened = CLASS_OPEN.match(line)
            if opened:
                current = opened.group(1)
            named = NAME_CONSTANT.search(line)
            if named and current:
                names[current] = named.group(1)
    return ({names[cls] for path in DEFINITIONS for cls in ROW_TRIGGER_CLASS.findall(text_of(path))}
            | {name for path in DEFINITIONS for name in ROW_TRIGGER_NAME.findall(text_of(path))})


def folder_keys(folder: str) -> set[str]:
    where = {path.name for path in (NAXX_ROOT / folder).rglob("*.*")}
    return {key for key, (_, line) in declared_keys().items() if line.rsplit(":", 1)[0] in where}


class NodeOwners(unittest.TestCase):
    def test_every_trigger_belongs_to_its_folders_boss(self):
        for folder, (slug, _, _) in CONTRACT.items():
            text = text_of(NAXX_ROOT / folder / f"{folder}Definition.cpp")
            headers = "\n".join(text_of(path) for path in (NAXX_ROOT / folder).rglob("*Triggers.h"))
            rows = ROW_TRIGGER_NAME.findall(text)
            for name in NAME_CONSTANT.findall(headers) + rows:
                self.assertEqual(node_encounter(name), slug, name)
            self.assertEqual(bool(ROW_TRIGGER_CLASS.findall(text) or rows), folder != "Patchwerk", folder)

    def test_every_registered_trigger_has_an_owner(self):
        keys = registered_triggers()
        self.assertTrue(keys, f"no definition rows in {NAXX_ROOT}")
        for key in sorted(keys):
            self.assertIn(node_encounter(key), SLUGS, key)

    def test_every_prefix_leads_a_registered_trigger(self):
        keys = registered_triggers()
        for prefix in set(NAXX_PREFIXES) - {"patchwerk"}:
            self.assertTrue(any(key.startswith(prefix) for key in keys), prefix)

    def test_no_other_raids_table_claims_a_trigger(self):
        for key in registered_triggers():
            for table in OTHER_TABLES:
                self.assertFalse(any(key.startswith(prefix) for prefix in table), key)


class Slugs(unittest.TestCase):
    def test_every_slug_is_its_own_encounter(self):
        self.assertEqual(set(NAXX_PREFIXES.values()), SLUGS)
        for slug in SLUGS:
            self.assertEqual(canonical_boss(slug), slug)
            self.assertNotIn(slug, BOSS_ALIASES)
            self.assertNotIn(slug, MAP_SLUGS.values())

    def test_the_recorder_names_the_same_slugs(self):
        named = [slug for path in NAXX_ROOT.rglob("*.cpp") for slug in BOSS_STATE_SLUG.findall(text_of(path))]
        self.assertEqual(sorted(named), sorted(SLUGS))

    def test_a_council_pull_joins_its_encounter(self):
        for creature in ("thane-korth-azz", "lady-blaumeux", "baron-rivendare", "sir-zeliek", "the-four-horsemen"):
            self.assertEqual(canonical_boss(creature), "four-horsemen")
        for creature in ("stalagg", "feugen"):
            self.assertEqual(canonical_boss(creature), "thaddius")


class Keys(unittest.TestCase):
    def test_a_key_prefix_claims_its_own_fight_only(self):
        others = {slug for table in OTHER_TABLES for slug in table.values()}
        for prefix, owner in PREFIXES.items():
            claimed = {slug for slug in others | SLUGS if prefix_matches_boss(prefix, slug)}
            self.assertEqual(claimed, {owner}, prefix)

    def test_no_other_raids_key_prefix_claims_a_naxx_slug(self):
        for prefix in {key.partition(".")[0] for key in declared_keys()} - set(PREFIXES):
            self.assertEqual({slug for slug in SLUGS if prefix_matches_boss(prefix, slug)}, set(), prefix)

    def test_a_folder_writes_its_own_prefix(self):
        for folder, (_, prefix, phased) in CONTRACT.items():
            keys = folder_keys(folder)
            self.assertTrue(keys or folder in UNPROBED, folder)
            self.assertEqual({key.split(".")[0] for key in keys} - {prefix}, set(), folder)
            if phased:
                self.assertIn(f"{prefix}.phase", keys, folder)

    def test_every_key_a_reader_reads_is_declared(self):
        for folder, (slug, _, _) in CONTRACT.items():
            keys = READER_KEY.findall(text_of(BOTOBS / "bosses" / f"{slug.replace('-', '_')}.py"))
            self.assertTrue(keys or folder in UNPROBED, folder)
            self.assertLessEqual(set(keys), folder_keys(folder), folder)

    def test_every_reader_reads_its_own_slug(self):
        for slug in SLUGS:
            module = importlib.import_module(f"bosses.{slug.replace('-', '_')}")
            self.assertEqual(module.ENCOUNTER, slug)


if __name__ == "__main__":
    unittest.main()

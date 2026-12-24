"""Tests for the Yogg-Saron reader.

    python -m unittest discover -s tools/botobs/tests
"""
from __future__ import annotations

import json
import pathlib
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import yogg_saron as ys  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

TANK, HEALER, *REST = range(5001, 5009)
YOGG, GUARDIAN, MARKED, TENTACLE = ((1 << 32) | index for index in (1, 2, 3, 4))
PHASE_3, END = 60000, 100000
HOLY_LIGHT = 48782
GUARDIAN_SPELL = 64160

ROSTER = [{"g": TANK, "n": "Anvil", "r": "tank", "c": "warrior", "h": 0},
          {"g": HEALER, "n": "Mender", "r": "heal", "c": "paladin", "h": 0},
          *({"g": guid, "n": f"Archer{guid}", "r": "ranged", "c": "hunter", "h": 0} for guid in REST)]


def phase(when: int, value: int) -> dict:
    return {"t": when, "e": "note", "g": HEALER, "k": "yogg.phase", "txt": str(value)}


def hit(when: int, source: int, size: int = 20000, spell: int = 0) -> dict:
    return {"t": when, "e": "dmg", "s": source, "d": TANK, "sp": spell, "a": size, "ok": 0, "hp": 50.0}


def yogg_pull(*phases: dict, dies: int = 80000) -> list[dict]:
    """A tank dead at `dies` to three Guardian hits, a cast heal under way at the hit 10 s before."""
    records = [{"e": "hdr", "v": 19, "ts": 1789800000000, "map": 603, "inst": 7, "diff": 1, "boss": "yogg-saron",
                "roster": ROSTER},
               {"t": 0, "e": "pull", "boss": "yogg-saron", "src": "engage"},
               {"t": 1, "e": "unit", "g": YOGG, "en": ys.NPC_YOGG_SARON, "n": "Yogg-Saron", "b": 1},
               {"t": 1, "e": "unit", "g": GUARDIAN, "en": ys.NPC_IMMORTAL_GUARDIAN, "n": "Immortal Guardian"},
               {"t": 1, "e": "unit", "g": MARKED, "en": ys.NPC_MARKED_IMMORTAL_GUARDIAN, "n": "Marked Immortal Guardian"},
               {"t": 1, "e": "unit", "g": TENTACLE, "en": ys.NPC_CRUSHER_TENTACLE, "n": "Crusher Tentacle"},
               *phases, hit(50000, GUARDIAN),
               {"t": dies - 10500, "e": "cast", "s": HEALER, "sp": HOLY_LIGHT, "tgt": TANK, "ct": 1500},
               hit(dies - 10000, GUARDIAN), hit(dies - 9000, TENTACLE), hit(dies - 8000, GUARDIAN, spell=GUARDIAN_SPELL),
               hit(dies - 2000, GUARDIAN), hit(dies - 1000, MARKED), hit(dies, GUARDIAN),
               {"t": dies, "e": "death", "g": TANK, "killer": GUARDIAN, "x": 0, "y": 0, "z": 0, "blow": [GUARDIAN, 20000],
                "rewind": []},
               *({"t": when, "e": "snap", "u": [[guid, 0.0, 0.0, 0.0, 0.0, 0.0 if guid == TANK and when >= dies else 90.0,
                                                 70.0, 0] for guid in (TANK, HEALER, *REST)]}
                 for when in range(1000, END, 1000)),
               {"t": END, "e": "end", "out": "kill"}]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class HealsAhead(unittest.TestCase):
    def read(self, records: list[dict]) -> dict | None:
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "603_7_yogg-saron_1789800000.ndjson"
            path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
            return ys.ahead_row(Trace(path))

    def test_phase_three_guardians_on_a_tank(self):
        row = self.read(yogg_pull(phase(0, 1), phase(30000, 2), phase(PHASE_3, 3)))
        self.assertEqual((row["start"], row["held"], row["kill"]), (PHASE_3, 20000, True))
        self.assertEqual(row["under"], (1, 3))
        self.assertEqual([(death["tank"], death["damage"], death["under"]) for death in row["bursts"]],
                         [(TANK, 60000, False)])

    def test_a_pull_short_of_phase_three_has_none(self):
        self.assertIsNone(self.read(yogg_pull(phase(0, 1), phase(30000, 2))))


if __name__ == "__main__":
    unittest.main()

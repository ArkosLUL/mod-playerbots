"""`Judge`, the `--ahead` every boss reader with heals ahead shares, on one synthetic pull.

    python -m unittest discover -s tools/botobs/tests
"""
from __future__ import annotations

import contextlib
import io
import json
import pathlib
import sys
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from unittest import mock

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from raidobs import healing  # noqa: E402
from raidobs.healing import Judge, judged_row, judged_window, show_judged  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

TANK, OTHER_TANK, HEALER, *REST = range(5001, 5009)
BOSS = (1 << 32) | 1
ADD = (1 << 32) | 2
HOLY_LIGHT = 48782
HOLY_SHOCK = 48825
START, END = 10000, 100000
NAME = "603_7_golem_1789800000.ndjson"

ROSTER = [{"g": TANK, "n": "Anvil", "r": "tank", "c": "warrior", "h": 0},
          {"g": OTHER_TANK, "n": "Bulwark", "r": "tank", "c": "paladin", "h": 0},
          {"g": HEALER, "n": "Mender", "r": "heal", "c": "paladin", "h": 0},
          *({"g": guid, "n": f"Archer{guid}", "r": "ranged", "c": "hunter", "h": 0} for guid in REST)]


def note(when: int, key: str, text: str) -> dict:
    return {"t": when, "e": "note", "g": HEALER, "k": key, "txt": text}


def heal(when: int, takes: int = 1000) -> dict:
    return {"t": when, "e": "cast", "s": HEALER, "sp": HOLY_LIGHT, "tgt": TANK, "ct": takes}


def hit(when: int, size: int, source: int = BOSS, tank: int = TANK) -> dict:
    return {"t": when, "e": "dmg", "s": source, "d": tank, "sp": 0, "a": size, "ok": 0, "hp": 50.0}


def death(when: int, guid: int) -> dict:
    return {"t": when, "e": "death", "g": guid, "killer": BOSS, "x": 0, "y": 0, "z": 0, "blow": [BOSS, 9000], "rewind": []}


def golem_pull(health: float = 90.0, out: str = "kill") -> list[dict]:
    snaps = [{"t": when, "e": "snap", "u": [[guid, 0.0, 0.0, 0.0, 0.0, health, 70.0 - when / 1000, 0]
                                            for guid in (TANK, OTHER_TANK, HEALER, *REST)]}
             for when in range(1000, END, 1000)]
    records = [{"e": "hdr", "v": 13, "ts": 1789800000000, "map": 603, "inst": 7, "diff": 1, "boss": "golem",
                "roster": ROSTER},
               {"t": 0, "e": "pull", "boss": "golem", "src": "engage"},
               {"t": 1, "e": "unit", "g": BOSS, "en": 1, "n": "Golem", "b": 1},
               {"t": 1, "e": "unit", "g": ADD, "en": 2, "n": "Add"},
               {"t": 1, "e": "spell", "sp": HOLY_LIGHT, "n": "Holy Light"},
               {"t": 1, "e": "spell", "sp": HOLY_SHOCK, "n": "Holy Shock"},
               hit(5000, 20000), death(6000, REST[0]),
               note(20000, "golem.ahead", f"cast {TANK} by 1 size 20000 left 24"), heal(20000), hit(20800, 20000),
               note(21000, "golem.ahead", f"through {TANK}"), hit(22000, 20000), hit(23000, 7000),
               hit(24000, 20000, source=ADD), note(25000, "golem.spike", f"{TANK} with {HOLY_SHOCK} in 900 short 4000"),
               note(30000, "golem.ahead", f"cast {TANK} by 1 size 20000 left 30"), heal(30000),
               note(30500, "golem.ahead", f"let go {TANK}"), hit(30800, 20000),
               death(40000, REST[1]),
               hit(68000, 20000), hit(69000, 20000), hit(70000, 15000), death(70000, TANK), hit(75000, 20000, tank=OTHER_TANK),
               death(80000, REST[2]), {"t": END, "e": "end", "out": out}, *snaps]
    return sorted(records, key=lambda rec: rec.get("t", -1))


GOLEM = Judge(slug="golem", title="GOLEM", pulls=r"603_\d+_golem_\d+\.ndjson", blows="his big hits",
              span=lambda trace: (START, END) if trace.of("snap") else None,
              blow=lambda trace, rec: rec["s"] == BOSS, marks=(20, 80),
              was={key: f"was {key}" for key in ("bursts", "kills", "under", "mana", "lost")},
              own=lambda trace, row: {"twice": 2 * len(row["bursts"])},
              lines=lambda rows: [f"twice {sum(row['twice'] for row in rows)}"])


def golem_row(trace: Trace) -> dict | None:
    return judged_row(trace, GOLEM)


class JudgedPulls(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = pathlib.Path(folder.name)

    def write(self, records: list[dict], name: str = NAME) -> pathlib.Path:
        path = self.root / name
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return path

    def text(self, show, *args) -> str:
        with contextlib.redirect_stdout(io.StringIO()) as out, \
                mock.patch.object(healing, "ProcessPoolExecutor", ThreadPoolExecutor):
            show(*args)
        return out.getvalue()

    def test_one_pull(self):
        self.assertEqual(self.text(show_judged, Trace(self.write(golem_pull())), GOLEM), (
            "HEALS AHEAD\n"
            "  heals ahead: 2 cast, 1.3 a minute; 1 through, 1 let go, 0 broken; the hit would have left a median 30%\n"
            "  casts ahead by healer: Mender 2\n"
            "  spike answers: Holy Shock 1; the tank a median 4k short\n"
            "  to the first tank death, +60 s: a cast heal under way at 20% of his big hits (n 5), healer mana at +20/80 "
            "s 40/-%, 1 raid death(s)\n"
            "  tanks dead within 4 s from 60% or more, the raid up: 1\n"
            "    +60.0 s Anvil: 3 hits in 2.0 s for 55k off 1; no cast heal under way at the first\n"
            "  twice 2\n"))

    def test_a_death_the_boss_names_no_burst_is_left_out(self):
        picky = Judge(**{**GOLEM.__dict__, "burst": lambda trace, death: death["damage"] > 60000})
        self.assertEqual(judged_row(Trace(self.write(golem_pull())), picky)["bursts"], [])

    def test_a_tank_worn_down_first_is_no_burst(self):
        self.assertEqual(golem_row(Trace(self.write(golem_pull(health=50.0))))["bursts"], [])

    def test_a_pull_without_the_span_reads_empty(self):
        trace = Trace(self.write([rec for rec in golem_pull() if rec["e"] != "snap"]))
        self.assertIsNone(golem_row(trace))
        self.assertEqual(self.text(show_judged, trace, GOLEM), "HEALS AHEAD\n")

    def test_the_pulls_a_report_names(self):
        self.write(golem_pull())
        other = NAME.replace("_7_", "_8_")
        self.write(golem_pull(health=50.0, out="wipe"), other)
        report = self.root / "report.md"
        report.write_text(f"| 1 | uld1 (A) | run | kill | {NAME} |\n| 2 | uld2 (B) | run | wipe | {other} |\n"
                          f"| 3 | uld3 (B) | run | wipe | {NAME.replace('_7_', '_9_')} |\n", encoding="utf-8")
        text = self.text(judged_window, GOLEM, golem_row,
                         ["--ahead", "--window", str(report), "--traces", str(self.root)])
        self.assertIn("GOLEM over 2 of 3 pulls\n  a tank dead within 4 s from 60% or more, the raid up: 1 of 2 pulls, 1 "
                      "deaths; median 3 hits in 2.0 s for 55k, a cast heal under way at the first in 0; was bursts\n"
                      "  kills 1 of 2; was kills\n  twice 2\n  to the first tank death: a cast heal under way at 20% of his "
                      "big hits (n 10); was under\n  healer mana at +20 s 40% (n 2), +80 s -; was mana\n"
                      "  raid deaths 1.00 a pull, 1.00 a minute; was lost\n", text)
        self.assertIn("  A: 1 pulls, 1 with such a death, 1 kills\n  B: 1 pulls, 0 with such a death, 0 kills\n", text)

    def test_traces_given_themselves(self):
        text = self.text(judged_window, GOLEM, golem_row, ["--ahead", "--window", str(self.write(golem_pull()))])
        self.assertIn("GOLEM over 1 of 1 pulls\n", text)
        self.assertNotIn("  -: ", text)


if __name__ == "__main__":
    unittest.main()

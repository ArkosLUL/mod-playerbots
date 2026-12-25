"""`Judge`, the `--ahead` every boss reader with heals ahead shares, on one synthetic pull, and `quality_row`, how well
those heals were spent, on another where each of its figures is one or two.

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
from raidobs.healing import (  # noqa: E402
    Judge, by_switch, judged_row, judged_window, quality_lines, quality_row, show_judged)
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
            "  twice 2\n"
            "  heals ahead landed on the tank they were for: 0, - overheal; - within 0.7 s of another healer's, - "
            "overheal\n"
            "  heals ahead let go: 1, 0 with the tank 20% or more down as they were due\n"
            "  heals ahead followed onto a later cast: 0 of 2, 0 of those let go\n"
            "  casts broken for a spike: 0\n"
            "  hits of 30% of a tank's health or more, the raid up: a cast heal under way at - of 0\n"))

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

    def test_a_window_that_ran_the_setting_both_ways_is_told_apart(self):
        report = []
        for inst, setting in ((7, 1), (8, 0), (9, 0)):
            records = golem_pull()
            records[0] = {**records[0], "cfg": {"predictive-healing": setting}}
            self.write(records, NAME.replace("_7_", f"_{inst}_"))
            report.append(f"| {inst} | uld1 (A) | run | kill | {NAME.replace('_7_', f'_{inst}_')} |\n")
        path = self.root / "report.md"
        path.write_text("".join(report), encoding="utf-8")
        text = self.text(judged_window, GOLEM, golem_row, ["--ahead", "--window", str(path), "--traces", str(self.root)])
        self.assertIn("  with predictive-healing on: 1 pulls\n  a tank dead within 4 s", text)
        self.assertIn("  A: 1 pulls, 1 with such a death, 1 kills\n  with predictive-healing off: 2 pulls\n"
                      "  a tank dead within 4 s", text)
        self.assertTrue(text.endswith("  A: 2 pulls, 2 with such a death, 2 kills\n"), text)
        self.assertEqual(by_switch([1, 1], int), [("", [1, 1])])
        self.assertEqual(by_switch([1, None, 0], lambda value: value), [("", [1, None, 0])])


SECOND_HEALER = 5009
FLASH = 48785
COPY = 53652
SMASH = 62466


def ahead(when: int, healer: int, tank: int, target: int | None = None) -> list[dict]:
    """A heal ahead's note and its 1 s cast."""
    return [{"t": when, "e": "note", "g": healer, "k": "golem.ahead", "txt": f"cast {tank} by 1 size 20000 left 24"},
            {"t": when, "e": "cast", "s": healer, "sp": HOLY_LIGHT, "tgt": target or tank, "ct": 1000}]


def ended(when: int, healer: int, how: str) -> dict:
    return {"t": when, "e": "note", "g": healer, "k": "golem.ahead", "txt": how}


def healed(when: int, healer: int, target: int, over: int, spell: int = HOLY_LIGHT, pct: float = 100.0) -> dict:
    return {"t": when, "e": "heal", "s": healer, "d": target, "sp": spell, "a": 10000, "oh": over, "hp": pct}


class SpentHeals(unittest.TestCase):
    """Tanks have 50000 health, so 15000 is a big hit."""

    def row(self, *groups: list[dict], calls: dict | None = None) -> dict:
        roster = ROSTER + [{"g": SECOND_HEALER, "n": "Patcher", "r": "heal", "c": "priest", "h": 0}]
        records = [{"e": "hdr", "v": 13, "ts": 1789800000000, "map": 603, "inst": 7, "diff": 1, "boss": "golem",
                    "roster": roster}, {"t": 0, "e": "pull", "boss": "golem", "src": "engage"},
                   {"t": 1, "e": "unit", "g": BOSS, "en": 1, "n": "Golem", "b": 1},
                   *({"t": 1, "e": "unit", "g": tank, "en": 0, "n": "Tank", "mhp": 50000} for tank in (TANK, OTHER_TANK)),
                   {"t": 1, "e": "spell", "sp": HOLY_LIGHT, "n": "Holy Light"},
                   {"t": 1, "e": "spell", "sp": FLASH, "n": "Flash of Light"}, {"t": END, "e": "end", "out": "kill"},
                   *(rec for group in groups for rec in group)]
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / NAME
            path.write_text("".join(json.dumps(rec) + "\n" for rec in sorted(records, key=lambda rec: rec.get("t", -1))),
                            encoding="utf-8")
            trace = Trace(path)
        return quality_row(trace, "golem.ahead", "golem.spike", [(0, END)], calls)

    def snap(self, when: int, health: float, casting: int = 0, guid: int = REST[0], healer: int = HEALER) -> dict:
        return {"t": when, "e": "snap", "u": [[guid, 0, 0, 0, 0, health, 50, 0, 0, 0, 0, 0],
                                              [healer, 0, 0, 0, 0, 100, 50, 0, 0, 0, casting, 0]]}

    def test_a_heal_soon_after_another_healers_is_a_pair(self):
        row = self.row(ahead(20000, HEALER, TANK), ahead(20400, SECOND_HEALER, TANK),
                       [healed(21000, HEALER, TANK, 1000), healed(21400, SECOND_HEALER, TANK, 9000)],
                       ahead(23000, HEALER, TANK), [healed(24000, HEALER, TANK, 2000)],
                       ahead(24000, SECOND_HEALER, OTHER_TANK), [healed(25000, SECOND_HEALER, OTHER_TANK, 0)])
        self.assertEqual(row["landed"], [(0.1, False), (0.9, True), (0.2, False), (0.0, False)])
        self.assertIn("for: 4, 30% overheal; 25.0% within 0.7 s of another healer's, 90% overheal; was so",
                      quality_lines([row], {"pairs": "was so"})[0])

    def test_a_beacon_copy_counts_on_the_tank_it_was_for(self):
        beamed = ahead(20000, HEALER, TANK, target=OTHER_TANK) + [healed(21000, HEALER, OTHER_TANK, 9000)]
        self.assertEqual(self.row(beamed, [healed(21002, HEALER, TANK, 500, COPY)])["landed"], [(0.05, False)])
        self.assertEqual(self.row(beamed)["landed"], [])

    def test_an_end_noted_on_the_next_cast_of_the_spell_is_a_stray(self):
        follow = {"t": 21100, "e": "cast", "s": HEALER, "sp": HOLY_LIGHT, "tgt": REST[0], "ct": 1000}
        row = self.row(ahead(20000, HEALER, TANK), [healed(21000, HEALER, TANK, 0), follow, ended(21900, HEALER, "let go 1")])
        self.assertEqual((row["stray"], row["let go"]), ([True], []))
        kept = self.row(ahead(20000, HEALER, TANK), [ended(21000, HEALER, "through 1"), follow])
        self.assertEqual(kept["stray"], [])
        late = self.row(ahead(20000, HEALER, TANK), [follow, ended(21220, HEALER, "through 1")])
        self.assertEqual(late["stray"], [])

    def test_a_heal_let_go_with_the_tank_down_as_it_was_due(self):
        gone = ahead(20000, HEALER, TANK) + [ended(20800, HEALER, "let go 1")]
        struck = {**hit(20900, 15000), "hp": 100.0}
        self.assertEqual(self.row(gone, [struck])["let go"], [True])
        self.assertEqual(self.row(gone, [{**struck, "t": 21200}, self.snap(20900, 100.0, guid=TANK)])["let go"], [False])

    def broken(self, health: float, spell: int = FLASH, target: int = REST[0]) -> list[dict]:
        return self.row([{"t": 20000, "e": "cast", "s": HEALER, "sp": spell, "tgt": target, "ct": 1500},
                         self.snap(20100, health, spell), self.snap(20900, health),
                         {"t": 21000, "e": "note", "g": HEALER, "k": "golem.spike",
                          "txt": f"{TANK} with {HOLY_SHOCK} in 900 short 4000"}, death(23000, REST[0])])["broken"]

    def test_a_cast_dropped_for_a_spike_names_its_target(self):
        self.assertEqual([(one["target"], one["health"], one["dead"]) for one in self.broken(20.0)], [(REST[0], 20.0, True)])
        self.assertEqual(self.broken(20.0, target=OTHER_TANK), [])
        row = {"cast": 0, "landed": [], "stray": [], "let go": [], "broken": self.broken(20.0) + self.broken(90.0),
               "big": [], "calls": {}, "switch": 1}
        self.assertIn("casts broken for a spike: 2, their targets at a median 55%, 1 under 25%, 2 dead within 4 s",
                      quality_lines([row]))

    def test_big_hits_and_those_a_boss_names(self):
        named = {**hit(20800, 15000), "sp": SMASH}
        row = self.row(ahead(20000, HEALER, TANK), [hit(20500, 14000), named, {**named, "t": 40000}, hit(50000, 20000),
                       {"t": 39500, "e": "cast", "s": SECOND_HEALER, "sp": FLASH, "tgt": TANK, "ct": 1000}],
                       calls={"Smash": (SMASH,)})
        self.assertEqual((row["big"], row["calls"]), ([True, True, False], {"Smash": [(True, True), (False, True)]}))
        lines = quality_lines([row], {"Smash": "was less"})
        self.assertIn("a cast heal under way at 67% of 3", lines[-2])
        self.assertEqual(lines[-1], "Smash hits of that size: a heal ahead under way at 50% of 2, any cast heal at 100%; "
                                    "was less")

    def test_big_hits_stop_counting_with_the_raid_down(self):
        down = [death(30000, guid) for guid in REST[:3]]
        self.assertEqual(self.row([hit(20000, 20000), hit(40000, 20000)], down)["big"], [False])


if __name__ == "__main__":
    unittest.main()

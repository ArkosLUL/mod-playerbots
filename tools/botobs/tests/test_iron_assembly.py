"""Tests for the Assembly of Iron reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic hard mode pull pins the kill order verdict, healer mana at each member's death, an
Overwhelming Power carrier's Meltdown, a Fusion Punch kill with the strategy's verdict on it, a punch
before Steelbreaker is alone, the tank defensives by node, a member sinking under the floor, the Runes of
Power after Brundir's death, the guide figures of one pull and of a window, the punches the heals ahead are
judged on, and the deaths per phase. The
shared v14 fixture shows every section reads empty elsewhere.
"""
from __future__ import annotations

import contextlib
import io
import json
import math
import pathlib
import sys
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from unittest import mock

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import iron_assembly as ia  # noqa: E402
from raidobs.healing import judged_lines  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"

TANK = 7801
PARTNER = 7802
PRIEST = 7803
DRUID = 7804
STEEL = (1 << 32) | 1
MOLGEIM = (1 << 32) | 2
BRUNDIR = (1 << 32) | 3


def snap(t: int, priest_mana: float, steel_hp: float = 100.0) -> dict:
    return {"t": t, "e": "snap", "u": [
        [TANK, 1608.0, 101.0, 427.3, 0, 100, 100, STEEL],
        [PARTNER, 1575.9, 132.3, 427.3, 0, 100, 100, STEEL],
        [PRIEST, 1577.2, 121.0, 427.3, 0, 100, priest_mana, 0],
        [STEEL, 1574.0, 134.0, 427.3, 0, steel_hp, 0, PARTNER],
    ]}


def alive(t: int, mask: int) -> dict:
    return {"t": t, "e": "note", "g": PRIEST, "k": "ironassembly.alive", "txt": str(mask)}


def pull(last_mask: int = 1, out: str = "wipe") -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1795290000000, "map": 603, "inst": 4, "diff": 1,
         "boss": "stormcaller-brundir", "bin": 1795289000000,
         "cfg": {"cheats": "food,taxi,raid", "mapthreads": 6, "hardmode": {"iron-assembly": 1}, "iccbuffs": 0},
         "roster": [{"g": TANK, "n": "Bulwark", "r": "tank", "c": 2, "h": 0},
                    {"g": PARTNER, "n": "Rampart", "r": "tank", "c": 6, "h": 0},
                    {"g": PRIEST, "n": "Mender", "r": "heal", "c": 5, "h": 0},
                    {"g": DRUID, "n": "Grove", "r": "heal", "c": 11, "h": 0}]},
        {"t": 0, "e": "unit", "g": STEEL, "en": 32867, "n": "Steelbreaker", "b": 1},
        {"t": 0, "e": "unit", "g": MOLGEIM, "en": 32927, "n": "Runemaster Molgeim", "b": 1},
        {"t": 0, "e": "unit", "g": BRUNDIR, "en": 32857, "n": "Stormcaller Brundir", "b": 1},
        {"t": 0, "e": "spell", "sp": 63493, "n": "Fusion Punch"},
        {"t": 0, "e": "spell", "sp": 63526, "n": "High Voltage"},
        {"t": 0, "e": "pull", "boss": "stormcaller-brundir", "src": "engage"},
        alive(10, 7),
        {"t": 9000, "e": "cast", "s": PRIEST, "sp": 34433, "tgt": BRUNDIR},
        snap(5000, 95.0),
        alive(100000, 3),
        snap(100000, 40.0),
        alive(200000, last_mask),
        snap(200000, 5.0, 99.0),
        {"t": 208000, "e": "aura", "d": TANK, "s": STEEL, "sp": 61888, "st": 1, "dur": 35000},
        {"t": 243000, "e": "aura", "d": TANK, "s": STEEL, "sp": 61888, "r": 1, "st": 1, "dur": 0},
        {"t": 243000, "e": "death", "g": TANK, "killer": TANK, "x": 1607.0, "y": 101.0, "z": 427.3,
         "auras": [[61888, 1, 0, STEEL, 208000, -1, 0]], "rewind": []},
        {"t": 243000, "e": "cast", "s": STEEL, "sp": 61902},
        snap(250000, 3.0, 60.0),
        {"t": 260000, "e": "dmg", "s": STEEL, "d": PARTNER, "sp": 63493, "a": 43618, "hp": 90.9, "rs": 10904},
        {"t": 260010, "e": "death", "g": PARTNER, "killer": STEEL, "x": 1575.9, "y": 132.3, "z": 427.3,
         "rewind": [[260000, STEEL, 63493, 43618]]},
        {"t": 270000, "e": "death", "g": PRIEST, "killer": STEEL, "x": 1577.2, "y": 121.0, "z": 427.3,
         "rewind": [[270000, STEEL, 63526, 6111]]},
        {"t": 280000, "e": "end", "out": out},
    ]


def load(records: list[dict]) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / "603_4_stormcaller-brundir_1795290000.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def printed(show, *args) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
        show(*args)
    return out.getvalue()


class Banner(unittest.TestCase):
    def test_steelbreaker_last_on_a_kill_is_hard_mode(self):
        text = printed(ia.show_banner, load(pull(out="kill")))
        self.assertIn("outcome kill, hard mode triggered: Steelbreaker died last (toggle on)", text)

    def test_a_wipe_only_names_the_order(self):
        self.assertIn("hard mode order: Steelbreaker was the last one up", printed(ia.show_banner, load(pull())))

    def test_brundir_last_is_normal_mode(self):
        text = printed(ia.show_banner, load(pull(last_mask=4, out="kill")))
        self.assertIn("normal mode order: Brundir was the last one up", text)


class Phases(unittest.TestCase):
    def test_healer_mana_at_each_death_and_the_mana_returns(self):
        text = printed(ia.show_phases, load(pull()))
        self.assertIn("1:40.000  Brundir died, Steelbreaker + Molgeim left, healer mana Mender 40%", text)
        self.assertIn("3:20.000  Molgeim died, Steelbreaker left, healer mana Mender 5%", text)
        self.assertIn("Steelbreaker alone for 80s, lowest 60.0%, 60.0% at the end", text)
        self.assertIn("healers under 10% mana from: Mender 3:20.000", text)
        self.assertIn("0:09.000  Shadowfiend from Mender at 95% mana", text)


class Empowered(unittest.TestCase):
    def test_meltdown_and_punch(self):
        text = printed(ia.show_empowered, load(pull()))
        self.assertIn("3:28.000  Overwhelming Power on Bulwark: Meltdown at 4:03.000, 2 yd from the Meltdown point",
                      text)
        self.assertIn("4:20.000  Fusion Punch Rampart 43.6k at 91%, 1 charge(s), 10.9k resisted, no defensive  KILLED",
                      text)

    def test_the_verdict_and_button_on_a_punch(self):
        records = pull()
        records[-1:-1] = [
            {"t": 257200, "e": "note", "g": PARTNER, "k": "ironassembly.punch", "txt": "under 41k"},
            {"t": 257300, "e": "note", "g": PARTNER, "k": "ironassembly.punchdef", "txt": "icebound fortitude"},
        ]
        text = printed(ia.show_empowered, load(records))
        self.assertIn("4:20.000  Fusion Punch Rampart 43.6k at 91%, 1 charge(s), 10.9k resisted, expected 41k (under "
                      "the floor), defensive icebound fortitude  KILLED", text)

    def test_never_reached(self):
        self.assertIn("never reached", printed(ia.show_empowered, load(pull(last_mask=3))))


class Punches(unittest.TestCase):
    def test_every_phase_with_an_idle_row_between(self):
        records = pull()
        records[-1:-1] = [
            {"t": 147000, "e": "note", "g": TANK, "k": "ironassembly.punch", "txt": "safe 26k"},
            {"t": 150000, "e": "dmg", "s": STEEL, "d": TANK, "sp": 63493, "a": 27000, "hp": 100.0, "rs": 0},
            {"t": 150100, "e": "note", "g": TANK, "k": "ironassembly.punch", "txt": "idle"},
        ]
        text = printed(ia.show_punches, load(records))
        self.assertIn("2:30.000  Steelbreaker + Molgeim: Fusion Punch Bulwark 27.0k at 100%, 0 charge(s), "
                      "expected 26k (safe), no defensive", text)
        self.assertIn("4:20.000  Steelbreaker: Fusion Punch Rampart 43.6k at 91%, 1 charge(s), 10.9k resisted, "
                      "no defensive  KILLED", text)

    def test_who_else_the_blast_killed_and_the_rebirth_after(self):
        records = pull()
        records[1:1] = [{"t": 0, "e": "spell", "sp": 61889, "n": "Meltdown"}]
        records[-1:-1] = [
            {"t": 242700, "e": "death", "g": PRIEST, "killer": STEEL, "x": 1600.0, "y": 105.0, "z": 427.3,
             "rewind": [[242700, STEEL, 61889, 29250]]},
            {"t": 244000, "e": "cast", "s": DRUID, "sp": 48477, "tgt": TANK},
        ]
        text = printed(ia.show_empowered, load(records))
        self.assertIn("Meltdown at 4:03.000, 2 yd from the Meltdown point, 1 more killed", text)
        self.assertIn("4:04.000  Rebirth from Grove on Bulwark (tank)", text)


class Revived(unittest.TestCase):
    def test_buffs_back_inside_the_window_and_what_it_died_without(self):
        records = pull()
        records[1:1] = [{"t": 0, "e": "spell", "sp": sp, "n": name} for sp, name in
                        ((48469, "Mark of the Wild"), (20217, "Blessing of Kings"),
                         (25898, "Greater Blessing of Kings"), (48162, "Prayer of Fortitude"))]
        records[-1:-1] = [
            {"t": 150000, "e": "death", "g": PARTNER, "killer": STEEL, "x": 1575.9, "y": 132.3, "z": 427.3,
             "auras": [[25898, 1, 0, TANK, -1, -1, 1], [48162, 1, 0, PRIEST, -1, -1, 1]],
             "rewind": [[150000, STEEL, 63493, 50000]]},
            {"t": 160000, "e": "snap", "u": [[PARTNER, 1575.9, 132.3, 427.3, 0, 18, 100, 0]]},
            {"t": 161000, "e": "aura", "d": PARTNER, "s": DRUID, "sp": 48469, "st": 1, "dur": 1800000, "p": 1},
            {"t": 161200, "e": "note", "g": PRIEST, "k": "ironassembly.rebuff", "txt": f"none:nobody {PARTNER}"},
            {"t": 161500, "e": "aura", "d": PARTNER, "s": TANK, "sp": 20217, "st": 1, "dur": 600000, "p": 1},
            {"t": 200500, "e": "aura", "d": PARTNER, "s": PRIEST, "sp": 48162, "st": 1, "dur": 3600000, "p": 1},
        ]
        punched = next(rec for rec in records if rec.get("e") == "death" and rec["t"] == 260010)
        punched["auras"] = [[20217, 1, 0, TANK, 161500, -1, 1], [48469, 1, 0, DRUID, 161000, -1, 1]]
        text = printed(ia.show_revived, load(records))
        self.assertIn("2:40.000  Rampart up at 18%, dead since 2:30.000", text)
        self.assertIn("2:41.000    Mark of the Wild from Grove", text)
        self.assertIn("2:41.200    Mender: none:nobody", text)
        self.assertIn("2:41.500    Blessing of Kings from Bulwark", text)
        self.assertNotIn("Prayer of Fortitude from", text)
        self.assertIn("4:20.010  Rampart died again, without Fortitude", text)

    def test_a_buff_landing_before_the_first_live_sample_counts(self):
        records = pull()
        records[1:1] = [{"t": 0, "e": "spell", "sp": 48162, "n": "Prayer of Fortitude"}]
        records[-1:-1] = [
            {"t": 150000, "e": "death", "g": PARTNER, "killer": STEEL, "x": 1575.9, "y": 132.3, "z": 427.3,
             "auras": [[48162, 1, 0, PRIEST, -1, -1, 1]], "rewind": [[150000, STEEL, 63493, 50000]]},
            {"t": 159900, "e": "aura", "d": PARTNER, "s": PRIEST, "sp": 48162, "st": 1, "dur": 3600000, "p": 1},
            {"t": 160000, "e": "snap", "u": [[PARTNER, 1575.9, 132.3, 427.3, 0, 18, 100, 0]]},
        ]
        punched = next(rec for rec in records if rec.get("e") == "death" and rec["t"] == 260010)
        punched["auras"] = [[48162, 1, 0, PRIEST, 159900, -1, 1]]
        text = printed(ia.show_revived, load(records))
        self.assertIn("2:40.000  Rampart up at 18%, dead since 2:30.000", text)
        self.assertIn("2:39.900    Prayer of Fortitude from Mender", text)
        self.assertIn("4:20.010  Rampart died again, every raid buff back", text)

    def test_how_long_a_tank_risen_out_of_reach_took_to_reach_a_healer(self):
        records = pull()

        def at(t: int, x: float, y: float) -> dict:
            return {"t": t, "e": "snap", "u": [[PARTNER, x, y, 427.3, 0, 15, 100, 0],
                                               [PRIEST, 1560.0, 150.0, 427.3, 0, 100, 50, 0]]}

        records[-1:-1] = [
            {"t": 150000, "e": "death", "g": PARTNER, "killer": PARTNER, "x": 1608.4, "y": 99.8, "z": 427.3,
             "auras": [], "rewind": []},
            at(160000, 1608.4, 99.8), at(160500, 1608.4, 99.8), at(161000, 1608.4, 99.8),
            at(161500, 1600.0, 108.0), at(162000, 1592.0, 116.0), at(162500, 1585.0, 124.0),
        ]
        text = printed(ia.show_revived, load(records))
        self.assertIn("2:40.000    walk: a healer in 40 yd after 2.5s, stood 1.0s on the way", text)


class Defensives(unittest.TestCase):
    def test_who_was_on_the_tank_and_which_node_cast_it(self):
        records = pull()
        records[-1:-1] = [
            {"t": 249500, "e": "note", "g": PARTNER, "k": "ironassembly.punch", "txt": "under 41k"},
            {"t": 250200, "e": "cast", "s": TANK, "sp": 642, "tgt": 0},
            {"t": 250300, "e": "cast", "s": PARTNER, "sp": 48792, "tgt": 0},
            {"t": 250400, "e": "cast", "s": TANK, "sp": 48788, "tgt": TANK},
            {"t": 250500, "e": "cast", "s": TANK, "sp": 48788, "tgt": PRIEST},
        ]
        text = printed(ia.show_defensives, load(records))
        self.assertIn("4:10.200  Bulwark Divine Shield at 100%, nothing on it (class node)", text)
        self.assertIn("4:10.300  Rampart Icebound Fortitude at 100%, Steelbreaker on it (punch node)", text)
        self.assertIn("4:10.400  Bulwark Lay on Hands at 100%, nothing on it (class node)", text)
        self.assertEqual(text.count("Lay on Hands"), 1)
        self.assertIn("class casts with nothing on the tank: 2", text)


class Floor(unittest.TestCase):
    def test_a_member_walking_into_a_hole_in_the_floor(self):
        records = pull()

        def at(t: int, z: float) -> dict:
            return {"t": t, "e": "snap", "u": [[PRIEST, 1548.6, 147.9, z, 0, 90, 50, 0]]}

        records[-1:-1] = [
            {"t": 216000, "e": "note", "g": PRIEST, "k": "ironassembly.spot", "txt": "spread"},
            {"t": 216100, "e": "move", "g": PRIEST, "k": "point", "x": 1547.95, "y": 150.38, "z": 427.27, "tgt": 0,
             "ok": 1, "r": "", "by": "iron assembly raid position action", "pr": "combat"},
            at(217000, 425.5), at(217500, 421.0), at(218000, 400.0),
        ]
        text = printed(ia.show_floor, load(records))
        self.assertIn("3:37.500  Mender (heal) sank at (1548.6, 147.9), walking to (1548.0, 150.4) by iron assembly "
                      "raid position action, spot spread, down to Z 400, died at 4:30.000", text)

    def test_none_on_the_floor(self):
        self.assertIn("none", printed(ia.show_floor, load(pull())))


class Runes(unittest.TestCase):
    MAGE = 7805
    ROGUE = 7806

    def records(self) -> list[dict]:
        records = pull()
        records[0]["roster"] += [{"g": self.MAGE, "n": "Ember", "r": "ranged", "c": 8, "h": 0},
                                 {"g": self.ROGUE, "n": "Shiv", "r": "melee", "c": 4, "h": 0}]

        def at(t: int, mage_x: float, molgeim_x: float, death_x: float | None = None) -> dict:
            return {"t": t, "e": "snap", "hz": [] if death_x is None else [[63490, death_x, 121.0, 427.3, 13.0, 1]],
                    "u": [[self.MAGE, mage_x, 121.0, 427.3, 0, 100, 90, MOLGEIM],
                          [self.ROGUE, 1606.0, 121.0, 427.3, 0, 100, 90, MOLGEIM],
                          [BRUNDIR, 1610.0, 121.0, 427.3, 0, 5, 0, 0],
                          [MOLGEIM, molgeim_x, 121.0, 427.3, 0, 100, 0, TANK]]}

        records[-1:-1] = [
            at(89000, 1577.0, 1576.0),
            {"t": 90000, "e": "cast", "s": BRUNDIR, "sp": 63513, "tgt": BRUNDIR},
            {"t": 99000, "e": "note", "g": self.MAGE, "k": "ironassembly.rune", "txt": "far 1610,121,427"},
            {"t": 101000, "e": "note", "g": self.MAGE, "k": "ironassembly.rune", "txt": "take 1610,121,427"},
            {"t": 117000, "e": "note", "g": self.MAGE, "k": "ironassembly.rune", "txt": "death 1610,121,427"},
            {"t": 127000, "e": "note", "g": self.MAGE, "k": "ironassembly.rune", "txt": "none"},
            at(100000, 1577.0, 1576.0), at(107000, 1612.0, 1603.5), at(117000, 1612.0, 1608.0, 1594.0),
            at(127000, 1577.0, 1576.0),
        ]
        records[-1:-1] = [{"t": 0, "e": "spell", "sp": 63490, "n": "Rune of Death"},
                          {"t": 150000, "e": "death", "g": self.ROGUE, "killer": MOLGEIM, "x": 1594.0, "y": 121.0,
                           "z": 427.3, "rewind": [[150000, MOLGEIM, 63490, 9000]]}]
        return records[:1] + sorted(records[1:], key=lambda rec: rec["t"])

    def test_who_stood_in_the_rune_brundir_left_and_the_verdict_on_it(self):
        text = printed(ia.show_runes, load(self.records()))
        self.assertIn("Molgeim's phase 1:40.000 to 3:20.000, 100.0s", text)
        self.assertIn("1:30.000  on Brundir, 33 yd from the stack, 27s of the phase, 0.7 ranged and 1.0 melee in it, "
                      "Rune of Death 16.0 yd off; casters read take 16s, death 10s, far 1s", text)
        self.assertIn("verdict per caster: none 73s, take 16s, death 10s, far 1s", text)
        self.assertIn("ranged in a rune, mean 20.0s: Ember 20s", text)
        self.assertIn("Molgeim: 10.0s in a rune, 10.0s within 8.5 yd of one, 7.0s further off", text)
        self.assertIn("dealer-seconds in a rune with a Rune of Death up: 10.0s inside its 15.4 yd, 10.0s under 18.5, "
                      "0.0s beyond", text)
        self.assertIn("deaths to a Rune of Death: 1, Shiv (melee) 2:30.000", text)

    def test_a_trace_from_before_the_verdict_rows(self):
        records = [rec for rec in self.records() if rec.get("k") != "ironassembly.rune"]
        text = printed(ia.show_runes, load(records))
        self.assertIn("verdict per caster: no ironassembly.rune rows", text)
        self.assertNotIn("casters read", text)

    def test_molgeim_dead_before_brundir(self):
        self.assertIn("Brundir did not die before Molgeim", printed(ia.show_runes, load(pull(last_mask=3)[:7])))


class Guide(unittest.TestCase):
    MAGE = 7805
    HUNTER = 7807

    def records(self, turned: bool = True) -> list[dict]:
        records = pull(out="kill")
        records[0]["roster"] += [{"g": self.MAGE, "n": "Ember", "r": "ranged", "c": 8, "h": 0},
                                 {"g": self.HUNTER, "n": "Quill", "r": "ranged", "c": 3, "h": 0}]

        def note(t: int, guid: int, key: str, text: str) -> dict:
            return {"t": t, "e": "note", "g": guid, "k": f"ironassembly.{key}", "txt": text}

        def move(t: int, guid: int, by: str) -> dict:
            return {"t": t, "e": "move", "g": guid, "ok": 1, "x": 0.0, "y": 0.0, "by": by}

        def act(t: int, name: str, verdict: str = "OK") -> dict:
            return {"t": t, "e": "act", "g": self.MAGE, "a": name, "vd": verdict}

        def held(t: int, by: int) -> dict:
            return {"t": t, "e": "snap", "u": [[STEEL, 1590.0, 121.0, 427.3, 0, 100, 0, by],
                                               [BRUNDIR, 1600.0, 121.0, 427.3, 0, 100, 0, 0]]}

        def on_rune(t: int, facing: float, hunter_x: float) -> dict:
            return {"t": t, "e": "snap", "u": [[STEEL, 1589.0, 121.0, 427.3, facing, 90, 0, PARTNER],
                                               [self.MAGE, 1598.0, 121.0, 427.3, 0, 100, 90, STEEL],
                                               [self.HUNTER, hunter_x, 121.0, 427.3, 0, 100, 90, STEEL]]}

        records[-1:-1] = [
            note(10, PARTNER, "tank", f"{STEEL} steelbreaker"), note(12, TANK, "tank", f"{BRUNDIR} brundir"),
            held(1000, TANK), held(2000, PARTNER),
            move(3000, PARTNER, "iron assembly tank assignment action"),
            move(3500, PARTNER, "reach melee"), move(3900, PARTNER, "reach melee"), move(30000, PARTNER, "reach melee"),
            act(50000, "corruption on attacker"), act(51000, "corruption on attacker", "FAIL"),
            act(52000, "fireball"), act(210000, "living bomb on attacker"),
            move(120000, self.HUNTER, "flee"), move(120400, self.HUNTER, "flee"), move(121000, self.HUNTER, "flee"),
            {"t": 189000, "e": "snap", "u": [[MOLGEIM, 1600.0, 121.0, 427.3, 0, 12, 0, TANK]]},
            {"t": 190000, "e": "cast", "s": MOLGEIM, "sp": 63513, "tgt": MOLGEIM},
            note(195000, PARTNER, "lastrune", "take 1600.0,121.0,427.3 tank 1580.0,121.0,427.3 melt 1610,150,427"),
            {"t": 201000, "e": "cast", "s": self.MAGE, "sp": 42833, "tgt": STEEL},
            {"t": 202000, "e": "cast", "s": self.MAGE, "sp": 42833, "tgt": STEEL},
            {"t": 211000, "e": "cast", "s": self.MAGE, "sp": 42833, "tgt": STEEL},
            on_rune(205000, math.pi, 1604.0), on_rune(215000, math.pi if turned else 0.0, 1600.0),
        ]
        for start, walks in ((105000, 5), (110000, 4)):
            records[-1:-1] = [move(start + 100 * n, self.MAGE, "reach spell") for n in range(5)]
            records[-1:-1] = [move(start + 2000 + 100 * n, self.MAGE, "iron assembly raid position action")
                              for n in range(walks)]
        return records[:1] + sorted(records[1:], key=lambda rec: rec["t"])

    def test_every_tactic_against_its_aim(self):
        text = printed(ia.show_guide, load(self.records()))
        for line in ("Steelbreaker picked up      pass  [held for good by 4 s] Steelbreaker death knight 2.0 s, "
                     "Brundir paladin never",
                     "tanks not pulled back       FAIL  [no walk back to a boss they hold] 1 s",
                     "[no 5 s of Molgeim's phase with both walks] ranged 5 s, healers 0 s",
                     "hunters on Molgeim's runes  FAIL  [they stand on one] 0 s on a rune, 2 s walking off",
                     "[none elsewhere before Steelbreaker is alone] 1 against 2 ranged actions",
                     "Molgeim's last rune         pass", "take, 27.0 s left, he stood at it 22.0 s, 22.0 s with his "
                     "back to it, 1.6 damage dealers on it, hunters in range to shoot 45%",
                     "burst after Molgeim         pass", "2 in the first 10 s, 1 and 0 in the next two",
                     "deaths                      FAIL", "Fusion Punch 1"):
            self.assertIn(line, text)

    def test_facing_the_rune_fails_it(self):
        text = printed(ia.show_guide, load(self.records(turned=False)))
        self.assertIn("Molgeim's last rune         FAIL", text)
        self.assertIn("he stood at it 22.0 s, 10.0 s with his back to it", text)

    def test_a_refused_rune_is_neither_pass_nor_fail(self):
        records = self.records()
        for rec in records:
            if rec.get("k") == "ironassembly.lastrune":
                rec["txt"] = "death 1600.0,121.0,427.3"
        text = printed(ia.show_guide, load(records))
        self.assertIn("Molgeim's last rune         -   ", text)
        self.assertIn("death, 27.0 s left", text)

    def test_a_rune_taken_with_little_time_left_is_told_apart(self):
        records = self.records()
        for rec in records:
            if rec.get("t") in (189000, 190000):
                rec["t"] -= 18000
        records = records[:1] + sorted(records[1:], key=lambda rec: rec["t"])
        rune = ia.guide_figures(load(records))["rune"]
        self.assertEqual((rune["left"], rune["picked"]), (9000, 14000))
        self.assertIn("  taken with under 15 s left: 1, 9 s of it after Molgeim, he lived 80 s alone",
                      ia.window_text([ia.guide_figures(load(records))]))
        self.assertNotIn("under 15 s", "".join(ia.window_text([ia.guide_figures(load(self.records()))])))

    def test_a_pull_that_never_left_the_first_phase(self):
        records = pull()
        text = printed(ia.show_guide, load([rec for rec in records if rec.get("k") != "ironassembly.alive"]))
        self.assertIn("Steelbreaker picked up      -     [held for good by 4 s] no tank named for him", text)
        self.assertIn("Brundir did not die before Molgeim", text)
        self.assertIn("Steelbreaker was never alone", text)

    def test_a_blast_that_caught_somebody_is_told_from_the_carriers_own(self):
        records = pull()
        records[1:1] = [{"t": 0, "e": "spell", "sp": 61889, "n": "Meltdown"}]
        records[-1:-1] = [{"t": 242700, "e": "death", "g": DRUID, "killer": TANK, "x": 1600.0, "y": 105.0, "z": 427.3,
                           "rewind": [[242700, TANK, 61889, 29250]]}]
        self.assertEqual(ia.death_counts(load(records)), {"Meltdown blast": 1, "Fusion Punch": 1})

    def test_a_window_pools_the_pulls_its_report_lists(self):
        with tempfile.TemporaryDirectory() as folder:
            root = pathlib.Path(folder)
            for name, turned in (("one", True), ("two", False)):
                (root / f"603_{name}.ndjson").write_text(
                    "".join(json.dumps(rec) + "\n" for rec in self.records(turned)), encoding="utf-8")
            report = root / "w1.md"
            report.write_text("| 1 | uld1 (A) | tr-1 | kill | 4:40 | 603_one.ndjson |\n"
                              "| 2 | uld2 (B) | tr-2 | kill | 4:40 | 603_two.ndjson |\n"
                              "| 3 | uld3 (C) | tr-3 | kill | 4:40 | 603_gone.ndjson |\n", encoding="utf-8")
            with mock.patch.object(ia, "ProcessPoolExecutor", ThreadPoolExecutor):
                text = printed(ia.show_window, ["--window", "--traces", folder, str(report)])
        self.assertIn("w1: 2 of 3 pulls read", text)
        self.assertIn("all: 2 kills of 2, median 4:40.000", text)
        self.assertIn("Steelbreaker's death knight holds him from 2.0 s (median of 2), 0 over 4 s, 0 over 9 s", text)
        self.assertIn("ranged back and forth in 2 of 2 pulls, 5.0 s a pull, worst 5", text)
        self.assertIn("last rune: take 2", text)
        self.assertIn("taken: 27 s left, he stood at it 22.0 s, his back to it 73%", text)
        self.assertIn("he lived 80 s alone", text)
        self.assertIn("Brundir dead at 100 s, Molgeim's phase 100 s, Steelbreaker alone 80 s", text)
        self.assertNotIn("C:", text)


class HealsAhead(unittest.TestCase):
    def pull(self, *more: dict) -> Trace:
        records = pull(out="kill")
        records[1:1] = [{"t": 0, "e": "unit", "g": guid, "n": name, "r": "tank", "mhp": 45000}
                        for guid, name in ((TANK, "Bulwark"), (PARTNER, "Rampart"))]
        records[-1:-1] = more
        return load(records)

    def punch(self, t: int, met: float, size: int, tank: int = PARTNER) -> dict:
        return {"t": t, "e": "dmg", "s": STEEL, "d": tank, "sp": 63493, "a": size, "hp": met}

    def test_a_punch_is_told_from_its_ticks_and_a_hurt_tank_from_a_full_one(self):
        trace = self.pull(self.punch(150000, 100.0, 27000), self.punch(151000, 40.0, 9000),
                          self.punch(230000, 95.0, 46000, TANK), {"t": 230010, "e": "death", "g": TANK, "killer": STEEL})
        self.assertEqual([(round(punch["left"]), punch["killed"], punch["full"], punch["alone"])
                          for punch in ia.fusion_punches(trace)],
                         [(40, False, False, False), (0, True, True, True), (0, True, False, True)])

    def test_the_raid_once_he_is_alone(self):
        row = ia.ahead_row(self.pull())
        self.assertEqual((row["start"], row["late"], row["alone mana"]), (10, 1, None))
        row = ia.ahead_row(self.pull(snap(262000, 20.0)))
        self.assertEqual(row["alone mana"], 20.0)

    def test_the_lines_over_a_set_of_pulls(self):
        trace = self.pull(self.punch(150000, 100.0, 27000), {"t": 258000, "e": "note", "g": PRIEST, "k": "ironassembly.spike",
                                                               "txt": f"{PARTNER} with 48071 in 1900 short 2600"})
        text = "\n".join(judged_lines([ia.ahead_row(trace)], ia.AHEAD))
        self.assertIn("Fusion Punches on a tank: 2, 1 killed it, 0 of those from full health too, 1 only because it was "
                      "hurt;", text)
        self.assertIn("health left after one: with others up a median 40%, the lowest tenth 40%; Steelbreaker alone a "
                      "median 0%, the lowest tenth 0%;", text)
        self.assertIn("spike answers: spell 48071 1; the tank a median 3k short", text)

    def test_the_flag_reads_a_window_of_traces(self):
        with mock.patch.object(sys, "argv", ["iron_assembly.py", "--ahead", "--window", "gone.ndjson"]):
            self.assertIn("FUSION PUNCH HEALS over 0 of 1 pulls", printed(ia.main))


class Deaths(unittest.TestCase):
    def test_by_mechanic_and_the_first_one_that_was_not_a_meltdown(self):
        text = printed(ia.show_deaths, load(pull()))
        self.assertIn("Steelbreaker up: 3", text)
        self.assertIn("1  Meltdown", text)
        self.assertIn("1  Fusion Punch", text)
        self.assertIn("1  High Voltage", text)
        self.assertIn("not a Meltdown: Rampart (tank) at 4:20.010, Fusion Punch", text)

    def test_a_spell_the_victim_cast_on_itself_is_named(self):
        trace = load(pull())
        own = {"t": 250000, "g": PRIEST, "killer": PRIEST, "blow": [PRIEST, 6111],
               "rewind": [[249990, PRIEST, 63526, 6111]]}
        self.assertEqual(ia.mechanic(trace, own), "High Voltage")
        fall = {"t": 250000, "g": PRIEST, "killer": PRIEST, "blow": [PRIEST, 30000], "rewind": []}
        self.assertEqual(ia.mechanic(trace, fall), "own blow")


class OtherFights(unittest.TestCase):
    def test_every_section_reads_empty(self):
        trace = Trace(FULL_V14)
        self.assertIn("not an Assembly of Iron pull", printed(ia.show_banner, trace))
        for show in (ia.show_phases, ia.show_empowered, ia.show_punches, ia.show_revived, ia.show_defensives,
                     ia.show_floor, ia.show_runes, ia.show_guide, ia.show_deaths, ia.show_ahead):
            self.assertEqual(len(printed(show, trace).splitlines()), 1)


if __name__ == "__main__":
    unittest.main()

"""Tests for the Professor Putricide reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic 25H pull pins each section, and the shared v14 fixture shows every section reads empty on
a trace that is not Putricide rather than raising.
"""
from __future__ import annotations

import contextlib
import io
import json
import pathlib
import sys
import tempfile
import types
import unittest
from concurrent.futures import ThreadPoolExecutor
from unittest import mock

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import professor_putricide as pp  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"

CREATURE = 1 << 32
PUTRICIDE = CREATURE | 800
OOZE = CREATURE | 801
CLOUD = CREATURE | 802
PUDDLE = CREATURE | 803
ABOMINATION = CREATURE | 900
BULWARK = 7401  # main tank
AEGIS = 7402    # assist tank, the driver
MEND = 7403     # healer
SHIV = 7404     # melee, a Death Knight sharer
ARCANE = 7405   # ranged
ARKOS = 7406    # human ranged

ROSTER = ((BULWARK, "Bulwark", "tank", 0), (AEGIS, "Aegis", "tank", 0), (MEND, "Mend", "heal", 0),
          (SHIV, "Shiv", "melee", 0), (ARCANE, "Arcane", "ranged", 0), (ARKOS, "Arkos", "ranged", 1))


def note(when: int, guid: int, key: str, value: str) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": value}


def aura(when: int, guid: int, spell: int, source: int, removed: int = 0, stacks: int = 1) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": source, "sp": spell, "r": removed, "st": stacks}


def hit(when: int, guid: int, spell: int, source: int, amount: int, absorbed: int = 0, hp: float = 100.0) -> dict:
    return {"t": when, "e": "dmg", "s": source, "d": guid, "sp": spell, "a": amount, "ok": 0, "ab": absorbed,
            "hp": hp}


def snap(when: int, *rows: tuple[int, float, float]) -> dict:
    return {"t": when, "e": "snap", "u": [[guid, x, y, 389.4, 0.0, 100.0, 100.0, 0, 0, 0, 0, 0, 0, 100.0]
                                          for guid, x, y in rows]}


def walk(when: int, guid: int, by: str, ok: int = 1) -> dict:
    return {"t": when, "e": "move", "g": guid, "k": "point", "x": 4356.0, "y": 3211.0, "z": 389.4, "tgt": 0,
            "ok": ok, "r": "" if ok else "wait", "by": by, "pr": "combat"}


def pull(boss: str = "professor-putricide", diff: int = 3) -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1789800000000, "map": 631, "inst": 5, "diff": diff, "boss": boss,
         "bin": 1789799000000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 2, "iccbuffs": 1},
         "roster": [{"g": guid, "n": name, "r": role, "c": "warrior", "h": human}
                    for guid, name, role, human in ROSTER]},
        {"t": 0, "e": "pull", "boss": boss, "src": "bossstate"},
        {"t": 1, "e": "unit", "g": PUTRICIDE, "en": 36678, "n": "Professor Putricide", "lvl": 83, "b": 1},
        {"t": 1, "e": "unit", "g": OOZE, "en": 37697, "n": "Volatile Ooze"},
        {"t": 1, "e": "unit", "g": CLOUD, "en": 37562, "n": "Gas Cloud"},
        {"t": 1, "e": "unit", "g": PUDDLE, "en": 37690, "n": "Growing Ooze Puddle"},
        note(100, BULWARK, "pp.phase", "1"),
        note(110, MEND, "pp.phase", "1"),
        note(90000, MEND, "pp.phase", "2"),
        note(90100, BULWARK, "pp.phase", "2"),
        note(200000, BULWARK, "pp.phase", "3"),
        note(100, ARCANE, "pp.target", "boss"),
        note(30000, ARCANE, "pp.target", "ooze"),
        # The ooze roots Arcane; Mend and Aegis stand on it, Arcane's own note stays none.
        snap(29900, (ARCANE, 4356.0, 3200.0), (MEND, 4356.0, 3208.0), (AEGIS, 4356.0, 3222.0)),
        snap(30500, (ARCANE, 4356.0, 3200.0), (MEND, 4356.0, 3201.0), (AEGIS, 4356.0, 3201.0)),
        aura(30000, ARCANE, 72836, OOZE),
        note(30100, MEND, "pp.stack", str(ARCANE)),
        note(30200, AEGIS, "pp.stack", str(ARCANE)),
        note(30100, ARCANE, "pp.stack", "none"),
        walk(29000, MEND, "icc putricide stand"),
        walk(30100, MEND, "icc putricide stack", ok=0),
        walk(30200, AEGIS, "icc putricide stack"),
        walk(31000, MEND, "icc putricide stack"),
        aura(36000, ARCANE, 72836, OOZE, removed=1),
        hit(36000, ARCANE, 72625, OOZE, 9000, 1000),
        hit(36001, MEND, 72625, OOZE, 8000, hp=35.0),
        hit(36002, AEGIS, 72625, OOZE, 7000),
        hit(20000, MEND, 72513, ABOMINATION, 4000),
        hit(20001, ARCANE, 72513, ABOMINATION, 4000),
        hit(22000, MEND, 72513, ABOMINATION, 4000),
        hit(23000, BULWARK, 0, PUTRICIDE, 6000, 2000),
        {"t": 23500, "e": "heal", "s": MEND, "d": ARCANE, "sp": 48071, "a": 5000, "oh": 1000, "hp": 90.0},
        note(36100, MEND, "pp.stack", "none"),
        # Shiv is bloated, runs its route, thin late in it; Arkos is bloated later and dies to it.
        aura(70000, SHIV, 72455, CLOUD, stacks=10),
        note(70100, SHIV, "pp.kite", "route"),
        note(72000, SHIV, "pp.kite", "hold"),
        note(73000, SHIV, "pp.kite", "route"),
        note(74000, SHIV, "pp.kite", "thin"),
        note(75000, SHIV, "pp.kite", "none"),
        aura(90000, SHIV, 72455, CLOUD, removed=1),
        aura(150000, ARKOS, 72455, CLOUD, stacks=10),
        aura(152000, ARKOS, 72455, CLOUD, stacks=9),
        aura(154000, ARKOS, 72455, CLOUD, stacks=8),
        hit(155000, ARKOS, 70701, CLOUD, 30000),
        hit(155001, SHIV, 70701, CLOUD, 20000),
        hit(155002, MEND, 70701, CLOUD, 19000, 2000),
        {"t": 155000, "e": "death", "g": ARKOS, "killer": CLOUD},
        aura(155000, ARKOS, 72455, CLOUD, removed=1),
        # Aegis drives: drinks, eats a puddle, spits on the cloud, slashes him.
        note(100, 0, "pp.driver", "0"),
        note(2000, 0, "pp.driver", str(AEGIS)),
        note(2000, AEGIS, "pp.abom", "drink"),
        note(6000, AEGIS, "pp.abom", f"eat {PUDDLE}"),
        note(9000, AEGIS, "pp.abom", f"slash {PUTRICIDE}"),
        note(71000, AEGIS, "pp.abom", f"spit {CLOUD}"),
        note(72000, AEGIS, "pp.abom", f"slash {PUTRICIDE}"),
        note(80000, AEGIS, "pp.abom", "exit"),
        {"t": 60000, "e": "cast", "s": CREATURE | 900, "sp": 72457, "tgt": CLOUD},
        {"t": 71500, "e": "cast", "s": CREATURE | 900, "sp": 72457, "tgt": CLOUD},
        note(200100, 0, "pp.driver", "0"),
        # Phase 3: Bulwark holds two, Aegis takes him, Shiv shares one, Bulwark takes him back.
        aura(210000, BULWARK, 72463, PUTRICIDE, stacks=1),
        aura(220000, BULWARK, 72463, PUTRICIDE, stacks=2),
        note(229000, AEGIS, "pp.swap", "take"),
        note(229500, AEGIS, "pp.swap", "none"),
        aura(230000, AEGIS, 72463, PUTRICIDE, stacks=1),
        aura(240000, AEGIS, 72463, PUTRICIDE, stacks=2),
        note(247500, SHIV, "pp.sharehp", "45"),
        note(247600, SHIV, "pp.swap", "share"),
        note(248000, SHIV, "pp.swap", "none"),
        note(257500, SHIV, "pp.sharehp", "20"),
        aura(250000, SHIV, 72463, PUTRICIDE, stacks=1),
        note(250300, BULWARK, "pp.swap", "back"),
        note(250300, SHIV, "pp.brake", "1"),
        note(254000, SHIV, "pp.brake", "0"),
        # Heroic: Arcane carries the plague, steps clear, then walks onto Mend.
        aura(40000, ARCANE, 72856, PUTRICIDE),
        note(40100, ARCANE, "pp.plague", "clear"),
        note(41000, ARCANE, "pp.plague", "hold"),
        note(47000, ARCANE, "pp.receiver", str(MEND)),
        note(48000, ARCANE, "pp.plague", "pass"),
        aura(49000, ARCANE, 72856, PUTRICIDE, removed=1),
        note(49100, ARCANE, "pp.plague", "none"),
        note(49000, ARCANE, "pp.receiver", "0"),
        aura(49000, MEND, 72856, PUTRICIDE),
        aura(60000, MEND, 72856, PUTRICIDE, removed=1),
        # Bulwark catches it holding him, so Arcane walks onto Bulwark.
        aura(100000, BULWARK, 72856, PUTRICIDE),
        note(100100, BULWARK, "pp.plague", "hold"),
        note(108000, ARCANE, "pp.plague", "receive"),
        note(109000, ARCANE, "pp.plague", "none"),
        aura(109000, BULWARK, 72856, PUTRICIDE, removed=1),
        # Dodges: goo on Arcane, gas under Shiv, a carrier near Mend, and holds that don't count.
        note(95000, ARCANE, "pp.dodge", "goo move 8"),
        note(95100, ARCANE, "pp.dodge", "hold"),
        note(120000, SHIV, "pp.dodge", "gas move 4"),
        note(121000, SHIV, "pp.dodge", "gas tight 3"),
        note(44000, MEND, "pp.dodge", "carrier none"),
        # The raid holds the wall, then he goes to the hold point; the bots take their stands.
        note(100, 0, "pp.spot", "36"),
        note(11000, 0, "pp.spot", "35"),
        note(11000, 0, "pp.hold", "4394.7,3224.2"),
        note(130000, 0, "pp.spot", "4"),
        note(100, ARCANE, "pp.stand", "wall"),
        note(11000, ARCANE, "pp.stand", "place"),
        note(121000, ARCANE, "pp.stand", "none"),
        note(100, MEND, "pp.stand", "wall"),
        note(10100, MEND, "pp.stand", "none"),
        {"t": 26000, "e": "cheat", "g": BULWARK, "k": "pp.heroicbuff", "n": 4, "tgt": ARKOS},
        {"t": 27000, "e": "cheat", "g": MEND, "k": "rf.spitefulfury", "n": 2},
        {"t": 260000, "e": "end", "out": "kill"},
    ]


def load(records: list[dict]) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / f"631_5_{records[0]['boss']}_1789800000.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def printed(show, *args) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
        show(*args)
    return out.getvalue()


class Phases(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(pp.show_phases, load(pull())), (
            "PHASES\n"
            "  pp.phase, each step from the first bot to note it\n"
            "\n"
            "         from       held  phase\n"
            "     0:00.100   1:29.900  1\n"
            "     1:30.000   1:50.000  2\n"
            "     3:20.000   1:00.000  3\n"))


class Adds(unittest.TestCase):
    def test_windows_carry_peak_stacks_and_deaths(self):
        rows = pp.aura_windows(load(pull()), pp.GASEOUS_BLOAT)
        self.assertEqual([(row["victim"], row["start"], row["stop"], row["stacks"], row["died"]) for row in rows],
                         [(SHIV, 70000, 90000, 10, False), (ARKOS, 150000, 155000, 10, True)])

    def test_stackers_count_only_the_victim(self):
        self.assertEqual(pp.stackers(load(pull()), ARCANE, 30000, 36000), {MEND, AEGIS})

    def test_section(self):
        self.assertEqual(printed(pp.show_adds, load(pull())), (
            "ADDS\n"
            "  1 Volatile Ooze victim(s); stack counts the bots that noted standing on each\n"
            "     0:30.000   0:06.000  Arcane  stack 2\n"
            "\n"
            "  2 Gaseous Bloat(s); legs counts the pp.kite branch switches inside each\n"
            "     1:10.000   0:20.000  Shiv  hold 1, route 2, thin 1, none 1\n"
            "     2:30.000   0:05.000  Arkos human  died  -\n"))


class Abomination(unittest.TestCase):
    def test_duties_drop_the_unit(self):
        self.assertEqual(pp.duty_counts(load(pull())), {"drink": 1, "eat": 1, "exit": 1, "slash": 2, "spit": 1})

    def test_section(self):
        self.assertEqual(printed(pp.show_abom, load(pull())), (
            "ABOMINATION\n"
            "  driver: none@0:00.100, Aegis@0:02.000, none@3:20.100\n"
            "  duty switches: drink 1, eat 1, exit 1, slash 2, spit 1\n"
            "  2 Regurgitated Ooze cast(s), each with the chase its cloud was on; cancelled marks an exit\n"
            "  before the missile (20 yd/s) landed, since dismissing the abomination cancels it\n"
            "     1:00.000  Gas Cloud  no victim\n"
            "     1:11.500  Gas Cloud  chasing Shiv at 10 stacks\n"))

    def test_bloat_at_follows_the_stacks_and_removal(self):
        trace = load(pull())
        self.assertEqual(pp.bloat_at(trace, CLOUD, 154999), (ARKOS, 8))
        self.assertIsNone(pp.bloat_at(trace, CLOUD, 155000))

    def test_puddle_damage_splits_the_meal_from_the_rest(self):
        self.assertIn("  Slime Puddle on it: 9.0k from the puddle it was eating, 0.0k from another reaching past every "
                      "spot it could eat that one from, 2.0k from other puddles or while not eating\n",
                      printed(pp.show_abom, load(puddled())))

    def test_eats_over_96_energy_overflow(self):
        records = with_energy(with_energy(puddled() + [snap(6500), snap(9500)], 6500, 98.0), 9500, 50.0)
        records += [cast(7000, ABOMINATION, 72527), cast(10000, ABOMINATION, 70360)]
        self.assertIn("  2 Eat Ooze cast(s), 1 at over 96 energy, its gain overflowing\n",
                      printed(pp.show_abom, load(records)))


def puddled() -> list[dict]:
    return pull() + [
        {"t": 1, "e": "unit", "g": ABOMINATION, "en": 38285, "n": "Mutated Abomination"},
        hit(7000, ABOMINATION, 72869, PUDDLE, 4000),
        hit(8000, ABOMINATION, 72869, PUDDLE, 5000),
        hit(10000, ABOMINATION, 72869, PUDDLE, 2000),
    ]


def chased() -> list[dict]:
    return pull() + [
        {"t": 1, "e": "unit", "g": ABOMINATION, "en": 38285, "n": "Mutated Abomination"},
        snap(149000, (ARKOS, 4356.0, 3230.0), (CLOUD, 4356.0, 3206.0)),
        snap(154900, (ARKOS, 4356.0, 3220.0), (CLOUD, 4356.0, 3210.5)),
    ]


def with_energy(records: list[dict], when: int, energy: float) -> list[dict]:
    for rec in records:
        if rec.get("e") == "snap" and rec["t"] == when:
            rec["u"].append([ABOMINATION, 4356.0, 3190.0, 389.4, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 3, energy])
    return records


class Chases(unittest.TestCase):
    def test_rows_read_the_gap_slow_energy_and_end(self):
        rows = pp.chase_rows(load(with_energy(chased(), 149000, 48.0)))
        self.assertEqual([(row["kiter"], row["end"], row["stacks"], row["spit"], row["energy"], row["killed"])
                          for row in rows],
                         [(SHIV, "ran out", 10, -10000, None, 0), (ARKOS, "caught", 8, None, 48.0, 1)])
        self.assertEqual((rows[0]["gap"], rows[1]["gap"], rows[1]["reach"]), (None, 24.0, 9.5))

    def test_kite_walks_heading_back_count_as_turns(self):
        legs = [(150100, 4360.0, 1), (150300, 4350.0, 1), (150500, 4351.0, 0), (150700, 4362.0, 1),
                (150900, 4366.0, 1)]
        records = chased() + [{"t": when, "e": "move", "g": ARKOS, "k": "point", "x": x, "y": 3230.0, "z": 389.4,
                               "tgt": 0, "ok": ok, "r": "" if ok else "wait", "by": "icc putricide kite",
                               "pr": "forced"} for when, x, ok in legs]
        rows = pp.chase_rows(load(with_energy(records, 149000, 48.0)))
        self.assertEqual([row["turns"] for row in rows], [0, 2])
        self.assertIn("1 died, turned back 2\n", printed(pp.show_chases, load(records)))

    def test_unslowed_legs_after_the_spit_box_a_slowed_kite(self):
        records = [rec for rec in chased() if rec.get("k") != "pp.kite"]
        records += [note(71000, SHIV, "pp.kite", "thin"), note(75000, SHIV, "pp.kite", "thin"),
                    note(76000, SHIV, "pp.kite", "hold"), note(87000, SHIV, "pp.kite", "none"),
                    note(151000, ARKOS, "pp.kite", "thin")]
        self.assertEqual([row["boxed"] for row in pp.chase_rows(load(records))], [1, 0])
        shown = printed(pp.show_chases, load(records))
        self.assertIn("ran out after 20.0 s, boxed 1\n", shown)
        self.assertIn("  slowed chases boxed in above 2 stacks (an unslowed leg 2+ s after the spit): 1 of 1, "
                      "caught 0\n", shown)

    def test_a_spit_too_early_to_cover_the_bloat_boxes_nothing(self):
        records = [rec for rec in chased() if not (rec.get("e") == "cast" and rec["t"] == 71500)]
        self.assertEqual([(row["spit"], row["boxed"]) for row in pp.chase_rows(load(records))],
                         [(-10000, 0), (None, 0)])

    def test_a_bloat_dropped_early_is_not_a_catch(self):
        records = [rec for rec in chased() if not (rec.get("e") == "dmg" and rec.get("sp") == 70701)]
        records = [rec for rec in records if rec.get("e") != "death"]
        self.assertEqual([row["end"] for row in pp.chase_rows(load(records))], ["ran out", "dropped"])

    def test_a_revived_kiter_dying_in_its_bloat_is_not_a_drop(self):
        records = [rec for rec in chased() if not (rec.get("e") == "dmg" and rec.get("sp") == 70701)]
        records.insert(2, {"t": 100000, "e": "death", "g": ARKOS, "killer": OOZE})
        self.assertEqual([row["end"] for row in pp.chase_rows(load(records))], ["ran out", "died"])

    def test_heals_first_and_ice_block_mark_the_chase(self):
        records = chased() + [note(151000, MEND, "pp.healfirst", str(ARKOS)), note(80000, MEND, "pp.healfirst", "0"),
                              aura(153000, ARKOS, 45438, ARKOS)]
        rows = pp.chase_rows(load(records))
        self.assertEqual([(row["first"], row["iceblock"]) for row in rows], [(False, False), (True, True)])
        self.assertIn("1 died, healed first, ice block\n", printed(pp.show_chases, load(records)))

    def test_heal_reach_is_the_share_of_snapshots_with_healers_near(self):
        records = chased() + [snap(75000, (SHIV, 4356.0, 3230.0), (MEND, 4356.0, 3200.0)),
                              snap(80000, (SHIV, 4356.0, 3230.0), (MEND, 4356.0, 3180.0))]
        self.assertEqual([row["heal"] for row in pp.chase_rows(load(records))], [0.5, None])
        shown = printed(pp.show_chases, load(records))
        self.assertIn("ran out after 20.0 s, 50% in reach, boxed 2\n", shown)
        self.assertIn("  slowed chases with 2 healers in reach: median 50% of 1\n", shown)

    def test_section(self):
        self.assertEqual(printed(pp.show_chases, load(with_energy(chased(), 149000, 48.0))), (
            "CHASES\n"
            "  each Gaseous Bloat: the gap to its cloud as it landed, the first spit on that cloud from 20 s before\n"
            "  to the end, the abomination's energy as it landed, how it ended; whether a healer put the kiter\n"
            "  first, the share of it with 2 healers in heal reach and whether the kiter took Ice Block\n"
            "\n"
            "     1:10.000  Shiv                  -  spit -10.0 s  abom   -  ran out after 20.0 s, boxed 2\n"
            "     2:30.000  Arkos human     24.0 yd  unslowed      abom  48  "
            "caught at 8 stacks after 5.0 s, 9.5 yd off, 1 died\n"
            "\n"
            "  caught: 1 of 1 unslowed, 0 of 1 slowed; gap at the catch median 9.5 yd\n"
            "  slowed chases boxed in above 2 stacks (an unslowed leg 2+ s after the spit): 1 of 1, caught 0\n"))


SECOND_ABOMINATION = CREATURE | 901


def ridden(spits: bool = True) -> list[dict]:
    records = chased() + [{"t": 1, "e": "unit", "g": SECOND_ABOMINATION, "en": 38285, "n": "Mutated Abomination"}]
    for when, guid, energy in ((-5000, ABOMINATION, 0.0), (10000, ABOMINATION, 0.0), (50000, ABOMINATION, 92.0),
                               (79800, ABOMINATION, 47.0), (150000, SECOND_ABOMINATION, 12.0),
                               (205000, SECOND_ABOMINATION, 30.0)):
        records.append({"t": when, "e": "snap",
                        "u": [[guid, 4356.0, 3190.0, 389.4, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 3, energy]]})
    return records if spits else [rec for rec in records if rec.get("e") != "cast"]


class Rides(unittest.TestCase):
    def test_rows_read_energy_end_and_slow(self):
        rows = pp.ride_rows(load(ridden()))
        self.assertEqual([(row["start"], row["stop"], row["peak"], row["last"], row["end"], row["slowed"])
                          for row in rows],
                         [(10000, 79800, 92.0, 47.0, "exit", True), (150000, 205000, 30.0, 30.0, "phase 3", False)])

    def test_an_exit_with_no_cloud_spat_holds_a_spit(self):
        self.assertEqual(printed(pp.show_abom, load(ridden(spits=False))), (
            "ABOMINATION\n"
            "  driver: none@0:00.100, Aegis@0:02.000, none@3:20.100\n"
            "  duty switches: drink 1, eat 1, exit 1, slash 2, spit 1\n"
            "  2 ride(s): first and last snapshot, peak and last energy, how it ended; holding a spit\n"
            "  marks an exit with 45+ energy and no cloud spat in its last 20 s, and a tank dying up to\n"
            "  2 s before an exit is named, with its rise when it stood up within 5 s\n"
            "     0:10.000   1:19.800  peak  92  last  47  exit, holding a spit\n"
            "     2:30.000   3:25.000  peak  30  last  30  phase 3\n"
            "  no Regurgitated Ooze cast\n"))

    def test_the_driver_names_a_cast_it_held_from_the_pull(self):
        def held(when: int, spell: int) -> dict:
            return {"t": when, "e": "snap", "u": [[AEGIS, 4356.0, 3190.0, 389.4, 0.0, 100.0, 100.0, 0, 0, 0, spell, 0,
                                                   1, 100.0]]}

        records = ridden(spits=False) + [{"t": 1, "e": "spell", "sp": 58887, "n": "Ritual of Souls"},
                                         held(500, 58887), held(1500, 58887), held(2500, 0),
                                         walk(3000, AEGIS, "icc putricide abomination")]
        trace = load(sorted(records, key=lambda rec: rec.get("t", float("-inf"))))
        self.assertIn("  Aegis: first drink walk at 0:03.000, casting Ritual of Souls 58887 from the pull to "
                      "0:01.500\n", printed(pp.show_abom, trace))
        free = [rec for rec in records if rec.get("e") != "snap" or rec["t"] not in (500, 1500)]
        trace = load(sorted(free, key=lambda rec: rec.get("t", float("-inf"))))
        self.assertIn("  Aegis: first drink walk at 0:03.000\n", printed(pp.show_abom, trace))

    def test_an_exit_names_the_tank_death_and_its_rise(self):
        def tank(when: int, health: float) -> dict:
            return {"t": when, "e": "snap", "u": [[BULWARK, 4356.0, 3200.0, 389.4, 0.0, health, 100.0, 0, 0, 0, 0, 0,
                                                   1, 100.0]]}

        records = ridden() + [tank(79000, 30.0), {"t": 79500, "e": "death", "g": BULWARK, "killer": PUTRICIDE},
                              tank(79600, 0.0), tank(79900, 20.0)]
        trace = load(sorted(records, key=lambda rec: rec.get("t", float("-inf"))))
        self.assertEqual([row.get("after") for row in pp.ride_rows(trace)], [(BULWARK, 400), None])
        self.assertIn("     0:10.000   1:19.800  peak  92  last  47  exit, at Bulwark's death, back in 0.4 s\n",
                      printed(pp.show_abom, trace))
        stayed = [rec for rec in records if not (rec.get("e") == "snap" and rec["t"] == 79900)]
        trace = load(sorted(stayed, key=lambda rec: rec.get("t", float("-inf"))))
        self.assertEqual(pp.ride_rows(trace)[0]["after"], (BULWARK, None))

    def test_an_exit_before_the_missile_lands_cancels_the_spit(self):
        records = ridden() + [
            {"t": 79400, "e": "snap", "u": [[ABOMINATION, 4356.0, 3190.0, 389.4, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 3, 92.0],
                                            [CLOUD, 4356.0, 3220.0, 389.4, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 100.0]]},
            {"t": 79500, "e": "cast", "s": ABOMINATION, "sp": 72457, "tgt": CLOUD},
        ]
        trace = load(sorted(records, key=lambda rec: rec.get("t", float("-inf"))))
        self.assertEqual(pp.cancelled_spits(trace), {79500: 500})
        self.assertIn("     1:19.500  Gas Cloud  chasing Shiv at 10 stacks, cancelled by the exit 0.5 s later\n",
                      printed(pp.show_abom, trace))


def transition() -> list[dict]:
    def abom(when: int, energy: float) -> dict:
        return {"t": when, "e": "snap", "u": [[ABOMINATION, 4356.0, 3190.0, 389.4, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 3,
                                               energy]]}
    records = ridden() + [
        {"t": 1, "e": "spell", "sp": 70701, "n": "Expunged Gas"},
        {"t": 60000, "e": "snap", "u": [[PUTRICIDE, 4356.0, 3201.0, 389.4, 0.0, 84.0, 0.0, BULWARK, 0, 0, 0, 0, 0,
                                         0.0]]},
        {"t": 50000, "e": "cast", "s": ABOMINATION, "sp": 72457, "tgt": OOZE},
        abom(95000, 50.0),
        note(95000, AEGIS, "pp.abom", "exit"),
        aura(100000, ARCANE, 72455, CLOUD, stacks=10),
        aura(108000, ARCANE, 72455, CLOUD, removed=1),
        hit(108000, ARCANE, 70701, CLOUD, 50000),
        {"t": 108000, "e": "death", "g": ARCANE, "killer": CLOUD, "rewind": [[108000, CLOUD, 70701, 50000]]},
        hit(120000, BULWARK, 0, PUTRICIDE, 6000),
    ]
    return sorted(records, key=lambda rec: rec.get("t", float("-inf")))


class Transition(unittest.TestCase):
    def test_row_reads_the_marks_ride_and_window(self):
        row = pp.transition_row(load(transition()))
        self.assertEqual((row["hold"], row["second"], row["resumed"], row["held"], row["ride"]["stop"], row["energy"],
                          row["ooze_spits"], [chase["end"] for chase in row["chases"]], dict(row["deaths"])),
                         (60000, 90000, 120000, True, 95000, 47.0, 1, ["caught"], {"Expunged Gas 70701": 1}))

    def test_section(self):
        self.assertEqual(printed(pp.show_transition, load(transition())), (
            "TRANSITION\n"
            "  his 80% transition: the ride from his 85% to his resuming, the chases and deaths of its first 50 s\n"
            "\n"
            "    85% at 1:00.000, 80% at 1:30.000, resumed 2:00.000 (30.0 s)\n"
            "    ride: mounted at 85%, energy 47 at 80%, ended 1:35.000 (exit)\n"
            "    ooze spits before 80%: 1\n"
            "    chases: unslowed 1 (caught 1, 1 died), slowed 0 (caught 0, 0 died)\n"
            "    deaths: 1: Expunged Gas 70701 1\n"
            "    no cloud born in the 15 s after 80%\n"))

    def test_a_swing_inside_the_first_10_s_is_not_the_resume(self):
        records = [rec for rec in transition() if not (rec.get("e") == "dmg" and rec["t"] == 120000)]
        records.append(hit(95000, BULWARK, 0, PUTRICIDE, 6000))
        self.assertIn("not resumed by the pull's end", printed(pp.show_transition, load(records)))

    def test_no_phase_two(self):
        records = [rec for rec in pull() if not (rec.get("k") == "pp.phase" and rec["txt"] != "1")]
        self.assertIn("he never reached 80%", printed(pp.show_transition, load(records)))

    def test_cloud_reads_its_life_spits_variables_and_kite(self):
        cloud = pp.transition_cloud(load(cloudy()), 90000, 120000)
        self.assertEqual((cloud["born"], cloud["gone"], cloud["at_resume"], cloud["spits"], dict(cloud["all_spits"]),
                          cloud["near"], cloud["variable"], cloud["health"], dict(cloud["dealt"])),
                         (92000, 112000, None, [93000], {"cloud": 1}, 1, 1, 1000000.0,
                          {"gas": 150000, "ooze": 20000, "none": 50000}))
        self.assertEqual([(chase["kiter"], round(offset)) for chase, offset in cloud["chases"]], [(ARCANE, 57)])

    def test_cloud_section(self):
        shown = printed(pp.show_transition, load(cloudy()))
        self.assertIn(
            "\n    its cloud, born +2.0 s: lived 20 s; spits on it +3.0 s\n"
            "      spits in the 52 s after 80%: 1 (cloud 1)\n"
            "      Gas Variable bots within 30 yd until he resumed: median 1 of 1 living\n"
            "      its health lost 1.00M, dealt by players with Gas Variable 15%, Ooze Variable 2%, neither 5%\n"
            "      bloat +10.0 s on Arcane: spit -7.0 s, caught at 10 stacks after 8.0 s, 40.0 yd off, 1 died, kiter a "
            "median 57 yd off the stack's middle\n", shown)

    def test_cloud_despawned_at_a_wipe_shows_its_health_left(self):
        records = [rec for rec in cloudy() if not (rec["e"] == "snap" and rec["t"] in (112000, 149000, 154900))]
        records.append(snap(112000, (CLOUD, 4340.0, 3211.0)))
        records[-1]["u"][0][pp.HEALTH] = 40.0
        shown = printed(pp.show_transition, load(sorted(records, key=lambda rec: rec.get("t", float("-inf")))))
        self.assertIn("its cloud, born +2.0 s: gone at 40% after 58 s, 40% as he resumed;", shown)
        self.assertIn("its health lost 0.60M,", shown)

    def test_no_cloud_after_80(self):
        self.assertIn("    no cloud born in the 15 s after 80%\n", printed(pp.show_transition, load(transition())))


def unit_row(guid: int, x: float, y: float, health: float = 100.0, target: int = 0, dealt: int = 0) -> list:
    return [guid, x, y, 389.4, 0.0, health, 100.0, target, 0, 0, 0, dealt, 0, 100.0]


def cloudy() -> list[dict]:
    def stamp(when: int, cloud: float, shiv: tuple[float, int], mend: int, arcane: int, *extra: list) -> dict:
        return {"t": when, "e": "snap", "u": [unit_row(CLOUD, 4340.0, 3211.0, cloud),
                                             unit_row(SHIV, shiv[0], 3211.0, target=CLOUD, dealt=shiv[1]),
                                             unit_row(MEND, 4356.0, 3201.0, target=CLOUD, dealt=mend),
                                             unit_row(ARCANE, 4300.0, 3211.0, target=CLOUD, dealt=arcane), *extra]}
    base = transition()
    ride = next(rec for rec in base if rec["e"] == "snap" and rec["t"] == 95000)
    records = [rec for rec in base if rec is not ride] + [
        {"t": 1, "e": "unit", "g": CLOUD, "en": 37562, "n": "Gas Cloud", "mhp": 1000000},
        aura(90000, SHIV, 74119, PUTRICIDE), aura(90000, MEND, 74118, PUTRICIDE),
        aura(104000, SHIV, 74119, PUTRICIDE, removed=1), aura(104000, MEND, 74118, PUTRICIDE, removed=1),
        stamp(92000, 100.0, (4345.0, 0), 0, 0),
        stamp(95000, 95.0, (4345.0, 50000), 0, 0, *ride["u"]),
        stamp(96000, 90.0, (4345.0, 100000), 20000, 0),
        stamp(104000, 80.0, (4380.0, 150000), 20000, 0),
        stamp(112000, 0.0, (4380.0, 150000), 20000, 50000),
        {"t": 93000, "e": "cast", "s": ABOMINATION, "sp": 72457, "tgt": CLOUD},
    ]
    return sorted(records, key=lambda rec: rec.get("t", float("-inf")))


def saved() -> list[dict]:
    first, second, third, fourth = PUDDLE, CREATURE | 804, CREATURE | 805, CREATURE | 806
    spots = {first: (4340.0, 3200.0), second: (4370.0, 3200.0), third: (4340.0, 3230.0), fourth: (4370.0, 3230.0)}

    def seen(when: int, abom: int, *puddles: int) -> dict:
        rec = snap(when, (ABOMINATION, *spots[abom]), *((guid, *spots[guid]) for guid in puddles))
        rec["u"][0][12] = pp.ENERGY
        return rec
    records = [rec for rec in pull() if rec["e"] != "snap"] + [
        {"t": 1, "e": "unit", "g": ABOMINATION, "en": 38285, "n": "Mutated Abomination"},
        {"t": 1, "e": "unit", "g": second, "en": 37690, "n": "Growing Ooze Puddle"},
        {"t": 1, "e": "unit", "g": third, "en": 37690, "n": "Growing Ooze Puddle"},
        {"t": 1, "e": "unit", "g": fourth, "en": 37690, "n": "Growing Ooze Puddle"},
        seen(10000, first, first), seen(12000, second, first, second), seen(20000, second, second),
        seen(50000, third, second, third), seen(52000, fourth, second, third, fourth), seen(60000, fourth, fourth),
        seen(94000, fourth, fourth), seen(100000, fourth),
        note(100, 0, "pp.reserve", "0"), note(10000, 0, "pp.reserve", str(first)),
        note(12000, 0, "pp.reserve", str(second)), note(50000, 0, "pp.reserve", str(third)),
        note(52000, 0, "pp.reserve", str(fourth)), note(100000, 0, "pp.reserve", "0"),
        *(cast(when, ABOMINATION, 72527) for when in (14000, 15000, 54000, 95000, 96000)),
        hit(110000, BULWARK, 0, PUTRICIDE, 6000),
    ]
    return sorted(records, key=lambda rec: rec.get("t", float("-inf")))


class Saved(unittest.TestCase):
    def test_marks_skip_the_zeros(self):
        self.assertEqual(pp.reserve_marks(load(saved())),
                         [(PUDDLE, 10000, 12000), (CREATURE | 804, 12000, 50000), (CREATURE | 805, 50000, 52000),
                          (CREATURE | 806, 52000, 100000)])

    def test_the_one_at_80(self):
        self.assertEqual(pp.saved_at_80(load(saved()), 90000),
                         {"guid": CREATURE | 806, "stacks": 29, "gone": 100000, "eats": [95000, 96000]})
        self.assertIsNone(pp.saved_at_80(load(pull()), 90000))

    def test_the_first_pairs_saved_slime_has_to_live_to_35(self):
        self.assertEqual(pp.guide_wall_slime(load(saved())),
                         ("FAIL", "one 43 yd off W saved, gone at 1:00.000; a median 11 yd, at most 16"))

        def lived(until: int) -> list[dict]:
            keep = [rec for rec in saved() if rec["e"] != "snap" and rec.get("k") != "pp.reserve"]
            rows = [snap(when, *([(PUDDLE, 4399.0, 3230.5)] if when <= until else [(MEND, 4356.0, 3211.0)]))
                    for when in (11000, 100000, 199000, 205000)]
            return sorted(keep + rows + [note(11000, 0, "pp.reserve", str(PUDDLE))],
                          key=lambda rec: rec.get("t", float("-inf")))
        self.assertEqual(pp.guide_wall_slime(load(lived(199000))),
                         ("pass", "one 1 yd off W saved, alive to 35% and gone 5 s later; a median 28 yd, at most 28"))
        self.assertEqual(pp.guide_wall_slime(load(lived(100000)))[0], "FAIL")
        normal = [{**rec, "diff": 1} if rec["e"] == "hdr" else rec for rec in lived(100000)]
        self.assertEqual(pp.guide_wall_slime(load(normal))[0], "FAIL")
        gated = sorted(normal + [note(100000, 0, "pp.gate", "1")], key=lambda rec: rec.get("t", float("-inf")))
        self.assertEqual(pp.guide_wall_slime(load(gated)),
                         ("pass", "one 1 yd off W saved, alive to the 37% gate and gone 99 s later; "
                                  "a median 6 yd, at most 6"))
        unsaved = [rec for rec in lived(199000) if rec.get("k") != "pp.reserve"]
        self.assertEqual(pp.guide_wall_slime(load(unsaved)),
                         ("FAIL", "none of the first pair saved, nothing saved all pull"))
        self.assertEqual(pp.guide_wall_slime(load(pull())), ("n/a", "no slime landed"))

    def test_saved_marks_drop_a_pairs_first(self):
        self.assertEqual([guid for guid, _, _ in pp.saved_marks(load(saved()))], [CREATURE | 804, CREATURE | 806])

    def test_pairs_eaten_leaves_the_saved_puddle_out(self):
        self.assertEqual(pp.guide_pairs_eaten(load(saved())),
                         ("pass", "1 of 1 puddle(s) of 1 ridden pair(s) gone before the next pair landed"))
        records = [rec for rec in saved() if rec.get("k") != "pp.reserve"]
        self.assertEqual(pp.guide_pairs_eaten(load(records))[0], "FAIL")

    def test_transition_shows_the_saved_puddle(self):
        self.assertIn("    saved puddle: 29 stacks at 80%, eats before he resumed +5.0 s, +6.0 s, gone +10.0 s\n",
                      printed(pp.show_transition, load(saved())))


class Bursts(unittest.TestCase):
    def test_rows_group_hits_and_name_the_victim(self):
        rows = pp.burst_rows(load(pull()))
        self.assertEqual([(row["when"], len(row["hit"]), row["killed"], row["low"], row["high"], row["on"])
                          for row in rows],
                         [(36000, 3, set(), 7000, 10000, (ARCANE, 0)),
                          (155000, 3, {ARKOS}, 20000, 30000, (ARKOS, 8))])

    def test_section(self):
        self.assertEqual(printed(pp.show_bursts, load(pull())), (
            "BURSTS\n"
            "  each Ooze Eruption (shared within 10 yd of the ooze) and Expunged Gas (the whole raid)\n"
            "\n"
            "     0:36.000  Ooze Eruption   3 hit   0 died  7.0k-10.0k  on Arcane\n"
            "     2:35.000  Expunged Gas    3 hit   1 died  20.0k-30.0k  caught Arkos at 8 stacks\n"))


class Walks(unittest.TestCase):
    def test_refusals_name_the_walk_holding_the_bot(self):
        self.assertEqual(pp.refused_walks(load(pull())),
                         [(30100, MEND, "icc putricide stack", "icc putricide stand")])

    def test_section(self):
        self.assertEqual(printed(pp.show_walks, load(pull())), (
            "WALKS\n"
            "  encounter walks refused behind another booking, by the walk holding the bot\n"
            "    stack            1  stand 1\n"
            "\n"
            "  stack walks per ooze victim: bots that started one, and how many were first refused\n"
            "     0:30.000  Arcane  2 walking, 1 held up\n"))


class Plague(unittest.TestCase):
    def test_peaks(self):
        self.assertEqual(pp.plague_peaks(load(pull())), {BULWARK: 2, AEGIS: 2, SHIV: 1})

    def test_swaps_skip_none(self):
        self.assertEqual(pp.swap_rows(load(pull())),
                         [(229000, AEGIS, "take"), (247600, SHIV, "share"), (250300, BULWARK, "back")])

    def test_share_model_spans_lowest_to_highest(self):
        self.assertEqual(pp.share_health(load(pull())), {SHIV: (20, 45)})

    def test_receivers_only_their_walks(self):
        self.assertEqual(pp.receive_rows(load(pull())), [(108000, ARCANE)])

    def test_section(self):
        self.assertEqual(printed(pp.show_plague, load(pull())), (
            "PLAGUE\n"
            "  Mutated Plague peak stacks: Aegis 2, Bulwark 2, Shiv 1\n"
            "  3 swap election(s)\n"
            "     3:49.000  Aegis           take\n"
            "     4:07.600  Shiv            share\n"
            "     4:10.300  Bulwark         back\n"
            "  share health model: Shiv 20-45% (passed over)\n"
            "  braked: Shiv\n"
            "\n"
            "  3 Unbound Plague carrier(s)\n"
            "     0:40.000   0:09.000  Arcane  hold 1, clear 1, pass 1\n"
            "     0:49.000   0:11.000  Mend  -\n"
            "     1:40.000   0:09.000  Bulwark  hold 1\n"
            "  receivers walking in: Arcane@1:48.000\n"))

    def test_normal_mode_has_no_unbound_plague(self):
        self.assertIn("normal mode: no Unbound Plague", printed(pp.show_plague, load(pull(diff=1))))


class Dodges(unittest.TestCase):
    def test_counts_drop_yards_and_holds(self):
        self.assertEqual(pp.dodge_counts(load(pull())),
                         {"goo move": 1, "gas move": 1, "gas tight": 1, "carrier none": 1})

    def test_section(self):
        self.assertIn("  by bot: Shiv 2, Mend 1, Arcane 1\n", printed(pp.show_dodges, load(pull())))


class Spots(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(pp.show_spots, load(pull())), (
            "SPOTS\n"
            "  boss spot: wall@0:00.100, hold@0:11.000, 4@2:10.000\n"
            "  hold point (1): (4394.7,3224.2)@0:11.000\n"
            "\n"
            "  pp.stand by role, the share of the held time each stand took\n"
            "    heal        10 s  wall 100%\n"
            "    ranged     121 s  place 90%, wall 9%\n"))

    def test_older_traces_name_no_stand(self):
        records = [rec for rec in pull() if rec.get("k") not in ("pp.stand", "pp.hold")]
        self.assertIn("  hold point (0): never written\n  pp.stand never written\n",
                      printed(pp.show_spots, load(records)))


def paced(*steps: tuple[int, float, str]) -> list[dict]:
    records = [rec for rec in pull() if rec["e"] not in ("snap", "move")]
    records += [snap(when, (SHIV, 4356.0, 3230.0), (PUDDLE, 4364.0, 3230.0)) for when in (10000, 14000)]
    records += [{**walk(when, SHIV, by), "x": x, "y": 3230.0} for when, x, by in steps]
    return sorted(records, key=lambda rec: rec.get("t", float("-inf")))


class Steps(unittest.TestCase):
    STREAK = ((10100, 4360.0, "reach melee"), (10600, 4350.0, "icc putricide dodge"),
              (11200, 4360.0, "reach melee"), (11800, 4350.0, "icc putricide dodge"))

    def test_a_streak_of_turns_beside_a_slime(self):
        row = pp.step_rows(load(paced(*self.STREAK)))
        self.assertEqual(row, {"flips": {("melee", "icc putricide dodge", "reach melee"): 3},
                               "runs": [(SHIV, 10600, 11800, 3)]})

    def test_a_walk_on_or_after_3_s_or_far_from_the_slime_is_no_turn(self):
        self.assertFalse(pp.step_rows(load(paced((10100, 4360.0, "a"), (10600, 4366.0, "b"))))["flips"])
        self.assertFalse(pp.step_rows(load(paced((10100, 4360.0, "a"), (13500, 4350.0, "b"))))["flips"])
        far = [rec if rec["e"] != "snap" else snap(rec["t"], (SHIV, 4356.0, 3230.0), (PUDDLE, 4370.0, 3230.0))
               for rec in paced(*self.STREAK)]
        self.assertFalse(pp.step_rows(load(far))["flips"])

    def test_a_kiter_is_left_out(self):
        chased_off = paced(*((when + 60000, x, by) for when, x, by in self.STREAK))
        chased_off += [snap(70050, (SHIV, 4356.0, 3230.0), (PUDDLE, 4364.0, 3230.0))]
        self.assertFalse(pp.step_rows(load(chased_off))["flips"])

    def test_section(self):
        self.assertEqual(printed(pp.show_steps, load(paced(*self.STREAK))), (
            "STEPS\n"
            "  accepted walks turned back within 3 s and 6 yd of a slime, kiters aside: 3\n"
            "       3  melee   dodge / reach melee\n"
            "\n"
            "  streaks of 3+: 1, 1 bot-seconds\n"
            "     0:10.600  Shiv           3 in 1.2 s\n"
            "\n"
            "  slimes waded in one go with no dry way round: 0 by 0 bot(s); places left as the slimes closed round "
            "them: 0\n"))

    def test_section_counts_wades_and_closing_places(self):
        records = paced(*self.STREAK) + [note(12000, SHIV, "pp.wade", "1"), note(15000, SHIV, "pp.wade", "0"),
                                         note(15000, MEND, "pp.place", "closing 9 #2")]
        self.assertIn("waded in one go with no dry way round: 1 by 1 bot(s); places left as the slimes closed round "
                      "them: 1\n", printed(pp.show_steps, load(records)))

    def test_turns_without_the_dodge_are_no_slime_turns(self):
        swapped = [(when, x, "icc putricide stand" if by == "icc putricide dodge" else by) for when, x, by in self.STREAK]
        self.assertFalse(pp.step_rows(load(paced(*swapped)))["flips"])

    def test_guide_sums_the_streaks(self):
        self.assertEqual(pp.guide_steps(load(paced(*self.STREAK))),
                         ("pass", "3 walk(s) turned back beside a slime, 1 bot-seconds in streaks of 3+"))
        self.assertEqual(pp.guide_steps(load(pull())), ("n/a", "no slime landed"))


def dragged() -> list[dict]:
    def at(when: int, target: int, holder: tuple[int, float, float, float, int]) -> dict:
        guid, x, y, facing, moving = holder
        return {"t": when, "e": "snap",
                "u": [[PUTRICIDE, 4356.0, 3230.0, 389.4, 0.0, 30.0, 100.0, target, 0, 0, 0, 0, 0, 100.0],
                      [guid, x, y, 389.4, facing, 100.0, 100.0, 0, moving, 0, 0, 0, 0, 100.0]]}
    north, south = 1.5708, -1.5708
    records = pull() + [
        note(205000, 0, "pp.spot", "34"),
        note(220000, 0, "pp.spot", "12"),
        note(240000, 0, "pp.spot", "20"),
        at(211000, BULWARK, (BULWARK, 4356.0, 3225.0, north, 0)),
        at(213000, BULWARK, (BULWARK, 4356.0, 3220.0, south, 1)),
        at(215000, BULWARK, (BULWARK, 4356.0, 3225.0, north, 0)),
        at(217000, AEGIS, (AEGIS, 4356.0, 3225.0, south, 0)),
        at(219000, ARKOS, (ARKOS, 4356.0, 3225.0, north, 0)),
        at(221000, ARKOS, (ARKOS, 4356.0, 3225.0, north, 0)),
        hit(211000, BULWARK, 0, PUTRICIDE, 20000),
        hit(212000, BULWARK, 0, PUTRICIDE, 20000),
        hit(213500, BULWARK, 0, PUTRICIDE, 25000),
        hit(214500, BULWARK, 0, PUTRICIDE, 20000, 5000),
        hit(216000, BULWARK, 0, PUTRICIDE, 30000),
        hit(218000, AEGIS, 0, PUTRICIDE, 10000),
        hit(218500, BULWARK, 0, PUTRICIDE, 5000),
        hit(220000, ARKOS, 0, PUTRICIDE, 9000),
    ]
    return sorted(records, key=lambda rec: rec.get("t", float("-inf")))


class Drag(unittest.TestCase):
    def test_rows_split_the_holder_walking_with_him_behind(self):
        data = pp.drag_rows(load(dragged()))
        self.assertEqual((data["start"], data["moves"], data["ms"], data["swings"], data["damage"]),
                         (211000, 2, {True: 2000, False: 6000}, {True: 2, False: 4}, {True: 50000, False: 80000}))

    def test_section(self):
        self.assertEqual(printed(pp.show_drag, load(dragged())), (
            "DRAG\n"
            "  phase 3 from his first swing at 3:31.000 (49.0 s): the boss spot's moves, and\n"
            "  the bot tank he hits by whether it walked with him at its back, where it can't dodge, parry or block\n"
            "\n"
            "    spot moves 2, 2.4 a minute; 66 yd spot to spot, 80 a minute, the longest 37 yd\n"
            "    walking, him behind       2 s   25% of 8 s held  swings   2, 1.00 a second, 25.0k a second\n"
            "    facing him or still       6 s   75% of 8 s held  swings   4, 0.67 a second, 13.3k a second\n"))

    def test_no_phase_three_swing(self):
        self.assertIn("  no phase 3 swing\n", printed(pp.show_drag, load(pull())))

    def test_spot_positions(self):
        self.assertEqual([pp.spot_position(spot) for spot in (34, 35, 36)], [pp.TABLE, pp.OOZE_SPAWN, pp.WALL_STACK])
        self.assertEqual(pp.spot_position(1), pp.ROOM_CENTRE)
        self.assertEqual([tuple(round(c, 2) for c in pp.spot_position(spot)) for spot in (2, 10, 22)],
                         [(4364.64, 3211.78), (4371.42, 3217.9), (4356.64, 3242.78)])


class Reach(unittest.TestCase):
    def test_rows_measure_from_the_snapshot_before_the_adhesive(self):
        self.assertEqual(pp.reach_rows(load(pull())), [(36000, AEGIS, 22.0, True), (36000, MEND, 8.0, True)])

    def test_bands(self):
        self.assertEqual([pp.reach_band(yards) for yards in (0.0, 9.9, 10.0, 24.9, 25.0, 60.0)],
                         ["0-10 yd", "0-10 yd", "10-15 yd", "20-25 yd", "25+ yd", "25+ yd"])

    def test_section(self):
        self.assertEqual(printed(pp.show_reach, load(pull())), (
            "REACH\n"
            "  each ooze stacker's distance to the victim as the adhesive landed: how many the eruption hit\n"
            "\n"
            "      0-10 yd    1 of 1   hit  100%\n"
            "     20-25 yd    1 of 1   hit  100%\n"
            "\n"
            "  median 15.0 yd over 2 stacker(s), 1 eruption(s)\n"))


class Wear(unittest.TestCase):
    def test_rows_stop_at_the_first_death(self):
        wear = pp.wear_rows(load(pull()))
        self.assertEqual((wear["until"], dict(wear["taken"]), wear["healed"], wear["ticks"], wear["eruption_hp"]),
                         (155000, {"Ooze Eruption": 25000, "Mutated Transformation": 12000, "melee": 8000}, 4000,
                          [20000, 22000], []))

    def test_section(self):
        records = pull() + [{"t": 36050, "e": "death", "g": MEND, "killer": OOZE}]
        self.assertEqual(printed(pp.show_wear, load(records)), (
            "WEAR\n"
            "  up to the first death at 0:36.050: damage the raid took a second, by source\n"
            "\n"
            "    Ooze Eruption             0.7k   55%\n"
            "    Mutated Transformation    0.3k   26%\n"
            "    melee                     0.2k   17%\n"
            "    healed                    0.1k\n"
            "\n"
            "  Mutated Transformation ticked 4 s of 36 s\n"
            "  1 eruption death(s), health before the blow: median 35%, 35-35%\n"))


def healing() -> list[dict]:
    def at(when: int, health: float, moving: int) -> dict:
        return {"t": when, "e": "snap",
                "u": [[MEND, 4356.0, 3205.0, 389.4, 0.0, health, 80.0, 0, moving, 0, 0, 0, 0, 80.0],
                      [ARCANE, 4356.0, 3200.0, 389.4, 0.0, health, 80.0, 0, 0, 0, 0, 0, 0, 80.0]]}
    records = pull() + [
        walk(36100, MEND, "icc putricide stand"),
        walk(37900, MEND, "icc putricide stack"),
        note(37900, MEND, "pp.stay", str(OOZE)),
        note(45000, MEND, "pp.stay", "0"),
        at(36500, 40.0, 1), at(38000, 40.0, 1), at(40000, 40.0, 0), at(50000, 100.0, 0),
        aura(40000, SHIV, 72836, OOZE),
        {"t": 37000, "e": "heal", "s": MEND, "d": ARCANE, "sp": 48071, "a": 3000, "oh": 0, "hp": 50.0},
        {"t": 41000, "e": "heal", "s": MEND, "d": ARCANE, "sp": 48071, "a": 7000, "oh": 1000, "hp": 60.0},
    ]
    return sorted(records, key=lambda rec: rec.get("t", float("-inf")))


class Healers(unittest.TestCase):
    def test_rows_split_by_band_and_motion(self):
        data = pp.healer_rows(load(healing()))
        under, over = data["rows"][(MEND, True)], data["rows"][(MEND, False)]
        self.assertEqual((under["ms"], under["healed"], dict(under["walks"])),
                         ({False: 10000, True: 3500}, {False: 6000, True: 3000}, {"stand": 1500, "stack": 2000}))
        self.assertEqual((over["ms"], over["healed"]), ({False: 111600, True: 0}, {False: 0, True: 0}))
        self.assertEqual((data["repicks"], dict(data["gap"])),
                         ([(36000, 40000)], {"all": 3500, "moving": 3500, "stand": 1500, "stay": 2000}))

    def test_section(self):
        self.assertEqual(printed(pp.show_healers, load(healing())), (
            "HEALERS\n"
            "  up to the first death at 2:35.000: each healer's time by the raid's mean health, the\n"
            "  share of it moving and the walks that moved it, its healing a second standing and moving\n"
            "\n"
            "    Mend            raid under 80%    14 s  moving  25%  heals 0.6k still, 0.9k moving  "
            "stack 57%, stand 42%\n"
            "    Mend            raid 80%+        112 s  moving   0%  heals 0.0k still, - moving\n"
            "\n"
            "  between an eruption and the next adhesive (1, median 4.0 s): healers moving 100%, walking back to a "
            "slot 42%, staying 57%\n"))


def far_from_the_tank() -> list[dict]:
    def at(when: int, mend_y: float) -> dict:
        return {"t": when, "e": "snap",
                "u": [[PUTRICIDE, 4356.0, 3201.0, 389.4, 0.0, 90.0, 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0],
                      [BULWARK, 4356.0, 3211.0, 389.4, 0.0, 80.0, 0.0, PUTRICIDE, 0, 0, 0, 0, 0, 0.0],
                      [MEND, 4356.0, mend_y, 389.4, 0.0, 90.0, 80.0, 0, 0, 0, 0, 0, 0, 80.0]]}
    records = pull() + [
        note(37900, MEND, "pp.stay", str(OOZE)),
        note(45000, MEND, "pp.stay", "0"),
        at(38000, 3260.0), at(42000, 3240.0), at(46000, 3260.0),
        {"t": 50000, "e": "death", "g": BULWARK, "killer": PUTRICIDE},
    ]
    return sorted(records, key=lambda rec: rec.get("t", float("-inf")))


class HolderReach(unittest.TestCase):
    def test_time_past_heal_distance_to_the_first_tank_death(self):
        data = pp.holder_reach(load(far_from_the_tank()))
        self.assertEqual((data["until"], data["tank"], dict(data["ms"])),
                         (50000, True, {"all": 12000, "out": 8000, "stay": 4000}))

    def test_section_line(self):
        self.assertTrue(printed(pp.show_healers, load(far_from_the_tank())).endswith(
            "\n  up to the first tank death at 0:50.000: healers past 38.5 yd of the player he hits 66% of their "
            "time, staying 50% of it\n"))

    def test_no_tank_death_runs_to_the_pull_end(self):
        trace = load([rec for rec in far_from_the_tank() if rec.get("e") != "death"])
        self.assertFalse(pp.holder_reach(trace)["tank"])
        self.assertIn("\n  up to the pull's end at ", printed(pp.show_healers, trace))


class Cheats(unittest.TestCase):
    def test_own_keys_only_and_the_rest_counted(self):
        self.assertEqual(printed(pp.show_cheats, load(pull())), (
            "CHEATS\n"
            "  pp.heroicbuff  4 use(s) from 0:26.000\n"
            "    by  Bulwark 4\n"
            "    on  Arkos human\n"
            "  2 use(s) under other encounters' keys: icecrown_citadel.py --cheats\n"))


class Banner(unittest.TestCase):
    def test_normal_mode_does_not_miss_the_heroic_probes(self):
        records = [rec for rec in pull(diff=1) if rec.get("k") != "pp.receiver"]
        self.assertNotIn("pp.receiver", pp.missing_probes(load(records)))

    def test_heroic_names_them(self):
        records = [rec for rec in pull() if rec.get("k") != "pp.receiver"]
        self.assertIn("pp.receiver", pp.missing_probes(load(records)))

    def test_every_probe_the_pull_writes_counts(self):
        gone = pp.missing_probes(load(pull()))
        for key in ("pp.phase", "pp.target", "pp.stack", "pp.kite", "pp.driver", "pp.abom", "pp.swap", "pp.sharehp",
                    "pp.brake", "pp.plague", "pp.receiver", "pp.dodge", "pp.spot", "pp.hold", "pp.stand"):
            self.assertNotIn(key, gone)


def riding(when: int, *rows: tuple[int, float, float]) -> dict:
    rec = snap(when, (ABOMINATION, 4356.0, 3230.0), *rows)
    rec["u"][0][12] = pp.ENERGY
    return rec


def experiment(when: int, triggered: bool = False) -> dict:
    rec = {"t": when, "e": "cast", "s": PUTRICIDE, "sp": 71968}
    rec.update({"tr": 1} if triggered else {"ct": 2500})
    return rec


def hand(when: int, caster: int, target: int) -> dict:
    return {"t": when, "e": "cast", "s": caster, "sp": 10278, "tgt": target}


def with_class(records: list[dict], guid: int, cls: int) -> list[dict]:
    for member in records[0]["roster"]:
        if member["g"] == guid:
            member["c"] = cls
    return records


def guided() -> list[dict]:
    records = pull() + [
        {"t": 1, "e": "unit", "g": ABOMINATION, "en": 38285, "n": "Mutated Abomination"},
        {"t": 1, "e": "unit", "g": CREATURE | 804, "en": 37690, "n": "Growing Ooze Puddle"},
        snap(1000, (PUTRICIDE, 4372.6, 3211.8), (ARCANE, 4356.6, 3211.8)),
        snap(1500, (PUTRICIDE, 4356.6, 3211.8)),
        riding(2000, (PUDDLE, 4340.0, 3200.0)),
        riding(5000, (PUDDLE, 4340.0, 3200.0), (CREATURE | 804, 4370.0, 3200.0)),
        riding(199000),
        snap(89500, (CLOUD, 4340.0, 3211.0)),
        snap(90500, (MEND, 4356.0, 3201.0)),
        experiment(196000),
        note(85000, 0, "pp.gate", "1"),
        note(88000, 0, "pp.gate", "3"),
        note(91000, 0, "pp.gate", "0"),
        note(200100, 0, "pp.spot", "30"),
        note(220000, 0, "pp.spot", "16"),
        note(230000, 0, "pp.spot", "17"),
        hand(247000, MEND, SHIV),
        aura(247000, SHIV, 10278, MEND),
        {"t": 247800, "e": "cast", "s": SHIV, "sp": 56222, "tgt": PUTRICIDE},
        aura(257000, SHIV, 10278, MEND, removed=1),
        {"t": 35000, "e": "cast", "s": ARCANE, "sp": 5384, "tgt": ARCANE},
    ]
    return with_class(records, ARCANE, pp.CLASS_HUNTER)


def unhanded() -> list[dict]:
    records = [rec for rec in guided() if rec.get("sp") != 10278]
    return with_class(records, MEND, pp.CLASS_PALADIN)


def cast(when: int, source: int, spell: int) -> dict:
    return {"t": when, "e": "cast", "s": source, "sp": spell, "ct": 3000}


def paired(*eats: dict) -> list[dict]:
    records = [rec for rec in pull() if not str(rec.get("txt", "")).startswith("eat ")]
    return records + [
        {"t": 1, "e": "unit", "g": CREATURE | 804, "en": 37690, "n": "Growing Ooze Puddle"},
        {"t": 1, "e": "unit", "g": CREATURE | 805, "en": 37690, "n": "Growing Ooze Puddle"},
        snap(10000, (PUDDLE, 4340.0, 3200.0)), snap(13000, (CREATURE | 804, 4370.0, 3200.0)),
        snap(45000, (CREATURE | 805, 4380.0, 3220.0)), *eats]


def growing(*eats: dict) -> list[dict]:
    second, third = CREATURE | 804, CREATURE | 805
    return [rec for rec in pull() if rec["e"] != "snap"] + [
        {"t": 1, "e": "unit", "g": ABOMINATION, "en": 38285, "n": "Mutated Abomination"},
        {"t": 1, "e": "unit", "g": second, "en": 37690, "n": "Growing Ooze Puddle"},
        {"t": 1, "e": "unit", "g": third, "en": 37690, "n": "Growing Ooze Puddle"},
        riding(10000, (PUDDLE, 4356.0, 3232.0), (second, 4380.0, 3200.0)),
        riding(40000, (PUDDLE, 4356.0, 3232.0), (second, 4380.0, 3200.0), (third, 4330.0, 3200.0)),
        riding(70000, (second, 4380.0, 3200.0), (third, 4330.0, 3200.0)), *eats]


class Puddles(unittest.TestCase):
    EATS = [cast(41000, ABOMINATION, 72527), cast(42000, ABOMINATION, 72527), cast(43000, ABOMINATION, 72527),
            cast(80000, ABOMINATION, 72527)]

    def test_lives_run_from_first_sight_to_the_first_snapshot_without_it(self):
        self.assertEqual(pp.puddle_lives(load(growing())),
                         {PUDDLE: (10000, 70000, (4356.0, 3232.0)), CREATURE | 804: (10000, None, (4380.0, 3200.0)),
                          CREATURE | 805: (40000, None, (4330.0, 3200.0))})

    def test_eats_go_to_the_nearest_live_puddle_in_reach(self):
        trace = load(growing(*self.EATS))
        self.assertEqual(pp.puddle_eats(trace, pp.puddle_lives(trace)), {PUDDLE: [41000, 42000, 43000]})
        self.assertEqual(pp.bite_rows(trace, pp.puddle_lives(trace))[-1], (80000, None))

    def test_a_big_meal_is_eaten_from_13_yards_of_its_middle(self):
        def ate(yards: float) -> tuple[int, int, int]:
            near = [rec for rec in growing() if rec["e"] != "snap"] + [
                riding(10000, (PUDDLE, 4356.0, 3232.0), (CREATURE | 804, 4356.0 + yards, 3232.0)),
                note(80000, AEGIS, "pp.abom", f"eat {PUDDLE}"),
                hit(81000, ABOMINATION, 72869, CREATURE | 804, 1000)]
            return pp.puddle_wear(load([rec for rec in near if rec.get("t") != 80000 or rec.get("txt") != "exit"]))

        self.assertEqual(ate(14.0), (0, 1000, 0))
        self.assertEqual(ate(15.0), (0, 0, 1000))

    def test_stacks_grow_to_fifty_less_the_eats(self):
        self.assertEqual(pp.puddle_stacks(10000, 40000, []), (27, 20, 0))
        self.assertEqual(pp.puddle_stacks(10000, 70000, [41000, 42000, 43000]), (38, 40, 9))
        self.assertEqual(pp.puddle_stacks(0, 100000, []), (50, 43, 0))
        self.assertEqual(pp.puddle_stacks(10000, 40000, [], [(20000, 30000)]), (20, 13, 0))
        self.assertEqual(pp.puddle_stacks(10000, 40000, [], [(0, 12000), (20000, 30000)]), (19, 12, 0))
        self.assertAlmostEqual(pp.puddle_radius(7), 6.0)

    def test_tear_gas_spans_merge_the_raid_and_cap_at_twenty_seconds(self):
        gas = [aura(200000, SHIV, 71615, PUTRICIDE), aura(200100, MEND, 71615, PUTRICIDE),
               aura(208000, MEND, 71615, PUTRICIDE, removed=1), aura(209000, SHIV, 71615, PUTRICIDE, removed=1),
               aura(230000, ARCANE, 71615, PUTRICIDE)]
        self.assertEqual(pp.tear_gas_spans(load(pull() + gas)), [(200000, 209000), (230000, 250000)])

    def test_capped_ride_counts_snapshots_over_96(self):
        self.assertEqual(pp.capped_ride(load(growing())), (3, 3))

    def test_section(self):
        self.assertEqual(printed(pp.show_puddles, load(growing(*self.EATS))), (
            "PUDDLES\n"
            "  estimated: 7 stacks at spawn, +1 every 1.5 s to 50 (none under Tear Gas), 3 off per Eat Ooze at "
            "the puddle nearest the abomination\n"
            "  3 puddle(s), 1 gone before the pull's end; 126 stack(s) grown, 9 eaten by 3 Eat Ooze cast(s), 1 more out "
            "of reach of every puddle\n"
            "  abomination over 96 energy in 100% of its snapshots\n"
            "  live every 30 s, biggest radius:  0:30 2 (12 yd), 1:00 3 (22 yd), 1:30 2 (28 yd), 2:00 2 (28 yd), "
            "2:30 2 (28 yd), 3:00 2 (28 yd), 3:30 2 (28 yd), 4:00 2 (28 yd)\n"
            "\n"
            "  each pair: the abomination's energy as it landed, every puddle's stacks and radius as the next pair "
            "shows or the pull ends, its eats\n"
            "     0:10  abom 100  27 (16 yd), 0 eat(s); 27 (16 yd), 0 eat(s)\n"
            "     0:40  abom 100  50 (28 yd), 0 eat(s)\n"))

    def test_pairs_landing_unridden_show_no_energy(self):
        records = [rec for rec in growing() if rec["e"] != "snap"] + [
            snap(10000, (PUDDLE, 4356.0, 3232.0), (CREATURE | 804, 4380.0, 3200.0))]
        self.assertIn("     0:10  abom   -  50 (28 yd)", printed(pp.show_puddles, load(records)))

    def test_section_without_puddles(self):
        self.assertEqual(printed(pp.show_puddles, load(pull()[:6])), "PUDDLES\n  no Growing Ooze Puddle seen\n")


class Guide(unittest.TestCase):
    def test_section_on_the_plain_pull(self):
        self.assertEqual(printed(pp.show_guide, load(pull())), (
            "GUIDE\n"
            "  each guide tactic: pass or FAIL against its rule [in brackets], then what the pull measured\n"
            "\n"
            "    422.1 no third add            pass  [no ooze, cloud or experiment cast in the 8.5 s before 35% and, "
            "on heroic, 80%] 80% clean, 35% clean; pp.gate not written\n"
            "    341 hit him to 83%            n/a   [on heroic, damage dealer bots hitting him in 50%+ of his time at "
            "83-84% with no add up] no snapshot of him at 83-84% with no add up\n"
            "    abomination rides             FAIL  [first ride by 30 s, then 90%+ to phase 3 or a pickup exit] never "
            "ridden\n"
            "    344 Rejuvenation on the abom  n/a   [a restoration druid bot's Rejuvenation on it in 80%+ of its ridden "
            "snapshots under 92 energy] no restoration druid bot\n"
            "    378 gas clouds kited          FAIL  [no cloud catches its kiter above 2 stacks] 1 of 2 chase(s) "
            "caught above 2 stacks, 1 never slowed: 2:30.000 at 8, 1 died\n"
            "    378 kiters keep their way     pass  [80%+ of chases with no kite leg turned back against the one "
            "before] 2 of 2 chase(s) with no leg turned back, 0 turned in all, 1 slowed kiter(s) boxed in\n"
            "    kiters healed                 pass  [no kiter of a slowed cloud dies] 0 of 1 slowed bloat(s) ended "
            "in the kiter's death, 1 death(s) under an unslowed cloud; 0 healer(s) put a kiter first\n"
            "    abomination out of puddles    n/a   [under 10% of its puddle damage from one it isn't eating and could "
            "stand clear of] no Slime Puddle on the abomination\n"
            "    252 pairs eaten as they land  n/a   [every puddle of a pair ridden from within 10 s of its landing "
            "gone before the next lands, a saved one aside] no pair ridden from its landing to the next\n"
            "    375 one wall slime kept       n/a   [a slime of the first pair saved and alive to 35%, on normal to "
            "the 37% gate] no slime landed\n"
            "    375 energy at cloud picks     FAIL  [the ridden abomination at 45+ energy at each Gaseous Bloat until "
            "he takes it back] 2 of 2 cloud pick(s) with it under 45 energy or unridden: P1 1 of 1, 80% 1 of 1\n"
            "    376 held by the ooze's spawn  n/a   [50%+ of phases 1-2 after the first pair, his transition aside, "
            "within 12 yd of the green ooze's spawn] no slime landed\n"
            "    342 melee out of the slime    n/a   [the melee bots within 12 yd of him inside a slime in 5% or less "
            "of phases 1-2] no melee bot within 12 yd of him with a slime down in phases 1-2\n"
            "    379 round a slime in one go   n/a   [40 bot-seconds or less in streaks of 3+ walks turned back within "
            "6 yd of a slime, kiters aside] no slime landed\n"
            "    361 casters and healers still FAIL  [the living ranged and healer bots moving 20% or less of phases "
            "1-2, 80 yd a minute or less] moving 0% of their time, 350 yd a minute\n"
            "    362 ranged in reach of oozes  n/a   [ranged bots off a stack, kite or ride within 30 yd (35 hunters) "
            "of the nearest live ooze in 85%+ of phases 1-2 snapshots with one up] no ranged bot off a stack with a "
            "live ooze in phases 1-2\n"
            "    374 raid stacked on the wall  FAIL  [every living bot but his target and the driver within 2 yd of W "
            "at the pull and in 90%+ of snapshots until the first slime lands, no Disengage or Blink] 0 of 2 on W at "
            "the pull, 0% of their snapshots to it; no slime landed; 0 Disengage(s) or Blink(s)\n"
            "    374 first slimes on the wall  n/a   [both within 8 yd of W, one drawn by a tank or the driver aside] "
            "no slime landed\n"
            "    364 first damage              n/a   [damage dealer bots' first damage a median 4.5 s or less into the "
            "pull] no damage dealer bot hit anything in the pull's first 30 s\n"
            "    tank first at the pull        n/a   [his first target in the pull a tank, or one within 3 s before he "
            "hits anyone, never a pet] no target of his seen in the pull's first 30 s\n"
            "    242 slash while eating        n/a   [80%+ of eats with its target in reach (5.5 yd for an add, 8 for "
            "him) slash within 1 s] no Eat Ooze cast\n"
            "    303 no heroic ooze spit       pass  [on heroic, no Regurgitated Ooze on a green ooze in phase 1, his "
            "transitions or from 37% to 35%] phase 1 0, 80% transition 0, 35% transition 0 ooze spit(s); not ridden "
            "at 80%\n"
            "    377 places kept at 35%        n/a   [at the heroic 35% transition's first ooze pick, the ranged and "
            "healers a median 20+ yd from his table] no ooze pick seen after 35%\n"
            "    414 kiter off the ooze group  pass  [no kiter over 1 s within 15 yd of another's ooze target from 3 s "
            "in, none walking at its cloud from under 30 yd or hit by an eruption] 0 of 2 chase(s) over 1 s within 15 yd "
            "of an ooze's target, 0 s in all; 0 with a walk at the cloud; 0 eruption hit(s) on a kiter\n"
            "    237 melee off a picking cloud n/a   [no melee hit 2.5-3 s into a heroic pick; every melee bot within "
            "15 yd of a transition's new cloud hits it in its first 1.5 s] no Gaseous Bloat cast\n"
            "    healers off the ooze stack    FAIL  [each eruption misses 2 living healer bots] 0 of 1 eruption(s) "
            "missed 2 living healer bots\n"
            "    stack out of blasts and goo   n/a   [no Choking Gas Explosion or Malleable Goo on a bot stacked on an "
            "ooze's victim] no Choking Gas Explosion or Malleable Goo hit a player\n"
            "    239 phase 3 by his table      n/a   [on heroic his first swing 10+ s after 35% within 10 yd of his "
            "table, then 50%+ within 30 yd until a puddle comes within 11 yd of it] no swing of his from 10 s after 35%\n"
            "    239 Pain Suppression share    n/a   [no share taunt bare while a discipline priest bot had Pain "
            "Suppression free] no share taunt\n"
            "    380 phase 3 without a stack   n/a   [on heroic, no Unbound Plague death from 35%] no swing of his from "
            "10 s after 35%\n"
            "    242 Bloodlust after Tear Gas  n/a   [on normal, the first Bloodlust once Tear Gas's phase 3 stun "
            "ends] heroic: no Tear Gas\n"
            "    Divine Sacrifice on eruptions n/a   [no eruption bare while a Divine Guardian paladin bot within 26 yd "
            "had it ready] no paladin bot with Divine Guardian seen\n"
            "    phase 3 covers in turn        n/a   [a cover cast once his plague reaches 3 stacks] no paladin bot\n"
            "    off-tank in taunt range       n/a   [another living tank bot within 30 yd of him 1.5 s before each "
            "phase 3 Mutated Plague after the first] no snapshot of him and another living tank bot before a later "
            "phase 3 application\n"
            "    plague holders healed         pass  [no Mutated Plague holding ends in a death] 0 of 3 holding(s) "
            "ended in a death; 0 healer(s) put a holder first\n"
            "    pets share the eruption       n/a   [pets sent on 50%+ of erupting oozes] no hunter or warlock bot\n"
            "    343 boosts on a near cloud    n/a   [every Nitro Boosts, Sprint or Dash on a kiter with its cloud 20 yd "
            "or less off] no Nitro Boosts, Sprint or Dash used\n"
            "    Hand of Protection on shares  n/a   [no share taunt bare while a paladin bot's hand was free] no "
            "share taunt\n"
            "    Feign Death off an ooze       n/a   [no eruption on a hunter with Feign Death free] no hunter rooted "
            "by an ooze\n"
            "    240 Blink away from the ooze  n/a   [no rooted mage bot with its ooze 15+ yd off keeps Blink free, "
            "every jump lands farther] no mage or warlock bot rooted by an ooze\n"
            "    345 circle before the pull    n/a   [every warlock bot's first pp.circle within 10 s of the pull is 1] "
            "no warlock bot\n"
            "    plague to the ranged          pass  [80%+ of receivers healers or ranged] 100% healers or ranged "
            "of 1: heal 1\n"
            "    soulstoned plague             n/a   [no soulstoned Unbound Plague carrier passes it on] no warlock "
            "bot dealt a carrier's soulstone\n"
            "    422.2 raid by its home point  n/a   [in the heroic transitions, from 5 s in, the living ranged and healer "
            "bots 60%+ of their time within 14 yd of (4364.6, 3225.6)] no heroic transition\n"
            "    422.3 ooze hits well shared   FAIL  [25% or less of Ooze Eruptions on 9 players or fewer (4 in a 10-player "
            "raid), 20% or less of the called sharers not hit] P1 1 of 1 eruption(s) on 9 players or fewer (4 in a "
            "10-player raid); 0 of 2 called sharer(s) not hit\n"
            "    422.4 casters keep places     pass  [3 or fewer new places a minute per living ranged or healer bot in "
            "phases 1-3] 0.0 new place(s) and 350 yd a bot-minute in the phases; 0 death(s) to Unbound Plague in 1 "
            "pull(s)\n"
            "    422.5 melee walk less         n/a   [the living melee bots 180 yd a minute or less in phases 2-3 and, on "
            "heroic, 50%+ of them within 10 yd of the ooze as a transition's first appears] no living melee bot seen from "
            "phase 2 on\n"
            "    422.6 he stays until forced   n/a   [he walks 90 yd a minute or less in phase 2 and in phase 3] he never "
            "came back from 80%\n"
            "    422.7 saved slime kept small  n/a   [in phase 2, 90%+ of Eat Ooze casts within 16 yd of a slime's middle "
            "and the saved slime a median 9 yd or less] no phase 2\n"))

    def test_gate_names_what_was_up(self):
        self.assertEqual(pp.guide_gate(load(guided())),
                         ("FAIL", "80% cloud up, 35% experiment up 4 s after the last cast; pp.gate held 3.0 s, he lost "
                                  "0.0% in it"))

    def test_gate_counts_what_he_lost_while_held(self):
        first = snap(85500, (PUTRICIDE, 4356.6, 3242.8))
        first["u"][0][pp.HEALTH] = 81.6
        last = snap(87500, (PUTRICIDE, 4356.6, 3242.8))
        last["u"][0][pp.HEALTH] = 81.1
        self.assertEqual(pp.guide_gate(load(guided() + [first, last])),
                         ("FAIL", "80% cloud up, 35% experiment up 4 s after the last cast; pp.gate held 3.0 s, he lost "
                                  "0.5% in it"))

    def test_gate_counts_the_energy_hold(self):
        records = [rec for rec in guided() if not (rec.get("k") == "pp.gate" and rec.get("txt") == "3")]
        records += [note(88000, 0, "pp.gate", "4"), note(89500, 0, "pp.gate", "3")]
        self.assertEqual(pp.guide_gate(load(sorted(records, key=lambda rec: rec.get("t", float("-inf"))))),
                         ("FAIL", "80% cloud up, 35% experiment up 4 s after the last cast; pp.gate held 4.5 s, he lost "
                                  "0.0% in it"))

    def test_gate_reads_only_35_on_normal(self):
        early = [snap(89500, (CLOUD, 4340.0, 3211.0)), snap(150000, (MEND, 4356.0, 3201.0))]
        self.assertEqual(pp.guide_gate(load(pull(diff=1) + early)), ("pass", "35% clean; pp.gate not written"))
        self.assertEqual(pp.guide_gate(load(pull(diff=1) + [snap(199500, (CLOUD, 4340.0, 3211.0))])),
                         ("FAIL", "35% cloud up; pp.gate not written"))

    def test_gate_skips_the_triggered_pair_but_not_a_cast_at_the_crossing(self):
        self.assertEqual(pp.guide_gate(load(pull() + [experiment(89900, triggered=True)])),
                         ("pass", "80% clean, 35% clean; pp.gate not written"))
        self.assertEqual(pp.guide_gate(load(pull() + [experiment(89900)])),
                         ("FAIL", "80% experiment up 0 s after the last cast, 35% clean 110 s after the last cast; "
                                  "pp.gate not written"))

    def test_gate_skips_a_step_back_after_plague_heals_him(self):
        records = pull() + [note(210000, BULWARK, "pp.phase", "2"), note(215000, BULWARK, "pp.phase", "3"),
                            snap(214000, (CLOUD, 4340.0, 3211.0))]
        self.assertEqual(pp.phase_rises(load(records)), [("2", 90000), ("3", 200000)])
        self.assertEqual(pp.guide_gate(load(records)), ("pass", "80% clean, 35% clean; pp.gate not written"))

    def gated(self) -> list[dict]:
        held = riding(85000, (PUTRICIDE, 4356.6, 3242.8), (CLOUD, 4340.0, 3211.0))
        held["u"][0][13], held["u"][1][pp.HEALTH] = 72.0, 81.6
        pushed = riding(88000, (PUTRICIDE, 4356.6, 3242.8))
        pushed["u"][0][13], pushed["u"][1][pp.HEALTH] = 80.0, 80.9
        return guided() + [held, pushed, experiment(86000)]

    def test_gate_rows_split_the_hold_by_state_to_the_crossing(self):
        self.assertEqual(pp.gate_rows(load(self.gated())), [
            {"start": 85000, "stop": 91000,
             "spans": [{"state": "add", "start": 85000, "stop": 88000, "pct": 81.6, "adds": ["cloud"], "energy": 72.0},
                       {"state": "push", "start": 88000, "stop": 91000, "pct": 80.9, "adds": [], "energy": 80.0}],
             "casts": [86000], "cross": {"label": "80%", "when": 90000, "adds": ["cloud"], "landing": True}}])

    def test_gate_section(self):
        self.assertEqual(printed(pp.show_gate, load(self.gated())), (
            "GATE\n"
            "  each hold before a transition: its pp.gate states, with his health, the adds up and the abomination's\n"
            "  energy as each began; the experiments cast from its start to the crossing, the adds up as he crossed\n"
            "\n"
            "    from 1:25.000: add 3.0 s, push 3.0 s\n"
            "       1:25.000  add          81.6%  cloud            abom 72\n"
            "       1:28.000  push         80.9%  no add           abom 80\n"
            "      experiments cast: 1:26.000\n"
            "      80% at 1:30.000: cloud and experiment up\n"))
        self.assertEqual(printed(pp.show_gate, load(pull())), "GATE\n  pp.gate never held\n")

    def test_slot_healers_stay_out_of_the_eruption(self):
        spared = [rec for rec in pull() if not (rec.get("e") == "dmg" and rec.get("sp") == 72625
                                                and rec["d"] == MEND)]
        self.assertEqual(pp.guide_slot_healers(load(spared)),
                         ("pass", "1 of 1 eruption(s) missed 2 living healer bots"))
        dead = pull() + [{"t": 35000, "e": "death", "g": MEND, "killer": PUTRICIDE}]
        self.assertEqual(pp.guide_slot_healers(load(dead)), ("pass", "1 of 1 eruption(s) missed 2 living healer bots"))
        risen = dead + [snap(35500, (MEND, 4356.0, 3201.0))]
        self.assertEqual(pp.guide_slot_healers(load(risen)), ("FAIL", "0 of 1 eruption(s) missed 2 living healer bots"))

    def test_stack_clear_counts_only_hits_on_a_stacker(self):
        bystander = [hit(33000, SHIV, 72459, PUTRICIDE, 20000), hit(40000, MEND, 72458, PUTRICIDE, 19000)]
        self.assertEqual(pp.guide_stack_clear(load(pull() + bystander)),
                         ("pass", "0 of 2 hit(s) on a bot stacked on an ooze's victim: 0 blast, 0 goo, 0 fatal, "
                                  "0 on a victim with no stack point in the room"))
        caught = bystander + [hit(33000, MEND, 72459, PUTRICIDE, 20000), hit(34000, AEGIS, 72458, PUTRICIDE, 19000),
                              {"t": 33100, "e": "death", "g": MEND, "killer": PUTRICIDE}]
        self.assertEqual(pp.guide_stack_clear(load(pull() + caught)),
                         ("FAIL", "2 of 4 hit(s) on a bot stacked on an ooze's victim: 1 blast, 1 goo, 1 fatal, "
                                  "0 on a victim with no stack point in the room"))

    def test_stack_clear_counts_a_victim_by_his_table_apart(self):
        caught = [hit(33000, MEND, 72459, PUTRICIDE, 20000), hit(34000, AEGIS, 72458, PUTRICIDE, 19000),
                  snap(33500, (ARCANE, 4356.19, 3262.9))]
        self.assertEqual(pp.guide_stack_clear(load(pull() + caught)),
                         ("FAIL", "2 of 2 hit(s) on a bot stacked on an ooze's victim: 1 blast, 1 goo, 0 fatal, "
                                  "1 on a victim with no stack point in the room"))
        self.assertTrue(pp.stack_ring_empty((4356.19, 3262.9)))
        self.assertFalse(pp.stack_ring_empty((4356.6, 3255.0)))

    def test_ride_counts_to_phase_three_or_the_pickup_exit(self):
        self.assertEqual(pp.guide_ride(load(guided())),
                         ("pass", "first ride at 0:02.000, ridden 100% of the 1:18.000 from it to the pickup exit at "
                                  "1:20.000; spits on oozes 0, clouds 2"))
        records = [rec for rec in guided() if not (rec.get("k") == "pp.abom" and rec.get("txt") == "exit")]
        self.assertEqual(pp.guide_ride(load(records)),
                         ("pass", "first ride at 0:02.000, ridden 99% of the 3:18.000 from it to phase 3; spits on "
                                  "oozes 0, clouds 2"))

    def test_late_first_ride_fails(self):
        records = pull() + [{"t": 1, "e": "unit", "g": ABOMINATION, "en": 38285, "n": "Mutated Abomination"},
                            riding(40000), riding(199000)]
        self.assertEqual(pp.guide_ride(load(records)),
                         ("FAIL", "first ride at 0:40.000, ridden 100% of the 0:40.000 from it to the pickup exit at "
                                  "1:20.000; spits on oozes 0, clouds 2"))

    def test_pairs_group_by_first_sight(self):
        self.assertEqual(pp.puddle_pairs(load(paired())),
                         {PUDDLE: 10000, CREATURE | 804: 10000, CREATURE | 805: 45000})

    def test_a_ridden_pair_left_as_the_next_lands_fails(self):
        self.assertEqual(pp.guide_pairs_eaten(load(growing(*Puddles.EATS))),
                         ("FAIL", "0 of 2 puddle(s) of 1 ridden pair(s) gone before the next pair landed, the biggest "
                                  "left at 27 stacks"))

    def test_a_ridden_pair_gone_as_the_next_lands_passes(self):
        third = CREATURE | 805
        records = [rec for rec in growing() if rec["e"] != "snap"] + [
            riding(10000, (PUDDLE, 4356.0, 3232.0), (CREATURE | 804, 4380.0, 3200.0)),
            riding(30000), riding(40000, (third, 4330.0, 3200.0)), riding(70000, (third, 4330.0, 3200.0))]
        self.assertEqual(pp.guide_pairs_eaten(load(records)),
                         ("pass", "2 of 2 puddle(s) of 1 ridden pair(s) gone before the next pair landed"))

    def test_a_pair_landing_long_before_the_ride_is_not_counted(self):
        late = [rec for rec in growing() if not (rec["e"] == "snap" and rec["t"] == 10000)] + [
            snap(10000, (PUDDLE, 4356.0, 3232.0), (CREATURE | 804, 4380.0, 3200.0))]
        self.assertEqual(pp.guide_pairs_eaten(load(late)), ("n/a", "no pair ridden from its landing to the next"))
        self.assertEqual(pp.guide_pairs_eaten(load(pull())), ("n/a", "no pair ridden from its landing to the next"))

    def test_held_by_the_oozes_spawn_after_the_first_pair(self):
        def held(when: int, x: float) -> dict:
            return snap(when, (PUTRICIDE, x, 3213.0), (ARCANE, x, 3223.0), (PUDDLE, 4399.0, 3231.5))

        bare = [rec for rec in pull() if rec["e"] != "snap"]
        near = [held(9000, 4300.0), held(12000, 4390.0), held(20000, 4380.0)]
        self.assertEqual(pp.guide_ooze_spawn(load(bare + [snap(1000, (PUTRICIDE, 4300.0, 3213.0)), *near[1:]])),
                         ("pass", "100% of his time within 12 yd of the ooze's spawn, a median 9 yd off, the ranged and "
                                  "healers a median 10 yd from him"))
        away = near[1:] + [held(30000, 4360.0), held(40000, 4360.0), held(95000, 4356.0)]
        self.assertEqual(pp.guide_ooze_spawn(load(bare + away + [hit(100000, BULWARK, 0, PUTRICIDE, 1)])),
                         ("pass", "50% of his time within 12 yd of the ooze's spawn, a median 16 yd off, the ranged and "
                                  "healers a median 10 yd from him"))
        self.assertEqual(pp.guide_ooze_spawn(load(bare + [*away, held(50000, 4360.0)]))[0], "FAIL")
        self.assertEqual(pp.guide_ooze_spawn(load(pull())), ("n/a", "no slime landed"))

    def test_melee_out_of_the_slime_beside_him(self):
        def beside(x: float) -> list[dict]:
            return pull() + [snap(9000, (PUTRICIDE, 4380.0, 3213.0), (PUDDLE, 4399.0, 3213.0), (SHIV, x, 3213.0))]

        self.assertEqual(pp.guide_melee_side(load(beside(4372.0))), ("pass", "0% of 1 snapshot(s) inside a slime"))
        self.assertEqual(pp.guide_melee_side(load(beside(4367.0)))[0], "n/a")
        deep = pull() + [snap(9000, (PUTRICIDE, 4385.0, 3213.0), (PUDDLE, 4399.0, 3213.0), (SHIV, 4394.0, 3213.0))]
        self.assertEqual(pp.guide_melee_side(load(deep)), ("FAIL", "100% of 1 snapshot(s) inside a slime"))

    def test_pull_parts_split_at_his_marks(self):
        swings = [hit(120000, BULWARK, 0, PUTRICIDE, 1), hit(240000, BULWARK, 0, PUTRICIDE, 1)]
        self.assertEqual(pp.pull_parts(load(pull() + swings)),
                         [("P1", 0, 90000), ("80%", 90000, 120000), ("P2", 120000, 200000), ("35%", 200000, 240000),
                          ("P3", 240000, 260000)])

    def test_energy_at_the_cloud_picks(self):
        records = with_energy(chased(), 149000, 48.0) + [hit(120000, BULWARK, 0, PUTRICIDE, 1)]
        self.assertEqual(pp.guide_pick_energy(load(records)),
                         ("FAIL", "1 of 2 cloud pick(s) with it under 45 energy or unridden: P1 1 of 1, P2 0 of 1"))
        records = [rec for rec in records if rec.get("d") != SHIV or rec.get("sp") != 72455]
        self.assertEqual(pp.guide_pick_energy(load(records)),
                         ("pass", "0 of 1 cloud pick(s) with it under 45 energy or unridden: P2 0 of 1"))
        bare = [rec for rec in pull() if rec.get("sp") != 72455]
        self.assertEqual(pp.guide_pick_energy(load(bare)),
                         ("n/a", "no Gaseous Bloat before he took the abomination back"))

    def test_slash_while_eating_in_reach(self):
        self.assertEqual(pp.guide_eat_slash(load(pull())), ("n/a", "no Eat Ooze cast"))
        aimed = snap(9900, (ABOMINATION, 4356.0, 3230.0), (PUTRICIDE, 4356.0, 3236.0))
        aimed["u"][0][pp.TARGET] = PUTRICIDE
        eats = [aimed, cast(10000, ABOMINATION, 72527), cast(10400, ABOMINATION, 70542)]
        self.assertEqual(pp.guide_eat_slash(load(pull() + eats)),
                         ("pass", "1 of 1 eat(s) with its target in reach slashed within 1 s; 1 eat(s) in all"))
        self.assertEqual(pp.guide_eat_slash(load(pull() + eats + [cast(20000, ABOMINATION, 72527)])),
                         ("FAIL", "1 of 2 eat(s) with its target in reach slashed within 1 s; 2 eat(s) in all"))
        self.assertEqual(pp.guide_eat_slash(load(pull() + [cast(10000, ABOMINATION, 72527)])),
                         ("n/a", "no eat with its target in reach; 1 eat(s) in all"))

    def test_an_add_six_yards_off_is_out_of_reach(self):
        aimed = snap(9900, (ABOMINATION, 4356.0, 3230.0), (OOZE, 4356.0, 3236.0))
        aimed["u"][0][pp.TARGET] = OOZE
        self.assertEqual(pp.guide_eat_slash(load(pull() + [aimed, cast(10000, ABOMINATION, 72527)])),
                         ("n/a", "no eat with its target in reach; 1 eat(s) in all"))
        aimed["u"][1][2] = 3235.0
        self.assertEqual(pp.guide_eat_slash(load(pull() + [aimed, cast(10000, ABOMINATION, 72527)])),
                         ("FAIL", "0 of 1 eat(s) with its target in reach slashed within 1 s; 1 eat(s) in all"))

    def test_no_heroic_ooze_spit_in_phase_one(self):
        records = pull() + [{"t": 1, "e": "unit", "g": ABOMINATION, "en": 38285, "n": "Mutated Abomination"},
                            riding(89000), hit(105000, BULWARK, 0, PUTRICIDE, 6000)]

        def spit(when: int) -> dict:
            return {"t": when, "e": "cast", "s": ABOMINATION, "sp": 72457, "tgt": OOZE}

        def spat(first: int, second: int, third: int) -> str:
            return (f"phase 1 {first}, 80% transition {second}, 35% transition {third} ooze spit(s); 100 energy at "
                    f"80%")

        self.assertEqual(pp.guide_spit_hold(load(records)), ("pass", spat(0, 0, 0)))
        self.assertEqual(pp.guide_spit_hold(load(records + [spit(40000)])), ("FAIL", spat(1, 0, 0)))
        self.assertEqual(pp.guide_spit_hold(load(records + [spit(95000)])), ("FAIL", spat(0, 1, 0)))
        self.assertEqual(pp.guide_spit_hold(load(records + [spit(106000)])), ("pass", spat(0, 0, 0)))
        self.assertEqual(pp.guide_spit_hold(load(records + [spit(201000)])), ("FAIL", spat(0, 0, 1)))
        self.assertEqual(pp.guide_spit_hold(load(pull(diff=1))), ("n/a", "normal mode: no ooze spit hold"))

    def test_the_transition_hold_ends_with_his_victim_in_reach(self):
        def facing(when: int, yards: float) -> dict:
            row = snap(when, (PUTRICIDE, 4356.0, 3240.0), (BULWARK, 4356.0, 3240.0 - yards))
            row["u"][0][pp.TARGET] = BULWARK
            return row

        records = pull() + [{"t": 1, "e": "unit", "g": ABOMINATION, "en": 38285, "n": "Mutated Abomination"},
                            riding(89000), hit(105000, BULWARK, 0, PUTRICIDE, 6000)]
        spit = {"t": 102500, "e": "cast", "s": ABOMINATION, "sp": 72457, "tgt": OOZE}
        self.assertEqual(pp.back_in_reach(load(records + [facing(101000, 20.0), facing(102000, 6.0)]), 90000),
                         102000)
        self.assertEqual(pp.guide_spit_hold(load(records + [facing(101000, 20.0), facing(102000, 6.0), spit])),
                         ("pass", "phase 1 0, 80% transition 0, 35% transition 0 ooze spit(s); 100 energy at 80%"))
        self.assertEqual(pp.guide_spit_hold(load(records + [facing(101000, 20.0), facing(103000, 6.0), spit])),
                         ("FAIL", "phase 1 0, 80% transition 1, 35% transition 0 ooze spit(s); 100 energy at 80%"))
        far = [facing(when, 20.0) for when in range(101000, 113000, 1000)]
        self.assertEqual(pp.back_in_reach(load(pull() + far), 90000), 111000)
        self.assertIsNone(pp.back_in_reach(load(pull() + [facing(99000, 6.0)]), 90000))

    def test_places_kept_away_from_his_table_at_35(self):
        pick = [cast(92000, OOZE, 72836), snap(91900, (ARCANE, 4356.3, 3250.9))]
        self.assertEqual(pp.guide_places_kept(load(pull() + pick)), ("n/a", "no ooze pick seen after 35%"))
        packed = [cast(202000, OOZE, 72836), snap(201900, (ARCANE, 4356.3, 3250.9), (MEND, 4357.3, 3251.4))]
        self.assertEqual(pp.guide_places_kept(load(pull() + packed)),
                         ("FAIL", "the ranged and healers a median 12 yd from his table at the first ooze pick after "
                                  "35%"))
        placed = [cast(202000, OOZE, 72836), snap(201900, (ARCANE, 4390.0, 3230.9), (MEND, 4380.3, 3221.4))]
        self.assertEqual(pp.guide_places_kept(load(pull() + placed))[0], "pass")
        early = [rec for rec in pull() if not (rec.get("k") == "pp.phase" and rec.get("txt") == "3")]
        self.assertEqual(pp.guide_places_kept(load(early)), ("n/a", "he never reached 35%"))
        self.assertEqual(pp.guide_places_kept(load(pull(diff=1))), ("n/a", "normal mode: Tear Gas stuns the raid"))

    def test_casters_and_healers_keep_their_place(self):
        bare = [rec for rec in pull() if rec["e"] != "snap"]

        def stood(when: int, arcane_y: float, moving: int = 0) -> dict:
            rec = snap(when, (ARCANE, 4356.0, arcane_y), (MEND, 4340.0, 3200.0), (ARKOS, 4370.0, 3200.0 + when))
            rec["u"][0][pp.MOVING] = moving
            rec["u"][2][pp.MOVING] = 1
            return rec

        still = [stood(1000, 3200.0), stood(2000, 3200.0), stood(3000, 3200.0)]
        self.assertEqual(pp.still_rows(load(bare + still)), (0, 4000, 0.0))
        self.assertEqual(pp.guide_still(load(bare + still)), ("pass", "moving 0% of their time, 0 yd a minute"))
        walking = [stood(1000, 3200.0), stood(2000, 3205.0, 1), stood(3000, 3210.0, 1)]
        self.assertEqual(pp.guide_still(load(bare + walking)), ("FAIL", "moving 50% of their time, 150 yd a minute"))
        gapped = [stood(1000, 3200.0), stood(5000, 3230.0, 1), stood(205000, 3260.0, 1), stood(206000, 3290.0, 1)]
        self.assertEqual(pp.guide_still(load(bare + gapped)),
                         ("n/a", "no living ranged or healer bot seen in phases 1-2"))

    def test_ranged_in_reach_of_a_live_ooze(self):
        def bare_pull() -> list[dict]:
            return [rec for rec in pull() if rec["e"] != "snap"] + [
                {"t": 1, "e": "unit", "g": ABOMINATION, "en": 38285, "n": "Mutated Abomination"}]

        bare = bare_pull()

        def seen(when: int, arcane_y: float, ooze_hp: float = 100.0) -> dict:
            rec = snap(when, (OOZE, 4356.0, 3200.0), (ARCANE, 4356.0, arcane_y))
            rec["u"][0][pp.HEALTH] = ooze_hp
            return rec

        near, far = seen(1000, 3225.0), seen(2000, 3233.0)
        self.assertEqual(pp.guide_ooze_reach(load(bare + [near])),
                         ("pass", "100% of 1 snapshot(s) off a stack, 100% with the stackers"))
        self.assertEqual(pp.guide_ooze_reach(load(bare + [near, far])),
                         ("FAIL", "50% of 2 snapshot(s) off a stack, 50% with the stackers"))
        hunter = with_class(bare_pull() + [near, far], ARCANE, pp.CLASS_HUNTER)
        self.assertEqual(pp.guide_ooze_reach(load(hunter)),
                         ("pass", "100% of 2 snapshot(s) off a stack, 100% with the stackers"))
        stacked = [near, far, note(2500, ARCANE, "pp.stack", str(MEND)), seen(3000, 3210.0)]
        self.assertEqual(pp.ooze_reach_rows(load(bare + stacked)), (2, 3, 1, 2))
        rooted = seen(33000, 3260.0)
        ridden = seen(4000, 3260.0)
        ridden["u"].append([ABOMINATION, 4356.0, 3260.5, 389.4, 0.0, 100.0, 100.0, 0, 0, 0, 0, 0, 0, 100.0])
        self.assertEqual(pp.ooze_reach_rows(load(bare + [near, rooted, ridden])), (1, 1, 1, 1))
        self.assertEqual(pp.guide_ooze_reach(load(bare + [seen(1000, 3260.0, 0.0)])),
                         ("n/a", "no ranged bot off a stack with a live ooze in phases 1-2"))

    def test_raid_stacked_on_the_wall_until_the_first_slime(self):
        bare = [rec for rec in pull() if rec["e"] != "snap"]

        def stacked(when: int, arcane_y: float, *extra: tuple[int, float, float]) -> dict:
            rec = snap(when, (PUTRICIDE, 4390.0, 3227.0), (BULWARK, 4380.0, 3220.0), (AEGIS, 4356.6, 3265.7),
                       (MEND, 4399.0, 3231.2), (ARCANE, 4399.0, arcane_y), *extra)
            rec["u"][0][pp.TARGET] = BULWARK
            return rec

        bare = [rec for rec in bare if not (rec.get("k") == "pp.driver" and rec["t"] in (100, 2000))] + [
            note(100, 0, "pp.driver", str(AEGIS))]
        held = [stacked(200, 3231.5), stacked(8000, 3231.5),
                stacked(11000, 3240.0, (PUDDLE, 4398.0, 3231.5), (CREATURE | 804, 4380.0, 3231.5))]
        pair = [{"t": 1, "e": "unit", "g": CREATURE | 804, "en": 37690, "n": "Growing Ooze Puddle"}]
        self.assertEqual(pp.guide_wall_stack(load(bare + pair + held)),
                         ("pass", "2 of 2 on W at the pull, 100% of their snapshots to it; the first slime at 11.0 s; "
                                  "0 Disengage(s) or Blink(s)"))
        self.assertEqual(pp.guide_first_slimes(load(bare + pair + held)), ("FAIL", "2 slime(s) 1 and 19 yd off W"))
        tanked = [snap(9000, (BULWARK, 4381.0, 3230.0))]
        self.assertEqual(pp.guide_first_slimes(load(bare + pair + held + tanked)),
                         ("pass", "2 slime(s) 1 and 19 (a tank's or the driver's) yd off W"))
        jumped = [cast(9000, ARCANE, 781), cast(12000, ARCANE, 781)]
        self.assertEqual(pp.wall_rows(load(bare + pair + held + jumped))["jumps"], 1)
        self.assertEqual(pp.guide_wall_stack(load(bare + pair + held + jumped))[0], "FAIL")
        loose = [stacked(200, 3240.0), *held[1:]]
        self.assertEqual(pp.guide_wall_stack(load(bare + pair + loose)),
                         ("FAIL", "1 of 2 on W at the pull, 75% of their snapshots to it; the first slime at 11.0 s; "
                                  "0 Disengage(s) or Blink(s)"))
        self.assertEqual(pp.guide_first_slimes(load(bare)), ("n/a", "no slime landed"))

    def test_opening_damage(self):
        bare = [rec for rec in pull() if rec["e"] != "snap"]

        def opened(when: int, arcane: int, shiv: int) -> dict:
            rec = snap(when, (ARCANE, 4356.64, 3232.78), (MEND, 4356.64, 3252.78), (SHIV, 4356.0, 3255.0))
            rec["u"][0][pp.DEALT] = arcane
            rec["u"][2][pp.DEALT] = shiv
            return rec

        quick = [opened(0, 0, 0), opened(3000, 5000, 0), opened(4000, 5000, 100)]
        self.assertEqual(pp.guide_opening(load(bare + quick)),
                         ("pass", "first damage a median 3.5 s in, the last bot's 4.0 s"))
        slow = [opened(0, 0, 0), opened(3000, 5000, 0), opened(9000, 5000, 100)]
        self.assertEqual(pp.guide_opening(load(bare + slow)),
                         ("FAIL", "first damage a median 6.0 s in, the last bot's 9.0 s"))
        self.assertEqual(pp.guide_opening(load(bare + [opened(0, 0, 0), opened(31000, 5000, 100)])),
                         ("n/a", "no damage dealer bot hit anything in the pull's first 30 s"))

    def test_his_first_target_a_tank_not_a_pet(self):
        felguard = CREATURE | 950
        bare = [rec for rec in pull() if rec["e"] != "snap"] + [
            {"t": 1, "e": "unit", "g": felguard, "en": 17252, "n": "Felguard", "own": ARCANE}]

        def aimed(when: int, target: int) -> dict:
            rec = snap(when, (PUTRICIDE, 4356.2, 3260.3))
            rec["u"][0][pp.TARGET] = target
            return rec

        self.assertEqual(pp.guide_first_target(load(bare + [aimed(200, 0), aimed(500, BULWARK)])),
                         ("pass", "Bulwark (tank) at 0.5 s"))
        self.assertEqual(pp.guide_first_target(load(bare + [aimed(500, felguard), aimed(2500, BULWARK)])),
                         ("FAIL", "Felguard (Arcane) (pet) at 0.5 s"))
        drawn = bare + [aimed(300, MEND), aimed(1200, BULWARK)]
        self.assertEqual(pp.guide_first_target(load(drawn)),
                         ("pass", "Mend (heal) at 0.3 s, a tank from 1.2 s, 0 hit(s) on others before"))
        self.assertEqual(pp.guide_first_target(load(drawn + [hit(900, MEND, 0, PUTRICIDE, 6000)]))[0], "FAIL")
        self.assertEqual(pp.guide_first_target(load(bare + [aimed(300, MEND), aimed(4000, BULWARK)]))[0], "FAIL")
        self.assertEqual(pp.guide_first_target(load(bare + [aimed(-500, BULWARK)])),
                         ("n/a", "no target of his seen in the pull's first 30 s"))

    def test_kiter_keeps_off_the_ooze_group_and_never_turns_at_the_cloud(self):
        def kited(kiter_y: float, *extra: dict, diff: int = 3) -> list[dict]:
            records = [rec for rec in pull(diff=diff) if rec.get("sp") != 72455 and rec["e"] not in ("snap", "move")]
            steps = [snap(96000 + 400 * step, (SHIV, 4356.0, kiter_y), (MEND, 4356.0, 3232.0), (CLOUD, 4376.0, kiter_y))
                     for step in range(5)]
            return records + [aura(92000, SHIV, 72455, CLOUD, stacks=10),
                              aura(110000, SHIV, 72455, CLOUD, removed=1),
                              aura(94000, MEND, 72836, OOZE), aura(100000, MEND, 72836, OOZE, removed=1),
                              *steps, *extra]

        def leg(x: float) -> dict:
            return {**walk(97700, SHIV, "icc putricide kite"), "x": x, "y": 3250.0}

        far = ("pass", "0 of 1 chase(s) over 1 s within 15 yd of an ooze's target, 0 s in all; 0 with a walk at the "
                       "cloud; 0 eruption hit(s) on a kiter")
        self.assertEqual(pp.guide_kite_clear(load(kited(3250.0, leg(4348.0)))), far)
        self.assertEqual(pp.guide_kite_clear(load(kited(3250.0, leg(4348.0), diff=1))), far)
        self.assertEqual(pp.guide_kite_clear(load(kited(3240.0))),
                         ("FAIL", "1 of 1 chase(s) over 1 s within 15 yd of an ooze's target, 2 s in all; 0 with a walk "
                                  "at the cloud; 0 eruption hit(s) on a kiter"))
        self.assertEqual(pp.guide_kite_clear(load(kited(3250.0, leg(4364.0))))[1].split("; ")[1],
                         "1 with a walk at the cloud")
        self.assertEqual(pp.guide_kite_clear(load(kited(3250.0, hit(100000, SHIV, 72625, OOZE, 9000))))[1]
                         .split("; ")[2], "1 eruption hit(s) on a kiter")
        self.assertEqual(pp.guide_kite_clear(load(kited(3250.0, hit(94500, SHIV, 72625, OOZE, 9000)))), far)

    def test_melee_leave_a_picking_cloud_after_its_first_second_and_a_half(self):
        records = pull() + [cast(120000, CLOUD, 72455), hit(121000, CLOUD, 0, SHIV, 3000)]
        self.assertEqual(pp.guide_cloud_hits(load(records)),
                         ("pass", "0 melee hit(s) 2.5-3 s into a pick, 1 in its first 1.5 s, over 1 pick(s); 0 of 0 "
                                  "melee within 15 yd of a transition's new cloud never hit it"))
        self.assertEqual(pp.guide_cloud_hits(load(records + [hit(122800, CLOUD, 0, SHIV, 3000)])),
                         ("FAIL", "1 melee hit(s) 2.5-3 s into a pick, 1 in its first 1.5 s, over 1 pick(s); 0 of 0 "
                                  "melee within 15 yd of a transition's new cloud never hit it"))
        self.assertEqual(pp.guide_cloud_hits(load(pull(diff=1))),
                         ("n/a", "normal mode: melee keep off a re-picking cloud"))

    def test_melee_beside_a_new_transition_cloud_hit_it(self):
        beside = [cast(95000, CLOUD, 72455), snap(94900, (CLOUD, 4324.0, 3215.0), (SHIV, 4330.0, 3215.0))]
        idle = ("FAIL", "0 melee hit(s) 2.5-3 s into a pick, 0 in its first 1.5 s, over 1 pick(s); 1 of 1 melee "
                        "within 15 yd of a transition's new cloud never hit it")
        self.assertEqual(pp.guide_cloud_hits(load(pull() + beside)), idle)
        self.assertEqual(pp.guide_cloud_hits(load(pull() + beside + [hit(95500, CLOUD, 0, SHIV, 3000)])),
                         ("pass", "0 melee hit(s) 2.5-3 s into a pick, 1 in its first 1.5 s, over 1 pick(s); 0 of 1 "
                                  "melee within 15 yd of a transition's new cloud never hit it"))
        variable = [aura(92000, SHIV, 74118, PUTRICIDE)]
        self.assertEqual(pp.guide_cloud_hits(load(pull() + beside + variable)),
                         ("pass", "0 melee hit(s) 2.5-3 s into a pick, 0 in its first 1.5 s, over 1 pick(s); 0 of 0 "
                                  "melee within 15 yd of a transition's new cloud never hit it"))
        repick = pull() + beside + [hit(95500, CLOUD, 0, SHIV, 3000), cast(115000, CLOUD, 72455),
                                    snap(114900, (CLOUD, 4324.0, 3215.0), (SHIV, 4330.0, 3215.0))]
        self.assertEqual(pp.guide_cloud_hits(load(repick)),
                         ("pass", "0 melee hit(s) 2.5-3 s into a pick, 1 in its first 1.5 s, over 2 pick(s); 0 of 1 "
                                  "melee within 15 yd of a transition's new cloud never hit it"))

    def test_off_tank_in_taunt_range(self):
        def at(aegis_y: float, aegis_health: float = 100.0, when: int = 217000) -> list[dict]:
            rec = snap(when, (PUTRICIDE, 4356.6, 3262.0), (BULWARK, 4356.6, 3259.0), (AEGIS, 4356.6, aegis_y))
            rec["u"][2][pp.HEALTH] = aegis_health
            return pull() + [rec, snap(when + 1000, (PUTRICIDE, 4356.6, 3262.0))]
        unseen = ("n/a", "no snapshot of him and another living tank bot before a later phase 3 application")
        self.assertEqual(pp.guide_taunt_reach(load(at(3222.0))),
                         ("FAIL", "1 of 1 later phase 3 application(s) with no other tank bot within 30 yd of him, "
                                  "0 with its stand walk and a dodge in the 6 s before; peak 2 stacks"))
        bounced = at(3222.0) + [walk(214000, AEGIS, "icc putricide stand"), walk(216000, AEGIS, "icc putricide dodge")]
        self.assertEqual(pp.guide_taunt_reach(load(bounced)),
                         ("FAIL", "1 of 1 later phase 3 application(s) with no other tank bot within 30 yd of him, "
                                  "1 with its stand walk and a dodge in the 6 s before; peak 2 stacks"))
        refused = at(3222.0) + [walk(214000, AEGIS, "icc putricide stand", ok=0),
                                walk(216000, AEGIS, "icc putricide dodge")]
        self.assertEqual(pp.guide_taunt_reach(load(refused))[1].split(", ")[1],
                         "0 with its stand walk and a dodge in the 6 s before; peak 2 stacks")
        self.assertEqual(pp.guide_taunt_reach(load(at(3240.0))),
                         ("pass", "0 of 1 later phase 3 application(s) with no other tank bot within 30 yd of him; "
                                  "peak 2 stacks"))
        self.assertEqual(pp.guide_taunt_reach(load(at(3240.0, 0.0))), unseen)
        self.assertEqual(pp.guide_taunt_reach(load(at(3222.0, when=207000))), unseen)
        first_only = [rec for rec in at(3222.0) if not (rec.get("e") == "aura" and rec.get("sp") == 72463
                                                       and rec["t"] > 210000)]
        self.assertEqual(pp.guide_taunt_reach(load(first_only)),
                         ("n/a", "under 2 Mutated Plague applications in phase 3"))
        self.assertEqual(pp.guide_taunt_reach(load(pull(diff=1)[:6])), ("n/a", "no phase 3"))

    def test_phase_three_by_his_table(self):
        swing = hit(215000, BULWARK, 0, PUTRICIDE, 6000)
        near = pull() + [snap(214000, (PUTRICIDE, 4356.6, 3265.0)), snap(220000, (PUTRICIDE, 4356.6, 3262.0)), swing]
        far = pull() + [snap(214000, (PUTRICIDE, 4356.6, 3175.0)), snap(220000, (PUTRICIDE, 4356.6, 3175.0)), swing]
        self.assertEqual(pp.guide_p3_table(load(near)),
                         ("pass", "first phase 3 swing 15.0 s after 35%, 2 yd from his table; 100% of the 45.0 s "
                                  "from it to the pull's end within 30 yd"))
        self.assertEqual(pp.guide_p3_table(load(far)),
                         ("FAIL", "first phase 3 swing 15.0 s after 35%, 88 yd from his table; 0% of the 45.0 s from "
                                  "it to the pull's end within 30 yd"))

    def test_normal_phase_three_may_open_off_his_table(self):
        off = pull(diff=1) + [snap(214000, (PUTRICIDE, 4356.6, 3240.0)), snap(220000, (PUTRICIDE, 4356.6, 3245.0)),
                              hit(215000, BULWARK, 0, PUTRICIDE, 6000)]
        self.assertEqual(pp.guide_p3_table(load(off))[0], "pass")
        self.assertEqual(pp.guide_p3_table(load([{**rec, "diff": 3} if rec["e"] == "hdr" else rec for rec in off]))[0],
                         "FAIL")

    def test_phase_three_skips_the_swing_crossing_35(self):
        crossing = [snap(199900, (PUTRICIDE, 4356.6, 3240.0)), hit(200000, BULWARK, 0, PUTRICIDE, 6000)]
        near = pull() + crossing + [snap(214000, (PUTRICIDE, 4356.6, 3265.0)), hit(215000, BULWARK, 0, PUTRICIDE, 6000)]
        self.assertEqual(pp.guide_p3_table(load(near))[1].split(";")[0],
                         "first phase 3 swing 15.0 s after 35%, 2 yd from his table")
        self.assertEqual(pp.guide_p3_table(load(pull() + crossing)), ("n/a", "no swing of his from 10 s after 35%"))

    def test_phase_three_by_his_table_until_a_puddle_fouls_it(self):
        swing = hit(215000, BULWARK, 0, PUTRICIDE, 6000)
        puddle = {"t": 1, "e": "unit", "g": CREATURE | 804, "en": 37690, "n": "Growing Ooze Puddle"}
        dragged = pull() + [puddle, snap(207000, (PUTRICIDE, 4356.6, 3265.0), (CREATURE | 804, 4356.2, 3240.0)),
                            swing, snap(216000, (PUTRICIDE, 4356.6, 3265.0), (CREATURE | 804, 4356.2, 3240.0)),
                            snap(230000, (PUTRICIDE, 4356.6, 3205.0), (CREATURE | 804, 4356.2, 3240.0)),
                            snap(240000, (PUTRICIDE, 4356.6, 3205.0), (CREATURE | 804, 4356.2, 3240.0))]
        self.assertEqual(pp.table_fouled(load(dragged), 200000), 230000)
        self.assertEqual(pp.guide_p3_table(load(dragged)),
                         ("pass", "first phase 3 swing 15.0 s after 35%, 2 yd from his table; 100% of the 15.0 s "
                                  "from it to a puddle fouled his table within 30 yd"))
        early = pull() + [puddle, snap(201000, (CREATURE | 804, 4356.2, 3250.0)), swing,
                          snap(205000, (PUTRICIDE, 4356.6, 3265.0), (CREATURE | 804, 4356.2, 3250.0))]
        self.assertEqual(pp.guide_p3_table(load(early)),
                         ("n/a", "a puddle fouled his table 1.0 s after 35%, before his first phase 3 swing"))

    def test_phase_three_length_damage_and_plague_deaths(self):
        def dealt(when: int, amount: int) -> dict:
            rec = snap(when, (ARCANE, 4356.0, 3230.0))
            rec["u"][0][pp.DEALT] = amount
            return rec

        third = [hit(220000, BULWARK, 0, PUTRICIDE, 1), dealt(220000, 1000), dealt(260000, 4001000)]
        self.assertEqual(pp.guide_last_phase(load(pull() + third)),
                         ("pass", "40 s from his first swing, the raid's damage 100.0k a second; 0 death(s) to Unbound "
                                  "Plague"))
        dead = {"t": 230000, "e": "death", "g": MEND, "killer": PUTRICIDE,
                "rewind": [[-1000, PUTRICIDE, 0, 5000, 0, 40.0], [0, PUTRICIDE, 72856, 9000, 0, 0.0]]}
        self.assertEqual(pp.guide_last_phase(load(pull() + third + [dead])),
                         ("FAIL", "40 s from his first swing, the raid's damage 100.0k a second; 1 death(s) to Unbound "
                                  "Plague"))
        self.assertEqual(pp.guide_last_phase(load(pull(diff=1) + third)),
                         ("n/a", "40 s from his first swing, the raid's damage 100.0k a second; normal mode: no Unbound "
                                 "Plague"))
        self.assertEqual(pp.guide_last_phase(load(pull())), ("n/a", "no swing of his from 10 s after 35%"))

    def test_bloodlust_waits_out_the_tear_gas(self):
        gas = [aura(204000, SHIV, 71615, PUTRICIDE), aura(222000, SHIV, 71615, PUTRICIDE, removed=1)]
        early = pull(diff=1) + gas + [cast(201000, MEND, 2825)]
        self.assertEqual(pp.guide_lust(load(early)),
                         ("FAIL", "first Bloodlust 1.0 s after 35%, Tear Gas over 22.0 s after it"))
        late = pull(diff=1) + gas + [cast(223000, MEND, 2825)]
        self.assertEqual(pp.guide_lust(load(late)),
                         ("pass", "first Bloodlust 23.0 s after 35%, Tear Gas over 22.0 s after it"))
        self.assertEqual(pp.guide_lust(load(pull())), ("n/a", "heroic: no Tear Gas"))
        self.assertEqual(pp.guide_lust(load(pull(diff=1))), ("n/a", "no Bloodlust or Heroism cast"))

    def test_eruption_bare_while_divine_sacrifice_was_ready(self):
        records = with_class(pull(), MEND, pp.CLASS_PALADIN)
        self.assertEqual(pp.guide_eruption_cover(load(records)), ("n/a", "no paladin bot with Divine Guardian seen"))
        records.append(note(31000, MEND, "pp.cover", "2"))
        self.assertEqual(pp.guide_eruption_cover(load(records)),
                         ("FAIL", "0 of 1 eruption(s) under Divine Guardian, 1 bare with a Divine Sacrifice ready "
                                  "within 26 yd"))
        guarded = records + [aura(34000, MEND, 70940, MEND), aura(40000, MEND, 70940, MEND, removed=1)]
        self.assertEqual(pp.guide_eruption_cover(load(guarded)),
                         ("pass", "1 of 1 eruption(s) under Divine Guardian, 0 bare with a Divine Sacrifice ready "
                                  "within 26 yd"))

    def test_eruption_not_bare_when_divine_sacrifice_was_out_of_reach(self):
        records = with_class(pull(), MEND, pp.CLASS_PALADIN) + [note(31000, MEND, "pp.cover", "2")]
        cooling = records + [{"t": 10000, "e": "cast", "s": MEND, "sp": 64205, "tgt": MEND}]
        away = records + [snap(35000, (ARCANE, 4356.0, 3200.0), (MEND, 4356.0, 3240.0))]
        driving = records + [note(33000, 0, "pp.driver", str(MEND))]
        for case in (cooling, away, driving):
            self.assertEqual(pp.guide_eruption_cover(load(case)),
                             ("pass", "0 of 1 eruption(s) under Divine Guardian, 0 bare with a Divine Sacrifice "
                                      "ready within 26 yd"))

    def test_phase_three_cover_from_three_stacks(self):
        records = with_class(pull(), MEND, pp.CLASS_PALADIN) + [aura(225000, BULWARK, 72463, PUTRICIDE, stacks=3)]
        self.assertEqual(pp.guide_p3_covers(load(records)),
                         ("FAIL", "from 3 stacks at 3:45.000: Divine Sacrifice 0, Aura Mastery 0"))
        records.append({"t": 226000, "e": "cast", "s": MEND, "sp": 64205, "tgt": MEND})
        self.assertEqual(pp.guide_p3_covers(load(records)),
                         ("pass", "from 3 stacks at 3:45.000: Divine Sacrifice 1, Aura Mastery 0"))

    def test_holder_death_fails_the_heals(self):
        records = pull() + [{"t": 245000, "e": "death", "g": AEGIS}, note(241000, MEND, "pp.healfirst", str(AEGIS)),
                            note(151000, ARCANE, "pp.healfirst", str(ARKOS))]
        self.assertEqual(pp.guide_holder_heal(load(records)),
                         ("FAIL", "1 of 3 holding(s) ended in a death; 1 healer(s) put a holder first"))

    def test_kiter_death_under_a_slowed_cloud_fails_the_heals(self):
        records = pull() + [note(151000, MEND, "pp.healfirst", str(ARKOS)),
                            note(241000, ARCANE, "pp.healfirst", str(AEGIS))]
        self.assertEqual(pp.guide_kiter_heal(load(records)),
                         ("pass", "0 of 1 slowed bloat(s) ended in the kiter's death, 1 death(s) under an unslowed "
                                  "cloud; 1 healer(s) put a kiter first"))
        records.append({"t": 150500, "e": "cast", "s": ABOMINATION, "sp": 72457, "tgt": CLOUD})
        self.assertEqual(pp.guide_kiter_heal(load(records)),
                         ("FAIL", "1 of 2 slowed bloat(s) ended in the kiter's death, 0 death(s) under an unslowed "
                                  "cloud; 1 healer(s) put a kiter first"))
        alive = [rec for rec in records if rec.get("e") != "death"]
        self.assertEqual(pp.guide_kiter_heal(load(alive)),
                         ("pass", "0 of 2 slowed bloat(s) ended in the kiter's death, 0 death(s) under an unslowed "
                                  "cloud; 1 healer(s) put a kiter first"))

    def test_abomination_puddle_damage_off_its_meal_fails(self):
        records = puddled()
        self.assertEqual(pp.puddle_wear(load(records)), (9000, 0, 2000))
        self.assertEqual(pp.guide_abom_puddles(load(records)),
                         ("FAIL", "18% of its 11.0k Slime Puddle damage from puddles it wasn't eating, 0% from one "
                                  "overlapping its meal past every eating spot"))
        self.assertEqual(pp.guide_abom_puddles(load([rec for rec in records if rec.get("t") != 10000])),
                         ("pass", "0% of its 9.0k Slime Puddle damage from puddles it wasn't eating, 0% from one "
                                  "overlapping its meal past every eating spot"))

    def test_a_puddle_covering_every_eating_spot_is_not_stray(self):
        other = CREATURE | 804

        def twinned(other_x: float) -> list[dict]:
            return [rec for rec in puddled() if rec.get("t") != 10000] + [
                {"t": 1, "e": "unit", "g": other, "en": 37690, "n": "Growing Ooze Puddle"},
                snap(5000, (PUDDLE, 4356.0, 3230.0), (other, other_x, 3230.0)),
                hit(8500, ABOMINATION, 72869, other, 2000)]
        self.assertEqual(pp.puddle_wear(load(twinned(4357.0))), (9000, 2000, 0))
        self.assertEqual(pp.puddle_wear(load(twinned(4362.0))), (9000, 0, 2000))

    def test_pets_sent_on_the_erupting_ooze(self):
        records = with_class(pull(), ARCANE, pp.CLASS_HUNTER)
        self.assertEqual(pp.guide_pets(load(records)), ("FAIL", "pets sent on 0 of 1 erupting ooze(s)"))
        records.append(note(33000, ARCANE, "pp.pet", str(OOZE)))
        self.assertEqual(pp.guide_pets(load(records)), ("pass", "pets sent on 1 of 1 erupting ooze(s)"))

    def test_boosts_only_with_the_cloud_close(self):
        def kite(cloud_y: float) -> list[dict]:
            return pull() + [snap(70050, (SHIV, 4356.0, 3200.0), (CLOUD, 4356.0, cloud_y)),
                             aura(70100, SHIV, pp.NITRO, SHIV)]
        self.assertEqual(pp.guide_boosts(load(kite(3214.0))), ("pass", "1 use(s): 1 close, 0 farther, 0 off a kite"))
        self.assertEqual(pp.guide_boosts(load(kite(3230.0))),
                         ("FAIL", "1 use(s): 0 close, 1 farther, the farther a median 30 yd off, 0 off a kite"))
        self.assertEqual(pp.guide_boosts(load(kite(3214.0) + [aura(31000, MEND, pp.SPRINT[-1], MEND)])),
                         ("FAIL", "2 use(s): 1 close, 0 farther, 1 off a kite"))
        self.assertEqual(pp.guide_boosts(load(pull())), ("n/a", "no Nitro Boosts, Sprint or Dash used"))

    def test_open_gate_keeps_the_dealers_on_him_to_83(self):
        def dealing(when: int, pct: float, dealt: int, target: int) -> dict:
            rec = snap(when, (PUTRICIDE, 4356.0, 3240.0), (ARCANE, 4356.0, 3220.0), (SHIV, 4356.0, 3237.0))
            rec["u"][0][pp.HEALTH] = pct
            for row in rec["u"][1:]:
                row[pp.TARGET], row[pp.DEALT] = target, dealt
            return rec

        def gate(target: int) -> list[dict]:
            return pull() + [dealing(10000, 83.8, 0, target), dealing(10500, 83.5, 1000, target),
                             dealing(11000, 83.2, 2000, target), dealing(11500, 82.9, 3000, target)]
        slash = {"t": 10200, "e": "cast", "s": ABOMINATION, "sp": 70542, "tgt": PUTRICIDE}
        self.assertEqual(pp.guide_open(load(gate(PUTRICIDE) + [slash])),
                         ("pass", "damage dealer bots hitting him in 100% of 1.5 s at 83-84% with no add up; "
                                  "1 slash(es) on him"))
        self.assertEqual(pp.guide_open(load(gate(0))),
                         ("FAIL", "damage dealer bots hitting him in 0% of 1.5 s at 83-84% with no add up; "
                                  "0 slash(es) on him"))
        self.assertEqual(pp.guide_open(load(pull(diff=1))), ("n/a", "normal has no phase 1 gate"))

    def test_rejuvenation_kept_on_the_ridden_abomination(self):
        def ridden(when: int) -> dict:
            rec = riding(when)
            rec["u"][0][13] = 50.0
            return rec

        def rejuv(when: int) -> dict:
            return {"t": when, "e": "cast", "s": MEND, "sp": 48441, "tgt": ABOMINATION}
        records = with_class(pull(), MEND, pp.CLASS_DRUID) + [
            {"t": 1, "e": "unit", "g": ABOMINATION, "en": 38285, "n": "Mutated Abomination"},
            ridden(10000), ridden(20000), ridden(30000), rejuv(9000)]
        self.assertEqual(pp.guide_rejuv(load(records)),
                         ("FAIL", "Rejuvenation on it in 66% of its ridden snapshots under 92 energy, 1 cast(s)"))
        self.assertEqual(pp.guide_rejuv(load(records + [rejuv(25000)])),
                         ("pass", "Rejuvenation on it in 100% of its ridden snapshots under 92 energy, 2 cast(s)"))
        self.assertEqual(pp.guide_rejuv(load(pull())), ("n/a", "no restoration druid bot"))

    def test_circle_placed_before_the_pull(self):
        records = with_class(pull(), ARCANE, pp.CLASS_WARLOCK)
        self.assertEqual(pp.guide_circle(load(records)), ("n/a", "pp.circle not written"))
        self.assertEqual(pp.guide_circle(load(records + [note(500, ARCANE, "pp.circle", "0")])),
                         ("FAIL", "0 of 1 warlock bot(s) with a circle at the pull, 0 summoned in phase 3"))
        resummon = {"t": 210000, "e": "cast", "s": ARCANE, "sp": 48018}
        self.assertEqual(pp.guide_circle(load(records + [note(500, ARCANE, "pp.circle", "1"), resummon])),
                         ("pass", "1 of 1 warlock bot(s) with a circle at the pull, 1 summoned in phase 3"))
        self.assertEqual(pp.guide_circle(load(pull())), ("n/a", "no warlock bot"))

    def test_kite_caught_above_two_stacks_fails(self):
        self.assertEqual(pp.guide_kites(load(pull())),
                         ("FAIL", "1 of 2 chase(s) caught above 2 stacks, 1 never slowed: 2:30.000 at 8, 1 died"))
        records = [rec for rec in pull() if rec.get("sp") != 70701 and rec.get("e") != "death"]
        self.assertEqual(pp.guide_kites(load(records)), ("pass", "0 of 2 chase(s) caught above 2 stacks"))

    def test_kiters_keep_their_way(self):
        self.assertEqual(pp.guide_kite_turns(load(pull())),
                         ("pass", "2 of 2 chase(s) with no leg turned back, 0 turned in all, 1 slowed kiter(s) boxed "
                                  "in"))
        back = [{**walk(when, ARKOS, "icc putricide kite"), "x": x, "y": 3230.0}
                for when, x in ((150100, 4360.0), (150300, 4350.0))]
        self.assertEqual(pp.guide_kite_turns(load(chased() + back))[0], "FAIL")

    def test_soulstoned_carrier_never_passes(self):
        stoned = [note(40050, ARCANE, "pp.stoner", str(ARKOS)), aura(40050, ARCANE, 47883, ARKOS)]
        self.assertEqual(pp.guide_soulstone(load(pull() + stoned)),
                         ("FAIL", "1 of 3 carrier(s) soulstoned, 1 passed it on, 0 died"))
        records = [rec for rec in pull() if rec.get("txt") != "pass"] + stoned
        self.assertEqual(pp.guide_soulstone(load(records)),
                         ("pass", "1 of 3 carrier(s) soulstoned, 0 passed it on, 0 died"))

    def test_share_under_hand(self):
        self.assertEqual(pp.guide_hand(load(guided())),
                         ("pass", "1 of 1 share taunt(s) under Hand of Protection, 0 bare while a paladin bot had "
                                  "cast none in 5 min"))

    def test_bare_share_fails_only_with_a_free_hand(self):
        bare = ("FAIL", "0 of 1 share taunt(s) under Hand of Protection, 1 bare while a paladin bot had cast none "
                        "in 5 min")
        excused = ("pass", "0 of 1 share taunt(s) under Hand of Protection, 0 bare while a paladin bot had cast "
                           "none in 5 min")
        self.assertEqual(pp.guide_hand(load(unhanded())), bare)
        self.assertEqual(pp.guide_hand(load(unhanded() + [aura(200000, SHIV, 61987, SHIV)])), excused)
        self.assertEqual(pp.guide_hand(load(unhanded() + [hand(100000, MEND, AEGIS)])), excused)
        self.assertEqual(pp.guide_hand(load(unhanded() + [{"t": 240000, "e": "death", "g": MEND}])), excused)

    def test_rooted_hunter_feigns(self):
        self.assertEqual(pp.guide_feign(load(guided())),
                         ("pass", "1 of 1 rooted hunter(s) feigned; 1 eruption(s) on a hunter, 0 with no Feign Death "
                                  "in the 30 s before"))

    def test_eruption_on_a_hunter_without_feign_fails(self):
        records = [rec for rec in guided() if rec.get("sp") != 5384]
        self.assertEqual(pp.guide_feign(load(records)),
                         ("FAIL", "0 of 1 rooted hunter(s) feigned; 1 eruption(s) on a hunter, 1 with no Feign Death "
                                  "in the 30 s before"))

    def test_eruption_on_landing_leaves_the_hunter_no_time(self):
        records = [dict(rec, t=35700) if rec.get("e") == "aura" and rec.get("sp") == 72836 and not rec.get("r")
                   else rec for rec in guided() if rec.get("sp") != 5384]
        self.assertEqual(pp.guide_feign(load(records)),
                         ("pass", "0 of 1 rooted hunter(s) feigned; 0 eruption(s) on a hunter, 0 with no Feign Death "
                                  "in the 30 s before"))

    def test_rooted_mage_with_the_ooze_close_stays(self):
        self.assertEqual(pp.guide_blink(load(with_class(pull(), ARCANE, pp.CLASS_MAGE))),
                         ("n/a", "no mage or warlock bot rooted with its ooze 15+ yd off"))

    def test_rooted_mage_blinks_away_from_a_far_ooze(self):
        def rooted(landing: float, *extra: dict) -> list[dict]:
            records = [rec for rec in pull() if rec["e"] != "snap"] + [
                snap(29900, (ARCANE, 4356.0, 3200.0), (OOZE, 4356.0, 3220.0)),
                snap(30500, (ARCANE, 4356.0, 3200.0), (OOZE, 4356.0, 3218.0)),
                snap(31500, (ARCANE, 4356.0, landing), (OOZE, 4356.0, 3214.0)), *extra]
            return with_class(records, ARCANE, pp.CLASS_MAGE)

        blink = cast(31000, ARCANE, 1953)
        self.assertEqual(pp.guide_blink(load(rooted(3200.0))),
                         ("FAIL", "0 of 1 rooted mage or warlock bot(s) with the ooze 15+ yd off blinked or "
                                  "teleported, 0 landing farther from it; 1 mage(s) with Blink free stayed, 0 with no "
                                  "landing in the room"))
        self.assertEqual(pp.guide_blink(load(rooted(3180.0, blink))),
                         ("pass", "1 of 1 rooted mage or warlock bot(s) with the ooze 15+ yd off blinked or "
                                  "teleported, 1 landing farther from it; 0 mage(s) with Blink free stayed, 0 with no "
                                  "landing in the room"))
        self.assertEqual(pp.guide_blink(load(rooted(3210.0, blink))),
                         ("FAIL", "1 of 1 rooted mage or warlock bot(s) with the ooze 15+ yd off blinked or "
                                  "teleported, 0 landing farther from it; 0 mage(s) with Blink free stayed, 0 with no "
                                  "landing in the room"))
        self.assertEqual(pp.guide_blink(load(rooted(3200.0, dict(blink, t=20000)))),
                         ("pass", "0 of 1 rooted mage or warlock bot(s) with the ooze 15+ yd off blinked or "
                                  "teleported, 0 landing farther from it; 0 mage(s) with Blink free stayed, 0 with no "
                                  "landing in the room"))

    def test_rooted_mage_at_the_wall_has_no_landing(self):
        records = [rec for rec in pull() if rec["e"] != "snap"] + [
            snap(29900, (ARCANE, 4356.0, 3172.0), (OOZE, 4356.0, 3192.0))]
        self.assertEqual(pp.guide_blink(load(with_class(records, ARCANE, pp.CLASS_MAGE))),
                         ("pass", "0 of 1 rooted mage or warlock bot(s) with the ooze 15+ yd off blinked or "
                                  "teleported, 0 landing farther from it; 0 mage(s) with Blink free stayed, 1 with no "
                                  "landing in the room"))

    def test_blink_landings_fan_out_to_a_right_angle(self):
        self.assertTrue(pp.blink_landing((4356.0, 3200.0), (4356.0, 3220.0)))
        self.assertTrue(pp.blink_landing((4356.64, 3180.0), (4356.64, 3200.0)))
        self.assertFalse(pp.blink_landing((4356.0, 3172.0), (4356.0, 3192.0)))

    def test_share_under_pain_suppression(self):
        records = with_class(unhanded(), MEND, pp.CLASS_PRIEST)
        self.assertEqual(pp.guide_pain(load(records)), ("n/a", "no priest bot cast Pain Suppression or Penance"))
        bare = ("FAIL", "0 of 1 share taunt(s) under Pain Suppression or a hand, 1 bare while a priest bot had cast "
                        "no Pain Suppression in 3 min")
        self.assertEqual(pp.guide_pain(load(records + [cast(50000, MEND, 33206)])), bare)
        self.assertEqual(pp.guide_pain(load(records + [cast(30000, MEND, 53007)])), bare)
        self.assertEqual(pp.guide_pain(load(records + [cast(100000, MEND, 33206)])),
                         ("pass", "0 of 1 share taunt(s) under Pain Suppression or a hand, 0 bare while a priest bot "
                                  "had cast no Pain Suppression in 3 min"))
        covered = records + [cast(247000, MEND, 33206), aura(247000, SHIV, 33206, MEND),
                             aura(255000, SHIV, 33206, MEND, removed=1)]
        self.assertEqual(pp.guide_pain(load(covered)),
                         ("pass", "1 of 1 share taunt(s) under Pain Suppression or a hand, 0 bare while a priest bot "
                                  "had cast no Pain Suppression in 3 min"))

    def test_receivers_skip_normal(self):
        self.assertEqual(pp.guide_receivers(load(pull(diff=1))), ("n/a", "normal mode: no Unbound Plague"))

    def test_guide_stays_out_of_the_summary(self):
        self.assertNotIn("guide", pp.SUMMARY)


class Changes(unittest.TestCase):
    """The lines numbered 422, each poolable over a window."""

    def test_own_stretches_leave_out_a_kiter_a_rider_and_the_thrown(self):
        steps = [snap(when, (MEND, 4356.0 + (when - 36000) / 100, 3201.0), (ARCANE, 4356.0, 3200.0))
                 for when in (36500, 37500, 38500, 39500)]
        rows = [(gap.part, gap.when, gap.ms, round(gap.yards, 1), gap.row[0])
                for gap in pp.own_stretches(load(pull() + steps), ("heal",))]
        self.assertEqual(rows, [("P1", 30500, 600, 7.0, MEND), ("P1", 38500, 1000, 10.0, MEND),
                                ("P1", 39500, 1000, 10.0, MEND)])
        bloated = pull() + [snap(71000, (SHIV, 4356.0, 3200.0)), snap(72000, (SHIV, 4366.0, 3200.0))]
        self.assertEqual(pp.own_stretches(load(bloated), ("melee",)), [])
        records = pull() + [{"t": 1, "e": "unit", "g": ABOMINATION, "en": 38285, "n": "Mutated Abomination"},
                            riding(10000, (SHIV, 4356.0, 3230.0)), riding(11000, (SHIV, 4356.0, 3230.0))]
        self.assertEqual(pp.own_stretches(load(records), ("melee",)), [])

    def test_the_gate_pools_its_crossings(self):
        counts = pp.gate_counts(load(guided())) + pp.gate_counts(load(pull())) + pp.gate_counts(load(pull(diff=1)))
        self.assertEqual(pp.gate_text(counts), "80% 1 of 2, 35% 1 of 3 crossing(s) with an add up or an experiment "
                                               "landing; held 1 s and 0.0% of his health a pull")
        self.assertEqual(pp.gate_counts(load(pull()[:6])), {})

    def test_the_raid_stands_by_its_home_point_in_a_heroic_transition(self):
        def raid(when: int, x: float) -> dict:
            return snap(when, (ARCANE, 4364.6, 3225.6), (MEND, x, 3225.6), (BULWARK, 4356.6, 3265.6))

        swings = [hit(120000, BULWARK, 0, PUTRICIDE, 1), hit(240000, BULWARK, 0, PUTRICIDE, 1)]
        back = snap(245000, (PUTRICIDE, 4356.2, 3262.9), (BULWARK, 4356.6, 3265.6), (MEND, 4356.6, 3225.7))
        back["u"][0][pp.TARGET] = BULWARK
        records = pull() + swings + [raid(94000, 4384.6), raid(95000, 4394.6), raid(96000, 4384.6), back]
        counts = pp.home_counts(load(records))
        self.assertEqual((counts["80%", "ms"], counts["80%", "home"]), (4000, 2000))
        self.assertEqual(pp.home_text(counts),
                         "80% 50% of their time within 14 yd of it, ranged / healers 0 / 600 yd a minute; 1.0 of 1.0 "
                         "healers within 40 yd of his tank in his first 10 s back at 35%")
        self.assertFalse(pp.home_good(counts))
        self.assertTrue(pp.home_good(pp.home_counts(load(pull() + swings + [raid(94000, 4370.0), raid(96000, 4370.0)]))))
        self.assertEqual(pp.home_counts(load(pull(diff=1) + swings + [raid(94000, 4384.6), raid(96000, 4384.6)])), {})

    def test_eruptions_on_few_players_and_late_sharers_count_by_raid_size(self):
        shared = pull(diff=2) + [hit(36003, SHIV, 72625, OOZE, 7000), hit(36004, BULWARK, 72625, OOZE, 7000)]
        self.assertEqual(pp.share_counts(load(shared)), {"P1": 1, ("P1", "few"): 0, "called": 2, "late": 0})
        self.assertTrue(pp.share_good(pp.share_counts(load(shared))))
        self.assertEqual(pp.share_counts(load(pull(diff=2)))["P1", "few"], 1)
        late = [rec for rec in shared if not (rec["e"] == "dmg" and rec["d"] == AEGIS)]
        self.assertEqual(pp.share_text(pp.share_counts(load(late))),
                         "P1 1 of 1 eruption(s) on 9 players or fewer (4 in a 10-player raid); 1 of 2 called sharer(s) "
                         "not hit")
        self.assertFalse(pp.share_good(pp.share_counts(load(late))))

    def test_new_places_a_minute_leave_the_transitions_out(self):
        steps = [snap(when, (ARCANE, 4356.0, 3200.0)) for when in range(50000, 71000, 1000)]
        picks = [note(51000, ARCANE, "pp.place", "reach 8 #1"), note(95000, ARCANE, "pp.place", "home 20 #2")]
        plagued = {"t": 40000, "e": "death", "g": MEND, "killer": PUTRICIDE, "rewind": [[40000, PUTRICIDE, 72856, 9000]]}
        records = [rec for rec in pull() if rec["e"] != "snap"] + steps + [*picks, plagued]
        counts = pp.place_counts(load(records))
        self.assertEqual(pp.place_text(counts), "3.0 new place(s) and 0 yd a bot-minute in the phases (reach 1); 1 "
                                                "death(s) to Unbound Plague in 1 pull(s)")
        self.assertTrue(pp.place_good(counts))
        more = records + [note(60000, ARCANE, "pp.place", "spread 5 #3")]
        self.assertFalse(pp.place_good(pp.place_counts(load(more))))
        self.assertEqual(pp.place_counts(load(pull()[:6])), {})
        frozen = [rec for rec in pull() if rec["e"] != "snap"] + picks
        self.assertEqual(pp.place_counts(load(frozen)), {})

    def test_only_the_walk_home_in_a_heroic_transition_is_a_job(self):
        picks = [note(51000, ARCANE, "pp.place", "reach 8 #1"), note(95000, ARCANE, "pp.place", "home 20 #2")]
        trace = load(pull() + picks)
        parts = {name: (start, stop) for name, start, stop in pp.pull_parts(trace)}
        self.assertTrue(parts["80%"][0] <= 95000 < parts["80%"][1])
        job = pp.walk_job_of(trace)

        def walk(when: int, rule: str = pp.STAND_WALK, guid: int = ARCANE) -> types.SimpleNamespace:
            return types.SimpleNamespace(guid=guid, rule=rule, start=when)

        self.assertTrue(job(walk(94800)))
        for other in (walk(94000), walk(parts["P3"][0]), walk(95000, pp.DODGE_WALK), walk(95000, guid=MEND)):
            self.assertIsNone(job(other))

    def test_melee_walks_slime_time_and_the_wait_for_the_ooze(self):
        def at(when: int, x: float, *others: tuple[int, float, float]) -> dict:
            return snap(when, (SHIV, x, 3206.6), *others)

        records = [rec for rec in pull() if rec["e"] != "snap"] + [
            hit(120000, BULWARK, 0, PUTRICIDE, 1), at(94000, 4375.0), at(95000, 4375.0, (OOZE, 4380.4, 3206.6)),
            at(130000, 4356.0), at(131000, 4358.0), at(132000, 4360.0, (PUDDLE, 4364.0, 3206.6))]
        counts = pp.melee_counts(load(records))
        self.assertEqual(pp.melee_text(counts), "P2 120 yd a minute, 30.0 s a minute in a slime, 1 of 1 within 10 yd of "
                                                "the ooze as a transition's first appears")
        self.assertTrue(pp.melee_good(counts))
        away = [rec if rec["t"] != 95000 else at(95000, 4360.0, (OOZE, 4380.4, 3206.6)) for rec in records[1:]]
        self.assertFalse(pp.melee_good(pp.melee_counts(load(records[:1] + away))))

    def test_a_stand_walk_counts_its_own_casts_and_the_steps_away_from_him(self):
        def at(when: int, melee_x: float, ranged_x: float) -> dict:
            rec = snap(when, (PUTRICIDE, 4356.0, 3200.0), (SHIV, melee_x, 3200.0), (ARCANE, ranged_x, 3230.0))
            rec["u"][1][pp.TARGET] = PUTRICIDE
            return rec

        def walked(*casts: dict, by: str = "icc putricide stand", yards: float = 3.0) -> list[dict]:
            quiet = [rec for rec in pull() if rec["e"] not in ("snap", "move", "cast")]
            steps = [at(50000 + 500 * step, 4356.0 - 11.0 + yards * step, 4340.0 + yards * step) for step in range(8)]
            return quiet + [walk(49900, SHIV, by), walk(49900, ARCANE, by), *steps, *casts]

        own = [cast(51200, SHIV, 1), cast(51700, SHIV, 1), cast(50100, SHIV, 1), cast(51600, ARCANE, 1)]
        counts = pp.stride_counts(load(walked(*own, cast(51300, SHIV, 1) | {"tr": 1})))
        self.assertEqual(counts, {("melee", "ms"): 1500, ("melee", "casts"): 2, ("ranged", "ms"): 1500,
                                  ("ranged", "casts"): 1})
        self.assertTrue(pp.stride_text(counts).startswith("melee 1.33 casts a second over 2 s, ranged 0.67 casts"))
        self.assertEqual(pp.away_counts(load(walked())), {"pulls": 1, "away": 2000})
        self.assertTrue(pp.away_text(pp.away_counts(load(walked()))).startswith("2 bot-seconds a pull"))
        self.assertEqual(pp.stand_steps(load(walked(by="icc putricide dodge"))), [])
        self.assertEqual(pp.stand_steps(load(walked(yards=0.2))), [])
        self.assertEqual(pp.away_counts(load(pull("festergut")[:1])), {})

    def test_slow_plague_passes_and_blasts_on_a_kiter(self):
        self.assertEqual(+pp.pass_counts(load(pull())),
                         {"pulls": 1, "passes": 1, "ms": 1000, "walks": 1})
        dead = {"t": 58000, "e": "death", "g": MEND, "killer": PUTRICIDE, "rewind": [[58000, PUTRICIDE, 72856, 9000]]}
        late = [rec for rec in pull() if not (rec["e"] == "aura" and rec["d"] == MEND and rec.get("r"))] + [
            note(50000, MEND, "pp.plague", "pass"), aura(65000, MEND, 72856, PUTRICIDE, removed=1), dead]
        counts = pp.pass_counts(load(late))
        self.assertEqual(+counts, {"pulls": 1, "passes": 2, "ms": 16000, "slow": 1, "long": 1, "walks": 1, "dead": 1})
        self.assertTrue(pp.pass_text(counts).startswith(
            "1 of 2 over 5 s, 8.0 s each, 1 walk(s) in by a receiver, 1 carrier(s) over 14 s; 1 death(s) to Unbound"))
        self.assertEqual(pp.pass_counts(load(pull(diff=1))), {})
        blasted = pull() + [hit(80000, SHIV, 72621, OOZE, 20000), hit(95000, SHIV, 72621, OOZE, 20000)]
        self.assertEqual(pp.blast_counts(load(blasted)), {"chases": 2, "hit": 1})
        self.assertTrue(pp.blast_text(pp.blast_counts(load(blasted))).startswith("1 of 2 chase(s)"))

    def test_he_stays_until_forced(self):
        drowned = {"t": 250000, "e": "death", "g": BULWARK, "killer": PUDDLE,
                   "rewind": [[250000, PUDDLE, 72869, 9000]]}
        records = [rec for rec in pull() if rec["e"] != "snap"] + [
            hit(120000, BULWARK, 0, PUTRICIDE, 1), hit(240000, BULWARK, 0, PUTRICIDE, 1), drowned,
            snap(130000, (PUTRICIDE, 4390.0, 3213.0)), snap(131000, (PUTRICIDE, 4391.0, 3213.0)),
            note(130500, 0, "pp.hold", "4391.0,3213.0"),
            snap(241000, (PUTRICIDE, 4356.0, 3262.0)), snap(242000, (PUTRICIDE, 4356.0, 3260.0))]
        counts = pp.parked_counts(load(records))
        self.assertEqual(pp.parked_text(counts), "P2 60 yd and 60.0 new spot(s) a minute, P3 120 yd and 0.0 new spot(s) a "
                                                 "minute; 1 tank(s) or melee dead to a slime in phase 3")
        self.assertFalse(pp.parked_good(counts))
        self.assertTrue(pp.parked_good(pp.parked_counts(load([rec for rec in records if rec.get("t") != 242000]))))

    def test_the_saved_slime_is_kept_small_in_phase_two(self):
        def abom(when: int, x: float) -> dict:
            row = snap(when, (ABOMINATION, x, 3230.0), (PUDDLE, 4356.0, 3232.0))
            row["u"][0][12] = pp.ENERGY
            return row

        base = [rec for rec in pull() if rec["e"] != "snap"] + [
            {"t": 1, "e": "unit", "g": ABOMINATION, "en": 38285, "n": "Mutated Abomination"},
            hit(120000, BULWARK, 0, PUTRICIDE, 1), note(116000, 0, "pp.reserve", str(PUDDLE)), abom(115000, 4356.0),
            cast(119000, ABOMINATION, 72527)]
        near = base + [cast(when, ABOMINATION, 72527) for when in (121000, 122000)] + [abom(123000, 4356.0)]
        self.assertEqual(pp.slime_counts(load(near)), {"bites": 2, "reached": 2, ("yards", 4): 1})
        line = next(row for row in pp.guide_rows(load(near)) if row[0] == pp.SAVED_SLIME.name)
        self.assertEqual(line[2:], ("pass", "100% of 2 bite(s) in phase 2 reached a slime; the saved one a median 4 yd"))
        far = base + [abom(120500, 4376.0), cast(121000, ABOMINATION, 72527), abom(180000, 4376.0)]
        line = next(row for row in pp.guide_rows(load(far)) if row[0] == pp.SAVED_SLIME.name)
        self.assertEqual(line[2:], ("FAIL", "0% of 1 bite(s) in phase 2 reached a slime; the saved one a median 6 yd"))

    def test_a_window_pools_the_pulls_its_reports_list(self):
        with tempfile.TemporaryDirectory() as folder:
            root = pathlib.Path(folder)
            names = [f"631_{index}_professor-putricide_{index}.ndjson" for index in (1, 2, 3)]
            for name, diff in zip(names, (3, 3, 1)):
                (root / name).write_text("".join(json.dumps(rec) + "\n" for rec in pull(diff=diff)), encoding="utf-8")
            (root / names[2]).unlink()
            report = root / "w1.md"
            report.write_text("".join(f"| {index} | x ({comp}) | {name} |\n"
                                      for index, (comp, name) in enumerate(zip("ABA", names))), encoding="utf-8")
            with mock.patch.object(pp, "ProcessPoolExecutor", ThreadPoolExecutor):
                out = printed(pp.show_window, ["--window", "--traces", folder, str(report)])
        self.assertIn("2 of 3 pulls read\n\n  25H: 2 pull(s)\n    --guide fails  ", out)
        self.assertIn("abomination rides 2/2", out)
        self.assertIn("\n  25H A: 1 pull(s)\n", out)
        self.assertIn("\n  25H B: 1 pull(s)\n", out)
        for pool in pp.POOLS:
            self.assertEqual(out.count(f"    {pool.name}  "), 3)


def ahead_pull(fallen: int = 0) -> list[dict]:
    """Phase 3 from 200 s: his swing at 210.8 s with a heal ahead under way and one at 212 s with none, then Bulwark
    dead to him from 80% in two swings; `fallen` more bots die to an ooze before those."""
    def swing(when: int, size: int, health: float, over: int = 0) -> dict:
        return {**hit(when, BULWARK, 0, PUTRICIDE, size, hp=health), "ok": over}

    def death(when: int, guid: int, killer: int) -> dict:
        return {"t": when, "e": "death", "g": guid, "killer": killer, "x": 0, "y": 0, "z": 0, "blow": [killer, 9000],
                "rewind": []}

    others = (ARKOS, ARCANE, SHIV)
    snaps = [{"t": when, "e": "snap", "u": [[guid, 0.0, 0.0, 389.4, 0.0, 80.0, 300.0 - when / 1000, 0]
                                            for guid in (BULWARK, AEGIS, MEND, *others)]}
             for when in range(1000, 262000, 1000)]
    records = [*pull()[:3],
               *({"t": 1, "e": "unit", "g": guid, "n": name, "mhp": 40000} for guid, name, _, _ in ROSTER),
               {"t": 1, "e": "unit", "g": OOZE, "en": 37697, "n": "Volatile Ooze"},
               {"t": 1, "e": "spell", "sp": 48782, "n": "Holy Light"},
               {"t": 1, "e": "spell", "sp": 48825, "n": "Holy Shock"},
               note(100, BULWARK, "pp.phase", "1"), swing(150000, 20000, 60.0),
               note(200000, BULWARK, "pp.phase", "3"),
               note(210000, MEND, "pp.ahead", f"cast {BULWARK} by 1 size 20000 left 24"),
               {"t": 210000, "e": "cast", "s": MEND, "sp": 48782, "tgt": BULWARK, "ct": 1000},
               swing(210800, 20000, 100.0), note(211000, MEND, "pp.ahead", f"through {BULWARK}"),
               swing(212000, 12000, 50.0), hit(213000, BULWARK, 0, OOZE, 20000, hp=60.0),
               note(214000, MEND, "pp.spike", f"{BULWARK} with 48825 in 900 short 4000"),
               *(death(215000 + index, guid, OOZE) for index, guid in enumerate(others[:fallen])),
               swing(251000, 20000, 80.0), swing(252500, 12000, 30.0, over=1),
               death(252500, BULWARK, PUTRICIDE),
               {"t": 260000, "e": "end", "out": "kill"}, *snaps]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class HealsAhead(unittest.TestCase):
    def test_section(self):
        out = printed(pp.show_ahead, load(ahead_pull()))
        self.assertIn("heals ahead: 1 cast, 1.0 a minute; 1 through, 0 let go, 0 broken", out)
        self.assertIn("spike answers: Holy Shock 1; the tank a median 4k short", out)
        self.assertIn("to the first tank death, +52 s: a cast heal under way at 33% of his swings of 8k or more on a "
                      "tank (n 3), healer mana at +45/90 s 55/-%, 0 raid death(s)", out)
        self.assertIn("tanks dead within 4 s from 60% or more, the raid up: 1\n    +52.5 s Bulwark: 2 hits in 1.5 s", out)
        self.assertIn("tanks his swings killed, the raid up: 1 in 1 of 1 pulls; was ", out)
        self.assertIn("health a swing left a tank: lowest tenth 0%, lowest 0%, under 25% 2 (n 4); was ", out)

    def test_swings_with_a_third_of_the_raid_dead_are_left_out(self):
        out = printed(pp.show_ahead, load(ahead_pull(fallen=3)))
        self.assertIn("tanks dead within 4 s from 60% or more, the raid up: 0\n", out)
        self.assertIn("tanks his swings killed, the raid up: 0 in 0 of 1 pulls; was ", out)
        self.assertIn("(n 2); was ", out)

    def test_a_pull_without_phase_3_reads_empty(self):
        records = [rec for rec in ahead_pull() if (rec.get("k"), rec.get("txt")) != ("pp.phase", "3")]
        self.assertEqual(printed(pp.show_ahead, load(records)), "HEALS AHEAD\n")

    def test_a_window(self):
        with tempfile.TemporaryDirectory() as folder:
            root = pathlib.Path(folder)
            name = "631_1_professor-putricide_1.ndjson"
            (root / name).write_text("".join(json.dumps(rec) + "\n" for rec in ahead_pull()), encoding="utf-8")
            report = root / "w1.md"
            report.write_text(f"| 1 | x (A) | {name} |\n", encoding="utf-8")
            arguments = ["professor_putricide.py", "--ahead", "--window", "--traces", folder, str(report)]
            with mock.patch("raidobs.healing.ProcessPoolExecutor", ThreadPoolExecutor), \
                    mock.patch.object(sys, "argv", arguments):
                out = printed(pp.main)
        self.assertIn("PHASE 3 HEALS AHEAD over 1 of 1 pulls\n  a tank dead within 4 s from 60% or more, the raid up: "
                      "1 of 1 pulls, 1 deaths; ", out)
        self.assertIn(f"  kills 1 of 1; {pp.AHEAD_WAS['kills']}\n", out)
        self.assertIn(f"  tanks his swings killed, the raid up: 1 in 1 of 1 pulls; {pp.AHEAD_WAS['killed']}\n", out)
        self.assertIn("  A: 1 pulls, 1 with such a death, 1 kills\n", out)


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_raid(self):
        trace = Trace(FULL_V14)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            pp.show_banner(trace)
            for _, _, section in pp.SECTIONS:
                section(trace)
        self.assertIn("not an Icecrown Citadel trace", out.getvalue())
        self.assertEqual(out.getvalue().count("not a Professor Putricide pull"), len(pp.SECTIONS))


if __name__ == "__main__":
    unittest.main()

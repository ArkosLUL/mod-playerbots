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
ACTIONS = BOTOBS.parents[1] / "src/Ai/Raid/Uld/YoggSaron/Classes/YoggSaronActions.h"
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


def note(when: int, guid: int, key: str, text: str) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": text}


def survival_pull() -> list[dict]:
    """A tank dead at 80 s, after a shout at 70 s took his Guardian for 6 s."""
    taunter, turner, walker = REST[:3]
    records = yogg_pull(phase(0, 1), phase(30000, 2), phase(PHASE_3, 3)) + [
        note(25000, HEALER, "yogg.wave", "1"), note(35000, HEALER, "yogg.wave", "2"),
        note(40000, walker, "yogg.skullwalk", "6 1"),
        {"t": 40000, "e": "dmg", "s": 9, "d": walker, "sp": ys.SPELL_LUNATIC_GAZE_SKULL, "a": 500, "ok": 0},
        {"t": 45000, "e": "aura", "sp": ys.SPELL_SANITY, "d": walker, "s": walker, "st": 12},
        {"t": 50000, "e": "aura", "sp": ys.SPELL_INSANE, "d": walker, "s": walker},
        note(62000, turner, "yogg.earlyturn", "angled"), note(64000, turner, "yogg.earlyturn", "off"),
        {"t": 65000, "e": "cast", "s": YOGG, "sp": ys.SPELL_LUNATIC_GAZE_YOGG, "ct": 0},
        {"t": 66000, "e": "dmg", "s": YOGG, "d": taunter, "sp": ys.SPELL_LUNATIC_GAZE_HIT, "a": 500, "ok": 0},
        note(68000, taunter, "yogg.areaduty", f"cover {HEALER}"),
        note(68500, HEALER, "yogg.areacover", str(taunter)), note(70000, taunter, "yogg.areataunt", "start 2"),
        note(76000, taunter, "yogg.areataunt", "end")]
    for rec in records:
        if rec["e"] == "snap":
            victim = taunter if 70000 <= rec["t"] < 76000 else TANK
            rec["u"] = [*([*row, 0] for row in rec["u"]), [GUARDIAN, 0.0, 0.0, 0.0, 0.0, 95.0, 0.0, victim, 0]]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Survival(unittest.TestCase):
    def read(self, records: list[dict]) -> dict:
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "603_7_yogg-saron_1789800000.ndjson"
            path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
            return ys.survival_row(Trace(path))

    def test_a_pull_with_no_keeper_and_two_waves(self):
        row = self.read(survival_pull())
        self.assertEqual((row["kill"], row["waves"], row["keepers"]), (True, 2, []))
        self.assertEqual(row["charms"], [(50000, REST[2], 2, False)])
        self.assertEqual((row["walking"], row["standing"], row["walks"], row["low"]), (0, 1, [(6, 1)], 12))
        late = row["phase3"]
        self.assertEqual((late["gazes"], late["looks"]["ranged"], late["hits"]["ranged"]), (1, len(REST), 1))
        self.assertEqual(late["turns"], [(REST[1], "angled", 2000)])
        self.assertEqual((late["first_tank"], late["full"]), (20.0, 100.0))

    def test_an_area_taunt_and_the_hits_it_kept_off(self):
        late = self.read(survival_pull())["phase3"]
        run, = late["runs"]
        self.assertEqual((run["taunter"], run["protector"], run["lead"], run["taunted"]), (REST[0], HEALER, 1500, 2))
        self.assertAlmostEqual(run["avoided"], 6 * 3 / 14)
        self.assertEqual((run["landed"], run["left"], late["asked"]), (1, 10.0, 1))
        self.assertEqual((run["back"], run["lost"]), ((0, 0), 0))

    def test_the_guardians_a_taunt_hands_back(self):
        def own(*victims: int) -> list[list]:
            return [[when, GUARDIAN, 0.0, 0.0, 0.0, 0.0, 95.0, 0.0, victim, 0]
                    for when, victim in zip(range(75000, 79000, 500), victims)]

        rows = {1: own(7, 7, 7, 7, 5, 5, 5, 5), 2: own(7, 7, 7, 7, 9, 9, 9, 9), 3: own(5, 5, 5, 5, 5, 5, 5, 5)}
        self.assertEqual(ys.went_back(rows, 7, {5}, 76500), (1, 2))

    def test_what_each_portal_wave_took_off_the_brain(self):
        rows = [[when, 1, 0.0, 0.0, 0.0, 0.0, hp, 0.0, 0, 0] for when, hp in ((10, 100.0), (20, 76.0), (30, 55.0), (40, 30.5))]
        self.assertEqual(ys.brain_losses([5, 25, 35], rows, 45), [24.0, 21.0, 24.5])
        self.assertEqual(ys.brain_losses([5, 25], [], 45), [])

    def test_heroism_in_the_third_trip(self):
        rows = [[when, 1, 0.0, 0.0, 0.0, 0.0, hp, 0.0, 0, 0]
                for when, hp in ((10000, 100.0), (20000, 76.0), (30000, 55.0), (40000, 31.0), (50000, 29.0))]
        self.assertEqual(ys.brain_lust([5000, 25000, 35000], rows, [38000], 45000),
                         {"hp": 55.0, "cast": 3.0, "lost": 24.0, "fourth": False})
        self.assertEqual(ys.brain_lust([5000, 25000, 35000, 45000], rows, [48000], 55000),
                         {"hp": 55.0, "cast": None, "lost": 24.0, "fourth": True})
        self.assertIsNone(ys.brain_lust([5000, 25000], rows, [], 45000))
        lines = "\n".join(ys.survival_lines([{**self.read(yogg_pull(phase(0, 1), phase(30000, 2))),
                                              "lust": ys.brain_lust([5000, 25000, 35000], rows, [38000], 45000)}]))
        self.assertIn("Heroism in the third trip: 1 of the 1 pulls", lines)
        self.assertIn("the trip took 24% (n 1) with it, - without, and 0 needed a fourth", lines)

    def test_guardians_that_turn_from_a_tank_onto_a_raider(self):
        def own(*victims: int) -> list[list]:
            return [[when, GUARDIAN, 0.0, 0.0, 0.0, 0.0, 95.0, 0.0, victim, 0]
                    for when, victim in zip(range(75000, 79000, 500), victims)]

        rows = {1: own(5, 5, 7, 7, 5, 8), 2: own(7, 0, 5, 0, 7), 3: own(5, 6, 5)}
        self.assertEqual(ys.tank_flips(rows, {5, 6}, {7, 8}, 0, 90000), [(76000, 1, 7), (77000, 2, 7), (77500, 1, 8)])
        self.assertEqual(ys.tank_flips(rows, {5, 6}, {7, 8}, 0, 77000), [(76000, 1, 7)])

    def test_the_threat_at_a_turn_leaves_out_an_area_taunt(self):
        taunter, turner = REST[:2]
        records = survival_pull() + [note(70100, taunter, "yogg.flip", f"{GUARDIAN} 90000 90000 5000"),
                                     note(78000, turner, "yogg.flip", f"{GUARDIAN} 15000 17000 3000")]
        row = self.read(sorted(records, key=lambda rec: rec.get("t", -1)))
        self.assertEqual((row["phase3"]["flips"], row["phase3"]["threats"]), ([], [(15000, 17000, 3000)]))
        lines = "\n".join(ys.survival_lines([row]))
        self.assertIn("a median 15k against 17k, under 19k in 100% of 1", lines)
        self.assertIn(ys.SURVIVAL_WAS["no Keeper"]["flips"], lines)

    def test_a_righteous_defense_and_whom_the_guardian_went_for_next(self):
        def track(x: float, *victims: int) -> list[list]:
            return [[when, GUARDIAN, x, 0.0, 0.0, 0.0, 95.0, 0.0, victim, 0]
                    for when, victim in zip(range(10000, 14000, 500), victims)]

        tank = {5: [[9000, 5, 0.0, 0.0, 0.0, 0.0, 90.0, 0.0, 0, 0]]}
        pile = {1: track(50.0, 7, 5, 5, 0, 7), 2: track(20.0, 7, 5, 5, 5, 5), 3: track(30.0, 7, 5, 6), 4: track(9.0, 5, 5)}
        self.assertEqual(ys.defense_runs([(10400, 5)], tank, pile, {5, 6}),
                         [(50.0, "raider"), (20.0, "stays"), (30.0, "tank")])

    def test_the_raids_saves_beside_a_button_that_only_adds_health(self):
        spans = {5: [(1000, 21000, "Last Stand"), (2000, 10000, "Pain Suppression"), (9000, 19000, "Guardian Spirit"),
                     (30000, 40000, "Hand of Sacrifice")], 7: [(1000, 9000, "Pain Suppression")]}
        self.assertEqual(ys.saves_over_health(spans, {5}, 1500), (1, 3))

    def test_an_army_and_the_guardians_on_its_ghouls(self):
        ghoul, knight = (1 << 32) | 9, REST[3]
        records = survival_pull() + [
            {"t": 77000, "e": "unit", "g": ghoul, "en": ys.NPC_ARMY_GHOUL, "n": "Army of the Dead Ghoul"},
            {"t": 77000, "e": "cast", "s": knight, "sp": ys.SPELL_ARMY_OF_THE_DEAD, "ct": 0}]
        for rec in records:
            if rec["e"] == "snap" and 82000 <= rec["t"] < 87000:
                rec["u"][-1][8 - 1] = ghoul
        army, = self.read(sorted(records, key=lambda rec: rec.get("t", -1)))["phase3"]["armies"]
        self.assertEqual((army["t"], army["knight"], army["peak"], army["held"]), (77000, knight, 1, 5.0))

    def test_the_dodges_on_the_platform(self):
        runner, caught, feared = REST[3:6]
        records = survival_pull() + [
            {"t": 40000, "e": "move", "g": runner, "by": ys.PLATFORM_DODGES[0], "ok": 1},
            {"t": 41000, "e": "aura", "sp": ys.SPELL_MALADY_JUMP, "d": feared, "s": caught},
            {"t": 45000, "e": "aura", "sp": ys.SPELL_MALADY_JUMP, "d": feared, "s": caught, "r": 1},
            *({"t": when, "e": "dmg", "s": YOGG, "d": caught, "sp": 63884, "a": 9000, "ok": 0}
              for when in (42000, 43000, 48000))]
        for rec in records:
            if rec["e"] == "snap":
                rec["u"] = [[*row, 0, 0, 0, 0][:12] for row in rec["u"]]
                for row in rec["u"]:
                    if row[0] == runner:
                        row[1] = 5.0 * min(max(rec["t"] - 40000, 0), 3000) / 1000
        row = self.read(sorted(records, key=lambda rec: rec.get("t", -1)))
        self.assertEqual((row["dodged"], row["jumps"], row["rays"]), (3.0, 1, 2))
        self.assertIn("a median 3 s (n 1) of walking, all bots; Malady of the Mind jumped 1.0 times; raiders hit by a"
                      " Death Ray 2 in all pulls", "\n".join(ys.survival_lines([row])))

    def test_a_death_ray_on_a_brain_link_walk(self):
        linked, held, early = REST[3:6]
        records = survival_pull() + [
            *({"t": 40000 if guid != early else 36000, "e": "move", "g": guid, "by": ys.BRAIN_LINK_WALK, "ok": 1}
              for guid in (linked, held, early)),
            {"t": 41000, "e": "aura", "sp": ys.SPELL_SQUEEZE, "d": held, "s": YOGG},
            *({"t": 42000, "e": "dmg", "s": YOGG, "d": guid, "sp": 63884, "a": 9000, "ok": 0}
              for guid in (linked, held, early))]
        row = self.read(sorted(records, key=lambda rec: rec.get("t", -1)))
        self.assertEqual((row["rays"], row["link_rays"]), (3, 1))

    def test_a_target_above_the_platform(self):
        stray, soldier = REST[3], (1 << 32) | 9
        records = survival_pull()
        for rec in records:
            if rec["e"] == "snap" and 40000 <= rec["t"] < 44000:
                rec["u"].append([soldier, 0.0, 0.0, 411.0, 0.0, 100.0, 0.0, stray, 0])
                for row in rec["u"]:
                    if row[0] == stray:
                        row[7] = soldier
        gaps = [after["t"] - before["t"] for before, after in zip(*(lambda s: (s, s[1:]))(
            [rec for rec in records if rec["e"] == "snap"])) if 40000 <= after["t"] < 44000]
        row = self.read(records)
        self.assertAlmostEqual(row["strays"][0], sum(min(gap, ys.OFF_PLATFORM_GAP_MS) for gap in gaps) / 1000)
        self.assertEqual(row["strays"][1], 0)

    def test_a_late_entry_whose_walk_was_given_up(self):
        given, slow, prompt = REST[3:6]
        records = survival_pull() + [
            note(24000, given, "yogg.walk", "enter gaveup"), note(27500, given, "yogg.walk", "enter walking"),
            note(20000, slow, "yogg.walk", "enter gaveup"), note(24500, slow, "yogg.walk", "enter walking"),
            *({"t": when, "e": "cast", "s": guid, "sp": ys.SPELL_ILLUSION_ROOM, "ct": 0, "tr": 1}
              for guid, when in ((given, 29000), (slow, 28000), (prompt, 26000)))]
        self.assertEqual(self.read(sorted(records, key=lambda rec: rec.get("t", -1)))["late"], (2, 1))

    def test_a_brain_let_go_early(self):
        trace = [note(30000, HEALER, "yogg.brainhold", "dots"), note(39000, HEALER, "yogg.brainhold", "finish"),
                 note(140000, HEALER, "yogg.brainhold", "finish")]
        records = sorted(survival_pull() + trace, key=lambda rec: rec.get("t", -1))
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "603_7_yogg-saron_1789800000.ndjson"
            path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
            self.assertEqual(ys.early_finishes(Trace(path), [10000, 90000]), 1)

    def test_the_rules_it_names_are_actions(self):
        source = ACTIONS.read_text(encoding="utf-8")
        for rule in (*ys.WALK_JOBS, ys.PLATFORM_DODGES[0]):
            self.assertIn(f'"{rule}"', source)

    def test_a_pull_short_of_phase_three(self):
        row = self.read(yogg_pull(phase(0, 1), phase(30000, 2)))
        self.assertIsNone(row["phase3"])
        self.assertIn("Keepers: no Keeper 1", ys.survival_lines([row])[0])

    def test_a_turn_ends_with_the_raider(self):
        spans = {1: [("angled", 1000, 3000), ("away", 3000, 4000), ("off", 4000, 9000)], 2: [("away", 5000, 9000)]}
        self.assertEqual(ys.early_turns(spans, {2: 6000}, 9000), [(1, "angled", 3000), (2, "away", 1000)])

    def test_the_pulls_a_report_names(self):
        with tempfile.TemporaryDirectory() as folder:
            report = pathlib.Path(folder) / "w9-yogg-saron.md"
            report.write_text("| uld1 (A) | kill | 603_7_yogg-saron_1789800000.ndjson |\n", encoding="utf-8")
            self.assertEqual(ys.window_pulls([report], pathlib.Path(folder)),
                             {pathlib.Path(folder) / "603_7_yogg-saron_1789800000.ndjson": "A"})


if __name__ == "__main__":
    unittest.main()

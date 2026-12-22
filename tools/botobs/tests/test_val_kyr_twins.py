"""Tests for the Twin Val'kyr reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic pull pins the arithmetic behind each section, and the shared fixture shows every section
reads empty on a trace that is not the Twins rather than raising.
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

from bosses import val_kyr_twins as vk  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL = BOTOBS / "fixtures" / "full-v12.ndjson"

FJOLA = 4294968001
EYDIS = 4294968002
BULWARK = 5001  # tank on Fjola, Dark all pull with no essence row
AEGIS = 5002    # tank on Eydis, Light all pull with no essence row
TIDE = 5003     # healer, never placed
SHIV = 5004     # melee, Dark to Light for the Vortex and back
FROST = 5005    # ranged, no essence until 5 s, then Dark, then Light for its Touch

KICK, COUNTERSPELL, HEROISM, TAUNT = 1766, 2139, 32182, 355
CX, CY, CZ = vk.ARENA_CENTER


def player(guid: int, target: int) -> list:
    return [guid, CX, CY + 10.0, CZ, 0.0, 100.0, 100.0, target, 0, 0, 0, 0]


def snap(when: int) -> dict:
    fjola_hp = 60.0 if when <= 50000 else 80.0
    units = [
        [FJOLA, CX + 5.0, CY, CZ, 0.0, fjola_hp, 0.0, TIDE if when in (30000, 31000) else BULWARK, 0, 0,
         65876 if 37000 <= when <= 50000 else 0, 0],
        [EYDIS, CX - 5.0, CY, CZ, 0.0, fjola_hp, 0.0, AEGIS, 0, 0,
         65875 if 27000 <= when <= 33000 else 0, 0],
        player(BULWARK, FJOLA),
        player(AEGIS, EYDIS),
        player(TIDE, 0),
        player(SHIV, FJOLA),
        player(FROST, EYDIS),
    ]
    return {"t": when, "e": "snap", "u": units, "hz": []}


def note(when: int, guid: int, key: str, text: str) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": text}


def aura(when: int, guid: int, spell: int, removed: int, stacks: int = 1) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": 0, "sp": spell, "r": removed, "st": stacks}


def dmg(when: int, source: int, guid: int, spell: int, amount: int, absorbed: int = 0) -> dict:
    return {"t": when, "e": "dmg", "s": source, "d": guid, "sp": spell, "a": amount, "ab": absorbed}


def cast(when: int, source: int, spell: int, target: int = 0, cast_ms: int = 0) -> dict:
    return {"t": when, "e": "cast", "s": source, "sp": spell, "tgt": target, "ct": cast_ms}


def twins_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 649, "inst": 1, "diff": 2,
         "boss": "fjola-lightbane", "roster": [
             {"g": BULWARK, "n": "Bulwark", "r": "tank", "c": "warrior", "h": 0},
             {"g": AEGIS, "n": "Aegis", "r": "tank", "c": "paladin", "h": 0},
             {"g": TIDE, "n": "Tide", "r": "heal", "c": "shaman", "h": 0},
             {"g": SHIV, "n": "Shiv", "r": "melee", "c": "rogue", "h": 0},
             {"g": FROST, "n": "Frost", "r": "ranged", "c": "mage", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "fjola-lightbane", "src": "engage"},
        {"t": 1, "e": "unit", "g": FJOLA, "en": vk.NPC_FJOLA, "n": "Fjola Lightbane", "b": 1},
        {"t": 1, "e": "unit", "g": EYDIS, "en": vk.NPC_EYDIS, "n": "Eydis Darkbane", "b": 1},
        {"t": 1, "e": "spell", "sp": KICK, "n": "Kick"},
        {"t": 1, "e": "spell", "sp": COUNTERSPELL, "n": "Counterspell"},
        {"t": 1, "e": "spell", "sp": HEROISM, "n": "Heroism"},
        {"t": 1, "e": "spell", "sp": TAUNT, "n": "Taunt"},
        note(0, BULWARK, "tv.tank", "fjola"),
        note(0, AEGIS, "tv.tank", "eydis"),

        # Only Fjola's Surge reaches Bulwark and only Eydis's reaches Aegis. Frost takes both before
        # its first essence, but its own rows decide.
        dmg(2000, FJOLA, BULWARK, 65767, 1500),
        dmg(4000, FJOLA, BULWARK, 65767, 1500),
        dmg(2000, EYDIS, AEGIS, 65769, 1500),
        dmg(2000, FJOLA, FROST, 65767, 1500),
        dmg(2000, EYDIS, FROST, 65769, 1500),

        note(1000, FROST, "tv.essence", "base:dark"),
        aura(5000, FROST, 65684, 0),

        # Light Vortex from 6 s, channel 14 s to 19 s. Shiv swaps in for it and back after.
        cast(6000, FJOLA, 66046, 0, 8000),
        note(6500, SHIV, "tv.essence", "vortex:light"),
        aura(8000, SHIV, 65684, 1),
        aura(8000, SHIV, 65686, 0),
        dmg(15000, FJOLA, TIDE, 66048, 6000),
        dmg(15000, FJOLA, SHIV, 66048, 0, 6000),
        dmg(15000, FJOLA, BULWARK, 66048, 6000),
        dmg(16000, FJOLA, BULWARK, 66048, 6000),
        note(19500, SHIV, "tv.essence", "base:dark"),
        aura(20000, SHIV, 65686, 1),
        aura(20000, SHIV, 65684, 0),

        # Touch of Light on Frost 21 s to 25 s, ended by taking Light.
        aura(21000, FROST, 67297, 0),
        note(21100, FROST, "tv.essence", "touch:light"),
        dmg(23000, FJOLA, FROST, 67297, 3000),
        dmg(23000, FJOLA, SHIV, 67297, 3000),
        dmg(23000, FJOLA, AEGIS, 67297, 0, 3000),
        aura(25000, FROST, 67297, 1),
        aura(25000, FROST, 65684, 1),
        aura(25000, FROST, 65686, 0),

        # Eydis's Pact from 26 s: the shield breaks at 30 s, Shiv's kick lands on it at 28 s, Frost's
        # Counterspell cuts the cast at 33.5 s. Heroism goes out inside the window.
        cast(26000, EYDIS, 65875, 0, 15000),
        note(26100, SHIV, "tv.shield", "2"),
        cast(26500, TIDE, HEROISM),
        cast(28000, SHIV, KICK, EYDIS),
        note(30000, SHIV, "tv.shield", "0"),
        note(30100, FROST, "tv.interrupt", "duty"),
        note(30100, SHIV, "tv.interrupt", "standby"),
        cast(32000, BULWARK, TAUNT, FJOLA),
        cast(33500, FROST, COUNTERSPELL, EYDIS),

        # Fjola's Pact from 36 s: the shield outlasts it and shared health jumps 20 points at 51 s.
        cast(36000, FJOLA, 65876, 0, 15000),
        note(36100, BULWARK, "tv.shield", "1"),
        note(52000, BULWARK, "tv.shield", "0"),

        # Orbs: Aegis soaks a Light one, Shiv eats it, Frost eats a Dark one.
        note(39500, SHIV, "tv.orb", "wrong"),
        {"t": 39600, "e": "move", "g": SHIV, "k": "point", "x": CX, "y": CY, "z": CZ, "ok": 1, "r": "",
         "by": vk.ORB_DODGE},
        dmg(40000, 0, AEGIS, 65795, 0, 8000),
        dmg(40000, 0, SHIV, 65795, 8000),
        aura(40000, AEGIS, 67590, 0, 1),
        aura(40001, AEGIS, 67590, 0, 8),
        note(40500, FROST, "tv.orb", "splash"),
        dmg(41000, 0, FROST, 65808, 8000),
        note(42000, SHIV, "tv.orb", "none"),
        aura(45000, AEGIS, 67590, 0, 40),
        # The same Empowered written twice in one tick, then a second one.
        aura(46000, SHIV, 65748, 0),
        aura(46050, SHIV, 65748, 0),
        aura(50000, SHIV, 65748, 0),
        {"t": 55000, "e": "end", "out": "kill"},
    ]
    records += [snap(when) for when in range(0, 56000, 1000)]
    return records


def pact_pull() -> list[dict]:
    """Two of Eydis's Pacts, both shields broken. Frost holds the duty in the first and dies before the
    second, so its last note never gets rewritten."""
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 649, "inst": 1, "diff": 1,
         "boss": "eydis-darkbane", "roster": [
             {"g": SHIV, "n": "Shiv", "r": "melee", "c": "rogue", "h": 0},
             {"g": FROST, "n": "Frost", "r": "ranged", "c": "mage", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "eydis-darkbane", "src": "engage"},
        {"t": 1, "e": "unit", "g": EYDIS, "en": vk.NPC_EYDIS, "n": "Eydis Darkbane", "b": 1},
        {"t": 1, "e": "spell", "sp": KICK, "n": "Kick"},
        {"t": 1, "e": "spell", "sp": COUNTERSPELL, "n": "Counterspell"},
        cast(10000, EYDIS, 65875, 0, 15000),
        note(10100, SHIV, "tv.shield", "2"),
        note(12000, SHIV, "tv.shield", "0"),
        note(12100, FROST, "tv.interrupt", "duty"),
        note(12100, SHIV, "tv.interrupt", "standby"),
        cast(13000, FROST, COUNTERSPELL, EYDIS),
        {"t": 20000, "e": "death", "g": FROST, "killer": EYDIS, "cause": "melee"},
        cast(30000, EYDIS, 65875, 0, 15000),
        note(30100, SHIV, "tv.shield", "2"),
        note(32000, SHIV, "tv.shield", "0"),
        note(32100, SHIV, "tv.interrupt", "duty"),
        cast(33000, SHIV, KICK, EYDIS),
        {"t": 40000, "e": "end", "out": "kill"},
    ]
    for when in range(0, 41000, 1000):
        casting = 65875 if 10000 <= when <= 13000 or 30000 <= when <= 33000 else 0
        records.append({"t": when, "e": "snap", "hz": [], "u": [
            [EYDIS, CX, CY, CZ, 0.0, 50.0, 0.0, SHIV, 0, 0, casting, 0],
            player(SHIV, EYDIS),
            player(FROST, EYDIS)]})
    return records


def stand_pull() -> list[dict]:
    """Shiv walks out to Light 1 for a Vortex from 10 s to 20 s on Nitro Boosts; Frost steps 4 yd off
    its stand at 5 s and takes an Unleashed there, Shiv one out at the portal."""
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 649, "inst": 1, "diff": 3,
         "boss": "fjola-lightbane", "roster": [
             {"g": SHIV, "n": "Shiv", "r": "melee", "c": "rogue", "h": 0},
             {"g": FROST, "n": "Frost", "r": "ranged", "c": "mage", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "fjola-lightbane", "src": "engage"},
        note(0, SHIV, "tv.stand", "stack:563.2,87.0"),
        note(0, FROST, "tv.stand", "soak:563.2,81.0"),
        note(0, SHIV, "tv.essence", "stack:dark"),
        note(10000, SHIV, "tv.essence", "vortex:light"),
        note(10000, SHIV, "tv.nitro", "vortex"),
        note(20000, SHIV, "tv.essence", "stack:dark"),
        dmg(6000, 0, FROST, 65795, 8000),
        dmg(12000, 0, SHIV, 65795, 8000),
        {"t": 30000, "e": "end", "out": "kill"},
    ]
    for when in range(0, 31000, 1000):
        shiv = (541.0, 117.0) if 10000 <= when < 20000 else (563.2, 87.0)
        frost = (563.2, 85.0) if when == 5000 or when == 6000 else (563.2, 81.0)
        records.append({"t": when, "e": "snap", "hz": [], "u": [
            [SHIV, shiv[0], shiv[1], CZ, 0.0, 100.0, 100.0, FJOLA, 0, 0, 0, 0],
            [FROST, frost[0], frost[1], CZ, 0.0, 100.0, 100.0, FJOLA, 0, 0, 0, 0]]})
    return records


def load(folder: str, records: list[dict]) -> Trace:
    path = pathlib.Path(folder) / "649_1_fjola-lightbane_1789500000.ndjson"
    path.write_text("\n".join(json.dumps(rec) for rec in records) + "\n", encoding="utf-8")
    return Trace(path)


class SyntheticPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        cls.trace = load(cls.folder.name, twins_pull())

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_a_first_removal_names_the_colour_held_before_the_trace(self):
        times, colours = vk.essence_timelines(self.trace)[SHIV]
        self.assertEqual(times[1:], [8000, 20000])
        self.assertEqual(colours, [vk.DARK, vk.LIGHT, vk.DARK])

    def test_a_first_apply_means_no_essence_before_it(self):
        self.assertEqual(vk.essence_timelines(self.trace)[FROST][1],
                         [vk.NONE, vk.DARK, vk.LIGHT])

    def test_a_bot_without_essence_rows_is_placed_by_the_surges(self):
        timelines = vk.essence_timelines(self.trace)
        self.assertEqual(timelines[BULWARK][1], [vk.DARK])
        self.assertEqual(timelines[AEGIS][1], [vk.LIGHT])
        self.assertEqual(timelines[TIDE][1], [vk.UNKNOWN])

    def test_time_without_essence_and_swaps_by_reason(self):
        rows = {row["guid"]: row for row in vk.essence_rows(self.trace)}
        self.assertEqual(rows[FROST]["bare"], 5000)
        self.assertEqual(rows[FROST]["swaps"], {"base": 1, "touch": 1})
        self.assertEqual(rows[SHIV]["bare"], 0)
        self.assertEqual(rows[SHIV]["swaps"], {"vortex": 1, "base": 1})
        self.assertIsNone(rows[TIDE]["bare"])
        self.assertEqual((rows[FROST]["start"], rows[FROST]["end"]), (vk.NONE, vk.LIGHT))

    def test_a_vortex_counts_only_unabsorbed_hits(self):
        casts = vk.vortexes(self.trace)
        self.assertEqual(len(casts), 1)
        self.assertEqual(casts[0]["colour"], vk.LIGHT)
        self.assertEqual((casts[0]["matched"], casts[0]["known"]), (2, 4))
        self.assertEqual(casts[0]["hits"], {TIDE: 1, BULWARK: 2})
        self.assertEqual(casts[0]["damage"], {TIDE: 6000, BULWARK: 12000})
        # Shiv swaps back a second after the channel and has no stand to reach
        self.assertEqual(casts[0]["back"], {SHIV: (1000, None)})

    def test_a_touch_ended_by_the_swap_and_its_raid_damage(self):
        rows = vk.touches(self.trace)
        self.assertEqual(len(rows), 1)
        touch = rows[0]
        self.assertEqual((touch["guid"], touch["colour"], touch["held"], touch["ended"]),
                         (FROST, vk.LIGHT, 4000, "swap"))
        self.assertEqual((touch["ticks"], touch["victims"], touch["damage"], touch["spent"]),
                         (3, 3, 6000, 3000))

    def test_a_pact_cut_after_its_shield_broke(self):
        pact = vk.pacts(self.trace)[0]
        self.assertEqual((pact["twin"], pact["outcome"], pact["close"]), (EYDIS, "kicked", 34000))
        self.assertEqual((pact["up"], pact["down"], pact["broke"]), (26100, 30000, True))
        self.assertEqual([rec["s"] for rec in pact["shielded"]], [SHIV])
        self.assertEqual([rec["s"] for rec in pact["after"]], [FROST])
        self.assertEqual(pact["duty"], [FROST])
        self.assertEqual([rec["s"] for rec in pact["lust"]], [TIDE])

    def test_a_pact_that_went_through_reads_as_a_health_jump(self):
        pact = vk.pacts(self.trace)[1]
        self.assertEqual((pact["twin"], pact["outcome"], pact["close"]), (FJOLA, "healed", 51000))
        self.assertAlmostEqual(pact["jump"], 20.0)
        self.assertFalse(pact["broke"])
        # Frost's duty latch from the first Pact is stale here, and no shield broke to open a window.
        self.assertEqual(pact["duty"], [])
        self.assertEqual(pact["lust"], [])

    def test_orbs_split_taken_from_absorbed_and_fold_a_doubled_empowered(self):
        rows = {row["guid"]: row for row in vk.orb_rows(self.trace)}
        self.assertEqual((rows[SHIV]["taken"], rows[SHIV]["damage"], rows[SHIV]["dodges"]), (1, 8000, 1))
        self.assertEqual(rows[SHIV]["empowered"], 2)
        self.assertEqual((rows[AEGIS]["absorbed"], rows[AEGIS]["taken"], rows[AEGIS]["peak"]), (1, 0, 40))
        self.assertEqual(rows[FROST]["taken"], 1)

    def test_orb_rules_name_bots_not_rows(self):
        self.assertEqual(vk.orb_rules(self.trace), {"wrong": {SHIV}, "splash": {FROST}, "none": {SHIV}})

    def test_each_twin_against_her_assigned_tank(self):
        rows, apart = vk.tank_rows(self.trace)
        rows = {row["name"]: row for row in rows}
        self.assertEqual((rows["fjola"]["mine"], rows["fjola"]["alive"]), (53000, 55000))
        self.assertEqual(rows["fjola"]["taunts"], {BULWARK: 1})
        self.assertEqual(rows["eydis"]["mine"], 55000)
        self.assertAlmostEqual(rows["fjola"]["centre"], 5.0, places=3)
        self.assertAlmostEqual(min(apart), 10.0, places=3)

    def test_targets_follow_the_colour_and_the_pact(self):
        rows = {row["guid"]: row for row in vk.target_rows(self.trace)}
        self.assertEqual(set(rows), {SHIV, FROST})
        self.assertEqual((rows[SHIV]["right"], rows[SHIV]["wrong"]), (35000, 20000))
        self.assertEqual((rows[FROST]["right"], rows[FROST]["wrong"]), (15000, 40000))

    def test_both_twins_cast(self):
        self.assertEqual(vk.uncast_twins(self.trace), [])

    def test_every_section_prints(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            vk.show_banner(self.trace)
            for _, _, section in vk.SECTIONS:
                section(self.trace)
        self.assertIn("val-kyr-twins", out.getvalue())
        self.assertNotIn("no cast rows", out.getvalue())


class UncastTwin(unittest.TestCase):
    def test_the_banner_names_a_twin_without_cast_rows(self):
        records = [rec for rec in twins_pull() if not (rec.get("e") == "cast" and rec.get("s") == FJOLA)]
        out = io.StringIO()
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, records)
            with contextlib.redirect_stdout(out):
                vk.show_banner(trace)
            self.assertEqual(vk.uncast_twins(trace), ["Fjola Lightbane"])
            self.assertEqual([cast["colour"] for cast in vk.vortexes(trace)], [])
        self.assertIn("no cast rows for Fjola Lightbane: her Vortex and Pact are missing below", out.getvalue())


class OpenedAtTheSummon(unittest.TestCase):
    def test_shares_count_from_the_engage(self):
        rename = {"t": 5000, "e": "pull", "boss": "val-kyr-twins", "src": "rename", "was": "trial-of-the-crusader"}
        out = io.StringIO()
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, twins_pull() + [rename])
            rows = {row["guid"]: row for row in vk.target_rows(trace)}
            with contextlib.redirect_stdout(out):
                vk.show_banner(trace)
            self.assertEqual(vk.engage_at(trace), 5000)
        # Shiv's first 5 s on the rule twin no longer count
        self.assertEqual((rows[SHIV]["right"], rows[SHIV]["wrong"]), (30000, 20000))
        self.assertIn("engaged at 0:05", out.getvalue())


class LoneTank(unittest.TestCase):
    def test_a_lone_tank_sends_every_dps_bot_to_fjola(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, twins_pull() + [note(44000, BULWARK, "tv.tank", "both")])
            rows = {row["guid"]: row for row in vk.target_rows(trace)}
        # Frost stays Light on Eydis, wrong from Fjola's Pact ending at 51 s until the end at 55 s
        self.assertEqual((rows[FROST]["right"], rows[FROST]["wrong"]), (11000, 44000))
        self.assertEqual((rows[SHIV]["right"], rows[SHIV]["wrong"]), (35000, 20000))


class SkullPick(unittest.TestCase):
    def test_a_skull_pick_outranks_the_pact_and_the_colour(self):
        picks = [
            # Shiv is sent to a skulled Fjola through Eydis's Pact, then back to its colour
            note(26000, SHIV, "tv.target", "fjola:skull"),
            note(34000, SHIV, "tv.target", "fjola:dark"),
            # Frost is sent to a skulled Eydis through Fjola's Pact
            note(36000, FROST, "tv.target", "eydis:skull"),
            note(51000, FROST, "tv.target", "eydis:light"),
        ]
        with tempfile.TemporaryDirectory() as folder:
            rows = {row["guid"]: row for row in vk.target_rows(load(folder, twins_pull() + picks))}
        self.assertEqual((rows[SHIV]["right"], rows[SHIV]["wrong"]), (43000, 12000))
        self.assertEqual((rows[FROST]["right"], rows[FROST]["wrong"]), (30000, 25000))


class NormalPact(unittest.TestCase):
    def test_a_pact_on_the_raids_own_colour_sends_nobody_on_normal(self):
        records = twins_pull() + [note(0, BULWARK, "tv.raid", "2")]
        records[0] = {**records[0], "diff": 1}
        with tempfile.TemporaryDirectory() as folder:
            rows = {row["guid"]: row for row in vk.target_rows(load(folder, records))}
        # Shiv stays on Fjola through Eydis's Pact at 26 s to 34 s, wrong only while it held Light
        self.assertEqual((rows[SHIV]["right"], rows[SHIV]["wrong"]), (43000, 12000))

    def test_once_the_raid_holds_light_fjolas_pact_is_the_one_left_alone(self):
        records = twins_pull() + [note(0, BULWARK, "tv.raid", "1")]
        records[0] = {**records[0], "diff": 1}
        with tempfile.TemporaryDirectory() as folder:
            rows = {row["guid"]: row for row in vk.target_rows(load(folder, records))}
        self.assertEqual((rows[SHIV]["right"], rows[SHIV]["wrong"]), (35000, 20000))


class VortexHold(unittest.TestCase):
    def test_a_bot_keeping_its_colour_counts_as_held_not_missed(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, twins_pull() + [note(6100, BULWARK, "tv.essence", "hold:dark")])
            cast = vk.vortexes(trace)[0]
        self.assertEqual(cast["held"], {BULWARK})
        self.assertEqual(cast["hits"], {TIDE: 1, BULWARK: 2})


class BackFromTheVortex(unittest.TestCase):
    def test_a_swap_before_the_channels_end_reads_negative_and_home_counts_from_it(self):
        # Shiv takes Light for a Vortex channelled 15 s to 20 s, swaps back at 18 s, on its stand at 20 s
        extra = [cast(9000, FJOLA, 66046, 0, 6000),
                 aura(10000, SHIV, 65684, 1), aura(10000, SHIV, 65686, 0),
                 aura(18000, SHIV, 65686, 1), aura(18000, SHIV, 65684, 0)]
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, stand_pull() + extra)
            back = vk.vortexes(trace)[0]["back"]
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                vk.show_essence(trace)
        self.assertEqual(back, {SHIV: (-2000, 0)})
        self.assertIn("back: 1 bot(s) swapped onto it, off it a median -2.0s after the channel (1 early),"
                      " on its stand 0.0s after", out.getvalue())


class FirstVictim(unittest.TestCase):
    def test_a_twin_on_someone_else_first_shows_when_her_tank_took_her(self):
        records = twins_pull()
        for rec in records:
            if rec.get("e") == "snap" and rec["t"] < 2000:
                rec["u"][0][7] = SHIV
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, records)
            rows = {row["name"]: row for row in vk.tank_rows(trace)[0]}
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                vk.show_tanks(trace)
        self.assertEqual((rows["fjola"]["first"], rows["fjola"]["own"]), (SHIV, 2000))
        self.assertEqual((rows["eydis"]["first"], rows["eydis"]["own"]), (AEGIS, 0))
        self.assertIn("first victim from the engage: Fjola Lightbane Shiv, her tank from 0:02.000;"
                      " Eydis Darkbane Aegis, her tank from 0:00.000", out.getvalue())

    def test_a_tank_stance_counts_its_first_application_only(self):
        extra = [aura(7500, BULWARK, 71, 0), aura(9000, BULWARK, 71, 1), aura(9100, BULWARK, 71, 0),
                 aura(3000, TIDE, 71, 0)]
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, twins_pull() + extra)
            forms = vk.tank_forms(trace)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                vk.show_tanks(trace)
        self.assertEqual(forms, {BULWARK: (71, 7500)})
        self.assertIn("stance or form taken from the engage: Bulwark Defensive Stance 0:07.500", out.getvalue())


class StandTime(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        cls.trace = load(cls.folder.name, stand_pull())

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_a_stand_note_carries_its_spot(self):
        self.assertEqual(vk.parse_stand("stack:563.2,87.0"), ("stack", (563.2, 87.0)))
        self.assertEqual(vk.parse_stand("none"), ("none", None))

    def test_time_off_the_stand_counts_against_it(self):
        rows = {row["guid"]: row for row in vk.stand_rows(self.trace)}
        shiv = rows[SHIV]
        self.assertEqual((shiv["role"], shiv["alive"], shiv["settled"], shiv["near"]), ("stack", 30000, 30000, 20000))

    def test_a_four_yard_step_is_off_the_stand(self):
        frost = {row["guid"]: row for row in vk.stand_rows(self.trace)}[FROST]
        self.assertEqual((frost["role"], frost["near"], frost["tight"]), ("soak", 28000, 28000))
        self.assertAlmostEqual(frost["median"], 0.0, places=3)

    def test_the_section_prints(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            vk.show_stack(self.trace)
        self.assertIn("stack: 1 bot(s), within 2.5 yd 66.7%", out.getvalue())
        self.assertIn("soak: 1 bot(s), within 2.5 yd 93.3%", out.getvalue())
        self.assertIn("Nitro Boosts on Vortex walks: 1", out.getvalue())


class Blasts(unittest.TestCase):
    def test_rows_of_one_orb_are_one_blast_and_sourceless_rows_group_by_tick(self):
        extra = [dmg(12030, 0, FROST, 65795, 8000), dmg(12100, 0, FROST, 65795, 8000),
                 dmg(15000, 7009, SHIV, 65795, 8000), dmg(15400, 7009, FROST, 65795, 8000)]
        with tempfile.TemporaryDirectory() as folder:
            rows = [(row["t"], len(row["hit"])) for row in vk.blast_rows(load(folder, stand_pull() + extra))]
        self.assertEqual(rows, [(6000, 1), (12000, 2), (12100, 1), (15000, 2)])

    def test_absorbed_bots_count_apart_and_a_fully_absorbed_blast_stays(self):
        extra = [dmg(44000, 0, AEGIS, 65795, 0, 8000)]
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, twins_pull() + extra)
            rows = [(row["t"], row["colour"], len(row["hit"]), len(row["absorbed"])) for row in vk.blast_rows(trace)]
        self.assertEqual(rows, [(40000, "light", 1, 1), (41000, "dark", 1, 0), (44000, "light", 0, 1)])


SOAKED_ORB, STACK_ORB, CAUGHT_ORB, AWAY_ORB, KILLER_ORB = 7101, 7102, 7103, 7104, 7105

L_STACK, D_STACK = (583.4, 159.3), (583.2, 120.3)
L_SOAK, D_SOAK = (580.3, 147.7), (571.6, 123.3)
L_WALL = (589.0, 179.1)
L_FTANK, D_FTANK = (590.8, 170.3), (594.2, 113.0)
L_ETANK, D_ETANK = (594.3, 166.8), (590.7, 109.4)
L_FJOLA, D_FJOLA = (587.3, 166.7), (590.7, 116.5)
L_EYDIS, D_EYDIS = (590.8, 163.2), (587.2, 112.9)
TIDE_DIES = (583.3, 140.0)


def between(light, dark, when: int, out: tuple[int, int], back: tuple[int, int]) -> tuple[float, float]:
    def lerp(a, b, part):
        return a[0] + (b[0] - a[0]) * part, a[1] + (b[1] - a[1]) * part

    if when <= out[0] or when >= back[1]:
        return light
    if when < out[1]:
        return lerp(light, dark, (when - out[0]) / (out[1] - out[0]))
    if when <= back[0]:
        return dark
    return lerp(dark, light, (when - back[0]) / (back[1] - back[0]))


def stand(when: int, guid: int, role: str, spot) -> dict:
    return note(when, guid, "tv.stand", f"{role}:{spot[0]:.1f},{spot[1]:.1f}")


def camp_stands(when: int, camp: str) -> list[dict]:
    light = camp == "light"
    return [stand(when, BULWARK, "tank", L_FTANK if light else D_FTANK),
            stand(when, AEGIS, "tank", L_ETANK if light else D_ETANK),
            stand(when, SHIV, "stack", L_STACK if light else D_STACK),
            stand(when, TIDE, "stack", L_STACK if light else D_STACK),
            stand(when, FROST, "soak", L_SOAK if light else D_SOAK)]


def unit(guid: int, entry: int, name: str) -> dict:
    return {"t": 1, "e": "unit", "g": guid, "en": entry, "n": name, "b": 0}


def swap(when: int, guid: int, old: int, new: int) -> list[dict]:
    return [aura(when, guid, old, 1), aura(when, guid, new, 0)]


def camp_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 649, "inst": 1, "diff": 3,
         "boss": "val-kyr-twins", "roster": [
             {"g": BULWARK, "n": "Bulwark", "r": "tank", "c": "warrior", "h": 0},
             {"g": AEGIS, "n": "Aegis", "r": "tank", "c": "paladin", "h": 0},
             {"g": TIDE, "n": "Tide", "r": "heal", "c": "shaman", "h": 0},
             {"g": SHIV, "n": "Shiv", "r": "melee", "c": "rogue", "h": 0},
             {"g": FROST, "n": "Frost", "r": "ranged", "c": "mage", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "val-kyr-twins", "src": "engage"},
        {"t": 1, "e": "unit", "g": FJOLA, "en": vk.NPC_FJOLA, "n": "Fjola Lightbane", "b": 1},
        {"t": 1, "e": "unit", "g": EYDIS, "en": vk.NPC_EYDIS, "n": "Eydis Darkbane", "b": 1},
        unit(SOAKED_ORB, vk.NPC_CONCENTRATED_LIGHT, "Concentrated Light"),
        unit(STACK_ORB, vk.NPC_CONCENTRATED_LIGHT, "Concentrated Light"),
        unit(CAUGHT_ORB, vk.NPC_CONCENTRATED_DARK, "Concentrated Darkness"),
        unit(AWAY_ORB, vk.NPC_CONCENTRATED_LIGHT, "Concentrated Light"),
        unit(KILLER_ORB, vk.NPC_CONCENTRATED_DARK, "Concentrated Darkness"),
        {"t": 1, "e": "spell", "sp": 65808, "n": "Unleashed Dark"},
        note(0, BULWARK, "tv.raid", "2"),
        note(0, BULWARK, "tv.camp", "1"),
        *camp_stands(0, "light"),
        dmg(2000, FJOLA, SHIV, 65767, 1500), dmg(2000, FJOLA, TIDE, 65767, 1500),
        dmg(2000, FJOLA, BULWARK, 65767, 1500), dmg(2000, EYDIS, FROST, 65769, 1500),
        dmg(2000, EYDIS, AEGIS, 65769, 1500),

        note(4500, FROST, "tv.soak", str(SOAKED_ORB)),
        dmg(6000, SOAKED_ORB, FROST, 65795, 0, 8000),
        note(6100, FROST, "tv.soak", "0"),
        dmg(8000, STACK_ORB, SHIV, 65795, 8000), dmg(8000, STACK_ORB, TIDE, 65795, 8000),
        dmg(9000, CAUGHT_ORB, SHIV, 65808, 0, 8000), dmg(9000, CAUGHT_ORB, TIDE, 65808, 0, 8000),
        aura(9100, SHIV, 65724, 0),
        aura(29100, SHIV, 65724, 1),

        cast(10000, FJOLA, 66046, 0, 6000),
        note(10200, BULWARK, "tv.raid", "1"),
        *swap(11000, SHIV, 65684, 65686), *swap(11000, TIDE, 65684, 65686),
        note(21500, BULWARK, "tv.camp", "2"),
        *camp_stands(21500, "dark"),
        dmg(24990, KILLER_ORB, TIDE, 65808, 9000),
        {"t": 25000, "e": "death", "g": TIDE, "killer": KILLER_ORB, "x": TIDE_DIES[0], "y": TIDE_DIES[1],
         "z": CZ, "rewind": [[24990, KILLER_ORB, 65808, 9000]], "blow": [KILLER_ORB, 9000]},
        *swap(27000, FROST, 65686, 65684),
        note(30000, FROST, "tv.soak", str(AWAY_ORB)),
        note(31000, FROST, "tv.soak", "0"),

        cast(50000, EYDIS, 65875, 0, 15000),
        note(50100, BULWARK, "tv.shield", "2"),
        note(53000, BULWARK, "tv.shield", "0"),

        cast(95000, FJOLA, 65876, 0, 15000),
        note(95100, BULWARK, "tv.shield", "1"),
        note(95200, BULWARK, "tv.raid", "2"),
        *swap(96000, SHIV, 65686, 65684),
        note(98000, BULWARK, "tv.shield", "0"),
        note(100500, BULWARK, "tv.camp", "1"),
        *camp_stands(100500, "light"),
        *swap(107000, FROST, 65684, 65686),
        {"t": 120000, "e": "end", "out": "kill"},
    ]
    walk, tanks = ((21000, 27000), (100000, 106000)), ((21000, 28000), (100000, 107000))
    orbs = {SOAKED_ORB: {4000: (583.4, 175.0), 5000: (583.4, 168.0), 6000: (583.4, 166.0)},
            STACK_ORB: {7000: (583.4, 165.0), 8000: (583.4, 160.0)},
            CAUGHT_ORB: {8000: (583.4, 150.0), 9000: (583.4, 157.0)},
            AWAY_ORB: {30000: (575.0, 100.0)},
            KILLER_ORB: {24000: (583.3, 141.0), 25000: (583.3, 140.0)}}
    for when in range(0, 121000, 1000):
        fjola_cast = 65876 if 95000 <= when < 99000 else 0
        eydis_cast = 65875 if 50000 <= when < 55000 else 0
        tide = TIDE_DIES if when >= 25000 else between(L_STACK, D_STACK, when, *walk)
        units = [
            [FJOLA, *between(L_FJOLA, D_FJOLA, when, *tanks), CZ, 0.0, 60.0, 0.0, BULWARK, 0, 0, fjola_cast, 0],
            [EYDIS, *between(L_EYDIS, D_EYDIS, when, *tanks), CZ, 0.0, 60.0, 0.0, AEGIS, 0, 0, eydis_cast, 0],
            [BULWARK, *between(L_FTANK, D_FTANK, when, *tanks), CZ, 0.0, 100.0, 100.0, FJOLA, 0, 0, 0, 0],
            [AEGIS, *between(L_ETANK, D_ETANK, when, *tanks), CZ, 0.0, 100.0, 100.0, EYDIS, 0, 0, 0, 0],
            [SHIV, *between(L_STACK, D_STACK, when, *walk), CZ, 0.0, 100.0, 100.0, FJOLA, 0, 0, 0, 0],
            [TIDE, *tide, CZ, 0.0, 0.0 if when >= 25000 else 100.0, 100.0, 0, 0, 0, 0, 0],
            [FROST, *between(L_SOAK, D_SOAK, when, (21000, 27000), (100000, 107000)), CZ, 0.0, 100.0, 100.0,
             EYDIS, 0, 0, 0, 0],
        ]
        for orb, track in orbs.items():
            if when in track:
                units.append([orb, *track[when], CZ, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0])
        records.append({"t": when, "e": "snap", "hz": [], "u": units})
    return records


class CampPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        cls.trace = load(cls.folder.name, camp_pull())

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_jobs_read_the_raid_colour_the_camp_and_each_stand(self):
        jobs = vk.Jobs(self.trace)
        self.assertEqual((jobs.raid_at(5000), jobs.raid_at(20000), jobs.raid_at(96000)), (vk.DARK, vk.LIGHT, vk.DARK))
        self.assertEqual((jobs.camp_at(20000), jobs.camp_at(22000), jobs.camp_at(101000)),
                         (vk.LIGHT, vk.DARK, vk.LIGHT))
        self.assertEqual(jobs.stand(FROST, 30000), ("soak", D_SOAK))
        self.assertEqual(jobs.stack_spot(60000), D_STACK)
        self.assertEqual(jobs.camp_changes(), [(21500, vk.DARK), (100500, vk.LIGHT)])

    def test_each_blast_reads_against_the_raid_colour_and_the_jobs(self):
        outcomes = [(blast["t"], blast["kind"], vk.blast_outcome(blast)) for blast in vk.blast_rows(self.trace)]
        self.assertEqual(outcomes, [(6000, "soak", "soaked"), (8000, "soak", "on stack"),
                                    (9000, "raid", "stack caught"), (24990, "soak", "on stack")])

    def test_soak_colour_orbs_near_the_stack(self):
        near = {orb["orb"]: orb for orb in vk.stack_orbs(self.trace)}
        self.assertEqual(set(near), {SOAKED_ORB, STACK_ORB})
        self.assertEqual((near[SOAKED_ORB]["outcome"], near[STACK_ORB]["outcome"]), ("soaked", "on stack"))
        self.assertAlmostEqual(near[SOAKED_ORB]["closest"], 6.7, places=3)

    def test_a_soak_colour_orb_reads_the_side_it_came_from(self):
        near = {orb["orb"]: orb["side"] for orb in vk.stack_orbs(self.trace)}
        self.assertEqual(near, {SOAKED_ORB: "wall", STACK_ORB: "wall"})

        def inward(rec):
            if rec.get("e") != "snap":
                return rec
            rows = [[row[0], 2 * L_STACK[0] - row[1], 2 * L_STACK[1] - row[2], *row[3:]]
                    if row[0] == SOAKED_ORB else row for row in rec["u"]]
            return {**rec, "u": rows}

        with tempfile.TemporaryDirectory() as folder:
            near = {orb["orb"]: orb["side"] for orb in vk.stack_orbs(load(folder, [inward(rec) for rec in camp_pull()]))}
        self.assertEqual(near, {SOAKED_ORB: "inward", STACK_ORB: "wall"})

    def test_a_soak_job_is_caught_or_lets_its_orb_away(self):
        self.assertEqual([(job["orb"], job["outcome"], job["wall"]) for job in vk.soak_jobs(self.trace)],
                         [(SOAKED_ORB, "caught", False), (AWAY_ORB, "away", False)])

    def test_a_job_from_the_wall_slot_counts_apart(self):
        records = [stand(0, FROST, "soak", L_WALL) if rec.get("k") == "tv.stand" and rec.get("g") == FROST
                   and rec["t"] == 0 else rec for rec in camp_pull()]
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, records)
            jobs = vk.soak_jobs(trace)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                vk.show_stack(trace)
        self.assertEqual([(job["orb"], job["wall"]) for job in jobs], [(SOAKED_ORB, True), (AWAY_ORB, False)])
        self.assertIn("by the wall slot's soaker 1: caught 1", out.getvalue())

    def test_empowered_uptime_by_job(self):
        uptime = vk.empowered_uptime(self.trace)
        self.assertEqual(uptime["stack"], (20000, 145000))
        self.assertEqual(uptime["soak"], (0, 120000))

    def test_a_death_on_the_walk_names_its_job_and_the_move(self):
        rows = vk.death_rows(self.trace)
        self.assertEqual(len(rows), 1)
        death = rows[0]
        self.assertEqual((death["guid"], death["job"], death["during"], death["mechanic"]),
                         (TIDE, "stack", "camp move", "Unleashed Dark 65808"))
        self.assertAlmostEqual(death["off"], 19.7, places=3)

    def test_each_special_reads_the_raids_answer_and_the_move(self):
        rows = vk.specials(self.trace)
        self.assertEqual([(row["kind"], row["raid"], row["answer"]) for row in rows],
                         [("light vortex", (vk.DARK, vk.LIGHT), "-"), ("eydis pact", (vk.LIGHT, vk.LIGHT), "easy"),
                          ("fjola pact", (vk.LIGHT, vk.DARK), "swap")])
        vortex, eydis, fjola = rows
        self.assertEqual(vortex["camp"], (vk.LIGHT, vk.DARK))
        self.assertEqual(vortex["swaps"], {"stack": {vk.LIGHT: 2}, "soak": {vk.DARK: 1}})
        self.assertEqual((vortex["outs"], vortex["backs"]), ([], []))
        self.assertEqual((vortex["move"], vortex["settled"]), ((21500, vk.DARK), [5500]))
        self.assertEqual((eydis["swaps"], eydis["move"]), ({}, None))
        self.assertEqual(fjola["swaps"], {"stack": {vk.DARK: 1}, "soak": {vk.LIGHT: 1}})
        self.assertEqual((fjola["move"], fjola["settled"]), ((100500, vk.LIGHT), [5500]))

    def test_a_brute_force_pact_keeps_the_raid_colour(self):
        records = [rec for rec in camp_pull() if not (rec.get("k") == "tv.raid" and rec["t"] == 95200)]
        with tempfile.TemporaryDirectory() as folder:
            rows = vk.specials(load(folder, records))
        self.assertEqual(rows[2]["answer"], "brute")

    def test_soakers_walk_out_and_back_only_for_a_vortex_of_the_raids_colour(self):
        extra = [cast(70000, FJOLA, 66046, 0, 6000), *swap(73000, FROST, 65684, 65686),
                 *swap(84000, FROST, 65686, 65684)]
        with tempfile.TemporaryDirectory() as folder:
            rows = vk.specials(load(folder, camp_pull() + extra))
        self.assertEqual([(row["t"], row["outs"], row["backs"]) for row in rows],
                         [(10000, [], []), (50000, [], []), (70000, [3000], [3000]), (95000, [], [])])

    def test_every_section_prints(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            vk.show_banner(self.trace)
            for _, _, section in vk.SECTIONS:
                section(self.trace)
        text = out.getvalue()
        self.assertIn("by mechanic: Unleashed Dark 65808 1 (stack 1)", text)
        self.assertIn("camp move to dark at 0:21.500: 1 stack bot(s) on the new stand a median 5.5s later", text)
        self.assertIn("soak-colour orbs within 8 yd of the stack spot: 2 (soaked 1, on stack 1)", text)
        self.assertIn("from the wall side 2: soaked 1, on stack 1", text)
        self.assertIn("soak jobs: 2 (caught 1, away 1)", text)


class OrbCover(unittest.TestCase):
    @staticmethod
    def records(mastery_duty: str) -> list[dict]:
        extra = [note(0, AEGIS, "toc.aura", mastery_duty),
                 note(10200, BULWARK, "tv.cover", "2"), note(27000, BULWARK, "tv.cover", "0"),
                 cast(23500, AEGIS, vk.AURA_MASTERY), cast(24000, AEGIS, vk.DIVINE_SACRIFICE),
                 aura(24000, TIDE, vk.DIVINE_GUARDIAN, 0), aura(30000, TIDE, vk.DIVINE_GUARDIAN, 1),
                 cast(60000, AEGIS, vk.DIVINE_SACRIFICE)]
        return camp_pull() + extra

    def test_a_window_carries_its_casts_and_the_harmful_blast_under_both(self):
        with tempfile.TemporaryDirectory() as folder:
            rows = vk.cover_windows(load(folder, self.records("shadow")))
        self.assertEqual(len(rows), 1)
        window = rows[0]
        self.assertEqual((window["t"], window["end"], window["colour"], window["during"]),
                         (10200, 27000, vk.DARK, "light vortex"))
        self.assertEqual([(cast["t"], cast["spell"], cast["school"]) for cast in window["casts"]],
                         [(23500, vk.AURA_MASTERY, "shadow"), (24000, vk.DIVINE_SACRIFICE, "shadow")])
        self.assertEqual(window["blasts"], [{"t": 24990, "hit": 1, "mastery": True, "guardian": 1}])

    def test_aura_mastery_on_another_aura_does_not_count(self):
        with tempfile.TemporaryDirectory() as folder:
            rows = vk.cover_windows(load(folder, self.records("fire")))
        self.assertFalse(rows[0]["blasts"][0]["mastery"])

    def test_the_section_prints_casts_outside_a_window_too(self):
        out = io.StringIO()
        with tempfile.TemporaryDirectory() as folder, contextlib.redirect_stdout(out):
            vk.show_cover(load(folder, self.records("shadow")))
        text = out.getvalue()
        self.assertIn("+14.8 on 1 (AM, DG 1)", text)
        self.assertIn("inside 1 (AM up 1, DG on a bot 1), outside 1", text)
        self.assertIn("casts: AM 1 (1 in a window), DS 2 (1 in a window)", text)


class EssenceClicks(unittest.TestCase):
    def test_each_click_carries_its_reach_and_whether_it_landed(self):
        extra = [cast(5000, FROST, 65684), cast(25000, FROST, 65686), cast(30000, TIDE, 65686),
                 {**cast(8000, SHIV, 65686), "tr": 1}]
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, twins_pull() + extra)
            clicks = vk.essence_clicks(trace, vk.Samples(trace))
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                vk.show_essence(trace)
        self.assertEqual([(click["t"], click["guid"], click["colour"], click["held"], click["landed"])
                          for click in clicks],
                         [(5000, FROST, vk.DARK, False, True), (25000, FROST, vk.LIGHT, False, True),
                          (30000, TIDE, vk.LIGHT, False, False)])
        self.assertAlmostEqual(clicks[0]["reach"], 25.282, places=3)
        self.assertAlmostEqual(clicks[1]["reach"], 25.812, places=3)
        self.assertIn("3 click(s) by 2 bot(s): 2 landed, 1 failed, 0 on a colour already held", out.getvalue())
        self.assertIn("landed from 25.3 to 25.8 yd 3D off the portal's centre", out.getvalue())

    def test_a_click_on_the_held_colour_neither_lands_nor_gives_a_reach(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, twins_pull() + [cast(15000, FROST, 65684)])
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                vk.show_clicks(trace, vk.essence_clicks(trace, vk.Samples(trace)))
        self.assertIn("1 click(s) by 1 bot(s): 0 landed, 0 failed, 1 on a colour already held", out.getvalue())
        self.assertNotIn("landed from", out.getvalue())

    def test_a_click_between_snapshots_reads_the_walk_between_them(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, stand_pull() + [cast(9500, SHIV, 65686)])
            click = vk.essence_clicks(trace, vk.Samples(trace))[0]
        self.assertAlmostEqual(click["reach"], 18.918, places=3)


class TouchReclick(unittest.TestCase):
    def touch(self, removed: int) -> dict:
        extra = [aura(30000, FROST, 67297, 0), cast(31000, FROST, 65686), aura(removed, FROST, 67297, 1)]
        with tempfile.TemporaryDirectory() as folder:
            rows = vk.touches(load(folder, twins_pull() + extra))
        return next(row for row in rows if row["t"] == 30000)

    def test_a_click_on_the_held_colour_that_leaves_the_touch_up(self):
        touch = self.touch(50000)
        self.assertEqual((touch["clicks"], touch["reclick"], touch["ended"]), (1, "kept", "expired"))

    def test_a_click_on_the_held_colour_that_ends_the_touch(self):
        touch = self.touch(31200)
        self.assertEqual((touch["clicks"], touch["reclick"]), (1, "cleared"))

    def test_a_swap_is_no_reclick(self):
        with tempfile.TemporaryDirectory() as folder:
            first = vk.touches(load(folder, twins_pull() + [cast(25000, FROST, 65686)]))[0]
        self.assertEqual((first["clicks"], first["reclick"], first["ended"]), (1, None, "swap"))


class TwoBrokenPacts(unittest.TestCase):
    def test_a_dead_bots_duty_does_not_carry_into_the_next_pact(self):
        with tempfile.TemporaryDirectory() as folder:
            rows = vk.pacts(load(folder, pact_pull()))
        self.assertEqual([row["broke"] for row in rows], [True, True])
        self.assertEqual(rows[0]["duty"], [FROST])
        self.assertEqual(rows[1]["duty"], [SHIV])


def reach_pull() -> list[dict]:
    """Forty seconds at the Light camp: Fjola parked over her tank until his step brings her in at 22 s,
    Eydis over hers throughout although her tank steps too."""
    records = [rec for rec in camp_pull() if rec["e"] in ("hdr", "pull", "unit")]
    records += [note(0, BULWARK, "tv.raid", "2"), note(0, BULWARK, "tv.camp", "1"), *camp_stands(0, "light"),
                note(0, BULWARK, "tv.tank", "fjola"), note(0, AEGIS, "tv.tank", "eydis"),
                note(0, BULWARK, "tv.step", "none"), note(0, AEGIS, "tv.step", "none"),
                note(20000, BULWARK, "tv.step", "out"), note(22000, BULWARK, "tv.step", "back"),
                note(23500, BULWARK, "tv.step", "none"),
                note(25000, AEGIS, "tv.step", "out"), note(27000, AEGIS, "tv.step", "none")]
    away = math.atan2(L_FTANK[1] - L_FJOLA[1], L_FTANK[0] - L_FJOLA[0])
    for when in range(0, 41000, 1000):
        fjola = L_FJOLA if when >= 22000 else L_FTANK
        health = 90.0 - 0.002 * min(when, 22000) - 0.001 * max(when - 22000, 0)
        records.append({"t": when, "e": "snap", "hz": [], "u": [
            [FJOLA, *fjola, CZ + 6.0, away, health, 0.0, BULWARK, 0, 0, 0, 0],
            [EYDIS, *L_ETANK, CZ + 6.0, away, health, 0.0, AEGIS, 0, 0, 0, 0],
            [BULWARK, *L_FTANK, CZ, 0.0, 100.0, 100.0, FJOLA, 0, 0, 0, 0],
            [AEGIS, *L_ETANK, CZ, 0.0, 100.0, 100.0, EYDIS, 0, 0, 0, 0],
            [SHIV, *L_STACK, CZ, 0.0, 100.0, 100.0, FJOLA, 0, 0, 0, 0],
            [TIDE, *L_STACK, CZ, 0.0, 100.0, 100.0, 0, 0, 0, 0, 0]]})
    return records + [{"t": 40000, "e": "end", "out": "kill"}]


class Reach(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        cls.trace = load(cls.folder.name, reach_pull())

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_only_held_time_near_a_twin_counts_as_reach(self):
        rows = vk.reach_rows(self.trace)
        self.assertEqual({key: rows[key] for key in ("melee", "fjola", "eydis", "either", "flat", "near", "behind")},
                         {"melee": 30000, "fjola": 18000, "eydis": 0, "either": 18000, "flat": 18000, "near": 18000,
                          "behind": 18000})

    def test_a_twin_a_yard_past_true_reach_still_counts_on_the_flat_ground_measure(self):
        records = reach_pull()
        for rec in records:
            if rec["e"] == "snap":
                rec["u"][0][1:3] = (L_STACK[0], L_STACK[1] + 11.0)
        with tempfile.TemporaryDirectory() as folder:
            rows = vk.reach_rows(load(folder, records))
        self.assertEqual((rows["either"], rows["flat"]), (0, 30000))

    def test_the_distance_off_the_stack_and_the_health_lost_by_reach(self):
        rows = vk.reach_rows(self.trace)
        self.assertAlmostEqual(min(rows["off"]["fjola"]), math.dist(L_FJOLA, L_STACK))
        self.assertAlmostEqual(max(rows["off"]["fjola"]), math.dist(L_FTANK, L_STACK))
        self.assertAlmostEqual(rows["loss"][True][0] / rows["loss"][True][1], 0.001, places=4)
        self.assertAlmostEqual(rows["loss"][False][0] / rows["loss"][False][1], 0.002, places=4)

    def test_a_step_lasts_until_the_tank_is_back_and_tells_whether_she_came_in(self):
        steps = [(step["tank"], step["twin"], step["t"], step["ms"], step["in"]) for step in vk.tank_steps(self.trace)]
        self.assertEqual(steps, [(BULWARK, "fjola", 20000, 3500, True), (AEGIS, "eydis", 25000, 2000, False)])

    def test_a_step_ends_when_its_tank_dies(self):
        records = [rec for rec in reach_pull() if not (rec.get("g") == AEGIS and rec["t"] == 27000)]
        records.insert(-1, {"t": 26000, "e": "death", "g": AEGIS, "killer": EYDIS, "cause": "melee"})
        with tempfile.TemporaryDirectory() as folder:
            steps = vk.tank_steps(load(folder, records))
        self.assertEqual([(step["twin"], step["ms"]) for step in steps], [("fjola", 3500), ("eydis", 1000)])

    def test_the_section_prints(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            vk.show_reach(self.trace)
        self.assertIn("near Fjola 60.0%, Eydis 0.0%, neither 40.0%", out.getvalue())
        self.assertIn("steps 1, she came in 1, median 3.5s", out.getvalue())
        self.assertIn("eydis 2.0s still out", out.getvalue())

    def test_a_window_pools_the_pulls_its_report_lists(self):
        with tempfile.TemporaryDirectory() as folder:
            root = pathlib.Path(folder)
            lines = [json.dumps(rec) for rec in reach_pull()]
            for name in ("one", "two"):
                (root / f"649_{name}.ndjson").write_text("\n".join(lines) + "\n", encoding="utf-8")
            report = root / "w1.md"
            report.write_text("| 1 | toc1 (A) | tr-1 | kill | 0:40 | 649_one.ndjson |\n"
                              "| 2 | toc2 (B) | tr-2 | kill | 0:40 | 649_two.ndjson |\n"
                              "| 3 | toc3 (C) | tr-3 | kill | 0:40 | 649_gone.ndjson |\n", encoding="utf-8")
            out = io.StringIO()
            with mock.patch.object(vk, "ProcessPoolExecutor", ThreadPoolExecutor), contextlib.redirect_stdout(out):
                vk.show_window(["--window", "--traces", folder, str(report)])
        self.assertIn("w1: 2 of 3 pulls read", out.getvalue())
        self.assertIn("all: 2 kills of 2, engage to kill median 0:40", out.getvalue())
        self.assertIn("steps 2, she came in 2", out.getvalue())
        self.assertNotIn("C:", out.getvalue())


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_boss(self):
        trace = Trace(FULL)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            vk.show_banner(trace)
            for _, _, section in vk.SECTIONS:
                section(trace)
        text = out.getvalue()
        self.assertIn("not a Twin Val'kyr pull", text)
        self.assertIn("no essence or Surge rows", text)
        self.assertIn("no Pact cast", text)
        self.assertIn("Fjola and Eydis were never sampled alive", text)
        self.assertIn("no melee damage dealer on the stack was sampled", text)


if __name__ == "__main__":
    unittest.main()

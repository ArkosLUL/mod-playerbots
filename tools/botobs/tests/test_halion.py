"""Tests for the Halion reader on one synthetic 25-man heroic pull.

    python -m unittest discover -s tools/botobs/tests

The pull is made up, so it proves what each section reads and nothing about the fight.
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
from unittest import mock

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import halion  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

HALION = (1 << 32) + 1
TWILIGHT = (1 << 32) + 2
INFERNO = (1 << 32) + 3
EMBER = (1 << 32) + 4
LATE_EMBER = (1 << 32) + 5
TANK = 9101
INNER = 9102
ROGUE = 9103
MAGE = 9104
PRIEST = 9105
PALADIN = 9106
PLAYER = 9107
DRUID = 9108
MIDDLE = halion.ROOM


def note(when: int, key: str, text, guid: int = 0) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": str(text)}


def aura(when: int, guid: int, spell: int, removed: int = 0, stacks: int = 1) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": HALION, "sp": spell, "r": removed, "st": stacks, "dur": -1, "p": 0}


def hit(when: int, guid: int, spell: int, amount: int = 9000, source: int = HALION, absorbed: int = 0,
        health: float = 60.0) -> dict:
    return {"t": when, "e": "dmg", "s": source, "d": guid, "sp": spell, "a": amount, "ab": absorbed, "hp": health}


def row(guid: int, x: float = MIDDLE[0], y: float = MIDDLE[1], health: float = 100.0, target: int = 0,
        dealt: int = 0) -> list:
    return [guid, x, y, 72.9, 0.0, health, 100, target, 0, 0, 0, dealt, 0, 0]


def off_home(when: int) -> float:
    return MIDDLE[0] + (12.0 if 4000 <= when < 16_000 else 0.0)


def snaps() -> list[dict]:
    rows = []
    for step in range(0, 201):
        when = step * 1000
        outside = sum(100_000 if not 60_000 <= tick * 1000 < 70_000 else 20_000 for tick in range(1, step + 1))
        carried = MIDDLE[0] + (40.0 if 21_000 <= when <= 26_000 else 0.0)
        units = [row(TANK), row(ROGUE, dealt=outside), row(MAGE, x=carried, dealt=outside // 2),
                 row(PLAYER, dealt=outside // 10),
                 row(HALION, x=off_home(when), health=max(100.0 - step / 4, 1.0), target=TANK),
                 row(TWILIGHT, target=PALADIN if when >= 100_000 else INNER)]
        if 30_000 <= when <= 50_000:
            units.append(row(INFERNO, health=90.0, target=TANK if when > 33_000 else ROGUE))
        if 34_000 <= when <= 66_000:
            units.append(row(EMBER, x=MIDDLE[0] + (26.0 if when > 45_000 else 8.0), health=50.0,
                             target=INNER if when > 46_000 else ROGUE))
        rows.append({"t": when, "e": "snap", "u": units, "hz": []})
    return rows


def pull() -> list[dict]:
    combustion, consumption = 74562, 74792
    return [
        {"e": "hdr", "v": 20, "ts": 1792000000000, "map": 724, "inst": 9, "diff": 3, "boss": "halion",
         "cfg": {"cheats": "", "iccbuffs": 0},
         "roster": [{"g": TANK, "n": "Bulwark", "r": "tank", "c": 1, "h": 0},
                    {"g": INNER, "n": "Aegis", "r": "tank", "c": 2, "h": 0},
                    {"g": ROGUE, "n": "Shiv", "r": "melee", "c": 4, "h": 0},
                    {"g": MAGE, "n": "Frost", "r": "ranged", "c": 8, "h": 0},
                    {"g": PRIEST, "n": "Mend", "r": "heal", "c": 5, "h": 0},
                    {"g": PALADIN, "n": "Lay", "r": "heal", "c": 2, "h": 0},
                    {"g": DRUID, "n": "Moss", "r": "heal", "c": 11, "h": 0},
                    {"g": PLAYER, "n": "Olaf", "r": "ranged", "c": 3, "h": 1}]},
        {"t": 0, "e": "pull", "boss": "halion", "src": "bossstate"},
        {"t": 0, "e": "unit", "g": HALION, "en": halion.HALION, "n": "Halion", "b": 1, "mhp": 76_000_000},
        {"t": 0, "e": "unit", "g": TWILIGHT, "en": halion.TWILIGHT_HALION, "n": "Twilight Halion", "b": 1},
        {"t": 30_000, "e": "unit", "g": INFERNO, "en": halion.LIVING_INFERNO, "n": "Living Inferno", "mhp": 1_078_480},
        {"t": 34_000, "e": "unit", "g": EMBER, "en": halion.LIVING_EMBER, "n": "Living Ember", "mhp": 262_880},
        {"t": 0, "e": "spell", "sp": 31821, "n": "Aura Mastery"},
        *snaps(),
        note(0, "hal.phase", 1), note(60_000, "hal.phase", 2), note(120_000, "hal.phase", 3),
        *(note(0, "hal.realm", "physical", guid) for guid in (TANK, INNER, ROGUE, MAGE, PRIEST, PALADIN)),
        note(62_000, "hal.realm", "twilight", INNER), note(65_000, "hal.realm", "twilight", ROGUE),
        note(66_000, "hal.realm", "twilight", MAGE), note(128_000, "hal.realm", "physical", MAGE),
        note(60_500, "hal.entry", 1), note(64_000, "hal.entry", 2),
        note(60_000, "hal.side", 2, ROGUE), note(120_000, "hal.side", 1, MAGE), note(120_000, "hal.side", 2, PRIEST),
        note(0, "hal.tank", TANK), note(60_000, "hal.tank", 0), note(121_500, "hal.tank", TANK),
        note(62_500, "hal.twitank", INNER),
        aura(64_000, PLAYER, halion.REALM_AURA),
        note(23_500, "hal.meteor", 1), note(33_000, "hal.meteor", 0),
        note(63_000, "hal.meteor", 2), note(72_000, "hal.meteor", 0),
        note(0, "hal.embers", 0), note(34_000, "hal.embers", 1), note(66_500, "hal.embers", 0),
        note(0, "hal.infernos", 0), note(30_000, "hal.infernos", 1), note(50_500, "hal.infernos", 0),
        note(0, "hal.duty", 1, TANK), note(0, "hal.duty", 2, INNER),
        note(44_500, "hal.grip", EMBER, ROGUE), note(47_000, "hal.grip", 0, ROGUE),
        {"t": 45_000, "e": "cast", "s": ROGUE, "sp": halion.DEATH_GRIP, "tgt": EMBER},
        note(55_000, "hal.grip", EMBER, MAGE), note(57_000, "hal.grip", 0, MAGE),
        hit(30_000, MAGE, 75879, 80_000),
        hit(35_000, ROGUE, 75952), hit(36_000, ROGUE, 75949),
        hit(40_000, INFERNO, 48638, 400_000, ROGUE), hit(41_000, EMBER, 48638, 200_000, ROGUE),
        *(hit(1000 + index * 1500, TANK, 0, 30_000 + index * 500, absorbed=1000, health=80.0 - index)
          for index in range(10)),
        hit(14_000, ROGUE, 74528),
        note(12_000, "hal.defensive", "shield wall", TANK), note(20_000, "hal.defensive", "idle", TANK),
        aura(20_000, MAGE, combustion), aura(20_000, MAGE, 74567), aura(22_000, MAGE, 74567, stacks=2),
        note(24_500, "hal.dispel", MAGE, PRIEST), aura(25_000, MAGE, combustion, removed=1),
        hit(25_100, ROGUE, 74607), hit(27_000, ROGUE, 75884),
        aura(82_000, ROGUE, consumption),
        aura(97_000, MAGE, halion.SNARES[1]), aura(98_000, MAGE, halion.SNARES[1]),
        aura(100_000, MAGE, halion.SNARES[1], removed=1),
        note(0, "hal.shift", "free", DRUID), aura(97_000, DRUID, halion.SNARES[1]),
        note(97_100, "hal.shift", "busy", DRUID), note(97_600, "hal.shift", "shift", DRUID),
        aura(97_600, DRUID, halion.SNARES[1], removed=1), note(97_700, "hal.shift", "free", DRUID),
        note(83_000, "hal.cutter", 1), note(92_000, "hal.cutter", 0),
        note(80_000, "hal.walk", "stand", ROGUE), note(84_000, "hal.walk", "beam", ROGUE),
        hit(85_000, ROGUE, halion.CUTTER_HITS[3], source=TWILIGHT),
        {"t": 86_000, "e": "death", "g": ROGUE, "killer": TWILIGHT, "blow": [TWILIGHT, 9000],
         "rewind": [[86_000, TWILIGHT, halion.CUTTER_HITS[3], 48_000]]},
        note(82_500, "hal.cover", 1, PALADIN), note(96_500, "hal.cover", 0, PALADIN),
        {"t": 83_300, "e": "cast", "s": PALADIN, "sp": 31821, "tgt": 0},
        note(130_000, "hal.lust", 1, PALADIN), note(140_000, "hal.lust", 0, PALADIN),
        {"t": 131_000, "e": "cast", "s": PALADIN, "sp": 32182, "tgt": 0},
        note(61_000, "hal.external", INNER, PRIEST), note(63_000, "hal.external", INNER, PRIEST),
        note(63_000, "hal.external", 0, PRIEST),
        {"t": 61_400, "e": "cast", "s": PRIEST, "sp": 33206, "tgt": INNER},
        note(70_000, "hal.external", INNER, MAGE), note(74_000, "hal.external", 0, MAGE),
        note(0, "hal.lead", 0), note(4_500, "hal.lead", 1), note(15_500, "hal.lead", 0),
        note(100_500, "hal.lead", 2), note(102_000, "hal.lead", 0),
        hit(75_000, INNER, halion.CLEAVE, source=TWILIGHT), hit(75_000, MAGE, halion.CLEAVE, source=TWILIGHT),
        hit(75_010, PRIEST, halion.CLEAVE, source=TWILIGHT), hit(76_000, INNER, halion.CLEAVE, source=TWILIGHT),
        hit(110_000, DRUID, halion.CLEAVE, source=TWILIGHT),
        {"t": 110_000, "e": "death", "g": DRUID, "killer": TWILIGHT, "blow": [TWILIGHT, 40_000],
         "rewind": [[110_000, TWILIGHT, halion.CLEAVE, 40_000]]},
        note(108_000, "hal.side", 1, DRUID), note(108_000, "hal.realm", "twilight", DRUID),
        note(0, "hal.aura", 1, PALADIN),
        note(0, "hal.hold", "opener", MAGE), note(6_000, "hal.hold", "none", MAGE),
        *(note(0, "hal.burst", "open", guid) for guid in (MAGE, ROGUE)),
        note(50_000, "hal.burst", "before", MAGE), note(60_000, "hal.burst", "crossing", MAGE),
        note(66_000, "hal.burst", "open", MAGE), note(52_000, "hal.burst", "before", ROGUE),
        note(60_000, "hal.burst", "crossing", ROGUE), note(65_000, "hal.burst", "open", ROGUE),
        {"t": 53_000, "e": "veto", "g": MAGE, "m": halion.BURST_HOLD, "a": "icy veins"},
        note(54_000, "hal.burstlet", "use trinket", ROGUE), note(54_000, "hal.burstlet", "use tinker", ROGUE),
        note(54_500, "hal.burstlet", "use trinket", ROGUE), note(60_000, "hal.burstlet", "", ROGUE),
        note(120_000, "hal.corpphys", 5), note(120_000, "hal.corptwi", 5),
        note(190_000, "hal.burn", 1),
        {"t": 200_000, "e": "end", "out": "wipe"},
    ]


def load(records: list[dict]) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / "724_9_halion_1792000000.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def printed(show, trace: Trace) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        show(trace)
    return out.getvalue()


class HalionReader(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(pull())

    def test_the_clock_splits_damage_by_phase_and_realm(self):
        first, second, third = halion.clock_rows(self.trace)
        self.assertEqual((first["phase"], first["ms"]), ("1", 60_000))
        self.assertEqual(first["split"][halion.TWILIGHT], 0)
        self.assertEqual(first["adds"], 600_000)
        self.assertGreater(second["split"][halion.TWILIGHT], second["split"][halion.PHYSICAL])
        self.assertGreater(third["split"][halion.PHYSICAL], 0)
        text = printed(halion.show_clock, self.trace)
        self.assertIn("clock: 3:20.000 of 8:00.000, 50% left on the dragon", text)
        self.assertIn("10,000 of it into adds", text)
        self.assertIn("twilight ", text)

    def test_a_change_of_phase_says_what_it_cost(self):
        first, second = halion.change_rows(self.trace)
        self.assertEqual((first["phase"], first["held"], first["back"]), ("2", 2500, 10_000))
        self.assertAlmostEqual(first["lost"], 8.0, places=1)
        self.assertEqual((second["phase"], second["held"], second["moved"]), ("3", 1500, [8000]))
        self.assertIn("change at 75%: dragon held after 2.5 s", printed(halion.show_clock, self.trace))

    def test_a_human_without_a_probe_is_placed_by_the_aura(self):
        realms = halion.Realms(self.trace)
        self.assertEqual((realms.at(PLAYER, 30_000), realms.at(PLAYER, 70_000)), (halion.PHYSICAL, halion.TWILIGHT))
        self.assertEqual((realms.at(MAGE, 70_000), realms.at(MAGE, 130_000)), (halion.TWILIGHT, halion.PHYSICAL))

    def test_swings_count_what_shields_took(self):
        sizes = halion.swings(self.trace)["Halion", TANK]
        self.assertEqual((len(sizes), min(sizes), max(sizes)), (10, 31_000, 35_500))
        text = printed(halion.show_tanks, self.trace)
        self.assertIn("Halion on Bulwark: 10 swings, middle 33,250, one in ten over 35,500, hardest 35,500", text)
        self.assertIn("breath on others: Shiv x1", text)
        self.assertIn("own cooldowns shield wall x1", text)

    def test_a_cone_on_others_says_who_held_him(self):
        breath, held, loose = halion.cone_rows(self.trace)
        self.assertEqual((breath["name"], breath["realm"], breath["hit"]), ("breath", halion.PHYSICAL, [ROGUE]))
        self.assertEqual(round(breath["off"]), 12)
        self.assertEqual((held["name"], held["on"], held["hit"], held["died"]), ("Cleave", INNER, [MAGE, PRIEST], 0))
        self.assertEqual((loose["on"], loose["hit"], loose["died"]), (PALADIN, [DRUID], 1))
        text = printed(halion.show_cones, self.trace)
        self.assertIn("cones on others: 3, 1 deaths", text)
        self.assertIn("twilight Cleave, on a tank: 1, 2 hits, 0 deaths", text)
        self.assertIn("1:50.000  twilight Cleave hit 1, killed 1, he was on Lay (heal), dragon 1 yd off home", text)

    def test_a_dragon_off_home_is_timed(self):
        outside, inside = halion.stray_rows(self.trace)
        self.assertEqual((outside["away"], outside["settled"], outside["led"]), (12_000, 16_000, 1))
        self.assertEqual((inside["away"], inside["settled"], inside["led"]), (0, 0, 1))

    def test_a_job_written_again_is_one_job(self):
        cast, idle = halion.external_rows(self.trace)
        self.assertEqual((cast["by"], cast["cast"], idle["by"], idle["cast"]), (PRIEST, True, MAGE, False))
        self.assertIn("told and not cast within 3 s: 1:10.000 Frost (ranged)", printed(halion.show_covers, self.trace))

    def test_a_dead_player_missed_no_realm(self):
        self.assertEqual(halion.never_on_side(self.trace), [(PRIEST, halion.TWILIGHT)])

    def test_deaths_to_one_blow_share_a_line(self):
        blow = {"phase": "phase 1", "blow": "Cleave"}
        rows = [{"t": 1000, "guid": MAGE, **blow}, {"t": 2500, "guid": ROGUE, **blow}, {"t": 9000, "guid": TANK, **blow}]
        self.assertEqual([len(group) for group in halion.death_groups(rows)], [2, 1])
        text = printed(halion.show_deaths, self.trace)
        self.assertIn("deaths: 2, by blow:", text)
        self.assertIn("1:50.000  phase 2 (twilight), ", text)

    def test_every_section_has_readable_help(self):
        out = io.StringIO()
        with mock.patch.object(sys, "argv", ["halion.py", "--help"]), contextlib.redirect_stdout(out):
            with self.assertRaises(SystemExit) as stopped:
                halion.main()
        self.assertEqual(stopped.exception.code, 0)
        self.assertIn("--cones", out.getvalue())

    def test_a_meteor_names_its_target_and_its_victims(self):
        first, second = halion.meteor_rows(self.trace)
        self.assertEqual((first["on"], first["hit"], dict(first["burned"])), ("the ball", [MAGE], {ROGUE: 2}))
        self.assertEqual((second["on"], second["embers"], second["infernos"]), ("the tank", "1", "0"))

    def test_adds_left_at_the_next_meteor_and_ember_health(self):
        text = printed(halion.show_adds, self.trace)
        self.assertIn("Ember health 262,880 to 262,880", text)
        self.assertIn("1:03.000  next meteor marked with 1 Ember(s) and 0 Inferno(s) still alive", text)
        self.assertIn("1 Inferno, the last seen 20 s after the first, on Bulwark 17.0 s, Shiv 3.0 s", text)

    def test_a_grip_says_how_far_and_whether_the_tank_got_it(self):
        cast, idle = halion.grip_rows(self.trace)
        self.assertEqual((cast["by"], cast["from"], cast["to"], cast["tank"]), (ROGUE, 8.0, 26.0, 2000))
        self.assertEqual((idle["by"], idle["cast"], idle["tank"]), (MAGE, None, None))
        text = printed(halion.show_adds, self.trace)
        self.assertIn("from 8 yd off the Inferno to 26 yd, the Ember tank had it after 2.0 s", text)
        self.assertIn("Frost (ranged): never cast", text)

    def test_a_carrier_row_has_slot_stacks_dispeller_and_blast(self):
        combustion, consumption = halion.carrier_rows(self.trace)
        self.assertEqual((combustion["guid"], combustion["held"], combustion["stacks"], combustion["by"]),
                         (MAGE, 5000, 2, PRIEST))
        self.assertAlmostEqual(combustion["out"], 40.0, places=1)
        self.assertEqual(combustion["caught"], [ROGUE])
        self.assertTrue(consumption["died"])
        self.assertIn("stood in a Combustion patch: Shiv x1", printed(halion.show_carriers, self.trace))

    def test_a_druid_who_shifts_is_free_before_the_rest(self):
        mage, druid = halion.snare_rows(self.trace)
        self.assertEqual((mage["guid"], mage["times"], mage["ms"], mage["shifts"]), (MAGE, 1, 3000, 0))
        self.assertEqual((druid["guid"], druid["ms"], druid["shifts"], dict(druid["why"])),
                         (DRUID, 600, 1, {"busy": 500}))
        text = printed(halion.show_carriers, self.trace)
        self.assertIn("Moss (heal), druid, slowed 1x for 0.6 s, longest 0.6 s, shifted 1x, waited: busy 0.5 s", text)
        self.assertIn("everybody else slowed 1x, 3.0 s each", text)

    def test_a_cutter_says_what_its_victims_were_doing(self):
        cut, = halion.cutter_rows(self.trace)
        self.assertEqual((dict(cut["hit"]), cut["doing"]), ({ROGUE: 1}, {ROGUE: "beam"}))
        self.assertIn("hit Shiv x1 (beam)", printed(halion.show_cutter, self.trace))

    def test_turns_that_come_back_are_for_nothing(self):
        trace = load([
            *(rec for rec in pull() if rec.get("k") not in ("hal.cutter", "hal.face")),
            note(80_000, "hal.cutter", 1), note(90_000, "hal.cutter", 0),
            note(110_000, "hal.cutter", 1), note(120_000, "hal.cutter", 0),
            note(70_000, "hal.face", 350), note(92_000, "hal.face", 30), note(95_000, "hal.face", 10),
            note(108_000, "hal.face", 90)])
        self.assertEqual(halion.turn_rows(trace), [{"t": 90_000, "turned": 60, "net": 20}])
        self.assertIn("the plan turned 60 deg in the middle, 40 of it for nothing", printed(halion.show_cutter, trace))

    def test_a_fallen_tank_says_what_he_had_left_and_whom_the_dragon_took(self):
        trace = load(sorted([
            *(rec for rec in pull() if rec["e"] == "hdr" or rec["e"] != "end"),
            {"t": 95_000, "e": "cast", "s": INNER, "sp": 498, "tgt": INNER},
            hit(98_000, INNER, 0, 40_000, source=TWILIGHT), hit(99_400, INNER, 74806, 30_000, source=TWILIGHT),
            {"t": 99_500, "e": "death", "g": INNER, "killer": TWILIGHT, "blow": [TWILIGHT, 30_000], "rewind": []},
            note(100_200, "hal.walk", "lure", PALADIN)], key=lambda rec: rec.get("t", -1)))
        fall, = halion.fall_rows(trace)
        self.assertEqual((fall["guid"], fall["realm"], fall["left"]), (INNER, halion.TWILIGHT, []))
        self.assertEqual([amount for _, _, amount in fall["hits"]], [40_000, 30_000])
        self.assertEqual((fall["taken"], fall["lured"], fall["killed"], fall["loose"]), ([PALADIN], [PALADIN], 1, None))
        text = printed(halion.show_falls, trace)
        self.assertIn("then on Lay", text)
        self.assertIn("1 ran to the tank's place, cones killed 1, no tank took it", text)

    def test_a_meteor_is_ground_only_as_it_lands(self):
        marker = (1 << 32) + 9
        trace = load([*(rec for rec in pull() if rec["e"] != "end"),
                      {"t": 200_000, "e": "unit", "g": marker, "en": halion.METEOR_MARKER, "n": "Meteor Strike"},
                      {"t": 200_000, "e": "snap", "u": [row(marker)], "hz": []}])
        area, = halion.walk_areas(trace)
        self.assertEqual((area.start, area.stop), (205_500, 206_800))
        self.assertTrue(area.covers((MIDDLE[0] + 12.0, MIDDLE[1]), 206_000))
        self.assertFalse(area.covers((MIDDLE[0] + 14.0, MIDDLE[1]), 206_000))

    def test_a_beam_turns_and_hits_only_those_inside(self):
        trace = load(sorted([*pull(), note(82_900, "hal.beam", 90)], key=lambda rec: rec.get("t", -1)))
        beam, = halion.walk_areas(trace)
        self.assertEqual((beam.name, beam.start, beam.stop), ("Twilight Cutter", 83_000, 92_000))
        north, east = (MIDDLE[0], MIDDLE[1] + 20.0), (MIDDLE[0] + 20.0, MIDDLE[1])
        diagonal = (MIDDLE[0] + 14.0, MIDDLE[1] + 14.0)
        self.assertTrue(beam.covers(north, 83_000) and beam.covers(east, 83_000))
        self.assertFalse(beam.covers(diagonal, 83_000) or beam.covers(north, 87_000))
        self.assertTrue(beam.covers(diagonal, 88_500))
        self.assertTrue(beam.hits(MAGE, 88_500))
        self.assertFalse(beam.hits(TANK, 88_500))
        self.assertEqual(halion.walk_areas(self.trace), [])

    def test_the_race_counts_the_damage_lost(self):
        names = {7386: "Sunder Armor", 8647: "Expose Armor"}
        extra = [*({"t": 0, "e": "spell", "sp": spell, "n": name} for spell, name in names.items()),
                 note(80_000, "hal.hold", "threat", MAGE), note(90_000, "hal.hold", "none", MAGE),
                 {"t": 80_000, "e": "cast", "s": ROGUE, "sp": halion.TRICKS, "tgt": INNER},
                 {"t": 80_100, "e": "cast", "s": ROGUE, "sp": halion.TRICKS, "tgt": INNER},
                 {"t": 85_500, "e": "cast", "s": ROGUE, "sp": halion.TRICKS, "tgt": MAGE},
                 {"t": 50_000, "e": "cast", "s": ROGUE, "sp": halion.TRICKS, "tgt": INNER},
                 {"t": 80_000, "e": "cast", "s": ROGUE, "sp": 8647, "tgt": TWILIGHT},
                 {"t": 90_000, "e": "cast", "s": ROGUE, "sp": 7386, "tgt": TWILIGHT},
                 {**hit(42_000, EMBER, 48638, 200_000, ROGUE), "ok": 5680}]
        records = [rec for rec in pull() if rec["e"] != "death"]
        found = halion.race_row(load(sorted([*records, *extra], key=lambda rec: rec.get("t", -1))))
        self.assertEqual(found["threat"], 10_000)
        self.assertEqual(found["redirects"], [1, 2])
        self.assertEqual(found["armor"], {"2": [40_000, 48_000], "3": [0, 80_000]})
        self.assertEqual(found["embers"], {"1": [1.5], "3": []})
        self.assertIsNone(found["left"])
        text = "\n".join(halion.race_lines([found]))
        self.assertIn("for threat in phase two (median): 10 s", text)
        self.assertIn("50% (n 2) on a tank", text)
        self.assertIn("phase 2 83%, phase 3 0%", text)
        self.assertIn("phase 1 1.50 (n 1)", text)

    def test_covers_say_whether_they_were_cast(self):
        text = printed(halion.show_covers, self.trace)
        self.assertIn("heroism: 2:11.000 by Lay", text)
        self.assertIn("Aura Mastery for Lay, cast 0.8 s later", text)
        self.assertIn("externals on tanks: 2, Aegis x2", text)

    def test_the_guide_grades_what_the_living_raid_did(self):
        self.assertEqual(halion.standing_until(self.trace), halion.rs.pull_end(self.trace))
        text = printed(halion.show_guide, self.trace)
        self.assertRegex(text, r"home inside +pass")
        self.assertRegex(text, r"beams +FAIL +1 volleys, hit Shiv ")
        self.assertRegex(text, r"carriers +FAIL +2 carriers, 1 late, blasts caught 1")
        self.assertRegex(text, r"adds +FAIL")

    def test_heroism_belongs_to_the_pull(self):
        self.assertEqual(halion.guide_heroism(self.trace), (False, "cast at 2:11.000"))
        cast = {"t": 7000, "e": "cast", "s": PALADIN, "sp": 32182, "tgt": 0}
        self.assertEqual(halion.guide_heroism(load([*pull()[:-1], cast, pull()[-1]])), (True, "cast at 0:07.000"))
        silent = load([rec for rec in pull() if rec.get("sp") not in halion.LUSTS])
        self.assertIsNone(halion.guide_heroism(silent)[0])
        with mock.patch.dict(silent.classes, {PALADIN: halion.SHAMAN}):
            self.assertEqual(halion.guide_heroism(silent), (False, "never cast"))

    def test_embers_left_to_their_tank_are_no_living_wave(self):
        marks = [note(34_500, "hal.meteor", 0), note(35_000, "hal.meteor", 1)]
        alone = [*pull()[:-1], *marks, note(34_600, "hal.infernos", 0), pull()[-1]]
        found = halion.guide_adds(load(alone))[1]
        left = halion.guide_adds(load([*alone[:-1], note(34_700, "hal.left", 1), alone[-1]]))[1]
        self.assertEqual((found.split()[0], left.split()[0]), ("2", "0"))

    def test_a_pet_with_the_dragon_is_no_loose_dragon(self):
        self.assertEqual(halion.guide_loose(self.trace), (True, "never"))
        pets = [*pull()[:-1], note(150_000, "hal.tank", (1 << 32) + 77), note(160_000, "hal.tank", TANK), pull()[-1]]
        self.assertEqual(halion.guide_loose(load(pets)), (True, "never"))

    def test_a_job_that_ends_is_no_second_job(self):
        text = printed(halion.show_covers, self.trace)
        self.assertIn("raid covers: 1\n", text)
        self.assertEqual(text.count("told to cast it"), 1)
        self.assertEqual(text.count("never cast"), 0)

    def test_holds_and_walks_are_shares_of_bot_time(self):
        text = printed(halion.show_holds, self.trace)
        self.assertIn("everything on the dragon from 3:10.000", text)
        self.assertIn("held back in phase 1: opener 10.0%", text)
        self.assertIn("on the move in phase 2 (twilight):", text)

    def test_cooldowns_say_how_long_they_waited_at_a_change(self):
        first, second = halion.burst_rows(self.trace)
        self.assertEqual((first["before"], first["crossing"]),
                         ({MAGE: 10_000, ROGUE: 8000}, {MAGE: 6000, ROGUE: 5000}))
        self.assertEqual((second["before"], second["crossing"]), ({}, {}))
        text = printed(halion.show_holds, self.trace)
        self.assertIn("cooldowns at 75%: 2 held 9.0 s before it (longest 10.0 s), 2 held 5.5 s on the way over", text)
        self.assertIn("  waited: icy veins x1", text)
        self.assertIn("Shiv (melee) was let go with use trinket, waiting would have cost a use", text)
        self.assertEqual([rec["txt"] for rec in first["let"]], ["use trinket", "use tinker"])
        self.assertIn("cooldowns at 50%: nobody held any", text)

    def test_the_portal_opens_for_the_tank_first(self):
        text = printed(halion.show_realms, self.trace)
        self.assertIn("1:00.500  portal open for the twilight tank", text)
        self.assertIn("1:04.000  portal open for the raid", text)

    def test_the_opening_says_whom_he_was_on_and_what_a_shout_did(self):
        snapped = {"t": 2500, "e": "snap", "u": [row(HALION, target=PRIEST)], "hz": []}
        shout = {"t": 6500, "e": "cast", "s": INNER, "sp": halion.AREA_TAUNTS[0], "tgt": 0}
        late = {"t": 50_500, "e": "cast", "s": INNER, "sp": halion.AREA_TAUNTS[0], "tgt": 0}
        turned = {"t": 7500, "e": "snap", "u": [row(HALION, target=INNER)], "hz": []}
        trace = load(sorted([*pull(), snapped, shout, turned, late, hit(8000, ROGUE, halion.CLEAVE)],
                            key=lambda rec: rec.get("t", -1)))
        opening = halion.opening_row(trace)
        self.assertEqual((dict(opening["loose"]), opening["hit"], opening["died"]), ({PRIEST: 500}, [ROGUE], []))
        self.assertEqual([row["turned"] for row in halion.shout_rows(trace)], [True, False])
        text = printed(halion.show_opening, trace)
        self.assertIn("no tank: Mend (heal) 0.5 s", text)
        self.assertIn("0:06.500  area taunt by Aegis (tank), Halion turned on him", text)
        self.assertEqual(halion.guide_shouts(trace), (False, "1 turned Halion"))
        self.assertFalse(halion.guide_opening(trace)[0])
        self.assertTrue(halion.guide_opening(self.trace)[0])

    def test_the_entry_says_who_followed_the_tank(self):
        self.assertEqual(halion.guide_followers(self.trace), (False, "no healer followed"))
        trace = load(sorted([*pull(), note(68_000, "hal.realm", "twilight", PRIEST)], key=lambda rec: rec.get("t", -1)))
        entry = halion.entry_row(trace)
        self.assertEqual((entry["tank"], entry["after"], entry["healers"], entry["damage"]),
                         (INNER, 2000, [6000], [3000, 4000]))
        self.assertIsNone(entry["fell"])
        self.assertEqual(halion.guide_followers(trace), (True, "first healer 6.0 s after the tank"))
        with mock.patch.object(halion, "HEALERS_WITHIN_MS", 5900):
            self.assertFalse(halion.guide_followers(trace)[0])
        self.assertIn("then in the middle healers 6.0 s, damage 3.5 s", printed(halion.show_opening, trace))

    def test_a_beam_that_lands_as_it_goes_out_counts(self):
        trace = load(sorted([*pull(), hit(92_100, MAGE, halion.CUTTER_HITS[3], source=TWILIGHT)],
                            key=lambda rec: rec.get("t", -1)))
        cut, = halion.cutter_rows(trace)
        self.assertEqual(cut["hit"], {ROGUE: 1, MAGE: 1})

    def test_a_pull_that_never_left_phase_one_prints_every_section(self):
        early = [rec for rec in pull() if rec.get("t", 0) < 20_000] + [{"t": 20_000, "e": "end", "out": "wipe"}]
        trace = load(early)
        for flag, _, show in halion.SECTIONS:
            self.assertTrue(printed(show, trace), flag)

    def test_the_figures_a_heroic_round_is_judged_by(self):
        shout, shield, beacon = 47437, 49284, 53563
        names = {shout: "Demoralizing Shout", shield: "Earth Shield", beacon: "Beacon of Light"}
        extra = [*({"t": 0, "e": "spell", "sp": spell, "n": name} for spell, name in names.items()),
                 {"t": 10_000, "e": "cast", "s": TANK, "sp": shout}, {"t": 70_000, "e": "cast", "s": INNER, "sp": shout},
                 {"t": 70_000, "e": "cast", "s": PALADIN, "sp": 48782, "tgt": MAGE},
                 {"t": 71_000, "e": "cast", "s": PALADIN, "sp": 48782, "tgt": MAGE, "tr": 1},
                 aura(60_000, INNER, beacon), aura(80_000, INNER, shield),
                 hit(90_000, INNER, 0, source=TWILIGHT, health=100.0),
                 hit(150_000, ROGUE, halion.TAIL_LASH, source=TWILIGHT)]
        row = halion.figure_row(load(sorted([*pull(), *extra], key=lambda rec: rec.get("t", -1))))
        self.assertTrue(row["entered"] and row["third"])
        self.assertEqual(row["low"], {"2": [2, 3], "3": [0, 0]})
        self.assertFalse(row["early"] or row["handover"])
        self.assertEqual(row["casts"][0], 2)
        self.assertEqual(row["beacon"], [40, 40])
        self.assertEqual(row["shield"], [20, 40])
        self.assertEqual(row["weakof"]["1", "physical", "warrior"], 60)
        self.assertEqual(row["weak"]["1", "physical", "warrior"], 30)
        self.assertEqual(row["weak"]["2", "twilight", "paladin"], 30)
        self.assertEqual((row["beams"], row["tails"], row["others"]), (1, 1, 1))
        lines = "\n".join(halion.figure_lines([row]))
        self.assertIn("under 80%: phase 2 67% (n 3)", lines)
        self.assertIn("physical dragon weakened in phase 1, by his tank: warrior 50% (n 60)", lines)

    def test_a_curse_weakens_a_dragon_until_vindication_throws_it_off(self):
        curse, vindication = 50511, 26017
        named = [{"t": 0, "e": "spell", "sp": curse, "n": "Curse of Weakness"},
                 {"t": 0, "e": "spell", "sp": vindication, "n": "Vindication"}]
        casts = [{"t": 10_000, "e": "cast", "s": MAGE, "sp": curse, "tgt": HALION},
                 {"t": 30_000, "e": "cast", "s": TANK, "sp": vindication, "tgt": HALION, "tr": 1},
                 {"t": 45_000, "e": "cast", "s": MAGE, "sp": curse, "tgt": HALION}]
        trace = load(sorted([*pull(), *named, *casts], key=lambda rec: rec.get("t", -1)))
        spans = halion.weakened_spans(trace, halion.Realms(trace))
        self.assertEqual(spans[halion.PHYSICAL], [(10_000, 30_000), (30_000, 40_000), (45_000, 165_000)])
        self.assertEqual(halion.figure_row(trace)["curses"], 2)

    def test_what_keeps_the_raid_alive_is_counted(self):
        carried = [aura(150_000, MAGE, halion.CONSUMPTION), aura(159_000, MAGE, halion.CONSUMPTION, removed=1),
                   aura(160_000, ROGUE, halion.CONSUMPTION), aura(162_000, ROGUE, halion.CONSUMPTION, removed=1)]
        struck = [aura(84_000, DRUID, halion.REALM_AURA),
                  {"t": 86_500, "e": "death", "g": DRUID, "killer": TWILIGHT, "blow": [TWILIGHT, 40_000],
                   "rewind": [[86_500, TWILIGHT, halion.CLEAVE, 40_000]]},
                  {"t": 99_000, "e": "death", "g": PRIEST, "killer": EMBER, "blow": [EMBER, 9000],
                   "rewind": [[99_000, EMBER, 0, 9000]]}]
        records = [rec for rec in pull() if not (rec["e"] == "death" or rec.get("sp") == halion.CONSUMPTION)]
        trace = load(sorted([*records, *carried, *struck], key=lambda rec: rec.get("t", -1)))
        with mock.patch.multiple(halion, WAVE_UP=1, RAID_UP=1, BURN_UP=1, ENTRY_LATE_MS=1000, BURN_JUDGED_MS=10_000):
            row = halion.raid_row(trace)
        self.assertEqual(row["infernos"], {"1": [1, 1], "3": [0, 0]})
        self.assertEqual((row["struck"], row["late"], row["alone"]), (1, True, True))
        self.assertEqual(row["carriers"], [0, 1, 2])
        self.assertEqual(row["loose"], (0, 0, 80_000, 0))
        self.assertEqual(row["circling"], (0, 17_000))
        self.assertTrue(row["early75"])
        self.assertEqual((row["burned"]["up"], row["burned"]["left"]), (4, 4))
        text = "\n".join(halion.raid_lines([row]))
        self.assertIn("phase 1 100% (n 1), phase 3 -", text)
        self.assertIn("held over 8 s 50% (n 2)", text)

    def test_what_wears_the_raid_down_in_the_last_phase_is_counted(self):
        circle, chain = 48089, 55459
        names = {circle: "Circle of Healing", chain: "Chain Heal"}
        late = (1 << 32) + 9
        extra = [*({"t": 0, "e": "spell", "sp": spell, "n": name} for spell, name in names.items()),
                 {"t": 121_000, "e": "unit", "g": late, "en": halion.LIVING_INFERNO, "n": "Living Inferno"},
                 note(120_500, "hal.realm", "twilight", PRIEST), note(120_500, "hal.realm", "twilight", DRUID),
                 *({"t": when, "e": "cast", "s": PRIEST, "sp": circle, "tgt": ROGUE} for when in (130_000, 150_000, 170_000)),
                 {"t": 151_000, "e": "cast", "s": PRIEST, "sp": circle, "tgt": ROGUE, "tr": 1},
                 {"t": 190_000, "e": "death", "g": DRUID, "killer": TWILIGHT, "blow": [TWILIGHT, 3000],
                  "rewind": [[190_000, TWILIGHT, halion.DUSK_SHROUD[-1], 3000]]}]
        records = [rec for rec in pull() if rec["e"] != "death"]
        for rec in records:
            if rec["e"] == "snap":
                rec["u"].append([DRUID, *MIDDLE, 72.9, 0.0, 90.0, 10.0 if rec["t"] > 160_000 else 60.0, 0, 0, 0, 0, 0, 0, 0])
                if 121_000 <= rec["t"] <= 160_000:
                    rec["u"].append(row(late, health=50.0, target=MAGE))
        trace = load(sorted([*records, *extra], key=lambda rec: rec.get("t", -1)))
        with mock.patch.object(halion, "RAID_UP", 1):
            found = halion.last_phase_row(trace, halion.raid_frames(trace))
        self.assertEqual(found["groups"]["Circle of Healing"], (2, 45_000))
        self.assertEqual(found["groups"]["Wild Growth"], (0, 45_000))
        self.assertNotIn("Chain Heal", found["groups"])
        self.assertEqual(found["waves"], [(False, 39_000, 0, False)])
        self.assertEqual((found["shroud"], found["embers"], found["dry"], found["firsttank"]), (1, 0, True, False))
        self.assertEqual((found["died"], found["at75"]), ({"3": 1}, 60_000))
        text = "\n".join(halion.last_phase_lines([found]))
        self.assertIn("1 by Dusk Shroud", text)
        self.assertIn("Circle of Healing 2.7", text)
        self.assertIn("1 got loose and lived 39 s, 0 outlived the raid; another tank took 0", text)

    def test_a_wave_taken_by_the_other_tank_that_outlives_the_raid_says_so(self):
        late, records = (1 << 32) + 9, pull()
        for rec in records:
            if rec["e"] == "snap" and rec["t"] >= 125_000:
                rec["u"].append(row(late, health=50.0, target=INNER if rec["t"] < 130_000 else TANK))
        records.append({"t": 125_000, "e": "unit", "g": late, "en": halion.LIVING_INFERNO, "n": "Living Inferno"})
        trace = load(sorted(records, key=lambda rec: rec.get("t", -1)))
        with mock.patch.object(halion, "RAID_UP", 1):
            waves = halion.loose_waves(trace, halion.Realms(trace), halion.raid_frames(trace), (120_000, 200_000))
        self.assertEqual(waves, [(True, None, 0, True)])

    def test_the_way_in_is_timed_and_adds_left_behind_are_counted(self):
        falling = [rec for rec in pull() if rec.get("k") != "hal.meteor"]
        falling += [note(56_000, "hal.meteor", 1), note(86_000, "hal.meteor", 0),
                    note(68_000, "hal.realm", "twilight", PRIEST)]
        for rec in falling:
            if rec["e"] == "snap" and rec["t"] == 120_000:
                rec["u"].append(row(EMBER, health=50.0, target=ROGUE))
        trace = load(sorted(falling, key=lambda rec: rec.get("t", -1)))
        found = halion.entry_figures(trace, halion.raid_frames(trace))
        self.assertEqual(found, {"falling": True, "raid": 5500, "healer": 6000, "at50": 120_000, "left": 1})
        self.assertFalse(halion.entry_figures(self.trace, halion.raid_frames(self.trace))["falling"])
        text = "\n".join(halion.entry_lines([found, None]))
        self.assertIn("1 of 1 pulls; half the damage dealers inside 5.5 s after 75% there, - else", text)
        self.assertIn("an add alive at 50%: 1 of 1 pulls; 50% at a median 120.0 s", text)

    def test_an_inferno_away_from_his_tank_is_not_held(self):
        frames = halion.raid_frames(self.trace)
        for _, rows, _ in frames:
            if INFERNO in rows:
                rows[INFERNO] = [*rows[INFERNO][:7], ROGUE, *rows[INFERNO][8:]]
        with mock.patch.object(halion, "WAVE_UP", 1):
            self.assertEqual(halion.inferno_holds(self.trace, frames)["1"], [0, 1])

    def test_a_dragon_who_sets_off_from_a_standing_tank_is_circling(self):
        frames = halion.raid_frames(self.trace)
        with mock.patch.object(halion, "RAID_UP", 1):
            still = halion.circling(self.trace, frames)
            for when, rows, _ in frames:
                if when == 40_000:
                    rows[HALION] = [HALION, rows[HALION][1] + 3.0, *rows[HALION][2:]]
            self.assertEqual(halion.circling(self.trace, frames), (still[0] + 1, still[1]))

    def test_melee_before_his_mouth_are_counted(self):
        def scene(when: int, bearing: float) -> dict:
            spot = (MIDDLE[0] + 15 * math.cos(bearing), MIDDLE[1] + 15 * math.sin(bearing))
            return {"t": when, "e": "snap", "u": [row(TWILIGHT, target=INNER), row(ROGUE, *spot, target=TWILIGHT)], "hz": []}
        frames = [scene(70_000, math.radians(80)), scene(71_000, math.radians(100)), scene(72_000, math.radians(-85)),
                  scene(73_000, math.pi)]
        trace = load([rec for rec in pull() if rec["e"] != "snap" and rec.get("t", 0) < 70_000]
                     + frames + [{"t": 200_000, "e": "end", "out": "wipe"}])
        self.assertEqual(halion.front_half(trace, 200_000)["2"], [2, 4])

    def test_a_tank_who_dies_inside_before_the_way_out_opens_is_early(self):
        blow = {"t": 100_000, "e": "death", "g": INNER, "killer": TWILIGHT, "blow": [TWILIGHT, 40_000],
                "rewind": [[100_000, TWILIGHT, 0, 40_000]]}
        trace = load(sorted([*pull(), blow], key=lambda rec: rec.get("t", -1)))
        row = halion.figure_row(trace)
        self.assertTrue(row["early"])
        self.assertTrue(halion.by_the_mouth(trace, blow))

    def test_the_guard_counts_what_happened_before_the_berserk(self):
        def scene(when: int, health: float) -> dict:
            others = [row(9200 + index) for index in range(15)]
            return {"t": when, "e": "snap", "hz": [], "u": [
                row(TWILIGHT, target=INNER), row(INNER, health=health),
                *(row(guid) for guid in (TANK, MAGE, PRIEST, PALADIN, DRUID)), *others]}
        fallen = {"e": "death", "killer": TWILIGHT, "blow": [TWILIGHT, 40_000]}
        raid = [{"g": 9200 + index, "n": f"Extra{index}", "r": "ranged", "c": 8, "h": 0} for index in range(15)]
        records = [rec for rec in pull() if rec["e"] not in ("snap", "death", "end")]
        records[0]["roster"] = records[0]["roster"] + raid
        trace = load([records[0], *sorted([
            *records[1:], *(scene(when * 1000, 90.0) for when in range(120, 161)), scene(161_000, 70.0),
            note(120_000, "hal.corpphys", 5), note(120_000, "hal.corptwi", 5),
            note(140_000, "hal.corptwi", 10), note(150_000, "hal.corptwi", 7),
            {"t": 125_000, "e": "cast", "s": PALADIN, "sp": halion.SACRIFICE, "tgt": INNER},
            {"t": 161_500, "e": "cast", "s": PALADIN, "sp": halion.SACRIFICE, "tgt": INNER},
            hit(130_000, MAGE, halion.CLEAVE, 50_000, source=TWILIGHT),
            {**fallen, "t": 130_020, "g": MAGE, "rewind": [[130_020, TWILIGHT, halion.CLEAVE, 50_000]]},
            {**fallen, "t": 136_000, "g": PALADIN, "rewind": []},
            hit(162_000, INNER, 0, 40_000, source=TWILIGHT), hit(163_000, INNER, 0, 40_000, source=TWILIGHT),
            {**fallen, "t": 163_010, "g": INNER, "rewind": []}], key=lambda rec: rec.get("t", -1)),
            {"t": 200_000, "e": "end", "out": "wipe"}])
        found = halion.guard_row(trace, halion.raid_frames(trace))
        self.assertEqual((found["bursts"], found["tanks"], found["cleaved"]), ([True], 1, 1))
        self.assertEqual((found["sacrificed"], found["given"], found["externals"]), (1, 2, [1, 2]))
        self.assertEqual(found["grown"][0], 10_000)
        text = "\n".join(halion.guard_lines([found]))
        self.assertIn("1 before 8:00, in 1 pulls, 0 at the Berserk", text)
        self.assertIn("50% (n 2)", text)
        self.assertIn("giving Hand of Sacrifice: 1 of 2", text)

    def test_round_twelve_counts_melee_on_halion_the_last_waves_and_light(self):
        extras = [{"g": 9200 + index, "n": f"Extra{index}", "r": "ranged", "c": 8, "h": 0} for index in range(18)]
        late = (1 << 32) + 6

        def scene(when: int) -> dict:
            health = 90.0 - when / 10_000 * (1.0 if when < 440_000 else 1.1)
            embers = [row(EMBER, x=MIDDLE[0] + 20.0)] if 30_000 <= when <= 50_000 else []
            embers += [row(late)] if 380_000 <= when <= 480_000 else []
            return {"t": when, "e": "snap", "hz": [], "u": [
                row(HALION, health=health, target=MAGE if when < 3000 else TANK), row(TWILIGHT, health=health, target=INNER),
                *embers, *([row(INFERNO)] if embers else []), row(ROGUE, target=HALION if when < 45_000 else EMBER),
                row(MAGE, target=HALION), *(row(guid) for guid in (TANK, INNER, PRIEST)),
                *(row(9200 + index) for index in range(18))]}
        records = [rec for rec in pull() if rec["e"] not in ("snap", "death", "end", "dmg", "note")]
        records[0]["roster"] = records[0]["roster"] + extras
        trace = load([records[0], *sorted([
            *records[1:], *(scene(when * 1000) for when in range(0, 491)),
            {"t": 380_000, "e": "unit", "g": late, "en": halion.LIVING_EMBER, "n": "Living Ember", "mhp": 262_880},
            note(0, "hal.phase", 1), note(60_000, "hal.phase", 2), note(120_000, "hal.phase", 3),
            note(300_000, "hal.duty", 2, INNER), note(300_000, "hal.duty", 6, ROGUE), note(385_000, "hal.duty", 7, ROGUE),
            note(380_000, "hal.left", 1),
            {"t": 40_000, "e": "dmg", "s": MAGE, "d": EMBER, "sp": 1, "a": 5000, "ab": 0, "hp": 50.0},
            {"t": 48_000, "e": "dmg", "s": ROGUE, "d": EMBER, "sp": 1, "a": 7000, "ab": 0, "hp": 50.0},
            {"t": 200_000, "e": "cast", "s": PALADIN, "sp": halion.JUDGED_LIGHT, "tgt": TWILIGHT},
            {"t": 210_000, "e": "cast", "s": PALADIN, "sp": halion.JUDGED_LIGHT, "tgt": TWILIGHT},
            {"t": 210_000, "e": "cast", "s": PALADIN, "sp": halion.JUDGED_LIGHT, "tgt": HALION},
            {"t": 400_000, "e": "death", "g": INNER, "killer": late, "rewind": []}], key=lambda rec: rec.get("t", -1)),
            {"t": 490_000, "e": "end", "out": "wipe"}])
        found = halion.stay_row(trace, halion.raid_frames(trace))
        self.assertEqual(found["aim"], [9000, 14_000])
        self.assertEqual((found["splash"], found["clear"]), (5000, [14, 14]))
        self.assertEqual((found["lives"], found["old"], found["at75"], found["second"]), ([20_000], False, 0, 60_000))
        self.assertEqual(found["health"], {20_000: 88.0, 60_000: 84.0, 105_000: 79.5, 240_000: 66.0})
        self.assertEqual((found["turned"], found["embertank"], found["left"]), (3000, True, 1))
        self.assertEqual(found["light"][0], 30_000)
        self.assertAlmostEqual(found["paces"][0][0], 4.0)
        text = "\n".join(halion.stay_lines([found]))
        self.assertIn("Embers of phase one live: 64%", text)
        self.assertIn("75% at 1:00; his health at 0:20 88.0%, 1:00 84.0%, 1:45 79.5%, 4:00 66.0%", text)
        self.assertIn("over 2 s in 1 of 1", text)
        self.assertIn("left alone in 1 of 1 pulls that got there", text)

    def test_who_takes_halion_patches_under_beams_and_walks_past_his_mouth_are_counted(self):
        extras = [{"g": 9200 + index, "n": f"Extra{index}", "r": "ranged", "c": 8, "h": 0} for index in range(18)]
        on = {2: TANK, 3: INNER, 4: TANK, 121: TANK, 122: INNER, 123: PRIEST, 124: MAGE}

        def scene(when: int) -> dict:
            return {"t": when * 1000, "e": "snap", "hz": [], "u": [
                row(HALION, target=on.get(when, TANK)), row(TWILIGHT, target=INNER),
                *(row(guid) for guid in (TANK, INNER, ROGUE, MAGE, PRIEST, PALADIN)),
                *(row(9200 + index) for index in range(18))]}
        records = [rec for rec in pull() if rec["e"] not in ("snap", "death", "end", "dmg", "note", "aura")]
        records[0]["roster"] = records[0]["roster"] + extras
        fallen = {"e": "death", "killer": HALION, "blow": [HALION, 40_000]}
        trace = load([records[0], *sorted([
            *records[1:], *(scene(when) for when in range(0, 200)),
            note(0, "hal.phase", 1), note(60_000, "hal.phase", 2), note(120_000, "hal.phase", 3),
            note(0, "hal.duty", 1, TANK), note(0, "hal.duty", 2, INNER), note(0, "hal.duty", 6, MAGE),
            note(100_000, "hal.duty", 7, ROGUE),
            {**fallen, "t": 124_500, "g": MAGE, "rewind": [[124_500, HALION, 0, 40_000]]},
            note(149_000, "hal.cutter", 1), note(158_000, "hal.cutter", 0),
            aura(140_000, ROGUE, halion.CONSUMPTION), aura(150_000, ROGUE, halion.CONSUMPTION, 1),
            aura(160_000, PALADIN, halion.CONSUMPTION), aura(170_000, PALADIN, halion.CONSUMPTION, 1),
            *(hit(150_500 + 1000 * tick, ROGUE, halion.SNARES[1]) for tick in range(4)),
            *(hit(170_500 + 1000 * tick, PALADIN, halion.SNARES[1]) for tick in range(4)),
            {**fallen, "t": 154_000, "g": ROGUE, "rewind": [[154_000, HALION, halion.SNARES[1], 9000]]},
            note(180_000, "hal.walk", "stand", PRIEST), note(180_000, "hal.walk", "none", PALADIN),
            {**fallen, "t": 181_500, "g": PRIEST, "rewind": [[181_500, HALION, halion.CLEAVE, 90_000]]},
            {**fallen, "t": 182_500, "g": PALADIN, "rewind": [[182_500, HALION, halion.CLEAVE, 90_000]]},
            ], key=lambda rec: rec.get("t", -1)), {"t": 200_000, "e": "end", "out": "wipe"}])
        found = halion.taken_row(trace, halion.raid_frames(trace))
        self.assertEqual((found["opened"], found["woke"], found["slain"]), ({"spare"}, {"spare", "heal", "dealer"}, 1))
        self.assertEqual((found["stays"], found["walked"], found["inside"]), ([1, 1, 1], 1, 1))
        text = "\n".join(halion.taken_lines([found]))
        self.assertIn("first 20 s: 1 of 1 pulls, after 50% 1 of 1; a healer had him there in 1, a dealer in 1, 1 killed", text)
        self.assertIn("1 of 1 stays of 4 ticks or more, 1 dead", text)

    def test_what_lands_after_a_dealer_left_and_how_long_a_tank_lasts_are_counted(self):
        extras = [{"g": 9200 + index, "n": f"Extra{index}", "r": "ranged", "c": 8, "h": 0} for index in range(20)]

        def scene(when: int) -> dict:
            holder = ROGUE if when == 124 else TANK if when <= 140 else INNER
            return {"t": when * 1000, "e": "snap", "hz": [], "u": [
                row(HALION, target=holder), row(TWILIGHT, target=INNER),
                *(row(guid) for guid in (TANK, INNER, ROGUE, PRIEST)),
                row(MAGE, dealt=10_000 if when < 130 else 70_000 if when < 140 else 200_000),
                *(row(9200 + index) for index in range(20))]}
        records = [rec for rec in pull() if rec["e"] not in ("snap", "death", "end")]
        records[0]["roster"] = records[0]["roster"] + extras
        trace = load([records[0], *sorted([
            *records[1:], *(scene(when) for when in range(100, 181)),
            {"t": 125_000, "e": "cast", "s": INNER, "sp": halion.RIGHTEOUS_DEFENSE, "tgt": ROGUE},
            {"t": 140_500, "e": "death", "g": TANK, "killer": HALION, "rewind": []},
            ], key=lambda rec: rec.get("t", -1)), {"t": 200_000, "e": "end", "out": "wipe"}])
        found = halion.left_row(trace, halion.raid_frames(trace))
        self.assertEqual((found["soon"], found["left"], found["jumps"], found["saved"]), (True, [8000], 1, 1))
        self.assertEqual(found["held"], {(halion.PHYSICAL, 1): [1, 20_000], (halion.PHYSICAL, 2): [0, 39_000],
                                         (halion.TWILIGHT, 2): [0, 60_000]})
        text = "\n".join(halion.left_lines([found]))
        self.assertIn("first 7 s in 1 of 1 pulls; the dealers who left did so at 8.0 s (median, n 1), and 1 dealt 45k", text)
        self.assertIn("physical warrior 3.00 (n 1), physical paladin 0.00 (n 0)", text)
        self.assertIn("the same over all tanks: physical 1.02 (n 1), twilight 0.00 (n 0)", text)

    def test_both_outside_healers_crossing_at_once_and_the_tank_who_fell_then_are_counted(self):
        extras = [{"g": 9200 + index, "n": f"Extra{index}", "r": "ranged", "c": 8, "h": 0} for index in range(20)]

        def moving(guid: int, moves: bool) -> list:
            found = row(guid)
            found[halion.SNAP_MOVING] = int(moves)
            return found

        def scene(when: int) -> dict:
            return {"t": when * 1000, "e": "snap", "hz": [], "u": [
                row(HALION, target=TANK if when <= 144 else INNER), row(TWILIGHT, target=INNER),
                *(row(guid) for guid in (TANK, INNER)), moving(PRIEST, 140 <= when < 146), moving(PALADIN, 142 <= when < 148),
                *(row(9200 + index) for index in range(20))]}
        records = [rec for rec in pull() if rec["e"] not in ("snap", "death", "end")]
        records[0]["roster"] = records[0]["roster"] + extras
        trace = load([records[0], *sorted([
            *records[1:], *(scene(when) for when in range(130, 161)),
            note(140_000, "hal.walk", "cross", PRIEST), note(146_000, "hal.walk", "none", PRIEST),
            note(142_000, "hal.walk", "cross", PALADIN), note(148_000, "hal.walk", "none", PALADIN),
            {"t": 144_500, "e": "death", "g": TANK, "killer": HALION, "rewind": []},
            {"t": 150_500, "e": "death", "g": INNER, "killer": HALION, "rewind": []},
            {"t": 151_000, "e": "death", "g": 9200, "killer": HALION,
             "rewind": [[151_000, HALION, halion.METEOR_HITS[0], 80_000]]},
            ], key=lambda rec: rec.get("t", -1)), {"t": 200_000, "e": "end", "out": "wipe"}])
        found = halion.cross_row(trace, halion.raid_frames(trace))
        self.assertEqual(found, {"crossing": 4000, "held": 30_000, "fell": 1, "falls": 2, "burnt": 1, "healers": 0})
        text = "\n".join(halion.cross_lines([found]))
        self.assertIn("20 or more up: 13.3% of the time a tank held Halion; 1 of his 2 dead tanks fell then", text)

    def test_the_balance_counts_strong_dragons_late_waves_and_who_took_over(self):
        prompt, late = (1 << 32) + 6, (1 << 32) + 7
        other = 9110

        def scene(when: int) -> dict:
            others = [row(9200 + index) for index in range(18)]
            waves = [row(prompt, health=50.0, target=TANK if when > 133_000 else MAGE)] if 130_000 <= when <= 140_000 else []
            waves += [row(late, health=50.0, target=TANK if when > 146_000 else MAGE)] if 140_000 <= when <= 150_000 else []
            return {"t": when, "e": "snap", "hz": [], "u": [
                row(HALION, target=TANK), row(TWILIGHT, target=INNER), *waves,
                *(row(guid) for guid in (TANK, INNER, MAGE, PRIEST, other)), *others]}
        extras = [{"g": 9200 + index, "n": f"Extra{index}", "r": "ranged", "c": 8, "h": 0} for index in range(18)]
        extras.append({"g": other, "n": "Third", "r": "tank", "c": 6, "h": 0})
        records = [rec for rec in pull() if rec["e"] not in ("snap", "death", "end")]
        records[0]["roster"] = records[0]["roster"] + extras
        fallen = {"e": "death", "rewind": []}
        trace = load([records[0], *sorted([
            *records[1:], *(scene(when * 1000) for when in range(120, 181)),
            *({"t": 0, "e": "unit", "g": guid, "en": halion.LIVING_INFERNO, "n": "Living Inferno", "mhp": 1_000_000}
              for guid in (prompt, late)),
            note(120_000, "hal.corpphys", 3), note(120_000, "hal.corptwi", 7),
            note(150_000, "hal.corpphys", 5), note(150_000, "hal.corptwi", 5),
            note(120_500, "hal.realm", "physical", MAGE),
            note(122_000, "hal.hold", "balance", MAGE), note(126_000, "hal.hold", "none", MAGE),
            *(note(119_000, "hal.realm", "twilight", guid) for guid in (INNER, PRIEST)),
            aura(131_000, PRIEST, halion.CONSUMPTION), aura(140_000, PRIEST, halion.CONSUMPTION, 1),
            {**fallen, "t": 142_000, "g": PRIEST, "killer": TWILIGHT},
            {"t": 129_500, "e": "cast", "s": PLAYER, "sp": halion.MISDIRECTION, "tgt": TANK},
            aura(131_000, PLAYER, halion.MISDIRECTION_RUNS), aura(135_000, PLAYER, halion.MISDIRECTION_RUNS, 1),
            hit(132_000, prompt, 49052, 12_000, source=PLAYER), hit(136_000, late, 49052, 12_000, source=PLAYER),
            {"t": 131_000, "e": "cast", "s": TANK, "sp": 57755, "tgt": prompt},
            hit(147_000, MAGE, 0, 30_000, source=late), {**fallen, "t": 147_100, "g": MAGE, "killer": late},
            {**fallen, "t": 149_000, "g": INNER, "killer": TWILIGHT}, aura(155_000, other, halion.REALM_AURA),
            {**fallen, "t": 158_000, "g": other, "killer": TWILIGHT}], key=lambda rec: rec.get("t", -1)),
            {"t": 200_000, "e": "end", "out": "wipe"}])
        found = halion.balance_row(trace, halion.raid_frames(trace))
        self.assertEqual((found["far"][0], found["firsttank"]), (30_000, True))
        self.assertEqual(found["waves"], [(130_000, 4000, 0), (140_000, 7000, 1)])
        self.assertEqual(found["shots"], [(1, True), (0, False)])
        self.assertEqual(found["relief"], [(6000, True)])
        self.assertEqual(found["carriers"], [1, 1, 1])
        self.assertEqual(found["eased"], {halion.PHYSICAL: 4000, halion.TWILIGHT: 0})
        text = "\n".join(halion.balance_lines([found]))
        self.assertIn("later than 4.2 s: 50% (n 2), with 1 of the 1 they killed; 0 killed three or more", text)
        self.assertIn("6.0 s (median, n 1), 1 dead within 5 s of it", text)
        self.assertIn("none did 50% (n 2); a tank pulled it from afar within 3 s: 50% (n 2)", text)


if __name__ == "__main__":
    unittest.main()

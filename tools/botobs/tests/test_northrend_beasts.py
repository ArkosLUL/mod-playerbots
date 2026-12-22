"""Tests for the Northrend Beasts reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic pull pins the arithmetic behind each section, and the shared fixture shows every section
reads empty on a trace that is not the Beasts rather than raising.
"""
from __future__ import annotations

import collections
import contextlib
import io
import json
import pathlib
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import northrend_beasts as nb  # noqa: E402
from raidobs.probes import holder_spans  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL = BOTOBS / "fixtures" / "full-v12.ndjson"

GORMOK = 4294968001
ICEHOWL = 4294968004
SNOBOLD = 4294968010
HOLD = 5001    # tank, Gormok first, then Icehowl
SWAP = 5002    # tank, takes Gormok at 10 s
MENDER = 5003  # heal, carries the snobold
ARROW = 5004   # ranged, inside the first charge's end and dodging
BLADE = 5005   # melee, trampled by the second charge and killed

# Every position is a fixed spot except the two bots standing at a charge's end.
SPOTS = {HOLD: (0.0, 0.0), SWAP: (3.0, 0.0), MENDER: (-20.0, -20.0), ARROW: (-25.0, 0.0), BLADE: (2.0, 2.0)}


def position(guid: int, when: int) -> tuple[float, float]:
    if guid == ARROW and 50000 <= when <= 52000:
        return 0.0, 45.0   # 5 yd off the first lane's end
    if guid == BLADE and 70000 <= when <= 72000:
        return 48.0, 0.0   # 2 yd off the second lane's end
    return SPOTS[guid]


def snap(when: int) -> dict:
    units = []
    for guid in SPOTS:
        x, y = position(guid, when)
        dead = guid == BLADE and when >= 72000
        units.append([guid, x, y, 0.0, 0.0, 0.0 if dead else 100.0, 100.0, 0, 0, 0, 0, 0])
    if when < 20000:
        units.append([GORMOK, 1.0, 1.0, 0.0, 0.0, 100.0 - when / 400.0, 0.0, HOLD if when < 10000 else SWAP,
                      0, 0, 0, 0])
    if when >= 40000:
        # passive through each charge, gazing at its target in the middle of it
        target = HOLD
        if 45000 <= when < 51000 or 65000 <= when < 71000:
            target = ARROW if 47000 <= when < 49000 else (BLADE if 67000 <= when < 69000 else 0)
        units.append([ICEHOWL, 1.0, 1.0, 0.0, 0.0, 100.0, 0.0, target, 0, 0, 0, 0])
    return {"t": when, "e": "snap", "u": units}


def note(when: int, guid: int, key: str, text: str) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": text}


def walk_to(when: int, guid: int, by: str, x: float, y: float, ok: int = 1) -> dict:
    return {"t": when, "e": "move", "g": guid, "k": "point", "x": x, "y": y, "z": 0.0, "tgt": 0, "ok": ok,
            "r": "", "by": by, "pr": "combat"}


def aura(when: int, target: int, spell: int, stacks: int = 1, removed: bool = False) -> dict:
    return {"t": when, "e": "aura", "d": target, "s": GORMOK, "sp": spell, "r": 1 if removed else 0, "st": stacks}


def beasts_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 649, "inst": 7, "diff": 0,
         "boss": "gormok-the-impaler", "roster": [
             {"g": HOLD, "n": "Hold", "r": "tank", "c": "warrior", "h": 0},
             {"g": SWAP, "n": "Swap", "r": "tank", "c": "paladin", "h": 0},
             {"g": MENDER, "n": "Mender", "r": "heal", "c": "priest", "h": 0},
             {"g": ARROW, "n": "Arrow", "r": "ranged", "c": "hunter", "h": 0},
             {"g": BLADE, "n": "Blade", "r": "melee", "c": "rogue", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "gormok-the-impaler", "src": "engage"},
        {"t": 1, "e": "unit", "g": GORMOK, "en": nb.NPC_GORMOK, "n": "Gormok the Impaler", "b": 1},
        {"t": 1, "e": "unit", "g": ICEHOWL, "en": nb.NPC_ICEHOWL, "n": "Icehowl", "b": 1},
        {"t": 1, "e": "unit", "g": SNOBOLD, "en": 34800, "n": "Snobold Vassal"},

        note(0, HOLD, "nb.stage", "1"),
        note(20000, SWAP, "nb.stage", "0"),
        note(40000, HOLD, "nb.stage", "4"),

        # Gormok: Hold to 3 stacks under two ids, Swap waits for 2 then goes at 3.
        note(100, HOLD, "nb.tank", f"gormok {GORMOK}"),
        note(100, SWAP, "nb.tank", f"swap {GORMOK}"),
        aura(2000, HOLD, 66331, 1),
        aura(5000, HOLD, 66331, 2),
        aura(8000, HOLD, 67477, 3),
        note(5000, SWAP, "nb.swap", "wait v=2"),
        note(8100, SWAP, "nb.swap", "go v=3"),
        note(9000, HOLD, "nb.defensive", "shield wall"),
        {"t": 9900, "e": "act", "g": SWAP, "a": nb.SWAP_TAUNT, "rel": 105.0, "vd": "OK"},
        note(10000, HOLD, "nb.tank", f"swap {GORMOK}"),
        note(10000, SWAP, "nb.tank", f"gormok {GORMOK}"),
        aura(12000, SWAP, 66331, 1),
        aura(38000, HOLD, 67477, 0, removed=True),
        # Gormok dead, Swap is dealt a Hand of Protection on Hold's stacks, then nothing
        note(21000, SWAP, "nb.hop", f"cast {HOLD}"),
        note(22000, SWAP, "nb.hop", "none"),

        # Mender carries the snobold for 4 s; both DPS go for it, Arrow lets go once it's dead.
        aura(3000, MENDER, nb.SPELL_SNOBOLLED),
        aura(7000, MENDER, nb.SPELL_SNOBOLLED, removed=True),
        note(3100, ARROW, "nb.snobold", f"{MENDER} heal"),
        note(3100, BLADE, "nb.snobold", f"{MENDER} heal"),
        note(7100, ARROW, "nb.snobold", "none"),
        # Arrow walks 10 yd toward it and the stomp walks it 3 back; a refused walk and one on Gormok
        # don't count, and neither does Blade's, a melee
        note(3100, ARROW, "nb.dps", f"snobold {SNOBOLD}"),
        note(3100, BLADE, "nb.dps", f"snobold {SNOBOLD}"),
        note(7100, ARROW, "nb.dps", f"gormok {GORMOK}"),
        walk_to(3500, ARROW, "reach spell", -15.0, 0.0),
        walk_to(3700, ARROW, "reach spell", -14.0, 0.0, ok=0),
        walk_to(4500, ARROW, "gormok leave stomp range", -28.0, 0.0),
        walk_to(3500, BLADE, "reach melee", -20.0, -15.0),
        walk_to(8000, ARROW, "reach spell", -15.0, 0.0),

        # Icehowl on Hold, Swap without a duty.
        note(40000, HOLD, "nb.tank", f"icehowl {ICEHOWL}"),
        note(40000, SWAP, "nb.tank", "none"),

        # A clean charge at Arrow, who dodges but is still standing at the end.
        note(45000, HOLD, "nb.charge", "1"),
        note(47000, HOLD, "nb.charge", "2"),
        note(47000, HOLD, "nb.gaze", str(ARROW)),
        # gaze's line, replaced by the frozen one at the jump back
        {"t": 47000, "e": "haz", "sp": nb.SPELL_TRAMPLE, "shape": "lane", "x": -2.0, "y": -35.0, "z": 0.0,
         "ttl": 4000, "ex": 3.0, "ey": 49.9, "half": 12},
        note(49000, HOLD, "nb.charge", "3"),
        {"t": 49000, "e": "haz", "sp": nb.SPELL_TRAMPLE, "shape": "lane", "x": 0.0, "y": -35.0, "z": 0.0,
         "ttl": 4000, "ex": 0.0, "ey": 50.0, "half": 12},
        note(49100, ARROW, "nb.dodge", "move 14"),
        note(49100, HOLD, "nb.dodge", "hold"),
        note(50000, ARROW, "nb.dodge", "clear"),
        note(51000, HOLD, "nb.charge", "4"),
        note(51000, HOLD, "nb.gaze", "0"),
        # Blade boosts into the daze; Hold's later boost falls in no daze, Arrow's on a cure walk
        note(51500, BLADE, "nb.nitro", "daze 18"),
        note(75000, HOLD, "nb.nitro", "daze 12"),
        note(30000, ARROW, "nb.nitro", "cure 47"),
        note(63000, HOLD, "nb.charge", "0"),

        # A missed one: Blade is trampled at the end and dies to the enraged Icehowl.
        note(65000, HOLD, "nb.charge", "1"),
        note(67000, HOLD, "nb.charge", "2"),
        note(67000, HOLD, "nb.gaze", str(BLADE)),
        note(69000, HOLD, "nb.charge", "3"),
        {"t": 69000, "e": "haz", "sp": nb.SPELL_TRAMPLE, "shape": "lane", "x": -35.0, "y": 0.0, "z": 0.0,
         "ttl": 4000, "ex": 50.0, "ey": 0.0, "half": 12},
        note(71000, HOLD, "nb.charge", "5"),
        note(71000, HOLD, "nb.gaze", "0"),
        {"t": 71000, "e": "dmg", "s": ICEHOWL, "d": BLADE, "sp": nb.SPELL_TRAMPLE, "a": 50000},
        {"t": 72000, "e": "death", "g": BLADE, "killer": ICEHOWL, "x": 48.0, "y": 0.0, "z": 0.0},
        {"t": 80000, "e": "end", "out": "wipe"},
    ]
    records += [snap(when) for when in range(0, 81000, 1000)]
    return records


class SyntheticPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "649_7_gormok-the-impaler_1789500000.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in beasts_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_stage_spans_carry_their_deaths(self):
        spans = nb.stage_spans(self.trace)
        self.assertEqual([(span["value"], span["start"], span["stop"]) for span in spans],
                         [("1", 0, 20000), ("0", 20000, 40000), ("4", 40000, 80000)])
        self.assertEqual([span["deaths"] for span in spans], [[], [], [BLADE]])

    def test_a_stage_mask_names_every_beast_in_it(self):
        self.assertEqual(nb.stage_name("3"), "gormok+worms")
        self.assertEqual(nb.stage_name("0"), "none")

    def test_a_beast_counts_as_engaged_from_its_first_target(self):
        self.assertEqual(nb.first_engaged(self.trace), {nb.NPC_GORMOK: 0, nb.NPC_ICEHOWL: 40000})

    def test_the_swap_reads_both_holders_stacks_across_impale_ids(self):
        self.assertEqual(nb.gormok_victims(self.trace),
                         [{"t": 10000, "old": HOLD, "new": SWAP, "old_stacks": 3, "new_stacks": 0}])

    def test_peak_stacks_per_tank(self):
        self.assertEqual(nb.peak_stacks(self.trace), {HOLD: 3, SWAP: 1})

    def test_swap_branches_drop_the_counts(self):
        self.assertEqual(nb.swap_branches(self.trace), {SWAP: collections.Counter({"wait v": 1, "go v": 1})})

    def test_swap_taunts_and_defensives(self):
        self.assertEqual(nb.swap_taunts(self.trace), {SWAP: collections.Counter({"OK": 1})})
        self.assertEqual(nb.defensive_picks(self.trace), {HOLD: collections.Counter({"shield wall": 1})})

    def test_hand_of_protection_deals_name_the_tank(self):
        self.assertEqual(nb.hop_casts(self.trace), {SWAP: collections.Counter({"cast Hold": 1, "none": 1})})

    def test_duty_value_splits_into_duty_and_beast(self):
        self.assertEqual(nb.split_duty(f"gormok {GORMOK}"), ("gormok", GORMOK))
        self.assertEqual(nb.split_duty("none"), ("none", None))

    def test_one_cycle_per_charge_with_its_outcome(self):
        rows = nb.charges(self.trace)
        self.assertEqual([(row["start"], row["stop"], row["outcome"]) for row in rows],
                         [(45000, 51000, "daze"), (65000, 71000, "rage")])
        self.assertEqual([row["gaze"] for row in rows], [ARROW, BLADE])
        self.assertEqual([(row["lane"]["ex"], row["lane"]["ey"]) for row in rows], [(0.0, 50.0), (50.0, 0.0)])

    def test_who_stood_at_the_lane_end_at_the_outcome(self):
        rows = nb.charges(self.trace)
        self.assertEqual(rows[0]["inside"], {ARROW})
        self.assertEqual(rows[1]["inside"], {BLADE})

    def test_dodge_branches_and_trample_victims_per_cycle(self):
        rows = nb.charges(self.trace)
        self.assertEqual(rows[0]["dodges"], {ARROW: collections.Counter({"move": 1, "clear": 1}),
                                             HOLD: collections.Counter({"hold": 1})})
        self.assertEqual(rows[0]["trampled"], [])
        self.assertEqual(rows[1]["trampled"], [BLADE])

    def test_only_a_daze_reads_its_window(self):
        rows = nb.charges(self.trace)
        self.assertEqual(set(rows[0]["daze"]), {HOLD, SWAP, MENDER, ARROW, BLADE})
        self.assertIsNone(rows[1]["daze"])

    def test_nitro_uses_split_by_kind(self):
        self.assertEqual(nb.nitro_uses(self.trace, "cure"), [(30000, ARROW, "47")])
        self.assertEqual(nb.nitro_uses(self.trace, "daze"), [(51500, BLADE, "18"), (75000, HOLD, "12")])

    def test_charge_lists_only_the_boosts_inside_its_daze(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_charge(self.trace)
        self.assertIn("nb.nitro: Blade 18 yd at 0:51.500", out.getvalue())
        self.assertNotIn("Hold 12 yd", out.getvalue())

    def test_cure_lists_the_boosted_walks(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_cure(self.trace)
        self.assertIn("nb.nitro on cure walks: Arrow 47 yd at 0:30.000", out.getvalue())

    def test_normal_has_no_berserk_line(self):
        self.assertIsNone(nb.berserk(self.trace))
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_banner(self.trace)
        self.assertNotIn("Berserk", out.getvalue())

    def test_rider_spans_and_seconds(self):
        self.assertEqual(nb.rider_spans(self.trace), {MENDER: [(3000, 7000)]})

    def test_snobold_picks_by_rider_role(self):
        self.assertEqual(nb.snobold_picks(self.trace),
                         {ARROW: collections.Counter({"heal": 1, "none": 1}),
                          BLADE: collections.Counter({"heal": 1})})

    def test_snobold_chase_counts_ranged_walks_on_a_snobold_pick(self):
        self.assertEqual(nb.snobold_chase(self.trace),
                         {ARROW: collections.Counter({"reach spell": 1, "reach spell yd": 10.0,
                                                      "gormok leave stomp range": 1,
                                                      "gormok leave stomp range yd": 3.0})})
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_snobold(self.trace)
        self.assertIn("Arrow          reach spell 1 (10 yd), gormok leave stomp range 1 (3 yd)", out.getvalue())

    def test_every_section_prints(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_banner(self.trace)
            for _, _, section in nb.SECTIONS:
                section(self.trace)
        self.assertNotIn("not a Beasts pull", out.getvalue())


BOLT = 5006    # ranged, in the breath and bomb pull only

# Gormok's stage: two bombs, one on Arrow (who dodges) with Mender 4 yd off, one on Bolt.
BOMB_SPOTS = {HOLD: (0.0, 10.0), SWAP: (2.0, 10.0), MENDER: (24.0, -20.0), ARROW: (20.0, -20.0),
              BLADE: (1.0, 8.0), BOLT: (-20.0, 20.0)}
# Icehowl at the origin facing Hold, so his back is -90°: Arrow and Blade share that bearing, Bolt
# sits one 18° step round, Mender three.
BREATH_SPOTS = {HOLD: (0.0, 10.0), SWAP: (2.0, 10.0), MENDER: (13.753, -9.992), ARROW: (0.0, -22.0),
                BLADE: (0.0, -10.0), BOLT: (6.798, -20.923)}
BREATH_ID = 67650  # 25N


def breath_bomb_position(guid: int, when: int) -> tuple[float, float]:
    if when >= 15000:
        return BREATH_SPOTS[guid]
    if guid == ARROW and when >= 5500:
        return 20.0, -32.0
    return BOMB_SPOTS[guid]


def breath_bomb_snap(when: int) -> dict:
    units = [[guid, *breath_bomb_position(guid, when), 0.0, 0.0, 100.0, 100.0, 0, 0, 0, 0, 0]
             for guid in BOMB_SPOTS]
    if when >= 15000:
        units.append([ICEHOWL, 0.0, 0.0, 0.0, 0.0, 100.0, 0.0, HOLD, 0, 0, 0, 0])
    return {"t": when, "e": "snap", "u": units}


def breath(when: int, target: int) -> dict:
    return {"t": when, "e": "cast", "s": ICEHOWL, "sp": BREATH_ID, "tgt": target, "ct": 0}


def frozen(when: int, target: int) -> dict:
    return {"t": when, "e": "aura", "d": target, "s": ICEHOWL, "sp": BREATH_ID, "r": 0, "st": 1}


def bomb(when: int, spot: tuple[float, float], ttl: int) -> dict:
    return {"t": when, "e": "haz", "sp": nb.SPELL_FIRE_BOMB_IMPACT, "shape": "circle", "x": spot[0], "y": spot[1],
            "z": 0.0, "ttl": ttl, "rad": 8.0}


def bomb_hit(when: int, target: int) -> dict:
    return {"t": when, "e": "dmg", "s": SNOBOLD, "d": target, "sp": nb.SPELL_FIRE_BOMB_IMPACT, "a": 5500}


def breath_bomb_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 649, "inst": 8, "diff": 1,
         "boss": "gormok-the-impaler", "roster": [
             {"g": HOLD, "n": "Hold", "r": "tank", "c": "warrior", "h": 0},
             {"g": SWAP, "n": "Swap", "r": "tank", "c": "paladin", "h": 0},
             {"g": MENDER, "n": "Mender", "r": "heal", "c": "priest", "h": 0},
             {"g": ARROW, "n": "Arrow", "r": "ranged", "c": "hunter", "h": 0},
             {"g": BLADE, "n": "Blade", "r": "melee", "c": "rogue", "h": 0},
             {"g": BOLT, "n": "Bolt", "r": "ranged", "c": "mage", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "gormok-the-impaler", "src": "engage"},
        {"t": 1, "e": "unit", "g": ICEHOWL, "en": nb.NPC_ICEHOWL, "n": "Icehowl", "b": 1},
        {"t": 1, "e": "unit", "g": SNOBOLD, "en": 34800, "n": "Snobold Vassal"},

        # Both bombs' windows hold both hits, so each hit goes by where its victim stood.
        bomb(5000, BOMB_SPOTS[ARROW], 2000),
        note(5100, ARROW, "nb.bomb", "move 12"),
        note(5100, MENDER, "nb.bomb", "pinned"),
        note(5300, ARROW, "nb.bomb", "hold"),
        note(5900, ARROW, "nb.bomb", "clear"),
        bomb(6000, BOMB_SPOTS[BOLT], 1800),
        bomb_hit(7000, MENDER),
        bomb_hit(7800, BOLT),

        # Mender pinned again on a third bomb: the clear in between is what writes the second row.
        note(8000, MENDER, "nb.bomb", "clear"),
        bomb(10000, BOMB_SPOTS[MENDER], 1500),
        note(10100, MENDER, "nb.bomb", "pinned"),
        bomb_hit(11500, MENDER),

        note(15000, MENDER, "nb.spread", "3"),
        note(15000, ARROW, "nb.spread", "0"),
        note(15000, BLADE, "nb.spread", "none"),
        note(15000, BOLT, "nb.spread", "1"),
        note(15000, MENDER, "nb.arc", "11"),
        note(16000, BLADE, "nb.spread", "0"),

        # On Mender, alone on her bearing.
        breath(20000, MENDER),
        frozen(20000, MENDER),
        {"t": 25000, "e": "aura", "d": MENDER, "s": ICEHOWL, "sp": BREATH_ID, "r": 1, "st": 0},

        # A charge drops the layout, and two bearings are walled on the way back.
        note(30000, ARROW, "nb.arc", "0"),
        note(30000, BOLT, "nb.spread", "none"),
        note(40000, BOLT, "nb.arc", "9"),

        # On Arrow, with Blade inside on the same bearing.
        breath(45000, ARROW),
        frozen(45000, ARROW),
        frozen(45100, BLADE),
        note(50000, ARROW, "nb.spread", "1"),
        {"t": 60000, "e": "end", "out": "wipe"},
    ]
    records += [breath_bomb_snap(when) for when in range(0, 60500, 500)]
    return records


class BreathAndBombPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "649_8_gormok-the-impaler_1789500000.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in breath_bomb_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_half_width_is_wider_on_10n_only(self):
        self.assertEqual([nb.breath_half_width(diff) for diff in range(4)], [30.0, 12.0, 12.0, 12.0])

    def test_one_row_per_breath_with_its_target_and_victims(self):
        rows = nb.breaths(self.trace)
        self.assertEqual([(row["t"], row["target"], row["victims"]) for row in rows],
                         [(20000, MENDER, [MENDER]), (45000, ARROW, [ARROW, BLADE])])

    def test_the_cone_predicts_only_the_co_bearing_neighbour(self):
        self.assertEqual([row["predicted"] for row in nb.breaths(self.trace)], [{MENDER}, {ARROW, BLADE}])

    def test_spread_and_arc_are_read_as_of_the_cast(self):
        rows = nb.breaths(self.trace)
        self.assertEqual([row["spread"] for row in rows], [{MENDER: "3"}, {ARROW: "0", BLADE: "0"}])
        self.assertEqual([row["arc"] for row in rows], ["11", "9"])
        self.assertEqual([row["bearings"] for row in rows], [4, 3])

    def test_times_frozen_per_bot(self):
        self.assertEqual(nb.times_frozen(nb.breaths(self.trace)),
                         collections.Counter({MENDER: 1, ARROW: 1, BLADE: 1}))

    def test_one_row_per_bomb_with_its_target(self):
        rows = nb.bombs(self.trace)
        self.assertEqual([(row["t"], row["ttl"], row["target"], row["gap"]) for row in rows],
                         [(5000, 2000, ARROW, 0.0), (6000, 1800, BOLT, 0.0), (10000, 1500, MENDER, 0.0)])

    def test_each_hit_goes_to_the_bomb_nearest_its_victim(self):
        self.assertEqual([row["hits"] for row in nb.bombs(self.trace)], [[MENDER], [BOLT], [MENDER]])

    def test_who_stood_inside_at_the_impact(self):
        self.assertEqual([row["inside"] for row in nb.bombs(self.trace)], [{MENDER}, {BOLT}, {MENDER}])

    def test_dodge_branches_up_to_the_impact(self):
        rows = nb.bombs(self.trace)
        self.assertEqual(rows[0]["dodges"], {ARROW: collections.Counter({"move": 1, "hold": 1, "clear": 1}),
                                             MENDER: collections.Counter({"pinned": 1})})
        self.assertEqual(rows[1]["dodges"], {})

    def test_a_repeated_branch_shows_on_the_next_bomb(self):
        self.assertEqual(nb.bombs(self.trace)[2]["dodges"], {MENDER: collections.Counter({"pinned": 1})})

    def test_breath_and_bomb_print_their_summaries(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_breath(self.trace)
            nb.show_bomb(self.trace)
        text = out.getvalue()
        self.assertIn("2 breath(s), 1.5 frozen a breath, max 2", text)
        self.assertIn("3 bomb(s), 3 hit(s), 1.0 a bomb", text)
        self.assertNotIn("outside every bomb's window", text)


def aura_breath_pull() -> list[dict]:
    """The 25N shape: Icehowl's breath reaches the trace only as aura applies, never as a cast."""
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 649, "inst": 10, "diff": 1,
         "boss": "gormok-the-impaler", "roster": [
             {"g": HOLD, "n": "Hold", "r": "tank", "c": "warrior", "h": 0},
             {"g": MENDER, "n": "Mender", "r": "heal", "c": "priest", "h": 0},
             {"g": ARROW, "n": "Arrow", "r": "ranged", "c": "hunter", "h": 0},
             {"g": BLADE, "n": "Blade", "r": "melee", "c": "rogue", "h": 0},
             {"g": BOLT, "n": "Bolt", "r": "ranged", "c": "mage", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "gormok-the-impaler", "src": "engage"},
        {"t": 1, "e": "unit", "g": GORMOK, "en": nb.NPC_GORMOK, "n": "Gormok the Impaler", "b": 1},
        {"t": 1, "e": "unit", "g": ICEHOWL, "en": nb.NPC_ICEHOWL, "n": "Icehowl", "b": 1},
        note(15000, MENDER, "nb.arc", "9"),
        note(15000, ARROW, "nb.spread", "0"),
        note(15000, BLADE, "nb.spread", "0"),

        # One breath over 600 ms of applies, its removals ignored
        frozen(20000, ARROW),
        frozen(20000, BLADE),
        frozen(20600, BOLT),
        {"t": 25000, "e": "aura", "d": ARROW, "s": ICEHOWL, "sp": BREATH_ID, "r": 1, "st": 0},
        # Not his, so no breath
        {"t": 35000, "e": "aura", "d": MENDER, "s": GORMOK, "sp": BREATH_ID, "r": 0, "st": 1},
        frozen(45000, MENDER),
        {"t": 60000, "e": "end", "out": "wipe"},
    ]
    records += [{"t": when, "e": "snap", "u": [[guid, 0.0, 0.0, 0.0, 0.0, 100.0, 100.0, 0, 0, 0, 0, 0]
                                              for guid in (HOLD, MENDER, ARROW, BLADE, BOLT, ICEHOWL)]}
                for when in range(0, 60500, 500)]
    return records


class AuraOnlyBreath(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "649_10_gormok-the-impaler_1789500000.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in aura_breath_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_a_burst_of_applies_reads_as_one_breath_with_no_target(self):
        rows = nb.breaths(self.trace)
        self.assertEqual([(row["t"], row["target"], row["victims"], row["predicted"]) for row in rows],
                         [(20000, 0, [ARROW, BLADE, BOLT], None), (45000, 0, [MENDER], None)])

    def test_spread_and_arc_are_read_as_of_the_first_apply(self):
        row = nb.breaths(self.trace)[0]
        self.assertEqual(row["spread"], {ARROW: "0", BLADE: "0", BOLT: None})
        self.assertEqual(row["arc"], "9")

    def test_a_new_breath_starts_past_the_victim_window(self):
        applies = [{"t": when, "s": ICEHOWL} for when in (0, 1000, 1001, 1500)]
        self.assertEqual(nb.aura_breaths(applies, {ICEHOWL}), [(0, ICEHOWL), (1001, ICEHOWL)])

    def test_the_target_prints_as_unknown(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_breath(self.trace)
        text = out.getvalue()
        self.assertIn("on ?", text)
        self.assertIn("2 breath(s), 2.0 frozen a breath, max 3", text)


class EveryView(unittest.TestCase):
    def test_breath_and_bomb_read_empty_on_another_boss(self):
        trace = Trace(FULL)
        self.assertEqual(nb.breaths(trace), [])
        self.assertEqual(nb.bombs(trace), [])
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_breath(trace)
            nb.show_bomb(trace)
        self.assertIn("no Arctic Breath cast", out.getvalue())
        self.assertIn("no Fire Bomb circle", out.getvalue())

    def test_every_section_reads_empty_on_another_boss(self):
        trace = Trace(FULL)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_banner(trace)
            for _, _, section in nb.SECTIONS:
                section(trace)
        text = out.getvalue()
        self.assertIn("not a Beasts pull", text)
        self.assertNotIn("Berserk", text)
        for empty in ("no nb.stage rows", "no nb.tank rows", "no nb.charge cycle", "nobody carried a snobold",
                      "Spray casts: none", "caster spread: no snapshot with both worms up",
                      "nb.wormhold releases by cause: none"):
            self.assertIn(empty, text)


DREADSCALE = 4294968020
ACIDMAW = 4294968021
POOL = 4294968030
WARD = 5101    # tank, Dreadscale then the mobile Acidmaw, keeps Toxin 60 s
BRACE = 5102   # tank on the stationary worm, carries Bile from 27 s beside Soothe
SOOTHE = 5103  # heal, Acidmaw's first target after the emerge, carries Bile, stands in the pool
SHOT = 5104    # ranged, inside the Spew wedge, cured by a pulse
EDGE = 5105    # melee, eats two pulses with no Toxin and a Sweep, dies at 105 s

WORM_SPOTS = {WARD: (18.0, 0.0), BRACE: (-5.0, 28.0), SOOTHE: (-20.0, -20.0), SHOT: (40.0, 2.0), EDGE: (4.0, 0.0)}
# 4.9 yd from Soothe, so she is inside from the pool's 10th second
POOL_SPOT = (-20.0, -15.1)


def worm_position(guid: int, when: int) -> tuple[float, float]:
    # Shot walks 8 yd from Soothe for its cure, Edge 5 yd from her. Brace, carrying Bile too, stands
    # 7 yd from Edge at 28 s and 2 yd at 29 s.
    if guid == SHOT and 25000 <= when <= 26000:
        return -12.0, -20.0
    if guid == EDGE and 27500 <= when <= 29500:
        return -15.0, -20.0
    if guid == BRACE and 27500 <= when <= 28500:
        return -8.0, -20.0
    if guid == BRACE and 28500 < when <= 29500:
        return -13.0, -20.0
    return WORM_SPOTS[guid]


def worm_snap(when: int) -> dict:
    units = []
    for guid in WORM_SPOTS:
        x, y = worm_position(guid, when)
        dead = guid == EDGE and when >= 105000
        units.append([guid, x, y, 0.0, 0.0, 0.0 if dead else 100.0, 100.0, 0, 0, 0, 0, 0])
    acidmaw_under = 40000 <= when < 48000
    dreadscale_under = 40000 <= when < 50000
    acidmaw_target = 0 if acidmaw_under else BRACE if when < 40000 else SOOTHE if when < 52000 else WARD
    dreadscale_target = 0 if dreadscale_under else WARD if when < 40000 else BRACE
    acidmaw_cast = nb.SPELL_EMERGE if 48000 <= when < 51000 else 0
    dreadscale_cast = nb.SPELL_EMERGE if 50000 <= when < 53000 else 0
    units.append([ACIDMAW, 10.0, 0.0, 0.0, 0.0, 100.0, 0.0, acidmaw_target, 0, 0, acidmaw_cast, 0])
    units.append([DREADSCALE, -5.0, 20.0, 0.0, 0.0, 100.0, 0.0, dreadscale_target, 0, 0, dreadscale_cast, 0])
    if 70000 <= when < 100000:
        units.append([POOL, *POOL_SPOT, 0.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0])
    return {"t": when, "e": "snap", "u": units}


def worm_dmg(when: int, source: int, target: int, spell: int) -> dict:
    return {"t": when, "e": "dmg", "s": source, "d": target, "sp": spell, "a": 3000}


def worms_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 12, "ts": 1789600000000, "map": 649, "inst": 8, "diff": 0,
         "boss": "gormok-the-impaler", "roster": [
             {"g": WARD, "n": "Ward", "r": "tank", "c": "warrior", "h": 0},
             {"g": BRACE, "n": "Brace", "r": "tank", "c": "paladin", "h": 0},
             {"g": SOOTHE, "n": "Soothe", "r": "heal", "c": "priest", "h": 0},
             {"g": SHOT, "n": "Shot", "r": "ranged", "c": "hunter", "h": 0},
             {"g": EDGE, "n": "Edge", "r": "melee", "c": "rogue", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "gormok-the-impaler", "src": "engage"},
        {"t": 1, "e": "unit", "g": ACIDMAW, "en": nb.NPC_ACIDMAW, "n": "Acidmaw", "b": 1},
        {"t": 1, "e": "unit", "g": DREADSCALE, "en": nb.NPC_DREADSCALE, "n": "Dreadscale", "b": 1},
        {"t": 1, "e": "unit", "g": POOL, "en": nb.NPC_SLIME_POOL, "n": "Slime Pool"},

        # No worm engaged for 5 s, then Dreadscale mobile, both under at 40 s. Acidmaw comes up mobile
        # at 48 s and Dreadscale at 50 s, when nb.worm leaves 3.
        note(0, WARD, "nb.worm", "0"),
        note(5000, WARD, "nb.worm", "1"),
        note(40000, WARD, "nb.worm", "3"),
        note(50000, WARD, "nb.worm", "2"),

        # Every pulse row names Dreadscale. Soothe's Bile cures Shot's Toxin at 26 s and lands on Edge,
        # who carries nothing, at 28 s; Brace, nearer Edge by 29 s, takes that one. The 32 s hit on Shot
        # has no carrier within 10 yd.
        aura(10000, SOOTHE, nb.SPELL_BURNING_BILE),
        aura(20000, SHOT, 66823),
        note(20100, SHOT, "nb.cure", f"seek {SOOTHE}"),
        note(20100, SOOTHE, "nb.cure", f"run {SHOT}"),
        # Shot's walk finds no spot for 2 s, Soothe's run for 3
        note(21000, SHOT, "nb.wormmove", "none cure"),
        note(23000, SHOT, "nb.wormmove", "move 8 cure partner"),
        note(22000, SOOTHE, "nb.wormmove", "none run"),
        note(25000, SOOTHE, "nb.wormmove", "hold run"),
        worm_dmg(26000, DREADSCALE, SHOT, 66870),
        worm_dmg(26000, DREADSCALE, SOOTHE, 66870),
        aura(26000, SHOT, 66823, removed=True),
        note(26100, SHOT, "nb.cure", "none"),
        note(26100, SOOTHE, "nb.cure", "none"),
        aura(27000, BRACE, nb.SPELL_BURNING_BILE),
        worm_dmg(28000, DREADSCALE, EDGE, 66870),
        worm_dmg(29000, DREADSCALE, EDGE, 66870),
        worm_dmg(29000, DREADSCALE, BRACE, 66870),
        aura(29500, BRACE, nb.SPELL_BURNING_BILE, removed=True),
        worm_dmg(32000, DREADSCALE, SHOT, 66870),
        aura(34000, SOOTHE, nb.SPELL_BURNING_BILE, removed=True),

        worm_dmg(30000, ACIDMAW, EDGE, 66794),
        worm_dmg(30000, ACIDMAW, BRACE, 66794),
        note(45000, WARD, "nb.wormmove", "approach 20"),

        # Ward keeps Toxin its full 60 s; Edge dies with it on.
        aura(55000, WARD, 66823),
        note(70000, WARD, "nb.cure", "wait"),
        aura(100000, EDGE, 66823),
        {"t": 105000, "e": "death", "g": EDGE, "killer": DREADSCALE, "x": 4.0, "y": 0.0, "z": 0.0},
        aura(105000, EDGE, 66823, removed=True),
        aura(115000, WARD, 66823, removed=True),

        # A 24 degree Spew from Acidmaw facing +x: Shot inside and ticked, Edge's tick past the 3.5 s.
        note(59000, SHOT, "nb.wormmove", "move 12.5 spew full"),
        note(59000, SHOT, "nb.wormhold", "set spew full"),
        note(59500, SHOT, "nb.wormmove", "hold spew"),
        note(59800, SHOT, "nb.wormhold", "park"),
        # Pushed off and walked back to the same spot: one latch, no second set
        note(60200, SHOT, "nb.wormhold", "unpark"),
        note(60800, SHOT, "nb.wormhold", "park"),
        note(62000, SHOT, "nb.wormhold", "release spew"),
        note(63000, SHOT, "nb.wormhold", "set spread nospread"),
        note(63500, SHOT, "nb.wormhold", "park"),
        note(66000, SHOT, "nb.wormhold", "release drift"),
        note(45000, EDGE, "nb.wormhold", "set melee stand"),
        note(50000, EDGE, "nb.wormhold", "release phase"),
        note(100500, EDGE, "nb.wormhold", "set melee stand"),
        note(101000, EDGE, "nb.wormhold", "park"),
        note(105000, EDGE, "nb.wormhold", "release gone"),
        {"t": 60000, "e": "haz", "sp": 66819, "shape": "wedge", "x": 10.0, "y": 0.0, "z": 0.0, "ttl": 3500,
         "facing": 0.0, "arc": 12.0, "range": 55.0},
        note(60500, SHOT, "nb.wormmove", "clear"),
        worm_dmg(61000, ACIDMAW, SHOT, 66819),
        worm_dmg(64000, ACIDMAW, EDGE, 66819),

        # Acidmaw swings at Shot while Shot's brake holds it off Acidmaw, then at Ward, a tank. Dreadscale's
        # swing kills Edge, whose brake on both worms ended at 92 s; its Acidmaw brake from 103 s is never
        # written back after the death.
        note(61500, SHOT, "nb.brake", "1"),
        worm_dmg(62000, ACIDMAW, SHOT, 0),
        note(63000, SHOT, "nb.brake", "0"),
        worm_dmg(80000, ACIDMAW, WARD, 0),
        note(90000, EDGE, "nb.brake", "3"),
        note(92000, EDGE, "nb.brake", "0"),
        note(103000, EDGE, "nb.brake", "1"),
        worm_dmg(105000, DREADSCALE, EDGE, 0),

        note(71000, WARD, "nb.wormmove", "drag 14"),
        worm_dmg(81000, POOL, SOOTHE, 66881),
        worm_dmg(82000, POOL, SOOTHE, 66881),
        note(90000, SHOT, "nb.wormmove", "none pool"),
        {"t": 120000, "e": "end", "out": "wipe"},
    ]
    records += [worm_snap(when) for when in range(0, 121000, 1000)]
    return records


class WormPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "649_8_gormok-the-impaler_1789600000.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in worms_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_worm_spans_carry_their_deaths(self):
        spans = nb.worm_spans(self.trace)
        self.assertEqual([(span["value"], span["start"], span["stop"]) for span in spans],
                         [("0", 0, 5000), ("1", 5000, 40000), ("3", 40000, 50000), ("2", 50000, 120000)])
        self.assertEqual([span["deaths"] for span in spans], [[], [], [], [EDGE]])

    def test_emerges_are_the_engage_and_every_exit_from_under_ground(self):
        self.assertEqual(nb.emerges(self.trace), [(5000, 40000), (50000, 120000)])

    def test_emerge_times_the_pickup_and_names_the_non_tank_first(self):
        rows = nb.worm_pickups(self.trace)
        self.assertEqual([row["t"] for row in rows], [5000, 50000])
        self.assertEqual(rows[0]["worms"], {ACIDMAW: {"tank_ms": 0, "tank": BRACE, "victims": []},
                                            DREADSCALE: {"tank_ms": 0, "tank": WARD, "victims": []}})
        # Acidmaw is timed from its own Emerge at 48 s, not from nb.worm leaving 3 at 50 s
        self.assertEqual(rows[1]["worms"], {ACIDMAW: {"tank_ms": 4000, "tank": WARD, "victims": [SOOTHE]},
                                            DREADSCALE: {"tank_ms": 0, "tank": BRACE, "victims": []}})

    def test_wedge_names_the_non_tanks_inside_and_its_tick_victims(self):
        rows = nb.spew_wedges(self.trace)
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["worm"], "Acidmaw")
        self.assertEqual(rows[0]["inside"], {SHOT})
        self.assertEqual(rows[0]["hit"], {"ranged": collections.Counter({SHOT: 1})})
        self.assertEqual((rows[0]["swing"], rows[0]["victims"]), (0.0, [(WARD, 0.0)]))

    def test_spew_swing_follows_the_victim_walking_and_the_taunt(self):
        def frame(when, facing, victim, ward_y):
            return {"t": when, "u": [[ACIDMAW, 10.0, 0.0, 0.0, facing, 100.0, 0.0, victim],
                                     [WARD, 18.0, ward_y, 0.0, 0.0, 100.0, 100.0, 0],
                                     [BRACE, -5.0, 28.0, 0.0, 0.0, 100.0, 100.0, 0]]}

        snaps = [frame(0, 0.0, WARD, 0.0), frame(1000, 0.3, WARD, 3.0), frame(2000, 0.6, WARD, 7.0),
                 frame(3000, 2.0, BRACE, 7.0), frame(5000, 3.0, BRACE, 7.0)]
        swing, victims = nb.spew_swing(snaps, [snap["t"] for snap in snaps], {ACIDMAW}, (10.0, 0.0), 0.0, 0)
        # The 5 s frame is past the Spew
        self.assertAlmostEqual(swing, 114.6, places=1)
        self.assertEqual([(guid, round(yards, 1)) for guid, yards in victims], [(WARD, 7.0), (BRACE, 0.0)])

    def test_a_growing_pool_counts_who_stood_inside_and_its_hits(self):
        pools = nb.slime_pools(self.trace)
        self.assertEqual([(pool["guid"], pool["first"], pool["last"]) for pool in pools], [(POOL, 70000, 99000)])
        self.assertEqual(pools[0]["inside"], collections.Counter({SOOTHE: 20000}))
        self.assertEqual(pools[0]["hits"], collections.Counter({SOOTHE: 2}))
        self.assertEqual(nb.pool_radius(0), 2.0)
        self.assertEqual(nb.pool_radius(45000), 15.5)
        self.assertEqual(nb.pool_radius(70000), 20.0)

    def test_sweep_victims_by_role(self):
        self.assertEqual(nb.sweep_victims(self.trace), {"melee": collections.Counter({EDGE: 1}),
                                                        "tank": collections.Counter({BRACE: 1})})

    def test_wormmove_branches_drop_the_yards(self):
        self.assertEqual(nb.wormmove_branches(self.trace), {
            WARD: collections.Counter({"approach": 1, "drag": 1}),
            SHOT: collections.Counter({"none cure": 1, "move cure partner": 1, "move spew full": 1, "hold spew": 1,
                                       "clear": 1, "none pool": 1}),
            SOOTHE: collections.Counter({"none run": 1, "hold run": 1})})

    def test_the_gap_is_the_mobile_worm_to_its_victim_with_both_still(self):
        gaps = nb.tank_gaps(self.trace)
        # Dreadscale mobile 5-40 s on Ward, Acidmaw mobile from 50 s on Soothe then Ward; never the
        # stationary one on Brace
        self.assertEqual({key: (len(values), round(values[0], 1)) for key, values in gaps.items()},
                         {(DREADSCALE, WARD): (35, 30.5), (ACIDMAW, SOOTHE): (2, 36.1), (ACIDMAW, WARD): (68, 8.0)})

    def test_worm_swings_on_non_tanks_carry_the_victims_brake(self):
        rows = nb.worm_strays(self.trace)
        self.assertEqual([(row["t"], row["worm"], row["victim"], row["died"], row["braked"]) for row in rows],
                         [(62000, "Acidmaw", SHOT, False, True), (105000, "Dreadscale", EDGE, True, False)])

    def test_brake_time_per_worm_reads_each_bit_up_to_the_death(self):
        self.assertEqual(nb.brake_time(self.trace), {
            "Acidmaw": collections.Counter({SHOT: 1500, EDGE: 4000}),
            "Dreadscale": collections.Counter({EDGE: 2000})})

    def test_no_spot_seconds_per_toxin_span(self):
        spans = nb.toxin_spans(self.trace)
        blind = nb.no_spot_ms(self.trace, spans)
        self.assertEqual({spans[index]["carrier"]: ms for index, ms in blind.items()},
                         {SHOT: (2000, 3000), WARD: (0, 0), EDGE: (0, 0)})

    def test_worms_and_cure_print_the_new_lines(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_worms(self.trace)
            nb.show_cure(self.trace)
        text = out.getvalue()
        self.assertIn(f"mobile worm to its victim, both still (WORM_TANK_OFFSET {nb.WORM_TANK_OFFSET:g}):", text)
        self.assertIn("Acidmaw    Ward (tank)  n 68  median 8.0  max 8.0", text)
        self.assertIn("1:45.000  Dreadscale Edge (melee) 3.0k  died  not braked", text)
        self.assertIn("Acidmaw       5.5  Edge (melee) 4.0, Shot (ranged) 1.5", text)
        self.assertIn("cured  no spot: walk 2.0 s, runner 3.0 s", text)

    def test_wormhold_counts_drop_the_tier(self):
        self.assertEqual(nb.wormhold_branches(self.trace), {
            SHOT: collections.Counter({"set spew": 1, "set spread": 1, "park": 3, "unpark": 1, "release spew": 1,
                                       "release drift": 1}),
            EDGE: collections.Counter({"set melee": 2, "park": 1, "release phase": 1, "release gone": 1})})

    def test_every_wormhold_series_ends_on_a_release(self):
        spans = holder_spans(self.trace, "nb.wormhold")
        self.assertEqual({guid: track[-1][0].split()[0] for guid, track in spans.items()},
                         {SHOT: "release", EDGE: "release"})

    def test_toxin_spans_end_cured_expired_or_died(self):
        rows = nb.toxin_spans(self.trace)
        self.assertEqual([(row["carrier"], row["start"], row["stop"], row["end"], row["stuck"]) for row in rows],
                         [(SHOT, 20000, 26000, "cured", False), (WARD, 55000, 115000, "expired", True),
                          (EDGE, 100000, 105000, "died", False)])

    def test_heroic_toxin_stops_a_carrier_sooner(self):
        self.assertEqual(nb.toxin_stuck_ms(0), 18000)
        self.assertEqual(nb.toxin_stuck_ms(2), 13500)
        self.assertEqual(nb.toxin_stuck_ms(3), 13500)

    def test_each_clean_pulse_goes_to_the_carrier_nearest_its_victim(self):
        rows = nb.bile_spans(self.trace)
        self.assertEqual([(row["carrier"], row["start"], row["stop"]) for row in rows],
                         [(SOOTHE, 10000, 34000), (BRACE, 27000, 29500)])
        self.assertEqual([row["clean"] for row in rows],
                         [collections.Counter({EDGE: 1}), collections.Counter({EDGE: 1})])
        self.assertEqual([row["damage"] for row in rows], [3000, 3000])

    def test_a_pulse_with_no_carrier_in_reach_goes_nowhere(self):
        hit = {"t": 32000, "d": SHOT}
        self.assertIsNone(nb.pulse_carrier(self.trace, hit, nb.bile_spans(self.trace)))

    def test_cure_prints_the_raid_total(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_cure(self.trace)
        self.assertIn("raid: 2 clean hit(s), 6.0k damage", out.getvalue())

    def test_cure_branches_drop_the_guid(self):
        self.assertEqual(nb.cure_branches(self.trace), {
            SHOT: collections.Counter({"seek": 1, "none": 1}),
            SOOTHE: collections.Counter({"run": 1, "none": 1}),
            WARD: collections.Counter({"wait": 1})})

    def test_every_section_prints(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_banner(self.trace)
            for _, _, section in nb.SECTIONS:
                section(self.trace)
        self.assertNotIn("not a Beasts pull", out.getvalue())

    def test_worm_sections_read_empty_on_another_boss(self):
        trace = Trace(FULL)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_worms(trace)
            nb.show_cure(trace)
        text = out.getvalue()
        for empty in ("no nb.worm rows", "emerges, seconds until each worm targeted a tank: none",
                      "Spew wedges: none", "slime pools: none sampled", "Sweep hits: nobody",
                      "worm melee on non-tanks: none", "nb.brake, seconds braked per worm: none",
                      "nb.wormmove: none", "nb.wormhold: none", "no Paralytic Toxin carried",
                      "no Burning Bile carried",
                      "nb.cure: none"):
            self.assertIn(empty, text)


ONPICK = 5201   # ranged, on its mobile-worm pick from 2 s, pick gone at 10 s
OFFPICK = 5202  # melee, on the stationary worm until it dies at 8 s
HOLDER = 5203   # tank, never scored
PLAYER = 5204   # human ranged, never scored
CASTER = 5205   # ranged with an empty target column, casting at its Acidmaw pick to 6 s


def targets_snap(when: int) -> dict:
    targets = {ONPICK: ACIDMAW if when >= 2000 else 0, OFFPICK: DREADSCALE, HOLDER: DREADSCALE, PLAYER: DREADSCALE,
               CASTER: 0}
    units = [[guid, 0.0, 0.0, 0.0, 0.0, 0.0 if guid == OFFPICK and when >= 8000 else 100.0, 100.0, target,
              0, 0, 0, 0] for guid, target in targets.items()]
    units.append([ACIDMAW, 10.0, 0.0, 0.0, 0.0, 100.0, 0.0, HOLDER, 0, 0, 0, 0])
    units.append([DREADSCALE, -10.0, 0.0, 0.0, 0.0, 100.0, 0.0, HOLDER, 0, 0, 0, 0])
    return {"t": when, "e": "snap", "u": units}


def targets_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 12, "ts": 1789700000000, "map": 649, "inst": 9, "diff": 1,
         "boss": "gormok-the-impaler", "roster": [
             {"g": ONPICK, "n": "Onpick", "r": "ranged", "c": "mage", "h": 0},
             {"g": OFFPICK, "n": "Offpick", "r": "melee", "c": "rogue", "h": 0},
             {"g": HOLDER, "n": "Holder", "r": "tank", "c": "warrior", "h": 0},
             {"g": PLAYER, "n": "Player", "r": "ranged", "c": "hunter", "h": 1},
             {"g": CASTER, "n": "Caster", "r": "ranged", "c": "warlock", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "gormok-the-impaler", "src": "engage"},
        {"t": 1, "e": "unit", "g": ACIDMAW, "en": nb.NPC_ACIDMAW, "n": "Acidmaw", "b": 1},
        {"t": 1, "e": "unit", "g": DREADSCALE, "en": nb.NPC_DREADSCALE, "n": "Dreadscale", "b": 1},
        note(0, CASTER, "nb.dps", f"acidmaw {ACIDMAW}"),
        note(0, ONPICK, "nb.dps", f"mobile {ACIDMAW}"),
        note(0, OFFPICK, "nb.dps", f"mobile {ACIDMAW}"),
        note(0, PLAYER, "nb.dps", f"mobile {ACIDMAW}"),
        note(10000, ONPICK, "nb.dps", "none"),
        {"t": 8000, "e": "death", "g": OFFPICK, "killer": DREADSCALE, "x": 0.0, "y": 0.0, "z": 0.0},
        {"t": 12000, "e": "end", "out": "wipe"},
    ]
    records += [targets_snap(when) for when in range(0, 13000, 1000)]
    # A cast at 6 s still counts through 8 s; the triggered one at 10 s never does
    records += [{"t": when, "e": "cast", "s": CASTER, "sp": 47809, "tgt": ACIDMAW, "ct": 2500}
                for when in range(0, 7000, 2000)]
    records.append({"t": 10000, "e": "cast", "s": CASTER, "sp": 47809, "tgt": ACIDMAW, "ct": 0, "tr": 1})
    return records


class TargetsPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "649_9_gormok-the-impaler_1789700000.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in targets_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_living_time_on_the_pick_on_the_other_worm_or_neither(self):
        # Onpick's first 2 s are on nothing, and its time under `none` counts nowhere. Offpick stops at
        # its death.
        self.assertEqual(nb.target_time(self.trace), {
            ONPICK: {"mobile": collections.Counter({"on": 8000, "neither": 2000})},
            OFFPICK: {"mobile": collections.Counter({"other": 8000})},
            CASTER: {"acidmaw": collections.Counter({"on": 9000, "neither": 3000})}})

    def test_raid_share_on_the_pick_per_branch(self):
        share, total = nb.on_pick_share(nb.target_time(self.trace))["mobile"]
        self.assertEqual(total, 18000)
        self.assertAlmostEqual(share, 8000 / 18000)

    def test_targets_prints_the_share(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_targets(self.trace)
        self.assertIn("raid on its pick: acidmaw 75% of 12.0 s, mobile 44% of 18.0 s", out.getvalue())

    def test_targets_reads_empty_on_another_boss(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_targets(Trace(FULL))
        self.assertIn("no nb.dps pick sampled", out.getvalue())


WALL = 5301    # tank, Icehowl's victim, takes a Toxin past the Spray's burst
AIM = 5302     # ranged, the Spray's target
BESIDE = 5303  # ranged, 6 yd off Aim, walks off the Spray
ROAM = 5304    # ranged, joins Aim and Beside at 30 s, walks half the daze
STILL = 5305   # heal, casts through the daze where it stands
STAB = 5306    # melee, its hold drifts twice

# 25H ids
PARALYTIC_SPRAY = 67617
PARALYTIC_TOXIN = 67620
HEROIC_BREATH = 67652
HEROIC_WHIRL = 67665

HEROIC_SPOTS = {WALL: (60.0, 0.0), AIM: (0.0, 0.0), BESIDE: (6.0, 0.0), ROAM: (30.0, 0.0), STILL: (36.0, 0.0),
                STAB: (62.0, 0.0)}


def heroic_position(guid: int, when: int) -> tuple[float, float]:
    # Roam stands 5.8 yd from Aim and Beside from 30 s, then walks 2 yd a snapshot from the daze's
    # start until 111 s.
    if guid == ROAM and 30000 <= when < 100000:
        return 3.0, 5.0
    if guid == ROAM and when >= 104000:
        return 30.0 + 2.0 * min((when - 104000) // 500, 14), 0.0
    return HEROIC_SPOTS[guid]


def icehowl_spot(when: int) -> tuple[float, float]:
    """At the origin, then 30 yd along x from the Whirl at 117 s to 120 s."""
    if when <= 117000:
        return 0.0, 0.0
    if when < 120000:
        return (when - 117000) / 100, 0.0
    return 30.0, 0.0


def heroic_snap(when: int) -> dict:
    units = []
    for guid in HEROIC_SPOTS:
        moving = 1 if guid == ROAM and 104000 <= when < 111000 else 0
        units.append([guid, *heroic_position(guid, when), 0.0, 0.0, 100.0, 100.0, 0, moving, 0, 0, 0])
    if when < 40000:
        units.append([ACIDMAW, 10.0, 30.0, 0.0, 0.0, 50.0, 0.0, AIM, 0, 0, 0, 0])
        units.append([DREADSCALE, 60.0, 3.0, 0.0, 0.0, 50.0, 0.0, WALL, 0, 0, 0, 0])
    if when >= 100000:
        health = 40.0 if when < 500000 else (526000 - when) / 2500
        units.append([ICEHOWL, *icehowl_spot(when), 0.0, 0.0, health, 0.0, WALL, 0, 0, 0, 0])
    return {"t": when, "e": "snap", "u": units}


def debuff(when: int, target: int, spell: int, source: int, removed: bool = False) -> dict:
    return {"t": when, "e": "aura", "d": target, "s": source, "sp": spell, "r": 1 if removed else 0, "st": 1}


def cast(when: int, source: int, spell: int, target: int = 0, ct: int = 0, triggered: bool = False) -> dict:
    rec = {"t": when, "e": "cast", "s": source, "sp": spell, "tgt": target, "ct": ct}
    if triggered:
        rec["tr"] = 1
    return rec


def move(when: int, guid: int, action: str, ok: bool = True) -> dict:
    return {"t": when, "e": "move", "g": guid, "k": "point", "x": 0.0, "y": 0.0, "z": 0.0, "tgt": 0,
            "ok": 1 if ok else 0, "r": "" if ok else "dup", "by": action, "pr": "combat"}


def heroic_pull(berserk_row: bool = True, end: int = 525000, src: str = "engage") -> list[dict]:
    records = [
        {"e": "hdr", "v": 13, "ts": 1789800000000, "map": 649, "inst": 11, "diff": 3,
         "boss": "gormok-the-impaler", "roster": [
             {"g": WALL, "n": "Wall", "r": "tank", "c": "warrior", "h": 0},
             {"g": AIM, "n": "Aim", "r": "ranged", "c": "hunter", "h": 0},
             {"g": BESIDE, "n": "Beside", "r": "ranged", "c": "mage", "h": 0},
             {"g": ROAM, "n": "Roam", "r": "ranged", "c": "warlock", "h": 0},
             {"g": STILL, "n": "Still", "r": "heal", "c": "priest", "h": 0},
             {"g": STAB, "n": "Stab", "r": "melee", "c": "rogue", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "gormok-the-impaler", "src": src},
        {"t": 1, "e": "unit", "g": GORMOK, "en": nb.NPC_GORMOK, "n": "Gormok the Impaler", "b": 1},
        {"t": 1, "e": "unit", "g": ACIDMAW, "en": nb.NPC_ACIDMAW, "n": "Acidmaw", "b": 1},
        {"t": 1, "e": "unit", "g": DREADSCALE, "en": nb.NPC_DREADSCALE, "n": "Dreadscale", "b": 1},
        {"t": 1, "e": "unit", "g": ICEHOWL, "en": nb.NPC_ICEHOWL, "n": "Icehowl", "b": 1},

        # Both worms up but for 20-25 s.
        note(0, WALL, "nb.worm", "1"),
        note(20000, WALL, "nb.worm", "3"),
        note(25000, WALL, "nb.worm", "2"),
        note(40000, WALL, "nb.worm", "0"),

        note(5000, STAB, "nb.wormhold", "set melee stand"),
        note(5400, STAB, "nb.wormhold", "release drift"),
        note(5600, STAB, "nb.wormhold", "set melee stand"),
        note(6000, STAB, "nb.wormhold", "release drift"),
        note(7000, ROAM, "nb.wormhold", "set spread full"),
        note(8000, ROAM, "nb.wormhold", "release drift"),
        note(9000, STILL, "nb.wormhold", "set spread pair"),
        note(9500, STILL, "nb.wormhold", "release spread"),

        # A Spray on Aim, ending at 11.1 s with Beside 6 yd off. Its Toxin lands on both in one burst;
        # Stab's comes before the splash, Wall's 600 ms after the burst's first, Still's Bile from the
        # other worm.
        cast(10000, ACIDMAW, PARALYTIC_SPRAY, AIM, 1100),
        note(10200, BESIDE, "nb.wormmove", "move 13 spray full"),
        note(10200, BESIDE, "nb.wormhold", "set spray full"),
        note(10300, ROAM, "nb.wormmove", "hold spread"),
        note(10600, BESIDE, "nb.wormmove", "hold spray"),
        debuff(10500, STAB, PARALYTIC_TOXIN, ACIDMAW),
        note(11000, BESIDE, "nb.wormhold", "release spray"),
        note(11600, AIM, "nb.wormmove", "move 4 spray full"),
        debuff(12400, AIM, PARALYTIC_TOXIN, ACIDMAW),
        debuff(12450, BESIDE, PARALYTIC_TOXIN, ACIDMAW),
        debuff(12500, STILL, nb.SPELL_BURNING_BILE, DREADSCALE),
        debuff(12600, STILL, nb.SPELL_BURNING_BILE, DREADSCALE, removed=True),
        debuff(13000, WALL, PARALYTIC_TOXIN, ACIDMAW),
        debuff(16000, AIM, PARALYTIC_TOXIN, ACIDMAW, removed=True),
        debuff(16000, BESIDE, PARALYTIC_TOXIN, ACIDMAW, removed=True),

        # A clean charge: the daze runs 104-119 s.
        note(100000, WALL, "nb.charge", "1"),
        note(101000, WALL, "nb.charge", "2"),
        note(102000, WALL, "nb.charge", "3"),
        note(104000, WALL, "nb.charge", "4"),
        note(100000, WALL, "nb.breath", "0"),
        note(104000, WALL, "nb.breath", "4"),
        move(103500, ROAM, "icehowl move to breath stand"),
        move(104100, ROAM, "icehowl move to breath stand"),
        *[move(when, ROAM, "reach spell", ok=False) for when in (104200, 104300, 104400, 104500)],
        move(106100, ROAM, "icehowl move to breath stand"),
        move(108100, ROAM, "icehowl move to breath stand"),
        move(109100, ROAM, "reach spell"),
        cast(103000, STILL, 48071, WALL, 2500),
        cast(105000, STILL, 48071, WALL, 2500),
        cast(110000, STILL, 48071, WALL, 2500),
        cast(112000, ROAM, 47809, WALL, 2500),
        cast(112500, ROAM, 47811, WALL, triggered=True),

        cast(105200, WALL, 32182),
        cast(300000, WALL, 2825),
        note(105200, WALL, "nb.burst", "heroism"),
        note(104800, STAB, "nb.burst", "killing spree"),
        {"t": 104800, "e": "act", "g": STAB, "a": "icehowl daze burst", "rel": 64.0, "vd": "OK"},
        {"t": 104900, "e": "act", "g": AIM, "a": "rapid fire", "rel": 29.0, "vd": "FAILED"},
        {"t": 109300, "e": "act", "g": AIM, "a": "rapid fire", "rel": 29.0, "vd": "OK"},
        {"t": 109400, "e": "act", "g": AIM, "a": "steady shot", "rel": 12.0, "vd": "OK"},
        {"t": 119200, "e": "act", "g": ROAM, "a": "metamorphosis", "rel": 28.5, "vd": "OK"},
        {"t": 105000, "e": "act", "g": STILL, "a": "use tinker", "rel": 20.0, "vd": "OK"},

        # He Whirls at 117 s and walks 30 yd by 120 s, breathing on the way and after.
        cast(117000, ICEHOWL, HEROIC_WHIRL, WALL),
        note(119000, WALL, "nb.breath", "3"),
        cast(119500, ICEHOWL, HEROIC_BREATH, WALL),
        debuff(119500, WALL, HEROIC_BREATH, ICEHOWL),
        note(120600, WALL, "nb.breath", "1"),
        cast(122000, ICEHOWL, HEROIC_BREATH, WALL),
        debuff(122000, WALL, HEROIC_BREATH, ICEHOWL),
        {"t": end, "e": "end", "out": "wipe"},
    ]
    if berserk_row:
        records.append(cast(518986, ICEHOWL, nb.SPELL_BERSERK, triggered=True))
    stamps = [*range(0, 41000, 1000), *range(100000, 125500, 500), *range(515000, 525500, 500)]
    records += [heroic_snap(when) for when in stamps if when <= end]
    return records


def load(folder: str, name: str, records: list[dict]) -> Trace:
    path = pathlib.Path(folder) / name
    path.write_text("\n".join(json.dumps(rec) for rec in records) + "\n", encoding="utf-8")
    return Trace(path)


class HeroicPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        cls.trace = load(cls.folder.name, "649_11_gormok-the-impaler_1789800000.ndjson", heroic_pull())

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_berserk_reads_its_cast_row_and_each_beasts_health(self):
        # Gormok is never sampled and the worms leave the snapshot at 40 s
        self.assertEqual(nb.berserk(self.trace), {
            "t": 518986, "cast": True, "reached": True,
            "health": {"Gormok": None, "Acidmaw": None, "Dreadscale": None, "Icehowl": 3.0}})

    def test_banner_prints_the_berserk_line(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_banner(self.trace)
        self.assertIn("Berserk 26662 at 8:38.986 (cast): Gormok dead, Acidmaw dead, Dreadscale dead, Icehowl 3.0%",
                      out.getvalue())

    def test_daze_reads_a_moving_and_a_still_bot(self):
        rows = nb.charges(self.trace)
        self.assertEqual([(row["stop"], row["outcome"]) for row in rows], [(104000, "daze")])
        daze = rows[0]["daze"]
        # 30 snapshots in the 15 s, Roam moving in the first 14; a refused move or a triggered cast
        # counts nowhere
        self.assertAlmostEqual(daze[ROAM]["share"], 14 / 30)
        self.assertAlmostEqual(daze[ROAM]["yards"], 28.0)
        self.assertEqual(daze[ROAM]["mover"], ("icehowl move to breath stand", 3))
        self.assertEqual(daze[ROAM]["casts"], 1)
        self.assertEqual(daze[STILL], {"share": 0.0, "yards": 0.0, "mover": None, "casts": 2})

    def test_burst_reads_lust_and_each_dps_bots_first_cooldown_in_the_daze(self):
        self.assertEqual(nb.charges(self.trace)[0]["burst"],
                         {"lust": (1200, WALL), "first": {STAB: 800, AIM: 5300}, "bots": 4, "health": (40.0, 40.0)})
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_charge(self.trace)
        self.assertIn("burst: lust +1.2 s (Wall), 2 of 4 DPS bots on a cooldown, the first at a median +3.0 s,"
                      " 1 within 2 s; him 40.0% -> 40.0%", out.getvalue())
        self.assertIn("lust: 1:45.200 in a daze, 5:00.000 outside a daze", out.getvalue())

    def test_burst_reads_a_warriors_cooldown_from_its_cast_when_the_action_reports_failure(self):
        fury = load(self.folder.name, "649_12_gormok-the-impaler_1789800000.ndjson", [
            {"e": "hdr", "v": 13, "ts": 1789800000000, "map": 649, "inst": 12, "diff": 3,
             "boss": "gormok-the-impaler", "roster": [
                 {"g": STAB, "n": "Stab", "r": "melee", "c": "warrior", "h": 0},
                 {"g": ROAM, "n": "Roam", "r": "melee", "c": "warrior", "h": 0}]},
            {"t": 0, "e": "pull", "boss": "gormok-the-impaler", "src": "engage"},
            {"t": 1500, "e": "act", "g": STAB, "a": "death wish", "rel": 22.0, "vd": "FAILED"},
            cast(1500, STAB, 12292),
            {"t": 1600, "e": "act", "g": ROAM, "a": "recklessness", "rel": 22.0, "vd": "FAILED"},
            {"t": 20000, "e": "end", "out": "wipe"},
        ])
        self.assertEqual(nb.daze_burst(fury, 1000, 16000)["first"], {STAB: 500})

    def test_breath_reads_nb_breath_the_whirl_and_his_walk(self):
        rows = nb.breaths(self.trace)
        self.assertEqual([(row["t"], row["state"], row["since_whirl"]) for row in rows],
                         [(119500, "3", 2500), (122000, "1", 5000)])
        self.assertEqual([row["walked"] for row in rows], [25.0, 20.0])

    def test_only_a_dazes_first_breath_reads_its_time_since_the_daze(self):
        rows = nb.breaths(self.trace)
        self.assertEqual([row["since_daze"] for row in rows], [500, None])
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_breath(self.trace)
        self.assertIn("0.5 s after the daze ended, 2.5 s after a Whirl", out.getvalue())
        self.assertIn("first after a daze: 1, 1.0 frozen a breath, max 1; 1.0 on the rest", out.getvalue())

    def test_spray_reads_the_splash_at_its_end_and_the_first_burst_of_its_debuff(self):
        rows = nb.spray_casts(self.trace)
        self.assertEqual([(row["t"], row["worm"], row["burning"], row["target"]) for row in rows],
                         [(10000, ACIDMAW, False, AIM)])
        self.assertEqual(rows[0]["inside"], {AIM, BESIDE})
        self.assertEqual(rows[0]["took"], [AIM, BESIDE])

    def test_spray_branches_inside_the_cast_only(self):
        self.assertEqual(nb.spray_casts(self.trace)[0]["moves"],
                         {BESIDE: collections.Counter({"move spray full": 1, "hold spray": 1})})

    def test_hold_releases_by_cause_and_role(self):
        self.assertEqual(nb.hold_releases(self.trace), {
            "drift": collections.Counter({"melee": 2, "ranged": 1}),
            "spread": collections.Counter({"heal": 1}),
            "spray": collections.Counter({"ranged": 1})})

    def test_caster_spread_skips_carriers_and_the_worms_under_ground(self):
        # Two pairs, one while Aim and Beside carry Toxin, nothing under ground, three once Roam joins
        spread = nb.caster_spread(self.trace)
        self.assertEqual(spread["pairs"], [2] * 13 + [1] * 4 + [2] * 8 + [3] * 10)
        self.assertEqual(spread["crowded"], 10)

    def test_every_section_prints(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_banner(self.trace)
            for _, _, section in nb.SECTIONS:
                section(self.trace)
        text = out.getvalue()
        self.assertIn("pairs within 10 yd median 2, max 3; one beside two others in 29%", text)
        self.assertIn("2.5 s after a Whirl, he moved 25.0 yd in the 4 s before", text)


class BerserkWithoutRow(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        cls.due = load(cls.folder.name, "649_12_gormok-the-impaler_1789800000.ndjson", heroic_pull(False))
        cls.short = load(cls.folder.name, "649_13_gormok-the-impaler_1789800000.ndjson",
                         heroic_pull(False, end=400000))
        cls.on_state = load(cls.folder.name, "649_14_gormok-the-impaler_1789800000.ndjson",
                            heroic_pull(False, src="bossstate"))

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def banner(self, trace: Trace) -> str:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_banner(trace)
        return out.getvalue()

    def test_with_no_row_berserk_is_due_520_s_in(self):
        self.assertEqual(nb.berserk(self.due), {
            "t": 520000, "cast": False, "reached": True,
            "health": {"Gormok": None, "Acidmaw": None, "Dreadscale": None, "Icehowl": 2.4}})
        self.assertIn("Berserk 26662 at 8:40.000 (due, no cast row): Gormok dead, Acidmaw dead, Dreadscale dead,"
                      " Icehowl 2.4%", self.banner(self.due))

    def test_a_trace_ending_first_never_reaches_it(self):
        self.assertEqual(nb.berserk(self.short), {"t": 520000, "cast": False, "reached": False, "health": {}})
        self.assertIn("Berserk 26662 due at 8:40.000, not reached", self.banner(self.short))

    def test_a_trace_opened_on_the_boss_state_dates_it_544_s_in(self):
        self.assertEqual(nb.berserk(self.on_state), {"t": 544150, "cast": False, "reached": False, "health": {}})
        self.assertIn("Berserk 26662 due at 9:04.150, not reached", self.banner(self.on_state))


def toxin_after_worms_pull() -> list[dict]:
    """Wall's Toxin ends inside the worm stage, Still's runs on past its end."""
    return [
        {"e": "hdr", "v": 13, "ts": 1789900000000, "map": 649, "inst": 15, "diff": 3,
         "boss": "trial-of-the-crusader", "roster": [
             {"g": WALL, "n": "Wall", "r": "tank", "c": "warrior", "h": 0},
             {"g": STILL, "n": "Still", "r": "heal", "c": "priest", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "trial-of-the-crusader", "src": "bossstate"},
        note(0, WALL, "nb.stage", "2"),
        note(50000, WALL, "nb.stage", "0"),
        note(65000, WALL, "nb.stage", "4"),
        debuff(20000, WALL, PARALYTIC_TOXIN, ACIDMAW),
        debuff(30000, WALL, PARALYTIC_TOXIN, ACIDMAW, removed=True),
        debuff(45000, STILL, PARALYTIC_TOXIN, ACIDMAW),
        debuff(90000, STILL, PARALYTIC_TOXIN, ACIDMAW, removed=True),
        {"t": 120000, "e": "end", "out": "wipe"},
    ]


SEATED = SNOBOLD + 1


def snobolds_left_pull() -> list[dict]:
    """Gormok dies at 30 s with a snobold half dead on Mender and one still seated; Seated is last sampled
    at 39 s and Dreadscale has a target from 45 s. Blade dies in the walk-in, Arrow long after it."""
    records = [
        {"e": "hdr", "v": 13, "ts": 1789950000000, "map": 649, "inst": 16, "diff": 3,
         "boss": "gormok-the-impaler", "roster": [
             {"g": HOLD, "n": "Hold", "r": "tank", "c": "warrior", "h": 0},
             {"g": MENDER, "n": "Mender", "r": "ranged", "c": "mage", "h": 0},
             {"g": ARROW, "n": "Arrow", "r": "ranged", "c": "hunter", "h": 0},
             {"g": BLADE, "n": "Blade", "r": "melee", "c": "rogue", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "gormok-the-impaler", "src": "engage"},
        {"t": 1, "e": "unit", "g": GORMOK, "en": nb.NPC_GORMOK, "n": "Gormok the Impaler", "b": 1},
        {"t": 1, "e": "unit", "g": DREADSCALE, "en": nb.NPC_DREADSCALE, "n": "Dreadscale", "b": 1},
        {"t": 1, "e": "unit", "g": SNOBOLD, "en": nb.NPC_SNOBOLD_VASSAL, "n": "Snobold Vassal"},
        {"t": 1, "e": "unit", "g": SEATED, "en": nb.NPC_SNOBOLD_VASSAL, "n": "Snobold Vassal"},
        {"t": 20000, "e": "aura", "d": MENDER, "s": SNOBOLD, "sp": nb.SPELL_SNOBOLLED, "r": 0, "st": 1},
        note(20000, ARROW, "nb.snobold", "left"),
        note(31000, ARROW, "nb.snobold", f"{MENDER} ranged"),
        note(35000, ARROW, "nb.snobold", f"{SEATED} free"),
        {"t": 34000, "e": "aura", "d": MENDER, "s": SNOBOLD, "sp": nb.SPELL_SNOBOLLED, "r": 1, "st": 0},
        {"t": 38000, "e": "death", "g": BLADE, "killer": SEATED, "x": 0.0, "y": 0.0, "z": 0.0},
        {"t": 90000, "e": "death", "g": ARROW, "killer": DREADSCALE, "x": 0.0, "y": 0.0, "z": 0.0},
        {"t": 100000, "e": "end", "out": "wipe"},
    ]
    for when in range(0, 101000, 1000):
        units = [[HOLD, 0.0, 0.0, 0.0, 0.0, 100.0, 100.0, 0, 0, 0, 0, 0, 0]]
        if when <= 30000:
            units.append([GORMOK, 1.0, 1.0, 0.0, 0.0, 100.0 - 3 * when / 1000, 0.0, HOLD, 0, 0, 0, 0])
        if when < 34000:
            units.append([SNOBOLD, 1.0, 1.0, 0.0, 0.0, 50.0 if when >= 30000 else 100.0, 0.0, 0, 0, 0, 0, 0])
        if when < 40000:
            units.append([SEATED, 1.0, 1.0, 0.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0])
        if when >= 35000:
            units.append([DREADSCALE, 9.0, 1.0, 0.0, 0.0, 100.0, 0.0, HOLD if when >= 45000 else 0, 0, 0, 0, 0])
        records.append({"t": when, "e": "snap", "u": units})
    return records


class SnoboldsLeft(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        cls.trace = load(cls.folder.name, "649_16_gormok-the-impaler_1789950000.ndjson", snobolds_left_pull())
        cls.wipe = load(cls.folder.name, "649_17_gormok-the-impaler_1789950000.ndjson",
                        [rec for rec in snobolds_left_pull() if rec.get("t", 0) <= 30000]
                        + [{"t": 30500, "e": "end", "out": "wipe"}])

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_each_throw_reads_gormoks_health_and_how_long_the_snobold_lived(self):
        self.assertEqual(nb.snobold_throws(self.trace),
                         [{"t": 20000, "snobold": SNOBOLD, "rider": MENDER, "gormok": 40.0, "dead": 33000}])

    def test_his_death_counts_the_living_and_the_last_ones_death_against_the_attack(self):
        self.assertEqual(nb.snobold_ends(self.trace),
                         {"died": 30000, "alive": [100.0, 50.0], "last": 39000, "attack": 45000, "deaths": [BLADE]})

    def test_a_pull_that_ends_with_him_has_no_walk_in(self):
        self.assertIsNone(nb.snobold_ends(self.wipe))

    def test_left_and_free_picks_count_under_their_own_word(self):
        self.assertEqual(nb.snobold_picks(self.trace)[ARROW], collections.Counter({"left": 1, "ranged": 1, "free": 1}))

    def test_snobold_prints_the_walk_in(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_snobold(self.trace)
        self.assertIn("thrown 0:20.000 on Mender (ranged), Gormok 40.0%, lived 13.0 s", out.getvalue())
        self.assertIn("Gormok dead 0:30.000: 2 snobold(s) alive (100%, 50%), the last one dead +9.0 s, the worms"
                      " attack +15.0 s; died from there to 20 s into the worms: Blade", out.getvalue())


class ToxinAfterWorms(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        cls.trace = load(cls.folder.name, "649_15_trial-of-the-crusader_1789900000.ndjson", toxin_after_worms_pull())

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_the_worm_stage_ends_with_its_last_span(self):
        self.assertEqual(nb.worms_end(self.trace), 50000)

    def test_only_toxin_carried_past_the_worms_outlives_them(self):
        self.assertEqual([(row["carrier"], row["outlived"]) for row in nb.toxin_spans(self.trace)],
                         [(WALL, False), (STILL, True)])

    def test_cure_prints_the_outlived_spans(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            nb.show_cure(self.trace)
        self.assertIn("outlived the worms: 1", out.getvalue())


if __name__ == "__main__":
    unittest.main()

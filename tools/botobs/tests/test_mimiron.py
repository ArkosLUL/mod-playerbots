"""Tests for the Mimiron reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic pull pins the arithmetic behind each section, and the shared fixture shows every section
reads empty on a trace that is not Mimiron rather than raising.
"""
from __future__ import annotations

import contextlib
import io
import json
import pathlib
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import mimiron as mm  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL = BOTOBS / "fixtures" / "full-v13.ndjson"

VX = 4294970000
BOMB = 4294970100
AGONY = 5001    # ranged
TREE = 5002     # heal
SHADOW = 5003   # melee
BULWARK = 5004  # tank

HOME = {AGONY: (22.0, 0.0), TREE: (0.0, 22.0), SHADOW: (3.0, 0.0), BULWARK: (-3.0, 0.0)}

ROSTER = [
    {"g": AGONY, "n": "Agony", "r": "ranged", "c": "warlock", "h": 0},
    {"g": TREE, "n": "Tree", "r": "heal", "c": "druid", "h": 0},
    {"g": SHADOW, "n": "Shadow", "r": "melee", "c": "rogue", "h": 0},
    {"g": BULWARK, "n": "Bulwark", "r": "tank", "c": "warrior", "h": 0},
]


def spot(guid: int, when: int) -> tuple[float, float]:
    # Agony is knocked 8 yd off her slot by the Rapid Burst step and walked back by the formation.
    if guid == AGONY and 10000 <= when <= 12000:
        return 22.0, 8.0
    return HOME[guid]


def is_moving(guid: int, when: int) -> int:
    if guid != AGONY:
        return 0
    return int(10000 <= when < 12000 or 12250 <= when < 13250)


def snap(when: int) -> dict:
    rows = [[VX, 0.0, 0.0, 364.0, 0.0, 90.0, 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0]]
    for guid in HOME:
        x, y = spot(guid, when)
        alive = 0.0 if guid == SHADOW and when >= 30000 else 100.0
        rows.append([guid, x, y, 364.0, 0.0, alive, 80.0, VX, is_moving(guid, when), 0, 0, 0, 0, 0.0])
    if 28000 <= when < 38000:
        rows.append([BOMB, 10.0, 0.0, 364.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def move(when: int, guid: int, by: str, x: float, y: float) -> dict:
    return {"t": when, "e": "move", "g": guid, "k": "point", "x": x, "y": y, "z": 364.0, "tgt": 0,
            "ok": 1, "r": "", "by": by, "pr": "forced"}


def mimiron_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 13, "ts": 1789700000000, "map": 603, "inst": 2, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": VX, "en": mm.NPC_VX001, "n": "VX-001", "b": 1},
        {"t": 1, "e": "unit", "g": BOMB, "en": mm.NPC_FROST_BOMB, "n": "Frost Bomb"},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "0"},
        {"t": 1000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "1"},
        {"t": 5000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "5"},
        {"t": 8000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "2"},

        # the slot notes: one new shape each, then Agony's slot slides a yard, then a count change
        {"t": 8000, "e": "note", "g": AGONY, "k": "mimiron.slot", "txt": "hmwedge 0/2 22,0,364"},
        {"t": 8000, "e": "note", "g": TREE, "k": "mimiron.slot", "txt": "hmwedge 1/2 0,22,364"},
        {"t": 9000, "e": "note", "g": AGONY, "k": "mimiron.slot", "txt": "hmwedge 0/2 23,0,364"},
        {"t": 9500, "e": "note", "g": AGONY, "k": "mimiron.slot", "txt": "hmwedge 1/3 25,5,364"},

        {"t": 9000, "e": "dmg", "s": VX, "d": TREE, "sp": mm.SPELL_HEAT_WAVE, "a": 2000},
        {"t": 9100, "e": "heal", "s": TREE, "d": AGONY, "sp": 48441, "a": 3000, "oh": 1000},
        {"t": 9200, "e": "cast", "s": BULWARK, "sp": 64205, "tgt": 0, "ct": 0},
        {"t": 9300, "e": "cast", "s": AGONY, "sp": 32182, "tgt": 0, "ct": 0},

        # step, walk back, step again: one A-B-A, and the walk back charged to the step
        move(10000, AGONY, mm.BURST_STEP, 22.0, 8.0),
        move(12100, AGONY, mm.FORMATION, 22.0, 0.0),
        move(14000, AGONY, mm.BURST_STEP, 22.0, -8.0),

        # a burst on Agony: Shadow sits on the centreline, Tree and Bulwark well off it
        {"t": 20000, "e": "cast", "s": VX, "sp": mm.SPELL_RAPID_BURST, "tgt": AGONY, "ct": 0},
        {"t": 20500, "e": "dmg", "s": VX, "d": AGONY, "sp": 64531, "a": 2200},
        {"t": 21000, "e": "dmg", "s": VX, "d": AGONY, "sp": 64532, "a": 2200},
        {"t": 21500, "e": "dmg", "s": VX, "d": AGONY, "sp": 64531, "a": 2200},
        {"t": 20500, "e": "dmg", "s": VX, "d": SHADOW, "sp": 64532, "a": 2200},

        # the bomb is summoned 3 s after the cast; one escape short of the clearance, one clear
        {"t": 25000, "e": "cast", "s": VX, "sp": mm.SPELL_FROST_BOMB, "tgt": 0, "ct": 2000},
        move(28500, AGONY, mm.BOMB_DODGE, 43.0, 0.0),
        move(28600, TREE, mm.BOMB_DODGE, 10.0, 45.0),

        move(29000, SHADOW, mm.FORMATION, 12.0, 0.0),
        move(29000, BULWARK, mm.FORMATION, -20.0, 0.0),

        {"t": 30000, "e": "death", "g": SHADOW, "killer": VX, "blow": [VX, 2000], "x": 3.0, "y": 0.0},
        {"t": 38200, "e": "dmg", "s": BOMB, "d": BULWARK, "sp": 65333, "a": 40000},
        {"t": 39000, "e": "death", "g": BULWARK, "killer": BULWARK, "cause": "reset", "x": -3.0, "y": 0.0},
        {"t": 40000, "e": "end", "out": "wipe"},
    ]
    records += [snap(when) for when in range(0, 40000, 250)]
    return records


# A second pull for the sections that need a barrage window and a phase 3: the Spinning Up cast at
# 16 s, its 14.5 s window and the 15 s after it all sit inside phase 2, so nothing phase 3 does
# lands in the storm the --spin section measures.
LATE_VX = 4294971000
LATE_ACU = 4294971001
FIREBOT_A = 4294971002
FIREBOT_B = 4294971003
ASSAULT = 4294971004
# A spread flame up and left of fire bot A, so its next spray lane runs straight through Tree.
FLAME = 4294971005

SPIN_AT = 16000
P3_AT = 50000


def late_spot(guid: int, when: int) -> tuple[float, float]:
    # Shadow is inside melee range of VX-001 for exactly the barrage window and out of it otherwise.
    if guid == SHADOW:
        return (9.0, 0.0) if SPIN_AT <= when < SPIN_AT + mm.SPIN_WINDOW_MS else (14.0, 0.0)
    # Bulwark stands under the model for the window, where the beams hit at any bearing.
    if guid == BULWARK and SPIN_AT <= when < SPIN_AT + mm.SPIN_WINDOW_MS:
        return (-2.0, 0.0)
    return HOME[guid]


def late_target(guid: int, when: int) -> int:
    return FIREBOT_B if guid == AGONY and 51000 <= when < 53000 else LATE_VX


def late_acu_hp(when: int) -> float:
    """1 point a second in the air, 4 on the floor: grounded runs 53 s to 57 s."""
    if when < 53000:
        return 60.0 - (when - P3_AT) / 1000.0
    if when < 57000:
        return 57.0 - 4.0 * (when - 53000) / 1000.0
    return 41.0 - (when - 57000) / 1000.0


def late_snap(when: int) -> dict:
    rows = [[LATE_VX, 0.0, 0.0, 364.0, 0.0, 90.0, 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0]]
    for guid in HOME:
        x, y = late_spot(guid, when)
        alive = 0.0 if guid == SHADOW and when > 54100 else 100.0
        # Tree walks for the whole 15 s after the barrage, and only Agony deals damage: 10 a second.
        walking = int(guid == TREE and 30500 <= when < 45500)
        dealt = 10 * (when // 1000) if guid == AGONY else 0
        rows.append([guid, x, y, 364.0, 0.0, alive, 80.0, late_target(guid, when), walking, 0, 0,
                     dealt, 0, 0.0])
    if P3_AT <= when <= 65000:
        # Down on the floor for the first second of the core window, then back up with the aura still
        # on, which is what a second core inside a live one does to it.
        z = 364.0 if 53000 <= when < 54000 else (385.0 if 54000 <= when < 57000 else 380.0)
        rows.append([LATE_ACU, 0.0, 0.0, z, 0.0, late_acu_hp(when), 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0])
    if P3_AT <= when < 62000:
        rows.append([FIREBOT_A, 12.0, 12.0, 364.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0])
        rows.append([FLAME, 6.0, 17.0, 364.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0])
    if P3_AT <= when < 55000:
        rows.append([FIREBOT_B, -12.0, 12.0, 364.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0])
    if P3_AT <= when < 54000:
        rows.append([ASSAULT, 5.0, 5.0, 364.0, 0.0, 100.0, 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def late_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 13, "ts": 1789700000000, "map": 603, "inst": 3, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": LATE_VX, "en": mm.NPC_VX001, "n": "VX-001", "b": 1},
        {"t": 1, "e": "unit", "g": LATE_ACU, "en": mm.NPC_AERIAL_COMMAND_UNIT, "n": "Aerial Command Unit",
         "b": 1},
        {"t": 1, "e": "unit", "g": FIREBOT_A, "en": mm.NPC_EMERGENCY_FIRE_BOT, "n": "Emergency Fire Bot"},
        {"t": 1, "e": "unit", "g": FIREBOT_B, "en": mm.NPC_EMERGENCY_FIRE_BOT, "n": "Emergency Fire Bot"},
        {"t": 1, "e": "unit", "g": ASSAULT, "en": mm.NPC_ASSAULT_BOT, "n": "Assault Bot"},
        {"t": 1, "e": "unit", "g": FLAME, "en": mm.NPC_FLAMES_SPREAD, "n": "Flames (Spread)"},

        # phase 4 twice, with a handover between them
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "2"},
        {"t": P3_AT, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "3"},
        {"t": 62000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "4"},
        {"t": 68000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "5"},
        {"t": 71000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "4"},

        {"t": SPIN_AT, "e": "cast", "s": LATE_VX, "sp": mm.SPELL_SPINNING_UP, "tgt": 0, "ct": 4000},
        {"t": 17000, "e": "dmg", "s": LATE_VX, "d": TREE, "sp": mm.SPELL_FLAMES, "a": 5000},
        # a mine on the healer counts, the same mine on ranged doesn't
        {"t": 18000, "e": "dmg", "s": LATE_VX, "d": TREE, "sp": 63009, "a": 9600},
        {"t": 18000, "e": "dmg", "s": LATE_VX, "d": AGONY, "sp": 63009, "a": 9600},
        {"t": 21000, "e": "dmg", "s": LATE_VX, "d": BULWARK, "sp": mm.SPELL_LASER_BARRAGE, "a": 20000},
        {"t": 21000, "e": "dmg", "s": LATE_VX, "d": SHADOW, "sp": mm.SPELL_LASER_BARRAGE, "a": 20000},

        # the storm after the window: one hit, one heal, one formation leg
        {"t": 31000, "e": "dmg", "s": LATE_VX, "d": BULWARK, "sp": mm.SPELL_HEAT_WAVE, "a": 40000},
        {"t": 31500, "e": "heal", "s": TREE, "d": BULWARK, "sp": 48441, "a": 10000, "oh": 2000},
        move(32000, TREE, mm.FORMATION, 0.0, 20.0),

        # two cores banked, the first spent at 52.9 s and the second chained as the landing ends
        {"t": 50500, "e": "note", "g": AGONY, "k": "mimiron.corestep", "txt": "loot"},
        {"t": 51000, "e": "note", "g": AGONY, "k": "mimiron.corestep", "txt": "hold"},
        {"t": 51500, "e": "note", "g": AGONY, "k": "mimiron.corestep", "txt": "loot-second"},
        {"t": 52900, "e": "note", "g": AGONY, "k": "mimiron.corestep", "txt": "use"},
        {"t": 53000, "e": "note", "g": AGONY, "k": "mimiron.core", "txt": "1"},
        {"t": 54000, "e": "note", "g": AGONY, "k": "mimiron.corestep", "txt": "pending"},
        {"t": 57000, "e": "note", "g": AGONY, "k": "mimiron.core", "txt": "0"},
        {"t": 57500, "e": "note", "g": AGONY, "k": "mimiron.corestep", "txt": "chain"},
        {"t": 57500, "e": "note", "g": AGONY, "k": "mimiron.corestep", "txt": "use"},

        {"t": 52000, "e": "aura", "d": TREE, "s": BULWARK, "sp": 48945, "r": 0, "st": 1, "dur": -1, "p": 1},
        {"t": 54000, "e": "dmg", "s": FIREBOT_A, "d": TREE, "sp": mm.SPELL_WATER_SPRAY, "a": 23000,
         "rs": 5000},
        {"t": 54100, "e": "death", "g": SHADOW, "killer": FIREBOT_A, "blow": [FIREBOT_A, 24000],
         "x": 14.0, "y": 0.0},
        {"t": 75000, "e": "end", "out": "wipe"},
    ]
    records += [late_snap(when) for when in range(0, 75000, 250)]
    return records


# A phase 2 for --fire: Agony dodges twice away from VX-001, once just after a tick and once clean at full
# health, Tree once toward it, and the formation notes one of each approach kind.
def fire_snap(when: int) -> dict:
    rows = [[VX, 0.0, 0.0, 364.0, 0.0, 90.0, 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0]]
    for guid, (x, y) in HOME.items():
        rows.append([guid, x, y, 364.0, 0.0, 100.0, 80.0, VX, 0, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def fire_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 4, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": VX, "en": mm.NPC_VX001, "n": "VX-001", "b": 1},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "2"},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.slot", "txt": "hmwedge 0/2 20,0,364"},

        {"t": 4500, "e": "dmg", "s": VX, "d": AGONY, "sp": mm.SPELL_FLAMES, "a": 3000},
        # one dodge in two legs, then a clean one; Tree's goes toward VX-001
        move(5000, AGONY, mm.FLAMES_DODGE, 30.0, 0.0),
        move(5200, AGONY, mm.FLAMES_DODGE, 31.0, 0.0),
        move(10000, AGONY, mm.FLAMES_DODGE, 26.0, 0.0),
        move(12000, TREE, mm.FLAMES_DODGE, 0.0, 15.0),

        # a detour from (22, 0) via (22, 6) to the slot at (20, 0)
        {"t": 14000, "e": "note", "g": AGONY, "k": "mimiron.approach", "txt": "detour +35"},
        move(14000, AGONY, mm.FORMATION, 22.0, 6.0),
        {"t": 15000, "e": "note", "g": AGONY, "k": "mimiron.approach", "txt": "cross 3.2"},
        {"t": 16000, "e": "note", "g": TREE, "k": "mimiron.approach", "txt": "none"},
        {"t": 20000, "e": "end", "out": "wipe"},
    ]
    records += [fire_snap(when) for when in range(0, 20000, 250)]
    return records


class FirePull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_4_mimiron_1789700002.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in fire_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_legs_close_together_are_one_dodge_judged_by_the_tick_before_it(self):
        row = mm.fire_rows(self.trace)["P2"]
        self.assertEqual((row["dodges"], row["burned"], row["full_unburned"]), (3, 1, 2))

    def test_a_dodge_is_judged_against_the_bot_target(self):
        row = mm.fire_rows(self.trace)["P2"]
        self.assertEqual((row["farther"], row["closer"], row["judged"]), (2, 1, 3))

    def test_approach_kinds_and_the_yards_a_detour_added(self):
        row = mm.fire_rows(self.trace)["P2"]
        self.assertEqual(dict(row["approach"]), {"detour": 1, "cross": 1, "none": 1})
        self.assertEqual(len(row["detour_extra"]), 1)
        self.assertAlmostEqual(row["detour_extra"][0], 6.0 + 40 ** 0.5 - 2.0)
        self.assertEqual(dict(row["fire"]), {"ranged": 3000})

    def test_ranged_and_healer_dodges_are_not_judged_for_the_wedge_half(self):
        self.assertEqual(mm.fire_rows(self.trace)["P2"]["wedge_judged"], 0)


def fallback_pull() -> list[dict]:
    refused = "(back0 mine0 cone0 fire11 bomb0 rocket0 burst0 shock0 spray0 move0 hold0 bombbot0)"
    records = [rec for rec in fire_pull() if rec.get("e") not in ("snap", "end")]
    records += [
        {"t": 1, "e": "unit", "g": FLAME, "en": mm.NPC_FLAMES_SPREAD, "n": "Flames (Spread)"},
        {"t": 16000, "e": "note", "g": BULWARK, "k": "mimiron.flee", "txt": f"flames+10 fallback +22 {refused}"},
        move(16100, BULWARK, mm.FLAMES_DODGE, 40.5, 1.0),
        {"t": 17000, "e": "note", "g": TREE, "k": "mimiron.castcut", "txt": "982"},
        {"t": 17250, "e": "note", "g": TREE, "k": "mimiron.castcut", "txt": "982"},
        {"t": 18000, "e": "note", "g": BULWARK, "k": "mimiron.flee", "txt": f"flames+10 fallback -45 {refused}"},
        move(18050, BULWARK, mm.FLAMES_DODGE, 30.0, 20.0),
        {"t": 19000, "e": "note", "g": BULWARK, "k": "mimiron.flee", "txt": f"flames+10 fallback {refused}"},
        {"t": 19500, "e": "note", "g": TREE, "k": "mimiron.flee", "txt": f"flames+3 ok +0 {refused}"},
        {"t": 20000, "e": "end", "out": "wipe"},
    ]
    for when in range(0, 20000, 250):
        record = fire_snap(when)
        record["u"].append([FLAME, 40.0, 0.0, 364.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0])
        records.append(record)
    return records


class FallbackPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_4_mimiron_1789700012.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in fallback_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_a_fallback_leg_counts_as_burning_only_inside_a_live_node(self):
        row = mm.fire_rows(self.trace)["P2"]
        self.assertEqual((row["fallbacks"], row["fallback_legs"], row["fallback_burning"]), (3, 2, 1))

    def test_a_cast_cut_is_counted_by_spell(self):
        row = mm.fire_rows(self.trace)["P2"]
        self.assertEqual(sum(row["cuts"].values()), 1)

    def test_the_view_prints_the_fallbacks(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_fire(self.trace)
        self.assertIn("fallbacks 3, 1 of 2 legs ended in a burn", out.getvalue())

    def test_a_tank_dodge_toward_the_wedge_slots_ends_on_the_wedge_half(self):
        row = mm.fire_rows(self.trace)["P2"]
        self.assertEqual((row["wedge_half"], row["wedge_judged"]), (2, 2))
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_fire(self.trace)
        self.assertIn("melee and tank dodges ending on the wedge's half of VX-001 2 of 2", out.getvalue())


def bomb_side_snap(when: int) -> dict:
    rows = [[VX, 0.0, 0.0, 364.0, 0.0, 90.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0]]
    for guid, (x, y) in {AGONY: (20.0, 0.0), TREE: (0.0, 22.0), SHADOW: (-6.0, 6.0),
                         BULWARK: (-6.0, -6.0)}.items():
        rows.append([guid, x, y, 364.0, 0.0, 100.0, 80.0, VX, 0, 0, 0, 0, 0, 0.0])
    if when >= 4000:
        rows.append([BOMB, -15.0, 0.0, 364.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def bomb_side_pull() -> list[dict]:
    refused = "(back0 mine0 cone0 fire3 bomb0 rocket0 burst2 shock0 spray0 move0 hold0 bombbot0)"
    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 6, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": VX, "en": mm.NPC_VX001, "n": "VX-001", "b": 1},
        {"t": 1, "e": "unit", "g": BOMB, "en": mm.NPC_FROST_BOMB, "n": "Frost Bomb"},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "2"},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.slot", "txt": "hmwedge 0/1 20,0,364"},
        {"t": 0, "e": "note", "g": SHADOW, "k": "mimiron.slot", "txt": "p2melee 0/2 -6,6,364"},
        {"t": 0, "e": "note", "g": BULWARK, "k": "mimiron.slot", "txt": "p2melee 1/2 -6,-6,364"},
        {"t": 2000, "e": "cast", "s": VX, "sp": mm.SPELL_FROST_BOMB, "tgt": 0, "ct": 2000},
        {"t": 4500, "e": "note", "g": SHADOW, "k": "mimiron.flee", "txt": f"frostbomb ok +22 {refused}"},
        move(4500, SHADOW, mm.BOMB_DODGE, -20.0, 25.0),
        {"t": 4600, "e": "note", "g": BULWARK, "k": "mimiron.flee", "txt": f"frostbomb fire ok -45 {refused}"},
        move(4600, BULWARK, mm.BOMB_DODGE, -25.0, 15.0),
        {"t": 4700, "e": "note", "g": AGONY, "k": "mimiron.flee", "txt": f"frostbomb far ok -60 {refused}"},
        {"t": 5000, "e": "note", "g": SHADOW, "k": "mimiron.flee", "txt": f"frostbomb lean ok +45 {refused}"},
        move(5000, SHADOW, mm.BOMB_DODGE, 20.0, 10.0),
        move(5100, AGONY, mm.BOMB_DODGE, 30.0, 0.0),
        {"t": 6000, "e": "cast", "s": VX, "sp": mm.SPELL_RAPID_BURST, "tgt": SHADOW, "ct": 0},
        {"t": 6500, "e": "dmg", "s": VX, "d": SHADOW, "sp": 64531, "a": 2200},
        {"t": 6500, "e": "dmg", "s": VX, "d": BULWARK, "sp": 64531, "a": 2200},
        {"t": 16000, "e": "end", "out": "wipe"},
    ]
    records += [bomb_side_snap(when) for when in range(0, 16000, 250)]
    return records


class BombSidePull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_6_mimiron_1789700006.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in bomb_side_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_a_melee_escape_lands_on_its_side_the_other_clump_or_the_wedge(self):
        row = mm.bomb_rows(self.trace)[0]
        self.assertEqual(dict(row["sides"]), {"own side": 1, "other clump": 1, "wedge": 1})
        self.assertEqual(row["escapes"], 4)

    def test_a_fire_sweep_note_counts_and_still_reads_as_an_escape(self):
        row = mm.bomb_rows(self.trace)[0]
        self.assertEqual(row["fire_sweeps"], 1)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_bomb(self.trace)
        self.assertIn("escape legs: own side 1, other clump 1, wedge 1, own band 1; fire sweeps 1, far sweeps 1",
                      out.getvalue())

    def test_a_far_sweep_note_counts_apart_from_the_fire_sweeps(self):
        row = mm.bomb_rows(self.trace)[0]
        self.assertEqual((row["far_sweeps"], row["fire_sweeps"]), (1, 1))
        self.assertTrue(mm.BOMB_FLEE.match("frostbomb far ok -60 (back0)"))

    def test_an_own_side_escape_is_in_its_band_only_30_to_90_deg_off_the_back(self):
        row = mm.bomb_rows(self.trace)[0]
        self.assertEqual(row["band"], 1)
        self.assertTrue(mm.in_clump_band(-51.0, -45.0))
        self.assertTrue(mm.in_clump_band(-90.0, -45.0))
        self.assertTrue(mm.in_clump_band(30.0, 45.0))
        self.assertFalse(mm.in_clump_band(-20.0, -45.0))
        self.assertFalse(mm.in_clump_band(40.0, -45.0))
        self.assertFalse(mm.in_clump_band(-95.0, -45.0))

    def test_each_clump_escape_bearing_is_its_legs_circular_mean_off_the_back(self):
        row = mm.bomb_rows(self.trace)[0]
        a, b, gap = mm.clump_spread(row["bearings"])
        self.assertAlmostEqual(a, -102.39, places=1)
        self.assertAlmostEqual(b, -30.96, places=1)
        self.assertAlmostEqual(gap, 71.43, places=1)
        self.assertIsNone(mm.clump_spread({"a": [10.0]}))
        self.assertAlmostEqual(mm.clump_spread({"a": [170.0], "b": [-170.0]})[2], 20.0, places=6)

    def test_a_melee_burst_after_the_bomb_counts_and_reaching_both_clumps_too(self):
        row = mm.bomb_rows(self.trace)[0]
        self.assertEqual((row["storm_casts"], row["storm_both"]), (1, 1))
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_bomb(self.trace)
        self.assertIn("clump escapes a -102, b -31 deg off VX-001's back, 71 apart; melee-carried bursts in the"
                      " 16 s from the bomb 1, both clumps in 1", out.getvalue())
        self.assertNotIn("phase 4:", out.getvalue())

    def test_a_phase_2_lean_counts_and_the_bomb_prints_who_stood_out_of_healer_reach(self):
        row = mm.bomb_rows(self.trace)[0]
        self.assertEqual((row["phase2"], row["phase4"], row["leans"]), (True, False, 1))
        self.assertEqual(sum(row["unreached"].values()), 0)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_bomb(self.trace)
        self.assertIn("phase 2: escapes leaning to the healers 1; out of every healer's reach at the blast:"
                      " melee and tanks 0, the rest 0", out.getvalue())

    def test_a_phase_2_bomb_seats_each_healer_off_the_wedge_centre_at_the_blast(self):
        row = mm.bomb_rows(self.trace)[0]
        self.assertEqual(row["healer_seats"], [(90, 22)])
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_bomb(self.trace)
        self.assertIn("healers off the wedge centre at the blast +90@22", out.getvalue())


LATE_BOMB_HOME = {AGONY: (30.0, 0.0), TREE: (-40.0, 0.0), SHADOW: (60.0, 0.0), BULWARK: (-35.0, 0.0)}
LATE_MKII = 4294970200
LATE_MKII_SPOT = (-30.0, 20.0)


def late_bomb_snap(when: int) -> dict:
    rows = [[VX, 0.0, 0.0, 364.0, 0.0, 50.0, 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0],
            [LATE_MKII, *LATE_MKII_SPOT, 364.0, 0.0, 50.0, 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0]]
    for guid, (x, y) in LATE_BOMB_HOME.items():
        dead = (guid == AGONY and when >= 15000) or (guid == BULWARK and when >= 23000)
        rows.append([guid, x, y, 364.0, 0.0, 0.0 if dead else 100.0, 80.0, VX, 0, 0, 0, 0, 0, 0.0])
    if 4000 <= when < 14500:
        rows.append([BOMB, 5.0, 0.0, 364.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def late_bomb_pull() -> list[dict]:
    refused = "(back0 mine0 cone0 fire0 bomb1 rocket0 burst0 shock0 spray0 move0 hold0 bombbot0)"
    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 7, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": VX, "en": mm.NPC_VX001, "n": "VX-001", "b": 1},
        {"t": 1, "e": "unit", "g": BOMB, "en": mm.NPC_FROST_BOMB, "n": "Frost Bomb"},
        {"t": 1, "e": "unit", "g": LATE_MKII, "en": mm.NPC_LEVIATHAN_MKII, "n": "Leviathan Mk II", "b": 1},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "4"},
        {"t": 2000, "e": "cast", "s": VX, "sp": mm.SPELL_FROST_BOMB, "tgt": 0, "ct": 2000},
        move(4800, TREE, mm.BOMB_DODGE, -40.0, 40.0),
        {"t": 7500, "e": "dmg", "s": LATE_MKII, "d": TREE, "sp": mm.SPELL_SHOCK_BLAST, "a": 9000},
        {"t": 7500, "e": "dmg", "s": LATE_MKII, "d": BULWARK, "sp": mm.SPELL_SHOCK_BLAST, "a": 9000},
        {"t": 19000, "e": "cast", "s": VX, "sp": mm.SPELL_FROST_BOMB, "tgt": 0, "ct": 2000},
        move(19500, SHADOW, mm.BOMB_DODGE, -20.0, 20.0),
        {"t": 20000, "e": "dmg", "s": LATE_MKII, "d": SHADOW, "sp": mm.SPELL_SHOCK_BLAST, "a": 9000},
        {"t": 4500, "e": "note", "g": SHADOW, "k": "mimiron.flee", "txt": f"frostbomb lean ok +45 {refused}"},
        move(4500, SHADOW, mm.BOMB_DODGE, 60.0, 0.0),
        {"t": 4600, "e": "note", "g": BULWARK, "k": "mimiron.flee", "txt": f"frostbomb ok +0 {refused}"},
        move(4600, BULWARK, mm.BOMB_DODGE, -35.0, 0.0),
        {"t": 4700, "e": "note", "g": AGONY, "k": "mimiron.flee", "txt": f"frostbomb lean locked {refused}"},
        {"t": 4800, "e": "note", "g": TREE, "k": "mimiron.flee", "txt": f"frostbomb lean fallback {refused}"},
        {"t": 8000, "e": "dmg", "s": VX, "d": SHADOW, "sp": 64536, "a": 6000},
        {"t": 8100, "e": "dmg", "s": VX, "d": TREE, "sp": 64536, "a": 6000},
        {"t": 10000, "e": "dmg", "s": VX, "d": SHADOW, "sp": 64537, "a": 6000},
        {"t": 14990, "e": "dmg", "s": VX, "d": AGONY, "sp": 64536, "a": 7000},
        {"t": 15000, "e": "death", "g": AGONY, "killer": VX, "blow": [VX, 7000], "x": 30.0, "y": 0.0},
        {"t": 22990, "e": "dmg", "s": VX, "d": BULWARK, "sp": 64537, "a": 7000},
        {"t": 23000, "e": "death", "g": BULWARK, "killer": VX, "blow": [VX, 7000], "x": -35.0, "y": 0.0},
        {"t": 26000, "e": "end", "out": "wipe"},
    ]
    records += [late_bomb_snap(when) for when in range(0, 26000, 250)]
    return records


class LateBombPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_7_mimiron_1789700007.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in late_bomb_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_a_lean_counts_only_when_its_fan_moved_the_bot_and_still_reads_as_an_escape(self):
        row = mm.bomb_rows(self.trace)[0]
        self.assertTrue(row["phase4"])
        self.assertEqual(row["leans"], 1)
        self.assertTrue(mm.BOMB_FLEE.match("frostbomb lean ok +45 (back0)"))
        self.assertFalse(mm.BOMB_FLEE.match("frostbomb lean locked (back0)"))

    def test_a_bot_out_of_reach_counts_only_with_another_healer_alive_with_mana(self):
        row = mm.bomb_rows(self.trace)[0]
        self.assertEqual(dict(row["unreached"]), {"melee and tanks": 1, "the rest": 1})

    def test_hand_pulse_casts_over_the_fuse_group_their_hits(self):
        row = mm.bomb_rows(self.trace)[0]
        self.assertEqual((row["fuse_pulses"], row["fuse_victims"]), (2, 3))

    def test_hand_pulse_deaths_count_inside_the_20_s_from_the_cast(self):
        row = mm.bomb_rows(self.trace)[0]
        self.assertEqual(row["pulse_dead"], 1)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_bomb(self.trace)
        self.assertIn("phase 4: escapes leaning to the MK II's target 1; out of every healer's reach at the blast:"
                      " melee and tanks 1, the rest 1; Hand Pulse over the fuse 2 casts, 1.5 hit a cast; Hand Pulse"
                      " deaths in the 20 s from the cast 1; escape legs into the MK II's Shock Blast reach 1, Shock"
                      " Blast hits on them 1", out.getvalue())

    def test_only_a_leg_from_outside_the_shock_reach_that_passes_inside_it_counts(self):
        row = mm.bomb_rows(self.trace)[0]
        self.assertEqual((row["shock_legs"], row["shock_hits"]), (1, 1))

    def test_a_bomb_the_snapshots_never_carried_still_counts_its_shock_legs(self):
        row = mm.bomb_rows(self.trace)[1]
        self.assertIsNone(row["seen"])
        self.assertEqual((row["shock_legs"], row["shock_hits"]), (1, 1))
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_bomb(self.trace)
        self.assertIn("0:19.000  cast, no bomb sampled after it\n            phase 4: escape legs into the MK II's"
                      " Shock Blast reach 1, Shock Blast hits on them 1", out.getvalue())


# A 1 to 2 handover from 11 s to 59 s: both bots hold 40 yd west, walk in from 46 s, and at phase 2
# Agony stands on her wedge slot while Tree is 9 yd short of hers.
CX, CY = mm.ROOM_CENTRE
LEAD = 5009  # a human healer who stays on the room centre throughout


def handover_spot(guid: int, when: int) -> tuple[float, float]:
    if when <= 11000:
        return CX - 30.0, CY
    if when < 50000:
        return (CX - 40.0, CY) if guid == AGONY else (CX - 40.0, CY + 4.0)
    return (2767.0, 2569.0) if guid == AGONY else (2744.0, 2600.0)


def handover_snap(when: int) -> dict:
    rows = []
    for guid in (AGONY, TREE):
        x, y = handover_spot(guid, when)
        mana = 40.0 if when <= 11000 else 90.0
        rows.append([guid, x, y, 364.0, 0.0, 100.0, mana, 0, 0, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def handover_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 6, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "0"},
        {"t": 1000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "1"},
        {"t": 11000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "0"},
        {"t": 28000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "5"},
        {"t": 59000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "2"},

        {"t": 1000, "e": "note", "g": AGONY, "k": "mimiron.handover", "txt": "0"},
        {"t": 11000, "e": "note", "g": AGONY, "k": "mimiron.handover", "txt": "1"},
        {"t": 11000, "e": "note", "g": AGONY, "k": "mimiron.hold", "txt": "180 deg 0 fire"},
        {"t": 28000, "e": "note", "g": AGONY, "k": "mimiron.handover", "txt": "2"},
        {"t": 46000, "e": "note", "g": AGONY, "k": "mimiron.handover", "txt": "3"},
        {"t": 59000, "e": "note", "g": AGONY, "k": "mimiron.handover", "txt": "0"},

        # a phase 1 slot, then the band, then the walk in
        {"t": 2000, "e": "note", "g": AGONY, "k": "mimiron.slot", "txt": "p1stack 0/2 2716,2580,364"},
        {"t": 11000, "e": "note", "g": AGONY, "k": "mimiron.slot", "txt": "hmhold 0/2 2705,2569,364"},
        {"t": 11000, "e": "note", "g": TREE, "k": "mimiron.slot", "txt": "hmhold 1/2 2705,2573,364"},
        {"t": 46000, "e": "note", "g": AGONY, "k": "mimiron.slot", "txt": "hmwedge 0/2 2767,2569,364"},
        {"t": 46000, "e": "note", "g": TREE, "k": "mimiron.slot", "txt": "hmwedge 1/2 2744,2591,364"},

        {"t": 15000, "e": "act", "g": TREE, "a": "drink", "rel": 4.2, "vd": "OK"},
        {"t": 16000, "e": "act", "g": AGONY, "a": "drink", "rel": 4.2, "vd": "IMPOSSIBLE"},
        {"t": 20000, "e": "dmg", "s": 4294970300, "d": AGONY, "sp": mm.SPELL_FLAMES, "a": 3000},
        {"t": 60000, "e": "dmg", "s": 4294970300, "d": AGONY, "sp": mm.SPELL_FLAMES, "a": 3000},
        {"t": 62000, "e": "end", "out": "wipe"},
    ]
    records += [handover_snap(when) for when in range(0, 62000, 250)]
    return records


class HandoverPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_6_mimiron_1789700004.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in handover_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_the_handover_runs_from_phase_1_to_phase_2_with_each_step_once(self):
        row = mm.handover_rows(self.trace)[0]
        self.assertEqual(row["span"], (11000, 59000))
        self.assertEqual(row["steps"], {"1": 11000, "2": 28000, "3": 46000})
        self.assertEqual(row["hold"], "180 deg 0 fire")

    def test_the_raid_is_measured_from_the_room_centre(self):
        spread = mm.handover_rows(self.trace)[0]["spread"]
        self.assertAlmostEqual(spread["walk in"][0], (40.0 + (40.0 ** 2 + 4.0 ** 2) ** 0.5) / 2)
        self.assertAlmostEqual(spread["P1 end"][1], 30.0)

    def test_only_a_handover_slot_counts_and_only_within_the_tolerance(self):
        row = mm.handover_rows(self.trace)[0]
        self.assertEqual((row["on_slot"], row["slotted"], row["living"]), (1, 2, 2))

    def test_mana_drinks_and_fire_inside_the_handover_only(self):
        row = mm.handover_rows(self.trace)[0]
        self.assertEqual(row["mana"], [(40.0, 90.0)])
        self.assertEqual(row["drinks"], [("Tree", 4.0)])
        self.assertEqual((row["fire"], row["dead"]), (3000, []))

    def test_a_phase_1_blip_still_finds_the_handover(self):
        records = handover_pull()
        at = next(index for index, rec in enumerate(records)
                  if rec.get("k") == "mimiron.phase" and rec.get("txt") == "1") + 1
        records[at:at] = [{"t": 5000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "0"},
                          {"t": 5300, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "1"}]
        path = pathlib.Path(self.folder.name) / "603_6_mimiron_1789700005.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in records) + "\n", encoding="utf-8")
        self.assertEqual([row["span"] for row in mm.handover_rows(Trace(path))], [(11000, 59000)])

    def test_a_human_elsewhere_counts_in_no_position_or_mana(self):
        records = handover_pull()
        records[0] = dict(records[0], roster=ROSTER + [{"g": LEAD, "n": "Lead", "r": "heal", "c": "priest",
                                                         "h": 1}])
        for rec in records:
            if rec.get("e") == "snap":
                rec["u"].append([LEAD, CX, CY, 364.0, 0.0, 100.0, 5.0, 0, 0, 0, 0, 0, 0, 0.0])
        path = pathlib.Path(self.folder.name) / "603_6_mimiron_1789700006.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in records) + "\n", encoding="utf-8")
        row = mm.handover_rows(Trace(path))[0]
        self.assertEqual(row["spread"], mm.handover_rows(self.trace)[0]["spread"])
        self.assertEqual((row["on_slot"], row["slotted"], row["living"]), (1, 2, 2))
        self.assertEqual(row["mana"], [(40.0, 90.0)])


POCKET = (2779.0, 2618.0)
SEED_IN, SEED_OUT = 4294970401, 4294970402
FLAME_OLD, FLAME_NEW, FLAME_POCKET = 4294970411, 4294970412, 4294970413
FLAMES = {FLAME_OLD: (5000, CX + 5.0, CY), FLAME_NEW: (30000, CX + 3.0, CY + 2.0),
          FLAME_POCKET: (15000, 2781.0, 2620.0)}
SEEDS = {SEED_IN: (15000, 2781.0, 2620.0), SEED_OUT: (30000, CX + 3.0, CY + 2.0)}


def pocket_spot(guid: int, when: int) -> tuple[float, float]:
    in_pocket = 11000 <= when <= 26000 or 51000 <= when <= 60000
    if guid == AGONY:
        return (2779.0, 2614.0) if in_pocket else (CX + 15.0, CY)
    return (2775.0, 2612.0) if in_pocket else (CX, CY + 15.0)


def pocket_snap(when: int) -> dict:
    rows = [[guid, *pocket_spot(guid, when), 364.0, 0.0, 100.0, 90.0, 0, 0, 0, 0, 0, 0, 0.0]
            for guid in (AGONY, TREE)]
    for guid, (born, x, y) in {**FLAMES, **SEEDS}.items():
        if when >= born:
            rows.append([guid, x, y, 364.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def pocket_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 6, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": SEED_IN, "en": mm.NPC_FLAMES_INITIAL, "n": "Flames (Initial)"},
        {"t": 1, "e": "unit", "g": SEED_OUT, "en": mm.NPC_FLAMES_INITIAL, "n": "Flames (Initial)"},
    ]
    records += [{"t": 1, "e": "unit", "g": guid, "en": mm.NPC_FLAMES_SPREAD, "n": "Flames (Spread)"}
                for guid in FLAMES]
    for when, value in ((1000, "2"), (10000, "5"), (34000, "3"), (50000, "5"), (66000, "4")):
        records.append({"t": when, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": value})
    for when, value in ((1000, "0"), (11000, "4"), (26000, "3"), (34000, "0"), (51000, "4"), (60000, "3"),
                        (66000, "0")):
        records.append({"t": when, "e": "note", "g": AGONY, "k": "mimiron.handover", "txt": value})
    records += [
        {"t": 11000, "e": "note", "g": AGONY, "k": "mimiron.pocket", "txt": "2779,2618 0 fire"},
        {"t": 24000, "e": "note", "g": AGONY, "k": "mimiron.seedwait", "txt": "1"},
        {"t": 26000, "e": "note", "g": AGONY, "k": "mimiron.seedwait", "txt": "0"},
        {"t": 68000, "e": "note", "g": AGONY, "k": "mimiron.tankspot", "txt": "2744,2569"},
        {"t": 20000, "e": "dmg", "s": FLAME_POCKET, "d": AGONY, "sp": mm.SPELL_FLAMES, "a": 3000},
        {"t": 40000, "e": "dmg", "s": FLAME_NEW, "d": TREE, "sp": mm.SPELL_FLAMES, "a": 4000},
        {"t": 70000, "e": "dmg", "s": FLAME_NEW, "d": TREE, "sp": mm.SPELL_FLAMES, "a": 5000},
        {"t": 80000, "e": "end", "out": "wipe"},
    ]
    records += [pocket_snap(when) for when in range(0, 80000, 250)]
    return records


class PocketPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_6_mimiron_1789700007.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in pocket_pull()) + "\n", encoding="utf-8")
        cls.rows = mm.pocket_rows(Trace(path))

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_one_row_per_later_handover_with_its_steps_and_seed_wait(self):
        self.assertEqual([(row["span"], row["next"]) for row in self.rows],
                         [((10000, 34000), "P3"), ((50000, 66000), "P4")])
        self.assertEqual(self.rows[0]["steps"], {"4": 11000, "3": 26000})
        self.assertEqual(self.rows[0]["seed_wait"], 14000)
        self.assertIsNone(self.rows[1]["seed_wait"])

    def test_a_reused_pocket_is_read_off_the_last_pick(self):
        self.assertEqual([(row["pocket"], row["picked_fire"]) for row in self.rows], [(POCKET, 0)] * 2)

    def test_seeds_are_placed_against_the_pocket_and_the_bots_in_it(self):
        row = self.rows[0]
        self.assertEqual(row["at_walk_in"], (2, 2))
        inside, outside = row["seeds"]
        self.assertEqual((inside["at"], inside["bots"]), (5000, (2, 2)))
        self.assertLessEqual(inside["pocket"], mm.POCKET_REACH)
        self.assertEqual((outside["at"], outside["bots"]), (20000, (0, 2)))
        self.assertLess(outside["centre"], mm.CENTRE_CLEAR)

    def test_centre_fire_at_the_open_and_flames_damage_by_window(self):
        first, second = self.rows
        self.assertEqual((first["centre_fire"], first["live_fire"], first["centre_laid"]), (2, 3, 1))
        self.assertEqual((first["fire"], first["fire_after"]), (3000, 4000))
        self.assertEqual((second["fire_after"], second["tank_spot_moves"]), (5000, 1))

    def test_the_view_prints_the_wait_and_the_seeds(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out), tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "603_6_mimiron_1789700008.ndjson"
            path.write_text("\n".join(json.dumps(rec) for rec in pocket_pull()) + "\n", encoding="utf-8")
            mm.show_pocket(Trace(path))
        self.assertIn("held past the walk in cue from +14.0 s for a seed wave due", out.getvalue())
        self.assertIn("pocket 2779,2618, 0 fire at the pick; bots in it at the walk in 2 of 2", out.getvalue())


NX, NY = mm.POCKET_NORTH
TX, TY = mm.PHASE1_TANK_SPOT
OPEN_SEED_A, OPEN_SEED_B, OPEN_SEED_C, OPEN_SEED_D = 4294970421, 4294970422, 4294970423, 4294970424
OPEN_SEEDS = {OPEN_SEED_A: (7000, NX + 2.0, NY), OPEN_SEED_B: (7250, NX - 3.0, NY + 4.0),
              OPEN_SEED_C: (7500, NX + 30.0, NY), OPEN_SEED_D: (30000, CX, CY)}
OPEN_LEAVES = {AGONY: 8000, TREE: 10000, SHADOW: 10000, BULWARK: 12000}
OPEN_SPOTS = {AGONY: (TX + 20.0, TY), TREE: (TX + 25.0, TY + 5.0), SHADOW: (TX + 5.0, TY), BULWARK: (TX, TY)}


def opening_spot(guid: int, when: int) -> tuple[float, float]:
    if when < OPEN_LEAVES[guid]:
        return NX + 2.0, NY - 2.0
    if guid == BULWARK and when < 15000:
        return CX, CY
    return OPEN_SPOTS[guid]


def opening_snap(when: int) -> dict:
    rows = [[guid, *opening_spot(guid, when), 364.0, 0.0, 0.0 if guid == TREE and when >= 50000 else 100.0,
             90.0, 0, 0, 0, 0, 0, 0, 0.0] for guid in (AGONY, TREE, SHADOW, BULWARK)]
    if when >= 0:
        mk_x, mk_y = (TX, TY) if when >= 20000 else (CX, CY)
        rows.append([MKII, mk_x, mk_y, 364.0, 0.0, 100.0, 0.0, BULWARK if when >= 13250 else 0, 0, 0, 0, 0, 0,
                     0.0])
    for guid, (born, x, y) in OPEN_SEEDS.items():
        if when >= born:
            rows.append([guid, x, y, 364.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def opening_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 6, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        opening_snap(-2000),
        opening_snap(-1000),
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": MKII, "en": mm.NPC_LEVIATHAN_MKII, "n": "Leviathan Mk II", "b": 1},
    ]
    records += [{"t": 1, "e": "unit", "g": guid, "en": mm.NPC_FLAMES_INITIAL, "n": "Flames (Initial)"}
                for guid in OPEN_SEEDS]
    for when, value in ((0, "0"), (13400, "1"), (60000, "5")):
        records.append({"t": when, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": value})
    for when, value in ((0, "4"), (7300, "5"), (13400, "0")):
        records.append({"t": when, "e": "note", "g": AGONY, "k": "mimiron.handover", "txt": value})
    records += [
        {"t": 20000, "e": "dmg", "s": OPEN_SEED_A, "d": SHADOW, "sp": mm.SPELL_FLAMES, "a": 3000},
        {"t": 50000, "e": "dmg", "s": OPEN_SEED_D, "d": TREE, "sp": mm.SPELL_FLAMES, "a": 5000},
        {"t": 50000, "e": "death", "g": TREE, "killer": OPEN_SEED_D, "x": CX, "y": CY,
         "rewind": [[50000, OPEN_SEED_D, mm.SPELL_FLAMES, 5000]]},
        {"t": 62000, "e": "end", "out": "wipe"},
    ]
    records += [opening_snap(when) for when in range(0, 62000, 250)]
    return records


class OpeningPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_6_mimiron_1789700013.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in opening_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)
        cls.row = mm.opening_rows(cls.trace)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_the_pocket_before_the_pull_and_both_opening_steps(self):
        self.assertEqual(self.row["p1"], (13400, 60000))
        self.assertEqual(self.row["pre"], (4, 4))
        self.assertEqual(self.row["steps"], {"4": 0, "5": 7300})

    def test_the_first_wave_is_the_seeds_within_two_seconds_of_the_first(self):
        self.assertEqual([when for when, _ in self.row["wave"]], [7000, 7250, 7500])
        self.assertEqual(sum(gap <= mm.POCKET_REACH for _, gap in self.row["wave"]), 2)
        self.assertEqual(self.row["at_seed"], (4, 4))

    def test_each_bot_leaves_the_pocket_once(self):
        self.assertEqual(sorted(self.row["left"]), [1000, 3000, 3000, 5000])

    def test_the_mk_ii_victim_its_tank_spot_and_the_raid_around_it(self):
        self.assertEqual(self.row["victim"], (13250, "tank"))
        self.assertEqual(self.row["at_spot"], 20000)
        self.assertEqual(self.row["west"], ((3, 4), (4, 4)))

    def test_flames_by_window_and_the_flames_deaths_before_phase_1_ends(self):
        self.assertEqual((self.row["fire_open"], self.row["fire_p1"], self.row["fire_dead"]), (3000, 8000, 1))

    def test_the_view_prints_the_opening(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_opening(self.trace)
        text = out.getvalue()
        self.assertIn("in the north pocket before the pull 4 of 4", text)
        self.assertIn("steps: pocket +0.0 s, walk to phase 1 +7.3 s", text)
        self.assertIn("first wave +7.0 s: 2 of 3 seeds in the pocket (2, 5, 30 yd off it); bots in it 4 of 4",
                      text)
        self.assertIn("left the pocket: 4 bots, median +3.0 s after the first seed", text)
        self.assertIn("MK II up +13.4 s, first on a tank at +13.2 s; at the tank spot +20.0 s", text)
        self.assertIn("bots within 40 yd of the tank spot: 3 of 4 at the wake, 4 of 4 10 s later", text)
        self.assertIn("Flames on the raid 3k in the first 40 s, 8k to phase 1's end at 1:00.000; 1 Flames deaths",
                      text)


MINE_A, MINE_B, MINE_C, MINE_D, MINE_E = 4294970201, 4294970202, 4294970203, 4294970204, 4294970205
MINES = {MINE_A: (30.0, 0.0), MINE_B: (35.0, 0.5), MINE_C: (10.0, 0.0), MINE_D: (-3.0, 1.0),
         MINE_E: (24.0, 1.0)}


def mine_snap(when: int) -> dict:
    rows = [[guid, x, y, 364.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0] for guid, (x, y) in MINES.items()]
    for guid, (x, y) in HOME.items():
        walking = guid == AGONY and (1000 <= when < 3000 or 13500 <= when < 14500)
        rows.append([guid, x, y, 364.0, 0.0, 100.0, 80.0, VX, int(walking), 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def mine_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 5, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "4"},
    ]
    records += [{"t": 1, "e": "unit", "g": guid, "en": mm.NPC_PROXIMITY_MINE, "n": "Proximity Mine"}
                for guid in MINES]
    records += [
        # past two mines on the way out, and hit by one a second in
        move(1000, AGONY, "mimiron shock blast action", 40.0, 0.0),
        {"t": 2000, "e": "dmg", "s": MINE_A, "d": AGONY, "sp": mm.SPELL_MINE_EXPLOSIONS[0], "a": 10000},
        # standing still, and killed by it
        {"t": 5000, "e": "dmg", "s": MINE_C, "d": TREE, "sp": mm.SPELL_MINE_EXPLOSIONS[1], "a": 9600},
        {"t": 5001, "e": "death", "g": TREE, "killer": MINE_C, "x": 0.0, "y": 22.0, "z": 364.0},
        # ends beside a mine; then a walk off the mine the bot stands by, which counts for neither
        move(6000, SHADOW, mm.FORMATION, 9.0, 2.0),
        move(7000, BULWARK, mm.FORMATION, -3.0, 10.0),
        # under a yard, so no leg at all; then a hit 5 s after it while walking
        move(9000, AGONY, "mimiron shock blast action", 22.5, 0.0),
        {"t": 14000, "e": "dmg", "s": MINE_B, "d": AGONY, "sp": mm.SPELL_MINE_EXPLOSIONS[0], "a": 5000},
        {"t": 15800, "e": "haz", "sp": 63274, "shape": "sweep", "x": 0.0, "y": 0.0, "z": 364.0, "ttl": 250,
         "lead": 0.35, "sweep": 0.5, "rate": 0.2, "live": 0.0},
        {"t": 16000, "e": "dmg", "s": MINE_E, "d": AGONY, "sp": mm.SPELL_MINE_EXPLOSIONS[0], "a": 9000},
        {"t": 16000, "e": "dmg", "s": MINE_D, "d": BULWARK, "sp": mm.SPELL_MINE_EXPLOSIONS[0], "a": 8000},
        {"t": 20000, "e": "end", "out": "wipe"},
    ]
    records += [move(8000, BULWARK, mm.MINE_STEP, -3.0, -4.0), move(12000, SHADOW, mm.MINE_STEP, 3.0, -4.0)]
    records += [mine_snap(when) for when in range(0, 20000, 250)]
    return records


class MinePull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_5_mimiron_1789700003.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in mine_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_a_hit_goes_to_the_recent_leg_of_a_moving_bot_else_standing(self):
        row = mm.mine_rows(self.trace)["P4"]
        self.assertEqual(dict(row["hits"]),
                         {"mimiron shock blast action": 1, mm.STANDING: 3, mm.OLDER_LEG: 1})
        self.assertEqual(dict(row["damage"]),
                         {"mimiron shock blast action": 10000, mm.STANDING: 26600, mm.OLDER_LEG: 5000})
        self.assertEqual(dict(row["kills"]), {mm.STANDING: 1})

    def test_legs_count_mines_passed_and_ended_beside_but_not_the_one_left(self):
        legs = mm.mine_rows(self.trace)["P4"]["legs"]
        self.assertEqual(legs["mimiron shock blast action"], [1, 1, 1, 0])
        self.assertEqual(legs[mm.FORMATION], [2, 1, 0, 1])

    def test_mine_steps_count_those_begun_at_the_trigger_radius_or_farther_and_the_melee(self):
        self.assertEqual(mm.mine_rows(self.trace)["P4"]["steps"], [2, 1, 2])

    def test_standing_hits_inside_the_dodge_radius_split_by_the_barrage_band(self):
        self.assertEqual(dict(mm.mine_rows(self.trace)["P4"]["underfoot"]),
                         {("ranged", "band"): 1, ("melee", "clear"): 1})

    def test_the_view_prints_per_phase(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_mines(self.trace)
        self.assertIn("P4   hits 5 for 41k, killing blows 1", out.getvalue())
        self.assertIn("mine steps 2 (melee 2), 1 of them from 3.0 yd or farther", out.getvalue())
        self.assertIn("standing inside the dodge radius: ranged 1 (barrage band 1, clear of it 0),"
                      " melee 1 (barrage band 0, clear of it 1)", out.getvalue())


class SyntheticPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_2_mimiron_1789700000.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in mimiron_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_phases_number_the_handovers_and_the_gaps(self):
        self.assertEqual(mm.phases(self.trace),
                         [(0, 1000, "Z1"), (1000, 5000, "P1"), (5000, 8000, "H1"), (8000, 40000, "P2")])

    def test_the_wipe_command_is_not_a_phase_death(self):
        dead = mm.deaths_by_phase(self.trace)
        self.assertEqual([rec["g"] for rec in dead["P2"]], [SHADOW])
        self.assertEqual(sum(len(rows) for rows in dead.values()), 1)

    def test_walking_is_charged_to_the_move_that_started_it(self):
        cell = mm.walk_table(self.trace)[("P2", "ranged")]
        self.assertEqual(cell["by"][mm.BURST_STEP], 2000)
        self.assertEqual(cell["by"][mm.FORMATION], 1000)
        self.assertEqual(cell["moving"], 3000)

    def test_a_step_walked_back_and_taken_again_is_one_flip(self):
        pair = " <-> ".join(sorted((mm.FORMATION, mm.BURST_STEP)))
        self.assertEqual(mm.flip_counts(self.trace), {("P2", pair): 1})

    def test_formation_yards_go_to_what_moved_the_bot_off(self):
        self.assertEqual(mm.formation_yards(self.trace)[("P2", mm.BURST_STEP)], [1, 8.0])

    def test_a_burst_sorts_the_raid_by_the_carrier_cone(self):
        rows = mm.burst_rows(self.trace)
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["carrier"], AGONY)
        self.assertEqual(rows[0]["carrier_ticks"], 3)
        self.assertEqual(rows[0]["cone"], [(SHADOW, 1, False)])
        self.assertEqual({guid for guid, _, _ in rows[0]["outside"]}, {TREE, BULWARK})

    def test_a_burst_on_ranged_that_hits_melee_is_a_cross_tick(self):
        cross = mm.burst_cross(self.trace, mm.burst_rows(self.trace))
        self.assertEqual(cross[("ranged", "ranged")], 3)
        self.assertEqual(cross[("ranged", "melee")], 1)
        self.assertEqual(sum(cross.values()), 4)

    def test_the_fuse_runs_from_the_summon(self):
        rows = mm.bomb_rows(self.trace)
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["seen"], 28000)
        self.assertEqual(sum(row["inside"].values()), 4)
        self.assertEqual((row["escapes"], row["short_stand"], row["short_clearance"]), (2, 0, 1))
        self.assertEqual(row["hits"], 1)

    def test_a_walk_deeper_into_a_live_bomb_is_a_walk_in(self):
        row = mm.bomb_rows(self.trace)[0]
        self.assertEqual(row["walk_ins"], {mm.FORMATION: 1})
        self.assertEqual(row["vx_moved"], 0.0)

    def test_an_escape_past_90_degrees_and_the_blast_on_a_bot_whose_last_escape_it_was(self):
        records = mimiron_pull() + [
            {"t": 28500, "e": "note", "g": AGONY, "k": "mimiron.flee", "txt": "frostbomb ok -22 (back0)"},
            {"t": 28600, "e": "note", "g": TREE, "k": "mimiron.flee", "txt": "frostbomb ok +113 (back0)"},
            {"t": 29000, "e": "note", "g": TREE, "k": "mimiron.flee", "txt": "frostbomb ok -90 (back0)"},
            {"t": 30000, "e": "note", "g": BULWARK, "k": "mimiron.flee", "txt": "frostbomb ok -113 (back0)"},
        ]
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "603_2_mimiron_1789700001.ndjson"
            path.write_text("\n".join(json.dumps(rec) for rec in records) + "\n", encoding="utf-8")
            trace = Trace(path)
            row = mm.bomb_rows(trace)[0]
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                mm.show_bomb(trace)
        self.assertEqual((row["wide"], row["wide_hits"]), (2, 1))
        self.assertIn("escape legs past 90 deg off straight away 2, blast hits on a bot whose last escape was one 1",
                      out.getvalue())

    def test_slot_changes_split_by_cause(self):
        cell = mm.slot_churn(self.trace)["P2"]
        self.assertEqual(cell["new"], 2)
        self.assertEqual(cell["anchor"], [1.0])
        self.assertEqual(len(cell["count"]), 1)
        self.assertAlmostEqual(cell["count"][0], 29 ** 0.5)
        self.assertEqual(cell["index"], [])

    def test_the_healing_race_reads_effective_healing(self):
        first = mm.heal_rows(self.trace)[0]
        self.assertEqual(first["heat"], 2000)
        self.assertEqual(first["healed"], 2000)
        self.assertIn("guardian", first["events"])

    def test_the_lust_lands_in_the_bucket_it_was_cast_in(self):
        rows = mm.heal_rows(self.trace)
        self.assertIn("lust", rows[0]["events"])
        self.assertNotIn("lust", rows[1]["events"])


class LaterPhases(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_3_mimiron_1789700001.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in late_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_a_phase_that_comes_round_twice_gets_its_own_label(self):
        self.assertEqual(mm.phases(self.trace),
                         [(0, 50000, "P2"), (50000, 62000, "P3"), (62000, 68000, "P4"),
                          (68000, 71000, "H1"), (71000, 75000, "P4b")])

    def test_the_barrage_window_is_measured_against_the_time_before_it(self):
        rows = mm.spin_rows(self.trace)
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual((row["dealt_before"], row["dealt_inside"]), (150, 140))
        self.assertEqual(row["melee_in_range"], row["melee_rows"])
        self.assertEqual(row["fire"], 5000)
        self.assertEqual(row["heal_mines"], 9600)
        self.assertEqual((row["beam"], row["boundary"]), (2, 1))
        self.assertEqual(row["deaths"], [])

    def test_the_storm_after_the_window_is_its_own_count(self):
        row = mm.spin_rows(self.trace)[0]
        self.assertEqual((row["taken"], row["healed"]), (40000, 8000))
        self.assertEqual(row["heal_moving"], 1.0)
        self.assertEqual((row["legs"], row["yards"]), (1, 2.0))

    def test_phase_3_counts_every_fire_bot_and_who_shot_one(self):
        rows = mm.p3_rows(self.trace)
        self.assertEqual(rows["alive_max"], 2)
        self.assertAlmostEqual(rows["alive_mean"], 68 / 48)
        self.assertEqual(rows["firebots"][FIREBOT_B]["aimed"], 8)
        self.assertEqual(rows["aimed_seconds"], 2.0)
        self.assertEqual(rows["assaults"], [3750])

    def test_water_spray_damage_and_the_death_it_caused(self):
        rows = mm.p3_rows(self.trace)
        self.assertEqual((rows["spray"], rows["spray_deaths"]), (23000, 1))
        self.assertEqual(dict(rows["coresteps"]),
                         {"loot": 1, "hold": 1, "loot-second": 1, "use": 2, "pending": 1, "chain": 1})

    def test_a_spray_reads_its_resist_the_aura_and_the_lane_it_came_down(self):
        rows = mm.p3_rows(self.trace)
        self.assertEqual(rows["spray_hits"], 1)
        self.assertAlmostEqual(rows["spray_resisted"], 5000 / 28000)
        self.assertEqual(rows["spray_on_aura"], 1)
        self.assertEqual(rows["spray_in_lane"], 1)

    def test_the_core_ledger_pairs_each_use_with_the_oldest_core_held(self):
        cores = mm.p3_rows(self.trace)["cores"]
        self.assertEqual((cores["looted"], cores["used"], cores["lost"], cores["chained"]), (2, 2, 0, 1))
        self.assertEqual(cores["held"], [2400, 6000])

    def test_the_unit_only_dies_on_the_floor(self):
        rows = mm.p3_rows(self.trace)
        self.assertEqual(rows["grounded"], (4000, 16.0))
        self.assertEqual(rows["airborne"], (8000, 8.0))

    def test_a_latched_landing_that_climbs_back_counts_only_the_floor(self):
        landing = mm.p3_rows(self.trace)["landings"][0]
        self.assertEqual(landing["span"], (53000, 57000))
        # 4 of the window's 17 samples are on the floor, and one use fed it.
        self.assertAlmostEqual(landing["floor"], 4.0 * 4 / 17)
        self.assertEqual(landing["cores"], 1)


MKII = 4294970400


def unreach_snap(when: int) -> dict:
    if when < 4000:
        health = 70.0 - when / 1000.0
    elif when < 6000:
        health = 66.0
    elif when < 9000:
        health = 99.0
    elif when < 20000:
        health = 0.5
    else:
        health = 50.0
    rows = [[MKII, 0.0, 0.0, 364.0, 0.0, health, 0.0, BULWARK, 0, 5, 0, 0, 0, 0.0]]
    rows += [[guid, x, y, 364.0, 0.0, 100.0, 80.0, MKII, 0, 0, 0, 0, 0, 0.0] for guid, (x, y) in HOME.items()]
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def unreach_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 13, "ts": 1789700000000, "map": 603, "inst": 6, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": MKII, "en": mm.NPC_LEVIATHAN_MKII, "n": "Leviathan Mk II", "b": 1},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "1"},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.unreach", "txt": "0"},
        {"t": 4000, "e": "note", "g": AGONY, "k": "mimiron.unreach", "txt": str(BULWARK)},
        {"t": 4100, "e": "note", "g": BULWARK, "k": "mimiron.flee",
         "txt": "unreach ok +0 (back0 mine0 cone0 fire0 bomb0 rocket0 burst0 shock0 spray0 move0 hold0)"},
        {"t": 4400, "e": "note", "g": BULWARK, "k": "mimiron.flee",
         "txt": "unreach locked (back0 mine0 cone0 fire0 bomb0 rocket0 burst0 shock0 spray0 move1 hold0)"},
        {"t": 7000, "e": "note", "g": AGONY, "k": "mimiron.unreach", "txt": "0"},
        {"t": 25000, "e": "end", "out": "wipe"},
    ]
    records += [unreach_snap(when) for when in range(0, 25000, 250)]
    return records


class UnreachPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_6_mimiron_1789700004.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in unreach_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_a_latch_spans_until_it_names_nobody_and_counts_its_victim_steps(self):
        rows = mm.unreach_rows(self.trace)
        self.assertTrue(rows["probed"])
        self.assertEqual(len(rows["latched"]), 1)
        span = rows["latched"][0]
        self.assertEqual(span["span"], (4000, 7000))
        self.assertEqual(span["victim"], BULWARK)
        self.assertEqual(span["health"], (66.0, 99.0, 99.0))
        self.assertEqual((span["ok"], span["steps"]), (1, 2))

    def test_a_rise_off_the_repair_floor_counts_and_self_repair_does_not(self):
        rises = mm.unreach_rows(self.trace)["rises"]
        self.assertEqual([(rise["t"], rise["from"], rise["to"]) for rise in rises], [(6000, 66.0, 99.0)])

    def test_the_view_names_the_victim(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_unreach(self.trace)
        self.assertIn("Bulwark", out.getvalue())
        self.assertIn("rises off the repair floor: 1", out.getvalue())


KEPT_A = 4294970500
KEPT_B = 4294970501


def firebot_snap(when: int) -> dict:
    rows = []
    for guid, (x, y) in HOME.items():
        alive = 0.0 if guid == SHADOW and when >= 17000 else 100.0
        target = KEPT_A if guid == AGONY and 15000 <= when < 16000 else 0
        rows.append([guid, x, y, 364.0, 0.0, alive, 80.0, target, 0, 0, 0, 0, 0, 0.0])
    rows.append([KEPT_A, 10.0, 10.0, 364.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0])
    if when < 12000:
        rows.append([KEPT_B, -10.0, 10.0, 364.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def siren(when: int, guid: int, removed: int) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": KEPT_A, "sp": mm.SPELL_DEAFENING_SIREN, "r": removed,
            "st": 1, "dur": -1, "p": 0}


def veto(when: int, guard: str) -> dict:
    return {"t": when, "e": "veto", "g": AGONY, "m": guard, "a": "rain of fire"}


def firebot_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 13, "ts": 1789700000000, "map": 603, "inst": 7, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": KEPT_A, "en": mm.NPC_EMERGENCY_FIRE_BOT, "n": "Emergency Fire Bot"},
        {"t": 1, "e": "unit", "g": KEPT_B, "en": mm.NPC_EMERGENCY_FIRE_BOT, "n": "Emergency Fire Bot"},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "3"},
        {"t": 10000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "5"},
        {"t": 14000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "4"},

        {"t": 5000, "e": "dmg", "s": KEPT_A, "d": TREE, "sp": mm.SPELL_FLAMES, "a": 3000},
        {"t": 15000, "e": "dmg", "s": KEPT_A, "d": AGONY, "sp": mm.SPELL_FLAMES, "a": 3100},
        {"t": 16000, "e": "dmg", "s": KEPT_A, "d": AGONY, "sp": mm.SPELL_FLAMES, "a": 3100},
        {"t": 16000, "e": "dmg", "s": KEPT_A, "d": KEPT_B, "sp": mm.SPELL_FLAMES, "a": 3100},
        {"t": 17000, "e": "dmg", "s": KEPT_A, "d": SHADOW, "sp": mm.SPELL_WATER_SPRAY, "a": 24000},
        {"t": 17000, "e": "death", "g": SHADOW, "killer": KEPT_A, "blow": [KEPT_A, 24000], "x": 3.0, "y": 0.0},

        siren(9000, AGONY, 0), siren(11000, AGONY, 1),
        siren(15000, TREE, 0), siren(17000, TREE, 1),
        siren(19000, BULWARK, 0),

        veto(8000, mm.FIREBOT_AOE_GUARD),
        veto(15500, mm.FIREBOT_AOE_GUARD), veto(16500, mm.FIREBOT_AOE_GUARD), veto(16600, "mimiron target guard"),

        move(17500, TREE, mm.FIREBOT_STEP, 5.0, 22.0),
        {**move(17600, TREE, mm.FIREBOT_STEP, 6.0, 22.0), "ok": 0},
        move(18000, TREE, mm.FORMATION, 0.0, 22.0),
        {"t": 16500, "e": "cast", "s": VX, "sp": mm.SPELL_SPINNING_UP, "tgt": 0, "ct": 4000},
        {"t": 13500, "e": "note", "g": SHADOW, "k": "mimiron.flee", "txt": "spray ok +0 (back0)"},
        {"t": 16900, "e": "note", "g": SHADOW, "k": "mimiron.flee", "txt": "flames+3 ok +0 (back0)"},
        {"t": 20000, "e": "end", "out": "wipe"},
    ]
    records += [firebot_snap(when) for when in range(0, 20000, 250)]
    return records


class FireBotPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_7_mimiron_1789700005.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in firebot_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)
        cls.rows = {row["label"]: row for row in mm.firebot_rows(cls.trace)}

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_one_row_per_phase_from_phase_3_on(self):
        self.assertEqual(list(self.rows), ["P3", "H1", "P4"])

    def test_fire_bots_alive_at_each_open_and_close_and_the_one_gone_in_the_handover(self):
        counts = {label: (row["open"], row["close"], row["max"], row["seen"], row["gone"])
                  for label, row in self.rows.items()}
        self.assertEqual(counts, {"P3": (2, 2, 2, 2, 0), "H1": (2, 1, 2, 2, 1), "P4": (1, 1, 1, 1, 0)})
        self.assertEqual(self.rows["H1"]["mean"], 1.5)

    def test_flames_and_spray_on_the_raid_only(self):
        p4 = self.rows["P4"]
        self.assertEqual((p4["flames"], p4["flames_ticks"]), (6200, 2))
        self.assertEqual((p4["spray"], p4["spray_hits"], p4["spray_deaths"]), (24000, 1, 1))
        self.assertEqual((self.rows["P3"]["flames"], self.rows["P3"]["spray_hits"]), (3000, 0))

    def test_a_silence_counts_where_it_landed_and_its_time_where_it_ran(self):
        self.assertEqual([self.rows[label]["siren"] for label in ("P3", "H1", "P4")], [1, 0, 2])
        self.assertEqual([self.rows[label]["silenced"] for label in ("P3", "H1", "P4")], [1.0, 1.0, 3.0])

    def test_aim_the_splash_guard_and_the_accepted_spray_steps(self):
        p4 = self.rows["P4"]
        self.assertEqual((p4["aimed"], p4["aoe_holds"], p4["steps"]), (1.0, 2, 1))
        self.assertEqual(self.rows["P3"]["aoe_holds"], 1)

    def test_a_spray_inside_a_barrage_window_with_no_spray_note_in_the_3_s_before(self):
        p4 = self.rows["P4"]
        self.assertEqual(p4["barrage_s"], 3.5)
        self.assertEqual((p4["barrage_spray_hits"], p4["barrage_spray_deaths"], p4["barrage_spray_silent"]),
                         (1, 1, 1))
        self.assertEqual(p4["barrage_steps"], 1)
        self.assertEqual(self.rows["P3"]["barrage_s"], 0.0)

    def test_a_spray_note_in_the_3_s_before_means_the_escape_ran(self):
        records = firebot_pull() + [
            {"t": 15000, "e": "note", "g": SHADOW, "k": "mimiron.flee", "txt": "spray locked (move1)"}]
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "603_7_mimiron_1789700006.ndjson"
            path.write_text("\n".join(json.dumps(rec) for rec in records) + "\n", encoding="utf-8")
            rows = {row["label"]: row for row in mm.firebot_rows(Trace(path))}
        self.assertEqual(rows["P4"]["barrage_spray_silent"], 0)

    def test_the_cone_s_last_sweep_row_ends_the_barrage_window(self):
        records = firebot_pull() + [
            {"t": when, "e": "haz", "sp": mm.SPELL_SPINNING_UP, "shape": "sweep", "x": 0.0, "y": 0.0, "z": 364.0,
             "ttl": 250, "lead": 1.0, "sweep": 1.8, "rate": 0.18, "live": 0.0} for when in (16600, 16850, 17100)]
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "603_7_mimiron_1789700007.ndjson"
            path.write_text("\n".join(json.dumps(rec) for rec in records) + "\n", encoding="utf-8")
            rows = {row["label"]: row for row in mm.firebot_rows(Trace(path))}
        p4 = rows["P4"]
        self.assertEqual(p4["barrage_s"], 0.601)
        self.assertEqual((p4["barrage_spray_hits"], p4["barrage_spray_deaths"]), (1, 1))
        self.assertEqual(p4["barrage_steps"], 0)

    def test_no_walk_back_without_a_spray_step_before_it(self):
        self.assertEqual([self.rows[label]["walkbacks"] for label in ("P3", "H1", "P4")], [0, 0, 0])
        self.assertEqual(self.rows["P4"]["walkback_spray_hits"], 0)

    def test_a_walk_back_after_a_spray_step_and_the_spray_that_followed(self):
        records = firebot_pull() + [
            move(15000, SHADOW, mm.FIREBOT_STEP, 3.0, 4.0),
            {"t": 15000, "e": "note", "g": SHADOW, "k": "mimiron.flee", "txt": "spray ok -45 (back0)"},
            {"t": 16950, "e": "dmg", "s": KEPT_A, "d": SHADOW, "sp": mm.SPELL_WATER_SPRAY, "a": 9000},
            {"t": 17500, "e": "note", "g": TREE, "k": "mimiron.flee", "txt": "siren ok +0 (back0)"},
            move(15400, SHADOW, "set behind", 3.0, 0.0),
            move(17800, TREE, "reach spell", 0.0, 20.0),
            move(17600, SHADOW, "reach melee", 3.0, 0.0),
        ]
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "603_7_mimiron_1789700008.ndjson"
            path.write_text("\n".join(json.dumps(rec) for rec in records) + "\n", encoding="utf-8")
            rows = {row["label"]: row for row in mm.firebot_rows(Trace(path))}
        p4 = rows["P4"]
        self.assertEqual((p4["walkbacks"], p4["walkback_spray_hits"], p4["walkback_spray_deaths"]), (1, 2, 1))

    def test_a_repeated_spray_step_with_no_note_of_its_own_and_a_fallback_step(self):
        records = firebot_pull() + [
            {"t": 14200, "e": "note", "g": TREE, "k": "mimiron.flee", "txt": "spray fallback (back0 spray11)"},
            move(14200, TREE, mm.FIREBOT_STEP, 4.0, 22.0),
            move(15000, TREE, mm.FIREBOT_STEP, 5.0, 22.0),
            move(17000, TREE, "reach spell", 0.0, 20.0),
        ]
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "603_7_mimiron_1789700009.ndjson"
            path.write_text("\n".join(json.dumps(rec) for rec in records) + "\n", encoding="utf-8")
            rows = {row["label"]: row for row in mm.firebot_rows(Trace(path))}
        self.assertEqual(rows["P4"]["walkbacks"], 1)

    def test_an_escape_refused_on_every_rung_the_spray_after_it_and_a_ladder_leg(self):
        records = firebot_pull() + [
            {"t": 14500, "e": "note", "g": SHADOW, "k": "mimiron.flee", "txt": "spray unsafe (back0 spray11)"},
            {"t": 15000, "e": "note", "g": SHADOW, "k": "mimiron.flee", "txt": "spray+12 unsafe (back0 spray11)"},
            {"t": 17500, "e": "note", "g": TREE, "k": "mimiron.flee", "txt": "spray+8 ok +22 (back0 spray2)"},
            move(18500, TREE, "reach spell", 0.0, 20.0),
        ]
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "603_7_mimiron_1789700010.ndjson"
            path.write_text("\n".join(json.dumps(rec) for rec in records) + "\n", encoding="utf-8")
            trace = Trace(path)
            rows = {row["label"]: row for row in mm.firebot_rows(trace)}
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                mm.show_firebots(trace)
        p4 = rows["P4"]
        self.assertEqual((p4["stuck"], p4["stuck_spray_hits"], p4["stuck_spray_deaths"]), (2, 1, 1))
        self.assertEqual(p4["ladder"], {"8": 1})
        self.assertEqual(p4["walkbacks"], 1)
        self.assertIn("spray escapes refused on every rung 2; Water Spray hits after one 1, 1 dead; ladder legs +8 1",
                      out.getvalue())

    def test_a_spray_cut_a_hit_mid_cast_and_an_escape_locked_behind_a_flames_leg(self):
        records = []
        for rec in firebot_pull():
            if rec.get("e") == "snap" and 17000 <= rec["t"] < 18000:
                rec = {**rec, "u": [[*row[:10], 686, *row[11:]] if row[0] == AGONY else row for row in rec["u"]]}
            records.append(rec)
        records += [
            {"t": 15000, "e": "note", "g": TREE, "k": "mimiron.castcut", "txt": "982 spray"},
            {"t": 15250, "e": "note", "g": TREE, "k": "mimiron.castcut", "txt": "982 spray"},
            {"t": 15500, "e": "note", "g": TREE, "k": "mimiron.castcut", "txt": "982"},
            {"t": 18000, "e": "dmg", "s": KEPT_A, "d": AGONY, "sp": mm.SPELL_WATER_SPRAY, "a": 15000},
            move(16000, BULWARK, mm.FLAMES_DODGE, -6.0, 0.0),
            {"t": 16500, "e": "note", "g": BULWARK, "k": "mimiron.flee", "txt": "spray locked (move1)"},
            {"t": 16500, "e": "note", "g": BULWARK, "k": "mimiron.flee", "txt": "spray+8 locked (move1)"},
            {"t": 16750, "e": "note", "g": BULWARK, "k": "mimiron.flee", "txt": "spray locked (move1)"},
            {"t": 17200, "e": "dmg", "s": KEPT_A, "d": BULWARK, "sp": mm.SPELL_WATER_SPRAY, "a": 21000},
            {"t": 17200, "e": "death", "g": BULWARK, "killer": KEPT_A, "blow": [KEPT_A, 21000], "x": -6.0, "y": 0.0},
            {"t": 17800, "e": "note", "g": TREE, "k": "mimiron.flee", "txt": "spray locked (move1)"},
        ]
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "603_7_mimiron_1789700011.ndjson"
            path.write_text("\n".join(json.dumps(rec) for rec in records) + "\n", encoding="utf-8")
            trace = Trace(path)
            rows = {row["label"]: row for row in mm.firebot_rows(trace)}
            fire = mm.fire_rows(trace)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                mm.show_firebots(trace)
        p4 = rows["P4"]
        self.assertEqual(p4["spray_cuts"], 1)
        self.assertEqual((p4["cast_spray_hits"], p4["cast_spray_deaths"]), (1, 0))
        self.assertEqual((p4["flames_locks"], p4["locked_spray_hits"], p4["locked_spray_deaths"]), (1, 1, 1))
        self.assertEqual(sum(fire["P4"]["cuts"].values()), 1)
        self.assertIn("casts cut for a spray lane 1; Water Spray hits mid-cast 1, 0 dead; spray escapes locked"
                      " behind a flames leg 1, hits after one 1, 1 dead", out.getvalue())

    def test_the_view_prints_each_phase(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_firebots(self.trace)
        self.assertIn("P4", out.getvalue())
        self.assertIn("fire bots open 1", out.getvalue())
        self.assertIn("walk-backs after a spray step 0; Water Spray hits after one 0, 0 dead", out.getvalue())
        self.assertIn("in barrage windows (4 s): Water Spray 1 hits, 1 dead, 1 with no spray note", out.getvalue())


AIM = 4294970600


def burst_target_pull() -> list[dict]:
    records = []
    for rec in mimiron_pull():
        if rec.get("e") == "cast" and rec.get("sp") == mm.SPELL_RAPID_BURST:
            rec = {**rec, "tgt": AIM}
        elif rec.get("e") == "snap" and 20000 <= rec["t"] < 31000:
            rec = {**rec, "u": rec["u"] + [[AIM, 22.5, 0.5, 364.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0]]}
        records.append(rec)
    records.append({"t": 20000, "e": "unit", "g": AIM, "en": 34211, "n": "Burst Target"})
    return records


class BurstTargetPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_8_mimiron_1789700006.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in burst_target_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_the_raid_member_the_target_was_parked_on_carries_the_burst(self):
        rows = mm.burst_rows(self.trace)
        self.assertEqual(len(rows), 1)
        self.assertEqual((rows[0]["carrier"], rows[0]["carrier_ticks"]), (AGONY, 3))
        self.assertEqual(rows[0]["cone"], [(SHADOW, 1, False)])


def melee_burst_pull() -> list[dict]:
    records = []
    for rec in mimiron_pull():
        if rec.get("e") == "cast" and rec.get("sp") == mm.SPELL_RAPID_BURST:
            rec = {**rec, "tgt": SHADOW}
        records.append(rec)
    records += [
        {"t": 8000, "e": "note", "g": SHADOW, "k": "mimiron.slot", "txt": "p2melee 0/2 3,0,364"},
        {"t": 8000, "e": "note", "g": BULWARK, "k": "mimiron.slot", "txt": "p2melee 1/2 -3,0,364"},
        {"t": 21000, "e": "dmg", "s": VX, "d": BULWARK, "sp": 64531, "a": 2200},
    ]
    return records


class MeleeBurstPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_9_mimiron_1789700007.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in melee_burst_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_a_melee_burst_counts_the_melee_it_hit_and_their_clumps(self):
        rows = mm.melee_burst_rows(self.trace, mm.burst_rows(self.trace))
        self.assertEqual(rows, [{"t": 20000, "alive": 2, "hit": 2, "clumps": {"a", "b"}}])

    def test_the_clump_is_the_first_half_of_the_melee_or_the_rest(self):
        self.assertEqual([mm.clump_of(index, 5) for index in range(5)], ["a", "a", "a", "b", "b"])

    def test_the_burst_view_reports_melee_carried_casts(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_burst(self.trace)
        self.assertIn("melee-carried 1 casts: melee and tanks hit a median 2 of 2 (100%), both p2melee clumps in 1",
                      out.getvalue())

    def test_a_carrier_on_the_wedge_half_counts_the_ranged_ticks_its_burst_put_on_them(self):
        self.assertEqual(mm.wedge_half_bursts(self.trace, mm.burst_rows(self.trace)),
                         {"judged": 1, "half": 1, "ranged_ticks": 3})
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_burst(self.trace)
        self.assertIn("melee-carried casts from the wedge's half of VX-001 1 of 1: ranged and healer ticks 3",
                      out.getvalue())

    def test_the_wedge_half_is_the_side_of_vx001_facing_the_slots(self):
        boss = [VX, 0.0, 0.0]
        self.assertTrue(mm.on_wedge_half((3.0, 0.0), boss, 0.0))
        self.assertFalse(mm.on_wedge_half((-3.0, 0.0), boss, 0.0))


def mana_pull() -> list[dict]:
    return mimiron_pull() + [
        {"t": 9000, "e": "cast", "s": TREE, "sp": mm.SPELL_HYMN_OF_HOPE, "tgt": 0, "ct": 0},
        {"t": 9500, "e": "cast", "s": TREE, "sp": mm.SPELL_SHADOWFIEND, "tgt": VX, "ct": 0},
    ]


class ManaPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_9_mimiron_1789700017.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in mana_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_each_healer_reads_its_mana_at_the_phase_opens_and_its_mana_cooldowns(self):
        self.assertEqual(mm.mana_rows(self.trace), [
            {"guid": TREE, "mana": {"P2": 80.0, "P3": None, "P4": None},
             "hymn": [(9000, "P2")], "fiend": [(9500, "P2")]}])

    def test_the_mana_view_names_the_phase_of_each_cast(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_mana(self.trace)
        self.assertIn("Hymn of Hope 0:09.000 P2; Shadowfiend 0:09.500 P2", out.getvalue())


ROCKET = 4294970200


def rocket_pull() -> list[dict]:
    refusals = "(back0 mine0 cone0 fire7 bomb0 rocket4 burst0 shock0 spray0 move0 hold0 bombbot0)"
    return mimiron_pull() + [
        {"t": 20000, "e": "note", "g": TREE, "k": "mimiron.flee", "txt": "rocket ok +0 " + refusals},
        {"t": 31000, "e": "note", "g": TREE, "k": "mimiron.flee", "txt": "rocket none " + refusals},
        {"t": 31000, "e": "note", "g": TREE, "k": "mimiron.flee", "txt": "rocket fire unsafe " + refusals},
        {"t": 31100, "e": "note", "g": AGONY, "k": "mimiron.flee", "txt": "shock ok +22 " + refusals},
        move(31500, TREE, mm.FORMATION, 2.0, 20.0),
        {"t": 33000, "e": "unit", "g": ROCKET, "en": 34047, "n": "Rocket Strike"},
        {"t": 33000, "e": "death", "g": TREE, "killer": ROCKET, "x": 2.0, "y": 20.0,
         "rewind": [[32000, VX, mm.SPELL_HEAT_WAVE, 2000], [33000, ROCKET, mm.SPELL_ROCKET_STRIKE_DAMAGE, 5000000]]},
    ]


class RocketPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_9_mimiron_1789700018.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in rocket_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_rocket_dodge_outcomes_count_per_phase_and_skip_other_flees(self):
        self.assertEqual(mm.rocket_rows(self.trace)["outcomes"],
                         [("P2", {"rocket ok": 1, "rocket none": 1, "rocket fire unsafe": 1})])

    def test_a_rocket_death_names_the_last_dodge_and_leg_inside_the_fuse(self):
        self.assertEqual(mm.rocket_rows(self.trace)["deaths"],
                         [{"guid": TREE, "t": 33000, "phase": "P2", "dodge": (31000, "rocket fire unsafe"),
                           "mover": mm.FORMATION}])

    def test_the_rocket_view_prints_the_death_line(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_rockets(self.trace)
        self.assertIn("last dodge 0:31.000 rocket fire unsafe; last leg mimiron arc spread action", out.getvalue())


CHASER = 4294970700
SPENT = 4294970701


def bombbot_snap(when: int) -> dict:
    rows = []
    for guid, (x, y) in HOME.items():
        alive = 0.0 if guid == TREE and when >= 6000 else 100.0
        rows.append([guid, x, y, 364.0, 0.0, alive, 80.0, 0, 0, 0, 0, 0, 0, 0.0])
    if when < 6000:
        rows.append([CHASER, 22.0 - (6000 - when) / 1000.0, 0.0, 364.0, 0.0, 80.0, 0.0, AGONY, 1, 0, 0, 0, 0, 0.0])
    if when < 3000:
        rows.append([SPENT, -10.0, 0.0, 364.0, 0.0, 100.0 - when / 100.0, 0.0, BULWARK, 1, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def bombbot_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 13, "ts": 1789700000000, "map": 603, "inst": 9, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": CHASER, "en": mm.NPC_BOMB_BOT, "n": "Bomb Bot"},
        {"t": 1, "e": "unit", "g": SPENT, "en": mm.NPC_BOMB_BOT, "n": "Bomb Bot"},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "3"},

        move(2000, SHADOW, mm.BOMB_BOT_STEP, 3.0, 9.0),
        {**move(2100, SHADOW, mm.BOMB_BOT_STEP, 3.0, 10.0), "ok": 0},
        move(2500, TREE, mm.FLAMES_DODGE, 0.0, 30.0),
        {"t": 2000, "e": "note", "g": SHADOW, "k": "mimiron.flee",
         "txt": "bombbot ok +0 (back0 mine0 cone0 fire0 bomb0 rocket0 burst0 shock0 spray0 move0 hold0 bombbot0)"},
        {"t": 2400, "e": "note", "g": TREE, "k": "mimiron.flee",
         "txt": "flames+3 ok +22 (back0 mine0 cone0 fire1 bomb0 rocket0 burst0 shock0 spray0 move0 hold0 bombbot2)"},
        {"t": 5800, "e": "note", "g": BULWARK, "k": "mimiron.flee",
         "txt": "bombbot kite none (back0 mine0 cone0 fire0 bomb0 rocket0 burst0 shock0 spray0 move0 hold0 bombbot0)"},

        {"t": 6000, "e": "dmg", "s": CHASER, "d": AGONY, "sp": mm.SPELL_BOMB_BOT_BLAST, "a": 15000},
        {"t": 6000, "e": "dmg", "s": CHASER, "d": TREE, "sp": mm.SPELL_BOMB_BOT_BLAST, "a": 24000},
        {"t": 6000, "e": "death", "g": TREE, "killer": CHASER, "blow": [CHASER, 24000], "x": 0.0, "y": 22.0},
        {"t": 8000, "e": "end", "out": "wipe"},
    ]
    records += [bombbot_snap(when) for when in range(0, 8000, 250)]
    return records


class BombBotPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_9_mimiron_1789700007.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in bombbot_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)
        cls.rows = mm.bombbot_rows(cls.trace)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_each_bomb_lives_until_it_was_last_seen(self):
        lives = self.rows["lives"]
        self.assertEqual((lives[CHASER]["first"], lives[CHASER]["last"]), (0, 5750))
        self.assertEqual((lives[SPENT]["last"], lives[SPENT].get("victims")), (2750, None))

    def test_the_bombs_target_is_chased_and_the_rest_collateral(self):
        victims = self.rows["victims"]
        self.assertEqual((victims["chased"], victims["chased dead"]), (1, 0))
        self.assertEqual((victims["collateral"], victims["collateral dead"]), (1, 1))
        self.assertEqual(self.rows["lives"][CHASER]["chased"], AGONY)

    def test_only_accepted_step_outs_count_with_their_length(self):
        self.assertEqual(self.rows["legs"], [9.0])
        self.assertEqual(self.rows["steps"], {"bystander": 1})

    def test_step_and_kite_outcomes_and_the_other_dodges_blast_refusals(self):
        self.assertEqual(self.rows["outcomes"], {"step ok": 1, "kite none": 1})
        self.assertEqual(self.rows["screened"], 2)

    def test_the_view_prints_victims_and_legs(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_bombbots(self.trace)
        self.assertIn("collateral 1 (1 dead)", out.getvalue())
        self.assertIn("median 9.0 yd", out.getvalue())

    def test_no_bomb_tank_without_a_p3bomb_slot(self):
        self.assertEqual((self.rows["tanks"], self.rows["taunts"], self.rows["spacing"]), (set(), {}, []))


TANK_ACU = 4294970800
TANKED_BOMB = 4294970801
GUARD = 5006

BOMB_TANK_ROSTER = ROSTER + [{"g": GUARD, "n": "Guard", "r": "tank", "c": "druid", "h": 0}]


def bombtank_snap(when: int) -> dict:
    rows = [[TANK_ACU, 0.0, 0.0, 379.0, 0.0, 90.0, 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0]]
    for guid, (x, y) in {**HOME, GUARD: (12.0, 0.0)}.items():
        rows.append([guid, x, y, 364.0, 0.0, 100.0, 80.0, 0, 0, 0, 0, 0, 0, 0.0])
    if 1000 <= when <= 2500:
        chase = AGONY if when < 1500 else GUARD
        rows.append([TANKED_BOMB, max(0.0, (when - 1500) / 1000.0 * 6.0), 0.0, 364.0, 0.0, 100.0, 0.0, chase, 1,
                     0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def bombtank_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 13, "ts": 1789700000000, "map": 603, "inst": 9, "diff": 1, "boss": "mimiron",
         "roster": BOMB_TANK_ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": TANK_ACU, "en": mm.NPC_AERIAL_COMMAND_UNIT, "n": "Aerial Command Unit"},
        {"t": 1, "e": "unit", "g": TANKED_BOMB, "en": mm.NPC_BOMB_BOT, "n": "Bomb Bot"},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "3"},
        {"t": 0, "e": "note", "g": GUARD, "k": "mimiron.slot", "txt": "p3bomb 12,0,364"},
        {"t": 0, "e": "note", "g": BULWARK, "k": "mimiron.slot", "txt": "p3tank 0,0,364"},
        {"t": 300, "e": "act", "g": GUARD, "a": mm.BOMB_TANK_HOLD, "rel": 99.0, "vd": "OK"},
        {"t": 400, "e": "act", "g": GUARD, "a": mm.BOMB_TANK_HOLD, "rel": 99.0, "vd": "USELESS"},
        {"t": 0, "e": "aura", "d": GUARD, "s": GUARD, "sp": 9634, "r": 1, "st": 1, "dur": -1},
        {"t": 900, "e": "act", "g": GUARD, "a": mm.BOMB_TANK_TAUNT, "rel": 65.0, "vd": "FAILED"},
        {"t": 1000, "e": "aura", "d": GUARD, "s": GUARD, "sp": 9634, "r": 0, "st": 1, "dur": -1},
        {"t": 1200, "e": "act", "g": GUARD, "a": mm.BOMB_TANK_TAUNT, "rel": 65.0, "vd": "OK"},
        {"t": 1200, "e": "cast", "s": GUARD, "sp": 6795, "tgt": TANKED_BOMB, "ct": 0},
        {"t": 1700, "e": "cast", "s": BULWARK, "sp": 355, "tgt": TANKED_BOMB, "ct": 0},
        {"t": 2600, "e": "dmg", "s": TANKED_BOMB, "d": GUARD, "sp": mm.SPELL_BOMB_BOT_BLAST, "a": 22000},
        {"t": 6000, "e": "end", "out": "wipe"},
    ]
    records += [bombtank_snap(when) for when in range(0, 6000, 250)]
    return records


class BombTankPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_9_mimiron_1789700008.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in bombtank_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)
        cls.rows = mm.bombbot_rows(cls.trace)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_the_bomb_tank_is_whoever_held_a_p3bomb_slot(self):
        self.assertEqual(self.rows["tanks"], {GUARD})

    def test_only_the_first_taunt_on_a_bomb_counts_timed_from_first_seen(self):
        self.assertEqual(self.rows["taunts"], {TANKED_BOMB: {"by": GUARD, "spell": "growl", "after": 200}})

    def test_a_blast_on_the_bomb_tank_measures_its_spawn_to_him(self):
        self.assertEqual(self.rows["lives"][TANKED_BOMB]["chased"], GUARD)
        self.assertEqual(self.rows["gaps"], [12.0])

    def test_spacing_reads_the_acu_ground_point_and_only_ok_holds_count(self):
        self.assertEqual(set(self.rows["spacing"]), {12.0})
        self.assertEqual(self.rows["holds"], 1)

    def test_the_view_prints_the_taunts_and_the_bomb_tank(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_bombbots(self.trace)
        self.assertIn("taunted 1 of 1 (1 by the bomb tank, median 200 ms after first seen); blew up on the bomb"
                      " tank 1 of 1", out.getvalue())
        self.assertIn("within 2 yd of 12 100% of phase 3", out.getvalue())
        self.assertIn("bomb tank taunt action: FAILED 1, OK 1; Guard in a bear form 83% of phase 3", out.getvalue())

    def test_bear_form_share_counts_the_form_from_its_apply_to_the_phase_end(self):
        self.assertEqual(self.rows["verdicts"], {"FAILED": 1, "OK": 1})
        self.assertAlmostEqual(self.rows["bear"][GUARD], 5000 / 6000)

    def test_a_first_record_that_removes_the_form_counts_it_up_before(self):
        self.assertAlmostEqual(mm.bear_form_share(self.trace, GUARD, (-1000, 6000)), 6000 / 7000)

    def test_a_tank_with_no_bear_form_record_has_no_share(self):
        self.assertIsNone(mm.bear_form_share(self.trace, BULWARK, (0, 6000)))


LOOSE_BOMB = 4294970802
SIREN_A = 4294970803
SIREN_B = 4294970804


def siren_snap(when: int) -> dict:
    record = bombtank_snap(when)
    if 3000 <= when <= 3500:
        record["u"].append([LOOSE_BOMB, 20.0, 0.0, 364.0, 0.0, 100.0, 0.0, AGONY, 1, 0, 0, 0, 0, 0.0])
    return record


def siren_pull() -> list[dict]:
    def siren(when: int, source: int, removed: int) -> dict:
        return {"t": when, "e": "aura", "d": GUARD, "s": source, "sp": mm.SPELL_DEAFENING_SIREN, "r": removed}

    records = [rec for rec in bombtank_pull() if rec.get("e") != "snap"]
    records += [
        {"t": 1, "e": "unit", "g": LOOSE_BOMB, "en": mm.NPC_BOMB_BOT, "n": "Bomb Bot"},
        siren(800, SIREN_A, 0), siren(950, SIREN_B, 0), siren(1000, SIREN_A, 1), siren(1100, SIREN_B, 1),
        siren(3000, SIREN_A, 0), siren(3500, SIREN_A, 1),
        {"t": 3100, "e": "act", "g": GUARD, "a": mm.BOMB_TANK_TAUNT, "rel": 65.0, "vd": "FAILED"},
        {"t": 4000, "e": "act", "g": GUARD, "a": mm.BOMB_TANK_TAUNT, "rel": 65.0, "vd": "FAILED"},
        {"t": 3600, "e": "dmg", "s": LOOSE_BOMB, "d": AGONY, "sp": mm.SPELL_BOMB_BOT_BLAST, "a": 25000},
        {"t": 3600, "e": "dmg", "s": LOOSE_BOMB, "d": SHADOW, "sp": mm.SPELL_BOMB_BOT_BLAST, "a": 9000},
        {"t": 3600, "e": "death", "g": AGONY, "killer": LOOSE_BOMB, "blow": [LOOSE_BOMB, 25000]},
    ]
    records.sort(key=lambda rec: (rec.get("e") != "hdr", rec.get("t", 0)))
    return records + [siren_snap(when) for when in range(0, 6000, 250)]


class SirenPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_9_mimiron_1789700009.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in siren_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)
        cls.rows = mm.bombbot_rows(cls.trace)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_overlapping_sirens_hold_the_silence_until_the_last_lifts(self):
        changes = mm.aura_changes(self.trace, GUARD, (mm.SPELL_DEAFENING_SIREN,))
        self.assertEqual(mm.aura_spans(changes, 0, 6000), [(800, 1100), (3000, 3500)])
        self.assertTrue(mm.aura_on(changes, 1050))
        self.assertFalse(mm.aura_on(changes, 1100))

    def test_the_share_of_phase_3_the_bomb_tank_spent_silenced(self):
        self.assertAlmostEqual(self.rows["silenced"][GUARD], 800 / 6000)

    def test_only_a_taunt_failed_under_the_siren_is_refused(self):
        self.assertEqual((self.rows["failed"], self.rows["refused"]), (3, 2))

    def test_a_bomb_left_untaunted_after_a_refused_taunt_and_what_it_hit(self):
        self.assertEqual((self.rows["left"], self.rows["left_hit"], self.rows["left_dead"]), (1, 2, 1))

    def test_the_view_prints_the_siren(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_bombbots(self.trace)
        self.assertIn("under Deafening Siren: silenced Guard 13% of phase 3; taunts failed under it 2 of 3 failed;"
                      " bombs left untaunted after one 1, 2 hit besides a tank, 1 dead", out.getvalue())


ACU = 4294970700
ACU_MKII = 4294970701
WARD = 5005

ACU_ROSTER = ROSTER + [{"g": WARD, "n": "Ward", "r": "tank", "c": "druid", "h": 0}]


def acutank_snap(when: int) -> dict:
    on_ward = when >= 5000
    rows = [[VX, 0.0, 0.0, 364.0, 0.0, 60.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0],
            [ACU_MKII, 0.0, 0.0, 364.0, 0.0, 60.0, 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0],
            [ACU, 0.0, 0.0, 364.0, 0.0, 60.0, 0.0, WARD if on_ward else AGONY, 0, 0, 0, 0, 0, 0.0]]
    for guid, (x, y) in HOME.items():
        rows.append([guid, x, y, 364.0, 0.0, 100.0, 80.0, ACU_MKII if guid == BULWARK else VX, 0, 0, 0, 0, 0, 0.0])
    rows.append([WARD, 4.0, 0.0, 364.0, 0.0, 100.0, 80.0, ACU if on_ward else VX, 0, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def acutank_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 9, "diff": 1, "boss": "mimiron",
         "roster": ACU_ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": VX, "en": mm.NPC_VX001, "n": "VX-001", "b": 1},
        {"t": 1, "e": "unit", "g": ACU_MKII, "en": mm.NPC_LEVIATHAN_MKII, "n": "Leviathan Mk II", "b": 1},
        {"t": 1, "e": "unit", "g": ACU, "en": mm.NPC_AERIAL_COMMAND_UNIT, "n": "Aerial Command Unit", "b": 1},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "5"},
        {"t": 500, "e": "note", "g": BULWARK, "k": "mimiron.slot", "txt": "p4tank 2745,2571,364"},
        {"t": 1000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "4"},
        {"t": 2000, "e": "dmg", "s": ACU, "d": AGONY, "sp": mm.SPELL_PLASMA_BALL_P4, "a": 9000},
        {"t": 4000, "e": "death", "g": AGONY, "killer": ACU, "blow": [ACU, 9000], "x": 22.0, "y": 0.0},
        {"t": 6000, "e": "dmg", "s": ACU, "d": WARD, "sp": mm.SPELL_PLASMA_BALL_P4, "a": 10000},
        {"t": 8000, "e": "dmg", "s": ACU, "d": WARD, "sp": mm.SPELL_PLASMA_BALL_P4, "a": 10000},
        {"t": 11000, "e": "end", "out": "wipe"},
    ]
    records += [acutank_snap(when) for when in range(0, 11000, 250)]
    return records


class AcuTankPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_9_mimiron_1789700009.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in acutank_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)
        cls.rows = mm.acutank_rows(cls.trace)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_one_row_per_phase_4_span(self):
        self.assertEqual([(row["label"], row["span"]) for row in self.rows], [("P4", (1000, 11000))])

    def test_the_acu_target_splits_by_off_tank_and_role(self):
        self.assertEqual(dict(self.rows[0]["targeted"]), {"ranged": 16, "off-tank": 24})

    def test_the_off_tank_is_every_tank_but_the_p4tank_holder(self):
        self.assertEqual(dict(self.rows[0]["aim"]), {"VX-001": 16, "ACU": 24})

    def test_plasma_balls_and_deaths_by_victim(self):
        row = self.rows[0]
        self.assertEqual(dict(row["balls"]), {"ranged": 1, "off-tank": 2})
        self.assertEqual(dict(row["damage"]), {"ranged": 9000, "off-tank": 20000})
        self.assertEqual(dict(row["dead"]), {"ranged": 1})

    def test_the_view_prints_shares(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_acutank(self.trace)
        self.assertIn("ACU target: off-tank 60%, ranged 40%", out.getvalue())
        self.assertIn("off-tank 2 for 20k", out.getvalue())


PACE_MKII = 4294970750
PACE_VX = 4294970751
PACE_ACU = 4294970752


def pace_hp(when: int, per_second: float) -> float:
    return 0.5 if when < 2000 else 50.0 - per_second * (when - 2000) / 1000.0


def pace_snap(when: int, acu_rate: float = 0.25, grounded_from: int | None = None) -> dict:
    acu_z = 364.0 if grounded_from is not None and when >= grounded_from else 379.0
    rows = [[PACE_MKII, 0.0, 0.0, 364.0, 0.0, pace_hp(when, 0.5), 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0],
            [PACE_VX, 0.0, 0.0, 364.0, 0.0, pace_hp(when, 0.5), 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0],
            [PACE_ACU, 0.0, 0.0, acu_z, 0.0, pace_hp(when, acu_rate), 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0]]
    shadow_aim = PACE_MKII if when < 32000 else PACE_ACU
    aims = {AGONY: (PACE_ACU, when), TREE: (0, 0), SHADOW: (shadow_aim, 2 * when), BULWARK: (PACE_MKII, 0)}
    for guid, (x, y) in HOME.items():
        aim, dealt = aims[guid]
        rows.append([guid, x, y, 364.0, 0.0, 100.0, 80.0, aim, 0, 0, 0, dealt, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def pace_pull(acu_rate: float = 0.25, core_at: int | None = None) -> list[dict]:
    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 12, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": PACE_MKII, "en": mm.NPC_LEVIATHAN_MKII, "n": "Leviathan Mk II", "b": 1},
        {"t": 1, "e": "unit", "g": PACE_VX, "en": mm.NPC_VX001, "n": "VX-001", "b": 1},
        {"t": 1, "e": "unit", "g": PACE_ACU, "en": mm.NPC_AERIAL_COMMAND_UNIT, "n": "Aerial Command Unit", "b": 1,
         "mhp": 1000000},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "5"},
        {"t": 1000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "4"},
        {"t": 1000, "e": "cast", "s": PACE_ACU, "sp": mm.SPELL_SELF_REPAIR, "tgt": 0, "ct": 0, "tr": 1},
        {"t": 62000, "e": "cast", "s": PACE_MKII, "sp": mm.SPELL_SELF_REPAIR, "tgt": 0, "ct": 15000},
        {"t": 66000, "e": "cast", "s": PACE_VX, "sp": mm.SPELL_SELF_REPAIR, "tgt": 0, "ct": 15000},
        {"t": 79000, "e": "cast", "s": PACE_ACU, "sp": mm.SPELL_SELF_REPAIR, "tgt": 0, "ct": 15000},
        {"t": 95000, "e": "cast", "s": PACE_MKII, "sp": mm.SPELL_SELF_REPAIR, "tgt": 0, "ct": 15000},
        {"t": 96000, "e": "end", "out": "wipe"},
    ]
    grounded_from = None
    if core_at is not None:
        records.append({"t": core_at, "e": "cast", "s": AGONY, "sp": mm.SPELL_MAGNETIC_CORE_USE})
        grounded_from = core_at + 2000
    records += [pace_snap(when, acu_rate, grounded_from) for when in range(0, 63000, 250)]
    return records


class PacePull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_12_mimiron_1789700012.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in pace_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)
        cls.rows = mm.p4pace_rows(cls.trace)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_the_span_runs_from_the_repaired_parts_to_the_first_self_repair_after(self):
        self.assertEqual((self.rows["begin"], self.rows["end"]), (2000, 62000))

    def test_self_repair_lists_each_part_within_30_s_of_the_first(self):
        self.assertEqual(self.rows["repairs"], [(62000, "MK II"), (66000, "VX-001"), (79000, "ACU")])

    def test_a_window_past_the_first_cast_or_short_a_part(self):
        self.assertEqual(mm.repair_window(self.rows["repairs"]),
                         "MK II 1:02.000, VX-001 +4.0 s, ACU +17.0 s; the last 2.0 s past the first's cast")
        self.assertEqual(mm.repair_window([(62000, "MK II"), (66000, "VX-001")]),
                         "MK II 1:02.000, VX-001 +4.0 s; the rest never followed")
        self.assertEqual(mm.repair_window([(62000, "MK II"), (64000, "VX-001"), (66500, "ACU")]),
                         "MK II 1:02.000, VX-001 +2.0 s, ACU +4.5 s; all three inside the first's cast")
        self.assertEqual(mm.repair_window([]), "none before the end")

    def test_a_mark_every_30_s_and_the_last_snapshot(self):
        self.assertEqual([when for when, _, _, _ in self.rows["marks"]], [2000, 32000, 62000])
        self.assertEqual(self.rows["marks"][-1][1], {"MK II": 20.0, "VX-001": 20.0, "ACU": 35.0})

    def test_loss_rates_and_the_acu_in_hit_points(self):
        self.assertEqual(self.rows["loss"], {"MK II": 0.5, "VX-001": 0.5, "ACU": 0.25})
        self.assertEqual(self.rows["acu_hps"], 2500.0)

    def test_the_acu_height_over_the_chassis(self):
        self.assertEqual(self.rows["height"], 15.0)

    def test_aim_and_damage_split_by_role_and_target(self):
        self.assertEqual(dict(self.rows["aimed"]["ranged"]), {"ACU": 60000})
        self.assertEqual(dict(self.rows["aimed"]["melee"]), {"pair": 30000, "ACU": 30000})
        self.assertEqual(dict(self.rows["dealt"]["melee"]), {"pair": 60000, "ACU": 60000})

    def test_no_core_and_no_aim_at_an_acu_under_the_pair(self):
        self.assertEqual((self.rows["cores"], self.rows["landed"], dict(self.rows["lagging"])), ([], None, {}))

    def test_the_view_prints_rates_and_aim(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_p4pace(self.trace)
        self.assertIn("the ACU 15.0 yd above the chassis", out.getvalue())
        self.assertIn("lost per second: MK II 0.50%, VX-001 0.50%, ACU 0.25% (2.5k)", out.getvalue())
        self.assertIn("aimed at the ACU: ranged 100% (1.0k/s), melee 50% (2.0k/s)", out.getvalue())
        self.assertIn("aimed at the ACU 2 or more points under both others: nobody", out.getvalue())
        self.assertNotIn("Magnetic Core:", out.getvalue())


class CorePacePull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_12_mimiron_1789700012.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in pace_pull(0.75, 38000)) + "\n", encoding="utf-8")
        cls.trace = Trace(path)
        cls.rows = mm.p4pace_rows(cls.trace)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_a_phase_4_core_and_the_first_snapshot_with_the_acu_on_the_chassis(self):
        self.assertEqual((self.rows["cores"], self.rows["landed"]), ([38000], 40000))

    def test_aim_at_the_acu_counts_once_it_reads_a_band_under_both_others(self):
        self.assertEqual(dict(self.rows["lagging"]), {"ranged": 52000, "melee": 30000})

    def test_the_view_prints_the_core_and_the_aim_behind(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_p4pace(self.trace)
        self.assertIn("aimed at the ACU 2 or more points under both others: ranged 87%, melee 50%", out.getvalue())
        self.assertIn("Magnetic Core: 0:38.000, the ACU on the chassis from 0:40.000", out.getvalue())


PULSE_MKII = 4294970800


FAR_ESCAPE = (0.0, -20.0)


def pulse_spot(guid: int, when: int, escape: tuple[float, float]) -> tuple[float, float]:
    if guid == SHADOW and when >= 2500:
        return escape
    return HOME[guid]


def pulse_snap(when: int, escape: tuple[float, float]) -> dict:
    rows = [[VX, 0.0, 0.0, 364.0, 0.0, 60.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0],
            [PULSE_MKII, 0.0, 0.0, 364.0, 0.0, 60.0, 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0]]
    for guid in HOME:
        x, y = pulse_spot(guid, when, escape)
        dead = (guid == SHADOW and when >= 5760) or (guid == AGONY and when >= 9000)
        rows.append([guid, x, y, 364.0, 0.0, 0.0 if dead else 100.0, 80.0, VX, 0, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def pulse_trace(folder: str, escape: tuple[float, float]) -> Trace:
    path = pathlib.Path(folder) / "603_9_mimiron_1789700010.ndjson"
    path.write_text("\n".join(json.dumps(rec) for rec in pulse_pull(escape)) + "\n", encoding="utf-8")
    return Trace(path)


def pulse_pull(escape: tuple[float, float]) -> list[dict]:
    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 9, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": VX, "en": mm.NPC_VX001, "n": "VX-001", "b": 1},
        {"t": 1, "e": "unit", "g": PULSE_MKII, "en": mm.NPC_LEVIATHAN_MKII, "n": "Leviathan Mk II", "b": 1},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "5"},
        {"t": 1000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "4"},
        {"t": 2000, "e": "cast", "s": PULSE_MKII, "sp": mm.SPELL_SHOCK_BLAST, "tgt": 0, "ct": 4000},
        move(2100, SHADOW, mm.SHOCK_ESCAPE, *escape),
        {**move(2200, AGONY, mm.SHOCK_ESCAPE, 22.0, 4.0), "ok": 0},
        {"t": 4000, "e": "dmg", "s": VX, "d": SHADOW, "sp": 64536, "a": 8000},
        {"t": 4500, "e": "heal", "s": TREE, "d": SHADOW, "sp": 48441, "a": 3000, "oh": 500},
        {"t": 5750, "e": "dmg", "s": VX, "d": SHADOW, "sp": 64537, "a": 8000},
        {"t": 5750, "e": "dmg", "s": VX, "d": TREE, "sp": 64537, "a": 8000},
        {"t": 5760, "e": "death", "g": SHADOW, "killer": VX, "blow": [VX, 8000], "x": escape[0], "y": escape[1]},
        {"t": 8990, "e": "dmg", "s": VX, "d": AGONY, "sp": 64536, "a": 9000},
        {"t": 9000, "e": "death", "g": AGONY, "killer": VX, "blow": [VX, 9000], "x": 22.0, "y": 0.0},
        {"t": 11000, "e": "end", "out": "wipe"},
    ]
    records += [pulse_snap(when, escape) for when in range(0, 11000, 250)]
    return records


class PulsePull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        cls.trace = pulse_trace(cls.folder.name, FAR_ESCAPE)
        cls.rows = mm.pulse_rows(cls.trace)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_hits_close_together_are_one_pulse_and_healers_hit_count_per_pulse(self):
        self.assertEqual((self.rows[0]["pulses"], dict(self.rows[0]["healer_hits"])), (3, {1: 1}))

    def test_an_accepted_melee_escape_reads_the_healers_in_reach_after_it(self):
        row = self.rows[0]
        self.assertEqual((row["casts"], row["escaped"], row["with_mana"], row["in_reach"], row["unreached"]),
                         (1, 1, 1, 0, 1))

    def test_a_pulse_death_splits_by_a_recent_escape_of_its_own(self):
        self.assertEqual(dict(self.rows[0]["deaths"]), {("melee", True): 1, ("ranged", False): 1})

    def test_the_view_prints_escapes_and_deaths(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_pulse(self.trace)
        self.assertIn("melee escapes 1: healers with mana 1.00, in heal reach 0.00, none in reach 1", out.getvalue())
        self.assertIn("melee 1 after its escape, ranged 1", out.getvalue())

    def test_heal_reach_runs_between_the_bots_edges_not_their_centres(self):
        with tempfile.TemporaryDirectory() as folder:
            row = mm.pulse_rows(pulse_trace(folder, (0.0, -18.5)))[0]
        self.assertEqual((row["in_reach"], row["unreached"]), (1, 0))

    def test_escaped_melee_reads_its_healer_distance_and_pulse_against_healing(self):
        row = self.rows[0]
        self.assertEqual((row["nearest"], row["gap"], row["healer_radius"]), (42.0, 42.0, 22.0))
        self.assertEqual((row["escape_pulse"], row["escape_healed"]), (16000, 2500))
        self.assertEqual((row["pulse_taken"], row["healed"]), (33000, 2500))

    def test_the_view_prints_distances_and_healing(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_pulse(self.trace)
        self.assertIn("healers off VX-001 median 22.0 yd", out.getvalue())
        self.assertIn("Hand Pulse on the raid 33k against 2k healed", out.getvalue())
        self.assertIn("nearest median 42.0 yd, mean 42.0 yd; Hand Pulse on them 16k against 2k healed", out.getvalue())

    def test_one_healer_never_reads_as_two_out(self):
        row = self.rows[0]
        self.assertEqual((row["healers"], row["short"], row["pulse_dead"], row["short_dead"]), (1, None, 2, 0))


SHORT_PRIEST = 5005


def short_pull() -> list[dict]:
    roster = ROSTER + [{"g": SHORT_PRIEST, "n": "Prayer", "r": "heal", "c": "priest", "h": 0}]
    records = [rec for rec in pulse_pull(FAR_ESCAPE) if rec.get("e") not in ("hdr", "snap")]
    records.insert(0, {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 9, "diff": 1,
                       "boss": "mimiron", "roster": roster})
    for when in range(0, 11000, 250):
        frame = pulse_snap(when, FAR_ESCAPE)
        for row in frame["u"]:
            if row[0] == TREE and when >= 5000:
                row[6] = 8.0
        frame["u"].append([SHORT_PRIEST, 0.0, 25.0, 364.0, 0.0, 0.0 if when >= 7000 else 100.0, 40.0, VX,
                           0, 0, 0, 0, 0, 0.0])
        records.append(frame)
    return records


class ShortPull(unittest.TestCase):
    def test_two_healers_out_from_the_second_one_dry_or_dead_and_the_pulse_deaths_after_it(self):
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "603_9_mimiron_1789700012.ndjson"
            path.write_text("\n".join(json.dumps(rec) for rec in short_pull()) + "\n", encoding="utf-8")
            trace = Trace(path)
            row = mm.pulse_rows(trace)[0]
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                mm.show_pulse(trace)
        self.assertEqual((row["healers"], row["short"], row["pulse_dead"], row["short_dead"]), (2, 7000, 2, 1))
        self.assertIn("two of 2 healers out from 0:07.000; Hand Pulse deaths after it 1 of 2", out.getvalue())


FLOOR_HIGH = 803.11


def floor_snap(when: int) -> dict:
    rows = [[VX, 0.0, 0.0, 364.31, 0.0, 70.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0]]
    for guid, (x, y) in HOME.items():
        z = 364.31
        if guid == TREE and 4000 <= when < 12000:
            z = 380.0
        if guid == SHADOW and 20000 <= when < 21000:
            z = 375.0
        rows.append([guid, x, y, z, 0.0, 100.0, 80.0, VX, 0, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def floor_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 9, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": VX, "en": mm.NPC_VX001, "n": "VX-001", "b": 1},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "4"},
        {**move(3000, TREE, mm.BOMB_DODGE, 0.0, 60.0), "z": FLOOR_HIGH},
        {**move(3500, AGONY, mm.FORMATION, 22.0, 4.0), "z": 364.32},
        {**move(19000, SHADOW, mm.SHOCK_ESCAPE, 3.0, 20.0), "z": 364.31},
        {**move(19500, BULWARK, mm.BOMB_DODGE, -3.0, 40.0), "z": FLOOR_HIGH, "ok": 0},
        {"t": 30000, "e": "end", "out": "wipe"},
    ]
    records += [floor_snap(when) for when in range(0, 30000, 250)]
    return records


class FloorPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_9_mimiron_1789700013.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in floor_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)
        cls.rows = mm.floor_rows(cls.trace)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_only_an_accepted_move_off_the_floor_counts(self):
        self.assertEqual(dict(self.rows["off"]), {mm.BOMB_DODGE: 1})

    def test_time_above_the_floor_counts_by_role_and_a_knockback_is_no_stretch(self):
        self.assertEqual(dict(self.rows["above"]), {"heal": 8000, "melee": 1000})
        self.assertEqual([(row["g"], row["t"], row["ms"], row["by"], row["to"]) for row in self.rows["stretches"]],
                         [(TREE, 4000, 8000, mm.BOMB_DODGE, FLOOR_HIGH)])

    def test_the_view_names_the_move_behind_each_stretch(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_floor(self.trace)
        self.assertIn(f"moves sent off the floor: {mm.BOMB_DODGE} 1", out.getvalue())
        self.assertIn("bot-seconds above the floor: heal 8.0, melee 1.0", out.getvalue())
        self.assertIn(f"0:04.000 P4   Tree         heal     8.0 s, up to z 380.0, after {mm.BOMB_DODGE} to z 803.1",
                      out.getvalue())


WEDGE_FLAMES = {4294971001: (-20.0, 0.0), 4294971002: (-20.0, 3.0), 4294971003: (-20.0, -3.0),
                4294971004: (-22.0, 0.0), 4294971005: (40.0, 0.0)}
WEDGE_HOME = {AGONY: (22.0, 0.0), TREE: (22.0, 5.0), SHADOW: (-9.0, 0.0), BULWARK: (-9.0, 1.0)}


def wedge_snap(when: int) -> dict:
    rows = [[VX, 0.0, 0.0, 364.0, 0.0, 70.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0]]
    for guid, (x, y) in WEDGE_FLAMES.items():
        rows.append([guid, x, y, 364.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 0, 0.0])
    for guid, (x, y) in WEDGE_HOME.items():
        dead = (guid == TREE and when >= 30000) or (guid == SHADOW and when >= 40000)
        walking = int(guid == TREE and 24000 <= when < 27000)
        rows.append([guid, x, y, 364.0, 0.0, 0.0 if dead else 100.0, 80.0, VX, walking, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def wedge_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 9, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": VX, "en": mm.NPC_VX001, "n": "VX-001", "b": 1},
        *({"t": 1, "e": "unit", "g": guid, "en": mm.NPC_FLAMES_SPREAD, "n": "Flames (Spread)"}
          for guid in WEDGE_FLAMES),
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "5"},
        {"t": 1000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "2"},
        {"t": 10000, "e": "cast", "s": VX, "sp": mm.SPELL_SPINNING_UP, "tgt": 0, "ct": 4000},
        {"t": 10100, "e": "note", "g": AGONY, "k": "mimiron.wedge", "txt": "reaim 180"},
        *({"t": when, "e": "haz", "sp": 63274, "shape": "sweep", "x": 0.0, "y": 0.0, "z": 364.0, "ttl": 250}
          for when in range(14000, 24000, 250)),
        {"t": 24100, "e": "note", "g": TREE, "k": "mimiron.wedge", "txt": "fire 0 4>0"},
        {"t": 25000, "e": "dmg", "s": 4294971001, "d": AGONY, "sp": mm.SPELL_FLAMES, "a": 3000},
        {"t": 26000, "e": "heal", "s": TREE, "d": AGONY, "sp": 48378, "a": 5000, "oh": 1000},
        {"t": 30000, "e": "death", "g": TREE, "killer": VX, "blow": [VX, 2000], "x": 22.0, "y": 5.0},
        {"t": 40000, "e": "death", "g": SHADOW, "killer": VX, "blow": [VX, 2000], "x": -9.0, "y": 0.0},
        {"t": 50000, "e": "heal", "s": AGONY, "d": AGONY, "sp": 47875, "a": 4000, "oh": 0},
        {"t": 60000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "5"},
        {"t": 61000, "e": "end", "out": "wipe"},
    ]
    records += [wedge_snap(when) for when in range(0, 61000, 250)]
    return records


class WedgePull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_9_mimiron_1789700011.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in wedge_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)
        cls.rows = mm.wedge_rows(cls.trace)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_one_row_per_phase_2_barrage_ending_at_its_last_sweep(self):
        self.assertEqual([(row["t"], row["stop"]) for row in self.rows], [(10000, 23751)])

    def test_the_settle_note_moves_the_wedge_off_the_reaim(self):
        row = self.rows[0]
        self.assertEqual((row["reaim"], row["settle"]["kind"], row["aimed"], row["taken"], row["turn"]),
                         (180, "fire", 180, 0, 180))
        self.assertEqual((row["settle"]["before"], row["settle"]["after"]), (4, 0))

    def test_live_flames_count_inside_the_footprint_only(self):
        row = self.rows[0]
        self.assertEqual((row["fire_left"], row["fire_taken"]), ((4, 4), (0, 0)))

    def test_the_25_s_after_the_beams(self):
        row = self.rows[0]
        self.assertEqual((row["mates"], row["flames"], row["dead"]), (1.0, 3000, 1))

    def test_healers_moving_effective_healing_and_every_death_in_the_25_s_after(self):
        row = self.rows[0]
        self.assertEqual(row["heal_moving"], 0.5)
        self.assertEqual(row["healed"], 4000)
        self.assertEqual(dict(row["raid_dead"]), {"heal": 1, "melee": 1})

    def test_the_view_prints_the_move_and_the_fire_under_both(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_wedge(self.trace)
        self.assertIn("reaim 180; fire 0 at 0:24.100 (4>0 burning in its footprint); turn 180", out.getvalue())
        self.assertIn("live Flames under 180 4 -> 4, under 0 0 -> 0", out.getvalue())
        self.assertIn("healers moving 50%, healed 4k, raid dead 2 (heal 1, melee 1)", out.getvalue())


JUNK_ACU = 4294972000
JUNK_ONE = 4294972001
JUNK_TWO = 4294972002
JUNK_OFF = 5005


def junk_snap(when: int) -> dict:
    rows = [[JUNK_ACU, 0.0, 0.0, 379.0, 0.0, 80.0, 0.0, AGONY, 0, 0, 0, 0, 0, 0.0]]
    if 2000 <= when < 12000:
        rows.append([JUNK_ONE, 3.0, 0.0, 364.0, 0.0, 100.0, 0.0, TREE if when < 6000 else BULWARK, 0, 0, 0, 0, 0, 0.0])
    if 8000 <= when < 20000:
        rows.append([JUNK_TWO, -3.0, 0.0, 364.0, 0.0, 100.0, 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0])
    aims = {BULWARK: JUNK_ACU if when < 6000 else JUNK_ONE if when < 12000 else JUNK_TWO,
            SHADOW: JUNK_ACU if when < 6000 else JUNK_ONE if when < 12000 else JUNK_TWO,
            JUNK_OFF: 0, AGONY: JUNK_ACU, TREE: 0}
    for guid, target in aims.items():
        dead = guid == TREE and when >= 5000
        rows.append([guid, 0.0, 0.0, 364.0, 0.0, 0.0 if dead else 100.0, 80.0, target, 0, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def junk_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 9, "diff": 0, "boss": "mimiron",
         "roster": ROSTER + [{"g": JUNK_OFF, "n": "Brace", "r": "tank", "c": "druid", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": JUNK_ACU, "en": mm.NPC_AERIAL_COMMAND_UNIT, "n": "Aerial Command Unit", "b": 1},
        {"t": 1, "e": "unit", "g": JUNK_ONE, "en": mm.NPC_JUNK_BOT, "n": "Junk Bot"},
        {"t": 1, "e": "unit", "g": JUNK_TWO, "en": mm.NPC_JUNK_BOT, "n": "Junk Bot"},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "5"},
        {"t": 500, "e": "note", "g": BULWARK, "k": "mimiron.slot", "txt": "p3tank 0/0 0,0,364"},
        {"t": 1000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "3"},
        {"t": 1500, "e": "note", "g": JUNK_OFF, "k": "mimiron.slot", "txt": "p3bomb 0/0 12,0,364"},
        {"t": 3000, "e": "dmg", "s": JUNK_ONE, "d": TREE, "sp": 0, "a": 9000},
        {"t": 5000, "e": "death", "g": TREE, "killer": JUNK_ONE, "blow": [JUNK_ONE, 9000], "x": 0.0, "y": 0.0},
        {"t": 5900, "e": "cast", "s": BULWARK, "sp": 355, "tgt": JUNK_ONE},
        {"t": 9000, "e": "dmg", "s": JUNK_TWO, "d": BULWARK, "sp": 0, "a": 8000},
        {"t": 15000, "e": "cast", "s": BULWARK, "sp": 355, "tgt": JUNK_ACU},
        {"t": 20000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "5"},
        {"t": 21000, "e": "end", "out": "wipe"},
    ]
    records += [junk_snap(when) for when in range(0, 21000, 250)]
    return records


class JunkPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_9_mimiron_1789700014.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in junk_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)
        cls.rows = mm.junk_rows(cls.trace)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_junk_bot_time_by_whom_it_was_on_with_the_tanks_off_their_slot_notes(self):
        self.assertEqual(dict(self.rows["victims"]), {"main tank": 18000, "heal": 4000})
        self.assertEqual((self.rows["seen"], self.rows["alive_max"]), (2, 2))

    def test_damage_and_deaths_by_whom_they_hit(self):
        self.assertEqual(dict(self.rows["taken"]), {"heal": 9000, "main tank": 8000})
        self.assertEqual(dict(self.rows["dead"]), {"heal": 1})

    def test_the_main_tank_aim_and_his_taunts_by_target_and_whom_it_was_on(self):
        self.assertEqual(dict(self.rows["aim"]), {"ACU": 5000, "Junk Bot": 14000})
        self.assertEqual(dict(self.rows["taunts"]), {("Junk Bot", "heal"): 1, ("ACU", "ranged"): 1})
        self.assertAlmostEqual(self.rows["melee_junk"], 14000 / 19000)

    def test_the_view_prints_shares_and_taunts(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_junk(self.trace)
        self.assertIn("on: main tank 82%, heal 18%", out.getvalue())
        self.assertIn("dealt: heal 9k, main tank 8k; dead to one: heal 1", out.getvalue())
        self.assertIn("main tank Bulwark aimed at: Junk Bot 74%, ACU 26%", out.getvalue())
        self.assertIn("his taunts: Junk Bot off heal 1, ACU off ranged 1", out.getvalue())
        self.assertIn("melee aimed at a Junk Bot 74% of their living phase 3", out.getvalue())


SACRIFICE_HEALER = 5006
SACRIFICE_TANK = 5007


def sacrifice_health(guid: int, when: int) -> float:
    if guid == SACRIFICE_HEALER and 45000 <= when < 47000:
        return 62.0
    if guid == SHADOW and when >= 60000 or guid == SACRIFICE_TANK and when >= 65000:
        return 0.0
    return 90.0


def sacrifice_pull() -> list[dict]:
    paladins = [{"g": SACRIFICE_HEALER, "n": "Beacon", "r": "heal", "c": "paladin", "h": 0},
                {"g": SACRIFICE_TANK, "n": "Aegis", "r": "tank", "c": "paladin", "h": 0}]
    raid = list(HOME) + [SACRIFICE_HEALER, SACRIFICE_TANK]

    def guardian(when: int, caster: int, target: int) -> dict:
        return {"t": when, "e": "aura", "s": caster, "d": target, "sp": mm.SPELL_DIVINE_GUARDIAN, "st": 1}

    def death(when: int, guid: int, spell: int) -> dict:
        return {"t": when, "e": "death", "g": guid, "killer": VX, "blow": [VX, 9000], "x": 0.0, "y": 0.0,
                "rewind": [[when - 10, VX, spell, 9000, 0]]}

    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 9, "diff": 1, "boss": "mimiron",
         "roster": ROSTER + paladins},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": VX, "en": mm.NPC_VX001, "n": "VX-001", "b": 1},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "2"},
        {"t": 30000, "e": "cast", "s": VX, "sp": mm.SPELL_SPINNING_UP, "tgt": 0, "ct": 4000},
        {"t": 43500, "e": "cast", "s": SACRIFICE_HEALER, "sp": mm.SPELL_DIVINE_SACRIFICE, "tgt": 0, "ct": 0},
        {"t": 43500, "e": "note", "g": SACRIFICE_HEALER, "k": "mimiron.sacrifice", "txt": "1 -500"},
        guardian(43500, SACRIFICE_HEALER, SACRIFICE_HEALER),
        {"t": 43501, "e": "aura", "s": SACRIFICE_HEALER, "d": AGONY, "sp": mm.SPELL_DIVINE_SACRIFICE, "r": 1},
        {"t": 43700, "e": "aura", "s": SACRIFICE_HEALER, "d": SACRIFICE_HEALER, "sp": mm.SPELL_DIVINE_SACRIFICE,
         "r": 1},
        guardian(43600, SACRIFICE_HEALER, AGONY),
        guardian(46000, SACRIFICE_HEALER, TREE),
        {"t": 56000, "e": "cast", "s": SACRIFICE_TANK, "sp": mm.SPELL_DIVINE_SACRIFICE, "tgt": 0, "ct": 0},
        guardian(56100, SACRIFICE_TANK, SACRIFICE_TANK),
        death(60000, SHADOW, mm.SPELL_HEAT_WAVE),
        death(65000, SACRIFICE_TANK, mm.SPELL_HEAT_WAVE),
        {"t": 90000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "4"},
        death(100000, AGONY, mm.SPELL_HAND_PULSE[0]),
        {"t": 103000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "2"},
        death(105000, TREE, mm.SPELL_HAND_PULSE[0]),
        {"t": 110000, "e": "end", "out": "wipe"},
    ]
    records += [{"t": when, "e": "snap", "hz": [],
                 "u": [[guid, 5.0, 5.0, 364.0, 0.0, sacrifice_health(guid, when), 80.0, VX, 0, 0, 0, 0, 0, 0.0]
                       for guid in raid]}
                for when in range(0, 110000, 250)]
    return records


class SacrificePull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_9_mimiron_1789700044.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in sacrifice_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)
        cls.rows = mm.sacrifice_rows(cls.trace)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_a_job_cast_reads_its_slot_lead_cover_and_the_casters_health(self):
        cast = self.rows[0]["casts"][0]
        self.assertEqual((cast["slot"], cast["after"], cast["at_once"], cast["covered"], cast["alive"]),
                         ("1", -500, 2, 3, 6))
        self.assertEqual((cast["health"], cast["lowest"], cast["died"]), (90.0, 62.0, None))

    def test_the_damage_transfer_counts_to_its_removal_from_the_caster(self):
        self.assertEqual([cast["transfer"] for cast in self.rows[0]["casts"]], [200, None])

    def test_a_cast_without_the_note_is_the_class_rule_and_a_dead_caster_shows(self):
        cast = self.rows[0]["casts"][1]
        self.assertEqual((cast["slot"], cast["after"], cast["lowest"], cast["died"]), (None, 12000, 0.0, 9000))

    def test_deaths_split_into_the_storm_and_hand_pulse_and_phase_4_runs_to_the_end(self):
        self.assertEqual([(row["label"], row["storm"], row["pulse"]) for row in self.rows], [("P2", 2, 0), ("P4", 0, 2)])

    def test_a_phase_without_a_barrage_counts_all_its_deaths_as_before_the_beams(self):
        self.assertEqual((self.rows[1]["beams_off"], self.rows[1]["opening"]), (None, 2))

    def test_the_view_prints_each_cast(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_sacrifice(self.trace)
        self.assertIn("-0.5 s off the beams, job slot 1: Beacon (heal), Divine Guardian on 2 at once, 3 of 6 in all",
                      out.getvalue())
        self.assertIn("transfer off after 0.2 s, caster 90%", out.getvalue())
        self.assertIn("transfer never off, caster 90%", out.getvalue())
        self.assertIn("class cast: Aegis (tank)", out.getvalue())
        self.assertIn("DIED 9.0 s after", out.getvalue())
        self.assertIn("no Divine Sacrifice", out.getvalue())


PACE_UNIT = 4294970300
PACE_CHASSIS = 4294970301


def whole_snap(when: int) -> dict:
    places = dict(HOME)
    if when >= 10000:
        places[TREE] = (4.0, 22.0)
    if 71000 <= when < 75000:
        places[SHADOW] = (17.0, 0.0)
    landed = when >= 40000
    rows = [[PACE_UNIT, 0.0, 0.0, 364.3 if landed else 380.0, 0.0, 50.0 if when >= 50000 else 80.0, 0.0,
             0, 0, 0, 0, 0, 0, 0.0]] if when < 60000 else [
        [PACE_CHASSIS, 0.0, 0.0, 364.3, 0.0, 50.0, 0.0, BULWARK, 0, 0, 0, 0, 0, 0.0]]
    for guid, (x, y) in places.items():
        rows.append([guid, x, y, 364.3, 0.0, 100.0, 80.0, 0, 0, 0, 0, 0, 0, 0.0])
    return {"t": when, "e": "snap", "u": rows, "hz": []}


def whole_pull() -> list[dict]:
    def hit(when: int, guid: int, spell: int) -> dict:
        return {"t": when, "e": "dmg", "s": PACE_CHASSIS, "d": guid, "sp": spell, "a": 9000}

    records = [
        {"e": "hdr", "v": 14, "ts": 1789700000000, "map": 603, "inst": 9, "diff": 1, "boss": "mimiron",
         "roster": ROSTER},
        {"t": 0, "e": "pull", "boss": "mimiron", "src": "engage"},
        {"t": 1, "e": "unit", "g": PACE_UNIT, "en": mm.NPC_AERIAL_COMMAND_UNIT, "n": "Aerial Command Unit", "b": 1},
        {"t": 1, "e": "unit", "g": PACE_CHASSIS, "en": mm.NPC_LEVIATHAN_MKII, "n": "Leviathan Mk II", "b": 1},
        {"t": 0, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "3"},
        move(9900, TREE, mm.FIREBOT_STEP, 4.0, 22.0),
        hit(20000, AGONY, mm.SPELL_WATER_SPRAY),
        {"t": 60000, "e": "note", "g": AGONY, "k": "mimiron.phase", "txt": "4"},
        hit(65000, AGONY, mm.SPELL_WATER_SPRAY),
        {"t": 70000, "e": "cast", "s": PACE_CHASSIS, "sp": mm.SPELL_SHOCK_BLAST, "tgt": 0, "ct": 4000},
        hit(74000, BULWARK, mm.SPELL_SHOCK_BLAST),
        {"t": 90000, "e": "end", "out": "wipe"},
    ]
    return records + [whole_snap(when) for when in range(0, 90000, 250)]


class LandingPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_9_mimiron_1789700046.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in whole_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)
        cls.rows = mm.pace_rows(cls.trace)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_a_landing_reads_when_it_came_the_health_it_took_and_the_melee_in_reach(self):
        self.assertEqual(self.rows["p3"]["landings"], [{"after": 40.0, "from": 80.0, "to": 50.0, "near": 1.0}])

    def test_sidesteps_and_spray_hits_count_in_phase_3(self):
        self.assertEqual((self.rows["p3"]["sidestep"], self.rows["p3"]["walked"]), (4.0, 4.0))
        self.assertEqual((self.rows["p3"]["sprayed"], self.rows["sprayed"]), (1, 2))

    def test_a_shock_blast_reads_the_way_out_the_time_away_and_whom_it_hit(self):
        self.assertEqual(self.rows["shock"], [{"t": 70000, "clear": [1.0], "away": [4.0], "hits": [BULWARK],
                                               "phase": "P4"}])

    def test_the_view_prints_each_figure(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_pace(self.trace)
        self.assertIn("P3 60 s, 0 dead; walked 4 yd, 4 of it fire bot sidesteps; Water Spray hits 1, 2 in the whole",
                      out.getvalue())
        self.assertIn("landing 1 at 40 s: unit 80% to 50%, melee in reach 100% of it", out.getvalue())
        self.assertIn("1 melee in reach, out of reach 4.0 s, the last one clear after 1.0 s; 1 hit", out.getvalue())


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_boss(self):
        trace = Trace(FULL)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            mm.show_banner(trace)
            for _, _, section in mm.SECTIONS:
                section(trace)
        self.assertIn("not a Mimiron pull", out.getvalue())


if __name__ == "__main__":
    unittest.main()

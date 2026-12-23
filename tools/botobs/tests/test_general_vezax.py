"""Tests for the Vezax reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic pull pins the arithmetic behind each section, and the shared fixture shows every section
reads empty on a trace that is not Vezax rather than raising.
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

from bosses import general_vezax as gv  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL = BOTOBS / "fixtures" / "full-v12.ndjson"

BOSS = 4294968202
VAPOR = 4294969154
AGONY = 5001  # ranged, block L
TREE = 5002   # heal, block R
BULWARK = 5003
FEL = 5004    # ranged, slotted in block R, never inside the gate
ANIMUS = 4294969200


def snap(when: int, agony_target: int, field: bool) -> dict:
    units = [
        [BOSS, 0.0, 0.0, 0.0, 0.0, 90.0, 0.0, BULWARK, 0, 0, 0, 0],
        [AGONY, 30.0, 0.0, 0.0, 0.0, 100.0, 80.0 - when / 1000.0, agony_target, 0, 0, 0, 0],
        [TREE, 0.0, 30.0, 0.0, 0.0, 100.0, 90.0, 0, 0, 0, 0, 0],
        [BULWARK, 1.0, 0.0, 0.0, 0.0, 100.0, 0.0, BOSS, 0, 0, 0, 0],
    ]
    # The Animus from 12 s: on Agony for two samples, then on Bulwark.
    if when >= 12000:
        units.append([ANIMUS, 1.0, 1.0, 0.0, 0.0, 100.0 - (when - 12000) / 1000.0, 0.0,
                      AGONY if when < 14000 else BULWARK, 0, 0, 0, 0])
    return {"t": when, "e": "snap", "u": units,
            "hz": [[gv.SPELL_FIELD, 30.0, 2.0, 0.0, 8.0, 1]] if field else []}


def vezax_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 603, "inst": 4, "diff": 1,
         "boss": "general-vezax", "roster": [
             {"g": AGONY, "n": "Agony", "r": "ranged", "c": "warlock", "h": 0},
             {"g": TREE, "n": "Tree", "r": "heal", "c": "druid", "h": 0},
             {"g": BULWARK, "n": "Bulwark", "r": "tank", "c": "warrior", "h": 0},
             {"g": FEL, "n": "Fel", "r": "ranged", "c": "warlock", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "general-vezax", "src": "bossstate"},
        {"t": 1, "e": "unit", "g": BOSS, "en": gv.NPC_VEZAX, "n": "General Vezax", "b": 1},
        {"t": 1, "e": "unit", "g": VAPOR, "en": gv.NPC_SARONITE_VAPORS, "n": "Saronite Vapors"},
        {"t": 1, "e": "unit", "g": ANIMUS, "en": gv.NPC_SARONITE_ANIMUS, "n": "Saronite Animus"},
        {"t": 10, "e": "note", "g": AGONY, "k": "vezax.block", "txt": "L"},
        {"t": 10, "e": "note", "g": TREE, "k": "vezax.block", "txt": "R"},
        {"t": 10, "e": "note", "g": BULWARK, "k": "vezax.block", "txt": "tank"},
        {"t": 10, "e": "note", "g": AGONY, "k": "vezax.formation", "txt": "on"},
        {"t": 10, "e": "note", "g": TREE, "k": "vezax.formation", "txt": "on"},
        {"t": 4000, "e": "note", "g": TREE, "k": "vezax.formation", "txt": "kept"},
        {"t": 6000, "e": "note", "g": TREE, "k": "vezax.formation", "txt": "outside"},
        {"t": 8000, "e": "note", "g": TREE, "k": "vezax.formation", "txt": "on"},
        # Fel holds slot 12 and never gets a block row. The wipe reset erases it, written as "0".
        {"t": 10, "e": "note", "g": FEL, "k": "vezax.slot", "txt": "12"},
        {"t": 10, "e": "note", "g": FEL, "k": "vezax.formation", "txt": "outside"},
        {"t": 14900, "e": "note", "g": FEL, "k": "vezax.slot", "txt": "0"},

        # Tree carries the mark 1 s to 11 s. The 12.5 s tick is the late one that trails the aura.
        {"t": 1000, "e": "aura", "d": TREE, "s": BOSS, "sp": gv.SPELL_MARK_OF_THE_FACELESS, "r": 0},
        {"t": 11000, "e": "aura", "d": TREE, "s": BOSS, "sp": gv.SPELL_MARK_OF_THE_FACELESS, "r": 1},
        {"t": 3000, "e": "dmg", "s": BOSS, "d": AGONY, "sp": gv.SPELL_MARK_LEECH, "a": 5000},
        {"t": 12500, "e": "dmg", "s": BOSS, "d": AGONY, "sp": gv.SPELL_MARK_LEECH, "a": 4000},
        {"t": 14000, "e": "dmg", "s": BOSS, "d": AGONY, "sp": gv.SPELL_MARK_LEECH, "a": 3000},

        # One crash on Agony, and one bot from each block dodges it.
        # Three Searing Flames, only the middle one gets through.
        {"t": 2000, "e": "cast", "s": BOSS, "sp": gv.SPELL_SEARING_FLAMES, "tgt": 0, "ct": 2000},
        {"t": 6000, "e": "cast", "s": BOSS, "sp": gv.SPELL_SEARING_FLAMES, "tgt": 0, "ct": 2000},
        {"t": 8000, "e": "dmg", "s": BOSS, "d": AGONY, "sp": gv.SPELL_SEARING_FLAMES, "a": 14000},
        {"t": 8000, "e": "dmg", "s": BOSS, "d": TREE, "sp": gv.SPELL_SEARING_FLAMES, "a": 13000},
        {"t": 10000, "e": "cast", "s": BOSS, "sp": gv.SPELL_SEARING_FLAMES, "tgt": 0, "ct": 2000},

        {"t": 5000, "e": "haz", "sp": gv.SPELL_SHADOW_CRASH_IMPACT, "shape": "circle",
         "x": 30.0, "y": 0.0, "z": 0.0, "ttl": 3000, "rad": 10.0},
        {"t": 5500, "e": "move", "g": AGONY, "k": "point", "x": 45.0, "y": 0.0, "z": 0.0,
         "ok": 1, "r": "", "by": gv.DODGE},
        {"t": 5600, "e": "move", "g": TREE, "k": "point", "x": 0.0, "y": 45.0, "z": 0.0,
         "ok": 1, "r": "", "by": gv.DODGE},
        {"t": 6500, "e": "move", "g": TREE, "k": "point", "x": 22.0, "y": 5.0, "z": 0.0,
         "ok": 1, "r": "", "by": gv.REACH_SPELL},
        {"t": 7000, "e": "move", "g": AGONY, "k": "point", "x": 50.0, "y": 0.0, "z": 0.0,
         "ok": 1, "r": "", "by": gv.REACH_SPELL},
        {"t": 7100, "e": "move", "g": BULWARK, "k": "point", "x": 1.0, "y": -5.0, "z": 0.0,
         "ok": 1, "r": "", "by": "vezax raid position action"},

        {"t": 7000, "e": "aura", "d": AGONY, "s": BOSS, "sp": gv.SPELL_FIELD, "r": 0},
        {"t": 12000, "e": "aura", "d": AGONY, "s": BOSS, "sp": gv.SPELL_FIELD, "r": 1},
        {"t": 7200, "e": "aura", "d": AGONY, "s": BOSS, "sp": gv.SPELL_FIELD_COST, "r": 0},
        {"t": 11000, "e": "aura", "d": AGONY, "s": BOSS, "sp": gv.SPELL_FIELD_COST, "r": 1},
        {"t": 2000, "e": "cast", "s": AGONY, "sp": 47809, "tgt": BOSS, "ct": 0},
        {"t": 8000, "e": "cast", "s": AGONY, "sp": 47809, "tgt": BOSS, "ct": 0},
        {"t": 13000, "e": "cast", "s": AGONY, "sp": 47809, "tgt": BOSS, "ct": 0},
        {"t": 8500, "e": "cast", "s": AGONY, "sp": 47809, "tgt": BOSS, "ct": 0, "tr": 1},
        {"t": 9000, "e": "cast", "s": AGONY, "sp": gv.SPELL_LIFE_TAP, "tgt": AGONY, "ct": 0},

        # A Starfall star lands on the vapor, and hard mode goes from pending to lost.
        {"t": 9500, "e": "cast", "s": TREE, "sp": 53190, "tgt": VAPOR, "ct": 0, "tr": 1},
        {"t": 10, "e": "note", "g": AGONY, "k": "vezax.hardmode", "txt": "pending"},
        {"t": 9600, "e": "note", "g": AGONY, "k": "vezax.hardmode", "txt": "lost"},
        {"t": 9700, "e": "note", "g": TREE, "k": "vezax.hardmode", "txt": "lost"},
        # Agony and Tree hit the stop line, and the lost hard mode lets them go.
        {"t": 9000, "e": "note", "g": AGONY, "k": "vezax.hold", "txt": "on"},
        {"t": 9100, "e": "note", "g": TREE, "k": "vezax.hold", "txt": "on"},
        {"t": 9600, "e": "note", "g": AGONY, "k": "vezax.hold", "txt": "off"},

        # Tricks goes out half a second before the Animus, at a dps. Bulwark switches onto it at once,
        # Agony a second and a half later, and Heroism waits until 14.5 s.
        {"t": 11500, "e": "cast", "s": FEL, "sp": gv.SPELL_TRICKS, "tgt": AGONY, "ct": 0},
        {"t": 12200, "e": "act", "g": BULWARK, "a": gv.ANIMUS_SWITCH, "rel": 65.0, "vd": "OK"},
        {"t": 13500, "e": "act", "g": AGONY, "a": gv.ANIMUS_SWITCH, "rel": 65.0, "vd": "OK"},
        {"t": 13600, "e": "act", "g": AGONY, "a": gv.ANIMUS_SWITCH, "rel": 65.0, "vd": "OK"},
        {"t": 14500, "e": "cast", "s": BULWARK, "sp": 32182, "tgt": 0, "ct": 0},
        {"t": 13500, "e": "veto", "g": AGONY, "m": gv.HOLD, "a": "shadow bolt"},
        {"t": 15000, "e": "end", "out": "wipe"},
    ]
    # Agony holds the vapor on the first half of the samples only.
    records += [snap(when, VAPOR if when < 8000 else BOSS, when >= 6000) for when in range(0, 16000, 1000)]
    return records


class SyntheticPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        path = pathlib.Path(cls.folder.name) / "603_4_general-vezax_1789500000.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in vezax_pull()) + "\n", encoding="utf-8")
        cls.trace = Trace(path)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_the_window_keeps_the_trailing_tick_and_drops_the_stray(self):
        windows = gv.mark_windows(self.trace)
        self.assertEqual(len(windows), 1)
        self.assertEqual(windows[0]["guid"], TREE)
        self.assertEqual(windows[0]["ticks"], 2)
        self.assertEqual(windows[0]["damage"], 9000)
        self.assertEqual(windows[0]["early"], 1)

    def test_far_counts_the_living_past_the_mark_floor_from_him(self):
        # Agony and Tree stand 30 yd out, past 29.1; Bulwark is on him and Fel never sampled.
        self.assertEqual(gv.mark_windows(self.trace)[0]["far"], 2)
        self.assertFalse(gv.mark_windows(self.trace)[0]["surge"])
        self.assertEqual(gv.far_pool_minimum(self.trace), 9)

    def surge_window(self, cast_ms: int) -> dict:
        records = vezax_pull() + [{"t": 500, "e": "cast", "s": BOSS, "sp": gv.SPELL_SURGE_OF_DARKNESS,
                                   "tgt": 0, "ct": cast_ms}]
        path = pathlib.Path(self.folder.name) / f"603_5_general-vezax_178950{cast_ms:04d}.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in records) + "\n", encoding="utf-8")
        return gv.mark_windows(Trace(path))[0]

    def test_a_mark_inside_surge_of_darkness_counts_far_past_the_grown_floor(self):
        window = self.surge_window(0)
        self.assertTrue(window["surge"])
        self.assertEqual(window["far"], 0)

    def test_a_mark_before_the_surge_cast_ends_keeps_the_normal_floor(self):
        window = self.surge_window(3000)
        self.assertFalse(window["surge"])
        self.assertEqual(window["far"], 2)

    def test_a_crash_names_its_target_and_both_blocks_that_moved(self):
        rows = gv.crashes(self.trace)
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["target"], AGONY)
        self.assertEqual(rows[0]["block"], "L")
        self.assertEqual(rows[0]["dodged"], {"L": {AGONY}, "R": {TREE}})

    def test_a_crash_names_what_else_he_cast_while_it_flew(self):
        # The 6 s Searing Flames goes out inside the 5 s to 8 s flight; the 2 s and 10 s ones don't.
        self.assertEqual(gv.crashes(self.trace)[0]["masked"], [gv.SPELL_SEARING_FLAMES])

    def test_a_walk_in_ends_or_passes_near_the_impact_and_walking_away_is_not_one(self):
        walk_ins = gv.crashes(self.trace)[0]["walk_ins"]
        self.assertEqual([(rec["g"], rec["by"]) for rec in walk_ins], [(TREE, gv.REACH_SPELL)])
        self.assertTrue(gv.walk_meets_impact((30.0, 0.0), (15.0, 5.0), (45.0, 5.0)))
        self.assertFalse(gv.walk_meets_impact((30.0, 0.0), (15.0, 15.0), (45.0, 15.0)))
        self.assertFalse(gv.walk_meets_impact((30.0, 0.0), (25.0, 5.0), (15.0, 15.0)))

    def test_a_late_dodge_leaves_the_blast_only_after_the_landing(self):
        self.assertEqual(gv.crashes(self.trace)[0]["late"], [])
        self.assertAlmostEqual(gv.blast_exit_walk((21.0, 0.0), (45.0, 0.0), (30.0, 0.0)), 19.0)
        self.assertAlmostEqual(gv.blast_exit_walk((21.0, 0.0), (5.0, 0.0), (30.0, 0.0)), 1.0)
        self.assertEqual(gv.blast_exit_walk((45.0, 0.0), (60.0, 0.0), (30.0, 0.0)), 0.0)
        self.assertEqual(gv.blast_exit_walk((21.0, 0.0), (35.0, 0.0), (30.0, 0.0)), float("inf"))

    def test_a_star_on_a_vapor_is_counted_though_nobody_targeted_it(self):
        self.assertEqual(gv.vapor_hits(self.trace), {(TREE, 53190): [9500]})

    def test_hard_mode_reads_the_first_bot_to_see_each_value(self):
        self.assertEqual(gv.hard_mode_changes(self.trace), {"pending": 10, "lost": 9600})

    def test_the_hold_reads_the_first_bot_at_each_line(self):
        self.assertEqual(gv.hold_changes(self.trace), {"on": 9000, "off": 9600})

    def test_the_animus_victims_are_its_changes_not_its_samples(self):
        self.assertEqual(gv.animus_victims(self.trace), [(12000, AGONY), (14000, BULWARK)])

    def test_a_redirect_before_the_spawn_reads_negative(self):
        self.assertEqual(gv.animus_redirects(self.trace, 12000),
                         [{"t": 11500, "rel": -500, "caster": FEL, "spell": gv.SPELL_TRICKS,
                           "target": AGONY}])

    def test_each_bot_switches_once(self):
        self.assertEqual(gv.animus_switches(self.trace, 12000), {BULWARK: 200, AGONY: 1500})

    def test_in_field_share_skips_triggered_casts(self):
        agony = next(row for row in gv.field_rows(self.trace) if row["guid"] == AGONY)
        self.assertEqual(agony["casts"], 4)  # three bolts and the tap, not the triggered one
        self.assertEqual(agony["in_cost"], 2)  # the 8 s bolt and the 9 s tap
        self.assertEqual(agony["field"], 5000)
        self.assertEqual(agony["cost"], 3800)

    def test_vapor_share_reads_the_target_column(self):
        self.assertAlmostEqual(gv.vapor_share(self.trace)[AGONY], 8 / 16)
        self.assertEqual(gv.vapor_share(self.trace)[TREE], 0.0)

    def test_a_tap_that_returns_nothing_is_not_a_rise(self):
        agony = next(row for row in gv.mana_rows(self.trace) if row["guid"] == AGONY)
        self.assertEqual(agony["taps"], 1)
        self.assertEqual(agony["rises"], 0)

    def test_band_measures_from_the_boss_not_the_anchor(self):
        _, rows = gv.band_rows(self.trace)
        agony = next(row for row in rows if row["guid"] == AGONY)
        self.assertAlmostEqual(agony["median"], 30.0)
        self.assertEqual(agony["inside"], 0.0)

    def test_a_slotted_bot_that_never_got_inside_the_gate_still_counts(self):
        self.assertEqual(gv.blocks(self.trace)[FEL], "R")
        _, rows = gv.band_rows(self.trace)
        fel = next(row for row in rows if row["guid"] == FEL)
        self.assertIsNone(fel["median"])
        self.assertEqual(fel["on"], 0.0)
        agony = next(row for row in rows if row["guid"] == AGONY)
        self.assertAlmostEqual(agony["on"], 1.0, places=2)

    def test_the_latch_keeps_the_gate_open_and_a_shut_out_spell_after_joining_counts(self):
        _, rows = gv.band_rows(self.trace)
        tree = next(row for row in rows if row["guid"] == TREE)
        self.assertAlmostEqual(tree["kept"], 2000 / 15000)
        self.assertAlmostEqual(tree["on"], (15000 - 10 - 2000) / 15000)
        self.assertEqual(tree["locked"], 2000)
        fel = next(row for row in rows if row["guid"] == FEL)
        self.assertEqual(fel["locked"], 0)

    def test_a_kicked_searing_flames_is_not_counted_as_one_that_landed(self):
        starts, landed, hits = gv.searing_flames(self.trace, BOSS)
        self.assertEqual(len(starts), 3)
        self.assertEqual(landed, [6000])
        self.assertEqual(len(hits), 2)

    def test_per_bot_latch_spans_do_not_pool_bots(self):
        spans = gv.latch_spans_for(self.trace, "vezax.formation", "on")
        self.assertEqual(set(spans), {AGONY, TREE})
        self.assertEqual(spans[AGONY], [(10, 15000)])

    def test_the_animus_fight_runs_to_the_pull_end_while_the_raid_stands(self):
        # Fel is never sampled, so it neither counts as dead nor gets a row.
        fight = gv.animus_casters(self.trace)
        self.assertEqual((fight["spawn"], fight["stop"], fight["why"]), (12000, 15000, "end"))
        self.assertEqual(fight["health"], (100.0, 97.0))
        self.assertEqual([row["guid"] for row in fight["rows"]], [TREE, AGONY])
        agony = fight["rows"][1]
        # The 13 s bolt is aimed at Vezax a second after the field ran out.
        self.assertEqual((agony["casts"], agony["on_animus"], agony["outside"], agony["field"]), (1, 0, 1, 0))
        self.assertEqual(agony["mana"], (68.0, 65.0))
        # Agony's samples never target the Animus, so its 13.5 s veto is held but not held on it.
        self.assertEqual((agony["holds"], agony["held_on"]), (1, 0))


DART = 6001   # ranged
CHOPS = [6002, 6003, 6004, 6005]
LATE_ANIMUS = 4294969300


def animus_pull(collapse: bool, dart_x: float = 30.0) -> list[dict]:
    """Five bots and an Animus from 2 s. With `collapse` Dart and two others die at 6 s, else the
    Animus leaves the snapshots at 2% after 4 s and the raid stands to the 10 s end. Dart stands at
    `dart_x` on the x axis, the Animus at (1, 1)."""
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 603, "inst": 5, "diff": 1,
         "boss": "general-vezax", "roster": [{"g": DART, "n": "Dart", "r": "ranged", "c": "mage", "h": 0}]
         + [{"g": guid, "n": f"Chop{guid}", "r": "melee", "c": "rogue", "h": 0} for guid in CHOPS]},
        {"t": 0, "e": "pull", "boss": "general-vezax", "src": "bossstate"},
        {"t": 1, "e": "unit", "g": BOSS, "en": gv.NPC_VEZAX, "n": "General Vezax", "b": 1},
        {"t": 1, "e": "unit", "g": LATE_ANIMUS, "en": gv.NPC_SARONITE_ANIMUS, "n": "Saronite Animus"},
        {"t": 3500, "e": "veto", "g": DART, "m": gv.HOLD, "a": "frostbolt"},
        {"t": 1500, "e": "move", "g": DART, "k": "point", "x": 20.0, "y": 0.0, "z": 0.0,
         "ok": 1, "r": "", "by": gv.REACH_SPELL},
        {"t": 3000, "e": "move", "g": DART, "k": "point", "x": 20.0, "y": 0.0, "z": 0.0,
         "ok": 1, "r": "", "by": gv.REACH_SPELL},
        {"t": 3200, "e": "move", "g": DART, "k": "point", "x": 20.0, "y": 0.0, "z": 0.0,
         "ok": 1, "r": "dup", "by": gv.REACH_SPELL},
        {"t": 2500, "e": "move", "g": DART, "k": "point", "x": 40.0, "y": 0.0, "z": 0.0,
         "ok": 1, "r": "", "by": gv.DODGE},
        {"t": 2600, "e": "move", "g": DART, "k": "point", "x": 40.0, "y": 0.0, "z": 0.0,
         "ok": 0, "r": "dup", "by": gv.DODGE},
        {"t": 3500, "e": "move", "g": DART, "k": "point", "x": 20.0, "y": 0.0, "z": 0.0,
         "ok": 1, "r": "", "by": gv.DODGE},
        {"t": 1500, "e": "note", "g": DART, "k": "vezax.reach", "txt": "off"},
        {"t": 2500, "e": "note", "g": DART, "k": "vezax.reach", "txt": "pulled"},
        {"t": 3500, "e": "note", "g": DART, "k": "vezax.reach", "txt": "floor"},
        {"t": 10000, "e": "end", "out": "wipe" if collapse else "kill"},
    ]
    for when in range(0, 11000, 1000):
        dead = collapse and when >= 6000
        units = [[BOSS, 0.0, 0.0, 0.0, 0.0, 20.0, 0.0, 0, 0, 0, 0, 0],
                 [DART, dart_x, 0.0, 0.0, 0.0, 0.0 if dead else 100.0, 0.0 if dead else 60.0 - when / 500.0,
                  LATE_ANIMUS, 0, 0, 0, when * 10.0]]
        units += [[guid, 1.0, 1.0, 0.0, 0.0, 0.0 if dead and index < 2 else 100.0, 0.0, LATE_ANIMUS, 0, 0, 0, 0]
                  for index, guid in enumerate(CHOPS)]
        if when >= 2000 and (collapse or when <= 4000):
            health = 100.0 - (when - 2000) / 1000.0 * (10.0 if collapse else 49.0)
            units.append([LATE_ANIMUS, 1.0, 1.0, 0.0, 0.0, health, 0.0, CHOPS[0], 0, 0, 0, 0])
        records.append({"t": when, "e": "snap", "u": units})
    return records


EVADER = 9201
WALL = 9202
PULSE = 9203
LINE_ANIMUS = 4294969800


def line_pull(health: list[float], animus: bool = True, hits: bool = True, out: str = "wipe") -> list[dict]:
    """Vezax at one `health` a second, the Animus from 6 s. The hits take him to the line at 3 s."""
    at, under = gv.STOP_LINE + 0.05, gv.STOP_LINE - 0.02
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 603, "inst": 9, "diff": 1,
         "boss": "general-vezax", "roster": [
             {"g": EVADER, "n": "Evader", "r": "melee", "c": 4, "h": 0},
             {"g": WALL, "n": "Wall", "r": "tank", "c": 1, "h": 0},
             {"g": PULSE, "n": "Pulse", "r": "ranged", "c": 5, "h": 0}]},
        {"t": 0, "e": "pull", "boss": "general-vezax", "src": "bossstate"},
        {"t": 1, "e": "unit", "g": BOSS, "en": gv.NPC_VEZAX, "n": "General Vezax", "b": 1},
        {"t": 1, "e": "note", "g": WALL, "k": "vezax.hardmode", "txt": "pending"},
        {"t": 3100, "e": "note", "g": EVADER, "k": "vezax.hold", "txt": "on"},
        {"t": 10000, "e": "end", "out": out},
    ]
    if animus:
        records.append({"t": 1, "e": "unit", "g": LINE_ANIMUS, "en": gv.NPC_SARONITE_ANIMUS, "n": "Saronite Animus"})
    if hits:
        records += [
            {"t": 2900, "e": "dmg", "s": WALL, "d": BOSS, "sp": 0, "a": 900, "hp": at + 0.1},
            {"t": 3000, "e": "dmg", "s": EVADER, "d": BOSS, "sp": 57993, "a": 21000, "hp": at},
            {"t": 3000, "e": "dmg", "s": BOSS, "d": PULSE, "sp": gv.SPELL_MARK_LEECH, "a": 5000, "hp": 5.0},
            {"t": 3500, "e": "dmg", "s": WALL, "d": BOSS, "sp": 0, "a": 1000, "hp": under},
            {"t": 4000, "e": "dmg", "s": PULSE, "d": BOSS, "sp": 48125, "a": 2500, "hp": under},
            {"t": 5000, "e": "dmg", "s": PULSE, "d": BOSS, "sp": 48125, "a": 2500, "hp": under},
            {"t": 7000, "e": "dmg", "s": PULSE, "d": BOSS, "sp": 48125, "a": 50, "hp": under},
        ]
    for second, value in enumerate(health):
        units = [[BOSS, 0.0, 0.0, 0.0, 0.0, value, 0.0, WALL, 0, 0, 0, 0]]
        units += [[guid, 1.0, 1.0, 0.0, 0.0, 100.0, 50.0, BOSS, 0, 0, 0, 0] for guid in (EVADER, WALL, PULSE)]
        if animus and second >= 6:
            units.append([LINE_ANIMUS, 1.0, 1.0, 0.0, 0.0, 100.0, 0.0, WALL, 0, 0, 0, 0])
        records.append({"t": second * 1000, "e": "snap", "u": units})
    return records


class LineView(unittest.TestCase):
    HELD = [12.0, 11.0, 10.4, 10.0, 9.7, 9.6, 9.8, 4.0, 3.0, 2.0, 1.0]

    def trace_of(self, *args, **kwargs) -> Trace:
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        path = pathlib.Path(folder.name) / "603_9_general-vezax_1789500000.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in line_pull(*args, **kwargs)) + "\n", encoding="utf-8")
        return Trace(path)

    def shown(self, trace: Trace) -> str:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            gv.show_line(trace)
        return out.getvalue()

    def test_his_health_is_read_up_to_the_spawn_only(self):
        line = gv.stop_line(self.trace_of(self.HELD))
        self.assertEqual((line["hold"], line["spawn"], line["health"]), (3100, 6000, 9.8))
        self.assertEqual(line["low"], (9.6, 5000))

    def test_the_hit_that_took_him_there_is_the_last_one_above_the_line(self):
        line = gv.stop_line(self.trace_of(self.HELD))
        self.assertEqual((line["breaker"]["s"], line["breaker"]["sp"]), (EVADER, 57993))
        self.assertEqual(dict(line["past"]), {(WALL, 0): 1000, (PULSE, 48125): 5000})

    def test_a_trace_without_hits_says_so(self):
        trace = self.trace_of(self.HELD, hits=False)
        self.assertIsNone(gv.stop_line(trace)["breaker"])
        self.assertIn("no hits on him logged", self.shown(trace))

    def test_only_a_kill_with_no_animus_is_called_out(self):
        killed = [9.0, 8.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.5, 0.2, 0.0]
        self.assertIn("KILLED WITHOUT AN ANIMUS in hard mode: Pulse",
                      self.shown(self.trace_of(killed, animus=False, out="kill")))
        self.assertFalse(gv.stop_line(self.trace_of(self.HELD, out="kill"))["missed"])
        self.assertFalse(gv.stop_line(self.trace_of(self.HELD, animus=False))["missed"])


class AnimusWindow(unittest.TestCase):
    def trace_of(self, collapse: bool, dart_x: float = 30.0) -> Trace:
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        path = pathlib.Path(folder.name) / "603_5_general-vezax_1789500000.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in animus_pull(collapse, dart_x)) + "\n",
                        encoding="utf-8")
        return Trace(path)

    def test_reach_counts_living_time_past_the_ceiling_and_accepted_walks_in_the_window(self):
        near = gv.animus_casters(self.trace_of(collapse=True))["rows"][0]
        far = gv.animus_casters(self.trace_of(collapse=True, dart_x=40.0))["rows"][0]
        self.assertEqual(near["past_reach"], 0.0)
        self.assertEqual(far["past_reach"], 1.0)
        self.assertEqual(far["reach_walks"], 1)

    def test_dodges_count_accepted_ones_and_those_ending_past_the_ceiling(self):
        dart = gv.animus_casters(self.trace_of(collapse=True))["rows"][0]
        self.assertEqual(dart["dodges"], (2, 1))

    def test_reach_states_are_the_bots_writing_each_value_from_the_spawn(self):
        self.assertEqual(gv.reach_states(self.trace_of(collapse=True), 2000), {"floor": {DART}, "pulled": {DART}})

    def test_a_collapse_reads_mana_from_the_last_living_sample(self):
        fight = gv.animus_casters(self.trace_of(collapse=True))
        self.assertEqual((fight["stop"], fight["why"]), (6000, "collapse"))
        dart = fight["rows"][0]
        self.assertEqual(dart["mana"], (56.0, 50.0))
        self.assertEqual(dart["dealt"], 40000.0)
        self.assertEqual((dart["holds"], dart["held_on"]), (1, 1))

    def test_an_animus_gone_at_a_sliver_is_a_kill(self):
        fight = gv.animus_casters(self.trace_of(collapse=False))
        self.assertEqual((fight["stop"], fight["why"]), (4000, "kill"))
        self.assertEqual(fight["health"], (100.0, 0.0))


HOLDER = 7001
SPARE = 7002
LIGHT = 7003
TANK_ANIMUS = 4294969400


def tank_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 603, "inst": 6, "diff": 1,
         "boss": "general-vezax", "roster": [
             {"g": HOLDER, "n": "Holder", "r": "tank", "c": "warrior", "h": 0},
             {"g": SPARE, "n": "Spare", "r": "tank", "c": "druid", "h": 0},
             {"g": LIGHT, "n": "Light", "r": "heal", "c": "paladin", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "general-vezax", "src": "bossstate"},
        {"t": 1, "e": "unit", "g": BOSS, "en": gv.NPC_VEZAX, "n": "General Vezax", "b": 1},
        {"t": 1, "e": "unit", "g": TANK_ANIMUS, "en": gv.NPC_SARONITE_ANIMUS, "n": "Saronite Animus"},
        {"t": 0, "e": "cast", "s": LIGHT, "sp": gv.SPELL_BEACON, "tgt": SPARE, "ct": 0},
        {"t": 0, "e": "aura", "d": SPARE, "s": LIGHT, "sp": gv.SPELL_BEACON, "r": 0},
        {"t": 6000, "e": "aura", "d": SPARE, "s": LIGHT, "sp": gv.SPELL_BEACON, "r": 1},
        {"t": 6000, "e": "cast", "s": LIGHT, "sp": gv.SPELL_BEACON, "tgt": HOLDER, "ct": 0},
        {"t": 6000, "e": "aura", "d": HOLDER, "s": LIGHT, "sp": gv.SPELL_BEACON, "r": 0},
        {"t": 3000, "e": "heal", "s": LIGHT, "d": SPARE, "sp": 53652, "a": 2000, "oh": 1500},
        {"t": 7000, "e": "heal", "s": LIGHT, "d": HOLDER, "sp": 53654, "a": 3000, "oh": 0},
        {"t": 9500, "e": "heal", "s": LIGHT, "d": HOLDER, "sp": 53652, "a": 4000, "oh": 0},
        {"t": 2000, "e": "cast", "s": LIGHT, "sp": gv.SPELL_SACRED_SHIELD, "tgt": SPARE, "ct": 0},
        {"t": 8000, "e": "cast", "s": LIGHT, "sp": gv.SPELL_SACRED_SHIELD, "tgt": HOLDER, "ct": 0},
        {"t": 6500, "e": "veto", "g": LIGHT, "m": gv.TANK_BUFFS_HOLD, "a": "beacon of light on tank"},
        {"t": 9000, "e": "death", "g": HOLDER, "killer": BOSS},
        {"t": 10000, "e": "end", "out": "wipe"},
    ]
    for when in range(0, 11000, 1000):
        units = [[BOSS, 0.0, 0.0, 0.0, 0.0, 50.0, 0.0, SPARE if when < 1000 else HOLDER, 0, 0, 0, 0],
                 [HOLDER, 1.0, 0.0, 0.0, 0.0, 0.0 if when >= 9000 else 100.0, 0.0, BOSS, 0, 0, 0, 0],
                 [SPARE, 2.0, 0.0, 0.0, 0.0, 100.0, 0.0, BOSS, 0, 0, 0, 0],
                 [LIGHT, 30.0, 0.0, 0.0, 0.0, 100.0, 50.0, 0, 0, 0, 0, 0]]
        if when >= 4000:
            units.append([TANK_ANIMUS, 1.0, 1.0, 0.0, 0.0, 100.0, 0.0, HOLDER, 0, 0, 0, 0])
        records.append({"t": when, "e": "snap", "u": units})
    return records


class TankBuffs(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        path = pathlib.Path(folder.name) / "603_6_general-vezax_1789500000.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in tank_pull()) + "\n", encoding="utf-8")
        self.trace = Trace(path)

    def test_the_main_tank_is_the_one_he_hit_longest(self):
        self.assertEqual(gv.main_tank(self.trace), HOLDER)

    def test_beacon_shares_split_at_the_spawn_and_stop_at_his_death(self):
        buffs = gv.tank_buffs(self.trace)
        self.assertEqual(buffs["death"], 9000)
        self.assertEqual(buffs["before"], (0.0, 1.0))
        self.assertAlmostEqual(buffs["after"][0], 3000 / 5000)
        self.assertAlmostEqual(buffs["after"][1], 2000 / 5000)

    def test_copies_count_effective_healing_up_to_his_death(self):
        copies = gv.tank_buffs(self.trace)["copies"]
        self.assertEqual((copies["him"], copies["others"], copies["cast"]), (3000, 500, 5000))

    def test_sacred_shield_and_the_hold_are_counted(self):
        buffs = gv.tank_buffs(self.trace)
        self.assertEqual(buffs["shields"], {"tank": 1, "him": 1})
        self.assertEqual((buffs["beacons"], buffs["holds"]), (2, 1))


SURGE_TANK = 7101
PRIEST = 7102
SHOOTER = 7103
SURGE_ANIMUS = 4294969500


def surge_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 603, "inst": 7, "diff": 1,
         "boss": "general-vezax", "roster": [
             {"g": SURGE_TANK, "n": "Blood", "r": "tank", "c": "death knight", "h": 0},
             {"g": PRIEST, "n": "Pious", "r": "heal", "c": "priest", "h": 0},
             {"g": SHOOTER, "n": "Shooter", "r": "ranged", "c": "hunter", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "general-vezax", "src": "bossstate"},
        {"t": 1, "e": "unit", "g": BOSS, "en": gv.NPC_VEZAX, "n": "General Vezax", "b": 1},
        {"t": 1, "e": "unit", "g": SURGE_ANIMUS, "en": gv.NPC_SARONITE_ANIMUS, "n": "Saronite Animus"},
        {"t": 1000, "e": "cast", "s": BOSS, "sp": gv.SPELL_SURGE_OF_DARKNESS, "tgt": BOSS, "ct": 3000},
        {"t": 12000, "e": "cast", "s": BOSS, "sp": gv.SPELL_SURGE_OF_DARKNESS, "tgt": BOSS, "ct": 3000},
        {"t": 30000, "e": "cast", "s": BOSS, "sp": gv.SPELL_SURGE_OF_DARKNESS, "tgt": BOSS, "ct": 3000},
        {"t": 15100, "e": "aura", "d": SURGE_TANK, "s": SURGE_TANK, "sp": 48792, "r": 0},
        {"t": 27100, "e": "aura", "d": SURGE_TANK, "s": SURGE_TANK, "sp": 48792, "r": 1},
        {"t": 20000, "e": "aura", "d": SHOOTER, "s": PRIEST, "sp": 47788, "r": 0},
        {"t": 30000, "e": "aura", "d": SHOOTER, "s": PRIEST, "sp": 47788, "r": 1},
        {"t": 32000, "e": "aura", "d": SURGE_TANK, "s": SURGE_TANK, "sp": 55233, "r": 0},
        {"t": 42000, "e": "aura", "d": SURGE_TANK, "s": SURGE_TANK, "sp": 55233, "r": 1},
        {"t": 33500, "e": "aura", "d": SURGE_TANK, "s": PRIEST, "sp": 33206, "r": 0},
        {"t": 41500, "e": "aura", "d": SURGE_TANK, "s": PRIEST, "sp": 33206, "r": 1},
        {"t": 25000, "e": "veto", "g": PRIEST, "m": gv.LATE_SURGE_HOLD, "a": "pain suppression on party"},
        {"t": 33500, "e": "act", "g": PRIEST, "a": gv.LATE_SURGE_EXTERNAL, "rel": 1, "vd": "OK"},
        {"t": 45000, "e": "end", "out": "kill"},
    ]
    for when in range(0, 46000, 1000):
        units = [[BOSS, 0.0, 0.0, 0.0, 0.0, 50.0, 0.0, SURGE_TANK, 0, 0, 0, 0],
                 [SURGE_TANK, 1.0, 0.0, 0.0, 0.0, 40.0 if 34000 <= when <= 36000 else 100.0, 0.0, BOSS,
                  0, 0, 0, 0],
                 [PRIEST, 30.0, 0.0, 0.0, 0.0, 100.0, 60.0 - when / 1000.0, 0, 0, 0, 0, 0],
                 [SHOOTER, 0.0, 30.0, 0.0, 0.0, 100.0, 0.0, BOSS, 0, 0, 0, 0]]
        if when >= 10000:
            units.append([SURGE_ANIMUS, 1.0, 1.0, 0.0, 0.0, 100.0, 0.0, SURGE_TANK, 0, 0, 0, 0])
        records.append({"t": when, "e": "snap", "u": units})
    return records


class SurgeView(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        path = pathlib.Path(folder.name) / "603_7_general-vezax_1789500000.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in surge_pull()) + "\n", encoding="utf-8")
        self.trace = Trace(path)

    def test_the_late_surge_is_the_second_after_the_spawn(self):
        rows = gv.surge_rows(self.trace)
        self.assertEqual([(row["start"], row["phase"]) for row in rows],
                         [(4000, "pre"), (15000, "animus"), (33000, "late")])

    def test_cooldowns_and_externals_count_from_the_surge_start(self):
        late = gv.surge_rows(self.trace)[2]
        self.assertEqual(late["cooldowns"], [("VB", -1000)])
        self.assertEqual(late["externals"], [("PS", PRIEST, 500)])
        self.assertEqual((late["health"], late["low"], late["died"]), (100.0, 40.0, False))
        self.assertEqual(gv.surge_rows(self.trace)[1]["cooldowns"], [("IBF", 100)])

    def test_every_external_names_its_target_and_phase(self):
        casts = gv.external_casts(self.trace)
        self.assertEqual([(cast["spell"], cast["target"], cast["main tank"], cast["phase"]) for cast in casts],
                         [("GS", SHOOTER, False, "animus"), ("PS", SURGE_TANK, True, "late")])


MARKED = 8001
MATE = 8002
LEFTIE = 8003
MARK_ANIMUS = 4294969500


def mark_crash_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 603, "inst": 7, "diff": 1,
         "boss": "general-vezax", "roster": [
             {"g": MARKED, "n": "Marked", "r": "ranged", "c": "mage", "h": 0},
             {"g": MATE, "n": "Mate", "r": "heal", "c": "priest", "h": 0},
             {"g": LEFTIE, "n": "Leftie", "r": "ranged", "c": "hunter", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "general-vezax", "src": "bossstate"},
        {"t": 1, "e": "unit", "g": BOSS, "en": gv.NPC_VEZAX, "n": "General Vezax", "b": 1},
        {"t": 1, "e": "unit", "g": MARK_ANIMUS, "en": gv.NPC_SARONITE_ANIMUS, "n": "Saronite Animus"},
        {"t": 10, "e": "note", "g": MARKED, "k": "vezax.block", "txt": "R"},
        {"t": 10, "e": "note", "g": MATE, "k": "vezax.block", "txt": "R"},
        {"t": 10, "e": "note", "g": LEFTIE, "k": "vezax.block", "txt": "L"},
        {"t": 1000, "e": "aura", "d": MARKED, "s": BOSS, "sp": gv.SPELL_MARK_OF_THE_FACELESS, "r": 0},
        {"t": 11000, "e": "aura", "d": MARKED, "s": BOSS, "sp": gv.SPELL_MARK_OF_THE_FACELESS, "r": 1},
        {"t": 2000, "e": "dmg", "s": BOSS, "d": MATE, "sp": gv.SPELL_MARK_LEECH, "a": 5000},
        {"t": 3000, "e": "dmg", "s": BOSS, "d": LEFTIE, "sp": gv.SPELL_MARK_LEECH, "a": 5000},
        {"t": 4000, "e": "dmg", "s": BOSS, "d": MATE, "sp": gv.SPELL_MARK_LEECH, "a": 5000},
        {"t": 2500, "e": "haz", "sp": gv.SPELL_SHADOW_CRASH_IMPACT, "shape": "circle",
         "x": -7.5, "y": 33.0, "z": 0.0, "ttl": 3000, "rad": 10.0},
        {"t": 12000, "e": "haz", "sp": gv.SPELL_SHADOW_CRASH_IMPACT, "shape": "circle",
         "x": -7.5, "y": 33.0, "z": 0.0, "ttl": 3000, "rad": 10.0},
        {"t": 2800, "e": "move", "g": MARKED, "k": "point", "x": -31.0, "y": 15.0, "z": 0.0,
         "ok": 1, "r": "", "by": gv.DODGE},
        {"t": 2900, "e": "move", "g": MATE, "k": "point", "x": 8.0, "y": 32.75, "z": 0.0,
         "ok": 1, "r": "", "by": gv.DODGE},
        {"t": 3000, "e": "move", "g": LEFTIE, "k": "point", "x": 19.0, "y": 35.0, "z": 0.0,
         "ok": 1, "r": "", "by": gv.DODGE},
        {"t": 15000, "e": "end", "out": "wipe"},
    ]
    for when in range(0, 16000, 1000):
        records.append({"t": when, "e": "snap", "u": [
            [BOSS, 0.0, 0.0, 0.0, 0.0, 20.0, 0.0, 0, 0, 0, 0, 0],
            [MARKED, -4.0, 35.0, 0.0, 0.0, 100.0, 50.0, MARK_ANIMUS, 0, 0, 0, 0],
            [MATE, -7.0, 32.75, 0.0, 0.0, 100.0, 50.0, MARK_ANIMUS, 0, 0, 0, 0],
            [LEFTIE, 4.0, 35.0, 0.0, 0.0, 100.0, 50.0, MARK_ANIMUS, 0, 0, 0, 0],
            [MARK_ANIMUS, 1.0, 1.0, 0.0, 0.0, 90.0, 0.0, 0, 0, 0, 0, 0]]})
    return records


class MarkCrash(unittest.TestCase):
    def setUp(self):
        self.trace = self.write(mark_crash_pull())

    def write(self, records: list[dict]) -> Trace:
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        path = pathlib.Path(folder.name) / "603_7_general-vezax_1789500000.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in records) + "\n", encoding="utf-8")
        return Trace(path)

    def test_a_dodge_refused_as_dup_still_reads_the_marked_bots_walk(self):
        records = mark_crash_pull()
        for rec in records:
            if rec.get("e") == "move" and rec["g"] == MARKED:
                rec.update(ok=0, r="dup")
        row = gv.mark_crashes(self.write(records))[0]
        self.assertEqual(row["walk"], "spot")

    def test_only_a_crash_cast_inside_the_mark_is_a_case(self):
        rows = gv.mark_crashes(self.trace)
        self.assertEqual([(row["guid"], row["cast"], row["phase"], row["on"]) for row in rows],
                         [(MARKED, 2500, "animus", "R")])

    def test_group_ticks_are_the_leech_on_the_marked_bots_block(self):
        row = gv.mark_crashes(self.trace)[0]
        self.assertEqual((row["ticks"], row["group"], row["group_after"]), (3, 2, 1))

    def test_the_marked_bot_heads_for_its_arc_spot_and_its_blockmate_goes_the_other_way(self):
        row = gv.mark_crashes(self.trace)[0]
        self.assertEqual(row["walk"], "spot")
        self.assertEqual((row["with"], row["away"]), (0, 1))

    def test_a_crash_before_the_spawn_or_after_the_animus_left_is_not_its_phase(self):
        samples = gv.Samples(self.trace)
        self.assertEqual(gv.crash_phase(samples, MARK_ANIMUS, 2000, 1000), "pre")
        self.assertEqual(gv.crash_phase(samples, MARK_ANIMUS, 0, 30000), "post")
        self.assertEqual(gv.crash_phase(samples, None, None, 2500), "pre")


ARCANE = 9001
ROGUE = 9002
MENDER = 9003
BURST_ANIMUS = 4294969600


def burst_pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 603, "inst": 7, "diff": 1,
         "boss": "general-vezax", "roster": [
             {"g": ARCANE, "n": "Arcane", "r": "ranged", "c": "mage", "h": 0},
             {"g": ROGUE, "n": "Rogue", "r": "melee", "c": "rogue", "h": 0},
             {"g": MENDER, "n": "Mender", "r": "heal", "c": "priest", "h": 0}]},
        {"t": 0, "e": "pull", "boss": "general-vezax", "src": "bossstate"},
        {"t": 1, "e": "unit", "g": BOSS, "en": gv.NPC_VEZAX, "n": "General Vezax", "b": 1},
        {"t": 1, "e": "unit", "g": BURST_ANIMUS, "en": gv.NPC_SARONITE_ANIMUS, "n": "Saronite Animus",
         "mhp": 1000000},
        {"t": 500, "e": "note", "g": ARCANE, "k": gv.BURST_NOTE, "txt": "icy veins use 144"},
        {"t": 500, "e": "act", "g": ARCANE, "a": "icy veins", "rel": 1, "vd": "OK"},
        {"t": 1500, "e": "note", "g": ARCANE, "k": gv.BURST_NOTE, "txt": "offensive potion hold fight"},
        {"t": 2000, "e": "note", "g": ARCANE, "k": gv.BURST_NOTE, "txt": "mirror image hold 180"},
        {"t": 3000, "e": "veto", "g": ARCANE, "m": gv.BURST_HOLD, "a": "mirror image"},
        {"t": 3000, "e": "note", "g": ROGUE, "k": gv.BURST_NOTE, "txt": "adrenaline rush hold 180"},
        {"t": 10000, "e": "note", "g": ARCANE, "k": gv.BURST_NOTE, "txt": "mirror image wait 180"},
        {"t": 10500, "e": "veto", "g": ARCANE, "m": gv.BURST_HOLD, "a": "mirror image"},
        {"t": 10500, "e": "cast", "s": ARCANE, "sp": 12042, "tgt": BOSS, "ct": 0},
        {"t": 11000, "e": "act", "g": ARCANE, "a": "offensive potion", "rel": 1, "vd": "OK"},
        {"t": 11000, "e": "cast", "s": ARCANE, "sp": 53908, "tgt": ARCANE, "ct": 0},
        {"t": 12000, "e": "note", "g": ARCANE, "k": gv.BURST_NOTE, "txt": "mirror image animus 180"},
        {"t": 13000, "e": "act", "g": ARCANE, "a": "mirror image", "rel": 1, "vd": "OK"},
        {"t": 13000, "e": "cast", "s": ARCANE, "sp": 55342, "tgt": ARCANE, "ct": 0},
        {"t": 13500, "e": "cast", "s": MENDER, "sp": 10060, "tgt": ARCANE, "ct": 0},
        {"t": 20000, "e": "veto", "g": ARCANE, "m": gv.THREAT_CAP, "a": "arcane blast"},
        {"t": 41000, "e": "veto", "g": ARCANE, "m": gv.THREAT_CAP, "a": "arcane blast"},
        {"t": 41000, "e": "end", "out": "wipe"},
    ]
    for when in range(0, 42000, 1000):
        units = [[BOSS, 0.0, 0.0, 0.0, 0.0, 30.0, 0.0, 0, 0, 0, 0, 0],
                 [ARCANE, 0.0, 35.0, 0.0, 0.0, 100.0, 50.0, BOSS if when < 11000 else BURST_ANIMUS, 0, 0, 0, 0],
                 [ROGUE, 0.0, 5.0, 0.0, 0.0, 100.0 if when < 8000 else 0.0, 0.0, BOSS, 0, 0, 0, 0],
                 [MENDER, 0.0, 30.0, 0.0, 0.0, 100.0, 50.0, 0, 0, 0, 0, 0]]
        if when >= 10000:
            units.append([BURST_ANIMUS, 1.0, 1.0, 0.0, 0.0, 100.0 - (when - 10000) * 0.0012, 0.0, 0,
                          0, 0, 0, 0])
        records.append({"t": when, "e": "snap", "u": units})
    return records


class BurstView(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        path = pathlib.Path(folder.name) / "603_7_general-vezax_1789500000.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in burst_pull()) + "\n", encoding="utf-8")
        self.trace = Trace(path)

    def test_a_cooldown_back_only_out_of_combat_reads_none(self):
        decisions = gv.burst_decisions(self.trace)
        self.assertEqual(decisions[(ARCANE, "offensive potion")], [(1500, "hold", None)])
        self.assertEqual([call for _, call, _ in decisions[(ARCANE, "mirror image")]], ["hold", "wait", "animus"])

    def test_rows_skip_a_bot_dead_at_the_spawn_and_read_readiness_from_the_cooldown(self):
        rows = {row["action"]: row for row in gv.burst_rows(self.trace)["rows"]}
        self.assertEqual(sorted(rows), ["icy veins", "mirror image", "offensive potion"])
        self.assertEqual((rows["icy veins"]["ready"], rows["icy veins"]["back"]), (False, 144500))
        self.assertEqual((rows["mirror image"]["ready"], rows["mirror image"]["held"]), (True, 2000))
        self.assertEqual((rows["mirror image"]["first"], rows["mirror image"]["on"]), (13000, "animus"))
        self.assertEqual((rows["offensive potion"]["first"], rows["offensive potion"]["on"]), (11000, "animus"))

    def test_the_opening_is_the_animus_health_over_30_s_and_dps_casts_by_target(self):
        burst = gv.burst_rows(self.trace)
        opening = burst["opening"]
        self.assertAlmostEqual(opening["rate"], 1.2)
        self.assertAlmostEqual(opening["dps"], 12000.0)
        self.assertEqual(dict(opening["casts"]), {"vezax": 1, "animus": 2})
        self.assertEqual(opening["capped"], 1)
        self.assertEqual(dict(burst["vetoes"]), {"before": 1, "after": 1})
        self.assertEqual(burst["vezax"], 30.0)


SHIELD = 9101
TRAPPER = 9102
EMBER = 9103
CHAPLAIN = 9104
LEAD_ANIMUS = 4294969700


def lead_pull(joined: str | None, tank_dies: bool = False) -> list[dict]:
    """The Animus from 10 s: on Trapper, on Shield from 11 s, on Chaplain from 20 s to 23 s. Trapper,
    a hunter, switches at once, Ember at 17 s."""
    records = [
        {"e": "hdr", "v": 12, "ts": 1789500000000, "map": 603, "inst": 8, "diff": 1,
         "boss": "general-vezax", "roster": [
             {"g": SHIELD, "n": "Shield", "r": "tank", "c": 1, "h": 0},
             {"g": TRAPPER, "n": "Trapper", "r": "ranged", "c": gv.CLASS_HUNTER, "h": 0},
             {"g": EMBER, "n": "Ember", "r": "ranged", "c": 8, "h": 0},
             {"g": CHAPLAIN, "n": "Chaplain", "r": "heal", "c": 5, "h": 0}]},
        {"t": 0, "e": "pull", "boss": "general-vezax", "src": "bossstate"},
        {"t": 1, "e": "unit", "g": BOSS, "en": gv.NPC_VEZAX, "n": "General Vezax", "b": 1},
        {"t": 1, "e": "unit", "g": LEAD_ANIMUS, "en": gv.NPC_SARONITE_ANIMUS, "n": "Saronite Animus"},
        {"t": 5000, "e": "cast", "s": CHAPLAIN, "sp": gv.LUST_SPELLS[0], "tgt": CHAPLAIN, "ct": 0},
        {"t": 10500, "e": "act", "g": TRAPPER, "a": gv.ANIMUS_SWITCH, "rel": 1, "vd": "OK"},
        {"t": 16000, "e": "cast", "s": CHAPLAIN, "sp": gv.LUST_SPELLS[0], "tgt": CHAPLAIN, "ct": 0},
        {"t": 17000, "e": "act", "g": EMBER, "a": gv.ANIMUS_SWITCH, "rel": 1, "vd": "OK"},
        {"t": 30000, "e": "end", "out": "wipe"},
    ]
    if joined:
        records.append({"t": 17000, "e": "note", "g": SHIELD, "k": gv.JOIN_NOTE, "txt": joined})
    if tank_dies:
        records.append({"t": 22000, "e": "death", "g": SHIELD})
    for when in range(0, 31000, 1000):
        units = [[BOSS, 0.0, 0.0, 0.0, 0.0, 30.0, 0.0, SHIELD if when < 11000 else 0, 0, 0, 0, 0]]
        units += [[guid, 1.0, 1.0, 0.0, 0.0, 100.0, 50.0, 0, 0, 0, 0, 0]
                  for guid in (SHIELD, TRAPPER, EMBER, CHAPLAIN)]
        if when >= 10000:
            victim = TRAPPER if when < 11000 else CHAPLAIN if 20000 <= when < 23000 else SHIELD
            units.append([LEAD_ANIMUS, 1.0, 1.0, 0.0, 0.0, 90.0, 0.0, victim, 0, 0, 0, 0])
        records.append({"t": when, "e": "snap", "u": units})
    return records


class LeadView(unittest.TestCase):
    def trace_of(self, joined: str | None, tank_dies: bool = False) -> Trace:
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        path = pathlib.Path(folder.name) / "603_8_general-vezax_1789500000.ndjson"
        path.write_text("\n".join(json.dumps(rec) for rec in lead_pull(joined, tank_dies)) + "\n",
                        encoding="utf-8")
        return Trace(path)

    def shown(self, trace: Trace) -> str:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            gv.show_lead(trace)
        return out.getvalue()

    def test_the_raid_joins_on_the_first_dps_that_waits_and_not_on_the_hunter(self):
        lead = gv.animus_lead(self.trace_of("lead Shield 45000 Ember 9000"))
        self.assertEqual((lead["spawn"], lead["first"], lead["joined"]), (10000, 11000, 17000))
        self.assertEqual(lead["hold"], (11000, SHIELD))
        self.assertEqual((lead["stop"], lead["why"], lead["death"]), (30000, "end", None))

    def test_the_first_lust_counts_from_the_spawn_and_not_from_the_pull(self):
        self.assertEqual(gv.animus_lead(self.trace_of(None))["lust"], (16000, CHAPLAIN))

    def test_time_off_the_tanks_is_split_at_the_first_hold(self):
        lead = gv.animus_lead(self.trace_of(None))
        self.assertEqual(lead["before"], [(10000, 1000, TRAPPER)])
        self.assertEqual(lead["after"], [(20000, 3000, CHAPLAIN)])

    def test_time_off_the_tanks_stops_at_the_main_tanks_death(self):
        trace = self.trace_of(None, tank_dies=True)
        self.assertEqual(gv.animus_lead(trace)["after"], [(20000, 2000, CHAPLAIN)])
        self.assertIn("from then to the main tank's death: 2.0 s", self.shown(trace))

    def test_a_hold_broken_by_a_non_tank_starts_over(self):
        trace = self.trace_of(None)
        victims = gv.animus_victims(trace)
        self.assertIsNone(gv.tank_hold(trace, victims, 21000))
        self.assertEqual(gv.tank_hold(trace, victims, 25000), (23000, SHIELD))

    def test_the_threat_row_is_read_and_missed_when_absent(self):
        lead = gv.animus_lead(self.trace_of("cap Shield 45000 Ember 9000"))
        self.assertEqual(lead["threat"], {"t": 17000, "why": "cap", "holder": "Shield", "threat": 45000,
                                          "next": "Ember", "next threat": 9000})
        self.assertIn("Shield 45,000, the highest non-tank Ember 9,000, 20% of it",
                      self.shown(self.trace_of("lead Shield 45000 Ember 9000")))
        self.assertIn(f"no {gv.JOIN_NOTE} row", self.shown(self.trace_of(None)))


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_boss(self):
        trace = Trace(FULL)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            gv.show_banner(trace)
            for _, _, section in gv.SECTIONS:
                section(trace)
        self.assertIn("not a Vezax pull", out.getvalue())


if __name__ == "__main__":
    unittest.main()

"""Tests for the Lord Marrowgar reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic pull pins the duties, the storm anchors and stands, the spike rules, the Impaled spans, the
dodge counts and the cheat filter, and the shared v14 fixture shows every section reads empty on a trace that is not
Marrowgar.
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

from bosses import lord_marrowgar as lm  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL = BOTOBS / "fixtures" / "full-v14.ndjson"

WALL = 6100     # main tank, anchors at 180
ARROW = 6101    # hunter bait, anchors at 70
FEL = 6102      # warlock bait, on the stack, dies before the second storm
BULWARK = 6103  # off-tank, anchors at 180 beside the main tank
SHIV = 6104     # melee inside


def note(when: int, guid: int, key: str, value: str) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": value}


def pull(boss: str = "lord-marrowgar") -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1789900000000, "map": 631, "inst": 3, "diff": 1, "boss": boss,
         "cfg": {"cheats": "food,taxi,raid", "iccbuffs": 0},
         "roster": [{"g": guid, "n": name, "r": role, "c": "x", "h": 0}
                    for guid, name, role in ((WALL, "Wall", "tank"), (ARROW, "Arrow", "ranged"),
                                             (FEL, "Fel", "ranged"), (BULWARK, "Bulwark", "tank"),
                                             (SHIV, "Shiv", "melee"))]},
        {"t": 0, "e": "pull", "boss": boss, "src": "bossstate"},
        note(100, SHIV, lm.PHASE, "normal"),
        note(100, WALL, lm.DUTY, "1"),
        note(100, ARROW, lm.DUTY, "4"),
        note(100, FEL, lm.DUTY, "4"),
        note(100, BULWARK, lm.DUTY, "2"),
        note(100, SHIV, lm.DUTY, "3"),
        note(100, WALL, lm.ANCHOR, "1"),
        note(100, ARROW, lm.ANCHOR, "2"),
        note(100, BULWARK, lm.ANCHOR, "1"),
        note(200, ARROW, lm.PHASE, "normal"),
        note(300, SHIV, lm.STAND, "inner"),
        note(5000, ARROW, lm.DODGE, "move 7"),
        note(5600, ARROW, lm.DODGE, "hold"),
        note(6400, ARROW, lm.DODGE, "clear"),
        note(12000, ARROW, lm.DODGE, "tight"),
        note(12900, ARROW, lm.DODGE, "clear"),
        note(42000, ARROW, lm.PHASE, "stormcast"),
        note(42100, WALL, lm.STAND, "anchor"),
        note(42100, BULWARK, lm.STAND, "anchor"),
        note(42100, FEL, lm.STAND, "stack"),
        note(45000, ARROW, lm.PHASE, "bonestorm"),
        note(45050, ARROW, lm.STAND, "anchor"),
        note(65000, ARROW, lm.PHASE, "normal"),
        note(65100, WALL, lm.STAND, "tank"),
        note(65200, BULWARK, lm.STAND, "offtank"),
        note(70000, SHIV, lm.SPIKE, "melee"),
        note(70100, ARROW, lm.SPIKE, "far"),
        note(76000, SHIV, lm.SPIKE, "boss"),
        note(90000, FEL, lm.DUTY, "0"),
        note(132000, SHIV, lm.PHASE, "stormcast"),
        note(135000, SHIV, lm.PHASE, "bonestorm"),
        note(155000, SHIV, lm.PHASE, "normal"),
        {"t": 50000, "e": "cheat", "g": SHIV, "k": "lm.example", "n": 2},
        {"t": 60000, "e": "cheat", "g": SHIV, "k": "rf.nitro", "n": 1},
        {"e": "spell", "sp": 871, "n": "Shield Wall"},
        {"e": "spell", "sp": 498, "n": "Divine Protection"},
        {"e": "spell", "sp": 64205, "n": "Divine Sacrifice"},
        note(9500, WALL, lm.DEFENSIVE, "shield wall"),
        note(10200, WALL, lm.DEFENSIVE, "covered"),
        note(17000, WALL, lm.DEFENSIVE, "idle"),
        {"t": 10000, "e": "cast", "s": WALL, "sp": 871},
        note(10100, ARROW, lm.HUMAN_CALL, "Shield Wall"),
        note(44500, SHIV, lm.COVER, "2"),
        {"t": 44900, "e": "cast", "s": SHIV, "sp": 64205},
        note(75000, BULWARK, lm.DEFENSIVE, "divine protection"),
        {"t": 75300, "e": "cast", "s": BULWARK, "sp": 498},
        {"t": 100000, "e": "cast", "s": WALL, "sp": 871},
        {"t": 160000, "e": "end", "out": "kill"},
    ]


BOSS = 4294967396
SPIKE = 12884902536


def snap(when: int, *rows) -> dict:
    return {"t": when, "e": "snap",
            "u": [[guid, x, y, 42.0, 0.0, hp, 0.0, target, 0, 0, 0, 0, 0, 0.0] for guid, x, y, hp, target in rows]}


def slice_hit(when: int, victim: int, amount: int, absorbed: int = 0, overkill: int = 0) -> dict:
    return {"t": when, "e": "dmg", "s": BOSS, "d": victim, "sp": 70814, "a": amount, "ok": overkill, "sc": 1,
            "ab": absorbed, "rs": 0, "hp": 100.0}


def slice_pull() -> list[dict]:
    records = pull()[:-1]
    return records + [
        {"t": 1, "e": "unit", "g": BOSS, "en": lm.BOSS_ENTRY, "n": "Lord Marrowgar", "lvl": 83, "b": 1},
        {"t": 1, "e": "unit", "g": SPIKE, "en": 36619, "n": "Bone Spike"},
        note(100, BULWARK, lm.STAND, "offtank"),
        snap(10000, (BOSS, 0.0, 0.0, 100.0, WALL), (WALL, 14.0, 0.0, 100.0, BOSS), (BULWARK, 14.0, 2.0, 100.0, BOSS),
             (SHIV, -2.0, 0.0, 100.0, BOSS), (ARROW, -30.0, 0.0, 100.0, BOSS)),
        slice_hit(10050, WALL, 30000, 5000),
        slice_hit(10051, BULWARK, 30000),
        snap(10900, (BOSS, 0.0, 0.0, 100.0, WALL), (WALL, 14.0, 0.0, 100.0, BOSS), (BULWARK, 14.0, 8.0, 100.0, BOSS)),
        slice_hit(11000, WALL, 50000),
        snap(20000, (BOSS, 0.0, 0.0, 100.0, WALL), (WALL, 14.0, 0.0, 100.0, BOSS),
             (BULWARK, 8.0, 10.0, 100.0, SPIKE)),
        slice_hit(20020, WALL, 70000),
        slice_hit(20600, WALL, 20000),
        slice_hit(20601, BULWARK, 20000),
        slice_hit(21300, WALL, 60000, 0, 5000),
        {"t": 21300, "e": "death", "g": WALL, "killer": BOSS},
        snap(22000, (BOSS, 0.0, 0.0, 100.0, SHIV), (WALL, 14.0, 0.0, 0.0, 0)),
        slice_hit(22050, SHIV, 50000, 0, 20000),
        slice_hit(22052, ARROW, 40000),
        snap(22900, (BOSS, 0.0, 0.0, 100.0, BULWARK), (BULWARK, 8.0, 10.0, 100.0, BOSS)),
        slice_hit(23000, BULWARK, 40000),
        slice_hit(23001, ARROW, 20000, 0, 1),
        {"t": 160000, "e": "end", "out": "wipe"},
    ]


def recentre_pull() -> list[dict]:
    spot_x, spot_y = lm.BOSS_SPOT
    return pull()[:-1] + [
        {"t": 1, "e": "unit", "g": BOSS, "en": lm.BOSS_ENTRY, "n": "Lord Marrowgar", "lvl": 83, "b": 1},
        snap(0, (BOSS, spot_x, spot_y, 100.0, WALL)),
        snap(64000, (BOSS, spot_x + 20.0, spot_y, 100.0, WALL)),
        snap(70500, (BOSS, spot_x + 3.0, spot_y, 100.0, WALL)),
        note(65200, WALL, lm.STAND, "pull"),
        note(71000, WALL, lm.STAND, "tank"),
        note(74000, WALL, lm.STAND, "pull"),
        note(76000, WALL, lm.STAND, "tank"),
        slice_hit(74500, WALL, 30000),
        slice_hit(75500, WALL, 30000),
        slice_hit(80000, WALL, 30000),
        {"t": 76500, "e": "death", "g": SHIV, "killer": BOSS},
        {"t": 95000, "e": "death", "g": ARROW, "killer": BOSS},
        {"t": 160000, "e": "end", "out": "kill"},
    ]


MEND = 6105


def impale(when: int, victim: int, spike: int, removed: bool = False) -> dict:
    row = {"t": when, "e": "aura", "d": victim, "s": spike, "sp": lm.IMPALED, "dur": -1, "p": 0}
    if removed:
        row["r"] = 1
    return row


def impaled_pull() -> list[dict]:
    records = pull()[:-1]
    records[0]["roster"].append({"g": MEND, "n": "Mend", "r": "heal", "c": "x", "h": 0})
    return records + [
        impale(13000, MEND, SPIKE),
        impale(13000, SHIV, SPIKE + 1),
        impale(13000, 8589934595, SPIKE + 2),
        {"t": 13500, "e": "aura", "d": SHIV, "s": SHIV, "sp": 48160, "dur": 30000, "p": 0},
        impale(15500, MEND, SPIKE, removed=True),
        impale(17000, SHIV, SPIKE + 1, removed=True),
        impale(40000, ARROW, SPIKE + 3),
        {"t": 41000, "e": "death", "g": ARROW, "killer": SPIKE + 3},
        impale(158500, MEND, SPIKE + 4),
        {"t": 160000, "e": "end", "out": "kill"},
    ]


def load(records: list[dict]) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / f"631_3_{records[0]['boss']}_1789900000.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


class SyntheticPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(pull())

    def test_phases_merge_the_bots(self):
        self.assertEqual(lm.phase_steps(self.trace), [
            ("normal", 100, 42000), ("stormcast", 42000, 45000), ("bonestorm", 45000, 65000),
            ("normal", 65000, 132000), ("stormcast", 132000, 135000), ("bonestorm", 135000, 155000),
            ("normal", 155000, 160000)])

    def test_storms_are_the_spins_only(self):
        self.assertEqual(lm.storms(self.trace), [(45000, 65000), (135000, 155000)])

    def test_anchors_carry_over_without_a_new_row_and_share_a_slot(self):
        first, second = lm.storms(self.trace)
        self.assertEqual(list(lm.anchors(self.trace, *first).items()), [("180", {WALL, BULWARK}), ("70", {ARROW})])
        self.assertEqual(lm.anchors(self.trace, *second), {"180": {WALL, BULWARK}, "70": {ARROW}})

    def test_storm_stands_overlap_the_storm(self):
        first, second = lm.storms(self.trace)
        self.assertEqual(lm.storm_stands(self.trace, *first), {"anchor": {WALL, ARROW, BULWARK}, "inner": {SHIV},
                                                                   "stack": {FEL}})
        self.assertEqual(lm.storm_stands(self.trace, *second), {"anchor": {ARROW}, "inner": {SHIV}, "stack": {FEL}})

    def test_duties_name_the_numbers_and_skip_a_lost_one(self):
        self.assertEqual(lm.duties(self.trace), {"main tank": {WALL}, "off-tank": {BULWARK}, "bait": {ARROW, FEL},
                                                 "inside": {SHIV}})

    def test_spike_rules(self):
        self.assertEqual(lm.held_values(self.trace, lm.SPIKE), {"melee": {SHIV}, "far": {ARROW}, "boss": {SHIV}})

    def test_slice_windows_open_ten_seconds_into_a_phase_that_lasts_that_long(self):
        self.assertEqual(lm.slice_windows(self.trace), [10100, 75000])

    def test_defensives_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_defensives(self.trace)
        self.assertEqual(out.getvalue(), (
            "TANK DEFENSIVES\n"
            "  1  Bone Slice from 0:10.100\n"
            "      cast     Shield Wall Wall -0.1s\n"
            "      offered  Wall covered x1, Wall shield wall x1\n"
            "  2  Bone Slice from 1:15.000\n"
            "      cast     Divine Protection Bulwark +0.3s\n"
            "      offered  Bulwark divine protection x1\n"
            "  off the windows  Shield Wall Wall 1:40.000\n"
            "  calls to a human tank  Shield Wall 0:10.100\n"
            "\n"
            "  2 of 2 windows saw a tank button; a window opens 10 s into each normal phase\n"))

    def test_covers_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_covers(self.trace)
        self.assertEqual(out.getvalue(), (
            "STORM COVER\n"
            "  1  0:45.000 for 0:20.000\n"
            "      dealt    Shiv divine sacrifice\n"
            "      cast     Divine Sacrifice Shiv -0.1s\n"
            "  2  2:15.000 for 0:20.000\n"
            "      dealt    none\n"
            "      cast     none\n"))

    def test_phases_show_the_berserk_margin(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_phases(self.trace)
        self.assertIn("Berserk at 10:00.000, pull ended at 2:40.000: 7:20.000 to spare", out.getvalue())

    def test_dodges_count_branches_not_clear(self):
        self.assertEqual(lm.dodges(self.trace), {ARROW: {"move": 1, "hold": 1, "tight": 1}})

    def test_only_this_encounters_cheats(self):
        self.assertEqual([key for key, _ in lm.own_cheats(self.trace)], ["lm.example"])

    def test_storm_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_storms(self.trace)
        self.assertEqual(out.getvalue(), (
            "BONE STORMS\n"
            "  1  0:45.000 for 0:20.000  anchors 180: Bulwark, Wall; 70: Arrow\n"
            "       on the anchor: Arrow, Bulwark, Wall\n"
            "       on the inner: Shiv\n"
            "       on the stack: Fel\n"
            "  2  2:15.000 for 0:20.000  anchors 180: Bulwark, Wall; 70: Arrow\n"
            "       on the anchor: Arrow\n"
            "       on the inner: Shiv\n"
            "       on the stack: Fel\n"))


class Slices(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(slice_pull())

    def test_swings_group_the_rows_of_one_swing(self):
        self.assertEqual([(when, len(rows)) for when, rows in lm.swings(self.trace, BOSS)],
                         [(10050, 2), (11000, 1), (20020, 1), (20600, 2), (21300, 1), (22050, 2), (23000, 2)])

    def test_away_swings_carry_the_time_since_bone_slice_resumed(self):
        self.assertEqual([row[7] for row in lm.slice_report(self.trace)["away"]], [900, 9920, 11200, 12900])

    def test_a_swing_just_before_the_window_counts_toward_it(self):
        self.assertEqual(lm.since_resumed([10100, 75000], 9950), -150)
        self.assertIsNone(lm.since_resumed([10100, 75000], 8000))

    def test_slices_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_slices(self.trace)
        self.assertEqual(out.getvalue(), (
            "BONE SLICE\n"
            "  6 swings at a tank: the other tank within 5 yd 2, farther 3 (in Bone Slice's first 4 s 1, 0 with him "
            "within 8 yd of his spot; on a spike 2, holding no stand 0), dead 1\n"
            "    0:11.000 +0.9s  Wall took 50k; Bulwark 8.0 yd off, on him, stand offtank\n"
            "    0:20.020 +9.9s  Wall took 70k; Bulwark 11.7 yd off, on a spike, stand offtank\n"
            "    0:21.300 +11.2s  Wall took 60k; Bulwark 11.7 yd off, on a spike, stand offtank\n"
            "    0:23.000 +12.9s  Bulwark took 40k; no other tank alive\n"
            "  non-tanks hit beside a tank 1, killed 1\n"
            "  swings at a non-tank 1 (0 with every tank alive): 2 hits, 1 killed\n"
            "  first tank death  Wall 0:21.300 after 70k 20k 60k; Bulwark 11.7 yd off, on a spike, stand offtank\n"))

    def test_a_lone_swing_names_the_victims_walk_and_counts_him_on_his_spot(self):
        spot_x, spot_y = lm.BOSS_SPOT
        records = slice_pull()[:-1] + [
            note(10500, WALL, lm.WALK, "full"),
            snap(10950, (BOSS, spot_x, spot_y, 100.0, WALL)),
            snap(19000, (BOSS, 0.0, 0.0, 100.0, WALL)),
            {"t": 160000, "e": "end", "out": "wipe"},
        ]
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_slices(load(records))
        lines = out.getvalue().splitlines()
        self.assertIn("(in Bone Slice's first 4 s 1, 1 with him within 8 yd of his spot;", lines[1])
        self.assertEqual(lines[2], "    0:11.000 +0.9s  Wall took 50k, walk full; Bulwark 8.0 yd off, on him, stand offtank")
        self.assertEqual(lines[3], "    0:20.020 +9.9s  Wall took 70k, walk full; Bulwark 11.7 yd off, on a spike, "
                                   "stand offtank")

    def test_slices_in_the_summary(self):
        self.assertEqual(lm.SUMMARY, ("slices",))

    def test_no_boss_reads_empty(self):
        report = lm.slice_report(load(pull()))
        self.assertEqual((report["near"], report["away"], report["death"]), (0, [], None))


class Recentre(unittest.TestCase):
    def test_recentre_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_recentre(load(recentre_pull()))
        self.assertEqual(out.getvalue(), (
            "RECENTRE\n"
            "    normal from  off spot  off at slice  in pull  dead  pulls\n"
            "       0:00.100    0.0 yd        0.0 yd        0     0  none\n"
            "       1:05.000   20.0 yd        3.0 yd        2     1  +0.2s to +6.0s, +9.0s to +11.0s\n"
            "       2:35.000    3.0 yd             -        0     0  none\n"
            "  2 pull(s), 1 still open when Bone Slice resumed; 2 swing(s) landed during a pull\n"
            "  1 death(s) in the first 25 s of a phase\n"))

    def test_walks_short_of_the_pull_point_add_up_inside_the_pulls(self):
        records = recentre_pull()[:-1] + [
            note(60000, WALL, lm.WALK, "held"),
            note(65200, WALL, lm.WALK, "short"),
            note(66000, WALL, lm.WALK, "held"),
            note(68000, WALL, lm.WALK, "full"),
            note(71000, WALL, lm.WALK, "none"),
            note(74500, WALL, lm.WALK, "held"),
            note(75000, WALL, lm.WALK, "full"),
            {"t": 160000, "e": "end", "out": "kill"},
        ]
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_recentre(load(records))
        lines = out.getvalue().splitlines()
        self.assertEqual(lines[3], "       1:05.000   20.0 yd        3.0 yd        2     1  "
                                   "+0.2s to +6.0s held 2.0s, +9.0s to +11.0s held 0.5s")
        self.assertEqual(lines[-1], "  Coldflame on the pull point: walked short 0.8s, held 2.5s")

    def test_a_round_walk_standing_still_before_bone_slice_resumes_counts_until_it_parks(self):
        records = recentre_pull()[:-1] + [
            note(65150, WALL, lm.WALK, "short"),
            snap(65300, (WALL, 10.0, 0.0, 100.0, BOSS)),
            snap(65600, (WALL, 10.0, 0.0, 100.0, BOSS)),
            note(71500, WALL, lm.STAND, "round"),
            snap(71600, (WALL, 10.0, 0.0, 100.0, BOSS)),
            snap(71900, (WALL, 10.1, 0.0, 100.0, BOSS)),
            snap(72300, (WALL, 10.1, 0.1, 100.0, BOSS)),
            snap(72700, (WALL, 13.0, 0.0, 100.0, BOSS)),
            note(72700, WALL, lm.WALK, "none"),
            snap(73100, (WALL, 13.0, 0.0, 100.0, BOSS)),
            note(73500, WALL, lm.STAND, "tank"),
            {"t": 160000, "e": "end", "out": "kill"},
        ]
        rows = lm.recentres(load(records))
        self.assertEqual([row.stood for row in rows], [0, 700, 0])
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_recentre(load(records))
        lines = out.getvalue().splitlines()
        self.assertEqual(lines[3], "       1:05.000   20.0 yd        3.0 yd        2     1  "
                                   "+0.2s to +6.0s, +9.0s to +11.0s; stood 0.7s")
        self.assertEqual(lines[-2], "  main tank stood still on a round walk before Bone Slice resumed: "
                                    "0.7s, worst 0.7s from 1:05.000")

    def test_a_main_tank_waiting_for_the_off_tank_counts_as_waited_not_stood(self):
        records = recentre_pull()[:-1] + [
            note(71500, WALL, lm.STAND, "round"),
            note(71500, WALL, lm.WALK, "wait"),
            snap(71600, (WALL, 10.0, 0.0, 100.0, BOSS)),
            snap(71900, (WALL, 10.0, 0.0, 100.0, BOSS)),
            snap(72300, (WALL, 10.0, 0.1, 100.0, BOSS)),
            note(72700, WALL, lm.WALK, "full"),
            note(73500, WALL, lm.STAND, "tank"),
            note(74000, WALL, lm.WALK, "none"),
            {"t": 160000, "e": "end", "out": "kill"},
        ]
        rows = lm.recentres(load(records))
        self.assertEqual([(row.stood, row.waited) for row in rows], [(0, 0), (0, 1200), (0, 0)])
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_recentre(load(records))
        lines = out.getvalue().splitlines()
        self.assertEqual(lines[3], "       1:05.000   20.0 yd        3.0 yd        2     1  "
                                   "+0.2s to +6.0s, +9.0s to +11.0s; waited 1.2s")
        self.assertEqual(lines[-2], "  main tank waited for the off-tank: 1.2s, worst 1.2s from 1:05.000")

    def test_a_wait_ends_at_the_main_tanks_death(self):
        records = recentre_pull()[:-1] + [
            note(71500, WALL, lm.WALK, "wait"),
            {"t": 72000, "e": "death", "g": WALL, "killer": BOSS},
            {"t": 160000, "e": "end", "out": "kill"},
        ]
        self.assertEqual([row.waited for row in lm.recentres(load(records))], [0, 500, 0])

    def test_time_off_his_spot_counts_from_bone_slice_resuming_to_the_phases_end(self):
        spot_x, spot_y = lm.BOSS_SPOT
        records = recentre_pull()[:-1] + [
            snap(77000, (BOSS, spot_x + 12.0, spot_y, 100.0, WALL)),
            snap(80000, (BOSS, spot_x + 2.0, spot_y, 100.0, WALL)),
            snap(140000, (BOSS, spot_x + 9.0, spot_y, 100.0, WALL)),
            {"t": 160000, "e": "end", "out": "kill"},
        ]
        rows = lm.recentres(load(records))
        self.assertEqual([row.off_after for row in rows], [0, 3000, 0])
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_recentre(load(records))
        lines = out.getvalue().splitlines()
        self.assertEqual(lines[3], "       1:05.000   20.0 yd        3.0 yd        2     1  "
                                   "+0.2s to +6.0s, +9.0s to +11.0s; off 3.0s")
        self.assertEqual(lines[-1], "  he was over 8 yd off his spot after Bone Slice resumed: 3.0s, worst 3.0s "
                                    "from 1:05.000")

    def test_no_boss_reads_empty(self):
        self.assertEqual(lm.recentres(load(pull())), [])


class Impaled(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(impaled_pull())

    def test_spans_end_on_removal_death_or_pull_end(self):
        self.assertEqual(lm.impaled(self.trace), [(SHIV, 13000, 17000), (MEND, 13000, 15500), (ARROW, 40000, 41000),
                                                  (MEND, 158500, 160000)])

    def test_impaled_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_impaled(self.trace)
        self.assertEqual(out.getvalue(), (
            "IMPALED\n"
            "  healers  2 spans, median 2.0s, total 4.0s, longest 2.5s\n"
            "  others   2 spans, median 2.5s, total 5.0s, longest 4.0s\n"
            "    0:13.000  Mend 2.5s\n"
            "    2:38.500  Mend 1.5s\n"))

    def test_nobody_impaled(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_impaled(load(pull()))
        self.assertEqual(out.getvalue(), "IMPALED\n  nobody was Impaled\n")


def melee(when: int, victim: int, amount: int, absorbed: int = 0) -> dict:
    return {"t": when, "e": "dmg", "s": BOSS, "d": victim, "sp": 0, "a": amount, "ok": 0, "sc": 1, "ab": absorbed,
            "rs": 0, "hp": 100.0}


def stance_pull(classes: dict[int, int]) -> list[dict]:
    records = pull()[:-1]
    for member in records[0]["roster"]:
        member["c"] = classes.get(member["g"], 2)
    return records + [
        {"t": 1, "e": "unit", "g": BOSS, "en": lm.BOSS_ENTRY, "n": "Lord Marrowgar", "lvl": 83, "b": 1},
        {"t": -5000, "e": "aura", "d": BULWARK, "s": BULWARK, "sp": 9634, "dur": -1},
        melee(1300, WALL, 28000),
        melee(3600, WALL, 29000, 1000),
        melee(3700, BULWARK, 20000),
        {"t": 6300, "e": "death", "g": WALL, "killer": BOSS, "auras": [[48162, 1, 100, SHIV, -1, 6300, 1]]},
        {"t": 6900, "e": "aura", "d": WALL, "s": WALL, "sp": 71, "dur": -1},
        melee(7500, WALL, 25000),
        {"t": 160000, "e": "end", "out": "kill"},
    ]


class Stance(unittest.TestCase):
    def test_stance_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_stance(load(stance_pull({WALL: 1, BULWARK: 11})))
        self.assertEqual(out.getvalue(), (
            "TANK STANCE\n"
            "  Wall         main tank  died 0:06.300 out of stance or form, after 2 plain swing(s), 58k; "
            "Defensive Stance from 0:06.900\n"
            "  Bulwark      off-tank   gained none in the pull\n"))

    def test_a_gain_before_any_death_counts_the_swings_before_it(self):
        records = stance_pull({WALL: 1})
        records.insert(-1, {"t": 3000, "e": "aura", "d": WALL, "s": WALL, "sp": 71, "dur": -1})
        self.assertEqual(lm.tank_forms(load(records)), [lm.TankForm(WALL, "main tank", (3000, "Defensive Stance"),
                                                                    6300, [28000])])

    def test_tanks_without_a_form_are_skipped(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_stance(load(stance_pull({})))
        self.assertEqual(out.getvalue(), "TANK STANCE\n  no warrior or druid tank\n")


def tricks(when: int, target: int, rogue: int, removed: bool = False) -> dict:
    row = {"t": when, "e": "aura", "d": target, "s": rogue, "sp": lm.TRICKS_BUFF, "dur": 6000, "p": 0}
    if removed:
        row["r"] = 1
    return row


def brake_pull() -> list[dict]:
    records = pull()[:-1]
    return records + [
        {"t": 1, "e": "unit", "g": BOSS, "en": lm.BOSS_ENTRY, "n": "Lord Marrowgar", "lvl": 83, "b": 1},
        tricks(1400, SHIV, 9001),
        tricks(1410, SHIV, 9001, removed=True),
        tricks(1420, SHIV, 9001),
        tricks(1500, SHIV, 9002),
        tricks(7420, SHIV, 9001, removed=True),
        tricks(7500, SHIV, 9002, removed=True),
        tricks(31000, WALL, 9001),
        tricks(37000, WALL, 9001, removed=True),
        tricks(62000, SHIV, 9001),
        tricks(68000, SHIV, 9001, removed=True),
        note(14000, SHIV, lm.BRAKE, "1"),
        note(16500, SHIV, lm.BRAKE, "0"),
        note(30000, SHIV, lm.BRAKE, "1"),
        note(31000, SHIV, lm.BRAKE, "0"),
        note(20000, ARROW, lm.BRAKE, "1"),
        note(20500, ARROW, lm.BRAKE, "0"),
        snap(18000, (BOSS, 0.0, 0.0, 100.0, SHIV), (WALL, 14.0, 0.0, 100.0, BOSS),
             (BULWARK, 14.0, 2.0, 100.0, BOSS), (SHIV, -2.0, 0.0, 100.0, BOSS)),
        slice_hit(18050, SHIV, 50000, 0, 20000),
        slice_hit(18051, FEL, 30000),
        {"t": 40000, "e": "death", "g": WALL, "killer": BOSS},
        snap(41000, (BOSS, 0.0, 0.0, 100.0, ARROW), (WALL, 14.0, 0.0, 0.0, 0)),
        slice_hit(41050, ARROW, 50000),
        {"t": 160000, "e": "end", "out": "wipe"},
    ]


class Brake(unittest.TestCase):
    def test_brake_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_brake(load(brake_pull()))
        self.assertEqual(out.getvalue(), (
            "THREAT BRAKE\n"
            "  held  Shiv 2x 3.5s, Arrow 1x 0.5s\n"
            "  Tricks of the Trade on a non-tank: 2  0:01.400 Shiv, 1:02.000 Shiv\n"
            "  swings at a non-tank with every tank alive: 1\n"
            "    0:18.050  Shiv (melee) 2 hit(s), 1 killed\n"))

    def test_nobody_held(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_brake(load(pull()))
        self.assertEqual(out.getvalue(), (
            "THREAT BRAKE\n"
            "  no damage dealer held\n"
            "  Tricks of the Trade on a non-tank: 0\n"
            "  swings at a non-tank with every tank alive: 0\n"))


COLDFLAME_NPC = 12884902600
LIGHT = 6106    # holy paladin inside


def coldflame(when: int, victim: int, amount: int, resisted: int = 0) -> dict:
    return {"t": when, "e": "dmg", "s": COLDFLAME_NPC, "d": victim, "sp": 70823, "a": amount, "ok": 0, "sc": 16,
            "ab": 0, "rs": resisted, "hp": 100.0}


def guide_pull() -> list[dict]:
    records = pull()[:-1]
    classes = {WALL: 1, ARROW: 3, FEL: 9, BULWARK: 2, SHIV: 4}
    for member in records[0]["roster"]:
        member["c"] = classes[member["g"]]
    records[0]["roster"].append({"g": MEND, "n": "Mend", "r": "heal", "c": 5, "h": 0})
    records[0]["roster"].append({"g": LIGHT, "n": "Light", "r": "heal", "c": 2, "h": 0})
    spot_x, spot_y = lm.BOSS_SPOT
    tank_x, tank_y = lm.anchor("ICC_LM_TANK_SPOT")[:2]
    return records + [
        {"t": 1, "e": "unit", "g": BOSS, "en": lm.BOSS_ENTRY, "n": "Lord Marrowgar", "lvl": 83, "b": 1},
        {"e": "spell", "sp": 32182, "n": "Heroism"},
        {"e": "spell", "sp": 64843, "n": "Divine Hymn"},
        {"e": "spell", "sp": 48173, "n": "Desperate Prayer"},
        {"e": "spell", "sp": 31884, "n": "Avenging Wrath"},
        {"t": 0, "e": "aura", "d": SHIV, "s": BULWARK, "sp": 48945, "dur": -1, "p": 0},
        note(100, LIGHT, lm.DUTY, "3"),
        snap(5500, (BOSS, spot_x, spot_y, 100.0, WALL), (WALL, tank_x + 1.0, tank_y, 100.0, BOSS),
             (BULWARK, tank_x + 1.0, tank_y + 2.0, 100.0, BOSS), (SHIV, spot_x - 2.0, spot_y, 100.0, BOSS),
             (MEND, spot_x - 3.0, spot_y, 100.0, 0), (ARROW, spot_x - 30.0, spot_y, 100.0, BOSS)),
        {"t": 6000, "e": "cast", "s": MEND, "sp": 32182},
        impale(13000, MEND, SPIKE),
        impale(13000, SHIV, SPIKE + 1),
        coldflame(14000, SHIV, 6000),
        impale(15500, MEND, SPIKE, removed=True),
        impale(17000, SHIV, SPIKE + 1, removed=True),
        slice_hit(20000, WALL, 30000),
        slice_hit(20001, BULWARK, 30000),
        coldflame(30000, SHIV, 6000, 2000),
        snap(31000, (SHIV, spot_x - 20.0, spot_y, 100.0, BOSS)),
        coldflame(32000, SHIV, 6000),
        coldflame(33000, ARROW, 8000),
        {"t": 44000, "e": "aura", "d": ARROW, "s": ARROW, "sp": lm.DETERRENCE, "dur": 5000, "p": 0},
        {"t": 45500, "e": "cast", "s": LIGHT, "sp": 31884},
        snap(46000, (BOSS, spot_x - 28.0, spot_y, 100.0, 0)),
        {"t": 46000, "e": "dmg", "s": BOSS, "d": ARROW, "sp": 69075, "a": 4000, "ok": 0, "sc": 1, "ab": 0, "rs": 0,
         "hp": 100.0},
        note(49000, MEND, lm.PERSONAL, "Desperate Prayer"),
        {"t": 49000, "e": "cast", "s": MEND, "sp": 48173},
        {"t": 49000, "e": "aura", "d": ARROW, "s": ARROW, "sp": lm.DETERRENCE, "r": 1},
        snap(50000, (MEND, spot_x - 3.0, spot_y, 20.0, 0)),
        {"t": 50000, "e": "dmg", "s": BOSS, "d": ARROW, "sp": 69075, "a": 6000, "ok": 0, "sc": 1, "ab": 0, "rs": 0,
         "hp": 100.0},
        {"t": 52000, "e": "cast", "s": BULWARK, "sp": 64205},
        {"t": 58000, "e": "cast", "s": MEND, "sp": 64843},
        snap(70000, (BOSS, spot_x + 3.0, spot_y, 100.0, WALL)),
        snap(136000, (BOSS, spot_x - 28.0, spot_y, 100.0, 0)),
        note(139000, SHIV, lm.PERSONAL, "none"),
        snap(140000, (SHIV, spot_x - 2.0, spot_y, 10.0, BOSS)),
        {"t": 160000, "e": "end", "out": "kill"},
    ]


class Guide(unittest.TestCase):
    def test_guide_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_guide(load(guide_pull()))
        lines = out.getvalue().splitlines()
        self.assertEqual(lines[0], "GUIDE")
        self.assertEqual([line[:23] for line in lines[1:]], [
            "  heroism         PASS ",
            "  slice shared    PASS ",
            "  slice clear     PASS ",
            "  stack inside    FAIL ",
            "  baits at range  PASS ",
            "  frost aura      FAIL ",
            "  spikes          PASS ",
            "  healer spikes   PASS ",
            "  hunter soaks    PASS ",
            "  deterrence      FAIL ",
            "  storm covers    PASS ",
            "  storm wrath     PASS ",
            "  personal saves  FAIL ",
            "  back on spot    PASS "])
        self.assertTrue(lines[1].startswith("  heroism         PASS  Heroism 0:06.000, main tank 1.0 yd off its spot  "
                                            "[from 5 s with the main tank within 3 yd of its spot, or from 15 s]"))

    def test_guide_values(self):
        values = {line.tactic: line.value for line in lm.guide_lines(load(guide_pull()))}
        self.assertEqual(values, {
            "heroism": "Heroism 0:06.000, main tank 1.0 yd off its spot",
            "slice shared": "1 of 1",
            "slice clear": "0 non-tank hit(s), 0 killed",
            "stack inside": "1 tick(s) on 1 bot(s)",
            "baits at range": "2",
            "frost aura": "2 of 3 ticks under it, 9% resisted",
            "spikes": "median 3.2s over 2",
            "healer spikes": "healers 2.5s, others 4.0s",
            "hunter soaks": "1: 1 of 1 with 1 alive; 2: 1 of 1 with 1 alive",
            "deterrence": "1 of 2 soak storms, 1 tick(s) under it",
            "storm covers": "1: up as it lands, 2 cast, 13.0s of 20.0s from +7.0s; 2: none, nothing ready",
            "storm wrath": "1 of 1",
            "personal saves": "1 of 2 cast, 1 offered, 0 unoffered",
            "back on spot": "worst 3.0 yd over 2"})

    def test_a_pull_that_never_met_a_tactic_reads_not_applicable(self):
        verdicts = {line.tactic: line.verdict for line in lm.guide_lines(load(pull()))}
        self.assertEqual([tactic for tactic, outcome in verdicts.items() if outcome == lm.NONE], [
            "heroism", "slice shared", "slice clear", "stack inside", "frost aura", "spikes", "healer spikes",
            "deterrence", "storm wrath", "personal saves", "back on spot"])

    def test_heroism_takes_the_main_tank_sample_nearest_its_spot_around_the_cast(self):
        tank_x, tank_y = lm.anchor("ICC_LM_TANK_SPOT")[:2]
        records = guide_pull()
        early = next(index for index, rec in enumerate(records) if rec.get("e") == "snap" and rec["t"] == 5500)
        for row in records[early]["u"]:
            if row[0] == WALL:
                row[1] = tank_x + 4.5
        records.insert(early + 1, snap(6100, (WALL, tank_x + 1.0, tank_y, 100.0, BOSS)))
        line = lm.guide_heroism(load(records))
        self.assertEqual((line.value, line.verdict), ("Heroism 0:06.000, main tank 1.0 yd off its spot", lm.PASS))

    def test_deterrence_skips_a_storm_he_never_reached_the_hunter_in(self):
        records = [rec for rec in guide_pull() if not (rec.get("e") == "snap" and rec["t"] == 136000)]
        line = lm.guide_deterrence(load(records))
        self.assertEqual((line.value, line.verdict), ("1 of 1 soak storms, 1 tick(s) under it", lm.PASS))

    def test_deterrence_skips_a_storm_it_was_still_on_cooldown_for(self):
        records = [rec for rec in guide_pull() if not (rec.get("e") == "aura" and rec.get("sp") == lm.DETERRENCE)]
        records += [{"t": 47000, "e": "aura", "d": ARROW, "s": ARROW, "sp": lm.DETERRENCE, "dur": 5000, "p": 0},
                    {"t": 52000, "e": "aura", "d": ARROW, "s": ARROW, "sp": lm.DETERRENCE, "r": 1}]
        line = lm.guide_deterrence(load(records))
        self.assertEqual((line.value, line.verdict), ("1 of 1 soak storms, 1 tick(s) under it", lm.PASS))

    def test_deterrence_skips_a_storm_the_hunter_spent_on_a_spike(self):
        records = guide_pull()
        records.insert(-1, impale(135500, ARROW, SPIKE + 2))
        records.insert(-1, impale(137000, ARROW, SPIKE + 2, removed=True))
        line = lm.guide_deterrence(load(records))
        self.assertEqual((line.value, line.verdict), ("1 of 1 soak storms, 1 tick(s) under it", lm.PASS))

    def test_storm_covers_fail_a_bare_storm_a_cover_was_ready_for(self):
        records = guide_pull()
        records.insert(-1, {"e": "spell", "sp": 31821, "n": "Aura Mastery"})
        records.insert(-1, {"t": 10000, "e": "cast", "s": LIGHT, "sp": 31821})
        line = lm.guide_covers(load(records))
        self.assertEqual((line.value, line.verdict), ("1: up as it lands, 2 cast, 13.0s of 20.0s from +7.0s; 2: none", lm.FAIL))

    def test_storm_covers_fail_a_pull_that_cast_none(self):
        records = [rec for rec in guide_pull()
                   if not (rec.get("e") == "cast" and rec.get("sp") in (64205, 64843))]
        line = lm.guide_covers(load(records))
        self.assertEqual((line.value, line.verdict), ("1: none; 2: none", lm.FAIL))

    def test_storm_covers_skip_a_bare_storm_the_pull_ended_in(self):
        records = guide_pull()
        records.insert(-1, {"e": "spell", "sp": 31821, "n": "Aura Mastery"})
        records.insert(-1, {"t": 10000, "e": "cast", "s": LIGHT, "sp": 31821})
        records[-1]["t"] = 145000
        line = lm.guide_covers(load(records))
        self.assertEqual((line.value, line.verdict),
                         ("1: up as it lands, 2 cast, 13.0s of 20.0s from +7.0s; 2: none, the pull ended in it",
                          lm.PASS))

    def test_storm_covers_pass_a_storm_with_only_the_landing_one_and_nothing_else_ready(self):
        records = [rec for rec in guide_pull()
                   if not (rec.get("e") == "cast" and (rec.get("sp") == 64843 or rec["t"] == 52000))]
        line = lm.guide_covers(load(records))
        self.assertEqual((line.value, line.verdict),
                         ("1: up as it lands, none, nothing ready; 2: none, nothing ready", lm.PASS))

    def test_a_personal_save_offered_but_never_cast_does_not_count(self):
        records = [rec for rec in guide_pull() if not (rec.get("e") == "cast" and rec.get("sp") == 48173)]
        line = lm.guide_personal(load(records))
        self.assertEqual((line.value, line.verdict), ("0 of 2 cast, 1 offered, 0 unoffered", lm.FAIL))

    def test_a_bot_low_only_on_a_spike_needs_no_personal_save(self):
        records = guide_pull()
        records.insert(-1, impale(139500, SHIV, SPIKE + 5))
        records.insert(-1, impale(141000, SHIV, SPIKE + 5, removed=True))
        line = lm.guide_personal(load(records))
        self.assertEqual((line.value, line.verdict), ("1 of 1 cast, 1 offered, 0 unoffered", lm.PASS))

    def test_an_unoffered_save_of_its_own_counts(self):
        records = guide_pull()
        records.insert(-1, {"e": "spell", "sp": 47875, "n": "Master Healthstone"})
        records.insert(-1, {"t": 141500, "e": "cast", "s": SHIV, "sp": 47875, "tgt": 0})
        line = lm.guide_personal(load(records))
        self.assertEqual((line.value, line.verdict), ("2 of 2 cast, 1 offered, 1 unoffered", lm.PASS))

    def test_a_save_on_another_triggered_or_late_does_not_count(self):
        records = guide_pull()
        records.insert(-1, {"e": "spell", "sp": 48788, "n": "Lay on Hands"})
        records.insert(-1, {"e": "spell", "sp": 20236, "n": "Lay on Hands"})
        records.insert(-1, {"e": "spell", "sp": 47875, "n": "Master Healthstone"})
        records.insert(-1, {"t": 140500, "e": "cast", "s": SHIV, "sp": 48788, "tgt": MEND})
        records.insert(-1, {"t": 140500, "e": "cast", "s": SHIV, "sp": 20236, "tgt": SHIV, "tr": 1})
        records.insert(-1, {"t": 142500, "e": "cast", "s": SHIV, "sp": 47875, "tgt": 0})
        line = lm.guide_personal(load(records))
        self.assertEqual((line.value, line.verdict), ("1 of 2 cast, 1 offered, 0 unoffered", lm.FAIL))

    def test_a_tick_on_a_spike_needs_no_frost_aura(self):
        records = guide_pull()
        records.insert(-1, impale(32500, ARROW, SPIKE + 6))
        records.insert(-1, impale(34000, ARROW, SPIKE + 6, removed=True))
        line = lm.guide_frost(load(records))
        self.assertEqual((line.value, line.verdict), ("2 of 2 ticks under it, 14% resisted", lm.PASS))

    def test_storm_wrath_fails_a_storm_the_paladin_had_it_ready_for(self):
        records = [rec for rec in guide_pull() if not (rec.get("e") == "cast" and rec.get("sp") == 31884)]
        line = lm.guide_wrath(load(records))
        self.assertEqual((line.value, line.verdict), ("0 of 2", lm.FAIL))

    def test_two_baits_at_every_size_and_a_third_only_for_a_third_hunter(self):
        for diff in (0, 1):
            records = guide_pull()
            records[0]["diff"] = diff
            self.assertEqual(lm.guide_baits(load(records)).verdict, lm.PASS)
            records.insert(-1, note(150, SHIV, lm.DUTY, "4"))
            self.assertEqual(lm.guide_baits(load(records)).verdict, lm.FAIL)
            for member in records[0]["roster"]:
                if member["g"] in (ARROW, FEL, SHIV):
                    member["c"] = lm.HUNTER
            self.assertEqual(lm.guide_baits(load(records)).verdict, lm.PASS)

    def test_guide_stays_out_of_the_summary(self):
        self.assertNotIn("guide", lm.SUMMARY)


def pace_pull() -> list[dict]:
    spot_x, spot_y = lm.BOSS_SPOT
    records = pull()[:-1] + [
        {"t": 1, "e": "unit", "g": BOSS, "en": lm.BOSS_ENTRY, "n": "Lord Marrowgar", "lvl": 83, "b": 1},
        note(100, MEND, lm.DUTY, "3"),
        snap(31000, (BOSS, spot_x, spot_y, 100.0, WALL), (SHIV, spot_x, spot_y, 100.0, BOSS)),
        snap(32000, (BOSS, spot_x, spot_y, 100.0, WALL), (SHIV, spot_x + 6.0, spot_y, 100.0, BOSS)),
        snap(45500, (BOSS, spot_x, spot_y, 100.0, 0), (SHIV, spot_x, spot_y, 100.0, BOSS),
             (MEND, spot_x, spot_y, 30.0, 0)),
        snap(46500, (BOSS, spot_x + 20.0, spot_y, 100.0, 0), (SHIV, spot_x, spot_y, 90.0, BOSS)),
        snap(49000, (BOSS, spot_x + 34.0, spot_y, 100.0, 0), (SHIV, spot_x, spot_y, 90.0, BOSS),
             (MEND, spot_x + 12.0, spot_y, 90.0, 0), (ARROW, spot_x, spot_y + 20.0, 90.0, BOSS)),
        snap(66000, (BOSS, spot_x, spot_y, 100.0, WALL), (ARROW, spot_x, spot_y + 20.0, 90.0, BOSS)),
        snap(67000, (BOSS, spot_x, spot_y, 100.0, WALL), (ARROW, spot_x, spot_y + 31.0, 90.0, BOSS)),
        {"t": 20000, "e": "move", "g": SHIV, "x": 0.0, "y": 0.0, "z": 42.0, "ok": 1, "by": lm.SET_BEHIND},
        {"t": 21000, "e": "move", "g": SHIV, "x": 0.0, "y": 0.0, "z": 42.0, "ok": 1, "by": "reach melee"},
        {"t": 22000, "e": "move", "g": WALL, "x": 0.0, "y": 0.0, "z": 42.0, "ok": 1, "by": lm.SET_BEHIND},
        {"t": 160000, "e": "end", "out": "kill"},
    ]
    records[0]["roster"].append({"g": MEND, "n": "Mend", "r": "heal", "c": "x", "h": 0})
    for when, z in ((70000, 30.0), (71000, 20.0), (80000, 10.0), (81000, 42.0)):
        fallen = snap(when, (ARROW, spot_x, spot_y + 31.0, 90.0, BOSS))
        fallen["u"][0][3] = z
        records.insert(-1, fallen)
    return records


class PaceView(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.row = lm.pace(load(pace_pull()))

    def test_melee_reach_counts_his_distance_and_who_left_the_inside(self):
        first, second = self.row.storms
        self.assertEqual((first.reached, first.seen, first.outside), (2, 3, {MEND}))
        self.assertEqual((second.seen, second.outside), (0, set()))

    def test_the_landing_names_the_cover_up_and_the_lowest_health(self):
        first, second = self.row.storms
        self.assertEqual(first.covers, [(44900, "Divine Sacrifice")])
        self.assertEqual(second.covers, [])
        self.assertEqual(first.low, {SHIV: 90.0, MEND: 30.0})

    def test_falls_merge_samples_close_together(self):
        self.assertEqual(self.row.falls, [(ARROW, 70000, 71000), (ARROW, 80000, 80000)])

    def test_walking_is_split_by_phase_and_set_behind_counts_inside_bots_only(self):
        self.assertAlmostEqual(self.row.walked["between"], 6.0)
        self.assertAlmostEqual(self.row.walked["after"], 11.0)
        self.assertEqual((self.row.behind, self.row.baits), (1, {ARROW, FEL}))

    def test_pace_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lm.show_pace(load(pace_pull()))
        lines = out.getvalue().splitlines()
        self.assertEqual(lines[1:3], [
            "  storm 1 0:45.000  melee in his reach 67% of it; off the inside: Mend",
            "    as it lands  up: Divine Sacrifice -0.1s; lowest bot 30%, 1 under 35%"])
        self.assertEqual(lines[-1], "  set behind moved inside bots 1 time(s)")


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_boss(self):
        for trace in (Trace(FULL), load(pull(boss="lady-deathwhisper"))):
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                lm.show_banner(trace)
                for _, _, section in lm.SECTIONS:
                    section(trace)
            self.assertIn("not a Lord Marrowgar pull", out.getvalue())
            self.assertNotIn("anchors", out.getvalue())


if __name__ == "__main__":
    unittest.main()

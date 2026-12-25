"""Tests for the Obsidian Sanctum readers: Sartharion and the three drakes pulled alone.

    python -m unittest discover -s tools/botobs/tests

A synthetic probed pull per encounter pins what each section reads off the probes, one with no probe
pins the missing-probes line, and the shared fixture shows every reader refuses another boss's trace
rather than raising.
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

from bosses import obsidian_sanctum as os_common  # noqa: E402
from bosses import sartharion, shadron, tenebron, vesperon  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL = BOTOBS / "fixtures" / "full-v13.ndjson"

BOSS = 4294968600
DRAKE = 4294968601
TANK = 8001
OFFTANK = 8002
ROGUE = 8003
MAGE = 8004
PRIEST = 8005
WARLOCK = 8006
BEAR = 8007


def header(boss: str) -> dict:
    return {"e": "hdr", "v": 13, "ts": 1792000000000, "map": 615, "inst": 9, "diff": 1, "boss": boss,
            "roster": [
                {"g": TANK, "n": "Bulwark", "r": "tank", "c": "warrior", "h": 0},
                {"g": OFFTANK, "n": "Aegis", "r": "tank", "c": "paladin", "h": 0},
                {"g": ROGUE, "n": "Shiv", "r": "melee", "c": "rogue", "h": 0},
                {"g": MAGE, "n": "Frost", "r": "ranged", "c": "mage", "h": 0},
                {"g": PRIEST, "n": "Mend", "r": "heal", "c": "priest", "h": 0},
                {"g": WARLOCK, "n": "Shade", "r": "ranged", "c": "warlock", "h": 0}]}


def note(when: int, guid: int, key: str, text: str) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": text}


def move(when: int, guid: int, action: str) -> dict:
    return {"t": when, "e": "move", "g": guid, "k": "point", "x": 3247.0, "y": 536.0, "z": 58.9, "ok": 1,
            "r": "", "by": action, "pr": "combat"}


def aura(when: int, guid: int, spell: int, removed: bool = False) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": guid, "sp": spell, "r": 1 if removed else 0, "dur": -1, "p": 0}


def snap(when: int, victim: int) -> dict:
    return {"t": when, "e": "snap", "u": [[BOSS, 3228.5, 504.7, 58.6, 1.5, 90.0, 0.0, victim]]}


def drake_snap(when: int, victim: int) -> dict:
    return {"t": when, "e": "snap", "u": [[DRAKE, 3254.0, 538.0, 58.0, 0.0, 70.0, 0.0, victim],
                                          [OFFTANK, 3266.0, 561.0, 58.0, 0.0, 100.0, 60.0, DRAKE]]}


def breath(when: int, victim: int) -> dict:
    return {"t": when, "e": "dmg", "s": DRAKE, "d": victim, "sp": 59126, "a": 17000, "hp": 100.0}


def flame(when: int, victim: int) -> dict:
    return {"t": when, "e": "dmg", "s": BOSS, "d": victim, "sp": 58956, "a": 20000, "hp": 100.0}


def pull(boss: str, entry: int, name: str, extra: list[dict], out: str = "kill") -> list[dict]:
    return [
        header(boss),
        {"t": 0, "e": "pull", "boss": boss, "src": "engage"},
        {"t": 1, "e": "unit", "g": BOSS, "en": entry, "n": name, "b": 1},
        *extra,
        {"t": 90000, "e": "end", "out": out},
    ]


def sartharion_pull() -> list[dict]:
    return pull("sartharion", 28860, "Sartharion", [
        note(0, 0, sartharion.DRAG_DONE_KEY, "0"),
        note(0, 0, sartharion.BURST_KEY, "0"),
        note(0, TANK, sartharion.TANK_WINDOW_KEY, "none"),
        note(20500, TANK, sartharion.TANK_WINDOW_KEY, "gift"),
        note(23000, TANK, sartharion.TANK_WINDOW_KEY, "none"),
        note(24000, TANK, sartharion.TANK_WINDOW_KEY, "gift"),
        note(26000, TANK, sartharion.TANK_WINDOW_KEY, "none"),
        note(30000, TANK, sartharion.TANK_WINDOW_KEY, "torment"),
        note(34000, TANK, sartharion.TANK_WINDOW_KEY, "none"),
        note(50000, TANK, sartharion.TANK_WINDOW_KEY, "torment"),
        note(58000, TANK, sartharion.TANK_WINDOW_KEY, "none"),
        note(58100, TANK, sartharion.TANK_WINDOW_KEY, "low held"),
        note(59000, TANK, sartharion.TANK_WINDOW_KEY, "low"),
        note(0, 0, sartharion.TORMENT_WAVE_KEY, "0"),
        note(50000, 0, sartharion.TORMENT_WAVE_KEY, "1"),
        {"t": 1, "e": "spell", "sp": 25771, "n": "Forbearance"},
        {"t": 1, "e": "spell", "sp": 48788, "n": "Lay on Hands"},
        {"t": 44990, "e": "cast", "s": TANK, "sp": 48788, "tgt": TANK},
        aura(45000, TANK, 25771),
        aura(45000, TANK, 61987),
        aura(58500, TANK, 25771, removed=True),
        {"t": 100, "e": "cast", "s": PRIEST, "sp": 53563, "tgt": OFFTANK},
        {"t": 100, "e": "aura", "d": OFFTANK, "s": PRIEST, "sp": 53563, "r": 0, "dur": 60000, "p": 1},
        {"t": 6000, "e": "cast", "s": PRIEST, "sp": 53563, "tgt": TANK},
        {"t": 6000, "e": "aura", "d": OFFTANK, "s": PRIEST, "sp": 53563, "r": 1, "dur": 0, "p": 1},
        {"t": 6000, "e": "aura", "d": TANK, "s": PRIEST, "sp": 53563, "r": 0, "dur": 60000, "p": 1},
        {"t": 10000, "e": "heal", "s": PRIEST, "d": TANK, "sp": 53652, "a": 9000, "oh": 4000, "hp": 80.0},
        {"t": 52000, "e": "heal", "s": PRIEST, "d": TANK, "sp": 53652, "a": 7000, "oh": 0, "hp": 60.0},
        {"t": 70000, "e": "heal", "s": PRIEST, "d": TANK, "sp": 53652, "a": 7000, "oh": 0, "hp": 60.0},
        {"t": 1, "e": "spell", "sp": 48068, "n": "Renew"},
        {"t": 1, "e": "spell", "sp": 379, "n": "Earth Shield"},
        {"t": 1, "e": "spell", "sp": 53251, "n": "Wild Growth"},
        note(100, PRIEST, sartharion.WAVE_HOT_KEY, "shut"),
        note(46000, PRIEST, sartharion.WAVE_HOT_KEY, "open"),
        {"t": 47000, "e": "cast", "s": PRIEST, "sp": 48068, "tgt": TANK},
        {"t": 47000, "e": "act", "g": PRIEST, "a": sartharion.WAVE_HOT_ACTION, "rel": 20.9, "vd": "OK"},
        {"t": 47500, "e": "act", "g": PRIEST, "a": sartharion.WAVE_HOT_ACTION, "rel": 20.9, "vd": "FAILED"},
        {"t": 48900, "e": "heal", "s": PRIEST, "d": TANK, "sp": 53251, "a": 900, "oh": 0, "hp": 90.0},
        {"t": 49500, "e": "heal", "s": PRIEST, "d": TANK, "sp": 379, "a": 5000, "oh": 0, "hp": 90.0},
        {"t": 53000, "e": "heal", "s": PRIEST, "d": TANK, "sp": 48068, "a": 3000, "oh": 1000, "hp": 60.0},
        {"t": 53500, "e": "heal", "s": PRIEST, "d": TANK, "sp": 53251, "a": 1000, "oh": 0, "hp": 60.0},
        {"t": 55000, "e": "dmg", "s": BOSS, "d": TANK, "sp": 0, "a": 12000, "ab": 2000, "hp": 60.0},
        {"t": 63000, "e": "heal", "s": PRIEST, "d": TANK, "sp": 48068, "a": 3000, "oh": 0, "hp": 60.0},
        note(100, PRIEST, sartharion.BEACON_KEY, "due"),
        note(6100, PRIEST, sartharion.BEACON_KEY, "held"),
        note(100, ROGUE, sartharion.SQUAD_KEY, "1"),
        note(100, MAGE, sartharion.SQUAD_KEY, "1"),
        note(100, PRIEST, sartharion.SQUAD_KEY, "1"),
        note(200, TANK, sartharion.DRAG_KEY, "walking"),
        note(3000, TANK, sartharion.DRAG_KEY, "onpoint"),
        note(8000, TANK, sartharion.DRAG_KEY, "settled"),
        note(8000, 0, sartharion.DRAG_DONE_KEY, "1"),
        note(500, ROGUE, os_common.OPENER_KEY, "hold"),
        note(2500, ROGUE, os_common.OPENER_KEY, "free"),
        note(600, MAGE, sartharion.TARGET_KEY, f"skull {BOSS}"),
        note(5000, MAGE, sartharion.TARGET_KEY, str(BOSS)),
        note(600, ROGUE, sartharion.TARGET_KEY, str(BOSS)),
        note(20000, MAGE, sartharion.WAVE_KEY, "left"),
        note(20000, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
        note(20000, MAGE, sartharion.CORRIDOR_KEY, "raid 551.0"),
        {"t": 20000, "e": "haz", "sp": sartharion.SPELL_TSUNAMI_AURA, "shape": "wave", "side": "left", "y": 524,
         "half": 8.5, "x": 3211.0, "z": 58.0, "ttl": 11000},
        {"t": 50000, "e": "haz", "sp": sartharion.SPELL_TSUNAMI_AURA, "shape": "wave", "side": "right", "y": 548,
         "half": 8.5, "x": 3286.0, "z": 58.0, "ttl": 11000},
        note(30000, OFFTANK, sartharion.OFFTANK_KEY, "Tenebron spot"),
        {"t": 1, "e": "unit", "g": DRAKE, "en": 30452, "n": "Tenebron"},
        note(48000, OFFTANK, sartharion.OFFTANK_KEY, "Tenebron corridor"),
        note(0, TANK, sartharion.CHASE_KEY, "0"),
        note(50500, OFFTANK, sartharion.CHASE_KEY, "1"),
        note(55500, TANK, sartharion.CHASE_KEY, "0"),
        breath(50500, OFFTANK),
        breath(50500, MAGE),
        breath(50510, WARLOCK),
        {"t": 50550, "e": "death", "g": WARLOCK, "killer": DRAKE, "x": 0.0, "y": 0.0, "z": 0.0},
        breath(68000, OFFTANK),
        {"t": 25000, "e": "snap", "u": [[TANK, 3221.4, 513.0, 58.0, 0.0, 80.0, 0.0, BOSS],
                                        [PRIEST, 3245.0, 508.0, 58.0, 0.0, 100.0, 80.0, 0]]},
        {"t": 1, "e": "spell", "sp": 871, "n": "Shield Wall"},
        aura(21000, TANK, 871),
        aura(33000, TANK, 871, removed=True),
        {"t": 59000, "e": "snap", "u": [[TANK, 3221.4, 513.0, 58.0, 0.0, 30.0, 0.0, BOSS],
                                        [PRIEST, 3248.6, 551.0, 58.0, 0.0, 100.0, 80.0, 0]]},
        note(65000, MAGE, sartharion.REALM_KEY, "enter"),
        move(64000, MAGE, sartharion.ENTER_ACTION),
        aura(66000, MAGE, sartharion.SPELL_TWILIGHT_SHIFT),
        {"t": 67000, "e": "dmg", "s": MAGE, "d": MAGE, "sp": sartharion.SPELL_TWILIGHT_SHIFT_DOT, "a": 2000, "hp": 90.0},
        move(70000, MAGE, sartharion.EXIT_ACTION),
        move(71000, MAGE, sartharion.EXIT_ACTION),
        aura(82000, MAGE, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
        aura(66100, WARLOCK, sartharion.SPELL_TWILIGHT_SHIFT),
        {"t": 68000, "e": "act", "g": WARLOCK, "a": sartharion.EXIT_ACTION, "rel": 61.0, "vd": "OK"},
        {"t": 67900, "e": "snap", "u": [[WARLOCK, 3238.95, 534.98, 59.0, 0.0, 60.0, 80.0, 0]]},
        {"t": 68300, "e": "act", "g": WARLOCK, "a": sartharion.EXIT_ACTION, "rel": 61.0, "vd": "OK"},
        aura(78000, WARLOCK, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
        note(64000, ROGUE, sartharion.REALM_KEY, "enter"),
        move(64500, ROGUE, sartharion.ENTER_ACTION),
        note(69000, ROGUE, sartharion.REALM_KEY, "notworth"),
        drake_snap(49500, MAGE),
        drake_snap(50500, WARLOCK),
        drake_snap(51500, OFFTANK),
        drake_snap(52000, MAGE),
        drake_snap(52500, TANK),
        snap(1000, TANK),
        snap(2000, PRIEST),
        snap(2500, PRIEST),
        snap(3500, TANK),
        flame(8200, TANK),
        flame(8210, PRIEST),
        note(12000, MAGE, sartharion.BRAKE_KEY, "1"),
        note(15000, MAGE, sartharion.BRAKE_KEY, "0"),
        note(16000, WARLOCK, sartharion.BRAKE_KEY, "1"),
        {"t": 18000, "e": "snap", "u": [[BOSS, 3228.5, 504.7, 58.6, 1.5, 90.0, 0.0, MAGE],
                                        [WARLOCK, 3228.0, 545.0, 58.0, 0.0, 50.0, 50.0, DRAKE]]},
        flame(18300, MAGE),
        flame(18310, WARLOCK),
        {"t": 18400, "e": "death", "g": WARLOCK, "killer": BOSS, "x": 0.0, "y": 0.0, "z": 0.0},
        snap(18500, TANK),
        flame(65000, ROGUE),
        snap(40000, 0),
        snap(40200, TANK),
        {"t": 60000, "e": "death", "g": TANK, "killer": BOSS, "x": 0.0, "y": 0.0, "z": 0.0},
        snap(60500, MAGE),
        snap(61000, ROGUE),
        snap(62500, MAGE),
        snap(63000, TANK),
        snap(70000, OFFTANK),
        snap(71500, TANK),
        note(70000, 0, sartharion.BURST_KEY, "1"),
        note(72100, TANK, sartharion.DEFENSIVE_KEY, "shield wall"),
        {"t": 80000, "e": "death", "g": ROGUE, "killer": BOSS, "x": 0.0, "y": 0.0, "z": 0.0},
    ])


def drake_pull(slug: str, entry: int, name: str, extra: list[dict]) -> list[dict]:
    return pull(slug, entry, name, [note(500, ROGUE, os_common.OPENER_KEY, "hold"), *extra])


def load(folder: str, name: str, records: list[dict]) -> Trace:
    path = pathlib.Path(folder) / name
    path.write_text("\n".join(json.dumps(rec) for rec in records) + "\n", encoding="utf-8")
    return Trace(path)


def printed(reader, trace: Trace) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        reader.show_banner(trace)
        for _, _, section in reader.SECTIONS:
            section(trace)
    return out.getvalue()


class SartharionPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        cls.trace = load(cls.folder.name, "615_9_sartharion_1792000000.ndjson", sartharion_pull())

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_waves_come_from_the_haz_rows(self):
        self.assertEqual(dict(sartharion.wave_rows(self.trace)), {"left": 1, "right": 1})

    def test_the_drag_reads_in_order(self):
        self.assertEqual([value for _, value in sartharion.drag_steps(self.trace)], ["walking", "onpoint", "settled"])
        self.assertEqual(os_common.latch_first(self.trace, sartharion.DRAG_DONE_KEY), 8000)

    def test_a_latch_opens_on_its_first_one(self):
        self.assertEqual(os_common.latch_first(self.trace, sartharion.BURST_KEY), 70000)

    def test_a_main_tank_window_merges_its_flicker_and_reads_its_button(self):
        self.assertEqual([(window["t"], window["end"], window["kind"], window["button"], window["running"])
                          for window in sartharion.tank_windows(self.trace)],
                         [(20500, 26000, "gift", 871, None), (30000, 34000, "torment", None, 871),
                          (50000, 58000, "torment", None, None), (58100, 59000, "low held", None, None),
                          (59000, 90000, "low", None, None)])

    def test_a_window_names_the_lock_that_took_its_button(self):
        self.assertEqual([window["lock"] for window in sartharion.tank_windows(self.trace)],
                         [None, None, 25771, 25771, None])
        self.assertEqual(sartharion.tank_locks(self.trace), [(45000, 25771, 48788)])

    def test_a_held_window_drops_out_while_a_button_runs(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000006.ndjson", pull("sartharion", 28860, "Sartharion", [
                note(100, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
                note(20000, TANK, sartharion.TANK_WINDOW_KEY, "gift"),
                aura(20100, TANK, 12976),
                note(20200, TANK, sartharion.TANK_WINDOW_KEY, "gift held"),
                note(25000, TANK, sartharion.TANK_WINDOW_KEY, "none"),
                aura(40100, TANK, 12976, removed=True),
            ]))
            self.assertEqual([window["kind"] for window in sartharion.tank_windows(trace)], ["gift"])

    def test_a_held_window_leaves_the_button_to_the_torment_wave_it_waited_for(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000007.ndjson", pull("sartharion", 28860, "Sartharion", [
                note(100, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
                note(20000, TANK, sartharion.TANK_WINDOW_KEY, "low held"),
                note(22000, TANK, sartharion.TANK_WINDOW_KEY, "torment"),
                aura(22000, TANK, 871),
                note(30000, TANK, sartharion.TANK_WINDOW_KEY, "none"),
                aura(34000, TANK, 871, removed=True),
            ]))
            self.assertEqual([(window["kind"], window["button"]) for window in sartharion.tank_windows(trace)],
                             [("low held", None), ("torment", 871)])

    def test_a_beacon_reads_its_holders_and_its_copies_until_the_main_tank_dies(self):
        [row] = sartharion.beacons(self.trace)
        self.assertEqual((row["healer"], row["until"], row["on_tank"], row["on_others"]), (PRIEST, 60000, 54000, 5900))
        self.assertEqual(row["casts"], [(100, OFFTANK), (6000, TANK)])
        self.assertEqual((row["copied"], row["gross"], row["right_wave"], row["realm"]), (12000, 16000, 7000, 0))

    def test_a_right_wave_reads_the_hots_ticking_on_the_main_tank_until_he_dies(self):
        [wave] = sartharion.wave_hots(self.trace)
        self.assertEqual((wave["t"], wave["died"], wave["kinds"]), (50000, 60000, ["Renew", "Earth Shield"]))
        self.assertEqual((wave["hots"], wave["beacon"], wave["rest"], wave["taken"]), (2000, 7000, 1000, 10000))
        self.assertEqual(wave["casters"]["Wild Growth"], {PRIEST})
        self.assertEqual(sartharion.wave_hot_casts(self.trace), [(47000, PRIEST, "Renew")])

    def test_a_drake_is_loose_on_a_non_tank_for_a_second_or_more(self):
        self.assertEqual([(span["t"], span["end"], span["far"], span["victims"], span["killed"])
                          for span in sartharion.loose_drakes(self.trace)],
                         [(49500, 51500, 1000, [MAGE, WARLOCK], 1)])
        self.assertEqual(sartharion.chases(self.trace), [(50500, 55500)])

    def test_the_squad_is_its_members(self):
        self.assertEqual(sorted(os_common.members_of(self.trace, sartharion.SQUAD_KEY)), [ROGUE, MAGE, PRIEST])

    def test_a_target_note_reads_its_branch(self):
        self.assertEqual(os_common.value_kind(f"skull {BOSS}"), "skull")
        self.assertEqual(os_common.value_kind(str(BOSS)), "guid")
        self.assertEqual(os_common.value_kind("whelp 12"), "whelp")

    def test_a_realm_visit_is_the_shift_span_and_its_exit_wait(self):
        visits = sartharion.realm_visits(self.trace)
        self.assertEqual(sorted(visits), [MAGE, WARLOCK])
        self.assertEqual(visits[MAGE], [{"in": 66000, "out": 82000, "exit": 70000, "walked": True}])
        self.assertEqual(sartharion.exit_wait(visits[MAGE][0]), 12000)

    def test_an_exit_call_with_no_walk_starts_the_wait(self):
        visit = sartharion.realm_visits(self.trace)[WARLOCK]
        self.assertEqual(visit, [{"in": 66100, "out": 78000, "exit": 68000, "walked": False}])
        self.assertEqual(sartharion.exit_wait(visit[0]), 10000)

    def test_the_main_tank_buttons_read_off_his_auras_with_the_wave(self):
        self.assertEqual(sartharion.main_tank_buttons(self.trace), [(21000, 871, "left")])

    def test_an_entry_walk_ends_at_the_shift_or_when_the_realm_call_turns(self):
        self.assertEqual(sartharion.entry_walks(self.trace), [(MAGE, 64000, 66000), (ROGUE, 64500, None)])

    def test_sartharion_is_loose_only_for_a_second_or_more_off_the_main_tank(self):
        self.assertEqual(sartharion.loose_spans(self.trace),
                         [(2000, 3500, [PRIEST]), (60500, 63000, [MAGE, ROGUE]), (70000, 71500, [OFFTANK])])

    def test_the_tanks_come_from_their_corridor_and_anchor_notes(self):
        self.assertEqual(sartharion.main_tank(self.trace), TANK)
        self.assertEqual(sartharion.off_tank(self.trace), OFFTANK)

    def test_a_main_tank_death_reads_the_live_wave_and_the_nearest_healer(self):
        [(when, wave, healer, distance)] = sartharion.tank_deaths(self.trace)
        self.assertEqual((when, wave, healer), (60000, "right", PRIEST))
        self.assertAlmostEqual(distance, 46.73, places=2)

    def test_a_wave_is_covered_by_a_healer_in_range_or_a_button_up(self):
        self.assertEqual([(wave["t"], wave["side"], wave["healers"], wave["button"], wave["died"])
                          for wave in sartharion.wave_cover(self.trace)],
                         [(20000, "left", 1, True, None), (50000, "right", 0, False, 60000)])

    def test_a_drake_breath_counts_only_the_hits_besides_the_off_tank(self):
        [cast] = sartharion.drake_breaths(self.trace)
        self.assertEqual((cast["t"], cast["raid"], cast["killed"], cast["anchor"], cast["on_tank"]),
                         (50500, [MAGE, WARLOCK], 1, "Tenebron corridor", True))

    def test_a_flame_breath_reads_who_he_was_on_and_stops_at_the_main_tank_death(self):
        self.assertEqual([(cast["t"], cast["raid"], cast["killed"], cast["behind"], cast["on"])
                          for cast in sartharion.flame_breaths(self.trace)],
                         [(8200, [PRIEST], 0, 0, TANK), (18300, [MAGE, WARLOCK], 1, 1, MAGE)])

    def test_the_threat_brake_reads_each_hold(self):
        self.assertEqual(sartharion.brake_holds(self.trace), [(12000, MAGE), (16000, WARLOCK)])

    def test_every_section_prints_on_the_pull(self):
        text = printed(sartharion, self.trace)
        self.assertIn("waves: left 1, right 1", text)
        self.assertIn("drag latched: 0:08", text)
        self.assertIn("portal squad: 3", text)
        self.assertIn("  healers in it: Mend", text)
        self.assertIn("drakes off every tank: 1 stretch(es) of 1 s or more, 2 s, 1 s of it with the off-tank over "
                      "15 yd away, 1 killed; off-tank chases: 1, 5 s", text)
        self.assertIn("0:49.500-0:51.500 Tenebron on Frost, Shade: off-tank far 1 s, 1 killed", text)
        self.assertIn("burst window: open at 1:10", text)
        self.assertIn("main tank windows: gift 0:20.500 Shield Wall 871, torment 0:30.000 Shield Wall 871 running, "
                      "torment 0:50.000 no button (Forbearance 25771), low held 0:58.100, low 0:59.000 no button", text)
        self.assertIn("first Torment wave: 0:50.000", text)
        self.assertIn("locks on him: Forbearance 25771 0:45.000 (Lay on Hands 48788)", text)
        self.assertIn("beacon Mend: on the main tank 90% of 1:00.000 alive, on others 10%, 2 cast(s), 1 on others; "
                      "copied 12k onto him (16k with overheal), 7k in right waves; in the realm 0 s", text)
        self.assertRegex(text, "beacon calls: (due 1, held 1|held 1, due 1)")
        self.assertIn("right waves with the main tank up: 1, he died in 1; 2.0 of 7 HoT and shield kinds ticking on him; "
                      "per wave 2k from them, 7k Beacon, 1k the rest, 10k taken", text)
        self.assertIn("  Renew in 100% (Mend 1)", text)
        self.assertIn("  Riptide in 0%\n", text)
        self.assertIn("  cast for a wave: 1: Renew 1", text)
        self.assertIn("  lowest mana at a right wave: Mend 80%", text)
        self.assertIn("  0:50.000 he died 1:00.000: Renew, Earth Shield ticking, 2k from them", text)
        self.assertIn("main tank buttons: shield wall 1", text)
        self.assertIn("Shiv (melee) by Sartharion", text)
        self.assertIn("realm: 2 visit(s) by 2 bot(s), 1:06.000 to 1:22.000, Twilight Shift damage 2k", text)
        self.assertIn("shifted over 3 s after the exit call: 2 visit(s), 22 s in all, 1 with no walk", text)
        self.assertIn("Frost (ranged) in 1:06.000 out 1:22.000, 12.0 s at the exit", text)
        self.assertIn("Shade (ranged) in 1:06.100 out 1:18.000, 10.0 s at the exit, no walk, 9.8 yd off the portal", text)
        self.assertIn("up on him: Shield Wall 871 0:21.000 (left wave)", text)
        self.assertIn("Shiv (melee) from 1:04.500, never in", text)
        self.assertIn("Sartharion off the main tank: 3 stretch(es) of 1 s or more, 6 s in all", text)
        self.assertIn("1:00.500-1:03.000 after Bulwark died at 1:00.000: Frost, Shiv", text)
        self.assertIn("1:10.000-1:11.500: Aegis", text)
        self.assertIn("main tank Bulwark: 1 death(s), 1 inside a wave", text)
        self.assertIn("1:00.000 right wave, nearest healer Mend 47 yd (out of range)", text)
        self.assertIn("wave cover, main tank Bulwark: left 1, a healer in range throughout 1, a button up 1; "
                      "right 1, a healer in range throughout 0, a button up 0", text)
        self.assertIn("0:50.000 right: no healer in range, no button up, he died 1:00.000", text)
        self.assertIn("Shadow Breath on the raid: 1 cast(s), 2 hit(s), 1 killed", text)
        self.assertIn("0:50.500 Tenebron, off-tank on 'Tenebron corridor' (hit too): 2 hit, 1 killed", text)
        self.assertIn("Flame Breath off the main tank: 2 cast(s), 3 hit(s), 1 killed; "
                      "threat brake held 2 bot(s), first 0:12.000 Frost", text)
        self.assertIn("0:18.300 on Frost (ranged): 2 hit, 1 killed, 1 of them on a drake", text)
        self.assertIn("drakes on the second off-tank: never; off-tank taunts on a drake: 0, 0 with it on him already",
                      text)
        self.assertNotIn("0:08.200 on", text)

    def test_the_probes_written_drop_out_of_the_missing_line(self):
        missing = os_common.missing_probes(self.trace, sartharion.ENCOUNTER, sartharion.PROBE_KEYS)
        for key in (sartharion.DRAG_KEY, sartharion.BURST_KEY, sartharion.SQUAD_KEY, os_common.OPENER_KEY):
            self.assertNotIn(key, missing)


class SartharionOpening(unittest.TestCase):
    def opening(self, folder: str, moving: int, extra: tuple[dict, ...] = ()) -> Trace:
        records = pull("sartharion", 28860, "Sartharion", [
            note(200, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
            note(0, 0, sartharion.DRAG_DONE_KEY, "0"),
            {"t": 9000, "e": "snap", "u": [[BOSS, 3230.0, 504.4, 58.6, 4.28, 99.0, 0.0, TANK, 1, 5]]},
            note(9200, 0, sartharion.DRAG_DONE_KEY, "1"),
            {"t": 9300, "e": "snap", "u": [[BOSS, 3230.0, 504.4, 58.6, 4.28, 99.0, 0.0, TANK, moving, 5]]},
            {"t": 14000, "e": "snap", "u": [[BOSS, 3222.0, 497.0, 58.6, 1.6, 98.0, 0.0, TANK, 0, 5]]},
            {"t": 20000, "e": "snap", "u": [[BOSS, 3222.0, 497.0, 58.6, 3.14, 97.0, 0.0, TANK, 0, 5]]},
            {"t": 10000, "e": "cast", "s": TANK, "sp": sartharion.SPELL_DEMORALIZE, "tgt": BOSS},
            {"t": 35000, "e": "cast", "s": TANK, "sp": sartharion.SPELL_DEMORALIZE, "tgt": BOSS},
            {"t": 36000, "e": "cast", "s": ROGUE, "sp": sartharion.SPELL_DEMORALIZE, "tgt": BOSS},
            *extra,
        ])
        records.sort(key=lambda rec: rec.get("t", -1))
        records[0]["roster"][0]["c"] = sartharion.WARRIOR
        return load(folder, f"615_9_sartharion_179200000{moving + 2}.ndjson", records)

    def test_the_latch_reads_whether_he_still_moved_and_where_he_ended(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = self.opening(folder, 1)
            stand = sartharion.drag_stand(trace)
            self.assertEqual((stand["moving"], stand["x"], stand["y"], round(stand["facing"])), (True, 3222.0, 497.0, 92))
            self.assertFalse(sartharion.drag_stand(self.opening(folder, 0))["moving"])
            self.assertIn("Sartharion at the latch: still moving; 6 s later at (3222, 497) facing 92 degrees",
                          printed(sartharion, trace))

    def test_off_his_place_and_the_pulls_redirects(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = self.opening(folder, 0, (
                {"t": 400, "e": "cast", "s": ROGUE, "sp": sartharion.SPELL_TRICKS, "tgt": MAGE},
                {"t": 500, "e": "cast", "s": MAGE, "sp": sartharion.SPELL_MISDIRECTION, "tgt": TANK},
                {"t": 31000, "e": "cast", "s": ROGUE, "sp": sartharion.SPELL_TRICKS, "tgt": OFFTANK},
                {"t": 41000, "e": "snap", "u": [[BOSS, 3230.0, 507.0, 58.6, 2.4, 80.0, 0.0, TANK, 0, 5]]},
                {"t": 42000, "e": "death", "g": TANK, "killer": BOSS, "x": 0.0, "y": 0.0, "z": 0.0},
                {"t": 50000, "e": "snap", "u": [[BOSS, 3260.0, 540.0, 58.6, 2.4, 80.0, 0.0, MAGE, 0, 5]]},
                {"t": 53000, "e": "snap", "u": [[BOSS, 3260.0, 540.0, 58.6, 2.4, 80.0, 0.0, MAGE, 0, 5]]},
            ))
            self.assertEqual([(span["t"], span["end"], round(span["yards"], 1)) for span in sartharion.off_place(trace)],
                             [(14000, 20000, 10.8)])
            text = printed(sartharion, trace)
            self.assertIn("Sartharion off his place: 0:14-0:20 up to 11 yd at (3222, 497)\n", text)
            self.assertIn("redirects at the pull: Tricks 0:00.400 Shiv on Frost (ranged), "
                          "Misdirection 0:00.500 Frost on Bulwark (tank)\n", text)

    def test_the_shout_is_the_warrior_main_tanks_own(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = self.opening(folder, 0)
            self.assertEqual(sartharion.demoralize_cover(trace), (2, 55000, 90000))
            self.assertIn("Demoralizing Shout by the main tank: 2 cast(s), up 61% of 1:30.000", printed(sartharion, trace))


class DrakesAliveTogether(unittest.TestCase):
    TENEBRON, SHADRON, VESPERON = 4294968701, 4294968702, 4294968703

    def records(self) -> list[dict]:
        def row(when: int, *units: tuple[int, float]) -> dict:
            return {"t": when, "e": "snap", "u": [[guid, 3250.0, 550.0, 58.0, 0.0, hp, 0.0, OFFTANK]
                                                  for guid, hp in units]}

        return pull("sartharion", 28860, "Sartharion", [
            note(200, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
            note(0, 0, sartharion.BURST_KEY, "0"),
            note(0, 0, sartharion.LUST_KEY, "0"),
            note(33000, 0, sartharion.BURST_KEY, "1"),
            note(60000, 0, sartharion.LUST_KEY, "1"),
            {"t": 1, "e": "unit", "g": self.TENEBRON, "en": 30452, "n": "Tenebron"},
            {"t": 1, "e": "unit", "g": self.SHADRON, "en": 30451, "n": "Shadron"},
            {"t": 1, "e": "unit", "g": self.VESPERON, "en": 30449, "n": "Vesperon"},
            row(20000, (self.TENEBRON, 100.0), (self.SHADRON, 100.0), (self.VESPERON, 100.0)),
            row(30000, (self.TENEBRON, 98.0)),
            row(60000, (self.TENEBRON, 10.0), (self.SHADRON, 99.0)),
            row(63500, (self.TENEBRON, 1.0), (self.SHADRON, 90.0)),
            row(64000, (self.TENEBRON, 0.0), (self.SHADRON, 85.0)),
            row(75000, (self.SHADRON, 2.0), (self.VESPERON, 100.0)),
            row(76000, (self.SHADRON, 0.0), (self.VESPERON, 100.0)),
            row(80000, (self.VESPERON, 99.0)),
        ])

    def test_the_overlap_runs_from_the_later_ones_first_damage(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000060.ndjson", self.records())
            self.assertEqual(sartharion.drake_lives(trace),
                             {"Tenebron": (30000, 63500), "Shadron": (60000, 75000), "Vesperon": (80000, 80000)})
            self.assertEqual(sartharion.drake_overlaps(trace),
                             {("Tenebron", "Shadron"): 3500, ("Shadron", "Vesperon"): -5000})
            text = printed(sartharion, trace)
            self.assertIn("  Tenebron and Shadron alive together: 3.5 s\n", text)
            self.assertIn("  Shadron and Vesperon alive together: never, 5.0 s between them\n", text)
            self.assertIn("burst window: open at 0:33.000, Heroism from 1:00.000\n", text)

    def test_many_pulls_count_the_overlaps(self):
        with tempfile.TemporaryDirectory() as folder:
            paths = [load(folder, f"615_9_sartharion_179200006{index}.ndjson", self.records()).path for index in (1, 2)]
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                self.assertEqual(sartharion.across(paths), 0)
            self.assertIn("  Tenebron and Shadron alive together in 2 of 2, over 2 s in 2, longest 3.5 s; median -3.5 s from "
                          "the first's death to the second's first damage\n", out.getvalue())
            self.assertIn("  Shadron and Vesperon alive together in 0 of 2, over 2 s in 0, longest 0.0 s; median 5.0 s",
                          out.getvalue())


class PullAndLandings(unittest.TestCase):
    def records(self) -> list[dict]:
        def boss(when: int, victim: int) -> dict:
            return {"t": when, "e": "snap", "u": [[BOSS, 3230.0, 504.0, 58.6, 1.5, 90.0, 0.0, victim]]}

        def tenebron(when: int, victim: int, hp: float) -> dict:
            return {"t": when, "e": "snap", "u": [[DRAKE, 3254.0, 538.0, 58.0, 0.0, hp, 0.0, victim],
                                                  [OFFTANK, 3254.0, 541.0, 58.0, 0.0, 100.0, 60.0, DRAKE]]}

        return pull("sartharion", 28860, "Sartharion", [
            note(200, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
            note(200, OFFTANK, sartharion.OFFTANK_KEY, "Tenebron spot"),
            {"t": 1, "e": "unit", "g": DRAKE, "en": 30452, "n": "Tenebron"},
            note(300, MAGE, sartharion.PULL_HOLD_KEY, "1"),
            {"t": 400, "e": "cast", "s": WARLOCK, "sp": sartharion.SPELL_MISDIRECTION, "tgt": TANK},
            {"t": 450, "e": "cast", "s": WARLOCK, "sp": sartharion.SPELL_MISDIRECTION, "tgt": OFFTANK},
            boss(500, ROGUE),
            boss(1000, MAGE),
            boss(3100, TANK),
            note(5400, MAGE, sartharion.PULL_HOLD_KEY, "0"),
            move(6000, ROGUE, sartharion.PULL_FRONT_ACTION),
            move(6500, ROGUE, sartharion.PULL_FRONT_ACTION),
            boss(7900, ROGUE),
            flame(7900, PRIEST),
            {"t": 7950, "e": "death", "g": PRIEST, "killer": BOSS, "x": 0.0, "y": 0.0, "z": 0.0},
            boss(8000, TANK),
            boss(21000, ROGUE),
            boss(22000, TANK),
            tenebron(30000, ROGUE, 100.0),
            note(30100, MAGE, sartharion.DRAKE_BRAKE_KEY, str(DRAKE)),
            note(30200, WARLOCK, sartharion.DRAKE_BRAKE_KEY, str(DRAKE)),
            {"t": 30400, "e": "death", "g": ROGUE, "killer": DRAKE, "x": 0.0, "y": 0.0, "z": 0.0},
            tenebron(30500, OFFTANK, 95.0),
            note(31200, WARLOCK, sartharion.DRAKE_BRAKE_KEY, "0"),
            note(34100, MAGE, sartharion.DRAKE_BRAKE_KEY, "0"),
            tenebron(36000, TANK, 82.0),
            note(36500, 0, sartharion.HAUL_KEY, "1"),
            tenebron(36800, OFFTANK, 79.0),
            {"t": 37000, "e": "cast", "s": ROGUE, "sp": sartharion.SPELL_TRICKS, "tgt": TANK},
            note(41000, 0, sartharion.HAUL_KEY, "0"),
            tenebron(60000, OFFTANK, 1.0),
        ])

    def test_the_pull_reads_the_redirects_the_holds_and_his_time_off_the_main_tank(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000070.ndjson", self.records())
            self.assertEqual(sartharion.pull_start(trace),
                             {"misdirected": 1, "away": 2700, "held": 1, "free": 5400, "stepped": 1})
            self.assertIn("pull: 1 Misdirection(s) on the main tank, he off the main tank 2.7 s before 0:20, 1 hold(s) on "
                          "damage dealers, the last until 0:05.400, 1 stepped out of his front\n", printed(sartharion, trace))

    def test_a_landing_reads_its_pace_its_dead_and_the_brake(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000071.ndjson", self.records())
            landing, = sartharion.landing_fates(trace)
            self.assertEqual((landing["name"], landing["to80"], landing["life"], landing["on_main"], landing["killed"],
                              landing["braked"]),
                             ("Tenebron", 6800, 30000, 800, [(400, ROGUE)], {MAGE: 4000, WARLOCK: 1000}))
            self.assertEqual(sartharion.drake_redirects(trace), [(37000, ROGUE, sartharion.SPELL_TRICKS)])
            text = printed(sartharion, trace)
            self.assertIn("  80% after 6.8 s, dead after 30.0 s; dead to it in 12 s: Shiv (melee) at 0.4 s; 2 braked on it, "
                          "5.0 s in all, longest 4.0 s; on the main tank 0.8 s\n", text)
            self.assertIn("drake hauled out of his front: 0:36-0:41; redirects on the main tank with a drake still alive: "
                          "1\n", text)

    def test_many_pulls_count_the_pull_and_the_landings(self):
        with tempfile.TemporaryDirectory() as folder:
            paths = [load(folder, f"615_9_sartharion_179200007{index}.ndjson", self.records()).path for index in (2, 3)]
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                self.assertEqual(sartharion.across(paths), 0)
            text = out.getvalue()
            self.assertIn("  pull: no Misdirection on the main tank in 0; he off the main tank over 2 s before 0:20 in 2, "
                          "longest 2.7 s; damage dealers held until 5.4 s (5.4), past 8 s in 0\n", text)
            self.assertIn("  Flame Breaths on the raid that killed: 2 in 2 pull(s), 2 dead\n", text)
            self.assertIn("  Tenebron, 2 landing(s): 80% after 6.8 s (6.8), dead after 30.0 s (30.0); 2 dead to it in 12 s in "
                          "2; 2.0 braked a landing, 2.5 s (4.0) each; on the main tank over 1 s in 0\n", text)
            self.assertIn("  redirects on the main tank with a drake still alive 2 in 2 pull(s)\n", text)


class SecondOffTank(unittest.TestCase):
    def test_a_drake_on_him_and_the_off_tanks_taunts_are_counted_apart(self):
        records = pull("sartharion", 28860, "Sartharion", [
            note(200, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
            note(30000, OFFTANK, sartharion.OFFTANK_KEY, "Tenebron landing"),
            {"t": 1, "e": "unit", "g": DRAKE, "en": 30452, "n": "Tenebron"},
            drake_snap(40000, OFFTANK),
            {"t": 40200, "e": "cast", "s": OFFTANK, "sp": 62124, "tgt": DRAKE},
            {"t": 40400, "e": "cast", "s": OFFTANK, "sp": 62124, "tgt": BOSS},
            drake_snap(41000, BEAR),
            {"t": 41500, "e": "cast", "s": OFFTANK, "sp": 62124, "tgt": DRAKE},
            {"t": 41600, "e": "cast", "s": BEAR, "sp": 6795, "tgt": DRAKE},
            drake_snap(44000, BEAR),
            drake_snap(44500, OFFTANK),
            drake_snap(45000, BEAR),
            drake_snap(45500, MAGE),
        ])
        records[0]["roster"].append({"g": BEAR, "n": "Claw", "r": "tank", "c": 11, "h": 0})
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000009.ndjson", records)
            self.assertEqual([(span["t"], span["end"], span["tank"]) for span in sartharion.second_tank_spans(trace)],
                             [(41000, 44000, BEAR)])
            self.assertEqual(sartharion.offtank_taunts(trace), (2, 1))
            self.assertIn("drakes on the second off-tank: 1 stretch(es), 3 s; off-tank taunts on a drake: 2, 1 with it "
                          "on him already", printed(sartharion, trace))


class EmptyPlatform(unittest.TestCase):
    BLAZE = 4294968700
    WHELP = 4294968701
    ACOLYTE = 4294968702
    OTHER = 4294968705
    SHAMAN = 8008

    def records(self) -> list[dict]:
        def unit(guid: int, hp: float, target: int = 0) -> list:
            return [guid, 3248.0, 540.0, 58.0, 0.0, hp, 50.0, target]

        records = pull("sartharion", 28860, "Sartharion", [
            note(200, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
            note(30000, OFFTANK, sartharion.OFFTANK_KEY, "Shadron spot"),
            {"t": 1, "e": "unit", "g": self.BLAZE, "en": 30643, "n": "Lava Blaze"},
            {"t": 1, "e": "unit", "g": self.WHELP, "en": 30890, "n": "Twilight Whelp"},
            {"t": 1, "e": "unit", "g": self.ACOLYTE, "en": 31218, "n": "Acolyte of Shadron"},
            {"t": 30000, "e": "snap", "u": [unit(self.BLAZE, 100.0, PRIEST), unit(self.WHELP, 100.0, OFFTANK)]},
            {"t": 31000, "e": "snap", "u": [unit(self.BLAZE, 90.0, OFFTANK), unit(self.WHELP, 100.0, OFFTANK)]},
            {"t": 30500, "e": "cast", "s": OFFTANK, "sp": 62124, "tgt": self.BLAZE},
            {"t": 30600, "e": "cast", "s": OFFTANK, "sp": 62124, "tgt": BOSS},
            {"t": 30200, "e": "dmg", "s": self.BLAZE, "d": PRIEST, "sp": 0, "a": 2500, "hp": 90.0},
            aura(40000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT),
            aura(40500, MAGE, sartharion.SPELL_TWILIGHT_SHIFT),
            aura(46000, WARLOCK, sartharion.SPELL_TWILIGHT_SHIFT),
            aura(41500, self.SHAMAN, sartharion.SPELL_TWILIGHT_SHIFT),
            {"t": 1, "e": "unit", "g": self.OTHER, "en": 31219, "n": "Acolyte of Vesperon"},
            note(0, WARLOCK, sartharion.DEALER_KEY, "1"),
            {"t": 42000, "e": "snap", "u": [unit(self.ACOLYTE, 100.0), unit(self.BLAZE, 90.0, PRIEST)]},
            {"t": 43000, "e": "snap", "u": [unit(self.ACOLYTE, 95.0), unit(self.OTHER, 100.0), unit(self.BLAZE, 90.0, PRIEST),
                                            unit(WARLOCK, 90.0, self.BLAZE) + [0, 0, 0, 1000]]},
            {"t": 43500, "e": "snap", "u": [unit(self.ACOLYTE, 70.0), unit(self.OTHER, 1.0), unit(self.BLAZE, 90.0, PRIEST),
                                            unit(WARLOCK, 90.0, self.BLAZE) + [0, 0, 0, 3000]]},
            {"t": 44000, "e": "snap", "u": [unit(self.ACOLYTE, 60.0), unit(self.BLAZE, 90.0, PRIEST)]},
            {"t": 50000, "e": "death", "g": PRIEST, "killer": self.BLAZE, "x": 0.0, "y": 0.0, "z": 0.0},
            {"t": 51000, "e": "dmg", "s": self.BLAZE, "d": PRIEST, "sp": 0, "a": 2500, "hp": 10.0},
            aura(54000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
            aura(54000, MAGE, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
            aura(54000, WARLOCK, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
            aura(54000, self.SHAMAN, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
            aura(55000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT),
            aura(55200, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
            aura(80000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT),
            aura(80000, MAGE, sartharion.SPELL_TWILIGHT_SHIFT),
            {"t": 85000, "e": "death", "g": OFFTANK, "killer": BOSS, "x": 0.0, "y": 0.0, "z": 0.0},
            {"t": 89000, "e": "snap", "u": [unit(TANK, 0.0), unit(OFFTANK, 0.0), unit(PRIEST, 0.0), unit(ROGUE, 80.0),
                                            unit(MAGE, 70.0), unit(self.SHAMAN, 60.0), unit(WARLOCK, 0.0)]},
        ], out="reset")
        records[0]["diff"] = 0
        records[0]["roster"].append({"g": self.SHAMAN, "n": "Tide", "r": "heal", "c": 7, "h": 0})
        return records

    def test_a_trip_reads_the_healers_it_left_out_and_the_platform_deaths(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000010.ndjson", self.records())
            self.assertEqual([(trip["in"], trip["out"], len(trip["members"]), trip["healers_in"], trip["healers_out"],
                               trip["dead"]) for trip in sartharion.realm_trips(trace)],
                             [(40000, 54000, 4, 1, 1, [(50000, PRIEST)]), (80000, 90000, 2, 0, 1, [(85000, OFFTANK)])])
            self.assertAlmostEqual(sartharion.realm_share(trace, 40000, 50000), 0.95)
            self.assertEqual(sartharion.acolyte_spans(trace),
                             [(42000, 44000, self.ACOLYTE), (43000, 43500, self.OTHER)])
            self.assertEqual(sartharion.acolyte_pairs(trace), [(43000, 43500, True, True)])
            dealer = sartharion.platform_dealer(trace)
            self.assertEqual((dealer["guid"], dict(dealer["spent"]), dealer["dealt"], dealer["visits"]),
                             (WARLOCK, {"adds": 2000}, 2000, 1))
            adds = sartharion.adds_on_healers(trace)
            self.assertEqual((adds["until"], adds["held"], dict(adds["damage"]), adds["taunts"]),
                             (50000, 13000, {"Lava Blaze": 2500}, 1))
            self.assertEqual(sartharion.living_at_end(trace), (3, 2))
            text = printed(sartharion, trace)
            self.assertIn("realm trips: 2, half the damage dealers or more shifted 95% of 0:40.000-0:50.000", text)
            self.assertIn("  0:40.000-0:54.000: 4 in, 1 healer(s); 1 healer(s) left out; dead on the platform: "
                          "Mend (heal) 0:50.000", text)
            self.assertIn("acolytes up: Shadron 0:42.000 2 s", text)
            self.assertIn("both acolytes up 0 s; both fresh 1, Vesperon's dead first in 1", text)
            self.assertIn("kept out: Shade, 2 s with an acolyte up (adds 100%; 1.0k a second), entered 1", text)
            self.assertIn("first death 0:50.000 Mend (heal) on the platform, 4 in the realm, 1 of them healer(s)", text)
            self.assertIn("an add on a healer 13 s of 0:50.000, 2k from Lava Blaze; off-tank taunts on an add: 1", text)
            self.assertIn("end: reset, 3 alive, 2 of them in the realm", text)


class DrakePace(unittest.TestCase):
    SHADRON = 4294968703
    ACOLYTE = 4294968704

    def records(self) -> list[dict]:
        def unit(guid: int, x: float, hp: float, target: int = 0) -> list:
            return [guid, x, 540.0, 58.0, 0.0, hp, 50.0, target]

        records = pull("sartharion", 28860, "Sartharion", [
            note(200, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
            note(45000, MAGE, sartharion.REALM_KEY, "retreat"),
            note(200, ROGUE, sartharion.WAVE_KEY, "none"),
            note(30500, ROGUE, sartharion.WAVE_KEY, "left"),
            note(31500, ROGUE, sartharion.WAVE_KEY, "none"),
            {"t": 1, "e": "unit", "g": DRAKE, "en": 30452, "n": "Tenebron", "mhp": 1000000},
            {"t": 1, "e": "unit", "g": self.SHADRON, "en": 30451, "n": "Shadron", "mhp": 1000000},
            {"t": 1, "e": "unit", "g": self.ACOLYTE, "en": 31218, "n": "Acolyte of Shadron"},
            {"t": 29000, "e": "snap", "u": [unit(DRAKE, 3260.0, 100.0), unit(ROGUE, 3260.0, 100.0, DRAKE)]},
            {"t": 30000, "e": "snap", "u": [unit(DRAKE, 3260.0, 98.0), unit(ROGUE, 3265.0, 100.0, DRAKE)]},
            {"t": 31000, "e": "snap", "u": [unit(DRAKE, 3260.0, 96.0), unit(ROGUE, 3270.0, 100.0, DRAKE)]},
            {"t": 32000, "e": "snap", "u": [unit(DRAKE, 3260.0, 1.0), unit(ROGUE, 3265.0, 100.0, DRAKE)]},
            {"t": 40000, "e": "snap", "u": [unit(self.ACOLYTE, 3247.0, 100.0), unit(self.SHADRON, 3230.0, 99.0)]},
            aura(40500, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT),
            aura(40600, MAGE, sartharion.SPELL_TWILIGHT_SHIFT),
            aura(46000, WARLOCK, sartharion.SPELL_TWILIGHT_SHIFT),
            aura(41000, TANK, sartharion.SPELL_TORMENT),
            {"t": 41000, "e": "snap", "u": [unit(self.ACOLYTE, 3247.0, 90.0), unit(self.SHADRON, 3230.0, 98.0)]},
            {"t": 42000, "e": "dmg", "s": BOSS, "d": TANK, "sp": 56908, "a": 30000, "ab": 3000, "ok": 500, "hp": 99.0},
            {"t": 48000, "e": "snap", "u": [unit(self.ACOLYTE, 3247.0, 10.0), unit(self.SHADRON, 3230.0, 98.0)]},
            {"t": 49000, "e": "dmg", "s": BOSS, "d": TANK, "sp": 56908, "a": 20000, "hp": 99.0},
            aura(50000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
            aura(50000, MAGE, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
            {"t": 52000, "e": "death", "g": WARLOCK, "killer": WARLOCK, "x": 0.0, "y": 0.0, "z": 0.0},
        ], out="wipe")
        records[0]["diff"] = 0
        return records

    def test_the_pace_reads_the_drakes_the_realm_and_the_late_entries(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000011.ndjson", self.records())
            read = sartharion.pace(trace)
            self.assertEqual({trace.name(guid): drake["dead"] for guid, drake in read["drakes"].items()},
                             {"Tenebron": 32000, "Shadron": None})
            self.assertEqual((round(read["lost"]["out"]), read["spent"]["out"]), (990000, 4000))
            self.assertEqual((round(read["lost"]["in"]), read["spent"]["in"]), (10000, 2000))
            self.assertEqual(read["reach"], {"all": 2000, "far": 1000, "wave": 1000, "wave_far": 1000})
            self.assertEqual(sartharion.first_acolyte(trace), (40000, 0.0))
            self.assertEqual([(row["entries"], row["already"], row["late"]) for row in sartharion.acolyte_entries(trace)],
                             [([500, 600, 6000], 0, 1)])
            self.assertEqual(sartharion.both_aura_breaths(trace), [(42000, 33000, True)])
            self.assertEqual((sartharion.realm_dead(trace), sartharion.retreats(trace)), (1, 1))
            text = printed(sartharion, trace)
            self.assertIn("drakes: Tenebron dead 0:32; Shadron 98% at 1:29, 98% at the end; "
                          "Tenebron 0% at the first acolyte 0:40", text)
            self.assertIn("melee out of reach 50%, under a wave 100% of 1 s", text)
            self.assertIn("late entries: Shadron 0:40 1 (+6 s)", text)
            self.assertIn("died shifted 1, retreats 1; Flame Breaths on him under both auras 1, largest 33k, 1 killed him",
                          text)


class DrakeReach(unittest.TestCase):
    FISSURE = 4294968730

    def records(self) -> list[dict]:
        def unit(guid: int, x: float, target: int = 0) -> list:
            return [guid, x, 530.0, 58.0, 0.0, 70.0, 50.0, target]

        def at(when: int, x: float, target: int = DRAKE, *extra: list) -> dict:
            return {"t": when, "e": "snap", "u": [unit(DRAKE, 3254.0, OFFTANK), unit(ROGUE, x, target), *extra]}

        def dodge(when: int, guid: int, x: float) -> dict:
            return {"t": when, "e": "move", "g": guid, "k": "point", "x": x, "y": 530.0, "z": 58.6, "ok": 1, "r": "",
                    "by": sartharion.FISSURE_ACTION, "pr": "forced"}

        return pull("sartharion", 28860, "Sartharion", [
            {"t": 1, "e": "unit", "g": DRAKE, "en": 30452, "n": "Tenebron"},
            {"t": 1, "e": "unit", "g": self.FISSURE, "en": sartharion.FISSURE_ENTRY, "n": "Twilight Fissure"},
            note(200, ROGUE, sartharion.WAVE_KEY, "none"),
            note(16500, ROGUE, sartharion.WAVE_KEY, "left"),
            note(17500, ROGUE, sartharion.WAVE_KEY, "none"),
            note(19500, ROGUE, sartharion.WAVE_KEY, "right"),
            note(20500, ROGUE, sartharion.WAVE_KEY, "none"),
            at(10000, 3256.0),
            at(11000, 3256.0),
            at(12000, 3258.0, DRAKE, unit(self.FISSURE, 3260.0), unit(MAGE, 3263.0)),
            dodge(12100, ROGUE, 3248.0),
            dodge(12150, MAGE, 3250.0),
            dodge(12200, ROGUE, 3247.0),
            at(13000, 3270.0),
            at(17000, 3270.0),
            at(20000, 3270.0),
            at(23000, 3270.0),
            aura(24000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT),
            aura(25000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
            note(25100, ROGUE, sartharion.REENGAGE_KEY, "Sartharion"),
            at(26000, 3270.0),
            at(36000, 3270.0, BOSS),
        ])

    def test_the_reach_reads_each_cause_the_crossings_and_the_reengages(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000016.ndjson", self.records())
            self.assertEqual(dict(sartharion.drake_reach(trace)),
                             {"all": 8000, "in reach": 2000, "fissure": 1000, "wave": 1000, "wave safe": 1000,
                              "walking": 1000, "realm": 1000, "him": 1000})
            self.assertEqual(sartharion.fissure_dodges(trace), {"dodges": 2, "across": 1, "moved": [2]})
            self.assertEqual(sartharion.realm_exits(trace), (1, 1))
            text = printed(sartharion, trace)
            self.assertIn("melee with a drake landed, 8 s: in a drake's reach 25%; out of it walking to its drake 12%, "
                          "within 10 s of a realm exit 12%, in a fissure dodge 12%, under a wave, its drake in a safe "
                          "lane 12%, under a wave, its drake in it 12%, on Sartharion 12%", text)
            self.assertIn("fissure dodges: 2, 1 across the fissure; a fissure moved a median 2 of 1", text)
            self.assertIn("realm exits by damage dealers: 1, re-engaged at once 1", text)


class LoneOffTank(unittest.TestCase):
    ACOLYTE = 4294968720
    WHELP = 4294968721
    GHOUL = 8589934601

    def records(self) -> list[dict]:
        def unit(guid: int, x: float, hp: float, target: int = 0) -> list:
            return [guid, x, 540.0, 58.0, 0.0, hp, 50.0, target]

        def fire_breath(when: int, took: int, absorbed: int, resisted: int, over: int = 0) -> dict:
            return {"t": when, "e": "dmg", "s": BOSS, "d": TANK, "sp": 56908, "a": took, "ab": absorbed, "rs": resisted,
                    "ok": over, "hp": 99.0}

        records = pull("sartharion", 28860, "Sartharion", [
            note(200, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
            note(200, OFFTANK, sartharion.OFFTANK_KEY, "Tenebron spot"),
            note(0, MAGE, sartharion.DEALER_KEY, "1"),
            note(0, TANK, sartharion.TENEBRON_WAIT_KEY, "0"),
            note(40000, OFFTANK, sartharion.TENEBRON_WAIT_KEY, "1"),
            note(45000, TANK, sartharion.TENEBRON_WAIT_KEY, "0"),
            {"t": 1, "e": "unit", "g": DRAKE, "en": 30451, "n": "Shadron", "mhp": 1000000},
            {"t": 1, "e": "unit", "g": self.ACOLYTE, "en": 31218, "n": "Acolyte of Shadron"},
            {"t": 1, "e": "unit", "g": self.WHELP, "en": 30890, "n": "Twilight Whelp"},
            {"t": 1, "e": "unit", "g": self.GHOUL, "en": 24207, "n": "Army of the Dead Ghoul", "own": ROGUE},
            {"t": 30000, "e": "snap", "u": [unit(DRAKE, 3230.0, 100.0, MAGE), unit(OFFTANK, 3259.0, 100.0)]},
            {"t": 30500, "e": "snap", "u": [unit(DRAKE, 3235.0, 100.0, MAGE), unit(self.WHELP, 3247.0, 100.0, self.GHOUL)]},
            {"t": 31000, "e": "snap", "u": [unit(DRAKE, 3240.0, 100.0, OFFTANK), unit(self.WHELP, 3247.0, 90.0, MAGE)]},
            {"t": 32000, "e": "snap", "u": [unit(DRAKE, 3250.0, 99.0, OFFTANK), unit(self.WHELP, 3247.0, 80.0, MAGE)]},
            {"t": 30800, "e": "dmg", "s": DRAKE, "d": MAGE, "sp": 0, "a": 9000, "hp": 99.0},
            {"t": 31500, "e": "dmg", "s": self.WHELP, "d": MAGE, "sp": 0, "a": 3000, "hp": 60.0},
            {"t": 33000, "e": "death", "g": MAGE, "killer": self.WHELP, "x": 0.0, "y": 0.0, "z": 0.0},
            fire_breath(28000, 10000, 3000, 3000),
            {"t": 40000, "e": "snap", "u": [unit(self.ACOLYTE, 3247.0, 100.0)]},
            {"t": 60000, "e": "snap", "u": [unit(self.ACOLYTE, 3247.0, 10.0)]},
            aura(41000, TANK, 48947),
            fire_breath(42000, 15000, 4000, 5000),
            aura(50000, TANK, sartharion.SPELL_TORMENT),
            aura(51000, TANK, 498),
            fire_breath(52000, 16000, 0, 6000),
            fire_breath(62000, 20000, 0, 8000),
            aura(63000, TANK, 498, removed=True),
            note(70500, PRIEST, sartharion.GUARDIAN_SPIRIT_KEY, "ardent"),
            note(71000, PRIEST, sartharion.GUARDIAN_SPIRIT_KEY, "due"),
            aura(71100, TANK, sartharion.SPELL_GUARDIAN_SPIRIT),
            note(71200, PRIEST, sartharion.GUARDIAN_SPIRIT_KEY, "up"),
            fire_breath(72000, 30000, 0, 0, 500),
        ], out="wipe")
        records[0]["diff"] = 0
        return records

    def test_breaths_landings_and_whelps_read_who_took_what(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000015.ndjson", self.records())
            self.assertEqual([(row["gross"], row["gift"], row["torment"], row["button"], row["fire"], row["spirit"],
                               row["killed"]) for row in sartharion.tank_breaths(trace)],
                             [(16000, False, False, False, False, False, False),
                              (24000, True, False, False, True, False, False),
                              (22000, True, True, True, True, False, False), (28000, False, True, True, True, False, False),
                              (30000, False, True, False, True, True, True)])
            self.assertEqual(sartharion.button_breaths(trace), [(51000, 498, 2)])
            self.assertEqual([(landing["t"], landing["first"], landing["held"], landing["hits"])
                              for landing in sartharion.landings(trace)], [(30000, MAGE, 31000, [(30800, MAGE, 9000)])])
            self.assertEqual(sartharion.tenebron_waits(trace), [(40000, 45000)])
            read = sartharion.whelps(trace)
            self.assertEqual((dict(read["spent"]), dict(read["dealt"])), ({"pet": 500, "kept out": 1500}, {"kept out": 3000}))
            text = printed(sartharion, trace)
            self.assertIn("  Shadron up, Torment: 2, median 30k before resist and absorb, 30k through; under a button 1, "
                          "Fire Resistance Aura 2, Guardian Spirit 1, 1 killed him", text)
            self.assertIn("  breaths each button covered: 498 0:51 2", text.replace("spell ", ""))
            self.assertIn("  Guardian Spirit calls: ardent 1, due 1, up 1\n", text)
            self.assertIn("Shadron lands 0:30, off-tank, 29 yd off: on Frost (ranged) first, the off-tank held it 1.0 s "
                          "later; hits on others in 10 s: Frost 9k", text)
            self.assertIn("squad waited for Tenebron: 0:40-0:45", text)
            self.assertIn("Twilight Whelps: 1, from 0:30, alive 2 s each; on kept out 75%, pet 25%", text)
            self.assertIn("  dealt: kept out 3k; dead to them: Frost (kept out) 0:33", text)
            self.assertNotIn("Guardian Spirit keep", text)

    def test_the_spirit_keep_reads_its_hold_and_its_yield_to_the_off_tank(self):
        records = self.records()
        records[-1:-1] = [
            note(10000, PRIEST, sartharion.SPIRIT_KEEP_KEY, "keep"),
            note(55000, PRIEST, sartharion.SPIRIT_KEEP_KEY, "offtank"),
            {"t": 55000, "e": "snap", "u": [[OFFTANK, 3266.0, 561.0, 58.0, 0.0, 18.0, 60.0, DRAKE]]},
            {"t": 55100, "e": "cast", "s": PRIEST, "sp": sartharion.SPELL_GUARDIAN_SPIRIT, "tgt": OFFTANK},
            {"t": 58000, "e": "heal", "s": OFFTANK, "d": OFFTANK, "sp": sartharion.SPELL_GUARDIAN_SPIRIT_SAVE,
             "a": 24000, "oh": 0, "hp": 55.0},
            note(56000, PRIEST, sartharion.SPIRIT_KEEP_KEY, "keep"),
            {"t": 74000, "e": "snap", "u": [[OFFTANK, 3266.0, 561.0, 58.0, 0.0, 100.0, 60.0, DRAKE]]},
            {"t": 75000, "e": "cast", "s": PRIEST, "sp": sartharion.SPELL_GUARDIAN_SPIRIT, "tgt": OFFTANK},
        ]
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000017.ndjson", records)
            self.assertEqual(sartharion.spirit_keep(trace),
                             {"keep": [10000, 56000], "offtank": [55000], "casts": [55100, 75000],
                              "health": [18.0, 100.0], "saved": [True, False]})
            text = printed(sartharion, trace)
            self.assertIn("  Guardian Spirit calls: ardent 1, due 1, up 1\n", text)
            self.assertIn("  Guardian Spirit keep: held the class node 2, first 0:10; let it go to the off-tank 1, "
                          "first 0:55; cast on the off-tank 0:55 at 18% saved him, 1:15 at 100% no save\n", text)

    def test_both_aura_breaths_read_the_wave_the_healer_and_the_spirit_priests_cast(self):
        records = self.records()
        records[-1:-1] = [
            {"t": 1, "e": "spell", "sp": 48072, "n": "Prayer of Healing"},
            {"t": 50000, "e": "haz", "sp": sartharion.SPELL_TSUNAMI_AURA, "shape": "wave", "side": "right", "y": 548,
             "half": 8.5, "x": 3286.0, "z": 58.0, "ttl": 11000},
            {"t": 51500, "e": "snap", "u": [[TANK, 3200.0, 540.0, 58.0, 0.0, 70.0, 0.0, BOSS],
                                            [PRIEST, 3244.0, 540.0, 58.0, 0.0, 100.0, 80.0, 0]]},
            {"t": 50500, "e": "cast", "s": PRIEST, "sp": 48072, "tgt": 0, "ct": 2500},
            {"t": 60500, "e": "cast", "s": PRIEST, "sp": 48072, "tgt": 0, "ct": 1000},
        ]
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000016.ndjson", records)
            read = sartharion.breath_cover(trace)
            self.assertEqual([(row["t"], row["wave"], row["age"], row["healer"], round(row["distance"]), row["casting"])
                              for row in read], [(52000, "right", 2000, PRIEST, 44, {PRIEST: 48072})])
            text = printed(sartharion, trace)
            self.assertIn("Flame Breaths on Bulwark under both auras: 1\n  0:52 right wave 2 s in, nearest healer Mend "
                          "44 yd, under a button and Fire Resistance Aura, 22k before resist and absorb, 16k through; "
                          "Mend casting Prayer of Healing 48072\n", text)

    def test_a_cast_cut_before_the_breath_lands_is_not_read_as_running(self):
        prayer = {"t": 50500, "e": "cast", "s": PRIEST, "sp": 48072, "tgt": 0, "ct": 2500}
        variants = {
            "proc": ([{"t": 51000, "e": "cast", "s": PRIEST, "sp": 15359, "tgt": TANK, "tr": 1}], 48072),
            "spirit": ([{"t": 51000, "e": "cast", "s": PRIEST, "sp": sartharion.SPELL_GUARDIAN_SPIRIT, "tgt": TANK}],
                       None),
            "interrupt": ([note(50700, PRIEST, sartharion.GUARDIAN_SPIRIT_KEY, "interrupt")], None),
        }
        for name, (extra, expected) in variants.items():
            with self.subTest(name), tempfile.TemporaryDirectory() as folder:
                records = self.records()
                records[-1:-1] = [prayer, *extra]
                trace = load(folder, "615_9_sartharion_1792000017.ndjson", records)
                self.assertEqual([row["casting"] for row in sartharion.breath_cover(trace)], [{PRIEST: expected}])


class ShadronsLaterAcolytes(unittest.TestCase):
    FIRST = 4294968730
    LATER = 4294968731
    VESPERONS = 4294968732
    BLAZE = 4294968733

    def records(self, probed: bool) -> list[dict]:
        def unit(guid: int, hp: float, target: int = 0) -> list:
            return [guid, 3247.0, 540.0, 58.0, 0.0, hp, 50.0, target]

        probes = [
            note(0, 0, sartharion.GIFT_KEY, "0"),
            note(0, 0, sartharion.SHADRON_TRIP_KEY, "0"),
            note(20000, 0, sartharion.GIFT_KEY, "1"),
            note(30000, 0, sartharion.GIFT_KEY, "0"),
            note(30000, 0, sartharion.SHADRON_TRIP_KEY, "1"),
            note(40000, 0, sartharion.GIFT_KEY, "1"),
        ]
        return pull("sartharion", 28860, "Sartharion", [
            note(200, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
            note(0, MAGE, sartharion.DEALER_KEY, "1"),
            note(0, ROGUE, sartharion.SQUAD_KEY, "1"),
            {"t": 1, "e": "unit", "g": DRAKE, "en": 30451, "n": "Shadron", "mhp": 1000000},
            {"t": 1, "e": "unit", "g": self.FIRST, "en": 31218, "n": "Acolyte of Shadron"},
            {"t": 1, "e": "unit", "g": self.LATER, "en": 31218, "n": "Acolyte of Shadron"},
            {"t": 1, "e": "unit", "g": self.VESPERONS, "en": 31219, "n": "Acolyte of Vesperon"},
            {"t": 1, "e": "unit", "g": self.BLAZE, "en": 30643, "n": "Lava Blaze"},
            *(probes if probed else []),
            aura(20000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT),
            {"t": 20000, "e": "snap", "u": [unit(self.FIRST, 100.0), unit(DRAKE, 90.0)]},
            {"t": 30000, "e": "snap", "u": [unit(self.FIRST, 2.0), unit(DRAKE, 88.0)]},
            aura(30000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
            {"t": 44000, "e": "snap", "u": [unit(DRAKE, 80.0), unit(MAGE, 100.0, DRAKE)]},
            {"t": 45000, "e": "snap", "u": [unit(DRAKE, 78.0), unit(MAGE, 100.0, DRAKE)]},
            {"t": 46000, "e": "snap", "u": [unit(DRAKE, 76.0), unit(MAGE, 100.0, self.BLAZE)]},
            aura(50000, TANK, sartharion.SPELL_TORMENT),
            aura(50000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT),
            {"t": 50000, "e": "snap", "u": [unit(self.VESPERONS, 100.0), unit(self.LATER, 100.0), unit(DRAKE, 70.0)]},
            {"t": 60000, "e": "snap", "u": [unit(self.VESPERONS, 2.0), unit(self.LATER, 95.0), unit(DRAKE, 68.0)]},
            aura(60000, TANK, sartharion.SPELL_TORMENT, removed=True),
            {"t": 62000, "e": "snap", "u": [unit(self.LATER, 95.0)]},
            aura(62000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
            {"t": 70000, "e": "death", "g": TANK, "killer": BOSS, "x": 0.0, "y": 0.0, "z": 0.0},
        ], out="wipe")

    def test_the_gift_comes_from_its_note_and_the_later_ones_run_to_his_or_the_tanks_death(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000016.ndjson", self.records(True))
            self.assertEqual(sartharion.gift_spans(trace), [(20000, 30000), (40000, 90000)])
            self.assertEqual([guid for _, _, guid in sartharion.entered_acolytes(trace)], [self.FIRST, self.VESPERONS])
            read = sartharion.shadron_acolytes(trace)
            self.assertEqual((read["first"], read["done"], read["later"], read["until"]),
                             ((20000, 30000), 30000, [(40000, 70000)], 70000))
            self.assertEqual((read["gift"], read["torment"], read["both"], read["alone"]), (40000, 10000, 10000, 2000))
            self.assertEqual((read["lost"], dict(read["on"])), (120000.0, {"drakes": 2000, "adds": 1000}))
            text = printed(sartharion, trace)
            self.assertIn("Shadron's first acolyte 0:20-0:30, he at 88%, the raid stops entering for them 0:30; 70% at "
                          "Vesperon's 0:50, alive at the end", text)
            self.assertIn("  until 1:10 (Shadron or the main tank dead): Gift 40 s, Torment 10 s, both 10 s", text)
            self.assertIn("  later acolytes of his up 30 s, squad bots inside for one alone 2 s; no damage dealer shifted 3 s, "
                          "the drakes lose 40.0k a second, the one kept out on drakes 67%, adds 33%", text)

    def test_without_the_note_the_gift_is_the_acolytes_life(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000017.ndjson", self.records(False))
            self.assertEqual(sartharion.gift_spans(trace), [(20000, 30000), (50000, 62000)])
            self.assertEqual(len(sartharion.entered_acolytes(trace)), 3)


class VesperonTrips(unittest.TestCase):
    ACOLYTE = 4294968740
    SHADRONS = 4294968741
    SUMMONED = 4294968742

    def records(self) -> list[dict]:
        def unit(guid: int, hp: float) -> list:
            return [guid, 3247.0, 540.0, 58.0, 0.0, hp, 50.0, 0]

        def hit(when: int, source: int, victim: int, spell: int, amount: int) -> dict:
            return {"t": when, "e": "dmg", "s": source, "d": victim, "sp": spell, "a": amount, "hp": 50.0}

        return pull("sartharion", 28860, "Sartharion", [
            note(200, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
            *(note(0, guid, sartharion.SQUAD_KEY, "1") for guid in (ROGUE, WARLOCK, PRIEST)),
            {"t": 1, "e": "unit", "g": self.ACOLYTE, "en": 31219, "n": "Acolyte of Vesperon"},
            {"t": 1, "e": "unit", "g": self.SHADRONS, "en": 31218, "n": "Acolyte of Shadron"},
            aura(20000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT),
            {"t": 20000, "e": "snap", "u": [unit(self.ACOLYTE, 100.0), unit(self.SHADRONS, 100.0)]},
            aura(22000, PRIEST, sartharion.SPELL_TWILIGHT_SHIFT),
            hit(23000, ROGUE, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT_DOT, 2000),
            hit(24000, self.SHADRONS, PRIEST, 0, 3000),
            hit(25000, self.ACOLYTE, PRIEST, sartharion.SPELL_TORMENT_PROC, 2400),
            {"t": 26000, "e": "haz", "sp": sartharion.SPELL_TSUNAMI_AURA, "shape": "wave", "x": 3211.0, "y": 532.0,
             "side": "left", "half": 8.5, "ms": 11000},
            aura(28000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
            aura(29000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT),
            {"t": 29500, "e": "snap", "u": [unit(self.ACOLYTE, 12.0)]},
            {"t": 30000, "e": "death", "g": ROGUE, "killer": ROGUE, "x": 0.0, "y": 0.0, "z": 0.0},
            aura(30000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
            {"t": 32000, "e": "snap", "u": [unit(self.ACOLYTE, 3.0)]},
            aura(32000, PRIEST, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
            {"t": 33000, "e": "dmg", "s": self.ACOLYTE, "d": PRIEST, "sp": sartharion.SPELL_TORMENT_PROC, "a": 1600,
             "hp": 50.0},
        ])

    def test_a_trip_reads_the_squad_the_visits_and_the_dead(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000018.ndjson", self.records())
            trips = sartharion.vesperon_trips(trace)
            self.assertEqual([(trip["t"], trip["end"], trip["hp"], trip["dealers"], trip["healers"], trip["entries"],
                               trip["visits"], trip["dead"], trip["tank"]) for trip in trips],
                             [(20000, 32000, 3.0, 2, 1, [0, 2000], 3, [(30000, ROGUE, 12.0, True)], None)])
            read = sartharion.realm_hits(trace)
            self.assertEqual(dict(read["spent"]), {"melee": 9000, "heal": 10000})
            self.assertEqual(dict(read["hits"]), {("melee", "Twilight Shift"): 2000, ("heal", "Acolyte of Shadron"): 3000,
                                                  ("heal", "Torment"): 2400})
            self.assertEqual(dict(read["healers"]), {"inside": 1, "outside": 1, "dealt": 4000})
            text = printed(sartharion, trace)
            self.assertIn("Vesperon's acolytes: 1, 1 killed, 1 dead in the realm", text)
            self.assertIn("  0:20 12 s, 3% left; alive 2 damage dealers, 1 healer(s); entered +0, +2 s, 3 visits; dead: "
                          "Shiv (melee) 0:30 at 12%, left wave", text)
            self.assertIn("  heal in there 10 s: Acolyte of Shadron 0.3k a second, Torment 0.2k a second", text)
            self.assertIn("  Torment on a healer's own damage: 1 inside, 1 outside, 4k", text)


class RealmExits(unittest.TestCase):
    ACOLYTE = 4294968740

    def records(self) -> list[dict]:
        def rogue(when: int, hp: float) -> dict:
            return {"t": when, "e": "snap", "u": [[ROGUE, 3247.29, 545.0, 58.9, 0.0, hp, 50.0, self.ACOLYTE]]}

        return pull("sartharion", 28860, "Sartharion", [
            note(200, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
            *(note(0, guid, sartharion.SQUAD_KEY, "1") for guid in (ROGUE, WARLOCK, PRIEST)),
            {"t": 1, "e": "unit", "g": self.ACOLYTE, "en": 31219, "n": "Acolyte of Vesperon"},
            {"t": 15000, "e": "death", "g": WARLOCK, "killer": BOSS, "x": 0.0, "y": 0.0, "z": 0.0},
            note(15000, TANK, sartharion.SQUAD_SHORT_KEY, "1"),
            aura(20000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT),
            note(21000, PRIEST, sartharion.REALM_KEY, "short"),
            note(0, TANK, sartharion.FINISH_SHADRON_KEY, "0"),
            note(26000, PRIEST, sartharion.FINISH_SHADRON_KEY, "1"),
            note(26000, PRIEST, sartharion.REALM_KEY, "shadron"),
            note(28000, TANK, sartharion.FINISH_SHADRON_KEY, "1"),
            note(31000, TANK, sartharion.FINISH_SHADRON_KEY, "0"),
            rogue(21000, 60.0),
            {"t": 22500, "e": "haz", "sp": sartharion.SPELL_TSUNAMI_AURA, "shape": "wave", "x": 3211.0, "y": 532.0,
             "side": "left", "half": 8.5, "ms": 11000},
            rogue(23000, 35.0),
            note(23100, ROGUE, sartharion.REALM_KEY, "retreat"),
            {"t": 24500, "e": "snap", "u": [[self.ACOLYTE, 3247.0, 540.0, 58.0, 0.0, 40.0, 0.0, ROGUE]]},
            {"t": 25000, "e": "death", "g": ROGUE, "killer": ROGUE, "x": 0.0, "y": 0.0, "z": 0.0},
            aura(25000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
        ])

    def test_a_realm_death_reads_the_leave_line_the_wave_and_the_short_squad(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000019.ndjson", self.records())
            found = sartharion.realm_deaths(trace)
            self.assertEqual([(row["t"], row["g"], row["under"][0], row["retreat"], row["acolyte"], row["wave"],
                               row["outrun"], row["short"]) for row in found],
                             [(25000, ROGUE, 23000, 23100, 40.0, 22500, 23000, True)])
            self.assertAlmostEqual(found[0]["under"][1], 7.42, places=2)
            text = printed(sartharion, trace)
            self.assertIn("squad short: from 0:15.000; kept out of Vesperon's acolyte 1 bot(s), gave up inside 0", text)
            self.assertEqual(sartharion.shadron_holds(trace), [(26000, 31000)])
            self.assertIn("Shadron finished before Vesperon's acolyte: 0:26-0:31; held out 1 bot(s)", text)
            self.assertIn("realm deaths: 1; under the leave line first 1, called out 1, under a left wave 1 (1 could "
                          "outrun it), squad short 1", text)
            self.assertIn("  0:25.000 Shiv (melee): under the line 0:23.000 7 yd out, called out 0:23.100; acolyte 40%; "
                          "left wave 0:22.500, outrun from 0:23.000; squad short", text)

    def test_a_wave_too_old_to_outrun_reads_no_outrun(self):
        late = {"t": 18000, "e": "haz", "sp": sartharion.SPELL_TSUNAMI_AURA, "shape": "wave", "x": 3211.0,
                "y": 532.0, "side": "left", "half": 8.5, "ms": 11000}
        records = [rec for rec in self.records() if rec.get("e") != "haz"]
        records.insert(4, late)
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000020.ndjson", records)
            self.assertEqual([(row["wave"], row["outrun"]) for row in sartharion.realm_deaths(trace)], [(18000, None)])


class LastStretch(unittest.TestCase):
    BLAZE = 4294968710
    SECOND = 4294968711
    CYCLONE = 4294968712
    TSUNAMI = 4294968713

    def records(self, probed: bool) -> list[dict]:
        def unit(guid: int, x: float, y: float, hp: float, target: int = 0) -> list:
            return [guid, x, y, 58.0, 0.0, hp, 50.0, target]

        def boss(hp: float) -> list:
            return unit(BOSS, 3231.0, 504.0, hp, TANK)

        drakes = [(DRAKE, 30452, "Tenebron"), (DRAKE + 10, 30451, "Shadron"), (DRAKE + 11, 30449, "Vesperon")]
        return pull("sartharion", 28860, "Sartharion", [
            note(200, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
            *([note(0, 0, sartharion.DRAKES_GONE_KEY, "0"), note(30000, 0, sartharion.DRAKES_GONE_KEY, "1")]
              if probed else []),
            {"t": 1, "e": "unit", "g": BOSS, "en": 28860, "n": "Sartharion", "mhp": 1000000, "b": 1},
            *({"t": 1, "e": "unit", "g": guid, "en": entry, "n": name} for guid, entry, name in drakes),
            {"t": 1, "e": "unit", "g": self.BLAZE, "en": 30643, "n": "Lava Blaze"},
            {"t": 1, "e": "unit", "g": self.SECOND, "en": 30643, "n": "Lava Blaze"},
            {"t": 1, "e": "unit", "g": self.CYCLONE, "en": 30648, "n": "Fire Cyclone"},
            {"t": 1, "e": "unit", "g": self.TSUNAMI, "en": 30616, "n": "Flame Tsunami"},
            note(31000, MAGE, sartharion.BRAKE_KEY, "1"),
            note(32500, MAGE, sartharion.BRAKE_KEY, "0"),
            {"t": 32500, "e": "haz", "sp": sartharion.SPELL_TSUNAMI_AURA, "shape": "wave", "side": "right",
             "ttl": 11000},
            {"t": 30000, "e": "snap", "u": [boss(70.0), *(unit(guid, 3266.0, 556.0, 0.5) for guid, *_ in drakes),
                                            unit(ROGUE, 3247.0, 514.0, 100.0, DRAKE)]},
            {"t": 31000, "e": "snap", "u": [boss(70.0), unit(self.BLAZE, 3248.0, 530.0, 100.0, MAGE),
                                            unit(ROGUE, 3247.0, 514.0, 100.0, BOSS),
                                            unit(MAGE, 3248.0, 535.0, 100.0, self.BLAZE)]},
            {"t": 32000, "e": "snap", "u": [boss(60.0), unit(self.BLAZE, 3248.0, 530.0, 50.0, MAGE),
                                            unit(ROGUE, 3247.0, 520.0, 100.0, BOSS),
                                            unit(MAGE, 3248.0, 535.0, 100.0, self.BLAZE)]},
            {"t": 33000, "e": "snap", "u": [boss(9.0), unit(self.BLAZE, 3248.0, 530.0, 50.0, MAGE),
                                            unit(self.SECOND, 3247.0, 516.0, 100.0, ROGUE),
                                            unit(ROGUE, 3247.0, 535.0, 100.0, BOSS),
                                            unit(MAGE, 3248.0, 535.0, 100.0, BOSS)]},
            {"t": 34000, "e": "snap", "u": [boss(7.0), unit(ROGUE, 3247.0, 535.0, 100.0, self.SECOND),
                                            unit(MAGE, 3248.0, 535.0, 100.0)]},
            {"t": 31500, "e": "dmg", "s": BOSS, "d": ROGUE, "sp": 58957, "a": 4000, "hp": 80.0},
            {"t": 31600, "e": "dmg", "s": self.BLAZE, "d": MAGE, "sp": 0, "a": 4000, "hp": 80.0},
            {"t": 33500, "e": "dmg", "s": self.CYCLONE, "d": ROGUE, "sp": 57591, "a": 6000, "hp": 80.0},
            {"t": 33600, "e": "dmg", "s": self.TSUNAMI, "d": ROGUE, "sp": 57491, "a": 1940, "hp": 80.0},
            {"t": 33700, "e": "death", "g": PRIEST, "killer": self.CYCLONE, "x": 0.0, "y": 0.0, "z": 0.0},
        ])

    def test_the_stretch_reads_his_pace_the_targets_and_the_blazes(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000012.ndjson", self.records(True))
            read = sartharion.stretch(trace)
            self.assertEqual((read["start"], read["end"], read["flood"], read["most"]), (30000, 90000, 33000, 2))
            tally = read["tally"]
            self.assertEqual((tally["before", "ms"], round(tally["before", "lost"]), tally["flood", "ms"],
                              round(tally["flood", "lost"])), (2000, 100000, 2000, 530000))
            self.assertEqual((tally["before", "melee", "him"], tally["flood", "melee", "him"],
                              tally["flood", "melee", "blazes"]), (2000, 1000, 1000))
            self.assertEqual((tally["before", "ranged", "blazes"], tally["flood", "ranged", "him"],
                              tally["flood", "ranged", "nobody"]), (2000, 1000, 1000))
            self.assertEqual((tally["reach", "still", "near"], tally["reach", "still", "all"],
                              tally["reach", "turned", "near"], tally["reach", "turned", "all"]), (1000, 2000, 0, 2000))
            self.assertEqual(tally["ranged", "braked"], 2000)
            self.assertEqual(dict(read["spawned"]), {"before": 1, "flood": 1})
            self.assertEqual(dict(read["victims"]), {"ranged": 3000, "melee": 1000})
            self.assertEqual({name: count for name, count in read["hits"].items() if count},
                             {"Tail Lash": 1, "Flame Tsunami": 1})
            self.assertEqual(dict(read["taken"]), {("before", "blazes"): 4000, ("flood", "Lava Strike"): 6000})
            self.assertEqual(read["dead"], [(33700, PRIEST)])
            text = printed(sartharion, trace)
            self.assertIn("after the last drake 0:30: Sartharion 70%, 10% at 0:33, kill 1:30, 60 s; over 10% 2 s, he "
                          "loses 50k a second; under 10% 2 s, he loses 265k a second", text)
            self.assertIn("melee on him 100% / 50%, on blazes 0% / 50%, on nobody 0% / 0% (over / under 10%); on him and "
                          "in reach 50% else, 0% in a right wave's 15 s", text)
            self.assertIn("ranged on blazes 100% / 0%, on him 0% / 50%, on nobody 0% / 50%; threat brake held melee "
                          "0%, ranged 50%", text)
            self.assertIn("Lava Blazes: over 10% 1, 1.0 up; under 10% 1, 1.0 up; 2 at most; on ranged 75%, melee 25%",
                          text)
            self.assertIn("on the raid a second: over 10% Lava Strike 0.0k, blazes 2.0k; under 10% Lava Strike 3.0k, "
                          "blazes 0.0k; hits on melee: Tail Lash 1, Flame Tsunami 1", text)
            self.assertIn("dead after it: 1 (heal 1)", text)

    def test_without_the_note_the_stretch_starts_at_the_last_drakes_last_snapshot(self):
        with tempfile.TemporaryDirectory() as folder:
            records = self.records(False)
            self.assertEqual(sartharion.drakes_gone(load(folder, "615_9_sartharion_1792000013.ndjson", records)), 30000)
            alive = [rec for rec in records if not (rec["e"] == "unit" and rec.get("en") == 30449)]
            self.assertIsNone(sartharion.drakes_gone(load(folder, "615_9_sartharion_1792000014.ndjson", alive)))


class Finishes(unittest.TestCase):
    SHADRON = DRAKE + 10
    VESPERON = DRAKE + 11
    BLAZE = 4294968740
    SECOND = 4294968741

    def records(self, taken: bool) -> list[dict]:
        def unit(guid: int, hp: float, target: int = 0) -> list:
            return [guid, 3247.0, 530.0, 58.0, 0.0, hp, 50.0, target]

        def row(when: int, *units: list) -> dict:
            return {"t": when, "e": "snap", "u": [unit(BOSS, 9.0 if when >= 66000 else 70.0, TANK), *units]}

        trip = [aura(22000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT),
                aura(33000, ROGUE, sartharion.SPELL_TWILIGHT_SHIFT, removed=True),
                aura(39000, MAGE, sartharion.SPELL_TWILIGHT_SHIFT),
                aura(39500, MAGE, sartharion.SPELL_TWILIGHT_SHIFT, removed=True)] if taken else []
        return pull("sartharion", 28860, "Sartharion", [
            note(200, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
            note(0, 0, sartharion.GIFT_KEY, "0"),
            note(20000, 0, sartharion.GIFT_KEY, "1"),
            note(30000, 0, sartharion.GIFT_KEY, "0"),
            note(0, 0, sartharion.FINISH_VESPERON_KEY, "0"),
            note(50000, 0, sartharion.FINISH_VESPERON_KEY, "1"),
            note(56000, 0, sartharion.FINISH_VESPERON_KEY, "0"),
            note(0, 0, sartharion.DRAKES_GONE_KEY, "0"),
            note(56000, 0, sartharion.DRAKES_GONE_KEY, "1"),
            {"t": 1, "e": "unit", "g": self.SHADRON, "en": 30451, "n": "Shadron"},
            {"t": 1, "e": "unit", "g": self.VESPERON, "en": 30449, "n": "Vesperon"},
            {"t": 1, "e": "unit", "g": self.BLAZE, "en": 30643, "n": "Lava Blaze"},
            {"t": 1, "e": "unit", "g": self.SECOND, "en": 30643, "n": "Lava Blaze"},
            *trip,
            row(19000, unit(self.SHADRON, 52.0), unit(TANK, 90.0)),
            row(25000, unit(self.SHADRON, 30.0), unit(TANK, 41.0)),
            row(36000, unit(self.SHADRON, 0.5), unit(TANK, 90.0)),
            row(49000, unit(self.VESPERON, 28.0), unit(TANK, 90.0)),
            aura(50000, TANK, sartharion.SPELL_TORMENT),
            row(52000, unit(self.VESPERON, 12.0), unit(TANK, 33.0)),
            row(56000, unit(self.VESPERON, 0.5), unit(TANK, 60.0)),
            aura(56000, TANK, sartharion.SPELL_TORMENT, removed=True),
            row(62000, unit(self.BLAZE, 100.0, PRIEST), unit(MAGE, 100.0, BOSS), unit(WARLOCK, 100.0, BOSS)),
            row(63000, unit(self.BLAZE, 100.0, PRIEST), unit(MAGE, 100.0, BOSS), unit(WARLOCK, 100.0, BOSS)),
            row(64000, unit(self.BLAZE, 80.0, PRIEST), unit(MAGE, 100.0, self.BLAZE), unit(WARLOCK, 100.0, BOSS)),
            row(65000, unit(self.BLAZE, 60.0, OFFTANK), unit(MAGE, 100.0, self.BLAZE), unit(WARLOCK, 100.0, BOSS)),
            row(66000, unit(self.SECOND, 100.0, OFFTANK), unit(MAGE, 100.0, BOSS), unit(WARLOCK, 100.0, self.SECOND)),
            {"t": 67000, "e": "death", "g": PRIEST, "killer": self.SECOND, "x": 0.0, "y": 0.0, "z": 0.0},
        ])

    def test_each_trip_the_stays_and_the_ranged_after_the_drakes(self):
        with tempfile.TemporaryDirectory() as folder:
            read = sartharion.finishes(load(folder, "615_9_sartharion_1792000030.ndjson", self.records(True)))
            self.assertEqual([(stint["entry"], stint["t"], stint["hp"], stint["entered"], stint["dead"], stint["lowest"],
                               stint["kept_out"]) for stint in read["stints"]],
                             [(30451, 20000, 52.0, 1, 36000, 41.0, False), (30449, 50000, 28.0, 0, 56000, 33.0, True)])
            self.assertEqual((read["nobody"], read["linger"]), (1, 3000))
            self.assertEqual(read["dead"], [(67000, True)])
            tally = read["after"]
            self.assertEqual([tally["before", kind] for kind in ("all", "him", "loose", "blaze")], [8000, 6000, 1000, 1000])
            self.assertEqual([tally["flood", kind] for kind in ("all", "him", "blaze")], [2000, 1000, 1000])
            self.assertEqual((tally["before", "loose_ms"], tally["before", "held", "heal"], tally["flood", "held", "tank"]),
                             (1000, 3000, 1000))

    def test_a_bot_that_leaves_while_the_aura_is_up_stayed_for_nobody_no_time(self):
        with tempfile.TemporaryDirectory() as folder:
            records = self.records(False)
            records[-1:-1] = [aura(21000, WARLOCK, sartharion.SPELL_TWILIGHT_SHIFT),
                              aura(29000, WARLOCK, sartharion.SPELL_TWILIGHT_SHIFT, removed=True)]
            records.sort(key=lambda rec: rec.get("t", -1))
            read = sartharion.finishes(load(folder, "615_9_sartharion_1792000033.ndjson", records))
            self.assertEqual((read["nobody"], read["linger"]), (0, 0))
        self.assertEqual(sartharion.longest_outside(10, 90, [(5, 30), (20, 25), (40, 60), (95, 99)]), 30)

    def test_the_section_prints_taken_and_skipped_trips(self):
        with tempfile.TemporaryDirectory() as folder:
            text = printed(sartharion, load(folder, "615_9_sartharion_1792000031.ndjson", self.records(True)))
            self.assertIn("  Shadron at Gift 0:20.000: 52%, trip taken by 1, dead 16.0 s later; Gift 10.0 s, main tank's "
                          "lowest 41%\n", text)
            self.assertIn("  Vesperon at Torment 0:50.000: 28%, trip skipped (called to finish him), dead 6.0 s later; "
                          "Torment 6.0 s, main tank's lowest 33%\n", text)
            self.assertIn("realm entries with no living drake's acolyte up 1, longest stay without one 3.0 s", text)

    def test_the_main_tanks_death_under_an_aura_counts_and_a_dead_drakes_acolyte_does_not(self):
        with tempfile.TemporaryDirectory() as folder:
            records = self.records(False)
            records.insert(-1, {"t": 25500, "e": "death", "g": TANK, "killer": BOSS, "x": 0.0, "y": 0.0, "z": 0.0})
            records.insert(-1, note(70000, 0, sartharion.GIFT_KEY, "1"))
            records.sort(key=lambda rec: rec.get("t", -1))
            read = sartharion.finishes(load(folder, "615_9_sartharion_1792000032.ndjson", records))
            self.assertEqual([(stint["entry"], stint["buried"], stint["entered"]) for stint in read["stints"]],
                             [(30451, 25500, 0), (30449, None, 0)])

    def test_many_pulls_read_as_medians_per_composition(self):
        with tempfile.TemporaryDirectory() as folder:
            paths = []
            for name, taken, off in (("a", True, 6), ("b", False, 6), ("c", False, 11)):
                records = self.records(taken)
                records[0]["roster"][0]["c"], records[0]["roster"][1]["c"] = 2, off
                paths.append(load(folder, f"615_9_sartharion_179200004{'abc'.index(name)}.ndjson", records).path)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                self.assertEqual(sartharion.across(paths), 0)
            text = out.getvalue()
            self.assertIn("A: 2 pull(s), 2 kill(s) 1:30 (1:30-1:30)\n", text)
            self.assertIn("C: 1 pull(s)", text)
            self.assertIn("all: 3 pull(s)", text)
            self.assertIn("  Shadron, 2 Gift(s): 52% (52-52), trips taken 1, skipped 1; dead 16.0 s later (16.0-16.0); Gift "
                          "10.0 s (10.0-10.0), main tank's lowest 41% (41%), dead under it in 0\n", text)
            self.assertIn("dead 3 in 3 pull(s), 3 to a blaze", text)


class OffTanksAtThePile(unittest.TestCase):
    BLAZE = 4294968710

    def records(self) -> list[dict]:
        def unit(guid: int, x: float, y: float, target: int = 0) -> list:
            return [guid, x, y, 58.0, 0.0, 100.0, 50.0, target]

        def at_pile(when: int) -> dict:
            return {"t": when, "e": "snap", "u": [unit(BOSS, 3231.0, 504.0, TANK), unit(ROGUE, 3242.0, 517.0, BOSS),
                                                  unit(OFFTANK, 3246.0, 520.0, self.BLAZE),
                                                  unit(self.BLAZE, 3247.0, 521.0, OFFTANK)]}

        def cast(when: int, spell: int, target: int) -> dict:
            return {"t": when, "e": "cast", "s": MAGE, "sp": spell, "tgt": target}

        return pull("sartharion", 28860, "Sartharion", [
            note(200, TANK, sartharion.CORRIDOR_KEY, "tank 513.0"),
            note(0, 0, sartharion.DRAKES_GONE_KEY, "0"),
            note(30000, 0, sartharion.DRAKES_GONE_KEY, "1"),
            note(30500, OFFTANK, sartharion.OFFTANK_KEY, "pile"),
            note(31200, OFFTANK, sartharion.BRAKE_KEY, "1"),
            note(31800, OFFTANK, sartharion.BRAKE_KEY, "0"),
            {"t": 1, "e": "unit", "g": self.BLAZE, "en": 30643, "n": "Lava Blaze"},
            {"t": 30000, "e": "snap", "u": [unit(BOSS, 3231.0, 504.0, TANK), unit(ROGUE, 3242.0, 517.0, BOSS),
                                            unit(OFFTANK, 3266.0, 556.0),
                                            unit(self.BLAZE, 3248.0, 535.0, MAGE)]},
            at_pile(31000),
            at_pile(32000),
            cast(31500, sartharion.SPELL_MISDIRECTION, OFFTANK),
            cast(31600, 49052, self.BLAZE),
            cast(31700, 49052, self.BLAZE),
            cast(31800, 49052, BOSS),
            cast(31900, 49052, BOSS),
        ])

    def test_the_pile_reads_the_off_tank_the_blazes_and_the_misdirections(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000015.ndjson", self.records())
            read = sartharion.pile(trace)
            self.assertEqual(read["tanks"], {OFFTANK: "off-tank"})
            self.assertEqual((read["seen"][OFFTANK]["near"], read["seen"][OFFTANK]["blaze"]), (2000, 2000))
            self.assertEqual(read["braked"], [(31200, OFFTANK)])
            self.assertEqual(dict(read["misdirections"]),
                             {("cast", "off-tank"): 1, ("shot", "blaze"): 2, ("shot", "him"): 1})
            text = printed(sartharion, trace)
            self.assertIn("off-tanks after the last drake 0:30: anchors pile 1", text)
            self.assertIn("  off-tank Aegis: pile 5 yd, him 22 yd (medians); within 8 yd of the pile 100%, on a blaze "
                          "100%", text)
            self.assertIn("  Lava Blazes on: off-tank 100%\n", text)
            self.assertIn("  Lava Blaze time with melee within 8 yd: 1+ 100%, 3+ 0%", text)
            self.assertIn("  threat brake on an off-tank: 1, first 0:31.200 Aegis", text)
            self.assertIn("  Misdirection onto: off-tank 1; its shots on: blaze 2, him 1", text)


class UnprobedPull(unittest.TestCase):
    def test_every_probe_the_reader_reads_shows_as_missing(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000001.ndjson", pull("sartharion", 28860, "Sartharion", []))
            missing = os_common.missing_probes(trace, sartharion.ENCOUNTER, sartharion.PROBE_KEYS)
            self.assertTrue(set(sartharion.PROBE_KEYS) <= set(missing))


class DrakePulls(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        portal_x, portal_y, portal_z = shadron.PORTAL
        cls.shadron = load(cls.folder.name, "615_9_shadron_1792000002.ndjson", drake_pull("shadron", 30451, "Shadron", [
            note(100, ROGUE, shadron.SQUAD_KEY, "1"),
            note(100, MAGE, shadron.SQUAD_KEY, "1"),
            {"t": 17000, "e": "cast", "s": BOSS, "sp": shadron.SPELL_GIFT_OF_TWILIGHT, "tgt": BOSS},
            note(17000, MAGE, shadron.REALM_KEY, "enter"),
            note(17000, ROGUE, shadron.REALM_KEY, "enter"),
            note(17000, MAGE, shadron.BURST_KEY, "held"),
            note(25000, MAGE, shadron.BURST_KEY, "open"),
            {"t": 17100, "e": "move", "g": MAGE, "k": "point", "x": portal_x + 2.0, "y": portal_y + 7.0,
             "z": portal_z - 0.7, "ok": 1, "r": "", "by": shadron.ENTER_ACTION, "pr": "combat"},
            {"t": 17200, "e": "move", "g": ROGUE, "k": "point", "x": portal_x + 6.6, "y": portal_y,
             "z": portal_z - 0.3, "ok": 1, "r": "", "by": shadron.ENTER_ACTION, "pr": "combat"},
            {"t": 17500, "e": "snap", "u": [[MAGE, portal_x + 2.0, portal_y + 7.0, portal_z - 0.7, 0.0, 100.0, 90.0, 0],
                                            [ROGUE, portal_x + 6.6, portal_y, portal_z - 0.3, 0.0, 100.0, 0.0, 0]]},
            {"t": 18000, "e": "aura", "d": MAGE, "s": MAGE, "sp": shadron.SPELL_TWILIGHT_SHIFT, "r": 0, "dur": -1, "p": 0},
            note(18000, MAGE, shadron.TARGET_KEY, f"disciple {BOSS + 1}"),
            {"t": 29000, "e": "aura", "d": MAGE, "s": MAGE, "sp": shadron.SPELL_TWILIGHT_SHIFT, "r": 1, "dur": -1, "p": 0},
            note(29000, MAGE, shadron.REALM_KEY, "notworth"),
        ]))
        cls.shadron_cycles = load(cls.folder.name, "615_9_shadron_1792000005.ndjson", drake_pull("shadron", 30451, "Shadron", [
            note(100, ROGUE, shadron.SQUAD_KEY, "1"),
            note(100, PRIEST, shadron.SQUAD_KEY, "1"),
            {"t": 17000, "e": "cast", "s": BOSS, "sp": shadron.SPELL_GIFT_OF_TWILIGHT, "tgt": BOSS},
            note(17000, ROGUE, shadron.REALM_KEY, "enter"),
            note(17000, PRIEST, shadron.REALM_KEY, "enter"),
            {"t": 17200, "e": "move", "g": ROGUE, "k": "point", "x": portal_x + 6.6, "y": portal_y,
             "z": portal_z - 0.3, "ok": 1, "r": "", "by": shadron.ENTER_ACTION, "pr": "combat"},
            {"t": 17500, "e": "aura", "d": PRIEST, "s": PRIEST, "sp": shadron.SPELL_TWILIGHT_SHIFT, "r": 0, "dur": -1, "p": 0},
            {"t": 29000, "e": "aura", "d": PRIEST, "s": PRIEST, "sp": shadron.SPELL_TWILIGHT_SHIFT, "r": 1, "dur": -1, "p": 0},
            note(29000, PRIEST, shadron.REALM_KEY, "notworth"),
            note(29000, ROGUE, shadron.REALM_KEY, "notworth"),
            {"t": 61000, "e": "cast", "s": BOSS, "sp": shadron.SPELL_GIFT_OF_TWILIGHT, "tgt": BOSS},
            note(61000, ROGUE, shadron.REALM_KEY, "enter"),
            {"t": 61100, "e": "move", "g": ROGUE, "k": "point", "x": portal_x + 2.0, "y": portal_y + 7.0,
             "z": portal_z - 0.7, "ok": 1, "r": "", "by": shadron.ENTER_ACTION, "pr": "combat"},
            {"t": 62000, "e": "aura", "d": ROGUE, "s": ROGUE, "sp": shadron.SPELL_TWILIGHT_SHIFT, "r": 0, "dur": -1, "p": 0},
        ]))
        cls.tenebron = load(cls.folder.name, "615_9_tenebron_1792000003.ndjson", drake_pull("tenebron", 30452, "Tenebron", [
            note(42000, MAGE, tenebron.TARGET_KEY, f"whelp {BOSS + 2}"),
            note(1000, MAGE, tenebron.TARGET_KEY, f"drake {BOSS}"),
        ]))
        cls.vesperon = load(cls.folder.name, "615_9_vesperon_1792000004.ndjson", drake_pull("vesperon", 30449, "Vesperon", [
            note(100, MAGE, vesperon.SQUAD_KEY, "1"),
            note(32000, MAGE, vesperon.REALM_KEY, "enter"),
        ]))

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def test_shadron_reads_his_squad_and_burst_hold(self):
        text = printed(shadron, self.shadron)
        self.assertIn("portal squad: 2", text)
        self.assertIn("realm calls: enter 2, notworth 1", text)
        self.assertIn("held 1", text)
        self.assertIn("disciple 1", text)

    def test_shadron_gift_runs_from_his_cast_to_the_first_notworth(self):
        self.assertEqual(shadron.gift_spans(self.shadron), [(17000, 29000)])

    def test_shadron_use_box_is_narrow_east_and_west(self):
        portal_x, portal_y, portal_z = shadron.PORTAL
        self.assertFalse(shadron.in_use_box(portal_x + 6.6, portal_y, portal_z))
        self.assertTrue(shadron.in_use_box(portal_x + 2.0, portal_y + 7.0, portal_z - 0.7))

    def test_shadron_entry_walk_ends_at_the_shift_with_its_closest_stand(self):
        walks = shadron.entry_walks(self.shadron)
        self.assertEqual([(walk["guid"], walk["from"], walk["in"]) for walk in walks],
                         [(MAGE, 17100, 18000), (ROGUE, 17200, None)])
        self.assertFalse(walks[1]["closest"][3])

    def test_shadron_prints_the_gift_and_the_walk_that_never_got_in(self):
        text = printed(shadron, self.shadron)
        self.assertIn("Gift of Twilight: up 0:17.000, down 0:29.000 (12.0 s)", text)
        self.assertIn("squad shifted: 1 of 2, first 0:18.000, last 0:18.000", text)
        self.assertIn("walks to the portal over 10 s or never in: 1", text)
        self.assertIn("Shiv (melee) from 0:17.200, never in; closest 6.6 yd at +6.6 east +0.0 north, outside the use box",
                      text)

    def test_shadron_counts_a_shift_with_no_walk_and_ends_a_walk_when_the_gift_drops(self):
        self.assertEqual(shadron.first_shifts(self.shadron_cycles), {PRIEST: 17500, ROGUE: 62000})
        walks = shadron.entry_walks(self.shadron_cycles)
        self.assertEqual([(walk["guid"], walk["from"], walk["in"]) for walk in walks],
                         [(ROGUE, 17200, None), (ROGUE, 61100, 62000)])
        self.assertIn("squad shifted: 2 of 2, first 0:17.500, last 1:02.000", printed(shadron, self.shadron_cycles))

    def test_tenebron_reads_his_branches(self):
        text = printed(tenebron, self.tenebron)
        self.assertIn("whelp 1", text)
        self.assertIn("drake 1", text)

    def test_vesperon_reads_his_squad(self):
        self.assertIn("portal squad: 1", printed(vesperon, self.vesperon))

    def test_each_drake_reader_refuses_the_others(self):
        self.assertIn("not a solo Tenebron pull", printed(tenebron, self.shadron))
        self.assertIn("not a solo Shadron pull", printed(shadron, self.vesperon))
        self.assertIn("not a solo Vesperon pull", printed(vesperon, self.tenebron))
        self.assertIn("not a Sartharion pull", printed(sartharion, self.shadron))


def health(when: int, pct: float, tank: int = TANK) -> dict:
    return {"t": when, "e": "snap", "u": [[tank, 3221.4, 513.0, 58.0, 0.0, pct, 0.0, BOSS],
                                          [PRIEST, 3245.0, 508.0, 58.0, 0.0, 100.0, 80.0, 0]]}


def hit(when: int, spell: int, amount: int, before: float, source: int = BOSS, killed: int = 0) -> dict:
    return {"t": when, "e": "dmg", "s": source, "d": TANK, "sp": spell, "a": amount, "hp": before, "ok": killed}


def ahead_pull(source: int = BOSS) -> list[dict]:
    return pull("sartharion", 28860, "Sartharion", [
        {"t": 1, "e": "unit", "g": TANK, "mhp": 40000},
        {"t": 1, "e": "spell", "sp": 48782, "n": "Holy Light"},
        health(1000, 100.0),
        note(8000, TANK, sartharion.BREATH_HIT_KEY, "25000"),
        {"t": 8500, "e": "cast", "s": PRIEST, "sp": 48782, "tgt": TANK, "ct": 2000},
        note(8500, PRIEST, "sartharion.ahead", f"cast {TANK} by {BOSS} size 25000 left 37"),
        hit(10000, 58956, 20000, 100.0),
        note(10000, TANK, sartharion.BREATH_HIT_KEY, "none"),
        note(10500, PRIEST, "sartharion.ahead", f"through {TANK}"),
        health(56000, 90.0),
        hit(58500, 0, 12000, 90.0, source),
        hit(60000, 0, 24000, 60.0, source, killed=1),
        {"t": 60000, "e": "death", "g": TANK, "killer": source, "x": 0.0, "y": 0.0, "z": 0.0},
    ])


class SartharionAhead(unittest.TestCase):
    def read(self, records: list[dict]) -> tuple[dict, str]:
        with tempfile.TemporaryDirectory() as folder:
            trace = load(folder, "615_9_sartharion_1792000000.ndjson", records)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                sartharion.show_ahead(trace)
            return sartharion.ahead_row(trace), out.getvalue()

    def test_a_tank_dead_to_his_hits_and_what_the_breath_left(self):
        row, text = self.read(ahead_pull())
        self.assertEqual([(death["tank"], death["damage"], death["under"]) for death in row["bursts"]],
                         [(TANK, 36000, False)])
        self.assertEqual((row["under"], row["breath_left"], row["breath_share"], row["left"]),
                         ((1, 2), [50.0], [80.0], [37]))
        self.assertIn("health a Flame Breath left a tank: lowest tenth 50%, lowest 50%, under 25% 0 (n 1)", text)
        self.assertIn("a Flame Breath took a median 80% of its forecast, at most 80%, over it 0 of 1", text)

    def test_a_tank_dead_to_a_drake_is_none_of_his(self):
        self.assertEqual(self.read(ahead_pull(source=DRAKE))[0]["bursts"], [])


class EveryView(unittest.TestCase):
    def test_every_reader_reads_empty_on_another_boss(self):
        trace = Trace(FULL)
        for reader, title in ((sartharion, "Sartharion"), (tenebron, "solo Tenebron"), (shadron, "solo Shadron"),
                              (vesperon, "solo Vesperon")):
            self.assertIn(f"not a {title} pull", printed(reader, trace))


if __name__ == "__main__":
    unittest.main()

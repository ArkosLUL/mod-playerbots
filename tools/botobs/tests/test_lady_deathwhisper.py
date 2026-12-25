"""Tests for the Lady Deathwhisper reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic 25N pull pins the phase steps, the pick totals, the Dominate Mind rows with their duty, CC
chain and free time, the Frostbolt kicks, the dodge counts, the tank defensives, the threat brake, add
cap and fresh fanatic holds, the add waves with their pickups, tanks, losses (a fanatic's with the tank's
pick and a capped taker) and deaths, the entrance add's Misdirection, and the cheat filter; a second one pins
the shade blasts with the cast that pinned each victim, the volley-slowed victims, the `ldw.free` duties and the
`ldw.escape` notes; a third the barrier's break, drain, picks by role and push holds;
a fourth the phase 2 spans with her off a tank, the tank she came off, their pickup tank, her melee kills and
the `ldw.open` holds, then each Deathchill Blast with its shroud, kick and `ldw.shroudkick` holder; a fifth
the Shadow Cleave bystanders with their `ldw.cleave` stand; a sixth the healers in reach of each tank holding
adds and the `ldw.heal` walks; a seventh each tank's add load, the first dying tank's last 10 s and the adherents'
Deathchill Bolts with their landing, kick and `ldw.kick` holder; an eighth each entrance add's owner against
the adds on every tank when it spawned; a ninth the stand walks kept past the stand's end and the
`ldw.release` notes; a tenth, 25H with a third tank, every `--guide` line; an eleventh the setup, kite,
shade, Nitro, takeover, Divine Sacrifice and kick rotation lines, and the `--kite` swings and charges back
in; a twelfth the Cult Fanatics' stunned share, the stun, side Misdirection and Salvation duties, the cap
swaps and the fanatic shares; a thirteenth each number of `--backouts`; the shared v14 fixture shows every section reads empty on a trace that is not
hers.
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

from bosses import lady_deathwhisper as ldw  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL = BOTOBS / "fixtures" / "full-v14.ndjson"

BULWARK = 6201  # tank
AEGIS = 6202    # tank
MEND = 6203     # healer, dominated, cycloned on duty
ARKOS = 6204    # human, dominated, no CC
BRAMBLE = 6205  # druid, holds the CC duty
BOSS = 7001
FANATIC = 8001
ADHERENT = 8002
LATE = 8003


def snap(when: int, rows: list[tuple]) -> dict:
    return {"t": when, "e": "snap", "u": [[guid, x, y, 51.0, 0.0, hp, 0.0, target] for guid, x, y, hp, target in rows]}


def note(when: int, guid: int, key: str, value: str) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": value}


def aura(when: int, target: int, spell: int, removed: int = 0) -> dict:
    return {"t": when, "e": "aura", "d": target, "s": target, "sp": spell, "r": removed}


def pull(boss: str = "lady-deathwhisper") -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1789900000000, "map": 631, "inst": 3, "diff": 1, "boss": boss,
         "cfg": {"cheats": "food,taxi,raid", "iccbuffs": 0},
         "roster": [{"g": guid, "n": name, "r": role, "c": "x", "h": human}
                    for guid, name, role, human in ((BULWARK, "Bulwark", "tank", 0), (AEGIS, "Aegis", "tank", 0),
                                                    (MEND, "Mend", "heal", 0), (ARKOS, "Arkos", "melee", 1),
                                                    (BRAMBLE, "Bramble", "ranged", 0))]},
        {"t": 0, "e": "pull", "boss": boss, "src": "bossstate"},
        {"t": 0, "e": "unit", "g": BOSS, "en": ldw.ENTRY, "n": "Lady Deathwhisper", "b": 1},
        note(50, BULWARK, ldw.PHASE, "1"),
        note(60, MEND, ldw.PHASE, "1"),
        note(500, BULWARK, ldw.TARGET, "loose"),
        note(500, BRAMBLE, ldw.TARGET, "fanatic"),
        note(6000, BULWARK, ldw.TARGET, "boss"),
        note(30000, BRAMBLE, ldw.TARGET, "boss"),
        note(31050, BRAMBLE, ldw.CC, str(MEND)),
        note(32500, BRAMBLE, ldw.CC, "0"),
        aura(31000, MEND, ldw.SPELL_DOMINATE_MIND),
        aura(32400, MEND, 33786),
        aura(38400, MEND, 33786, removed=1),
        aura(38500, MEND, 853),
        aura(31000, ARKOS, ldw.SPELL_DOMINATE_MIND),
        note(40000, BRAMBLE, ldw.DODGE, "dnd"),
        note(41000, BRAMBLE, ldw.DODGE, "none"),
        note(42000, MEND, ldw.DODGE, "dnd"),
        note(43000, MEND, ldw.DODGE, "none"),
        note(44000, MEND, ldw.DODGE, "shade"),
        note(95000, MEND, ldw.PHASE, "2"),
        note(95300, BULWARK, ldw.PHASE, "2"),
        {"t": 100000, "e": "cast", "s": BOSS, "sp": 72007, "tgt": BULWARK, "ct": 2000},
        note(100100, AEGIS, ldw.INTERRUPTER, "1"),
        note(100400, AEGIS, ldw.INTERRUPTER, "0"),
        {"t": 112000, "e": "cast", "s": BOSS, "sp": 72007, "tgt": BULWARK, "ct": 2000},
        note(100500, BULWARK, ldw.DEFENSIVE, "shield wall"),
        note(101000, BULWARK, ldw.DEFENSIVE, "covered"),
        note(112500, BULWARK, ldw.DEFENSIVE, "none"),
        note(113000, AEGIS, ldw.DEFENSIVE, "none"),
        note(113400, BRAMBLE, ldw.HUMAN_CALL, "Shield Wall"),
        note(105000, BRAMBLE, ldw.BRAKE, "1"),
        note(108000, BRAMBLE, ldw.BRAKE, "0"),
        note(110000, BRAMBLE, ldw.BRAKE, "1"),
        note(111000, BRAMBLE, ldw.BRAKE, "0"),
        note(9000, BRAMBLE, ldw.ADD_CAP, "1"),
        note(9500, BRAMBLE, ldw.ADD_CAP, "0"),
        note(9800, BRAMBLE, ldw.ADD_CAP, "1"),
        note(5600, ADHERENT, ldw.ENTRANCE_TANK, str(BULWARK)),
        note(5700, BRAMBLE, ldw.MISDIRECT, str(BULWARK)),
        {"t": 6000, "e": "cast", "s": BRAMBLE, "sp": ldw.MISDIRECTION, "tgt": BULWARK},
        note(9000, BRAMBLE, ldw.MISDIRECT, "0"),
        {"t": 40000, "e": "cast", "s": BRAMBLE, "sp": ldw.MISDIRECTION, "tgt": AEGIS},
        {"t": 0, "e": "unit", "g": FANATIC, "en": 37890, "n": "Cult Fanatic"},
        {"t": 0, "e": "unit", "g": ADHERENT, "en": 37949, "n": "Cult Adherent"},
        {"t": 0, "e": "unit", "g": LATE, "en": 37890, "n": "Cult Fanatic"},
        snap(5000, [(FANATIC, -600.0, 2160.0, 100.0, MEND), (BULWARK, -590.0, 2200.0, 100.0, BOSS)]),
        snap(5500, [(FANATIC, -600.0, 2170.0, 100.0, MEND), (ADHERENT, -530.0, 2212.0, 100.0, MEND)]),
        snap(7000, [(FANATIC, -598.0, 2190.0, 100.0, BULWARK), (ADHERENT, -560.0, 2212.0, 100.0, MEND),
                    (BULWARK, -590.0, 2195.0, 100.0, FANATIC)]),
        snap(9000, [(FANATIC, -598.0, 2195.0, 90.0, BRAMBLE), (ADHERENT, -580.0, 2212.0, 100.0, MEND),
                    (BULWARK, -590.0, 2195.0, 100.0, BOSS), (BRAMBLE, -580.0, 2200.0, 100.0, FANATIC)]),
        {"t": 8000, "e": "death", "g": MEND, "killer": ADHERENT},
        {"t": 10000, "e": "death", "g": BRAMBLE, "killer": FANATIC},
        {"t": 20000, "e": "death", "g": AEGIS, "killer": FANATIC},
        {"t": 21000, "e": "death", "g": ARKOS, "killer": ADHERENT},
        snap(50000, [(LATE, -600.0, 2265.0, 100.0, AEGIS)]),
        {"t": 40000, "e": "cheat", "g": BULWARK, "k": "ldw.nothreat", "n": 1},
        {"t": 40000, "e": "cheat", "g": BULWARK, "k": "dbs.example", "n": 1},
        {"t": 120000, "e": "end", "out": "kill"},
    ]


def load(records: list[dict]) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / f"631_3_{records[0]['boss']}_1789900000.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def printed(show, trace: Trace) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        show(trace)
    return out.getvalue()


class SyntheticPull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(pull())

    def test_phase_two_starts_at_the_first_bot_to_see_the_barrier_break(self):
        self.assertEqual(ldw.phase_steps(self.trace), [("1", 50, 95000), ("2", 95000, 120000)])

    def test_picks_sum_over_bots(self):
        rows = ldw.target_time(self.trace)
        self.assertEqual(rows["boss"], (2, 114000 + 90000))
        self.assertEqual(rows["fanatic"], (1, 29500))

    def test_dominate_rows_pair_the_duty_and_the_chain(self):
        self.assertEqual(ldw.dominations(self.trace),
                         [(31000, MEND, [BRAMBLE], [(32400, "Cyclone"), (38500, "Hammer of Justice")], 1500),
                          (31000, ARKOS, [], [], 12000)])

    def test_free_time_is_the_window_no_control_aura_covers(self):
        # The Cyclone ends at 38400 and the stun lands 100 ms later, so only the lead-in and that gap are free.
        auras = [aura(32400, MEND, 33786), aura(38400, MEND, 33786, removed=1), aura(38500, MEND, 853)]
        self.assertEqual(ldw.control_chain(auras, MEND, 31000, 43000),
                         ([(32400, "Cyclone"), (38500, "Hammer of Justice")], 1500))
        # A domination cut short at 35000 leaves only the lead-in free.
        self.assertEqual(ldw.control_chain(auras, MEND, 31000, 35000)[1], 1400)

    def test_cc_section_marks_the_human(self):
        text = printed(ldw.show_cc, self.trace)
        self.assertIn("Mend  duty Bramble  Cyclone +1400 ms, Hammer of Justice +7500 ms  free 1500 ms", text)
        self.assertIn("Arkos human  duty no duty  no CC  free 12000 ms", text)
        self.assertIn("ldw.splashstop: none", text)

    def test_cc_section_counts_the_splash_stops(self):
        records = pull() + [note(31500, BRAMBLE, ldw.SPLASH_STOP, "blade flurry"),
                            note(32000, BRAMBLE, ldw.SPLASH_STOP, "magma totem"),
                            note(33000, MEND, ldw.SPLASH_STOP, "blade flurry")]
        self.assertIn("ldw.splashstop: blade flurry 2, magma totem 1", printed(ldw.show_cc, load(records)))

    def test_defensives_count_each_answer_and_the_human_calls(self):
        self.assertEqual(ldw.defensive_rows(self.trace),
                         {BULWARK: {"shield wall": 1, "covered": 1, "none": 1}, AEGIS: {"none": 1}})
        self.assertEqual(ldw.human_calls(self.trace), [(113400, BRAMBLE, "Shield Wall")])
        text = printed(ldw.show_defensives, self.trace)
        self.assertIn("Bulwark", text)
        self.assertIn("Bramble told a human tank: Shield Wall", text)

    def test_brake_holds_sum_the_time_held(self):
        self.assertEqual(ldw.brake_holds(self.trace), {BRAMBLE: (2, 4000)})
        self.assertIn("2 hold(s)", printed(ldw.show_brake, self.trace))

    def test_add_cap_reads_like_the_brake_and_ends_at_a_death(self):
        self.assertEqual(ldw.brake_holds(self.trace, ldw.ADD_CAP), {BRAMBLE: (2, 700)})

    def test_fresh_fanatic_holds_print_under_the_brake(self):
        self.assertIn("ldw.fresh never held a damage dealer", printed(ldw.show_brake, self.trace))
        records = pull() + [note(5500, BRAMBLE, ldw.FRESH, "1"), note(7000, BRAMBLE, ldw.FRESH, "0")]
        trace = load(records)
        self.assertEqual(ldw.brake_holds(trace, ldw.FRESH), {BRAMBLE: (1, 1500)})
        self.assertIn("ldw.fresh, on a Cult Fanatic no tank has held yet:", printed(ldw.show_brake, trace))

    def test_adds_group_waves_and_time_the_pickup(self):
        report = ldw.add_handling(self.trace)
        self.assertEqual(report["tank_death"], 20000)
        self.assertEqual(report["waves"], [(5000, {"low door": 1, "entrance": 1}, [2000, None],
                                            [(BULWARK, "low door", 22)]),
                                           (50000, {"high door": 1}, [0], [])])
        self.assertIn("1 never held; tanks Bulwark 22 yd from low door", printed(ldw.show_adds, self.trace))

    def test_an_entrance_add_pairs_its_tank_duty_and_misdirection(self):
        rows = ldw.entrance_misdirects(self.trace, ldw.add_handling(self.trace))
        self.assertEqual(rows, [(5500, ADHERENT, BULWARK, [(5700, BRAMBLE)], (6000, BRAMBLE, BULWARK), None, {})])
        self.assertIn("entrance adherent 0:05.500: its tank Bulwark; duty Bramble +0.2 s;"
                      " cast by Bramble on Bulwark +0.5 s; never held", printed(ldw.show_adds, self.trace))

    def test_a_loss_names_who_took_it_and_where_the_tank_was(self):
        self.assertEqual(ldw.add_handling(self.trace)["losses"], [(9000, FANATIC, BULWARK, BRAMBLE, True, True)])

    def test_a_fanatic_loss_names_the_tanks_pick_and_a_taker_past_its_cap(self):
        self.assertEqual(ldw.fanatic_losses(self.trace, ldw.add_handling(self.trace)), ({"boss": 1}, 1))
        self.assertIn("fanatic losses by the tank's pick: boss 1; to a bot capped on a fanatic in the 6 s before: 1",
                      printed(ldw.show_adds, self.trace))

    def test_a_cap_older_than_the_lookback_does_not_count(self):
        records = [rec for rec in pull() if not (rec.get("k") == ldw.ADD_CAP)]
        records.append(note(1000, BRAMBLE, ldw.ADD_CAP, "1"))
        records.append(note(2000, BRAMBLE, ldw.ADD_CAP, "0"))
        trace = load(records)
        self.assertEqual(ldw.fanatic_losses(trace, ldw.add_handling(trace)), ({"boss": 1}, 0))

    def test_deaths_split_never_held_from_lost_and_stop_at_the_first_tank_death(self):
        self.assertEqual(ldw.add_handling(self.trace)["deaths"],
                         [(8000, MEND, ADHERENT, False), (10000, BRAMBLE, FANATIC, True)])
        text = printed(ldw.show_adds, self.trace)
        self.assertIn("first tank death 0:20.000", text)
        self.assertIn("non-tank deaths to adds: 1 never held, 1 lost by a tank (1 adherent, 1 fanatic)", text)

    def test_a_frostbolt_with_no_latch_is_counted(self):
        self.assertEqual(ldw.frostbolts(self.trace), [(100000, [AEGIS]), (112000, [])])
        self.assertIn("2 cast(s), 1 with nobody latched", printed(ldw.show_kicks, self.trace))

    def test_dodges_count_entries_not_exits(self):
        self.assertEqual(ldw.dodge_counts(self.trace), {"dnd": (2, 2), "shade": (1, 1)})

    def test_only_this_encounters_cheats(self):
        self.assertEqual([key for key, _ in ldw.own_cheats(self.trace)], ["ldw.nothreat"])


SHADE_ONE = 9001
SHADE_TWO = 9002
SHADE_IDLE = 9003


def shade_pull() -> list[dict]:
    records = pull()[:3] + [
        {"t": 0, "e": "unit", "g": guid, "en": ldw.SHADE, "n": "Vengeful Shade"}
        for guid in (SHADE_ONE, SHADE_TWO, SHADE_IDLE)]
    records += [
        snap(60000, [(SHADE_ONE, -600.0, 2200.0, 100.0, BRAMBLE), (SHADE_IDLE, -610.0, 2200.0, 100.0, MEND)]),
        {"t": 59000, "e": "cast", "s": BRAMBLE, "sp": 47838, "tgt": BOSS, "ct": 2000},
        {"t": 62000, "e": "cast", "s": BRAMBLE, "sp": 47809, "tgt": BOSS, "ct": 2500},
        {"t": 62500, "e": "veto", "g": MEND, "m": ldw.SHADE_HOLD, "a": "greater heal"},
        snap(63000, [(SHADE_ONE, -598.0, 2200.0, 100.0, BRAMBLE), (SHADE_TWO, -590.0, 2210.0, 100.0, AEGIS)]),
        {"t": 64000, "e": "dmg", "s": SHADE_ONE, "d": BRAMBLE, "sp": 72012, "a": 23000, "ok": 4000, "hp": 60.0},
        {"t": 64000, "e": "dmg", "s": SHADE_ONE, "d": MEND, "sp": 72012, "a": 21000, "ok": 0, "hp": 90.0},
        # The second shade's victim was free: its only cast ended 2 s before the blast.
        {"t": 63100, "e": "cast", "s": AEGIS, "sp": 48782, "tgt": AEGIS, "ct": 1000},
        {"t": 66100, "e": "dmg", "s": SHADE_TWO, "d": AEGIS, "sp": 72012, "a": 9000, "ok": 0, "hp": 100.0},
        {"t": 70000, "e": "end", "out": "wipe"},
    ]
    return records


class Shades(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(shade_pull())

    def test_a_blast_names_the_shades_victim_and_the_cast_that_pinned_it(self):
        self.assertEqual(ldw.shade_blasts(self.trace),
                         {"shades": 3, "holds": 1, "breaks": 0, "escapes": 0,
                          "blasts": [(64000, BRAMBLE, 2, 1, (62000, 47809)), (66100, AEGIS, 1, 0, None)]})

    def test_a_blink_or_disengage_counts_only_while_a_shade_is_on_the_caster(self):
        records = shade_pull()
        records[-1:-1] = [{"t": 63500, "e": "cast", "s": BRAMBLE, "sp": 1953, "tgt": 0},
                          {"t": 63500, "e": "cast", "s": MEND, "sp": 781, "tgt": 0},
                          {"t": 67000, "e": "cast", "s": AEGIS, "sp": 781, "tgt": 0},
                          note(63600, BRAMBLE, ldw.CAST_BREAK, "deformed")]
        report = ldw.shade_blasts(load(records))
        self.assertEqual((report["escapes"], report["breaks"]), (1, 0))

    def test_a_cast_begun_before_the_shade_still_pins_its_victim(self):
        records = [rec for rec in shade_pull() if not (rec.get("e") == "cast" and rec.get("s") == BRAMBLE)]
        records[-1:-1] = [{"t": 59000, "e": "cast", "s": BRAMBLE, "sp": 47838, "tgt": BOSS, "ct": 4000},
                          note(60100, BRAMBLE, ldw.CAST_BREAK, "shade")]
        report = ldw.shade_blasts(load(records))
        self.assertEqual(report["blasts"][0], (64000, BRAMBLE, 2, 1, (59000, 47838)))
        self.assertEqual(report["breaks"], 1)

    def test_a_cast_over_before_the_blast_window_pins_nothing(self):
        records = [rec for rec in shade_pull() if not (rec.get("e") == "cast" and rec.get("sp") == 47809)]
        self.assertIsNone(ldw.shade_blasts(load(records))["blasts"][0][4])

    def test_shades_section_totals_and_lists_each_blast(self):
        text = printed(ldw.show_shades, self.trace)
        self.assertIn("3 shade(s), 2 blast(s): 3 hit(s), 1 death(s); victim mid-cast in 1; 1 shade-cast hold"
                      " veto(es), 0 cast break(s)", text)
        self.assertIn("Bramble (ranged)  2 hit, 1 dead  mid-cast spell 47809 from 1:02.000", text)
        self.assertIn("Aegis (tank)  1 hit, 0 dead  free", text)

    def test_no_shade_reads_as_phase_one_only(self):
        self.assertIn("no Vengeful Shade", printed(ldw.show_shades, load(pull())))

    def test_a_slowed_victim_its_free_duty_and_the_escapes_read_back(self):
        records = shade_pull()
        records[-1:-1] = [{"e": "spell", "sp": 1044, "n": "Hand of Freedom"},
                          aura(61000, BRAMBLE, 72908),
                          aura(59000, AEGIS, 72908),
                          note(61500, MEND, ldw.FREE, str(BRAMBLE)),
                          {"t": 61600, "e": "cast", "s": MEND, "sp": 1044, "tgt": BRAMBLE, "ct": 0},
                          aura(61650, BRAMBLE, 72908, removed=1),
                          note(61700, MEND, ldw.FREE, "0"),
                          {"t": 70000, "e": "cast", "s": MEND, "sp": 1044, "tgt": AEGIS, "ct": 0},
                          note(60300, MEND, ldw.ESCAPE, "ice block"),
                          note(63200, AEGIS, ldw.ESCAPE, "divine shield")]
        trace = load(records)
        self.assertEqual(ldw.shade_frees(trace),
                         {"shades": 3, "slowed": 0, "free": (1, 1), "frees": {"Hand of Freedom": 1},
                          "escapes": {"ice block": 1, "divine shield": 1}, "clean": 1})
        records = [rec for rec in records if not (rec.get("e") == "aura" and rec.get("r"))]
        self.assertEqual(ldw.shade_frees(load(records))["slowed"], 1)
        text = printed(ldw.show_shades, trace)
        self.assertIn("victims slowed by a volley at the unroot: 0 of 3; ldw.free: 1 dut(ies), 1 cast by the holder;"
                      " on a chased victim: Hand of Freedom 1", text)
        self.assertIn("ldw.escape: divine shield 1, ice block 1; 1 with no blast from the shade after", text)


def barrier_snap(when: int, mana: float, add_hp: float) -> dict:
    return {"t": when, "e": "snap", "u": [[BOSS, -634.0, 2211.0, 52.0, 0.0, 100.0, mana, BULWARK],
                                          [FANATIC, -600.0, 2180.0, 50.0, 0.0, add_hp, 0.0, BULWARK]]}


def barrier_pull(broken: bool = True) -> list[dict]:
    records = pull()[:3] + [
        {"t": 0, "e": "unit", "g": FANATIC, "en": 37890, "n": "Cult Fanatic"},
        note(10, BULWARK, ldw.PHASE, "1"),
        note(1000, BRAMBLE, ldw.TARGET, "fanatic"),
        note(1000, ARKOS, ldw.TARGET, "adherent"),
        note(5000, BRAMBLE, ldw.TARGET, "boss"),
        barrier_snap(0, 100.0, 100.0),
        barrier_snap(10000, 99.0, 100.0),
        barrier_snap(20000, 98.0, 0.0),
        barrier_snap(30000, 93.0, 0.0),
        {"t": 30000, "e": "death", "g": BRAMBLE, "killer": FANATIC},
    ]
    if broken:
        records += [barrier_snap(39000, 0.0, 0.0), note(40000, BULWARK, ldw.PHASE, "2"),
                    barrier_snap(45000, 50.0, 0.0), note(41000, BRAMBLE, ldw.TARGET, "fanatic")]
    return records + [{"t": 50000, "e": "end", "out": "wipe"}]


class Barrier(unittest.TestCase):
    def test_a_break_reads_her_last_mana_and_splits_the_drain_by_live_adds(self):
        self.assertEqual(ldw.barrier_drain(load(barrier_pull())),
                         {"broke": 40000, "left": 93.0, "drain": {True: (2.0, 20000), False: (5.0, 10000)},
                          "ranged": {"fanatic": 4000, "boss": 25000}, "melee": {"adherent": 39000}})

    def test_barrier_section_prints_the_break_drain_and_shares_by_role(self):
        text = printed(ldw.show_barrier, load(barrier_pull()))
        self.assertIn("broke at 0:40.000 from 93.0% mana", text)
        self.assertIn("drain 0.10%/s with adds up (0:20.000), 0.50%/s with no add (0:10.000)", text)
        self.assertIn("ranged picks in phase 1: boss 86%, fanatic 13%", text)
        self.assertIn("melee picks in phase 1: adherent 100%", text)

    def test_push_holds_their_wave_lead_and_stops_add_up(self):
        records = barrier_pull()
        records[-1:-1] = [note(31000, BULWARK, ldw.PUSH, "1"), note(36000, BULWARK, ldw.PUSH, "0"),
                          note(31000, BULWARK, ldw.PUSH_WAVE, "1"), note(33000, BULWARK, ldw.PUSH_WAVE, "0"),
                          note(31500, BRAMBLE, ldw.PUSH_STOP, "self"), note(32000, BRAMBLE, ldw.PUSH_STOP, "pet")]
        self.assertIn("ldw.push held 1 time(s) for 5.0 s, 2.0 s of it on ldw.pushwave; ldw.pushstop: pet 1, self 1",
                      printed(ldw.show_barrier, load(records)))

    def test_a_hold_let_go_for_the_next_wave_times_the_break(self):
        records = barrier_pull()
        records[-1:-1] = [note(31000, BULWARK, ldw.PUSH, "1"), note(36000, BULWARK, ldw.PUSH, "0"),
                          note(36000, BULWARK, ldw.RUSH, "1"), note(40000, BULWARK, ldw.RUSH, "0")]
        self.assertIn("ldw.rush: let go for the next wave at 0:36.000, 4.0 s before the break",
                      printed(ldw.show_barrier, load(records)))
        self.assertNotIn(ldw.RUSH, printed(ldw.show_barrier, load(barrier_pull())))

    def test_push_holds_on_a_trace_without_a_wave_lead_leave_it_out(self):
        records = barrier_pull()
        records[-1:-1] = [note(31000, BULWARK, ldw.PUSH, "1"), note(36000, BULWARK, ldw.PUSH, "0")]
        self.assertIn("ldw.push held 1 time(s) for 5.0 s; ldw.pushstop: none", printed(ldw.show_barrier, load(records)))

    def test_no_break_reads_the_mana_left_at_the_end(self):
        self.assertIn("never broke: 93.0% mana left at 0:50.000", printed(ldw.show_barrier, load(barrier_pull(False))))

    def test_progress_reads_her_mana_until_the_break_then_her_health(self):
        self.assertEqual(ldw.pull_progress(load(barrier_pull(False))), (193.0, "barrier up, 93% mana"))
        self.assertEqual(ldw.pull_progress(load(barrier_pull())), (100.0, "100%"))
        wounded = barrier_pull()
        wounded.insert(-1, {"t": 47000, "e": "snap", "u": [[BOSS, -634.0, 2211.0, 52.0, 0.0, 61.0, 80.0, BULWARK]]})
        self.assertEqual(ldw.pull_progress(load(wounded)), (61.0, "61%"))


def her_snap(when: int, victim: int, rows: list[tuple] = ()) -> dict:
    return snap(when, [(BOSS, -634.0, 2211.0, 100.0, victim), *rows])


def pickup_pull() -> list[dict]:
    return pull()[:3] + [
        {"t": 0, "e": "unit", "g": FANATIC, "en": 37890, "n": "Cult Fanatic"},
        note(10, BULWARK, ldw.PHASE, "1"),
        note(40000, BULWARK, ldw.PHASE, "2"),
        her_snap(40000, BRAMBLE),
        {"t": 40100, "e": "note", "k": ldw.PICKUP, "txt": str(AEGIS)},
        her_snap(40250, BRAMBLE, [(AEGIS, -604.0, 2211.0, 100.0, FANATIC), (FANATIC, -603.0, 2211.0, 100.0, AEGIS)]),
        {"t": 42000, "e": "death", "g": BRAMBLE, "killer": BOSS,
         "rewind": [[41000, BOSS, 72504, 5000], [41900, BOSS, 0, 30000]]},
        {"t": 43000, "e": "death", "g": MEND, "killer": BOSS, "rewind": [[42900, BOSS, 72504, 9000]]},
        her_snap(43500, 0),
        her_snap(45000, AEGIS),
        {"t": 45000, "e": "note", "k": ldw.PICKUP, "txt": "0"},
        her_snap(46000, MEND),
        her_snap(46500, BULWARK),
        her_snap(48000, BRAMBLE),
        {"t": 48100, "e": "note", "k": ldw.PICKUP, "txt": str(BULWARK)},
        her_snap(48250, BRAMBLE, [(BULWARK, -634.0, 2251.0, 100.0, BOSS)]),
        {"t": 50000, "e": "end", "out": "wipe"},
    ]


class Pickup(unittest.TestCase):
    def test_spans_off_a_tank_skip_short_ones_and_rows_with_no_victim(self):
        self.assertEqual(ldw.off_tank_stretches(load(pickup_pull())),
                         [(40000, 45000, AEGIS, (AEGIS, 30, 1), 1, None),
                          (48000, None, None, (BULWARK, 40, 0), 0, (BULWARK, 1500))])

    def test_pickup_section_totals_and_lists_each_span(self):
        text = printed(ldw.show_pickup, load(pickup_pull()))
        self.assertIn("2 phase 2 span(s) of 1 s or more with her off a tank, 7.0 s in all, 1 non-tank death(s)", text)
        self.assertIn("in them; 1 off a tank she was on under 6 s", text)
        self.assertIn("0:40.000  from the break; 5.0 s, then on Aegis; pickup Aegis 30 yd off with 1 add(s);"
                      " 1 dead to her melee", text)
        self.assertIn("0:48.000  off Bulwark after 1.5 s; 2.0 s to the end; pickup Bulwark 40 yd off with 0 add(s);"
                      " 0 dead", text)

    def test_a_tank_she_stayed_on_six_seconds_is_not_counted(self):
        records = [rec for rec in pickup_pull() if rec.get("t", 0) < 48000 and rec.get("e") != "end"]
        records += [her_snap(53000, BRAMBLE), {"t": 55000, "e": "end", "out": "wipe"}]
        trace = load(records)
        self.assertEqual(ldw.off_tank_stretches(trace)[-1][5], (BULWARK, 6500))
        self.assertIn("in them; 0 off a tank she was on under 6 s", printed(ldw.show_pickup, trace))

    def test_no_phase_two_reads_as_such(self):
        self.assertIn("phase 2 never came", printed(ldw.show_pickup, load(barrier_pull(False))))

    def test_open_holds_total_their_spans_and_stops(self):
        extra = [{"t": 40000, "e": "note", "k": ldw.OPEN, "txt": "1"},
                 note(40100, BRAMBLE, ldw.OPEN_STOP, "self"),
                 note(40200, MEND, ldw.OPEN_STOP, "pet"),
                 {"t": 45000, "e": "note", "k": ldw.OPEN, "txt": "0"},
                 {"t": 48000, "e": "note", "k": ldw.OPEN, "txt": "1"}]
        trace = load(pickup_pull() + extra)
        self.assertEqual(ldw.open_holds(trace)["spans"], [(40000, 45000), (48000, 50000)])
        self.assertIn("ldw.open held 2 time(s) for 7.0 s; ldw.openstop: pet 1, self 1",
                      printed(ldw.show_pickup, trace))

    def test_a_pull_with_no_open_hold_reads_none(self):
        self.assertIn("ldw.open held 0 time(s) for 0.0 s; ldw.openstop: none",
                      printed(ldw.show_pickup, load(pickup_pull())))


SHROUDED = 8020


def blast_pull() -> list[dict]:
    return pull()[:3] + [
        {"t": 0, "e": "unit", "g": SHROUDED, "en": 38136, "n": "Empowered Adherent"},
        {"t": 10000, "e": "cast", "s": SHROUDED, "sp": 72487, "tgt": BULWARK, "ct": 2000},
        {"t": 11000, "e": "cast", "s": ARKOS, "sp": 1766, "tgt": SHROUDED},
        {"t": 20000, "e": "cast", "s": SHROUDED, "sp": ldw.SHROUD_OF_THE_OCCULT},
        note(20100, BRAMBLE, ldw.SHROUD_KICK, str(SHROUDED)),
        snap(21000, [(SHROUDED, -620.0, 2210.0, 100.0, BULWARK), (BRAMBLE, -623.0, 2214.0, 100.0, SHROUDED)]),
        {"t": 22000, "e": "cast", "s": SHROUDED, "sp": 72487, "tgt": BULWARK, "ct": 2000},
        {"t": 22500, "e": "cast", "s": MEND, "sp": 47528, "tgt": BULWARK},
        {"t": 24500, "e": "dmg", "s": SHROUDED, "d": BULWARK, "sp": 72487, "a": 15000},
        note(25000, BRAMBLE, ldw.SHROUD_KICK, "0"),
        {"t": 30000, "e": "end", "out": "kill"},
    ]


class Blasts(unittest.TestCase):
    def test_each_blast_pairs_its_shroud_landing_kick_and_shroud_kicker(self):
        self.assertEqual(ldw.blast_kicks(load(blast_pull())),
                         [(10000, SHROUDED, None, False, (11000, ARKOS, "Kick"), None, None),
                          (22000, SHROUDED, 20000, True, None, BRAMBLE, 5)])

    def test_kicks_section_lists_the_blasts(self):
        text = printed(ldw.show_kicks, load(blast_pull()))
        self.assertIn("2 cast(s), 1 after a shroud, 1 landed, 1 kicked; ldw.shroudkick on 1", text)
        self.assertIn("0:10.000  Empowered Adherent  no shroud; stopped, Kick by Arkos; no ldw.shroudkick", text)
        self.assertIn("0:22.000  Empowered Adherent  shroud 0:20.000; landed, no kick;"
                      " ldw.shroudkick Bramble 5 yd off", text)

    def test_no_blast_reads_as_such(self):
        self.assertIn("no Empowered Adherent began one", printed(ldw.show_kicks, load(pull())))


def cleave(when: int, target: int, dead: bool = False) -> dict:
    return {"t": when, "e": "dmg", "s": FANATIC, "d": target, "sp": 72494, "a": 15000, "ok": 3000 if dead else 0}


def cleave_pull() -> list[dict]:
    return pull()[:3] + [
        {"t": 0, "e": "unit", "g": FANATIC, "en": 37890, "n": "Cult Fanatic"},
        snap(9000, [(FANATIC, -600.0, 2180.0, 100.0, BULWARK)]),
        note(9000, MEND, ldw.CLEAVE, "blocked"),
        note(9500, BRAMBLE, ldw.CLEAVE, "walk"),
        note(9800, BRAMBLE, ldw.CLEAVE, "parked"),
        note(9900, MEND, ldw.CLEAVE, "clear"),
        cleave(10000, BULWARK),
        cleave(10001, ARKOS),
        cleave(10002, BRAMBLE, dead=True),
        cleave(20000, BULWARK),
        cleave(20000, MEND),
        {"t": 30000, "e": "death", "g": AEGIS, "killer": FANATIC},
        cleave(31000, ARKOS),
        {"t": 40000, "e": "end", "out": "wipe"},
    ]


class Cleave(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(cleave_pull())

    def test_bystanders_carry_their_stand_and_stop_at_the_first_tank_death(self):
        self.assertEqual(ldw.cleave_hits(self.trace),
                         {"cut": 30000, "casts": 2,
                          "bystanders": [(10001, ARKOS, False, "unset"), (10002, BRAMBLE, True, "parked"),
                                         (20000, MEND, False, "clear")],
                          "stands": {"blocked": (1, 1), "walk": (1, 1), "parked": (1, 1)}})

    def test_cleave_section_totals_and_lists_each_hit(self):
        text = printed(ldw.show_cleave, self.trace)
        self.assertIn("until the first tank death at 0:30.000: 2 cleave(s), 3 bystander hit(s)"
                      " (heal 1, melee 1, ranged 1), 1 dead", text)
        self.assertIn("the bystander's ldw.cleave at the hit: clear 1, parked 1, unset 1", text)
        self.assertIn("ldw.cleave: blocked 1 time(s) by 1 bot(s), parked 1 time(s) by 1 bot(s)", text)
        self.assertIn("0:10.002  Bramble (ranged)  parked  dead", text)

    def test_no_cleave_reads_as_such(self):
        self.assertIn("no Shadow Cleave landed before the end at 0:50.000",
                      printed(ldw.show_cleave, load(barrier_pull(False))))


def cover_snap(when: int, mend: tuple[float, float], bulwark: tuple[float, float], fanatic_on: int) -> dict:
    return snap(when, [(BOSS, -634.0, 2211.0, 100.0, BULWARK), (BULWARK, *bulwark, 100.0, BOSS),
                       (AEGIS, -598.0, 2243.0, 100.0, FANATIC), (MEND, *mend, 100.0, AEGIS),
                       (FANATIC, -600.0, 2200.0, 100.0, fanatic_on)])


def healer_pull(broken: bool = False) -> list[dict]:
    edge, near, out = (-575.0, 2209.0), (-590.0, 2211.0), (-610.0, 2170.0)
    records = pull()[:3] + [
        {"t": 0, "e": "unit", "g": FANATIC, "en": 37890, "n": "Cult Fanatic"},
        note(10, BULWARK, ldw.PHASE, "1"),
        cover_snap(1000, edge, (-598.0, 2179.0), BULWARK),
        note(1500, MEND, ldw.HEAL, "in"),
        cover_snap(2000, edge, out, BULWARK),
        note(2500, MEND, ldw.HEAL, "walk"),
        cover_snap(3000, edge, out, AEGIS),
        note(3900, MEND, ldw.HEAL, "in"),
        cover_snap(4000, near, out, AEGIS),
        note(4200, MEND, ldw.HEAL, "walk"),
        cover_snap(4500, near, out, AEGIS),
        {"t": 5000, "e": "death", "g": AEGIS, "killer": FANATIC},
        cover_snap(6000, edge, out, BULWARK),
        {"t": 8000, "e": "end", "out": "wipe"},
    ]
    if broken:
        records.append(note(2500, BULWARK, ldw.PHASE, "2"))
    return records


class Healers(unittest.TestCase):
    def test_cover_weights_each_snapshot_by_its_gap_and_counts_her_only_from_the_break(self):
        self.assertEqual(ldw.healer_cover(load(healer_pull())),
                         {"cut": 5000, "held": 3500, "bare": 2000, "near": 1500, "last": (AEGIS, 0.4, 0),
                          "stands": {"walk": (2, 1)}})
        self.assertEqual({key: value for key, value in ldw.healer_cover(load(healer_pull(True))).items()
                          if key in ("held", "bare", "near")},
                         {"held": 6000, "bare": 4500, "near": 1500})

    def test_healers_section_and_the_first_tank_death_line(self):
        trace = load(healer_pull())
        text = printed(ldw.show_healers, trace)
        self.assertIn("until the first tank death at 0:05.000: tanks held adds or her 0:03.500 in all,"
                      " 57% of it with no healer in 40 yd, 0.4 healer(s) in 40 yd on average", text)
        self.assertIn("Aegis, the first tank to die: 0.4 healer(s) in 40 yd over its last 10 s, 0 at the fewest", text)
        self.assertIn("ldw.heal: walk 2 time(s) by 1 bot(s)", text)
        self.assertIn("first tank death 0:05.000 (Aegis, 0.4 healer(s) in 40 yd over its last 10 s, 0 at the fewest)",
                      printed(ldw.show_adds, trace))


SECOND = 8004


def bolt(when: int, add: int, victim: int) -> dict:
    return {"t": when, "e": "cast", "s": add, "sp": 72489, "tgt": victim, "ct": 2000}


def tank_pull() -> list[dict]:
    def rows(fanatic_hp: float, second: bool) -> list[tuple]:
        return [(BULWARK, -598.0, 2179.0, 100.0, FANATIC), (AEGIS, -598.0, 2243.0, 100.0, ADHERENT),
                (FANATIC, -599.0, 2180.0, fanatic_hp, BULWARK), (ADHERENT, -599.0, 2244.0, 100.0, AEGIS),
                *([(SECOND, -597.0, 2244.0, 100.0, AEGIS)] if second else [])]

    return pull()[:3] + [
        {"t": 0, "e": "unit", "g": FANATIC, "en": 37890, "n": "Cult Fanatic"},
        {"t": 0, "e": "unit", "g": ADHERENT, "en": 37949, "n": "Cult Adherent"},
        {"t": 0, "e": "unit", "g": SECOND, "en": 37949, "n": "Cult Adherent"},
        note(100, BULWARK, ldw.DOOR, "low"),
        note(100, AEGIS, ldw.DOOR, "high"),
        note(200, AEGIS, ldw.DOOR, "low"),
        snap(1000, rows(100.0, False)),
        snap(3000, rows(100.0, True)),
        snap(4000, rows(0.0, False)),
        bolt(2000, ADHERENT, AEGIS),
        {"t": 4300, "e": "dmg", "s": ADHERENT, "d": AEGIS, "sp": 72489, "a": 20000, "ok": 0},
        bolt(6000, ADHERENT, AEGIS),
        note(6100, ARKOS, ldw.KICK, str(ADHERENT)),
        {"t": 7000, "e": "cast", "s": ARKOS, "sp": 1766, "tgt": ADHERENT},
        note(7100, ARKOS, ldw.KICK, "0"),
        bolt(9000, SECOND, MEND),
        {"t": 9500, "e": "cast", "s": BULWARK, "sp": 72, "tgt": SECOND},
        {"t": 1000, "e": "heal", "s": MEND, "d": AEGIS, "sp": 48782, "a": 9000, "oh": 0},
        {"t": 8000, "e": "heal", "s": MEND, "d": AEGIS, "sp": 48782, "a": 10000, "oh": 4000},
        {"t": 8000, "e": "heal", "s": MEND, "d": BULWARK, "sp": 48782, "a": 7000, "oh": 0},
        {"t": 12000, "e": "death", "g": AEGIS, "killer": ADHERENT,
         "rewind": [[1500, ADHERENT, 72489, 9999], [3000, ADHERENT, 72489, 20000], [4000, SECOND, 72489, 15000],
                    [4500, ADHERENT, 0, 8000], [11000, BOSS, 0, 6000]]},
        bolt(13000, ADHERENT, BULWARK),
        snap(13000, rows(100.0, True)),
        {"t": 20000, "e": "end", "out": "wipe"},
    ]


class TankLoad(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(tank_pull())

    def test_load_weights_live_adds_on_each_tank_up_to_the_first_tank_death(self):
        self.assertEqual(ldw.tank_load(self.trace), [(BULWARK, "low", 3000, 2000, 0), (AEGIS, "high", 3000, 0, 5000)])

    def test_load_names_each_tank_by_its_phase_one_role_over_its_stand(self):
        extra = [note(90, BULWARK, ldw.ROLE, "spare"), note(95, BULWARK, ldw.DOOR, "front"),
                 note(95, AEGIS, ldw.DOOR, "front")]
        sides = [row[1] for row in ldw.tank_load(load(tank_pull() + extra))]
        self.assertEqual(sides, ["spare", "front"])

    def test_last_blows_sum_the_rewind_and_the_landed_healing_of_its_last_ten_seconds(self):
        self.assertEqual(ldw.last_blows(self.trace),
                         (AEGIS, 49000, [("adherent spell 72489", 35000), ("adherent melee", 8000),
                                         ("Lady Deathwhisper melee", 6000)], 6000))

    def test_adds_section_prints_the_blows_and_the_load(self):
        text = printed(ldw.show_adds, self.trace)
        self.assertIn("Aegis took 49k over its last 10 s (adherent spell 72489 35k, adherent melee 8k,"
                      " Lady Deathwhisper melee 6k), healed 6k", text)
        self.assertIn("held until then: Bulwark (low) 0.67 fanatic(s), 0.00 adherent(s);"
                      " Aegis (high) 0.00 fanatic(s), 1.67 adherent(s)", text)

    def test_bolts_pair_their_landing_kick_and_duty(self):
        self.assertEqual(ldw.bolt_kicks(self.trace),
                         {"cut": 12000,
                          "bolts": [(2000, ADHERENT, AEGIS, True, None, None),
                                    (6000, ADHERENT, AEGIS, False, (7000, ARKOS, "Kick"), ARKOS),
                                    (9000, SECOND, MEND, False, (9500, BULWARK, "Shield Bash"), None)]})

    def test_kicks_section_totals_the_bolts(self):
        text = printed(ldw.show_kicks, self.trace)
        self.assertIn("until the first tank death at 0:12.000: 3 cast(s), 2 on a tank, 1 landed, 2 kicked;"
                      " ldw.kick on 1, its holder kicked 1", text)
        self.assertIn("kicks: Kick 1, Shield Bash 1", text)

    def test_no_bolt_reads_as_such(self):
        self.assertIn("no adherent began one before the first tank death at 0:20.000",
                      printed(ldw.show_kicks, load(pull())))


TIED = 8005
HEAVY = 8006
PHASED = 8007


def entrance_pull() -> list[dict]:
    def rows(door_hp: float) -> list[tuple]:
        return [(BULWARK, -598.0, 2179.0, 100.0, BOSS), (AEGIS, -598.0, 2243.0, 100.0, FANATIC),
                (FANATIC, -599.0, 2244.0, door_hp, AEGIS), (ADHERENT, -599.0, 2245.0, door_hp, AEGIS)]

    return pull()[:3] + [
        {"t": 0, "e": "unit", "g": FANATIC, "en": 37890, "n": "Cult Fanatic"},
        {"t": 0, "e": "unit", "g": ADHERENT, "en": 37949, "n": "Cult Adherent"},
        {"t": 0, "e": "unit", "g": LATE, "en": 37890, "n": "Cult Fanatic"},
        {"t": 0, "e": "unit", "g": TIED, "en": 37949, "n": "Cult Adherent"},
        {"t": 0, "e": "unit", "g": HEAVY, "en": 37949, "n": "Cult Adherent"},
        {"t": 0, "e": "unit", "g": PHASED, "en": 37890, "n": "Cult Fanatic"},
        note(100, BULWARK, ldw.DOOR, "low"),
        note(100, AEGIS, ldw.DOOR, "high"),
        snap(5000, rows(100.0)),
        snap(50000, rows(100.0) + [(LATE, -524.0, 2212.0, 100.0, BULWARK)]),
        note(50100, LATE, ldw.ENTRANCE_TANK, str(BULWARK)),
        snap(60000, rows(100.0) + [(HEAVY, -524.0, 2212.0, 100.0, MEND)]),
        note(60100, HEAVY, ldw.ENTRANCE_TANK, str(AEGIS)),
        snap(100000, rows(0.0) + [(TIED, -524.0, 2212.0, 100.0, MEND)]),
        note(100100, TIED, ldw.ENTRANCE_TANK, str(AEGIS)),
        note(105000, BULWARK, ldw.PHASE, "2"),
        snap(110000, rows(0.0) + [(TIED, -590.0, 2230.0, 100.0, AEGIS), (BOSS, -620.0, 2211.0, 100.0, BULWARK),
                                  (PHASED, -524.0, 2212.0, 100.0, MEND)]),
        note(110100, PHASED, ldw.ENTRANCE_TANK, str(AEGIS)),
        {"t": 120000, "e": "end", "out": "kill"},
    ]


class EntranceOwner(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(entrance_pull())

    def test_the_load_counts_other_live_adds_on_each_tank_at_the_first_sighting(self):
        loads = [row[6] for row in ldw.entrance_misdirects(self.trace, ldw.add_handling(self.trace))]
        self.assertEqual(loads, [{BULWARK: 0, AEGIS: 2}, {BULWARK: 0, AEGIS: 2}, {BULWARK: 0, AEGIS: 0},
                                 {AEGIS: 1}])

    def test_owners_count_the_fewest_and_the_ties(self):
        rows = ldw.entrance_misdirects(self.trace, ldw.add_handling(self.trace))
        self.assertEqual(ldw.entrance_owners(rows), (3, 1, {BULWARK: 1, AEGIS: 3}))

    def test_adds_section_prints_the_owner_total_and_each_load(self):
        text = printed(ldw.show_adds, self.trace)
        self.assertIn("entrance adds 4, on the tank holding fewest 3 (1 tied): Bulwark (low) 1, Aegis (high) 3", text)
        self.assertIn("entrance fanatic 0:50.000: its tank Bulwark holding 0 (Aegis 2);", text)
        self.assertIn("entrance adherent 1:00.000: its tank Aegis holding 2 (Bulwark 0);", text)


def stale_pull() -> list[dict]:
    def move(when: int, guid: int, mover: str, x: float, y: float) -> dict:
        return {"t": when, "e": "move", "g": guid, "by": mover, "ok": 1, "x": x, "y": y, "tgt": 0}

    high, low = ldw.PHASE_ONE_STANDS["high"], ldw.PHASE_ONE_STANDS["low"]
    return pull()[:-1] + [
        note(10000, BULWARK, ldw.DOOR, "high"),
        move(10000, BULWARK, ldw.DOOR_WALK, *high),
        note(10000, AEGIS, ldw.DOOR, "low"),
        move(10000, AEGIS, ldw.DOOR_WALK, *low),
        note(12000, BULWARK, ldw.DOOR, "none"),
        note(12000, AEGIS, ldw.DOOR, "none"),
        snap(12000, [(BULWARK, -600.0, 2210.0, 100.0, 0), (AEGIS, -626.0, 2195.0, 100.0, 0)]),
        snap(13000, [(BULWARK, -615.0, 2220.0, 100.0, 0)]),
        snap(14500, [(BULWARK, -626.0, 2228.0, 100.0, 0)]),
        note(20000, BULWARK, ldw.DOOR, "high"),
        move(20000, BULWARK, ldw.DOOR_WALK, *high),
        note(21000, BULWARK, ldw.DOOR, "none"),
        note(21000, BULWARK, ldw.RELEASE, "stand"),
        move(21100, BULWARK, "reach melee", -600.0, 2211.0),
        {"t": 120000, "e": "end", "out": "kill"},
    ]


class StaleWalk(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(stale_pull())

    def test_a_walk_kept_after_its_stand_ends_counts_until_it_arrives(self):
        self.assertEqual(ldw.stale_stand_walks(self.trace), ([2500], 1))

    def test_adds_section_prints_the_kept_walks_and_releases(self):
        self.assertIn("stand walks kept past the stand's end: 1 of 1 s or more, median 2.5 s; 1 released",
                      printed(ldw.show_adds, self.trace))


WARDEN = 6206
RISER = 8010
MIGHTY = 8011
EMPOWERED = 8012
WAVE = 8013


def guide_pull() -> list[dict]:
    def her(when: int, x: float, victim: int, extra: list[tuple] = ()) -> dict:
        return snap(when, [(BOSS, x, 2211.0, 100.0, victim)] + list(extra))

    def cast(when: int, source: int, spell: int, target: int = 0, cast_ms: int = 0) -> dict:
        return {"t": when, "e": "cast", "s": source, "sp": spell, "tgt": target, "ct": cast_ms}

    records = pull()
    records[0]["diff"] = 3
    records[0]["roster"].append({"g": WARDEN, "n": "Warden", "r": "tank", "c": "x", "h": 0})
    return records[:3] + [
        {"e": "spell", "sp": 32182, "n": "Heroism"},
        {"e": "spell", "sp": 8012, "n": "Purge"},
        {"e": "spell", "sp": 48945, "n": "Frost Resistance Aura"},
        {"e": "spell", "sp": 31821, "n": "Aura Mastery"},
        {"t": 0, "e": "unit", "g": RISER, "en": 37949, "n": "Cult Adherent"},
        {"t": 0, "e": "unit", "g": MIGHTY, "en": 37890, "n": "Cult Fanatic"},
        {"t": 0, "e": "unit", "g": EMPOWERED, "en": 37949, "n": "Cult Adherent"},
        {"t": 0, "e": "unit", "g": WAVE, "en": 37890, "n": "Cult Fanatic"},
        note(50, BULWARK, ldw.PHASE, "1"),
        cast(10000, BOSS, ldw.SPELL_DOMINATE_MIND, MEND),
        cast(10100, BOSS, ldw.SPELL_DOMINATE_MIND, ARKOS),
        note(9500, 0, ldw.DOMINATE_DUE, "1"),
        note(12000, 0, ldw.DOMINATE_DUE, "0"),
        cast(55000, BOSS, ldw.SPELL_DOMINATE_MIND, MEND),
        aura(10000, MEND, ldw.SPELL_DOMINATE_MIND),
        aura(55000, MEND, ldw.SPELL_DOMINATE_MIND),
        {"t": 56000, "e": "dmg", "s": BRAMBLE, "d": MEND, "sp": 0, "a": 4000},
        {"t": 60000, "e": "death", "g": MEND, "killer": BRAMBLE},
        cast(20000, MIGHTY, ldw.VAMPIRIC_MIGHT),
        cast(21500, BRAMBLE, 8012, MIGHTY),
        cast(40000, MIGHTY, ldw.VAMPIRIC_MIGHT),
        cast(30000, EMPOWERED, 72487, BULWARK, 2000),
        cast(31000, ARKOS, 1766, EMPOWERED),
        cast(50000, EMPOWERED, 72487, BULWARK, 2000),
        {"t": 52100, "e": "dmg", "s": EMPOWERED, "d": BULWARK, "sp": 72487, "a": 9000},
        cast(35000, RISER, 71234),
        snap(36000, [(RISER, -600.0, 2190.0, 100.0, BULWARK)]),
        snap(47000, [(RISER, -600.0, 2190.0, 5.0, BULWARK), (MIGHTY, -600.0, 2160.0, 100.0, AEGIS)]),
        snap(89000, [(MIGHTY, -600.0, 2160.0, 0.0, AEGIS), (EMPOWERED, -590.0, 2240.0, 50.0, BULWARK)]),
        {"t": 80000, "e": "aura", "d": MEND, "s": AEGIS, "sp": 48945, "r": 0},
        note(90000, BULWARK, ldw.PHASE, "2"),
        note(88000, 0, ldw.PUSH, "1"),
        note(89500, 0, ldw.PUSH, "0"),
        her(91000, -630.0, MEND),
        her(93000, -620.0, WARDEN),
        cast(95000, BRAMBLE, 32182),
        her(96000, -610.0, WARDEN),
        her(101000, -600.0, WARDEN),
        her(111000, -598.0, BULWARK),
        her(131000, -598.0, BULWARK, [(WAVE, -578.7, 2154.2, 100.0, MEND), (WARDEN, -600.0, 2180.0, 100.0, 0),
                                      (AEGIS, -598.0, 2245.0, 100.0, 0)]),
        her(141000, -597.0, AEGIS),
        her(146000, -597.0, AEGIS),
        cast(129000, AEGIS, 31821),
        cast(131500, BOSS, 72908),
        cast(150000, AEGIS, 31821),
        {"t": 145000, "e": "aura", "d": MEND, "s": AEGIS, "sp": 48945, "r": 1},
        {"t": 160000, "e": "end", "out": "kill"},
    ]


class Guide(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(guide_pull())
        cls.rows = {name: (result, measured) for name, _, result, measured in ldw.guide_rows(cls.trace)}

    def test_pickup_times_her_first_tank_from_the_break(self):
        self.assertEqual(self.rows["phase 2 pickup"], ("pass", "Warden after 3.0 s"))

    def test_the_third_tank_share_weights_each_snapshot(self):
        self.assertEqual(self.rows["two tanks share her"], ("pass", "Bulwark 57%, Warden 34%, Aegis 9%"))

    def test_center_skips_the_first_ten_seconds(self):
        self.assertEqual(self.rows["tanked at the center"], ("pass", "median 1 yd off it over 5 snapshots"))

    def test_center_reads_her_tank_where_its_row_shows(self):
        reach_off = [snap(when, [(BOSS, -589.0, 2211.0, 100.0, BULWARK), (BULWARK, -598.0, 2211.0, 100.0, BOSS)])
                     for when in range(150000, 157000, 1000)]
        rows = {name: (result, measured) for name, _, result, measured in ldw.guide_rows(load(guide_pull() + reach_off))}
        self.assertEqual(rows["tanked at the center"], ("pass", "median 0 yd off it over 12 snapshots"))
        her_off = [snap(when, [(BOSS, -589.0, 2211.0, 100.0, BULWARK)]) for when in range(150000, 157000, 1000)]
        rows = {name: (result, measured) for name, _, result, measured in ldw.guide_rows(load(guide_pull() + her_off))}
        self.assertEqual(rows["tanked at the center"], ("FAIL", "median 9 yd off it over 12 snapshots"))

    def test_the_add_tank_is_the_free_tank_nearest_the_waves_stand(self):
        self.assertEqual(self.rows["add tank at the next door"], ("pass", "median 2 yd (2) over 1 wave(s)"))

    def test_push_counts_adds_up_before_the_break_and_the_hold(self):
        self.assertEqual(self.rows["wave cleared before the push"], ("FAIL", "1 add(s) up, ldw.push held 1.5 s"))

    def test_lust_after_the_break_on_a_tank(self):
        self.assertEqual(self.rows["lust in phase 2"],
                         ("pass", "Heroism 1:35.000, 5.0 s after the break, her on a tank"))

    def test_purge_answers_within_three_seconds(self):
        self.assertEqual(self.rows["Vampiric Might purged"], ("FAIL", "1/2 (Purge 1)"))

    def test_purge_owes_nothing_for_an_add_dead_inside_the_window(self):
        dying = [{"t": 0, "e": "unit", "g": 8014, "en": 37890, "n": "Cult Fanatic"},
                 {"t": 60000, "e": "cast", "s": 8014, "sp": ldw.VAMPIRIC_MIGHT, "tgt": 0, "ct": 0},
                 snap(60500, [(8014, -600.0, 2160.0, 20.0, AEGIS)]),
                 snap(61500, [(8014, -600.0, 2160.0, 0.0, AEGIS)])]
        rows = {name: (result, measured) for name, _, result, measured in ldw.guide_rows(load(guide_pull() + dying))}
        self.assertEqual(rows["Vampiric Might purged"], ("FAIL", "1/2 (Purge 1), 1 on an add dead within 3 s"))

    def test_blast_splits_landed_from_kicked(self):
        self.assertEqual(self.rows["Deathchill Blast kicked"], ("FAIL", "1/2 landed, 1 kicked"))

    def test_a_risen_add_dies_when_it_last_shows_alive(self):
        self.assertEqual(self.rows["reanimated adds die fast"], ("pass", "1/1 (adherent median 12 s)"))

    def test_dominate_due_counts_each_cast_group_once(self):
        self.assertEqual(self.rows["area damage held for Mind"], ("FAIL", "1/2"))

    def test_deaths_and_raid_damage_inside_a_domination(self):
        self.assertEqual(self.rows["no dominated player dies"],
                         ("FAIL", "1 in 2 dominations, 4k raid damage on them"))

    def test_frost_aura_covers_phase_two_until_removed(self):
        self.assertEqual(self.rows["Frost Resistance Aura"], ("FAIL", "79% of phase 2"))

    def test_mastery_counts_casts_near_a_volley(self):
        self.assertEqual(self.rows["Aura Mastery on volleys"], ("FAIL", "1/2, 1 volley(s)"))

    def test_guide_section_prints_the_rule_and_the_value(self):
        text = printed(ldw.show_guide, self.trace)
        self.assertIn("phase 2 pickup                pass  [her on a tank within 10 s of the break] Warden after 3.0 s",
                      text)
        self.assertNotIn("guide", ldw.SUMMARY)

    def test_the_tank_share_reads_the_add_tank_by_its_role(self):
        roles = [note(90000, BULWARK, ldw.ROLE, "boss"), note(90000, WARDEN, ldw.ROLE, "adds"),
                 note(90000, AEGIS, ldw.ROLE, "boss")]
        rows = {name: (result, measured) for name, _, result, measured in ldw.guide_rows(load(guide_pull() + roles))}
        self.assertEqual(rows["two tanks share her"],
                         ("FAIL", "on the add tank 34%; Bulwark 57%, Warden 34%, Aegis 9%"))

    def test_no_lust_without_a_break_reads_na(self):
        records = [rec for rec in guide_pull() if rec.get("k") != ldw.PHASE and rec.get("sp") != 32182]
        rows = {name: (result, measured) for name, _, result, measured in ldw.guide_rows(load(records))}
        self.assertEqual(rows["lust in phase 2"], ("n/a", "none cast, no phase 2"))

    def test_without_a_third_tank_or_a_break_the_lines_read_na(self):
        records = [rec for rec in guide_pull() if rec.get("k") != ldw.PHASE]
        records[0]["roster"] = records[0]["roster"][:-1]
        rows = {name: result for name, _, result, _ in ldw.guide_rows(load(records))}
        self.assertEqual(rows["two tanks share her"], "n/a")
        self.assertEqual(rows["phase 2 pickup"], "n/a")
        self.assertEqual(rows["tanked at the center"], "n/a")


SHADE_ONE = 9001
SHADE_TWO = 9002


def setup_pull() -> list[dict]:
    def cast(when: int, source: int, spell: int, target: int = 0, cast_ms: int = 0) -> dict:
        return {"t": when, "e": "cast", "s": source, "sp": spell, "tgt": target, "ct": cast_ms}

    def phase_one(when: int) -> dict:
        return snap(when, [(BULWARK, -626.0, 2195.0, 100.0, 0), (AEGIS, -626.0, 2232.0, 100.0, 0),
                           (MEND, -638.0, 2213.0, 100.0, 0), (BRAMBLE, -600.0, 2211.0, 100.0, 0)])

    return pull()[:3] + [
        {"e": "spell", "sp": 31884, "n": "Avenging Wrath"},
        {"e": "spell", "sp": 64205, "n": "Divine Sacrifice"},
        {"t": 0, "e": "unit", "g": FANATIC, "en": 37890, "n": "Cult Fanatic"},
        {"t": 0, "e": "unit", "g": ADHERENT, "en": 37949, "n": "Cult Adherent"},
        {"t": 0, "e": "unit", "g": SHADE_ONE, "en": ldw.SHADE, "n": "Vengeful Shade"},
        {"t": 0, "e": "unit", "g": SHADE_TWO, "en": ldw.SHADE, "n": "Vengeful Shade"},
        note(50, BULWARK, ldw.PHASE, "1"),
        note(100, BULWARK, ldw.DOOR, "low"),
        note(100, AEGIS, ldw.DOOR, "high"),
        note(100, ARKOS, ldw.SPOT, "1"),
        note(100, BRAMBLE, ldw.ROTA, "1"),
        phase_one(16000),
        phase_one(17000),
        cast(3000, ADHERENT, 70594, BULWARK, 2000),
        cast(3500, ARKOS, 1766, ADHERENT),
        cast(5000, BRAMBLE, ldw.FROST_TRAP),
        cast(8000, ADHERENT, 70594, BULWARK, 2000),
        aura(10000, MEND, ldw.NITRO_SPEED),
        cast(20000, BULWARK, 31884),
        cast(20000, BRAMBLE, ldw.FROST_TRAP),
        cast(30000, FANATIC, ldw.DARK_TRANSFORMATION),
        note(31000, BULWARK, ldw.KITE, "1"),
        {"t": 35000, "e": "dmg", "s": FANATIC, "d": ARKOS, "sp": 0, "a": 30000, "ok": 1},
        note(41000, BULWARK, ldw.KITE, "0"),
        note(60000, BULWARK, ldw.PHASE, "2"),
        aura(61000, AEGIS, ldw.NITRO_SPEED),
        note(61000, AEGIS, ldw.NITRO, "pickup 45"),
        snap(62000, [(BOSS, -598.0, 2211.0, 100.0, AEGIS)]),
        cast(63000, BOSS, 71420, AEGIS, 2000),
        cast(63500, BRAMBLE, 2139, BOSS),
        cast(65000, AEGIS, 31884),
        aura(69000, BRAMBLE, ldw.NITRO_SPEED),
        note(69050, BRAMBLE, ldw.NITRO, "shade"),
        snap(69400, [(SHADE_ONE, -600.0, 2211.0, 100.0, BRAMBLE), (BRAMBLE, -605.0, 2211.0, 100.0, 0),
                     (SHADE_TWO, -580.0, 2211.0, 100.0, MEND)]),
        cast(69500, AEGIS, 64205),
        {"t": 70000, "e": "dmg", "s": SHADE_ONE, "d": BRAMBLE, "sp": 72012, "a": 24000},
        {"t": 80000, "e": "end", "out": "kill"},
    ]


class Setup(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rows = {name: (result, measured) for name, _, result, measured in ldw.guide_rows(load(setup_pull()))}

    def test_stands_read_each_side_tank_at_its_old_corner(self):
        self.assertEqual(self.rows["tanks at their phase 1 stand"], ("pass", "median 2 yd over 4 snapshots"))

    def test_stands_read_a_tank_at_the_front_stand(self):
        front = note(200, AEGIS, ldw.DOOR, "front")
        rows = {name: (result, measured) for name, _, result, measured in ldw.guide_rows(load(setup_pull() + [front]))}
        self.assertEqual(rows["tanks at their phase 1 stand"], ("FAIL", "median 11 yd over 4 snapshots"))

    def test_stands_read_the_side_tanks_beside_the_trap_spot(self):
        sides = [note(200, BULWARK, ldw.DOOR, "front low"), note(200, AEGIS, ldw.DOOR, "front high")] + [
            snap(when, [(BULWARK, -626.0, 2207.0, 100.0, 0), (AEGIS, -626.0, 2216.5, 100.0, 0)])
            for when in (18000, 19000, 20000)]
        rows = {name: (result, measured) for name, _, result, measured in ldw.guide_rows(load(setup_pull() + sides))}
        self.assertEqual(rows["tanks at their phase 1 stand"], ("pass", "median 1 yd over 10 snapshots"))

    def test_platform_counts_ranged_and_healers_before_the_break(self):
        self.assertEqual(self.rows["raid on her platform"], ("FAIL", "50% of ranged and healer snapshots"))

    def test_platform_skips_the_walk_in(self):
        walk_in = snap(1000, [(MEND, -560.0, 2211.0, 100.0, 0), (BRAMBLE, -560.0, 2211.0, 100.0, 0)])
        rows = {name: (result, measured) for name, _, result, measured in ldw.guide_rows(load(setup_pull() + [walk_in]))}
        self.assertEqual(rows["raid on her platform"], ("FAIL", "50% of ranged and healer snapshots"))

    def test_platform_leaves_ranged_out_from_the_push_hold(self):
        floor = snap(18000, [(MEND, -641.0, 2211.0, 100.0, 0), (BRAMBLE, -609.0, 2197.0, 100.0, 0)])
        push = note(17500, BULWARK, ldw.PUSH, "1")
        before, after = (ldw.platform_stay(load(setup_pull() + extra))["total"] for extra in ([floor], [floor, push]))
        self.assertEqual(after["heal"], before["heal"])
        self.assertLess(after["ranged"], before["ranged"])

    def test_platform_is_the_floor_between_the_pillars_behind_them(self):
        hunters_back = snap(18000, [(MEND, -650.0, 2206.9, 100.0, 0), (BRAMBLE, -641.0, 2214.0, 100.0, 0)])
        rows = {name: (result, measured)
                for name, _, result, measured in ldw.guide_rows(load(setup_pull() + [hunters_back]))}
        self.assertEqual(rows["raid on her platform"], ("FAIL", "67% of ranged and healer snapshots"))

    def test_platform_charges_a_bot_off_it_to_its_last_mover(self):
        def move(when: int, guid: int, mover: str) -> dict:
            return {"t": when, "e": "move", "g": guid, "by": mover, "ok": 1, "x": 0.0, "y": 0.0, "tgt": 0}

        spare_away = snap(18000, [(BULWARK, -626.0, 2195.0, 100.0, 0), (AEGIS, -590.0, 2250.0, 100.0, 0),
                                  (MEND, -610.0, 2240.0, 100.0, 0), (BRAMBLE, -600.0, 2211.0, 100.0, 0)])
        extra = [note(100, AEGIS, ldw.ROLE, "spare"), move(15500, BRAMBLE, "reach spell"),
                 move(17500, MEND, "icc lady deathwhisper healer"), spare_away]
        out = printed(ldw.show_platform, load(setup_pull() + extra))
        self.assertIn("3 snapshots: on her platform heal 66%, ranged 0%", out)
        self.assertIn("off, ranged, last moved by reach spell: 75% of off snapshots", out)
        self.assertIn("off, heal, last moved by icc lady deathwhisper healer: 25% of off snapshots", out)
        self.assertIn("healers off it with a tank over 35 yd from it: 1 snapshot(s)", out)
        self.assertIn("tank over 35 yd from it, ldw.role spare: 33% of snapshots", out)

    def test_frost_trap_uptime_caps_each_cast_at_thirty_seconds(self):
        self.assertEqual(self.rows["Frost Trap at the add stand"], ("pass", "2 cast(s), down 75% of phase 1"))

    def test_deformed_kills_and_kite_time(self):
        self.assertEqual(self.rows["Deformed Fanatic kited"], ("FAIL", "1 killed by 1 Deformed, ldw.kite held 10 s"))

    def test_shades_rate_blasts_per_shade(self):
        self.assertEqual(self.rows["shades outrun"], ("FAIL", "1/2 blasted, 1 hit, 0 died"))

    def test_nitro_matches_each_use_to_its_note(self):
        self.assertEqual(self.rows["Nitro on deciding walks"], ("FAIL", "3 used: other 1, pickup 1, shade 1"))

    def test_takeover_counts_casts_after_a_tank_took_her(self):
        self.assertEqual(self.rows["tank cooldowns on takeover"], ("FAIL", "1/2 within 10 s of taking her"))

    def test_takeover_credits_a_cast_between_the_snapshots_around_the_turn(self):
        extra = [snap(61750, [(BOSS, -598.0, 2211.0, 100.0, MEND)]),
                 {"t": 61900, "e": "cast", "s": AEGIS, "sp": 31884, "tgt": 0, "ct": 0}]
        rows = {name: (result, measured) for name, _, result, measured in ldw.guide_rows(load(setup_pull() + extra))}
        self.assertEqual(rows["tank cooldowns on takeover"], ("FAIL", "2/3 within 10 s of taking her"))

    def test_takeover_window_ends_ten_seconds_after_the_snapshot_showing_the_turn(self):
        extra = [snap(61750, [(BOSS, -598.0, 2211.0, 100.0, MEND)]),
                 {"t": 71900, "e": "cast", "s": AEGIS, "sp": 31884, "tgt": 0, "ct": 0},
                 {"t": 72100, "e": "cast", "s": AEGIS, "sp": 31884, "tgt": 0, "ct": 0}]
        rows = {name: (result, measured) for name, _, result, measured in ldw.guide_rows(load(setup_pull() + extra))}
        self.assertEqual(rows["tank cooldowns on takeover"], ("FAIL", "2/4 within 10 s of taking her"))

    def test_sacrifice_needs_a_shade_near_its_victim(self):
        self.assertEqual(self.rows["Divine Sacrifice on blasts"],
                         ("pass", "1/1 with a shade within 12 yd of its victim"))

    def test_bolt_kicks_credit_the_spot_holder(self):
        self.assertEqual(self.rows["Deathchill Bolts kicked"], ("FAIL", "1/2 kicked, 1 by a spot interrupter"))

    def test_a_felhunter_spell_lock_kicks_a_bolt(self):
        lock = {"t": 8500, "e": "cast", "s": BRAMBLE, "sp": 19647, "tgt": ADHERENT, "ct": 0}
        rows = {name: (result, measured) for name, _, result, measured in ldw.guide_rows(load(setup_pull() + [lock]))}
        self.assertEqual(rows["Deathchill Bolts kicked"], ("pass", "2/2 kicked, 1 by a spot interrupter"))

    def test_frostbolt_kicks_credit_the_rotation(self):
        self.assertEqual(self.rows["Frostbolt rotation"], ("pass", "1/1 kicked, 1 by the ldw.rota rotation"))

    def test_kite_splits_deformed_swings_and_counts_charges_back_in(self):
        extra = [{"t": 33000, "e": "act", "g": BULWARK, "a": "charge", "vd": "OK"},
                 {"t": 29000, "e": "act", "g": BULWARK, "a": "charge", "vd": "OK"},
                 {"t": 34000, "e": "act", "g": AEGIS, "a": "intercept", "vd": "OK"},
                 {"t": 36000, "e": "dmg", "s": FANATIC, "d": BULWARK, "sp": 0, "a": 20000},
                 {"t": 37000, "e": "dmg", "s": FANATIC, "d": BULWARK, "sp": 70670, "a": 9000},
                 {"t": 42000, "e": "dmg", "s": FANATIC, "d": AEGIS, "sp": 0, "a": 40000, "ok": 1},
                 {"t": 29000, "e": "dmg", "s": FANATIC, "d": MEND, "sp": 0, "a": 5000}]
        out = printed(ldw.show_kite, load(setup_pull() + extra))
        self.assertIn("1 Deformed, ldw.kite held 10 s over 1 span(s)", out)
        self.assertIn("its melee: 1 on a kiting tank (0 dead), 1 on another tank (1 dead), 1 on others (1 dead)", out)
        self.assertIn("charges while kiting: 1 (charge 1)", out)
        self.assertIn("0:31.000  Bulwark  kite 10.0 s  1 swing(s)  1 charge(s)", out)

    def test_kite_reads_where_its_kiting_tank_stood_and_its_failed_hops(self):
        extra = [{"t": 35500, "e": "snap", "u": [[BULWARK, -650.0, 2250.0, 51.0, 0.0, 100.0, 0.0, 0, 0]]},
                 {"t": 35600, "e": "act", "g": BULWARK, "a": ldw.KITE_ACTION, "vd": "FAILED"},
                 {"t": 36000, "e": "dmg", "s": FANATIC, "d": BULWARK, "sp": 0, "a": 20000},
                 {"t": 37000, "e": "snap", "u": [[BULWARK, -610.0, 2211.0, 51.0, 0.0, 100.0, 0.0, 0, 1]]},
                 {"t": 37500, "e": "dmg", "s": FANATIC, "d": BULWARK, "sp": 0, "a": 20000}]
        out = printed(ldw.show_kite, load(setup_pull() + extra))
        self.assertIn("on a kiting tank: 1 of 2 swing(s) while it stood, 1 45 yd or more from the room's middle;"
                      " kite spot not found 1 time(s)", out)

    def test_kite_span_ends_at_its_tanks_death(self):
        extra = [{"t": 35000, "e": "dmg", "s": FANATIC, "d": BULWARK, "sp": 0, "a": 60000, "ok": 1},
                 {"t": 35004, "e": "death", "g": BULWARK, "killer": FANATIC}]
        trace = load(setup_pull() + extra)
        out = printed(ldw.show_kite, trace)
        self.assertIn("1 Deformed, ldw.kite held 4 s over 1 span(s)", out)
        self.assertIn("0:31.000  Bulwark  kite 4.0 s  1 swing(s)  dead", out)
        rows = {name: (result, measured) for name, _, result, measured in ldw.guide_rows(trace)}
        self.assertEqual(rows["Deformed Fanatic kited"], ("FAIL", "2 killed by 1 Deformed, ldw.kite held 4 s"))

    def test_kite_reads_its_turns_onto_non_tanks_and_their_walks_out(self):
        extra = [snap(29000, [(FANATIC, -620.0, 2200.0, 100.0, ARKOS)]),
                 snap(32000, [(FANATIC, -620.0, 2200.0, 100.0, ARKOS)]),
                 snap(33000, [(FANATIC, -620.0, 2200.0, 100.0, 0)]),
                 snap(34000, [(FANATIC, -620.0, 2200.0, 100.0, BULWARK)]),
                 snap(36000, [(FANATIC, -620.0, 2200.0, 100.0, BRAMBLE)]),
                 note(32100, ARKOS, ldw.TARGET, "deformed"),
                 note(32100, BRAMBLE, ldw.TARGET, "deformed"),
                 note(33000, MEND, ldw.DODGE, "deformed"),
                 note(34000, MEND, ldw.DODGE, "none"),
                 note(36500, BRAMBLE, ldw.CAST_BREAK, "deformed")]
        trace = load(setup_pull() + extra)
        self.assertEqual(ldw.kite_watch(trace)["turns"], [(32000, 34000, ARKOS, BULWARK), (36000, None, BRAMBLE, None)])
        out = printed(ldw.show_kite, trace)
        self.assertIn("on a non-tank: 2 time(s), back on a tank in 1 after a median 2.0 s", out)
        self.assertIn("non-tanks: melee picked it 1 time(s), walked out of its reach 1 time(s) by 1 bot(s),"
                      " 1 cast(s) broken", out)

    def test_kite_reads_platform_hops_casts_and_tanks_left_in_its_reach(self):
        def hop(when: int, x: float, y: float) -> dict:
            return {"t": when, "e": "move", "g": BULWARK, "by": ldw.KITE_ACTION, "ok": 1, "x": x, "y": y, "tgt": 0}

        extra = [hop(32000, -630.0, 2210.0), hop(34000, -610.0, 2210.0),
                 {"t": 33000, "e": "cast", "s": BULWARK, "sp": 48782, "tgt": BULWARK, "ct": 2500},
                 {"t": 33500, "e": "cast", "s": BULWARK, "sp": 48952, "tgt": 0, "ct": 0},
                 snap(42000, [(FANATIC, -610.0, 2200.0, 100.0, AEGIS), (AEGIS, -612.0, 2200.0, 100.0, 0),
                              (BULWARK, -630.0, 2200.0, 100.0, 0)]),
                 snap(43500, [(FANATIC, -610.0, 2200.0, 100.0, MEND), (AEGIS, -612.0, 2200.0, 100.0, 0),
                              (BULWARK, -616.0, 2200.0, 100.0, 0)]),
                 snap(44000, [(FANATIC, -610.0, 2200.0, 100.0, MEND), (AEGIS, -640.0, 2200.0, 100.0, 0),
                              (BULWARK, -616.0, 2200.0, 100.0, 0)])]
        out = printed(ldw.show_kite, load(setup_pull() + extra))
        self.assertIn("kite hops onto her platform: 1 of 2; cast-time casts while kiting: 1", out)
        self.assertIn("on a tank not holding ldw.kite: 1 time(s) for 1 s or more;"
                      " a tank within 9 yd of it on another: 2 time(s)", out)

    def test_kite_reads_the_snare_duty_and_the_snares_and_stuns_on_it(self):
        extra = [{"e": "spell", "sp": 5116, "n": "Concussive Shot"},
                 {"t": 29000, "e": "cast", "s": BRAMBLE, "sp": 5116, "tgt": FANATIC, "ct": 0},
                 note(32000, BRAMBLE, ldw.SNARE, str(FANATIC)),
                 {"t": 32100, "e": "cast", "s": BRAMBLE, "sp": 5116, "tgt": FANATIC, "ct": 0},
                 note(32200, BRAMBLE, ldw.SNARE, "0"),
                 note(34000, MEND, ldw.SNARE, str(FANATIC)),
                 note(34200, MEND, ldw.SNARE, "0"),
                 {"t": 33000, "e": "cast", "s": BULWARK, "sp": 10308, "tgt": FANATIC, "ct": 0}]
        out = printed(ldw.show_kite, load(setup_pull() + extra))
        self.assertIn("ldw.snare: 2 dut(ies), 1 cast by the holder; snares on it: Concussive Shot 1;"
                      " stuns on it: Hammer of Justice 1", out)

    def test_kite_credits_a_shadowfury_to_its_holders_stun_duty(self):
        extra = [note(32000, BRAMBLE, ldw.STUN, str(FANATIC)),
                 {"t": 32500, "e": "cast", "s": BRAMBLE, "sp": 47847, "tgt": 0, "ct": 0},
                 note(32600, BRAMBLE, ldw.STUN, "0"),
                 {"t": 33500, "e": "cast", "s": MEND, "sp": 47847, "tgt": 0, "ct": 0}]
        self.assertIn("stuns on it: Shadowfury 1", printed(ldw.show_kite, load(setup_pull() + extra)))

    def test_kite_lists_each_kill_with_its_victim_and_yards(self):
        extra = [snap(34000, [(FANATIC, -620.0, 2200.0, 100.0, ARKOS), (ARKOS, -624.0, 2203.0, 100.0, 0)])]
        out = printed(ldw.show_kite, load(setup_pull() + extra))
        self.assertIn("kill 0:35.000  Arkos (melee, not kiting)  melee  5.0 yd", out)

    def test_kite_splits_its_kills_at_the_first_tank_death(self):
        extra = [{"t": 33000, "e": "death", "g": AEGIS, "killer": FANATIC},
                 {"t": 38000, "e": "dmg", "s": FANATIC, "d": MEND, "sp": 70670, "a": 30000, "ok": 1}]
        out = printed(ldw.show_kite, load(setup_pull() + extra))
        self.assertIn("its kills: 0 before the first tank death, 2 after", out)
        out = printed(ldw.show_kite, load(setup_pull()))
        self.assertIn("its kills: 1 before the first tank death (melee 1), 0 after", out)

    def test_kicks_count_interrupts_on_nothing_they_stop(self):
        extra = [{"t": 20000, "e": "cast", "s": MEND, "sp": 57994, "tgt": BOSS, "ct": 0},
                 {"t": 25000, "e": "cast", "s": ARKOS, "sp": 1766, "tgt": FANATIC, "ct": 0},
                 {"t": 12000, "e": "cast", "s": ARKOS, "sp": 1766, "tgt": ADHERENT, "ct": 0}]
        out = printed(ldw.show_kicks, load(setup_pull() + extra))
        self.assertIn("  on her: 1 (Wind Shear 1)", out)
        self.assertIn("  on adds: 2 (Kick 2)", out)
        self.assertIn("  on her: 0\n", printed(ldw.show_kicks, load(setup_pull())))


def control_pull() -> list[dict]:
    def cast(when: int, source: int, spell: int, target: int) -> dict:
        return {"t": when, "e": "cast", "s": source, "sp": spell, "tgt": target, "ct": 0}

    held = [snap(when, [(FANATIC, -626.0, 2211.0, 100.0, BULWARK)]) for when in (1000, 2000, 3000, 4000, 5000)]
    return pull()[:3] + held + [
        {"t": 0, "e": "unit", "g": FANATIC, "en": ldw.CULT_FANATIC, "n": "Cult Fanatic"},
        {"t": 0, "e": "unit", "g": LATE, "en": ldw.CULT_FANATIC, "n": "Cult Fanatic"},
        note(50, BULWARK, ldw.PHASE, "1"),
        note(1500, ARKOS, ldw.STUN, str(FANATIC)),
        cast(1600, ARKOS, 10308, FANATIC),
        {"t": 1700, "e": "dmg", "s": FANATIC, "d": BULWARK, "a": 9000, "ok": 0},
        {"t": 3600, "e": "dmg", "s": FANATIC, "d": BULWARK, "a": 9000, "ok": 0},
        note(1800, ARKOS, ldw.STUN, "0"),
        note(4100, BULWARK, ldw.STUN, str(FANATIC)),
        note(4500, BULWARK, ldw.STUN, "0"),
        note(1000, BRAMBLE, ldw.SIDE_MISDIRECT, str(BULWARK)),
        cast(1200, BRAMBLE, ldw.MISDIRECTION, BULWARK),
        note(1300, BRAMBLE, ldw.SIDE_MISDIRECT, "0"),
        note(1500, BRAMBLE, ldw.ADD_CAP, "1"),
        note(2500, BRAMBLE, ldw.ADD_CAP, "0"),
        note(2000, MEND, ldw.SALVATION, str(BRAMBLE)),
        cast(2100, MEND, ldw.HAND_OF_SALVATION, BRAMBLE),
        note(2200, MEND, ldw.SALVATION, "0"),
        cast(5000, MEND, ldw.HAND_OF_SALVATION, ARKOS),
        note(3000, ARKOS, ldw.CAP_SWAP, "swap"),
        note(3500, ARKOS, ldw.CAP_SWAP, "swap"),
        note(4000, ARKOS, ldw.CAP_SWAP, "stop"),
        note(1000, FANATIC, ldw.SHARE, str(AEGIS)),
        note(1100, LATE, ldw.SHARE, str(BULWARK)),
        note(1200, LATE, ldw.SHARE, str(AEGIS)),
        {"t": 6000, "e": "end", "out": "kill"},
    ]


class Control(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(control_pull())

    def test_held_time_counts_the_stunned_share_and_the_duties(self):
        report = ldw.fanatic_control(self.trace)
        self.assertEqual((report["held"], report["stunned"]), (4000, 2000))
        self.assertEqual((report["stun"], report["side"], report["salv"]), ((2, 1), (1, 1), (1, 1)))
        self.assertEqual(report["hands"], (2, 1))

    def test_an_untargeted_stun_goes_to_its_holders_duty_add_and_counts_on_a_deformed(self):
        deformed = 8004
        records = control_pull()
        records[-1:-1] = [{"t": 0, "e": "unit", "g": deformed, "en": 38135, "n": "Deformed Fanatic"},
                          note(2000, BRAMBLE, ldw.STUN, str(deformed)),
                          {"t": 2400, "e": "cast", "s": BRAMBLE, "sp": ldw.INTIMIDATION, "tgt": BRAMBLE, "ct": 0},
                          note(2500, BRAMBLE, ldw.STUN, "0"),
                          {"t": 3000, "e": "cast", "s": MEND, "sp": 47847, "tgt": 0, "ct": 0}]
        trace = load(records)
        aimed = [rec for rec in ldw.duty_aimed(trace, trace.of("cast")) if rec["sp"] in ldw.UNAIMED_STUNS]
        self.assertEqual([(rec["s"], rec["tgt"]) for rec in aimed], [(BRAMBLE, deformed)])
        report = ldw.fanatic_control(trace)
        self.assertEqual(report["stun"], (3, 2))
        self.assertEqual(report["stuns"], {"Hammer of Justice": 1})

    def test_stuns_diminish_and_end_at_the_next_swing(self):
        def stun(when: int) -> dict:
            return {"t": when, "e": "cast", "s": ARKOS, "sp": 10308, "tgt": FANATIC, "ct": 0}

        records = pull()[:3] + [{"t": 0, "e": "unit", "g": FANATIC, "en": ldw.CULT_FANATIC, "n": "Cult Fanatic"},
                                stun(1000), stun(10000), stun(14000), stun(16000), stun(40000),
                                {"t": 42000, "e": "dmg", "s": FANATIC, "d": BULWARK, "a": 9000, "ok": 0}]
        spans = ldw.stun_spans(load(records), {FANATIC}, 60000)
        self.assertEqual(spans[FANATIC], [(1000, 7000), (10000, 13000), (14000, 15500), (40000, 42000)])

    def test_control_section_prints_each_job(self):
        text = printed(ldw.show_control, self.trace)
        self.assertIn("Cult Fanatics on a tank 4 s, stunned 50% of it; stuns on them: Hammer of Justice 1", text)
        self.assertIn("ldw.stun: 2 stun dut(ies), 1 cast by the holder on its unit", text)
        self.assertIn("ldw.mdside: 1 side Misdirection dut(ies), 1 cast by the holder on its unit", text)
        self.assertIn("Misdirections cast 1; Hands of Salvation 2, 1 on a dealer whose ldw.addcap read 1", text)
        self.assertIn("ldw.capswap: stop 1, swap 2", text)
        self.assertIn("ldw.share, loose fanatics first owned per tank: Aegis 1, Bulwark 1", text)


def dealer_snap(when: int, target: int, dealt: int, rows: list[tuple] = ()) -> dict:
    rec = snap(when, list(rows))
    rec["u"].append([BRAMBLE, -641.0, 2211.0, 51.0, 0.0, 100.0, 0.0, target, 0, 0, 0, dealt])
    return rec


def melee_death(when: int, guid: int) -> dict:
    return {"t": when, "e": "death", "g": guid, "killer": BOSS, "rewind": [[when - 100, BOSS, 0, 40000]]}


def backout_pull() -> list[dict]:
    fanatic = (FANATIC, -600.0, 2160.0, 100.0, BULWARK)
    return pull()[:3] + [
        {"t": 0, "e": "unit", "g": FANATIC, "en": 37890, "n": "Cult Fanatic"},
        {"t": 0, "e": "unit", "g": LATE, "en": 37890, "n": "Cult Fanatic"},
        {"t": 0, "e": "unit", "g": SHADE_ONE, "en": ldw.SHADE, "n": "Vengeful Shade"},
        note(10, BULWARK, ldw.PHASE, "1"),
        dealer_snap(5000, BOSS, 1000, [fanatic]),
        dealer_snap(6000, BOSS, 5000, [fanatic]),
        dealer_snap(7000, FANATIC, 7000, [fanatic]),
        dealer_snap(8000, FANATIC, 9000, [fanatic]),
        note(15000, MEND, ldw.HEAL, "walk"),
        note(16000, MEND, ldw.HEAL, "in"),
        cleave(20000, BULWARK),
        cleave(20000, MEND),
        {"t": 30000, "e": "death", "g": AEGIS, "killer": FANATIC},
        note(40000, BULWARK, ldw.PUSH, "1"),
        note(49000, BULWARK, ldw.PUSH, "0"),
        dealer_snap(50000, FANATIC, 9000, [fanatic, (LATE, -600.0, 2160.0, 100.0, BULWARK)]),
        note(52000, BULWARK, ldw.PHASE, "2"),
        {"t": 52000, "e": "note", "k": ldw.OPEN, "txt": "1"},
        {"t": 53000, "e": "cast", "s": BRAMBLE, "sp": ldw.MISDIRECTION, "tgt": BULWARK},
        {"t": 54000, "e": "cast", "s": BRAMBLE, "sp": 49052, "tgt": BOSS},
        {"t": 54500, "e": "cast", "s": ARKOS, "sp": ldw.TRICKS_OF_THE_TRADE, "tgt": BULWARK},
        melee_death(55000, MEND),
        cleave(56000, ARKOS),
        {"t": 57000, "e": "note", "k": ldw.OPEN, "txt": "0"},
        note(60000, MEND, ldw.HEAL, "walk"),
        dealer_snap(82000, BOSS, 9000),
        note(84000, BRAMBLE, ldw.BRAKE, "1"),
        dealer_snap(84000, BOSS, 9000, [(SHADE_ONE, -600.0, 2200.0, 100.0, ARKOS)]),
        {"t": 85000, "e": "dmg", "s": SHADE_ONE, "d": ARKOS, "sp": 72012, "a": 23000, "ok": 0},
        {"t": 85000, "e": "dmg", "s": SHADE_ONE, "d": BRAMBLE, "sp": 72012, "a": 23000, "ok": 4000},
        note(86000, BRAMBLE, ldw.BRAKE, "0"),
        dealer_snap(86000, BOSS, 9000),
        dealer_snap(90000, BOSS, 9000),
        melee_death(95000, ARKOS),
        {"t": 100000, "e": "end", "out": "kill"},
    ]


class Backouts(unittest.TestCase):
    def test_each_change_reads_its_own_number(self):
        report = ldw.change_checks(load(backout_pull()))
        self.assertEqual(report.pop("phase_two")["ms"], 48000)
        self.assertEqual(report, {
            "blasts": 1, "bystanders": 1, "blast_dead": 1, "open_dead": 1, "late_dead": 1, "stopped": (2000, 8000),
            "broke": 52000, "wave_age": 2000, "redirects": (2, 1), "at_spawns": [1], "tank_dead": 1,
            "ranged_on_her": 6000, "heal_walks": 1, "cleaved": 1, "push_held": 9000})

    def test_the_section_prints_a_line_per_change_with_its_limit(self):
        text = printed(ldw.show_backouts, load(backout_pull()))
        self.assertIn("1 shade blast(s), 1 bystander hit(s), 1 dead [over 24 blasts, 90 hits or 4 dead]", text)
        self.assertIn("ranged stopped 25.0% of that time", text)
        self.assertIn("broke at 0:52.000, 2.0 s after a spawn, into a fresh wave", text)
        self.assertIn("2 redirect(s) in the hold, 1 used", text)
        self.assertIn("push held 9.0 s [a median over 24 s]", text)

    def test_phase_two_reads_drops_pickups_and_waves(self):
        fanatics = [(FANATIC, -598.0, 2160.0), (LATE, -579.0, 2160.0)]
        wave = [snap(60000, [(guid, x, y, 100.0, 0) for guid, x, y in fanatics]),
                snap(62000, [(guid, x, y, 100.0, BULWARK if guid == FANATIC else ARKOS) for guid, x, y in fanatics]),
                snap(65000, [(guid, x, y, 100.0, BULWARK) for guid, x, y in fanatics])]
        records = pull()[:3] + [
            {"t": 0, "e": "unit", "g": FANATIC, "en": 37890, "n": "Cult Fanatic"},
            {"t": 0, "e": "unit", "g": LATE, "en": 37890, "n": "Cult Fanatic"},
            {"t": 0, "e": "unit", "g": ADHERENT, "en": 37949, "n": "Cult Adherent"},
            note(10, BULWARK, ldw.PHASE, "1"),
            snap(49000, [(BOSS, -634.0, 2211.0, 100.0, BULWARK), (BRAMBLE, -609.0, 2211.0, 100.0, BOSS)]),
            note(50000, BULWARK, ldw.PHASE, "2")] + wave + [
            note(66000, BRAMBLE, ldw.DROP, "feign death"),
            note(66500, BULWARK, ldw.SECOND_TAUNT, "death grip"),
            {"t": 67000, "e": "cast", "s": AEGIS, "sp": ldw.HAND_OF_SALVATION, "tgt": BRAMBLE},
            cleave(70000, ARKOS),
            cleave(70000, MEND),
            {"t": 71000, "e": "death", "g": ARKOS, "killer": FANATIC},
            {"t": 72000, "e": "death", "g": MEND, "killer": ADHERENT},
            snap(105000, [(FANATIC, -598.0, 2200.0, 50.0, BULWARK), (ADHERENT, -598.0, 2269.0, 100.0, 0)]),
            {"t": 110000, "e": "end", "out": "kill"}]
        self.assertEqual(ldw.phase_two_work(load(records), 50000), {
            "ms": 60000, "drops": {"feign death": 1}, "taunts": {"death grip": 1}, "salvations": 1, "second": [5000],
            "fanatic_dead": 1, "add_dead": 2, "cleaved": 1, "at_spawns": [1], "ranged_yards": 25.0})
        text = printed(ldw.show_backouts, load(records))
        self.assertIn("ranged a median 25 yd from her at it", text)
        self.assertIn("drops: feign death 1; 1 Salvation(s) [over 8 deaths in the kills, or over 8%]", text)
        self.assertIn("second fanatic on a tank after 5.0 s; second taunts: death grip 1", text)
        self.assertIn("phase 2 60 s; 1 cleave hit(s) on melee; 1 add(s) left at its spawns; 2 non-tank", text)

    def test_a_pull_that_never_broke_leaves_phase_two_out(self):
        report = ldw.change_checks(load(barrier_pull(False)))
        self.assertEqual((report["broke"], report["wave_age"], report["stopped"]), (None, None, (0, 0)))
        self.assertIn("never broke [", printed(ldw.show_backouts, load(barrier_pull(False))))


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_boss(self):
        for trace in (Trace(FULL), load(pull(boss="lord-marrowgar"))):
            text = printed(lambda t: [ldw.show_banner(t)] + [section(t) for _, _, section in ldw.SECTIONS], trace)
            self.assertIn("not a Lady Deathwhisper pull", text)
            self.assertNotIn("Cyclone", text)
            self.assertNotIn("bot(s)", text)


if __name__ == "__main__":
    unittest.main()

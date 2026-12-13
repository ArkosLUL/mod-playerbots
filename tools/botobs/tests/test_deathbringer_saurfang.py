"""Tests for the Deathbringer Saurfang reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic 10N pull pins the phase steps, the stands, the pick totals, a swapped and yielded rune and
an unswapped one, a shared Blood Nova, the kill and control duties, a healed and an unhealed Mark, the tank
windows with a call to a human tank and a marked bot's button, a Hand of Protection duty and the cheat
filter. The same pull with classes, snapshots of him and one beast wave, and the guide's duties on top
pins every `--guide` line and the opening, kite, sight, beast-hit and taunt sections, and the shared v14
fixture shows every section reads empty on a trace that is not his.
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

from bosses import deathbringer_saurfang as dbs  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL = BOTOBS / "fixtures" / "full-v14.ndjson"

BULWARK = 6501  # main tank, tank spot 1
AEGIS = 6502    # off tank, tank spot 2, swaps
ARROW = 6503    # hunter, slot 7
FEL = 6504      # ranged, slot 6, then the stack; marked and dies
MEND = 6505     # healer, slot 1
SHIV = 6506     # melee
BEAST_A = (1 << 32) | 9001
BEAST_B = (1 << 32) | 9002


def note(when: int, guid: int, key: str, value) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": str(value)}


def aura(when: int, target: int, spell: int) -> dict:
    return {"t": when, "e": "aura", "d": target, "s": 1 << 32, "sp": spell, "r": 0}


def nova(when: int, target: int) -> dict:
    return {"t": when, "e": "dmg", "s": 1 << 32, "d": target, "sp": 72380, "a": 8000}


def pull(boss: str = "deathbringer-saurfang") -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1789900000000, "map": 631, "inst": 3, "diff": 0, "boss": boss,
         "cfg": {"cheats": "food,taxi,raid", "iccbuffs": 0},
         "roster": [{"g": guid, "n": name, "r": role, "c": "x", "h": 0}
                    for guid, name, role in ((BULWARK, "Bulwark", "tank"), (AEGIS, "Aegis", "tank"),
                                             (ARROW, "Arrow", "ranged"), (FEL, "Fel", "ranged"),
                                             (MEND, "Mend", "heal"), (SHIV, "Shiv", "melee"))]},
        {"t": 0, "e": "pull", "boss": boss, "src": "bossstate"},
        {"t": 30000, "e": "unit", "g": BEAST_A, "en": 38508, "n": "Blood Beast A", "b": 0},
        {"t": 30000, "e": "unit", "g": BEAST_B, "en": 38508, "n": "Blood Beast B", "b": 0},
        note(50, BULWARK, dbs.PHASE, 1),
        note(100, ARROW, dbs.SLOT, 7),
        note(100, FEL, dbs.SLOT, 6),
        note(100, MEND, dbs.SLOT, 1),
        note(100, BULWARK, dbs.SLOT, 13),
        note(100, AEGIS, dbs.SLOT, 14),
        note(60000, FEL, dbs.SLOT, 12),
        note(200, ARROW, dbs.TARGET, "boss"),
        note(30500, ARROW, dbs.TARGET, "kill"),
        note(38000, ARROW, dbs.TARGET, "boss"),
        note(200, SHIV, dbs.TARGET, "boss"),
        note(33000, SHIV, dbs.TARGET, "reach"),
        note(36000, SHIV, dbs.TARGET, "boss"),
        nova(17000, ARROW),
        aura(20000, BULWARK, dbs.SPELL_RUNE_OF_BLOOD),
        note(20050, AEGIS, dbs.SWAP, 1),
        {"t": 20100, "e": "act", "g": AEGIS, "a": dbs.SWAP_ACTION, "rel": 67.0, "vd": "OK"},
        note(20400, AEGIS, dbs.SWAP, 0),
        note(20600, BULWARK, dbs.YIELD, 1),
        note(40000, BULWARK, dbs.YIELD, 0),
        note(30200, ARROW, dbs.KILL, BEAST_A),
        note(30200, FEL, dbs.KILL, BEAST_A),
        note(36000, ARROW, dbs.KILL, 0),
        note(30300, MEND, dbs.CONTROL, BEAST_B),
        note(31500, MEND, dbs.CONTROL, 0),
        nova(37000, FEL),
        nova(37002, MEND),
        aura(42000, AEGIS, dbs.SPELL_RUNE_OF_BLOOD),
        aura(50000, FEL, dbs.SPELL_MARK_OF_THE_FALLEN_CHAMPION),
        note(50100, FEL, dbs.MARKHEAL, MEND),
        {"t": 70000, "e": "death", "g": FEL, "killer": 1 << 32},
        aura(80000, ARROW, dbs.SPELL_MARK_OF_THE_FALLEN_CHAMPION),
        {"e": "spell", "sp": 871, "n": "Shield Wall"},
        {"e": "spell", "sp": 12975, "n": "Last Stand"},
        {"e": "spell", "sp": 10278, "n": "Hand of Protection"},
        note(50200, MEND, dbs.PROTECT, FEL),
        {"t": 50300, "e": "cast", "s": MEND, "sp": 10278},
        note(53000, MEND, dbs.PROTECT, 0),
        note(55000, FEL, dbs.PERSONAL, "Barkskin"),
        note(56000, FEL, dbs.PERSONAL, "none"),
        note(90000, BULWARK, dbs.DEFENSIVE, "last stand"),
        {"t": 90100, "e": "cast", "s": BULWARK, "sp": 12975},
        note(91000, BULWARK, dbs.DEFENSIVE, "covered"),
        note(93000, BULWARK, dbs.DEFENSIVE, "idle"),
        note(95000, ARROW, dbs.HUMAN_CALL, "Shield Wall"),
        note(100000, BULWARK, dbs.PHASE, 2),
        note(105000, AEGIS, dbs.DEFENSIVE, "shield wall"),
        {"t": 105050, "e": "cast", "s": AEGIS, "sp": 871},
        note(106000, AEGIS, dbs.DEFENSIVE, "idle"),
        {"t": 40000, "e": "cheat", "g": BULWARK, "k": "ldw.nothreat", "n": 1},
        {"t": 120000, "e": "end", "out": "kill"},
    ]


BOSS = (1 << 32) | 9000
CLASSES = {BULWARK: 1, AEGIS: 6, ARROW: 3, FEL: 9, MEND: 2, SHIV: 7}


def unit_row(guid: int, hp: int, power: int = 0) -> list:
    return [guid, -496.0, 2211.0, 541.0, 0.0, hp, 0, 0, 0, 0, 0, 0, 3, power]


def snap(when: int, power: int, beasts: dict[int, int]) -> dict:
    return {"t": when, "e": "snap",
            "u": [unit_row(BOSS, 90, power)] + [unit_row(guid, hp) for guid, hp in beasts.items()]}


def guide_pull() -> list[dict]:
    records = pull()
    for member in records[0]["roster"]:
        member["c"] = CLASSES[member["g"]]
    return records[:-1] + [
        {"t": 0, "e": "unit", "g": BOSS, "en": dbs.NPC_SAURFANG, "n": "Deathbringer Saurfang", "b": 1},
        {"e": "spell", "sp": 47847, "n": "Shadowfury"},
        {"e": "spell", "sp": 10308, "n": "Hammer of Justice"},
        {"e": "spell", "sp": 32182, "n": "Heroism"},
        {"e": "spell", "sp": 64205, "n": "Divine Sacrifice"},
        note(100, MEND, dbs.RIGHTEOUS_FURY, 1),
        snap(30000, 10, {BEAST_A: 100, BEAST_B: 100}),
        snap(31000, 12, {BEAST_A: 100, BEAST_B: 100}),
        note(30400, BEAST_B, dbs.MELEE_BEAST, 1),
        note(30500, FEL, dbs.SHADOWFURY, BOSS),
        {"t": 30600, "e": "cast", "s": MEND, "sp": 10308, "tgt": BEAST_B},
        note(31000, SHIV, dbs.TARGET, "meleebeast"),
        {"t": 31500, "e": "cast", "s": FEL, "sp": 47847},
        note(31600, FEL, dbs.SHADOWFURY, 0),
        {"t": 33000, "e": "dmg", "s": BEAST_A, "d": ARROW, "sp": 0, "a": 5000},
        {"t": 34000, "e": "dmg", "s": BEAST_B, "d": AEGIS, "sp": 0, "a": 5000},
        snap(36000, 20, {BEAST_A: 5, BEAST_B: 60}),
        snap(37000, 22, {BEAST_B: 40}),
        note(38000, BEAST_B, dbs.MELEE_BEAST, 0),
        snap(41000, 30, {BEAST_B: 3}),
        snap(42000, 31, {}),
        snap(50000, 72, {}),
        {"t": 50150, "e": "aura", "d": FEL, "s": MEND, "sp": dbs.SPELL_BEACON_OF_LIGHT, "r": 0},
        snap(100000, 55, {}),
        {"t": 100500, "e": "cast", "s": SHIV, "sp": 32182},
        note(101000, MEND, dbs.COVER, 2),
        {"t": 101200, "e": "cast", "s": MEND, "sp": 64205},
        note(101300, MEND, dbs.COVER, 0),
        snap(104000, 60, {}),
        snap(110000, 65, {}),
        *opening_and_kite(),
        records[-1],
    ]


def opening_and_kite() -> list[dict]:
    """Fel walking at the pull, Aegis's Army 9.6 s before it, Fel's circle down, his Blood Nova landing at 17 s
    and Arrow's Frost Trap after it, Fel kiting with a Circle teleport and Nitro Boosts unhit, Shiv on Blood
    Beast A with Tricks of the Trade on Aegis and a Kidney Shot."""
    return [
        {"e": "spell", "sp": 13809, "n": "Frost Trap"},
        {"e": "spell", "sp": 48020, "n": "Demonic Circle: Teleport"},
        {"e": "spell", "sp": 8643, "n": "Kidney Shot"},
        {"e": "spell", "sp": 57934, "n": "Tricks of the Trade"},
        *(note(10, guid, dbs.OPENING, "walking" if guid == FEL else "parked")
          for guid in (BULWARK, AEGIS, ARROW, FEL, MEND, SHIV)),
        note(10, AEGIS, dbs.ARMY, "9.6"),
        note(10, FEL, dbs.CIRCLE, 1),
        {"t": 16000, "e": "cast", "s": BOSS, "sp": 73058, "ct": 1000},
        note(17500, ARROW, dbs.TRAP, 1),
        {"t": 19000, "e": "cast", "s": ARROW, "sp": 13809},
        note(19100, ARROW, dbs.TRAP, 0),
        note(30200, SHIV, dbs.STUN, BEAST_A),
        {"t": 30300, "e": "cast", "s": SHIV, "sp": 57934, "tgt": AEGIS},
        note(31000, FEL, dbs.KITE, 3),
        {"t": 31100, "e": "aura", "d": FEL, "s": FEL, "sp": dbs.SPELL_NITRO_BOOSTS, "r": 0},
        {"t": 31800, "e": "cast", "s": SHIV, "sp": 8643, "tgt": BEAST_A},
        {"t": 32000, "e": "cast", "s": FEL, "sp": 48020},
        note(33500, FEL, dbs.KITE, 4),
        note(35000, FEL, dbs.KITE, 0),
        note(36000, SHIV, dbs.STUN, 0),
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

    def test_phase_steps(self):
        self.assertEqual(printed(dbs.show_phases, self.trace), (
            "PHASES\n"
            "     0:00.050   1:39.950  1\n"
            "     1:40.000   0:20.000  2\n"))

    def test_stands_keep_order_and_moves(self):
        self.assertEqual(dbs.stands(self.trace), {ARROW: [7], FEL: [6, 12], MEND: [1], BULWARK: [13], AEGIS: [14]})
        text = printed(dbs.show_slots, self.trace)
        self.assertIn("  slot 6   Fel  then stack\n", text)
        self.assertIn("  tank 2   Aegis\n", text)

    def test_target_totals(self):
        rows = dbs.target_time(self.trace)
        self.assertEqual(rows["kill"], (1, 7500))
        self.assertEqual(rows["reach"], (1, 3000))

    def test_swap_and_missed_swap(self):
        self.assertEqual(dbs.swaps(self.trace),
                         [(20000, BULWARK, AEGIS, 20100, 20600), (42000, AEGIS, None, None, None)])
        text = printed(dbs.show_swaps, self.trace)
        self.assertIn("Bulwark  Aegis taunted 0.1 s after, yielded 0.6 s after", text)
        self.assertIn("Aegis  nobody elected, never yielded", text)

    def test_a_shared_nova(self):
        self.assertEqual(dbs.novas(self.trace), [(17000, [ARROW]), (37000, [FEL, MEND])])
        self.assertIn("2 nova(s), 1 hit more than one player", printed(dbs.show_novas, self.trace))

    def test_kill_and_control_duties(self):
        self.assertEqual(dbs.duty_by_target(self.trace, dbs.KILL), {BEAST_A: (30200, {ARROW, FEL})})
        self.assertIn("Blood Beast A  2 on it: Arrow, Fel", printed(dbs.show_kills, self.trace))
        self.assertIn("0:30.300  Mend on Blood Beast B  held 0:01.200", printed(dbs.show_control, self.trace))

    def test_marks(self):
        self.assertEqual(dbs.marks(self.trace), [(50000, FEL, [MEND], 70000), (80000, ARROW, [], None)])
        text = printed(dbs.show_marks, self.trace)
        self.assertIn("Fel  Mend  died 1:10.000", text)
        self.assertIn("Arrow  no healer  alive", text)

    def test_tank_windows_run_from_the_first_offer_to_idle(self):
        self.assertEqual(dbs.tank_windows(self.trace), [
            (90000, 93000, BULWARK, ["last stand", "covered"]),
            (105000, 106000, AEGIS, ["shield wall"]),
        ])

    def test_defensives_section(self):
        self.assertEqual(printed(dbs.show_defensives, self.trace), (
            "TANK DEFENSIVES\n"
            "  1:30.000  Bulwark     0:03.000  peak or low offered last stand, covered; cast Last Stand +0.1s\n"
            "  1:45.000  Aegis       0:01.000  frenzy      offered shield wall; cast Shield Wall +0.1s\n"
            "  calls to a human tank  Shield Wall 1:35.000\n"
            "  marked bots' own buttons  Barkskin Fel 0:55.000\n"))

    def test_protect_duty_and_its_cast(self):
        self.assertEqual(dbs.protect_duties(self.trace), [(50200, 53000, MEND, FEL, 50300)])
        self.assertIn("0:50.200  Mend on Fel  held 0:02.800  cast +0.1s", printed(dbs.show_protect, self.trace))

    def test_cheats_filter_other_encounters(self):
        self.assertIn("no dbs.* or icc.* cheat fired", printed(dbs.show_cheats, self.trace))


class GuidePull(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(guide_pull())

    def test_waves_lives_and_power_come_from_snapshots(self):
        self.assertEqual(dbs.beast_life(self.trace), {BEAST_A: (30000, 36000), BEAST_B: (30000, 41000)})
        self.assertEqual(dbs.waves(self.trace), [(30000, [BEAST_A, BEAST_B])])
        power = dbs.blood_power(self.trace)
        self.assertEqual(dbs.power_at(power, 49500), 72)
        self.assertEqual(dbs.power_at(power, 48000), 31)

    def test_guide_section(self):
        self.assertEqual(printed(dbs.show_guide, self.trace), (
            "GUIDE\n"
            "  each guide tactic: pass or FAIL against its rule [in brackets], then what the pull measured\n\n"
            "    Blood Nova spread          FAIL  [under 10% of novas shared] 1/2 shared\n"
            "    every slot in sight        FAIL  [5 casts a minute at others from each slot held 20 s] "
            "0/3 slots, blind: slot 1, slot 6, slot 7\n"
            "    rune swap at once          FAIL  [90% off the rune tank within 2 s] 1/2 runes\n"
            "    paladin bait at the back   FAIL  [each bot healer paladin on slot 6 or 7, fury on at every wave] "
            "Mend slot 1 fury on at 1/1 waves\n"
            "    Shadowfury each wave       pass  [one within 5 s of every wave] 1/1 waves\n"
            "    a back beast to the melee  pass  [one picked each wave, melee on it] "
            "1/1 waves, 1 melee bot(s) on it for 0:02.000 in all\n"
            "    melee wait for held beasts n/a   [under one melee cast a wave at a beast not yet stunned or on a "
            "tank] dbs.held never written\n"
            "    nobody hit by a beast      FAIL  [under one hit on a non-tank a wave] "
            "1 on non-tanks, 1 on tanks, 1 wave(s)\n"
            "    beasts die at once         FAIL  [90% within 10 s] 1/2 dead in time, slowest 0:11\n"
            "    stuns and slows on beasts  pass  [75% of dbs.cc duties held 0.5 s cast] 1/1 cast\n"
            "    Hand of Protection         pass  [75% cast, all at 70+ or Frenzy, on cloth] "
            "1/1 cast, 1 timed, 1 on cloth\n"
            "    Mark healing plan          FAIL  [1 and 3 share a healer, 2 another; beacon on 1] "
            "1 Mend, 2 nobody; beacon on 1\n"
            "    lust in Frenzy             pass  [after Frenzy with no beast up] "
            "Heroism 1:40.500, Frenzy 1:40.000, 0 beast(s) up\n"
            "    raid covers                pass  [75% of dbs.cover duties cast, one in Frenzy] "
            "1/1 cast (Divine Sacrifice 1), 1 in Frenzy\n"
            "    covers over 50 in Frenzy   FAIL  [50% of those snapshots] 33% of 3 snapshot(s)\n"
            "    opening spots              FAIL  [every stand holder parked at the pull] 5/6 parked, walking: Fel\n"
            "    first swing on a tank      n/a   [his first melee swing lands on a tank] no swing of his logged\n"
            "    Army before the pull       pass  [every bot death knight 8-12 s before] Aegis 9.6 s\n"
            "    Demonic Circle down        pass  [every bot warlock on a slot has its circle down at the pull] "
            "1/1 down\n"
            "    Frost Trap each wave       pass  [a bot hunter's standing at every wave, laid within 16 s after a "
            "Blood Nova] 1/1 waves\n"
            "    kite a chasing beast       pass  [at most 25% of kites hit] 0/1 hit; Blink 0, Circle 1, Nitro 1\n"
            "    Nitro only on kites        pass  [every Nitro Boosts inside a kite] 1/1 on kites\n"
            "    Typhoon on chasing beasts  n/a   [75% of dbs.typhoon duties cast] dbs.typhoon never written\n"
            "    rogue stun each wave       pass  [a rogue on a beast of every wave] 1/1 waves, 1 Kidney Shot(s)\n"
            "    Tricks each wave           pass  [the stun rogue's on a tank not holding him within 5 s of every "
            "wave] 1/1 waves\n"))

    def test_opening_section(self):
        self.assertEqual(printed(dbs.show_opening, self.trace), (
            "OPENING\n"
            "  parked    5  Aegis, Arrow, Bulwark, Mend, Shiv\n"
            "  walking   1  Fel\n"
            "  Army of the Dead  Aegis  9.6 s before the pull\n"
            "  Demonic Circle    Fel  down\n"))

    def test_kites_merge_repicks_and_list_their_tools(self):
        self.assertEqual(dbs.kites(self.trace), [(31000, 35000, FEL)])
        self.assertEqual(printed(dbs.show_kites, self.trace),
                         "KITES\n  0:31.000  Fel         0:04.000  0 hit(s)  Nitro, Circle  from slot 6\n")

    def test_a_kite_start_reads_the_beast_the_cast_and_the_first_move(self):
        def fel_row(moving: int, casting: int) -> list:
            return [FEL, -525.19, 2221.26, 539.29, 0.0, 100, 100, 0, moving, 0, casting, 0, 0, 100]

        beast = [BEAST_A, -514.19, 2221.26, 539.29, 0.0, 100, 0, FEL, 1, 5, 0, 0, 3, 0]
        records = guide_pull()
        records = records[:-1] + [
            {"e": "spell", "sp": 47809, "n": "Shadow Bolt"},
            {"t": 31200, "e": "snap", "u": [fel_row(0, 47809), beast]},
            {"t": 31700, "e": "snap", "u": [fel_row(1, 0), beast]},
            records[-1]]
        self.assertEqual(printed(dbs.show_kites, load(records)),
                         "KITES\n  0:31.000  Fel         0:04.000  0 hit(s)  Nitro, Circle  "
                         "from slot 6, beast 11.0 yd, casting Shadow Bolt, moved 0.7 s\n")

    def test_an_auto_shot_is_no_cast_at_a_kite_start(self):
        row = [FEL, -525.19, 2221.26, 539.29, 0.0, 100, 100, 0, 0, 0, 75, 0, 0, 100]
        records = guide_pull()
        records = records[:-1] + [
            {"e": "spell", "sp": 75, "n": "Auto Shot"},
            {"t": 31200, "e": "snap", "u": [row]},
            records[-1]]
        self.assertEqual(printed(dbs.show_kites, load(records)),
                         "KITES\n  0:31.000  Fel         0:04.000  0 hit(s)  Nitro, Circle  "
                         "from slot 6, never moved\n")

    def test_a_hit_kite_fails(self):
        records = guide_pull()
        records = records[:-1] + [{"t": 34500, "e": "dmg", "s": BEAST_B, "d": FEL, "sp": 0, "a": 4000}, records[-1]]
        self.assertEqual(dbs.guide_kites(load(records)), ("FAIL", "1/1 hit; Blink 0, Circle 1, Nitro 1"))

    def test_nitro_off_a_kite_fails(self):
        records = guide_pull()
        records = records[:-1] + [
            {"t": 60000, "e": "aura", "d": ARROW, "s": ARROW, "sp": dbs.SPELL_NITRO_BOOSTS, "r": 0}, records[-1]]
        self.assertEqual(dbs.guide_nitro(load(records)), ("FAIL", "1/2 on kites"))

    def test_army_outside_its_window_or_missing_fails(self):
        for lead, measured in (("none", "Aegis none"), ("4.2", "Aegis 4.2 s")):
            records = [note(10, AEGIS, dbs.ARMY, lead) if rec.get("k") == dbs.ARMY else rec for rec in guide_pull()]
            self.assertEqual(dbs.guide_army(load(records)), ("FAIL", measured))

    def test_a_late_frost_trap_misses_its_wave(self):
        records = [dict(rec, t=31000) if rec.get("e") == "cast" and rec.get("sp") == 13809 else rec
                   for rec in guide_pull()]
        self.assertEqual(dbs.guide_frost_trap(load(records)), ("FAIL", "0/1 waves"))

    def test_a_frost_trap_long_after_the_nova_misses_its_wave(self):
        records = [dict(rec, t=10000) if rec.get("e") == "cast" and rec.get("sp") == 73058 else
                   dict(rec, t=29000) if rec.get("e") == "cast" and rec.get("sp") == 13809 else rec
                   for rec in guide_pull()]
        self.assertEqual(dbs.nova_landings(load(records)), [11000])
        self.assertEqual(dbs.guide_frost_trap(load(records)), ("FAIL", "0/1 waves"))

    def test_tricks_on_the_tank_holding_him_or_late_fails(self):
        def judged(tank: int, when: int) -> tuple[str, str]:
            records = [dict(rec, tgt=tank, t=when) if rec.get("e") == "cast" and rec.get("sp") == 57934 else rec
                       for rec in guide_pull()]
            held = snap(30250, 10, {})
            held["u"][0][7] = BULWARK
            return dbs.guide_tricks(load(records[:-1] + [held, records[-1]]))

        self.assertEqual(judged(AEGIS, 30300), ("pass", "1/1 waves"))
        self.assertEqual(judged(BULWARK, 30300), ("FAIL", "0/1 waves"))
        self.assertEqual(judged(AEGIS, 36000), ("FAIL", "0/1 waves"))

    def test_typhoon_duty_counts_an_untargeted_cast(self):
        records = guide_pull()
        records = records[:-1] + [
            {"e": "spell", "sp": 61384, "n": "Typhoon"},
            note(31000, MEND, dbs.TYPHOON, BEAST_B),
            {"t": 31400, "e": "cast", "s": MEND, "sp": 61384},
            note(31500, MEND, dbs.TYPHOON, 0),
            note(40000, MEND, dbs.TYPHOON, BEAST_B),
            note(44000, MEND, dbs.TYPHOON, 0),
            records[-1],
        ]
        self.assertEqual(dbs.guide_typhoon(load(records)), ("FAIL", "1/2 cast"))

    def test_bait_passes_on_a_back_slot(self):
        records = [note(100, MEND, dbs.SLOT, 7) if rec.get("k") == dbs.SLOT and rec.get("g") == MEND else rec
                   for rec in guide_pull()]
        self.assertEqual(dbs.guide_bait(load(records)), ("pass", "Mend slot 7 fury on at 1/1 waves"))

    def test_bait_fails_with_fury_off_at_a_wave(self):
        records = guide_pull() + [note(29000, MEND, dbs.RIGHTEOUS_FURY, 0), note(31000, MEND, dbs.RIGHTEOUS_FURY, 1)]
        self.assertEqual(dbs.guide_bait(load(records)), ("FAIL", "Mend slot 1 fury on at 0/1 waves"))

    def test_bait_skips_a_human_paladin(self):
        records = guide_pull()
        for member in records[0]["roster"]:
            member["h"] = int(member["g"] == MEND)
        self.assertEqual(dbs.guide_bait(load(records)), ("n/a", "no bot healer paladin"))

    def test_control_needs_a_duty_spell_on_the_beast_or_a_typhoon(self):
        def control_cast(*extra: dict) -> list:
            records = [rec for rec in guide_pull() if not (rec.get("e") == "cast" and rec.get("sp") == 10308)]
            return records[:-1] + [{"e": "spell", "sp": 48819, "n": "Consecration"},
                                   {"e": "spell", "sp": 61384, "n": "Typhoon"}, *extra, records[-1]]

        stray = control_cast({"t": 30600, "e": "cast", "s": MEND, "sp": 48819},
                             {"t": 30700, "e": "cast", "s": MEND, "sp": 10308, "tgt": BEAST_A})
        self.assertEqual(dbs.guide_control(load(stray)), ("FAIL", "0/1 cast"))
        typhoon = control_cast({"t": 30600, "e": "cast", "s": MEND, "sp": 61384})
        self.assertEqual(dbs.guide_control(load(typhoon)), ("pass", "1/1 cast"))

    def test_a_beast_younger_than_its_window_at_the_end_is_not_judged(self):
        young = (1 << 32) | 9003
        records = guide_pull()
        records = records[:-1] + [
            {"t": 115000, "e": "unit", "g": young, "en": 38508, "n": "Blood Beast C", "b": 0},
            snap(115000, 65, {young: 90}),
            snap(119500, 65, {young: 80}),
            records[-1],
        ]
        self.assertEqual(dbs.guide_beast_deaths(load(records)), ("FAIL", "1/2 dead in time, slowest 0:11"))

    def test_mark_plan_holds_for_three_marks(self):
        records = guide_pull() + [
            note(80100, ARROW, dbs.MARKHEAL, AEGIS),
            aura(90000, SHIV, dbs.SPELL_MARK_OF_THE_FALLEN_CHAMPION),
            note(90100, SHIV, dbs.MARKHEAL, MEND),
        ]
        self.assertEqual(dbs.guide_mark_plan(load(records)), ("pass", "1 Mend, 2 Aegis, 3 Mend; beacon on 1"))

    def test_a_mark_on_the_top_healer_goes_to_another(self):
        records = guide_pull() + [
            note(80100, ARROW, dbs.MARKHEAL, AEGIS),
            aura(90000, MEND, dbs.SPELL_MARK_OF_THE_FALLEN_CHAMPION),
            note(90100, MEND, dbs.MARKHEAL, AEGIS),
        ]
        self.assertEqual(dbs.guide_mark_plan(load(records)),
                         ("pass", "1 Mend, 2 Aegis, 3 Aegis (own); beacon on 1"))
        records[-1] = note(90100, MEND, dbs.MARKHEAL, MEND)
        self.assertEqual(dbs.guide_mark_plan(load(records)),
                         ("FAIL", "1 Mend, 2 Aegis, 3 Mend (own); beacon on 1"))

    def test_a_mark_out_of_the_top_healers_reach_goes_to_another(self):
        def third_mark(shiv_x: float) -> tuple[str, str]:
            spots = {"t": 89900, "e": "snap", "u": [[MEND, -525.19, 2201.40, 539.3, 0.0, 100, 100],
                                                    [SHIV, shiv_x, 2211.33, 541.1, 0.0, 100, 100]]}
            return dbs.guide_mark_plan(load(guide_pull() + [
                note(80100, ARROW, dbs.MARKHEAL, AEGIS),
                spots,
                aura(90000, SHIV, dbs.SPELL_MARK_OF_THE_FALLEN_CHAMPION),
                note(90100, SHIV, dbs.MARKHEAL, AEGIS),
            ]))

        self.assertEqual(third_mark(-478.85), ("pass", "1 Mend, 2 Aegis, 3 Aegis (out of reach); beacon on 1"))
        self.assertEqual(third_mark(-500.0), ("FAIL", "1 Mend, 2 Aegis, 3 Aegis; beacon on 1"))

    def test_a_top_healer_marked_first_owes_no_beacon(self):
        records = []
        for rec in guide_pull():
            if rec.get("e") == "aura" and rec.get("sp") == dbs.SPELL_MARK_OF_THE_FALLEN_CHAMPION and rec["d"] == FEL:
                rec = aura(50000, MEND, dbs.SPELL_MARK_OF_THE_FALLEN_CHAMPION)
            elif rec.get("k") == dbs.MARKHEAL:
                rec = note(50100, MEND, dbs.MARKHEAL, AEGIS)
            records.append(rec)
        records.append(note(80100, ARROW, dbs.MARKHEAL, AEGIS))
        self.assertEqual(dbs.guide_mark_plan(load(records)), ("pass", "1 Aegis (own), 2 Aegis; Mend carries none"))

    def test_a_hand_at_the_peak_counts_though_a_mark_resets_him_after(self):
        self.assertEqual(dbs.guide_protect(load(guide_pull() + [snap(50800, 0, {})])),
                         ("pass", "1/1 cast, 1 timed, 1 on cloth"))

    def test_covers_leave_out_the_last_3_s(self):
        records = guide_pull()
        trace = load(records[:-1] + [note(118500, AEGIS, dbs.COVER, 1), note(119000, AEGIS, dbs.COVER, 0),
                                     snap(118000, 80, {}), records[-1]])
        self.assertEqual(dbs.guide_covers(trace), ("pass", "1/1 cast (Divine Sacrifice 1), 1 in Frenzy"))
        self.assertEqual(dbs.guide_cover_uptime(trace), ("FAIL", "33% of 3 snapshot(s)"))

    def test_his_first_swing_names_its_victim(self):
        records = guide_pull()
        tank = load(records[:-1] + [{"t": 1100, "e": "dmg", "s": BOSS, "d": BULWARK, "sp": 0, "a": 0},
                                    records[-1]])
        self.assertEqual(dbs.guide_first_swing(tank), ("pass", "Bulwark (tank) 0:01.100"))
        melee = load(records[:-1] + [{"t": 1100, "e": "dmg", "s": BOSS, "d": BULWARK, "sp": 0, "a": 0},
                                     {"t": 110, "e": "dmg", "s": BOSS, "d": SHIV, "sp": 0, "a": 20000},
                                     records[-1]])
        self.assertEqual(dbs.guide_first_swing(melee), ("FAIL", "Shiv (melee) 0:00.110"))
        self.assertIn("  his first swing   Shiv (melee)  0:00.110\n", printed(dbs.show_opening, melee))

    def test_melee_wait_for_a_held_beast_but_the_stun_rogue(self):
        def judged(held: int, *extra: dict) -> tuple[str, str]:
            records = guide_pull()
            return dbs.guide_melee_hold(load(records[:-1] + [
                note(held, BEAST_B, dbs.HELD, 1),
                {"t": 31200, "e": "cast", "s": SHIV, "sp": 1752, "tgt": BEAST_B},
                {"t": 31250, "e": "cast", "s": SHIV, "sp": 8680, "tgt": BEAST_B, "tr": 1},
                {"t": 31300, "e": "cast", "s": SHIV, "sp": 1752, "tgt": BEAST_A},
                *extra,
                records[-1]]))

        self.assertEqual(judged(32000), ("FAIL", "1 melee cast(s) at a beast before it was held, 1 wave(s)"))
        self.assertEqual(judged(31000), ("pass", "0 melee cast(s) at a beast before it was held, 1 wave(s)"))
        self.assertEqual(judged(32000, note(31100, SHIV, dbs.CONTROL, BEAST_B)),
                         ("pass", "0 melee cast(s) at a beast before it was held, 1 wave(s)"))

    def test_a_wave_in_the_last_5_s_is_not_judged(self):
        late = (1 << 32) | 9004
        records = guide_pull()
        trace = load(records[:-1] + [
            {"t": 117000, "e": "unit", "g": late, "en": 38508, "n": "Blood Beast D", "b": 0},
            snap(117000, 65, {late: 100}),
            snap(119000, 65, {late: 90}),
            records[-1]])
        self.assertEqual(len(dbs.waves(trace)), 2)
        self.assertEqual(dbs.guide_shadowfury(trace), ("pass", "1/1 waves"))
        self.assertEqual(dbs.guide_stun(trace), ("pass", "1/1 waves, 1 Kidney Shot(s)"))

    def test_bait_skips_waves_after_the_paladin_died(self):
        late = (1 << 32) | 9004
        records = [note(100, MEND, dbs.SLOT, 7) if rec.get("k") == dbs.SLOT and rec.get("g") == MEND else rec
                   for rec in guide_pull()]
        records = records[:-1] + [
            {"t": 60000, "e": "death", "g": MEND, "killer": 1 << 32},
            note(60000, MEND, dbs.RIGHTEOUS_FURY, 0),
            {"t": 70000, "e": "unit", "g": late, "en": 38508, "n": "Blood Beast D", "b": 0},
            snap(70000, 40, {late: 100}),
            snap(71000, 40, {late: 90}),
            records[-1]]
        self.assertEqual(dbs.guide_bait(load(records)), ("pass", "Mend slot 7 fury on at 1/1 waves"))

    def test_taunts_list_casts_and_scented_beasts(self):
        records = guide_pull()
        aimed = snap(40200, 30, {BEAST_B: 4})
        aimed["u"][1][7] = ARROW
        taken = snap(40600, 30, {BEAST_B: 4})
        taken["u"][1][7] = AEGIS
        records = records[:-1] + [
            {"e": "spell", "sp": 355, "n": "Taunt"},
            {"e": "spell", "sp": 31789, "n": "Righteous Defense"},
            {"t": 33500, "e": "cast", "s": BULWARK, "sp": 355, "tgt": BEAST_A},
            {"t": 33500, "e": "cast", "s": BULWARK, "sp": 355, "tgt": BEAST_A, "tr": 1},
            {"t": 40500, "e": "cast", "s": AEGIS, "sp": 31789, "tgt": ARROW},
            aimed,
            taken,
            records[-1]]
        self.assertIn("  Scent of Blood: heroic only\n", printed(dbs.show_taunts, load(records)))
        records[0] = dict(records[0], diff=3)
        self.assertEqual(printed(dbs.show_taunts, load(records)), (
            "BEAST TAUNTS\n"
            "  tank taunts at beasts: Aegis Righteous Defense 1; Bulwark Taunt 1\n"
            "  Scent of Blood: 1 beast(s) loose on a player, 1 taken by a tank, 0 never\n"
            "    0:40.000  Blood Beast B  taken 0:40.600\n"))

    def test_a_beast_up_holds_the_lust(self):
        records = guide_pull() + [snap(100400, 55, {BEAST_A: 80}), snap(100600, 55, {BEAST_A: 70})]
        verdict, measured = dbs.guide_lust(load(records))
        self.assertEqual((verdict, measured[-13:]), ("FAIL", "1 beast(s) up"))

    def test_a_swap_without_a_taunt_counts_once_he_is_on_another_tank(self):
        records = guide_pull()
        taken = snap(42500, 40, {})
        taken["u"][0][7] = BULWARK
        records = records[:-1] + [taken, records[-1]]
        self.assertEqual(dbs.guide_rune_swap(load(records)), ("pass", "2/2 runes"))

    def test_a_duty_released_at_once_is_not_judged(self):
        records = guide_pull()
        records = records[:-1] + [note(32000, ARROW, dbs.CONTROL, BEAST_A), note(32200, ARROW, dbs.CONTROL, 0),
                                  records[-1]]
        self.assertEqual(dbs.guide_control(load(records)), ("pass", "1/1 cast, 1 released sooner"))
        records = records[:-1] + [note(33000, ARROW, dbs.CONTROL, BEAST_A), note(34000, ARROW, dbs.CONTROL, 0),
                                  records[-1]]
        self.assertEqual(dbs.guide_control(load(records)), ("FAIL", "1/2 cast, 1 released sooner"))

    def test_circle_judges_warlocks_on_a_slot_only(self):
        records = guide_pull() + [note(10, SHIV, dbs.CIRCLE, 0)]
        self.assertEqual(dbs.guide_circle(load(records)), ("pass", "1/1 down, 1 off a slot"))
        stacked = [note(100, FEL, dbs.SLOT, 12) if rec.get("k") == dbs.SLOT and rec.get("g") == FEL else rec
                   for rec in guide_pull()]
        self.assertEqual(dbs.guide_circle(load(stacked)), ("n/a", "no bot warlock on a slot, 1 elsewhere"))

    def test_sight_counts_aimed_casts_and_heals_from_others(self):
        records = guide_pull()
        casts = [{"t": when, "e": "cast", "s": ARROW, "sp": 13809, "tgt": BOSS} for when in range(1000, 119000, 6000)]
        heals = [{"t": 40000, "e": "heal", "s": MEND, "d": FEL, "sp": 1, "a": 100},
                 {"t": 45000, "e": "heal", "s": FEL, "d": FEL, "sp": 1, "a": 100},
                 {"t": 65000, "e": "heal", "s": MEND, "d": FEL, "sp": 1, "a": 100}]
        trace = load(records[:-1] + casts + heals + [records[-1]])
        self.assertEqual(dbs.slot_sight(trace), [(1, 1, 0, 119900, [MEND]), (6, 0, 1, 59900, [FEL]),
                                                 (7, 20, 0, 119900, [ARROW])])
        self.assertEqual(dbs.guide_sight(trace), ("FAIL", "1/3 slots, blind: slot 1, slot 6"))
        self.assertIn("  slot 7    10.0 cast    0.0 healed  Arrow\n", printed(dbs.show_sight, trace))

    def test_beast_hits_split_by_stand_rule_and_spawn(self):
        records = guide_pull()
        records = records[:-1] + [{"t": 31200, "e": "dmg", "s": BEAST_B, "d": SHIV, "sp": 0, "a": 2000}, records[-1]]
        trace = load(records)
        self.assertEqual(dbs.beast_hits(trace), {("no stand", "meleebeast"): [1, 0], ("slot", "kill"): [0, 1]})
        self.assertEqual(printed(dbs.show_beast_hits, trace), (
            "BEAST HITS ON NON-TANKS\n"
            "  2 in 1 wave(s): 1 under 2.5 s into the wave, still at the spawn, 1 later\n"
            "  at the spawn: 1 before the wave's Shadowfury or with none, 0 after; "
            "Shadowfury 1.5 s into the wave (median)\n"
            "  at the spawn by spawn point: behind 0, beside 0, front 1\n"
            "  stood      rule        spawn later\n"
            "  no stand   meleebeast      1     0\n"
            "  slot       kill            0     1\n"))

    def test_spawn_hits_against_the_shadowfury_and_spawn_point(self):
        def row(guid: int, x: float, y: float) -> list:
            return [guid, x, y, 541.0, 0.0, 100, 0, 0, 0, 0, 0, 0, 3, 0]

        spawned = {"t": 30000, "e": "snap", "u": [unit_row(BOSS, 90, 10), row(BEAST_A, -496.0, 2218.0),
                                                  row(BEAST_B, -501.0, 2211.0)]}
        records = [spawned if rec.get("e") == "snap" and rec["t"] == 30000 else rec for rec in guide_pull()]
        records = records[:-1] + [{"t": 31200, "e": "dmg", "s": BEAST_B, "d": SHIV, "sp": 0, "a": 2000},
                                  {"t": 32000, "e": "dmg", "s": BEAST_A, "d": MEND, "sp": 0, "a": 2000},
                                  records[-1]]
        trace = load(records)
        self.assertEqual(dbs.spawn_points(trace), {BEAST_A: "beside", BEAST_B: "behind"})
        self.assertEqual(dbs.wave_shadowfury(trace), {30000: 31500})
        text = printed(dbs.show_beast_hits, trace)
        self.assertIn("  at the spawn: 1 before the wave's Shadowfury or with none, 1 after; "
                      "Shadowfury 1.5 s into the wave (median)\n", text)
        self.assertIn("  at the spawn by spawn point: behind 1, beside 1, front 0\n", text)

    def test_a_pull_without_the_new_duties_reads_na_or_fail(self):
        rows = {name: (verdict, measured) for name, _, verdict, measured in dbs.guide_rows(load(pull()))}
        self.assertEqual(rows["Shadowfury each wave"], ("n/a", "no Shadowfury duty or cast"))
        self.assertEqual(rows["a back beast to the melee"], ("n/a", "no wave of two or more beasts"))
        self.assertEqual(rows["paladin bait at the back"], ("n/a", "no bot healer paladin"))
        self.assertEqual(rows["lust in Frenzy"], ("FAIL", "none cast"))
        self.assertEqual(rows["raid covers"], ("n/a", "dbs.cover never written"))
        self.assertEqual(rows["stuns and slows on beasts"], ("FAIL", "0/1 cast"))
        self.assertEqual(rows["opening spots"], ("n/a", "dbs.opening never written"))
        self.assertEqual(rows["Army before the pull"], ("n/a", "dbs.army never written"))
        self.assertEqual(rows["Demonic Circle down"], ("n/a", "dbs.circle never written"))
        self.assertEqual(rows["Frost Trap each wave"], ("n/a", "no bot hunter"))
        self.assertEqual(rows["kite a chasing beast"], ("n/a", "dbs.kite never written"))
        self.assertEqual(rows["Nitro only on kites"], ("n/a", "no Nitro Boosts used"))
        self.assertEqual(rows["rogue stun each wave"], ("n/a", "dbs.stun never written"))
        self.assertEqual(rows["Tricks each wave"], ("n/a", "dbs.stun never written"))


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_boss(self):
        for trace in (Trace(FULL), load(pull(boss="icecrown-gunship-battle"))):
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                dbs.show_banner(trace)
                for _, _, section in dbs.SECTIONS:
                    section(trace)
            self.assertIn("not a Deathbringer Saurfang pull", out.getvalue())
            self.assertNotIn("Rune of Blood", out.getvalue().replace("RUNE OF BLOOD", ""))
            self.assertNotIn("nova(s)", out.getvalue())


if __name__ == "__main__":
    unittest.main()

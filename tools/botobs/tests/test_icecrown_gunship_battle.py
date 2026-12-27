"""Tests for the Gunship Battle reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic pull pins the freeze steps, the thaw stacks, the roster, the deck times, the boarding windows,
the cannon aims, the dodges, the captain-name alias, the captain's Cleave chains, the burst cooldowns and
the boarding party's burst saved for the first mage, a second one pins a freeze's landings and seats, the
yards on foot, the rocket jumps and what the home ranged do to the mage, and the shared v14 fixture shows every section reads
empty on a trace that is not the gunship.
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

from bosses import icecrown_gunship_battle as gsb  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL = BOTOBS / "fixtures" / "full-v14.ndjson"

BULWARK = 6301  # board tank
ARROW = 6302    # ranged cannoneer
SHIV = 6303     # melee boarder
WARD = 6304     # home tank
MEND = 6305
ADD = (1 << 32) | 900
CAPTAIN = (1 << 32) | 901
FRIEND = (1 << 32) | 902


def note(when: int, guid: int, key: str, value: str) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": value}


def row(guid: int, x: float, target: int = 0) -> list:
    return [guid, x, 0.0, 467.0, 0.0, 100.0, 100.0, target, 0, 0, 0, 0, 0, 100.0]


def cleave(when: int, victim: int, overkill: int = 0) -> dict:
    return {"t": when, "e": "dmg", "s": CAPTAIN, "d": victim, "sp": gsb.CLEAVE, "a": 20000, "ok": overkill,
            "hp": 100.0}


def pull(boss: str = "icecrown-gunship-battle") -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1789900000000, "map": 631, "inst": 3, "diff": 1, "boss": boss,
         "cfg": {"cheats": "food,taxi,raid", "iccbuffs": 0},
         "roster": [{"g": guid, "n": name, "r": role, "c": "x", "h": 0}
                    for guid, name, role in ((BULWARK, "Bulwark", "tank"), (ARROW, "Arrow", "ranged"),
                                             (SHIV, "Shiv", "melee"), (WARD, "Ward", "tank"),
                                             (MEND, "Mend", "heal"))]},
        {"t": 0, "e": "pull", "boss": boss, "src": "bossstate"},
        {"t": 0, "e": "unit", "g": CAPTAIN, "en": 36939, "n": "High Overlord Saurfang"},
        {"t": 0, "e": "unit", "g": FRIEND, "en": 36948, "n": "Muradin Bronzebeard"},
        {"t": 0, "e": "unit", "g": ADD, "en": 36957, "n": "Kor'kron Reaver"},
        note(100, MEND, gsb.DUTY, "boardheal"),
        note(33000, MEND, gsb.STAND, "landing"),
        note(33000, BULWARK, gsb.STAND, "tank"),
        {"t": 32000, "e": "snap", "u": [row(CAPTAIN, 30.0), row(BULWARK, 2.0), row(MEND, 8.0)]},
        {"t": 34000, "e": "snap", "u": [row(CAPTAIN, 0.0, BULWARK), row(BULWARK, 2.0), row(MEND, 8.0),
                                        row(SHIV, 20.0), row(FRIEND, 90.0, ADD)]},
        {"t": 34500, "e": "cast", "s": CAPTAIN, "sp": gsb.CLEAVE, "tgt": BULWARK},
        cleave(35000, BULWARK),
        cleave(35000, MEND, overkill=1500),
        {"t": 36000, "e": "dmg", "s": FRIEND, "d": ADD, "sp": gsb.CLEAVE, "a": 9000, "ok": 0, "hp": 100.0},
        note(36000, MEND, gsb.STAND, "none"),
        {"t": 40500, "e": "cast", "s": CAPTAIN, "sp": gsb.CLEAVE, "tgt": BULWARK},
        cleave(41000, BULWARK),
        note(100, BULWARK, gsb.DUTY, "boardtank"),
        note(100, ARROW, gsb.DUTY, "cannon"),
        note(100, SHIV, gsb.DUTY, "boarder"),
        note(100, ARROW, gsb.PHASE, "fight"),
        note(100, SHIV, gsb.DECK, "friendly"),
        note(100, ARROW, gsb.DECK, "cannon"),
        note(1000, ARROW, gsb.CANNON, "mortar"),
        note(30000, SHIV, gsb.PHASE, "frozen"),
        note(30000, BULWARK, gsb.BOARD, "go"),
        note(30000, SHIV, gsb.BOARD, "wait"),
        note(30000, ARROW, gsb.CANNON, "none"),
        note(30500, ARROW, gsb.DECK, "friendly"),
        note(31000, SHIV, gsb.BOARD, "go"),
        note(31000, SHIV, gsb.DECK, "between"),
        note(33000, SHIV, gsb.DECK, "enemy"),
        note(33000, SHIV, gsb.TARGET, "mage"),
        note(33000, BULWARK, gsb.TARGET, "captain"),
        note(50000, ARROW, gsb.PHASE, "fight"),
        note(50000, BULWARK, gsb.FURY, "12"),
        note(50000, SHIV, gsb.BOARD, "back"),
        note(50000, SHIV, gsb.TARGET, "none"),
        note(50000, SHIV, gsb.DECK, "between"),
        note(52000, SHIV, gsb.DECK, "friendly"),
        note(52000, SHIV, gsb.BOARD, "home"),
        note(53000, ARROW, gsb.DECK, "cannon"),
        note(53000, ARROW, gsb.CANNON, "gunner"),
        note(60000, SHIV, gsb.DODGE, "rocket"),
        note(61000, SHIV, gsb.DODGE, "none"),
        {"e": "spell", "sp": 871, "n": "Shield Wall"},
        {"e": "spell", "sp": 12975, "n": "Last Stand"},
        {"e": "spell", "sp": 498, "n": "Divine Protection"},
        note(100, WARD, gsb.DECK, "friendly"),
        note(100, BULWARK, gsb.DECK, "enemy"),
        note(38000, BULWARK, gsb.FURY_WINDOW, "1"),
        note(38500, BULWARK, gsb.DEFENSIVE, "shield wall"),
        {"t": 38600, "e": "cast", "s": BULWARK, "sp": 871},
        note(39000, BULWARK, gsb.DEFENSIVE, "covered"),
        note(44000, BULWARK, gsb.FURY_WINDOW, "2"),
        note(44200, BULWARK, gsb.DEFENSIVE, "last stand"),
        {"t": 44300, "e": "cast", "s": BULWARK, "sp": 12975},
        note(66000, BULWARK, gsb.FURY_WINDOW, "0"),
        note(66000, BULWARK, gsb.DEFENSIVE, "idle"),
        note(75000, WARD, gsb.DEFENSIVE, "divine protection"),
        {"t": 75100, "e": "cast", "s": WARD, "sp": 498},
        note(75500, ARROW, gsb.HUMAN_CALL, "Shield Wall"),
        {"t": 90000, "e": "end", "out": "kill"},
    ]


def burst_pull() -> list[dict]:
    """A damage dealer's cooldown on the mage, a tank's and a healer's left out, the gate holding a ranged
    bot's on a boarder (its lust and Hysteria rows read apart), and a Heroism."""
    return pull() + [
        note(20000, ARROW, gsb.TARGET, "boarder"),
        {"t": 21000, "e": "veto", "g": ARROW, "m": gsb.BURST_GATE, "a": "rapid fire"},
        {"t": 21000, "e": "veto", "g": ARROW, "m": gsb.BURST_GATE, "a": "heroism"},
        {"t": 21000, "e": "veto", "g": ARROW, "m": gsb.BURST_GATE, "a": "hysteria"},
        {"t": 21000, "e": "veto", "g": MEND, "m": gsb.BURST_GATE, "a": "use tinker"},
        {"t": 34000, "e": "cast", "s": SHIV, "sp": 12292, "tgt": SHIV},
        {"t": 34000, "e": "cast", "s": BULWARK, "sp": 31884, "tgt": BULWARK},
        {"t": 36000, "e": "cast", "s": WARD, "sp": 32182, "tgt": WARD},
    ]


MAGE = (1 << 32) | 903
PORTAL_MAGE = (1 << 32) | 904
HOME_Y, ENEMY_Y = 2050.0, 2000.0


def spot(guid: int, x: float, y: float, health: float = 100.0, target: int = 0) -> list:
    return [guid, x, y, 467.0, 0.0, health, 100.0, target, 0, 0, 0, 0, 0, 100.0]


def crossing_pull() -> list[dict]:
    """The mage seen 5 s before the ice, the tank across at the ice, the boarder 2 s later, one gunner back
    in his seat 1.5 s after the thaw, a second one never, and a boarder on the raid's own deck."""
    kept = [rec for rec in pull() if rec.get("e") in ("hdr", "pull", "unit", "end")]
    snaps = [
        {"t": 20000, "e": "snap", "u": [spot(SHIV, 0.0, HOME_Y), spot(ADD, 5.0, HOME_Y)]},
        {"t": 21000, "e": "snap", "u": [spot(SHIV, 6.0, HOME_Y), spot(ADD, 5.0, HOME_Y)]},
        {"t": 21500, "e": "snap", "u": [spot(SHIV, 26.0, HOME_Y), spot(ADD, 5.0, HOME_Y)]},
        {"t": 32000, "e": "snap", "u": [spot(SHIV, 26.0, ENEMY_Y), spot(MAGE, 0.0, ENEMY_Y),
                                        spot(PORTAL_MAGE, 40.0, ENEMY_Y, 80.0), spot(CAPTAIN, 30.0, ENEMY_Y),
                                        spot(BULWARK, 28.0, ENEMY_Y)]},
        {"t": 33000, "e": "snap", "u": [spot(SHIV, 23.0, ENEMY_Y), spot(MAGE, 0.0, ENEMY_Y, 90.0),
                                        spot(CAPTAIN, 30.0, ENEMY_Y, target=BULWARK)]},
        {"t": 34000, "e": "snap", "u": [spot(SHIV, 23.0, ENEMY_Y), spot(MAGE, 0.0, ENEMY_Y, 50.0),
                                        spot(CAPTAIN, 30.0, ENEMY_Y, target=SHIV)]},
    ]
    return kept + snaps + [
        {"t": 0, "e": "unit", "g": MAGE, "en": 37117, "n": "Kor'kron Battle-Mage"},
        {"t": 0, "e": "unit", "g": PORTAL_MAGE, "en": 37117, "n": "Kor'kron Battle-Mage"},
        note(100, BULWARK, gsb.DUTY, "boardtank"),
        note(100, SHIV, gsb.DUTY, "boarder"),
        note(100, ARROW, gsb.DUTY, "cannon"),
        note(100, MEND, gsb.DUTY, "cannon"),
        note(100, SHIV, gsb.PHASE, "fight"),
        note(100, SHIV, gsb.DECK, "friendly"),
        note(100, ARROW, gsb.DECK, "cannon"),
        note(100, MEND, gsb.DECK, "cannon"),
        note(25000, SHIV, gsb.PHASE, "mage"),
        note(25000, BULWARK, gsb.BOARD, "go"),
        note(25000, SHIV, gsb.BOARD, "wait"),
        note(29000, SHIV, gsb.BOARD, "go"),
        note(30000, SHIV, gsb.PHASE, "frozen"),
        note(30000, BULWARK, gsb.DECK, "enemy"),
        note(30200, ARROW, gsb.DECK, "friendly"),
        note(30200, MEND, gsb.DECK, "friendly"),
        note(32000, SHIV, gsb.DECK, "enemy"),
        note(48000, SHIV, gsb.PHASE, "fight"),
        note(49500, ARROW, gsb.DECK, "cannon"),
        {"t": 40000, "e": "dmg", "s": ADD, "d": ARROW, "sp": 69689, "a": 8000, "ok": 0, "hp": 60.0},
        {"t": 41000, "e": "dmg", "s": CAPTAIN, "d": BULWARK, "sp": gsb.CLEAVE, "a": 9000, "ok": 0, "hp": 60.0},
    ]


def high(guid: int, x: float, y: float, z: float) -> list:
    return spot(guid, x, y)[:3] + [z] + spot(guid, x, y)[4:]


def flight(when: int, guid: int, over: int = 0) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": guid, "sp": gsb.FLIGHT, "r": over, "st": 1, "dur": 300000}


def jumping_pull() -> list[dict]:
    """The boarder walks 6 yd, jumps 36 yd at 27.5 s and walks 5 yd after it; on the way home he stops over
    the gap for a second. The gunner's jump was refused."""
    path = [(25000, 0.0, 2041.0, 467.0), (26000, 6.0, 2041.0, 467.0), (27400, 6.0, 2041.0, 467.0),
            (28000, 6.0, 2034.0, 474.0), (28500, 6.0, 2027.0, 476.0), (29000, 6.0, 2020.0, 476.0),
            (30500, 6.0, 2005.0, 467.0), (31500, 6.0, 2000.0, 467.0), (48500, 6.0, 2000.0, 467.0),
            (50000, 6.0, 2030.0, 474.0), (51000, 6.0, 2030.0, 474.0), (52000, 6.0, 2045.0, 467.0)]
    kept = [rec for rec in crossing_pull() if rec.get("e") != "snap"]
    return kept + [{"t": when, "e": "snap", "u": [high(SHIV, x, y, z)]} for when, x, y, z in path] + [
        flight(27500, SHIV), flight(30200, SHIV, over=1), flight(48600, SHIV), flight(49900, SHIV, over=1),
        note(26000, ARROW, gsb.JUMP, "refused"),
    ]


def ranged_pull() -> list[dict]:
    """A home ranged walks 4 yd, jumps and casts at the mage 2 s after his landing, while one of two boarders
    on the raid's deck dies and the other hits the home tank."""
    second = (1 << 32) | 905

    def dealt(line: list, total: int) -> list:
        return line[:11] + [total] + line[12:]

    def seen(when: int, x: float, y: float, z: float, mage: float, *damage: int, add: float = 0.0) -> dict:
        lines = [dealt(high(ARROW, x, y, z), damage[0]), dealt(spot(SHIV, 1.0, ENEMY_Y, target=MAGE), damage[1]),
                 spot(MAGE, 0.0, ENEMY_Y, mage), spot(ADD, 5.0, HOME_Y, 50.0, target=WARD),
                 spot(second, 5.0, HOME_Y, add, target=WARD), spot(WARD, 5.0, HOME_Y, 70.0 + add / 5)]
        if mage < 100.0:
            lines[0][7] = MAGE
        return {"t": when, "e": "snap", "u": lines}

    kept = [rec for rec in crossing_pull() if rec.get("e") != "snap" and
            (rec.get("g"), rec.get("k")) not in ((ARROW, gsb.DUTY), (ARROW, gsb.DECK))]
    return kept + [
        seen(25000, 0.0, 2046.0, 467.0, 100.0, 500, 0, add=100.0),
        seen(26000, 4.0, 2046.0, 467.0, 100.0, 700, 0, add=100.0),
        seen(30000, 4.0, 2030.0, 476.0, 100.0, 700, 0, add=100.0),
        seen(31000, 4.0, 2020.0, 467.0, 100.0, 700, 1000),
        seen(34000, 4.0, 2020.0, 467.0, 60.0, 4700, 9000),
        seen(48000, 4.0, 2020.0, 467.0, 0.0, 6700, 20000),
        {"t": 0, "e": "unit", "g": ADD, "en": 36957, "n": "Kor'kron Reaver", "mhp": 200000},
        {"t": 0, "e": "unit", "g": second, "en": 36957, "n": "Kor'kron Reaver", "mhp": 200000},
        note(100, ARROW, gsb.DUTY, "homeranged"),
        note(100, WARD, gsb.DUTY, "hometank"),
        flight(28500, ARROW), flight(30900, ARROW, over=1),
        {"t": 33000, "e": "cast", "s": ARROW, "sp": 49052, "tgt": MAGE},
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

    def test_the_freeze_is_a_phase_step(self):
        self.assertEqual(gsb.phase_steps(self.trace),
                         [("fight", 100, 30000), ("frozen", 30000, 50000), ("fight", 50000, 90000)])
        self.assertEqual(gsb.freezes(self.trace), [(30000, 50000)])

    def test_thaw_stacks_and_no_retreat(self):
        self.assertEqual(gsb.instance_marks(self.trace, gsb.FURY), [(50000, 12)])
        self.assertEqual(gsb.instance_marks(self.trace, gsb.RETREAT), [])

    def test_roster(self):
        self.assertEqual(gsb.duties(self.trace),
                         {"boardtank": [BULWARK], "cannon": [ARROW], "boarder": [SHIV], "boardheal": [MEND]})

    def test_deck_time_and_trips(self):
        shiv = gsb.deck_rows(self.trace)[SHIV]
        self.assertEqual(shiv["held"], {"friendly": 30900 + 38000, "between": 4000, "enemy": 17000})
        self.assertEqual(shiv["trips"], 1)

    def test_boarding_window(self):
        [freeze] = gsb.boarding(self.trace)
        self.assertEqual((freeze["go"], freeze["held"], freeze["party"], freeze["back"], freeze["went"],
                          freeze["retreats"]), (30000, 32000, 31000, 50000, [BULWARK, SHIV], 0))

    def test_a_go_between_his_last_free_snapshot_and_the_held_one_follows_the_hold(self):
        late = [note(33000, SHIV, gsb.BOARD, "go") if rec.get("g") == SHIV and rec.get("k") == gsb.BOARD and
                rec.get("txt") == "go" else rec for rec in pull()]
        [freeze] = gsb.boarding(load(late))
        self.assertEqual((freeze["held"], freeze["party"]), (32000, 33000))

    def test_the_enemy_captain_is_the_one_hitting_the_raid(self):
        self.assertEqual(gsb.enemy_captain(self.trace), CAPTAIN)

    def test_a_cleave_chains_from_the_target_its_cast_named(self):
        first, second = gsb.cleaves(self.trace)
        self.assertEqual((first["t"], first["target"], first["hit"], first["killed"], first["gap"]),
                         (35000, BULWARK, True, [MEND], 6.0))
        self.assertEqual(first["others"], [(MEND, "landing", 6.0, True)])
        self.assertEqual((second["t"], second["others"], second["gap"]), (41000, [], None))

    def test_cleave_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            gsb.show_cleave(self.trace)
        self.assertEqual(out.getvalue(), (
            "CLEAVE\n"
            "  2 swing(s): 1 on his target alone, 1 chained to 1 more (landing 1), 1 killed\n"
            "  his target within 10 yd of a bot on the landing point: 1 of 1 swing(s) with one there, closest 6.0 yd\n"
            "    0:35.000  on Bulwark + Mend landing 6.0 yd killed\n"))

    def test_the_guide_fails_a_cleave_in_reach_of_the_landing(self):
        self.assertEqual(gsb.guide_landing(self.trace),
                         ("FAIL", "1 of 1 swing(s) in reach, 1 chain hit(s) on the landing point"))

    def test_the_guide_passes_a_hold_off_the_landing(self):
        far = [dict(rec, u=[row(CAPTAIN, 0.0, BULWARK), row(BULWARK, 2.0), row(MEND, 18.0)])
               if rec.get("e") == "snap" else rec for rec in pull() if rec.get("d") != MEND]
        self.assertEqual(gsb.guide_landing(load(far)),
                         ("pass", "0 of 1 swing(s) in reach, 0 chain hit(s) on the landing point"))

    def test_cannon_aims(self):
        self.assertEqual(set(gsb.span_time(self.trace, gsb.CANNON)), {"mortar", "none", "gunner"})

    def test_dodges(self):
        self.assertEqual(gsb.entries(self.trace, gsb.DODGE), {"rocket": (1, 1)})

    def test_the_stacks_open_one_stretch_of_two_windows(self):
        [stretch] = gsb.fury_stretches(self.trace)
        self.assertEqual((stretch["start"], stretch["stop"], stretch["levels"]),
                         (38000, 66000, [(38000, 1), (44000, 2)]))

    def test_defensives_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            gsb.show_defensives(self.trace)
        self.assertEqual(out.getvalue(), (
            "TANK DEFENSIVES\n"
            "  1  stacks past a window for 0:28.000: window 1 from 0:38.000, window 2 from 0:44.000\n"
            "      cast     Shield Wall Bulwark +0.6s, Last Stand Bulwark +6.3s\n"
            "      offered  Bulwark covered x1, Bulwark last stand x1, Bulwark shield wall x1\n"
            "  off the windows  Divine Protection Ward 1:15.100 on the friendly deck\n"
            "  calls to a human tank  Shield Wall 1:15.500\n"
            "\n"
            "  1 of 1 stack windows saw a tank button; a window opens when his stacks add 50% to his hit,"
            " the second at 100%\n"))

    def test_only_the_tank_on_his_deck_answers_the_stacks(self):
        records = [rec for rec in pull() if rec.get("e") != "cast"] + [
            {"t": 40000, "e": "cast", "s": WARD, "sp": 498},
            {"t": 41000, "e": "cast", "s": ARROW, "sp": 498},
        ]
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            gsb.show_defensives(load(records))
        self.assertIn("      cast     none\n", out.getvalue())
        self.assertIn("off the windows  Divine Protection Ward 0:40.000 on the friendly deck\n", out.getvalue())
        self.assertNotIn("Arrow", out.getvalue())
        self.assertIn("0 of 1 stack windows saw a tank button", out.getvalue())

    def test_a_pull_with_no_window_says_so(self):
        quiet = [rec for rec in pull() if rec.get("k") not in (gsb.FURY_WINDOW, gsb.DEFENSIVE, gsb.HUMAN_CALL)
                 and rec.get("e") != "cast"]
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            gsb.show_defensives(load(quiet))
        self.assertIn("no tank button cast, and the captain's stacks never reached a window", out.getvalue())

    def test_no_cheat(self):
        self.assertEqual(gsb.own_cheats(self.trace), [])

    def test_burst_reads_each_cast_by_the_dealers_pick(self):
        trace = load(burst_pull())
        self.assertEqual(gsb.burst_casts(trace), [(34000, SHIV, "Death Wish", "mage")])
        rows, bots = gsb.gate_holds(trace)
        self.assertEqual((dict(rows), bots), ({"boarder": 1}, {ARROW}))
        self.assertEqual(gsb.lust_casts(trace), [(36000, WARD, "Heroism")])

    def test_burst_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            gsb.show_burst(load(burst_pull()))
        self.assertEqual(out.getvalue(), (
            "BURST\n"
            "  personal: 1 cast(s) by 1 of 2 damage dealer(s), on mage 1\n"
            "    0:34.000  Shiv Death Wish on its mage pick\n"
            "  held by the boss-only gate: 1 veto row(s) by 1 bot(s), on boarder 1\n"
            "  boarding party, 1 damage dealer(s), until the first mage died at 0:50.000: 1 cast(s) on him,"
            " 0 elsewhere; 0 hold row(s) by 0 bot(s)\n"
            "  lust: Heroism Ward 0:36.000\n"))

    def test_burst_section_with_nothing_cast(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            gsb.show_burst(self.trace)
        self.assertEqual(out.getvalue(), (
            "BURST\n"
            "  personal: none cast by 2 damage dealer(s)\n"
            "  boarding party, 1 damage dealer(s), until the first mage died at 0:50.000: 0 cast(s) on him,"
            " 0 elsewhere; 0 hold row(s) by 0 bot(s)\n"
            "  lust: none cast\n"))

    def test_the_boarding_party_keeps_its_burst_for_the_first_mage(self):
        burst = gsb.party_burst(load(burst_pull()))
        self.assertEqual((burst["thaw"], burst["party"], burst["kept"], burst["spent"]),
                         (50000, {SHIV}, [(34000, SHIV, "Death Wish", "mage")], []))
        self.assertEqual(gsb.guide_party_burst(load(burst_pull())), ("pass", "1 on the mage, 0 elsewhere"))

    def test_the_guide_fails_a_boarder_spending_its_burst_on_a_boarder_first(self):
        records = burst_pull() + [
            note(12000, SHIV, gsb.TARGET, "boarder"),
            {"t": 12500, "e": "cast", "s": SHIV, "sp": 13750, "tgt": SHIV},
            {"t": 13000, "e": "veto", "g": SHIV, "m": gsb.MAGE_HOLD, "a": "death wish"},
            {"t": 60000, "e": "cast", "s": SHIV, "sp": 1719, "tgt": SHIV},
        ]
        burst = gsb.party_burst(load(records))
        self.assertEqual(burst["spent"], [(12500, SHIV, "Adrenaline Rush", "boarder")])
        self.assertEqual(len(burst["held"]), 1)
        self.assertEqual(gsb.guide_party_burst(load(records)),
                         ("FAIL", "1 on the mage, 1 elsewhere (boarder 1)"))

    def test_the_saved_burst_does_not_apply_without_a_freeze(self):
        records = [rec for rec in burst_pull() if rec.get("k") != gsb.PHASE]
        self.assertIsNone(gsb.party_burst(load(records)))
        self.assertEqual(gsb.guide_party_burst(load(records)), ("n/a", "no freeze"))

    def test_a_freeze_from_the_mages_run_to_the_seats(self):
        [row] = gsb.freeze_rows(load(crossing_pull()))
        self.assertEqual((row["start"], row["length"], row["mage"], row["tank"], row["party"], row["hit"]),
                         (30000, 18000, -5000, 0, 2000, 3000))
        self.assertEqual(row["seats"], [1500, None])
        self.assertEqual(dict(row["victims"]), {"nobody": 1, "boardtank": 1, "boarder": 1})
        self.assertEqual(row["opener"], ("boardtank", 3000))

    def test_a_go_before_the_ice_belongs_to_that_freeze(self):
        [freeze] = gsb.boarding(load(crossing_pull()))
        self.assertEqual((freeze["go"], freeze["party"]), (25000, 29000))

    def test_walking_leaves_out_charges_and_the_jump(self):
        trace = load(crossing_pull())
        self.assertEqual(gsb.walked(trace), {"boarder": {"home": 6.0, "enemy": 3.0}})
        self.assertEqual(gsb.rocket_hits(trace), {"cannon": 1})
        self.assertEqual(gsb.attackers_home(trace), [(20000, 1), (21000, 1), (21500, 1)])

    def test_a_jump_is_not_walking(self):
        self.assertEqual(gsb.walked(load(jumping_pull())), {"boarder": {"home": 6.0, "enemy": 5.0}})

    def test_the_jumps_of_a_freeze_out_and_home(self):
        [row] = gsb.jump_rows(load(jumping_pull()))
        [out], [home] = row["out"], row["home"]
        self.assertEqual((out["yards"], out["since"], out["before"], out["after"], out["stopped"]),
                         (36.0, 5500, 6.0, 5.0, False))
        self.assertEqual((home["yards"], home["since"], home["stopped"]), (45.0, 4000, True))

    def test_jumps_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            gsb.show_jumps(load(jumping_pull()))
        self.assertEqual(out.getvalue(), (
            "JUMPS (seconds from the mage's appearance on the way out, from the thaw on the way home)\n"
            "  freeze at 0:30.000\n"
            "    out  1 jump(s): 1 over 32 yd; 0 stopped in the air\n"
            "         boarder    1  landed +5.5, last +5.5; on foot 6 yd before, 5 yd in the 5 s after\n"
            "    home 1 jump(s): 1 over 32 yd; 1 stopped in the air\n"
            "         boarder    1  landed +4.0, last +4.0; on foot 0 yd before, 0 yd in the 5 s after\n"
            "  refused by the server: Arrow 0:26.000\n"))

    def test_a_jump_that_never_landed_still_shows(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            gsb.show_jumps(load([rec for rec in jumping_pull() if rec.get("t") != 52000]))
        self.assertIn("    home 1 jump(s): 1 never landed; 1 stopped in the air\n", out.getvalue())

    def test_the_home_ranged_on_the_mage(self):
        [row] = gsb.ranged_rows(load(ranged_pull()))
        self.assertEqual(row["crossed"], [(ARROW, 6000, 8000)])
        self.assertEqual(row["yards"]["homeranged"], 4.0)
        self.assertEqual(dict(row["hurt"]), {"homeranged": 6000, "boarder": 20000})
        self.assertEqual(row["wave"], [(2, 300000.0), (2, 300000.0), (1, 100000.0)])
        self.assertEqual((set(row["aims"]), row["low"], row["died"]), ({"hometank"}, {"hometank": 70.0, "homeheal": None}, []))

    def test_ranged_section(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            gsb.show_ranged(load(ranged_pull()))
        self.assertIn("freeze at 0:30.000: 1 of 1 crossed\n    landed +6.0, first cast on him +8.0: Arrow +6.0/+8.0\n",
                      out.getvalue())
        self.assertIn("damage on him: boarder 20k, homeranged 6k\n", out.getvalue())

    def test_the_horde_raids_own_deck_is_the_southern_one(self):
        self.assertEqual([gsb.deck_side(y) for y in (2050.0, 2000.0, 2420.0, 2449.0)],
                         ["home", "enemy", "home", "enemy"])

    def test_a_captain_named_trace_is_the_gunship(self):
        self.assertTrue(gsb.mine(load(pull(boss="muradin-bronzebeard"))))


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_boss(self):
        for trace in (Trace(FULL), load(pull(boss="deathbringer-saurfang"))):
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                gsb.show_banner(trace)
                for _, _, section in gsb.SECTIONS:
                    section(trace)
            self.assertIn("not a Gunship Battle pull", out.getvalue())
            self.assertNotIn("trips", out.getvalue())

    def test_every_section_prints_on_the_gunship(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            trace = load(pull())
            gsb.show_banner(trace)
            for _, _, section in gsb.SECTIONS:
                section(trace)
        self.assertIn("stacks at the thaw: 12", out.getvalue())
        self.assertIn("go +0:00", out.getvalue())


if __name__ == "__main__":
    unittest.main()

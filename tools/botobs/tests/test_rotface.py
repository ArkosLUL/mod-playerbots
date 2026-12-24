"""Tests for the Rotface reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic 25H pull pins each section, and the shared v14 fixture shows every section reads empty on
a trace that is not Rotface rather than raising.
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

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import rotface as rf  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"

CREATURE = 1 << 32
ROTFACE = CREATURE | 700
OOZE_A = CREATURE | 701
OOZE_B = CREATURE | 702
PUTRICIDE = CREATURE | 703
BULWARK = 7301  # main tank
AEGIS = 7302    # assist tank, the kiter
MEND = 7303     # healer
ARCANE = 7304   # ranged
ARKOS = 7305    # human ranged
STRIKE = 7306

ROSTER = ((BULWARK, "Bulwark", "tank", 0), (AEGIS, "Aegis", "tank", 0), (MEND, "Mend", "heal", 0),
          (ARCANE, "Arcane", "ranged", 0), (ARKOS, "Arkos", "ranged", 1), (STRIKE, "Strike", "melee", 0))

SPOTS = ((BULWARK, 3.0, 0.0), (STRIKE, 2.0, 2.0), (MEND, 10.0, 0.0), (ARCANE, 20.0, 0.0), (ARKOS, 0.0, -20.0),
         (AEGIS, 30.0, 3.0))


def note(when: int, guid: int, key: str, value: str) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": value}


def snap(when: int, ooze_a_on: int, ooze_b_on: int | None = None) -> dict:
    units = [[ROTFACE, 0.0, 0.0, 0.0, 0.0, 80.0, 0.0, BULWARK, 0, 0, 0, 0],
             [OOZE_A, 30.0, 0.0, 0.0, 0.0, 100.0, 0.0, ooze_a_on, 0, 0, 0, 0]]
    if ooze_b_on is not None:
        units.append([OOZE_B, 0.0, 30.0, 0.0, 0.0, 100.0, 0.0, ooze_b_on, 0, 0, 0, 0])
    units += [[guid, x, y, 0.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0] for guid, x, y in SPOTS]
    return {"t": when, "e": "snap", "hz": [], "u": units}


def aura(when: int, guid: int, spell: int, removed: bool = False) -> dict:
    rec = {"t": when, "e": "aura", "d": guid, "s": PUTRICIDE, "sp": spell, "dur": 6000, "p": 0}
    return {**rec, "r": 1} if removed else rec


def death(when: int, guid: int, killer: int, spell: int, amount: int) -> dict:
    return {"t": when, "e": "death", "g": guid, "killer": killer, "blow": [killer, amount],
            "rewind": [[when, killer, spell, amount]]}


def pull(boss: str = "rotface", diff: int = 3) -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1789800000000, "map": 631, "inst": 5, "diff": diff, "boss": boss,
         "bin": 1789799000000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 2, "iccbuffs": 0},
         "roster": [{"g": guid, "n": name, "r": role, "c": "warrior", "h": human}
                    for guid, name, role, human in ROSTER]},
        {"t": 0, "e": "pull", "boss": boss, "src": "engage"},
        {"t": 1, "e": "unit", "g": ROTFACE, "en": 36627, "n": "Rotface", "lvl": 83, "b": 1},
        {"t": 1, "e": "unit", "g": OOZE_A, "en": 36899, "n": "Big Ooze"},
        {"t": 1, "e": "unit", "g": OOZE_B, "en": 36899, "n": "Big Ooze"},
        # Ooze A sits on Mend for a second before Aegis picks it up; ooze B goes straight to Aegis.
        snap(10000, MEND), snap(11000, AEGIS), snap(12000, AEGIS, AEGIS), snap(13000, AEGIS, AEGIS),
        note(100, BULWARK, "rf.target", "boss"),
        note(100, ARCANE, "rf.target", "boss"),
        note(9000, AEGIS, "rf.target", "ooze"),
        note(100, 0, "rf.kiter", "0"),
        note(200, 0, "rf.kiter", str(AEGIS)),
        note(500, AEGIS, "rf.bigooze", "none"),
        note(8000, AEGIS, "rf.bigooze", "spot"),
        note(10000, AEGIS, "rf.bigooze", f"pickup {OOZE_A}"),
        note(11000, AEGIS, "rf.bigooze", f"tank {OOZE_A}"),
        note(30000, AEGIS, "rf.bigooze", f"kite {OOZE_A}"),
        # No dry leg left: Aegis wades, Mend frees it, then Aegis shields itself.
        note(36000, AEGIS, "rf.bigooze", f"wade {OOZE_A}"),
        note(100, 0, "rf.freedom", "0"),
        note(36500, 0, "rf.freedom", str(MEND)),
        note(37000, 0, "rf.freedom", "0"),
        note(41000, 0, "rf.freedom", str(AEGIS)),
        note(43000, 0, "rf.freedom", "0"),
        # No curer in reach of Arcane at the merge: Mend walks over.
        note(100, MEND, "rf.curewalk", "none"),
        note(12000, MEND, "rf.curewalk", str(ARCANE)),
        note(13000, MEND, "rf.curewalk", "none"),
        # Arcane is infected, waits at the spot for a partner, then walks to the Big Ooze and gets cured.
        note(100, ARCANE, "rf.carrier", "none"),
        note(4000, ARCANE, "rf.carrier", "spot"),
        note(10000, ARCANE, "rf.carrier", "ooze"),
        note(14000, ARCANE, "rf.carrier", "none"),
        note(13000, ARCANE, "rf.dispel", str(MEND)),
        note(13500, ARCANE, "rf.dispel", "0"),
        note(100, MEND, "rf.carrier", "none"),
        # The flood moves on, Arcane's place floods and it takes another.
        note(100, ARCANE, "rf.place", "start 14 21"),
        note(100, MEND, "rf.place", "start 30 12"),
        note(9000, ARCANE, "rf.place", "flood 300 19"),
        note(8000, 0, "rf.flood", "1"),
        note(33000, 0, "rf.flood", "2"),
        note(4000, 0, "rf.oozespot", "3"),
        note(40000, 0, "rf.oozespot", "0"),
        # An explosion: Arcane and Mend step off their marks, Mend finds nothing clear from a puddle.
        note(20100, ARCANE, "rf.dodge", "mark move 9"),
        note(20200, ARCANE, "rf.dodge", "hold"),
        note(20100, MEND, "rf.dodge", "mark tight 7"),
        note(26000, MEND, "rf.dodge", "sticky none"),
        note(27000, BULWARK, "rf.dodge", "spray move 3"),
        note(19000, AEGIS, "rf.dodge", "burst move 8"),
        note(28000, MEND, "rf.dodge", "little move 4"),
        {"t": 9500, "e": "cast", "s": OOZE_A, "sp": 69760, "tr": 1},
        {"t": 9600, "e": "dmg", "s": OOZE_A, "d": AEGIS, "sp": 0, "a": 20000},
        {"t": 11500, "e": "cast", "s": OOZE_B, "sp": 69760, "tr": 1},
        {"t": 11600, "e": "dmg", "s": OOZE_B, "d": MEND, "sp": 0, "a": 45000},
        death(11600, MEND, OOZE_B, 0, 45000),
        note(15000, ARCANE, "rf.vilegas", "73020"),
        aura(18500, ARCANE, 73020),
        aura(18500, AEGIS, 73020),
        aura(22000, BULWARK, 69248),
        aura(24000, ARCANE, 73020, removed=True),
        death(25000, STRIKE, ROTFACE, 0, 50000),
        aura(28000, BULWARK, 69248, removed=True),
        note(35000, ARKOS, "rf.vilegas", "73020"),
        aura(38500, ARKOS, 73020),
        note(40000, ARCANE, "rf.vilegas", "73020"),
        death(45000, ARCANE, ARKOS, 73174, 6000),
        {"t": 25000, "e": "cheat", "g": AEGIS, "k": "rf.spitefulfury", "n": 3},
        {"t": 26000, "e": "cheat", "g": MEND, "k": "pp.freeooze", "n": 1},
        {"t": 60000, "e": "end", "out": "wipe"},
    ]


def burst_pull() -> list[dict]:
    later = snap(18000, AEGIS)
    for row in later["u"]:
        if row[0] == STRIKE:
            row[1], row[2] = 16.0, 0.0
    return pull() + [{"t": 12000, "e": "cast", "s": OOZE_A, "sp": 69839, "tgt": 0, "ct": 4000}, later,
                     note(16200, STRIKE, "rf.dodge", "mark in 9"), note(16400, STRIKE, "rf.dodge", "hold")]


def load(records: list[dict]) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / f"631_5_{records[0]['boss']}_1789800000.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def printed(show, *args) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
        show(*args)
    return out.getvalue()


class Oozes(unittest.TestCase):
    def test_share_counts_each_ooze_until_the_next_snapshot(self):
        share = rf.ooze_share(load(pull()))
        self.assertEqual(share, {"tank": 75.0, "heal": 25.0})

    def test_duty_names_the_ooze(self):
        rows = rf.duty_rows(load(pull()))
        self.assertEqual(rows[AEGIS], [("none", 500, 8000), ("spot", 8000, 10000), ("pickup Big Ooze", 10000, 11000),
                                       ("tank Big Ooze", 11000, 30000), ("kite Big Ooze", 30000, 36000),
                                       ("wade Big Ooze", 36000, 60000)])

    def test_section_names_the_kiter(self):
        self.assertIn("  kiter: none@0:00.100, Aegis@0:00.200\n", printed(rf.show_oozes, load(pull())))

    def test_freedom_drops_releases(self):
        self.assertEqual(rf.freedom_spans(load(pull())), [("Mend", 36500, 37000), ("Aegis", 41000, 43000)])
        self.assertIn("  freedom: Mend@0:36.500 for 0:00.500, Aegis@0:41.000 for 0:02.000\n",
                      printed(rf.show_oozes, load(pull())))


def grab_pull() -> list[dict]:
    return pull() + [
        {"t": 2, "e": "spell", "sp": 355, "n": "Taunt"},
        {"t": 2, "e": "spell", "sp": 47813, "n": "Corruption"},
        {"t": 2, "e": "spell", "sp": 47812, "n": "Corruption"},
        {"t": 2, "e": "spell", "sp": 6795, "n": "Growl"},
        {"t": 15000, "e": "cast", "s": BULWARK, "sp": 355, "tgt": OOZE_A},
        {"t": 15500, "e": "cast", "s": ARCANE, "sp": 47813, "tgt": OOZE_B},
        {"t": 15600, "e": "cast", "s": ARCANE, "sp": 47812, "tgt": OOZE_B},
        {"t": 15700, "e": "cast", "s": AEGIS, "sp": 6795, "tgt": OOZE_A},
        snap(16000, BULWARK, ARCANE), snap(17000, AEGIS, AEGIS)]


class Grabs(unittest.TestCase):
    def test_his_tank_is_the_tank_he_held(self):
        self.assertEqual(rf.his_tank(load(pull())), BULWARK)

    def test_rows_split_the_time_and_name_who_took_each_ooze(self):
        rows = rf.grab_rows(load(grab_pull()))
        self.assertEqual(rows["share"], {"heal": 1000, "kiter": 9000, "his tank": 1000, "ranged": 1000})
        self.assertEqual([(row["t"], row["target"], row["label"], row["spells"]) for row in rows["switches"]],
                         [(16000, BULWARK, "his tank", ["Taunt"]), (16000, ARCANE, "ranged", ["Corruption"])])
        self.assertEqual(rows["casts"], {"his tank": {"Taunt": 1}, "ranged": {"Corruption": 2}})

    def test_an_ooze_never_on_the_kiter_is_no_switch(self):
        self.assertEqual(rf.grab_rows(load(pull()))["switches"], [])

    def test_a_moment_on_nobody_still_counts_the_switch(self):
        rows = rf.grab_rows(load(pull() + [snap(16000, 0, AEGIS), snap(17000, ARCANE, AEGIS)]))
        self.assertEqual([(row["t"], row["target"], row["label"]) for row in rows["switches"]],
                         [(17000, ARCANE, "ranged")])

    def test_section(self):
        self.assertEqual(printed(rf.show_grabs, load(grab_pull())), (
            "GRABS\n"
            "  Big Oozes' time: kiter 75.0%, heal 8.3%, his tank 8.3%, ranged 8.3%\n"
            "  2 taken off the kiter past the opening swing: his tank 1, ranged 1\n"
            "     0:16.000  Bulwark (his tank)            Taunt\n"
            "     0:16.000  Arcane (ranged)               Corruption\n"
            "  casts on Big Oozes but the kiter's:\n"
            "    ranged    Corruption 2\n"
            "    his tank  Taunt 1\n"))


class Carriers(unittest.TestCase):
    def test_walks_skip_none_and_count_rules(self):
        text = printed(rf.show_carriers, load(pull()))
        self.assertIn("  merge walks: ooze 1, spot 1\n", text)
        self.assertIn("       0:04.000   0:06.000  spot\n", text)
        self.assertNotIn("Mend\n      ", text.split("\n\n")[0])

    def test_a_release_is_no_duty(self):
        self.assertEqual(rf.dispel_rows(load(pull())), [(13000, ARCANE, MEND)])
        self.assertIn("    0:13.000  Arcane          by Mend\n", printed(rf.show_carriers, load(pull())))

    def test_cure_walks_name_the_carrier(self):
        self.assertIn("  cure walks, curer to carrier\n    Mend\n       0:12.000   0:01.000  Arcane\n",
                      printed(rf.show_carriers, load(pull())))

    def test_shield_duties_name_the_protector(self):
        records = pull() + [note(12500, ARCANE, "rf.shield", str(MEND)), note(13000, ARCANE, "rf.shield", "0")]
        self.assertEqual(rf.shield_rows(load(records)), [(12500, ARCANE, MEND)])
        self.assertIn("  1 shield duty(ies), player by protector\n     0:12.500  Arcane          by Mend\n",
                      printed(rf.show_carriers, load(records)))
        self.assertIn("  rf.shield never handed out\n", printed(rf.show_carriers, load(pull())))

    def test_carrier_freedom_duties_name_the_freer(self):
        records = pull() + [note(12300, ARCANE, "rf.carrierfreedom", str(MEND)),
                            note(13100, ARCANE, "rf.carrierfreedom", "0")]
        self.assertEqual(rf.carrier_freer_rows(load(records)), [(12300, ARCANE, MEND)])
        self.assertIn("  1 carrier freedom duty(ies), carrier by freer\n     0:12.300  Arcane          by Mend\n",
                      printed(rf.show_carriers, load(records)))
        self.assertIn("  rf.carrierfreedom never handed out\n", printed(rf.show_carriers, load(pull())))
        self.assertIn("rf.carrierfreedom", rf.missing_probes(load(pull())))


class Dodges(unittest.TestCase):
    def test_counts_drop_yards_and_holds(self):
        self.assertEqual(rf.dodge_counts(load(pull())),
                         {"mark move": 1, "mark tight": 1, "sticky none": 1, "spray move": 1, "burst move": 1,
                          "little move": 1})

    def test_section(self):
        text = printed(rf.show_dodges, load(pull()))
        self.assertIn("  by bot: Mend 3, Aegis 1, Arcane 1, Bulwark 1\n", text)
        self.assertIn("  carrier dodges of 15+ yd: none\n", text)

    def test_long_carrier_dodges_end_by_him_or_not(self):
        def dodge(when: int, guid: int, x: float, txt: str) -> list[dict]:
            return [{"t": when, "e": "move", "g": guid, "k": "point", "x": x, "y": 0.0, "ok": 1,
                     "by": "icc rotface dodge"}, note(when, guid, "rf.dodge", txt)]

        records = (pull() + [note(10500, STRIKE, "rf.carrier", "ooze")] + dodge(11000, STRIKE, 5.0, "mark move 20")
                   + dodge(12000, ARCANE, 40.0, "flood move 16") + dodge(12500, BULWARK, 4.0, "spray move 20")
                   + dodge(12600, ARCANE, 30.0, "gas move 6"))
        self.assertEqual(rf.long_carrier_dodges(load(records)), [(11000, STRIKE, 5.0), (12000, ARCANE, 40.0)])
        self.assertIn("  carrier dodges of 15+ yd: melee 1 (1 within 12 yd of him), ranged 1 (0 within 12 yd of him)\n",
                      printed(rf.show_dodges, load(records)))


class Spread(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(rf.show_spread, load(pull())), (
            "SPREAD\n"
            "  flood: NE@0:08.000, NW@0:33.000\n"
            "  ooze spot: SW@0:04.000, none@0:40.000\n"
            "\n"
            "  the places each bot was given: why, bearing, yards from his spawn\n"
            "    Arcane          start 14 21@0:00.100, flood 300 19@0:09.000\n"
            "    Mend            start 30 12@0:00.100\n"))

    def test_older_builds_name_their_slots(self):
        records = [rec for rec in pull() if rec.get("k") != "rf.place"] + [
            note(100, ARCANE, "rf.slot", "7"), note(9000, ARCANE, "rf.slot", "21"), note(9500, ARCANE, "rf.slot", "0")]
        self.assertEqual(rf.place_rows(load(records)), {ARCANE: [(100, "slot", "outer 7"), (9000, "slot", "overflow")]})
        self.assertEqual([rf.slot_name(value) for value in ("0", "6", "19", "20", "21")],
                         ["released", "inner 6", "outer 19", "stack", "overflow"])

    def test_changes_skip_the_first_place_and_a_repeat(self):
        rows = {ARCANE: [(100, "start", "14 21"), (9000, "flood", "300 19"), (12000, "back", "300 19"),
                         (15000, "dodge", "290 19")]}
        self.assertEqual(rf.place_changes(rows), {"flood": 1, "dodge": 1})

    def test_healers_out_counts_humans_on_every_difficulty(self):
        records = pull()
        records[0]["roster"] += [{"g": 7307, "n": "Hymn", "r": "heal", "c": "priest", "h": 0}]
        self.assertFalse(rf.healers_out(load(records)))
        for diff in (1, 3):
            records = pull(diff=diff)
            records[0]["roster"] += [{"g": 7307, "n": "Hymn", "r": "heal", "c": "priest", "h": 0},
                                     {"g": 7308, "n": "Psalm", "r": "heal", "c": "priest", "h": 1}]
            self.assertTrue(rf.healers_out(load(records)))


def walk_pull() -> list[dict]:
    def order(when: int, mover: str, x: float, y: float) -> dict:
        return {"t": when, "e": "move", "g": ARCANE, "k": "point", "x": x, "y": y, "ok": 1, "by": mover}

    def where(when: int, x: float, y: float) -> dict:
        shot = snap(when, AEGIS)
        for row in shot["u"]:
            if row[0] == ARCANE:
                row[1], row[2] = x, y
        return shot

    return [rec for rec in pull() if rec["e"] != "snap" and rec.get("k") != "rf.dodge"] + [
        where(8000, 20.0, 0.0),
        order(8100, "icc rotface dodge", 0.0, 20.0), note(8100, ARCANE, "rf.dodge", "flood move 9"),
        where(8500, 18.0, 3.0), where(9000, 0.0, 20.0),
        order(9100, "icc rotface stand", 10.0, -17.0),
        where(9500, 2.0, 10.0),
        order(9600, "icc rotface dodge", 4.0, 5.0), note(9600, ARCANE, "rf.dodge", "gas move 5"),
        where(10000, 4.0, 5.0),
        order(10100, "icc rotface stand", 10.0, -17.0),
        where(10500, 6.0, 0.0), where(11000, 6.0, 0.0)]


class Walks(unittest.TestCase):
    def test_each_step_counts_for_its_order(self):
        rows = rf.walk_rows(load(walk_pull()))
        self.assertEqual(rows["alive"]["ranged"], 6000)
        self.assertEqual(rows["walk"], {("ranged", "dodge flood"): 1000, ("ranged", "new place: flood"): 500,
                                        ("ranged", "dodge gas"): 500, ("ranged", "back after a dodge"): 500})
        self.assertEqual(rows["changes"], {"flood": 1})
        self.assertEqual(rows["flood"], (1, 1))

    def test_section(self):
        text = printed(rf.show_walks, load(walk_pull()))
        self.assertIn("  ranged walking 41.7% of its living time: dodge flood 16.7, new place: flood 8.3, "
                      "dodge gas 8.3, back after a dodge 8.3\n", text)
        self.assertIn("  tank   walking 0.0% of its living time: never\n", text)
        self.assertIn("  place changes: 1 (flood 1); stayed where a dodge or a wait ended: 0\n"
                      "  walks out of a flood: 1, 1 ending where it floods next\n"
                      "  kiter with a Big Ooze on it and no healer within 40 yd: 0.0% of 3 s\n", text)


class Births(unittest.TestCase):
    def test_rows_name_the_swing_and_the_kiter(self):
        rows = rf.birth_rows(load(pull()))
        self.assertEqual([(row["t"], row["victim"], row["amount"], row["died"], row["kiter"]) for row in rows],
                         [(9500, AEGIS, 20000, False, AEGIS), (11500, MEND, 45000, True, AEGIS)])
        self.assertAlmostEqual(rows[0]["yards"], 3.0)

    def test_section(self):
        self.assertEqual(printed(rf.show_births, load(pull())), (
            "BIRTHS\n"
            "  2 born: opening swing on the kiter 1, on others 1, 1 killed; 0 with a shield up within 10 yd; "
            "1 beside a live Big Ooze, 1 of them killed\n"
            "     0:09.500  Aegis (kiter) 20.0k             littles                 kiter Aegis 3 yd\n"
            "     0:11.500  Mend (heal) 45.0k died          littles, beside 42 yd   kiter Aegis 40 yd\n"))

    def test_merge_cause_reads_the_infection_that_ended(self):
        infected = [aura(5000, ARCANE, 73023), aura(11400, ARCANE, 73023, removed=True)]
        cured = infected + [{"t": 11350, "e": "cast", "s": MEND, "sp": 4987, "tgt": ARCANE}]
        low = snap(11300, AEGIS)
        for row in low["u"]:
            if row[0] == ARCANE:
                row[5] = 30.0
        for records, made in ((infected, "lapse"), (cured, "cure"), (cured + [low], "low cure")):
            rows = rf.birth_rows(load(pull() + records))
            self.assertEqual([row["made"] for row in rows], ["littles", made])

    def test_a_bursting_ooze_is_no_live_one_beside(self):
        rows = rf.birth_rows(load(pull() + [{"t": 11000, "e": "cast", "s": OOZE_A, "sp": 69839, "tgt": 0, "ct": 4000}]))
        self.assertEqual([row["beside"] for row in rows], [None, None])
        self.assertAlmostEqual(rf.birth_rows(load(pull()))[1]["beside"], 30.0 * 2 ** 0.5)

    def test_shields_up_beside_the_birth(self):
        records = pull() + [snap(9000, MEND), aura(9000, ARCANE, 45438), aura(19000, ARCANE, 45438, removed=True),
                            aura(9000, STRIKE, 19263), aura(9200, BULWARK, 10278), aura(9400, BULWARK, 10278, True)]
        rows = rf.birth_rows(load(records))
        self.assertEqual([row["shielded"] for row in rows], [[(ARCANE, 45438)], []])
        text = printed(rf.show_births, load(records))
        self.assertIn("1 killed; 1 with a shield up within 10 yd; ", text)
        self.assertIn("kiter Aegis 3 yd  shielded Arcane Ice Block\n", text)

    def test_no_swing_inside_the_window(self):
        records = [rec for rec in pull() if not (rec.get("e") == "dmg" and rec["s"] == OOZE_A)]
        self.assertEqual(rf.birth_rows(load(records))[0]["victim"], 0)


class VileGas(unittest.TestCase):
    def test_rows_count_who_stood_out_and_who_it_hit(self):
        rows = rf.gas_rows(load(pull()))
        self.assertEqual([(row["t"], row["out"], row["hit"]) for row in rows],
                         [(15000, 3, 2), (35000, 3, 1), (40000, 3, 0)])

    def test_deaths_to_gas_and_to_his_melee_on_a_confused_tank(self):
        self.assertEqual(rf.gas_deaths(load(pull())), (1, 1))

    def test_section_marks_humans_and_short_casts(self):
        text = printed(rf.show_vilegas, load(pull()))
        self.assertIn("  3 cast(s), 3 with fewer than 8 beyond 14.5 yd of him, 1 hitting more than one, 0 while "
                      "explosion marks flew; 1 gas death(s), 1 killed by his melee while a tank was confused\n", text)
        self.assertIn("     0:35.000  Arkos (human) ranged      out  3  hit 1  short\n", text)
        self.assertIn("  by victim: Arcane 2, Arkos 1\n", text)

    def test_rows_tag_casts_under_explosion_marks_and_the_deaths_after_them(self):
        text = printed(rf.show_vilegas, load(burst_pull()))
        self.assertIn(", 1 while explosion marks flew;", text)
        self.assertIn("     0:15.000  Arcane ranged             out  3  hit 2  short  marks  died 1\n", text)
        self.assertIn("     0:40.000  Arcane ranged             out  4  hit 0  short  died 1\n", text)

    def test_ten_man_needs_three(self):
        text = printed(rf.show_vilegas, load(pull(diff=2)))
        self.assertIn("  3 cast(s), 0 with fewer than 3 beyond 14.5 yd", text)
        self.assertNotIn("short", text)

    def test_normal_mode_has_none(self):
        self.assertIn("normal mode: Putricide casts no Vile Gas on Rotface",
                      printed(rf.show_vilegas, load(pull(diff=1))))


class Bursts(unittest.TestCase):
    def test_rows_count_melee_beyond_his_pick_range_and_their_mark_dodges(self):
        rows = rf.burst_rows(load(burst_pull()))
        self.assertEqual([(row["t"], round(row["yards"]), row["out"], dict(row["dodges"])) for row in rows],
                         [(12000, 30, [(1, 1), (1, 1)], {"mark in": 1})])

    def test_section(self):
        self.assertEqual(printed(rf.show_bursts, load(burst_pull())), (
            "BURSTS\n"
            "  1 explosion(s); melee beyond 14.5 yd of him 2 s / 6 s after the marks: 1/1, 1/1\n"
            "     0:12.000  ooze 30 yd from him  melee out 1/1, 1/1  dodges: mark in 1\n"))

    def test_none_cast(self):
        self.assertIn("  no Unstable Ooze Explosion cast\n", printed(rf.show_bursts, load(pull())))


def tank_snap(when: int, target: int) -> dict:
    units = [[ROTFACE, 0.0, 0.0, 0.0, 0.0, 80.0, 0.0, target, 0, 0, 0, 0]]
    units += [[guid, x, y, 0.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0] for guid, x, y in SPOTS]
    return {"t": when, "e": "snap", "hz": [], "u": units}


def swap_pull() -> list[dict]:
    return pull()[:3] + [
        note(100, 0, "rf.kiter", "0"), note(200, 0, "rf.kiter", str(AEGIS)), note(2000, 0, "rf.kiter", str(BULWARK)),
        tank_snap(0, BULWARK), tank_snap(2000, AEGIS), tank_snap(12000, STRIKE), tank_snap(14000, AEGIS),
        tank_snap(20000, AEGIS), {"t": 20000, "e": "end", "out": "kill"}]


def taker_pull() -> list[dict]:
    return pull()[:3] + [
        note(100, 0, "rf.kiter", str(AEGIS)), note(100, 0, "rf.taker", "0"), note(12000, 0, "rf.taker", str(AEGIS)),
        note(12200, 0, "rf.kiter", str(STRIKE)),
        tank_snap(0, BULWARK), tank_snap(9000, BULWARK), tank_snap(10000, STRIKE), tank_snap(13000, STRIKE),
        tank_snap(14000, AEGIS), tank_snap(20000, AEGIS), {"t": 20000, "e": "end", "out": "kill"}]


class Tanks(unittest.TestCase):
    def test_taker_rows_time_the_lost_hold_and_the_take(self):
        self.assertEqual(rf.taker_rows(load(taker_pull())),
                         [{"taker": AEGIS, "start": 12000, "stop": 20000, "lost": 10000, "held": 14000}])

    def test_no_taker_named_no_rows(self):
        self.assertEqual(rf.taker_rows(load(swap_pull())), [])

    def test_section_names_the_taker(self):
        self.assertIn("  taker Aegis at 0:12.000 for 8.0 s (off the tanks since 0:10.000), held him at 0:14.000\n",
                      printed(rf.show_tanks, load(taker_pull())))

    def test_rows_time_the_opening_tank_kiting_and_the_spans_on_others(self):
        rows = rf.tank_rows(load(swap_pull()))
        self.assertEqual(rows["held"], {BULWARK: 2000, AEGIS: 16000, STRIKE: 2000})
        self.assertEqual((rows["opener"], rows["kited"], rows["spans"]), (BULWARK, 18000, [(12000, 14000, STRIKE)]))

    def test_the_main_tank_holding_never_kited(self):
        rows = rf.tank_rows(load(pull()))
        self.assertEqual((rows["opener"], rows["kited"], rows["spans"]), (BULWARK, 0, []))

    def test_section(self):
        self.assertEqual(printed(rf.show_tanks, load(swap_pull())), (
            "TANKS\n"
            "  his time: Aegis (tank) 80.0%, Bulwark (tank) 10.0%, Strike (melee) 10.0%\n"
            "  opened on Bulwark, who kited 0:18.000 of it while another tank lived\n"
            "  1 span(s) on others past 0:10.000, 2.0 s\n"
            "     0:12.000  Strike (melee)            2.0 s\n"))


def kiter_death_pull() -> list[dict]:
    return pull() + [
        note(46000, AEGIS, "rf.dodge", "spray move 3"), note(46500, AEGIS, "rf.dodge", "hold"),
        note(47000, AEGIS, "rf.bigooze", f"pickup {OOZE_B}"),
        {"t": 49000, "e": "dmg", "s": OOZE_A, "d": AEGIS, "sp": 0, "a": 40000},
        death(50000, AEGIS, OOZE_A, 0, 40000)]


class KiterDeaths(unittest.TestCase):
    def test_rows_count_the_oozes_on_it_and_their_damage(self):
        rows = rf.kiter_death_rows(load(kiter_death_pull()))
        self.assertEqual([(row["t"], row["kiter"], row["on"], row["alive"], row["damage"], row["steps"])
                          for row in rows],
                         [(50000, AEGIS, 2, 2, 40000, [(46000, "spray move 3"), (47000, "pickup")])])

    def test_deaths_of_others_are_no_kiter_deaths(self):
        self.assertEqual(rf.kiter_death_rows(load(pull())), [])
        self.assertIn("  no kiter died\n", printed(rf.show_kiter_deaths, load(pull())))

    def test_section(self):
        self.assertEqual(printed(rf.show_kiter_deaths, load(kiter_death_pull())), (
            "KITER DEATHS\n"
            "  1 kiter death(s): tank 1\n"
            "     0:50.000  Aegis (tank)          Big Oozes on it 2 of 2, 40k from them in 10 s; "
            "0:46.000 spray move 3, 0:47.000 pickup\n"))


class Cheats(unittest.TestCase):
    def test_own_keys_only_and_the_rest_counted(self):
        self.assertEqual(printed(rf.show_cheats, load(pull())), (
            "CHEATS\n"
            "  rf.spitefulfury  3 use(s) from 0:25.000\n"
            "    by  Aegis 3\n"
            "    on  self\n"
            "  1 use(s) under other encounters' keys: icecrown_citadel.py --cheats\n"))


INFECTED = 73023
HEROISM = 32182
BARKSKIN = 22812


def with_classes(records: list[dict], classes: dict[int, int]) -> list[dict]:
    for member in records[0]["roster"]:
        member["c"] = classes.get(member["g"], 1)
    return records


def clear_snap(when: int, moved: dict[int, tuple[float, float]] | None = None) -> dict:
    spots ={ROTFACE: (0.0, 0.0), ARCANE: (30.0, 0.0), AEGIS: (31.0, 0.0), MEND: (10.0, 0.0), BULWARK: (3.0, 0.0),
             STRIKE: (2.0, 2.0), ARKOS: (0.0, -20.0), **(moved or {})}
    return {"t": when, "e": "snap", "hz": [],
            "u": [[guid, x, y, 0.0, 0.0, 100.0, 0.0, BULWARK if guid == ROTFACE else 0, 0, 0, 0, 0]
                  for guid, (x, y) in spots.items()]}


def cure(when: int, carrier: int) -> dict:
    return {"t": when, "e": "cast", "s": MEND, "sp": 4987, "tgt": carrier}


def first_pull(strike_cured: bool = False) -> list[dict]:
    records = pull() + [clear_snap(5000), aura(2000, ARCANE, INFECTED), cure(6000, ARCANE),
                        aura(6100, ARCANE, INFECTED, removed=True), aura(7700, STRIKE, INFECTED),
                        aura(9500, STRIKE, INFECTED, removed=True), aura(12000, ARKOS, INFECTED),
                        aura(13000, ARKOS, INFECTED, removed=True)]
    return records + [cure(9400, STRIKE)] if strike_cured else records


def kite_snap(when: int, x: float, ooze_on: int) -> dict:
    units = [[ROTFACE, 0.0, 0.0, 0.0, 0.0, 80.0, 0.0, BULWARK, 0, 0, 0, 0],
             [OOZE_A, x - 8.0, 0.0, 0.0, 0.0, 100.0, 0.0, ooze_on, 1, 0, 0, 0],
             [AEGIS, x, 0.0, 0.0, 0.0, 100.0, 0.0, 0, 1, 0, 0, 0],
             [MEND, 10.0, 0.0, 0.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0]]
    return {"t": when, "e": "snap", "hz": [], "u": units}


def wade_pull(speed: float, ooze_on: int = AEGIS, duty: str = "kite") -> list[dict]:
    records = with_classes(pull(), {MEND: 2}) + [aura(20000, AEGIS, 71588), aura(30000, AEGIS, 71588, removed=True),
                                                 note(19000, AEGIS, "rf.bigooze", f"{duty} {OOZE_A}")]
    return records + [kite_snap(when, 30.0 + (when - 20000) / 1000.0 * speed, ooze_on)
                      for when in range(20000, 26001, 500)]


class Guide(unittest.TestCase):
    def test_lust_wants_the_first_cast_4_to_8_s_in(self):
        self.assertEqual(rf.guide_lust(load(pull())), ("no shaman in the raid", None))
        shaman = with_classes(pull(), {STRIKE: 7})
        self.assertEqual(rf.guide_lust(load(shaman)), ("no Heroism or Bloodlust cast", False))
        cast = {"t": 5200, "e": "cast", "s": STRIKE, "sp": HEROISM}
        self.assertEqual(rf.guide_lust(load(shaman + [cast])), ("Heroism at 5.2 s", True))
        early = {**cast, "t": 2000}
        self.assertEqual(rf.guide_lust(load(shaman + [early, cast])), ("Heroism at 2.0 s", False))

    def test_healers_out_needs_three_and_reads_positions(self):
        self.assertEqual(rf.guide_healers_out(load(pull()))[1], None)
        records = pull() + [clear_snap(5000)]
        records[0]["roster"] += [{"g": 7307, "n": "Hymn", "r": "heal", "c": 5, "h": 0},
                                 {"g": 7308, "n": "Psalm", "r": "heal", "c": 5, "h": 0}]
        self.assertEqual(rf.guide_healers_out(load(records)),
                         ("3 healers, 0% of the bots' samples beyond 14.5 yd of him", False))
        for rec in records:
            for row in rec.get("u", []) if rec.get("e") == "snap" and rec["t"] >= 12000 else []:
                if row[0] == MEND:
                    row[1] = 20.0
        self.assertEqual(rf.guide_healers_out(load(records)),
                         ("3 healers, 40% of the bots' samples beyond 14.5 yd of him", False))
        records += [clear_snap(14000, {MEND: (20.0, 0.0)}), clear_snap(15000, {MEND: (20.0, 0.0)})]
        self.assertEqual(rf.guide_healers_out(load(records)),
                         ("3 healers, 57% of the bots' samples beyond 14.5 yd of him", False))
        records.append(clear_snap(16000, {MEND: (20.0, 0.0)}))
        self.assertTrue(rf.guide_healers_out(load(records))[1])

    def test_a_human_healer_counts_toward_three_but_is_not_sampled(self):
        records = pull() + [clear_snap(5000)]
        records[0]["roster"] += [{"g": 7307, "n": "Hymn", "r": "heal", "c": 5, "h": 0},
                                 {"g": 7308, "n": "Psalm", "r": "heal", "c": 5, "h": 0}]
        for member in records[0]["roster"]:
            if member["g"] == MEND:
                member["h"] = 1
        self.assertEqual(rf.guide_healers_out(load(records)), ("no bot healer sampled", None))

    def test_first_infections_skip_one_landing_with_oozes_up(self):
        rows = rf.first_cure_rows(load(first_pull()))
        self.assertEqual([(row["t"], row["player"], row["how"], row["after"]) for row in rows],
                         [(2000, ARCANE, "away", 4000), (7700, STRIKE, "lapsed", None)])

    def test_a_first_infection_landing_as_another_ends_joins_it(self):
        records = [rec for rec in first_pull() if not (rec.get("d") == STRIKE and rec["t"] == 7700)]
        records.append(aura(7000, STRIKE, INFECTED))
        rows = rf.first_cure_rows(load(records))
        self.assertEqual([(row["player"], row["how"]) for row in rows], [(ARCANE, "away"), (STRIKE, "joined")])

    def test_first_infections_ended_by_the_kill_or_a_death_are_left_out(self):
        records = first_pull() + [death(9500, STRIKE, ROTFACE, 0, 30000)]
        self.assertEqual([row["player"] for row in rf.first_cure_rows(load(records))], [ARCANE])
        late = first_pull() + [clear_snap(57000), aura(58000, MEND, INFECTED)]
        self.assertNotIn(MEND, [row["player"] for row in rf.first_cure_rows(load(late))])
        late.append(aura(59000, MEND, INFECTED, removed=True))
        self.assertIn(MEND, [row["player"] for row in rf.first_cure_rows(load(late))])

    def test_an_infection_the_kill_removes_before_the_end_record_is_left_out(self):
        records = first_pull() + [clear_snap(57000), aura(58000, MEND, INFECTED),
                                  aura(59700, MEND, INFECTED, removed=True)]
        self.assertNotIn(MEND, [row["player"] for row in rf.first_cure_rows(load(records))])
        expired = records[:-1] + [{**aura(59700, MEND, INFECTED, removed=True), "dur": 0}]
        self.assertIn(MEND, [row["player"] for row in rf.first_cure_rows(load(expired))])

    def test_a_cure_beside_others_is_near(self):
        rows = rf.first_cure_rows(load(first_pull(strike_cured=True)))
        self.assertEqual(rows[1]["how"], "near")
        self.assertAlmostEqual(rows[1]["nearest"], math.dist((2.0, 2.0), (3.0, 0.0)))

    def test_a_second_infection_before_the_end_joins_the_first(self):
        records = first_pull() + [aura(8000, MEND, INFECTED), aura(8500, MEND, INFECTED, removed=True)]
        rows = rf.first_cure_rows(load(records))
        self.assertEqual([(row["player"], row["how"]) for row in rows], [(ARCANE, "away"), (STRIKE, "joined")])
        self.assertEqual(rf.guide_first_cure(load(records)), (
            "1 first infection(s): cured away 1, cured near others 0, lapsed 0, median 4.0 s to the cure; "
            "1 joined by a second, 0 unseen", True))

    def test_a_cure_is_judged_on_the_snapshot_nearest_it(self):
        records = first_pull() + [clear_snap(5900, {MEND: (25.0, 0.0)})]
        self.assertEqual(rf.first_cure_rows(load(records))[0]["how"], "near")
        records.append(clear_snap(6050, {MEND: (15.0, 0.0)}))
        self.assertEqual(rf.first_cure_rows(load(records))[0]["how"], "away")

    def test_a_cure_on_a_carrier_missing_from_the_snapshot_is_unseen(self):
        records = first_pull()
        clear = next(rec for rec in records if rec.get("e") == "snap" and rec["t"] == 5000)
        clear["u"] = [row for row in clear["u"] if row[0] != ARCANE]
        self.assertEqual(rf.first_cure_rows(load(records))[0]["how"], "unseen")

    def test_first_cure_line(self):
        self.assertEqual(rf.guide_first_cure(load(first_pull())), (
            "2 first infection(s): cured away 1, cured near others 0, lapsed 1, median 4.0 s to the cure; "
            "0 joined by a second, 0 unseen", False))
        self.assertEqual(rf.guide_first_cure(load(pull()))[1], None)

    def test_kite_counts_swings_on_the_kiter_past_the_opening(self):
        swing = {"e": "dmg", "s": OOZE_A, "d": AEGIS, "sp": 0, "a": 30000}
        records = pull() + [{**swing, "t": 20000}, {**swing, "t": 22000}, {**swing, "t": 24000},
                            {**swing, "t": 25000, "d": MEND}, {**swing, "t": 26000, "a": 0}]
        self.assertEqual(rf.kiter_swings(load(records)), (3, 2))
        self.assertEqual(rf.guide_kite(load(records)), (
            "3 Big Ooze swing(s) on the kiter past the opening ones, 1.5 per Big Ooze (2 born)", True))
        records += [{**swing, "t": 27000}, {**swing, "t": 28000}]
        self.assertFalse(rf.guide_kite(load(records))[1])

    def test_sacrifice_covers_an_explosion_a_paladin_lived_through(self):
        records = with_classes(burst_pull(), {BULWARK: 2})
        self.assertEqual(rf.guide_sacrifice(load(records)), ("Divine Sacrifice on 0 of 1 explosion(s)", False))
        records.append({"t": 15500, "e": "cast", "s": BULWARK, "sp": 64205})
        self.assertEqual(rf.guide_sacrifice(load(records)), ("Divine Sacrifice on 1 of 1 explosion(s)", True))
        self.assertIsNone(rf.guide_sacrifice(load(with_classes(burst_pull(), {})))[1])

    def test_sacrifice_skips_an_explosion_past_the_kill_or_a_paladin_gassed_through_its_window(self):
        records = with_classes(burst_pull(), {BULWARK: 2})
        late = [{**rec, "t": 57000} if rec.get("sp") == 69839 else rec for rec in records]
        self.assertIsNone(rf.guide_sacrifice(load(late))[1])
        gassed = records + [aura(13000, BULWARK, 69248), aura(16500, BULWARK, 69248, removed=True)]
        self.assertIsNone(rf.guide_sacrifice(load(gassed))[1])
        freed = records + [aura(13000, BULWARK, 69248), aura(14000, BULWARK, 69248, removed=True)]
        self.assertEqual(rf.guide_sacrifice(load(freed)), ("Divine Sacrifice on 0 of 1 explosion(s)", False))

    def test_sacrifice_skips_an_explosion_no_paladin_has_it_ready_for(self):
        second = {"t": 50000, "e": "cast", "s": OOZE_B, "sp": 69839, "tgt": 0, "ct": 4000}
        first = {"t": 15500, "e": "cast", "s": BULWARK, "sp": 64205}
        alone = with_classes(burst_pull(), {BULWARK: 2}) + [second, first]
        self.assertEqual(rf.guide_sacrifice(load(alone)), ("Divine Sacrifice on 1 of 1 explosion(s)", True))
        pair = with_classes(burst_pull(), {BULWARK: 2, MEND: 2}) + [second, first]
        self.assertEqual(rf.guide_sacrifice(load(pair)), ("Divine Sacrifice on 1 of 2 explosion(s)", False))
        pair.append({"t": 53500, "e": "cast", "s": MEND, "sp": 64205})
        self.assertEqual(rf.guide_sacrifice(load(pair)), ("Divine Sacrifice on 2 of 2 explosion(s)", True))
        soon = with_classes(burst_pull(), {BULWARK: 2, MEND: 2}) + [{**second, "t": 30000}, first]
        self.assertEqual(rf.guide_sacrifice(load(soon)), ("Divine Sacrifice on 1 of 1 explosion(s)", True))

    def test_infected_defensive_counts_classes_that_have_one(self):
        records = with_classes(first_pull(), {ARCANE: 11, ARKOS: 6})
        self.assertEqual(rf.guide_infected_defensive(load(records)),
                         ("a defensive on 0 of 1 infection(s) that had one", False))
        records.append({"t": 2500, "e": "cast", "s": ARCANE, "sp": BARKSKIN})
        self.assertEqual(rf.guide_infected_defensive(load(records)),
                         ("a defensive on 1 of 1 infection(s) that had one", True))
        self.assertIsNone(rf.guide_infected_defensive(load(pull()))[1])

    def test_infected_defensive_skips_an_infection_a_minute_after_a_press(self):
        records = with_classes(first_pull(), {ARCANE: 11}) + [{"t": 2500, "e": "cast", "s": ARCANE, "sp": BARKSKIN}]
        records += [aura(30000, ARCANE, INFECTED), aura(32000, ARCANE, INFECTED, removed=True)]
        self.assertEqual(rf.guide_infected_defensive(load(records)),
                         ("a defensive on 1 of 1 infection(s) that had one", True))
        records += [aura(70000, ARCANE, INFECTED), aura(72000, ARCANE, INFECTED, removed=True)]
        self.assertEqual(rf.guide_infected_defensive(load(records)),
                         ("a defensive on 1 of 2 infection(s) that had one", False))

    def test_infected_defensive_skips_a_carrier_confused_through_the_press_window(self):
        records = with_classes(first_pull(), {ARCANE: 11}) + [aura(1500, ARCANE, rf.GAS_CONFUSE)]
        partly = records + [aura(3000, ARCANE, rf.GAS_CONFUSE, removed=True)]
        self.assertEqual(rf.guide_infected_defensive(load(partly)),
                         ("a defensive on 0 of 1 infection(s) that had one", False))
        through = records + [aura(6000, ARCANE, rf.GAS_CONFUSE, removed=True)]
        self.assertIsNone(rf.guide_infected_defensive(load(through))[1])

    def test_infected_defensive_skips_an_infection_the_kill_ends_inside_the_press_window(self):
        records = with_classes(pull(), {ARCANE: 11}) + [aura(58000, ARCANE, INFECTED),
                                                        aura(59700, ARCANE, INFECTED, removed=True)]
        self.assertIsNone(rf.guide_infected_defensive(load(records))[1])
        early = with_classes(pull(), {ARCANE: 11}) + [aura(56000, ARCANE, INFECTED),
                                                      aura(59700, ARCANE, INFECTED, removed=True)]
        self.assertEqual(rf.guide_infected_defensive(load(early)),
                         ("a defensive on 0 of 1 infection(s) that had one", False))

    def test_merge_counts_infections_ending_beside_a_live_big_ooze(self):
        records = pull() + [aura(10000, ARCANE, INFECTED), aura(12500, ARCANE, INFECTED, removed=True),
                            aura(10000, AEGIS, INFECTED), aura(12500, AEGIS, INFECTED, removed=True),
                            aura(2000, ARKOS, INFECTED), aura(4000, ARKOS, INFECTED, removed=True),
                            aura(20000, STRIKE, INFECTED), aura(25000, STRIKE, INFECTED, removed=True)]
        rows = rf.merge_rows(load(records))
        self.assertEqual([(row["player"], round(row["gap"])) for row in rows], [(AEGIS, 3), (ARCANE, 10)])
        self.assertEqual(rf.guide_merge(load(records)), (
            "1 of 2 infection(s) ending while a Big Ooze lived ended within 8 yd of one", False))
        self.assertIsNone(rf.guide_merge(load(pull()))[1])
        late = [rec for rec in records if not (rec.get("e") == "death" and rec["g"] == ARCANE)]
        late = [{**rec, "t": 59800} if rec.get("d") == ARCANE and rec.get("sp") == INFECTED and rec.get("r") else rec
                for rec in late] + [snap(59500, AEGIS, AEGIS)]
        self.assertEqual([row["player"] for row in rf.merge_rows(load(late))], [AEGIS])
        expired = [{**rec, "dur": 0} if rec.get("t") == 59800 else rec for rec in late]
        self.assertEqual([row["player"] for row in rf.merge_rows(load(expired))], [AEGIS, ARCANE])

    def test_merge_skips_a_carrier_confused_through_the_last_seconds(self):
        records = pull() + [aura(10000, ARCANE, INFECTED), aura(12500, ARCANE, INFECTED, removed=True)]
        late = records + [aura(10500, ARCANE, rf.GAS_CONFUSE), aura(13000, ARCANE, rf.GAS_CONFUSE, removed=True)]
        self.assertEqual([row["player"] for row in rf.merge_rows(load(late))], [ARCANE])
        through = records + [aura(9500, ARCANE, rf.GAS_CONFUSE), aura(13000, ARCANE, rf.GAS_CONFUSE, removed=True)]
        self.assertEqual(rf.merge_rows(load(through)), [])

    def test_nitro_sorts_casts_by_walk(self):
        boots = {"e": "cast", "sp": 54861}
        records = pull() + [aura(10000, ARCANE, INFECTED), aura(12500, ARCANE, INFECTED, removed=True),
                            {**boots, "t": 11000, "s": ARCANE}, {**boots, "t": 15000, "s": AEGIS}]
        self.assertEqual(rf.nitro_rows(load(records)), [(11000, ARCANE, "carrier"), (15000, AEGIS, "kiter")])
        self.assertEqual(rf.guide_nitro(load(records)), ("2 used: carrier 1, kiter 1", True))
        records.append({**boots, "t": 20000, "s": MEND})
        self.assertEqual(rf.guide_nitro(load(records)), ("3 used: carrier 1, kiter 1, other 1", False))
        self.assertEqual(rf.guide_nitro(load(pull())), ("0 used", True))

    def test_carrier_freedom_wants_a_hand_on_a_flooded_carrier_a_paladin_reaches(self):
        records = with_classes(pull(), {MEND: 2}) + [aura(10000, ARCANE, INFECTED), aura(12200, ARCANE, 71588),
                                                     aura(14000, ARCANE, INFECTED, removed=True)]
        self.assertEqual(rf.carrier_freedom_rows(load(records)), [{"t": 12200, "player": ARCANE, "freed": None}])
        self.assertEqual(rf.guide_carrier_freedom(load(records)),
                         ("Hand of Freedom on 0 of 1 slowed carrier(s)", False))
        records.append(aura(13000, ARCANE, 1044))
        self.assertEqual(rf.guide_carrier_freedom(load(records)),
                         ("Hand of Freedom on 1 of 1 slowed carrier(s)", True))
        alone = with_classes(pull(), {}) + records[len(pull()):]
        self.assertIsNone(rf.guide_carrier_freedom(load(alone))[1])

    def test_carrier_freedom_skips_a_slow_gone_within_a_second_unless_a_hand_took_it(self):
        records = with_classes(pull(), {MEND: 2}) + [aura(10000, ARCANE, INFECTED), aura(12200, ARCANE, 71588),
                                                     aura(12500, ARCANE, 71588, removed=True),
                                                     aura(14000, ARCANE, INFECTED, removed=True)]
        self.assertEqual(rf.carrier_freedom_rows(load(records)), [])
        records.append(aura(12400, ARCANE, 1044))
        self.assertEqual(rf.carrier_freedom_rows(load(records)), [{"t": 12200, "player": ARCANE, "freed": 12400}])

    def test_carrier_freedom_skips_a_slow_the_infection_outlasts_by_under_a_second(self):
        records = with_classes(pull(), {MEND: 2}) + [aura(10000, ARCANE, INFECTED), aura(12200, ARCANE, 71588),
                                                     aura(12500, ARCANE, INFECTED, removed=True)]
        self.assertEqual(rf.carrier_freedom_rows(load(records)), [])

    def test_carrier_freedom_skips_a_carrier_whose_paladins_wait_on_their_hand(self):
        records = with_classes(pull(), {MEND: 2}) + [aura(10000, ARCANE, INFECTED), aura(12200, ARCANE, 71588),
                                                     aura(14000, ARCANE, INFECTED, removed=True)]
        spent = records + [{"t": 1000, "e": "cast", "s": MEND, "sp": rf.HAND_OF_FREEDOM}]
        self.assertEqual(rf.carrier_freedom_rows(load(spent)), [])
        after = records + [{"t": 13000, "e": "cast", "s": MEND, "sp": rf.HAND_OF_FREEDOM}]
        self.assertEqual(rf.carrier_freedom_rows(load(after)), [{"t": 12200, "player": ARCANE, "freed": None}])

    def test_carrier_freedom_counts_a_human_carrier(self):
        records = with_classes(pull(), {MEND: 2}) + [aura(10000, ARKOS, INFECTED), aura(12200, ARKOS, 71588),
                                                     aura(14000, ARKOS, INFECTED, removed=True)]
        self.assertEqual(rf.carrier_freedom_rows(load(records)), [{"t": 12200, "player": ARKOS, "freed": None}])

    def test_carrier_freedom_ends_once_the_carrier_reaches_the_ooze(self):
        records = with_classes(pull(), {MEND: 2}) + [aura(10000, ARCANE, INFECTED), aura(12200, ARCANE, 71588),
                                                     aura(14000, ARCANE, INFECTED, removed=True)]
        touch = snap(12600, AEGIS)
        next(row for row in touch["u"] if row[0] == ARCANE)[1] = 26.0
        self.assertEqual(rf.carrier_freedom_rows(load(records + [touch])), [])

    def test_kiter_freedom_wants_a_hand_on_a_near_rooted_kiter(self):
        records = wade_pull(1.0)
        self.assertEqual(rf.kiter_freedom_rows(load(records)), [{"t": 22000, "kiter": AEGIS, "freed": None}])
        self.assertEqual(rf.guide_kiter_freedom(load(records)),
                         ("Hand of Freedom on 0 of 1 near-rooted kiter slow(s)", False))
        records.append(aura(25000, AEGIS, rf.HAND_OF_FREEDOM))
        self.assertEqual(rf.guide_kiter_freedom(load(records)),
                         ("Hand of Freedom on 1 of 1 near-rooted kiter slow(s)", True))

    def test_kiter_freedom_skips_a_kiter_still_walking_or_no_walker_ready(self):
        self.assertEqual(rf.kiter_freedom_rows(load(wade_pull(5.0))), [])
        tank_only = with_classes(wade_pull(1.0), {BULWARK: 2})
        self.assertEqual(rf.kiter_freedom_rows(load(tank_only)), [])
        spent = wade_pull(1.0) + [{"t": 5000, "e": "cast", "s": MEND, "sp": rf.HAND_OF_FREEDOM}]
        self.assertEqual(rf.kiter_freedom_rows(load(spent)), [])
        brief = [rec for rec in wade_pull(1.0)
                 if not (rec.get("d") == AEGIS and rec.get("sp") == 71588 and rec.get("r"))]
        brief.append(aura(22500, AEGIS, 71588, removed=True))
        self.assertEqual(rf.kiter_freedom_rows(load(brief)), [])

    def test_kiter_freedom_skips_a_kiter_no_big_ooze_is_on(self):
        self.assertEqual(rf.kiter_freedom_rows(load(wade_pull(1.0, ooze_on=MEND))), [])

    def test_kiter_freedom_skips_a_kiter_standing_for_its_own_merge(self):
        self.assertEqual(rf.kiter_freedom_rows(load(wade_pull(1.0, duty="hold"))), [])
        self.assertEqual(len(rf.kiter_freedom_rows(load(wade_pull(1.0, duty="wade")))), 1)

    def test_section_states_each_rule_and_stays_out_of_the_summary(self):
        text = printed(rf.show_guide, load(pull()))
        self.assertTrue(text.startswith("GUIDE\n  lust                n/a   no shaman in the raid  (pass: "))
        self.assertEqual(text.count("(pass: "), len(rf.GUIDE))
        self.assertNotIn("guide", rf.SUMMARY)


class Banner(unittest.TestCase):
    def test_normal_mode_does_not_miss_the_heroic_probes(self):
        records = [rec for rec in pull(diff=1) if rec.get("k") != "rf.vilegas"]
        self.assertNotIn("rf.vilegas", rf.missing_probes(load(records)))

    def test_heroic_names_them(self):
        records = [rec for rec in pull() if rec.get("k") != "rf.vilegas"]
        self.assertIn("rf.vilegas", rf.missing_probes(load(records)))

    def test_every_probe_the_pull_writes_counts(self):
        gone = rf.missing_probes(load(pull()))
        for key in ("rf.target", "rf.kiter", "rf.bigooze", "rf.carrier", "rf.dispel", "rf.place", "rf.flood",
                    "rf.oozespot", "rf.dodge", "rf.vilegas", "rf.freedom", "rf.curewalk"):
            self.assertNotIn(key, gone)


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_raid(self):
        trace = Trace(FULL_V14)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            rf.show_banner(trace)
            for _, _, section in rf.SECTIONS:
                section(trace)
        self.assertIn("not an Icecrown Citadel trace", out.getvalue())
        self.assertEqual(out.getvalue().count("not a Rotface pull"), len(rf.SECTIONS))


if __name__ == "__main__":
    unittest.main()

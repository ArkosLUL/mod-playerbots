"""Tests for the Naxxramas readers.

    python -m unittest discover -s tools/botobs/tests

Synthetic pulls pin what each section reads, and the shared fixture shows every reader refuses another boss's
trace rather than raising.
"""
from __future__ import annotations

import contextlib
import importlib
import io
import json
import pathlib
import sys
import tempfile
import unittest
from unittest import mock

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import naxxramas  # noqa: E402
from raidobs.encounter import NAXX_PREFIXES  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL = BOTOBS / "fixtures" / "full-v14.ndjson"
READERS = {slug: importlib.import_module(f"bosses.{slug.replace('-', '_')}") for slug in set(NAXX_PREFIXES.values())}

DECIMATE = 28375
BOSS = 4294968700
SECOND = 4294968701
UNDERSTUDY = 4294968702
TANK = 8101
OFFTANK = 8102
MAGE = 8103
PRIEST = 8104


def note(when: int, key: str, value, guid: int = TANK) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": str(value)}


def aura(when: int, guid: int, spell: int, gone: bool = False) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": BOSS, "sp": spell, **({"r": 1} if gone else {})}


def places(when: int, **spots: tuple[int, float, float]) -> dict:
    return {"t": when, "e": "snap", "hz": [], "u": [
        [guid, x, y, 287.0, 0.0, 90.0, 0, 0, 0, 0, 0, 0, 0, 0] for guid, x, y in spots.values()]}


def unit(guid: int, entry: int, name: str) -> dict:
    return {"t": 0, "e": "unit", "g": guid, "en": entry, "n": name}


def snap(when: int, *targets: tuple[int, int]) -> dict:
    return {"t": when, "e": "snap", "hz": [], "u": [
        [guid, 0.0, 0.0, 80.0, 0.0, 90.0, 0, target, 0, 0, 0, 0, 0, 0] for guid, target in targets]}


def death(when: int, guid: int, spell: int) -> dict:
    return {"t": when, "e": "death", "g": guid, "killer": BOSS, "blow": [BOSS, 9000],
            "rewind": [[when - 10, BOSS, spell, 9000, 0]], "cause": "combat"}


def pull(boss: str, name: str, extra: list[dict]) -> Trace:
    records = [
        {"e": "hdr", "v": 20, "ts": 1792000000000, "map": 533, "inst": 9, "diff": 1, "boss": boss,
         "cfg": {"cheats": ""},
         "roster": [{"g": TANK, "n": "Bulwark", "r": "tank", "c": 1, "h": 0},
                    {"g": OFFTANK, "n": "Aegis", "r": "tank", "c": 2, "h": 0},
                    {"g": MAGE, "n": "Frost", "r": "ranged", "c": 8, "h": 0},
                    {"g": PRIEST, "n": "Mend", "r": "heal", "c": 5, "h": 0}]},
        {"t": 0, "e": "pull", "boss": boss, "src": "bossstate"},
        {"t": 0, "e": "unit", "g": BOSS, "en": 1, "n": name, "b": 1},
        {"t": 0, "e": "spell", "sp": DECIMATE, "n": "Decimate"},
        *extra,
        {"t": 90000, "e": "end", "out": "wipe"},
    ]
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / f"533_9_{boss}_1792000000.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def printed(show, trace: Trace) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        show(trace)
    return out.getvalue()


class EveryReader(unittest.TestCase):
    def test_all_fifteen_have_a_reader(self):
        self.assertEqual(len(READERS), 15)

    def test_phases_and_deaths_name_the_phase(self):
        for slug, module in READERS.items():
            reader = module.READER
            if not reader.phase_key:
                continue
            values = list(reader.phases)
            trace = pull(slug, reader.title, [
                note(0, reader.phase_key, values[0]), note(40000, reader.phase_key, values[-1]),
                death(50000, MAGE, DECIMATE)])
            self.assertIn(f"phases: {reader.phases[values[0]]} 0:00.000-0:40.000, "
                          f"{reader.phases[values[-1]]} 0:40.000-1:30.000", printed(reader.show_phases, trace), slug)
            text = printed(reader.show_deaths, trace)
            self.assertIn(f"deaths: 1, the first at 0:50.000 in {reader.phases[values[-1]]} to "
                          f"{trace.spell(DECIMATE)} from {reader.title}", text, slug)
            self.assertIn("Frost (ranged)", text, slug)

    def test_a_fight_of_one_phase_says_so_and_still_names_the_blow(self):
        for slug, module in READERS.items():
            reader = module.READER
            if reader.phase_key:
                continue
            trace = pull(slug, reader.title, [death(50000, MAGE, DECIMATE), death(51000, PRIEST, DECIMATE)])
            self.assertIn(naxxramas.ONE_PHASE, printed(reader.show_phases, trace), slug)
            text = printed(reader.show_deaths, trace)
            blow = f"{trace.spell(DECIMATE)} from {reader.title}"
            self.assertIn(f"deaths: 2, the first at 0:50.000 to {blow}", text, slug)
            self.assertIn(f"{blow} x2", text, slug)

    def test_a_silent_probe_is_named_in_the_banner(self):
        for slug, module in READERS.items():
            reader = module.READER
            text = printed(reader.show_banner, pull(slug, reader.title, []))
            self.assertIn(f"{slug} 25-man normal", text, slug)
            for key in ([reader.phase_key] if reader.phase_key else []) + [key for key, _ in reader.holders]:
                self.assertIn(key, text, slug)

    def test_another_bosss_trace_reads_empty(self):
        trace = Trace(FULL)
        for slug, module in READERS.items():
            self.assertIn(f"not a {module.TITLE} pull", printed(module.READER.show_banner, trace), slug)
            for _, _, show in module.SECTIONS:
                self.assertEqual(printed(show, trace), "", slug)

    def test_every_summary_row_is_a_section(self):
        for slug, module in READERS.items():
            self.assertLessEqual(set(module.SUMMARY), {flag for flag, _, _ in module.SECTIONS}, slug)

    def test_the_command_line_prints_the_summary(self):
        for slug, module in READERS.items():
            out = io.StringIO()
            with mock.patch.object(sys, "argv", [slug, str(FULL), "--summary"]), contextlib.redirect_stdout(out):
                self.assertEqual(module.main(), 0, slug)
            self.assertIn(f"not a {module.TITLE} pull", out.getvalue(), slug)


class Holders(unittest.TestCase):
    def tanks(self, slug: str, extra: list[dict]) -> str:
        reader = READERS[slug].READER
        return printed(reader.show_tanks, pull(slug, reader.title, extra))

    def test_a_player_who_is_no_tank_is_named_with_its_time(self):
        text = self.tanks("gluth", [note(0, "gluth.holder", TANK), note(60000, "gluth.holder", MAGE),
                                    note(62000, "gluth.holder", OFFTANK)])
        self.assertIn("held Gluth: Bulwark (tank) 60.0 s, Aegis (tank) 28.0 s, Frost (ranged) 2.0 s", text)
        self.assertIn("1:00.000  on Frost (ranged) for 2.0 s", text)
        self.assertEqual(text.count("  on "), 1)

    def test_nobody_reads_as_nobody(self):
        text = self.tanks("heigan-the-unclean", [note(0, "heigan.holder", TANK), note(45000, "heigan.holder", 0)])
        self.assertIn("nobody 45.0 s", text)
        self.assertNotIn("  on ", text)

    def test_an_understudy_is_no_player(self):
        text = self.tanks("instructor-razuvious", [
            unit(UNDERSTUDY, 16803, "Death Knight Understudy"),
            note(0, "razuvious.holder", UNDERSTUDY), note(80000, "razuvious.holder", PRIEST)])
        self.assertIn("Death Knight Understudy (?) 80.0 s", text)
        self.assertEqual(text.count("  on "), 1)
        self.assertIn("1:20.000  on Mend (heal) for 10.0 s", text)

    def test_the_two_probed_horsemen_and_the_two_off_the_snapshots(self):
        thane, baron = BOSS, SECOND
        text = self.tanks("four-horsemen", [
            unit(thane, 16064, "Thane Korth'azz"), unit(baron, 30549, "Baron Rivendare"),
            note(0, "horsemen.zeliek", MAGE), note(0, "horsemen.blaumeux", PRIEST),
            *(snap(at, (thane, TANK), (baron, OFFTANK)) for at in range(0, 10001, 250))])
        self.assertIn("held Sir Zeliek: Frost (ranged) 90.0 s", text)
        self.assertIn("held Lady Blaumeux: Mend (heal) 90.0 s", text)
        self.assertIn("Thane Korth'azz, off the snapshots: Bulwark (tank) 10 s", text)
        self.assertIn("Baron Rivendare, off the snapshots: Aegis (tank) 10 s", text)

    def test_thaddius_names_who_had_each_of_the_pair(self):
        stalagg, feugen = SECOND, UNDERSTUDY
        text = self.tanks("thaddius", [
            unit(stalagg, 15929, "Stalagg"), unit(feugen, 15930, "Feugen"), note(60000, "thaddius.holder", TANK),
            *(snap(at, (stalagg, TANK if at < 6000 else OFFTANK), (feugen, OFFTANK)) for at in range(0, 10001, 250))])
        self.assertIn("held Thaddius: Bulwark (tank) 30.0 s", text)
        self.assertIn("Stalagg, off the snapshots: Bulwark (tank) 6 s, Aegis (tank) 4 s", text)
        self.assertIn("Feugen, off the snapshots: Aegis (tank) 10 s", text)

    def test_a_boss_no_probe_named(self):
        self.assertIn("held Patchwerk: no patchwerk.holder note", self.tanks("patchwerk", []))


class AnubRekhanSwarms(unittest.TestCase):
    def swarms(self, extra: list[dict]) -> str:
        module = READERS["anub-rekhan"]
        return printed(module.show_swarms, pull("anub-rekhan", module.TITLE, extra))

    def test_no_swarm_reads_as_none(self):
        self.assertEqual(self.swarms([note(0, "rekhan.phase", 1)]), "swarms: none\n")

    def test_a_swarm_names_the_lead_the_aspect_the_wall_and_who_was_hit(self):
        text = self.swarms([
            unit(BOSS, 15956, "Anub'Rekhan"),
            note(0, "rekhan.phase", 1), note(0, "rekhan.duty", "boss", TANK),
            note(40000, "rekhan.swarms", 1), note(40000, "rekhan.phase", 3), note(40100, "rekhan.pack", MAGE),
            note(40400, "rekhan.duty", "kite", TANK), note(41000, "rekhan.duty", "guard wall", OFFTANK),
            note(43000, "rekhan.phase", 2),
            places(44000, boss=(BOSS, 0.0, 0.0), tank=(TANK, 33.0, 0.0)),
            places(50000, boss=(BOSS, 0.0, 0.0), tank=(TANK, 31.0, 0.0)),
            aura(47000, PRIEST, 54022), aura(53000, PRIEST, 54022, gone=True),
            note(63000, "rekhan.phase", 1), note(63000, "rekhan.pack", 0), note(63000, "rekhan.duty", "boss", TANK),
            note(63000, "rekhan.duty", "guard", OFFTANK)])
        self.assertIn("swarms: 1", text)
        self.assertIn("1: cast 0:40.000, up 0:43.000-1:03.000", text)
        self.assertIn("tank Bulwark (tank) left 0.4 s after the cast, closest 31 yd, the swarm reaches 30", text)
        self.assertIn("Aspect of the Pack: Frost (ranged) 23 s", text)
        self.assertIn("guard tank at the wall: Aegis (tank) 22 s", text)
        self.assertIn("hit by the swarm: 1 (Mend (heal))", text)

    def test_a_swarm_nobody_answered_says_so(self):
        text = self.swarms([note(0, "rekhan.phase", 1), note(40000, "rekhan.swarms", 1),
                            note(40000, "rekhan.phase", 3), note(43000, "rekhan.phase", 2)])
        self.assertIn("up 0:43.000-1:30.000", text)
        self.assertIn("no bot tank kited him", text)
        self.assertIn("Aspect of the Pack: nobody", text)
        self.assertIn("guard tank at the wall: nobody", text)
        self.assertIn("hit by the swarm: nobody", text)


class FaerlinaEmbraces(unittest.TestCase):
    def section(self, show: str, extra: list[dict]) -> str:
        module = READERS["grand-widow-faerlina"]
        return printed(getattr(module, show), pull("grand-widow-faerlina", module.TITLE, extra))

    def test_a_mind_control_a_kill_and_a_wasted_worshipper(self):
        text = self.section("show_embraces", [
            note(0, "faerlina.phase", 1), note(0, "faerlina.worshippers", 4),
            note(5000, "faerlina.phase", 3), note(5000, "faerlina.worshippers", 3), note(35000, "faerlina.phase", 1),
            note(50000, "faerlina.priest", PRIEST), note(53000, "faerlina.embracedue", 1),
            note(56500, "faerlina.phase", 3), note(56500, "faerlina.embracedue", 0), note(56600, "faerlina.priest", 0),
            note(70000, "faerlina.phase", 2), note(70000, "faerlina.embracedue", 1),
            note(70000, "faerlina.sacrifice", BOSS), note(74000, "faerlina.phase", 3),
            note(74000, "faerlina.embracedue", 0), note(74100, "faerlina.sacrifice", 0)])
        self.assertIn("worshippers: 4 at 0:00.000, 3 at 0:05.000", text)
        self.assertIn("Embraces: 3", text)
        self.assertIn("0:05.000  before it was due, a worshipper nobody had picked", text)
        self.assertIn("0:56.500  3.5 s after it was due, mind control by Mend (heal)", text)
        self.assertIn("1:14.000  4.0 s after it was due, the raid's kill", text)
        self.assertIn("Frenzy: 1:10.000 for 4.0 s", text)

    def test_a_pull_without_any_says_so(self):
        text = self.section("show_embraces", [note(0, "faerlina.phase", 1)])
        self.assertIn("no faerlina.worshippers note", text)
        self.assertIn("Embraces: none", text)
        self.assertIn("Frenzy: never", text)

    def test_poison_counts_what_ran_out(self):
        text = self.section("show_poison", [
            aura(10000, MAGE, 54098), aura(12000, MAGE, 54098, gone=True),
            aura(10000, TANK, 54098), aura(18000, TANK, 54098, gone=True),
            aura(10000, PRIEST, 54098), aura(13000, PRIEST, 54098, gone=True)])
        self.assertEqual(text, "poison: 3 doses, 3.0 s on a player at the median, 1 ran to the end\n")
        self.assertEqual(self.section("show_poison", []), "poison: none seen\n")

    def test_rain_gives_single_stays(self):
        text = self.section("show_rain", [
            aura(10000, MAGE, 54099), aura(11500, MAGE, 54099, gone=True),
            aura(10000, TANK, 54099), aura(16000, TANK, 54099, gone=True),
            aura(20000, MAGE, 54099), aura(22000, MAGE, 54099, gone=True)])
        self.assertIn("2 stood in one, 3 stays, 2.0 s at the median; longest stays Bulwark (tank) 6.0 s, "
                      "Frost (ranged) 2.0 s, Frost (ranged) 1.5 s", text)
        self.assertIn("nobody stood in one", self.section("show_rain", []))


class SapphironFlights(unittest.TestCase):
    def section(self, show: str, extra: list[dict]) -> str:
        module = READERS["sapphiron"]
        return printed(getattr(module, show), pull("sapphiron", module.TITLE, extra))

    def test_a_flight_names_who_the_breath_found_and_who_it_killed(self):
        text = self.section("show_flights", [
            note(0, "sapphiron.phase", 1), note(45000, "sapphiron.phase", 2), note(49000, "sapphiron.phase", 3),
            note(54000, "sapphiron.blocks", 1), note(56000, "sapphiron.blocks", 2), note(56000, "sapphiron.phase", 4),
            note(56100, "sapphiron.cover", 1, TANK), note(56100, "sapphiron.cover", 1, OFFTANK),
            note(56100, "sapphiron.cover", 4, MAGE), note(56100, "sapphiron.cover", 1, PRIEST),
            note(59000, "sapphiron.cover", 3, TANK), note(60000, "sapphiron.cover", 2, OFFTANK),
            snap(65000, (TANK, 0), (OFFTANK, 0), (MAGE, 0), (PRIEST, 0)),
            note(65500, "sapphiron.phase", 5), note(65500, "sapphiron.blocks", 0),
            death(65600, TANK, 28524), death(65700, PRIEST, 28524), death(80000, MAGE, DECIMATE),
            note(69000, "sapphiron.phase", 1)])
        self.assertIn("flights: 1; 2 not covered at a breath, 2 died to one", text)
        self.assertIn("1: from 0:45.000, blocks 1 at 0:54.000, 2 at 0:56.000", text)
        self.assertIn("hide 0:56.000, breath 1:05.500; in cover after 4.0 s at the median, 4.0 s the last", text)
        self.assertIn("not covered at the breath: Bulwark (tank) attacking, Mend (heal) in his sight", text)
        self.assertIn("died to the breath: Bulwark (tank), Mend (heal)", text)

    def test_a_clean_flight_and_none_at_all(self):
        text = self.section("show_flights", [
            note(0, "sapphiron.phase", 1), note(45000, "sapphiron.phase", 2), note(56000, "sapphiron.phase", 4),
            note(56100, "sapphiron.cover", 2, TANK), snap(65000, (TANK, 0)), note(65500, "sapphiron.phase", 5)])
        self.assertIn("flights: 1; 0 not covered at a breath, 0 died to one", text)
        self.assertIn("not covered at the breath: nobody", text)
        self.assertEqual(self.section("show_flights", [note(0, "sapphiron.phase", 1)]), "flights: none\n")

    def test_drains_and_chill(self):
        text = self.section("show_drains", [
            aura(17000, MAGE, 55665), aura(18500, MAGE, 55665, gone=True),
            aura(17000, TANK, 55665), aura(29000, TANK, 55665, gone=True)])
        self.assertEqual(text, "Life Drain: 2, 6.8 s on a player at the median, 1 ran to the end\n")
        self.assertIn("Chill: 1 stood in one, 1 stays, 1.5 s at the median; longest stays Frost (ranged) 1.5 s",
                      self.section("show_chill", [aura(17000, MAGE, 55699), aura(18500, MAGE, 55699, gone=True)]))

    def test_support_names_the_aura_and_the_raid_cooldown(self):
        text = self.section("show_support", [
            note(1000, "sapphiron.aura", "frost", OFFTANK), note(55000, "sapphiron.raidsaver", OFFTANK),
            note(65000, "sapphiron.raidsaver", 0)])
        self.assertIn("Frost Resistance Aura: Aegis (tank) from 0:01.000", text)
        self.assertIn("raid cooldown in a flight: Aegis (tank) at 0:55.000", text)
        self.assertIn("no paladin", self.section("show_support", []))


class KelThuzadFight(unittest.TestCase):
    GUARDIAN = 4294968705

    def section(self, show: str, extra: list[dict]) -> str:
        module = READERS["kel-thuzad"]
        return printed(getattr(module, show), pull("kel-thuzad", module.TITLE, extra))

    @staticmethod
    def cast(when: int, caster: int, spell: int) -> dict:
        return {"t": when, "e": "cast", "s": caster, "sp": spell, "tgt": BOSS}

    @staticmethod
    def hit(when: int, guid: int, spell: int) -> dict:
        return {"t": when, "e": "dmg", "s": BOSS, "d": guid, "sp": spell, "a": 9000}

    def test_a_bolt_that_landed_names_who_was_asked(self):
        text = self.section("show_interrupts", [
            self.cast(10000, BOSS, 55802), note(10050, "kel.interrupter", OFFTANK), self.cast(10200, OFFTANK, 72),
            note(10300, "kel.interrupter", 0),
            self.cast(20000, BOSS, 55802), note(20050, "kel.interrupter", MAGE), note(20800, "kel.interrupter", 0),
            note(20800, "kel.boltopen", 1), self.hit(22100, TANK, 55802), note(22100, "kel.boltopen", 0)])
        self.assertIn("Frostbolts: 2, 1 landed, 0 drew more than one interrupt, 1 ran out of interrupters; "
                      "answered after 0.2 s at the median", text)
        self.assertIn("0:20.000 landed; asked Frost (ranged); interrupts cast: none", text)
        self.assertEqual(self.section("show_interrupts", []), "Frostbolts: none\n")

    def test_a_blast_names_the_first_heal_and_the_dead(self):
        text = self.section("show_blasts", [
            aura(30000, MAGE, 27808), aura(31000, OFFTANK, 27808), note(30050, "kel.rescue", MAGE, PRIEST),
            {"t": 31500, "e": "heal", "s": PRIEST, "d": MAGE, "sp": 48071, "a": 9000},
            death(34500, OFFTANK, 29879), aura(34500, OFFTANK, 27808, gone=True), aura(35000, MAGE, 27808, gone=True)])
        self.assertIn("Frost Blast: 1, 2 frozen, 1 died frozen", text)
        self.assertIn("0:30.000  2 frozen, 1 healers sent, first heal after 1.5 s at the median, 1.5 s the longest; "
                      "died: Aegis (tank)", text)

    def test_detonate_and_fissure_name_who_was_hit(self):
        self.assertIn("Detonate Mana: 1, 1 hit somebody else\n  0:25.000  Frost (ranged) hit Mend (heal)", self.section(
            "show_detonate", [aura(20000, MAGE, 27819), aura(25000, MAGE, 27819, gone=True),
                              self.hit(25010, PRIEST, 27820), self.hit(25010, MAGE, 27820)]))
        self.assertIn("Shadow Fissure: 1 cast, 1 hits\n  0:27.000  Frost (ranged), dead", self.section(
            "show_fissures", [self.cast(25000, BOSS, 27810), self.hit(27000, MAGE, 27812), death(27000, MAGE, 27812)]))

    def test_chains_say_how_long_each_was_held(self):
        control = {"t": 42000, "e": "aura", "d": MAGE, "s": PRIEST, "sp": 33786}
        text = self.section("show_chains", [
            aura(40000, MAGE, 28410), aura(40100, OFFTANK, 28410), control, aura(47000, MAGE, 33786, gone=True),
            aura(50000, MAGE, 28410, gone=True), aura(50100, OFFTANK, 28410, gone=True)])
        self.assertIn("Chains: 1, 2 players, held 25% of the time, first control after 2.0 s", text)
        self.assertIn("0:40.000  Frost (ranged): held 50% of 10 s, ", text)
        self.assertIn("by Mend (heal)", text)
        self.assertIn("0:40.100  Aegis (tank): held 0% of 10 s, nobody controlled it", text)

    def test_a_guardian_is_timed_until_its_tank_has_it(self):
        text = self.section("show_guardians", [
            unit(self.GUARDIAN, 16441, "Guardian of Icecrown"), note(50000, "kel.guardiantank", OFFTANK),
            self.cast(59000, MAGE, 42940), snap(60000, (self.GUARDIAN, TANK)), self.cast(61000, MAGE, 42926),
            snap(64000, (self.GUARDIAN, OFFTANK))])
        self.assertIn("Guardians: 1, 1 on their tank after 4.0 s at the median", text)
        self.assertRegex(text, r"area spells cast meanwhile: 1 [^,]*42926")
        self.assertIn("none seen", self.section("show_guardians", []))

    def test_support_times_heroism_against_the_guardians(self):
        text = self.section("show_support", [
            note(0, "kel.phase", 2), note(50000, "kel.phase", 3), self.cast(51000, PRIEST, 32182),
            note(55000, "kel.raidsaver", PRIEST), note(20000, "kel.defensive", "Shield Wall", TANK)])
        self.assertIn("45% at 0:50.000; Heroism at 0:51.000", text)
        self.assertIn("raid cooldowns: Mend (heal) at 0:55.000", text)
        self.assertIn("tank buttons: 1\n  0:20.000  Bulwark (tank): Shield Wall", text)

    def test_walking_counts_from_phase_two_on(self):
        steps = [places(when, mage=(MAGE, x, 0.0)) for when, x in
                 ((1000, 0.0), (2000, 7.0), (31000, 0.0), (32000, 7.0), (33000, 7.1), (34000, 7.1), (35000, 7.1))]
        text = self.section("show_moving", [note(0, "kel.phase", 1), note(30000, "kel.phase", 2), *steps])
        self.assertEqual(text, "on the move after phase one: ranged 25%\n")

    def test_adds_count_the_touches(self):
        text = self.section("show_adds", [
            unit(self.GUARDIAN, 16428, "Unstoppable Abomination"), self.hit(9000, TANK, 55714),
            self.hit(9000, MAGE, 55714), snap(10000, (self.GUARDIAN, TANK)), snap(11000, (self.GUARDIAN, TANK))])
        self.assertIn("1 soldiers touched the raid", text)
        self.assertIn("abominations on: Bulwark (tank) 1 s", text)


class FourHorsemenFight(unittest.TestCase):
    THANE, BARON, LADY = SECOND, UNDERSTUDY, 4294968706

    def section(self, show: str, extra: list[dict]) -> str:
        module = READERS["four-horsemen"]
        return printed(getattr(module, show), pull("four-horsemen", module.TITLE, extra))

    @staticmethod
    def mark(when: int, guid: int, spell: int, stack: int) -> dict:
        return {"t": when, "e": "aura", "d": guid, "s": BOSS, "sp": spell, "st": stack}

    @staticmethod
    def hit(when: int, guid: int, spell: int) -> dict:
        return {"t": when, "e": "dmg", "s": BOSS, "d": guid, "sp": spell, "a": 9000}

    def test_the_front_pair_is_held_against_its_limit(self):
        units = [unit(self.THANE, 16064, "Thane Korth'azz"), unit(self.BARON, 30549, "Baron Rivendare"),
                 unit(self.LADY, 16065, "Lady Blaumeux")]
        alive = [snap(at, *([(self.THANE, TANK)] if at <= 40000 else []), *([(self.BARON, OFFTANK)] if at <= 80000 else []),
                      (self.LADY, MAGE)) for at in range(0, 90001, 1000)]
        text = self.section("show_falls", units + alive)
        self.assertIn("fell: Thane 0:40.000, Baron 1:20.000\n", text)
        self.assertIn("front pair down at 1:20.000, past the 75 s limit", text)
        self.assertIn("front pair never fell", self.section("show_falls", []))

    def test_a_swap_shows_the_marks_it_was_made_at(self):
        text = self.section("show_baiters", [
            note(0, "horsemen.first", MAGE), note(0, "horsemen.second", PRIEST), note(4000, "horsemen.blaumeux", MAGE),
            self.mark(30000, MAGE, 28833, 1), self.mark(45000, MAGE, 28833, 2), self.mark(60000, MAGE, 28833, 3),
            note(60100, "horsemen.turn", 1), note(70000, "horsemen.second", OFFTANK),
            note(70000, "horsemen.filler", OFFTANK), note(73500, "horsemen.filler", 0), self.hit(71000, TANK, 57377)])
        self.assertIn("baiters: Frost (ranged) at 0:00.000; Mend (heal) at 0:00.000 then Aegis (tank) at 1:10.000", text)
        self.assertIn("first shot at by Lady Blaumeux: 0:04.000", text)
        self.assertIn("first shot at by Sir Zeliek: nobody", text)
        self.assertIn("swaps: 1\n  1:00.100  marks Frost (ranged) 3, Mend (heal) 0", text)
        self.assertIn("replaced at 1:10.000 by Aegis (tank), in reach after 3.5 s", text)
        self.assertIn("punishing volleys: Sir 1 at 1:11", text)

    def test_the_marks_name_the_worst_and_who_stepped_out(self):
        text = self.section("show_marks", [
            *(self.mark(30000 + 12000 * step, OFFTANK, 28834, step + 1) for step in range(4)),
            note(70000, "horsemen.resting", 1, OFFTANK), note(80000, "horsemen.resting", 0, OFFTANK)])
        self.assertIn("highest marks: Baron 4 on Aegis (tank) at 1:06.000", text)
        self.assertIn("marks from the 4th on: Aegis (tank) 1", text)
        self.assertIn("stepped out: Aegis (tank) 1:10.000 for 10 s", text)
        self.assertEqual(self.section("show_marks", []), "marks: none seen\n")

    def test_a_long_wrath_names_the_players_it_jumped_to(self):
        text = self.section("show_wrath", [
            self.hit(40000, MAGE, 57466), self.hit(55000, MAGE, 57466), self.hit(55010, PRIEST, 57466),
            self.hit(55020, OFFTANK, 57466), death(55020, OFFTANK, 57466),
            note(50000, "horsemen.heap", 1, TANK), note(52000, "horsemen.heap", 1, OFFTANK)])
        self.assertIn("Holy Wrath: 2 cast, players hit 1, 3; 1 died to it", text)
        self.assertIn("0:55.000  3: Frost (ranged), Mend (heal), Aegis (tank)", text)
        self.assertIn("at Zeliek in melee: 2 at most, 2 turns in all", text)

    def test_support_times_heroism_against_the_tanks(self):
        text = self.section("show_support", [
            note(8000, "horsemen.tankshold", 1), {"t": 9000, "e": "cast", "s": PRIEST, "sp": 32182},
            note(0, "horsemen.barontank", OFFTANK), note(50000, "horsemen.barontank", TANK),
            note(60000, "horsemen.defensive", "Shield Wall", OFFTANK)])
        self.assertIn("tanks held the front at 0:08.000; Heroism at 0:09.000", text)
        self.assertIn("Baron's tanks: Aegis (tank) from 0:00.000, Bulwark (tank) from 0:50.000", text)
        self.assertIn("tank buttons: 1\n  1:00.000  Aegis (tank): Shield Wall", text)
        self.assertIn("Void Zone hits: 2; Mend (heal) 2", self.section("show_zones", [
            self.hit(30000, PRIEST, 28865), self.hit(32500, PRIEST, 28865)]))


class RazuviousTurns(unittest.TestCase):
    SPARE = 4294968707

    def section(self, show: str, extra: list[dict]) -> str:
        module = READERS["instructor-razuvious"]
        return printed(getattr(module, show), pull("instructor-razuvious", module.TITLE, extra))

    def test_a_renewal_counts_from_the_first_control_on(self):
        text = self.section("show_control", [
            note(0, "razuvious.first", MAGE), note(0, "razuvious.second", PRIEST), note(50000, "razuvious.first", OFFTANK),
            note(0, "razuvious.duty", "cast control", MAGE), note(5200, "razuvious.duty", "control", MAGE),
            note(5900, "razuvious.duty", "guard", MAGE), note(26000, "razuvious.duty", "cast control", MAGE),
            note(29500, "razuvious.duty", "control", MAGE)])
        self.assertIn("controllers: Frost (ranged) at 0:00.000 then Aegis (tank) at 0:50.000; Mend (heal) at 0:00.000",
                      text)
        self.assertIn("first control: 0:05.200 by Frost (ranged)", text)
        self.assertIn("renewals: 1; without an Understudy 3.5 s at the median, 3.5 s at most\n"
                      "  0:26.000  Frost (ranged) for 3.5 s", text)
        self.assertIn("first control: never\nrenewals: none", self.section("show_control", []))

    def test_a_late_taunt_and_the_player_it_cost(self):
        text = self.section("show_turns", [
            unit(UNDERSTUDY, 16803, "Death Knight Understudy"),
            note(0, "razuvious.holder", TANK), note(6000, "razuvious.holder", UNDERSTUDY), note(6100, "razuvious.opened", 1),
            note(25300, "razuvious.turn", PRIEST), note(25400, "razuvious.turn", 0), note(45000, "razuvious.turn", MAGE),
            note(45700, "razuvious.holder", MAGE), note(48200, "razuvious.holder", UNDERSTUDY),
            note(48200, "razuvious.turn", 0)])
        self.assertIn("first taunt: 0:06.100\nturns called: 2; Mend Frost\n  0:45.000  Frost (ranged) took 3.2 s\n", text)
        self.assertIn("loose after the first taunt: 2.5 s; Frost (ranged) 2.5 s\n  0:45.700  on Frost (ranged) for 2.5 s",
                      text)
        self.assertEqual(self.section("show_turns", []), "first taunt: never\n")

    def test_the_studies_and_the_damage_before_the_first_taunt(self):
        def standing(when, *more):
            return {"t": when, "e": "snap", "hz": [], "u": [
                [guid, 0.0, 0.0, 267.7, 0.0, pct, 0, 0, 0, 0, 0, 0, 0, 0] for guid, pct in more]}

        extra = [unit(BOSS, 16061, "Instructor Razuvious"), unit(UNDERSTUDY, 16803, "Death Knight Understudy"),
                 unit(self.SPARE, 16803, "Death Knight Understudy"), note(0, "razuvious.firststudy", UNDERSTUDY),
                 standing(5000, (BOSS, 99.5), (UNDERSTUDY, 100.0), (self.SPARE, 100.0)), note(6000, "razuvious.opened", 1),
                 standing(60000, (BOSS, 40.0), (UNDERSTUDY, 61.0), (self.SPARE, 0.4)),
                 {"t": 7000, "e": "cast", "s": PRIEST, "sp": 32182}, note(6000, "razuvious.studyhealer", 1, PRIEST),
                 {"t": 10000, "e": "dmg", "s": BOSS, "d": MAGE, "sp": 55550, "a": 5400}]
        self.assertIn("Understudies: 2, 1 died; controlled down to 61%, spare down to 0%", self.section("show_studies", extra))
        text = self.section("show_support", extra)
        self.assertIn("his health at the first taunt: 99.5%; Heroism at 0:07.000", text)
        self.assertIn("healed the Understudies: Mend (heal)", text)
        self.assertIn("Jagged Knife hits: 1 on 1 players", text)


class GothikSides(unittest.TestCase):
    ADD = 4294968705

    def section(self, show: str, extra: list[dict]) -> str:
        module = READERS["gothik-the-harvester"]
        return printed(getattr(module, show), pull("gothik-the-harvester", module.TITLE, extra))

    def test_the_raid_follows_one_landing_and_misses_the_next(self):
        def health(when, pct):
            return {"t": when, "e": "snap", "hz": [], "u": [[BOSS, 0.0, 0.0, 267.7, 0.0, pct, 0, 0, 0, 0, 0, 0, 0, 0]]}

        text = self.section("show_sides", [
            unit(BOSS, 16060, "Gothik the Harvester"), note(0, "gothik.deadside", 0), note(0, "gothik.landings", 0),
            note(0, "gothik.duty", "ranged", MAGE), note(0, "gothik.duty", "healer", PRIEST),
            note(0, "gothik.side", "living", MAGE), note(0, "gothik.side", "living", PRIEST), health(9900, 100.0),
            note(10000, "gothik.landings", 1), note(12500, "gothik.holder", TANK), health(29900, 62.0),
            note(30000, "gothik.landings", 2), note(30000, "gothik.deadside", 1), note(30000, "gothik.holder", 0),
            note(32500, "gothik.side", "dead", MAGE), note(34500, "gothik.holder", MAGE), health(89000, 61.0)])
        self.assertIn("landings: 2\n  0:10.000  living side for 20.0 s, 100% to 62%, on a tank after 2.5 s, "
                      "2 of 2 ranged and healers across after 4 s\n", text)
        self.assertIn("0:30.000  dead side for 60.0 s, 62% to 61%, never on a tank, "
                      "1 of 2 ranged and healers across after 4 s", text)
        self.assertEqual(self.section("show_sides", []), "landings: none\n")

    def test_the_gate_and_who_was_marked(self):
        text = self.section("show_gate", [
            note(0, "gothik.gate", 0), note(48000, "gothik.pile", 1), note(56000, "gothik.gate", 1),
            note(66000, "gothik.pile", 0), aura(20000, TANK, 27825), aura(21000, MAGE, 27825),
            aura(30000, MAGE, 27825, gone=True), {"t": 25000, "e": "dmg", "s": self.ADD, "d": MAGE, "sp": 55638, "a": 5900}])
        self.assertIn("gate opened: 0:56.000\ntanks at the gate: 0:48.000-1:06.000\n", text)
        self.assertIn("Shadow Mark off the tanks: 1; Frost (ranged) 1\nrider volley hits: 1 on 1 players", text)
        self.assertIn("gate opened: never\ntanks at the gate: never", self.section("show_gate", []))

    def test_a_bolt_that_landed_and_the_cures(self):
        extra = [note(0, "gothik.phase", 1), note(60000, "gothik.phase", 2), {"t": 60500, "e": "cast", "s": PRIEST, "sp": 32182},
                 {"t": 61000, "e": "cast", "s": BOSS, "sp": 56405, "ct": 1000}, note(61100, "gothik.kicker", OFFTANK),
                 {"t": 64000, "e": "cast", "s": BOSS, "sp": 56405, "ct": 1000},
                 {"t": 65000, "e": "dmg", "s": BOSS, "d": TANK, "sp": 56405, "a": 5000},
                 aura(20000, MAGE, 55645), aura(21500, MAGE, 55645, gone=True), note(50000, "gothik.defensive", 871)]
        self.assertIn("Shadow Bolts: 2 begun, 1 landed\nasked to kick: Aegis (tank) 1", self.section("show_kicks", extra))
        text = self.section("show_support", extra)
        self.assertIn("he came down at 1:00.000; Heroism at 1:00.500\nDeath Plague: 1, 1.5 s at the median, 1.5 s at most",
                      text)
        self.assertIn("tank buttons at the gate: 1\n  0:50.000  Bulwark (tank): 871", text)


class MaexxnaRounds(unittest.TestCase):
    COCOON = 4294968703
    SPIDERLING = 4294968704

    def section(self, show: str, extra: list[dict]) -> str:
        module = READERS["maexxna"]
        return printed(getattr(module, show), pull("maexxna", module.TITLE, extra))

    def test_a_cocoon_on_the_wall_and_one_nobody_broke(self):
        text = self.section("show_cocoons", [
            unit(self.COCOON, 16486, "Web Wrap"),
            aura(22000, PRIEST, 28622), note(22100, "maexxna.crew", PRIEST, MAGE),
            {"t": 23000, "e": "snap", "hz": [], "u": [[PRIEST, 3497.4, -3852.2, 317.7, 0.0, 80.0, 0, 0, 0, 0, 0, 0, 0, 0]]},
            {"t": 26500, "e": "cast", "s": MAGE, "sp": 42842, "tgt": self.COCOON},
            aura(30000, PRIEST, 28622, gone=True), note(30100, "maexxna.crew", 0, MAGE),
            aura(62000, OFFTANK, 28622), death(80000, OFFTANK, 28622), aura(80000, OFFTANK, 28622, gone=True)])
        self.assertIn("cocoons: 2, 1 died inside; the others held 8.0 s at the median, 8.0 s at most", text)
        self.assertIn("0:22.000  Mend (heal) at (3497, -3852, 318) free after 8.0 s, crew Frost, "
                      "first shot after 4.5 s", text)
        self.assertIn("1:02.000  Aegis (tank)", text)
        self.assertIn("died after 18.0 s, crew none, no shot", text)
        self.assertIn("nobody was wrapped", self.section("show_cocoons", []))

    def test_a_covered_spray_and_a_bare_one(self):
        def standing(when, health, *more):
            return {"t": when, "e": "snap", "hz": [], "u": [
                [guid, 0.0, 0.0, 300.0, 0.0, pct, 0, 0, 0, 0, 0, 0, 0, 0] for guid, pct in ((TANK, health), *more)]}

        text = self.section("show_sprays", [
            unit(self.SPIDERLING, 17055, "Maexxna Spiderling"), note(0, "maexxna.holder", TANK),
            aura(39000, TANK, 871), standing(39900, 98.0), aura(40000, TANK, 54125), aura(40000, MAGE, 54125),
            standing(43000, 61.0), aura(46000, TANK, 54125, gone=True), aura(51000, TANK, 871, gone=True),
            aura(75000, TANK, 28776), standing(79900, 90.0, (self.SPIDERLING, 100.0)),
            aura(80000, TANK, 54125), standing(84000, 12.0)])
        self.assertIn("Web Sprays: 2; 1 without cover on the tank, 1 with Necrotic Poison on him, "
                      "1 with spiderlings alive", text)
        self.assertIn("0:40.000  Bulwark (tank) 98% to 61%, spell 871, 0 spiderlings", text)
        self.assertIn("1:20.000  Bulwark (tank) 90% to 12%, no cover, Necrotic Poison, 1 spiderlings", text)
        self.assertIn("Web Sprays: none", self.section("show_sprays", []))

    def test_a_fall_counts_once(self):
        def height(when, z):
            return {"t": when, "e": "snap", "hz": [], "u": [[MAGE, 0.0, 0.0, z, 0.0, 90.0, 0, 0, 0, 0, 0, 0, 0, 0]]}

        text = self.section("show_floor", [
            height(1000, 294.0), height(9000, 212.0), height(10000, 158.6)])
        self.assertIn("below the floor: 1\n  0:09.000  Frost (ranged)", text)
        self.assertIn("below the floor: nobody", self.section("show_floor", [height(1000, 294.0)]))

    def test_the_tank_lead_names_the_start_and_who_held_back(self):
        module = READERS["maexxna"]
        held = [note(3200, "maexxna.opened", 1), note(20000, "maexxna.braked", 1, MAGE), note(26000, "maexxna.braked", 0, MAGE)]
        self.assertEqual(printed(module.READER.show_leads, pull("maexxna", module.TITLE, held)),
                         "damage on Maexxna from: 0:03.200\n  braked: Frost 6 s\n")
        self.assertEqual(printed(module.READER.show_leads, pull("maexxna", module.TITLE, [])),
                         "damage on Maexxna from: no maexxna.opened note\n  braked: nobody\n")


def standing(when: int, *rows: tuple) -> dict:
    """One snapshot from (guid, x, y, z, health, target) rows."""
    return {"t": when, "e": "snap", "hz": [], "u": [
        [guid, x, y, z, 0.0, health, 0, target, 0, 0, 0, 0, 0, 0] for guid, x, y, z, health, target in rows]}


class ThaddiusPull(unittest.TestCase):
    STALAGG = 4294968711
    FEUGEN = 4294968712
    UNITS = [unit(STALAGG, 15929, "Stalagg"), unit(FEUGEN, 15930, "Feugen")]
    ROLES = [note(-20000, "thaddius.stalaggtank", TANK), note(-20000, "thaddius.feugentank", OFFTANK),
             note(-20000, "thaddius.side", 1, MAGE), note(-20000, "thaddius.side", 2, PRIEST)]

    def section(self, show: str, extra: list[dict]) -> str:
        module = READERS["thaddius"]
        return printed(getattr(module, show), pull("thaddius", module.TITLE, extra))

    def fight(self, when: int, stalagg: float, feugen: float, feugen_on: int = OFFTANK) -> dict:
        return standing(when, (self.STALAGG, 3434.0, -2923.0, 312.0, stalagg, TANK),
                        (self.FEUGEN, 3522.0, -3000.0, 312.0, feugen, feugen_on),
                        (TANK, 3436.0, -2920.0, 312.0, 90.0, 0), (OFFTANK, 3523.0, -3002.0, 312.0, 90.0, 0),
                        (MAGE, 3441.0, -2942.0, 312.0, 90.0, 0), (PRIEST, 3441.0, -2942.0, 312.0, 90.0, 0))

    def test_the_split_counts_who_waited_and_who_strayed(self):
        text = self.section("show_split", [
            *self.UNITS, *self.ROLES, note(0, "thaddius.phase", 1),
            standing(0, (TANK, 3423.0, -2959.0, 307.4, 100.0, 0), (MAGE, 3424.0, -2960.0, 307.4, 100.0, 0),
                     (OFFTANK, 3480.0, -3017.0, 306.9, 100.0, 0), (PRIEST, 3434.0, -3005.0, 295.6, 100.0, 0)),
            self.fight(5000, 90.0, 90.0), self.fight(5250, 90.0, 90.0, TANK)])
        self.assertIn("staged at the pull: Stalagg 2 of 2, Feugen 1 of 2", text)
        self.assertIn("  Mend (heal) 48 yd off", text)
        self.assertIn("Stalagg: on his platform 100%, on his own tank 100%, his half within 40 yd 100%", text)
        self.assertIn("Feugen: on his platform 100%, on his own tank 50%, his half within 40 yd 50%", text)
        self.assertEqual(self.section("show_split", []), "split: no thaddius.side note\n")

    def test_a_fall_a_rise_and_a_hold(self):
        text = self.section("show_adds", [
            *self.UNITS, self.fight(40000, 29.0, 36.0), note(40000, "thaddius.held", 1),
            self.fight(50000, 28.5, 30.0), note(50000, "thaddius.held", 0), self.fight(60000, 0.0, 4.0),
            self.fight(66000, 100.0, 1.0), self.fight(70000, 0.0, 1.0), self.fight(73000, 0.0, 0.0)])
        self.assertIn("Stalagg: fell 1:00.000, 1:10.000; got up again 1x", text)
        self.assertIn("Feugen: fell 1:13.000; got up again 0x", text)
        self.assertIn("last falls 3.0 s apart, 5 s are allowed", text)
        self.assertIn("holds: 1\n  0:40.000  on Stalagg for 10.0 s, 29.0% to 28.5%", text)

    def test_the_crossing_names_who_was_late(self):
        ground = [(guid, 3512.0, -2928.0, 303.0, 90.0, 0) for guid in (TANK, OFFTANK, MAGE)]
        text = self.section("show_crossing", [
            note(0, "thaddius.phase", 1), note(20000, "thaddius.phase", 2), note(32800, "thaddius.phase", 3),
            self.fight(20000, 0.0, 0.0), standing(22000, (PRIEST, 3423.0, -2959.0, 307.4, 90.0, 0)),
            standing(24000, ground[0]), standing(26500, *ground), standing(34000, *ground, (PRIEST, 3505.0, -2936.0, 303.0, 90.0, 0))])
        self.assertIn("crossing: 3 of 4 on his ground in time, he woke 12.8 s after the second fall", text)
        self.assertIn("first Bulwark (tank) after 4.0 s, last Mend (heal) after 14.0 s", text)
        self.assertIn("late: Mend (heal)", text)
        self.assertIn("both adds never fell", self.section("show_crossing", [note(0, "thaddius.phase", 1)]))

    def test_a_shift_with_a_late_walk_a_late_cast_and_a_flight(self):
        minus, plus = (3508.3, -2920.1, 303.0, 90.0, 0), (3519.7, -2931.7, 303.0, 90.0, 0)
        text = self.section("show_charges", [
            note(10000, "thaddius.phase", 3), note(30100, "thaddius.camp", "minus", TANK),
            note(30100, "thaddius.camp", "plus", MAGE), {"t": 27000, "e": "cast", "s": BOSS, "sp": 28089, "ct": 3000},
            {"t": 29000, "e": "cast", "s": MAGE, "sp": 42842, "ct": 2500}, standing(30000, (TANK, *plus), (MAGE, *minus)),
            standing(32000, (TANK, *minus), (MAGE, *minus)), standing(36000, (TANK, *minus), (MAGE, *plus)),
            {"t": 33000, "e": "act", "g": MAGE, "a": "flee", "rel": 1.0, "vd": "OK"}])
        self.assertIn("Polarity Shifts: 1, 1 walk(s) over 5 s", text)
        self.assertIn("0:30.000  2 charged, at their camp after 4.0 s at the median, 6.0 s at most, "
                      "1 cast(s) ran over, late: Frost", text)
        self.assertIn("flights in his phase: flee x1", text)
        self.assertIn("Polarity Shifts: none", self.section("show_charges", []))

    def test_cooldowns_before_and_after_the_hold(self):
        text = self.section("show_cooldowns", [
            {"t": 8000, "e": "cast", "s": MAGE, "sp": 12472}, note(35000, "thaddius.burst", 1),
            {"t": 35500, "e": "cast", "s": MAGE, "sp": 32182}])
        self.assertIn("burst: free at 0:35.000, first cooldown 0:08.000 (", text)
        self.assertIn("Heroism 0:35.500 (", text)
        self.assertIn("never free (thaddius.burst), first cooldown none, Heroism none",
                      self.section("show_cooldowns", []))


class PatchwerkPull(unittest.TestCase):
    DUTIES = [note(100, "patchwerk.duty", "main tank", TANK), note(100, "patchwerk.duty", "soaker", OFFTANK),
              note(100, "patchwerk.duty", "ranged", MAGE), note(100, "patchwerk.duty", "healer", PRIEST)]

    def section(self, show: str, extra: list[dict]) -> str:
        module = READERS["patchwerk"]
        return printed(getattr(module, show), pull("patchwerk", module.TITLE, [unit(BOSS, 16028, "Patchwerk"), *extra]))

    def test_a_strike_on_a_soaker_and_a_stray(self):
        def strike(when, guid):
            return {"t": when, "e": "dmg", "s": BOSS, "d": guid, "sp": 28308, "a": 9000, "ok": 0, "sc": 1}

        text = self.section("show_strikes", [*self.DUTIES, strike(1500, OFFTANK), strike(2600, OFFTANK), strike(3700, MAGE)])
        self.assertIn("Hateful Strikes that hit: 3, 1 on somebody who does not soak", text)
        self.assertIn("  Aegis (tank) as soaker: 2", text)
        self.assertIn("strays:\n  0:03.700  Frost (ranged) as ranged: 9.0k", text)
        self.assertEqual(self.section("show_strikes", []), "Hateful Strikes that hit: none\n")

    def test_the_opener_and_the_brake(self):
        text = self.section("show_opener", [
            *self.DUTIES, note(7000, "patchwerk.opened", 1), note(20000, "patchwerk.brake", 1, MAGE),
            note(26000, "patchwerk.brake", 0, MAGE),
            standing(2000, (BOSS, 0.0, 0.0, 294.0, 100.0, TANK), (TANK, 5.0, 0.0, 294.0, 100.0, 0),
                     (OFFTANK, 20.0, 0.0, 294.0, 100.0, 0)),
            standing(4000, (BOSS, 0.0, 0.0, 294.0, 99.0, TANK), (TANK, 5.0, 0.0, 294.0, 100.0, 0),
                     (OFFTANK, 0.0, 7.0, 294.0, 100.0, 0))])
        self.assertIn("opened: at 0:07.000", text)
        self.assertIn("main tank at him: Bulwark 0:02.000", text)
        self.assertIn("soaker at him: Aegis 0:04.000", text)
        self.assertIn("melee at him: nobody", text)
        self.assertIn("braked: Frost 6 s", text)

    def test_places_name_the_drift_and_who_fell_into_the_slime(self):
        text = self.section("show_places", [
            note(4000, "patchwerk.camp", "(3330.0, -3231.0, 294.1)"),
            standing(10000, (BOSS, 3310.0, -3231.0, 294.0, 90.0, TANK), (MAGE, 3330.0, -3231.0, 293.7, 100.0, 0)),
            standing(20000, (BOSS, 3310.0, -3235.0, 294.0, 80.0, TANK), (MAGE, 3330.0, -3210.0, 290.0, 80.0, 0))])
        self.assertIn("held at (3310, -3231), 4 yd of drift from then on; ranged camp (3330.0, -3231.0, 294.1)", text)
        self.assertIn("under the floor he stands on: Frost from 0:20.000", text)

    def test_buttons_and_the_saves_in_the_frenzy(self):
        text = self.section("show_buttons", [
            note(21000, "patchwerk.defensive", "barkskin", OFFTANK), standing(80000, (BOSS, 0.0, 0.0, 294.0, 4.9, TANK)),
            {"t": 60000, "e": "cast", "s": PRIEST, "sp": 33206, "tgt": OFFTANK},
            {"t": 80500, "e": "cast", "s": PRIEST, "sp": 33206, "tgt": OFFTANK}])
        self.assertIn("soakers' buttons: 1\n  0:21.000  Aegis (tank): barkskin", text)
        self.assertIn("Frenzy from 1:20.000: Pain Suppression on Aegis 1:20.500", text)
        self.assertIn("Frenzy: never", self.section("show_buttons", []))

    def test_heals_count_the_ones_cast_ahead(self):
        text = self.section("show_heals", [note(9000, "patchwerk.ahead", "cast 48782 on 8102 left 20", PRIEST)])
        self.assertIn("heals ahead: 1 cast", text)
        self.assertIn("spike answers: -", text)


class GluthPull(unittest.TestCase):
    ZOMBIE, STRAY = 4294968711, 4294968712
    UNITS = [unit(BOSS, 15932, "Gluth"), unit(ZOMBIE, 16360, "Zombie Chow"), unit(STRAY, 16360, "Zombie Chow")]
    HOLDS = [note(100, "gluth.holder", TANK), note(100, "gluth.wounds", 0)]

    def section(self, show: str, extra: list[dict]) -> str:
        module = READERS["gluth"]
        return printed(getattr(module, show), pull("gluth", module.TITLE, [*self.UNITS, *extra]))

    @staticmethod
    def cast(when: int, who: int, spell: int) -> dict:
        return {"t": when, "e": "cast", "s": who, "sp": spell}

    def test_a_swap_names_the_wounds_behind_it(self):
        text = self.section("show_swaps", [*self.HOLDS, note(30000, "gluth.wounds", 3), note(30400, "gluth.holder", MAGE),
                                           note(30600, "gluth.holder", OFFTANK), note(30600, "gluth.wounds", 0)])
        self.assertIn("swaps: 1, most wounds on a tank 3\n  0:30.600  Bulwark with 3 wound(s), then Aegis", text)
        self.assertEqual(self.section("show_swaps", []), "swaps: no gluth.wounds note\n")

    def test_an_eaten_zombie_counts_and_a_kited_one_does_not(self):
        text = self.section("show_zombies", [
            note(1000, "gluth.kiter", OFFTANK),
            self.cast(12000, MAGE, 13809),
            standing(20000, (BOSS, 3325.0, -3117.0, 297.8, 80.0, TANK), (self.ZOMBIE, 3283.0, -3150.0, 297.8, 100.0, OFFTANK),
                     (self.STRAY, 3312.0, -3125.0, 297.8, 100.0, BOSS), (OFFTANK, 3282.0, -3145.0, 297.8, 100.0, 0)),
            self.cast(20300, BOSS, 28404),
            standing(21000, (BOSS, 3325.0, -3117.0, 297.8, 85.0, TANK), (self.ZOMBIE, 3283.0, -3150.0, 297.8, 100.0, OFFTANK),
                     (OFFTANK, 3250.0, -3145.0, 297.8, 100.0, 0))])
        self.assertIn("zombies: 2, he ate 1 and healed 5% of his health: 0:20.300 x1", text)
        self.assertIn("kiter: Aegis (tank) from 0:01.000", text)
        self.assertIn("healthy ones ran at: Aegis (tank) 67%, him 33%", text)
        self.assertIn("kiter at the circle: 50% of the time; slows: Frost Trap 0:12.000 (Frost)", text)
        self.assertIn("zombies: none, he ate 0 and healed 0% of his health\nkiter: nobody", self.section("show_zombies", []))

    def test_an_enrage_removed_and_one_that_stood(self):
        text = self.section("show_enrage", [self.cast(22000, BOSS, 28371), self.cast(22600, MAGE, 19801),
                                            self.cast(44000, BOSS, 28371)])
        self.assertIn("Enrages: 2\n  0:22.000  off after 0.6 s (Frost), 1 shot(s)\n  0:44.000  nobody removed it", text)

    def test_decimate_follows_the_tank_and_the_low_zombies(self):
        def after(when, health, *pack):
            return standing(when, (BOSS, 3325.0, -3117.0, 297.8, 50.0, TANK), (TANK, 3331.0, -3109.0, 297.8, health, 0), *pack)

        text = self.section("show_decimate", [
            *self.HOLDS,
            after(39000, 90.0, (self.ZOMBIE, 3283.0, -3150.0, 297.8, 100.0, OFFTANK),
                  (self.STRAY, 3283.0, -3150.0, 297.8, 100.0, OFFTANK)),
            self.cast(40000, BOSS, 28374),
            after(40500, 5.0, (self.ZOMBIE, 3284.0, -3150.0, 297.8, 5.0, 0), (self.STRAY, 3284.0, -3150.0, 297.8, 5.0, 0)),
            after(43000, 45.0, (self.ZOMBIE, 3290.0, -3146.0, 297.8, 1.0, 0), (self.STRAY, 3290.0, -3146.0, 297.8, 5.0, 0)),
            after(45000, 75.0, (self.STRAY, 3305.0, -3130.0, 297.8, 5.0, 0)), self.cast(45300, BOSS, 28404),
            after(46000, 95.0)])
        self.assertIn("Decimate 0:40.000: tank at 45% when he moved, over 60% after 5.0 s", text)
        self.assertIn("  low zombies 2: killed 1, the last after 3.0 s, eaten 1, the first after 5.3 s", text)
        self.assertEqual(self.section("show_decimate", []), "Decimate: none\n")

    def test_cooldowns_in_the_hold_and_after_it(self):
        text = self.section("show_cooldowns", [
            self.cast(500, MAGE, 12472), note(75000, "gluth.burst.held", 1), self.cast(76000, MAGE, 12472),
            note(80000, "gluth.burst.held", 0), self.cast(80500, MAGE, 12472)])
        self.assertIn("cooldowns used: 3, the first at 0:00.500", text)
        self.assertIn("held 1:15.000-1:20.000: 1 used in the hold, 1 in the 10 s after", text)


class GrobbulusPull(unittest.TestCase):
    CLOUD, SLIME = 4294968711, 4294968712
    UNITS = [unit(BOSS, 15931, "Grobbulus"), unit(CLOUD, 16363, "Grobbulus Cloud"), unit(SLIME, 16290, "Fallout Slime")]

    def section(self, show: str, extra: list[dict]) -> str:
        module = READERS["grobbulus"]
        return printed(getattr(module, show), pull("grobbulus", module.TITLE, [*self.UNITS, *extra]))

    @staticmethod
    def hit(when: int, guid: int, spell: int, amount: int) -> dict:
        return {"t": when, "e": "dmg", "s": BOSS, "d": guid, "sp": spell, "a": amount, "ok": 0, "sc": 8}

    def test_a_cloud_he_left_and_one_he_stayed_in(self):
        def him(when, x):
            return standing(when, (BOSS, x, -3310.0, 292.6, 90.0, TANK))

        def drop(when, who=BOSS):
            return {"t": when, "e": "cast", "s": who, "sp": 28240}

        text = self.section("show_stops", [
            him(14000, 3313.0), him(14500, 3313.0), drop(15000), him(15000, 3313.0), drop(15500, MAGE),
            him(16000, 3306.0), him(17500, 3300.0), drop(30000), him(30500, 3300.0), him(31000, 3300.0)])
        self.assertIn("clouds of his: 2, 12 yd off after 2.5 s on average, 2.5 s at worst", text)
        self.assertIn("he stood 32 yd from the middle (19 to 32)\n  0:30.000  never left it", text)

    def test_an_injection_cured_at_the_spot_and_one_that_hit_somebody(self):
        def raid(when, mage):
            return standing(when, (BOSS, 3313.0, -3310.0, 292.6, 90.0, TANK), (MAGE, mage, -3310.0, 292.6, 90.0, 0),
                            (PRIEST, 3281.0, -3310.0, 292.6, 90.0, 0))

        text = self.section("show_injections", [
            raid(19000, 3281.0), aura(20000, MAGE, 28169),
            note(20100, "grobbulus.spot", "(3255.0, -3310.0, 292.6)", MAGE), raid(24000, 3256.0),
            {"t": 24400, "e": "cast", "s": PRIEST, "sp": 528, "tgt": MAGE}, aura(24500, MAGE, 28169, gone=True),
            note(24600, "grobbulus.spot", 0, MAGE), aura(30000, PRIEST, 28169), raid(39000, 3281.0),
            aura(40000, PRIEST, 28169, gone=True), self.hit(40100, PRIEST, 28206, 9000),
            self.hit(40100, MAGE, 28206, 9000)])
        self.assertIn("injections: 2, 1 cured, 1 hit somebody else", text)
        self.assertIn("  0:20.000  Frost (ranged): at the spot after 4.0 s, cured by Mend after 4.5 s, "
                      "0 within 20 yd, 0 hit", text)
        self.assertIn("  0:30.000  Mend (heal): no spot, ran out after 10.0 s, 1 within 20 yd, 1 hit", text)
        self.assertEqual(self.section("show_injections", []), "injections: none\n")

    def test_clouds_and_the_spray_name_who_stood_in_them(self):
        events = [self.hit(16000, MAGE, 54363, 4000), self.hit(17000, MAGE, 54363, 4000),
                  self.hit(18000, OFFTANK, 28153, 1000), {"t": 10000, "e": "cast", "s": BOSS, "sp": 28157},
                  self.hit(10000, TANK, 28157, 7000), self.hit(10000, PRIEST, 28157, 7000)]
        self.assertIn("damage in clouds: ranged 8k\n  most: Frost (ranged) 8k\ndamage in slimes' own clouds: tank 1k",
                      self.section("show_clouds", events))
        self.assertIn("Slime Sprays: 1, hits: tank 1, heal 1\n  no tank: Mend (heal) x1",
                      self.section("show_spray", events))

    def test_a_slime_its_life_and_whom_it_was_on(self):
        text = self.section("show_slimes", [
            standing(when, (BOSS, 3313.0, -3310.0, 292.6, 90.0, TANK),
                     (self.SLIME, 3300.0, -3310.0, 292.6, 50.0, OFFTANK)) for when in (20000, 21000, 22000, 23000)])
        self.assertIn("slimes: 1, alive 3.0 s on average, 3.0 s at worst\n  on: tank 3 s", text)

    def test_cooldowns_and_buttons(self):
        self.assertIn("burst: free at 0:06.000, first cooldown 0:06.500 (", self.section("show_cooldowns", [
            note(6000, "grobbulus.burst", 1), {"t": 6500, "e": "cast", "s": MAGE, "sp": 12472}]))
        self.assertIn("tank's buttons: 1\n  0:28.500  Bulwark (tank): icebound fortitude",
                      self.section("show_buttons", [note(28500, "grobbulus.defensive", "icebound fortitude")]))


class LoathebPull(unittest.TestCase):
    SPORE, LATER = 4294968711, 4294968712
    UNITS = [unit(BOSS, 16011, "Loatheb"), unit(SPORE, 16286, "Spore"), unit(LATER, 16286, "Spore")]
    HOLD = note(100, "loatheb.holder", TANK)

    def section(self, show: str, extra: list[dict]) -> str:
        module = READERS["loatheb"]
        return printed(getattr(module, show), pull("loatheb", module.TITLE, [*self.UNITS, *extra]))

    @staticmethod
    def cast(when: int, who: int, spell: int, at: int = 0) -> dict:
        return {"t": when, "e": "cast", "s": who, "sp": spell, "tgt": at}

    def test_a_spore_that_fed_its_group_and_one_shot_far_out(self):
        text = self.section("show_spores", [
            note(100, "loatheb.job", "group A", MAGE), note(100, "loatheb.job", "spore tank", OFFTANK),
            standing(15000, (self.SPORE, 2933.0, -4035.0, 273.6, 100.0, MAGE), (MAGE, 2917.2, -4000.0, 273.6, 100.0, BOSS)),
            note(15000, "loatheb.spore.due", 1), note(15000, "loatheb.spore.leader", OFFTANK),
            note(30000, "loatheb.spore.open", 1),
            standing(30200, (self.SPORE, 2917.2, -4002.0, 273.6, 100.0, OFFTANK),
                     (MAGE, 2917.2, -4000.0, 273.6, 100.0, self.SPORE)),
            self.cast(30300, MAGE, 44781, self.SPORE), self.cast(30400, self.SPORE, 29232),
            aura(30450, MAGE, 29232), aura(30450, TANK, 29232),
            note(31000, "loatheb.spore.due", 0), note(31000, "loatheb.spore.open", 0),
            standing(50000, (self.LATER, 2876.0, -3984.0, 273.6, 100.0, MAGE)), note(50000, "loatheb.spore.due", 2),
            self.cast(52000, self.LATER, 29232)])
        self.assertIn("spores: 2, 2 killed, the buff reached 1 of 1 due players", text)
        self.assertIn("0:15.000  due A, led by Aegis, killed after 15.4 s 2.0 yd from its place by Frost (", text)
        self.assertIn("free after 15.0 s; buff on 2, 1 of 1 due, TANK Bulwark", text)
        self.assertIn("0:50.000  due B, led by nobody, killed after 2.0 s 31.2 yd from its place by nobody seen, "
                      "killed before it was free; buff on 0, 0 of 0 due", text)
        self.assertEqual(self.section("show_spores", []), "spores: none\n")

    def test_an_aura_names_the_button_and_what_the_window_healed(self):
        text = self.section("show_auras", [
            self.HOLD, aura(10000, TANK, 55593), note(15000, "loatheb.defensive", "shield wall"),
            self.cast(12000, PRIEST, 48123, BOSS), standing(20000, (TANK, 2910.2, -4010.0, 273.6, 41.0, BOSS)),
            {"t": 27200, "e": "heal", "s": PRIEST, "d": TANK, "sp": 48071, "a": 9000, "oh": 0, "hp": 80.0},
            {"t": 27400, "e": "heal", "s": PRIEST, "d": MAGE, "sp": 48071, "a": 4000, "oh": 0, "hp": 80.0},
            aura(30000, TANK, 55593)])
        self.assertIn("Necrotic Auras: 2, 1 with a tank button", text)
        self.assertIn("1. 0:10.000  tank down to 41%, shield wall; window healed 9k on tanks, 4k on others; "
                      "1 healer casts at him", text)
        self.assertIn("2. 0:30.000  tank not seen, no button", text)
        self.assertEqual(self.section("show_auras", []), "Necrotic Auras: none\n")

    def test_doom_names_who_shed_it(self):
        text = self.section("show_doom", [
            aura(20000, MAGE, 55052), self.cast(21000, MAGE, 45438),
            {"t": 30000, "e": "dmg", "s": BOSS, "d": PRIEST, "sp": 55052, "a": 4000, "rs": 1000, "ok": 0, "sc": 32}])
        self.assertIn("Inevitable Doom: 1, the first at 0:20.000; 1 hits, shadow resistance took 20%", text)
        self.assertIn("1. 0:20.000  Frost ", text)
        self.assertEqual(self.section("show_doom", []), "Inevitable Doom: none\n")

    def test_cooldowns_count_those_under_the_buff(self):
        text = self.section("show_cooldowns", [
            self.cast(500, MAGE, 12472), note(40000, "loatheb.heroism.free", 1), aura(41000, MAGE, 29232),
            self.cast(42000, MAGE, 12472)])
        self.assertIn("burst: free at 0:40.000, first cooldown 0:00.500 (", text)
        self.assertIn("damage cooldowns: 2, 1 under the user's own buff", text)


class NothPull(unittest.TestCase):
    WARRIOR, GUARDIAN = 4294968721, 4294968722
    UNITS = [unit(BOSS, 15954, "Noth the Plaguebringer"), unit(WARRIOR, 16984, "Plagued Warrior"),
             unit(GUARDIAN, 16981, "Plagued Guardian")]

    def section(self, show: str, extra: list[dict]) -> str:
        module = READERS["noth-the-plaguebringer"]
        return printed(getattr(module, show), pull("noth-the-plaguebringer", module.TITLE, [*self.UNITS, *extra]))

    @staticmethod
    def cast(when: int, who: int, spell: int, at: int = 0) -> dict:
        return {"t": when, "e": "cast", "s": who, "sp": spell, "tgt": at}

    def test_a_blink_names_who_had_him_and_how_long_cripple_stayed(self):
        text = self.section("show_blinks", [
            note(0, "noth.holder", TANK), note(24500, "noth.blink.hold", 1), aura(26000, TANK, 54814),
            aura(26000, MAGE, 54814), note(26100, "noth.holder", MAGE), self.cast(27600, PRIEST, 32375, TANK),
            aura(27700, TANK, 54814, gone=True), note(28100, "noth.holder", TANK), note(29500, "noth.blink.hold", 0),
            aura(41000, MAGE, 54814, gone=True)])
        self.assertIn("blinks: 1\n", text)
        self.assertIn("0:26.000  raid held fire 5.0 s; on Frost (ranged) 2.0 s; Cripple on 2 for 8.3 s, on tanks for "
                      "1.7 s, Mass Dispel by Mend", text)
        self.assertEqual(self.section("show_blinks", []), "blinks: none\n")

    def test_a_curse_left_on_is_named(self):
        text = self.section("show_curses", [
            aura(15000, TANK, 29213), aura(15000, MAGE, 29213), aura(16200, TANK, 29213, gone=True),
            aura(25000, MAGE, 29213, gone=True),
            {"t": 25000, "e": "dmg", "s": BOSS, "d": PRIEST, "sp": 29214, "a": 4000, "ok": 0, "sc": 32}])
        self.assertIn("curses: 1 casts, 2 players, 1 removed in time; 1 hit by a curse that ended", text)
        self.assertIn("the last after 10.0 s, NOT REMOVED from Frost (ranged)", text)
        self.assertEqual(self.section("show_curses", []), "curses: none\n")

    def test_a_wave_says_when_a_tank_had_each_add(self):
        text = self.section("show_adds", [
            snap(14000, (self.WARRIOR, MAGE), (self.GUARDIAN, MAGE)), snap(16000, (self.WARRIOR, OFFTANK)),
            snap(18000, (self.WARRIOR, OFFTANK))])
        self.assertIn("adds: 2\n  0:14.000  1 warrior, 1 guardian: tank after 2.0 s, mostly on Aegis (tank), dead after 4 s; "
                      "NEVER ON A TANK, mostly on Frost (ranged), dead after 0 s", text)
        self.assertEqual(self.section("show_adds", []), "adds: none\n")

    def test_guardian_casts_count_what_landed_and_who_kicked(self):
        text = self.section("show_kicks", [
            note(60000, "noth.guardian.casts", 2), self.cast(60300, MAGE, 2139, self.GUARDIAN),
            {"t": 61500, "e": "dmg", "s": self.GUARDIAN, "d": PRIEST, "sp": 54891, "a": 2600, "ok": 0, "sc": 64}])
        self.assertEqual(text, "guardian casts: 2, 1 landed, 1 kicks by Frost 1\n")
        self.assertEqual(self.section("show_kicks", []), "guardian casts: none\n")

    def test_cooldowns_inside_the_hold_are_counted(self):
        text = self.section("show_cooldowns", [
            self.cast(1000, MAGE, 12472), self.cast(2000, MAGE, 32182), note(95000, "noth.burst.held", 1),
            note(20000, "noth.burst.held", 1), note(30000, "noth.burst.held", 0), self.cast(25000, MAGE, 12472)])
        self.assertIn("burst: 3 cooldowns, 1 while held; held 0:20.000-0:30.000", text)
        self.assertIn("Heroism 0:02.000", text)


class HeiganPull(unittest.TestCase):
    LEDGE, SECOND_PLACE = (2794.3, -3706.7), (2775.5, -3674.4)
    FIRST_PLACE, HALF_WAY = (2794.9, -3668.1), (2794.5, -3684.0)

    def section(self, show: str, extra: list[dict]) -> str:
        module = READERS["heigan-the-unclean"]
        return printed(getattr(module, show), pull("heigan-the-unclean", module.TITLE, extra))

    @staticmethod
    def stand(when: int, *raiders: tuple[int, tuple[float, float], float]) -> dict:
        return {"t": when, "e": "snap", "hz": [], "u": [
            [guid, x, y, 273.7, 0.0, health, 0, 0, 0, 0, 0, 0, 0, 0] for guid, (x, y), health in raiders]}

    @staticmethod
    def cast(when: int, who: int, spell: int, at: int = 0) -> dict:
        return {"t": when, "e": "cast", "s": who, "sp": spell, "tgt": at}

    def test_the_safe_place_walks_there_and_back(self):
        module = READERS["heigan-the-unclean"]
        found = module.eruptions(pull("heigan-the-unclean", module.TITLE, [
            note(0, "heigan.phase", 1), note(30000, "heigan.phase", 2), note(75000, "heigan.phase", 1)]))
        self.assertEqual(found, [(15000, 0), (25000, 1), (37000, 0), (41000, 1), (45000, 2), (49000, 3), (53000, 2),
                                 (57000, 1), (61000, 0), (65000, 1), (69000, 2), (73000, 3)])
        self.assertEqual([module.section(place) for place in module.PLACES], [0, 1, 2, 3])

    def test_an_eruption_hit_is_read_off_the_health(self):
        text = self.section("show_dance", [
            note(0, "heigan.phase", 1), note(16000, "heigan.hurry", "sprint", MAGE),
            self.stand(14900, (TANK, self.FIRST_PLACE, 90), (MAGE, self.SECOND_PLACE, 95), (PRIEST, self.LEDGE, 90),
                       (OFFTANK, self.SECOND_PLACE, 90)),
            self.stand(15400, (TANK, self.FIRST_PLACE, 60), (MAGE, self.SECOND_PLACE, 70), (PRIEST, self.LEDGE, 40),
                       (OFFTANK, self.SECOND_PLACE, 88)),
            {"t": 15500, "e": "dmg", "s": BOSS, "d": PRIEST, "sp": 30122, "a": 7500, "ok": 0, "sc": 8}])
        self.assertIn("eruptions: 8, 2 times a raider stood in an erupting section, 1 hit\n"
                      "  0:15.000  Frost (ranged), 20 yd from place 1, 25% health\n", text)
        self.assertIn("cloud hits: 1 on 1 players\n  0:15.500  Mend (heal), 0 yd from the ledge\n", text)
        self.assertIn("speed buttons: 0:16.000 Frost sprint", text)

    def test_the_ledge_says_who_left_last_and_who_never_came_back(self):
        dance = [note(0, "heigan.phase", 1), note(20000, "heigan.phase", 2), note(65000, "heigan.phase", 1)]
        text = self.section("show_ledge", [
            *dance, self.stand(14000, (MAGE, self.LEDGE, 90), (PRIEST, self.LEDGE, 90)),
            self.stand(18000, (MAGE, self.HALF_WAY, 90), (PRIEST, self.LEDGE, 90)),
            self.stand(21500, (MAGE, self.FIRST_PLACE, 90), (PRIEST, self.HALF_WAY, 90)),
            self.stand(24000, (MAGE, self.FIRST_PLACE, 90), (PRIEST, self.FIRST_PLACE, 90)),
            self.stand(71000, (MAGE, self.LEDGE, 90), (PRIEST, self.FIRST_PLACE, 90))])
        self.assertIn("fast dance 0:20.000: clear of the cloud the last at +1.5 s (Mend), it starts at +1.0 s; "
                      "at place 1 the last at +4.0 s (Mend), first eruption at +7.0 s\n", text)
        self.assertIn("back on the ledge the last at +6.0 s (Frost), NEVER Mend, counted from the slow dance", text)
        self.assertEqual(self.section("show_ledge", dance[:1]), "ledge: no fast dance\n")

    def test_casts_split_at_the_run_up_to_an_eruption(self):
        text = self.section("show_casts", [
            note(0, "heigan.phase", 1), self.cast(5000, MAGE, DECIMATE), self.cast(14000, MAGE, DECIMATE),
            self.cast(24000, MAGE, DECIMATE)])
        self.assertIn("  ranged slow dance 1 / 6", text)
        self.assertEqual(self.section("show_casts", []), "casts: none\n")

    def test_melee_out_of_reach_leaves_the_fast_dance_out(self):
        near, far = (2794.9, -3678.0), (2794.9, -3679.0)
        with mock.patch.object(Trace, "role", lambda _, guid: "melee" if guid in (MAGE, PRIEST) else "tank"):
            text = self.section("show_casts", [
                unit(BOSS, 15936, "Heigan the Unclean"), note(0, "heigan.phase", 1), note(20000, "heigan.phase", 2),
                self.cast(5000, MAGE, DECIMATE),
                self.stand(5000, (BOSS, self.FIRST_PLACE, 90), (MAGE, near, 90), (PRIEST, near, 90)),
                self.stand(6000, (BOSS, self.FIRST_PLACE, 90), (MAGE, far, 90), (PRIEST, near, 90)),
                self.stand(21000, (BOSS, self.LEDGE, 90), (MAGE, near, 90), (PRIEST, near, 90))])
        self.assertIn("melee out of his reach in the slow dance: 25% of the time, Frost most with 50%\n", text)

    def test_a_fever_names_how_long_the_tank_had_it(self):
        text = self.section("show_fever", [
            aura(17000, TANK, 55011), aura(17000, MAGE, 55011), aura(18200, TANK, 55011, gone=True),
            aura(20000, MAGE, 55011, gone=True)])
        self.assertEqual(text, "fevers: 1\n  0:17.000  tanks Bulwark 1.2 s; 1 others, off after 3.0 s at the median, "
                               "the last after 3.0 s\n")
        self.assertEqual(self.section("show_fever", []), "fevers: none\n")

    def test_a_pack_outside_the_fast_dance_is_counted(self):
        text = self.section("show_pack", [
            note(0, "heigan.phase", 1), note(20000, "heigan.phase", 2), note(65000, "heigan.phase", 1),
            self.cast(20500, MAGE, 13159, MAGE), aura(20500, MAGE, 13159), aura(20500, TANK, 13159),
            aura(66000, MAGE, 13159, gone=True), aura(66000, TANK, 13159, gone=True), aura(65500, TANK, 1604)])
        self.assertEqual(text, "pack: Frost 0:20.500-1:06.000; 1 reached outside the fast dance, 1 dazes\n")

    def test_cooldowns_are_held_per_role(self):
        text = self.section("show_cooldowns", [
            note(0, "heigan.burst.held.ranged", 1), note(5000, "heigan.burst.held.ranged", 0),
            self.cast(3000, MAGE, 12472), self.cast(6000, MAGE, 32182)])
        self.assertIn("burst, melee: 0 cooldowns, 0 while held; held never\n"
                      "burst, ranged: 2 cooldowns, 1 while held; held 0:00.000-0:05.000\nHeroism: 0:06.000", text)


if __name__ == "__main__":
    unittest.main()

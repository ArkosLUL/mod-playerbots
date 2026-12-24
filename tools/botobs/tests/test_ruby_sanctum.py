"""Tests for the Ruby Sanctum readers: Baltharus, Saviana, Zarithrian and Halion.

    python -m unittest discover -s tools/botobs/tests

No trace of map 724 exists yet, so one synthetic pull per boss pins what each section reads off the
probes, and the shared fixture shows every reader refuses another boss's trace rather than raising.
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

from bosses import baltharus_the_warborn as baltharus  # noqa: E402
from bosses import general_zarithrian as zarithrian  # noqa: E402
from bosses import halion, ruby_sanctum  # noqa: E402
from bosses import saviana_ragefire as saviana  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL = BOTOBS / "fixtures" / "full-v14.ndjson"
READERS = (baltharus, saviana, zarithrian, halion)

BOSS = 4294968700
TWILIGHT = 4294968701
TANK = 8101
OFFTANK = 8102
ROGUE = 8103
MAGE = 8104
PRIEST = 8105
PLAYER = 8106


def note(when: int, key: str, text, guid: int = 0) -> dict:
    return {"t": when, "e": "note", "g": guid or TANK, "k": key, "txt": str(text)}


def aura(when: int, guid: int, spell: int, caster: int = BOSS, removed: int = 0, stacks: int = 1) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": caster, "sp": spell, "r": removed, "st": stacks, "dur": -1, "p": 0}


def hit(when: int, guid: int, spell: int, source: int = BOSS) -> dict:
    return {"t": when, "e": "dmg", "s": source, "d": guid, "sp": spell, "a": 9000, "hp": 60.0}


def death(when: int, guid: int, spell: int, source: int = BOSS) -> dict:
    return {"t": when, "e": "death", "g": guid, "killer": source, "blow": [source, 9000],
            "rewind": [[when - 900, source, 0, 4000], [when, source, spell, 9000]]}


def cheat(when: int, guid: int, key: str, uses: int = 1) -> dict:
    return {"t": when, "e": "cheat", "g": guid, "k": key, "n": uses}


def pull(boss: str, name: str, extra: list[dict], out: str = "wipe") -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1792000000000, "map": 724, "inst": 9, "diff": 3, "boss": boss,
         "cfg": {"cheats": "raid", "iccbuffs": 0},
         "roster": [{"g": TANK, "n": "Bulwark", "r": "tank", "c": 1, "h": 0},
                    {"g": OFFTANK, "n": "Aegis", "r": "tank", "c": 2, "h": 0},
                    {"g": ROGUE, "n": "Shiv", "r": "melee", "c": 4, "h": 0},
                    {"g": MAGE, "n": "Frost", "r": "ranged", "c": 8, "h": 0},
                    {"g": PRIEST, "n": "Mend", "r": "heal", "c": 5, "h": 0},
                    {"g": PLAYER, "n": "Olaf", "r": "ranged", "c": 3, "h": 1}]},
        {"t": 0, "e": "pull", "boss": boss, "src": "bossstate"},
        {"t": 0, "e": "unit", "g": BOSS, "en": 1, "n": name, "b": 1},
        {"t": 0, "e": "unit", "g": TWILIGHT, "en": 2, "n": "Twilight Halion", "b": 1},
        {"t": 0, "e": "spell", "sp": halion.CUTTER_HITS[3], "n": "Twilight Cutter"},
        *extra,
        {"t": 90000, "e": "end", "out": out},
    ]


def load(records: list[dict]) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / f"724_9_{records[0]['boss']}_1792000000.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def printed(show, trace: Trace) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        show(trace)
    return out.getvalue()


def baltharus_pull() -> list[dict]:
    brand, debuff = baltharus.SPELL_ENERVATING_BRAND, baltharus.SPELL_BRAND_DEBUFF
    return pull("baltharus-the-warborn", "Baltharus the Warborn", [
        note(0, "bal.phase", 1),
        note(50000, "bal.phase", 2),
        note(0, "bal.holder", TANK),
        note(60000, "bal.holder", ROGUE),
        note(62000, "bal.holder", TANK),
        aura(13000, ROGUE, brand),
        aura(13100, MAGE, brand),
        aura(15000, PRIEST, debuff, caster=ROGUE),
        aura(15100, PRIEST, debuff, caster=MAGE),
        aura(17000, PRIEST, debuff, caster=ROGUE, stacks=2),
        aura(18000, PRIEST, debuff, caster=ROGUE, removed=1),
        aura(23000, ROGUE, brand, removed=1),
        aura(23000, MAGE, brand, removed=1),
        aura(39000, PRIEST, brand),
        death(61000, ROGUE, 75126),
        cheat(100, TANK, "bal.threat", 3),
        cheat(100, TANK, "icc.threat", 2),
        cheat(200, OFFTANK, "rs.trashthreat"),
    ])


def saviana_pull() -> list[dict]:
    beacon, blast = saviana.SPELL_FLAME_BEACON, saviana.SPELL_CONFLAGRATION_BLAST
    return pull("saviana-ragefire", "Saviana Ragefire", [
        note(0, "sav.phase", 1),
        note(30000, "sav.phase", 2),
        note(46000, "sav.phase", 1),
        note(0, "sav.levitating", 0),
        note(33000, "sav.levitating", 1),
        note(48000, "sav.levitating", 0),
        note(0, "sav.holder", TANK),
        note(37000, "sav.beacon", 2, MAGE),
        note(37000, "sav.beacon", 2, PLAYER),
        note(42500, "sav.beacon", 0, MAGE),
        aura(36800, MAGE, beacon),
        aura(36800, PLAYER, beacon),
        aura(36800, TANK, beacon),
        aura(41800, MAGE, beacon, removed=1),
        aura(41800, PLAYER, beacon, removed=1),
        aura(41800, TANK, beacon, removed=1),
        aura(41900, MAGE, blast),
        aura(41900, PRIEST, blast),
        {"t": 15000, "e": "cast", "s": BOSS, "sp": saviana.SPELL_ENRAGE, "tgt": 0},
        hit(17000, TANK, 78724),
        hit(17001, ROGUE, 78724),
        hit(19000, TANK, 78724),
        {"t": 60000, "e": "cast", "s": BOSS, "sp": saviana.SPELL_ENRAGE, "tgt": 0},
        death(43000, PRIEST, 74457, MAGE),
    ])


def zarithrian_pull() -> list[dict]:
    armor = zarithrian.SPELL_CLEAVE_ARMOR
    return pull("general-zarithrian", "General Zarithrian", [
        note(0, "zar.phase", 1),
        note(18500, "zar.phase", 2),
        note(41000, "zar.phase", 1),
        note(58500, "zar.phase", 2),
        note(0, "zar.holder", 0),
        note(500, "zar.holder", TANK),
        note(40000, "zar.holder", 0),
        note(40500, "zar.holder", OFFTANK),
        aura(9000, TANK, armor),
        aura(24000, TANK, armor, stacks=2),
        aura(54000, OFFTANK, armor),
        aura(54000, TANK, armor, removed=1),
        death(80000, TANK, 0),
        death(81000, OFFTANK, 0),
    ])


def halion_pull() -> list[dict]:
    cutter = halion.CUTTER_HITS[3]
    return pull("halion", "Halion", [
        note(0, "hal.phase", 1),
        note(20000, "hal.phase", 2),
        note(45000, "hal.phase", 3),
        note(0, "hal.tank", TANK),
        note(20000, "hal.tank", 0),
        note(47000, "hal.tank", TANK),
        note(24000, "hal.twitank", OFFTANK),
        *(note(0, "hal.realm", "physical", guid) for guid in (TANK, OFFTANK, ROGUE, MAGE, PRIEST)),
        note(23000, "hal.realm", "twilight", OFFTANK),
        note(25000, "hal.realm", "twilight", ROGUE),
        note(26000, "hal.realm", "twilight", MAGE),
        note(52000, "hal.realm", "physical", MAGE),
        note(46000, "hal.side", 2, ROGUE),
        note(46000, "hal.side", 1, MAGE),
        note(46000, "hal.side", 2, PRIEST),
        note(45000, "hal.corpphys", 5),
        note(45000, "hal.corptwi", 5),
        note(62000, "hal.corpphys", 6),
        note(62300, "hal.corptwi", 4),
        note(72000, "hal.corpphys", 7),
        note(0, "hal.cutter", 0),
        note(41000, "hal.cutter", 1),
        note(50000, "hal.cutter", 0),
        hit(43000, ROGUE, cutter, TWILIGHT),
        hit(43300, ROGUE, cutter, TWILIGHT),
        hit(80000, MAGE, cutter, TWILIGHT),
        death(43300, ROGUE, cutter, TWILIGHT),
        death(75000, MAGE, 75879),
        cheat(1000, TANK, "hal.tankaura", 4),
    ])


class Baltharus(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(baltharus_pull())

    def test_a_wave_sums_the_debuff_over_its_carriers(self):
        first, second = baltharus.brand_waves(self.trace)
        self.assertEqual((first["t"], first["carriers"]), (13000, [ROGUE, MAGE]))
        self.assertEqual((first["worst"], first["on"]), (3, PRIEST))
        self.assertEqual((second["carriers"], second["worst"]), ([PRIEST], 0))
        self.assertIn("worst debuff 3 stack(s), -6%, on Mend (heal)", printed(baltharus.show_brands, self.trace))

    def test_a_holder_who_is_no_tank_is_named_with_its_time(self):
        text = printed(baltharus.show_tanks, self.trace)
        self.assertIn("Bulwark (tank) 88.0 s", text)
        self.assertIn("1:00.000  on Shiv (melee) for 2.0 s", text)

    def test_the_death_line_names_phase_and_blow(self):
        text = printed(baltharus.show_deaths, self.trace)
        self.assertIn("deaths: 1, the first at 1:01.000 in phase 2 (one clone) to spell 75126 from Baltharus", text)

    def test_cheats_are_this_fights_and_the_raids_own(self):
        text = printed(baltharus.show_cheats, self.trace)
        self.assertIn("2 kind(s), 4 use(s)", text)
        self.assertIn("bal.threat  3 use(s)", text)
        self.assertNotIn("icc.threat", text)


class Saviana(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(saviana_pull())

    def test_the_air_test_is_compared_with_her_react_state(self):
        self.assertEqual(saviana.air_test_gap(self.trace), (3000, 2000))

    def test_a_bystander_in_the_blast_is_caught_and_a_carrier_is_not(self):
        wave, = saviana.beacon_waves(self.trace)
        self.assertEqual(wave["carriers"], {TANK: "-", MAGE: "2", PLAYER: "2"})
        self.assertEqual(wave["caught"], [PRIEST])
        text = printed(saviana.show_beacons, self.trace)
        self.assertIn("caught Mend", text)
        self.assertIn("slot 2 taken 2 times", text)

    def test_a_removed_enrage_shows_fewer_novas(self):
        self.assertEqual(saviana.enrages(self.trace), [(15000, 2), (60000, 0)])

    def test_the_death_falls_in_the_air_phase(self):
        text = printed(saviana.show_deaths, self.trace)
        self.assertIn("the first at 0:43.000 in air to spell 74457 from Frost", text)


class Zarithrian(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(zarithrian_pull())

    def test_a_swap_reads_both_tanks_stacks_across_an_empty_holder(self):
        self.assertEqual(zarithrian.swaps(self.trace),
                         [{"t": 40500, "old": TANK, "new": OFFTANK, "old_stacks": 2, "new_stacks": 0}])
        self.assertEqual(zarithrian.armor_at(self.trace, TANK, 60000), 0)
        self.assertEqual(zarithrian.worst_armor(self.trace), (2, 24000, TANK))

    def test_each_stretch_of_adds_is_timed(self):
        text = printed(zarithrian.show_adds, self.trace)
        self.assertIn("0:18.500  for 22.5 s\n", text)
        self.assertIn("0:58.500  for 31.5 s  still up at the end", text)

    def test_melee_is_named_as_the_blow(self):
        text = printed(zarithrian.show_deaths, self.trace)
        self.assertIn("by blow: melee from General Zarithrian x2", text)


class Halion(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(halion_pull())

    def test_crossings_leave_out_the_opening_realm(self):
        self.assertEqual(halion.crossings(self.trace), [
            (23000, OFFTANK, "twilight"), (25000, ROGUE, "twilight"), (26000, MAGE, "twilight"),
            (52000, MAGE, "physical")])

    def test_a_bot_that_never_reached_its_side_is_named(self):
        self.assertEqual(halion.never_on_side(self.trace), [(PRIEST, "twilight")])
        self.assertIn("phase-three split: physical 1, twilight 2", printed(halion.show_realms, self.trace))

    def test_steps_that_stop_mirroring_are_counted_past_the_lag(self):
        self.assertEqual(halion.step_seconds(self.trace, halion.PHYSICAL_STEP_KEY), {5: 17000, 6: 10000, 7: 18000})
        self.assertEqual(halion.out_of_step_ms(self.trace), 18000)
        self.assertIn("furthest from 5: 7", printed(halion.show_corporeality, self.trace))

    def test_a_cutter_lists_whom_it_hit(self):
        row, = halion.cutter_rows(self.trace)
        self.assertEqual((row["start"], row["stop"], dict(row["hit"])), (41000, 50000, {ROGUE: 2}))

    def test_deaths_carry_the_realm(self):
        text = printed(halion.show_deaths, self.trace)
        self.assertIn("in phase 2 (twilight) to Twilight Cutter 77846 from Twilight Halion", text)
        self.assertIn("last realm noted: twilight 1, physical 1", text)

    def test_a_pull_without_phase_three_says_so(self):
        early = [rec for rec in halion_pull() if not str(rec.get("k", "")).startswith("hal.corp")]
        self.assertIn("no phase three", printed(halion.show_corporeality, load(early)))


class EveryView(unittest.TestCase):
    def test_every_section_prints_on_its_own_pull(self):
        for reader, records in zip(READERS, (baltharus_pull(), saviana_pull(), zarithrian_pull(), halion_pull())):
            trace = load(records)
            self.assertNotIn("not a", printed(reader.show_banner, trace).splitlines()[1])
            for flag, _, show in reader.SECTIONS:
                self.assertTrue(printed(show, trace), f"{reader.ENCOUNTER} {flag}")

    def test_every_section_prints_on_a_pull_with_no_probe(self):
        for reader in READERS:
            trace = load(pull(reader.ENCOUNTER, "Boss", []))
            self.assertIn("probes absent from this trace", printed(reader.show_banner, trace))
            for flag, _, show in reader.SECTIONS:
                self.assertTrue(printed(show, trace), f"{reader.ENCOUNTER} {flag}")

    def test_another_bosss_trace_reads_empty(self):
        for reader in READERS:
            for trace in (Trace(FULL), load(pull("sartharion", "Sartharion", []))):
                self.assertIn("not a", printed(reader.show_banner, trace))
                for _, _, show in reader.SECTIONS:
                    self.assertEqual(printed(show, trace), "")

    def test_every_summary_row_is_a_section(self):
        for reader in READERS:
            self.assertLessEqual(set(reader.SUMMARY), {flag for flag, _, _ in reader.SECTIONS})
            self.assertIn("deaths", reader.SUMMARY)

    def test_a_death_without_a_rewind_still_names_its_killer_or_cause(self):
        trace = load(pull("halion", "Halion", [
            {"t": 5000, "e": "death", "g": MAGE, "killer": BOSS, "blow": [BOSS, 100], "rewind": []},
            {"t": 6000, "e": "death", "g": ROGUE, "killer": ROGUE, "rewind": [], "cause": "self"}]))
        rows = ruby_sanctum.death_rows(trace, "hal.phase", {})
        self.assertEqual([row["blow"] for row in rows], ["a blow from Halion", "no blow recorded, cause self"])


if __name__ == "__main__":
    unittest.main()

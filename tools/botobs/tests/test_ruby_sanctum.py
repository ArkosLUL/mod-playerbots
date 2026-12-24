"""Tests for the Ruby Sanctum readers: Baltharus, Saviana, Zarithrian, Halion and the trash.

    python -m unittest discover -s tools/botobs/tests

No trace of map 724 exists yet, so one synthetic pull per encounter pins what each section reads off the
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
from bosses import halion, rs_trash, ruby_sanctum  # noqa: E402
from bosses import saviana_ragefire as saviana  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL = BOTOBS / "fixtures" / "full-v14.ndjson"
READERS = (baltharus, saviana, zarithrian, halion, rs_trash)

BOSS = 4294968700
TWILIGHT = 4294968701
TANK = 8101
OFFTANK = 8102
ROGUE = 8103
MAGE = 8104
PRIEST = 8105
PLAYER = 8106
CLONE = 4294968702
ADDS = (4294968710, 4294968711)
INVOKER = 4294968720
COMMANDER = 4294968721
SLEEPER = 4294968722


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


def cast(when: int, source: int, spell: int) -> dict:
    return {"t": when, "e": "cast", "s": source, "sp": spell, "tgt": 0}


def unit(guid: int, entry: int, name: str, maxhp: int = 0) -> dict:
    return {"t": 0, "e": "unit", "g": guid, "en": entry, "n": name, "mhp": maxhp}


def snap(when: int, *rows: tuple) -> dict:
    """Rows of (guid, x, y, health, target, spell being cast), the last three with defaults."""
    full = [(*row, *(100.0, 0, 0)[len(row) - 3:]) for row in rows]
    return {"t": when, "e": "snap", "hz": [], "u": [
        [guid, x, y, 80.0, 0.0, health, 0, target, 0, 0, spell, 0, 0, 0] for guid, x, y, health, target, spell in full]}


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
        unit(BOSS, baltharus.NPC_BALTHARUS, "Baltharus the Warborn"),
        unit(CLONE, baltharus.NPC_CLONE, "Baltharus the Warborn"),
        note(0, "bal.holder", TANK),
        note(60000, "bal.holder", ROGUE),
        note(62000, "bal.holder", TANK),
        note(0, "bal.duty", 1, TANK),
        note(0, "bal.duty", 3, OFFTANK),
        note(52000, "bal.duty", 2, OFFTANK),
        note(0, "bal.siphon", 0),
        note(15000, "bal.siphon", 5),
        note(25000, "bal.siphon", 0),
        note(13200, "bal.run", 4, MAGE),
        note(23000, "bal.run", 0, MAGE),
        note(39100, "bal.run", 255, PRIEST),
        note(0, "bal.stand", "walk", MAGE),
        note(4000, "bal.stand", "held", MAGE),
        note(80000, "bal.stand", "none", MAGE),
        note(0, "bal.stand", "walk", PRIEST),
        note(0, "bal.target", "boss", MAGE),
        note(0, "bal.target", "boss", TANK),
        note(0, "bal.defensive", "idle", TANK),
        note(14900, "bal.defensive", "shield wall", TANK),
        note(20000, "bal.defensive", "idle", TANK),
        note(47000, "bal.hot", "Aegis", PRIEST),
        note(30000, "bal.humancall", "Shield Wall"),
        cast(15000, BOSS, baltharus.SPELL_BLADE_TEMPEST),
        hit(15500, TANK, baltharus.SPELL_BLADE_TEMPEST_HIT),
        hit(16000, TANK, baltharus.SPELL_BLADE_TEMPEST_HIT),
        hit(16000, ROGUE, baltharus.SPELL_BLADE_TEMPEST_HIT),
        cast(70000, CLONE, baltharus.SPELL_BLADE_TEMPEST),
        snap(19000, (BOSS, 0, 0, 80, TANK), (MAGE, 0, 40), (PRIEST, 0, 26), (ROGUE, 10, 0), (TANK, 14, 0, 0)),
        *(snap(at, (BOSS, 0, 0, 40, TANK), (CLONE, 0, 30 if at > 60000 else 12, 40, OFFTANK), (TANK, 14, 0))
          for at in range(52000, 72001, 500)),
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
    ])


def saviana_pull() -> list[dict]:
    beacon, blast = saviana.SPELL_FLAME_BEACON, saviana.SPELL_CONFLAGRATION_BLAST
    return pull("saviana-ragefire", "Saviana Ragefire", [
        note(0, "sav.phase", 1),
        note(30000, "sav.phase", 2),
        note(46000, "sav.phase", 1),
        note(0, "sav.holder", TANK),
        note(0, "sav.duty", 1, TANK),
        note(0, "sav.duty", 2, OFFTANK),
        note(37000, "sav.run", 2, MAGE),
        note(47000, "sav.run", 0, MAGE),
        note(0, "sav.step", 0, PRIEST),
        note(39000, "sav.step", "stuck", PRIEST),
        note(39000, "sav.step", 1, ROGUE),
        note(42500, "sav.step", 0, ROGUE),
        note(0, "sav.enrage", 0),
        note(15000, "sav.enrage", 1),
        note(18500, "sav.enrage", 0),
        note(0, "sav.tranq", "none", MAGE),
        note(16500, "sav.tranq", "reserve", MAGE),
        note(0, "sav.defensive", "idle", TANK),
        note(10200, "sav.defensive", "icebound fortitude", TANK),
        note(0, "sav.target", "boss", ROGUE),
        cast(10000, BOSS, 74404),
        hit(12000, TANK, 74404),
        hit(12000, PRIEST, 74404),
        snap(41500, (MAGE, 0, 18), (PRIEST, 0, 0), (ROGUE, 0, 9), (PLAYER, 5, 0), (TANK, 40, 0)),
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
    armor, roar = zarithrian.SPELL_CLEAVE_ARMOR, zarithrian.SPELL_ROAR
    first, second = ADDS
    return pull("general-zarithrian", "General Zarithrian", [
        unit(first, zarithrian.NPC_FLAMECALLER, "Onyx Flamecaller"),
        unit(second, zarithrian.NPC_FLAMECALLER, "Onyx Flamecaller"),
        snap(-200, (TANK, 3010, 531), (ROGUE, 3030, 528), (MAGE, 3010, 505), (PRIEST, 3080, 528)),
        *(snap(at, (first, 3003, 501, 50, PRIEST if at < 30000 else OFFTANK)) for at in range(18000, 41001, 500)),
        *(snap(at, (second, 3003, 501, 90, OFFTANK)) for at in range(58000, 90001, 500)),
        note(0, "zar.adds", 0),
        note(28500, "zar.adds", 1),
        note(41000, "zar.adds", 0),
        note(68500, "zar.adds", 1),
        cast(85000, second, 74393),
        hit(87500, TANK, 74393, second),
        hit(87500, ROGUE, 74393, second),
        note(0, "zar.armor", 0),
        note(9000, "zar.armor", 1),
        note(24000, "zar.armor", 2),
        note(39000, "zar.armor", 3),
        note(40500, "zar.armor", 0),
        note(0, "zar.duty", 1, TANK),
        note(24000, "zar.duty", 2, TANK),
        note(6500, "zar.fear", "ward", PRIEST),
        cast(14000, BOSS, roar),
        cast(38000, BOSS, roar),
        aura(39500, TANK, roar),
        aura(39500, MAGE, roar),
        note(0, "zar.shield", "taunt", OFFTANK),
        note(0, "zar.target", "add", ROGUE),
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


def trash_pull(out: str = "mapgone", gone: int = 40000, commander_gone: int = 60000) -> list[dict]:
    """A Commander and one Invoker with an Invoker of another pack asleep beside them, from 0 to 70 s."""
    return pull("rs-trash", "Charscale Commander", [
        unit(COMMANDER, 40423, "Charscale Commander", 3000),
        unit(INVOKER, 40417, "Charscale Invoker", 1000),
        unit(SLEEPER, 40417, "Charscale Invoker", 1000),
        *(snap(at, *([(COMMANDER, 0, 30, 60.0, OFFTANK)] if at < commander_gone else []),
               *([(INVOKER, 0, 0, 20.0, TANK, rs_trash.SPELL_FLAME_WAVE if at in (9000, 9500) else 0)]
                 if at < gone else []),
               (SLEEPER, 60, 0)) for at in range(0, 70001, 500)),
        note(0, "rs.pack", "?"),
        note(0, "rs.pack", "B"),
        note(0, "rs.phase", 1),
        note(3000, "rs.phase", 2),
        note(40000, "rs.phase", 3),
        note(0, "rs.near", 1),
        note(5000, "rs.near", 0),
        note(0, "rs.rally", 0),
        note(56000, "rs.rally", 1),
        note(0, "rs.duty", 1, TANK),
        note(0, "rs.duty", 2, OFFTANK),
        note(0, "rs.stand", "held", TANK),
        note(0, "rs.target", "focus", ROGUE),
        note(9200, "rs.kick", "wave", PRIEST),
        note(9700, "rs.kick", "none", PRIEST),
        note(14000, "rs.kick", "scorch", ROGUE),
        note(9300, "rs.step", "wave", ROGUE),
        cast(6000, COMMANDER, rs_trash.SPELL_RALLYING_SHOUT),
        cast(56000, COMMANDER, rs_trash.SPELL_RALLYING_SHOUT),
        cast(9000, INVOKER, rs_trash.SPELL_FLAME_WAVE),
        cast(14000, INVOKER, 75419),
        cast(20000, INVOKER, 75419),
        hit(21500, TANK, 75419, INVOKER),
        death(50000, ROGUE, 13737, COMMANDER),
    ], out=out)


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

    def test_a_carrier_reads_its_run_and_who_was_beside_it(self):
        first, second = baltharus.brand_waves(self.trace)
        self.assertEqual(first["runs"], {ROGUE: "stays", MAGE: "run 4"})
        self.assertEqual(first["beside"][MAGE], (PRIEST, 14.0))
        self.assertEqual((first["siphon"], second["siphon"]), (5, 0))
        self.assertEqual(second["runs"], {PRIEST: "no free place"})
        self.assertIn("Frost (ranged): run 4, Mend 14 yd from him 6 s in", printed(baltharus.show_brands, self.trace))

    def test_a_tempest_names_its_victims_and_the_button(self):
        text = printed(baltharus.show_tempests, self.trace)
        self.assertIn("Baltharus: hit Bulwark (tank) x2, Shiv (melee) x1; tank button Bulwark shield wall", text)
        self.assertIn("a clone: hit nobody; tank button none", text)

    def test_a_clone_reads_its_tank_and_its_gap_after_the_pull_away(self):
        row, = baltharus.clones(self.trace)
        self.assertEqual((row["first"], row["last"], row["near"]), (52000, 72000, 30.0))
        self.assertIn("on Aegis (tank) 20 s; never nearer to Baltharus than 30 yd",
                      printed(baltharus.show_clones, self.trace))

    def test_duties_places_and_defensives(self):
        self.assertIn("Aegis (tank): waits for a clone 0:00.000-0:52.000, clone 0:52.000-1:30.000",
                      printed(baltharus.show_tanks, self.trace))
        text = printed(baltharus.show_places, self.trace)
        self.assertIn("places: 2 bot(s) had one, on it 45% of that time", text)
        self.assertIn("Mend (heal) on it 0% of 90 s", text)
        self.assertNotIn("Frost", text)
        text = printed(baltharus.show_defensives, self.trace)
        self.assertIn("tank buttons: 1", text)
        self.assertIn("0:30.000  Shield Wall", text)
        self.assertIn("HoTs before a split: 1", text)

    def test_a_holder_who_is_no_tank_is_named_with_its_time(self):
        text = printed(baltharus.show_tanks, self.trace)
        self.assertIn("Bulwark (tank) 88.0 s", text)
        self.assertIn("1:00.000  on Shiv (melee) for 2.0 s", text)

    def test_the_death_line_names_phase_and_blow(self):
        text = printed(baltharus.show_deaths, self.trace)
        self.assertIn("deaths: 1, the first at 1:01.000 in phase 2 (one clone) to spell 75126 from Baltharus", text)


class Saviana(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(saviana_pull())

    def test_a_bystander_in_the_blast_is_caught_and_a_carrier_is_not(self):
        wave, = saviana.beacon_waves(self.trace)
        self.assertEqual(wave["carriers"], {TANK: "tank on duty, stays", MAGE: "run 2", PLAYER: "real player"})
        self.assertEqual(wave["caught"], [PRIEST])
        self.assertEqual(wave["beside"][MAGE], (ROGUE, 9.0))
        text = printed(saviana.show_beacons, self.trace)
        self.assertIn("caught Mend", text)
        self.assertIn("Olaf (ranged) human: real player, Mend 5 yd from him at the blast", text)
        self.assertIn("1 stuck", text)
        self.assertIn("1 stepped aside", text)

    def test_a_removed_enrage_is_short_and_shows_fewer_novas(self):
        first, second = saviana.enrages(self.trace)
        self.assertEqual((first["t"], first["up"], first["novas"], first["shots"]),
                         (15000, 3500, 2, [(MAGE, "reserve")]))
        self.assertEqual((second["t"], second["up"], second["novas"], second["shots"]), (60000, None, 0, []))
        self.assertIn("up 3.5 s, 2 of 5 Fire Nova(s); shot at by Frost (reserve)",
                      printed(saviana.show_enrages, self.trace))

    def test_a_breath_names_whom_it_hit_and_the_button(self):
        self.assertIn("hit Bulwark (tank), Mend (heal); tank button Bulwark icebound fortitude",
                      printed(saviana.show_breaths, self.trace))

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
        text = printed(zarithrian.show_armor, self.trace)
        self.assertIn("1.5 s on a tank with more than 2", text)
        self.assertIn("a lone paladin's shield: 1", text)

    def test_a_wave_is_timed_from_its_landing(self):
        text = printed(zarithrian.show_adds, self.trace)
        self.assertIn("0:28.500  1 add(s), all dead 12.5 s from landing, no Blast Nova; "
                      "on Mend (heal) 12 s, Aegis (tank) 12 s", text)
        self.assertIn("1:08.500  1 add(s), 1 alive at the end, 1 Blast Nova(s), 2 hit(s)", text)

    def test_the_pull_names_who_stood_too_near_and_who_was_outside(self):
        seen = zarithrian.opening(self.trace)
        self.assertEqual((seen["first"], seen["near"], seen["out"]), (TANK, [(20, ROGUE)], [PRIEST]))
        self.assertIn("off the platform as the walls shut: Mend (heal)", printed(zarithrian.show_pull, self.trace))

    def test_a_roar_reads_its_answer_and_who_was_feared(self):
        first, second = zarithrian.roars(self.trace)
        self.assertEqual((first["answers"], first["feared"]), ([(PRIEST, "ward")], set()))
        self.assertEqual((second["holder"], second["feared"], second["turned"]), (TANK, {TANK, MAGE}, []))
        self.assertIn("on Bulwark (tank), feared; 2 feared; answers: none; turned on nobody else",
                      printed(zarithrian.show_roars, self.trace))

    def test_melee_is_named_as_the_blow(self):
        text = printed(zarithrian.show_deaths, self.trace)
        self.assertIn("by blow: melee from General Zarithrian x2", text)


class TrashPulls(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.trace = load(trash_pull())

    def test_a_sleeping_mob_is_no_part_of_the_pack(self):
        self.assertEqual(set(rs_trash.pack_mobs(self.trace)), {COMMANDER, INVOKER})
        text = printed(rs_trash.show_pack, self.trace)
        self.assertIn("pack: B\n", text)
        self.assertIn("1 Commander(s), 1 Invoker(s), fought for 59.5 s", text.replace("1 Invoker(s), 1 Commander(s)",
                                                                                     "1 Commander(s), 1 Invoker(s)"))
        self.assertIn("Commander dead at 0:59.500, on Aegis (tank) 60 s", text)

    def test_a_dead_pack_is_a_kill_whatever_the_end_says(self):
        for recorded in ("mapgone", "idle", "wipe"):
            self.assertEqual(rs_trash.pull_outcome(load(trash_pull(recorded))), ("kill", recorded))
        self.assertIn("judged: kill (the end record says mapgone)", printed(rs_trash.show_banner, self.trace))
        self.assertEqual(rs_trash.pull_progress(self.trace), (0.0, "0% of the pack, 0 of 2 mob(s) alive"))

    def test_a_living_commander_is_no_kill(self):
        records = trash_pull(commander_gone=99999)
        self.assertEqual(rs_trash.pull_outcome(load(records)), ("mapgone", None))
        self.assertEqual(rs_trash.pull_progress(load(records)), (45.0, "45% of the pack, 1 of 2 mob(s) alive"))

    def test_half_the_roster_dead_is_a_wipe(self):
        fallen = [death(65000, guid, 0, COMMANDER) for guid in (TANK, OFFTANK, MAGE)]
        records = trash_pull(commander_gone=99999)
        self.assertEqual(rs_trash.pull_outcome(load(records[:-1] + fallen + records[-1:])), ("wipe", "mapgone"))
        self.assertEqual(rs_trash.pull_outcome(load(records[:-1] + fallen[:2] + records[-1:])), ("mapgone", None))

    def test_a_trace_without_a_fight_keeps_its_end(self):
        trace = load(pull("rs-trash", "Charscale Elite", [], out="idle"))
        self.assertEqual(rs_trash.pull_outcome(trace), ("idle", None))
        self.assertIsNone(rs_trash.pull_progress(trace))

    def test_a_shout_counts_the_mobs_in_reach_and_under_it(self):
        self.assertEqual(rs_trash.shouts(self.trace),
                         [{"t": 6000, "near": 0, "under": 0}, {"t": 56000, "near": 0, "under": 1}])
        self.assertIn("0 pack mob(s) in reach, nobody under it", printed(rs_trash.show_shouts, self.trace))

    def test_a_cut_flame_wave_and_the_scorches(self):
        text = printed(rs_trash.show_waves, self.trace)
        self.assertIn("cut after 0.5 s by Mend; hit nobody; 1 bot(s) stepped out", text)
        self.assertIn("Scorches: 2 cast, 1 landed; kicked by Shiv 1", text)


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
        pulls = (baltharus_pull(), saviana_pull(), zarithrian_pull(), halion_pull(), trash_pull())
        for reader, records in zip(READERS, pulls):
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

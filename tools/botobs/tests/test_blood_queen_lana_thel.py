"""Tests for the Blood-Queen Lana'thel reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic 25N pull pins each section, and the shared v14 fixture shows every section reads empty on
a trace that is not the Blood-Queen rather than raising.
"""
from __future__ import annotations

import collections
import contextlib
import io
import json
import pathlib
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import blood_queen_lana_thel as bql  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"

CREATURE = 1 << 32
QUEEN = CREATURE | 950
BULWARK = 7601  # main tank
AEGIS = 7602    # mirror tank
MEND = 7603     # healer
ARCANE = 7604   # ranged
SHIV = 7605     # melee
ARKOS = 7606    # human ranged

ROSTER = ((BULWARK, "Bulwark", "tank", 0), (AEGIS, "Aegis", "tank", 0), (MEND, "Mend", "heal", 0),
          (ARCANE, "Arcane", "ranged", 0), (SHIV, "Shiv", "melee", 0), (ARKOS, "Arkos", "ranged", 1))


def note(when: int, guid: int, key: str, value: str) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": value}


def aura(when: int, guid: int, spell: int, removed: int = 0) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": QUEEN, "sp": spell, "r": removed}


def mirrored(when: int, guid: int, amount: int) -> dict:
    return {"t": when, "e": "dmg", "s": BULWARK, "d": guid, "sp": 70821, "a": amount}


def mana(when: int, guid: int, pct: float) -> dict:
    return {"t": when, "e": "snap", "u": [[guid, 4600.0, 2770.0, 400.1, 0.0, 80, pct, 0]]}


def pull(boss: str = "blood-queen-lana-thel") -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1789800000000, "map": 631, "inst": 5, "diff": 1, "boss": boss,
         "bin": 1789799000000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 2, "iccbuffs": 0},
         "roster": [{"g": guid, "n": name, "r": role, "c": "mage", "h": human}
                    for guid, name, role, human in ROSTER]},
        {"t": 0, "e": "pull", "boss": boss, "src": "bossstate"},
        {"t": 1, "e": "unit", "g": QUEEN, "en": 37955, "n": "Blood-Queen Lana'thel", "lvl": 83, "b": 1},
        {"t": 1, "e": "spell", "sp": 871, "n": "Shield Wall"},
        {"t": 1, "e": "spell", "sp": 32375, "n": "Mass Dispel"},
        note(100, BULWARK, "bql.phase", "ground"),
        note(127000, BULWARK, "bql.phase", "center"),
        note(127100, MEND, "bql.phase", "center"),
        note(135000, MEND, "bql.phase", "air"),
        note(147000, BULWARK, "bql.phase", "ground"),
        # Roles; Aegis is held off her until the first vampire, Shiv braked once later on.
        note(50, BULWARK, "bql.tank", "1"),
        note(50, AEGIS, "bql.tank", "2"),
        note(60, BULWARK, "bql.target", "boss"),
        note(60, AEGIS, "bql.target", "brake"),
        note(60, AEGIS, "bql.brake", "1"),
        note(15500, AEGIS, "bql.brake", "0"),
        note(15500, AEGIS, "bql.target", "boss"),
        note(60, SHIV, "bql.target", "boss"),
        note(15000, SHIV, "bql.target", "bite"),
        note(18100, SHIV, "bql.target", "boss"),
        note(50000, SHIV, "bql.brake", "1"),
        note(50000, SHIV, "bql.target", "brake"),
        note(52000, SHIV, "bql.brake", "0"),
        note(52000, SHIV, "bql.target", "boss"),
        note(95000, SHIV, "bql.target", "kill"),
        note(100000, SHIV, "bql.target", "boss"),
        note(20, SHIV, "bql.hold", "1"),
        note(20, MEND, "bql.hold", "1"),
        aura(2400, SHIV, 70838),
        mirrored(3000, SHIV, 12000),
        aura(4900, SHIV, 70838, 1),
        aura(4900, AEGIS, 70838),
        note(5000, SHIV, "bql.hold", "0"),
        note(5000, MEND, "bql.hold", "0"),
        mirrored(5500, AEGIS, 20500),
        mirrored(7000, AEGIS, 20000),
        mana(60500, MEND, 55),
        mana(120500, MEND, 30),
        mana(122000, MEND, 3),
        {"t": 123000, "e": "cast", "s": SHIV, "sp": 29166, "tgt": MEND},
        # Shiv is handed Mend, then Arcane once Mend took a shadow, and bites, round a shadow on the way;
        # Mend never bites.
        aura(15000, SHIV, 71474),
        note(15100, SHIV, "bql.bite", f"{MEND}"),
        note(15200, SHIV, "bql.bitehold", "2"),
        note(16000, SHIV, "bql.bitehold", "0"),
        note(15500, SHIV, "bql.bite", f"{ARCANE}"),
        note(15600, SHIV, "bql.detour", "via"),
        note(16500, SHIV, "bql.detour", "none"),
        aura(18000, SHIV, 71474, 1),
        aura(18000, SHIV, 71525),
        note(18100, SHIV, "bql.bite", "0"),
        aura(75000, MEND, 71474),
        note(75100, MEND, "bql.bite", f"{AEGIS}"),
        aura(90000, MEND, 71474, 1),
        aura(90000, MEND, 70923),
        note(90200, ARCANE, "bql.cc", f"{MEND}"),
        # Arcane runs out of CC, nobody else can land one, and Mend is killed.
        note(93000, ARCANE, "bql.cc", "0"),
        note(95000, MEND, "bql.kill", "1"),
        aura(100000, MEND, 70923, 1),
        note(100100, MEND, "bql.kill", "0"),
        # One Pact: both bots walk to the meeting place, then to the human, who carries none of the probes.
        aura(20000, ARCANE, 71340),
        aura(20000, SHIV, 71340),
        aura(20000, ARKOS, 71340),
        note(20100, ARCANE, "bql.pact", "4603.7 2761.4"),
        note(20100, SHIV, "bql.pact", "4603.7 2761.4"),
        note(23000, ARCANE, "bql.pact", "human"),
        note(23000, SHIV, "bql.pact", "human"),
        aura(24000, ARCANE, 71340, 1),
        aura(24000, SHIV, 71340, 1),
        aura(24000, ARKOS, 71340, 1),
        note(24100, ARCANE, "bql.pact", "none"),
        note(24100, SHIV, "bql.pact", "none"),
        note(20100, MEND, "bql.pactcover", "2"),
        note(20600, MEND, "bql.pactcover", "0"),
        note(8000, SHIV, "bql.firstvampire", "1"),
        note(15100, SHIV, "bql.firstvampire", "0"),
        # Swarming Shadows on Arcane: warning aura, then the trail; it switches lanes once.
        aura(30000, ARCANE, 71264),
        aura(32000, ARCANE, 71264, 1),
        aura(32000, ARCANE, 71265),
        note(30100, ARCANE, "bql.curve", "1"),
        note(33000, ARCANE, "bql.curve", "3"),
        aura(38000, ARCANE, 71265, 1),
        note(38200, ARCANE, "bql.curve", "0"),
        note(10, ARCANE, "bql.slot", "3"),
        note(40000, ARCANE, "bql.slot", "5"),
        note(40000, MEND, "bql.dodge", "clear"),
        note(41000, MEND, "bql.dodge", "none"),
        note(10, MEND, "bql.slot", "4"),
        note(10, SHIV, "bql.group", "1"),
        note(127100, SHIV, "bql.airslot", "29"),
        note(140000, SHIV, "bql.airslot", "0"),
        # Incite Terror fears four; Mend, warded, Mass Dispels Arcane and Shiv free, the other two run it out.
        aura(127200, ARCANE, 73070),
        aura(127200, SHIV, 73070),
        aura(127200, BULWARK, 73070),
        aura(127300, ARKOS, 73070),
        note(127400, MEND, "bql.massdispel", f"{ARCANE}"),
        {"t": 129000, "e": "cast", "s": MEND, "sp": 32375, "tgt": ARCANE},
        aura(129000, ARCANE, 73070, 1),
        aura(129000, SHIV, 73070, 1),
        note(129100, MEND, "bql.massdispel", "0"),
        aura(131200, BULWARK, 73070, 1),
        aura(131300, ARKOS, 73070, 1),
        note(50, ARCANE, "bql.wardkeeper", "1"),
        note(119000, MEND, "bql.tremor", "37"),
        note(119000, SHIV, "bql.tremorparty", f"{MEND}"),
        note(119000, ARKOS, "bql.tremorparty", f"{MEND}"),
        note(140000, MEND, "bql.tremor", "0"),
        note(140000, SHIV, "bql.tremorparty", "0"),
        note(140000, ARKOS, "bql.tremorparty", "0"),
        # Bulwark under 40%: offered Shield Wall, casts it a second later.
        note(60000, BULWARK, "bql.defensive", "shield wall"),
        {"t": 61000, "e": "cast", "s": BULWARK, "sp": 871, "tgt": BULWARK},
        note(66000, BULWARK, "bql.defensive", "idle"),
        note(50, MEND, "bql.coversave", "0"),
        note(50, MEND, "bql.healskip", "0"),
        note(50, MEND, "bql.mirrorhealer", "1"),
        note(50, ARCANE, "bql.bitewait", "0"),
        note(50, ARCANE, "bql.bitecall", "0"),
        note(50, MEND, "bql.groupspot", "none"),
        note(50, BULWARK, "bql.tankstand", "spot"),
        {"t": 160000, "e": "end", "out": "kill"},
    ]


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


class Phases(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(bql.show_phases, load(pull())), (
            "PHASES\n"
            "  bql.phase, each step from the first bot to note it\n"
            "\n"
            "         from       held  phase\n"
            "     0:00.100   2:06.900  ground\n"
            "     2:07.000   0:08.000  center\n"
            "     2:15.000   0:12.000  air\n"
            "     2:27.000   0:13.000  ground\n"))


class Targets(unittest.TestCase):
    def test_branches_and_brakes_per_bot(self):
        self.assertEqual(printed(bql.show_targets, load(pull())), (
            "TARGETS\n"
            "  per bot: spans of each resolver branch, threat brake spans\n"
            "\n"
            "    Aegis  boss 1, brake 1  brake 1\n"
            "    Bulwark  boss 1  brake 0\n"
            "    Shiv  boss 4, brake 1, bite 1, kill 1  brake 1\n"))


class Tanks(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(bql.show_tanks, load(pull())), (
            "TANKS\n"
            "  per tank: its role, from when\n"
            "\n"
            "    Aegis  mirror 0:00.050\n"
            "    Bulwark  main 0:00.050\n"))


class Mirror(unittest.TestCase):
    def test_rows_read_carrier_role_and_damage(self):
        rows = bql.mirror_rows(load(pull()))
        self.assertEqual([(row["carrier"], row["start"], row["stop"], row["role"], row["damage"], row["died"])
                          for row in rows], [
            (SHIV, 2400, 4900, "-", 12000, False),
            (AEGIS, 4900, 160000, "mirror", 40500, False),
        ])

    def test_a_death_while_linked_is_marked(self):
        rows = bql.mirror_rows(load(pull() + [{"t": 4500, "e": "death", "g": SHIV, "killer": BULWARK}]))
        self.assertTrue(rows[0]["died"])

    def test_section(self):
        self.assertEqual(printed(bql.show_mirror, load(pull())), (
            "MIRROR\n"
            "  2 Blood Mirror link(s): the player carrying 70838, its bql.tank role, the mirrored damage it took\n"
            "\n"
            "     0:02.400   0:02.500  Shiv (melee, -)  12.0k\n"
            "     0:04.900   2:35.100  Aegis (tank, mirror)  40.5k\n"
            "  opening hold released 0:05.000\n"))


def landing() -> list[dict]:
    return [
        {"t": 1, "e": "spell", "sp": 11578, "n": "Charge"},
        note(146000, BULWARK, "bql.tankstand", "fouled"),
        {"t": 147500, "e": "cast", "s": BULWARK, "sp": 11578, "tgt": QUEEN},
        note(148000, BULWARK, "bql.tankstand", "shift"),
        aura(149000, SHIV, 70838),
        place(153000, (QUEEN, 4621.51, 2769.42), (BULWARK, 4630.71, 2769.42)),
    ]


class Landings(unittest.TestCase):
    def test_rows_read_the_main_tank_its_leaps_and_the_links_off_the_mirror(self):
        rows = bql.landing_rows(load(pull() + landing()))
        self.assertEqual([(row["t"], row["main"], round(row["her"], 1), round(row["tank"], 1), row["stand"],
                           row["leaps"], row["links"]) for row in rows],
                         [(147000, BULWARK, 9.2, 0.0, ["fouled", "shift"], [(147500, "Charge")],
                           [(SHIV, 149000)])])

    def test_section(self):
        self.assertEqual(printed(bql.show_landings, load(pull() + landing())), (
            "LANDINGS\n"
            "  1 landing(s): her and the main tank's distance off the tank spot 6 s later, its bql.tankstand, its"
            " leaps, Blood Mirror carriers other than the mirror tank in 15 s\n"
            "\n"
            "     2:27.000  her 9.2 yd, Bulwark 0.0 yd, stand fouled, shift; leaps Charge 2:27.500;"
            " links Shiv (melee) 2:29.000\n"))

    def test_a_pull_she_never_left_reads_so(self):
        records = [rec for rec in pull() if rec.get("k") != "bql.phase"]
        self.assertEqual(printed(bql.show_landings, load(records)), "LANDINGS\n  she never landed\n")


class Mana(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(bql.show_mana, load(pull())), (
            "MANA\n"
            "  per healer: mana % at each mark, when it first fell under 5%; Innervates cast\n"
            "\n"
            "    healer      1:00  2:00  3:00  4:00  5:00  dry\n"
            "    Mend          55    30     -     -     -  2:02.000\n"
            "  innervate  2:03.000 Shiv -> Mend (heal)\n"))


def heals() -> list[dict]:
    return [
        {"t": 6000, "e": "heal", "s": MEND, "d": AEGIS, "sp": 48071, "a": 15000, "oh": 3000},
        {"t": 8000, "e": "heal", "s": SHIV, "d": SHIV, "sp": 48071, "a": 2000, "oh": 0},
        {"t": 7000, "e": "abs", "s": MEND, "d": AEGIS, "sp": 48066, "a": 4000},
        {"t": 9000, "e": "dmg", "s": QUEEN, "d": MEND, "sp": 71481, "a": 1200},
        {"t": 9500, "e": "dmg", "s": SHIV, "d": QUEEN, "sp": 1, "a": 50000},
        {"t": 40000, "e": "dmg", "s": QUEEN, "d": BULWARK, "sp": 1, "a": 9000, "ab": 1000},
        {"t": 170000, "e": "dmg", "s": QUEEN, "d": BULWARK, "sp": 1, "a": 9000},
    ]


class Heal(unittest.TestCase):
    def test_rows_split_healers_from_everyone_else_on_players_only(self):
        self.assertEqual(bql.heal_rows(load(pull() + heals())), [
            {"start": 0, "taken": 53700, "healers": 12000, "others": 2000, "absorbed": 4000, "over": 3000},
            {"start": 30000, "taken": 10000, "healers": 0, "others": 0, "absorbed": 0, "over": 0},
        ])

    def test_section(self):
        self.assertEqual(printed(bql.show_heal, load(pull() + heals())), (
            "HEAL\n"
            "  per 30 s, in k: damage the players took against effective healing from healers and from"
            " everyone else, absorbs, overhealing\n"
            "\n"
            "      from     taken   healers    others  absorbed      over\n"
            "      0:00        54        12         2         4         3\n"
            "      0:30        10         0         0         0         0\n"))


def dealt(when: int, *rows: tuple[int, int]) -> dict:
    return {"t": when, "e": "snap", "u": [[guid, 4600.0, 2770.0, 400.1, 0.0, 90, 50, 0, 0, 0, 0, amount]
                                          for guid, amount in rows]}


class Bites(unittest.TestCase):
    def test_rows_read_picks_and_outcome(self):
        rows = bql.bite_rows(load(pull()))
        self.assertEqual([(row["biter"], row["start"], row["stop"], row["picks"], row["outcome"]) for row in rows], [
            (SHIV, 15000, 18000, [f"{MEND}", f"{ARCANE}"], "bit"),
            (MEND, 75000, 90000, [f"{AEGIS}"], "frenzy"),
        ])

    def test_a_pick_handed_before_the_frenzy_counts_only_if_still_held_then(self):
        records = [rec for rec in pull() if rec.get("k") != "bql.bite"] + [
            note(8000, SHIV, "bql.bite", f"{ARKOS}"), note(9000, SHIV, "bql.bite", f"{ARCANE}"),
            note(18100, SHIV, "bql.bite", "0")]
        self.assertEqual([row["picks"] for row in bql.bite_rows(load(records))], [[f"{ARCANE}"], []])

    def test_a_damage_dealer_is_ranked_among_those_a_bite_could_take(self):
        records = pull() + [dealt(15400, (ARCANE, 300000), (ARKOS, 500000), (SHIV, 900000), (MEND, 1000))]
        rows = bql.bite_rows(load(records))
        self.assertEqual(rows[0]["ranks"], [None, (2, 2)])

    def test_a_vampire_or_a_dead_player_is_not_ranked_against(self):
        records = pull() + [dealt(15400, (ARCANE, 300000), (ARKOS, 500000)),
                            {"t": 15200, "e": "death", "g": ARKOS, "killer": QUEEN}]
        self.assertEqual(bql.bite_rows(load(records))[0]["ranks"], [None, (1, 1)])
        records = pull() + [dealt(15400, (ARCANE, 300000), (ARKOS, 500000)), aura(14000, ARKOS, 71473)]
        self.assertEqual(bql.bite_rows(load(records))[0]["ranks"], [None, (1, 1)])

    def test_a_pick_pausing_its_stand_walk_is_summed_inside_the_window_only(self):
        records = pull() + [note(16000, ARCANE, "bql.bitewait", "1"), note(17200, ARCANE, "bql.bitewait", "0"),
                            note(50000, ARCANE, "bql.bitewait", "1"), note(51000, ARCANE, "bql.bitewait", "0"),
                            note(80000, ARKOS, "bql.bitewait", "1"), note(82000, ARKOS, "bql.bitewait", "0")]
        self.assertEqual([row["paused"] for row in bql.bite_rows(load(records))], [1200, 0])

    def test_section(self):
        records = pull() + [dealt(15400, (ARCANE, 300000), (ARKOS, 500000)),
                            note(16000, ARCANE, "bql.bitewait", "1"), note(17200, ARCANE, "bql.bitewait", "0")]
        self.assertEqual(printed(bql.show_bites, load(records)), (
            "BITES\n"
            "  2 frenzy window(s): the biter, each player it was handed (a damage dealer with its rank by damage"
            " done among those a bite could take), how long they paused a stand walk for it, how it ended\n"
            "\n"
            "     0:15.000   0:03.000  Shiv  Mend (heal) -> Arcane (ranged, #2 of 2)  paused 1.2 s  bit\n"
            "     1:15.000   0:15.000  Mend  Aegis (tank)  frenzy\n"))


class Vampires(unittest.TestCase):
    def test_marks_count_vampires_and_sum_essence_and_frenzy_seconds(self):
        self.assertEqual(bql.vampire_marks(load(pull())), [(60000, 1, 42.0, 3.0), (120000, 1, 102.0, 18.0)])

    def test_waves_read_bite_delays_misses_and_holds(self):
        records = pull() + [aura(20000, ARCANE, 71474), aura(22500, ARCANE, 71474, 1), aura(22500, ARCANE, 71525)]
        waves = bql.vampire_waves(load(records))
        self.assertEqual([(wave["start"], wave["frenzied"], wave["bit"], wave["not"], dict(wave["held"]))
                          for wave in waves], [(15000, 2, [3000, 2500], 0, {"2": 800}), (75000, 1, [], 1, {})])

    def test_section(self):
        self.assertEqual(printed(bql.show_vampires, load(pull())), (
            "VAMPIRES\n"
            "  vampires at each minute, the Essence (+100% damage) and Frenzy seconds summed over the roster so far;"
            " each Frenzy wave: the bite delays and bql.bitehold holds\n"
            "\n"
            "     1:00   1 vampire(s)  essence   42.0 s  frenzy   3.0 s\n"
            "     2:00   1 vampire(s)  essence  102.0 s  frenzy  18.0 s\n"
            "    wave 0:15.000  1 frenzied: bit after 3.0 s; held ground 0.8 s\n"
            "    wave 1:15.000  1 frenzied: 1 did not bite\n"))


SALVE = 7607


def collisions() -> list[dict]:
    records = pull()
    records[0]["roster"].append({"g": SALVE, "n": "Salve", "r": "heal", "c": "priest", "h": 0})
    return records + [
        {"t": 1, "e": "spell", "sp": 48782, "n": "Holy Light"},
        {"t": 1, "e": "spell", "sp": 48071, "n": "Flash Heal"},
        {"t": 1, "e": "spell", "sp": 48068, "n": "Renew"},
        {"t": 50900, "e": "snap", "u": [[SHIV, 4600.0, 2770.0, 400.1, 0.0, 40, 0, 0]]},
        {"t": 50000, "e": "cast", "s": MEND, "sp": 48782, "tgt": SHIV, "ct": 2500},
        {"t": 51000, "e": "cast", "s": SALVE, "sp": 48782, "tgt": SHIV, "ct": 2500},
        {"t": 52500, "e": "heal", "s": MEND, "d": SHIV, "sp": 48782, "a": 20000, "oh": 0},
        {"t": 53500, "e": "heal", "s": SALVE, "d": SHIV, "sp": 48782, "a": 20000, "oh": 15000},
        {"t": 55000, "e": "cast", "s": SALVE, "sp": 48071, "tgt": BULWARK, "ct": 1500},
        {"t": 55500, "e": "cast", "s": MEND, "sp": 48071, "tgt": BULWARK, "ct": 1500},
        {"t": 56500, "e": "heal", "s": SALVE, "d": BULWARK, "sp": 48071, "a": 10000, "oh": 0},
        {"t": 57000, "e": "heal", "s": MEND, "d": BULWARK, "sp": 48071, "a": 10000, "oh": 5000},
        {"t": 58000, "e": "cast", "s": MEND, "sp": 48068, "tgt": SHIV, "ct": 1500},
        {"t": 59000, "e": "cast", "s": SALVE, "sp": 48782, "tgt": ARCANE, "ct": 2500},
        note(51000, MEND, "bql.healskip", f"{ARCANE}"),
        note(51100, MEND, "bql.healskip", "0"),
    ]


class Collisions(unittest.TestCase):
    def test_rows(self):
        row = bql.collision_rows(load(collisions()))
        self.assertEqual((row["casts"], row["colliding"], dict(row["targets"]), row["handoffs"]),
                         (4, 2, {"tank": 1, "25-65%": 1}, 1))
        self.assertEqual((row["amount"]["colliding"], row["over"]["colliding"], row["over"]["rest"]), (30000, 20000, 0))

    def test_section(self):
        self.assertEqual(printed(bql.show_collisions, load(collisions())), (
            "COLLISIONS\n"
            "  4 direct heals with a cast time landed from the healers, 2 started on a player another healer's was"
            " still being cast on\n"
            "  overhealing: those 67%, the rest 0%\n"
            "  those by target: tank 1, 25-65% 1\n"
            "  bql.healskip: 1 heal(s) sent to another player\n"))


def mirror_heals() -> list[dict]:
    records = pull()
    records[0]["roster"].append({"g": SALVE, "n": "Salve", "r": "heal", "c": "priest", "h": 0})
    return records + [
        aura(1000, BULWARK, 53563),
        {"t": 2000, "e": "snap", "u": [[AEGIS, 4632.2, 2770.9, 401.7, 0.0, 90], [MEND, 4582.5, 2758.2, 400.1, 0.0, 100],
                                       [SALVE, 4612.5, 2771.2, 400.1, 0.0, 100]]},
        {"t": 4500, "e": "snap", "u": [[MEND, 4605.0, 2758.2, 400.1, 0.0, 100]]},
        {"t": 30000, "e": "snap", "u": [[MEND, 4582.5, 2758.2, 400.1, 0.0, 100]]},
        aura(31000, BULWARK, 53563, 1),
        aura(31000, AEGIS, 53563),
        aura(41000, AEGIS, 53563, 1),
        {"t": 20000, "e": "heal", "s": MEND, "d": AEGIS, "sp": 48782, "a": 15000, "oh": 3000},
        {"t": 21000, "e": "heal", "s": MEND, "d": ARCANE, "sp": 48782, "a": 4000, "oh": 0},
        {"t": 22000, "e": "heal", "s": SALVE, "d": AEGIS, "sp": 48071, "a": 5000, "oh": 5000},
        {"t": 23000, "e": "heal", "s": SALVE, "d": SHIV, "sp": 48071, "a": 6000, "oh": 0},
        {"t": 24000, "e": "heal", "s": SHIV, "d": AEGIS, "sp": 1, "a": 1000, "oh": 0},
        {"t": 50000, "e": "cast", "s": SALVE, "sp": 48071, "tgt": AEGIS},
        {"t": 62000, "e": "cast", "s": MEND, "sp": 48782, "tgt": AEGIS},
        {"t": 64000, "e": "cast", "s": MEND, "sp": 48782, "tgt": ARCANE},
        {"t": 66000, "e": "cast", "s": SALVE, "sp": 48071, "tgt": SHIV},
        {"t": 70000, "e": "death", "g": AEGIS, "killer": BULWARK},
        {"t": 75000, "e": "heal", "s": MEND, "d": AEGIS, "sp": 48782, "a": 9000, "oh": 0},
    ]


class MirrorHeal(unittest.TestCase):
    def test_rows(self):
        row = bql.mirror_heal_rows(load(mirror_heals()))
        self.assertEqual((row["mirror"], row["start"], row["stop"], row["died"], row["others"], row["beacon"],
                          row["beacon_main"]), (AEGIS, 50, 70000, True, 1000, 10000, 30000))
        self.assertEqual(row["healers"][MEND], {"on": 12000, "all": 16000, "last": 2, "last_on": 1, "assigned": True})
        self.assertEqual(row["healers"][SALVE], {"on": 0, "all": 6000, "last": 1, "last_on": 0, "assigned": False})

    def test_a_mirror_that_lives_has_no_last_casts(self):
        row = bql.mirror_heal_rows(load(mirror_heals()[:-2]))
        self.assertEqual((row["stop"], row["died"], row["healers"][MEND]["last"]), (160000, False, None))

    def test_opening_reach_reads_the_holder_in_the_first_20_s(self):
        row = bql.mirror_heal_rows(load(mirror_heals()))
        self.assertEqual(row["opening_out"], 2500)
        self.assertAlmostEqual(row["opening_far"], 51.3, places=1)

    def test_section(self):
        self.assertEqual(printed(bql.show_mirror_heal, load(mirror_heals())), (
            "MIRRORHEAL\n"
            "  the mirror tank Aegis (tank) from 0:00.050 until it died at 1:10.000; Beacon of Light on it 14%, on the"
            " main tank 42%\n"
            "  its first 20 s: 2.5 s with no bql.mirrorhealer holder within 38.5 yd of it, the nearest at most 51.3 yd"
            " off\n"
            "  per healer while it lived: effective healing on it in k and its share of the healer's, casts on a player"
            " in its last 10 s and those on it; * holds bql.mirrorhealer\n"
            "\n"
            "    healer         on it  share  last\n"
            "    Mend *            12    75%  1 of 2\n"
            "    Salve              0     0%  0 of 1\n"
            "    others             1\n"))


def redirects() -> list[dict]:
    return pull() + [
        {"t": 30000, "e": "cast", "s": SHIV, "sp": 57934, "tgt": BULWARK},
        {"t": 40000, "e": "cast", "s": ARCANE, "sp": 34477, "tgt": AEGIS},
        {"t": 60000, "e": "cast", "s": SHIV, "sp": 57934, "tgt": ARCANE},
    ]


class Redirects(unittest.TestCase):
    def test_rows_split_by_tank_role(self):
        rows = bql.redirect_rows(load(redirects()))
        self.assertEqual([(row["guid"], row["spell"], row["casts"], row["cap"], row["main"], row["mirror"],
                           row["tank"], row["other"]) for row in rows], [
            (ARCANE, "Misdirection", 1, 6, 0, 1, 0, 0),
            (SHIV, "Tricks", 2, 6, 1, 0, 0, 1),
        ])

    def test_section(self):
        self.assertEqual(printed(bql.show_redirects, load(redirects())), (
            "REDIRECTS\n"
            "  casts against the 30 s cooldown, by target: her bql.tank main tank, the mirror, another tank,"
            " anyone else\n"
            "\n"
            "    bot             spell         casts  cap  main  mirror  tank  other\n"
            "    Arcane          Misdirection      1    6     0       1     0      0\n"
            "    Shiv            Tricks            2    6     1       0     0      1\n"))


class Cc(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(bql.show_cc, load(pull())), (
            "CC\n"
            "  1 mind-controlled vampire(s): the bots bql.cc set on each, when bql.kill marked it\n"
            "\n"
            "     1:30.000   0:10.000  Mend  Arcane  kill 1:35.000\n"))


def carriers() -> list[dict]:
    """Three shadows: Shiv's runs through the Incite Terror, feared and killed; Mend's ends before it
    lands; Aegis wards itself on her walk and stays free."""
    return [
        aura(126000, SHIV, 71264),
        aura(128000, SHIV, 71264, 1),
        aura(128000, SHIV, 71265),
        aura(134000, SHIV, 71265, 1),
        {"t": 133000, "e": "death", "g": SHIV, "killer": QUEEN},
        aura(119000, MEND, 71264),
        aura(121000, MEND, 71264, 1),
        aura(121000, MEND, 71265),
        aura(127000, MEND, 71265, 1),
        {"t": 1, "e": "spell", "sp": 6346, "n": "Fear Ward"},
        aura(125000, AEGIS, 71264),
        aura(127000, AEGIS, 71264, 1),
        aura(127000, AEGIS, 71265),
        aura(133000, AEGIS, 71265, 1),
        {"t": 125500, "e": "cast", "s": AEGIS, "sp": 6346, "tgt": AEGIS},
    ]


def keeper_ward() -> list[dict]:
    return [{"t": 126500, "e": "aura", "d": SHIV, "s": ARCANE, "sp": 6346, "r": 0}]


def tremors() -> list[dict]:
    return [
        {"t": 1, "e": "spell", "sp": 8143, "n": "Tremor Totem"},
        {"t": 116000, "e": "cast", "s": MEND, "sp": 8143, "tgt": MEND},
        {"t": 126000, "e": "cast", "s": MEND, "sp": 8143, "tgt": MEND},
    ]


class Fear(unittest.TestCase):
    def test_waves_count_the_dispelled(self):
        waves = bql.fear_waves(load(pull()))
        self.assertEqual([(wave["start"], len(wave["feared"]), wave["early"]) for wave in waves], [(127200, 4, 2)])
        self.assertEqual(waves[0]["priests"], {MEND: {"centres": [f"{ARCANE}"], "casts": [129000]}})
        self.assertEqual(waves[0]["carriers"], [])
        self.assertEqual(waves[0]["tremors"], [])

    def test_a_carrier_mid_trail_is_read_with_its_fear_guard_and_death(self):
        waves = bql.fear_waves(load(pull() + carriers()))
        self.assertEqual(waves[0]["carriers"], [
            {"carrier": AEGIS, "held": None, "guard": (125500, 6346), "ward": None, "died": False},
            {"carrier": SHIV, "held": 1800, "guard": None, "ward": None, "died": True},
        ])

    def test_a_ward_from_another_priest_is_read_on_the_carrier(self):
        waves = bql.fear_waves(load(pull() + carriers() + keeper_ward()))
        self.assertEqual(waves[0]["carriers"][1]["ward"], (126500, ARCANE))

    def test_every_ward_the_keeper_cast_is_listed(self):
        self.assertEqual(bql.keeper_wards(load(pull())), {ARCANE: []})
        spent = [{"t": 60000, "e": "aura", "d": BULWARK, "s": ARCANE, "sp": 6346, "r": 0},
                 {"t": 70000, "e": "aura", "d": BULWARK, "s": ARCANE, "sp": 6346, "r": 1}]
        self.assertEqual(bql.keeper_wards(load(pull() + spent + keeper_ward())),
                         {ARCANE: [(60000, BULWARK), (126500, SHIV)]})

    def test_the_last_tremor_drop_is_read_with_its_pulse_and_party(self):
        waves = bql.fear_waves(load(pull() + tremors()))
        self.assertEqual(waves[0]["tremors"], [{
            "shaman": MEND, "drop": 126000, "pulse": 129000, "party": [SHIV, ARKOS],
            "feared": [SHIV, ARKOS], "freed": [SHIV],
        }])

    def test_section(self):
        self.assertEqual(printed(bql.show_fear, load(pull() + carriers() + keeper_ward() + tremors())), (
            "FEAR\n"
            "  1 Incite Terror(s): players feared and freed early, each priest's Mass Dispel centres and casts,"
            " each Tremor Totem's pulse and party, a shadows carrier mid-trail;"
            " ward keeper Arcane (warded Shiv 2:06.500)\n"
            "\n"
            "     2:07.200  feared 4, freed early 2\n"
            "      Mend  on Arcane (ranged)  cast +1.8s\n"
            "      tremor Mend  drop -1.2s, pulse +1.8s, party 2: feared 2, freed by it 1\n"
            "      shadows Aegis (tank)  not feared, guard Fear Ward 6346 -1.7s\n"
            "      shadows Shiv (melee)  feared 1.8s, guard none, ward from Arcane -0.7s, died\n"))


def snap(when: int, queen_pct: float, dead: tuple[int, ...] = ()) -> dict:
    rows = [[QUEEN, 4630.0, 2769.0, 401.7, 0.0, queen_pct, 0.0, 0]]
    rows += [[guid, 4600.0, 2770.0, 400.1, 0.0, 0.0 if guid in dead else 100.0, 50.0, 0] for guid, *_ in ROSTER]
    return {"t": when, "e": "snap", "u": rows}


class Pace(unittest.TestCase):
    def test_rows_read_each_minute_and_the_berserk_in_time_order(self):
        records = pull() + [snap(60200, 80.0), snap(120100, 55.0, (SHIV,)), snap(150100, 20.0, (SHIV, ARKOS)),
                            {"t": 150000, "e": "cast", "s": QUEEN, "sp": 26662, "tr": 1}]
        self.assertEqual(bql.pace_rows(load(records)), [
            ("1:00", 60000, 80.0, 6), ("2:00", 120000, 55.0, 5), ("Berserk", 150000, 20.0, 4)])

    def test_section(self):
        self.assertEqual(printed(bql.show_pace, load(pull() + [snap(60200, 80.0)])), (
            "PACE\n"
            "  her health and the players alive at each minute and at her Berserk\n"
            "\n"
            "    1:00                80.0%  6 alive\n"))

    def test_no_sample_of_her(self):
        self.assertEqual(printed(bql.show_pace, load(pull())), "PACE\n  her health never sampled\n")


class Pact(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(bql.show_pact, load(pull())), (
            "PACT\n"
            "  3 Pact member window(s): each member and the places bql.pact noted for it\n"
            "\n"
            "     0:20.000   0:04.000  Arcane  4603.7 2761.4 -> human\n"
            "     0:20.000   0:04.000  Shiv  4603.7 2761.4 -> human\n"
            "     0:20.000   0:04.000  Arkos human  -\n"))


def meets() -> list[dict]:
    return pull() + [
        note(13500, ARCANE, "bql.bitecall", "1"),
        note(18100, ARCANE, "bql.bitecall", "0"),
        place(13400, (SHIV, 4600.0, 2750.0), (ARCANE, 4600.0, 2770.0)),
        place(14400, (SHIV, 4600.0, 2750.0), (ARCANE, 4600.0, 2763.0)),
        place(15000, (SHIV, 4600.0, 2750.0), (ARCANE, 4600.0, 2760.0)),
        place(16000, (SHIV, 4600.0, 2757.0), (ARCANE, 4600.0, 2760.0)),
        place(18000, (SHIV, 4600.0, 2757.0), (ARCANE, 4600.0, 2760.0)),
        place(22000, (SHIV, 4600.0, 2763.0), (ARCANE, 4600.0, 2760.0), (ARKOS, 4600.0, 2761.0)),
        {"t": 20500, "e": "dmg", "s": ARCANE, "d": MEND, "sp": 71341, "a": 5000},
        {"t": 20500, "e": "dmg", "s": ARCANE, "d": SHIV, "sp": 71341, "a": 5000},
        {"t": 21500, "e": "dmg", "s": SHIV, "d": MEND, "sp": 71341, "a": 5000},
        {"t": 26500, "e": "dmg", "s": SHIV, "d": MEND, "sp": 71341, "a": 5000},
    ]


class Meets(unittest.TestCase):
    def test_a_bite_reads_both_walks_the_target_from_its_call(self):
        self.assertEqual(bql.meet_bites(load(meets())), [
            {"biter": SHIV, "target": ARCANE, "start": 15000, "delay": 3000, "gap": 10.0, "yards": 7.0,
             "lead": 1500, "target_yards": 10.0, "target_ms": 1600}])

    def test_an_uncalled_target_is_read_from_the_frenzy(self):
        records = [rec for rec in meets() if rec.get("k") != "bql.bitecall"]
        row = bql.meet_bites(load(records))[0]
        self.assertEqual((row["lead"], row["target_yards"], row["target_ms"]), (None, 0.0, 0))

    def test_a_pact_counts_its_hits_on_players_outside_it(self):
        self.assertEqual(bql.meet_pacts(load(meets())), [
            {"start": 20000, "stop": 24000, "members": [ARCANE, SHIV, ARKOS], "hits": 2,
             "places": ["4603.7 2761.4", "human"], "yards": 6.0}])

    def test_a_pact_a_member_died_in_is_left_out(self):
        records = meets() + [{"t": 21000, "e": "death", "g": SHIV, "killer": QUEEN}]
        self.assertEqual(bql.meet_pacts(load(records)), [])

    def test_section(self):
        self.assertEqual(printed(bql.show_meets, load(meets())), (
            "MEETS\n"
            "  1 bot bite(s), 1 with the target called before it; 1 Pact(s); before: all of this mode's pulls when"
            " no target walked and every Pact met 6 yd south of the centre\n"
            "\n"
            "    Frenzy to bite       p50 3.0 s, p90 3.0 s        before: p50 2.7 s, p90 5.4 s\n"
            "    biter walked         7.0 yd a bite               before: 19.0 yd a bite\n"
            "    target walked        1.6 s, 10.0 yd a bite       before: 0.0 s, 0.3 yd a bite\n"
            "    Pact length          mean 4.0 s, p90 4.0 s       before: mean 3.3 s, p90 4.5 s\n"
            "    Pact hits on others  2.0 a Pact                  before: 19.5 a Pact\n"
            "\n"
            "     0:15.000  Shiv bit Arcane after 3.0 s, 10.0 yd apart at the Frenzy, walked 7.0 yd; target called"
            " 1.5 s before it, walked 1.6 s and 10.0 yd\n"
            "     0:20.000  Pact of 3 for 4.0 s: 2 hit(s) on others, longest walk 6.0 yd, met at"
            " 4603.7 2761.4 -> human\n"))


def lane_walk(when: int, x: float, y: float, ok: int = 1, by: str = bql.SHADOWS_WALK) -> dict:
    return {"t": when, "e": "move", "g": ARCANE, "k": "point", "x": x, "y": y, "z": 400.1, "tgt": 0, "ok": ok,
            "r": "", "by": by, "pr": "forced"}


def lane_walks() -> list[dict]:
    return [
        {"t": 28500, "e": "snap", "u": [[QUEEN, 4601.0, 2774.0, 400.1], [ARCANE, 4600.0, 2770.0, 400.1]]},
        lane_walk(29000, 4640.0, 2770.0),
        lane_walk(31000, 4640.0, 2770.0),
        {"t": 33000, "e": "snap", "u": [[QUEEN, 4622.0, 2770.0, 400.1], [ARCANE, 4600.0, 2770.0, 400.1]]},
        lane_walk(33500, 4640.0, 2772.0),
        lane_walk(34000, 4605.0, 2770.0),
        lane_walk(34500, 4640.0, 2771.0, ok=0),
        lane_walk(35000, 4640.0, 2771.0, by="icc bql stand"),
    ]


class Shadows(unittest.TestCase):
    def test_lane_legs_read_her_distance_from_where_the_trail_lands(self):
        legs = bql.lane_legs(load(pull() + lane_walks()))
        self.assertEqual([(leg["t"], round(leg["length"], 1), leg["passed"] and round(leg["passed"], 1))
                          for leg in legs], [(29000, 40.0, None), (31000, 40.0, 7.2), (33500, 40.0, 1.1),
                                             (34000, 5.0, 17.0)])
        self.assertEqual([leg["t"] for leg in legs if bql.past_her(leg)], [33500])

    def test_walk_delay_runs_from_the_warning_to_the_first_lane_walk_inside_it(self):
        self.assertEqual(bql.walk_delays(load(pull() + lane_walks())), [(ARCANE, 30000, 1000)])
        self.assertEqual(bql.walk_delays(load(pull())), [(ARCANE, 30000, None)])

    def test_warning_and_trail_read_as_one_window(self):
        self.assertEqual(printed(bql.show_shadows, load(pull() + lane_walks())), (
            "SHADOWS\n"
            "  1 Swarming Shadows: the carrier, the lanes bql.curve noted inside, how long after the warning its"
            " first lane walk came, lane walks of 20 yd or more laying trail within 5 yd of her\n"
            "\n"
            "     0:30.000   0:08.000  Arcane  outer rising -> inner rising  walk +1.0s"
            "  past her 0:33.500 40 yd at 1.1\n"
            "\n"
            "  1 lane walk(s) past her; 1 of 1 carrier(s) walked 0.5 s or more after the warning\n"))


class Spread(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(bql.show_spread, load(pull())), (
            "SPREAD\n"
            "  per bot: ground nodes (moves), air nodes, melee group, shadow dodges, walks round shadows\n"
            "\n"
            "    Arcane  ground 3/5 (moved 1)  dodges -\n"
            "    Mend  ground 4 (moved 0)  dodges clear 1\n"
            "    Shiv  air 29  group 1  dodges -  detours via 1\n"))


def stand_walk(when: int, guid: int, by: str, ok: int = 1) -> dict:
    return {"t": when, "e": "move", "g": guid, "k": "point", "x": 4600.0, "y": 2770.0, "z": 400.1, "tgt": 0,
            "ok": ok, "r": "", "by": by, "pr": "combat"}


class Loops(unittest.TestCase):
    def looping(self) -> list[dict]:
        turns = [stand_walk(40000 + 300 * i, ARCANE, bql.DODGE_WALK if i % 2 else bql.STAND_WALK)
                 for i in range(6)]
        return pull() + turns + [
            note(39900, ARCANE, "bql.detour", "blocked"),
            stand_walk(41600, ARCANE, bql.DODGE_WALK, ok=0),
            stand_walk(45000, ARCANE, bql.STAND_WALK),
            stand_walk(50000, MEND, bql.STAND_WALK),
            stand_walk(50300, MEND, bql.DODGE_WALK),
            stand_walk(50600, MEND, bql.STAND_WALK),
        ]

    def test_rows_keep_runs_of_five_turns_and_the_detour_at_the_first(self):
        self.assertEqual(bql.loop_rows(load(self.looping())),
                         [{"guid": ARCANE, "start": 40000, "stop": 41500, "turns": 5, "detour": "blocked"}])

    def test_a_gap_or_a_repeat_ends_a_run(self):
        records = self.looping() + [stand_walk(40400, ARCANE, bql.DODGE_WALK)]
        self.assertEqual(bql.loop_rows(load(records)), [])

    def test_section(self):
        self.assertEqual(printed(bql.show_loops, load(self.looping())), (
            "LOOPS\n"
            "  stand and dodge walks taking turns, 5 turns or more each within 700 ms of the last: the bot, the"
            " turns, bql.detour at the first\n"
            "\n"
            "     0:40.000    1.5s  Arcane  5 turns  detour blocked\n"
            "\n"
            "  1 loop(s), 1.5 bot-seconds: blocked 1.5s\n"))
        self.assertTrue(printed(bql.show_loops, load(pull())).endswith("\n    none\n"))


def whirl() -> list[dict]:
    return [
        {"t": 1, "e": "spell", "sp": 71481, "n": "Bloodbolt Splash"},
        {"t": 135000, "e": "cast", "s": QUEEN, "sp": 71772},
        {"t": 138000, "e": "dmg", "s": ARCANE, "d": MEND, "sp": 71481, "a": 7000},
        {"t": 141000, "e": "dmg", "s": QUEEN, "d": SHIV, "sp": 71478, "a": 15000},
        {"t": 141200, "e": "dmg", "s": SHIV, "d": ARCANE, "sp": 71481, "a": 7000},
        {"t": 141200, "e": "dmg", "s": SHIV, "d": MEND, "sp": 71481, "a": 7000},
        {"t": 141400, "e": "dmg", "s": ARKOS, "d": ARCANE, "sp": 71481, "a": 7000},
        {"t": 141200, "e": "death", "g": MEND, "killer": SHIV, "rewind": [[141200, SHIV, 71481, 7000]]},
    ]


class Whirl(unittest.TestCase):
    def test_rows_split_at_the_air_node_release(self):
        rows = bql.whirl_rows(load(pull() + whirl()))
        self.assertEqual(rows, [{"start": 135000, "release": 140000, "last": 141400, "before": 1, "after": 3,
                                 "twice": 2, "deaths": [(141200, MEND, 71481)]}])

    def test_section(self):
        self.assertEqual(printed(bql.show_whirl, load(pull() + whirl())), (
            "WHIRL\n"
            "  1 Bloodbolt Whirl(s): when the air nodes let go and the last bolt landed, Bloodbolt Splash hits"
            " before and after that, deaths to a bolt or splash\n"
            "\n"
            "     2:15.000  air nodes let go +5.0s, last bolt +6.4s\n"
            "      splashes 1 before, 3 after; 2 player(s) hit twice\n"
            "      died after: Bloodbolt Splash 1\n"))

    def test_no_whirl(self):
        self.assertEqual(printed(bql.show_whirl, load(pull())), "WHIRL\n  no Bloodbolt Whirl cast\n")


def place(when: int, *units: tuple[int, float, float]) -> dict:
    return {"t": when, "e": "snap", "u": [[guid, x, y, 400.1, 0.0, 100.0, 50.0, 0] for guid, x, y in units]}


def splashes() -> list[dict]:
    still =((QUEEN, 4622.0, 2770.0), (SHIV, 4615.0, 2770.0), (MEND, 4614.0, 2771.0), (ARCANE, 4600.0, 2760.0),
             (ARKOS, 4590.0, 2780.0))
    return [
        {"t": 1, "e": "spell", "sp": 71819, "n": "Twilight Bloodbolt"},
        {"t": 1, "e": "spell", "sp": 71481, "n": "Bloodbolt Splash"},
        place(29000, *still),
        place(30000, *still),
        {"t": 30200, "e": "dmg", "s": QUEEN, "d": SHIV, "sp": 71819, "a": 9000},
        {"t": 30200, "e": "dmg", "s": QUEEN, "d": MEND, "sp": 71481, "a": 9000},
        {"t": 30500, "e": "dmg", "s": QUEEN, "d": ARCANE, "sp": 71819, "a": 9000},
        place(45000, (QUEEN, 4610.0, 2770.0), (SHIV, 4605.0, 2770.0), (MEND, 4604.0, 2771.0),
              (ARKOS, 4606.0, 2771.0), (AEGIS, 4606.0, 2768.0)),
        {"t": 45100, "e": "dmg", "s": QUEEN, "d": SHIV, "sp": 71819, "a": 9000},
        {"t": 45100, "e": "dmg", "s": QUEEN, "d": MEND, "sp": 71481, "a": 9000},
        {"t": 45100, "e": "dmg", "s": QUEEN, "d": AEGIS, "sp": 71481, "a": 9000},
        {"t": 45150, "e": "dmg", "s": QUEEN, "d": ARKOS, "sp": 71481, "a": 9000},
        {"t": 45150, "e": "death", "g": ARKOS, "killer": QUEEN, "rewind": [[45150, QUEEN, 71481, 9000]]},
    ]


class Splash(unittest.TestCase):
    def test_each_splash_hit_goes_to_the_nearest_bolt_target_of_its_volley(self):
        self.assertEqual(bql.splash_rows(load(pull() + splashes())), [
            {"start": 30200, "moved": False, "bolts": [
                {"t": 30200, "target": SHIV, "group": "1", "spot": "0", "hits": 1, "tanks": 0},
                {"t": 30500, "target": ARCANE, "group": "0", "spot": "0", "hits": 0, "tanks": 0}]},
            {"start": 45100, "moved": True, "bolts": [
                {"t": 45100, "target": SHIV, "group": "1", "spot": "0", "hits": 3, "tanks": 1}]},
        ])

    def test_melee_splash_splits_by_whether_the_group_had_its_own_spot(self):
        records = pull() + splashes() + [note(29000, SHIV, "bql.groupspot", "own"),
                                         note(40000, SHIV, "bql.groupspot", "shared")]
        self.assertEqual([bolt["spot"] for volley in bql.splash_rows(load(records)) for bolt in volley["bolts"]],
                         ["own", "0", "shared"])
        self.assertIn("  on melee by bql.groupspot: own 1.0 over 1, shared 3.0 over 1\n",
                      printed(bql.show_splash, load(records)))

    def test_a_whirl_splash_is_no_regular_volley(self):
        self.assertEqual(bql.splash_rows(load(pull() + whirl())), [])

    def test_her_first_bite_reads_the_bitten_players_place_and_where_she_stopped(self):
        bite = [place(14400, (QUEEN, 4625.7, 2769.42), (ARCANE, 4625.7, 2761.92)), aura(14500, ARCANE, 71473)]
        walk = [place(14800 + 800 * step, (QUEEN, 4626.0, y))
                for step, y in enumerate((2762.0, 2762.7, 2763.4, 2764.1, 2764.8, 2765.42))]
        records = pull() + splashes() + bite + walk
        latch = bql.first_latch(load(records))
        self.assertEqual((latch["vampire"], round(latch["apart"], 1), round(latch["angle"]), round(latch["ramp"], 1)),
                         (ARCANE, 7.5, 90, 6.0))
        self.assertIn("  her first bite 0:14.500: Arcane stood 7.5 yd off her, 90 degrees off her line to the room"
                      " centre; she stopped 6.0 yd off the ramp spot, melee splash 2.0 over 2 bolt(s)"
                      " before her first walk\n", printed(bql.show_splash, load(records)))
        self.assertEqual(round(bql.first_latch(load(pull() + splashes() + bite))["ramp"], 1), 4.2)

    def test_section(self):
        self.assertEqual(printed(bql.show_splash, load(pull() + splashes())), (
            "SPLASH\n"
            "  2 regular Twilight Bloodbolt volley(s): each bolt's target, melee with its bql.group, and how many"
            " players its Bloodbolt Splash hit; moving when she moved over the second before\n"
            "\n"
            "     0:30.200  still   Shiv (melee 1) 1, Arcane (ranged) 0\n"
            "     0:45.100  moving  Shiv (melee 1) 3\n"
            "  players hit per splash: on melee 2.0 over 2 bolt(s) (her still 1.0, moving 3.0);"
            " on the rest 0.0 over 1\n"
            "  the main tank or mirror took 1 of 4 splash hit(s)\n"
            "  died: Bloodbolt Splash ranged 1\n"))


class Defensives(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(bql.show_defensives, load(pull())), (
            "DEFENSIVES\n"
            "  1:00.000  Bulwark     0:06.000  offered shield wall; cast Shield Wall +1.0s\n"))


def struck(when: int, victim: int) -> dict:
    return {"t": when, "e": "snap", "u": [[QUEEN, 4630.0, 2769.0, 401.7, 0.0, 60.0, 0.0, victim]]}


def loose() -> list[dict]:
    return [
        struck(80000, BULWARK),
        aura(80400, BULWARK, 642),
        struck(80500, ARCANE),
        struck(81000, ARCANE),
        {"t": 81200, "e": "death", "g": ARCANE, "killer": QUEEN, "rewind": [[81200, QUEEN, 0, 30000]]},
        struck(81500, SHIV),
        {"t": 81800, "e": "death", "g": MEND, "killer": QUEEN, "rewind": [[81800, QUEEN, 71818, 9000]]},
        {"t": 82000, "e": "death", "g": SHIV, "killer": BULWARK, "rewind": [[82000, BULWARK, 70821, 12000]]},
        struck(82500, BULWARK),
        aura(92400, BULWARK, 642, 1),
        {"t": 149000, "e": "death", "g": BULWARK, "killer": QUEEN, "rewind": [[149000, QUEEN, 0, 40000]]},
        struck(149500, AEGIS),
        struck(150000, ARKOS),
        struck(150500, 0),
    ]


class Loose(unittest.TestCase):
    def test_rows(self):
        self.assertEqual(bql.loose_rows(load(pull() + loose())), [
            {"start": 80500, "stop": 82500, "held": [ARCANE, SHIV], "main": BULWARK, "alive": True,
             "immune": "Divine Shield", "deaths": collections.Counter({"melee": 1, "Blood Mirror": 1})},
            {"start": 150000, "stop": 150500, "held": [ARKOS], "main": BULWARK, "alive": False, "immune": None,
             "deaths": collections.Counter()},
        ])

    def test_section(self):
        self.assertEqual(printed(bql.show_loose, load(pull() + loose())), (
            "LOOSE\n"
            "  2 stretch(es) she struck a player who is no tank: whom, her bql.tank main tank then and its"
            " immunity, deaths to her melee or Blood Mirror\n"
            "\n"
            "     1:20.500   0:02.000  Arcane (ranged) -> Shiv (melee)  main Bulwark Divine Shield"
            "  died Blood Mirror 1, melee 1\n"
            "     2:30.000   0:00.500  Arkos (ranged)  main Bulwark dead\n"))

    def test_tanks_only(self):
        self.assertEqual(printed(bql.show_loose, load(pull() + [struck(80000, BULWARK)])),
                         "LOOSE\n  she never struck a player who is no tank\n")


def covers() -> list[dict]:
    return [
        {"t": 1, "e": "spell", "sp": 64844, "n": "Divine Hymn"},
        {"t": 6100, "e": "cast", "s": MEND, "sp": 64843, "tgt": MEND},
        {"t": 8100, "e": "cast", "s": MEND, "sp": 64844, "tgt": MEND},
        {"t": 70000, "e": "cast", "s": QUEEN, "sp": 71772},
        note(70300, BULWARK, "icc.cover", "1"),
        note(70300, ARCANE, "icc.cover", "4"),
        note(70300, BULWARK, "bql.coversave", "1"),
        {"t": 71400, "e": "cast", "s": ARCANE, "sp": 64843, "tgt": ARCANE},
        note(72000, BULWARK, "bql.coversave", "0"),
        note(72000, BULWARK, "icc.cover", "0"),
        note(72000, ARCANE, "icc.cover", "0"),
        {"t": 135000, "e": "cast", "s": QUEEN, "sp": 71772},
        note(135300, BULWARK, "icc.cover", "1"),
        {"t": 136300, "e": "cast", "s": BULWARK, "sp": 31821, "tgt": BULWARK},
    ]


class Covers(unittest.TestCase):
    def test_rows(self):
        rows, outside = bql.cover_rows(load(pull() + covers()))
        self.assertEqual(rows, [
            {"start": 70000, "cast": [(ARCANE, "Divine Hymn")], "held": [(BULWARK, "Aura Mastery")]},
            {"start": 135000, "cast": [(BULWARK, "Aura Mastery")], "held": []},
        ])
        self.assertEqual(outside, [(6100, MEND, "Divine Hymn")])

    def test_section(self):
        self.assertEqual(printed(bql.show_covers, load(pull() + covers())), (
            "COVERS\n"
            "  raid cooldowns cast at each Bloodbolt Whirl (1.5 s before its cast to 12 s after), held there for"
            " a later one (bql.coversave), cast outside a Whirl\n"
            "\n"
            "     1:10.000  cast Divine Hymn (Arcane); held Aura Mastery (Bulwark)\n"
            "     2:15.000  cast Aura Mastery (Bulwark); held none\n"
            "  outside a Whirl: Divine Hymn (Mend) 0:06.100\n"))


def dispels() -> list[dict]:
    return [
        aura(15000, SHIV, 72650),
        {"t": 16000, "e": "cast", "s": MEND, "sp": 988, "tgt": SHIV},
        aura(16200, SHIV, 72650, 1),
        {"t": 30000, "e": "cast", "s": MEND, "sp": 4987, "tgt": ARCANE},
    ]


class Dispels(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(bql.show_dispels, load(pull() + dispels())), (
            "DISPELS\n"
            "  the roster's dispels on a player in Frenzied Bloodthirst, and whether its pacify (72649, 72650)"
            " came off within 1.5 s\n"
            "\n"
            "    1 of 2 dispel(s) on a frenzied player, 1 lifted its pacify; 1 by healers\n"
            "     0:16.000  Mend Dispel Magic on Shiv, lifted\n"))


TREANT_A = CREATURE | 961
TREANT_B = CREATURE | 962


def treants() -> list[dict]:
    return [
        {"t": 9000, "e": "unit", "g": TREANT_A, "en": 1964, "n": "Treant", "lvl": 80, "b": 0, "own": ARCANE},
        {"t": 9000, "e": "unit", "g": TREANT_B, "en": 1964, "n": "Treant", "lvl": 80, "b": 0, "own": ARCANE},
        place(8000, (QUEEN, 4633.71, 2769.42)),
        {"t": 8800, "e": "cast", "s": ARCANE, "sp": 33831},
        {"t": 9000, "e": "snap", "u": [[TREANT_A, 4635.4, 2770.1, 361.2, 0.0, 100.0, 100.0, 0],
                                       [TREANT_B, 4630.71, 2769.42, 401.7, 0.0, 100.0, 100.0, 0]]},
        {"t": 9500, "e": "veto", "g": ARCANE, "m": "icc bql treant hold", "a": "force of nature"},
    ]


class Treants(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(bql.show_treants, load(pull() + treants())), (
            "TREANTS\n"
            "  each Force of Nature: her distance from the room centre, each treant's at first sight and its"
            " height, under 395 below the dais; reads the icc bql treant hold vetoed\n"
            "\n"
            "     0:08.800  Arcane: her 38.0 yd; treants 39.7 yd z 361.2 FELL, 35.0 yd z 401.7\n"
            "  1 read(s) vetoed by icc bql treant hold\n"))


CLASSES = {BULWARK: 1, AEGIS: 6, MEND: 2, ARCANE: 8, SHIV: 4, ARKOS: 8}


def walking_tanks(when: int, apart: float) -> dict:
    return {"t": when, "e": "snap", "u": [[AEGIS, 4600.0, 2770.0, 400.1, 0.0, 100.0, 50.0, 0],
                                          [BULWARK, 4600.0 + apart, 2770.0, 400.1, 0.0, 100.0, 50.0, 0]]}


def guided(lust_at: int = 150000) -> list[dict]:
    records = pull() + whirl()
    for member in records[0]["roster"]:
        member["c"] = CLASSES[member["g"]]
    return records + [
        aura(128000, ARCANE, 71474),
        note(128100, ARCANE, "bql.bite", f"{SHIV}"),
        aura(130000, ARCANE, 71474, 1),
        aura(130000, ARCANE, 71525),
        note(80000, MEND, "bql.bitehold", "1"),
        note(85000, MEND, "bql.bitehold", "0"),
        aura(15000, MEND, 642),
        aura(15300, MEND, 642, 1),
        {"t": lust_at, "e": "cast", "s": ARCANE, "sp": 32182, "tgt": ARCANE},
        aura(134500, MEND, 642),
        aura(146500, MEND, 642, 1),
        {"t": 40000, "e": "cast", "s": SHIV, "sp": 31224, "tgt": SHIV},
        {"t": 100000, "e": "cast", "s": SHIV, "sp": 31224, "tgt": SHIV},
        {"t": 110000, "e": "snap", "u": [[MEND, 4600.0, 2770.0, 400.1, 0.0, 20, 0, 0]]},
        {"t": 110500, "e": "cast", "s": MEND, "sp": 498, "tgt": MEND},
        {"t": 136000, "e": "cast", "s": MEND, "sp": 498, "tgt": MEND},
        {"t": 120000, "e": "cast", "s": AEGIS, "sp": 22812, "tgt": AEGIS},
        {"t": 35000, "e": "dmg", "s": QUEEN, "d": ARCANE, "sp": 71268, "a": 3000},
        {"t": 39000, "e": "dmg", "s": QUEEN, "d": ARCANE, "sp": 71268, "a": 3000},
        {"t": 39000, "e": "dmg", "s": QUEEN, "d": SHIV, "sp": 71268, "a": 3000},
    ]


class Guide(unittest.TestCase):
    def test_an_air_spread_runs_from_her_walk_until_the_air_nodes_let_go(self):
        self.assertEqual(bql.air_spreads(load(guided())), [(127000, 140000)])

    def test_an_air_spread_without_a_whirl_ends_when_she_lands(self):
        self.assertEqual(bql.air_spreads(load(pull())), [(127000, 147000)])

    def test_bites_in_a_spread_count_bot_bites_only(self):
        self.assertEqual(bql.guide_bite_timing(load(guided())), (0, 1, 2))

    def test_a_bite_in_a_spread_with_frenzy_to_wait_it_out_is_early(self):
        def frenzy(lasts: int, *snaps: dict) -> list[dict]:
            records = [rec for rec in guided() if not (rec.get("sp") == 71474 and rec["t"] == 128000)]
            return records + [dict(aura(128000, ARCANE, 71474), dur=lasts), *snaps]

        self.assertEqual(bql.guide_bite_timing(load(frenzy(15000))), (1, 0, 2))
        self.assertEqual(bql.guide_bite_timing(load(frenzy(14000))), (0, 1, 2))
        far = place(127900, (ARCANE, 4600.0, 2770.0), (SHIV, 4614.0, 2770.0))
        self.assertEqual(bql.guide_bite_timing(load(frenzy(15000, far))), (0, 1, 2))

    def test_a_held_frenzy_that_went_under_is_counted(self):
        self.assertEqual(bql.guide_bite_holds(load(guided())), {"air": 1, "chain": 1, "controlled": 1})

    def test_no_bite_hold_probe_reads_none(self):
        records = [rec for rec in guided() if rec.get("k") != "bql.bitehold"]
        self.assertIsNone(bql.guide_bite_holds(load(records)))

    def test_a_pick_under_an_immunity_is_counted(self):
        self.assertEqual(bql.guide_immune_picks(load(guided())), (1, 4))

    def test_a_pick_kept_after_its_player_turned_immune_is_counted(self):
        records = guided() + [aura(129000, SHIV, 45438), aura(131000, SHIV, 45438, 1)]
        self.assertEqual(bql.guide_immune_picks(load(records)), (2, 4))

    def test_a_pick_dropped_as_its_player_turns_immune_is_not_counted(self):
        records = guided() + [aura(129000, SHIV, 45438), note(129300, ARCANE, "bql.bite", "0"),
                              aura(131000, SHIV, 45438, 1)]
        self.assertEqual(bql.guide_immune_picks(load(records)), (1, 4))

    def test_lust_before_a_whirl_lets_go_fails(self):
        rows = dict((row[0], row[1]) for row in bql.guide_rows(load(guided(lust_at=130000))))
        self.assertEqual(rows["lust"], "FAIL")

    def test_personals_count_eligible_bots_with_a_button_up(self):
        rows = bql.guide_personals(load(guided()))
        self.assertEqual([(row["start"], row["eligible"], row["pressed"], row["shields"]) for row in rows],
                         [(135000, [MEND, SHIV], {MEND: 642}, [MEND])])

    def test_saved_buttons_skip_whirls_low_health_and_tanks(self):
        self.assertEqual(bql.guide_saved(load(guided())), [(100000, SHIV, 31224)])

    def test_a_carriers_guard_that_wiped_its_own_warning_is_no_saved_button(self):
        def warned(until: int) -> list[dict]:
            return guided() + [aura(98000, SHIV, 71264), aura(until, SHIV, 71264, 1)]

        self.assertEqual(bql.guide_saved(load(warned(99999))), [])
        self.assertEqual(bql.guide_saved(load(warned(99700))), [(100000, SHIV, 31224)])

    def test_a_button_cast_again_at_the_next_whirl_was_back_for_it(self):
        def recast(when: int) -> list[dict]:
            return guided() + [{"t": when, "e": "cast", "s": SHIV, "sp": 31224, "tgt": SHIV}]

        self.assertEqual(bql.guide_saved(load(recast(140000))), [])
        self.assertEqual(bql.guide_saved(load(recast(150000))), [(100000, SHIV, 31224)])

    def test_a_players_own_shorter_cast_gap_is_its_cooldown(self):
        def barkskins(*times: int) -> list[dict]:
            return guided() + [{"t": when, "e": "cast", "s": ARCANE, "sp": 22812, "tgt": ARCANE} for when in times]

        self.assertEqual(bql.guide_saved(load(barkskins(88000))), [(88000, ARCANE, 22812), (100000, SHIV, 31224)])
        self.assertEqual(bql.guide_saved(load(barkskins(40000, 88000))), [(100000, SHIV, 31224)])

    def test_a_saved_button_reads_health_from_the_snapshots_either_side_of_it(self):
        def shiv(*rows: tuple[int, float]) -> list[dict]:
            return guided() + [{"t": when, "e": "snap", "u": [[SHIV, 4600.0, 2770.0, 400.1, 0.0, hp, 0, 0]]}
                               for when, hp in rows]

        self.assertEqual(bql.guide_saved(load(shiv((99800, 40), (100200, 20)))), [])
        self.assertEqual(bql.guide_saved(load(shiv((99800, 40), (100200, 40), (100800, 20)))),
                         [(100000, SHIV, 31224)])

    def test_a_saved_button_reads_health_from_the_players_own_hits_and_heals_just_before_it(self):
        def shiv(*rows: tuple[str, int, float]) -> list[dict]:
            return guided() + [{"t": when, "e": kind, "s": QUEEN, "d": SHIV, "sp": 71483, "a": 9000, "hp": hp}
                               for kind, when, hp in rows]

        self.assertEqual(bql.guide_saved(load(shiv(("dmg", 99900, 60), ("heal", 99950, 22)))), [])
        self.assertEqual(bql.guide_saved(load(shiv(("dmg", 99950, 24)))), [])
        self.assertEqual(bql.guide_saved(load(shiv(("heal", 98900, 22), ("dmg", 100100, 20)))),
                         [(100000, SHIV, 31224)])

    def test_a_saved_button_counts_the_last_hit_before_it_off_the_players_health_pool(self):
        hit = {"t": 99950, "e": "dmg", "s": QUEEN, "d": SHIV, "sp": 71483, "a": 9000, "hp": 40}
        pool = {"t": 50, "e": "mhp", "g": SHIV, "mhp": 30000}

        self.assertEqual(bql.guide_saved(load(guided() + [hit, pool])), [])
        self.assertEqual(bql.guide_saved(load(guided() + [hit, dict(pool, mhp=90000)])),
                         [(100000, SHIV, 31224)])
        self.assertEqual(bql.guide_saved(load(guided() + [hit])), [(100000, SHIV, 31224)])

    def test_a_bite_in_a_spread_after_her_berserk_is_left_out(self):
        records = guided() + [{"t": 125000, "e": "cast", "s": QUEEN, "sp": 26662}]
        self.assertEqual(bql.guide_bite_timing(load(records)), (0, 0, 2))

    def test_walk_back_ticks_follow_the_trail(self):
        self.assertEqual(bql.guide_walk_back(load(guided())),
                         {"after": 1, "feared": 0, "trails": 1, "others": 1, "via": 1})

    def feared_after_trail(self, *ticks: int) -> dict:
        records = guided() + [aura(40000, ARCANE, 73070), aura(44000, ARCANE, 73070, 1)]
        records += [{"t": when, "e": "dmg", "s": QUEEN, "d": ARCANE, "sp": 72635, "a": 3000} for when in ticks]
        return bql.guide_walk_back(load(records))

    def test_walk_back_leaves_ticks_under_her_fear_apart_once_the_bot_had_stepped_clear(self):
        back = self.feared_after_trail(41000, 41500)
        self.assertEqual((back["after"], back["feared"]), (1, 2))

    def test_walk_back_counts_ticks_under_her_fear_on_a_bot_still_standing_in_shadows(self):
        back = self.feared_after_trail(39700, 41000, 41500)
        self.assertEqual((back["after"], back["feared"]), (4, 0))

    def test_section(self):
        self.assertEqual(printed(bql.show_guide, load(guided())), (
            "GUIDE\n"
            "  each video guide tactic the strategy plays: its verdict, what this pull measured, the threshold\n"
            "\n"
            "    bite timing      PASS  0 of 2 bot bite(s) landed in an air spread before Berserk with Frenzy to wait"
            " it out; 1 more with too little  (pass: 0)\n"
            "    bite hold        FAIL  held 1 in the air, 1 on the ground; 1 ended in a mind control"
            "  (pass: 0 held frenzies end in a mind control)\n"
            "    bite on immune   FAIL  1 of 4 pick(s) on a player under an immunity  (pass: 0)\n"
            "    lust             PASS  Heroism 2:30.000; Whirls let go 2:20.000  (pass: no Whirl lets go after it)\n"
            "    whirl personals  FAIL  2:15.000 1 of 2 eligible (Divine Shield 1 of 1 paladins)"
            "  (pass: 75% at the first Whirl)\n"
            "    saved buttons    FAIL  1 spent with a Whirl closer than their cooldown: Shiv Cloak of Shadows"
            " 1:40.000  (pass: 0)\n"
            "    walk back        PASS  1 shadow tick(s) over 1 trail(s) in the 10 s after, 0 more under her fear;"
            " 1 on others; 1 walk(s) round shadows  (pass: 1 per trail)\n"
            "    pact cover       FAIL  0 of 1 Pact(s) covered, 1 dealt; last Whirl before Berserk 2:15.000: none"
            " (no Divine Sacrifice cast); Aura Mastery at a Whirl 0  (pass: 2 Pacts, Divine Sacrifice at the last"
            " Whirl before Berserk if the pull casts one, no Aura Mastery at a Whirl)\n"
            "    first vampire    n/a   no bite, or no bot hunter and no plan  (pass: Misdirection, with no bot hunter"
            " the plan, on the player she bites)\n"
            "    nitro            PASS  0 used  (pass: none outside a bite, keeper, mirror or Pact walk)\n"))

    def test_a_whirl_after_her_berserk_is_left_out(self):
        records = guided(lust_at=130000) + [{"t": 120000, "e": "cast", "s": QUEEN, "sp": 26662}]
        self.assertEqual(bql.guide_lust(load(records))["releases"], [])
        self.assertEqual(bql.guide_saved(load(records)), [])

    def pact_covers(self, whirl_cover: int | None, first_pact: int = 64205) -> list[dict]:
        return guided() + [
            {"t": 20200, "e": "cast", "s": MEND, "sp": first_pact, "tgt": MEND},
            aura(50000, ARCANE, 71340), aura(50000, SHIV, 71340),
            aura(54000, ARCANE, 71340, 1), aura(54000, SHIV, 71340, 1),
            {"t": 45000, "e": "cast", "s": MEND, "sp": 31821, "tgt": MEND},
        ] + ([{"t": 135500, "e": "cast", "s": MEND, "sp": whirl_cover, "tgt": MEND}] if whirl_cover else [])

    def test_pact_cover_counts_pacts_and_the_last_whirl(self):
        records = self.pact_covers(64205)
        cover = bql.guide_pact_cover(load(records))
        self.assertEqual((cover["pacts"], dict(cover["covered"]), cover["last"], cover["at_last"], cover["mastery"]),
                         (2, {"Divine Sacrifice": 1, "Aura Mastery": 1}, 135000, ["Divine Sacrifice"], 0))
        rows = {row[0]: row[1] for row in bql.guide_rows(load(records))}
        self.assertEqual(rows["pact cover"], "PASS")

    def test_aura_mastery_at_a_whirl_fails_pact_cover(self):
        records = self.pact_covers(31821)
        self.assertEqual(bql.guide_pact_cover(load(records))["mastery"], 1)
        rows = {row[0]: row[1] for row in bql.guide_rows(load(records))}
        self.assertEqual(rows["pact cover"], "FAIL")

    def test_the_last_whirl_needs_divine_sacrifice_only_where_the_pull_casts_one(self):
        rows = {row[0]: row[1] for row in bql.guide_rows(load(self.pact_covers(None)))}
        self.assertEqual(rows["pact cover"], "FAIL")
        rows = {row[0]: row[1] for row in bql.guide_rows(load(self.pact_covers(None, first_pact=31821)))}
        self.assertEqual(rows["pact cover"], "PASS")

    def test_pact_cover_needs_a_bot_paladin(self):
        records = guided()
        records[0]["roster"] = [dict(member, c=8) for member in records[0]["roster"]]
        self.assertIsNone(bql.guide_pact_cover(load(records)))

    def first_vampire(self, target: int) -> list[dict]:
        records = guided() + [
            {"t": 100, "e": "cast", "s": ARCANE, "sp": 34477, "tgt": BULWARK},
            {"t": 9000, "e": "cast", "s": ARCANE, "sp": 34477, "tgt": target},
            dealt(14000, (SHIV, 90000), (ARCANE, 50000), (ARKOS, 70000)),
            aura(14500, SHIV, 71473),
        ]
        records[0]["roster"] = [dict(member, c=bql.HUNTER if member["g"] == ARCANE else member["c"])
                                for member in records[0]["roster"]]
        return records

    def test_first_vampire_reads_the_misdirection_against_her_bite(self):
        self.assertEqual(bql.guide_first_vampire(load(self.first_vampire(SHIV))),
                         {"t": 14500, "vampire": SHIV, "rank": (1, 3), "redirect": (9000, SHIV), "planned": SHIV,
                          "hunter": True})
        rows = {row[0]: row[1:3] for row in bql.guide_rows(load(self.first_vampire(SHIV)))}
        self.assertEqual(rows["first vampire"], (
            "PASS", "Misdirection on Shiv 0:09.000 (planned Shiv); she bit Shiv (melee, #1 of 3) 0:14.500"))

    def test_first_vampire_on_another_player_fails(self):
        rows = {row[0]: row[1] for row in bql.guide_rows(load(self.first_vampire(ARKOS)))}
        self.assertEqual(rows["first vampire"], "FAIL")

    def test_first_vampire_without_a_bot_hunter_reads_the_plan(self):
        def bitten(vampire: int, plan: bool = True) -> dict:
            records = guided() + [dealt(14000, (SHIV, 90000), (ARCANE, 50000), (ARKOS, 70000)),
                                  aura(14500, vampire, 71473)]
            records = [rec for rec in records if plan or rec.get("k") != "bql.firstvampire"]
            return {row[0]: row[1:3] for row in bql.guide_rows(load(records))}

        self.assertEqual(bitten(SHIV)["first vampire"],
                         ("PASS", "no bot hunter (planned Shiv); she bit Shiv (melee, #1 of 3) 0:14.500"))
        self.assertEqual(bitten(ARKOS)["first vampire"][0], "FAIL")
        self.assertEqual(bitten(SHIV, plan=False)["first vampire"][0], "n/a")

    def test_nitro_is_sorted_by_walk(self):
        records = guided() + [{"t": when, "e": "cast", "s": guid, "sp": 54861, "tgt": guid} for when, guid in
                              ((15500, SHIV), (21000, SHIV), (60000, MEND), (125000, ARCANE), (145000, AEGIS))]
        records.append(walking_tanks(144900, 30.0))
        self.assertEqual(bql.nitro_rows(load(records)), [
            (15500, SHIV, "bite"), (21000, SHIV, "pact"), (60000, MEND, "other"), (125000, ARCANE, "keeper"),
            (145000, AEGIS, "mirror")])
        rows = {row[0]: row[1:3] for row in bql.guide_rows(load(records))}
        self.assertEqual(rows["nitro"], ("FAIL", "5 used: bite 1, keeper 1, mirror 1, pact 1, other 1"))

    def test_a_keeper_boost_the_pull_ends_on_is_a_keeper_walk(self):
        def boost(when: int) -> list[dict]:
            return guided() + [{"t": when, "e": "cast", "s": ARCANE, "sp": 54861, "tgt": ARCANE}]

        self.assertEqual(bql.nitro_rows(load(boost(155000))), [(155000, ARCANE, "keeper")])
        self.assertEqual(bql.nitro_rows(load(boost(150000))), [(150000, ARCANE, "other")])

    def test_a_pact_walk_boost_passes(self):
        records = guided() + [{"t": 21000, "e": "cast", "s": SHIV, "sp": 54861, "tgt": SHIV}]
        rows = {row[0]: row[1:3] for row in bql.guide_rows(load(records))}
        self.assertEqual(rows["nitro"], ("PASS", "1 used: pact 1"))

    def test_a_mirror_beside_the_main_tank_is_no_mirror_walk(self):
        records = guided() + [walking_tanks(2900, 2.0),
                              {"t": 3000, "e": "cast", "s": AEGIS, "sp": 54861, "tgt": AEGIS}]
        self.assertEqual(bql.nitro_rows(load(records)), [(3000, AEGIS, "other")])

    def test_a_pull_without_whirl_or_lust_reads_not_applicable(self):
        rows = {row[0]: row[1] for row in bql.guide_rows(load(pull()))}
        self.assertEqual((rows["lust"], rows["whirl personals"]), ("n/a", "n/a"))


class FirstBite(unittest.TestCase):
    def opening(self, braked: list[tuple[int, str]]) -> list[dict]:
        records = guided() + [
            {"t": 9000, "e": "cast", "s": ARCANE, "sp": 34477, "tgt": SHIV},
            {"t": 9100, "e": "aura", "d": ARCANE, "s": ARCANE, "sp": 35079, "r": 0},
            {"t": 13100, "e": "aura", "d": ARCANE, "s": ARCANE, "sp": 35079, "r": 1},
            {"t": 12000, "e": "cast", "s": AEGIS, "sp": 46924},
            {"t": 12500, "e": "cast", "s": SHIV, "sp": 51690},
            {"t": 16000, "e": "cast", "s": SHIV, "sp": 46924},
            aura(14500, SHIV, 71473),
        ] + [note(when, ARCANE, "bql.brake", value) for when, value in braked]
        records[0]["roster"] = [dict(member, c=bql.HUNTER if member["g"] == ARCANE else member["c"])
                                for member in records[0]["roster"]]
        return records

    def test_rows_read_the_transfer_the_hunters_brake_after_it_and_bursts_before_the_bite(self):
        row = bql.first_bite_rows(load(self.opening([(8500, "1"), (9050, "0"), (13150, "1"), (14700, "0")])))
        self.assertEqual(row, {"t": 14500, "vampire": SHIV, "plans": [(8000, SHIV)],
                               "bursts": [(12000, AEGIS, "Bladestorm"), (12500, SHIV, "Killing Spree")],
                               "redirect": {"hunter": ARCANE, "cast": 9000, "target": SHIV,
                                            "transfer": (9100, 13100), "braked": [(13150, 14500)]}})

    def test_section(self):
        self.assertEqual(printed(bql.show_first_bite, load(self.opening([]))), (
            "FIRST BITE\n"
            "  the planned first vampire (bql.firstvampire), the Misdirection on a damage dealer and its 35079"
            " transfer, the hunter's bql.brake from the transfer's end to the bite, Bladestorm and Killing Spree"
            " before it, the player she bit\n"
            "\n"
            "    planned     Shiv 0:08.000\n"
            "    redirect    Arcane 0:09.000 on Shiv, transfer 0:09.100 to 0:13.100, not braked before the bite\n"
            "    bursts      Aegis Bladestorm 0:12.000, Shiv Killing Spree 0:12.500\n"
            "    bitten      Shiv (melee) 0:14.500, the planned player\n"))
        self.assertIn("braked 0:13.150 to the bite",
                      printed(bql.show_first_bite, load(self.opening([(13150, "1")]))))


class Cheats(unittest.TestCase):
    def test_none_fired(self):
        self.assertEqual(printed(bql.show_cheats, load(pull())), "CHEATS\n  no cheat of this encounter fired\n")


class Banner(unittest.TestCase):
    def test_every_probe_present(self):
        self.assertIn("all bql.* probes present", printed(bql.show_banner, load(pull())))

    def test_a_missing_probe_is_named(self):
        records = [rec for rec in pull() if rec.get("k") != "bql.pact"]
        self.assertIn("probes absent from this trace: bql.pact", printed(bql.show_banner, load(records)))


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_raid(self):
        trace = Trace(FULL_V14)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            bql.show_banner(trace)
            for _, _, section in bql.SECTIONS:
                section(trace)
        self.assertIn("not an Icecrown Citadel trace", out.getvalue())
        self.assertEqual(out.getvalue().count("not a Blood-Queen Lana'thel pull"), len(bql.SECTIONS))


if __name__ == "__main__":
    unittest.main()

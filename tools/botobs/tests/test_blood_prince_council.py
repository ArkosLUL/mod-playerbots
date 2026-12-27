"""Tests for the Blood Prince Council reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic 25H pull pins each section, and the shared v14 fixture shows every section reads empty on
a trace that is not the council rather than raising.
"""
from __future__ import annotations

import contextlib
import io
import json
import pathlib
import sys
import tempfile
import unittest
from unittest import mock

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import blood_prince_council as bpc  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"

CREATURE = 1 << 32
VALANAR = CREATURE | 900
KELESETH = CREATURE | 901
TALDARAM = CREATURE | 902
BOMB_A = CREATURE | 903
BOMB_B = CREATURE | 904
NUCLEUS_A = CREATURE | 905
NUCLEUS_B = CREATURE | 906
NUCLEUS_C = CREATURE | 907
NUCLEUS_D = CREATURE | 908
WOLF = CREATURE | 909
TOTEM = CREATURE | 910
BULWARK = 7501  # main tank
AEGIS = 7502    # assist tank
VOLLEY = 7503   # hunter
ARCANE = 7504   # ranged
SHIV = 7505     # melee
MEND = 7506     # healer

ROSTER = ((BULWARK, "Bulwark", "tank"), (AEGIS, "Aegis", "tank"), (VOLLEY, "Volley", "ranged"),
          (ARCANE, "Arcane", "ranged"), (SHIV, "Shiv", "melee"), (MEND, "Mend", "heal"))


def note(when: int, guid: int, key: str, value: str) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": value}


def snap(when: int, *rows: list) -> dict:
    return {"t": when, "e": "snap", "u": list(rows)}


def nucleus(guid: int, victim: int = 0) -> list:
    return [guid, 4640.0, 2770.0, 361.17, 0.0, 100, 0, victim]


def lifted(guid: int, height: float) -> list:
    return [guid, 4650.0, 2760.0, 361.17 + height, 0.0, 100, 0, 0]


def cast(when: int, guid: int, spell: int, target: int, cast_ms: int = 0) -> dict:
    return {"t": when, "e": "cast", "s": guid, "sp": spell, "tgt": target, "ct": cast_ms}


def pull(boss: str = "blood-prince-council") -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1789800000000, "map": 631, "inst": 5, "diff": 3, "boss": boss,
         "bin": 1789799000000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 2, "iccbuffs": 0},
         "roster": [{"g": guid, "n": name, "r": role, "c": "warrior", "h": 0} for guid, name, role in ROSTER]},
        {"t": 0, "e": "pull", "boss": boss, "src": "bossstate"},
        {"t": 1, "e": "unit", "g": VALANAR, "en": 37970, "n": "Prince Valanar", "lvl": 83, "b": 1},
        {"t": 1, "e": "unit", "g": KELESETH, "en": 37972, "n": "Prince Keleseth", "lvl": 83, "b": 1},
        {"t": 1, "e": "unit", "g": TALDARAM, "en": 37973, "n": "Prince Taldaram", "lvl": 83, "b": 1},
        {"t": 1, "e": "unit", "g": BOMB_A, "en": 38454, "n": "Kinetic Bomb"},
        {"t": 1, "e": "unit", "g": BOMB_B, "en": 38454, "n": "Kinetic Bomb"},
        {"t": 1, "e": "spell", "sp": 871, "n": "Shield Wall"},
        {"t": 1, "e": "unit", "g": NUCLEUS_A, "en": 38369, "n": "Dark Nucleus"},
        {"t": 1, "e": "unit", "g": NUCLEUS_B, "en": 38369, "n": "Dark Nucleus"},
        {"t": 1, "e": "unit", "g": NUCLEUS_C, "en": 38369, "n": "Dark Nucleus"},
        {"t": 1, "e": "unit", "g": NUCLEUS_D, "en": 38369, "n": "Dark Nucleus"},
        {"t": 1, "e": "unit", "g": WOLF, "en": 17252, "n": "Wolf", "own": VOLLEY},
        {"t": 1, "e": "spell", "sp": 1752, "n": "Sinister Strike"},
        {"t": 1, "e": "spell", "sp": 2098, "n": "Eviscerate"},
        {"t": 1, "e": "spell", "sp": 75, "n": "Auto Shot"},
        {"t": 1, "e": "spell", "sp": 133, "n": "Fireball"},
        {"t": 1, "e": "spell", "sp": 70781, "n": "Light's Hammer Teleport"},
        snap(10000, nucleus(NUCLEUS_A), nucleus(NUCLEUS_B)),
        cast(11000, SHIV, 2098, NUCLEUS_A),
        snap(11000, nucleus(NUCLEUS_A, AEGIS), nucleus(NUCLEUS_B, AEGIS)),
        cast(13000, SHIV, 1752, NUCLEUS_A),
        snap(14000, nucleus(NUCLEUS_A, SHIV), nucleus(NUCLEUS_B, AEGIS)),
        snap(16000, nucleus(NUCLEUS_A, AEGIS), nucleus(NUCLEUS_B, AEGIS)),
        snap(17000, nucleus(NUCLEUS_A, WOLF), nucleus(NUCLEUS_B, AEGIS)),
        cast(19000, VOLLEY, 75, BOMB_A),
        snap(20000, nucleus(NUCLEUS_A, WOLF), nucleus(NUCLEUS_B, AEGIS), lifted(BOMB_A, 20)),
        cast(22000, VOLLEY, 75, BOMB_A),
        snap(22000, nucleus(NUCLEUS_B, AEGIS), lifted(BOMB_A, 14), lifted(BOMB_B, 20)),
        cast(23000, ARCANE, 133, BOMB_B, 1500),
        snap(24000, nucleus(NUCLEUS_B, AEGIS), lifted(BOMB_A, 11), lifted(BOMB_B, 27), lifted(WOLF, 30),
             lifted(VOLLEY, 15)),
        cast(26000, VOLLEY, 75, BOMB_B),
        snap(26000, nucleus(NUCLEUS_B, AEGIS), lifted(BOMB_B, 23), lifted(WOLF, 12)),
        snap(30000, nucleus(NUCLEUS_B, AEGIS), nucleus(NUCLEUS_C)),
        snap(85000, nucleus(NUCLEUS_B, AEGIS), nucleus(NUCLEUS_C)),
        snap(105000, nucleus(NUCLEUS_C), nucleus(NUCLEUS_D)),
        cast(110000, SHIV, 70781, SHIV),
        cast(110004, MEND, 70781, MEND),
        snap(118000, nucleus(NUCLEUS_D, ARCANE)),
        note(100, BULWARK, "bpc.phase", "valanar"),
        note(120, SHIV, "bpc.phase", "valanar"),
        note(45000, SHIV, "bpc.phase", "none"),
        note(45200, SHIV, "bpc.phase", "taldaram"),
        note(45300, BULWARK, "bpc.phase", "taldaram"),
        note(91000, BULWARK, "bpc.phase", "keleseth"),
        # Two tanks: Bulwark owns Valanar and Taldaram, Aegis Keleseth.
        note(50, BULWARK, "bpc.tank", "5"),
        note(50, AEGIS, "bpc.tank", "2"),
        # Bulwark pulls Taldaram back first; Shiv follows a player's skull for a second.
        note(100, BULWARK, "bpc.target", "recover"),
        note(2000, BULWARK, "bpc.target", "owned"),
        note(100, SHIV, "bpc.target", "empowered"),
        note(20000, SHIV, "bpc.target", "skull"),
        note(21000, SHIV, "bpc.target", "empowered"),
        # The brake holds Shiv off Taldaram for 2.5 s
        note(46000, SHIV, "bpc.target", "brake"),
        note(46000, SHIV, "bpc.brake", "1"),
        note(48500, SHIV, "bpc.brake", "0"),
        note(48500, SHIV, "bpc.target", "empowered"),
        note(100, VOLLEY, "bpc.target", "empowered"),
        note(20100, VOLLEY, "bpc.target", "bomb"),
        note(21500, VOLLEY, "bpc.target", "empowered"),
        # Arcane walks into Keleseth's reach and off a vortex, Mend stays, Shiv spreads through the cast.
        note(100, ARCANE, "bpc.slot", "0"),
        note(100, ARCANE, "bpc.place", "stay"),
        note(45300, ARCANE, "bpc.place", "reach"),
        note(47000, ARCANE, "bpc.place", "stay"),
        note(50000, ARCANE, "bpc.place", "vortex"),
        note(52000, ARCANE, "bpc.place", "stay"),
        note(100, MEND, "bpc.place", "stay"),
        note(15000, SHIV, "bpc.place", "scatter"),
        note(15000, SHIV, "bpc.hits", "1"),
        note(19500, SHIV, "bpc.place", "none"),
        note(19500, SHIV, "bpc.hits", "none"),
        note(30000, SHIV, "bpc.dodge", "melee"),
        note(31000, SHIV, "bpc.dodge", "none"),
        note(45200, ARCANE, "bpc.detour", "around"),
        note(45250, ARCANE, "bpc.detour", "none"),
        # Volley juggles the first bomb, then the second; Arcane takes the first once Volley moves on.
        note(20000, VOLLEY, "bpc.bomb", str(BOMB_A)),
        note(22000, VOLLEY, "bpc.bomb", str(BOMB_B)),
        note(40000, VOLLEY, "bpc.bomb", "0"),
        note(23000, ARCANE, "bpc.bomb", str(BOMB_A)),
        note(30000, ARCANE, "bpc.bomb", "0"),
        note(20000, VOLLEY, "bpc.juggle", "wait"),
        note(20100, VOLLEY, "bpc.juggle", "shoot"),
        note(21500, VOLLEY, "bpc.juggle", "wait"),
        # Volley's pet stays under the second bomb
        note(22000, VOLLEY, "bpc.petbomb", str(BOMB_B)),
        note(40000, VOLLEY, "bpc.petbomb", "0"),
        note(60000, ARCANE, "bpc.ball", "plain step"),
        note(61000, ARCANE, "bpc.ball", "plain clear"),
        note(95000, MEND, "bpc.ball", "inferno fewest"),
        note(96000, MEND, "bpc.ball", "none"),
        note(95000, MEND, "bpc.flame", "idle"),
        note(96000, MEND, "bpc.flame", "Divine Protection"),
        note(97000, MEND, "bpc.flame", "idle"),
        note(95000, SHIV, "bpc.soak", "1"),
        note(97000, SHIV, "bpc.soak", "0"),
        note(94000, ARCANE, "bpc.wait", "stop 911"),
        # Mend dispels Glittering Sparks off Bulwark
        note(70000, BULWARK, "bpc.dispel", str(MEND)),
        note(70500, BULWARK, "bpc.dispel", "0"),
        note(75000, MEND, "bpc.massdispel", str(BULWARK)),
        cast(75100, MEND, 32375, BULWARK, 1500),
        note(76700, MEND, "bpc.massdispel", "0"),
        note(11000, AEGIS, "bpc.nucleus", "cast 0"),
        note(12000, AEGIS, "bpc.nucleus", "cooldown"),
        note(22000, AEGIS, "bpc.nucleus", "cast 1"),
        note(30000, AEGIS, "bpc.nucleus", "walk"),
        note(33000, AEGIS, "bpc.nucleus", "full"),
        # Aegis's second grab cast is refused
        {"t": 11000, "e": "act", "g": AEGIS, "a": "icc bpc nucleus", "vd": "OK"},
        {"t": 22000, "e": "act", "g": AEGIS, "a": "icc bpc nucleus", "vd": "FAILED"},
        {"t": 30000, "e": "act", "g": AEGIS, "a": "icc bpc nucleus", "vd": "OK"},
        # Volley's wolf stops cleaving while a nucleus is near it
        note(17000, VOLLEY, "bpc.petsplash", "held"),
        note(21000, VOLLEY, "bpc.petsplash", "free"),
        {"t": 90000, "e": "aura", "d": AEGIS, "s": NUCLEUS_A, "sp": 71822},
        {"t": 90500, "e": "aura", "d": AEGIS, "s": NUCLEUS_B, "sp": 71822},
        {"t": 60000, "e": "dmg", "s": KELESETH, "d": AEGIS, "sp": 72806, "a": 9000},
        {"t": 92000, "e": "dmg", "s": KELESETH, "d": AEGIS, "sp": 72811, "a": 30000},
        {"t": 95000, "e": "aura", "d": AEGIS, "s": NUCLEUS_A, "sp": 71822, "r": 1},
        {"t": 96000, "e": "dmg", "s": KELESETH, "d": AEGIS, "sp": 72811, "a": 50000},
        {"t": 97000, "e": "dmg", "s": KELESETH, "d": SHIV, "sp": 72811, "a": 90000, "ok": 40000},
        {"t": 97000, "e": "death", "g": SHIV, "killer": KELESETH, "blow": [KELESETH, 90000],
         "rewind": [[97000, KELESETH, 72811, 90000]]},
        # Keleseth's empowered Shadow Lance on Aegis: Shield Wall inside the window, then a human tank's call
        note(91200, AEGIS, "bpc.defensive", "Shield Wall"),
        {"t": 91300, "e": "cast", "s": AEGIS, "d": AEGIS, "sp": 871},
        note(92000, AEGIS, "bpc.defensive", "idle"),
        note(93000, BULWARK, "bpc.humancall", "871"),
        note(91500, MEND, "bpc.kheal", "focus"),
        note(93500, MEND, "bpc.kheal", "none"),
        note(29900, AEGIS, "bpc.nitro", "thrown"),
        note(60000, MEND, "bpc.rest", "none"),
        note(60000, BULWARK, "bpc.lead", "go"),
        note(60000, AEGIS, "bpc.walkin", "none"),
        note(60000, AEGIS, "bpc.regain", "none"),
        note(60000, AEGIS, "bpc.presence", "none"),
        note(60000, VOLLEY, "bpc.misdirect", "0"),
        note(61000, MEND, "bpc.hymn", "1"),
        note(64000, MEND, "bpc.hymn", "0"),
        note(61000, MEND, "bpc.hymncast", "due"),
        {"t": 50000, "e": "cheat", "g": SHIV, "k": "pp.heroicbuff", "n": 2, "tgt": SHIV},
        {"t": 120000, "e": "end", "out": "kill"},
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


def prince_health(guid: int, hp: float) -> list:
    return [guid, 4640.0, 2770.0, 361.17, 0.0, hp, 0, 0]


class Progress(unittest.TestCase):
    def test_the_council_health_is_the_empowered_princes_in_snapshots_with_all_three(self):
        records = pull()[:5] + [
            snap(1000, prince_health(VALANAR, 100.0), prince_health(KELESETH, 0.0), prince_health(TALDARAM, 0.0)),
            snap(46000, prince_health(VALANAR, 0.0), prince_health(KELESETH, 0.0)),
            snap(47000, prince_health(VALANAR, 0.0), prince_health(KELESETH, 78.6), prince_health(TALDARAM, 0.0)),
            snap(92000, prince_health(VALANAR, 0.0), prince_health(KELESETH, 0.0), prince_health(TALDARAM, 60.0)),
            {"t": 100000, "e": "end", "out": "wipe"}]
        self.assertEqual(bpc.pull_progress(load(records)), (60.0, "60%"))
        self.assertIsNone(bpc.pull_progress(load(pull()[:5])))


class Phases(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(bpc.show_phases, load(pull())), (
            "PHASES\n"
            "  bpc.phase, each step from the first bot to note it\n"
            "\n"
            "         from       held  empowered\n"
            "     0:00.100   0:44.900  valanar\n"
            "     0:45.000   0:00.200  none\n"
            "     0:45.200   0:45.800  taldaram\n"
            "     1:31.000   0:29.000  keleseth\n"))


class Targets(unittest.TestCase):
    def test_section_counts_branches_in_resolver_order(self):
        self.assertEqual(printed(bpc.show_targets, load(pull())), (
            "TARGETS\n"
            "  per bot: spans of each resolver branch\n"
            "\n"
            "    Bulwark  owned 1, recover 1\n"
            "    Shiv  skull 1, brake 1, empowered 3\n"
            "    Volley  bomb 1, empowered 2\n"))


class Tanks(unittest.TestCase):
    def test_masks_read_as_princes(self):
        self.assertEqual(printed(bpc.show_tanks, load(pull())), (
            "TANKS\n"
            "  per tank: the princes it owned, from when\n"
            "\n"
            "    Aegis  keleseth 0:00.050\n"
            "    Bulwark  valanar+taldaram 0:00.050\n"))

    def test_zero_mask_reads_none(self):
        self.assertEqual(bpc.prince_names("0"), "none")

    def test_heroic_split_weighs_each_prince_on_its_owner(self):
        self.assertEqual(printed(bpc.show_tanks, load(split_pull())), (
            "TANKS\n"
            "  per tank: the princes it owned, from when\n"
            "\n"
            "    Aegis  taldaram 0:00.050\n"
            "    Arcane  keleseth 0:00.050\n"
            "    Bulwark  valanar 0:00.050\n"
            "\n"
            "  each prince's time on its owner, else on whom by role\n"
            "\n"
            "    valanar   owner 100%\n"
            "    keleseth  owner 98%, tank 2%\n"
            "    taldaram  owner 98%, tank 2%\n"))


def prince(guid: int, victim: int) -> list:
    return [guid, 4655.0, 2749.0, 361.19, 0.0, 0.0, 0.0, victim]


def split_pull() -> list[dict]:
    records = [rec for rec in pull() if rec.get("e") in ("hdr", "pull", "unit", "spell", "end")]
    return records + [
        note(50, BULWARK, "bpc.tank", "1"),
        note(50, AEGIS, "bpc.tank", "4"),
        note(50, ARCANE, "bpc.tank", "2"),
        snap(-5000, prince(VALANAR, MEND)),
        snap(1000, prince(VALANAR, BULWARK), prince(KELESETH, BULWARK), prince(TALDARAM, BULWARK)),
        snap(3000, prince(VALANAR, BULWARK), prince(KELESETH, ARCANE), prince(TALDARAM, AEGIS)),
    ]


def swing(when: int, source: int, victim: int, amount: int, health: float) -> dict:
    return {"t": when, "e": "dmg", "s": source, "d": victim, "sp": 0, "a": amount, "hp": health}


def swing_pull() -> list[dict]:
    records = [rec for rec in pull() if rec.get("e") in ("hdr", "pull", "unit", "spell", "end")]
    return records + [
        {"t": 1, "e": "mhp", "g": BULWARK, "mhp": 60000},
        {"t": 1, "e": "mhp", "g": MEND, "mhp": 30000},
        swing(5000, VALANAR, BULWARK, 30000, 100.0),
        swing(5100, TALDARAM, BULWARK, 28000, 50.0),
        swing(8000, VALANAR, BULWARK, 20000, 70.0),
        swing(8500, TALDARAM, BULWARK, 20000, 40.0),
        {"t": 9000, "e": "dmg", "s": TALDARAM, "d": BULWARK, "sp": 72796, "a": 4000, "hp": 30.0},
        swing(20000, TALDARAM, BULWARK, 31000, 60.0),
        swing(20050, VALANAR, BULWARK, 30000, 8.3),
        {"t": 20050, "e": "death", "g": BULWARK, "killer": VALANAR, "blow": [VALANAR, 30000],
         "rewind": [[20050, VALANAR, 0, 30000]]},
        swing(30000, VALANAR, MEND, 5000, 100.0),
        swing(30100, TALDARAM, MEND, 5000, 83.0),
    ]


class Swings(unittest.TestCase):
    def test_rows_pair_the_two_princes_within_the_gap(self):
        rows = bpc.swing_rows(load(swing_pull()))
        self.assertEqual([(row["t"], row["victim"], row["first"], row["second"], row["pool"], row["before"],
                           row["killed"]) for row in rows],
                         [(5000, BULWARK, 30000, 28000, 60000, 60000.0, False),
                          (20000, BULWARK, 31000, 30000, 60000, 36000.0, True),
                          (30000, MEND, 5000, 5000, 30000, 30000.0, False)])

    def test_section_shows_the_heavy_and_the_killing(self):
        self.assertEqual(printed(bpc.show_swings, load(swing_pull())), (
            "SWINGS\n"
            "  Valanar's and Taldaram's melee within 0.3 s on one member, against its health pool;\n"
            "  shown at 80% of the pool or killing\n"
            "\n"
            "    0:05.000  Bulwark  30.0k + 28.0k = 58.0k  pool 60.0k, 60.0k before\n"
            "    0:20.000  Bulwark  31.0k + 30.0k = 61.0k  pool 60.0k, 36.0k before  killed\n"
            "  3 double swings, 2 shown, 1 killed\n"))

    def test_no_pair(self):
        self.assertIn("never landed together", printed(bpc.show_swings, load(pull())))


class Spread(unittest.TestCase):
    def test_rows_count_walks_by_reason_dodges_detours_and_hits(self):
        rows = {row["guid"]: row for row in bpc.spread_rows(load(pull()))}
        self.assertEqual(dict(rows[ARCANE]["walks"]), {"reach": 1, "vortex": 1})
        self.assertEqual(dict(rows[SHIV]["walks"]), {"scatter": 1})
        self.assertEqual(dict(rows[SHIV]["dodges"]), {"melee": 1})
        self.assertEqual(dict(rows[SHIV]["hits"]), {"1": 1})
        self.assertEqual(dict(rows[ARCANE]["detours"]), {"around": 1})

    def test_section(self):
        self.assertEqual(printed(bpc.show_spread, load(pull())), (
            "SPREAD\n"
            "  per bot: walks to a new place by reason, vortex dodges, walks around a vortex, scatter windows as"
            " hits:count\n"
            "\n"
            "    Arcane  walks reach 1, vortex 1  dodges -  detours around 1  hits -\n"
            "    Mend  walks -  dodges -  detours -  hits -\n"
            "    Shiv  walks scatter 1  dodges melee 1  detours -  hits 1:1\n"))


def scatter_pull() -> list[dict]:
    return bare_pull(
        note(100, BULWARK, "bpc.phase", "valanar"), note(45000, BULWARK, "bpc.phase", "keleseth"),
        note(90000, BULWARK, "bpc.phase", "valanar"),
        note(100, ARCANE, "bpc.place", "stay"),
        note(15000, SHIV, "bpc.place", "scatter"), note(19500, SHIV, "bpc.place", "none"),
        note(15000, VOLLEY, "bpc.place", "scatter"), note(19500, VOLLEY, "bpc.place", "stay"),
        hit(19000, VALANAR, SHIV, 73039), hit(19000, VALANAR, VOLLEY, 73039), hit(19010, SHIV, VOLLEY, 72817),
        hit(100000, VALANAR, ARCANE, 73039), hit(100000, ARCANE, SHIV, 72817), hit(100020, ARCANE, MEND, 72817),
        hit(110000, VALANAR, ARCANE, 73039))


class Scatter(unittest.TestCase):
    def test_rows_split_walkers_and_hits_and_mark_the_second_valanar_phase(self):
        self.assertEqual(bpc.scatter_rows(load(scatter_pull())), [
            {"t": 19000, "runners": {"melee": 1, "ranged": 1}, "own": {"melee": 1, "ranged": 1}, "shared": {"ranged": 1},
             "second": False},
            {"t": 100000, "runners": {}, "own": {"ranged": 1}, "shared": {"melee": 1, "heal": 1}, "second": True},
            {"t": 110000, "runners": {}, "own": {"ranged": 1}, "shared": {}, "second": False}])

    def test_section(self):
        self.assertEqual(printed(bpc.show_scatter, load(scatter_pull())), (
            "SCATTER\n"
            "  per Empowered Shock Vortex landing: bots walking to a dealt spot, the hits members took of their own and\n"
            "  those a neighbour passed on, by role\n"
            "\n"
            "    0:19.000  walking melee 1, ranged 1  own melee 1, ranged 1  shared ranged 1\n"
            "    1:40.000  walking -  own ranged 1  shared heal 1, melee 1  first of the second Valanar phase\n"
            "    1:50.000  walking -  own ranged 1  shared -\n"
            "  3 landings: shared hits 1.0 a cast (heal 1, melee 1, ranged 1)\n"))

    def test_no_landing(self):
        self.assertIn("no Empowered Shock Vortex landed", printed(bpc.show_scatter, load(pull())))


class Bombs(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(bpc.show_bombs, load(pull())), (
            "BOMBS\n"
            "  per duty bot: bombs juggled, bomb-to-bomb switches, shot windows, bombs its pet stayed under\n"
            "\n"
            "    Volley  bombs 2  switches 1  shots 1  pet 1\n"
            "    Arcane  bombs 1  switches 0  shots 0  pet 0\n"))


class Balls(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(bpc.show_balls, load(pull())), (
            "BALLS\n"
            "  per bot: ball victim spans by kind and answer, Inferno Flame soaks, Inferno catch buttons\n"
            "\n"
            "    Arcane  plain clear 1, plain step 1  soaks 0  flame -\n"
            "    Mend  inferno fewest 1  soaks 0  flame Divine Protection 1\n"
            "    Shiv  -  soaks 1  flame -\n"))


class Brake(unittest.TestCase):
    def test_section_totals_each_hold(self):
        self.assertEqual(printed(bpc.show_brake, load(pull())), (
            "BRAKE\n"
            "  per bot: threat brake holds on the empowered prince and their total\n"
            "\n"
            "    Shiv  holds 1  held 0:02.500\n"))


class Dispels(unittest.TestCase):
    def test_section_counts_each_dispeller(self):
        self.assertEqual(printed(bpc.show_dispels, load(pull())), (
            "DISPELS\n"
            "  per dispeller: Glittering Sparks carriers it was dealt; Mass Dispels dealt and cast\n"
            "\n"
            "    Mend  1  mass dispel 1 dealt, 1 cast\n"))


def idle_pull(*extra: dict) -> list[dict]:
    records = [rec for rec in pull() if rec.get("e") in ("hdr", "pull", "unit", "spell", "end")]
    return records + [
        {"t": 1, "e": "spell", "sp": 5019, "n": "Shoot"},
        {"t": 1, "e": "spell", "sp": 47468, "n": "Claw"},
        {"t": 1, "e": "spell", "sp": 47471, "n": "Execute"},
        {"t": 1, "e": "unit", "g": TOTEM, "en": 31165, "n": "Searing Totem X", "own": SHIV},
        note(100, BULWARK, "bpc.phase", "valanar"),
        note(45000, BULWARK, "bpc.phase", "keleseth"),
        note(50, BULWARK, "bpc.tank", "5"),
        note(50, AEGIS, "bpc.tank", "2"),
        cast(500, MEND, 5019, KELESETH),
        cast(10000, MEND, 5019, KELESETH),
        cast(10500, AEGIS, 1752, KELESETH),
        cast(11000, WOLF, 47468, TALDARAM),
        cast(12000, SHIV, 1752, VALANAR),
        cast(30000, TOTEM, 58702, TALDARAM),
        cast(45500, SHIV, 1752, VALANAR),
        cast(47000, SHIV, 47471, VALANAR),
        {"t": 48000, "e": "cast", "s": SHIV, "sp": 47471, "tgt": VALANAR, "tr": 1},
        *extra,
    ]


class Idle(unittest.TestCase):
    def test_casts_skip_owners_the_empowered_prince_the_swap_triggered_and_totems(self):
        self.assertEqual(bpc.idle_casts(load(idle_pull())),
                         [(10000, MEND, 5019), (11000, WOLF, 47468), (47000, SHIV, 47471)])

    def test_section(self):
        self.assertEqual(printed(bpc.show_idle, load(idle_pull())), (
            "IDLE\n"
            "  casts on a prince without the Invocation by members that don't own him and pets, from 1.5 s after"
            "\n  each Invocation move, by spell, then by role\n"
            "\n"
            "    Shoot 5019  1\n"
            "    Claw 47468  1\n"
            "    Execute 47471  1\n"
            "  3 casts: heal 1, melee 1, pet 1; Searing Totem attacks left out 1\n"))

    def test_guide_fails_past_ten(self):
        self.assertEqual(bpc.guide_idle(load(idle_pull())), (True, "3 casts on an idle prince by non-owners"))
        more = [cast(20000 + 100 * n, MEND, 5019, TALDARAM) for n in range(8)]
        self.assertEqual(bpc.guide_idle(load(idle_pull(*more))), (False, "11 casts on an idle prince by non-owners"))
        self.assertIsNone(bpc.guide_idle(load(bare_pull()))[0])

    def test_none_cast(self):
        self.assertIn("no cast on an idle prince", printed(bpc.show_idle, load(bare_pull())))


def walking_owner() -> list[dict]:
    def move(when: int, by: str) -> dict:
        return {"t": when, "e": "move", "g": AEGIS, "k": "point", "by": by}

    return pull() + [
        move(30000, "icc bpc nucleus"), move(30500, "icc bpc stand"), move(31000, "icc bpc nucleus"),
        move(31500, "icc bpc nucleus"), move(31600, "reach spell"),
        {"t": 32000, "e": "dmg", "s": VALANAR, "d": AEGIS, "sp": 72999, "a": 3000, "ab": 500, "rs": 500},
        snap(5000, [AEGIS, 4655.0, 2789.5, 361.17, 0.0, 100, 0, 0, 1]),
        snap(7000, [AEGIS, 4650.0, 2789.5, 361.17, 0.0, 100, 0, 0, 0]),
    ]


class Nucleus(unittest.TestCase):
    def test_section_groups_casts_by_word(self):
        self.assertEqual(printed(bpc.show_nucleus, load(pull())), (
            "NUCLEUS\n"
            "  per owner: spans of each nucleus answer\n"
            "\n"
            "    Aegis  cast 2, walk 1, cooldown 1, full 1\n"
            "\n"
            "  per owner: nucleus grab cast spans by the action's verdict\n"
            "\n"
            "    Aegis  OK 1, FAILED 1\n"
            "\n"
            "  per Keleseth owner while it held him: nucleus and stand walks issued, switches between the two,\n"
            "  time moving, the highest Shadow Prison tick on it\n"
            "\n"
            "    Aegis  nucleus 0  stand 0  flips 0  moving 0.0 s of 120.0 s  prison peak -\n"))

    def test_owner_walks_count_flips_moving_and_the_prison_peak(self):
        rows = bpc.owner_walk_rows(load(walking_owner()))
        self.assertEqual(rows, [{"guid": AEGIS, "nucleus": 3, "stand": 1, "flips": 2, "moving": 2000,
                                 "prison": 4000, "held": 119950}])
        self.assertIn("    Aegis  nucleus 3  stand 1  flips 2  moving 2.0 s of 120.0 s  prison peak 4.0k\n",
                      printed(bpc.show_nucleus, load(walking_owner())))


def prison_pull() -> list[dict]:
    def move(when: int, guid: int, by: str) -> dict:
        return {"t": when, "e": "move", "g": guid, "k": "point", "by": by}

    def prison(when: int, guid: int, amount: int) -> dict:
        return {"t": when, "e": "dmg", "s": VALANAR, "d": guid, "sp": 72999, "a": amount}

    return pull() + [
        {"t": 30000, "e": "aura", "d": ARCANE, "s": VALANAR, "sp": 72999, "st": 7},
        {"t": 32000, "e": "aura", "d": MEND, "s": VALANAR, "sp": 72999, "st": 3},
        move(30000, ARCANE, "icc bpc stand"), prison(31000, ARCANE, 4000),
        {"t": 40000, "e": "dmg", "s": VALANAR, "d": ARCANE, "sp": 72812, "a": 6000},
        prison(41000, ARCANE, 5000), prison(50000, ARCANE, 1000),
        move(32000, MEND, "icc bpc stand"), prison(33000, MEND, 2000),
        note(42000, ARCANE, "bpc.rest", "rest"), note(52000, ARCANE, "bpc.rest", "none"),
        {"t": 51000, "e": "death", "g": ARCANE, "killer": VALANAR, "blow": [VALANAR, 1000],
         "rewind": [[50000, VALANAR, 72999, 1000]]},
    ]


class Prison(unittest.TestCase):
    def test_rows_split_damage_by_what_moved_the_member(self):
        rows = bpc.prison_rows(load(prison_pull()))
        self.assertEqual([(row["guid"], row["damage"], row["ticks"], row["peak"], row["deaths"], row["rest"],
                           dict(row["causes"])) for row in rows],
                         [(ARCANE, 10000, 3, 7, 1, 9000, {"icc bpc stand": 4000, "knockback": 5000, "no move": 1000}),
                          (MEND, 2000, 1, 3, 0, 0, {"icc bpc stand": 2000})])

    def test_section(self):
        self.assertEqual(printed(bpc.show_prison, load(prison_pull())), (
            "PRISON\n"
            "  per member: Shadow Prison damage and ticks, peak stacks, deaths to it, time in bpc.rest rest, and\n"
            "  the damage by what moved it: knockback within 2.5 s of a vortex or bomb hit, else the last\n"
            "  walk within 4 s, else no move\n"
            "\n"
            "    Arcane (ranged)  10.0k in 3  peak 7  deaths 1  rest 9.0 s  knockback 50%, icc bpc stand 40%,"
            " no move 10%\n"
            "    Mend (heal)  2.0k in 1  peak 3  deaths 0  rest 0.0 s  icc bpc stand 100%\n"
            "\n"
            "    heal   2.0k  icc bpc stand 100%\n"
            "    ranged 10.0k  knockback 50%, icc bpc stand 40%, no move 10%\n"))

    def test_normal_has_no_prison(self):
        records = prison_pull()
        records[0]["diff"] = 1
        self.assertIn("normal, no Shadow Prison", printed(bpc.show_prison, load(records)))


def healer_at(guid: int, x: float, y: float, hp: float = 100) -> list:
    return [guid, x, y, 361.17, 0.0, hp, 0, 0]


def offspot_pull() -> list[dict]:
    records = [rec for rec in pull() if rec.get("e") in ("hdr", "pull", "unit", "spell", "end")]
    records[0]["diff"] = 1
    records[0]["roster"] = [{**member, "r": "heal"} if member["g"] == MEND else member
                            for member in records[0]["roster"]]
    x, y = bpc.VALANAR_SPOT[:2]
    return records + [
        note(50, BULWARK, "bpc.tank", "5"),
        snap(500, placed(BULWARK, x - 65, y + 20), healer_at(MEND, x - 65, y + 21)),
        snap(1000, placed(BULWARK, x, y), healer_at(MEND, x - 23.38, y)),
        snap(10000, placed(BULWARK, x, y + 41)),
        snap(11000, placed(BULWARK, x, y + 31), healer_at(MEND, x - 15, y + 11)),
        snap(12000, placed(BULWARK, x, y + 16)),
        snap(20000, placed(BULWARK, x, y + 31)),
        snap(21000, healer_at(BULWARK, x, y + 31, 0)),
        {"t": 21000, "e": "death", "g": BULWARK, "killer": VALANAR, "blow": [VALANAR, 30000],
         "rewind": [[21000, VALANAR, 0, 30000]]},
    ]


class OffSpot(unittest.TestCase):
    def test_rows_skip_the_walk_in_and_read_the_nearest_healer(self):
        rows = bpc.offspot_rows(load(offspot_pull()))
        self.assertEqual([(row["start"], row["stop"], round(row["peak"]), round(row["first"]), round(row["nearest"]),
                           row["alone"], row["died"]) for row in rows],
                         [(10000, 12000, 41, 47, 25, 1000, False), (20000, 21000, 31, 25, 25, 0, True)])

    def test_section(self):
        self.assertEqual(printed(bpc.show_offspot, load(offspot_pull())), (
            "OFFSPOT\n"
            "  Valanar's tank more than 20 yd off his spot, once he had stood on it: how far, the nearest healer\n"
            "  at the start and at its closest, time with no healer within 38 yd, whether he died\n"
            "\n"
            "    0:10.000  Bulwark  2.0 s  peak 41 yd  healer 47 -> 25 yd  alone 1.0 s\n"
            "    0:20.000  Bulwark  1.0 s  peak 31 yd  healer 25 -> 25 yd  alone 0.0 s  died\n"
            "  2 spans, alone 1.0 s, died 1\n"))

    def test_never_off(self):
        records = [rec for rec in offspot_pull() if rec.get("t", 0) < 10000 or rec.get("e") in ("hdr", "end")]
        self.assertIn("never stood more than 20 yd off", printed(bpc.show_offspot, load(records)))


class Lances(unittest.TestCase):
    def test_rows_split_owner_and_others_and_read_the_beams_at_each_hit(self):
        rows = bpc.lance_rows(load(pull()))
        self.assertEqual(rows, [{"start": 91000, "owners": [AEGIS], "on_owner": 2, "on_others": 1,
                                 "stacks": [2, 1], "deaths": 1}])

    def test_section(self):
        self.assertEqual(printed(bpc.show_lances, load(pull())), (
            "LANCES\n"
            "  per Keleseth phase: his owners, Empowered Shadow Lances on them and on others, the owner's"
            " Shadow Resonance\n  stacks as each landed (min/median/max), lance deaths\n"
            "\n"
            "    1:31.000  Aegis  on owner 2  on others 1  stacks 1/2/2  deaths 1\n"))

    def test_never_empowered(self):
        records = [rec for rec in pull() if not (rec.get("k") == "bpc.phase" and rec.get("txt") == "keleseth")]
        self.assertIn("Keleseth was never empowered", printed(bpc.show_lances, load(records)))

    def test_summary_is_the_banner_and_lances(self):
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "631_5_blood-prince-council_1789800000.ndjson"
            path.write_text("".join(json.dumps(rec) + "\n" for rec in pull()), encoding="utf-8")
            with mock.patch.object(sys, "argv", ["blood_prince_council.py", str(path), "--summary"]):
                out = io.StringIO()
                with contextlib.redirect_stdout(out):
                    self.assertEqual(bpc.main(), 0)
        self.assertIn("LANCES", out.getvalue())
        self.assertIn("CLIMB", out.getvalue())
        self.assertIn("LANDINGS", out.getvalue())
        self.assertNotIn("PHASES", out.getvalue())


NUCLEUS_E = CREATURE | 910


def beam(when: int, holder: int, source: int, removed: bool = False) -> dict:
    return {"t": when, "e": "aura", "d": holder, "s": source, "sp": 71822, **({"r": 1} if removed else {})}


def beams_pull() -> list[dict]:
    records = [rec for rec in pull() if rec.get("e") in ("hdr", "pull", "unit", "spell", "end")]
    far_c = [NUCLEUS_C, 4660.0, 2770.0, 361.17, 0.0, 100, 0, ARCANE]
    arcane = placed(ARCANE, 4640, 2770)
    return records + [
        {"t": 1, "e": "unit", "g": NUCLEUS_E, "en": 38369, "n": "Dark Nucleus"},
        note(50, ARCANE, "bpc.tank", "2"),
        note(1000, BULWARK, "bpc.phase", "valanar"),
        note(10000, BULWARK, "bpc.phase", "keleseth"),
        note(40000, BULWARK, "bpc.phase", "none"),
        note(40500, BULWARK, "bpc.phase", "taldaram"),
        snap(0, arcane, nucleus(NUCLEUS_A, ARCANE), nucleus(NUCLEUS_B, ARCANE), nucleus(NUCLEUS_C, ARCANE)),
        snap(12000, arcane, nucleus(NUCLEUS_A, ARCANE), nucleus(NUCLEUS_B, ARCANE), nucleus(NUCLEUS_C, ARCANE),
             nucleus(NUCLEUS_D)),
        snap(14000, arcane, nucleus(NUCLEUS_A, ARCANE), nucleus(NUCLEUS_B, ARCANE), nucleus(NUCLEUS_C, ARCANE),
             nucleus(NUCLEUS_D, ARCANE)),
        snap(15000, arcane, nucleus(NUCLEUS_A, ARCANE), nucleus(NUCLEUS_B, ARCANE), nucleus(NUCLEUS_C, ARCANE),
             nucleus(NUCLEUS_D, ARCANE), nucleus(NUCLEUS_E)),
        snap(20000, arcane, nucleus(NUCLEUS_A, ARCANE), nucleus(NUCLEUS_B, ARCANE), nucleus(NUCLEUS_C, ARCANE),
             nucleus(NUCLEUS_D, ARCANE), nucleus(NUCLEUS_E)),
        snap(25000, arcane, nucleus(NUCLEUS_B, ARCANE), nucleus(NUCLEUS_C, ARCANE), nucleus(NUCLEUS_D, ARCANE),
             nucleus(NUCLEUS_E)),
        snap(26000, arcane, nucleus(NUCLEUS_B, SHIV), nucleus(NUCLEUS_C, ARCANE), nucleus(NUCLEUS_D, ARCANE),
             nucleus(NUCLEUS_E)),
        snap(30000, arcane, nucleus(NUCLEUS_B, SHIV), far_c, nucleus(NUCLEUS_D, ARCANE), nucleus(NUCLEUS_E)),
        snap(36000, arcane, nucleus(NUCLEUS_C, ARCANE), nucleus(NUCLEUS_D, ARCANE), nucleus(NUCLEUS_E)),
        snap(52000, arcane, nucleus(NUCLEUS_D, ARCANE), nucleus(NUCLEUS_E)),
        beam(1000, ARCANE, NUCLEUS_A), beam(1000, ARCANE, NUCLEUS_B), beam(1000, ARCANE, NUCLEUS_C),
        beam(14500, ARCANE, NUCLEUS_D),
        beam(20000, ARCANE, NUCLEUS_A, True),
        beam(25000, ARCANE, NUCLEUS_B, True),
        beam(30000, ARCANE, NUCLEUS_C, True),
        beam(36000, ARCANE, NUCLEUS_D, True),
        beam(37000, ARCANE, NUCLEUS_D),
        beam(37000, ARCANE, NUCLEUS_C),
        beam(50700, ARCANE, NUCLEUS_C, True),
        beam(51000, ARCANE, NUCLEUS_D, True),
        {"t": 51000, "e": "death", "g": ARCANE, "killer": KELESETH, "blow": [KELESETH, 40000],
         "rewind": [[51000, KELESETH, 72806, 40000]]},
        beam(16000, MEND, NUCLEUS_E, True),
    ]


class Beams(unittest.TestCase):
    def test_rows_read_each_loss_by_cause_and_the_phase_spawns(self):
        rows, outside = bpc.beam_rows(load(beams_pull()))
        self.assertEqual([(row["start"], row["stop"], row["owners"], dict(row["lost"]), row["ages"], row["spawned"],
                           row["taken"]) for row in rows],
                         [(10000, 40000, [ARCANE], {"gone": 1, "taken": 1, "out of 15 yd": 1, "other": 1}, [20000],
                           2, 1)])
        self.assertEqual((dict(outside["lost"]), outside["ages"]), ({"gone": 1, "died": 1}, [50700]))

    def test_section(self):
        self.assertEqual(printed(bpc.show_beams, load(beams_pull())), (
            "BEAMS\n"
            "  per Keleseth phase: Shadow Resonance beams his owners lost, by cause (gone: the nucleus despawned,\n"
            "  median age; taken by another unit; out of 15 yd; owner died), nuclei spawned in it, those an owner"
            " took\n"
            "\n"
            "    0:10.000  Arcane  lost gone 1 (20.0 s), taken 1, out of 15 yd 1, other 1  spawned 2, taken 1\n"
            "  outside his phases: lost gone 1 (50.7 s), died 1\n"))

    def test_no_beam_lost(self):
        records = [rec for rec in pull() if not (rec.get("e") == "aura" and rec.get("r"))
                   and not (rec.get("k") == "bpc.phase" and rec.get("txt") == "keleseth")]
        self.assertIn("no Shadow Resonance beam left a holder of Keleseth", printed(bpc.show_beams, load(records)))


class Thefts(unittest.TestCase):
    def test_rows_name_the_thief_and_its_casts_just_before(self):
        rows, grabs = bpc.theft_rows(load(pull()))
        self.assertEqual([(row["guid"], row["n"], dict(row["spells"])) for row in rows],
                         [(SHIV, 1, {"Sinister Strike": 1}), (WOLF, 1, {})])
        self.assertEqual(dict(grabs), {"owner": 3, "stolen": 2, "other": 1})

    def test_lives_split_by_holder_and_skip_the_living(self):
        self.assertEqual(bpc.nucleus_lives(load(pull())), {"owner": [75.0], "shared": [10.0], "untouched": [75.0]})

    def test_section(self):
        self.assertEqual(printed(bpc.show_thefts, load(pull())), (
            "THEFTS\n"
            "  Dark Nuclei taken off Keleseth's owner, per thief, with its casts at a nucleus in the 1.5 s before\n"
            "\n"
            "    Shiv  thefts 1  casts Sinister Strike 1\n"
            "    Wolf (Volley)  thefts 1  casts -\n"
            "  owner grabs 3, taken off the owner 2, other grabs 1\n"
            "  pet splash autocasts held near a nucleus: Volley 1x 4.0 s\n"
            "  nucleus life in s, median (count) of those that died: owner only 75.0 (1), shared 10.0 (1),"
            " no victim 75.0 (1)\n"))

    def test_no_nucleus(self):
        records = [rec for rec in pull() if rec.get("en") != 38369]
        self.assertIn("no Dark Nucleus in this trace", printed(bpc.show_thefts, load(records)))


class Climb(unittest.TestCase):
    def test_rows_read_the_height_where_each_cast_lands(self):
        rows = bpc.climb_rows(load(pull()))
        self.assertEqual([(row["guid"], round(row["peak"], 1), dict(row["high"]), row["low"]) for row in rows],
                         [(BOMB_A, 20.0, {}, 1), (BOMB_B, 27.0, {"Arcane": 1, "Volley": 1}, 0)])

    def test_section(self):
        self.assertEqual(printed(bpc.show_climb, load(pull())), (
            "CLIMB\n"
            "  Kinetic Bombs over the floor; casts landing above the 18 yd shot window\n"
            "\n"
            "  2 bombs, highest peak 27.0 yd, casts above the window 2 of 3\n"
            "    0:22.000  peak 27.0 yd  above 2: Arcane 1, Volley 1\n"
            "  off the floor (over 20 yd up): Wolf (Volley) 30.0 yd from 0:24.000\n"
            "  under the floor (over 5 yd down): none\n"
            "  Light's Hammer Teleport: 2 units from 1:50.000\n"))

    def test_normal_window_is_seven_seconds_of_fall(self):
        records = pull()
        records[0]["diff"] = 1
        self.assertEqual(bpc.shot_window(load(records)), 14.0)

    def test_no_bomb(self):
        records = [rec for rec in pull() if rec.get("en") not in (38454, 17252) and rec.get("sp") != 70781]
        self.assertEqual(printed(bpc.show_climb, load(records)), (
            "CLIMB\n"
            "  no Kinetic Bomb in this trace\n"
            "  off the floor (over 20 yd up): none\n"
            "  under the floor (over 5 yd down): none\n"
            "  Light's Hammer Teleport: none\n"))

    def test_a_member_through_the_floor_is_named_and_the_raised_stage_is_not(self):
        trace = load(bare_pull(snap(30000, lifted(AEGIS, 2.9), lifted(SHIV, -2.0)),
                               snap(31000, lifted(AEGIS, -70.0), lifted(SHIV, -2.0))))
        self.assertIn("  under the floor (over 5 yd down): Aegis 70.0 yd from 0:31.000\n",
                      printed(bpc.show_climb, trace))
        self.assertIn("1 of 1 (100%) pulls with a member or pet under the floor, 1 fell",
                      printed(bpc.show_changes, trace))


def placed(guid: int, x: float, y: float, height: float = 0.0) -> list:
    return [guid, x, y, 361.17 + height, 0.0, 100, 0, 0]


def blast(when: int, bomb: int, victim: int) -> dict:
    return {"t": when, "e": "dmg", "s": bomb, "d": victim, "sp": 72802, "a": 6000}


def landing_pull() -> list[dict]:
    records = [rec for rec in pull() if rec.get("e") in ("hdr", "pull", "unit", "spell", "end")]
    records[0]["roster"] = [{**member, "c": 3} if member["g"] == VOLLEY else member
                            for member in records[0]["roster"]]
    return records + [
        note(50, BULWARK, "bpc.tank", "5"),
        note(20000, VOLLEY, "bpc.bomb", str(BOMB_A)),
        note(20000, VOLLEY, "bpc.juggle", "walk"),
        note(22000, VOLLEY, "bpc.juggle", "shoot"),
        note(26100, VOLLEY, "bpc.bomb", "0"),
        snap(20000, placed(BOMB_A, 4690, 2760, 20), placed(VOLLEY, 4640, 2760), placed(BULWARK, 4655, 2749)),
        snap(22000, placed(BOMB_A, 4690, 2760, 10), placed(VOLLEY, 4655, 2760)),
        cast(22800, VOLLEY, 75, BOMB_A),
        snap(25000, placed(BOMB_A, 4690, 2760, 3), placed(BULWARK, 4655, 2749)),
        blast(26000, BOMB_A, BULWARK), blast(26010, BOMB_A, ARCANE), blast(26020, BOMB_A, MEND),
        snap(27000, placed(BULWARK, 4655, 2790)),
        note(34000, ARCANE, "bpc.bomb", str(BOMB_B)),
        note(34000, ARCANE, "bpc.juggle", "wait"),
        snap(36000, placed(BOMB_B, 4640, 2770, 8)),
        snap(39000, placed(BOMB_B, 4640, 2770, 2)),
        blast(40000, BOMB_B, SHIV),
        note(40100, ARCANE, "bpc.bomb", "0"),
        blast(60000, BOMB_B, MEND),
    ]


class Landings(unittest.TestCase):
    def test_rows_read_the_duty_bot_at_its_window_and_the_thrown_tank(self):
        rows = bpc.landing_rows(load(landing_pull()))
        self.assertEqual([(row["bomb"], row["dais"], row["duty"], row["far"], row["walked"], row["hit"])
                          for row in rows],
                         [(BOMB_A, True, VOLLEY, True, True, 3), (BOMB_B, False, ARCANE, False, False, 1),
                          (None, False, None, False, False, 1)])
        self.assertAlmostEqual(rows[0]["reach"], 36.4, places=1)
        self.assertAlmostEqual(rows[0]["first"], 0.8)
        self.assertEqual([(guid, round(yd)) for guid, yd in rows[0]["thrown"]], [(BULWARK, 41)])
        self.assertIsNone(rows[1]["reach"])

    def test_section(self):
        self.assertEqual(printed(bpc.show_landings, load(landing_pull())), (
            "LANDINGS\n"
            "  Kinetic Bombs that went off: duty bot, its distance as its shot window opened, its first cast"
            " after,\n  members hit, tanks thrown\n"
            "\n"
            "    0:26.000  dais   Volley  window at 36 yd, walked, first cast +0.8 s  hit 3  thrown Bulwark 41 yd\n"
            "    0:40.000  floor  Arcane  window never opened  hit 1\n"
            "    1:00.000  floor  bomb not sampled  hit 1\n"
            "  3 landings: out of reach as the window opened 1, never opened 1, no duty bot 0, bomb not sampled 1;"
            " tanks thrown 1\n"))

    def test_no_landing(self):
        self.assertIn("no Kinetic Bomb went off", printed(bpc.show_landings, load(pull())))


def lance(when: int, victim: int, amount: int) -> dict:
    return {"t": when, "e": "dmg", "s": KELESETH, "d": victim, "sp": 72811, "a": amount}


def flick_pull() -> list[dict]:
    records = [rec for rec in pull() if rec.get("e") in ("hdr", "pull", "unit", "spell", "end")]
    return records + [
        note(50, BULWARK, "bpc.tank", "5"),
        note(50, AEGIS, "bpc.tank", "2"),
        note(1000, BULWARK, "bpc.phase", "valanar"),
        note(10000, BULWARK, "bpc.phase", "keleseth"),
        note(14000, SHIV, "bpc.brake", "1"),
        note(20000, SHIV, "bpc.brake", "0"),
        snap(2000, prince(KELESETH, AEGIS), placed(AEGIS, 4658, 2749)),
        snap(4000, prince(KELESETH, ARCANE), placed(AEGIS, 4658, 2749)),
        snap(6000, prince(KELESETH, AEGIS), placed(AEGIS, 4668, 2749)),
        snap(10000, prince(KELESETH, AEGIS), placed(AEGIS, 4658, 2749)),
        snap(15000, prince(KELESETH, SHIV), placed(AEGIS, 4667, 2749)),
        lance(16000, SHIV, 40000),
        snap(17000, prince(KELESETH, AEGIS), placed(AEGIS, 4667, 2749)),
        lance(17500, SHIV, 20000),
        snap(20000, prince(KELESETH, VOLLEY), placed(AEGIS, 4658, 2749)),
        lance(21000, VOLLEY, 50000),
        {"t": 21000, "e": "death", "g": VOLLEY, "killer": KELESETH, "blow": [KELESETH, 50000],
         "rewind": [[21000, KELESETH, 72811, 50000]]},
        snap(22000, prince(KELESETH, AEGIS), placed(AEGIS, 4658, 2749)),
        {"t": 25000, "e": "death", "g": AEGIS, "killer": KELESETH, "blow": [KELESETH, 60000],
         "rewind": [[25000, KELESETH, 72811, 60000]]},
        snap(26000, prince(KELESETH, ARCANE)),
        lance(30000, SHIV, 30000),
        snap(30000, prince(KELESETH, MEND)),
    ]


class Flicks(unittest.TestCase):
    def test_rows_skip_other_phases_and_a_dead_owner(self):
        rows, reach = bpc.flick_rows(load(flick_pull()))
        self.assertEqual([(row["t"], row["stop"], row["guid"], row["owner"], round(row["yd"]), row["braked"],
                           row["lanced"], row["killed"]) for row in rows],
                         [(15000, 17000, SHIV, AEGIS, 12, True, 60000, False),
                          (20000, 22000, VOLLEY, AEGIS, 3, False, 50000, True)])
        self.assertEqual(reach, {"hold": [11000, 18000], "phase": [9000, 12000]})

    def test_section(self):
        self.assertEqual(printed(bpc.show_flicks, load(flick_pull())), (
            "FLICKS\n"
            "  Keleseth's victim leaving his living owner in his phase: to whom, braked or not, the owner's distance"
            "\n  from him then, Empowered Shadow Lances on that member until he left it\n"
            "\n"
            "    0:15.000  Shiv melee  braked  owner Aegis 12 yd  lanced 60.0k\n"
            "    0:20.000  Volley ranged  free  owner Aegis 3 yd  lanced 50.0k  killed\n"
            "  2 flicks, 1 onto braked bots, 1 killed; owner within 5 yd of him 61% of his hold, 75% in his phase\n"))

    def test_never_on_an_owner(self):
        self.assertIn("Keleseth never stood on a living owner", printed(bpc.show_flicks, load(pull())))


def standin_pull() -> list[dict]:
    records = [rec for rec in pull() if rec.get("e") in ("hdr", "pull", "unit", "spell", "end")]
    classes = {ARCANE: 9, SHIV: 6}
    records[0]["roster"] = [{**member, "c": classes.get(member["g"], member["c"])} for member in records[0]["roster"]]
    return records + [
        {"t": 1, "e": "spell", "sp": 72811, "n": "Empowered Shadow Lance"},
        note(50, BULWARK, "bpc.tank", "1"),
        note(50, AEGIS, "bpc.tank", "4"),
        note(1000, ARCANE, "bpc.tank", "2"),
        {"t": 10000, "e": "aura", "d": ARCANE, "s": NUCLEUS_A, "sp": 71822},
        {"t": 12000, "e": "aura", "d": ARCANE, "s": NUCLEUS_B, "sp": 71822},
        lance(15000, ARCANE, 30000),
        {"t": 17000, "e": "aura", "d": ARCANE, "s": NUCLEUS_A, "sp": 71822, "r": 1},
        lance(19800, ARCANE, 40000),
        {"t": 19800, "e": "death", "g": ARCANE, "killer": KELESETH, "blow": [KELESETH, 40000],
         "rewind": [[19800, KELESETH, 72811, 40000]]},
        note(20000, ARCANE, "bpc.tank", "0"),
        note(20000, SHIV, "bpc.tank", "2"),
        note(21000, SHIV, "bpc.walkin", "walk"),
        note(22000, SHIV, "bpc.walkin", "wait"),
        note(23000, SHIV, "bpc.walkin", "walk"),
        note(24000, SHIV, "bpc.walkin", "in"),
        note(27000, SHIV, "bpc.walkin", "none"),
        note(28000, SHIV, "bpc.walkin", "walk"),
        note(29000, SHIV, "bpc.walkin", "none"),
        note(31000, SHIV, "bpc.walkin", "wait"),
        note(32000, SHIV, "bpc.walkin", "walk"),
        note(33000, SHIV, "bpc.walkin", "in"),
        note(34000, SHIV, "bpc.walkin", "none"),
        note(35000, SHIV, "bpc.walkin", "wait"),
        note(36000, SHIV, "bpc.walkin", "none"),
        note(40000, SHIV, "bpc.regain", "off"),
        note(45000, SHIV, "bpc.regain", "walk"),
        note(46000, SHIV, "bpc.regain", "wait"),
        note(46500, SHIV, "bpc.regain", "walk"),
        note(47000, SHIV, "bpc.regain", "in"),
        note(47250, SHIV, "bpc.regain", "off"),
        note(60000, SHIV, "bpc.regain", "none"),
        note(70000, SHIV, "bpc.regain", "walk"),
        note(72000, SHIV, "bpc.regain", "none"),
        lance(25000, SHIV, 90000),
        lance(26000, VOLLEY, 90000),
        {"t": 1, "e": "spell", "sp": 10278, "n": "Hand of Protection"},
        {"t": 25500, "e": "aura", "d": ARCANE, "s": MEND, "sp": 10278},
        {"t": 30000, "e": "aura", "d": SHIV, "s": MEND, "sp": 10278},
        {"t": 30000, "e": "aura", "d": VOLLEY, "s": MEND, "sp": 10278},
        {"t": 40000, "e": "aura", "d": SHIV, "s": MEND, "sp": 10278, "r": 1},
    ]


class StandIns(unittest.TestCase):
    def test_rows_skip_tanks_and_read_class_stacks_and_death(self):
        rows = bpc.standin_rows(load(standin_pull()))
        self.assertEqual([(row["guid"], row["cls"], row["start"], row["held"], row["stacks"], row["died"], row["by"],
                           row["walks"], row["reached"], row["regains"], row["regained"]) for row in rows],
                         [(ARCANE, "warlock", 1000, 19000, [2, 1], 19800, "Empowered Shadow Lance 72811", 0, 0, 0, 0),
                          (SHIV, "death knight", 20000, 100000, [0], None, None, 3, 2, 2, 1)])

    def test_section(self):
        self.assertEqual(printed(bpc.show_standins, load(standin_pull())), (
            "STANDINS\n"
            "  per member outside the tank role that held Keleseth: its class, from when, how long, Empowered Shadow"
            "\n  Lances on it and its Shadow Resonance stacks as each landed, immunities on it and its death while it"
            "\n  held him\n"
            "\n"
            "    Arcane  warlock  0:01.000  19.0 s  lances 2 at 2, 1  died 0:19.800 Empowered Shadow Lance 72811\n"
            "    Shiv  death knight  0:20.000  100.0 s  lances 1 at 0  walked in 2 of 3  back in taunt reach 1 of 2"
            "  Hand of Protection 0:30.000\n"
            "  2 stand-ins: death knight 1, warlock 1; died holding him 1\n"))

    def test_tanks_only(self):
        self.assertIn("nobody outside the tank role held Keleseth", printed(bpc.show_standins, load(pull())))


def opening_pull() -> list[dict]:
    return bare_pull(
        {"t": 1, "e": "spell", "sp": 355, "n": "Taunt"},
        {"t": 1, "e": "spell", "sp": bpc.RIGHTEOUS_DEFENSE, "n": "Righteous Defense"},
        snap(500, prince(VALANAR, BULWARK), prince(KELESETH, AEGIS), prince(TALDARAM, MEND)),
        cast(900, BULWARK, 355, TALDARAM),
        snap(1500, prince(VALANAR, BULWARK), prince(KELESETH, AEGIS), prince(TALDARAM, BULWARK)),
        cast(2000, AEGIS, bpc.RIGHTEOUS_DEFENSE, MEND),
        {"t": 9000, "e": "death", "g": ARCANE, "killer": VALANAR, "blow": [VALANAR, 3000],
         "rewind": [[9000, VALANAR, 0, 3000]]},
        cast(16000, BULWARK, 355, VALANAR),
        snap(16000, prince(VALANAR, SHIV), prince(KELESETH, AEGIS), prince(TALDARAM, BULWARK)))


class Opening(unittest.TestCase):
    def test_rows_weigh_each_snapshot_and_stop_at_the_window(self):
        rows, off, taunts, deaths = bpc.opening_rows(load(opening_pull()))
        self.assertEqual(rows, [(500, "valanar on Bulwark (tank)"), (500, "keleseth on Aegis (tank)"),
                                (500, "taldaram on Mend (heal)"), (900, "Bulwark casts Taunt 355 on Prince Taldaram"),
                                (1500, "taldaram on Bulwark (tank)"),
                                (2000, "Aegis casts Righteous Defense 31789 on Mend"), (9000, "Arcane (ranged) died")])
        self.assertEqual(off, {"valanar": 0, "keleseth": 0, "taldaram": 1000})
        self.assertEqual((taunts["taunts"], taunts["Righteous Defense"], deaths), (1, 1, 1))

    def test_section_totals(self):
        self.assertIn("  off a tank: valanar 0.0 s, keleseth 0.0 s, taldaram 1.0 s; taunts 1, Righteous Defense 1;"
                      " deaths 1\n", printed(bpc.show_opening, load(opening_pull())))

    def test_no_snapshot(self):
        self.assertIn("no prince victim, taunt or death in the first 15 s", printed(bpc.show_opening, load(bare_pull())))

    def test_lead_holds_inside_the_window(self):
        trace = load(bare_pull(note(300, BULWARK, bpc.LEAD, "go"), note(1300, AEGIS, bpc.LEAD, "wait"),
                               note(3400, AEGIS, bpc.LEAD, "go"), note(20000, AEGIS, bpc.LEAD, "wait")))
        rows, _, _, _ = bpc.opening_rows(trace)
        self.assertEqual(rows, [(1300, "Aegis holds its walk for threat"), (3400, "Aegis walks on")])


class Defensives(unittest.TestCase):
    def test_window_cast_and_call(self):
        self.assertEqual(printed(bpc.show_defensives, load(pull())), (
            "DEFENSIVES\n"
            "  1:31.200  Aegis       0:00.800  offered Shield Wall; cast Shield Wall +0.1s\n"
            "  calls to a human tank  871 1:33.000\n"))

    def test_no_window(self):
        records = [rec for rec in pull() if rec.get("k") != "bpc.defensive"]
        self.assertIn("bpc.defensive never offered a button", printed(bpc.show_defensives, load(records)))


class Cheats(unittest.TestCase):
    def test_other_encounters_keys_are_pointed_elsewhere(self):
        self.assertEqual(printed(bpc.show_cheats, load(pull())), (
            "CHEATS\n"
            "  no cheat of this encounter fired\n"
            "  2 use(s) under other encounters' keys: icecrown_citadel.py --cheats\n"))


class Banner(unittest.TestCase):
    def test_every_probe_present(self):
        self.assertIn("all bpc.* probes present", printed(bpc.show_banner, load(pull())))

    def test_a_missing_probe_is_named(self):
        records = [rec for rec in pull() if rec.get("k") != "bpc.bomb"]
        self.assertIn("probes absent from this trace: bpc.bomb", printed(bpc.show_banner, load(records)))

    def test_trash_pull_is_refused(self):
        self.assertIn("not a Blood Prince Council pull", printed(bpc.show_phases, load(pull("blood-prince-trash"))))


INFERNO = CREATURE | 911
PLAIN = CREATURE | 912


def aura(when: int, holder: int, source: int, spell: int, removed: bool = False, stacks: int = 1) -> dict:
    return {"t": when, "e": "aura", "d": holder, "s": source, "sp": spell, "st": stacks, **({"r": 1} if removed else {})}


def hit(when: int, source: int, victim: int, spell: int, amount: int = 1000) -> dict:
    return {"t": when, "e": "dmg", "s": source, "d": victim, "sp": spell, "a": amount}


def guide_frame(when: int, *extra: list, keleseth: int = AEGIS) -> dict:
    return snap(when, prince(VALANAR, BULWARK), prince(KELESETH, keleseth), prince(TALDARAM, BULWARK), *extra)


def ball(guid: int, x: float, victim: int) -> list:
    return [guid, x, 2750.0, 361.17, 0.0, 100, 0, victim]


def guide_pull(diff: int = 3) -> list[dict]:
    records = [rec for rec in pull() if rec.get("e") in ("hdr", "pull", "unit", "spell", "end")]
    records[0] = {**records[0], "diff": diff}
    return records + [
        {"t": 1, "e": "unit", "g": INFERNO, "en": 38451, "n": "Ball of Inferno Flame"},
        {"t": 1, "e": "unit", "g": PLAIN, "en": 38332, "n": "Ball of Flame"},
        note(100, BULWARK, "bpc.phase", "valanar"),
        note(45000, BULWARK, "bpc.phase", "keleseth"),
        note(91000, BULWARK, "bpc.phase", "taldaram"),
        note(50, BULWARK, "bpc.tank", "5"),
        note(50, AEGIS, "bpc.tank", "2"),
        guide_frame(1000, [WOLF, 4650.0, 2760.0, 361.17, 0.0, 100, 0, BOMB_A], lifted(BOMB_A, 10),
                    lifted(BOMB_B, 10)),
        aura(19000, MEND, BULWARK, 70940),
        hit(20000, VALANAR, BULWARK, 73039),
        hit(20000, VALANAR, SHIV, 73039),
        hit(20100, SHIV, ARCANE, 72817),
        aura(25000, MEND, BULWARK, 70940, removed=True),
        cast(30000, VALANAR, 72037, 0),
        hit(35000, VALANAR, ARCANE, 72814),
        cast(50000, VALANAR, 72037, 0),
        guide_frame(46000, nucleus(NUCLEUS_A, AEGIS)),
        guide_frame(47000, nucleus(NUCLEUS_A, BULWARK)),
        aura(45200, AEGIS, MEND, 33206),
        hit(45500, KELESETH, AEGIS, 72811, 40000),
        aura(45700, AEGIS, MEND, 33206, removed=True),
        hit(45900, KELESETH, AEGIS, 72811, 60000),
        beam(46000, AEGIS, NUCLEUS_A), beam(46000, AEGIS, NUCLEUS_B), beam(46000, AEGIS, NUCLEUS_C),
        beam(46000, AEGIS, NUCLEUS_D),
        hit(50000, KELESETH, AEGIS, 72811, 20000),
        hit(52000, KELESETH, AEGIS, 72811, 20000),
        cast(46500, MEND, 32182, 0),
        hit(60000, PLAIN, ARCANE, 72791, 10000),
        aura(70000, SHIV, TALDARAM, 72798), aura(70800, SHIV, TALDARAM, 72798, removed=True),
        aura(71000, ARCANE, TALDARAM, 72798), aura(74000, ARCANE, TALDARAM, 72798, removed=True),
        aura(72000, MEND, TALDARAM, 72798), aura(72500, MEND, TALDARAM, 72798, removed=True),
        note(79000, SHIV, "bpc.prison", "Divine Protection"),
        aura(80000, SHIV, VALANAR, 72999, stacks=4),
        note(80000, SHIV, "bpc.prison", "covered"),
        {"t": 100000, "e": "death", "g": ARCANE, "killer": VALANAR, "blow": [VALANAR, 3000],
         "rewind": [[100000, VALANAR, 72999, 3000]]},
        guide_frame(92000, ball(INFERNO, 4600.0, MEND), placed(MEND, 4620, 2750)),
        aura(93000, MEND, MEND, 31821),
        guide_frame(94000, ball(INFERNO, 4610.0, MEND), placed(MEND, 4630, 2750)),
        hit(94500, INFERNO, MEND, 72791, 12000),
        hit(94500, INFERNO, SHIV, 72791, 16000),
        aura(99000, MEND, MEND, 31821, removed=True),
        guide_frame(110000, keleseth=SHIV),
    ]


class Guide(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(bpc.show_guide, load(guide_pull())), (
            "GUIDE\n"
            "  per guide tactic: pass, FAIL or n/a, the measured value, the pass threshold\n"
            "\n"
            "    tank jobs        pass  valanar on a tank 100%, keleseth on a tank or his stand-in 83%,"
            " taldaram on a tank 100%  [each >= 80%]\n"
            "    stair-top tanks  FAIL  valanar 0%, taldaram 0% of snapshots on their owner within 8 yd of its spot"
            "  [each >= 80% from 0:15.000]\n"
            "    in reach         n/a   no ranged sampled with a prince empowered  [ranged each <= 12%]\n"
            "    opening          n/a   no snapshot of the raid; deaths in the first 15 s 0"
            "  [no death in the first 15 s]\n"
            "    keleseth heals   n/a   no Empowered Shadow Lance on Keleseth's holder under 3 stacks"
            "  [>= 80% of those lances]\n"
            "    hymn on landing  n/a   no landing hit 3 or more, no Divine Hymn"
            "  [one after a landing, none elsewhere]\n"
            "    nitro boosts     n/a   no Nitro Boosts used  [every use on a throw or a bomb walk]\n"
            "    vortex spread    pass  1.0 knockbacks off a neighbour per cast (1 / 1)  [<= 2 per cast]\n"
            "    vortex dodge     pass  0.5 hits per vortex (1 / 2)  [<= 1 per vortex]\n"
            "    divine guardian  pass  1 of 1 (100%) landings under Divine Guardian  [>= 50% of landings]\n"
            "    kinetic bombs    pass  0 of 2 went off; a pet on 1 of 2 (50%)  [none went off]\n"
            "    prince holds     pass  valanar 100%, keleseth 92%, taldaram 100%  [each >= 80% on its owner]\n"
            "    nucleus stacks   pass  median 4 stacks at 4 lances on the owner  [median >= 4]\n"
            "    nucleus thefts   FAIL  1 by tanks, 1 by anyone  [none by a tank]\n"
            "    lance externals  pass  1 of 2 (50%) lances under 3 stacks; lance deaths 0"
            "  [>= 50% of those lances]\n"
            "    sparks dispels   pass  median 0.8 s on a member (3 carriers)  [median <= 2 s]\n"
            "    inferno away     pass  1 of 1 (100%) victims that moved went away from the ball"
            "  [>= 75% of movers]\n"
            "    aura mastery     pass  1 of 1 phases with a stacked explosion; 1 of 1 (100%) of those"
            "  [every phase with a stacked explosion]\n"
            "    inferno soak     pass  16.0k per member hit against a plain ball's 10.0k (1.6x)"
            "  [<= 2x a plain ball]\n"
            "    heroism          FAIL  first at 0:46.500 with keleseth empowered"
            "  [cast, valanar or taldaram empowered]\n"
            "    shadow prison    FAIL  deaths 1, peak 4 stacks, bpc.prison buttons 1  [no death to it]\n"
            "    idle princes     pass  0 casts on an idle prince by non-owners  [<= 10 a pull]\n"))

    def test_normal_has_no_prison_and_bare_pull_reads_na(self):
        out = printed(bpc.show_guide, load(guide_pull(diff=1)))
        self.assertIn("shadow prison    n/a   normal, no Shadow Prison", out)
        bare = [rec for rec in pull() if rec.get("e") in ("hdr", "pull", "unit", "spell", "end")]
        out = printed(bpc.show_guide, load(bare))
        self.assertIn("vortex spread    n/a   no Empowered Shock Vortex landed", out)
        self.assertIn("aura mastery     n/a   no Ball of Inferno Flame went off", out)
        self.assertIn("heroism          n/a   no shaman in the raid", out)
        bare[0] = {**bare[0], "roster": [{**member, "c": 7} for member in bare[0]["roster"]]}
        self.assertIn("heroism          FAIL  never cast", printed(bpc.show_guide, load(bare)))

    def test_a_victim_walking_toward_the_ball_fails(self):
        records = [rec for rec in guide_pull() if not (rec.get("e") == "snap" and rec["t"] == 94000)]
        records.append(guide_frame(94000, ball(INFERNO, 4610.0, MEND), placed(MEND, 4612, 2750)))
        self.assertIn("inferno away     FAIL  0 of 1 (0%)", printed(bpc.show_guide, load(records)))

    def test_a_victim_walking_back_once_the_ball_left_it_still_went_away(self):
        records = sorted(guide_pull() + [
            guide_frame(95000, ball(INFERNO, 4615.0, SHIV), placed(MEND, 4630, 2750)),
            guide_frame(97000, ball(INFERNO, 4620.0, SHIV), placed(MEND, 4605, 2750)),
        ], key=lambda rec: rec.get("t", -1))
        self.assertIn("inferno away     pass  1 of 1 (100%)", printed(bpc.show_guide, load(records)))

    def test_a_ball_landing_after_the_swap_counts_toward_its_own_phase(self):
        late = CREATURE | 913
        records = sorted(guide_pull() + [
            {"t": 1, "e": "unit", "g": late, "en": 38451, "n": "Ball of Inferno Flame"},
            guide_frame(95000, ball(late, 4600.0, MEND)),
            note(105000, BULWARK, "bpc.phase", "valanar"),
            hit(106000, late, MEND, 72791, 20000),
        ], key=lambda rec: rec.get("t", -1))
        self.assertIn("aura mastery     pass  1 of 1 phases with a stacked explosion; 1 of 2 (50%) of those",
                      printed(bpc.show_guide, load(records)))

    def test_a_ball_soaked_to_its_plain_flames_needs_no_aura_mastery(self):
        records = [rec for rec in guide_pull() if not (rec.get("s") == INFERNO and rec.get("d") == SHIV)]
        self.assertIn("aura mastery     n/a   no Inferno ball went off with stacks (1 soaked to none)",
                      printed(bpc.show_guide, load(records)))

    def test_a_stacked_ball_without_aura_mastery_fails(self):
        records = [rec for rec in guide_pull() if rec.get("sp") != 31821]
        self.assertIn("aura mastery     FAIL  0 of 1 phases with a stacked explosion",
                      printed(bpc.show_guide, load(records)))

    def test_guide_stays_out_of_the_summary(self):
        self.assertNotIn("guide", bpc.SUMMARY)
        self.assertIn("guide", [name for name, _, _ in bpc.SECTIONS])


def bare_pull(*extra: dict) -> list[dict]:
    records = [rec for rec in pull() if rec.get("e") in ("hdr", "pull", "unit", "spell", "end")]
    return sorted(records + list(extra), key=lambda rec: rec.get("t", -1))


def at(guid: int, spot: tuple, off: float = 0.0, health: float = 100.0) -> list:
    return [guid, spot[0] + off, spot[1], spot[2], 0.0, health, 0, 0]


def jobs_pull(diff: int, taldaram_victim: int) -> Trace:
    records = bare_pull(snap(5000, prince(VALANAR, BULWARK), prince(KELESETH, AEGIS),
                             prince(TALDARAM, taldaram_victim)))
    records[0] = {**records[0], "diff": diff}
    return load(records)


class GuideTankJobs(unittest.TestCase):
    def test_every_prince_on_a_tank_passes(self):
        for diff in (1, 3):
            self.assertEqual(bpc.guide_tank_jobs(jobs_pull(diff, BULWARK)), (
                True, "valanar on a tank 100%, keleseth on a tank or his stand-in 100%, taldaram on a tank 100%"))

    def test_taldaram_on_a_dps_warrior_fails_on_heroic_too(self):
        for diff in (1, 3):
            self.assertEqual(bpc.guide_tank_jobs(jobs_pull(diff, SHIV)), (
                False, "valanar on a tank 100%, keleseth on a tank or his stand-in 100%, taldaram on a tank 0%"))

    def test_keleseth_on_his_stand_in_counts_but_not_on_other_melee(self):
        def standin_pull(owner: int) -> Trace:
            return load(bare_pull(note(50, BULWARK, "bpc.tank", "1"), note(50, AEGIS, "bpc.tank", "4"),
                                  note(50, owner, "bpc.tank", "2"),
                                  snap(5000, prince(VALANAR, BULWARK), prince(KELESETH, SHIV),
                                       prince(TALDARAM, AEGIS))))

        self.assertEqual(bpc.guide_tank_jobs(standin_pull(SHIV)), (
            True, "valanar on a tank 100%, keleseth on a tank or his stand-in 100%, taldaram on a tank 100%"))
        self.assertEqual(bpc.guide_tank_jobs(standin_pull(ARCANE)), (
            False, "valanar on a tank 100%, keleseth on a tank or his stand-in 0%, taldaram on a tank 100%"))


WALKED = CREATURE | 914
IDLE = CREATURE | 915


def inferno_pull() -> list[dict]:
    return bare_pull(
        {"t": 1, "e": "unit", "g": INFERNO, "en": 38451, "n": "Ball of Inferno Flame"},
        {"t": 1, "e": "unit", "g": WALKED, "en": 38451, "n": "Ball of Inferno Flame"},
        {"t": 1, "e": "unit", "g": IDLE, "en": 38451, "n": "Ball of Inferno Flame"},
        cast(55000, VOLLEY, 34477, BULWARK),
        aura(62000, VOLLEY, VOLLEY, 35079),
        aura(66000, VOLLEY, VOLLEY, 35079, removed=True),
        snap(60000, ball(INFERNO, 4678.0, 0), placed(BULWARK, 4680.0, 2750.0)),
        note(60500, SHIV, "bpc.soak", "1"),
        note(60500, ARCANE, "bpc.soak", "1"),
        hit(62000, INFERNO, SHIV, 72787),
        hit(62200, INFERNO, SHIV, 72787),
        snap(63000, ball(INFERNO, 4678.0, BULWARK), placed(BULWARK, 4680.0, 2750.0)),
        hit(63500, INFERNO, BULWARK, 72791, 12000 + 2 * 4800),
        hit(63500, INFERNO, SHIV, 72791, 12000 + 2 * 4800),
        hit(63800, INFERNO, SHIV, 72787),
        {"t": 64000, "e": "death", "g": SHIV, "killer": INFERNO, "blow": [INFERNO, 30000]},
        snap(80000, ball(WALKED, 4678.0, 0), placed(MEND, 4658.0, 2750.0)),
        note(80500, ARCANE, "bpc.wait", f"stop {WALKED & 0xFFFFFFFF}"),
        snap(83000, ball(WALKED, 4678.0, MEND), placed(MEND, 4670.0, 2750.0)),
        {"t": 84000, "e": "death", "g": MEND, "killer": WALKED, "blow": [WALKED, 30000]},
        {"t": 84000, "e": "death", "g": ARCANE, "killer": WALKED, "blow": [WALKED, 30000]},
        snap(100000, ball(IDLE, 4678.0, 0)))


class Infernos(unittest.TestCase):
    def test_section_names_redirects_and_walk_ins(self):
        self.assertEqual(printed(bpc.show_infernos, load(inferno_pull())), (
            "INFERNOS\n"
            "  per Ball of Inferno Flame: its first victim's yards to it at birth and at the chase, how it got"
            " within 16.5 yd, victims, bots bpc.wait stopped,\n  soakers with an Empowered Flare hit of those dealt,"
            " Flare hits before it went off, stacks left as it went off, deaths\n"
            "\n"
            "         born      chase  victim                  birth  chase  how        victims  stopped"
            "  soak  flares  left  deaths\n"
            "     1:00.000   1:03.000  Bulwark (tank)            2.0    2.0  redirect         1        0"
            "   1/2       2     2       1\n"
            "     1:20.000   1:23.000  Mend (heal)              20.0    8.0  walked in        1        1"
            "   0/0       0     -       2\n"
            "     1:40.000          -  never chased                -      -  -                0        0"
            "   0/0       0     -       0\n"
            "\n"
            "    3 balls: 1 on a redirect, 1 walked in, 0 switched victims, 1 of 2 soakers hit, 3 deaths\n"))

    def test_a_victim_already_in_reach_at_birth_is_no_walk_in(self):
        records = [rec for rec in inferno_pull() if not (rec.get("e") == "snap" and rec["t"] == 80000)]
        records.append(snap(80000, ball(WALKED, 4678.0, 0), placed(MEND, 4668.0, 2750.0)))
        rows = bpc.inferno_rows(load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertEqual([row["how"] for row in rows], ["redirect", "-", "-"])


VORTEX = CREATURE | 916


def vortex_frame(when: int, arcane: float, mend: float, vortex: bool = True) -> dict:
    rows = [placed(SHIV, 4652.0, 2760.0), placed(ARCANE, arcane, 2760.0), placed(MEND, mend, 2760.0)]
    return snap(when, *rows, *([placed(VORTEX, 4650.0, 2760.0)] if vortex else []))


def vortex_hits_pull() -> list[dict]:
    return bare_pull(
        {"t": 1, "e": "unit", "g": VORTEX, "en": 38422, "n": "Shock Vortex"},
        {"t": 5000, "e": "move", "g": MEND, "k": "point", "x": 4665.0, "y": 2760.0, "z": 361.2, "ok": 1,
         "by": "reach spell"},
        vortex_frame(9000, 4630.0, 4665.0, vortex=False),
        vortex_frame(10000, 4630.0, 4665.0),
        vortex_frame(11000, 4630.0, 4665.0),
        note(12000, ARCANE, "bpc.detour", "blocked"),
        {"t": 12000, "e": "move", "g": ARCANE, "k": "point", "x": 4660.0, "y": 2760.0, "z": 361.2, "ok": 1,
         "by": "icc bpc stand"},
        {"t": 12100, "e": "move", "g": SHIV, "k": "point", "x": 4600.0, "y": 2760.0, "z": 361.2, "ok": 0,
         "by": "icc bpc dodge"},
        hit(12400, BOMB_A, MEND, 72802),
        vortex_frame(12500, 4636.0, 4663.0),
        vortex_frame(13000, 4641.0, 4658.0),
        hit(13200, VORTEX, ARCANE, 72814),
        hit(13500, VORTEX, MEND, 72814),
        hit(14500, VORTEX, SHIV, 72814),
        vortex_frame(15000, 4641.0, 4658.0))


class VortexHits(unittest.TestCase):
    def test_section_names_the_knock_or_walk_that_carried_each_member_in(self):
        self.assertEqual(printed(bpc.show_vortex_hits, load(vortex_hits_pull())), (
            "VORTEX HITS\n"
            "  per Shock Vortex hit on a member: how it last got within 12 yd of the vortex, by role: a knock"
            " landing\n  as it crossed, else the walk it was on; `from inside` and `landed on` were inside since"
            " the vortex\n  appeared, with and without a walk since\n"
            "\n"
            "    heal     1  knocked in by a bomb 1\n"
            "    melee    1  landed on 1\n"
            "    ranged   1  icc bpc stand walked in 1\n"
            "  stand walks in, by bpc.detour as issued: blocked 1\n"
            "  3 hits; most: Arcane (ranged) 1, Mend (heal) 1, Shiv (melee) 1\n"))


def held(guid: int, spot: tuple, victim: int, off: float = 0.0) -> list:
    return [guid, spot[0] + off, spot[1], spot[2], 0.0, 100, 0, victim]


class GuideStairTop(unittest.TestCase):
    def test_each_prince_on_its_owner_counts_against_the_spot_that_owner_holds(self):
        trace = load(bare_pull(
            note(100, BULWARK, "bpc.tank", "5"),
            note(100, AEGIS, "bpc.tank", "2"),
            snap(5000, held(VALANAR, bpc.VALANAR_SPOT, BULWARK, 30.0),
                 held(TALDARAM, bpc.VALANAR_SPOT, BULWARK, 30.0)),
            snap(20000, held(VALANAR, bpc.VALANAR_SPOT, BULWARK), held(TALDARAM, bpc.VALANAR_SPOT, BULWARK, 2.0)),
            snap(30000, held(VALANAR, bpc.VALANAR_SPOT, SHIV, 30.0), held(TALDARAM, bpc.TALDARAM_SPOT, BULWARK)),
            note(35000, BULWARK, "bpc.tank", "1"),
            note(35000, AEGIS, "bpc.tank", "4"),
            snap(40000, held(VALANAR, bpc.VALANAR_SPOT, BULWARK), held(TALDARAM, bpc.TALDARAM_SPOT, AEGIS))))
        self.assertEqual(bpc.guide_stair_top(trace), (
            False, "valanar 100%, taldaram 67% of snapshots on their owner within 8 yd of its spot"))

    def test_never_on_an_owner_reads_na(self):
        trace = load(bare_pull(snap(20000, held(VALANAR, bpc.VALANAR_SPOT, SHIV))))
        self.assertIsNone(bpc.guide_stair_top(trace)[0])


def places_pull() -> list[dict]:
    spot = bpc.VALANAR_SPOT
    records = bare_pull(
        note(100, BULWARK, "bpc.phase", "valanar"), note(50, BULWARK, "bpc.tank", "5"),
        snap(10000, at(VALANAR, spot), at(BULWARK, spot), at(VOLLEY, spot, 37.0), at(ARCANE, spot, 34.0),
             at(MEND, spot, 20.0)),
        snap(11000, at(VALANAR, spot), at(BULWARK, spot), at(VOLLEY, spot, 37.0), at(ARCANE, spot, 30.0),
             at(MEND, spot, 40.0)),
        hit(11500, VALANAR, ARCANE, 72817),
        snap(12000, at(VALANAR, spot), at(BULWARK, spot), at(VOLLEY, spot, 5.0), at(ARCANE, spot, 10.0),
             at(MEND, spot, 40.0)),
        snap(13000, at(VALANAR, spot), at(BULWARK, spot), at(VOLLEY, spot, 5.0), at(ARCANE, spot, 10.0),
             at(MEND, spot, 40.0)))
    records[0] = {**records[0], "roster": [{**member, "c": "hunter" if member["g"] == VOLLEY else member["c"]}
                                           for member in records[0]["roster"]]}
    return records


class Places(unittest.TestCase):
    def test_own_yards_leave_a_throw_out_and_a_hunter_shoots_from_7_to_38_yd(self):
        shares = bpc.place_shares(load(places_pull()))
        self.assertEqual(shares["yards"], 4.0 + 32.0 + 20.0)
        self.assertEqual((shares["valanar", "ranged"], shares["valanar", "out"]), (6000, 2000))
        self.assertEqual((shares["valanar", "owner"], shares["valanar", "bare"]), (3000, 2000))

    def test_guide_row_reads_each_phase(self):
        self.assertEqual(bpc.guide_reach(load(places_pull())), (
            False, "V/K/T ranged out of reach of the empowered prince 33/-/-%, his owner short of two healers 67/-/-%"))
        self.assertEqual(bpc.guide_reach(load(bare_pull())), (None, "no ranged sampled with a prince empowered"))

    def test_change_row_totals_the_places_and_what_they_should_cost_or_save(self):
        self.assertIn("56 own yd a pull; V/K/T ranged out of reach 33/-/-%, owner short of two healers 67/-/-%; shared"
                      " vortex hits a cast 0.0, first of the second Valanar phase -; Flames hits 0; Inferno balls with"
                      " stacks 0 of 0", change_line("own places", load(places_pull())))
        self.assertIn("shared vortex hits a cast 0.7, first of the second Valanar phase 2;",
                      change_line("own places", load(scatter_pull())))


class GuideOpening(unittest.TestCase):
    def test_a_death_in_the_first_seconds_fails(self):
        stack = (4640.0, 2769.0, 361.17)
        trace = load(bare_pull(
            snap(500, at(BULWARK, stack), at(AEGIS, stack), at(SHIV, stack), at(MEND, stack), at(VOLLEY, stack),
                 at(ARCANE, stack, 15.0)),
            {"t": 9000, "e": "death", "g": ARCANE, "killer": VALANAR, "blow": [VALANAR, 3000],
             "rewind": [[9000, VALANAR, 0, 3000]]}))
        self.assertEqual(bpc.guide_opening(trace),
                         (False, "1 of 3 healers and ranged off the raid's stack at 0:00.500;"
                                 " deaths in the first 15 s 1"))


class GuideKelesethHeals(unittest.TestCase):
    def test_lances_under_three_stacks_read_the_holders_last_health(self):
        spot = (4660.0, 2780.0, 361.17)
        trace = load(bare_pull(
            note(50, AEGIS, "bpc.tank", "2"),
            snap(10000, at(AEGIS, spot, health=95.0)),
            hit(10500, KELESETH, AEGIS, 72811, 20000),
            snap(20000, at(AEGIS, spot, health=70.0)),
            hit(20500, KELESETH, AEGIS, 72811, 20000),
            beam(25000, AEGIS, NUCLEUS_A), beam(25000, AEGIS, NUCLEUS_B), beam(25000, AEGIS, NUCLEUS_C),
            snap(29000, at(AEGIS, spot, health=40.0)),
            hit(30000, KELESETH, AEGIS, 72811, 20000),
            hit(31000, KELESETH, SHIV, 72811, 20000)))
        self.assertEqual(bpc.guide_keleseth_heals(trace),
                         (False, "1 of 2 (50%) lances under 3 stacks found his holder at 90%+"))


class GuideHymn(unittest.TestCase):
    def landing(self, *hymns: int) -> Trace:
        return load(bare_pull(blast(20000, BOMB_A, SHIV), blast(20100, BOMB_A, ARCANE), blast(20200, BOMB_A, MEND),
                              blast(40000, BOMB_B, SHIV),
                              *(cast(when, MEND, bpc.DIVINE_HYMN, 0) for when in hymns)))

    def test_one_after_a_landing_passes(self):
        self.assertEqual(bpc.guide_hymn(self.landing(22000)),
                         (True, "1 of 1 (100%) landings hitting 3+ followed by one within 5 s; 0 elsewhere"))

    def test_one_away_from_any_landing_fails(self):
        self.assertEqual(bpc.guide_hymn(self.landing(22000, 41000))[0], False)
        self.assertIn("; 1 elsewhere", bpc.guide_hymn(self.landing(22000, 41000))[1])


class Hymns(unittest.TestCase):
    def test_each_landing_names_its_dealt_priest_its_checks_and_the_hymn_after_it(self):
        trace = load(bare_pull(
            note(10000, MEND, "bpc.hymncast", "cast"), note(12000, MEND, "bpc.hymncast", "none"),
            blast(20000, BOMB_A, SHIV), blast(20100, BOMB_A, ARCANE), blast(20200, BOMB_A, MEND),
            note(21000, MEND, "bpc.hymn", "1"), note(21000, MEND, "bpc.hymncast", "knocked"),
            note(21600, MEND, "bpc.hymncast", "due"), cast(22000, MEND, bpc.DIVINE_HYMN, 0),
            note(22000, MEND, "bpc.hymncast", "none"), note(25000, MEND, "bpc.hymn", "0"),
            blast(40000, BOMB_B, SHIV), blast(40100, BOMB_B, ARCANE), blast(40200, BOMB_B, VOLLEY),
            blast(60000, BOMB_A, SHIV)))
        self.assertEqual(printed(bpc.show_hymns, trace), (
            "HYMNS\n"
            "  per Kinetic Bomb landing hitting 3 or more: the priest dealt Divine Hymn (bpc.hymn) and its\n"
            "  cover checks (bpc.hymncast), the first Divine Hymn within 5 s and its caster, both after the landing\n"
            "\n"
            "    0:20.000  hit  3  dealt Mend +1.0 s (knocked/due)  hymn Mend +2.0 s\n"
            "    0:40.000  hit  3  dealt none  hymn none\n"
            "  2 landings: dealt 1, a hymn after 1\n"))


def walk(when: int, guid: int, x: float, y: float, by: str, refused: str = "") -> dict:
    return {"t": when, "e": "move", "g": guid, "k": "point", "x": x, "y": y, "z": 361.2,
            "ok": 0 if refused else 1, "by": by, **({"r": refused} if refused else {})}


class Refused(unittest.TestCase):
    def test_refused_walks_split_by_their_turn_off_the_walk_in_flight(self):
        trace = load(bare_pull(
            snap(4000, placed(SHIV, 4650.0, 2760.0), placed(ARCANE, 4650.0, 2750.0)),
            walk(5000, SHIV, 4700.0, 2760.0, "icc bpc stand"),
            walk(5200, ARCANE, 4650.0, 2800.0, "reach melee"),
            walk(6000, SHIV, 4600.0, 2760.0, "icc bpc ball", "wait"),
            walk(6100, SHIV, 4700.0, 2770.0, "icc bpc ball", "wait"),
            walk(6200, SHIV, 4600.0, 2760.0, "icc bpc ball", "blocked"),
            walk(6300, SHIV, 4600.0, 2760.0, "icc bpc stand", "wait"),
            walk(6400, ARCANE, 4650.0, 2700.0, "icc bpc soak", "wait")))
        self.assertEqual(printed(bpc.show_refused, trace), (
            "REFUSED\n"
            "  ball and soak walks the movement gate refused (`wait`: an earlier walk still ran), the same way"
            " as\n  that walk or turned over 45 degrees, by the walk it was on\n"
            "\n"
            "    icc bpc ball  same way 1, turned 1: icc bpc stand 1\n"
            "    icc bpc soak  same way 0, turned 1: reach melee 1\n"))


class GuideNitro(unittest.TestCase):
    def uses(self, *extra: dict) -> Trace:
        return load(bare_pull(
            note(29900, AEGIS, "bpc.nitro", "thrown"), aura(30000, AEGIS, AEGIS, bpc.NITRO_SPEED),
            note(49950, VOLLEY, "bpc.nitro", "bomb"), aura(50000, VOLLEY, VOLLEY, bpc.NITRO_SPEED), *extra))

    def test_each_use_reads_its_note(self):
        self.assertEqual(bpc.guide_nitro(self.uses()), (True, "2 uses: thrown 1, bomb 1"))

    def test_a_use_without_a_note_fails(self):
        trace = self.uses(note(60000, SHIV, "bpc.nitro", "thrown"), aura(70000, SHIV, SHIV, bpc.NITRO_SPEED))
        self.assertEqual(bpc.guide_nitro(trace), (False, "3 uses: thrown 1, bomb 1, other 1"))


def change_line(name: str, trace: Trace) -> str:
    line = next(line for line in printed(bpc.show_changes, trace).splitlines() if line.strip().startswith(name))
    return line.strip()[len(name):].strip()


class Changes(unittest.TestCase):
    def test_every_change_names_what_it_was_and_its_back_out(self):
        for change in bpc.CHANGES:
            self.assertIn("was ", change.marks)
            self.assertIn("back out", change.marks)

    def test_window_totals_every_pull_the_report_lists_by_composition(self):
        with tempfile.TemporaryDirectory() as folder:
            names = ["631_5_blood-prince-council_1789800000.ndjson", "631_6_blood-prince-council_1789800001.ndjson"]
            for name, height in zip(names, (-70.0, 0.0)):
                records = bare_pull(snap(31000, lifted(AEGIS, height)))
                (pathlib.Path(folder) / name).write_text("".join(json.dumps(rec) + "\n" for rec in records),
                                                         encoding="utf-8")
            report = pathlib.Path(folder) / "w1-blood-prince-council.md"
            report.write_text(f"| 1 | icch1 (A) | tr | kill | {names[0]} |\n| 2 | icch2 (B) | tr | kill | {names[1]} |\n"
                              "| 3 | icch3 (C) | tr | kill | 631_7_blood-prince-council_1789800002.ndjson |\n",
                              encoding="utf-8")
            with mock.patch.object(bpc, "ProcessPoolExecutor", InlinePool):
                out = printed(bpc.show_window, ["--window", "--traces", folder, str(report)])
        self.assertIn("w1-blood-prince-council: 2 of 3 pulls read\n  all: 2 pull(s)\n", out)
        self.assertIn("nucleus floor    1 of 2 (50%) pulls with a member or pet under the floor, 1 fell", out)
        self.assertIn("  B: 1 pull(s)\n    nucleus floor    0 of 1 (0%)", out)
        self.assertIn("  --guide fails  ", out)

    def test_bloodlust_reads_its_phase_and_the_dealers_valanars_melee_killed_in_his_first(self):
        def killed(when: int, guid: int, spell: int = 0) -> dict:
            return {"t": when, "e": "death", "g": guid, "killer": VALANAR, "blow": [VALANAR, 60000],
                    "rewind": [[when, VALANAR, spell, 60000]]}

        trace = load(bare_pull(
            note(100, BULWARK, "bpc.phase", "valanar"), note(45000, BULWARK, "bpc.phase", "keleseth"),
            cast(6000, MEND, 2825, MEND), killed(9000, SHIV), killed(10000, BULWARK), killed(50000, ARCANE),
            killed(11000, VOLLEY, 72999)))
        self.assertEqual(change_line("bloodlust", trace), (
            "cast in 1 of 1 (100%) pulls at a median 0:06.000 (valanar 1); dealers killed by Valanar's melee in his"
            " first phase 1  [was 30 of 30 pulls, 15 at 25N at 2:30; aim every pull, 5 to 10 s in; back out on one such dealer]"))
        self.assertIn("cast in 0 of 1 (0%) pulls; dealers killed by Valanar's melee in his first phase 0  [",
                      change_line("bloodlust", load(bare_pull())))

    def test_bomb_shots_weigh_the_members_own_casts_and_how_high_the_bombs_got(self):
        trace = load(sorted(pull() + [
            cast(24100, ARCANE, 133, BOMB_B, 2500), cast(24200, VOLLEY, 3044, BOMB_B),
            dict(cast(24300, VOLLEY, 3044, BOMB_B), tr=1), cast(24400, WOLF, 17253, BOMB_B),
            cast(24500, ARCANE, 133, VALANAR, 2500), blast(30000, BOMB_A, AEGIS)], key=lambda rec: rec.get("t", -1)))
        self.assertIn("1.0 bombs landing a pull; 3 shots cost 6 s of cast time; 1 of 2 (50%) bombs over 25 yd up,"
                      " highest 27.0  [", change_line("bomb shots", trace))
        self.assertIn("0.0 bombs landing a pull; 0 shots cost 0 s of cast time; 0 of 0",
                      change_line("bomb shots", load(bare_pull())))

    def test_holder_buffs_weigh_his_owner_while_he_is_empowered(self):
        trace = load(bare_pull(
            note(100, BULWARK, "bpc.phase", "valanar"), note(40000, BULWARK, "bpc.phase", "keleseth"),
            note(80000, BULWARK, "bpc.phase", "taldaram"), note(50, AEGIS, "bpc.tank", "2"),
            note(60000, AEGIS, "bpc.tank", "0"), note(60000, SHIV, "bpc.tank", "2"), note(50, BULWARK, "bpc.tank", "1"),
            aura(30000, AEGIS, MEND, 53563), aura(50000, AEGIS, MEND, 53563, removed=True),
            aura(65000, SHIV, MEND, 53563), aura(40000, AEGIS, MEND, 53601),
            aura(50000, AEGIS, MEND, 53601, removed=True), aura(40000, BULWARK, MEND, 53601),
            {"t": 60200, "e": "death", "g": AEGIS, "killer": KELESETH, "blow": [KELESETH, 60000],
             "rewind": [[60200, KELESETH, 72811, 60000]]},
            {"t": 70000, "e": "death", "g": BULWARK, "killer": VALANAR, "blow": [VALANAR, 60000],
             "rewind": [[70000, VALANAR, 0, 60000]]}))
        self.assertIn("Beacon 62%, Sacred Shield 25% of his phases on his owner; first owner dead in one in"
                      " 1 of 1 (100%) pulls, other tanks 1  [", change_line("holder buffs", trace))
        self.assertIn("nobody owned Keleseth while he was empowered", change_line("holder buffs", load(bare_pull())))

    def test_keleseth_threat_weighs_the_turns_the_brake_and_the_holders_two_threat_buttons(self):
        records = bare_pull(
            note(100, BULWARK, "bpc.phase", "valanar"), note(40000, BULWARK, "bpc.phase", "keleseth"),
            note(90000, BULWARK, "bpc.phase", "taldaram"), note(50, SHIV, "bpc.tank", "2"),
            note(100, SHIV, "bpc.presence", "due"), note(20100, SHIV, "bpc.presence", "frost"),
            note(3000, VOLLEY, "bpc.misdirect", str(SHIV)), note(10000, VOLLEY, "bpc.misdirect", "0"),
            cast(3500, VOLLEY, 34477, SHIV), cast(5000, VOLLEY, 75, KELESETH), cast(12000, VOLLEY, 75, KELESETH),
            note(81000, ARCANE, "bpc.brake", "1"), note(86000, ARCANE, "bpc.brake", "0"),
            snap(50000, prince(KELESETH, ARCANE), at(SHIV, bpc.VALANAR_SPOT), at(ARCANE, bpc.VALANAR_SPOT)))
        trace = load(records)
        self.assertIn("he turned off his holder in 1 of 1 (100%) kills; 25% of the dealers braked from 0:40;"
                      " Frost Presence 83% of a death knight's hold; opener Misdirection on him 1 of 1 (100%) pulls",
                      change_line("keleseth threat", trace))
        self.assertEqual([when for when, _, _ in bpc.idle_casts(trace)], [12000])


class InlinePool:
    def __init__(self, _jobs: int) -> None:
        pass

    def __enter__(self) -> "InlinePool":
        return self

    def __exit__(self, *_exc) -> None:
        pass

    map = staticmethod(map)


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_raid(self):
        trace = Trace(FULL_V14)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            bpc.show_banner(trace)
            for _, _, section in bpc.SECTIONS:
                section(trace)
        self.assertIn("not an Icecrown Citadel trace", out.getvalue())
        self.assertEqual(out.getvalue().count("not a Blood Prince Council pull"), len(bpc.SECTIONS))


if __name__ == "__main__":
    unittest.main()

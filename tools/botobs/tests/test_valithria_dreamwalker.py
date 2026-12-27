"""Tests for the Valithria Dreamwalker reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic 25H pull pins each section, and the shared v14 fixture shows every section reads empty on
a trace that is not Valithria rather than raising.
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

from bosses import valithria_dreamwalker as vd  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"

CREATURE = 1 << 32
VALITHRIA = CREATURE | 900
PORTAL1 = CREATURE | 901
PORTAL2 = CREATURE | 902
CLOUD1 = CREATURE | 903
CLOUD2 = CREATURE | 904
SKELETON = CREATURE | 905
ZOMBIE = CREATURE | 906
ABOMINATION = CREATURE | 907
SUPPRESSER1 = CREATURE | 908
SUPPRESSER2 = CREATURE | 909
BULWARK = 7401  # tank
MEND = 7402     # healer, takes portals
LUMEN = 7403    # healer, heals the raid until the second wave
SHIV = 7404     # melee
ARCANE = 7405   # ranged
ARKOS = 7406    # human healer
FROST = 7408
PET = CREATURE | 911
PET2 = CREATURE | 912
ZOMBIE2 = CREATURE | 912
ABOMINATION2 = CREATURE | 913
ARCHMAGE = CREATURE | 920

ROSTER = ((BULWARK, "Bulwark", "tank", 2, 0), (MEND, "Mend", "heal", 2, 0), (LUMEN, "Lumen", "heal", 5, 0),
          (SHIV, "Shiv", "melee", 4, 0), (ARCANE, "Arcane", "ranged", 3, 0), (ARKOS, "Arkos", "heal", 5, 1),
          (FROST, "Frost", "ranged", 8, 0))


def note(when: int, guid: int, key: str, value: str) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": value}


def dream(when: int, guid: int, removed: int = 0) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": guid, "sp": 70766, "r": removed, "p": 1}


def unit(guid: int, entry: int, name: str) -> dict:
    return {"t": 1, "e": "unit", "g": guid, "en": entry, "n": name}


def zombie_at(when: int, x: float, hp: float = 100.0) -> dict:
    return {"t": when, "e": "snap", "hz": [], "u": [[ZOMBIE, x, 0.0, 0.0, 0.0, hp, 0.0, ARCANE, 1, 0, 0, 0]]}


def healer_at(when: int, guid: int, hp: float, mana: float) -> dict:
    return {"t": when, "e": "snap", "hz": [], "u": [[guid, 0.0, 0.0, 0.0, 0.0, hp, mana, 0, 0, 0, 0, 0]]}


def cast(when: int, caster: int, spell: int, target: int) -> dict:
    return {"t": when, "e": "cast", "s": caster, "sp": spell, "tgt": target}


def heal(when: int, healer: int, target: int, spell: int, amount: int, over: int) -> dict:
    return {"t": when, "e": "heal", "s": healer, "d": target, "sp": spell, "a": amount, "oh": over}


def pull(boss: str = "valithria-dreamwalker", diff: int = 3) -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1789800000000, "map": 631, "inst": 5, "diff": diff, "boss": boss,
         "bin": 1789799000000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 2, "iccbuffs": 0},
         "roster": [{"g": guid, "n": name, "r": role, "c": klass, "h": human}
                    for guid, name, role, klass, human in ROSTER]},
        {"t": 0, "e": "pull", "boss": boss, "src": "bossstate"},
        unit(VALITHRIA, 36789, "Valithria Dreamwalker"),
        unit(PORTAL1, 38429, "Nightmare Portal (Pre-effect)"),
        unit(PORTAL2, 38429, "Nightmare Portal (Pre-effect)"),
        unit(CLOUD1, 38421, "Nightmare Cloud"),
        unit(CLOUD2, 38421, "Nightmare Cloud"),
        unit(SKELETON, 36791, "Blazing Skeleton"),
        unit(ZOMBIE, 37934, "Blistering Zombie"),
        unit(ABOMINATION, 37886, "Gluttonous Abomination"),
        note(200, MEND, "vd.health", "50"),
        note(250, LUMEN, "vd.health", "50"),
        note(30000, MEND, "vd.health", "65"),
        note(60000, MEND, "vd.health", "80"),
        note(61000, LUMEN, "vd.health", "75"),
        note(90000, MEND, "vd.health", "95"),
        note(100000, MEND, "vd.health", "90"),
        zombie_at(40000, 0.0),
        zombie_at(40250, 2.0),
        zombie_at(40500, 4.0),
        zombie_at(40750, 5.0),
        zombie_at(41000, 5.0),
        zombie_at(41700, 6.0),
        zombie_at(42000, 6.0, hp=0.0),
        {"t": 40600, "e": "cast", "s": SHIV, "sp": 45524, "tgt": ZOMBIE},
        {"t": 41500, "e": "death", "g": ARCANE, "killer": ZOMBIE},
        note(100, MEND, "vd.healer", "2"),
        note(100, LUMEN, "vd.healer", "1"),
        note(90000, LUMEN, "vd.healer", "2"),
        # The first wave: Mend claims and goes in beside Arkos, a human, so it follows him.
        note(46000, MEND, "vd.wave", "pre"),
        note(46010, LUMEN, "vd.wave", "pre"),
        {"t": 46100, "e": "note", "g": MEND, "k": "vd.portalclaim", "txt": str(PORTAL1)},
        note(61000, MEND, "vd.wave", "open"),
        dream(61500, MEND),
        dream(62000, ARKOS),
        note(61600, MEND, "vd.dream", "refresh"),
        note(62100, MEND, "vd.dream", "human"),
        note(78000, MEND, "vd.dream", "descend"),
        note(71000, MEND, "vd.wave", "none"),
        {"t": 72000, "e": "note", "g": MEND, "k": "vd.portalclaim", "txt": "0"},
        dream(81500, MEND, 1),
        dream(82000, ARKOS, 1),
        note(81600, MEND, "vd.dream", "none"),
        # The second wave: Lumen goes in alone and walks the shared clouds.
        note(92000, LUMEN, "vd.wave", "pre"),
        {"t": 92100, "e": "note", "g": LUMEN, "k": "vd.portalclaim", "txt": str(PORTAL2)},
        note(107000, LUMEN, "vd.wave", "open"),
        dream(107500, LUMEN),
        note(107600, LUMEN, "vd.dream", "refresh"),
        note(108500, LUMEN, "vd.dream", "cloud"),
        note(108000, LUMEN, "vd.cloud", f"cloud {CLOUD1}"),
        note(109000, LUMEN, "vd.cloud", f"cloud {CLOUD2}"),
        note(115000, LUMEN, "vd.cloud", "none"),
        note(117000, LUMEN, "vd.wave", "none"),
        {"t": 120000, "e": "death", "g": LUMEN, "killer": VALITHRIA},
        # Adds: Bulwark holds the abomination, Shiv and Arcane walk the tiers.
        note(5000, BULWARK, "vd.tank", str(ABOMINATION)),
        note(5100, BULWARK, "vd.target", "owned"),
        note(60000, BULWARK, "vd.tank", "0"),
        note(60100, BULWARK, "vd.target", "skeleton"),
        note(30000, SHIV, "vd.target", "skeleton"),
        note(40000, SHIV, "vd.target", "abomination"),
        note(30000, ARCANE, "vd.target", "skeleton"),
        note(40000, ARCANE, "vd.target", "zombie"),
        note(50000, ARCANE, "vd.target", "skull"),
        # Zombies: Arcane kites one, Shiv snares it, Mend steps out of a void and a column.
        note(1000, ARCANE, "vd.kite", "none"),
        note(41000, ARCANE, "vd.kite", "ring ccw"),
        note(44000, ARCANE, "vd.kite", "reverse"),
        note(46000, ARCANE, "vd.kite", "none"),
        note(41000, SHIV, "vd.snare", "chains of ice"),
        note(42000, SHIV, "vd.snare", "none"),
        note(1000, MEND, "vd.dodge", "none"),
        note(33000, MEND, "vd.dodge", "column"),
        note(34000, MEND, "vd.dodge", "none"),
        note(1000, MEND, "vd.void", "none"),
        note(1000, MEND, "vd.lowheal", "none"),
        note(35000, MEND, "vd.void", "step"),
        note(36000, MEND, "vd.void", "none"),
        # Shiv kicks a Volley; one lands, and Mend dispels the slow off Arcane's kite.
        note(31000, SHIV, "vd.interrupt", "volley"),
        note(31500, SHIV, "vd.interrupt", "none"),
        note(43000, MEND, "vd.freedom", "dispel"),
        note(43200, MEND, "vd.freedom", "none"),
        # Bulwark's abomination has it low once; Lumen beacons her while it heals the raid.
        note(20000, BULWARK, "vd.defensive", "idle"),
        note(25000, BULWARK, "vd.defensive", "shield wall"),
        note(26000, BULWARK, "vd.defensive", "idle"),
        note(27000, MEND, "vd.humancall", "Shield Wall"),
        note(5000, LUMEN, "vd.beacon", "her"),
        note(90000, LUMEN, "vd.beacon", "none"),
        note(100, BULWARK, "vd.side", "1"),
        note(100, SHIV, "vd.side", "1"),
        note(100, ARCANE, "vd.side", "2"),
        note(1000, BULWARK, "vd.stand", "none"),
        note(20000, BULWARK, "vd.stand", "hold"),
        note(22000, BULWARK, "vd.stand", "none"),
        note(1000, ARCANE, "vd.distract", "none"),
        note(30500, ARCANE, "vd.distract", "zombie"),
        note(31500, ARCANE, "vd.distract", "none"),
        note(1000, ARCANE, "vd.pet", "none"),
        note(1000, FROST, "vd.nova", "none"),
        note(1000, FROST, "vd.burstkick", "none"),
        note(1000, ARCANE, "vd.trap", "none"),
        note(1000, ARCANE, "vd.kiteslow", "none"),
        {"t": 5100, "e": "cast", "s": LUMEN, "sp": 53563, "tgt": VALITHRIA, "tr": 1},
        # The push opens once the second wave is out; Arcane lusts, Mend and Arkos put Guardian Spirit on her.
        note(200000, MEND, "vd.push", "closed"),
        note(210000, MEND, "vd.push", "open"),
        note(212000, ARCANE, "vd.push", "open"),
        note(250000, MEND, "vd.push", "closed"),
        {"t": 211000, "e": "cast", "s": ARCANE, "sp": 32182, "tr": 1},
        {"t": 211500, "e": "cast", "s": MEND, "sp": 47788, "tgt": VALITHRIA, "tr": 1},
        {"t": 222000, "e": "cast", "s": ARKOS, "sp": 47788, "tgt": VALITHRIA, "tr": 1},
        cast(10000, MEND, 48782, VALITHRIA),
        cast(12000, MEND, 48782, VALITHRIA),
        cast(14000, MEND, 48785, SHIV),
        cast(-500, LUMEN, 48068, VALITHRIA),
        cast(10000, LUMEN, 48068, BULWARK),
        cast(11000, LUMEN, 48068, VALITHRIA),
        cast(21000, ARCANE, 29166, LUMEN),
        heal(10500, LUMEN, BULWARK, 48068, 4000, 1000),
        heal(12500, MEND, SHIV, 53652, 9000, 9000),
        heal(14500, MEND, SHIV, 48785, 2000000, 500000),
        healer_at(20000, MEND, 100.0, 100.0),
        healer_at(20000, LUMEN, 90.0, 30.0),
        healer_at(20500, MEND, 100.0, 100.0),
        healer_at(20500, LUMEN, 90.0, 4.0),
        healer_at(21000, LUMEN, 90.0, 3.0),
        healer_at(21500, LUMEN, 90.0, 10.0),
        healer_at(22000, LUMEN, 0.0, 2.0),
        note(280000, MEND, "vd.portalskip", "97"),
        {"t": 130000, "e": "cheat", "g": BULWARK, "k": "lk.hoj", "n": 2, "tgt": SKELETON},
        {"t": 300000, "e": "end", "out": "kill"},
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


class Health(unittest.TestCase):
    def test_curve(self):
        curve = vd.health_curve(load(pull()))
        self.assertEqual((curve["start"], curve["peak"], curve["last"]), ((50, 200), (95, 90000), (90, 100000)))
        self.assertEqual(curve["reached"], [(60, 30000), (70, 60000), (80, 60000), (90, 90000)])

    def test_section(self):
        self.assertEqual(printed(vd.show_health, load(pull())), (
            "HEALTH\n"
            "  start 50% at 0:00.200; peak 95% at 1:30.000; last 90% at 1:40.000\n"
            "  first reached 60% 0:30.000, 70% 1:00.000, 80% 1:00.000, 90% 1:30.000\n"))

    def test_never_written(self):
        records = [rec for rec in pull() if rec.get("k") != "vd.health"]
        self.assertEqual(printed(vd.show_health, load(records)), "HEALTH\n  vd.health never written\n")
        self.assertIsNone(vd.pull_progress(load(records)))

    def test_progress_is_her_peak(self):
        self.assertEqual(vd.pull_progress(load(pull())), (5.0, "peak 95%"))


class Chase(unittest.TestCase):
    def test_rows_time_speed_between_close_samples(self):
        rows = vd.chases(load(pull()))
        self.assertEqual([(row["first"], row["last"], row["moving"], row["fast"], row["snares"], row["kills"])
                          for row in rows], [(40000, 41700, 750, 500, 1, [ARCANE])])

    def test_section(self):
        self.assertEqual(printed(vd.show_chase, load(pull())), (
            "CHASE\n"
            "  1 zombie(s): 67% of their moving time at 7 yd/s or more, 1 snare(s), 1 kill(s)\n"
            "\n"
            "        first       last  moving  fast  snares  killed\n"
            "     0:40.000   0:41.700    0.8s   67%       1  Arcane\n"))


class Waves(unittest.TestCase):
    def test_rows_join_claims_and_dream_state(self):
        rows = vd.waves(load(pull()))
        self.assertEqual([(row["pre"], row["open"], row["stop"], row["claims"], row["dreamers"]) for row in rows], [
            (46000, 61000, 71000, [MEND], [MEND, ARKOS]),
            (92000, 107000, 117000, [LUMEN], [LUMEN]),
        ])

    def test_section(self):
        self.assertEqual(printed(vd.show_waves, load(pull())), (
            "WAVES\n"
            "  2 wave(s); pre and open from the first healer to note each\n"
            "\n"
            "          pre       open        end  claimed / went in\n"
            "     0:46.000   1:01.000   1:11.000  Mend / Mend, Arkos\n"
            "     1:32.000   1:47.000   1:57.000  Lumen / Lumen\n"))

    def test_a_wave_first_noted_open(self):
        records = [rec for rec in pull() if not (rec.get("k") == "vd.wave" and rec.get("txt") == "pre")]
        rows = vd.waves(load(records))
        self.assertEqual([(row["pre"], row["open"]) for row in rows], [(None, 61000), (None, 107000)])


class Dream(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(vd.show_dream, load(pull())), (
            "DREAM\n"
            "  3 Dream State window(s)\n"
            "\n"
            "     1:01.500   0:20.000  Mend\n"
            "     1:02.000   0:20.000  Arkos human\n"
            "     1:47.500   3:12.500  Lumen  died\n"
            "\n"
            "  vd.dream per bot: spans of each flight rule\n"
            "    Lumen           refresh 1, cloud 1\n"
            "    Mend            refresh 1, human 1, descend 1, none 1\n"
            "\n"
            "  vd.cloud: cloud 2, none 1\n"))


def vigor_pull() -> list[dict]:
    """Mend carries 2 stacks in, gains 3 inside its dream and one in the landing slack; the gain at 1:30
    is outside any dream."""
    records = pull()
    return records[:-1] + [
        vigor(30000, MEND, 2),
        vigor(63000, MEND, 3),
        vigor(65000, MEND, 4),
        vigor(67500, MEND, 5),
        vigor(82500, MEND, 6),
        vigor(90000, MEND, 7),
        records[-1],
    ]


class Vigor(unittest.TestCase):
    def test_gains_inside_each_window_and_time_per_rule(self):
        rows = vd.dream_gains(load(vigor_pull()))
        mend = next(row for row in rows if row["bot"] == MEND)
        self.assertEqual((mend["entry"], mend["exit"], mend["gains"]), (2, 6, [1500, 3500, 6000, 21000]))
        self.assertEqual(dict(mend["rules"]), {"refresh": 500, "human": 15900, "descend": 3500})

    def test_section(self):
        self.assertEqual(printed(vd.show_vigor, load(vigor_pull())), (
            "VIGOR\n"
            "  3 Dream State window(s); clouds reaching a dreamer per window: median 4, 4 in all\n"
            "\n"
            "      entered  bot              in  out  got    1st    gap  seconds per flight rule\n"
            "     1:01.500  Mend              2    6    4    1.5    2.5  refresh 0.5, human 15.9, descend 3.5\n"
            "     1:02.000  Arkos             0    0    0      -      -  -\n"
            "     1:47.500  Lumen             0    0    0      -      -  refresh 0.9, cloud 191.5  died\n"))

    def test_a_full_dream_counts_toward_the_guide(self):
        self.assertEqual(vd.clouds_per_dream(load(vigor_pull())),
                         {"windows": 1, "median": 4, "capped": 0, "capped_median": None})

    def test_a_heroic_dream_entered_at_the_cap_scores_apart(self):
        records = [dict(rec, st=rec["st"] + 28) if rec.get("sp") == 70873 and rec.get("d") == MEND else rec
                   for rec in vigor_pull()]
        self.assertEqual(vd.clouds_per_dream(load(records)),
                         {"windows": 0, "median": None, "capped": 1, "capped_median": 4})
        lines = {tactic: (outcome, measured) for tactic, outcome, measured, _ in vd.guide_lines(load(records))}
        self.assertEqual(lines["stack cap"], ("FAIL", "median 4 cloud(s) over 1 full bot dream(s) entered at 30+"))
        normal = [dict(rec, diff=1) if rec.get("e") == "hdr" else rec for rec in records]
        self.assertEqual(vd.clouds_per_dream(load(normal)),
                         {"windows": 1, "median": 4, "capped": 0, "capped_median": None})

    def test_a_heroic_dream_reaching_the_cap_stops_counting_toward_its_clouds(self):
        records = [dict(rec, st=rec["st"] + 26) if rec.get("sp") == 70873 and rec.get("d") == MEND else rec
                   for rec in vigor_pull()]
        self.assertEqual(vd.clouds_per_dream(load(records)),
                         {"windows": 0, "median": None, "capped": 0, "capped_median": None})
        normal = [dict(rec, diff=1) if rec.get("e") == "hdr" else rec for rec in records]
        self.assertEqual(vd.clouds_per_dream(load(normal))["windows"], 1)

    def test_capped_flight_rules_count_per_window(self):
        records = [note(rec["t"], MEND, "vd.dream", "clear") if rec.get("k") == "vd.dream" and rec.get("txt") == "human"
                   else rec for rec in vigor_pull()]
        records[-1:-1] = [note(70000, MEND, "vd.dream", "approach"), note(73000, MEND, "vd.dream", "carry"),
                          note(75000, MEND, "vd.dream", "clear")]
        mend = next(row for row in vd.dream_gains(load(records)) if row["bot"] == MEND)
        self.assertEqual(dict(mend["rules"]),
                         {"refresh": 500, "clear": 10900, "approach": 3000, "carry": 2000, "descend": 3500})


def lapse_pull() -> list[dict]:
    """Mend heals Lumen 3 s in its dream, 1 s of it with instants while flying, and loses its 7 stacks 43.5 s
    after landing; it loses a fresh stack again 2 s into its next dream."""
    records = vigor_pull()
    return records[:-1] + [
        note(70000, MEND, "vd.lowheal", f"dream {LUMEN}"),
        note(72000, MEND, "vd.lowheal", "hold"),
        note(73000, MEND, "vd.lowheal", "none"),
        note(75000, MEND, "vd.lowheal", f"fly {LUMEN}"),
        note(76000, MEND, "vd.lowheal", "none"),
        vigor(125000, MEND, 7, removed=1),
        vigor(140000, MEND, 1),
        dream(150000, MEND),
        vigor(152000, MEND, 1, removed=1),
        records[-1],
    ]


class Lapses(unittest.TestCase):
    def test_rows_read_the_dream_before(self):
        self.assertEqual(vd.stack_lapses(load(lapse_pull())), [
            {"when": 125000, "bot": MEND, "stacks": 7, "inside": False, "since": 43500, "gain": 21000,
             "heal": 3000, "fly": 1000},
            {"when": 152000, "bot": MEND, "stacks": 1, "inside": True, "since": 2000, "gain": 21000,
             "heal": 3000, "fly": 1000}])

    def test_section(self):
        self.assertEqual(printed(vd.show_lapses, load(lapse_pull())), (
            "LAPSES\n"
            "  2 stack lapse(s) the guide counts: stacks lost, in or out of Dream State, and the dream before: its "
            "last cloud after entry, its seconds on dreamer heals that stop the flight and on instants while "
            "flying\n"
            "\n"
            "         when  bot             stacks  dream       last cloud  heals    fly\n"
            "     2:05.000  Mend                 7  out 43.5s        21.0s   3.0s   1.0s\n"
            "     2:32.000  Mend                 1  in 2.0s          21.0s   3.0s   1.0s\n"))

    def test_none(self):
        self.assertEqual(printed(vd.show_lapses, load(pull())), "LAPSES\n  no stack lapse\n")

    def test_a_dire_heal_counts_as_a_heal(self):
        records = [dict(rec, txt=f"dire {LUMEN}") if rec.get("txt") == f"dream {LUMEN}" else rec
                   for rec in lapse_pull()]
        self.assertEqual([(row["heal"], row["fly"]) for row in vd.stack_lapses(load(records))],
                         [(3000, 1000), (3000, 1000)])


def nitro_pull() -> list[dict]:
    """Shiv spends its boots with its zombie 30 yd off; Arcane spends them on a kite leg 7 yd ahead of a
    zombie running 8 yd/s, which still kills it."""
    kept = [rec for rec in pull() if rec.get("e") != "snap"]
    return kept[:-1] + [
        snap(20000, row(ZOMBIE, 0, 0, target=SHIV), row(SHIV, 0, 30)),
        cast(20000, SHIV, 55004, SHIV),
        snap(41000, row(ZOMBIE, 0, 0, target=ARCANE), row(ARCANE, 0, 6)),
        snap(41250, row(ZOMBIE, 0, 2, target=ARCANE), row(ARCANE, 0, 9)),
        cast(41200, ARCANE, 55004, ARCANE),
        kept[-1],
    ]


class Nitro(unittest.TestCase):
    def test_uses_read_the_kite_and_the_chasing_zombie(self):
        rows = vd.nitro_uses(load(nitro_pull()))
        self.assertEqual([(row["bot"], row["kite"], row["yards"], row["speed"], row["died"]) for row in rows],
                         [(SHIV, "none", 30.0, 0.0, False), (ARCANE, "ring ccw", 7.0, 8.0, True)])

    def test_a_zombie_kill_with_boots_spent(self):
        kills = vd.zombie_kill_boots(load(nitro_pull()))
        self.assertEqual([(kill["bot"], kill["last"], kill["spent"]) for kill in kills], [(ARCANE, 41200, True)])

    def test_close_share_for_the_guide(self):
        self.assertEqual(vd.nitro_close(load(nitro_pull())), {"uses": 2, "close": 0.5})

    def test_section(self):
        self.assertEqual(printed(vd.show_nitro, load(nitro_pull())), (
            "NITRO\n"
            "  2 Nitro Boosts use(s) by 2 bot(s); on a kite 1, with its zombie within 14 yd 1; "
            "zombie melee killed 1 of them within 20 s\n"
            "\n"
            "         when  bot             role    kite       yards  yd/s  died\n"
            "     0:20.000  Shiv            melee   none        30.0   0.0  -\n"
            "     0:41.200  Arcane          ranged  ring ccw     7.0   8.0  yes\n"
            "\n"
            "  zombie melee killed 1 bot(s); boots spent in the 3 min before: 1, of them by a boot wearer 1\n"))


class Heal(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(vd.show_heal, load(pull())), (
            "HEAL\n"
            "  vd.healer per bot healer, each change\n"
            "\n"
            "    Lumen           raid@0:00.100, portal@1:30.000\n"
            "    Mend            portal@0:00.100\n"))


class Mana(unittest.TestCase):
    def test_rows(self):
        rows = vd.mana_rows(load(pull()))
        self.assertEqual([(row["guid"], row["duty"], row["casts"], row["her"], row["dry"], row["alive"], row["under"],
                           row["innervated"]) for row in rows], [
            (ARKOS, "-", 0, 0, None, 0, 0, []),
            (LUMEN, "portal", 2, 1, 20500, 2000, 1000, [(21000, ARCANE)]),
            (MEND, "portal", 3, 2, None, 500, 0, []),
        ])

    def test_duty_counts_the_carried_over_split_from_the_pull(self):
        records = [rec for rec in pull() if not (rec.get("k") == "vd.healer" and rec.get("g") == LUMEN)]
        records[-1:-1] = [note(200000, LUMEN, "vd.healer", "1"), note(200000, LUMEN, "vd.healer", "2")]
        self.assertEqual(vd.healer_duties(load(records))[LUMEN], "raid")

    def test_overheal_leaves_beacon_out(self):
        self.assertEqual(vd.overheal_by_duty(load(pull())), {"portal": [2004000, 501000]})

    def test_section(self):
        self.assertEqual(printed(vd.show_mana, load(pull())), (
            "MANA\n"
            "  per healer: duty, own targeted casts and the share on her, first under 5% mana alive, share of its "
            "alive time under it\n"
            "\n"
            "    healer          duty      casts   her     dry at   dry  innervated\n"
            "    Arkos           -             0     -          -     -  -\n"
            "    Lumen           portal        2   50%   0:20.500   50%  Arcane 0:21.000\n"
            "    Mend            portal        3   67%          -    0%  -\n"
            "\n"
            "  Innervate\n"
            "     0:21.000  Arcane          on Lumen (heal, 3% mana)\n"
            "\n"
            "  healing on raid members, Beacon of Light transfers aside: portal 2.0M at 25% overheal\n"))


class Adds(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(vd.show_adds, load(pull())), (
            "ADDS\n"
            "  vd.target per bot: spans of each pick\n"
            "\n"
            "    Arcane          skull 1, skeleton 1, zombie 1\n"
            "    Bulwark         owned 1, skeleton 1\n"
            "    Shiv            skeleton 1, abomination 1\n"
            "\n"
            "  damage dealers' live time per pick\n"
            "    melee   skeleton 4%, abomination 96%\n"
            "    ranged  skeleton 87%, zombie 13%\n"
            "\n"
            "  vd.tank per bot tank: the abominations it held, from when\n"
            "    Bulwark         Gluttonous Abomination 0:05.000, released 1:00.000\n"))


def mauled(when: int, victim: int) -> dict:
    return {"t": when, "e": "death", "g": victim, "killer": ABOMINATION, "rewind": [[when - 100, ABOMINATION, 0, 40000]],
            "blow": [ABOMINATION, 40000]}


def abomination_pull() -> list[dict]:
    return pull() + [
        note(20000, BULWARK, "vd.kite", "ring cw"),
        note(28000, BULWARK, "vd.kite", "none"),
        mauled(25000, SHIV),
        mauled(50000, BULWARK),
        mauled(65000, MEND),
    ]


class Abominations(unittest.TestCase):
    def test_deaths_name_the_holder_and_its_kite(self):
        found = vd.abomination_deaths(load(abomination_pull()))
        self.assertEqual([(row["when"], row["victim"], row["holder"], row["kite"]) for row in found["rows"]], [
            (25000, SHIV, BULWARK, "ring cw"),
            (50000, BULWARK, BULWARK, None),
            (65000, MEND, None, None),
        ])
        self.assertEqual(found["kited_ms"], 8000)

    def test_section(self):
        self.assertEqual(printed(vd.show_abominations, load(abomination_pull())), (
            "ABOMINATIONS\n"
            "  3 death(s) to abomination melee: 1 its own tank, 1 held by another tank (1 while that tank kited a "
            "zombie), 1 held by none; tanks kited 0:08.000 while holding one\n"
            "\n"
            "         when  victim          role    held by         tank kiting\n"
            "     0:25.000  Shiv            melee   Bulwark         ring cw\n"
            "     0:50.000  Bulwark         tank    Bulwark         -\n"
            "     1:05.000  Mend            heal    -               -\n"))

    def test_none(self):
        self.assertEqual(printed(vd.show_abominations, load(pull())), (
            "ABOMINATIONS\n"
            "  0 death(s) to abomination melee: 0 its own tank, 0 held by another tank (0 while that tank kited a "
            "zombie), 0 held by none; tanks kited 0:00.000 while holding one\n"))


def stand(when: int, guid: int, x: float, hp: float, mana: float) -> dict:
    return {"t": when, "e": "snap", "hz": [], "u": [[guid, x, 2483.89, 0.0, 0.0, hp, mana, 0, 0, 0, 0, 0]]}


def tank_pull() -> list[dict]:
    return pull() + [
        stand(45000, BULWARK, 4253.65, 60.0, 0.0),
        stand(45000, LUMEN, 4213.65, 100.0, 40.0),
        stand(50000, BULWARK, 4253.65, 5.0, 0.0),
        stand(50000, LUMEN, 4223.65, 100.0, 12.0),
        heal(30000, LUMEN, BULWARK, 48068, 9000, 0),
        heal(40000, LUMEN, BULWARK, 48068, 5000, 1000),
        heal(44000, MEND, BULWARK, 48782, 3000, 0),
        heal(46000, BULWARK, BULWARK, 48782, 2000, 0),
        mauled(50000, BULWARK),
    ]


class Tanks(unittest.TestCase):
    def test_rows_measure_the_raid_healer_and_split_healing_by_duty(self):
        rows = vd.tank_deaths(load(tank_pull()))
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual((row["when"], row["tank"], row["healer"], row["mana"]), (50000, BULWARK, LUMEN, 12.0))
        self.assertAlmostEqual(row["her"], 50.0, places=3)
        self.assertAlmostEqual(row["apart"], 30.0, places=3)
        self.assertAlmostEqual(row["before"], 40.0, places=3)
        self.assertEqual(dict(row["healed"]), {"raid": 4000, "portal": 3000, "other": 2000})

    def test_section(self):
        self.assertEqual(printed(vd.show_tanks, load(tank_pull())), (
            "TANKS\n"
            "  each tank's death: yards from her, the raid healer then and yards between them (5 s before), its "
            "mana, and the healing the tank took in its last 15 s by duty\n"
            "\n"
            "         when  tank            her  raid healer         apart  mana    raid  portal   other\n"
            "     0:50.000  Bulwark          50  Lumen             30 (40)   12%    4.0k    3.0k    2.0k\n"))

    def test_a_revived_raid_healer_counts_again(self):
        revived = pull() + [
            {"t": 30000, "e": "death", "g": LUMEN, "killer": ABOMINATION},
            note(32000, LUMEN, "vd.healer", "0"),
            note(40000, LUMEN, "vd.healer", "1"),
            mauled(50000, BULWARK),
        ]
        self.assertEqual(vd.tank_deaths(load(revived))[0]["healer"], LUMEN)

    def test_a_dead_raid_healer_not_yet_released_is_none(self):
        unreleased = pull() + [{"t": 48000, "e": "death", "g": LUMEN, "killer": ABOMINATION}, mauled(50000, BULWARK)]
        self.assertIsNone(vd.tank_deaths(load(unreleased))[0]["healer"])

    def test_no_raid_healer_reads_none(self):
        self.assertEqual(printed(vd.show_tanks, load(pull() + [mauled(95000, BULWARK)])).splitlines()[-1],
                         "     1:35.000  Bulwark           -  none                    -     -       0       0       0")

    def test_none(self):
        self.assertEqual(printed(vd.show_tanks, load(pull())), "TANKS\n  no tank died\n")


def sprayed(when: int, victim: int, removed: int = 0) -> dict:
    return {"t": when, "e": "aura", "s": ABOMINATION, "d": victim, "sp": 71283, "r": removed, "p": 0}


def spray_pull() -> list[dict]:
    return pull() + [
        sprayed(5000, MEND),
        {"t": 30000, "e": "snap", "hz": [], "u": [
            [ABOMINATION, 0.0, 0.0, 0.0, 0.0, 80.0, 0.0, BULWARK, 0, 0, 0, 0],
            [BULWARK, 3.0, 0.0, 0.0, 3.1, 70.0, 0.0, ABOMINATION, 0, 0, 0, 0],
            [SHIV, 1.0, 0.0, 0.0, 3.1, 90.0, 0.0, ABOMINATION, 0, 0, 0, 0],
            [ARCANE, 6.0, 1.0, 0.0, 3.1, 90.0, 50.0, SKELETON, 0, 0, 0, 0]]},
        sprayed(30100, BULWARK),
        sprayed(30100, SHIV),
        sprayed(30100, ARCANE),
        sprayed(30200, BULWARK, 1),
        {"t": 35000, "e": "death", "g": SHIV, "killer": ABOMINATION, "rewind": [[34900, ABOMINATION, 71283, 3000]],
         "blow": [ABOMINATION, 3000]},
        note(30500, SHIV, "vd.dodge", "spray"),
        note(31500, SHIV, "vd.dodge", "none"),
        note(32000, ARCANE, "vd.dodge", "spray"),
    ]


class Spray(unittest.TestCase):
    def test_hits_split_aimed_bystanders_and_core(self):
        found = vd.spray_hits(load(spray_pull()))
        self.assertEqual([(hit["when"], hit["victim"], hit["aimed"], hit["core"]) for hit in found["hits"]], [
            (5000, MEND, None, None),
            (30100, BULWARK, True, False),
            (30100, SHIV, False, True),
            (30100, ARCANE, False, False),
        ])
        self.assertEqual(dict(found["deaths"]), {"melee": 1})

    def test_section(self):
        self.assertEqual(printed(vd.show_spray, load(spray_pull())), (
            "SPRAY\n"
            "  4 Gut Spray hit(s) on players: 1 on the abomination's target, 2 on bystanders (1 within 2.5 yd of "
            "it), 1 unsampled\n"
            "  bystanders by role: melee 1, ranged 1\n"
            "  deaths to Gut Spray by role: melee 1\n"
            "  spray dodges: 2 by 2 bot(s)\n"))

    def test_none(self):
        self.assertEqual(printed(vd.show_spray, load(pull())), (
            "SPRAY\n"
            "  0 Gut Spray hit(s) on players: 0 on the abomination's target, 0 on bystanders (0 within 2.5 yd of "
            "it), 0 unsampled\n"
            "  bystanders by role: -\n"
            "  deaths to Gut Spray by role: -\n"
            "  spray dodges: 0 by 0 bot(s)\n"))


def suppressers_at(when: int, *rows: tuple[int, float, int]) -> dict:
    return {"t": when, "e": "snap", "hz": [],
            "u": [[guid, 0.0, 0.0, 0.0, 0.0, hp, 0.0, VALITHRIA, 0, 0, casting, 0] for guid, hp, casting in rows]}


def suppresser_pull() -> list[dict]:
    return [rec for rec in pull() if rec.get("e") != "snap"] + [
        unit(SUPPRESSER1, 37863, "Suppresser"),
        unit(SUPPRESSER2, 37863, "Suppresser"),
        suppressers_at(10000, (SUPPRESSER1, 100.0, 0)),
        suppressers_at(20000, (SUPPRESSER1, 90.0, 70588)),
        suppressers_at(70000, (SUPPRESSER1, 40.0, 70588), (SUPPRESSER2, 100.0, 0)),
        suppressers_at(80000, (SUPPRESSER1, 0.0, 0), (SUPPRESSER2, 100.0, 70588)),
    ]


class Suppressers(unittest.TestCase):
    def test_minutes_average_their_snapshots(self):
        rows = vd.suppressers(load(suppresser_pull()))
        self.assertEqual(rows["minutes"], [(0, 1.0, 0.5), (1, 1.5, 1.0)])
        self.assertEqual(rows["lives"], [(10000, 70000), (70000, 80000)])

    def test_a_damage_dealer_of_its_half_meets_it(self):
        kept = [rec for rec in pull() if rec.get("e") != "snap"]
        records = kept[:-1] + [
            unit(SUPPRESSER1, 37863, "Suppresser"),
            snap(10000, row(SUPPRESSER1, 0, 80)),
            snap(12000, row(SUPPRESSER1, 0, 70), row(ARCANE, 0, 50, target=SUPPRESSER1)),
            snap(13000, row(SUPPRESSER1, 0, 62), row(SHIV, 0, 60, target=SUPPRESSER1)),
            snap(18000, row(SUPPRESSER1, 0, 21, hp=40.0, casting=70588), row(SHIV, 0, 20, target=SUPPRESSER1)),
            kept[-1],
        ]
        self.assertEqual(vd.suppresser_meets(load(records)), [
            {"first": 10000, "side": vd.WEST, "met": 13000, "yards": 62.0, "channel": 18000, "hp": 40.0}])
        west = [dict(rec, txt="1") if rec.get("k") == "vd.side" and rec.get("g") == ARCANE else rec
                for rec in records]
        self.assertEqual(vd.suppresser_meets(load(west))[0]["met"], 12000)

    def test_a_refused_pick_reads_apart_from_a_clean_one(self):
        kept = [rec for rec in pull() if rec.get("e") != "snap"]
        records = kept[:-1] + [
            unit(SUPPRESSER1, 37863, "Suppresser"),
            note(11000, ARCANE, "vd.target", "suppresser"),
            {"t": 11200, "e": "act", "g": ARCANE, "a": "icc valithria target", "vd": "FAILED"},
            {"t": 11300, "e": "move", "g": ARCANE, "k": "point", "x": 1.0, "y": 2.0, "z": 3.0,
             "by": "icc valithria target", "ok": 1},
            snap(12000, row(SUPPRESSER1, 0, 70), row(ARCANE, 0, 50, target=SUPPRESSER1)),
            note(12500, SHIV, "vd.target", "suppresser"),
            {"t": 12600, "e": "act", "g": SHIV, "a": "icc valithria target", "vd": "OK"},
            snap(13000, row(SUPPRESSER1, 0, 62), row(SHIV, 0, 60, target=SUPPRESSER1)),
            kept[-1],
        ]
        self.assertEqual(vd.suppresser_switches(load(records)), {
            "roles": {"ranged": {"picks": 1, "refused": 1, "refused_ms": 1000, "clean": 0, "clean_ms": None},
                      "melee": {"picks": 1, "refused": 0, "refused_ms": None, "clean": 1, "clean_ms": 500}},
            "walks": 1})

    def test_a_half_waves_own_dealers_stand_then_cast(self):
        kept = [rec for rec in pull() if rec.get("e") != "snap"]
        dealers = (row(FROST, 0, 32), row(SHIV, 0, 10), row(ARCANE, 0, 40))
        records = [dict(rec, txt="1") if rec.get("k") == "vd.side" and rec.get("g") == ARCANE else rec
                   for rec in kept[:-1]] + [
            unit(SUPPRESSER1, 37863, "Suppresser"),
            unit(SUPPRESSER2, 37863, "Suppresser"),
            note(100, FROST, "vd.side", "1"),
            snap(10000, row(SUPPRESSER1, 0, 80), *dealers),
            snap(11000, row(SUPPRESSER1, 0, 74), row(SUPPRESSER2, 0, 78), *dealers),
            snap(12000, row(SUPPRESSER1, 0, 68), row(SUPPRESSER2, 0, 72), *dealers),
            cast(12500, ARCANE, 49001, SUPPRESSER1),
            cast(12600, FROST, 42842, SUPPRESSER2),
            cast(13000, SHIV, 48638, SUPPRESSER1),
            snap(13000, row(SUPPRESSER1, 0, 62), row(SUPPRESSER2, 0, 66), *dealers),
            kept[-1],
        ]
        reach = {role: {key: round(value, 3) for key, value in row.items()}
                 for role, row in vd.wave_reach(load(records)).items()}
        self.assertEqual(reach, {"ranged": {"waves": 1, "stand": 32.0, "cast_on": 1, "cast": 2.6, "yards": 72.0},
                                 "melee": {"waves": 1, "stand": 10.0, "cast_on": 1, "cast": 3.0, "yards": 62.0}})

    def test_section(self):
        self.assertEqual(printed(vd.show_suppressers, load(suppresser_pull())), (
            "SUPPRESSERS\n"
            "  2 suppresser(s), 2 gone before the end, a median 1:00.000 from first sample to last; per minute, "
            "the mean alive and channelling Suppression on her\n"
            "  met by a damage dealer of their half: 0 of 2; 2 channelled on her, at a median 100% health\n"
            "  per half-wave, its half's bot damage dealers (ranged without hunters) at its first sample, yards "
            "from her, then their first cast on it, its yards from her: ranged 0 wave(s); melee 0 wave(s)\n"
            "  bot picks of a suppresser taken, refused by the target action first (seconds to the switch) or "
            "clean: ranged 0, refused 0, clean 0; melee 0, refused 0, clean 0; 0 sight walk(s)\n"
            "\n"
            "    minute  alive  channelling\n"
            "         0    1.0          0.5\n"
            "         1    1.5          1.0\n"))

    def test_none_sampled(self):
        self.assertEqual(printed(vd.show_suppressers, load(pull())), "SUPPRESSERS\n  no Suppresser sampled\n")


WORM = CREATURE | 910


def worm_at(when: int, hp: float, aimed: int, skeleton: bool = False) -> dict:
    rows = [[WORM, 0.0, 0.0, 0.0, 0.0, hp, 0.0, SHIV, 1, 0, 0, 0],
            [ARCANE, 0.0, 0.0, 0.0, 0.0, 100.0, 50.0, aimed, 0, 0, 0, 0]]
    if skeleton:
        rows.append([SKELETON, *vd.HER_AT, 0.0, 0.0, 100.0, 0.0, MEND, 1, 0, 0, 0])
    return {"t": when, "e": "snap", "hz": [], "u": rows}


def worm_kill(when: int, victim: int) -> dict:
    return {"t": when, "e": "death", "g": victim, "killer": WORM, "rewind": [[when - 100, WORM, 0, 5000]],
            "blow": [WORM, 5000]}


def lives_pull() -> list[dict]:
    return pull() + [
        unit(WORM, 37907, "Rot Worm"),
        worm_at(10000, 100.0, SKELETON),
        worm_at(20000, 100.0, WORM, skeleton=True),
        worm_at(30000, 50.0, WORM),
        worm_at(40000, 0.0, WORM),
        worm_kill(20200, SHIV),
        worm_kill(35000, MEND),
    ]


class Lives(unittest.TestCase):
    def test_rows_age_the_killer_share_its_targeted_samples_and_note_an_add_ahead(self):
        rows = vd.add_lives(load(lives_pull()))
        self.assertEqual([(row["kind"], row["seen"], row["lives"], row["kills"]) for row in rows], [
            ("skeleton", 1, [0], []),
            ("worm", 1, [20000], [(10200, 0.5, True), (25000, 2 / 3, False)]),
            ("zombie", 1, [1700], []),
        ])

    def test_section(self):
        self.assertEqual(printed(vd.show_lives, load(lives_pull())), (
            "LIVES\n"
            "  per add kind: seen, gone before the end and their median life (first sample to last); players its "
            "melee killed, the killers' median age then, the median share of their samples a bot targeted them, "
            "and the kills with an add of a kind ahead in the kill order within 50 yd of her\n"
            "\n"
            "    kind          seen  gone    life  kills     age  targeted  ahead\n"
            "    skeleton         1     1    0.0s      0       -         -      0\n"
            "    worm             1     1   20.0s      2   25.0s       67%      1\n"
            "    zombie           1     1    1.7s      0       -         -      0\n"))

    def test_none_sampled(self):
        records = [rec for rec in pull() if rec.get("e") != "snap"]
        self.assertEqual(printed(vd.show_lives, load(records)), "LIVES\n  no add sampled\n")


class Zombies(unittest.TestCase):
    def test_rows_drop_none(self):
        rows = vd.zombie_rows(load(pull()))
        self.assertEqual([(row["guid"], *(dict(row[key]) for key in vd.ZOMBIE_KEYS)) for row in rows], [
            (ARCANE, {"ring ccw": 1, "reverse": 1}, {}, {}, {}, {}, {}),
            (MEND, {}, {}, {}, {"dispel": 1}, {"column": 1}, {"step": 1}),
            (SHIV, {}, {"chains of ice": 1}, {"volley": 1}, {}, {}, {}),
        ])

    def test_section(self):
        self.assertEqual(printed(vd.show_zombies, load(pull())), (
            "ZOMBIES\n"
            "  per bot: spans of each kite leg rule, snare spell, kick, freedom, dodge and void step\n"
            "\n"
            "    Arcane          kite reverse 1, ring ccw 1; snare -; kick -; free -; dodge -; void -\n"
            "    Mend            kite -; snare -; kick -; free dispel 1; dodge column 1; void step 1\n"
            "    Shiv            kite -; snare chains of ice 1; kick volley 1; free -; dodge -; void -\n"))


class Push(unittest.TestCase):
    def test_windows_merge_across_bots(self):
        self.assertEqual(vd.push_windows(load(pull())), [(210000, 250000)])

    def test_casts_skip_humans(self):
        self.assertEqual([(when, caster, spell) for when, caster, spell, _ in vd.push_casts(load(pull()))],
                         [(5100, LUMEN, "Beacon of Light"), (211000, ARCANE, "Heroism"),
                          (211500, MEND, "Guardian Spirit")])

    def test_section(self):
        self.assertEqual(printed(vd.show_push, load(pull())), (
            "PUSH\n"
            "  vd.push open: 3:30.000 for 0:40.000\n"
            "\n"
            "  casts\n"
            "     0:05.100  Lumen           Beacon of Light on Valithria Dreamwalker\n"
            "     3:31.000  Arcane          Heroism\n"
            "     3:31.500  Mend            Guardian Spirit on Valithria Dreamwalker\n"
            "\n"
            "  vd.beacon per paladin healer: spans of each rule\n"
            "    Lumen           her 1, none 1\n"))


class Defensives(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(vd.show_defensives, load(pull())), (
            "DEFENSIVES\n"
            "    Bulwark         shield wall 0:25.000\n"
            "  calls to a human tank  Shield Wall 0:27.000\n"))


class Cheats(unittest.TestCase):
    def test_no_own_keys(self):
        self.assertEqual(printed(vd.show_cheats, load(pull())), (
            "CHEATS\n"
            "  no cheat of this encounter fired\n"
            "  2 use(s) under other encounters' keys: icecrown_citadel.py --cheats\n"))


TOWER = 7407
WORM = CREATURE | 916


def row(guid: int, dx: float, dy: float, hp: float = 100.0, target: int = 0, casting: int = 0) -> list:
    return [guid, vd.HER_AT[0] + dx, vd.HER_AT[1] + dy, 0.0, 0.0, hp, 50.0, target, 0, 0, casting, 0]


def snap(when: int, *rows: list) -> dict:
    return {"t": when, "e": "snap", "hz": [], "u": list(rows)}


def vigor(when: int, guid: int, stacks: int, removed: int = 0) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": VALITHRIA, "sp": 70873, "r": removed, "st": stacks, "p": 0}


def guide_pull() -> list[dict]:
    """Shiv (west melee) and Arcane (east hunter) split their picks; Bulwark (west) holds the west
    abomination at its stand, Tower holds the east; Lumen (disc, raid duty) stands under her."""
    kept = [rec for rec in pull() if rec.get("e") != "snap" and
            not (rec.get("k") == "vd.healer" and rec.get("g") == LUMEN and rec.get("txt") == "2")]
    return kept[:-1] + [
        {"t": 1, "e": "unit", "g": TOWER, "n": "Tower", "r": "tank"},
        unit(SUPPRESSER1, 37863, "Suppresser"),
        unit(SUPPRESSER2, 37863, "Suppresser"),
        note(100, TOWER, "vd.side", "2"),
        note(100, FROST, "vd.side", "1"),
        snap(5000, row(SKELETON, 0, 10)),
        snap(10000, row(SKELETON, 0, 10), row(SUPPRESSER1, 0, -10, casting=70588),
             row(SHIV, 0, 8, target=SKELETON), row(ARCANE, 0, -20, target=SUPPRESSER1)),
        snap(11000, row(SKELETON, 0, 10, hp=0.0), row(SUPPRESSER1, 0, -10, casting=70588), row(SUPPRESSER2, 0, 12),
             row(SHIV, 0, 8, target=SUPPRESSER1), row(ARCANE, 0, -20, target=SUPPRESSER1),
             row(FROST, 0, 20, target=SUPPRESSER2)),
        cast(11100, FROST, 42917, FROST),
        cast(63000, MEND, 31821, MEND),
        snap(20000, row(ABOMINATION, 0, 20, target=BULWARK), row(BULWARK, 0, 21), row(TOWER, 0, -18),
             row(LUMEN, 5, 2)),
        snap(30000, row(ZOMBIE, 0, 0, target=ARCANE)),
        snap(31000, row(ZOMBIE, 0, 0, target=SHIV)),
        cast(25000, LUMEN, 53007, BULWARK),
        cast(30400, ARCANE, 20736, ZOMBIE),
        cast(30600, BULWARK, 355, ZOMBIE),
        cast(45000, ARCANE, 43017, VALITHRIA),
        cast(12000, BULWARK, 48827, SUPPRESSER1),
        {"t": 62000, "e": "aura", "d": MEND, "s": MEND, "sp": 32223, "r": 0, "p": 1},
        vigor(82000, MEND, 1),
        vigor(85000, MEND, 2),
        vigor(100000, LUMEN, 1),
        vigor(120500, LUMEN, 1, removed=1),
        vigor(130000, MEND, 2, removed=1),
        kept[-1],
    ]


class Guide(unittest.TestCase):
    def test_picks_score_the_kill_order_and_the_own_half(self):
        self.assertEqual(vd.picks(load(guide_pull())), {"order": 0.6, "order_n": 5, "side": 0.8, "side_n": 5})

    def test_halves_count_each_role_by_its_last_side(self):
        sides = vd.halves(load(guide_pull()))
        self.assertEqual((dict(sides[vd.WEST]), dict(sides[vd.EAST])),
                         ({"tank": 1, "melee": 1, "ranged": 1}, {"tank": 1, "ranged": 1}))

    def test_one_bot_tank_still_reads_even(self):
        records = [rec for rec in guide_pull() if not (rec.get("k") == "vd.side" and rec.get("g") == TOWER)]
        lines = {tactic: outcome for tactic, outcome, _, _ in vd.guide_lines(load(records))}
        self.assertEqual(lines["halves"], "PASS")

    def test_a_crusader_aura_raised_late_misses_its_window(self):
        records = [dict(rec, t=70000) if rec.get("sp") == vd.CRUSADER_AURA else rec for rec in guide_pull()]
        self.assertEqual(vd.dream_auras(load(records)), {"windows": 1, "covered": 0.0})

    def test_a_removal_beside_a_death_is_no_lapse(self):
        found = vd.vigor(load(guide_pull()))
        self.assertEqual(([rec["d"] for rec in found["lapses"]], found["peak"]), ([MEND], 2))

    def test_a_removal_on_raid_duty_is_no_lapse(self):
        records = [dict(rec, t=200000) if rec.get("e") == "death" and rec.get("g") == LUMEN else rec
                   for rec in guide_pull()]
        self.assertEqual([rec["d"] for rec in vd.vigor(load(records))["lapses"]], [MEND])
        records[-1:-1] = [note(125000, MEND, "vd.healer", "1")]
        self.assertEqual(vd.vigor(load(records))["lapses"], [])

    def test_suppressers_on_her_stop_at_the_first_tank_death(self):
        records = guide_pull()
        records[-1:-1] = [{"t": 10500, "e": "death", "g": BULWARK, "killer": SUPPRESSER1}]
        lines = {tactic: measured for tactic, _, measured, _ in vd.guide_lines(load(records))}
        self.assertEqual(lines["suppressers on her"], "mean 0.50 channelling up to the first tank death at 0:10.500")

    def test_section(self):
        self.assertEqual(printed(vd.show_guide, load(guide_pull())), (
            "GUIDE\n"
            "  per guide tactic: PASS or FAIL against the threshold in brackets, n/a when the pull never tested it\n"
            "\n"
            "    kill order            FAIL  60% of 5 damage dealer add samples on the first rank left  [>= 75%]\n"
            "    skeleton life         PASS  median 5.0s  [<= 20 s]\n"
            "    suppressers on her    PASS  mean 0.33 channelling  [<= 0.5]\n"
            "    halves                PASS  west tank 1, melee 1, ranged 1; east tank 1, ranged 1  "
            "[tanks, melee and ranged each within 1]\n"
            "    own half              PASS  80% of 5 samples with a choice on the bot's half  [>= 80%]\n"
            "    tank stand            FAIL  median 11.3 yd from the pillar stand over 1 held samples  [<= 5 yd]\n"
            "    abomination half      PASS  100% of 1 first held by their half's tank, of those it was free for  "
            "[>= 75%]\n"
            "    raid healer stand     PASS  median 2.0 yd over 1 samples  [<= 6 yd]\n"
            "    raid healer reach     PASS  100% of tank samples within 40 yd  [>= 90%]\n"
            "    raid healer disc      PASS  Lumen  [casts Penance]\n"
            "    stacks kept           FAIL  1 lapse(s), peak 2  [0 lapses]\n"
            "    stacks per dream      FAIL  median 1 cloud(s) over 1 full bot dream(s)  [>= 6]\n"
            "    stack cap             n/a   no full heroic bot dream entered at 30+  [<= 2]\n"
            "    dreamers alive        n/a   no Twisted Nightmares  [0 up to the first tank death]\n"
            "    hunters on zombies    FAIL  100% of 1 samples a bot hunter could take (50% of 2 chase samples), "
            "1 Distracting Shot(s), 1 election(s), 1 tank taunt(s)  [>= 85%, 0 taunts]\n"
            "    amplify magic         PASS  on her at 0:45.000  [by 1:00]\n"
            "    dream aura            PASS  100% of 1 paladin dream windows  [>= 80%, up 3 s in]\n"
            "    dream mastery         PASS  1 of 1 Aura Mastery cast(s) in Dream State, 1 paladin dream window(s)  "
            "[>= 1, all in Dream State]\n"
            "    suppressers slowed    PASS  100% of 2 snared, novaed or slicked at least once  [>= 50%]\n"
            "    suppressers novaed    PASS  100% of 1 met by a living bot mage of their half within 11 yd of 1 bot "
            "Frost Nova(s)  [>= 50%]\n"
            "    frost trap            FAIL  0% of 2 suppresser half-wave(s) with a living bot hunter slicked, 0 bot "
            "Frost Trap(s)  [>= 50%]\n"
            "    nitro close           n/a   - of 0 bot use(s) with the zombie within 14 yd  [>= 75%]\n"
            "    acid burst kicked     n/a   no Acid Burst cast  [>= 75%]\n"
            "    pet beacon            n/a   no pet parked  [>= 75% while parked, 80% finished]\n"))

    def test_a_frost_nova_reaches_the_suppressers_near_its_caster(self):
        found = vd.suppressers_novaed(load(guide_pull()))
        self.assertEqual((found["seen"], found["casts"], found["hit"], found["met"], found["novaed"]),
                         (2, 1, {SUPPRESSER2}, 1, 1.0))

    def test_only_suppressers_of_a_living_mage_half_count(self):
        east = [dict(rec, txt="2") if rec.get("k") == "vd.side" and rec.get("g") == FROST else rec
                for rec in guide_pull()]
        self.assertEqual(vd.suppressers_novaed(load(east))["novaed"], 0.0)
        dead = guide_pull()
        dead[-1:-1] = [{"t": 10500, "e": "death", "g": FROST, "killer": SUPPRESSER1}]
        self.assertIsNone(vd.suppressers_novaed(load(dead))["novaed"])

    def test_an_abomination_whose_half_had_no_free_tank_is_left_out(self):
        records = guide_pull()
        records[-1:-1] = [note(4000, TOWER, "vd.tank", str(ABOMINATION))]
        stands = vd.tank_stands(load(records))
        self.assertEqual((stands["own"], stands["held"]), (0.0, 1))
        records[-1:-1] = [note(3000, BULWARK, "vd.tank", str(ABOMINATION2))]
        stands = vd.tank_stands(load(records))
        self.assertEqual((stands["own"], stands["held"]), (None, 0))

    def test_zombie_samples_count_once_a_ready_free_hunter_stood_near_for_a_second(self):
        kept = [rec for rec in pull() if rec.get("e") != "snap"]
        records = kept[:-1] + [
            unit(ZOMBIE2, 37934, "Blistering Zombie"),
            snap(50000, row(ZOMBIE, 0, 0, target=SHIV), row(SHIV, 0, 2), row(ARCANE, 0, 30)),
            snap(50500, row(ZOMBIE, 0, 0, target=SHIV), row(SHIV, 0, 2), row(ARCANE, 0, 30)),
            snap(51000, row(ZOMBIE, 0, 0, target=SHIV), row(SHIV, 0, 2), row(ARCANE, 0, 30)),
            cast(51200, ARCANE, vd.DISTRACTING_SHOT, ZOMBIE),
            snap(52000, row(ZOMBIE, 0, 0, target=ARCANE), row(SHIV, 0, 2), row(ARCANE, 0, 30)),
            snap(58000, row(ZOMBIE, 0, 0, target=SHIV), row(SHIV, 0, 2), row(ARCANE, 0, 30)),
            snap(60000, row(ZOMBIE, 0, 0, target=SHIV), row(ZOMBIE2, 0, 25, target=ARCANE), row(SHIV, 0, 2),
                 row(ARCANE, 0, 30)),
            kept[-1],
        ]
        found = vd.zombie_takers(load(records))
        self.assertEqual((found["hunters"], found["samples"], found["all"], found["chased"]),
                         (2 / 3, 3, 2 / 7, 7))

    def test_no_bot_mage_reads_na(self):
        records = guide_pull()
        records[0] = dict(records[0], roster=[member for member in records[0]["roster"] if member["g"] != FROST])
        self.assertIsNone(vd.suppressers_novaed(load(records))["novaed"])

    def test_aura_mastery_outside_dream_state_fails(self):
        records = [dict(rec, t=90000) if rec.get("sp") == vd.AURA_MASTERY else rec for rec in guide_pull()]
        lines = {tactic: outcome for tactic, outcome, _, _ in vd.guide_lines(load(records))}
        self.assertEqual(vd.dream_masteries(load(records)), {"windows": 1, "casts": 1, "inside": 0})
        self.assertEqual(lines["dream mastery"], "FAIL")

    def pet_pull(self, pet_hp: float) -> list[dict]:
        records = [dict(rec, u=rec["u"] + [row(PET, 2, 0, hp=100.0 if rec["t"] == 10000 else pet_hp)])
                   if rec.get("e") == "snap" and rec["t"] in (10000, 11000) else rec for rec in guide_pull()]
        records[-1:-1] = [unit(PET, 6, "Worm"), note(1500, ARCANE, "vd.pet", f"park {PET}"),
                          note(13000, ARCANE, "vd.pet", "none"), cast(11500, MEND, 48782, PET),
                          cast(11800, MEND, 48782, PET), cast(14000, MEND, 48782, PET)]
        return records

    def test_pet_heals_count_holy_lights_while_parked(self):
        self.assertEqual(vd.pet_heals(load(self.pet_pull(100.0))),
                         {"parked": True, "lights": 4, "pet": 0.5, "timed": 0, "landed": 0})

    def test_holy_lights_after_the_parked_pet_died_are_left_out(self):
        self.assertEqual(vd.pet_heals(load(self.pet_pull(0.0))),
                         {"parked": True, "lights": 1, "pet": 0.0, "timed": 0, "landed": 0})

    def test_another_pet_alive_keeps_no_light_on_a_dead_parked_pet(self):
        records = [dict(rec, u=rec["u"] + [row(PET2, 3, 0)]) if rec.get("e") == "snap" and rec["t"] in (10000, 11000)
                   else rec for rec in self.pet_pull(0.0)]
        records[-1:-1] = [unit(PET2, 6, "Wolf"), note(20000, SHIV, "vd.pet", f"park {PET2}")]
        self.assertEqual(vd.pet_heals(load(records)),
                         {"parked": True, "lights": 1, "pet": 0.0, "timed": 0, "landed": 0})

    def test_damage_dealers_meet_their_half_suppressers_from_80_yd(self):
        kept = [rec for rec in pull() if rec.get("e") != "snap"]
        records = kept[:-1] + [
            unit(SUPPRESSER1, 37863, "Suppresser"),
            unit(SUPPRESSER2, 37863, "Suppresser"),
            snap(10000, row(SUPPRESSER1, 0, 70), row(SUPPRESSER2, 0, -70), row(ABOMINATION, 0, 20, target=BULWARK),
                 row(SHIV, 0, 68, target=SUPPRESSER1), row(ARCANE, 0, -60, target=SUPPRESSER2)),
            snap(11000, row(SUPPRESSER1, 0, 65), row(SUPPRESSER2, 0, -65), row(ABOMINATION, 0, 20, target=BULWARK),
                 row(SHIV, 0, 22, target=ABOMINATION), row(ARCANE, 0, -60, target=SUPPRESSER2)),
            snap(12000, row(SUPPRESSER2, 0, -60), row(ABOMINATION, 0, 20, target=BULWARK),
                 row(SHIV, 0, -58, target=SUPPRESSER2)),
            kept[-1],
        ]
        self.assertEqual(vd.picks(load(records)), {"order": 0.75, "order_n": 4, "side": 1.0, "side_n": 4})

    def test_heroic_ranged_take_zombies_before_archmages(self):
        kept = [rec for rec in pull() if rec.get("e") != "snap"]
        records = kept[:-1] + [
            unit(ARCHMAGE, 37868, "Risen Archmage"),
            snap(10000, row(ARCHMAGE, 0, -10), row(ZOMBIE, 0, -12, target=SHIV), row(ARCANE, 0, -20, target=ZOMBIE),
                 row(SHIV, 0, -8, target=ARCHMAGE)),
            kept[-1],
        ]
        self.assertEqual(vd.picks(load(records))["order"], 1.0)
        normal = [dict(rec, diff=1) if rec.get("e") == "hdr" else rec for rec in records]
        self.assertEqual(vd.picks(load(normal))["order"], 0.5)

    def test_ranged_take_what_is_in_reach_first_and_a_skeleton_always(self):
        kept = [rec for rec in pull() if rec.get("e") != "snap"]
        far = [unit(ARCHMAGE, 37868, "Risen Archmage"), unit(SUPPRESSER1, 37863, "Suppresser")]
        archmage = kept[:-1] + far + [
            snap(10000, row(SUPPRESSER1, 0, 30), row(ARCHMAGE, 0, -30), row(ARCANE, 0, -5, target=ARCHMAGE)), kept[-1]]
        self.assertEqual(vd.picks(load(archmage))["order"], 1.0)
        near = kept[:-1] + far + [
            snap(10000, row(SUPPRESSER1, 0, 26), row(ARCHMAGE, 0, -30), row(ARCANE, 0, -5, target=ARCHMAGE)), kept[-1]]
        self.assertEqual(vd.picks(load(near))["order"], 0.0)
        skeleton = kept[:-1] + far + [
            snap(10000, row(SKELETON, 0, 45), row(ARCHMAGE, 0, -30), row(ARCANE, 0, -5, target=ARCHMAGE)), kept[-1]]
        self.assertEqual(vd.picks(load(skeleton))["order"], 0.0)

    def test_melee_take_any_add_of_their_half_before_the_other_half(self):
        kept = [rec for rec in pull() if rec.get("e") != "snap"]

        def order(target: int) -> float:
            return vd.picks(load(kept[:-1] + [
                snap(10000, row(SKELETON, 0, -20), row(ABOMINATION, 0, 26, target=BULWARK), row(BULWARK, 0, 31),
                     row(SHIV, 0, 20, target=target)), kept[-1]]))["order"]

        self.assertEqual((order(ABOMINATION), order(SKELETON)), (1.0, 0.0))

    def test_a_worm_on_a_tank_for_over_10_s_moves_up(self):
        kept = [rec for rec in pull() if rec.get("e") != "snap"]
        records = kept[:-1] + [unit(ARCHMAGE, 37868, "Risen Archmage"), unit(WORM, 37907, "Rot Worm")] + [
            snap(when, row(WORM, 0, 30, target=BULWARK), row(BULWARK, 0, 31), row(ARCHMAGE, 0, 20),
                 row(SHIV, 0, 20, target=ARCHMAGE)) for when in range(10000, 21000, 500)] + [kept[-1]]
        self.assertEqual(vd.picks(load(records))["order"], 21 / 22)
        self.assertEqual(vd.old_worms(load(records)), [0])

    def test_a_pet_heal_counts_as_finished_through_its_cast(self):
        kept = [rec for rec in pull() if rec.get("e") != "snap"]
        records = kept[:-1] + [unit(PET, 6, "Worm"), note(1500, ARCANE, "vd.pet", f"park {PET}")] + [
            snap(when, row(PET, 2, 0), row(MEND, 0, 5, casting=0 if 14500 <= when < 16000 else 48782))
            for when in range(10000, 20000, 250)] + [
            dict(cast(when, MEND, 48782, PET), ct=1500) for when in (12500, 14100, 17000, 18000)] + [kept[-1]]
        found = vd.pet_heals(load(records))
        self.assertEqual((found["timed"], found["landed"]), (4, 2))

    def test_an_untested_pull_reads_na(self):
        records = [rec for rec in pull() if rec.get("e") != "snap" and rec.get("k") != "vd.side"]
        lines = {tactic: outcome for tactic, outcome, _, _ in vd.guide_lines(load(records))}
        self.assertEqual({tactic: lines[tactic] for tactic in ("kill order", "halves", "tank stand", "dream aura")},
                         {"kill order": "n/a", "halves": "n/a", "tank stand": "n/a", "dream aura": "FAIL"})


SUPPRESSER3 = CREATURE | 915


def nova_pull() -> list[dict]:
    """Frost (west mage) walks, posts and novas the first west wave; its Frost Nova is spent 10 s before
    the second, then its post is blocked. An east wave has no east mage."""
    kept = [rec for rec in pull() if rec.get("e") != "snap"]
    return kept[:-1] + [
        unit(SUPPRESSER1, 37863, "Suppresser"),
        unit(SUPPRESSER2, 37863, "Suppresser"),
        note(100, FROST, "vd.side", "1"),
        snap(10000, row(SUPPRESSER1, 0, 70), row(SUPPRESSER2, 0, -70), row(FROST, 0, 20)),
        note(10200, FROST, "vd.nova", "walk"),
        note(13000, FROST, "vd.nova", "post"),
        note(15000, FROST, "vd.nova", "cast"),
        snap(15000, row(SUPPRESSER1, 0, 25), row(FROST, 0, 28)),
        cast(15050, FROST, 42917, FROST),
        note(16000, FROST, "vd.nova", "none"),
        snap(20000, row(SUPPRESSER1, 0, 22, hp=0.0)),
        cast(60000, FROST, 42917, FROST),
        unit(SUPPRESSER3, 37863, "Suppresser"),
        snap(70000, row(SUPPRESSER3, 0, 70)),
        note(71000, FROST, "vd.nova", "blocked"),
        snap(71500, row(SUPPRESSER3, 0, 60)),
        kept[-1],
    ]


class Novas(unittest.TestCase):
    def test_waves_name_the_post_and_the_miss(self):
        rows = vd.nova_waves(load(nova_pull()))
        self.assertEqual([(row["first"], row["side"], row["count"], row["novaed"], row["mage"], row["walk"],
                           row["post"], row["cast"], row["blocked"], row["spent"], vd.nova_miss(row))
                          for row in rows], [
            (10000, vd.WEST, 1, 1, FROST, 200, 3000, 5000, None, False, "-"),
            (70000, vd.WEST, 1, 0, FROST, None, None, None, 1000, True, "spent before"),
        ])

    def test_section(self):
        self.assertEqual(printed(vd.show_novas, load(nova_pull())), (
            "NOVAS\n"
            "  2 suppresser half-wave(s) with a living bot mage of their half, 1 with one novaed; misses: "
            "spent before 1\n"
            "  per half-wave: suppressers and those a bot Frost Nova reached, the mage, its first vd.nova walk, "
            "post, cast and blocked after first sight, and why none was reached\n"
            "\n"
            "        first  half  supp  novaed  mage              walk    post    cast  blocked  why\n"
            "     0:10.000  west     1       1  Frost             0.2s    3.0s    5.0s        -  -\n"
            "     1:10.000  west     1       0  Frost                -       -       -     1.0s  spent before\n"))

    def test_none_without_a_mage(self):
        records = nova_pull()
        records[0] = dict(records[0], roster=[member for member in records[0]["roster"] if member["g"] != FROST])
        self.assertEqual(printed(vd.show_novas, load(records)),
                         "NOVAS\n  no suppresser half-wave met a living bot mage of its half\n")


def trap_pull() -> list[dict]:
    """Arcane (hunter) walks out, traps the first east wave and its suppresser walks through the slick; the
    west wave after walks in untrapped. Arcane later slows its own zombie."""
    kept = [rec for rec in pull() if rec.get("e") != "snap"]
    return kept[:-1] + [
        unit(SUPPRESSER1, 37863, "Suppresser"),
        unit(SUPPRESSER2, 37863, "Suppresser"),
        snap(10000, row(SUPPRESSER1, 0, -70), row(ARCANE, 0, -20)),
        note(10200, ARCANE, "vd.trap", "walk"),
        snap(12000, row(SUPPRESSER1, 0, -50), row(ARCANE, 0, -28)),
        note(12000, ARCANE, "vd.trap", "cast"),
        cast(12100, ARCANE, 13809, ARCANE),
        note(12200, ARCANE, "vd.trap", "none"),
        {"t": 15000, "e": "snap", "hz": [[vd.FROST_TRAP_SLICK, vd.HER_AT[0], vd.HER_AT[1] - 28, 0.0, 10.0, 0]],
         "u": [row(SUPPRESSER1, 0, -33), row(ARCANE, 0, -24)]},
        snap(30000, row(SUPPRESSER2, 0, 70), row(ARCANE, 0, -24)),
        note(35000, ARCANE, "vd.kiteslow", "concussive shot"),
        note(35500, ARCANE, "vd.kiteslow", "none"),
        kept[-1],
    ]


class Traps(unittest.TestCase):
    def test_waves_read_the_slick_and_the_trap_walk(self):
        rows = vd.trap_waves(load(trap_pull()))
        self.assertEqual([(row["first"], row["side"], row["count"], row["slicked"], row["hunter"], row["walk"],
                           row["cast"]) for row in rows], [
            (10000, vd.EAST, 1, 1, ARCANE, 200, 2000),
            (30000, vd.WEST, 1, 0, None, None, None),
        ])

    def test_casts_and_the_guide(self):
        trace = load(trap_pull())
        self.assertEqual(vd.frost_traps(trace), {"casts": 1, "yards": 28.0, "waves": 2, "slicked": 0.5})
        lines = {tactic: (outcome, measured) for tactic, outcome, measured, _ in vd.guide_lines(trace)}
        self.assertEqual(lines["frost trap"], (
            "PASS", "50% of 2 suppresser half-wave(s) with a living bot hunter slicked, 1 bot Frost Trap(s)"))
        self.assertEqual(lines["suppressers slowed"], ("PASS", "50% of 2 snared, novaed or slicked at least once"))

    def test_a_slick_from_an_earlier_snapshot_carries_over(self):
        records = [dict(rec, u=[row(SUPPRESSER1, 0, -45), row(ARCANE, 0, -24)]) if rec.get("t") == 15000
                   and rec.get("e") == "snap" else rec for rec in trap_pull()]
        self.assertEqual(vd.slicked_suppressers(load(records)), set())
        at = next(i for i, rec in enumerate(records) if rec.get("t") == 15000 and rec.get("e") == "snap")
        records.insert(at + 1, {"t": 16000, "e": "snap", "u": [row(SUPPRESSER1, 0, -31), row(ARCANE, 0, -24)]})
        records[0] = dict(records[0], v=15)
        self.assertEqual(vd.slicked_suppressers(load(records)), {SUPPRESSER1})

    def test_section(self):
        self.assertEqual(printed(vd.show_traps, load(trap_pull())), (
            "TRAPS\n"
            "  1 bot Frost Trap cast(s), median 28.0 yd from her\n"
            "  vd.trap: cast 1, walk 1\n"
            "  vd.kiteslow: concussive shot 1\n"
            "  2 suppresser half-wave(s) with a living bot hunter, 1 with one slicked\n"
            "  per half-wave: suppressers and those sampled in a Frost Trap slick, the first vd.trap walk and cast "
            "after first sight and its hunter\n"
            "\n"
            "        first  half  supp  slicked    walk    cast  hunter\n"
            "     0:10.000  east     1        1    0.2s    2.0s  Arcane\n"
            "     0:30.000  west     1        0       -       -  -\n"))

    def test_none_without_a_hunter(self):
        records = trap_pull()
        records[0] = dict(records[0], roster=[member for member in records[0]["roster"] if member["g"] != ARCANE])
        self.assertIn("no suppresser half-wave met a living bot hunter", printed(vd.show_traps, load(records)))


def burst(when: int, zombie: int = ZOMBIE) -> dict:
    return {"t": when, "e": "cast", "s": zombie, "sp": 72018, "ct": 750}


def burst_hit(when: int, victim: int, zombie: int = ZOMBIE) -> dict:
    return {"t": when, "e": "dmg", "s": zombie, "d": victim, "sp": 72018, "a": 14000, "ok": 0}


def burst_pull() -> list[dict]:
    """Frost (mage) Counterspells the first Acid Burst 300 ms in; the second, 10 s later, finds its kick on
    cooldown and hits Shiv; the third has no mage within reach and hits nobody."""
    kept = [rec for rec in pull() if rec.get("e") != "snap"]
    return kept[:-1] + [
        unit(ZOMBIE2, 37934, "Blistering Zombie"),
        snap(30000, row(ZOMBIE, 10, 0, hp=1.0), row(FROST, 10, 20), row(SHIV, 12, 0)),
        burst(30000),
        note(30200, FROST, "vd.burstkick", "counterspell"),
        cast(30300, FROST, 2139, ZOMBIE),
        note(30400, FROST, "vd.burstkick", "none"),
        snap(40000, row(ZOMBIE2, -10, 0, hp=1.0), row(FROST, 10, 20), row(SHIV, -12, 0)),
        burst(40000, ZOMBIE2),
        burst_hit(40800, SHIV, ZOMBIE2),
        snap(80000, row(ZOMBIE2, -10, 0, hp=1.0), row(FROST, 30, 20)),
        burst(80000, ZOMBIE2),
        kept[-1],
    ]


class Bursts(unittest.TestCase):
    def test_kicks_hits_and_reach(self):
        rows = vd.acid_bursts(load(burst_pull()))
        self.assertEqual([(row["t"], row["zombie"], row["kicker"], row["spell"], row["ms"], row["hit"], row["reach"])
                          for row in rows], [
            (30000, ZOMBIE, FROST, 2139, 300, [], [FROST]),
            (40000, ZOMBIE2, None, None, None, [SHIV], []),
            (80000, ZOMBIE2, None, None, None, [], []),
        ])

    def test_guide_scores_the_reachable_casts(self):
        trace = load(burst_pull())
        self.assertEqual(vd.burst_kicks(trace), {"casts": 3, "reachable": 1, "kicked": 1.0})
        lines = {tactic: (outcome, measured) for tactic, outcome, measured, _ in vd.guide_lines(trace)}
        self.assertEqual(lines["acid burst kicked"], (
            "PASS", "100% of 1 with a ready bot mage or shaman in reach, 3 Acid Burst(s) in all"))

    def test_reach_and_cooldown_decide_the_count(self):
        records = [dict(rec, u=[row(ZOMBIE, 10, 0, hp=1.0), row(FROST, 10, 40)]) if rec.get("t") == 30000
                   and rec.get("e") == "snap" else rec for rec in burst_pull()]
        records = [rec for rec in records if not (rec.get("e") == "cast" and rec.get("sp") == 2139)]
        rows = vd.acid_bursts(load(records))
        self.assertEqual([row["reach"] for row in rows], [[], [FROST], []])
        self.assertEqual(vd.burst_kicks(load(records)), {"casts": 3, "reachable": 1, "kicked": 0.0})

    def test_section(self):
        self.assertEqual(printed(vd.show_bursts, load(burst_pull())), (
            "BURSTS\n"
            "  3 Acid Burst cast(s), 1 kicked; 1 with a kick or a ready bot mage or shaman in reach, 100% of them "
            "kicked; 1 hit someone\n"
            "  vd.burstkick: counterspell 1\n"
            "  per cast: the kick and its delay after the cast's start, the players its burst hit, the ready bot "
            "kickers in reach\n"
            "\n"
            "         when  kicked by       spell           ms  hit  reach\n"
            "     0:30.000  Frost           counterspell   300    0  Frost\n"
            "     0:40.000  -               -                -    1  -\n"
            "     1:20.000  -               -                -    0  -\n"))

    def test_none_without_a_burst(self):
        self.assertIn("no Acid Burst cast in this pull", printed(vd.show_bursts, load(pull())))


def nightmare(when: int, victim: int, amount: int) -> dict:
    return {"t": when, "e": "dmg", "s": CLOUD1, "d": victim, "sp": vd.TWISTED_NIGHTMARES, "a": amount, "ok": 0,
            "ab": 0}


def nightmare_pull() -> list[dict]:
    """Mend dies to Twisted Nightmares 8.5 s into its dream with 20 stacks, healed by itself and Arkos;
    Lumen, on portals from 1:30, dies to it 3.5 s after leaving its own with 25."""
    kept = [rec for rec in pull() if not (rec.get("e") == "death" and rec.get("g") == LUMEN)]
    return kept[:-1] + [
        {"t": 61000, "e": "aura", "d": MEND, "s": CLOUD1, "sp": vd.TWISTED_NIGHTMARES, "st": 20},
        vigor(61000, MEND, 20),
        heal(64000, MEND, MEND, 48071, 9000, 1000),
        heal(65000, ARKOS, MEND, 48071, 5000, 0),
        *(nightmare(when, MEND, 4000) for when in range(66000, 70001, 1000)),
        {"t": 70000, "e": "death", "g": MEND, "killer": CLOUD1},
        vigor(108000, LUMEN, 25),
        dream(127500, LUMEN, 1),
        heal(129000, LUMEN, LUMEN, 48071, 6000, 0),
        *(nightmare(when, LUMEN, 6000) for when in range(129000, 131001, 1000)),
        {"t": 131000, "e": "death", "g": LUMEN, "killer": CLOUD1},
        kept[-1],
    ]


class Nightmares(unittest.TestCase):
    def test_deaths_read_dream_state_stacks_and_healing_by_source(self):
        rows = vd.nightmare_deaths(load(nightmare_pull()))
        self.assertEqual([(row["when"], row["bot"], row["duty"], row["inside"], row["since"], row["stacks"],
                           row["took"], dict(row["healed"]), row["cause"]) for row in rows], [
            (70000, MEND, "portal", True, 8500, 20, 20000, {"self": 8000, "other": 5000}, "dream"),
            (131000, LUMEN, "portal", False, 3500, 25, 18000, {"self": 6000}, "exit"),
        ])

    def test_causes_rank_other_damage_then_the_dream_the_exit_and_the_kite(self):
        ticks = [nightmare(when, MEND, 3000) for when in (66000, 67000, 68000, 69000, 70000)]
        mauled = ticks + [{"t": 69500, "e": "dmg", "s": ZOMBIE, "d": MEND, "a": 10000, "ab": 0}]
        self.assertEqual(vd.nightmare_cause(mauled, 70000, True, 8500, 0), "hit")
        self.assertEqual(vd.nightmare_cause(ticks, 70000, True, 8500, 0), "dream")
        self.assertEqual(vd.nightmare_cause(ticks, 70000, False, 5000, 9000), "exit")
        self.assertEqual(vd.nightmare_cause(ticks, 70000, False, 5001, 3000), "kite")
        self.assertEqual(vd.nightmare_cause(ticks, 70000, False, None, 2999), "out")

    def test_a_kite_leg_in_the_last_10_s_names_the_kite(self):
        records = nightmare_pull()
        records[-1:-1] = [dream(125000, LUMEN, 1), note(124000, LUMEN, "vd.kite", "ring cw"),
                          note(129500, LUMEN, "vd.kite", "none")]
        records = [rec for rec in records if not (rec.get("e") == "aura" and rec.get("sp") == 70766 and
                                                  rec.get("d") == LUMEN and rec["t"] == 127500)]
        rows = vd.nightmare_deaths(load(records))
        self.assertEqual([(row["since"], row["cause"]) for row in rows if row["bot"] == LUMEN], [(6000, "kite")])

    def test_section(self):
        self.assertEqual(printed(vd.show_nightmares, load(nightmare_pull())), (
            "NIGHTMARES\n"
            "  2 death(s) to Twisted Nightmares, 1 in Dream State; in their last 10 s a median 20.0k from it "
            "against 13.0k effective healing; cause dream 1, exit 1\n"
            "\n"
            "         when  bot             duty      dream           cause  stacks   took    self  portal    raid"
            "   other\n"
            "     1:10.000  Mend            portal    in 8.5s         dream      20  20.0k    8.0k       0       0"
            "    5.0k\n"
            "     2:11.000  Lumen           portal    out 3.5s        exit       25  18.0k    6.0k       0       0"
            "       0\n"))

    def test_none_on_normal(self):
        self.assertEqual(printed(vd.show_nightmares, load(pull())), "NIGHTMARES\n  no death to Twisted Nightmares\n")

    def test_the_guide_counts_bot_deaths_up_to_the_first_tank_death(self):
        records = nightmare_pull()
        lines = {tactic: (outcome, measured) for tactic, outcome, measured, _ in vd.guide_lines(load(records))}
        self.assertEqual(lines["dreamers alive"], ("FAIL", "2 bot death(s) to Twisted Nightmares (2 in the pull)"))
        records[-1:-1] = [{"t": 100000, "e": "death", "g": BULWARK, "killer": ZOMBIE}]
        lines = {tactic: (outcome, measured) for tactic, outcome, measured, _ in vd.guide_lines(load(records))}
        self.assertEqual(lines["dreamers alive"], (
            "FAIL", "1 bot death(s) to Twisted Nightmares up to the first tank death at 1:40.000 (2 in the pull)"))


class Stacks(unittest.TestCase):
    def test_bands_split_live_portal_time_damage_healing_deaths_and_casts(self):
        rows = vd.stack_bands(load(nightmare_pull()))
        self.assertEqual({key: dict(row) for key, row in rows.items()}, {
            ("0", False): {"ms": 78500, "her": 2, "others": 1},
            ("0", True): {"ms": 500},
            ("20-29", False): {"ms": 3750, "took": 18000, "healed": 6000, "deaths": 1},
            ("20-29", True): {"ms": 28250, "took": 20000, "healed": 13000, "deaths": 1},
        })

    def test_a_death_after_the_first_is_not_counted(self):
        records = nightmare_pull()
        records[-1:-1] = [nightmare(99000, MEND, 4000), {"t": 100000, "e": "death", "g": MEND, "killer": CLOUD1}]
        trace = load(records)
        self.assertEqual([row["when"] for row in vd.nightmare_deaths(trace) if row["bot"] == MEND], [70000, 100000])
        self.assertEqual(sum(row["deaths"] for row in vd.stack_bands(trace).values()), 2)

    def test_section(self):
        self.assertEqual(printed(vd.show_stacks, load(nightmare_pull())), (
            "STACKS\n"
            "  portal-duty bots by their stacks, in and out of Dream State: live seconds there, Twisted Nightmares "
            "damage and effective healing taken a second, deaths to it per 1000 s, and outside, the share of their "
            "casts aimed at her\n"
            "\n"
            "    stacks  where  seconds  took/s  healed/s  deaths  per 1000 s  casts on her\n"
            "    0       in           0       0         0       0         0.0  -\n"
            "    0       out         78       0         0       0         0.0  67% of 3\n"
            "    20-29   in          28     708       460       1        35.4  -\n"
            "    20-29   out          4    4800      1600       1       266.7  -\n"))

    def test_none_without_a_split(self):
        records = [rec for rec in pull() if rec.get("k") != "vd.healer"]
        self.assertEqual(printed(vd.show_stacks, load(records)), "STACKS\n  no portal-duty bot noted\n")


def hold_pull() -> list[dict]:
    """Bulwark takes the west abomination at 12 s and drags it to its place at the pillar, where it settles;
    Shiv beside it walks 10 yd in 1 s. The portal wave at 4:40 is skipped, the kill at 5:00."""
    kept = [rec for rec in pull() if rec.get("e") != "snap"]
    path = [(10000, 40.0, 0), (12000, 22.6, BULWARK), (13000, 25.0, BULWARK), (14000, 27.7, BULWARK),
            (15000, 27.7, BULWARK), (16000, 27.7, BULWARK), (17000, 27.7, BULWARK)]
    return kept[:-1] + [
        snap(when, row(ABOMINATION, 0, dy, target=target), row(BULWARK, 0, dy + 4.6)) for when, dy, target in path] + [
        snap(when, row(SHIV, (when - 20000) / 100, 10)) for when in (20000, 20500, 21000)] + [kept[-1]]


class Backouts(unittest.TestCase):
    def test_an_abomination_settles_after_two_still_seconds(self):
        holds = vd.abomination_holds(load(hold_pull()))
        self.assertEqual([(hold["seen"], hold["tanked"], hold["settled"], hold["tank"]) for hold in holds],
                         [(10000, 12000, 16000, BULWARK)])
        self.assertAlmostEqual(holds[0]["yards"], 0.0, places=6)
        self.assertEqual(printed(vd.show_abominations, load(hold_pull())).splitlines()[-1],
                         "     0:10.000   0:12.000   0:16.000  Bulwark             +0 +28  0.0")

    def test_an_abomination_that_never_stood_still(self):
        records = [rec for rec in hold_pull() if not (rec.get("e") == "snap" and rec["t"] in (15000, 16000, 17000))]
        self.assertIsNone(vd.abomination_holds(load(records))[0]["settled"])

    def test_yards_count_steps_outside_dream_state(self):
        yards, minutes = vd.walked(load(hold_pull()))
        self.assertAlmostEqual(yards["melee"], 10.0, places=6)
        self.assertAlmostEqual(minutes["melee"], 1 / 60, places=6)
        records = hold_pull()
        records[-1:-1] = [dream(19000, SHIV), dream(39000, SHIV, 1)]
        self.assertEqual(vd.walked(load(records))[0]["melee"], 0.0)

    def test_a_skipped_portal_reads_her_full_at_the_kill(self):
        self.assertEqual(vd.portal_skips(load(pull())), [{"when": 280000, "health": 97, "full": 20000}])
        wiped = [dict(rec, out="wipe") if rec.get("e") == "end" else rec for rec in pull()]
        self.assertIsNone(vd.portal_skips(load(wiped))[0]["full"])
        wiped[-1:-1] = [note(290000, MEND, "vd.health", "100")]
        self.assertEqual(vd.portal_skips(load(wiped))[0]["full"], 10000)

    def test_a_stack_lost_after_a_skip_is_no_lapse(self):
        def lapses(*extra: dict) -> int:
            records = pull()
            records[-1:-1] = [vigor(279000, MEND, 5), *extra, vigor(295000, MEND, 5, removed=1)]
            return len(vd.vigor(load(records))["lapses"])

        self.assertEqual(lapses(), 0)
        self.assertEqual(lapses(dream(285000, MEND), dream(290000, MEND, 1)), 1)

    def test_section(self):
        self.assertEqual(printed(vd.show_backouts, load(hold_pull())), (
            "BACKOUTS\n"
            "  per change: this pull's figure and the limit over 30 pulls it is taken back at; one pull "
            "decides nothing, pool them with --window\n"
            "\n"
            "    round 21\n"
            "    1         pet heals finished                  n/a          -  [>= 80%]\n"
            "    2         sprays on others a kill             PASS       0.0  [<= 5]\n"
            "    2         abominations off their place        PASS        0%  [<= 25% over 8 yd]\n"
            "    3         abomination melee deaths, 30 kills  PASS         0  [<= 12]\n"
            "    4b        melee yd a minute                   FAIL       600  [<= 270]\n"
            "    5         ranged yd a minute                  n/a          -  [<= 135]\n"
            "    4b, 5     suppressers on her failed           PASS        0%  [<= 3 of 30 pulls]\n"
            "    4b, 5     suppresser seconds on her a kill    PASS         0  [<= 125]\n"
            "    4b, 5, 7  skeletons over 15 s                 n/a          -  [<= 15%]\n"
            "    4b, 5     archmage median life                n/a          -  [<= 15 s]\n"
            "    4b, 5     median kill                         PASS  5:00.000  [<= 6:30]\n"
            "    6         burst hits a pull                   PASS       0.0  [<= 6]\n"
            "    6         zombie melee deaths, 30 kills       PASS         0  [<= 28]\n"
            "    8         skipped portals full within 30 s    PASS      100%  [>= 80%]\n"
            "    round 22\n"
            "    1         yards a portal walk                 PASS       0.0  [<= 13]\n"
            "    1         entries over 3 s after the opening  PASS      0.0%  [<= 1%]\n"
            "    2         dreams ended over 3.5 yd up         n/a          -  [<= 1%]\n"
            "    2         portal healer deaths, 30 pulls      FAIL      30.0  [<= 4, heroic 12]\n"
            "    3         clouds in a healer's first dream    FAIL       0.0  [>= 8.3, heroic 6.8]\n"
            "    3         stacks kept failed, 30 pulls        PASS       0.0  [<= 3]\n"
            "    all       pulls past 5:10, 30 pulls           PASS       0.0  [<= 10, heroic 7]\n"
            "    all       median kill                         PASS  5:00.000  [<= 5:16, heroic 5:01]\n"
            "    1 pull(s), 1 kill(s); in all pulls 0 abomination and 0 zombie melee deaths, 1 abominations settled, "
            "0 pet heals, 1 portal wave(s) skipped, 0 worm(s) over 10 s on tanks\n"))

    def test_a_portal_walk_counts_its_own_steps(self):
        def order(when: int, action: str) -> dict:
            return {"t": when, "e": "move", "g": MEND, "k": "point", "x": 0.0, "y": 0.0, "z": 0.0, "by": action,
                    "ok": 1}

        def at(when: int, x: float, up: float) -> dict:
            return {"t": when, "e": "snap", "hz": [],
                    "u": [[MEND, x, 0.0, vd.FLOOR_Z + up, 0.0, 100.0, 100.0, 0, 0, 0, 0, 0]]}

        records = pull()
        records[-1:-1] = [order(46500, vd.PORTAL_ACTION), at(46600, 0, 0), at(47000, 3, 0), at(47400, 6, 0),
                          order(47400, "icc valithria dodge"), at(47800, 9, 0), vigor(64000, MEND, 1),
                          vigor(66000, MEND, 2), at(81300, 9, 6), at(81700, 9, 2)]
        found = vd.portal_entries(load(records))
        self.assertEqual((found["walks"][0], found["late"][0], found["first"][0]), (6.0, 500, 2))
        self.assertAlmostEqual(found["aloft"][0], 4.0, places=6)

    def test_heroic_has_its_own_limits(self):
        rows = [{**vd.backout_figures(load(hold_pull())), "healers": 1 / 3, "heroic": heroic}
                for heroic in (True, False)]
        lines = [next(line for line in printed(vd.print_backouts, [row]).splitlines() if "portal healer deaths" in line)
                 for row in rows]
        self.assertEqual(["PASS" in line for line in lines], [True, False])

    def test_a_window_pools_the_pulls_its_reports_list(self):
        with tempfile.TemporaryDirectory() as folder:
            names = [f"631_{index}_valithria-dreamwalker_1789800000.ndjson" for index in (1, 2)]
            wipe = [dict(rec, out="wipe") if rec.get("e") == "end" else rec for rec in hold_pull()]
            for name, records in zip(names, (hold_pull(), wipe)):
                (pathlib.Path(folder) / name).write_text("".join(json.dumps(rec) + "\n" for rec in records),
                                                         encoding="utf-8")
            report = pathlib.Path(folder) / "w1.md"
            report.write_text("".join(f"| 1 | icch{index} ({comp}) | kill | {name} |\n" for index, comp, name in
                                      zip((1, 2, 3), "ABA", (*names, "631_9_valithria-dreamwalker_1.ndjson"))),
                              encoding="utf-8")
            out = printed(vd.show_window, ["--window", "--traces", folder, str(report)])
        self.assertIn("w1: 2 of 3 pulls read\n  all\n", out)
        self.assertIn("skipped portals full within 30 s    FAIL       50%", out)
        self.assertIn("    2 pull(s), 1 kill(s);", out)
        self.assertIn("  A\n", out)
        self.assertIn("  --guide fails  ", out)


class Banner(unittest.TestCase):
    def test_every_probe_present(self):
        self.assertIn("all vd.* probes present", printed(vd.show_banner, load(pull())))

    def test_a_missing_probe_is_named(self):
        records = [rec for rec in pull() if rec.get("k") != "vd.wave"]
        self.assertIn("probes absent from this trace: vd.wave", printed(vd.show_banner, load(records)))


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_raid(self):
        trace = Trace(FULL_V14)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            vd.show_banner(trace)
            for _, _, section in vd.SECTIONS:
                section(trace)
        self.assertIn("not an Icecrown Citadel trace", out.getvalue())
        self.assertEqual(out.getvalue().count("not a Valithria Dreamwalker pull"), len(vd.SECTIONS))


if __name__ == "__main__":
    unittest.main()

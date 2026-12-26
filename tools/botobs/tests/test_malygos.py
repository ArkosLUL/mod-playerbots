"""Tests for the Malygos reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic 25-man phase one on the +46.51 degree landing: an off-tank on the flank spot, a healer who
holds him and walks out, a breath whose caster carrier blows up on the flank, a gripped spark corpse
behind the stack buffing both damage dealers. Each variant breaks one settled tactic. The speed kill
pull tanks him at the centre, grips a spark from the pool side, releases at 53% and passes 50% in the burn. The shared v14 fixture shows
every section reads empty elsewhere.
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

from bosses import malygos as mg  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"

MT = 8801
OT = 8802
MELEE = 8803
CASTER = 8804
HEALER = 8805
HUNTER = 8806
BOSS = (1 << 32) | 1
SPARK = (1 << 32) | 2
TREANT = (1 << 32) | 3
LORD = (1 << 32) | 4
SCION = (1 << 32) | 5

ANGLE = 0.8117
UX, UY = math.cos(ANGLE), math.sin(ANGLE)
Z = 266.1


def spot(offset: float, lateral: float = 0.0) -> tuple[float, float]:
    return (mg.CENTRE[0] + UX * offset - UY * lateral, mg.CENTRE[1] + UY * offset + UX * lateral)


BOSS_SPOT = spot(29.0)
TANK_SPOT = spot(46.0)
STACK = spot(14.0)
FLANK = spot(12.0, 24.0)
HUNTER_SPOT = spot(-14.0)
CORPSE = spot(9.0)


def row(guid: int, where: tuple[float, float], target: int = 0, hp: float = 100.0) -> list:
    return [guid, where[0], where[1], Z, 0, hp, 100, target]


def pull(holder: int = HEALER, holder_walks: bool = True, carrier_walks: bool = True,
         tricks_on: int = MT, offtank_at: tuple[float, float] = FLANK, holder_arrives: int = 12000,
         holder_leaves: int = 13000) -> list[dict]:
    records = [
        {"e": "hdr", "v": 19, "ts": 1797766734000, "map": 616, "inst": 2, "diff": 1, "boss": "malygos",
         "bin": 1797766558000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 24, "hardmode": {}, "iccbuffs": 0},
         "roster": [{"g": MT, "n": "Bulwark", "c": 1, "r": "tank", "h": 0},
                    {"g": OT, "n": "Bastion", "c": 2, "r": "tank", "h": 0},
                    {"g": MELEE, "n": "Shiv", "c": 4, "r": "melee", "h": 0},
                    {"g": CASTER, "n": "Frostbolt", "c": 8, "r": "ranged", "h": 0},
                    {"g": HEALER, "n": "Mender", "c": 5, "r": "heal", "h": 0},
                    {"g": HUNTER, "n": "Arrow", "c": 3, "r": "ranged", "h": 0}]},
        {"t": 0, "e": "unit", "g": BOSS, "en": 28859, "n": "Malygos", "b": 1},
        {"t": 0, "e": "unit", "g": SPARK, "en": 30084, "n": "Power Spark"},
        {"t": 0, "e": "spell", "sp": 60072, "n": "Arcane Breath"},
        {"t": 0, "e": "spell", "sp": 61079, "n": "Arcane Breath"},
        {"t": 0, "e": "pull", "boss": "malygos", "src": "bossstate"},
    ]
    for t in range(0, 31000, 1000):
        victim = holder if 10000 <= t <= holder_leaves else MT
        hp = 100.0 if t < 2000 else 99.0 - t / 1000
        holder_spot = FLANK if holder_walks and holder_arrives <= t <= holder_leaves else STACK
        carrier_spot = FLANK if carrier_walks and 18000 <= t <= 21000 else STACK
        units = [
            row(BOSS, BOSS_SPOT, victim, hp),
            row(MT, TANK_SPOT, BOSS),
            row(OT, offtank_at, BOSS),
            row(MELEE, holder_spot if holder == MELEE else (CORPSE if 6000 <= t <= 12000 else STACK), BOSS),
            row(CASTER, carrier_spot if 16000 <= t else (CORPSE if 6000 <= t <= 12000 else STACK), BOSS),
            row(HEALER, holder_spot if holder == HEALER else STACK),
            row(HUNTER, HUNTER_SPOT, BOSS),
        ]
        spark_spot = CORPSE if t >= 6000 else (CORPSE[0] + 60.0 - 10.0 * t / 1000, CORPSE[1])
        units.append(row(SPARK, spark_spot))
        records.append({"t": t, "e": "snap", "u": units})
    records += [
        {"t": 5500, "e": "cast", "s": MELEE, "sp": 49576, "tgt": SPARK},
        {"t": 7000, "e": "aura", "d": MELEE, "s": SPARK, "sp": 55849, "dur": 1500},
        {"t": 7000, "e": "aura", "d": CASTER, "s": SPARK, "sp": 55849, "dur": 1500},
        {"t": 8000, "e": "note", "g": CASTER, "k": "malygos.brake", "txt": "1"},
        {"t": 9500, "e": "note", "g": CASTER, "k": "malygos.brake", "txt": "0"},
        {"t": 9000, "e": "cast", "s": MELEE, "sp": 57934, "tgt": tricks_on},
        {"t": 15000, "e": "cast", "s": BOSS, "sp": 60072, "tgt": MT, "ct": 1000},
        {"t": 16000, "e": "aura", "d": MT, "s": BOSS, "sp": 60072, "dur": 5000, "p": 0},
        {"t": 16000, "e": "aura", "d": CASTER, "s": BOSS, "sp": 60072, "dur": 5000, "p": 0},
        {"t": 21000, "e": "cast", "s": MT, "sp": 61079, "tr": 1},
        {"t": 21000, "e": "cast", "s": CASTER, "sp": 61079, "tr": 1},
        {"t": 21000, "e": "dmg", "s": BOSS, "d": MT, "sp": 61079, "a": 20000, "ok": 0, "hp": 90.0},
        {"t": 21000, "e": "dmg", "s": BOSS, "d": CASTER, "sp": 61079, "a": 20000, "ok": 0, "hp": 90.0},
    ]
    if carrier_walks:
        records.append({"t": 21000, "e": "dmg", "s": BOSS, "d": OT, "sp": 61079, "a": 20000, "ok": 0, "hp": 90.0})
    else:
        records.append({"t": 21000, "e": "dmg", "s": BOSS, "d": HEALER, "sp": 61079, "a": 20000, "ok": 0,
                        "hp": 30.0})
        records.append({"t": 21050, "e": "death", "g": HEALER, "killer": BOSS, "x": STACK[0], "y": STACK[1],
                        "z": Z, "rewind": [[21000, BOSS, 61079, 20000]]})
    records.append({"t": 40000, "e": "end", "out": "wipe"})
    return sorted(records, key=lambda rec: rec.get("t", -1))


def speed_spot(offset: float, lateral: float = 0.0) -> tuple[float, float]:
    bearing = ANGLE + math.pi * 1.25
    ux, uy = math.cos(bearing), math.sin(bearing)
    return (mg.CENTRE[0] + ux * offset - uy * lateral, mg.CENTRE[1] + uy * offset + ux * lateral)


def place(records: list[dict], spots: dict[int, tuple[float, float]]) -> list[dict]:
    for rec in records:
        for unit in rec.get("u", []) if rec["e"] == "snap" else []:
            if unit[0] in spots:
                unit[1:3] = spots[unit[0]]
    return records


def speed_pull(late: int = 200, pools: int = 4, warlocks: int = 3, health: int = 1, burning: int = 1,
               lust_at: int = 23000, extra: tuple = (), back: tuple | None = None, after: int = 20000,
               him: tuple[float, float] | None = None, spark: tuple[float, float] | None = None) -> list[dict]:
    header, *rest = place(pull(offtank_at=speed_spot(0.0, mg.SPEED_FLANK)), {
        BOSS: him or speed_spot(3.0), MT: speed_spot(mg.SPEED_TANK), MELEE: speed_spot(-21.0),
        SPARK: spark or speed_spot(-32.0, 32.0)})
    header["cfg"]["hardmode"] = {"malygos-speed-kill": 1}
    records = [header] + [rec for rec in rest if not (rec["e"] == "cast" and rec.get("sp") == mg.DEATH_GRIP)]
    steps = [(0, "landing hp=100.00"), (2000, "collect hp=99.00"), (20000, "hold hp=55.00"),
             (22000, "release hp=53.10"), (25000, "burn hp=53.00")]
    lines = [(t, MT, "step", text) for t, text in steps if not back or t < back[0]]
    if back:
        lines.append((back[0], MT, "back", back[1]))
    else:
        lines += [
            (3000, MELEE, "grip", f"spark={SPARK} from=31.0 dist=41.0"),
            (4500, CASTER, "hold", f"spark={SPARK} ms=30000 at=spot dist=18.0"),
            (12000, MT, "free", f"spark={SPARK} left=0 why=end dist=18.0"),
            (12000 + late, CASTER, "hold", f"spark={SPARK} ms=30000 at=spot dist=17.8 late={late}"),
            (18000, MT, "free", f"spark={SPARK} left=24000 why=vortex dist=17.8"),
            (19500, CASTER, "hold", f"spark={SPARK} ms=30000 at=spot dist=17.0 late=1500"),
            (22000, MT, "release", f"hp=53.10 held=3 away=0 loose=1 pools=0 warlocks={warlocks} vortex=33000 "
                                  f"kept=0 after={after}"),
            (24000, MT, "kill", f"spark={SPARK} pool=2.0 dist=17.0"),
            (23000, CASTER, "cd", "arcane power"),
            (25000, MT, "burn", f"hp=53.00 pools={pools} after=3000"),
            (26000, MT, "half", f"hp=49.80 pools={pools} burning={burning}"),
            (38000, MT, "adds", f"hp=0.01 health={health} pools={pools} released=1"),
        ]
    lines += list(extra)
    records += [{"t": t, "e": "note", "g": guid, "k": f"malygos.sk.{key}", "txt": text} for t, guid, key, text in lines]
    records.append({"t": lust_at, "e": "cast", "s": HEALER, "sp": 32182})
    return sorted(records, key=lambda rec: rec.get("t", -1))


def load(records: list[dict]) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / "616_2_malygos_1797766734.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def printed(show, *args) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
        show(*args)
    return out.getvalue()


def verdicts(trace: Trace) -> dict[str, str]:
    return {name: verdict for name, _, verdict, _ in mg.guide_rows(trace)}


class Guide(unittest.TestCase):
    def test_a_clean_phase_one_passes_every_check(self):
        self.assertEqual(verdicts(load(pull())), {
            "pool shift": "pass", "off-tank on the flank": "pass", "DPS threat cap": "pass",
            "Tricks on the main tank": "pass", "breath carriers out": "pass", "aggro holders to the flank": "pass",
            "summons for the Lords": "n/a"})

    def test_a_summon_before_the_lords_fails(self):
        def summoned(at: int) -> str:
            records = pull() + [{"t": 0, "e": "unit", "g": LORD, "en": 30245, "n": "Nexus Lord"},
                                {"t": 32000, "e": "snap", "u": [row(LORD, STACK)]},
                                {"t": at, "e": "cast", "s": CASTER, "sp": 33831, "tgt": BOSS}]
            return verdicts(load(sorted(records, key=lambda rec: rec.get("t", -1))))["summons for the Lords"]
        self.assertEqual((summoned(20000), summoned(35000)), ("FAIL", "pass"))

    def test_a_carrier_blowing_up_in_the_stack_fails(self):
        trace = load(pull(carrier_walks=False))
        self.assertEqual(verdicts(trace)["breath carriers out"], "FAIL")
        self.assertIn("blast caught 1 bystander(s), 1 died to it", printed(mg.show_breath, trace))

    def test_a_summon_blowing_up_on_the_raid_fails(self):
        records = pull() + [{"t": 0, "e": "unit", "g": TREANT, "en": 1964, "n": "Treant"},
                            {"t": 21000, "e": "cast", "s": TREANT, "sp": 61079, "tr": 1},
                            {"t": 21000, "e": "dmg", "s": BOSS, "d": HEALER, "sp": 61079, "a": 20000, "ok": 0,
                             "hp": 30.0}]
        trace = load(sorted(records, key=lambda rec: rec.get("t", -1)))
        self.assertEqual(verdicts(trace)["breath carriers out"], "FAIL")
        self.assertIn("summons blew up: Treant", printed(mg.show_breath, trace))

    def test_a_damage_dealer_holding_him_in_the_stack_fails_twice(self):
        found = verdicts(load(pull(holder=MELEE, holder_walks=False)))
        self.assertEqual((found["DPS threat cap"], found["aggro holders to the flank"]), ("FAIL", "FAIL"))

    def test_a_holder_reaching_the_flank_after_five_seconds_fails(self):
        trace = load(pull(holder_arrives=16000, holder_leaves=16000))
        self.assertEqual(verdicts(trace)["aggro holders to the flank"], "FAIL")
        self.assertIn("at the flank +6.0 s", printed(mg.show_aggro, trace))

    def test_tricks_off_the_main_tank_fails(self):
        self.assertEqual(verdicts(load(pull(tricks_on=CASTER)))["Tricks on the main tank"], "FAIL")

    def test_an_off_tank_on_the_stack_fails(self):
        self.assertEqual(verdicts(load(pull(offtank_at=STACK)))["off-tank on the flank"], "FAIL")


class SpeedKill(unittest.TestCase):
    RULES = [name for name, _, _ in mg.SPEED_GUIDE]

    def rules(self, records: list[dict]) -> dict[str, str]:
        found = verdicts(load(records))
        return {name: found[name] for name in self.RULES}

    def failed(self, records: list[dict]) -> set[str]:
        return {name for name, verdict in self.rules(records).items() if verdict != "pass"}

    def test_a_clean_speed_kill_passes_every_check(self):
        self.assertEqual(self.failed(speed_pull()), set())

    def test_the_rules_stay_away_with_the_setting_off(self):
        trace = load(pull())
        self.assertFalse(set(self.RULES) & set(verdicts(trace)))
        self.assertIn("setting off", printed(mg.show_speed, trace))
        self.assertNotIn("speed kill", printed(mg.show_banner, trace))

    def test_the_flank_is_read_from_its_own_places(self):
        found = verdicts(load(speed_pull()))
        self.assertEqual((found["off-tank on the flank"], found["pool shift"]), ("pass", "n/a"))

    def test_the_places_follow_the_main_tank_not_where_he_landed(self):
        for him in (speed_spot(0.0, 9.0), speed_spot(0.0, -9.0), speed_spot(-9.0)):
            self.assertEqual(verdicts(load(speed_pull(him=him)))["off-tank on the flank"], "pass")

    def test_a_grip_across_him_fails(self):
        trace = load(speed_pull(spark=speed_spot(22.0, 22.0)))
        self.assertEqual(verdicts(trace)["grips clear of him"], "FAIL")
        self.assertIn("spark 1 (tank side)", printed(mg.show_speed, trace))

    def test_a_regrip_that_moves_away_is_clear(self):
        self.assertEqual(self.failed(speed_pull(spark=speed_spot(-8.0, 3.0))), set())

    def test_the_five_minute_release_is_named(self):
        trace = load(speed_pull(pools=2, after=300050))
        self.assertEqual(verdicts(trace)["pools at the burn"], "FAIL")
        self.assertIn("with any pools after five minutes", printed(mg.show_speed, trace))

    def test_a_spark_that_reaches_him_fails_only_before_half(self):
        leak = "spark=77 hp=60.00 half={} dist=12.0"
        self.assertEqual(self.failed(speed_pull(extra=((15000, MT, "leak", leak.format(0)),))),
                         {"sparks kept from him"})
        self.assertEqual(self.failed(speed_pull(extra=((27000, MT, "leak", leak.format(1)),))), set())

    def test_a_late_refresh_fails_and_an_end_on_demand_is_not_one(self):
        self.assertEqual(self.failed(speed_pull(late=1700)), {"Banish refreshed in time"})

    def test_a_refresh_that_ended_the_hold_fails(self):
        early = ((21000, MT, "free", f"spark={SPARK} left=28000 why=early dist=17.0"),)
        self.assertEqual(self.failed(speed_pull(extra=early)), {"Banish refreshed in time"})

    def test_three_pools_are_enough_with_two_warlocks(self):
        self.assertEqual(self.failed(speed_pull(pools=3)), {"pools at the burn"})
        self.assertEqual(self.failed(speed_pull(pools=3, warlocks=2)), set())

    def test_cooldowns_before_the_burn_fail(self):
        spent = ((22000, CASTER, "spent", "left=60000 cd=arcane power"),)
        trace = load(speed_pull(extra=spent))
        self.assertEqual(verdicts(trace)["cooldowns in the burn"], "FAIL")
        self.assertIn("Frostbolt: arcane power not ready for another 60000 ms", printed(mg.show_speed, trace))
        self.assertEqual(self.failed(speed_pull(lust_at=4000)), {"cooldowns in the burn"})

    def test_passing_half_before_the_burn_fails(self):
        self.assertEqual(self.failed(speed_pull(burning=0)), {"release before 50%"})

    def test_health_left_at_the_adds_fails(self):
        self.assertEqual(self.failed(speed_pull(health=900000)), {"1 health before phase two"})

    def test_a_raid_that_never_could_is_not_a_failure(self):
        trace = load(speed_pull(back=(1000, "why=knight at=900 hp=99.50")))
        self.assertEqual(set(self.rules(speed_pull(back=(1000, "why=knight at=900 hp=99.50"))).values()), {"n/a"})
        self.assertIn("speed kill on: back to the normal phase one", printed(mg.show_banner, trace))

    def test_a_fall_back_in_the_fight_fails(self):
        found = self.rules(speed_pull(back=(15000, "why=one-warlock at=14000 hp=70.00")))
        self.assertEqual(found.pop("speed kill ran"), "FAIL")
        self.assertEqual(set(found.values()), {"n/a"})

    def test_the_banner_sums_the_speed_kill_up(self):
        self.assertIn("speed kill on: 1 spark(s), 1 banished, 0 reached him; released 0:22.000 at 53.10%; 4 pool(s), "
                      "4 wanted with 3 warlocks; 0.01%, 1 health", printed(mg.show_banner, load(speed_pull())))

    def test_a_spark_spent_for_another_is_named(self):
        swap = ((21000, MT, "free", f"spark={SPARK} left=9000 why=swap dist=17.0"),)
        self.assertEqual(self.failed(speed_pull(extra=swap)), set())
        self.assertIn("1 held spark(s) spent for a loose one: 0:21.000",
                      printed(mg.show_speed, load(speed_pull(extra=swap))))

    def test_a_renewal_that_loses_ground_is_named(self):
        records = speed_pull()
        for rec in records:
            for unit in rec.get("u", []) if rec["e"] == "snap" and rec["t"] > 19000 else []:
                if unit[0] == SPARK:
                    unit[1:3] = speed_spot(-26.0, 26.0)
        self.assertIn("1 renewal(s) ahead of a Vortex, 0 with a new Chains of Ice, 1 lost 4 yd or more: "
                      "0:18.000 8 yd unchained", printed(mg.show_speed, load(records)))
        chained = records + [{"t": 18010, "e": "cast", "s": MELEE, "sp": mg.CHAINS_OF_ICE, "tgt": SPARK}]
        self.assertIn("1 with a new Chains of Ice",
                      printed(mg.show_speed, load(sorted(chained, key=lambda rec: rec.get("t", -1)))))

    def test_a_grip_a_pet_stunned_is_counted(self):
        missed = ((3400, MT, "miss", f"spark={SPARK}"),)
        self.assertIn("1 grip(s), 0 missed, 0 hit by a pet's stun", printed(mg.show_speed, load(speed_pull())))
        for when, hit in ((3500, 1), (4000, 0)):
            records = speed_pull(extra=missed) + [{"t": when, "e": "cast", "s": TREANT, "sp": 47995, "tgt": SPARK}]
            self.assertIn(f"1 grip(s), 1 missed, {hit} hit by a pet's stun",
                          printed(mg.show_speed, load(sorted(records, key=lambda rec: rec.get("t", -1)))))

    def test_a_spark_held_away_at_the_second_landing_is_timed_from_his_landing(self):
        vortexes = tuple((t, MT, "step", text) for t, text in (
            (6000, "vortex hp=93.00"), (7000, "collect hp=92.00"), (13000, "vortex hp=86.00"), (14000, "collect hp=85.00")))
        self.assertIn("second Vortex 0:13.000 at 86.00%, he had stood 3.0 yd from the centre; held away from the pool "
                      "spot at its landing: none", printed(mg.show_speed, load(speed_pull(extra=vortexes))))
        walk = ((13500, CASTER, "hold", f"spark={SPARK} ms=30000 at=walk dist=30.0"),)
        self.assertIn("landing: spark 1, never gripped", printed(mg.show_speed, load(speed_pull(extra=vortexes + walk))))
        grip = ((15500, MELEE, "grip", f"spark={SPARK} from=30.0 dist=30.0"),)
        self.assertIn("landing: spark 1, gripped 13.5 s after he landed",
                      printed(mg.show_speed, load(speed_pull(extra=vortexes + walk + grip))))

    def adds_pull(self, scion_until: int = 60000, in_pools: int = 50000, extra: tuple = ()) -> Trace:
        records = [rec for rec in speed_pull() if rec["e"] != "end"]
        records += [{"t": 0, "e": "unit", "g": LORD, "en": mg.NPC_NEXUS_LORD, "n": "Nexus Lord"},
                    {"t": 0, "e": "unit", "g": SCION, "en": mg.NPC_SCION, "n": "Scion of Eternity"}]
        pools = [(1 << 32) | (20 + index) for index in range(3)]
        records += [{"t": 30000, "e": "aura", "d": CASTER, "s": pool, "sp": mg.POOL_PULSE} for pool in pools]
        records += [{"t": 29000, "e": "aura", "d": CASTER, "s": SPARK, "sp": mg.POOL_PULSE, "r": 1},
                    {"t": in_pools, "e": "aura", "d": CASTER, "s": pools[0], "sp": mg.POOL_PULSE, "r": 1}]
        for t in range(38000, 92000, 1000):
            him = row(BOSS, mg.CENTRE, 0, 1.0)
            him[3] = 261.1 if t >= 80000 else 336.1
            units = [him, row(CASTER, STACK), row(HEALER, STACK)]
            units += [row(LORD, STACK)] if t <= 48000 else []
            units += [row(SCION, STACK)] if t <= scion_until else []
            records.append({"t": t, "e": "snap", "u": units})
        records += list(extra) + [{"t": 90000, "e": "end", "out": "kill"}]
        return load(sorted(records, key=lambda rec: rec.get("t", -1)))

    def test_the_adds_are_read_from_the_moment_he_turns_untouchable(self):
        found = mg.adds_fight(self.adds_pull())
        self.assertEqual((found["lord"], found["add"], found["dead"]), (10000, 22000, []))
        self.assertAlmostEqual(found["pools"], 10 / 27)
        self.assertEqual((found["p3"], found["p3_hp"], found["p3_ms"]), (86000, 1.0, 4000))
        out = printed(mg.show_speed, self.adds_pull())
        self.assertIn("last Nexus Lord +10.0 s, last add +22.0 s; ranged in 3+ pools 37% of +2 to +28 s; 0 ranged", out)
        self.assertIn("phase three 1:26.000 at 1.00%, killed 4.0 s later", out)

    def test_an_add_that_never_died_is_still_up(self):
        self.assertIsNone(mg.adds_fight(self.adds_pull(scion_until=92000))["add"])

    def test_only_ranged_and_healers_lost_early_count(self):
        extra = tuple({"t": t, "e": "death", "g": guid, "killer": SCION, "x": 0, "y": 0, "z": Z,
                       "rewind": [[t, SCION, 63934, 20000]]}
                      for t, guid in ((60000, HEALER), (61000, OT), (89000, CASTER)))
        self.assertEqual([death["g"] for death in mg.adds_fight(self.adds_pull(extra=extra))["dead"]], [HEALER])

    def test_the_section_follows_each_spark(self):
        out = printed(mg.show_speed, load(speed_pull()))
        self.assertIn("spark 1 (pool side): 0:03.000 gripped by Shiv from 31.0 yd, 24 yd clear of him; "
                      "0:04.500 banished by Frostbolt", out)
        self.assertIn("release 0:22.000 at 53.10%: 3 banished on the spot, 0 elsewhere, 1 loose, 0 left banished", out)
        self.assertIn("burn cooldowns: arcane power x1", out)


class Sections(unittest.TestCase):
    def test_banner_names_phase_one(self):
        self.assertIn("phase one 0:02.000-0:40.000", printed(mg.show_banner, load(pull())))

    def test_the_breath_on_the_tank_and_the_health_it_left(self):
        breath = [{"t": 0, "e": "unit", "g": MT, "mhp": 40000},
                  {"t": 16000, "e": "dmg", "s": BOSS, "d": MT, "sp": 60072, "a": 30000, "ok": 0, "hp": 90.0},
                  {"t": 16000, "e": "dmg", "s": BOSS, "d": CASTER, "sp": 60072, "a": 15000, "ok": 0, "hp": 90.0}]
        trace = load(sorted(pull() + breath, key=lambda rec: rec.get("t", -1)))
        row = mg.ahead_row(trace)
        self.assertEqual((row["under"], row["breath_left"], row["bursts"]), ((0, 1), [15.0], []))
        self.assertIn("health an Arcane Breath left a tank: lowest tenth 15%, lowest 15%, under 25% 1 (n 1)",
                      printed(mg.show_ahead, trace))

    def test_aggro_reads_the_walk_to_the_flank(self):
        self.assertIn("0:10.000 Mender (heal) 3.0 s, at the flank +2.0 s", printed(mg.show_aggro, load(pull())))

    def test_sparks_count_the_buffed(self):
        self.assertIn("gripped by Shiv", printed(mg.show_sparks, load(pull())))
        self.assertIn("casters 1/1, melee 0/0 buffed", printed(mg.show_sparks, load(pull())))

    def test_brake_spans(self):
        self.assertIn("Frostbolt (ranged) 1 latch(es), 1.5 s held", printed(mg.show_brake, load(pull())))

    def test_every_section_reads_empty_on_another_boss(self):
        trace = Trace(FULL_V14)
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
            mg.show_banner(trace)
            for _, _, section in mg.SECTIONS:
                section(trace)
        self.assertIn("not a Malygos pull", out.getvalue())


if __name__ == "__main__":
    unittest.main()

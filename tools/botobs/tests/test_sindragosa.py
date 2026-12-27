"""Tests for the Sindragosa reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic 25H boss pull and a 25N drakes pull pin each section. The banner reads a fixed declared
set, so the source can gain or lose keys under it, and the shared v14 fixture shows every section
reads empty on a trace that is not Sindragosa rather than raising.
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
from concurrent.futures import ThreadPoolExecutor
from unittest import mock

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import sindragosa as sg  # noqa: E402
from raidobs import probes  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"

CREATURE = 1 << 32
SINDRAGOSA = CREATURE | 950
TOMB1 = CREATURE | 951
TOMB2 = CREATURE | 952
TOMB3 = CREATURE | 953
TOMB4 = CREATURE | 954
RIMEFANG = CREATURE | 960
SPINESTALKER = CREATURE | 961
BULWARK = 7701  # tank
AEGIS = 7702    # tank
MEND = 7703     # healer
SHIV = 7704     # melee
ARCANE = 7705   # ranged
ARKOS = 7706    # human melee

ROSTER = ((BULWARK, "Bulwark", "tank", 0), (AEGIS, "Aegis", "tank", 0), (MEND, "Mend", "heal", 0),
          (SHIV, "Shiv", "melee", 0), (ARCANE, "Arcane", "ranged", 0), (ARKOS, "Arkos", "melee", 1))
GROVE = 7708

CLASSES = {AEGIS: sg.CLASS_PALADIN, MEND: sg.CLASS_PRIEST}
CLASS_WARRIOR = 1
CLASS_DRUID = 11

BOSS_KEYS = ("sg.phase", "sg.tank", "sg.breath", "sg.swap", "sg.cover", "sg.stand", "sg.cold", "sg.unchained",
             "sg.chilled", "sg.brake", "sg.beacon", "sg.splash", "sg.hide", "sg.bombs", "sg.tombhold", "sg.target",
             "sg.defensive", "sg.humancall", "sg.raidcover", "sg.tick")
DRAKE_KEYS = ("sg.drake.target", "sg.drake.tank", "sg.drake.stand", "sg.drake.air", "sg.drake.brake",
              "sg.drake.dodge", "sg.drake.defensive", "sg.drake.humancall")
NEITHER_KEYS = ("sg.gauntlet.target", "sg.gauntlet.taunt", "sg.gauntlet.dodge", "sg.group", "sg.tomb",
                "sg.freedfallback", "sg.flaredblue")
DECLARED = {key: (probes.HOLDER, "ICCHelpers_Sindragosa.cpp:1") for key in BOSS_KEYS + DRAKE_KEYS + NEITHER_KEYS}


def note(when: int, guid: int, key: str, value: str) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": value}


def counter(guid: int) -> int:
    """The guid counter a probe value names a unit by."""
    return guid & 0xFFFFFFFF


def aura(when: int, guid: int, spell: int, stacks: int = 1, removed: int = 0) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": SINDRAGOSA, "sp": spell, "r": removed, "st": stacks}


def dmg(when: int, guid: int, spell: int, source: int = SINDRAGOSA) -> dict:
    return {"t": when, "e": "dmg", "s": source, "d": guid, "sp": spell, "a": 10000}


def cast(when: int, source: int, spell: int, cast_ms: int = 0, target: int | None = None) -> dict:
    rec = {"t": when, "e": "cast", "s": source, "sp": spell, "tgt": target or source}
    if cast_ms:
        rec["ct"] = cast_ms
    return rec


def cheat(when: int, guid: int, key: str, uses: int, target: int | None = None) -> dict:
    rec = {"t": when, "e": "cheat", "g": guid, "k": key, "n": uses}
    if target:
        rec["tgt"] = target
    return rec


def opening(diff: int, src: str) -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1789800000000, "map": 631, "inst": 5, "diff": diff, "boss": "sindragosa",
         "bin": 1789799000000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 2, "iccbuffs": 1},
         "roster": [{"g": guid, "n": name, "r": role, "c": CLASSES.get(guid, CLASS_WARRIOR), "h": human}
                    for guid, name, role, human in ROSTER]},
        {"t": 0, "e": "pull", "boss": "sindragosa", "src": src},
        {"t": 1, "e": "spell", "sp": 871, "n": "Shield Wall"},
    ]


def boss_pull() -> list[dict]:
    return [
        *opening(3, "bossstate"),
        {"t": 1, "e": "unit", "g": SINDRAGOSA, "en": 36853, "n": "Sindragosa", "lvl": 83, "b": 1},
        *({"t": 1, "e": "unit", "g": tomb, "en": 36980, "n": "Ice Tomb"} for tomb in (TOMB1, TOMB2, TOMB3)),
        note(100, BULWARK, "sg.phase", "ground"),
        note(110, MEND, "sg.phase", "ground"),
        note(50000, BULWARK, "sg.phase", "air"),
        note(50100, MEND, "sg.phase", "air"),
        note(92000, BULWARK, "sg.phase", "ground"),
        note(200000, BULWARK, "sg.phase", "last"),
        # Tanks: Aegis walks in 12 s after the third breath, taunts at 16 s, and the roles flip.
        note(50, BULWARK, "sg.tank", "1"),
        note(50, AEGIS, "sg.tank", "2"),
        note(216000, AEGIS, "sg.tank", "1"),
        note(216000, BULWARK, "sg.tank", "2"),
        note(10, BULWARK, "sg.breath", "0"),
        cast(8500, SINDRAGOSA, 71058, 1500, BULWARK),
        note(10000, BULWARK, "sg.breath", "1"),
        cast(30500, SINDRAGOSA, 71058, 1500, BULWARK),
        note(32000, SHIV, "sg.breath", "2"),
        cast(198500, SINDRAGOSA, 73064, 1500, BULWARK),
        note(200000, BULWARK, "sg.breath", "3"),
        note(212000, AEGIS, "sg.swap", "walk"),
        note(216000, AEGIS, "sg.swap", "taunt"),
        note(217000, AEGIS, "sg.swap", "none"),
        # Bulwark's swap back misses, so Mend puts an external on Aegis before the breath.
        note(232000, BULWARK, "sg.swap", "walk"),
        note(236000, BULWARK, "sg.swap", "taunt"),
        note(237000, BULWARK, "sg.swap", "missed"),
        note(238000, MEND, "sg.cover", "pain suppression"),
        note(239000, MEND, "sg.cover", "none"),
        note(240000, BULWARK, "sg.swap", "none"),
        note(60, AEGIS, "sg.brake", "1"),
        note(15000, AEGIS, "sg.brake", "0"),
        note(40000, SHIV, "sg.brake", "1"),
        note(42000, SHIV, "sg.brake", "0"),
        note(45000, SHIV, "sg.brake", "1"),
        note(46500, SHIV, "sg.brake", "0"),
        note(198000, BULWARK, "sg.defensive", "shield wall"),
        note(198000, BULWARK, "sg.humancall", "Shield Wall"),
        cast(199000, BULWARK, 871),
        note(201000, BULWARK, "sg.defensive", "idle"),
        # Stands: Arcane leaves its stand for the air phase, the tanks trade theirs at the swap.
        note(120, BULWARK, "sg.stand", "T"),
        note(120, AEGIS, "sg.stand", "M"),
        note(120, SHIV, "sg.stand", "M"),
        note(120, ARCANE, "sg.stand", "S"),
        note(120, MEND, "sg.stand", "S"),
        note(50000, ARCANE, "sg.stand", "none"),
        note(92500, ARCANE, "sg.stand", "S"),
        # Mend's walk to the stage would cut past a beacon spot, so it waits.
        note(56200, MEND, "sg.stand", "wait"),
        note(63000, MEND, "sg.stand", "none"),
        note(216500, BULWARK, "sg.stand", "M"),
        note(216500, AEGIS, "sg.stand", "T"),
        # One Blistering Cold: three bots run, the human stays and is hit.
        cast(100000, SINDRAGOSA, 71049, 5000),
        note(100200, BULWARK, "sg.cold", "tout"),
        note(100200, SHIV, "sg.cold", "escape 2"),
        note(100200, MEND, "sg.cold", "escape 2"),
        note(104000, SHIV, "sg.cold", "none"),
        dmg(105000, ARKOS, 71049),
        note(105500, BULWARK, "sg.cold", "none"),
        note(105500, MEND, "sg.cold", "none"),
        # Unchained Magic on Mend and Arcane; Mend's Backlash splashes Shiv, who carries nothing.
        aura(12000, MEND, 69762),
        aura(12000, ARCANE, 69762),
        note(12500, ARCANE, "sg.unchained", "spot 4"),
        aura(13000, MEND, 69766, 1),
        aura(14000, MEND, 69766, 3),
        aura(14000, ARCANE, 69766, 2),
        note(14100, MEND, "sg.unchained", "spot 1 hold"),
        note(14600, MEND, "sg.unchained", "spot 1"),
        aura(15000, MEND, 69766, 4),
        aura(20000, MEND, 69766, removed=1),
        dmg(20000, MEND, 71046),
        dmg(20000, SHIV, 71046),
        note(21000, MEND, "sg.unchained", "none"),
        aura(42000, MEND, 69762, removed=1),
        aura(42000, ARCANE, 69762, removed=1),
        note(47500, ARCANE, "sg.unchained", "none"),
        # Chilled to the Bone: Shiv stops at 6, the human never does.
        aura(30000, SHIV, 70106, 3),
        aura(30000, ARKOS, 70106, 8),
        aura(33000, SHIV, 70106, 6),
        note(33100, SHIV, "sg.chilled", "stop"),
        aura(35000, SHIV, 70106, 7),
        note(43000, SHIV, "sg.chilled", "none"),
        # The air phase: two beacons, a splash dodge, two bombs, the tombs held from the first.
        note(50000, BULWARK, "sg.bombs", "0"),
        note(50000, BULWARK, "sg.tombhold", "0"),
        note(56000, SHIV, "sg.beacon", "1"),
        note(56000, ARCANE, "sg.beacon", "2"),
        note(56500, MEND, "sg.splash", "dodge"),
        note(58000, MEND, "sg.splash", "none"),
        # A sweep that found no clear spot is no dodge.
        note(56600, BULWARK, "sg.splash", "blocked"),
        note(57600, BULWARK, "sg.splash", "none"),
        note(63000, MEND, "sg.bombs", "1"),
        note(63000, BULWARK, "sg.tombhold", "1"),
        note(63500, MEND, "sg.hide", f"bomb {counter(TOMB1)}"),
        note(63600, BULWARK, "sg.hide", f"bomb {counter(TOMB1)}"),
        note(64000, SHIV, "sg.beacon", "0"),
        note(64000, ARCANE, "sg.beacon", "0"),
        note(68000, MEND, "sg.hide", "none"),
        note(68000, BULWARK, "sg.hide", "none"),
        note(69000, MEND, "sg.bombs", "2"),
        note(69500, MEND, "sg.hide", f"bomb {counter(TOMB2)}"),
        note(74000, MEND, "sg.hide", "none"),
        note(88000, BULWARK, "sg.tombhold", "0"),
        aura(57000, SHIV, sg.ICE_TOMB),
        snap(80000, [TOMB1, 4426.0, 2471.57, 203.4, 0.0, 20.4]),
        snap(85000, [TOMB2, 4426.0, 2497.57, 203.4, 0.0, 63.2]),
        dmg(88500, SHIV, sg.ASPHYXIATION),
        dmg(89500, SHIV, sg.ASPHYXIATION),
        aura(90000, SHIV, sg.ICE_TOMB, removed=1),
        note(54000, MEND, "sg.raidcover", "1"),
        note(57000, MEND, "sg.raidcover", "0"),
        # The last phase: two beacons, Shiv hides from Mystic Buffet once.
        note(206000, BULWARK, "sg.tick", "1"),
        aura(206000, SHIV, 72530, 3),
        aura(206000, ARCANE, 72530, 2),
        note(206500, SHIV, "sg.hide", f"buffet {counter(TOMB3)}"),
        note(207000, MEND, "sg.beacon", "7"),
        aura(212000, SHIV, 72530, 4),
        note(214000, MEND, "sg.beacon", "0"),
        note(214500, SHIV, "sg.hide", "none"),
        note(226000, ARCANE, "sg.beacon", "7"),
        note(233000, ARCANE, "sg.beacon", "0"),
        # Targets: Shiv is held off while chilled, Arcane breaks two tombs.
        note(60, BULWARK, "sg.target", "boss"),
        note(60, SHIV, "sg.target", "boss"),
        note(33100, SHIV, "sg.target", "chilled"),
        note(43000, SHIV, "sg.target", "boss"),
        note(64000, ARCANE, "sg.target", f"tomb {counter(TOMB1)}"),
        note(80000, ARCANE, "sg.target", f"tomb {counter(TOMB2)}"),
        cheat(61000, BULWARK, "sg.heroicbuff", 4, ARKOS),
        cheat(120000, BULWARK, "lk.hoj", 1, TOMB1),
        {"t": 300000, "e": "end", "out": "kill"},
    ]


def fourth_pull() -> list[dict]:
    def tombs(when: int, *health: float) -> dict:
        return snap(when, *([tomb, 4426.0, 2471.57, 203.4, 0.0, hp]
                            for tomb, hp in zip((TOMB1, TOMB2, TOMB3), health)))

    return boss_pull() + [
        note(75000, MEND, "sg.bombs", "3"),
        note(81000, MEND, "sg.bombs", "4"),
        tombs(60000, 90, 95, 80),
        tombs(81000, 50, 70, 45),
        snap(84000, [TOMB3, 4439.0, 2471.57, 203.4, 0.0, 5]),
        snap(299800, [TOMB1, 4426.0, 2471.57, 203.4, 0.0, 30]),
    ]


def drakes_pull() -> list[dict]:
    return [
        *opening(1, "mark"),
        {"t": 1, "e": "unit", "g": RIMEFANG, "en": 37533, "n": "Rimefang", "lvl": 83},
        {"t": 1, "e": "unit", "g": SPINESTALKER, "en": 37534, "n": "Spinestalker", "lvl": 83},
        note(100, BULWARK, "sg.drake.tank", "1"),
        note(100, AEGIS, "sg.drake.tank", "2"),
        note(100, BULWARK, "sg.drake.target", "owned rimefang"),
        note(100, SHIV, "sg.drake.target", "rimefang"),
        note(100, BULWARK, "sg.drake.air", "0"),
        note(150, SHIV, "sg.drake.stand", "melee rimefang"),
        note(150, MEND, "sg.drake.stand", "ranged rimefang"),
        note(20000, BULWARK, "sg.drake.defensive", "shield wall"),
        cast(20500, BULWARK, 871),
        note(24000, BULWARK, "sg.drake.defensive", "idle"),
        note(25000, BULWARK, "sg.drake.humancall", "Shield Wall"),
        # Rimefang takes off: Shiv is braked and off its stand, then dodges a blast and a puddle.
        note(30000, BULWARK, "sg.drake.air", "1"),
        note(30500, SHIV, "sg.drake.stand", "none"),
        note(31000, SHIV, "sg.drake.brake", "1"),
        note(31000, SHIV, "sg.drake.target", "brake"),
        note(32000, SHIV, "sg.drake.dodge", "blast"),
        note(33500, SHIV, "sg.drake.dodge", "none"),
        dmg(34000, SHIV, 71377, RIMEFANG),
        note(36000, SHIV, "sg.drake.brake", "0"),
        note(36000, SHIV, "sg.drake.target", "rimefang"),
        note(38000, SHIV, "sg.drake.dodge", "puddle"),
        note(39000, SHIV, "sg.drake.dodge", "none"),
        note(40000, MEND, "sg.drake.dodge", "puddle"),
        note(41000, MEND, "sg.drake.dodge", "none"),
        # The puddle stays on Mend's stand, which moves off it.
        note(41000, MEND, "sg.drake.stand", "ranged rimefang alt"),
        dmg(42000, ARCANE, 71381, RIMEFANG),
        dmg(43000, ARCANE, 71381, RIMEFANG),
        note(45000, AEGIS, "sg.drake.air", "0"),
        note(45500, SHIV, "sg.drake.stand", "melee rimefang"),
        note(60000, SHIV, "sg.drake.stand", "melee spinestalker"),
        note(70000, SHIV, "sg.drake.target", "spinestalker"),
        {"t": 90000, "e": "end", "out": "kill"},
    ]


LAND = (4419.19, 2484.57)
HOLD = (4426.0, 2484.57)
FACING = math.pi / 2
EAST = 3 * math.pi / 2
PAIR_SPOTS = ((4426.0, 2479.57), (4426.0, 2482.57), (4438.0, 2487.57), (4438.0, 2490.57), (4438.0, 2471.57),
              (4438.0, 2474.57))
AIR_TOMBS = tuple(CREATURE | (970 + index) for index in range(6))


def spot(deg: float, yards: float) -> tuple[float, float]:
    return LAND[0] + yards * math.cos(math.radians(deg)), LAND[1] + yards * math.sin(math.radians(deg))


def row(guid: int, where: tuple[float, float], facing: float = 0.0, hp: float = 100, victim: int = 0) -> list:
    return [guid, where[0], where[1], 203.4, facing, hp, 100, victim, 0, 0, 0, 0, 0, 100]


def snap(when: int, *rows: list) -> dict:
    return {"t": when, "e": "snap", "u": list(rows)}


def her(when: int, where: tuple[float, float] = LAND) -> dict:
    return snap(when, row(SINDRAGOSA, where, FACING))


def guide_pull() -> list[dict]:
    behind, ahead = spot(193, 17), spot(150, 17)
    return [
        *opening(3, "bossstate"),
        {"t": 1, "e": "unit", "g": SINDRAGOSA, "en": 36853, "n": "Sindragosa", "lvl": 83, "b": 1},
        *({"t": 1, "e": "unit", "g": tomb, "en": 36980, "n": "Ice Tomb"} for tomb in (TOMB1, TOMB2, TOMB3)),
        *({"t": 1, "e": "spell", "sp": spell, "n": name}
          for spell, name in ((12472, "Icy Veins"), (12292, "Death Wish"), (31884, "Avenging Wrath"))),
        note(100, BULWARK, "sg.phase", "ground"),
        note(50000, BULWARK, "sg.phase", "air"),
        note(92000, BULWARK, "sg.phase", "ground"),
        note(200000, BULWARK, "sg.phase", "last"),
        note(50, BULWARK, "sg.tank", "1"),
        note(50, AEGIS, "sg.tank", "2"),
        note(240000, BULWARK, "sg.tank", "2"),
        note(240000, AEGIS, "sg.tank", "1"),
        *(snap(when, row(SINDRAGOSA, LAND, FACING, victim=BULWARK if when >= 2000 else SHIV),
               row(SHIV, ahead if when == 5000 else behind), row(ARKOS, ahead))
          for when in range(1000, 11000, 1000)),
        her(12000, HOLD),
        snap(60000, row(SINDRAGOSA, LAND, FACING, hp=99.5)),
        her(98000, HOLD),
        aura(120000, SHIV, 69762),
        aura(125000, SHIV, 69766, 3),
        aura(150000, SHIV, 69762, removed=1),
        note(103000, SHIV, "sg.boost", "cold"),
        cast(103100, SHIV, sg.NITRO_BOOSTS),
        note(104000, SHIV, "sg.boost", "none"),
        cast(130000, ARCANE, sg.NITRO_BOOSTS),
        cast(100000, SINDRAGOSA, 71049, 5000),
        her(100000),
        snap(105000, row(SINDRAGOSA, LAND, FACING), row(BULWARK, spot(90, 27))),
        her(106000, spot(0, 1)),
        dmg(105000, SHIV, 71049),
        dmg(105000, ARKOS, 71049),
        cast(250000, SINDRAGOSA, 71049, 5000),
        her(250000),
        snap(255000, row(SINDRAGOSA, LAND, FACING), row(AEGIS, spot(90, 26))),
        cast(253000, MEND, 31821),
        note(252000, MEND, "sg.raidcover", "1"),
        note(255000, MEND, "sg.raidcover", "0"),
        aura(30000, SHIV, 70106, 7),
        aura(195000, SHIV, 70106, 1),
        aura(230000, SHIV, 70106, 6),
        aura(210000, ARCANE, 69762),
        aura(215000, ARCANE, 69766, 1),
        dmg(220000, ARCANE, 71046),
        aura(240000, ARCANE, 69762, removed=1),
        aura(50000, SHIV, 70126),
        note(54500, MEND, "sg.raidcover", "1"),
        cast(55500, MEND, 31821),
        note(57000, MEND, "sg.raidcover", "0"),
        aura(57000, SHIV, 70157),
        aura(57000, ARCANE, 70157),
        snap(58000, row(TOMB1, spot(140, 31))),
        dmg(80000, ARCANE, 71665),
        cast(203000, SHIV, 2825),
        aura(203000, MEND, 70126),
        note(203200, MEND, "sg.beacon", "7"),
        note(207500, AEGIS, "sg.raidcover", "2"),
        note(207500, MEND, "sg.raidcover", "4"),
        cast(208500, AEGIS, 64205),
        cast(209000, MEND, 64843),
        note(210000, AEGIS, "sg.raidcover", "0"),
        note(210000, MEND, "sg.raidcover", "0"),
        aura(210000, MEND, 70157),
        note(210000, MEND, "sg.beacon", "0"),
        snap(210000, row(TOMB2, spot(140, 31))),
        aura(223000, ARCANE, 70126),
        note(227500, MEND, "sg.raidcover", "4"),
        snap(229000, row(TOMB2, spot(140, 31), hp=25)),
        note(230000, MEND, "sg.raidcover", "0"),
        aura(230000, ARCANE, 70157),
        snap(230000, row(TOMB2, spot(140, 31), hp=25), row(TOMB3, spot(215, 31))),
        aura(211000, MEND, 72530, 1),
        note(212000, MEND, "sg.hide", f"buffet {counter(TOMB2)}"),
        note(220000, MEND, "sg.hide", "none"),
        aura(220000, SHIV, 72530, 4),
        aura(221000, ARCANE, 72530, 2),
        aura(235000, BULWARK, 72530, 5),
        cast(230000, BULWARK, 871),
        cast(236000, SINDRAGOSA, 73064, 1500, BULWARK),
        dmg(237600, BULWARK, 73064),
        cast(258000, SINDRAGOSA, 73064, 1500, AEGIS),
        dmg(259600, AEGIS, 73064),
        cast(20000, SINDRAGOSA, sg.TAIL_SMASH, 1000),
        dmg(21000, SHIV, sg.TAIL_SMASH),
        cast(1000, MEND, 31884),
        cast(150000, ARCANE, 12472),
        {"t": 150500, "e": "cast", "s": SHIV, "sp": 12292, "tgt": SHIV, "tr": 1},
        cast(205000, SHIV, 12292),
        {"t": 300000, "e": "end", "out": "kill"},
    ]


def melee_pull(picked: bool, behind: tuple[float, float] = (HOLD[0] - 4.0, HOLD[1] - 13.0)) -> list[dict]:
    ahead = (HOLD[0] + 13.0, HOLD[1] - 5.0)
    records = [
        *opening(3, "bossstate"),
        {"t": 1, "e": "unit", "g": SINDRAGOSA, "en": 36853, "n": "Sindragosa", "lvl": 83, "b": 1},
        *({"t": 1, "e": "unit", "g": tomb, "en": 36980, "n": "Ice Tomb"} for tomb in (TOMB1, TOMB2)),
        note(100, BULWARK, "sg.phase", "ground"),
        note(50000, BULWARK, "sg.phase", "air"),
        note(92000, BULWARK, "sg.phase", "ground"),
        aura(80000, ARCANE, 70157),
        aura(96000, ARCANE, 70157, removed=1),
        snap(80000, row(TOMB1, behind), row(TOMB2, ahead)),
        snap(92000, row(SINDRAGOSA, HOLD), row(SHIV, spot(257, 17)), row(TOMB1, behind, hp=40),
             row(TOMB2, ahead, hp=40)),
        snap(94000, row(SINDRAGOSA, HOLD), row(SHIV, behind), row(TOMB1, behind, hp=30), row(TOMB2, ahead, hp=30)),
    ]
    if picked:
        records.append(note(93000, SHIV, "sg.target", f"melee {counter(TOMB1)}"))
    return records + [{"t": 120000, "e": "end", "out": "wipe"}]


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


def banner(records: list[dict], declared: dict = DECLARED) -> str:
    with mock.patch.object(probes, "declared_keys", return_value=declared):
        return printed(sg.show_banner, load(records))


class Phases(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(sg.show_phases, load(boss_pull())), (
            "PHASES\n"
            "  sg.phase, each step from the first bot to note it\n"
            "\n"
            "         from       held  phase\n"
            "     0:00.100   0:49.900  ground\n"
            "     0:50.000   0:42.000  air\n"
            "     1:32.000   1:48.000  ground\n"
            "     3:20.000   1:40.000  last\n"))


class Tanks(unittest.TestCase):
    def test_breaths_count_each_rise(self):
        self.assertEqual(sg.breaths(load(boss_pull())), 3)

    def test_section(self):
        self.assertEqual(printed(sg.show_tanks, load(boss_pull())), (
            "TANKS\n"
            "  sg.tank per tank: its role, from when\n"
            "    Aegis  free 0:00.050, holder 3:36.000\n"
            "    Bulwark  holder 0:00.050, free 3:36.000\n"
            "  sg.breath counted 3 breath(s), her Frost Breath casts 3\n"
            "  sg.swap per bot: each step, from when\n"
            "    Aegis  walk 3:32.000 -> taunt 3:36.000\n"
            "    Bulwark  walk 3:52.000 -> taunt 3:56.000 -> missed 3:57.000\n"
            "  sg.cover per healer: each external it owed the holder, from when\n"
            "    Mend  pain suppression 3:58.000\n"
            "  sg.brake per bot: times braked, time held\n"
            "    Aegis  1, 0:14.940\n"
            "    Shiv  2, 0:03.500\n"
            "  sg.defensive, each window: the tank, how long, what it offered and cast\n"
            "    3:18.000  Bulwark     0:03.000  offered shield wall; cast Shield Wall +1.0s\n"
            "  calls to a human tank  Shield Wall 3:18.000\n"))


class Stands(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(sg.show_stands, load(boss_pull())), (
            "STANDS\n"
            "  per bot: the stands sg.stand held in order (moves between two)\n"
            "\n"
            "    Aegis  M/T (moved 1)\n"
            "    Arcane  S (moved 0)\n"
            "    Bulwark  T/M (moved 1)\n"
            "    Mend  S/wait (moved 1)\n"
            "    Shiv  M (moved 0)\n"))

    @staticmethod
    def move(when: int, guid: int, by: str, ok: int) -> dict:
        return {"t": when, "e": "move", "g": guid, "k": "point", "x": 0.0, "y": 0.0, "z": 203.0, "ok": ok,
                "r": "" if ok else "wait", "by": by}

    def test_gate_lines_count_only_her_walks_held_by_another(self):
        stand, unchained = "icc sindragosa stand", "icc sindragosa unchained"
        trace = load(boss_pull() + [
            self.move(60000, MEND, stand, 1),
            self.move(60100, MEND, unchained, 0),
            self.move(60600, MEND, unchained, 0),
            self.move(61500, MEND, unchained, 1),
            self.move(62000, MEND, stand, 0),
            self.move(62300, MEND, stand, 1),
            self.move(63000, SHIV, "reach melee", 1),
            self.move(63100, SHIV, stand, 0),
            self.move(63200, SHIV, stand, 1),
            self.move(64000, ARCANE, stand, 1),
            self.move(64100, ARCANE, stand, 0),
        ])
        self.assertEqual(sg.gated_walks(trace), {(unchained, stand): [2, 1400, 1], (stand, unchained): [1, 300, 0]})
        self.assertTrue(printed(sg.show_stands, trace).endswith(
            "\n  walks the move gate held behind another of her walks' move: refusals, held, held 1 s or more\n"
            "    unchained after stand  2, 0:01.400, 1\n"
            "    stand after unchained  1, 0:00.300, 0\n"))

    def test_a_gate_hold_ends_at_the_next_move_of_any_walk(self):
        stand, unchained = "icc sindragosa stand", "icc sindragosa unchained"
        trace = load(boss_pull() + [
            self.move(60000, MEND, stand, 1),
            self.move(60100, MEND, unchained, 0),
            self.move(60900, MEND, "icc sindragosa frost beacon", 1),
            self.move(90000, MEND, unchained, 1),
        ])
        self.assertEqual(sg.gated_walks(trace), {(unchained, stand): [1, 800, 0]})


class Cold(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(sg.show_cold, load(boss_pull())), (
            "COLD\n"
            "  1 Blistering Cold cast(s): the runs sg.cold noted, the players it hit\n"
            "\n"
            "     1:40.000  Bulwark tout, Mend escape 2, Shiv escape 2  hit Arkos human 1\n"))


class Unchained(unittest.TestCase):
    def test_rows_read_rules_and_peak(self):
        rows = sg.unchained_rows(load(boss_pull()))
        self.assertEqual([(row["carrier"], row["rules"], row["peak"]) for row in rows],
                         [(MEND, ["spot 1 hold", "spot 1"], 4), (ARCANE, ["spot 4"], 2)])

    def test_section(self):
        self.assertEqual(printed(sg.show_unchained, load(boss_pull())), (
            "UNCHAINED\n"
            "  2 Unchained Magic window(s): the carrier, the rules sg.unchained noted, peak Instability\n"
            "\n"
            "     0:12.000   0:30.000  Mend  spot 1 hold -> spot 1  peak 4\n"
            "     0:12.000   0:30.000  Arcane  spot 4  peak 2\n"
            "  Backlash hits on non-carriers: Shiv 1\n"
            "  by where the carrier stood: at its place 1\n"
            "    ground, heal at 1: 1 over 0-0 yd, melee on M 1\n"))

    def test_sources_split_air_re_picked_and_unmatched_hits(self):
        records = boss_pull() + [
            note(17000, MEND, "sg.unchained", "spot 7"),
            aura(18000, MEND, 69766, removed=1),
            dmg(18000, SHIV, 71046),
            dmg(19000, SHIV, 71046),
            dmg(60000, SHIV, 71046),
        ]
        sources = sg.backlash_sources(load(records), sg.unchained_rows(load(records)))
        self.assertEqual(sources, {"re-picked": 2, "unknown": 1, "air": 1})

    def test_an_air_hit_on_a_bot_walking_to_the_stage_is_split_out(self):
        records = boss_pull() + [note(51000, ARCANE, "sg.stand", "stage"), note(55000, ARCANE, "sg.stand", "none"),
                                 dmg(52000, ARCANE, 71046), dmg(56000, ARCANE, 71046)]
        sources = sg.backlash_sources(load(records), sg.unchained_rows(load(records)))
        self.assertEqual(sources, {"stage walk": 1, "air": 1, "node": 1})

    def test_a_carrier_letting_instability_run_out_where_it_stood_is_its_own_source(self):
        records = [rec for rec in boss_pull() if not (rec.get("k") == "sg.unchained" and rec["g"] == MEND)]
        records.append(note(14100, MEND, "sg.unchained", "spot park hold"))
        sources = sg.backlash_sources(load(records), sg.unchained_rows(load(records)))
        self.assertEqual(sources, {"park": 1})

    def test_splash_rows_name_the_carriers_place_and_the_yards(self):
        records = boss_pull() + [snap(19900, row(MEND, spot(0, 30)), row(SHIV, spot(0, 13)))]
        self.assertEqual(sg.splash_rows(load(records)), [sg.Splash("ground", "1", "heal", "melee", "M", 17.0)])


class Chilled(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(sg.show_chilled, load(boss_pull())), (
            "CHILLED\n"
            "  per player: sg.chilled stops, peak Chilled to the Bone stacks\n"
            "\n"
            "    Arkos human  stops 0  peak 8\n"
            "    Shiv  stops 1  peak 7\n"))


class Hits(unittest.TestCase):
    def test_section(self):
        records = guide_pull() + [
            snap(20500, row(SINDRAGOSA, LAND, FACING), row(SHIV, spot(250, 15)), row(ARCANE, spot(80, 10))),
            note(15000, SHIV, "sg.stand", "M"),
            note(15000, ARCANE, "sg.stand", "S"),
            note(28000, ARCANE, "sg.cold", "escape 1"),
            dmg(30000, ARCANE, sg.CLEAVE),
            dmg(30000, BULWARK, sg.CLEAVE),
        ]
        self.assertEqual(printed(sg.show_hits, load(records)), (
            "HITS\n"
            "  per hit on a non-tank bot: phase, its bearing off her facing and range, its range to the Tail Smash "
            "point 20 yd behind her, then its sg.stand, sg.cold, sg.unchained, sg.hide notes and those 3 s before\n"
            "\n"
            "    0:21.000  tail   ground Shiv  +160 deg 15.0 yd  tail  7.8 yd  stand M | stand M\n"
            "    0:30.000  cleave ground Arcane   -10 deg 10.0 yd  tail 29.9 yd  stand S, cold escape 1 | stand S\n"
            "\n"
            "  by spell and sg.stand: cleave at S 1, tail at M 1\n"))


class Tail(unittest.TestCase):
    def test_section(self):
        records = guide_pull() + [
            snap(18000, row(SINDRAGOSA, LAND, 0.0), row(BULWARK, spot(0, 3))),
            snap(21000, row(SINDRAGOSA, LAND, FACING), row(BULWARK, spot(0, 2))),
            cast(241000, SINDRAGOSA, sg.TAIL_SMASH, 1000),
            snap(241500, row(SINDRAGOSA, LAND, FACING), row(AEGIS, spot(90, 12))),
        ]
        self.assertEqual(printed(sg.show_tail, load(records)), (
            "TAIL\n"
            "  per Tail Smash: phase, her spot at the hit, her turn from 2 s before the cast to the hit, her holder's "
            "nearest range over that span (new: a holder change within 4 s), its hits on bots\n"
            "\n"
            "    0:20.000  ground (4419.2, 2484.6)  turn  90 deg  Bulwark  2.0 yd  hits 1: Shiv\n"
            "    4:01.000  last   (4419.2, 2484.6)  turn   0 deg  Aegis 12.0 yd new  hits 0: -\n"
            "\n"
            "  holder within 5 yd: 1 cast(s), 1 hit(s); farther or none: 1 cast(s), 0 hit(s)\n"))


class Air(unittest.TestCase):
    def test_hides_count_until_the_next_bomb(self):
        rows = sg.air_rows(load(boss_pull()))
        self.assertEqual([row["bombs"] for row in rows], [[(1, 63000, 2, 1), (2, 69000, 1, 1)]])

    def test_section(self):
        self.assertEqual(printed(sg.show_air, load(boss_pull())), (
            "AIR\n"
            "  1 air phase(s): beacon spots, beacon dodges, bombs and the hides behind tombs, tomb hold, tomb health "
            "when the hold ends, how long after the release each tomb went, prisoners with their tomb and its health "
            "at the 4th marker, bomb deaths, walks and tomb wear up to the 4th blast\n"
            "\n"
            "  0:50.000  held 0:42.000\n"
            "    beacons  Shiv 1, Arcane 2\n"
            "    beacon dodges  Mend 1\n"
            "    bomb 1  1:03.000  hides 2, tombs 1\n"
            "    bomb 2  1:09.000  hides 1, tombs 1\n"
            "    tombs held  1:03.000 for 0:25.000\n"
            "    tomb health  951 20%, 952 63%\n"
            "    released 1:28.000  no tomb standing\n"
            "    prisoner Shiv  0:57.000 to 1:30.000  Asphyxiation 2\n"
            "    landing  0 prisoner(s) still tombed, out none; melee tombs 0, melee DPS on them 0 of 0\n"))

    def test_landing_counts_prisoners_left_and_melee_on_melee_tombs(self):
        self.assertIn("    landing  1 prisoner(s) still tombed, out +4.0s; melee tombs 1, melee DPS on them 1 of 1\n",
                      printed(sg.show_air, load(melee_pull(picked=True))))

    def test_the_release_times_each_tomb_standing_at_it(self):
        records = fourth_pull() + [snap(89000, [TOMB2, 4426.0, 2471.57, 203.4, 0.0, 3])]
        self.assertEqual(sg.release_breaks(load(records)), [(88000, [("951", None), ("952", 1500)])])
        self.assertIn("    released 1:28.000  951 standing, 952 +1.5s\n", printed(sg.show_air, load(records)))

    def test_a_tomb_goes_with_its_prisoners_release(self):
        cell = (4439.0, 2497.57)
        records = boss_pull() + [
            {"t": 1, "e": "unit", "g": TOMB4, "en": 36980, "n": "Ice Tomb"},
            snap(57000, row(SHIV, cell)),
            snap(58000, row(TOMB4, cell, hp=90)),
            snap(87000, row(TOMB4, cell, hp=8)),
        ]
        self.assertEqual(sg.release_breaks(load(records)), [(88000, [("954", 2000)])])

    def test_paired_tombs_go_with_their_own_prisoners(self):
        cell, partner = (4439.0, 2497.57), (4439.0, 2499.07)
        records = boss_pull() + [
            *({"t": 1, "e": "unit", "g": tomb, "en": 36980, "n": "Ice Tomb"} for tomb in (TOMB3, TOMB4)),
            aura(57000, MEND, sg.ICE_TOMB),
            aura(89000, MEND, sg.ICE_TOMB, removed=1),
            snap(57000, row(SHIV, cell), row(MEND, partner)),
            snap(58000, row(TOMB3, partner, hp=90), row(TOMB4, cell, hp=90)),
            snap(87000, row(TOMB3, partner, hp=8), row(TOMB4, cell, hp=8)),
        ]
        self.assertEqual(sg.release_breaks(load(records)), [(88000, [("953", 1000), ("954", 2000)])])

    def test_a_hold_lasting_to_the_pulls_end_is_no_release(self):
        records = [rec for rec in fourth_pull() if (rec.get("k"), rec.get("t")) != ("sg.tombhold", 88000)]
        self.assertEqual(sg.release_breaks(load(records)), [])

    def test_a_prisoner_names_its_tomb_health_and_death(self):
        cell = (4439.0, 2497.57)
        records = boss_pull() + [
            {"t": 1, "e": "unit", "g": TOMB4, "en": 36980, "n": "Ice Tomb"},
            snap(57000, row(SHIV, cell)),
            snap(58000, row(TOMB4, cell, hp=90)),
            snap(81000, row(TOMB4, cell, hp=40)),
            note(75000, MEND, "sg.bombs", "3"),
            note(81000, MEND, "sg.bombs", "4"),
            {"t": 90000, "e": "death", "g": SHIV, "killer": SINDRAGOSA},
        ]
        self.assertIn("    prisoner Shiv  0:57.000 to 1:30.000  Asphyxiation 2  tomb 954 40%  died\n",
                      printed(sg.show_air, load(records)))

    @staticmethod
    def bombed_pull() -> list[dict]:
        return boss_pull() + [
            dmg(68500, MEND, sg.FROST_BOMB[1]),
            {"t": 68600, "e": "death", "g": MEND, "killer": SINDRAGOSA, "x": 4440.0, "y": 2470.0, "z": 203.4},
            dmg(91000, SHIV, sg.FROST_BOMB[1]),
            {"t": 91000, "e": "death", "g": SHIV, "killer": SINDRAGOSA, "x": 4426.0, "y": 2471.6, "z": 203.4},
            dmg(80000, ARCANE, sg.FROST_BOMB[1]),
            {"t": 85000, "e": "death", "g": ARCANE, "killer": SINDRAGOSA, "x": 4440.0, "y": 2490.0, "z": 203.4},
            aura(80000, AEGIS, sg.ICE_TOMB),
            dmg(86000, AEGIS, sg.FROST_BOMB[1]),
            aura(86001, AEGIS, sg.ICE_TOMB, removed=1),
            {"t": 86001, "e": "death", "g": AEGIS, "killer": SINDRAGOSA, "x": 4426.0, "y": 2471.6, "z": 203.4},
        ]

    def test_bomb_deaths_name_the_stand_before_the_marker_and_a_late_release(self):
        self.assertEqual(sg.bomb_deaths(load(self.bombed_pull())),
                         [(68600, MEND, "wait", None), (86001, AEGIS, "in tomb", None), (91000, SHIV, "M", 1000)])

    def test_section_shows_the_bomb_deaths(self):
        self.assertIn("    bomb deaths  Mend 1:08.600 wait; Aegis 1:26.001 in tomb; "
                      "Shiv 1:31.000 M, freed 1.0s before\n", printed(sg.show_air, load(self.bombed_pull())))


class AirWalks(unittest.TestCase):
    """Tombs 951 and 952 stand 3 yd apart, 953 alone. Bulwark is a tank, Shiv sits in 951, Mend and Arcane hide: Arcane
    at 951, at its partner, at 953 and there again, walking 1 s to it. The 4th blast comes at 1:26.500."""

    @staticmethod
    def pull(*extra: dict) -> list[dict]:
        cells = {TOMB1: (4426.0, 2479.57), TOMB2: (4426.0, 2482.57), TOMB3: (4438.0, 2490.57)}

        def tombs(when: int, *health: float) -> dict:
            return snap(when, *(row(tomb, cell, hp=hp) for (tomb, cell), hp in zip(cells.items(), health) if hp))

        def hides(guid: int, *picks: int) -> list[dict]:
            return [rec for bomb, tomb in enumerate(picks) for rec in (
                note(63100 + 6000 * bomb, guid, "sg.hide", f"bomb {counter(tomb)}"),
                note(68500 + 6000 * bomb, guid, "sg.hide", "none"))]

        return [
            *opening(3, "bossstate"),
            {"t": 1, "e": "unit", "g": SINDRAGOSA, "en": 36853, "n": "Sindragosa", "lvl": 83, "b": 1},
            *({"t": 1, "e": "unit", "g": tomb, "en": 36980, "n": "Ice Tomb"} for tomb in cells),
            note(100, BULWARK, "sg.phase", "ground"),
            note(50000, BULWARK, "sg.phase", "air"),
            note(92000, BULWARK, "sg.phase", "ground"),
            aura(62900, SHIV, sg.ICE_TOMB),
            aura(88000, SHIV, sg.ICE_TOMB, removed=1),
            *(note(63000 + 6000 * bomb, MEND, "sg.bombs", str(bomb + 1)) for bomb in range(4)),
            *hides(ARCANE, TOMB1, TOMB2, TOMB3, TOMB3),
            *hides(MEND, TOMB1, TOMB3, TOMB1, TOMB3),
            note(63100, ARCANE, "sg.pair", "2 away"),
            note(75100, ARCANE, "sg.pair", "2"),
            snap(62000, row(ARCANE, (4430.0, 2480.0)), row(MEND, (4430.0, 2480.0)), row(SHIV, cells[TOMB1])),
            tombs(63000, 100, 100, 100),
            snap(75000, row(ARCANE, (4430.0, 2480.0))),
            snap(75500, row(ARCANE, (4433.0, 2483.0))),
            snap(76000, row(ARCANE, (4436.0, 2486.0))),
            snap(76500, row(ARCANE, (4436.0, 2486.0))),
            tombs(86000, 12, 30, 11),
            tombs(88500, 0, 8, 0),
            *extra,
            {"t": 100000, "e": "end", "out": "kill"},
        ]

    def test_walks_pairs_and_wear_up_to_the_4th_blast(self):
        self.assertEqual(sg.air_walks(load(self.pull())), [sg.AirWalk(
            start=50000, dealers=1, walked=1000, changes=1, tombs=3, worn=2, broken=0, last=2000, most=30, away=1,
            casters=2, backed=0, bombed=0)])

    def test_only_a_step_taken_off_a_tomb_after_the_blast_counts(self):
        def flee(when: int, verdict: str) -> dict:
            return {"t": when, "e": "act", "g": ARCANE, "a": "flee", "rel": 39.0, "vd": verdict}

        self.assertEqual(sg.air_walks(load(self.pull(flee(87000, "IMPOSSIBLE"), flee(91000, "OK"))))[0].backed, 0)
        self.assertEqual(sg.air_walks(load(self.pull(flee(87000, "OK"), flee(87500, "OK"))))[0].backed, 1)

    def test_the_section_prints_them(self):
        self.assertIn("    walks  walking 1.0 s and 1.00 pair change(s) a damage dealer to the 4th blast; 2 of 3 tomb(s) "
                      "at their floor before it, 0 broken; the last one gone 2.0 s after it, 1 of 1 phase(s) with a tomb "
                      "over 20% at it, 1 of 1 dealers once away from their pair, 0 of 2 ranged and healers "
                      "backing off; 0 bomb death(s)\n", printed(sg.show_air, load(self.pull())))


class TurnedBreaths(unittest.TestCase):
    """The last phase's breath at 3:30 leaves her facing 280 deg at 3:30.500, Aegis' swap taunt 0.1 s before it. Mend is
    hit and dies."""

    @staticmethod
    def pull(facing: float, taunt: int = 209900) -> list[dict]:
        breath = sg.FROST_BREATH[-1]
        return [
            *opening(3, "bossstate"),
            {"t": 1, "e": "unit", "g": SINDRAGOSA, "en": 36853, "n": "Sindragosa", "lvl": 83, "b": 1},
            note(200000, BULWARK, "sg.phase", "last"),
            note(200000, BULWARK, "sg.tank", "1"),
            note(200000, AEGIS, "sg.tank", "2"),
            note(taunt, BULWARK, "sg.tank", "2"),
            note(taunt, AEGIS, "sg.tank", "1"),
            cast(210000, SINDRAGOSA, breath, 1500),
            snap(210500, row(SINDRAGOSA, (4419.19, 2478.31), math.radians(facing))),
            dmg(211500, AEGIS, breath),
            dmg(211500, MEND, breath),
            {"t": 211510, "e": "death", "g": MEND, "killer": SINDRAGOSA},
            {"t": 240000, "e": "end", "out": "kill"},
        ]

    def test_a_breath_a_mid_walk_taunt_turned_counts_who_it_hit(self):
        (turned,) = sg.turned_breaths(load(self.pull(280)))
        self.assertEqual((turned.at, round(turned.off), turned.taker, turned.hit, turned.died), (210000, 10, AEGIS, 1, 1))

    def test_a_breath_down_the_holders_line_or_long_after_the_taunt_does_not_count(self):
        self.assertEqual(sg.turned_breaths(load(self.pull(272))), [])
        self.assertEqual(sg.turned_breaths(load(self.pull(280, taunt=205000))), [])

    def test_the_section_prints_it(self):
        self.assertIn("  breath 3:30.000 turned 10 deg by Aegis's swap taunt: 1 player(s) hit, 1 died\n",
                      printed(sg.show_tanks, load(self.pull(280))))


class Model(unittest.TestCase):
    @staticmethod
    def model_pull() -> list[dict]:
        cell, early = spot(140, 31), spot(120, 31)
        return Guide.air_hold(
            {"t": 1, "e": "unit", "g": TOMB1, "en": 36980, "n": "Ice Tomb", "mhp": 100000},
            {"t": 1, "e": "unit", "g": TOMB4, "en": 36980, "n": "Ice Tomb", "mhp": 100000},
            {"t": 1, "e": "spell", "sp": 42938, "n": "Blizzard"},
            note(79000, MEND, "sg.bombs", "4"),
            note(74000, TOMB1, sg.TOMB_MODEL, "open hp=400 due=10 book=20 drain=10 left=11000 spare=150"),
            note(79500, TOMB1, sg.TOMB_MODEL, "closed hp=200 due=40 book=0 drain=5 left=5000 spare=5"),
            note(82500, TOMB1, sg.TOMB_MODEL, "closed hp=140 due=20 book=0 drain=5 left=2400 spare=3"),
            note(79000, TOMB4, sg.TOMB_MODEL, "closed hp=120 due=0 book=0 drain=5 left=5000 spare=3"),
            dmg(76000, TOMB1, 42938, ARCANE), dmg(80000, TOMB1, 0, SHIV), dmg(83000, TOMB1, 42938, ARCANE),
            snap(84000, row(TOMB1, cell, hp=11)), snap(88000, row(TOMB1, cell, hp=11)),
            snap(58000, row(TOMB4, early)), snap(79000, row(TOMB4, early, hp=9)))

    def test_section(self):
        self.assertEqual(printed(sg.show_model, load(self.model_pull())), (
            "MODEL\n"
            "  sg.tombmodel per held air tomb, on a state change and every 0.5 s: open (bots may add damage), closed "
            "(only what lands after the 4th blast), cut (a cast on it interrupted), danger (under its floor and "
            "margin); the health it projects for the 4th blast 10, 5, 2 s before it, the snapshot health there and "
            "the error on tombs shut 2 s before; the logged hits on it from 10 s before, by spell\n"
            "\n"
            "  0:50.000  4th blast 1:24.500  2 tomb(s), 1 broken early, at the blast median 11.0% (11.0-11.0%), "
            "error +0.2 pts median, +0.2 worst over 1 shut tomb(s)\n"
            "    951  at the blast 11.0%; projected -10s 26.0%, -5s 13.5%, -2s 10.8%; closed 5.0s, open 5.5s\n"
            "      landed from -10s 30.0%: Blizzard 42938 20.0%, melee 10.0%; 20.0% while shut\n"
            "    954  broke 5.0s before the blast, last closed spare 0.3%; projected -10s -, -5s 9.5%, -2s -; "
            "closed 0.5s\n"
            "      landed from -10s none logged\n"))

    def test_a_trace_without_the_model_says_so(self):
        self.assertEqual(printed(sg.show_model, load(guide_pull())),
                         "MODEL\n  no sg.tombmodel note: no held air tomb, or a build before the tomb model\n")


class Last(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(sg.show_last, load(boss_pull())), (
            "LAST\n"
            "  last phase from 3:20.000: beacons, tombs by bearing and yards from her with how long each stood and "
            "stood over 40%, how long before the next landing it broke (- after it) and the hiders it left with "
            "Buffet, holds with the holder's peak Buffet stacks, swaps with both tanks' "
            "stacks and the outgoing one's Buffet reset after it, free tank hides from each tomb's landing, Mystic "
            "Buffet hides, peak Buffet stacks\n"
            "\n"
            "    beacons  Mend 3:27.000, Arcane 3:46.000\n"
            "    tombs  none\n"
            "    holds  Bulwark 3:20.000 16s peak 0, Aegis 3:36.000 84s peak 0\n"
            "    swaps  3:36.000 Bulwark 0 > Aegis 0, no reset\n"
            "    swap health  1 swap(s), 0 onto a tank picked under 75% with the outgoing one healthier, 0 of those "
            "dead within 15 s; 0 wait(s) for a hurt tank\n"
            "    free hides  none\n"
            "    Arcane  hides 0, 0:00.000 hidden  peak 2\n"
            "    Shiv  hides 1, 0:08.000 hidden  peak 4\n"))


class Collapse(unittest.TestCase):
    def test_section(self):
        records = [rec for rec in guide_pull() if rec.get("e") != "end"] + [
            snap(200000, row(SINDRAGOSA, LAND, FACING, hp=35.0)),
            snap(260000, row(SINDRAGOSA, LAND, FACING, hp=20.0)),
            snap(280000, row(SINDRAGOSA, LAND, FACING, hp=7.0)),
            snap(290000, row(SINDRAGOSA, LAND, FACING, hp=4.0)),
            snap(299000, row(SINDRAGOSA, LAND, FACING, hp=2.2)),
            {**dmg(259900, AEGIS, 73064), "a": 60000},
            {"t": 260000, "e": "death", "g": AEGIS, "killer": SINDRAGOSA},
            aura(284000, ARCANE, sg.INSTABILITY, 7),
            dmg(290000, ARCANE, 71046),
            {"t": 290000, "e": "death", "g": ARCANE, "killer": ARCANE},
            {"t": 300000, "e": "end", "out": "wipe"},
        ]
        self.assertEqual(printed(sg.show_collapse, load(records)), (
            "COLLAPSE\n"
            "  last phase from 3:20.000: the first tank death, the 6th death, her health lost a second until it and "
            "under 8% and 5%, carriers dead to their own Backlash with her health and their Instability then\n"
            "\n"
            "    first tank  60 s in: Aegis (paladin, holder), 0 Buffet, spell 73064\n"
            "    6th death  never, 2 died\n"
            "    her pace  to it 0.331%/s, under 8% 0.253%/s, under 5% 0.200%/s\n"
            "    own Backlash  Arcane 4.0% x7\n"))

    def test_a_pull_without_a_last_phase(self):
        records = [rec for rec in guide_pull() if rec.get("txt") != "last"]
        self.assertEqual(printed(sg.show_collapse, load(records)), "COLLAPSE\n  no last phase in sg.phase\n")

    def test_the_sixth_death_names_her_health(self):
        records = guide_pull() + [snap(255500, row(SINDRAGOSA, LAND, FACING, hp=9.0))]
        records += [{"t": 251000 + 1000 * index, "e": "death", "g": guid, "killer": SINDRAGOSA}
                    for index, (guid, _, _, _) in enumerate(ROSTER)]
        self.assertIn("    6th death  56 s in, her at 9.0%\n", printed(sg.show_collapse, load(records)))


class LastHealing(unittest.TestCase):
    """Mend, a priest, heals from the last phase's heal place until 3:35 and then holds; Grove, a paladin, keeps to
    the holder, who dies at 3:50."""

    @staticmethod
    def pull(*extra: dict) -> list[dict]:
        records = [
            *opening(3, "bossstate"),
            {"t": 1, "e": "unit", "g": SINDRAGOSA, "en": 36853, "n": "Sindragosa", "lvl": 83, "b": 1},
            note(100, BULWARK, "sg.phase", "ground"),
            note(200000, BULWARK, "sg.phase", "last"),
            note(50, BULWARK, "sg.tank", "1"),
            note(50, AEGIS, "sg.tank", "2"),
            note(50, MEND, "sg.healer", "2"),
            note(50, GROVE, "sg.healer", "1"),
            snap(199000, row(SINDRAGOSA, LAND, EAST), row(BULWARK, spot(270, 18)), row(AEGIS, spot(320, 14)),
                 row(MEND, spot(286, 41)), row(GROVE, spot(0, 29))),
            aura(205000, MEND, sg.UNCHAINED_MAGIC),
            note(205000, MEND, "sg.unchained", "spot 1"),
            cast(206000, MEND, 48071, 1500, BULWARK),
            {"t": 207500, "e": "heal", "s": MEND, "d": BULWARK, "sp": 48071, "a": 12000, "oh": 2000},
            aura(207500, MEND, sg.INSTABILITY),
            aura(212500, MEND, sg.INSTABILITY, removed=1),
            dmg(212500, MEND, 71046),
            dmg(212500, SHIV, 71046),
            note(215000, MEND, "sg.unchained", "carrier hold"),
            snap(216000, row(BULWARK, spot(270, 18), hp=55)),
            cast(217000, GROVE, 48782, 2000, BULWARK),
            cast(218000, GROVE, 48782, 2000, SHIV),
            snap(218500, row(BULWARK, spot(270, 18), hp=30)),
            aura(229000, BULWARK, 72530, 6),
            {"t": 230000, "e": "death", "g": BULWARK, "killer": SINDRAGOSA},
            aura(231000, MEND, 72530, 4),
            {"t": 232000, "e": "death", "g": MEND, "killer": SINDRAGOSA},
            *extra,
            {"t": 240000, "e": "end", "out": "wipe"},
        ]
        roster = records[0]["roster"]
        next(member for member in roster if member["g"] == MEND)["s"] = 0
        roster.append({"g": GROVE, "n": "Grove", "r": "heal", "c": sg.CLASS_PALADIN, "s": 0, "h": 0})
        return sorted(records, key=lambda rec: rec.get("t", 0))

    def test_section(self):
        records = self.pull(cast(219000, GROVE, sg.HAND_OF_SACRIFICE, target=BULWARK))
        self.assertEqual(printed(sg.show_last_healing, load(records)), (
            "LASTHEAL\n"
            "  last phase from 3:20.000, 30 s to the first tank death, the 6th death or the pull's end: time by "
            "healers able to heal the holder, its death with those able and the externals ready 4 s before, healers "
            "free and "
            "carrying Unchained Magic, its healers' casts with it under 60%, externals on it, healers' Backlash hits, "
            "and deaths charged to carriers until the 6th\n"
            "\n"
            "    able  1: 15 s, 2: 15 s\n"
            "    holder death  Bulwark at 6 Buffet, 1 able, ready: Mend Pain Suppression (silent)\n"
            "    free  35 s, 0.09 casts and 0.00k effective a second each\n"
            "    carry 25 s, 0.04 casts and 0.40k effective a second each, 10 s at a heal place, 0 s at 4+ Buffet\n"
            "    on the low holder  2 of 3 casts\n"
            "    externals  Grove Hand of Sacrifice 3:39.000 at 30%\n"
            "    Backlash  1 own, 1 on others\n"
            "    charged  Mend 3:52.000 at 4 Buffet\n"))

    def test_a_neighbour_dead_to_a_healers_backlash_is_charged(self):
        row = sg.last_healing(load(self.pull({"t": 212500, "e": "death", "g": SHIV, "killer": MEND})))
        self.assertEqual([(fall.guid, fall.stacks) for fall in row.charged], [(SHIV, 0), (MEND, 4)])

    def test_a_tank_dying_off_her_ends_it_without_a_holder_death(self):
        row = sg.last_healing(load(self.pull({"t": 210000, "e": "death", "g": AEGIS, "killer": SINDRAGOSA})))
        self.assertEqual((row.stop, row.fall), (210000, None))

    def test_a_pull_without_a_last_phase(self):
        records = [rec for rec in self.pull() if rec.get("txt") != "last"]
        self.assertEqual(printed(sg.show_last_healing, load(records)), "LASTHEAL\n  no last phase in sg.phase\n")

    def low_cover(self, *extra: dict) -> tuple[str, str]:
        line = sg.guide_low_cover(load(self.pull(*extra)))
        return line.verdict, line.value

    def test_an_external_on_the_low_holder_passes_the_low_cover(self):
        self.assertEqual(self.low_cover(cast(219000, GROVE, sg.HAND_OF_SACRIFICE, target=BULWARK)), (sg.PASS, "1 of 1"))

    def test_a_hurt_paladin_under_unchained_magic_owes_no_hand(self):
        spent = cast(150000, MEND, sg.PAIN_SUPPRESSION, target=BULWARK)
        carrying = aura(210000, GROVE, sg.UNCHAINED_MAGIC)
        self.assertEqual(self.low_cover(spent, carrying, snap(217500, row(GROVE, spot(290, 17), hp=75))),
                         (sg.NONE, "no such dip"))
        self.assertEqual(self.low_cover(spent, carrying, snap(217500, row(GROVE, spot(290, 17), hp=85))),
                         (sg.FAIL, "0 of 1"))

    def test_a_low_holder_left_bare_fails_the_low_cover(self):
        self.assertEqual(self.low_cover(), (sg.FAIL, "0 of 1"))

    def test_a_low_holder_healed_at_once_owes_no_cover(self):
        healed = snap(219000, row(BULWARK, spot(270, 18), hp=90))
        self.assertEqual(self.low_cover(healed), (sg.NONE, "no such dip"))
        self.assertEqual(self.low_cover(healed, cast(218700, GROVE, sg.HAND_OF_SACRIFICE, target=BULWARK)),
                         (sg.PASS, "1 of 1"))

    def tank_loss(self, *extra: dict) -> sg.TankLoss:
        return sg.tank_loss(load(self.pull(snap(229900, row(SINDRAGOSA, LAND, EAST)), *extra)))

    def test_a_tank_death_with_an_external_ready_and_her_run_after_it(self):
        loss = self.tank_loss(snap(233000, row(SINDRAGOSA, (LAND[0] + 15, LAND[1]), EAST)))
        self.assertEqual((loss.fell, loss.covered), (True, True))
        self.assertTrue(all(loss.ready.values()))
        self.assertAlmostEqual(loss.moved[0], 15, places=0)
        self.assertIn("over 12 yd after 1 of 1", sg.tank_loss_text([], [loss])[-1])

    def test_externals_spent_before_the_last_phase_are_not_ready_in_it(self):
        loss = self.tank_loss(cast(150000, GROVE, sg.HAND_OF_SACRIFICE, target=BULWARK),
                              cast(150000, MEND, sg.PAIN_SUPPRESSION, target=BULWARK))
        self.assertFalse(any(loss.ready.values()))
        self.assertEqual((loss.fell, loss.covered), (True, False))

    def test_healers_lost_on_the_tank_healers_place_and_under_their_own_hand(self):
        loss = sg.healer_loss(load(self.pull(
            snap(199200, row(SINDRAGOSA, LAND, EAST, hp=40)),
            cast(150000, MEND, sg.GUARDIAN_SPIRIT, target=SHIV),
            cast(199400, MEND, sg.GUARDIAN_SPIRIT, target=BULWARK),
            cast(199500, MEND, sg.GUARDIAN_SPIRIT, target=SHIV),
            cast(208000, MEND, 48071, target=MEND),
            cast(219000, GROVE, sg.HAND_OF_SACRIFICE, target=BULWARK),
            aura(219000, BULWARK, sg.HAND_OF_SACRIFICE),
            {"t": 224000, "e": "death", "g": GROVE, "killer": SINDRAGOSA},
            aura(224000, BULWARK, sg.HAND_OF_SACRIFICE, removed=1),
            note(230000, MEND, "sg.unchained", "spot 1 hold"),
            dmg(231950, MEND, 71046))))
        self.assertEqual(loss, sg.HealerLoss(fell=2, burst=1, place_fell=1, place_ms=12000, self_heals=1, tank_casts=1,
                                             hands=1, hand_deaths=1, holy_hands=1, holy_falls=1, hand_falls=1, drops=0,
                                             drop_deaths=0, spirits=1, visits=2, visit_deaths=1, hurt_visits=0,
                                             hurt_deaths=0, idle_ms=2000, wasted=0, phase_ms=loss.phase_ms,
                                             light_ms=0, stand_ins=0, stride_ms=0, stride_casts=0))
        self.assertIn("1 on spot 1, 83.3 per 1000 s there", sg.healer_loss_text([loss]))

    def test_a_retribution_paladins_hand_and_light_count_apart_and_a_dropped_hand_by_its_tank(self):
        loss = sg.healer_loss(load(self.pull(
            cast(213000, SHIV, sg.JUDGEMENT_OF_LIGHT, target=SINDRAGOSA),
            cast(214000, MEND, sg.JUDGEMENT_OF_LIGHT, target=SINDRAGOSA),
            cast(219000, SHIV, sg.HAND_OF_SACRIFICE, target=BULWARK),
            aura(219000, BULWARK, sg.HAND_OF_SACRIFICE),
            aura(222000, BULWARK, sg.HAND_OF_SACRIFICE, removed=1),
            {"t": 225000, "e": "death", "g": BULWARK, "killer": SINDRAGOSA})))
        self.assertEqual((loss.hands, loss.holy_hands, loss.hand_falls, loss.drops, loss.drop_deaths, loss.stand_ins),
                         (1, 0, 0, 1, 1, 1))

    def test_totems_and_divine_favor_under_unchained_magic_are_wasted_but_mana_tide(self):
        spells = {2894: "Fire Elemental Totem", 16190: "Mana Tide Totem", 20216: "Divine Favor", 48071: "Flash Heal"}
        loss = sg.healer_loss(load(self.pull(
            *({"t": 1, "e": "spell", "sp": spell, "n": name} for spell, name in spells.items()),
            aura(212000, GROVE, sg.UNCHAINED_MAGIC),
            *(cast(213000 + 1000 * number, GROVE, spell) for number, spell in enumerate(spells)),
            aura(218000, GROVE, sg.UNCHAINED_MAGIC, removed=1),
            cast(219000, GROVE, 2894))))
        self.assertEqual(loss.wasted, 2)

    def test_judgements_of_light_overlap_and_only_count_inside_the_phase(self):
        trace = load([*opening(3, "bossstate"), *(cast(when, GROVE, sg.JUDGEMENT_OF_LIGHT, target=SINDRAGOSA)
                                                   for when in (95000, 105000, 140000))])
        self.assertEqual(sg.light_time(trace, 100000, 150000), 35000)

    def test_a_healers_walk_counts_with_its_casts_unless_it_carries(self):
        def moving(guid: int) -> list:
            return [*row(guid, spot(286, 41))[:8], 1, 0, 0, 0, 0, 100]

        trace = load([*opening(3, "bossstate"), aura(1000, GROVE, sg.UNCHAINED_MAGIC),
                      *(snap(when, moving(MEND), moving(GROVE)) for when in (1200, 1700, 2200)),
                      snap(2700, row(MEND, spot(286, 41)), row(GROVE, spot(286, 41))),
                      cast(1500, MEND, 139, target=SHIV), cast(1500, GROVE, 139, target=SHIV),
                      cast(2800, MEND, 139, target=SHIV)])
        self.assertEqual(sg.healer_strides(trace, {MEND, GROVE}, 1000, 9000), (1500, 1))

    def test_a_stay_on_the_tank_healers_place_begun_hurt(self):
        loss = sg.healer_loss(load(self.pull(snap(229500, row(MEND, spot(286, 41), hp=60)),
                                             note(230000, MEND, "sg.unchained", "spot 1"))))
        self.assertEqual((loss.visits, loss.hurt_visits, loss.hurt_deaths), (2, 1, 1))

    def test_a_low_holder_with_every_external_cooling_down_is_not_graded(self):
        self.assertEqual(self.low_cover(cast(150000, GROVE, sg.HAND_OF_SACRIFICE, target=BULWARK),
                                        cast(150000, MEND, sg.PAIN_SUPPRESSION, target=BULWARK)),
                         (sg.NONE, "no such dip"))

    def sacrifice(self, *extra: dict, healers_ready: bool = False, hp: int = 80) -> tuple[str, str]:
        used = [] if healers_ready else [cast(150000, GROVE, sg.HAND_OF_SACRIFICE, target=BULWARK),
                                         cast(150000, MEND, sg.PAIN_SUPPRESSION, target=BULWARK)]
        records = self.pull(*used, snap(199500, row(SHIV, spot(290, 17), hp=hp)), *extra)
        member = next(member for member in records[0]["roster"] if member["g"] == SHIV)
        member["c"], member["s"] = sg.CLASS_PALADIN, sg.SPEC_RETRIBUTION
        line = sg.guide_sacrifice(load(records))
        return line.verdict, line.value

    def test_a_retribution_paladins_sacrifice_once_the_healers_are_spent_passes(self):
        self.assertEqual(self.sacrifice(cast(219500, SHIV, sg.HAND_OF_SACRIFICE, target=BULWARK)),
                         (sg.PASS, "1 of 1"))

    def test_a_retribution_paladin_keeping_its_sacrifice_fails(self):
        self.assertEqual(self.sacrifice(), (sg.FAIL, "0 of 1"))

    def test_no_retribution_sacrifice_is_due_with_a_healers_ready_or_the_paladin_hurt(self):
        self.assertEqual(self.sacrifice(healers_ready=True), (sg.NONE, "no such dip"))
        self.assertEqual(self.sacrifice(hp=40), (sg.NONE, "no such dip"))

    def test_a_hurt_retribution_paladin_under_unchained_magic_owes_no_hand(self):
        carrying = aura(210000, SHIV, sg.UNCHAINED_MAGIC)
        self.assertEqual(self.sacrifice(carrying, hp=75), (sg.NONE, "no such dip"))
        self.assertEqual(self.sacrifice(carrying, hp=85), (sg.FAIL, "0 of 1"))
        self.assertEqual(self.sacrifice(hp=75), (sg.FAIL, "0 of 1"))


FROST_AURA = 71052


class LastAims(unittest.TestCase):
    """The last phase from 3:20 to the end at 3:42, a tomb up from 3:25 to 3:40 and Mystic Buffet at 3:24, 3:30 and
    3:36. Arcane hides for the second, Mend carries Unchained Magic from 3:26, falls silent at 3:35 and dies at 3:41."""

    @staticmethod
    def pull(*extra: dict) -> list[dict]:
        tomb = spot(333, 20)
        records = [
            *opening(3, "bossstate"),
            {"t": 1, "e": "unit", "g": SINDRAGOSA, "en": 36853, "n": "Sindragosa", "lvl": 83, "b": 1},
            {"t": 1, "e": "unit", "g": TOMB1, "en": 36980, "n": "Ice Tomb"},
            {"t": 1, "e": "spell", "sp": FROST_AURA, "n": "Frost Aura"},
            note(100, BULWARK, "sg.phase", "ground"),
            note(200000, BULWARK, "sg.phase", "last"),
            note(50, BULWARK, "sg.tank", "1"),
            note(50, AEGIS, "sg.tank", "2"),
            snap(199000, row(SINDRAGOSA, LAND, EAST, hp=35), row(BULWARK, spot(270, 18)), row(AEGIS, spot(320, 14)),
                 row(MEND, spot(340, 22)), row(ARCANE, spot(0, 30)), row(SHIV, spot(13, 17))),
            aura(201000, SHIV, sg.FROST_BEACON),
            note(202000, ARCANE, "sg.splash", "dodge"),
            note(203000, ARCANE, "sg.splash", "none"),
            note(202500, MEND, "sg.splash", "dodge"),
            note(203000, MEND, "sg.splash", "none"),
            snap(204500, row(SHIV, tomb)),
            aura(205000, SHIV, sg.FROST_BEACON, removed=1),
            aura(205000, SHIV, sg.ICE_TOMB),
            snap(205200, row(TOMB1, tomb)),
            snap(219800, row(TOMB1, tomb, hp=5)),
            aura(220000, SHIV, sg.ICE_TOMB, removed=1),
            *(cast(when, SINDRAGOSA, 72530) for when in (204000, 210000, 216000)),
            *(aura(204010, guid, 72530, 1) for guid in (BULWARK, AEGIS, MEND, SHIV, ARCANE)),
            aura(210010, MEND, 72530, 2),
            aura(212010, ARCANE, 72530, removed=1),
            aura(212010, AEGIS, 72530, removed=1),
            aura(216010, ARCANE, 72530, 1),
            aura(216010, AEGIS, 72530, 1),
            aura(218010, MEND, 72530, removed=1),
            note(209000, ARCANE, "sg.hide", f"buffet {counter(TOMB1)}"),
            note(210200, ARCANE, "sg.hide", "none"),
            {"t": 210300, "e": "move", "g": ARCANE, "by": "icc sindragosa stand", "ok": 1, "x": spot(0, 45)[0],
             "y": LAND[1]},
            {"t": 210600, "e": "move", "g": ARCANE, "by": "icc sindragosa stand", "ok": 1, "x": spot(0, 33)[0],
             "y": LAND[1]},
            cast(212000, ARCANE, 42897, 2500, SINDRAGOSA),
            aura(206000, MEND, sg.UNCHAINED_MAGIC),
            note(206000, MEND, "sg.unchained", "spot far"),
            cast(207000, MEND, 48071, 1500, BULWARK),
            {"t": 208500, "e": "heal", "s": MEND, "d": BULWARK, "sp": 48071, "a": 12000, "oh": 2000},
            aura(208500, MEND, sg.INSTABILITY),
            aura(214000, MEND, sg.INSTABILITY, removed=1),
            dmg(214000, MEND, 71046),
            dmg(214000, ARCANE, 71046),
            note(215000, MEND, "sg.unchained", "carrier hold"),
            cast(217000, MEND, sg.GUARDIAN_SPIRIT, target=ARCANE),
            note(218000, BULWARK, "sg.tank", "2"),
            note(218000, AEGIS, "sg.tank", "1"),
            dmg(220900, MEND, FROST_AURA),
            {"t": 221000, "e": "death", "g": MEND, "killer": SINDRAGOSA},
            snap(221000, row(MEND, spot(340, 22), hp=0)),
            snap(221500, row(SINDRAGOSA, LAND, EAST, hp=30)),
            *extra,
            {"t": 222000, "e": "end", "out": "wipe"},
        ]
        return sorted(records, key=lambda rec: rec.get("t", 0))

    def test_section(self):
        self.assertEqual(printed(sg.show_aims, load(self.pull())), (
            "AIMS\n"
            "  the last phase to its 6th death or the pull's end, each measure's aim over a window in brackets\n"
            "\n"
            "    to the 6th death  median - s in 0 of 1, 5.0% of her health lost by then [110 s, 27%]\n"
            "    first tank death  median - s in 0 of 1 [75 s or later]\n"
            "    Mystic Buffet casts  3, a tomb covered 2; out of her sight there ranged 50%, healers 50%, melee -, "
            "the free tank 50% [75%, 70%, 40%, 75%]\n"
            "    stacks  0.77 on average off the tanks, melee at 3 or more 0% of the time [0.8, 10%]\n"
            "    hides  median ranged 1.2 s [ranged 3.5 s, melee 5 s]\n"
            "    splash dodges  1.0 a pull with nobody frozen within 10.5 yd, 1.0 s; 1.0 with somebody [5]\n"
            "    ranged walks to the stand  1.0 a pull over 10 yd, 1.0 shorter [8]\n"
            "    ranged time  on her 90%, hidden 6%, dodging a splash 5%; 0.05 casts on her a second [on her 40%]\n"
            "    melee time  on her 96%, walking 4%; 0.00 casts on her a second\n"
            "    healer time  carrier 43%, 0.11 casts and 1.1k a second; silent carrier 29%, 0.17 casts and 0.0k a "
            "second; free 26%, 0.00 casts and 0.0k a second; walking out 2%, 0.00 casts and 0.0k a second [carrier "
            "20%, silent carriers 25% in all]\n"
            "    Backlash hits  1.0 a pull on the bot itself, 0.0 on another carrier, 1.0 on anyone else [6 on anyone "
            "else]: from spot far 1.0\n"
            "    heal places  9 s a pull held by carriers, another carrier within 20 yd 0% of it [25%]\n"
            "    deaths  Frost Aura or Chilled 1, Backlash 0, carriers 1 of 1; of the first 6 Frost Aura or Chilled 1, "
            "Backlash 0, carriers 1 of 1\n"
            "    swaps  0 of 1 to a tank without a stack [75%]\n"
            "    Guardian Spirits  1 of 1 off the holder [0]\n"))

    def test_a_backlash_on_another_carrier_is_told_apart(self):
        row = sg.aims_of(load(self.pull(aura(213000, ARCANE, sg.UNCHAINED_MAGIC))))
        self.assertEqual([row.counts["Backlash", side] for side in ("own", "carrier", "others")], [1, 1, 0])

    def test_a_backlash_names_what_its_carrier_did(self):
        sources = {
            "a beaconed one": note(213000, MEND, "sg.beacon", "7"),
            "a Cold run": note(213000, MEND, "sg.cold", "unchained 1"),
            "spot 3": note(213000, MEND, "sg.unchained", "spot 3 hold"),
            "no place": note(213000, MEND, "sg.unchained", "carrier"),
            "the phase's start": note(209000, BULWARK, "sg.phase", "last"),
        }
        for source, extra in sources.items():
            records = self.pull(extra)
            if source == "the phase's start":
                records = [rec for rec in records if (rec.get("t"), rec.get("txt")) != (200000, "last")]
            with self.subTest(source):
                self.assertEqual(sg.aims_of(load(records)).counts["Backlash", f"from {source}"], 1)

    def test_a_heal_place_with_another_carrier_beside_it_is_shared(self):
        records = self.pull(note(209000, MEND, "sg.unchained", "spot 3"), aura(206000, ARCANE, sg.UNCHAINED_MAGIC),
                            aura(210000, ARCANE, sg.UNCHAINED_MAGIC, removed=1))
        counts = sg.aims_of(load(records)).counts
        self.assertEqual((counts["place", "all"], counts["place", "shared"]), (9000, 4000))

    def test_the_sixth_death_ends_it(self):
        deaths = [{"t": 212000 + index, "e": "death", "g": guid, "killer": SINDRAGOSA}
                  for index, guid in enumerate((SHIV, ARCANE, ARKOS, MEND, BULWARK, AEGIS))]
        row = sg.aims_of(load([rec for rec in self.pull(*deaths) if (rec.get("e"), rec.get("t")) != ("death", 221000)]))
        self.assertEqual((row.sixth, row.tank, row.counts["ticks"], row.counts["first deaths", "all"]),
                         (12.005, 12.004, 2, 6))

    def test_ticks_grade_each_role_and_name_melee(self):
        line = sg.guide_ticks(load(self.pull()))
        self.assertEqual((line.verdict, line.value),
                         (sg.FAIL, "ranged 50%, heal 50%, free tank 50% over 2 of 3 tick(s)"))
        clean = [rec for rec in self.pull()
                 if not (rec.get("e") == "aura" and rec.get("sp") == 72530 and rec["t"] in (210010, 216010))]
        line = sg.guide_ticks(load(clean))
        self.assertEqual((line.verdict, line.value),
                         (sg.PASS, "ranged 100%, heal 100%, free tank 100% over 2 of 3 tick(s)"))

    def hides(self, *extra: dict) -> sg.HideHits:
        return sg.hide_hits(load(self.pull(aura(210010, ARCANE, 72530, 2), *extra)), 222000)

    @staticmethod
    def hide_walk(to: tuple[float, float]) -> dict:
        return {"t": 209000, "e": "move", "g": ARCANE, "by": "icc sindragosa buffet hide", "ok": 1, "x": to[0],
                "y": to[1]}

    def test_a_hider_hit_is_told_by_its_cause(self):
        there, behind = snap(209800, row(ARCANE, spot(335, 28))), self.hide_walk(spot(335, 28))
        self.assertEqual(self.hides(), sg.HideHits(1, 0, 0, 1))
        self.assertEqual(self.hides(behind), sg.HideHits(1, 1, 0, 0))
        self.assertEqual(self.hides(behind, there), sg.HideHits(1, 0, 0, 1))
        moved = snap(209500, row(SINDRAGOSA, spot(90, 6), EAST, hp=33))
        self.assertEqual(self.hides(behind, there, moved), sg.HideHits(1, 0, 1, 0))
        line = sg.guide_hide_hits(load(self.pull(aura(210010, ARCANE, 72530, 2), behind, there, moved)))
        self.assertEqual((line.verdict, line.value),
                         (sg.FAIL, "1 of 1 hiding at a covered cast hit: 0 still walking, 1 parked before she moved, "
                                   "0 else"))

    def test_a_pull_without_a_last_phase(self):
        records = [rec for rec in self.pull() if rec.get("txt") != "last"]
        self.assertEqual(printed(sg.show_aims, load(records)), "AIMS\n  no last phase in sg.phase\n")

    def test_a_window_pools_the_pulls_its_report_lists(self):
        with tempfile.TemporaryDirectory() as folder:
            root = pathlib.Path(folder)
            names = [f"631_{index}_sindragosa_{index}.ndjson" for index in (1, 2, 3)]
            for name in names[:2]:
                (root / name).write_text("".join(json.dumps(rec) + "\n" for rec in self.pull()), encoding="utf-8")
            report = root / "w1.md"
            report.write_text("".join(f"| {index} | icch{index} ({comp}) | tr-{index} | wipe | {name} |\n"
                                      for index, (comp, name) in enumerate(zip("ABC", names))), encoding="utf-8")
            with mock.patch.object(sg, "ProcessPoolExecutor", ThreadPoolExecutor):
                out = printed(sg.show_window, ["--window", "--traces", folder, str(report)])
        self.assertIn("w1: 2 of 3 pulls read\n  all: 2 last phase(s)\n", out)
        self.assertIn("Mystic Buffet casts  6, a tomb covered 4;", out)
        self.assertIn("  B: 1 last phase(s)\n", out)
        self.assertNotIn("  C:", out)
        self.assertIn("407 ticks 2/2", out)
        self.assertIn("  cleave: 2 last phase(s)\n    melee time  on her ", out)
        self.assertIn("  swap health  ", out)
        self.assertIn("  hide hits  0 of 2 hiding at a covered cast hit: 0 still walking,", out)
        self.assertIn("  healer loss, all  ", out)
        self.assertIn("  last-phase breaths turned by a swap taunt  0, 0 player(s) hit, 0 died\n", out)
        self.assertIn("  heals ahead: 2 pull(s)\n    a tank dead within 4 s from 60% or more, the raid up  0 of 2 pulls",
                      out)


class Cleave(unittest.TestCase):
    """The last phase from 3:20 to 3:42 with a tomb up from 3:25 to 3:40 and the next from 3:44. Shiv hits her, stops
    for Chilled at 3:23, hits the tomb from 3:25 to 3:35 beside it and waits on; Arcane helps with the tomb from 3:26
    to 3:30."""

    @staticmethod
    def pull(*extra: dict, beside: tuple[float, float] | None = None) -> list[dict]:
        tomb, beside = spot(338, 19), beside or spot(3, 19)
        hit = lambda when, source, target, size: {**dmg(when, target, 1, source), "a": size}

        def total(guid: int, where: tuple[float, float], dealt: int) -> list:
            unit = row(guid, where)
            unit[11] = dealt
            return unit

        return sorted([
            *opening(3, "bossstate"),
            {"t": 1, "e": "unit", "g": SINDRAGOSA, "en": 36853, "n": "Sindragosa", "lvl": 83, "b": 1},
            *({"t": 1, "e": "unit", "g": guid, "en": 36980, "n": "Ice Tomb"} for guid in (TOMB1, TOMB2)),
            note(100, BULWARK, "sg.phase", "ground"),
            note(200000, BULWARK, "sg.phase", "last"),
            *(note(199000, guid, "sg.target", "boss") for guid in (SHIV, ARCANE)),
            snap(199500, row(SINDRAGOSA, LAND, EAST), total(SHIV, spot(13.7, 20.5), 100000),
                 total(ARCANE, spot(328, 31), 200000)),
            note(203000, SHIV, "sg.chilled", "stop"),
            note(203000, SHIV, "sg.target", "chilled"),
            aura(205000, MEND, sg.ICE_TOMB),
            snap(205000, row(TOMB1, tomb), row(SHIV, beside)),
            note(205000, SHIV, "sg.target", f"wear {counter(TOMB1)}"),
            note(206000, ARCANE, "sg.tombhands", "1"),
            note(206000, ARCANE, "sg.target", f"tomb {counter(TOMB1)}"),
            hit(207000, SHIV, TOMB1, 30000),
            hit(208000, ARCANE, TOMB1, 50000),
            note(210000, ARCANE, "sg.tombhands", "0"),
            note(210000, ARCANE, "sg.target", "boss"),
            snap(214000, row(TOMB1, tomb, hp=38)),
            note(215000, SHIV, "sg.target", "chilled"),
            snap(219800, row(TOMB1, tomb, hp=5)),
            aura(220000, MEND, sg.ICE_TOMB, removed=1),
            snap(221500, row(SINDRAGOSA, LAND, EAST), total(SHIV, beside, 185000),
                 total(ARCANE, spot(328, 31), 360000)),
            aura(224000, MEND, sg.ICE_TOMB),
            snap(224000, row(TOMB2, tomb)),
            *extra,
            {"t": 225000, "e": "end", "out": "wipe"},
        ], key=lambda rec: rec.get("t", 0))

    def test_section(self):
        marks = sg.CLEAVE_MARKS["25H"]
        self.assertEqual(printed(sg.show_cleave, load(self.pull())), (
            "CLEAVE\n"
            "    melee time  on her 12%, in her front half 0%, on a tomb 40%, on neither 48%: chilled beside a tomb 24%, "
            f"chilled between tombs 16%, chilled before the first tomb 8% [{marks['melee']}]\n"
            f"    ranged time  on her 84%, on a tomb 16%, hidden 0% [{marks['ranged']}]\n"
            "    damage a second, pets with their owners  melee 2.2k on her, 1.2k on tombs; ranged 4.4k on her, 2.0k on "
            f"tombs [{marks['dealt']}]\n"
            "    tombs  1 with another after them stood 15.0 s, 9.0 s over 40%, gone 4.0 s before the next, 0 under 3 s "
            f"[{marks['tombs']}]\n"
            "    ranged asked to help with a tomb  0.2 on average while one stands\n"
            f"    frozen without a beacon  2 in 1 of 1 pulls [{marks['frozen']}]\n"
            "    tomb 3:25.000 15.0s, 9.0s over, +4.0s to the next\n"
            "    tomb 3:44.000 1.0s, 1.0s over\n"))

    def test_a_melee_dealer_out_of_the_tombs_reach_hits_neither(self):
        row = sg.cleave_row(load(self.pull(beside=spot(3, 22))))
        self.assertEqual((row["time"]["melee", "on a tomb"], row["time"]["melee", "chilled beside a tomb"]), (0, 16000))

    def test_a_melee_dealer_in_her_front_half_is_told_apart(self):
        records = self.pull(snap(200000, row(SHIV, spot(340, 14))))
        self.assertEqual(sg.cleave_row(load(records))["time"]["melee", "in front of her"], 3000)

    def test_a_pets_hits_on_a_tomb_are_its_owners(self):
        pet = CREATURE | 970
        records = self.pull({"t": 1, "e": "unit", "g": pet, "en": 1, "n": "Wolf", "own": ARCANE},
                            {**dmg(209000, TOMB1, 1, pet), "a": 10000})
        self.assertEqual(sg.cleave_row(load(records))["dealt"]["ranged", "tomb"], 60000)

    def test_a_pull_without_a_last_phase(self):
        records = [rec for rec in self.pull() if rec.get("txt") != "last"]
        self.assertEqual(printed(sg.show_cleave, load(records)), "CLEAVE\n  no last phase in sg.phase\n")


class Light(unittest.TestCase):
    """Mend as a holy paladin. His beacon is on Bulwark, her tank, from 0:40.1; Aegis takes her at 3:30, Mend is silent
    from 3:31 to 3:32 and his beacon moves at 3:33."""

    @staticmethod
    def pull(*extra: dict) -> list[dict]:
        def beacon(when: int, guid: int, removed: int = 0) -> dict:
            return {**aura(when, guid, sg.BEACON_OF_LIGHT, removed=removed), "s": MEND}

        def heal(when: int, guid: int, spell: int) -> dict:
            return {"t": when, "e": "heal", "s": MEND, "d": guid, "sp": spell, "a": 9000, "oh": 0}

        def health(when: int, mana: int) -> dict:
            mend = row(MEND, spot(340, 22))
            mend[6] = mana
            return snap(when, row(BULWARK, spot(270, 18)), row(AEGIS, spot(90, 18)), mend)

        head, *rest = opening(3, "bossstate")
        roster = [{**member, "c": sg.CLASS_PALADIN if member["g"] == MEND else member["c"]} for member in head["roster"]]
        return sorted([
            {**head, "roster": roster}, *rest,
            {"t": 1, "e": "unit", "g": SINDRAGOSA, "en": 36853, "n": "Sindragosa", "lvl": 83, "b": 1},
            {"t": 1, "e": "spell", "sp": 48782, "n": "Holy Light"},
            {"t": 1, "e": "spell", "sp": sg.INFUSION_HOT, "n": "Flash of Light"},
            {"t": 1, "e": "spell", "sp": 53652, "n": "Holy Light"},
            note(50, BULWARK, "sg.tank", "1"),
            note(50, AEGIS, "sg.tank", "2"),
            note(100, BULWARK, "sg.phase", "ground"),
            health(100, 100),
            cast(40100, MEND, sg.BEACON_OF_LIGHT, target=BULWARK),
            beacon(40100, BULWARK),
            heal(100000, SHIV, 48782),
            heal(100010, BULWARK, 53652),
            heal(101000, SHIV, sg.INFUSION_HOT),
            health(199500, 80),
            note(200000, BULWARK, "sg.phase", "last"),
            note(210000, BULWARK, "sg.tank", "2"),
            note(210000, AEGIS, "sg.tank", "1"),
            note(211000, MEND, "sg.unchained", "carrier hold"),
            heal(210500, SHIV, 48782),
            heal(210510, BULWARK, 53652),
            note(212000, MEND, "sg.unchained", "none"),
            cast(213000, MEND, sg.BEACON_OF_LIGHT, target=AEGIS),
            beacon(213000, BULWARK, 1),
            beacon(213000, AEGIS),
            heal(214000, AEGIS, 48782),
            heal(215000, SHIV, 48782),
            health(219000, 45),
            *extra,
            {"t": 220000, "e": "end", "out": "wipe"},
        ], key=lambda rec: rec.get("t", 0))

    def test_section(self):
        marks = sg.LIGHT_MARKS["25H"]
        self.assertEqual(printed(sg.show_light, load(self.pull())), (
            "LIGHT\n"
            f"    ground  on her tank 80% of the paladin's time alive, off it able 20% [{marks['ground']}]\n"
            "    last  on her tank 85% of the paladin's time alive, off it able 10%, silent 5% "
            f"[{marks['last']}]\n"
            f"    new holders without it  2, it came to 2 after a median 21.5 s [{marks['waits']}]\n"
            f"    beacon casts  2.0 a paladin, 0 on the tank that had it for under 50 s [{marks['casts']}]\n"
            "    his 4 direct heals  50% reach her tank, 25% as a copy; 25% copied to the other, 25% without a copy "
            f"[{marks['heals']}]\n"
            f"    his mana  80% as the last phase starts, 45% at its 6th death or the end [{marks['mana']}]\n"))

    def test_a_beacon_cast_again_on_the_same_tank(self):
        casts = [cast(when, MEND, sg.BEACON_OF_LIGHT, target=BULWARK) for when in (70000, 125000)]
        self.assertEqual(sg.light_row(load(self.pull(*casts)))["again"], 1)

    def test_what_kept_it_off(self):
        low = snap(211900, row(AEGIS, spot(90, 18), hp=50))
        far = snap(211900, row(AEGIS, spot(90, 90)))
        blocks = {"in an ice block": aura(211900, MEND, sg.ICE_TOMB), "her tank out of reach": far, "her tank low": low}
        for why, record in blocks.items():
            with self.subTest(why):
                self.assertEqual(sg.light_row(load(self.pull(record)))["time"]["last", why], 1000)

    def test_a_dead_paladin_or_tank_is_not_timed(self):
        fallen = snap(215000, row(MEND, spot(340, 22), hp=0))
        self.assertEqual(sg.light_row(load(self.pull(fallen)))["time"]["last", "up"], 16000)

    def test_a_raid_without_a_holy_paladin(self):
        records = [{**rec, "roster": opening(3, "")[0]["roster"]} if rec.get("e") == "hdr" else rec
                   for rec in self.pull()]
        self.assertEqual(printed(sg.show_light, load(records)), "LIGHT\n  no holy paladin bot\n")

    def test_a_window_reads_it_with_the_jobs_it_is_given(self):
        with tempfile.TemporaryDirectory() as folder:
            root = pathlib.Path(folder)
            name = "631_1_sindragosa_1.ndjson"
            (root / name).write_text("".join(json.dumps(rec) + "\n" for rec in self.pull()), encoding="utf-8")
            report = root / "w1.md"
            report.write_text(f"| 1 | icch1 (A) | tr-1 | wipe | {name} |\n", encoding="utf-8")
            with mock.patch.object(sg, "ProcessPoolExecutor", side_effect=ThreadPoolExecutor) as pool:
                out = printed(sg.show_window, ["--window", "--jobs", "2", "--traces", folder, str(report)])
        pool.assert_called_once_with(2, initializer=sg.low_priority)
        self.assertIn("  the paladin's beacon: 1 pull(s)\n    ground  on her tank 80%", out)


class HealsAhead(unittest.TestCase):
    """The last phase from 3:20: Mend's timed Holy Light is under way at a swing on Bulwark at 3:21.8, the breath read
    at 30000 lands for 27000 at 3:25.6 and two swings with it kill Bulwark at 3:28 from 90%."""

    @staticmethod
    def pull(breath: int = 24000) -> list[dict]:
        def hit(when: int, size: int, spell: int = 0, absorbed: int = 0) -> dict:
            return {**dmg(when, BULWARK, spell), "a": size, "ab": absorbed}

        def health(when: int, mana: int) -> dict:
            mend = row(MEND, spot(340, 22))
            mend[6] = mana
            return snap(when, row(SINDRAGOSA, LAND, EAST, hp=30), row(BULWARK, spot(270, 18), hp=90), mend)

        return sorted([
            *opening(3, "bossstate"),
            {"t": 1, "e": "unit", "g": SINDRAGOSA, "en": 36853, "n": "Sindragosa", "lvl": 83, "b": 1},
            {"t": 1, "e": "spell", "sp": 48782, "n": "Holy Light"},
            {"t": 1, "e": "spell", "sp": 48825, "n": "Holy Shock"},
            note(100, BULWARK, "sg.phase", "ground"),
            hit(100000, 15000),
            health(199500, 80),
            note(200000, BULWARK, "sg.phase", "last"),
            cast(201000, MEND, 48782, 1000, BULWARK),
            note(201000, MEND, "sg.ahead", f"cast {BULWARK} by 950 size 15000 left 24"),
            hit(201800, 15000),
            note(202000, MEND, "sg.ahead", f"through {BULWARK}"),
            health(203000, 60),
            note(204000, BULWARK, "sg.breathhit", "30000"),
            note(205500, BULWARK, "sg.breathhit", "none"),
            hit(205570, breath, 73064, 3000),
            note(206000, MEND, "sg.spike", f"{BULWARK} with 48825 in 900 short 4000"),
            hit(207000, 15000),
            hit(208000, 9000),
            {"t": 208000, "e": "death", "g": BULWARK, "killer": SINDRAGOSA},
            health(220000, 40),
            {"t": 222000, "e": "end", "out": "wipe"},
        ], key=lambda rec: rec.get("t", 0))

    def test_section(self):
        marks = sg.AHEAD_MARKS["25H"]
        self.assertEqual(printed(sg.show_ahead, load(self.pull())), (
            "HEALS AHEAD\n"
            "    a tank dead within 4 s from 60% or more, the raid up  1 of 1 pulls, 1 deaths, 1 in the last phase, a "
            f"breath in 1, a cast heal under way at the first hit in 0 [{marks['bursts']}]\n"
            f"    a cast heal under way, last phase  33% of 3 swings, 0% of 1 breaths [{marks['last']}]\n"
            f"    the same on the ground, spikes alone  0% of 1 swings, - of 0 breaths [{marks['ground']}]\n"
            "    her breath against the size read as it began  1 landed at a median 90% of it, 0 over it [none over]\n"
            "    healer mana  80% and the lowest healer's median 80% as the last phase starts, 40% and the lowest "
            f"healer's median 40% at its 6th death or the end [{marks['mana']}]\n"
            f"    deaths before the first tank's in the last phase  0.00 a minute [{marks['lost']}]\n"
            "    heals ahead: 1 cast, 2.7 a minute; 1 through, 0 let go, 0 broken; the hit would have left a median "
            "24%\n"
            "    spike answers: Holy Shock 1; the tank a median 4k short\n"
            "    heals ahead landed on the tank they were for: 0, - overheal; - within 0.7 s of another healer's, - "
            "overheal\n"
            "    heals ahead let go: 0, 0 with the tank 20% or more down as they were due\n"
            "    heals ahead followed onto a later cast: 0 of 1, 0 of those let go\n"
            "    casts broken for a spike: 0\n"
            "    hits of 30% of a tank's health or more, the raid up: a cast heal under way at - of 0\n"
            "    cast ahead by  Mend 1\n"
            "    3:28.000 Bulwark: 3 hits in 2.4 s for 48k, a breath in them; no cast heal under way at the first\n"))

    def test_a_breath_past_its_read_size_is_counted(self):
        self.assertIn("1 landed at a median 110% of it, 1 over it", printed(sg.show_ahead, load(self.pull(30000))))

    def test_a_pull_without_a_last_phase_reads_its_ground(self):
        records = [rec for rec in self.pull() if rec.get("txt") != "last"]
        text = printed(sg.show_ahead, load(records))
        self.assertIn("the same on the ground, spikes alone  25% of 4 swings, 0% of 1 breaths", text)
        self.assertIn("healer mana  - as the last phase starts, - at its 6th death or the end", text)

    def test_normal_has_its_own_marks_and_10_man_none(self):
        for diff, size in ((1, "25N"), (0, "10N")):
            records = [{**rec, "diff": diff} if rec.get("e") == "hdr" else rec for rec in self.pull()]
            text = printed(sg.show_ahead, load(records))
            with self.subTest(size):
                self.assertEqual(sg.AHEAD_MARKS.get(size, {}).get("lost", "[was") in text, size == "25N")


class Targets(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(sg.show_targets, load(boss_pull())), (
            "TARGETS\n"
            "  per bot: spans of each resolver rule\n"
            "\n"
            "    Arcane  tomb 2\n"
            "    Bulwark  boss 1\n"
            "    Shiv  boss 2, chilled 1\n"))


class Drakes(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(sg.show_drakes, load(drakes_pull())), (
            "DRAKES\n"
            "  sg.drake.tank per tank: the drake it holds, from when\n"
            "    Aegis  Spinestalker 0:00.100\n"
            "    Bulwark  Rimefang 0:00.100\n"
            "  Rimefang up 1 time(s): 0:30.000 for 0:15.000\n"
            "  sg.drake.brake per bot: times braked, time held\n"
            "    Shiv  1, 0:05.000\n"
            "  per player: sg.drake.dodge rules, then Icy Blast and puddle hits\n"
            "    Arcane  dodges -  hit puddle 2\n"
            "    Mend  dodges puddle 1  hit -\n"
            "    Shiv  dodges blast 1, puddle 1  hit blast 1\n"
            "  sg.drake.stand per bot: the stands held in order (moves between two)\n"
            "    Mend  ranged rimefang/ranged rimefang alt (moved 1)\n"
            "    Shiv  melee rimefang/melee spinestalker (moved 1)\n"
            "  sg.drake.target per bot: spans of each resolver rule\n"
            "    Bulwark  owned 1\n"
            "    Shiv  brake 1, rimefang 2, spinestalker 1\n"
            "  sg.drake.defensive, each window: the tank, how long, what it offered and cast\n"
            "    0:20.000  Bulwark     0:04.000  offered shield wall; cast Shield Wall +0.5s\n"
            "  calls to a human tank  Shield Wall 0:25.000\n"))

    def test_a_boss_pull_has_no_drakes(self):
        self.assertEqual(printed(sg.show_drakes, load(boss_pull())),
                         "DRAKES\n  no sg.drake.* key written: not a drakes pull\n")


class Cheats(unittest.TestCase):
    def test_own_keys(self):
        self.assertEqual(printed(sg.show_cheats, load(boss_pull())), (
            "CHEATS\n"
            "  sg.heroicbuff  4 use(s) from 1:01.000\n"
            "    by  Bulwark 4\n"
            "    on  Arkos human\n"
            "  1 use(s) under other encounters' keys: icecrown_citadel.py --cheats\n"))


class Guide(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(sg.show_guide, load(guide_pull())), (
            "GUIDE\n"
            "  opening            PASS  Bulwark at 0:02.000  [a tank is her victim within 3 s of the pull]\n"
            "  first swing        n/a   no swing  [her first melee swing on a player after the pull lands on a "
            "tank]\n"
            "  fly-in hots        FAIL  0 of 2 tank(s)  [each tank carries a HoT or shield from her fly-in into the "
            "pull: a tick or absorb of Lifebloom, Power Word: Shield, Rejuvenation, Renew, Riptide, Sacred Shield in "
            "its first 3.5 s, none cast on it since]\n"
            "  melee flank        PASS  10% of 10 in front  [at most 10% of melee bot samples within 25 yd of her on "
            "the ground in her front half]\n"
            "  293 free flank     n/a   no free tank sample near her  [a free tank bot (sg.tank 2) on the ground "
            "casts nothing on her but Icy Grip's forced jump, and at most 10% of its samples within 25 yd of her "
            "lie within 30 deg of her facing, in her breath; not graded in the first 10 s of each ground phase nor "
            "for 16 s from each Icy Grip]\n"
            "  298 last flank     n/a   no graded free tank stand  [in the last phase a free tank bot (sg.tank 2) "
            "neither on its swap (sg.swap walk or taunt) nor hiding from Mystic Buffet or waiting off a beacon for "
            "its tomb holds no T or M stand (sg.stand) and casts nothing on her but Icy Grip's forced jump; its first "
            "1 s as the free tank not graded]\n"
            "  131 tail smash     FAIL  1 hit(s) over 1 cast(s)  [no Tail Smash hit on a bot]\n"
            "  front hits         PASS  0 Cleave, 0 Frost Breath  [no Cleave or Frost Breath of hers hits a non-tank "
            "bot while an untombed tank, bot or player, lives; hits with none left are counted apart]\n"
            "  cold step          PASS  27.0, 26.0 yd  [the holder stands 25-30 yd from her as each Blistering Cold "
            "lands]\n"
            "  cold drift         PASS  worst 1.0 yd over 2  [she moves at most 8 yd from a Blistering Cold's cast "
            "to 3 s after it lands, her chase to the holder's 27 yd step out]\n"
            "  cold hits          FAIL  1 over 2 cast(s)  [no Blistering Cold hit on a bot]\n"
            "  338 circle         n/a   no warlock bot  [every warlock bot has a usable Demonic Circle (sg.circle 1) "
            "as the pull starts, and each one Icy Grip pulls in on the ground carrying no Unchained Magic, Instability "
            "or beacon and running to no tomb's shadow casts Demonic Circle: Teleport before that Blistering Cold "
            "lands]\n"
            "  366 cold runs      n/a   no gripped melee or ranged DPS bot  [each melee DPS bot Icy Grip pulls in, "
            "carrying no Unchained Magic, Instability or beacon, runs its own line out (sg.cold step) or into a "
            "last-phase tomb's shadow (tomb) and stands 25-30 yd from her as that Blistering Cold lands; each such "
            "ranged DPS bot runs to its ground stand (own) or that shadow and stands over 25 yd from her; a warlock "
            "on its circle not graded]\n"
            "  367 leap           n/a   no hunter or mage bot  [each hunter or mage bot Icy Grip pulls in, carrying "
            "no Unchained Magic, Instability or beacon, casts Disengage (hunter) or Blink (mage) before that "
            "Blistering Cold lands; not graded where it cast that spell in the 25 s (Disengage) or 15 s (Blink) "
            "before the grip]\n"
            "  382 leap way       n/a   no leap sampled  [every Disengage and Blink on a Blistering Cold run flies "
            "within 60 deg of the way to its dodge spot]\n"
            "  383 ranged ground  n/a   no graded bot at a ground Blistering Cold  [while S (30 yd north of her "
            "landing spot) lies 28-36 yd off her, each ranged DPS bot but a heroic carrier stands within 3 yd of it "
            "before each ground Blistering Cold's grip and walks 3 yd or less in the 9 s after it lands]\n"
            "  383 healer ground  n/a   no graded bot at a ground Blistering Cold  [as 383 ranged ground for healer "
            "bots at H (29 yd north, 6 east of her landing spot), and the holder stays within 38 yd of H from the "
            "grip to 6 s after the Cold lands]\n"
            "  383 holder cold    PASS  0 death(s) over 2 cast(s)  [no holder dies from a Blistering Cold's cast to "
            "6 s after it lands]\n"
            "  cold button        n/a   no such Cold on a bot holder  [the bot holder casts a tank button from 1.5 s "
            "before each ground Blistering Cold before her first landing lands to 4 s after, or sg.defensive notes one "
            "still running there (covered), and at a later one that finds him under 50%; not graded where his ladder "
            "noted none ready and offered no button]\n"
            "  cold healers       n/a   no healer sample at a landing  [every living healer bot carrying no "
            "Unchained Magic stands within 41.5 yd of the holder as each Blistering Cold lands]\n"
            "  cold aura          n/a   no Frost Resistance Aura  [the holder carries a Frost Resistance Aura as "
            "each Blistering Cold lands, once a bot raised one]\n"
            "  cold cover         FAIL  0 of 1 window(s)  [Pain Suppression, Guardian Spirit or Hand of Sacrifice "
            "goes on or holds on the holder from 1.5 s before each ground Blistering Cold before her first landing "
            "lands to 4 s after, at a later one that finds him under 50%, and within 8 s of her first landing; not "
            "graded where every living healer bot free of Unchained Magic and "
            "tombs had its own on cooldown]\n"
            "  grip hots          n/a   no Icy Grip on a holder  [the holder carries a HoT or shield (Lifebloom, "
            "Power Word: Shield, Rejuvenation, Renew, Riptide, Sacred Shield) as each Icy Grip before the last phase "
            "lands]\n"
            "  chilled ground     PASS  worst 7 (Shiv)  [no non-tank bot past 8 Chilled to the Bone before the last "
            "phase]\n"
            "  chilled reset      PASS  worst 1 (Shiv)  [no non-tank bot carries more than 2 Chilled to the Bone "
            "into the last phase]\n"
            "  chilled last       FAIL  worst 6 (Shiv)  [no non-tank bot past 5 Chilled to the Bone in the last "
            "phase]\n"
            "  249 cloak          n/a   no rogue bot  [a rogue bot reaching its Chilled to the Bone stop (6 on the "
            "ground, 1 from her 38%, 4 in the last phase) casts Cloak of Shadows within 2 s, graded where it cast "
            "none in the 90 s before]\n"
            "  unchained hold     PASS  worst 3 (Shiv) over 1 carrier(s)  [no bot carrier past 3 Instability before "
            "the last phase]\n"
            "  244 unchained last FAIL  1 of 1 carrier(s) stacked  [in the last phase above 5% of her health a healer "
            "bot carrier holds at most 4 Instability, another bot 2, on heroic none, from 0.5 s after the "
            "phase or its Unchained Magic began; on normal some carrier stacks once one held it 3 s or more there "
            "without its own Divine Shield or Ice Block]\n"
            "  244 purge          n/a   no holy paladin or mage bot carried it  [a holy paladin or mage bot's first "
            "last-phase Unchained Magic above 5% of her health meets its own Divine Shield or Ice Block within 8 s; "
            "not graded where it cast either in the 5 min before, or was beaconed or tombed as it began]\n"
            "  244 free cast      n/a   she never read under 5% in the last phase  [under 5% of her health in the "
            "last phase, each bot carrying Unchained Magic for 3 s or more gains Instability there: it casts "
            "freely, on heroic outside the stop for an Icy Grip]\n"
            "  432 grip stop      n/a   no Icy Grip under 5%  [on heroic no bot gains Instability from 5 s before a "
            "last-phase Icy Grip under 5% of her health until its Blistering Cold lands, a save on the holder "
            "aside]\n"
            "  backlash           PASS  0 hit(s)  [no Backlash on a player carrying nothing]\n"
            "  368 places         n/a   no carrier place  [on heroic every carrier bot's place (sg.unchained spot N) "
            "is one of the balcony's six slots or the last-phase tomb's far shadow: healers 1, 2, 3, far (1 and 3 one "
            "place before the last phase), DPS 4, 5, 6, each role on its own first, or where it stood (spot park) while "
            "its Instability runs out]\n"
            "  383 carrier wait   n/a   no carrier picked again  [on heroic a carrier bot picked again within 6 s of "
            "its Unchained Magic running out on the ground went 5 yd or less farther from its place in between, its "
            "way back to it from a Blistering Cold aside; not graded with a Cold in between]\n"
            "  unchained grip     n/a   no Icy Grip  [heroic: no bot holds Instability as an Icy Grip lands before "
            "the last phase]\n"
            "  air covers         PASS  1 of 1 tomb set(s)  [each air phase's tombs land under Aura Mastery or "
            "Divine Sacrifice, cast up to 3 s before; a set no living bot had either ready for is not graded]\n"
            "  last covers        PASS  tomb 1 DS+Hymn, tomb 2 - (no Hymn ready), cold 1 AM  [last phase: tomb 1 "
            "under AM or DS and Hymn, tomb 2 under Hymn, Blistering Colds 1 and 2 under AM or DS; a cover no bot had "
            "ready is not graded]\n"
            "  cover deals        FAIL  4 of 5 cast  [each sg.raidcover deal is cast by its bot before the deal "
            "closes]\n"
            "  heroism            PASS  3:23.000 (+3.0s from it)  [the first Bloodlust or Heroism goes out within 15 "
            "s of the last phase]\n"
            "  299 cooldowns      FAIL  0 on air tombs, 1 elsewhere: Icy Veins 1  [before the last phase a DPS bot "
            "casts a burst cooldown only while its sg.target names an air tomb, and some do once an air phase "
            "came]\n"
            "  359 hold           n/a   no air tomb before a 4th blast  [no air tomb breaks before its phase's 4th "
            "Frost Bomb lands, and each stands at 20% or less as it lands]\n"
            "  356 break          n/a   no air tomb standing at a release  [every air tomb standing as its phase's "
            "hold (sg.tombhold) ends breaks within 4 s of it]\n"
            "  356 aoe            n/a   no bot of a class with a ground area spell  [in each air phase with two "
            "tombs or more, a bot of a class with a ground area spell casts one (Blizzard, Death and Decay, "
            "Flamestrike, Hurricane, Rain of Fire, Volley) before 4 s after the phase ends]\n"
            "  388 old tomb       FAIL  0 of 1 in time, 0.0 s before the next (worst 0.0), stood 20.0 s, 19.0 s over "
            "40%  [each last-phase tomb with another landing after it breaks 3 s or more before that landing, so its "
            "prisoner is off the spot; one whose prisoner asphyxiated or died first is not graded]\n"
            "  248 melee wear     n/a   no last-phase wear or chilled wait beside a tomb  [in the last phase a melee "
            "DPS bot waiting out Chilled to the Bone takes the newest tomb (sg.target wear) while it stands over "
            "50%: no chilled wait of 1 s or more starts beside one]\n"
            "  asphyxiation       PASS  worst 1 over 3 tomb(s), air 1, ground 0  [no player takes more than 3 "
            "Asphyxiation ticks in one tomb, the first coming about as the air phase's last bomb lands]\n"
            "  ice guard          n/a   no shielded prisoner  [every bot in an Ice Tomb keeps the tomb's shield "
            "against Frost damage (69700) until the tomb breaks or Asphyxiation begins: an attack order from inside "
            "strips it]\n"
            "  300 prisoner heals n/a   0 of 0 in reach healed, 0 of 1 healed  [an asphyxiating prisoner a healer "
            "bot stood within 2 yd of, at least 1 s before its last tick, gets a cast (not a proc) from a healer bot "
            "from a tick before its first: a heal sees its prisoner only from inside the ice block]\n"
            "  tomb victim        PASS  0 swing(s)  [her melee lands on no tombed player while an untombed tank bot "
            "lives]\n"
            "  356 melee tombs    n/a   no air tomb off her line with melee alive  [once she lands, a melee DPS bot "
            "takes an air tomb 40 deg or more off her line to her tank and over 10 yd from it within 5 s, graded "
            "where one stands there 2 s after touchdown]\n"
            "  384 tomb spot      FAIL  0 of 2, 31.8-31.8 yd from her  [each last-phase tomb lands within 3 yd of "
            "the one spot, 19 yd from her at 338 deg]\n"
            "  384 hide walk      n/a   no bot reached a tomb's shadow  [the median walk into the newest tomb's "
            "shadow of each role's last-phase Mystic Buffet hides is 15 yd or less]\n"
            "  384 moving         n/a   no bot sampled in a last phase  [each role's bots move 30% of the last phase "
            "or less]\n"
            "  384 frozen         PASS  0 caught  [no last-phase Frost Beacon freezes anyone but its own player]\n"
            "  384 holder sight   n/a   no holder healer bot sampled  [the holder's healer bots (sg.healer 1) spend "
            "10% of the last phase or less over 38 yd from him or with a tomb on the line between them]\n"
            "  385 last cold      PASS  hit nobody over 1 cast(s), 0 frozen, 0 of 0 behind a tomb  [no last-phase "
            "Blistering Cold hits a bot free to move, one in an Ice Tomb counted apart; with a tomb up the count in "
            "its shadow as the Cold lands is named]\n"
            "  407 ticks          n/a   no tick a tomb covered  [until the last phase's 6th death 70% of the ranged "
            "bots, 60% of the healers and 70% of the free tanks stand out of her sight at each Mystic Buffet cast a "
            "tomb covers, one up 1 s or more; melee skip some and are named]\n"
            "  407 stale hides    n/a   nobody hid at a covered cast  [until the last phase's 6th death at most 1% "
            "of the bots hiding at a Mystic Buffet cast a tomb covers are hit parked where they went before she moved "
            "over 0.5 yd]\n"
            "  388 hide heals     n/a   no healer bot sampled standing both in a hide and outside  [standing in a "
            "last-phase Mystic Buffet hide the healer bots cast at least 85% of what they cast standing outside one, "
            "by the share of half seconds with a cast running]\n"
            "  buffet cover       PASS  0 stranded hider(s) over 2 tomb(s)  [no last-phase tomb dies while a bot "
            "hiding behind it from Mystic Buffet (sg.hide buffet) still carries stacks; a tomb whose prisoner "
            "asphyxiated or died first is not graded]\n"
            "  buffet peak        PASS  worst 4 (Shiv); heal 1, melee 4, ranged 2  [no non-tank bot past 4 Mystic "
            "Buffet stacks]\n"
            "  swap stacks        PASS  worst 5 over 2 hold(s), 1 swap(s)  [the holder hands her over at 5 Mystic "
            "Buffet stacks or fewer: no last-phase holder carries more while another tank lives]\n"
            "  swap rhythm        FAIL  1 swap(s): longest hold 60 s, outgoing worst 5, incoming worst 0  [as in the "
            "video's kill: after the last phase's first swap each hold lasts 31 s or less while the other tank "
            "lives, the outgoing tank hands her over at 5 Mystic Buffet stacks or fewer and the incoming one takes "
            "her at 2 or fewer]\n"
            "  357 swap           PASS  1 of 1 swap(s) right after a breath, 0 breath(s) on both tanks  [each "
            "last-phase swap comes after a Frost Breath's cast ends and within 10 s of it, or of the phase's start "
            "where that breath came before it, and no last-phase breath hits both tanks]\n"
            "  246 breath buttons PASS  1 of 1  [each last-phase Frost Breath hitting a tank at 3+ Mystic Buffet "
            "stacks, by its damage rows, meets that tank's own button from 8 s before, one still running there "
            "(sg.defensive covered), or an external, due from 5 stacks or on a warrior or druid with no button "
            "ready; not graded where its ladder noted none ready and no external was due and ready]\n"
            "  399 low cover      n/a   no such dip  [in the last phase Pain Suppression, Guardian Spirit or Hand of "
            "Sacrifice lands on the holder within 2 s of its health falling under 35%, from a carrier too; graded "
            "where heals had not lifted it within 0.75 s, with none running on it and one ready on a living, untombed "
            "healer within 41.5 yd, Hand of Sacrifice within 31.5 yd at 50% health or more, under Unchained Magic "
            "80%]\n"
            "  432 sacrifice      n/a   no such dip  [in the last phase Hand of Sacrifice or a healer's own save "
            "lands on the holder within 2 s of its health falling under 35% with none running and none ready on a "
            "healer; graded as 399 low cover, with Hand of Sacrifice ready on a retribution paladin bot within 31.5 yd, "
            "at 50% health or more, under Unchained Magic 80%]\n"
            "  last beacons       FAIL  1 of 2  [every last-phase Frost Beacon on a bot sends it to the one tomb "
            "spot (sg.beacon 7)]\n"
            "  334 hold           FAIL  0 of 2  [from 5 to 15 s after the pull and after each landing she stands "
            "within 3 yd of her landing spot (10 yd after the pull, where her fly-in ends east of it), facing within "
            "45 deg of east: her side to the balcony]\n"
            "  balcony floor      PASS  0 death(s)  [no bot dies below the balcony floor (z under 150): no walk "
            "takes one off its edge]\n"
            "  air damage         PASS  1 of 1 air phase(s): 0.50%  [her snapshot health drops in each air phase: "
            "bots damage her while she rises, beacons or lands in their reach]\n"
            "  air tombs          FAIL  2 tomb(s) for 1 beacon(s)  [each air phase lands one Ice Tomb per Frost "
            "Beacon, none on a player caught in another's blast; a pair partner takes its partner's hit but no "
            "second tomb]\n"
            "  336 tomb pairs     PASS  1 of 1 air phase(s): 0 pair(s), 1 alone  [each air phase's tombs land in "
            "pairs, partners within 5 yd, at most one alone, and every pair at least 10 yd from the others]\n"
            "  heal split         n/a   fewer than two healer bots  [three of five healer bots heal the tanks and "
            "two the raid, the same share for fewer, counting the most healers dealt a duty at once]\n"
            "  tank heal          n/a   no walking healer bot in reach over 0 drop(s)  [a healer bot walking to its "
            "stand within 38 yd of an untombed tank as it drops under 50% stops to heal it (sg.stand heal, or under "
            "1 yd moved) within 1 s, or the tank is back over 50% first; unchained-held and beaconed healers not "
            "graded]\n"
            "  nitro              FAIL  2 used: cold 1, other 1  [every Nitro Boosts a bot uses runs a Blistering "
            "Cold, beacon or bomb walk that would arrive late]\n"
            "  spare mastery      n/a   not dealt  [the last phase's spare Aura Mastery goes out within 3 s of its "
            "deal]\n"))

    def test_a_melee_bot_on_the_tomb_off_her_line_passes_melee_tombs(self):
        line = next(line for line in sg.guide_lines(load(melee_pull(picked=True))) if line.tactic == "356 melee tombs")
        self.assertEqual((line.verdict, line.value), (sg.PASS, "1 of 1 landing(s), at most 1 bot(s)"))

    def test_a_tomb_under_her_body_is_a_melee_tomb(self):
        records = melee_pull(picked=True, behind=(HOLD[0] - 2.0, HOLD[1]))
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "356 melee tombs")
        self.assertEqual((line.verdict, line.value), (sg.PASS, "1 of 1 landing(s), at most 1 bot(s)"))

    def test_no_melee_bot_on_the_tomb_off_her_line_fails_melee_tombs(self):
        line = next(line for line in sg.guide_lines(load(melee_pull(picked=False)))
                    if line.tactic == "356 melee tombs")
        self.assertEqual((line.verdict, line.value), (sg.FAIL, "0 of 1 landing(s), at most 0 bot(s)"))

    def test_a_melee_tomb_lies_off_her_line_to_her_tank_and_clear_of_it(self):
        her, tank = (0, 4426.0, 2484.57, 0.0, 100), (0, 4436.0, 2484.57, 0.0, 100)
        self.assertTrue(sg.melee_tomb(her, tank, (0, 4426.0, 2471.57, 0.0, 30)))
        self.assertFalse(sg.melee_tomb(her, tank, (0, 4434.0, 2478.57, 0.0, 30)))
        self.assertFalse(sg.melee_tomb(her, tank, (0, 4430.0, 2478.57, 0.0, 30)))

    def test_hots_from_the_fly_in_on_both_tanks_pass(self):
        records = guide_pull() + [{"t": 1, "e": "spell", "sp": 48068, "n": "Renew"},
                                  {"t": 2000, "e": "heal", "s": MEND, "d": BULWARK, "sp": 48068, "a": 1000},
                                  {"t": 2100, "e": "abs", "s": MEND, "d": AEGIS, "sp": 48066, "a": 3000},
                                  {"t": 1, "e": "spell", "sp": 48066, "n": "Power Word: Shield"}]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "fly-in hots")
        self.assertEqual((line.verdict, line.value), (sg.PASS, "2 of 2 tank(s)"))

    def test_a_hot_cast_after_the_pull_is_no_fly_in_hot(self):
        records = guide_pull() + [{"t": 1, "e": "spell", "sp": 48068, "n": "Renew"},
                                  {"t": 2000, "e": "heal", "s": MEND, "d": BULWARK, "sp": 48068, "a": 1000},
                                  cast(500, MEND, 48068, target=AEGIS),
                                  {"t": 3500, "e": "heal", "s": MEND, "d": AEGIS, "sp": 48068, "a": 1000}]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "fly-in hots")
        self.assertEqual((line.verdict, line.value), (sg.FAIL, "1 of 2 tank(s)"))

    @staticmethod
    def guide_line(records: list[dict], tactic: str) -> tuple[str, str]:
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == tactic)
        return line.verdict, line.value

    @staticmethod
    def low_holder_pull() -> list[dict]:
        """The guide pull with its one ground Cold, after her first landing, finding the holder at 40%."""
        return guide_pull() + [snap(104000, row(BULWARK, spot(270, 18), hp=40))]

    def test_a_later_cold_owes_a_healthy_holder_nothing(self):
        self.assertEqual(self.guide_line(guide_pull(), "cold button"),
                         (sg.NONE, "no such Cold on a bot holder"))
        self.assertEqual(sg.covered_colds(load(guide_pull())), [])
        self.assertEqual(sg.covered_colds(load(self.low_holder_pull())), [(105000, BULWARK)])

    def test_a_cold_before_her_first_landing_owes_any_holder_cover(self):
        records = [rec for rec in guide_pull() if rec.get("k") != "sg.phase" or rec["t"] not in (50000, 92000)]
        self.assertEqual(sg.covered_colds(load(records)), [(105000, BULWARK)])

    def test_a_button_as_the_ground_cold_lands_passes(self):
        records = self.low_holder_pull() + [cast(104000, BULWARK, 871)]
        self.assertEqual(self.guide_line(records, "cold button"), (sg.PASS, "1 of 1"))

    def test_a_button_long_before_the_ground_cold_fails(self):
        records = self.low_holder_pull() + [cast(101000, BULWARK, 871)]
        self.assertEqual(self.guide_line(records, "cold button"), (sg.FAIL, "0 of 1"))

    def test_a_holder_whose_ladder_had_no_button_ready_is_not_graded(self):
        records = self.low_holder_pull() + [note(103000, BULWARK, "sg.defensive", "none"),
                                            note(109500, BULWARK, "sg.defensive", "idle")]
        self.assertEqual(self.guide_line(records, "cold button"), (sg.NONE, "no button ready at 1 landing(s)"))

    def test_a_running_button_the_ladder_notes_covered_passes(self):
        records = self.low_holder_pull() + [note(103000, BULWARK, "sg.defensive", "covered")]
        self.assertEqual(self.guide_line(records, "cold button"), (sg.PASS, "1 of 1"))

    def test_cleave_and_breath_on_non_tank_bots_fail_front_hits(self):
        records = guide_pull() + [dmg(30000, ARCANE, sg.CLEAVE), dmg(31000, SHIV, 73064),
                                  dmg(31000, BULWARK, sg.CLEAVE)]
        self.assertEqual(self.guide_line(records, "front hits"), (sg.FAIL, "1 Cleave, 1 Frost Breath"))

    def test_front_hits_with_no_tank_up_are_counted_apart(self):
        records = guide_pull() + [
            {"t": 29000, "e": "death", "g": BULWARK, "killer": SINDRAGOSA},
            aura(29000, AEGIS, sg.ICE_TOMB), aura(40000, AEGIS, sg.ICE_TOMB, removed=1),
            dmg(30000, ARCANE, sg.CLEAVE), dmg(31000, SHIV, 73064)]
        self.assertEqual(self.guide_line(records, "front hits"),
                         (sg.PASS, "0 Cleave, 0 Frost Breath; 2 with no tank up"))

    def test_a_human_tank_up_keeps_front_hits_graded(self):
        records = guide_pull() + [
            {"t": 29000, "e": "death", "g": BULWARK, "killer": SINDRAGOSA},
            aura(29000, AEGIS, sg.ICE_TOMB), aura(40000, AEGIS, sg.ICE_TOMB, removed=1),
            dmg(30000, ARCANE, sg.CLEAVE), dmg(31000, SHIV, 73064)]
        records[0]["roster"].append({"g": 7710, "n": "Warden", "r": "tank", "c": CLASS_WARRIOR, "h": 1})
        self.assertEqual(self.guide_line(records, "front hits"), (sg.FAIL, "1 Cleave, 1 Frost Breath"))

    def test_a_tricks_target_braked_and_struck_in_the_opening_is_counted(self):
        on_shiv = snap(21000, row(SINDRAGOSA, LAND, FACING, victim=SHIV))
        records = guide_pull() + [cast(15400, ARKOS, sg.TRICKS_THREAT, target=SHIV), on_shiv,
                                  note(20000, SHIV, "sg.brake", "1")]
        self.assertEqual(sg.opening_threat(load(records)), sg.OpeningThreat(1, 1, 1))
        self.assertEqual(sg.opening_threat(load(guide_pull())), sg.OpeningThreat(0, 0, 0))
        dead = guide_pull() + [{"t": 20000, "e": "death", "g": BULWARK, "killer": SINDRAGOSA}, on_shiv]
        self.assertEqual(sg.opening_threat(load(dead)).turned, 0)

    def test_her_first_swing_on_a_non_tank_as_she_lands_is_counted(self):
        tank, dealer = (dmg(92300, guid, None) for guid in (BULWARK, SHIV))
        self.assertEqual(sg.landing_swings(load(guide_pull() + [tank])), (1, 0))
        self.assertEqual(sg.landing_swings(load(guide_pull() + [dealer])), (1, 1))

    def test_a_healer_beside_the_holder_as_the_cold_lands_passes(self):
        records = guide_pull() + [snap(105000, row(BULWARK, spot(90, 27)), row(MEND, spot(40, 31)))]
        self.assertEqual(self.guide_line(records, "cold healers"), (sg.PASS, "1 of 1 over 2 cast(s)"))

    def test_a_healer_on_the_far_escape_as_the_cold_lands_fails(self):
        records = guide_pull() + [snap(105000, row(BULWARK, spot(90, 27)), row(MEND, spot(270, 30)))]
        self.assertEqual(self.guide_line(records, "cold healers"), (sg.FAIL, "0 of 1 over 2 cast(s)"))

    def test_a_holder_out_of_the_frost_aura_as_the_cold_lands_fails(self):
        records = guide_pull() + [{"t": 1, "e": "spell", "sp": 48945, "n": "Frost Resistance Aura"},
                                  aura(1000, BULWARK, 48945), aura(103000, BULWARK, 48945, removed=1),
                                  aura(1000, AEGIS, 48945)]
        self.assertEqual(self.guide_line(records, "cold aura"), (sg.FAIL, "1 of 2"))

    def test_an_aura_held_from_before_the_session_covers_the_cold(self):
        records = guide_pull() + [{"t": 1, "e": "spell", "sp": 48945, "n": "Frost Resistance Aura"},
                                  aura(110000, BULWARK, 48945, removed=1), aura(1000, AEGIS, 48945)]
        self.assertEqual(self.guide_line(records, "cold aura"), (sg.PASS, "2 of 2"))

    def test_externals_on_the_holder_at_the_cold_and_the_landing_pass(self):
        records = self.low_holder_pull() + [cast(93000, MEND, 6940, target=BULWARK),
                                            cast(104500, MEND, 33206, target=BULWARK)]
        self.assertEqual(self.guide_line(records, "cold cover"), (sg.PASS, "2 of 2 window(s)"))

    def test_windows_while_every_healer_waits_on_its_external_are_not_graded(self):
        records = self.low_holder_pull() + [cast(40000, MEND, 33206, target=MEND)]
        self.assertEqual(self.guide_line(records, "cold cover"), (sg.NONE, "no external ready at 2 window(s)"))

    def test_an_external_still_on_the_holder_covers_its_window(self):
        records = self.low_holder_pull() + [cast(90000, MEND, 33206, target=BULWARK), aura(90000, BULWARK, 33206),
                                            aura(99000, BULWARK, 33206, removed=1)]
        self.assertEqual(self.guide_line(records, "cold cover"),
                         (sg.PASS, "1 of 1 window(s), 1 with no external ready"))

    def test_a_shield_on_the_holder_as_the_grip_lands_passes(self):
        records = guide_pull() + [{"t": 1, "e": "spell", "sp": 48066, "n": "Power Word: Shield"},
                                  cast(99000, SINDRAGOSA, sg.ICY_GRIP), aura(97000, BULWARK, 48066)]
        self.assertEqual(self.guide_line(records, "grip hots"), (sg.PASS, "1 of 1 grip(s)"))

    def test_a_bare_holder_as_the_grip_lands_fails(self):
        records = guide_pull() + [cast(99000, SINDRAGOSA, sg.ICY_GRIP)]
        self.assertEqual(self.guide_line(records, "grip hots"), (sg.FAIL, "0 of 1 grip(s)"))

    def test_her_swing_on_a_tombed_player_while_a_tank_is_free_fails(self):
        records = guide_pull() + [dmg(58000, SHIV, 0)]
        self.assertEqual(self.guide_line(records, "tomb victim"), (sg.FAIL, "1 swing(s)"))

    def test_her_first_swing_on_a_tank_passes(self):
        records = guide_pull() + [dmg(-500, SHIV, 0), dmg(1500, BULWARK, 0), dmg(2500, SHIV, 0)]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "first swing")
        self.assertEqual((line.verdict, line.value), (sg.PASS, "Bulwark at 0:01.500"))

    def test_her_first_swing_on_a_melee_bot_fails(self):
        records = guide_pull() + [dmg(2500, BULWARK, 0), dmg(130, SHIV, 0)]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "first swing")
        self.assertEqual((line.verdict, line.value), (sg.FAIL, "Shiv at 0:00.130"))

    @staticmethod
    def broken_by(*gone: tuple[int, int]) -> list[dict]:
        records = [rec for rec in fourth_pull() if (rec.get("e"), rec.get("t")) != ("snap", 299800)]
        return records + [snap(when, [tomb, 4426.0, 2471.57, 203.4, 0.0, 2]) for tomb, when in gone]

    def test_tombs_broken_soon_after_the_release_pass_the_break(self):
        records = self.broken_by((TOMB1, 89000), (TOMB2, 91000))
        self.assertEqual(self.guide_line(records, "356 break"),
                         (sg.PASS, "2 of 2 in time, median 2.5 s, worst 3.5 s"))

    def test_a_tomb_broken_late_fails_the_break(self):
        records = self.broken_by((TOMB1, 89000), (TOMB2, 93000))
        self.assertEqual(self.guide_line(records, "356 break"),
                         (sg.FAIL, "1 of 2 in time, median 3.5 s, worst 5.5 s"))

    def test_a_tomb_standing_to_the_pulls_end_fails_the_break(self):
        self.assertEqual(self.guide_line(fourth_pull(), "356 break"), (sg.FAIL, "0 of 1 in time"))

    @staticmethod
    def aoe_pull(guid: int, kind: int, *extra: dict) -> list[dict]:
        records = fourth_pull() + [{"t": 1, "e": "spell", "sp": 42940, "n": "Blizzard"},
                                   {"t": 1, "e": "spell", "sp": 49938, "n": "Death and Decay"}, *extra]
        next(member for member in records[0]["roster"] if member["g"] == guid)["c"] = kind
        return records

    def test_a_blizzard_on_the_air_tombs_passes_the_aoe(self):
        records = self.aoe_pull(ARCANE, sg.CLASS_MAGE, cast(85000, ARCANE, 42940))
        self.assertEqual(self.guide_line(records, "356 aoe"), (sg.PASS, "1 cast(s), 1 of 1 air phase(s) with one"))

    def test_a_melee_death_knights_death_and_decay_counts_for_the_aoe(self):
        records = self.aoe_pull(SHIV, sg.CLASS_DEATH_KNIGHT, cast(93000, SHIV, 49938))
        self.assertEqual(self.guide_line(records, "356 aoe"), (sg.PASS, "1 cast(s), 1 of 1 air phase(s) with one"))

    def test_no_area_spell_on_the_air_tombs_fails_the_aoe(self):
        records = self.aoe_pull(ARCANE, sg.CLASS_MAGE, cast(97000, ARCANE, 42940))
        self.assertEqual(self.guide_line(records, "356 aoe"), (sg.FAIL, "0 cast(s), 0 of 1 air phase(s) with one"))

    def test_a_triggered_area_tick_is_no_aoe_cast(self):
        records = self.aoe_pull(ARCANE, sg.CLASS_MAGE, {"t": 85000, "e": "cast", "s": ARCANE, "sp": 42940,
                                                        "tgt": ARCANE, "tr": 1})
        self.assertEqual(self.guide_line(records, "356 aoe"), (sg.FAIL, "0 cast(s), 0 of 1 air phase(s) with one"))

    @staticmethod
    def places_pull(*spots: tuple[int, str]) -> list[dict]:
        records = [rec for rec in boss_pull() if rec.get("k") != "sg.unchained"]
        return records + [note(14000, guid, "sg.unchained", f"spot {slot}") for guid, slot in spots]

    def test_carriers_on_their_roles_slots_pass_the_places(self):
        self.assertEqual(self.guide_line(boss_pull(), "368 places"),
                         (sg.PASS, "2 of 2 on a place, 0 on the other role's, 0 parked"))

    def test_a_carrier_on_the_other_roles_slot_passes_the_places(self):
        self.assertEqual(self.guide_line(self.places_pull((MEND, "5"), (ARCANE, "6")), "368 places"),
                         (sg.PASS, "2 of 2 on a place, 1 on the other role's, 0 parked"))

    def test_a_healer_carrier_in_the_far_shadow_passes_the_places(self):
        self.assertEqual(self.guide_line(self.places_pull((MEND, "far"), (ARCANE, "4")), "368 places"),
                         (sg.PASS, "2 of 2 on a place, 0 on the other role's, 0 parked"))

    def test_a_carrier_on_an_old_rim_node_fails_the_places(self):
        self.assertEqual(self.guide_line(self.places_pull((MEND, "455"), (ARCANE, "4")), "368 places"),
                         (sg.FAIL, "1 of 2 on a place, 0 on the other role's, 0 parked"))

    def test_a_carrier_parked_where_it_stood_passes_the_places(self):
        self.assertEqual(self.guide_line(self.places_pull((MEND, "park"), (ARCANE, "4")), "368 places"),
                         (sg.PASS, "1 of 1 on a place, 0 on the other role's, 1 parked"))

    def test_a_normal_pull_grades_no_places(self):
        records = boss_pull()
        records[0]["diff"] = 1
        self.assertEqual(self.guide_line(records, "368 places"), (sg.NONE, "not heroic"))

    def test_a_swap_without_a_breath_before_it_fails_the_swap(self):
        records = [rec for rec in guide_pull() if (rec.get("e"), rec.get("t")) != ("cast", 236000)]
        self.assertEqual(self.guide_line(records, "357 swap"),
                         (sg.FAIL, "0 of 1 swap(s) right after a breath, 0 breath(s) on both tanks"))

    def test_a_breath_on_both_tanks_fails_the_swap(self):
        records = guide_pull() + [dmg(237700, AEGIS, 73064)]
        self.assertEqual(self.guide_line(records, "357 swap"),
                         (sg.FAIL, "1 of 1 swap(s) right after a breath, 1 breath(s) on both tanks"))

    def test_a_tank_taking_her_late_fails_the_opening(self):
        records = [rec for rec in guide_pull() if not (rec.get("e") == "snap" and 2000 <= rec["t"] <= 4000)]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "opening")
        self.assertEqual((line.verdict, line.value), (sg.FAIL, "Bulwark at 0:05.000"))

    def test_a_grip_landing_on_an_unstable_bot_fails(self):
        records = guide_pull() + [cast(126000, SINDRAGOSA, sg.ICY_GRIP), cast(160000, SINDRAGOSA, sg.ICY_GRIP),
                                  aura(130000, SHIV, sg.INSTABILITY, removed=1)]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "unchained grip")
        self.assertEqual((line.verdict, line.value), (sg.FAIL, "1, 0 unstable over 2 grip(s)"))

    def test_a_grip_after_the_instability_ran_out_passes(self):
        records = guide_pull() + [cast(160000, SINDRAGOSA, sg.ICY_GRIP), aura(130000, SHIV, sg.INSTABILITY, removed=1)]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "unchained grip")
        self.assertEqual((line.verdict, line.value), (sg.PASS, "0 unstable over 1 grip(s)"))

    def test_a_cast_landing_as_unchained_magic_lands_passes_the_last_phase(self):
        records = [rec for rec in guide_pull() if not (rec.get("e") == "aura" and rec["t"] == 215000)]
        records.append(aura(210300, ARCANE, sg.INSTABILITY, 1))
        self.assertEqual(self.guide_line(records, "244 unchained last"), (sg.PASS, "0 of 1 carrier(s) stacked"))

    def test_a_cast_landing_as_the_last_phase_begins_passes_and_a_later_one_fails(self):
        records = [rec for rec in guide_pull() if not (rec.get("e") == "aura" and rec["t"] == 215000)]
        records += [aura(190000, ARCANE, sg.UNCHAINED_MAGIC), aura(200400, ARCANE, sg.INSTABILITY, 1)]
        self.assertEqual(self.guide_line(records, "244 unchained last"), (sg.PASS, "0 of 1 carrier(s) stacked"))
        records.append(aura(200600, ARCANE, sg.INSTABILITY, 2))
        self.assertEqual(self.guide_line(records, "244 unchained last"), (sg.FAIL, "1 of 1 carrier(s) stacked"))

    def test_a_normal_carrier_passes_two_last_phase_stacks_and_fails_three(self):
        records = guide_pull() + [aura(216000, ARCANE, sg.INSTABILITY, 2)]
        records[0]["diff"] = 1
        self.assertEqual(self.guide_line(records, "244 unchained last"),
                         (sg.PASS, "worst 2 (Arcane) over 1 carrier(s)"))
        records.append(aura(217000, ARCANE, sg.INSTABILITY, 3))
        self.assertEqual(self.guide_line(records, "244 unchained last"),
                         (sg.FAIL, "worst 3 (Arcane) over 1 carrier(s)"))

    def test_a_normal_healer_carrier_passes_four_last_phase_stacks_and_fails_five(self):
        records = self.heroic_healer(4)
        records[0]["diff"] = 1
        self.assertEqual(self.guide_line(records, "244 unchained last"), (sg.PASS, "worst 4 (Mend) over 2 carrier(s)"))
        records.append(aura(235000, MEND, sg.INSTABILITY, 5))
        self.assertEqual(self.guide_line(records, "244 unchained last"), (sg.FAIL, "worst 5 (Mend) over 2 carrier(s)"))

    def test_a_normal_carrier_silent_through_the_last_phase_fails_unless_it_purged(self):
        records = [rec for rec in guide_pull() if not (rec.get("e") == "aura" and rec["t"] == 215000)]
        records[0]["diff"] = 1
        self.assertEqual(self.guide_line(records, "244 unchained last"),
                         (sg.FAIL, "no Instability over 1 carrier(s)"))
        records.append(cast(212000, ARCANE, sg.ICE_BLOCK))
        self.assertEqual(self.guide_line(records, "244 unchained last"),
                         (sg.PASS, "no Instability over 1 carrier(s)"))

    def test_heroic_stacks_above_five_percent_fail(self):
        records = guide_pull() + [snap(214000, row(SINDRAGOSA, LAND, FACING, hp=5.5))]
        self.assertEqual(self.guide_line(records, "244 unchained last"), (sg.FAIL, "1 of 1 carrier(s) stacked"))
        self.assertEqual(self.guide_line(records, "244 free cast"),
                         (sg.NONE, "she never read under 5% in the last phase"))

    @staticmethod
    def heroic_healer(stacks: int) -> list[dict]:
        return [rec for rec in guide_pull() if not (rec.get("e") == "aura" and rec["t"] == 215000)] + [
            aura(232000, MEND, sg.UNCHAINED_MAGIC), aura(234000, MEND, sg.INSTABILITY, stacks)]

    def test_a_heroic_healer_stacking_to_four_passes_the_last_phase(self):
        self.assertEqual(self.guide_line(self.heroic_healer(4), "244 unchained last"),
                         (sg.PASS, "1 of 2 carrier(s) stacked, 1 healer(s) to 4"))

    def test_a_heroic_healer_stacking_to_five_fails_the_last_phase(self):
        self.assertEqual(self.guide_line(self.heroic_healer(5), "244 unchained last"),
                         (sg.FAIL, "1 of 2 carrier(s) stacked, 1 healer(s) to 5"))

    def test_heroic_stacks_under_five_percent_are_free(self):
        records = guide_pull() + [snap(214000, row(SINDRAGOSA, LAND, FACING, hp=4.5))]
        self.assertEqual(self.guide_line(records, "244 unchained last"), (sg.PASS, "0 of 1 carrier(s) stacked"))
        self.assertEqual(self.guide_line(records, "244 free cast"), (sg.PASS, "1 of 1 carrier(s) cast"))

    def test_a_silent_carrier_under_five_percent_fails_the_free_cast(self):
        records = [rec for rec in guide_pull() if not (rec.get("e") == "aura" and rec["t"] == 215000)]
        records.append(snap(214000, row(SINDRAGOSA, LAND, FACING, hp=4.5)))
        self.assertEqual(self.guide_line(records, "244 free cast"), (sg.FAIL, "0 of 1 carrier(s) cast"))

    @staticmethod
    def low_grip(*extra: dict) -> list[dict]:
        records = [rec for rec in guide_pull() if not (rec["t"] == 250000 if "t" in rec else False)]
        return records + [cast(241000, SINDRAGOSA, 71049, 5000),
                          snap(212000, row(SINDRAGOSA, LAND, FACING, hp=4.5)), *extra]

    def test_a_carrier_casting_into_an_icy_grip_under_five_percent_fails_the_grip_stop(self):
        self.assertEqual(self.guide_line(self.low_grip(), "432 grip stop"), (sg.PASS, "0 cast(s) over 1 grip(s)"))
        for at in (235500, 244000):
            self.assertEqual(self.guide_line(self.low_grip(aura(at, ARCANE, sg.INSTABILITY)), "432 grip stop"),
                             (sg.FAIL, "1 cast(s) over 1 grip(s)"))

    def test_a_save_on_the_holder_passes_the_grip_stop(self):
        unstable = aura(244000, MEND, sg.INSTABILITY)
        for target, verdict in ((AEGIS, sg.PASS), (BULWARK, sg.FAIL)):
            save = cast(244000, MEND, sg.PAIN_SUPPRESSION, target=target)
            self.assertEqual(self.guide_line(self.low_grip(save, unstable), "432 grip stop")[0], verdict)

    def test_a_carrier_silent_for_an_icy_grip_is_not_asked_to_cast_freely(self):
        records = [rec for rec in self.low_grip() if not (rec.get("e") == "aura" and rec["t"] in (210000, 215000))]
        records.append(aura(231000, ARCANE, sg.UNCHAINED_MAGIC))
        self.assertEqual(self.guide_line(records, "244 free cast"), (sg.NONE, "no bot carried it there"))
        records[0]["diff"] = 1
        self.assertEqual(self.guide_line(records, "244 free cast"), (sg.FAIL, "0 of 1 carrier(s) cast"))

    @staticmethod
    def mage_arcane(*extra: dict) -> list[dict]:
        records = guide_pull() + [aura(90000, ARCANE, sg.ICE_TOMB, removed=1), *extra]
        next(member for member in records[0]["roster"] if member["g"] == ARCANE)["c"] = sg.CLASS_MAGE
        return records

    def test_a_mage_carrier_ice_blocking_in_the_last_phase_passes_the_purge(self):
        records = self.mage_arcane(cast(212000, ARCANE, sg.ICE_BLOCK))
        self.assertEqual(self.guide_line(records, "244 purge"), (sg.PASS, "1 of 1"))

    def test_a_mage_carrier_left_carrying_fails_the_purge(self):
        self.assertEqual(self.guide_line(self.mage_arcane(), "244 purge"), (sg.FAIL, "0 of 1"))

    def test_a_mage_whose_ice_block_went_earlier_is_not_graded(self):
        records = self.mage_arcane(cast(100000, ARCANE, sg.ICE_BLOCK))
        self.assertEqual(self.guide_line(records, "244 purge"), (sg.NONE, "none of 1 carrier(s) graded"))

    @staticmethod
    def last_tombs_at(first: tuple[float, float], second: tuple[float, float]) -> list[dict]:
        records = [rec for rec in guide_pull() if not (rec.get("e") == "snap" and rec["t"] in (210000, 229000, 230000))]
        return records + [her(209000), snap(210000, row(TOMB2, first)), snap(230000, row(TOMB3, second))]

    def test_last_phase_tombs_on_the_one_spot_pass(self):
        records = self.last_tombs_at(spot(338, 19), spot(341, 20))
        self.assertEqual(self.guide_line(records, "384 tomb spot"), (sg.PASS, "2 of 2, 19.0-20.0 yd from her"))

    def test_last_phase_tombs_on_the_old_two_spots_fail(self):
        records = self.last_tombs_at(spot(320, 27), spot(35, 28))
        self.assertEqual(self.guide_line(records, "384 tomb spot"), (sg.FAIL, "0 of 2, 27.0-28.0 yd from her"))

    def hiding(self, *walk: tuple[int, tuple[float, float]]) -> list[dict]:
        records = self.last_tombs_at(spot(333, 20), spot(333, 20))
        return records + [note(231000, SHIV, "sg.hide", f"buffet {counter(TOMB3)}"),
                          note(240000, SHIV, "sg.hide", "none"),
                          *(snap(when, row(SHIV, where), row(TOMB3, spot(333, 20))) for when, where in walk)]

    def test_a_short_walk_into_the_tombs_shadow_passes_the_hide_walk(self):
        records = self.hiding((230500, spot(0, 17)), (232000, spot(350, 20)), (233500, spot(334, 24)))
        self.assertEqual(self.guide_line(records, "384 hide walk"), (sg.PASS, "melee 12 yd over 1 hide(s)"))

    def test_a_long_walk_into_the_tombs_shadow_fails_the_hide_walk(self):
        records = self.hiding((230500, spot(80, 17)), (234000, spot(334, 24)))
        self.assertEqual(self.guide_line(records, "384 hide walk"), (sg.FAIL, "melee 33 yd over 1 hide(s)"))

    def test_a_hide_that_never_reaches_the_shadow_took_no_time(self):
        records = self.hiding((230500, spot(80, 17)), (234000, spot(40, 24)))
        self.assertEqual([walk.took for walk in sg.hide_walks(load(records)) if walk.role == "melee"], [None])

    def test_a_shadow_lies_behind_the_tomb_and_widens_with_range(self):
        seen, tomb = (0, 0.0, 0.0), (0, 20.0, 0.0)
        self.assertTrue(sg.behind_tomb(seen, tomb, (0, 28.0, 3.0)))
        self.assertFalse(sg.behind_tomb(seen, tomb, (0, 22.0, 3.0)))
        self.assertFalse(sg.behind_tomb(seen, tomb, (0, 12.0, 0.0)))

    def test_moving_counts_each_roles_share_of_the_last_phase(self):
        records = guide_pull() + [snap(when, row(ARCANE, spot(0, 30 + yards)), row(SHIV, spot(13, 17)))
                                  for when, yards in ((260000, 0), (261000, 3), (262000, 3), (263000, 3), (264000, 3))]
        self.assertEqual(self.guide_line(records, "384 moving"), (sg.PASS, "melee 0%, ranged 25%"))

    def test_a_role_on_the_move_fails_the_moving(self):
        records = guide_pull() + [snap(when, row(ARCANE, spot(0, yards)))
                                  for when, yards in ((260000, 30), (261000, 33), (262000, 36), (263000, 36))]
        self.assertEqual(self.guide_line(records, "384 moving"), (sg.FAIL, "ranged 67%"))

    def test_only_beaconed_players_frozen_passes(self):
        self.assertEqual(self.guide_line(guide_pull(), "384 frozen"), (sg.PASS, "0 caught"))

    def test_a_player_frozen_without_its_own_beacon_fails(self):
        records = [rec for rec in guide_pull() if rec.get("sp") != sg.FROST_BEACON or rec["d"] != SHIV]
        self.assertEqual(self.guide_line(records + [aura(230000, SHIV, sg.ICE_TOMB)], "384 frozen"),
                         (sg.FAIL, "1 caught: Shiv (melee)"))

    def holder_healer(self, where: tuple[float, float]) -> tuple[str, str]:
        records = [rec for rec in self.last_tombs_at(spot(333, 20), spot(333, 20)) if rec.get("e") != "end"]
        records += [note(1000, MEND, "sg.healer", "1"), {"t": 212000, "e": "end", "out": "wipe"},
                    *(snap(when, row(MEND, where), row(BULWARK, spot(270, 5)), row(TOMB2, spot(333, 20)))
                      for when in range(200000, 212000, 1000))]
        return self.guide_line(records, "384 holder sight")

    def test_a_holder_healer_with_a_clear_line_passes(self):
        self.assertEqual(self.holder_healer(spot(324, 34)), (sg.PASS, "0%: 0% out of reach, 0% behind a tomb"))

    def test_a_holder_healer_behind_the_tomb_from_the_holder_fails(self):
        self.assertEqual(self.holder_healer(spot(343, 32)), (sg.FAIL, "100%: 0% out of reach, 100% behind a tomb"))

    def test_a_holder_healer_out_of_reach_fails(self):
        self.assertEqual(self.holder_healer(spot(45, 38)), (sg.FAIL, "100%: 100% out of reach, 0% behind a tomb"))

    def test_a_last_phase_cold_names_its_hits_and_the_bots_in_the_shadow(self):
        records = self.last_tombs_at(spot(333, 20), spot(333, 20)) + [
            aura(240000, ARCANE, sg.ICE_TOMB, removed=1),
            *(snap(when, row(TOMB3, spot(333, 20)), row(SHIV, spot(333, 28)), row(ARCANE, spot(0, 30)))
              for when in (254000, 256000))]
        self.assertEqual(self.guide_line(records, "385 last cold"),
                         (sg.PASS, "hit nobody over 1 cast(s), 0 frozen, 1 of 2 behind a tomb"))
        self.assertEqual(self.guide_line(records + [dmg(255000, ARCANE, 71049)], "385 last cold"),
                         (sg.FAIL, "hit ranged 1 over 1 cast(s), 0 frozen, 1 of 2 behind a tomb"))
        self.assertEqual(self.guide_line(records + [dmg(255000, SHIV, 71049)], "385 last cold"),
                         (sg.PASS, "hit nobody over 1 cast(s), 1 frozen, 1 of 2 behind a tomb"))

    @staticmethod
    def free_tank_hide(hide_at: int, *extra: dict) -> list[dict]:
        return guide_pull() + [aura(225000, AEGIS, 72530, 1), *extra,
                               note(hide_at, AEGIS, "sg.hide", f"buffet {counter(TOMB3)}"),
                               note(239000, AEGIS, "sg.hide", "none")]

    def test_free_hides_name_the_arrival_and_reset(self):
        records = [rec for rec in self.free_tank_hide(230500, snap(233000, row(AEGIS, spot(35, 31))),
                                                      aura(236000, AEGIS, 72530, removed=1))
                   if (rec.get("e"), rec.get("t")) != ("snap", 230000)]
        records.append(snap(230000, row(TOMB2, spot(140, 31), hp=25), row(TOMB3, spot(35, 28))))
        self.assertEqual(sg.free_hides(load(records)), [sg.FreeHide(AEGIS, TOMB3, 230000, 230500, 233000, 236000)])

    @staticmethod
    def stranded(*extra: dict) -> list[dict]:
        return guide_pull() + [note(225000, SHIV, "sg.hide", f"buffet {counter(TOMB2)}"),
                               note(235000, SHIV, "sg.hide", "none"), *extra]

    def test_a_tomb_dying_under_a_stacked_hider_fails_the_cover(self):
        self.assertEqual(self.guide_line(self.stranded(), "buffet cover"),
                         (sg.FAIL, "1 stranded hider(s) over 2 tomb(s)"))

    def test_a_tomb_whose_prisoner_asphyxiated_is_not_graded(self):
        records = self.stranded(aura(225000, MEND, sg.ASPHYXIATION))
        self.assertEqual(self.guide_line(records, "buffet cover"), (sg.PASS, "0 stranded hider(s) over 1 tomb(s)"))

    def test_a_hider_with_no_stack_left_is_not_stranded(self):
        records = self.stranded(aura(228000, SHIV, 72530, removed=1))
        self.assertEqual(self.guide_line(records, "buffet cover"), (sg.PASS, "0 stranded hider(s) over 2 tomb(s)"))

    @staticmethod
    def old_tomb(freed: int, *extra: dict) -> list[dict]:
        records = [rec for rec in guide_pull() if not (rec.get("e") == "snap" and rec["t"] in (229000, 230000))]
        return records + [snap(217000, row(TOMB2, spot(140, 31), hp=38)),
                          snap(freed - 300, row(TOMB2, spot(140, 31), hp=5)),
                          aura(freed, MEND, sg.ICE_TOMB, removed=1), snap(230000, row(TOMB3, spot(215, 31))), *extra]

    def test_an_old_tomb_broken_before_the_next_landing_passes(self):
        self.assertEqual(self.guide_line(self.old_tomb(226000), "388 old tomb"),
                         (sg.PASS, "1 of 1 in time, 4.0 s before the next (worst 4.0), stood 16.0 s, 7.0 s over 40%"))

    def test_an_old_tomb_breaking_as_the_next_one_lands_fails(self):
        self.assertEqual(self.guide_line(self.old_tomb(228800), "388 old tomb"),
                         (sg.FAIL, "0 of 1 in time, 1.2 s before the next (worst 1.2), stood 18.8 s, 7.0 s over 40%"))

    def test_an_old_tomb_opened_for_a_dying_prisoner_is_not_graded(self):
        records = self.old_tomb(219000, aura(218000, MEND, sg.ASPHYXIATION))
        self.assertEqual(self.guide_line(records, "388 old tomb"),
                         (sg.NONE, "no last-phase tomb followed by another"))
        self.assertEqual(sg.last_lives(load(records))[0],
                         sg.TombLife(TOMB2, 210000, 219000, 7000, 11000, True, False, 1))

    @staticmethod
    def hiding_healer(*casts: int) -> list[dict]:
        records = [rec for rec in guide_pull() if rec.get("e") != "end" and not (
            rec.get("t", 0) >= 200000 and rec.get("e") in ("aura", "cast") and MEND in (rec.get("d"), rec.get("s")))]
        return records + [note(200000, MEND, "sg.hide", f"buffet {counter(TOMB2)}"),
                          note(206000, MEND, "sg.hide", "none"),
                          *(snap(when, row(MEND, spot(0, 30))) for when in range(199500, 212000, 500)),
                          *(cast(when, MEND, 48068, 1500) for when in casts),
                          {"t": 212000, "e": "end", "out": "wipe"}]

    def test_a_healer_casting_in_its_hide_as_outside_passes_the_hide_heals(self):
        records = self.hiding_healer(200000, 202000, 206000, 208000)
        self.assertEqual(self.guide_line(records, "388 hide heals"), (sg.PASS, "casting 50% of a hide, 50% outside"))

    def test_a_healer_idle_in_its_hide_fails_the_hide_heals(self):
        records = self.hiding_healer(200000, 206000, 208000)
        self.assertEqual(self.guide_line(records, "388 hide heals"), (sg.FAIL, "casting 25% of a hide, 50% outside"))

    @staticmethod
    def free_tank_at(deg: float, *extra: dict) -> list[dict]:
        return guide_pull() + [snap(when, row(SINDRAGOSA, LAND, EAST), row(AEGIS, spot(deg, 18)))
                               for when in range(120000, 130000, 1000)] + list(extra)

    def test_a_free_tank_on_her_flank_passes(self):
        self.assertEqual(self.guide_line(self.free_tank_at(225), "293 free flank"),
                         (sg.PASS, "0% of 10 in her breath, 0 cast(s) on her"))

    def test_a_free_tank_on_the_melee_side_passes(self):
        self.assertEqual(self.guide_line(self.free_tank_at(13), "293 free flank"),
                         (sg.PASS, "0% of 10 in her breath, 0 cast(s) on her"))

    def test_a_free_tank_in_her_breath_fails(self):
        self.assertEqual(self.guide_line(self.free_tank_at(285), "293 free flank"),
                         (sg.FAIL, "100% of 10 in her breath, 0 cast(s) on her"))

    def test_a_free_tank_casting_on_her_fails(self):
        records = self.free_tank_at(225, cast(125000, AEGIS, 48827, target=SINDRAGOSA))
        self.assertEqual(self.guide_line(records, "293 free flank"),
                         (sg.FAIL, "0% of 10 in her breath, 1 cast(s) on her"))

    def test_icy_grips_forced_jump_is_no_cast_of_the_free_tank(self):
        records = self.free_tank_at(225, cast(125000, AEGIS, sg.ICY_GRIP_JUMP, target=SINDRAGOSA))
        self.assertEqual(self.guide_line(records, "293 free flank"),
                         (sg.PASS, "0% of 10 in her breath, 0 cast(s) on her"))

    def test_a_free_tank_pulled_in_by_icy_grip_is_not_graded(self):
        records = self.free_tank_at(13, cast(118000, SINDRAGOSA, sg.ICY_GRIP))
        self.assertEqual(self.guide_line(records, "293 free flank"), (sg.NONE, "no free tank sample near her"))

    @staticmethod
    def last_free_tank(stand: str, *extra: dict) -> list[dict]:
        return guide_pull() + [note(200000, AEGIS, "sg.stand", stand), note(230000, AEGIS, "sg.stand", "none"),
                               *extra]

    def test_a_last_phase_free_tank_at_its_flank_passes(self):
        self.assertEqual(self.guide_line(self.last_free_tank("F"), "298 last flank"),
                         (sg.PASS, "29 s at F, 0 s at T or M, 0 cast(s) on her"))

    def test_a_last_phase_free_tank_at_the_melee_stand_fails(self):
        self.assertEqual(self.guide_line(self.last_free_tank("M"), "298 last flank"),
                         (sg.FAIL, "0 s at F, 29 s at T or M, 0 cast(s) on her"))

    def test_the_swap_walk_to_t_is_not_graded(self):
        records = self.last_free_tank("F", note(220000, AEGIS, "sg.swap", "walk"), note(220000, AEGIS, "sg.stand", "T"),
                                      note(230000, AEGIS, "sg.swap", "none"))
        self.assertEqual(self.guide_line(records, "298 last flank"),
                         (sg.PASS, "19 s at F, 0 s at T or M, 0 cast(s) on her"))

    def test_a_last_phase_free_tank_casting_on_her_fails(self):
        records = self.last_free_tank("F", cast(215000, AEGIS, 48827, target=SINDRAGOSA))
        self.assertEqual(self.guide_line(records, "298 last flank"),
                         (sg.FAIL, "29 s at F, 0 s at T or M, 1 cast(s) on her"))

    def test_a_burst_on_an_air_tomb_passes_the_cooldowns(self):
        records = [rec for rec in guide_pull() if (rec.get("e"), rec.get("t")) != ("cast", 150000)]
        records += [note(59000, ARCANE, "sg.target", f"tomb {counter(TOMB1)}"), cast(60000, ARCANE, 12472),
                    note(70000, ARCANE, "sg.target", "none")]
        self.assertEqual(self.guide_line(records, "299 cooldowns"), (sg.PASS, "1 on air tombs, 0 elsewhere"))

    def test_no_burst_on_an_air_tomb_fails_the_cooldowns(self):
        records = [rec for rec in guide_pull() if (rec.get("e"), rec.get("t")) != ("cast", 150000)]
        self.assertEqual(self.guide_line(records, "299 cooldowns"), (sg.FAIL, "0 on air tombs, 0 elsewhere"))

    @staticmethod
    def air_hold(*extra: dict) -> list[dict]:
        return guide_pull() + [
            note(60000, BULWARK, "sg.tombhold", "1"), note(88000, BULWARK, "sg.tombhold", "0"),
            note(61000, MEND, "sg.bombs", "1"), note(67000, MEND, "sg.bombs", "2"), note(73000, MEND, "sg.bombs", "3"),
            *extra]

    @staticmethod
    def blasted(health: float, *extra: dict) -> list[dict]:
        return Guide.air_hold(note(79000, MEND, "sg.bombs", "4"), snap(84000, row(TOMB1, spot(140, 31), hp=health)),
                              snap(88000, row(TOMB1, spot(140, 31), hp=health)), *extra)

    def test_an_air_tomb_near_its_floor_at_the_4th_blast_passes_the_hold(self):
        self.assertEqual(self.guide_line(self.blasted(15), "359 hold"),
                         (sg.PASS, "1 worn, 0 high, 0 broken before the 4th blast, median 15% at it"))

    def test_an_air_tomb_far_over_its_floor_at_the_4th_blast_fails_the_hold(self):
        self.assertEqual(self.guide_line(self.blasted(25), "359 hold"),
                         (sg.FAIL, "0 worn, 1 high, 0 broken before the 4th blast, median 25% at it"))

    def test_an_air_tomb_gone_before_the_4th_blast_fails_the_hold(self):
        records = self.blasted(15, {"t": 1, "e": "unit", "g": TOMB4, "en": 36980, "n": "Ice Tomb"},
                               snap(58000, row(TOMB4, spot(120, 31))), snap(79000, row(TOMB4, spot(120, 31), hp=3)))
        self.assertEqual(self.guide_line(records, "359 hold"),
                         (sg.FAIL, "1 worn, 0 high, 1 broken before the 4th blast, median 15% at it"))

    def test_a_phase_without_its_4th_marker_is_not_graded(self):
        records = self.air_hold(snap(88000, row(TOMB1, spot(140, 31), hp=15)))
        self.assertEqual(self.guide_line(records, "359 hold"), (sg.NONE, "no air tomb before a 4th blast"))

    @staticmethod
    def prisoner(healer_yd: float, *extra: dict) -> list[dict]:
        cell = spot(140, 31)
        return guide_pull() + [dmg(81000, ARCANE, sg.ASPHYXIATION), dmg(82000, ARCANE, sg.ASPHYXIATION),
                               snap(80000, row(ARCANE, cell), row(MEND, (cell[0] + healer_yd, cell[1]))), *extra]

    def test_a_healer_inside_the_block_healing_its_prisoner_passes(self):
        records = self.prisoner(1.0, cast(80500, MEND, 2061, target=ARCANE))
        self.assertEqual(self.guide_line(records, "300 prisoner heals"),
                         (sg.PASS, "1 of 1 in reach healed, 1 of 1 healed"))

    def test_a_healer_inside_the_block_not_healing_its_prisoner_fails(self):
        self.assertEqual(self.guide_line(self.prisoner(1.0), "300 prisoner heals"),
                         (sg.FAIL, "0 of 1 in reach healed, 0 of 1 healed"))

    def test_a_proc_on_the_prisoner_is_no_heal(self):
        records = self.prisoner(1.0, {"t": 80500, "e": "cast", "s": MEND, "sp": 48111, "tgt": ARCANE, "tr": 1})
        self.assertEqual(self.guide_line(records, "300 prisoner heals"),
                         (sg.FAIL, "0 of 1 in reach healed, 0 of 1 healed"))

    def test_a_healer_outside_the_block_is_not_graded(self):
        self.assertEqual(self.guide_line(self.prisoner(3.5), "300 prisoner heals"),
                         (sg.NONE, "0 of 0 in reach healed, 0 of 1 healed"))

    def test_a_holder_stacking_past_five_before_its_swap_fails(self):
        records = guide_pull() + [aura(238000, BULWARK, 72530, 7)]
        self.assertEqual(self.guide_line(records, "swap stacks"), (sg.FAIL, "worst 7 over 2 hold(s), 1 swap(s)"))

    def test_holder_stacks_with_no_other_tank_alive_are_free(self):
        records = guide_pull() + [aura(238000, BULWARK, 72530, 7),
                                  {"t": 237000, "e": "death", "g": AEGIS, "killer": SINDRAGOSA}]
        self.assertEqual(self.guide_line(records, "swap stacks"), (sg.PASS, "worst 5 over 2 hold(s), 1 swap(s)"))

    @staticmethod
    def swapping(*extra: dict) -> list[dict]:
        return guide_pull() + [note(265000, AEGIS, "sg.tank", "2"), note(265000, BULWARK, "sg.tank", "1"),
                               note(290000, AEGIS, "sg.tank", "1"), note(290000, BULWARK, "sg.tank", "2"), *extra]

    def test_swaps_name_both_tanks_stacks_and_the_reset(self):
        records = self.swapping(aura(245000, BULWARK, 72530, removed=1), aura(260000, AEGIS, 72530, 3))
        self.assertEqual(sg.last_swaps(load(records)), [sg.Swap(240000, BULWARK, AEGIS, 5, 0, 5000),
                                                        sg.Swap(265000, AEGIS, BULWARK, 3, 0, None),
                                                        sg.Swap(290000, BULWARK, AEGIS, 0, 3, None)])

    def test_short_holds_at_few_stacks_keep_the_rhythm(self):
        records = self.swapping(aura(245000, BULWARK, 72530, removed=1), aura(260000, AEGIS, 72530, 2),
                                aura(270000, AEGIS, 72530, removed=1))
        self.assertEqual(self.guide_line(records, "swap rhythm"),
                         (sg.PASS, "3 swap(s): longest hold 25 s, outgoing worst 5, incoming worst 0"))

    def test_taking_her_back_at_three_stacks_breaks_the_rhythm(self):
        records = self.swapping(aura(245000, BULWARK, 72530, removed=1), aura(260000, AEGIS, 72530, 3))
        self.assertEqual(self.guide_line(records, "swap rhythm"),
                         (sg.FAIL, "3 swap(s): longest hold 25 s, outgoing worst 5, incoming worst 3"))

    def test_a_hold_is_not_timed_past_the_other_tanks_death(self):
        records = guide_pull() + [{"t": 250000, "e": "death", "g": BULWARK, "killer": SINDRAGOSA}]
        self.assertEqual(self.guide_line(records, "swap rhythm"),
                         (sg.PASS, "1 swap(s): longest hold 10 s, outgoing worst 5, incoming worst 0"))

    def test_last_beacons_on_the_one_spot_pass(self):
        records = guide_pull() + [note(223200, ARCANE, "sg.beacon", "7")]
        self.assertEqual(self.guide_line(records, "last beacons"), (sg.PASS, "2 of 2"))

    def test_a_last_beacon_on_the_old_second_spot_fails(self):
        records = guide_pull() + [note(223200, ARCANE, "sg.beacon", "8")]
        self.assertEqual(self.guide_line(records, "last beacons"), (sg.FAIL, "1 of 2"))

    def test_a_breath_on_a_tank_at_three_stacks_needs_its_own_button(self):
        records = guide_pull() + [aura(257000, AEGIS, 72530, 3), cast(255000, MEND, 33206, target=AEGIS)]
        self.assertEqual(self.guide_line(records, "246 breath buttons"), (sg.FAIL, "1 of 2"))
        records.append(cast(257500, AEGIS, 871))
        self.assertEqual(self.guide_line(records, "246 breath buttons"), (sg.PASS, "2 of 2"))

    def test_an_external_counts_from_five_stacks(self):
        records = guide_pull() + [aura(257000, AEGIS, 72530, 5), cast(255000, MEND, 33206, target=AEGIS)]
        self.assertEqual(self.guide_line(records, "246 breath buttons"), (sg.PASS, "2 of 2"))

    def test_a_warrior_with_no_button_ready_needs_an_external_from_three_stacks(self):
        records = guide_pull() + [aura(257000, AEGIS, 72530, 3), note(250000, AEGIS, "sg.defensive", "none"),
                                  note(262000, AEGIS, "sg.defensive", "idle"),
                                  aura(240000, MEND, sg.ICE_TOMB, removed=1)]
        next(member for member in records[0]["roster"] if member["g"] == AEGIS)["c"] = CLASS_WARRIOR
        self.assertEqual(self.guide_line(records, "246 breath buttons"), (sg.FAIL, "1 of 2"))
        records.append(cast(255000, MEND, 33206, target=AEGIS))
        self.assertEqual(self.guide_line(records, "246 breath buttons"), (sg.PASS, "2 of 2"))

    def test_a_paladin_with_no_button_ready_waits_for_five_stacks(self):
        records = guide_pull() + [aura(257000, AEGIS, 72530, 3), note(250000, AEGIS, "sg.defensive", "none"),
                                  note(262000, AEGIS, "sg.defensive", "idle"),
                                  aura(240000, MEND, sg.ICE_TOMB, removed=1)]
        self.assertEqual(self.guide_line(records, "246 breath buttons"), (sg.PASS, "1 of 1, 1 with no button ready"))

    def test_hard_breaths_name_what_the_tank_had_and_its_death(self):
        records = guide_pull() + [aura(257000, AEGIS, 72530, 3), note(250000, AEGIS, "sg.defensive", "none"),
                                  note(262000, AEGIS, "sg.defensive", "idle"),
                                  aura(240000, MEND, sg.ICE_TOMB, removed=1),
                                  {"t": 259600, "e": "death", "g": AEGIS, "killer": SINDRAGOSA}]
        first, second = sg.hard_breaths(load(records))
        self.assertTrue(first.own and not first.died)
        self.assertEqual((second.tank, second.stacks, second.own, second.external, second.bare, second.spare,
                          second.died), (AEGIS, 3, False, False, True, True, True))

    def test_a_breath_cast_naming_a_tank_it_never_hit_is_not_graded(self):
        records = [rec for rec in guide_pull() if (rec.get("e"), rec.get("t")) != ("dmg", 237600)]
        self.assertEqual(self.guide_line(records, "246 breath buttons"), (sg.NONE, "no breath on a tank at 3+ stacks"))

    def test_a_breath_whose_ladder_had_no_button_ready_is_not_graded(self):
        records = guide_pull() + [aura(257000, AEGIS, 72530, 3), note(250000, AEGIS, "sg.defensive", "none"),
                                  note(262000, AEGIS, "sg.defensive", "idle")]
        self.assertEqual(self.guide_line(records, "246 breath buttons"), (sg.PASS, "1 of 1, 1 with no button ready"))

    def test_a_running_button_the_ladder_notes_covered_passes_the_breath(self):
        records = guide_pull() + [aura(257000, AEGIS, 72530, 3), note(255000, AEGIS, "sg.defensive", "covered")]
        self.assertEqual(self.guide_line(records, "246 breath buttons"), (sg.PASS, "2 of 2"))

    def test_a_five_stack_breath_is_graded_while_a_healer_has_its_external(self):
        records = guide_pull() + [aura(257000, AEGIS, 72530, 5), note(250000, AEGIS, "sg.defensive", "none"),
                                  aura(240000, MEND, sg.ICE_TOMB, removed=1)]
        self.assertEqual(self.guide_line(records, "246 breath buttons"), (sg.FAIL, "1 of 2"))
        records.append(cast(200000, MEND, 33206, target=BULWARK))
        self.assertEqual(self.guide_line(records, "246 breath buttons"), (sg.PASS, "1 of 1, 1 with no button ready"))

    def test_a_chilled_melee_waiting_beside_a_standing_tomb_fails_the_wear(self):
        records = guide_pull() + [snap(215000, row(TOMB2, spot(140, 31), hp=80)),
                                  note(215000, SHIV, "sg.target", "chilled"), note(220000, SHIV, "sg.target", "boss")]
        self.assertEqual(self.guide_line(records, "248 melee wear"),
                         (sg.FAIL, "0 wear pick(s), 1 chilled wait(s) beside a tomb over its floor"))

    def test_a_chilled_melee_on_the_newest_tomb_passes_the_wear(self):
        records = guide_pull() + [snap(215000, row(TOMB2, spot(140, 31), hp=80)),
                                  note(215000, SHIV, "sg.target", f"wear {counter(TOMB2)}"),
                                  note(220000, SHIV, "sg.target", "boss")]
        self.assertEqual(self.guide_line(records, "248 melee wear"),
                         (sg.PASS, "1 wear pick(s), 0 chilled wait(s) beside a tomb over its floor"))

    def test_a_chilled_wait_beside_a_tomb_at_its_floor_is_no_failure(self):
        records = guide_pull() + [snap(229500, row(TOMB2, spot(140, 31), hp=45)),
                                  note(229500, SHIV, "sg.target", "chilled"), note(231000, SHIV, "sg.target", "boss")]
        self.assertEqual(self.guide_line(records, "248 melee wear"),
                         (sg.NONE, "no last-phase wear or chilled wait beside a tomb"))

    @staticmethod
    def rogue_shiv(*extra: dict) -> list[dict]:
        records = guide_pull() + list(extra)
        next(member for member in records[0]["roster"] if member["g"] == SHIV)["c"] = sg.CLASS_ROGUE
        return records

    def test_a_rogue_cloaking_at_each_stop_passes(self):
        records = self.rogue_shiv(cast(30500, SHIV, sg.CLOAK_OF_SHADOWS), cast(231000, SHIV, sg.CLOAK_OF_SHADOWS))
        self.assertEqual(self.guide_line(records, "249 cloak"), (sg.PASS, "2 of 2 stop(s)"))

    def test_a_rogue_missing_its_last_phase_cloak_fails(self):
        records = self.rogue_shiv(cast(30500, SHIV, sg.CLOAK_OF_SHADOWS))
        self.assertEqual(self.guide_line(records, "249 cloak"), (sg.FAIL, "1 of 2 stop(s)"))

    def test_a_rogue_whose_cloak_is_cooling_down_is_not_graded(self):
        records = self.rogue_shiv(cast(29000, SHIV, sg.CLOAK_OF_SHADOWS), cast(228000, SHIV, sg.CLOAK_OF_SHADOWS))
        self.assertEqual(self.guide_line(records, "249 cloak"),
                         (sg.NONE, "no rogue bot reached its stop with Cloak ready, 2 cast(s)"))

    def test_no_tail_smash_hit_passes(self):
        records = [rec for rec in guide_pull() if (rec.get("e"), rec.get("t")) != ("dmg", 21000)]
        self.assertEqual(self.guide_line(records, "131 tail smash"), (sg.PASS, "0 hit(s) over 1 cast(s)"))

    def test_a_bot_dying_below_the_floor_fails_the_balcony_floor(self):
        records = guide_pull() + [
            {"t": 150000, "e": "move", "g": SHIV, "k": "point", "x": 4467.2, "y": 2453.2, "z": -115.8, "ok": 1,
             "by": "icc sindragosa stand"},
            {"t": 152000, "e": "death", "g": SHIV, "killer": SHIV, "x": 4467.2, "y": 2453.2, "z": -115.8},
            {"t": 160000, "e": "death", "g": ARKOS, "killer": ARKOS, "x": 4467.2, "y": 2453.2, "z": -115.8},
            {"t": 170000, "e": "death", "g": ARCANE, "killer": SINDRAGOSA, "x": 4440.0, "y": 2484.6, "z": 203.4},
        ]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "balcony floor")
        self.assertEqual((line.verdict, line.value), (sg.FAIL, "1 death(s), last walk: stand 1"))

    def test_a_death_on_the_lower_step_south_is_no_fall(self):
        records = guide_pull() + [
            {"t": 152000, "e": "death", "g": SHIV, "killer": SINDRAGOSA, "x": 4437.1, "y": 2445.2, "z": 199.5}]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "balcony floor")
        self.assertEqual((line.verdict, line.value), (sg.PASS, "0 death(s)"))

    def test_a_normal_pull_grades_no_grip(self):
        records = guide_pull() + [cast(126000, SINDRAGOSA, sg.ICY_GRIP)]
        records[0]["diff"] = 1
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "unchained grip")
        self.assertEqual((line.verdict, line.value), (sg.NONE, "not heroic"))

    @staticmethod
    def held_line(where: tuple[float, float], facing: float) -> tuple[str, str]:
        records = [rec for rec in guide_pull()
                   if not (rec.get("e") == "snap" and (5000 <= rec["t"] <= 15100 or 97000 <= rec["t"] <= 107100))]
        records += [snap(when, row(SINDRAGOSA, where, facing)) for when in (*range(6000, 15000, 2000),
                                                                             *range(98000, 107000, 2000))]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "334 hold")
        return line.verdict, line.value

    def test_her_held_on_her_landing_spot_facing_east_passes(self):
        self.assertEqual(self.held_line(spot(90, 1), EAST), (sg.PASS, "2 of 2"))

    def test_her_turned_north_fails_the_hold(self):
        self.assertEqual(self.held_line(LAND, 0.0), (sg.FAIL, "0 of 2"))

    def test_her_off_her_landing_spot_fails_the_hold(self):
        self.assertEqual(self.held_line(spot(270, 11), EAST), (sg.FAIL, "0 of 2"))

    def test_her_fly_in_stop_east_of_her_spot_holds_after_the_pull_only(self):
        self.assertEqual(self.held_line(spot(270, 9), EAST), (sg.FAIL, "1 of 2"))

    @staticmethod
    def pairs_line(spots: tuple[tuple[float, float], ...]) -> tuple[str, str]:
        records = [rec for rec in guide_pull() if (rec.get("e"), rec.get("t")) != ("snap", 58000)]
        records += [{"t": 1, "e": "unit", "g": tomb, "en": 36980, "n": "Ice Tomb"} for tomb in AIR_TOMBS]
        records.append(snap(60000, *(row(tomb, where) for tomb, where in zip(AIR_TOMBS, spots))))
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "336 tomb pairs")
        return line.verdict, line.value

    def test_air_tombs_in_three_pairs_pass(self):
        self.assertEqual(self.pairs_line(PAIR_SPOTS),
                         (sg.PASS, "1 of 1 air phase(s): 3 pair(s), 0 alone, groups 13.0 yd apart at least"))

    def test_two_pairs_and_one_alone_pass(self):
        self.assertEqual(self.pairs_line(PAIR_SPOTS[:5]),
                         (sg.PASS, "1 of 1 air phase(s): 2 pair(s), 1 alone, groups 13.0 yd apart at least"))

    def test_air_tombs_in_the_old_columns_fail(self):
        columns = tuple((x, y) for x in (4426.0, 4439.0) for y in (2471.57, 2484.57, 2497.57))
        self.assertEqual(self.pairs_line(columns),
                         (sg.FAIL, "0 of 1 air phase(s): 0 pair(s), 6 alone, groups 13.0 yd apart at least"))

    def test_pairs_too_close_together_fail(self):
        close = ((4426.0, 2479.57), (4426.0, 2482.57), (4432.0, 2479.57), (4432.0, 2482.57))
        self.assertEqual(self.pairs_line(close),
                         (sg.FAIL, "0 of 1 air phase(s): 2 pair(s), 0 alone, groups 6.0 yd apart at least"))

    @staticmethod
    def circle_line(*extra: dict, ready: str = "1") -> tuple[str, str]:
        records = guide_pull() + [note(50, ARCANE, "sg.circle", ready),
                                  cast(100100, ARCANE, sg.ICY_GRIP_JUMP, target=SINDRAGOSA), *extra]
        next(member for member in records[0]["roster"] if member["g"] == ARCANE)["c"] = sg.CLASS_WARLOCK
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "338 circle")
        return line.verdict, line.value

    def test_a_gripped_warlock_teleporting_to_its_circle_passes(self):
        self.assertEqual(self.circle_line(cast(101000, ARCANE, sg.CIRCLE_TELEPORT)),
                         (sg.PASS, "1 of 1 ready, 1 of 1 grip(s) ported"))

    def test_a_gripped_warlock_running_the_cold_fails(self):
        self.assertEqual(self.circle_line(), (sg.FAIL, "1 of 1 ready, 0 of 1 grip(s) ported"))

    def test_a_warlock_with_no_circle_at_the_pull_fails(self):
        self.assertEqual(self.circle_line(cast(101000, ARCANE, sg.CIRCLE_TELEPORT), ready="0"),
                         (sg.FAIL, "0 of 1 ready, 1 of 1 grip(s) ported"))

    def test_a_gripped_warlock_carrying_unchained_magic_is_not_graded(self):
        self.assertEqual(self.circle_line(note(100200, ARCANE, "sg.cold", "unchained 12")),
                         (sg.PASS, "1 of 1 ready, 0 of 0 grip(s) ported"))

    def test_a_gripped_warlock_running_to_a_tombs_shadow_is_not_graded(self):
        self.assertEqual(self.circle_line(note(100200, ARCANE, "sg.cold", "tomb")),
                         (sg.PASS, "1 of 1 ready, 0 of 0 grip(s) ported"))

    def test_a_gripped_normal_carrier_on_an_escape_is_not_graded(self):
        records = (aura(95000, ARCANE, sg.UNCHAINED_MAGIC), aura(98000, ARCANE, sg.INSTABILITY, 2),
                   note(100200, ARCANE, "sg.cold", "escape 1"), aura(103000, ARCANE, sg.INSTABILITY, removed=1))
        self.assertEqual(self.circle_line(*records), (sg.PASS, "1 of 1 ready, 0 of 0 grip(s) ported"))

    @staticmethod
    def cold_runs_line(melee_run: str = "step", melee_at: tuple[float, float] = spot(13, 27)) -> tuple[str, str]:
        records = guide_pull() + [cast(100100, SHIV, sg.ICY_GRIP_JUMP, target=SINDRAGOSA),
                                  cast(100100, ARCANE, sg.ICY_GRIP_JUMP, target=SINDRAGOSA),
                                  note(100200, SHIV, "sg.cold", melee_run), note(100200, ARCANE, "sg.cold", "own"),
                                  snap(104500, row(SHIV, melee_at), row(ARCANE, spot(0, 30)))]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "366 cold runs")
        return line.verdict, line.value

    def test_a_melee_step_and_a_ranged_run_to_its_stand_pass_the_cold_runs(self):
        self.assertEqual(self.cold_runs_line(), (sg.PASS, "melee 1 of 1, ranged 1 of 1"))

    def test_a_melee_run_to_a_far_escape_fails_the_cold_runs(self):
        self.assertEqual(self.cold_runs_line(melee_run="escape 2"), (sg.FAIL, "melee 0 of 1, ranged 1 of 1"))

    def test_a_melee_step_past_the_cold_by_far_fails_the_cold_runs(self):
        self.assertEqual(self.cold_runs_line(melee_at=spot(13, 33)), (sg.FAIL, "melee 0 of 1, ranged 1 of 1"))

    def test_dodges_in_a_tombs_shadow_pass_the_cold_runs(self):
        records = guide_pull() + [cast(100100, SHIV, sg.ICY_GRIP_JUMP, target=SINDRAGOSA),
                                  cast(100100, ARCANE, sg.ICY_GRIP_JUMP, target=SINDRAGOSA),
                                  note(100200, SHIV, "sg.cold", "tomb"), note(100200, ARCANE, "sg.cold", "tomb"),
                                  snap(104500, row(SHIV, spot(333, 28)), row(ARCANE, spot(333, 28)))]
        self.assertEqual(self.guide_line(records, "366 cold runs"), (sg.PASS, "melee 1 of 1, ranged 1 of 1"))

    def leap_way(self, landed: tuple[float, float], *extra: dict) -> tuple[str, str]:
        x, y = spot(0, 30)
        records = guide_pull() + [
            {"t": 100600, "e": "move", "g": ARCANE, "by": sg.COLD_WALK, "ok": 1, "x": x, "y": y, "z": 203.4},
            snap(100700, row(ARCANE, spot(0, 5))), cast(100800, ARCANE, sg.DISENGAGE),
            snap(102000, row(ARCANE, landed)), *extra]
        next(member for member in records[0]["roster"] if member["g"] == ARCANE)["c"] = sg.CLASS_HUNTER
        return self.guide_line(records, "382 leap way")

    def test_a_disengage_toward_its_dodge_spot_passes(self):
        self.assertEqual(self.leap_way(spot(0, 20)), (sg.PASS, "0 of 1 the wrong way, 0 of them hit"))

    def test_a_disengage_through_her_fails_and_counts_its_hit(self):
        self.assertEqual(self.leap_way(spot(180, 10), dmg(105000, ARCANE, 71049)),
                         (sg.FAIL, "1 of 1 the wrong way, 1 of them hit"))

    @staticmethod
    def dodging(guid: int, *walk: tuple[int, tuple[float, float]], holder: tuple[float, float] = spot(270, 27)) \
            -> list[dict]:
        records = [rec for rec in guide_pull() if not (rec.get("e") == "snap" and rec["t"] in (105000, 106000))]
        return records + [snap(when, row(SINDRAGOSA, LAND, EAST), row(guid, where), row(BULWARK, holder))
                          for when, where in walk]

    def test_a_ranged_bot_dodging_on_its_stand_passes_the_ground(self):
        records = self.dodging(ARCANE, (98500, spot(0, 30)), (105000, spot(0, 30)), (112000, spot(0, 31)))
        self.assertEqual(self.guide_line(records, "383 ranged ground"),
                         (sg.PASS, "0 of 1 off S before the grip, 0 walked after the Cold"))

    def test_a_ranged_bot_walking_after_the_cold_fails_the_ground(self):
        records = self.dodging(ARCANE, (98500, spot(0, 34)), (105000, spot(0, 30)), (112000, spot(0, 36)))
        self.assertEqual(self.guide_line(records, "383 ranged ground"),
                         (sg.FAIL, "1 of 1 off S before the grip, 1 walked after the Cold"))

    def test_a_carrier_on_its_place_is_not_graded_on_the_ground(self):
        records = self.dodging(ARCANE, (98500, spot(0, 45)), (105000, spot(0, 45)), (112000, spot(0, 45)))
        self.assertEqual(self.guide_line(records + [note(97000, ARCANE, "sg.unchained", "stay 6")],
                                         "383 ranged ground")[0], sg.NONE)

    def test_a_healer_on_its_stand_with_the_holder_in_reach_passes_the_ground(self):
        stand = sg.GROUNDS["heal"]
        records = self.dodging(MEND, (98500, stand), (105000, stand), (112000, stand))
        self.assertEqual(self.guide_line(records, "383 healer ground"),
                         (sg.PASS, "0 of 1 off H before the grip, 0 walked after the Cold, holder in reach of H in "
                                   "1 of 1"))

    def test_a_holder_out_of_the_healers_reach_fails_the_ground(self):
        stand = sg.GROUNDS["heal"]
        records = self.dodging(MEND, (98500, stand), (105000, stand), (112000, stand), holder=spot(200, 27))
        self.assertEqual(self.guide_line(records, "383 healer ground")[0], sg.FAIL)

    def test_a_holder_dying_round_a_cold_fails_the_holder_cold(self):
        self.assertEqual(self.guide_line(guide_pull(), "383 holder cold"), (sg.PASS, "0 death(s) over 2 cast(s)"))
        records = guide_pull() + [{"t": 109000, "e": "death", "g": BULWARK, "killer": SINDRAGOSA}]
        self.assertEqual(self.guide_line(records, "383 holder cold"), (sg.FAIL, "1 death(s) over 2 cast(s)"))

    @staticmethod
    def picked_again(back: tuple[float, float]) -> list[dict]:
        return guide_pull() + [aura(10000, ARCANE, sg.UNCHAINED_MAGIC),
                               aura(40000, ARCANE, sg.UNCHAINED_MAGIC, removed=1),
                               aura(44000, ARCANE, sg.UNCHAINED_MAGIC),
                               snap(40000, row(ARCANE, spot(0, 45))), snap(43000, row(ARCANE, back))]

    def test_a_carrier_waiting_at_its_place_passes_the_wait(self):
        self.assertEqual(self.guide_line(self.picked_again(spot(0, 46)), "383 carrier wait"),
                         (sg.PASS, "0 of 1 picked again had walked off"))

    def test_a_carrier_walking_to_the_raid_before_its_next_magic_fails_the_wait(self):
        self.assertEqual(self.guide_line(self.picked_again(spot(0, 31)), "383 carrier wait"),
                         (sg.FAIL, "1 of 1 picked again had walked off"))

    def wait_after_the_cold(self, then: tuple[float, float], again: int = 110000) -> tuple[str, str]:
        records = guide_pull() + [aura(75000, ARCANE, sg.UNCHAINED_MAGIC),
                                  aura(107000, ARCANE, sg.UNCHAINED_MAGIC, removed=1),
                                  aura(again, ARCANE, sg.UNCHAINED_MAGIC),
                                  snap(96900, row(ARCANE, spot(0, 45))), snap(107000, row(ARCANE, spot(0, 31))),
                                  snap(109500, row(ARCANE, then))]
        return self.guide_line(records, "383 carrier wait")

    def test_a_carrier_walking_back_to_its_place_from_the_cold_passes_the_wait(self):
        self.assertEqual(self.wait_after_the_cold(spot(0, 45)), (sg.PASS, "0 of 1 picked again had walked off"))

    def test_a_carrier_leaving_its_place_after_the_cold_fails_the_wait(self):
        self.assertEqual(self.wait_after_the_cold(spot(0, 20)), (sg.FAIL, "1 of 1 picked again had walked off"))

    def test_a_carrier_dodging_a_cold_between_two_magics_is_not_graded(self):
        records = self.picked_again(spot(0, 31)) + [cast(42000, SINDRAGOSA, 71049, 5000)]
        self.assertEqual(self.guide_line(records, "383 carrier wait"), (sg.NONE, "no carrier picked again"))

    def guarded(self, *extra: dict, until: int) -> tuple[str, str]:
        records = guide_pull() + [aura(57500, SHIV, sg.ICE_GUARD), aura(until, SHIV, sg.ICE_GUARD, removed=1),
                                  aura(85000, SHIV, sg.ICE_TOMB, removed=1), *extra]
        return self.guide_line(records, "ice guard")

    def test_a_prisoner_shielded_until_its_tomb_breaks_passes_the_ice_guard(self):
        self.assertEqual(self.guarded(until=85000), (sg.PASS, "0 of 1 lost it early"))

    def test_a_prisoner_shielded_until_it_asphyxiates_passes_the_ice_guard(self):
        self.assertEqual(self.guarded(aura(79600, SHIV, sg.ASPHYXIATION), until=79600),
                         (sg.PASS, "0 of 1 lost it early"))

    def test_a_shield_gone_as_a_late_asphyxiation_is_cast_passes_the_ice_guard(self):
        self.assertEqual(self.guarded(cast(79600, SHIV, sg.ASPHYXIATION), aura(81200, SHIV, sg.ASPHYXIATION),
                                      until=79600), (sg.PASS, "0 of 1 lost it early"))

    def test_a_prisoner_losing_its_shield_fails_the_ice_guard(self):
        self.assertEqual(self.guarded(until=59000), (sg.FAIL, "1 of 1 lost it early: melee 1"))

    def swap_off_the_ground_breath(self, at: int) -> tuple[str, str]:
        records = [rec for rec in guide_pull() if (rec.get("e"), rec.get("t")) != ("cast", 236000)
                   and not (rec.get("k") == "sg.tank" and rec["t"] == 240000)]
        records += [cast(185000, SINDRAGOSA, 73064, 1500, BULWARK), note(at, BULWARK, "sg.tank", "2"),
                    note(at, AEGIS, "sg.tank", "1")]
        return self.guide_line(records, "357 swap")

    def test_a_swap_as_the_last_phase_starts_off_the_ground_breath_passes(self):
        self.assertEqual(self.swap_off_the_ground_breath(203000),
                         (sg.PASS, "1 of 1 swap(s) right after a breath, 0 breath(s) on both tanks"))

    def test_a_swap_long_into_the_last_phase_off_the_ground_breath_fails(self):
        self.assertEqual(self.swap_off_the_ground_breath(212000),
                         (sg.FAIL, "0 of 1 swap(s) right after a breath, 0 breath(s) on both tanks"))

    def test_swaps_onto_a_hurt_tank_and_waits_for_one_are_counted(self):
        records = guide_pull() + [
            note(236500, AEGIS, "sg.swap", "hurt"), note(239000, AEGIS, "sg.swap", "walk"),
            note(239500, AEGIS, "sg.swap", "taunt"),
            snap(238900, row(BULWARK, spot(270, 18), hp=90), row(AEGIS, spot(320, 14), hp=50)),
            {"t": 251000, "e": "death", "g": AEGIS, "killer": SINDRAGOSA}]
        self.assertEqual(sg.swap_health(load(records)), sg.SwapHealth(1, 1, 1, [2500], 0))
        records.append({"t": 238000, "e": "death", "g": BULWARK, "killer": SINDRAGOSA})
        self.assertEqual(sg.swap_health(load(records)).wait_deaths, 1)
        self.assertIn("1 wait(s) for a hurt tank, median 2.5 s, 1 with the holder dead in it",
                      sg.swap_health_text([sg.swap_health(load(records))]))

    def test_a_wait_ends_with_the_hurt_tank(self):
        records = guide_pull() + [
            note(236500, AEGIS, "sg.swap", "hurt"),
            {"t": 237500, "e": "death", "g": AEGIS, "killer": SINDRAGOSA},
            {"t": 239500, "e": "death", "g": BULWARK, "killer": SINDRAGOSA}]
        health = sg.swap_health(load(records))
        self.assertEqual((health.waits, health.wait_deaths), ([1000], 0))

    def test_a_tank_hit_on_its_walk_to_the_swap_is_not_a_hurt_pick(self):
        records = guide_pull() + [
            note(239000, AEGIS, "sg.swap", "walk"),
            snap(238900, row(BULWARK, spot(270, 18), hp=90), row(AEGIS, spot(320, 14), hp=100)),
            snap(239900, row(BULWARK, spot(270, 18), hp=90), row(AEGIS, spot(270, 18), hp=50))]
        self.assertEqual(sg.swap_health(load(records)), sg.SwapHealth(1, 0, 0, [], 0))

    @staticmethod
    def leap_line(*extra: dict, cls: int = sg.CLASS_MAGE) -> tuple[str, str]:
        records = guide_pull() + [cast(100100, ARCANE, sg.ICY_GRIP_JUMP, target=SINDRAGOSA), *extra]
        next(member for member in records[0]["roster"] if member["g"] == ARCANE)["c"] = cls
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "367 leap")
        return line.verdict, line.value

    def test_a_gripped_mage_blinking_out_passes_the_leap(self):
        self.assertEqual(self.leap_line(cast(100800, ARCANE, sg.BLINK)), (sg.PASS, "1 of 1 grip(s) leapt"))

    def test_a_gripped_hunter_disengaging_out_passes_the_leap(self):
        self.assertEqual(self.leap_line(cast(100800, ARCANE, sg.DISENGAGE), cls=sg.CLASS_HUNTER),
                         (sg.PASS, "1 of 1 grip(s) leapt"))

    def test_a_gripped_mage_walking_out_fails_the_leap(self):
        self.assertEqual(self.leap_line(), (sg.FAIL, "0 of 1 grip(s) leapt"))

    def test_a_mage_whose_blink_is_cooling_down_is_not_graded(self):
        self.assertEqual(self.leap_line(cast(90000, ARCANE, sg.BLINK)),
                         (sg.NONE, "no gripped hunter or mage bot with its leap ready"))

    def test_two_healers_split_one_on_the_tanks_and_one_on_the_raid(self):
        records = guide_pull()
        records[0]["roster"].append({"g": GROVE, "n": "Grove", "r": "heal", "c": CLASS_DRUID, "h": 0})
        records += [note(1000, MEND, "sg.healer", "1"), note(1000, GROVE, "sg.healer", "2")]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "heal split")
        self.assertEqual((line.verdict, line.value), (sg.PASS, "1 on tanks, 1 on the raid of 2"))

    def test_a_lone_healer_dealt_the_tanks_passes_the_split(self):
        records = guide_pull() + [note(1000, MEND, "sg.healer", "1")]
        records[0]["roster"].append({"g": GROVE, "n": "Grove", "r": "heal", "c": CLASS_DRUID, "h": 0})
        self.assertEqual(self.guide_line(records, "heal split"),
                         (sg.PASS, "1 on tanks, 0 on the raid of 1 (2 in the roster)"))

    def test_two_healers_both_on_the_tanks_fail_the_split(self):
        records = guide_pull()
        records[0]["roster"].append({"g": GROVE, "n": "Grove", "r": "heal", "c": CLASS_DRUID, "h": 0})
        records += [note(1000, MEND, "sg.healer", "1"), note(1000, GROVE, "sg.healer", "1")]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "heal split")
        self.assertEqual((line.verdict, line.value), (sg.FAIL, "2 on tanks, 0 on the raid of 2"))

    def test_a_spare_mastery_counts_when_its_paladin_casts_it(self):
        records = guide_pull() + [note(240500, BULWARK, "sg.spare", "1"), cast(241000, AEGIS, sg.AURA_MASTERY)]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "spare mastery")
        self.assertEqual((line.verdict, line.value), (sg.PASS, "1 of 1 cast"))

    def test_a_spare_mastery_left_uncast_fails(self):
        records = guide_pull() + [note(240500, BULWARK, "sg.spare", "1")]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "spare mastery")
        self.assertEqual((line.verdict, line.value), (sg.FAIL, "0 of 1 cast"))

    def test_a_pull_without_a_last_phase_grades_its_lines_na(self):
        records = [rec for rec in guide_pull() if rec.get("t", 0) < 200000 or rec.get("e") == "end"]
        lines = {line.tactic: line.verdict for line in sg.guide_lines(load(records))}
        for tactic in ("chilled reset", "chilled last", "244 unchained last", "244 purge", "244 free cast",
                       "last covers", "heroism", "388 old tomb", "388 hide heals", "248 melee wear", "384 tomb spot",
                       "384 hide walk", "384 moving", "384 frozen", "384 holder sight",
                       "385 last cold", "407 ticks", "buffet cover", "buffet peak", "swap stacks", "swap rhythm",
                       "246 breath buttons", "399 low cover", "last beacons"):
            self.assertEqual(lines[tactic], sg.NONE, tactic)

    def test_a_drakes_pull_is_no_boss_pull(self):
        self.assertEqual(printed(sg.show_guide, load(drakes_pull())), "GUIDE\n  no sg.phase written: not a boss pull\n")

    def test_a_healer_priest_with_hymn_ready_fails_the_tomb_it_left_uncovered(self):
        records = guide_pull()
        records[0]["roster"].append({"g": 7707, "n": "Solace", "r": "heal", "c": sg.CLASS_PRIEST, "h": 0})
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "last covers")
        self.assertEqual((line.verdict, line.value), (sg.FAIL, "tomb 1 DS+Hymn, tomb 2 -, cold 1 AM"))

    def test_an_air_set_no_paladin_could_cover_is_not_graded(self):
        records = [rec for rec in guide_pull() if (rec.get("t"), rec.get("sp")) != (55500, sg.AURA_MASTERY)]
        for member in records[0]["roster"]:
            member["c"] = CLASS_WARRIOR
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "air covers")
        self.assertEqual((line.verdict, line.value), (sg.NONE, "0 of 0 tomb set(s), 1 with none ready"))

    def test_an_air_set_whose_paladin_is_cooling_down_is_not_graded(self):
        records = [rec for rec in guide_pull() if (rec.get("t"), rec.get("sp")) != (55500, sg.AURA_MASTERY)]
        records.append(cast(20000, AEGIS, sg.DIVINE_SACRIFICE))
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "air covers")
        self.assertEqual((line.verdict, line.value), (sg.NONE, "0 of 0 tomb set(s), 1 with none ready"))

    def test_an_air_set_a_ready_paladin_left_uncovered_fails(self):
        records = [rec for rec in guide_pull() if (rec.get("t"), rec.get("sp")) != (55500, sg.AURA_MASTERY)]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "air covers")
        self.assertEqual((line.verdict, line.value), (sg.FAIL, "0 of 1 tomb set(s)"))

    def test_an_air_set_whose_paladin_is_dead_is_not_graded(self):
        records = [rec for rec in guide_pull() if (rec.get("t"), rec.get("sp")) != (55500, sg.AURA_MASTERY)]
        records.append({"t": 40000, "e": "death", "g": AEGIS, "killer": SINDRAGOSA})
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "air covers")
        self.assertEqual((line.verdict, line.value), (sg.NONE, "0 of 0 tomb set(s), 1 with none ready"))

    def test_an_air_set_whose_paladin_was_raised_is_graded(self):
        records = [rec for rec in guide_pull() if (rec.get("t"), rec.get("sp")) != (55500, sg.AURA_MASTERY)]
        records += [{"t": 40000, "e": "death", "g": AEGIS, "killer": SINDRAGOSA}, snap(45000, row(AEGIS, HOLD))]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "air covers")
        self.assertEqual((line.verdict, line.value), (sg.FAIL, "0 of 1 tomb set(s)"))

    def test_a_split_is_graded_on_the_healers_dealt_a_duty(self):
        records = guide_pull()
        records[0]["roster"] += [{"g": GROVE, "n": "Grove", "r": "heal", "c": CLASS_DRUID, "h": 0},
                                 {"g": 7709, "n": "Fallen", "r": "heal", "c": CLASS_DRUID, "h": 0}]
        records += [note(1000, MEND, "sg.healer", "1"), note(1000, GROVE, "sg.healer", "2")]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "heal split")
        self.assertEqual((line.verdict, line.value), (sg.PASS, "1 on tanks, 1 on the raid of 2 (3 in the roster)"))

    @staticmethod
    def falling_tank(*extra: dict) -> list[dict]:
        return guide_pull() + [
            note(2000, MEND, "sg.stand", "S"),
            snap(2500, row(BULWARK, spot(0, 18), hp=60), row(MEND, spot(270, 33))),
            snap(3000, row(BULWARK, spot(0, 18), hp=40), row(MEND, spot(270, 30))),
            *extra]

    def test_a_walking_healer_that_stops_for_a_falling_tank_passes(self):
        records = self.falling_tank(note(3200, MEND, "sg.stand", "heal"))
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "tank heal")
        self.assertEqual((line.verdict, line.value), (sg.PASS, "1 of 1 walking healer(s) over 1 drop(s)"))

    def test_a_walking_healer_that_walks_on_past_a_falling_tank_fails(self):
        line = next(line for line in sg.guide_lines(load(self.falling_tank())) if line.tactic == "tank heal")
        self.assertEqual((line.verdict, line.value), (sg.FAIL, "0 of 1 walking healer(s) over 1 drop(s)"))

    def test_a_walking_healer_that_stands_still_for_a_falling_tank_passes(self):
        records = self.falling_tank(snap(3800, row(BULWARK, spot(0, 18), hp=40), row(MEND, spot(270, 30))))
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "tank heal")
        self.assertEqual((line.verdict, line.value), (sg.PASS, "1 of 1 walking healer(s) over 1 drop(s)"))

    def test_a_tombed_tank_falling_is_no_drop(self):
        records = self.falling_tank(aura(2800, BULWARK, sg.ICE_TOMB))
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "tank heal")
        self.assertEqual((line.verdict, line.value), (sg.NONE, "no walking healer bot in reach over 0 drop(s)"))

    def test_an_unchained_held_healer_is_not_graded_on_a_falling_tank(self):
        records = self.falling_tank(note(2000, MEND, "sg.unchained", "spot 466 hold"))
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "tank heal")
        self.assertEqual((line.verdict, line.value), (sg.NONE, "no walking healer bot in reach over 1 drop(s)"))

    def test_a_prisoner_past_three_asphyxiation_ticks_fails(self):
        records = guide_pull() + [dmg(when, ARCANE, sg.ASPHYXIATION) for when in (81000, 82000, 83000)]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "asphyxiation")
        self.assertEqual((line.verdict, line.value), (sg.FAIL, "worst 4 over 3 tomb(s), air 4, ground 0"))

    def test_an_air_phase_her_health_never_drops_in_fails_the_air_damage(self):
        records = [rec for rec in guide_pull() if (rec.get("t"), rec.get("e")) != (60000, "snap")]
        line = next(line for line in sg.guide_lines(load(records)) if line.tactic == "air damage")
        self.assertEqual((line.verdict, line.value), (sg.FAIL, "0 of 1 air phase(s): 0.00%"))


class Banner(unittest.TestCase):
    def test_a_boss_pull_spares_the_drakes_the_gauntlet_and_the_unused_keys(self):
        self.assertIn("boss pull, all its sg.* probes present\n", banner(boss_pull()))

    def test_a_missing_boss_probe_is_named(self):
        records = [rec for rec in boss_pull() if rec.get("k") != "sg.hide"]
        self.assertIn("boss pull, probes absent from this trace: sg.hide\n", banner(records))

    def test_a_drakes_pull_spares_the_boss_keys(self):
        self.assertIn("drakes pull, all its sg.* probes present\n", banner(drakes_pull()))

    def test_a_missing_drake_probe_is_named(self):
        records = [rec for rec in drakes_pull() if rec.get("k") != "sg.drake.dodge"]
        self.assertIn("drakes pull, probes absent from this trace: sg.drake.dodge\n", banner(records))

    def test_a_raid_wide_key_belongs_to_either_kind(self):
        declared = {**DECLARED, "icc.state": (probes.LATCH, "ICCScripts.h:1")}
        self.assertIn("drakes pull, probes absent from this trace: icc.state\n", banner(drakes_pull(), declared))

    def test_a_pull_of_neither_kind_calls_nothing_absent(self):
        records = opening(3, "bossstate") + [{"t": 90000, "e": "end", "out": "wipe"}]
        self.assertIn("neither sg.phase nor any sg.drake.* key written", banner(records))


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_raid(self):
        trace = Trace(FULL_V14)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            sg.show_banner(trace)
            for _, _, section in sg.SECTIONS:
                section(trace)
        self.assertIn("not an Icecrown Citadel trace", out.getvalue())
        self.assertEqual(out.getvalue().count("not a Sindragosa pull"), len(sg.SECTIONS))


if __name__ == "__main__":
    unittest.main()

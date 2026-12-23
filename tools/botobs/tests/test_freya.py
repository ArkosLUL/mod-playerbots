"""Tests for the Freya reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic pull pins a trio wave where the add tank's Challenging Roar puts Freya on it, the main
tank's Righteous Defense takes the Snaplasher, and the add tank dies (bare, or under an external whose
removal is logged 1 ms before the death, after an own button and externals that overlap once, or after a damage cut
then a health button with two externals on it that overlap 1.5 s), after which
the Snaplasher runs
loose on a healer who kites it, then a ranged bot, while two hits keep its bark up, plus three beam
dodges (one off a beam the next snapshot first shows) and one healer in range. A second one pins a
lasher wave a ghoul holds for two snapshots, with one ranged bot out of reach on Freya. A third pins a
melee bot walking back into a low lasher's blast and dying to its Detonate. A fourth pins a low lasher
chasing a ranged bot for 9 s while another ranged bot in reach shoots a ghoul-held lasher and bails
from it once, and a fifth two low lashers, each shot by the other one's victim. A sixth pins a low lasher on a
ranged bot while Eonar's Gift is up and the other ranged bot shoots the Gift, then the lasher. A seventh pins a
melee bot joining a ranged one on a Gift after its walk away from it was cut, while the ranged one walks to it round
the lashers and spreads a DoT off it once and once onto it. An eighth pins a melee bot walking through a live
Nature Bomb and dying to it, while another charges into it, and a ninth a bomb landing at two bots' feet, one ordering its escape at once and one 5.2 s later. A tenth
pins the back line near a submerged lasher pack, one walking clear in the submerge, the lasher damage on it
after the wake and an Army's ghoul on one of two lashers that woke onto it, cast in place or after a walk to the
camp anchor, an eleventh a low lasher chasing a
melee bot that bails from it twice, once with the Snaplasher up, while a melee bot beside it bails once, and a
twelfth three lashers piling onto the add tank, his cooldowns held then one pressed before he dies. A thirteenth
pins a melee bot dodging a beam into a low lasher's blast, bailing back into the beam and dying, while a ranged
bot's walk back to the camp into the beam counts as no bail. A fourteenth pins the add tank under lashers with
one healer in range, then none, and his death there, while the election sends a healer to him, who walks once
before and once after his release, and an unsent healer walks once. A fifteenth pins a sixth wave, an Ancient
Conservator or a lasher, burned past from its spawn with the stacks noted or read off the add deaths. The shared
v14 fixture shows every section reads empty elsewhere.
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

from bosses import freya as fr  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"

MAIN = 7701
ADD = 7702
CASTER = 7703
HEALER = 7704
FREYA = (1 << 32) | 1
SNAPLASHER = (1 << 32) | 2
STORM = (1 << 32) | 3
SPIRIT = (1 << 32) | 4
GIFT = (1 << 32) | 5
BEAM = (1 << 32) | 6
FRESH_BEAM = (1 << 32) | 7


def snap(t: int, freya_on: int, snap_on: int, gift: bool = True, trio: bool = True) -> dict:
    units = [
        [MAIN, 2360.0, -43.0, 425.3, 0, 100, 100, FREYA],
        [ADD, 2355.0, -40.0, 425.3, 0, 100, 100, SNAPLASHER],
        [CASTER, 2340.0, -60.0, 425.3, 0, 100, 100, GIFT],
        [HEALER, 2392.0, -40.0, 425.3, 0, 100, 100, 0],
        [FREYA, 2362.0, -43.0, 425.3, 0, 100, 0, freya_on],
        [BEAM, 2340.0, -55.0, 425.3, 0, 100, 0, 0],
    ]
    if t >= 12000:
        units.append([FRESH_BEAM, 2392.0, -40.0, 425.3, 0, 100, 0, 0])
    if trio:
        units += [[SNAPLASHER, 2356.0, -40.0, 425.3, 0, 80, 0, snap_on],
                  [STORM, 2358.0, -41.0, 425.3, 0, 80, 0, MAIN],
                  [SPIRIT, 2357.0, -38.0, 425.3, 0, 80, 0, ADD]]
    if gift:
        units.append([GIFT, 2345.0, -60.0, 425.3, 0, 60, 0, 0])
    return {"t": t, "e": "snap", "u": units}


def cast(t: int, caster: int, spell: int, target: int = 0) -> dict:
    return {"t": t, "e": "cast", "s": caster, "sp": spell, "tgt": target, "ct": 0}


def move(t: int, mover: int, x: float, y: float) -> dict:
    return {"t": t, "e": "move", "g": mover, "k": "point", "x": x, "y": y, "z": 425.3, "ok": 1, "by": fr.DODGE_ACTION}


def pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 14, "ts": 1795343672000, "map": 603, "inst": 38, "diff": 1, "boss": "elder-stonebark",
         "bin": 1795338959000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 6, "hardmode": {}, "iccbuffs": 0},
         "roster": [{"g": MAIN, "n": "Bulwark", "r": "tank", "c": 2, "h": 0},
                    {"g": ADD, "n": "Bruin", "r": "tank", "c": 11, "h": 0},
                    {"g": CASTER, "n": "Caster", "r": "ranged", "c": 8, "h": 0},
                    {"g": HEALER, "n": "Mender", "r": "heal", "c": 5, "h": 0}]},
        {"t": 0, "e": "unit", "g": FREYA, "en": 32906, "n": "Freya", "b": 1},
        {"t": 0, "e": "unit", "g": SNAPLASHER, "en": 32916, "n": "Snaplasher"},
        {"t": 0, "e": "unit", "g": STORM, "en": 32919, "n": "Storm Lasher"},
        {"t": 0, "e": "unit", "g": SPIRIT, "en": 33202, "n": "Ancient Water Spirit"},
        {"t": 0, "e": "unit", "g": GIFT, "en": 33228, "n": "Eonar's Gift"},
        {"t": 0, "e": "unit", "g": BEAM, "en": 33170, "n": "Sun Beam"},
        {"t": 0, "e": "unit", "g": FRESH_BEAM, "en": 33170, "n": "Sun Beam"},
        {"t": 0, "e": "pull", "boss": "elder-stonebark", "src": "engage"},
        cast(1000, FREYA, 62859),
    ]
    holders = [(10000, MAIN, ADD), (12000, MAIN, ADD), (14000, ADD, ADD), (16000, ADD, ADD), (16500, ADD, MAIN),
               (18000, MAIN, MAIN), (20000, MAIN, ADD), (24000, MAIN, ADD)]
    for t, freya_on, snap_on in holders:
        records.append(snap(t, freya_on, snap_on))
    records += [
        cast(13500, ADD, 5209),
        cast(16200, MAIN, 31789, ADD),
        cast(16200, MAIN, 31789, ADD) | {"tr": 1},
        move(12500, CASTER, 2330.0, -60.0),
        move(13000, CASTER, 2330.0, -60.0),
        move(15000, MAIN, 2364.0, -43.0),
        move(11000, HEALER, 2381.0, -40.0),
        {"t": 22000, "e": "death", "g": ADD, "killer": SNAPLASHER, "x": 2355.0, "y": -40.0, "z": 425.3,
         "rewind": [[21900, SNAPLASHER, 0, 43481]]},
        {"t": 25000, "e": "death", "g": CASTER, "killer": CASTER, "x": 2340.0, "y": -60.0, "z": 425.3,
         "blow": [CASTER, 4600], "rewind": [[24900, CASTER, 62438, 4600]]},
        snap(30000, MAIN, 0, gift=False, trio=False),
        {"t": 31000, "e": "end", "out": "wipe"},
    ]
    records += [
        cast(21000, SNAPLASHER, 64190) | {"tr": 1},
        cast(22500, SNAPLASHER, 64190) | {"tr": 1},
        cast(22900, SNAPLASHER, 64190) | {"tr": 1},
    ]
    return records


def loose() -> list[dict]:
    return [
        snap(22000, MAIN, HEALER),
        snap(23000, MAIN, CASTER),
        {"t": 22100, "e": "note", "g": HEALER, "k": fr.KITE_NOTE, "txt": "6.8 vs 7.0"},
        {"t": 22600, "e": "note", "g": HEALER, "k": fr.KITE_NOTE, "txt": "7.2 vs 7.0"},
        {"t": 22700, "e": "note", "g": HEALER, "k": fr.KITE_NOTE, "txt": ""},
        {"t": 22200, "e": "move", "g": HEALER, "k": "point", "x": 2400.0, "y": -40.0, "z": 425.3, "ok": 1,
         "by": fr.KITE_ACTION},
        {"t": 22800, "e": "death", "g": HEALER, "killer": SNAPLASHER, "x": 2392.0, "y": -40.0, "z": 425.3,
         "rewind": [[22700, SNAPLASHER, 0, 61000]]},
    ]


BLADE = 7710
EARLY_WAVES = [(32918, 10000), (32916, 40000), (33203, 70000), (32918, 100000), (32916, 130000)]
EARLY_ADDS = [(1 << 32) | (60 + i) for i in range(len(EARLY_WAVES))]
SIXTH = (1 << 32) | 70
LATE_GIFT = (1 << 32) | 71


def burn_snap(t: int, health: float, blade_on: int, blade_dealt: int, caster_dealt: int, sixth_x: float | None = None,
              gift: bool = False) -> dict:
    units = [
        [FREYA, 2362.0, -43.0, 425.3, 0, health, 0, MAIN],
        [MAIN, 2360.0, -43.0, 425.3, 0, 100, 100, FREYA],
        [BLADE, 2363.0, -43.0, 425.3, 0, 100, 100, blade_on, 0, 0, 0, blade_dealt],
        [CASTER, 2340.0, -60.0, 425.3, 0, 100, 100, SIXTH, 0, 0, 0, caster_dealt],
    ]
    if sixth_x is not None:
        units.append([SIXTH, sixth_x, -43.0, 425.3, 0, 80, 0, MAIN])
    if gift:
        units.append([LATE_GIFT, 2345.0, -60.0, 425.3, 0, 60, 0, 0])
    return {"t": t, "e": "snap", "u": units}


def burn_pull(noted: bool = True, sixth: int = 33203) -> list[dict]:
    records = [
        {"e": "hdr", "v": 14, "ts": 1795343672000, "map": 603, "inst": 38, "diff": 1, "boss": "elder-stonebark",
         "bin": 1795338959000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 6, "hardmode": {}, "iccbuffs": 0},
         "roster": [{"g": MAIN, "n": "Bulwark", "r": "tank", "c": 2, "h": 0},
                    {"g": BLADE, "n": "Blade", "r": "melee", "c": 4, "h": 0},
                    {"g": CASTER, "n": "Caster", "r": "ranged", "c": 7, "h": 0}]},
        {"t": 0, "e": "unit", "g": FREYA, "en": 32906, "n": "Freya", "b": 1},
        *({"t": 0, "e": "unit", "g": guid, "en": entry, "n": "Add"} for guid, (entry, _) in
          zip(EARLY_ADDS, EARLY_WAVES)),
        {"t": 0, "e": "unit", "g": SIXTH, "en": sixth, "n": "Ancient Conservator"},
        {"t": 0, "e": "unit", "g": LATE_GIFT, "en": 33228, "n": "Eonar's Gift"},
        {"t": 0, "e": "pull", "boss": "elder-stonebark", "src": "engage"},
        *({"t": t, "e": "snap", "u": [[FREYA, 2362.0, -43.0, 425.3, 0, 100, 0, MAIN],
                                      [guid, 2350.0, -43.0, 425.3, 0, 80, 0, MAIN]]}
          for guid, (_, t) in zip(EARLY_ADDS, EARLY_WAVES)),
        burn_snap(160000, 90, FREYA, 1000, 1000, 2352.0),
        burn_snap(170000, 80, FREYA, 4000, 2000, 2358.0, gift=True),
        burn_snap(183000, 70, SIXTH, 6000, 3000, 2364.0, gift=True),
        burn_snap(200000, 40, FREYA, 9000, 4000, 2372.0),
        burn_snap(220000, 30, FREYA, 9000, 4000),
        burn_snap(240000, 5, FREYA, 9000, 4000),
        cast(161500, CASTER, 2825),
        {"t": 166000, "e": "aura", "s": SIXTH, "d": BLADE, "sp": 62532, "r": 0},
        {"t": 170000, "e": "aura", "s": SIXTH, "d": BLADE, "sp": 62532, "r": 1},
        {"t": 168000, "e": "aura", "s": SIXTH, "d": MAIN, "sp": 62532, "r": 0},
        {"t": 170000, "e": "aura", "s": SIXTH, "d": MAIN, "sp": 62532, "r": 1},
        {"t": 210000, "e": "death", "g": BLADE, "killer": FREYA, "x": 2363.0, "y": -43.0, "z": 425.3,
         "rewind": [[209900, FREYA, 0, 43481]]},
        cast(241000, FREYA, 62952),
        {"t": 241000, "e": "end", "out": "reset"},
    ]
    if noted:
        records += [
            {"t": 100, "e": "note", "g": MAIN, "k": fr.STACKS_NOTE, "txt": "150"},
            {"t": 155000, "e": "note", "g": MAIN, "k": fr.STACKS_NOTE, "txt": "25"},
            {"t": 160200, "e": "note", "g": MAIN, "k": fr.BURN_NOTE, "txt": "1"},
            {"t": 200000, "e": "note", "g": MAIN, "k": fr.STACKS_NOTE, "txt": "0"},
        ]
    return records


LASHERS = [(1 << 32) | 20, (1 << 32) | 21, (1 << 32) | 22]
GHOUL = (1 << 32) | 30
FAR = 7705
NEAR = 7706


def lasher_snap(t: int, held: bool) -> dict:
    focus_on = GHOUL if held else FAR
    units = [
        [FREYA, 2362.0, -43.0, 425.3, 0, 100, 0, MAIN],
        [LASHERS[0], 2340.0, -50.0, 425.3, 0, 90, 0, focus_on],
        [LASHERS[1], 2344.0, -50.0, 425.3, 0, 90, 0, GHOUL],
        [LASHERS[2], 2342.0, -46.0, 425.3, 0, 90, 0, GHOUL],
        [GHOUL, 2341.0, -49.0, 425.3, 0, 100, 0, LASHERS[0] if held else LASHERS[1]],
        [FAR, 2380.0, -50.0, 425.3, 0, 100, 100, FREYA],
        [NEAR, 2360.0, -50.0, 425.3, 0, 100, 100, LASHERS[1]],
    ]
    return {"t": t, "e": "snap", "u": units}


def lasher_pull() -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1795343672000, "map": 603, "inst": 38, "diff": 1, "boss": "elder-stonebark",
         "bin": 1795338959000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 6, "hardmode": {}, "iccbuffs": 0},
         "roster": [{"g": MAIN, "n": "Bulwark", "r": "tank", "c": 2, "h": 0},
                    {"g": FAR, "n": "Faraway", "r": "ranged", "c": 8, "h": 0},
                    {"g": NEAR, "n": "Nearby", "r": "ranged", "c": 3, "h": 0}]},
        {"t": 0, "e": "unit", "g": FREYA, "en": 32906, "n": "Freya", "b": 1},
        *({"t": 0, "e": "unit", "g": g, "en": 32918, "n": "Detonating Lasher"} for g in LASHERS),
        {"t": 0, "e": "unit", "g": GHOUL, "en": 24207, "n": "Army of the Dead Ghoul"},
        {"t": 0, "e": "pull", "boss": "elder-stonebark", "src": "engage"},
        lasher_snap(60000, True),
        lasher_snap(60500, True),
        lasher_snap(61000, False),
        {"t": 60600, "e": "move", "g": FAR, "k": "point", "x": 2368.0, "y": -50.0, "z": 425.3, "ok": 1,
         "by": fr.REACH_ACTION},
        {"t": 62000, "e": "end", "out": "wipe"},
    ]


def pile_snap(t: int, on_add: int, add_hp: float) -> dict:
    return {"t": t, "e": "snap", "u": [
        [FREYA, 2362.0, -43.0, 425.3, 0, 100, 0, MAIN],
        [MAIN, 2360.0, -43.0, 425.3, 0, 100, 100, FREYA],
        [ADD, 2340.0, -50.0, 425.3, 0, add_hp, 100, LASHERS[0]],
        *([lasher, 2342.0, -50.0, 425.3, 0, 90, 0, ADD if i < on_add else MAIN] for i, lasher in enumerate(LASHERS)),
    ]}


def pile_pull() -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1795343672000, "map": 603, "inst": 38, "diff": 1, "boss": "elder-stonebark",
         "bin": 1795338959000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 6, "hardmode": {}, "iccbuffs": 0},
         "roster": [{"g": MAIN, "n": "Bulwark", "r": "tank", "c": 2, "h": 0},
                    {"g": ADD, "n": "Bruin", "r": "tank", "c": 11, "h": 0}]},
        {"t": 0, "e": "unit", "g": FREYA, "en": 32906, "n": "Freya", "b": 1},
        *({"t": 0, "e": "unit", "g": g, "en": 32918, "n": "Detonating Lasher"} for g in LASHERS),
        {"t": 0, "e": "pull", "boss": "elder-stonebark", "src": "engage"},
        pile_snap(60000, 1, 90),
        pile_snap(60500, 2, 60),
        pile_snap(61000, 3, 40),
        pile_snap(61500, 3, 30),
        pile_snap(65000, 1, 100),
        pile_snap(65500, 0, 100),
        {"t": 60100, "e": "veto", "g": ADD, "m": fr.DEFENSIVE_HOLD, "a": "barkskin"},
        {"t": 60900, "e": "veto", "g": ADD, "m": fr.DEFENSIVE_HOLD, "a": "survival instincts"},
        {"t": 61100, "e": "veto", "g": ADD, "m": fr.DEFENSIVE_HOLD, "a": "barkskin"},
        {"t": 61400, "e": "aura", "d": ADD, "s": ADD, "sp": 22842, "r": 0, "st": 1, "dur": 10000, "p": 1},
        {"t": 61800, "e": "death", "g": ADD, "killer": LASHERS[0], "x": 2340.0, "y": -50.0, "z": 425.3,
         "rewind": [[61700, LASHERS[0], 62608, 15000]]},
        {"t": 66000, "e": "end", "out": "wipe"},
    ]


MELEE = 7707


def blast_snap(t: int, low_hp: float, melee_x: float) -> dict:
    return {"t": t, "e": "snap", "u": [
        [FREYA, 2362.0, -43.0, 425.3, 0, 100, 0, MAIN],
        [LASHERS[0], 2340.0, -50.0, 425.3, 0, low_hp, 0, MELEE],
        [LASHERS[1], 2344.0, -50.0, 425.3, 0, 90, 0, MAIN],
        [MELEE, melee_x, -50.0, 425.3, 0, 100, 100, FREYA],
    ]}


def melee_move(t: int, x: float, by: str = "reach melee") -> dict:
    return {"t": t, "e": "move", "g": MELEE, "k": "point", "x": x, "y": -50.0, "z": 425.3, "ok": 1, "by": by}


def blast_pull() -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1795343672000, "map": 603, "inst": 38, "diff": 1, "boss": "elder-stonebark",
         "bin": 1795338959000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 6, "hardmode": {}, "iccbuffs": 0},
         "roster": [{"g": MAIN, "n": "Bulwark", "r": "tank", "c": 2, "h": 0},
                    {"g": MELEE, "n": "Blade", "r": "melee", "c": 4, "h": 0}]},
        {"t": 0, "e": "unit", "g": FREYA, "en": 32906, "n": "Freya", "b": 1},
        *({"t": 0, "e": "unit", "g": g, "en": 32918, "n": "Detonating Lasher"} for g in LASHERS[:2]),
        {"t": 0, "e": "pull", "boss": "elder-stonebark", "src": "engage"},
        blast_snap(60000, 90, 2350.0),
        blast_snap(60500, 10, 2350.0),
        blast_snap(61000, 10, 2360.0),
        melee_move(60600, 2352.0),
        melee_move(60700, 2358.0, "freya lasher about to blow"),
        melee_move(60800, 2370.0),
        {"t": 61200, "e": "dmg", "s": LASHERS[0], "d": MELEE, "sp": 62937, "a": 9000, "ok": 0, "sc": 8, "ab": 0,
         "rs": 0, "hp": 30.0},
        {"t": 61300, "e": "death", "g": MELEE, "killer": LASHERS[0], "x": 2352.0, "y": -50.0, "z": 425.3,
         "rewind": [[61200, LASHERS[0], 62937, 9000]]},
        {"t": 62000, "e": "end", "out": "wipe"},
    ]


BYSTANDER = 7708


def chase_snap(t: int, low_hp: float, trio: bool = False, melee_x: float = 2350.0, victim: int = MELEE) -> dict:
    units = [
        [FREYA, 2362.0, -43.0, 425.3, 0, 100, 0, MAIN],
        [LASHERS[0], 2340.0, -50.0, 425.3, 0, low_hp, 0, victim],
        [MELEE, melee_x, -50.0, 425.3, 0, 100, 100, LASHERS[0]],
        [BYSTANDER, 2346.0, -50.0, 425.3, 0, 100, 100, FREYA],
    ]
    if trio:
        units.append([SNAPLASHER, 2356.0, -40.0, 425.3, 0, 80, 0, MAIN])
    return {"t": t, "e": "snap", "u": units}


def bail(t: int, mover: int) -> dict:
    return {"t": t, "e": "move", "g": mover, "k": "point", "x": 2370.0, "y": -50.0, "z": 425.3, "ok": 1,
            "by": fr.BAIL_ACTION}


def chase_pull() -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1795343672000, "map": 603, "inst": 38, "diff": 1, "boss": "elder-stonebark",
         "bin": 1795338959000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 6, "hardmode": {}, "iccbuffs": 0},
         "roster": [{"g": MAIN, "n": "Bulwark", "r": "tank", "c": 2, "h": 0},
                    {"g": MELEE, "n": "Chased", "r": "melee", "c": 4, "h": 0},
                    {"g": BYSTANDER, "n": "Beside", "r": "melee", "c": 1, "h": 0}]},
        {"t": 0, "e": "unit", "g": FREYA, "en": 32906, "n": "Freya", "b": 1},
        {"t": 0, "e": "unit", "g": LASHERS[0], "en": 32918, "n": "Detonating Lasher"},
        {"t": 0, "e": "unit", "g": SNAPLASHER, "en": 32916, "n": "Snaplasher"},
        {"t": 0, "e": "pull", "boss": "elder-stonebark", "src": "engage"},
        chase_snap(60000, 90),
        chase_snap(60500, 10),
        chase_snap(62500, 10, True),
        bail(60700, MELEE),
        bail(60800, BYSTANDER),
        bail(62700, MELEE),
        {"t": 63000, "e": "end", "out": "wipe"},
    ]


def low_snap(t: int, low_hp: float, near_on: int) -> dict:
    return {"t": t, "e": "snap", "u": [
        [FREYA, 2362.0, -43.0, 425.3, 0, 100, 0, MAIN],
        [LASHERS[0], 2340.0, -50.0, 425.3, 0, low_hp, 0, FAR],
        [LASHERS[1], 2344.0, -60.0, 425.3, 0, 90, 0, GHOUL],
        [GHOUL, 2344.0, -61.0, 425.3, 0, 100, 0, LASHERS[1]],
        [FAR, 2343.0, -50.0, 425.3, 0, 100, 100, LASHERS[0]],
        [NEAR, 2352.0, -50.0, 425.3, 0, 100, 100, near_on],
    ]}


def low_pull() -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1795343672000, "map": 603, "inst": 38, "diff": 1, "boss": "elder-stonebark",
         "bin": 1795338959000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 6, "hardmode": {}, "iccbuffs": 0},
         "roster": [{"g": MAIN, "n": "Bulwark", "r": "tank", "c": 2, "h": 0},
                    {"g": FAR, "n": "Chased", "r": "ranged", "c": 8, "h": 0},
                    {"g": NEAR, "n": "Nearby", "r": "ranged", "c": 3, "h": 0}]},
        {"t": 0, "e": "unit", "g": FREYA, "en": 32906, "n": "Freya", "b": 1},
        *({"t": 0, "e": "unit", "g": g, "en": 32918, "n": "Detonating Lasher"} for g in LASHERS[:2]),
        {"t": 0, "e": "unit", "g": GHOUL, "en": 24207, "n": "Army of the Dead Ghoul"},
        {"t": 0, "e": "pull", "boss": "elder-stonebark", "src": "engage"},
        low_snap(60000, 10, LASHERS[1]),
        low_snap(64000, 10, LASHERS[1]),
        low_snap(69000, 8, LASHERS[0]),
        {"t": 64500, "e": "move", "g": NEAR, "k": "point", "x": 2360.0, "y": -50.0, "z": 425.3, "ok": 1,
         "by": fr.CAMP_ACTION},
        {"t": 70000, "e": "end", "out": "wipe"},
    ]


def two_low_snap(t: int) -> dict:
    return {"t": t, "e": "snap", "u": [
        [FREYA, 2362.0, -43.0, 425.3, 0, 100, 0, MAIN],
        [LASHERS[0], 2340.0, -50.0, 425.3, 0, 10, 0, FAR],
        [LASHERS[2], 2348.0, -50.0, 425.3, 0, 12, 0, NEAR],
        [FAR, 2343.0, -50.0, 425.3, 0, 100, 100, LASHERS[2]],
        [NEAR, 2352.0, -50.0, 425.3, 0, 100, 100, LASHERS[0]],
    ]}


def two_low_pull() -> list[dict]:
    header, freya = low_pull()[:2]
    return [
        header,
        freya,
        *({"t": 0, "e": "unit", "g": g, "en": 32918, "n": "Detonating Lasher"} for g in (LASHERS[0], LASHERS[2])),
        {"t": 0, "e": "pull", "boss": "elder-stonebark", "src": "engage"},
        two_low_snap(60000),
        two_low_snap(61000),
        {"t": 62000, "e": "end", "out": "wipe"},
    ]


def gift_low_snap(t: int, near_on: int) -> dict:
    low = low_snap(t, 10, near_on)
    low["u"].append([GIFT, 2350.0, -40.0, 425.3, 0, 80, 0, 0])
    return low


def gift_low_pull() -> list[dict]:
    header, freya = low_pull()[:2]
    return [
        header,
        freya,
        *({"t": 0, "e": "unit", "g": g, "en": 32918, "n": "Detonating Lasher"} for g in LASHERS[:2]),
        {"t": 0, "e": "unit", "g": GHOUL, "en": 24207, "n": "Army of the Dead Ghoul"},
        {"t": 0, "e": "unit", "g": GIFT, "en": 33228, "n": "Eonar's Gift"},
        {"t": 0, "e": "pull", "boss": "elder-stonebark", "src": "engage"},
        gift_low_snap(60000, GIFT),
        gift_low_snap(61000, LASHERS[0]),
        {"t": 62000, "e": "end", "out": "wipe"},
    ]


def gift_fill_snap(t: int, melee_on: int, gift: bool = True) -> dict:
    units = [
        [FREYA, 2362.0, -43.0, 425.3, 0, 100, 0, MAIN],
        [CASTER, 2340.0, -60.0, 425.3, 0, 100, 100, GIFT],
        [MELEE, 2350.0, -50.0, 425.3, 0, 100, 100, melee_on],
    ]
    if gift:
        units.append([GIFT, 2345.0, -60.0, 425.3, 0, 50, 0, 0])
    return {"t": t, "e": "snap", "u": units}


def gift_fill_pull() -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1795343672000, "map": 603, "inst": 38, "diff": 0, "boss": "elder-stonebark",
         "bin": 1795338959000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 6, "hardmode": {}, "iccbuffs": 0},
         "roster": [{"g": MAIN, "n": "Bulwark", "r": "tank", "c": 2, "h": 0},
                    {"g": CASTER, "n": "Caster", "r": "ranged", "c": 8, "h": 0},
                    {"g": MELEE, "n": "Blade", "r": "melee", "c": 4, "h": 0}]},
        {"t": 0, "e": "unit", "g": FREYA, "en": 32906, "n": "Freya", "b": 1},
        {"t": 0, "e": "unit", "g": GIFT, "en": 33228, "n": "Eonar's Gift"},
        {"t": 0, "e": "pull", "boss": "elder-stonebark", "src": "engage"},
        gift_fill_snap(40000, FREYA),
        gift_fill_snap(41000, GIFT),
        gift_fill_snap(42000, GIFT),
        gift_fill_snap(42500, FREYA, gift=False),
        {"t": 40500, "e": "note", "g": MELEE, "k": fr.GIFT_CUT_NOTE, "txt": "12 of 30 yd"},
        {"t": 40600, "e": "move", "g": CASTER, "k": "point", "x": 2342.0, "y": -58.0, "z": 425.3, "ok": 1,
         "by": fr.GIFT_WALK_ACTION},
        {"t": 40700, "e": "move", "g": CASTER, "k": "point", "x": 2342.0, "y": -58.0, "z": 425.3, "ok": 0,
         "by": fr.GIFT_WALK_ACTION},
        {"t": 40800, "e": "act", "g": MELEE, "a": "plague strike on attacker", "rel": 20.0, "vd": "OK"},
        {"t": 41200, "e": "cast", "s": CASTER, "sp": 172, "tgt": FREYA},
        {"t": 41200, "e": "act", "g": CASTER, "a": "corruption on attacker", "rel": 19.5, "vd": "OK"},
        {"t": 41300, "e": "act", "g": CASTER, "a": "corruption on attacker", "rel": 19.5, "vd": "FAILED"},
        {"t": 41400, "e": "cast", "s": CASTER, "sp": 172, "tgt": GIFT},
        {"t": 41400, "e": "act", "g": CASTER, "a": "corruption", "rel": 19.0, "vd": "OK"},
        {"t": 41600, "e": "cast", "s": CASTER, "sp": 27243, "tgt": GIFT},
        {"t": 41600, "e": "act", "g": CASTER, "a": "seed of corruption on attacker", "rel": 19.5, "vd": "OK"},
        {"t": 43000, "e": "end", "out": "kill"},
    ]


BOMB = (1 << 32) | 50
CHARGER = 7708


def bomb_snap(t: int, melee_x: float, charger_x: float) -> dict:
    return {"t": t, "e": "snap", "u": [
        [FREYA, 2362.0, -43.0, 425.3, 0, 60, 0, MAIN],
        [BOMB, 2350.0, -50.0, 425.3, 0, 100, 0, 0],
        [MELEE, melee_x, -50.0, 425.3, 0, 100, 100, FREYA],
        [CHARGER, charger_x, -50.0, 425.3, 0, 100, 100, FREYA],
    ]}


def bomb_pull() -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1795343672000, "map": 603, "inst": 38, "diff": 1, "boss": "elder-stonebark",
         "bin": 1795338959000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 6, "hardmode": {}, "iccbuffs": 0},
         "roster": [{"g": MAIN, "n": "Bulwark", "r": "tank", "c": 2, "h": 0},
                    {"g": MELEE, "n": "Blade", "r": "melee", "c": 4, "h": 0},
                    {"g": CHARGER, "n": "Rush", "r": "melee", "c": 1, "h": 0}]},
        {"t": 0, "e": "unit", "g": FREYA, "en": 32906, "n": "Freya", "b": 1},
        {"t": 0, "e": "unit", "g": BOMB, "en": 34129, "n": "Nature Bomb"},
        {"t": 0, "e": "spell", "sp": 11578, "n": "Charge"},
        {"t": 0, "e": "spell", "sp": 34846, "n": "Charge"},
        {"t": 0, "e": "pull", "boss": "elder-stonebark", "src": "engage"},
        bomb_snap(300000, 2365.0, 2380.0),
        melee_move(300500, 2335.0, "freya move away nature bomb"),
        melee_move(300600, 2370.0),
        {**cast(301000, CHARGER, 34846), "tr": 1},
        cast(301000, CHARGER, 11578, FREYA),
        bomb_snap(301700, 2350.0, 2353.0),
        {"t": 306000, "e": "dmg", "s": BOMB, "d": CHARGER, "sp": 64650, "a": 9000, "ok": 0, "sc": 8, "ab": 0,
         "rs": 0, "hp": 100.0},
        {"t": 306000, "e": "dmg", "s": BOMB, "d": MELEE, "sp": 64650, "a": 9000, "ok": 0, "sc": 8, "ab": 0,
         "rs": 0, "hp": 20.0},
        {"t": 306001, "e": "death", "g": MELEE, "killer": BOMB, "x": 2350.0, "y": -50.0, "z": 425.3,
         "rewind": [[306000, BOMB, 64650, 9000]]},
        {"t": 307000, "e": "end", "out": "wipe"},
    ]


def feet_bomb_pull() -> list[dict]:
    header, freya, bomb = bomb_pull()[:3]
    return [
        header,
        freya,
        bomb,
        {"t": 0, "e": "pull", "boss": "elder-stonebark", "src": "engage"},
        {"t": 300000, "e": "snap", "u": [
            [FREYA, 2362.0, -43.0, 425.3, 0, 60, 0, MAIN],
            [BOMB, 2350.0, -50.0, 425.3, 0, 100, 0, 0],
            [MAIN, 2350.0, -50.5, 425.3, 0, 100, 100, FREYA],
            [MELEE, 2350.5, -50.0, 425.3, 0, 100, 100, FREYA],
            [CHARGER, 2349.6, -50.2, 425.3, 0, 100, 100, FREYA],
        ]},
        melee_move(300300, 2338.0, "freya move away nature bomb"),
        {"t": 305200, "e": "move", "g": CHARGER, "k": "point", "x": 2338.0, "y": -50.0, "z": 425.3, "ok": 1,
         "by": "freya move away nature bomb"},
        {"t": 307000, "e": "end", "out": "kill"},
    ]


HEALER_TWO = 7709


def submerge_snap(t: int, near_x: float, healer_spot: tuple) -> dict:
    return {"t": t, "e": "snap", "u": [
        [FREYA, 2362.0, -43.0, 425.3, 0, 100, 0, MAIN],
        [LASHERS[0], 2340.0, -50.0, 425.3, 0, 100, 0, 0],
        [LASHERS[1], 2344.0, -50.0, 425.3, 0, 100, 0, 0],
        [MAIN, 2360.0, -43.0, 425.3, 0, 100, 100, FREYA],
        [FAR, 2380.0, -50.0, 425.3, 0, 100, 100, FREYA],
        [NEAR, near_x, -50.0, 425.3, 0, 100, 100, FREYA],
        [HEALER_TWO, *healer_spot, 425.3, 0, 100, 100, 0],
    ]}


def woke_snap(t: int, first_on: int, second_on: int) -> dict:
    return {"t": t, "e": "snap", "u": [
        [LASHERS[0], 2340.0, -50.0, 425.3, 0, 100, 0, first_on],
        [LASHERS[1], 2344.0, -50.0, 425.3, 0, 100, 0, second_on],
        [MAIN, 2360.0, -43.0, 425.3, 0, 100, 100, FREYA],
        [FAR, 2380.0, -50.0, 425.3, 0, 100, 100, FREYA],
        [NEAR, 2368.0, -50.0, 425.3, 0, 100, 100, FREYA],
        [HEALER_TWO, 2352.0, -55.0, 425.3, 0, 100, 100, 0],
        [GHOUL, 2342.0, -50.0, 425.3, 0, 100, 0, LASHERS[0]],
    ]}


def submerge_pull() -> list[dict]:
    lasher_hit = {"e": "dmg", "s": LASHERS[0], "d": HEALER_TWO, "ok": 0, "sc": 1, "ab": 0, "rs": 0, "hp": 80.0}
    return [
        {"e": "hdr", "v": 14, "ts": 1795343672000, "map": 603, "inst": 38, "diff": 1, "boss": "elder-stonebark",
         "bin": 1795338959000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 6, "hardmode": {}, "iccbuffs": 0},
         "roster": [{"g": MAIN, "n": "Bulwark", "r": "tank", "c": 2, "h": 0},
                    {"g": FAR, "n": "Faraway", "r": "ranged", "c": 8, "h": 0},
                    {"g": NEAR, "n": "Nearby", "r": "ranged", "c": 3, "h": 0},
                    {"g": HEALER_TWO, "n": "Mender", "r": "heal", "c": 5, "h": 0}]},
        {"t": 0, "e": "unit", "g": FREYA, "en": 32906, "n": "Freya", "b": 1},
        *({"t": 0, "e": "unit", "g": g, "en": 32918, "n": "Detonating Lasher"} for g in LASHERS[:2]),
        {"t": 0, "e": "pull", "boss": "elder-stonebark", "src": "engage"},
        submerge_snap(60000, 2350.0, (2346.0, -55.0)),
        {"t": 61000, "e": "move", "g": NEAR, "k": "point", "x": 2368.0, "y": -50.0, "z": 425.3, "ok": 1,
         "by": fr.CAMP_ACTION},
        {"t": 62000, "e": "move", "g": HEALER_TWO, "k": "point", "x": 2352.0, "y": -55.0, "z": 425.3, "ok": 1,
         "by": fr.CAMP_ACTION},
        submerge_snap(64900, 2368.0, (2352.0, -55.0)),
        {"t": 66000, **lasher_hit, "sp": 0, "a": 5000},
        {"t": 70000, **lasher_hit, "sp": fr.FLAME_LASH, "a": 10000},
        {"t": 71000, **lasher_hit, "sp": 62937, "a": 7000},
        {"t": 72000, **lasher_hit, "d": MAIN, "sp": 0, "a": 9000},
        submerge_snap(75000, 2368.0, (2352.0, -55.0)),
        {"t": 76000, "e": "end", "out": "wipe"},
    ]


def crossing_pull() -> list[dict]:
    lasher, beam = LASHERS[0], (1 << 32) | 60

    def move(t: int, guid: int, by: str, x: float, y: float, priority: str = "forced") -> dict:
        return {"t": t, "e": "move", "g": guid, "k": "point", "x": x, "y": y, "z": 425.3, "ok": 1, "by": by,
                "pr": priority}

    return [
        {"e": "hdr", "v": 14, "ts": 1795343672000, "map": 603, "inst": 38, "diff": 1, "boss": "elder-stonebark",
         "bin": 1795338959000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 6, "hardmode": {}, "iccbuffs": 0},
         "roster": [{"g": MAIN, "n": "Bulwark", "r": "tank", "c": 2, "h": 0},
                    {"g": NEAR, "n": "Nearby", "r": "ranged", "c": 3, "h": 0},
                    {"g": MELEE, "n": "Swinger", "r": "melee", "c": 4, "h": 0}]},
        {"t": 0, "e": "unit", "g": FREYA, "en": 32906, "n": "Freya", "b": 1},
        {"t": 0, "e": "unit", "g": lasher, "en": 32918, "n": "Detonating Lasher"},
        {"t": 0, "e": "unit", "g": beam, "en": 33170, "n": "Sun Beam"},
        {"t": 0, "e": "pull", "boss": "elder-stonebark", "src": "engage"},
        {"t": 60000, "e": "snap", "u": [
            [FREYA, 2362.0, -43.0, 425.3, 0, 100, 0, MAIN],
            [MAIN, 2360.0, -43.0, 425.3, 0, 100, 100, FREYA],
            [NEAR, 2385.0, -50.0, 425.3, 0, 100, 100, FREYA],
            [MELEE, 2366.0, -48.0, 425.3, 0, 100, 100, FREYA],
            [lasher, 2350.0, -50.0, 425.3, 0, 10, 0, MAIN],
            [beam, 2370.0, -50.0, 425.3, 0, 100, 0, 0],
        ]},
        move(60100, MELEE, fr.DODGE_ACTION, 2352.0, -50.0),
        move(60200, NEAR, fr.CAMP_ACTION, 2390.0, -50.0),
        move(60250, NEAR, fr.CAMP_ACTION, 2372.0, -50.0, "combat"),
        move(60300, NEAR, fr.DODGE_ACTION, 2330.0, -70.0),
        move(60400, MAIN, fr.DODGE_ACTION, 2352.0, -50.0),
        move(61000, MELEE, fr.BAIL_ACTION, 2368.0, -50.0),
        {"t": 63000, "e": "death", "g": MELEE, "killer": beam, "x": 2368.0, "y": -50.0, "z": 425.3,
         "rewind": [[62900, beam, 62865, 5000]]},
        {"t": 64000, "e": "end", "out": "wipe"},
    ]


def reach_snap(t: int, on_add: int, add_hp: float, near_alive: bool) -> dict:
    record = pile_snap(t, on_add, add_hp)
    record["u"] += [[HEALER, 2392.0, -40.0, 425.3, 0, 100, 100, 0],
                    [HEALER_TWO, 2360.0, -60.0, 425.3, 0, 100 if near_alive else 0, 100, 0]]
    return record


def reach_pull(on_add: int = 3) -> list[dict]:
    head, *rest = [rec for rec in pile_pull() if rec.get("e") != "snap"]
    head = {**head, "roster": head["roster"] + [{"g": HEALER, "n": "Mender", "r": "heal", "c": 5, "h": 0},
                                                 {"g": HEALER_TWO, "n": "Soother", "r": "heal", "c": 7, "h": 0}]}
    spots = [(60000, 1, 90, True), (60500, 2, 60, True), (61000, 3, 40, False), (61500, 3, 30, False),
             (65000, 1, 100, False), (65500, 0, 100, False)]

    def job(t: int, healer: int, tank: int) -> dict:
        return {"t": t, "e": "note", "g": healer, "k": fr.HEAL_REACH_NOTE, "txt": str(tank)}

    def walk(t: int, healer: int) -> dict:
        return {"t": t, "e": "move", "g": healer, "k": "point", "x": 2370.0, "y": -45.0, "z": 425.3, "ok": 1,
                "by": fr.HEAL_WALK_ACTION, "pr": "combat"}

    jobs = [job(61000, HEALER, ADD), walk(61100, HEALER), walk(61200, HEALER_TWO), job(65200, HEALER, 0),
            walk(65300, HEALER)]
    return [head, *rest, *(reach_snap(t, min(on, on_add), hp, alive) for t, on, hp, alive in spots), *jobs]


def load(records: list[dict]) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / "603_38_elder-stonebark_1795343672.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def printed(show, *args) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
        show(*args)
    return out.getvalue()


class Banner(unittest.TestCase):
    def test_elders_from_their_empowers(self):
        self.assertIn("hard mode: 2 of 3 Elders (Stonebark, Brightleaf), from their empowers",
                      printed(fr.show_banner, load(pull())))

    def test_elders_from_their_channels_and_the_kill_chest(self):
        records = pull() + [cast(2, (1 << 32) | 40 + i, spell) | {"tr": 1}
                            for i, spell in enumerate((62483, 62484, 62485))] + [cast(30500, FREYA, 62952) | {"tr": 1}]
        text = printed(fr.show_banner, load(records))
        self.assertIn("3 of 3 Elders (Stonebark, Ironbranch, Brightleaf), from their essence channels", text)
        self.assertIn("kill chest 62952: 3 Elder(s)", text)

    def test_the_kill_chest_overrules_a_reset_end_record(self):
        records = [rec for rec in pull() if rec.get("e") != "end"]
        records += [cast(30500, FREYA, 62952) | {"tr": 1}, {"t": 30640, "e": "end", "out": "reset"}]
        trace = load(records)
        self.assertEqual(fr.pull_outcome(trace), ("kill", "reset"))
        self.assertIn("outcome kill at 0:30.640 (the end record's reset, overruled by the kill chest)",
                      printed(fr.show_banner, trace))

    def test_an_end_record_without_a_kill_chest_stands(self):
        trace = load(pull())
        self.assertEqual(fr.pull_outcome(trace), ("wipe", None))
        self.assertIn("outcome wipe at 0:31.000, ", printed(fr.show_banner, trace))


class Waves(unittest.TestCase):
    def test_trio_wave_and_a_gift_that_lived_to_heal(self):
        self.assertEqual(printed(fr.show_waves, load(pull())), (
            "WAVES\n"
            "  0:10.000 .. 0:24.000  trio        3 add(s), 1 raid death(s) meanwhile\n"
            "  0:10.000 Eonar's Gift 14.0s, lived to heal, 60% left; on it at most 1 ranged and 0 melee; "
            "0 walk(s) away from it cut, 0 walk(s) to it round the lashers, 0 DoT spread(s) off it by its takers\n"))

    def test_a_melee_filler_on_the_gift_a_walk_away_cut_and_a_walk_to_it(self):
        self.assertEqual(printed(fr.show_waves, load(gift_fill_pull())), (
            "WAVES\n"
            "  0:40.000 Eonar's Gift 2.0s, killed; on it at most 1 ranged and 1 melee; 1 walk(s) away from it cut, "
            "1 walk(s) to it round the lashers, 1 DoT spread(s) off it by its takers\n"))


class Tanks(unittest.TestCase):
    def test_holders_and_area_taunts(self):
        self.assertEqual(printed(fr.show_tanks, load(pull())), (
            "TANKS\n"
            "  Freya on Bulwark/tank 84.8% of the pull\n"
            "    0:14.000 .. 0:16.500 on Bruin/tank\n"
            "  Snaplasher 0:10.000 .. 0:24.000: Bruin/tank 87%, Bulwark/tank 13%\n"
            "  Snaplasher 0:10.000 on Bruin/tank 12.0s: own 0.0s, external 0.0s, both 0.0s (0.0s on a damage cut), "
            "two externals 0.0s, no damage cut 12.0s, none 12.0s; died 0:22.000 under nothing\n"
            "  0:13.500 Bruin Challenging Roar\n"
            "  0:16.200 Bulwark Righteous Defense on Bruin/tank\n"))

    def test_a_loose_snaplasher_its_deaths_bark_and_kite(self):
        self.assertIn("  0:22.000 .. 0:24.000 Snaplasher of 0:10.000 loose 2.0s, 80% to 80%, on Mender/heal, "
                      "Caster/ranged: 1 death(s) to it, 2 hit(s) on its bark, 1 kite order(s), slower than its "
                      "victim in 1 of 2 speed read(s)\n",
                      printed(fr.show_tanks, load(pull() + loose())))

    def test_a_loose_snaplasher_without_kite_rows(self):
        records = [rec for rec in pull() + loose() if rec.get("e") not in ("note", "move", "death")]
        self.assertIn("Snaplasher of 0:10.000 loose 2.0s, 80% to 80%, on Mender/heal, Caster/ranged: "
                      "0 death(s) to it, 2 hit(s) on its bark, 0 kite order(s)\n",
                      printed(fr.show_tanks, load(records)))

    def test_add_tank_cooldowns_under_the_snaplasher(self):
        notes = [{"t": 12000, "e": "note", "g": ADD, "k": "freya.adddef", "txt": "barkskin"},
                 {"t": 12100, "e": "note", "g": HEALER, "k": "freya.addext", "txt": "pain suppression"},
                 {"t": 12200, "e": "note", "g": ADD, "k": "freya.adddef", "txt": "covered"},
                 {"t": 12300, "e": "note", "g": HEALER, "k": "freya.addext", "txt": "none"}]
        text = printed(fr.show_tanks, load(pull() + notes))
        self.assertIn("  0:12.000 Bruin defensive under the Snaplasher: barkskin\n", text)
        self.assertIn("  0:12.100 Mender external on the Snaplasher's tank: pain suppression\n", text)
        self.assertNotIn("covered", text)
        self.assertNotIn(": none", text)

    @staticmethod
    def aura(t: int, spell: int, removed: int) -> dict:
        return {"t": t, "e": "aura", "d": ADD, "s": HEALER, "sp": spell, "r": removed, "st": 1, "dur": 0, "p": 1}

    def test_add_tank_cover_from_own_buttons_and_externals(self):
        aura = self.aura
        auras = [aura(10000, 22812, 0), aura(14000, 22812, 1), aura(13000, 33206, 0), aura(17000, 33206, 1),
                 aura(21000, 47788, 0), aura(21999, 47788, 1), aura(23000, 6940, 0)]
        self.assertIn("  Snaplasher 0:10.000 on Bruin/tank 12.0s: own 4.0s, external 5.0s, both 1.0s (1.0s on a "
                      "damage cut), two externals 0.0s, no damage cut 4.0s, none 4.0s; died 0:22.000 under Guardian "
                      "Spirit\n", printed(fr.show_tanks, load(pull() + auras)))

    def test_externals_on_a_health_button_and_handed_over_early(self):
        aura = self.aura
        auras = [aura(10000, 22812, 0), aura(13000, 22812, 1), aura(13000, 61336, 0), aura(20000, 61336, 1),
                 aura(13500, 33206, 0), aura(19000, 33206, 1), aura(17500, 47788, 0), aura(21000, 47788, 1)]
        self.assertIn("  Snaplasher 0:10.000 on Bruin/tank 12.0s: own 10.0s, external 7.5s, both 6.5s (0.0s on a "
                      "damage cut), two externals 1.5s, no damage cut 1.5s, none 1.0s; died 0:22.000 under nothing\n",
                      printed(fr.show_tanks, load(pull() + auras)))

    def test_the_add_tank_under_a_lasher_pile_his_held_and_pressed_buttons(self):
        text = printed(fr.show_tanks, load(pile_pull()))
        self.assertIn("  1:00.000 .. 1:01.500 Bruin/tank under lashers 1.5s, up to 3 on him, 90% to 30%: held barkskin "
                      "at 90%, survival instincts at 40%; pressed Frenzied Regeneration at 30%; died 1:01.800\n", text)
        self.assertNotIn("1:05.000", text)


class Beams(unittest.TestCase):
    def test_dodges_per_role_and_healers_on_the_holder(self):
        trigger = fr.dodge_trigger_yd()
        self.assertIsNotNone(trigger)
        self.assertEqual(printed(fr.show_beams, load(pull())), (
            "BEAMS\n"
            f"  heal      1 dodge(s), 0 from past {trigger:g} yd, median walk 11.0 yd, 0 ended farther from Freya\n"
            f"  ranged    1 dodge(s), 0 from past {trigger:g} yd, median walk 10.0 yd, 1 ended farther from Freya\n"
            f"  tank      1 dodge(s), 1 from past {trigger:g} yd, median walk 4.0 yd, 0 ended farther from Freya\n"
            "  Snaplasher 0:10.000 .. 0:24.000: healers within 38.5 yd of its holder median 1, under 2 for 100% of it\n"))


class Ghouls(unittest.TestCase):
    def test_ranged_out_of_reach_while_a_ghoul_holds_the_focus(self):
        self.assertEqual(printed(fr.show_ghouls, load(lasher_pull())), (
            "GHOULS\n"
            "  1:00.000 lashers, held 1:00.000 .. 1:00.500: of 4 ranged DPS samples, no lasher within 28.5 yd 50%, "
            "on Freya 50%, inside 18 yd of one 50%; 1 'freya reach held pack' order(s)\n"))

    def test_trio_pull_has_no_lasher_wave(self):
        self.assertEqual(printed(fr.show_ghouls, load(pull())), "GHOULS\n  ghouls never held the pack focus\n")


class Blasts(unittest.TestCase):
    def test_a_walk_back_into_a_low_lashers_blast(self):
        self.assertEqual(printed(fr.show_blasts, load(blast_pull())), (
            "BLASTS\n"
            "  1:00.000 lashers: melee took 1 Detonate hit(s), 1 death(s); 1 of 2 approach order(s) into a low "
            "lasher's blast; melee inside one 33% of samples; 1 of 1 melee bail order(s) away from a low lasher "
            "chasing that bot, 1 with no trio or Conservator up; 1 chase(s) of a melee bot by a low lasher, 0 of "
            "them 5s+ (0 with a trio or Conservator up), its victim walking up to 10 yd\n"))

    def test_bails_from_a_low_lasher_chasing_the_bailing_bot(self):
        self.assertEqual(printed(fr.show_blasts, load(chase_pull())), (
            "BLASTS\n"
            "  1:00.000 lashers: melee took 0 Detonate hit(s), 0 death(s); 0 of 0 approach order(s) into a low "
            "lasher's blast; melee inside one 67% of samples; 2 of 3 melee bail order(s) away from a low lasher "
            "chasing that bot, 1 with no trio or Conservator up; 1 chase(s) of a melee bot by a low lasher, 0 of "
            "them 5s+ (0 with a trio or Conservator up), its victim walking up to 0 yd\n"))

    def test_a_long_chase_with_the_snaplasher_up_ends_a_new_one_on_another_victim(self):
        records = chase_pull() + [chase_snap(66000, 10, True, melee_x=2366.0),
                                  chase_snap(66500, 10, True, victim=BYSTANDER)]
        self.assertIn("; 2 chase(s) of a melee bot by a low lasher, 1 of them 5s+ (1 with a trio or Conservator "
                      "up), its victim walking up to 16 yd\n", printed(fr.show_blasts, load(records)))

    def test_trio_pull_has_no_lasher_wave(self):
        self.assertEqual(printed(fr.show_blasts, load(pull())), "BLASTS\n  no lasher wave\n")


class Lows(unittest.TestCase):
    def test_a_low_lasher_left_chasing_the_back_line(self):
        self.assertEqual(printed(fr.show_lows, load(low_pull())), (
            "LOWS\n"
            "  1:00.000 lashers: 1 under the bail line, 1 of them 8s+ there (1 hitting a player); ranged DPS in reach "
            "of a low lasher hitting a player: 6 sample(s), 67% on one, 33% on another lasher; 1 back-line bail "
            "order(s) from one hitting the back line\n"))

    def test_shooting_the_other_of_two_low_lashers_counts_as_on_one(self):
        self.assertEqual(printed(fr.show_lows, load(two_low_pull())), (
            "LOWS\n"
            "  1:00.000 lashers: 2 under the bail line, 0 of them 8s+ there (0 hitting a player); ranged DPS in reach "
            "of a low lasher hitting a player: 4 sample(s), 100% on one, 0% on another lasher; 0 back-line bail "
            "order(s) from one hitting the back line\n"))

    def test_a_ranged_bot_on_the_gift_with_a_low_lasher_in_reach(self):
        self.assertEqual(printed(fr.show_lows, load(gift_low_pull())), (
            "LOWS\n"
            "  1:00.000 lashers: 1 under the bail line, 0 of them 8s+ there (0 hitting a player); ranged DPS in reach "
            "of a low lasher hitting a player: 4 sample(s), 75% on one, 0% on another lasher, 4 of them with Eonar's "
            "Gift up, 25% on the Gift; 0 back-line bail order(s) from one hitting the back line\n"))

    def test_trio_pull_has_no_lasher_wave(self):
        self.assertEqual(printed(fr.show_lows, load(pull())), "LOWS\n  no lasher wave\n")


class Bombs(unittest.TestCase):
    def test_a_walk_and_a_charge_into_a_live_bomb(self):
        self.assertEqual(printed(fr.show_bombs, load(bomb_pull())), (
            "BOMBS\n"
            "  1 Nature Bomb(s), 2 hit(s) on the raid, 1 death(s) to one\n"
            "  charge (melee): 1 of 1 into a live bomb, 1 then hit by it\n"
            "  freya move away nature bomb (melee): 1 of 1 into a live bomb, 1 then hit by it\n"
            "  5:06.001 Blade/melee died to one: walked in, freya move away nature bomb at 5:00.500\n"))

    def test_trio_pull_has_no_bomb(self):
        self.assertEqual(printed(fr.show_bombs, load(pull())), "BOMBS\n  no Nature Bomb\n")

    def test_escapes_from_a_bomb_at_the_feet_one_at_once_one_after_its_plant_turns_active(self):
        self.assertEqual(printed(fr.show_bombs, load(feet_bomb_pull())), (
            "BOMBS\n"
            "  1 Nature Bomb(s), 0 hit(s) on the raid, 0 death(s) to one\n"
            "  2 landed at a non-tank's feet: escape ordered within 1.5s 1, later 0, from 4.5s on 1, never 0\n"))


class Submerge(unittest.TestCase):
    def test_the_back_line_near_a_submerged_pack_and_the_lasher_damage_after_it_wakes(self):
        self.assertEqual(printed(fr.show_submerge, load(submerge_pull())), (
            "SUBMERGE\n"
            "  1:00.000 lashers: back line within 18 yd of a lasher 2 of 3 at the spawn, 1 of 3 at the wake "
            "(nearest, median 6.0 then 24.0 yd); 2 'freya ranged camp' order(s) in the submerge, 1 ending 18 yd "
            "clear; 0 of 0 woke onto the back line; no Army; 15k lasher melee and Flame Lash on the back line in the "
            "30s after the wake\n"))

    def test_the_armys_ghouls_on_the_lashers_that_woke_onto_the_back_line(self):
        records = submerge_pull() + [
            {"t": 0, "e": "unit", "g": GHOUL, "en": 24207, "n": "Army of the Dead Ghoul"},
            cast(59500, MAIN, fr.ARMY_OF_THE_DEAD),
            woke_snap(66000, HEALER_TWO, NEAR),
            woke_snap(69500, GHOUL, NEAR),
        ]
        self.assertIn("; 2 of 2 woke onto the back line; Army -0.5s after 0 'freya army walk' order(s), cast 21 yd from "
                      "the camp anchor, the back line a median 14 yd from its caster at the wake, ghouls on 1 of the 2 "
                      "still up once they were out; ",
                      printed(fr.show_submerge, load(records)))

    def test_an_army_walked_to_the_camp_anchor_in_the_submerge(self):
        def walk(t: int, x: float) -> dict:
            return {"t": t, "e": "move", "g": MAIN, "k": "point", "x": x, "y": -50.0, "z": 425.3, "ok": 1,
                    "by": fr.ARMY_WALK_ACTION}

        arrived = submerge_snap(62900, 2368.0, (2352.0, -55.0))
        arrived["u"] = [[MAIN, 2376.0, -50.0, 425.3, 0, 100, 100, 0] if row[0] == MAIN else row
                        for row in arrived["u"]]
        records = submerge_pull() + [
            {"t": 0, "e": "unit", "g": GHOUL, "en": 24207, "n": "Army of the Dead Ghoul"},
            walk(60500, 2375.0),
            walk(61500, 2375.0) | {"ok": 0},
            walk(62000, 2376.0),
            arrived,
            cast(63000, MAIN, fr.ARMY_OF_THE_DEAD),
            walk(66000, 2360.0),
            woke_snap(66000, HEALER_TWO, NEAR),
            woke_snap(71600, GHOUL, NEAR),
        ]
        self.assertIn("; Army +3.0s after 2 'freya army walk' order(s), cast 4 yd from the camp anchor, ",
                      printed(fr.show_submerge, load(records)))

    def test_trio_pull_has_no_lasher_wave(self):
        self.assertEqual(printed(fr.show_submerge, load(pull())), "SUBMERGE\n  no lasher wave\n")


class Crossings(unittest.TestCase):
    def test_a_dodge_into_a_blast_a_bail_into_a_beam_and_the_death_after_the_flip(self):
        self.assertEqual(printed(fr.show_crossings, load(crossing_pull())), (
            "CROSSINGS\n"
            "  freya dodge unstable sun beam (back line): 1 order(s), 0 of the 1 given with a low lasher up, ending in "
            "its blast\n"
            "  freya dodge unstable sun beam (melee): 1 order(s), 1 of the 1 given with a low lasher up, ending in its "
            "blast\n"
            "  freya lasher about to blow (melee): 1 order(s), 1 of the 1 given with a beam up, ending in its reach\n"
            "  freya ranged camp (back line): 1 order(s), 0 of the 1 given with a beam up, ending in its reach\n"
            "  melee flips between 'freya dodge unstable sun beam' and 'freya lasher about to blow' inside 3s: 1, "
            "1 death(s) within 6s of one\n"))

    def test_dodges_with_no_lasher_up_cross_nothing(self):
        self.assertEqual(printed(fr.show_crossings, load(pull())), (
            "CROSSINGS\n"
            "  freya dodge unstable sun beam (back line): 3 order(s), 0 of the 0 given with a low lasher up, ending in "
            "its blast\n"
            "  melee flips between 'freya dodge unstable sun beam' and 'freya lasher about to blow' inside 3s: 0, "
            "0 death(s) within 6s of one\n"))

    def test_a_pull_with_no_escape_order(self):
        records = [rec for rec in crossing_pull() if rec.get("e") != "move"]
        self.assertEqual(printed(fr.show_crossings, load(records)), "CROSSINGS\n  no beam dodge or lasher bail\n")


class Reach(unittest.TestCase):
    def test_the_add_tank_under_lashers_out_of_every_healers_range_and_his_death_there(self):
        self.assertEqual(printed(fr.show_reach, load(reach_pull())), (
            "REACH\n"
            "  1:00.000 lashers: Bruin/tank under them 3.0s, no healer within 38.5 yd of him 2.0s, one 1.0s, the "
            "nearest a median 53 yd off then; 1 healer(s) sent, 1 'freya reach lasher tank' order(s); died 1:01.800 "
            "with 0 healer(s) in range\n"))

    def test_lashers_only_on_the_main_tank(self):
        records = [rec for rec in reach_pull(on_add=0) if rec.get("e") != "death"]
        self.assertEqual(printed(fr.show_reach, load(records)),
                         "REACH\n  1:00.000 lashers: none on a tank but Freya's\n")

    def test_trio_pull_has_no_lasher_wave(self):
        self.assertEqual(printed(fr.show_reach, load(pull())), "REACH\n  no lasher wave\n")


class Burn(unittest.TestCase):
    def test_a_conservator_sixth_burned_from_its_spawn(self):
        self.assertEqual(printed(fr.show_burn, load(burn_pull())), (
            "BURN\n"
            "  sixth wave conservator 2:40.000, lived 40s: kill 81s after it spawned, 1 raid death(s) from then on\n"
            "  stacks (noted): 25 at its spawn with Freya at 90%, gone 40s after it with her at 40%\n"
            "  burn called 0s after its spawn; first Bloodlust 2s after its spawn at 25 stacks; 55% of the damage "
            "dealers' damage went out with her as their target until the stacks were gone\n"
            "  Conservator a median 4 yd from her once 10s old\n"
            "  its Grip held 2 bot(s), 2 at once at most; a bot of each role on average tank 2.0s, melee 4.0s, ranged "
            "0.0s; longest 4.0s on Blade/melee\n"
            "  Eonar's Gifts from then on: 1, 1 lived to heal\n"
            "  3:30.000 Blade/melee died to Freya melee\n"))

    def test_without_notes_the_stacks_come_off_the_add_deaths(self):
        text = printed(fr.show_burn, load(burn_pull(noted=False)))
        self.assertIn("stacks (from the add deaths): 101 at its spawn", text)
        self.assertIn("gone 60s after it with her at 30%", text)
        self.assertIn("burn never called; first Bloodlust 2s after its spawn at 101 stacks", text)

    def test_a_lasher_sixth_has_no_conservator_lines(self):
        text = printed(fr.show_burn, load(burn_pull(sixth=32918)))
        self.assertIn("sixth wave lashers 2:40.000", text)
        self.assertNotIn("Conservator", text)
        self.assertNotIn("Grip", text)

    def test_a_pull_that_ended_before_its_sixth_wave(self):
        self.assertEqual(printed(fr.show_burn, load(pull())), "BURN\n  the pull never reached a sixth wave\n")

    def test_across_splits_the_pulls_by_the_sixth_waves_kind(self):
        reads = [fr.burn_read(load(burn_pull())), fr.burn_read(load(burn_pull(noted=False))),
                 fr.burn_read(load(burn_pull(sixth=32918)))]
        self.assertEqual(printed(fr.show_across, reads), (
            "sixth wave conservator: 2 pull(s), 2 kill(s)\n"
            "  spawn to kill 81 (81-81) s; the wave lived 40 (40-40) s\n"
            "  Freya at its spawn 90 (90-90)%, when the stacks were gone 35 (30-40)%\n"
            "  burn called in 1; first Bloodlust 2 (2-2) s after the spawn at 63 (25-101) stacks\n"
            "  damage with her as target until the stacks were gone 55 (55-55)%\n"
            "  Conservator to Freya 4 (4-4) yd\n"
            "  its Grip landed in 2, 2 (2-2) bots at once; seconds a bot tank 2 (2-2), melee 4 (4-4), ranged 0 (0-0), "
            "heal -\n"
            "  Eonar's Gifts 2, lived 2; deaths 2 in 2 pull(s)\n"
            "sixth wave lashers: 1 pull(s), 1 kill(s)\n"
            "  spawn to kill 81 (81-81) s; the wave lived 40 (40-40) s\n"
            "  Freya at its spawn 90 (90-90)%, when the stacks were gone 40 (40-40)%\n"
            "  burn called in 1; first Bloodlust 2 (2-2) s after the spawn at 25 (25-25) stacks\n"
            "  damage with her as target until the stacks were gone 55 (55-55)%\n"
            "  Eonar's Gifts 1, lived 1; deaths 1 in 1 pull(s)\n"))


class Deaths(unittest.TestCase):
    def test_by_killer_and_own_spell(self):
        text = printed(fr.show_deaths, load(pull()))
        self.assertIn("1  Snaplasher melee", text)
        self.assertIn("1  own spell 62438", text)


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_boss(self):
        trace = Trace(FULL_V14)
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
            fr.show_banner(trace)
            for _, _, section in fr.SECTIONS:
                section(trace)
        self.assertIn("not a Freya pull", out.getvalue())


if __name__ == "__main__":
    unittest.main()

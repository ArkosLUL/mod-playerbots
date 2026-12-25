"""Tests for the Festergut reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic 25H pull pins the stands, two spore windows (a spare carrier sent close, a goo flip of the
ranged stack, a shift of each group, the 25-man north half), the goo dodges and a leg flip, the picks, a
swap election with its taunt, a paladin's bubble at 9, the brake, a drag, the tank windows with a Pungent
Blight cover, a stretch at 3 Inhaled Blight, his walk from 0:30, the redirects by target, and the cheat
filter; three more pin each drag's start, end and overshoot against his spot, Vile Gas's range growing
with his stacks, a healer walking without a heal cast through a spore window, and the 8 s after its burst
with a tank death inside and one past them; another pins the bot healers' casts inside his reach before
the pets go loose; the shared v14 fixture shows every section reads empty on a
trace that is not Festergut rather than raising.
"""
from __future__ import annotations

import contextlib
import io
import json
import pathlib
import sys
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from unittest import mock

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import festergut as fg  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"

FESTERGUT = (1 << 32) | 600
BULWARK = 7201  # tank, tank spot 1
AEGIS = 7202    # tank, tank spot 2, takes him at 9
MEND = 7203     # healer, slot 1
SHIV = 7204     # melee, leg
ARCANE = 7205   # ranged, slot 4
IMP = (1 << 32) | 700

ROSTER = ((BULWARK, "Bulwark", "tank"), (AEGIS, "Aegis", "tank"), (MEND, "Mend", "heal"),
          (SHIV, "Shiv", "melee"), (ARCANE, "Arcane", "ranged"))


def note(when: int, guid: int, key: str, value) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": str(value)}


def snap(when: int, target: int) -> dict:
    return {"t": when, "e": "snap", "hz": [], "u": [[FESTERGUT, 0.0, 0.0, 0.0, 0.0, 90.0, 0.0, target, 0, 0, 0, 0]]}


def aura(when: int, guid: int, spell: int, stacks: int = 1, removed: int = 0) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": FESTERGUT, "sp": spell, "r": removed, "st": stacks}


def cast(when: int, source: int, spell: int) -> dict:
    return {"t": when, "e": "cast", "s": source, "d": source, "sp": spell}


def redirect(when: int, source: int, spell: int, target: int) -> dict:
    return {"t": when, "e": "cast", "s": source, "sp": spell, "tgt": target}


def pull(boss: str = "festergut", diff: int = 3, tank_class: int = 1) -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1789800000000, "map": 631, "inst": 5, "diff": diff, "boss": boss,
         "bin": 1789799000000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 2, "iccbuffs": 0},
         "roster": [{"g": guid, "n": name, "r": role, "c": tank_class if role == "tank" else 1, "h": 0}
                    for guid, name, role in ROSTER]},
        {"t": 0, "e": "pull", "boss": boss, "src": "engage"},
        {"t": 1, "e": "unit", "g": FESTERGUT, "en": fg.NPC_FESTERGUT, "n": "Festergut", "lvl": 83, "b": 1},
        {"t": 1, "e": "spell", "sp": 871, "n": "Shield Wall"},
        {"t": 1, "e": "spell", "sp": 31821, "n": "Aura Mastery"},
        snap(0, BULWARK), snap(1000, BULWARK), snap(30000, AEGIS), snap(31000, AEGIS),
        snap(60000, BULWARK), snap(61000, MEND), snap(62000, BULWARK),
        aura(29000, BULWARK, 72552, 9), aura(59000, AEGIS, 72552, 4),
        note(50, BULWARK, fg.SLOT, 20), note(50, AEGIS, fg.SLOT, 21), note(50, MEND, fg.SLOT, 1),
        note(50, SHIV, fg.SLOT, 19), note(50, ARCANE, fg.SLOT, 4),
        note(100, BULWARK, fg.STAND, "tank"), note(100, AEGIS, fg.STAND, "tank"),
        note(100, MEND, fg.STAND, "slot"), note(100, SHIV, fg.STAND, "leg"), note(100, ARCANE, fg.STAND, "slot"),
        note(100, SHIV, "fg.phase", "normal"),
        note(150, ARCANE, "fg.phase", "normal"),
        note(100, MEND, fg.SPORESPOT, 1),
        note(100, MEND, fg.LEG, 1),
        note(100, MEND, fg.CLOSESHIFT, 0), note(100, MEND, fg.FARSHIFT, 0), note(100, MEND, fg.DRAG, 0),
        # He settles off his spot after the pull and Bulwark walks him back
        note(5000, MEND, fg.DRAG, 1), note(5000, BULWARK, fg.STAND, "drag"),
        note(8000, MEND, fg.DRAG, 0), note(8000, BULWARK, fg.STAND, "tank"),
        # Both spores land on the far side: Arcane is sent close; goo flips the ranged stack to spot 2
        aura(19900, ARCANE, fg.SPELL_GAS_SPORE),
        aura(19900, MEND, fg.SPELL_GAS_SPORE),
        note(20000, SHIV, "fg.phase", "spore"),
        note(20100, ARCANE, "fg.phase", "spore"),
        note(20050, ARCANE, fg.CARRIER, 1),
        note(20050, MEND, fg.CARRIER, 2),
        note(20100, ARCANE, fg.STAND, "close"), note(20100, SHIV, fg.STAND, "close"),
        note(20100, MEND, fg.STAND, "far"), note(20100, AEGIS, fg.STAND, "close"),
        note(25000, MEND, fg.SPORESPOT, 2),
        # Goo on the close stack moves it, too far for the holder
        note(26000, MEND, fg.CLOSESHIFT, 2),
        note(32000, MEND, fg.CLOSESHIFT, 0),
        note(32000, ARCANE, "fg.phase", "normal"),
        note(32000, ARCANE, fg.CARRIER, 0), note(32000, MEND, fg.CARRIER, 0),
        note(32050, ARCANE, fg.STAND, "slot"), note(32050, SHIV, fg.STAND, "leg"),
        note(32050, MEND, fg.STAND, "slot"), note(32050, AEGIS, fg.STAND, "tank"),
        aura(59950, SHIV, fg.SPELL_GAS_SPORE),
        note(60000, ARCANE, "fg.phase", "spore"),
        note(60050, SHIV, fg.CARRIER, 1),
        note(61000, MEND, fg.FARSHIFT, 1),
        note(72000, MEND, fg.FARSHIFT, 0),
        note(72000, ARCANE, "fg.phase", "normal"),
        # Goo: Arcane dodges three times, twice the same way, Shiv once onto the other leg, Mend never
        {"t": 24000, "e": "haz", "sp": 72296, "shape": "circle", "x": 0.0, "y": 0.0, "z": 0.0, "ttl": 8000,
         "rad": 12.0},
        {"t": 40000, "e": "haz", "sp": 72296, "shape": "circle", "x": 0.0, "y": 0.0, "z": 0.0, "ttl": 8000,
         "rad": 12.0},
        note(40100, ARCANE, fg.GOO, "spread"),
        note(40100, SHIV, fg.GOO, "stand"),
        note(40100, MEND, fg.GOO, fg.GOO_OUT),
        note(40100, MEND, fg.LEG, 2),
        note(42000, ARCANE, fg.GOO, fg.GOO_OUT),
        note(43000, ARCANE, fg.GOO, "spread"),
        note(45000, ARCANE, fg.GOO, "tight"),
        # Picks, the swap at 9 and the relieved tank's brake
        note(200, BULWARK, fg.TARGET, "boss"), note(200, SHIV, fg.TARGET, "boss"),
        note(40000, AEGIS, fg.TARGET, "brake"), note(45000, AEGIS, fg.TARGET, "boss"),
        note(29500, AEGIS, fg.SWAP, 1),
        {"t": 29600, "e": "act", "g": AEGIS, "a": fg.SWAP_ACTION, "rel": 67.0, "vd": "OK"},
        note(29900, AEGIS, fg.SWAP, 0),
        note(31000, BULWARK, fg.BRAKE, 1), note(51000, BULWARK, fg.BRAKE, 0),
        # Bulwark at 9 again with nobody to take him: the bubble
        aura(84000, BULWARK, 72552, 9),
        note(84500, BULWARK, fg.BLOATCLEAR, 1),
        cast(84600, BULWARK, fg.DIVINE_SHIELD),
        note(84700, BULWARK, fg.BLOATCLEAR, 0),
        # Tank windows: Inhaled Blight on Aegis, Shield Wall in it; Pungent Blight with a cover
        note(35000, AEGIS, fg.DEFENSIVE, "Shield Wall"),
        cast(35100, AEGIS, 871),
        note(36000, AEGIS, fg.DEFENSIVE, "idle"),
        note(36500, AEGIS, fg.HUMAN_CALL, "871"),
        cast(80000, FESTERGUT, 73032),
        note(79000, MEND, fg.COVER, "Aura Mastery"),
        note(79500, ARCANE, fg.PERSONAL, "none"),
        {"t": 31500, "e": "cheat", "g": AEGIS, "k": "icc.tauntfixate", "n": 2, "tgt": FESTERGUT},
        {"t": 50000, "e": "cheat", "g": SHIV, "k": "rf.nitro", "n": 1},
        {"t": 90000, "e": "end", "out": "kill"},
    ]


def race_snap(when: int, target: int, shiv: int, arcane: int, x: float = 0.0) -> dict:
    rows = [[FESTERGUT, x, 0.0, 0.0, 0.0, 90.0, 0.0, target, 0, 0, 0, 0],
            [SHIV, 0.0, 0.0, 0.0, 0.0, 100.0, 0.0, FESTERGUT, 0, 0, 0, shiv],
            [ARCANE, 0.0, 0.0, 0.0, 0.0, 100.0, 0.0, FESTERGUT, 0, 0, 0, arcane]]
    return {"t": when, "e": "snap", "hz": [], "u": rows}


def race_pull() -> list[dict]:
    """One minute of damage: Shiv carries 5k from before the pull, a spore window runs 0:20 to 0:32 at
    half the rate, he swings at Arcane's imp and at Shiv once each before Bulwark dies and at Mend once
    after, and Shiv is braked 2 s. He walks 5 yd out and back before 0:30, which doesn't count, then
    11 yd with one drag."""
    head = pull()[:3]
    head[2] = dict(head[2], mhp=1000000)
    return head + [
        {"t": 1, "e": "unit", "g": IMP, "en": 416, "n": "Blaz", "own": ARCANE},
        note(100, SHIV, "fg.phase", "normal"), note(20000, SHIV, "fg.phase", "spore"),
        note(32000, SHIV, "fg.phase", "normal"),
        note(100, MEND, fg.DRAG, 0), note(11000, MEND, fg.DRAG, 1), note(12000, MEND, fg.DRAG, 0),
        note(45000, MEND, fg.DRAG, 1), note(47000, MEND, fg.DRAG, 0),
        race_snap(-1000, BULWARK, 5000, 0), race_snap(0, BULWARK, 5000, 0),
        race_snap(1000, IMP, 5000, 0), race_snap(1500, BULWARK, 5000, 0),
        race_snap(10000, SHIV, 105000, 50000), race_snap(11000, BULWARK, 105000, 50000, x=5.0),
        race_snap(20000, BULWARK, 205000, 100000), race_snap(32000, BULWARK, 265000, 130000),
        race_snap(45000, MEND, 405000, 200000, x=3.0), race_snap(46000, AEGIS, 405000, 200000, x=7.0),
        race_snap(60000, AEGIS, 545000, 270000, x=3.0),
        {"t": 40000, "e": "death", "g": BULWARK, "killer": FESTERGUT},
        note(50000, SHIV, fg.BRAKE, 1), note(52000, SHIV, fg.BRAKE, 0),
        note(50000, AEGIS, fg.BRAKE, 1), note(55000, AEGIS, fg.BRAKE, 0),
        {"t": 61000, "e": "end", "out": "wipe"},
    ]


def at_spot(guid: int, dx: float, dy: float = 0.0, hp: float = 100.0, target: int = 0) -> list:
    return [guid, fg.BOSS_SPOT[0] + dx, fg.BOSS_SPOT[1] + dy, 0.0, 0.0, hp, 0.0, target, 0, 0, 0, 0]


def drag_pull() -> list[dict]:
    """He stands 6 yd east of his spot; the first drag carries him 4 yd past it to the west, still
    walking at its last sample, the second back to 1 yd east, 0.2 s after the first ended."""
    head = pull()[:3]
    moves = ((4000, 6.0), (5000, 6.0), (7900, -3.0), (8200, -4.0), (10000, 1.0))
    return head + [{"t": when, "e": "snap", "hz": [], "u": [at_spot(FESTERGUT, dx, target=BULWARK)]} for when, dx in moves] + [
        note(100, MEND, fg.DRAG, 0), note(5000, MEND, fg.DRAG, 1), note(8000, MEND, fg.DRAG, 0),
        note(8200, MEND, fg.DRAG, 1), note(10000, MEND, fg.DRAG, 0),
        {"t": 12000, "e": "end", "out": "kill"},
    ]


def vile_gas_pull() -> list[dict]:
    """25H: Vile Gas on Arcane 28.5 yd out with no stack, then on Shiv 6 yd out at three Inhaled Blight,
    its gas hitting Shiv and Bulwark; Mend stands on the 18 yd ring, Aegis is dead."""
    head = pull()[:3]
    rows = [at_spot(FESTERGUT, 0.0), at_spot(BULWARK, -4.2, 5.0), at_spot(AEGIS, 30.0, hp=0.0),
            at_spot(MEND, 0.0, -18.0), at_spot(SHIV, -6.0), at_spot(ARCANE, 0.0, -28.5)]
    return head + [
        {"t": 1, "e": "spell", "sp": 73020, "n": fg.VILE_GAS}, {"t": 1, "e": "spell", "sp": 73174, "n": fg.VILE_GAS},
        {"t": 4000, "e": "snap", "hz": [], "u": rows}, {"t": 39000, "e": "snap", "hz": [], "u": rows},
        {"t": 5000, "e": "cast", "s": FESTERGUT, "sp": 73020, "tgt": ARCANE},
        cast(10000, FESTERGUT, fg.INHALE_BLIGHT), cast(20000, FESTERGUT, fg.INHALE_BLIGHT),
        cast(30000, FESTERGUT, fg.INHALE_BLIGHT),
        {"t": 40000, "e": "cast", "s": FESTERGUT, "sp": 73020, "tgt": SHIV},
        {"t": 42000, "e": "dmg", "s": FESTERGUT, "d": SHIV, "sp": 73020, "a": 6000},
        {"t": 42000, "e": "dmg", "s": FESTERGUT, "d": BULWARK, "sp": 73174, "a": 6000},
        {"t": 44000, "e": "dmg", "s": FESTERGUT, "d": SHIV, "sp": 73174, "a": 6000},
        {"t": 60000, "e": "end", "out": "kill"},
    ]


def heal_snap(when: int, moving: int, tank_hp: float = 90.0) -> dict:
    rows = [[FESTERGUT, 0.0, 0.0, 0.0, 0.0, 90.0, 0.0, BULWARK, 0, 0, 0, 0],
            [BULWARK, 0.0, 0.0, 0.0, 0.0, tank_hp, 0.0, FESTERGUT, 0, 0, 0, 0],
            [MEND, 0.0, 0.0, 0.0, 0.0, 100.0, 0.0, 0, moving, 0, 0, 0]]
    return {"t": when, "e": "snap", "hz": [], "u": rows}


def heal_pull() -> list[dict]:
    """A spore window 0:20 to 0:32 on spot 2: Mend walks from 0:20 to 0:25 with a shield on Bulwark at 0:22.5,
    then walks again at 0:41, past the 8 s after the window. Bulwark drops to 60% at 0:21."""
    head = pull()[:3]
    walks = ((19000, 0), (20000, 1), (21000, 1), (22000, 1), (23000, 1), (24100, 1), (25000, 0), (41000, 1))
    return head + [heal_snap(when, moving, 60.0 if when == 21000 else 90.0) for when, moving in walks] + [
        note(100, SHIV, "fg.phase", "normal"), note(20000, SHIV, "fg.phase", "spore"),
        note(32000, SHIV, "fg.phase", "normal"), note(100, MEND, fg.SPORESPOT, 2),
        {"t": 22500, "e": "cast", "s": MEND, "sp": 48066, "tgt": BULWARK},
        {"t": 42000, "e": "end", "out": "kill"},
    ]


def burst_pull() -> list[dict]:
    """heal_pull's window bursts at 0:32 with 2 Inhaled Blight landed: Mend walks 0:33 to 0:36 with no heal
    cast, Bulwark drops to 40% at 0:34 and dies at 0:38, Aegis dies at 0:45, past the burst's 8 s. Mend heals
    Bulwark for 10k (2k over) at 0:32.5 and Shiv for 4k at 0:33."""
    head = pull()[:3]
    walks = ((19000, 0), (32000, 0), (33000, 1), (34000, 1), (35000, 1), (36000, 0), (44000, 0))
    return head + [heal_snap(when, moving, 40.0 if when == 34000 else 90.0) for when, moving in walks] + [
        note(100, SHIV, "fg.phase", "normal"), note(20000, SHIV, "fg.phase", "spore"),
        note(32000, SHIV, "fg.phase", "normal"),
        cast(5000, FESTERGUT, fg.INHALE_BLIGHT), cast(15000, FESTERGUT, fg.INHALE_BLIGHT),
        {"t": 32500, "e": "heal", "s": MEND, "d": BULWARK, "sp": 48063, "a": 12000, "oh": 2000},
        {"t": 33000, "e": "heal", "s": MEND, "d": SHIV, "sp": 48063, "a": 4000, "oh": 0},
        {"t": 38000, "e": "death", "g": BULWARK, "killer": FESTERGUT},
        {"t": 45000, "e": "death", "g": AEGIS, "killer": FESTERGUT},
        {"t": 50000, "e": "end", "out": "wipe"},
    ]


HYMN = 7206


def slot_spot(slot: int) -> tuple[float, float]:
    return fg.slot_spots()[slot - 1]


def ringed(spot: tuple[float, float]) -> tuple[float, float]:
    return spot[0] + fg.radius("FG_SPORE_RING"), spot[1]


def guide_snap(when: int, target: int, spots: dict, stepped: int = 0) -> dict:
    def where(guid: int) -> tuple[float, float]:
        spot = spots.get(guid, (0.0, 0.0))
        return ringed(spot) if guid == stepped else spot

    rows = [[FESTERGUT, 0.0, 0.0, 0.0, 0.0, 90.0, 0.0, target, 0, 0, 0, 0]]
    rows += [[guid, *where(guid), 0.0, 0.0, 100.0, 0.0, FESTERGUT, int(guid == stepped), 0, 0, 0]
             for guid in (BULWARK, AEGIS, MEND, SHIV, ARCANE, HYMN)]
    return {"t": when, "e": "snap", "hz": [], "u": rows}


def targeted(when: int, source: int, spell: int, target: int) -> dict:
    return {"t": when, "e": "cast", "s": source, "sp": spell, "tgt": target}


def healed_over(when: int, source: int, target: int, spell: int) -> dict:
    return {"t": when, "e": "aura", "d": target, "s": source, "sp": spell, "r": 0, "st": 1}


def guide_pull(diff: int = 3, spots: dict | None = None) -> list[dict]:
    spots = {MEND: slot_spot(4), HYMN: slot_spot(5), ARCANE: slot_spot(11), **(spots or {})}
    head = pull(diff=diff)[:3]
    head[0]["roster"].append({"g": HYMN, "n": "Hymn", "r": "heal", "c": 5, "h": 0})
    spells = ((871, "Shield Wall"), (31821, "Aura Mastery"), (32182, "Heroism"), (33206, "Pain Suppression"),
              (64205, "Divine Sacrifice"), (64843, "Divine Hymn"), (73020, fg.VILE_GAS), (73174, fg.VILE_GAS),
              (fg.SACRIFICE, "Hand of Sacrifice"), (48068, "Renew"), (fg.NITRO, "Nitro Boosts"))
    return head + [{"t": 1, "e": "spell", "sp": spell, "n": name} for spell, name in spells] + [
        guide_snap(0, BULWARK, spots), guide_snap(20000, BULWARK, spots),
        guide_snap(21000, BULWARK, spots, stepped=MEND), guide_snap(22000, BULWARK, spots),
        guide_snap(40000, BULWARK, spots), guide_snap(50000, AEGIS, spots), guide_snap(85000, AEGIS, spots),
        note(50, MEND, fg.SLOT, 4), note(50, HYMN, fg.SLOT, 5), note(50, ARCANE, fg.SLOT, 11),
        note(100, SHIV, "fg.phase", "normal"), note(20000, SHIV, "fg.phase", "spore"),
        note(32000, SHIV, "fg.phase", "normal"),
        note(100, MEND, fg.SPORESPOT, 1), note(100, MEND, fg.SPORESPOT2, 1),
        note(100, MEND, fg.RESIST, "shadow"),
        cast(4000, SHIV, 32182),
        targeted(15000, FESTERGUT, 73020, ARCANE),
        {"t": 17000, "e": "dmg", "s": FESTERGUT, "d": ARCANE, "sp": 73174, "a": 6000},
        aura(29000, BULWARK, 72552, 9),
        cast(10000, FESTERGUT, fg.INHALE_BLIGHT), cast(20000, FESTERGUT, fg.INHALE_BLIGHT),
        cast(30000, FESTERGUT, fg.INHALE_BLIGHT),
        aura(33000, BULWARK, 871), aura(38000, BULWARK, 871, removed=1),
        targeted(34000, SHIV, fg.SACRIFICE, BULWARK), aura(34000, BULWARK, fg.SACRIFICE),
        healed_over(34500, HYMN, SHIV, 48068), aura(37500, BULWARK, fg.SACRIFICE, removed=1),
        note(100, HYMN, fg.EXTERNAL, "none"), note(33600, HYMN, fg.EXTERNAL, "pain suppression"),
        targeted(38000, HYMN, 33206, BULWARK), aura(38000, BULWARK, 33206),
        note(38100, HYMN, fg.EXTERNAL, "none"), aura(46000, BULWARK, 33206, removed=1),
        *[aura(35000, guid, 72103, 3) for guid in (BULWARK, AEGIS, MEND, SHIV, ARCANE, HYMN)],
        cast(40000, FESTERGUT, 73032),
        cast(40200, SHIV, 64205), cast(40500, MEND, 31821), cast(42000, HYMN, 64843),
        targeted(45000, FESTERGUT, 73020, SHIV),
        {"t": 47000, "e": "dmg", "s": FESTERGUT, "d": SHIV, "sp": 73174, "a": 6000},
        {"t": 47000, "e": "dmg", "s": FESTERGUT, "d": MEND, "sp": 73174, "a": 6000},
        cast(50000, FESTERGUT, fg.INHALE_BLIGHT), cast(60000, FESTERGUT, fg.INHALE_BLIGHT),
        cast(70000, FESTERGUT, fg.INHALE_BLIGHT),
        {"t": 90000, "e": "end", "out": "kill"},
    ]


def opening_pull() -> list[dict]:
    """Bulwark takes him at once and the pets go loose at 0:02.5. Mend stands on slot 4, 18 yd out; Hymn,
    12 yd from him, casts Renew at 0:01.2, he turns to it at 0:01.25 and his melee lands at 0:01.3; Hymn
    casts again at 0:02.8, past the opening."""
    head = pull()[:3]
    head[0]["roster"].append({"g": HYMN, "n": "Hymn", "r": "heal", "c": 5, "h": 0})

    def frame(when: int, target: int) -> dict:
        rows = [at_spot(FESTERGUT, 0.0, target=target), at_spot(BULWARK, -5.0),
                [MEND, *slot_spot(4), 0.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0], at_spot(HYMN, 12.0)]
        return {"t": when, "e": "snap", "hz": [], "u": rows}

    return head + [
        {"t": 1, "e": "spell", "sp": 48068, "n": "Renew"},
        frame(0, BULWARK), frame(1250, HYMN), frame(1400, BULWARK), frame(3000, BULWARK),
        note(50, MEND, fg.SLOT, 4), note(50, HYMN, fg.SLOT, 5),
        targeted(1200, HYMN, 48068, BULWARK), targeted(1300, MEND, 48068, BULWARK),
        {"t": 1300, "e": "dmg", "s": FESTERGUT, "d": HYMN, "sp": 0, "a": 30000},
        note(2500, BULWARK, fg.PETSFREE, 1),
        targeted(2800, HYMN, 48068, BULWARK),
        {"t": 5000, "e": "end", "out": "kill"},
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


class Stands(unittest.TestCase):
    def test_roster_and_time_per_kind(self):
        rows = fg.stand_rows(load(pull()))
        self.assertEqual(rows[SHIV]["roster"], [19])
        self.assertEqual(rows[AEGIS]["roster"], [21])
        self.assertEqual(rows[SHIV]["held"]["close"], 11950)
        self.assertEqual(rows[MEND]["held"]["far"], 11950)

    def test_stand_names(self):
        self.assertEqual([fg.stand_name(stand) for stand in (1, 18, 19, 20, 21)],
                         ["slot 1", "slot 18", "leg", "tank 1", "tank 2"])


class Spores(unittest.TestCase):
    def test_each_window_names_its_carriers_their_groups_and_the_stacks(self):
        rows = fg.window_rows(load(pull()))
        self.assertEqual([(row["start"], row["stop"], row["carriers"], row["spots"]) for row in rows], [
            (20000, 32000, [(ARCANE, "close"), (MEND, "far")], ["1", "2"]),
            (60000, 72000, [(SHIV, "close")], ["2"]),
        ])
        self.assertEqual(rows[0]["stood"], {"close": 3, "far": 1})
        self.assertEqual([row["shifts"] for row in rows], [["close (fixed out)"], ["far"]])

    def test_the_north_half_is_a_third_stack_on_25_man(self):
        records = pull()
        records[-1:-1] = [
            aura(59950, ARCANE, fg.SPELL_GAS_SPORE), note(60050, ARCANE, fg.CARRIER, 3),
            note(60100, ARCANE, fg.STAND, "far2"), note(100, MEND, fg.SPORESPOT2, 1),
            note(65000, MEND, fg.SPORESPOT2, 2), note(66000, MEND, fg.FARSHIFT2, 2), note(70000, MEND, fg.FARSHIFT2, 0),
        ]
        row = fg.window_rows(load(records))[1]
        self.assertEqual(row["carriers"], [(ARCANE, "far2"), (SHIV, "close")])
        self.assertEqual((row["spots"], row["spots2"]), (["2"], ["1", "2"]))
        self.assertEqual(row["stood"], {"far2": 1})
        self.assertEqual(row["shifts"], ["far", "far2 (fixed out)"])

    def test_section(self):
        self.assertEqual(printed(fg.show_spores, load(pull())), (
            "SPORES\n"
            "  2 window(s); carriers gained Gas Spore from 1 s before the window opened\n"
            "\n"
            "         from       held  spot   spot2  close   far  far2  carriers\n"
            "     0:20.000   0:12.000  1->2   -          3     1     0  Arcane (close), Mend (far); "
            "shifted close (fixed out)\n"
            "     1:00.000   0:12.000  2      -          0     0     0  Shiv (close); shifted far\n"))


class Flips(unittest.TestCase):
    @staticmethod
    def records() -> list[dict]:
        records = pull()
        records[-1:-1] = [{"t": 1, "e": "spell", "sp": 73034, "n": fg.BLIGHTED_SPORES},
                          aura(32000, ARCANE, 73034), aura(32100, AEGIS, 73034), aura(36000, SHIV, 73034)]
        return records

    def test_each_change_against_its_burst_and_the_stack_it_missed(self):
        rows = fg.flip_rows(load(self.records()))
        self.assertEqual([(row["t"], row["burst"], row["kind"], row["stood"], row["missed"]) for row in rows], [
            (25000, 32000, "far flip 1->2", [MEND], [MEND]),
            (26000, 32000, "close shift (fixed out)", [AEGIS, ARCANE, SHIV], [SHIV]),
            (61000, 72000, "far shift", [], []),
        ])

    def test_section(self):
        self.assertEqual(printed(fg.show_flips, load(self.records())), (
            "FLIPS\n"
            "  3 change(s) inside a spore window, 2 with a stack member missing its Blighted Spores;\n"
            "  each against its burst: how long before it, of the living bots on that stack then those it missed\n"
            "\n"
            "        burst  change                     lead  missed\n"
            "     0:32.000  far flip 1->2              7.0s  1/1 Mend\n"
            "     0:32.000  close shift (fixed out)    6.0s  1/3 Shiv\n"
            "     1:12.000  far shift                 11.0s  0/0\n"))

    def test_a_window_the_pull_ended_inside_is_skipped(self):
        records = pull()
        records[-1] = {"t": 70000, "e": "end", "out": "wipe"}
        self.assertEqual([row["kind"] for row in fg.flip_rows(load(records))],
                         ["far flip 1->2", "close shift (fixed out)"])


class Goo(unittest.TestCase):
    def test_branches_per_bot(self):
        rows = fg.goo_rows(load(pull()))
        self.assertEqual(dict(rows[ARCANE]), {"spread": 2, "tight": 1})
        self.assertEqual(dict(rows[SHIV]), {"stand": 1})
        self.assertNotIn(MEND, rows)

    def test_normal_mode_has_no_goo(self):
        self.assertIn("normal mode: Putricide throws no goo at Festergut", printed(fg.show_goo, load(pull(diff=1))))

    def test_section_counts_impacts_and_the_leg_flip(self):
        out = printed(fg.show_goo, load(pull()))
        self.assertIn("  2 impact(s); the bots dodge 6.5 yd round each, to a spot 7.5 yd out\n", out)
        self.assertIn("  melee leg 1 -> 2\n", out)

    def test_each_impact_lands_flying_from_the_balcony_against_its_burst(self):
        x, y, z = fg.GOO_SOURCE
        records = pull()
        records.insert(-1, {"t": 21000, "e": "haz", "sp": 72296, "shape": "circle", "x": x - 60.0, "y": y, "z": z,
                            "ttl": 8000, "rad": 12.0})
        trace = load(records)
        landed = fg.goo_landings(trace)
        self.assertEqual([(thrown, burst) for thrown, _, burst in landed], [(21000, 32000), (24000, 32000), (40000, None)])
        self.assertEqual(landed[0][1], 26000)
        self.assertIn("    thrown 0:21.000, lands 0:26.000, -6.0 s on its window's burst\n", printed(fg.show_goo, trace))


class Pins(unittest.TestCase):
    @staticmethod
    def records(*extra: dict) -> list[dict]:
        def walk(when: int, guid: int) -> dict:
            return {"t": when, "e": "move", "g": guid, "k": "point", "x": 0.0, "y": 0.0, "z": 0.0, "by": fg.STAND_MOVE}

        records = pull()
        records[-1:-1] = [{"t": 1, "e": "spell", "sp": 47855, "n": "Drain Soul"}, cast(19000, ARCANE, 47855),
                          {"t": 21500, "e": "act", "g": ARCANE, "a": "destroy soul shard", "rel": 60.0, "vd": "OK"},
                          walk(20500, SHIV), walk(23000, ARCANE), walk(26500, MEND), *extra]
        return records

    def test_a_late_walk_names_the_spell_before_it_and_a_flip_restarts_the_clock(self):
        self.assertEqual(fg.pin_rows(load(self.records())),
                         [{"set": 20100, "guid": ARCANE, "stand": "close", "late": 2900, "last": "Drain Soul"}])

    def test_a_flip_restated_by_another_bot_keeps_the_clock(self):
        rows = fg.pin_rows(load(self.records(note(21000, AEGIS, fg.LEG, 1), note(21000, AEGIS, fg.SPORESPOT, 1))))
        self.assertEqual([(row["set"], row["late"]) for row in rows], [(20100, 2900)])

    def test_its_own_goo_dodge_restarts_the_clock(self):
        rows = fg.pin_rows(load(self.records(note(21000, ARCANE, fg.GOO, "spread"))))
        self.assertEqual([(row["set"], row["late"]) for row in rows], [(21000, 2000)])

    def test_its_own_gas_hold_restarts_the_clock(self):
        rows = fg.pin_rows(load(self.records(note(21000, ARCANE, fg.GASHOLD, "hold"))))
        self.assertEqual([(row["set"], row["late"]) for row in rows], [(21000, 2000)])

    def test_goo_on_the_walks_spot_restarts_the_clock_where_it_ends(self):
        goo = {"t": 13000, "e": "haz", "sp": 72296, "shape": "circle", "x": 3.0, "y": 0.0, "z": 0.0, "ttl": 8000,
               "rad": 12.0}
        rows = fg.pin_rows(load(self.records(goo)))
        self.assertEqual([(row["set"], row["late"]) for row in rows], [(13000 + fg.GOO_HAZARD_MS, 1500)])

    def test_a_bot_knocked_off_its_parked_stand_walks_back_on_time(self):
        def parked(when: int) -> dict:
            return {"t": when, "e": "snap", "hz": [], "u": [[MEND, 10.0, 10.0, 0.0, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0]]}

        back = {"t": 36000, "e": "move", "g": MEND, "k": "point", "x": 11.0, "y": 10.0, "z": 0.0, "by": fg.STAND_MOVE}
        self.assertEqual([row["guid"] for row in fg.pin_rows(load(self.records(back)))], [ARCANE, MEND])
        self.assertEqual([row["guid"] for row in fg.pin_rows(load(self.records(parked(35000), back)))], [ARCANE])

    def test_section(self):
        self.assertEqual(printed(fg.show_pins, load(self.records())), (
            "PINS\n"
            "  1 stand walk(s) began 1.5 s or more after the stand was set (a flip, a shift, goo on its spot or the "
            "bot's own goo dodge or gas hold restarts the clock), with the bot's last spell cast before it\n"
            "\n"
            "          set  bot             stand   late  after\n"
            "     0:20.100  Arcane          close   2.9s  Drain Soul\n"))


class Opening(unittest.TestCase):
    def test_casts_inside_his_reach_and_his_melee_until_the_pets_go_loose(self):
        end, rows = fg.opening_heal_rows(load(opening_pull()))
        self.assertEqual(end, 2500)
        self.assertEqual([(row["guid"], row["slot"], round(row["nearest"]), row["casts"], row["hits"]) for row in rows],
                         [(MEND, 4, 18, [], 0), (HYMN, 5, 12, [(1200, 48068)], 1)])

    def test_section(self):
        self.assertEqual(printed(fg.show_opening, load(opening_pull())), (
            "OPENING\n"
            "  the bot healers from the engage to 0:02.500, the later of a tank on him and the pets going loose;\n"
            "  within 16.5 yd of him a healer holds its spells, since a heal's threat there turns him to it\n"
            "\n"
            "    healer          slot  nearest  hits  casts within 16.5 yd\n"
            "    Mend               4   18.0 yd     0  -\n"
            "    Hymn               5   12.0 yd     1  Renew 0:01.200\n"
            "  he turned to Hymn 0:01.250\n"))

    def test_a_victim_that_stopped_is_marked(self):
        records = opening_pull()
        records.insert(-1, note(1260, HYMN, fg.STAND, "victim"))
        self.assertTrue(printed(fg.show_opening, load(records)).endswith("he turned to Hymn 0:01.250 (stopped)\n"))
        late = opening_pull()
        late.insert(-1, note(2600, HYMN, fg.STAND, "victim"))
        self.assertTrue(printed(fg.show_opening, load(late)).endswith("he turned to Hymn 0:01.250\n"))


class Targets(unittest.TestCase):
    def test_time_per_rule(self):
        rows = fg.target_time(load(pull()))
        self.assertEqual(rows["brake"], (1, 5000))
        self.assertEqual(rows["boss"][0], 3)


class Tanks(unittest.TestCase):
    def test_election_brake_and_peaks(self):
        trace = load(pull())
        self.assertEqual(fg.elections(trace), [(29500, AEGIS, 29600)])
        self.assertEqual(fg.brake_time(trace), {BULWARK: (1, 20000)})
        out = printed(fg.show_tanks, trace)
        self.assertIn("2 swap(s) between tanks, at 9 Gastric Bloat by design", out)
        self.assertIn("  0:29.500  Aegis elected, taunted 0.1 s after\n", out)
        self.assertIn("  Bulwark braked 1 time(s), 0:20.000 in all\n", out)
        self.assertIn("  Gastric Bloat peak: Bulwark 9, Aegis 4\n", out)

    def test_bubble_and_drag(self):
        trace = load(pull())
        self.assertEqual(fg.bloat_clears(trace), [(84500, BULWARK, 84600)])
        self.assertEqual(fg.drag_spans(trace), [(5000, 8000)])
        out = printed(fg.show_tanks, trace)
        self.assertIn("  1:24.500  Bulwark at 9 with nobody to take him, bubbled 0.1 s after\n", out)
        self.assertIn("  dragged back to his spot 1 time(s), 0:03.000 in all\n", out)


class Drags(unittest.TestCase):
    def test_where_each_drag_began_and_ended_against_his_spot(self):
        rows = fg.drag_rows(load(drag_pull()))
        self.assertEqual([(row["start"], row["stop"], row["gap"]) for row in rows],
                         [(5000, 8000, 200), (8200, 10000, None)])
        for row, (off, left, past, walked) in zip(rows, ((6.0, 4.0, 4.0, 10.0), (4.0, 1.0, 1.0, 5.0))):
            self.assertAlmostEqual(row["off"], off, places=3)
            self.assertAlmostEqual(row["left"], left, places=3)
            self.assertAlmostEqual(row["past"], past, places=3)
            self.assertAlmostEqual(row["walked"], walked, places=3)

    def test_section(self):
        out = printed(fg.show_drags, load(drag_pull()))
        self.assertIn("  2 drag(s); 1 ended over 2.5 yd off his spot, 1 followed by another within 1 s\n", out)
        self.assertIn("     0:05.000   0:03.000  Bulwark           6.0    4.0    4.0    10.0  0:00.200\n", out)

    def test_no_drag(self):
        self.assertIn("  no drag\n", printed(fg.show_drags, load(race_pull()[:3] + [race_pull()[-1]])))


class VileGas(unittest.TestCase):
    def test_stacks_count_landed_inhales_until_pungent_blight(self):
        records = pull()
        records[-1:-1] = [cast(10000, FESTERGUT, fg.INHALE_BLIGHT), cast(20000, FESTERGUT, fg.INHALE_BLIGHT),
                          cast(25000, FESTERGUT, 73032), cast(30000, FESTERGUT, fg.INHALE_BLIGHT)]
        self.assertEqual(fg.blight_steps(load(records)), [(13500, 1), (23500, 2), (25000, 0), (33500, 1), (80000, 0)])

    def test_range_grows_with_his_stacks(self):
        rows = fg.vile_gas_rows(load(vile_gas_pull()))
        self.assertEqual([(row["t"], row["stacks"], row["target"], row["past"], row["hit"]) for row in rows],
                         [(5000, 0, ARCANE, 2, 0), (40000, 3, SHIV, 1, 2)])
        self.assertAlmostEqual(rows[0]["radius"], 14.5)
        self.assertAlmostEqual(rows[1]["radius"], 19.3)
        self.assertAlmostEqual(rows[1]["gap"], 6.0)

    def test_section(self):
        self.assertEqual(printed(fg.show_vile_gas, load(vile_gas_pull())), (
            "VILE GAS\n"
            "  2 cast(s); 2 with fewer than 8 past his melee by 5 yd, where he takes anyone; 1 on a player inside it\n"
            "    0:05.000  0 stack(s), 14.5 yd:  2 past; on Arcane (ranged) out, 0 hit\n"
            "    0:40.000  3 stack(s), 19.3 yd:  1 past; on Shiv (melee) IN, 2 hit\n"))


class Defensives(unittest.TestCase):
    def test_window_cast_call_and_cover(self):
        out = printed(fg.show_defensives, load(pull()))
        self.assertIn("  0:35.000  Aegis       0:01.000  offered Shield Wall; cast Shield Wall +0.1s\n", out)
        self.assertIn("  calls to a human tank  871 0:36.500\n", out)
        self.assertIn("  Pungent Blight 1:20.000: Aura Mastery Mend\n", out)

    def test_three_stacks_name_the_holder_his_buttons_and_tank_deaths(self):
        records = pull()
        records[-1:-1] = [
            cast(20000, FESTERGUT, fg.INHALE_BLIGHT), cast(20000, FESTERGUT, fg.INHALE_BLIGHT),
            cast(40000, FESTERGUT, fg.INHALE_BLIGHT), cast(60000, FESTERGUT, fg.INHALE_BLIGHT),
            cast(61000, BULWARK, 871), cast(62500, BULWARK, 871), cast(70000, AEGIS, 871),
            {"t": 76000, "e": "death", "g": BULWARK, "killer": FESTERGUT},
            {"t": 76000, "e": "death", "g": SHIV, "killer": FESTERGUT},
        ]
        trace = load(records)
        self.assertEqual(fg.major_rows(trace), [{"start": 63500, "stop": 80000, "holder": BULWARK,
                                                 "cast": [(62500, "Shield Wall")],
                                                 "deaths": [(76000, BULWARK)]}])
        self.assertIn("  3 Inhaled Blight 1:03.500 for 0:16.500: Bulwark cast Shield Wall -1.0s; "
                      "tank deaths Bulwark 1:16.000\n", printed(fg.show_defensives, trace))

    def test_no_stretch_before_the_third_inhale(self):
        records = pull()
        records[-1:-1] = [cast(20000, FESTERGUT, fg.INHALE_BLIGHT), cast(40000, FESTERGUT, fg.INHALE_BLIGHT)]
        self.assertEqual(fg.major_rows(load(records)), [])


class Race(unittest.TestCase):
    def test_damage_by_mark_role_and_window(self):
        row = fg.race_rows(load(race_pull()))
        self.assertEqual(row["hp"], 1000000)
        self.assertEqual(row["marks"], [(60000, 810000)])
        self.assertEqual(row["last"], 810000)
        self.assertAlmostEqual(row["roles"]["melee"], 540000 / 61)
        self.assertAlmostEqual(row["roles"]["ranged"], 270000 / 61)
        self.assertAlmostEqual(row["spore"], 7500.0)
        self.assertAlmostEqual(row["normal"], 15000.0)

    def test_non_tanks_hit_before_a_tank_died_and_damage_dealers_braked(self):
        row = fg.race_rows(load(race_pull()))
        self.assertEqual(row["hits"], [(10000, SHIV)])
        self.assertEqual(row["pets"], 1)
        self.assertEqual(row["braked"], (1, 2000))

    def test_walk_and_drags_count_from_half_a_minute(self):
        yards, drags = fg.race_rows(load(race_pull()))["walk"]
        self.assertAlmostEqual(yards, 11.0)
        self.assertEqual(drags, 1)

    def test_section(self):
        self.assertEqual(printed(fg.show_race, load(race_pull())), (
            "RACE\n"
            "  his health 1.00M, berserk at 5:00\n"
            "  raid damage by 1:00 0.8M, 0.8M (81.0% of his health) by the end at 1:01.000\n"
            "  per second: raid 13.3k, melee 8.9k, ranged 4.4k, tank 0.0k; in spore windows 7.5k, outside 15.0k\n"
            "  he hit a non-tank 1 time(s) before a tank died: 0:10.000 Shiv (melee); a pet 1 time(s)\n"
            "  damage dealers braked: 1 bot(s), 0:02.000 in all\n"
            "  he walked 11 yd from 0:30, dragged back 1 time(s)\n"))


class Redirects(unittest.TestCase):
    def records(self) -> list[dict]:
        """Shiv's Tricks land on the holder, on Aegis 1.5 s before he turns to her, and on a ranged; Arcane's
        Misdirections on the holder, then on Bulwark while Aegis holds him."""
        records = pull()
        records[-1:-1] = [
            redirect(10000, SHIV, fg.TRICKS, BULWARK), redirect(28500, SHIV, fg.TRICKS, AEGIS),
            redirect(45000, SHIV, fg.TRICKS, ARCANE),
            redirect(5000, ARCANE, fg.MISDIRECTION, BULWARK), redirect(40000, ARCANE, fg.MISDIRECTION, BULWARK),
        ]
        return records

    def test_casts_by_target(self):
        self.assertEqual(fg.redirect_rows(load(self.records())), [
            {"guid": ARCANE, "spell": "Misdirection", "casts": 2, "cap": 4, "holder": 1, "taker": 0, "tank": 1,
             "other": 0},
            {"guid": SHIV, "spell": "Tricks", "casts": 3, "cap": 4, "holder": 1, "taker": 1, "tank": 0, "other": 1},
        ])

    def test_section(self):
        self.assertEqual(printed(fg.show_redirects, load(self.records())), (
            "REDIRECTS\n"
            "  casts against the 30 s cooldown, by target: the tank he was on, the tank he turned to within 3 s, "
            "another tank, anyone else\n"
            "\n"
            "    bot             spell         casts  cap  holder  taker  tank  other\n"
            "    Arcane          Misdirection      2    4       1      0     1      0\n"
            "    Shiv            Tricks            3    4       1      1     0      1\n"))

    def test_none_cast(self):
        self.assertIn("  no Misdirection or Tricks of the Trade cast\n", printed(fg.show_redirects, load(pull())))


class Healers(unittest.TestCase):
    def test_walking_without_a_heal_cast_per_pull_and_window(self):
        rows = fg.healer_rows(load(heal_pull()))
        self.assertEqual(rows["healers"], [MEND])
        self.assertEqual(rows["pull"], {MEND: 4900})
        self.assertEqual(rows["all"], 4900)
        self.assertEqual(rows["windows"], [{"start": 20000, "stop": 32000, "spots": ["2"], "held": {MEND: 3900},
                                            "all": 3900, "low": 60.0}])

    def test_section(self):
        self.assertEqual(printed(fg.show_healers, load(heal_pull())), (
            "HEALERS\n"
            "  seconds each bot healer walked with no heal cast for 1.5 s, and every one at once;\n"
            "  each spore window to 8 s past its end, with the lowest health of the tank he was on\n"
            "\n"
            "  pull: Mend 4.9; all at once 4.9\n"
            "     0:20.000  spot 2      Mend 3.9; all at once 3.9; tank low 60%\n"))


class Bursts(unittest.TestCase):
    def test_the_holder_its_healing_the_walk_and_the_tank_deaths_after_each_burst(self):
        out = fg.burst_rows(load(burst_pull()))
        self.assertEqual(out["bursts"], [{"t": 32000, "stop": 40000, "stacks": 2, "holder": BULWARK, "low": 40.0,
                                          "holder_heal": 10000, "heal": 14000, "walked": 3000,
                                          "deaths": [(38000, BULWARK)]}])
        self.assertEqual((out["tank_deaths"], out["after"]), (2, 1))
        self.assertAlmostEqual(out["share"], 8000 / 50000)

    def test_section(self):
        self.assertEqual(printed(fg.show_bursts, load(burst_pull())), (
            "BURSTS\n"
            "  2 tank death(s) before the berserk, 1 within 8 s of a spore burst, 16% of the pull\n"
            "  each burst's 8 s: his stacks, the tank he was on at its lowest, the bot healers' healing on it of all,\n"
            "  their seconds walking with no heal cast, summed\n"
            "\n"
            "     0:32.000  2 stack(s)  Bulwark      low  40%  healed 10k of 14k  walked 3.0; "
            "tank deaths Bulwark 0:38.000\n"))

    def test_no_burst(self):
        records = race_pull()
        self.assertIn("  no spore burst before the berserk\n",
                      printed(fg.show_bursts, load(records[:3] + [records[-1]])))


class Guide(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(fg.show_guide, load(guide_pull())), (
            "GUIDE\n"
            "  each guide tactic: pass or FAIL against its rule [in brackets], then what the pull measured\n"
            "\n"
            "    opening spots                 pass  [each slot 26 yd out held at the engage, no non-tank or pet "
            "within 23 yd before it, his melee only on tanks until the pets go loose] 1/1 on their slot at the "
            "engage, first on Bulwark "
            "(tank), a tank on him from 0:00.000\n"
            "    lust on the pull              pass  [by 0:10] Heroism 0:04.000\n"
            "    stack points planted          pass  [a healer on each, off it under 1.0 s a window] "
            "slot 4 Mend (heal), slot 5 Hymn (heal); off the point 0.5 s a window on the home anchor\n"
            "    Inoculated at Pungent Blight  pass  [90% of the living at 3, less a burst under 6 s before it] "
            "0:43 6/6\n"
            "    swap before 10 Gastric Bloat  pass  [peak 9 or under, no explosion] peak 9, 1 swap(s)\n"
            "    tank buttons at 3 Inhaled     FAIL  [75% of each stretch covered] 0:33 100%, 1:13 0%\n"
            "    externals at 3 Inhaled        FAIL  [one on the holder each stretch] "
            "0:33 Hand of Sacrifice + Pain Suppression (called pain suppression), 1:13 none (none called)\n"
            "    Sacrifice at 3 Inhaled        FAIL  [a paladin's Hand on the holder each stretch, HoTs on it, it lives] "
            "0:33 Shiv, 1 HoT(s); 1:13 none\n"
            "    Pungent Blight covers         pass  [Aura Mastery on shadow and Divine Sacrifice each cast] "
            "0:40 Aura Mastery Mend (shadow), Divine Sacrifice Shiv\n"
            "    raid heal after Pungent       pass  [Divine Hymn or Tranquility within 8 s] 0:40 Divine Hymn\n"
            "    Vile Gas spread               FAIL  [one player a cast] 2 cast(s), 1 hit more than one, most 2\n"
            "    Nitro Boosts on long walks    FAIL  [used, each on a 15 yd walk, none by the tank he is on] "
            "none used\n"))

    def test_an_opening_bot_off_its_slot_fails(self):
        verdict, measured = fg.guide_opening(load(guide_pull(spots={ARCANE: slot_spot(13)})))
        self.assertEqual((verdict, measured), ("FAIL", "0/1 on their slot at the engage, first on Bulwark (tank), "
                                                       "a tank on him from 0:00.000"))
        self.assertEqual([(slot, round(yd)) for _, slot, yd in fg.opening_rows(load(guide_pull()))], [(11, 0)])

    def test_an_opening_bot_off_its_slot_names_the_gate(self):
        records = guide_pull(spots={ARCANE: slot_spot(13)})
        records.insert(-1, note(0, MEND, fg.OPENWAIT, 3))
        self.assertEqual(fg.guide_opening(load(records))[1],
                         "0/1 on their slot at the engage, first on Bulwark (tank), a tank on him from 0:00.000, "
                         "opening gate a blessing")
        unchecked = guide_pull(spots={ARCANE: slot_spot(13)})
        unchecked.insert(-1, note(0, MEND, fg.OPENWAIT, 5))
        self.assertTrue(fg.guide_opening(load(unchecked))[1].endswith("opening gate never checked"))
        on_slot = guide_pull()
        on_slot.insert(-1, note(0, MEND, fg.OPENWAIT, 3))
        self.assertNotIn("gate", fg.guide_opening(load(on_slot))[1])

    def test_a_ready_gate_names_its_lead_and_last_wait(self):
        records = guide_pull(spots={ARCANE: slot_spot(13)})
        records[-1:-1] = [note(0, MEND, fg.OPENWAIT, 0), note(0, MEND, fg.OPENLEAD, 3660),
                          note(0, MEND, fg.OPENHELD, 3)]
        self.assertTrue(fg.guide_opening(load(records))[1].endswith(
            "opening gate ready 3.7 s before the engage after a blessing"))
        first = guide_pull(spots={ARCANE: slot_spot(13)})
        first[-1:-1] = [note(0, MEND, fg.OPENWAIT, 0), note(0, MEND, fg.OPENLEAD, 31000),
                        note(0, MEND, fg.OPENHELD, 0)]
        self.assertTrue(fg.guide_opening(load(first))[1].endswith(
            "opening gate ready 31.0 s before the engage, never held"))

    def test_an_opening_bot_pulling_him_fails(self):
        spots = {MEND: slot_spot(4), HYMN: slot_spot(5), ARCANE: slot_spot(11)}
        records = guide_pull()
        records.insert(3, guide_snap(-1000, ARCANE, spots))
        self.assertEqual(fg.guide_opening(load(records)),
                         ("FAIL", "1/1 on their slot at the engage, first on Arcane (ranged), "
                                  "a tank on him from 0:00.000, nearest before it Mend 18.0 yd"))

    @staticmethod
    def trailing_pet(yd: float) -> list[dict]:
        def row(guid: int, x: float, y: float) -> list:
            return [guid, x, y, 0.0, 0.0, 100.0, 0.0, 0, 1, 0, 0, 0]

        records = guide_pull()
        records[3:3] = [{"t": 1, "e": "unit", "g": IMP, "en": 416, "n": "Blaz", "own": ARCANE},
                        {"t": -1000, "e": "snap", "hz": [],
                         "u": [row(ARCANE, *slot_spot(11)), row(BULWARK, fg.BOSS_SPOT[0], fg.BOSS_SPOT[1] - 20.0),
                               row(IMP, fg.BOSS_SPOT[0], fg.BOSS_SPOT[1] - yd)]}]
        return records

    def test_a_pet_trailing_inside_his_aggro_range_before_the_engage_fails(self):
        self.assertEqual(fg.guide_opening(load(self.trailing_pet(22.6))),
                         ("FAIL", "1/1 on their slot at the engage, first on Bulwark (tank), "
                                  "a tank on him from 0:00.000, nearest before it Blaz (Arcane) 22.6 yd"))

    def test_a_pet_trailing_outside_his_aggro_range_passes(self):
        self.assertEqual(fg.guide_opening(load(self.trailing_pet(24.0))),
                         ("pass", "1/1 on their slot at the engage, first on Bulwark (tank), "
                                  "a tank on him from 0:00.000, nearest before it Blaz (Arcane) 24.0 yd"))

    @staticmethod
    def healer_first(*extra: dict) -> list[dict]:
        spots = {MEND: slot_spot(4), HYMN: slot_spot(5), ARCANE: slot_spot(11)}
        records = guide_pull()
        first = next(index for index, rec in enumerate(records) if rec.get("e") == "snap")
        records[first:first + 1] = [guide_snap(0, MEND, spots), *extra, guide_snap(800, BULWARK, spots)]
        return records

    def test_a_healer_he_turns_to_before_the_tank_passes_unhit(self):
        records = self.healer_first(note(500, MEND, fg.PETSFREE, 0))
        records.insert(-1, note(2500, MEND, fg.PETSFREE, 1))
        self.assertEqual(fg.guide_opening(load(records)),
                         ("pass", "1/1 on their slot at the engage, first on Mend (heal), a tank on him from "
                                  "0:00.800, pets loose from 0:02.500"))

    def test_his_melee_on_a_non_tank_before_a_tank_fails(self):
        records = self.healer_first({"t": 600, "e": "dmg", "s": FESTERGUT, "d": MEND, "sp": 0, "a": 30000})
        self.assertEqual(fg.guide_opening(load(records)),
                         ("FAIL", "1/1 on their slot at the engage, first on Mend (heal), a tank on him from "
                                  "0:00.800, his melee on Mend before 0:00.800"))

    def test_his_melee_on_a_healer_before_the_pets_go_loose_fails(self):
        records = self.healer_first()
        records[-1:-1] = [{"t": 1300, "e": "dmg", "s": FESTERGUT, "d": MEND, "sp": 0, "a": 30000},
                          note(2500, MEND, fg.PETSFREE, 1),
                          {"t": 3000, "e": "dmg", "s": FESTERGUT, "d": HYMN, "sp": 0, "a": 30000}]
        self.assertEqual(fg.guide_opening(load(records)),
                         ("FAIL", "1/1 on their slot at the engage, first on Mend (heal), a tank on him from "
                                  "0:00.800, his melee on Mend before 0:02.500, pets loose from 0:02.500"))

    def test_a_pet_he_turns_to_before_a_tank_fails_unhit(self):
        spots = {MEND: slot_spot(4), HYMN: slot_spot(5), ARCANE: slot_spot(11)}
        records = guide_pull()
        first = next(index for index, rec in enumerate(records) if rec.get("e") == "snap")
        records[first:first + 1] = [{"t": 1, "e": "unit", "g": IMP, "en": 416, "n": "Blaz", "own": ARCANE},
                                    guide_snap(0, IMP, spots), guide_snap(800, BULWARK, spots)]
        self.assertEqual(fg.guide_opening(load(records)),
                         ("FAIL", "1/1 on their slot at the engage, first on Blaz (Arcane) (?), a tank on him "
                                  "from 0:00.800, on pet Blaz (Arcane) before it"))

    def test_a_sacrifice_needs_hots_and_a_living_paladin(self):
        records = [rec for rec in guide_pull() if rec.get("sp") != 48068]
        records.insert(-1, {"t": 39000, "e": "death", "g": SHIV, "killer": FESTERGUT})
        self.assertEqual(fg.guide_sacrifice(load(records)), ("FAIL", "0:33 Shiv, 0 HoT(s), died; 1:13 none"))

    def test_nitro_on_a_long_walk(self):
        spots = {MEND: slot_spot(4), HYMN: slot_spot(5), ARCANE: slot_spot(4)}
        records = guide_pull()
        records[-1:-1] = [cast(50500, ARCANE, fg.NITRO), guide_snap(55500, AEGIS, spots)]
        self.assertEqual(fg.guide_nitro(load(records)),
                         ("pass", "1 use(s): 1 ranged; 0 by the tank he was on, shortest walk 14 yd"))

    def test_nitro_takes_the_farthest_point_and_skips_a_cut_walk(self):
        there = {MEND: slot_spot(4), HYMN: slot_spot(5), ARCANE: slot_spot(4)}
        home = {MEND: slot_spot(4), HYMN: slot_spot(5), ARCANE: slot_spot(11)}
        records = guide_pull()
        records[-1:-1] = [cast(50500, ARCANE, fg.NITRO), guide_snap(52500, AEGIS, there),
                          guide_snap(55000, AEGIS, home), cast(88000, HYMN, fg.NITRO)]
        self.assertEqual(fg.guide_nitro(load(records)),
                         ("pass", "2 use(s): 1 heal, 1 ranged; 0 by the tank he was on, shortest walk 14 yd, "
                                  "1 cut short by the pull's end, a death or a goo dodge"))

    def test_nitro_turned_by_its_own_goo_dodge_skips_its_length(self):
        spots = {MEND: slot_spot(4), HYMN: slot_spot(5), ARCANE: slot_spot(11)}
        records = guide_pull()
        records[-1:-1] = [cast(50500, ARCANE, fg.NITRO), guide_snap(52500, AEGIS, spots, stepped=ARCANE)]
        self.assertEqual(fg.guide_nitro(load(records))[0], "FAIL")
        records.insert(-1, note(51000, ARCANE, fg.GOO, "stand"))
        self.assertEqual(fg.guide_nitro(load(records)),
                         ("pass", "1 use(s): 1 ranged; 0 by the tank he was on, shortest walk 0 yd, "
                                  "1 cut short by the pull's end, a death or a goo dodge"))

    def test_nitro_by_a_non_tank_he_flickers_to_passes(self):
        home = {MEND: slot_spot(4), HYMN: slot_spot(5), ARCANE: slot_spot(11)}
        there = {MEND: slot_spot(4), HYMN: slot_spot(5), ARCANE: slot_spot(4)}
        records = guide_pull()
        records[-1:-1] = [guide_snap(50400, ARCANE, home), cast(50500, ARCANE, fg.NITRO),
                          guide_snap(50600, AEGIS, home), guide_snap(55500, AEGIS, there)]
        self.assertEqual(fg.guide_nitro(load(records)),
                         ("pass", "1 use(s): 1 ranged; 0 by the tank he was on, shortest walk 14 yd"))

    def test_nitro_by_the_holder_fails(self):
        records = guide_pull()
        records.insert(-1, cast(50500, AEGIS, fg.NITRO))
        self.assertEqual(fg.guide_nitro(load(records)),
                         ("FAIL", "1 use(s): 1 tank; 1 by the tank he was on, shortest walk 0 yd"))

    def test_ten_man_has_one_stack_point_on_slot_1(self):
        records = [note(50, MEND, fg.SLOT, 1) if rec.get("k") == fg.SLOT and rec["g"] == MEND else rec
                   for rec in guide_pull(diff=2, spots={MEND: slot_spot(1)})]
        self.assertEqual(fg.stack_point_rows(load(records)), [{"slot": 1, "guid": MEND, "off": 1000, "windows": 1}])

    def test_a_step_off_a_flipped_anchor_does_not_count(self):
        rows = fg.stack_point_rows(load(guide_pull() + [note(20500, MEND, fg.SPORESPOT, 2)]))
        self.assertEqual([(row["slot"], row["off"]) for row in rows], [(4, 0), (5, 0)])

    def test_a_vile_gas_step_off_the_point_does_not_count(self):
        rows = fg.stack_point_rows(load(guide_pull() + [note(21000, MEND, fg.STAND, "gas"),
                                                        note(22000, MEND, fg.STAND, "far")]))
        self.assertEqual([(row["slot"], row["off"]) for row in rows], [(4, 0), (5, 0)])

    def test_a_healer_ringing_its_stack_point_fails(self):
        verdict, measured = fg.guide_stack_points(load(guide_pull(spots={MEND: ringed(slot_spot(4))})))
        self.assertEqual(verdict, "FAIL")
        self.assertIn("off the point 6.0 s a window", measured)

    def test_a_ranged_on_a_stack_point_fails(self):
        records = [note(50, ARCANE, fg.SLOT, 5) if rec.get("k") == fg.SLOT and rec["g"] == HYMN else rec
                   for rec in guide_pull() if rec.get("k") != fg.SLOT or rec["g"] != ARCANE]
        verdict, measured = fg.guide_stack_points(load(records))
        self.assertEqual(verdict, "FAIL")
        self.assertIn("slot 5 Arcane (ranged)", measured)

    def test_inoculated_counts_the_living_only(self):
        records = [aura(35000, HYMN, 72103, 2) if rec.get("sp") == 72103 and rec["d"] == HYMN else rec
                   for rec in guide_pull()]
        self.assertEqual(fg.guide_inoculated(load(records)), ("FAIL", "0:43 5/6"))
        dead = [dict(rec, u=[row[:5] + [0.0] + row[6:] if row[0] == HYMN else row for row in rec["u"]])
                if rec.get("e") == "snap" else rec for rec in records]
        self.assertEqual(fg.inoculated_rows(load(dead)), [(43000, 5, 5, 3)])

    def test_a_burst_too_close_to_the_landing_is_not_due(self):
        records = [aura(35000, HYMN, 72103, 2) if rec.get("sp") == 72103 and rec["d"] == HYMN else rec
                   for rec in guide_pull()]
        late = [note(38000, SHIV, "fg.phase", "normal") if rec.get("k") == "fg.phase" and rec["t"] == 32000 else rec
                for rec in records]
        self.assertEqual(fg.guide_inoculated(load(late)), ("pass", "0:43 6/6 at 2"))
        self.assertEqual(fg.guide_inoculated(load(records)), ("FAIL", "0:43 5/6"))

    def test_inoculated_counts_a_stack_landing_inside_the_cast(self):
        records = [aura(41000, HYMN, 72103, 3) if rec.get("sp") == 72103 and rec["d"] == HYMN else rec
                   for rec in guide_pull()]
        records.insert(-1, aura(43000, HYMN, 72103, 3, removed=1))
        self.assertEqual(fg.guide_inoculated(load(records)), ("pass", "0:43 6/6"))

    def test_inoculated_taken_by_the_blight_just_before_its_landing_still_counts(self):
        records = guide_pull()
        records.insert(-1, aura(42990, HYMN, 72103, 3, removed=1))
        self.assertEqual(fg.guide_inoculated(load(records)), ("pass", "0:43 6/6"))
        records.insert(-1, aura(39000, ARCANE, 72103, 3, removed=1))
        self.assertEqual(fg.guide_inoculated(load(records)), ("FAIL", "0:43 5/6"))

    def test_a_pungent_blight_the_kill_cut_off_is_not_counted(self):
        records = guide_pull()
        records.insert(-1, cast(88500, FESTERGUT, 73032))
        self.assertEqual(fg.guide_inoculated(load(records)), ("pass", "0:43 6/6"))

    def test_a_stretch_without_a_hand_names_why_each_paladin_held_it(self):
        records = [rec for rec in guide_pull() if rec.get("sp") != fg.SACRIFICE]
        records[-1:-1] = [note(30500, SHIV, fg.HANDWHY, "idle"), note(33600, SHIV, fg.HANDWHY, "cooldown"),
                          note(46500, SHIV, fg.HANDWHY, "idle")]
        self.assertEqual(fg.guide_sacrifice(load(records)), ("FAIL", "0:33 none (Shiv cooldown); 1:13 none"))

    def test_aura_mastery_off_the_shadow_aura_fails(self):
        records = [note(100, MEND, fg.RESIST, "frost") if rec.get("k") == fg.RESIST else rec for rec in guide_pull()]
        self.assertEqual(fg.guide_covers(load(records)),
                         ("FAIL", "0:40 Aura Mastery Mend (frost), Divine Sacrifice Shiv"))

    def test_a_pungent_blight_the_kill_cut_off_needs_no_cover(self):
        records = guide_pull()
        records.insert(-1, cast(88500, FESTERGUT, 73032))
        self.assertEqual(fg.guide_covers(load(records)),
                         ("pass", "0:40 Aura Mastery Mend (shadow), Divine Sacrifice Shiv"))
        self.assertEqual(fg.guide_raid_heals(load(records)), ("pass", "0:40 Divine Hymn"))

    def test_gastric_explosion_fails_the_swap(self):
        records = guide_pull()
        records.insert(-1, {"t": 60000, "e": "dmg", "s": BULWARK, "d": BULWARK, "sp": 72230, "a": 9000})
        self.assertEqual(fg.guide_swap(load(records)), ("FAIL", "peak 9, 1 swap(s), Gastric Explosion"))

    def test_externals_before_the_probe(self):
        records = [rec for rec in guide_pull() if rec.get("k") != fg.EXTERNAL]
        self.assertEqual(fg.guide_externals(load(records)),
                         ("FAIL", "0:33 Hand of Sacrifice + Pain Suppression, 1:13 none"))

    def test_lines_without_their_mechanic(self):
        records = guide_pull()
        rows = fg.guide_rows(load(records[:3] + [records[-1]]))
        self.assertEqual([verdict for _, _, verdict, _ in rows],
                         ["n/a", "FAIL", "FAIL", "n/a", "pass", "n/a", "n/a", "n/a", "n/a", "n/a", "n/a", "FAIL"])
        self.assertEqual(rows[1][3], "none cast")


class Phases(unittest.TestCase):
    def test_steps(self):
        self.assertEqual(fg.icc.phase_steps(load(pull())), [
            ("normal", 100, 20000), ("spore", 20000, 32000), ("normal", 32000, 60000),
            ("spore", 60000, 72000), ("normal", 72000, 90000),
        ])


class Cheats(unittest.TestCase):
    def test_own_keys_only_and_the_rest_counted(self):
        self.assertEqual(printed(fg.show_cheats, load(pull())), (
            "CHEATS\n"
            "  icc.tauntfixate  2 use(s) from 0:31.500\n"
            "    by  Aegis 2\n"
            "    on  Festergut\n"
            "  1 use(s) under other encounters' keys: icecrown_citadel.py --cheats\n"))


class Banner(unittest.TestCase):
    def test_names_heroic_probes_it_misses(self):
        records = [rec for rec in pull() if rec.get("k") != fg.GOO]
        self.assertIn("fg.goo", printed(fg.show_banner, load(records)))

    def test_normal_mode_does_not_miss_the_heroic_probe(self):
        records = [rec for rec in pull(diff=1) if rec.get("k") != fg.GOO]
        self.assertNotIn("fg.goo", printed(fg.show_banner, load(records)))

    def test_the_north_half_probes_are_missed_only_on_25_man(self):
        self.assertIn("fg.sporespot2", printed(fg.show_banner, load(pull())))
        self.assertNotIn("fg.sporespot2", printed(fg.show_banner, load(pull(diff=2))))

    def test_the_bubble_probe_is_missed_only_with_a_paladin_tank(self):
        records = [rec for rec in pull(tank_class=fg.CLASS_PALADIN) if rec.get("k") != fg.BLOATCLEAR]
        self.assertIn("fg.bloatclear", printed(fg.show_banner, load(records)))
        records = [rec for rec in pull() if rec.get("k") != fg.BLOATCLEAR]
        self.assertNotIn("fg.bloatclear", printed(fg.show_banner, load(records)))

    def test_another_icc_boss_is_refused(self):
        self.assertIn("  not a Festergut pull, every section below reads empty",
                      printed(fg.show_banner, load(pull(boss="rotface"))))


def blight_pull(killed: bool = False) -> list[dict]:
    """A Pungent Blight cast at 128 s and landed at 131 s, on Mend at 44% left or dead, on Shiv at 70% left."""
    def struck(when: int, guid: int, spell: int, size: int, health: float, over: int = 0) -> dict:
        return {"t": when, "e": "dmg", "s": FESTERGUT, "d": guid, "sp": spell, "a": size, "ok": over, "hp": health}

    return [*pull()[:3],
            *({"t": 1, "e": "unit", "g": guid, "n": name, "mhp": 40000} for guid, name, _ in ROSTER),
            {"t": 0, "e": "spell", "sp": 71219, "n": "Pungent Blight"},
            struck(20000, BULWARK, 0, 20000, 100.0),
            {"t": 128000, "e": "cast", "s": FESTERGUT, "sp": 71219, "ct": 3000},
            struck(131000, MEND, 71219, 22400, 100.0, over=int(killed)), struck(131000, SHIV, 71219, 12000, 100.0),
            {"t": 250000, "e": "end", "out": "kill"}]


class HealsAhead(unittest.TestCase):
    def test_section(self):
        out = printed(fg.show_ahead, load(blight_pull()))
        self.assertIn("members Pungent Blight killed: 0 of 2 it hit, in 0 of 1 pulls; was ", out)
        self.assertIn("health it left a member: lowest tenth 44%, lowest 44%, under 25% 0 (n 2); was ", out)
        self.assertIn("a cast heal under way at 0% of his hits of 8k or more on a tank (n 1)", out)

    def test_a_member_it_killed(self):
        out = printed(fg.show_ahead, load(blight_pull(killed=True)))
        self.assertIn("members Pungent Blight killed: 1 of 2 it hit, in 1 of 1 pulls; was ", out)
        self.assertIn("lowest tenth 0%, lowest 0%, under 25% 1 (n 2); was ", out)

    def test_a_window(self):
        with tempfile.TemporaryDirectory() as folder:
            root = pathlib.Path(folder)
            names = [f"631_{index}_festergut_{index}.ndjson" for index in (1, 2)]
            for name, killed in zip(names, (False, True)):
                (root / name).write_text("".join(json.dumps(rec) + "\n" for rec in blight_pull(killed)), encoding="utf-8")
            report = root / "w1.md"
            report.write_text("".join(f"| {index} | x (A) | {name} |\n" for index, name in enumerate(names)),
                              encoding="utf-8")
            arguments = ["festergut.py", "--ahead", "--window", "--traces", folder, str(report)]
            with mock.patch("raidobs.healing.ProcessPoolExecutor", ThreadPoolExecutor), \
                    mock.patch.object(sys, "argv", arguments):
                out = printed(fg.main)
        self.assertIn("PUNGENT BLIGHT ON THE RAID (nobody heals ahead here) over 2 of 2 pulls\n", out)
        self.assertIn(f"  members Pungent Blight killed: 1 of 4 it hit, in 1 of 2 pulls; {fg.AHEAD_WAS['killed']}\n", out)
        self.assertIn("  A: 2 pulls, 0 with such a death, 2 kills\n", out)


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_raid(self):
        trace = Trace(FULL_V14)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            fg.show_banner(trace)
            for _, _, section in fg.SECTIONS:
                section(trace)
        self.assertIn("not an Icecrown Citadel trace", out.getvalue())
        self.assertEqual(out.getvalue().count("not a Festergut pull"), len(fg.SECTIONS))


if __name__ == "__main__":
    unittest.main()

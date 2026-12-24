from __future__ import annotations

import math
from dataclasses import dataclass

from .subtitles import HP_COLUMN, hp_series, shown_bosses
from .trace import Trace

VIDEO_WIDTH, VIDEO_HEIGHT = 2560, 1440
FOCAL_PX = 1408.0
BODY_LIFT_YD = 1.0
EDGE_PX = 16
STILL_PX = 1.0
MARK_PX = 28
HIDDEN = ("-99", "-99")
DRAW_ORDER = ("ranged", "melee", "heal", "tank")

CLASS_COLOURS = {
    1: "C79C6E", 2: "F58CBA", 3: "ABD473", 4: "FFF569", 5: "FFFFFF",
    6: "C41F3B", 7: "2459FF", 8: "69CCF0", 9: "9482C9", 11: "FF7D0A",
}
UNKNOWN_COLOUR = "FFFFFF"

# keep each tuple in talent tab order, the trace's spec is the tab's index
SPEC_ICONS = {
    1: ("Ability_Warrior_SavageBlow", "Ability_Warrior_InnerRage", "INV_Shield_06"),
    2: ("Spell_Holy_HolyBolt", "Spell_Holy_DevotionAura", "Spell_Holy_AuraOfLight"),
    3: ("Ability_Hunter_BeastTaming", "Ability_Marksmanship", "Ability_Hunter_SwiftStrike"),
    4: ("Ability_Rogue_Eviscerate", "Ability_BackStab", "Ability_Stealth"),
    5: ("Spell_Holy_WordFortitude", "Spell_Holy_GuardianSpirit", "Spell_Shadow_ShadowWordPain"),
    6: ("Spell_Deathknight_BloodPresence", "Spell_Deathknight_FrostPresence", "Spell_Deathknight_UnholyPresence"),
    7: ("Spell_Nature_Lightning", "Spell_Nature_LightningShield", "Spell_Nature_MagicImmunity"),
    8: ("Spell_Holy_MagicalSentry", "Spell_Fire_FireBolt02", "Spell_Frost_FrostBolt02"),
    9: ("Spell_Shadow_DeathCoil", "Spell_Shadow_Metamorphosis", "Spell_Shadow_RainOfFire"),
    11: ("Spell_Nature_StarFall", "Ability_Racial_BearForm", "Spell_Nature_HealingTouch"),
}
DRUID, FERAL = 11, 1
CAT_ICON = "Ability_Druid_CatForm"

Spot = tuple[int, int]
Place = tuple[str, str]


@dataclass(frozen=True)
class Camera:
    x: float
    y: float
    z: float
    o: float
    distance: float
    pitch: float
    yaw: float = 0.0

    def project(self, x: float, y: float, z: float) -> Spot | None:
        facing = self.o + self.yaw
        fx, fy = math.cos(facing), math.sin(facing)
        cos_p, sin_p = math.cos(self.pitch), math.sin(self.pitch)
        view = (cos_p * fx, cos_p * fy, -sin_p)
        up = (sin_p * fx, sin_p * fy, cos_p)
        right = (fy, -fx, 0.0)
        d = (x - self.x + self.distance * view[0], y - self.y + self.distance * view[1],
             z - self.z + self.distance * view[2])
        depth = sum(a * b for a, b in zip(d, view))
        if depth <= 1.0:
            return None
        sx = VIDEO_WIDTH / 2 + FOCAL_PX * sum(a * b for a, b in zip(d, right)) / depth
        sy = VIDEO_HEIGHT / 2 - FOCAL_PX * sum(a * b for a, b in zip(d, up)) / depth
        if not (EDGE_PX <= sx <= VIDEO_WIDTH - EDGE_PX and EDGE_PX <= sy <= VIDEO_HEIGHT - EDGE_PX):
            return None
        return round(sx), round(sy)


@dataclass(frozen=True)
class Sample:
    t: int
    spots: dict[int, Spot]
    dead: frozenset[int]


@dataclass(frozen=True)
class Mark:
    guid: int
    dead: bool
    icon: str | None
    colour: str

    @property
    def filter_name(self) -> str:
        return f"overlay@{'dead' if self.dead else 'bot'}{self.guid}"


def spec_icon(trace: Trace, guid: int) -> str | None:
    icons = SPEC_ICONS.get(trace.classes.get(guid))
    spec = trace.specs.get(guid)
    if icons is None or spec is None or not 0 <= spec < len(icons):
        return None
    if trace.classes[guid] == DRUID and spec == FERAL and trace.role(guid) != "tank":
        return CAT_ICON
    return icons[spec]


def bots(trace: Trace) -> list[int]:
    return sorted(guid for guid in trace.roles if guid not in trace.humans)


def main_bosses(trace: Trace) -> list[int]:
    return shown_bosses(trace, hp_series(trace, set(trace.bosses)))


def samples(trace: Trace, camera: Camera, guids: set[int], t_from: int, t_to: int) -> list[Sample]:
    out = []
    for snap in trace.of("snap"):
        if not t_from <= snap["t"] <= t_to:
            continue
        spots, dead = {}, set()
        for row in snap.get("u", []):
            if row[0] not in guids or len(row) <= HP_COLUMN:
                continue
            spot = camera.project(row[1], row[2], row[3] + BODY_LIFT_YD)
            if spot is None:
                continue
            spots[row[0]] = spot
            if row[HP_COLUMN] == 0:
                dead.add(row[0])
        out.append(Sample(snap["t"], spots, frozenset(dead)))
    return out


def marks(trace: Trace, found: list[Sample]) -> list[Mark]:
    def rank(guid: int) -> int:
        role = trace.role(guid)
        return DRAW_ORDER.index(role) if role in DRAW_ORDER else -1

    seen = {(guid, guid in sample.dead) for sample in found for guid in sample.spots}
    return [Mark(guid, dead, spec_icon(trace, guid), CLASS_COLOURS.get(trace.classes.get(guid), UNKNOWN_COLOUR))
            for guid, dead in sorted(seen, key=lambda each: (not each[1], rank(each[0]), each[0]))]


def seconds(ms: int) -> str:
    return f"{ms / 1000:.3f}"


def glide(here: int, there: int, start: int, end: int) -> str:
    corner = here - MARK_PX // 2
    if here == there:
        return str(corner)
    return f"{corner}+(t-{seconds(start)})*{(there - here) * 1000 / (end - start):.2f}"


def place(here: Spot, there: Spot, start: int, end: int) -> Place:
    if end <= start or math.dist(here, there) < STILL_PX:
        there = here
    return glide(here[0], there[0], start, end), glide(here[1], there[1], start, end)


def schedule(found: list[Sample], drawn: list[Mark], clip_from: int, clip_to: int) -> str:
    shown: dict[Mark, Place] = {mark: HIDDEN for mark in drawn}
    out = []
    for index, sample in enumerate(found):
        later = found[index + 1] if index + 1 < len(found) else None
        start = max(0, sample.t - clip_from)
        end = (later.t if later else clip_to) - clip_from
        if end <= start:
            continue
        commands = []
        for mark in drawn:
            now = HIDDEN
            if mark.guid in sample.spots and (mark.guid in sample.dead) == mark.dead:
                here = sample.spots[mark.guid]
                now = place(here, later.spots.get(mark.guid, here) if later else here, start, end)
            commands += [f"[enter] {mark.filter_name} {axis} {value}"
                         for axis, value, old in zip("xy", now, shown[mark]) if value != old]
            shown[mark] = now
        if commands:
            out.append(f"{seconds(start)}-{seconds(end)} {', '.join(commands)};\n")
    return "".join(out)

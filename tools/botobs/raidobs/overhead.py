from __future__ import annotations

import collections
import dataclasses
import math
from dataclasses import dataclass

from .subtitles import HP_COLUMN, Cue, hp_series, shown_bosses
from .trace import Trace

VIDEO_WIDTH, VIDEO_HEIGHT = 2560, 1440
FOCAL_PX = 1408.0
BODY_LIFT_YD = 1.0
EDGE_PX = 16
STILL_PX = 1.0
TOGETHER_PX = 24.0
LABEL_GAP_PX = 14
WORDS_PER_LINE = 4
NARROW_PX, LOWER_PX, UPPER_PX, WIDE_PX = 7.0, 13.0, 16.0, 20.0
NARROW, WIDE = frozenset("fijlrtI. "), frozenset("mwMW")
LINE_PX = 24
LABEL_MARGIN_PX = 8
DOT = "\u25cf"
ROLE_ORDER = ("tank", "heal", "melee", "ranged")

CLASS_COLOURS = {
    1: "C79C6E", 2: "F58CBA", 3: "ABD473", 4: "FFF569", 5: "FFFFFF",
    6: "C41F3B", 7: "2459FF", 8: "69CCF0", 9: "9482C9", 11: "FF7D0A",
}
DEAD_COLOUR = "808080"

# keep each tuple in talent tab order, the trace's spec is the tab's index
SPECS = {
    1: ("Arms", "Fury", "Prot"),
    2: ("Holy", "Prot", "Ret"),
    3: ("BM", "MM", "Surv"),
    4: ("Assa", "Combat", "Sub"),
    5: ("Disc", "Holy", "Shadow"),
    6: ("Blood", "Frost", "Unholy"),
    7: ("Ele", "Enh", "Resto"),
    8: ("Arcane", "Fire", "Frost"),
    9: ("Affli", "Demo", "Destro"),
    11: ("Balance", "Feral", "Resto"),
}
DRUID, FERAL = 11, 1

Spot = tuple[int, int]


@dataclass(frozen=True)
class Camera:
    x: float
    y: float
    z: float
    o: float
    distance: float
    pitch: float

    def project(self, x: float, y: float, z: float) -> Spot | None:
        fx, fy = math.cos(self.o), math.sin(self.o)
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


def spec_label(trace: Trace, guid: int) -> str:
    names = SPECS.get(trace.classes.get(guid))
    spec = trace.specs.get(guid)
    if names is None or spec is None or not 0 <= spec < len(names):
        return trace.role(guid)
    if trace.classes[guid] == DRUID and spec == FERAL:
        return "Bear" if trace.role(guid) == "tank" else "Cat"
    return names[spec]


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
        if spots:
            out.append(Sample(snap["t"], spots, frozenset(dead)))
    return out


def ass_colour(rgb: str) -> str:
    return f"&H{rgb[4:6]}{rgb[2:4]}{rgb[0:2]}&"


def groups(spots: dict[int, Spot]) -> list[list[int]]:
    out: list[list[int]] = []
    for guid in sorted(spots):
        near = [group for group in out if any(math.dist(spots[guid], spots[other]) <= TOGETHER_PX
                                               for other in group)]
        merged = [guid] + [member for group in near for member in group]
        out = [group for group in out if group not in near] + [merged]
    return out


def centre(spots: list[Spot]) -> Spot:
    return round(sum(x for x, _ in spots) / len(spots)), round(sum(y for _, y in spots) / len(spots))


def words(trace: Trace, members: list[int], dead: frozenset[int]) -> list[tuple[str, str]]:
    counts: collections.Counter = collections.Counter()
    for guid in members:
        role = trace.role(guid)
        rank = ROLE_ORDER.index(role) if role in ROLE_ORDER else len(ROLE_ORDER)
        colour = DEAD_COLOUR if guid in dead else CLASS_COLOURS.get(trace.classes.get(guid), "FFFFFF")
        counts[(guid in dead, rank, spec_label(trace, guid), colour)] += 1
    return [(f"{count} {label}" if count > 1 else label, colour)
            for (_, _, label, colour), count in sorted(counts.items())]


def lines(entries: list[tuple[str, str]]) -> list[list[tuple[str, str]]]:
    return [entries[i:i + WORDS_PER_LINE] for i in range(0, len(entries), WORDS_PER_LINE)]


def word_list(trace: Trace, members: list[int], dead: frozenset[int]) -> str:
    return "\\N".join("  ".join(f"{{\\1c{ass_colour(colour)}}}{text}" for text, colour in line)
                      for line in lines(words(trace, members, dead)))


def text_px(text: str) -> float:
    return sum(NARROW_PX if c in NARROW else WIDE_PX if c in WIDE else UPPER_PX if c.isupper() else LOWER_PX
               for c in text)


def label_px(entries: list[tuple[str, str]]) -> tuple[float, float]:
    rows = lines(entries)
    return max(text_px("  ".join(text for text, _ in row)) for row in rows), len(rows) * LINE_PX


def label_spot(here: Spot, width: float, left: bool | None = None) -> tuple[Spot, bool]:
    left = here[0] > VIDEO_WIDTH / 2 if left is None else left
    if left:
        x = max(here[0] - LABEL_GAP_PX, EDGE_PX + width)
    else:
        x = min(here[0] + LABEL_GAP_PX, VIDEO_WIDTH - EDGE_PX - width)
    return (round(x), here[1]), left


def box(anchor: Spot, left: bool, entries: list[tuple[str, str]]) -> tuple[float, float, float, float]:
    width, height = label_px(entries)
    x0 = anchor[0] - width if left else anchor[0]
    return x0, anchor[1] - height / 2, x0 + width, anchor[1] + height / 2


def overlap(a: tuple[float, ...], b: tuple[float, ...]) -> bool:
    return (a[0] < b[2] + LABEL_MARGIN_PX and b[0] < a[2] + LABEL_MARGIN_PX
            and a[1] < b[3] and b[1] < a[3])


def layout(trace: Trace, spots: dict[int, Spot], dead: frozenset[int]) -> list[list[int]]:
    found = groups(spots)
    while True:
        entries = [words(trace, group, dead) for group in found]
        boxes = [box(*label_spot(centre([spots[guid] for guid in group]), label_px(each)[0]), each)
                 for group, each in zip(found, entries)]
        clash = next(((i, j) for i in range(len(found)) for j in range(i + 1, len(found))
                      if overlap(boxes[i], boxes[j])), None)
        if clash is None:
            return found
        i, j = clash
        found = [group for k, group in enumerate(found) if k not in clash] + [found[i] + found[j]]


def where(here: Spot, there: Spot) -> str:
    if math.dist(here, there) < STILL_PX:
        return f"\\pos({here[0]},{here[1]})"
    return f"\\move({here[0]},{here[1]},{there[0]},{there[1]})"


def add(out: list[Cue], cue: Cue) -> None:
    last = out[-1] if out else None
    if last and "\\move(" not in cue.text and last.text == cue.text and last.end == cue.start:
        out[-1] = dataclasses.replace(last, end=cue.end)
    else:
        out.append(cue)


def dot_cues(trace: Trace, guid: int, found: list[Sample], clip_from: int, clip_to: int) -> list[Cue]:
    colour = CLASS_COLOURS.get(trace.classes.get(guid), "FFFFFF")
    out: list[Cue] = []
    for index, sample in enumerate(found):
        if guid not in sample.spots:
            continue
        later = found[index + 1] if index + 1 < len(found) else None
        here = sample.spots[guid]
        there = later.spots.get(guid, here) if later else here
        tint = ass_colour(DEAD_COLOUR if guid in sample.dead else colour)
        add(out, Cue(sample.t - clip_from, (later.t if later else clip_to) - clip_from, "Marks",
                     f"{{\\an5{where(here, there)}\\1c{tint}}}{DOT}", 1))
    return out


def label_cues(trace: Trace, found: list[Sample], clip_from: int, clip_to: int) -> list[Cue]:
    out: list[Cue] = []
    for index, sample in enumerate(found):
        later = found[index + 1] if index + 1 < len(found) else None
        end = (later.t if later else clip_to) - clip_from
        for group in sorted(layout(trace, sample.spots, sample.dead)):
            width = label_px(words(trace, group, sample.dead))[0]
            here, left = label_spot(centre([sample.spots[guid] for guid in group]), width)
            ahead = [later.spots[guid] for guid in group if later and guid in later.spots]
            moved = centre(ahead) if len(ahead) == len(group) else centre([sample.spots[guid] for guid in group])
            there = label_spot(moved, width, left)[0]
            anchor = "\\an6" if left else "\\an4"
            out.append(Cue(sample.t - clip_from, end, "Marks",
                           f"{{{anchor}{where(here, there)}}}{word_list(trace, group, sample.dead)}", 2))
    merged: list[Cue] = []
    for cue in sorted(out, key=lambda c: (c.text, c.start)):
        add(merged, cue)
    return sorted(merged, key=lambda c: c.start)


def cues(trace: Trace, camera: Camera, clip_from: int, clip_to: int) -> list[Cue]:
    members = bots(trace)
    found = samples(trace, camera, set(members), clip_from, clip_to)
    out: list[Cue] = []
    for guid in members:
        out += dot_cues(trace, guid, found, clip_from, clip_to)
    return out + label_cues(trace, found, clip_from, clip_to)

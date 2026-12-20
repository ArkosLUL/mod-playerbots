from __future__ import annotations

import collections
import dataclasses
import math
from dataclasses import dataclass

from .subtitles import HP_COLUMN, Cue, hp_series, shown_bosses
from .trace import Trace

VIDEO_WIDTH, VIDEO_HEIGHT = 2560, 1440
PANEL = 560
PANEL_LEFT = VIDEO_WIDTH - 40 - PANEL
PANEL_TOP = (VIDEO_HEIGHT - PANEL) // 2
INSET = 30
MIN_HALF_YD = 20.0
EDGE_YD = 5.0
EDGE_SHARE = 0.02
STILL_PX = 1.0
TOGETHER_PX = 24.0
LABEL_GAP_PX = 14
WORDS_PER_LINE = 4
NARROW_PX, LOWER_PX, UPPER_PX, WIDE_PX = 7.0, 13.0, 16.0, 20.0
NARROW, WIDE = frozenset("fijlrtI. "), frozenset("mwMW")
LINE_PX = 24
LABEL_MARGIN_PX = 8
NORTH_INSET = 14
DOT = "\u25cf"
BOSS_MARK = "{\\fs32}\u25a0"
ROLE_ORDER = ("tank", "heal", "melee", "ranged")

CLASS_COLOURS = {
    1: "C79C6E", 2: "F58CBA", 3: "ABD473", 4: "FFF569", 5: "FFFFFF",
    6: "C41F3B", 7: "2459FF", 8: "69CCF0", 9: "9482C9", 11: "FF7D0A",
}
BOSS_COLOUR = "FF3030"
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
class Frame:
    up: float
    along: float
    right: float
    scale: float

    def turn(self, x: float, y: float) -> tuple[float, float]:
        cos, sin = math.cos(self.up), math.sin(self.up)
        return x * cos + y * sin, x * sin - y * cos

    def place(self, x: float, y: float) -> Spot:
        along, right = self.turn(x, y)
        centre = PANEL / 2
        px = centre + (right - self.right) * self.scale
        py = centre - (along - self.along) * self.scale
        low, high = INSET / 2, PANEL - INSET / 2
        return round(PANEL_LEFT + min(high, max(low, px))), round(PANEL_TOP + min(high, max(low, py)))


@dataclass(frozen=True)
class Sample:
    t: int
    rows: dict[int, tuple[float, float, float]]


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


def samples(trace: Trace, guids: set[int], t_from: int, t_to: int) -> list[Sample]:
    out = []
    for snap in trace.of("snap"):
        if not t_from <= snap["t"] <= t_to:
            continue
        rows = {row[0]: (row[1], row[2], row[HP_COLUMN]) for row in snap.get("u", [])
                if row[0] in guids and len(row) > HP_COLUMN}
        if rows:
            out.append(Sample(snap["t"], rows))
    return out


def share(values: list[float], fraction: float) -> float:
    ordered = sorted(values)
    return ordered[min(len(ordered) - 1, int(fraction * len(ordered)))]


def fit(points: list[tuple[float, float]], up: float) -> Frame | None:
    if not points:
        return None
    probe = Frame(up, 0.0, 0.0, 1.0)
    turned = [probe.turn(x, y) for x, y in points]
    alongs, rights = [a for a, _ in turned], [r for _, r in turned]
    low_a, high_a = share(alongs, EDGE_SHARE), share(alongs, 1 - EDGE_SHARE)
    low_r, high_r = share(rights, EDGE_SHARE), share(rights, 1 - EDGE_SHARE)
    half = max(MIN_HALF_YD, (high_a - low_a) / 2 + EDGE_YD, (high_r - low_r) / 2 + EDGE_YD)
    return Frame(up, (low_a + high_a) / 2, (low_r + high_r) / 2, (PANEL / 2 - INSET) / half)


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


def words(trace: Trace, members: list[int], dead: set[int], bosses: frozenset[int] = frozenset()) \
        -> list[tuple[str, str]]:
    counts: collections.Counter = collections.Counter()
    for guid in members:
        if guid in bosses:
            rank, label, colour = -1, trace.name(guid), BOSS_COLOUR
        else:
            role = trace.role(guid)
            rank = ROLE_ORDER.index(role) if role in ROLE_ORDER else len(ROLE_ORDER)
            label, colour = spec_label(trace, guid), CLASS_COLOURS.get(trace.classes.get(guid), "FFFFFF")
        counts[(guid in dead, rank, label, DEAD_COLOUR if guid in dead else colour)] += 1
    return [(f"{count} {label}" if count > 1 else label, colour)
            for (_, _, label, colour), count in sorted(counts.items())]


def lines(entries: list[tuple[str, str]]) -> list[list[tuple[str, str]]]:
    return [entries[i:i + WORDS_PER_LINE] for i in range(0, len(entries), WORDS_PER_LINE)]


def word_list(trace: Trace, members: list[int], dead: set[int], bosses: frozenset[int] = frozenset()) -> str:
    return "\\N".join("  ".join(f"{{\\1c{ass_colour(colour)}}}{text}" for text, colour in line)
                      for line in lines(words(trace, members, dead, bosses)))


def text_px(text: str) -> float:
    return sum(NARROW_PX if c in NARROW else WIDE_PX if c in WIDE else UPPER_PX if c.isupper() else LOWER_PX
               for c in text)


def label_px(entries: list[tuple[str, str]]) -> tuple[float, float]:
    rows = lines(entries)
    return max(text_px("  ".join(text for text, _ in row)) for row in rows), len(rows) * LINE_PX


def box(anchor: Spot, left: bool, entries: list[tuple[str, str]]) -> tuple[float, float, float, float]:
    width, height = label_px(entries)
    x0 = anchor[0] - width if left else anchor[0]
    return x0, anchor[1] - height / 2, x0 + width, anchor[1] + height / 2


def overlap(a: tuple[float, ...], b: tuple[float, ...]) -> bool:
    return (a[0] < b[2] + LABEL_MARGIN_PX and b[0] < a[2] + LABEL_MARGIN_PX
            and a[1] < b[3] and b[1] < a[3])


def anchor_of(spots: dict[int, Spot], group: list[int], width: float) -> tuple[Spot, bool]:
    return label_spot(centre([spots[guid] for guid in group]), width)


def label_spot(here: Spot, width: float, left: bool | None = None) -> tuple[Spot, bool]:
    left = here[0] > PANEL_LEFT + PANEL / 2 if left is None else left
    if left:
        x = max(here[0] - LABEL_GAP_PX, PANEL_LEFT + INSET / 2 + width)
    else:
        x = min(here[0] + LABEL_GAP_PX, PANEL_LEFT + PANEL - INSET / 2 - width)
    return (round(x), here[1]), left


def layout(trace: Trace, spots: dict[int, Spot], dead: set[int], bosses: frozenset[int]) -> list[list[int]]:
    found = groups(spots)
    while True:
        entries = [words(trace, group, dead, bosses) for group in found]
        boxes = [box(*anchor_of(spots, group, label_px(each)[0]), each) for group, each in zip(found, entries)]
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


def marker_cues(guid: int, found: list[Sample], frame: Frame, colour: str, clip_from: int,
                clip_to: int, mark: str = DOT) -> list[Cue]:
    track = [(sample.t, sample.rows[guid]) for sample in found if guid in sample.rows]
    out: list[Cue] = []
    for index, (t, (x, y, hp)) in enumerate(track):
        later = track[index + 1] if index + 1 < len(track) else None
        here = frame.place(x, y)
        there = frame.place(*later[1][:2]) if later else here
        tint = ass_colour(DEAD_COLOUR if hp == 0 else colour)
        add(out, Cue(t - clip_from, (later[0] if later else clip_to) - clip_from, "Map",
                     f"{{\\an5{where(here, there)}\\1c{tint}}}{mark}", 1))
    return out


def label_cues(trace: Trace, members: list[int], found: list[Sample], frame: Frame, clip_from: int,
               clip_to: int, bosses: frozenset[int] = frozenset()) -> list[Cue]:
    out: list[Cue] = []
    for index, sample in enumerate(found):
        later = found[index + 1] if index + 1 < len(found) else None
        end = (later.t if later else clip_to) - clip_from
        spots = {guid: frame.place(*sample.rows[guid][:2]) for guid in members if guid in sample.rows}
        dead = {guid for guid in spots if sample.rows[guid][2] == 0}
        for group in sorted(layout(trace, spots, dead, bosses)):
            width = label_px(words(trace, group, dead, bosses))[0]
            here, left = anchor_of(spots, group, width)
            ahead = [frame.place(*later.rows[guid][:2]) for guid in group if later and guid in later.rows]
            moved = centre(ahead) if len(ahead) == len(group) else centre([spots[guid] for guid in group])
            there = label_spot(moved, width, left)[0]
            anchor = "\\an6" if left else "\\an4"
            text = f"{{{anchor}{where(here, there)}}}{word_list(trace, group, dead, bosses)}"
            out.append(Cue(sample.t - clip_from, end, "Map", text, 2))
    merged: list[Cue] = []
    for cue in sorted(out, key=lambda c: (c.text, c.start)):
        add(merged, cue)
    return sorted(merged, key=lambda c: c.start)


def north_cue(frame: Frame, length_ms: int) -> Cue:
    along, right = frame.turn(1.0, 0.0)
    reach = PANEL / 2 - NORTH_INSET
    x = PANEL_LEFT + PANEL / 2 + right * reach
    y = PANEL_TOP + PANEL / 2 - along * reach
    return Cue(0, length_ms, "Map", f"{{\\an5\\pos({round(x)},{round(y)})\\1c&HC0C0C0&}}N", 1)


def cues(trace: Trace, clip_from: int, clip_to: int, up: float = 0.0) -> list[Cue]:
    members = bots(trace)
    bosses = main_bosses(trace)
    found = samples(trace, set(members) | set(bosses), clip_from, clip_to)
    every = [(sample.t, row) for sample in found for guid, row in sample.rows.items() if guid in members]
    frame = fit([row[:2] for t, row in every if t >= 0] or [row[:2] for _, row in every], up)
    if frame is None:
        return []

    length = clip_to - clip_from
    out = [Cue(0, length, "Map", f"{{\\an7\\pos({PANEL_LEFT},{PANEL_TOP})\\1c&H000000&\\1a&H80&\\bord0\\p1}}"
                                 f"m 0 0 l {PANEL} 0 {PANEL} {PANEL} 0 {PANEL}{{\\p0}}", 0),
           north_cue(frame, length)]
    for guid in bosses:
        out += marker_cues(guid, found, frame, BOSS_COLOUR, clip_from, clip_to, BOSS_MARK)
    for guid in members:
        colour = CLASS_COLOURS.get(trace.classes.get(guid), "FFFFFF")
        out += marker_cues(guid, found, frame, colour, clip_from, clip_to)
    return out + label_cues(trace, members + bosses, found, frame, clip_from, clip_to, frozenset(bosses))

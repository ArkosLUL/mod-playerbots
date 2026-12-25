"""The ground each enemy ability hits, and the Areas it makes in one trace, for raidobs.walks.

tools/botobs/learn_grounds.py learns the grounds from pulls and writes grounds.json. A Ground says where its middle is
(`centre`) and when it hits (`when`):

    source     the caster, or the unit that carries the area
    aimed      where the player it was cast at stood as the cast began
    carried    the player it was cast at, wherever it goes

    cue        from `delay` to `delay` + `span` ms after each cast of the spell `cue`, itself or the one that brings
               it, whether or not anyone was hit; cue 0 is the first sight of a unit of the entry `by`
    unit       for as long as a unit of the entry `by` is there, from `delay` ms after its first sight
    hits       only known from its hits: a time nobody was hit leaves no trace

A ground that grows gains `grows` yards a second from the first sight of its unit, up to `most` yards. `sure` is the
share of the bots inside it that it hit.
"""
from __future__ import annotations

import bisect
import functools
import json
import math
import pathlib
from collections import defaultdict
from dataclasses import asdict, dataclass, replace

from .areas import Area, cone
from .damage import VEHICLE_TAG
from .fightmodel import player_spells
from .geometry import dist2, frames
from .trace import Trace, is_player, roster_guids

KNOWN = pathlib.Path(__file__).with_name("grounds.json")

GROUP_MS = 250
HELD_MS = 300
SAMPLE_GAP_MS = 2000
SLACK_MS = 700
PULSE_GAP_MS = 2600
APPEARS = 0

SOURCE, AIMED, CARRIED = "source", "aimed", "carried"
CUE, UNIT, HITS = "cue", "unit", "hits"


@dataclass(frozen=True)
class Ground:
    spell: int
    name: str
    boss: str
    by: int
    unit: str
    centre: str
    when: str
    yards: float
    degrees: float
    cue: int
    delay: int
    span: int
    sure: float
    hits: int
    pulls: int
    grows: float = 0.0
    most: float = 0.0

    def reach(self, age_ms: float) -> float:
        return min(self.most, self.yards + self.grows * max(0.0, age_ms) / 1000) if self.grows else self.yards


class Spots:
    """Where every sampled unit stood on its own feet, between two samples in proportion to the time."""

    def __init__(self, trace: Trace):
        self.times: dict[int, list[int]] = defaultdict(list)
        self.rows: dict[int, list[tuple]] = defaultdict(list)
        for snap in frames(trace):
            units = snap.get("u", [])
            riders = {trace.owners.get(row[0]) for row in units if row[0] >> 32 == VEHICLE_TAG}
            for row in units:
                if len(row) > 5 and row[0] not in riders:
                    self.times[row[0]].append(snap["t"])
                    self.rows[row[0]].append((row[1], row[2], row[4], row[5]))

    def at(self, guid: int, when: int) -> tuple | None:
        """(x, y, facing, health), or None when no sample is near."""
        times, rows = self.times.get(guid), self.rows.get(guid)
        if not times:
            return None
        index = bisect.bisect_right(times, when)
        if index == 0:
            return rows[0] if times[0] - when <= SLACK_MS else None
        old = rows[index - 1]
        if index == len(times) or times[index] - times[index - 1] > SAMPLE_GAP_MS:
            return old if when - times[index - 1] <= SLACK_MS else None
        new, part = rows[index], (when - times[index - 1]) / (times[index] - times[index - 1])
        return old[0] + part * (new[0] - old[0]), old[1] + part * (new[1] - old[1]), old[2], old[3]


def off_facing(centre: tuple, point: tuple) -> float:
    """Degrees between where `centre` (x, y, facing) looks and `point`."""
    turn = math.atan2(point[1] - centre[1], point[0] - centre[0]) - centre[2]
    return math.degrees(abs((turn + math.pi) % (2 * math.pi) - math.pi))


def enemy_casts(trace: Trace, own: set[int]) -> dict[int, list[dict]]:
    out = defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("s") and not is_player(rec["s"]) and rec["sp"] not in own:
            out[rec["s"]].append(rec)
    return out


def events_of(trace: Trace, roster: set[int], own: set[int]) -> list[tuple[int, int, int, set[int]]]:
    """(time, source, spell, victims) of each landing. A tick of an aura its victim already held is no landing."""
    rows = []
    for rec in trace.of("dmg", "aura"):
        spell, victim, source = rec.get("sp"), rec.get("d"), rec.get("s")
        if rec["t"] < 0 or not spell or spell in own or victim not in roster or not source or source in roster:
            continue
        if rec["e"] == "dmg":
            rows.append((rec["t"], 1, source, spell, victim))
        elif not rec.get("p", 1):
            rows.append((rec["t"], 2 if rec.get("r") else 0, source, spell, victim))
    held: dict[tuple, int] = {}
    latest: dict[tuple, tuple] = {}
    out = []
    for when, kind, source, spell, victim in sorted(rows):
        if kind == 2:
            held.pop((victim, spell), None)
            continue
        if kind == 1 and when - held.get((victim, spell), when) > HELD_MS:
            continue
        if kind == 0:
            held[victim, spell] = when
        event = latest.get((source, spell))
        if event is None or when - event[0] > GROUP_MS:
            event = latest[source, spell] = (when, source, spell, set())
            out.append(event)
        event[3].add(victim)
    return out


def read(path: pathlib.Path = KNOWN) -> dict[int, Ground]:
    if not path.is_file():
        return {}
    return {row["spell"]: Ground(**row) for row in json.loads(path.read_text(encoding="utf-8"))["grounds"]}


def write(grounds: dict[int, Ground], path: pathlib.Path = KNOWN) -> None:
    ranked = sorted(grounds.values(), key=lambda ground: (ground.boss, ground.spell))
    rows = ",\n".join("  " + json.dumps(asdict(ground), ensure_ascii=False) for ground in ranked)
    path.write_text('{"grounds": [\n' + rows + "\n]}\n", encoding="utf-8", newline="\n")


@functools.lru_cache(maxsize=None)
def known() -> dict[int, Ground]:
    return read()


def with_siblings(trace: Trace, grounds: dict[int, Ground]) -> dict[int, Ground]:
    """The grounds, and for an ability of which this pull has only ids nobody learned, those of another raid size or
    difficulty: the same name from the same unit."""
    here = set(trace.entries.values())
    learned, met = defaultdict(list), set()
    for ground in grounds.values():
        if ground.by in here and (ground.when == HITS or ground.cue == ground.spell):
            learned[ground.name].append(ground)
            if ground.spell in trace.spells:
                met.add(ground.name)
    out = dict(grounds)
    for spell, name in trace.spells.items():
        if name in learned and name not in met:
            ground = max(learned[name], key=lambda ground: ground.hits)
            out[spell] = replace(ground, spell=spell, cue=spell if ground.when == CUE else ground.cue)
    return out


def areas_of(trace: Trace, grounds: dict[int, Ground] | None = None) -> list[Area]:
    """Every known ground of this pull. Pulses of one unit at most PULSE_GAP_MS apart are one Area that follows it."""
    grounds = with_siblings(trace, known() if grounds is None else grounds)
    roster = roster_guids(trace)
    own = player_spells(trace, roster)
    spots = Spots(trace)
    out = []

    def add(ground: Ground, start: int, stop: int, guid: int, fixed: tuple | None = None, bearer: int = 0) -> None:
        if ground.degrees < 360:
            middle = fixed or spots.at(guid, start)
            if middle:
                out.append(cone(ground.name, start, middle, middle[2], ground.yards, ground.degrees))
            return

        def covers(point: tuple, when: int) -> bool:
            middle = fixed or spots.at(guid, when)
            return middle is not None and dist2(point, middle) <= ground.reach(when - spots.times[guid][0])
        out.append(Area(ground.name, start, stop, covers, bearer, ground.yards))

    by_cue = defaultdict(list)
    for ground in grounds.values():
        if ground.when == CUE:
            by_cue[ground.cue].append(ground)
    pulses: dict[tuple, list[tuple[int, int]]] = defaultdict(list)
    for source, recs in enemy_casts(trace, own).items():
        for rec, ground in ((rec, ground) for rec in recs for ground in by_cue.get(rec["sp"], ())):
            lands = rec["t"] + (rec.get("ct") or 0) + ground.delay
            aim = rec["tgt"] if is_player(rec.get("tgt")) else None
            if ground.centre == SOURCE:
                pulses[source, ground.spell].append((lands, lands + ground.span))
            elif aim and ground.centre == AIMED and (spot := spots.at(aim, rec["t"])):
                add(ground, lands, lands + ground.span, aim, fixed=spot)
            elif aim and ground.centre == CARRIED:
                add(ground, lands, lands + ground.span, aim, bearer=aim)
    for when, source, spell, _ in events_of(trace, roster, own):
        ground = grounds.get(spell)
        if ground and ground.when == HITS and ground.centre == SOURCE:
            pulses[source, spell].append((when, when))
    for guid, entry in trace.entries.items():
        for ground in by_cue.get(APPEARS, ()):
            if ground.by == entry and spots.times.get(guid):
                lands = spots.times[guid][0] + ground.delay
                pulses[guid, ground.spell].append((lands, lands + ground.span))
    for (source, spell), times in pulses.items():
        ground = grounds[spell]
        times.sort()
        first = 0
        for index in range(1, len(times) + 1):
            if index == len(times) or times[index][0] - times[index - 1][1] > PULSE_GAP_MS or ground.degrees < 360:
                add(ground, times[first][0], times[index - 1][1], source)
                first = index
    lasting = defaultdict(list)
    for ground in grounds.values():
        if ground.when == UNIT:
            lasting[ground.by].append(ground)
    for guid, entry in trace.entries.items():
        times = spots.times.get(guid)
        for ground in lasting.get(entry, ()) if times else ():
            if times[0] + ground.delay <= times[-1]:
                add(ground, times[0] + ground.delay, times[-1], guid)
    return out

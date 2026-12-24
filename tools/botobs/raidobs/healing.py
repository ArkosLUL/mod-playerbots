"""Heals timed before a hit (`RaidPredictiveHealing.h`): which cast heals were under way when a hit landed, a boss's
`<slug>.ahead` and `<slug>.spike` notes, and the tanks who went from healthy to dead with the raid still up."""
from __future__ import annotations

import bisect
import collections
import statistics

from .geometry import frames
from .trace import Trace, combat_deaths, notes, roster_guids

BEACON_OF_LIGHT = 53563

BURST_MS = 4000
BURST_HIT = 8000
BURST_LANDED_MS = 60
BURST_HEALTH_BEFORE_MS = 3500
BURST_FROM_PCT = 60
BURST_RAID_ALIVE = 0.7


def heals_under_way(trace: Trace, key: str) -> list[tuple[int, int, int, int]]:
    """`(start, stop, healer, target)` per cast heal: until its cast time is up, the healer's next cast or its `key`
    note of the cast let go or broken."""
    members = roster_guids(trace)
    healers = {guid for guid in members if trace.role(guid) == "heal"}
    cut: dict[int, list[int]] = {}
    for rec in notes(trace, key):
        if str(rec.get("txt", "")).startswith(("let go", "broken")):
            cut.setdefault(rec.get("g"), []).append(rec["t"])
    casts = [rec for rec in trace.of("cast") if rec.get("s") in healers and not rec.get("tr")]
    for rec in casts:
        cut.setdefault(rec["s"], []).append(rec["t"])
    for stamps in cut.values():
        stamps.sort()
    out = []
    for rec in casts:
        if not rec.get("ct") or rec.get("tgt") not in members:
            continue
        stamps = cut[rec["s"]]
        index = bisect.bisect_right(stamps, rec["t"])
        stop = rec["t"] + rec["ct"]
        out.append((rec["t"], min(stop, stamps[index]) if index < len(stamps) else stop, rec["s"], rec["tgt"]))
    return out


def beacons(trace: Trace, until: int) -> dict[tuple[int, int], list[tuple[int, int]]]:
    """Per `(paladin, target)`: when its Beacon of Light held, one never seen fading to `until`."""
    out: dict[tuple[int, int], list[tuple[int, int]]] = {}
    began: dict[tuple[int, int], int] = {}
    for rec in trace.of("aura"):
        if rec.get("sp") != BEACON_OF_LIGHT:
            continue
        key = (rec.get("s"), rec.get("d"))
        if not rec.get("r"):
            began.setdefault(key, rec["t"])
        elif key in began:
            out.setdefault(key, []).append((began.pop(key), rec["t"]))
    for key, start in began.items():
        out.setdefault(key, []).append((start, until))
    return out


class UnderWay:
    """Whether a cast heal for a member was under way at a time, one a Beacon of Light on it passes on counted."""

    def __init__(self, trace: Trace, key: str, until: int):
        self.held = beacons(trace, until)
        self.heals = heals_under_way(trace, key)
        self.longest = max((stop - start for start, stop, _, _ in self.heals), default=0)
        self.starts = [start for start, _, _, _ in self.heals]

    def __call__(self, member: int, when: int) -> bool:
        low, high = bisect.bisect_left(self.starts, when - self.longest), bisect.bisect_right(self.starts, when)
        return any(stop > when and (target == member or any(
            begin <= when < end for begin, end in self.held.get((healer, member), [])))
            for _, stop, healer, target in self.heals[low:high])


def prediction_row(trace: Trace, ahead: str, spike: str, spans: list[tuple[int, int]] | None = None) -> dict:
    """One pull's heals ahead (`ends` by outcome, `healers`, the health `left` each hit would have left) and spike
    answers (`spikes` by spell, how `short` the tank was), of its `(start, stop)` `spans` alone when it gets them."""
    def told(key: str) -> list[dict]:
        return [rec for rec in notes(trace, key)
                if spans is None or any(start <= rec["t"] < stop for start, stop in spans)]

    ends: collections.Counter = collections.Counter()
    healers: collections.Counter = collections.Counter()
    left = []
    for rec in told(ahead):
        words = str(rec.get("txt", "")).split()
        what = "let go" if words[:2] == ["let", "go"] else words[0] if words else "?"
        ends[what] += 1
        if what == "cast":
            healers[rec.get("g")] += 1
            left.append(int(words[words.index("left") + 1]))
    answers = [str(rec.get("txt", "")).split() for rec in told(spike)]
    return {"ends": ends, "healers": healers, "left": left,
            "spikes": collections.Counter(trace.spells.get(int(words[2]), f"spell {words[2]}") for words in answers),
            "short": [int(words[words.index("short") + 1]) for words in answers]}


def ahead_line(rows: list[dict], minutes: float) -> str:
    ends = sum((row["ends"] for row in rows), collections.Counter())
    left = [pct for row in rows for pct in row["left"]]
    return (f"heals ahead: {ends['cast']} cast, {ends['cast'] / minutes:.1f} a minute; {ends['through']} through,"
            f" {ends['let go']} let go, {ends['broken']} broken; the hit would have left a median"
            f" {f'{statistics.median_high(left)}%' if left else '-'}")


def spike_line(rows: list[dict]) -> str:
    spikes = sum((row["spikes"] for row in rows), collections.Counter())
    short = [amount for row in rows for amount in row["short"]]
    named = ", ".join(f"{spell} {count}" for spell, count in sorted(spikes.items())) or "-"
    return f"spike answers: {named}" + (f"; the tank a median {statistics.median_high(short) / 1000:.0f}k short"
                                        if short else "")


def burst_deaths(trace: Trace) -> list[dict]:
    """Each tank who went from BURST_FROM_PCT or more to dead within BURST_MS, BURST_RAID_ALIVE of the raid still
    alive: `t`, `tank`, its `hits` of BURST_HIT or more over that span, their `damage` and the `first`'s time."""
    members = roster_guids(trace)
    tanks = {guid for guid in members if trace.role(guid) == "tank"}
    health = collections.defaultdict(list)
    for snap in frames(trace):
        for row in snap.get("u", []):
            if row[0] in tanks:
                health[row[0]].append((snap["t"], row[5]))
    taken = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("d") in tanks and rec.get("a", 0) >= BURST_HIT:
            taken[rec["d"]].append(rec)
    out = []
    dead = 0
    for death in combat_deaths(trace):
        tank, when = death["g"], death["t"]
        if tank not in members:
            continue
        alive = (len(members) - dead) / len(members)
        dead += 1
        if tank not in tanks or alive < BURST_RAID_ALIVE:
            continue
        hits = [rec for rec in taken[tank] if when - BURST_MS <= rec["t"] <= when + BURST_LANDED_MS]
        before = [pct for stamp, pct in health[tank] if stamp <= when - BURST_HEALTH_BEFORE_MS]
        if hits and before and before[-1] >= BURST_FROM_PCT:
            out.append({"t": when, "tank": tank, "hits": hits, "damage": sum(rec["a"] for rec in hits),
                        "first": hits[0]["t"]})
    return out

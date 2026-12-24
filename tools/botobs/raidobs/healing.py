"""Heals timed before a hit (`RaidPredictiveHealing.h`): which cast heals were under way when a hit landed, a boss's
`<slug>.ahead` and `<slug>.spike` notes, the tanks who went from healthy to dead with the raid still up, and
`Judge`, a boss reader's whole `--ahead` for one pull (`show_judged`) or a set of them (`judged_window`)."""
from __future__ import annotations

import argparse
import bisect
import collections
import dataclasses
import functools
import pathlib
import re
import statistics
from concurrent.futures import ProcessPoolExecutor
from typing import Callable

from .geometry import frames
from .paths import LOG_ROOT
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


@dataclasses.dataclass(frozen=True)
class Judge:
    """What a boss's heals ahead are judged on. `span` is the part of a pull they run in, `blow` a hit they are for,
    `burst` a death they could have stopped, `marks` the seconds into the span the healers' mana is read at. `was`
    holds the text behind each figure (`bursts`, `under`, `kills`, `mana`, `lost`), `own` a pull's figures only this
    boss has and `lines` their text over a set of pulls."""
    slug: str
    title: str
    pulls: str
    blows: str
    span: Callable[[Trace], tuple[int, int] | None]
    blow: Callable[[Trace, dict], bool]
    marks: tuple[int, ...]
    was: dict[str, str]
    burst: Callable[[Trace, dict], bool] = lambda trace, death: True
    own: Callable[[Trace, dict], dict] = lambda trace, row: {}
    lines: Callable[[list[dict]], list[str]] = lambda rows: []


def judged_row(trace: Trace, judge: Judge) -> dict | None:
    """One pull's figures, those of the raid read up to the span's first tank death; None without the span."""
    span = judge.span(trace)
    if span is None:
        return None
    start, stop = span
    tanks = {guid for guid in roster_guids(trace) if trace.role(guid) == "tank"}
    healers = {guid for guid in roster_guids(trace) if trace.role(guid) == "heal"}
    deaths = [death for death in combat_deaths(trace) if start <= death["t"] <= stop]
    held = next((death["t"] for death in deaths if death["g"] in tanks), stop)
    healed = UnderWay(trace, f"{judge.slug}.ahead", stop)
    blows = [healed(rec["d"], rec["t"]) for rec in trace.of("dmg")
             if rec.get("d") in tanks and rec.get("a", 0) >= BURST_HIT and start <= rec["t"] < held
             and judge.blow(trace, rec)]
    mana = {}
    for mark in judge.marks:
        when = start + mark * 1000
        snap = next((snap for snap in frames(trace) if snap["t"] >= when), None) if when < held else None
        power = [row[6] for row in snap.get("u", []) if row[0] in healers and len(row) > 6 and row[5] > 0] if snap else []
        mana[mark] = statistics.mean(power) if power else None
    ends = trace.of("end")
    row = {**prediction_row(trace, f"{judge.slug}.ahead", f"{judge.slug}.spike"), "start": start, "ms": stop - start,
           "held": held - start, "under": (sum(blows), len(blows)), "mana": mana,
           "bursts": [{**death, "under": healed(death["tank"], death["first"])} for death in burst_deaths(trace)
                      if start <= death["t"] <= stop and judge.burst(trace, death)],
           "lost": sum(death["t"] < held for death in deaths), "kill": bool(ends) and ends[-1].get("out") == "kill"}
    return {**row, **judge.own(trace, row)}


def _share(hits: int, total: int) -> str:
    return f"{100 * hits / total:.0f}%" if total else "-"


def show_judged(trace: Trace, judge: Judge) -> None:
    print("HEALS AHEAD")
    row = judged_row(trace, judge)
    if row is None:
        return
    print(f"  {ahead_line([row], max(row['ms'] / 60000, 1 / 60))}")
    if row["healers"]:
        print("  casts ahead by healer: " + ", ".join(f"{trace.name(guid)} {count}"
                                                      for guid, count in row["healers"].most_common()))
    print(f"  {spike_line([row])}")
    mana = "/".join("-" if value is None else f"{value:.0f}" for value in row["mana"].values())
    print(f"  to the first tank death, +{row['held'] / 1000:.0f} s: a cast heal under way at {_share(*row['under'])} of "
          f"{judge.blows} (n {row['under'][1]}), healer mana at +{'/'.join(map(str, judge.marks))} s {mana}%, "
          f"{row['lost']} raid death(s)")
    print(f"  tanks dead within 4 s from 60% or more, the raid up: {len(row['bursts'])}")
    for death in row["bursts"]:
        print(f"    +{(death['t'] - row['start']) / 1000:.1f} s {trace.name(death['tank'])}: {len(death['hits'])} hits "
              f"in {(death['t'] - death['first']) / 1000:.1f} s for {death['damage'] // 1000}k off "
              f"{len({rec.get('s') for rec in death['hits']})}; {'a' if death['under'] else 'no'} cast heal under way at "
              f"the first")
    for line in judge.lines([row]):
        print(f"  {line}")


def judged_lines(rows: list[dict], judge: Judge) -> list[str]:
    """`judged_row` over a set of pulls, each figure beside `judge.was`."""
    bursts = [death for row in rows for death in row["bursts"]]
    under = [sum(row["under"][index] for row in rows) for index in (0, 1)]
    held = max(sum(row["held"] for row in rows) / 60000, 1 / 60)
    lost = sum(row["lost"] for row in rows)
    mana = []
    for mark in judge.marks:
        values = [row["mana"][mark] for row in rows if row["mana"][mark] is not None]
        mana.append(f"+{mark} s " + (f"{statistics.mean(values):.0f}% (n {len(values)})" if values else "-"))
    spread = "" if not bursts else (
        f"; median {statistics.median_high(len(death['hits']) for death in bursts)} hits in "
        f"{statistics.median((death['t'] - death['first']) / 1000 for death in bursts):.1f} s for "
        f"{statistics.median(death['damage'] for death in bursts) / 1000:.0f}k, a cast heal under way at the first in "
        f"{sum(death['under'] for death in bursts)}")
    return [
        f"a tank dead within 4 s from 60% or more, the raid up: {sum(bool(row['bursts']) for row in rows)} of "
        f"{len(rows)} pulls, {len(bursts)} deaths{spread}; {judge.was['bursts']}",
        f"kills {sum(row['kill'] for row in rows)} of {len(rows)}; {judge.was['kills']}",
        *judge.lines(rows),
        f"to the first tank death: a cast heal under way at {_share(*under)} of {judge.blows} (n {under[1]}); "
        f"{judge.was['under']}",
        f"healer mana at {', '.join(mana)}; {judge.was['mana']}",
        f"raid deaths {lost / max(len(rows), 1):.2f} a pull, {lost / held:.2f} a minute; {judge.was['lost']}",
        ahead_line(rows, max(sum(row["ms"] for row in rows) / 60000, 1 / 60)),
        spike_line(rows),
    ]


def _judged_path(row: Callable[[Trace], dict | None], path: pathlib.Path) -> dict | None:
    return row(Trace(path))


def judged_window(judge: Judge, row: Callable[[Trace], dict | None], arguments: list[str]) -> int:
    """The pulls named in window reports, or traces given themselves, in all and by composition. `row` is the boss
    reader's own top-level function, which a worker process can import."""
    parser = argparse.ArgumentParser(description="--ahead over the pulls of window reports, or over traces")
    parser.add_argument("--ahead", action="store_true", required=True)
    parser.add_argument("--window", action="store_true", required=True)
    parser.add_argument("--traces", type=pathlib.Path, default=LOG_ROOT)
    parser.add_argument("paths", type=pathlib.Path, nargs="+")
    args = parser.parse_args(arguments)
    named = re.compile(rf"\((\w)\) \|.*?({judge.pulls})")
    comps: dict[pathlib.Path, str] = {}
    for path in args.paths:
        if path.suffix == ".ndjson":
            comps[path] = "-"
        else:
            comps.update({args.traces / found[2]: found[1] for found in named.finditer(path.read_text(encoding="utf-8"))})
    paths = sorted(path for path in comps if path.is_file())
    with ProcessPoolExecutor() as pool:
        read = pool.map(functools.partial(_judged_path, row), paths)
        pulls = {path: found for path, found in zip(paths, read) if found is not None}
    print(f"{judge.title} over {len(pulls)} of {len(comps)} pulls")
    for line in judged_lines(list(pulls.values()), judge):
        print(f"  {line}")
    for comp in sorted(set(comps.values()) - {"-"}):
        rows = [found for path, found in pulls.items() if comps[path] == comp]
        print(f"  {comp}: {len(rows)} pulls, {sum(bool(found['bursts']) for found in rows)} with such a death, "
              f"{sum(found['kill'] for found in rows)} kills")
    return 0

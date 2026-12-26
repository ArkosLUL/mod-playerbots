"""Heals timed before a hit (`RaidPredictiveHealing.h`): which cast heals were under way when a hit landed, a boss's
`<slug>.ahead` and `<slug>.spike` notes, the tanks who went from healthy to dead with the raid still up, how well
those heals were spent (`quality_row`, `quality_lines`), and `Judge`, a boss reader's whole `--ahead` for one pull
(`show_judged`) or a set of them (`judged_window`)."""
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

from .corpus import low_priority, readers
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

BEACON_COPIES = (53652, 53653, 53654)
CAST_NOTE_MS = (-250, 20)
LANDED_MS = (-400, 1500)
NEXT_CAST_MS = 50
STRAY_MS = 150
PAIR_MS = 700
LET_GO_LOW = 80
BIG_SHARE = 0.3
BROKEN_CAST_MS = 60
BROKEN_MS = (-700, 300)
BROKEN_DEAD_MS = 4000
DYING_PCT = 25
GROUP_HEAL = "Prayer of Healing"
SWITCH = "predictive-healing"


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
    """Whether a cast heal for a member was under way at a time, one a Beacon of Light on it passes on counted. `only`
    names the casts that count, as `(healer, start)`."""

    def __init__(self, trace: Trace, key: str, until: int, only: set[tuple[int, int]] | None = None):
        self.held = beacons(trace, until)
        self.heals = [heal for heal in heals_under_way(trace, key) if only is None or (heal[2], heal[0]) in only]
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


def ahead_casts(trace: Trace, key: str) -> list[dict]:
    """Every heal ahead: its `cast` row, the `tank` it was for, its `end` and when that was noted (`until`), `stray`
    where the note came STRAY_MS or more into a later cast of the same spell (a slow tick notes an end up to 0.1 s late),
    and when it `landed` on that tank, a Beacon copy counted, with the share `over` its health."""
    casts, heals = collections.defaultdict(list), collections.defaultdict(list)
    for rec in trace.of("cast"):
        if not rec.get("tr"):
            casts[rec.get("s")].append(rec)
    for rec in trace.of("heal"):
        heals[rec.get("s")].append(rec)
    named = lambda spell: trace.spells.get(spell, spell)
    out: list[dict] = []
    running: dict[int, dict] = {}
    for rec in notes(trace, key):
        healer, words = rec.get("g"), str(rec.get("txt", "")).split()
        if words[:1] == ["cast"]:
            near = [cast for cast in casts[healer]
                    if cast.get("ct") and CAST_NOTE_MS[0] <= cast["t"] - rec["t"] <= CAST_NOTE_MS[1]]
            running.pop(healer, None)
            if near:
                running[healer] = {"cast": min(near, key=lambda cast: abs(cast["t"] - rec["t"])), "tank": int(words[1]),
                                   "end": "", "until": None}
                out.append(running[healer])
        elif healer in running:
            running.pop(healer).update(end="let go" if words[:1] == ["let"] else words[0] if words else "?",
                                       until=rec["t"])
    ahead = {id(one["cast"]) for one in out}
    for one in out:
        cast = one["cast"]
        healer, start, due = cast["s"], cast["t"], cast["t"] + cast["ct"]
        later = [rec for rec in casts[healer] if rec["t"] >= start and rec is not cast]
        one["stray"] = one["until"] is not None and any(
            rec.get("ct") and rec["sp"] == cast["sp"] and id(rec) not in ahead and rec["t"] < one["until"] - STRAY_MS
            for rec in later)
        last = min([due + LANDED_MS[1], *(rec["t"] + NEXT_CAST_MS for rec in later[:1])])
        landed = next((rec for rec in heals[healer] if rec.get("d") == cast.get("tgt") and rec["sp"] not in BEACON_COPIES
                       and named(rec["sp"]) == named(cast["sp"]) and due + LANDED_MS[0] <= rec["t"] <= last), None)
        if landed and cast.get("tgt") != one["tank"]:
            landed = next((rec for rec in heals[healer] if rec["sp"] in BEACON_COPIES and rec.get("d") == one["tank"]
                           and abs(rec["t"] - landed["t"]) <= 10), None)
        good = landed is not None and landed.get("a", 0) > 0
        one["landed"] = landed["t"] if good else None
        one["over"] = landed.get("oh", 0) / landed["a"] if good else None
    return out


def _healths(trace: Trace, guids: set[int]) -> dict[int, tuple[list[int], list[float]]]:
    """Per member: its health, percent, after every snapshot, hit and heal of it, and when."""
    seen = collections.defaultdict(list)
    for snap in frames(trace):
        for row in snap.get("u", []):
            if row[0] in guids:
                seen[row[0]].append((snap["t"], row[5]))
    for rec in trace.of("dmg"):
        pool = trace.maxhp_at(rec["d"], rec["t"]) if rec.get("d") in guids else None
        if pool:
            seen[rec["d"]].append((rec["t"], max(0.0, rec.get("hp", 0) - 100 * rec.get("a", 0) / pool)))
    for rec in trace.of("heal"):
        if rec.get("d") in guids and "hp" in rec:
            seen[rec["d"]].append((rec["t"], rec["hp"]))
    out = {}
    for guid, points in seen.items():
        points.sort(key=lambda point: point[0])
        out[guid] = ([when for when, _ in points], [pct for _, pct in points])
    return out


def _health_at(healths: dict[int, tuple[list[int], list[float]]], guid: int, when: int) -> float | None:
    stamps, values = healths.get(guid, ([], []))
    index = bisect.bisect_right(stamps, when) - 1
    return values[index] if index >= 0 else None


def spike_breaks(trace: Trace, key: str) -> list[dict]:
    """The casts healers dropped to answer a spike, on one member who is no tank: when (`t`), the `healer`, the
    `target`, its `health` and whether it was `dead` within BROKEN_DEAD_MS."""
    members = roster_guids(trace)
    tanks = {guid for guid in members if trace.role(guid) == "tank"}
    answers = [(rec["t"], rec.get("g"), int(str(rec["txt"]).split()[0])) for rec in notes(trace, key)]
    tanks |= {tank for _, _, tank in answers}
    healers = {healer for _, healer, _ in answers}
    named = lambda spell: trace.spells.get(spell, spell)
    casts, landed, casting = collections.defaultdict(list), collections.defaultdict(list), collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("s") in healers and rec.get("ct") and not rec.get("tr"):
            casts[rec["s"]].append(rec)
    for rec in trace.of("heal"):
        if rec.get("s") in healers:
            landed[rec["s"], rec.get("d"), named(rec.get("sp"))].append(rec["t"])
    for snap in frames(trace):
        for row in snap.get("u", []):
            if row[0] in healers and len(row) > 10:
                casting[row[0]].append((snap["t"], row[10]))
    healths = _healths(trace, members - tanks)
    deaths = [(death["t"], death["g"]) for death in combat_deaths(trace)]
    out = []
    for when, healer, _ in answers:
        cast = next((rec for rec in reversed(casts[healer]) if rec["t"] < when - BROKEN_CAST_MS), None)
        target = cast.get("tgt") if cast else None
        if (target not in members or target in tanks or named(cast["sp"]) == GROUP_HEAL
                or cast["t"] + cast["ct"] <= when + BROKEN_CAST_MS):
            continue
        due = cast["t"] + cast["ct"]
        stopped = next((stamp for stamp, spell in casting[healer] if cast["t"] < stamp and spell != cast["sp"]), due)
        health = _health_at(healths, target, when)
        if (not health or any(abs(stamp - due) <= -LANDED_MS[0] for stamp in landed[healer, target, named(cast["sp"])])
                or not BROKEN_MS[0] <= min(stopped, due) - when <= BROKEN_MS[1]):
            continue
        out.append({"t": when, "healer": healer, "target": target, "health": health,
                    "dead": any(guid == target and when < stamp <= when + BROKEN_DEAD_MS for stamp, guid in deaths)})
    return out


def quality_row(trace: Trace, ahead: str, spike: str, spans: list[tuple[int, int]],
                calls: dict[str, tuple[int, ...]] | None = None) -> dict:
    """How well one pull's heals ahead and spike answers were spent, in its `(start, stop)` `spans`: the heals ahead
    that `landed` on the tank they were for as `(share over its health, within PAIR_MS of another healer's)`, those
    noted as ended on a later cast (`stray`), those `let go` as whether the tank was under LET_GO_LOW as they were due,
    the `broken` casts, the hits of BIG_SHARE of a tank's health with the raid up as whether a cast heal was under way
    (`big`), and those of them by a spell `calls` names as `(a heal ahead under way, any cast heal under way)`."""
    inside = lambda when: any(start <= when < stop for start, stop in spans)
    casts = [one for one in ahead_casts(trace, ahead) if inside(one["cast"]["t"])]
    members = roster_guids(trace)
    tanks = {guid for guid in members if trace.role(guid) == "tank"} | {one["tank"] for one in casts}
    done = sorted((one for one in casts if one["landed"] is not None), key=lambda one: one["landed"])
    landed = [(one["over"], any(other["tank"] == one["tank"] and other["cast"]["s"] != one["cast"]["s"]
                                and one["landed"] - other["landed"] <= PAIR_MS for other in done[:index]))
              for index, one in enumerate(done)]
    healths = _healths(trace, tanks)
    low = []
    for one in casts:
        if one["end"] == "let go" and not one["stray"]:
            health = _health_at(healths, one["tank"], max(one["cast"]["t"] + one["cast"]["ct"], one["until"]))
            low.append(health is not None and health <= LET_GO_LOW)
    stop = max((stop for _, stop in spans), default=0)
    any_heal = UnderWay(trace, ahead, stop)
    ahead_heal = UnderWay(trace, ahead, stop, {(one["cast"]["s"], one["cast"]["t"]) for one in casts})
    deaths = sorted(death["t"] for death in combat_deaths(trace))
    names = {spell: name for name, spells in (calls or {}).items() for spell in spells}
    big, called = [], {name: [] for name in calls or {}}
    for rec in trace.of("dmg"):
        tank, when = rec.get("d"), rec["t"]
        pool = trace.maxhp_at(tank, when) if tank in tanks and rec.get("s") not in members and inside(when) else None
        if (not pool or rec.get("a", 0) < BIG_SHARE * pool
                or 1 - bisect.bisect_left(deaths, when) / len(members) < BURST_RAID_ALIVE):
            continue
        under = any_heal(tank, when)
        big.append(under)
        if name := names.get(rec.get("sp")):
            called[name].append((ahead_heal(tank, when), under))
    return {"cast": len(casts), "landed": landed, "stray": [one["end"] == "let go" for one in casts if one["stray"]],
            "let go": low, "broken": [one for one in spike_breaks(trace, spike) if inside(one["t"])], "big": big,
            "calls": called, "switch": switch_of(trace)}


def quality_lines(rows: list[dict], was: dict[str, str] | None = None) -> list[str]:
    """`quality_row` over a set of pulls, each figure beside `was`: `pairs`, `strays`, `let go`, `broken`, `big` and a
    name of the `calls`."""
    beside = lambda key: f"; {was[key]}" if was and key in was else ""
    percent = lambda values: f"{100 * statistics.mean(values):.0f}%" if values else "-"
    landed = [one for row in rows for one in row["landed"]]
    second = [over for over, pair in landed if pair]
    strays = [gone for row in rows for gone in row["stray"]]
    gone = [low for row in rows for low in row["let go"]]
    broken = [one for row in rows for one in row["broken"]]
    big = [under for row in rows for under in row["big"]]
    healths = sorted(one["health"] for one in broken)
    lines = [
        f"heals ahead landed on the tank they were for: {len(landed)}, {percent([over for over, _ in landed])} overheal; "
        f"{f'{100 * len(second) / len(landed):.1f}%' if landed else '-'} within {PAIR_MS / 1000:.1f} s of another "
        f"healer's, {percent(second)} overheal{beside('pairs')}",
        f"heals ahead let go: {len(gone)}, {sum(gone)} with the tank {100 - LET_GO_LOW}% or more down as they were due"
        f"{beside('let go')}",
        f"heals ahead followed onto a later cast: {len(strays)} of {sum(row['cast'] for row in rows)}, {sum(strays)} of "
        f"those let go{beside('strays')}",
        f"casts broken for a spike: {len(broken)}" + (
            f", their targets at a median {statistics.median(healths):.0f}%, {sum(pct < DYING_PCT for pct in healths)} "
            f"under {DYING_PCT}%, {sum(one['dead'] for one in broken)} dead within {BROKEN_DEAD_MS // 1000} s"
            if broken else "") + beside("broken"),
        f"hits of {100 * BIG_SHARE:.0f}% of a tank's health or more, the raid up: a cast heal under way at "
        f"{percent(big)} of {len(big)}{beside('big')}",
    ]
    for name in dict.fromkeys(name for row in rows for name in row["calls"]):
        hits = [hit for row in rows for hit in row["calls"].get(name, [])]
        lines.append(f"{name} hits of that size: a heal ahead under way at {percent([ahead for ahead, _ in hits])} of "
                     f"{len(hits)}, any cast heal at {percent([under for _, under in hits])}{beside(name)}")
    return lines


def switch_of(trace: Trace) -> int | None:
    """`Playerbots.RaidPredictiveHealing` as the pull ran, None on a build without it."""
    return (trace.header.get("cfg") or {}).get(SWITCH)


def by_switch(rows: list, switch: Callable[[object], int | None]) -> list[tuple[str, list]]:
    """The pulls apart by the setting where a window ran both: `(label, rows)`, one unnamed group where it didn't."""
    halves = [(f"with {SWITCH} {name}", [row for row in rows if switch(row) == value])
              for name, value in (("on", 1), ("off", 0))]
    rest = [row for row in rows if switch(row) is None]
    if rest or not all(half for _, half in halves):
        return [("", rows)]
    return halves


@dataclasses.dataclass(frozen=True)
class Judge:
    """What a boss's heals ahead are judged on. `span` is the part of a pull they run in, `blow` a hit they are for,
    `burst` a death they could have stopped, `marks` the seconds into the span the healers' mana is read at. `was`
    holds the text behind each figure (`bursts`, `under`, `kills`, `mana`, `lost`, and any `quality_lines` takes),
    `own` a pull's figures only this boss has and `lines` their text over a set of pulls. `calls` names the spells
    whose big hits on a tank are counted apart."""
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
    calls: dict[str, tuple[int, ...]] = dataclasses.field(default_factory=dict)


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
           "lost": sum(death["t"] < held for death in deaths), "kill": bool(ends) and ends[-1].get("out") == "kill",
           "quality": quality_row(trace, f"{judge.slug}.ahead", f"{judge.slug}.spike", [span], judge.calls)}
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
    for line in [*judge.lines([row]), *quality_lines([row["quality"]], judge.was)]:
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
        *quality_lines([row["quality"] for row in rows], judge.was),
    ]


def _judged_path(row: Callable[[Trace], dict | None], path: pathlib.Path) -> dict | None:
    return row(Trace(path))


def window_pulls(names: str, row: Callable[[Trace], dict | None], reports: list[pathlib.Path],
                 traces: pathlib.Path) -> tuple[dict[pathlib.Path, str], dict[pathlib.Path, dict]]:
    """The pulls matching `names` in window reports, or traces given themselves: each one's composition, and what
    `row`, a boss reader's own top-level function, found in those that are there."""
    named = re.compile(rf"\((\w)\) \|.*?({names})")
    comps: dict[pathlib.Path, str] = {}
    for path in reports:
        if path.suffix == ".ndjson":
            comps[path] = "-"
        else:
            comps.update({traces / found[2]: found[1] for found in named.finditer(path.read_text(encoding="utf-8"))})
    paths = sorted(path for path in comps if path.is_file())
    with ProcessPoolExecutor(readers(), initializer=low_priority) as pool:
        read = pool.map(functools.partial(_judged_path, row), paths)
        return comps, {path: found for path, found in zip(paths, read) if found is not None}


def judged_window(judge: Judge, row: Callable[[Trace], dict | None], arguments: list[str]) -> int:
    """The pulls named in window reports, or traces given themselves, in all and by composition. `row` is the boss
    reader's own top-level function, which a worker process can import."""
    parser = argparse.ArgumentParser(description="--ahead over the pulls of window reports, or over traces")
    parser.add_argument("--ahead", action="store_true", required=True)
    parser.add_argument("--window", action="store_true", required=True)
    parser.add_argument("--traces", type=pathlib.Path, default=LOG_ROOT)
    parser.add_argument("paths", type=pathlib.Path, nargs="+")
    args = parser.parse_args(arguments)
    comps, pulls = window_pulls(judge.pulls, row, args.paths, args.traces)
    print(f"{judge.title} over {len(pulls)} of {len(comps)} pulls")
    for label, half in by_switch(list(pulls.items()), lambda pull: pull[1]["quality"]["switch"]):
        if label:
            print(f"  {label}: {len(half)} pulls")
        for line in judged_lines([found for _, found in half], judge):
            print(f"  {line}")
        for comp in sorted({comps[path] for path, _ in half} - {"-"}):
            rows = [found for path, found in half if comps[path] == comp]
            print(f"  {comp}: {len(rows)} pulls, {sum(bool(found['bursts']) for found in rows)} with such a death, "
                  f"{sum(found['kill'] for found in rows)} kills")
    return 0

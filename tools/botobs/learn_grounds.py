#!/usr/bin/env python3
"""Learn from recorded pulls which ground each enemy ability hits, for the walk script (raidobs/grounds.py): from who
was hit, who was not, and where they all stood.

    learn_grounds.py --boss professor-putricide --boss festergut     learn these bosses and update grounds.json
    learn_grounds.py --boss the-lich-king --dry                       print them, write nothing
    learn_grounds.py --boss the-lich-king --test                      learn on half of the pulls, test on the others

Pulls are taken evenly over every build on disk, since an ability today's bots always dodge was hit in older ones.
"""
from __future__ import annotations

import argparse
import bisect
import pathlib
import statistics
import sys
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor

from raidobs.corpus import find_traces, low_priority
from raidobs.encounter import canonical_boss
from raidobs.fightmodel import DIFFICULTY, header_of, player_spells
from raidobs.geometry import dist2
from raidobs.grounds import (AIMED, APPEARS, CARRIED, CUE, GROUP_MS, HITS, KNOWN, SLACK_MS, SOURCE, UNIT, Ground, Spots,
                             areas_of, enemy_casts, events_of, off_facing, read, write)
from raidobs.paths import LOG_ROOT
from raidobs.trace import Trace, is_player, roster_guids

PULLS = 24
LEAST_HITS = 10
LEAST_EVENTS = 3
LEAST_FIT = 0.6
LEAST_SURE = 0.5
LEAST_NEAR = 10
MOST_WITH = 0.8
RAID_WIDE = 0.6
LEAST_CROWDED = 0.2
LEAST_YD, MOST_YD = 2.0, 45.0
FULL_CIRCLE_DEG = 200.0
CONES = (24.0, 54.0, 104.0)
CONE_SLACK = 6.0
CONE_GAIN = 0.1
GROWTHS = tuple((yards, most) for yards in (0.2, 0.4, 0.7, 1.0) for most in (2.0, 4.0, 8.0))
GROWTH_GAIN = 0.05
VICTIMS_NEAR = 0.7
AT_ONCE_MS = 100
CUE_BACK_MS = 6000
CUE_SPAN_MS = 2500
CUE_SLACK_MS = 700
FLIGHT_SPAN_MS = 4000
UNIT_STEP_MS = 500
UNIT_SOON_MS = 1500


def observe(trace: Trace) -> dict:
    """What `learn` needs of one trace: per spell its landings and what came before each, and what followed every cue;
    per entry how near bots came to each unit."""
    roster = roster_guids(trace)
    own = player_spells(trace, roster)
    spots = Spots(trace)
    casts = enemy_casts(trace, own)
    harms = {trace.spells.get(rec.get("sp")) for rec in trace.of("dmg") if rec.get("d") in roster}
    spells: dict[int, dict] = {}
    landed: dict[tuple, list] = defaultdict(list)
    spawned = {guid: spots.times[guid][0] for guid in trace.entries
               if not (is_player(guid) or guid in trace.bosses or trace.owners.get(guid)) and guid in spots.times}

    def seen_from(centres: list, when: int, victims: set[int], age: int = 0) -> list[tuple]:
        """(yards from the nearest centre, degrees off its facing, hit, age of the unit) of every living bot."""
        out, centres = [], [centre for centre in centres if centre]
        for guid in roster if centres else ():
            spot = spots.at(guid, when)
            if spot and (spot[3] > 0 or guid in victims):
                centre = min(centres, key=lambda each: dist2(each, spot))
                out.append((round(dist2(centre, spot), 1), round(off_facing(centre, spot)), guid in victims, age))
        return out

    def views(source: int, recs: list[dict], when: int, victims: set[int]) -> dict:
        aims = [rec for rec in recs if is_player(rec.get("tgt"))]
        out = {SOURCE: seen_from([spots.at(source, when)], when, victims, when - spawned.get(source, when))}
        if aims:
            out[AIMED] = seen_from([spots.at(rec["tgt"], rec["t"]) for rec in aims], when, victims)
            out[CARRIED] = seen_from([spots.at(rec["tgt"], when) for rec in aims], when, victims)
        return out

    def together(recs: list[dict]) -> list[list[dict]]:
        """The casts of one spell by one unit, those made at once in one list."""
        out: list[list[dict]] = []
        for rec in recs:
            if out and rec["t"] - out[-1][0]["t"] <= AT_ONCE_MS:
                out[-1].append(rec)
            else:
                out.append([rec])
        return out

    volleys: dict[int, list[list[dict]]] = {}
    for source, recs in casts.items():
        by_spell = defaultdict(list)
        for rec in recs:
            by_spell[rec["sp"]].append(rec)
        volleys[source] = sorted((volley for mine in by_spell.values() for volley in together(mine)),
                                 key=lambda volley: volley[0]["t"])

    for when, source, spell, victims in events_of(trace, roster, own):
        landed[source, spell].append((when, victims))
        one = spells.setdefault(spell, {"name": trace.spells.get(spell) or str(spell), "by": Counter(), "units": {},
                                        "harms": trace.spells.get(spell) in harms, "events": [], "cues": defaultdict(list)})
        entry = trace.entries.get(source, 0)
        one["by"][entry] += len(victims)
        one["units"][entry] = trace.names.get(source, "?")
        event = {"hits": len(victims), "lags": {}, "views": {}, SOURCE: views(source, [], when, victims)[SOURCE]}
        if source in spawned:
            event["lags"][APPEARS] = when - spawned[source]
        for volley in volleys.get(source, ()):
            rec = volley[0]
            ends = rec["t"] + (rec.get("ct") or 0)
            if rec["t"] <= when + GROUP_MS and when - ends <= CUE_BACK_MS:
                event["lags"][rec["sp"]] = when - ends
                if is_player(rec.get("tgt")):
                    event["views"][rec["sp"]] = views(source, volley, when, victims)
        one["events"].append(event)

    for spell, one in spells.items():
        lags = defaultdict(list)
        for event in one["events"]:
            for cue, lag in event["lags"].items():
                lags[cue].append(lag)
        for cue, mine in lags.items():
            if cue != spell and (len(mine) < MOST_WITH * len(one["events"]) or spread_of(mine)[1] > FLIGHT_SPAN_MS):
                continue
            usual = statistics.median(mine)
            starts = [(guid, [], first) for guid, first in spawned.items() if trace.entries[guid] in one["by"]] \
                if cue == APPEARS else [(source, volley, volley[0]["t"] + (volley[0].get("ct") or 0))
                                        for source, mine_too in volleys.items() for volley in mine_too
                                        if volley[0]["sp"] == cue and volley[0]["t"] >= 0]
            for source, volley, start in starts:
                near = [event for event in landed.get((source, spell), ())
                        if abs(event[0] - start - usual) <= max(CUE_SLACK_MS, spread_of(mine)[1])]
                when, victims = near[0] if near else (round(start + usual), set())
                one["cues"][cue].append(views(source, volley, when, victims))

    units = defaultdict(list)
    for guid, first in spawned.items():
        hits = sorted((when - first, spell) for (source, spell), mine in landed.items() if source == guid
                      for when, _ in mine)
        near = []
        for when in range(max(0, first), spots.times[guid][-1] + 1, UNIT_STEP_MS):
            middle = spots.at(guid, when)
            gaps = [dist2(middle, spot) for other in roster
                    if middle and (spot := spots.at(other, when)) and spot[3] > 0]
            if gaps:
                near.append((when - first, round(min(gaps), 1)))
        units[trace.entries[guid]].append((near, hits))
    return {"spells": {spell: {**one, "cues": dict(one["cues"])} for spell, one in spells.items()},
            "units": dict(units)}


def spread_of(lags: list[int]) -> tuple[int, int]:
    """(start, length) of the stretch that holds all but the first and the last tenth."""
    ranked = sorted(lags)
    first, last = ranked[len(ranked) // 10], ranked[(9 * len(ranked) - 1) // 10]
    return first, last - first


def best_reach(bots: list[tuple]) -> tuple[float, float, float]:
    """(fit, yards, degrees): the circle or cone that holds the victims and nobody else. The fit is the victims inside
    it over the victims and everyone inside it."""
    total = sum(row[2] for row in bots)
    if not total:
        return 0.0, 0.0, 360.0

    def widest(rows: list[tuple], column: int) -> tuple[float, float]:
        best, inside, wrong = (0.0, 0.0), 0, 0
        rows = sorted(rows, key=lambda row: row[column])
        for index, row in enumerate(rows):
            inside += row[2]
            wrong += not row[2]
            if index + 1 == len(rows) or rows[index + 1][column] > row[column]:
                best = max(best, (inside / (total + wrong), row[column]))
        return best

    fit, yards = widest(bots, 0)
    reached = sorted(row[0] for row in bots if row[2])[int(0.95 * (total - 1))]
    narrow, half = widest([row for row in bots if row[0] <= reached], 1)
    if narrow >= fit + CONE_GAIN and 2 * half < FULL_CIRCLE_DEG:
        return narrow, reached, next((width for width in CONES if 2 * half <= width + CONE_SLACK), 2 * half)
    return fit, yards, 360.0


def best_growth(bots: list[tuple]) -> tuple[float, float, float, float] | None:
    """(fit, yards, yards a second, yards it can gain) where a circle that grows with its unit's age fits better."""
    plain = best_reach(bots)[0]
    tried = [(*best_reach([(yards - min(speed * age / 1000, most), 180, hit, age) for yards, _, hit, age in bots])[:2],
              speed, most) for speed, most in GROWTHS]
    fit, yards, speed, most = max(tried)
    return (fit, yards, speed, most) if fit >= plain + GROWTH_GAIN else None


def sure_of(rows: list[tuple], yards: float, degrees: float) -> float:
    """The share of the bots inside it that it hit."""
    held = [row[2] for row in rows if row[0] <= yards and 2 * row[1] <= degrees]
    return sum(held) / len(held) if held else 0.0


def picks_one(events: list[tuple[int, list[tuple]]], yards: float, degrees: float) -> bool:
    """Whether the spell, given as (victims, bots) of each landing, takes one bot out of the several in its reach."""
    crowded = sum(sum(row[0] <= yards and 2 * row[1] <= degrees for row in rows) > 1 for _, rows in events)
    return all(hits == 1 for hits, _ in events) and crowded >= LEAST_CROWDED * len(events)


def unit_reach(units: list[tuple], spell: int, since: int, wanted: float,
               grown=lambda age: 0.0) -> tuple[float, float] | None:
    """(sure, yards): how near a bot can be to the unit before the spell most often lands within UNIT_SOON_MS, or
    `wanted`, the reach of its landings, where it lands often enough within that. A trap that hits further than what
    sets it off has the smaller one."""
    rows = []
    for near, hits in units:
        ages = [age for age, landed in hits if landed == spell]
        for age, gap in near:
            if age >= since:
                index = bisect.bisect_left(ages, age)
                rows.append((gap - grown(age), index < len(ages) and ages[index] - age <= UNIT_SOON_MS))
    within = [landed for gap, landed in rows if gap <= wanted]
    if len(within) >= LEAST_NEAR and sum(within) >= LEAST_SURE * len(within):
        return sum(within) / len(within), wanted
    best, hit = None, 0
    for count, (gap, landed) in enumerate(sorted(rows), 1):
        hit += landed
        if count >= LEAST_NEAR and hit / count >= LEAST_FIT:
            best = hit / count, gap
    return best


def cue_of(events: list[dict], spell: int, wanted: int | None = None) -> tuple[int, int, int] | None:
    """(cue, delay, span): the spell itself where it is cast, else what comes before it at the steadiest interval."""
    lags = defaultdict(list)
    for event in events:
        for cue, lag in event["lags"].items():
            lags[cue].append(lag)
    known = {cue: spread_of(mine) for cue, mine in lags.items()
             if len(mine) >= MOST_WITH * len(events) and wanted in (None, cue)}
    longest = CUE_SPAN_MS if wanted is None else FLIGHT_SPAN_MS
    known = {cue: found for cue, found in known.items() if found[1] <= longest}
    if not known:
        return None
    cue = spell if spell in known else min(known, key=lambda name: known[name][1])
    return cue, max(0, known[cue][0]), known[cue][1]


def ground_of(spell: int, boss: str, mine: list[dict], units: dict[int, list]) -> Ground | None:
    """The ground that explains the spell's victims, or None when it does no damage, hits by choice or hits most of the
    raid at once."""
    events = [event for one in mine for event in one["events"]]
    hits = sum(event["hits"] for event in events)
    if hits < LEAST_HITS or len(events) < LEAST_EVENTS or not any(one["harms"] for one in mine):
        return None
    if statistics.median(event["hits"] / max(1, len(event[SOURCE])) for event in events) >= RAID_WIDE:
        return None
    from_source = [row for event in events for row in event[SOURCE]]
    fits = {(SOURCE, None): best_reach(from_source)}
    aims = Counter(cue for event in events for cue in event["views"])
    for cue in (cue for cue, count in aims.items() if count >= MOST_WITH * len(events)):
        for centre in (AIMED, CARRIED):
            fits[centre, cue] = best_reach([row for event in events if cue in event["views"]
                                            for row in event["views"][cue].get(centre, ())])
    (centre, aim), (fit, yards, degrees) = max(fits.items(), key=lambda item: item[1][0])
    if picks_one([(event["hits"], event[SOURCE] if centre == SOURCE else event["views"].get(aim, {}).get(centre, ()))
                  for event in events], yards, degrees):
        return None
    grows = room = 0.0
    growth = best_growth(from_source) if centre == SOURCE else None
    if growth and growth[0] >= LEAST_FIT:
        (fit, yards, grows, room), degrees = growth, 360.0

    entry = sum((one["by"] for one in mine), Counter()).most_common(1)[0][0]
    unit = next(one["units"][entry] for one in mine if entry in one["units"])

    def ground(when: str, yards: float, degrees: float, sure: float, cue: int = 0, delay: int = 0,
               span: int = 0) -> Ground:
        return Ground(spell, mine[-1]["name"], boss, entry, unit, centre, when, round(yards, 1), round(degrees), cue,
                      delay, span, round(sure, 2), hits, len(mine), grows, round(yards + room, 1) if grows else 0.0)

    explained = fit >= LEAST_FIT and LEAST_YD <= yards <= MOST_YD
    cued = cue_of(events, spell, aim) if explained and not grows else None
    if cued:
        sure = sure_of([row for one in mine for cue in one["cues"].get(cued[0], ()) for row in cue.get(centre, ())],
                       yards, degrees)
        if sure >= LEAST_SURE:
            return ground(CUE, yards, degrees, sure, *cued)
    ages = sorted(age for _, landed in units.get(entry, ()) for age, other in landed if other == spell)
    if ages and (centre == SOURCE or not explained):
        since = ages[len(ages) // 20]
        reach = unit_reach(units[entry], spell, since, yards if explained else 0.0,
                           lambda age: min(grows * age / 1000, room))
        near = [row[0] <= reach[1] + room for row in from_source if row[2]] if reach else []
        if near and LEAST_YD <= reach[1] <= MOST_YD and sum(near) >= VICTIMS_NEAR * len(near):
            centre = SOURCE
            return ground(UNIT, reach[1], 360.0, reach[0], delay=since)
    return ground(HITS, yards, degrees, fit) if explained else None


def learn(seen: list[dict], boss: str = "") -> list[Ground]:
    units: dict[int, list] = defaultdict(list)
    for one in seen:
        for entry, mine in one["units"].items():
            units[entry] += mine
    spells = sorted({spell for one in seen for spell in one["spells"]})
    found = (ground_of(spell, boss, [one["spells"][spell] for one in seen if spell in one["spells"]], units)
             for spell in spells)
    return [ground for ground in found if ground]


def updated(old: dict[int, Ground], found: list[Ground], seen: list[dict], boss: str) -> dict[int, Ground]:
    """The old grounds with the new ones: one learned from far more hits stays, and one of this boss that as many hits
    no longer show goes."""
    hits = Counter()
    for one in seen:
        for spell, mine in one["spells"].items():
            hits[spell] += sum(event["hits"] for event in mine["events"])
    kept = {spell: ground for spell, ground in old.items() if ground.boss != boss or hits[spell] < ground.hits}
    return kept | {ground.spell: ground for ground in found
                   if ground.spell not in old or ground.hits >= old[ground.spell].hits / 2}


def spread(paths: list, wanted: int) -> list:
    if len(paths) <= wanted:
        return paths
    return [paths[index * len(paths) // wanted] for index in range(wanted)]


def pulls_of(boss: str, wanted: int) -> dict[int, list]:
    """Per difficulty, `wanted` traces over the whole time on disk."""
    paths = sorted(find_traces([LOG_ROOT], boss), key=lambda path: path.stem.rsplit("_", 1)[-1])
    by_diff = defaultdict(list)
    for path in spread(paths, wanted * 12):
        by_diff[header_of(path).get("diff")].append(path)
    return {diff: spread(mine, wanted) for diff, mine in by_diff.items() if diff is not None}


def observed(path: pathlib.Path) -> dict:
    return observe(Trace(path))


def show(grounds: list[Ground]) -> None:
    for ground in sorted(grounds, key=lambda ground: -ground.hits):
        shape = f"{ground.yards:g}" + (f"-{ground.most:g}" if ground.grows else "") + " yd"
        shape += "" if ground.degrees >= 360 else f", {ground.degrees:g} degrees"
        cue = f" {ground.cue}" if ground.when == "cue" else ""
        print(f"  {ground.name:<34} {ground.unit[:22]:<22} {shape:<20} {ground.centre:<8} {ground.when + cue:<10}"
              f" +{ground.delay}-{ground.delay + ground.span} ms, right for {ground.sure:.0%}, {ground.hits} hits in "
              f"{ground.pulls} pulls")


def test(paths: list, grounds: dict[int, Ground]) -> None:
    """On other pulls: how many of these spells' victims stood on the ground learned for them."""
    held, all_hits, other = Counter(), Counter(), Counter()
    for path in paths:
        trace = Trace(path)
        roster, spots = roster_guids(trace), Spots(trace)
        areas = defaultdict(list)
        for area in areas_of(trace, grounds):
            areas[area.name].append(area)
        for when, _, spell, victims in events_of(trace, roster, player_spells(trace, roster)):
            if spell not in grounds:
                other[trace.spell(spell)] += len(victims)
                continue
            for victim in victims:
                spot = spots.at(victim, when)
                all_hits[grounds[spell].name] += 1
                held[grounds[spell].name] += spot is not None and any(
                    area.start - SLACK_MS <= when <= area.stop + SLACK_MS
                    and area.covers(spot, min(max(when, area.start), area.stop))
                    for area in areas[grounds[spell].name])
    for name, count in all_hits.most_common():
        print(f"  {name:<34} {held[name]} of {count} victims stood on it ({held[name] / count:.0%})")
    print("  no ground: " + ", ".join(f"{name} {count}" for name, count in other.most_common(12)))


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--boss", action="append", required=True, help="trace slug, repeatable")
    parser.add_argument("--pulls", type=int, default=PULLS, help="pulls per difficulty")
    parser.add_argument("--jobs", type=int, default=1, help="more than one only while no raid is fighting")
    parser.add_argument("--dry", action="store_true", help="print, write nothing")
    parser.add_argument("--test", action="store_true", help="learn on half, test on the other half, write nothing")
    args = parser.parse_args(argv)
    low_priority()
    grounds = read()
    with ProcessPoolExecutor(max(1, args.jobs), initializer=low_priority) as pool:
        for boss in map(canonical_boss, args.boss):
            for diff, paths in sorted(pulls_of(boss, args.pulls).items()):
                taught = paths[::2] if args.test else paths
                seen = list(pool.map(observed, taught))
                found = learn(seen, boss)
                print(f"{boss} {DIFFICULTY.get(diff, diff)}, {len(taught)} pulls: {len(found)} grounds", flush=True)
                show(found)
                if args.test:
                    test(paths[1::2], {ground.spell: ground for ground in found})
                grounds = updated(grounds, found, seen, boss)
            if not (args.dry or args.test):
                write(grounds)
    print(f"{len(grounds)} grounds" + ("" if args.dry or args.test else f" in {KNOWN.name}"))
    return 0


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.exit(main(sys.argv[1:]))

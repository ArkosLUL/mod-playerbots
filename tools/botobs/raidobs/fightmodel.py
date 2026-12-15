from __future__ import annotations

import bisect
import collections
import json
import math
import pathlib

from .corpus import find_traces
from .geometry import dist2, frames, track
from .paths import LOG_ROOT
from .trace import Trace, clock, is_player, roster_guids

DIFFICULTY = {0: "10N", 1: "25N", 2: "10H", 3: "25H"}
GROUP_MS = 400
WAVE_MS = 3000
MOVE_GAP_MS = (150, 700)
SPAWN_AFTER_MS = 1000
SPAWN_RANGE = 100.0
HAZARD_NEAR = 2.0
TOP_SPELLS = 18
LIMITS = ("A trace cannot show creature auras, add deaths, or the target of an untargeted triggered "
          "instant (docs/systems/observability.md, What a trace cannot tell you). Hit radii are centre to "
          "centre from the snapshot before the hit, so they run up to a snapshot's movement wide.")


def pct(values, q: float):
    if not values:
        return None
    ordered = sorted(values)
    index = min(len(ordered) - 1, max(0, int(math.ceil(q * len(ordered))) - 1))
    return ordered[index]


def fmt(value, unit: str = "", digits: int = 1) -> str:
    if value is None:
        return "-"
    if unit == "t":
        return clock(int(value))[:-4]
    if unit == "s":
        return f"{value / 1000:.{digits}f} s"
    if isinstance(value, float):
        return f"{value:.{digits}f}{unit}"
    return f"{value:,}{unit}"


def header_of(path: pathlib.Path) -> dict:
    with path.open("r", encoding="utf-8", errors="replace") as handle:
        first = handle.readline()
    try:
        return json.loads(first)
    except json.JSONDecodeError:
        return {}


class Frames:
    def __init__(self, trace: Trace):
        self.frames = frames(trace)
        self.stamps = [frame["t"] for frame in self.frames]

    def at(self, when: int) -> dict | None:
        index = bisect.bisect_right(self.stamps, when)
        return self.frames[index - 1] if index else None


def hostile(trace: Trace, guid) -> bool:
    if not guid or is_player(guid):
        return False
    owner = trace.owners.get(guid)
    return not (owner and is_player(owner))


def player_spells(trace: Trace, roster: set) -> set[int]:
    own = {rec["sp"] for rec in trace.of("cast", "dmg", "heal")
           if rec.get("sp") and rec.get("s") and is_player(rec["s"])}
    own_names = {trace.spells.get(spell) for spell in own} - {None}
    landed = {rec["sp"] for rec in trace.of("dmg") if rec.get("d") in roster}
    plain = {rec["sp"] for rec in trace.of("cast") if not rec.get("tr") or rec.get("tgt")}
    echoes = {spell for spell, name in trace.spells.items()
              if name in own_names and spell not in landed and spell not in plain}
    return own | echoes


def encounter_units(trace: Trace, view: Frames, roster: set) -> set[int]:
    engaged = {rec["s"] for rec in trace.of("dmg", "cast")
               if rec.get("t", 0) >= 0 and (rec.get("d") in roster or rec.get("tgt") in roster)}
    first: dict[int, tuple] = {}
    for frame in view.frames:
        for row in frame.get("u", []):
            if len(row) > 3 and row[0] not in first:
                first[row[0]] = (frame["t"], row[1], row[2], frame)
    keep = set()
    for guid in trace.entries:
        if not hostile(trace, guid) or guid in trace.bosses:
            continue
        if guid in engaged:
            keep.add(guid)
            continue
        seen = first.get(guid)
        if seen is None or seen[0] < SPAWN_AFTER_MS:
            continue
        boss_rows = [row for row in seen[3].get("u", []) if row[0] in trace.bosses and len(row) > 3]
        if boss_rows and dist2((seen[1], seen[2]), (boss_rows[0][1], boss_rows[0][2])) <= SPAWN_RANGE:
            keep.add(guid)
    return keep


def _raw(rec: dict) -> int:
    return int(rec.get("a", 0)) + int(rec.get("ab", 0)) + int(rec.get("rs", 0))


def measure_trace(trace: Trace) -> dict:
    roster = roster_guids(trace)
    view = Frames(trace)
    foreign = player_spells(trace, roster)
    units = encounter_units(trace, view, roster)
    casts: dict[int, list[int]] = collections.defaultdict(list)
    cast_entries: dict[int, set] = collections.defaultdict(set)
    for rec in trace.of("cast"):
        if rec.get("t", 0) >= 0 and hostile(trace, rec.get("s")) and rec["sp"] not in foreign:
            casts[rec["sp"]].append(rec["t"])
            cast_entries[rec["sp"]].add(trace.entries.get(rec["s"], 0))

    hits: dict[int, list[dict]] = collections.defaultdict(list)
    melee: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("t", 0) < 0 or rec.get("d") not in roster or not rec.get("s") or is_player(rec["s"]):
            continue
        if not rec.get("sp"):
            if hostile(trace, rec["s"]):
                melee[rec["s"]].append(rec)
        elif rec["sp"] not in foreign:
            hits[rec["sp"]].append(rec)

    spells = {}
    for spell, rows in hits.items():
        rows.sort(key=lambda r: r["t"])
        groups: list[list[dict]] = []
        for rec in rows:
            if groups and rec["t"] - groups[-1][0]["t"] <= GROUP_MS:
                groups[-1].append(rec)
            else:
                groups.append([rec])
        radius = _radius(trace, view, roster, groups)
        spells[spell] = {
            "hits": len(rows),
            "groups": [g[0]["t"] for g in groups],
            "victims": [len({r["d"] for r in g}) for g in groups],
            "amounts": [_raw(r) for r in rows],
            "casters": {trace.entries.get(r["s"], 0) for r in rows},
            **radius,
        }

    swings = {}
    for source, rows in melee.items():
        entry = trace.entries.get(source, 0)
        rows.sort(key=lambda r: r["t"])
        gaps = [b["t"] - a["t"] for a, b in zip(rows, rows[1:]) if b["t"] - a["t"] < 5000]
        bucket = swings.setdefault(entry, {"amounts": [], "gaps": [], "boss": False})
        bucket["amounts"] += [_raw(r) for r in rows]
        bucket["gaps"] += gaps
        bucket["boss"] = bucket["boss"] or source in trace.bosses

    return {
        "casts": dict(casts),
        "cast_entries": {k: v for k, v in cast_entries.items()},
        "spells": spells,
        "swings": swings,
        "adds": _adds(trace, view, units),
        "speeds": _speeds(trace, units | set(trace.bosses)),
        "hazards": _hazards(view),
        "length": max((rec.get("t", 0) for rec in trace.records), default=0),
    }


def _radius(trace: Trace, view: Frames, roster: set, groups) -> dict:
    caster_hits, caster_misses, hz_hits, hz_misses = [], [], [], []
    hz_spells: collections.Counter = collections.Counter()
    for group in groups:
        frame = view.at(group[0]["t"])
        if frame is None:
            continue
        rows = {row[0]: row for row in frame.get("u", []) if len(row) > 5}
        victims = {rec["d"] for rec in group}
        hazards = [h for h in frame.get("hz", []) if len(h) >= 6 and h[5]]
        alive = [g for g in roster if g in rows and rows[g][5] > 0]
        by_caster: dict = collections.defaultdict(set)
        for rec in group:
            by_caster[rec["s"]].add(rec["d"])
        for source, hit in by_caster.items():
            caster = rows.get(source)
            if caster is None or len(hit) < 2:
                continue
            centre = (caster[1], caster[2])
            caster_hits += [dist2(centre, (rows[g][1], rows[g][2])) for g in hit if g in rows]
            misses = [dist2(centre, (rows[g][1], rows[g][2])) for g in alive if g not in hit]
            if misses:
                caster_misses.append(min(misses))
        if hazards:
            for guid in victims:
                if guid in rows:
                    spot = (rows[guid][1], rows[guid][2])
                    nearest = min(hazards, key=lambda h: dist2(spot, h[1:3]))
                    hz_spells[nearest[0]] += 1
                    hz_hits.append((nearest[0], dist2(spot, nearest[1:3]) - nearest[4]))
            misses = [dist2((rows[g][1], rows[g][2]), h[1:3]) - h[4]
                      for g in alive if g not in victims for h in hazards]
            if misses:
                hz_misses.append(min(misses))
    hz_spell = hz_spells.most_common(1)[0][0] if hz_spells else None
    return {
        "caster_hit": caster_hits,
        "caster_miss": caster_misses,
        "hz_spell": hz_spell,
        "hz_hit": [d for s, d in hz_hits if s == hz_spell],
        "hz_miss": hz_misses,
    }


def _adds(trace: Trace, view: Frames, units: set) -> dict[int, dict]:
    by_entry: dict[int, list[int]] = collections.defaultdict(list)
    for guid in units:
        by_entry[trace.entries.get(guid, 0)].append(guid)
    stamps: dict[int, int] = {}
    spots: dict[int, tuple] = {}
    for frame in view.frames:
        for row in frame.get("u", []):
            if len(row) > 3 and row[0] not in stamps:
                stamps[row[0]] = frame["t"]
                spots[row[0]] = (row[1], row[2])
    bosses = list(trace.bosses)
    out = {}
    for entry, guids in by_entry.items():
        seen = sorted((stamps[g], g) for g in guids if g in stamps and stamps[g] >= 0)
        if not seen:
            continue
        waves: list[list[tuple]] = []
        for when, guid in seen:
            if waves and when - waves[-1][0][0] <= WAVE_MS:
                waves[-1].append((when, guid))
            else:
                waves.append([(when, guid)])
        distance = []
        for when, guid in seen:
            frame = view.at(when)
            boss_rows = [row for row in (frame or {}).get("u", []) if row[0] in bosses and len(row) > 3]
            if boss_rows:
                distance.append(dist2(spots[guid], (boss_rows[0][1], boss_rows[0][2])))
        out[entry] = {
            "name": trace.names.get(seen[0][1], "?"),
            "count": len(seen),
            "waves": [w[0][0] for w in waves],
            "sizes": [len(w) for w in waves],
            "distance": distance,
            "health": [trace.maxhp[g] for g in guids if trace.maxhp.get(g)],
        }
    return out


def _speeds(trace: Trace, guids: set) -> dict[int, list[float]]:
    out: dict[int, list[float]] = collections.defaultdict(list)
    for guid, samples in track(trace, guids, cols=("t", "x", "y", "moving")).items():
        entry = trace.entries.get(guid, 0)
        for (t0, x0, y0, m0), (t1, x1, y1, m1) in zip(samples, samples[1:]):
            gap = t1 - t0
            if m0 and m1 and MOVE_GAP_MS[0] <= gap <= MOVE_GAP_MS[1]:
                out[entry].append(math.hypot(x1 - x0, y1 - y0) / (gap / 1000))
    return dict(out)


def _hazards(view: Frames) -> dict[int, list[float]]:
    out: dict[int, list[float]] = collections.defaultdict(list)
    seen = set()
    for frame in view.frames:
        for row in frame.get("hz", []):
            if len(row) >= 6 and row[5]:
                key = (row[0], round(row[1], 1), round(row[2], 1), round(row[4], 1))
                if key not in seen:
                    seen.add(key)
                    out[row[0]].append(row[4])
    return dict(out)


def pool(results: list[dict]) -> dict:
    merged = {"casts": collections.defaultdict(list), "cast_count": collections.defaultdict(list),
              "cast_entries": collections.defaultdict(set), "spells": {}, "swings": {}, "adds": {},
              "speeds": collections.defaultdict(list), "hazards": collections.defaultdict(list),
              "lengths": [], "pulls": len(results)}
    for result in results:
        merged["lengths"].append(result["length"])
        for spell, times in result["casts"].items():
            merged["casts"][spell] += [b - a for a, b in zip(times, times[1:])]
            merged["cast_count"][spell].append((len(times), times[0] if times else None))
            merged["cast_entries"][spell] |= result["cast_entries"].get(spell, set())
        for spell, data in result["spells"].items():
            target = merged["spells"].setdefault(spell, collections.defaultdict(list))
            target["hits"].append(data["hits"])
            target["first"].append(data["groups"][0] if data["groups"] else None)
            target["intervals"] += [b - a for a, b in zip(data["groups"], data["groups"][1:])]
            for key in ("victims", "amounts", "caster_hit", "caster_miss", "hz_hit", "hz_miss"):
                target[key] += data[key]
            target["casters"] = set(target.get("casters", set())) | data["casters"]
            if data["hz_spell"]:
                target["hz_spells"] = list(target.get("hz_spells", [])) + [data["hz_spell"]]
        for entry, data in result["swings"].items():
            target = merged["swings"].setdefault(entry, {"amounts": [], "gaps": [], "boss": False})
            target["amounts"] += data["amounts"]
            target["gaps"] += data["gaps"]
            target["boss"] = target["boss"] or data["boss"]
        for entry, data in result["adds"].items():
            target = merged["adds"].setdefault(entry, {"name": data["name"], "count": [], "first": [],
                                                       "intervals": [], "sizes": [], "distance": [], "health": []})
            target["count"].append(data["count"])
            target["first"].append(data["waves"][0])
            target["intervals"] += [b - a for a, b in zip(data["waves"], data["waves"][1:])]
            target["sizes"] += data["sizes"]
            target["distance"] += data["distance"]
            target["health"] += data["health"]
        for entry, values in result["speeds"].items():
            merged["speeds"][entry] += values
        for spell, values in result["hazards"].items():
            merged["hazards"][spell] += values
    return merged


def render(merged: dict, label: str, names: dict, entries: dict) -> list[str]:
    pulls = merged["pulls"]
    lengths = merged["lengths"]
    out = [f"## {label}: {pulls} pulls, length p50 {fmt(pct(lengths, .5), 't')} (max {fmt(max(lengths, default=None), 't')})", ""]

    def spell_name(spell):
        return f"{names.get(spell, 'spell')} {spell}"

    def entry_name(entry):
        return f"{entries.get(entry, '?')} {entry}"

    hit_rows = sorted(merged["spells"].items(), key=lambda kv: -sum(kv[1]["hits"]))[:TOP_SPELLS]
    if hit_rows:
        out += ["### Hostile hits on the raid", "",
                "Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, "
                "nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when "
                "half the hits land within 2 yd of its edge: distance past the recorded radius.", "",
                "| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | "
                "Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |",
                "|---|---|---|---|---|---|---|---|---|"]
        for spell, data in hit_rows:
            firsts = [f for f in data["first"] if f is not None]
            casters = ", ".join(entry_name(e) for e in sorted(data["casters"]))[:60]
            caster_radius = "-"
            if data["caster_hit"]:
                caster_radius = (f"{fmt(pct(data['caster_hit'], .5))}/{fmt(pct(data['caster_hit'], .9))} / "
                                 f"{fmt(pct(data['caster_miss'], .5))}")
            hazard = "-"
            if data.get("hz_hit") and pct(data["hz_hit"], .5) <= HAZARD_NEAR:
                hz_spell = collections.Counter(data["hz_spells"]).most_common(1)[0][0]
                hazard = (f"{spell_name(hz_spell)}: {fmt(pct(data['hz_hit'], .9))}/"
                          f"{fmt(max(data['hz_hit']))} / {fmt(pct(data['hz_miss'], .5))}")
            out.append(
                f"| {spell_name(spell)} | {casters or '-'} | {sum(data['hits']) / pulls:.1f} | "
                f"{fmt(pct(firsts, .5), 't')} | {fmt(pct(data['intervals'], .1), 's')}/"
                f"{fmt(pct(data['intervals'], .5), 's')}/{fmt(pct(data['intervals'], .9), 's')} | "
                f"{pct(data['victims'], .5) or '-'}/{max(data['victims'], default='-')} | "
                f"{fmt(pct(data['amounts'], .5))}/{fmt(pct(data['amounts'], .9))} | {caster_radius} | {hazard} |")
        out.append("")

    cast_rows = sorted(merged["cast_count"].items(), key=lambda kv: -sum(n for n, _ in kv[1]))[:TOP_SPELLS]
    if cast_rows:
        out += ["### Hostile casts", "", "| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |",
                "|---|---|---|---|---|"]
        for spell, counts in cast_rows:
            gaps = merged["casts"][spell]
            firsts = [f for _, f in counts if f is not None]
            casters = ", ".join(entry_name(e) for e in sorted(merged["cast_entries"][spell]))[:60]
            out.append(f"| {spell_name(spell)} | {casters} | {sum(n for n, _ in counts) / pulls:.1f} | "
                       f"{fmt(pct(firsts, .5), 't')} | {fmt(pct(gaps, .1), 's')}/{fmt(pct(gaps, .5), 's')}/"
                       f"{fmt(pct(gaps, .9), 's')} |")
        out.append("")

    if merged["adds"]:
        out += ["### Units that appear", "",
                "Waves: first sightings within 3 s. Distance from the boss at first sight.", "",
                "| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |",
                "|---|---|---|---|---|---|---|"]
        for entry, data in sorted(merged["adds"].items(), key=lambda kv: pct(kv[1]["first"], .5)):
            health = ", ".join(f"{h:,}" for h in sorted(set(data["health"]))[:3]) or "-"
            out.append(f"| {data['name']} {entry} | {sum(data['count']) / pulls:.1f} | "
                       f"{fmt(pct(data['first'], .5), 't')} | {fmt(pct(data['intervals'], .5), 's')} | "
                       f"{pct(data['sizes'], .5)} | {fmt(pct(data['distance'], .5))}/"
                       f"{fmt(pct(data['distance'], .9))} | {health} |")
        out.append("")

    speeds = {e: v for e, v in merged["speeds"].items() if len(v) >= 5}
    if speeds:
        out += ["### Speeds while moving (yd/s)", "", "| Unit | Samples | p50 | p90 | max |", "|---|---|---|---|---|"]
        for entry, values in sorted(speeds.items(), key=lambda kv: -pct(kv[1], .9)):
            out.append(f"| {entry_name(entry)} | {len(values)} | {pct(values, .5):.2f} | {pct(values, .9):.2f} | "
                       f"{max(values):.2f} |")
        out.append("")

    if merged["hazards"]:
        out += ["### Hostile hazards (recorded radius)", "", "| Spell | Instances/pull | Radius p10/p50/max |",
                "|---|---|---|"]
        for spell, radii in sorted(merged["hazards"].items(), key=lambda kv: -len(kv[1])):
            out.append(f"| {spell_name(spell)} | {len(radii) / pulls:.1f} | {fmt(pct(radii, .1))}/"
                       f"{fmt(pct(radii, .5))}/{fmt(max(radii))} |")
        out.append("")

    if merged["swings"]:
        out += ["### Melee on the raid", "", "| Unit | Swings/pull | Swing p50/p90 | Interval p50 |", "|---|---|---|---|"]
        for entry, data in sorted(merged["swings"].items(), key=lambda kv: (not kv[1]["boss"], -len(kv[1]["amounts"])))[:8]:
            out.append(f"| {entry_name(entry)}{' (boss)' if data['boss'] else ''} | {len(data['amounts']) / pulls:.1f} | "
                       f"{fmt(pct(data['amounts'], .5))}/{fmt(pct(data['amounts'], .9))} | "
                       f"{fmt(pct(data['gaps'], .5), 's', 2)} |")
        out.append("")
    return out


def select(roots, boss, diffs, limit) -> dict[int, list[pathlib.Path]]:
    chosen: dict[int, list[pathlib.Path]] = collections.defaultdict(list)
    for path in find_traces(roots, boss):
        diff = header_of(path).get("diff")
        if diff is None or (diffs and diff not in diffs) or len(chosen[diff]) >= limit:
            continue
        chosen[diff].append(path)
    return dict(chosen)


def build(roots, boss=None, diffs=None, limit=10) -> str:
    chosen = select(roots, boss, diffs, limit)
    if not chosen:
        return "no traces matched\n"
    out = [f"# Measured: {boss or 'selected traces'}", "", LIMITS, ""]
    for diff in sorted(chosen):
        traces = [Trace(path) for path in chosen[diff]]
        names, entries = {}, {}
        for trace in traces:
            names.update(trace.spells)
            for guid, entry in trace.entries.items():
                entries.setdefault(entry, trace.names.get(guid, "?"))
        merged = pool([measure_trace(trace) for trace in traces])
        out += render(merged, DIFFICULTY.get(diff, f"diff {diff}"), names, entries)
        out += ["Traces: " + ", ".join(path.name for path in chosen[diff]), ""]
    return "\n".join(out).rstrip() + "\n"


def main(args, write) -> int:
    roots = args.roots or [LOG_ROOT]
    text = build(roots, args.boss, set(args.diff or []), args.limit)
    write(text, args.out)
    return 0 if not text.startswith("no traces") else 1

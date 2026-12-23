#!/usr/bin/env python3
"""Read a Razorscale pull from a RaidObs trace: phases, the ranged stack, Devouring Flame, deaths.

    razorscale.py <file>             every section
    razorscale.py <file> --summary   the landings and the deaths by mechanic
    razorscale.py <file> --landings  how much of each landing the ranged spent walking, and their damage
    razorscale.py <file> --melee     how long the melee went without a hit while she was chained
    razorscale.py <file> --stack     where 'razorscale grounded' sent the ranged and healers, and
                                     how many of those walks ended where the flame dodge moves them off

What the generic views miss here:

- **Air and ground are her height.** She is up above z 440. Every landing but the last is a harpoon
  knockdown; once under 50% on the ground she stays down, so the last one can begin above 50%. Count
  landings from her height, not from Stun Self (62794): one she reaches under 50% has none.
- **A landing has a chained and a free part.** Chained runs to her take-off, or to the moment she
  drops under 50%; free is what follows. The stun leaves no aura row, so her health decides it.
- **A Devouring Flame patch is a creature** (34188), sampled in the snapshots like any other unit.
  The dodge fires on `GetDistance2d`, which takes both combat reaches off, so a bot is dodged within
  ~10 yd of a patch's centre (90% of dodges in the 25-man traces started inside 10.3), not the 7 yd
  constant.
- **The stack walk and the dodge fight.** A grounded walk that ends inside that reach is undone by the
  dodge the next tick and re-issued the tick after.
- **Most move rows are refusals.** A mover asks every tick and gets `wait` while the last walk runs,
  so only the issued rows count as walks.
- **A chained boss is harmless in front.** From Stun Self (62794) she casts nothing until her Flame
  Breath 30.8 s later, so a breath step in between costs damage for nothing.
"""
from __future__ import annotations

import bisect
import collections
import pathlib
import statistics
import sys

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.geometry import dist2, frames  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths  # noqa: E402

ENCOUNTER = "razorscale"

NPC_RAZORSCALE = 33186
NPC_DEVOURING_FLAME = 34188
ADDS = {33846: "Dark Rune Sentinel", 33453: "Dark Rune Watcher", 33388: "Dark Rune Guardian"}

FLYING_Z = 440.0
DODGE_REACH_YD = 10.0
STACK_ROLES = ("ranged", "heal")
STACK_MOVER = "razorscale grounded"

STAYS_DOWN_PCT = 50.0
RESTLESS_SHARE = 0.6
MIN_SAMPLES = 10

STUN_SELF = 62794
FLAME_BREATH = (63317, 64021)
STUN_MS = 30800
NO_HIT_MS = 1500
BREATH_STEP = "razorscale flame breath action"


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == ENCOUNTER


def entry(trace: Trace, guid) -> int | None:
    return trace.entries.get(guid)


def show_banner(trace: Trace) -> None:
    print(f"Razorscale  {trace.path.name}")
    if not mine(trace):
        print("  not a Razorscale pull, every section below reads empty")
        return
    ends = trace.of("end")
    out = ends[-1].get("out", "?") if ends else "?"
    when = f" at {clock(ends[-1]['t'])}" if ends else ""
    print(f"  outcome {out}{when}, {len(combat_deaths(trace))} death(s)")


def phases(trace: Trace) -> list[dict]:
    """Her air and ground stretches off the snapshots: start, end, and her health when each began."""
    out: list[dict] = []
    for snap in frames(trace):
        for row in snap.get("u", []):
            if entry(trace, row[0]) != NPC_RAZORSCALE:
                continue
            kind = "air" if row[3] >= FLYING_Z else "ground"
            if not out or out[-1]["kind"] != kind:
                out.append({"kind": kind, "t": snap["t"], "end": snap["t"], "hp": row[5], "last": False})
            out[-1]["end"] = snap["t"]
    if out:
        out[-1]["last"] = True
    return out


def phase_at(spans: list[dict], t: int) -> dict | None:
    """The stretch under way at t: the last one begun by then, since a row can fall between samples."""
    under_way = None
    for span in spans:
        if span["t"] > t:
            break
        under_way = span
    return under_way


def ground_label(span: dict) -> str:
    return "final" if span["last"] else "knockdown"


def show_phases(trace: Trace) -> None:
    print("PHASES")
    if not mine(trace):
        return
    spans = phases(trace)
    if not spans:
        print("  Razorscale never sampled")
    for span in spans:
        tail = f", {ground_label(span)}" if span["kind"] == "ground" else ""
        print(f"  {clock(span['t'])} .. {clock(span['end'])}  {span['kind']:<6} from {span['hp']:.1f}%{tail}")


def chained_until(trace: Trace, span: dict) -> int:
    """When the chained part of a landing ends: she takes off again, or drops under 50% and stays down."""
    for snap in frames(trace):
        if span["t"] <= snap["t"] <= span["end"]:
            for row in snap.get("u", []):
                if entry(trace, row[0]) == NPC_RAZORSCALE and row[5] < STAYS_DOWN_PCT:
                    return snap["t"]
    return span["end"]


def restlessness(trace: Trace, start: int, end: int) -> dict[str, list[tuple[float, float]]]:
    """By stack role, one (share of samples moving, damage a second) per bot alive in the window."""
    rows: dict = collections.defaultdict(list)
    for snap in frames(trace):
        if start <= snap["t"] <= end:
            for row in snap.get("u", []):
                if trace.role(row[0]) in STACK_ROLES and row[5] > 0 and len(row) > 11:
                    rows[row[0]].append((snap["t"], row[8], row[11]))
    out: dict[str, list[tuple[float, float]]] = collections.defaultdict(list)
    for guid, seen in rows.items():
        if len(seen) < MIN_SAMPLES:
            continue
        moving = sum(1 for _, on_the_move, _ in seen if on_the_move) / len(seen)
        rate = (seen[-1][2] - seen[0][2]) / ((seen[-1][0] - seen[0][0]) / 1000)
        out[trace.role(guid)].append((moving, rate))
    return out


def landings(trace: Trace) -> list[dict]:
    out = []
    for span in phases(trace):
        if span["kind"] != "ground":
            continue
        split = chained_until(trace, span)
        out.append({"t": span["t"], "end": span["end"], "hp": span["hp"], "label": ground_label(span),
                    "parts": [(name, start, end, restlessness(trace, start, end))
                              for name, start, end in (("chained", span["t"], split), ("free", split, span["end"]))
                              if end > start]})
    return out


def stack_role_deaths(trace: Trace) -> collections.Counter:
    counts: collections.Counter = collections.Counter()
    for death in combat_deaths(trace):
        if trace.role(death.get("g")) not in STACK_ROLES:
            continue
        killer = entry(trace, death.get("killer"))
        counts["Devouring Flame" if killer == NPC_DEVOURING_FLAME else "adds" if killer in ADDS
               else "Razorscale" if killer == NPC_RAZORSCALE else "other"] += 1
    return counts


def show_landings(trace: Trace) -> None:
    print("LANDINGS")
    if not mine(trace):
        return
    found = landings(trace)
    for number, landing in enumerate(found, 1):
        print(f"  {number}  {clock(landing['t'])} .. {clock(landing['end'])}  from {landing['hp']:.1f}%, "
              f"{landing['label']}")
        for name, start, end, seen in landing["parts"]:
            line = f"     {name:<7} {(end - start) / 1000:4.0f}s"
            ranged = seen.get("ranged", [])
            if ranged:
                restless = sum(1 for moving, _ in ranged if moving >= RESTLESS_SHARE)
                line += (f"  ranged moving {statistics.median(m for m, _ in ranged):4.0%}, {restless} of "
                         f"{len(ranged)} over {RESTLESS_SHARE:.0%}, {statistics.median(r for _, r in ranged):,.0f} "
                         f"damage a second each")
            healers = seen.get("heal", [])
            if healers:
                line += f"; healers moving {statistics.median(m for m, _ in healers):.0%}"
            print(line)
    counts = stack_role_deaths(trace)
    dead = ", ".join(f"{name} {n}" for name, n in counts.most_common()) or "none"
    print(f"  {len(found)} landing(s); ranged and healer deaths: {dead}")


def her_casts(trace: Trace, spells) -> list[int]:
    return [rec["t"] for rec in trace.of("cast") if entry(trace, rec.get("s")) == NPC_RAZORSCALE
            and rec.get("sp") in spells]


def chained_windows(trace: Trace) -> list[tuple[int, int]]:
    """From each Stun Self to her Flame Breath, or to the moment she drops under 50% if that is earlier."""
    breaths = her_casts(trace, FLAME_BREATH)
    out = []
    for start in her_casts(trace, (STUN_SELF,)):
        end = min([t for t in breaths if t > start] + [start + STUN_MS])
        span = phase_at(phases(trace), start)
        if span is not None and span["kind"] == "ground":
            end = min(end, chained_until(trace, span))
        out.append((start, end))
    return out


def on_a_chain(trace: Trace, t: int) -> bool:
    """Whether t falls in the chained part of a landing, her Flame Breath at the end of it included."""
    span = phase_at(phases(trace), t)
    return span is not None and span["kind"] == "ground" and t <= chained_until(trace, span)


def without_a_hit(trace: Trace, start: int, end: int) -> list[tuple[int, int, int]]:
    """By living melee: `(guid, ms in the window, ms in stretches of NO_HIT_MS or more without damage done)`."""
    rows: dict = collections.defaultdict(list)
    for snap in frames(trace):
        if start <= snap["t"] <= end:
            for row in snap.get("u", []):
                if trace.role(row[0]) == "melee" and row[5] > 0 and len(row) > 11:
                    rows[row[0]].append((snap["t"], row[11]))
    out = []
    for guid, seen in rows.items():
        if len(seen) < MIN_SAMPLES:
            continue
        idle, (since, dealt) = 0, seen[0]
        for t, now in seen[1:]:
            if now != dealt or t == seen[-1][0]:
                idle += t - since if t - since >= NO_HIT_MS else 0
                since, dealt = t, now
        out.append((guid, seen[-1][0] - seen[0][0], idle))
    return out


def show_melee(trace: Trace) -> None:
    print("MELEE ON A CHAINED BOSS")
    if not mine(trace):
        return
    windows = chained_windows(trace)
    if not windows:
        print("  never chained")
        return
    spent = lost = steps = 0
    for start, end in windows:
        seen = without_a_hit(trace, start, end)
        moved = sum(1 for rec in trace.of("move") if rec.get("by") == BREATH_STEP and rec.get("ok")
                    and start <= rec["t"] < end and trace.role(rec.get("g")) == "melee")
        whole, idle = sum(ms for _, ms, _ in seen), sum(ms for _, _, ms in seen)
        spent, lost, steps = spent + whole, lost + idle, steps + moved
        if whole:
            print(f"  {clock(start)} .. {clock(end)}  {len(seen)} melee, {idle / 1000:.0f}s of {whole / 1000:.0f}s "
                  f"without a hit ({idle / whole:.0%}), {moved} breath steps")
    burnt = [rec["t"] for rec in trace.of("dmg") if entry(trace, rec.get("s")) == NPC_RAZORSCALE
             and rec.get("sp") in FLAME_BREATH and trace.role(rec.get("d")) == "melee"]
    print(f"  whole pull: {lost / 1000:.0f}s of {spent / 1000:.0f}s without a hit "
          f"({lost / spent if spent else 0:.0%}), {steps} breath steps before her breath; her breath hit a melee "
          f"{sum(1 for t in burnt if on_a_chain(trace, t))} time(s) chained, "
          f"{sum(1 for t in burnt if not on_a_chain(trace, t))} free")


def live_flames(trace: Trace, snap: dict) -> list[tuple]:
    return [(row[1], row[2]) for row in snap.get("u", [])
            if entry(trace, row[0]) == NPC_DEVOURING_FLAME and row[5] > 0]


def snapshot_before(trace: Trace, t: int) -> dict | None:
    snaps = frames(trace)
    stamps = getattr(trace, "_razorscale_stamps", None)
    if stamps is None:
        stamps = [snap["t"] for snap in snaps]
        trace._razorscale_stamps = stamps
    index = bisect.bisect_right(stamps, t) - 1
    return snaps[index] if index >= 0 else None


def stack_walks(trace: Trace) -> list[dict]:
    """Every ranged or healer walk the stack mover issued, with whether a live patch covered its end."""
    walks: list[dict] = []
    for rec in trace.of("move"):
        if rec.get("by") != STACK_MOVER or trace.role(rec.get("g")) not in STACK_ROLES or not rec.get("ok"):
            continue
        snap = snapshot_before(trace, rec["t"])
        spot = (rec["x"], rec["y"])
        fire = snap is not None and any(dist2(spot, flame) < DODGE_REACH_YD for flame in live_flames(trace, snap))
        walks.append({"t": rec["t"], "g": rec["g"], "spot": spot, "fire": fire})
    return walks


def show_stack(trace: Trace) -> None:
    print("RANGED STACK")
    if not mine(trace):
        return
    walks = stack_walks(trace)
    if not walks:
        print("  no stack walks")
        return
    spans = phases(trace)
    by_span: dict[int, list[dict]] = collections.defaultdict(list)
    for walk in walks:
        span = phase_at(spans, walk["t"])
        if span is not None:
            by_span[id(span)].append(walk)
    for span in spans:
        inside = by_span.get(id(span))
        if not inside:
            continue
        spots = collections.Counter((round(w["spot"][0]), round(w["spot"][1])) for w in inside)
        bots = len({walk["g"] for walk in inside})
        onto = sum(1 for walk in inside if walk["fire"])
        top, top_n = spots.most_common(1)[0]
        label = ground_label(span) if span["kind"] == "ground" else "air"
        print(f"  {clock(span['t'])} {label:<9}  {len(inside)} walks by {bots} bots to "
              f"{len(spots)} spot(s), busiest ({top[0]}, {top[1]}) x{top_n}; onto a live patch {onto}")
    onto = sum(1 for walk in walks if walk["fire"])
    print(f"  whole pull: {onto} of {len(walks)} walks ended within {DODGE_REACH_YD:.0f} yd of a live patch")


def show_fire(trace: Trace) -> None:
    print("DEVOURING FLAME")
    if not mine(trace):
        return
    spans = phases(trace)
    taken: collections.Counter = collections.Counter()
    hits = 0
    for rec in trace.of("dmg"):
        if entry(trace, rec.get("s")) != NPC_DEVOURING_FLAME:
            continue
        role = trace.role(rec.get("d"))
        if role == "?":
            continue
        span = phase_at(spans, rec["t"])
        taken[(span["kind"] if span else "?", role)] += rec.get("a", 0)
        hits += 1
    if not hits:
        print("  no damage taken")
        return
    for kind in ("air", "ground", "?"):
        row = {role: amount for (k, role), amount in taken.items() if k == kind}
        if row:
            parts = ", ".join(f"{role} {amount // 1000}k" for role, amount in sorted(row.items()))
            print(f"  {kind:<6} {parts}")
    print(f"  {hits} hits on the raid")


def mechanic(trace: Trace, death: dict) -> str:
    killer = entry(trace, death.get("killer"))
    if killer == NPC_DEVOURING_FLAME:
        return "Devouring Flame"
    if killer in ADDS:
        return ADDS[killer]
    rewind = sorted(death.get("rewind") or [], key=lambda row: row[0])
    spell_id = rewind[-1][2] if rewind else 0
    spell = (trace.spells.get(spell_id) or f"spell {spell_id}") if spell_id else "melee"
    if killer == NPC_RAZORSCALE:
        return f"Razorscale {spell}"
    return f"{trace.name(death.get('killer'))} {spell}".strip()


def show_deaths(trace: Trace) -> None:
    print("DEATHS BY MECHANIC")
    if not mine(trace):
        return
    spans = phases(trace)
    counts: collections.Counter = collections.Counter()
    for death in combat_deaths(trace):
        span = phase_at(spans, death["t"])
        counts[(mechanic(trace, death), span["kind"] if span else "?")] += 1
    if not counts:
        print("  none")
    for (name, where), n in counts.most_common():
        print(f"  {n:3d}  {name} ({where})")


SECTIONS = (
    ("phases", "her air and ground phases, with her health at each change", show_phases),
    ("landings", "each landing's length, and how much of it the ranged walked and what they dealt", show_landings),
    ("melee", "melee seconds without a hit while she is chained, and breath steps before her breath", show_melee),
    ("stack", "where the stack mover sent ranged and healers, and how often onto a live patch", show_stack),
    ("fire", "Devouring Flame damage taken by role, air and ground", show_fire),
    ("deaths", "deaths by mechanic and phase", show_deaths),
)

SUMMARY = ("landings", "deaths")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

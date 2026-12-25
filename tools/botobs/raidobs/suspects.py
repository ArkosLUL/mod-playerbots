"""What went wrong without killing anyone, over all pulls of a boss at once.

Three failures leave no error and often no death: a bot under the floor, one two movers send back and
forth, and a note rewritten every tick.
"""
from __future__ import annotations

import math
from collections import defaultdict

from .encounter import encounter_of
from .trace import Trace, clock, first_deaths, roster_guids

EVENTS = frozenset({"snap", "move", "note", "death"})

CELL_YD = 4.0
DROP_YD = 5.0
DROP_MS = 1000
FALL_REACH_YD = 30.0
FALL_GAP_MS = 2000
STEEP_YD = 2.0
FLOWN = frozenset({"malygos"})

PACE_YD = 5.0
PACE_GAP_MS = 4000
PACE_TURNS = 6

CHURN_GAP_MS = 600
CHURN_FLIPS = 10

TITLES = {
    "floor": "Under the floor",
    "pacing": "Sent back and forth by two movers",
    "churn": "Notes rewritten every tick",
}
KINDS = tuple(TITLES)


def tracks_of(trace: Trace) -> dict[int, list]:
    """guid -> (t, x, y, z) of every living roster member from the pull on."""
    roster = roster_guids(trace)
    out = defaultdict(list)
    for snap in trace.of("snap"):
        if snap["t"] >= 0:
            for row in snap.get("u", []):
                if row[0] in roster and len(row) > 5 and row[5] > 0:
                    out[row[0]].append((snap["t"], row[1], row[2], row[3]))
    return out


def cell_of(row: tuple) -> tuple[int, int]:
    return round(row[1] / CELL_YD), round(row[2] / CELL_YD)


def usual_low(heights: list[float]) -> float | None:
    """The height a fifth of the bots, and at least three, have been at or below; None for fewer than three."""
    return sorted(heights)[max(2, len(heights) // 5)] if len(heights) > 2 else None


def floor_heights(tracks: dict[int, list]) -> dict[tuple[int, int], float]:
    """Per cell the raid's usual height there or one cell on, so a ledge counts at its lower side."""
    lowest: dict = defaultdict(dict)
    for guid, track in tracks.items():
        for row in track:
            held = lowest[cell_of(row)]
            held[guid] = min(row[3], held.get(guid, row[3]))
    usual = {cell: low for cell, held in lowest.items() if (low := usual_low(list(held.values()))) is not None}
    return {(x, y): min(usual[near] for dx in (-1, 0, 1) for dy in (-1, 0, 1) if (near := (x + dx, y + dy)) in usual)
            for x, y in usual}


def steep(high: tuple, low: tuple) -> bool:
    down = high[3] - low[3]
    return down >= STEEP_YD and down > math.hypot(low[1] - high[1], low[2] - high[2])


def fell(before: tuple | None, run: list[tuple]) -> bool:
    """Whether the bot dropped into this stretch, instead of taking the stairs or a portal down."""
    return before is not None and run[0][0] - before[0] <= FALL_GAP_MS \
        and before[3] - min(row[3] for row in run) >= DROP_YD \
        and math.hypot(run[0][1] - before[1], run[0][2] - before[2]) <= FALL_REACH_YD \
        and any(steep(high, low) for high, low in zip([before, *run], run))


def below_floor(trace: Trace) -> list[dict]:
    """Stretches a bot spent well under where the raid stands, after it fell there.

    Where at least three bots have been, the floor is their usual height. Anywhere else, past a ledge
    for one, it is the lowest such height of the whole pull.
    """
    tracks = tracks_of(trace)
    floor = floor_heights(tracks)
    if not floor:
        return []
    bottom = min(floor.values())
    dead_at = first_deaths(trace)
    found = []
    for guid, track in tracks.items():
        above: tuple | None = None
        run: list = []
        for row in [*track, None]:
            if row and row[3] < floor.get(cell_of(row), bottom) - DROP_YD:
                run.append(row)
                continue
            if run and fell(above, run):
                died = guid in dead_at and 0 <= dead_at[guid] - run[-1][0] <= DROP_MS
                if died or run[-1][0] - run[0][0] >= DROP_MS:
                    found.append({"guid": guid, "start": run[0][0], "ms": run[-1][0] - run[0][0],
                                  "z": min(row[3] for row in run), "died": died})
            run = []
            above = row
    return found


def pacing(trace: Trace) -> list[dict]:
    """Stretches in which two movers took turns, each sending the bot away from the other's goal."""
    moves = defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok") and rec["t"] >= 0 and rec.get("by") and "x" in rec:
            held = moves[rec.get("g")]
            if held and held[-1]["by"] == rec["by"]:
                held[-1] = rec
            else:
                held.append(rec)
    found = []
    for guid, orders in moves.items():
        run = orders[:1]
        for rec in [*orders[1:], None]:
            last = run[-1]
            if rec and rec["t"] - last["t"] <= PACE_GAP_MS and (len(run) < 2 or rec["by"] == run[-2]["by"]) \
                    and math.hypot(rec["x"] - last["x"], rec["y"] - last["y"]) >= PACE_YD:
                run.append(rec)
                continue
            if len(run) > PACE_TURNS:
                found.append({"guid": guid, "start": run[0]["t"], "ms": run[-1]["t"] - run[0]["t"],
                              "turns": len(run) - 1, "by": tuple(sorted({run[0]["by"], run[1]["by"]}))})
            run = [last, rec] if rec and rec["t"] - last["t"] <= PACE_GAP_MS else [rec]
    return found


def churn(trace: Trace) -> list[dict]:
    """Notes that keep flipping between a few values, tick after tick."""
    held: dict = {}
    found = []

    def close(guid, key, run):
        if len(run) > CHURN_FLIPS and len({text for _, text in run}) <= 3:
            found.append({"guid": guid, "key": key, "start": run[0][0], "flips": len(run) - 1,
                          "values": tuple(sorted({text for _, text in run}))})

    for rec in trace.of("note"):
        name = rec.get("g"), rec.get("k")
        run = held.setdefault(name, [])
        if run and (rec["t"] - run[-1][0] > CHURN_GAP_MS or rec.get("txt") == run[-1][1]):
            close(*name, run)
            run.clear()
        run.append((rec["t"], str(rec.get("txt"))))
    for name, run in held.items():
        close(*name, run)
    return found


def suspects(trace: Trace) -> dict:
    """One pull reduced to what `merge` needs, so the trace can be dropped."""
    rows = []

    def add(kind: str, what: str, guid: int, start: int, size: int, detail: str) -> None:
        rows.append({"kind": kind, "what": what, "who": f"{trace.name(guid)} ({trace.role(guid)})", "start": start,
                     "size": size, "detail": detail})

    boss = encounter_of(trace)
    for window in below_floor(trace) if boss not in FLOWN else ():
        add("floor", "died there" if window["died"] else "came back up", window["guid"], window["start"],
            window["ms"], f"{window['ms'] / 1000:.0f}s down to z {window['z']:.0f}")
    for window in pacing(trace):
        add("pacing", " <-> ".join(window["by"]), window["guid"], window["start"], window["turns"],
            f"{window['turns']} turns in {window['ms'] / 1000:.0f}s")
    for window in churn(trace):
        add("churn", window["key"], window["guid"], window["start"], window["flips"],
            f"{window['flips']} flips between {' / '.join(text or '(empty)' for text in window['values'])}")
    return {"name": trace.path.name, "boss": boss, "rows": rows}


def merge(pulls: list[dict]) -> list[dict]:
    """The findings of several pulls of one boss, one per cause, the most common first inside each kind."""
    groups = defaultdict(list)
    for pull in pulls:
        for row in pull["rows"]:
            groups[row["kind"], row["what"]].append((pull["name"], row))
    found = []
    for (kind, what), rows in groups.items():
        name, worst = max(rows, key=lambda held: held[1]["size"])
        found.append({"kind": kind, "what": what, "pulls": len({pull for pull, _ in rows}), "count": len(rows),
                      "worst": f"{worst['who']} {clock(worst['start'])}, {worst['detail']}, `{name}`"})
    return sorted(found, key=lambda row: (KINDS.index(row["kind"]), -row["pulls"], -row["count"], row["what"]))


def render(found: list[dict], pulls: int, shown: int = 6) -> str:
    if not found:
        return f"Nothing in {pulls} pull(s)."
    lines = []
    for kind in KINDS:
        rows = [row for row in found if row["kind"] == kind]
        if not rows:
            continue
        lines.append(f"**{TITLES[kind]}**\n")
        for row in rows[:shown]:
            lines.append(f"- {row['what']}: {row['count']}x in {row['pulls']}/{pulls} pulls; worst {row['worst']}")
        if len(rows) > shown:
            lines.append(f"- {len(rows) - shown} more")
        lines.append("")
    return "\n".join(lines).rstrip()

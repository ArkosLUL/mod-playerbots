#!/usr/bin/env python3
"""Score a Sartharion pull from a RaidObs trace: waves, corridors, drag, off-tank, realm, targets, windows.

    sartharion.py <file>               every section
    sartharion.py <file> --waves       tsunami waves by side, how many bots each pattern could reach
    sartharion.py <file> --corridor    the profile and hold each bot was sorted into
    sartharion.py <file> --drag        the main tank's south drag, step by step, and when it latched
    sartharion.py <file> --offtank     which drake set the off-tank's anchor, spot or corridor
    sartharion.py <file> --realm       the portal squad and why each member entered or stayed out
    sartharion.py <file> --targets     where the resolver sent the damage dealers, by branch
    sartharion.py <file> --windows     burst and tank cooldown latches, the opener's holds
    sartharion.py <file> --defensives  the tanks' buttons and calls to a human tank
    sartharion.py <file> --portal      realm visits, bots left shifted at the exit, walks that never got in
    sartharion.py <file> --loose       every stretch Sartharion spent off a tank, and the tank death before it
    sartharion.py <file> --deaths      every death with its killer
    sartharion.py <file> --summary     the banner, windows, loose stretches and deaths

What the generic views miss here, and what this reads instead:

- **A wave reaches the trace only as a `haz` row**, one per tsunami, from the tracker bot: it never
  enters combat, so the watch list skips it.
- **`sartharion.wave` and `.corridor` are per bot against its own X**, so bots disagree legitimately;
  two of one group on different holds at once is the split that wipes the raid.
- **The three latches restate on every tick**, so each trace opens on their value: a latch's first
  `1` is when it opened.
- **A realm visit is the bot's own Twilight Shift 57620 span**, not its `sartharion.realm` note: the
  note is the decision to go, and a bot that walks to a portal it cannot use keeps deciding.
- **Who Sartharion is on comes from his snapshot row's target**: no probe says it, and a stretch off a
  tank is when his breath and cleave turn on the raid.
"""
from __future__ import annotations

import collections
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import obsidian_sanctum as os_common  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths  # noqa: E402

ENCOUNTER = "sartharion"
SARTHARION_ENTRY = 28860
SPELL_TSUNAMI_AURA = 57492
SPELL_TWILIGHT_SHIFT = 57620
SPELL_TWILIGHT_SHIFT_DOT = 57874
ENTER_ACTION = "sartharion enter twilight portal"
EXIT_ACTION = "sartharion exit twilight portal"
PORTAL_WAIT_MS = 3000
LOOSE_MIN_MS = 1000
TANK_DEATH_LEAD_MS = 5000
SNAP_TARGET = 7
NAMED_VICTIMS = 4

WAVE_KEY = "sartharion.wave"
CORRIDOR_KEY = "sartharion.corridor"
OFFTANK_KEY = "sartharion.offtank"
TARGET_KEY = "sartharion.target"
DEFENSIVE_KEY = "sartharion.defensive"
OT_DEFENSIVE_KEY = "sartharion.otdefensive"
HUMAN_CALL_KEY = "sartharion.humancall"
DRAG_KEY = "sartharion.drag"
REALM_KEY = "sartharion.realm"
DRAG_DONE_KEY = "sartharion.dragdone"
BURST_KEY = "sartharion.burstwindow"
TANK_WINDOW_KEY = "sartharion.tankcdwindow"
SQUAD_KEY = "sartharion.portalsquad"

PROBE_KEYS = (WAVE_KEY, CORRIDOR_KEY, OFFTANK_KEY, TARGET_KEY, DEFENSIVE_KEY, DRAG_KEY, REALM_KEY,
              DRAG_DONE_KEY, BURST_KEY, TANK_WINDOW_KEY, SQUAD_KEY, os_common.OPENER_KEY)


def live(trace: Trace) -> bool:
    return os_common.is_pull(trace, ENCOUNTER)


def wave_rows(trace: Trace) -> collections.Counter:
    return collections.Counter(rec.get("side", "?") for rec in trace.of("haz")
                               if rec.get("sp") == SPELL_TSUNAMI_AURA and rec.get("shape") == "wave")


def drag_steps(trace: Trace) -> list[tuple[int, str]]:
    steps = []
    for spans in os_common.values_by_bot(trace, DRAG_KEY).values():
        steps.extend((start, value) for value, start, _ in spans)
    return sorted(steps)


def realm_visits(trace: Trace) -> dict[int, list[dict]]:
    """Per bot, each Twilight Shift span as `in`, `out` and `exit`, its first walk to the exit portal.
    A bot still shifted at the end closes there."""
    visits: dict[int, list[dict]] = collections.defaultdict(list)
    open_visits: dict[int, dict] = {}
    for rec in trace.records:
        event = rec.get("e")
        if event == "aura" and rec.get("sp") == SPELL_TWILIGHT_SHIFT:
            guid = rec.get("d")
            if rec.get("r"):
                visit = open_visits.pop(guid, None)
                if visit is not None:
                    visit["out"] = rec["t"]
                    visits[guid].append(visit)
            elif guid not in open_visits:
                open_visits[guid] = {"in": rec["t"], "out": None, "exit": None}
        elif event == "move" and rec.get("by") == EXIT_ACTION:
            visit = open_visits.get(rec.get("g"))
            if visit is not None and visit["exit"] is None:
                visit["exit"] = rec["t"]
    end = os_common.pull_end(trace)
    for guid, visit in open_visits.items():
        visit["out"] = end
        visits[guid].append(visit)
    return dict(visits)


def exit_wait(visit: dict) -> int:
    return visit["out"] - visit["exit"] if visit["exit"] is not None else 0


def entry_walks(trace: Trace) -> list[tuple[int, int, int | None]]:
    """(guid, first walk to the entry portal, shift) per try; the shift is None when the bot never got
    in before its realm call turned or the pull ended."""
    walks: list[tuple[int, int, int | None]] = []
    pending: dict[int, int] = {}
    shifted: set[int] = set()
    for rec in trace.records:
        event = rec.get("e")
        if event == "aura" and rec.get("sp") == SPELL_TWILIGHT_SHIFT:
            guid = rec.get("d")
            if rec.get("r"):
                shifted.discard(guid)
                continue
            shifted.add(guid)
            if guid in pending:
                walks.append((guid, pending.pop(guid), rec["t"]))
        elif event == "move" and rec.get("by") == ENTER_ACTION and rec.get("g") not in shifted:
            pending.setdefault(rec.get("g"), rec["t"])
        elif event == "note" and rec.get("k") == REALM_KEY and rec.get("txt") != "enter" and rec.get("g") in pending:
            walks.append((rec["g"], pending.pop(rec["g"]), None))
    walks.extend((guid, start, None) for guid, start in pending.items())
    return sorted(walks, key=lambda walk: walk[1])


def sartharion_guid(trace: Trace) -> int | None:
    return next((guid for guid, entry in trace.entries.items() if entry == SARTHARION_ENTRY), None)


def loose_spans(trace: Trace) -> list[tuple[int, int, list[int]]]:
    """(from, to, victims) per stretch of at least LOOSE_MIN_MS with Sartharion's snapshot target not a
    tank, victims in the order he took them. A snapshot without his row leaves the stretch open."""
    boss = sartharion_guid(trace)
    if boss is None:
        return []
    spans: list[tuple[int, int, list[int]]] = []
    start = None
    last = None
    victims: list[int] = []
    for snap in trace.of("snap"):
        when = snap.get("t", 0)
        row = next((row for row in snap.get("u", []) if row and row[0] == boss and len(row) > SNAP_TARGET), None)
        if when < 0 or row is None:
            continue
        last = when
        victim = row[SNAP_TARGET]
        if trace.role(victim) == "tank":
            if start is not None and when - start >= LOOSE_MIN_MS:
                spans.append((start, when, victims))
            start = None
            continue
        if start is None:
            start, victims = when, []
        if victim and victim not in victims:
            victims.append(victim)
    if start is not None and last is not None and last - start >= LOOSE_MIN_MS:
        spans.append((start, last, victims))
    return spans


def show_banner(trace: Trace) -> None:
    os_common.show_banner(trace, ENCOUNTER, "Sartharion", PROBE_KEYS)


def show_waves(trace: Trace) -> None:
    if not live(trace):
        return
    sides = wave_rows(trace)
    print("waves: " + (", ".join(f"{side} {count}" for side, count in sorted(sides.items())) if sides
                       else "no tsunami haz row"))
    os_common.show_tally(trace, WAVE_KEY, "bots a pattern could reach")


def show_corridor(trace: Trace) -> None:
    if live(trace):
        os_common.show_tally(trace, CORRIDOR_KEY, "corridor holds")


def show_drag(trace: Trace) -> None:
    if not live(trace):
        return
    steps = drag_steps(trace)
    print("drag: " + (" -> ".join(f"{value} {clock(when)}" for when, value in steps) if steps else "no drag note"))
    done = os_common.latch_first(trace, DRAG_DONE_KEY)
    print(f"drag latched: {clock(done)}" if done is not None else "drag latched: never")


def show_offtank(trace: Trace) -> None:
    if live(trace):
        os_common.show_tally(trace, OFFTANK_KEY, "off-tank anchors")


def show_realm(trace: Trace) -> None:
    if not live(trace):
        return
    squad = os_common.members_of(trace, SQUAD_KEY)
    print(f"portal squad: {len(squad)}" + (": " + ", ".join(trace.name(guid) for guid in squad) if squad else ""))
    os_common.show_tally(trace, REALM_KEY, "realm calls")


def show_targets(trace: Trace) -> None:
    if live(trace):
        os_common.show_targets(trace, TARGET_KEY)


def show_windows(trace: Trace) -> None:
    if not live(trace):
        return
    for key, label in ((BURST_KEY, "burst window"), (TANK_WINDOW_KEY, "main tank cooldown window")):
        opened = os_common.latch_first(trace, key)
        print(f"{label}: " + (f"open at {clock(opened)}" if opened is not None else "never opened"))
    os_common.show_opener(trace)


def show_defensives(trace: Trace) -> None:
    if not live(trace):
        return
    os_common.show_tally(trace, DEFENSIVE_KEY, "main tank buttons")
    os_common.show_tally(trace, OT_DEFENSIVE_KEY, "off-tank buttons")
    os_common.show_tally(trace, HUMAN_CALL_KEY, "calls to a human tank")


def show_portal(trace: Trace) -> None:
    if not live(trace):
        return
    visits = realm_visits(trace)
    if not visits:
        print("realm: no Twilight Shift aura row")
        return
    every = [visit for spans in visits.values() for visit in spans]
    damage = sum(rec.get("a", 0) for rec in trace.of("dmg") if rec.get("sp") == SPELL_TWILIGHT_SHIFT_DOT)
    print(f"realm: {len(every)} visit(s) by {len(visits)} bot(s), {clock(min(v['in'] for v in every))} to "
          f"{clock(max(v['out'] for v in every))}, Twilight Shift damage {damage // 1000}k")
    stuck = sorted(((exit_wait(visit), guid, visit) for guid, spans in visits.items() for visit in spans
                    if exit_wait(visit) > PORTAL_WAIT_MS), key=lambda row: (-row[0], trace.name(row[1])))
    print(f"shifted over {PORTAL_WAIT_MS // 1000} s after walking to the exit: {len(stuck)} visit(s), "
          f"{sum(wait for wait, _, _ in stuck) / 1000:.0f} s in all")
    for wait, guid, visit in stuck:
        print(f"  {trace.name(guid)} ({trace.role(guid)}) in {clock(visit['in'])} out {clock(visit['out'])}, "
              f"{wait / 1000:.1f} s at the exit")
    slow = [walk for walk in entry_walks(trace) if walk[2] is None or walk[2] - walk[1] > PORTAL_WAIT_MS]
    print(f"walks to the entry over {PORTAL_WAIT_MS // 1000} s or never in: {len(slow)}")
    for guid, start, got in slow:
        print(f"  {trace.name(guid)} ({trace.role(guid)}) from {clock(start)}, "
              + (f"in at {clock(got)}" if got is not None else "never in"))


def show_loose(trace: Trace) -> None:
    if not live(trace):
        return
    spans = loose_spans(trace)
    if not spans:
        print("Sartharion off a tank: never" if sartharion_guid(trace) else "Sartharion off a tank: no unit row for him")
        return
    print(f"Sartharion off a tank: {len(spans)} stretch(es) of {LOOSE_MIN_MS // 1000} s or more, "
          f"{sum(end - start for start, end, _ in spans) / 1000:.0f} s in all")
    tank_deaths = [death for death in combat_deaths(trace) if trace.role(death.get("g")) == "tank"]
    for start, end, victims in spans:
        before = [death for death in tank_deaths if 0 <= start - death["t"] <= TANK_DEATH_LEAD_MS]
        cause = f" after {trace.name(before[-1]['g'])} died at {clock(before[-1]['t'])}" if before else ""
        named = ", ".join(trace.name(victim) for victim in victims[:NAMED_VICTIMS])
        more = f" +{len(victims) - NAMED_VICTIMS}" if len(victims) > NAMED_VICTIMS else ""
        print(f"  {clock(start)}-{clock(end)}{cause}: {named or 'nobody'}{more}")


def show_deaths(trace: Trace) -> None:
    if live(trace):
        os_common.show_deaths(trace)


SECTIONS = (
    ("waves", "tsunami waves by side, how many bots each pattern could reach", show_waves),
    ("corridor", "the profile and hold each bot was sorted into", show_corridor),
    ("drag", "the main tank's south drag, step by step, and when it latched", show_drag),
    ("offtank", "which drake set the off-tank's anchor, spot or corridor", show_offtank),
    ("realm", "the portal squad and why each member entered or stayed out", show_realm),
    ("targets", "where the resolver sent the damage dealers, by branch", show_targets),
    ("windows", "burst and tank cooldown latches, the opener's holds", show_windows),
    ("defensives", "the tanks' buttons and calls to a human tank", show_defensives),
    ("portal", "realm visits, bots left shifted at the exit, walks that never got in", show_portal),
    ("loose", "every stretch Sartharion spent off a tank, and the tank death before it", show_loose),
    ("deaths", "every death with its killer", show_deaths),
)


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, ("windows", "loose", "deaths"))


if __name__ == "__main__":
    sys.exit(main())

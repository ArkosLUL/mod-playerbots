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
    sartharion.py <file> --deaths      every death with its killer
    sartharion.py <file> --summary     the banner, windows and deaths

What the generic views miss here, and what this reads instead:

- **A wave reaches the trace only as a `haz` row**, one per tsunami, from the tracker bot: it never
  enters combat, so the watch list skips it.
- **`sartharion.wave` and `.corridor` are per bot against its own X**, so bots disagree legitimately;
  two of one group on different holds at once is the split that wipes the raid.
- **The three latches restate on every tick**, so each trace opens on their value: a latch's first
  `1` is when it opened.
"""
from __future__ import annotations

import collections
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import obsidian_sanctum as os_common  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock  # noqa: E402

ENCOUNTER = "sartharion"
SPELL_TSUNAMI_AURA = 57492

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
    ("deaths", "every death with its killer", show_deaths),
)


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, ("windows", "deaths"))


if __name__ == "__main__":
    sys.exit(main())

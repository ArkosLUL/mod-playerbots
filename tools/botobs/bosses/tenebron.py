#!/usr/bin/env python3
"""Score a solo Tenebron pull from a RaidObs trace: targets, opener, defensives, deaths.

    tenebron.py <file>               every section
    tenebron.py <file> --targets     where the resolver sent the damage dealers: skull, whelp or drake
    tenebron.py <file> --opener      each damage dealer's opener hold or release
    tenebron.py <file> --defensives  the tanks' buttons under 40% and calls to a human tank
    tenebron.py <file> --deaths      every death with its killer
    tenebron.py <file> --summary     the banner and deaths

What the generic views miss here, and what this reads instead:

- **Nobody enters his portal**, by design: a realm note on this pull would be a bug.
- **His whelps hatch into phase 1** from eggs nobody kills, so a `whelp` pick is the intended branch.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import obsidian_sanctum as os_common  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

ENCOUNTER = "tenebron"
TARGET_KEY = "tenebron.target"
DEFENSIVE_KEY = "tenebron.defensive"

PROBE_KEYS = (TARGET_KEY, os_common.OPENER_KEY)


def live(trace: Trace) -> bool:
    return os_common.is_pull(trace, ENCOUNTER)


def show_banner(trace: Trace) -> None:
    os_common.show_banner(trace, ENCOUNTER, "solo Tenebron", PROBE_KEYS)


def show_targets(trace: Trace) -> None:
    if live(trace):
        os_common.show_targets(trace, TARGET_KEY)


def show_opener(trace: Trace) -> None:
    if live(trace):
        os_common.show_opener(trace)


def show_defensives(trace: Trace) -> None:
    if live(trace):
        os_common.show_tally(trace, DEFENSIVE_KEY, "tank buttons")


def show_deaths(trace: Trace) -> None:
    if live(trace):
        os_common.show_deaths(trace)


SECTIONS = (
    ("targets", "where the resolver sent the damage dealers: skull, whelp or drake", show_targets),
    ("opener", "each damage dealer's opener hold or release", show_opener),
    ("defensives", "the tanks' buttons under 40%% and calls to a human tank", show_defensives),
    ("deaths", "every death with its killer", show_deaths),
)


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, ("deaths",))


if __name__ == "__main__":
    sys.exit(main())

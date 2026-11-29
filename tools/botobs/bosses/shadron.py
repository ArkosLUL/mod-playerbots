#!/usr/bin/env python3
"""Score a solo Shadron pull from a RaidObs trace: realm squad, burst hold, targets, defensives, deaths.

    shadron.py <file>               every section
    shadron.py <file> --realm       the portal squad and why each member entered or stayed out
    shadron.py <file> --burst       when the burst window was held for Gift of Twilight
    shadron.py <file> --targets     where the resolver sent the damage dealers: skull, disciple or drake
    shadron.py <file> --opener      each damage dealer's opener hold or release
    shadron.py <file> --defensives  the tanks' buttons under 40% and calls to a human tank
    shadron.py <file> --deaths      every death with its killer
    shadron.py <file> --summary     the banner, realm and deaths

What the generic views miss here, and what this reads instead:

- **He is immune while Gift of Twilight 57835 is up**, until the squad kills his disciple in the
  realm: a pull with no `enter` realm call cannot end in a kill.
- **`shadron.burst` is per bot**, written whenever a bot asks the burst window: `held` while he is
  immune, `open` otherwise.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import obsidian_sanctum as os_common  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

ENCOUNTER = "shadron"
TARGET_KEY = "shadron.target"
REALM_KEY = "shadron.realm"
SQUAD_KEY = "shadron.squad"
BURST_KEY = "shadron.burst"
DEFENSIVE_KEY = "shadron.defensive"

PROBE_KEYS = (TARGET_KEY, REALM_KEY, SQUAD_KEY, os_common.OPENER_KEY)


def live(trace: Trace) -> bool:
    return os_common.is_pull(trace, ENCOUNTER)


def show_banner(trace: Trace) -> None:
    os_common.show_banner(trace, ENCOUNTER, "solo Shadron", PROBE_KEYS)


def show_realm(trace: Trace) -> None:
    if not live(trace):
        return
    squad = os_common.members_of(trace, SQUAD_KEY)
    print(f"portal squad: {len(squad)}" + (": " + ", ".join(trace.name(guid) for guid in squad) if squad else ""))
    os_common.show_tally(trace, REALM_KEY, "realm calls")


def show_burst(trace: Trace) -> None:
    if live(trace):
        os_common.show_tally(trace, BURST_KEY, "burst window")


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
    ("realm", "the portal squad and why each member entered or stayed out", show_realm),
    ("burst", "when the burst window was held for Gift of Twilight", show_burst),
    ("targets", "where the resolver sent the damage dealers: skull, disciple or drake", show_targets),
    ("opener", "each damage dealer's opener hold or release", show_opener),
    ("defensives", "the tanks' buttons under 40% and calls to a human tank", show_defensives),
    ("deaths", "every death with its killer", show_deaths),
)


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, ("realm", "deaths"))


if __name__ == "__main__":
    sys.exit(main())

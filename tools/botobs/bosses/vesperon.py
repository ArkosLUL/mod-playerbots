#!/usr/bin/env python3
"""Score a solo Vesperon pull from a RaidObs trace: realm squad, targets, defensives, deaths.

    vesperon.py <file>               every section
    vesperon.py <file> --realm       the portal squad and why each member entered or stayed out
    vesperon.py <file> --targets     where the resolver sent the damage dealers: skull, disciple or drake
    vesperon.py <file> --opener      each damage dealer's opener hold or release
    vesperon.py <file> --defensives  the tanks' buttons under 40% and calls to a human tank
    vesperon.py <file> --deaths      every death with its killer
    vesperon.py <file> --summary     the banner, realm and deaths

What the generic views miss here, and what this reads instead:

- **Twilight Torment 57935 hurts whoever deals damage** until the squad kills his disciple in the
  realm, so platform deaths while it is up read as the squad being late, not as tanking.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import obsidian_sanctum as os_common  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

ENCOUNTER = "vesperon"
TARGET_KEY = "vesperon.target"
REALM_KEY = "vesperon.realm"
SQUAD_KEY = "vesperon.squad"
DEFENSIVE_KEY = "vesperon.defensive"

PROBE_KEYS = (TARGET_KEY, REALM_KEY, SQUAD_KEY, os_common.OPENER_KEY)


def live(trace: Trace) -> bool:
    return os_common.is_pull(trace, ENCOUNTER)


def show_banner(trace: Trace) -> None:
    os_common.show_banner(trace, ENCOUNTER, "solo Vesperon", PROBE_KEYS)


def show_realm(trace: Trace) -> None:
    if not live(trace):
        return
    squad = os_common.members_of(trace, SQUAD_KEY)
    print(f"portal squad: {len(squad)}" + (": " + ", ".join(trace.name(guid) for guid in squad) if squad else ""))
    os_common.show_tally(trace, REALM_KEY, "realm calls")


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
    ("targets", "where the resolver sent the damage dealers: skull, disciple or drake", show_targets),
    ("opener", "each damage dealer's opener hold or release", show_opener),
    ("defensives", "the tanks' buttons under 40% and calls to a human tank", show_defensives),
    ("deaths", "every death with its killer", show_deaths),
)


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, ("realm", "deaths"))


if __name__ == "__main__":
    sys.exit(main())

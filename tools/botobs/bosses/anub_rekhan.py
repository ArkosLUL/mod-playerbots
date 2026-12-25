#!/usr/bin/env python3
"""Read an Anub'Rekhan pull from a RaidObs trace: phases, tanks, what killed the raid.

    anub_rekhan.py <file>            every section
    anub_rekhan.py <file> --phases   normal, Locust Swarm
    anub_rekhan.py <file> --tanks    who held the boss, anyone but a tank by name
    anub_rekhan.py <file> --deaths   what killed the raid and when, by phase
    anub_rekhan.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **The keys say `rekhan`**, since `anub` is Anub'arak's in the Trial of the Crusader.
- **`rekhan.phase` 2 is the Locust Swarm on him**, not the 3 s before it in which the raid already walks to
  the middle.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "anub-rekhan"
TITLE = "Anub'Rekhan"
PHASE_KEY = "rekhan.phase"
PHASES = {"1": "normal", "2": "Locust Swarm"}
HOLDER_KEY = "rekhan.holder"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

#!/usr/bin/env python3
"""Read a Gothik the Harvester pull from a RaidObs trace: phases, tanks, what killed the raid.

    gothik_the_harvester.py <file>            every section
    gothik_the_harvester.py <file> --phases   waves, Gothik down
    gothik_the_harvester.py <file> --tanks    who held the boss, anyone but a tank by name
    gothik_the_harvester.py <file> --deaths   what killed the raid and when, by phase
    gothik_the_harvester.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **`gothik.phase` 1 is the waves**, with him on his balcony and on nobody. In 2 he fights, and
  changes sides every 20 s.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "gothik-the-harvester"
TITLE = "Gothik the Harvester"
PHASE_KEY = "gothik.phase"
PHASES = {"1": "waves", "2": "Gothik down"}
HOLDER_KEY = "gothik.holder"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

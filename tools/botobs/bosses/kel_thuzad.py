#!/usr/bin/env python3
"""Read a Kel'Thuzad pull from a RaidObs trace: phases, tanks, what killed the raid.

    kel_thuzad.py <file>            every section
    kel_thuzad.py <file> --phases   adds, fight, Guardians, below 45%
    kel_thuzad.py <file> --tanks    who held the boss, anyone but a tank by name
    kel_thuzad.py <file> --deaths   what killed the raid and when, by phase
    kel_thuzad.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **`kel.phase` 1 is 228 s of adds**, with him in the middle, out of reach and on nobody.
- **3 is a health band**: at 45% the Guardians of Icecrown start to come.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "kel-thuzad"
TITLE = "Kel'Thuzad"
PHASE_KEY = "kel.phase"
PHASES = {"1": "adds", "2": "fight", "3": "Guardians, below 45%"}
HOLDER_KEY = "kel.holder"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

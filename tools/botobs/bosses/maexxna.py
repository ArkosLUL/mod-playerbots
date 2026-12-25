#!/usr/bin/env python3
"""Read a Maexxna pull from a RaidObs trace: phases, tanks, what killed the raid.

    maexxna.py <file>            every section
    maexxna.py <file> --phases   above 30%, Frenzy, below 30%
    maexxna.py <file> --tanks    who held the boss, anyone but a tank by name
    maexxna.py <file> --deaths   what killed the raid and when, by phase
    maexxna.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **`maexxna.phase` is a health band**, the one under which she casts her Frenzy.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "maexxna"
TITLE = "Maexxna"
PHASE_KEY = "maexxna.phase"
PHASES = {"1": "above 30%", "2": "Frenzy, below 30%"}
HOLDER_KEY = "maexxna.holder"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

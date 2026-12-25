#!/usr/bin/env python3
"""Read a Thaddius pull from a RaidObs trace: phases, tanks, what killed the raid.

    thaddius.py <file>            every section
    thaddius.py <file> --phases   Stalagg and Feugen, transition, Thaddius
    thaddius.py <file> --tanks    who held the boss, Stalagg and Feugen, anyone but a tank by name
    thaddius.py <file> --deaths   what killed the raid and when, by phase
    thaddius.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **`thaddius.holder` starts with him.** Who had Stalagg and Feugen comes off the snapshots.
- **His berserk runs from his own activation**, 6 min, and not from the pull.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "thaddius"
TITLE = "Thaddius"
PHASE_KEY = "thaddius.phase"
PHASES = {"1": "Stalagg and Feugen", "2": "transition", "3": "Thaddius"}
HOLDER_KEY = "thaddius.holder"
SEEN = ((15929, "Stalagg"), (15930, "Feugen"))
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),), creatures=SEEN)
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

#!/usr/bin/env python3
"""Read a Gluth pull from a RaidObs trace: phases, tanks, what killed the raid.

    gluth.py <file>            every section
    gluth.py <file> --phases   fight, Decimate cast
    gluth.py <file> --tanks    who held the boss, anyone but a tank by name
    gluth.py <file> --deaths   what killed the raid and when, by phase
    gluth.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **`gluth.phase` 2 is the Decimate cast alone**, about a second. The Zombie Chow it weakens reach the
  tanks well after it.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "gluth"
TITLE = "Gluth"
PHASE_KEY = "gluth.phase"
PHASES = {"1": "fight", "2": "Decimate cast"}
HOLDER_KEY = "gluth.holder"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

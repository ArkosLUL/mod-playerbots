#!/usr/bin/env python3
"""Read an Instructor Razuvious pull from a RaidObs trace: tanks, what killed the raid.

    instructor_razuvious.py <file>            every section
    instructor_razuvious.py <file> --phases   says the fight has one phase
    instructor_razuvious.py <file> --tanks    who held the boss, anyone but a tank by name
    instructor_razuvious.py <file> --deaths   what killed the raid and when
    instructor_razuvious.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **`razuvious.holder` should be an Understudy**, a creature a bot controls. Every player on it is named
  below, tanks aside.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "instructor-razuvious"
TITLE = "Instructor Razuvious"
HOLDER_KEY = "razuvious.holder"
READER = Reader(ENCOUNTER, TITLE, holders=((HOLDER_KEY, TITLE),))
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

#!/usr/bin/env python3
"""Read a Loatheb pull from a RaidObs trace: tanks, what killed the raid.

    loatheb.py <file>            every section
    loatheb.py <file> --phases   says the fight has one phase
    loatheb.py <file> --tanks    who held the boss, anyone but a tank by name
    loatheb.py <file> --deaths   what killed the raid and when
    loatheb.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **`loatheb.holder` is his victim.** Nothing in the fight resets his threat, so any change is a tank that
  died or was overtaken.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "loatheb"
TITLE = "Loatheb"
HOLDER_KEY = "loatheb.holder"
READER = Reader(ENCOUNTER, TITLE, holders=((HOLDER_KEY, TITLE),))
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

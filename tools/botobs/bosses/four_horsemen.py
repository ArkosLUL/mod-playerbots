#!/usr/bin/env python3
"""Read a Four Horsemen pull from a RaidObs trace: tanks, what killed the raid.

    four_horsemen.py <file>            every section
    four_horsemen.py <file> --phases   says the fight has one phase
    four_horsemen.py <file> --tanks    who held each of the four, anyone but a tank by name
    four_horsemen.py <file> --deaths   what killed the raid and when
    four_horsemen.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **Only Zeliek and Blaumeux have a holder probe**, the two the bots' own rows look up. A bot in a corner
  holds each, so a player who is no tank is right there. Thane and Baron come off the snapshots.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "four-horsemen"
TITLE = "Four Horsemen"
ZELIEK_KEY = "horsemen.zeliek"
BLAUMEUX_KEY = "horsemen.blaumeux"
HOLDERS = ((ZELIEK_KEY, "Sir Zeliek"), (BLAUMEUX_KEY, "Lady Blaumeux"))
SEEN = ((16064, "Thane Korth'azz"), (30549, "Baron Rivendare"))
READER = Reader(ENCOUNTER, TITLE, holders=HOLDERS, creatures=SEEN)
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

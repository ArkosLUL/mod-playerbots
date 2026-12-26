#!/usr/bin/env python3
"""Read a Grobbulus pull from a RaidObs trace: tanks, what killed the raid.

    grobbulus.py <file>            every section
    grobbulus.py <file> --phases   says the fight has one phase
    grobbulus.py <file> --tanks    who held the boss, anyone but a tank by name
    grobbulus.py <file> --deaths   what killed the raid and when
    grobbulus.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **`grobbulus.holder` is his victim**, read by every bot that looks for a Mutating Injection.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "grobbulus"
TITLE = "Grobbulus"
HOLDER_KEY = "grobbulus.holder"
READER = Reader(ENCOUNTER, TITLE, holders=((HOLDER_KEY, TITLE),))
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

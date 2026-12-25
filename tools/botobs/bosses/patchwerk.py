#!/usr/bin/env python3
"""Read a Patchwerk pull from a RaidObs trace: tanks, what killed the raid.

    patchwerk.py <file>            every section
    patchwerk.py <file> --phases   says the fight has one phase
    patchwerk.py <file> --tanks    who held the boss, anyone but a tank by name
    patchwerk.py <file> --deaths   what killed the raid and when
    patchwerk.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **He has no probe**, since no row of ours runs on him: who held him comes off the snapshots,
  four a second.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "patchwerk"
TITLE = "Patchwerk"
SEEN = ((16028, "Patchwerk"),)
READER = Reader(ENCOUNTER, TITLE, creatures=SEEN)
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

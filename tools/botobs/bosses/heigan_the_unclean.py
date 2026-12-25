#!/usr/bin/env python3
"""Read a Heigan the Unclean pull from a RaidObs trace: phases, tanks, what killed the raid.

    heigan_the_unclean.py <file>            every section
    heigan_the_unclean.py <file> --phases   slow dance, fast dance
    heigan_the_unclean.py <file> --tanks    who held the boss, anyone but a tank by name
    heigan_the_unclean.py <file> --deaths   what killed the raid and when, by phase
    heigan_the_unclean.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **`heigan.phase` is the dance the raid's own clock runs on**: 90 s slow with him in the arena, 45 s fast
  with him on his platform. He is on nobody in the fast one.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "heigan-the-unclean"
TITLE = "Heigan the Unclean"
PHASE_KEY = "heigan.phase"
PHASES = {"1": "slow dance", "2": "fast dance"}
HOLDER_KEY = "heigan.holder"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

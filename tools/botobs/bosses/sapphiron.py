#!/usr/bin/env python3
"""Read a Sapphiron pull from a RaidObs trace: phases, tanks, what killed the raid.

    sapphiron.py <file>            every section
    sapphiron.py <file> --phases   ground, flight
    sapphiron.py <file> --tanks    who held the boss, anyone but a tank by name
    sapphiron.py <file> --deaths   what killed the raid and when, by phase
    sapphiron.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **`sapphiron.phase` 2 is him in the air**, from takeoff to landing, with the ice blocks and the breath in it.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "sapphiron"
TITLE = "Sapphiron"
PHASE_KEY = "sapphiron.phase"
PHASES = {"1": "ground", "2": "flight"}
HOLDER_KEY = "sapphiron.holder"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

#!/usr/bin/env python3
"""Read a Noth the Plaguebringer pull from a RaidObs trace: phases, tanks, what killed the raid.

    noth_the_plaguebringer.py <file>            every section
    noth_the_plaguebringer.py <file> --phases   ground, balcony
    noth_the_plaguebringer.py <file> --tanks    who held the boss, anyone but a tank by name
    noth_the_plaguebringer.py <file> --deaths   what killed the raid and when, by phase
    noth_the_plaguebringer.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **`noth.phase` 2 is his balcony**, 70 s after every 110 s on the ground. He cannot be hit there, and he
  goes berserk as he comes down the third time, 9 min in.
- **25-man: he wipes his threat list every 30 s on the ground**, so a short hold by a damage dealer is a
  Blink and not a lost taunt.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "noth-the-plaguebringer"
TITLE = "Noth the Plaguebringer"
PHASE_KEY = "noth.phase"
PHASES = {"1": "ground", "2": "balcony"}
HOLDER_KEY = "noth.holder"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

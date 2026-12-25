#!/usr/bin/env python3
"""Read a Grand Widow Faerlina pull from a RaidObs trace: phases, tanks, what killed the raid.

    grand_widow_faerlina.py <file>            every section
    grand_widow_faerlina.py <file> --phases   calm, Frenzy, Widow's Embrace
    grand_widow_faerlina.py <file> --tanks    who held the boss, anyone but a tank by name
    grand_widow_faerlina.py <file> --deaths   what killed the raid and when, by phase
    grand_widow_faerlina.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **`faerlina.phase` is what stands on her**: 2 while her Frenzy runs, 3 while a Widow's Embrace holds it off.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.naxxramas import SUMMARY, Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402

ENCOUNTER = "grand-widow-faerlina"
TITLE = "Grand Widow Faerlina"
PHASE_KEY = "faerlina.phase"
PHASES = {"1": "calm", "2": "Frenzy", "3": "Widow's Embrace"}
HOLDER_KEY = "faerlina.holder"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SECTIONS = READER.sections


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

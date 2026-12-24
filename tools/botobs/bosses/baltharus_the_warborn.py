#!/usr/bin/env python3
"""Read a Baltharus the Warborn pull from a RaidObs trace: splits, tanks, brands, what killed the raid.

    baltharus_the_warborn.py <file>            every section
    baltharus_the_warborn.py <file> --phases   the health band of each split
    baltharus_the_warborn.py <file> --tanks    who held Baltharus and for how long, anyone but a tank by name
    baltharus_the_warborn.py <file> --brands   each Enervating Brand wave: carriers and the worst debuff stack
    baltharus_the_warborn.py <file> --deaths   what killed the raid and when, by phase
    baltharus_the_warborn.py <file> --cheats   the cheat keys that fired
    baltharus_the_warborn.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **`bal.phase` is a health band, not an event**: it turns at 50% on 10-man, at 66% and 33% on 25-man,
  where the script summons a clone. The split waits for the end of a running cast, so the clone can
  come a few seconds later.
- **`bal.holder` is Baltharus alone.** A clone carries his name and its own threat list, so a hit "from
  Baltharus" can be a clone's and its victim is in no probe.
- **A brand's cost is its stacks, not its damage.** Each carrier puts 74505 on everyone within 12 yd
  every 2 s, -2% damage and healing done per stack, and each carrier's stacks count on their own, so a
  player's debuff is the sum over carriers.
"""
from __future__ import annotations

import collections
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock  # noqa: E402

ENCOUNTER = "baltharus-the-warborn"
PHASE_KEY = "bal.phase"
HOLDER_KEY = "bal.holder"
PHASES = {"1": "phase 1", "2": "phase 2 (one clone)", "3": "phase 3 (two clones)"}

SPELL_ENERVATING_BRAND = 74502
SPELL_BRAND_DEBUFF = 74505
WAVE_GAP_MS = 3000
BRAND_MS = 10000


def live(trace: Trace) -> bool:
    return rs.is_pull(trace, ENCOUNTER)


def debuff_totals(trace: Trace) -> list[tuple[int, int, int]]:
    stacks: dict[int, dict[int, int]] = collections.defaultdict(dict)
    rows = []
    for rec in trace.of("aura"):
        if rec.get("sp") != SPELL_BRAND_DEBUFF:
            continue
        held = stacks[rec.get("d")]
        if rec.get("r"):
            held.pop(rec.get("s"), None)
        else:
            held[rec.get("s")] = rec.get("st", 1)
            rows.append((rec["t"], rec.get("d"), sum(held.values())))
    return rows


def brand_waves(trace: Trace) -> list[dict]:
    marks = sorted((start, guid) for guid, spans in rs.aura_spans(trace, SPELL_ENERVATING_BRAND).items()
                   for start, _ in spans)
    waves: list[dict] = []
    for start, guid in marks:
        if not waves or start - waves[-1]["t"] > WAVE_GAP_MS:
            waves.append({"t": start, "carriers": [], "worst": 0, "on": None})
        waves[-1]["carriers"].append(guid)
    for when, guid, total in debuff_totals(trace):
        wave = next((wave for wave in reversed(waves) if wave["t"] <= when), None)
        if wave and when <= wave["t"] + WAVE_GAP_MS + BRAND_MS and total > wave["worst"]:
            wave["worst"], wave["on"] = total, guid
    return waves


def show_banner(trace: Trace) -> None:
    rs.show_banner(trace, ENCOUNTER, "Baltharus the Warborn", (PHASE_KEY, HOLDER_KEY))


def show_phases(trace: Trace) -> None:
    if live(trace):
        rs.show_phases(trace, PHASE_KEY, PHASES)


def show_tanks(trace: Trace) -> None:
    if live(trace):
        rs.show_holders(trace, HOLDER_KEY, "held Baltharus")


def show_brands(trace: Trace) -> None:
    if not live(trace):
        return
    waves = brand_waves(trace)
    print(f"brand waves: {len(waves)}")
    for wave in waves:
        worst = (f"worst debuff {wave['worst']} stack(s), -{2 * wave['worst']}%, on {rs.who(trace, wave['on'])}"
                 if wave["worst"] else "no debuff stack recorded")
        print(f"  {clock(wave['t'])}  {', '.join(trace.name(guid) for guid in wave['carriers'])}; {worst}")


def show_deaths(trace: Trace) -> None:
    if live(trace):
        rs.show_deaths(trace, PHASE_KEY, PHASES)


def show_cheats(trace: Trace) -> None:
    if live(trace):
        rs.show_cheats(trace, ENCOUNTER)


SECTIONS = (
    ("phases", "the health band of each split", show_phases),
    ("tanks", "who held Baltharus and for how long, anyone but a tank by name", show_tanks),
    ("brands", "each Enervating Brand wave: carriers and the worst debuff stack", show_brands),
    ("deaths", "what killed the raid and when, by phase", show_deaths),
    ("cheats", "the cheat keys that fired", show_cheats),
)

SUMMARY = ("phases", "deaths")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

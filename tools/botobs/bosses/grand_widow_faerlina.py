#!/usr/bin/env python3
"""Read a Grand Widow Faerlina pull from a RaidObs trace: phases, Embraces, poison, Rain, tanks, deaths.

    grand_widow_faerlina.py <file>             every section
    grand_widow_faerlina.py <file> --phases    calm, Frenzy, Widow's Embrace
    grand_widow_faerlina.py <file> --embraces  each Embrace: how late, who gave it; the worshippers left, the Frenzies
    grand_widow_faerlina.py <file> --poison    how long a Poison Bolt Volley stayed on the raid
    grand_widow_faerlina.py <file> --rain      who stood in a Rain of Fire and for how long
    grand_widow_faerlina.py <file> --tanks     who held the boss, anyone but a tank by name
    grand_widow_faerlina.py <file> --deaths    what killed the raid and when, by phase
    grand_widow_faerlina.py <file> --summary   the banner and every section but the tanks

What the generic views miss here:

- **`faerlina.phase` is what stands on her**: 2 while her Frenzy runs, 3 while a Widow's Embrace holds it off.
- **An Embrace is early or late against `faerlina.embracedue`**, the raid's own clock, not against her Frenzy.
- **Every worshipper is one Embrace.** One that dies before the clock was wasted on splash.
"""
from __future__ import annotations

import pathlib
import statistics
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from bosses.naxxramas import Reader, aura_spans  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock  # noqa: E402

ENCOUNTER = "grand-widow-faerlina"
TITLE = "Grand Widow Faerlina"
PHASE_KEY = "faerlina.phase"
PHASES = {"1": "calm", "2": "Frenzy", "3": "Widow's Embrace"}
HOLDER_KEY = "faerlina.holder"
DUE_KEY = "faerlina.embracedue"
PRIEST_KEY = "faerlina.priest"
SACRIFICE_KEY = "faerlina.sacrifice"
WORSHIPPERS_KEY = "faerlina.worshippers"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SUMMARY = ("phases", "embraces", "poison", "rain", "deaths")

FRENZY, EMBRACE = "2", "3"
VOLLEY = (28796, 54098)
RAIN = (28794, 54099)
FULL_DOSE_MS = 7500
GIVER_WITHIN_MS = 1500


def held_at(trace: Trace, key: str, when: int) -> int:
    """The unit a guid probe named at any time in the last second and a half before `when`."""
    named = [int(value) for value, start, stop in rs.steps(trace, key)
             if value != rs.NOBODY and start <= when and stop >= when - GIVER_WITHIN_MS]
    return named[-1] if named else 0


def show_embraces(trace: Trace) -> None:
    if not READER.live(trace):
        return
    left = [f"{value} at {clock(start)}" for value, start, _ in rs.steps(trace, WORSHIPPERS_KEY)]
    print("worshippers: " + (", ".join(left) or f"no {WORSHIPPERS_KEY} note"))
    phases = rs.steps(trace, PHASE_KEY)
    due = [start for value, start, _ in rs.steps(trace, DUE_KEY) if value == "1"]
    given = [start for value, start, _ in phases if value == EMBRACE]
    print(f"Embraces: {len(given) or 'none'}")
    last = 0
    for when in given:
        waited = [start for start in due if last <= start <= when]
        late = f"{(when - waited[0]) / 1000:.1f} s after it was due" if waited else "before it was due"
        priest, sacrifice = held_at(trace, PRIEST_KEY, when), held_at(trace, SACRIFICE_KEY, when)
        giver = (f"mind control by {rs.who(trace, priest)}" if priest
                 else "the raid's kill" if sacrifice else "a worshipper nobody had picked")
        print(f"  {clock(when)}  {late}, {giver}")
        last = when
    frenzies = [(start, stop) for value, start, stop in phases if value == FRENZY]
    print("Frenzy: " + (", ".join(f"{clock(start)} for {(stop - start) / 1000:.1f} s" for start, stop in frenzies)
                        or "never"))


def show_poison(trace: Trace) -> None:
    if not READER.live(trace):
        return
    doses = [stop - start for _, start, stop in aura_spans(trace, VOLLEY)]
    if not doses:
        print("poison: none seen")
        return
    full = sum(dose >= FULL_DOSE_MS for dose in doses)
    print(f"poison: {len(doses)} doses, {statistics.median(doses) / 1000:.1f} s on a player at the median, "
          f"{full} ran to the end")


def show_rain(trace: Trace) -> None:
    if not READER.live(trace):
        return
    stays = sorted(((stop - start, guid) for guid, start, stop in aura_spans(trace, RAIN)), reverse=True)
    if not stays:
        print("Rain of Fire: nobody stood in one")
        return
    spans = [span for span, _ in stays]
    print(f"Rain of Fire: {len({guid for _, guid in stays})} stood in one, {len(stays)} stays, "
          f"{statistics.median(spans) / 1000:.1f} s at the median; longest stays "
          + ", ".join(f"{rs.who(trace, guid)} {span / 1000:.1f} s" for span, guid in stays[:3]))


SECTIONS = (*READER.sections[:1],
            ("embraces", "each Embrace: how late, who gave it; the worshippers left, the Frenzies", show_embraces),
            ("poison", "how long a Poison Bolt Volley stayed on the raid", show_poison),
            ("rain", "who stood in a Rain of Fire and for how long", show_rain),
            *READER.sections[1:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

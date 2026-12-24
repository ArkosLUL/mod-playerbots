#!/usr/bin/env python3
"""Read a Baltharus the Warborn pull from a RaidObs trace: splits, tanks, clones, brands, what killed the raid.

    baltharus_the_warborn.py <file>               every section
    baltharus_the_warborn.py <file> --phases      the health band of each split
    baltharus_the_warborn.py <file> --tanks       who held Baltharus, each tank's duty, anyone but a tank by name
    baltharus_the_warborn.py <file> --clones      each clone: who it was on, how near Baltharus it stood
    baltharus_the_warborn.py <file> --brands      each Enervating Brand wave: carriers, where each ran, what it cost
    baltharus_the_warborn.py <file> --tempests    each Blade Tempest: whom it hit, and the tank's button
    baltharus_the_warborn.py <file> --places      how long each bot stood on its place
    baltharus_the_warborn.py <file> --targets     what the resolver had the bots on
    baltharus_the_warborn.py <file> --defensives  tank buttons, calls to a human tank, HoTs before a split
    baltharus_the_warborn.py <file> --deaths      what killed the raid and when, by phase
    baltharus_the_warborn.py <file> --summary     the banner, phases, brands and deaths

What the generic views miss here:

- **`bal.phase` is a health band, not an event**: it turns at 50% on 10-man, at 66% and 33% on 25-man,
  where the script summons a clone. The split waits for the end of a running cast, so the clone can
  come a few seconds later.
- **`bal.holder` is Baltharus alone.** A clone carries his name and its own threat list, so a hit "from
  Baltharus" can be a clone's: `--clones` reads whom each one was on off the snapshots.
- **A brand's cost is its stacks, not its damage.** Each carrier puts 74505 on everyone within 12 yd
  every 2 s, -2% damage and healing done per stack, and each carrier's stacks count on their own, so a
  player's debuff is the sum over carriers.
- **Only ranged players and healers run with a brand**, so a melee or tank carrier reads `stays`. `bal.run`
  255 is a carrier no free place was left for. A real player gets none either.
- **`bal.siphon` is the stack on Baltharus**, +2% damage each, from carriers within about 27 yd of him.
  A clone's own stack is in no probe.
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
SIPHON_KEY = "bal.siphon"
DUTY_KEY = "bal.duty"
RUN_KEY = "bal.run"
STAND_KEY = "bal.stand"
TARGET_KEY = "bal.target"
DEFENSIVE_KEY = "bal.defensive"
HOT_KEY = "bal.hot"
CALLS = "bal.humancall"
PHASES = {"1": "phase 1", "2": "phase 2 (one clone)", "3": "phase 3 (two clones)"}
DUTIES = {"1": "Baltharus", "2": "clone", "3": "waits for a clone", "4": "free"}
RUN_NONE_FREE = "255"

NPC_BALTHARUS = 39751
NPC_CLONE = 39899
SPELL_ENERVATING_BRAND = 74502
SPELL_BRAND_DEBUFF = 74505
SPELL_BLADE_TEMPEST = 75125
SPELL_BLADE_TEMPEST_HIT = 75126
WAVE_GAP_MS = 3000
BRAND_MS = 10000
RUN_DONE_MS = 6000
TEMPEST_MS = 5000
BUTTON_LEAD_MS = 3000
CLONE_PULLED_MS = 10000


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


def run_of(trace: Trace, runs: dict[int, list], guid: int, start: int) -> str:
    if trace.role(guid) in ("tank", "melee"):
        return "stays"
    if guid in trace.humans:
        return "real player"
    run = next((value for value, begin, stop in runs.get(guid, [])
                if value not in rs.UNSET and stop > start and begin < start + BRAND_MS), None)
    if run is None:
        return "no run noted"
    return "no free place" if run == RUN_NONE_FREE else f"run {run}"


def brand_waves(trace: Trace) -> list[dict]:
    runs = rs.values_by_bot(trace, RUN_KEY)
    marks = sorted((start, guid) for guid, spans in rs.aura_spans(trace, SPELL_ENERVATING_BRAND).items()
                   for start, _ in spans)
    waves: list[dict] = []
    for start, guid in marks:
        if not waves or start - waves[-1]["t"] > WAVE_GAP_MS:
            waves.append({"t": start, "carriers": [], "runs": {}, "beside": {}, "worst": 0, "on": None, "siphon": 0})
        waves[-1]["carriers"].append(guid)
        waves[-1]["runs"][guid] = run_of(trace, runs, guid, start)
    for wave in waves:
        rows = rs.alive_at(trace, wave["t"] + RUN_DONE_MS)
        for guid in wave["carriers"]:
            wave["beside"][guid] = rs.nearest_player(trace, rows, guid)
    for when, guid, total in debuff_totals(trace):
        wave = next((wave for wave in reversed(waves) if wave["t"] <= when), None)
        if wave and when <= wave["t"] + WAVE_GAP_MS + BRAND_MS and total > wave["worst"]:
            wave["worst"], wave["on"] = total, guid
    for value, start, stop in rs.steps(trace, SIPHON_KEY):
        for wave in waves:
            if start < wave["t"] + WAVE_GAP_MS + BRAND_MS and stop > wave["t"]:
                wave["siphon"] = max(wave["siphon"], int(value))
    return waves


def tempests(trace: Trace) -> list[dict]:
    buttons = rs.moments(trace, DEFENSIVE_KEY)
    rows = []
    for cast in trace.of("cast"):
        if cast.get("sp") != SPELL_BLADE_TEMPEST:
            continue
        start = cast["t"]
        hits = collections.Counter(rec.get("d") for rec in trace.of("dmg")
                                   if rec.get("sp") == SPELL_BLADE_TEMPEST_HIT and rec.get("s") == cast.get("s")
                                   and start <= rec["t"] <= start + TEMPEST_MS)
        rows.append({"t": start, "by": cast.get("s"), "hits": hits,
                     "buttons": [(guid, name) for when, guid, name in buttons
                                 if start - BUTTON_LEAD_MS <= when <= start + TEMPEST_MS]})
    return rows


def clones(trace: Trace) -> list[dict]:
    boss = next((guid for guid, entry in trace.entries.items() if entry == NPC_BALTHARUS), None)
    rows = []
    for guid, seen in sorted(rs.creatures(trace, {NPC_CLONE}).items(), key=lambda item: item[1]["first"]):
        pulled = [snap["t"] for snap in trace.of("snap")
                  if seen["first"] + CLONE_PULLED_MS <= snap["t"] <= seen["last"]]
        gaps = [gap for gap in (rs.gap(rs.alive_at(trace, when), guid, boss) for when in pulled[::4])
                if gap is not None]
        rows.append({**seen, "g": guid, "near": min(gaps) if gaps else None})
    return rows


def show_banner(trace: Trace) -> None:
    rs.show_banner(trace, ENCOUNTER, "Baltharus the Warborn", (PHASE_KEY, HOLDER_KEY))


def show_phases(trace: Trace) -> None:
    if live(trace):
        rs.show_phases(trace, PHASE_KEY, PHASES)


def show_tanks(trace: Trace) -> None:
    if live(trace):
        rs.show_holders(trace, HOLDER_KEY, "held Baltharus")
        rs.show_duties(trace, DUTY_KEY, DUTIES)


def show_clones(trace: Trace) -> None:
    if not live(trace):
        return
    rows = clones(trace)
    print(f"clones: {len(rows) or 'none'}")
    for row in rows:
        near = "" if row["near"] is None else f"; never nearer to Baltharus than {row['near']:.0f} yd once pulled away"
        print(f"  {clock(row['first'])}-{clock(row['last'])}  on {rs.held_by(trace, row['held'])}{near}")


def show_brands(trace: Trace) -> None:
    if not live(trace):
        return
    waves = brand_waves(trace)
    print(f"brand waves: {len(waves)}")
    for wave in waves:
        worst = (f"worst debuff {wave['worst']} stack(s), -{2 * wave['worst']}%, on {rs.who(trace, wave['on'])}"
                 if wave["worst"] else "no debuff stack recorded")
        print(f"  {clock(wave['t'])}  {len(wave['carriers'])} carrier(s); {worst}; "
              f"Siphoned Might up to {wave['siphon']}")
        for guid in wave["carriers"]:
            beside = wave["beside"][guid]
            near = f", {trace.name(beside[0])} {beside[1]:.0f} yd from him 6 s in" if beside else ""
            print(f"    {rs.who(trace, guid)}: {wave['runs'][guid]}{near}")


def show_tempests(trace: Trace) -> None:
    if not live(trace):
        return
    rows = tempests(trace)
    print(f"Blade Tempests: {len(rows) or 'none'}")
    for row in rows:
        owner = "a clone" if trace.entries.get(row["by"]) == NPC_CLONE else "Baltharus"
        hits = ", ".join(f"{rs.who(trace, guid)} x{count}" for guid, count in row["hits"].most_common()) or "nobody"
        buttons = ", ".join(f"{trace.name(guid)} {name}" for guid, name in row["buttons"]) or "none"
        print(f"  {clock(row['t'])}  {owner}: hit {hits}; tank button {buttons}")


def show_places(trace: Trace) -> None:
    if live(trace):
        rs.show_places(trace, STAND_KEY)


def show_targets(trace: Trace) -> None:
    if live(trace):
        rs.show_targets(trace, TARGET_KEY)


def show_defensives(trace: Trace) -> None:
    if live(trace):
        rs.show_moments(trace, DEFENSIVE_KEY, "tank buttons")
        rs.show_calls(trace, CALLS)
        rs.show_moments(trace, HOT_KEY, "HoTs before a split")


def show_deaths(trace: Trace) -> None:
    if live(trace):
        rs.show_deaths(trace, PHASE_KEY, PHASES)


SECTIONS = (
    ("phases", "the health band of each split", show_phases),
    ("tanks", "who held Baltharus, each tank's duty, anyone but a tank by name", show_tanks),
    ("clones", "each clone: who it was on, how near Baltharus it stood", show_clones),
    ("brands", "each Enervating Brand wave: carriers, where each ran, what it cost", show_brands),
    ("tempests", "each Blade Tempest: whom it hit, and the tank's button", show_tempests),
    ("places", "how long each bot stood on its place", show_places),
    ("targets", "what the resolver had the bots on", show_targets),
    ("defensives", "tank buttons, calls to a human tank, HoTs before a split", show_defensives),
    ("deaths", "what killed the raid and when, by phase", show_deaths),
)

SUMMARY = ("phases", "brands", "deaths")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

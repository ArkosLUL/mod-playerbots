#!/usr/bin/env python3
"""Read a Saviana Ragefire pull from a RaidObs trace: flights, beacons, Enrages, breaths, what killed the raid.

    saviana_ragefire.py <file>               every section
    saviana_ragefire.py <file> --phases      ground and air
    saviana_ragefire.py <file> --tanks       who held her, each tank's duty, anyone but a tank by name
    saviana_ragefire.py <file> --beacons     each Conflagration: where each carrier ran, whom his blast caught
    saviana_ragefire.py <file> --enrages     each Enrage: how long it stood, who shot it off, the Fire Novas
    saviana_ragefire.py <file> --breaths     each Flame Breath: whom it hit, and the tank's button
    saviana_ragefire.py <file> --places      how long each bot stood on its place
    saviana_ragefire.py <file> --targets     what the resolver had the bots on
    saviana_ragefire.py <file> --defensives  tank buttons, calls to a human tank, raid cooldowns, resistance auras
    saviana_ragefire.py <file> --deaths      what killed the raid and when, by phase
    saviana_ragefire.py <file> --summary     the banner, phases, beacons and deaths

What the generic views miss here:

- **`sav.phase` is her react state**, passive from takeoff to landing, about 17 s.
- **A blast is 74456 landing on a player when the beacon ends.** Everyone it lands on burns those
  around him, so a bystander caught is one more source and not one more hit.
- **`sav.run` is a place on the ring round the stack**, 1 to 7. The tank on duty never gets one: he waits
  alone on his spot, a run's length from the stack. A real player gets none either.
- **`sav.step` is a neighbour making room**: 1 while it stands aside from a marked player who has not left
  after 2 s, or from a confused one, `stuck` when no clear spot was near.
- **`sav.enrage` ends with the aura.** Left alone it lasts 10 s and makes five Fire Novas, the first after 2 s.
"""
from __future__ import annotations

import collections
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock  # noqa: E402

ENCOUNTER = "saviana-ragefire"
PHASE_KEY = "sav.phase"
HOLDER_KEY = "sav.holder"
ENRAGE_KEY = "sav.enrage"
DUTY_KEY = "sav.duty"
RUN_KEY = "sav.run"
STEP_KEY = "sav.step"
STAND_KEY = "sav.stand"
TARGET_KEY = "sav.target"
DEFENSIVE_KEY = "sav.defensive"
TRANQ_KEY = "sav.tranq"
CALLS = "sav.humancall"
COVER = "sav.cover"
PERSONAL = "sav.personal"
RESIST = "sav.resist"
PHASES = {"1": "ground", "2": "air"}
DUTIES = {"1": "Saviana", "2": "second"}

SPELL_FLAME_BEACON = 74453
SPELL_CONFLAGRATION_BLAST = 74456
SPELL_ENRAGE = 78722
FIRE_NOVAS = (78723, 78724)
FLAME_BREATHS = (74403, 74404)
WAVE_GAP_MS = 3000
BLAST_SLACK_MS = 1500
ENRAGE_MS = 10000
NOVA_SLACK_MS = 500
FULL_NOVAS = 5
BREATH_MS = 4000
BUTTON_LEAD_MS = 2000


def live(trace: Trace) -> bool:
    return rs.is_pull(trace, ENCOUNTER)


def run_of(trace: Trace, runs: dict[int, list], duties: dict[int, list], guid: int, start: int, stop: int) -> str:
    if guid in trace.humans:
        return "real player"
    if any(value == "1" and begin < stop and end > start for value, begin, end in duties.get(guid, [])):
        return "tank on duty, stays"
    run = next((value for value, begin, end in reversed(runs.get(guid, []))
                if value not in rs.UNSET and begin < stop and end > start), None)
    return f"run {run}" if run else "no run noted"


def beacon_waves(trace: Trace) -> list[dict]:
    runs = rs.values_by_bot(trace, RUN_KEY)
    duties = rs.values_by_bot(trace, DUTY_KEY)
    marks = sorted((start, stop, guid) for guid, spans in rs.aura_spans(trace, SPELL_FLAME_BEACON).items()
                   for start, stop in spans)
    waves: list[dict] = []
    for start, stop, guid in marks:
        if not waves or start - waves[-1]["t"] > WAVE_GAP_MS:
            waves.append({"t": start, "until": stop, "carriers": {}, "beside": {}, "caught": [], "steps": []})
        wave = waves[-1]
        wave["until"] = max(wave["until"], stop)
        wave["carriers"][guid] = run_of(trace, runs, duties, guid, start, stop)
    for wave in waves:
        rows = rs.alive_at(trace, wave["until"])
        for guid in wave["carriers"]:
            wave["beside"][guid] = rs.nearest_player(trace, rows, guid)
        wave["steps"] = [(guid, value) for when, guid, value in rs.moments(trace, STEP_KEY)
                         if wave["t"] <= when <= wave["until"] + ENRAGE_MS]
    blasts = sorted((rec["t"], rec.get("d")) for rec in trace.of("aura")
                    if rec.get("sp") == SPELL_CONFLAGRATION_BLAST and not rec.get("r"))
    for when, guid in blasts:
        wave = next((wave for wave in reversed(waves) if wave["t"] <= when), None)
        if (wave and when <= wave["until"] + BLAST_SLACK_MS and guid not in wave["carriers"]
                and guid not in wave["caught"]):
            wave["caught"].append(guid)
    return waves


def enrages(trace: Trace) -> list[dict]:
    novas = {rec["t"] for rec in trace.of("dmg") if rec.get("sp") in FIRE_NOVAS}
    shots = rs.moments(trace, TRANQ_KEY)
    spans = [(start, stop) for value, start, stop in rs.steps(trace, ENRAGE_KEY) if value == "1"]
    rows = []
    for start in sorted(rec["t"] for rec in trace.of("cast") if rec.get("sp") == SPELL_ENRAGE):
        end = start + ENRAGE_MS + NOVA_SLACK_MS
        times = sorted(when for when in novas if start <= when <= end)
        up = next((stop - begin for begin, stop in spans if start - NOVA_SLACK_MS <= begin <= end), None)
        rows.append({"t": start, "up": up,
                     "novas": sum(1 for index, when in enumerate(times)
                                  if index == 0 or when - times[index - 1] > NOVA_SLACK_MS),
                     "shots": [(guid, turn) for when, guid, turn in shots if start <= when <= end]})
    return rows


def breaths(trace: Trace) -> list[dict]:
    buttons = rs.moments(trace, DEFENSIVE_KEY)
    rows = []
    for cast in trace.of("cast"):
        if cast.get("sp") not in FLAME_BREATHS:
            continue
        start = cast["t"]
        rows.append({"t": start,
                     "hits": sorted({rec.get("d") for rec in trace.of("dmg") if rec.get("sp") in FLAME_BREATHS
                                     and start <= rec["t"] <= start + BREATH_MS}, key=trace.name),
                     "buttons": [(guid, name) for when, guid, name in buttons
                                 if start - BUTTON_LEAD_MS <= when <= start + BREATH_MS]})
    return rows


def show_banner(trace: Trace) -> None:
    rs.show_banner(trace, ENCOUNTER, "Saviana Ragefire", (PHASE_KEY, HOLDER_KEY))


def show_phases(trace: Trace) -> None:
    if live(trace):
        rs.show_phases(trace, PHASE_KEY, PHASES)


def show_tanks(trace: Trace) -> None:
    if live(trace):
        rs.show_holders(trace, HOLDER_KEY, "held Saviana")
        rs.show_duties(trace, DUTY_KEY, DUTIES)


def show_beacons(trace: Trace) -> None:
    if not live(trace):
        return
    waves = beacon_waves(trace)
    print(f"beacon waves: {len(waves)}")
    for wave in waves:
        caught = ", ".join(rs.who(trace, guid) for guid in wave["caught"]) or "nobody"
        print(f"  {clock(wave['t'])}  {len(wave['carriers'])} carrier(s); caught {caught}")
        for guid, run in wave["carriers"].items():
            beside = wave["beside"][guid]
            near = f", {trace.name(beside[0])} {beside[1]:.0f} yd from him at the blast" if beside else ""
            print(f"    {rs.who(trace, guid)}: {run}{near}")
        counts = collections.Counter("stuck" if value == "stuck" else "stepped aside" for _, value in wave["steps"])
        if counts:
            print("    neighbours: " + ", ".join(f"{count} {what}" for what, count in counts.most_common()))


def show_enrages(trace: Trace) -> None:
    if not live(trace):
        return
    rows = enrages(trace)
    print(f"enrages: {len(rows)}")
    for row in rows:
        up = "length not noted" if row["up"] is None else f"up {row['up'] / 1000:.1f} s"
        shots = ", ".join(f"{trace.name(guid)} ({turn})" for guid, turn in row["shots"]) or "nobody"
        print(f"  {clock(row['t'])}  {up}, {row['novas']} of {FULL_NOVAS} Fire Nova(s); shot at by {shots}")


def show_breaths(trace: Trace) -> None:
    if not live(trace):
        return
    rows = breaths(trace)
    print(f"Flame Breaths: {len(rows) or 'none'}")
    for row in rows:
        hits = ", ".join(rs.who(trace, guid) for guid in row["hits"]) or "nobody"
        buttons = ", ".join(f"{trace.name(guid)} {name}" for guid, name in row["buttons"]) or "none"
        print(f"  {clock(row['t'])}  hit {hits}; tank button {buttons}")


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
        rs.show_moments(trace, COVER, "raid cooldowns")
        rs.show_moments(trace, PERSONAL, "personal cooldowns")
        rs.show_moments(trace, RESIST, "resistance auras")


def show_deaths(trace: Trace) -> None:
    if live(trace):
        rs.show_deaths(trace, PHASE_KEY, PHASES)


SECTIONS = (
    ("phases", "ground and air", show_phases),
    ("tanks", "who held her, each tank's duty, anyone but a tank by name", show_tanks),
    ("beacons", "each Conflagration: where each carrier ran, whom his blast caught", show_beacons),
    ("enrages", "each Enrage: how long it stood, who shot it off, the Fire Novas", show_enrages),
    ("breaths", "each Flame Breath: whom it hit, and the tank's button", show_breaths),
    ("places", "how long each bot stood on its place", show_places),
    ("targets", "what the resolver had the bots on", show_targets),
    ("defensives", "tank buttons, calls to a human tank, raid cooldowns, resistance auras", show_defensives),
    ("deaths", "what killed the raid and when, by phase", show_deaths),
)

SUMMARY = ("phases", "beacons", "deaths")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

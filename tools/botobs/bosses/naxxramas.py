#!/usr/bin/env python3
"""Views the Naxxramas readers share: the phases, who held the boss, what killed the raid.

Not a reader of its own: each boss's reader hands `Reader` its keys and phase names. The phases and the
holder come off the encounter's probes; who a creature was on comes off the snapshots.
"""
from __future__ import annotations

import collections
import dataclasses
import pathlib
import statistics
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from raidobs.geometry import dist2, frames  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, roster_guids  # noqa: E402

SUMMARY = ("phases", "deaths")
ONE_PHASE = "one, the fight has no other"

HEROISM = frozenset({2825, 32182})
DAMAGE_COOLDOWNS = HEROISM | {1719, 3045, 11129, 12042, 12043, 12292, 12472, 13750, 13877, 19574, 31884, 47241, 49016,
                              49028, 49206, 51271, 51533, 51690}


@dataclasses.dataclass(frozen=True)
class Reader:
    """One boss's sections. `holders` pairs a probe key with the boss it follows; `creatures` pairs a
    creature entry with its name, for a boss no probe follows; `leads` pairs a tank lead's key prefix with
    the boss it guards."""

    encounter: str
    title: str
    phase_key: str = ""
    phases: dict[str, str] = dataclasses.field(default_factory=dict)
    holders: tuple[tuple[str, str], ...] = ()
    creatures: tuple[tuple[int, str], ...] = ()
    leads: tuple[tuple[str, str], ...] = ()

    @property
    def sections(self):
        return (
            ("phases", "when each phase began and ended", self.show_phases),
            *((("lead", "when damage started, who held back for the tank's threat", self.show_leads),) if self.leads else ()),
            ("tanks", "who held the boss, any other player by name", self.show_tanks),
            ("deaths", "what killed the raid and when", self.show_deaths),
        )

    def live(self, trace: Trace) -> bool:
        return rs.is_pull(trace, self.encounter)

    def show_banner(self, trace: Trace) -> None:
        keys = ((self.phase_key,) if self.phase_key else ()) + tuple(key for key, _ in self.holders)
        rs.show_banner(trace, self.encounter, self.title, keys)

    def show_phases(self, trace: Trace) -> None:
        if not self.live(trace):
            return
        if self.phase_key:
            rs.show_phases(trace, self.phase_key, self.phases)
        else:
            print(f"phases: {ONE_PHASE}")

    def show_leads(self, trace: Trace) -> None:
        if not self.live(trace):
            return
        for prefix, name in self.leads:
            show_lead(trace, prefix, name)

    def show_tanks(self, trace: Trace) -> None:
        if not self.live(trace):
            return
        for key, name in self.holders:
            show_holder(trace, key, name)
        for entry, name in self.creatures:
            show_seen_on(trace, entry, name)

    def show_deaths(self, trace: Trace) -> None:
        if not self.live(trace):
            return
        if self.phase_key:
            rs.show_deaths(trace, self.phase_key, self.phases)
        else:
            show_deaths(trace)


def braked_seconds(trace: Trace, key: str) -> str:
    held = {guid: sum(stop - start for value, start, stop in spans if value == "1") / 1000
            for guid, spans in rs.values_by_bot(trace, key).items()}
    return ", ".join(f"{trace.name(guid)} {seconds:.0f} s" for guid, seconds in
                     sorted(held.items(), key=lambda item: -item[1]) if seconds) or "nobody"


def show_lead(trace: Trace, prefix: str, name: str) -> None:
    opened = next((start for value, start, _ in rs.steps(trace, f"{prefix}.opened") if value == "1"), None)
    print(f"damage on {name} from: " + (clock(opened) if opened is not None else f"no {prefix}.opened note"))
    print("  braked: " + braked_seconds(trace, f"{prefix}.braked"))


def aura_spans(trace: Trace, spells: tuple[int, ...]) -> list[tuple[int, int, int]]:
    """(player, start, stop) for each time one of these auras stood on a raider; a fresh stack starts a new span."""
    raid, open_since, spans = roster_guids(trace), {}, []
    for rec in trace.of("aura"):
        guid = rec.get("d")
        if rec.get("sp") not in spells or guid not in raid:
            continue
        if guid in open_since:
            spans.append((guid, open_since.pop(guid), rec["t"]))
        if not rec.get("r"):
            open_since[guid] = rec["t"]
    return spans + [(guid, start, rs.pull_end(trace)) for guid, start in open_since.items()]


def sightings(trace: Trace, entries) -> list[tuple[int, dict[int, list]]]:
    """Per snapshot of the fight that shows one of these creatures: its time and every full row by guid."""
    seen = []
    for snap in frames(trace):
        rows = {row[0]: row for row in snap.get("u", []) if len(row) > rs.SNAP_TARGET}
        if snap["t"] >= 0 and any(trace.entries.get(guid) in entries for guid in rows):
            seen.append((snap["t"], rows))
    return seen


def creature_row(trace: Trace, rows: dict[int, list], entries) -> list | None:
    return next((row for guid, row in rows.items() if trace.entries.get(guid) in entries), None)


def show_melee_reach(trace: Trace, entries, yards: float, spans=None, during: str = "") -> None:
    """How much of these spans the living melee damage dealers were farther from him than they can hit."""
    seen, far = collections.Counter(), collections.Counter()
    for when, rows in sightings(trace, entries):
        if spans is not None and not any(start <= when < stop for start, stop in spans):
            continue
        boss = creature_row(trace, rows, entries)
        for guid, row in rows.items():
            if trace.role(guid) == "melee" and row[rs.SNAP_HEALTH] > 0:
                seen[guid] += 1
                far[guid] += dist2(row[1:3], boss[1:3]) > yards
    if not seen:
        return
    worst = max(seen, key=lambda guid: far[guid] / seen[guid])
    print(f"melee out of his reach{during}: {sum(far.values()) / sum(seen.values()):.0%} of the time, "
          f"{trace.name(worst)} most with {far[worst] / seen[worst]:.0%}")


def first_use(trace: Trace, spells, start: int = 0) -> dict | None:
    raid = roster_guids(trace)
    return next((rec for rec in trace.of("cast")
                 if rec["t"] >= start and rec.get("sp") in spells and rec.get("s") in raid), None)


def show_burst(trace: Trace, key: str) -> None:
    """When the hold on damage cooldowns ended, and the first one and the first Heroism after the pull."""
    free = next((start for value, start, _ in rs.steps(trace, key) if value == "1"), None)
    uses = [(label, first_use(trace, spells)) for label, spells in (("first cooldown", DAMAGE_COOLDOWNS),
                                                                    ("Heroism", HEROISM))]
    print("burst: " + (f"free at {clock(free)}" if free is not None else f"never free ({key})") + "".join(
        f", {label} " + (f"{clock(rec['t'])} ({trace.spell(rec['sp'])}, {trace.name(rec['s'])})" if rec else "none")
        for label, rec in uses))


def show_time_in(trace: Trace, name: str, spells: tuple[int, ...]) -> None:
    """How long each stay in a ground effect lasted, read off the aura it puts on whoever is inside."""
    stays = sorted(((stop - start, guid) for guid, start, stop in aura_spans(trace, spells)), reverse=True)
    if not stays:
        print(f"{name}: nobody stood in one")
        return
    print(f"{name}: {len({guid for _, guid in stays})} stood in one, {len(stays)} stays, "
          f"{statistics.median(span for span, _ in stays) / 1000:.1f} s at the median; longest stays "
          + ", ".join(f"{rs.who(trace, guid)} {span / 1000:.1f} s" for span, guid in stays[:3]))


def show_holder(trace: Trace, key: str, name: str) -> None:
    held = rs.holder_seconds(trace, key)
    if not held:
        print(f"held {name}: no {key} note")
        return
    print(f"held {name}: " + ", ".join(f"{rs.who(trace, guid) if guid else 'nobody'} {span / 1000:.1f} s"
                                       for guid, span in held.most_common()))
    raid = roster_guids(trace)
    for value, start, stop in rs.steps(trace, key):
        if int(value) in raid and trace.role(int(value)) != "tank":
            print(f"  {clock(start)}  on {rs.who(trace, int(value))} for {(stop - start) / 1000:.1f} s")


def show_seen_on(trace: Trace, entry: int, name: str) -> None:
    found = rs.creatures(trace, {entry})
    held: collections.Counter = collections.Counter()
    for creature in found.values():
        held.update(creature["held"])
    print(f"{name}, off the snapshots: {rs.held_by(trace, held) if found else 'never seen'}")


def show_deaths(trace: Trace) -> None:
    rows = combat_deaths(trace)
    if not rows:
        print("deaths: none")
        return
    blows = [rs.killing_blow(trace, death) for death in rows]
    print(f"deaths: {len(rows)}, the first at {clock(rows[0]['t'])} to {blows[0]}")
    print("  by blow: " + ", ".join(f"{blow} x{count}" for blow, count in
                                   collections.Counter(blows).most_common()))
    for death, blow in zip(rows, blows):
        print(f"  {clock(death['t'])}  {rs.who(trace, death.get('g'))}: {blow}")

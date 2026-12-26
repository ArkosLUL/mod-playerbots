#!/usr/bin/env python3
"""Views the Naxxramas readers share: the phases, who held the boss, what killed the raid.

Not a reader of its own: each boss's reader hands `Reader` its keys and phase names. The phases and the
holder come off the encounter's probes; who a creature was on comes off the snapshots.
"""
from __future__ import annotations

import collections
import dataclasses
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, roster_guids  # noqa: E402

SUMMARY = ("phases", "deaths")
ONE_PHASE = "one, the fight has no other"


@dataclasses.dataclass(frozen=True)
class Reader:
    """One boss's sections. `holders` pairs a probe key with the boss it follows; `creatures` pairs a
    creature entry with its name, for a boss no probe follows."""

    encounter: str
    title: str
    phase_key: str = ""
    phases: dict[str, str] = dataclasses.field(default_factory=dict)
    holders: tuple[tuple[str, str], ...] = ()
    creatures: tuple[tuple[int, str], ...] = ()

    @property
    def sections(self):
        return (
            ("phases", "when each phase began and ended", self.show_phases),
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


def show_time_in(trace: Trace, name: str, spells: tuple[int, ...]) -> None:
    """How long the raid stood in a ground effect, read off the aura it puts on whoever is inside."""
    soaked: dict[int, int] = {}
    for guid, start, stop in aura_spans(trace, spells):
        soaked[guid] = soaked.get(guid, 0) + stop - start
    if not soaked:
        print(f"{name}: nobody stood in one")
        return
    worst = sorted(soaked.items(), key=lambda row: -row[1])
    print(f"{name}: {len(soaked)} stood in one, {sum(soaked.values()) / 1000:.1f} s in all; longest "
          + ", ".join(f"{rs.who(trace, guid)} {span / 1000:.1f} s" for guid, span in worst[:3]))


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

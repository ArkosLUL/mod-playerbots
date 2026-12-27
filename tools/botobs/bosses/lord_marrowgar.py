#!/usr/bin/env python3
"""Read a Lord Marrowgar pull from a RaidObs trace: Bone Storm, the duties, the spikes, the dodges.

    lord_marrowgar.py <file>            every section
    lord_marrowgar.py <file> --phases   lm.phase: each Bone Storm cast and storm, from the first bot to note it
    lord_marrowgar.py <file> --duties   who tanked, stacked, stood inside him and baited Coldflame
    lord_marrowgar.py <file> --storms   each storm's anchors, and who stood on an anchor or inside
    lord_marrowgar.py <file> --pace     melee time in his reach and the raid's health as each storm lands,
                                        bots under the floor, bots outside, yards walked, set behind moves
    lord_marrowgar.py <file> --spikes   the spike rule each bot followed
    lord_marrowgar.py <file> --impaled  how long healers and everyone else stayed on a spike
    lord_marrowgar.py <file> --dodges   the Coldflame dodge branches each bot took
    lord_marrowgar.py <file> --defensives  the tank buttons spent as Bone Slice resumes, calls to a human tank
    lord_marrowgar.py <file> --covers   the raid cooldowns dealt and cast in each Bone Storm
    lord_marrowgar.py <file> --slices   Bone Slice at a tank with the other tank out of its reach and the
                                        seconds since Bone Slice resumed, at a non-tank, and the first
                                        tank death
    lord_marrowgar.py <file> --recentre  each normal phase: how far off his spot he started, the main
                                        tank's pulls back, whether they ended before Bone Slice resumed,
                                        and the deaths in its first 25 s
    lord_marrowgar.py <file> --stance   each warrior or druid tank's Defensive Stance or bear form gained
                                        in the pull, and his plain swings on it before then
    lord_marrowgar.py <file> --brake    each damage dealer the threat brake held off him, Tricks of the Trade
                                        on a non-tank, and his swings at a non-tank with every tank alive
    lord_marrowgar.py <file> --guide    one line per video guide tactic: what the pull measured, PASS or
                                        FAIL, and the rule
    lord_marrowgar.py <file> --cheats   this encounter's cheat uses

What the generic views miss here:

- **`lm.duty` and `lm.anchor` are the roster, rebuilt once a second while he is in progress.** A value
  is the duty number (1 main tank, 2 off-tank, 3 inside him, 4 Coldflame bait) or the anchor slot (1 for
  180 degrees round his spot, every tank's, 2 and 3 for 70 and 290, 60 and 300 in a trace
  with a `stack` stand); `0` is a bot that lost it, dead or gone.
- **`--pace` counts a melee bot inside as in his reach within 23.08 yd of his centre**, his combat reach
  plus a player's, off a spike. "Off the inside" are samples of a bot without an anchor over 11 yd from
  his spot from 3 s into a storm on, where he may charge it. The lowest health as a storm lands is each
  bot's lowest sample in its first 1.5 s. Under the floor is a height under 40.5: the room lies at 42.
- **`lm.stand` is the stand a bot holds, `none` while it holds none.** A melee or caster on a spike
  holds none, so reach can walk it; so does everyone while he walks between stands.
- **`lm.spike` is the rule that picked, not what was hit.** `skull` a player's mark, `healer` a spike
  holding a healer (melee: one in reach), `melee` a spike in reach, `far` a ranged on a spike no melee
  reaches, `spread` a ranged helping on the others, `boss` him, `brake` nothing while the threat brake holds
  it off him.
- **`lm.brake` is `1` from when a damage dealer bot's threat on him reaches 90% of the top tank's** until it
  falls under 80%; the bot still hits spikes meanwhile.
- **An Impaled span runs from the aura to its removal**, else to the member's death or the pull's end;
  `--impaled` splits them by the roster role, `heal` or any other.
- **`lm.dodge` writes `clear` whenever a bot is out of every patch**, so a dodge is the row before it:
  `move N` (yards walked), `tight` (the wide clearance was full), `cross` (the walk crosses another
  line, taken only when no walk is clear), `hold` (still walking), `none`, `locked`, `stunned`.
- **Bone Slice windows are derived, not noted.** He swings plain for 10 s after the engage and after
  each storm ends, so a window opens 10 s into every `normal` phase span. `lm.defensive` is the button
  a main tank or off-tank was offered then: a cast name, `covered` once one runs, `none` with nothing
  ready, `idle` outside a window. The casts themselves are the `cast` rows.
- **`lm.cover` is the deal, not the cast**: one holder for one 6 s window of three Bone Storm ticks,
  written 1.5 s before it and erased (`0`) when the next window is dealt or the storm ends. The first
  deal, a Divine Sacrifice, is made in the storm's cast for the tick that lands with it. Each of
  Divine Sacrifice, Divine Hymn, Tranquility and Aura Mastery is dealt at most once a storm, the late
  windows first when there are fewer ready than windows. Traces before it carry `icc.cover`, the
  shared threshold deal; `--covers` reads both.
- **`icc.personal` is a non-tank's personal save in a storm window**: a cast name or `healthstone`,
  `none` with nothing worth casting, `channel` while it channels a raid cooldown, `covered` while one
  of its own runs.
- **`--guide` grades the pull against the video guide**, one line per tactic, `n/a` when the pull
  never met the tactic's condition. A Bone Storm tick a hunter deflects under Deterrence leaves no
  `dmg` row, so its line counts the ticks that still landed, and only for a soak he came within
  10 yd of with Deterrence off cooldown and the hunter off a spike. Storm covers name the cover up as
  the storm lands and grade the gaps from the next one on. They skip a storm with
  none that the pull ended in, or with every cover cast in the pull on cooldown, unless the pull cast
  none. Heroism reads the main tank from the samples either side of the cast, as it walks in.
  A personal save counts once the bot casts what `icc.personal` offered it, or casts one of its own on
  itself (`unoffered`: a healthstone, Lay on Hands, Enraged Regeneration, ...) from 3 s before the storm
  until 2 s after it fell low, and is wanted only from a bot low off a spike: Impaled stuns, so nothing
  can be cast on one.
- **A Bone Slice swing is the `dmg` rows he lands in one go, its victim his snapshot target.** The
  split counts every target in 5 yd of the victim, dodged ones too, so a tank with nobody that close
  takes the whole swing. A fully avoided swing leaves no row and is not counted. The other tank counts
  as in reach when the swing hit it too, whatever its last snapshot says.
- **A recentre is the main tank's `pull` stand**, `round` while it first walks round him, as on the
  way back to `tank`. It is decided as a normal phase opens, from where he
  stands then, and again once he stands still, never from 5 s before Bone Slice resumes until the next
  storm, except in the engage's phase. It ends once he stands within 8 yd of his spot or the tank is on
  the pull point. A pull still open when the swings resume walks the tanks through them. `stood` adds up
  the time before Bone Slice resumes that a tank on a `round` stand, not parked, moved under 0.3 yd
  between samples: a walk round him that Coldflame or the floor's edge held in place. `off` is the time
  from Bone Slice resuming to the phase's end that he was over 8 yd off his spot.
- **`lm.walk` is a tank's walk to its tank stand**, written while it holds one: `full` to the stand,
  `short` to the clear point nearest it while Coldflame covers the stand (on the half of the stand
  facing the tank), `held` with no such point 2.5 yd nearer the stand than the tank, also while it
  waits on one, `wait` while the main tank stands still for the off-tank or, just after a counted
  pull, for him to stop walking, `none` parked. A tank walks through Coldflame on the way; `--recentre` adds up the main tank's `short` and `held` time inside its
  pulls, and its `wait` time per phase, up to its death: a dead bot notes nothing, so its last value
  would run on.
- **The main tank waits for the off-tank** from 2 s before Bone Slice resumes, while he stands within 8 yd
  of his spot: it stops once the off-tank is over 4 yd off and walks on once it is within 3 yd, parked
  on its stand or `held`. `--slices`
  names a lone swing's victim's walk and counts the lone swings in Bone Slice's first 4 s that found him
  within 8 yd of his spot, where that wait applies.
"""
from __future__ import annotations

import bisect
import collections
import pathlib
import statistics
import sys
from typing import NamedTuple

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of, prefix_matches_boss  # noqa: E402
from raidobs.geometry import anchor, dist2, radius, track  # noqa: E402
from raidobs.probes import holder_spans, latch_spans  # noqa: E402
from raidobs.trace import Trace, cheat_uses, clock, combat_deaths, notes, roster_guids  # noqa: E402

SLUG = "lord-marrowgar"
NAME = "Lord Marrowgar"
PHASE = "lm.phase"
STORM = "bonestorm"
NORMAL = "normal"
DUTY = "lm.duty"
ANCHOR = "lm.anchor"
STAND = "lm.stand"
SPIKE = "lm.spike"
DODGE = "lm.dodge"
DEFENSIVE = "lm.defensive"
HUMAN_CALL = "lm.humancall"
COVER = "lm.cover"
OLD_COVER = "icc.cover"
PERSONAL = "icc.personal"
PERSONAL_IDLE = frozenset({"none", "channel", "covered"})
BRAKE = "lm.brake"
# Berserk, and when Bone Slice resumes after the engage and after a storm (EVENT_ENABLE_BONE_SLICE)
BERSERK_MS = 600000
SLICE_DELAY_MS = 10000
# a tank button counts for a window from this long before Bone Slice resumes until this long after
WINDOW_LEAD_MS = 1500
WINDOW_SPAN_MS = 7000
# a cover cast counts for a storm from this long before it starts
COVER_LEAD_MS = 3000
# lm.cover and icc.cover values, RaidCover's order
COVER_KINDS = {1: "aura mastery", 2: "divine sacrifice", 3: "anti magic zone", 4: "divine hymn", 5: "tranquility"}
# cast names, any rank; Divine Guardian is Divine Sacrifice's proc
RAID_COVERS = frozenset({"Aura Mastery", "Divine Sacrifice", "Divine Guardian", "Anti-Magic Zone", "Divine Hymn",
                         "Tranquility"})
TANK_BUTTONS = frozenset({"Last Stand", "Shield Wall", "Divine Protection", "Barkskin", "Frenzied Regeneration",
                          "Survival Instincts", "Anti-Magic Shell", "Vampiric Blood", "Icebound Fortitude"})
TANK_FORMS = {71: "Defensive Stance", 5487: "Bear Form", 9634: "Dire Bear Form"}
FORM_CLASSES = frozenset({1, 11})
BOSS_ENTRY = 36612
SPIKE_ENTRIES = frozenset({36619, 38711, 38712})
IMPALED = 69065
TRICKS_BUFF = 57933
TRICKS_REFRESH_MS = 1000
BONE_SLICE = frozenset({69055, 70814})
# keep equal to ICC_LM_BOSS_SPOT, the bots' stands are built round it
BOSS_SPOT = (-401.37, 2211.14)
PULL = "pull"
ROUND = "round"
WALK = "lm.walk"
WALK_SHORT_OF = "short"
WALK_HELD = "held"
WALK_PARKED = "none"
WALK_WAIT = "wait"
WALK_SHORT = (WALK_SHORT_OF, WALK_HELD)
STILL_YARDS = 0.3
STILL_GAP_MS = 1000
SLICE_RADIUS = 5.0
RESUME_SPAN_MS = 4000
SWING_GAP_MS = 100
AWAY_LIMIT = 8
DEATH_LEAD_MS = 4000
PHASE_DEATH_SPAN_MS = 25000
DUTIES = {"1": "main tank", "2": "off-tank", "3": "inside", "4": "bait"}
DUTY_BAIT = "4"
ANCHOR_SLOTS = {"1": "180", "2": "70", "3": "290"}
STORM_STANDS = ("anchor", "inner", "stack")
DIFFICULTIES = {0: "10N", 1: "25N", 2: "10H", 3: "25H"}
PASS, FAIL, NONE = "PASS", "FAIL", "n/a"
LUSTS = frozenset({"Heroism", "Bloodlust"})
LUST_EARLIEST_MS = 5000
LUST_LATEST_MS = 15000
FROST_AURAS = frozenset({19888, 19897, 19898, 27152, 48945})
COLDFLAME = frozenset({69146, 70823, 70824, 70825})
FROST_SHARE = 0.9
BONE_STORM_HITS = frozenset({69075, 70834, 70835, 70836})
DETERRENCE = 19263
DETERRENCE_COOLDOWN_MS = 90000
HUNTER = 3
PALADIN = 2
WRATH = "Avenging Wrath"
WRATH_COOLDOWN_MS = 180000
COVER_RUNS_MS = {"Divine Sacrifice": 6000, "Divine Guardian": 6000, "Aura Mastery": 6000, "Divine Hymn": 8000,
                 "Tranquility": 8000}
COVER_GAP_MS = 2000
COVER_COOLDOWN_MS = {"Divine Sacrifice": 120000, "Aura Mastery": 120000, "Anti-Magic Zone": 120000,
                     "Divine Hymn": 480000, "Tranquility": 480000}
COVER_WINDOW_MS = 6000
LOW_PCT = 25.0
PERSONAL_SHARE = 0.75
PERSONAL_LEAD_MS = 3000
PERSONAL_LATE_MS = 1000
PERSONAL_CAST_MS = 1000
PERSONAL_SAVES = frozenset({"Last Stand", "Shield Wall", "Enraged Regeneration", "Divine Protection", "Divine Shield",
                            "Lay on Hands", "Hand of Protection", "Barkskin", "Frenzied Regeneration",
                            "Survival Instincts", "Vampiric Blood", "Icebound Fortitude", "Shamanistic Rage", "Evasion",
                            "Cloak of Shadows", "Deterrence", "Pain Suppression", "Desperate Prayer", "Dispersion",
                            "Ice Block"})
HEALTHSTONE = "healthstone"
PERSONAL_OWN_LATE_MS = 2000
SLICE_SHARED = 0.9
STACK_REACH = 8.0
RECENTRE_LIMIT = 8.0
SPIKE_MEDIAN_MS = 8000
BAITS = 2
MELEE_REACH = 23.08
STORM_SETTLE_MS = 3000
LANDING_MS = 1500
LANDING_LOW_PCT = 35.0
FLOOR_Z = 40.5
FLOOR_GAP_MS = 2000
AFTER_STORM_MS = 10000
OUTSIDE_AT_MS = 30000
SET_BEHIND = "set behind"
SACRIFICES = frozenset({"Divine Sacrifice", "Divine Guardian"})


def pull_end(trace: Trace) -> int:
    ends = trace.of("end")
    if ends:
        return ends[-1]["t"]
    return trace.records[-1].get("t", 0) if trace.records else 0


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == SLUG


def phase_steps(trace: Trace) -> list[tuple[str, int, int]]:
    return latch_spans(trace, PHASE, pull_end(trace))


def storms(trace: Trace) -> list[tuple[int, int]]:
    return [(start, stop) for value, start, stop in phase_steps(trace) if value == STORM]


def slice_windows(trace: Trace) -> list[int]:
    """When Bone Slice resumes: 10 s into every `normal` span, unless the next storm cast comes first."""
    return [start + SLICE_DELAY_MS for value, start, stop in phase_steps(trace)
            if value == NORMAL and start + SLICE_DELAY_MS < stop]


def casts_named(trace: Trace, names: frozenset) -> list[tuple[int, int, str]]:
    """`(t, guid, spell name)` for every roster cast of one of `names`, once per ms."""
    roster = roster_guids(trace)
    named = ((rec["t"], rec.get("s"), trace.spells.get(rec.get("sp"), "")) for rec in trace.of("cast")
             if rec.get("s") in roster)
    return sorted({cast for cast in named if cast[2] in names})


def holders_at(trace: Trace, key: str, when: int) -> dict[int, str]:
    """`{guid: value}` for every bot whose `key` held a value other than `0` at `when`."""
    out = {}
    for guid, spans in holder_spans(trace, key, pull_end(trace)).items():
        for value, start, stop in spans:
            if start <= when < stop and value != "0":
                out[guid] = value
    return out


def anchors(trace: Trace, start: int, stop: int) -> dict[str, set[int]]:
    """`{angle: guids}` in slot order for the anchors assigned when the storm in `[start, stop)` began."""
    held = holders_at(trace, ANCHOR, start)
    return {ANCHOR_SLOTS.get(value, value): {guid for guid, slot in held.items() if slot == value}
            for value in sorted(set(held.values()))}


def storm_stands(trace: Trace, start: int, stop: int) -> dict[str, set[int]]:
    """Per storm stand, the bots that held it at some point of the storm."""
    out: dict[str, set[int]] = collections.defaultdict(set)
    for guid, spans in holder_spans(trace, STAND, pull_end(trace)).items():
        for value, span_start, span_stop in spans:
            if value in STORM_STANDS and span_start < stop and span_stop > start:
                out[value].add(guid)
    return dict(out)


def held_values(trace: Trace, key: str, skip: tuple[str, ...] = ()) -> dict[str, set[int]]:
    """Per value of a per-bot key, the bots that held it at some point."""
    out: dict[str, set[int]] = collections.defaultdict(set)
    for guid, spans in holder_spans(trace, key, pull_end(trace)).items():
        for value, _, _ in spans:
            if value not in skip:
                out[value].add(guid)
    return dict(out)


def boss_of(trace: Trace) -> int | None:
    return min((guid for guid, entry in trace.entries.items() if entry == BOSS_ENTRY), default=None)


class Samples:
    def __init__(self, trace: Trace, guids):
        self.rows = track(trace, set(guids), cols=("t", "x", "y", "target", "hp"))
        self.times = {guid: [row[0] for row in rows] for guid, rows in self.rows.items()}

    def at(self, guid: int, when: int):
        times = self.times.get(guid, [])
        index = bisect.bisect_right(times, when)
        return self.rows[guid][index - 1] if index else None

    def after(self, guid: int, when: int):
        times = self.times.get(guid, [])
        index = bisect.bisect_left(times, when)
        return self.rows[guid][index] if index < len(times) else None


def swings(trace: Trace, boss: int) -> list[tuple[int, list[dict]]]:
    out: list[tuple[int, list[dict]]] = []
    rows = sorted((rec for rec in trace.of("dmg") if rec.get("s") == boss and rec.get("sp") in BONE_SLICE),
                  key=lambda rec: rec["t"])
    for rec in rows:
        if out and rec["t"] - out[-1][0] <= SWING_GAP_MS:
            out[-1][1].append(rec)
        else:
            out.append((rec["t"], [rec]))
    return out


def value_at(spans: list[tuple[str, int, int]], when: int, default: str = "none") -> str:
    return next((value for value, start, stop in spans if start <= when < stop), default)


def aim(trace: Trace, target) -> str:
    entry = trace.entries.get(target)
    if not target:
        return "on nothing"
    if entry == BOSS_ENTRY:
        return "on him"
    if entry in SPIKE_ENTRIES:
        return "on a spike"
    return f"on {trace.name(target)}"


def partner_of(samples: Samples, tanks: set[int], victim: int, when: int):
    mine_row = samples.at(victim, when)
    best = None
    for guid in tanks - {victim}:
        row = samples.at(guid, when)
        if not mine_row or not row or row[4] <= 0:
            continue
        gap = dist2(mine_row[1:3], row[1:3])
        if best is None or gap < best[1]:
            best = (guid, gap, row)
    return best


def kilo(amount: int) -> str:
    return f"{round(amount / 1000)}k"


def since_resumed(opens: list[int], when: int) -> int | None:
    index = bisect.bisect_right(opens, when + WINDOW_LEAD_MS)
    return when - opens[index - 1] if index else None


def slice_report(trace: Trace) -> dict:
    boss = boss_of(trace)
    tanks = {guid for guid, role in trace.roles.items() if role == "tank"}
    roster = roster_guids(trace)
    report = {"near": 0, "away": [], "nontank": [0, 0, 0], "loose": [], "splash": [0, 0], "death": None}
    if boss is None:
        return report

    opens = slice_windows(trace)
    samples = Samples(trace, tanks | {boss})
    stands = holder_spans(trace, STAND, pull_end(trace))
    walks = holder_spans(trace, WALK, pull_end(trace))
    tank_dead: dict[int, int] = {}
    for death in combat_deaths(trace):
        if death.get("g") in tanks:
            tank_dead.setdefault(death["g"], death["t"])
    for when, rows in swings(trace, boss):
        boss_row = samples.at(boss, when)
        victim = boss_row[3] if boss_row else None
        if victim in tanks:
            splashed = [rec for rec in rows if rec.get("d") in roster and rec.get("d") not in tanks]
            report["splash"][0] += len(splashed)
            report["splash"][1] += sum(1 for rec in splashed if rec.get("ok", 0) > 0)
            partner = partner_of(samples, tanks, victim, when)
            if partner and (partner[1] <= SLICE_RADIUS or any(rec.get("d") == partner[0] for rec in rows)):
                report["near"] += 1
                continue
            taken = sum(rec.get("a", 0) + rec.get("ab", 0) for rec in rows if rec.get("d") == victim)
            since = since_resumed(opens, when)
            walk = value_at(walks[victim], when) if victim in walks else None
            on_spot = dist2(boss_row[1:3], BOSS_SPOT) <= RECENTRE_LIMIT
            if partner:
                guid, gap, row = partner
                report["away"].append((when, victim, taken, guid, gap, aim(trace, row[3]),
                                       value_at(stands.get(guid, []), when), since, walk, on_spot))
            else:
                report["away"].append((when, victim, taken, None, None, "", "", since, walk, on_spot))
        elif victim in roster:
            kills = sum(1 for rec in rows if rec.get("ok", 0) > 0)
            report["nontank"][0] += 1
            report["nontank"][1] += len(rows)
            report["nontank"][2] += kills
            if all(tank_dead.get(guid, when + 1) > when for guid in tanks):
                report["loose"].append((when, victim, len(rows), kills))

    dead = next((death for death in combat_deaths(trace) if death.get("g") in tanks), None)
    if dead:
        when, victim = dead["t"], dead["g"]
        hits = [rec.get("a", 0) + rec.get("ab", 0) for rec in trace.of("dmg")
                if rec.get("s") == boss and rec.get("d") == victim and when - DEATH_LEAD_MS <= rec["t"] <= when]
        partner = partner_of(samples, tanks, victim, when - 1)
        state = None
        if partner:
            guid, gap, row = partner
            state = (guid, gap, aim(trace, row[3]), value_at(stands.get(guid, []), when))
        report["death"] = (when, victim, hits, state)
    return report


class Recentre(NamedTuple):
    start: int
    off_at_start: float | None
    pulls: list[tuple[int, int]]
    off_at_slice: float | None
    swings_in_pull: int
    walks: list[dict[str, int]]
    deaths: int
    stood: int
    waited: int
    off_after: int


def overlap(spans: list[tuple[str, int, int]], value: str, low: int, high: int) -> int:
    return sum(max(0, min(stop, high) - max(start, low)) for held, start, stop in spans if held == value)


def cut_at_deaths(trace: Trace, spans_of: dict[int, list[tuple[str, int, int]]]) -> dict[int, list]:
    died = collections.defaultdict(list)
    for death in combat_deaths(trace):
        died[death["g"]].append(death["t"])
    return {guid: [(value, start, min([stop] + [when for when in died.get(guid, ()) if start <= when < stop]))
                   for value, start, stop in spans]
            for guid, spans in spans_of.items()}


def recentres(trace: Trace) -> list[Recentre]:
    boss = boss_of(trace)
    if boss is None:
        return []
    end = pull_end(trace)
    stands = holder_spans(trace, STAND, end)
    walkers = {guid for guid, spans in stands.items() if any(value == ROUND for value, _, _ in spans)}
    samples = Samples(trace, {boss} | walkers)
    pulls = sorted((start, stop, guid) for guid, spans in stands.items()
                   for value, start, stop in spans if value == PULL)
    walked = cut_at_deaths(trace, holder_spans(trace, WALK, end))
    hits = [when for when, _ in swings(trace, boss)]
    died = [death["t"] for death in combat_deaths(trace)]

    def off(when: int) -> float | None:
        row = samples.at(boss, when) or next(iter(samples.rows.get(boss, [])), None)
        return dist2(row[1:3], BOSS_SPOT) if row else None

    def off_after(low: int, high: int) -> int:
        if low >= high:
            return 0
        first = samples.at(boss, low)
        rows = ([(low, *first[1:])] if first else []) + [row for row in samples.rows.get(boss, [])
                                                          if low < row[0] < high]
        return sum(there[0] - here[0] for here, there in zip(rows, rows[1:] + [(high,)])
                   if dist2(here[1:3], BOSS_SPOT) > RECENTRE_LIMIT)

    def stood(low: int, high: int) -> int:
        total = 0
        for guid in walkers:
            rows = [row for row in samples.rows.get(guid, []) if low <= row[0] < high]
            for here, there in zip(rows, rows[1:]):
                if (there[0] - here[0] <= STILL_GAP_MS and dist2(here[1:3], there[1:3]) < STILL_YARDS
                        and value_at(stands.get(guid, []), here[0]) == ROUND
                        and value_at(walked.get(guid, []), here[0]) not in (WALK_PARKED, WALK_WAIT)):
                    total += there[0] - here[0]
        return total

    out = []
    for value, start, stop in phase_steps(trace):
        if value != NORMAL:
            continue
        owned = [(low, high, guid) for low, high, guid in pulls if start <= low < stop]
        spans = [(low, high) for low, high, _ in owned]
        walks = [{kind: overlap(walked.get(guid, []), kind, low, high) for kind in WALK_SHORT}
                 for low, high, guid in owned]
        resume = start + SLICE_DELAY_MS
        during = sum(1 for when in hits if any(low <= when < high for low, high in spans))
        dead = sum(1 for when in died if start <= when < min(stop, start + PHASE_DEATH_SPAN_MS))
        waited = sum(overlap(spans_of, WALK_WAIT, start, stop) for spans_of in walked.values())
        out.append(Recentre(start, off(start), spans, off(resume) if resume < stop else None, during, walks, dead,
                            stood(start, min(stop, resume)), waited, off_after(resume, stop)))
    return out


def yards(value: float | None) -> str:
    return "?" if value is None else f"{value:.1f} yd"


def show_recentre(trace: Trace) -> None:
    print("RECENTRE")
    if not mine(trace):
        return
    rows = recentres(trace)
    if not rows:
        print("  no boss or no normal phase in this pull")
        return
    late = 0
    print(f"    {'normal from':>11}  {'off spot':>8}  {'off at slice':>12}  {'in pull':>7}  {'dead':>4}  pulls")
    for start, off_start, spans, off_slice, during, walks, dead, still, waited, away in rows:
        late += sum(1 for _, high in spans if high > start + SLICE_DELAY_MS)
        pulled = ", ".join(f"+{(low - start) / 1000:.1f}s to +{(high - start) / 1000:.1f}s"
                           + (f" held {walk[WALK_HELD] / 1000:.1f}s" if walk[WALK_HELD] else "")
                           for (low, high), walk in zip(spans, walks)) or "none"
        if still:
            pulled += f"; stood {still / 1000:.1f}s"
        if waited:
            pulled += f"; waited {waited / 1000:.1f}s"
        if away:
            pulled += f"; off {away / 1000:.1f}s"
        at_slice = "-" if off_slice is None else yards(off_slice)
        print(f"    {clock(start):>11}  {yards(off_start):>8}  {at_slice:>12}  {during:>7}  {dead:>4}  {pulled}")
    total = sum(len(row.pulls) for row in rows)
    swung = sum(row.swings_in_pull for row in rows)
    print(f"  {total} pull(s), {late} still open when Bone Slice resumed; {swung} swing(s) landed during a pull")
    print(f"  {sum(row.deaths for row in rows)} death(s) in the first {PHASE_DEATH_SPAN_MS // 1000} s of a phase")
    worst = max(rows, key=lambda row: row.stood)
    if worst.stood:
        print(f"  main tank stood still on a round walk before Bone Slice resumed: "
              f"{sum(row.stood for row in rows) / 1000:.1f}s, worst {worst.stood / 1000:.1f}s from {clock(worst.start)}")
    longest = max(rows, key=lambda row: row.waited)
    if longest.waited:
        print(f"  main tank waited for the off-tank: {sum(row.waited for row in rows) / 1000:.1f}s, "
              f"worst {longest.waited / 1000:.1f}s from {clock(longest.start)}")
    farthest = max(rows, key=lambda row: row.off_after)
    if farthest.off_after:
        print(f"  he was over {RECENTRE_LIMIT:g} yd off his spot after Bone Slice resumed: "
              f"{sum(row.off_after for row in rows) / 1000:.1f}s, worst {farthest.off_after / 1000:.1f}s "
              f"from {clock(farthest.start)}")
    if notes(trace, WALK):
        spent = {kind: sum(walk[kind] for row in rows for walk in row.walks) / 1000 for kind in WALK_SHORT}
        print(f"  Coldflame on the pull point: walked short {spent[WALK_SHORT_OF]:.1f}s, "
              f"held {spent[WALK_HELD]:.1f}s")


def duties(trace: Trace) -> dict[str, set[int]]:
    return {DUTIES.get(value, value): guids for value, guids in held_values(trace, DUTY, ("0",)).items()}


def dodges(trace: Trace) -> dict[int, collections.Counter]:
    """Per bot, how often it took each dodge branch. `move N` counts under `move`."""
    out: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
    for rec in notes(trace, DODGE):
        value = str(rec.get("txt", ""))
        if value != "clear":
            out[rec["g"]][value.split(" ")[0]] += 1
    return dict(out)


def own_cheats(trace: Trace) -> list[tuple[str, dict]]:
    rows = [(key, entry) for key, entry in cheat_uses(trace).items()
            if prefix_matches_boss(key.partition(".")[0], SLUG)]
    return sorted(rows, key=lambda row: (row[1]["first"], row[0]))


def names(trace: Trace, guids) -> str:
    return ", ".join(sorted(trace.name(guid) for guid in guids)) or "nobody"


def show_banner(trace: Trace) -> None:
    end = pull_end(trace)
    outcome = trace.of("end")[-1].get("out", "?") if trace.of("end") else "no end record"
    diff = DIFFICULTIES.get(trace.header.get("diff"), "?")
    print(f"{encounter_of(trace)} {diff}  {outcome} at {clock(end)}  {len(combat_deaths(trace))} death(s)")
    if not mine(trace):
        print(f"  not a {NAME} pull, every section below reads empty")


def show_phases(trace: Trace) -> None:
    print("PHASES")
    if not mine(trace):
        return
    steps = phase_steps(trace)
    if not steps:
        print(f"  {PHASE} never written")
        return
    print(f"    {'from':>9}  {'held':>9}  phase")
    for value, start, stop in steps:
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {value}")

    end = pull_end(trace)
    spare = f"{clock(BERSERK_MS - end)} to spare" if end < BERSERK_MS else f"{clock(end - BERSERK_MS)} past it"
    print(f"  Berserk at {clock(BERSERK_MS)}, pull ended at {clock(end)}: {spare}")


def show_duties(trace: Trace) -> None:
    print("DUTIES")
    if not mine(trace):
        return
    held = duties(trace)
    if not held:
        print(f"  {DUTY} never written")
        return
    for value in sorted(held):
        print(f"  {value:<10} {names(trace, held[value])}")


def show_storms(trace: Trace) -> None:
    print("BONE STORMS")
    if not mine(trace):
        return
    spans = storms(trace)
    if not spans:
        print("  no Bone Storm in this pull")
        return
    for index, (start, stop) in enumerate(spans, 1):
        slots = anchors(trace, start, stop)
        drawn = "; ".join(f"{slot}: {names(trace, guids)}" for slot, guids in slots.items()) or "none"
        stood = storm_stands(trace, start, stop)
        print(f"  {index}  {clock(start)} for {clock(stop - start)}  anchors {drawn}")
        for stand in STORM_STANDS:
            if stand in stood:
                print(f"       on the {stand}: {names(trace, stood[stand])}")


class StormPace(NamedTuple):
    start: int
    seen: int
    reached: int
    outside: set[int]
    covers: list[tuple[int, str]]
    low: dict[int, float]


class Pace(NamedTuple):
    storms: list[StormPace]
    falls: list[tuple[int, int, int]]
    baits: set[int]
    walked: dict[str, float]
    behind: int


def falls(living: dict[int, list[tuple]]) -> list[tuple[int, int, int]]:
    """`(guid, first, last)` per time a living bot was under the floor, episodes under 2 s apart merged."""
    out: list[tuple[int, int, int]] = []
    for guid, rows in living.items():
        last = None
        for when, _, _, z, _ in rows:
            if when <= 0 or z >= FLOOR_Z:
                continue
            if last is not None and when - last <= FLOOR_GAP_MS:
                out[-1] = (guid, out[-1][1], when)
            else:
                out.append((guid, when, when))
            last = when
    return sorted(out, key=lambda row: row[1])


def pace(trace: Trace) -> Pace | None:
    boss = boss_of(trace)
    if boss is None:
        return None
    roster = roster_guids(trace) - trace.humans
    him = Samples(trace, {boss})
    rows = track(trace, roster, cols=("t", "x", "y", "z", "hp"))
    living = {guid: [row for row in mine_rows if row[4] > 0] for guid, mine_rows in rows.items()}
    duty = holder_spans(trace, DUTY, pull_end(trace))
    spiked = impaled(trace)
    casts = casts_named(trace, RAID_COVERS)

    out = []
    for start, stop in storms(trace):
        anchored = holders_at(trace, ANCHOR, start).keys()
        seen = reached = 0
        outside = set()
        low = {}
        for guid, mine_rows in living.items():
            for when, x, y, _, hp in mine_rows:
                if not start <= when < stop:
                    continue
                if when <= start + LANDING_MS and hp < low.get(guid, 101.0):
                    low[guid] = hp
                if guid in anchored or holds(spiked, guid, when):
                    continue
                if when >= start + STORM_SETTLE_MS and dist2((x, y), BOSS_SPOT) > radius("LM_STORM_INSIDE"):
                    outside.add(guid)
                at = him.at(boss, when)
                if at and trace.role(guid) == "melee":
                    seen += 1
                    reached += dist2((x, y), at[1:3]) <= MELEE_REACH
        up = [(when, name) for when, _, name in casts
              if when <= start and start < when + COVER_RUNS_MS.get(name, 0)]
        out.append(StormPace(start, seen, reached, outside, up, low))

    walked = collections.Counter()
    for value, start, stop in phase_steps(trace):
        after = start > OUTSIDE_AT_MS
        for mine_rows in living.values():
            for here, there in zip(mine_rows, mine_rows[1:]):
                if not start <= here[0] < stop or there[0] - here[0] > STILL_GAP_MS * 2:
                    continue
                kind = "storm" if value != NORMAL else \
                    "after" if after and here[0] < start + AFTER_STORM_MS else "between"
                walked[kind] += dist2(here[1:3], there[1:3])
    behind = sum(1 for rec in trace.of("move") if rec.get("by") == SET_BEHIND and rec.get("ok", 1)
                 and value_at(duty.get(rec.get("g"), []), rec["t"]) == "3")
    baits = {guid for guid, value in holders_at(trace, DUTY, OUTSIDE_AT_MS).items() if value == DUTY_BAIT}
    return Pace(out, falls(living), baits, dict(walked), behind)


def show_pace(trace: Trace) -> None:
    print("PACE")
    if not mine(trace):
        return
    row = pace(trace)
    if row is None:
        print("  no boss in this pull")
        return
    for index, storm in enumerate(row.storms, 1):
        share = f"{storm.reached / storm.seen:.0%}" if storm.seen else "?"
        print(f"  storm {index} {clock(storm.start)}  melee in his reach {share} of it; off the inside: "
              f"{names(trace, storm.outside)}")
        covers = ", ".join(f"{name} {(when - storm.start) / 1000:+.1f}s" for when, name in storm.covers) or "none"
        under = [guid for guid, hp in storm.low.items() if hp < LANDING_LOW_PCT]
        lowest = min(storm.low.values(), default=None)
        print(f"    as it lands  up: {covers}; lowest bot {'?' if lowest is None else f'{lowest:.0f}%'}, "
              f"{len(under)} under {LANDING_LOW_PCT:g}%")
    spent = sum(last - first for _, first, last in row.falls)
    print(f"  under the floor {len(row.falls)} time(s), {seconds(spent)}" + (": " + ", ".join(
        f"{trace.name(guid)} {clock(first)}" for guid, first, _ in row.falls[:AWAY_LIMIT]) if row.falls else ""))
    walked = {kind: row.walked.get(kind, 0.0) for kind in ("between", "storm", "after")}
    print(f"  outside {len(row.baits)}: {names(trace, row.baits)}")
    print(f"  walked {sum(walked.values()):.0f} yd by all: {walked['between']:.0f} between storms, "
          f"{walked['storm']:.0f} in them and their casts, {walked['after']:.0f} in the "
          f"{AFTER_STORM_MS // 1000} s after")
    print(f"  set behind moved inside bots {row.behind} time(s)")


def show_spikes(trace: Trace) -> None:
    print("SPIKES")
    if not mine(trace):
        return
    held = held_values(trace, SPIKE)
    if not held:
        print(f"  {SPIKE} never written")
        return
    for value in sorted(held):
        print(f"  {value:<8} {names(trace, held[value])}")


def aura_spans(trace: Trace, spells: frozenset) -> list[tuple[int, int, int]]:
    """`(guid, start, stop)` per roster member and caster holding one of `spells`: from the aura to its
    removal, else to the member's death or the pull's end."""
    roster = roster_guids(trace)
    deaths = collections.defaultdict(list)
    for rec in trace.of("death"):
        deaths[rec.get("g")].append(rec["t"])
    end = pull_end(trace)
    opened: dict[tuple[int, int], int] = {}
    spans = []
    for rec in sorted(trace.of("aura"), key=lambda rec: rec["t"]):
        if rec.get("sp") not in spells or rec.get("d") not in roster:
            continue
        key = (rec["d"], rec.get("s"))
        if not rec.get("r"):
            opened.setdefault(key, rec["t"])
        elif key in opened:
            spans.append((rec["d"], opened.pop(key), rec["t"]))
    for (guid, _), start in opened.items():
        stop = min((when for when in deaths[guid] if when >= start), default=end)
        spans.append((guid, start, stop))
    return sorted(spans, key=lambda span: (span[1], span[0]))


def impaled(trace: Trace) -> list[tuple[int, int, int]]:
    return aura_spans(trace, frozenset({IMPALED}))


def impaled_by_role(trace: Trace) -> dict[str, list[tuple[int, int, int]]]:
    out: dict[str, list[tuple[int, int, int]]] = {"healers": [], "others": []}
    for span in impaled(trace):
        out["healers" if trace.role(span[0]) == "heal" else "others"].append(span)
    return out


def seconds(ms: float) -> str:
    return f"{ms / 1000:.1f}s"


def show_impaled(trace: Trace) -> None:
    print("IMPALED")
    if not mine(trace):
        return
    split = impaled_by_role(trace)
    if not any(split.values()):
        print("  nobody was Impaled")
        return
    for label, spans in split.items():
        if not spans:
            print(f"  {label:<8} none")
            continue
        lengths = sorted(stop - start for _, start, stop in spans)
        print(f"  {label:<8} {len(spans)} spans, median {seconds(statistics.median(lengths))}, "
              f"total {seconds(sum(lengths))}, longest {seconds(lengths[-1])}")
    for guid, start, stop in split["healers"]:
        print(f"    {clock(start)}  {trace.name(guid)} {seconds(stop - start)}")


def show_dodges(trace: Trace) -> None:
    print("COLDFLAME DODGES")
    if not mine(trace):
        return
    rows = dodges(trace)
    if not rows:
        print("  no bot dodged")
        return
    for guid, counts in sorted(rows.items(), key=lambda row: trace.name(row[0])):
        line = "  ".join(f"{branch} {count}" for branch, count in sorted(counts.items()))
        print(f"  {trace.name(guid):<16} {line}")


def show_defensives(trace: Trace) -> None:
    print("TANK DEFENSIVES")
    if not mine(trace):
        return
    opens = slice_windows(trace)
    if not opens:
        print("  no Bone Slice window in this pull")
        return
    casts = casts_named(trace, TANK_BUTTONS)
    picks = [rec for rec in notes(trace, DEFENSIVE) if rec.get("txt") != "idle"]
    spent_in = set()
    covered = 0
    for index, opened in enumerate(opens, 1):
        low, high = opened - WINDOW_LEAD_MS, opened + WINDOW_SPAN_MS
        spent = [cast for cast in casts if low <= cast[0] <= high]
        spent_in.update(spent)
        covered += bool(spent)
        offered = collections.Counter(f"{trace.name(rec['g'])} {rec['txt']}" for rec in picks
                                      if low <= rec["t"] <= high)
        print(f"  {index}  Bone Slice from {clock(opened)}")
        print("      cast     " + (", ".join(f"{name} {trace.name(guid)} {(when - opened) / 1000:+.1f}s"
                                              for when, guid, name in spent) or "none"))
        if offered:
            print("      offered  " + ", ".join(f"{what} x{count}" for what, count in sorted(offered.items())))
    elsewhere = [cast for cast in casts if cast not in spent_in]
    if elsewhere:
        print("  off the windows  " + ", ".join(f"{name} {trace.name(guid)} {clock(when)}"
                                                 for when, guid, name in elsewhere))
    calls = notes(trace, HUMAN_CALL)
    if calls:
        print("  calls to a human tank  " + ", ".join(f"{rec['txt']} {clock(rec['t'])}" for rec in calls))
    print(f"\n  {covered} of {len(opens)} windows saw a tank button; a window opens 10 s into each normal phase")


def show_covers(trace: Trace) -> None:
    print("STORM COVER")
    if not mine(trace):
        return
    spans = storms(trace)
    if not spans:
        print("  no Bone Storm in this pull")
        return
    casts = casts_named(trace, RAID_COVERS)
    deals = sorted((rec for key in (COVER, OLD_COVER) for rec in notes(trace, key)
                    if str(rec.get("txt", "")).isdigit() and int(rec["txt"])), key=lambda rec: rec["t"])
    for index, (start, stop) in enumerate(spans, 1):
        low = start - COVER_LEAD_MS
        raid = [cast for cast in casts if low <= cast[0] <= stop]
        dealt = [(rec.get("g"), COVER_KINDS.get(int(rec["txt"]), rec["txt"])) for rec in deals
                 if low <= rec["t"] <= stop]
        print(f"  {index}  {clock(start)} for {clock(stop - start)}")
        print("      dealt    " + (", ".join(f"{trace.name(guid)} {kind}" for guid, kind in dealt) or "none"))
        print("      cast     " + (", ".join(f"{name} {trace.name(guid)} {(when - start) / 1000:+.1f}s"
                                              for when, guid, name in raid) or "none"))


def partner_text(trace: Trace, guid, gap, aimed: str, stand: str) -> str:
    if guid is None:
        return "no other tank alive"
    return f"{trace.name(guid)} {gap:.1f} yd off, {aimed}, stand {stand}"


def show_slices(trace: Trace) -> None:
    print("BONE SLICE")
    if not mine(trace):
        return
    report = slice_report(trace)
    away = report["away"]
    alone = sum(1 for row in away if row[3] is None)
    on_spike = sum(1 for row in away if row[5] == "on a spike")
    standless = sum(1 for row in away if row[3] is not None and row[6] == "none")
    resumed = [row for row in away if row[3] is not None and row[7] is not None and row[7] < RESUME_SPAN_MS]
    on_spot = sum(1 for row in resumed if row[9])
    print(f"  {report['near'] + len(away)} swings at a tank: the other tank within {SLICE_RADIUS:g} yd "
          f"{report['near']}, farther {len(away) - alone} (in Bone Slice's first {RESUME_SPAN_MS // 1000} s "
          f"{len(resumed)}, {on_spot} with him within {RECENTRE_LIMIT:g} yd of his spot; on a spike {on_spike}, "
          f"holding no stand {standless}), dead {alone}")
    for when, victim, taken, guid, gap, aimed, stand, since, walk, _ in away[:AWAY_LIMIT]:
        partner = partner_text(trace, guid, gap, aimed, stand)
        after = "" if since is None else f" {since / 1000:+.1f}s"
        walked = "" if walk is None else f", walk {walk}"
        print(f"    {clock(when)}{after}  {trace.name(victim)} took {kilo(taken)}{walked}; {partner}")
    if len(away) > AWAY_LIMIT:
        print(f"    ... {len(away) - AWAY_LIMIT} more")
    splashed, splash_kills = report["splash"]
    print(f"  non-tanks hit beside a tank {splashed}, killed {splash_kills}")
    count, hits, kills = report["nontank"]
    print(f"  swings at a non-tank {count} ({len(report['loose'])} with every tank alive): {hits} hits, "
          f"{kills} killed")
    if report["death"] is None:
        print("  no tank died")
        return
    when, victim, hits_taken, state = report["death"]
    taken = " ".join(kilo(amount) for amount in hits_taken) or "nothing from him"
    other = partner_text(trace, *state) if state else "no other tank alive"
    print(f"  first tank death  {trace.name(victim)} {clock(when)} after {taken}; {other}")


class TankForm(NamedTuple):
    guid: int
    duty: str
    gained: tuple[int, str] | None
    died_without: int | None
    swings: list[int]


def tank_forms(trace: Trace) -> list[TankForm]:
    boss = boss_of(trace)
    held = duties(trace)
    classes = {member["g"]: member.get("c") for member in trace.header.get("roster", [])}
    out = []
    for duty in (DUTIES["1"], DUTIES["2"]):
        for guid in sorted(held.get(duty, ())):
            if classes.get(guid) not in FORM_CLASSES:
                continue
            gains = sorted((rec["t"], rec["sp"]) for rec in trace.of("aura")
                           if rec.get("d") == guid and rec.get("sp") in TANK_FORMS and not rec.get("r")
                           and rec["t"] >= 0)
            gained = (gains[0][0], TANK_FORMS[gains[0][1]]) if gains else None
            death = min((rec for rec in trace.of("death") if rec.get("g") == guid), key=lambda rec: rec["t"],
                        default=None)
            bare = death is not None and not any(aura[0] in TANK_FORMS for aura in death.get("auras", []))
            died_without = death["t"] if bare else None
            stops = [when for when in (gained[0] if gained else None, died_without) if when is not None]
            swings = [rec.get("a", 0) + rec.get("ab", 0) for rec in trace.of("dmg")
                      if stops and rec.get("s") == boss and rec.get("d") == guid and not rec.get("sp")
                      and 0 <= rec["t"] <= min(stops)]
            out.append(TankForm(guid, duty, gained, died_without, swings))
    return out


def show_stance(trace: Trace) -> None:
    print("TANK STANCE")
    if not mine(trace):
        return
    rows = tank_forms(trace)
    if not rows:
        print("  no warrior or druid tank")
        return
    for guid, duty, gained, died_without, swings in rows:
        line = f"  {trace.name(guid):<12} {duty:<10}"
        taken = f"{len(swings)} plain swing(s), {kilo(sum(swings))}"
        if died_without is not None and (gained is None or died_without < gained[0]):
            later = f"; {gained[1]} from {clock(gained[0])}" if gained else ""
            print(f"{line} died {clock(died_without)} out of stance or form, after {taken}{later}")
        elif gained is not None:
            print(f"{line} {gained[1]} from {clock(gained[0])}, {taken} before it")
        else:
            print(f"{line} gained none in the pull")


def brake_spans(trace: Trace) -> dict[int, list[tuple[int, int]]]:
    """Per damage dealer, the `(start, stop)` spans `lm.brake` held it off him."""
    out = {}
    for guid, spans in holder_spans(trace, BRAKE, pull_end(trace)).items():
        held = [(start, stop) for value, start, stop in spans if value == "1"]
        if held:
            out[guid] = held
    return out


def tricks_off_tank(trace: Trace) -> list[tuple[int, int]]:
    """`(when, guid)` per Tricks of the Trade buff landing on a roster member that is not a tank, a refresh
    within `TRICKS_REFRESH_MS` of the last one ending counted once."""
    out = []
    ended: dict[int, int] = {}
    for guid, start, stop in aura_spans(trace, frozenset({TRICKS_BUFF})):
        if trace.role(guid) == "tank":
            continue
        if guid not in ended or start - ended[guid] > TRICKS_REFRESH_MS:
            out.append((start, guid))
        ended[guid] = max(stop, ended.get(guid, stop))
    return out


def show_brake(trace: Trace) -> None:
    print("THREAT BRAKE")
    if not mine(trace):
        return
    held = brake_spans(trace)
    if held:
        rows = sorted(held.items(), key=lambda row: -sum(stop - start for start, stop in row[1]))
        print("  held  " + ", ".join(f"{trace.name(guid)} {len(spans)}x {seconds(sum(b - a for a, b in spans))}"
                                     for guid, spans in rows))
    else:
        print("  no damage dealer held")
    tricks = tricks_off_tank(trace)
    print(f"  Tricks of the Trade on a non-tank: {len(tricks)}" +
          ("  " + ", ".join(f"{clock(when)} {trace.name(guid)}" for when, guid in tricks[:AWAY_LIMIT])
           if tricks else ""))
    loose = slice_report(trace)["loose"]
    print(f"  swings at a non-tank with every tank alive: {len(loose)}")
    for when, victim, hits, kills in loose[:AWAY_LIMIT]:
        print(f"    {clock(when)}  {trace.name(victim)} ({trace.role(victim)}) {hits} hit(s), {kills} killed")
    if len(loose) > AWAY_LIMIT:
        print(f"    ... {len(loose) - AWAY_LIMIT} more")


class GuideLine(NamedTuple):
    tactic: str
    value: str
    verdict: str
    rule: str


def roster_classes(trace: Trace) -> dict[int, int]:
    return {member["g"]: member.get("c") for member in trace.header.get("roster", [])}


def holds(spans: list[tuple[int, int, int]], guid: int, when: int) -> bool:
    return any(owner == guid and start <= when < stop for owner, start, stop in spans)


def coldflame_ticks(trace: Trace, guids=None) -> list[dict]:
    roster = roster_guids(trace) if guids is None else guids
    return [rec for rec in trace.of("dmg") if rec.get("sp") in COLDFLAME and rec.get("d") in roster]


def storm_soaks(trace: Trace, start: int, stop: int) -> set[int]:
    held = anchors(trace, start, stop)
    return held.get(ANCHOR_SLOTS["2"], set()) | held.get(ANCHOR_SLOTS["3"], set())


def verdict(ok: bool) -> str:
    return PASS if ok else FAIL


def guide_heroism(trace: Trace) -> GuideLine:
    parked = radius("LM_LUST_TANK_PARKED")
    rule = (f"from {LUST_EARLIEST_MS // 1000} s with the main tank within {parked:g} yd of its spot, or from "
            f"{LUST_LATEST_MS // 1000} s")
    casts = casts_named(trace, LUSTS)
    if not casts:
        return GuideLine("heroism", "none cast", NONE, rule)
    when, _, name = casts[0]
    tank = next((guid for guid, value in holders_at(trace, DUTY, when).items() if value == "1"), None)
    samples = Samples(trace, {tank}) if tank is not None else None
    rows = [row for row in (samples.at(tank, when), samples.after(tank, when)) if row] if samples else []
    spot = anchor("ICC_LM_TANK_SPOT")[:2]
    off = min((dist2(row[1:3], spot) for row in rows), default=None)
    ok = when >= LUST_LATEST_MS or (when >= LUST_EARLIEST_MS and off is not None and off <= parked)
    return GuideLine("heroism", f"{name} {clock(when)}, main tank {yards(off)} off its spot", verdict(ok), rule)


def guide_slice_shared(trace: Trace) -> GuideLine:
    rule = f"{SLICE_SHARED:.0%} of his swings at a tank find the other tank within {SLICE_RADIUS:g} yd"
    report = slice_report(trace)
    total = report["near"] + len(report["away"])
    if not total:
        return GuideLine("slice shared", "no swing at a tank", NONE, rule)
    return GuideLine("slice shared", f"{report['near']} of {total}", verdict(report["near"] >= SLICE_SHARED * total),
                     rule)


def guide_slice_clear(trace: Trace) -> GuideLine:
    rule = f"no non-tank hit by a swing at a tank, so nobody else within {SLICE_RADIUS:g} yd of it"
    report = slice_report(trace)
    if not report["near"] + len(report["away"]):
        return GuideLine("slice clear", "no swing at a tank", NONE, rule)
    hits, kills = report["splash"]
    return GuideLine("slice clear", f"{hits} non-tank hit(s), {kills} killed", verdict(not hits), rule)


def guide_stack(trace: Trace) -> GuideLine:
    rule = f"no Coldflame tick on an inside bot within {STACK_REACH:g} yd of him, off a spike, in a normal phase"
    inner = duties(trace).get(DUTIES["3"], set())
    boss = boss_of(trace)
    if not inner or boss is None:
        return GuideLine("stack inside", "nobody inside", NONE, rule)
    normal = [(start, stop) for value, start, stop in phase_steps(trace) if value == NORMAL]
    spiked = impaled(trace)
    samples = Samples(trace, inner | {boss})

    def stacked(rec: dict) -> bool:
        me, him = samples.at(rec["d"], rec["t"]), samples.at(boss, rec["t"])
        return bool(me and him) and dist2(me[1:3], him[1:3]) <= STACK_REACH and not holds(spiked, rec["d"], rec["t"])

    ticks = [rec for rec in coldflame_ticks(trace, inner)
             if any(start <= rec["t"] < stop for start, stop in normal) and stacked(rec)]
    return GuideLine("stack inside", f"{len(ticks)} tick(s) on {len({rec['d'] for rec in ticks})} bot(s)",
                     verdict(not ticks), rule)


def guide_baits(trace: Trace) -> GuideLine:
    rule = f"{BAITS} baits at range (user's call), more only for further hunters"
    count = sum(1 for value in holders_at(trace, DUTY, LUST_EARLIEST_MS).values() if value == DUTY_BAIT)
    hunters = sum(1 for guid in holders_at(trace, DUTY, LUST_EARLIEST_MS) if roster_classes(trace).get(guid) == HUNTER)
    return GuideLine("baits at range", str(count), verdict(count == max(BAITS, hunters)), rule)


def guide_frost(trace: Trace) -> GuideLine:
    rule = f"{FROST_SHARE:.0%} of Coldflame ticks off a spike land on a member under a Frost Resistance Aura"
    spiked = impaled(trace)
    ticks = [rec for rec in coldflame_ticks(trace) if not holds(spiked, rec["d"], rec["t"])]
    if not ticks:
        return GuideLine("frost aura", "no Coldflame tick off a spike", NONE, rule)
    spans = aura_spans(trace, FROST_AURAS)
    under = sum(1 for rec in ticks if holds(spans, rec["d"], rec["t"]))
    total = sum(rec.get("a", 0) + rec.get("ab", 0) + rec.get("rs", 0) for rec in ticks)
    resisted = sum(rec.get("rs", 0) for rec in ticks) / total if total else 0.0
    return GuideLine("frost aura", f"{under} of {len(ticks)} ticks under it, {resisted:.0%} resisted",
                     verdict(under >= FROST_SHARE * len(ticks)), rule)


def guide_spikes(trace: Trace) -> GuideLine:
    rule = f"Impaled median at most {seconds(SPIKE_MEDIAN_MS)}"
    spans = impaled(trace)
    if not spans:
        return GuideLine("spikes", "nobody Impaled", NONE, rule)
    median = statistics.median(stop - start for _, start, stop in spans)
    return GuideLine("spikes", f"median {seconds(median)} over {len(spans)}", verdict(median <= SPIKE_MEDIAN_MS),
                     rule)


def guide_healer_spikes(trace: Trace) -> GuideLine:
    rule = "a healer's spike dies no later than the others, by median"
    split = impaled_by_role(trace)
    if not split["healers"] or not split["others"]:
        return GuideLine("healer spikes", "no healer and other spikes to compare", NONE, rule)
    medians = {label: statistics.median(stop - start for _, start, stop in spans) for label, spans in split.items()}
    return GuideLine("healer spikes", f"healers {seconds(medians['healers'])}, others {seconds(medians['others'])}",
                     verdict(medians["healers"] <= medians["others"]), rule)


def guide_soaks(trace: Trace) -> GuideLine:
    rule = "the 70 and 290 anchors go to hunters, as many as the raid has alive, up to two"
    spans = storms(trace)
    if not spans:
        return GuideLine("hunter soaks", "no Bone Storm", NONE, rule)
    classes = roster_classes(trace)
    parts = []
    ok = True
    for index, (start, stop) in enumerate(spans, 1):
        hunters = {guid for guid in holders_at(trace, DUTY, start) if classes.get(guid) == HUNTER}
        soaks = storm_soaks(trace, start, stop)
        got = len(soaks & hunters)
        ok = ok and got >= min(2, len(hunters))
        parts.append(f"{index}: {got} of {len(soaks)} with {len(hunters)} alive")
    return GuideLine("hunter soaks", "; ".join(parts), verdict(ok), rule)


def guide_deterrence(trace: Trace) -> GuideLine:
    reach = radius("LM_STORM_FULL_TICK")
    rule = (f"every hunter soak he comes within {reach:g} yd of, off a spike and with Deterrence off its "
            f"{DETERRENCE_COOLDOWN_MS // 1000} s cooldown, uses it that storm, at most one Bone Storm tick landing "
            f"under each")
    classes = roster_classes(trace)
    boss = boss_of(trace)
    spans = storms(trace)
    hunters = {guid for start, stop in spans for guid in storm_soaks(trace, start, stop)
               if classes.get(guid) == HUNTER}
    if boss is None or not hunters:
        return GuideLine("deterrence", "no hunter soak", NONE, rule)
    samples = Samples(trace, hunters | {boss})
    deterred = aura_spans(trace, frozenset({DETERRENCE}))
    spiked = impaled(trace)
    hits = [rec for rec in trace.of("dmg") if rec.get("sp") in BONE_STORM_HITS]

    def reached(guid: int, start: int, stop: int) -> bool:
        last = max((low for owner, low, _ in deterred if owner == guid and low < start - COVER_LEAD_MS), default=None)
        for row in samples.rows.get(boss, []):
            mine_row = samples.at(guid, row[0]) if start <= row[0] < stop else None
            ready = (last is None or row[0] - last >= DETERRENCE_COOLDOWN_MS) and not holds(spiked, guid, row[0])
            if mine_row and ready and dist2(mine_row[1:3], row[1:3]) <= reach:
                return True
        return False

    soaks = used = landed = 0
    for start, stop in spans:
        for guid in storm_soaks(trace, start, stop):
            if classes.get(guid) != HUNTER or not reached(guid, start, stop):
                continue
            soaks += 1
            mine = [(low, high) for owner, low, high in deterred
                    if owner == guid and low < stop and high > start - COVER_LEAD_MS]
            used += bool(mine)
            landed += sum(1 for rec in hits
                          if rec.get("d") == guid and any(low <= rec["t"] < high for low, high in mine))
    if not soaks:
        return GuideLine("deterrence", "he reached no hunter soak with it ready", NONE, rule)
    return GuideLine("deterrence", f"{used} of {soaks} soak storms, {landed} tick(s) under it",
                     verdict(used == soaks and landed <= used), rule)


def cover_ready(trace: Trace, casts: list[tuple[int, int, str]], start: int, stop: int) -> bool:
    died = {}
    for death in combat_deaths(trace):
        died.setdefault(death.get("g"), death["t"])
    last = {}
    for when, guid, name in casts:
        if name in COVER_COOLDOWN_MS and when < start - COVER_LEAD_MS:
            last[(guid, name)] = when
    for guid, name in {(guid, name) for _, guid, name in casts if name in COVER_COOLDOWN_MS}:
        if died.get(guid, start + 1) <= start:
            continue
        cast = last.get((guid, name))
        if cast is None or cast + COVER_COOLDOWN_MS[name] <= stop - COVER_WINDOW_MS:
            return True
    return False


def guide_covers(trace: Trace) -> GuideLine:
    rule = (f"each storm casts a raid cooldown and keeps one running from the first after its landing to its end, "
            f"no gap over {seconds(COVER_GAP_MS)}; a storm with none is skipped when the pull ended in it or every cover cast "
            f"in the pull was still on cooldown, unless none was cast at all")
    spans = storms(trace)
    if not spans:
        return GuideLine("storm covers", "no Bone Storm", NONE, rule)
    casts = casts_named(trace, RAID_COVERS)
    end = pull_end(trace)
    parts = []
    ok = True
    graded = 0
    for index, (start, stop) in enumerate(spans, 1):
        landing = any(start - COVER_LEAD_MS <= when <= start and name in SACRIFICES for when, _, name in casts)
        first = "up as it lands, " if landing else ""
        runs = sorted((max(when, start), min(when + COVER_RUNS_MS.get(name, 0), stop)) for when, _, name in casts
                      if (start if landing else start - COVER_LEAD_MS) < when <= stop)
        runs = [(low, high) for low, high in runs if high > low]
        later = [cast for cast in casts if not landing or cast[2] not in SACRIFICES]
        graded += landing
        if not runs and casts and stop >= end:
            parts.append(f"{index}: {first}none, the pull ended in it")
            continue
        if not runs and casts and not cover_ready(trace, later, start, stop):
            parts.append(f"{index}: {first}none, nothing ready")
            continue
        graded += not landing
        if not runs:
            parts.append(f"{index}: {first}none")
            ok = False
            continue
        covered = gap = 0
        reach = runs[0][0]
        for low, high in runs:
            gap = max(gap, low - reach)
            covered += max(0, high - max(low, reach))
            reach = max(reach, high)
        gap = max(gap, stop - reach)
        ok = ok and gap <= COVER_GAP_MS
        parts.append(f"{index}: {first}{len(runs)} cast, {seconds(covered)} of {seconds(stop - start)} from "
                     f"+{seconds(runs[0][0] - start)}")
    return GuideLine("storm covers", "; ".join(parts), verdict(ok) if graded else NONE, rule)


def used_pick(pick: str, cast: str) -> bool:
    pick, cast = pick.lower(), cast.lower()
    return cast == pick or (pick == HEALTHSTONE and pick in cast)


def own_saves(trace: Trace) -> dict[int, list[int]]:
    saves = collections.defaultdict(list)
    for rec in trace.of("cast"):
        guid, name = rec.get("s"), trace.spells.get(rec.get("sp"), "")
        if rec.get("tr") or rec.get("tgt") not in (None, 0, guid):
            continue
        if name in PERSONAL_SAVES or HEALTHSTONE in name.lower():
            saves[guid].append(rec["t"])
    return saves


def guide_personal(trace: Trace) -> GuideLine:
    rule = (f"{PERSONAL_SHARE:.0%} of non-tank bots under {LOW_PCT:g}% in a storm off a spike cast the personal "
            f"save offered them or one of their own from the storm until {PERSONAL_OWN_LATE_MS / 1000:g} s after")
    spans = storms(trace)
    if not spans:
        return GuideLine("personal saves", "no Bone Storm", NONE, rule)
    held = duties(trace)
    tanks = held.get(DUTIES["1"], set()) | held.get(DUTIES["2"], set())
    rows = track(trace, roster_guids(trace) - tanks - trace.humans, cols=("t", "hp"))
    spiked = impaled(trace)
    picks = collections.defaultdict(list)
    for rec in notes(trace, PERSONAL):
        if str(rec.get("txt", "")) not in PERSONAL_IDLE:
            picks[rec["g"]].append((rec["t"], str(rec["txt"])))
    casts = collections.defaultdict(list)
    for rec in trace.of("cast"):
        casts[rec.get("s")].append((rec["t"], trace.spells.get(rec.get("sp"), "")))
    saves = own_saves(trace)
    low = offered = used = own = 0
    for start, stop in spans:
        for guid, samples in rows.items():
            when = next((t for t, hp in samples
                         if start <= t < stop and 0 < hp < LOW_PCT and not holds(spiked, guid, t)), None)
            if when is None:
                continue
            low += 1
            mine = [(t, pick) for t, pick in picks.get(guid, ())
                    if start - PERSONAL_LEAD_MS <= t <= when + PERSONAL_LATE_MS]
            offered += bool(mine)
            took = any(t <= at <= t + PERSONAL_CAST_MS and used_pick(pick, name)
                       for t, pick in mine for at, name in casts.get(guid, ()))
            cast = took or any(start - PERSONAL_LEAD_MS <= at <= when + PERSONAL_OWN_LATE_MS
                               for at in saves.get(guid, ()))
            used += cast
            own += cast and not took
    if not low:
        return GuideLine("personal saves", f"no bot under {LOW_PCT:g}% in a storm off a spike", NONE, rule)
    return GuideLine("personal saves", f"{used} of {low} cast, {offered} offered, {own} unoffered",
                     verdict(used >= PERSONAL_SHARE * low), rule)


def guide_wrath(trace: Trace) -> GuideLine:
    rule = (f"a healer paladin bot casts {WRATH} in each Bone Storm it has it off cooldown for "
            f"({WRATH_COOLDOWN_MS // 60000} min)")
    spans = storms(trace)
    if not spans:
        return GuideLine("storm wrath", "no Bone Storm", NONE, rule)
    classes = roster_classes(trace)
    paladins = {guid for guid, role in trace.roles.items()
                if role == "heal" and classes.get(guid) == PALADIN and guid not in trace.humans}
    if not paladins:
        return GuideLine("storm wrath", "no healer paladin bot", NONE, rule)
    casts = [(when, guid) for when, guid, _ in casts_named(trace, frozenset({WRATH})) if guid in paladins]
    due = cast = 0
    for start, stop in spans:
        low = start - COVER_LEAD_MS
        for guid in paladins & holders_at(trace, DUTY, start).keys():
            mine = [when for when, owner in casts if owner == guid]
            if any(low - WRATH_COOLDOWN_MS < when < low for when in mine):
                continue
            due += 1
            cast += any(low <= when < stop for when in mine)
    if not due:
        return GuideLine("storm wrath", "never off cooldown at a storm", NONE, rule)
    return GuideLine("storm wrath", f"{cast} of {due}", verdict(cast == due), rule)


def guide_spot(trace: Trace) -> GuideLine:
    rule = f"within {RECENTRE_LIMIT:g} yd of his spot each time Bone Slice resumes"
    offs = [row.off_at_slice for row in recentres(trace) if row.off_at_slice is not None]
    if not offs:
        return GuideLine("back on spot", "no Bone Slice resume", NONE, rule)
    return GuideLine("back on spot", f"worst {max(offs):.1f} yd over {len(offs)}", verdict(max(offs) <= RECENTRE_LIMIT),
                     rule)


GUIDE = (guide_heroism, guide_slice_shared, guide_slice_clear, guide_stack, guide_baits, guide_frost, guide_spikes,
         guide_healer_spikes, guide_soaks, guide_deterrence, guide_covers, guide_wrath, guide_personal, guide_spot)


def guide_lines(trace: Trace) -> list[GuideLine]:
    return [line(trace) for line in GUIDE]


def show_guide(trace: Trace) -> None:
    print("GUIDE")
    if not mine(trace):
        return
    for tactic, value, outcome, rule in guide_lines(trace):
        print(f"  {tactic:<15} {outcome:<4}  {value}  [{rule}]")


def show_cheats(trace: Trace) -> None:
    print("CHEATS")
    if not mine(trace):
        return
    rows = own_cheats(trace)
    if not rows:
        print("  no lm.* or icc.* cheat fired")
        return
    for key, entry in rows:
        print(f"  {key}  {entry['n']} use(s) from {clock(entry['first'])}  by {names(trace, entry['bots'])}")


SECTIONS = (
    ("phases", "lm.phase: each Bone Storm cast and storm, from the first bot to note it", show_phases),
    ("duties", "who tanked, stacked, stood inside him and baited Coldflame", show_duties),
    ("storms", "each storm's anchors, and who stood on an anchor or inside", show_storms),
    ("pace", "melee time in his reach and the raid's health as each storm lands, bots under the floor, bots "
             "outside, yards walked, set behind moves", show_pace),
    ("spikes", "the spike rule each bot followed", show_spikes),
    ("impaled", "how long healers and everyone else stayed on a spike", show_impaled),
    ("dodges", "the Coldflame dodge branches each bot took", show_dodges),
    ("defensives", "the tank buttons spent as Bone Slice resumes, calls to a human tank", show_defensives),
    ("covers", "the raid cooldowns dealt and cast in each Bone Storm", show_covers),
    ("slices", "Bone Slice at a tank with the other tank out of its reach and the seconds since Bone Slice "
               "resumed, at a non-tank, and the first tank death", show_slices),
    ("recentre", "each normal phase: how far off his spot he started, the main tank's pulls back, whether they "
                 "ended before Bone Slice resumed, and the deaths in its first 25 s", show_recentre),
    ("stance", "each warrior or druid tank's Defensive Stance or bear form gained in the pull, and his plain "
               "swings on it before then", show_stance),
    ("brake", "each damage dealer the threat brake held off him, Tricks of the Trade on a non-tank, and his "
              "swings at a non-tank with every tank alive", show_brake),
    ("guide", "one line per video guide tactic: what the pull measured, PASS or FAIL, and the rule", show_guide),
    ("cheats", "this encounter's cheat uses", show_cheats),
)
SUMMARY = ("slices",)


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

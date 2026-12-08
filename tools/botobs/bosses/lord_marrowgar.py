#!/usr/bin/env python3
"""Read a Lord Marrowgar pull from a RaidObs trace: Bone Storm, the duties, the spikes, the dodges.

    lord_marrowgar.py <file>            every section
    lord_marrowgar.py <file> --phases   lm.phase: each Bone Storm cast and storm, from the first bot to note it
    lord_marrowgar.py <file> --duties   who tanked, stacked, stood inside him and baited Coldflame
    lord_marrowgar.py <file> --storms   each storm's anchors, and who stood on an anchor or the stack
    lord_marrowgar.py <file> --spikes   the spike rule each bot followed
    lord_marrowgar.py <file> --impaled  how long healers and everyone else stayed on a spike
    lord_marrowgar.py <file> --dodges   the Coldflame dodge branches each bot took
    lord_marrowgar.py <file> --defensives  the tank buttons spent as Bone Slice resumes, calls to a human tank
    lord_marrowgar.py <file> --covers   the raid cooldowns dealt and cast in each Bone Storm
    lord_marrowgar.py <file> --slices   Bone Slice at a tank with the other tank out of its reach, at a
                                        non-tank, and the first tank death
    lord_marrowgar.py <file> --recentre  each normal phase: how far off his spot he started, the main
                                        tank's pulls back, whether they ended before Bone Slice resumed,
                                        and the deaths in its first 25 s
    lord_marrowgar.py <file> --stance   each warrior or druid tank's Defensive Stance or bear form gained
                                        in the pull, and his plain swings on it before then
    lord_marrowgar.py <file> --brake    each damage dealer the threat brake held off him, and his swings
                                        at a non-tank with every tank alive
    lord_marrowgar.py <file> --cheats   this encounter's cheat uses

What the generic views miss here:

- **`lm.duty` and `lm.anchor` are the roster, rebuilt once a second while he is in progress.** A value
  is the duty number (1 main tank, 2 off-tank, 3 inside him, 4 Coldflame bait) or the anchor slot (1 for
  180 degrees round the storm stack, every tank's, 2 and 3 for 60 and 300); `0` is a bot that lost it,
  dead or gone.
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
- **`icc.cover` is the deal, not the cast**: one holder per raid cooldown, written when a window of
  three Bone Storm ticks is about to start (3 s before it). Anti-Magic Zone is never cast, Bone Storm
  being physical.
- **A Bone Slice swing is the `dmg` rows he lands in one go, its victim his snapshot target.** The
  split counts every target in 5 yd of the victim, dodged ones too, so a tank with nobody that close
  takes the whole swing. A fully avoided swing leaves no row and is not counted. The other tank counts
  as in reach when the swing hit it too, whatever its last snapshot says.
- **A recentre is the main tank's `pull` stand.** It is decided as a normal phase opens, from where he
  stands then, and again once he stands still, never from 5 s before Bone Slice resumes until the next
  storm. It ends once he stands within 8 yd of his spot or the tank is on the pull point. A pull still
  open when the swings resume walks the tanks through them.
- **`lm.walk` is a tank's walk to its tank stand**, written while it holds one: `full` to the stand,
  `short` to the clear point nearest it while Coldflame covers the stand (on the half of the stand
  facing the tank), `held` with no such point 2.5 yd nearer the stand than the tank, also while it
  waits on one, `none` parked. A tank walks through Coldflame on the way; `--recentre` adds up the
  main tank's `short` and `held` time inside its pulls.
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
from raidobs.geometry import dist2, track  # noqa: E402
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
COVER = "icc.cover"
BRAKE = "lm.brake"
# Berserk, and when Bone Slice resumes after the engage and after a storm (EVENT_ENABLE_BONE_SLICE)
BERSERK_MS = 600000
SLICE_DELAY_MS = 10000
# a tank button counts for a window from this long before Bone Slice resumes until this long after
WINDOW_LEAD_MS = 1500
WINDOW_SPAN_MS = 7000
# a cover cast counts for a storm from this long before it starts
COVER_LEAD_MS = 3000
# icc.cover values, RaidCover's order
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
BONE_SLICE = frozenset({69055, 70814})
# keep equal to ICC_LM_BOSS_SPOT, the bots' stands are built round it
BOSS_SPOT = (-401.37, 2211.14)
PULL = "pull"
WALK = "lm.walk"
WALK_SHORT_OF = "short"
WALK_HELD = "held"
WALK_SHORT = (WALK_SHORT_OF, WALK_HELD)
SLICE_RADIUS = 5.0
SWING_GAP_MS = 100
AWAY_LIMIT = 8
DEATH_LEAD_MS = 4000
PHASE_DEATH_SPAN_MS = 25000
DUTIES = {"1": "main tank", "2": "off-tank", "3": "inside", "4": "bait"}
ANCHOR_SLOTS = {"1": "180", "2": "60", "3": "300"}
STORM_STANDS = ("anchor", "stack")
DIFFICULTIES = {0: "10N", 1: "25N", 2: "10H", 3: "25H"}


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


def slice_report(trace: Trace) -> dict:
    boss = boss_of(trace)
    tanks = {guid for guid, role in trace.roles.items() if role == "tank"}
    roster = roster_guids(trace)
    report = {"near": 0, "away": [], "nontank": [0, 0, 0], "loose": [], "splash": [0, 0], "death": None}
    if boss is None:
        return report

    samples = Samples(trace, tanks | {boss})
    stands = holder_spans(trace, STAND, pull_end(trace))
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
            if partner:
                guid, gap, row = partner
                report["away"].append((when, victim, taken, guid, gap, aim(trace, row[3]),
                                       value_at(stands.get(guid, []), when)))
            else:
                report["away"].append((when, victim, taken, None, None, "", ""))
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


def overlap(spans: list[tuple[str, int, int]], value: str, low: int, high: int) -> int:
    return sum(max(0, min(stop, high) - max(start, low)) for held, start, stop in spans if held == value)


def recentres(trace: Trace) -> list[Recentre]:
    boss = boss_of(trace)
    if boss is None:
        return []
    samples = Samples(trace, {boss})
    end = pull_end(trace)
    pulls = sorted((start, stop, guid) for guid, spans in holder_spans(trace, STAND, end).items()
                   for value, start, stop in spans if value == PULL)
    walked = holder_spans(trace, WALK, end)
    hits = [when for when, _ in swings(trace, boss)]
    died = [death["t"] for death in combat_deaths(trace)]

    def off(when: int) -> float | None:
        row = samples.at(boss, when) or next(iter(samples.rows.get(boss, [])), None)
        return dist2(row[1:3], BOSS_SPOT) if row else None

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
        out.append(Recentre(start, off(start), spans, off(resume) if resume < stop else None, during, walks, dead))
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
    for start, off_start, spans, off_slice, during, walks, dead in rows:
        late += sum(1 for _, high in spans if high > start + SLICE_DELAY_MS)
        pulled = ", ".join(f"+{(low - start) / 1000:.1f}s to +{(high - start) / 1000:.1f}s"
                           + (f" held {walk[WALK_HELD] / 1000:.1f}s" if walk[WALK_HELD] else "")
                           for (low, high), walk in zip(spans, walks)) or "none"
        at_slice = "-" if off_slice is None else yards(off_slice)
        print(f"    {clock(start):>11}  {yards(off_start):>8}  {at_slice:>12}  {during:>7}  {dead:>4}  {pulled}")
    total = sum(len(row.pulls) for row in rows)
    swung = sum(row.swings_in_pull for row in rows)
    print(f"  {total} pull(s), {late} still open when Bone Slice resumed; {swung} swing(s) landed during a pull")
    print(f"  {sum(row.deaths for row in rows)} death(s) in the first {PHASE_DEATH_SPAN_MS // 1000} s of a phase")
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
            print(f"       on the {stand}: {names(trace, stood.get(stand, ()))}")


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


def impaled(trace: Trace) -> list[tuple[int, int, int]]:
    roster = roster_guids(trace)
    deaths = collections.defaultdict(list)
    for rec in trace.of("death"):
        deaths[rec.get("g")].append(rec["t"])
    end = pull_end(trace)
    opened: dict[tuple[int, int], int] = {}
    spans = []
    for rec in sorted(trace.of("aura"), key=lambda rec: rec["t"]):
        if rec.get("sp") != IMPALED or rec.get("d") not in roster:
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
    deals = [rec for rec in notes(trace, COVER) if str(rec.get("txt", "")).isdigit() and int(rec["txt"])]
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
    print(f"  {report['near'] + len(away)} swings at a tank: the other tank within {SLICE_RADIUS:g} yd "
          f"{report['near']}, farther {len(away) - alone} (on a spike {on_spike}, holding no stand {standless}), "
          f"dead {alone}")
    for when, victim, taken, guid, gap, aimed, stand in away[:AWAY_LIMIT]:
        partner = partner_text(trace, guid, gap, aimed, stand)
        print(f"    {clock(when)}  {trace.name(victim)} took {kilo(taken)}; {partner}")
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
    loose = slice_report(trace)["loose"]
    print(f"  swings at a non-tank with every tank alive: {len(loose)}")
    for when, victim, hits, kills in loose[:AWAY_LIMIT]:
        print(f"    {clock(when)}  {trace.name(victim)} ({trace.role(victim)}) {hits} hit(s), {kills} killed")
    if len(loose) > AWAY_LIMIT:
        print(f"    ... {len(loose) - AWAY_LIMIT} more")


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
    ("storms", "each storm's anchors, and who stood on an anchor or the stack", show_storms),
    ("spikes", "the spike rule each bot followed", show_spikes),
    ("impaled", "how long healers and everyone else stayed on a spike", show_impaled),
    ("dodges", "the Coldflame dodge branches each bot took", show_dodges),
    ("defensives", "the tank buttons spent as Bone Slice resumes, calls to a human tank", show_defensives),
    ("covers", "the raid cooldowns dealt and cast in each Bone Storm", show_covers),
    ("slices", "Bone Slice at a tank with the other tank out of its reach, at a non-tank, and the first tank "
               "death", show_slices),
    ("recentre", "each normal phase: how far off his spot he started, the main tank's pulls back, whether they "
                 "ended before Bone Slice resumed, and the deaths in its first 25 s", show_recentre),
    ("stance", "each warrior or druid tank's Defensive Stance or bear form gained in the pull, and his plain "
               "swings on it before then", show_stance),
    ("brake", "each damage dealer the threat brake held off him, and his swings at a non-tank with every tank "
              "alive", show_brake),
    ("cheats", "this encounter's cheat uses", show_cheats),
)
SUMMARY = ("slices",)


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

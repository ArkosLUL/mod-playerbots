#!/usr/bin/env python3
"""Read an Icecrown Gunship Battle pull from a RaidObs trace: the freezes, the roster, the boarding party.

    icecrown_gunship_battle.py <file>             every section
    icecrown_gunship_battle.py <file> --phases    gsb.phase, and the captain's stacks at each thaw and retreat
    icecrown_gunship_battle.py <file> --duties    gsb.duty: who boards, who mans a cannon, who holds the deck
    icecrown_gunship_battle.py <file> --decks     per bot, time on each deck and the trips across
    icecrown_gunship_battle.py <file> --boarding  per freeze, when the party went and came back
    icecrown_gunship_battle.py <file> --freezes   per freeze: the landings, the mage's end, the seats, his victims
    icecrown_gunship_battle.py <file> --jumps     rocket jumps per freeze: length, landing, yards before and after, stops
    icecrown_gunship_battle.py <file> --ranged    per freeze: home ranged on the mage, yards by duty, damage, our deck
    icecrown_gunship_battle.py <file> --walking   yards on foot by duty, rocket hits, attackers on the home deck
    icecrown_gunship_battle.py <file> --targets   time per pick rule, and the stands held
    icecrown_gunship_battle.py <file> --cannons   what the cannons aimed at, and any overheat
    icecrown_gunship_battle.py <file> --dodges    Rocket Artillery and Burning Pitch dodges
    icecrown_gunship_battle.py <file> --defensives  the tank buttons spent on the captain's stacks and boarding waves
    icecrown_gunship_battle.py <file> --cleave    each Cleave of the enemy captain, who it chained to and from where
    icecrown_gunship_battle.py <file> --burst     burst by pick, gate holds, the boarders' to the first mage, lust
    icecrown_gunship_battle.py <file> --cheats    this encounter's cheat uses
    icecrown_gunship_battle.py <file> --guide     the captain hold and the saved burst: pass or FAIL against each rule

What the generic views miss here:

- **`gsb.deck` is by position against the core's own y bounds, not the transport**, so a bot just landed
  reads `enemy` before its transport check moves it across. `between` is airborne, `falling` under the deck
  until the core's Check for Players puts it back; a seated gunner reads `cannon`.
- **`gsb.phase` reads `mage` from the freeze mage's appearance until the ice**, about 5 s, on builds from
  2026-12-27. A boarding step up to 10 s before the ice belongs to that freeze.
- **`gsb.board` is per bot**: `wait` at the launch point until a tank has landed, `go`, `back` once
  the mage dies, `retreat` on the captain's stacks. A bot outside the boarding party stays `home`.
- **`gsb.fury` and `gsb.retreat` are per instance**: the stack count at each thaw, and the one a retreat
  latched at, back to 0 when his stacks fall off.
- **`gsb.furywindow` is the board tank's defensive window, per instance**: 1 once the captain's stacks add
  50% to his hit, 2 at 100%, 0 when they are gone. A boarding wave on the home tank has no such note: its
  buttons show as casts off the windows, with the deck the tank stood on. `gsb.defensive` is the button a
  tank duty was offered: a cast name, `covered` once one runs, `none` with nothing ready, `idle` outside a
  window above 40% health. Aura rows on a creature are never recorded, so the stacks at a cast are only
  known through these windows.
- **A pull can file under the captain's name.** The credit is a spell, so without the boss-state table
  the trace takes `muradin-bronzebeard` or `high-overlord-saurfang`, which the aliases fold here.
- **Both captains are in the unit table**, the raid's own too, so the enemy one is the captain that hit
  the raid. His Cleave chains from the target his cast names to up to 2 players within 10 yd of it in
  his front half; `--cleave` gives each chain victim's `gsb.stand` and distance from that target, and how
  far the target stood from the nearest bot holding the `landing` stand.
- **`--walking` counts as the 2026-12-20 study did** (5,800 yd a pull in 25H): a step across the middle of
  the gap or faster than 14 yd/s is a jump, a charge or a knockback, not walking. A rocket jump flies at
  13.5 yd/s, so the time under its flight aura is left out too: before round 5 that part counted as walking,
  and yards read from older reports are too high by about 500 a pull.
- **Damage on the freeze mage is read off `dealt`**, a bot's running damage total: what it gained between two
  snapshots goes to the target it had at the later one. A pet's damage counts for its owner, whatever the pet hits.
- **`--ranged` counts yards from the mage's appearance to 20 s after the thaw** for everyone, so a build whose
  ranged stay home gives the figure to compare with. Its waves are the boarders on the raid's own deck.
- **A jump ends where its flight aura comes off.** A bot still high over its start then, or between the
  ships, was stopped on the way; `gsb.jump` `refused` is a jump the server did not start.
- **The boarding party saves its personal burst for the first freeze mage.** Its damage dealers are those
  that crossed in the first freeze or held `boarder`; a cast before that mage died counts as saved only on
  their `mage` pick, which exists on his deck alone. The Gunship's hold shows as `icc burst window` vetoes.
"""
from __future__ import annotations

import collections
import pathlib
import statistics
import sys

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from raidobs.cli import run_sections  # noqa: E402
from raidobs.cooldowns import BURST_SPELLS  # noqa: E402
from raidobs.encounter import encounter_of, prefix_matches_boss  # noqa: E402
from raidobs.geometry import at, dist2, track  # noqa: E402
from raidobs.probes import holder_spans, latch_spans  # noqa: E402
from raidobs.trace import Trace, cheat_uses, clock, combat_deaths, notes, roster_guids  # noqa: E402

SLUG = "icecrown-gunship-battle"
NAME = "Gunship Battle"
PHASE = "gsb.phase"
DUTY = "gsb.duty"
DECK = "gsb.deck"
BOARD = "gsb.board"
STAND = "gsb.stand"
TARGET = "gsb.target"
CANNON = "gsb.cannon"
DODGE = "gsb.dodge"
RETREAT = "gsb.retreat"
FURY = "gsb.fury"
FURY_WINDOW = "gsb.furywindow"
DEFENSIVE = "gsb.defensive"
HUMAN_CALL = "gsb.humancall"
JUMP = "gsb.jump"
DECKS = ("friendly", "between", "enemy", "cannon", "falling")
# A button counts for a stretch of windows from this long before it opens until this long after it closes
WINDOW_LEAD_MS = 1500
WINDOW_TAIL_MS = 4000
TANK_BUTTONS = frozenset({"Last Stand", "Shield Wall", "Divine Protection", "Barkskin", "Frenzied Regeneration",
                          "Survival Instincts", "Anti-Magic Shell", "Vampiric Blood", "Icebound Fortitude"})
DIFFICULTIES = {0: "10N", 1: "25N", 2: "10H", 3: "25H"}
CLEAVE = 15284
FREEZE_MAGES = (37117, 37116)
SHOWN_DUTIES = ("homeranged", "boarder", "boardheal", "boardtank", "hometank", "homeheal", "cannon")
ATTACKERS = frozenset({36957, 36960, 36950, 36961})
EXPLOSIONS = frozenset({69680, 69687, 69688, 69689})
# The middle of the gap in world y: the Alliance raid's own deck lies above its value, the Horde's below
ALLIANCE_GAP = 2033.5
HORDE_GAP = 2438.0
HORDE_SHIPS_FROM = 2250.0
BOARD_LEAD_MS = 10000
MAX_WALK_SPEED = 14.0
MIN_STEP = 0.25
MAGE_HURT_PCT = 99.5
SAMPLE_GAP_MS = 1500
FLIGHT = 68721
OFF_DECK = 1.5
HOME_JUMPS_MS = 20000
AFTER_LANDING_MS = 5000
JUMP_LENGTHS = ((25.0, "up to 25 yd"), (32.0, "25 to 32 yd"), (float("inf"), "over 32 yd"))
CAPTAINS = (36939, 36948)
CLEAVE_JUMP = 10.0
HIT_GROUP_MS = 400
CLEAVE_LINES = 8
BURST_GATE = "hold burst until tank engaged"
MAGE_HOLD = "icc burst window"
LUST = {32182: "Heroism", 2825: "Bloodlust"}
FOR_OTHERS = frozenset({"heroism", "bloodlust", "hysteria"})
DEALERS = ("melee", "ranged")
BURST_LINES = 8


def pull_end(trace: Trace) -> int:
    ends = trace.of("end")
    if ends:
        return ends[-1]["t"]
    return trace.records[-1].get("t", 0) if trace.records else 0


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == SLUG


def phase_steps(trace: Trace) -> list[tuple[str, int, int]]:
    return latch_spans(trace, PHASE, pull_end(trace))


def freezes(trace: Trace) -> list[tuple[int, int]]:
    """`(start, stop)` per Below Zero window."""
    return [(start, stop) for value, start, stop in phase_steps(trace) if value == "frozen"]


def instance_marks(trace: Trace, key: str) -> list[tuple[int, int]]:
    """`(t, value)` for a per-instance number, skipping the zeros that clear it."""
    out = []
    for rec in sorted(notes(trace, key), key=lambda rec: rec["t"]):
        try:
            value = int(str(rec.get("txt", "0")))
        except ValueError:
            continue
        if value:
            out.append((rec["t"], value))
    return out


def duties(trace: Trace) -> dict[str, list[int]]:
    """Per duty, the bots that held it last."""
    out: dict[str, list[int]] = collections.defaultdict(list)
    for guid, spans in holder_spans(trace, DUTY, pull_end(trace)).items():
        out[spans[-1][0]].append(guid)
    return dict(out)


def deck_rows(trace: Trace) -> dict[int, dict]:
    """Per bot: ms held on each deck value, and `trips`, its spans on the enemy deck."""
    out = {}
    for guid, spans in holder_spans(trace, DECK, pull_end(trace)).items():
        held = collections.Counter()
        for value, start, stop in spans:
            held[value] += stop - start
        out[guid] = {"held": dict(held), "trips": sum(1 for value, _, _ in spans if value == "enemy")}
    return out


def enemy_captain(trace: Trace) -> int | None:
    captains = {guid for guid, entry in trace.entries.items() if entry in CAPTAINS}
    roster = roster_guids(trace)
    hits = collections.Counter(rec.get("s") for rec in trace.of("dmg")
                               if rec.get("s") in captains and rec.get("d") in roster)
    return hits.most_common(1)[0][0] if hits else None


def captain_held(trace: Trace, start: int, stop: int) -> int | None:
    captain = enemy_captain(trace)
    if captain is None:
        return None
    tanks = {guid for guid in roster_guids(trace) if trace.role(guid) == "tank"}
    last_unheld = start
    for when, target in track(trace, {captain}, cols=("t", "target")).get(captain, []):
        if when > stop:
            break
        if when >= start and target in tanks:
            return last_unheld
        last_unheld = max(last_unheld, when)
    return None


def value_at(spans: list[tuple[str, int, int]], when: int) -> str | None:
    for value, start, stop in spans:
        if start <= when < stop:
            return value
    return None


def cleaves(trace: Trace) -> list[dict]:
    captain = enemy_captain(trace)
    if captain is None:
        return []
    picks = [(rec["t"], rec.get("tgt")) for rec in trace.of("cast")
             if rec.get("s") == captain and rec.get("sp") == CLEAVE]
    groups: list[list[dict]] = []
    for rec in trace.of("dmg"):
        if rec.get("s") != captain or rec.get("sp") != CLEAVE:
            continue
        if groups and rec["t"] - groups[-1][0]["t"] <= HIT_GROUP_MS:
            groups[-1].append(rec)
        else:
            groups.append([rec])
    stands = holder_spans(trace, STAND, pull_end(trace))
    out = []
    for group in groups:
        when = group[0]["t"]
        named = [target for cast_at, target in picks if cast_at <= when]
        target = named[-1] if named else group[0]["d"]
        spot = at(trace, target, when)
        landing = [at(trace, guid, when) for guid, spans in stands.items()
                   if guid != target and value_at(spans, when) == "landing"]
        gaps = [dist2(spot, where) for where in landing if spot and where]
        others = []
        for rec in group:
            if rec["d"] == target:
                continue
            where = at(trace, rec["d"], when)
            others.append((rec["d"], value_at(stands.get(rec["d"], []), when) or "none",
                           dist2(spot, where) if spot and where else None, bool(rec.get("ok"))))
        out.append({"t": when, "target": target, "hit": any(rec["d"] == target for rec in group),
                    "killed": sorted(rec["d"] for rec in group if rec.get("ok")),
                    "gap": min(gaps) if gaps else None, "others": others})
    return out


def boarding(trace: Trace) -> list[dict]:
    """Per freeze: its window, when a tank first held the captain, the first `go` and `back` any bot
    noted inside it, `party`, the first `go` of a bot other than the board tank, and who went."""
    boards = holder_spans(trace, BOARD, pull_end(trace))
    board_tanks = set(duties(trace).get("boardtank", []))
    out = []
    for start, stop in freezes(trace):
        went, first_go, first_back, party, retreats = set(), None, None, None, 0
        for guid, spans in boards.items():
            for value, begin, _ in spans:
                if not start - BOARD_LEAD_MS <= begin <= stop + 15000:
                    continue
                if value == "go":
                    went.add(guid)
                    first_go = begin if first_go is None else min(first_go, begin)
                    if guid not in board_tanks:
                        party = begin if party is None else min(party, begin)
                elif value == "back":
                    first_back = begin if first_back is None else min(first_back, begin)
                elif value == "retreat":
                    retreats += 1
        out.append({"start": start, "stop": stop, "held": captain_held(trace, start, stop), "go": first_go,
                    "party": party, "back": first_back, "went": sorted(went), "retreats": retreats})
    return out


def deck_side(y: float) -> str:
    """`home` or `enemy`, by the side of the gap's middle a world y lies on."""
    if y < HORDE_SHIPS_FROM:
        return "home" if y >= ALLIANCE_GAP else "enemy"
    return "home" if y <= HORDE_GAP else "enemy"


def appeared(trace: Trace, start: int) -> int | None:
    """When the mage of the freeze that began at `start` came onto his deck, by `gsb.phase`."""
    return next((begin for value, begin, stop in phase_steps(trace) if value == "mage" and stop == start), None)


def killed_mage(healths: dict[int, list[tuple]], start: int, stop: int) -> int | None:
    """The mage this freeze killed. The two at the portal live on, and a dead one keeps its corpse in the next
    freeze."""
    for guid, samples in healths.items():
        inside = [health for when, health in samples if start - SAMPLE_GAP_MS <= when <= stop + SAMPLE_GAP_MS]
        if inside and inside[0] >= 90 and inside[-1] <= 50:
            return guid
    return None


def first_hurt(healths: dict[int, list[tuple]], start: int, stop: int) -> int | None:
    """The first snapshot below full health of the mage this freeze killed."""
    return next((when for when, health in healths.get(killed_mage(healths, start, stop), [])
                 if start <= when <= stop + SAMPLE_GAP_MS and health < MAGE_HURT_PCT), None)


def freeze_rows(trace: Trace) -> list[dict]:
    """Per freeze, all times in ms after the ice: `mage` seen, `tank` and `party` (the median boarder) landed,
    `hit`, the first snapshot of him below full health (the traces hold no damage on him), and `seats`, each gunner's seat after the thaw (None: not before the next
    freeze). `victims` are the captain's targets from the first landing to the thaw, as snapshot counts, and `opener`
    the first of them, `(duty, ms after the ice)`."""
    end = pull_end(trace)
    duty = holder_spans(trace, DUTY, end)
    decks = holder_spans(trace, DECK, end)
    mages = {guid for guid, entry in trace.entries.items() if entry in FREEZE_MAGES}
    healths = track(trace, mages, cols=("t", "hp"))
    captain = enemy_captain(trace)
    aims = track(trace, {captain}, cols=("t", "target")).get(captain, []) if captain else []
    windows = freezes(trace)
    out = []
    for index, (start, stop) in enumerate(windows):
        landed: dict[int, int] = {}
        for guid, spans in decks.items():
            for value, begin, _ in spans:
                if value == "enemy" and start - BOARD_LEAD_MS <= begin <= stop:
                    landed.setdefault(guid, begin)
        tanks = [when for guid, when in landed.items() if value_at(duty.get(guid, []), when) == "boardtank"]
        party = sorted(when for guid, when in landed.items()
                       if value_at(duty.get(guid, []), when) in ("boarder", "cannon"))
        hit = first_hurt(healths, start, stop)
        limit = windows[index + 1][0] if index + 1 < len(windows) else end
        seats = []
        for guid, spans in duty.items():
            if value_at(spans, stop) != "cannon":
                continue
            seats.append(next((max(0, begin - stop) for value, begin, over in decks.get(guid, [])
                               if value == "cannon" and stop < over and begin < limit), None))
        first = min(landed.values(), default=None)
        victims = collections.Counter()
        opener = None
        for when, target in aims:
            if first is not None and first <= when <= stop:
                if target and opener is None:
                    opener = (value_at(duty.get(target, []), when) or "other", when - start)
                victims["nobody" if not target else value_at(duty.get(target, []), when) or "other"] += 1
        seen = appeared(trace, start)
        out.append({"start": start, "length": stop - start, "mage": None if seen is None else seen - start,
                    "tank": min(tanks) - start if tanks else None,
                    "party": party[len(party) // 2] - start if party else None,
                    "hit": None if hit is None else hit - start,
                    "seats": sorted(seats, key=lambda after: (after is None, after or 0)), "victims": victims,
                    "opener": opener})
    return out


def flights(trace: Trace) -> dict[int, list[tuple[int, int]]]:
    """`(start, stop)` per rocket jump of a raid member, by its flight aura."""
    roster = roster_guids(trace)
    end = pull_end(trace)
    out: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    open_since: dict[int, int] = {}
    for rec in trace.of("aura"):
        guid = rec.get("d")
        if rec.get("sp") != FLIGHT or guid not in roster:
            continue
        if not rec.get("r"):
            open_since.setdefault(guid, rec["t"])
        elif guid in open_since:
            out[guid].append((open_since.pop(guid), rec["t"]))
    for guid, start in open_since.items():
        out[guid].append((start, end))
    return dict(out)


def foot_steps(trace: Trace) -> dict[int, list[tuple[int, str, float]]]:
    """Per raid member, `(t, side, yards)` for each step on foot."""
    end = pull_end(trace)
    decks = holder_spans(trace, DECK, end)
    air = flights(trace)
    out: dict[int, list[tuple[int, str, float]]] = {}
    for guid, spots in track(trace, roster_guids(trace), cols=("t", "x", "y", "hp")).items():
        steps = out.setdefault(guid, [])
        for (then, ax, ay, health), (now, bx, by, _) in zip(spots, spots[1:]):
            if then < 0 or now > end or not 0 < now - then <= SAMPLE_GAP_MS or health <= 0:
                continue
            step = dist2((ax, ay), (bx, by))
            if (step <= MIN_STEP or step * 1000 / (now - then) > MAX_WALK_SPEED or deck_side(ay) != deck_side(by)
                    or value_at(decks.get(guid, []), then + 1) == "cannon"
                    or any(start < now and then < stop for start, stop in air.get(guid, []))):
                continue
            steps.append((then, deck_side(ay), step))
    return out


def walked(trace: Trace) -> dict[str, dict[str, float]]:
    """`duty -> {side: yards on foot}`."""
    duty = holder_spans(trace, DUTY, pull_end(trace))
    out: dict[str, dict[str, float]] = collections.defaultdict(lambda: collections.defaultdict(float))
    for guid, steps in foot_steps(trace).items():
        for then, side, step in steps:
            out[value_at(duty.get(guid, []), then + 1) or "none"][side] += step
    return {who: dict(sides) for who, sides in out.items()}


def jumps(trace: Trace) -> list[dict]:
    """Per rocket jump: `t`, `guid`, `duty`, `way` (`out` or `home`), `yards` from its start to where it
    landed, `landed` (None: not seen), and `stopped`, ended in the air before the other deck."""
    duty = holder_spans(trace, DUTY, pull_end(trace))
    air = flights(trace)
    tracks = track(trace, set(air), cols=("t", "x", "y", "z"))
    out = []
    for guid, spans in air.items():
        spots = tracks.get(guid, [])
        for index, (start, stop) in enumerate(spans):
            begin = at(trace, guid, start)
            limit = spans[index + 1][0] if index + 1 < len(spans) else pull_end(trace) + 1
            after = [spot for spot in spots if stop <= spot[0] < limit]
            if begin is None or not after:
                continue
            from_side = deck_side(begin[1])
            down = next((spot for spot in after if deck_side(spot[2]) != from_side and
                         spot[3] <= begin[2] + OFF_DECK), None)
            out.append({"t": start, "guid": guid, "duty": value_at(duty.get(guid, []), start) or "none",
                        "way": "out" if from_side == "home" else "home",
                        "yards": dist2(begin, down[1:]) if down else None, "landed": down[0] if down else None,
                        "stopped": after[0] is not down})
    return sorted(out, key=lambda jump: jump["t"])


def jump_rows(trace: Trace) -> list[dict]:
    """Per freeze, `out` from the mage's appearance to the thaw and `home` in the 20 s after it: its jumps,
    each with `since` (from the appearance or the thaw to its landing, ms), `before` (yards on foot from then
    to the jump) and `after` (yards on foot in the 5 s behind the landing)."""
    steps = foot_steps(trace)
    every = jumps(trace)

    def on_foot(guid: int, start: int, stop: int) -> float:
        return sum(step for then, _, step in steps.get(guid, []) if start <= then < stop)

    out = []
    for start, stop in freezes(trace):
        seen = appeared(trace, start)
        begin = start if seen is None else seen
        row = {"start": start}
        for way, low, high in (("out", begin, stop), ("home", stop, stop + HOME_JUMPS_MS)):
            row[way] = [dict(jump, since=None if jump["landed"] is None else jump["landed"] - low,
                             before=on_foot(jump["guid"], low, jump["t"]),
                             after=0.0 if jump["landed"] is None else
                             on_foot(jump["guid"], jump["landed"], jump["landed"] + AFTER_LANDING_MS))
                        for jump in every if jump["way"] == way and low <= jump["t"] < high]
        out.append(row)
    return out


def ranged_rows(trace: Trace) -> list[dict]:
    """Per freeze, all times in ms after the mage's appearance: `crossed`, each home ranged's `(guid, landed,
    first cast on the mage)` (None: never), `yards` on foot by duty until 20 s after the thaw, `hurt`, the damage
    on the mage by duty, `wave` at the appearance, the ice and the thaw as `(boarders alive on the raid's deck,
    their health)`, `aims`, whom those boarders hit by snapshot, `low`, the lowest health of the home tank and
    healers, and `died`, who died on the raid's deck by the thaw."""
    end = pull_end(trace)
    roster = roster_guids(trace)
    duty = holder_spans(trace, DUTY, end)
    healths = track(trace, {guid for guid, entry in trace.entries.items() if entry in FREEZE_MAGES}, cols=("t", "hp"))
    dealt = track(trace, roster, cols=("t", "target", "dealt"))
    lives = track(trace, roster, cols=("t", "hp"))
    wave = track(trace, {guid for guid, entry in trace.entries.items() if entry in ATTACKERS},
                 cols=("t", "y", "hp", "target"))
    steps = foot_steps(trace)
    every = jumps(trace)

    def boarders_at(moment: int) -> tuple[int, float]:
        last = {guid: next((spot for spot in reversed(spots) if moment - SAMPLE_GAP_MS <= spot[0] <= moment), None)
                for guid, spots in wave.items()}
        alive = {guid: spot[2] for guid, spot in last.items() if spot and spot[2] > 0 and deck_side(spot[1]) == "home"}
        return len(alive), sum(health / 100 * (trace.maxhp_at(guid, moment) or 0) for guid, health in alive.items())

    out = []
    for start, stop in freezes(trace):
        seen = appeared(trace, start)
        begin = start if seen is None else seen
        mage = killed_mage(healths, start, stop)
        by_duty = {guid: value_at(duty.get(guid, []), start) or "none" for guid in roster}
        crossed = []
        for guid in sorted(guid for guid, held in by_duty.items() if held == "homeranged"):
            landed = next((jump["landed"] for jump in every if jump["guid"] == guid and jump["way"] == "out" and
                           begin <= jump["t"] < stop and jump["landed"] is not None), None)
            cast = next((rec["t"] for rec in trace.of("cast") if rec.get("s") == guid and mage and
                         rec.get("tgt") == mage and begin <= rec["t"] <= stop), None)
            crossed.append((guid, None if landed is None else landed - begin, None if cast is None else cast - begin))
        yards_by: dict[str, float] = collections.defaultdict(float)
        hurt: collections.Counter = collections.Counter()
        for guid, held in by_duty.items():
            yards_by[held] += sum(step for then, _, step in steps.get(guid, [])
                                  if begin <= then < stop + HOME_JUMPS_MS)
            rows = dealt.get(guid, [])
            hurt[held] += sum(max(0, now[2] - then[2]) for then, now in zip(rows, rows[1:])
                              if mage and now[1] == mage and begin <= now[0] <= stop + SAMPLE_GAP_MS)
        aims = collections.Counter(by_duty.get(target, "pet") for spots in wave.values()
                                   for when, y, health, target in spots
                                   if begin <= when <= stop and health > 0 and target and deck_side(y) == "home")
        low = {held: min((health for guid, who in by_duty.items() if who == held for when, health in lives.get(guid, [])
                          if begin <= when <= stop), default=None) for held in ("hometank", "homeheal")}
        fallen = [(rec["g"], at(trace, rec["g"], rec["t"])) for rec in combat_deaths(trace) if begin <= rec["t"] <= stop]
        died = [guid for guid, where in fallen if where and deck_side(where[1]) == "home"]
        out.append({"start": start, "crossed": crossed, "yards": dict(yards_by), "hurt": +hurt,
                    "wave": [boarders_at(moment) for moment in (begin, start, stop)], "aims": aims, "low": low,
                    "died": died, "left": collections.Counter(held for held in by_duty.values()
                                                              if held in ("hometank", "homeheal", "cannon"))})
    return out


def rocket_hits(trace: Trace) -> collections.Counter:
    """Rocket Artillery explosions that hit a bot, by its duty."""
    duty = holder_spans(trace, DUTY, pull_end(trace))
    roster = roster_guids(trace)
    return collections.Counter(value_at(duty.get(rec["d"], []), rec["t"]) or "none" for rec in trace.of("dmg")
                               if rec.get("sp") in EXPLOSIONS and rec.get("d") in roster)


def attackers_home(trace: Trace) -> list[tuple[int, int]]:
    """`(t, boarders alive on the raid's own deck)` per snapshot."""
    found = {guid for guid, entry in trace.entries.items() if entry in ATTACKERS}
    count = collections.Counter()
    for spots in track(trace, found, cols=("t", "y", "hp")).values():
        for when, y, health in spots:
            if when >= 0 and health > 0 and deck_side(y) == "home":
                count[when] += 1
    return sorted(count.items())


def span_time(trace: Trace, key: str) -> dict[str, tuple[int, int]]:
    """Per value of a per-bot key: `(bots, ms held summed over bots)`."""
    bots: dict[str, set[int]] = collections.defaultdict(set)
    held: dict[str, int] = collections.defaultdict(int)
    for guid, spans in holder_spans(trace, key, pull_end(trace)).items():
        for value, start, stop in spans:
            bots[value].add(guid)
            held[value] += stop - start
    return {value: (len(bots[value]), held[value]) for value in held}


def entries(trace: Trace, key: str, idle: str = "none") -> dict[str, tuple[int, int]]:
    """Per value but `idle`: `(times a bot entered it, bots)`."""
    count: dict[str, int] = collections.defaultdict(int)
    bots: dict[str, set[int]] = collections.defaultdict(set)
    for guid, spans in holder_spans(trace, key, pull_end(trace)).items():
        for value, _, _ in spans:
            if value != idle:
                count[value] += 1
                bots[value].add(guid)
    return {value: (count[value], len(bots[value])) for value in count}


def fury_stretches(trace: Trace) -> list[dict]:
    """Per stretch the captain's stacks held a tank window open: `start`, `stop`, and `levels`, the
    `(t, level)` steps through it."""
    out: list[dict] = []
    current = None
    for value, start, stop in latch_spans(trace, FURY_WINDOW, pull_end(trace)):
        level = int(value) if value.isdigit() else 0
        if not level:
            current = None
            continue
        if current is None:
            current = {"start": start, "stop": stop, "levels": []}
            out.append(current)
        current["stop"] = stop
        current["levels"].append((start, level))
    return out


def casts_named(trace: Trace, wanted: frozenset) -> list[tuple[int, int, str]]:
    """`(t, guid, spell name)` for every cast of one of `wanted` by a roster tank, once per ms. A damage
    dealer's Divine Protection or Icebound Fortitude is not a tank button."""
    tanks = {guid for guid in roster_guids(trace) if trace.role(guid) == "tank"}
    named = ((rec["t"], rec.get("s"), trace.spells.get(rec.get("sp"), "")) for rec in trace.of("cast")
             if rec.get("s") in tanks)
    return sorted({cast for cast in named if cast[2] in wanted})


def deck_at(trace: Trace, guid: int, when: int) -> str:
    """The `gsb.deck` value a bot held at `when`, `?` when it noted none."""
    for value, start, stop in holder_spans(trace, DECK, pull_end(trace)).get(guid, []):
        if start <= when < stop:
            return value
    return "?"


def dealers(trace: Trace) -> set:
    return {guid for guid in roster_guids(trace) if trace.role(guid) in DEALERS}


def burst_casts(trace: Trace) -> list[tuple[int, int, str, str]]:
    """`(t, guid, spell name, pick)` per personal burst cast of a damage dealer, `pick` its `gsb.target` then.
    Trinkets are procs with no one id, so only their veto rows show."""
    picks = holder_spans(trace, TARGET, pull_end(trace))
    who = dealers(trace)
    return [(rec["t"], rec["s"], BURST_SPELLS[rec["sp"]], value_at(picks.get(rec["s"], []), rec["t"]) or "none")
            for rec in trace.of("cast")
            if rec.get("sp") in BURST_SPELLS and rec.get("s") in who and not rec.get("tr")]


def gate_holds(trace: Trace) -> tuple[collections.Counter, set]:
    """The base burst gate's veto rows on a damage dealer's personal cooldown, by its `gsb.target` then, and
    the bots held. A row is written only when the verdict changes, so these count rows, not ticks."""
    picks = holder_spans(trace, TARGET, pull_end(trace))
    who = dealers(trace)
    rows = collections.Counter()
    bots = set()
    for rec in trace.of("veto"):
        guid = rec.get("g")
        if rec.get("m") != BURST_GATE or guid not in who or rec.get("a") in FOR_OTHERS:
            continue
        rows[value_at(picks.get(guid, []), rec["t"]) or "none"] += 1
        bots.add(guid)
    return rows, bots


def party_burst(trace: Trace) -> dict | None:
    rows = boarding(trace)
    if not rows:
        return None
    who = dealers(trace)
    boarders = {guid for guid, spans in holder_spans(trace, DUTY, pull_end(trace)).items()
                if any(value == "boarder" for value, _, _ in spans)}
    party = (set(rows[0]["went"]) | boarders) & who
    thaw = rows[0]["stop"]
    early = [cast for cast in burst_casts(trace) if cast[1] in party and cast[0] < thaw]
    held = [rec for rec in trace.of("veto") if rec.get("m") == MAGE_HOLD and rec.get("g") in party
            and rec["t"] < thaw]
    return {"thaw": thaw, "party": party, "kept": [cast for cast in early if cast[3] == "mage"],
            "spent": [cast for cast in early if cast[3] != "mage"], "held": held}


def lust_casts(trace: Trace) -> list[tuple[int, int, str]]:
    roster = roster_guids(trace)
    return [(rec["t"], rec["s"], LUST[rec["sp"]]) for rec in trace.of("cast")
            if rec.get("sp") in LUST and rec.get("s") in roster]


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
    print(f"    {'from':>9}  {'held':>9}  {PHASE}")
    for value, start, stop in steps:
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {value}")
    for key, label in ((FURY, "stacks at the thaw"), (RETREAT, "retreat latched at")):
        marks = instance_marks(trace, key)
        if marks:
            print(f"  {label}: " + ", ".join(f"{value} at {clock(when)}" for when, value in marks))


def show_duties(trace: Trace) -> None:
    print("DUTIES")
    if not mine(trace):
        return
    rows = duties(trace)
    if not rows:
        print(f"  {DUTY} never written")
        return
    for duty in sorted(rows):
        print(f"  {duty:<11} {names(trace, rows[duty])}")


def show_decks(trace: Trace) -> None:
    print("DECKS")
    if not mine(trace):
        return
    rows = deck_rows(trace)
    if not rows:
        print(f"  {DECK} never written")
        return
    print(f"  {'bot':<14}" + "".join(f"{value:>10}" for value in DECKS) + "  trips")
    for guid in sorted(rows, key=lambda guid: trace.name(guid)):
        held = rows[guid]["held"]
        cells = "".join(f"{clock(held.get(value, 0)):>10}" for value in DECKS)
        print(f"  {trace.name(guid):<14}{cells}  {rows[guid]['trips']:>5}")


def show_boarding(trace: Trace) -> None:
    print("BOARDING")
    if not mine(trace):
        return
    rows = boarding(trace)
    if not rows:
        print("  no freeze")
        return
    for row in rows:
        steps = ", ".join(f"{label} +{clock(row[label] - row['start'])}" if row[label] is not None else missing
                          for label, missing in (("go", "nobody went"), ("held", "no tank held him"),
                                                 ("party", "no party"), ("back", "no return")))
        retreat = f"  {row['retreats']} retreat(s)" if row["retreats"] else ""
        print(f"  frozen {clock(row['start'])} for {clock(row['stop'] - row['start'])}: {steps}{retreat}"
              f"  ({len(row['went'])} bot(s))")


def after(value: int | None) -> str:
    return "never" if value is None else f"{value / 1000:+.1f}"


def show_freezes(trace: Trace) -> None:
    print("FREEZES (seconds from the ice)")
    if not mine(trace):
        return
    rows = freeze_rows(trace)
    if not rows:
        print("  no freeze")
        return
    home = attackers_home(trace)
    for row in rows:
        total = sum(row["victims"].values())
        aims = ", ".join(f"{who} {100 * count / total:.0f}%" for who, count in row["victims"].most_common())
        seen = "" if row["mage"] is None else f"mage seen {after(row['mage'])}, "
        alive = [next((count for when, count in reversed(home) if moment - SAMPLE_GAP_MS <= when <= moment), 0)
                 for moment in (row["start"], row["start"] + row["length"])]
        print(f"  {clock(row['start'])} for {row['length'] / 1000:.1f} s: {seen}tank landed {after(row['tank'])}, party "
              f"{after(row['party'])}, first hit on the mage {after(row['hit'])}")
        print("    gunners seated after the thaw: " + (", ".join(after(seat) for seat in row["seats"]) or "no gunner"))
        print(f"    his target: {aims or 'no captain seen'}; attackers on our deck: {alive[0]} at the ice, "
              f"{alive[1]} at the thaw" +
              (f"; he went first for {row['opener'][0]} at {after(row['opener'][1])}" if row["opener"] else ""))


def show_jumps(trace: Trace) -> None:
    print("JUMPS (seconds from the mage's appearance on the way out, from the thaw on the way home)")
    if not mine(trace):
        return
    rows = jump_rows(trace)
    if not rows:
        print("  no freeze")
        return
    for row in rows:
        print(f"  freeze at {clock(row['start'])}")
        for way in ("out", "home"):
            crossed = [jump for jump in row[way] if jump["landed"] is not None]
            if not row[way]:
                print(f"    {way:<4} no jump")
                continue
            lengths = collections.Counter(next(label for most, label in JUMP_LENGTHS if jump["yards"] <= most)
                                          for jump in crossed)
            print(f"    {way:<4} {len(row[way])} jump(s): " +
                  ", ".join([f"{lengths[label]} {label}" for _, label in JUMP_LENGTHS if lengths[label]] +
                            [f"{len(row[way]) - len(crossed)} never landed"] * (len(row[way]) > len(crossed))) +
                  f"; {sum(jump['stopped'] for jump in row[way])} stopped in the air")
            for who in sorted({jump["duty"] for jump in crossed}):
                theirs = [jump for jump in crossed if jump["duty"] == who]
                middle = {key: statistics.median(jump[key] for jump in theirs) for key in ("since", "before", "after")}
                last = max(jump["since"] for jump in theirs)
                print(f"         {who:<10} {len(theirs)}  landed {after(middle['since'])}, last {after(last)}; on foot "
                      f"{middle['before']:.0f} yd before, {middle['after']:.0f} yd in the 5 s after")
    refused = [rec for rec in notes(trace, JUMP) if rec.get("txt") == "refused"]
    if refused:
        print("  refused by the server: " + ", ".join(f"{trace.name(rec['g'])} {clock(rec['t'])}" for rec in refused))


def show_ranged(trace: Trace) -> None:
    print("HOME RANGED (seconds from the mage's appearance)")
    if not mine(trace):
        return
    rows = ranged_rows(trace)
    if not rows:
        print("  no freeze")
        return
    for row in rows:
        crossed = row["crossed"]
        over = [landed for _, landed, _ in crossed if landed is not None]
        first = [cast for _, _, cast in crossed if cast is not None]
        print(f"  freeze at {clock(row['start'])}: {len(over)} of {len(crossed)} crossed")
        if over or first:
            print("    landed " + (after(statistics.median(over)) if over else "never") + ", first cast on him " +
                  (after(statistics.median(first)) if first else "never") + ": " +
                  ", ".join(f"{trace.name(guid)} {after(landed)}/{after(cast)}" for guid, landed, cast in crossed))
        shown = sorted(row["yards"], key=lambda held: SHOWN_DUTIES.index(held) if held in SHOWN_DUTIES else 99)
        print(f"    yards on foot until {HOME_JUMPS_MS // 1000} s after the thaw: " +
              ", ".join(f"{held} {row['yards'][held]:.0f}" for held in shown))
        print("    damage on him: " + (", ".join(f"{held} {total / 1000:.0f}k" for held, total in
                                                  row["hurt"].most_common()) or "none"))
        print("    our deck, left with " + ", ".join(f"{count} {held}" for held, count in sorted(row["left"].items())) +
              ": boarders " + ", ".join(f"{count} ({health / 1000:.0f}k) {label}" for (count, health), label in
                                        zip(row["wave"], ("at his appearance", "at the ice", "at the thaw"))))
        print(f"      they hit {by_pick(row['aims']) or 'nobody'}; lowest health " +
              ", ".join(f"{held} {'?' if health is None else f'{health:.0f}%'}" for held, health in row["low"].items())
              + f"; died there {names(trace, row['died'])}")


def show_walking(trace: Trace) -> None:
    print("WALKING")
    if not mine(trace):
        return
    rows = walked(trace)
    total = sum(sum(sides.values()) for sides in rows.values())
    minutes = pull_end(trace) / 60000
    print(f"  {total:.0f} yd on foot by the raid" + (f", {total / minutes:.0f} a minute" if minutes > 0 else ""))
    for who, sides in sorted(rows.items(), key=lambda item: -sum(item[1].values())):
        print(f"    {who:<11}" + "".join(f"{side} deck {sides.get(side, 0):>5.0f}  " for side in ("home", "enemy")).rstrip())
    hits = rocket_hits(trace)
    print(f"  rocket hits: {sum(hits.values())}" + (f" ({by_pick(hits)})" if hits else ""))
    home = attackers_home(trace)
    if home:
        when, most = max(home, key=lambda item: (item[1], -item[0]))
        print(f"  attackers alive on the home deck: at most {most}, first at {clock(when)}")


def show_targets(trace: Trace) -> None:
    print("TARGETS")
    if not mine(trace):
        return
    for key in (TARGET, STAND):
        rows = span_time(trace, key)
        if not rows:
            print(f"  {key} never written")
            continue
        print(f"  {key}: " + ", ".join(f"{value} {bots} bot(s) {clock(held)}"
                                       for value, (bots, held) in sorted(rows.items())))


def show_cannons(trace: Trace) -> None:
    print("CANNONS")
    if not mine(trace):
        return
    rows = span_time(trace, CANNON)
    if not rows:
        print(f"  {CANNON} never written")
        return
    for value, (bots, held) in sorted(rows.items()):
        print(f"  {value:<9} {bots} gunner(s)  {clock(held)}")


def show_dodges(trace: Trace) -> None:
    print("DODGES")
    if not mine(trace):
        return
    rows = entries(trace, DODGE)
    if not rows:
        print("  no dodge")
        return
    for value, (count, bots) in sorted(rows.items()):
        print(f"  {value:<7} {count} dodge(s) by {bots} bot(s)")


def show_defensives(trace: Trace) -> None:
    print("TANK DEFENSIVES")
    if not mine(trace):
        return
    casts = casts_named(trace, TANK_BUTTONS)
    picks = [rec for rec in notes(trace, DEFENSIVE) if rec.get("txt") != "idle"]
    stretches = fury_stretches(trace)
    spent_in = set()
    covered = 0
    for index, stretch in enumerate(stretches, 1):
        low, high = stretch["start"] - WINDOW_LEAD_MS, stretch["stop"] + WINDOW_TAIL_MS
        steps = ", ".join(f"window {level} from {clock(when)}" for when, level in stretch["levels"])
        # Only the tank on his deck answers his stacks; the home tank's buttons belong to the boarders
        spent = [cast for cast in casts
                 if low <= cast[0] <= high and deck_at(trace, cast[1], cast[0]) == "enemy"]
        spent_in.update(spent)
        covered += bool(spent)
        offered = collections.Counter(f"{trace.name(rec['g'])} {rec['txt']}" for rec in picks
                                      if low <= rec["t"] <= high)
        print(f"  {index}  stacks past a window for {clock(stretch['stop'] - stretch['start'])}: {steps}")
        print("      cast     " + (", ".join(f"{name} {trace.name(guid)} {(when - stretch['start']) / 1000:+.1f}s"
                                              for when, guid, name in spent) or "none"))
        if offered:
            print("      offered  " + ", ".join(f"{what} x{count}" for what, count in sorted(offered.items())))
    elsewhere = [cast for cast in casts if cast not in spent_in]
    if elsewhere:
        print("  off the windows  " + ", ".join(
            f"{name} {trace.name(guid)} {clock(when)} on the {deck_at(trace, guid, when)} deck"
            for when, guid, name in elsewhere))
    calls = notes(trace, HUMAN_CALL)
    if calls:
        print("  calls to a human tank  " + ", ".join(f"{rec['txt']} {clock(rec['t'])}" for rec in calls))
    if not stretches and not elsewhere and not calls:
        print("  no tank button cast, and the captain's stacks never reached a window")
        return
    print(f"\n  {covered} of {len(stretches)} stack windows saw a tank button; a window opens when his stacks add"
          " 50% to his hit, the second at 100%")


def yards(value: float | None) -> str:
    return f"{value:.1f} yd" if value is not None else "? yd"


def show_cleave(trace: Trace) -> None:
    print("CLEAVE")
    if not mine(trace):
        return
    swings = cleaves(trace)
    if not swings:
        print("  no Cleave landed")
        return
    chained = [swing for swing in swings if swing["others"]]
    stands = collections.Counter(stand for swing in chained for _, stand, _, _ in swing["others"])
    killed = sum(len(swing["killed"]) for swing in swings)
    print(f"  {len(swings)} swing(s): {len(swings) - len(chained)} on his target alone, {len(chained)} chained to "
          f"{sum(stands.values())} more (" + ", ".join(f"{stand} {count}" for stand, count in stands.most_common())
          + f"), {killed} killed")
    gapped = [swing["gap"] for swing in swings if swing["gap"] is not None]
    if gapped:
        close = sum(1 for gap in gapped if gap < CLEAVE_JUMP)
        print(f"  his target within {CLEAVE_JUMP:.0f} yd of a bot on the landing point: {close} of {len(gapped)} "
              f"swing(s) with one there, closest {min(gapped):.1f} yd")
    for swing in chained[:CLEAVE_LINES]:
        dead = set(swing["killed"])
        others = ", ".join(f"{trace.name(guid)} {stand} {yards(gap)}" + (" killed" if guid in dead else "")
                           for guid, stand, gap, _ in swing["others"])
        missed = "" if swing["hit"] else " (missed)"
        print(f"    {clock(swing['t'])}  on {trace.name(swing['target'])}{missed} + {others}")
    if len(chained) > CLEAVE_LINES:
        print(f"    ... {len(chained) - CLEAVE_LINES} more chained swing(s)")


def guide_landing(trace: Trace) -> tuple[str, str]:
    swings = cleaves(trace)
    gapped = [swing["gap"] for swing in swings if swing["gap"] is not None]
    close = sum(1 for gap in gapped if gap < CLEAVE_JUMP)
    hits = sum(1 for swing in swings for _, stand, _, _ in swing["others"] if stand == "landing")
    return ("pass" if not close else "FAIL"), (f"{close} of {len(gapped)} swing(s) in reach, {hits} chain hit(s) on "
                                               "the landing point")


def guide_party_burst(trace: Trace) -> tuple[str, str]:
    burst = party_burst(trace)
    if burst is None:
        return "n/a", "no freeze"
    picks = collections.Counter(pick for _, _, _, pick in burst["spent"])
    measured = f"{len(burst['kept'])} on the mage, {len(burst['spent'])} elsewhere"
    return ("FAIL" if burst["spent"] else "pass"), measured + (f" ({by_pick(picks)})" if picks else "")


GUIDE = (
    ("captain off the landing",
     f"no Cleave target within {CLEAVE_JUMP:.0f} yd of a board healer on the landing point", guide_landing),
    ("burst saved for the mage",
     "no boarding-party personal burst before the first freeze mage dies but on him", guide_party_burst),
)


def show_guide(trace: Trace) -> None:
    print("GUIDE")
    if not mine(trace):
        return
    print("  each guide tactic: pass or FAIL against its rule [in brackets], then what the pull measured\n")
    for name, rule, measure in GUIDE:
        verdict, measured = measure(trace)
        print(f"    {name:<24} {verdict:<4}  [{rule}] {measured}")


def by_pick(counts: collections.Counter) -> str:
    return ", ".join(f"{pick} {count}" for pick, count in counts.most_common())


def show_burst(trace: Trace) -> None:
    print("BURST")
    if not mine(trace):
        return
    casts = burst_casts(trace)
    total = len(dealers(trace))
    if casts:
        picks = collections.Counter(pick for _, _, _, pick in casts)
        print(f"  personal: {len(casts)} cast(s) by {len({guid for _, guid, _, _ in casts})} of {total} damage "
              f"dealer(s), on {by_pick(picks)}")
        for when, guid, spell, pick in sorted(casts)[:BURST_LINES]:
            print(f"    {clock(when)}  {trace.name(guid)} {spell} on its {pick} pick")
        if len(casts) > BURST_LINES:
            print(f"    ... {len(casts) - BURST_LINES} more")
    else:
        print(f"  personal: none cast by {total} damage dealer(s)")
    rows, bots = gate_holds(trace)
    if rows:
        print(f"  held by the boss-only gate: {sum(rows.values())} veto row(s) by {len(bots)} bot(s), on "
              f"{by_pick(rows)}")
    party = party_burst(trace)
    if party is not None:
        held = party["held"]
        print(f"  boarding party, {len(party['party'])} damage dealer(s), until the first mage died at "
              f"{clock(party['thaw'])}: {len(party['kept'])} cast(s) on him, {len(party['spent'])} elsewhere; "
              f"{len(held)} hold row(s) by {len({rec['g'] for rec in held})} bot(s)")
        for when, guid, spell, pick in party["spent"][:BURST_LINES]:
            print(f"    {clock(when)}  {trace.name(guid)} {spell} on its {pick} pick")
        if len(party["spent"]) > BURST_LINES:
            print(f"    ... {len(party['spent']) - BURST_LINES} more")
    lusts = lust_casts(trace)
    print("  lust: " + (", ".join(f"{spell} {trace.name(guid)} {clock(when)}" for when, guid, spell in lusts)
                        or "none cast"))


def show_cheats(trace: Trace) -> None:
    print("CHEATS")
    if not mine(trace):
        return
    rows = own_cheats(trace)
    if not rows:
        print("  no gsb.* or icc.* cheat fired")
        return
    for key, entry in rows:
        print(f"  {key}  {entry['n']} use(s) from {clock(entry['first'])}  by {names(trace, entry['bots'])}")


SECTIONS = (
    ("phases", "gsb.phase, and the captain's stacks at each thaw and retreat", show_phases),
    ("duties", "gsb.duty: who boards, who mans a cannon, who holds the deck", show_duties),
    ("decks", "per bot, time on each deck and the trips across", show_decks),
    ("boarding", "per freeze, when the party went and came back", show_boarding),
    ("freezes", "per freeze: the landings, the mage's end, the seats after the thaw, the captain's victims", show_freezes),
    ("jumps", "rocket jumps per freeze: length, landing, yards on foot before and after, stops", show_jumps),
    ("ranged", "per freeze: the home ranged on the mage, yards by duty, damage on him, the raid's own deck", show_ranged),
    ("walking", "yards on foot by duty, rocket hits, attackers on the home deck", show_walking),
    ("targets", "time per pick rule, and the stands held", show_targets),
    ("cannons", "what the cannons aimed at, and any overheat", show_cannons),
    ("dodges", "Rocket Artillery and Burning Pitch dodges", show_dodges),
    ("defensives", "the tank buttons spent on the captain's stacks and boarding waves", show_defensives),
    ("cleave", "each Cleave of the enemy captain, who it chained to and from where", show_cleave),
    ("burst", "burst by pick, gate holds, the boarders' to the first mage, lust", show_burst),
    ("cheats", "this encounter's cheat uses", show_cheats),
    ("guide", "the captain hold and the saved burst: pass or FAIL against each rule", show_guide),
)

SUMMARY = ("freezes", "jumps", "ranged", "walking", "cleave")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

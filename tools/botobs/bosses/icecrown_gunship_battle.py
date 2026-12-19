#!/usr/bin/env python3
"""Read an Icecrown Gunship Battle pull from a RaidObs trace: the freezes, the roster, the boarding party.

    icecrown_gunship_battle.py <file>             every section
    icecrown_gunship_battle.py <file> --phases    gsb.phase, and the captain's stacks at each thaw and retreat
    icecrown_gunship_battle.py <file> --duties    gsb.duty: who boards, who mans a cannon, who holds the deck
    icecrown_gunship_battle.py <file> --decks     per bot, time on each deck and the trips across
    icecrown_gunship_battle.py <file> --boarding  per freeze, when the party went and came back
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
- **`gsb.board` is per bot**: `wait` at the launch point until a tank holds the captain, `go`, `back` once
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
- **The boarding party saves its personal burst for the first freeze mage.** Its damage dealers are those
  that crossed in the first freeze or held `boarder`; a cast before that mage died counts as saved only on
  their `mage` pick, which exists on his deck alone. The Gunship's hold shows as `icc burst window` vetoes.
"""
from __future__ import annotations

import collections
import pathlib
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
DECKS = ("friendly", "between", "enemy", "cannon", "falling")
# A button counts for a stretch of windows from this long before it opens until this long after it closes
WINDOW_LEAD_MS = 1500
WINDOW_TAIL_MS = 4000
TANK_BUTTONS = frozenset({"Last Stand", "Shield Wall", "Divine Protection", "Barkskin", "Frenzied Regeneration",
                          "Survival Instincts", "Anti-Magic Shell", "Vampiric Blood", "Icebound Fortitude"})
DIFFICULTIES = {0: "10N", 1: "25N", 2: "10H", 3: "25H"}
CLEAVE = 15284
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
                if not start <= begin <= stop + 15000:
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
    """The boarding party's personal burst before the first freeze mage died, None with no freeze: `thaw`,
    `party` (damage dealers that went across in that freeze or held the boarder duty), `kept` and `spent`, its
    casts on its `mage` pick and on anything else, and `held`, the Gunship burst window's veto rows on it."""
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
    ("targets", "time per pick rule, and the stands held", show_targets),
    ("cannons", "what the cannons aimed at, and any overheat", show_cannons),
    ("dodges", "Rocket Artillery and Burning Pitch dodges", show_dodges),
    ("defensives", "the tank buttons spent on the captain's stacks and boarding waves", show_defensives),
    ("cleave", "each Cleave of the enemy captain, who it chained to and from where", show_cleave),
    ("burst", "burst by pick, gate holds, the boarders' to the first mage, lust", show_burst),
    ("cheats", "this encounter's cheat uses", show_cheats),
    ("guide", "the captain hold and the saved burst: pass or FAIL against each rule", show_guide),
)

SUMMARY = ("cleave",)


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

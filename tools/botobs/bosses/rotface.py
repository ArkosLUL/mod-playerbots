#!/usr/bin/env python3
"""Read a Rotface pull from a RaidObs trace: the Big Oozes and their kiter, the carriers, the dodges.

    rotface.py <file>               every section
    rotface.py <file> --births      each Big Ooze's birth, whom its opening swing hit, who was shielded
    rotface.py <file> --oozes       who the Big Oozes hit, the kiter, its duty and its freedom
    rotface.py <file> --grabs       Big Oozes off the kiter: their time by holder, who took them, the casts on them
    rotface.py <file> --carriers    each bot walking its ooze to a merge, each cure, shield, freedom and cure walk duty
    rotface.py <file> --dodges      each dodge by hazard and how it went
    rotface.py <file> --spread      the places, the flooding quadrant and the ooze spot
    rotface.py <file> --walks       per role the share of its time spent walking and what for, the place changes
    rotface.py <file> --vilegas     heroic Vile Gas: each cast, how many stood out of his pick range, who it hit
    rotface.py <file> --bursts      each Unstable Ooze Explosion: melee out of his pick range after it, their dodges
    rotface.py <file> --tanks       whom Rotface hit, the tank he opened on kiting, his spans on others, the taker
    rotface.py <file> --kiterdeaths each death of the elected kiter: Big Oozes on it, its duty and dodges before
    rotface.py <file> --cheats      this encounter's cheat uses
    rotface.py <file> --guide       each video-guide tactic: its measured value, pass or fail against its rule

Rotface has no phase. What the generic views miss here:

- **The Big Oozes' victims are the snapshot's target column.** Nothing fixates them, so a Big Ooze
  on anyone but the kiter is threat the kiter lost.
- **A Big Ooze is born when it casts Radiating Ooze on itself**, and swings at once at the player
  nearest its birth spot, usually the carrier just cured beside it: `--births` names that player and
  who stood within 10 yd under Divine Shield, Ice Block, Deterrence or Hand of Protection. An immune
  swing leaves no damage record, so behind a shield the swing named is the ooze's next, on whoever it
  turned to. `rf.shield` is keyed on the player due a shield before such a merge, its value the bot
  casting it, the player itself for its own button. Each birth says how its second Little Ooze came
  out: `cure`, `low cure` (the carrier under 35%), `lapse` (the infection ended uncured: expiry, a
  purge, a death) or `littles` (no infection ended, both were already out); `beside` gives the yards
  to another Big Ooze alive and not bursting, a birth the carriers should have merged into that one.
- **A Big Ooze off the kiter is threat someone else put on it**: `--grabs` splits the oozes' time
  between the kiter, his tank (the tank Rotface held longest) and the other roles, and names each ooze
  taken off the kiter past its opening swing with the casts its new holder put on it in the 8 s before.
- **Vile Gas lands on whoever stood within 8 yd of its victim when Putricide cast it**, 3.5 s before it
  lands, so moving after the cast changes nothing. He picks the victim among players more than 14.5 yd
  from Rotface while 8 (25-man) or 3 (10-man) stand there, else among everyone: `--vilegas` counts
  them at each cast (`out`) and marks a cast with too few `short`, one while explosion marks fly `marks`,
  and the gas deaths and deaths to his melee on a confused tank up to the next cast `died`.
- **An Unstable Ooze Explosion marks every player's spot**, and the dodges off those marks can carry
  the melee pile past his pick range for the 6-12 s the marks fly: `--bursts` counts them.
- **The tank he opens on is the main tank**, since the pull engages him on it. Kiting while the other
  tank lives means a threat flicker swapped the two jobs; `--tanks` times that, and each span past
  the opening he spent on someone but a tank. `rf.taker` is the one live tank once he has spent 2 s
  on no tank, due to take him and leave the oozes to a Death Knight or paladin damage dealer, `0`
  none: `--tanks` gives each with when he left the tanks and when it held him.
- **`rf.kiter` is the elected bot, `rf.bigooze` its duty**: a tank, or with one bot tank a Death Knight
  or paladin damage dealer. `spot` waiting at the ooze spot for the first merge, `pickup <ooze>` with
  one not on it, `kite <ooze>` on the kite ring, `wade <ooze>` through a flood with no dry leg left,
  `hold <ooze>` while the kiter carries an ooze itself, `none`; older builds also wrote `tank <ooze>`,
  holding it at the spot under 3 stacks. `rf.freedom` is the bot due to free a slowed kiter, the kiter
  itself included, `0` none. A dead kiter hands its oozes to the next, so one death can start a chain:
  `--kiterdeaths` gives each with the Big Oozes on it, their damage in the 10 s before, and its last
  duty and dodge rows.
- **`rf.carrier` is per bot**: `ooze` walking to a Big Ooze, `wade` to one in a flood its infection would
  lapse waiting out, `little` to another Little Ooze, `spot` to the ooze spot, `none` once it carries
  nothing. `rf.dispel` is keyed on the infected player, its value the bot that cures it; the duty opens
  only once the carrier stands where its ooze merges, the first
  carrier stands 12 yd from all but the kiter (a bot 30 yd or more from his spawn), or it runs low,
  and, with a Big Ooze live, 10 yd clear of a stray (another's Little Ooze no Big Ooze will absorb).
  `rf.curewalk` is per curer: the carrier it walks to with no cure in reach, `none`.
  `rf.carrierfreedom` is keyed on a carrier, players included, slowed by a snare or root Hand of Freedom
  lifts (a flood's) on its way to a merge, its value the bot freeing it, a bot carrier itself for its
  own button.
- **`rf.dodge` is `<hazard> <branch> <yards>`**: hazard `spray`, `mark`, `sticky`, `flood`, `gas`,
  `burst` (a Big Ooze casting its explosion), `ooze`, `little` or `stray` (an infected carrier off a
  stray); branch `place` (the bot's own place, clear of it), `stay` (a spot it keeps as its
  place), `move`, `out` (heroic, an outer bot kept out of his Vile Gas pick range), `in` (heroic, a
  melee bot or his tank kept inside it), `tight` or `cross` (a walk across another hazard); `hold`
  while a dodge is in flight, `<hazard> none` with no clear spot, `<hazard> locked` when the walk was
  refused, `pinned` when the bot can't move. `--dodges` also counts carriers' dodges of 15+ yd
  by role, and those ending within 12 yd of him: a carrier's job is the Big Ooze out on the kite ring.
- **`rf.place` is `<why> <bearing> <yards>`**, the place a healer or ranged bot stands at, from his
  spawn: `start` at the pull, `flood`, `sticky` or `range` (his pick range, the outer edge or a lone
  healer's reach) once its place is lost to it, `crowd` for a roomier one, `back` after a carry, cure or
  freer walk; `dodge` where a dodge ended and `here` where it stood, both kept without a walk; `none`
  once a duty releases it. Builds to `9aed8c1b4` wrote `rf.slot` instead: 1-6 the inner ring, 7-19 the
  outer, 20 the stack behind him, 21 a heroic overflow spot, `0` a release. `rf.flood` and
  `rf.oozespot` are quadrants counter-clockwise from east, 1-4, `0` for none.
- **`--walks` counts a bot as walking when two snapshots lie over 0.35 yd apart**, for the mover that
  last ordered it: `back after a dodge` is a stand walk to a place the bot dodged off, `new place` one
  to a place it was given, by reason; `dodge <hazard>` the dodge itself.
- **`--guide` measures the video guide's tactics**, each against the rule it prints, `n/a` when it
  had no case: the first Heroism 4-8 s in, with a shaman in the raid; bot healers beyond his pick range
  with 3+ healers; a first infection (no ooze or other infection up, none ended in the 1.5 s before,
  none joining before it ends, not ended by the kill or a death) cured 10 yd from all but the kiter; Big
  Ooze swings on the kiter past each opening; Divine Sacrifice on each explosion ending before the kill
  while a holy or protection paladin lives with it off cooldown and free of Vile Gas's confusion for
  part of the cast's last 2.5 s, none in the 21 s before; an infected druid, death knight or enhancement
  shaman bot (not a tank or the kiter, no defensive in the minute before, not confused through those 3 s,
  not ended by the kill inside them) pressing one within 3 s; each infection ending while a Big Ooze
  lives ending within 8 yd of one, so its Little Ooze merges (the kill removes every infection with time
  left on it 0-0.5 s before the end record, so those count as ended by it; a carrier confused through the
  last 2.5 s is left out); Hand of
  Freedom within 3 s on an infected player a flood slows (a second or more of slow and infection, short of
  6 yd from a live Big Ooze, unless freed) 6+ yd from one with a paladin bot in 30 yd whose own Hand is off
  its 25 s cooldown; Hand of Freedom within 6 s on a kiter a flood slow holds under 3.5 yd/s over 2 s of
  moving on its `kite` or `wade` duty with a Big Ooze on it while a non-tank paladin bot lives with its Hand
  off cooldown (a kiter on `hold` carries its own infection and stands for the merge); Nitro Boosts
  only on an infected carrier or the kiter. A first cure is judged on the snapshot nearest it.
  `rf.sacrifice` is the paladin due to cast it for the explosion under way, `0` none.
"""
from __future__ import annotations

import bisect
import collections
import math
import pathlib
import sys

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import icecrown_citadel as icc  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.geometry import NEAREST, at, frames, guids_of_entry  # noqa: E402
from raidobs.probes import emitted_keys, holder_spans, latch_spans, resolve_guids, silent_keys  # noqa: E402
from raidobs.space import threat_share  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, is_player, notes  # noqa: E402

ENCOUNTER = "rotface"
TITLE = "Rotface"
ROTFACE = 36627
BIG_OOZE = (36899, 38123)
BIRTH_SPELL = 69760
SWING_WINDOW_MS = 3000
SWING_DEATH_MS = 2000
GAS_LANDS = {69240, 71218, 73019, 73020}
GAS_PULSES = {69244, 71288, 73173, 73174}
GAS_CONFUSE = 69248
GAS_FLIGHT_MS = 6000
PICK_RANGE = 14.5
PICKS_NEEDED = {False: 3, True: 8}
BURST_CAST = 69839
BURST_CAST_MS = 4000
MARK_FLIGHT_MS = 12000
BURST_LOOKS_MS = (2000, 6000)
BURST_DODGE_MS = 3000
TWENTY_FIVE = (1, 3)
HEROIC = (2, 3)
HEROIC_ONLY = {"rf.vilegas"}
STACK_SLOT = 20
INNER_SLOTS = 6
HEALERS_OUT_MIN = 3
QUADRANTS = {"1": "NE", "2": "NW", "3": "SW", "4": "SE"}
SHIELDS = {642: "Divine Shield", 45438: "Ice Block", 19263: "Deterrence", 1022: "Hand of Protection",
           5599: "Hand of Protection", 10278: "Hand of Protection"}
SHIELD_NEAR = 10.0
GRAB_LOOKBACK_MS = 8000
GRAB_SPELLS_SHOWN = 6
OFF_TANK_FROM_MS = 10000
OFF_TANK_MIN_MS = 1000
TANK_HOLDERS_SHOWN = 4
KITER_HIT_MS = 10000
KITER_TRAIL_MS = 12000
KITER_STEPS_SHOWN = 5
OVERFLOW_SLOT = 21
INFECTION = {69674, 71224, 73022, 73023}
CURES = {526, 528, 552, 1152, 4987, 51886}
MERGE_LOOKBACK_MS = 2500
CURE_LOOKBACK_MS = 1500
CURE_SLACK_MS = 200
LOW_CURE_PCT = 35.0
DODGE_MOVER = "icc rotface dodge"
STAND_MOVER = "icc rotface stand"
WALK_NAMES = {"icc rotface carrier": "carrying", "icc rotface kite": "kiting", "icc rotface cure walk": "to cure",
              "icc rotface freer walk": "to free the kiter"}
PLACE_REASONS = {"start": "first place", "slot": "new place", "back": "back after a duty"}
PLACE_SETTLED = ("dodge", "here")
PLACED_ROLES = ("ranged", "heal")
WALK_STEP_YD = 0.35
WALK_JUMP_YD = 40.0
WALK_SAMPLE_MS = 1500
WALK_ORDER_MS = 9000
KITER_HEAL_YD = 40.0
LONG_DODGE_YD = 15
NEAR_HIM_YD = 12.0
LITTLE_OOZE = 36897
LUSTS = {2825: "Bloodlust", 32182: "Heroism"}
LUST_PASS_S = (4.0, 8.0)
HEALERS_OUT_PASS = 0.6
FIRST_AWAY_YD = 10.0
FIRST_CURE_PASS = 0.8
FIRST_JOIN_MS = 1500
KITER_SWINGS_PASS = 2.0
SACRIFICE = 64205
SACRIFICE_LATE_MS = 2000
SACRIFICE_LEAD_MS = 2500
SACRIFICE_COOLDOWN_MS = 120000
SACRIFICE_TURN_MS = 21000
SACRIFICE_PASS = 0.8
CLASS_PALADIN, CLASS_SHAMAN, CLASS_DEATH_KNIGHT, CLASS_DRUID = 2, 7, 6, 11
INFECTED_DEFENSIVES = {22812, 22842, 61336, 48707, 48792, 55233, 30823}
INFECTED_DEFENSIVE_MS = 3000
DEFENSIVE_COOLDOWN_MS = 60000
INFECTED_DEFENSIVE_PASS = 0.7
MERGE_REACH_YD = 8.0
MERGE_TOUCH_YD = 6.0
MERGE_SAMPLE_MS = 2000
MERGE_DEATH_MS = 300
KILL_CUT_MS = 500
MERGE_PASS = 0.8
NITRO = 54861
NITRO_KINDS = ("carrier", "kiter", "other")
FREEABLE_SLOWS = {69789, 71215, 71587, 71588}
HAND_OF_FREEDOM = 1044
FREEDOM_REACH_YD = 30.0
FREEDOM_LATE_MS = 3000
FREEDOM_SLOW_MIN_MS = 1000
FREEDOM_COOLDOWN_MS = 25000
CARRIER_FREEDOM_PASS = 0.7
MERGE_CONFUSED_MS = 2500
NEAR_ROOT_SPEED = 3.5
KITER_SPEED_WINDOW_MS = 2000
KITER_SLOW_GAP_MS = 1500
KITER_FREEDOM_LATE_MS = 6000
KITER_FREEDOM_PASS = 0.7
KITER_RUN_DUTIES = ("kite", "wade")


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == ENCOUNTER


def refuse(trace: Trace, title: str) -> bool:
    print(title)
    if mine(trace):
        return False
    print(f"  not a {TITLE} pull")
    return True


def heroic(trace: Trace) -> bool:
    return trace.header.get("diff") in HEROIC


def missing_probes(trace: Trace) -> list[str]:
    gone = [key for key, _, _ in silent_keys(emitted_keys(trace), ENCOUNTER)]
    return [key for key in gone if heroic(trace) or key not in HEROIC_ONLY]


def show_banner(trace: Trace) -> None:
    icc.show_banner(trace)
    if not icc.is_icc(trace):
        return
    if not mine(trace):
        print(f"  not a {TITLE} pull, every section below reads empty")
        return
    gone = missing_probes(trace)
    print(f"probes absent from this trace: {', '.join(gone)}" if gone else "all rf.* probes present")


def big_oozes(trace: Trace) -> set[int]:
    return set().union(*(guids_of_entry(trace, entry) for entry in BIG_OOZE))


def ooze_share(trace: Trace) -> dict[str, float]:
    """Percent of the Big Oozes' sampled time on each role."""
    held, _ = threat_share(trace, big_oozes(trace), lambda when: True)
    total = sum(held.values())
    return {role: span * 100.0 / total for role, span in held.most_common()} if total else {}


def spans_by_bot(trace: Trace, key: str) -> dict[int, list[tuple[str, int, int]]]:
    end = icc.pull_end(trace)
    return {guid: [(resolve_guids(trace, value), start, stop) for value, start, stop in spans]
            for guid, spans in holder_spans(trace, key, end).items()}


def duty_rows(trace: Trace) -> dict[int, list[tuple[str, int, int]]]:
    return spans_by_bot(trace, "rf.bigooze")


def raid_spans(trace: Trace, key: str) -> list[tuple[str, int, int]]:
    return [(resolve_guids(trace, value), start, stop)
            for value, start, stop in latch_spans(trace, key, icc.pull_end(trace))]


def kiter_spans(trace: Trace) -> list[tuple[str, int, int]]:
    return raid_spans(trace, "rf.kiter")


def freedom_spans(trace: Trace) -> list[tuple[str, int, int]]:
    """Each bot handed the kiter's freedom, `0` releases dropped."""
    return [span for span in raid_spans(trace, "rf.freedom") if span[0] not in ("", "0")]


def print_spans(trace: Trace, rows: dict[int, list[tuple[str, int, int]]], skip: str | None = None) -> None:
    for guid, spans in sorted(rows.items(), key=lambda item: trace.name(item[0])):
        shown = [span for span in spans if span[0] != skip]
        if not shown:
            continue
        print(f"    {trace.name(guid)}")
        for value, start, stop in shown:
            print(f"      {clock(start):>9}  {clock(stop - start):>9}  {value}")


def show_oozes(trace: Trace) -> None:
    if refuse(trace, "OOZES"):
        return
    share = ooze_share(trace)
    if share:
        print("  Big Oozes' time on target: " + ", ".join(f"{role} {pct:.1f}%" for role, pct in share.items()))
    else:
        print("  no Big Ooze sampled with a target")
    kiters = kiter_spans(trace)
    if kiters:
        print("  kiter: " + ", ".join(f"{'none' if value in ('', '0') else value}@{clock(start)}"
                                      for value, start, _ in kiters))
    freed = freedom_spans(trace)
    print("  freedom: " + (", ".join(f"{value}@{clock(start)} for {clock(stop - start)}"
                                     for value, start, stop in freed) if freed else "never handed out"))
    rows = duty_rows(trace)
    if not rows:
        print("  rf.bigooze never written")
        return
    print("\n  rf.bigooze, each change")
    print_spans(trace, rows)


def kiter_lookup(trace: Trace):
    spans = [(int(value) if value.isdigit() else 0, start, stop)
             for value, start, stop in latch_spans(trace, "rf.kiter", icc.pull_end(trace))]
    return lambda when: next((guid for guid, start, stop in spans if start <= when < stop), 0)


def his_tank(trace: Trace) -> int:
    rotface = next(iter(guids_of_entry(trace, ROTFACE)), None)
    held = collections.Counter(row[7] for snap in frames(trace) for row in snap.get("u", [])
                               if row[0] == rotface and len(row) > 7 and trace.role(row[7]) == "tank")
    return held.most_common(1)[0][0] if held else 0


def grab_label(trace: Trace, guid: int, kiter: int, tank: int) -> str:
    if not guid:
        return "nobody"
    if guid == kiter:
        return "kiter"
    if guid == tank:
        return "his tank"
    return "pet" if guid in trace.owners else trace.role(guid)


def grab_rows(trace: Trace) -> dict:
    oozes = big_oozes(trace)
    kiter_at_time = kiter_lookup(trace)
    tank = his_tank(trace)
    born = {row["ooze"]: row["t"] for row in birth_rows(trace)}
    casts = [rec for rec in trace.of("cast") if rec.get("tgt") in oozes and
             (rec.get("s") in trace.roles or trace.owners.get(rec.get("s")) in trace.roles)]
    share: collections.Counter = collections.Counter()
    switches = []
    last: dict[int, int] = {}
    snaps = frames(trace)
    for index, snap in enumerate(snaps):
        when = snap["t"]
        step = snaps[index + 1]["t"] - when if index + 1 < len(snaps) else 0
        kiter = kiter_at_time(when)
        for row in snap.get("u", []):
            if row[0] not in oozes or len(row) < 8 or row[5] <= 0:
                continue
            target = row[7]
            label = grab_label(trace, target, kiter, tank)
            share[label] += step
            if (kiter and last.get(row[0]) == kiter and target and target != kiter
                    and when - born.get(row[0], 0) > SWING_WINDOW_MS):
                sources = {target} | {pet for pet, owner in trace.owners.items() if owner == target}
                spells = list(dict.fromkeys(
                    spell_name(trace, rec["sp"]) for rec in casts if rec["tgt"] == row[0] and rec["s"] in sources
                    and when - GRAB_LOOKBACK_MS <= rec["t"] <= when))
                switches.append({"t": when, "target": target, "label": label, "spells": spells})
            if target:
                last[row[0]] = target
    by_caster: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    for rec in casts:
        label = grab_label(trace, rec["s"], kiter_at_time(rec["t"]), tank)
        if label != "kiter":
            by_caster[label][spell_name(trace, rec["sp"])] += 1
    return {"share": share, "switches": switches, "casts": by_caster}


def spell_name(trace: Trace, spell: int) -> str:
    return trace.spells.get(spell, f"spell {spell}")


def show_grabs(trace: Trace) -> None:
    if refuse(trace, "GRABS"):
        return
    rows = grab_rows(trace)
    total = sum(rows["share"].values())
    if not total:
        print("  no Big Ooze sampled")
        return
    print("  Big Oozes' time: " + ", ".join(f"{label} {span * 100.0 / total:.1f}%"
                                            for label, span in rows["share"].most_common()))
    switches = rows["switches"]
    counts = collections.Counter(row["label"] for row in switches)
    print(f"  {len(switches)} taken off the kiter past the opening swing"
          + (": " + ", ".join(f"{label} {n}" for label, n in counts.most_common()) if switches else ""))
    for row in switches:
        who = f"{trace.name(row['target'])} ({row['label']})"
        cast = ", ".join(row["spells"]) or "-"
        print(f"    {clock(row['t']):>9}  {who:<28}  {cast}")
    if not rows["casts"]:
        print("  no cast on a Big Ooze but the kiter's")
        return
    print("  casts on Big Oozes but the kiter's:")
    for label, spells in sorted(rows["casts"].items(), key=lambda item: -sum(item[1].values())):
        shown = ", ".join(f"{spell} {n}" for spell, n in spells.most_common(GRAB_SPELLS_SHOWN))
        print(f"    {label:<9} {shown}")


def assignment_rows(trace: Trace, key: str) -> list[tuple[int, int, int]]:
    rows = []
    for rec in notes(trace, key):
        txt = str(rec.get("txt", ""))
        if txt.isdigit() and int(txt) != 0:
            rows.append((rec["t"], rec["g"], int(txt)))
    return rows


def dispel_rows(trace: Trace) -> list[tuple[int, int, int]]:
    """`(when, carrier, dispeller)` for each cure duty handed out."""
    return assignment_rows(trace, "rf.dispel")


def shield_rows(trace: Trace) -> list[tuple[int, int, int]]:
    return assignment_rows(trace, "rf.shield")


def carrier_freer_rows(trace: Trace) -> list[tuple[int, int, int]]:
    return assignment_rows(trace, "rf.carrierfreedom")


def show_carriers(trace: Trace) -> None:
    if refuse(trace, "CARRIERS"):
        return
    rows = spans_by_bot(trace, "rf.carrier")
    walks = {guid: [span for span in spans if span[0] != "none"] for guid, spans in rows.items()}
    if not any(walks.values()):
        print("  rf.carrier never left none")
    else:
        counts = collections.Counter(span[0] for spans in walks.values() for span in spans)
        print("  merge walks: " + ", ".join(f"{rule} {n}" for rule, n in sorted(counts.items())))
        print_spans(trace, rows, skip="none")
    duties = dispel_rows(trace)
    if not duties:
        print("\n  rf.dispel never handed out")
    else:
        print(f"\n  {len(duties)} cure duty(ies)")
        for when, carrier, dispeller in duties:
            print(f"    {clock(when):>9}  {trace.name(carrier):<14}  by {trace.name(dispeller)}")
    shields = shield_rows(trace)
    if not shields:
        print("\n  rf.shield never handed out")
    else:
        print(f"\n  {len(shields)} shield duty(ies), player by protector")
        for when, member, protector in shields:
            print(f"    {clock(when):>9}  {trace.name(member):<14}  by {trace.name(protector)}")
    freers = carrier_freer_rows(trace)
    if not freers:
        print("\n  rf.carrierfreedom never handed out")
    else:
        print(f"\n  {len(freers)} carrier freedom duty(ies), carrier by freer")
        for when, carrier, freer in freers:
            print(f"    {clock(when):>9}  {trace.name(carrier):<14}  by {trace.name(freer)}")
    walks = {guid: [span for span in spans if span[0] != "none"]
             for guid, spans in spans_by_bot(trace, "rf.curewalk").items()}
    if not any(walks.values()):
        print("\n  rf.curewalk never left none")
        return
    print("\n  cure walks, curer to carrier")
    print_spans(trace, walks)


def dodge_counts(trace: Trace) -> collections.Counter:
    """Dodge outcomes by `<hazard> <branch>`, yards dropped; `hold` rows are a walk already in flight."""
    counts: collections.Counter = collections.Counter()
    for rec in notes(trace, "rf.dodge"):
        words = str(rec.get("txt", "")).split()
        if words and words[0] != "hold":
            counts[" ".join(words[:2])] += 1
    return counts


def long_carrier_dodges(trace: Trace) -> list[tuple[int, int, float | None]]:
    """Each dodge of 15+ yd by a bot carrying an ooze: when, who, the yards from him to where it ended."""
    rotface = next(iter(guids_of_entry(trace, ROTFACE)), None)
    carrying: dict[int, bool] = {}
    ends: dict[int, tuple[float, float]] = {}
    rows = []
    for rec in trace.records:
        guid = rec.get("g")
        if rec.get("e") == "move" and rec.get("by") == DODGE_MOVER and rec.get("ok"):
            ends[guid] = (rec["x"], rec["y"])
        elif rec.get("e") == "note" and rec.get("k") == "rf.carrier":
            carrying[guid] = rec.get("txt") != "none"
        elif rec.get("e") == "note" and rec.get("k") == "rf.dodge" and carrying.get(guid):
            words = str(rec.get("txt", "")).split()
            if len(words) == 3 and words[2].isdigit() and int(words[2]) >= LONG_DODGE_YD:
                him = at(trace, rotface, rec["t"], NEAREST, SWING_WINDOW_MS) if rotface else None
                end = ends.get(guid)
                rows.append((rec["t"], guid, math.dist(end, him[:2]) if end and him else None))
    return rows


def show_dodges(trace: Trace) -> None:
    if refuse(trace, "DODGES"):
        return
    counts = dodge_counts(trace)
    if not counts:
        print("  rf.dodge never written")
        return
    for outcome, n in sorted(counts.items(), key=lambda item: (-item[1], item[0])):
        print(f"    {n:>4}  {outcome}")
    per_bot = collections.Counter(rec["g"] for rec in notes(trace, "rf.dodge")
                                  if str(rec.get("txt", "")).split()[:1] not in (["hold"], []))
    print("\n  by bot: " + ", ".join(f"{trace.name(guid)} {n}" for guid, n in per_bot.most_common()))
    long = long_carrier_dodges(trace)
    by_role = collections.Counter(trace.role(guid) for _, guid, _ in long)
    near = collections.Counter(trace.role(guid) for _, guid, yards in long
                               if yards is not None and yards <= NEAR_HIM_YD)
    print(f"  carrier dodges of {LONG_DODGE_YD}+ yd: " + (", ".join(
        f"{role} {n} ({near[role]} within {NEAR_HIM_YD:.0f} yd of him)" for role, n in by_role.most_common())
        or "none"))


def slot_name(value: str) -> str:
    if not value.isdigit():
        return value
    slot = int(value)
    if slot == 0:
        return "released"
    if slot == STACK_SLOT:
        return "stack"
    if slot == OVERFLOW_SLOT:
        return "overflow"
    return f"inner {slot}" if slot <= INNER_SLOTS else f"outer {slot}"


def healers_out(trace: Trace) -> bool:
    return sum(1 for role in trace.roles.values() if role == "heal") >= HEALERS_OUT_MIN


def place_rows(trace: Trace) -> dict[int, list[tuple[int, str, str]]]:
    """Each place a bot was given: when, why (`slot` on builds that wrote rf.slot) and where."""
    rows: dict[int, list[tuple[int, str, str]]] = {}
    for guid, spans in holder_spans(trace, "rf.slot", icc.pull_end(trace)).items():
        rows[guid] = [(start, "slot", slot_name(value)) for value, start, _ in spans if value != "0"]
    for guid, spans in holder_spans(trace, "rf.place", icc.pull_end(trace)).items():
        rows[guid] = [(start, *value.split(" ", 1)) for value, start, _ in spans if value != "none"]
    return rows


def place_changes(rows: dict[int, list[tuple[int, str, str]]]) -> collections.Counter:
    """How often each reason moved a bot off a place it had, its first place left out."""
    return collections.Counter(why for places in rows.values() for index, (_, why, at) in enumerate(places)
                               if index and at != places[index - 1][2])


def show_spread(trace: Trace) -> None:
    if refuse(trace, "SPREAD"):
        return
    end = icc.pull_end(trace)
    for label, key in (("flood", "rf.flood"), ("ooze spot", "rf.oozespot")):
        marks = [f"{QUADRANTS.get(value, 'none')}@{clock(start)}" for value, start, _ in latch_spans(trace, key, end)]
        print(f"  {label}: " + (", ".join(marks) if marks else "never written"))
    rows = place_rows(trace)
    if not rows:
        print("  rf.place never written")
        return
    print("\n  the places each bot was given: why, bearing, yards from his spawn")
    for guid, places in sorted(rows.items(), key=lambda item: trace.name(item[0])):
        held = ", ".join(f"{why} {at}@{clock(start)}" for start, why, at in places)
        print(f"    {trace.name(guid):<14}  {held}")


def step_purpose(when: int, moves: list, places: list, dodges: list) -> str:
    """What the walk under way at a time was for, from its mover's last order."""
    index = bisect.bisect_right(moves, (when, "~")) - 1
    if index < 0 or when - moves[index][0] > WALK_ORDER_MS:
        return "no order"
    start, mover = moves[index]
    if mover == DODGE_MOVER:
        latest = bisect.bisect_right(dodges, (when, "~"))
        return f"dodge {dodges[latest - 1][1]}" if latest else "dodge"
    if mover != STAND_MOVER:
        return WALK_NAMES.get(mover, mover)
    given = bisect.bisect_right(places, (start, "~"))
    if not given:
        return "to its stand"
    since = bisect.bisect_left(moves, (places[given - 1][0], ""))
    if any(by == DODGE_MOVER for _, by in moves[since:index]):
        return "back after a dodge"
    why = "start" if given == 1 else places[given - 1][1]
    return PLACE_REASONS.get(why, f"new place: {why}")


def walk_rows(trace: Trace) -> dict:
    """`alive` and `walk` milliseconds by role, the second by (role, purpose); `flood` walks out of a flood
    and those ending in the quarter that floods next; `far` and `kited` milliseconds of a live kiter with
    a Big Ooze on it, the first with every healer over 40 yd from it."""
    end = icc.pull_end(trace)
    moves: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok") and rec.get("g") in trace.roles:
            moves[rec["g"]].append((rec["t"], rec.get("by", "?")))
    dodges: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in notes(trace, "rf.dodge"):
        words = str(rec.get("txt", "")).split()
        if len(words) == 3 and words[2].isdigit():
            dodges[rec["g"]].append((rec["t"], words[0]))
    places = place_rows(trace)
    alive: collections.Counter = collections.Counter()
    walk: collections.Counter = collections.Counter()
    far = kited = 0
    oozes = big_oozes(trace)
    kiters = [(start, int(value)) for value, start, _ in latch_spans(trace, "rf.kiter", end) if value.isdigit()]
    snaps = [snap for snap in frames(trace) if 0 <= snap["t"] <= end]
    for before, after in zip(snaps, snaps[1:]):
        span = min(WALK_SAMPLE_MS, after["t"] - before["t"])
        old = {row[0]: row for row in before.get("u", []) if len(row) > 7}
        now = {row[0]: row for row in after.get("u", []) if len(row) > 7}
        for guid, role in trace.roles.items():
            if guid not in old or guid not in now or min(old[guid][5], now[guid][5]) <= 0:
                continue
            alive[role] += span
            if WALK_STEP_YD < math.dist(old[guid][1:3], now[guid][1:3]) < WALK_JUMP_YD:
                walk[role, step_purpose(after["t"], moves[guid], places.get(guid, []), dodges[guid])] += span
        turn = bisect.bisect_right(kiters, (after["t"], 1 << 62))
        kiter = kiters[turn - 1][1] if turn else 0
        if kiter in now and now[kiter][5] > 0 and any(
                guid in now and now[guid][5] > 0 and now[guid][7] == kiter for guid in oozes):
            kited += span
            healers = [now[guid] for guid, role in trace.roles.items()
                       if role == "heal" and guid in now and now[guid][5] > 0]
            far += span * all(math.dist(row[1:3], now[kiter][1:3]) > KITER_HEAL_YD for row in healers)
    return {"alive": alive, "walk": walk, "changes": place_changes(places), "flood": flood_exits(trace, end),
            "far": far, "kited": kited}


def flood_exits(trace: Trace, end: int) -> tuple[int, int]:
    """Healers' and ranged's dodges out of a flood, and those ending in the quarter that floods next."""
    rotface = next(iter(guids_of_entry(trace, ROTFACE)), None)
    home = at(trace, rotface, 0, NEAREST) if rotface else None
    floods = [(start, stop, int(value)) for value, start, stop in latch_spans(trace, "rf.flood", end)
              if value.isdigit() and value != "0"]
    ends: dict[int, tuple[float, float]] = {}
    walks = ahead = 0
    for rec in trace.records:
        if rec.get("e") == "move" and rec.get("by") == DODGE_MOVER and rec.get("ok"):
            ends[rec["g"]] = (rec["x"], rec["y"])
        elif rec.get("e") == "note" and rec.get("k") == "rf.dodge" and str(rec.get("txt", "")).startswith("flood "):
            flood = next((quarter for start, stop, quarter in floods if start <= rec["t"] < stop), 0)
            spot = ends.get(rec["g"])
            if not str(rec["txt"]).split()[-1].isdigit() or not (flood and spot and home) or \
                    trace.role(rec["g"]) not in PLACED_ROLES:
                continue
            bearing = math.degrees(math.atan2(spot[1] - home[1], spot[0] - home[0])) % 360
            walks += 1
            ahead += int(bearing // 90) == flood % 4
    return walks, ahead


def show_walks(trace: Trace) -> None:
    if refuse(trace, "WALKS"):
        return
    rows = walk_rows(trace)
    for role in ("ranged", "heal", "melee", "tank"):
        if not rows["alive"][role]:
            continue
        shares = {why: span * 100 / rows["alive"][role] for (who, why), span in rows["walk"].items() if who == role}
        parts = ", ".join(f"{why} {share:.1f}" for why, share in sorted(shares.items(), key=lambda item: -item[1])
                          if share >= 0.05)
        print(f"  {role:<6} walking {sum(shares.values()):.1f}% of its living time: {parts or 'never'}")
    changes = rows["changes"]
    settled = sum(changes[why] for why in PLACE_SETTLED)
    reasons = ", ".join(f"{why} {n}" for why, n in changes.most_common() if why not in PLACE_SETTLED)
    print(f"  place changes: {sum(changes.values()) - settled}" + (f" ({reasons})" if reasons else "")
          + f"; stayed where a dodge or a wait ended: {settled}")
    print("  walks out of a flood: {}, {} ending where it floods next".format(*rows["flood"]))
    if rows["kited"]:
        print(f"  kiter with a Big Ooze on it and no healer within {KITER_HEAL_YD:.0f} yd: "
              f"{rows['far'] * 100 / rows['kited']:.1f}% of {rows['kited'] / 1000:.0f} s")


def kiter_at(trace: Trace, when: int) -> int:
    for value, start, stop in latch_spans(trace, "rf.kiter", icc.pull_end(trace)):
        if start <= when < stop:
            return int(value) if value.isdigit() else 0
    return 0


def snapshot_at(trace: Trace, when: int) -> dict[int, list]:
    snaps = frames(trace)
    index = bisect.bisect_right([snap["t"] for snap in snaps], when)
    return {row[0]: row for row in snaps[index - 1].get("u", []) if len(row) > 5} if index else {}


def snapshot_near(trace: Trace, when: int) -> dict[int, list]:
    snaps = frames(trace)
    index = bisect.bisect_right([snap["t"] for snap in snaps], when)
    options = [i for i in (index - 1, index) if 0 <= i < len(snaps)]
    if not options:
        return {}
    pick = min(options, key=lambda i: abs(snaps[i]["t"] - when))
    return {row[0]: row for row in snaps[pick].get("u", []) if len(row) > 5}


def killing_spell(death: dict) -> int:
    rewind = sorted((row for row in death.get("rewind") or [] if len(row) >= 4), key=lambda row: row[0])
    return rewind[-1][2] if rewind else 0


def aura_spans(trace: Trace, spell: int) -> dict[int, list[tuple[int, int]]]:
    spans: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    opened: dict[int, int] = {}
    for rec in trace.of("aura"):
        if rec.get("sp") != spell:
            continue
        if rec.get("r"):
            if rec["d"] in opened:
                spans[rec["d"]].append((opened.pop(rec["d"]), rec["t"]))
        else:
            opened.setdefault(rec["d"], rec["t"])
    end = icc.pull_end(trace)
    for guid, start in opened.items():
        spans[guid].append((start, end))
    return spans


def merge_cause(trace: Trace, when: int, lapses: list[dict], cures: list[dict]) -> str:
    ended = [rec for rec in lapses if when - MERGE_LOOKBACK_MS <= rec["t"] <= when]
    if not ended:
        return "littles"
    last = ended[-1]
    cure = next((rec for rec in cures if rec["tgt"] == last["d"]
                 and last["t"] - CURE_LOOKBACK_MS <= rec["t"] <= last["t"] + CURE_SLACK_MS), None)
    if not cure:
        return "lapse"
    carrier = snapshot_at(trace, cure["t"]).get(last["d"])
    return "low cure" if carrier and carrier[5] < LOW_CURE_PCT else "cure"


def live_beside(trace: Trace, born: dict[int, int], bursts: dict[int, int], ooze: int, when: int) -> float | None:
    units = snapshot_at(trace, when - 1)
    here = at(trace, ooze, when, NEAREST, SWING_WINDOW_MS)
    near = [math.dist(units[other][1:3], here[:2]) for other, start in born.items()
            if other != ooze and start < when and bursts.get(other, when + 1) > when
            and other in units and units[other][5] > 0] if here else []
    return min(near) if near else None


def birth_rows(trace: Trace) -> list[dict]:
    oozes = big_oozes(trace)
    born: dict[int, int] = {}
    for rec in trace.of("cast"):
        if rec.get("sp") == BIRTH_SPELL and rec.get("s") in oozes:
            born.setdefault(rec["s"], rec["t"])
    swings = [rec for rec in trace.of("dmg") if rec.get("sp") == 0 and rec.get("s") in born]
    deaths = combat_deaths(trace)
    shields = {spell: aura_spans(trace, spell) for spell in SHIELDS}
    bursts: dict[int, int] = {}
    for start, _, burster in burst_casts(trace):
        bursts.setdefault(burster, start)
    lapses = [rec for rec in trace.of("aura") if rec.get("sp") in INFECTION and rec.get("r")]
    cures = [rec for rec in trace.of("cast") if rec.get("sp") in CURES and rec.get("tgt")]
    rows = []
    for ooze, when in sorted(born.items(), key=lambda item: item[1]):
        swing = next((rec for rec in swings
                      if rec["s"] == ooze and when <= rec["t"] <= when + SWING_WINDOW_MS), None)
        victim = swing["d"] if swing else 0
        died = bool(swing) and any(death["g"] == victim and death.get("killer") == ooze and
                                   swing["t"] <= death["t"] <= swing["t"] + SWING_DEATH_MS for death in deaths)
        kiter = kiter_at(trace, when)
        here = at(trace, ooze, when, NEAREST, SWING_WINDOW_MS)
        there = at(trace, kiter, when, NEAREST, SWING_WINDOW_MS) if kiter else None
        yards = math.dist(here[:2], there[:2]) if here and there else None
        units = snapshot_at(trace, when)
        shielded = sorted(
            (guid, spell) for spell, spans in shields.items() for guid, held in spans.items()
            if any(start <= when <= stop for start, stop in held) and here and guid in units
            and math.dist(units[guid][1:3], here[:2]) <= SHIELD_NEAR)
        rows.append({"t": when, "ooze": ooze, "victim": victim, "amount": swing.get("a", 0) if swing else 0,
                     "died": died, "kiter": kiter, "yards": yards, "shielded": shielded,
                     "made": merge_cause(trace, when, lapses, cures),
                     "beside": live_beside(trace, born, bursts, ooze, when)})
    return rows


def show_births(trace: Trace) -> None:
    if refuse(trace, "BIRTHS"):
        return
    rows = birth_rows(trace)
    if not rows:
        print("  no Big Ooze born")
        return
    swung = [row for row in rows if row["victim"]]
    on_kiter = sum(1 for row in swung if row["victim"] == row["kiter"])
    killed = sum(1 for row in swung if row["died"])
    shielded = sum(1 for row in rows if row["shielded"])
    beside = [row for row in rows if row["beside"] is not None]
    print(f"  {len(rows)} born: opening swing on the kiter {on_kiter}, on others {len(swung) - on_kiter}, "
          f"{killed} killed; {shielded} with a shield up within {SHIELD_NEAR:.0f} yd; {len(beside)} beside a live "
          f"Big Ooze, {sum(1 for row in beside if row['died'])} of them killed")
    for row in rows:
        if not row["victim"]:
            hit = "no swing"
        else:
            role = "kiter" if row["victim"] == row["kiter"] else trace.role(row["victim"])
            hit = f"{trace.name(row['victim'])} ({role}) {row['amount'] / 1000:.1f}k{' died' if row['died'] else ''}"
        kiter = "none" if not row["kiter"] else (
            f"{trace.name(row['kiter'])} " + ("?" if row["yards"] is None else f"{row['yards']:.0f} yd"))
        made = row["made"] + ("" if row["beside"] is None else f", beside {row['beside']:.0f} yd")
        shields = ", ".join(f"{trace.name(guid)} {SHIELDS[spell]}" for guid, spell in row["shielded"])
        print(f"    {clock(row['t']):>9}  {hit:<30}  {made:<22}  kiter {kiter}"
              + (f"  shielded {shields}" if shields else ""))


def gas_rows(trace: Trace) -> list[dict]:
    rotface = next(iter(guids_of_entry(trace, ROTFACE)), None)
    landed = [rec for rec in trace.of("aura") if rec.get("sp") in GAS_LANDS and not rec.get("r")]
    rows = []
    for rec in notes(trace, "rf.vilegas"):
        when = rec["t"]
        units = snapshot_at(trace, when)
        boss = units.get(rotface)
        out = None if boss is None else sum(
            1 for guid, row in units.items()
            if is_player(guid) and row[5] > 0 and math.dist(row[1:4], boss[1:4]) > PICK_RANGE)
        hit = {aura["d"] for aura in landed if when < aura["t"] <= when + GAS_FLIGHT_MS}
        rows.append({"t": when, "victim": rec["g"], "out": out, "hit": len(hit)})
    return rows


def gas_death_times(trace: Trace) -> tuple[list[int], list[int]]:
    confused = aura_spans(trace, GAS_CONFUSE)
    tanks = [guid for guid, role in trace.roles.items() if role == "tank"]
    gassed: list[int] = []
    swung: list[int] = []
    for death in combat_deaths(trace):
        spell = killing_spell(death)
        if spell in GAS_LANDS or spell in GAS_PULSES:
            gassed.append(death["t"])
        elif (spell == 0 and trace.entries.get(death.get("killer")) == ROTFACE and trace.role(death["g"]) != "tank"
              and any(start <= death["t"] <= stop for tank in tanks for start, stop in confused.get(tank, []))):
            swung.append(death["t"])
    return gassed, swung


def gas_deaths(trace: Trace) -> tuple[int, int]:
    gassed, swung = gas_death_times(trace)
    return len(gassed), len(swung)


def burst_casts(trace: Trace) -> list[tuple[int, int, int]]:
    oozes = big_oozes(trace)
    return [(rec["t"], rec["t"] + (rec.get("ct") or BURST_CAST_MS), rec["s"]) for rec in trace.of("cast")
            if rec.get("sp") == BURST_CAST and rec.get("s") in oozes]


def under_marks(bursts: list[tuple[int, int, int]], when: int) -> bool:
    return any(start <= when < end + MARK_FLIGHT_MS for start, end, _ in bursts)


def show_vilegas(trace: Trace) -> None:
    if refuse(trace, "VILE GAS"):
        return
    if not heroic(trace):
        print("  normal mode: Putricide casts no Vile Gas on Rotface")
        return
    rows = gas_rows(trace)
    if not rows:
        print("  rf.vilegas never written")
        return
    needed = PICKS_NEEDED[trace.header.get("diff") in TWENTY_FIVE]
    for row in rows:
        row["short"] = row["out"] is not None and row["out"] < needed
    spread = sum(1 for row in rows if row["hit"] > 1)
    gassed, swung = gas_death_times(trace)
    bursts = burst_casts(trace)
    marked = sum(1 for row in rows if under_marks(bursts, row["t"]))
    print(f"  {len(rows)} cast(s), {sum(row['short'] for row in rows)} with fewer than {needed} beyond {PICK_RANGE} "
          f"yd of him, {spread} hitting more than one, {marked} while explosion marks flew; {len(gassed)} gas "
          f"death(s), {len(swung)} killed by his melee while a tank was confused")
    for index, row in enumerate(rows):
        human = " (human)" if row["victim"] in trace.humans else ""
        victim = f"{trace.name(row['victim'])}{human} {trace.role(row['victim'])}"
        out = "?" if row["out"] is None else row["out"]
        until = rows[index + 1]["t"] if index + 1 < len(rows) else 1 << 62
        died = sum(1 for when in gassed + swung if row["t"] < when <= until)
        tags = ("  short" if row["short"] else "") + ("  marks" if under_marks(bursts, row["t"]) else "") + (
            f"  died {died}" if died else "")
        print(f"    {clock(row['t']):>9}  {victim:<24}  out {out:>2}  hit {row['hit']}{tags}")
    counts = collections.Counter(row["victim"] for row in rows)
    print("  by victim: " + ", ".join(f"{trace.name(guid)} {n}" for guid, n in counts.most_common()))


def burst_rows(trace: Trace) -> list[dict]:
    rotface = next(iter(guids_of_entry(trace, ROTFACE)), None)
    melee = {guid for guid, role in trace.roles.items() if role == "melee"}
    dodges = [rec for rec in notes(trace, "rf.dodge") if rec["g"] in melee]
    rows = []
    for start, end, ooze in burst_casts(trace):
        units = snapshot_at(trace, end)
        boss = units.get(rotface)
        here = units.get(ooze)
        yards = math.dist(here[1:3], boss[1:3]) if here and boss else None
        out = []
        for look in BURST_LOOKS_MS:
            later = snapshot_at(trace, end + look)
            him = later.get(rotface)
            alive = [row for guid, row in later.items() if guid in melee and row[5] > 0]
            far = None if him is None else sum(1 for row in alive if math.dist(row[1:4], him[1:4]) > PICK_RANGE)
            out.append((far, len(alive)))
        branches = collections.Counter(
            " ".join(str(rec.get("txt", "")).split()[:2]) for rec in dodges
            if end <= rec["t"] <= end + BURST_DODGE_MS and str(rec.get("txt", "")).startswith("mark "))
        rows.append({"t": start, "yards": yards, "out": out, "dodges": branches})
    return rows


def show_bursts(trace: Trace) -> None:
    if refuse(trace, "BURSTS"):
        return
    rows = burst_rows(trace)
    if not rows:
        print("  no Unstable Ooze Explosion cast")
        return
    looks = " / ".join(f"{look // 1000} s" for look in BURST_LOOKS_MS)
    totals = [(sum(row["out"][i][0] or 0 for row in rows), sum(row["out"][i][1] for row in rows))
              for i in range(len(BURST_LOOKS_MS))]
    print(f"  {len(rows)} explosion(s); melee beyond {PICK_RANGE} yd of him {looks} after the marks: "
          + ", ".join(f"{far}/{alive}" for far, alive in totals))
    for row in rows:
        yards = "?" if row["yards"] is None else f"{row['yards']:.0f}"
        out = ", ".join(f"{'?' if far is None else far}/{alive}" for far, alive in row["out"])
        dodged = ", ".join(f"{branch} {n}" for branch, n in row["dodges"].most_common()) or "none"
        print(f"    {clock(row['t']):>9}  ooze {yards:>2} yd from him  melee out {out}  dodges: {dodged}")


def tank_rows(trace: Trace) -> dict:
    rotface = next(iter(guids_of_entry(trace, ROTFACE)), None)
    tanks = {guid for guid, role in trace.roles.items() if role == "tank"}
    kiter_at = kiter_lookup(trace)
    snaps = [snap for snap in frames(trace) if snap["t"] >= 0]
    held: collections.Counter = collections.Counter()
    opener = 0
    kited = 0
    spans: list[tuple[int, int, int]] = []
    current, since = 0, 0
    for index, snap in enumerate(snaps):
        units = {row[0]: row for row in snap.get("u", []) if len(row) > 7}
        boss = units.get(rotface)
        if boss is None or boss[5] <= 0:
            continue
        when = snap["t"]
        step = snaps[index + 1]["t"] - when if index + 1 < len(snaps) else 0
        target = boss[7]
        held[target] += step
        opener = opener or (target if target in tanks else 0)
        if opener and kiter_at(when) == opener and any(units[guid][5] > 0 for guid in tanks - {opener} if guid in units):
            kited += step
        if target != current:
            if current and current not in tanks and since >= OFF_TANK_FROM_MS and when - since >= OFF_TANK_MIN_MS:
                spans.append((since, when, current))
            current, since = target, when
    end = snaps[-1]["t"] if snaps else 0
    if current and current not in tanks and since >= OFF_TANK_FROM_MS and end - since >= OFF_TANK_MIN_MS:
        spans.append((since, end, current))
    return {"held": held, "opener": opener, "kited": kited, "spans": spans}


def taker_rows(trace: Trace) -> list[dict]:
    rotface = next(iter(guids_of_entry(trace, ROTFACE)), None)
    tanks = {guid for guid, role in trace.roles.items() if role == "tank"}
    targets = [(snap["t"], row[7]) for snap in frames(trace) if snap["t"] >= 0
               for row in snap.get("u", []) if row[0] == rotface and len(row) > 7 and row[5] > 0]
    rows = []
    for value, start, stop in latch_spans(trace, "rf.taker", icc.pull_end(trace)):
        if not value.isdigit() or value == "0":
            continue
        guid = int(value)
        before = [index for index, (when, target) in enumerate(targets) if when <= start and target in tanks]
        lost = targets[before[-1] + 1][0] if before and before[-1] + 1 < len(targets) else None
        held = next((when for when, target in targets if start <= when < stop and target == guid), None)
        rows.append({"taker": guid, "start": start, "stop": stop, "lost": lost, "held": held})
    return rows


def kiter_death_rows(trace: Trace) -> list[dict]:
    oozes = big_oozes(trace)
    kiter_at_time = kiter_lookup(trace)
    born = {row["ooze"]: row["t"] for row in birth_rows(trace)}
    burst = {}
    for start, _, ooze in burst_casts(trace):
        burst.setdefault(ooze, start)
    hits = [rec for rec in trace.of("dmg") if rec.get("s") in oozes]
    trail = sorted((rec for key in ("rf.bigooze", "rf.dodge") for rec in notes(trace, key)), key=lambda rec: rec["t"])
    rows = []
    for death in combat_deaths(trace):
        guid, when = death["g"], death["t"]
        if kiter_at_time(when - 1) != guid:
            continue
        alive = [ooze for ooze, start in born.items() if start <= when < burst.get(ooze, when + 1)]
        units = snapshot_at(trace, when - 1)
        on_it = sum(1 for ooze in alive if ooze in units and len(units[ooze]) > 7 and units[ooze][7] == guid)
        damage = sum(rec.get("a", 0) for rec in hits if rec.get("d") == guid and when - KITER_HIT_MS <= rec["t"] <= when)
        steps = []
        for rec in trail:
            text = str(rec.get("txt", ""))
            if rec["g"] == guid and when - KITER_TRAIL_MS <= rec["t"] <= when and text != "hold":
                steps.append((rec["t"], text.split()[0] if rec["k"] == "rf.bigooze" else text))
        rows.append({"t": when, "kiter": guid, "alive": len(alive), "on": on_it, "damage": damage,
                     "steps": steps[-KITER_STEPS_SHOWN:]})
    return rows


def show_kiter_deaths(trace: Trace) -> None:
    if refuse(trace, "KITER DEATHS"):
        return
    rows = kiter_death_rows(trace)
    if not rows:
        print("  no kiter died")
        return
    roles = collections.Counter(trace.role(row["kiter"]) for row in rows)
    print(f"  {len(rows)} kiter death(s): " + ", ".join(f"{role} {n}" for role, n in roles.most_common()))
    for row in rows:
        who = f"{trace.name(row['kiter'])} ({trace.role(row['kiter'])})"
        steps = ", ".join(f"{clock(when)} {text}" for when, text in row["steps"]) or "no duty or dodge change"
        print(f"    {clock(row['t']):>9}  {who:<20}  Big Oozes on it {row['on']} of {row['alive']}, "
              f"{row['damage'] / 1000:.0f}k from them in {KITER_HIT_MS // 1000} s; {steps}")


def show_tanks(trace: Trace) -> None:
    if refuse(trace, "TANKS"):
        return
    rows = tank_rows(trace)
    total = sum(rows["held"].values())
    if not total:
        print("  Rotface never sampled")
        return

    def label(guid: int) -> str:
        return "pet" if guid in trace.owners else trace.role(guid)

    print("  his time: " + ", ".join(
        f"{trace.name(guid) if guid else 'nobody'} ({label(guid)}) {span * 100 / total:.1f}%"
        for guid, span in rows["held"].most_common(TANK_HOLDERS_SHOWN)))
    if rows["opener"]:
        kited = f"kited {clock(rows['kited'])} of it" if rows["kited"] else "never kited"
        print(f"  opened on {trace.name(rows['opener'])}, who {kited} while another tank lived")
    spans = rows["spans"]
    print(f"  {len(spans)} span(s) on others past {clock(OFF_TANK_FROM_MS)}, "
          f"{sum(stop - start for start, stop, _ in spans) / 1000:.1f} s")
    for start, stop, guid in spans:
        print(f"    {clock(start):>9}  {trace.name(guid) + ' (' + label(guid) + ')':<24}  {(stop - start) / 1000:.1f} s")
    for row in taker_rows(trace):
        lost = f"off the tanks since {clock(row['lost'])}" if row["lost"] is not None else "never on a tank"
        held = f"held him at {clock(row['held'])}" if row["held"] is not None else "never held him"
        lasted = (row["stop"] - row["start"]) / 1000
        print(f"  taker {trace.name(row['taker'])} at {clock(row['start'])} for {lasted:.1f} s ({lost}), {held}")


def show_cheats(trace: Trace) -> None:
    if refuse(trace, "CHEATS"):
        return
    if (trace.header.get("v") or 0) < icc.CHEAT_SCHEMA:
        print(f"  schema v{trace.header.get('v') or 0} predates the cheat record (v{icc.CHEAT_SCHEMA})")
        return
    rows = icc.cheat_rows(trace)
    own = [row for row in rows if row["own"]]
    if not own:
        print("  no cheat of this encounter fired")
    for row in own:
        print(f"  {row['key']}  {row['n']} use(s) from {clock(row['first'])}")
        print(f"    by  {icc.ranked(trace, row['bots'])}")
        print(f"    on  {icc.named(trace, row['targets'])}")
    others = sum(row["n"] for row in rows if not row["own"])
    if others:
        print(f"  {others} use(s) under other encounters' keys: icecrown_citadel.py --cheats")


def roster_classes(trace: Trace) -> dict[int, int]:
    return {member["g"]: member.get("c") for member in trace.header.get("roster", [])}


def verdict(ok: bool | None) -> str:
    return "n/a" if ok is None else ("PASS" if ok else "FAIL")


def guide_lust(trace: Trace) -> tuple[str, bool | None]:
    if CLASS_SHAMAN not in roster_classes(trace).values():
        return "no shaman in the raid", None
    cast = next((rec for rec in trace.of("cast") if rec.get("sp") in LUSTS and rec["t"] >= 0), None)
    if not cast:
        return "no Heroism or Bloodlust cast", False
    seconds = cast["t"] / 1000
    return f"{LUSTS[cast['sp']]} at {seconds:.1f} s", LUST_PASS_S[0] <= seconds <= LUST_PASS_S[1]


def guide_healers_out(trace: Trace) -> tuple[str, bool | None]:
    healers = {guid for guid, role in trace.roles.items() if role == "heal"}
    if len(healers) < HEALERS_OUT_MIN:
        return f"{len(healers)} healer(s): they keep the inner ring", None
    rotface = next(iter(guids_of_entry(trace, ROTFACE)), None)
    bots = healers - trace.humans
    out = total = 0
    for snap in frames(trace):
        if snap["t"] < 0:
            continue
        units = {row[0]: row for row in snap.get("u", []) if len(row) > 5}
        him = units.get(rotface)
        if him is None or him[5] <= 0:
            continue
        for guid in bots:
            row = units.get(guid)
            if row is not None and row[5] > 0:
                total += 1
                out += math.dist(row[1:3], him[1:3]) > PICK_RANGE
    if not total:
        return "no bot healer sampled", None
    share = out / total
    return f"{len(healers)} healers, {share * 100:.0f}% of the bots' samples beyond {PICK_RANGE} yd of him", \
        share >= HEALERS_OUT_PASS


def infection_spans(trace: Trace) -> list[tuple[int, int, int]]:
    return sorted((start, stop, guid) for spell in INFECTION for guid, spans in aura_spans(trace, spell).items()
                  for start, stop in spans)


def kill_cut(trace: Trace) -> set[tuple[int, int]]:
    end = icc.pull_end(trace)
    return {(rec["d"], rec["t"]) for rec in trace.of("aura")
            if rec.get("sp") in INFECTION and rec.get("r") and rec.get("dur", 0) > 0 and 0 <= end - rec["t"] <= KILL_CUT_MS}


def ooze_live(trace: Trace, units: dict[int, list], bursts: dict[int, int], when: int) -> bool:
    for guid, row in units.items():
        entry = trace.entries.get(guid)
        if row[5] <= 0:
            continue
        if entry == LITTLE_OOZE or (entry in BIG_OOZE and bursts.get(guid, when + 1) > when):
            return True
    return False


def first_cure_how(trace: Trace, guid: int, cure: dict | None, joined: bool, kiter: int) -> tuple[str, float | None]:
    if joined:
        return "joined", None
    if not cure:
        return "lapsed", None
    units = snapshot_near(trace, cure["t"])
    here = units.get(guid)
    if here is None:
        return "unseen", None
    others = [math.dist(row[1:3], here[1:3]) for other, row in units.items()
              if is_player(other) and other not in (guid, kiter) and row[5] > 0]
    nearest = min(others) if others else None
    return ("away" if nearest is None or nearest >= FIRST_AWAY_YD else "near"), nearest


def first_cure_rows(trace: Trace) -> list[dict]:
    spans = infection_spans(trace)
    bursts: dict[int, int] = {}
    for start, _, ooze in burst_casts(trace):
        bursts.setdefault(ooze, start)
    cures = [rec for rec in trace.of("cast") if rec.get("sp") in CURES and rec.get("tgt")]
    kiter_at_time = kiter_lookup(trace)
    deaths = combat_deaths(trace)
    end_of_pull = icc.pull_end(trace)
    cut = kill_cut(trace)
    rows = []
    for start, stop, guid in spans:
        if any(other != guid and begin < start < end for begin, end, other in spans):
            continue
        if ooze_live(trace, snapshot_at(trace, start), bursts, start):
            continue
        if stop >= end_of_pull or (guid, stop) in cut or any(
                death["g"] == guid and abs(death["t"] - stop) < MERGE_DEATH_MS for death in deaths):
            continue
        cure = next((rec for rec in cures if rec["tgt"] == guid
                     and stop - CURE_LOOKBACK_MS <= rec["t"] <= stop + CURE_SLACK_MS), None)
        ended = cure["t"] if cure else stop
        joined = any(other != guid and (start < begin < ended or start - FIRST_JOIN_MS <= end <= start)
                     for begin, end, other in spans)
        how, nearest = first_cure_how(trace, guid, cure, joined, kiter_at_time(ended))
        rows.append({"t": start, "player": guid, "how": how, "after": (cure["t"] - start) if cure else None,
                     "nearest": nearest})
    return rows


def guide_first_cure(trace: Trace) -> tuple[str, bool | None]:
    rows = first_cure_rows(trace)
    counts = collections.Counter(row["how"] for row in rows)
    judged = counts["away"] + counts["near"] + counts["lapsed"]
    if not judged:
        return (f"no infection landed and ended with no ooze or other infection up "
                f"({counts['joined']} joined by a second)"), None
    afters = sorted(row["after"] for row in rows if row["how"] in ("away", "near"))
    median = f", median {afters[len(afters) // 2] / 1000:.1f} s to the cure" if afters else ""
    return (f"{judged} first infection(s): cured away {counts['away']}, cured near others {counts['near']}, "
            f"lapsed {counts['lapsed']}{median}; {counts['joined']} joined by a second, "
            f"{counts['unseen']} unseen"), counts["away"] / judged >= FIRST_CURE_PASS


def kiter_swings(trace: Trace) -> tuple[int, int]:
    born ={row["ooze"]: row["t"] for row in birth_rows(trace)}
    kiter_at_time = kiter_lookup(trace)
    opened: set[int] = set()
    hits = 0
    for rec in trace.of("dmg"):
        ooze = rec.get("s")
        if rec.get("sp") != 0 or ooze not in born:
            continue
        if ooze not in opened and rec["t"] <= born[ooze] + SWING_WINDOW_MS:
            opened.add(ooze)
            continue
        opened.add(ooze)
        if rec.get("a", 0) > 0 and rec.get("d") == kiter_at_time(rec["t"]):
            hits += 1
    return hits, len(born)


def guide_kite(trace: Trace) -> tuple[str, bool | None]:
    hits, born = kiter_swings(trace)
    if not born:
        return "no Big Ooze born", None
    return (f"{hits} Big Ooze swing(s) on the kiter past the opening ones, {hits / born:.1f} per Big Ooze "
            f"({born} born)"), hits / born <= KITER_SWINGS_PASS


def guide_sacrifice(trace: Trace) -> tuple[str, bool | None]:
    classes = roster_classes(trace)
    paladins = {guid for guid, cls in classes.items()
                if cls == CLASS_PALADIN and trace.role(guid) in ("heal", "tank")}
    sacrifices = [(rec["s"], rec["t"]) for rec in trace.of("cast") if rec.get("sp") == SACRIFICE]
    confused = aura_spans(trace, GAS_CONFUSE)
    pull_end = icc.pull_end(trace)
    due = covered = 0
    for start, end, _ in burst_casts(trace):
        if end > pull_end:
            continue
        units = snapshot_at(trace, start)
        ready = [guid for guid in paladins if guid in units and units[guid][5] > 0 and not any(
            who == guid and start - SACRIFICE_COOLDOWN_MS < when < start for who, when in sacrifices) and not any(
            begin <= end - SACRIFICE_LEAD_MS and end <= stop for begin, stop in confused.get(guid, []))]
        if not ready or any(start - SACRIFICE_TURN_MS < when < start for _, when in sacrifices):
            continue
        due += 1
        covered += any(start <= when <= end + SACRIFICE_LATE_MS for _, when in sacrifices)
    if not due:
        return "no explosion while a holy or protection paladin had Divine Sacrifice ready", None
    return f"Divine Sacrifice on {covered} of {due} explosion(s)", covered / due >= SACRIFICE_PASS


def defensive_class(cls: int | None, role: str) -> bool:
    return cls in (CLASS_DRUID, CLASS_DEATH_KNIGHT) or (cls == CLASS_SHAMAN and role == "melee")


def guide_infected_defensive(trace: Trace) -> tuple[str, bool | None]:
    classes = roster_classes(trace)
    kiter_at_time = kiter_lookup(trace)
    pressed = [(rec["s"], rec["t"]) for rec in trace.of("cast") if rec.get("sp") in INFECTED_DEFENSIVES]
    confused = aura_spans(trace, GAS_CONFUSE)
    cut = kill_cut(trace)
    due = covered = 0
    for start, stop, guid in infection_spans(trace):
        role = trace.role(guid)
        window = min(stop, start + INFECTED_DEFENSIVE_MS)
        if (role == "tank" or guid in trace.humans or guid == kiter_at_time(start)
                or not defensive_class(classes.get(guid), role)
                or (stop < start + INFECTED_DEFENSIVE_MS and (guid, stop) in cut)
                or any(who == guid and start - DEFENSIVE_COOLDOWN_MS < when < start for who, when in pressed)
                or any(begin <= start and window <= end for begin, end in confused.get(guid, []))):
            continue
        due += 1
        covered += any(who == guid and start <= when <= start + INFECTED_DEFENSIVE_MS for who, when in pressed)
    if not due:
        return ("no infection on a druid, death knight or enhancement shaman but a tank or the kiter, "
                "with no defensive of its own in the minute before"), None
    return f"a defensive on {covered} of {due} infection(s) that had one", covered / due >= INFECTED_DEFENSIVE_PASS


def big_ooze_lives(trace: Trace) -> dict[int, tuple[int, int]]:
    oozes = big_oozes(trace)
    born: dict[int, int] = {}
    for rec in trace.of("cast"):
        if rec.get("sp") == BIRTH_SPELL and rec.get("s") in oozes:
            born.setdefault(rec["s"], rec["t"])
    bursts: dict[int, int] = {}
    for start, _, ooze in burst_casts(trace):
        bursts.setdefault(ooze, start)
    end = icc.pull_end(trace)
    return {ooze: (start, bursts.get(ooze, end)) for ooze, start in born.items()}


def live_oozes(lives: dict[int, tuple[int, int]], when: int) -> list[int]:
    return [ooze for ooze, (born, burst) in lives.items() if born < when < burst]


def merge_rows(trace: Trace) -> list[dict]:
    lives = big_ooze_lives(trace)
    deaths = combat_deaths(trace)
    end = icc.pull_end(trace)
    cut = kill_cut(trace)
    confused = aura_spans(trace, GAS_CONFUSE)
    rows = []
    for _, stop, guid in infection_spans(trace):
        live = live_oozes(lives, stop)
        if (not live or stop >= end or (guid, stop) in cut
                or any(death["g"] == guid and abs(death["t"] - stop) < MERGE_DEATH_MS for death in deaths)
                or any(begin <= stop - MERGE_CONFUSED_MS and stop <= until
                       for begin, until in confused.get(guid, []))):
            continue
        here = at(trace, guid, stop, NEAREST, MERGE_SAMPLE_MS)
        spots = [at(trace, ooze, stop, NEAREST, MERGE_SAMPLE_MS) for ooze in live]
        gaps = [math.dist(here[:2], spot[:2]) for spot in spots if here and spot]
        if gaps:
            rows.append({"t": stop, "player": guid, "gap": min(gaps)})
    return rows


def guide_merge(trace: Trace) -> tuple[str, bool | None]:
    rows = merge_rows(trace)
    if not rows:
        return "no infection ended while a Big Ooze lived", None
    near = sum(row["gap"] <= MERGE_REACH_YD for row in rows)
    return (f"{near} of {len(rows)} infection(s) ending while a Big Ooze lived ended within "
            f"{MERGE_REACH_YD:.0f} yd of one"), near / len(rows) >= MERGE_PASS


def nitro_rows(trace: Trace) -> list[tuple[int, int, str]]:
    roster = {member["g"] for member in trace.header.get("roster", [])}
    kiter_at_time = kiter_lookup(trace)
    spans = infection_spans(trace)
    rows = []
    for when, guid in sorted({(rec["t"], rec.get("s")) for rec in trace.of("cast")
                              if rec.get("sp") == NITRO and rec.get("s") in roster and rec["t"] >= 0}):
        if kiter_at_time(when) == guid:
            kind = "kiter"
        elif any(player == guid and start <= when <= stop for start, stop, player in spans):
            kind = "carrier"
        else:
            kind = "other"
        rows.append((when, guid, kind))
    return rows


def guide_nitro(trace: Trace) -> tuple[str, bool | None]:
    kinds = collections.Counter(kind for _, _, kind in nitro_rows(trace))
    split = ", ".join(f"{kind} {kinds[kind]}" for kind in NITRO_KINDS if kinds[kind])
    return f"{sum(kinds.values())} used" + (f": {split}" if split else ""), not kinds["other"]


def merge_touch(trace: Trace, lives: dict[int, tuple[int, int]], guid: int, start: int, stop: int) -> int:
    snaps = frames(trace)
    for snap in snaps[bisect.bisect_left([snap["t"] for snap in snaps], start):]:
        if snap["t"] > stop:
            break
        rows = {row[0]: row for row in snap.get("u", []) if len(row) > 5}
        here = rows.get(guid)
        if here and any(math.dist(rows[ooze][1:3], here[1:3]) <= MERGE_TOUCH_YD
                        for ooze in live_oozes(lives, snap["t"]) if ooze in rows):
            return snap["t"]
    return stop


def carrier_freedom_rows(trace: Trace) -> list[dict]:
    classes = roster_classes(trace)
    paladins = {guid for guid, cls in classes.items() if cls == CLASS_PALADIN and guid not in trace.humans}
    lives = big_ooze_lives(trace)
    kiter_at_time = kiter_lookup(trace)
    slows = sorted((rec["t"], rec["d"]) for rec in trace.of("aura")
                   if rec.get("sp") in FREEABLE_SLOWS and not rec.get("r"))
    hands = [(rec["t"], rec["d"]) for rec in trace.of("aura") if rec.get("sp") == HAND_OF_FREEDOM and not rec.get("r")]
    handed = [(rec["s"], rec["t"]) for rec in trace.of("cast") if rec.get("sp") == HAND_OF_FREEDOM]
    slowed = {}
    for spell in FREEABLE_SLOWS:
        for guid, spans in aura_spans(trace, spell).items():
            slowed.setdefault(guid, []).extend(spans)

    def lasting(guid: int, when: int, infected_until: int) -> bool:
        gone = min(infected_until,
                   max((stop for start, stop in slowed.get(guid, []) if start <= when <= stop), default=when))
        gone = merge_touch(trace, lives, guid, when, gone)
        return gone - when >= FREEDOM_SLOW_MIN_MS or any(
            player == guid and when <= freed <= gone for freed, player in hands)

    def ready(paladin: int, when: int) -> bool:
        return not any(who == paladin and when - FREEDOM_COOLDOWN_MS < cast <= when for who, cast in handed)

    rows = []
    for start, stop, guid in infection_spans(trace):
        first = next((when for when, player in slows if player == guid and start <= when <= stop
                      and kiter_at_time(when) != guid and live_oozes(lives, when) and lasting(guid, when, stop)),
                     None)
        units = snapshot_at(trace, first) if first is not None else {}
        here = units.get(guid)
        oozes = [units[ooze] for ooze in live_oozes(lives, first or 0) if ooze in units]
        if here is None or not oozes or min(math.dist(row[1:3], here[1:3]) for row in oozes) <= MERGE_TOUCH_YD:
            continue
        if not any(paladin != guid and paladin in units and units[paladin][5] > 0 and ready(paladin, first)
                   and math.dist(units[paladin][1:3], here[1:3]) <= FREEDOM_REACH_YD for paladin in paladins):
            continue
        hand = next((when for when, player in hands if player == guid and first <= when <= first + FREEDOM_LATE_MS),
                    None)
        rows.append({"t": first, "player": guid, "freed": hand})
    return rows


def guide_carrier_freedom(trace: Trace) -> tuple[str, bool | None]:
    rows = carrier_freedom_rows(trace)
    if not rows:
        return (f"no carrier slowed by a flood {MERGE_TOUCH_YD:.0f}+ yd from a live Big Ooze with a paladin "
                f"bot in {FREEDOM_REACH_YD:.0f} yd and Hand of Freedom off cooldown"), None
    freed = sum(row["freed"] is not None for row in rows)
    return f"Hand of Freedom on {freed} of {len(rows)} slowed carrier(s)", freed / len(rows) >= CARRIER_FREEDOM_PASS


def merged_spans(spans: list[tuple[int, int]], gap: int) -> list[tuple[int, int]]:
    merged: list[tuple[int, int]] = []
    for start, stop in sorted(spans):
        if merged and start - merged[-1][1] <= gap:
            merged[-1] = (merged[-1][0], max(merged[-1][1], stop))
        else:
            merged.append((start, stop))
    return merged


def kiter_freedom_rows(trace: Trace) -> list[dict]:
    classes = roster_classes(trace)
    lives = big_ooze_lives(trace)
    walkers = {guid for guid, cls in classes.items()
               if cls == CLASS_PALADIN and guid not in trace.humans and trace.role(guid) != "tank"}
    kiter_at_time = kiter_lookup(trace)
    slowed: dict[int, list[tuple[int, int]]] = {}
    for spell in FREEABLE_SLOWS:
        for guid, spans in aura_spans(trace, spell).items():
            slowed.setdefault(guid, []).extend(spans)
    slowed = {guid: merged_spans(spans, KITER_SLOW_GAP_MS) for guid, spans in slowed.items()}
    hands = [(rec["t"], rec["d"]) for rec in trace.of("aura") if rec.get("sp") == HAND_OF_FREEDOM and not rec.get("r")]
    handed = [(rec["s"], rec["t"]) for rec in trace.of("cast") if rec.get("sp") == HAND_OF_FREEDOM]
    duties = duty_rows(trace)

    def running(kiter: int, when: int) -> bool:
        return any(start <= when < stop and value.split(" ")[0] in KITER_RUN_DUTIES
                   for value, start, stop in duties.get(kiter, []))

    trail: dict[int, list[tuple[int, float, float, bool]]] = collections.defaultdict(list)
    judged: set[tuple[int, int]] = set()
    rows = []
    for snap in frames(trace):
        when = snap["t"]
        kiter = kiter_at_time(when)
        row = next((row for row in snap.get("u", []) if row[0] == kiter and len(row) > 8), None)
        if not row:
            continue
        samples = trail[kiter]
        samples.append((when, row[1], row[2], bool(row[8]) and running(kiter, when)))
        while len(samples) > 1 and when - samples[1][0] >= KITER_SPEED_WINDOW_MS:
            samples.pop(0)
        span = next(((start, stop) for start, stop in slowed.get(kiter, []) if start <= when <= stop), None)
        live = live_oozes(lives, when)
        towing = any(unit[0] in live and len(unit) > 7 and unit[7] == kiter for unit in snap.get("u", []))
        if (not span or not towing or (kiter, span[0]) in judged
                or when - samples[0][0] < KITER_SPEED_WINDOW_MS
                or not all(sample[3] for sample in samples) or samples[0][0] < span[0]):
            continue
        walked = sum(math.dist(a[1:3], b[1:3]) for a, b in zip(samples, samples[1:]))
        if walked * 1000.0 / (when - samples[0][0]) >= NEAR_ROOT_SPEED:
            continue
        judged.add((kiter, span[0]))
        units = snapshot_at(trace, when)
        if not any(guid != kiter and guid in units and units[guid][5] > 0 and not any(
                who == guid and when - FREEDOM_COOLDOWN_MS < cast <= when for who, cast in handed)
                for guid in walkers):
            continue
        hand = next((landed for landed, player in hands
                     if player == kiter and when <= landed <= when + KITER_FREEDOM_LATE_MS), None)
        if hand is None and span[1] - when < FREEDOM_SLOW_MIN_MS:
            continue
        rows.append({"t": when, "kiter": kiter, "freed": hand})
    return rows


def guide_kiter_freedom(trace: Trace) -> tuple[str, bool | None]:
    rows = kiter_freedom_rows(trace)
    if not rows:
        return ("no flood slow held the towing kiter under half its speed with a non-tank paladin bot's Hand "
                "ready", None)
    freed = sum(row["freed"] is not None for row in rows)
    return f"Hand of Freedom on {freed} of {len(rows)} near-rooted kiter slow(s)", freed / len(rows) >= KITER_FREEDOM_PASS


GUIDE = (
    ("lust", guide_lust,
     f"first Heroism or Bloodlust {LUST_PASS_S[0]:.0f}-{LUST_PASS_S[1]:.0f} s after the pull, with a shaman"),
    ("healers out", guide_healers_out,
     f"{HEALERS_OUT_PASS * 100:.0f}%+ of bot healers' samples beyond {PICK_RANGE} yd of him with "
     f"{HEALERS_OUT_MIN}+ healers"),
    ("first cure", guide_first_cure,
     f"{FIRST_CURE_PASS * 100:.0f}%+ cured {FIRST_AWAY_YD:.0f} yd from everyone but the kiter, those joined by "
     f"a second infection before their end or landing {FIRST_JOIN_MS / 1000:.1f} s or less after another's end "
     f"left out, as are those ended by the kill or the carrier's death"),
    ("kite", guide_kite, f"at most {KITER_SWINGS_PASS:.0f} per Big Ooze"),
    ("sacrifice", guide_sacrifice, f"{SACRIFICE_PASS * 100:.0f}%+ of explosions ending before the kill while a "
     f"holy or protection paladin lives, not confused by Vile Gas through the cast's last "
     f"{SACRIFICE_LEAD_MS / 1000:.1f} s, with none of its own in the {SACRIFICE_COOLDOWN_MS // 1000} s before "
     f"and none at all in the {SACRIFICE_TURN_MS // 1000} s before, cast from the explosion's start to "
     f"{SACRIFICE_LATE_MS // 1000} s past its end"),
    ("infected defensive", guide_infected_defensive,
     f"{INFECTED_DEFENSIVE_PASS * 100:.0f}%+ pressed within {INFECTED_DEFENSIVE_MS // 1000} s of the infection, "
     f"those with one pressed in the {DEFENSIVE_COOLDOWN_MS // 1000} s before, confused by Vile Gas through "
     f"those {INFECTED_DEFENSIVE_MS // 1000} s or ended by the kill inside them left out"),
    ("merge", guide_merge, f"{MERGE_PASS * 100:.0f}%+, those ended by the kill or the carrier's death or confused "
     f"by Vile Gas through the infection's last {MERGE_CONFUSED_MS / 1000:.1f} s left out"),
    ("carrier freedom", guide_carrier_freedom,
     f"{CARRIER_FREEDOM_PASS * 100:.0f}%+ freed within {FREEDOM_LATE_MS // 1000} s of the first flood slow "
     f"lasting {FREEDOM_SLOW_MIN_MS / 1000:.0f} s within its infection or freed before, with a paladin bot in "
     f"{FREEDOM_REACH_YD:.0f} yd and no Hand of Freedom of its own in the {FREEDOM_COOLDOWN_MS // 1000} s before, "
     f"the kiter's left out"),
    ("kiter freedom", guide_kiter_freedom,
     f"{KITER_FREEDOM_PASS * 100:.0f}%+ freed within {KITER_FREEDOM_LATE_MS // 1000} s of a flood slow holding the "
     f"moving kiter a Big Ooze is on, on its kite or wade duty, under {NEAR_ROOT_SPEED} yd/s over "
     f"{KITER_SPEED_WINDOW_MS // 1000} s, lasting "
     f"{FREEDOM_SLOW_MIN_MS / 1000:.0f} s more, with a non-tank "
     f"paladin bot alive and no Hand of Freedom of its own in the {FREEDOM_COOLDOWN_MS // 1000} s before"),
    ("nitro", guide_nitro, "none but on an infected carrier or the kiter"),
)


def show_guide(trace: Trace) -> None:
    if refuse(trace, "GUIDE"):
        return
    for tactic, measure, rule in GUIDE:
        value, ok = measure(trace)
        print(f"  {tactic:<19} {verdict(ok):<4}  {value}  (pass: {rule})")


SECTIONS = (
    ("births", "each Big Ooze's birth, whom its opening swing hit, who was shielded", show_births),
    ("oozes", "who the Big Oozes hit, the kiter, its duty and its freedom", show_oozes),
    ("grabs", "Big Oozes off the kiter: their time by holder, who took them, the casts on them", show_grabs),
    ("carriers", "merge walks, cure, shield and carrier freedom duties, cure walks", show_carriers),
    ("dodges", "each dodge by hazard and how it went", show_dodges),
    ("spread", "places, the flooding quadrant and the ooze spot", show_spread),
    ("walks", "per role the share of its time spent walking and what for, the place changes", show_walks),
    ("vilegas", "heroic Vile Gas: each cast, how many stood out of his pick range, who it hit", show_vilegas),
    ("bursts", "each Unstable Ooze Explosion: melee out of his pick range after it, their dodges", show_bursts),
    ("tanks", "whom Rotface hit, the tank he opened on kiting, his spans on others, the taker", show_tanks),
    ("kiterdeaths", "each death of the elected kiter: Big Oozes on it, their damage, its duty and dodges before",
     show_kiter_deaths),
    ("cheats", "this encounter's cheat uses", show_cheats),
    ("guide", "each video-guide tactic: its measured value, pass or fail against the stated rule", show_guide),
)
SUMMARY = ("births", "kiterdeaths", "vilegas")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

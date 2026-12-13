#!/usr/bin/env python3
"""Read a Professor Putricide pull from a RaidObs trace: the adds, the abomination, the plagues, the dodges.

    professor_putricide.py <file>            every section
    professor_putricide.py <file> --summary  the banner, --wear and --bursts
    professor_putricide.py <file> --phases   pp.phase, 1 to 3
    professor_putricide.py <file> --bursts   each Ooze Eruption and Expunged Gas: players hit, deaths, per-hit damage
    professor_putricide.py <file> --adds     each Volatile Ooze victim and its stack, each Gas Cloud bloat
    professor_putricide.py <file> --abom     the driver, duties, Slime Puddle damage on it, rides with the tank death an exit followed, each Regurgitated Ooze cast with its cloud's chase or the exit cancelling it
    professor_putricide.py <file> --chases   each Gaseous Bloat: the gap to its cloud, the slow, the abomination's energy, the end, heals first, Ice Block, the kite legs turned back
    professor_putricide.py <file> --transition  his phase 2 transition: the ride from his 85% to his resuming, its first 50 s of chases and deaths
    professor_putricide.py <file> --plague   Mutated Plague stacks, swaps and sharer models, heroic Unbound Plague
    professor_putricide.py <file> --dodges   each dodge by hazard and how it went
    professor_putricide.py <file> --walks    the encounter's walks refused behind another walk, and the stackers held up
    professor_putricide.py <file> --reach    each ooze stacker's distance to the victim as the adhesive landed, and who the eruption hit
    professor_putricide.py <file> --wear     up to the first death: damage taken by source, healing, Transformation uptime; eruption deaths' health
    professor_putricide.py <file> --healers  up to the first death: each healer's time moving by the raid's health, the walks, its healing still and moving; up to the first tank death, their time past heal distance of the player he hits
    professor_putricide.py <file> --spread   the boss spot, the group's bearing, the slots' hold and each bot's slot
    professor_putricide.py <file> --guide    one line per video guide tactic, pass or fail against its rule
    professor_putricide.py <file> --cheats   this encounter's cheat uses

What the generic views miss here:

- **`pp.phase` comes from his health**, the thresholds his own DamageTaken hook tests: 1 above 80%,
  2 above 35%, 3 at 35% and under, and never falls back when a Mutated Plague's removal heals him over
  35%. Older traces note that heal as a step back to 2, so `--guide` reads only its rises. It is per bot,
  so a step starts at the first bot to note it.
- **`pp.target` is per bot**: `skull`, `ooze`, `cloud`, `boss`, `brake` (held off him, nothing else to
  hit), `variable ooze`/`variable cloud`/`variable boss` on a 25H intermission.
- **`pp.stack` is per bot, the rooted Volatile Ooze victim it stands on**, `none` otherwise. Melee stay on
  the ooze and never note one. **`pp.stay` is per bot, the ooze whose victim it last stood on or was**,
  held where it stands until that ooze dies; `0` is a release.
- **`pp.kite` is per bloated bot**, the branch of each leg. A slowed cloud, or one with a spit in flight,
  gets `hold` (standing, free to cast, while the gap stays over 16 yd past the cast) or `reach` (the leg
  keeping that gap that ends nearest the second-nearest healer); else `away` (straight from the cloud), `wall`
  (clamped to the kite disk's edge), `puddle` (on through a puddle or a bomb's gas to clear ground), `wade`
  (ending in one), `back` (turning back, every leg on clear), `cross` (through a hazard), `none`, `locked`
  (the walk was refused). `--chases` counts a chase's accepted kite walks heading against the one before:
  a kiter boxed at the wall between hazards turns back at tick rate and stands still.
- **`pp.driver` is the abomination's driver, `pp.abom` its duty**: `drink`, `spit <unit>` (Regurgitated
  Ooze), `eat <puddle>`, `draw <puddle>` (eating the reserve: the opening's wall puddles, left to grow),
  `slash <unit>`, `exit` (a riding tank leaving to pick him up), `close <unit>` (driving at a chasing cloud
  past spit range with a spit held), `leave` (driving out of a puddle with nothing to hit), `none`. A damage
  dealer drives when no bot tank is free. `--abom` names the tank whose death an exit followed and how soon it
  stood up again, a soulstone's rise reading 0.2-0.6 s, and splits the Slime Puddle damage on the
  abomination by the duty noted before each tick: from the puddle an `eat` or `draw` names, or not. It
  counts the Eat Ooze casts at over 96 energy in the snapshot before, whose 4 energy overflows 100.
- **`pp.swap` is per tank, sharer or guard**: `take` before the next Mutated Plague, `share` (a damage
  dealer taking one), `back` (a tank taking him back from it), `pickup` off anyone else (a Death Knight or
  paladin damage dealer when no tank is left), `none`. `pp.sharehp` is the health share a would-be sharer's
  model leaves it after one application, in steps of 5; under 25 it is passed over. `pp.brake` holds the
  bots past 90% of the holder's threat, or of `pp.waiter`'s while he has no target: the tank that last held
  him, waiting for him in phase 3.
- **`pp.plague` is per bot**: a carrier's `hold`, `clear` (stepping off everyone), `pass` (walking onto its
  receiver), `stoned` (soulstoned under `Playerbots.IccPutricideSoulstone`: keeping clear, never passing);
  `receive`, a receiver walking onto a carrier that can't walk (his holder, the rooted ooze victim, a
  rider); `none`. `pp.receiver` is keyed on the carrier, its value the receiver; `pp.stoner` is keyed on
  the carrier, its value the warlock bot due to soulstone it.
- **`pp.cover` is the paladin dealt a raid cover**, its value 1 Aura Mastery, 2 Divine Sacrifice: one
  before each Ooze Eruption, then in phase 3 three Divine Sacrifices to one Aura Mastery from 3 Mutated
  Plague stacks. `pp.healfirst` is per healer, the plague holder or slowed cloud's kiter it heals first; `pp.pet`
  per hunter or warlock, the chasing ooze its pet is sent on.
- **`pp.dodge` is `<hazard> <branch> <yards>`**: hazard `puddle`, `gas`, `blast`, `goo`, `cloud` (melee off
  a cloud about to re-pick) or `carrier`; branch `move`, `tight` or `cross`; `hold`, `<hazard> none`,
  `<hazard> locked`, `pinned`.
- **A Regurgitated Ooze shows only as its `cast`**: `aura` rows are written for players alone, so the
  slow landing on a cloud leaves none. `--abom` names the bloated player the cloud was chasing at the
  cast, `no victim` when it was still spawning or re-picking, which wastes the 20 s slow.
- **`--bursts` groups `dmg` rows** of one Ooze Eruption or Expunged Gas within 300 ms: an eruption is
  shared among everyone within 10 yd of the ooze, so its players hit is the stack that made it; an
  Expunged Gas names the kiter it caught and the bloat stacks left, which set its damage.
- **`--transition` times his 80% transition from `pp.phase`**, his 85% from his snapshot health and his
  resuming from his first melee swing 10 s or more after 80%, since a transition stops his swings. The ride
  is the abomination's snapshots spanning each mark, its energy the one before 80%.
- **`--walks` reads `move` rows refused with `r=wait`**: the bot was still booked on another walk at
  the same priority or higher, named by its last accepted move.
- **`--reach` reads positions off the snapshot** before each adhesive landed: a stacker is a bot that
  noted standing on that victim before the eruption, and the eruption's hits say who arrived.
- **`pp.slotheal` is the set of healers held at their slots**, never stacking on an ooze victim: two
  healer bots not busy elsewhere, kept until they are. `--guide` checks the rule off each eruption's hits
  instead, which should miss two living healer bots.
- **`--wear` stops at the first death**, after which a wipe's tail swamps every source. Mutated
  Transformation's uptime counts its 2 s ticks, so it reads whether the abomination was up; an eruption
  death's health is the `hp` its own `dmg` row carries, read before the hit.
- **`--healers` reads the snapshot's moving flag and the raid's mean health**, each snapshot standing
  until the next; a moving stretch is owned by the healer's last accepted walk, and a heal counts as
  still or moving by the snapshot before it landed. The eruption line covers each eruption up to the
  next adhesive landing within 8 s: the stackers' walk back to their slots before the ooze's next pick, and
  their time held by `pp.stay`. The reach line runs to the first tank death instead, or the pull's end
  with none: healers past heal distance (38.5 yd) of the player he hits, read off his snapshot target, and
  the share of it held by `pp.stay`.
- **`pp.spot` is the boss spot**: 1 the room's centre, 2-9 the ring at 8 yd, 10-17 the ring at 16 from
  22.5 degrees in steps of 45, 18-33 the wall ring at 31 yd from 0 degrees in steps of 22.5. Phase 1
  opens on 20 until the first puddles land, then goes to 18, the green side, and back to it once clear,
  stepping along the wall ring while it is fouled; phase 3 waits on 30, the wall opposite his table, then
  steps counterclockwise round the 16 yd ring from 16.
  **`pp.group` is the ranged group's bearing from the spot**, 1-16 for 0-337.5 degrees in steps of 22.5,
  counted like the game's orientation. **`pp.slot` counts from 1**: 1-19 the group, nearest its centre
  first, 20-26 the back row at 22 yd; `0` is a release. **`pp.rings`** is `1` while the slots hold: from
  his first arrival on the spot, let go past 15 yd off it unless a bot tank drags him.
- **`pp.gate` is the hold before a heroic transition**, from his 82% in phase 1 and 37% in phase 2: `0`
  off, `1` an ooze or cloud alive, `2` an Unstable Experiment landing or due within 10 s, `3` pushing. While
  `1` or `2`, every damage dealer is in `pp.brake`. Normal never holds, and `--guide` reads its transition
  check on heroic only.
- **`--guide` reads the trace, not the probes, where it can**: the transitions off `pp.phase`, snapshot
  adds and the boss's own experiment `cast` rows (the heroic transition's triggered pair excluded); the
  ride off the abomination's snapshots, from the pull; eat order by each puddle's first snapshot, the
  newest being the smallest and a pair's twin up to 5 s older counting as newest; the stack side off stacker positions before each eruption against the
  bearing to his table; the green side off his snapshot x; share taunts and Hand of Protection, Feign
  Death off `cast` and `aura` rows. A bare share taunt fails only while the sharer was free of Forbearance
  and the Avenging Wrath marker and some living paladin bot had cast no hand in 5 min; an eruption on a
  hunter fails only with no Feign Death in the 30 s before it and the hunter rooted 1 s or more before it,
  since an adhesive landing within the ooze's reach erupts in the same tick and leaves no `aura` row of
  its landing; a rooted mage bot fails only when its stackers' centre stood over 20 yd off in the
  snapshot before the adhesive, the root lasted 1 s or more and it cast no Blink in the 15 s before or
  during the root. An eruption fails its cover only when no Divine Guardian was up and a paladin
  bot that gave one or was dealt one this pull stood within 26 yd of the victim at 50%+ health, not
  driving, its Divine Sacrifice off its 2 min cooldown. The ride's share runs to phase 3 or the first
  pickup exit (`pp.abom` `exit`), whichever comes first. The kite fails on a catch above 2 stacks, as
  `--chases` reads it. Kiters healed fails on a death inside a Gaseous Bloat with a spit on its cloud in
  the 20 s before, whatever killed the kiter; a death under an unslowed cloud is counted apart. The
  abomination out of puddles fails on 10%+ of its Slime Puddle damage off its meal, as `--abom` splits
  it. Nitro Boosts reads its speed aura against the bot's last accepted walk, the phase 3 wait his
  snapshot before his first phase 3 swing.
"""
from __future__ import annotations

import bisect
import collections
import math
import pathlib
import statistics
import sys

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import icecrown_citadel as icc  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.probes import emitted_keys, holder_spans, latch_spans, resolve_guids, silent_keys  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, notes, roster_guids  # noqa: E402

ENCOUNTER = "professor-putricide"
TITLE = "Professor Putricide"
HEROIC = (2, 3)
HEROIC_ONLY = {"pp.receiver", "pp.stoner"}
ADHESIVE = (70447, 72836, 72837, 72838)
GASEOUS_BLOAT = (70672, 72455, 72832, 72833)
MUTATED_PLAGUE = (72451, 72463, 72671, 72672)
UNBOUND_PLAGUE = (70911, 72854, 72855, 72856)
REGURGITATED_OOZE = (70539, 72457, 72875, 72876)
OOZE_ERUPTION = (70492, 72505, 72624, 72625)
EXPUNGED_GAS = (70701,)
TRANSFORMATION = (70402, 72511, 72512, 72513)
SLIME_PUDDLE = (70346, 72456, 72868, 72869)
MELEE = 0
WEAR_SOURCES = (("Mutated Transformation", TRANSFORMATION), ("Ooze Eruption", OOZE_ERUPTION),
                ("Expunged Gas", EXPUNGED_GAS), ("Gaseous Bloat", GASEOUS_BLOAT), ("melee", (MELEE,)))
TICK_MS = 2000
BURST_MS = 300
BLOW_MS = 200
WALK_PREFIX = "icc putricide "
KITE_BRANCHES = ("hold", "reach", "away", "wall", "puddle", "wade", "back", "cross", "none", "locked")
KITER_HEALERS = 2
KITE_WALK = "icc putricide kite"
TURNED_MANY = 5
SWAP_KINDS = ("take", "share", "back", "pickup")
PLAGUE_BRANCHES = ("hold", "clear", "pass", "stoned")
SHARE_FLOOR = 25
GROUP_SLOTS = 19
GROUP_STEP_DEG = 22.5
REACH_BANDS = (10, 15, 20, 25)
GAS_CLOUD = 37562
ABOMINATIONS = (37672, 38285)
ENERGY = 3
SLOW_MS = 20000
EXIT_MS = 3000
EXIT_DEATH_MS = 2000
RISE_MS = 5000
SPIT_ENERGY = 45
SPIT_SPEED = 20.0
MISSILE_MIN_YD = 5.0
HEALTH = 5
TARGET = 7
MOVING = 8
HEAL_BAND = 80
REPICK_MS = 8000
PUTRICIDE = 36678
VOLATILE_OOZE = 37697
HEAL_DISTANCE = 38.5
HOLD_PCT = 85
TRANSITION_MS = 50000
RESUME_AFTER_MS = 10000
PUDDLE = 37690
UNSTABLE_EXPERIMENT = (70351, 71966, 71967, 71968)
HAND_OF_PROTECTION = (1022, 5599, 10278)
HAND_BLOCKS = (25771, 61987)
HAND_COOLDOWN_MS = 300000
FEIGN_DEATH = (5384,)
FEIGN_COOLDOWN_MS = 30000
ROOT_REACT_MS = 1000
TAUNTS = (355, 6795, 56222, 62124)
CLASS_PALADIN = 2
CLASS_HUNTER = 3
CLASS_MAGE = 8
CLASS_WARLOCK = 9
BLINK = (1953,)
CIRCLE_TELEPORT = (48020,)
ICE_BLOCK = (45438,)
BLINK_COOLDOWN_MS = 15000
BLINK_RANGE_YD = 20
DIVINE_GUARDIAN = (70940,)
DIVINE_SACRIFICE = (64205,)
AURA_MASTERY = (31821,)
SOULSTONE = (20707, 20762, 20763, 20764, 20765, 27239, 47883)
NITRO = 54861
NITRO_WALKS = ("kite",)
NITRO_SLACK_MS = 500
KITE_SAFE_STACKS = 2
SACRIFICE_COOLDOWN_MS = 120000
GUARDIAN_REACH_YD = 26.0
SACRIFICE_MIN_PCT = 50
ROOM_CENTRE = (4356.64, 3211.78)
TABLE = (4356.19, 3262.90)
GATE_HOLDS = ("1", "2")
GATE_LANDS_MS = 8500
FIRST_RIDE_MS = 30000
RIDE_SHARE_PCT = 90
PUDDLE_TWIN_MS = 5000
STACK_MIN_YD = 0.5
STACK_ANGLE_DEG = 45
ERUPTION_YD = 10.0
GREEN_SIDE_YD = 8.0
GREEN_SHARE_PCT = 50
RING_FIRST = 10
RING_SPOTS = 8
P3_WAIT_SPOT = 30
WAIT_RING_BEFORE = 15
ROUTE_STEPS = (1, 2, 3)
WALL_YD = 24.0
WALL_SHARE_PCT = 50
P3_WAIT_YD = 60.0
P3_COVER_STACKS = 3
PET_SHARE_PCT = 50
ROUTE_SLACK_MS = 500
SHARE_TAUNT_SLACK_MS = 500
RECEIVER_SHARE_PCT = 80
EATING = ("eat", "draw")
STRAY_PUDDLE_PCT = 10
SLOT_HEALERS = 2
EAT_OOZE = 72527
EAT_ENERGY = 4
FULL_ENERGY = 100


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
    print(f"probes absent from this trace: {', '.join(gone)}" if gone else "all pp.* probes present")


def show_phases(trace: Trace) -> None:
    if refuse(trace, "PHASES"):
        return
    steps = icc.phase_steps(trace)
    if not steps:
        print("  pp.phase never written")
        return
    print("  pp.phase, each step from the first bot to note it\n")
    print(f"    {'from':>9}  {'held':>9}  phase")
    for value, start, stop in steps:
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {value}")


def burst_rows(trace: Trace) -> list[dict]:
    roster = roster_guids(trace)
    deaths: dict[int, list[int]] = collections.defaultdict(list)
    for death in combat_deaths(trace):
        deaths[death["g"]].append(death["t"])
    bursts: list[dict] = []
    for rec in trace.of("dmg"):
        spell = rec.get("sp")
        if (spell not in OOZE_ERUPTION and spell not in EXPUNGED_GAS) or rec.get("d") not in roster:
            continue
        last = bursts[-1] if bursts else None
        if not last or last["spell"] != spell or rec["t"] - last["when"] > BURST_MS:
            last = {"when": rec["t"], "spell": spell, "source": rec.get("s"), "hit": set(), "killed": set(),
                    "amounts": []}
            bursts.append(last)
        last["hit"].add(rec["d"])
        last["amounts"].append((rec.get("a") or 0) + (rec.get("ab") or 0))
        if any(0 <= when - rec["t"] <= BLOW_MS for when in deaths.get(rec["d"], ())):
            last["killed"].add(rec["d"])
    for burst in bursts:
        burst["low"], burst["high"] = min(burst["amounts"]), max(burst["amounts"])
        burst["on"] = burst_victim(trace, burst)
    return bursts


def burst_victim(trace: Trace, burst: dict) -> tuple[int, int] | None:
    if burst["spell"] in OOZE_ERUPTION:
        removed = [rec for rec in trace.of("aura") if rec.get("sp") in ADHESIVE and rec.get("r")
                   and -BLOW_MS <= rec["t"] - burst["when"] <= 50]
        return (removed[-1]["d"], 0) if removed else None
    return bloat_at(trace, burst["source"], burst["when"] - 1)


def kilo(amount: int) -> str:
    return f"{amount / 1000:.1f}k"


def show_bursts(trace: Trace) -> None:
    if refuse(trace, "BURSTS"):
        return
    bursts = burst_rows(trace)
    if not bursts:
        print("  no Ooze Eruption or Expunged Gas hit a player")
        return
    print("  each Ooze Eruption (shared within 10 yd of the ooze) and Expunged Gas (the whole raid)\n")
    for burst in bursts:
        eruption = burst["spell"] in OOZE_ERUPTION
        on = burst["on"]
        if on is None:
            whom = ""
        elif eruption:
            whom = f"on {trace.name(on[0])}"
        else:
            whom = f"caught {trace.name(on[0])} at {on[1]} stacks"
        print(f"    {clock(burst['when']):>9}  {'Ooze Eruption' if eruption else 'Expunged Gas':<13}  "
              f"{len(burst['hit']):>2} hit  {len(burst['killed']):>2} died  "
              f"{kilo(burst['low'])}-{kilo(burst['high'])}  {whom}".rstrip())


def aura_windows(trace: Trace, spells: tuple[int, ...]) -> list[dict]:
    """Per application of one of `spells`: `victim`, `source`, `start`, `stop` (the aura's removal, else the
    pull's end), the most `stacks` seen, and whether the victim `died` inside it."""
    end = icc.pull_end(trace)
    open_at: dict[int, dict] = {}
    rows = []
    for rec in trace.of("aura"):
        if rec.get("sp") not in spells:
            continue
        victim = rec["d"]
        if rec.get("r"):
            if victim in open_at:
                row = open_at.pop(victim)
                row["stop"] = rec["t"]
                rows.append(row)
            continue
        row = open_at.setdefault(victim, {"victim": victim, "source": rec.get("s"), "start": rec["t"], "stacks": 0})
        row["stacks"] = max(row["stacks"], rec.get("st") or 1)
    for row in open_at.values():
        row["stop"] = end
        rows.append(row)
    deaths: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("death"):
        deaths[rec["g"]].append(rec["t"])
    for row in rows:
        row["died"] = any(row["start"] <= when <= row["stop"] for when in deaths.get(row["victim"], ()))
    return sorted(rows, key=lambda row: row["start"])


def stackers(trace: Trace, victim: int, start: int, stop: int) -> set[int]:
    """The bots that noted standing on `victim` at some point of the window."""
    return {rec["g"] for rec in notes(trace, "pp.stack")
            if start <= rec["t"] <= stop and str(rec.get("txt", "")) == str(victim)}


def kite_counts(trace: Trace, victim: int, start: int, stop: int) -> collections.Counter:
    return collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "pp.kite")
                               if rec["g"] == victim and start <= rec["t"] <= stop)


def victim_label(trace: Trace, row: dict) -> str:
    human = " human" if row["victim"] in trace.humans else ""
    died = "  died" if row["died"] else ""
    return f"{trace.name(row['victim'])}{human}{died}"


def show_adds(trace: Trace) -> None:
    if refuse(trace, "ADDS"):
        return
    oozes = aura_windows(trace, ADHESIVE)
    print(f"  {len(oozes)} Volatile Ooze victim(s); stack counts the bots that noted standing on each")
    for row in oozes:
        crowd = stackers(trace, row["victim"], row["start"], row["stop"])
        print(f"    {clock(row['start']):>9}  {clock(row['stop'] - row['start']):>9}  "
              f"{victim_label(trace, row)}  stack {len(crowd)}")
    clouds = aura_windows(trace, GASEOUS_BLOAT)
    print(f"\n  {len(clouds)} Gaseous Bloat(s); legs counts the pp.kite branch switches inside each")
    for row in clouds:
        legs = kite_counts(trace, row["victim"], row["start"], row["stop"])
        shown = ", ".join(f"{branch} {legs[branch]}" for branch in KITE_BRANCHES if legs[branch]) or "-"
        print(f"    {clock(row['start']):>9}  {clock(row['stop'] - row['start']):>9}  "
              f"{victim_label(trace, row)}  {shown}")


def duty_counts(trace: Trace) -> collections.Counter:
    """How often the driver switched into each duty, the unit dropped."""
    counts: collections.Counter = collections.Counter()
    for spans in holder_spans(trace, "pp.abom", icc.pull_end(trace)).values():
        for value, _, _ in spans:
            counts[value.split()[0] if value else "none"] += 1
    return counts


def puddle_wear(trace: Trace) -> tuple[int, int]:
    duties = sorted((rec["t"], str(rec.get("txt", "")).split()) for rec in notes(trace, "pp.abom"))
    times = [when for when, _ in duties]
    own = stray = 0
    for rec in trace.of("dmg"):
        if rec.get("sp") not in SLIME_PUDDLE or trace.entries.get(rec.get("d")) not in ABOMINATIONS:
            continue
        at = bisect.bisect_right(times, rec["t"]) - 1
        duty = duties[at][1] if at >= 0 else []
        eating = len(duty) == 2 and duty[0] in EATING and duty[1] == str(rec.get("s"))
        amount = rec.get("a") or 0
        own += amount if eating else 0
        stray += 0 if eating else amount
    return own, stray


def eat_energies(trace: Trace) -> list[float]:
    at = rows_before(trace)
    energies = []
    for rec in trace.of("cast"):
        if rec.get("sp") != EAT_OOZE:
            continue
        row = at(rec["t"]).get(rec.get("s"))
        if row and len(row) > 13 and row[12] == ENERGY:
            energies.append(row[13])
    return energies


def show_abom(trace: Trace) -> None:
    if refuse(trace, "ABOMINATION"):
        return
    end = icc.pull_end(trace)
    drivers = [f"{'none' if value in ('', '0') else resolve_guids(trace, value)}@{clock(start)}"
               for value, start, _ in latch_spans(trace, "pp.driver", end)]
    print("  driver: " + (", ".join(drivers) if drivers else "never written"))
    counts = duty_counts(trace)
    if counts:
        print("  duty switches: " + ", ".join(f"{duty} {n}" for duty, n in sorted(counts.items())))
    own, stray = puddle_wear(trace)
    if own or stray:
        print(f"  Slime Puddle on it: {kilo(own)} from the puddle it was eating, {kilo(stray)} from other puddles "
              f"or while not eating")
    eats = eat_energies(trace)
    if eats:
        full = sum(1 for energy in eats if energy + EAT_ENERGY > FULL_ENERGY)
        print(f"  {len(eats)} Eat Ooze cast(s), {full} at over {FULL_ENERGY - EAT_ENERGY} energy, its gain overflowing")
    rides = ride_rows(trace)
    if rides:
        print(f"  {len(rides)} ride(s): first and last snapshot, peak and last energy, how it ended; holding a spit\n"
              f"  marks an exit with {SPIT_ENERGY}+ energy and no cloud spat in its last 20 s, and a tank dying up to\n"
              f"  {EXIT_DEATH_MS / 1000:.0f} s before an exit is named, with its rise when it stood up within "
              f"{RISE_MS / 1000:.0f} s")
        for ride in rides:
            held = ", holding a spit" if ride["end"] == "exit" and ride["last"] >= SPIT_ENERGY \
                and not ride["slowed"] else ""
            if ride.get("after"):
                tank, rise = ride["after"]
                held += f", at {trace.name(tank)}'s death" + (f", back in {rise / 1000:.1f} s" if rise is not None
                                                              else "")
            print(f"    {clock(ride['start']):>9}  {clock(ride['stop']):>9}  peak {ride['peak']:>3.0f}  "
                  f"last {ride['last']:>3.0f}  {ride['end']}{held}")
    spits = spit_rows(trace)
    if not spits:
        print("  no Regurgitated Ooze cast")
        return
    print(f"  {len(spits)} Regurgitated Ooze cast(s), each with the chase its cloud was on; cancelled marks an exit\n"
          f"  before the missile ({SPIT_SPEED:.0f} yd/s) landed, since dismissing the abomination cancels it")
    cut = cancelled_spits(trace)
    for when, target, chase in spits:
        if target not in trace.entries or trace.entries[target] != GAS_CLOUD:
            shown = "-"
        elif chase is None:
            shown = "no victim"
        else:
            shown = f"chasing {trace.name(chase[0])} at {chase[1]} stacks"
        if when in cut:
            shown += f", cancelled by the exit {cut[when] / 1000:.1f} s later"
        print(f"    {clock(when):>9}  {trace.name(target)}  {shown}")


def cancelled_spits(trace: Trace) -> dict[int, int]:
    at = rows_before(trace)
    exits = sorted(rec["t"] for rec in notes(trace, "pp.abom") if str(rec.get("txt", "")) == "exit")
    cut = {}
    for rec in trace.of("cast"):
        if rec.get("sp") not in REGURGITATED_OOZE:
            continue
        seen = at(rec["t"])
        caster, target = seen.get(rec.get("s")), seen.get(rec.get("tgt"))
        after = next((when - rec["t"] for when in exits if when >= rec["t"]), None)
        if not caster or not target or after is None:
            continue
        flight = max(MISSILE_MIN_YD, math.dist(caster[1:4], target[1:4])) / SPIT_SPEED * 1000
        if after < flight:
            cut[rec["t"]] = after
    return cut


def bloat_at(trace: Trace, cloud: int, when: int) -> tuple[int, int] | None:
    held: dict[int, int] = {}
    for rec in trace.of("aura"):
        if rec["t"] > when:
            break
        if rec.get("sp") not in GASEOUS_BLOAT or rec.get("s") != cloud:
            continue
        if rec.get("r"):
            held.pop(rec["d"], None)
        else:
            held[rec["d"]] = rec.get("st") or 1
    return next(iter(held.items()), None)


def spit_rows(trace: Trace) -> list[tuple[int, int, tuple[int, int] | None]]:
    return [(rec["t"], rec.get("tgt", 0), bloat_at(trace, rec.get("tgt", 0), rec["t"]))
            for rec in trace.of("cast") if rec.get("sp") in REGURGITATED_OOZE]


def tank_rises(trace: Trace) -> list[tuple[int, int, int | None]]:
    tanks = {guid for guid in roster_guids(trace) if trace.role(guid) == "tank"}
    health = collections.defaultdict(list)
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if row[0] in tanks and len(row) > HEALTH:
                health[row[0]].append((rec["t"], row[HEALTH]))
    rises = []
    for rec in trace.of("death"):
        if rec["g"] not in tanks:
            continue
        back = next((when for when, hp in health[rec["g"]] if rec["t"] < when <= rec["t"] + RISE_MS and hp > 0), None)
        rises.append((rec["t"], rec["g"], back - rec["t"] if back is not None else None))
    return rises


def ride_rows(trace: Trace) -> list[dict]:
    seen: dict[int, dict] = {}
    last_snap = 0
    for rec in trace.of("snap"):
        if rec["t"] < 0:
            continue
        last_snap = rec["t"]
        for row in rec.get("u", []):
            if trace.entries.get(row[0]) not in ABOMINATIONS or len(row) <= 13 or row[12] != ENERGY:
                continue
            ride = seen.setdefault(row[0], {"start": rec["t"], "peak": 0.0})
            ride.update(stop=rec["t"], last=row[13], peak=max(ride["peak"], row[13]))
    third = next((start for value, start, _ in icc.phase_steps(trace) if value == "3"), None)
    dead = {rec["g"] for rec in trace.of("death")}
    exits = [rec["t"] for rec in notes(trace, "pp.abom") if str(rec.get("txt", "")) == "exit"]
    spits = [when for when, target, _ in spit_rows(trace) if trace.entries.get(target) == GAS_CLOUD]
    rises = tank_rises(trace)
    rides = []
    for guid, ride in sorted(seen.items(), key=lambda item: item[1]["start"]):
        stop = ride["stop"]
        left = next((when for when in exits if stop - EXIT_MS <= when <= stop + BURST_MS), None)
        if guid in dead:
            ride["end"] = "died"
        elif left is not None:
            ride["end"] = "exit"
            ride["after"] = next(((tank, rise) for when, tank, rise in reversed(rises)
                                  if left - EXIT_DEATH_MS <= when <= left + BURST_MS), None)
        elif third is not None and stop >= third:
            ride["end"] = "phase 3"
        elif stop == last_snap:
            ride["end"] = "pull end"
        else:
            ride["end"] = "lost"
        ride["slowed"] = any(stop - SLOW_MS <= when <= stop for when in spits)
        rides.append(ride)
    return rides


def kite_turns(walks: list[dict], rows, kiter: int, start: int, stop: int) -> int:
    turns = 0
    last = None
    for rec in walks:
        if rec["g"] != kiter or not start <= rec["t"] <= stop:
            continue
        here = rows(rec["t"]).get(kiter)
        if here is None:
            continue
        dx, dy = rec["x"] - here[1], rec["y"] - here[2]
        length = math.hypot(dx, dy)
        if length < 0.1:
            continue
        heading = (dx / length, dy / length)
        if last is not None and heading[0] * last[0] + heading[1] * last[1] < 0:
            turns += 1
        last = heading
    return turns


def heal_reach(stamps: list[dict], healers: list[int], kiter: int, start: int, stop: int) -> float | None:
    near = total = 0
    for rec in stamps[bisect.bisect_left(stamps, start, key=lambda stamp: stamp["t"]):]:
        if rec["t"] > stop:
            break
        seen = {row[0]: row for row in rec.get("u", []) if len(row) > HEALTH}
        me = seen.get(kiter)
        alive = [seen[guid] for guid in healers if guid != kiter and guid in seen and seen[guid][HEALTH] > 0]
        if me is None or me[HEALTH] <= 0 or not alive:
            continue
        total += 1
        near += sum(math.dist(row[1:3], me[1:3]) <= HEAL_DISTANCE for row in alive) >= min(KITER_HEALERS, len(alive))
    return near / total if total else None


def chase_rows(trace: Trace) -> list[dict]:
    rows = rows_before(trace)
    spits = spit_rows(trace)
    stamps = [rec for rec in trace.of("snap") if rec["t"] >= 0]
    healers = [guid for guid in roster_guids(trace) if trace.role(guid) == "heal"]
    catches = [burst for burst in burst_rows(trace) if burst["spell"] in EXPUNGED_GAS]
    walks = [rec for rec in trace.of("move") if rec.get("by") == KITE_WALK and rec.get("ok")]
    firsts = [(rec["g"], rec["t"], str(rec.get("txt", ""))) for rec in notes(trace, "pp.healfirst")]
    blocks = [(rec["d"], rec["t"]) for rec in trace.of("aura") if rec.get("sp") in ICE_BLOCK and not rec.get("r")]
    chases = []
    for window in aura_windows(trace, GASEOUS_BLOAT):
        kiter, cloud, start, stop = window["victim"], window["source"], window["start"], window["stop"]
        seen = rows(start)
        held = bloat_at(trace, cloud, stop - 1)
        chase = {"start": start, "kiter": kiter, "secs": (stop - start) / 1000, "stacks": held[1] if held else 0,
                 "turns": kite_turns(walks, rows, kiter, start, stop),
                 "first": any(start <= when <= stop and value == str(kiter) for _, when, value in firsts),
                 "iceblock": any(guid == kiter and start <= when <= stop for guid, when in blocks),
                 "gap": math.dist(seen[kiter][1:3], seen[cloud][1:3]) if kiter in seen and cloud in seen else None,
                 "spit": next((when - start for when, target, _ in spits
                               if target == cloud and start - SLOW_MS < when <= stop), None),
                 "energy": next((row[13] for guid, row in seen.items() if trace.entries.get(guid) in ABOMINATIONS
                                 and len(row) > 13 and row[12] == ENERGY), None),
                 "heal": heal_reach(stamps, healers, kiter, start, stop), "reach": None, "killed": 0}
        caught = next((burst for burst in catches
                       if burst["source"] == cloud and abs(burst["when"] - stop) <= BURST_MS), None)
        if caught:
            there = rows(caught["when"])
            chase.update(end="caught", killed=len(caught["killed"]),
                         stacks=caught["on"][1] if caught["on"] else chase["stacks"],
                         reach=math.dist(there[kiter][1:3], there[cloud][1:3])
                         if kiter in there and cloud in there else None)
        elif window["died"]:
            chase["end"] = "died"
        elif stop - start >= SLOW_MS - BURST_MS or chase["stacks"] <= 1:
            chase["end"] = "ran out"
        else:
            chase["end"] = "dropped"
        chases.append(chase)
    return chases


def chase_end(chase: dict) -> str:
    after = f"after {chase['secs']:.1f} s"
    if chase["end"] == "caught":
        reach = f", {chase['reach']:.1f} yd off" if chase["reach"] is not None else ""
        return f"caught at {chase['stacks']} stacks {after}{reach}, {chase['killed']} died"
    if chase["end"] == "died":
        return f"kiter died at {chase['stacks']} stacks {after}"
    if chase["end"] == "ran out":
        return f"ran out {after}"
    return f"dropped at {chase['stacks']} stacks {after}"


def show_chases(trace: Trace) -> None:
    if refuse(trace, "CHASES"):
        return
    chases = chase_rows(trace)
    if not chases:
        print("  no Gaseous Bloat landed")
        return
    print("  each Gaseous Bloat: the gap to its cloud as it landed, the first spit on that cloud from 20 s before\n"
          "  to the end, the abomination's energy as it landed, how it ended; whether a healer put the kiter\n"
          f"  first, the share of it with {KITER_HEALERS} healers in heal reach and whether the kiter took Ice Block\n")
    for chase in chases:
        label = trace.name(chase["kiter"]) + (" human" if chase["kiter"] in trace.humans else "")
        gap = f"{chase['gap']:.1f} yd" if chase["gap"] is not None else "-"
        spit = f"spit {chase['spit'] / 1000:+.1f} s" if chase["spit"] is not None else "unslowed"
        energy = f"{chase['energy']:.0f}" if chase["energy"] is not None else "-"
        marks = ", healed first" if chase["first"] else ""
        marks += f", {chase['heal']:.0%} in reach" if chase["heal"] is not None else ""
        marks += ", ice block" if chase["iceblock"] else ""
        marks += f", turned back {chase['turns']}" if chase["turns"] else ""
        print(f"    {clock(chase['start']):>9}  {label:<14}  {gap:>7}  {spit:<12}  abom {energy:>3}  "
              f"{chase_end(chase)}{marks}")
    slowed = [chase["end"] == "caught" for chase in chases if chase["spit"] is not None]
    unslowed = [chase["end"] == "caught" for chase in chases if chase["spit"] is None]
    reaches = [chase["reach"] for chase in chases if chase["reach"] is not None]
    reach = f"; gap at the catch median {statistics.median(reaches):.1f} yd" if reaches else ""
    print(f"\n  caught: {sum(unslowed)} of {len(unslowed)} unslowed, {sum(slowed)} of {len(slowed)} slowed{reach}")
    healed = [chase["heal"] for chase in chases if chase["spit"] is not None and chase["heal"] is not None]
    if healed:
        died = [chase["heal"] for chase in chases
                if chase["spit"] is not None and chase["heal"] is not None and chase["end"] == "died"]
        lost = f", {statistics.median(died):.0%} in the {len(died)} the kiter died in" if died else ""
        print(f"  slowed chases with {KITER_HEALERS} healers in reach: median {statistics.median(healed):.0%} of "
              f"{len(healed)}{lost}")
    boxed = [chase["end"] == "caught" for chase in chases if chase["turns"] >= TURNED_MANY]
    if boxed:
        print(f"  turned back {TURNED_MANY}+ times: {len(boxed)}, caught {sum(boxed)}")


def health_cross(trace: Trace, pct: float) -> int | None:
    for rec in trace.of("snap"):
        if rec["t"] < 0:
            continue
        for row in rec.get("u", []):
            if trace.entries.get(row[0]) == PUTRICIDE and len(row) > HEALTH and 0 < row[HEALTH] <= pct:
                return rec["t"]
    return None


def resumed_at(trace: Trace, after: int) -> int | None:
    return next((rec["t"] for rec in trace.of("dmg") if rec["t"] >= after + RESUME_AFTER_MS
                 and rec.get("sp") == MELEE and trace.entries.get(rec.get("s")) == PUTRICIDE), None)


def death_blow(trace: Trace, death: dict) -> str:
    rewind = sorted((row for row in death.get("rewind") or [] if len(row) >= 3), key=lambda row: row[0])
    if not rewind:
        return "no blow recorded"
    name = trace.spell(rewind[-1][2])
    return f"melee from {trace.name(rewind[-1][1])}" if name == "melee" else name


def transition_row(trace: Trace) -> dict | None:
    second = next((start for value, start, _ in icc.phase_steps(trace) if value == "2"), None)
    if second is None:
        return None
    stop = second + TRANSITION_MS
    hold = health_cross(trace, HOLD_PCT)
    rides = ride_rows(trace)
    ride = next((ride for ride in rides if ride["start"] <= second <= ride["stop"]), None)
    energy = next((row[13] for guid, row in rows_before(trace)(second).items()
                   if trace.entries.get(guid) in ABOMINATIONS and len(row) > 13 and row[12] == ENERGY), None)
    return {"hold": hold, "second": second, "resumed": resumed_at(trace, second),
            "held": hold is not None and any(row["start"] <= hold <= row["stop"] for row in rides),
            "ride": ride, "energy": energy if ride else None,
            "ooze_spits": sum(1 for when, target, _ in spit_rows(trace)
                              if when < second and trace.entries.get(target) == VOLATILE_OOZE),
            "chases": [chase for chase in chase_rows(trace) if second <= chase["start"] < stop],
            "deaths": collections.Counter(death_blow(trace, death) for death in combat_deaths(trace)
                                          if second <= death["t"] < stop)}


def chase_tally(chases: list[dict]) -> str:
    return (f"{len(chases)} (caught {sum(chase['end'] == 'caught' for chase in chases)}, "
            f"{sum(chase['killed'] for chase in chases)} died)")


def show_transition(trace: Trace) -> None:
    if refuse(trace, "TRANSITION"):
        return
    row = transition_row(trace)
    if row is None:
        print("  he never reached 80%")
        return
    print(f"  his 80% transition: the ride from his {HOLD_PCT}% to his resuming, the chases and deaths of its first "
          f"{TRANSITION_MS // 1000} s\n")
    resumed = f"resumed {clock(row['resumed'])} ({(row['resumed'] - row['second']) / 1000:.1f} s)" \
        if row["resumed"] is not None else "not resumed by the pull's end"
    print(f"    {HOLD_PCT}% at {clock(row['hold']) if row['hold'] is not None else '-'}, 80% at "
          f"{clock(row['second'])}, {resumed}")
    ride = row["ride"]
    ended = f"energy {row['energy']:.0f} at 80%, ended {clock(ride['stop'])} ({ride['end']})" if ride else "none at 80%"
    print(f"    ride: {'mounted' if row['held'] else 'none'} at {HOLD_PCT}%, {ended}")
    print(f"    ooze spits before 80%: {row['ooze_spits']}")
    slowed = [chase for chase in row["chases"] if chase["spit"] is not None]
    unslowed = [chase for chase in row["chases"] if chase["spit"] is None]
    print(f"    chases: unslowed {chase_tally(unslowed)}, slowed {chase_tally(slowed)}")
    deaths = row["deaths"]
    print(f"    deaths: {sum(deaths.values())}" + (": " + ", ".join(f"{blow} {n}" for blow, n in deaths.most_common())
                                                   if deaths else ""))


def plague_peaks(trace: Trace) -> dict[int, int]:
    """The most Mutated Plague stacks each carrier held."""
    peaks: dict[int, int] = {}
    for row in aura_windows(trace, MUTATED_PLAGUE):
        peaks[row["victim"]] = max(peaks.get(row["victim"], 0), row["stacks"])
    return peaks


def swap_rows(trace: Trace) -> list[tuple[int, int, str]]:
    """`(when, bot, kind)` each time a bot was elected to taunt him."""
    rows = []
    for guid, spans in holder_spans(trace, "pp.swap", icc.pull_end(trace)).items():
        rows += [(start, guid, value) for value, start, _ in spans if value in SWAP_KINDS]
    return sorted(rows)


def share_health(trace: Trace) -> dict[int, tuple[int, int]]:
    """Per would-be sharer, the lowest and highest health share its model predicted after one application."""
    seen: dict[int, list[int]] = collections.defaultdict(list)
    for rec in notes(trace, "pp.sharehp"):
        value = str(rec.get("txt", ""))
        if value.isdigit():
            seen[rec["g"]].append(int(value))
    return {guid: (min(values), max(values)) for guid, values in seen.items()}


def receive_rows(trace: Trace) -> list[tuple[int, int]]:
    """`(when, bot)` each time a receiver started walking onto a carrier that couldn't walk."""
    rows = []
    for guid, spans in holder_spans(trace, "pp.plague", icc.pull_end(trace)).items():
        rows += [(start, guid) for value, start, _ in spans if value == "receive"]
    return sorted(rows)


def show_plague(trace: Trace) -> None:
    if refuse(trace, "PLAGUE"):
        return
    peaks = plague_peaks(trace)
    if peaks:
        ranked = sorted(peaks.items(), key=lambda item: (-item[1], trace.name(item[0])))
        print("  Mutated Plague peak stacks: " + ", ".join(f"{trace.name(guid)} {n}" for guid, n in ranked))
    else:
        print("  no Mutated Plague landed")
    swaps = swap_rows(trace)
    if swaps:
        print(f"  {len(swaps)} swap election(s)")
        for when, guid, kind in swaps:
            print(f"    {clock(when):>9}  {trace.name(guid):<14}  {kind}")
    models = share_health(trace)
    if models:
        shown = ", ".join(f"{trace.name(guid)} {low}-{high}%" + (" (passed over)" if low < SHARE_FLOOR else "")
                          for guid, (low, high) in sorted(models.items(), key=lambda item: trace.name(item[0])))
        print(f"  share health model: {shown}")
    braked = {rec["g"] for rec in notes(trace, "pp.brake") if str(rec.get("txt", "")) not in ("", "0")}
    if braked:
        print("  braked: " + ", ".join(sorted(trace.name(guid) for guid in braked)))
    if not heroic(trace):
        print("  normal mode: no Unbound Plague")
        return
    carriers = aura_windows(trace, UNBOUND_PLAGUE)
    print(f"\n  {len(carriers)} Unbound Plague carrier(s)")
    branches = holder_spans(trace, "pp.plague", icc.pull_end(trace))
    for row in carriers:
        seen = collections.Counter(value for value, start, _ in branches.get(row["victim"], [])
                                   if row["start"] <= start <= row["stop"] and value in PLAGUE_BRANCHES)
        shown = ", ".join(f"{branch} {seen[branch]}" for branch in PLAGUE_BRANCHES if seen[branch]) or "-"
        print(f"    {clock(row['start']):>9}  {clock(row['stop'] - row['start']):>9}  "
              f"{victim_label(trace, row)}  {shown}")
    walks = receive_rows(trace)
    if walks:
        print("  receivers walking in: " + ", ".join(f"{trace.name(guid)}@{clock(when)}" for when, guid in walks))


def dodge_counts(trace: Trace) -> collections.Counter:
    """Dodge outcomes by `<hazard> <branch>`, yards dropped; `hold` rows are a walk already in flight."""
    counts: collections.Counter = collections.Counter()
    for rec in notes(trace, "pp.dodge"):
        words = str(rec.get("txt", "")).split()
        if words and words[0] != "hold":
            counts[" ".join(words[:2])] += 1
    return counts


def show_dodges(trace: Trace) -> None:
    if refuse(trace, "DODGES"):
        return
    counts = dodge_counts(trace)
    if not counts:
        print("  pp.dodge never written")
        return
    for outcome, n in sorted(counts.items(), key=lambda item: (-item[1], item[0])):
        print(f"    {n:>4}  {outcome}")
    per_bot = collections.Counter(rec["g"] for rec in notes(trace, "pp.dodge")
                                  if str(rec.get("txt", "")).split()[:1] not in (["hold"], []))
    print("\n  by bot: " + ", ".join(f"{trace.name(guid)} {n}" for guid, n in per_bot.most_common()))


def short_walk(name: str | None) -> str:
    name = name or "?"
    return name[len(WALK_PREFIX):] if name.startswith(WALK_PREFIX) else name


def refused_walks(trace: Trace) -> list[tuple[int, int, str, str]]:
    last_ok: dict[int, str] = {}
    rows = []
    for rec in trace.of("move"):
        walk = rec.get("by") or ""
        if rec.get("ok"):
            last_ok[rec["g"]] = walk
        elif rec.get("r") == "wait" and walk.startswith(WALK_PREFIX):
            rows.append((rec["t"], rec["g"], walk, last_ok.get(rec["g"], "?")))
    return rows


def stack_starts(trace: Trace) -> list[tuple[dict, int, int]]:
    moves = [rec for rec in trace.of("move") if rec.get("by") == WALK_PREFIX + "stack"]
    rows = []
    for window in aura_windows(trace, ADHESIVE):
        first: dict[int, bool] = {}
        for rec in moves:
            if window["start"] <= rec["t"] <= window["stop"]:
                first.setdefault(rec["g"], bool(rec.get("ok")))
        rows.append((window, len(first), sum(1 for ok in first.values() if not ok)))
    return rows


def show_walks(trace: Trace) -> None:
    if refuse(trace, "WALKS"):
        return
    refused = refused_walks(trace)
    if not refused:
        print("  no encounter walk was refused behind another")
    else:
        print("  encounter walks refused behind another booking, by the walk holding the bot")
        holders: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
        for _, _, walk, holder in refused:
            holders[walk][short_walk(holder)] += 1
        for walk, seen in sorted(holders.items(), key=lambda item: -sum(item[1].values())):
            shown = ", ".join(f"{holder} {n}" for holder, n in seen.most_common())
            print(f"    {short_walk(walk):<12}  {sum(seen.values()):>4}  {shown}")
    starts = [row for row in stack_starts(trace) if row[1]]
    if starts:
        print("\n  stack walks per ooze victim: bots that started one, and how many were first refused")
        for window, walkers, held in starts:
            print(f"    {clock(window['start']):>9}  {trace.name(window['victim'])}  {walkers} walking, {held} held up")


def rows_before(trace: Trace):
    snaps = [(rec["t"], {row[0]: row for row in rec.get("u", []) if len(row) > 2}) for rec in trace.of("snap")]
    times = [when for when, _ in snaps]

    def at(when: int) -> dict:
        index = bisect.bisect_right(times, when) - 1
        return snaps[index][1] if index >= 0 else {}
    return at


def positions_before(trace: Trace):
    """A lookup `(when) -> {guid: (x, y)}` from the last snapshot at or before `when`."""
    rows = rows_before(trace)
    return lambda when: {guid: (row[1], row[2]) for guid, row in rows(when).items()}


def reach_rows(trace: Trace) -> list[tuple[int, int, float, bool]]:
    """`(eruption, stacker, yards, hit)`: each bot that noted standing on an ooze victim before its eruption,
    its distance to the victim in the snapshot before the adhesive landed, and whether the eruption hit it."""
    at = positions_before(trace)
    windows = aura_windows(trace, ADHESIVE)
    rows = []
    for burst in burst_rows(trace):
        if burst["spell"] not in OOZE_ERUPTION or burst["on"] is None:
            continue
        victim = burst["on"][0]
        landed = [row["start"] for row in windows
                  if row["victim"] == victim and row["start"] <= burst["when"] <= row["stop"] + BLOW_MS]
        if not landed:
            continue
        seen = at(landed[-1])
        if victim not in seen:
            continue
        for guid in sorted(stackers(trace, victim, landed[-1], burst["when"])):
            if guid in seen:
                rows.append((burst["when"], guid, math.dist(seen[guid], seen[victim]), guid in burst["hit"]))
    return rows


def reach_band(yards: float) -> str:
    low = 0
    for high in REACH_BANDS:
        if yards < high:
            return f"{low}-{high} yd"
        low = high
    return f"{low}+ yd"


def show_reach(trace: Trace) -> None:
    if refuse(trace, "REACH"):
        return
    rows = reach_rows(trace)
    if not rows:
        print("  no ooze stacker with a position before its victim's adhesive")
        return
    print("  each ooze stacker's distance to the victim as the adhesive landed: how many the eruption hit\n")
    bands: dict[str, list[bool]] = collections.defaultdict(list)
    for _, _, yards, hit in rows:
        bands[reach_band(yards)].append(hit)
    for band in [reach_band(high - 1) for high in REACH_BANDS] + [reach_band(REACH_BANDS[-1])]:
        if band in bands:
            hits = bands[band]
            print(f"    {band:>9}  {sum(hits):>3} of {len(hits):<3} hit  {100 * sum(hits) // len(hits):>3}%")
    eruptions = len({when for when, _, _, _ in rows})
    print(f"\n  median {statistics.median(yards for _, _, yards, _ in rows):.1f} yd over {len(rows)} stacker(s), "
          f"{eruptions} eruption(s)")


def wear_rows(trace: Trace) -> dict:
    roster = roster_guids(trace)
    deaths: dict[int, list[int]] = collections.defaultdict(list)
    for death in combat_deaths(trace):
        deaths[death["g"]].append(death["t"])
    until = min((when for times in deaths.values() for when in times), default=icc.pull_end(trace))
    taken: collections.Counter = collections.Counter()
    healed = 0
    ticks: list[int] = []
    eruption_hp: list[float] = []
    for rec in trace.of("dmg", "heal"):
        if rec.get("d") not in roster:
            continue
        spell = rec.get("sp") or MELEE
        if rec["e"] == "dmg" and spell in OOZE_ERUPTION and "hp" in rec and any(
                0 <= when - rec["t"] <= BLOW_MS for when in deaths.get(rec["d"], ())):
            eruption_hp.append(rec["hp"])
        if not 0 <= rec["t"] < until:
            continue
        if rec["e"] == "heal":
            healed += (rec.get("a") or 0) - (rec.get("oh") or 0)
            continue
        taken[next((name for name, spells in WEAR_SOURCES if spell in spells), "other")] += \
            (rec.get("a") or 0) + (rec.get("ab") or 0)
        if spell in TRANSFORMATION and (not ticks or rec["t"] - ticks[-1] > BURST_MS):
            ticks.append(rec["t"])
    return {"until": until, "taken": taken, "healed": healed, "ticks": ticks, "eruption_hp": eruption_hp}


def show_wear(trace: Trace) -> None:
    if refuse(trace, "WEAR"):
        return
    wear = wear_rows(trace)
    seconds = wear["until"] / 1000
    if seconds <= 0:
        print("  the first death came at the pull")
        return
    total = sum(wear["taken"].values()) or 1
    print(f"  up to the first death at {clock(wear['until'])}: damage the raid took a second, by source\n")
    for name, amount in wear["taken"].most_common():
        print(f"    {name:<22}  {kilo(amount / seconds):>6}  {100 * amount // total:>3}%")
    print(f"    {'healed':<22}  {kilo(wear['healed'] / seconds):>6}")
    print(f"\n  Mutated Transformation ticked {len(wear['ticks']) * TICK_MS / 1000:g} s of {seconds:.0f} s")
    hp = sorted(wear["eruption_hp"])
    if hp:
        print(f"  {len(hp)} eruption death(s), health before the blow: median {statistics.median(hp):.0f}%, "
              f"{hp[0]:.0f}-{hp[-1]:.0f}%")


def repick_windows(trace: Trace, until: int) -> list[tuple[int, int]]:
    lands = sorted(window["start"] for window in aura_windows(trace, ADHESIVE))
    windows = []
    for burst in burst_rows(trace):
        if burst["spell"] not in OOZE_ERUPTION or burst["when"] >= until:
            continue
        landed = next((start for start in lands if start > burst["when"]), None)
        if landed is not None and landed - burst["when"] <= REPICK_MS:
            windows.append((burst["when"], landed))
    return windows


def healer_rows(trace: Trace) -> dict:
    roster = roster_guids(trace)
    healers = [guid for guid in roster if trace.role(guid) == "heal"]
    until = min((death["t"] for death in combat_deaths(trace)), default=icc.pull_end(trace))
    walk_times: dict[int, list[int]] = {guid: [] for guid in healers}
    walk_names: dict[int, list[str]] = {guid: [] for guid in healers}
    for rec in trace.of("move"):
        if rec.get("ok") and rec.get("g") in walk_times:
            walk_times[rec["g"]].append(rec["t"])
            walk_names[rec["g"]].append(short_walk(rec.get("by")))
    stamps: list[int] = []
    states: list[dict[int, tuple[bool, bool]]] = []
    for rec in trace.of("snap"):
        if rec["t"] < 0 or rec["t"] >= until:
            continue
        seen = {row[0]: row for row in rec.get("u", []) if len(row) > MOVING}
        health = [seen[guid][HEALTH] for guid in roster if guid in seen]
        under = bool(health) and statistics.mean(health) < HEAL_BAND
        stamps.append(rec["t"])
        states.append({guid: (under, bool(seen[guid][MOVING])) for guid in healers if guid in seen})
    repicks = repick_windows(trace, until)
    stays = holder_spans(trace, "pp.stay", until)
    rows: dict[tuple[int, bool], dict] = {}
    gap: collections.Counter = collections.Counter()
    for index, when in enumerate(stamps):
        span = (stamps[index + 1] if index + 1 < len(stamps) else until) - when
        inside = any(start <= when < stop for start, stop in repicks)
        for guid, (under, moving) in states[index].items():
            row = rows.setdefault((guid, under), {"ms": {False: 0, True: 0}, "healed": {False: 0, True: 0},
                                                  "walks": collections.Counter()})
            row["ms"][moving] += span
            walk = ""
            if moving:
                at = bisect.bisect_right(walk_times[guid], when) - 1
                walk = walk_names[guid][at] if at >= 0 else "?"
                row["walks"][walk] += span
            if inside:
                gap["all"] += span
                gap["moving"] += span if moving else 0
                gap["stand"] += span if walk == "stand" else 0
                gap["stay"] += span if any(held != "0" and start <= when < stop
                                           for held, start, stop in stays.get(guid, ())) else 0
    for rec in trace.of("heal"):
        guid = rec.get("s")
        if guid not in walk_times or not 0 <= rec["t"] < until:
            continue
        index = bisect.bisect_right(stamps, rec["t"]) - 1
        if index < 0 or guid not in states[index]:
            continue
        under, moving = states[index][guid]
        rows[(guid, under)]["healed"][moving] += (rec.get("a") or 0) - (rec.get("oh") or 0)
    return {"until": until, "rows": rows, "repicks": repicks, "gap": gap}


def holder_reach(trace: Trace) -> dict:
    """Healers' time past heal distance of the player he hits, up to the first tank death or the pull's end, and
    the share of it they spent held by `pp.stay`."""
    roster = roster_guids(trace)
    healers = [guid for guid in roster if trace.role(guid) == "heal"]
    tank_deaths = [death["t"] for death in combat_deaths(trace) if trace.role(death["g"]) == "tank"]
    until = min(tank_deaths, default=icc.pull_end(trace))
    stays = holder_spans(trace, "pp.stay", until)
    stamps = [rec for rec in trace.of("snap") if 0 <= rec["t"] < until]
    out: collections.Counter = collections.Counter()
    for index, rec in enumerate(stamps):
        span = (stamps[index + 1]["t"] if index + 1 < len(stamps) else until) - rec["t"]
        seen = {row[0]: row for row in rec.get("u", []) if len(row) > HEALTH}
        boss = next((row for guid, row in seen.items() if trace.entries.get(guid) == PUTRICIDE and len(row) > TARGET),
                    None)
        holder = seen.get(boss[TARGET]) if boss else None
        if holder is None or boss[TARGET] not in roster:
            continue
        for guid in healers:
            row = seen.get(guid)
            if row is None or row[HEALTH] <= 0 or guid == boss[TARGET]:
                continue
            out["all"] += span
            if math.dist(row[1:3], holder[1:3]) > HEAL_DISTANCE:
                out["out"] += span
                out["stay"] += span if any(held != "0" and start <= rec["t"] < stop
                                           for held, start, stop in stays.get(guid, ())) else 0
    return {"until": until, "tank": bool(tank_deaths), "ms": out}


def per_second(amount: int, ms: int) -> str:
    return kilo(amount * 1000 / ms) if ms else "-"


def show_healers(trace: Trace) -> None:
    if refuse(trace, "HEALERS"):
        return
    data = healer_rows(trace)
    if not data["rows"]:
        print("  no healer in a snapshot before the first death")
        return
    print(f"  up to the first death at {clock(data['until'])}: each healer's time by the raid's mean health, the\n"
          f"  share of it moving and the walks that moved it, its healing a second standing and moving\n")
    for (guid, under), row in sorted(data["rows"].items(), key=lambda item: (trace.name(item[0][0]), not item[0][1])):
        total = row["ms"][False] + row["ms"][True]
        moving = row["ms"][True]
        walks = ", ".join(f"{walk} {100 * ms // moving}%" for walk, ms in row["walks"].most_common(3))
        band = f"under {HEAL_BAND}%" if under else f"{HEAL_BAND}%+"
        print(f"    {trace.name(guid):<14}  raid {band:<9}  {total / 1000:>4.0f} s  "
              f"moving {100 * moving // max(total, 1):>3}%  "
              f"heals {per_second(row['healed'][False], row['ms'][False])} still, "
              f"{per_second(row['healed'][True], moving)} moving  {walks}".rstrip())
    gap = data["gap"]
    if gap["all"]:
        spans = [stop - start for start, stop in data["repicks"]]
        print(f"\n  between an eruption and the next adhesive ({len(spans)}, median "
              f"{statistics.median(spans) / 1000:.1f} s): healers moving {100 * gap['moving'] // gap['all']}%, "
              f"walking back to a slot {100 * gap['stand'] // gap['all']}%, staying {100 * gap['stay'] // gap['all']}%")
    reach = holder_reach(trace)
    ms = reach["ms"]
    if ms["all"]:
        end = "the first tank death" if reach["tank"] else "the pull's end"
        print(f"\n  up to {end} at {clock(reach['until'])}: healers past {HEAL_DISTANCE:g} yd of the player "
              f"he hits {100 * ms['out'] // ms['all']}% of their time, staying {100 * ms['stay'] // max(ms['out'], 1)}% "
              f"of it")


def slot_name(value: str) -> str:
    if not value.isdigit():
        return value
    slot = int(value)
    if slot == 0:
        return "released"
    return f"group {slot}" if slot <= GROUP_SLOTS else f"back {slot}"


def bearing_name(value: str) -> str:
    if not value.isdigit() or value == "0":
        return value
    return f"{(int(value) - 1) * GROUP_STEP_DEG:g}deg"


def show_spread(trace: Trace) -> None:
    if refuse(trace, "SPREAD"):
        return
    end = icc.pull_end(trace)
    spots = [f"{value}@{clock(start)}" for value, start, _ in latch_spans(trace, "pp.spot", end)]
    print("  boss spot: " + (", ".join(spots) if spots else "never written"))
    groups = [f"{bearing_name(value)}@{clock(start)}" for value, start, _ in latch_spans(trace, "pp.group", end)]
    if groups:
        print(f"  group bearing ({len(groups)}): " + ", ".join(groups))
    rings = [f"{'held' if value == '1' else 'released'}@{clock(start)}"
             for value, start, _ in latch_spans(trace, "pp.rings", end)]
    print("  rings: " + (", ".join(rings) if rings else "never written"))
    slots = holder_spans(trace, "pp.slot", end)
    if not slots:
        print("  pp.slot never written")
        return
    print("\n  pp.slot per bot, each slot it held")
    for guid, spans in sorted(slots.items(), key=lambda item: trace.name(item[0])):
        held = ", ".join(f"{slot_name(value)}@{clock(start)}" for value, start, _ in spans)
        print(f"    {trace.name(guid):<14}  {held}")


def p1_p2_end(trace: Trace) -> int:
    return next((start for value, start, _ in icc.phase_steps(trace) if value == "3"), icc.pull_end(trace))


def alive_adds(trace: Trace, when: int) -> list[str]:
    kinds = {VOLATILE_OOZE: "ooze", GAS_CLOUD: "cloud"}
    return sorted({kinds[trace.entries[guid]] for guid, row in rows_before(trace)(when).items()
                   if trace.entries.get(guid) in kinds and len(row) > HEALTH and row[HEALTH] > 0})


def phase_rises(trace: Trace) -> list[tuple[str, int]]:
    rises, top = [], 1
    for value, start, _ in icc.phase_steps(trace):
        if value.isdigit() and int(value) > top:
            rises.append((value, start))
            top = int(value)
    return rises


def guide_gate(trace: Trace) -> tuple[str, str]:
    crossings = [(f"{'80' if value == '2' else '35'}%", start) for value, start in phase_rises(trace)]
    held = sum(stop - start for value, start, stop in latch_spans(trace, "pp.gate", icc.pull_end(trace))
               if value in GATE_HOLDS)
    gate = f"; pp.gate held {held / 1000:.1f} s" if notes(trace, "pp.gate") else "; pp.gate not written"
    if not heroic(trace):
        return "n/a", "normal mode: Tear Gas stuns the adds, no hold" + gate
    if not crossings:
        return "n/a", "he never reached 80%" + gate
    casts = [rec["t"] for rec in trace.of("cast") if rec.get("sp") in UNSTABLE_EXPERIMENT and not rec.get("tr")]
    shown = []
    for label, when in crossings:
        late = alive_adds(trace, when)
        if any(when - GATE_LANDS_MS <= cast <= when for cast in casts):
            late.append("experiment")
        shown.append(f"{label} {' and '.join(late) + ' up' if late else 'clean'}")
    clean = all(item.endswith("clean") for item in shown)
    return ("pass" if clean else "FAIL"), ", ".join(shown) + gate


def guide_ride(trace: Trace) -> tuple[str, str]:
    rides = ride_rows(trace)
    if not rides:
        return "FAIL", "never ridden"
    start, third = min(ride["start"] for ride in rides), p1_p2_end(trace)
    pickups = [rec["t"] for rec in notes(trace, "pp.abom") if str(rec.get("txt", "")) == "exit" and rec["t"] > start]
    stop = min([third, *pickups])
    ridden = sum(max(0, min(ride["stop"], stop) - max(ride["start"], start)) for ride in rides)
    share = 100 * ridden // max(stop - start, 1)
    spits = collections.Counter(trace.entries.get(target) for _, target, _ in spit_rows(trace))
    good = start <= FIRST_RIDE_MS and share >= RIDE_SHARE_PCT
    until = "phase 3" if stop == third else f"the pickup exit at {clock(stop)}"
    return ("pass" if good else "FAIL"), \
        (f"first ride at {clock(start)}, ridden {share}% of the {clock(stop - start)} from it to {until}; "
         f"spits on oozes {spits[VOLATILE_OOZE]}, clouds {spits[GAS_CLOUD]}")


def puddle_births(trace: Trace) -> dict[int, int]:
    born: dict[int, int] = {}
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if trace.entries.get(row[0]) == PUDDLE:
                born.setdefault(row[0], rec["t"])
    return born


def guide_eat_order(trace: Trace) -> tuple[str, str]:
    born = puddle_births(trace)
    at = rows_before(trace)
    eats = newest = 0
    for spans in holder_spans(trace, "pp.abom", icc.pull_end(trace)).values():
        for value, start, _ in spans:
            fields = value.split()
            if len(fields) != 2 or fields[0] != "eat" or not fields[1].isdigit():
                continue
            alive = [born[guid] for guid in at(start) if guid in born]
            eats += 1
            newest += int(fields[1]) in born and born[int(fields[1])] >= max(alive, default=0) - PUDDLE_TWIN_MS
    if not eats:
        return "n/a", "no puddle eaten"
    return ("pass" if newest == eats else "FAIL"), f"{newest} of {eats} eat(s) on the newest, smallest puddle"


def bearing_off_table(victim: tuple[float, float], stacker: tuple[float, float]) -> float | None:
    out = (stacker[0] - victim[0], stacker[1] - victim[1])
    table = (TABLE[0] - victim[0], TABLE[1] - victim[1])
    if math.hypot(*out) < STACK_MIN_YD:
        return None
    turn = math.atan2(out[1], out[0]) - math.atan2(table[1], table[0])
    return abs(math.degrees(math.remainder(turn, 2 * math.pi)))


def guide_stack_side(trace: Trace) -> tuple[str, str]:
    at = positions_before(trace)
    windows = aura_windows(trace, ADHESIVE)
    angles = []
    eruptions = 0
    for burst in burst_rows(trace):
        if burst["spell"] not in OOZE_ERUPTION or burst["on"] is None:
            continue
        victim = burst["on"][0]
        landed = [row["start"] for row in windows
                  if row["victim"] == victim and row["start"] <= burst["when"] <= row["stop"] + BLOW_MS]
        seen = at(burst["when"] - 1)
        if not landed or victim not in seen:
            continue
        eruptions += 1
        for guid in stackers(trace, victim, landed[-1], burst["when"]):
            if guid in seen and math.dist(seen[guid], seen[victim]) <= ERUPTION_YD:
                angle = bearing_off_table(seen[victim], seen[guid])
                if angle is not None:
                    angles.append(angle)
    if not angles:
        return "n/a", "no stacker beside an erupting victim"
    median = statistics.median(angles)
    return ("pass" if median <= STACK_ANGLE_DEG else "FAIL"), \
        f"median {median:.0f} deg off the table side over {len(angles)} stacker(s), {eruptions} eruption(s)"


def guide_green_side(trace: Trace) -> tuple[str, str]:
    stop = p1_p2_end(trace)
    east = total = 0
    ranged: list[float] = []
    for rec in trace.of("snap"):
        if not 0 <= rec["t"] < stop:
            continue
        for row in rec.get("u", []):
            if trace.entries.get(row[0]) == PUTRICIDE:
                total += 1
                east += row[1] >= ROOM_CENTRE[0] + GREEN_SIDE_YD
            elif trace.role(row[0]) in ("ranged", "heal"):
                ranged.append(math.dist(row[1:3], ROOM_CENTRE))
    if not total:
        return "n/a", "no snapshot of him in phases 1-2"
    share = 100 * east // total
    spread = f", the ranged a median {statistics.median(ranged):.0f} yd off the room's middle" if ranged else ""
    return ("pass" if share >= GREEN_SHARE_PCT else "FAIL"), \
        f"{share}% of phases 1-2 at least {GREEN_SIDE_YD:.0f} yd east of the middle{spread}"


def ring_step(before: int, after: int) -> int | None:
    if not (RING_FIRST <= before < RING_FIRST + RING_SPOTS and RING_FIRST <= after < RING_FIRST + RING_SPOTS):
        return None
    return (after - before) % RING_SPOTS


def route_step(before: int, after: int) -> int | None:
    return ring_step(WAIT_RING_BEFORE if before == P3_WAIT_SPOT else before, after)


def guide_route(trace: Trace) -> tuple[str, str]:
    third = next((start for value, start, _ in icc.phase_steps(trace) if value == "3"), None)
    if third is None:
        return "n/a", "no phase 3"
    spots = [int(value) for value, _, stop in latch_spans(trace, "pp.spot", icc.pull_end(trace))
             if stop > third + ROUTE_SLACK_MS and value.isdigit()]
    if not spots:
        return "FAIL", "no spot after phase 3"
    moves = list(zip(spots, spots[1:]))
    ccw = sum(1 for before, after in moves if (route_step(before, after) or 0) in ROUTE_STEPS)
    good = (spots[0] == P3_WAIT_SPOT or route_step(P3_WAIT_SPOT, spots[0]) in ROUTE_STEPS) and ccw == len(moves)
    return ("pass" if good else "FAIL"), \
        f"started on spot {spots[0]}, {ccw} of {len(moves)} move(s) counterclockwise on the 16 yd ring"


def guide_wall_puddle(trace: Trace) -> tuple[str, str]:
    first = next(((rec["t"], [row for row in rec.get("u", []) if trace.entries.get(row[0]) == PUDDLE])
                  for rec in trace.of("snap") if rec["t"] >= 0
                  and any(trace.entries.get(row[0]) == PUDDLE for row in rec.get("u", []))), None)
    if first is None:
        return "n/a", "no puddle seen"
    when, rows = first
    yards = min(math.dist(row[1:3], ROOM_CENTRE) for row in rows)
    draws = sum(1 for rec in notes(trace, "pp.abom") if str(rec.get("txt", "")).startswith("draw "))
    return ("pass" if yards >= WALL_YD else "FAIL"), \
        f"first puddle(s) at {clock(when)}, {yards:.0f} yd off the middle; {draws} reserve draw(s)"


def guide_wall_drag(trace: Trace) -> tuple[str, str]:
    stop = p1_p2_end(trace)
    near = total = 0
    for rec in trace.of("snap"):
        if not 0 <= rec["t"] < stop:
            continue
        for row in rec.get("u", []):
            if trace.entries.get(row[0]) == PUTRICIDE:
                total += 1
                near += math.dist(row[1:3], ROOM_CENTRE) >= WALL_YD
    if not total:
        return "n/a", "no snapshot of him in phases 1-2"
    share = 100 * near // total
    return ("pass" if share >= WALL_SHARE_PCT else "FAIL"), \
        f"{share}% of phases 1-2 at least {WALL_YD:.0f} yd off the middle"


def guide_p3_wait(trace: Trace) -> tuple[str, str]:
    third = next((start for value, start, _ in icc.phase_steps(trace) if value == "3"), None)
    if third is None:
        return "n/a", "no phase 3"
    swing = next((rec["t"] for rec in trace.of("dmg") if rec["t"] >= third and rec.get("sp") == MELEE
                  and trace.entries.get(rec.get("s")) == PUTRICIDE), None)
    if swing is None:
        return "n/a", "no swing of his in phase 3"
    boss = next((row for guid, row in rows_before(trace)(swing).items() if trace.entries.get(guid) == PUTRICIDE),
                None)
    if boss is None:
        return "n/a", "no snapshot of him before his first phase 3 swing"
    yards = math.dist(boss[1:3], TABLE)
    return ("pass" if yards >= P3_WAIT_YD else "FAIL"), \
        f"first phase 3 swing {(swing - third) / 1000:.1f} s after 35%, {yards:.0f} yd from his table"


def guardian_paladins(trace: Trace) -> set[int]:
    givers = {rec.get("s") for rec in trace.of("aura") if rec.get("sp") in DIVINE_GUARDIAN and not rec.get("r")}
    dealt = {rec["g"] for rec in notes(trace, "pp.cover") if str(rec.get("txt", "")) == "2"}
    return bot_class(trace, CLASS_PALADIN) & (givers | dealt)


def sacrifice_ready(paladin: int, when: int, victim: int, seen: dict, casts: list, drivers: list) -> bool:
    row = seen.get(paladin)
    if not row or len(row) <= HEALTH or row[HEALTH] < SACRIFICE_MIN_PCT or victim not in seen:
        return False
    if any(value == str(paladin) and start <= when < stop for value, start, stop in drivers):
        return False
    if any(caster == paladin and when - SACRIFICE_COOLDOWN_MS < at <= when for at, caster in casts):
        return False
    return math.dist(row[1:3], seen[victim][1:3]) <= GUARDIAN_REACH_YD


def guide_eruption_cover(trace: Trace) -> tuple[str, str]:
    eruptions = [burst for burst in burst_rows(trace) if burst["spell"] in OOZE_ERUPTION]
    if not eruptions:
        return "n/a", "no Ooze Eruption"
    paladins = guardian_paladins(trace)
    if not paladins:
        return "n/a", "no paladin bot with Divine Guardian seen"
    guards = aura_windows(trace, DIVINE_GUARDIAN)
    casts = [(rec["t"], rec.get("s")) for rec in trace.of("cast") if rec.get("sp") in DIVINE_SACRIFICE]
    drivers = latch_spans(trace, "pp.driver", icc.pull_end(trace))
    at = rows_before(trace)
    covered = bare = 0
    for burst in eruptions:
        if any(row["start"] <= burst["when"] <= row["stop"] for row in guards):
            covered += 1
            continue
        if burst["on"] is None:
            continue
        seen = at(burst["when"] - 1)
        bare += any(sacrifice_ready(paladin, burst["when"], burst["on"][0], seen, casts, drivers)
                    for paladin in paladins)
    return ("pass" if not bare else "FAIL"), \
        (f"{covered} of {len(eruptions)} eruption(s) under Divine Guardian, {bare} bare with a Divine Sacrifice "
         f"ready within {GUARDIAN_REACH_YD:.0f} yd")


def guide_p3_covers(trace: Trace) -> tuple[str, str]:
    third = next((start for value, start, _ in icc.phase_steps(trace) if value == "3"), None)
    if third is None:
        return "n/a", "no phase 3"
    if not bot_class(trace, CLASS_PALADIN):
        return "n/a", "no paladin bot"
    hot = next((rec["t"] for rec in trace.of("aura") if rec["t"] >= third and rec.get("sp") in MUTATED_PLAGUE
                and not rec.get("r") and (rec.get("st") or 1) >= P3_COVER_STACKS), None)
    if hot is None:
        return "n/a", f"Mutated Plague never reached {P3_COVER_STACKS} stacks"
    casts = [rec.get("sp") for rec in trace.of("cast")
             if rec["t"] >= hot and rec.get("sp") in DIVINE_SACRIFICE + AURA_MASTERY]
    sacrifices = sum(1 for spell in casts if spell in DIVINE_SACRIFICE)
    return ("pass" if casts else "FAIL"), \
        (f"from {P3_COVER_STACKS} stacks at {clock(hot)}: Divine Sacrifice {sacrifices}, "
         f"Aura Mastery {len(casts) - sacrifices}")


def healers_first_on(trace: Trace, windows: list[dict]) -> set[int]:
    return {rec["g"] for rec in notes(trace, "pp.healfirst")
            if any(str(row["victim"]) == str(rec.get("txt", "")) and row["start"] <= rec["t"] <= row["stop"]
                   for row in windows)}


def guide_holder_heal(trace: Trace) -> tuple[str, str]:
    holders = aura_windows(trace, MUTATED_PLAGUE)
    if not holders:
        return "n/a", "no Mutated Plague landed"
    died = sum(1 for row in holders if row["died"])
    healers = healers_first_on(trace, holders)
    return ("pass" if not died else "FAIL"), \
        f"{died} of {len(holders)} holding(s) ended in a death; {len(healers)} healer(s) put a holder first"


def guide_kiter_heal(trace: Trace) -> tuple[str, str]:
    kiters = aura_windows(trace, GASEOUS_BLOAT)
    if not kiters:
        return "n/a", "no Gaseous Bloat landed"
    spits = [(when, target) for when, target, _ in spit_rows(trace)]
    deaths: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("death"):
        deaths[rec["g"]].append(rec["t"])

    def slowed(cloud: int, start: int, stop: int) -> bool:
        return any(target == cloud and start - SLOW_MS < when <= stop for when, target in spits)

    died = unslowed = chased = 0
    for row in kiters:
        chased += slowed(row["source"], row["start"], row["stop"])
        death = next((when for when in deaths.get(row["victim"], ()) if row["start"] <= when <= row["stop"]), None)
        if death is None:
            continue
        if slowed(row["source"], death, death):
            died += 1
        else:
            unslowed += 1
    healers = healers_first_on(trace, kiters)
    return ("pass" if not died else "FAIL"), \
        f"{died} of {chased} slowed bloat(s) ended in the kiter's death, {unslowed} death(s) under an unslowed " \
        f"cloud; {len(healers)} healer(s) put a kiter first"


def guide_slot_healers(trace: Trace) -> tuple[str, str]:
    healers = {guid for guid in roster_guids(trace) if trace.role(guid) == "heal" and guid not in trace.humans}
    if not healers:
        return "n/a", "no healer bot"
    eruptions = [burst for burst in burst_rows(trace) if burst["spell"] in OOZE_ERUPTION and burst["on"]]
    if not eruptions:
        return "n/a", "no Ooze Eruption on a known victim"
    deaths: dict[int, list[int]] = collections.defaultdict(list)
    for death in combat_deaths(trace):
        deaths[death["g"]].append(death["t"])
    short = 0
    for burst in eruptions:
        alive = {guid for guid in healers - {burst["on"][0]}
                 if not any(when < burst["when"] for when in deaths.get(guid, ()))}
        short += len(alive - burst["hit"]) < min(SLOT_HEALERS, len(alive))
    return ("pass" if not short else "FAIL"), \
        f"{len(eruptions) - short} of {len(eruptions)} eruption(s) missed {SLOT_HEALERS} living healer bots"


def guide_abom_puddles(trace: Trace) -> tuple[str, str]:
    own, stray = puddle_wear(trace)
    if not own + stray:
        return "n/a", "no Slime Puddle on the abomination"
    share = 100 * stray // (own + stray)
    return ("pass" if share < STRAY_PUDDLE_PCT else "FAIL"), \
        f"{share}% of its {kilo(own + stray)} Slime Puddle damage from puddles it wasn't eating"


def guide_pets(trace: Trace) -> tuple[str, str]:
    if not bot_class(trace, CLASS_HUNTER) | bot_class(trace, CLASS_WARLOCK):
        return "n/a", "no hunter or warlock bot"
    eruptions = [burst for burst in burst_rows(trace) if burst["spell"] in OOZE_ERUPTION]
    if not eruptions:
        return "n/a", "no Ooze Eruption"
    sent: dict[int, list[int]] = collections.defaultdict(list)
    for rec in notes(trace, "pp.pet"):
        value = str(rec.get("txt", ""))
        if value.isdigit() and value != "0":
            sent[int(value)].append(rec["t"])
    shared = sum(1 for burst in eruptions if any(when <= burst["when"] for when in sent.get(burst["source"], ())))
    share = 100 * shared // len(eruptions)
    return ("pass" if share >= PET_SHARE_PCT else "FAIL"), f"pets sent on {shared} of {len(eruptions)} erupting ooze(s)"


def guide_nitro(trace: Trace) -> tuple[str, str]:
    uses = [(rec["d"], rec["t"]) for rec in trace.of("aura")
            if rec.get("sp") == NITRO and not rec.get("r") and rec.get("d") not in trace.humans]
    if not uses:
        return "n/a", "no Nitro Boosts used"
    walks: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok"):
            walks[rec["g"]].append((rec["t"], short_walk(rec.get("by"))))
    kinds: collections.Counter = collections.Counter()
    for guid, when in uses:
        last = [walk for at, walk in walks.get(guid, ()) if at <= when + NITRO_SLACK_MS]
        kinds[last[-1] if last and last[-1] in NITRO_WALKS else "other"] += 1
    shown = ", ".join(f"{kind} {kinds[kind]}" for kind in (*NITRO_WALKS, "other") if kinds[kind])
    return ("pass" if not kinds["other"] else "FAIL"), f"{len(uses)} use(s): {shown}"


def guide_kites(trace: Trace) -> tuple[str, str]:
    chases = chase_rows(trace)
    if not chases:
        return "n/a", "no Gaseous Bloat landed"
    caught = [chase for chase in chases if chase["end"] == "caught" and chase["stacks"] > KITE_SAFE_STACKS]
    shown = "; ".join(f"{clock(chase['start'])} at {chase['stacks']}, {chase['killed']} died" for chase in caught)
    return ("pass" if not caught else "FAIL"), \
        f"{len(caught)} of {len(chases)} chase(s) caught above {KITE_SAFE_STACKS} stacks" + (f": {shown}" if shown else "")


def guide_soulstone(trace: Trace) -> tuple[str, str]:
    if not heroic(trace):
        return "n/a", "normal mode: no Unbound Plague"
    if not notes(trace, "pp.stoner"):
        return "n/a", "no warlock bot dealt a carrier's soulstone"
    stones = aura_windows(trace, SOULSTONE)
    branches = holder_spans(trace, "pp.plague", icc.pull_end(trace))
    carriers = aura_windows(trace, UNBOUND_PLAGUE)
    stoned = [row for row in carriers if any(stone["victim"] == row["victim"] and stone["start"] <= row["stop"]
                                             and stone["stop"] >= row["start"] for stone in stones)]
    passed = sum(1 for row in stoned if any(value == "pass" and row["start"] <= start <= row["stop"]
                                            for value, start, _ in branches.get(row["victim"], [])))
    died = sum(1 for row in stoned if row["died"])
    return ("pass" if stoned and not passed else "FAIL"), \
        f"{len(stoned)} of {len(carriers)} carrier(s) soulstoned, {passed} passed it on, {died} died"


def bot_class(trace: Trace, cls: int) -> set[int]:
    return {member["g"] for member in trace.header.get("roster", [])
            if member.get("c") == cls and member["g"] not in trace.humans}


def covering(windows: list[dict], guid: int, when: int) -> bool:
    return any(row["victim"] == guid and row["start"] <= when <= row["stop"] for row in windows)


def guide_hand(trace: Trace) -> tuple[str, str]:
    hands = aura_windows(trace, HAND_OF_PROTECTION)
    blocks = aura_windows(trace, HAND_BLOCKS)
    casts = trace.of("cast")
    taunts = [rec for rec in casts if rec.get("sp") in TAUNTS]
    handed = [(rec.get("s"), rec["t"]) for rec in casts if rec.get("sp") in HAND_OF_PROTECTION]
    deaths = [(rec["g"], rec["t"]) for rec in trace.of("death")]
    paladins = bot_class(trace, CLASS_PALADIN)
    shares = covered = bare = 0
    for guid, spans in holder_spans(trace, "pp.swap", icc.pull_end(trace)).items():
        for value, start, stop in spans:
            if value != "share":
                continue
            cast = next((rec["t"] for rec in taunts if rec.get("s") == guid
                         and start <= rec["t"] <= stop + SHARE_TAUNT_SLACK_MS), None)
            if cast is None:
                continue
            shares += 1
            if covering(hands, guid, cast):
                covered += 1
                continue
            free = [paladin for paladin in paladins
                    if not any(dead == paladin and when <= cast for dead, when in deaths)
                    and not any(caster == paladin and cast - HAND_COOLDOWN_MS <= when <= cast
                                for caster, when in handed)]
            bare += bool(free) and not covering(blocks, guid, cast)
    if not shares:
        return "n/a", "no share taunt"
    return ("pass" if not bare else "FAIL"), \
        (f"{covered} of {shares} share taunt(s) under Hand of Protection, {bare} bare while a paladin bot "
         f"had cast none in 5 min")


def guide_feign(trace: Trace) -> tuple[str, str]:
    hunters = bot_class(trace, CLASS_HUNTER)
    feigns = [(rec.get("s"), rec["t"]) for rec in trace.of("cast") if rec.get("sp") in FEIGN_DEATH]
    rooted = [row for row in aura_windows(trace, ADHESIVE) if row["victim"] in hunters]
    if not rooted:
        return "n/a", "no hunter rooted by an ooze"
    feigned = sum(1 for row in rooted if any(guid == row["victim"] and row["start"] <= when <= row["stop"]
                                             for guid, when in feigns))
    blown = [(burst["on"][0], burst["when"]) for burst in burst_rows(trace)
             if burst["spell"] in OOZE_ERUPTION and burst["on"] is not None and burst["on"][0] in hunters
             and any(row["victim"] == burst["on"][0] and row["start"] <= burst["when"] - ROOT_REACT_MS
                     and burst["when"] <= row["stop"] + BURST_MS for row in rooted)]
    bare = sum(1 for hunter, at in blown
               if not any(guid == hunter and at - FEIGN_COOLDOWN_MS <= when <= at for guid, when in feigns))
    return ("pass" if not bare else "FAIL"), \
        (f"{feigned} of {len(rooted)} rooted hunter(s) feigned; {len(blown)} eruption(s) on a hunter, "
         f"{bare} with no Feign Death in the 30 s before")


def guide_blink(trace: Trace) -> tuple[str, str]:
    mages = bot_class(trace, CLASS_MAGE)
    rooted = [row for row in aura_windows(trace, ADHESIVE)
              if row["victim"] in mages | bot_class(trace, CLASS_WARLOCK)]
    if not rooted:
        return "n/a", "no mage or warlock bot rooted by an ooze"
    casts = [(rec.get("s"), rec["t"], rec.get("sp")) for rec in trace.of("cast")
             if rec.get("sp") in BLINK + CIRCLE_TELEPORT]
    at = positions_before(trace)
    moved = far = stayed = 0
    for row in rooted:
        victim, start, stop = row["victim"], row["start"], row["stop"]
        moved += any(guid == victim and start <= when <= stop for guid, when, _ in casts)
        seen = at(start)
        group = [seen[guid] for guid in stackers(trace, victim, start, stop) if guid in seen]
        if victim not in mages or victim not in seen or not group or stop - start < ROOT_REACT_MS:
            continue
        centre = (statistics.fmean(x for x, _ in group), statistics.fmean(y for _, y in group))
        if math.dist(seen[victim], centre) <= BLINK_RANGE_YD:
            continue
        far += 1
        stayed += not any(guid == victim and spell in BLINK and start - BLINK_COOLDOWN_MS <= when <= stop
                          for guid, when, spell in casts)
    return ("pass" if not stayed else "FAIL"), \
        (f"{moved} of {len(rooted)} rooted mage or warlock bot(s) blinked or teleported; {far} mage(s) "
         f"over {BLINK_RANGE_YD} yd from their stack, {stayed} with Blink free stayed")


def guide_receivers(trace: Trace) -> tuple[str, str]:
    if not heroic(trace):
        return "n/a", "normal mode: no Unbound Plague"
    picks = [int(value) for spans in holder_spans(trace, "pp.receiver", icc.pull_end(trace)).values()
             for value, _, _ in spans if value.isdigit() and value != "0"]
    if not picks:
        return "n/a", "no receiver elected"
    roles = collections.Counter(trace.role(guid) for guid in picks)
    back = roles["ranged"] + roles["heal"]
    share = 100 * back // len(picks)
    shown = ", ".join(f"{role} {n}" for role, n in sorted(roles.items()))
    return ("pass" if share >= RECEIVER_SHARE_PCT else "FAIL"), f"{share}% healers or ranged of {len(picks)}: {shown}"


GUIDE = (
    ("no add at a transition", "no ooze, cloud or experiment cast in the 8.5 s before 80% and 35%", guide_gate),
    ("abomination rides",
     f"first ride by {FIRST_RIDE_MS // 1000} s, then {RIDE_SHARE_PCT}%+ to phase 3 or a pickup exit", guide_ride),
    ("gas cloud kited", f"no cloud catches its kiter above {KITE_SAFE_STACKS} stacks", guide_kites),
    ("kiters healed", "no kiter of a slowed cloud dies", guide_kiter_heal),
    ("abomination out of puddles", f"under {STRAY_PUDDLE_PCT}% of its puddle damage from one it isn't eating",
     guide_abom_puddles),
    ("first puddles at a wall", f"the first puddles {WALL_YD:.0f}+ yd off the middle", guide_wall_puddle),
    ("smallest puddle first", "each eat on the newest puddle alive", guide_eat_order),
    ("ooze stack on the table side", f"median under {STACK_ANGLE_DEG} deg off the table side", guide_stack_side),
    ("healers off the ooze stack", f"each eruption misses {SLOT_HEALERS} living healer bots", guide_slot_healers),
    ("tanked on the green side", f"{GREEN_SHARE_PCT}%+ of phases 1-2 east of the middle", guide_green_side),
    ("dragged along the walls", f"{WALL_SHARE_PCT}%+ of phases 1-2 {WALL_YD:.0f}+ yd off the middle",
     guide_wall_drag),
    ("phase 3 far from the table", f"his first phase 3 swing {P3_WAIT_YD:.0f}+ yd from his table", guide_p3_wait),
    ("phase 3 counterclockwise", "starts opposite his table, every move counterclockwise", guide_route),
    ("Divine Sacrifice on eruptions",
     f"no eruption bare while a Divine Guardian paladin bot within {GUARDIAN_REACH_YD:.0f} yd had it ready",
     guide_eruption_cover),
    ("phase 3 covers in turn", f"a cover cast once his plague reaches {P3_COVER_STACKS} stacks", guide_p3_covers),
    ("plague holders healed", "no Mutated Plague holding ends in a death", guide_holder_heal),
    ("pets share the eruption", f"pets sent on {PET_SHARE_PCT}%+ of erupting oozes", guide_pets),
    ("Nitro on kites", "every Nitro Boosts use on a kite", guide_nitro),
    ("Hand of Protection on shares", "no share taunt bare while a paladin bot's hand was free", guide_hand),
    ("Feign Death off an ooze", "no eruption on a hunter with Feign Death free", guide_feign),
    ("Blink toward the stack", f"no rooted mage bot over {BLINK_RANGE_YD} yd off its stack keeps Blink free",
     guide_blink),
    ("plague to the ranged", f"{RECEIVER_SHARE_PCT}%+ of receivers healers or ranged", guide_receivers),
    ("soulstoned plague", "no soulstoned Unbound Plague carrier passes it on", guide_soulstone),
)


def guide_rows(trace: Trace) -> list[tuple[str, str, str, str]]:
    return [(name, rule, *measure(trace)) for name, rule, measure in GUIDE]


def show_guide(trace: Trace) -> None:
    if refuse(trace, "GUIDE"):
        return
    print("  each guide tactic: pass or FAIL against its rule [in brackets], then what the pull measured\n")
    for name, rule, verdict, measured in guide_rows(trace):
        print(f"    {name:<29} {verdict:<4}  [{rule}] {measured}")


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


SECTIONS = (
    ("phases", "pp.phase, 1 to 3", show_phases),
    ("bursts", "each Ooze Eruption and Expunged Gas: players hit, deaths, per-hit damage", show_bursts),
    ("adds", "Volatile Ooze victims and stacks, Gas Cloud bloats and kites", show_adds),
    ("abom", "the abomination's driver, duty, Slime Puddle damage on it, rides with the tank death an exit "
             "followed, and each Regurgitated Ooze cast, cancelled or not", show_abom),
    ("chases", "each Gaseous Bloat: the gap to its cloud, the slow, the abomination's energy, the end, heals "
               "first, Ice Block, the kite legs turned back", show_chases),
    ("transition", "his phase 2 transition: the ride from his 85 percent to his resuming, its first 50 s of chases "
                   "and deaths", show_transition),
    ("plague", "Mutated Plague stacks and swaps, heroic Unbound Plague", show_plague),
    ("dodges", "each dodge by hazard and how it went", show_dodges),
    ("walks", "encounter walks refused behind another, stackers held up", show_walks),
    ("reach", "ooze stackers by distance to the victim at the adhesive, and who the eruption hit", show_reach),
    ("wear", "up to the first death: damage taken by source, healing, Transformation uptime; "
             "eruption deaths' health", show_wear),
    ("healers", "up to the first death: each healer's time moving by the raid's health, the walks, its healing "
                "still and moving", show_healers),
    ("spread", "the boss spot, the group's bearing, the slots' hold and each bot's slot", show_spread),
    ("guide", "one line per video guide tactic, pass or fail against its rule", show_guide),
    ("cheats", "this encounter's cheat uses", show_cheats),
)
SUMMARY = ("wear", "bursts")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

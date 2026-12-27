#!/usr/bin/env python3
"""Read a Valithria Dreamwalker pull from a RaidObs trace: portal waves, Dream State, healers, adds, zombies.

    valithria_dreamwalker.py <file>            every section
    valithria_dreamwalker.py <file> --health   her health: start, when she first reached each tenth, peak, last
    valithria_dreamwalker.py <file> --chase    each zombie: time at a player's run speed, snares, kills
    valithria_dreamwalker.py <file> --tanks    each tank's death: its yards from her and the raid healer, the healing it took
    valithria_dreamwalker.py <file> --nightmares  each Twisted Nightmares death: in or out of Dream State, cause, stacks, healing
    valithria_dreamwalker.py <file> --stacks   portal healers by their stacks: Twisted Nightmares against healing, casts on her
    valithria_dreamwalker.py <file> --waves    each portal wave, its claims and who went through
    valithria_dreamwalker.py <file> --dream    each Dream State window, the flight rules and the shared cloud
    valithria_dreamwalker.py <file> --vigor    each Dream State window: stacks in and out, clouds reaching the bot, flight rules
    valithria_dreamwalker.py <file> --lapses   each stack lapse: in or out of Dream State, the dream before's last cloud and heals
    valithria_dreamwalker.py <file> --heal     which healers heal the raid and which take portals
    valithria_dreamwalker.py <file> --mana     each healer's casts on her, when it ran dry, and the Innervates
    valithria_dreamwalker.py <file> --adds     resolver tiers per bot, damage dealers' time on each, abominations' tanks
    valithria_dreamwalker.py <file> --abominations  each abomination melee death and the tank holding it; where each settled
    valithria_dreamwalker.py <file> --spray    Gut Spray hits on its target and bystanders, its kills, spray dodges
    valithria_dreamwalker.py <file> --suppressers  per minute, suppressers alive and channelling on her; their meets and first casts
    valithria_dreamwalker.py <file> --lives    per add kind, its life, melee kills, the killers' age, targeting, adds ahead
    valithria_dreamwalker.py <file> --zombies  kites, snares, kicks, freedom, dodges and void steps per bot
    valithria_dreamwalker.py <file> --push     the push window, lust, Guardian Spirit and Beacon of Light
    valithria_dreamwalker.py <file> --nitro    each Nitro Boosts use: the kite and chasing zombie then, zombie kills
    valithria_dreamwalker.py <file> --bursts   each Acid Burst cast: its kick, the players it hit, the kickers in reach
    valithria_dreamwalker.py <file> --novas    each suppresser half-wave: its Frost Nova post and why none reached them
    valithria_dreamwalker.py <file> --traps    bot Frost Traps, trap walks, kite slows; each half-wave and its slicked suppressers
    valithria_dreamwalker.py <file> --defensives  tank buttons and calls to a human tank
    valithria_dreamwalker.py <file> --cheats   cheat uses in this pull
    valithria_dreamwalker.py <file> --guide    each guide tactic: its measured value, pass or fail
    valithria_dreamwalker.py <file> --backouts the figures rounds 21 and 22 are judged by, each with its limit
    valithria_dreamwalker.py --window [--traces <folder>] [--jobs <n>] <report>...  the same figures pooled over the
                                               pulls of each window report, pass or fail, and the --guide fails

Valithria has no boss phase, so the portal waves stand in for one. What the generic views miss here:

- **She is friendly, so no snapshot holds her health.** `vd.health` is her health floored to 5%, a
  raid-wide latch from the scan; `--health` says how far the healing got before the adds won, and
  `pull_progress` gives the runner its peak.
- **Zombie speed is read off snapshots.** No aura on a creature reaches a trace, so `--chase` times
  each Blistering Zombie at 7 yd/s or more (a running player's speed) from consecutive samples: heroic
  ones run 8 unslowed, normal ones 5. Snares are the Chains of Ice, Concussive Shot and Frost Shock
  casts at it.
- **Portals are friendly, so no snapshot holds them.** `vd.wave` is per bot healer: `pre` while the
  pre-effects show their 15 s visual, `open` while a real portal stands (10 s, or until clicked),
  `none` otherwise. A wave starts at the first healer to note it.
- **Dream State is the `aura` stream**, spell 70766 for 20 s, so no probe repeats it. A bot inside is
  phased away from the adds, and from everyone outside. `vd.dream` is the flight rule per bot:
  `refresh` (its nearest cloud), `gather` (onto the group's leader, older builds only), `cloud` (the
  shared one), `human` (onto a player in Dream State), `wait` (9 yd off a cloud another dreamer holds for
  its carry, while its own stacks won't carry and no shared cloud is left), `hover`, `descend` (the last
  3.5 s, straight down), `arc` (the same to its own place 20 yd from her), `land` (still in the air after
  it), `none`; a heroic bot at the stack cap (`STACK_CAP`, 30; 25 up to build 72e8bfe59) or more flies
  `clear` (low under the shared cloud's bearing), `approach` (12 yd off the cloud it will take, from
  10 s left) and `carry` (into it, from 7 s left, or `join` from 8.5 s while another dreamer is within
  8 yd of it) instead, plus `refresh`. `vd.cloud` is written by the bot that moves the shared cloud:
  `cloud` and the unit, or `none`. `--vigor` counts a stack gain inside a window (plus 1.5 s) as a
  cloud reaching the bot; Aura Mastery 31821 is a `cast` row.
- **`vd.nova` is a bot mage's suppresser post**: `walk` to its spot 28-40 yd out on its half's lead
  suppresser's bearing, `post` there, `cast` its Frost Nova, `blocked` (every spot in a hazard), `none`.
  A Frost Nova row has no target, so `--guide` takes the suppressers within 11 yd of the caster in the
  nearest snapshot as reached, and scores only those first sampled while a bot mage of their half
  lived. `--novas` groups a half's suppressers first sampled within 4 s as a wave and names why none
  was reached: the mage died, `spent before` (its own Frost Nova in the 25 s before, the cooldown),
  `missed`, `blocked`, `late` (still walking), `never posted`.
- **`vd.trap` is a bot hunter's Frost Trap duty** on a suppresser pack walking in: `walk` to 28 yd (25
  past a hazard) out on the pack lead's bearing, `cast`, `blocked`, `none`. Frost Trap 13809 is a
  `cast` row; its slick 13810 is a hazard row, so `--traps` and `--guide` take a suppresser sampled
  alive inside one as slicked. `vd.kiteslow` is a kiter's own slow on its zombie: `disengage`, the
  snare spell, `frost trap`, `none`.
- **`vd.pet` is the hunter whose pet stands in her**: `park` and the pet, `none`. Paladins' Holy Lights
  on the pet are `cast` rows aimed at it.
- **Nitro Boosts 55004 is a `cast` row**; `--nitro` reads the chasing zombie's yards and speed off the
  nearest snapshot within 1 s.
- **Acid Burst is the zombie's 750 ms `cast` row** (70744, 71733, 72017, 72018) at 1 health. `vd.burstkick`
  is a bot mage's or shaman's kick on it, `counterspell` or `wind shear`, else `none`; the kick is a bot
  `cast` row aimed at the zombie within 1 s of the cast's start. No cooldown reaches a trace, so `--bursts`
  takes a kick as ready 24 s (Counterspell) or 6 s (Wind Shear) after its caster's last, and counts a
  kicker in reach within the kick's range plus 2 yd in the nearest snapshot.
- **Twisted Nightmares 71940 is heroic's DoT**, 200 nature a stack a second, its stacks those of 71941, so
  `--nightmares` takes a death as its when the last damaging hit before it was 71940, and names a cause:
  `hit` (other damage 40% or more of its last 5 s), `dream`, `exit` (within 5 s of leaving it), `kite` (3 s
  or more of its last 10 s on a `vd.kite` leg), `out`. `--stacks` bands portal-duty bots' live time by
  their stacks, sampled every 250 ms. `vd.lowheal` is a bot
  healer's dreamer pick: `dream` or `out` and the player it heals before her or the flight, `dire` and
  a dreamer under 25% or 2 s of the DoT it cast-heals before its stacks carry, `fly` and the player it
  heals with instants only while its stacks still need a later cloud, `descent` and the player it heals
  in the last 3.5 s without stopping the descent, `hold` while its own heal on a low dreamer is casting
  in Dream State, `kite` and itself while it kites a zombie under 50% or 4 s of the DoT, healing itself
  with instants, `none`. `--lapses` reads each stack lapse against the dream before it: its last cloud
  and its time on dreamer heals.
- **`vd.healer` is the split**: `1` heals the raid, `2` takes portals and heals her, `0` released.
  `vd.portalclaim` is a portal healer's claimed pre-effect, `0` once it lapses. The split is made
  before the trace opens; older builds wrote it at its first change only, every carried-over value
  with it, so `--mana` counts that first value from the pull's start. `vd.healer` and `vd.side` are
  restated within 0.5 s of the trace opening.
- **No `heal` row reaches her**: the recorder logs heals between raid members only, so `--mana` counts
  the `cast` rows aimed at her, and its overheal leaves out Beacon of Light's free transfers.
- **`vd.target` is the resolver's pick per tank and damage dealer**: `skull`, `owned` (a tank's own
  abomination), the kind (`skeleton`, `suppresser`, `archmage`, `zombie`, `abomination`, `worm`) or
  `none`. `vd.tank` is the abomination each bot tank holds, `0` once it lapses. `--abominations`
  reads it against each player an abomination's melee killed: its own tank, one a tank held while
  it was off that tank (and whether that tank was kiting a zombie), or one nobody held. Then per abomination
  sampled: its first sample on a tank, and where it settled, the first on a tank after 2 s within 0.5 yd,
  against its place 4.6 yd inside the pillar stand of its half.
- **`vd.side` is each bot tank's and damage dealer's half of the room**: `1` west (+y of her), `2`
  east. An add's half is where it was first sampled. `vd.stand` is a bot tank's walk: `pillar` (to the foot of its
  half's room pillar, 32.3 yd west or 31.3 east of her, once its abomination is on it and within 8 yd),
  and to its half's stand 18 yd from her `hold` (its abomination on it but not that close), `wait` (it
  is coming in or in taunt range), `idle` (no pick), else `none`; and a ranged damage dealer's but a
  hunter's to its door stand in the 10 s before a suppresser wave: `door`, `none`. `--guide`
  scores an abomination's half only when a bot tank of that half was alive and free as it was first
  held. `vd.distract` is `zombie` while a bot hunter is elected to Distracting Shot a zombie off
  someone else, else `none`. No cooldown reaches a trace, so `--guide` takes a hunter's Distracting
  Shot as ready 8 s after its last cast, and scores a zombie sample off a hunter only once a ready,
  unchased bot hunter has stood within 35 yd of it for 1 s.
- **`vd.portalskip` is her health as a portal wave opened at 97% or more**, a raid-wide latch, `0` once
  the wave is gone: the portal healers drop their claims and keep healing her. `--guide` leaves out stack
  lapses between a skip and the bot's next dream.
- **`--backouts` reads the round 21 and 22 changes**, each against the limit it is taken back at. A portal walk's
  yards are its bot's steps since its last dream while its newest order was `icc valithria portal`, a height at a
  dream's end lies between the samples round it. Yards a minute are steps of
  0.25 to 15 yd between snapshots at most 600 ms apart, outside Dream State. A Holy Light on the parked pet
  finished when the casting column stayed set through 85% of its cast time and its caster cast nothing else.
  A worm counts as old after 10 s on tanks. Counts of deaths and channelling take kills only: a wipe piles
  them up at its end.
- **She is never sampled, so `--tanks` measures from her spawn**, (4203.65, 2483.89). Per tank's death it
  names the raid-duty healer alive then (`vd.healer` `1`, its first value standing from the pull's
  start, no death since the duty began, so a revived one counts), else `none`: dead, or the last
  healer left, whom the split puts on portals. Then the yards between the two then and 5 s before, its
  mana, and the effective healing the tank took in its last 15 s by the healer's duty, everything else
  as `other`.
- **Gut Spray is the `aura` stream** (70633, 71283, 72025, 72026). `--spray` takes a hit as aimed when
  the abomination's last snapshot before it targets the player hit, else as a bystander's, and a
  bystander within 2.5 yd of it then as hit in its core (the cone reaches 2 yd at any bearing, plus
  sampling slack).
- **Suppressers are read off snapshots**: no creature death reaches a trace, so `--suppressers` counts
  a row with health as alive and a casting column of Suppression 70588 as channelling on her, and
  takes a suppresser's last sample as its death; it is met at the first sample a damage dealer bot of its
  half (where it was first sampled) targets it. Per `vd.target` suppresser pick it also times the bot's
  switch, apart for picks its `icc valithria target` act refused first (`FAILED`: Attack refuses a target
  out of sight), and counts that action's accepted moves, its walks into sight. Per suppresser
  half-wave (as `--novas` groups them) it takes its half's bot damage dealers alive at its first
  sample, ranged without hunters (who keep no door stand), their yards from her then and their first
  untriggered `cast` aimed at one of its suppressers. `--lives` reads every add
  kind the same way, and takes a bot as on an add while its snapshot target column names it. Its `ahead` counts the kills
  where an add of a kind before the killer's in `KILL_RANK` stood within 50 yd of her spawn in the last
  snapshot before, ignoring the resolver's other filters (zombies ranged only, abominations held).
- **`--guide` scores each guide tactic off snapshots, casts, auras and probes**, one line each with
  its threshold in brackets: `PASS`, `FAIL`, or `n/a` when the pull never tested it. Suppressers on her
  are averaged up to the first tank death, after which the adds cascade through the raid, and bot deaths
  to Twisted Nightmares are counted up to it; a stack lapse counts only on a bot then on portal duty, or
  with no split noted. `stacks per dream` counts on heroic only the dreams left under `STACK_CAP`
  stacks; `stack cap` scores those entered at it on their own. `kill order` takes melee's own half before
  the kind, and for ranged what is in reach (32 yd, 3 more for the add they are on) before the
  kind, skeletons always first; a worm on tanks for over 10 s stands behind suppressers, zombies stand before
  archmages for heroic ranged, and an abomination counts once within 8 yd of the tank it is on.
- **Zombies**: `vd.kite` (`ring ccw`, `ring cw`, `reverse`, `blocked`, `none`) per kiter, `vd.snare`
  (the spell, or `none`) per elected snarer, `vd.interrupt` (`volley` while elected to kick an
  archmage's Frostbolt Volley, `none`), `vd.freedom` (`hand` or `dispel` while elected to free a kiter
  the Volley slowed, `none`), `vd.dodge` (`column`, `burst`, `spray`, `blocked`, `none`) and `vd.void`
  (`step`, `blocked`, `none`) per bot.
- **The push**: `vd.push` is `open` once she is at 80% with no bot healer in Dream State and a healer
  carrying Emerald Vigor, else `closed`, from the first shaman or priest to note each edge. Lust
  (2825/32182), Guardian Spirit 47788 and Beacon of Light 53563 are `cast` rows; `vd.beacon` is `her`
  per paladin healer whose beacon belongs on her (raid duty, any duty on heroic or while a pet is
  parked), else `none`.
- **`vd.defensive` is the tank ladder's pick**, a cast name, `idle` outside a window: the abomination's
  tank under 40%, 50% under Gut Spray. `vd.humancall` is a call to a human tank.
- **Valithria has no cheat site.** Any `cheat` row here is another encounter's code running in her pull.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import dataclasses
import math
import pathlib
import re
import statistics
import sys
from collections.abc import Callable
from concurrent.futures import ProcessPoolExecutor

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import icecrown_citadel as icc  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.paths import LOG_ROOT  # noqa: E402
from raidobs.probes import emitted_keys, holder_spans, latch_spans, resolve_guids, silent_keys  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, first_deaths, notes  # noqa: E402

ENCOUNTER = "valithria-dreamwalker"
REPORT_PULL = re.compile(r"\((\w)\) \|.*?(631_\d+_valithria-dreamwalker_\d+\.ndjson)")
TITLE = "Valithria Dreamwalker"
DREAM_STATE = 70766
NO_CLAIM = "0"
HEALER_DUTIES = {"1": "raid", "2": "portal", "0": "released"}
FLIGHTS = ("refresh", "gather", "cloud", "human", "hover", "wait", "clear", "approach", "carry", "join", "descend",
           "arc", "land", "none")
TIERS = ("skull", "owned", "skeleton", "suppresser", "archmage", "zombie", "abomination", "worm", "none")
KILL_RANK = {"skeleton": 0, "suppresser": 1, "archmage": 3, "zombie": 4, "abomination": 5, "worm": 5}
HEROIC_RANGED_RANK = {**KILL_RANK, "zombie": 3, "archmage": 4}
OLD_WORM_RANK = 2
OLD_WORM_MS = 10000
RANGED_REACH_YD = 32.0
REACH_KEEP_YD = 3.0
ENGAGED_YD = 8.0
ZOMBIE_KEYS = ("vd.kite", "vd.snare", "vd.interrupt", "vd.freedom", "vd.dodge", "vd.void")
PUSH_CASTS = {2825: "Bloodlust", 32182: "Heroism", 47788: "Guardian Spirit", 53563: "Beacon of Light"}
DEFENSIVE = "vd.defensive"
HUMAN_CALL = "vd.humancall"
HEALTH = "vd.health"
HEALTH_MARKS = range(10, 101, 10)
ZOMBIE = 37934
PLAYER_RUN = 7.0
STILL = 0.5
SAMPLE_GAP_MS = 600
SNARE_SPELLS = {45524: "Chains of Ice", 5116: "Concussive Shot", 49236: "Frost Shock"}
VALITHRIA = 36789
INNERVATE = 29166
BEACON_HEALS = {53652, 53654}
SUPPRESSER = 37863
SUPPRESSION = 70588
TARGET_ACTION = "icc valithria target"
PORTAL_ACTION = "icc valithria portal"
WALK_JOBS = {"icc valithria dream": "flies to a cloud"}
FLOOR_Z = 364.87
ALOFT_YD = 3.5
LATE_ENTRY_MS = 3000
LATE_KILL_MS = 310000
ABOMINATION = 37886
ADD_KINDS = {36791: "skeleton", 37863: "suppresser", 37907: "worm", 37868: "archmage", 37934: "zombie",
             ABOMINATION: "abomination"}
DRY_PCT = 5.0
GUT_SPRAY = {70633, 71283, 72025, 72026}
SPRAY_CORE_YD = 2.5
HER_AT = (4203.65, 2483.89)
ADD_REACH = 50.0
SUPPRESSER_REACH = 80.0
TANK_LOOKBACK_MS = 5000
TANK_HEAL_MS = 15000
SUMMARY = ("health", "chase", "tanks", "nightmares")
WEST = 1
EAST = -1
TRACED_SIDES = {"1": WEST, "2": EAST}
PILLAR_YD = {WEST: 32.3, EAST: 31.3}
ABOMINATION_GAP_YD = 4.6
SETTLE_MS = 2000
SETTLE_YD = 0.5
SETTLE_NEAR_YD = 8.0
PORTAL_SKIP = "vd.portalskip"
SKIP_FULL_MS = 30000
PET_CAST_SHARE = 0.85
STEP_YD = (0.25, 15.0)
SLOW_ADD_MS = 15000
RAID_STAND = (HER_AT[0] + 5.0, HER_AT[1])
HEAL_REACH = 40.0
VIGOR = {70873, 71941}
DREAM_GAIN_SLACK_MS = 1500
DEATH_SLACK_MS = 2000
PENANCE = {47540, 53005, 53006, 53007}
DISTRACTING_SHOT = 20736
DISTRACT_RANGE = 35.0
DISTRACT_COOLDOWN_MS = 8000
TAKE_REACT_MS = 1000
TAUNTS = {355, 6795, 49576, 56222, 62124}
AMPLIFY_MAGIC = {1008, 8455, 10169, 10170, 27130, 33946, 43017}
AMPLIFY_BY_MS = 60000
CRUSADER_AURA = 32223
DREAM_AURA_BY_MS = 3000
SUPPRESSER_SNARES = {31935, 32699, 32700, 48826, 48827, 45524, 5116, 49235, 49236}
CLASS_PALADIN = 2
CLASS_HUNTER = 3
CLASS_MAGE = 8
NITRO_USE = 55004
NITRO_CHASE_MS = 1000
NITRO_SAVE_MS = 20000
NITRO_COOLDOWN_MS = 180000
NITRO_CLOSE_YD = 14.0
DREAM_FULL_MS = 19000
ENTRY_LOOK_MS = 27000
ENTRY_SLACK_MS = 600
AURA_MASTERY = 31821
FROST_NOVA = {122, 865, 6131, 10230, 27088, 42917}
NOVA_HIT_YD = 11.0
NOVA_WAVE_MS = 4000
NOVA_LEAD_MS = 1000
NOVA_WINDOW_MS = 15000
NOVA_SPENT_MS = 25000
FROST_TRAP = {13809}
FROST_TRAP_SLICK = 13810
SLICK_YD = 10.0
HOLY_LIGHT = {635, 639, 647, 1026, 1042, 3472, 10328, 10329, 25292, 27135, 27136, 48781, 48782}
TWISTED_NIGHTMARES = 71940
NIGHTMARE_WINDOW_MS = 10000
DEATH_LEAD_MS = 50
CAUSE_WINDOW_MS = 5000
CAUSE_HIT_SHARE = 0.4
CAUSE_EXIT_MS = 5000
CAUSE_KITE_MS = 3000
NIGHTMARE_CAUSES = ("hit", "dream", "exit", "kite", "out")
STACK_BANDS = ((0, "0"), (1, "1-19"), (20, "20-29"), (30, "30-39"), (40, "40+"))
STACK_STEP_MS = 250
STACK_CAP = 30
CAPPED_CLOUDS = 2
PORTAL_DUTY = "2"
CLASS_SHAMAN = 7
ACID_BURST = {70744, 71733, 72017, 72018}
ACID_CAST_MS = 750
KICK_LATE_MS = 250
BURST_HIT_MS = 3000
BURST_KICKS = {2139: (CLASS_MAGE, 30.0, 24000), 57994: (CLASS_SHAMAN, 25.0, 6000)}
BURST_SPELL_NAMES = {2139: "counterspell", 57994: "wind shear"}
KICK_REACH_SLACK = 2.0
BURST_KEY = "vd.burstkick"


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == ENCOUNTER


def refuse(trace: Trace, title: str) -> bool:
    print(title)
    if mine(trace):
        return False
    print(f"  not a {TITLE} pull")
    return True


def show_banner(trace: Trace) -> None:
    icc.show_banner(trace)
    if not icc.is_icc(trace):
        return
    if not mine(trace):
        print(f"  not a {TITLE} pull, every section below reads empty")
        return
    gone = [key for key, _, _ in silent_keys(emitted_keys(trace), ENCOUNTER)]
    print(f"probes absent from this trace: {', '.join(gone)}" if gone else "all vd.* probes present")


def value_counts(trace: Trace, key: str) -> dict[int, collections.Counter]:
    """Per guid: how many spans each value of `key` started."""
    return {guid: collections.Counter(value for value, _, _ in spans)
            for guid, spans in holder_spans(trace, key, icc.pull_end(trace)).items()}


def counted(counts: collections.Counter, order: tuple[str, ...] = ()) -> str:
    keys = [key for key in order if counts[key]] + sorted(key for key in counts if key not in order)
    return ", ".join(f"{key} {counts[key]}" for key in keys) or "-"


def by_name(trace: Trace, rows: dict) -> list:
    return sorted(rows.items(), key=lambda item: trace.name(item[0]))


def health_curve(trace: Trace) -> dict | None:
    spans = [(int(value), start) for value, start, _ in latch_spans(trace, HEALTH, icc.pull_end(trace))
             if value.isdigit()]
    if not spans:
        return None
    top = max(pct for pct, _ in spans)
    reached = []
    for mark in HEALTH_MARKS:
        if mark <= spans[0][0]:
            continue
        when = next((start for pct, start in spans if pct >= mark), None)
        if when is not None:
            reached.append((mark, when))
    return {"start": spans[0], "peak": next(span for span in spans if span[0] == top), "last": spans[-1],
            "reached": reached}


def pull_progress(trace: Trace) -> tuple[float, str] | None:
    curve = health_curve(trace)
    if curve is None:
        return None
    peak = curve["peak"][0]
    return float(100 - peak), f"peak {peak}%"


def show_health(trace: Trace) -> None:
    if refuse(trace, "HEALTH"):
        return
    curve = health_curve(trace)
    if curve is None:
        print(f"  {HEALTH} never written")
        return
    print("  " + "; ".join(f"{label} {pct}% at {clock(when)}" for label, (pct, when) in
                           (("start", curve["start"]), ("peak", curve["peak"]), ("last", curve["last"]))))
    if curve["reached"]:
        print("  first reached " + ", ".join(f"{mark}% {clock(when)}" for mark, when in curve["reached"]))


def chases(trace: Trace) -> list[dict]:
    zombies = {guid for guid, entry in trace.entries.items() if entry == ZOMBIE}
    rows: dict[int, dict] = {}
    seen: dict[int, tuple[int, float, float]] = {}
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if row[0] not in zombies or len(row) < 6 or row[5] <= 0:
                continue
            item = rows.setdefault(row[0], {"guid": row[0], "first": rec["t"], "moving": 0, "fast": 0,
                                            "snares": 0, "kills": []})
            item["last"] = rec["t"]
            before = seen.get(row[0])
            seen[row[0]] = (rec["t"], row[1], row[2])
            if not before or not 0 < rec["t"] - before[0] <= SAMPLE_GAP_MS:
                continue
            step = rec["t"] - before[0]
            speed = math.hypot(row[1] - before[1], row[2] - before[2]) * 1000 / step
            if speed >= STILL:
                item["moving"] += step
            if speed >= PLAYER_RUN:
                item["fast"] += step
    for rec in trace.of("cast"):
        if rec.get("sp") in SNARE_SPELLS and rec.get("tgt") in rows and not rec.get("tr"):
            rows[rec["tgt"]]["snares"] += 1
    for rec in trace.of("death"):
        if rec.get("killer") in rows:
            rows[rec["killer"]]["kills"].append(rec["g"])
    return sorted(rows.values(), key=lambda row: (row["first"], row["guid"]))


def show_chase(trace: Trace) -> None:
    if refuse(trace, "CHASE"):
        return
    rows = chases(trace)
    if not rows:
        print("  no Blistering Zombie sampled")
        return
    moving = sum(row["moving"] for row in rows)
    fast = sum(row["fast"] for row in rows)
    kills = sum(len(row["kills"]) for row in rows)
    share = f"{fast / moving:.0%}" if moving else "-"
    print(f"  {len(rows)} zombie(s): {share} of their moving time at {PLAYER_RUN:g} yd/s or more, "
          f"{sum(row['snares'] for row in rows)} snare(s), {kills} kill(s)\n")
    print(f"    {'first':>9}  {'last':>9}  moving  fast  snares  killed")
    for row in rows:
        part = f"{row['fast'] / row['moving']:.0%}" if row["moving"] else "-"
        killed = ", ".join(trace.name(guid) for guid in row["kills"]) or "-"
        print(f"    {clock(row['first']):>9}  {clock(row['last']):>9}  {row['moving'] / 1000:5.1f}s  {part:>4}  "
              f"{row['snares']:>6}  {killed}")


def dream_windows(trace: Trace) -> list[dict]:
    """Per Dream State: `bot`, `start`, `stop` (the aura's removal, else the pull's end) and whether the
    bot `died` inside it."""
    end = icc.pull_end(trace)
    open_at: dict[int, int] = {}
    windows = []
    for rec in trace.of("aura"):
        if rec.get("sp") != DREAM_STATE:
            continue
        bot = rec["d"]
        if not rec.get("r"):
            open_at.setdefault(bot, rec["t"])
        elif bot in open_at:
            windows.append((bot, open_at.pop(bot), rec["t"]))
    windows += [(bot, start, end) for bot, start in open_at.items()]

    dead = first_deaths(trace)
    return [{"bot": bot, "start": start, "stop": stop, "died": start <= dead.get(bot, -1) <= stop}
            for bot, start, stop in sorted(windows, key=lambda window: (window[1], window[0]))]


def waves(trace: Trace) -> list[dict]:
    """Per portal wave: `pre` and `open`, when each was first noted (None when never), `stop` at the
    next `none` (else the pull's end), `claims`, the healers that claimed a portal inside it, and
    `dreamers`, the bots that entered Dream State inside it."""
    end = icc.pull_end(trace)
    rows: list[dict] = []
    current: dict | None = None
    for value, start, _ in latch_spans(trace, "vd.wave", end):
        if value == "none":
            if current:
                current["stop"] = start
                rows.append(current)
                current = None
            continue
        if current is None:
            current = {"pre": None, "open": None, "stop": end}
        if value == "pre" and current["pre"] is None and current["open"] is None:
            current["pre"] = start
        elif value == "open" and current["open"] is None:
            current["open"] = start
    if current:
        rows.append(current)

    claims = [rec for rec in notes(trace, "vd.portalclaim") if str(rec.get("txt", "")) != NO_CLAIM]
    dreams = dream_windows(trace)
    for row in rows:
        begin = row["pre"] if row["pre"] is not None else row["open"]
        row["claims"] = sorted({rec["g"] for rec in claims if begin <= rec["t"] <= row["stop"]})
        row["dreamers"] = sorted({window["bot"] for window in dreams if begin <= window["start"] <= row["stop"]})
    return rows


def show_waves(trace: Trace) -> None:
    if refuse(trace, "WAVES"):
        return
    rows = waves(trace)
    if not rows:
        print("  vd.wave never written")
        return
    print(f"  {len(rows)} wave(s); pre and open from the first healer to note each\n")
    print(f"    {'pre':>9}  {'open':>9}  {'end':>9}  claimed / went in")
    for row in rows:
        pre = clock(row["pre"]) if row["pre"] is not None else "-"
        opened = clock(row["open"]) if row["open"] is not None else "-"
        claimed = ", ".join(trace.name(guid) for guid in row["claims"]) or "-"
        went = ", ".join(trace.name(guid) for guid in row["dreamers"]) or "-"
        print(f"    {pre:>9}  {opened:>9}  {clock(row['stop']):>9}  {claimed} / {went}")


def show_dream(trace: Trace) -> None:
    if refuse(trace, "DREAM"):
        return
    rows = dream_windows(trace)
    if not rows:
        print("  nobody entered Dream State")
    else:
        print(f"  {len(rows)} Dream State window(s)\n")
        for row in rows:
            human = " human" if row["bot"] in trace.humans else ""
            died = "  died" if row["died"] else ""
            print(f"    {clock(row['start']):>9}  {clock(row['stop'] - row['start']):>9}  "
                  f"{trace.name(row['bot'])}{human}{died}")
    flights = value_counts(trace, "vd.dream")
    if flights:
        print("\n  vd.dream per bot: spans of each flight rule")
        for guid, counts in by_name(trace, flights):
            print(f"    {trace.name(guid):<14}  {counted(counts, FLIGHTS)}")
    else:
        print("\n  vd.dream never written")
    picks = collections.Counter(str(rec.get("txt", "")).partition(" ")[0] for rec in notes(trace, "vd.cloud"))
    if picks:
        print("\n  vd.cloud: " + ", ".join(f"{rule} {count}" for rule, count in sorted(picks.items())))
    else:
        print("\n  vd.cloud never written")


def stack_history(trace: Trace) -> dict[int, list[tuple[int, int]]]:
    """Per player: `(t, stacks)` at each Emerald Vigor (Twisted Nightmares) change, 0 at a removal."""
    history: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in sorted((rec for rec in trace.of("aura") if rec.get("sp") in VIGOR), key=lambda rec: rec["t"]):
        history[rec["d"]].append((rec["t"], 0 if rec.get("r") else rec.get("st") or 1))
    return history


def dream_gains(trace: Trace) -> list[dict]:
    """Per Dream State window: the stacks at entry and at its end, each gain inside it (`gains`, ms after
    entry: a cloud's burst reaching the bot) and the ms spent in each `vd.dream` flight rule."""
    history = stack_history(trace)
    flights = holder_spans(trace, "vd.dream", icc.pull_end(trace))
    rows = []
    for window in dream_windows(trace):
        marks = history.get(window["bot"], [])
        before = [stacks for when, stacks in marks if when < window["start"]]
        held = before[-1] if before else 0
        entry = held
        gains = []
        for when, stacks in marks:
            if window["start"] <= when <= window["stop"] + DREAM_GAIN_SLACK_MS:
                gains += [when - window["start"]] * max(stacks - held, 0)
                held = stacks
        rules = collections.Counter()
        for value, start, stop in flights.get(window["bot"], []):
            overlap = min(stop, window["stop"]) - max(start, window["start"])
            if overlap > 0:
                rules[value] += overlap
        rows.append({**window, "entry": entry, "exit": held, "gains": gains, "rules": rules})
    return rows


def show_vigor(trace: Trace) -> None:
    if refuse(trace, "VIGOR"):
        return
    rows = dream_gains(trace)
    if not rows:
        print("  nobody entered Dream State")
        return
    gained = [len(row["gains"]) for row in rows if not row["died"]]
    print(f"  {len(rows)} Dream State window(s); clouds reaching a dreamer per window: median "
          f"{median(gained)}, {sum(gained)} in all\n")
    print(f"    {'entered':>9}  {'bot':<14}  {'in':>3}  {'out':>3}  {'got':>3}  "
          f"{'1st':>5}  {'gap':>5}  seconds per flight rule")
    for row in rows:
        gains = row["gains"]
        first = f"{gains[0] / 1000:.1f}" if gains else "-"
        gaps = [later - earlier for earlier, later in zip(gains, gains[1:])]
        gap = f"{median(gaps) / 1000:.1f}" if gaps else "-"
        rules = ", ".join(f"{rule} {row['rules'][rule] / 1000:.1f}" for rule in FLIGHTS if row["rules"][rule])
        died = "  died" if row["died"] else ""
        print(f"    {clock(row['start']):>9}  {trace.name(row['bot']):<14}  {row['entry']:>3}  {row['exit']:>3}  "
              f"{len(gains):>3}  {first:>5}  {gap:>5}  {rules or '-'}{died}")


def stack_lapses(trace: Trace) -> list[dict]:
    """Each lapse `vigor` counts: `when`, `bot`, the `stacks` it lost, whether it fell `inside` Dream State
    and `since`, the ms after entering it, else after leaving the last one; and of the dream before it (the
    last entered, the one it fell in aside): `gain`, the ms from entry to its last cloud, and `heal` and
    `fly`, its ms on `vd.lowheal` dream, dire or hold and on fly. None where there is no such dream or cloud."""
    end = icc.pull_end(trace)
    history = stack_history(trace)
    dreams = dream_gains(trace)
    picks = holder_spans(trace, "vd.lowheal", end)
    rows = []
    for rec in vigor(trace)["lapses"]:
        bot, when = rec["d"], rec["t"]
        mine = [row for row in dreams if row["bot"] == bot and row["start"] <= when]
        inside = bool(mine) and when <= mine[-1]["stop"]
        since = when - (mine[-1]["start"] if inside else mine[-1]["stop"]) if mine else None
        earlier = mine[:-1] if inside else mine
        before = earlier[-1] if earlier else None
        spent = collections.Counter()
        for value, start, stop in picks.get(bot, []) if before else []:
            kind = value.split(" ")[0]
            spent["heal" if kind in ("dream", "dire", "hold") else kind] += max(
                0, min(stop, before["stop"]) - max(start, before["start"]))
        rows.append({"when": when, "bot": bot,
                     "stacks": next((held for at, held in reversed(history.get(bot, [])) if at < when), 0),
                     "inside": inside, "since": since,
                     "gain": before["gains"][-1] if before and before["gains"] else None,
                     "heal": spent["heal"] if before else None, "fly": spent["fly"] if before else None})
    return rows


def show_lapses(trace: Trace) -> None:
    if refuse(trace, "LAPSES"):
        return
    rows = stack_lapses(trace)
    if not rows:
        print("  no stack lapse")
        return
    print(f"  {len(rows)} stack lapse(s) the guide counts: stacks lost, in or out of Dream State, and the dream "
          "before: its last cloud after entry, its seconds on dreamer heals that stop the flight and on "
          "instants while flying\n")
    print(f"    {'when':>9}  {'bot':<14}  stacks  {'dream':<10}  last cloud  heals    fly")

    def seconds(ms: int | None) -> str:
        return "-" if ms is None else f"{ms / 1000:.1f}s"

    for row in rows:
        where = "-" if row["since"] is None else f"{'in' if row['inside'] else 'out'} {row['since'] / 1000:.1f}s"
        print(f"    {clock(row['when']):>9}  {trace.name(row['bot']):<14}  {row['stacks']:>6}  {where:<10}  "
              f"{seconds(row['gain']):>10}  {seconds(row['heal']):>5}  {seconds(row['fly']):>5}")


def show_heal(trace: Trace) -> None:
    if refuse(trace, "HEAL"):
        return
    spans = holder_spans(trace, "vd.healer", icc.pull_end(trace))
    if not spans:
        print("  vd.healer never written")
        return
    print("  vd.healer per bot healer, each change\n")
    for guid, rows in sorted(spans.items(), key=lambda item: trace.name(item[0])):
        changes = ", ".join(f"{HEALER_DUTIES.get(value, value)}@{clock(start)}" for value, start, _ in rows)
        print(f"    {trace.name(guid):<14}  {changes}")


def healer_duties(trace: Trace) -> dict[int, str]:
    duties = {}
    for guid, spans in holder_spans(trace, "vd.healer", icc.pull_end(trace)).items():
        held = collections.Counter()
        for index, (value, start, stop) in enumerate(spans):
            if value != "0":
                held[value] += max(stop, 0) - max(start if index else 0, 0)
        if held:
            duties[guid] = HEALER_DUTIES.get(held.most_common(1)[0][0], "?")
    return duties


def mana_samples(trace: Trace, guids: set[int]) -> dict[int, list[tuple[int, float, float]]]:
    samples: dict[int, list[tuple[int, float, float]]] = collections.defaultdict(list)
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if row[0] in guids and len(row) > 6:
                samples[row[0]].append((rec["t"], row[5], row[6]))
    return samples


def mana_at(samples: list[tuple[int, float, float]], when: int) -> float | None:
    before = [mana for t, _, mana in samples if t <= when]
    return before[-1] if before else None


def mana_rows(trace: Trace) -> list[dict]:
    her = next((guid for guid, entry in trace.entries.items() if entry == VALITHRIA), None)
    healers = {guid for guid, role in trace.roles.items() if role == "heal"}
    duties = healer_duties(trace)
    samples = mana_samples(trace, healers)
    rows = {guid: {"guid": guid, "duty": duties.get(guid, "-"), "casts": 0, "her": 0, "dry": None, "alive": 0,
                   "under": 0, "innervated": []} for guid in healers}
    for rec in trace.of("cast"):
        row = rows.get(rec.get("s"))
        if row is None or rec.get("tr") or not rec.get("tgt") or rec["t"] < 0:
            continue
        row["casts"] += 1
        row["her"] += rec["tgt"] == her
    for rec in trace.of("cast"):
        if rec.get("sp") == INNERVATE and rec.get("tgt") in rows:
            rows[rec["tgt"]]["innervated"].append((rec["t"], rec["s"]))
    for guid, row in rows.items():
        last = None
        for t, hp, mana in samples.get(guid, []):
            if t < 0:
                continue
            if hp > 0 and mana < DRY_PCT and row["dry"] is None:
                row["dry"] = t
            if last is not None and 0 < t - last[0] <= SAMPLE_GAP_MS and last[1] > 0:
                row["alive"] += t - last[0]
                row["under"] += (t - last[0]) * (last[2] < DRY_PCT)
            last = (t, hp, mana)
    return sorted(rows.values(), key=lambda row: trace.name(row["guid"]))


def innervates(trace: Trace) -> list[tuple[int, int, int | None, float | None]]:
    casts = [rec for rec in trace.of("cast") if rec.get("sp") == INNERVATE]
    samples = mana_samples(trace, {rec.get("tgt") for rec in casts if rec.get("tgt")})
    return [(rec["t"], rec.get("s"), rec.get("tgt"), mana_at(samples.get(rec.get("tgt"), []), rec["t"]))
            for rec in casts]


def overheal_by_duty(trace: Trace) -> dict[str, list[int]]:
    duties = healer_duties(trace)
    totals: dict[str, list[int]] = collections.defaultdict(lambda: [0, 0])
    for rec in trace.of("heal"):
        if rec.get("s") in duties and rec.get("sp") not in BEACON_HEALS:
            totals[duties[rec["s"]]][0] += rec.get("a", 0)
            totals[duties[rec["s"]]][1] += rec.get("oh", 0)
    return dict(totals)


def show_mana(trace: Trace) -> None:
    if refuse(trace, "MANA"):
        return
    rows = mana_rows(trace)
    if not rows:
        print("  no healer in the roster")
        return
    print(f"  per healer: duty, own targeted casts and the share on her, first under {DRY_PCT:g}% mana alive, "
          f"share of its alive time under it\n")
    print(f"    {'healer':<14}  {'duty':<8}  casts   her     dry at   dry  innervated")
    for row in rows:
        her = f"{row['her'] / row['casts']:.0%}" if row["casts"] else "-"
        dry = clock(row["dry"]) if row["dry"] is not None else "-"
        under = f"{row['under'] / row['alive']:.0%}" if row["alive"] else "-"
        taken = ", ".join(f"{trace.name(caster)} {clock(when)}" for when, caster in row["innervated"]) or "-"
        print(f"    {trace.name(row['guid']):<14}  {row['duty']:<8}  {row['casts']:>5}  {her:>4}  {dry:>9}  "
              f"{under:>4}  {taken}")
    casts = innervates(trace)
    if casts:
        print("\n  Innervate")
        for when, caster, target, mana in casts:
            on = trace.name(target) if target else "-"
            at = f", {mana:.0f}% mana" if mana is not None else ""
            print(f"    {clock(when):>9}  {trace.name(caster):<14}  on {on} ({trace.role(target) if target else '-'}{at})")
    else:
        print("\n  no Innervate cast")
    totals = overheal_by_duty(trace)
    if totals:
        print("\n  healing on raid members, Beacon of Light transfers aside: " + ", ".join(
            f"{duty} {amount / 1e6:.1f}M at {over / amount:.0%} overheal" if amount else f"{duty} none"
            for duty, (amount, over) in sorted(totals.items())))


def first_tank_death(trace: Trace) -> int | None:
    return min((when for guid, when in first_deaths(trace).items()
                if trace.role(guid) == "tank" and 0 <= when <= icc.pull_end(trace)), default=None)


def suppressers(trace: Trace, until: int | None = None) -> dict:
    found = {guid for guid, entry in trace.entries.items() if entry == SUPPRESSER}
    sums: dict[int, list[int]] = collections.defaultdict(lambda: [0, 0, 0])
    lives: dict[int, tuple[int, int]] = {}
    for rec in trace.of("snap"):
        if rec["t"] < 0 or (until is not None and rec["t"] > until):
            continue
        alive = channelling = 0
        for row in rec.get("u", []):
            if row[0] not in found or len(row) < 11 or row[5] <= 0:
                continue
            alive += 1
            channelling += row[10] == SUPPRESSION
            lives[row[0]] = (lives.get(row[0], (rec["t"], 0))[0], rec["t"])
        minute = sums[rec["t"] // 60000]
        minute[0] += 1
        minute[1] += alive
        minute[2] += channelling
    total = sum(minute[0] for minute in sums.values())
    return {"minutes": [(minute, alive / samples, channelling / samples)
                        for minute, (samples, alive, channelling) in sorted(sums.items())],
            "lives": [lives[guid] for guid in sorted(lives, key=lambda guid: lives[guid])],
            "channelling": sum(minute[2] for minute in sums.values()) / total if total else None}


def suppresser_meets(trace: Trace) -> list[dict]:
    """Per suppresser sampled alive, by its first live sample (`first`, its half `side` from there): `met`
    and `yards`, the first sample a damage dealer bot of its half targeted it and its yards from her then,
    and `channel` and `hp`, its first sample channelling Suppression and its health then; None when never."""
    dps = {guid for guid, role in trace.roles.items() if role in ("melee", "ranged")} - trace.humans
    sides = bot_sides(trace)
    found: dict[int, dict] = {}
    for when, rows in live_snaps(trace):
        for guid, row in rows.items():
            if trace.entries.get(guid) != SUPPRESSER or not alive(row):
                continue
            entry = found.setdefault(guid, {"first": when, "side": side_of_y(row[2]), "met": None, "yards": None,
                                            "channel": None, "hp": None})
            if entry["met"] is None and any(bot in rows and alive(rows[bot]) and rows[bot][7] == guid and
                                            side_at(sides.get(bot, []), when) == entry["side"] for bot in dps):
                entry["met"], entry["yards"] = when, her_dist(row)
            if entry["channel"] is None and len(row) > 10 and row[10] == SUPPRESSION:
                entry["channel"], entry["hp"] = when, row[5]
    return sorted(found.values(), key=lambda entry: entry["first"])


def suppresser_switches(trace: Trace) -> dict:
    """Per role, bot damage dealers' `vd.target` suppresser picks: `picks`, and `refused` and `clean` with
    the median seconds from the pick to the bot's first snapshot on a suppresser, for picks whose
    `icc valithria target` act FAILED before that and for the rest; `walks`, the action's accepted moves
    (its walk into sight of a suppresser out of it)."""
    end = icc.pull_end(trace)
    dps = {guid: role for guid, role in trace.roles.items()
           if role in ("melee", "ranged") and guid not in trace.humans}
    snaps = live_snaps(trace)
    times = [when for when, _ in snaps]
    failed = collections.defaultdict(list)
    for rec in trace.of("act"):
        if rec.get("a") == TARGET_ACTION and rec.get("vd") == "FAILED":
            failed[rec.get("g")].append(rec["t"])
    rows = {role: {"picks": 0, "refused": [], "clean": []} for role in ("ranged", "melee")}
    for bot, spans in holder_spans(trace, "vd.target", end).items():
        if bot not in dps:
            continue
        for value, start, stop in spans:
            if value != "suppresser":
                continue
            switch = next((when for when, rows_at in snaps[bisect.bisect_left(times, start):]
                           if when < stop and bot in rows_at and
                           trace.entries.get(rows_at[bot][7]) == SUPPRESSER), None)
            if switch is None:
                continue
            row = rows[dps[bot]]
            row["picks"] += 1
            refused = any(start <= when <= switch for when in failed[bot])
            row["refused" if refused else "clean"].append(switch - start)
    walks = sum(1 for rec in trace.of("move") if rec.get("by") == TARGET_ACTION and rec.get("ok"))
    return {"roles": {role: {"picks": row["picks"], "refused": len(row["refused"]),
                             "refused_ms": median(row["refused"]), "clean": len(row["clean"]),
                             "clean_ms": median(row["clean"])} for role, row in rows.items()},
            "walks": walks}


def show_suppressers(trace: Trace) -> None:
    if refuse(trace, "SUPPRESSERS"):
        return
    rows = suppressers(trace)
    if not rows["lives"]:
        print("  no Suppresser sampled")
        return
    end = icc.pull_end(trace)
    gone = [last - first for first, last in rows["lives"] if end - last > SAMPLE_GAP_MS]
    lived = f", a median {clock(sorted(gone)[len(gone) // 2])} from first sample to last" if gone else ""
    print(f"  {len(rows['lives'])} suppresser(s), {len(gone)} gone before the end{lived}; per minute, the mean "
          f"alive and channelling Suppression on her")
    meets = suppresser_meets(trace)
    met = [entry for entry in meets if entry["met"] is not None]
    channelled = [entry for entry in meets if entry["channel"] is not None]
    line = f"  met by a damage dealer of their half: {len(met)} of {len(meets)}"
    if met:
        line += (f", a median {median([(entry['met'] - entry['first']) / 1000 for entry in met]):.1f}s after their "
                 f"first sample, {median([entry['yards'] for entry in met]):.0f} yd from her")
    line += f"; {len(channelled)} channelled on her"
    if channelled:
        line += f", at a median {median([entry['hp'] for entry in channelled]):.0f}% health"
    print(line)

    def reach(role: str, row: dict) -> str:
        text = f"{role} {row['waves']} wave(s)"
        if row["stand"] is not None:
            text += f", {row['stand']:.0f} yd"
        if row["cast"] is not None:
            text += f", cast on {row['cast_on']} after {row['cast']:.1f}s"
        if row["yards"] is not None:
            text += f" at {row['yards']:.0f} yd"
        return text

    print("  per half-wave, its half's bot damage dealers (ranged without hunters) at its first sample, yards from "
          "her, then their first cast on it, its yards from her: "
          + "; ".join(reach(role, row) for role, row in wave_reach(trace).items()))
    switches = suppresser_switches(trace)

    def lag(count: int, ms: int | None) -> str:
        return f"{count}" + (f" ({ms / 1000:.1f}s)" if ms is not None else "")

    print("  bot picks of a suppresser taken, refused by the target action first (seconds to the switch) or "
          "clean: " + "; ".join(f"{role} {row['picks']}, refused {lag(row['refused'], row['refused_ms'])}, clean "
                                f"{lag(row['clean'], row['clean_ms'])}" for role, row in switches["roles"].items())
          + f"; {switches['walks']} sight walk(s)\n")
    print("    minute  alive  channelling")
    for minute, alive, channelling in rows["minutes"]:
        print(f"    {minute:>6}  {alive:5.1f}  {channelling:11.1f}")


def add_lives(trace: Trace) -> list[dict]:
    """Per add kind sampled: `kind`, `seen`, `lives` (first sample to last, of those gone before the end)
    and `kills`, one `(age, targeted, ahead)` per player its melee killed: the killer's age then, the
    share of its samples up to then in which a bot targeted it, and whether an add of a kind ahead of it
    in `KILL_RANK` stood within 50 yd of her in the last snapshot before."""
    end = icc.pull_end(trace)
    bots = set(trace.roles) - trace.humans
    samples: dict[int, list[tuple[int, bool]]] = collections.defaultdict(list)
    near: list[tuple[int, set[str]]] = []
    for rec in trace.of("snap"):
        if rec["t"] < 0:
            continue
        rows = rec.get("u", [])
        aimed = {row[7] for row in rows if row[0] in bots and len(row) > 7}
        kinds = set()
        for row in rows:
            kind = ADD_KINDS.get(trace.entries.get(row[0]))
            if kind and len(row) > 5 and row[5] > 0:
                samples[row[0]].append((rec["t"], row[0] in aimed))
                if math.hypot(row[1] - HER_AT[0], row[2] - HER_AT[1]) <= ADD_REACH:
                    kinds.add(kind)
        near.append((rec["t"], kinds))
    stamps = [when for when, _ in near]
    kills: dict[int, list[tuple[int, float, bool]]] = collections.defaultdict(list)
    for death in combat_deaths(trace):
        rewind = sorted(death.get("rewind") or [], key=lambda row: row[0])
        if not rewind or rewind[-1][2] or rewind[-1][1] not in samples:
            continue
        killer = rewind[-1][1]
        before = [aimed for when, aimed in samples[killer] if when <= death["t"]]
        index = bisect.bisect_right(stamps, death["t"]) - 1
        rank = KILL_RANK[ADD_KINDS[trace.entries[killer]]]
        ahead = index >= 0 and any(KILL_RANK[kind] < rank for kind in near[index][1])
        kills[trace.entries[killer]].append((death["t"] - samples[killer][0][0],
                                             sum(before) / len(before) if before else 0.0, ahead))
    rows = []
    for entry, kind in ADD_KINDS.items():
        guids = [guid for guid in samples if trace.entries[guid] == entry]
        if not guids:
            continue
        lives = [samples[guid][-1][0] - samples[guid][0][0] for guid in guids
                 if end - samples[guid][-1][0] > SAMPLE_GAP_MS]
        rows.append({"kind": kind, "seen": len(guids), "lives": sorted(lives), "kills": kills.get(entry, [])})
    return rows


def show_lives(trace: Trace) -> None:
    if refuse(trace, "LIVES"):
        return
    rows = add_lives(trace)
    if not rows:
        print("  no add sampled")
        return
    print("  per add kind: seen, gone before the end and their median life (first sample to last); players its "
          "melee killed, the killers' median age then, the median share of their samples a bot targeted them, "
          "and the kills with an add of a kind ahead in the kill order within 50 yd of her\n")
    print(f"    {'kind':<12}  seen  gone    life  kills     age  targeted  ahead")
    for row in rows:
        lives, kills = row["lives"], row["kills"]
        life = f"{lives[len(lives) // 2] / 1000:5.1f}s" if lives else "     -"
        ages = sorted(age for age, _, _ in kills)
        shares = sorted(share for _, share, _ in kills)
        age = f"{ages[len(ages) // 2] / 1000:5.1f}s" if kills else "     -"
        share = f"{shares[len(shares) // 2]:.0%}" if kills else "-"
        ahead = sum(flag for _, _, flag in kills)
        print(f"    {row['kind']:<12}  {row['seen']:>4}  {len(lives):>4}  {life}  {len(kills):>5}  {age}  {share:>8}"
              f"  {ahead:>5}")


def pick_time(trace: Trace) -> dict[str, collections.Counter]:
    end = icc.pull_end(trace)
    dead = first_deaths(trace)
    time = {"melee": collections.Counter(), "ranged": collections.Counter()}
    for guid, spans in holder_spans(trace, "vd.target", end).items():
        counts = time.get(trace.role(guid))
        if counts is None:
            continue
        for value, start, stop in spans:
            alive = min(stop, dead.get(guid, end)) - start
            if alive > 0:
                counts[value] += alive
    return time


def show_adds(trace: Trace) -> None:
    if refuse(trace, "ADDS"):
        return
    targets = value_counts(trace, "vd.target")
    if targets:
        print("  vd.target per bot: spans of each pick\n")
        for guid, counts in by_name(trace, targets):
            print(f"    {trace.name(guid):<14}  {counted(counts, TIERS)}")
        print("\n  damage dealers' live time per pick")
        for role, counts in pick_time(trace).items():
            total = sum(counts.values())
            shares = ", ".join(f"{key} {counts[key] / total:.0%}" for key in TIERS if counts[key])
            print(f"    {role:<6}  {shares or '-'}")
    else:
        print("  vd.target never written")
    tanks = holder_spans(trace, "vd.tank", icc.pull_end(trace))
    if not tanks:
        print("\n  vd.tank never written")
        return
    print("\n  vd.tank per bot tank: the abominations it held, from when")
    for guid, spans in sorted(tanks.items(), key=lambda item: trace.name(item[0])):
        held = ", ".join(f"{resolve_guids(trace, value) if value != NO_CLAIM else 'released'} {clock(start)}"
                         for value, start, _ in spans)
        print(f"    {trace.name(guid):<14}  {held}")


def held_spans(trace: Trace) -> dict[int, list[tuple[int, int, int]]]:
    """Per bot tank: `(abomination, start, stop)` for each `vd.tank` span naming one."""
    return {tank: [(int(value), start, stop) for value, start, stop in spans if value != NO_CLAIM]
            for tank, spans in holder_spans(trace, "vd.tank", icc.pull_end(trace)).items()}


def abomination_deaths(trace: Trace) -> dict:
    """`rows`, one per player an abomination's melee killed: `when`, `victim`, `holder` (the tank whose
    `vd.tank` named that abomination then, else None) and `kite`, the holder's `vd.kite` leg then (None
    when it was not kiting); `kited_ms`, the time tanks spent kiting while holding an abomination."""
    end = icc.pull_end(trace)
    abominations = {guid for guid, entry in trace.entries.items() if entry == ABOMINATION}
    held = held_spans(trace)
    kites = {bot: [(start, stop, value) for value, start, stop in spans if value != "none"]
             for bot, spans in holder_spans(trace, "vd.kite", end).items()}
    rows = []
    for death in combat_deaths(trace):
        rewind = sorted(death.get("rewind") or [], key=lambda row: row[0])
        if not rewind or rewind[-1][2] or rewind[-1][1] not in abominations:
            continue
        when = death["t"]
        holder = next((tank for tank, spans in held.items()
                       for abomination, start, stop in spans if abomination == rewind[-1][1] and start <= when < stop),
                      None)
        kite = next((value for start, stop, value in kites.get(holder, []) if start <= when < stop), None)
        rows.append({"when": when, "victim": death["g"], "holder": holder, "kite": kite})
    kited = sum(max(0, min(stop, leg_stop) - max(start, leg_start))
                for tank, spans in held.items() for _, start, stop in spans
                for leg_start, leg_stop, _ in kites.get(tank, []))
    return {"rows": rows, "kited_ms": kited}


def abomination_holds(trace: Trace) -> list[dict]:
    """Per abomination sampled alive: `guid`, `seen`, `tanked` (its first sample on a tank), `settled` (its first
    one on a tank after `SETTLE_MS` within `SETTLE_YD`), the `tank` then, its offset from her (`dx`, `dy`) and
    `yards` from its place at its half's pillar; None where that never came."""
    tanks = {guid for guid, role in trace.roles.items() if role == "tank"}
    paths: dict[int, list[tuple[int, list]]] = collections.defaultdict(list)
    for when, rows in live_snaps(trace):
        for guid, row in rows.items():
            if trace.entries.get(guid) == ABOMINATION and alive(row):
                paths[guid].append((when, row))
    holds = []
    for guid, path in sorted(paths.items(), key=lambda item: item[1][0][0]):
        stamps = [when for when, _ in path]
        hold = {"guid": guid, "seen": stamps[0], "tanked": next((when for when, row in path if row[7] in tanks), None),
                "settled": None, "tank": None, "dx": None, "dy": None, "yards": None}
        for when, row in path:
            back = bisect.bisect_right(stamps, when - SETTLE_MS) - 1
            if row[7] in tanks and back >= 0 and apart(row, path[back][1]) < SETTLE_YD:
                place = pillar_stand(side_of_y(row[2]), ABOMINATION_GAP_YD)
                hold.update(settled=when, tank=row[7], dx=row[1] - HER_AT[0], dy=row[2] - HER_AT[1],
                            yards=her_dist(row, place))
                break
        holds.append(hold)
    return holds


def show_abominations(trace: Trace) -> None:
    if refuse(trace, "ABOMINATIONS"):
        return
    found = abomination_deaths(trace)
    rows = found["rows"]
    own = sum(row["holder"] == row["victim"] for row in rows)
    other = [row for row in rows if row["holder"] not in (None, row["victim"])]
    loose = sum(row["holder"] is None for row in rows)
    print(f"  {len(rows)} death(s) to abomination melee: {own} its own tank, {len(other)} held by another tank "
          f"({sum(row['kite'] is not None for row in other)} while that tank kited a zombie), {loose} held by none; "
          f"tanks kited {clock(found['kited_ms'])} while holding one")
    if rows:
        print(f"\n    {'when':>9}  {'victim':<14}  {'role':<6}  {'held by':<14}  tank kiting")
    for row in rows:
        print(f"    {clock(row['when']):>9}  {trace.name(row['victim']):<14}  {trace.role(row['victim']):<6}  "
              f"{trace.name(row['holder']) if row['holder'] else '-':<14}  {row['kite'] or '-'}")
    holds = abomination_holds(trace)
    if holds:
        print("\n  per abomination: first sampled, first on a tank, settled, by which tank, there from her and from "
              f"its place\n\n    {'seen':>9}  {'on tank':>9}  {'settled':>9}  {'tank':<14}  {'from her':>10}  off")
    for hold in holds:
        tanked = clock(hold["tanked"]) if hold["tanked"] is not None else "-"
        if hold["settled"] is None:
            print(f"    {clock(hold['seen']):>9}  {tanked:>9}  {'-':>9}")
            continue
        spot = f"{hold['dx']:+.0f} {hold['dy']:+.0f}"
        print(f"    {clock(hold['seen']):>9}  {tanked:>9}  {clock(hold['settled']):>9}  "
              f"{trace.name(hold['tank']):<14}  {spot:>10}  {hold['yards']:.1f}")


def duty_at(spans: list[tuple[str, int, int]], when: int) -> str | None:
    if spans and when < spans[0][1]:
        return spans[0][0]
    return next((value for value, start, stop in spans if start <= when < stop), None)


def raid_healer_at(duties: dict[int, list[tuple[str, int, int]]], deaths: dict[int, list[int]],
                   when: int) -> int | None:
    for guid, spans in sorted(duties.items()):
        if duty_at(spans, when - 1) != "1":
            continue
        since = next((start for _, start, stop in spans if start <= when - 1 < stop), -math.inf)
        if not any(since <= died <= when for died in deaths.get(guid, [])):
            return guid
    return None


def tank_deaths(trace: Trace) -> list[dict]:
    end = icc.pull_end(trace)
    dead = first_deaths(trace)
    tanks = sorted((when, guid) for guid, when in dead.items() if trace.role(guid) == "tank" and 0 <= when <= end)
    if not tanks:
        return []
    deaths: dict[int, list[int]] = collections.defaultdict(list)
    for rec in combat_deaths(trace):
        deaths[rec["g"]].append(rec["t"])
    duties = holder_spans(trace, "vd.healer", end)
    wanted = {guid for _, guid in tanks} | set(duties)
    track: dict[int, list[tuple[int, float, float, float]]] = collections.defaultdict(list)
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if row[0] in wanted and len(row) > 6:
                track[row[0]].append((rec["t"], row[1], row[2], row[6]))

    def sample(guid: int, when: int) -> tuple[int, float, float, float] | None:
        rows = track.get(guid, [])
        index = bisect.bisect_right(rows, (when, math.inf, math.inf, math.inf)) - 1
        return rows[index] if index >= 0 else None

    def apart(one: int, two: int, when: int) -> float | None:
        first, second = sample(one, when), sample(two, when)
        return math.hypot(first[1] - second[1], first[2] - second[2]) if first and second else None

    rows = []
    for when, tank in tanks:
        healer = raid_healer_at(duties, deaths, when)
        healed = collections.Counter()
        for rec in trace.of("heal"):
            if rec.get("d") == tank and when - TANK_HEAL_MS <= rec["t"] <= when:
                duty = HEALER_DUTIES.get(duty_at(duties.get(rec.get("s"), []), rec["t"]))
                healed[duty if duty in ("raid", "portal") else "other"] += rec.get("a", 0) - rec.get("oh", 0)
        spot = sample(tank, when)
        healer_spot = sample(healer, when) if healer else None
        rows.append({"when": when, "tank": tank,
                     "her": math.hypot(spot[1] - HER_AT[0], spot[2] - HER_AT[1]) if spot else None,
                     "healer": healer, "apart": apart(tank, healer, when) if healer else None,
                     "before": apart(tank, healer, when - TANK_LOOKBACK_MS) if healer else None,
                     "mana": healer_spot[3] if healer_spot else None, "healed": healed})
    return rows


def show_tanks(trace: Trace) -> None:
    if refuse(trace, "TANKS"):
        return
    rows = tank_deaths(trace)
    if not rows:
        print("  no tank died")
        return
    print(f"  each tank's death: yards from her, the raid healer then and yards between them (5 s before), its "
          f"mana, and the healing the tank took in its last {TANK_HEAL_MS // 1000} s by duty\n")
    print(f"    {'when':>9}  {'tank':<14}  her  {'raid healer':<14}  {'apart':>9}  mana    raid  portal   other")

    def yards(value: float | None) -> str:
        return f"{value:.0f}" if value is not None else "-"

    def thousands(value: int) -> str:
        return f"{value / 1000:.1f}k" if value else "0"

    for row in rows:
        apart = f"{yards(row['apart'])} ({yards(row['before'])})" if row["healer"] else "-"
        mana = f"{row['mana']:.0f}%" if row["mana"] is not None else "-"
        healer = trace.name(row["healer"]) if row["healer"] else "none"
        print(f"    {clock(row['when']):>9}  {trace.name(row['tank']):<14}  {yards(row['her']):>3}  {healer:<14}  "
              f"{apart:>9}  {mana:>4}  {thousands(row['healed']['raid']):>6}  {thousands(row['healed']['portal']):>6}  "
              f"{thousands(row['healed']['other']):>6}")


def nightmare_cause(before: list[dict], when: int, inside: bool, since: int | None, kited: int) -> str:
    recent = [rec for rec in before if rec["t"] >= when - CAUSE_WINDOW_MS]
    nightmare = sum(rec.get("a", 0) + rec.get("ab", 0) for rec in recent if rec.get("sp") == TWISTED_NIGHTMARES)
    other = sum(rec.get("a", 0) + rec.get("ab", 0) for rec in recent if rec.get("sp") != TWISTED_NIGHTMARES)
    if other and other >= CAUSE_HIT_SHARE * (nightmare + other):
        return "hit"
    if inside:
        return "dream"
    if since is not None and since <= CAUSE_EXIT_MS:
        return "exit"
    return "kite" if kited >= CAUSE_KITE_MS else "out"


def nightmare_deaths(trace: Trace) -> list[dict]:
    """Each death whose last damaging hit was Twisted Nightmares: the player's duty, whether it died in Dream
    State and how long after entering or leaving it, its stacks, the Twisted Nightmares damage it took in its
    last 10 s and the effective healing it got then by source (`self`, the healer's duty, `other`), and its
    `cause` (`nightmare_cause`)."""
    end = icc.pull_end(trace)
    hits: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("a") or rec.get("ok"):
            hits[rec.get("d")].append(rec)
    duties = holder_spans(trace, "vd.healer", end)
    kites = holder_spans(trace, "vd.kite", end)
    windows = dream_windows(trace)
    history = stack_history(trace)
    rows = []
    for death in combat_deaths(trace):
        bot, when = death["g"], death["t"]
        before = [rec for rec in hits.get(bot, []) if rec["t"] <= when]
        if when > end or not before or before[-1].get("sp") != TWISTED_NIGHTMARES:
            continue
        entered = [window for window in windows if window["bot"] == bot and window["start"] <= when]
        last = entered[-1] if entered else None
        inside = bool(last) and when <= last["stop"]
        since = when - (last["start"] if inside else last["stop"]) if last else None
        stacks = next((held for at, held in reversed(history.get(bot, [])) if at <= when - DEATH_LEAD_MS), 0)
        took = sum(rec.get("a", 0) + rec.get("ab", 0) for rec in before
                   if rec.get("sp") == TWISTED_NIGHTMARES and rec["t"] >= when - NIGHTMARE_WINDOW_MS)
        healed = collections.Counter()
        for rec in trace.of("heal"):
            if rec.get("d") == bot and when - NIGHTMARE_WINDOW_MS <= rec["t"] <= when:
                source = rec.get("s")
                duty = HEALER_DUTIES.get(duty_at(duties.get(source, []), rec["t"]))
                key = "self" if source == bot else duty if duty in ("raid", "portal") else "other"
                healed[key] += rec.get("a", 0) - rec.get("oh", 0)
        kited = sum(max(0, min(stop, when) - max(start, when - NIGHTMARE_WINDOW_MS))
                    for value, start, stop in kites.get(bot, []) if value != "none")
        rows.append({"when": when, "bot": bot, "duty": HEALER_DUTIES.get(duty_at(duties.get(bot, []), when)),
                     "inside": inside, "since": since, "stacks": stacks, "took": took, "healed": healed,
                     "cause": nightmare_cause(before, when, inside, since, kited)})
    return rows


def show_nightmares(trace: Trace) -> None:
    if refuse(trace, "NIGHTMARES"):
        return
    rows = nightmare_deaths(trace)
    if not rows:
        print("  no death to Twisted Nightmares")
        return
    took = median([row["took"] for row in rows])
    healed = median([sum(row["healed"].values()) for row in rows])
    causes = collections.Counter(row["cause"] for row in rows)
    print(f"  {len(rows)} death(s) to Twisted Nightmares, {sum(row['inside'] for row in rows)} in Dream State; in "
          f"their last {NIGHTMARE_WINDOW_MS // 1000} s a median {took / 1000:.1f}k from it against "
          f"{healed / 1000:.1f}k effective healing; cause {counted(causes, NIGHTMARE_CAUSES)}\n")
    print(f"    {'when':>9}  {'bot':<14}  {'duty':<8}  {'dream':<14}  cause  stacks   took    self  portal    raid"
          "   other")

    def thousands(value: int) -> str:
        return f"{value / 1000:.1f}k" if value else "0"

    for row in rows:
        where = ("-" if row["since"] is None else
                 f"{'in' if row['inside'] else 'out'} {row['since'] / 1000:.1f}s")
        cells = "  ".join(f"{thousands(row['healed'][key]):>6}" for key in ("self", "portal", "raid", "other"))
        print(f"    {clock(row['when']):>9}  {trace.name(row['bot']):<14}  {row['duty'] or '-':<8}  {where:<14}  "
              f"{row['cause']:<5}  {row['stacks']:>6}  {thousands(row['took']):>5}  {cells}")


def stack_band(stacks: int) -> str:
    return next(name for floor, name in reversed(STACK_BANDS) if stacks >= floor)


def stack_bands(trace: Trace) -> dict[tuple[str, bool], dict]:
    end = icc.pull_end(trace)
    her = next((guid for guid, entry in trace.entries.items() if entry == VALITHRIA), None)
    duties = holder_spans(trace, "vd.healer", end)
    portal = {guid for guid, spans in duties.items() if any(value == PORTAL_DUTY for value, _, _ in spans)}
    history = stack_history(trace)
    marks = {guid: [at for at, _ in rows] for guid, rows in history.items()}
    spans = collections.defaultdict(list)
    for window in dream_windows(trace):
        spans[window["bot"]].append((window["start"], window["stop"]))
    dead = first_deaths(trace)
    rows: dict[tuple[str, bool], dict] = collections.defaultdict(collections.Counter)

    def stacks_at(guid: int, when: int) -> int:
        index = bisect.bisect_right(marks.get(guid, []), when) - 1
        return history[guid][index][1] if index >= 0 else 0

    def on_duty(guid: int, when: int) -> bool:
        return guid in portal and 0 <= when <= min(end, dead.get(guid, end)) and \
            duty_at(duties.get(guid, []), when) == PORTAL_DUTY

    def key(guid: int, when: int) -> tuple[str, bool]:
        inside = any(start <= when <= stop for start, stop in spans.get(guid, []))
        return stack_band(stacks_at(guid, when)), inside

    for guid in portal:
        for when in range(0, max(min(end, dead.get(guid, end)), 0), STACK_STEP_MS):
            if on_duty(guid, when):
                rows[key(guid, when)]["ms"] += STACK_STEP_MS
    for rec in trace.of("dmg"):
        if rec.get("sp") == TWISTED_NIGHTMARES and on_duty(rec.get("d"), rec["t"]):
            rows[key(rec["d"], rec["t"] - 1)]["took"] += rec.get("a", 0) + rec.get("ab", 0)
    for rec in trace.of("heal"):
        if on_duty(rec.get("d"), rec["t"]):
            rows[key(rec["d"], rec["t"])]["healed"] += rec.get("a", 0) - rec.get("oh", 0)
    for rec in trace.of("cast"):
        if not rec.get("tr") and rec.get("tgt") and on_duty(rec.get("s"), rec["t"]):
            band, inside = key(rec["s"], rec["t"])
            if not inside:
                rows[(band, inside)]["her" if rec["tgt"] == her else "others"] += 1
    for row in nightmare_deaths(trace):
        if row["bot"] in portal and row["when"] <= dead.get(row["bot"], end):
            rows[(stack_band(row["stacks"]), row["inside"])]["deaths"] += 1
    return dict(rows)


def show_stacks(trace: Trace) -> None:
    if refuse(trace, "STACKS"):
        return
    rows = stack_bands(trace)
    if not any(row["ms"] for row in rows.values()):
        print("  no portal-duty bot noted")
        return
    print("  portal-duty bots by their stacks, in and out of Dream State: live seconds there, Twisted Nightmares "
          "damage and effective healing taken a second, deaths to it per 1000 s, and outside, the share of their "
          "casts aimed at her\n")
    print(f"    {'stacks':<6}  {'where':<5}  {'seconds':>7}  {'took/s':>6}  {'healed/s':>8}  {'deaths':>6}  "
          f"{'per 1000 s':>10}  casts on her")
    for _, band in STACK_BANDS:
        for inside in (True, False):
            row = rows.get((band, inside))
            if not row or not row["ms"]:
                continue
            seconds = row["ms"] / 1000
            casts = row["her"] + row["others"]
            aimed = "-" if inside or not casts else f"{row['her'] / casts:.0%} of {casts}"
            print(f"    {band:<6}  {'in' if inside else 'out':<5}  {seconds:>7.0f}  {row['took'] / seconds:>6.0f}  "
                  f"{row['healed'] / seconds:>8.0f}  {row['deaths']:>6}  {1000 * row['deaths'] / seconds:>10.1f}  "
                  f"{aimed}")


def spray_hits(trace: Trace) -> dict:
    snaps = [rec for rec in trace.of("snap") if rec["t"] >= 0]
    stamps = [rec["t"] for rec in snaps]
    hits = []
    for aura in trace.of("aura"):
        if aura.get("sp") not in GUT_SPRAY or aura.get("r") or aura.get("d") not in trace.roles:
            continue
        index = bisect.bisect_right(stamps, aura["t"]) - 1
        rows = {row[0]: row for row in snaps[index].get("u", []) if len(row) > 7} if index >= 0 else {}
        source, victim = rows.get(aura.get("s")), rows.get(aura["d"])
        hits.append({"when": aura["t"], "victim": aura["d"],
                     "aimed": source[7] == aura["d"] if source else None,
                     "core": math.hypot(source[1] - victim[1], source[2] - victim[2]) < SPRAY_CORE_YD
                     if source and victim else None})
    deaths: collections.Counter = collections.Counter()
    for death in combat_deaths(trace):
        rewind = sorted(death.get("rewind") or [], key=lambda row: row[0])
        if rewind and rewind[-1][2] in GUT_SPRAY:
            deaths[trace.role(death["g"])] += 1
    return {"hits": hits, "deaths": deaths}


def show_spray(trace: Trace) -> None:
    if refuse(trace, "SPRAY"):
        return
    found = spray_hits(trace)
    hits = found["hits"]
    bystanders = [hit for hit in hits if hit["aimed"] is False]
    core = sum(hit["core"] is True for hit in bystanders)
    print(f"  {len(hits)} Gut Spray hit(s) on players: {sum(hit['aimed'] is True for hit in hits)} on the "
          f"abomination's target, {len(bystanders)} on bystanders ({core} within {SPRAY_CORE_YD} yd of it), "
          f"{sum(hit['aimed'] is None for hit in hits)} unsampled")
    print(f"  bystanders by role: {counted(collections.Counter(trace.role(hit['victim']) for hit in bystanders))}")
    print(f"  deaths to Gut Spray by role: {counted(found['deaths'])}")
    dodges = {guid: counts['spray'] for guid, counts in value_counts(trace, "vd.dodge").items() if counts['spray']}
    print(f"  spray dodges: {sum(dodges.values())} by {len(dodges)} bot(s)")


def zombie_rows(trace: Trace) -> list[dict]:
    """Per bot that noted any zombie or hazard key: its counts of each value but `none`."""
    counts = {key: value_counts(trace, key) for key in ZOMBIE_KEYS}
    guids = set().union(*(rows.keys() for rows in counts.values()))
    rows = []
    for guid in guids:
        row = {"guid": guid}
        for key in ZOMBIE_KEYS:
            found = counts[key].get(guid, collections.Counter())
            row[key] = collections.Counter({value: n for value, n in found.items() if value != "none"})
        if any(row[key] for key in ZOMBIE_KEYS):
            rows.append(row)
    return sorted(rows, key=lambda row: trace.name(row["guid"]))


def show_zombies(trace: Trace) -> None:
    if refuse(trace, "ZOMBIES"):
        return
    rows = zombie_rows(trace)
    if not rows:
        print("  no kite, snare, kick, freedom, dodge or void step in this pull")
        return
    print("  per bot: spans of each kite leg rule, snare spell, kick, freedom, dodge and void step\n")
    for row in rows:
        print(f"    {trace.name(row['guid']):<14}  kite {counted(row['vd.kite'])}; snare {counted(row['vd.snare'])}; "
              f"kick {counted(row['vd.interrupt'])}; free {counted(row['vd.freedom'])}; "
              f"dodge {counted(row['vd.dodge'])}; void {counted(row['vd.void'])}")


def push_windows(trace: Trace) -> list[tuple[int, int]]:
    """`(start, stop)` per open push window, from the first bot to note each edge."""
    return [(start, stop) for value, start, stop in latch_spans(trace, "vd.push", icc.pull_end(trace))
            if value == "open"]


def push_casts(trace: Trace) -> list[tuple[int, int, str, int | None]]:
    """`(when, caster, spell, target)` per lust, Guardian Spirit or Beacon of Light a bot cast."""
    return [(rec["t"], rec.get("s"), PUSH_CASTS[rec["sp"]], rec.get("tgt")) for rec in trace.of("cast")
            if rec.get("sp") in PUSH_CASTS and rec.get("s") not in trace.humans]


def show_push(trace: Trace) -> None:
    if refuse(trace, "PUSH"):
        return
    windows = push_windows(trace)
    if windows:
        print("  vd.push open: " + ", ".join(f"{clock(start)} for {clock(stop - start)}" for start, stop in windows))
    else:
        print("  vd.push never open")
    casts = push_casts(trace)
    if casts:
        print("\n  casts")
        for when, caster, spell, target in casts:
            on = f" on {trace.name(target)}" if target else ""
            print(f"    {clock(when):>9}  {trace.name(caster):<14}  {spell}{on}")
    else:
        print("\n  no lust, Guardian Spirit or Beacon of Light cast")
    beacons = value_counts(trace, "vd.beacon")
    if beacons:
        print("\n  vd.beacon per paladin healer: spans of each rule")
        for guid, counts in by_name(trace, beacons):
            print(f"    {trace.name(guid):<14}  {counted(counts, ('her', 'none'))}")


def chased_by(trace: Trace) -> dict[int, list[tuple[int, float, float]]]:
    """Per player a zombie targeted: `(t, yards, zombie speed)` per snapshot, the nearest such zombie's."""
    zombies = {guid for guid, entry in trace.entries.items() if entry == ZOMBIE}
    rows: dict[int, list[tuple[int, float, float]]] = collections.defaultdict(list)
    seen: dict[int, tuple[int, float, float]] = {}
    for when, units in live_snaps(trace):
        nearest: dict[int, tuple[float, float]] = {}
        for guid in zombies & units.keys():
            row = units[guid]
            before = seen.get(guid)
            seen[guid] = (when, row[1], row[2])
            speed = (math.hypot(row[1] - before[1], row[2] - before[2]) * 1000 / (when - before[0])
                     if before and 0 < when - before[0] <= SAMPLE_GAP_MS else 0.0)
            victim = units.get(row[7])
            if not alive(row) or not victim:
                continue
            yards = math.hypot(row[1] - victim[1], row[2] - victim[2])
            if row[7] not in nearest or yards < nearest[row[7]][0]:
                nearest[row[7]] = (yards, speed)
        for victim, (yards, speed) in nearest.items():
            rows[victim].append((when, yards, speed))
    return rows


def nitro_uses(trace: Trace) -> list[dict]:
    """Per Nitro Boosts use by a bot: `t`, `bot`, its `vd.kite` and `vd.dream` then, the chasing zombie's
    `yards` and `speed` (the nearest snapshot within 1 s, else None) and the bot's death to a zombie's
    melee within `NITRO_SAVE_MS` (`died`)."""
    kites = holder_spans(trace, "vd.kite", icc.pull_end(trace))
    chases_of = chased_by(trace)
    zombie_deaths = {rec["g"]: rec["t"] for rec in combat_deaths(trace)
                     if trace.entries.get(rec.get("killer")) == ZOMBIE}
    rows = []
    for rec in trace.of("cast"):
        if rec.get("sp") != NITRO_USE or rec.get("tr") or rec.get("s") in trace.humans or rec.get("s") not in trace.roles:
            continue
        bot, when = rec["s"], rec["t"]
        kite = next((value for value, start, stop in kites.get(bot, []) if start <= when < stop), "none")
        chase = min((sample for sample in chases_of.get(bot, []) if abs(sample[0] - when) <= NITRO_CHASE_MS),
                    key=lambda sample: abs(sample[0] - when), default=None)
        died = zombie_deaths.get(bot)
        rows.append({"t": when, "bot": bot, "kite": kite, "yards": chase[1] if chase else None,
                     "speed": chase[2] if chase else None,
                     "died": died is not None and when <= died <= when + NITRO_SAVE_MS})
    return rows


def zombie_kill_boots(trace: Trace) -> list[dict]:
    """Per bot a zombie's melee killed: whether it had used Nitro Boosts in the 3 min before (`spent`),
    and when last."""
    uses = collections.defaultdict(list)
    for row in nitro_uses(trace):
        uses[row["bot"]].append(row["t"])
    kills = []
    for rec in combat_deaths(trace):
        if trace.entries.get(rec.get("killer")) != ZOMBIE or rec["g"] in trace.humans:
            continue
        before = [when for when in uses.get(rec["g"], []) if when <= rec["t"]]
        kills.append({"t": rec["t"], "bot": rec["g"], "last": before[-1] if before else None,
                      "spent": bool(before) and rec["t"] - before[-1] < NITRO_COOLDOWN_MS})
    return kills


def show_nitro(trace: Trace) -> None:
    if refuse(trace, "NITRO"):
        return
    rows = nitro_uses(trace)
    kills = zombie_kill_boots(trace)
    wearers = {row["bot"] for row in rows}
    print(f"  {len(rows)} Nitro Boosts use(s) by {len(wearers)} bot(s); on a kite "
          f"{sum(row['kite'] != 'none' for row in rows)}, with its zombie within {NITRO_CLOSE_YD:g} yd "
          f"{sum(row['yards'] is not None and row['yards'] <= NITRO_CLOSE_YD for row in rows)}; "
          f"zombie melee killed {sum(row['died'] for row in rows)} of them within {NITRO_SAVE_MS // 1000} s\n")
    print(f"    {'when':>9}  {'bot':<14}  {'role':<6}  {'kite':<9}  {'yards':>5}  {'yd/s':>4}  died")
    for row in rows:
        yards = f"{row['yards']:.1f}" if row["yards"] is not None else "-"
        speed = f"{row['speed']:.1f}" if row["speed"] is not None else "-"
        print(f"    {clock(row['t']):>9}  {trace.name(row['bot']):<14}  {trace.role(row['bot']):<6}  "
              f"{row['kite']:<9}  {yards:>5}  {speed:>4}  {'yes' if row['died'] else '-'}")
    if kills:
        print(f"\n  zombie melee killed {len(kills)} bot(s); boots spent in the 3 min before: "
              f"{sum(kill['spent'] for kill in kills)}, of them by a boot wearer "
              f"{sum(kill['bot'] in wearers for kill in kills)}")


def acid_bursts(trace: Trace) -> list[dict]:
    """Per Blistering Zombie Acid Burst cast inside the pull: `t`, `zombie`; the first bot Counterspell or Wind
    Shear aimed at it from the cast's start to `ACID_CAST_MS` + `KICK_LATE_MS` after (`kicker`, `spell`, `ms`,
    None when none); the players its Acid Burst damaged within `BURST_HIT_MS` (`hit`); and `reach`, the bot
    mages and shamans alive and out of Dream State in the nearest snapshot within `SAMPLE_GAP_MS`, within
    their kick's range plus `KICK_REACH_SLACK` of the zombie, their kick taken as ready once its cooldown has
    passed since their last cast of it."""
    end = icc.pull_end(trace)
    classes = roster_classes(trace)
    kicks = bot_casts(trace, BURST_KICKS)
    windows = dream_windows(trace)
    snaps = live_snaps(trace)
    times = [when for when, _ in snaps]
    damage: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") in ACID_BURST:
            damage[rec.get("s")].append((rec["t"], rec.get("d")))

    def ready(guid: int, spell: int, cooldown: int, when: int) -> bool:
        last = max((rec["t"] for rec in kicks if rec["s"] == guid and rec["sp"] == spell and rec["t"] < when),
                   default=None)
        return last is None or when - last >= cooldown

    rows = []
    for rec in trace.of("cast"):
        zombie, start = rec.get("s"), rec["t"]
        if rec.get("sp") not in ACID_BURST or trace.entries.get(zombie) != ZOMBIE or not 0 <= start <= end:
            continue
        kick = next((cast for cast in kicks if cast.get("tgt") == zombie
                     and start <= cast["t"] <= start + ACID_CAST_MS + KICK_LATE_MS), None)
        index = bisect.bisect_left(times, start)
        near = [i for i in (index - 1, index) if 0 <= i < len(snaps) and abs(times[i] - start) <= SAMPLE_GAP_MS]
        units = snaps[min(near, key=lambda i: abs(times[i] - start))][1] if near else {}
        spot = units.get(zombie)
        reach = []
        for spell, (klass, yards, cooldown) in BURST_KICKS.items():
            for guid in sorted(guid for guid, member in classes.items() if member == klass and guid not in trace.humans):
                row = units.get(guid)
                if (spot and row and alive(row) and not dreaming(windows, guid, start)
                        and math.hypot(row[1] - spot[1], row[2] - spot[2]) <= yards + KICK_REACH_SLACK
                        and ready(guid, spell, cooldown, start)):
                    reach.append(guid)
        rows.append({"t": start, "zombie": zombie, "kicker": kick["s"] if kick else None,
                     "spell": kick["sp"] if kick else None, "ms": kick["t"] - start if kick else None,
                     "hit": sorted({victim for when, victim in damage.get(zombie, [])
                                    if start <= when <= start + BURST_HIT_MS}),
                     "reach": reach})
    return rows


def burst_kicks(trace: Trace) -> dict:
    """Acid Burst casts (`casts`), those with a kick or a ready bot kicker in reach (`reachable`) and the share
    of those kicked (`kicked`, None without one)."""
    rows = acid_bursts(trace)
    reachable = [row for row in rows if row["kicker"] is not None or row["reach"]]
    return {"casts": len(rows), "reachable": len(reachable),
            "kicked": share(sum(row["kicker"] is not None for row in reachable), len(reachable))}


def show_bursts(trace: Trace) -> None:
    if refuse(trace, "BURSTS"):
        return
    rows = acid_bursts(trace)
    if not rows:
        print("  no Acid Burst cast in this pull")
        return
    kicks = burst_kicks(trace)
    total = sum(value_counts(trace, BURST_KEY).values(), collections.Counter())
    total.pop("none", None)
    print(f"  {kicks['casts']} Acid Burst cast(s), {sum(row['kicker'] is not None for row in rows)} kicked; "
          f"{kicks['reachable']} with a kick or a ready bot mage or shaman in reach, {pct(kicks['kicked'])} of "
          f"them kicked; {sum(1 for row in rows if row['hit'])} hit someone")
    print(f"  {BURST_KEY}: {counted(total)}")
    print("  per cast: the kick and its delay after the cast's start, the players its burst hit, the ready bot "
          "kickers in reach\n")
    print(f"    {'when':>9}  {'kicked by':<14}  {'spell':<12}  {'ms':>4}  {'hit':>3}  reach")
    for row in rows:
        kicker = trace.name(row["kicker"]) if row["kicker"] is not None else "-"
        spell = BURST_SPELL_NAMES.get(row["spell"], "-")
        ms = str(row["ms"]) if row["ms"] is not None else "-"
        reach = ", ".join(trace.name(guid) for guid in row["reach"]) or "-"
        print(f"    {clock(row['t']):>9}  {kicker:<14}  {spell:<12}  {ms:>4}  {len(row['hit']):>3}  {reach}")


def show_defensives(trace: Trace) -> None:
    if refuse(trace, "DEFENSIVES"):
        return
    rows = holder_spans(trace, DEFENSIVE, icc.pull_end(trace))
    offered = {guid: [(value, start) for value, start, _ in spans if value != "idle"] for guid, spans in rows.items()}
    offered = {guid: picks for guid, picks in offered.items() if picks}
    if not offered:
        print(f"  {DEFENSIVE} never offered a button")
    for guid, picks in by_name(trace, offered):
        print(f"    {trace.name(guid):<14}  " + ", ".join(f"{value} {clock(start)}" for value, start in picks))
    calls = notes(trace, HUMAN_CALL)
    if calls:
        print("  calls to a human tank  " + ", ".join(f"{resolve_guids(trace, str(rec['txt']))} {clock(rec['t'])}"
                                                    for rec in calls))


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


def live_snaps(trace: Trace) -> list[tuple[int, dict[int, list]]]:
    """`(t, {guid: row})` per snapshot inside the pull."""
    end = icc.pull_end(trace)
    return [(rec["t"], {row[0]: row for row in rec.get("u", []) if len(row) > 7})
            for rec in trace.of("snap") if 0 <= rec["t"] <= end]


def roster_classes(trace: Trace) -> dict[int, int]:
    return {member["g"]: member.get("c") for member in trace.header.get("roster", [])}


def last_hit(death: dict) -> list | None:
    rewind = sorted(death.get("rewind") or [], key=lambda row: row[0])
    return rewind[-1] if rewind else None


def alive(row: list) -> bool:
    return row[5] > 0


def her_dist(row: list, spot: tuple[float, float] = HER_AT) -> float:
    return math.hypot(row[1] - spot[0], row[2] - spot[1])


def apart(one: list, other: list) -> float:
    return math.hypot(one[1] - other[1], one[2] - other[2])


def side_of_y(y: float) -> int:
    return WEST if y >= HER_AT[1] else EAST


def pillar_stand(side: int, inward: float = 0.0) -> tuple[float, float]:
    return HER_AT[0], HER_AT[1] + side * (PILLAR_YD[side] - inward)


def bot_sides(trace: Trace) -> dict[int, list[tuple[int, int, int]]]:
    """Per bot that held a half: `(side, start, stop)`, `side` 1 west or -1 east."""
    return {guid: [(TRACED_SIDES[value], start, stop) for value, start, stop in spans if value in TRACED_SIDES]
            for guid, spans in holder_spans(trace, "vd.side", icc.pull_end(trace)).items()}


def side_at(spans: list[tuple[int, int, int]], when: int) -> int | None:
    if spans and when < spans[0][1]:
        return spans[0][0]
    return next((side for side, start, stop in spans if start <= when < stop), None)


def add_sides(trace: Trace) -> dict[int, int]:
    """Per add sampled alive: the half of its first sample."""
    sides: dict[int, int] = {}
    for _, rows in live_snaps(trace):
        for guid, row in rows.items():
            if guid not in sides and trace.entries.get(guid) in ADD_KINDS and alive(row):
                sides[guid] = side_of_y(row[2])
    return sides


def dreaming(windows: list[dict], bot: int, when: int) -> bool:
    return any(window["bot"] == bot and window["start"] <= when <= window["stop"] for window in windows)


def median(values: list[float]) -> float | None:
    return sorted(values)[len(values) // 2] if values else None


def share(hits: int, total: int) -> float | None:
    return hits / total if total else None


def pct(value: float | None) -> str:
    return f"{value:.0%}" if value is not None else "-"


def verdict(value: float | None, passes) -> str:
    return "n/a" if value is None else "PASS" if passes(value) else "FAIL"


def picks(trace: Trace) -> dict:
    """Damage dealers' add samples: `order` (on an add of the best rank left, of all) and `side` (on their
    own half, of those with a choice). Melee rank their own half before the kind and choose a half at every
    sample with an add on their own; ranged rank what is in reach before the kind and choose between adds of
    one rank. An add counts within 50 yd of her, a suppresser of the bot's own half within 80, an
    abomination once within `ENGAGED_YD` of the tank it is on. On heroic, ranged rank zombies before
    archmages (`HEROIC_RANGED_RANK`)."""
    dps = {guid for guid, role in trace.roles.items() if role in ("melee", "ranged")} - trace.humans
    tanks = {guid for guid, role in trace.roles.items() if role == "tank"}
    heroic = icc.difficulty(trace).endswith("H")
    sides = bot_sides(trace)
    add_half = add_sides(trace)
    windows = dream_windows(trace)
    bitten: dict[int, int] = {}
    engaged: set[int] = set()
    order = [0, 0]
    own = [0, 0]
    for when, rows in live_snaps(trace):
        near = {guid: (ADD_KINDS[trace.entries[guid]], her_dist(row)) for guid, row in rows.items()
                if trace.entries.get(guid) in ADD_KINDS and alive(row) and her_dist(row) <= SUPPRESSER_REACH}
        for guid, (kind, _) in near.items():
            victim = rows[guid][7]
            tanked = victim in tanks
            if kind == "worm":
                bitten[guid] = bitten.get(guid, when) if tanked else when
            elif kind == "abomination" and not tanked:
                engaged.discard(guid)
            elif kind == "abomination" and victim in rows and apart(rows[guid], rows[victim]) <= ENGAGED_YD:
                engaged.add(guid)
        for guid in dps & rows.keys():
            row = rows[guid]
            if not alive(row) or dreaming(windows, guid, when):
                continue
            melee = trace.role(guid) == "melee"
            mine = side_at(sides.get(guid, []), when)
            adds = {add: kind for add, (kind, yards) in near.items()
                    if yards <= ADD_REACH or (mine and kind == "suppresser" and add_half.get(add) == mine)}
            target = row[7]
            if target not in adds:
                continue
            ranking = HEROIC_RANGED_RANK if heroic and not melee else KILL_RANK
            ranks = {}
            for add, kind in adds.items():
                if add != target and ((melee and kind == "zombie") or (kind == "abomination" and add not in engaged)):
                    continue
                old = kind == "worm" and when - bitten[add] > OLD_WORM_MS
                keep = REACH_KEEP_YD if add == target else 0.0
                first = bool(mine) and add_half.get(add) != mine if melee else \
                    kind != "skeleton" and apart(row, rows[add]) > RANGED_REACH_YD + keep
                ranks[add] = (first, OLD_WORM_RANK if old else ranking[kind])
            order[0] += ranks[target] == min(ranks.values())
            order[1] += 1
            rivals = [add for add, rank in ranks.items() if melee or rank == ranks[target]]
            if mine and any(add_half.get(add) == mine for add in rivals):
                own[0] += add_half.get(target) == mine
                own[1] += 1
    return {"order": share(*order), "order_n": order[1], "side": share(*own), "side_n": own[1]}


def halves(trace: Trace) -> dict[int, collections.Counter]:
    """Per half: each role's count of bots whose last `vd.side` named it."""
    counts = {WEST: collections.Counter(), EAST: collections.Counter()}
    for guid, spans in bot_sides(trace).items():
        if spans:
            counts[spans[-1][0]][trace.role(guid)] += 1
    return counts


def tank_stands(trace: Trace) -> dict:
    """Bot tanks' yards from their half's pillar stand while an abomination's target, and the abominations
    first held by a tank of their own half, of those first held while a bot tank of their half was alive
    and held no other."""
    sides = bot_sides(trace)
    tanks = {guid for guid, role in trace.roles.items() if role == "tank"} - trace.humans
    yards = []
    for when, rows in live_snaps(trace):
        victims = {row[7] for guid, row in rows.items() if trace.entries.get(guid) == ABOMINATION and alive(row)}
        for guid in tanks & victims & rows.keys():
            side = side_at(sides.get(guid, []), when)
            if side and alive(rows[guid]):
                yards.append(her_dist(rows[guid], pillar_stand(side)))
    add_half = add_sides(trace)
    held = held_spans(trace)
    dead = first_deaths(trace)
    first: dict[int, tuple[int, int]] = {}
    for tank, spans in held.items():
        for abomination, start, _ in spans:
            if abomination not in first or start < first[abomination][0]:
                first[abomination] = (start, tank)

    def free(abomination: int, when: int) -> bool:
        return any(side_at(sides.get(tank, []), when) == add_half[abomination] and dead.get(tank, math.inf) > when
                   and not any(other != abomination and start <= when < stop
                               for other, start, stop in held.get(tank, []))
                   for tank in tanks)

    matched = [add_half[abomination] == side_at(sides.get(tank, []), start)
               for abomination, (start, tank) in first.items()
               if abomination in add_half and side_at(sides.get(tank, []), start) and free(abomination, start)]
    return {"yards": median(yards), "samples": len(yards), "own": share(sum(matched), len(matched)),
            "held": len(matched)}


def raid_stand(trace: Trace) -> dict:
    """The raid-duty bot healer's yards from its stand under her, and the share of live bot tank samples
    within heal range of it."""
    duties = holder_spans(trace, "vd.healer", icc.pull_end(trace))
    tanks = {guid for guid, role in trace.roles.items() if role == "tank"} - trace.humans
    windows = dream_windows(trace)
    yards = []
    near = [0, 0]
    for when, rows in live_snaps(trace):
        for guid, spans in duties.items():
            row = rows.get(guid)
            if not row or not alive(row) or duty_at(spans, when) != "1" or dreaming(windows, guid, when):
                continue
            yards.append(her_dist(row, RAID_STAND))
            for tank in tanks & rows.keys():
                if alive(rows[tank]) and not dreaming(windows, tank, when):
                    near[0] += math.hypot(rows[tank][1] - row[1], rows[tank][2] - row[2]) <= HEAL_REACH
                    near[1] += 1
    return {"yards": median(yards), "samples": len(yards), "tanks": share(*near)}


def raid_healer_spec(trace: Trace) -> dict:
    """Whether every bot healer that mostly held raid duty cast Penance; `None` when nobody did."""
    casters = {rec.get("s") for rec in trace.of("cast") if rec.get("sp") in PENANCE and not rec.get("tr")}
    raid = sorted(guid for guid, duty in healer_duties(trace).items() if duty == "raid")
    return {"raid": raid, "disc": all(guid in casters for guid in raid) if casters and raid else None}


def portal_skips(trace: Trace) -> list[dict]:
    """Per portal wave the healers skipped: `when` it opened, her `health` then, and `full`, the ms until she
    was at 100% or the pull ended in a kill (None when neither came)."""
    end = icc.pull_end(trace)
    filled = [start for value, start, _ in latch_spans(trace, HEALTH, end) if value == "100"]
    if killed(trace):
        filled.append(end)
    return [{"when": when, "health": int(value), "full": min((at - when for at in filled if at >= when), default=None)}
            for value, when, _ in latch_spans(trace, PORTAL_SKIP, end) if value.isdigit() and value != "0"]


def killed(trace: Trace) -> bool:
    ends = trace.of("end")
    return bool(ends) and ends[-1].get("out") == "kill"


def vigor(trace: Trace) -> dict:
    """Emerald Vigor (Twisted Nightmares on heroic) removals on bots inside the pull, those within
    2 s of the bot's death, on a bot then holding a duty other than portals or between a skipped portal wave
    and the bot's next dream aside, and the peak stack count."""
    end = icc.pull_end(trace)
    deaths = collections.defaultdict(list)
    for rec in combat_deaths(trace):
        deaths[rec["g"]].append(rec["t"])
    duties = holder_spans(trace, "vd.healer", end)
    rows = [rec for rec in trace.of("aura")
            if rec.get("sp") in VIGOR and rec.get("d") in trace.roles and rec.get("d") not in trace.humans]
    skips = [skip["when"] for skip in portal_skips(trace)]
    dreams = [(window["bot"], window["start"]) for window in dream_windows(trace)] if skips else []

    def skipped(bot: int, when: int) -> bool:
        return any(skip <= when and not any(dreamer == bot and skip < start <= when for dreamer, start in dreams)
                   for skip in skips)

    lapses = [rec for rec in rows if rec.get("r") and 0 <= rec["t"] <= end and not skipped(rec["d"], rec["t"]) and
              not any(abs(rec["t"] - died) <= DEATH_SLACK_MS for died in deaths.get(rec["d"], [])) and
              duty_at(duties.get(rec["d"], []), rec["t"]) in (None, "2")]
    return {"lapses": lapses, "peak": max((rec.get("st") or 1 for rec in rows), default=None)}


def zombie_takers(trace: Trace) -> dict:
    """Zombie samples chasing a player (`chased`) and the share on a hunter (`all`); of them, those a bot
    hunter could take (`samples`) and the share on a hunter (`hunters`); the Distracting Shots cast and
    the bot tanks' taunts at a zombie. A sample counts as takeable when it is on a hunter, or a bot hunter
    has stood alive, out of Dream State, within 35 yd of it, chased by no other zombie and with Distracting
    Shot off cooldown for `TAKE_REACT_MS`."""
    classes = roster_classes(trace)
    hunters = {guid for guid, klass in classes.items() if klass == CLASS_HUNTER} - trace.humans
    windows = dream_windows(trace)
    shot_at: dict[int, list[int]] = collections.defaultdict(list)
    for rec in bot_casts(trace, {DISTRACTING_SHOT}):
        shot_at[rec["s"]].append(rec["t"])

    def ready(hunter: int, when: int) -> bool:
        index = bisect.bisect_right(shot_at[hunter], when)
        return not index or when - shot_at[hunter][index - 1] >= DISTRACT_COOLDOWN_MS

    chased = [0, 0]
    takeable = [0, 0]
    open_since: dict[int, int] = {}
    for when, rows in live_snaps(trace):
        victims = collections.Counter(row[7] for guid, row in rows.items()
                                      if trace.entries.get(guid) == ZOMBIE and alive(row))
        still_open = {}
        for guid, row in rows.items():
            if trace.entries.get(guid) != ZOMBIE or not alive(row) or row[7] not in classes:
                continue
            on_hunter = classes[row[7]] == CLASS_HUNTER
            chased[0] += on_hunter
            chased[1] += 1
            if on_hunter:
                takeable[0] += 1
                takeable[1] += 1
                continue
            if any(hunter in rows and alive(rows[hunter]) and not victims[hunter] and ready(hunter, when)
                   and math.hypot(row[1] - rows[hunter][1], row[2] - rows[hunter][2]) <= DISTRACT_RANGE
                   and not dreaming(windows, hunter, when) for hunter in hunters):
                still_open[guid] = open_since.get(guid, when)
                takeable[1] += when - still_open[guid] >= TAKE_REACT_MS
        open_since = still_open
    zombies = {guid for guid, entry in trace.entries.items() if entry == ZOMBIE}
    shots = sum(rec.get("sp") == DISTRACTING_SHOT and not rec.get("tr") for rec in trace.of("cast"))
    taunts = sum(rec.get("sp") in TAUNTS and rec.get("tgt") in zombies and trace.role(rec.get("s")) == "tank"
                 and rec.get("s") not in trace.humans for rec in trace.of("cast"))
    elected = sum(counts["zombie"] for counts in value_counts(trace, "vd.distract").values())
    return {"hunters": share(*takeable), "samples": takeable[1], "all": share(*chased), "chased": chased[1],
            "shots": shots, "taunts": taunts, "elected": elected}


def amplified(trace: Trace) -> int | None:
    """When the first Amplify Magic on her landed, else None."""
    her = next((guid for guid, entry in trace.entries.items() if entry == VALITHRIA), None)
    return next((rec["t"] for rec in trace.of("cast")
                 if rec.get("sp") in AMPLIFY_MAGIC and rec.get("tgt") == her and her), None)


def dream_auras(trace: Trace) -> dict:
    """Bot paladins' Dream State windows and those with Crusader Aura up on them 3 s in (at the end of a
    shorter one)."""
    classes = roster_classes(trace)
    spans: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    open_at: dict[int, int] = {}
    for rec in trace.of("aura"):
        if rec.get("sp") != CRUSADER_AURA:
            continue
        if not rec.get("r"):
            open_at.setdefault(rec["d"], rec["t"])
        elif rec["d"] in open_at:
            spans[rec["d"]].append((open_at.pop(rec["d"]), rec["t"]))
    for bot, start in open_at.items():
        spans[bot].append((start, math.inf))
    windows = [window for window in dream_windows(trace)
               if classes.get(window["bot"]) == CLASS_PALADIN and window["bot"] not in trace.humans]
    covered = sum(any(start <= min(window["start"] + DREAM_AURA_BY_MS, window["stop"]) <= stop
                      for start, stop in spans[window["bot"]])
                  for window in windows)
    return {"windows": len(windows), "covered": share(covered, len(windows))}


def suppressers_snared(trace: Trace, novaed: set[int] = frozenset()) -> dict:
    """Suppressers sampled, and the share a snare `cast` row aimed at or a Frost Nova reached (`novaed`)."""
    found = {guid for _, rows in live_snaps(trace) for guid in rows if trace.entries.get(guid) == SUPPRESSER}
    snared = {rec.get("tgt") for rec in trace.of("cast") if rec.get("sp") in SUPPRESSER_SNARES and not rec.get("tr")}
    return {"seen": len(found), "snared": share(len(found & (snared | novaed)), len(found))}


def bot_casts(trace: Trace, spells) -> list[dict]:
    """The untriggered `cast` rows of `spells` by bots."""
    return [rec for rec in trace.of("cast") if rec.get("sp") in spells and not rec.get("tr")
            and rec.get("s") in trace.roles and rec.get("s") not in trace.humans]


def suppressers_novaed(trace: Trace) -> dict:
    """Bot mages' Frost Nova casts and the suppressers within `NOVA_HIT_YD` of the caster in the snapshot
    nearest each (within `SAMPLE_GAP_MS`): a Frost Nova row has no target. `met` counts the suppressers
    first sampled alive while a bot mage holding their half was alive, `novaed` the share of them hit:
    None without a bot mage or such a suppresser."""
    snaps = live_snaps(trace)
    times = [when for when, _ in snaps]
    found = {guid for _, rows in snaps for guid in rows if trace.entries.get(guid) == SUPPRESSER}
    first: dict[int, tuple[int, int]] = {}
    for when, rows in snaps:
        for guid, row in rows.items():
            if guid not in first and trace.entries.get(guid) == SUPPRESSER and alive(row):
                first[guid] = (when, side_of_y(row[2]))
    classes = roster_classes(trace)
    sides = bot_sides(trace)
    dead = first_deaths(trace)
    mages = {guid for guid, klass in classes.items() if klass == CLASS_MAGE} - trace.humans
    met = {guid for guid, (when, side) in first.items()
           if any(side_at(sides.get(mage, []), when) == side and dead.get(mage, math.inf) > when for mage in mages)}
    casts = bot_casts(trace, FROST_NOVA)
    hit: set[int] = set()
    for rec in casts:
        index = bisect.bisect_left(times, rec["t"])
        near = [i for i in (index - 1, index) if 0 <= i < len(snaps) and abs(times[i] - rec["t"]) <= SAMPLE_GAP_MS]
        if not near:
            continue
        rows = snaps[min(near, key=lambda i: abs(times[i] - rec["t"]))][1]
        mage = rows.get(rec["s"])
        if mage:
            hit |= {guid for guid, row in rows.items() if trace.entries.get(guid) == SUPPRESSER and alive(row)
                    and math.hypot(row[1] - mage[1], row[2] - mage[2]) <= NOVA_HIT_YD}
    return {"seen": len(found), "casts": len(casts), "hit": hit, "met": len(met),
            "novaed": share(len(met & hit), len(met))}


def suppresser_waves(trace: Trace) -> list[dict]:
    """Per half-wave, a half's suppressers first sampled within `NOVA_WAVE_MS` of its first: `first`, `side`
    and `members`."""
    first: dict[int, tuple[int, int]] = {}
    for when, rows in live_snaps(trace):
        for guid, row in rows.items():
            if guid not in first and trace.entries.get(guid) == SUPPRESSER and alive(row):
                first[guid] = (when, side_of_y(row[2]))
    waves: list[dict] = []
    for guid, (when, side) in sorted(first.items(), key=lambda item: item[1]):
        wave = next((wave for wave in waves if wave["side"] == side and when - wave["first"] <= NOVA_WAVE_MS), None)
        if wave:
            wave["members"].append(guid)
        else:
            waves.append({"first": when, "side": side, "members": [guid]})
    return waves


def wave_reach(trace: Trace) -> dict:
    """Per role, `ranged` without hunters and `melee`, over the suppresser half-waves a living bot damage
    dealer of that role and half met at its first sample (`waves`): `stand`, the median over waves of those
    bots' median yards from her then; `cast_on`, the waves one of them cast on; `cast`, the median seconds
    from the first sample to that first cast; `yards`, the median yards from her of the suppresser cast on,
    in the last snapshot up to the cast."""
    classes = roster_classes(trace)
    dealers = {guid: role for guid, role in trace.roles.items()
               if guid not in trace.humans and (role == "melee" or (role == "ranged" and
                                                                    classes.get(guid) != CLASS_HUNTER))}
    sides = bot_sides(trace)
    snaps = live_snaps(trace)
    times = [when for when, _ in snaps]
    casts = sorted((rec for rec in trace.of("cast") if not rec.get("tr") and rec.get("s") in dealers),
                   key=lambda rec: rec["t"])
    found = {role: {"stand": [], "cast": [], "yards": []} for role in ("ranged", "melee")}
    for wave in suppresser_waves(trace):
        rows = snaps[bisect.bisect_left(times, wave["first"])][1]
        members = set(wave["members"])
        for role, out in found.items():
            living = [guid for guid, kind in dealers.items() if kind == role and guid in rows and alive(rows[guid])
                      and side_at(sides.get(guid, []), wave["first"]) == wave["side"]]
            if not living:
                continue
            out["stand"].append(median([her_dist(rows[guid]) for guid in living]))
            hit = next((rec for rec in casts if rec["t"] >= wave["first"] and rec["s"] in living
                        and rec.get("tgt") in members), None)
            if hit is None:
                continue
            out["cast"].append((hit["t"] - wave["first"]) / 1000)
            seen = snaps[bisect.bisect_right(times, hit["t"]) - 1][1].get(hit["tgt"])
            if seen is not None:
                out["yards"].append(her_dist(seen))
    return {role: {"waves": len(out["stand"]), "stand": median(out["stand"]), "cast_on": len(out["cast"]),
                   "cast": median(out["cast"]), "yards": median(out["yards"])} for role, out in found.items()}


def nova_waves(trace: Trace) -> list[dict]:
    end = icc.pull_end(trace)
    sides = bot_sides(trace)
    dead = first_deaths(trace)
    mages = sorted(guid for guid, klass in roster_classes(trace).items()
                   if klass == CLASS_MAGE and guid not in trace.humans)
    spans = holder_spans(trace, "vd.nova", end)
    casts = collections.defaultdict(list)
    for rec in bot_casts(trace, FROST_NOVA):
        casts[rec["s"]].append(rec["t"])
    hit = suppressers_novaed(trace)["hit"]
    rows = []
    for wave in suppresser_waves(trace):
        start = wave["first"]
        low, high = start - NOVA_LEAD_MS, start + NOVA_WINDOW_MS
        living = [mage for mage in mages
                  if side_at(sides.get(mage, []), start) == wave["side"] and dead.get(mage, math.inf) > start]
        if not living:
            continue

        def marks(mage: int) -> dict[str, int]:
            found: dict[str, int] = {}
            for value, begin, stop in spans.get(mage, []):
                if low <= begin <= high or (begin < low < stop and value in ("walk", "post")):
                    found.setdefault(value, max(begin, low) - start)
            return found

        mage = next((mage for mage in living if {"walk", "post", "cast"} & marks(mage).keys()), living[0])
        seen = marks(mage)
        rows.append({"first": start, "side": wave["side"], "count": len(wave["members"]),
                     "novaed": sum(guid in hit for guid in wave["members"]), "mage": mage,
                     **{value: seen.get(value) for value in ("walk", "post", "cast", "blocked")},
                     "spent": any(start - NOVA_SPENT_MS <= when < start for when in casts[mage]),
                     "died": dead.get(mage, math.inf) <= high})
    return rows


def nova_miss(row: dict) -> str:
    if row["novaed"]:
        return "-"
    if row["died"]:
        return "mage died"
    if row["spent"]:
        return "spent before"
    if row["cast"] is not None:
        return "missed"
    if row["blocked"] is not None:
        return "blocked"
    return "late" if row["walk"] is not None else "never posted"


def show_novas(trace: Trace) -> None:
    if refuse(trace, "NOVAS"):
        return
    rows = nova_waves(trace)
    if not rows:
        print("  no suppresser half-wave met a living bot mage of its half")
        return
    misses = collections.Counter(nova_miss(row) for row in rows if not row["novaed"])
    print(f"  {len(rows)} suppresser half-wave(s) with a living bot mage of their half, "
          f"{sum(1 for row in rows if row['novaed'])} with one novaed; misses: {counted(misses)}")
    print("  per half-wave: suppressers and those a bot Frost Nova reached, the mage, its first vd.nova walk, "
          "post, cast and blocked after first sight, and why none was reached\n")
    print(f"    {'first':>9}  {'half':<4}  {'supp':>4}  {'novaed':>6}  {'mage':<14}  {'walk':>6}  {'post':>6}  "
          f"{'cast':>6}  {'blocked':>7}  why")

    def secs(value: int | None) -> str:
        return f"{value / 1000:.1f}s" if value is not None else "-"

    for row in rows:
        print(f"    {clock(row['first']):>9}  {'west' if row['side'] == WEST else 'east':<4}  {row['count']:>4}  "
              f"{row['novaed']:>6}  {trace.name(row['mage']):<14}  {secs(row['walk']):>6}  {secs(row['post']):>6}  "
              f"{secs(row['cast']):>6}  {secs(row['blocked']):>7}  {nova_miss(row)}")


def slicked_suppressers(trace: Trace) -> set[int]:
    """Suppressers sampled alive inside a Frost Trap slick (`FROST_TRAP_SLICK`) standing in the same
    snapshot, by its reported radius, else `SLICK_YD`."""
    end = icc.pull_end(trace)
    hit: set[int] = set()
    for rec in trace.of("snap"):
        slicks = [(hz[1], hz[2], hz[4] if len(hz) > 4 and hz[4] else SLICK_YD)
                  for hz in rec.get("hz", []) if len(hz) >= 3 and hz[0] == FROST_TRAP_SLICK]
        if not slicks or not 0 <= rec["t"] <= end:
            continue
        hit |= {row[0] for row in rec.get("u", []) if len(row) > 7 and trace.entries.get(row[0]) == SUPPRESSER
                and alive(row) and any(math.hypot(row[1] - x, row[2] - y) <= radius for x, y, radius in slicks)}
    return hit


def trap_waves(trace: Trace) -> list[dict]:
    """Per suppresser half-wave (as `--novas` groups them) first sampled while a bot hunter lived: its
    suppressers slicked, and the first `vd.trap` `walk` and `cast` of any bot hunter after first sight
    (from 1 s before up to 15 s after), with that hunter."""
    end = icc.pull_end(trace)
    dead = first_deaths(trace)
    hunters = sorted(guid for guid, klass in roster_classes(trace).items()
                     if klass == CLASS_HUNTER and guid not in trace.humans)
    spans = holder_spans(trace, "vd.trap", end)
    hit = slicked_suppressers(trace)
    rows = []
    for wave in suppresser_waves(trace):
        start = wave["first"]
        low, high = start - NOVA_LEAD_MS, start + NOVA_WINDOW_MS
        if not any(dead.get(hunter, math.inf) > start for hunter in hunters):
            continue
        marks: dict[str, tuple[int, int]] = {}
        for hunter in hunters:
            for value, begin, _ in spans.get(hunter, []):
                if low <= begin <= high and (value not in marks or begin < marks[value][1]):
                    marks[value] = (hunter, begin)
        hunter = next((marks[value][0] for value in ("walk", "cast") if value in marks), None)
        rows.append({"first": start, "side": wave["side"], "count": len(wave["members"]),
                     "slicked": sum(guid in hit for guid in wave["members"]), "hunter": hunter,
                     **{value: marks[value][1] - start if value in marks else None for value in ("walk", "cast")}})
    return rows


def frost_traps(trace: Trace) -> dict:
    """Bot hunters' Frost Trap casts (`casts`) and the median yards from her of the caster in the nearest
    snapshot within `SAMPLE_GAP_MS` (`yards`); the half-waves of `trap_waves` (`waves`) and the share
    with a suppresser slicked (`slicked`), None without one."""
    snaps = live_snaps(trace)
    times = [when for when, _ in snaps]
    yards = []
    casts = bot_casts(trace, FROST_TRAP)
    for rec in casts:
        index = bisect.bisect_left(times, rec["t"])
        near = [i for i in (index - 1, index) if 0 <= i < len(snaps) and abs(times[i] - rec["t"]) <= SAMPLE_GAP_MS]
        hunter = snaps[min(near, key=lambda i: abs(times[i] - rec["t"]))][1].get(rec["s"]) if near else None
        if hunter:
            yards.append(her_dist(hunter))
    rows = trap_waves(trace)
    return {"casts": len(casts), "yards": median(yards), "waves": len(rows),
            "slicked": share(sum(1 for row in rows if row["slicked"]), len(rows))}


def show_traps(trace: Trace) -> None:
    if refuse(trace, "TRAPS"):
        return
    traps = frost_traps(trace)
    yards = f", median {traps['yards']:.1f} yd from her" if traps["yards"] is not None else ""
    print(f"  {traps['casts']} bot Frost Trap cast(s){yards}")
    for key in ("vd.trap", "vd.kiteslow"):
        total = sum(value_counts(trace, key).values(), collections.Counter())
        total.pop("none", None)
        print(f"  {key}: {counted(total)}")
    rows = trap_waves(trace)
    if not rows:
        print("  no suppresser half-wave met a living bot hunter")
        return
    print(f"  {len(rows)} suppresser half-wave(s) with a living bot hunter, "
          f"{sum(1 for row in rows if row['slicked'])} with one slicked")
    print("  per half-wave: suppressers and those sampled in a Frost Trap slick, the first vd.trap walk and cast "
          "after first sight and its hunter\n")
    print(f"    {'first':>9}  {'half':<4}  {'supp':>4}  {'slicked':>7}  {'walk':>6}  {'cast':>6}  hunter")

    def secs(value: int | None) -> str:
        return f"{value / 1000:.1f}s" if value is not None else "-"

    for row in rows:
        hunter = trace.name(row["hunter"]) if row["hunter"] is not None else "-"
        print(f"    {clock(row['first']):>9}  {'west' if row['side'] == WEST else 'east':<4}  {row['count']:>4}  "
              f"{row['slicked']:>7}  {secs(row['walk']):>6}  {secs(row['cast']):>6}  {hunter}")


def clouds_per_dream(trace: Trace) -> dict:
    """The median clouds reaching a bot per Dream State window it lived through to at least 19 s, on heroic
    only those it left under `STACK_CAP` stacks, a dream reaching the cap stopping its gathering by design;
    and apart (`capped`, `capped_median`) those of heroic windows entered at `STACK_CAP` stacks or more."""
    heroic = icc.difficulty(trace).endswith("H")
    rows = [row for row in dream_gains(trace) if not row["died"] and row["bot"] not in trace.humans
            and row["stop"] - row["start"] >= DREAM_FULL_MS]
    capped = [row for row in rows if heroic and row["entry"] >= STACK_CAP]
    free = [row for row in rows if not heroic or row["exit"] < STACK_CAP]
    return {"windows": len(free), "median": median([len(row["gains"]) for row in free]),
            "capped": len(capped), "capped_median": median([len(row["gains"]) for row in capped])}


def dream_masteries(trace: Trace) -> dict:
    """Bot paladins' Dream State windows, their Aura Mastery casts and those cast inside Dream State."""
    classes = roster_classes(trace)
    windows = [window for window in dream_windows(trace)
               if classes.get(window["bot"]) == CLASS_PALADIN and window["bot"] not in trace.humans]
    casts = [rec for rec in bot_casts(trace, {AURA_MASTERY}) if classes.get(rec["s"]) == CLASS_PALADIN]
    return {"windows": len(windows), "casts": len(casts),
            "inside": sum(dreaming(windows, rec["s"], rec["t"]) for rec in casts)}


def nitro_close(trace: Trace) -> dict:
    """Bot Nitro Boosts uses and the share with the chasing zombie sampled within `NITRO_CLOSE_YD`."""
    rows = nitro_uses(trace)
    sampled = [row for row in rows if row["yards"] is not None]
    return {"uses": len(rows), "close": share(sum(row["yards"] <= NITRO_CLOSE_YD for row in sampled), len(sampled))}


def pet_heals(trace: Trace) -> dict:
    """While a `vd.pet` hunter parks its pet and the last snapshot before holds that pet alive: bot
    paladins' Holy Lights on her or the pet (`lights`), the share on the pet (`pet`), those with a cast time
    (`timed`) and how many of them finished (`landed`): the casting column stayed set through
    `PET_CAST_SHARE` of the cast and the paladin cast nothing else meanwhile."""
    spans = []
    for holder in holder_spans(trace, "vd.pet", icc.pull_end(trace)).values():
        for value, start, stop in holder:
            kind, _, pet = value.partition(" ")
            if kind == "park" and pet.isdigit():
                spans.append((start, stop, int(pet)))
    pets = {pet for _, _, pet in spans}
    snaps = live_snaps(trace)
    times = [when for when, _ in snaps]

    def parked(when: int) -> bool:
        index = bisect.bisect_right(times, when) - 1
        rows = snaps[index][1] if index >= 0 else {}
        return any(start <= when < stop and pet in rows and alive(rows[pet]) for start, stop, pet in spans)

    her = next((guid for guid, entry in trace.entries.items() if entry == VALITHRIA), None)
    classes = roster_classes(trace)
    lights = [rec for rec in bot_casts(trace, HOLY_LIGHT) if classes.get(rec["s"]) == CLASS_PALADIN
              and rec.get("tgt") in pets | {her} and parked(rec["t"])]
    by_paladin: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if not rec.get("tr") and classes.get(rec.get("s")) == CLASS_PALADIN:
            by_paladin[rec["s"]].append(rec["t"])

    def finished(rec: dict) -> bool:
        stop = rec["t"] + rec["ct"] * PET_CAST_SHARE
        during = snaps[bisect.bisect_left(times, rec["t"]):bisect.bisect_left(times, stop)]
        bars = [rows.get(rec["s"]) for _, rows in during]
        return (bool(bars) and all(bar and len(bar) > 10 and bar[10] for bar in bars)
                and not any(rec["t"] < when < stop for when in by_paladin[rec["s"]]))

    timed = [rec for rec in lights if rec.get("tgt") in pets and rec.get("ct")]
    return {"parked": bool(spans), "lights": len(lights),
            "pet": share(sum(rec.get("tgt") in pets for rec in lights), len(lights)),
            "timed": len(timed), "landed": sum(finished(rec) for rec in timed)}


def guide_lines(trace: Trace) -> list[tuple[str, str, str, str]]:
    """`(tactic, verdict, measured, threshold)` per guide tactic."""
    lines = []
    chosen = picks(trace)
    lines.append(("kill order", verdict(chosen["order"], lambda v: v >= 0.75),
                  f"{pct(chosen['order'])} of {chosen['order_n']} damage dealer add samples on the first rank left",
                  ">= 75%"))
    skeleton = next((row for row in add_lives(trace) if row["kind"] == "skeleton"), None)
    life = median(skeleton["lives"]) / 1000 if skeleton and skeleton["lives"] else None
    lines.append(("skeleton life", verdict(life, lambda v: v <= 20),
                  f"median {life:.1f}s" if life is not None else "no skeleton gone", "<= 20 s"))
    tank_down = first_tank_death(trace)
    channel = suppressers(trace, tank_down)["channelling"]
    scope = f" up to the first tank death at {clock(tank_down)}" if tank_down is not None else ""
    lines.append(("suppressers on her", verdict(channel, lambda v: v <= 0.5),
                  f"mean {channel:.2f} channelling{scope}" if channel is not None else "-", "<= 0.5"))
    sides = halves(trace)
    held = any(sides[side] for side in sides)
    even = all(abs(sides[WEST][role] - sides[EAST][role]) <= 1 for role in ("tank", "melee", "ranged"))
    lines.append(("halves", "n/a" if not held else "PASS" if even else "FAIL",
                  "; ".join(f"{name} {counted(sides[side], ('tank', 'melee', 'ranged'))}"
                            for name, side in (("west", WEST), ("east", EAST))) if held else "vd.side never written",
                  "tanks, melee and ranged each within 1"))
    lines.append(("own half", verdict(chosen["side"], lambda v: v >= 0.8),
                  f"{pct(chosen['side'])} of {chosen['side_n']} samples with a choice on the bot's half", ">= 80%"))
    stands = tank_stands(trace)
    lines.append(("tank stand", verdict(stands["yards"], lambda v: v <= 5),
                  f"median {stands['yards']:.1f} yd from the pillar stand over {stands['samples']} held samples"
                  if stands["yards"] is not None else "no abomination on a bot tank with a half", "<= 5 yd"))
    lines.append(("abomination half", verdict(stands["own"], lambda v: v >= 0.75),
                  f"{pct(stands['own'])} of {stands['held']} first held by their half's tank, of those it was "
                  "free for", ">= 75%"))
    raid = raid_stand(trace)
    lines.append(("raid healer stand", verdict(raid["yards"], lambda v: v <= 6),
                  f"median {raid['yards']:.1f} yd over {raid['samples']} samples"
                  if raid["yards"] is not None else "no raid-duty sample", "<= 6 yd"))
    lines.append(("raid healer reach", verdict(raid["tanks"], lambda v: v >= 0.9),
                  f"{pct(raid['tanks'])} of tank samples within {HEAL_REACH:g} yd", ">= 90%"))
    spec = raid_healer_spec(trace)
    lines.append(("raid healer disc", "n/a" if spec["disc"] is None else "PASS" if spec["disc"] else "FAIL",
                  ", ".join(trace.name(guid) for guid in spec["raid"]) or "no raid-duty healer",
                  "casts Penance"))
    stacks = vigor(trace)
    lines.append(("stacks kept", "n/a" if stacks["peak"] is None else "FAIL" if stacks["lapses"] else "PASS",
                  f"{len(stacks['lapses'])} lapse(s), peak {stacks['peak'] or 0}", "0 lapses"))
    clouds = clouds_per_dream(trace)
    lines.append(("stacks per dream", verdict(clouds["median"], lambda v: v >= 6),
                  f"median {clouds['median']} cloud(s) over {clouds['windows']} full bot dream(s)"
                  if clouds["median"] is not None else "no full bot dream", ">= 6"))
    lines.append(("stack cap", verdict(clouds["capped_median"], lambda v: v <= CAPPED_CLOUDS),
                  f"median {clouds['capped_median']} cloud(s) over {clouds['capped']} full bot dream(s) entered at "
                  f"{STACK_CAP}+" if clouds["capped_median"] is not None else f"no full heroic bot dream entered at "
                  f"{STACK_CAP}+", f"<= {CAPPED_CLOUDS}"))
    carried = any(rec.get("sp") == TWISTED_NIGHTMARES and rec.get("d") not in trace.humans
                  for rec in trace.of("aura"))
    fallen = [row for row in nightmare_deaths(trace) if row["bot"] not in trace.humans]
    early = [row for row in fallen if tank_down is None or row["when"] < tank_down]
    lines.append(("dreamers alive", "n/a" if not carried else "FAIL" if early else "PASS",
                  f"{len(early)} bot death(s) to Twisted Nightmares{scope} ({len(fallen)} in the pull)"
                  if carried else "no Twisted Nightmares", "0 up to the first tank death"))
    takers = zombie_takers(trace)
    lines.append(("hunters on zombies",
                  verdict(takers["hunters"], lambda v: v >= 0.85 and not takers["taunts"]),
                  f"{pct(takers['hunters'])} of {takers['samples']} samples a bot hunter could take "
                  f"({pct(takers['all'])} of {takers['chased']} chase samples), {takers['shots']} Distracting "
                  f"Shot(s), {takers['elected']} election(s), {takers['taunts']} tank taunt(s)",
                  ">= 85%, 0 taunts"))
    landed = amplified(trace)
    lines.append(("amplify magic", "PASS" if landed is not None and landed <= AMPLIFY_BY_MS else "FAIL",
                  f"on her at {clock(landed)}" if landed is not None else "never cast on her", "by 1:00"))
    auras = dream_auras(trace)
    lines.append(("dream aura", verdict(auras["covered"], lambda v: v >= 0.8),
                  f"{pct(auras['covered'])} of {auras['windows']} paladin dream windows", ">= 80%, up 3 s in"))
    mastery = dream_masteries(trace)
    lines.append(("dream mastery",
                  "n/a" if not mastery["windows"] else
                  "PASS" if mastery["casts"] and mastery["inside"] == mastery["casts"] else "FAIL",
                  f"{mastery['inside']} of {mastery['casts']} Aura Mastery cast(s) in Dream State, "
                  f"{mastery['windows']} paladin dream window(s)", ">= 1, all in Dream State"))
    novas = suppressers_novaed(trace)
    snares = suppressers_snared(trace, novas["hit"] | slicked_suppressers(trace))
    lines.append(("suppressers slowed", verdict(snares["snared"], lambda v: v >= 0.5),
                  f"{pct(snares['snared'])} of {snares['seen']} snared, novaed or slicked at least once", ">= 50%"))
    lines.append(("suppressers novaed", verdict(novas["novaed"], lambda v: v >= 0.5),
                  f"{pct(novas['novaed'])} of {novas['met']} met by a living bot mage of their half within "
                  f"{NOVA_HIT_YD:g} yd of {novas['casts']} bot Frost Nova(s)" if novas["novaed"] is not None
                  else "no suppresser met by a living bot mage of its half", ">= 50%"))
    traps = frost_traps(trace)
    lines.append(("frost trap", verdict(traps["slicked"], lambda v: v >= 0.5),
                  f"{pct(traps['slicked'])} of {traps['waves']} suppresser half-wave(s) with a living bot hunter "
                  f"slicked, {traps['casts']} bot Frost Trap(s)" if traps["slicked"] is not None
                  else "no suppresser half-wave met a living bot hunter", ">= 50%"))
    boots = nitro_close(trace)
    lines.append(("nitro close", verdict(boots["close"], lambda v: v >= 0.75),
                  f"{pct(boots['close'])} of {boots['uses']} bot use(s) with the zombie within {NITRO_CLOSE_YD:g} yd",
                  ">= 75%"))
    bursts = burst_kicks(trace)
    lines.append(("acid burst kicked", verdict(bursts["kicked"], lambda v: v >= 0.75),
                  f"{pct(bursts['kicked'])} of {bursts['reachable']} with a ready bot mage or shaman in reach, "
                  f"{bursts['casts']} Acid Burst(s) in all" if bursts["kicked"] is not None
                  else f"none of {bursts['casts']} Acid Burst(s) with a ready bot mage or shaman in reach"
                  if bursts["casts"] else "no Acid Burst cast", ">= 75%"))
    pet = pet_heals(trace)
    landed = share(pet["landed"], pet["timed"])
    lines.append(("pet beacon", verdict(pet["pet"], lambda v: v >= 0.75 and (landed or 0.0) >= 0.8),
                  f"{pct(pet['pet'])} of {pet['lights']} paladin Holy Light(s) on the parked pet, {pct(landed)} of "
                  f"{pet['timed']} finished" if pet["parked"] else "no pet parked",
                  ">= 75% while parked, 80% finished"))
    return lines


def show_guide(trace: Trace) -> None:
    if refuse(trace, "GUIDE"):
        return
    print("  per guide tactic: PASS or FAIL against the threshold in brackets, n/a when the pull never tested it\n")
    for tactic, outcome, measured, threshold in guide_lines(trace):
        print(f"    {tactic:<20}  {outcome:<4}  {measured}  [{threshold}]")


def walked(trace: Trace) -> tuple[collections.Counter, collections.Counter]:
    """Bots' yards and minutes per role outside Dream State, in steps of `STEP_YD` between snapshots at most
    `SAMPLE_GAP_MS` apart."""
    windows = dream_windows(trace)
    yards: collections.Counter = collections.Counter()
    minutes: collections.Counter = collections.Counter()
    snaps = live_snaps(trace)
    for (before, old), (when, rows) in zip(snaps, snaps[1:]):
        if not 0 < when - before <= SAMPLE_GAP_MS:
            continue
        for guid in rows.keys() & old.keys() & trace.roles.keys() - trace.humans:
            if (not alive(rows[guid]) or not alive(old[guid]) or dreaming(windows, guid, when)
                    or dreaming(windows, guid, before)):
                continue
            step = apart(rows[guid], old[guid])
            minutes[trace.role(guid)] += (when - before) / 60000
            yards[trace.role(guid)] += step if STEP_YD[0] < step < STEP_YD[1] else 0.0
    return yards, minutes


def channelled(trace: Trace) -> float:
    """Seconds suppressers spent channelling on her, summed over them."""
    total = 0
    before = None
    for when, rows in live_snaps(trace):
        gap = min(when - before, SAMPLE_GAP_MS) if before is not None else 0
        total += gap * sum(trace.entries.get(guid) == SUPPRESSER and alive(row) and len(row) > 10
                           and row[10] == SUPPRESSION for guid, row in rows.items())
        before = when
    return total / 1000


def old_worms(trace: Trace) -> list[int]:
    """Per worm on tanks for over `OLD_WORM_MS` without a break: the ms it lived on past that."""
    tanks = {guid for guid, role in trace.roles.items() if role == "tank"}
    since: dict[int, int] = {}
    old: dict[int, int] = {}
    last: dict[int, int] = {}
    for when, rows in live_snaps(trace):
        for guid, row in rows.items():
            if ADD_KINDS.get(trace.entries.get(guid)) != "worm" or not alive(row):
                continue
            last[guid] = when
            if row[7] not in tanks:
                since.pop(guid, None)
            elif when - since.setdefault(guid, when) > OLD_WORM_MS:
                old.setdefault(guid, when)
    return [last[guid] - when for guid, when in old.items()]


def portal_entries(trace: Trace) -> dict:
    """Per bot dream: `walks`, the yards it walked to the portal since its last dream, and `late`, the ms from the
    wave's opening to its entry; of the dreams lived through, `aloft`, the yards over her floor at each one's end;
    and `first`, the clouds in each bot's first full dream."""
    orders: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok"):
            orders[rec["g"]].append((rec["t"], rec.get("by") or ""))
    tracks: dict[int, list[tuple[int, list]]] = collections.defaultdict(list)
    for when, rows in live_snaps(trace):
        for guid, row in rows.items():
            if guid in trace.roles:
                tracks[guid].append((when, row))
    opened = [row["open"] for row in waves(trace) if row["open"] is not None]
    since: dict[int, int] = {}
    seen = set()
    walks, late, aloft, first = [], [], [], []
    for dream in dream_gains(trace):
        bot = dream["bot"]
        if bot in trace.humans:
            continue
        track, given = tracks[bot], orders[bot]
        times = [when for when, _ in track]
        begin = max(since.get(bot, 0), dream["start"] - ENTRY_LOOK_MS)
        since[bot] = dream["stop"]
        yards = 0.0
        low, high = bisect.bisect_left(times, begin), bisect.bisect_right(times, dream["start"])
        for (before, old), (when, row) in zip(track[low:high], track[low + 1:high]):
            order = bisect.bisect_right(given, (before, chr(0x10FFFF))) - 1
            step = apart(row, old)
            if (order >= 0 and given[order][1] == PORTAL_ACTION and when - before <= SAMPLE_GAP_MS
                    and STEP_YD[0] < step < STEP_YD[1]):
                yards += step
        walks.append(yards)
        waited = [dream["start"] - when for when in opened if when <= dream["start"] + ENTRY_SLACK_MS]
        if waited:
            late.append(max(waited[-1], 0))
        if dream["died"]:
            continue
        after = bisect.bisect_left(times, dream["stop"])
        if 0 < after < len(track):
            (before, old), (when, row) = track[after - 1], track[after]
            part = (dream["stop"] - before) / max(when - before, 1)
            aloft.append(old[3] + (row[3] - old[3]) * part - FLOOR_Z)
        if bot not in seen and dream["stop"] - dream["start"] >= DREAM_FULL_MS:
            first.append(len(dream["gains"]))
        seen.add(bot)
    return {"walks": walks, "late": late, "aloft": aloft, "first": first}


def backout_figures(trace: Trace) -> dict:
    """What `BACKOUTS` judges, for one pull."""
    lives = {row["kind"]: row["lives"] for row in add_lives(trace)}
    yards, minutes = walked(trace)
    channel = suppressers(trace, first_tank_death(trace))["channelling"]
    pet = pet_heals(trace)
    settled = [hold["yards"] for hold in abomination_holds(trace) if hold["yards"] is not None]
    hits = [last_hit(death) for death in combat_deaths(trace)]
    duties = healer_duties(trace)
    return {**portal_entries(trace), "heroic": icc.difficulty(trace).endswith("H"),
            "lapsed": bool(vigor(trace)["lapses"]),
            "healers": sum(duties.get(death["g"]) == "portal" for death in combat_deaths(trace)),
            "kill": killed(trace), "ms": icc.pull_end(trace), "pet": pet["timed"], "landed": pet["landed"],
            "sprayed": sum(hit["aimed"] is False for hit in spray_hits(trace)["hits"]),
            "settled": len(settled), "off": sum(away > SETTLE_NEAR_YD for away in settled),
            "mauled": len(abomination_deaths(trace)["rows"]),
            "yards": dict(yards), "minutes": dict(minutes),
            "on_her": channel is not None and channel > 0.5, "channel": channelled(trace),
            "skeletons": lives.get("skeleton", []), "archmages": lives.get("archmage", []),
            "worms": old_worms(trace),
            "burst": sum(len(row["hit"]) for row in acid_bursts(trace)),
            "zombied": sum(bool(hit) and not hit[2] and trace.entries.get(hit[1]) == ZOMBIE for hit in hits),
            "skips": [skip["full"] for skip in portal_skips(trace)]}


def pace(rows: list[dict], role: str) -> float | None:
    minutes = sum(row["minutes"].get(role, 0.0) for row in rows)
    return sum(row["yards"].get(role, 0.0) for row in rows) / minutes if minutes else None


def a_kill(rows: list[dict], key: str) -> float | None:
    kills = [row[key] for row in rows if row["kill"]]
    return sum(kills) / len(kills) if kills else None


def pooled(rows: list[dict], key: str) -> list:
    return [value for row in rows for value in row[key]]


def slow_share(rows: list[dict]) -> float | None:
    lives = pooled(rows, "skeletons")
    return share(sum(life > SLOW_ADD_MS for life in lives), len(lives))


@dataclasses.dataclass(frozen=True)
class Backout:
    change: str
    name: str
    limit: str
    measure: Callable[[list[dict]], float | None]
    holds: Callable[[float], bool]
    form: Callable[[float], str]
    heroic: Callable[[float], bool] | None = None


def one_place(value: float) -> str:
    return f"{value:.1f}"


def one_pct(value: float) -> str:
    return f"{100 * value:.1f}%"


def whole(value: float) -> str:
    return f"{value:.0f}"


def seconds(value: float) -> str:
    return f"{value / 1000:.1f} s"


def average(values: list[float]) -> float | None:
    return sum(values) / len(values) if values else None


def average_middle(values: list[float]) -> float | None:
    return statistics.median(values) if values else None


def in_thirty(rows: list[dict], key: str) -> float | None:
    return 30 * sum(row[key] for row in rows) / len(rows) if rows else None


ROUND_21 = (
    Backout("1", "pet heals finished", ">= 80%",
            lambda rows: share(sum(row["landed"] for row in rows), sum(row["pet"] for row in rows)),
            lambda v: v >= 0.8, pct),
    Backout("2", "sprays on others a kill", "<= 5", lambda rows: a_kill(rows, "sprayed"), lambda v: v <= 5, one_place),
    Backout("2", "abominations off their place", "<= 25% over 8 yd",
            lambda rows: share(sum(row["off"] for row in rows), sum(row["settled"] for row in rows)),
            lambda v: v <= 0.25, pct),
    Backout("3", "abomination melee deaths, 30 kills", "<= 12",
            lambda rows: 30 * found if (found := a_kill(rows, "mauled")) is not None else None,
            lambda v: v <= 12, whole),
    Backout("4b", "melee yd a minute", "<= 270", lambda rows: pace(rows, "melee"), lambda v: v <= 270, whole),
    Backout("5", "ranged yd a minute", "<= 135", lambda rows: pace(rows, "ranged"), lambda v: v <= 135, whole),
    Backout("4b, 5", "suppressers on her failed", "<= 3 of 30 pulls",
            lambda rows: share(sum(row["on_her"] for row in rows), len(rows)), lambda v: v <= 0.1, pct),
    Backout("4b, 5", "suppresser seconds on her a kill", "<= 125", lambda rows: a_kill(rows, "channel"),
            lambda v: v <= 125, whole),
    Backout("4b, 5, 7", "skeletons over 15 s", "<= 15%", slow_share, lambda v: v <= 0.15, pct),
    Backout("4b, 5", "archmage median life", "<= 15 s", lambda rows: median(pooled(rows, "archmages")),
            lambda v: v <= 15000, seconds),
    Backout("4b, 5", "median kill", "<= 6:30", lambda rows: median([row["ms"] for row in rows if row["kill"]]),
            lambda v: v <= 390000, clock),
    Backout("6", "burst hits a pull", "<= 6", lambda rows: share(sum(row["burst"] for row in rows), len(rows)),
            lambda v: v <= 6, one_place),
    Backout("6", "zombie melee deaths, 30 kills", "<= 28",
            lambda rows: 30 * found if (found := a_kill(rows, "zombied")) is not None else None,
            lambda v: v <= 28, whole),
    Backout("8", "skipped portals full within 30 s", ">= 80%",
            lambda rows: share(sum(full is not None and full <= SKIP_FULL_MS for full in pooled(rows, "skips")),
                               len(pooled(rows, "skips"))),
            lambda v: v >= 0.8, pct),
)
ROUND_22 = (
    Backout("1", "yards a portal walk", "<= 13", lambda rows: average(pooled(rows, "walks")),
            lambda v: v <= 13, one_place),
    Backout("1", "entries over 3 s after the opening", "<= 1%",
            lambda rows: share(sum(ms > LATE_ENTRY_MS for ms in pooled(rows, "late")), len(pooled(rows, "late"))),
            lambda v: v <= 0.01, one_pct),
    Backout("2", "dreams ended over 3.5 yd up", "<= 1%",
            lambda rows: share(sum(up > ALOFT_YD for up in pooled(rows, "aloft")), len(pooled(rows, "aloft"))),
            lambda v: v <= 0.01, one_pct),
    Backout("2", "portal healer deaths, 30 pulls", "<= 4, heroic 12", lambda rows: in_thirty(rows, "healers"),
            lambda v: v <= 4, one_place, lambda v: v <= 12),
    Backout("3", "clouds in a healer's first dream", ">= 8.3, heroic 6.8", lambda rows: average(pooled(rows, "first")),
            lambda v: v >= 8.3, one_place, lambda v: v >= 6.8),
    Backout("3", "stacks kept failed, 30 pulls", "<= 3", lambda rows: in_thirty(rows, "lapsed"),
            lambda v: v <= 3, one_place),
    Backout("all", "pulls past 5:10, 30 pulls", "<= 10, heroic 7",
            lambda rows: 30 * share(sum(row["ms"] > LATE_KILL_MS for row in rows), len(rows)),
            lambda v: v <= 10, one_place, lambda v: v <= 7),
    Backout("all", "median kill", "<= 5:16, heroic 5:01",
            lambda rows: average_middle([row["ms"] for row in rows if row["kill"]]),
            lambda v: v < 317000, clock, lambda v: v < 302000),
)


def print_backouts(rows: list[dict]) -> None:
    for number, backouts in ((21, ROUND_21), (22, ROUND_22)):
        print(f"    round {number}")
        for backout in backouts:
            value = backout.measure(rows)
            holds = backout.heroic if backout.heroic and rows[0]["heroic"] else backout.holds
            print(f"    {backout.change:<8}  {backout.name:<34}  {verdict(value, holds):<4}  "
                  f"{backout.form(value) if value is not None else '-':>8}  [{backout.limit}]")
    kills = sum(row["kill"] for row in rows)
    worms = pooled(rows, "worms")
    print(f"    {len(rows)} pull(s), {kills} kill(s); in all pulls {sum(row['mauled'] for row in rows)} abomination and "
          f"{sum(row['zombied'] for row in rows)} zombie melee deaths, {sum(row['settled'] for row in rows)} "
          f"abominations settled, {sum(row['pet'] for row in rows)} pet heals, {len(pooled(rows, 'skips'))} portal "
          f"wave(s) skipped, {len(worms)} worm(s) over 10 s on tanks"
          + (f", dead a median {seconds(median(worms))} later" if worms else ""))


def show_backouts(trace: Trace) -> None:
    if refuse(trace, "BACKOUTS"):
        return
    print("  per change: this pull's figure and the limit over 30 pulls it is taken back at; one pull "
          "decides nothing, pool them with --window\n")
    print_backouts([backout_figures(trace)])


def window_row(path: pathlib.Path) -> tuple[dict, list[tuple[str, str]]]:
    trace = Trace(path)
    return backout_figures(trace), [(tactic, outcome) for tactic, outcome, _, _ in guide_lines(trace)]


def show_window(arguments: list[str]) -> int:
    parser = argparse.ArgumentParser(description="--backouts and the --guide fails over a window report's pulls")
    parser.add_argument("--window", action="store_true", required=True)
    parser.add_argument("--traces", type=pathlib.Path, default=LOG_ROOT)
    parser.add_argument("--jobs", type=int, default=1, help="traces read at once")
    parser.add_argument("reports", type=pathlib.Path, nargs="+")
    args = parser.parse_args(arguments)
    for report in args.reports:
        comps = {found[2]: found[1] for found in REPORT_PULL.finditer(report.read_text(encoding="utf-8"))}
        names = sorted(name for name in comps if (args.traces / name).is_file())
        with ProcessPoolExecutor(args.jobs) as pool:
            pulls = dict(zip(names, pool.map(window_row, [args.traces / name for name in names])))
        print(f"{report.stem}: {len(pulls)} of {len(comps)} pulls read")
        kinds = sorted(set(comps.values()))
        for comp in ("all", *(kinds if len(kinds) > 1 else ())):
            rows = [figures for name, (figures, _) in pulls.items() if comp in ("all", comps[name])]
            if rows:
                print(f"  {comp}")
                print_backouts(rows)
        verdicts = [row for _, guide in pulls.values() for row in guide]
        fails = collections.Counter(tactic for tactic, outcome in verdicts if outcome == "FAIL")
        graded = collections.Counter(tactic for tactic, outcome in verdicts if outcome != "n/a")
        print("  --guide fails  " + (", ".join(f"{tactic} {n}/{graded[tactic]}" for tactic, n in fails.most_common())
                                     or "none"))
    return 0


SECTIONS = (
    ("health", "her health: start, when she first reached each tenth, peak, last", show_health),
    ("chase", "each zombie: time at a player's run speed, snares, kills", show_chase),
    ("tanks", "each tank's death: its yards from her and the raid healer, the healing it took", show_tanks),
    ("nightmares", "each Twisted Nightmares death: in or out of Dream State, its cause, stacks, the damage "
     "against the healing it got by source", show_nightmares),
    ("stacks", "portal healers by their stacks: Twisted Nightmares taken against healing, deaths, casts on her",
     show_stacks),
    ("waves", "each portal wave, its claims and who went through", show_waves),
    ("dream", "each Dream State window, the flight rules and the shared cloud", show_dream),
    ("vigor", "each Dream State window: stacks in and out, clouds reaching the bot, time per flight rule",
     show_vigor),
    ("lapses", "each stack lapse: stacks lost, in or out of Dream State, the dream before's last cloud and "
     "dreamer heal time", show_lapses),
    ("heal", "which healers heal the raid and which take portals", show_heal),
    ("mana", "each healer's casts on her, when it ran dry, and the Innervates", show_mana),
    ("adds", "resolver tiers per bot, damage dealers' time on each, abominations' tanks", show_adds),
    ("abominations", "each abomination melee death and the tank holding it; where each abomination settled",
     show_abominations),
    ("spray", "Gut Spray hits on its target and bystanders, its kills, spray dodges", show_spray),
    ("suppressers", "per minute, suppressers alive and channelling on her; their median life, when their half's "
     "damage dealers met them and their health once channelling", show_suppressers),
    ("lives", "per add kind, its life, its melee kills, the killers' age, how long bots targeted them and the "
     "kills with an add ahead in the kill order near her", show_lives),
    ("zombies", "kites, snares, kicks, freedom, dodges and void steps per bot", show_zombies),
    ("push", "the push window, lust, Guardian Spirit and Beacon of Light", show_push),
    ("nitro", "each Nitro Boosts use: the kite and chasing zombie then, zombie deaths with boots spent",
     show_nitro),
    ("bursts", "each Acid Burst cast: its kick, the players it hit and the ready bot mages and shamans in reach",
     show_bursts),
    ("novas", "each suppresser half-wave with a living bot mage of its half: its Frost Nova post and why none "
     "reached them", show_novas),
    ("traps", "bot Frost Traps, trap walks and kite slows; each suppresser half-wave with a living bot hunter "
     "and its suppressers slicked", show_traps),
    ("defensives", "tank buttons and calls to a human tank", show_defensives),
    ("cheats", "cheat uses in this pull", show_cheats),
    ("guide", "each guide tactic: its measured value, pass or fail", show_guide),
    ("backouts", "the figures rounds 21 and 22 are judged by, each with its limit", show_backouts),
)


def main() -> int:
    if "--window" in sys.argv[1:]:
        return show_window(sys.argv[1:])
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

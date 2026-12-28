#!/usr/bin/env python3
"""Read a Professor Putricide pull from a RaidObs trace: the adds, the abomination, the plagues, the dodges.

    professor_putricide.py <file>            every section
    professor_putricide.py <file> --summary  the banner, --wear and --bursts
    professor_putricide.py <file> --phases   pp.phase, 1 to 3
    professor_putricide.py <file> --bursts   each Ooze Eruption and Expunged Gas: players hit, deaths, per-hit damage
    professor_putricide.py <file> --adds     each Volatile Ooze victim and its stack, each Gas Cloud bloat
    professor_putricide.py <file> --abom     the driver, its first drink walk and a cast it held from the pull, duties, Slime Puddle damage on it, rides with the tank death an exit followed, each Regurgitated Ooze cast with its cloud's chase or the exit cancelling it
    professor_putricide.py <file> --puddles  each puddle pair's estimated stacks as the next pair shows, the eats on it and the abomination's energy as it landed, the live puddles every 30 s, the abomination's time near full energy
    professor_putricide.py <file> --chases   each Gaseous Bloat: the gap to its cloud, the slow, the abomination's energy, the end, heals first, Ice Block, the kite legs turned back, a slowed kite boxed in
    professor_putricide.py <file> --transition  his phase 2 transition: the ride from his 85% to his resuming, its first 50 s of chases and deaths, the saved puddle, its cloud
    professor_putricide.py <file> --catches  each caught kiter second by second: gap, spot, branch, nearest slime and gas bomb
    professor_putricide.py <file> --plague   Mutated Plague stacks, swaps and sharer models, heroic Unbound Plague
    professor_putricide.py <file> --dodges   each dodge by hazard and how it went
    professor_putricide.py <file> --walks    the encounter's walks refused behind another walk, and the stackers held up
    professor_putricide.py <file> --reach    each ooze stacker's distance to the victim as the adhesive landed, and who the eruption hit
    professor_putricide.py <file> --wear     up to the first death: damage taken by source, healing, Transformation uptime; eruption deaths' health
    professor_putricide.py <file> --healers  up to the first death: each healer's time moving by the raid's health, the walks, its healing still and moving; up to the first tank death, their time past heal distance of the player he hits
    professor_putricide.py <file> --spots    the boss spot, his hold point's moves, the share of time each stand took by role
    professor_putricide.py <file> --steps    walks turned back beside a slime by role and walk, and their streaks
    professor_putricide.py <file> --drag     phase 3: the boss spot's moves, and the tank he hits walking with him at its back
    professor_putricide.py <file> --gate     each hold before a transition: its states with his health, adds and the abomination's energy, the experiments cast, the adds up as he crossed
    professor_putricide.py <file> --guide    one line per video guide tactic, pass or fail against its rule
    professor_putricide.py <file> --cheats   this encounter's cheat uses
    professor_putricide.py <file> --ahead    phase 3: the heals timed before his swings and the instants on a tank they would kill, the tanks his swings killed and the health they left
    professor_putricide.py --ahead --window <report or trace>...  the same over a set of pulls, against the old ones
    professor_putricide.py --window [--traces <folder>] <report>...  the --guide fails and the pooled figures of a
                                                          window report's pulls, by size and composition

What the generic views miss here:

- **`pp.phase` comes from his health**, the thresholds his own DamageTaken hook tests: 1 above 80%,
  2 above 35%, 3 at 35% and under, and never falls back when a Mutated Plague's removal heals him over
  35%. Older traces note that heal as a step back to 2, so `--guide` reads only its rises. It is per bot,
  so a step starts at the first bot to note it.
- **`pp.target` is per bot**: `skull`, `ooze`, `cloud`, `boss`, `brake` (held off him, nothing else to
  hit), `variable ooze`/`variable cloud`/`variable boss` on a 25H intermission.
- **`pp.stack` is per bot, the rooted Volatile Ooze victim it is called to**, `none` otherwise: those already
  within 9 yd of it and of the point the ooze erupts at, then the nearest who can arrive in time, 12 with
  everyone else there, until the ooze picks again. Melee stay on the ooze and never note one. The 422.3 line
  counts a called bot late when the eruption on that victim leaves it out.
  **`pp.stay` is per bot, the ooze whose victim it last stood on or was**, held where it stands until that
  ooze dies; `0` is a release.
- **`pp.kite` is per bloated bot**, the branch of each leg of a route planned for the bloat's remaining
  time with the cloud's chase simulated along it: `hold` (standing, free to cast, a way out left past the
  cast), `route` (the smallest gap on it 16+ yd), `thin` (under 16 yd, nothing better found), `none` (no leg
  on the floor), `locked` (the walk was refused). `--chases` counts a chase's accepted kite walks heading
  against the one before.
- **`pp.driver` is the abomination's driver, `pp.abom` its duty**: `drink`, `spit <unit>` (Regurgitated
  Ooze), `eat <puddle>`, `trim <puddle>` (the saved slime eaten down to its leftover), `slash <unit>`,
  `exit` (a riding tank leaving to pick him up),
  `close <unit>` (driving at a chasing cloud past spit range with a spit held), `leave` (driving out of a
  puddle with nothing to hit), `none`. An eat still slashes whatever add or him is in melee reach. A damage
  dealer drives when no bot tank is free. `--abom` names the tank whose death an exit followed and how soon
  it stood up again, a soulstone's rise reading 0.2-0.6 s, and splits the Slime Puddle damage on the
  abomination by the duty noted before each tick: from the puddle an `eat` or `trim` names; from another
  whose estimated radius covers every spot within the meal's eating depth (its estimated radius less 1.5 yd,
  1 to 13) of the meal's centre; or neither. It counts the Eat Ooze casts at over 96 energy in the
  snapshot before, whose 4 energy overflows 100.
- **`pp.reserve` is the saved slime**, `0` none: of the first pair the one farther from the room's centre,
  if it lies within 8 yd of the wall stack W, else a later pair's, 20+ yd off his table; settled 1.5 s after
  the pair. Bitten from 7.5 yd down to about 5, at full energy too, by an abomination 1.5 yd inside its edge
  but 13 yd from its middle at most; eaten whole from 35% (on normal from the 37% hold, since Tear Gas stuns
  the rider). The 422.7 line pools phase 2: the Eat Ooze casts within 16 yd of a live slime's middle and the
  saved one's estimated radius per snapshot.
- **`--puddles` estimates stacks**, which no row carries: 7 at a puddle's first snapshot, +1 every 1.5 s to
  50 but none while Tear Gas stuns the raid (the players' auras merged, each 20 s at most), 3 off per Eat
  Ooze cast put on the live puddle nearest the abomination's snapshot before it, none if its middle is over
  16 yd away: the spell reaches 15; the radius is 2.5 yd × (1 + 0.2 × stacks). A puddle is gone at the first
  snapshot without it.
- **`pp.swap` is per tank, sharer or guard**: `take` before the next Mutated Plague, `share` (a damage
  dealer taking one), `back` (a tank taking him back from it), `pickup` off anyone else (a Death Knight or
  paladin damage dealer when no tank is left), `none`. `pp.sharehp` is the health share a would-be sharer's
  model leaves it after one application, in steps of 5; under 25 it is passed over. `pp.brake` holds the
  bots past 90% of the holder's threat, or of `pp.waiter`'s while he has no target: the tank that last held
  him, waiting for him in phase 3.
- **`pp.plague` is per bot**: a carrier's `hold`, `clear` (stepping off everyone), `pass` (walking onto its
  receiver), `stoned` (soulstoned under `Playerbots.IccPutricideSoulstone`: keeping clear, never passing);
  `receive`, a receiver walking onto its carrier, one over 12 yd off or one that can't walk (his holder, the
  rooted ooze victim, a rider); `none`. `pp.receiver` is keyed on the carrier, its value the receiver; `pp.stoner` is keyed on the
  carrier, its value the warlock bot due to soulstone it.
- **`pp.cover` is the paladin dealt a raid cover**, its value 1 Aura Mastery, 2 Divine Sacrifice: one
  before each Ooze Eruption, then in phase 3 three Divine Sacrifices to one Aura Mastery from 3 Mutated
  Plague stacks. `pp.healfirst` is per healer, the plague holder or slowed cloud's kiter it heals first; `pp.pet`
  per hunter or warlock, the chasing ooze its pet is sent on.
- **`pp.dodge` is `<hazard> <branch> <yards>`**: hazard `puddle`, `gas`, `blast`, `goo`, `cloud` (off a
  cloud about to re-pick; in a heroic transition, melee hit a new one up to 1.5 s into its first Gaseous
  Bloat cast), `carrier` or `eruption` (a slot healer off a rooted victim's side toward its ooze); branch
  `stand` (on in a straight line to its held stand), `move`, `tight` or `cross`; `hold`, `<hazard> none`,
  `<hazard> locked`, `pinned`.
- **A Regurgitated Ooze shows only as its `cast`**: `aura` rows are written for players alone, so the
  slow landing on a cloud leaves none. `--abom` names the bloated player the cloud was chasing at the
  cast, `no victim` when it was still spawning or re-picking, which wastes the 20 s slow.
- **`--bursts` groups `dmg` rows** of one Ooze Eruption or Expunged Gas within 300 ms: an eruption is
  shared among everyone within 10 yd of the ooze, so its players hit is the stack that made it; an
  Expunged Gas names the kiter it caught and the bloat stacks left, which set its damage.
- **`--transition` times his 80% transition from `pp.phase`**, his 85% from his snapshot health and his
  resuming from his first melee swing 10 s or more after 80%, since a transition stops his swings. The ride
  is the abomination's snapshots spanning each mark, its energy the one before 80%. The saved puddle's
  eats run to the spit hold's end of the transition (below). Its cloud is the first born within 15 s of
  80%: gone at its first snapshot without it or at 0 health, dead if that or its last health was 5% or
  under, else despawned (a wipe); the Gas Variable bots in reach are counted per
  snapshot until it dies or he resumes; the damage on it splits each player's `dealt` growth between
  snapshots, credited to the snapshot target before, by the player's Variable aura then (both drop as he
  resumes); each bloat's kiter is measured to the living ranged and healer bots' coordinate median.
- **`--walks` reads `move` rows refused with `r=wait`**: the bot was still booked on another walk at
  the same priority or higher, named by its last accepted move.
- **`--reach` reads positions off the snapshot** before each adhesive landed: a stacker is a bot that
  noted standing on that victim before the eruption, and the eruption's hits say who arrived.
- **`pp.slotheal` is the set of healers who keep their places**, never stacking on an ooze victim: two
  healer bots not busy elsewhere, kept until they are. `--guide` checks the rule off each eruption's hits
  instead, which should miss two living healer bots, one dead earlier living again once a later snapshot
  shows it with health.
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
- **`pp.spot` is the boss spot**: 1 the room's centre, 2-9 the ring at 8 yd from 0 degrees, 10-17 the
  ring at 16 from 22.5, each in steps of 45, 18-33 the wall ring at 31 yd from 0 degrees in steps of 22.5,
  34 his table (phase 3 only, the tank at the drink stand), 35 the hold point, 36 the wall stack W. **`pp.wall`**
  is `1` while the raid holds W, from the pull to the first slime (16 s at most). **`pp.hold` is the hold
  point** of phases 1-2 and the transitions: first and in a transition 3.5 yd off the saved slime's edge toward
  where the green ooze appears, 10 yd from that at most; then he stays until a slime, a bomb or closing ground
  fouls it, or no line of tank and melee stays clear there, and goes to the nearest clear point. Phase 3 opens
  on 34 once he drinks (heroic) or resumes: he leaves a spot only with a slime within 2.5 yd, a bomb within 9 or
  no clear line 2 yd ahead of the slimes, for the clear spot nearest it, the one farther from every puddle and
  bomb on a tie, and never back.
  **`pp.stand` is per bot, the kind of stand it holds**: `wall`, `opening`, `tank`, `melee` (the nearest clear
  point behind him in reach; in a heroic transition with nothing to hit, 5 yd round where the ooze appears, on
  normal the hold point), `round` (its target behind or beside a slime: the nearest clear point in reach of it,
  else the slime's edge), `reach`, `place`, `stay`, `none`.
  **`--drag` reads his snapshot row's target** as the holder from his first phase 3 swing, each snapshot
  standing until the next: the holder walks with him at its back while its moving flag is set and his
  bearing lies over 90 degrees off its facing, as the core's melee roll reads it (no dodge, parry or
  block from behind); a holder backing away from him faces him. His melee rows on the holder fall in the
  snapshot before them. Its yards run spot to spot, not the walk.
  Each caster and healer bot off a stack keeps a place at every phase and difficulty, wherever its last dodge,
  throw or stack left it; it walks only to a place it picked:
  **`pp.place` is per bot, `<rule> <yd> #<n>`** each time its place breaks and it picks another, the
  rule `room`, `home` (a heroic transition: 14 yd of (4364.6, 3225.6), picked within 9, until he is due back
  at his table), `reach` (its target, a live ooze or him, 30 yd, hunters 35; a healer's, his holder, 34.5),
  `puddle`, `gas`, `blast`, `goo`, `spread` (heroic, 4.5 yd from another bot's place, only with an Unbound
  Plague carrier within 10 yd) or `closing` (slimes about to cut it off from the floor he is held on), the walk
  in yards and its count of picks this pull.
  **`pp.wade` is per bot**, `1` as it crosses slime in one go with no dry way round to its spot.
  **`pp.petsfree`** is `1` once a tank held him 2 s, or 5 s from the pull: until then pets stay passive
  with their positive autocasts off (`pp.petbuffs` per bot, `held` or `free`), from the pre-pull on.
  **`pp.openlead`** is the ms the walk to W had been free at the pull (`0` never),
  **`pp.openheld`** its last wait (`0` none, `1` a dead member, `2` a fresh login, `4` a Ritual of Souls
  portal, `5` never checked).
- **`pp.rejuv` is the restoration druid bot** keeping Rejuvenation on the ridden abomination under 92
  energy, `0` none. **`pp.circle` is per warlock bot**, `1` while its Demonic Circle stands.
- **`pp.gate` is the hold before a transition**, from his 84% in phase 1 on heroic and 37% in phase 2 at
  every difficulty (39% from `55efd424b` through `31f80dc48`): `0` off, `1` an ooze or cloud alive, `2` an Unstable
  Experiment landing or due before the push would cross, `3` pushing, `4` (heroic 84% only) the abomination
  short of 90 energy, `5` (heroic phase 1 only) open: above 83% with no add up, the damage dealers
  and the slash stay on him. The push's time to the line comes from his own health loss over the last 20 s
  the raid was on him (no add, no hold), 5 s of it at least; `1` ends with the add or 60 s after it
  appeared; from 120 s after the gate began only a cast under 8.5 s old holds. While `1`, `2` or `4` the
  abomination stops swinging at him too and every damage dealer is in `pp.brake`; `--guide` gives the time
  held and the health he lost in it. `--gate` splits each hold, its states up to the crossing, into spans
  with his snapshot health, the snapshot adds and the abomination's energy as each began, and names the
  experiments cast from the hold's start to the crossing and the adds up at it.
- **`--guide` reads the trace, not the probes, where it can**: the transitions off `pp.phase`, snapshot
  adds and the boss's own experiment `cast` rows (the heroic transition's triggered pair excluded); the
  ride off the abomination's snapshots, from the pull; the stack side off stacker positions before each
  eruption against the bearing to his table; share taunts, Hand of Protection, Pain Suppression and Feign
  Death off `cast` and `aura` rows. A line numbered by its decision reads that decision's tactic. A bare
  share taunt fails only while the sharer was free of Forbearance and the Avenging Wrath marker and some
  living paladin bot had cast no hand in 5 min; for Pain Suppression, some living priest bot that cast it
  or Penance this pull had cast none in 3 min. An eruption on a hunter fails only with no Feign Death in the 30 s
  before it and the hunter rooted 1 s or more before it, since an adhesive landing within the ooze's reach
  erupts in the same tick and leaves no `aura` row of its landing. A rooted mage or warlock bot counts only
  with its ooze 15+ yd off in the snapshot before the root and the root lasting 1 s or more: a mage that
  cast no Blink in the 15 s before or during it fails, unless none of its bearings (0 to ±90 degrees off
  straight away, in steps of 22.5) lands 20 yd on inside the room's 42 yd and 5 yd farther from the ooze,
  puddles left out; and so does a jump whose snapshot 1 s on leaves it no farther from the ooze. An
  eruption fails its cover only when no Divine Guardian was up and a paladin bot that gave one or was
  dealt one this pull stood within 26 yd of the victim at 50%+ health, not driving, its Divine Sacrifice
  off its 2 min cooldown. The ride's share runs to phase 3 or the first
  pickup exit (`pp.abom` `exit`), whichever comes first. The kite fails on a catch above 2 stacks, as
  `--chases` reads it. Kiters healed fails on a death inside a Gaseous Bloat with a spit on its cloud in
  the 20 s before, whatever killed the kiter; a death under an unslowed cloud is counted apart. The
  abomination out of puddles fails on 10%+ of its Slime Puddle damage from neither its meal nor one
  covering every spot it could eat that from, as `--abom` splits it. The boosts line reads each Nitro
  Boosts, Sprint or Dash speed aura on a bot against its Gaseous Bloat's cloud in the snapshot before, 20 yd
  between centres at most (12 yd off the cloud's 6.6 yd reach, 1.5 slack); one on a bot with no bloat is
  off a kite. The 83% line, heroic only, reads each snapshot pair up to 80% with him over 83% to 84% and no
  ooze or cloud alive: a living melee or ranged bot counts as hitting him with him its target and its
  `dealt` growing to the next snapshot; slashes on him in those spans are counted. The melee line counts the
  living melee bots within 12 yd of him by whether a live slime's estimated radius covers them. The
  Rejuvenation line counts the ridden abomination's snapshots under 92 energy within 15 s after a
  restoration druid bot's Rejuvenation cast on it. The circle line reads each warlock bot's first
  `pp.circle`, written from the pull, and counts Demonic Circle summons cast in phase 3.
  Puddle pairs group puddles by first snapshot, a new pair from one seen over 6 s after the last pair's
  start; a pair counts while one ride runs from within 10 s of its start to the next pair's, in phases 1-2,
  and fails on any of its puddles still seen as the next pair shows, with its estimated stacks then; a
  saved slime is left out: one `pp.reserve` named unless the next one named is of its own pair. The wall
  slime line follows the first pair's saved one to 35%, its estimated radius over those snapshots. The cloud
  pick line reads each Gaseous Bloat landing against the ridden abomination's energy in the snapshot before,
  up to his resuming after 35%: under 45 it can't spit, unridden counting as 0. The ooze spawn line measures
  him from (4380.4, 3206.6), where the ooze appears and stands 4 s, 10 yd in from its vessel, from the first
  pair's landing to 35%, between 80% and his resuming left out. The
  steps line reads each accepted walk over 0.5 yd against the bot's last one within 3 s, the dodge one of the
  two: turned back when the headings are over 101 degrees apart with the bot within 6 yd of a live slime's
  estimated edge, a streak running while they come 4 s apart or less. The kiter line reads every Gaseous
  Bloat: snapshots from 3 s in with the kiter within 15 yd of another player's Volatile Ooze root, its
  accepted kite walks heading within 60 degrees of a cloud under 30 yd off, and the eruptions that hit it
  from 3 s in, since a bloat can land on a sharer.
  The slash while eating reads each Eat Ooze cast with the abomination's snapshot target in reach, 8 yd for
  him and 5.5 for an ooze or cloud (slashes on adds land a median 4 yd off, the core's melee range at least
  5), a Mutated Slash within 1 s either side passing it, n/a with no such eat. The heroic transition lines
  start at each 80%/35% rise: the living ranged and healer bots' distances to his table at the 35% one's
  first Volatile Ooze cast; melee and tank bot hits on a cloud against
  each Gaseous Bloat cast it starts, 2.5 s in allowing 1 s to walk off; and at a transition's first pick of
  each new cloud, every living melee or tank bot without Ooze Variable within 15 yd of it in the snapshot
  before must hit it from 1 s before the cast to 1.5 s in. The ooze spit hold covers phase 1, his 80%
  transition until he resumes (from 10 s on, his first swing, his first snapshot with his target within
  8 yd, or 10 s after his target first shows, whichever is first: a swing the tank avoids writes no `dmg`
  row), his first snapshot at 37% to 35% and his 35% transition; the Bloodlust line the last Tear Gas removal within
  50 s of 35%, else his first swing 10 s on.
  The 422 lines pool: `--window` adds their counts up over the pulls. Their walks are each snapshot gap up to
  2 s of a living bot seen at both ends, straight between them, with no Gaseous Bloat on it, not riding and
  no eruption hit on it in the 2 s before; phases and transitions split at his crossings and his return.
  422.2 reads the healers against his snapshot target, a tank, over his first 10 s back.
  The r42 lines, only in `--window`, take each snapshot gap up to 1 s in phases 1-3 that a damage dealer bot
  crossed at 1-12 yd a second, its last walk that went through `icc putricide stand`, the melee with him as target
  within 11.8 yd. The first counts casts it started itself in gaps with two such gaps on either side; the second,
  the melee gaps whose direction lies over 60 degrees off him. A cast turns a bot, so its facing says nothing.
  The r43 lines, only in `--window`: an Unbound Plague pass runs from its carrier's first `pass` note to the
  aura's end; a kiter's blast is a Choking Gas Explosion hit on it between a Gaseous Bloat landing and ending.
  The taunt range line reads each unit's own last snapshot row up to 5 s old, 1.5 s before each phase 3
  Mutated Plague application after the first, judging only those with him and another living tank bot
  seen: no swap comes before the first, and on normal it lands 0.1-1.5 s after Tear Gas lets the raid move.
  The phase 3 table line runs from his first phase 3 swing to the first snapshot where a live puddle's
  estimated radius reaches within 11 yd of his table, n/a when that comes first.
  The stack-out line counts apart the hits on a victim, in the snapshot before, whose stack ring (1.5, 2.75
  and 4 yd round it at 16 bearings) lies wholly past the room's 42 yd, as by his table.
  The stillness line sums phases 1-2 snapshot gaps up to 2 s per living ranged or healer bot seen at both
  ends, moving by the later one's flag, yards straight between them. The ooze reach line counts each living
  ranged bot in a phases 1-2 snapshot with a live Volatile Ooze, leaving out a kiter, a rooted victim, a Gas
  Variable bot and a rider (within 1 yd of a live abomination), judged off a stack (`pp.stack` `none`). The
  wall lines measure from W (4399.0, 3231.5): the living bots, his snapshot target and `pp.driver` left out,
  from the pull to the first slime's first snapshot, then where the first pair lay. The first damage line
  takes a damage dealer bot's first damage as its `dealt` first growing past its first snapshot's; the first
  target line his first snapshot target in it, a pet one with an owner: with the raid 50 yd off he turns to
  whoever drew him, often a healer, until the tank's taunt or first hit. The phase 3 line runs from his first
  swing 10 s or more after 35% to the pull's end, the raid's damage as each player's `dealt` growth over it.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import functools
import math
import pathlib
import re
import statistics
import sys
from concurrent.futures import ProcessPoolExecutor
from typing import Callable, NamedTuple

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import icecrown_citadel as icc  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.healing import BURST_RAID_ALIVE, Judge, judged_row, judged_window, show_judged  # noqa: E402
from raidobs.hits import health_left, left_text  # noqa: E402
from raidobs.paths import LOG_ROOT  # noqa: E402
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
CHOKING_EXPLOSION = (71279, 72459, 72621, 72622)
MALLEABLE_GOO = (70853, 72458, 72873, 72874)
MELEE = 0
WEAR_SOURCES = (("Mutated Transformation", TRANSFORMATION), ("Ooze Eruption", OOZE_ERUPTION),
                ("Expunged Gas", EXPUNGED_GAS), ("Gaseous Bloat", GASEOUS_BLOAT), ("Slime Puddle", SLIME_PUDDLE),
                ("melee", (MELEE,)))
TICK_MS = 2000
BURST_MS = 300
BLOW_MS = 200
WALK_PREFIX = "icc putricide "
KITE_BRANCHES = ("hold", "route", "thin", "none", "locked")
UNSLOWED_BRANCHES = ("thin", "none")
KITE_STRAIGHT_PCT = 80
BOXED_LEAD_MS = 2000
BLOAT_REPICK_MS = 16000
KITER_HEALERS = 2
KITE_WALK = "icc putricide kite"
STAND_WALK = "icc putricide stand"
DODGE_WALK = "icc putricide dodge"
TURNED_MANY = 5
SWAP_KINDS = ("take", "share", "back", "pickup")
PLAGUE_BRANCHES = ("hold", "clear", "pass", "stoned")
SHARE_FLOOR = 25
REACH_BANDS = (10, 15, 20, 25)
GAS_CLOUD = 37562
GAS_BOMB = 38159
REPLAY_MS = 1000
ABOMINATIONS = (37672, 38285)
ENERGY = 3
SLOW_MS = 20000
EXIT_MS = 3000
EXIT_DEATH_MS = 2000
RISE_MS = 5000
SPIT_ENERGY = 45
SPIT_SPEED = 20.0
SPIT_RANGE_YD = 45.0
COVERING_SPIT_MS = BLOAT_REPICK_MS - SLOW_MS - int(SPIT_RANGE_YD / SPIT_SPEED * 1000)
MISSILE_MIN_YD = 5.0
ORIENTATION = 4
HEALTH = 5
TARGET = 7
MOVING = 8
CASTING = 10
ABOM_WALK = "icc putricide abomination"
HEAL_BAND = 80
REPICK_MS = 8000
PUTRICIDE = 36678
VOLATILE_OOZE = 37697
HEAL_DISTANCE = 38.5
HOLD_PCT = 85
TRANSITION_MS = 50000
RESUME_AFTER_MS = 10000
RESUME_WALK_CAP_MS = 10000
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
KITE_SAFE_STACKS = 2
SACRIFICE_COOLDOWN_MS = 120000
GUARDIAN_REACH_YD = 26.0
SACRIFICE_MIN_PCT = 50
ROOM_CENTRE = (4356.64, 3211.78)
TABLE = (4356.19, 3262.90)
SPOT_TABLE = 34
SPOT_HOLD = 35
SPOT_WALL = 36
SPOT_NAMES = {"34": "table", "35": "hold", "36": "wall"}
WALL_STACK = (4399.00, 3231.50)
OOZE_SPAWN = (4380.40, 3206.60)
SPOT_RING_FIRST = 10
SPOT_WALL_FIRST = 18
SPOT_WALL_STEP_DEG = 22.5
SPOT_RING_NEAR_YD = 8.0
SPOT_RING_FAR_YD = 16.0
SPOT_WALL_YD = 31.0
GATE_HOLDS = ("1", "2", "4")
GATE_STATES = {"1": "add", "2": "experiment", "3": "push", "4": "energy", "5": "open"}
GATE_LANDS_MS = 8500
FIRST_RIDE_MS = 30000
RIDE_SHARE_PCT = 90
PASS_SLOW_MS = 5000
PLAGUE_LONG_MS = 14000
ERUPTION_YD = 10.0
P3_COVER_STACKS = 3
TAUNT_YD = 30.0
TAUNT_LEAD_MS = 1500
BOUNCE_LOOKBACK_MS = 6000
SEEN_MS = 5000
PET_SHARE_PCT = 50
SHARE_TAUNT_SLACK_MS = 500
RECEIVER_SHARE_PCT = 80
EATING = ("eat", "trim")
STRAY_PUDDLE_PCT = 10
SLOT_HEALERS = 2
EAT_OOZE = (70360, 72527)
MUTATED_SLASH = (70542,)
EAT_ENERGY = 4
FULL_ENERGY = 100
PAIR_SPREAD_MS = 6000
EAT_RIDE_LEAD_MS = 10000
NEAR_TABLE_YD = 30.0
NEAR_TABLE_PCT = 50
EAT_SLASH_MS = 1000
SLASH_REACH_YD = 8.0
ADD_SLASH_REACH_YD = 5.5
EAT_SLASH_PCT = 80
PLACES_TABLE_YD = 20.0
BLOAT_CAST_MS = 3000
CLOUD_PICK_MS = 1000
CLOUD_HIT_MS = 1500
CLOUD_LEAVE_MS = 1000
FRESH_REACH_YD = 15.0
OOZE_VARIABLE = (70352, 74118)
P3_TABLE_YD = 10.0
CLASS_PRIEST = 5
PAIN_SUPPRESSION = (33206,)
PENANCE = (47540, 53005, 53006, 53007)
PAIN_COOLDOWN_MS = 180000
BLINK_OOZE_MIN_YD = 15.0
BLINK_OFFSETS_DEG = (0.0, 22.5, -22.5, 45.0, -45.0, 67.5, -67.5, 90.0, -90.0)
BLINK_GAIN_YD = 5.0
ROOM_YD = 42.0
STACK_RING_YD = (1.5, 2.75, 4.0)
STACK_BEARINGS = 16
PUDDLE_STACKS = 7
PUDDLE_MAX_STACKS = 50
GROW_MS = 1500
EAT_STACKS = 3
PUDDLE_SCALE_YD = 2.5
STACK_SCALE = 0.2
LIVE_STEP_MS = 30000
BLINK_SETTLE_MS = 1000
SPIT_HOLD_LATE_PCT = 37
LUST = (2825, 32182)
TEAR_GAS = (71615,)
LUST_SLACK_MS = 500
TEAR_GAS_MS = 20000
TABLE_FOUL_YD = 11.0
EAT_INSIDE_YD = 1.5
EAT_DEPTH_YD = 13.0
EAT_BITE_YD = 16.0
GAS_VARIABLE = (70353, 74119)
CLOUD_SPAWN_MS = 15000
VIDEO_SPIT_MS = 52000
VARIABLE_REACH_YD = 30.0
DEALT = 11
CLOUD_DEAD_PCT = 5.0
OPEN_PCT = (83.0, 84.0)
OPEN_HIT_PCT = 50
DEALER_ROLES = ("melee", "ranged")
BOT_ROLES = ("tank", "melee", "ranged", "heal")
MELEE_SIDE_YD = 12.0
MELEE_SIDE_PCT = 5
OOZE_SPAWN_YD = 12.0
OOZE_SPAWN_PCT = 50
DISENGAGE = (781,)
STEP_MIN_YD = 0.5
STEP_BACK_MS = 3000
STEP_BACK_COS = -0.2
STEP_EDGE_YD = 6.0
STEP_STREAK_MS = 4000
STEP_RUN = 3
STEP_RUN_SECS = 40
STEP_SHOWN = 12
KITE_CLEAR_YD = 15.0
KITE_LEAVE_MS = 3000
KITE_NEAR_SECS = 1.0
KITE_TOWARD_YD = 30.0
KITE_TOWARD_COS = 0.5
SNAP_GAP_MS = 500
SPRINT = (2983, 8696, 11305)
DASH = (1850, 9821, 33357)
BOOSTS = (NITRO, *SPRINT, *DASH)
CLOUD_REACH_YD = 6.6
BOOST_YD = 12.0
BOOST_SLACK_YD = 1.5
CLASS_DRUID = 11
REJUVENATION = (774, 1058, 1430, 2090, 2091, 3627, 8910, 9839, 9840, 9841, 25299, 26981, 26982, 48440, 48441)
REJUV_MS = 15000
REJUV_ENERGY = 92
REJUV_PCT = 80
CIRCLE_SUMMON = (48018,)
CIRCLE_PULL_MS = 10000
STILL_ROLES = ("ranged", "heal")
STILL_GAP_MS = 2000
STILL_MOVING_PCT = 20
STILL_YD_MIN = 80
OOZE_REACH_YD = 30.0
HUNTER_OOZE_REACH_YD = 35.0
OOZE_REACH_PCT = 85
RIDER_YD = 1.0
OPENING_WATCH_MS = 30000
OPENING_DAMAGE_S = 4.5
TANK_TAKES_MS = 3000
WALL_STACK_YD = 2.0
WALL_STACK_PCT = 90
WALL_SLIME_YD = 8.0
SLIME_DRAWN_YD = 6.0
SLIME_FLIGHT_MS = 4000
THROWN_MS = 2000
HIS_YD_MIN = 90
MELEE_YD_MIN = 180
MELEE_MEET_YD = 10.0
MELEE_MET_PCT = 50
PLACE_PICKS_MIN = 3
STEP_GAP_MS = 1000
STEP_PACE = (1.0, 12.0)
STEP_REACH_YD = 11.8
STEP_AWAY = math.pi / 3
STEP_MIDDLE = (-2, -1, 1, 2)
PARTS = ("P1", "80%", "P2", "35%", "P3")
RAID_25 = (1, 3)
FEW_SHARERS = (4, 9)
FEW_PCT = 25
LATE_PCT = 20
TRANSITIONS = ("80%", "35%")
HOME_NOTE_MS = 400
HOME = (4364.60, 3225.60)
HOME_YD = 14.0
HOME_PCT = 60
HOME_WALK_MS = 5000
HOME_BACK_MS = 10000
HOME_HEAL_YD = 40.0
BITE_PCT = 90
SAVED_SLIME_YD = 9
WINDOW_WORKERS = 3
REPORT_PULL = re.compile(r"\((\w)\) \|.*?(631_\d+_professor-putricide_\d+\.ndjson)")


class Pool(NamedTuple):
    name: str
    count: Callable[[Trace], collections.Counter]
    text: Callable[[collections.Counter], str]


class Stretch(NamedTuple):
    part: str
    when: int
    ms: int
    yards: float
    row: list


class StandStep(NamedTuple):
    role: str
    ms: int
    casts: int
    middle: bool
    away: bool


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


def puddle_wear(trace: Trace) -> tuple[int, int, int]:
    duties = sorted((rec["t"], str(rec.get("txt", "")).split()) for rec in notes(trace, "pp.abom"))
    times = [when for when, _ in duties]
    lives = puddle_lives(trace)
    eats = puddle_eats(trace, lives)
    pauses = tear_gas_spans(trace)

    def radius(guid: int, when: int) -> float:
        return puddle_radius(puddle_stacks(lives[guid][0], when, eats.get(guid, []), pauses)[0])

    own = twin = stray = 0
    for rec in trace.of("dmg"):
        if rec.get("sp") not in SLIME_PUDDLE or trace.entries.get(rec.get("d")) not in ABOMINATIONS:
            continue
        at = bisect.bisect_right(times, rec["t"]) - 1
        duty = duties[at][1] if at >= 0 else []
        meal = int(duty[1]) if len(duty) == 2 and duty[0] in EATING and duty[1].isdigit() else None
        source = rec.get("s")
        amount = rec.get("a") or 0
        if meal is not None and meal == source:
            own += amount
        elif meal in lives and source in lives and math.dist(lives[meal][2], lives[source][2]) + \
                min(EAT_DEPTH_YD, max(1.0, radius(meal, rec["t"]) - EAT_INSIDE_YD)) <= radius(source, rec["t"]):
            twin += amount
        else:
            stray += amount
    return own, twin, stray


def eat_energies(trace: Trace) -> list[float]:
    at = rows_before(trace)
    energies = []
    for rec in trace.of("cast"):
        if rec.get("sp") not in EAT_OOZE:
            continue
        row = at(rec["t"]).get(rec.get("s"))
        if row and len(row) > 13 and row[12] == ENERGY:
            energies.append(row[13])
    return energies


def first_drink(trace: Trace) -> dict | None:
    driver = next((int(value) for value, _, _ in latch_spans(trace, "pp.driver")
                   if value.isdigit() and value != "0"), None)
    if driver is None:
        return None
    walk = next((rec["t"] for rec in trace.of("move")
                 if rec["t"] >= 0 and rec.get("g") == driver and rec.get("by") == ABOM_WALK), None)
    spell = until = None
    for rec in trace.of("snap"):
        if rec["t"] < 0:
            continue
        row = next((row for row in rec.get("u", []) if row[0] == driver and len(row) > CASTING), None)
        if row is None:
            continue
        if spell is None:
            spell = row[CASTING]
        if not spell or row[CASTING] != spell:
            break
        until = rec["t"]
    return {"driver": driver, "walk": walk, "spell": spell or None, "until": until if spell else None}


def show_abom(trace: Trace) -> None:
    if refuse(trace, "ABOMINATION"):
        return
    end = icc.pull_end(trace)
    drivers = [f"{'none' if value in ('', '0') else resolve_guids(trace, value)}@{clock(start)}"
               for value, start, _ in latch_spans(trace, "pp.driver", end)]
    print("  driver: " + (", ".join(drivers) if drivers else "never written"))
    drink = first_drink(trace)
    if drink is not None and (drink["walk"] is not None or drink["spell"]):
        walked = f"first drink walk at {clock(drink['walk'])}" if drink["walk"] is not None else "no drink walk"
        held = f", casting {trace.spell(drink['spell'])} from the pull to {clock(drink['until'])}" \
            if drink["spell"] else ""
        print(f"  {trace.name(drink['driver'])}: {walked}{held}")
    counts = duty_counts(trace)
    if counts:
        print("  duty switches: " + ", ".join(f"{duty} {n}" for duty, n in sorted(counts.items())))
    own, twin, stray = puddle_wear(trace)
    if own or twin or stray:
        print(f"  Slime Puddle on it: {kilo(own)} from the puddle it was eating, {kilo(twin)} from another reaching "
              f"past every spot it could eat that one from, {kilo(stray)} from other puddles or while not eating")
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


def boxed_legs(branches: list[tuple[int, int, str]], chase: dict, spit: int | None, stop: int) -> int:
    if spit is None:
        return 0
    start = chase["start"] + max(spit, 0) + BOXED_LEAD_MS
    until = min(stop, chase["start"] + BLOAT_REPICK_MS)
    return sum(1 for guid, when, branch in branches
               if guid == chase["kiter"] and start <= when <= until and branch in UNSLOWED_BRANCHES)


def chase_rows(trace: Trace) -> list[dict]:
    rows = rows_before(trace)
    spits = spit_rows(trace)
    branches = [(rec["g"], rec["t"], str(rec.get("txt", ""))) for rec in notes(trace, "pp.kite")]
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
        chase = {"start": start, "kiter": kiter, "cloud": cloud, "secs": (stop - start) / 1000,
                 "stacks": held[1] if held else 0,
                 "turns": kite_turns(walks, rows, kiter, start, stop),
                 "first": any(start <= when <= stop and value == str(kiter) for _, when, value in firsts),
                 "iceblock": any(guid == kiter and start <= when <= stop for guid, when in blocks),
                 "gap": math.dist(seen[kiter][1:3], seen[cloud][1:3]) if kiter in seen and cloud in seen else None,
                 "spit": next((when - start for when, target, _ in spits
                               if target == cloud and start - SLOW_MS < when <= stop), None),
                 "energy": next((row[13] for guid, row in seen.items() if trace.entries.get(guid) in ABOMINATIONS
                                 and len(row) > 13 and row[12] == ENERGY), None),
                 "heal": heal_reach(stamps, healers, kiter, start, stop), "reach": None, "killed": 0}
        covering = next((when - start for when, target, _ in spits
                         if target == cloud and start + COVERING_SPIT_MS <= when <= stop), None)
        chase["boxed"] = boxed_legs(branches, chase, covering, stop)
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
        marks += f", boxed {chase['boxed']}" if chase["boxed"] else ""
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
    cornered = [chase["end"] == "caught" for chase in chases if chase["boxed"]]
    if cornered:
        print(f"  slowed chases boxed in above 2 stacks (an unslowed leg {BOXED_LEAD_MS / 1000:.0f}+ s after the spit): "
              f"{len(cornered)} of {len(slowed)}, caught {sum(cornered)}")


def catch_steps(trace: Trace, chase: dict) -> list[dict]:
    """A caught chase each `REPLAY_MS` up to the catch: the gap, where the kiter stood, the branch it last noted,
    the yards to the nearest slime's estimated edge and to the nearest Choking Gas Bomb."""
    rows = rows_before(trace)
    at = live_puddles(trace)
    stop = chase["start"] + int(chase["secs"] * 1000)
    branches = [(rec["t"], str(rec.get("txt", ""))) for rec in notes(trace, "pp.kite") if rec["g"] == chase["kiter"]]
    steps = []
    for when in range(chase["start"], stop + 1, REPLAY_MS):
        seen = rows(when)
        me, cloud = seen.get(chase["kiter"]), seen.get(chase["cloud"])
        if me is None or cloud is None:
            continue
        spot = (me[1], me[2])
        steps.append({"when": when, "gap": math.dist(spot, cloud[1:3]), "at": spot,
                      "branch": next((text for noted, text in reversed(branches)
                                      if chase["start"] <= noted <= when), "-"),
                      "slime": min((math.dist(spot, where) - radius for _, where, radius in at(when)), default=None),
                      "bomb": min((math.dist(spot, row[1:3]) for guid, row in seen.items()
                                   if trace.entries.get(guid) == GAS_BOMB), default=None)})
    return steps


def show_catches(trace: Trace) -> None:
    if refuse(trace, "CATCHES"):
        return
    caught = [chase for chase in chase_rows(trace) if chase["end"] == "caught"]
    if not caught:
        print("  no cloud caught its kiter")
        return
    print("  each caught kiter second by second: the gap, where it stood and off the room's centre, its branch, the\n"
          "  yards to the nearest slime's edge and the nearest gas bomb")
    for chase in caught:
        spit = f"spit {chase['spit'] / 1000:+.1f} s" if chase["spit"] is not None else "unslowed"
        energy = f"{chase['energy']:.0f}" if chase["energy"] is not None else "-"
        print(f"\n    {clock(chase['start'])}  {trace.name(chase['kiter'])}: {spit}, abom {energy}, {chase_end(chase)}")
        for step in catch_steps(trace, chase):
            slime = f"{step['slime']:.0f}" if step["slime"] is not None else "-"
            bomb = f"{step['bomb']:.0f}" if step["bomb"] is not None else "-"
            print(f"      {(step['when'] - chase['start']) / 1000:>+5.1f} s  gap {step['gap']:>4.0f}  "
                  f"({step['at'][0]:.0f}, {step['at'][1]:.0f}) {math.dist(step['at'], ROOM_CENTRE):>3.0f} yd out  "
                  f"{step['branch']:<6} slime {slime:>3}  bomb {bomb:>3}")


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


def back_in_reach(trace: Trace, after: int) -> int | None:
    targeted = None
    for rec in trace.of("snap"):
        if rec["t"] < after + RESUME_AFTER_MS:
            continue
        rows = {row[0]: row for row in rec.get("u", []) if len(row) > TARGET}
        him = next((row for guid, row in rows.items() if trace.entries.get(guid) == PUTRICIDE), None)
        victim = rows.get(him[TARGET]) if him and him[TARGET] else None
        if victim is None:
            continue
        targeted = rec["t"] if targeted is None else targeted
        if math.dist(him[1:3], victim[1:3]) <= SLASH_REACH_YD or rec["t"] - targeted >= RESUME_WALK_CAP_MS:
            return rec["t"]
    return None


def resume_mark(trace: Trace, second: int) -> int:
    marks = [mark for mark in (resumed_at(trace, second), back_in_reach(trace, second)) if mark is not None]
    return min(marks, default=icc.pull_end(trace))


def snapshot_rows(trace: Trace, start: int, stop: int) -> list[tuple[int, dict]]:
    return [(rec["t"], {row[0]: row for row in rec.get("u", []) if len(row) > HEALTH})
            for rec in trace.of("snap") if start <= rec["t"] <= stop]


def variable_dealt(stamps: list[tuple[int, dict]], players: set[int], cloud: int, variable) -> collections.Counter:
    dealt: collections.Counter = collections.Counter()
    for (_, seen), (when, after) in zip(stamps, stamps[1:]):
        for guid, row in seen.items():
            later = after.get(guid)
            if guid in players and len(row) > DEALT and row[TARGET] == cloud and later and len(later) > DEALT \
                    and later[DEALT] > row[DEALT]:
                dealt[variable(guid, when)] += later[DEALT] - row[DEALT]
    return dealt


def kite_offsets(trace: Trace, stamps: list[tuple[int, dict]], chase: dict) -> float | None:
    stop = chase["start"] + int(chase["secs"] * 1000)
    gaps = []
    for when, seen in stamps:
        me = seen.get(chase["kiter"])
        if not chase["start"] <= when <= stop or me is None:
            continue
        rows = [row for row in living_bots(trace, seen.values(), ("ranged", "heal")) if row[0] != chase["kiter"]]
        if rows:
            middle = (statistics.median(row[1] for row in rows), statistics.median(row[2] for row in rows))
            gaps.append(math.dist(me[1:3], middle))
    return statistics.median(gaps) if gaps else None


def transition_cloud(trace: Trace, second: int, resume: int) -> dict | None:
    born = births(trace, GAS_CLOUD)
    cloud = min((guid for guid, when in born.items() if second <= when <= second + CLOUD_SPAWN_MS),
                key=born.get, default=None)
    if cloud is None:
        return None
    stamps = snapshot_rows(trace, born[cloud], icc.pull_end(trace))
    alive = [(when, seen[cloud][HEALTH]) for when, seen in stamps if cloud in seen and seen[cloud][HEALTH] > 0]
    end = next(((when, seen) for when, seen in stamps if when > born[cloud]
                and (cloud not in seen or seen[cloud][HEALTH] <= 0)), None)
    gone = end[0] if end else None
    died = end is not None and (cloud in end[1] or not alive or alive[-1][1] <= CLOUD_DEAD_PCT)
    left = 0.0 if died or not alive else alive[-1][1]
    lost = alive[0][1] - left if alive else 0
    windows = {"gas": aura_windows(trace, GAS_VARIABLE), "ooze": aura_windows(trace, OOZE_VARIABLE)}
    players = roster_guids(trace)

    def variable(guid: int, when: int) -> str:
        return next((kind for kind, rows in windows.items()
                     if any(row["victim"] == guid and row["start"] <= when <= row["stop"] for row in rows)), "none")

    until = resume if gone is None else min(resume, gone)
    near, total = [], []
    for when, seen in stamps:
        if when > until or cloud not in seen or seen[cloud][HEALTH] <= 0:
            continue
        bots = [row for row in seen.values() if row[0] in players and row[0] not in trace.humans
                and row[HEALTH] > 0 and variable(row[0], when) == "gas"]
        total.append(len(bots))
        near.append(sum(math.dist(row[1:3], seen[cloud][1:3]) <= VARIABLE_REACH_YD for row in bots))
    last = icc.pull_end(trace) if gone is None else gone
    spits = spit_rows(trace)
    chases = [chase for chase in chase_rows(trace)
              if chase["cloud"] == cloud and born[cloud] <= chase["start"] and (gone is None or chase["start"] < gone)]
    return {"cloud": cloud, "born": born[cloud], "gone": gone, "left": left,
            "at_resume": next((health for when, health in reversed(alive) if when <= resume), None)
            if gone is None or gone > resume else None,
            "spits": [when for when, target, _ in spits if target == cloud and when >= born[cloud]],
            "all_spits": collections.Counter(
                {GAS_CLOUD: "cloud", VOLATILE_OOZE: "ooze"}.get(trace.entries.get(target), "other")
                for when, target, _ in spits if second <= when < second + VIDEO_SPIT_MS),
            "near": statistics.median(near) if near else None, "variable": statistics.median(total) if total else None,
            "health": lost * trace.maxhp.get(cloud, 0) / 100,
            "dealt": variable_dealt([stamp for stamp in stamps if stamp[0] <= last], players, cloud, variable),
            "chases": [(chase, kite_offsets(trace, stamps, chase)) for chase in chases]}


def reserve_marks(trace: Trace) -> list[tuple[int, int, int]]:
    return [(int(value), start, stop) for value, start, stop in latch_spans(trace, "pp.reserve", icc.pull_end(trace))
            if value.isdigit() and int(value)]


def saved_marks(trace: Trace) -> list[tuple[int, int, int]]:
    marks = reserve_marks(trace)
    pairs = puddle_pairs(trace)
    return [mark for index, mark in enumerate(marks)
            if index + 1 == len(marks) or pairs.get(marks[index + 1][0]) != pairs.get(mark[0])]


def saved_at_80(trace: Trace, second: int) -> dict | None:
    held = next((guid for guid, start, stop in reserve_marks(trace) if start <= second < stop), None)
    lives = puddle_lives(trace)
    if held not in lives:
        return None
    born, gone, _ = lives[held]
    eats = puddle_eats(trace, lives).get(held, [])
    return {"guid": held, "gone": gone, "eats": [when for when in eats if when > second],
            "stacks": puddle_stacks(born, second, [when for when in eats if when <= second], tear_gas_spans(trace))[0]}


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
    resume = resume_mark(trace, second)
    return {"hold": hold, "second": second, "resumed": resumed_at(trace, second), "resume": resume,
            "cloud": transition_cloud(trace, second, resume),
            "reserve": saved_at_80(trace, second),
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
    show_saved(row)
    show_transition_cloud(trace, row)


def from_80(when: int, second: int) -> str:
    return f"{(when - second) / 1000:+.1f} s"


def show_saved(row: dict) -> None:
    held = row["reserve"]
    if held is None:
        return
    eats = ", ".join(from_80(when, row["second"]) for when in held["eats"] if when < row["resume"]) or "none"
    gone = f"gone {from_80(held['gone'], row['second'])}" if held["gone"] is not None else "never gone"
    print(f"    saved puddle: {held['stacks']} stacks at 80%, eats before he resumed {eats}, {gone}")


def show_transition_cloud(trace: Trace, row: dict) -> None:
    cloud = row["cloud"]
    if cloud is None:
        print(f"    no cloud born in the {CLOUD_SPAWN_MS // 1000} s after 80%")
        return
    second = row["second"]
    life = "never gone" if cloud["gone"] is None else f"lived {(cloud['gone'] - cloud['born']) / 1000:.0f} s" \
        if not cloud["left"] else f"gone at {cloud['left']:.0f}% after {(cloud['gone'] - cloud['born']) / 1000:.0f} s"
    life += f", {cloud['at_resume']:.0f}% as he resumed" if cloud["at_resume"] is not None else ""
    print(f"\n    its cloud, born {from_80(cloud['born'], second)}: {life}; spits on it "
          + (", ".join(from_80(when, second) for when in cloud["spits"]) or "none"))
    spat = cloud["all_spits"]
    print(f"      spits in the {VIDEO_SPIT_MS // 1000} s after 80%: {sum(spat.values())}"
          + (" (" + ", ".join(f"{kind} {n}" for kind, n in spat.most_common()) + ")" if spat else ""))
    if cloud["near"] is not None:
        print(f"      Gas Variable bots within {VARIABLE_REACH_YD:.0f} yd until he resumed: "
              f"median {cloud['near']:g} of {cloud['variable']:g} living")
    if cloud["health"]:
        dealt = cloud["dealt"]
        print(f"      its health lost {cloud['health'] / 1e6:.2f}M, dealt by players with Gas Variable "
              f"{dealt['gas'] / cloud['health']:.0%}, Ooze Variable {dealt['ooze'] / cloud['health']:.0%}, "
              f"neither {dealt['none'] / cloud['health']:.0%}")
    for chase, offset in cloud["chases"]:
        spot = f", kiter a median {offset:.0f} yd off the stack's middle" if offset is not None else ""
        spit = f"spit {chase['spit'] / 1000:+.1f} s" if chase["spit"] is not None else "unslowed"
        print(f"      bloat {from_80(chase['start'], second)} on {trace.name(chase['kiter'])}: {spit}, "
              f"{chase_end(chase)}{spot}")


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
    """`(when, bot)` each time a receiver started walking onto its carrier."""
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


def stand_shares(trace: Trace) -> dict[str, collections.Counter]:
    """Bot ms per `pp.stand` value by role, the time without one left out."""
    out: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    for guid, spans in holder_spans(trace, "pp.stand", icc.pull_end(trace)).items():
        for value, start, stop in spans:
            if value != "none":
                out[trace.role(guid)][value] += stop - start
    return out


def show_spots(trace: Trace) -> None:
    if refuse(trace, "SPOTS"):
        return
    end = icc.pull_end(trace)
    spots = [f"{SPOT_NAMES.get(value, value)}@{clock(start)}"
             for value, start, _ in latch_spans(trace, "pp.spot", end)]
    print("  boss spot: " + (", ".join(spots) if spots else "never written"))
    holds = [f"({value})@{clock(start)}" for value, start, _ in latch_spans(trace, "pp.hold", end)]
    print(f"  hold point ({len(holds)}): " + (", ".join(holds) if holds else "never written"))
    shares = stand_shares(trace)
    if not shares:
        print("  pp.stand never written")
        return
    print("\n  pp.stand by role, the share of the held time each stand took")
    for role, held in sorted(shares.items()):
        total = sum(held.values())
        print(f"    {role:<7} {total / 1000:>6.0f} s  " + ", ".join(f"{name} {100 * ms // total}%"
                                                                   for name, ms in held.most_common()))


def him_behind(holder: list, him: list) -> bool:
    bearing = math.atan2(him[2] - holder[2], him[1] - holder[1])
    return abs(math.remainder(bearing - holder[ORIENTATION], 2 * math.pi)) > math.pi / 2


def spot_position(spot: int) -> tuple[float, float]:
    if spot == SPOT_TABLE:
        return TABLE
    if spot == SPOT_HOLD:
        return OOZE_SPAWN
    if spot == SPOT_WALL:
        return WALL_STACK
    if spot <= 1:
        return ROOM_CENTRE
    if spot >= SPOT_WALL_FIRST:
        radius, bearing = SPOT_WALL_YD, SPOT_WALL_STEP_DEG * (spot - SPOT_WALL_FIRST)
    elif spot < SPOT_RING_FIRST:
        radius, bearing = SPOT_RING_NEAR_YD, 45.0 * (spot - 2)
    else:
        radius, bearing = SPOT_RING_FAR_YD, 22.5 + 45.0 * (spot - SPOT_RING_FIRST)
    angle = math.radians(bearing)
    return ROOM_CENTRE[0] + radius * math.cos(angle), ROOM_CENTRE[1] + radius * math.sin(angle)


def spot_moves(trace: Trace, start: int, end: int) -> list[float]:
    moves, last = [], None
    for value, when, _ in latch_spans(trace, "pp.spot", end):
        if not value.isdigit() or value == "0":
            continue
        if last is not None and when >= start and int(value) != last:
            moves.append(math.dist(spot_position(last), spot_position(int(value))))
        last = int(value)
    return moves


def drag_rows(trace: Trace) -> dict | None:
    third = next((when for value, when in phase_rises(trace) if value == "3"), None)
    start = resumed_at(trace, third) if third is not None else None
    if start is None:
        return None
    end = icc.pull_end(trace)
    tanks = {guid for guid in roster_guids(trace) if trace.role(guid) == "tank" and guid not in trace.humans}
    swings = [rec for rec in trace.of("dmg") if start <= rec["t"] <= end and rec.get("sp") == MELEE
              and trace.entries.get(rec.get("s")) == PUTRICIDE]
    yards = spot_moves(trace, start, end)
    out = {"start": start, "end": end, "ms": {True: 0, False: 0}, "swings": {True: 0, False: 0},
           "damage": {True: 0, False: 0}, "moves": len(yards), "yards": yards}
    stamps = [rec for rec in trace.of("snap") if start <= rec["t"] <= end]
    index = 0
    for this, after in zip(stamps, stamps[1:]):
        rows = {row[0]: row for row in this.get("u", []) if len(row) > MOVING}
        him = next((row for guid, row in rows.items() if trace.entries.get(guid) == PUTRICIDE), None)
        holder = rows.get(him[TARGET]) if him else None
        while index < len(swings) and swings[index]["t"] < this["t"]:
            index += 1
        if not holder or holder[0] not in tanks or holder[HEALTH] <= 0:
            continue
        turned = bool(holder[MOVING]) and him_behind(holder, him)
        out["ms"][turned] += after["t"] - this["t"]
        for rec in swings[index:]:
            if rec["t"] >= after["t"]:
                break
            if rec.get("d") == holder[0]:
                out["swings"][turned] += 1
                out["damage"][turned] += rec.get("a", 0) + rec.get("ab", 0)
    return out


def show_drag(trace: Trace) -> None:
    if refuse(trace, "DRAG"):
        return
    data = drag_rows(trace)
    if data is None:
        print("  no phase 3 swing")
        return
    span = data["end"] - data["start"]
    held = data["ms"][True] + data["ms"][False]
    print(f"  phase 3 from his first swing at {clock(data['start'])} ({span / 1000:.1f} s): the boss spot's moves, and\n"
          f"  the bot tank he hits by whether it walked with him at its back, where it can't dodge, parry or block\n")
    yards = data["yards"]
    longest = f", the longest {max(yards):.0f} yd" if yards else ""
    print(f"    spot moves {data['moves']}, {data['moves'] * 60000 / max(span, 1):.1f} a minute; "
          f"{sum(yards):.0f} yd spot to spot, {sum(yards) * 60000 / max(span, 1):.0f} a minute{longest}")
    for turned, label in ((True, "walking, him behind"), (False, "facing him or still")):
        ms = data["ms"][turned]
        rate = f"{data['swings'][turned] * 1000 / ms:.2f}" if ms else "-"
        print(f"    {label:<20}  {ms / 1000:>5.0f} s  {100 * ms // max(held, 1):>3}% of {held / 1000:.0f} s held  "
              f"swings {data['swings'][turned]:>3}, {rate} a second, {per_second(data['damage'][turned], ms)} a second")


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


def gate_hold(trace: Trace) -> tuple[int, float]:
    boss = [(rec["t"], row[HEALTH]) for rec in trace.of("snap") for row in rec.get("u", [])
            if trace.entries.get(row[0]) == PUTRICIDE and len(row) > HEALTH and row[HEALTH] > 0]
    held, lost = 0, 0.0
    for value, start, stop in latch_spans(trace, "pp.gate", icc.pull_end(trace)):
        if value not in GATE_HOLDS:
            continue
        held += stop - start
        first = next((pct for when, pct in boss if start <= when <= stop), None)
        last = next((pct for when, pct in reversed(boss) if start <= when <= stop), None)
        if first is not None and last is not None:
            lost += max(0.0, first - last)
    return held, lost


def guide_gate(trace: Trace) -> tuple[str, str]:
    held, lost = gate_hold(trace)
    gate = f"; pp.gate held {held / 1000:.1f} s, he lost {lost:.1f}% in it" if notes(trace, "pp.gate") \
        else "; pp.gate not written"
    marks = gated_crossings(trace)
    if not marks:
        return "n/a", f"he never reached {'80' if heroic(trace) else '35'}%" + gate
    shown = []
    for label, late, since in marks:
        after = f" {since / 1000:.0f} s after the last cast" if since is not None else ""
        shown.append(f"{label} {' and '.join(late) + ' up' if late else 'clean'}{after}")
    return ("FAIL" if any(late for _, late, _ in marks) else "pass"), ", ".join(shown) + gate


def gated_crossings(trace: Trace) -> list[tuple[str, list[str], int | None]]:
    """`(line, what was up, ms since the last experiment cast)` per crossing the gate guards."""
    casts = [rec["t"] for rec in trace.of("cast") if rec.get("sp") in UNSTABLE_EXPERIMENT and not rec.get("tr")]
    out = []
    for label, when in crossings(trace):
        if label != "35%" and not heroic(trace):
            continue
        since = min((when - cast for cast in casts if cast <= when), default=None)
        landing = ["experiment"] if since is not None and since <= GATE_LANDS_MS else []
        out.append((label, alive_adds(trace, when) + landing, since))
    return out


def gate_counts(trace: Trace) -> collections.Counter:
    counts: collections.Counter = collections.Counter()
    for label, late, _ in gated_crossings(trace):
        counts[label] += 1
        counts[label, "late"] += bool(late)
    if counts:
        held, lost = gate_hold(trace)
        counts.update({"pulls": 1, "held": held, "lost": lost})
    return counts


def gate_text(counts: collections.Counter) -> str:
    lines = ", ".join(f"{line} {counts[line, 'late']} of {counts[line]}" for line in ("80%", "35%") if counts[line])
    held, lost = counts["held"] / counts["pulls"], counts["lost"] / counts["pulls"]
    return (f"{lines} crossing(s) with an add up or an experiment landing; held {held / 1000:.0f} s and {lost:.1f}% of "
            f"his health a pull")


def gate_rows(trace: Trace) -> list[dict]:
    rows = rows_before(trace)
    marks = crossings(trace)
    casts = [rec["t"] for rec in trace.of("cast") if rec.get("sp") in UNSTABLE_EXPERIMENT and not rec.get("tr")]

    def state(when: int) -> dict:
        seen = rows(when)
        boss = next((row[HEALTH] for guid, row in seen.items()
                     if trace.entries.get(guid) == PUTRICIDE and len(row) > HEALTH), None)
        energy = next((row[13] for guid, row in seen.items()
                       if trace.entries.get(guid) in ABOMINATIONS and len(row) > 13 and row[12] == ENERGY), None)
        return {"pct": boss, "adds": alive_adds(trace, when), "energy": energy}

    holds: list[dict] = []
    for value, start, stop in latch_spans(trace, "pp.gate", icc.pull_end(trace)):
        if value not in GATE_STATES:
            continue
        if not holds or start > holds[-1]["stop"]:
            holds.append({"start": start, "stop": stop, "spans": []})
        hold = holds[-1]
        hold["stop"] = stop
        hold["spans"].append({"state": GATE_STATES[value], "start": start, "stop": stop, **state(start)})
    for hold in holds:
        cross = next(((label, when) for label, when in marks if hold["start"] <= when), None)
        end = cross[1] if cross else hold["stop"]
        hold["casts"] = [when for when in casts if hold["start"] <= when <= end]
        hold["cross"] = None if cross is None else \
            {"label": cross[0], "when": cross[1], "adds": alive_adds(trace, cross[1]),
             "landing": any(cross[1] - GATE_LANDS_MS <= when <= cross[1] for when in casts)}
    return holds


def show_gate(trace: Trace) -> None:
    if refuse(trace, "GATE"):
        return
    holds = gate_rows(trace)
    if not holds:
        print("  pp.gate never held")
        return
    print("  each hold before a transition: its pp.gate states, with his health, the adds up and the abomination's\n"
          "  energy as each began; the experiments cast from its start to the crossing, the adds up as he crossed\n")
    for hold in holds:
        took = ", ".join(f"{span['state']} {(span['stop'] - span['start']) / 1000:.1f} s" for span in hold["spans"])
        print(f"    from {clock(hold['start'])}: {took}")
        for span in hold["spans"]:
            pct = f"{span['pct']:.1f}%" if span["pct"] is not None else "-"
            energy = f"abom {span['energy']:.0f}" if span["energy"] is not None else ""
            print(f"      {clock(span['start']):>9}  {span['state']:<10}  {pct:>6}  "
                  f"{' and '.join(span['adds']) or 'no add':<15}  {energy}")
        print("      experiments cast: " + (", ".join(clock(when) for when in hold["casts"]) or "none"))
        cross = hold["cross"]
        if cross is None:
            print("      no crossing after it")
            continue
        late = cross["adds"] + (["experiment"] if cross["landing"] else [])
        print(f"      {cross['label']} at {clock(cross['when'])}: {' and '.join(late) + ' up' if late else 'clean'}")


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


def births(trace: Trace, entry: int) -> dict[int, int]:
    born: dict[int, int] = {}
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if trace.entries.get(row[0]) == entry:
                born.setdefault(row[0], rec["t"])
    return born


def puddle_pairs(trace: Trace) -> dict[int, int]:
    pairs: dict[int, int] = {}
    start = None
    for guid, when in sorted(births(trace, PUDDLE).items(), key=lambda item: item[1]):
        if start is None or when - start > PAIR_SPREAD_MS:
            start = when
        pairs[guid] = start
    return pairs


def puddle_lives(trace: Trace) -> dict[int, tuple[int, int | None, tuple[float, float]]]:
    lives: dict[int, list] = {}
    for rec in trace.of("snap"):
        here = {row[0]: (row[1], row[2]) for row in rec.get("u", []) if trace.entries.get(row[0]) == PUDDLE}
        for guid, spot in here.items():
            lives.setdefault(guid, [rec["t"], None, spot])[1] = None
        for guid, life in lives.items():
            if guid not in here and life[1] is None:
                life[1] = rec["t"]
    return {guid: (born, gone, spot) for guid, (born, gone, spot) in lives.items()}


def bite_rows(trace: Trace, lives: dict) -> list[tuple[int, int | None]]:
    """`(when, puddle)` per Eat Ooze cast, the puddle None with no live one's middle within reach."""
    at = positions_before(trace)
    bites = []
    for rec in trace.of("cast"):
        if rec.get("sp") not in EAT_OOZE:
            continue
        where = at(rec["t"]).get(rec.get("s"))
        live = [(math.dist(where, spot), guid) for guid, (born, gone, spot) in lives.items()
                if where and born <= rec["t"] and (gone is None or rec["t"] < gone)]
        yards, guid = min(live, default=(EAT_BITE_YD, None))
        bites.append((rec["t"], guid if yards < EAT_BITE_YD else None))
    return bites


def puddle_eats(trace: Trace, lives: dict) -> dict[int, list[int]]:
    eats: dict[int, list[int]] = collections.defaultdict(list)
    for when, guid in bite_rows(trace, lives):
        if guid is not None:
            eats[guid].append(when)
    return eats


def tear_gas_spans(trace: Trace) -> list[tuple[int, int]]:
    spans: list[tuple[int, int]] = []
    for row in aura_windows(trace, TEAR_GAS):
        stop = min(row["stop"], row["start"] + TEAR_GAS_MS)
        if spans and row["start"] <= spans[-1][1]:
            spans[-1] = (spans[-1][0], max(spans[-1][1], stop))
        else:
            spans.append((row["start"], stop))
    return spans


def grow_ticks(born: int, when: int, pauses: list[tuple[int, int]] | tuple[()]) -> int:
    due = max(0, (when - born) // GROW_MS)
    for start, stop in pauses:
        first = max(1, -(-(start - born) // GROW_MS))
        last = min(due, (stop - 1 - born) // GROW_MS)
        due -= max(0, last - first + 1)
    return due


def puddle_stacks(born: int, until: int, eats: list[int],
                  pauses: list[tuple[int, int]] | tuple[()] = ()) -> tuple[int, int, int]:
    stacks, ticks, grown, eaten = PUDDLE_STACKS, 0, 0, 0
    for when, bite in [(when, EAT_STACKS) for when in sorted(eats) if when <= until] + [(until, 0)]:
        due = grow_ticks(born, when, pauses)
        added = min(PUDDLE_MAX_STACKS - stacks, due - ticks)
        stacks, ticks, grown = stacks + added, due, grown + added
        bitten = min(stacks, bite)
        stacks, eaten = stacks - bitten, eaten + bitten
    return stacks, grown, eaten


def puddle_radius(stacks: int) -> float:
    return PUDDLE_SCALE_YD * (1 + STACK_SCALE * stacks)


def live_puddles(trace: Trace):
    """A lookup `(when) -> [(guid, (x, y), estimated radius)]` of the puddles live then."""
    lives = puddle_lives(trace)
    eats = puddle_eats(trace, lives)
    pauses = tear_gas_spans(trace)

    def at(when: int) -> list[tuple[int, tuple[float, float], float]]:
        return [(guid, spot, puddle_radius(puddle_stacks(born, when, eats.get(guid, []), pauses)[0]))
                for guid, (born, gone, spot) in lives.items() if born <= when and (gone is None or when < gone)]
    return at


def first_pair(trace: Trace) -> dict[int, tuple[int, tuple[float, float]]]:
    """`{puddle: (first snapshot, its spot)}` of the pull's first pair."""
    pairs = puddle_pairs(trace)
    lives = puddle_lives(trace)
    start = min(pairs.values(), default=None)
    return {guid: (lives[guid][0], lives[guid][2]) for guid, pair in pairs.items() if pair == start}


def capped_ride(trace: Trace) -> tuple[int, int]:
    energies = [row[13] for rec in trace.of("snap") if rec["t"] >= 0 for row in rec.get("u", [])
                if trace.entries.get(row[0]) in ABOMINATIONS and len(row) > 13 and row[12] == ENERGY]
    return sum(energy > FULL_ENERGY - EAT_ENERGY for energy in energies), len(energies)


def minute(ms: int) -> str:
    return f"{ms // 60000}:{ms % 60000 // 1000:02d}"


def show_puddles(trace: Trace) -> None:
    if refuse(trace, "PUDDLES"):
        return
    lives = puddle_lives(trace)
    if not lives:
        print("  no Growing Ooze Puddle seen")
        return
    end = icc.pull_end(trace)
    eats = puddle_eats(trace, lives)
    pauses = tear_gas_spans(trace)
    totals = [puddle_stacks(born, end if gone is None else gone, eats.get(guid, []), pauses)
              for guid, (born, gone, _) in lives.items()]
    gone = sum(life[1] is not None for life in lives.values())
    print(f"  estimated: {PUDDLE_STACKS} stacks at spawn, +1 every {GROW_MS / 1000} s to {PUDDLE_MAX_STACKS} "
          f"(none under Tear Gas), {EAT_STACKS} off per Eat Ooze at the puddle nearest the abomination")
    print(f"  {len(lives)} puddle(s), {gone} gone before the pull's end; {sum(row[1] for row in totals)} stack(s) "
          f"grown, {sum(row[2] for row in totals)} eaten by {sum(map(len, eats.values()))} Eat Ooze cast(s), "
          f"{sum(guid is None for _, guid in bite_rows(trace, lives))} more out of reach of every puddle")
    over, ridden = capped_ride(trace)
    if ridden:
        print(f"  abomination over {FULL_ENERGY - EAT_ENERGY} energy in {100 * over // ridden}% of its snapshots")
    steps = []
    for when in range(LIVE_STEP_MS, end + 1, LIVE_STEP_MS):
        live = [puddle_stacks(born, when, eats.get(guid, []), pauses)[0] for guid, (born, gone, _) in lives.items()
                if born <= when and (gone is None or when < gone)]
        steps.append(f"{minute(when)} {len(live)}" + (f" ({puddle_radius(max(live)):.0f} yd)" if live else ""))
    if steps:
        print(f"  live every {LIVE_STEP_MS // 1000} s, biggest radius:  " + ", ".join(steps))
    pairs = puddle_pairs(trace)
    starts = sorted(set(pairs.values()))
    rows = rows_before(trace)
    print("\n  each pair: the abomination's energy as it landed, every puddle's stacks and radius as the next pair "
          "shows or the pull ends, its eats")
    for index, start in enumerate(starts):
        energy = next((row[13] for guid, row in rows(start).items()
                       if trace.entries.get(guid) in ABOMINATIONS and len(row) > 13 and row[12] == ENERGY), None)
        until = starts[index + 1] if index + 1 < len(starts) else end
        cells = []
        for guid in sorted(guid for guid, pair in pairs.items() if pair == start):
            born, left, _ = lives[guid]
            bites = [when for when in eats.get(guid, []) if when <= until]
            if left is not None and left <= until:
                cells.append(f"gone {minute(left)} after {len(bites)} eat(s)")
                continue
            stacks = puddle_stacks(born, until, bites, pauses)[0]
            cells.append(f"{stacks} ({puddle_radius(stacks):.0f} yd), {len(bites)} eat(s)")
        ridden = f"{energy:.0f}" if energy is not None else "-"
        print(f"    {minute(start):>5}  abom {ridden:>3}  " + "; ".join(cells))


def guide_pairs_eaten(trace: Trace) -> tuple[str, str]:
    pairs = puddle_pairs(trace)
    starts = sorted(set(pairs.values()))
    lives = puddle_lives(trace)
    eats = puddle_eats(trace, lives)
    pauses = tear_gas_spans(trace)
    rides = ride_rows(trace)
    stop = p1_p2_end(trace)
    saved = {guid for guid, _, _ in saved_marks(trace)}
    ridden = gone = 0
    left: list[int] = []
    for start, until in zip(starts, starts[1:]):
        if until > stop or not any(ride["start"] <= start + EAT_RIDE_LEAD_MS and ride["stop"] >= until
                                   for ride in rides):
            continue
        ridden += 1
        for guid in (guid for guid, pair in pairs.items() if pair == start and guid not in saved):
            born, end, _ = lives[guid]
            if end is not None and end <= until:
                gone += 1
            else:
                left.append(puddle_stacks(born, until, [when for when in eats.get(guid, []) if when <= until],
                                          pauses)[0])
    if not ridden:
        return "n/a", "no pair ridden from its landing to the next"
    shown = f", the biggest left at {max(left)} stacks" if left else ""
    return ("pass" if not left else "FAIL"), \
        f"{gone} of {gone + len(left)} puddle(s) of {ridden} ridden pair(s) gone before the next pair landed{shown}"


def saved_until(trace: Trace) -> tuple[int, str]:
    """When the abomination may finish the saved slime: at 35%, on normal from the 37% gate, as Tear Gas stuns it."""
    stop = p1_p2_end(trace)
    if not heroic(trace):
        for value, start, _ in latch_spans(trace, "pp.gate", icc.pull_end(trace)):
            if value in GATE_STATES and start <= stop:
                return start, "the 37% gate"
    return stop, "35%" if phase_three(trace) is not None else "the pull's end"


def guide_wall_slime(trace: Trace) -> tuple[str, str]:
    first = first_pair(trace)
    if not first:
        return "n/a", "no slime landed"
    marks = saved_marks(trace)
    kept = next((guid for guid, _, _ in marks if guid in first), None)
    if kept is None:
        later = f"the first saved {clock(marks[0][1])} in" if marks else "nothing saved all pull"
        return "FAIL", f"none of the first pair saved, {later}"
    _, gone, spot = puddle_lives(trace)[kept]
    stop, until = saved_until(trace)
    at = live_puddles(trace)
    radii = [radius for rec in trace.of("snap") if rec["t"] < stop
             for guid, _, radius in at(rec["t"]) if guid == kept]
    alive = gone is None or gone >= stop
    if alive:
        life = f"alive to {until}"
        life += f" and gone {(gone - stop) / 1000:.0f} s later" if gone is not None else ""
    else:
        life = f"gone at {clock(gone)}"
    size = f"; a median {statistics.median(radii):.0f} yd, at most {max(radii):.0f}" if radii else ""
    return ("pass" if alive else "FAIL"), f"one {math.dist(spot, WALL_STACK):.0f} yd off W saved, {life}{size}"


def pull_parts(trace: Trace) -> list[tuple[str, int, int]]:
    """Phase 1, his 80% transition, phase 2, his 35% transition and phase 3, as `(name, start, stop)`."""
    end = icc.pull_end(trace)
    rises = dict(phase_rises(trace))
    second, third = rises.get("2"), rises.get("3")
    parts = [("P1", 0, next((when for when in (second, third) if when is not None), end))]
    for name, after, when, until in (("80%", "P2", second, third), ("35%", "P3", third, None)):
        if when is not None:
            stop = end if until is None else until
            back = min(resume_mark(trace, when), stop)
            parts += [(name, when, back), (after, back, stop)]
    return parts


def own_stretches(trace: Trace, roles: tuple[str, ...]) -> list[Stretch]:
    """Each snapshot gap up to `STILL_GAP_MS` of a living bot of `roles` seen at both ends, by the later row, while
    it walks for itself: no Gaseous Bloat on it, not riding, no Ooze Eruption hit on it in the 2 s before."""
    parts = pull_parts(trace)
    bloats = windows_by_victim(aura_windows(trace, GASEOUS_BLOAT))
    thrown: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for burst in burst_rows(trace):
        if burst["spell"] in OOZE_ERUPTION:
            for guid in burst["hit"]:
                thrown[guid].append((burst["when"], burst["when"] + THROWN_MS))
    last: dict[int, tuple[int, list]] = {}
    out = []
    for rec in trace.of("snap"):
        when = rec["t"]
        part = next((name for name, start, stop in parts if start <= when < stop), None)
        if part is None:
            continue
        rows = rec.get("u", [])
        aboms = [row for row in rows if trace.entries.get(row[0]) in ABOMINATIONS and len(row) > HEALTH
                 and row[HEALTH] > 0]
        for row in living_bots(trace, rows, roles):
            before = last.get(row[0])
            last[row[0]] = (when, row)
            gap = when - before[0] if before else 0
            if not 0 < gap <= STILL_GAP_MS or inside_any(bloats.get(row[0], []), when) \
                    or inside_any(thrown.get(row[0], []), when) \
                    or any(math.dist(row[1:3], abom[1:3]) <= RIDER_YD for abom in aboms):
                continue
            out.append(Stretch(part, when, gap, math.dist(before[1][1:3], row[1:3]), row))
    return out


def share_of(part: float, whole: float) -> str:
    return f"{100 * part / whole:.0f}%" if whole else "-"


def pace(yards: float, ms: float) -> str:
    return f"{yards * 60000 / ms:.0f}" if ms else "-"


def guide_pool(pool: Pool, good: Callable[[collections.Counter], bool], none: str, trace: Trace) -> tuple[str, str]:
    counts = pool.count(trace)
    if not counts:
        return "n/a", none
    return ("pass" if good(counts) else "FAIL"), pool.text(counts)


def middle_of(counts: collections.Counter, key: str) -> int | None:
    """The median of the values counted under `(key, value)`."""
    held = sorted((name[1], count) for name, count in counts.items() if isinstance(name, tuple) and name[0] == key)
    left = sum(count for _, count in held) / 2
    for value, count in held:
        left -= count
        if left <= 0:
            return value
    return None


def slime_counts(trace: Trace) -> collections.Counter:
    counts: collections.Counter = collections.Counter()
    span = next(((start, stop) for name, start, stop in pull_parts(trace) if name == "P2"), None)
    if span is None:
        return counts
    for when, guid in bite_rows(trace, puddle_lives(trace)):
        if span[0] <= when < span[1]:
            counts["bites"] += 1
            counts["reached"] += guid is not None
    at = live_puddles(trace)
    marks = reserve_marks(trace)
    for rec in trace.of("snap"):
        kept = next((guid for guid, start, stop in marks if start <= rec["t"] < stop), None)
        if kept is None or not span[0] <= rec["t"] < span[1]:
            continue
        for guid, _, radius in at(rec["t"]):
            if guid == kept:
                counts["yards", round(radius)] += 1
    return counts


def slime_text(counts: collections.Counter) -> str:
    size = middle_of(counts, "yards")
    kept = f"the saved one a median {size} yd" if size is not None else "none saved"
    return (f"{share_of(counts['reached'], counts['bites'])} of {counts['bites']} bite(s) in phase 2 reached a slime; "
            f"{kept}")


def slime_good(counts: collections.Counter) -> bool:
    return 100 * counts["reached"] >= BITE_PCT * counts["bites"] and (middle_of(counts, "yards") or 0) <= SAVED_SLIME_YD


def home_counts(trace: Trace) -> collections.Counter:
    counts: collections.Counter = collections.Counter()
    if not heroic(trace):
        return counts
    starts = {name: start for name, start, _ in pull_parts(trace)}
    for gap in own_stretches(trace, STILL_ROLES):
        if gap.part not in TRANSITIONS:
            continue
        role = trace.role(gap.row[0])
        counts[gap.part, role, "ms"] += gap.ms
        counts[gap.part, role, "yards"] += gap.yards
        if gap.when >= starts[gap.part] + HOME_WALK_MS:
            counts[gap.part, "ms"] += gap.ms
            counts[gap.part, "home"] += gap.ms if math.dist(gap.row[1:3], HOME) <= HOME_YD else 0
    back = starts.get("P3")
    for rec in trace.of("snap") if back is not None else ():
        if not back <= rec["t"] <= back + HOME_BACK_MS:
            continue
        boss = boss_row(trace, rec.get("u", []))
        tank = next((row for row in rec.get("u", []) if boss is not None and row[0] == boss[TARGET]), None)
        if tank is None or trace.role(tank[0]) != "tank":
            continue
        healers = living_bots(trace, rec["u"], ("heal",))
        counts["back"] += 1
        counts["healers"] += len(healers)
        counts["near"] += sum(math.dist(row[1:3], tank[1:3]) <= HOME_HEAL_YD for row in healers)
    return counts


def home_text(counts: collections.Counter) -> str:
    shown = []
    for part in TRANSITIONS:
        if counts[part, "ms"]:
            paces = " / ".join(pace(counts[part, role, "yards"], counts[part, role, "ms"]) for role in STILL_ROLES)
            shown.append(f"{part} {share_of(counts[part, 'home'], counts[part, 'ms'])} of their time within "
                         f"{HOME_YD:.0f} yd of it, ranged / healers {paces} yd a minute")
    if counts["back"]:
        near, healers = counts["near"] / counts["back"], counts["healers"] / counts["back"]
        shown.append(f"{near:.1f} of {healers:.1f} healers within {HOME_HEAL_YD:.0f} yd of his tank in his first "
                     f"{HOME_BACK_MS // 1000} s back at 35%")
    return "; ".join(shown)


def home_good(counts: collections.Counter) -> bool:
    home, spent = (sum(counts[part, key] for part in TRANSITIONS) for key in ("home", "ms"))
    return 100 * home >= HOME_PCT * spent


def share_counts(trace: Trace) -> collections.Counter:
    counts: collections.Counter = collections.Counter()
    parts = pull_parts(trace)
    few = FEW_SHARERS[trace.header.get("diff") in RAID_25]
    for burst in burst_rows(trace):
        part = next((name for name, start, stop in parts if start <= burst["when"] < stop), None)
        if burst["spell"] in OOZE_ERUPTION and part is not None:
            counts[part] += 1
            counts[part, "few"] += len(burst["hit"]) <= few
    for _, _, _, shared in reach_rows(trace):
        counts["called"] += 1
        counts["late"] += not shared
    return counts


def share_text(counts: collections.Counter) -> str:
    parts = ", ".join(f"{part} {counts[part, 'few']} of {counts[part]}" for part in PARTS if counts[part])
    return (f"{parts} eruption(s) on {FEW_SHARERS[1]} players or fewer ({FEW_SHARERS[0]} in a 10-player raid); "
            f"{counts['late']} of {counts['called']} called sharer(s) not hit")


def share_good(counts: collections.Counter) -> bool:
    few, hits = sum(counts[part, "few"] for part in PARTS), sum(counts[part] for part in PARTS)
    return 100 * few <= FEW_PCT * hits and 100 * counts["late"] <= LATE_PCT * counts["called"]


def place_counts(trace: Trace) -> collections.Counter:
    counts: collections.Counter = collections.Counter()
    spans = [(start, stop) for name, start, stop in pull_parts(trace) if name not in ("80%", "35%")]
    for rec in notes(trace, "pp.place"):
        if any(start <= rec["t"] < stop for start, stop in spans):
            counts["picks"] += 1
            counts["rule", str(rec.get("txt", "")).split()[0]] += 1
    for gap in own_stretches(trace, STILL_ROLES):
        if gap.part not in ("80%", "35%"):
            counts["ms"] += gap.ms
            counts["yards"] += gap.yards
    if counts["ms"]:
        counts["dead"] += sum(blow_spell(death) in UNBOUND_PLAGUE for death in combat_deaths(trace))
        counts["pulls"] += 1
    return counts if counts["ms"] else collections.Counter()


def place_text(counts: collections.Counter) -> str:
    rules = sorted(((count, name[1]) for name, count in counts.items() if isinstance(name, tuple)), reverse=True)
    shown = f" ({', '.join(f'{rule} {count}' for count, rule in rules)})" if rules else ""
    return (f"{counts['picks'] * 60000 / counts['ms']:.1f} new place(s) and {pace(counts['yards'], counts['ms'])} yd a "
            f"bot-minute in the phases{shown}; {counts['dead']} death(s) to Unbound Plague in {counts['pulls']} "
            f"pull(s)")


def place_good(counts: collections.Counter) -> bool:
    return counts["picks"] * 60000 <= PLACE_PICKS_MIN * counts["ms"]


def melee_counts(trace: Trace) -> collections.Counter:
    counts: collections.Counter = collections.Counter()
    at = live_puddles(trace)
    for gap in own_stretches(trace, ("melee",)):
        if gap.part not in ("P2", "P3"):
            continue
        counts[gap.part, "ms"] += gap.ms
        counts[gap.part, "yards"] += gap.yards
        counts["ms"] += gap.ms
        counts["slime"] += gap.ms if any(math.dist(gap.row[1:3], spot) < radius for _, spot, radius in at(gap.when)) \
            else 0
    born = sorted(births(trace, VOLATILE_OOZE).values())
    rows = rows_before(trace)
    for _, when in crossings(trace) if heroic(trace) else ():
        shown = first_in(born, when)
        melee = living_bots(trace, rows(shown).values(), ("melee",)) if shown is not None else []
        counts["met"] += sum(math.dist(row[1:3], OOZE_SPAWN) <= MELEE_MEET_YD for row in melee)
        counts["melee"] += len(melee)
    return counts if counts["ms"] or counts["melee"] else collections.Counter()


def melee_text(counts: collections.Counter) -> str:
    shown = [f"{part} {pace(counts[part, 'yards'], counts[part, 'ms'])} yd a minute" for part in ("P2", "P3")
             if counts[part, "ms"]]
    if counts["ms"]:
        shown.append(f"{counts['slime'] * 60 / counts['ms']:.1f} s a minute in a slime")
    if counts["melee"]:
        shown.append(f"{counts['met']} of {counts['melee']} within {MELEE_MEET_YD:.0f} yd of the ooze as a "
                     f"transition's first appears")
    return ", ".join(shown)


def melee_good(counts: collections.Counter) -> bool:
    walked, spent = (sum(counts[part, key] for part in ("P2", "P3")) for key in ("yards", "ms"))
    return walked * 60000 <= MELEE_YD_MIN * spent and 100 * counts["met"] >= MELEE_MET_PCT * counts["melee"]


def stand_steps(trace: Trace) -> list[StandStep]:
    """Each snapshot gap a damage dealer bot spent on a stand walk in phases 1-3, the melee only in his reach."""
    spans = [(start, stop) for name, start, stop in pull_parts(trace) if name not in TRANSITIONS]
    walks: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok"):
            walks[rec["g"]].append((rec["t"], str(rec.get("by") or "")))
    casts: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if not rec.get("tr"):
            casts[rec.get("s")].append(rec["t"])
    snaps = [(rec["t"], {row[0]: row for row in rec.get("u", []) if len(row) > TARGET}) for rec in trace.of("snap")]

    def walking(index: int, guid: int) -> bool:
        if not 0 < index < len(snaps):
            return False
        (before, was), (when, now) = snaps[index - 1], snaps[index]
        return guid in was and guid in now and 0 < when - before <= STEP_GAP_MS \
            and STEP_PACE[0] <= math.dist(was[guid][1:3], now[guid][1:3]) * 1000 / (when - before) <= STEP_PACE[1]

    out = []
    for index, (when, rows) in enumerate(snaps):
        him = boss_row(trace, rows.values())
        if him is None or not any(start <= when < stop for start, stop in spans):
            continue
        for row in living_bots(trace, rows.values(), ("melee", "ranged")):
            guid, role = row[0], trace.role(row[0])
            last = bisect.bisect_right(walks[guid], when, key=lambda walk: walk[0]) - 1
            if last < 0 or walks[guid][last][1] != STAND_WALK or not walking(index, guid) \
                    or role == "melee" and (row[TARGET] != him[0] or math.dist(row[1:3], him[1:3]) > STEP_REACH_YD):
                continue
            before, was = snaps[index - 1][0], snaps[index - 1][1][guid]
            turn = math.atan2(row[2] - was[2], row[1] - was[1]) - math.atan2(him[2] - row[2], him[1] - row[1])
            started = bisect.bisect_right(casts[guid], when) - bisect.bisect_right(casts[guid], before)
            out.append(StandStep(role, when - before, started,
                                 all(walking(index + beside, guid) for beside in STEP_MIDDLE),
                                 role == "melee" and abs(math.remainder(turn, 2 * math.pi)) > STEP_AWAY))
    return out


def stride_counts(trace: Trace) -> collections.Counter:
    counts: collections.Counter = collections.Counter()
    for step in stand_steps(trace):
        if step.middle:
            counts[step.role, "ms"] += step.ms
            counts[step.role, "casts"] += step.casts
    return counts


def stride_text(counts: collections.Counter) -> str:
    shown = [f"{role} {counts[role, 'casts'] * 1000 / counts[role, 'ms']:.2f} casts a second over "
             f"{counts[role, 'ms'] / 1000:.0f} s" for role in ("melee", "ranged") if counts[role, "ms"]]
    return ", ".join(shown) + "; was 0.60 and 0.31 at 25H on 1831815cc"


def away_counts(trace: Trace) -> collections.Counter:
    if not any(name not in TRANSITIONS and stop > start for name, start, stop in pull_parts(trace)):
        return collections.Counter()
    return collections.Counter(pulls=1, away=sum(step.ms for step in stand_steps(trace) if step.away))


def away_text(counts: collections.Counter) -> str:
    return (f"{counts['away'] / 1000 / counts['pulls']:.0f} bot-seconds a pull; was 85 at 25H on "
            f"1831815cc")


def pass_counts(trace: Trace) -> collections.Counter:
    if not heroic(trace):
        return collections.Counter()
    branches = holder_spans(trace, "pp.plague", icc.pull_end(trace))
    counts = collections.Counter(pulls=1, dead=sum(blow_spell(death) in UNBOUND_PLAGUE
                                                   for death in combat_deaths(trace)))
    for row in aura_windows(trace, UNBOUND_PLAGUE):
        counts["long"] += row["stop"] - row["start"] > PLAGUE_LONG_MS
        due = next((start for value, start, _ in branches.get(row["victim"], [])
                    if value == "pass" and row["start"] <= start <= row["stop"]), None)
        if due is not None:
            counts["passes"] += 1
            counts["ms"] += row["stop"] - due
            counts["slow"] += row["stop"] - due > PASS_SLOW_MS
    counts["walks"] += len(receive_rows(trace))
    return counts


def pass_text(counts: collections.Counter) -> str:
    mean = f", {counts['ms'] / 1000 / counts['passes']:.1f} s each" if counts["passes"] else ""
    return (f"{counts['slow']} of {counts['passes']} over {PASS_SLOW_MS // 1000} s{mean}, {counts['walks']} walk(s) in "
            f"by a receiver, {counts['long']} carrier(s) over {PLAGUE_LONG_MS // 1000} s; {counts['dead']} death(s) to "
            f"Unbound Plague in {counts['pulls']} pull(s); was 20 of 389, 1.9 s and 9 deaths in 30 pulls on 1831815cc")


def blast_counts(trace: Trace) -> collections.Counter:
    chases = aura_windows(trace, GASEOUS_BLOAT)
    hits = [rec for rec in trace.of("dmg") if rec.get("sp") in CHOKING_EXPLOSION]
    return collections.Counter(chases=len(chases), hit=sum(
        any(rec["d"] == row["victim"] and row["start"] <= rec["t"] <= row["stop"] for rec in hits) for row in chases))


def blast_text(counts: collections.Counter) -> str:
    return (f"{counts['hit']} of {counts['chases']} chase(s) with a Choking Gas Explosion on the kiter; was 2 of 194 "
            f"at 25H on 1831815cc")


def parked_counts(trace: Trace) -> collections.Counter:
    counts: collections.Counter = collections.Counter()
    spans = [(name, start, stop) for name, start, stop in pull_parts(trace) if name in ("P2", "P3")]
    for name, start, stop in spans:
        last = None
        for rec in trace.of("snap"):
            row = boss_row(trace, rec.get("u", [])) if start <= rec["t"] < stop else None
            if row is None:
                continue
            if last is not None and 0 < rec["t"] - last[0] <= STILL_GAP_MS:
                counts[name, "ms"] += rec["t"] - last[0]
                counts[name, "yards"] += math.dist(row[1:3], last[1])
            last = (rec["t"], row[1:3])
        counts[name, "moves"] += sum(start <= when < stop for when in point_moves(trace, name))
        if name == "P3":
            counts["dead"] += sum(start <= death["t"] < stop and trace.role(death["g"]) in ("tank", "melee")
                                  and blow_spell(death) in SLIME_PUDDLE for death in combat_deaths(trace))
    return counts if counts["P2", "ms"] or counts["P3", "ms"] else collections.Counter()


def point_moves(trace: Trace, part: str) -> list[int]:
    """When his hold point (phase 2) or his boss spot (phase 3) became another one."""
    spans = latch_spans(trace, "pp.hold" if part == "P2" else "pp.spot", icc.pull_end(trace))
    return [after[1] for before, after in zip(spans, spans[1:]) if before[0] != after[0]]


def parked_text(counts: collections.Counter) -> str:
    shown = [f"{part} {pace(counts[part, 'yards'], counts[part, 'ms'])} yd and "
             f"{counts[part, 'moves'] * 60000 / counts[part, 'ms']:.1f} new spot(s) a minute" for part in ("P2", "P3")
             if counts[part, "ms"]]
    return ", ".join(shown) + f"; {counts['dead']} tank(s) or melee dead to a slime in phase 3"


def parked_good(counts: collections.Counter) -> bool:
    return all(counts[part, "yards"] * 60000 <= HIS_YD_MIN * counts[part, "ms"] for part in ("P2", "P3"))


def guide_pick_energy(trace: Trace) -> tuple[str, str]:
    chases = chase_rows(trace)
    shown, low, total = [], 0, 0
    for name, start, stop in pull_parts(trace):
        energies = [chase["energy"] or 0 for chase in chases if start <= chase["start"] < stop]
        if name == "P3" or not energies:
            continue
        under = sum(energy < SPIT_ENERGY for energy in energies)
        low, total = low + under, total + len(energies)
        shown.append(f"{name} {under} of {len(energies)}")
    if not total:
        return "n/a", "no Gaseous Bloat before he took the abomination back"
    return ("pass" if not low else "FAIL"), \
        f"{low} of {total} cloud pick(s) with it under {SPIT_ENERGY} energy or unridden: {', '.join(shown)}"


def living_bots(trace: Trace, rows, roles: tuple[str, ...]) -> list:
    return [row for row in rows if len(row) > HEALTH and row[HEALTH] > 0 and row[0] not in trace.humans
            and trace.role(row[0]) in roles]


def boss_row(trace: Trace, rows) -> list | None:
    return next((row for row in rows if trace.entries.get(row[0]) == PUTRICIDE and len(row) > HEALTH), None)


def guide_ooze_spawn(trace: Trace) -> tuple[str, str]:
    start = max((born for born, _ in first_pair(trace).values()), default=None)
    if start is None:
        return "n/a", "no slime landed"
    spans = [(begin, end) for name, begin, end in pull_parts(trace) if name in ("P1", "P2")]
    yards: list[float] = []
    spread: list[float] = []
    for rec in trace.of("snap"):
        boss = boss_row(trace, rec.get("u", []))
        if boss is None or rec["t"] < start or not any(begin <= rec["t"] < end for begin, end in spans):
            continue
        yards.append(math.dist(boss[1:3], OOZE_SPAWN))
        spread.extend(math.dist(row[1:3], boss[1:3]) for row in living_bots(trace, rec["u"], STILL_ROLES))
    if not yards:
        return "n/a", "no snapshot of him in phases 1-2 after the first pair"
    share = 100 * sum(yard <= OOZE_SPAWN_YD for yard in yards) // len(yards)
    shown = f", the ranged and healers a median {statistics.median(spread):.0f} yd from him" if spread else ""
    return ("pass" if share >= OOZE_SPAWN_PCT else "FAIL"), \
        (f"{share}% of his time within {OOZE_SPAWN_YD:.0f} yd of the ooze's spawn, a median "
         f"{statistics.median(yards):.0f} yd off{shown}")


def guide_melee_side(trace: Trace) -> tuple[str, str]:
    at = live_puddles(trace)
    stop = p1_p2_end(trace)
    near = inside = 0
    for rec in trace.of("snap"):
        boss = boss_row(trace, rec.get("u", [])) if 0 <= rec["t"] < stop else None
        puddles = at(rec["t"]) if boss is not None else []
        if not puddles:
            continue
        for row in living_bots(trace, rec["u"], ("melee",)):
            if math.dist(row[1:3], boss[1:3]) <= MELEE_SIDE_YD:
                near += 1
                inside += any(math.dist(row[1:3], spot) < radius for _, spot, radius in puddles)
    if not near:
        return "n/a", f"no melee bot within {MELEE_SIDE_YD:.0f} yd of him with a slime down in phases 1-2"
    share = 100 * inside // near
    return ("pass" if share <= MELEE_SIDE_PCT else "FAIL"), f"{share}% of {near} snapshot(s) inside a slime"


def still_rows(trace: Trace) -> tuple[int, int, float]:
    """`(moving ms, alive ms, yards)` of the living ranged and healer bots over phases 1-2, each snapshot gap up
    to `STILL_GAP_MS` counted for a bot seen alive at both ends, moving by the later snapshot's flag."""
    stop = p1_p2_end(trace)
    last: dict[int, tuple[int, list]] = {}
    moving = alive = 0
    yards = 0.0
    for rec in trace.of("snap"):
        when = rec["t"]
        if not 0 <= when < stop:
            continue
        for row in living_bots(trace, rec.get("u", []), STILL_ROLES):
            before = last.get(row[0])
            last[row[0]] = (when, row)
            gap = when - before[0] if before else 0
            if not 0 < gap <= STILL_GAP_MS:
                continue
            alive += gap
            moving += gap if len(row) > MOVING and row[MOVING] else 0
            yards += math.dist(before[1][1:3], row[1:3])
    return moving, alive, yards


def guide_still(trace: Trace) -> tuple[str, str]:
    moving, alive, yards = still_rows(trace)
    if not alive:
        return "n/a", "no living ranged or healer bot seen in phases 1-2"
    share = 100 * moving // alive
    pace = yards * 60000 / alive
    good = share <= STILL_MOVING_PCT and pace <= STILL_YD_MIN
    return ("pass" if good else "FAIL"), f"moving {share}% of their time, {pace:.0f} yd a minute"


def windows_by_victim(windows: list[dict]) -> dict[int, list[tuple[int, int]]]:
    out: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for row in windows:
        out[row["victim"]].append((row["start"], row["stop"]))
    return out


def inside_any(spans: list[tuple[int, int]], when: int) -> bool:
    return any(start <= when <= stop for start, stop in spans)


def ooze_reach_rows(trace: Trace) -> tuple[int, int, int, int]:
    """`(in reach, counted, in reach off a stack, counted off a stack)`: the living ranged bot snapshots of
    phases 1-2 with a live Volatile Ooze, in reach when its nearest is within 30 yd (35 for a hunter). A kiter,
    a rooted ooze victim, a Gas Variable bot and a rider (within 1 yd of a live abomination) are left out; off a
    stack is `pp.stack` `none` then."""
    stop = p1_p2_end(trace)
    busy = [windows_by_victim(aura_windows(trace, spells)) for spells in (GASEOUS_BLOAT, ADHESIVE, GAS_VARIABLE)]
    stacks = holder_spans(trace, "pp.stack")
    within = counted = off_within = off_counted = 0
    for rec in trace.of("snap"):
        when = rec["t"]
        if not 0 <= when < stop:
            continue
        rows = rec.get("u", [])
        oozes = [row for row in rows if trace.entries.get(row[0]) == VOLATILE_OOZE and len(row) > HEALTH
                 and row[HEALTH] > 0]
        if not oozes:
            continue
        aboms = [row for row in rows if trace.entries.get(row[0]) in ABOMINATIONS and len(row) > HEALTH
                 and row[HEALTH] > 0]
        for row in living_bots(trace, rows, ("ranged",)):
            guid = row[0]
            if any(inside_any(spans.get(guid, ()), when) for spans in busy) or \
                    any(math.dist(row[1:3], abom[1:3]) <= RIDER_YD for abom in aboms):
                continue
            reach = HUNTER_OOZE_REACH_YD if trace.classes.get(guid) == CLASS_HUNTER else OOZE_REACH_YD
            near = min(math.dist(row[1:3], ooze[1:3]) for ooze in oozes) <= reach
            counted += 1
            within += near
            held = next((value for value, start, end in stacks.get(guid, ()) if start <= when < end), "none")
            if held in ("none", ""):
                off_counted += 1
                off_within += near
    return within, counted, off_within, off_counted


def guide_ooze_reach(trace: Trace) -> tuple[str, str]:
    within, counted, off_within, off_counted = ooze_reach_rows(trace)
    if not off_counted:
        return "n/a", "no ranged bot off a stack with a live ooze in phases 1-2"
    share = 100 * off_within // off_counted
    return ("pass" if share >= OOZE_REACH_PCT else "FAIL"), \
        f"{share}% of {off_counted} snapshot(s) off a stack, {100 * within // counted}% with the stackers"


def opening_rows(trace: Trace) -> dict:
    """At the pull: each damage dealer bot's first damage (s, its `dealt` first growing past its first
    snapshot's), his first snapshot target and when his target first was a tank."""
    base: dict[int, int] = {}
    first: dict[int, float] = {}
    target = tank = None
    for rec in trace.of("snap"):
        when = rec["t"]
        if when > OPENING_WATCH_MS:
            break
        rows = rec.get("u", [])
        if tank is None and when >= 0:
            boss = boss_row(trace, rows)
            if boss is not None and len(boss) > TARGET and boss[TARGET]:
                target = target or (boss[TARGET], when)
                tank = when if trace.role(boss[TARGET]) == "tank" else None
        for row in living_bots(trace, rows, DEALER_ROLES):
            dealt = row[DEALT] if len(row) > DEALT else 0
            base.setdefault(row[0], dealt)
            if when > 0 and row[0] not in first and dealt > base[row[0]]:
                first[row[0]] = when / 1000
    return {"first": first, "target": target, "tank": tank}


def wall_rows(trace: Trace) -> dict:
    """From the pull to the first slime's first snapshot, the living bots but the one he targets and the
    driver: `(on W, seen)` in the first snapshot and over all of them, and their Disengages and Blinks."""
    landed = min((born for born, _ in first_pair(trace).values()), default=None)
    stop = OPENING_WATCH_MS if landed is None else landed
    drivers = [(int(value), start, end) for value, start, end
               in latch_spans(trace, "pp.driver", icc.pull_end(trace)) if value.isdigit()]
    pulled = None
    on = seen = 0
    for rec in trace.of("snap"):
        if not 0 <= rec["t"] < stop:
            continue
        rows = rec.get("u", [])
        boss = boss_row(trace, rows)
        busy = {guid for guid, start, end in drivers if start <= rec["t"] < end}
        if boss is not None and len(boss) > TARGET:
            busy.add(boss[TARGET])
        yards = [math.dist(row[1:3], WALL_STACK) for row in living_bots(trace, rows, BOT_ROLES) if row[0] not in busy]
        near = sum(yard <= WALL_STACK_YD for yard in yards)
        if pulled is None and yards:
            pulled = (near, len(yards))
        on, seen = on + near, seen + len(yards)
    bots = {member["g"] for member in trace.header.get("roster", [])} - set(trace.humans)
    jumps = sum(guid in bots and 0 <= when < stop for guid, when in cast_rows(trace, DISENGAGE + BLINK))
    return {"pulled": pulled, "on": on, "seen": seen, "jumps": jumps, "landed": landed}


def guide_wall_stack(trace: Trace) -> tuple[str, str]:
    row = wall_rows(trace)
    if row["pulled"] is None:
        return "n/a", "no snapshot of the raid at the pull"
    on, seen = row["pulled"]
    share = 100 * row["on"] // row["seen"]
    good = on == seen and share >= WALL_STACK_PCT and not row["jumps"]
    until = "no slime landed" if row["landed"] is None else f"the first slime at {row['landed'] / 1000:.1f} s"
    return ("pass" if good else "FAIL"), \
        (f"{on} of {seen} on W at the pull, {share}% of their snapshots to it; {until}; {row['jumps']} Disengage(s) "
         f"or Blink(s)")


def slime_drawn(trace: Trace, when: int, spot: tuple[float, float], driver: str) -> bool:
    """Whether a tank or the driver stood within 6 yd of the spot in the 4 s before a slime showed there."""
    for rec in trace.of("snap"):
        if when - SLIME_FLIGHT_MS <= rec["t"] <= when:
            for row in rec.get("u", []):
                if len(row) > 2 and (trace.role(row[0]) == "tank" or str(row[0]) == driver) \
                        and math.dist(row[1:3], spot) <= SLIME_DRAWN_YD:
                    return True
    return False


def guide_first_slimes(trace: Trace) -> tuple[str, str]:
    pair = first_pair(trace)
    if not pair:
        return "n/a", "no slime landed"
    drivers = latch_spans(trace, "pp.driver", icc.pull_end(trace))
    shown, stray = [], 0
    for when, spot in sorted(pair.values(), key=lambda slime: math.dist(slime[1], WALL_STACK)):
        yards = math.dist(spot, WALL_STACK)
        driver = next((value for value, start, stop in drivers if start <= when < stop and value != "0"), "")
        drawn = yards > WALL_SLIME_YD and slime_drawn(trace, when, spot, driver)
        stray += yards > WALL_SLIME_YD and not drawn
        shown.append(f"{yards:.0f}" + (" (a tank's or the driver's)" if drawn else ""))
    return ("FAIL" if stray else "pass"), f"{len(shown)} slime(s) " + " and ".join(shown) + " yd off W"


def guide_opening(trace: Trace) -> tuple[str, str]:
    first = opening_rows(trace)["first"]
    if not first:
        return "n/a", "no damage dealer bot hit anything in the pull's first 30 s"
    damage = statistics.median(first.values())
    return ("pass" if damage <= OPENING_DAMAGE_S else "FAIL"), \
        f"first damage a median {damage:.1f} s in, the last bot's {max(first.values()):.1f} s"


def guide_first_target(trace: Trace) -> tuple[str, str]:
    opening = opening_rows(trace)
    target, tank = opening["target"], opening["tank"]
    if target is None:
        return "n/a", "no target of his seen in the pull's first 30 s"
    guid, when = target
    kind = trace.role(guid)
    if kind == "?" and guid in trace.owners:
        kind = "pet"
    said = f"{trace.name(guid)} ({kind}) at {when / 1000:.1f} s"
    if kind in ("tank", "pet") or tank is None:
        return ("pass" if kind == "tank" else "FAIL"), said
    hits = sum(trace.entries.get(rec.get("s")) == PUTRICIDE and trace.role(rec.get("d")) not in ("tank", "?")
               and 0 <= rec["t"] < tank for rec in trace.of("dmg"))
    return ("pass" if tank - when <= TANK_TAKES_MS and not hits else "FAIL"), \
        f"{said}, a tank from {tank / 1000:.1f} s, {hits} hit(s) on others before"


def guide_eat_slash(trace: Trace) -> tuple[str, str]:
    slashes: dict[int, list[int]] = collections.defaultdict(list)
    eats = []
    for rec in trace.of("cast"):
        if rec.get("sp") in MUTATED_SLASH:
            slashes[rec.get("s")].append(rec["t"])
        elif rec.get("sp") in EAT_OOZE:
            eats.append(rec)
    if not eats:
        return "n/a", "no Eat Ooze cast"
    at = rows_before(trace)
    reach = paired = 0
    for rec in eats:
        seen = at(rec["t"])
        row = seen.get(rec.get("s"))
        target = seen.get(row[TARGET]) if row and len(row) > TARGET else None
        if not target or len(target) <= HEALTH or target[HEALTH] <= 0:
            continue
        limit = SLASH_REACH_YD if trace.entries.get(target[0]) == PUTRICIDE else ADD_SLASH_REACH_YD
        if math.dist(row[1:3], target[1:3]) > limit:
            continue
        reach += 1
        paired += any(abs(when - rec["t"]) <= EAT_SLASH_MS for when in slashes.get(rec.get("s"), ()))
    if not reach:
        return "n/a", f"no eat with its target in reach; {len(eats)} eat(s) in all"
    share = 100 * paired // reach
    return ("pass" if share >= EAT_SLASH_PCT else "FAIL"), \
        (f"{paired} of {reach} eat(s) with its target in reach slashed within {EAT_SLASH_MS / 1000:.0f} s; "
         f"{len(eats)} eat(s) in all")


def crossings(trace: Trace) -> list[tuple[str, int]]:
    return [(f"{'80' if value == '2' else '35'}%", start) for value, start in phase_rises(trace)]


def first_in(times: list[int], start: int) -> int | None:
    return next((when for when in times if start <= when <= start + TRANSITION_MS), None)


def guide_places_kept(trace: Trace) -> tuple[str, str]:
    if not heroic(trace):
        return "n/a", "normal mode: Tear Gas stuns the raid"
    third = phase_three(trace)
    if third is None:
        return "n/a", "he never reached 35%"
    pick = first_in(sorted(rec["t"] for rec in trace.of("cast") if rec.get("sp") in ADHESIVE), third)
    rows = living_bots(trace, rows_before(trace)(pick).values(), STILL_ROLES) if pick is not None else []
    if not rows:
        return "n/a", "no ooze pick seen after 35%"
    yards = statistics.median(math.dist(row[1:3], TABLE) for row in rows)
    return ("pass" if yards >= PLACES_TABLE_YD else "FAIL"), \
        f"the ranged and healers a median {yards:.0f} yd from his table at the first ooze pick after 35%"


def kite_clear_rows(trace: Trace) -> list[dict]:
    """Each chase's seconds within 15 yd of another player's Volatile Ooze root from 3 s in, its accepted kite walks
    heading within 60 degrees of a cloud under 30 yd off, and the eruptions that hit its kiter from 3 s in."""
    rows = rows_before(trace)
    roots = aura_windows(trace, ADHESIVE)
    bursts = [burst for burst in burst_rows(trace) if burst["spell"] in OOZE_ERUPTION]
    walks = [rec for rec in trace.of("move") if rec.get("by") == KITE_WALK and rec.get("ok")]
    stamps = [rec for rec in trace.of("snap") if rec["t"] >= 0]
    out = []
    for bloat in aura_windows(trace, GASEOUS_BLOAT):
        kiter, cloud, start, stop = bloat["victim"], bloat["source"], bloat["start"], bloat["stop"]
        near = last = 0
        for rec in stamps[bisect.bisect_left(stamps, start + KITE_LEAVE_MS, key=lambda stamp: stamp["t"]):]:
            when = rec["t"]
            if when > stop:
                break
            spent, last = min(when - last, SNAP_GAP_MS) if last else 0, when
            seen = {row[0]: row for row in rec.get("u", []) if len(row) > 2}
            near += spent if kiter in seen and any(
                root["victim"] != kiter and root["start"] <= when < root["stop"] and root["victim"] in seen
                and math.dist(seen[kiter][1:3], seen[root["victim"]][1:3]) < KITE_CLEAR_YD for root in roots) else 0
        toward = 0
        for rec in walks:
            if rec["g"] != kiter or not start <= rec["t"] <= stop:
                continue
            seen = rows(rec["t"])
            if kiter not in seen or cloud not in seen:
                continue
            here, there = seen[kiter][1:3], seen[cloud][1:3]
            gap, length = math.dist(here, there), math.dist(here, (rec["x"], rec["y"]))
            if gap < 0.1 or gap >= KITE_TOWARD_YD or length < STEP_MIN_YD:
                continue
            along = (rec["x"] - here[0]) * (there[0] - here[0]) + (rec["y"] - here[1]) * (there[1] - here[1])
            toward += along / (gap * length) > KITE_TOWARD_COS
        out.append({"start": start, "kiter": kiter, "near": near / 1000, "toward": toward,
                    "hit": sum(kiter in burst["hit"] and start + KITE_LEAVE_MS <= burst["when"] <= stop
                               for burst in bursts)})
    return out


def guide_kite_clear(trace: Trace) -> tuple[str, str]:
    chases = kite_clear_rows(trace)
    if not chases:
        return "n/a", "no Gaseous Bloat landed"
    near = [chase for chase in chases if chase["near"] > KITE_NEAR_SECS]
    toward = sum(chase["toward"] > 0 for chase in chases)
    hit = sum(chase["hit"] for chase in chases)
    return ("FAIL" if near or toward or hit else "pass"), \
        (f"{len(near)} of {len(chases)} chase(s) over {KITE_NEAR_SECS:.0f} s within {KITE_CLEAR_YD:.0f} yd of an ooze's "
         f"target, {sum(chase['near'] for chase in chases):.0f} s in all; {toward} with a walk at the cloud; "
         f"{hit} eruption hit(s) on a kiter")


def guide_cloud_hits(trace: Trace) -> tuple[str, str]:
    if not heroic(trace):
        return "n/a", "normal mode: melee keep off a re-picking cloud"
    picks = sorted((rec["t"], rec.get("s")) for rec in trace.of("cast")
                   if rec.get("sp") in GASEOUS_BLOAT and not rec.get("tr"))
    if not picks:
        return "n/a", "no Gaseous Bloat cast"
    melee = {guid for guid in roster_guids(trace) if trace.role(guid) in ("melee", "tank") and guid not in trace.humans}
    hits: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("s") in melee and trace.entries.get(rec.get("d")) == GAS_CLOUD:
            hits[rec["d"]].append((rec["t"], rec["s"]))
    marks = [when for _, when in crossings(trace)]
    variable = aura_windows(trace, OOZE_VARIABLE)
    rows = rows_before(trace)
    picked: set[int] = set()
    early = late = near = missed = 0
    for when, cloud in picks:
        first = cloud not in picked
        picked.add(cloud)
        window = [guid for at, guid in hits.get(cloud, ()) if when - CLOUD_PICK_MS < at <= when + CLOUD_HIT_MS]
        early += len(window)
        late += sum(1 for at, _ in hits.get(cloud, ())
                    if when + CLOUD_HIT_MS + CLOUD_LEAVE_MS < at <= when + BLOAT_CAST_MS)
        seen = rows(when)
        if not first or cloud not in seen or not any(mark <= when <= mark + TRANSITION_MS for mark in marks):
            continue
        close = {row[0] for row in living_bots(trace, seen.values(), ("melee", "tank"))
                 if math.dist(row[1:3], seen[cloud][1:3]) <= FRESH_REACH_YD and not covering(variable, row[0], when)}
        near += len(close)
        missed += len(close - set(window))
    return ("pass" if not late and not missed else "FAIL"), \
        (f"{late} melee hit(s) {(CLOUD_HIT_MS + CLOUD_LEAVE_MS) / 1000:.1f}-{BLOAT_CAST_MS / 1000:.0f} s into a pick, "
         f"{early} in its first {CLOUD_HIT_MS / 1000:.1f} s, over {len(picks)} pick(s); {missed} of {near} melee "
         f"within {FRESH_REACH_YD:.0f} yd of a transition's new cloud never hit it")


def phase_three(trace: Trace) -> int | None:
    return next((start for value, start, _ in icc.phase_steps(trace) if value == "3"), None)


def table_fouled(trace: Trace, start: int) -> int | None:
    lives = puddle_lives(trace)
    eats = puddle_eats(trace, lives)
    pauses = tear_gas_spans(trace)
    for rec in trace.of("snap"):
        when = rec["t"]
        if when < start:
            continue
        for guid, (born, gone, spot) in lives.items():
            if born <= when and (gone is None or when < gone):
                stacks = puddle_stacks(born, when, eats.get(guid, []), pauses)[0]
                if math.dist(spot, TABLE) < puddle_radius(stacks) + TABLE_FOUL_YD:
                    return when
    return None


def guide_p3_table(trace: Trace) -> tuple[str, str]:
    third = phase_three(trace)
    if third is None:
        return "n/a", "no phase 3"
    swing = resumed_at(trace, third)
    if swing is None:
        return "n/a", f"no swing of his from {RESUME_AFTER_MS // 1000} s after 35%"
    fouled = table_fouled(trace, third)
    if fouled is not None and fouled <= swing:
        return "n/a", (f"a puddle fouled his table {(fouled - third) / 1000:.1f} s after 35%, before his first "
                       f"phase 3 swing")
    boss = boss_row(trace, rows_before(trace)(swing).values())
    if boss is None:
        return "n/a", "no snapshot of him before his first phase 3 swing"
    yards = math.dist(boss[1:3], TABLE)
    stop = icc.pull_end(trace) if fouled is None else fouled
    near = total = 0
    for rec in trace.of("snap"):
        row = boss_row(trace, rec.get("u", [])) if swing <= rec["t"] < stop else None
        if row is not None and row[HEALTH] > 0:
            total += 1
            near += math.dist(row[1:3], TABLE) <= NEAR_TABLE_YD
    share = 100 * near // total if total else 100
    until = "the pull's end" if fouled is None else "a puddle fouled his table"
    good = (yards <= P3_TABLE_YD or not heroic(trace)) and share >= NEAR_TABLE_PCT
    return ("pass" if good else "FAIL"), \
        (f"first phase 3 swing {(swing - third) / 1000:.1f} s after 35%, {yards:.0f} yd from his table; "
         f"{share}% of the {(stop - swing) / 1000:.1f} s from it to {until} within {NEAR_TABLE_YD:.0f} yd")


def raid_dealt(trace: Trace, start: int, stop: int) -> int:
    """What the roster dealt from `start` to `stop`, off each player's `dealt` in the first and last snapshot."""
    first: dict[int, int] = {}
    last: dict[int, int] = {}
    players = set(roster_guids(trace))
    for rec in trace.of("snap"):
        if start <= rec["t"] <= stop:
            for row in rec.get("u", []):
                if row[0] in players and len(row) > DEALT:
                    first.setdefault(row[0], row[DEALT])
                    last[row[0]] = row[DEALT]
    return sum(max(0, last[guid] - first[guid]) for guid in first)


def blow_spell(death: dict) -> int | None:
    rewind = sorted((row for row in death.get("rewind") or [] if len(row) >= 3), key=lambda row: row[0])
    return rewind[-1][2] if rewind else None


def guide_last_phase(trace: Trace) -> tuple[str, str]:
    third = phase_three(trace)
    if third is None:
        return "n/a", "no phase 3"
    start, end = resumed_at(trace, third), icc.pull_end(trace)
    if start is None:
        return "n/a", f"no swing of his from {RESUME_AFTER_MS // 1000} s after 35%"
    dealt = raid_dealt(trace, start, end)
    secs = max(1, end - start) / 1000
    shown = f"{secs:.0f} s from his first swing, the raid's damage {kilo(int(dealt / secs))} a second"
    if not heroic(trace):
        return "n/a", f"{shown}; normal mode: no Unbound Plague"
    dead = sum(1 for death in combat_deaths(trace) if death["t"] >= third and blow_spell(death) in UNBOUND_PLAGUE)
    return ("pass" if not dead else "FAIL"), f"{shown}; {dead} death(s) to Unbound Plague"


def guide_spit_hold(trace: Trace) -> tuple[str, str]:
    if not heroic(trace):
        return "n/a", "normal mode: no ooze spit hold"
    end = icc.pull_end(trace)
    rises = dict(phase_rises(trace))
    second, third = rises.get("2"), rises.get("3")
    windows = [("phase 1", 0, end if second is None else second)]
    if second is not None:
        windows.append(("80% transition", second, resume_mark(trace, second)))
    late = health_cross(trace, SPIT_HOLD_LATE_PCT) if third is not None else None
    if late is not None and late <= third:
        windows.append((f"{SPIT_HOLD_LATE_PCT}-35%", late, third))
    if third is not None:
        windows.append(("35% transition", third, resume_mark(trace, third)))
    spits = [when for when, target, _ in spit_rows(trace) if trace.entries.get(target) == VOLATILE_OOZE]

    def spat(start: int, stop: int) -> int:
        return sum(1 for when in spits if start <= when < stop)

    counts = [(label, spat(start, stop)) for label, start, stop in windows]
    shown = ", ".join(f"{label} {count}" for label, count in counts) + " ooze spit(s)"
    if second is not None:
        energy = next((row[13] for guid, row in rows_before(trace)(second).items()
                       if trace.entries.get(guid) in ABOMINATIONS and len(row) > 13 and row[12] == ENERGY), None)
        shown += f"; {energy:.0f} energy at 80%" if energy is not None else "; not ridden at 80%"
    return ("pass" if not any(count for _, count in counts) else "FAIL"), shown


def guide_lust(trace: Trace) -> tuple[str, str]:
    if heroic(trace):
        return "n/a", "heroic: no Tear Gas"
    casts = sorted(rec["t"] for rec in trace.of("cast") if rec.get("sp") in LUST)
    if not casts:
        return "n/a", "no Bloodlust or Heroism cast"
    third = phase_three(trace)
    if third is None:
        return "FAIL", f"Bloodlust at {clock(casts[0])} with no phase 3"
    gas = [rec["t"] for rec in trace.of("aura") if rec.get("sp") in TEAR_GAS and rec.get("r")
           and third <= rec["t"] <= third + TRANSITION_MS]
    ended = max(gas) if gas else resumed_at(trace, third)
    if ended is None:
        return "n/a", "no Tear Gas end or swing of his after 35%"
    good = casts[0] >= ended - LUST_SLACK_MS
    return ("pass" if good else "FAIL"), \
        (f"first Bloodlust {(casts[0] - third) / 1000:.1f} s after 35%, Tear Gas over "
         f"{(ended - third) / 1000:.1f} s after it")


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


def unit_rows(trace: Trace):
    """A lookup `(guid, when) -> row`: the unit's own last snapshot row at or before `when`, if 5 s old or less.
    A snapshot can leave units out, so the last whole snapshot would lose them."""
    tracks: dict[int, tuple[list[int], list]] = {}
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if len(row) > HEALTH:
                times, rows = tracks.setdefault(row[0], ([], []))
                times.append(rec["t"])
                rows.append(row)

    def at(guid: int, when: int) -> list | None:
        times, rows = tracks.get(guid, ([], []))
        index = bisect.bisect_right(times, when) - 1
        return rows[index] if index >= 0 and when - times[index] <= SEEN_MS else None
    return at


def guide_taunt_reach(trace: Trace) -> tuple[str, str]:
    third = phase_three(trace)
    if third is None:
        return "n/a", "no phase 3"
    applied = [(rec["t"], rec["d"]) for rec in trace.of("aura")
               if rec["t"] >= third and rec.get("sp") in MUTATED_PLAGUE and not rec.get("r")]
    if len(applied) < 2:
        return "n/a", "under 2 Mutated Plague applications in phase 3"
    boss = next((guid for guid, entry in trace.entries.items() if entry == PUTRICIDE), None)
    tanks = [guid for guid in roster_guids(trace) if trace.role(guid) == "tank" and guid not in trace.humans]
    walks = [(rec["g"], rec["t"], rec.get("by")) for rec in trace.of("move")
             if rec.get("ok") and rec.get("by") in (STAND_WALK, DODGE_WALK)]
    at = unit_rows(trace)
    judged = missed = bounced = 0
    for when, holder in applied[1:]:
        him = at(boss, when - TAUNT_LEAD_MS) if boss is not None else None
        others = [(guid, row) for guid, row in ((guid, at(guid, when - TAUNT_LEAD_MS)) for guid in tanks
                                                if guid != holder) if row is not None and row[HEALTH] > 0]
        if him is None or not others:
            continue
        judged += 1
        if any(math.dist(row[1:3], him[1:3]) <= TAUNT_YD for _, row in others):
            continue
        missed += 1
        recent = {(guid, by) for guid, moved, by in walks if when - BOUNCE_LOOKBACK_MS <= moved <= when}
        bounced += any((guid, STAND_WALK) in recent and (guid, DODGE_WALK) in recent for guid, _ in others)
    if not judged:
        return "n/a", "no snapshot of him and another living tank bot before a later phase 3 application"
    peak = max(plague_peaks(trace).values())
    turned = f", {bounced} with its stand walk and a dodge in the {BOUNCE_LOOKBACK_MS // 1000} s before" \
        if missed else ""
    return ("pass" if not missed else "FAIL"), \
        (f"{missed} of {judged} later phase 3 application(s) with no other tank bot within {TAUNT_YD:.0f} yd of "
         f"him{turned}; peak {peak} stacks")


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
    snaps = [(rec["t"], {row[0]: row[HEALTH] for row in rec.get("u", []) if len(row) > HEALTH})
             for rec in trace.of("snap")]

    def living(guid: int, when: int) -> bool:
        died = [death for death in deaths.get(guid, ()) if death < when]
        if not died:
            return True
        seen = [rows[guid] for stamp, rows in snaps if max(died) < stamp < when and guid in rows]
        return bool(seen) and seen[-1] > 0

    short = 0
    for burst in eruptions:
        alive = {guid for guid in healers - {burst["on"][0]} if living(guid, burst["when"])}
        short += len(alive - burst["hit"]) < min(SLOT_HEALERS, len(alive))
    return ("pass" if not short else "FAIL"), \
        f"{len(eruptions) - short} of {len(eruptions)} eruption(s) missed {SLOT_HEALERS} living healer bots"


def stack_ring_empty(victim: tuple[float, float]) -> bool:
    return all(math.dist(ROOM_CENTRE, (victim[0] + radius * math.cos(2 * math.pi * step / STACK_BEARINGS),
                                       victim[1] + radius * math.sin(2 * math.pi * step / STACK_BEARINGS))) > ROOM_YD
               for radius in STACK_RING_YD for step in range(STACK_BEARINGS))


def guide_stack_clear(trace: Trace) -> tuple[str, str]:
    hits = [rec for rec in trace.of("dmg") if rec.get("sp") in CHOKING_EXPLOSION + MALLEABLE_GOO]
    if not hits:
        return "n/a", "no Choking Gas Explosion or Malleable Goo hit a player"
    spans = holder_spans(trace, "pp.stack", icc.pull_end(trace))
    deaths: dict[int, list[int]] = collections.defaultdict(list)
    for death in combat_deaths(trace):
        deaths[death["g"]].append(death["t"])

    def victim_of(rec: dict) -> int | None:
        return next((int(value) for value, start, stop in spans.get(rec.get("d"), ())
                     if start <= rec["t"] < stop and value.isdigit() and value != "0"), None)

    at = positions_before(trace)
    caught = [(rec, victim) for rec in hits if (victim := victim_of(rec)) is not None]
    blasts = sum(rec["sp"] in CHOKING_EXPLOSION for rec, _ in caught)
    fatal = sum(any(0 <= when - rec["t"] <= BLOW_MS for when in deaths.get(rec["d"], ())) for rec, _ in caught)
    ringless = sum(1 for rec, victim in caught if victim in at(rec["t"]) and stack_ring_empty(at(rec["t"])[victim]))
    return ("pass" if not caught else "FAIL"), \
        (f"{len(caught)} of {len(hits)} hit(s) on a bot stacked on an ooze's victim: {blasts} blast, "
         f"{len(caught) - blasts} goo, {fatal} fatal, {ringless} on a victim with no stack point in the room")


def guide_abom_puddles(trace: Trace) -> tuple[str, str]:
    own, twin, stray = puddle_wear(trace)
    total = own + twin + stray
    if not total:
        return "n/a", "no Slime Puddle on the abomination"
    share = 100 * stray // total
    return ("pass" if share < STRAY_PUDDLE_PCT else "FAIL"), \
        (f"{share}% of its {kilo(total)} Slime Puddle damage from puddles it wasn't eating, "
         f"{100 * twin // total}% from one overlapping its meal past every eating spot")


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


def guide_boosts(trace: Trace) -> tuple[str, str]:
    uses = [(rec["d"], rec["t"]) for rec in trace.of("aura")
            if rec.get("sp") in BOOSTS and not rec.get("r") and rec.get("d") not in trace.humans and rec["t"] >= 0]
    if not uses:
        return "n/a", "no Nitro Boosts, Sprint or Dash used"
    bloats = aura_windows(trace, GASEOUS_BLOAT)
    at = positions_before(trace)
    limit = CLOUD_REACH_YD + BOOST_YD + BOOST_SLACK_YD
    close, far, loose = 0, [], 0
    for guid, when in uses:
        bloat = next((row for row in bloats if row["victim"] == guid and row["start"] <= when <= row["stop"]), None)
        seen = at(when)
        if bloat is None or guid not in seen or bloat["source"] not in seen:
            loose += 1
            continue
        gap = math.dist(seen[guid], seen[bloat["source"]])
        if gap <= limit:
            close += 1
        else:
            far.append(gap)
    shown = f", the farther a median {statistics.median(far):.0f} yd off" if far else ""
    return ("pass" if not far and not loose else "FAIL"), \
        f"{len(uses)} use(s): {close} close, {len(far)} farther{shown}, {loose} off a kite"


def guide_open(trace: Trace) -> tuple[str, str]:
    if not heroic(trace):
        return "n/a", "normal has no phase 1 gate"
    boss = next((guid for guid, entry in trace.entries.items() if entry == PUTRICIDE), None)
    cross = next((when for label, when in crossings(trace) if label == "80%"), icc.pull_end(trace))
    stamps = snapshot_rows(trace, 0, cross)
    held, dealers, on = [], 0, 0
    for (when, seen), (after_at, after) in zip(stamps, stamps[1:]):
        him = seen.get(boss)
        adds = any(trace.entries.get(guid) in (VOLATILE_OOZE, GAS_CLOUD) and row[HEALTH] > 0
                   for guid, row in seen.items())
        if him is None or adds or not OPEN_PCT[0] < him[HEALTH] <= OPEN_PCT[1]:
            continue
        held.append((when, after_at))
        for guid, row in seen.items():
            if guid in trace.humans or trace.role(guid) not in DEALER_ROLES or row[HEALTH] <= 0 or len(row) <= DEALT:
                continue
            dealers += 1
            later = after.get(guid)
            on += row[TARGET] == boss and later is not None and len(later) > DEALT and later[DEALT] > row[DEALT]
    if not dealers:
        return "n/a", f"no snapshot of him at {OPEN_PCT[0]:.0f}-{OPEN_PCT[1]:.0f}% with no add up"
    slashes = sum(1 for rec in trace.of("cast") if rec.get("sp") in MUTATED_SLASH and rec.get("tgt") == boss
                  and any(start <= rec["t"] < stop for start, stop in held))
    share = 100 * on // dealers
    seconds = sum(stop - start for start, stop in held) / 1000
    return ("pass" if share >= OPEN_HIT_PCT else "FAIL"), \
        (f"damage dealer bots hitting him in {share}% of {seconds:.1f} s at {OPEN_PCT[0]:.0f}-{OPEN_PCT[1]:.0f}% "
         f"with no add up; {slashes} slash(es) on him")


def guide_rejuv(trace: Trace) -> tuple[str, str]:
    druids = {member["g"] for member in trace.header.get("roster", [])
              if member.get("c") == CLASS_DRUID and member.get("r") == "heal" and member["g"] not in trace.humans}
    if not druids:
        return "n/a", "no restoration druid bot"
    casts = [(rec["t"], rec.get("tgt")) for rec in trace.of("cast") if rec.get("sp") in REJUVENATION
             and rec.get("s") in druids and trace.entries.get(rec.get("tgt")) in ABOMINATIONS]
    stop = p1_p2_end(trace)
    low = covered = 0
    for rec in trace.of("snap"):
        if not 0 <= rec["t"] < stop:
            continue
        for row in rec.get("u", []):
            if trace.entries.get(row[0]) not in ABOMINATIONS or len(row) <= 13 or row[12] != ENERGY \
                    or row[HEALTH] <= 0 or row[13] >= REJUV_ENERGY:
                continue
            low += 1
            covered += any(target == row[0] and 0 <= rec["t"] - when < REJUV_MS for when, target in casts)
    if not low:
        return "n/a", f"never ridden under {REJUV_ENERGY} energy"
    share = 100 * covered // low
    return ("pass" if share >= REJUV_PCT else "FAIL"), \
        f"Rejuvenation on it in {share}% of its ridden snapshots under {REJUV_ENERGY} energy, {len(casts)} cast(s)"


def guide_circle(trace: Trace) -> tuple[str, str]:
    warlocks = bot_class(trace, CLASS_WARLOCK)
    if not warlocks:
        return "n/a", "no warlock bot"
    first: dict[int, tuple[int, str]] = {}
    for rec in notes(trace, "pp.circle"):
        first.setdefault(rec["g"], (rec["t"], str(rec.get("txt", ""))))
    if not first:
        return "n/a", "pp.circle not written"
    placed = sum(1 for guid in warlocks if first.get(guid, (0, ""))[1] == "1"
                 and first[guid][0] <= CIRCLE_PULL_MS)
    third = phase_three(trace)
    again = sum(1 for guid, when in cast_rows(trace, CIRCLE_SUMMON)
                if guid in warlocks and third is not None and when >= third)
    return ("pass" if placed == len(warlocks) else "FAIL"), \
        f"{placed} of {len(warlocks)} warlock bot(s) with a circle at the pull, {again} summoned in phase 3"


def step_rows(trace: Trace) -> dict:
    """Accepted walks turned back within 6 yd of a slime's edge, the dodge one of the two: `flips` counts them by role
    and the two walks, `runs` lists each streak of 3+ as `(bot, start, stop, turns)`. A kiter's chase and the ride are
    left out."""
    rows = rows_before(trace)
    at = live_puddles(trace)
    kites = windows_by_victim(aura_windows(trace, GASEOUS_BLOAT))
    deaths: dict[int, int] = {}
    for rec in trace.of("death"):
        deaths.setdefault(rec["g"], rec["t"])
    walks: dict[int, list[dict]] = collections.defaultdict(list)
    bots = set(roster_guids(trace)) - set(trace.humans)
    for rec in trace.of("move"):
        if rec.get("ok") and rec["t"] >= 0 and rec["g"] in bots and rec.get("by") != ABOM_WALK \
                and rec["t"] <= deaths.get(rec["g"], rec["t"]):
            walks[rec["g"]].append(rec)
    flips: collections.Counter = collections.Counter()
    runs = []
    for guid, own in walks.items():
        last, streak = None, []
        for rec in own:
            when = rec["t"]
            here = rows(when).get(guid)
            if inside_any(kites.get(guid, []), when):
                last = None
                continue
            if here is None:
                continue
            dx, dy = rec["x"] - here[1], rec["y"] - here[2]
            length = math.hypot(dx, dy)
            if length < STEP_MIN_YD:
                continue
            dx, dy = dx / length, dy / length
            if last and when - last[0] <= STEP_BACK_MS and DODGE_WALK in (last[3], rec.get("by")) \
                    and dx * last[1] + dy * last[2] < STEP_BACK_COS \
                    and any(math.dist(here[1:3], spot) - radius <= STEP_EDGE_YD for _, spot, radius in at(when)):
                flips[(trace.role(guid), *sorted((last[3], rec.get("by") or "?")))] += 1
                if streak and when - streak[-1] > STEP_STREAK_MS:
                    runs.append((guid, streak[0], streak[-1], len(streak)))
                    streak = []
                streak.append(when)
            last = (when, dx, dy, rec.get("by") or "?")
        if streak:
            runs.append((guid, streak[0], streak[-1], len(streak)))
    return {"flips": flips, "runs": [run for run in runs if run[3] >= STEP_RUN]}


def show_steps(trace: Trace) -> None:
    if refuse(trace, "STEPS"):
        return
    row = step_rows(trace)
    print(f"  accepted walks turned back within {STEP_BACK_MS // 1000} s and {STEP_EDGE_YD:.0f} yd of a slime, kiters "
          f"aside: {sum(row['flips'].values())}")
    for (role, one, other), count in row["flips"].most_common(STEP_SHOWN):
        print(f"    {count:>4}  {role:<7} {short_walk(one)} / {short_walk(other)}")
    runs = sorted(row["runs"], key=lambda run: run[1] - run[2])
    print(f"\n  streaks of {STEP_RUN}+: {len(runs)}, {sum(stop - start for _, start, stop, _ in runs) / 1000:.0f} "
          f"bot-seconds")
    for guid, start, stop, count in runs[:STEP_SHOWN]:
        print(f"    {clock(start):>9}  {trace.name(guid):<14} {count} in {(stop - start) / 1000:.1f} s")
    wades = [rec for rec in notes(trace, "pp.wade") if str(rec.get("txt", "")) == "1"]
    left = [rec for rec in notes(trace, "pp.place") if str(rec.get("txt", "")).startswith("closing")]
    print(f"\n  slimes waded in one go with no dry way round: {len(wades)} by {len({rec['g'] for rec in wades})} bot(s); "
          f"places left as the slimes closed round them: {len(left)}")


def guide_steps(trace: Trace) -> tuple[str, str]:
    if not births(trace, PUDDLE):
        return "n/a", "no slime landed"
    row = step_rows(trace)
    secs = sum(stop - start for _, start, stop, _ in row["runs"]) / 1000
    return ("pass" if secs <= STEP_RUN_SECS else "FAIL"), \
        f"{sum(row['flips'].values())} walk(s) turned back beside a slime, {secs:.0f} bot-seconds in streaks of {STEP_RUN}+"


def guide_kites(trace: Trace) -> tuple[str, str]:
    chases = chase_rows(trace)
    if not chases:
        return "n/a", "no Gaseous Bloat landed"
    caught = [chase for chase in chases if chase["end"] == "caught" and chase["stacks"] > KITE_SAFE_STACKS]
    shown = "; ".join(f"{clock(chase['start'])} at {chase['stacks']}, {chase['killed']} died" for chase in caught)
    never = sum(chase["spit"] is None for chase in caught)
    return ("pass" if not caught else "FAIL"), \
        (f"{len(caught)} of {len(chases)} chase(s) caught above {KITE_SAFE_STACKS} stacks"
         + (f", {never} never slowed: {shown}" if shown else ""))


def guide_kite_turns(trace: Trace) -> tuple[str, str]:
    chases = chase_rows(trace)
    if not chases:
        return "n/a", "no Gaseous Bloat landed"
    straight = sum(not chase["turns"] for chase in chases)
    share = 100 * straight // len(chases)
    return ("pass" if share >= KITE_STRAIGHT_PCT else "FAIL"), \
        (f"{straight} of {len(chases)} chase(s) with no leg turned back, "
         f"{sum(chase['turns'] for chase in chases)} turned in all, {sum(bool(chase['boxed']) for chase in chases)} "
         f"slowed kiter(s) boxed in")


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


def share_taunts(trace: Trace) -> list[tuple[int, int]]:
    taunts = [rec for rec in trace.of("cast") if rec.get("sp") in TAUNTS]
    found = []
    for guid, spans in holder_spans(trace, "pp.swap", icc.pull_end(trace)).items():
        for value, start, stop in spans:
            cast = next((rec["t"] for rec in taunts if rec.get("s") == guid
                         and start <= rec["t"] <= stop + SHARE_TAUNT_SLACK_MS), None) if value == "share" else None
            if cast is not None:
                found.append((guid, cast))
    return found


def cast_rows(trace: Trace, spells: tuple[int, ...]) -> list[tuple[int, int]]:
    return [(rec.get("s"), rec["t"]) for rec in trace.of("cast") if rec.get("sp") in spells]


def free_casters(trace: Trace, casters: set[int], casts: list[tuple[int, int]], when: int, cooldown: int) -> list[int]:
    deaths = [(rec["g"], rec["t"]) for rec in trace.of("death")]
    return [guid for guid in casters
            if not any(dead == guid and at <= when for dead, at in deaths)
            and not any(caster == guid and when - cooldown <= at <= when for caster, at in casts)]


def guide_hand(trace: Trace) -> tuple[str, str]:
    taunts = share_taunts(trace)
    if not taunts:
        return "n/a", "no share taunt"
    hands = aura_windows(trace, HAND_OF_PROTECTION)
    blocks = aura_windows(trace, HAND_BLOCKS)
    handed = cast_rows(trace, HAND_OF_PROTECTION)
    paladins = bot_class(trace, CLASS_PALADIN)
    covered = bare = 0
    for guid, cast in taunts:
        if covering(hands, guid, cast):
            covered += 1
            continue
        free = free_casters(trace, paladins, handed, cast, HAND_COOLDOWN_MS)
        bare += bool(free) and not covering(blocks, guid, cast)
    return ("pass" if not bare else "FAIL"), \
        (f"{covered} of {len(taunts)} share taunt(s) under Hand of Protection, {bare} bare while a paladin bot "
         f"had cast none in 5 min")


def guide_pain(trace: Trace) -> tuple[str, str]:
    taunts = share_taunts(trace)
    if not taunts:
        return "n/a", "no share taunt"
    casts = cast_rows(trace, PAIN_SUPPRESSION)
    priests = bot_class(trace, CLASS_PRIEST) & {caster for caster, _ in casts + cast_rows(trace, PENANCE)}
    if not priests:
        return "n/a", "no priest bot cast Pain Suppression or Penance"
    pains = aura_windows(trace, PAIN_SUPPRESSION)
    hands = aura_windows(trace, HAND_OF_PROTECTION)
    covered = bare = 0
    for guid, cast in taunts:
        if covering(pains, guid, cast) or covering(hands, guid, cast):
            covered += 1
            continue
        bare += bool(free_casters(trace, priests, casts, cast, PAIN_COOLDOWN_MS))
    return ("pass" if not bare else "FAIL"), \
        (f"{covered} of {len(taunts)} share taunt(s) under Pain Suppression or a hand, {bare} bare while a priest "
         f"bot had cast no Pain Suppression in {PAIN_COOLDOWN_MS // 60000} min")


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


def blink_landing(victim: tuple[float, float], ooze: tuple[float, float]) -> bool:
    away = math.dist(victim, ooze)
    bearing = math.atan2(victim[1] - ooze[1], victim[0] - ooze[0])
    for offset in BLINK_OFFSETS_DEG:
        angle = bearing + math.radians(offset)
        land = (victim[0] + BLINK_RANGE_YD * math.cos(angle), victim[1] + BLINK_RANGE_YD * math.sin(angle))
        if math.dist(land, ROOM_CENTRE) <= ROOM_YD and math.dist(land, ooze) >= away + BLINK_GAIN_YD:
            return True
    return False


def guide_blink(trace: Trace) -> tuple[str, str]:
    mages = bot_class(trace, CLASS_MAGE)
    rooted = [row for row in aura_windows(trace, ADHESIVE)
              if row["victim"] in mages | bot_class(trace, CLASS_WARLOCK)]
    if not rooted:
        return "n/a", "no mage or warlock bot rooted by an ooze"
    casts = [(rec.get("s"), rec["t"], rec.get("sp")) for rec in trace.of("cast")
             if rec.get("sp") in BLINK + CIRCLE_TELEPORT]
    at = positions_before(trace)
    far = moved = farther = stayed = walled = 0
    for row in rooted:
        victim, ooze, start, stop = row["victim"], row["source"], row["start"], row["stop"]
        seen = at(start)
        if victim not in seen or ooze not in seen or stop - start < ROOT_REACT_MS \
                or math.dist(seen[victim], seen[ooze]) < BLINK_OOZE_MIN_YD:
            continue
        far += 1
        jump = next((when for guid, when, _ in casts if guid == victim and start <= when <= stop), None)
        if jump is not None:
            before, after = at(jump - 1), at(jump + BLINK_SETTLE_MS)
            moved += 1
            farther += victim in after and ooze in after and \
                math.dist(after[victim], after[ooze]) > math.dist(before[victim], before[ooze])
        elif victim in mages and not blink_landing(seen[victim], seen[ooze]):
            walled += 1
        elif victim in mages:
            stayed += not any(guid == victim and spell in BLINK and start - BLINK_COOLDOWN_MS <= when <= stop
                              for guid, when, spell in casts)
    if not far:
        return "n/a", f"no mage or warlock bot rooted with its ooze {BLINK_OOZE_MIN_YD:.0f}+ yd off"
    return ("pass" if not stayed and farther == moved else "FAIL"), \
        (f"{moved} of {far} rooted mage or warlock bot(s) with the ooze {BLINK_OOZE_MIN_YD:.0f}+ yd off blinked or "
         f"teleported, {farther} landing farther from it; {stayed} mage(s) with Blink free stayed, {walled} with "
         f"no landing in the room")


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


GATE = Pool("422.1 no third add", gate_counts, gate_text)
RAID_HOME = Pool("422.2 raid by its home point", home_counts, home_text)
SHARED = Pool("422.3 ooze hits well shared", share_counts, share_text)
PLACES = Pool("422.4 casters keep places", place_counts, place_text)
MELEE_WALKS = Pool("422.5 melee walk less", melee_counts, melee_text)
PARKED = Pool("422.6 he stays until forced", parked_counts, parked_text)
SAVED_SLIME = Pool("422.7 saved slime kept small", slime_counts, slime_text)
STRIDE = Pool("r42 casts on a stand walk", stride_counts, stride_text)
STEPS_AWAY = Pool("r42 melee steps away from him", away_counts, away_text)
PASSES = Pool("r43 plague passes", pass_counts, pass_text)
BLASTS = Pool("r43 kiters off the blasts", blast_counts, blast_text)


POOLS: tuple[Pool, ...] = (
    GATE,
    RAID_HOME,
    SHARED,
    PLACES,
    MELEE_WALKS,
    PARKED,
    SAVED_SLIME,
    STRIDE,
    STEPS_AWAY,
    PASSES,
    BLASTS,
)


GUIDE = (
    (GATE.name, "no ooze, cloud or experiment cast in the 8.5 s before 35% and, on heroic, 80%", guide_gate),
    ("341 hit him to 83%",
     f"on heroic, damage dealer bots hitting him in {OPEN_HIT_PCT}%+ of his time at {OPEN_PCT[0]:.0f}-"
     f"{OPEN_PCT[1]:.0f}% with no add up", guide_open),
    ("abomination rides",
     f"first ride by {FIRST_RIDE_MS // 1000} s, then {RIDE_SHARE_PCT}%+ to phase 3 or a pickup exit", guide_ride),
    ("344 Rejuvenation on the abom",
     f"a restoration druid bot's Rejuvenation on it in {REJUV_PCT}%+ of its ridden snapshots under {REJUV_ENERGY} "
     f"energy", guide_rejuv),
    ("378 gas clouds kited", f"no cloud catches its kiter above {KITE_SAFE_STACKS} stacks", guide_kites),
    ("378 kiters keep their way", f"{KITE_STRAIGHT_PCT}%+ of chases with no kite leg turned back against the one "
     f"before", guide_kite_turns),
    ("kiters healed", "no kiter of a slowed cloud dies", guide_kiter_heal),
    ("abomination out of puddles",
     f"under {STRAY_PUDDLE_PCT}% of its puddle damage from one it isn't eating and could stand clear of",
     guide_abom_puddles),
    ("252 pairs eaten as they land",
     f"every puddle of a pair ridden from within {EAT_RIDE_LEAD_MS // 1000} s of its landing gone before the "
     f"next lands, a saved one aside", guide_pairs_eaten),
    ("375 one wall slime kept", "a slime of the first pair saved and alive to 35%, on normal to the 37% gate",
     guide_wall_slime),
    ("375 energy at cloud picks",
     f"the ridden abomination at {SPIT_ENERGY}+ energy at each Gaseous Bloat until he takes it back",
     guide_pick_energy),
    ("376 held by the ooze's spawn",
     f"{OOZE_SPAWN_PCT}%+ of phases 1-2 after the first pair, his transition aside, within {OOZE_SPAWN_YD:.0f} yd "
     f"of the green ooze's spawn", guide_ooze_spawn),
    ("342 melee out of the slime",
     f"the melee bots within {MELEE_SIDE_YD:.0f} yd of him inside a slime in {MELEE_SIDE_PCT}% or less of phases "
     f"1-2", guide_melee_side),
    ("379 round a slime in one go",
     f"{STEP_RUN_SECS} bot-seconds or less in streaks of {STEP_RUN}+ walks turned back within {STEP_EDGE_YD:.0f} yd "
     f"of a slime, kiters aside", guide_steps),
    ("361 casters and healers still",
     f"the living ranged and healer bots moving {STILL_MOVING_PCT}% or less of phases 1-2, {STILL_YD_MIN} yd a "
     f"minute or less", guide_still),
    ("362 ranged in reach of oozes",
     f"ranged bots off a stack, kite or ride within {OOZE_REACH_YD:.0f} yd ({HUNTER_OOZE_REACH_YD:.0f} hunters) of "
     f"the nearest live ooze in {OOZE_REACH_PCT}%+ of phases 1-2 snapshots with one up", guide_ooze_reach),
    ("374 raid stacked on the wall",
     f"every living bot but his target and the driver within {WALL_STACK_YD:.0f} yd of W at the pull and in "
     f"{WALL_STACK_PCT}%+ of snapshots until the first slime lands, no Disengage or Blink", guide_wall_stack),
    ("374 first slimes on the wall",
     f"both within {WALL_SLIME_YD:.0f} yd of W, one drawn by a tank or the driver aside", guide_first_slimes),
    ("364 first damage",
     f"damage dealer bots' first damage a median {OPENING_DAMAGE_S} s or less into the pull", guide_opening),
    ("tank first at the pull",
     f"his first target in the pull a tank, or one within {TANK_TAKES_MS // 1000} s before he hits anyone, never a pet",
     guide_first_target),
    ("242 slash while eating",
     f"{EAT_SLASH_PCT}%+ of eats with its target in reach ({ADD_SLASH_REACH_YD} yd for an add, "
     f"{SLASH_REACH_YD:.0f} for him) slash within {EAT_SLASH_MS / 1000:.0f} s", guide_eat_slash),
    ("303 no heroic ooze spit",
     f"on heroic, no Regurgitated Ooze on a green ooze in phase 1, his transitions or from {SPIT_HOLD_LATE_PCT}% to "
     f"35%", guide_spit_hold),
    ("377 places kept at 35%",
     f"at the heroic 35% transition's first ooze pick, the ranged and healers a median {PLACES_TABLE_YD:.0f}+ yd "
     f"from his table", guide_places_kept),
    ("414 kiter off the ooze group",
     f"no kiter over {KITE_NEAR_SECS:.0f} s within {KITE_CLEAR_YD:.0f} yd of another's ooze target from "
     f"{KITE_LEAVE_MS // 1000} s in, none walking at its cloud from under {KITE_TOWARD_YD:.0f} yd or hit by an "
     f"eruption", guide_kite_clear),
    ("237 melee off a picking cloud",
     f"no melee hit {(CLOUD_HIT_MS + CLOUD_LEAVE_MS) / 1000:.1f}-{BLOAT_CAST_MS / 1000:.0f} s into a heroic pick; "
     f"every melee bot within {FRESH_REACH_YD:.0f} yd of a transition's new cloud hits it in its first "
     f"{CLOUD_HIT_MS / 1000:.1f} s", guide_cloud_hits),
    ("healers off the ooze stack", f"each eruption misses {SLOT_HEALERS} living healer bots", guide_slot_healers),
    ("stack out of blasts and goo", "no Choking Gas Explosion or Malleable Goo on a bot stacked on an ooze's victim",
     guide_stack_clear),
    ("239 phase 3 by his table",
     f"on heroic his first swing {RESUME_AFTER_MS // 1000}+ s after 35% within {P3_TABLE_YD:.0f} yd of his table, then "
     f"{NEAR_TABLE_PCT}%+ within "
     f"{NEAR_TABLE_YD:.0f} yd until a puddle comes within {TABLE_FOUL_YD:.0f} yd of it", guide_p3_table),
    ("239 Pain Suppression share", "no share taunt bare while a discipline priest bot had Pain Suppression free",
     guide_pain),
    ("380 phase 3 without a stack", "on heroic, no Unbound Plague death from 35%", guide_last_phase),
    ("242 Bloodlust after Tear Gas", "on normal, the first Bloodlust once Tear Gas's phase 3 stun ends", guide_lust),
    ("Divine Sacrifice on eruptions",
     f"no eruption bare while a Divine Guardian paladin bot within {GUARDIAN_REACH_YD:.0f} yd had it ready",
     guide_eruption_cover),
    ("phase 3 covers in turn", f"a cover cast once his plague reaches {P3_COVER_STACKS} stacks", guide_p3_covers),
    ("off-tank in taunt range",
     f"another living tank bot within {TAUNT_YD:.0f} yd of him {TAUNT_LEAD_MS / 1000:.1f} s before each phase 3 "
     f"Mutated Plague after the first", guide_taunt_reach),
    ("plague holders healed", "no Mutated Plague holding ends in a death", guide_holder_heal),
    ("pets share the eruption", f"pets sent on {PET_SHARE_PCT}%+ of erupting oozes", guide_pets),
    ("343 boosts on a near cloud",
     f"every Nitro Boosts, Sprint or Dash on a kiter with its cloud "
     f"{CLOUD_REACH_YD + BOOST_YD + BOOST_SLACK_YD:.0f} yd or less off", guide_boosts),
    ("Hand of Protection on shares", "no share taunt bare while a paladin bot's hand was free", guide_hand),
    ("Feign Death off an ooze", "no eruption on a hunter with Feign Death free", guide_feign),
    ("240 Blink away from the ooze",
     f"no rooted mage bot with its ooze {BLINK_OOZE_MIN_YD:.0f}+ yd off keeps Blink free, every jump lands farther",
     guide_blink),
    ("345 circle before the pull",
     f"every warlock bot's first pp.circle within {CIRCLE_PULL_MS // 1000} s of the pull is 1", guide_circle),
    ("plague to the ranged", f"{RECEIVER_SHARE_PCT}%+ of receivers healers or ranged", guide_receivers),
    ("soulstoned plague", "no soulstoned Unbound Plague carrier passes it on", guide_soulstone),
    (RAID_HOME.name, f"in the heroic transitions, from {HOME_WALK_MS // 1000} s in, the living ranged and healer bots "
     f"{HOME_PCT}%+ of their time within {HOME_YD:.0f} yd of (4364.6, 3225.6)",
     functools.partial(guide_pool, RAID_HOME, home_good, "no heroic transition")),
    (SHARED.name, f"{FEW_PCT}% or less of Ooze Eruptions on {FEW_SHARERS[1]} players or fewer ({FEW_SHARERS[0]} in a "
     f"10-player raid), {LATE_PCT}% or less of the called sharers not hit",
     functools.partial(guide_pool, SHARED, share_good, "no Ooze Eruption hit a player")),
    (PLACES.name, f"{PLACE_PICKS_MIN} or fewer new places a minute per living ranged or healer bot in phases 1-3",
     functools.partial(guide_pool, PLACES, place_good, "no living ranged or healer bot seen")),
    (MELEE_WALKS.name, f"the living melee bots {MELEE_YD_MIN} yd a minute or less in phases 2-3 and, on heroic, "
     f"{MELEE_MET_PCT}%+ of them within {MELEE_MEET_YD:.0f} yd of the ooze as a transition's first appears",
     functools.partial(guide_pool, MELEE_WALKS, melee_good, "no living melee bot seen from phase 2 on")),
    (PARKED.name, f"he walks {HIS_YD_MIN} yd a minute or less in phase 2 and in phase 3",
     functools.partial(guide_pool, PARKED, parked_good, "he never came back from 80%")),
    (SAVED_SLIME.name, f"in phase 2, {BITE_PCT}%+ of Eat Ooze casts within {EAT_BITE_YD:.0f} yd of a slime's middle "
     f"and the saved slime a median {SAVED_SLIME_YD} yd or less",
     functools.partial(guide_pool, SAVED_SLIME, slime_good, "no phase 2")),
)


def guide_rows(trace: Trace) -> list[tuple[str, str, str, str]]:
    return [(name, rule, *measure(trace)) for name, rule, measure in GUIDE]


def show_guide(trace: Trace) -> None:
    if refuse(trace, "GUIDE"):
        return
    print("  each guide tactic: pass or FAIL against its rule [in brackets], then what the pull measured\n")
    for name, rule, verdict, measured in guide_rows(trace):
        print(f"    {name:<29} {verdict:<4}  [{rule}] {measured}")


def window_row(path: pathlib.Path) -> tuple[str, list[tuple[str, str]], list[collections.Counter]]:
    trace = Trace(path)
    return icc.DIFFICULTIES.get(trace.header.get("diff"), "?"), \
        [(name, outcome) for name, _, outcome, _ in guide_rows(trace)], [pool.count(trace) for pool in POOLS]


def show_window(arguments: list[str]) -> int:
    parser = argparse.ArgumentParser(description="the --guide fails and pooled figures of a window report's pulls")
    parser.add_argument("--window", action="store_true", required=True)
    parser.add_argument("--traces", type=pathlib.Path, default=LOG_ROOT)
    parser.add_argument("reports", type=pathlib.Path, nargs="+")
    args = parser.parse_args(arguments)
    comps = {found[2]: found[1] for report in args.reports
             for found in REPORT_PULL.finditer(report.read_text(encoding="utf-8"))}
    names = sorted(name for name in comps if (args.traces / name).is_file())
    with ProcessPoolExecutor(WINDOW_WORKERS) as pool:
        pulls = dict(zip(names, pool.map(window_row, [args.traces / name for name in names])))
    print(f"{len(pulls)} of {len(comps)} pulls read")
    groups: dict[str, list] = collections.defaultdict(list)
    for name, row in pulls.items():
        groups[row[0]].append(row)
        groups[f"{row[0]} {comps[name]}"].append(row)
    for group, rows in sorted(groups.items()):
        size, _, comp = group.partition(" ")
        if comp and len(rows) == len(groups[size]):
            continue
        fails: collections.Counter = collections.Counter()
        graded: collections.Counter = collections.Counter()
        for _, guide, _ in rows:
            for name, outcome in guide:
                fails[name] += outcome == "FAIL"
                graded[name] += outcome != "n/a"
        print(f"\n  {group}: {len(rows)} pull(s)")
        print("    --guide fails  " + ", ".join(f"{name} {count}/{graded[name]}"
                                                for name, count in fails.most_common() if count))
        for index, pooled in enumerate(POOLS):
            counts = sum((row[2][index] for row in rows), collections.Counter())
            print(f"    {pooled.name}  {pooled.text(counts) if counts else 'n/a'}")
    return 0


def ahead_span(trace: Trace) -> tuple[int, int] | None:
    start = phase_three(trace) if mine(trace) else None
    if start is None:
        return None
    ends = trace.of("end")
    return start, ends[-1]["t"] if ends else trace.records[-1].get("t", 0)


def his_swing(trace: Trace, rec: dict) -> bool:
    return not rec.get("sp") and trace.entries.get(rec.get("s")) == PUTRICIDE


def his_burst(trace: Trace, death: dict) -> bool:
    return his_swing(trace, death["hits"][-1])


def ahead_own(trace: Trace, row: dict) -> dict:
    """The health his phase 3 swings `left` a tank and the tanks they `killed`, while the raid was up."""
    members = roster_guids(trace)
    tanks = {guid for guid in members if trace.role(guid) == "tank"}
    deaths = [death["t"] for death in combat_deaths(trace)]
    fallen = int((1 - BURST_RAID_ALIVE) * len(members))
    stop = deaths[fallen] if len(deaths) > fallen else row["start"] + row["ms"]
    left = [health for rec in trace.of("dmg")
            if rec.get("d") in tanks and row["start"] <= rec["t"] <= stop and his_swing(trace, rec)
            and (health := health_left(trace, rec)) is not None]
    return {"swing left": left, "swing killed": sum(health == 0 for health in left)}


def ahead_own_lines(rows: list[dict]) -> list[str]:
    left = [health for row in rows for health in row["swing left"]]
    return [f"tanks his swings killed, the raid up: {sum(row['swing killed'] for row in rows)} in "
            f"{sum(bool(row['swing killed']) for row in rows)} of {len(rows)} pulls; {AHEAD_WAS['killed']}",
            f"health a swing left a tank: {left_text(left)}; {AHEAD_WAS['left']}"]


AHEAD_WAS = {"bursts": "was 9 deaths in 7 of 35 at 25N, 3 in 3 of 21 at 25H; aim 3 of 30 pulls at 25N at most",
             "kills": "was 30 of 35 at 25N, 9 of 21 at 25H; back out under 23 of 30, under 6 of 30",
             "killed": "was 17 in 8 of 35 at 25N, 6 in 4 of 21 at 25H; aim 8 in 30 pulls at 25N at most",
             "left": "was lowest tenth 39% and 64 of 1887 under 25% at 25N, 34% at 25H",
             "under": "was 35% at both sizes; aim 50% at least at 25N",
             "mana": "was 77% and 77% at 25N, 51% and 58% at 25H; back out under 65%, under 45% at +90 s",
             "lost": "was 1.23 a pull at 25N, 8.33 at 25H; back out over 2, over 13",
             "strays": "aim none", "broken": "aim none under 25%",
             "big": "was 38% at 25N; aim 50% at least"}
AHEAD = Judge(slug="pp", title="PHASE 3 HEALS AHEAD", pulls=r"631_\d+_professor-putricide_\d+\.ndjson",
              blows="his swings of 8k or more on a tank", span=ahead_span, blow=his_swing, burst=his_burst,
              marks=(45, 90), was=AHEAD_WAS, own=ahead_own, lines=ahead_own_lines)


def ahead_row(trace: Trace) -> dict | None:
    return judged_row(trace, AHEAD)


def show_ahead(trace: Trace) -> None:
    if mine(trace):
        show_judged(trace, AHEAD)
    else:
        refuse(trace, "HEALS AHEAD")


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


WALK_JOBS = {"icc putricide stack": "shares the eruption"}


def walk_job_of(trace: Trace) -> Callable:
    """A walk to the home place in a heroic transition is a job, so that the next eruption is shared."""
    places: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in notes(trace, "pp.place"):
        places[rec["g"]].append((rec["t"], str(rec.get("txt", "")).split(" ")[0]))
    spans = [(start, stop) for name, start, stop in pull_parts(trace) if name in TRANSITIONS]

    def job(walk) -> str | None:
        if walk.rule != STAND_WALK or not any(start <= walk.start < stop for start, stop in spans):
            return None
        own = places.get(walk.guid, [])
        last = bisect.bisect_right(own, walk.start + HOME_NOTE_MS, key=lambda place: place[0]) - 1
        return "goes home to share the next eruption" if last >= 0 and own[last][1] == "home" else None

    return job

SECTIONS = (
    ("phases", "pp.phase, 1 to 3", show_phases),
    ("bursts", "each Ooze Eruption and Expunged Gas: players hit, deaths, per-hit damage", show_bursts),
    ("adds", "Volatile Ooze victims and stacks, Gas Cloud bloats and kites", show_adds),
    ("abom", "the abomination's driver, its first drink walk and a cast it held from the pull, duty, Slime Puddle "
             "damage on it, rides with the tank death an exit followed, and each Regurgitated Ooze cast, cancelled "
             "or not", show_abom),
    ("puddles", "each puddle pair's estimated stacks as the next pair shows, the eats on it and the "
                "abomination's energy as it landed, the live puddles every 30 s, the abomination's time near full "
                "energy", show_puddles),
    ("chases", "each Gaseous Bloat: the gap to its cloud, the slow, the abomination's energy, the end, heals "
               "first, Ice Block, the kite legs turned back, a slowed kite boxed in", show_chases),
    ("transition", "his phase 2 transition: the ride from his 85 percent to his resuming, its first 50 s of chases "
                   "and deaths, the saved puddle, its cloud", show_transition),
    ("catches", "each caught kiter second by second: the gap, its spot, its branch, the nearest slime and gas bomb",
     show_catches),
    ("plague", "Mutated Plague stacks and swaps, heroic Unbound Plague", show_plague),
    ("dodges", "each dodge by hazard and how it went", show_dodges),
    ("walks", "encounter walks refused behind another, stackers held up", show_walks),
    ("reach", "ooze stackers by distance to the victim at the adhesive, and who the eruption hit", show_reach),
    ("wear", "up to the first death: damage taken by source, healing, Transformation uptime; "
             "eruption deaths' health", show_wear),
    ("healers", "up to the first death: each healer's time moving by the raid's health, the walks, its healing "
                "still and moving", show_healers),
    ("spots", "the boss spot, his hold point's moves, the share of time each stand took by role", show_spots),
    ("steps", "walks turned back beside a slime by role and walk, and their streaks", show_steps),
    ("drag", "phase 3: the boss spot's moves, and the tank he hits walking with him at its back", show_drag),
    ("gate", "each hold before a transition: its states with his health, adds and the abomination's energy, the "
             "experiments cast, the adds up as he crossed", show_gate),
    ("guide", "one line per video guide tactic, pass or fail against its rule", show_guide),
    ("cheats", "this encounter's cheat uses", show_cheats),
    ("ahead", "phase 3: the heals timed before his swings and the instants on a tank they would kill, the tanks his "
              "swings killed and the health they left; with --window <reports or traces> the same over a set of pulls",
     show_ahead),
)
SUMMARY = ("wear", "bursts")


def main() -> int:
    if "--window" in sys.argv:
        return judged_window(AHEAD, ahead_row, sys.argv[1:]) if "--ahead" in sys.argv else show_window(sys.argv[1:])
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())

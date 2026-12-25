# Polish history: Lady Deathwhisper

Older rounds of [the polish log](../lady-deathwhisper.md), oldest first.

## Round 1 (`e01f91cf8`)

**Read.** `w126-lady-deathwhisper-25n-job3.md`, `w126-lady-deathwhisper-25h-job4.md`;
all 60 traces with scratch scripts (now `--adds`), `postmortem.py --threat 37890`,
`--bot`, `--probes ldw.target` on `631_87`, `631_95`, `631_98`.

**Deaths.** 25N: 30 kills, 0-5 deaths, top Consecration 5 (Dominate Mind) and
fanatic melee 5 (4 pulls, median 0:18). 25H: 30 wipes; fanatic melee
15.9 a pull, Shadow Cleave 5.3, Necrotic Strike 1.5. First deaths 0:13-0:18
(wave 1, entrance or door fanatic on a ranged) or 0:58-1:03 (wave 2).

**Picked.** Fanatic melee. Two causes, split by `--adds` over all 30 25H pulls
before the first tank death: 112 non-tank deaths to adds never held, 94 to adds
a tank held and lost.

- Lost: of 488 tank-to-non-tank switches, the tank was on another target in
  364 (`TankPick` takes the nearest loose add first, `DeathwhisperTargets.cpp`
  `TankPick`, so a taunt is a 3 s loan, then real threat decides), and the new
  victim had the add targeted in 225. `DpsPick` ranks by kill order and health
  only; the generic `ThreatMultiplier` never runs (`AiFactory.cpp` 516 and 585
  only remove `threat`). Example `631_95` wave 2: Ichnaa taunts fan58 at 54.1,
  switches to adh56 at 55.0; `631_87` fan68124 goes Ichlaa to Ichlay (melee) at
  105.1 and back.
- Never held: `631_98` wave 1, tanks at x -585..-592 when the wave lands; the
  entrance fanatic walks in behind the raid, on its y-side tank's list but that
  tank is at the y 2262 door, and kills Ichzal 0:15.6 and Ichzav 0:17.7. `631_95`
  wave 2: tanks on her at x -636..-638; the entrance fanatic kills healer Ichnae
  at 0:58.7. A fix needs tank positions or a new assignment: Q1, Q2.

**Fix (bug: tanks are meant to hold their adds).** A damage dealer skips a Cult or
Deformed Fanatic a tank holds once its threat on it reaches 90% of that tank's,
and takes it back under 80% (`LdwCappedOnAdd`, `DeathwhisperBrake.cpp`; skip in
`DpsPick`), so its pick falls through the tiers, to her at worst, which also
drains the barrier. Area damage holds while such a fanatic within 12 yd of the
bot or its target is at 90% (`IccLadyDeathwhisperBrakeMultiplier`). Adherents
are left out: their melee is 36.7 and they lead the physical kill order. Probe
`ldw.addcap`; reader `--adds` (in `--summary`) and `--brake`. Shared code: none.
Review: from 90% damage aimed at a capped fanatic holds too, so a player's
skull can't bypass the cap; `--brake` ends a hold at the bot's death.

**Next window should show.** 25H `--adds`: fanatic losses well under 238/30 a
pull and few "to the unit hitting it"; non-tank deaths to lost adds under 94;
`--brake` shows `ldw.addcap` holds; barrier drain per wave up. 25N stays 10/10/10
clean. Watch add kill time: a pile-up sooner than 3:26 would count against it.

**Previous fix verdict.** None (round 1).

## Round 2 (`fbd076c73`)

**Read.** `w128-lady-deathwhisper-25n-job3.md`, `w128-lady-deathwhisper-25h-job4.md`;
all 30 25H traces with `--phases --adds` and scratch scripts (now `--shades`);
snapshot, `ldw.dodge`, move and cast rows around blasts in `631_100`, `631_96`,
`631_110`.

**Deaths.** 25N: 30 kills, 0-6 deaths; fanatic melee 10 (5 pulls), Consecration
6, Vengeful Blast 5; iccn10 (A) 6 deaths, 4 to a never-held fanatic at
1:15-1:21. 25H: 30 wipes, 28-33 deaths; a pull: fanatic melee 10.1 (15.9 on
`e01f91cf8`), Vengeful Blast 4.4, Shadow Cleave 3.4. Phase 2 came at 6-41 s in
16 pulls (3 on `e01f91cf8`). Before the first tank death: fanatic melee 104,
Vengeful Blast 100, Frostbolt Volley 40, Shadow Cleave 40, her melee 25.

**Picked.** Vengeful Blast. Fanatic melee ties it before the first tank death,
but splits into never held (Q1, Q2) and lost (R1's cap in place), so the blast is
the worst failure a fix reaches now.

In 58 of 96 blasts the victim was in a cast-time spell it began after its shade
appeared, 0.8-2.2 s before the blast, the shade 10-17 yd away: Chain Heal 14,
Steady Shot, Lightning Bolt, Arcane Blast, Incinerate, Holy Light, Cyclone, Hex,
Fear. A bot mid-cast runs no triggers (`PlayerbotAI::UpdateAIInternal` yields
while its spell prepares), so the dodge, which would cut the cast
(`IccDeathwhisperDodgeAction::Dodge`), never runs. `631_100` 1:41.95: Ichhas,
13.3 yd from its shade after a dodge leg, starts Chaos Bolt; the shade crosses
12 yd at 1:42.17 and closes at 5.1 yd/s; the next dodge comes at 1:43.15, the
blast at 1:43.24 hits 11 and kills 7.

The other 37: the victim was free and dodging. Each leg ends 16 yd from where
the shade stood and it closes to 12 again; `631_96` 1:49.66, Ichdad backed into
the south wall at y 2150 and the fallback spot walked it past the shade.
`631_96` 1:34.03: a blast-clear leg for another shade's victim kept walking
after Ichdaq's own shade stepped into its path.

**Fix (bug: the victim is meant to outrun its shade).**
`IccLadyDeathwhisperShadeCastMultiplier` (`Family::Spell`, live): a bot a live
shade has as victim gets 0 on a cast-time spell, channels and autorepeat aside
(they don't pin), whose `CalcCastTime` is at least the time the shade needs to
reach the 12 yd dodge trigger at its live run speed (`LdwShadeLeadMs`,
`DeathwhisperHazards.cpp`). The Dominate Mind duty skips and releases a chased
caster (`LdwUpdateCcDuties`). One code path at 10/25 and N/H; a player's casts
are untouched. Reader `--shades` (in `--summary`), tested. Shared code: none.

**Next window should show.** 25H `--shades`: "victim mid-cast" near 0 (58 of 96
now), hold vetoes in every phase 2 pull, blasts well under 6 a phase 2 pull and
Vengeful Blast deaths well under 131; free blasts about 37. 25N stays at least 8
clean per composition, median kill near 1:56, Vengeful Blast deaths at most 5.

**Plan decisions 13 and 14 (Q1, Q2 yes, added after the pick).** Both in the
same change set, every difficulty, with or without a player:

- Door stand (`LdwDoorStand`, `DeathwhisperTanks.cpp`; node `icc lady
  deathwhisper door`, rule `lady deathwhisper door hold`): in phase 1 a bot tank
  whose `TankPick` falls through to her (no loose or held add of its side) walks
  to its side's stand 24 yd in front of the middle door: low (-598.0, 2179.0)
  for the main tank, high (-598.0, 2243.26) for the other, navprobed, since a
  spawn point sees only its own door. While it waits, only the stand, the
  dodges and a battle res move it, and its walk (`LdwDoorWalk`) waits while the
  straight path enters a hazard's dodge trigger, or it undoes the dodge (review
  fix). Needs two bot tanks; phase 2 keeps the old picks.
- Entrance add (`TrackEntranceAdds`): an add whose summon home is the entrance
  spawn (-524.25, 2211.92) belongs to the bot tank nearest it when first seen,
  her tank excluded in phase 2 (`ldw.entrance`); in phase 1 `TankPick` gives it
  to that tank, not the y side. The scan widens from 100 to 120 yd: the spawn is
  111 yd from her, so it was seen about 1.3 s late.
- Misdirection duty (`LdwUpdateMisdirect`, `ldw.md`): for an entrance add no
  tank has held yet, the bot hunter nearest it with Misdirection ready and no
  shade on it targets it (`ldw.target` `entrance`), stops an Auto Shot on
  anything else, casts Misdirection on its tank, then Steady Shots it while the
  proc runs (`IccLadyDeathwhisperRedirectAction::Execute`). 5 s uncast passes
  the duty on. Phase 1 blocks the generic `misdirection on main tank`: on
  `fbd076c73` it fired 4.4 s after the entrance add spawned (`631_100`, Ichhaj
  onto Ichhaa), spending the cooldown on whatever add the hunter shot.
- Reader `--adds`: each wave's tank distances to the nearer door stand, and per
  entrance add its tank, duty, first Misdirection cast and first tank hold;
  tested. Shared code: none (the redirect base class is overridden, not
  changed). Risk: a barrier break while both tanks wait opens phase 2 with them
  about 49 yd from her.

**Next window should show (13, 14).** 25H `--adds`: every wave after the first
spawns with each tank within 3 yd of its stand, unless it still holds adds; the
first tank hold median under 3 s (0-17 s a wave now) and "never held" near 0; each
entrance line shows a duty and a Misdirection by that hunter on its tank within
about 1 s, then held by that tank; non-tank deaths to never-held adds well under
84 (30 pulls, before the first tank death). Her melee at the phase 2 open must
not rise (78 deaths). 25N stays at least 8 clean per composition.

**Previous fix verdict (R1 fanatic cap).** Partial, kept. Up to the first tank
death (78 min of pull against about 103 on `e01f91cf8`): losses to the unit
hitting the add 92 (A 27, B 39, C 26) against 225, a minute 2.2 to 1.2; fanatic
losses 176 against 238, 2.3 to 2.2 a minute; non-tank deaths to lost adds 77 (A
25, B 25, C 27) against 94, 0.9 to 1.0 a minute. `ldw.addcap` holds on 16 bots
in `631_102`. The tank on another target is now most losses. 25N A 9 of 10 on
one build is no regression.

## Round 3 (`0f8518b8e`)

**Read.** `w130-lady-deathwhisper-25n-job3.md`, `w130-lady-deathwhisper-25h-job4.md`;
`--summary` of all 30 25H traces; scratch scripts over all 30 for deaths before
the first tank death by phase, fanatic losses with the tank's `ldw.target` and
taunt cooldown, wave holds, mana snapshots and Vanquisher sightings at each
break; `631_97` fanatic losses row by row.

**Deaths.** 25N: 30 kills, 0-2 deaths, 16 in all: 11 to players under Dominate
Mind (Maul, Blade Flurry, Sweeping Strikes and others), her melee 3. 25H: 30
wipes, 28-33 deaths; a pull: fanatic melee 11.0 (10.1 on `fbd076c73`), Shadow
Cleave 3.8, her melee 2.8, Vengeful Blast 2.5 (4.4), Frostbolt Volley 2.4.
Before the first tank death (114 pull-minutes, 78 on `fbd076c73`): fanatic
melee 130 (72 in phase 1, 58 in phase 2), Vengeful Blast 71, Frostbolt Volley
45, Shadow Cleave 34, her melee 30.

**Picked.** Adds lost by a tank: fanatic melee leads both phases, and R2 closed
the never-held side (9 of 653 phase 1 adds). Over the 297 fanatic losses before
the first tank death, the tank's `ldw.target` was a loose add in 216, a held
add in 75, her in 6; in the phase-1-only pulls its class taunt was cooling
down in 187 of 204; the taker had been capped (`ldw.addcap` 1) in the 6 s
before in 193.

Root cause: `TankPick` (`DeathwhisperTargets.cpp:141` on the base) takes the
nearest loose add before any held one, so a tank whose taunt is cooling down
walks off and stops hitting its fanatic; the damage dealers' 90% cap can't
recall threat already under way (DoTs ticking, splash, spells in flight, heal
threat), so the top rival passes 110% (melee) or 130% (ranged) and takes it.
`631_97` 3:54.2: tank Ichkam Dark Commands a loose add; Ichkag's Arcane Barrage
and a Corruption on Ichkam's fanatic carry it over, and at 3:57.2 it goes to
Ichkag.

**Fix (bug: tanks are meant to hold their adds).** `TankPick`
(`DeathwhisperTargets.cpp:165`) now picks: her while she is on the tank in
phase 2; a loose add of its own within taunt range while its class taunt is
ready (`EncounterHelpers::ClassTauntReady`), fanatics first, then the nearest
(`loose`); a held Cult or Deformed Fanatic whose top threat outside the tanks
reached 95% of the tank's (`LdwPullShare`, `DeathwhisperBrake.cpp:90`;
`LDW_TANK_RISK`), the highest ratio first, the current kept unless another's
is 0.1 higher (`threat`); else the nearest loose add, fanatics first; a held
add, the current first; her. 95% sits above the damage dealers' 90% cap, so
the tank answers a leak past the cap, not a damage dealer held at it. A
Reanimated Fanatic stays out of `threat` (review fix): uncapped and the
casters' first target, it would sit above 95% and pin the tank, which as a
warrior or bear can't hurt it; tanks held 33 of the 37 that rose in the 30
25H pulls, a warrior or bear in 21 holds. One code path,
every difficulty; a player tank is untouched. Reader `--adds`: per fanatic
loss the tank's pick and whether the taker was capped in the 6 s before
(`fanatic_losses`), tested. Shared code: none.

**Next window should show.** 25H `--adds` fanatic-loss line: `loose` well
under 216 of 297 and `threat` picks in `ldw.target`; fanatic losses (2.6 a
pull-minute) and non-tank deaths to lost adds (97, 0.85 a minute) down; never
held still near 9 of 653 phase 1 adds, first hold median about 3 s. 25N stays
at least 8 clean per composition.

**Decision 29 (the user's answer to Q3, after the round).** `DpsPick`
(`DeathwhisperTargets.cpp:90`): while Mana Barrier holds, a ranged bot
(`!IsMelee`, hunters too) skips every add but a Reanimated Fanatic, which a
caster still takes first since melee can't hurt it, and picks her (`boss`).
The entrance Misdirection duty and a player's skull still come first; tanks
and phase 2 are unchanged. One code path, every difficulty. Reader
`--barrier` (in `--summary`, tested): the break and her mana before it, the
drain a second with and without a live add, ranged phase 1 picks. Shared
code: none.

Baseline, `--barrier` over all 60 traces: 25H, the 15 pulls with no early
break drain 0-0.12%/s with adds up (most 0.04-0.10), 0.05-0.52 with none,
ranged on her 10-28% of phase 1, 13.7-100% left at the wipe; the other 15
break at 14-33 s from 99.9-100%. 25N: 28 break at 18-34 s from 98-100%;
`631_71` and `631_87` drain it by 2:45 and 2:51 (0.22%/s with adds up,
0.96-1.01 with none, ranged on her 53%).

**Next window should show (decision 29).** Ranged phase 1 picks nearly all
`boss` (rest `entrance`, `reanimated fanatic`). 25H: drain with adds up well
over 0.12%/s; pulls with no early break reach a drained break (from under 1%)
before the first tank death; phase 1 fanatic losses to ranged down (14 of 17
in `631_97`). Its cost, adds on melee alone: never held and first hold near
R2's (9 of 653, 3.1 s), non-tank deaths to adds not up; and a break mid-wave
with both tanks at the doors: her melee within 20 s of the phase 2 open not up
per open (22 in 15 opens). 25N must still show 8 of 10 clean per
composition, median kill near 1:56, deaths to adds near 1 in 30, and a
drained phase 1 under 2:45. If 25N loses clean pulls or kill time by it over
the trend, the rule goes heroic only (decision 29).

**Previous fix verdict (R2).**

- Shade-cast hold: works. 25H victim mid-cast 1 of 59 blasts (58 of 96);
  blasts a phase 2 pull 3.9 (6.0); Vengeful Blast deaths 74 (131) over 15
  phase 2 pulls (16): A 41 from 29 blasts, B 8 from 12, C 25 from 18. The 58
  free victims caught are the chase gap.
- Door stands, entrance owner, Misdirection duty: works. Both tanks at their
  stand for 44 of 64 later phase 1 waves; 9 of 653 phase 1 adds never held;
  first hold median 3.1 s (p75 5.3); entrance adds Misdirected in 84 of 94,
  median 0.6 s, held at 4.3 s. Non-tank deaths to never-held adds 78 (84)
  over 114 pull-minutes (78): A 28, B 26, C 24. Her melee rose to 85 (78), 30
  before the first tank death (25), 22 within 20 s of the open: the stands
  hold both tanks on a wave when the barrier breaks.
- 25N: A 10, B 10, C 10 clean, kills 1:47-4:13, 0-2 deaths, no Vengeful Blast
  death.

## Round 4 (`98994c87b`)

**Read.** `w132-lady-deathwhisper-25n-job3.md`,
`w132-lady-deathwhisper-25h-job4.md`; `--barrier --pickup --adds` over all 60
traces and the 30 25H of `0f8518b8e`; scratch scripts for non-tank deaths
before the first tank death by blow, phase 1 deaths per build, each tank's
pick, adds and yards through the 25H opens (`631_93`, `631_96` row by row),
the first tank's killer, NPC casts before each break.

**Deaths.** 25N: 30 kills, 0-7 deaths, 30 in all (16 on `0f8518b8e`): her
melee 7 (ranged at the open, 0:14-0:46), fanatic melee 7, Shadow Cleave 5,
Consecration 3; 4 tanks died to fanatics in phase 1 (0:28-1:29). 25H: 30
wipes, 28-33 deaths; a pull: fanatic melee 8.4 (11.0), her melee 7.1 (2.8),
Shadow Cleave 3.8, Frostbolt Volley 2.5, Vengeful Blast 1.8 (2.5). Non-tank
deaths before the first tank death (93 pull-minutes, 114 on `0f8518b8e`): her
melee 137 (30), fanatic melee 55 (130), Vengeful Blast 37 (71), Frostbolt
Volley 32 (45), Shadow Cleave 21 (34).

**Picked.** Her melee at the phase 2 open. 23 of 30 25H pulls broke early
(15 on `0f8518b8e`); `--pickup` open spans 1.1-29.0 s, median 19.0, with 128
non-tank deaths (19 in 15 opens on `0f8518b8e`). 25N opens median 3.8 s, 6
deaths.

Root cause: `TankPick` (`DeathwhisperTargets.cpp:167` on the base) takes her
only once she is on the tank or no add is left to it, and at the break both
tanks hold adds (`ldw.target` `held` through the span). On heroic nobody can
taunt her, and the brake (`UpdateBrake`) holds damage dealers at 90% of a tank
that never comes, so she walks the threat ladder of the ranged. `631_93` 0:28:
Ichbam 36 yd off with 4 adds, Ichbaa 57 yd with 2; she kills 10 non-tanks in
28.6 s, Ichbam picks her at +24.3 once its adds are dead. Decision 29 feeds it:
ranged pick her 95-97% of phase 1, so every one is on her at the reset.

**Fix (bug: a tank is meant to take her).** `LdwUpdatePickup`
(`DeathwhisperTanks.cpp:114`, from the tick): in phase 2 while her victim is
no tank, latch the bot tank with the fewest adds on it, the nearer to her on a
tie (`ldw.pickup`), until she is on a tank or it drops out. `TankPick` takes
her for it right after her own tank (`pickup`), before any add;
`LdwRedirectTank` sends Misdirection and Tricks to it, not the main tank.
Fewest adds over nearest: it drags fewer fanatics into the raid, for up to 21
yd more walk in the 14 of 23 25H opens where it was the farther. On normal the
walk brings it inside the swap taunt's 30 yd. One code path, every
difficulty; a human tank taking her clears the latch. Reader `--pickup` (in
`--summary`, tested): each phase 2 span of 1 s or more with her on no tank,
the tank that ended it, the pickup with its yards and adds, deaths to her
melee. Shared code: none.

**Decision 29 at 25N.** Lost by it on `98994c87b`: early break unchanged (26
of 30 against 28), the 4 drained phase 1s 2:35-3:05 (2:45-2:51), but 4 phase
1 tank deaths to fanatics against 0 (1 on `fbd076c73`), phase 1 deaths 16
against 1, deaths 30 against 16, her melee 7 against 3, iccn2 not clean.
`DpsPick` (`DeathwhisperTargets.cpp:94`) gates `onBarrier` on `IsHeroic`; 10H
keeps it.

**Next window should show.** 25H `--pickup`: a pickup latched in each open,
open spans well under the 19 s median, deaths to her melee in the opens well
under 5.6 an open; her melee before the first tank death well under 137; the
pickup tank not dying to her plus its adds faster than the first tank death
now (13 pulls to her). 25N: ranged phase 1 picks back on the kill order
(`--barrier` `boss` 20-53% as on `0f8518b8e`, not 91-100%), no phase 1 tank
death, opens near 3.8 s, at least 8 clean per composition.

**Previous fix verdict (R3).**

- Tank pick: works, every composition. Fanatic losses before the first tank
  death 110 (297) over 93 pull-minutes (114), 1.2 a minute (2.6): A 2.3 to
  1.2, B 3.0 to 1.2, C 2.7 to 1.2; on a loose-add pick 34 (216), `threat` 66;
  taker capped in the 6 s before 49 (193). Non-tank deaths to lost adds 35
  (97), 0.38 a minute (0.85): A 18, B 10, C 7.
- Decision 29 at 25H: mixed. Ranged on her 95-97% of phase 1; drain with adds
  up 0.17-0.44%/s (0-0.12); no-break pulls 7 (15), but each lost a tank to
  fanatics at 0:30-1:29 (1:16-9:01) and wiped at 57-72% mana by 2:29; at the
  23 opens it put every ranged on her (her melee above).
- 25N: A 10, B 9, C 10 clean, kills 1:45-5:23, median 1:59 (1:56).

## Round 5 (`6e1e78f04`)

**Read.** `w135-lady-deathwhisper-25n-job3.md`,
`w135-lady-deathwhisper-25h-job4.md`; `--barrier --pickup --adds --shades`
over all 60 traces; scratch scripts for the first tank death (phase, killer,
adds on it, 10 s damage and heals), non-tank deaths before it by blow, healers
in 40 yd of each tank, Shadow Cleave hits by role, bystander angle and target,
creature mana per snapshot round each break, `DungeonScale.cpp`
`ResetCreatureIfNeeded`, the core cone target check and the fanatic AI.

**Deaths.** 25N: 30 kills, 0-3 deaths, 14 in all: Dominate Mind victims' spells
9, fanatic melee 3, her melee 2. 25H: 30 wipes, 28-33 deaths; a pull: fanatic
melee 12.9 (8.4), Shadow Cleave 4.5 (3.8), her melee 3.6 (7.1). Non-tank deaths
before the first tank death (76 pull-minutes, 93 on `98994c87b`): fanatic melee
54 (55), Shadow Cleave 42 (21), Vengeful Blast 36 (37), her melee 35 (137),
Frostbolt Volley 31 (32), Death and Decay 8 (12). First tank death: phase 1
fanatic pile 15, phase 2 her 9, phase 2 fanatics 6.

**Picked.** Shadow Cleave on bystanders: the largest killer a bot fix can
reach. The first-ranked failure, phase 1 fanatic piles, is a kill order call
(question 3). Before the first tank death the cleave hit 562 players other than
its victim (melee 396, ranged 121, healers 45; 42 deaths by the blow); per
composition melee/ranged/healers A 180/65/13, B 92/47/14, C 124/9/18. Melee
bystanders stood 0-30 degrees off the fanatic's facing in 205 hits, 30-60 in
137, beyond 60 in 54; their own target was another add on the same tank in
195, an add held elsewhere in 121, the cleaver itself in 39, other 41, mostly
2-6 yd from the fanatic's tank. 25N: 52 bystander hits, no death.

Root cause: the boss doc meant melee behind the fanatics, through generic tank
facing and rear flank, but rear flank (and `SetBehind`) covers only the bot's
own target. A bot on an adherent or another tank's add stands in front of
every other fanatic in the pile; nothing in the encounter knew where any cone
pointed.

**Fix (bug: melee are meant out of the cleave).** `DeathwhisperCleave.cpp`,
from the tick: each non-tank bot within 1 yd of a live fanatic's cone (aimed at
the fanatic's victim, 8 yd plus the bot's reach, 104 degrees, anywhere inside
2.5 yd) latches the nearest spot 2 yd clear of every cone and every
`LdwHazardsFor` hazard: melee on a ring at melee range less 1.5 yd round its
target, the rest up to 10 yd from where they stand, no farther from their
target; each candidate is LOS- and floor-checked, nearest first, six at most.
Park within 0.75 yd, unpark past 2.5. The stand drops when the target changes,
a melee target moves 2 yd, a cone comes within 1 yd of the spot, or a ranged
bot has no fanatic within 6 yd of its cone. `icc lady deathwhisper cleave`
walks there (`ACTION_RAID + 7`, below the dodge); `lady deathwhisper cleave
hold` (`OwnMovement`, non-tanks) keeps only attacks, reach, the cleave walk,
both dodges, the Dominate Mind duty and battle res while a stand is held. No
clear spot: `blocked`, retried after 500 ms. Every difficulty (decision 30: the
cleave exists on all four); same code with a real player in the raid, whose
fanatics count as anyone's. Probe `ldw.cleave` (`walk`, `parked`, `blocked`,
`clear`); reader `--cleave` (tested, not in `--summary`). Shared code: none.

**Review fix.** The walk (`ACTION_RAID + 7`) outranks reach heal, battle res
and the Dominate Mind duty walk, so it pulled those bots back to the spot while
a fanatic stood near it. A stand reached once now lets go when its bot is moved
2.5 yd off onto cone-free ground, and a bot on a Dominate Mind duty takes none
(`ldw.cleave` `duty`).

**Next window should show.** 25H `--cleave`: bystander hits before the first
tank death well under 562 (melee under 396), Shadow Cleave deaths under 42,
and most remaining hits on bots reading `blocked` or `walk`, few on `parked` or
`clear` (those would mean the cone model is off). Fanatic melee and her melee
before the first tank death not above 54 and 35. 25N: at least 8 clean per
composition, kills not slower than 1:44-5:11 (median 1:57), its 52 bystander
hits down.

**Previous fix verdict (R4 pickup tank).** Works in every composition; its
mechanic is her melee in the phase 2 open.

- 25H: a pickup latched in all 16 opens and took her each time. Open span
  median A 6.4 s (8 opens), B 6.1 (2), C 8.0 (6), all 2.5-11.4 s (19.0 median
  on `98994c87b`); deaths to her melee in the opens A 12, B 3, C 18, 2.1 an
  open (5.6; A 51 in 8, B 24 in 7, C 53 in 8). Before the first tank death her
  melee killed 35 (137): A 13, B 3, C 19. C stays highest, 3.0 an open.
- 25N: every open picked up, median 2.3-3.0 s, 2 deaths in them (C); ranged
  phase 1 picks back on the kill order (`--barrier` `boss` 22-59%, 91-100% on
  `98994c87b`), no phase 1 tank death; A 10, B 10, C 10 clean.

## Round 6 (`42a171ef9`)

**Read.** `w139-lady-deathwhisper-25n-job3.md`,
`w139-lady-deathwhisper-25h-job4.md`; `--barrier`, `--cleave` and `--adds` over
all 60 traces; scratch scripts for deaths by blow before the first tank death,
the first tank death (adds on it, damage and heals in its last 10 s, healers
in 40 yd), add lifetimes, melee picks before it and healer positions.

**Deaths.** 25N: 30 kills, 0-5 deaths, 36 in all, none over 6 of one
mechanic (fanatic melee 6, her melee 6, Consecration 4). 25H: 30 wipes, 29-33
deaths, all in phase 1; by blow A/B/C: fanatic melee 178/191/190, Shadow Cleave
69/51/81, Necrotic Strike 25/26/18, adherent melee 12/11/5. Non-tank deaths
before the first tank death (50 pull-minutes, 76 on `6e1e78f04`): fanatic
melee 24, Shadow Cleave 19, Dominate Mind victims' spells 14, her Shadow Bolt
3, Dark Martyrdom 2, adherent melee 1, Death and Decay 1, Hand of Sacrifice 1.

**Picked.** The change set is decisions 41 and 42; failure 1 is decision 42's
target and nothing ranked below it is both independent and small.

- Decision 42: the first tank died to a fanatic pile in phase 1 in all 30 25H
  pulls. `DpsPick` (`DeathwhisperTargets.cpp`) ranked melee by the physical
  school order, adherents first, so melee held adherents 64-68% of the time
  before the first tank death and fanatics 21-23% (deformed 0-2%).
- Decision 41: 25H healers stood at a median x -581 (y 2206-2213), 54 yd from
  her and about 35 yd from each door stand; in icch5 and icch2 at (-575, 2209),
  39-41 yd from both. Past `HealDistance` 38.5 yd `PartyMemberToHeal` adds
  30 to health, so a tank there drew no healer unless under 70% and 30 points
  below everyone nearer. A tank holding adds had no healer in 40 yd A 13%,
  B 22%, C 10% of the time
  (2.9-3.3 of 4 on average); the first tank to die averaged under 2 over its
  last 10 s in icch5 (1.6), icch2 (0.8), icch27 (0.0, its healer dead),
  icch20 (2.0) and icch29 (2.0).

**Fix (both plan answers).**

- `MeleeBarrierTier` in `DpsPick`: while the barrier holds, melee rank Deformed
  Fanatic, Cult Fanatic, Empowered Adherent, Cult Adherent, Reanimated
  Adherent, then her; hunters, casters and phase 2 keep their order. Every
  difficulty; the fanatic cap still skips a capped fanatic.
- `DeathwhisperHealers.cpp`, from the tick: a bot healer over 38 yd from any
  live, undominated tank (humans included) latches the first fitting spot:
  within 35 yd of every tank, nearest; else the min-max spot within 37; else
  one within 35 yd of more tanks than it now has within 38. Candidates on its
  line to, and rings round, the midpoint of the two tanks farthest apart,
  clear of every cleave cone (`LdwClearOfCleaves`, exposed from
  `DeathwhisperCleave.cpp`) and hazard, on a path crossing no hazard, on the
  floor and in sight of every tank, six tries. The walk (`icc lady deathwhisper
  healer`, `ACTION_MOVE + 7`, below the generic heal reach) ends at the spot,
  within 35 yd of every tank, or when the spot loses a tank, a cone or a
  hazard. A cleave stand, a Dominate Mind duty or a shade comes first. Probe
  `ldw.heal` (`in`, `walk`, `blocked`, `yield`); the scan now lists the raid's
  tanks every 200 ms. Reader: `--healers` (tested, not in `--summary`),
  `--adds` names the first dead tank with its healers over its last 10 s,
  `--barrier` adds melee picks. Shared code: none.

**Next window should show.**

- 25H `--barrier` melee picks: fanatic and deformed above half of phase 1,
  adherent well under 64-68%.
- 25H the first tank death later than 0:30-4:08 (median 1:18) or absent, fewer
  than 3-8 fanatics up at it; fanatic melee deaths under 18.6 a pull; melee
  cleave bystander hits on `blocked` bots under 254.
- 25H `--healers`: a tank holding adds with no healer in 40 yd under 10-22% of
  the time; the dying tank's last 10 s at 3 or more healers in most pulls;
  `ldw.heal` mostly `walk` and `in`, few `blocked`.
- 25N: at least 8 clean per composition; adherents now die last for melee, so
  watch adherent melee (2 deaths now) and Deathchill Bolt deaths.

**Previous fix verdict (R5 cleave stand).** Partial, kept; its mechanic is
Shadow Cleave on bystanders.

- 25H before the first tank death, melee/ranged/healer bystander hits: A
  171/19/4 (180/65/13 on `6e1e78f04`), B 107/6/3 (92/47/14), C 83/0/2
  (124/9/18); deaths by the blow A 8, B 7, C 4 (42 in all). Over 50 pull-minutes
  against 76, so ranged and healers fell 4-5 times, melee rose a minute.
- The bystander's stand at the hit: `blocked` 254, `walk` 116, `parked` 11,
  `clear` 8, `duty` 6, unset 3: the cone model holds (19 on `parked`/`clear`);
  melee in a pile on one tank find no spot in reach (`blocked`).
- 25N: 92 bystander hits over 126 pull-minutes, no death; A 10, B 10, C 10
  clean.

## Round 7 (`b377e9b0b`)

**Read.** `w140-lady-deathwhisper-25n-job1.md`,
`w140-lady-deathwhisper-25h-job2.md`; `--adds`, `--kicks` and `--barrier`
over all 60 traces, and the 30 25H traces of `42a171ef9` for the bolts;
scratch scripts for deaths by blow split by phase and the first tank death,
each tank's adds up to it, the dying tank's last 10 s by source and the heals
on it, healer cover and heal targets, spawns per door, every adherent's bolt
(landed, kicked, kickers in reach) and kicks on shrouded adherents by school.

**Deaths.** 25N: 30 kills, 0-5 deaths, 37 in all (fanatic melee 13,
Necrotic Strike 3, the rest player and pet spells, Consecration 4 and Maul 3
the most); no Deathchill Bolt death. 25H: 30 wipes, 29-33 deaths; by blow
fanatic melee 353, adherent melee 109, Shadow Cleave 96, her melee 90,
Deathchill Bolt 59, Frostbolt Volley 31, Necrotic Strike 28, Vengeful Blast
24, Deathchill Blast 19, Shadow
Bolt 19. Non-tank deaths before the first tank death: phase 1 117 (fanatic
melee 52), phase 2 59.

**Picked.** Failure 1, the first tank death in phase 1; this round takes its
bolt share, a bug against the doc's counter ("Interrupt").

- The dying tank's last 10 s, summed over 30: Deathchill Bolt 519k and
  adherent melee 469k behind fanatic melee 1570k; the high door's tank (2.64
  adherents on it) died first in 18 of 21 phase 1 tank deaths.
- Bolts before the first tank death: 1731 (18.4 a minute), 1618 on a tank,
  1468 landed (85%), 166 kicked (10%). On `42a171ef9`: 3.3 a minute, 79 of 167
  kicked (47%).
- Root cause: the counter was generic, the bot on an adherent kicks its bolt
  (doc row "melee and hunters take adherents first"). Decision 42 took melee
  off adherents in phase 1 (1-20% of melee picks) and decision 29 keeps heroic
  ranged on her, so no bot had an adherent as target, and the generic
  interrupts only kick the bot's own target. A bot with a kick stood in reach
  of 1610 of 1730 casts (melee within 5 yd of 877).
- Shroud: on shrouded adherents physical kicks stopped 47 of 48 bolts, spell
  kicks 48 of 97; on bare ones magic 159 of 166, physical 82 of 82. The doc's
  "shrouded ones can't be kicked" was wrong.

**Fix.**

- `LdwUpdateBoltKicks` (`DeathwhisperInterrupts.cpp`), from the tick every
  100 ms: each Cult or Reanimated Adherent casting a Deathchill Bolt with no
  duty, lowest guid first, goes to the lowest-guid free bot with a kick ready
  in reach (`LdwReadyInterrupt`); free is alive, undominated, not mid-cast, on
  no kick or CC duty and, once the barrier is down, without a kick in reach of
  her. The duty drops with the cast or once the holder can't kick. Probe
  `ldw.kick` (bot to adherent, `0` released), state `kickDuty`.
- `LdwReadyInterrupt` tries only physical kicks (Kick, Pummel, Shield Bash) on
  a shrouded adherent. Review: a Reanimated one was first held to them too,
  but 71234 is -100% magic damage taken, not an immunity, so it isn't.
- Node `icc lady deathwhisper bolt kick` at `ACTION_RAID + 7.5`, above the
  cleave stand; a plain action, so no brake or shade-cast multiplier holds it.
  Every difficulty, both phases.
- Reader: `--kicks` counts the bolts up to the first tank death (on a tank,
  landed, kicked, under `ldw.kick`, kicked by its holder, kicks by spell);
  `--adds` adds the dying tank's last 10 s by source with the healing that
  landed, and each tank's average fanatics and adherents held up to then;
  `--summary` caps waves at 5, entrance adds at 3, blasts at 4 (1.9-3.3 KB
  over the 60 pulls). Six tests. Shared code: none.

**Next window should show.**

- 25H `--kicks`: well over 10% of bolts kicked and well under 85% landed
  before the first tank death, `ldw.kick` on most of them, its holder doing
  most kicks; Deathchill Bolt deaths under 59.
- 25H `--adds`: the dying tank's Deathchill Bolt share of its last 10 s down;
  the first tank death later than a median 3:22, fewer than 21 of 30 in
  phase 1; more pulls reaching phase 2 than 16.
- 25N: at least 8 clean per composition; the kick node must not pull melee
  off fanatics (`--barrier` melee picks still mostly fanatic).

**Previous fix verdict (R6).** Works in every composition, kept.

- Decision 42 (melee fanatics first): 25H melee phase 1 picks fanatic 68-89%,
  adherent 1-20% (64-68% adherent on `42a171ef9`); fanatic melee deaths 18.6
  to 11.8 a pull, Shadow Cleave 6.7 to 3.2; the first tank death median 1:18
  to about 3:22, in phase 1 21 of 30 instead of 30.
- Decision 41 (healer stand): a 25H tank holding adds had no healer in 40 yd
  0-15% of the time (10-22% before; one pull 44%, its tank dead at 0:21).
- 25N: A 10, B 10, C 10 clean, no Deathchill Bolt death.

## Round 8 (`6e62e1cd2`)

**Read.** `w142-lady-deathwhisper-25n-job1.md`,
`w142-lady-deathwhisper-25h-job2.md`; `--kicks`, `--barrier`, `--adds` and
`--healers` over all 60 traces; scratch scripts for the entrance adds the new
rule would move, and each phase 1 dying tank's health and `ldw.defensive`
answers over its last 20 s.

**Deaths.** 25N: 30 kills, 0-5 deaths (median 1), 27 in all: fanatic melee
5, her melee 4, the rest player and pet spells (2 each at most); no Deathchill
Bolt death. 25H: 30 wipes, 28-34 deaths; by blow fanatic melee 323, adherent
melee 137, Shadow Cleave 85, her melee 64, Frostbolt Volley 50, Deathchill
Bolt 43, Necrotic Strike 33, Shadow Bolt 25, Deathchill Blast 21, Vengeful
Blast 19.

**Picked.** The change set is decision 56, failure 2, as the window assigned.
Failure 1 ranks first, but its next lever, a defensive window, is a plan
change (Q2), and nothing else ranked is both independent and small.

- `--adds` `held until`, 25H: the high door's tank 2.05 adherents and 0.80
  fanatics on average, the low's 1.17 and 0.78; the high door's tank died
  first in 15 of 21 phase 1 tank deaths.
- Entrance adds, 25H: 174, the high tank owning 115, the low 55. At first
  sighting 63 went to the tank holding more other adds, 52 of them the high
  tank (40 adherents, 23 fanatics); 107 of 174 went to the one holding the
  fewest, 41 on a tie. 25N: the high tank 90 of 93, 14 to the one holding more.
- Root cause: `NearestEntranceTank` (`DeathwhisperTanks.cpp:55`) took the
  nearest fitting tank, whatever it held; the high stand is 0.6 yd nearer.

**Fix.**

- `EntranceTankPick` (`DeathwhisperTanks.cpp`): of the bot tanks that fit
  (undominated, not her tank in phase 2), the one with the fewest other live
  adds on it, the nearer to the add on a tie. Latched at first sighting and
  re-picked the same way when the owner stops fitting, as before; the
  Misdirection duty follows the owner unchanged. Every difficulty; 10H's phase
  2 entrance add keeps her tank out, leaving one candidate.
- `FewestAddsTank` now also picks the phase 2 pickup tank (`LdwUpdatePickup`),
  unchanged in behaviour: she is not in the add list.
- Reader: `--adds` totals the pull's entrance adds by owner, with how many went
  to the tank holding the fewest other adds at first sighting and how many of
  those on a tie; each entrance line lists every tank's other adds then. Three
  tests; `--summary` 2.0-3.3 KB over the 60 pulls. Shared code: none.

**Next window should show.**

- 25H `--adds` `entrance adds`: almost all on the tank holding the fewest (107
  of 174 now), the low tank owning well over 55 of about 174.
- 25H `held until`: the high tank's adherent lead (2.05 against 1.17)
  narrower; the high door's tank first to die in fewer than 15 of the phase 1
  tank deaths.
- 25N: at least 8 clean per composition; only 14 of its 93 entrance adds
  change owner.

**Previous fix verdict (R7).** Works on its mechanic in every composition,
kept.

- 25H bolts before the first tank death, kicked and landed: A 477 and 224 of
  706, B 394 and 147 of 553, C 320 and 136 of 468; in all 69% kicked (10% on
  `b377e9b0b`), 29% landed (85%). `ldw.kick` was on 1148, its holder made
  1074 of the 1191 kicks. Deathchill Bolt deaths 59 to 43.
- The outcome didn't move: first tank death median 3:22 to about 3:32, 21 of
  30 in phase 1 on both builds; phase 2 reached in 13 against 16, one build,
  no regression call.
- 25N: nearly every bolt kicked (0-1 landed a pull); melee phase 1 picks
  fanatic 33-45%, adherent 0-13%, the rest her; A 10, B 10, C 10 clean.

## Round guide (on `af3983128`)

**Read.** `build-icc-wt/_guides/text/lady-deathwhisper.video.md` (video,
sheet maps, "On our server"); baseline `--guide` over 25N `631_187`,
`631_164` and 25H `631_90`, `631_89` (old build, 2 tanks, 4 healers).

**Tactics changed** (every difficulty unless named; 10-man and a 25-man tank
down keep the two-tank rules):

- Tank roles at 25 (decision 61's third tank): phase 1 low, high, spare;
  phase 2 the first and third on her, the second on the adds; the third
  picks her up at the break; the normal swap taunt and the heroic threat
  race stay between the two on her.
- Her tank walks her to the room's middle (-598.0, 2211.13, 50.01, derived
  halfway between the door stands, not navprobed) and holds her there.
- 25H phase 2: the add tank waits at the next wave's door stand; the tick
  counts waves, and the core alternates from the first phase 1 wave.
- Push hold: from 5% of her mana while an add is up, no damage on her, area
  within 12 yd of her too, until no add is up, at most 25 s.
- Area damage holds from 1 s before each Dominate Mind is due to 2.5 s after
  (not 10N, which has none).
- Purge duty on Vampiric Might: Purge, Spellsteal, Dispel Magic or
  Tranquilizing Shot, nearest damage dealer first.
- Deathchill Blast on the kick duty.
- Kill order: a Reanimated Adherent first for physical and for melee under
  the barrier; heroic phase 1 casters take a Reanimated or Deformed Fanatic,
  hunters a Reanimated Adherent; everyone on the adds under the push hold.
- Frost Resistance Aura from the break, held by the Aura Mastery paladin when
  it can; the cover planner gets each Frostbolt Volley (20 s after the
  break, then 14 s after the last).
- Lust only once she is on a tank in phase 2.

**Answers replaced.** Decision 42 amended (a Reanimated Adherent before the
fanatics), decision 29 amended (Deformed and Reanimated picks, the push
hold). Boss doc rows: "No door stand in phase 2", "No phase 2 drag" replaced;
the pickup tank and lust rows amended. Decision 13 stays (question G1).

**Skipped.** Divine Sacrifice in turn (phase 1 and shades), Aura Mastery on
Shadow Resistance Aura for the shades: no hit to predict, Martyrdom and shades
are dodged. Curse of Torpor kicks: kicks stay on bolts,
decurse covers it. Fixed interrupters per spawn and a 3-player Frostbolt
rotation: the kick duty and the elected interrupter do the same. Death knight
range-tanking her: there is a third tank. Darnavan: no weekly quest in the
scenario. Moving her off a shade: the guide leaves it to the melee.

**Dead code removed.** None: every identifier still has a caller and every
`ldw` node fired on the newest traces; rules the guide changed were edited in
place.

**Shared code.** `ICCSeams.h`/`.cpp`: `IccEncounterHooks::frostWantsMastery`
and `IccResistFrostWantsMastery` in `ICC_RESIST_AURA`, null for every other
boss.

**`--guide` baseline** (25N `631_187`, `631_164`; 25H `631_90`, `631_89`):

| Line | 25N | 25H |
|---|---|---|
| phase 2 pickup | 1.4, 2.3 s | 8.9, 7.6 s |
| two tanks share her | n/a (2 tanks) | n/a |
| tanked at the center | 23, 13 yd | 44, 27 yd |
| add tank at the next door | n/a | 58, 47 yd |
| wave cleared before the push | 0, 0 up | 5, 13 up |
| lust in phase 2 | pass, pass | pass, none cast |
| Vampiric Might purged | 3/3, 1/1 | 4/19, 6/21 |
| Deathchill Blast kicked | none cast | 2/2, 8/10 landed |
| reanimated adds die fast | 2/2, none | 0/7, 0/5 (adherents 69, 174 s) |
| area damage held for Mind | no probe | no probe |
| no dominated player dies | 0, 0 | 3, 0 |
| Frost Resistance Aura | 0%, 0% | 0%, 100% |
| Aura Mastery on volleys | 2/2, 0/2 | none cast |

**Next window should show** every line passing in most pulls: her picked up
within 10 s and the add tank under 10% of her; median under 8 yd off the
middle; 25H the add tank under 10 yd from the wave's stand; no add up at the
break; Vampiric Might 80% purged; no Blast landing; 80% of reanimated adds
dead in 20 s; 80% of Dominate Minds inside `ldw.dmdue`; no dominated death;
Frost Resistance Aura 90% of phase 2; each Aura Mastery on a volley. 25N
stays clean.

## Round 9 (on `f1cd37a61`)

**Read.** `w144-lady-deathwhisper-25n-job3.md`,
`w144-lady-deathwhisper-25h-job4.md`; `--guide`, `--barrier`, `--adds` and
`--shades` over all 60 traces; scratch scripts for first tank deaths, shade
legs and Nitro uses, Deformed lives; spell 71494's DBC row.

**Deaths.** 25N: 30 kills, 0-3 deaths (median 0): fanatic melee 7, the rest
player spells. 25H: 30 wipes, 29-34 deaths: fanatic melee 310, her melee 149,
adherent melee 98, Shadow Cleave 97, Volley 59, Necrotic Strike 38, Vengeful
Blast 38, Death and Decay 26, Deathchill Bolt 20, Shadow Bolt 14, Deathchill
Blast 13, Frostbolt 8.

**Picked.** The change set is decisions 64-67, 99, 100 and 114, as the window
assigned; evidence behind each:

- 64: the side tanks stood at the door stands (`DeathwhisperTanks.cpp:231` on
  `f1cd37a61`), a median 32 yd off the corners in 631_92; ranged and healers
  8% on her platform.
- 65: 25H 55 Deformed lived a median 12 s on a tank and killed 21 tanks and
  22 melee.
- 66, the check: Vengeful Blast is cast by 71494, a proc aura (aura 42,
  ProcTypeMask 4: done melee auto attack), so a shade blasts only on reaching
  the victim it swings at. Escape: the dodge took the nearest clear spot
  (`DeathwhisperHazards.cpp:225`), legs ending 16 yd off (`LDW_SHADE_CLEAR`);
  in 631_117 `reach melee` walked the victim back, then a wall at y 2272
  cornered it past the shade. 25H 43 of 854 shades blasted, killing 38.
- 114: Nitro went on every shade dodge (`DeathwhisperActions.cpp:61`): 25H 266
  (blasted 2.4% against 6.4% without), 25N 214 where one blast hits one
  player; none on a pickup (5 of 20 25H pickups over 10 s).
- 67: tank damage cooldowns fired only on a real player's pull order.
- 99: Aura Mastery on a volley 42 of 92 25H casts; no Divine Sacrifice duty.
- 100: one free kick pool by guid (`DeathwhisperInterrupts.cpp:143`):
  Deathchill Blast landed 187 of 432 25H casts, bolts 64% kicked.

**Fix.** Every difficulty and size; Nitro shade gating heroic or lethal.

- Corners (`ldw.door`): a side tank with no add pick, her or its own add
  walks to (-626.0, 2194.0, 51.26) low or (-626.0, 2228.8, 51.0) high.
  Platform: ranged and healers on a 3.5 yd ring at (-638.0, 2211.4, 51.55)
  behind her, only while their target and tanks stay in reach. The
  lowest-guid hunter off Misdirection duty and unchased lays Frost Trap at
  (-626.0, 2211.4, 51.79) (`ldw.trap`).
  Derived from walked floor z 51.0-51.9, not navprobed.
- Deformed kite (`ldw.kite`, `DeathwhisperKite.cpp`): its tank keeps 8 yd
  past its reach, near its corner, generic movers held.
- Shade escape: 15 yd trigger, 24 yd clear, legs 28/20/13 yd on 13 bearings
  scored away from the shade and inside the room, held while chased; Nitro on
  a leg of 10 yd or more only on heroic or a lethal blast (`ldw.nitro`).
- Pickup tank over 20 yd from her uses Nitro; the takeover tank fires Avenging
  Wrath, Berserk, Dancing Rune Weapon, Berserking or Blood Fury within 10 s
  of taking her, which other tanks hold (`ldw.takeover`).
- Aura Mastery by the lowest-guid ready paladin on each volley; Divine
  Sacrifice when a shade nears its victim and the blast would hit 3 or more
  (heroic) or kill it (`ldw.sacrifice`); both held for these duties.
- Interrupters: one per adherent spawn spot, physical kicks first
  (`ldw.spot`); a melee one targets its spot's adherent. Frostbolt: 3 slots
  each with a backup (`ldw.rota`), the nth to slot ((n-1) mod 3)+1.
- Reader: 10 `--guide` lines with a fixture and 10 tests. Shared code: none.
- Review: the escape clears every shade on the victim (on `f1cd37a61` 208 of 852 25H shades shared
  their victim with another); Divine Sacrifice skips a rooted shade (593 of 852 spawned within 10 yd
  of their victim); a spot interrupter in the Frostbolt rotation still kicks its own spot in phase 2.

**Next window should show** (baseline on `f1cd37a61`, 25H then 25N FAIL
counts): corners median within 6 yd (FAIL 30, 30); platform 70% (FAIL 30,
30); trap down 60% of phase 1 (FAIL 30, 30); Deformed kill nobody (FAIL 14,
2); shades at most 2% blasted (FAIL 12, 12); Nitro only on shades and pickups
(FAIL 19, 30: no note before); takeover cooldowns timed (FAIL 15, 30); Divine
Sacrifice on blasts (FAIL 25, 17); bolts 80% kicked (FAIL 25, 12); Frostbolt
90% (FAIL 9, 8). 25H fanatic melee under 10.3 a pull and no rise with melee
spot interrupters off the fanatics; 25N stays clean.

**Previous fix verdict (guide round).** Mostly works, kept; per tactic in
State's Fixes in place. Pickup 25H A 6/1, B 3/2, C 6/2 pass/FAIL, 25N 30
pass. Fails at heroic in every composition: the push (A 0/7, B 0/5, C 0/8)
and Deathchill Blast (A 0/10, B 0/9, C 0/10); Aura Mastery on volleys A 0/7,
B 1/2, C 2/5. Pulls ran longer (25H median 4:10 to 7:13, break 13 to 20 of
30); one build, no call on the outcome.

## Round 10 (on `f094c7a60`)

**Read.** `w145-lady-deathwhisper-25n-job13.md`,
`w145-lady-deathwhisper-25h-job14.md`; `--guide` over all 60 traces under the
old and new platform rule; scratch scripts (now `--platform`) for ranged and
healer positions, the `move` behind each bot off the platform, clipped walks,
platform floor heights, tanks out of reach, bolt outcomes; her model's combat
reach, `Spell::CheckRange`.

**Deaths.** 25N: 30 kills, 0-6 deaths: fanatic melee 19 (14 pulls),
Consecration 5, her melee 3, the rest player spells. 25H: 30 wipes in phase 1,
29-34 deaths: fanatic melee 530, Shadow Cleave 127, adherent melee 115,
Necrotic Strike 60, Shadow Bolt 27, Death and Decay 14, Deathchill Blast 13,
Deathchill Bolt 10.

**Picked.** The platform: failed in all 60 pulls, every ranged and healer.

- Ring in her reach: centre (-638.0, 2211.4) (`DeathwhisperCommon.h:62` on
  `f094c7a60`), 3.3 yd behind her (-634.7, 2211.4), radius 3.5. With her
  combat reach 6, `enemy too close for spell` flees a caster on her inside
  9.5 yd (2 + 6 + 1.5), and `Spell::CheckRange` adds her melee range to Auto
  Shot's 5 yd minimum: hunters on the ring couldn't shoot her.
- Generic movers free: the walk ran only past 8 yd
  (`DeathwhisperPlatform.cpp:26`), and reach spell took 25N ranged off for
  10.6% of their phase 1 snapshots (25H 3.6%), flee 0.7-1.9%.
- Torch-post clips: the walk aimed at `EncounterHelpers::ValidateFloorPoint`
  (`DeathwhisperActions.cpp:283`), a raycast from the bot that stops at the
  posts: 4185 of 11215 25N platform walks clipped; the platform walk was the
  last move of 25N ranged off it 11.6% of their snapshots (25H 3.9%).
- Healers: the walk gives way while a tank is over 35 yd off; 25H `spare`
  30% of phase 1, `low` 22%, `high` 16% (25N 8-13%). The healer stand took
  25H healers off 19% of their snapshots, the cleave stand 14%; 63-73% of
  healer snapshots off it had a tank out of reach. Plan question 1.
- Reader: it counted from the pull start (the walk from the stairs takes about
  14 s) within 10 yd of the ring, not the floor between the pillars (z 51.5
  for x -652 to -634, y 2198-2225). From 15 s on x -625 or less: FAIL 25H 14,
  25N 12.

Bolts at 25N: 30 of 349 read `stopped, unknown`, a felhunter's Spell Lock
(19244, 19647) not counted as a kick. Counted: 25N bolts FAIL 12 to 7,
Frostbolt rotation 12 to 3. 25H: 134 of 739 landed with no holder in reach,
open.

**Fix.** Every difficulty and size; Deathwhisper files only.

- Ring centre to (-641.5, 2211.4, 51.55); hunters on a line at x -650, 3 yd
  apart by guid (y 2206.9-2215.9), 15 yd from her.
- `platform hold`: while a bot owns its spot (barrier up, platform duty, no
  shade, trap or Misdirection duty; a damage dealer with no target or one
  within 30 yd of the spot, a healer with every tank within 35 yd), only this
  boss's movers, attacks, reach heal and battle res move it; Blink and
  Disengage wait.
- The walk returns past 2.5 yd, straight to the spot, still on a
  hazard-clear path.
- `DpsPick`: a damage dealer on platform duty picks only adds within 30 yd of
  its spot (a hunter 35, its shot range) and in sight of it, outside the push
  hold, else her. Review fix: hunters had 30, so the line at x -650 had an add
  in reach 34% of 25N add-up time on `f094c7a60` positions (35 yd: 67%, the
  ring 71%).
- Reader: the platform rule above, Spell Lock as a kick, `--platform`; 4
  tests. Shared code: none.

**Next window should show** (baseline `f094c7a60`, 25H then 25N): the
platform line passing in every 25N pull and for 25H ranged (FAIL 14, 12;
`--platform` ranged 85%, 71%, healers 42%, 76%); nobody off it by `reach
spell`, `flee` or the platform walk (25N ranged 10.6%, 0.7%, 11.6% of
snapshots); adds dying no slower (25N kill median 5:27); 25N clean. 25H
healers stay tied to the far tanks until question 1 is answered.

**Previous fix verdict (Round 9)**, pass/FAIL A, B, C: corners work (25H 9/1,
9/1, 10/0; 25N 30/0); Frost Trap works (60/0); the platform failed (0/10 in
all six), rebuilt; the Deformed kite fails at 25H (1/8, 1/5, 1/8; 25N 5/2,
3/1, 6/0); shades 25N 7/3, 7/3, 9/1; Nitro 25N 27/0; takeover 25N 6/3, 8/2,
8/2; Aura Mastery 25N 30/0, Divine Sacrifice 2/0; bolts 25N 10/0, 7/3, 6/4
with Spell Lock (25H 4/6, 6/4, 1/9). 25H fell: median 7:13 to 3:08, the
break 20 of 30 to 0, fanatic melee 10.3 to 17.7 a pull; one build, no
regression call.

## Round 11 (on `f6aff54e5`)

**Read.** `w147-lady-deathwhisper-25n-job13.md`,
`w147-lady-deathwhisper-25h-job14.md`: 29 25N traces (iccn22 `631_614`, cut by
the instance reset, left out) and 30 25H; `--guide` over all 59; scratch
scripts for tank deaths against Dark Transformation casts, reanimated add
lives and attackers, loose Deformed kills, tank walks past `ldw.door` turning
`none`, shade victims' casts at spawn; the core's fanatic script.

**Deaths.** 25N: 29 kills, median 1 death: fanatic melee 25 (14 pulls),
Starfall 2, Blade Flurry 2, Frostbolt Volley 2, Necrotic Strike 2, the rest 1
each. 25H: 30 wipes, 29 in phase 1, 30-34 deaths: fanatic melee 561, Shadow
Cleave 155, adherent melee 89, Necrotic Strike 48, Shadow Bolt 26, Deathchill
Bolt 12, Deathchill Blast 9, Death and Decay 7.

**Picked.**

- Deformed kite (26 FAIL, second after the reanimated adds' 30, which became
  question 1). `LdwDeformedOn` keyed on entry 38135
  (`DeathwhisperKite.cpp:40`), set only once the 2.5 s cast ends: 7 of 30 25H
  first tank deaths came 2.4-2.9 s after a Dark Transformation cast on that
  tank began (icch30, 19, 10, 25, 5, 16, 28; icch18 at 7 s), 25N iccn18 at
  2.6 s. Deformed kills: 26 before the first tank death, about 90 after.
- Stale stand walks, behind the loose Deformed. A tank's stand walk
  (`DeathwhisperActions.cpp:129`) kept running after `ldw.door` turned `none`,
  the reach move to its new pick waiting on it at the same priority: icch29's
  high tank lost its fanatic at 0:24.3 and walked to the corner until 0:29.8.
  Walks kept 1 s or more past the stand: 25H 165 in 30 pulls (median 2.4 s),
  25N 132 in 29 (2.1 s). Loose Deformed killed 2-4 melee each in icch29, 19,
  26, 23.
- Shades, 25N 10 FAIL. In 10 of 14 blasts the victim was mid-cast when its
  shade spawned 0-6 yd away; the shade-cast hold stops only new casts, and
  the dodge fired 0.6-1.5 s before the blast.
- Decision 143: the spare held its adds where it took them
  (`DeathwhisperTanks.cpp:243`), at 25H 0.1-0.8 fanatics on average.
- Decision 148: 25N breaks at a median 2:59 (2:39-3:42) against 3:53
  (3:04-5:00) on `f094c7a60`, ranged on her about 67% of their phase 1 picks
  against 44%; phase 1 tank deaths 3 on both builds, now at 0:30-2:20. The
  earlier break meets the fallback condition.

**Fix.** Deathwhisper files only, every difficulty and size unless noted.

- Kite: a Cult Fanatic casting Dark Transformation (70900 by difficulty) on
  the tank counts as the Deformed; the kite spot prefers the spare's front.
- Stand walk release: a moving bot tank whose last move is booked on a stand
  (within 0.1 yd), not kiting, with its stand ended, stops and clears the walk
  (`ldw.release`), from the door trigger.
- Shade cast break: the tick, every 100 ms, calls `RequestSpellInterrupt` on a
  bot victim within 15 yd of its live shade while a cast pins it
  (`ldw.castbreak`).
- Spare front stand: the `spare` holds the Frost Trap spot (-626.0, 2211.4)
  by the corner rule, `ldw.door` `front`.
- Normal platform hold: a platform damage dealer with no add in reach keeps
  her as its pick (`ldw.target` `hold`) and the brake zeroes damage on her;
  heroic unchanged.
- Reader: stand walks kept past the stand with releases in `--adds`, cast
  breaks and casts begun before the shade in `--shades`, `front` in the
  corners line; 5 tests. Shared code: none.

**Next window should show** (baseline `f6aff54e5`, 25H then 25N): stand walks
kept 1 s or more near 0 (165, 132) with `released` counts; no tank death 2-3 s
after a Dark Transformation cast on it (7 25H, 1 25N) and the Deformed kite
line lower (FAIL 20, 6); 25N blasts with the victim mid-cast near 0 (10 of 14)
and shades outrun lower (FAIL 10); the corners line holding with the spare
(25H FAIL 3) and the 25H platform line no worse (FAIL 7); the Frost Trap line
still passing, and `--cleave` showing no hits on the trap hunter at the
spare's stand; 25N breaking later than 2:59 with kills still clean and no
more than 3 phase 1 tank deaths.

**Previous fix verdict (Round 10, platform)**, pass/FAIL A, B, C: 25N works,
9/0, 10/0, 10/0 (FAIL 12 to 0); 25H partial, 8/2, 8/2, 7/3 (FAIL 14 to 7).
Side effect at 25N: ranged on her more, the break 54 s earlier, answered by
decision 148's hold.

## Round 12 (on `f12edcb70`)

**Read.** `w148-lady-deathwhisper-25n-job13.md`,
`w148-lady-deathwhisper-25h-job14.md`: 30 traces each; `--guide`, `--barrier`
and `--kite` over all 60, `w147`'s for comparison; scratch scripts for phase 1
picks by role, the Frost Trap hunter's due waits by its target state, Deformed
kite timelines and tank deaths, act rows while kiting, the killers of
dominated players; the core's berserk timer and Dark Transformation.

**Deaths.** 25N: 25 kills; Frostbolt Volley 111 (6 pulls), her melee 52 (7),
Cult Fanatic melee 30 (16), Death and Decay 11, Consecration 3. 25H: 30 wipes,
fanatic melee 503, Shadow Cleave 139, adherent melee 86, Necrotic Strike 61,
Shadow Bolt 34, Deathchill Bolt 18.

**Why 25N fell: the hold.** The break moved from a median 2:59 (2:39-3:42, 29
pulls, `f6aff54e5`) to 7:05 (5:21-9:50, 30); her drain from 0.32 to 0.095% a
second with an add up, 0.805 to 0.37 with none. Ranged read `hold` in 58-70%
of their phase 1 picks; melee were on her about 48% on both builds. The 6
unclean pulls broke at 8:10-9:50 and met the 10:00 berserk; phase 2 lasted
1:30-2:10 as before, so the kite change took no part. Not a one-build noise
call: the hold's own picks and drain account for it. The Frost Trap FAIL is
the hold too: casts every 55-60 s (5-41 s on `f6aff54e5`); the trap hunter's
due wait was a median 12.1 s while `hold` (384 waits) against 3.5-4.5 s on an
add or her, its tick alternating `drop target` (99) and the hold's target
action (62) above the trap (61.5).

**Picked.**

- The hold: the 6 unclean B/C pulls, Frost Trap 29. Reverted.
- Deformed kite, 25H 26, 25N 12. The trigger at reach plus 2 (about 7 yd):
  kite moves began 5.9-7.1 yd from the add, which still hit at up to 8.2 yd
  while both moved (icch2 Ichcab 2:00.0-2:06.1, a 39k Necrotic Strike then a
  48k killing swing; icch14 1:03.1, the tank stood while the add closed from
  14 to 6.9 yd and the killing hit came 34 ms after the move). Tanks charged
  while `ldw.kite` read 1: 25H 20 times in 16 pulls, 25N 13 in 10 (icch3
  0:29.18, a bear's Feral Charge into the transforming fanatic, dead at
  0:29.65). Deformed melee killed 24 25H tanks while they kited, 10 tanks not
  kiting, 55 others.
- Dominated deaths, 25N 10, 25H 3. The generic `attack enemy player` (55)
  fired in 28 of 30 25N pulls (193 act rows) and all 30 25H (289): iccn14's
  Icnoai killed the dominated Icnoak with 28.8k. It was the only generic
  picker on a victim. Review: a damage dealer had picked the victim with it
  before 6 of the 17 25N dominated deaths; splash (Consecration, Blade Flurry,
  Death and Decay, Starfall, Seed of Corruption) and pets killed the other 11,
  and all 3 at 25H (Consecration, Hurricane, Mind Sear, Volley, Seed), open.

Not picked: reanimated adds (question 1), 25H Deathchill Blast 17 and Bolt
kicks 14, 25H Frost Trap 3.

**Fix.** Deathwhisper files only, every difficulty and size.

- Hold reverted: `DeathwhisperTargets.cpp/.h`, `DeathwhisperMultipliers.cpp`,
  `DeathwhisperActions.cpp/.h`, `DeathwhisperTriggers.cpp/.h` back to hitting
  her; R11's other changes kept.
- Kite: `LDW_KITE_MARGIN` 2 to 6, `LDW_KITE_HOP` 8 to 12; block
  `lady deathwhisper kite charges` (`Family::Charge`, tanks, while
  `LdwKitesDeformed`).
- Block `lady deathwhisper dominated players`: `attack enemy player`, every
  role, while the fight is live.
- Reader: `--kite` (each `ldw.kite` span up to its tank's death, the
  Deformed's melee on a kiting tank, another tank or others, charges while
  kiting), 2 tests; `hold` marked
  `f12edcb70` only. Shared code: none.

**Next window should show** (baseline `f12edcb70`): 25N breaking near 2:59
again, no berserk pull (6) and the done rule met; no `ldw.target` `hold`; the
Frost Trap passing at 25N (FAIL 29); the Deformed kite lower (25H 26, 25N 12),
`--kite` with no charges while kiting (25H 20, 25N 13) and fewer kiting tanks
dead (25H 24, 25N 1); 25N dominated deaths lower (10; 25H's 3 were splash)
with no `attack enemy player` act rows; R11's gains holding (walks kept 73
and 68, shades FAIL 2, corners and platform 0).

**Previous fix verdict (Round 11)**, pass/FAIL A, B, C:

- Kite from the cast: fails; 25H 0/9, 2/8, 1/9 (FAIL 20 to 26), 25N 5/3, 6/4,
  4/5 (6 to 12).
- Stand walk release: works; walks kept 1 s or more 25N 132 to 73, 25H 165 to
  68; 458 and 388 released.
- Shade cast break: works at 25N; blasts 14 to 2, victims mid-cast 10 to 0,
  shades FAIL 10 to 2 (10/0, 8/2, 10/0); 159 breaks, 318 hold vetoes.
- Spare front stand: works; 25H corners FAIL 3 to 0, platform 7 to 0.
- 25N hold fire: costs 25N (above), reverted.

## Round 13 (on `5d8570dba`)

**Read.** `w149-lady-deathwhisper-25n-job13.md`,
`w149-lady-deathwhisper-25h-job14.md`: 30 traces each; `--guide`, `--kite` and
`--kicks` over all 60; scratch scripts for the Deformed's kills with the
killer's pick and the kiting tank, class interrupts by target and her cast,
unkicked bolts against a kicker in reach on cooldown, Polymorph casts and auras
on adds, Vampiric Might answers against the add's death, dominated players'
killing blows, reanimated add lifetimes, her mana under the push hold.

**Deaths.** 25N: 30 kills; fanatic melee 21 (14 pulls), Necrotic Strike 3, her
melee 3, Blade Flurry 2, Windfury 2. 25H: 30 wipes (median 32 deaths), fanatic
melee 507, Shadow Cleave 131, adherent melee 91, Necrotic Strike 73, Shadow
Bolt 27, her melee 25, Frostbolt Volley 22, Death and Decay 16.

**Picked.**

- Deformed kite, 25H 20, 25N 7 (third pick). R12 held on the tanks; the
  Deformed killed 14 before the first tank death in 9 25H pulls (melee on it 5,
  melee on another fanatic 5, ranged 1, tanks 3) and 78 after (11 FAIL pulls
  are that cascade only); 25N 13 in 7 pulls, all melee, 9 on it. Melee hit it
  by the barrier tier while the kiting tank's threat stands still, pass 110%
  and draw it: iccn28 `631_445` 1:21.8, Icoeai killed while the add's victim
  column still showed its kiting tank 12 yd off, then Icoean. `DpsPick`
  (`DeathwhisperTargets.cpp:146`) never left a held Deformed to the casters,
  as decision 65 has it.
- Deathchill Blast 25H 17, Bolts 25H 12, 25N 3. The generic class interrupts
  fire on her Shadow Bolt, which can't be kicked: up to the first tank death
  615 on her in 25H phase 1 (Wind Shear 385, Spell Lock 138, Shield Bash 46,
  Mind Freeze 45), 1930 at 25N; 259 of 265 kicked Shadow Bolts landed (first
  10 25N pulls); 260 (25N 221) more on adds: 108 (56) in a Curse of Torpor,
  118 (121) in Dark Transformation or Empowerment, 35 (39) in nothing. Of 144
  unkicked 25H bolts, 85 had a kicker in reach whose kick was cooling down
  from her, as had 17 of 29 Blasts; all 28 landed Blasts had no duty, nobody
  free with a ready kick in reach.
- Reanimated adds 25H 30: 0-4 of a pull's 2-9 died within 20 s, adherents a
  median 15-53 s. Decision 152 built.
- Generic Polymorph: 1430 casts on adds before the first tank death at 25H, no
  aura landed (the duty's on dominated players: 29 in 10 pulls). Blocked.
- Vampiric Might 25N 8: of 11 unanswered buffs, 8 were on adds dead within 3 s
  (6 within 0.7 s), 2 had a duty with no cast in 3 s, 1 no duty. The reader
  owed purges nobody could cast: now 25N 3 (1/1/1), 25H 1.

Not picked: dominated deaths 25N 8, 25H 5, as the block holds and the killers
are splash from many sources (25N Blade Flurry 2, Consecration, Death and
Decay, Explosive Trap, Hammer of the Righteous, Maul, a pet's Thunderstomp;
25H Blizzard, Flamestrike, Thunderstorm, a pet's Cleave and melee, Frost
Fever), stunned victims too; push 25N 6 (cause unfound); 25N takeover
cooldowns 5 (all B) and center 5, not reached.

**Fix.** Deathwhisper files only, every difficulty and size unless noted.

- `DpsPick` (`DeathwhisperTargets.cpp:146`): melee skip a Deformed or
  transforming fanatic a tank holds (`LdwIsDeformed`,
  `DeathwhisperKite.cpp:33`).
- `IccLadyDeathwhisperKickHoldMultiplier` (`DeathwhisperMultipliers.cpp:74`,
  `LdwKickWasted` in `DeathwhisperInterrupts.cpp:184`): a class interrupt on
  her outside a Frostbolt or an add outside a Deathchill Bolt or Blast (Curse
  of Torpor too, decursed per decision 98), or a spell one on a shrouded
  adherent, scores 0.
- Block `lady deathwhisper add polymorph` (`DeathwhisperDefinition.cpp:115`).
- Decision 152, heroic: `IdleSpotRisen` (`DeathwhisperTargets.cpp:327`), a
  melee spot interrupter takes a Reanimated Adherent while its spot's adherent
  casts nothing kickable (`ldw.target` `risen`).
- Reader: `--kicks` WASTED KICKS, `--kite` its kills split at the first tank
  death, `--guide` Vampiric Might owing no purge on an add dead within 3 s; 3
  tests. Shared code: none.

**Next window should show** (baseline `5d8570dba`): wasted kicks near 0 (25H
615 on her and 260 on adds, 25N 1930 and 221), Deathchill Blast and Bolt FAILs
down (25H 17 and 12, 25N 3), Curse of Torpor landing more (whole pulls 25H
519, 25N 37) with decurse keeping up; Deformed kills before the first tank
death near 0 (25H 14 in 9 pulls, 25N 13 in 7) and the kite FAIL down (25H 20,
25N 7), the Deformed still dying (casters on it); `risen` picks at 25H and
reanimated adds FAIL below 30; no generic Polymorph on an add (1430); 25N
still clean 10/10/10 with the break near 2:50.

**Previous fix verdict (Round 12)**, FAIL A/B/C:

- Hold reverted: works; 25N clean 10/6/8 to 10/10/10, Frost Trap 29 to 0, no
  berserk pull, break back to a median 2:50.
- Kite reach plus 6, hop 12, charges blocked: works on the tank, charges while
  kiting 25H 20 to 0, 25N 13 to 0, Deformed swings on kiting tanks 25H 7 (1
  death; 24 tank deaths on `f12edcb70`), 25N 0; kite FAIL 25H 26 (9/8/9) to 20
  (9/4/7), 25N 12 (3/4/5) to 7 (3/3/1), the rest the Deformed killing melee.
- `attack enemy player` blocked: works as a block, every act row vetoed;
  dominated deaths 25N 10 (0/5/5) to 8 (2/2/4), 25H 3 to 5 (2/2/1), all splash.

## Round 14 (on `852104884`)

**Read.** `w150-lady-deathwhisper-25n-job13.md`,
`w150-lady-deathwhisper-25h-job14.md`: 30 traces each; `--guide`, `--kite`,
`--kicks` and `--barrier` over all 60; scratch scripts for each Deformed kill
before the first tank death (the killed bot's pick, target and distance, the
Deformed's victims from its cast, kite spans), one melee's ticks to its death,
Deathchill Blasts split at the first tank death with kick holders, Curse of
Torpor auras, Polymorph casts on adds, `risen` picks, first tank deaths.

**Deaths.** 25N: 30 kills at 4:07-5:20, median 1 death: fanatic melee 12 (9
pulls), Consecration 5, Windfury 2, the rest 1 each. 25H: 30 wipes at
2:47-9:08 (median 32 deaths), 24 with the barrier up: fanatic melee 474,
Shadow Cleave 137, adherent melee 105, Necrotic Strike 64, her melee 32, Shadow
Bolt 28, Deathchill Bolt 21, Frostbolt Volley 12.

**Stop rules.** 25N meets the done rule (10/10/10), `--guide` fails in 18 of
30 pulls. The Deformed kite was picked in rounds 11, 12 and 13 and still fails
25H 20, 25N 2: **stuck**, no change (question 2).

**Verdict on R13** (FAIL A/B/C):

- Melee leave a Deformed a tank holds: works at 25N, kite FAIL 7 (3/3/1) to 2
  (1/0/1), Deformed kills before the first tank death 13 in 7 pulls to 4 in 2;
  no gain at 25H, 20 (9/4/7) to 20 (7/5/8), 14 in 9 pulls to 13 in 9 (melee 9
  in 5 pulls, tanks 2, casters 2), 78 after the first tank death to 47.
- Class interrupt hold: works; wasted kicks 25H 615 on her and 260 on adds to
  0 and 22, 25N 1930 and 221 to 0 and 4; Bolts 25H 12 (3/2/7) to 4 (2/0/2),
  25N 3 to 2 (0/0/2); Blast 25H 17 (7/4/6) to 21 (7/6/8), no gain: 13 of the
  21 fail only after the first tank death. Curse of Torpor landed 25H 519 to
  623, 25N 37 to 46, decursed in a median 0.5 and 0.7 s.
- Polymorph block: works, 1430 casts on adds to 0.
- Decision 152 `risen`: 213 picks in 26 25H pulls; reanimated FAIL 30 to 29
  (10/10/9), 0-4 of a pull's 1-9 dead within 20 s, adherents a median 11-39 s
  (15-53).
- Vampiric Might reader rule: 25N 2 (1/0/1), 25H 1.

**Deformed kills before the first tank death**, by cause:

- Turned from its kiting tank onto a melee in reach: icch9 (C) `631_354`, cast
  0:28.9 on Ichjaa, kited from 0:29.1; at 0:29.96 on Ichjaw, a melee 4.1 yd
  off still targeting it, capped (`ldw.addcap` 1, 0:27.4-0:29.2) and landing
  no hit from 0:26; one Necrotic Strike killed it from full at 0:31.45, then
  Ichjaj at 0:31.54. The same in icch11 (B) Ichlai, then Ichlan, and iccn7 (A)
  Icnhan, which it was on at the cast's start.
- Loose at its cast: icch10 (A) `631_352` cast 1:43.3 on the melee Ichkal;
  killed Ichkat 1:45.5, took its tank Ichkaa 1:45.9 (kited from 1:47.3), then
  turned onto Ichkal, dead 1:49.2. iccn3 (C) `631_427` cast 1:12.6 on the
  melees Icndas and Icndaj, never kited; killed Icndas, and Icndaj twice
  (rezzed). icch24 (C) cast 0:55.7 25 yd from its tank, kited 0:57.2-1:03.2,
  then killed Ichzaw and Ichzao.
- Once it is on a melee, no tank holds it, so `DpsPick`
  (`DeathwhisperTargets.cpp:146`) gives every melee the Deformed at melee
  barrier tier 1: 8 of the 9 melee it killed at 25H, and 3 of the 4 at 25N,
  were targeting it; Ichkal and Icnhan, on another add, still stood in its
  reach, so R13's leave needs the drafted walk out.
- Casters pulling it off the kiting tank: icch14 (B) Ichoaq, icch25 (A)
  Icibas, both picking `deformed` while Ichoaa and Icibaz kited (the known gap:
  casters pass the 90% cap).
- Tanks: icch3 (C) Ichdaa, on it from the cast with no `ldw.kite` span, its
  pick another `loose` add; icch15 (C) Ichpaa after 26 s of kiting. icch1 (A)
  Ichbah died 9.8 yd off while it stayed on Ichbaa.

**Drafted, not built** (for the waiver): melee never pick a Deformed or a
transforming fanatic (drop `HeldByTank` at `DeathwhisperTargets.cpp:146`); a
non-tank within its reach plus 6 yd walks out from the cast's start; `TankPick`
takes a Deformed on a non-tank as `loose` from any side, ahead of other loose
adds (the barrier's side filter, `DeathwhisperTargets.cpp:271`, leaves it to
its side's tank alone).

**Other failures**, not picked (stuck): reanimated adds 25H 29; Blast 25H 21
(above, no kick holder on the 9 early ones); dominated deaths 25N 12, 25H 7,
splash; 25N takeover cooldowns 7 (0/6/1), tank share 5, center 3; 25H phase 2
(6 pulls): the push in all 6 with 7-14 adds up.

**Fixes:** none (stuck).

**Next window:** none from this round; `852104884` stands until question 2 is
answered.

## Round 15 (on `347e9b710`)

**Read.** `w151-lady-deathwhisper-25n-job13.md`,
`w151-lady-deathwhisper-25h-job14.md`: 30 traces each; `--guide`, `--kite` and
`--shades` over all 60; scratch scripts for each Deformed's cast (bots within
12 yd, their picks and targets, its victims after the cast, the first tank
death), each 25N shade blast (the victim's casts and `ldw.dodge` notes before
it), taunts on a Deformed.

**Deaths.** 25N: 30 kills at 4:04-5:50, median 1 death: fanatic melee 13 (10
pulls), Explosive Trap 3, her melee 3, Consecration 2, the rest 1 each. 25H: 30
wipes, figures in State.

**Stop rules.** 25N meets the done rule (10/10/10), `--guide` fails in 24 of
30. The Deformed kite runs under decision 179's waiver; nothing else was picked
three rounds running.

**Verdict on R13** (its second window, FAIL A/B/C): melee leave a held
Deformed, no gain: 25H 20 (7/5/8) then 20 (5/7/8), 25N 2 then 5 (1/3/1).
Class interrupt hold, holding: Blast 25H 21 then 20 (9/6/5), Bolts 4 then 7
(1/3/3), 25N 2 then 2. `risen` picks: reanimated 29 then 27 (10/10/7). Vampiric
Might rule: 25N 2, 25H 2.

**Picked: the Deformed** (decision 179). 25H: 67 Deformed, 72 turns onto a
non-tank, 48 back on a tank after a median 2.4 s, 36 of them right after that
tank's taunt (41 taunts took one off a non-tank, in 18 pulls), 224 melee
`deformed` picks; 81 kills, 14 before the first tank death in 9 pulls. Of those,
melee 9: 7 standing in its reach on another add (4 to one Shadow Cleave at
0.7-0.9 yd, icch21), 2 targeting it; tanks 5, 4 while kiting. 25N: 24
Deformed, 13 turns, 8 back after a median 0.9 s, 86 melee picks, 5 kills
(melee 4, 3 off it; a tank 1). Example: icch25 (A) cast 3:44.2 on its tank
with melee 5.0-9.4 yd off; its tank dead at 3:46.6, it took the melee Icibar,
Icibai and Icibat in turn, Icibar picking `deformed` 2.7 yd off it. Causes:
`DpsPick` skipped it only while a tank held it (`DeathwhisperTargets.cpp:146`);
nothing moved a non-tank out of its reach; `TankPick` left a loose one to its
barrier side's tank alone.

**Picked: 25N shades.** 8 blasts in 398 shades (1 death); 13 Blink or
Disengage while chased (25H 3). 3 blasts right after a Disengage (iccn25 Icnzau
4:10.8, iccn19 Icntau 4:38.8, iccn2 Icncaj 3:55.3), 1 after a Blink (iccn13
Icnnag 2:58.3): each fired as `ldw.dodge` turned none just past 15 yd and leapt
back toward the shade, since both aim off the current target.

**Fixes.**

1. `DpsPick` skips a Deformed or transforming fanatic for every melee
   (`DeathwhisperTargets.cpp:146`).
2. Every non-tank bot gets a `Deformed` hazard (`DeathwhisperHazards.cpp`
   `BuildHazards`): its melee reach plus 6 yd, plus 12 for its victim
   (`LdwDeformedTrigger`), dodged from the cast's start with its own cast
   interrupted; the victim's cast is broken by any bot's tick
   (`LdwBreakShadeCasts`, `ldw.castbreak deformed`).
3. `TankPick` takes a Deformed on a non-tank ahead of every loose add, from
   any side: the nearest tank within 30 yd, taunt ready, that takes adds (one
   kiting none first); other tanks leave it (`DeathwhisperTargets.cpp:304`).
4. The hazard band also blocks Blink and Disengage
   (`DeathwhisperDefinition.cpp:112`).
5. Reader: `--kite` counts turns onto non-tanks, melee picks, walks out and
   cast breaks; `--shades` counts Blink or Disengage while chased.

**Next window should show:** melee `deformed` picks 0 (25H 224, 25N 86);
`ldw.dodge deformed` walks; a turned Deformed back on a tank in more than 48 of
72 and under 2.4 s; Deformed kills before the first tank death near 0 (25H 14,
25N 5); kite FAIL under 25H 20, 25N 5; 25N shades FAIL under 7 with 0 Blink or
Disengage while chased; 25N still 10/10/10 with the break near 2:52; melee
damage on adds beside a Deformed (held within its reach plus 8.5 yd) not
slowing the kill order.

**Not picked**, not root-caused this round: reanimated 25H 27; Blast 25H 20;
dominated 25N 9, 25H 5 (splash); 25N takeover cooldowns 7, center 5, tank
share 4, push 4; 25H push 9.

## Round 16 (on `ab30657c7`)

**Read.** `w152-lady-deathwhisper-25n-job13.md`,
`w152-lady-deathwhisper-25h-job14.md`: 30 traces each; `--summary`, `--guide`,
`--kite` and `--shades` over all 60; scratch scripts for each Deformed kill
(victim, kiting or not, its range, the first tank death), kite act rows FAILED
and where their tank stood, swings on kiting tanks, unkicked Blasts and Bolts
(duty, a free bot with a ready kick in reach), reanimated add lifetimes, and
the takeover and center rule timings.

**Deaths.** 25N: 30 kills at 4:07-5:45, median 0 deaths: Consecration 10 (5
pulls, 6 in iccn5), fanatic melee 6, Starfall 2, the rest 1 each. 25H: 30
wipes, figures in State.

**Stop rules.** 25N meets the done rule (A 10, B 9, C 10), `--guide` fails in
13 of 30. The Deformed kite runs under decision 179's waiver and R15 held for
its own cause; nothing else was picked three rounds running.

**Verdict on R15** (its first window): decision 179 holds for its cause and
the Blink and Disengage hold works; figures under Fixes in place.

**Picked: the Deformed kite hop.** 25H: 35 kite act rows FAILED (25N 3); 18
Deformed swings on kiting tanks, 13 while the tank stood, 15 of them 45 yd or
more from the room's middle; 5 of the 7 kills before the first tank death came
there (icch24, icch22, icch10, icch27, icch16). Example: icch10 (A) Ichkam at
(-652.3, 2251.4) in a back corner, its Deformed 4.3 yd off, 5 hits from 0:37
to 0:47 while standing, dead at 0:47.5. icch25 (A) Icibaa: a Death and Decay
dodge, which keeps the target, walked it back into its Deformed's reach (3.3
yd). Two more were hit while moving (icch5 10.5 yd, icch3 a bear at 7.7 yd).
Causes: `FindLdwKiteSpot` took any hop inside the room radius, so hops walked
the tank into corners and door passages 55-68 yd from the middle where the
ring search finds nothing clear; the action then FAILED and the tank stood. A
kiting tank had no hazard for its own Deformed, so its dodges ignored it.

**Picked: two reader rules.** 25N takeover cooldowns: 7 of 8 FAILs were casts
2-102 ms before the snapshot that first showed the take. 25N center: all 5
FAILs had her at melee reach 4.6-8.4 yd off the middle with her tank on it.

**Fixes.**

1. `FindLdwKiteSpot` (`DeathwhisperKite.cpp`) takes hops only within 45 yd of
   the room's middle (`LDW_KITE_OPEN`); with none, `FindLdwChaserEscape`
   (`DeathwhisperHazards.cpp`) runs the shade escape's leg search away from the
   Deformed, so the tank always moves.
2. `BuildHazards` gives the kiting tank a `Deformed` hazard that never
   triggers, cleared at reach plus 12: its dodges end clear of the add and the
   hazard band holds its generic movers.
3. Reader: `--kite` counts swings on a kiting tank while it stood, those 45 yd
   or more out, and kite spots not found; `--guide` times a takeover from the
   snapshot before the take and reads her tank's position for center.

**Next window should show:** kite FAILED rows near 0 (25H 35, 25N 3); swings
on a standing kiting tank near 0 (13 of 18) and none 45 yd or more out (15);
Deformed kills before the first tank death near 0 (25H 7); kite FAIL under 25H
16; 25N done rule still met with the break near 2:51; 25N takeover and center
passing.

**Not picked**, not root-caused this round: reanimated 25H 30 (median 21 s,
per-dealer damage not traced); Blast 25H 20 and Bolts 25H 17 (no free bot with
a ready kick in reach); dominated 25N 4, 25H 7 (splash); 25H push 7.

## Round 17 (on `eb505e4c1`)

**Read.** `w153-lady-deathwhisper-25n-job13.md`,
`w153-lady-deathwhisper-25h-job14.md`: 30 traces each; `--summary`, `--guide`
and `--kite` over all 60, `--barrier` and `--adds` for the break and first
tank death; scratch scripts for each Deformed kill (its killing blow, victim,
kiting or not, yards, the victim's moves, picks and casts before), her victim
while a Deformed was on her phase 1 tank, kite hops ending on the platform,
cast-time casts while kiting, and spans of a Deformed on a tank not holding
`ldw.kite`.

**Deaths.** 25N: 30 kills at 4:06-5:20, median 0 deaths: fanatic melee 4,
Consecration 3, Starfall 2, the rest 1 each. 25H: 30 wipes, figures in State.

**Stop rules.** 25N meets the done rule (A 10, B 10, C 10), `--guide` fails in
19 of 30. The Deformed kite runs under decision 179's waiver and R16 held for
its own cause; nothing else was picked three rounds running.

**Verdict on R16** (its first window): holds for its cause; figures under
Fixes in place. Kite FAIL 25H 10 (4/3/3) against 16 (6/5/5), 25N 0 (1).

**Picked: the Deformed kite's remaining kills.** 25H: 14 Deformed kills in 10
pulls (25N none), by cause:

1. A tank in its reach while it was on another unit: 8 kills in 7 pulls. The
   tank walked to it as a `loose` add while its taunt cooled, or stood by it
   with its own adds, then taunted it or drew its turn at 4-8 yd. Example:
   icch26 (B) Icicaz, its pick `loose`, ran `reach melee` from 2:39.4 to
   2:42.0 toward a Deformed chasing a ranged; it turned onto the tank at 7.0 yd
   and killed it with one 69,896 swing at 2:42.7. Causes: `BuildHazards`
   (`DeathwhisperHazards.cpp`) gave tanks no hazard for a Deformed they weren't
   kiting, and `TankPick` (`DeathwhisperTargets.cpp`) let a Deformed on a
   non-tank through as `loose` with the taunt cooling. Over all pulls a tank came within 9 yd of one on
   another unit 95 times in 26 25H pulls (25N 14 in 9).
2. Her phase 1 tank never kites: `LdwDeformedOn` (`DeathwhisperKite.cpp`)
   dropped her victim in phase 1 too, though she never swings under the
   barrier. A Deformed sat on her phase 1 tank in 4 25H pulls and 4 25N, one
   for 147 s; icch3 (C) Ichdaz died to it in 9.3 s.
3. A kiting tank pinned by its own heal: icch4 (A) Icheaa began a 2.5 s Holy
   Light at 2:50.7 and died at 2:53.0; 5 such casts in 5 25H pulls (Holy Light
   2, Flash of Light 2, Regrowth 1), 25N 0.
4. Hops onto her platform: 100 of 471 25H hops (25N 25 of 71) ended there;
   icch22 (A) Ichxaa dragged its Deformed onto it and one Shadow Cleave at
   3:47.0 killed 3 ranged.

The `ldw.kite` note lagged the cast by about 2 s: only the stand and door
walks wrote it, the kite itself ran at once (icch2 Ichcaz kite 23 ms after the
cast, note 1.9 s later).

**Fixes.** All bugs, inside decision 179's rules.

1. `BuildHazards`: a tank dodges every Deformed it isn't kiting, except her
   tank and the pickup after the barrier.
2. `TankPick`: skips a Deformed on a non-tank while the tank's taunt cools.
3. `LdwDeformedOn`: her victim is left out only after the barrier.
4. `IccLadyDeathwhisperKiteCastMultiplier` (`icc lady deathwhisper kite cast
   hold`, `DeathwhisperMultipliers.cpp`): a kiting tank starts no cast-time
   spell outlasting the add's walk to its kite trigger, sharing the shade
   hold's cast test.
5. `FindLdwKiteSpot`: rejects spots on her platform (x -625 or less, y
   2198-2225).
6. `LdwKiteDue` writes `ldw.kite`, so the note follows the kite trigger.
7. Reader `--kite`: platform hops, cast-time casts while kiting, spans on a
   tank not holding `ldw.kite`, tanks within 9 yd of one on another unit, and
   each kill with its victim, kiting or not, blow and yards; tested.

**Next window should show** (25H unless noted): Deformed kills by a tank in
its reach near 0 (8 of 14); tanks within 9 yd of one on another unit well
under 95 in 26 pulls (25N 14 in 9); spans on a tank not holding `ldw.kite`
near 0 (41 in 18 pulls, most of them the note lag); platform hops near 0 (100
of 471, 25N 25 of 71); casts while kiting 0 (5); kills before the first tank
death near 0 (4); kite FAIL under 10; R16's figures held; turns back on a tank
not below 59 of 78, adds never held not rising from the taunt skip; 25N done
rule still met with the break near 2:55.

**Not picked**, not root-caused this round: reanimated 25H 27; Blast 25H 22
and Bolts 25H 11 (no free bot with a ready kick in reach); dominated 25N 9,
25H 6 (splash); Vampiric Might 25N 6; 25H push 7; icch30 (C), a kiting tank
other adds had left at 0.5%.

## Round 18 (on `72e8bfe59`)

**Read.** `w154-lady-deathwhisper-25n-job13.md`,
`w154-lady-deathwhisper-25h-job14.md`: 30 traces each; `--guide`, `--kite`,
`--defensives`, `--brake` over all 60; scratch scripts for the push hold
(adds up at its start, at the cap, until the wave died), capped melee swing
spans and their `act` rows, her melee deaths by time from the break, breaks
and first tank deaths, and stuns on held Cult Fanatics (now `--control`).

**Deaths.** 25N: 30 kills, Cult Fanatic melee 9 in 8 pulls. 25H: in State.

**Stop rules.** 25N meets the done rule (A 10, B 10, C 10), `--guide` fails in
18 of 30. The Deformed kite runs under decision 179 and R17 held for its
cause; nothing else was picked three rounds running.

**Verdict on R17** (first window; 25H now with the zone buff, so its pull
outcomes are not like-for-like, but these figures count per Deformed: 132 at
25H, 42 at 25N). Holds for its cause at both sizes. 25H: kite FAIL 0 (A 0, B
0, C 0; 4/3/3 before); Deformed kills 0 before and 0 after the first tank
death (14 in 10 pulls); a tank within 9 yd of one on another unit 9 times in 7
pulls (95 in 26); spans on a tank not holding `ldw.kite` 0 (41); platform
hops 12 of 338 (100 of 471); casts while kiting 2 (5); charges 0; on a
non-tank 25 times, back on a tank in 22; kite spot not found 4. 25N: FAIL 0;
within 9 yd 9 in 4 pulls (14 in 9); not holding 1; hops 1 of 63 (25 of 71);
casts while kiting 1; on a non-tank 12, back in 11; spot not found 1.

**Picked.** The user's decisions 212, 213, 214 and the never-built 57, with
the agreed polish, each against what the traces show:

1. Push (decision 62, `TrackFight` in `DeathwhisperTick.cpp`): 25H FAIL 26.
   The hold began with 1-10 adds up (median about 7); its 25 s cap ran out
   with 4-10 still up in most pulls; the wave died a median 48 s after the
   hold began (5-113 s, within 45 s in 13 of 30), and her melee killed 34
   within 30 s of the break, 31 of them ranged, before the pickup tank
   arrived.
2. Capped melee kept swinging: the cap moves only the resolver's pick, and an
   auto attack already running stays on (boss doc known gap). In 36 of 156
   cap spans over the first 8 25H pulls the melee kept its swing on the
   capped fanatic 3 s or more, its `icc lady deathwhisper target` rows FAILED.
3. Fanatics never stunned: 0 stuns on held Cult Fanatics over 19,881 s held
   at 25H (4,446 s at 25N); Cult Fanatic melee killed 76 at 25H.
4. Decision 57: `IncomingFor` (`DeathwhisperDefensives.cpp`) opened windows
   only for a Deformed in melee, a Frostbolt and 35%.
5. Mana: the log's 6.4M was wrong; 25H holds 18.2M (13.99M x 1.3).

**Fixes.**

1. Front stand (212): `LdwDoorStand` sends all three phase 1 tanks to
   `LDW_FROST_TRAP_SPOT` (`ldw.door` `front`); the corners stay only as kite
   anchors (`LDW_KITE_ANCHORS`, the spare taking the nearer).
2. Area cap (212): `LdwCappedAddNear` holds area damage from 100% of the
   tank's threat in the fanatic's melee reach, 120% outside.
3. Stun rotation (213): `DeathwhisperStuns.{h,cpp}`, `ldw.stun`, node at
   `ACTION_RAID + 3.9`.
4. Side Misdirection (214): `UpdateSideMisdirects` in `DeathwhisperTanks.cpp`,
   `ldw.mdside`, `ldw.target` `misdirect`; at 25 the lowest-guid hunter stays
   the entrance reserve.
5. Hand of Salvation (214): `DeathwhisperSalvation.{h,cpp}`, `ldw.salv`,
   `ACTION_RAID + 4.4`.
6. Fanatic window from 60% (57) in `IncomingFor`, with the human tank call.
7. Spare share: `LdwUpdateFanaticShare`, `ldw.share`, read by `TankPick`.
8. Heal first: `LdwHealFirst` (`DeathwhisperHealers.cpp`), `ACTION_RAID + 3.2`.
9. Cap swap: `IccLadyDeathwhisperCapSwapAction`, `ACTION_RAID + 7.2`,
   `ldw.capswap`.
10. Push: holds while an add is up or `LdwPickupCandidate` stands over 12 yd
    from her, capped at one wave interval (45 s heroic, 60 s normal).
11. Reader: `--control`; the corner guide line reads the phase 1 stand; `held
    until` names `ldw.role`; tested.

Shared code touched: none, all in the boss folder and its reader.

**Review.** The pickup reach went from 10 to 12 yd: the front stand is 8.7 yd
from her and a tank counts as arrived 2 yd off it (one `72e8bfe59` 25H spare
idled at 9.7 yd), so 10 could hold the push to its cap with no add up. A
Deformed in melee keeps the physical-only defensives under 60% (the fanatic
window had let Anti-Magic Shell go first against it). Hand of Salvation also
goes to a player's capped dealer.

**Next window should show** (per composition A/B/C): `--control` held Cult
Fanatics stunned a third or more of their held time (0%) with most stun duties
cast; side Misdirection duties cast and entrance adds still Misdirected
(`--adds`); Hands of Salvation landing on capped dealers; `ldw.capswap` swaps
where 36 of 156 spans held; Cult Fanatic melee deaths 25H well under 76
(25N under 9); `--guide` stand line passing at the front stand, Frost Trap
still passing; push FAIL 25H well under 26 and her melee deaths within 30 s of
the break under 34, with the 25H break not past a median of about 4:10 and
berserk wipes not above 14; area damage held for Mind and dominated deaths not
worse from the retuned cap; R17's kite figures held with the stack in front of
her (platform hops near 12 of 338); 25N done rule met with the break near
2:56.

**Not picked**, not root-caused this round: 25H berserk (14 wipes, phase 2
damage); reanimated 25H 13; dominated 25H 13, 25N 5 (splash); Blast 25H 11;
Bolts 25N 6 (all design B); two tanks share her 25N 5.

## Round 19 (on `490b0daf0`)

**Read.** `w155-lady-deathwhisper-25n-job3.md`,
`w155-lady-deathwhisper-25h-job4.md`: 30 traces each; `--guide` and
`--control` over all 60; scratch scripts for damage on dominated players by
spell, casts and holds near a victim, the push hold's caps and leaks, shades
and Divine Sacrifice timing, stun casts and their action results.

**Deaths.** 25N: 30 kills, 0-2 deaths: Cult Fanatic melee 6 in 6 pulls,
Consecration 3, Starfall 3. 25H: in State.

**Stop rules.** 25N meets the done rule (A 10, B 10, C 10), `--guide` fails in
17 of 30. 25H clean 6/7/4. Nothing was picked three rounds running.

**Verdict on R18**, per design A/B/C. 25H: kills 16 to 25, clean 3/4/5 to
6/7/4, berserk wipes 14 to 5; Cult Fanatic melee 76 to 43, her melee 178 to
75. Front stand: holds, stand line 3/0/0. Stuns: cast (25H 214 of 549, 262 of
489, 310 of 629 duties; 25N 99/178, 125/191, 95/156) but held fanatics
stunned a median 15.5/20/17.5% at 25H, 26/29/25.5% at 25N. Side Misdirection
35/39, 39/40, 37/42; Salvation 97/110, 127/150, 140/148. Push: 5/2/6 (9/8/9).
Divine Sacrifice 2/3/3 (1/0/3). 25N: done rule held, dominated 1/4/5 (0/2/3).

**Picked.**

1. Dominated deaths (`IccLadyDeathwhisperMultiplier`,
   `DeathwhisperMultipliers.cpp`). Raid damage on dominated players at 25H:
   Consecration 15%, Starfall 12%, Explosive Trap 10%, Hammer of the Righteous
   9%, Magma Totem 7%, Death and Decay 5%, Living Bomb 5%. Two holes: (a) any
   Cyclone lifted the hold, though the area outlives it: within 15 yd of a
   Cycloned victim during dominations bots cast Consecration 116 times, Seed
   95, Death and Decay 69, Volley 36, Explosive Trap 22; (b) Starfall, Hammer
   of the Righteous, Avenger's Shield and Living Bomb carry no area tag: 0
   vetoes while they went off near a free victim 505 times (260, 115, 86, 44).
2. Stuns (`ReadyStun`, `DeathwhisperStuns.cpp`): the reader's stunned share
   was 0 by construction (creature auras are never traced); off the casts,
   45 of 47 stuns on a swinging fanatic held its swing 3 s. Rogue stun casts
   at 25H failed 420 times against 104 (25N 56/11), druids 152/235: Kidney
   Shot and Maim need combo points on that fanatic.
3. Divine Sacrifice (`LdwBlastCoverDue`): casts landed 283-801 ms after the
   blast (icch24, icch19, icch21), on a shade the core had stunned for its
   despawn.
4. Phase 1 stand: the r18 answer gives the side stands.

**Fixes.**

1. Splash hold: `LdwSplashVictims` (`DeathwhisperDominateMind.cpp`) returns
   each victim with its Cyclone time left; the multiplier holds a Cycloned
   victim unless the Cyclone outlasts cast time plus `AreaLastsMs` (channel,
   persistent area, summon, periodic aura) plus 0.5 s; Starfall, Hammer of the
   Righteous, Avenger's Shield and Living Bomb counted by name, Starfall's
   reach 35 yd.
2. `ReadyStun` skips a finisher with no combo points on the fanatic.
3. `LdwBlastCoverDue` and the shade hazard skip a stunned shade.
4. `LDW_FRONT_SIDE_STANDS`: `LdwDoorStand` sends `low` and `high` to the side
   stands (`ldw.door` `front low`, `front high`), the spare stays `front`;
   `LDW_PICKUP_REACH` 12 to 13 yd, as a side stand is 10.2 yd from her and a
   two-tank raid's pickup tank stands there.
5. Reader: `--control` models stuns from the casts (duration, diminishing
   returns, cut at the next swing); the stand line knows the side stands;
   tested.

Shared code touched: none.

**Next window should show** (A/B/C): `--guide` dominated deaths 25H under 14
(3/8/3), 25N under 10 (1/4/5), with Consecration, Starfall, Explosive Trap
and Hammer of the Righteous damage on dominated players down and the 25H
break not past a median of about 3:20 (25N 2:43); stand line passing at
`front low`/`front high`, Cult Fanatic melee 25H at most 43, push FAIL not
above 13; rogue and druid stun FAILED rows near 0 and the stunned share up
from 15-20% (25H) and 25-29% (25N); Divine Sacrifice under 8 (2/3/3); 25N
done rule held.

**Not picked:** 25H berserk (5 wipes, design C); the push hold's 7 caps
(slow waves) and 6 leaks (area cast from over 12 yd, DoTs, pets), next to
root-cause; reanimated 25H 9; shades and Blast 25H 4 each; next door's add
tank 3; 25N Bolts 3, two tanks share her 3; kills by dominated players (59 at
25H before the berserk), the CC chain.

**Review.** Over the 25H window's 3,730 area hits on dominated players, the
two holes account for about a fifth (casts near a Cycloned victim, the named
four). About two thirds came from areas laid before the Mind landed, outside
every hold (Consecration 604 of 764 ticks, Death and Decay 409 of 519, Magma
Totem 413 of 496), and Wandering Plague procs 342: dominated deaths may fall
less than expected above. A lasting area held for its life ahead of the due
window is next to root-cause and weigh against tank threat.

## Round 20 (on `50b75b0cb`)

**Read.** `w156-lady-deathwhisper-25n-job13.md`,
`w156-lady-deathwhisper-25h-job14.md`: 30 traces each; `--guide` over all 60;
scratch scripts for the push hold's drain by time in the hold and by who was on
her, push starts against the next wave, each shade's distance to its victim
after the unroot, and the new `--barrier`, `--shades` and `--kite` views as
baselines.

**Deaths.** 25N: 30 kills, Cult Fanatic melee 5. 25H: in State.

**Stop rules.** 25N meets the done rule (A 10, B 10, C 10), `--guide` fails in
16 of 30. 25H clean 8/7/7. Nothing was picked three rounds running (the push
in R18 and R20).

**Verdict on R19**, per design A/B/C. 25H: kills 25 to 28, clean 6/7/4 to
8/7/7, berserk wipes 5 to 1. Splash hold: dominated deaths 25H 3/8/3 to 2/5/0,
25N 1/4/5 to 0/3/2: works, halved. Spent-shade skip: Divine Sacrifice 2/3/3 to
1/1/0: works. Side stands: stand line 3/0/0 to 0/0/0: works. Combo points:
stunned share 25H 15.5/20/17.5% to 14.8/21.6/19.5%, 25N 26/29/25.5% to
27.3/27.2/28.6%: no gain. Pickup reach 13 yd: pickup 1 (1). Cult Fanatic melee
deaths rose 43 to 57.

**Picked.**

1. Push (25H 13, 25N 2). In the 13 25H: 4 pushes began within about 5 s of
   the next wave (icch15, 19, 26, 27; waves at 2:22, 3:07, 3:52), which spawned
   mid-push; 3 holds ran out at the 45 s cap with the 3:07 wave alive (icch1,
   4, 8); 6 leaked. Her mana fell 0.31%/s in a hold's first 5 s, 0.15 at 5-10,
   0.09 at 10-15, then 0.03-0.06 (DoTs, spells in flight); melee swinging within
   7 yd took it to 0.36-0.47%/s against 0.12 with none, pets on her to
   0.23-0.39 (icch25 many melee, icch11 a bear on her 77% of the hold, icch21
   pets 45%). Under the hold `LdwTarget` returns none, so the targeting rule's
   predicate let dps and tank assist pick her, and nothing stopped a running
   swing or pet.
2. Decision 262: 242 of 2041 25H shades' victims (42 of 381 25N) carried the
   volley slow at the unroot; shades 25H 1, 25N 1.
3. Decision 263: Deformed kite 25H 2; on `50b75b0cb` 25H the Deformed took 62
   snares (Mind Flay 43, Frostbolt 19) and 2 stuns, none on a duty.

**Fixes.**

1. Push (`DeathwhisperTick.cpp` `TrackFight`, `DeathwhisperBrake.cpp`,
   `DeathwhisperDefinition.cpp`, `DeathwhisperMultipliers.cpp`):
   - wave lead: `CountWave` stamps each wave's start; from 5% mana the hold also
     runs while the next wave (start plus 45/60 s, up to 3 s late) is due
     before mana / `LDW_PUSH_RATE_PCT` (0.5%/s) plus `LDW_PUSH_MARGIN_MS` (2 s),
     `ldw.pushwave`;
   - cap anchor: one wave interval from the later of the hold's start and the
     latest wave's, on while the wave lead holds (review: else the hold dropped
     for a scan when the next wave spawned a moment past the interval), at most
     `LDW_PUSH_CAP_WAVES` (2) from the hold's start;
   - stop: `icc lady deathwhisper push stop` (`ACTION_RAID + 7.1`) stops a bot's
     swing, shot, wand or channel on her and sends its pets to its pick, else
     stops them (`ldw.pushstop`); the targeting rule holds through the hold;
     the brake zeroes `pet attack` on her.
2. Decision 262 (`Jobs/DeathwhisperShadeEscape.cpp`): `ldw.free`, every 100 ms,
   1.5 s timeout: Hand of Freedom, Cleanse, Dispel Magic, the victim itself
   first, then non-tanks, spell order, nearest (`ACTION_EMERGENCY + 6.5`).
   `ldw.escape` (`ACTION_EMERGENCY + 7`): a non-tank within `LDW_ESCAPE_REACH`
   9 yd of its unrooted shade casts Divine Shield, Ice Block, Feign Death or
   Vanish; the tick cancels that Ice Block once no live shade has the mage.
   Review: while rooted 1342 of 2041 25H shades on `50b75b0cb` stood within
   9 yd of their victims (247 paladins' and mages'), so Divine Shield and Ice
   Block on a rooted shade would have spent each on its first shade.
3. Decision 263: `ldw.snare` (`DeathwhisperKite.cpp`), every 200 ms, 2 s
   timeout: Concussive Shot, Curse of Exhaustion, Frost Shock, Mind Flay,
   Frostbolt, a ranged non-healer under 80% of the kiter's threat on it
   (`ACTION_RAID + 3.8`). The stun rotation (`DeathwhisperStuns.cpp`) takes a
   held Deformed, its kiter included.
4. Reader: `--barrier` push holds, `--shades` freedom and escapes, `--kite`
   snares and stuns; tested.

Shared code touched: none.

**Retunes and back-outs.**

- Wave lead (0.5%/s plus 2 s), cap anchor, two-interval cap: back out if the
  25H median break passes 3:30 (3:08), more than 2 of 30 25H pulls meet her
  berserk (1), or 25N loses the done rule.
- Escape reach 9 yd: shrink if escapes fire on more than 5% of 25H shades
  (about 100 of 2041); widen if 25H blasts stay at 8 or more.

**Next window should show** (A/B/C): push FAIL 25H under 13 (5/4/4), 25N
under 2 (1/0/1), `ldw.pushstop` notes in holds and a hold drain past 5 s under
0.1%/s; `ldw.free` duties cast, volley-slowed victims at the unroot under 242
of 2041 (25H) and 42 of 381 (25N); `ldw.escape` mostly with no blast after;
25H blasts under 8, shades FAIL at most 1; `ldw.snare` duties cast, Deformed
kite FAIL at most 2 (1/0/1); 25N done rule held.

**Not picked:** dominated deaths (areas laid before the Mind lands, about two
thirds of R19's hits); Cult Fanatic melee 43 to 57 (not root-caused);
reanimated 25H 5 (decision 268 keeps the orders); next door's add tank 4;
Frost Trap 3; 25N two tanks share her 4, Bolts 4.

## Round 21 (on `7f46b4b07`)

**Read.** `w159-lady-deathwhisper-25n-job11.md`,
`w159-lady-deathwhisper-25h-job12.md`: 30 traces each; `--guide`, `--barrier`,
`--control` over all 60; scratch scripts for R18's cap with R20's stop replayed
on these traces, the damage on each dominated death, each blast victim's
escapes, the Blast and Bolt kick coverage, and her victim spans in 25N phase 2.

**Deaths.** 25N: 30 kills, Cult Fanatic melee 8, her melee 2. 25H: in State.

**Stop rules.** 25N meets the done rule (A 10, B 10, C 10), `--guide` fails in
10 of 30. 25H clean 5/6/7. The push was picked in R18 and R20 and its FAIL
fell each time (26, 13, 8); R21's change is R20's back-out, not a new pick.
Dominated deaths were picked in R12 and R19, falling 14 to 7 to 5 (25H): R21
is their third pick, so a FAIL next window makes them stuck.

**Verdict on R20**, per design A/B/C. Push: 25H FAIL 5/4/4 to 2/2/4, 25N 1/0/1
to 0/0/0, with `ldw.pushstop` notes in the holds; but the 25H median break went
3:08 to 3:46 and berserk wipes 1 to 4 (B 3, C 1): its back-out condition (over
2 wipes, past 3:30) is met, backed out below. iccn13 broke at 5:03 after 3
holds of 120.8 s: the hold restarts after each clear. Decision 262: works
(numbers in State); `ldw.escape` fired 3 times (Feign Death 1, Vanish 2); 25H
blasts 15 (1 death), 25N 0; shades 25H 2/0/0 (icch16 3 blasts, icch4 2).
Decision 263: kite 25H 1/0/1 to 0/0/0, no Deformed kill; snares 62 duties, 61
cast; stuns on the Deformed 18 Hammers of Justice in 25H, about 11 (Hammer,
Bash) in 25N.

**Picked.**

1. The push back-out. Replaying R18's 45/60 s cap with R20's stop on these
   traces, the holds end at the clear (2:54-3:06) or the cap (3:17-3:55), a
   break near 3:05-3:10; but R18 restarts the hold once the adds clear, and
   with the stop a wave spawning in the drain would hold again in about 14 of
   30 25H pulls (iccn13 shows it).
2. Dominated deaths, 25H 5, 25N 2. The killing damage per pull: Blade Flurry
   (icch1 A, icch9 C, icch25 A), Magma Totem (another shaman's in icch8 B and
   iccn26 B, the victim's own in icch9 and icch25), Consecration laid before
   the Mind (icch8, icch25, iccn26, iccn13), Wandering Plague, Explosive Trap
   (icch10 A at 0:36, iccn13 A), Revenge and Maul (iccn26), the victim's own
   fire elemental (iccn13). Blind broke on that damage in icch8. Blade Flurry
   and a running Magma Totem pass every hold: neither is a new cast.
3. Two tanks share her, 25N 5 (iccn10, 13, 20, 21, 30). `LdwSwapTaunt`
   returned early when she was on the add tank under 3 Touch stacks, and its
   takers needed 0 stacks: she stayed on the add tank 20 s in iccn20
   (2:47-3:07) and 16 s in iccn30 (3:20-3:36) with its adds still up.
4. Decision 273, the user's answer to R20's question 1.

**Fixes.**

1. Push (`State/DeathwhisperTick.cpp` `TrackFight`, `DeathwhisperState.h`,
   `Jobs/DeathwhisperCommon.h`): wave lead, `ldw.pushwave`, the wave start
   stamp, the cap anchor and the two-interval cap removed; from 5% mana with
   an add up or the pickup tank over 13 yd, one hold of at most 45/60 s from
   its start, and `pushDone` keeps it off for the rest of the pull once the
   adds clear. The push stop (`ACTION_RAID + 7.1`) and the targeting hold
   stay.
2. Splash stop (`Jobs/DeathwhisperDominateMind.cpp` `LdwSplashStopDue`,
   `LdwStopSplash`; trigger and action in `Classes/`, `ACTION_RAID + 7.15`):
   an undominated bot within 8 yd of a dominated player with at most 1 s of
   Cyclone left cancels Blade Flurry; a shaman whose own Magma Totem stands
   within 10.5 yd of one despawns it; each writes `ldw.splashstop`. The splash
   hold already keeps either from being recast near a victim or in the due
   window: the shared area list (`RaidSplash.cpp`) names both.
3. Swap taunt (`Jobs/DeathwhisperTanks.cpp` `LdwSwapTaunt`): off the add tank
   at any stack count, by a tank under 3 stacks; off a tank at 3 stacks by one
   free of stacks; off a non-tank by any; fewest stacks first, then lowest
   guid; the add tank never takes.
4. Decision 273 (`Jobs/DeathwhisperStuns.cpp`, the stun and target nodes in
   `Classes/`): Shadowfury and Intimidation join the rotation for a Deformed
   Fanatic only; a ranged non-healer may take that duty. Intimidation needs the hunter's pet in melee reach of the add, its
   24394 stun landing, and sends the pet onto it before the cast; the target
   node leaves a pet carrying Intimidation on a Deformed there, since the stun
   procs on the pet's next hit, whatever its victim. Shadowfury waits while her
   Dominate Mind is due or a victim with at most 0.5 s of Cyclone stands within
   15 yd of the add. A bot on a snare duty takes no stun duty.
5. Reader: `--barrier` prints the `ldw.pushwave` share only where written;
   `--cc` counts `ldw.splashstop`; `--control` and `--kite` credit a
   Shadowfury or Intimidation (logged without the add) to its caster's
   `ldw.stun` add, and `--control` counts a stun duty done on a Deformed too;
   tested.

Shared code touched: none.

**Retunes and back-outs.**

- One hold per pull at 45/60 s: back out to a hold after each clear if 25H push
  FAIL rises above 13 (R18's level) while the median break stays under 3:15.
  Back out the whole hold if the 25H median break passes 3:30, more than 2 of
  30 25H pulls meet her berserk, or 25N loses the done rule.
- Splash stop reach 8 yd (Blade Flurry) and 10.5 yd (Magma Totem): widen by
  2 yd if either still hits a dominated player who dies; drop it if 25H
  dominated deaths rise above 7.
- Escape reach 9 yd kept, although 25H blasts were 15 (rule: widen at 8 or
  more): 14 of the 15 blast victims had no escape spell (druid tanks 3, frost
  death knights 3, shadow priests 2, warlocks 2, two shamans, a restoration
  and a cat druid; the 15th a rogue), so a wider reach changes nothing.

**Next window should show** (A/B/C): 25H median break 3:05-3:15, at most 2
berserk wipes, push FAIL at most 13 and `ldw.push` holding once per pull;
`ldw.splashstop` notes in 25H, no dominated death to Blade Flurry or another
bot's Magma Totem, dominated FAIL under 5 (3/1/1) and 25N under 2; 25N two
tanks share her under 5 (2/1/2), aim 0; Shadowfury and Intimidation casts on
the Deformed under `ldw.stun` in `--kite`; 25N done rule held.

**Not picked:** Deathchill Blast 25H 4 and Bolts 25N 3 (no kicker in reach;
question 1); Cult Fanatic melee 59 (not root-caused); next door's add tank 3;
takeover cooldowns 3; reanimated 2 (decision 268); Vampiric Might 1; Divine
Sacrifice 1; dominated deaths to Consecration, Wandering Plague and traps laid
before the Mind (no hold reaches them).

## Round 22 (on `8a026e2a0`)

**Read.** `w161-lady-deathwhisper-25n-job1.md`,
`w161-lady-deathwhisper-25h-job2.md`: 30 traces each; `--guide` over all 60;
scratch scripts for each Deathchill Blast with its adherent's last shroud and
the nearest physical kicker, each break with its push hold, her victim spans
after the break with the non-tank deaths to her melee, the damage on each
dominated death, and the stunned shares.

**Deaths.** 25N: 30 kills, median 4:14, Cult Fanatic melee 4, Wandering Plague
2, the rest single. 25H: in State.

**Stop rules.** 25N meets the done rule (A 10, B 10, C 10), `--guide` fails in
12 of 30. 25H clean 8/5/5. Dominated deaths had their third pick in R21 and
still fail (25H 7, 25N 7): stuck, not picked, question 1. The push was picked
in R18 and R20 (R21 was R20's back-out): not picked.

**Verdict on R21**, per design A/B/C.

- One push hold per pull: 25H median break 3:08 (2:47-4:31), in R21's 3:05-3:15
  aim; push FAIL 2/2/4 to 1/3/6, 25N 0/0/0 to 1/0/0 (iccn13, 27.4 s held, 2
  adds up). Berserk wipes 1 to 4, all C: icch9 21% left (break 3:26 after 45 s
  held), icch12 43% (3:10, 13.2 s), icch15 7% (3:09, 4.7 s), icch24 21% (4:31,
  45 s). Its back-out count is met; kept, question 2.
- Splash stop: 211 `ldw.splashstop` notes (Magma Totem 191, Blade Flurry 20),
  no dominated death to either; dominated FAIL 25H 3/1/1 to 2/4/1, 25N 1/1/0
  to 2/4/1, to what no stop reaches (question 1).
- Swap taunt off the add tank: 25N two tanks share her 2/1/2 to 0/1/0 (iccn29,
  12% on the add tank). Works.
- Decision 273: 19 Shadowfuries and no Intimidation on the Deformed over 25H,
  11 Hammers of Justice; kite 0 at both sizes, no Deformed kill.

**Picked.**

1. Decision 284, the user's answer to R21's question 1: icch24 C lost a Blast
   cast 3.7 s after its adherent shrouded, the nearest physical kicker 15 yd
   off.
2. Her melee right after the break: 28 deaths within 15 s of it in 17 of 30
   25H pulls, 2-4 in 7 (icch3, 9, 10, 15, 18, 24, 26), three of the 4 berserk
   wipes among those 7. The break wipes all threat; the brake holds a dealer
   at 90% of the top tank's threat only while some tank has any, so nothing
   held the dealers on her while the pickup tank closed in, and she turned on
   them.

**Fixes.**

1. Shroud kicker (`Jobs/DeathwhisperInterrupts.cpp` `UpdateShroudKicks`,
   `LdwShroudKickDuty`; `State/DeathwhisperState.h` `shroudKick`;
   `Jobs/DeathwhisperTargets.cpp` `ResolveTarget`;
   `Jobs/DeathwhisperStuns.cpp`): every difficulty, each live Empowered
   Adherent with Shroud of the Occult goes to the nearest free bot rogue or
   warrior (no tank, Kick, Pummel or Shield Bash castable in its form and
   gear, no other duty, no shade near), `ldw.shroudkick`. It targets the
   adherent (`ldw.target` `shroud`, ahead of its spot), which walks it into
   reach, takes that adherent's Blast kick first and no other kick, Frostbolt
   slot or stun; kept while the adherent stays shrouded or casts the Blast.
2. Open hold (`State/DeathwhisperTick.cpp` `TrackFight`, `ldw.open`;
   `Jobs/DeathwhisperBrake.cpp` `LdwOpenHeld`; `Jobs/DeathwhisperTargets.cpp`
   `DpsPick`; `DeathwhisperDefinition.cpp` `LdwOwnsTargeting`;
   `Classes/DeathwhisperMultipliers.cpp`): phase 2, every difficulty, while she
   is on no tank and a tank lives undominated, up to `LDW_OPEN_HOLD_MS` (10 s)
   from the break or from her leaving a tank: the brake holds every bot dealer
   on her, the push stop ends swings and pets on her (`ldw.openstop`), and a
   dealer with no add to take reads `open`.
3. Reader: `--kicks` lists each Deathchill Blast with its adherent's last
   shroud, the kick and the `ldw.shroudkick` holder's yards; `--pickup` the
   `ldw.open` holds and `ldw.openstop` notes; tested.

Shared code touched: none.

**Retunes and back-outs.**

- Open hold 10 s: shorten to 5 s if 25H berserk wipes rise above 4 or the
  median 25H pull passes 8:15 (8:00); drop it if 25N loses the done rule.
  Lengthen to 15 s if her melee still kills over 14 within 15 s of the break
  with `ldw.open` ending before a tank takes her.
- One push hold kept past its back-out count (question 2); drop it if the 25H
  median break passes 3:30 or 25N loses the done rule.

**Next window should show** (A/B/C): `ldw.shroudkick` duties on shrouded
Empowered Adherents in 25H, Blast FAIL under 3 (0/0/3), no shrouded Blast lost
with a kicker on duty; `ldw.open` at each break with `ldw.openstop` notes, her
melee deaths within 15 s of the break well under 28 (17 pulls), berserk wipes
under 4, 25H clean above 8/5/5; push FAIL at most 10; 25N done rule held.

**Not picked:** push 25H 10 (5-7 adds up at the break in 9: a wave spawning
after the hold ended, or the 45 s cap); dominated deaths (stuck, question 1);
next door's add tank 25H 5; reanimated 25H 4, 25N 2 (decision 268); shades 25H
3; Bolts 25H 2, 25N 2; Frost Trap 2; 25N takeover cooldowns 2; pickup 1
(icch10 32.6 s); Vampiric Might 1; Divine Sacrifice 1; Cult Fanatic melee 43
(not root-caused); unshrouded Blasts lost to a duty dropped out of reach
(icch21, Known gaps).

## Round 23 (on `ba5375e96`)

**Read.** `w163-lady-deathwhisper-25n-job7.md`,
`w163-lady-deathwhisper-25h-job8.md`: 30 traces each; `--guide` and
`--summary` over all 60; scratch scripts, against `8a026e2a0`'s 60, for her
victim spans off a tank and the deaths in them, her turns from a tank onto a
dealer with the victim's `ldw.brake`, the pickup tank's damage in its first
6 s, the non-tank deaths to Cult Fanatics by phase, pick and first tank hold,
the dealer deaths before her berserk by phase and blow, and each wipe's push
and open holds.

**Deaths.** 25N: 30 kills at 3:39-4:36, median 4:14; Cult Fanatic melee 8,
her melee 2, the rest single. 25H: in State.

**Stop rules.** 25N meets the done rule (A 10, B 10, C 10), `--guide` fails in
8 of 30. 25H clean 4/5/3. Dominated deaths, stuck since R21, still fail (25H
3, 25N 4): not picked, question 1. Her melee was picked in R4 and R22; this is
its third pick, so a next window still showing it makes it stuck. The push was
picked in R18 and R20 (R21 its back-out): not picked.

**Verdict on R22**, per design A/B/C.

- Open hold 10 s: `ldw.open` held at every 25H break, with `ldw.openstop`
  notes. Her spans from the break 19 to 12, her melee deaths in them 12 to 8;
  within 15 s of the break 27 (28). But 39 died in the 25 spans off a tank she
  was on under 6 s (36 in 24): she turned from a tank onto a dealer 30 times
  (25), 23 within 6 s of landing, the victim's `ldw.brake` already 1 in 17
  (DoTs, spells in flight, bursts released once a tank engaged). The pickup
  tank deals a median 1.5-2.3k a second in its first 6 s, and the hold ended
  as she landed. Berserk wipes 4 to 6 (3/0/3), median pull 8:00 to 8:24: its
  shorten back-out is met. Its lengthen back-out is not: 8 of the 27 deaths
  came while she was on no tank.
- Cult Fanatic deaths rose with it: melee 43 to 66, never-held fanatics' kills
  before the first tank death 25 to 47, dealers held off her taking fanatics
  no tank held yet.
- Shroud kicker: no shrouded Blast landed; Blast FAIL 25H 0/0/3 to 0/0/1
  (icch24, unshrouded, no kicker in reach), 25N 0/0/0 to 0/0/3 (iccn3,
  iccn12, iccn30, all unshrouded, no shroud duty near). Works; the losses are
  the Known gaps' dropped duty.
- Push hold kept: median break 3:08 (2:50-4:05), FAIL 25H 1/3/6 to 2/2/5, 25N
  1 (1); question 2.

**Picked.**

1. Her melee on dealers within seconds of landing on a tank: 39 25H deaths in
   25 spans, plus R22's back-out to 5 s.
2. Cult Fanatics killing non-tanks before any tank held them: 47 25H deaths
   (25), casters on their kill order's fanatics in phase 2 (mage 17, warlock
   16, shaman 8 of all phase 2 non-tank deaths to fanatics), melee in phase 1.
   The fanatic cap measures a dealer against the holding tank's threat, so a
   fanatic no tank holds has none: the zero-threat gap R22 found on her. A tank
   first held a Cult Fanatic a median 3.4 s after its first sighting, 90%
   within 10 s.

**Fixes.**

1. Open hold 5 s and settle (`Jobs/DeathwhisperCommon.h` `LDW_OPEN_HOLD_MS`
   5000, `LDW_OPEN_SETTLE_MS` 3000; `State/DeathwhisperState.h` `settling`,
   `tankUp`; `State/DeathwhisperTick.cpp` `TrackFight`): while a tank lives
   undominated, `ldw.open` holds up to 5 s with her on no tank and her first
   3 s on a tank she reached from no tank or the barrier.
2. Fresh hold (`LDW_FRESH_HOLD_MS` 10000; state `addsSeen` keeps first-seen
   ms, `addsHeld` filled in `Scan`; `Jobs/DeathwhisperBrake.cpp`
   `LdwFreshFanatic`; `Jobs/DeathwhisperTargets.cpp` `DpsPick`,
   `LdwSwingCapped`; `Classes/DeathwhisperMultipliers.cpp` brake multiplier):
   every difficulty, while a tank other than hers lives undominated, a damage
   dealer skips a Cult Fanatic no tank has held at a scan, for up to 10 s from
   its first sighting (`ldw.fresh`); damage aimed at it holds and a melee swing
   on it leaves, as under the cap. A hunter whose Misdirection duty is on it
   still shoots it (review fix: the hold had blocked the shot that fires the
   entrance Misdirection).
3. Reader: `--pickup` names the tank she came off with her time on it and
   counts the spans off a tank she was on under 6 s; `--brake` adds
   `ldw.fresh`; tested.

Shared code touched: none.

**Retunes and back-outs.**

- Open hold 5 s (R22's back-out). Settle 3 s: lengthen to 5 s if 25H spans off
  a tank she was on under 6 s stay at 15 or more (25); drop it if berserk wipes
  rise above 6 or the median 25H pull passes 8:24 with those spans and their
  deaths (39) not falling; drop the hold if 25N loses the done rule.
- Fresh hold 10 s: drop it if 25H non-tank deaths to never-held Cult Fanatics
  stay at 35 or more (47) or 25N loses the done rule; shorten to 5 s if
  berserk wipes rise above 6 or push FAIL above 9.
- Push hold kept (median break 3:08, under 3:30; question 2).

**Next window should show** (A/B/C): `ldw.open` 1 for 3 s after each landing
from no tank; 25H spans off a tank she was on under 6 s well under 25 and
their deaths well under 39; `ldw.fresh` holds in `--brake`; 25H never-held
Cult Fanatic deaths well under 47 and Cult Fanatic melee under 66; berserk
wipes at most 4, median 25H pull at most 8:15, clean above 4/5/3; push FAIL at
most 9; 25N done rule held.

**Not picked:** push 25H 9 (question 2); dominated deaths (stuck, question 1);
next door's add tank 25H 9 (5, not root-caused); reanimated 25H 6 (decision
268); shades 25H 2; Divine Sacrifice 2; Blast 25H 1, 25N 3 (unshrouded, Known
gaps); Bolts, Frost Trap, Aura Mastery, Vampiric Might, takeover, two tanks
share her 25H 1 each; 25N takeover, two tanks, push 1 each; Frostbolt Volley
90 (72 after her berserk).

## Round 24 (on `9aed8c1b4`)

**Read.** The analyst's report on windows 198 (25H, 25N) and 199 (25H), 30
traces each; the video study's plan and phase 1 sheet, its replays `ldw-p1/r9.py`
and scratch copies of them over both windows' 60 25H pulls and 19 10-man ones;
the core's Shadow Cleave, shade and threat redirect code.

**Verdict on R23.** Fresh hold: never-held fanatics killed 18 and 23 non-tanks
(47; drop at 35 or more), works at 25H; 25N 2. Settle: spans off a tank she was
on under 6 s 19 and 20 (25; lengthen at 15 or more), their deaths 17 and 33
(39); berserk wipes 2 and 7 (over 6), push FAIL 13 and 11 (over 9). So the counts
ask for a 5 s settle and a 5 s fresh hold. Neither was changed: this round's 4,
5, 6 and 11 act on the same seconds, and two causes at once could not be told
apart. Judge both again next window by the same limits.

**Picked.** Proposals 1, 3a, 4, 5, 6, 8, 9 and 11 of
[the study](../../../deathwhisper-video-study/deathwhisper-video-study.PLAN.md)
(431), all at every size and difficulty; 1 answers a heroic-only mechanic.

**Fixes.**

1. Bystanders clear a shade's victim only once the shade's root is over
   (`Jobs/DeathwhisperHazards.cpp`); its victim runs from the spawn as before.
2. 3a: ranged over 10.5 yd from her hold fire from 100% of the top tank's threat
   until under 90% (`LDW_FAR_THREAT_*`, `UpdateBrake`); melee, near ranged and
   the fanatic cap keep 90% and 80%.
3. 4: the push hold ends for the next wave (`PushBeatsNextWave` in
   `State/DeathwhisperTick.cpp`, new note `ldw.rush`). Time needed: 0.5 s plus
   her mana at 0.6 of her average drain, and 2 s spare. In the replay a plain
   average drain with 1 s spare won 2 s if adds slowed the drain, this one 7.7 s
   at 0.35, 0.5 and 0.75 of the average, with 4.1 breaks into a fresh wave
   against 7.2. In the rush ranged take her first on normal too.
4. 5: a redirect onto her tank or the pickup tank frees its hunter or rogue from
   the open hold (`LdwRedirectsOntoHerTank`), her before adds when in reach; its
   pet stays held. The tank is taken from the cast, as the core keeps it private,
   and the redirect from its aura, as Vigilance keeps `HasRedirects` true.
5. 6: melee skip an add not yet within 12 yd of a front stand or her, up to 12 s
   after its first sighting (`StillWalkingIn`).
6. 8: on the platform a bot walks back only with its target, for a healer a
   tank, out of reach or sight, or a hunter too near (`WorksFromHere`).
7. 9: bots can see the last cleave: the core calls the cast hook for every
   creature, and 850 cleaves in 30 pulls came 13.9 s or more after the first
   sighting and 9.5 s or more apart. Only a due cone moves a bot (`CleaveDue`); a
   queued cleave counts as due, as it lands up to 11 s after its cast.
8. 11: melee take adherents first in the push hold only; in the rush ranged are
   back on her, so 42's fanatics first holds.
9. Reader: `--backouts`, `ldw.rush` in `--barrier`; tested.

Shared code touched: `Shared/ICCScripts.cpp` registers the new listener
`Jobs/DeathwhisperScripts.cpp`. No new absolute place.

**Back-outs**, per 30 pulls at 25H; now = windows 199/198 (25N). Read with
`--backouts`.

| Change | Back out over | Now |
|---|---|---|
| 1 | 24 blasts, 90 bystander hits or 4 dead | 12/5, 39/4, 1/0 (0) |
| 3a | 8 deaths to her melee from 30 s after the break in kills, or ranged stopped 8% of that time | 4/5, 13.3/14.3% (2.9%) |
| 4 | 5 breaks into a wave under 10 s old, or a median break past 3:10 | 7/6, 3:04/3:09 (0, 2:45) |
| 5 | 17 deaths to her melee in the first 10 s | 22/20 (0) |
| 6 | 1.2 adds alive at the next phase 1 spawn, or tanks dying to fanatics in phase 1 in 2 pulls | 0.38/0.83, 0/0 (0) |
| 8 | ranged damage on her in phase 1 3% down, or more healer walks a pull | 15.5M/16.2M, 22/27 (8.6M, 15) |
| 9 | 13 cleave hits a pull on non-tanks in phase 1 | 9.5/11.1 (2.2) |
| 11 | 24 s median push hold | 20.6/23.5 (0) |

Any of them goes if 25N loses the done rule.

**Next window should show** at 25H: `ldw.rush` in pulls with a late last wave,
breaks into a fresh wave at most 5, median break at most 3:05; redirects in the
open hold mostly used (21 of 49 and 20 of 53, 25N 43 of 53); ranged stopped
under 8%; phase 2 yards about 5,000 down; median pull under 7:50, wipes round
her berserk under 2, clean 8 or more in every design; 25N clean 30.

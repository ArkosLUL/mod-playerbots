# Polish log: Rotface (25N, 25H)

Trace slug `rotface`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-rotface`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4445.7, 3095, 360.39); DC engages him
on the main tank; Precious is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 5 healers (decision 61); 10 2 tanks, 2 healers. Tanks: A prot paladin
holds, blood DK kites; B prot warrior holds, bear kites; C prot paladin holds,
bear kites. Reader `tools/botobs/bosses/rotface.py` (`--summary` is
`--births`, `--kiterdeaths` and `--vilegas`; `--grabs` judges r3, `--tanks` r4,
`--kiterdeaths` and `--spread` r5, `--births` `beside`, `--dodges` `stray` and
carrier dodges r6, `--tanks` `taker` r7, `--guide` the guide round, `--guide`
`merge`, `carrier freedom` and `nitro` r8, `--guide` `sacrifice`, `first cure`,
`healers out` and `carrier freedom` r9; r10's `--guide` leaves out infections
the kill removes, r11's carriers confused by Vile Gas and paladins whose Hand
of Freedom is on cooldown; r13's `--guide` `kiter freedom` and `rf.carrier`
`wade`, `first cure` judged on the nearest snapshot, `carrier freedom`'s slow
ending at merge touch; r14's `kiter freedom` only on `kite` or `wade` duty,
`infected defensive` leaving out infections the kill ends inside the 3 s),
tests in `tools/botobs/tests/test_rotface.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/rotface.md`. Older
rounds: `history/rotface.md`.

## State

**Stuck rule** waived for `first cure` (plan decision 177): rounds go on while
each round's fix holds for its own cause, and stop once one fails. Counted per
mechanic over rounds that changed something for it: `merge` (r8, r10, r13,
still failing icch28 on `347e9b710`) and `carrier freedom` (r9, r10, r11 and
r13 readers, still failing icch14 and icch24) are stuck from r14; nothing
changes for them until question 1 is answered. `infected defensive` has had
r10 and r11, and r14's reader change.

**Fight model.** The main tank holds him at his spawn; the kiter (the other
tank) waits at the ooze spot, picks up each Big Ooze and kites it on the 36 yd
ring from the pickup on, counter-clockwise first, which runs the ooze round the
ring (81 degrees in 12 s, median). Mutated Infection every 14 s (6 s by 6:00)
puts a Little Ooze on its victim once cured, lapsed or dead; it never lands on
his victim, so a tank who lost him can get it. Carriers meet the Big Ooze on
its line to its victim and are cured there, and two Little Oozes merging make a
new Big Ooze. That ooze is born on one of the two carriers and swings at once
at the nearest player, 37-64k at 25H: usually the carrier just cured. A Little
Ooze spawned more than 8 yd from the live Big Ooze trails its owner (median 7-8
s); meeting another on the way, it makes an extra Big Ooze, in the raid after a
lapse there. A Big Ooze moves 4 yd/s, so a kiter that stops for a few seconds
is caught. A flood every 25 s covers a quadrant, 4-5 of the 13 outer slots and
100-115 degrees of the kite ring; the kite (about 160 degrees a flood) outruns
it, so a kiter wades 2-4 times a pull (about 1:15-1:20, 1:33, 3:00), on heroic
slowed under 3.5 yd/s by the stacking slow (26 times in 20 of 30 25H pulls on
`852104884`). A flood's ticks name the high stalker that warned; they centre on
the ground stalker nearest it. The north-west high stalker at 152 degrees warns
in every north-west flood but its flood never ticks. A Big Ooze at 5 stacks
explodes: every player and pet is marked, and everyone dodges off the marks and
waits until the last lands, 6-12 s; infections at about 1:59 and 3:17 land
while marks fly, the first with the 2:00 Slime Spray (5 s channel). 25H adds
Vile Gas every ~20 s: Putricide picks among players more than 14.5 yd from
Rotface while 8 stand there, else anyone; the hit set (8 yd round the victim)
is fixed at the cast and lands 3-4 s later; gas and its carriers' pulses
confuse, slow and root (no mechanic, so no freedom lifts them); a confused
player casts nothing of its own, and a confused main tank loses his hold, so
he swings 46-51k at the next on threat. Divine Sacrifice and Hand of Freedom
share the 1.5 s global cooldown a busy tank or healer paladin is often on; Hand
of Freedom's own is 25 s. Abolish Disease ticks for 12 s and cures a
re-infected player wherever it stands; a low-health Divine Shield, Ice Block
or Cloak of Shadows from a class strategy strips it where it stands. The kill
removes every infection with time left 0-0.5 s before the trace's end record.
The move lock holds a bot's new walk of the same priority behind the one under
way, up to 5 s: 25H carrier re-aims waited a median 3.1 s on `347e9b710`.
What kills 25H raids on `347e9b710`: Big Ooze melee 41 of 86 deaths; Vile Gas
17; his melee 15. At 25N Big Ooze melee, 22 of 31.

**Compositions** (10 pulls per design, five healers at 25) on `347e9b710`,
round 13's Rotface code: 25N all kills, clean A 10, B 10, C 10, 31 deaths (A
11, B 10, C 10); 25H all kills, clean A 8, B 10, C 9, 86 deaths (A 35, B 25,
C 26; icch28 (A) 8, icch4 (A) and icch9 (C) 7). Both sizes meet the done rule.

**Mechanics missed** (decision 131; r14's `--guide`, pulls failing of 10,
A/B/C): 25H first cure 1/1/0, carrier freedom 0/1/1 (4 of 6 slowed carriers
freed), merge 1/0/0; 25N none. Lust, healers out, kite, sacrifice, infected
defensive, kiter freedom (25H 4 of 4 slows freed) and nitro pass every pull at
both sizes.

**Open failures, ranked** (25H deaths over 30 pulls on `347e9b710`, then
`852104884`):

1. Big Ooze melee 41 in 23 pulls (44); 25N 22 in 17 (28). Merge misses 25H 25
   of 476 infections ending while a Big Ooze lived (59 of 498), 25N 8 of 354
   (23 of 355); of 25H's, low cures under 35% 15, lapses 8, a Divine Shield
   purge, a cure. Stuck (question 1).
2. Vile Gas 17 (18): 73174 13, 73020 4.
3. His melee 15 in 10 pulls (27); 25N 8 at 0:01 (DC engages from 27 yd).
4. Explosion 4 (14), Radiating Ooze 4 (16), Mutated Infection 3 (2), Weak
   Radiating Ooze 2 (1), Ooze Flood 0 (3).
5. Carrier freedom, 2 pulls: stuck (question 1).
6. First cure, 2 pulls (r14).
7. Floods the bots never see flooding (Round 12, history): cause unknown.

**Fixes in place:**

- r1-r7, holding (evidence in history): heroic outer-slot holders out of his
  pick range in dodges (`out`) and slot walks (r1, partial); healers and
  ranged back to their own ring, healers outer at 3+ healers (r2); heroic
  melee and his tank dodge inside his pick range (`in`, r2); the merge pair
  shields (`rf.shield`, r2, partial); no debuffs or snare-target taunts on
  other attackers while he is live (r3); the main tank hands the kite back
  (`ElectKiter`, r4); the kiter kites a Big Ooze on it within 15 yd before a
  pickup and its dodges clear its oozes by 11 yd (r5, not in A); heroic
  overflow spots (r5, decision 36); an infected carrier keeps 10 yd off a
  stray (r6, in part); a lone bot tank takes him (`rf.taker`, r7).
- guide: kite from the pickup; first infection cured away from others;
  healers outer at 3+ healers; Heroism 5 s in; Divine Sacrifice
  (`rf.sacrifice`); infected defensive.
- r8: carriers meet a moving Big Ooze on its line to its victim; Nitro Boosts
  for a carrier that can't reach it in time and the kiter in swing reach; Hand
  of Freedom on a slowed carrier (`rf.carrierfreedom`). Holds, partial: merge
  25H 64% to 83% on `f094c7a60`.
- r9: Divine Sacrifice in the cast's last 2.5 s, above the dodge: holds, every
  explosion through `347e9b710` but `852104884`'s wipe.
- r10, holding: priests' Cure Disease first; healers placed before ranged;
  generic party Hand of Freedom blocked; DK runic power kept for Anti-Magic
  Shell or Icebound Fortitude; the first carrier's ring point from its own
  bearing, 13.5 yd clear, cure 12 yd clear (in part, misses then under marks,
  the spray and spacing).
- r11: a walking carrier ignores a mark more than 2.5 s from landing that its
  straight walk leaves before then; the first carrier's ring point latched;
  others' dodges keep 12 yd off it while they can. Holds: no mark
  back-and-forth among misses since `5d8570dba`.
- r13: the first carrier's point within its reach and with a walk clear of
  the spray, unspaced before the fallback; ring walks wait while they cross
  the spray. Holds on `347e9b710`: first cure 25H 106 of 108, 25N 98 of 98, no
  spray back-and-forth left. A carrier above 50% wades a flood to its Big Ooze
  once waiting would lapse it (decision 164): holds, merge 25H 88% to 95%, 25N
  94% to 98%, `wade` rows in nearly every pull, no Ooze Flood death. A
  near-rooted kiter freed anywhere, a non-tank paladin bot walking to 25 yd of
  it from beyond 30 (decision 178): holds, 25H 4 of 4 freed (7 of 26), Big Ooze
  swings on kiters under a flood slow 22 to 5 (25N 6 to 0), median Hand 5.1 to
  1.8 s after the slow.
- r14: a carrier bound for a ring point turns at once to a new point (its own
  walk's booking lowered a step, like Blood-Queen's walk) and stops once its
  cure duty stands; every dodge try with its walk across no hazard keeps 12 yd
  off a first carrier's point before any try without. Untested.

**Tried and rejected:**

- Stepping out of the gas after the cast: the hit set is fixed then (321 of
  327 within 8 yd of the victim hit, almost none beyond).
- Any stand against the opening swing: the Big Ooze is born on a carrier, so
  a carrier is 0-2 yd from it whatever the kiter does (kiter 2-16 yd off on
  icch5's five births on `0f8518b8e`).
- Holding a Big Ooze under 3 stacks at the ooze spot (from the rebuild to r7):
  two thirds of the kiter's swings; the video guide kites at once.
- Carriers aimed at the kited ooze's current spot (to r7): a tail chase at 3
  yd/s that lapsed 16 yd short (Round 8).
- The sheet's fixed back-and-forth kite arc (decision 105): floods wet
  100-115 degrees of the kite ring and move on every 25 s, and a turn back
  past the ooze in the 19.5 yd between the outer ring and the wall put the
  kiter 0.3-6.7 yd from it with its aura at 23-30 yd.
- Curing the first carrier only within 2.5 yd of the ooze spot (guide round to
  r8): marks and the spray held carriers 6-10 yd off it until the infection
  lapsed (Round 9).
- The first carrier's ring point near the ooze spot (r9): its walk across the
  room met the 2:00 spray and the first explosion's marks, and the dodges sent
  it back and forth until it lapsed (Round 10).
- The first carrier's ring point picked again each tick from the bearing it
  walked on (r10): the point swung and sent the walk across the room's centre
  (Round 11).

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; the loop runs without asking; 61, two tanks and five healers at 25,
two and two at 10; 62, the video guide is the main tactic source; 16, the two
players of a merge that makes a new Big Ooze take a physical immunity (own,
else a paladin bot's Hand of Protection, else none); 17 replaced by the guide
round: healers with ranged on the outer ring at 3+ healers on every
difficulty; 22, with 2 healers they stay inside; 36, on heroic a healer or
ranged left without an outer spot takes one about 16.5 yd out in the widest
clear gap; 52, once no tank holds him for 2 s, the other tank takes him and
hands the oozes to a DK or paladin damage dealer; 73, the two rings stay; 105,
the fixed kite arc only if our route is the cause; 106, Hand of Freedom (not
Protection) on a slowed carrier; 114, Nitro Boosts only where the run decides
a death; 131, every mechanic in every pull, so a missed one is fixed even
where the done rule is met; 164, a carrier above 50% health whose infection
would otherwise lapse may wade a flood to merge with a Big Ooze trailing
through it, freed by Hand of Freedom (built r13); 177, the `first cure` stuck
waiver above; 178, the nearest non-tank paladin bot with Hand of Freedom ready
walks to 25 yd of a kiter slowed near to a root, casts and goes back, keyed on
the slow at every difficulty (built r13). Done call: 8 of 10 clean per roster
design at 25N and at 25H, then the 10N and 10H checks; 25N met on every build
from `e01f91cf8` to `347e9b710`; 25H met on `f6aff54e5` (A 9, B 9, C 9),
`5d8570dba` (A 9, B 8, C 10) and `347e9b710` (A 8, B 10, C 9), not on
`f12edcb70` (A 9, B 7, C 9) or `852104884` (A 8, B 7, C 9).

**Open questions:**

Answered: plan decision 191 (Rotface done, no more rounds; closed unbuilt).

1. `merge` and `carrier freedom` are stuck (three changing rounds each, still
   failing a pull). Waive the stuck rule for them as decision 177 did for
   `first cure`? Recommended: yes; both hold at 95%+ and 4 of 6, and each has
   a traced next cause. Merge: carrier re-aims at a moving ooze still wait
   out the move lock (25H carrier re-aims a median 3.1 s; r14 lifts it only
   for ring-point walks), and a carrier's own low-health Divine Shield, Ice
   Block or Cloak of Shadows strips its infection away from the ooze (icch24,
   iccn21, icch22). Carrier freedom: `--guide` counts only Hand of Freedom, so
   icch14's Escape Artist read as unfreed, and a paladin carrier spends its
   Hand on another carrier (icch24).

## Round 14 (build `347e9b710`)

`347e9b710` runs round 13's Rotface code. Read: `w151-rotface-25n-job15.md`,
`w151-rotface-25h-job16.md`; the 60 traces through `--guide` before and after
this round's reader changes; scratch scans: carrier and stand re-aims held by
the move lock, kiter flood slows with the ooze's swings, merge misses by cause,
infected defensive and freedom rows, casts round each failure.

Deaths by mechanic: 25H Big Ooze melee 41 (23 pulls), Vile Gas 17 (73174 13,
73020 4), his melee 15 (10), explosion 4, Radiating Ooze 4, Mutated Infection
3, Weak Radiating Ooze 2; A 35, B 25, C 26; not clean icch28 (A) 8, icch4 (A)
7, icch9 (C) 7. 25N: Big Ooze melee 22 (17 pulls), his melee 8 (at 0:01),
explosion 1; A 11, B 10, C 10; all clean.

**Stop rules:** not polished (`--guide` fails below); the done rule is met at
both sizes. `merge` and `carrier freedom` stuck (State), nothing changed for
them. `first cure` goes on under decision 177: r13's cause, the spray
back-and-forth, is gone.

**Verdict on r13:**

- First cure: pulls failing A/B/C 25N 0/0/1 to 0/0/0 (98 of 98 cured away),
  25H 0/0/2 to 1/1/0 (97 of 100 to 106 of 108). Holds for its cause.
- Kiter freedom (decision 178): 25H 7 of 26 slows freed to 4 of 4; Big Ooze
  swings on kiters under a flood slow 22 to 5 (25N 6 to 0); slow spans under
  3.5 yd/s 58 to 32 on the old count; median Hand 5.1 to 1.8 s. Holds.
- Merge (decision 164): misses 25H 59 of 498 to 25 of 476, 25N 23 of 355 to 8
  of 354; `rf.carrier` `wade` rows in nearly every pull; Ooze Flood deaths 25H
  3 to 0. Holds.

**Failures and causes:**

1. First cure, icch14 (B) Ichoak: its latched point changed at 2:00.378 (the
   spray) and 2:01.458, but each new walk waited behind its own 4.3 s walk
   (`move` `wait`, held by combat 3.5 s), so it walked on to the dropped point
   (4411.11, 3127.95), turned at 2:03.939, kept walking after its cure duty
   opened at 2:04.296, flipped points at 2:05.944 and lapsed 2:11.465. Over
   25H, 885 carrier re-aims waited a median 3.1 s (stands: 4213, 1.8 s). Fix
   (`RotfaceActions.cpp`, `RotfaceCarriers.cpp`, `RotfaceTriggers.cpp`): a
   walk to a ring point lowers its own booking a step to supersede it
   (`WalkTo` `supersede`, `IsRfCarrierSpotBound`); once its cure duty stands
   it stops where it is (`IsRfCarrierCureHeld`, `StopWalk`), the trigger live
   while it holds.
2. First cure, icch22 (A) Ichxat: ranged Ichxap's `out` mark dodge at 2:01.912
   landed 7.5 yd from the latched point (4433.43, 3103.53), since `out` tried
   without the spacing before `in` and `tight` tried with it; the point was
   re-searched to (4411.99, 3125.13), a 4 s walk; it arrived with Ichxaj 8 yd
   off, and at 22% its Cloak of Shadows stripped the infection at 2:09.171.
   Fix (`RotfaceHazards.cpp`): `FindRfDodgeSpot` runs every try whose walk
   crosses no hazard with the spacing before any without; `cross` only in
   the second pass.
3. Kiter freedom, icch9 (C) 4:21.491, reader: the kiter stood on `hold` (its
   own infection, merging) 4:19.103-4:21.865, then the ooze burst. The line
   now judges only `kite` and `wade` duty.
4. Infected defensive, iccn10 (A) Icnkai, reader: infected 4:17.908, removed
   4:18.571 by the kill. The line now leaves those out; `kill_cut` takes only
   removals 0-0.5 s before the end record.
5. Carrier freedom (stuck, unchanged): icch14 (B) Ichoav, a gnome warlock, freed
   itself by Escape Artist at 2:33.642, re-slowed at 2:34.439; Ichoan was named
   and released within 200 ms, likely past 30 yd; merged 2:35.6. icch24 (C)
   Ichzaw, a retribution paladin carrier, spent its Hand on carrier Ichzap at
   3:20.178, was flood-slowed at 3:21.015, fell under 50% and stopped wading;
   its generic Divine Shield at 35.76% stripped the infection 11 yd from the
   ooze.
6. Merge (stuck, unchanged): icch28 (A) 12 of 16, its 4 misses low cures.

**Next window** should show: `first cure` passing every pull, no first
carrier walking on to a dropped point or off its point once its cure duty
stands, no mark dodge parked within 12 yd of a latched point; `kiter freedom`
and `merge` holding (25H 4 of 4, 95%); 25H A clean 8 or more; Big Ooze melee
deaths no higher (25H 41).

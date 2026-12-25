# Ours: what our bots do on 25 heroic Putricide

## TLDR

1. **We lose at the two transitions, not in the steady phases.** 30 of 34 wipes start in one or in the 15 s after it. P1 and P2 cost 5 deaths in all 19 kills.
2. **Crossing with an extra add up** is the biggest cause on today's build: 7 of its 14 wipes (11 of 34 on both, 2 of 19 kills). The new rule "push within 1%
   of the crossing" causes it: at 35% extra adds went from 2 of 26 crossings to 7 of 21.
3. **The cloud catches its runner in the first 2 to 8 s**: 11 wipes, 9 on the old build. In 8 of the 11 an Ooze Eruption threw the runner. Today's kite fixed
   the running, not the throw: both of today's deadly slowed catches are throws, one straight into the cloud.
4. **At 35% he comes back at his table while the healers are still 49 yd from the tank there** (60 yd ten seconds before). Where the tank died a median 2.1 of
   5 healers were in 40 yd, against 3.4 in kills. 3 to 5 plain hits kill it: 5 wipes start so and one more
   at 80%, 0 of 19 kills lost a tank there.
5. **In a transition nobody has a place.** Both halves are one crowd 8 to 13 yd apart, melee run 390 yd a minute, the raid does about 60% of its normal
   damage, and the cloud is still alive as he swings in 93 of 100 transitions. Eruptions killed 100 there against 12 in P1 and P2.
6. **The slime we save outgrows us**: full size (27.5 yd) about two minutes into P2 in the median pull, and before P2 in 17 of 53. It takes the green corner,
   where we want to hold him. The trace reader's "a median 3 to 6 yd" is wrong.

## Basis

- 53 valid pulls: window 205 (`18506d3c4`, 30 pulls, 10 kills) and window 218 (`24171ceaa`, 23 pulls, 9 kills). Numbers are for both unless a build is named.
  `w5/26` is window 205's trace `631_26_professor-putricide_1797941514`, `w8/299` window 218's `631_299_..._1798150472`: list at the end.
- Places are polar from the centre as in the plan, medians over pulls, read off the traces' positions 3 to 4 times a second: **sure to about 1 yd per bot**. A
  median place of a role that is spread or moving is a middle, not a spot anyone stands on.
- "Off the raid" is the distance to the median place of ranged and healers. Reach: 30 yd (hunter 35) plus his or the add's own reach; melee 10.6 yd on him.
- **Both adds appear 10 yd nearer the centre than the plan's room table and our code have it**: ooze (4380, 3207) = **348°,24**, cloud (4335, 3207) =
  **193°,22**, in all 546 spawns, and they stand there 4.2 s. `ICC_PP_OOZE_SPAWN` (`PutricideCommon.h:63`) is the vessel (4388, 3213).

| Median time | 80% | he swings again | 35% | he swings again | end |
|---|---|---|---|---|---|
| 205 kills / wipes | 1:24 / 1:27 | 2:10 / 2:10 | 5:18 / 5:33 | 6:02 / 6:21 | 7:46 / 6:53 |
| 218 kills / wipes | 1:06 / 1:14 | 1:49 / 1:59 | 5:00 / 5:26 | 5:45 / 6:11 | 7:27 / 7:21 |

## The nine moments

**1. Pull.** Everyone but the tank and the driver stands on one point, the wall stack 25°,47, until the first slimes land there at 11.0 s. He walks from
83°,47 to 37°,43 and stands from 5 s to 11 s, then goes to 17°,41. The off-tank rides the abomination from 14 to 18 s in all 53. He is at 97.5% at 11 s, 84%
at 38 s.

**2. First green ooze** (born 0:40, 53 pulls). He is at 16°,40, melee run to it at 353°,24, ranged stand at 26°,29, healers 4°,35. Picks at 4, 9 and 15 s, at
7 to 20°,25 to 28. The raid runs to the victim after the pick. 3 picks, 2.6 hits, **14 sharers**, health 94 to 97% before each hit, dead in **20 s**, no
deaths.

**3. First orange cloud** (24 pulls, 1:17). The others cross 80% before it comes. Runner from 14°,25 across the south to 224°,26 on the far side: 105 yd in 18
s, 42 to 46 yd off the raid at the end. Raid stays at 20 to 35°,20. Dead in **22 to 23 s**, 0 of 28 chases caught.

**4. Way to 80%.** Damage stops at 84%, and 84% to 80% takes 28 to 60 s (at full speed it would take 10). Two shapes: 58 to 77 s after the pull with one ooze
done (13 of 19 kills, 18 of 34 wipes) or 96 to 109 s with ooze and cloud done. Three pulls crossed at 2:11 to 2:14 and all wiped (Inference: chance, n 3).

**5. 80% transition** (seconds from the crossing, median of 53; kills and wipes stand alike):

| s | he | raid | adds |
|---|---|---|---|
| 0 | 11°,33 | melee 9°,30, ranged 25°,21, healers 1°,27 | none, or one nearly dead, in 48 of 53 |
| +5 | table 91°,51 | melee at 62°,30, running after him | both appear, 4 s still |
| +10 | table | ooze half 20°,19, gas half 9°,19 | ooze 91% and rooting, cloud leaves 193°,22; 41 yd from the gas half |
| +15 to +40 | table | everyone in one crowd between 30 and 70°, 12 to 20 yd out; healers 15°,18 | the ooze dies first in 47 of 49 |
| +44 | swings | tank and melee run to 18°,33, raid 35°,18 | ooze dead at +44, cloud at +55 |

The abomination has 100 energy as he crosses and slows the cloud's first two chases (106 of 109 within 1.5 s of the pick).

**6. Phase 2** (3.1 min). He is held at **351 to 4°,29 to 32**, 30 yd from the saved slime's middle, and moves **3 times a minute**, 12 yd each, still 72 to
79% of the time. The hold point itself changes 6 times a minute: the saved slime's size 40%, a gas bomb 28%, a new slime pair 11%, other 21% (Estimate:
nearest reason). Ranged 359 to 325°,11 to 17, healers 325 to 354°,19 to 24, melee one point 344 to 358°,22 to 26. Slimes land 3 a minute, mostly at 315 to
360°,19 to 34, and live 6 s; goo hits 0.0 and bombs 0.3 bots a minute. **The floor work is clean.** Oozes live 19 s with 2.1 hits of 14 sharers; clouds 19 s,
2 of 146 chases caught.

**7. Way to 35% and that transition.** 37% to 35% takes 13 s (218 wipes) to 29 s. As he crosses he is at 344°,28, raid 305 to 327°,13 to 18. Then as at 80%,
with two differences: the abomination stays at **3°,24** all transition, and the raid gathers on the south disc (285 to 325°,8 to 15), so **55 to 74 yd from
his table** as the ooze first picks. Ooze dead at +39 to +43 in kills, +48 in wipes; cloud at +47 (205 kills), +60 (218 kills). He swings at +45 at 91°,51,
the tank against the wall at 90°,54.

**8. Phase 3.** One lap: table until +20 s, north-west 135°,29 at +35, west 160°,26 at +50, south-west 240°,17 at +65 to +80, south 275 to 302°,29 after +95.
8 stops, 146 yd. The raid follows 10 to 26 yd off him, 94% of ranged in reach, melee in reach 75 to 90%. Bloodlust comes **5 s after 35%**, so it covers the
transition and ends as he swings. Tanks take the plague two applications at a time, off-tanks one each: 3/3/1/1/1 or 4/3/1/1/1 at the kill.

| s into P3 | his health, kills / wipes | dry floor, kills / wipes | plague stacks in all |
|---|---|---|---|
| +20 | 27.8 / 31.3 | 81 / 86% | 2 |
| +40 | 20.2 / 23.3 | 74 / 78% | 4 |
| +60 | 12.9 / 17.6 | 59 / 53% | 6 |
| +80 | 7.3 / 14.3 | 48 / 30% | 8 |
| +100 | 3.4 / 9.9 | 33 / 21% | 10 |

Kills need **101 s** (80 to 126). In the wipes the raid breaks between +74 and +125 s, to Mutated Plague and slimes. n 19 kills, 9 wipes that lived 70 s.

**9. Unbound Plague.** First cast 20.0 s, then every 90 to 139 s. Carriers 16 yd off the raid, nearest bot 6 yd, 9 s each, 4 to 6 carriers a minute in P1 and
P2. 23 deaths in 53 pulls, 5 in 19 kills. Never the first cause.

## Spread and movement

Median of pulls. NN: distance to the nearest bot of the same role. Yards a minute include throws.

| Phase | Role | Place | Spread from its middle | NN | Yd a minute | Moving | Target in reach |
|---|---|---|---|---|---|---|---|
| P1 | ranged | 26°,28 | 10.8 | 5.5 | 116 | 26% | 92% |
| | healers | 6°,35 | 9.3 | 7.2 | 88 | 20% | |
| | melee | 12°,34 | 0.4 | 0.1 | 251 | 51% | 58% |
| 80% | ranged | 34°,18 | 10.8 | 5.6 | **272** | **56%** | 82% |
| | healers | 9°,22 | 14 | 11 | 177 | 38% | |
| | melee | 35°,14 | 6 | 1.1 | **389** | **83%** | 32% |
| P2 | ranged | 350°,15 | 10.6 | 5.8 | 106 | 24% | 92% |
| | healers | 341°,19 | 10 | 7.8 | 91 | 21% | |
| | melee | 351°,22 | 0.5 | 0.2 | 255 | 57% | 61% |
| 35% | ranged | 312°,12 | 11.2 | 5.7 | 257 | 54% | 75% |
| | healers | 311°,17 | 11.6 | 9.2 | 172 | 37% | |
| | melee | 355°,11 | 6.5 | 1.3 | 389 | 82% | 31% |
| P3 | ranged | 135°,14 | 11 | 5.7 | 98 | 25% | 90% |
| | healers | 121°,14 | 9.2 | 7.5 | 107 | 28% | |
| | melee | 124°,11 | 0.3 | 0.1 | 223 | 54% | 58% |

- Why they move (orders in the trace, yards a minute). Ranged P2: their place 40, stacking on an ooze's victim 25, thrown or boosted 22, dodging 16. Ranged in
  a transition: stacking 98 to 105, thrown or boosted 80, places 60. Melee in a transition: chasing the target 170 to 220, thrown 85. P3 melee: 150 behind him
  as he is walked.
- Up to 35% no row differs between kills and wipes or between the builds: **movement alone does not split them.** In P3 the wipes' melee move more (63 to 76%
  against 48 to 53%).
- His own movement: P1 35 yd a minute, P2 105 to 124, P3 125 to 147. Walks 9 to 14 yd in P1 and P2, 16 to 20 in P3.
- The two halves of a transition do not stand apart: medians 8 to 13 yd apart at every second from 0 to +40, both 12 to 20 yd out on the same side.

## The green ooze

| | Oozes | Seconds alive | Hits each | Sharers | Hits with 9 or fewer | Raid health before | Victim off the raid | Dead |
|---|---|---|---|---|---|---|---|---|
| P1 | 56 | 20 | 2.6 | 14 | 17% | 96% | 15 yd | 0 |
| P2 | 120 | 19 | 2.1 | 14 | 20% | 95% | 13 yd | 12 |
| 80% | 54 | 39 | 5.1 | 11 | 38% | 92% | 17 yd | 37 |
| 35% | 49 | 40 | 4.2 | 10 | 42% | 92% | 17 yd | 63 |

- The wait is on us, not on the ooze: it erupts 2 to 3 s after the pick at 9 yd/s against a runner's 7. Victim 0 to 10 yd off the raid: 13 sharers; 30 yd or
  more: 9, and 33 of the 73 dead where the victim's place is known.
- Deadly hits in transitions: **1 to 9 sharers 88 dead in 190 hits, 10 or more 12 dead in 291**. Outside them the same hits kill 12 in 75 and 0 in 329, on a
  raid with 3 to 8 points more health.
- 5 to 11% of the picks erupt in the same tick they land: the ooze already stands on its victim, and nobody walks in time.

## The orange cloud

| | Chases | Gap at the pick | Slowed and caught | Not slowed and caught | Cloud's life |
|---|---|---|---|---|---|
| P1 | 28 | 42 yd | 0 | 0 | 20 to 23 s |
| 80%: 1st / 2nd / 3rd chase, 205 | 32 / 31 / 15 | 43 / 27 / 31 | 2 / 1 / 1 | 0 / 0 / 0 | 50 s |
| the same, 218 | 23 / 23 / 9 | 41 / 33 / 37 | 0 / 1 / 0 | 0 / 0 / 1 | 47 to 52 s |
| P2 | 146 | 45 | 1 | 0 | 19 s |
| 35%: 1st / 2nd / later chases, 205 | 26 / 18 / 5 | 37 / 25 / 37 | **10** / 0 / 0 | 0 / 0 / 2 | 42 to 50 s |
| the same, 218 | 24 / 24 / 15 | 41 / 19 / 35 | 1 / 2 / 0 | 0 / 0 / **6** | 47 to 55 s |

- A catch within 2 to 3 s of the pick is at 9 or 10 stacks and kills 16 to 23. Runners picked and hit by an eruption in the chase: caught 12 of 43 (28%). Not
  hit: 15 of 203 (7%).
- **The third cloud chase after 35% has no slow** because the abomination is gone once he swings: 8 of 20 caught, 63 dead.
- The kite refuses while thrown (`pp.kite locked`, `PutricideActions.cpp:285`), then runs from wherever it lands. w8/299 1:36: runner 355°,38, cloud 308°,26,
  eruption at -0.2 s; thrown and run to 324°,27, the cloud's own place, in 1.5 s; caught at 9 stacks, 22 dead. w8/385 4:51: the same, 32 yd to 7 yd in 2 s, 23
  dead.

## Both transitions, kills against wipes

"Up" means alive as he lands his first hit. Crossings with 20 or more alive.

| | n | Ooze dead | Cloud dead | Ooze up | Cloud up | Raid alive | Raid health |
|---|---|---|---|---|---|---|---|
| 80% kills / wipes | 19 / 34 | +44 / +45 | +55 / +54 | 8 / 17 | **18 / 32** | 25 / 25 | 83 / 84% |
| 35% kills / wipes | 19 / 28 | +41 / +49 | +51 / +55 | 6 / 23 | **16 / 27** | 25 / 16 | 90 / 84% |

- The raid does 132 to 146k a second in the transition against 219 to 225k in P2. Adds need 2 x 2.64M: at P2's rate both would be dead 24 s after they can be
  hit.
- Gas half in reach of the cloud: 6% at +10, 65 to 80% at +12 to +25, **26% at +30** (it re-picks and runs off), 70% at +35. Ooze half in reach 58 to 78% all
  along.
- Where the wipes part: at 80% nothing in the picture differs before the catch or the extra add. At 35% the raid falls from 25 to 14 alive between +15 and +20
  (205), a cloud catch, or bleeds from 85 to 71% health between +15 and +45 (218), eruptions on small groups.

## The wipes by what went wrong first

| First cause | 205 | 218 | Same thing in kills | Chain |
|---|---|---|---|---|
| **A. Cloud catches the runner of a clean transition** | 9 | 2 | 2 of 19, harmless: 3 and 5 stacks | 7 to 10 stacks, 10 to 23 die at once |
| **B. Third add up as he crosses** | 4 | 7 | 2 of 19 (w5/27, w8/396) | extra ooze: 4 of 4 dead in 75 s; extra cloud: 7 of 10 lost |
| **C. Cloud lives past his return, unslowed chase** | 1 | 0 | 7 kills, survived | w5/24 7:18, 18 dead; a later link in w5/6, w8/371, w8/377 |
| **D. Ooze lives 60 s at 35%** | 1 | 1 | none | 9 to 11 hits, most on 1 to 9 sharers; raid 21 or 25 in, 16 or 15 out (w5/18, w8/397) |
| **E. Tank dies within 15 s of his return** | 4 | 2 | **0 of 19** | w5/28 (80%), w5/8, w5/1, w5/15, w8/375, w8/380 |
| **F. Phase 3 too slow, nothing broke before** | 1 | 2 | none | w5/12 2.3%, w8/376 0.2%, w8/390 1.2%: 5 to 6 stacks on a tank, 14 to 21% floor left |

E is also a later link in w8/348, w8/352 and w8/397.

**Tank deaths (E).** Healers within 40 yd of the tank in his first 10 s back at 35%: median **2.1 where a tank died, 3.4 in kills**. Hits of about 40k every
1.3 s on 66 to 80k health. The opening cooldown does not decide it: 5 kills had none ready either. No tank died in phase 3 in any of the 19 kills; tanks died
in all 16 wipes that entered it with 15 or more alive.

## What a viewer sees in the newest recordings

Camera above the disc, looking from the table: left is east (green vessel), right is west, bottom is his table. Video time is trace time plus 10 s.

- `20261224-1205` pull 1 (34%). 0:20 one stack in the green corner. 1:06 to 2:12: a thin arc of icons between the green vessel and the disc; the saved slime
  grows from a puddle at the wall (1:06) to half the corner (1:36) to the disc's edge (2:12). **2:28 to 3:12 the picture falls apart**: icons strewn over the
  whole disc and the table side, the abomination alone at the slime's edge, eruptions (red domes) each on another spot, cloud streaks crossing the crowd.
  7:44: Unstable Experiment on screen at 35.1%, 7:50 three adds, 7:58 to 8:26 two green oozes and a cloud in one pile at the disc's south edge, dying 3 to 4
  at a time.
- `20261224-1205` pull 2 (60%). 80% at 2:26, the raid fights on the table side at 3:05 to 3:20, across the room from the vessel. 4:52 to 4:59: orange cloud,
  23 dead at once. The trace has the runner standing still for 3 s with a kite order accepted and its repeats refused as duplicates. **One case only**: none
  in the 53 pulls.
- `20261225-0020` (79%, trace `631_346_..._1798150954`). Experiment on screen at 80.9% at 2:00, crosses at 2:08 with that ooze up: **the same mistake as group
  B**. From 2:29 the corner is all slime and the raid, squeezed onto the disc, dies to eruptions 3 by 3 until 2:55.
- Every overhead video on disk is a wipe. The one filmed kill is a ranged bot's view, `20261222-0111-ranged`, not looked at. The mess starts at 2:28, not in P1.

## What costs us most, ranked

1. **Extra add at a crossing: 11 wipes, 7 of today's 14.** `PutricideTargets.cpp:41` (`GATE_HOLD_MIN_PCT` 1%) in the test at `:242`. In 7 of the 8 crossings
   with an add in window 218 the gate turns from "hold for the experiment" to "push" at 36.0% (81.0% at 80%), 2.8 to 4.7 s before the crossing, the cast on
   screen or starting; in the 8th (w8/352) from "hold for an add" at 35.6%. The hold itself leaks: about 1% in 5 s.
2. **The runner's first seconds: 11 wipes, 2 of today's 14.** The kite counts an eruption only as a cost for places (`PutricideKite.cpp:47`, `:207`) and
   cannot move while thrown (`PutricideActions.cpp:285`). Runner and ooze victim stand in the same crowd, since `StackDuty` (`PutricideStack.cpp:130`) brings
   everybody to the victim.
3. **His return: 5 wipes at 35%, 1 at 80%, 3 more as a link.** The tank waits at the table wall (`PutricideStands.cpp:882`), while healers and ranged go there
   only once both adds are dead (`:603`, decision 377), and the cloud is alive in 43 of 47 returns.
4. **Transition damage at 60%, 100 eruption deaths.** No rule gives the halves or the ooze's stack a place: the stack goes to whoever is rooted
   (`PutricideStack.cpp:117`), places are re-picked around the moving ooze (`PutricideStands.cpp:590` on). Late adds feed causes 2, 3 and 5.
5. **Third cloud chase after 35% unslowed: 8 of 20 caught, 63 dead.** 1 wipe first, a later link in 3. The abomination leaves as he returns; the cloud should
   be dead by then.
6. **Phase 3 clock: 3 wipes at 0.2 to 2.3%.** Kills are 3.5% ahead after 20 s, because their adds and their tank are in order. Wipes still stand at the table
   at +35 (14 yd from it, kills 40), `UpdateTableSpot` (`PutricideStands.cpp:860`). Bloodlust ends before he is back (`PutricideCommon.cpp:147`).
7. **The saved slime takes our corner: no wipe of its own.** 14% of the floor, the green vessel inside it, and 40% of his hold point's moves (`HoldIdeal`,
   `PutricideStands.cpp:262`). Eat Ooze shrinks a slime only within 15 yd of the abomination (spell 72527), but the driver parks at the slime's edge
   (`PutricideAbomination.cpp:500`): past about 17 yd its bites fill the energy bar and shrink nothing. 57% of P2's bites reach no slime.

## Where the doc, the log or the tools are contradicted

- **Log, round 38**: the 1% gate rule was to cut crossings with an add (back-out: over 8 of 60). 25H alone has 8 of 44, against 6 of 56 before. Its kite aim,
  3 slowed transition catches at most, is nearly met: 4 on 25H, 2 of them deadly (13 before, 11 deadly).
- **Reader rows** `375 one wall slime kept` ("a median 3 to 6 yd") and `342 melee out of the slime` rest on `puddle_stacks` (`professor_putricide.py:2010`),
  which subtracts 3 stacks for every eat, also for those out of reach of the slime. Counting only bites within 16 yd of its middle, the size agrees with 97.6%
  of 16,075 slime hits (51.5% when all count). Median radius: 5.5 yd as P2 begins, 9 at +30 s, 13 at +60, 18.5 at +90, 27.5 at +120 and all through the 35%
  transition.
- **`376 held by the ooze's spawn`** measures to the vessel, not to where the ooze stands (10 yd off).
- Row `361 casters and healers still` fails in all 53 pulls: 18 to 31% moving, 85 to 151 yd a minute.

## Not settled

- Why the hold leaks 1% in 5 s: pets, the slash and damage over time are the likely sources, not split.
- Whether E would be a kill with more healers near: correlation only (n 9 against 19).
- The runner that stood still for 3 s on a duplicate order (recording only).
- Frames that would help: an overhead recording of a kill, and of the 35% return.

## Pull list

Window 205 (`631_<n>_professor-putricide_1797<rest>`): kills 2:941470 3:941474 10:941496 17:941497 20:941515 22:941507 25:941517 27:941526 29:941517
30:941528; wipes 1:941486 4:941486 5:941473 6:941487 7:941495 8:941484 9:941484 11:941491 12:941497 13:941494 14:941509 15:941495 16:941511 18:941497
19:941507 21:941516 23:941516 24:941502 26:941514 28:941512. Window 218 (`..._1798<rest>`): kills 355:151042 374:151129 381:151159 382:151152 383:151144
384:151150 391:151159 395:151174 396:151378; wipes 285:150425 299:150472 348:150985 352:151042 371:151124 372:151108 375:151142 376:151132 377:151139
378:151125 380:151158 385:151158 390:151177 397:151490.

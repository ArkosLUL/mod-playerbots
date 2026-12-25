# Walks: which ones our bots do not need, and what they cost

## TLDR

1. **Of their own walking, ranged and healers need 10 to 25%, melee 40 to 65%.** A bot-by-bot replay bears it out for the sum: ranged walk 45 to 70% less,
   healers 35 to 70%, melee 15 to 35%, ranged and melee as long in reach as today and, up to 35%, fewer floor hits.
2. **The green ooze is the engine.** One eruption makes those we call walk and fly 410 to 515 yd, and it needs 1 walker (P1, P2) to 2.5 (transitions) to have
   its 10 sharers. We send 11: 2 are already there, 4 to 5 arrive after the hit. This chain is a quarter of all yards.
3. **The 4.5 yd spacing re-shuffles the raid all fight**: over half of all new places before phase 3, 7 a minute per ranged bot in transitions, where a plague
   carrier would have come near the old place in 1 to 5% of the cases (P1 and P2 14 to 17%).
4. **Melee walk for the point behind him and for the adds**, less for his moves: in P2 47 of their 71 yd a minute to that point are ways back from an add.
5. **His own moves: 55% are forced in P2, 47% in P3.** The raid's damage on him is 23% lower while he walks. Little of the raid's walking hangs on
   them: in P2 33 of the melee's 211 yd a minute and 8 of the ranged's 83.
6. **Worth (Estimate): 12 to 16% more raid damage in the steady phases, 21 to 23% in the transitions, about 40 s of a 7:40 kill.** Walking costs a ranged bot
   0.5 to 0.85 s of damage a second, a melee bot 0.4 to 0.6 s.

## How judged

- Same 53 pulls as `ours.md`. A walk is a run of steps under one order, 0.7 yd or more: 127,030 walks. Throws, blinks and charges, cloud runners and the
  driver are kept apart: they are not walks a stand could save.
- **Needed** if, standing still from its start, the bot would have been in a slime (true size over time), gas, a bomb's blast or goo within 8 s; or out of
  reach of its own target for longer than the walk took, beginning within 3 s; or within 4.5 yd of a plague carrier within 8 s; or within 15 yd of a cloud as
  it picks. An ooze walk is needed if fewer than 10 would have stood within 10 yd of the eruption without the walkers: then the nearest who came in time, up
  to 10.
- **Extra**: the yards of a needed walk beyond the shortest one to a dry point in reach. **Early**: the need came later than that. **Not**: no need, or the
  walk ended no nearer or as unsafe.
- Hand check: a first sample (w8/355, w5/20) showed two faults, fixed: walks that led away from the target, and targets that came back by themselves. A second
  (w8/381, 12 walks, one of each kind) agreed in all 12.
- Walk by walk this is an upper bound (if one bot stays, another may have to move), hence the **replay**: every bot stands still until, knowing only what lies
  on the floor by then, it would be hit within 2.5 s, has been out of reach for 1 s, or too few stand by the rooted victim. All else runs as it did in the
  trace.
- Hazard sizes measured from the hits: blast 11.2 yd at 9.9 s, gas 4.4, goo 6.7, eruption 10 to 11.

## Needed against not needed

Yards a minute per bot. "Not needed" is extra + not + early. The last column is seconds walked a minute: needed / not needed / thrown.

| Phase | Role | All | Thrown | Own walks | Needed | Extra | Not | Early | **Not needed** | Seconds a minute |
|---|---|---|---|---|---|---|---|---|---|---|
| P1 | ranged | 110 | 24 | 84 | 12 | 18 | 49 | 4 | **86%** | 1.8 / 11.2 / 1.7 |
| | healers | 85 | 15 | 69 | 13 | 16 | 39 | 2 | **81%** | 2.0 / 9.0 / 1.1 |
| | melee | 253 | 51 | 194 | 93 | 52 | 44 | 5 | **52%** | 13.4 / 16.3 / 3.7 |
| 80% | ranged | 267 | 86 | 168 | 18 | 17 | 125 | 8 | **90%** | 2.6 / 23.0 / 6.3 |
| | healers | 173 | 48 | 112 | 10 | 14 | 83 | 5 | **91%** | 1.5 / 16.0 / 3.5 |
| | melee | 387 | 77 | 287 | 175 | 40 | 68 | 3 | **39%** | 26.2 / 19.4 / 5.5 |
| P2 | ranged | 111 | 23 | 83 | 13 | 18 | 47 | 5 | **85%** | 2.0 / 11.0 / 1.7 |
| | healers | 94 | 15 | 74 | 13 | 18 | 40 | 3 | **82%** | 2.1 / 9.6 / 1.1 |
| | melee | 258 | 35 | 211 | 107 | 51 | 48 | 6 | **49%** | 16.3 / 17.2 / 2.5 |
| 35% | ranged | 253 | 81 | 158 | 23 | 25 | 101 | 8 | **85%** | 3.5 / 20.6 / 5.8 |
| | healers | 169 | 47 | 106 | 10 | 18 | 72 | 5 | **90%** | 1.5 / 14.9 / 3.4 |
| | melee | 376 | 74 | 279 | 179 | 41 | 56 | 3 | **36%** | 26.7 / 17.0 / 5.3 |
| P3 | ranged | 94 | 2 | 90 | 17 | 30 | 35 | 8 | **82%** | 2.6 / 11.6 / 0.2 |
| | healers | 103 | 1 | 100 | 25 | 36 | 33 | 5 | **75%** | 4.0 / 12.3 / 0.1 |
| | melee | 220 | 4 | 211 | 89 | 59 | 51 | 12 | **58%** | 13.2 / 18.9 / 0.3 |

Off-tanks in the transitions walk 258 and about 240 yd a minute of their own, 55% of it for nothing, most of it to the ooze's victim (145 and 88).

A second walked is 0.6 s not casting for ranged (casting or in global cooldown 94% of the time standing, 34% walking) and healers (88 against 31%), and 0.4 s
out of swing for melee (in reach 86 against 48%).

**Replay**, own yards a minute:

| | P1 | 80% | P2 | 35% | P3 |
|---|---|---|---|---|---|
| Ranged / healers as played | 84 / 69 | 168 / 112 | 83 / 74 | 158 / 106 | 90 / 100 |
| 12 sharers within 7 yd, 4.5 yd spacing only as a new place is picked | 28 / 27 | 64 / 35 | 23 / 26 | 56 / 42 | 51 / 67 |
| 10 sharers | 24 / 24 | 48 / 26 | 18 / 22 | 39 / 26 | 45 / 62 |
| Everybody comes, as today | 37 / 41 | 93 / 78 | 35 / 37 | 87 / 78 | 47 / 67 |
| Hits on 9 or fewer: 12 sharers / everybody (as played) | 18 / 17% (9) | 43 / 29% (34) | 23 / 19% (17) | 50 / 41% (43) | |
| Melee as played | 194 | 287 | 211 | 279 | 211 |
| Nearest dry point in reach, behind him | 124 | 245 | 158 | 239 | 158 |

Out of reach stays about the same for ranged (3 / 12 / 4 / 8 / 8% against 1 / 14 / 2 / 11 / 9%), but healers are farther from his tank in the transitions (27
and 64% of the time against 19 and 47%). In P2 slime time falls from 0.73 to 0.29 s a bot-minute, goo hits from 0.19 to 0.02. In P3 slime time rises from 1.7
to 2.4 s. Yards thrown halve.

## By the rule that ordered it

Yards a minute per bot in P1 / 80% / P2 / 35% / P3, then the part not needed.

| Ranged | All | Not needed |
|---|---|---|
| Ooze stack | 25 / 98 / 25 / 94 / 3 | 25 / 88 / 23 / 82 / 3 |
| Thrown by eruptions | 24 / 86 / 23 / 81 / 2 | |
| New place, "spread" | 16 / 38 / 14 / 32 / 9 | 16 / 35 / 13 / 28 / 8 |
| Back to its place | 8 / 18 / 12 / 17 / 17 | 8 / 15 / 10 / 13 / 15 |
| New place, "reach" | 6 / 5 / 12 / 2 / 25 | 6 / 4 / 10 / 2 / 22 |
| Dodging a slime | 18 / 2 / 4 / 2 / 12 | 9 / 2 / 3 / 1 / 8 |
| Carrier's walk, and dodging one | 7 / 1 / 5 / 4 / 4 | 6 / 1 / 4 / 3 / 3 |

| Melee | All | Not needed |
|---|---|---|
| Point opposite the tank | 68 / 5 / 71 / 4 / 134 | 52 / 4 / 47 / 2 / 86 |
| To an ooze | 53 / 92 / 31 / 65 / 5 | 13 / 21 / 6 / 12 / 1 |
| To a cloud | 15 / 91 / 39 / 84 / 12 | 9 / 40 / 21 / 34 / 7 |
| Thrown by eruptions | 51 / 77 / 35 / 74 / 4 | |
| Round slimes | 19 / 26 / 21 / 50 / 17 | 7 / 5 / 6 / 10 / 9 |
| After him | 0 / 25 / 0 / 23 / 2 | 0 / 15 / 0 / 11 / 0 |
| Dodging a free cloud | 5 / 23 / 8 / 23 / 7 | 2 / 22 / 3 / 22 / 2 |
| Dodging a slime / a carrier | 21, 9 / 3, 5 / 13, 7 / 8, 6 / 13, 5 | 10, 7 / 0, 3 / 4, 5 / 0, 4 / 6, 3 |

## The walks looked at

**Ooze stack.** Per eruption, 796 hits:

| | P1 | 80% | P2 | 35% |
|---|---|---|---|---|
| Told to come | 10.8 | 11.8 | 10.7 | 11.3 |
| ... already within 10 yd | 2.2 | 2.5 | 2.2 | 1.9 |
| ... arrive in time | 4.0 | 4.3 | 4.7 | 4.6 |
| ... **arrive after the hit** | 4.6 | 5.1 | 3.8 | 4.8 |
| **Walkers needed to make 10** | **0.7** | **2.2** | **1.0** | **2.6** |
| Hits that had 10 or more with nobody walking | 63% | 21% | 60% | 17% |
| Yards of those told to come: to it + thrown + to a place in the next 8 s | 135 + 131 + 147 | 202 + 163 + 150 | 148 + 166 + 169 | 189 + 156 + 128 |
| Picks where the ooze died or was dropped before it hit | 41 of 168 | 39 of 292 | 97 of 328 | 35 of 220 |

- It takes a median 2.0 s from the pick to the hit, 14 yd of running. Nothing in the code asks how far a bot is or how many are there: `StackDuty` only checks
  the role.
- *A raid standing closer*: with everybody's distance to the raid's middle halved (80% of it within 10 yd instead of 19 to 23), 10 or more are there without a
  walk in **91% (P1), 80% (P2), 61% and 55% (transitions)** of the hits, against 72, 66, 31 and 23% on the same count today. So in P1 and P2 mostly no walk;
  in a transition still a walk in 4 of 10, because the victim stands 15 yd or more off the raid's middle in 57% of the hits. 25 yd or more off: 10 are there
  in 2 to 4%.
- Inference: 15 ranged and healers 5 yd apart fill a circle of about 10 yd. Halving the spread is about the least the spacing rule allows.

**Places.** Ranged pick a new place 5.1 / 8.4 / 4.7 / 6.9 / 4.6 times a minute (P1 / 80% / P2 / 35% / P3).

- **Old place still dry, in reach and safe by the stand-still test: 77 / 77 / 67 / 66 / 54% of the re-picks.** A further 9 to 14% came earlier than needed.
- Within 5 s of the last pick: 36 / 47 / 34 / 47 / 30%, 14 to 29 yd a minute. Within 10 s of a stack order: 50 / 91 / 47 / 93 / 10%.
- **"spread"** is 63 / 88 / 55 / 91 / 28% of them. After a stack all stand on one point (nearest bot 0.1 to 2 yd), so all but one lose their place at once.
- **Did the spacing prevent a jump?** A carrier would have come within 4.5 yd of the old place in the next 20 s in 17 / 1 / 14 / 5 / 11% of the cases, so at
  most every sixth re-pick could have. No carrier at all was alive in the next 8 s in 12 / 86 / 33 / 69 / 48%. Of 1,421 carriers 393 lost it to a neighbour
  within 7 s. The largest group is melee in their pile (P2 87 of 198, stepping away from the carrier); 23 in all fights went to a ranged bot that stood.
- **"reach"**: in P1 and P2 the code measures to his hold point, not to him (`AimOf`). In 80% of P2's 1,218 cases the bot's real target was in reach where it
  stood (my limit is 1.5 yd looser than the code's), and 38% (healers 49%) come within 3 s of a change of the hold point.

**Dodges.** A slime's dodge in P1 is twice as long as the slime asks (17.9 yd a minute, 8.6 needed), because the way out goes on to the held place (branch
`stand`). Goo is close to right (P2 3.6, needed 2.2). Walking back after a dodge: ranged and healers 1.0 / 3.6 / 8.4 yd a minute in P1 / P2 / P3, melee 5 / 7
/ 17. The bigger way back is after a throw: 5 / 12 / 5 / 11 yd a minute (P1 / 80% / P2 / 35%).

**His own moves.** Forced means a slime, bomb or goo on the tank, the melee or him within 8 s (a bomb: until it goes off).

| | Moves a minute, yards each | Forced | Could wait | Never | Damage on him while he walks | ... in the 2 s after | Lost in all |
|---|---|---|---|---|---|---|---|
| P1 | 1.8, 10 yd | 25% | 21% | 54% | | | |
| P2 | 3.7, 13 yd | **55%** | 14% | **30%** | -23% | -17% | 6.3% |
| P3 | 6.0, 14 yd | **47%** | 12% | **41%** | -19% | -15% | 9.4% |

- What moved him in P2: back to the point beside the saved slime 32% (a third of them forced), a bomb within 9 yd 25% (88%), no clear line for tank and melee,
  or other, 25% (57%), no change of the point 15%, slimes 3%. The hold point changes 6.8 times a minute, and in 47% again within 5 s.
- Walking that hangs on his moves (against the rate between them), yards a minute: P2 melee 33 of 211 (17 on moves nothing forced), healers 13 of 74 (5),
  ranged 8 of 83 (3). P3 melee 62 of 211 (31), ranged 17 of 90 (8), healers 5 of 100 (1). **The raid's walking is mostly not his fault.**
- **The saved slime cannot be kept small as we do it.** Eat Ooze shrinks a slime only within 15 yd of the abomination (spell 72527; 16 yd fits the hits), but
  the driver parks at the slime's edge (`PutricideAbomination.cpp:500`). Past about 17 yd its bites only fill the energy bar: 57% of P2's bites reach no
  slime. It is full size two minutes into P2 in the median pull.

**Melee.** P2, 258 yd a minute: the point opposite the tank 71, cloud 39, thrown 35, ooze 31, round slimes 21, dodging 43, rest 17.

- Of the 71: **47 are the way back from an add or from afar**, 13 because he moved, 7 after a dodge, 2 because the point swung round while he stood. P3's 134:
  he moved 58, from an add or afar 51, after a dodge 17, point swung 8.
- They go to 0.9 oozes and 1.2 clouds a minute, the cloud 41 yd away as they turn to it. In reach of the ooze 39% of the time they are on it, of the cloud
  65%, and they deal about 30% of an ooze's and 39% of a cloud's health in P2, 14 and 26% at 80%, 12 and 23% at 35% (Estimate: seconds in reach times their
  damage).
- Replay: the nearest dry point behind him instead of the one point saves 53 yd a minute in P2 with the same time in reach. Leaving out the clouds between the
  transitions gives 128 yd and 74% in reach of their target, no adds at all 118 yd and 82%, against 54% as played on the same count.

**Transitions.** Yards a minute, 80% / 35%:

- Ranged 267 / 253: to the rooted victim 98 / 94 (45 and 40 of it too late), thrown 86 / 81, places 60 / 51, cloud runner 11 / 13.
- Melee 387 / 376: to the ooze 92 / 65 (in reach 25% of the time), to the cloud 91 / 84 (50%), thrown 77 / 74, round slimes 26 / 50, after him 25 / 23 (15 and
  11 of it no nearer: he leaves for the table), stepping away from a free cloud 23 / 23 (19 of it no nearer to anything), runner 14 / 15.

**Phase 3.** His lap costs 30 of the 90 s measured per kill in walking, 9.4% of the damage on him. Half of the melee's 134 yd a minute to the point behind him
is his moves. Ranged walk 25 yd a minute for "reach" (13 for nothing) and 17 back to their places. Here a third to a half of the re-picks are needed: least to
cut.

## What walking costs

Damage in 10 s windows of the same bot in the same phase, with and without walking, target kind held apart (regression, standard error under 0.05 s):

| | P1 | 80% | P2 | 35% | P3 |
|---|---|---|---|---|---|
| A second walked, ranged: seconds of its damage | 0.54 | 0.69 | 0.83 | 0.67 | 0.85 |
| ... melee | 0.54 | 0.43 | 0.61 | 0.48 | 0.60 |
| ... healers (healing before overheal) | 0.54 | 0.46 | 0.51 | 0.41 | 0.65 |
| All own walking, ranged / melee: share of their damage | 12 / 24% | 29 / 33% | 18 / 34% | 27 / 35% | 20 / 32% |
| Being thrown, ranged / melee | 2 / 6% | 6 / 12% | 2 / 3% | 6 / 11% | 0 / 1% |
| Damage a second, ranged / melee | 11.6k / 9.6k | 7.3k / 6.0k | 11.9k / 9.8k | 7.4k / 6.5k | 11.8k / 9.7k |

**Net worth** (Estimate: the replay's yards times this price; ranged with 12 sharers, melee at the nearest dry point behind him):

| | P1 | 80% | P2 | 35% | P3 |
|---|---|---|---|---|---|
| Raid damage from ranged | +6% | +20% | +10% | +17% | +6% |
| ... from melee | +6% | +4% | +6% | +4% | +5% |
| Seconds of a kill | 7 | | 26 | | 11 |

- P1's seconds are partly eaten by the 80% gate. So about **40 s of 7:40**, 27 of them from ranged alone. In the transitions the ooze would die about 7 s
  earlier and the cloud 8 s earlier, which is about when he swings (+44 s): today the cloud is still alive at 93 of 100 returns (`ours.md`).
- Priced by casting time only (0.6 s a second) the ranged part is a quarter smaller in P2 and P3. Healers get back 6 to 9 s a minute of walking: not turned
  into lives.

## Ranked list

Per kill (19 kills, mean 7:40), yards and seconds summed over the bots. "Worth" prices every yard not needed: percent of the raid's damage, seconds in P1 to
P3. The rows overlap and add up to more than the net worth above.

| # | Walk | All | Not needed | Worth | Rule | If it were cut |
|---|---|---|---|---|---|---|
| 1 | Ranged and healers to the ooze's victim | 3,240 yd, 487 s | 2,963 yd, 445 s | 3.8%, 8 s; **12.7% in transitions** | `StackDuty` `PutricideStack.cpp:130`, `StackRole` :68 | Hits on 9 or fewer rise by 1 and 4 points in P1 and P2, 14 and 9 in the transitions, if the raid stands as today (replay, 12 called against all). In transitions such hits made 88 of 100 dead |
| 2 | Melee to the one point opposite the tank | 4,753 yd, 716 s | 3,113 yd, 476 s | 5.2%, 20 s | `UpdateMeleeStand` `PutricideStands.cpp:387`, `MELEE_REAIM` :67, `MeleeHold` :446 | Away from his back: parries, and spread melee are harder to keep out of slimes and heal. Most of it returns from adds |
| 3 | Thrown by eruptions | 5,313 yd, 383 s | half (Estimate) | 4.6%, 12 s for all | follows row 1; melee stand on the ooze | Nothing, but 10 must share |
| 4 | New place, "spread" | 1,721 yd, 277 s | 1,565 yd, 253 s | 2.2%, 6 s | `PlaceBroken` `PutricideStands.cpp:673`, `PP_CARRIER_CLEAR` `PutricideCommon.h:83` | Unbound Plague passes at once where two stand within 4.5 yd: it matters while a carrier is near |
| 5 | Melee to a cloud | 2,272 yd, 436 s | 1,115 yd, 238 s | 2.3%, 7 s | target choice, `PutricideTargets.cpp` | Melee deal 39% of a cloud in P2: it lives longer, and third chases kill |
| 6 | Back to the old place | 1,431 yd, 225 s | 1,226 yd, 193 s | 1.8%, 6 s | `PlaceStand` `PutricideStands.cpp:769` (a place is kept until broken) | A thrown bot stays where it lands, maybe on another's spot or farther from the next victim |
| 7 | New place, "reach" | 1,268 yd, 193 s | 1,033 yd, 158 s | 1.6%, 6 s | `AimOf` `PutricideStands.cpp:596`, `PlaceBroken` :633 | He does go to the hold point: some would be out of reach there a few seconds later |
| 8 | His moves nothing forced (P2 44%, P3 53%) | about 10 moves | about 1,200 yd of others | 10 s (damage on him) | `UpdateHold` `PutricideStands.cpp:341`, `HoldIdeal` :262, `HOLD_SLACK` :83, `HOLD_BOMB_CLEAR` :81; P3 `UpdateTableSpot` :860 | In P3 a late start puts tank and melee into the growing slime |
| 9 | Carrier's walk and everyone dodging it | 1,048 yd, 165 s | 826 yd, 132 s | 1.2%, 5 s | `PutricidePlague.cpp:306`, `PutricideDodge.cpp:152` | The plague jumps early; 23 deaths in 53 pulls today |
| 10 | Ranged and healers out of a slime, on to their place | 923 yd, 146 s | 571 yd, 92 s | 0.8%, 3 s | `FindPpDodgeSpot` `PutricideDodge.cpp:190`, branch `stand` | Two short walks for one long; the slime grows after them |
| 11 | Melee round slimes | 1,349 yd, 218 s | 408 yd, 74 s | 0.8%, 3 s | `RoundHold` `PutricideStands.cpp:467` | Slime ticks. The saved slime's size is behind most of it (Inference) |
| 12 | Melee away from a free cloud | 539 yd, 81 s | 332 yd, 52 s | 0.4%; 1.9% in transitions | `CLOUD_CLEAR` 15 yd `PutricideDodge.cpp:34`, :142 | A cloud that picks one of them at 5 yd: a catch in the first seconds started 11 wipes |
| 13 | Melee after him to the table | 441 yd, 60 s | 239 yd, 33 s | 0.2%; 1.3% in transitions | `MeleeHold` lets go while no add is up, `PutricideStands.cpp:453` | Nothing found |

Of 31,900 yd in a kill (4,460 bot-seconds), about 21,700 yd and 2,980 s are not needed or thrown.

## Not settled

- **Whether fewer sharers would hold in a transition.** The replay keeps the victims, the eruptions and the melee as they were. It says 10 called are not
  enough where the raid is strung out, and that standing closer does more than walking.
- The price of walking is a correlation within one bot's fight. Moments with walking may also be bad for other reasons.
- Which melee walks to the cloud and the ooze are worth their damage: the share they deal is estimated, a longer add life was not played through.
- The worth of the healers' seconds: at 35% healers out of the tank's reach cost 5 wipes (`ours.md`), there the walk itself is the need.
- `PutricideTargets.cpp` and the plague's walk were priced but their rules not traced line by line.

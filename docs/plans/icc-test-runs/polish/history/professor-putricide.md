# Polish history: Professor Putricide

Older rounds of [the polish log](../professor-putricide.md), oldest first.

## Round 1 (build `71cd04ca2`)

**Read:** both window reports (25n job 3, 25h job 4) and all six traces:
iccn1 A `631_3_professor-putricide_1796636680`, iccn2 B `631_4_…_1796636688`,
iccn3 C `631_11_…_1796590507`, icch1 A `631_22_…_1796591696`, icch2 B
`631_1_…_1796636672`, icch3 C `631_2_…_1796636666`.

**Deaths by the blow:**

- 25N A 2:55: Eruption 13, Expunged Gas 8, Transformation 8, melee 2.
- 25N B 7:08: melee 20, Eruption 7, one each Expunged, Transformation,
  Adhesive, Bloat.
- 25N C 6:08: melee 14, Eruption 10, Transformation 4, Slime 2, Goo 1.
- 25H A 2:38: Expunged Gas 11, Transformation 8, Eruption 8, melee 2.
- 25H B 2:23: Eruption 13, Transformation 9, Bloat 4, melee 2, Plague 1.
- 25H C 2:10: Expunged Gas 10, Eruption 7, Transformation 6, Bloat 5.

**Picked: Ooze Eruption, the stack arriving late.** A stack walk is a
combat walk; the stand's walk back books the same priority, and
`IsWaitingForLastMove` refuses an equal priority until the booking lapses.
`IccPutricideWalkAction::WalkTo` (`PutricideActions.cpp:62-85`) lowered a
booking only for the bot's own walk spot, so a stacker coming off its slot
waited. `--walks` over the six: 448 of 476 refused stack walks held 1-3 s,
almost all behind the stand. 25N A, victim Icnbap at 0:48.0: 13 walking, 13
held up. 25H C, Ichdar at 0:50.2: 12 walking, 11 held up; healer Ichdac's
stack moves were `r=wait`, `hpr` combat, from `hms` 2711 at 0:50.35 until
0:53.07, the eruption at 0:54.28.

**Fix:** `WalkTo` takes `takeOver`; with it, a booking of the walk's own
priority is lowered a step for the call and restored if the move fails.
Kite, plague and stack pass it (`PutricideActions.cpp:199, 224, 240`);
stand, dodge and abomination don't.

**Second, independent and small: the spit.** `PutricideAbomination.cpp:199-210`
spat on the first unslowed cloud in range. 25N A spat at 1:17.59 on a cloud
0.1 s old with no victim; the transition's Tear Gas landed at 1:18.31 and
held it, so Icnbal's bloat began at 1:37.34 unslowed, and Expunged Gas at 1:46.29 caught Icnbal at 6 stacks,
24 hit, 8 died. 25H C spat at 1:17.85 on no victim and at 1:39.38 on a
chase at 2 stacks. Fix: a cloud qualifies only with a victim above 2 stacks
(`CloudRepicking` false) and without Tear Gas 71618
(`SPELL_PP_TEAR_GAS_CREATURE`, `PutricideCommon.h`).

**Reader:** `--bursts` (the `--summary`) lists each eruption and Expunged Gas
with hits, deaths, damage range, victim and stacks; `--walks` counts refused
encounter walks by the walk holding them and stackers held up per victim;
`--abom` lists each spit cast with its cloud's chase. 26 tests pass.

**Next window should show:** `--walks` stack walks "held up" near 0 and few
stack, plague or kite rows held by the stand; `--bursts` more sharers per
eruption and fewer deaths from them in P1-P2; `--abom` every cloud spit
"chasing … at" 3 or more stacks, none "no victim"; on 25N no Expunged Gas
above 3 stacks on the first P2 kite.

**Previous verdict:** none, first round.

## Round 2 (build `6fb528b18`)

**Read:** both window reports (25n job 1, 25h job 2), all 60 traces through
`--walks`, `--abom`, `--bursts` and two scratch measures now in the reader as
`--reach`, plus where melee stand.

**Deaths by the blow,** per composition over its 10 pulls (all wipes, 25N
2:39-8:21, 25H 1:27-3:23):

- 25N A: Transformation 89, Eruption 83, melee 60, Expunged 40, Bloat 16.
- 25N B: Eruption 105, melee 64, Transformation 57, Expunged 30, Bloat 22.
- 25N C: Eruption 91, Transformation 61, melee 61, Expunged 35, Bloat 27,
  bomb blast 14.
- 25H A: Transformation 110, Eruption 105, melee 34, Bloat 30.
- 25H B: Eruption 94, Transformation 85, Bloat 34, melee 31, Expunged 26.
- 25H C: Transformation 86, Eruption 82, Expunged 44, Bloat 39, melee 36.

**Previous verdicts.** Walk takeover holds: stack walks first refused 25N A
44 of 1461, B 38 of 1112, C 46 of 1488; 25H A 25 of 538, B 46 of 589, C 38
of 553 (round 1: 448 of 476 refused walks held 1-3 s). P1 eruptions on 25N
killed 4 in 30 pulls (A 1, B 3, C 0), but 25H P1 eruptions still killed 214
(A 82, B 72, C 60) at a median 12-14 hit: walks start at once, yet start too
far. Spit holds: cloud spits 25N A 35, B 21, C 34, 25H A 10, B 9, C 12, all
on chases at 7-10 stacks, none on no victim. Expunged Gas still 13 bursts on
25N (105 deaths) and 15 on 25H (77); that is failure 4.

**Picked: Ooze Eruption, stackers too far** (560 deaths). The rings
(`PutricideStands.cpp:58-64` on `6fb528b18`) put healers and casters 12 yd
round the spot, hunters and overflow at 22: a victim on one side is 20-44
yd from the far side. `--reach` over all 60, stackers by distance to the
victim as the adhesive landed, hit:

| yd | 25N | 25H |
|---|---|---|
| 0-10 | 701/714 98% | 249/258 97% |
| 10-15 | 544/597 91% | 209/237 88% |
| 15-20 | 362/488 74% | 133/201 66% |
| 20-25 | 313/545 57% | 132/229 58% |
| 25+ | 218/1092 20% | 125/452 28% |

25N: 2125 of 3436 stack starts past 15 yd, 42% hit; 25H 882 of 1377, 44%.
The ooze takes a median 2.0 s. Example: iccn5 B `631_3_…_1796643938`,
Icnfay (melee) rooted at 0:52.16, eruption at 0:54.16: its 14 stackers
started 18.9-37.0 yd off, one arrived, 8 hit in all. Victims: 25N ranged
134, melee 127, healers 76, tanks 5; median hit 15 on ranged and healer
victims, 12 on melee.

**Fix (decision 9):** `PutricideStands.cpp`. Healers and casters take a hex
lattice 4.5 yd apart round an anchor 10 yd from the spot, kept 6.5-16 yd
from it (inside goo's exclusion): 19 slots, nearest the anchor first
(`GroupOffsets`); twelve fill a cluster 16.2 yd across at most, 8.2 yd
between two on average. Hunters and the overflow take a back row of 7 at 22
yd, 16 degrees apart. The core is the usable group slots nearest the
anchor, one per healer and caster (`AssignSlots`). The bearing, one of 16
(`pp.group`), is re-picked on a spot move or once the core reaches more than
2 slots past its size, counting bombs armed and puddles 2 yd wider
(`GroupCost`, `UpdateGroup`): nearest behind him among those within that
bound, else the tightest, on an unmoved spot only if more than 2 slots
tighter than the current (review: without that, a room full of puddles in
P3 would swing the whole group on every 1-slot change). Behind, because 83%
of melee within 12 yd of him stood 90-180 degrees off his tank (14 pulls
sampled), so melee victims sit near the group. The slots lie inside the probed 42 yd disk (at most 38 yd
from the centre), unprobed themselves: no Docker in this lane. Watch on
25H: a plague carrier's lattice neighbours (4.5 yd) sit inside the dodge's
5 yd trigger and step off until it leaves.

**Second, (b): not taken.** Gating the drink adds an exit and a 54 yd walk
back per puddle pair, and the spit's energy only comes from eating; taking
it now would also blur this fix's verdict, since eruption deaths fall with
health too. Next round's pick unless eruptions still lead.

**Reader:** `--reach` (stackers by distance to the victim as the adhesive
landed, and the share hit), `--spread` shows `pp.group`, slots read
`group`/`back`. 30 tests pass.

**Next window should show:** `--reach` median stacker distance under 12 yd
(iccn5 B on `6fb528b18`: 21.0) and 85%+ hit; `--bursts` median 17+ hit on
P1 eruptions (12-15 now); 25H P1 eruption deaths well under 214 in 30
pulls, 25N P2 eruption deaths under 286; `--spread` bearing changes about as
often as the spot moves; 25H Unbound Plague deaths (25) and `--dodges`
carrier rows not up much.

**Previous verdict:** walk takeover and spit both hold (above).

## Round 3 (build `3a80eba9f`)

**Read:** both window reports (25n job 1, 25h job 2); all 60 traces through
`--reach`, `--bursts`, `--spread`, `--abom`, `--adds`, the damage taken by
source up to the first death and each eruption death's health (now
`--wear`), and the abomination, puddles and clouds present per snapshot.

**Deaths by the blow,** per composition over its 10 pulls (all wipes, 25N
2:42-8:29, 25H 1:40-3:02):

- 25N A: melee 98, Eruption 68, Transformation 61, Expunged 27, Mutated
  Plague 19, Bloat 17.
- 25N B: melee 115, Transformation 61, Expunged 46, Eruption 43, Bloat 20.
- 25N C: Expunged 102, melee 72, Eruption 39, Mutated Slime 35,
  Transformation 28, Bloat 17.
- 25H A: Transformation 101, Eruption 71, Expunged 61, melee 26, Bloat 26.
- 25H B: Eruption 107, Transformation 75, melee 50, Expunged 29, Bloat 22.
- 25H C: Eruption 120, Transformation 65, Expunged 43, Bloat 36, melee 27.

**Previous verdict (the group).** Reach holds everywhere: stack starts past
15 yd 25N 1534 of 3947 (39%, rings 62%), 25H 654 of 1635 (40%, rings 64%);
stackers hit 73% and 74% (rings 62%). Median stacker distance 25N A 11.9, B
12.5, C 11.3 yd; 25H A 10.8, B 13.9, C 12.6 (iccn5 B on the rings 21.0). P1
eruptions median 15 hit on both (target 17 missed). Eruption deaths 25N A
83 to 68, B 105 to 43, C 91 to 39; 25N P1 eruptions killed 0 of 113. 25H A
105 to 71, but B 94 to 107 and C 82 to 120; 25H P1 eruption bursts killed
162 (rings 214). 25H Unbound Plague deaths 23 (25 before): not up.
`--spread`: spot spans a median 18 (25N) and 6 (25H) a pull against 26 and
7 bearings.

**Picked: Ooze Eruption, root cause the Transformation's wear** (Eruption
448 deaths, Transformation 391). With the stack fixed the victims no longer
die for lack of sharers: 25N P1 eruptions at a median 15 hit killed nobody,
while 25H ones at the same 15 killed 162. The eruption's own `dmg` row
gives the health before the blow: median 29% (25N, 152 deaths) and 33%
(25H, 314), 84% and 80% under half. Up to the first death Transformation
was 70% (25N) and 67% (25H) of the damage taken, 22.8k and 29.6k a second
against 27.0k and 33.7k healed. Example icch28 A
`631_58_…_1796653672`: Transformation ticked 46 of the first 63 s; the
1:03.3 and 1:07.3 eruptions hit 16 and 15 for 6.1-14.6k and killed 7, all
at 19-39% health before the blow.
The abomination is driven from the first tank hold to P3
(`PutricideAbomination.cpp:65-118` on `3a80eba9f`) and slashes once no
puddle is left (`:251-265`): 46% (25N) and 30% (25H) of the time up to the
first death it lived with no puddle and no cloud up. Classified: the
user's answer to round 1 question (b), decision 8.

**Fix:** `PutricideAbomination.cpp`. A driver is elected only while a
puddle's edge lies within 22 yd of the spot (`PuddleCrowds`, the back row's
reach); otherwise `st.driver` is empty and the bot plays its role (a tank
stacks and melees the adds). Riding, after the spit check, it exits once
no puddle is left at all, unless it holds a spit's energy while an
unslowed cloud lives; while any puddle is up it eats as before, the most
crowding first. Same path at 10 and 25, normal and heroic; a human
driver's abomination still holds the bots off the table.

**Second, small and independent: spot flapping.** In 3 of 60 pulls (iccn5
B, iccn13 A, iccn24 C) the spot swung between two spots every 0.5-1.5 s,
11-27 times, the group bearing with it (iccn24 at 6:22-6:42 between 11 and
12, the bearing 180 degrees each time). With no spot clear,
`UpdateSpot`'s fallback took the widest every scan, and two puddles growing
0.5 yd in turn swapped the ranking (iccn5 at 0:10.5: puddles 15.3 yd from
spot 10 and 15.1 from 14, both fouled). Fix: `PutricideStands.cpp`, the
fallback moves only when the widest beats the current by 2 yd.

**Reader:** `--wear` (up to the first death: damage taken a second by
source, healing, Transformation's uptime; eruption deaths' health before
the blow), in the `--summary` with `--bursts`. 32 tests pass.

**Next window should show:** `--wear` Transformation uptime up to the first
death well under 90% (25N) and 72% (25H), its share of damage taken under
67-70%, eruption deaths' median health up from 29-33%; Transformation
deaths under 150 (25N) and 241 (25H), eruption deaths under 150 and 298;
`--abom` an `exit` and a new `drink` per puddle pair. Watch: Regurgitated
Ooze casts (25N 131, 25H 42 in 30 pulls each) and Expunged Gas (175, 133)
for a rise from the lost energy, Slime Puddle and Mutated Slime deaths (4, 46) for puddles left
longer; `--spread` no A-B-A spot flip within 3 s (50 in 3 pulls).

**Previous verdict:** the group holds on reach; eruption deaths fell on 25N
and on 25H A, rose on 25H B and C, where the wear decides (above).

## Round 4 (build `d98c29b4a`)

**Read:** both window reports (25n job 1, 25h job 2); all 60 traces through
`--chases` (each bloat's start gap, spit, abomination energy, end and catch
gap; new), `--abom`, `--wear`, `--bursts`, `--spread`, the abomination's
lifetime and peak energy per ride, kite reversals and stalls per chase, and
a pure-pursuit sim of the kite disk.

**Deaths by the blow,** per composition over its 10 pulls (all wipes, 25N
2:03-5:29, 25H 1:34-3:12):

- 25N A: Expunged 115, Transformation 63, Eruption 38, melee 33, Bloat 23.
- 25N B: Expunged 138, Eruption 59, melee 33, Transformation 26, Slime 16.
- 25N C: Expunged 159, Eruption 55, Transformation 31, melee 30, Bloat 17.
- 25H A: Eruption 121, Transformation 69, Expunged 40, Bloat 30, melee 18.
- 25H B: Expunged 89, Eruption 61, Transformation 57, melee 37, Bloat 28.
- 25H C: Eruption 77, Expunged 73, Transformation 65, Bloat 30, melee 29.

**Previous verdict (the gate).** On its target it holds: Transformation
uptime up to the first death 25N A 46%, B 40%, C 46% (90% before), 25H A
40%, B 39%, C 42% (72%); its share of damage taken a median 44-52% (67-70%);
eruption deaths' health 25N A 31%, B 30%, C 39%, 25H A 42%, B 37%, C 33%
(29-33%). Transformation deaths 25N A 61 to 63, B 61 to 26, C 28 to 31, 25H
A 101 to 69, B 75 to 57, C 65 to 65; eruption deaths 25N A 68 to 38, B 43
to 59, C 39 to 55, 25H A 71 to 121, B 107 to 61, C 120 to 77. Watched cost:
Regurgitated Ooze casts 25N 131 to 71, 25H 42 to 44; Expunged Gas 25N A 27
to 115, B 46 to 138, C 102 to 159, 25H A 61 to 40, B 29 to 89, C 43 to 73;
25H Slime Puddle 4 to 37, 25N Mutated Slime 46 to 35; 25N median duration
6:02 to 3:39. One build, so no regression call, but the mechanism below is
direct. Spot fallback: 0 A-B-A flips within 3 s on either window.

**Picked: Expunged Gas** (614 deaths). Chases on 25N: 166 bloats; with no
spit on the cloud from 20 s before, 98, caught 42 (346 dead); spat 68,
caught 11 (73 dead). 25H: 138; unslowed 77, caught 21 (179 dead); spat 61,
caught 3 (23). 25N catch stacks: 6 killed 121 in 17 catches, 7 183 in 14, 8
38 in 3, 9 64 in 3, 5 or fewer 13 in 16.

Root cause, two parts. (1) The cloud reaches its kiter at 9.4 yd (median
snapshot gap before the catch; 25N 53, 25H 24, quartiles 9.0-9.7). With
that reach the sim (36 yd disk, cloud 8.05, kiter 7) catches the current
leg rule in a median 7.4 s (9.6 s with 5 s of Nitro Boosts, as the traces
show bots using), and a farthest-endpoint rule the same; real unslowed
catches median 7-10 s, d0 40-50 yd sooner (7.7 s). Kiters react in 0.22 s,
stall 3% of the chase, reverse legs 3+ times in 6 of 162 25N chases: the leg
rule is not the loss. Example iccn14 B `631_18_…_1796660211`: Icnoaj
bloated at 1:48.5 58.3 yd off, ran the wall at 17.5 yd/s, caught at 1:55.8
at 7 stacks, 20 dead. (2) Only the slow saves a chase, and the gate discards it.
`PutricideAbomination.cpp:247-252` exits once no puddle is left unless a
spit's energy is held while an unslowed cloud lives; before the first cloud
none lives. iccn5 B `631_2_…_1796660192`: ride 0:23.9-1:04.4 peaked at 92
(two spits); the 1:24.1 bloat ran unslowed, caught at 6 stacks, 4 dead; a
new ride at 1:33.9 had 0 energy at the 1:36.7 bloat, caught at 9 stacks
after 2.3 s, 18 dead. Abomination up at the first bloat: 25N 10 of 30, 25H
14 of 30.

**Classified: plan change.** Keeping the abomination up with a spit's
energy until the next cloud overrides the user's "drive only while puddles
crowd the spot". No strategy change this round.

**Question (round 4).** Putricide's cloud can't be outrun in his room: it
reaches its kiter at 9.4 yd, so an unslowed chase ends in 7-10 s at 6-7
stacks, killing 7-13 on 25N each time; only the abomination's spit saves it.
The round 3 gate (drive only while puddles crowd his spot) halved the
abomination's raid hit (uptime to the first death 90/72% to 44/40%,
Transformation deaths 391 to 311) but each ride exits with its spit unused:
the first banks 60-100 energy by 0:41-1:18 and leaves before the first cloud
at about 1:22. Expunged Gas deaths went 308 to 614, and 25N pulls end at
3:39 instead of 6:02. Options: (a) keep the gate, but a ride holding a
spit's energy stays mounted, slashing, until the next cloud's chase is spat
(likely up most of P1 again, energy still lost on other exits); (b) drop the
gate and drive all of P1-P2 as on `3a80eba9f`, then work the raid hit
through heal choice and, if needed, a fifth healer (decision 8); (c) keep
the gate and accept the catches. Recommended: (a), the smallest change that
targets the loss and keeps the gate's savings when no spit is banked;
`--chases` and `--wear` then show what the slows win against the hit.

**Reader:** `--chases` (each bloat: the gap to its cloud as it landed, the
first spit on it from 20 s before, the abomination's energy, caught / kiter
died / ran out / dropped, the gap at the catch; caught counts unslowed and
spat; a kiter revived earlier reads `died` too). Not in the `--summary`.
36 tests pass.

**Next window should show:** nothing new for Putricide until the question
is answered; a re-pull of this build checks the Expunged Gas and
`--chases` figures above for spread.

## Round 5 (build `d98c29b4a`)

**Read:** both window reports again (25n job 1, 25h job 2; round 4 changed
only the reader, so no newer window ran him); all 60 traces through the
merged `--chases` and `--abom`, with the new rides view below.

**Deaths by the blow,** the same 60 wipes as round 4 (25N 2:03-5:29, 25H
1:34-3:12):

- 25N A: Expunged 115, Transformation 63, Eruption 38, melee 33, Bloat 23.
- 25N B: Expunged 138, Eruption 59, melee 33, Transformation 26, Slime 16.
- 25N C: Expunged 159, Eruption 55, Transformation 31, melee 30, Bloat 17.
- 25H A: Eruption 121, Transformation 69, Expunged 40, Bloat 30, melee 18.
- 25H B: Expunged 89, Eruption 61, Transformation 57, melee 37, Bloat 28.
- 25H C: Eruption 77, Expunged 73, Transformation 65, Bloat 30, melee 29.

**Stop rules:** 0 of 10 clean in every composition. Expunged Gas is picked
for the second round (round 4 asked, this round builds), so not stuck.

**Previous verdict:** round 4 changed only the reader; with no newer build
the round 3 gate's verdict stands (holds on the wear, costs the spit).

**Picked: Expunged Gas** (614), the fix decision 24 orders. The merged
`--chases` reproduces round 4: 25N unslowed 98, caught 42 (346 dead), spat
68, caught 11 (73); 25H unslowed 77, caught 21 (179), spat 61, caught 3
(23). New `--abom` rides: 25N 110 (101 exits, 6 lost with the driver, 3 at
the pull's end), 61 exiting with 45+ energy and no cloud spat in their last
20 s (median 72); 25H 71 (65, 5, 1), 36 such (median 64). The chases that
followed those exits with no abomination up, unslowed:

| | chases | caught | dead |
|---|---|---|---|
| 25N A / B / C | 15 / 11 / 14 | 7 / 6 / 12 | 49 / 33 / 75 |
| 25H A / B / C | 6 / 12 / 9 | 5 / 5 / 3 | 11 / 60 / 21 |

A ride up with 45+ at the bloat yet no spit came 3 times in 175 unslowed
chases, so range and sight are not the loss.

Second cause, same gate: any slow on a cloud counted as spent. icch30
`631_55_…_1796660291`: Icigab spat the cloud chasing Icigat at 1:24.69; it
re-picked Icigag at 1:44.78 with its 20 s slow (a 20 yd/s missile) nearly
gone; Icigab, eating until 1:38 and at 99 energy, exited at 1:46.6 because
the old loop skipped a slowed cloud (`PutricideAbomination.cpp:213-217` on
`d98c29b4a`) and saw no unslowed one; the chase was caught at 6 stacks
after 8.8 s, 19 dead.

**Classified:** decision 24 (round 4's question), now a bug against it.

**Fix** (`src/Ai/Raid/ICC/Putricide/` only, no shared code):

- `PutricideAbomination.cpp:228`: `spitHeld` is 45+ energy while some live
  cloud is not covered or none is; with no puddle left the rider exits only
  without it (`:251`), and spits an ooze from 45 only without it (`:238`).
- `PutricideState.cpp:96` `CloudSlowCovers`: a slow covers a cloud while
  its remaining duration reaches the victim's bloat down to 2 stacks at 2 s
  a stack, 16 s for a cloud re-picking (2 stacks, the spit's and the melee's
  threshold).

**Review fix:** the exit dismisses the abomination and cancels a spit still
in flight (`Unit::CleanupBeforeRemoveFromMap`), and a held ride with no
puddle spits from 45-89, so it would exit the next tick and lose the slow. On
`d98c29b4a` and the two builds before, all 5 clouds still chasing after an
exit within their spit's flight ran on at 8 yd/s. The spit's cooldown stamp
now spans its flight (`PutricideActions.cpp` `SpitRecoveryMs`) and the exit
waits it out (`PutricideAbomination.cpp` `spitInFlight`); `--abom` marks a
spit an exit cancelled.

**Reader:** `--abom` lists each ride: first and last snapshot, peak and last
energy, how it ended (`exit` noted up to 3 s before, `died`, `phase 3`,
`pull end`, `lost`), and marks `holding a spit` an exit with 45+ and no
cloud spat in its last 20 s. Not in the `--summary`. 38 tests pass;
pb-check green.

**Next window should show:** `--abom` exits holding a spit near 0 (61 and
36), bar a riding tank leaving to pick him up, and no spit cancelled; `--chases` unslowed chases
with no abomination up well under 25N 62, 25H 56, so Expunged Gas deaths
under 412 and 202. Watched cost: Transformation uptime to the first death
above 44/40% and its deaths (120/191) and eruption deaths (152/259) up; on
25H slowed kiters die to their own bloat (47 of 61 spat chases), so Bloat
deaths (88) may rise. Judge per composition.

## Round 6 (build `a0320f695`)

**Read:** the 25n window report (job 1, which covers only the 2-pool rerun,
regenerated over all 30 pools with `raidtest.py report --pulls 1`) and the
25h one (job 2); all 60 traces, and the 60 of `d98c29b4a`, through `--abom`,
`--chases`, `--wear`, `--plague` and the new `--healers`; healer spells and
casts up to the first death.

**Deaths by the blow** (all wipes, 25N 3:17-9:18, 25H 1:33-2:57):

- 25N A: Eruption 89, Transformation 68, melee 46, Expunged 28, Slime 27.
- 25N B: melee 63, Expunged 62, Eruption 51, Transformation 48, Bloat 26.
- 25N C: Eruption 101, Expunged 53, Transformation 46, melee 39, Slime 37.
- 25H A: Eruption 153, Bloat 46, Expunged 36, Transformation 31, melee 24.
- 25H B: Eruption 108, Transformation 57, melee 41, Bloat 40, Expunged 34.
- 25H C: Eruption 118, Expunged 58, Bloat 39, Transformation 38, melee 20.

**Stop rules:** 0 of 10 clean in every composition. Ooze Eruption, the worst
failure (620 deaths), was picked in rounds 1, 2 and 3 and is still present:
**stuck**, so no strategy change this round.

**Previous verdict (the held spit), Expunged Gas by the blow from
`d98c29b4a`:** 25N A 115 to 28, B 138 to 62, C 159 to 53, holds; 25H A 40
to 36, B 89 to 34, C 73 to 58, partly. Exits holding a spit 25N 61 to 14,
25H 36 to 7; the three read (iccn3, icch11, and iccn10's cancelled spit,
one of 4 on 25N) were each a riding tank leaving to pick him up as the
main tank died. Unslowed chases 25N 98 to 63 (no abomination up 62 to
44), 25H 77 to 84 (56 to 67): in the two 25H pulls read the only ride
ended at 1:28-1:29 with 30-42 energy and no puddle called a new driver, so
the later chases ran in the wipe. First deaths, median per design: 25N A 1:41
to 2:39, B 1:30 to 2:19, C 2:08 to 2:47, every pull now into P2 (26 of 30
before); 25H A 1:02 to 1:03, B 1:15 to 1:05, C 1:04 to 1:03. Costs as
watched: Transformation uptime to the first death 25N 42-49% to 61-64%, 25H
39-41% to 62%; eruption deaths 25N 152 to 241, 25H 259 to 379; Bloat 25H 88
to 125.

**Did the hold move the first deaths?** On 25N, by about 50 s. On 25H no,
and they never were the cloud's: 12 of 30 pulls open on an Unbound Plague
carrier dying 7-15 s into its hold (icch19 Ichtau after 7 s, icch3 Ichdad
after 9 s), the rest on eruptions and Transformation at 0:51-1:27. The plan
needs to change for the heal deficit, not the cloud: the round 6 question.

**Root cause behind the stuck failure:** eruption deaths at a median 28-34%
(25N) and 39-43% (25H) health before the blow. Up to the first death 25H
took 40-44k a second against 29-35k healed (`--wear`, the report's six).
Heal choice holds: group heals, and priests' 642 wand shots came with the
raid at a median 100% health. Movement does not: with the raid's mean
health under 80% healers moved 70% (25N) and 72% (25H) of the time,
healing 10k and 13k a second standing against 5k and 7k moving; on 25H
standing against moving, paladins 18.2k against 8.8k, priests 12.0k
against 4.7k, shamans 12.0k against 5.9k, druids 13.1k against 11.6k.
Between an eruption and the next adhesive (median 4.0 s; 160 on 25N, 81
on 25H) healers moved 89% and 85%, walking back to a slot 50% and 46%: the
stack duty ends with the adhesive (`PutricideStack.cpp:40` `StackDuty`),
so `UpdateStand` (`PutricideStands.cpp:417`) walks each stacker back until
the ooze picks again. `d98c29b4a` shows the same (74%, 75% moving under
80%).

**Classified:** a plan change (where stackers stand between eruptions, or a
fifth healer), asked, not built.

**Reader:** `--healers`: up to the first death, each healer's time with the
raid's mean health under 80% and above, the share moving and the walks
owning it, its healing a second standing and moving; then healers moving
and walking back to a slot between an eruption and the next adhesive. Not
in the `--summary`. 41 tests pass.

**Next window should show:** nothing new until the question is answered; a
re-pull of this build checks the figures above for spread. With (a):
`--healers` walking back to a slot between eruptions near 0 and moving under
80% well below 70-72%, eruption deaths' health up from 28-43%, 25H first
deaths past 1:05.

## Round 7 (build `a0320f695`)

**Read:** the 25n (job 1) and 25h (job 2) window reports and the 25n
2-pool rerun (iccn24, iccn25), all on `a0320f695`, since round 6 changed
only the reader; `--adds` and `--healers` on icch1; the core's ooze AI.

**Deaths by the blow:** as round 6 (all 60 wipes; 25N led by Eruption 241,
Transformation 162, melee 148, Expunged Gas 143; 25H by Eruption 379,
Expunged Gas 128, Transformation 126, Bloat 125). The rerun: iccn24 (C)
4:23, 32 dead, first a healer to Transformation at 2:55 and the main tank
to his melee at 2:58, then Mutated Slime 13 and eruptions; iccn25 (A) 9:13,
32 dead, first a melee to Transformation at 4:06, the tail his melee 17
and Mutated Slime.

**Stop rules:** 0 of 10 clean in every composition. Eruption is stuck
(rounds 1-3), but the user answered round 6's question with decision 38,
so this round builds it.

**Previous verdict:** round 6 changed only the reader; round 5's verdict
stands.

**Picked:** Ooze Eruption (620) on players worn by Transformation. Root
cause (round 6): healers move 70-72% of their time with the raid under
80%, healing about half as much a second moving; between an eruption and
the next adhesive half that is the walk back to their slot, since the
stack duty ends with the adhesive and `UpdateStand` hands the slot back.
On icch1 the four gaps read moving 73%, walking back 36%. The ooze stops
where it erupts (`npc_putricide_oozeAI::SelectNewTarget`: stop, 1 s, then
the 3 s adhesive), so the stack stands at it.

**Fix (decision 38, every difficulty):** `UpdateStay`
(`PutricideStack.cpp:56`), run by the tick before `UpdateStand`, latches
`pp.stay` per bot: the ooze whose victim it stands on, or is, while it has
the stack role (`StackRole`, `:27`: alive duty bot, not the holder, a
rider, the kiter, a carrier or the driver; healer, ranged or tank). The
latch goes when that ooze dies or the bot leaves the role.
`UpdateStand` (`PutricideStands.cpp:436`) gives a staying bot a stand at
its own position (`STAND_STAY`), so it is always parked: the stand hold
owns its movement (heal reach, dodges, resurrect reach pass; reach and the
spell movers are blocked) and nothing walks it back. An in-flight stack
walk ends at the victim. The slot returns when the latch goes. A victim
with the role stays too, so the stack holds together.

**Reader:** `--healers`' eruption line adds `staying N%`, the gap time
healers held `pp.stay`. 41 tests pass.

**Next window should show,** per composition against round 6:
`--healers` walking back to a slot between eruptions near 0 (from 50% 25N,
46% 25H) and staying most of the gap; moving with the raid under 80% well
below 70-72% and more healing a second; `--wear` eruption deaths' health
above 28-34% (25N) and 39-43% (25H); 25H first deaths past 1:05;
Eruption deaths per pull down from 8.0 (25N) and 12.6 (25H). Watch:
`--reach` stackers hit at 70% or more (73-74% on `3a80eba9f`); Malleable
Goo deaths on 25N (stayers can sit outside the 16.3 yd goo exclusion);
hunters staying inside their minimum range of the ooze; a free tank's
damage on the ooze, since the stand hold keeps it from reaching melee.

## Round 8 (build `b377e9b0b`)

**Read:** the 25n (job 6) and 25h (job 7) window reports, all 60 traces
through `--wear`, `--healers`, `--reach`, `--chases`, `--abom`, `--bursts`
and `--plague`, the 55 of `a0320f695` through the first five; per pull the
phase steps, add spawns, deaths by phase and the first tank death; healer
positions round each first tank death.

**Deaths by the blow,** per composition (25N 2 kills, 58 wipes):

- 25N A: Expunged 80, melee 59, Eruption 44, Slime 32, Mutated Plague 25.
- 25N B: Expunged 99, melee 86, Transformation 26, Eruption 25, Bloat 20.
- 25N C: melee 134, Slime 46, Expunged 39, Eruption 33, Transformation 10.
- 25H A: Expunged 113, Eruption 104, Bloat 39, melee 17, Transformation 13.
- 25H B: Eruption 105, Expunged 72, Bloat 34, Transformation 33, melee 32.
- 25H C: Eruption 127, Expunged 86, Bloat 32, melee 27, Transformation 13.

**Stop rules:** 25N A and C 1 of 10 clean, the rest 0. Eruption stays
stuck; Expunged Gas is picked for its third round (4, 5, 8).

**Previous verdict (the stay):** walking back to a slot between eruptions
25N 48-50% to 0-2%, 25H 44-48% to 0-4%, staying 79-100%; moving with the
raid under 80% 25N 67-73% to 51-55%, 25H 64-80% to 49-54%; eruption deaths'
health 25N 28-34% to 42-57%, 25H 39-44% to 44-52%; eruption deaths as in
Fixes. First deaths 25N A 2:39 to 3:13, B 2:19 to 4:02, C 2:47 to 3:10; 25H
1:01-1:10 (1:03-1:05). Watched: `--reach` hit 64-73% (under 70% in 25N B,
C and 25H A, C), past 25 yd 26-38% of stackers (15-25%); Malleable Goo 18
to 21. Hunters' minimum range and a free tank's damage on the ooze not
checked.

**Picked: Expunged Gas** (489). 25H, 245 in the transition: in its first
50 s over the 23 transition pulls, 73 of 117 chases ran unslowed with
nobody riding, caught 20 (182 dead); 43 slowed, caught 4 (46). A ride
overlapped its start in 16 but ended in it spent: first rides exit at
1:18-1:57 with 6-42 energy, having spat the P1 ooze from 90 at about 0:52
and the first cloud at about 1:20, and the transition drops no puddle to
call a new driver. Over whole pulls, 25H chases with nobody riding 89 of
180, caught 26 (215 dead), against 67 and 12 (109) on `a0320f695`, where
more kiters died first. A plan change: the question.

25N: 134 of 218 came within 60 s of the first tank death: the riding assist
tank exits to pick him up holding a spit and the next chase runs unslowed
(iccn8 `631_128_…_1796722337`: Icniaa died 5:29.8, exit holding 84, caught
5:41 at 9 stacks, 24 dead; also iccn2, 5, 16, 20, 26). Those tank
deaths come with healers away: in the 15 s before, healer snapshots past
40 yd of the tank were 35-90% in iccn16, 8, 29, 26, 19, 30 (25H icch2, 5,
24: 75-83%), mostly under `pp.stay`. iccn8: all four healers stayed at
(4314, 3232), 56-65 yd from Icniaa at (4376, 3210), from 5:10 to 5:20; he
fell from 57% and died to three 20k swings as they walked back. Up to the
first tank death in any phase, healers past 38.5 yd of the player he hits: 25N
A 11.2%, B 10.9%, C 8.9%, 25H A 9.4%, B 12.3%, C 12.2% (`a0320f695`: 4.2-6.6%,
1.6-2.7%), 63-85% of it staying.

Root cause: `UpdateStand` gives a staying bot a stand at its own position
(`PutricideStands.cpp:436-440` before this round), wherever the ooze last
erupted; the stack drifts with victims picked inside it, and a staying
healer past `HealDistance` of the tank never picks him
(`PartyMemberToHeal.cpp:85-92`, +30 health). The doc's own rule (a healer
stand keeps its heal targets in range, raid-mechanics-lessons) is broken:
a bug in round 7's build.

**Fix:** `StaySpot` (`PutricideStands.cpp:181`): a staying healer whose
position lies past `HealDistance` - 4 (34.5 yd) of the player he hits
stands at that range on the line from him; other stackers, and healers
within it, keep their own position. Same code at 10/25, normal/heroic, a
human holder included. No shared code.

**Reader:** `--healers` ends with healers' time past 38.5 yd of the player
he hits up to the first tank death, and the share staying. 43 tests pass;
pb-check green.

**Next window should show:** that line under 5% (25N) and 3% (25H) with
staying near 0; fewer tanks dying to his melee in P2 (25N 11 of 30) and P1
(25H 8 of 30); 25N Expunged Gas within a minute of the first tank death
under 134; healers' movement with the raid under 80% not back up toward
70%. Watch `--reach` (64-73%) and eruption deaths.

**Questions.**

(a) The heroic transition. On 25H 23 of 30 pulls reach it with 0-6 dead
and lose a median 27 in 50 s to eruptions (246) and Expunged Gas (245):
one or two new oozes and a cloud join, and 73 of its 117 chases run with
nobody riding, since the ride ends in or before it under 45 energy and no
puddle falls in it to call a driver. Options: (1) on heroic, keep the ride
mounted from his 85% until P2 resumes, and spend its energy only on clouds
while P1 lasts, so it brings 45-90 into the transition; costs the raid hit
(25H 4.4k on 24 players every 2 s) through about 50 s more. (2) Keep the
gate.
Recommended: (1); `--chases` in the transition and its first 50 s deaths
judge it.

(b) The stay drops `--reach` hits under 70% in four compositions (64-73%,
from 76-83%), the State's condition to ask about backing it out; but
eruption deaths fell (25N 241 to 102) and 25N first deaths came 30-100 s
later with the first two kills. Recommended: keep it.

(c) A fifth healer on 25H (decision 8): first deaths still sit at about
1:05, but only 0-6 die before the transition, which kills the raid.
Recommended: not yet; ask again with (a)'s result.

## Round 9 (build `6e62e1cd2`)

**Read:** the 25n (job 8) and 25h (job 9) window reports; all 60 traces
through `--healers`, `--abom`, `--chases`, `--phases`, `--bursts`, `--reach`
and the new `--transition`; the 60 of `b377e9b0b` through the same for the
verdict; per pull deaths by the blow and phase, the first tank and healer
deaths, healers alive and within heal distance of the tank in the 15 s
before it.

**Deaths by the blow,** per composition (60 wipes):

- 25N A: Eruption 81, melee 51, Transformation 51, Expunged 41, Slime 33.
- 25N B: melee 86, Eruption 83, Slime 34, Expunged 29, Transformation 27.
- 25N C: Expunged 130, melee 54, Eruption 44, Bloat 29, Transformation 22.
- 25H A: Expunged 118, Eruption 103, Bloat 37, Transformation 19, melee 18.
- 25H B: Expunged 115, Eruption 72, Bloat 35, melee 27, Transformation 24.
- 25H C: Eruption 99, Expunged 86, melee 41, Bloat 35, Transformation 30.

**Stop rules:** 0 of 10 clean everywhere. Eruption stays stuck; Expunged
Gas is picked a fourth time, which decision 54 waives.

**Previous verdict (the clamp):** healers past 38.5 yd of the player he
hits, up to the first tank death, 25N A 12.1% to 5.5%, B 10.5% to 6.2%, C
10.1% to 6.1%; 25H A 9.7% to 3.4%, B 12.0% to 7.1%, C 13.1% to 7.1%, still
57-93% staying (target under 5% and 3%, staying near 0). Tank deaths to
his melee did not drop: 25N first tank death in P2 to his melee 21 of 30
pulls (11), and in 12 of them all four healers were already dead (3 of 11
on `b377e9b0b`, where the living healers spent 33-81% of the 15 s before it
past heal distance in 5); 25H in P1 10 of 30 (8). Healers die earlier
(first healer death 25N A 4:25 to 3:56, B 4:15 to 3:50) and more to
eruptions (25N 15 to 48), mostly while staying. 25N eruption deaths 102 to
208 and P3 reached 14 to 7, from one build: watched, not called. 25N
Expunged Gas within a minute of the first tank death 134 to 61. Moving with
the raid under 80% 25N 52-56% to 54-61%, 25H 49-55% to 48-57%.

**Picked: Expunged Gas** (519), its 25H transition part, by decision 54.
Over the 22 transition pulls, its first 50 s killed a median 25: Expunged
Gas 246, Eruption 166, Bloat 59. Of its 100 chases, 67 ran unslowed and
were caught 20 times (194 dead), 33 slowed and caught 4 (41). A ride was
mounted at 85% in all 22, still at 80% in 14 with 0-100 energy, and every
one exited 2-45 s after 80%, all but one before he resumed 40-51 s after
it; each had spat the P1 ooze from 90 (22 spits before 80%).

Root cause: `GetPpAbomPlan` spits the ooze from 90 at any phase
(`PutricideAbomination.cpp` ooze pick, before this round) and exits once no
puddle is left and no spit held, and the heroic transition drops no puddle
to call a driver back.

**Fix (decision 54):** `HeroicRideHeld` (`PutricideAbomination.cpp`): on
heroic, from his 85% through P1 and, in P2, while he is passive, the rider
never takes the no-puddle exit; `cloudsOnly` drops the ooze spit on heroic
P1. The pickup exit (no tank holding him) still runs inside the hold, and
the hold calls no fresh driver: a new abomination starts at 0. In the
transition the old rule holds: cloud first, ooze from 90. Same code at 10H
and 25H; normal unchanged. No shared code. Review: P2's first 2 s count as
passive (`phase2Ms`), since he turns passive only on the first damage past
80% and a scan between could drop the hold.

**Reader:** `--transition` (his 85%, 80% and resuming, the ride at 85% and
80% with its energy and end, P1 ooze spits, the first 50 s of chases and
deaths). 48 tests pass; pb-check green.

**Next window should show:** 25H `--transition` with a ride mounted from
85% through his resuming in every transition pull, no ooze spit before 80%,
45+ energy at 80% in most; more of the transition's chases slowed (33 of
100) and fewer dead to unslowed catches (194); its first 50 s deaths under
a median 25 and Expunged Gas there under 246. Watch 25H P1 eruption deaths
(71: 18, 22, 31), the P1 ooze now unslowed, and Transformation deaths (73)
with the ride up about 40 s longer. Also watch the clamp: 25N eruption
deaths (208) and healers' eruption deaths while staying.

**Question.** (a) Decision 54 on normal. On 25N 5 of 30 pulls lost 83 to
Expunged Gas in the minute after the normal transition (iccn12, 6, 25, 21,
24): the first ride spends 45 on the P1 ooze and 45 on the first P2 cloud
(in iccn12 and 24 just before Tear Gas froze that chase), then exits under
45 with no puddle, and the cloud's next chase runs unslowed (iccn12, 25,
24) or with a new ride's spit 7.6 s late (iccn21). Options: (1) run
decision 54 on normal too (hold from 85% until he resumes, about 20 s
after 80%; no P1 ooze spit, which killed 1-2 on 25N in P1); (2) keep
decision 24 on normal. Recommended: (1), by decision 30, since the
mechanic exists on normal; `--transition` on 25N judges it.

## Round guide (build `6e62e1cd2`)

**Read:** `professor-putricide.video.md` with its two sheet maps, the review's
section and "Outside the guides" lines; the 4 newest traces (25N
`631_216`, `631_215`; 25H `631_330`, `631_327`) through the new `--guide`.

**Tactics changed** (decision 62; same code at 10 and 25, normal and
heroic, with or without a human):

- Transition gate (`pp.gate`, `UpdateGate`): from 82% (P1) and 37% (P2)
  damage dealers hold off him while an ooze or cloud lives or an Unstable
  Experiment is landing (8.5 s) or due within 10 s, else push; 45 s cap.
  Held through `pp.brake`; the abomination slashes no boss meanwhile.
- The abomination is ridden all of P1-P2 (replaces decisions 24, 54, 60):
  no puddle gating, no no-puddle exit; the pickup exit stays; both adds
  slowed, a cloud first, an ooze from 90 or with no spit held.
- Eat the smallest (newest) puddle first, latched until gone.
- Stackers stand 1.5 yd off the ooze victim toward his table, so the
  eruption throws them toward the ranged.
- P1-P2 spot 18, 16 yd east (green side), back to it once clear; the group
  faces the room's middle. P3 starts on spot 13 (top left) and steps
  counterclockwise round the 16 yd ring, the group outward.
- Unbound Plague receivers: healers and ranged first, then melee, tanks.
- Hand of Protection (`icc putricide hand`): a paladin bot within 30 yd
  hands the elected DPS sharer, which then passes the share model, skips
  its button and taunts only once handed.
- Feign Death (`icc putricide feign`): a hunter rooted by an ooze within
  12 yd feigns; the ooze re-picks off a feigning victim.

**Dead code removed:** `HeroicRideHeld`, `HEROIC_HOLD_PCT`,
`PASSIVE_GRACE_MS`, `PuddleCrowds`, `CROWD_REACH`, `cloudsOnly`, the
no-puddle exit and the crowd-ranked eating pick (`PutricideAbomination.cpp`),
the old centre-first `UpdateSpot` (`PutricideStands.cpp`). No shared code.

**`--guide` baseline** (`6e62e1cd2`; 216, 215, 330, 327): transition FAIL,
cloud up at 80% in 216, 215, 327 (330 never reached 80%); ride FAIL 56%,
69%, 73%, 51%, first rides at 0:23; smallest puddle 25/27, 22/24, 6/6,
7/7; table side FAIL, median 114, 74, 96, 98 deg; green side FAIL 39%,
16%, 36%, 16%; P3 route n/a (no P3); Hand of Protection n/a (no share
taunt); Feign Death FAIL in 216 and 215, one rooted hunter each erupted on
without feigning; receivers pass 4/4 and 6/6 ranged on 25H.

**Next window should show:** `--guide` pass on every line a pull reaches:
no add or experiment at 80%/35% and `pp.gate` holding for seconds, not 45;
the first ride by 0:30, then 90%+ of P1-P2; every eat on the newest
puddle; table side under 45 deg; 50%+ of P1-P2 east of the middle; P3
starting on 13 and moving counterclockwise; no share taunt bare while a
paladin bot's hand was free; no eruption on a hunter with Feign Death
free. Against the four-healer baseline: Expunged Gas (519) and
eruption deaths (482) down, Transformation deaths (173) watched with the
ride up all of P1-P2 and a fifth healer.

**Questions.** (a) Raid covers: the guide's Divine Sacrifice on eruptions
and the P3 Divine Sacrifice and Aura Mastery (Shadow) rotation. Today only
the holy paladin's generic low-group trigger casts both at once.
`RaidDefensive` counts every member as hit, while an eruption hits only the
stack within 10 yd, so a correct eruption cover needs an additive "who is
hit" filter there (shared code: every boss using it is pulled again).
Recommended: add the filter and a P3 stagger in one shared-code lane after
this window, judged on eruption and P3 deaths. (b) The sheet's P3 order (a
Shield Wall fury warrior first, then tanks): taunts need Defensive Stance
and taunt DR makes a share cost two taunts. Recommended: keep tank holds of
2 with Hand-backed DPS shares between. (c) Healing Mutated Plague holders
first: needs a Putricide heal pick like Blood-Queen's mirror tank (decision
55), since decisions 45 and 58 keep the shared pick unchanged. Recommended:
build it only if the window shows tank deaths in P3.

## Round 10 (build `f1cd37a61`)

**Read:** window reports `w144-professor-putricide-25n-job9.md` and
`-25h-job10.md`, the window's `--guide` tally, `--summary` of 631_236
(25N kill) and 631_339 (25H); decisions 74-76, 108-110, 114, 122.

**Deaths by mechanic per pull:** 25N kills lose 0-4 (a P3 tank to his
melee, a Transformation or Bloat death); wipes are an Expunged Gas catch at
1:25-7:00 (pulls 1, 2, 4, 5, 6, 9, 10: 13-24 each), an eruption chain
(pull 3: 23), a Mutated Plague spiral (pull 15: 19), or P3 tank deaths and
the berserk at 9:15-10:40 (his melee 19-30 each in 12 pulls). 25H: a median
pull loses about 8 each to Expunged Gas and the Eruption and 5 to
Transformation, wiping at 2:20-4:28.

**Picked:** the round's decisions, no other failure. Checks first:

- 108: the adhesive's root has mechanic 0 (aura 26), so Blink's stun-and-
  root immunity (aura 77, purge by mechanic, `SpellInfo.cpp:1940`) leaves
  it; `Spell::CheckCast` tests a root only for charge, leap back and jumps
  (:6460, :6863, :6876), and Demonic Circle 48020 moves in its aura handler
  (`spell_warlock.cpp:929`). Both move the victim, rooted still: nothing
  built (question b).
- 110: the eruption is `SRC_AREA_ENEMY`, 10 yd, split over every unit hit
  (`SpellEffects.cpp:345`); pets carry Avoidance 32233/65220 (-90%). Traces
  imply 1-13 non-player sharers already (25H 631_339: 21 players hit, 32-34
  units; 25N 631_236: 13 and 17). Built.

**Fix** (one code path at 10/25, normal/heroic, with or without a human):

- 74 `pp.cover`: Divine Sacrifice from a Divine Guardian paladin within 26
  yd of the victim when the ooze is due within 3 s; P3 from 3 stacks, 3
  Divine Sacrifices to 1 Aura Mastery (Shadow aura holder). The class nodes
  blocked; the ICC resist aura's Shadow row wants Aura Mastery.
- 75 `Playerbots.IccPutricideSoulstone` (default 0): a warlock bot within
  28 yd soulstones a heroic Unbound Plague carrier, which then keeps clear
  (`stoned`) and gets no receiver.
- 76 `pp.healfirst`: healers heal the lowest Mutated Plague holder under
  medium health first, at most 2 other heals in flight.
- 109/122: opening spot 20 on a 31 yd wall ring (18-33) until the first
  puddles land, those kept as the reserve (`draw` past 10 yd, 5 under 45
  energy); P1-P2 spot 18 on the wall, moving along it; P3 waits on 30
  opposite his table with the last tank (`pp.waiter`), the brake on its
  threat, then the 16 yd ring from 16.
- 110 `pp.pet`: hunter and warlock pets, not the imp, on the chasing ooze.
- 114: Nitro only on a kite with its cloud within 15 yd unslowed, and on
  stack walks of 15 yd or more (a median 5 a pull spent on every kite leg).
- Shared, additive: the Putricide row in `ICCSeams.cpp`, the setting in
  `PlayerbotAIConfig.h/.cpp` and `conf/playerbots.conf.dist`.
- Reader: `--guide` lines for the wall puddles, wall drag, P3 wait, route
  from 30, eruption covers, P3 covers, holder heals, pets, Nitro and
  soulstones, each tested.

**New coordinates** (navprobe before the merge): wall spots k = 18..33 at
(4356.64 + 31 cos θ, 3211.78 + 31 sin θ, 389.40), θ = 22.5 (k - 18) deg:
18 (4387.64, 3211.78) home, 20 (4378.56, 3233.70) opening, 30 (4356.64,
3180.78) P3 wait; holder stands to about 41 yd off the centre, on 30 about
(4356.6, 3171.5).

**Next window should show:** the new `--guide` lines passing; 25H eruption
deaths (254) and 25N P3 tank deaths down; no Mutated Plague holding ending
in a death; Transformation watched with the reserve eaten last; Nitro
uses only on kites and stacks.

**Verdict on round guide:** see Fixes.

**Questions.** (a) Decision 75 names Mutated Plague, but every guide's
soulstone way is for heroic Unbound Plague, and a Mutated Plague holder's
death heals him like an expiry. Built for Unbound Plague behind the setting
(default off). Recommended: keep it so, and turn the setting on for one
25H window. (b) Blink and Demonic Circle move the rooted victim with the
root on, so they can't free it, only move the eruption. Recommended: blink
the victim toward the stack group's side, so fewer stackers walk; else drop
108.

**Answers** (2026-12-12): both as recommended. (a) The setting goes on for
one 25H window (decision 129). (b) Built on Custom after the merge
(decision 130): `icc putricide victim blink` (emergency, under Feign Death)
blinks a rooted mage bot 20 yd toward its stackers' centre when that is
over 20 yd off and the landing is clear of hazards; a rooted warlock bot
teleports to its Demonic Circle when the circle is 10 yd or more nearer
that centre and clear. Reader: `--guide` line "Blink toward the stack",
tested.

## Round 11 (build `f094c7a60`)

**Read:** window reports `w145-professor-putricide-25n-job9.md` and
`-25h-job10.md`; `--chases` and `--guide` over all 60 pulls of `f094c7a60`
and the 60 of `f1cd37a61`; round 10's commits `a28c30dc4`, `7493c0655`.

**Deaths by mechanic per pull:** 25N: Expunged Gas in 27 of 30 pulls, 18.4
a pull, mostly one catch at 7+ stacks killing 20-23 (631_155, 631_171,
631_240); then his melee 4.5 and Transformation 2.1. 25H: every pull wipes
in P1 (closest 78%): Expunged Gas 11.3, eruptions 6.8, Transformation 4.8.

**Picked, worst first:**

1. Kites (the regression). Nitro landed on 147 of 178 25N chases on
   `f1cd37a61` (3 caught) but 28 of 199 on `f094c7a60`; bare chases were
   caught 46 of 171. The stack-walk Nitro put 85 of 199 kiters on cooldown
   at the bloat (11 before); `PpKiteWantsNitro` (round 10,
   `PutricideKite.cpp`) fired only with the cloud within 15 yd. With him as a
   kite hazard, kiters at the wall reversed into the cloud: chases with a
   reversal 6 to 70 (37 caught), e.g. 631_171 1:21, caught at 8 stacks, 23
   died. Fix: `PutricideKite.cpp/.h` back to `a28c30dc4^`; the kite action
   uses Nitro on every kite, the stack walk none.
2. Re-picks near the raid: 27 re-picks and 6 spawns within 15 yd of a 25N
   cloud, e.g. 631_155 1:37 (22 died), 631_240 3:03 (spawn 8.5 yd, 23
   died). Only melee kept clear of a re-picking cloud (`HazardsFor`,
   `PutricideDodge.cpp`). Fix: every dodger keeps 15 yd, urgent while the
   cloud has no victim.
3. Divine Sacrifice: of 248 25N eruptions 75 were covered and 58 bare with a
   ready caster: not dealt 28 (mostly an ooze's first eruption at 0:41-0:46,
   the adhesive landing 0.4 s before it; `NextEruption` saw only oozes with
   a victim), out of reach 18, caster dead 16, dealt not cast 4. Fix
   (`PutricideCovers.cpp`): deal on the adhesive cast when a third of the
   living raid is within 15 yd of the ooze, reach measured to the ooze.
4. First puddles: in failing pulls he stopped at (4379.3, 3219.7), 24 yd off
   the middle, 14 yd short of spot 20: the holder's stand was set once on
   the table-to-spot line, but he comes up from the south behind the main
   tank. Fix (`PutricideStands.cpp` `UpdateSpot`): the stand is re-aimed
   from his position until he is within 10 yd of the spot.
5. Reader: rides counted to P3 failed 25H pulls whose driver died and the
   pickup exit ended the ride by design: now counted to the first pickup
   exit. Divine Sacrifice line: no eruption bare while a Divine Guardian
   paladin bot within 26 yd, at 50%+ health, not driving, had it off
   cooldown (the 50% share can't be met). New line "gas cloud kited": no
   catch above 2 stacks. Nitro line: kites only. Tested.

Not picked: the gate, green and stack side, smallest puddle, Feign Death,
Blink; the 25H transition kites with an empty abomination.

**Next window should show:** "Nitro on kites" passing every pull; "gas cloud
kited" failing at most the 10 25N and 20 25H pulls of `f1cd37a61`, 25N
catches above 2 stacks at 6% of chases or fewer; Expunged Gas back under
5 a 25N pull and 25N clean kills back near 8; no catch right after a re-pick
within 15 yd;
"Divine Sacrifice on eruptions" failing well under 28 of 60, first
eruptions covered; "first puddles at a wall" failing under 10 of 60.

**Verdict on round 10:** see Fixes: 25N A/B/C 2/2/4 to 0/0/0 clean, 25H 0
to 0 with the median 3:23 to 2:37; the kite changes regressed every
composition and are backed out; wall drag and pets hold.

**Questions:** none.

## Round 12 (build `f6aff54e5`)

**Read:** window reports `w147-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide` and `--chases` over all 60 pulls of `f6aff54e5`,
`--chases` over the 60 of `f1cd37a61`; snapshot, move, cast and note rows
round each catch, bare eruption and Feign Death miss.

**Deaths by mechanic:** see Status. 25N: Expunged Gas in 26 of 30 pulls,
a catch at 7 stacks killing 13-17; 25H wipes in P1 at 79-83%.

**Stop rules:** 0 of 10 clean everywhere. Kites are picked again under the
waiver round 9 recorded, for causes no earlier round touched.

**Verdict on round 11** (see Fixes): 25N A/B/C closest 9.7/60/43% to
36/34/36%, median 4:41 to 6:18, 0 clean; 25H 0, closest 78-79% to 79%.
Re-pick dodge holds (1 catch from within 15 yd); first puddles hold but 25H
C (5); Nitro mostly; the cast cover never fired.

**Picked, worst first:**

1. Kites, 48 pulls.
   - Rim bounce. Kiters started a median 25 yd off the centre (12 on
     `f1cd37a61`) with a median 38 yd gap (28), yet nearly every catch ends
     36 yd off, at the disk's edge; chases turning back on themselves 140,
     19 caught (124, 1 caught on `f1cd37a61`). 631_17 6:48.601: bouncing
     along the east wall between y 3201 and 3228, between reserve puddles
     at (4372.8, 3233.3) and (4388.7, 3184.3), caught at 7, 17 died. 631_10
     8:00.054: pinned by armed bombs at (4388.1, 3215.0), legs alternating
     (4392.55, 3214.35) and (4391.95, 3204.77), caught at 7, 13 died. Cause:
     `GetPpKiteLeg`'s strict pass takes any clear leg, so a puddle ahead
     turns the kiter back into the cloud's path. Fix (`PutricideKite.cpp`):
     forward clear legs (within 90 degrees of the last, away cosine above
     -0.2), then forward through puddles to a clear end (`puddle`), then
     any clear (`back`), then cross; the last direction dropped once the bot
     is no cloud's victim (`Scan`, `PutricideTick.cpp`).
   - Mid-cast start. 13 of 64 caught kiters were preparing a cast as the
     bloat landed; kites started a median 0.6-0.9 s late against 0.22 s.
     631_24 6:03.469 Starfire, 2.04 s, moved 0 yd, 6 died; 631_2 5:36.899
     Arcane Blast, 1.39 s. Fix: `WakeDuties` (`PutricideTick.cpp`)
     interrupts a cloud victim's preparing cast (`WakeFromCast`,
     `PutricideCommon.cpp`).
   - Nitro on a refused walk, 17 pulls: the kite pressed Nitro, then its
     combat-priority walk was refused behind the bot's own forced dodge of a
     re-picking cloud (631_10 1:28.983; 631_31 1:44.616, 2:46.640). Fix
     (`PutricideActions.cpp`): the kite walks forced and presses Nitro once
     the walk is accepted. Review: that forced leg outlives the bloat by up
     to 1.4 s and held off the old kiter's own dodge of the re-picking cloud;
     the dodge now takes it over.
2. Divine Sacrifice, 33 pulls. `AdhesiveCastLeft` read the ooze's generic
   slot, but the adhesive is a channel (AttributesEx 4) and prepares in the
   channel slot: no deal in 162 adhesive casts, so first eruptions at
   0:41-0:47 went bare (631_1: cast 0:39.020, eruption 0:42.093, 25 of 25
   within 15 yd). About 14 victim-path deals came 0.85 s before the eruption
   with the paladin mid-cast. Fix (`PutricideCovers.cpp`): read the channel
   slot while preparing; a dealt paladin whose preparing cast ends later
   than 0.5 s before the eruption is woken.
3. Feign Death, 10 of 39: rooted hunters preparing a cast. 631_18 Steady
   Shot from 3:42.724 (root 3:42.368, eruption 3:44.325); 631_38 Revive Pet
   (8.75 s) from 0:50.883, root 0:51.334, eruption 0:52.380; 631_5 a melee
   hunter erupted on at once. Fix: `WakeDuties` wakes a rooted hunter with
   Feign Death due, and a rooted mage or warlock with Blink or Demonic
   Circle due (Blink 4 of 52). Review: only 631_18, 631_38 and 631_43 missed
   it mid-cast. 631_31 2:49.444 was mid-Volley, a channel: `CanCastSpell`
   refuses any spell during one, so neither the trigger nor the wake fires;
   631_10 7:51.497 was a 65 ms root. The Blink misses are no cast either:
   631_16 0:59.379, 631_49 0:48.517 and 631_55 0:50.731 cast on while
   rooted, so Blink was never due by the bot's rule; `--guide` takes the
   stackers' centre at the root, the bot after they start walking in.
   Settle which is right before fixing either.
4. Smallest puddle, 19: mostly the reader, a twin landing past
   `PUDDLE_TWIN_MS` (1 s); now 5 s, tested. Real misses 631_42 3:12.9 and
   631_44 2:39.7 (after a new driver's drink): the eat latch keeps an older
   puddle once a newer pair lands. Left open.

**Not picked:** the gate, 31 of 37 (Fight model; 631_17: hold 1:13.7, push
1:58.85, 80% at 2:06.8 with an ooze up), next round reads why adds live 20+
s; table side 9, first puddles 9, green side 5, ride 1.

**Shared code:** none.

**Next window should show:** "Divine Sacrifice on eruptions" failing well
under 33, first eruptions dealt during the adhesive cast; "Nitro on kites"
passing every pull; `pp.kite` `puddle` legs and few `back`, catches above 2
stacks toward `f1cd37a61`'s 6% (25N 15%, 25H 14% now), kites starting
within 0.3 s even mid-cast; no Feign Death missed mid-cast (channels,
instant roots and Blink stay open);
"smallest puddle first" only on real misses. The enchant fix (decision 135)
lands in the same window, so damage and timings shift too.

**Questions:** none.

## Round 13 (build `f12edcb70`)

**Read:** window reports `w148-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide` and `--chases` over all 60 pulls of `f12edcb70`
and `--chases` over the 60 of `f6aff54e5`; move, snapshot (`hz`) and note
rows round each catch; add lifetimes and `pp.gate` holds; a pure-pursuit
kite simulation with reserve puddles (scratch).

**Deaths by mechanic:** see Status. 25N Expunged Gas in 25 of 30 pulls,
first at a median 4:29, a catch at 6-9 stacks killing 15-23; 25H first
deaths at a median 1:00 (Eruption), 1:13 (Slime Puddle), wipes at 76-88%.

**Stop rules:** 0 of 10 clean everywhere. Kites picked for the third round
running (11, 12, 13), under decision 54's waiver, for a cause round 12 left.

**Verdict on round 12** (see Fixes): 25N A/B/C closest 36/34/36% to
23/12/32%; 25H 79% to 78/78/76%. Divine Sacrifice and Nitro on kites pass
every pull at both difficulties; Feign Death halved; the kite ordering
failed: 25N kite pulls A9 B10 C9 to A9 B7 C9, 25H A7 B7 C6 to A8 B7 C7,
Expunged Gas 338 to 433.

**Picked, worst first:**

1. Kites, 47 pulls. All 76 catches ended past 34 yd off the centre, 48 of
   them after 5+ legs turning back (33 of 401 uncaught chases; 31 of 64 on
   `f6aff54e5`). 631_3 1:20.160 Icngai: east rim, y 3216-3233 ping-pong
   between the reserve puddle at (4385.6, 3238.5) and a pair at (4386,
   3210), caught at 6, 15 died. 631_4 2:53.103 Icncax: held 6 s at
   (4369-4371, 3245) by the reserve puddle, caught at 6. 631_19 4:19.094
   Icnyag: bombs at (4346.7, 3182.6) and (4349.3, 3178.7) on the south rim,
   caught at 9 after 2.8 s, 23 died. 631_56 1:20.065 Icifab: reserve puddle
   east, caught at 8, 23 died. Cause: `GetPpKiteLeg`'s `puddle` pass needs a
   clear end within 10 yd, and bomb gas counted as hard; a grown puddle or a
   pair spans more, so the planner fell to `back`, which flips each 3 yd
   replan and pins the kiter. The simulation, slowed cloud: the old rule
   catches 74 of 400 boxed chases (105 flip-heavy), a leg ending in a puddle
   0, with about 0.45 s in puddles. Fix (`PutricideKite.cpp`): puddles and
   bomb gas are soft, and a third forward pass `wade` takes a leg ending in
   them before `back`. Unslowed chases (no abomination 53, under 45 energy
   37) catch in about 5 s whatever the leg: not this fix. Reader:
   `--chases` counts kite legs heading back per chase and lists those with
   5+, tested.
2. The gate, 31 of 40. Every hold ran to the 45 s cap: adds die 1-8 s
   before the next cast, inside the fixed 10 s lead, so the gate went from
   an add to the next experiment until the cap pushed with an add up. The
   push needs 4-15 s (median 13.5) at the raid's add kill rate, so a 10 s
   lead also pushed too late when he was far from 80%. Fix:
   `TrackAddKills` (`PutricideTick.cpp`) takes the last add living 5 s+ as
   its max health over its life; `PushLeadMs` (`PutricideTargets.cpp`)
   leads by the time that rate needs to bring him to 80% or 35%, plus 1 s,
   30 s at most, 10 s before any add died. Replayed on these traces, 6 of 46
   holds push before the cap, each by estimate reaching 80% before the next add
   (631_2, 631_4, 631_7, 631_11, 631_14, 631_19); the rest still meet the
   cap, the add cycle leaving no window.

**Not picked:** first puddles 11, table side 10, green side 9, the P3
route 6, Feign Death 5, Blink 5, plague holders 5, ride 3, smallest puddle
2; 25H's main tank dying at 1:00-1:10. Next round reads them worst first.

**Shared code:** none.

**Next window should show:** `pp.kite` `wade` legs where `back` ones were,
`--chases` chases turned back 5+ times well under 54 (25N) and 27 (25H),
catches above 2 stacks under 52 of 282 and 24 of 195, Expunged Gas well
under 433 on 25N, Slime Puddle deaths not rising; holds pushing before the
45 s cap in some pulls and "no add at a transition" under 31 of 40;
Divine Sacrifice and Nitro still passing every pull.

**Questions:** none.

## Round 14 (build `5d8570dba`)

**Read:** window reports `w149-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide` and `--chases` over all 60 pulls; for each catch
above 2 stacks the rides, drivers and tank deaths round it; Slime Puddle
and Bloat deaths by whether the victim held a bloat; kite legs by branch
(scratch).

**Deaths by mechanic:** see Status. 25N: Expunged Gas in 13 of 30 pulls
(25 before), the worst catches 631_10 5:27 and 631_29 2:56 (23 dead each),
631_1 2:38 (20); his melee, Eruption, Bloat and Transformation spread over
every pull; 22 of 93 Mutated Slime deaths were kiters. 25H: first deaths to
Eruption, Transformation and Unbound Plague at 0:38-1:30, wipes at 1:40-4:01;
15 of 78 Slime Puddle deaths were kiters. His opening swing killed a melee
in 8 pulls: the feral druid at 2.6-2.9 s from full health (25H 50-59k,
631_31, 631_35, 631_42, 631_48, 631_50, 631_59; 25N 631_16, 45k) with
`feral charge - cat` vetoed by `icc opener hold`, and 631_41's warrior at
6.4 s (86k). Not root-caused.

**Stop rules:** 0 of 10 clean everywhere. The kites were picked in rounds
11, 12 and 13 and still fail 22 pulls: **stuck**, so no change this round.
State's waiver came from decision 54, the heroic transition ride, not a
stuck waiver; a waiver in decision 51's form is queued to the user.

**Verdict on round 13:**

- Kite legs (wade): hold for their cause. Chases turned back 5+ times 25N
  54 to 2, 25H 27 to 0; legs `wade` 174 and 80, `back` 69 and 36. Catches
  above 2 stacks 25N 52 of 282 to 16 of 333, 25H 24 of 195 to 7 of 200;
  kite pulls 25N A9 B7 C9 to A5 B6 C4, 25H A8 B7 C7 to A1 B4 C2; Expunged
  Gas 433 to 138 and 261 to 77. Costs watched: Bloat deaths 25N 77 to 149
  (kiters now escape the cloud but die before the chase ends, 187 of 333
  chases), Mutated Slime 26 to 93 (22 kiters), 25H Slime Puddle 61 to 78
  (15 kiters).
- Gate lead: partly. No add at a transition 31 of 40 to 23 of 36 (25N A8
  B6 C8 to A7 B5 C6, 25H A3 B4 C2 to A2 B1 C2). 2 holds pushed before the
  cap (iccn21 19.9 s, iccn27 17.3 s), both clean, as the replay's 6 of 46
  foresaw; the other 34 met the 45 s cap.
- Nitro on kites passes every pull; Divine Sacrifice 0 to 7 (one build:
  watched).

**Tried on the kites:** round 11 kept every dodger 15 yd off a re-picking
cloud (re-pick catches to 1, held) and backed out round 10's Nitro budget
and boss hazard; round 12 woke kiters from casts and pressed Nitro once the
forced walk was accepted (17 pulls to 0), both held, but its forward legs
through a puddle to a clear end failed (48 to 47 pulls); round 13 waded
into puddles and bomb gas before turning back (held, 47 to 22).

**What remains:** 23 catches, 216 dead. 17 came after the ride ended (153
dead): 15 at a tank death, its rider exiting to pick him up or dying, 2
with the driver lost. 631_1: main tank dead 2:25.203, exit 2:25.401, bloat
2:38.462 caught 4.9 s later at 8 stacks, 20 dead. 631_10: main tank dead
5:26.892, the bloat on the dismounted tank 4.2 yd from the cloud, caught at
10 stacks 2.0 s later, 23 dead. 25H 631_34, 631_44, 631_52, 631_58 the
same at 1:22-1:59. A new abomination starts at 0 energy (631_23 4:32,
631_8 6:55). The rest: 631_29 2:56.900, a bear tank bloated at the west
rim (x 4322) 19.3 yd off the cloud, `wall` legs of 2-4 yd, caught at 10
stacks after 2.0 s, 23 dead (the rim box); 631_20 5:28 spat at +2.7 s from
36 energy, turned back 6, 15 dead; 631_6 in P3; 631_41 under 45 energy;
631_12 and 631_18 killed nobody. First tank death 25N median 5:20
(2:25-10:00), 25H 2:14 (1:22-3:36). With the waiver, the next kite round
starts at those tank deaths.

**Not picked (stuck):** the gate 23, first puddles 17, table side 10,
green side 9, Divine Sacrifice 7, Feign Death 5, P3 route 4, smallest
puddle 3, Blink 3, plague holders 2, ride 2, P3 far from the table 1.

**Shared code:** none; docs only.

**Next window should show:** nothing new; the code is `5d8570dba`'s.

**Questions:** the queued kite waiver (Open questions).

## Round 15 (build `852104884`, round 13's code)

**Read:** window reports `w150-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide`, `--chases`, `--abom` and `--transition` over all
60 pulls; per exit the tank death before it and that tank's health after;
the abomination's health, damage taken and heals per ride; kiters' heals and
healer reach per chase; gate state time per 25N pull; the Blink failures;
631_9's late spit; 631_6's boxed chase (scratch).

**Deaths by mechanic:** see Status. 25N, first death a median: Bloat 1:34
(29 of 30 pulls), Transformation 3:18, Eruption 3:53, Mutated Slime 4:45,
his melee 5:32 (every pull), Expunged Gas 5:54 (12 pulls); four wipes at the
berserk (iccn2, iccn13, iccn22, iccn21). 25H: Unbound Plague 1:01, Eruption
1:08, Bloat 1:26, Expunged Gas 1:55 (8 pulls), his melee 2:01; wipes at
79-88% after 1:57-4:13.

**Stop rules:** 0 of 10 clean everywhere. The kites' stuck rule is waived
(decision 165); no other failure was picked three rounds.

**Verdict on round 13 (a second build):** kite legs hold: chases turned back
5+ times 25N 4 (1 caught), 25H 0. Catches above 2 stacks 25N 16 of 333 to
14 of 361, 25H 7 of 200 to 9 of 195; Expunged Gas 138 to 137 and 77 to 126.
Gate partly: 23 of 36 to 24 of 38. Nitro passes every pull; Divine Sacrifice
7 to 6.

**Picked, worst first:**

1. The gate, 24 of 38. Root cause unchanged: adds die 1-8 s before the next
   cast and the push needs 4-15 s, so holds meet the cap. Any fix changes
   the tactic: question 3.
2. Kites, 20 pulls. Of 66 exits, 54 came 0.0-0.3 s after a tank died with a
   soulstone and stood up 0.2-0.6 s later: 631_33 (icch2) Ichcaa dead
   1:42.708 (Soulstone Resurrection removed), the rider Ichcab exits
   1:42.906 at 100 energy, Ichcaa back 1:43.139 and takes the boss 1:43.613,
   Ichcab bloated 1:43.878 with no abomination, caught at 7, 21 dead. 17 of
   the 23 catches (164 dead) followed such an exit: icch1, 2, 5, 8 (2), 16,
   28, 30; iccn5, 8, 9, 20, 23, 28 (2), 30. Cause: `RiderExits`
   (`PutricideAbomination.cpp`) counts tanks off `MembersOnMap`, which
   drops the dead, so a tank lying dead for 0.4 s reads as none. Fix:
   `UpdateRising` keeps each dead tank with `PLAYER_SELF_RES_SPELL` or a
   resurrection request and when it was first seen; `RiderExits` waits while
   one is under 3 s old (a human may take a moment to accept). One code
   path; a tank that stays dead still gets its exit. Review: `RiderExits`
   reads the dead tanks live too, a death the 200 ms duty refresh has not
   seen yet counting as rising: 59 of the 64 exits at a tank death came
   under 200 ms after it.
3. Kites, the late spit. 631_9 (iccn11) 3:01.908: the driver drew the
   reserve and slashed with 93-100 energy while the cloud chased 46-58 yd
   off; `GetPpAbomPlan` spits only within 45 yd and in sight, else falls
   through to eating or slashing, so it spat at 3:09.020 and the catch
   killed 17. Fix:
   with the spit off cooldown and 45 energy, a cloud it would spit on that
   is farther or out of sight makes it drive at the cloud (`close`) until
   the spit is in range.

**Not fixed:** 631_6 (iccn6) 8:02.578, a kiter boxed at the rim between
hard hazards (Malleable Goo cast 8:02.061 and 8:02.885) turned back 12
times and was caught, 18 dead; one pull, more cases needed. Blink 7: in
631_54 0:52.775 the stackers' centre stood 20.4 yd off while the mage
finished a Fireball, under 20 yd 1 s later; the other six not root-caused.
First puddles, table side, green side, Feign Death, Divine Sacrifice, P3
route: not read this round.

**Shared code:** none. Reader: `--abom` names the tank death up to 2 s
before an exit and its rise within 5 s (`tank_rises`), tested.

**Next window should show:** `--abom` exits right after a tank death that
stood up within 1 s gone (54 of 66 on `852104884`), fewer rides ending
`exit`; `close` notes before spits on far clouds; catches above 2 stacks
well under 23, Expunged Gas well under 137 (25N) and 126 (25H), the kite
check failing well under 20 pulls; first rides and Nitro still passing.

**Questions:** the three in State: heal the kiter first (yes), heal the
abomination (yes, under 50%), the gate on heroic only (yes). Answered: plan
decisions 180-182.

## Round 16 (build `347e9b710`, round 15's code)

**Read:** window reports `w151-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide`, `--abom` and `--chases` over all 60 pulls; per
exit the tank death and rise before it; the abomination's Slime Puddle
damage by its duty and puddle; the Feign Death and Blink failures with
their roots, casts and auras (scratch).

**Deaths by mechanic:** see Status. 25N first death a median: Bloat 1:41,
Transformation 2:56, Mutated Slime 3:11, Eruption 4:00, his melee 4:45,
Expunged Gas 5:51 (7 pulls).

**Stop rules:** 0 of 10 clean everywhere. The kites' stuck rule is waived
(decision 165); no other failure was picked three rounds.

**Verdict on round 15:** holds. No exit follows a tank that rose within
1 s (54 of 66 to 0; 3 exits came 2.2-2.6 s before a rise); every exit now
comes at a real tank death, 24 of them holding a spit. `close` duties show.
Catches above 2 stacks 23 to 19 (25N 10, 25H 9), Expunged Gas 137 to 62
(25N) and 126 to 59 (25H), the kite check 20 to 18 pulls.

**Picked, worst first:**

1. Kiters, decision 180. `GetPpHolderHeal` (`PutricideHeals.cpp`) took
   only Mutated Plague holders. Fix: `GetPpHealFirst` also takes each
   cloud's victim below full health (the engine cuts a heal on a full
   target mid-cast, which would loop), lowest health first under the same
   reach, sight and 2-heal rules. Reader: `kiters healed` fails on a bloat
   ending in the kiter's death; `plague holders healed` counts only
   healers that named a holder.
2. The abomination in puddles, decision 181. A puddle hits by centre
   distance; the eat drove to its puddle's centre and the slash to the
   target's feet, neither looking at other puddles, and with nothing to do
   it parked where it stood. By duty, damage taken not eating 16% (25N) and
   12% (25H), from other puddles while eating 14% and 15%. Fix
   (`PutricideAbomination.cpp`): stay put where clear of every puddle but
   the meal (grown 1 yd), else drive to the nearest spot clear by 1 yd
   more on 2 yd rings inside the kite disk: inside the meal's edge and
   nearer its centre than any other, within melee reach less 1 yd of the
   slash target, else 16 yd of it; `leave` out of a puddle when idle.
   Reader: `--abom` splits Slime Puddle damage by the duty noted before
   each tick; `abomination out of puddles` fails at 10%+ off the meal.
3. The gate, decision 182: `UpdateGate` holds only on heroic; the reader's
   check reads n/a on normal.
4. Feign Death 12 of 43. 7 were reader misses: an adhesive landing within
   the ooze's reach erupts the same tick, before any `aura` row; the check
   now needs the hunter rooted 1 s before. The other 5 (icch2, icch21,
   iccn1, iccn7, iccn15) all followed a paladin's `hand of protection on
   party` on the rooted hunter, which blocks Feign Death. Fix: that class
   node blocked while live, as Rotface and Saurfang do; sharers get theirs
   from `icc putricide hand`.
5. Blink 8 of 56. 3 were roots under 1 s, now skipped by the check. Of the
   other 5, icch14 and iccn18 had the straight landing in a puddle. Fix
   (`PutricideStack.cpp`): try the bearing turned 0, ±22.5 and ±45 degrees,
   taking the first landing inside the room, off every hazard and 5+ yd
   nearer the stackers' centre. Not fixed: icch9 and iccn11 sat on the
   20 yd line (the reader's centre against the bot's), icch26's cast was
   refused, not root-caused.

**Not fixed:** kites 18 pulls (not read per catch); the heroic gate 7 of 9;
green side, wall puddles, table side, P3 route, holder heals, Divine
Sacrifice, smallest puddle, ride: not read this round.

**Shared code:** none. Reader and tests: the kiter and puddle checks, the
gate, Feign Death and Blink changes above.

**Next window should show:** `--guide` abomination out of puddles under 10%
off the meal in most pulls, `leave` duties, the abomination outliving
P1-P2; `pp.healfirst` naming kiters and bloats ending in the kiter's death
well under 224 of 362 (25N) and 154 of 191 (25H); no `pp.gate` hold on
normal, the heroic gate unchanged; Feign Death 0 and Blink 3 or fewer;
kites, catches and Expunged Gas no worse than above.

**Questions:** none.

## Round 17 (build `ab30657c7`, round 16's code)

**Read:** window reports `w152-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide` over all 60 pulls; per chase on `347e9b710` and
`ab30657c7` the end, the slow, the abomination, the gap at the landing, the
kiter's bloat damage, heals and `pp.healfirst`, immunities; the
abomination's Slime Puddle damage by duty and source puddle (scratch).

**Deaths by mechanic:** see Status. 25N wipes mostly end in one Expunged
Gas burst of 9-23 deaths (median first death 5:06), 25H in eruptions.

**Stop rules:** 0 of 10 clean everywhere. Kites waived (decision 165); no
other failure picked three rounds.

**Verdict on round 16:** see Fixes. Heal first named kiters in 255 of 274
slowed 25N chases and 32 of 48 unslowed; kiter deaths in slowed chases 197
to 129 (25N), Bloat deaths 168 to 97 (25N) and 109 to 73 (25H). The
driver's `leave` and slash spots hold; drawing the reserve does not.

**Picked, worst first:**

1. The Expunged Gas regression (kite check 33 of 60 pulls, was 18). 25N
   catches 10 to 24 (25H 10 to 10): early ones (under 4 s) 3 to 6, late
   ones 7 to 18, 15 of those from gaps of 30+ yd. Unslowed chases were
   caught 6 of 38 on `347e9b710`, 16 of 48 on `ab30657c7`. 21 of 24 caught
   kiters had a healer putting them first; 13 had taken bloat damage past
   their health. Example: 631_22 (iccn22) Icnwag 2:34.977, abomination at
   27 energy, no spit; ticks of 10.2k, 10.5k, 8.1k, 6.9k (35.7k on 26.4k
   health) healed through by Riptide, Holy Shock, Greater Heal, Holy
   Light; caught 2:43.168 at 6 stacks, 16 died; unhealed it dies at the
   third tick, 2:40.969. Cause: decision 180 as built,
   `HealFirstCandidates` taking every cloud's victim. Not the Hand of
   Protection block (1 of 64 chases with its hand on the kiter caught on
   `347e9b710`, at 4 stacks), not the driver's spots (spit share 96-97% of
   chases with the abomination on both builds), not Blink (mages rooted by an
   ooze only). Fix (`PutricideHeals.cpp:35`, `:82`): a kiter is a candidate only
   while its cloud carries Regurgitated Ooze.
2. Ice Block on a kiter: 631_20 (iccn20) Icnuat 3:28.685, slowed, Nitro,
   at 24% casts the class `ice block` (`GenericMageStrategy.cpp:146`,
   critical health) at 3:34.764, the kite walk refused (`blocked`) from
   then, caught 3:38.505 at 6 stacks, 11 died, the mage unhurt. 5 of 22
   chases with an Ice Block on both builds were caught. Fix: `icc putricide
   kiter ice block` blocks it while `IsPpKiter`
   (`PutricideDefinition.cpp:123`).
3. The 10-man reviewer note: `HEALS_ENOUGH` 2 lets both 10-man healers
   take one kiter for a 20 s slowed chase. Fix (`PutricideHeals.cpp:41`,
   `:109`): on a kiter, fewer than half the living healers but the kiter
   (rounded down, at most 2): 25-man 2 as before, 10-man 1, none when the
   kiter is one of two healers or one healer is left. Holders keep 2.

Fixes 1 and 3 narrow decision 180: Open questions.

**Not fixed:** the abomination drawing its reserve inside the twin (fight
model; a spot past the 36 yd disk wants navprobe); slowed-chase kiter
deaths (121 of 274 25N); the 6 early 25N catches; the heroic gate 10 of
10; green side, wall puddles, table side, ride, P3 route, opening swing.

**Shared code:** none. Reader: `--chases` marks `healed first` and `ice
block` per chase; `kiters healed` counts deaths with a spit on the cloud
in the 20 s before, the rest apart; tested.

**Next window should show:** `--chases` no `healed first` on an unslowed
chase (25N 32 of 48) and no `ice block`; 25N catches above 2 stacks back
toward 10 (24) and Expunged Gas well under 259; kiter deaths under a
slowed cloud no worse than 121 of 274 (25N) and 84 of 127 (25H); Bloat
deaths up a little from 97 (25N), the unslowed kiters dying again.

**Questions:** decision 180 as narrowed (State).

Answered: decision 180 as narrowed, plan decision 199 (yes).

## Round 18 (build `eb505e4c1`, round 17's code)

**Read:** window reports `w153-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide` and `--chases` over all 60 pulls; per slowed
chase the kiter's path, heals and healers within 38.5 yd; catches by the
abomination's state; its Slime Puddle damage by duty, eats by energy and
deaths; P3 route spots; stack side bearings (scratch).

**Deaths by mechanic:** see Status. 25N first deaths a median 2:33 (Bloat),
wipes ending in eruptions and his melee; 25H in eruptions and
Transformation from 1:01.

**Stop rules:** 0 of 10 clean everywhere. Kites waived (decision 165); no
other failure picked three rounds.

**Verdict on round 17:** holds at 25N and 25H, every design (Fixes).
Heal first on an unslowed chase 25N 1 of 49, 25H 0; no Ice Block. 25N
catches above 2 stacks 24 to 17 (13 unslowed, 4 whose slow ran out), 25H
6; the kite check 33 to 20 pulls. The kiters left to die under a slowed
cloud stay the worst failure: 25N 119 of 242, 25H 107 of 138; Bloat
deaths 97 to 106 and 73 to 110.

**Picked:** kiters dying under a slowed cloud (`kiters healed` 56 of 60).
In early slowed chases (3 or fewer dead) 25N kiters that died had a median
0 healers within 38.5 yd and fewer than 2 for 66% of the chase, survivors a
median 2.25; 25H 1.5 against 4. Example 631_10 (iccn11) Icnlal 2:58.813:
bloated 41 yd off its cloud with healers 9-23 yd away, its Nitro and
straight-away legs put it 35-44 yd from them within 2 s and 55-66 yd by
3:03; healed 7.4k, it died 3:04.9 with the slowed cloud 34 yd behind.
Cause: `GetPpKiteLeg` (`PutricideKite.cpp:73`) legs straight away from
every cloud, and `WakeDuties` (`PutricideTick.cpp:227`) cuts every kiter's
cast, a healer kiter's too.

Fix: while Regurgitated Ooze covers the chase, or the driver's spit at the
cloud is in flight (`NotePpSpit` from an `AllSpellScript` cast hook, any
driver, kept to its landing),
`SlowedKite` (`PutricideKite.cpp:212`) stands (`hold`: the kite action
yields, so the bot casts) while the gap stays 16+ yd for 1 s or its cast
plus 0.5 s; else it takes, of 18 headings, the 10 yd leg keeping that gap
at four samples that ends nearest the second-nearest healer (heal distance
less 8, 2 yd steps), then most away (`reach`). `PpKiterCastSlackMs` lets
a kiter's cast run while it ends 0.5 s before the gap closes to 16 yd.
Unslowed chases keep the old legs. A pursuit sim of this build's slowed
chases (400 trials): catches 25 to 25, the share with 2 healers in reach
median 36% to 100%.

**Not fixed:** the driver eating at full energy (question); the P3 route
stepping 7 spots on (Open failures 5); first puddles at a wall, green
side, table side; the heroic gate at its cap; 25N catches in P3 and after
the abomination died (no spit left).

**Shared code:** `ICCScripts.cpp` registers the spit hook (review);
it filters on the abomination's entry. Reader: `pp.kite` branches `hold` and `reach`;
`--chases` marks each chase's share with 2 healers in heal reach and
prints the slowed chases' median, overall and where the kiter died;
tested. On `eb505e4c1` 25N 47% (died 39%, others 59%), 25H 53% (died 53%,
others 50%): on 25H reach does not separate deaths, so its gain is
uncertain.

**Next window should show:** `pp.kite` `hold` and `reach` on slowed
chases; `--chases` slowed heal-reach median above 47% (25N) and 53%
(25H); kiter deaths under a slowed cloud under 119 of 242 (25N) and 107 of
138 (25H), Bloat deaths under 106 and 110; catches above 2 stacks at most
17 (25N) and 6 (25H), none from a `hold`; Expunged Gas no worse than 124
and 46.

**Questions:** the driver at full energy (State).

## Round 19 (build `72e8bfe59`, round 18's code)

**Read:** window reports `w154-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide`, `--chases`, `--abom` and `--transition` over all
60 pulls; per slowed catch the kiter's legs, eruptions and Nitro; `pp.phase`
steps against his health; the abomination's Slime Puddle damage by duty and
energy (scratch).

**Deaths by mechanic:** see Status. 25N wipes run long (median 8:38) and
end in his melee and Mutated Slime; 25H in Expunged Gas and eruptions.

**Stop rules:** 0 of 10 clean everywhere. Kites waived (decision 165); no
other failure picked three rounds.

**Verdict on round 18:** holds at 25N and 25H, every design. Slowed chases
had 2 healers in reach a median 85-100% per pull (47%, 53%); their kiters
died in 37 of 184 25N chases (119 of 242) with none caught, 51 of 186 25H
(107 of 138) with 12 caught; `kiters healed` 56 to 36 pulls; Bloat deaths
106 to 48 (25N), 110 to 56. 25N catches above 2 stacks 17 to 9, all
unslowed, Expunged Gas 124 to 49. 25H catches 23 (11 unslowed), Expunged
Gas 46 to 254 over pulls nearly twice as long under the zone buff.

**Picked:** the user's decisions 215 and 217; the agreed polish (Aspect of
the Wild, burst on the adds, no push while an experiment is due); and two
bugs.

1. Mutated Plague's removal heals him over 35%, and `Scan`
   (`PutricideTick.cpp:89`) took the phase from his health, so the bots went
   back to P2: iccn8 (631_10) phase 3 at 6:35, 2 at 8:18, 3 at 8:36, 2 at
   8:38, Icniag made driver at 8:18 (`pp.driver`), the spot back on the
   wall ring, swaps stopped (they need phase 3), and on heroic the gate
   could hold. 11 of 60 pulls (iccn8, 11, 13, 15, 17, 24, 27; icch6, 21, 25,
   27); the reader also counted those steps as 80% crossings in 4 heroic
   gate fails.
2. An eruption threw a slowed cloud's kiter into it: icch12 Ichmaj on
   `hold` at 2:13.04, 22.7 yd off its cloud, hit 2:13.30 on Ichmae's ooze,
   thrown 9 yd toward it, caught 2:14.25 at 10.6 yd. `SlowedKite`
   (`PutricideKite.cpp:226`) kept clear of puddles, gas, blasts and goo
   only. Review: the two other catches cited are not this. icch28 Icieaw
   was thrown 27 yd into the cloud by the 1:49.26 eruption, 0.1 s before
   its bloat landed (1:49.37, caught 1:51.34), so no kite rule reaches it;
   icch20 Ichvau, hit 2:25.61, moved 0.5 yd and was caught 5 s later.

**Fix:**
- 215: `UpdateSlotHealers` (`PutricideStack.cpp:66`) keeps two healer bots
  that are not busy elsewhere nor an ooze's victim, lowest guids first,
  kept while they qualify (`pp.slotheal`); `StackRole` skips them.
- 217: `GetPpAbomPlan` (`PutricideAbomination.cpp:387`) skips its eat or
  draw while 4 more energy would overflow its maximum; it slashes or leaves.
- `IccPutricideResistSchools` asks Shadow and Nature: a hunter keeps Aspect
  of the Wild.
- `AddSC_IccPutricideBotScripts` calls `AllowBurstOnAdds` for 37697 and
  37562.
- `UpdateGate` (`PutricideTargets.cpp:169`): the 45 s cap releases add
  holds only; a due experiment holds until one is cast after the cap, then
  through its 8.5 s landing.
- Bug 1: `st.phase` never falls back; `pp.phase` notes it (`NoteDuties`)
  instead of his health, and the lust window reads it.
- Bug 2: `EruptionZones` (`PutricideKite.cpp:120`), 15 yd round every other
  rooted victim: `hold` not inside one, `reach` legs neither ending in nor
  crossing one, `IsPpKiteLegSafe` refusing a slowed leg under way that
  ends in or crosses one (crossing added in review).

**Not fixed:** the reserve twin while drawing; the P3 route stepping 4-7 on
past three fouled spots; the spot leaving 18 along the wall once fouled;
iccn10's plague holder death with no relapse (Icnkaa at 5 stacks); 25N
unslowed catches in P3 or after the abomination died.

**Shared code:** `BurstCooldowns.cpp`/`.h`: the add list is a static set
with `AllowBurstOnAdds` (startup only, the Yogg-Saron entries unchanged).
Reader: `phase_rises`, so the gate line reads rises only; a `healers off
the ooze stack` guide line (each eruption missing 2 living healer bots;
iccn8 on `72e8bfe59` fails 8 of 13); `--abom` Eat Ooze casts over 96
energy (iccn8 33 of 174); tested. Docs: the boss doc, the ICC README's
resist schools, `consumables-and-burst.md`.

**Next window should show:** `healers off the ooze stack` passing and
`pp.slotheal` written; `--phases` never stepping back; P3 route and plague
holder fails under 21 and 18, Mutated Plague deaths under 50 (25N);
`--abom` next to no Eat Ooze cast over 96 energy, puddle fails under 41; no
slowed kiter thrown into its cloud by an eruption while kiting (an
icch28-like throw before the bloat stays possible); heroic gate fails under
10; Transformation
deaths under 70 and 141. Kept: slowed heal reach median 85%+, slowed kiter
deaths at most 37 of 184 (25N) and 51 of 186 (25H), 25N catches above 2
stacks at most 9, Expunged Gas at most 49 (25N).

**Questions:** 10-man slot healers (State).

## Round animated (decisions 235-243, baseline `50b75b0cb`)

**Read:** brief round 2, `tactics/professor-putricide.md` (38 rows),
decisions 225-243; `--guide` on 631_22 and 631_17 (25N) and 631_59 and
631_51 (25H) of `50b75b0cb`; `raidtest.py report` for that build; Eat Ooze
and Mutated Slash counts, Bloodlust against Tear Gas, cloud cast rows
(scratch).

**Built:**
- 235: puddles grouped into pairs by first sight (`UpdateEating`; `RoleOf`
  in `PutricideState.cpp`): the newest pair `Held` 35 s or until
  the next shows, then its `Store` trimmed (`trim`) to a 5 yd leftover;
  `Old` pairs eaten whole; the meal is the edible puddle whose edge is
  nearest the spot (`PutricideAbomination.cpp`).
- 236: spot 22 (4356.64, 3242.78) from the pull, the clear spot nearest
  the table after a fouling (`TableSpot`, `UpdateSpot` in
  `PutricideStands.cpp`); an eaten puddle fouls only within radius + 5; the
  holder's flank stand beside an eaten puddle within 10 yd (`FlankStand`);
  group 3-12 yd round anchor 6, back row 18.
- 237 (heroic): `PreStacking`/`PreStackPoint` (`PutricideStack.cpp`) at
  (4356.30, 3250.90, 389.40), else the spot; a transition's slowed kite
  ends its legs nearest the stack, eruption zones off
  (`PutricideKite.cpp`); melee keep a victim-less cloud until 1.5 s into its
  bloat cast (`CloudHittable`, `Add::early`).
- 238: P3 `bounce`: no receivers (`UpdateReceivers`), no carrier hazard
  (`HazardsFor`), carriers keep slots and stack; the P3 pack 2.5 yd apart,
  anchor 14, 10-17 yd. The pass stays at tick 8.
- 239: spot 34 (his table) in P3 with the drink stand as tank stand;
  `icc putricide pain suppression` (`GetPpPainTarget`, `PainProtector` in
  `PutricideTanks.cpp`), its cut in `CanShare`.
- 240: `GetPpVictimBlink`: away from an ooze 15+ yd off, 20 yd, 5+ yd
  farther; the circle 10+ yd farther.
- 241 was built in round 19.
- 242: slash whenever in reach (`PpAbomPlan::slash`); no heroic ooze spit
  under the gate; normal lust once he resumes after 35%, else 30 s in
  (`IccPutricideBurstWindow`, `resumedMs`).
- Tunables (243): leftover 5 yd, pass tick 8, 1.5 s; decision 199 as is.

**Answers replaced:** 9 (236), 109's reserve half (235), 122 (236 and
239), 130 (240); the boss doc's rows cite them `(through 50b75b0cb)`.

**Skipped:** the feral stack-taker (Growl needs Bear Form), Vanish and
Divine Shield on the ooze, color-only picks, the sunder split, Revitalize
(Rejected).

**Dead code removed:** the reserve (`reserve`, `RESERVE_*`, `draw`),
`StackGroupCentre`, `HomeSpot`, `NearestClearSpot`, `NextRouteSpot`,
`SpotCandidate`, `routeStarted`, `RING_SPOTS`, `ROUTE_START`,
`WAIT_RING_BEFORE`, `PP_SPOT_GREEN`/`OPENING`/`P3_WAIT`, the old group
radii; the reader's eat order, green side, route, wall drag, P3 wait and
old Blink lines with their constants.

**Review fixes:** `CloudHittable` first let melee stay on a heroic cloud at
2 stacks with a victim; now only a victim-less one. Melee then hit every
heroic cloud's re-pick and left the pre-stack for a cloud 45 yd off: now
only a transition's first pick (`pickedClouds`) that they reach by 1.5 s
into its bloat (`FreshCloud`, also their target over the ooze). The P3
pack is heroic only; Pain Suppression's planned cut drops from the share
model inside 1.2 s until it lands. `--guide` 235 also fails with no `trim`
by pair 3, 237 counts melee within 15 yd of a new cloud never hitting it,
239 takes Penance casters as priests.

**`--guide` baselines** (631_22, 631_17 25N; 631_59, 631_51 25H):

| Line | 631_22 | 631_17 | 631_59 | 631_51 |
|---|---|---|---|---|
| 235 pairs held | 38/39 early | 27/32 | 33/33 | 22/23 |
| 236 by his table | 3%, 16 yd | 3%, 16 | 8%, 16 | 9%, 17 |
| 242 slash eating | 1/16 | 2/8 | 1/30 | 0/7 |
| 242 no spit 82/37 | n/a | n/a | pass | 2 spits |
| 237 stacked | n/a | n/a | 6 yd, 65 off | 8/66, 6/72 |
| 237 kited through | n/a | n/a | pass 1 yd | 12, 14 yd |
| 237 melee off cloud | n/a | n/a | pass | pass |
| 239 P3 by table | n/a | 64 yd | n/a | 80 yd |
| 239 Pain Suppression | n/a | n/a | n/a | pass 1/1 |
| 238 P3 bounce | n/a | n/a | n/a | 4 passes |
| 242 lust after gas | no lust | 1.1 s in | n/a | n/a |
| 240 Blink away | 1 stayed | pass | 1 stayed | 3 stayed |

**Next window should show:** every decision line passing where it applies:
no early eat and `trim` written; 50%+ of P1-P2 within 30 yd of his table,
the ranged 15 yd or less from him; 80%+ of in-reach eats slashing; no ooze
spit at 82-80% or 37-35%; the heroic stack 4 yd or less spread within 15
yd of him, the kiter within 10 yd of the victim, no melee hit 2.5-3 s into
a pick, melee near a transition's new cloud hitting it; his first P3 swing
within 10 yd of his table; Pain Suppression or a hand on every share; no
P3 pass walk; 25N lust after the gas; no mage staying. Watch: Mutated
Slime (25N 225) with the tank beside eaten puddles, eruption deaths in the
denser group, Expunged Gas on heroic melee. Back-outs: the leftover to 3
yd if Mutated Slime rises past 225 (25N); the 1.5 s to 1.0 s if a heroic
catch follows a pick within 15 yd of a melee bot.

**Shared code:** none. **Questions:** State 1-3.

## Round 20 (build `bb27ea40b`, round animated's code)

**Read:** window reports `w157-professor-putricide-25n-job3.md` and
`-25h-job4.md` (30 valid pulls each); `--guide` over all 60; the new
`--puddles` over them and the 60 of `50b75b0cb`; scratch counts of eats,
slime hits by puddle age, energy, slot healers' distance to victims, Blink
landings.

**Deaths** (25N, 25H): Mutated Slime/Slime Puddle 337, 359; Transformation
174, 153; Eruption 136, 204; his melee 119, 70; Expunged Gas 64, 43; Bloat
41, 39. Wipes 2:04-4:39, none under 72%.

**1. The puddle flood** (abomination out of puddles 59, 236 60, heroic
pre-stack 16 of 16). A puddle grows 0.67 stacks a second; an eat takes 3,
and the driver ate about 25 a minute on both builds (2374 25N eats in 30
pulls of median 3:10; 4718 in pulls of 5:58). A pair held 35 s reaches 30
stacks: trimming both to 5 yd takes about 16 eats, their leftovers regrow
47 stacks per 35 s (about 16 more), and older pairs still go whole: about 1
eat a second against 0.42. `--puddles`: 58 of 293 25N puddles gone by the
pull's end, 25H 43 of 273 (`50b75b0cb` 410 of 574, 398 of 536); 13903
stacks grown against 6676 eaten (25N; 15561 against 13382); live at 2:00 a
median 6.5-7 (2), the biggest at 28 yd; the abomination over 96 energy in
18-28% of its snapshots, where 217 stops eats. Player slime hits came from
puddles 50-90 s old, 27-29 yd from their centres. The spot leaves 22 as
they foul it (631_75: 22, 24, 20, 25), so 236 fails, and the heroic
pre-stack falls back to a far spot (631_95: him at (4353, 3179)). The
leftover size, the only number 243 lets the lane tune, can't close a 2.5x
gap. Question 1. Round animated's back-out (leftover to 3 yd past 225
Mutated Slime) is met at 337 but not applied: see Rejected.

**2. Healers off the ooze stack** (48). The group's slots lie 3-12 yd off
the spot, so a victim among them puts its ooze within 10 yd of a slot
healer: 631_93 0:45, the victim 4 and 8 yd from both; a healer promoted to
slot healer as one became the victim stood 4 yd from it (631_63 2:43). Fix:
a slot healer's hazards (`HazardsFor`, `EruptionHazards` in
`PutricideDodge.cpp`) gain 12 yd round the point 4 yd from each ooze's
victim toward its ooze, cutting a cast (`eruption`); `IsSlotHealer` leaves
`PutricideStack.cpp`'s anonymous namespace. The ooze erupts within 5 yd of
its victim, 10 yd round itself. A preparing cast runs no triggers, so
`WakeDuties` (`PutricideTick.cpp`) interrupts a slot healer's cast inside
one (review: 329 slot healers stood in one at the landing on `bb27ea40b`,
eruptions a median 2.9 s later).

**3. 240 Blink** (20 of 38 on the old reader). Of 21 mages staying, 10 had
no 20 yd landing in the room 5 yd farther at any bearing (at the wall, the
ooze from inside); of the other 11, 9 had every landing up to ±45 degrees
under an estimated puddle. Fix: `BLINK_OFFSETS` adds ±67.5 and ±90
(`PutricideStack.cpp`); the reader no longer fails a mage with no landing in
the room by its geometry: 11 of 42 fail.

**Reader:** `--puddles` (above); `--wear` counts Slime Puddle; 242 slash
n/a with no eat in reach (9 pulls failed on 0 of 0); 240 as above. Tests.

**Verdict on round animated** (by mechanic, both modes alike): 235 pairs
held 60 of 60 as built, but the room floods (above); 236 fails 60 (3-9% of
P1-P2 by the table before and after); 237 pre-stack 16 of 16, kited through
12 of 14, melee off a picking cloud 28 of 30; 242 slash 39 of 52 (0-2 of
7-30 before), no ooze spit 16 of 16, lust 0 of 1; 240 11 of 42; 238 and
239 unreached.

**Next window should show:** `healers off the ooze stack` failing at most
15 of 60, with slot healers' `pp.dodge` `eruption` rows; 240 at most 5
mages staying with a landing in the room, every jump landing farther. The
flood, 236 and the pre-stack stay until question 1. Back-outs: the
eruption dodge off if Eruption deaths pass 160 (25N) or 240 (25H) or the
slot healers' healing a second (`--healers`) falls by a fifth; Blink back
to ±45 degrees if a jump lands no farther from its ooze.

**Shared code:** none. **Questions:** State 1.

## Round 21 (build `fffd5c2d1`, round 20's code)

**Read:** window reports `w158-professor-putricide-25n-job3.md` and
`-25h-job4.md` (30 valid pulls each); `--guide` over all 60 on the old and
new reader; `--bursts` and `--healers` over them and the 60 of
`bb27ea40b`; scratch counts of slash ranges, kiter killing blows, slot
healers' seats and the pre-stack.

**Deaths** (25N, 25H): Mutated Slime/Slime Puddle 349, 339; Eruption 186,
248; his melee 159, 81; Transformation 106, 147; Expunged Gas 56, 26;
Bloat 34, 35. All wipes, closest 65% (25N A) and 78% (25H C).

**1. The puddle flood** (abomination out of puddles 60, 236 59, heroic
pre-stack 10 of 11, kiters healed 41). As round 20 found: 58 of 282 25N
puddles gone by the pull's end (25H 40 of 272), a median 7 live at 2:00;
the new 252 line fails all 60, a held pair at 30-32 stacks as the next
lands. The fouled spot leaves 22, in heroic ending on 30 (4356.6, 3180.8):
the pre-stack fell back to it, 28-82 yd from him at his table. Slowed
kiters died boxed in: Mutated Slime 54 and Bloat 47 of 129 killing blows.
Fix, decision 252: `UpdateEating` (`PutricideAbomination.cpp`) keeps its
meal while it lives, else takes the smallest puddle, the edge nearest the
spot breaking a tie; the pair tracking, `RoleOf` and `trim` go
(`PutricideState`, `PutricideTick.cpp`); `PuddlesEaten` counts every puddle
eaten in P1-P2 while someone drives, so `SpotFouled` clears each by 5 yd
and `FlankOf` sets the holder square to any within 10 yd of the spot
(`PutricideStands.cpp`).

**2. 242 slash while eating** (23; 11 under the new reach). 13 of 19
sampled misses had a cloud 3.8-6.9 yd off while the kill pick, the ooze,
stood 25-35 yd away; the rest an ooze about 6 yd off, past melee reach,
which the reader's 8 yd counted in. Fix: eating, the slash takes its kill
pick in reach, else any ooze, cloud, then him (not while passive or the
gate holds) in reach (`SlashInReach`).

**3. Healers off the ooze stack** (22). 20 hits were slot healers stepping
out too late: a victim picked near the ooze erupts 0.6-1 s after the
landing, short of the 12 yd step. 28 were stacking healers, failing only
once a seat was lost: in 631_73 priest 544107 died at 2:11.2 and held its
seat in Spirit of Redemption until 2:26.2. Fix: `BusyElsewhere`
(`PutricideStack.cpp`) counts a bot under Spirit of Redemption (27827)
busy, so it neither stacks nor holds a seat. The late dodge is a Known gap.

**4. First puddles at a wall** (19). Under 236 the group reaches 12 yd in
from spot 22, so the first pair lands 19-28 yd off the middle against the
line's 24. Not a bot fault: question 1.

**Reader:** `252 pairs eaten as they land` replaces `235 pairs held`; the
242 slash reach is 5.5 yd for an add, 8 for him. Tests.

**Verdict on round 20** (25N, 25H): healers off the ooze stack 48 to 22
(26 to 12, 22 to 10), short of 15; Blink 11 to 8 (4, 4), short of 5. The
Eruption back-out is met (186 past 160, 248 past 240) on one build only,
inside the older builds' range (25N 72-182, 25H 146-290); `--bursts`:
eruptions a pull 6.6 to 7.5 and 8.4 to 9.1, sharers each 10.3 to 9.4 and
9.1 to 8.9, deaths each 0.77 to 0.83 and 0.83 to 0.92; healers' healing a
second up to the first death 4.39k to 4.22k and 6.06k to 5.89k, not a
fifth. Kept: no trend yet, and the flood thins the stack.

**Next window should show:** 252 passing in most pulls (0 of 60),
`--puddles` a median 2 or fewer live at 2:00 (7); the abomination's
puddles, 236 and the heroic pre-stack passing in most (0, 1, 1 of 11);
Mutated Slime under 349 (25N), Slime Puddle under 339 (25H); kiters healed
under 41; 242 slash at most 5 (11); healers off the ooze stack at most 15
(22); 240 at most 5 (8). Back-out: the eruption dodge off if Eruption
deaths pass 160 (25N) or 240 (25H) again. No retunes.

**Shared code:** none. **Questions:** State 1-3.

## Round 22 (build `7f46b4b07`, round 21's code)

**Read:** window reports `w159-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide` over all 60; scratch counts
of P3 tank distances with their `pp.brake` notes, stacks per application,
transition energy and bloat slows, cloud health over time, Gas Variable
damage by target, catches by phase.

**Deaths** (25N, 25H): his melee 301, 117; Mutated Plague 270 (25N, 15
pulls); Expunged Gas 81, 434; Mutated Slime/Slime Puddle 78, 21; Eruption
46, 140; Transformation 30, 97; Bloat 20, 79; Choking Gas Explosion 41
(25N). 25N killed twice (B: iccn2, 3 deaths; iccn11, 2), closest wipes
0.2% (A) and 4.7% (C); 25H closest 30%.

**1. The off-tank out of taunt range** (new line 24, plague holders healed
23; Mutated Plague 270 and his melee 301 on 25N). In P3 the tank not
holding him stood past 30 yd of him 20-78% of the time in nearly every
25N pull; at 69 of 277 25N applications after the first no other tank bot
was within 30 yd 1.5 s before, so `SwapTaunter`'s `CanTaunt` (`PutricideTanks.cpp`)
found no taker and stacks peaked at 4-8 (the guides: never 4). In iccn10
(631_10_…1797621676) Icnkam took him at 6:19, the share went to Icnkah at
6:38, Icnkaa took him back at 6:41.5 and held 3 to 8 stacks while Icnkam
sat braked (`pp.brake` 1, `pp.target` brake) at (4388.8, 3234.9), 34-57 yd
off: the brake blocks follow and pickers, the holder drags him to the
spot, and nothing walked the off-tank after him. Fix: `ReachSpot` in
`UpdateStand` (`PutricideStands.cpp`): in P3, not passive, a bot tank
neither holding nor waiting, 24+ yd off him, takes `STAND_REACH`: of 16
points on a 13 yd ring round him, the one nearest it within 42 yd of the
centre and 2.5 yd clear of its `HazardsFor`, held until within 16 yd. 13
yd stays inside goo's 16.3 yd exclusion.

**2. Gas cloud kited** (42; 25H 28, 25N 14). 25H: the transition cloud
lives 60-80 s with only the Gas Variable half on it; the Gas Variable
ranged put 26.3M on him and 9.9M on the cloud over 29 transitions, the
slowed kiter drifting 35-50 yd from the stack. Its first bloat is slowed
and runs out; its re-pick about 24 s on ran unslowed in 26 of 29, caught
at 4-9 stacks, the abomination having met 80% with a
median 63 energy (34-95). Every Gas Variable bot on it (about 46k a second
against 2.6M) still leaves it alive for that re-pick: question 1. icch4:
an eruption threw the slowed transition kiter 17 yd into its cloud,
caught at 9, 23 dead. 25N: 14 of 20 catches came in P3 from the cloud left
over from 35%, unslowed with no abomination and no gate (182): question 2.
iccn5: an off-tank chasing the cloud in melee was re-picked 13 yd off,
caught at 9, 23 dead.

**3. 239 by his table** (27). Spot 34 is fouled by the first P3 pair
about 25 s in, nobody eating in P3, so the spot leaves the table. Not
picked: the swap fix should shorten P3 first.

**4. Abomination out of puddles** (26): most fails at 10-18% of its puddle
damage off its meal, just past the line. Not picked.

**5. Decision 271** retires 109: `UpdateOpening` no longer ends the
opening at the first puddle, so the slots hold until P2 or 16 s; the
reader's `first puddles at a wall` line, `WALL_YD` and their tests go.

**Reader:** `off-tank in taunt range` (`guide_taunt_reach`, `unit_rows`:
each unit's own last row up to 5 s old, as snapshots can leave units out),
from the second P3 application: no swap precedes the first, and on 25N
Tear Gas frees the raid 0.1-1.5 s before it, so 17 of 25 pulls missed it
however the tanks stood (review). On `7f46b4b07`: 25N 23 of 25 pulls
fail, 69 of 277 applications; 25H 1 of 2, 1 of 4. Tests.

**Verdict on round 21** (25N, 25H): holds. 252 fails 60 to 2 (0, 2), a
median 7 to 0 puddles live at 2:00; 236 59 to 2; the heroic pre-stack 10
of 11 to 3 of 29; the abomination's puddles 60 to 26; kiters healed 41 to
21; 242 slash 23 to 1 (target 5, met); healers off the ooze stack 22 to 14
(15, met); 240 Blink 8 to 8 (5, missed). Mutated Slime 349 to 78, Slime
Puddle 339 to 21; Eruption 186 to 46 and 248 to 140, inside the eruption
dodge's back-out (160, 240). 25N reached P3 in 25 pulls (0) and killed
twice.

**Next window should show:** `off-tank in taunt range` failing at most 5
of the 25N pulls reaching P3 (23 of 25) and at most 15 of their
applications (69 of 277); 25N Mutated Plague peaks of 4 or fewer in most
pulls (4-8); Mutated Plague deaths under 270 and his melee under 301
(25N); plague holders healed failing under 22. 271 changes no line. New
numbers (lane may tune): the 24 yd trigger, 16 yd release, 13 yd ring.
Back-out: drop the reach stand if the taunt-range line still fails 15+ of
the 25N pulls reaching P3. No retunes.

**Shared code:** none. **Questions:** State 1-4.

## Round 23 (build `8a026e2a0`, round 22's code)

**Read:** window reports `w161-professor-putricide-25n-job3.md` and
`-25h-job4.md` (30 valid pulls each); `--guide` over all 60; scratch counts
of catches by segment with the driver's energy and spits, the 25H
transition cloud's first chases, the gate's holds with his health lost and
the casts on him, P3 applications per hold.

**Deaths** (25N, 25H): Mutated Plague 266 (14 pulls), 19 (1); his melee
157, 109; Expunged Gas 119, 395; Mutated Slime/Slime Puddle 68, 13;
Eruption 8, 137; Transformation 7, 120; Bloat 14, 82; Choking Gas
Explosion 24, 7. 25N killed 8, all clean; 25H closest 1.7% (icch25, A).

**1. 25H transition cloud unslowed** (gas cloud kited 30 of 30, Expunged
Gas 395). The driver spat on a P1 cloud from 82% to 80% in 29 of 30 pulls
(31 spits) and met 80% with a median 65 energy (30-99), so only the
transition cloud's first bloat was slowed: its first two chases ran
slowed then unslowed in 24 pulls, unslowed twice in 5, slowed twice in 1;
18 of 19 transition catches were unslowed. Nothing refills it there: the
puddle timer waits out the transition. icch22: a spit at 1:19, 42 energy
at 80%, both transition chases unslowed, kiters dead. Fix, decision 280 in
`GetPpAbomPlan` (`PutricideAbomination.cpp`): on heroic no spit while the
P1 gate is on (`SavingForTransition`); in the 80% transition spits only on
a cloud first seen at or after `phase2Ms` (`TransitionCloud`), none on an
ooze. The ooze hold under the gate stays heroic only.

**2. 25N cloud left from 35%** (gas cloud kited 14, Expunged Gas 119): 14
of 18 catches came in P3, all unslowed, from a cloud up at 35%; 18 of 27
pulls met 35% with an add up or an experiment cast (a cloud in 10, an
experiment in 7, an ooze in 2). Fix, decision 281: `UpdateGate`
(`PutricideTargets.cpp`) runs from 37% at every difficulty, from 82% on
heroic only; `NextExperimentMs` adds 24 s for a normal transition, 49 on
heroic.

**3. The gate's hold leaks** (25H): in its holds he lost a median 2.2% per
45 s (0.9-4.2%), more than the 2% from 82% to 80%; the heroic gate fails 5
(an add up at 80%). Casts on him in the holds: pets and guardians 735,
Starfall 364, healers' wand Shoot 131, the holder's seals and judgements,
Death and Decay, Wandering Plague, Ignite. The brake stopped a bot's own
damage but not its pets: a bug. Fix: `StopPpMinionsOnHeldBoss`
(`PutricideTargets.cpp`) sends a braked bot's controllable pets and
guardians on him to its pick, else stops them; `BrakeTrigger` also fires
while one is on him. Starfall from past 18 yd, wands, damage over time and
the holder stay (Known gaps).

**4. 239 by his table** (29): question 1.

**5. Off-tank in taunt range** (12) and **plague holders healed** (15):
stacks still peak at 4-7. In iccn7 holds ran 3+ applications and, Mutated
Plague lasting 180 s, stacks reached 6-7 and the raid tick wiped it. Not
picked: decisions 280 and 281 first.

**Not picked:** abomination out of puddles 28; healers off the ooze stack
18 (14); Divine Sacrifice 10.

**Reader:** `guide_gate` reads 35% on normal and gives his health lost
while held (`gate_hold`); new `280 spits kept for its cloud`
(`guide_transition_spits`: spits from 82% to 80%, energy at 80%, ooze
spits until he resumes, the transition cloud's first 2 chases); `births`
takes any entry. Tests.

**Verdict on round 22** (25N): holds. Off-tank in taunt range 23 of 25 to
10 of 27 P3 pulls (target 5, missed), applications 69 to 13 (15, met);
Mutated Plague deaths 270 to 266, his melee 301 to 157, plague holders
healed 22 to 13 (all met); peaks 4-7 (4 or fewer, missed). Back-out (15+
pulls) clear. Clean kills 2 to 8 (A 0 to 3, B 2 to 1, C 0 to 4). Kept
lines: 252 2 to 1, 236 2 to 0, slash 1 to 2, healers off the ooze stack 14
to 18 (15, missed), Mutated Slime 78 to 68, Slime Puddle 21 to 13, Eruption
46 to 8 and 140 to 137. 25H closest 30% to 1.7%.

**Next window should show:** on 25H `280 spits kept for its cloud` passing
most pulls (0 of 30), a median 90+ energy at 80% (65), the transition
cloud's re-pick slowed in most pulls (1 of 30), Expunged Gas under 300
(395), catches outside transitions not doubling (27: P2 24, P3 3); on 25N
`no add at a transition` failing well under 18 of 27, P3 catches under 14,
Expunged Gas under 119, 8 or more clean kills, no more than 1 berserk
wipe; 25H he loses under a median 2.2% per 45 s held, the gate failing at
most 5. Back-outs: 280's own (above); the pet stop if the 25H leak stays at
2.2%+ per 45 s; 281 (proposed) to heroic only if 25N clean kills fall
under 8 or berserk wipes rise. No retunes.

**Shared code:** none (`EncounterHelpers::IsControllableMinion` and
`CommandPetAttack` used unchanged). **Questions:** State 1.

## Round 24 (build `ba5375e96`, round 23's code)

**Read:** window reports `w163-professor-putricide-25n-job5.md` and
`-25h-job6.md` (30 valid pulls each); `--guide` over all 60; scratch counts
of 25H chases by stage (82-80%, transition, P2) with spits and energy
against `8a026e2a0`, the 25N gate's holds and push rates, P3 applications
with both tanks' rows and walks, and a replay of the reach stand's 13 yd
ring against the live puddles at each taunt-range miss.

**Deaths** (25N, 25H): Mutated Plague 227 (12 pulls), 0; his melee 127,
83; Mutated Slime/Slime Puddle 61, 48; Expunged Gas 56, 353 (27 pulls);
Eruption 40, 216; Choking Gas Explosion 32, 4; Transformation 25, 129;
Bloat 13, 51. 25N killed 11, all clean; 25H closest 39% (icch13, A).

**Verdict on round 23:**

- **280** (25H): its back-out condition met, so backed out. Expunged Gas
  395 to 353 (over 300). From 82% to 80% the P1 cloud chased 67 times, 1
  slowed, 41 caught, 209 deaths, no spit there (`8a026e2a0`: 31 chases,
  all slowed, 0 caught). Its aim worked: 99-100 energy at 80% in most
  pulls, the transition cloud's first 2 chases slowed in 16 of 23 pulls
  reaching 80% (re-pick 1 of 30). But a full driver eats nothing (217), so
  252 failed 10 (1); P1 deaths left adds up at 80%: the heroic gate failed
  18 (5), the pre-stack 15 (2), 13 of them with an add up. Medians 78-80%
  (71-73%), 7 pulls never at 80%.
- **281** (25N): holds. Clean kills 8 to 11 (A 3 to 5, B 1 to 3, C 4 to
  3); P3 catches 15 to 5, their deaths 60 to 26; Expunged Gas 119 to 56;
  `no add at a transition` 18 of 27 to 13 of 25 (target well under 18,
  partly); 1 berserk wipe (1). Back-out (clean kills under 8, berserk wipes
  rising) clear.
- **Pet stop** (25H): holds, a median 1.25% lost per 45 s held (0.6-1.9%;
  2.2%).

**1. Off-tank turned back from taunt range** (25N: 9 pulls, 18 later
applications with no other tank within 30 yd; plague holders healed 12,
Mutated Plague 227). iccn17: from 7:30 to 8:14 Icnraa alternated its
`icc putricide stand` walk toward (4364, 3184) with `icc putricide dodge`
(`puddle move 4`) to (4329, 3205), 36-60 yd off him, while Icnrab stacked
3 to 7 from 7:34 to 8:14 and the raid died 8:07-8:15; no share after 7:23,
the sharers' model at 0% with no hand or Pain Suppression ready. In 16 of
the 18 misses the tank had a stand walk and a dodge in the 6 s before. The
replay: P3 puddles reach 28 yd; the nearest clear 13 yd point lay across a
puddle at 14 misses, clear of all at 2, and at 2 no point was clear on
rings out to 23 yd. Bug: `GetPpHazardKind` (`PutricideDodge.cpp`) fires
the forced puddle dodge at every puddle edge, so the reach walk
(`ReachSpot`, `PutricideStands.cpp`, combat priority) never crosses one.
Fix: `IsPpReachingTank` (a held, unparked reach stand); `GetPpHazardKind`
skips puddles for it, still dodging bombs, goo and clouds. Its ring point
stays 2.5 yd clear of puddles, so it parks clear and dodges from there.
P3 only, every difficulty, bot tanks only.

**2. 280 backed out:** `GetPpAbomPlan` (`PutricideAbomination.cpp`) drops
`SavingForTransition` and `TransitionCloud`; the ooze hold under the gate
stays heroic only (`oozeHeld`), as 281 runs the gate on normal too.

**Not picked:** abomination out of puddles 32; gas cloud kited 34 and
kiters healed 17 (25H mostly 280's P1 catches); the 25N gate 13: the add
dies 0-10 s before the next cast and the push takes about 10 s, last-add
rate a median 98k/s against 96-133k/s in clean pushes, so the lead is
right and no window opens before the user's 45 s cap; healers off the ooze
stack 19; 239 24 (question 1); Divine Sacrifice 5.

**Reader:** `280 spits kept for its cloud` removed with 280; `off-tank in
taunt range` counts misses whose tank had accepted `icc putricide stand`
and `icc putricide dodge` walks in the 6 s before (16 of 18 on
`ba5375e96`). Tests.

**Next window should show:** on 25H a few catches at most from 82% to 80%
(41), Expunged Gas under 300 (353), his health a median 73% or lower, the
heroic gate failing at most 5 (18), the pre-stack at most 3 (15), 252 at
most 2 (10), Slime Puddle under 40 (48); on 25N `off-tank in taunt range`
failing at most 4 pulls (9) and 8 applications (18), next to none after a
reach walk and a dodge (16), Mutated Plague under 227, plague holders
healed under 12, Mutated Slime under 80 (61), 11 or more clean kills, P3
catches at most 5, at most 1 berserk wipe. Back-out: the wade if
`off-tank in taunt range` still fails 9+ 25N pulls or Mutated Slime deaths
pass 80. No retunes.

**Shared code:** none. **Questions:** State 1.

## Round 25 (build `9423e1ad5`, round 24's code)

**Read:** window reports `w166-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide` and `--chases` over all 60;
scratch counts of the abomination's Slime Puddle by where it stood and a
replay of the new meal spot over its ticks, slowed chases' `pp.kite`
branches after the spit, 25H energy at 80% and each spit, the transition
cloud's life, slot healers at each eruption, P3 tanks at each taunt-range
miss.

**Deaths** (25N, 25H): his melee 143, 113; Mutated Plague 118, 19;
Eruption 58, 154; Malleable Goo 40 (6 pulls), 3; Mutated Slime/Slime
Puddle 38, 20; Expunged Gas 33, 363; Choking Gas Explosion 29, 15;
Transformation 19, 120; Bloat 10, 79; Adhesive 0, 19; Unbound Plague 0,
11. 25N killed 15, 14
clean; 6 wipes in P2 at 4:30-6:17 to eruptions and goo on the stack, 2 at
the berserk. 25H closest 12% (icch12, C), 5 pulls reaching P3.

**Verdict on round 24:**

- **Wade** (25N): holds. Off-tank in taunt range 9 to 4 pulls (1 on 25H),
  7 of 273 applications (18), 3 after a reach walk and a dodge (16);
  Mutated Plague 227 to 118, plague holders healed 12 to 9, Mutated Slime
  61 to 38, clean kills 11 to 14; berserk wipes 1 to 2 (target at most 1).
  Back-out clear.
- **280 backed out** (25H): holds. From 82% to 80% 31 chases, all slowed,
  1 caught (67, 41 caught); 252 10 to 2, Slime Puddle 48 to 20, 1 pull
  never at 80% (7), medians 69-73% (78-80%). Missed: Expunged Gas 363
  (under 300), the heroic gate 7 (at most 5), the pre-stack 5 (at most 3):
  the catches moved to the transition re-pick and early P2 (question 2).

**1. The driver eats from the meal's centre inside another puddle**
(abomination out of puddles 26: 9, 17). Its Slime Puddle: 18,783k from
meals, 2,108k from other puddles, 1,528k (72%) of that standing at a
meal's centre. iccn27: a pair landed at 0:10.8 and 0:11.0, 6.3 yd apart;
it ate the first from its centre, inside the second, ticked by both from
0:19.9 to 0:22.9. Bug: with no spot clear by 1 yd (an overlapping pair),
`GetPpAbomPlan` (`PutricideAbomination.cpp`) sent it to the meal's centre.
Fix: `LeastFouledMealSpot` takes, of the centre and rings 2 yd apart (16
bearings) within its eat reach, the point farthest out of every other
puddle that still eats the meal (nearer its centre than any other's,
inside the kite disk), staying put where it stands already eats clear of
them or within 1 yd of that point's clearance. Replay: 86 of 256 centre
ticks (504k) avoided, 146 shallower; pulls failing about 26 to 16. Every
difficulty.

**2. A slowed kite boxes itself in** (gas cloud kited 32). With its bloat
above 2 stacks, 23 of 136 25N slowed chases and 24 of 110 25H fell back to
an unslowed pass 2+ s after a spit whose slow covers the bloat; 4 of the 7
slowed catches were among them. icch27 1:20: `hold`, `reach`, `hold` to
1:25.9, then `back`, `wall`, caught 1:27.4 at 7 stacks, 19 dead; iccn23
5:32 the same, 19 dead. Bug:
`SlowedKite` (`PutricideKite.cpp`) ranks a hold or leg by its healer bucket
only, so it takes an end from which no slowed leg is left. Fix:
`OnwardLeg` checks, from each end with the cloud closed in for the time to
reach it, whether one of 18 legs still keeps the gap clear of hazards and
other victims; holds and legs leaving one rank first, the healer bucket
second. Every difficulty, the heroic transition's stack bucket too.

**Not picked:** 239 26 (question 1); 25H unslowed re-picks (question 2);
healers off the ooze stack 18 (mixed: slot healers hit 1-10 yd off with no
dodge walk, a dead slot healer); no add at a transition 14 (no window
before the cap); 25N's early P2 wipes (normal's P1-P2 code unchanged since
`ba5375e96`, watched).

**Reader:** `--chases` marks `boxed N`, the kiter's unslowed `pp.kite`
legs while its bloat is above 2 stacks, from 2 s after the first spit cast
at most 6.25 s before the bloat (an earlier one's slow ends first, so the
bot kites unslowed by design), and counts the boxed slowed chases and
their catches. Tests.

**Next window should show:** abomination out of puddles at most 16 pulls
(26), 252 at most 3 (3); boxed slowed chases under 12 25N and 12 25H (23,
24), slowed catches under 7 (7), slowed-chase kiter deaths under 30 (30),
237 kited through at most 1 (1); 25N clean kills 14+, early P2 wipes at
most 3 (6), berserk wipes at most 1. Back-outs: the meal spot if 252 fails
5+ or out of puddles 26+; the onward-leg rank if slowed catches pass 7 or
slowed-chase kiter deaths pass 30. No retunes.

**Shared code:** none. **Questions:** State 1, 2.

## Round 26 (build `28862ec37`, round 25's code)

**Read:** window reports `w170-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide`, `--chases`, `--abom` and
`--puddles` over all 60; scratch: spot 34's estimated foul against
`pp.spot` leaving 34 (iccn3 +32.1 s against +31.9, iccn6 +36.8 against
+35.6), the driver's off-meal ticks by whether an eating spot cleared the
other puddle, slot healers at each eruption against the erupting ooze's
adhesive cast, slowed chases' kite legs and kiter deaths by raid dead.

**Deaths** (25N, 25H): his melee 176 (22 pulls), 83; Mutated Plague 115
(12), 0; Eruption 64, 132; Malleable Goo 56 (13), 1; Mutated Slime/Slime
Puddle 51, 6; Expunged Gas 49 (4), 471 (30); Choking Gas Explosion 21, 16;
Transformation 12, 115; Bloat 11, 60; Adhesive 2, 16; Unbound Plague 0, 8.
25N killed 13, 12 clean; wipes 3 in P2, 1 at the berserk, 13 in P3. 25H
closest 31% (icch19, A).

**Verdict on round 25:**

- **Meal spot:** holds, partly. Out of puddles 26 to 18 pulls (target 16);
  read as round 26 reads it, 3. 252 3 to 2. Back-out (252 5+, out of
  puddles 26+) clear.
- **Onward-leg rank:** holds, partly. Boxed slowed chases 23 to 19 (25N) and
  24 to 14 (25H), target under 12 each missed; slowed catches 7 to 5 (met).
  Slowed-chase kiter deaths 34 passed the back-out's 30, but 32 came with
  15-30 of the raid already dead; with 10 or fewer dead, 2 (iccn20; icch30
  2:45). The back-out counted wipe tails: kept, the back-out restated to
  kiter deaths with 10 or fewer dead, 6+.
- 25N clean kills 14 to 12 (target 14), early P2 wipes 6 to 3, berserk
  wipes 2 to 1, 237 kited through 1 (met).

**1. Slot healers stand in an idle ooze's eruption** (healers off the ooze
stack 16 by round 26's reading: 7, 9). Of 67 eruption hits on slot healers
65 came 3.0-4.2 s after the erupting ooze's adhesive cast row: the pick
landed within its reach and it erupted on the next 1 s search. 33 stood
within 12 yd of the ooze as the cast began, most others walked in during
it, back to a slot after the last eruption's dodge (`eruption move 12`,
`hold`). iccn2
1:02.118: Icncac (paladin, slot healer) cast Holy Light back to back 5.7 yd
off, no adhesive row (landed and erupted in one tick), no dodge. Bug:
`EruptionHazards` (`PutricideDodge.cpp`) builds the slot healers' hazard
from an ooze's victim, known only once the adhesive aura lands, at most 1 s
before such an eruption. Fix: a live ooze with no victim is a 12 yd
`eruption` hazard round itself for slot healers, so they step out, their
stand walk refuses a slot inside it, and the tick wakes them from casts.
Every difficulty and size; no other duty changes.

**2. 239's check, built (decision 294).** `guide_p3_table` reads him from
his first P3 swing until the first snapshot with a live puddle's estimated
radius within 11 yd of his table (spot 34's foul, `SpotFouled`), n/a when
that comes first. Puddle stacks no longer grow under Tear Gas (the players'
71615 auras merged, each 20 s at most; `spell_putricide_grow_stacker_aura`
skips its tick under 71618), in `--puddles` and 252 too. On `28862ec37`:
23 pass, 2 fail (iccn10, icch22: his first swing 29 yd off at a wipe), 3
n/a (fouled at 35%), against 27 fails read the old way.

**3. Reader fixes.** `healers off the ooze stack` counted a healer dead
after any death, so a resurrected one never counted (iccn21, iccn8,
icch22): it lives again once a later snapshot shows its health. Out of
puddles counted a tick from a twin covering every spot within the meal's
eating depth (radius less 1.5 yd, 1 at least) as stray; `--abom` now shows
it apart. 1,115k of 1,794k off-meal damage was such; 18 fails to 3 (iccn20
23%, icch16 15%, icch19 10%).

**Not picked:** slowed kiters flipping legs at the rim (iccn22 2:59.9
Icnwag: a `reach` leg north into the rim by the table, then legs west and
east every 200 ms as the gap fell 22 to 10 yd, caught 3:02.6, 23 dead;
icch29 4:48.4 Icifaj: `back` legs west toward the cloud, one east at
4:49.012 dropped 300 ms later, gap 18.8 to 8.8 yd in 2 s): 3 of 5 slowed
catches, but why the east leg is dropped is unread, and ranking reversing
legs last is untried. 25H unslowed re-picks (question 1); no add at a
transition 15 (the cap); Blink 10 and 25N P3 tank deaths, not root-caused.

**Reader:** the above, tests for the Tear Gas pause and spans, the foul and
its n/a, the risen healer and the twin split.

**Next window should show:** healers off the ooze stack at most 6 pulls
(16), slot-healer eruption hits under 20 (67); 239 at most 2 fails, out of
puddles at most 4 (3), 252 at most 3 (2); slowed catches under 7 (5), boxed
slowed chases at most 19 (25N) and 14 (25H); 25N 12+ clean kills, early P2
wipes at most 3. Back-outs: the idle-ooze hazard if healers off the stack
fails 12+ pulls or 25N early P2 wipes pass 3; the onward-leg rank if slowed
catches pass 7 or slowed-chase kiter deaths with 10 or fewer of the raid
dead reach 6. No retunes.

**Shared code:** none. **Questions:** State 1.

## Round 27 (build `6fc91c3e1`, round 26's code)

**Read:** window reports `w174-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide`, `--chases`, `--abom` and
`--transition` over all 60; scratch: each driver's first `icc putricide
abomination` move and its cast from the pull's first snapshot, the 25H
transition's ooze spits and energy at 80%, slowed-chase kiter deaths by
raid dead.

**Deaths** (25N, 25H): his melee 185 (20 pulls), 97; Mutated Plague 93
(9), 18 (1); Mutated Slime/Slime Puddle 81 (15), 16; Expunged Gas 73 (4),
380 (27); Transformation 34, 84; Choking Gas Explosion 26, 29; Eruption
23, 158 (24); Malleable Goo 15, 6; Bloat 11, 85; Unbound Plague 0, 19.
25N killed 13, 11 clean; wipes 2 in P1, 3 in P2, 12 in P3. 25H closest
15% (icch30, C).

**Verdict on round 26:**

- **Idle-ooze hazard for slot healers:** holds. Healers off the ooze stack
  16 to 1 pull (icch4; target 6). 25N early P2 wipes 3, inside the
  back-out. 25N clean kills 12 to 11, 2 P1 wipes coming from fix 1's bug.
- **Onward-leg rank (round 25):** its back-out met; backed out (fix 3).
- 239 3 read anew (target 2), 252 4 (3), out of puddles 3 (met), boxed
  slowed chases 18 25N (met) and 29 25H (14).

**1. A driver channelling Ritual of Souls never drinks** (abomination
rides 3: iccn30, iccn14, icch6, wiping at 88%, 85% and 82%). The druid
driver clicked the warlock's portal before the pull (shared Base
`RitualOfSoulsActions.cpp`, its trigger needing no combat), and its
channel (58887) ran from the pull's first snapshot to 30.3-31.5 s.
`IccPutricideWalkAction::WalkTo` refuses while
`IsMovementPreventedByCasting()`, so the drink walk never reached MoveTo
(no `move` row); it first rode at 0:47-0:48 against about 0:17 elsewhere,
other drivers walking by 0.2-0.6 s. Bug. Fix: the Drink walk interrupts a
non-melee cast blocking it, then walks. Every difficulty and size.
Non-driver clickers channel up to 18 s into pulls too: shared code, left
(boss doc Known gaps).

**2. No heroic ooze spit in P1 (decision 296).** `GetPpAbomPlan` holds the
ooze spit on heroic in P1, as under the gate. On `6fc91c3e1` 7 25H pulls
spat on a P1 ooze (icch1, 12, 13, 18, 22, 23, 26); icch1, 13, 18 and 23 met
80% with 30-38 energy and no slowed transition chase.

**3. Onward-leg rank backed out.** Its back-out met: slowed catches 7 (3,
4), kiters dying in a slowed chase with 10 or fewer dead 7 (iccn6 1:37,
icch6 1:19, icch13 2:45, icch11 3:11, icch28 2:24, 2:36, 6:56) against 2;
25H boxed slowed chases 14 to 29 (24 before the rank), 25N 19 to 18 (23).
The rank demotes the healer bucket: those kiters had 2 healers in reach
35-50% of their chase. `SlowedKite` ranks by bucket and score again;
`SlowedLegOpen` stays.

**4. Reader fixes.** 239's first P3 swing could be the one crossing 35%
(iccn3, iccn6, 0.0-0.1 s after): it reads his first swing 10 s or more
after 35% (`resumed_at`), 5 fails to 3. `242/296 no heroic ooze spit`
counts P1 from the pull, not from 82%, and shows the 80% transition's
ooze spits apart: 7 of 30 25H pulls fail, 3 more spat only in the
transition. `--abom` names the first drink
walk and a cast the driver held from the pull.

**Not picked:** the 25H transition ooze spit at 90+ (icch4, icch9, icch16,
16, 17 and 11 dead to the unslowed re-pick): the 90 rule allows it, so a
rule change (question 1). 25N P3 tank deaths and plague holders: tanks
take 28-34k swings and die walking to stands, stacks 4-6, no root cause
read. No add at a transition 13 (the cap); Blink 7, off-tank in taunt
range 6, 237 pre-stack 4, not root-caused.

**Reader:** the above, tests for the P1 count with the transition apart,
the swing crossing 35% and the held cast.

**Next window should show:** abomination rides failing 0 (3), every first
drink walk within 1 s of the pull, no 25N P1 wipe (2); 242/296 failing 0
(7), the 25H driver meeting 80% with a median 70+ (about 67), no 25H
eruption death before 80%; slowed-chase kiter deaths with 10 or fewer
dead under 4 (7), slowed catches under 7 (7), boxed slowed chases at most
23 (25N) and 24 (25H); healers off the stack at most 3 (1), 239 at most
3; 25N 11+ clean kills. Back-outs: the drink walk's interrupt needs none
(a bug fix); 296 is the user's. No retunes.

**Shared code:** none touched; the Ritual of Souls clickers' channel into
the pull is shared Base behaviour, flagged. **Questions:** State 1.

## Round 28 (build `c65fdb234`, round 27's code)

**Read:** window reports `w177-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide`, `--chases` and
`--transition` over all 60; scratch: P3 swings on the bot tanks by their
facing and walks, the spot's moves and their causes, a replay of the P3
spot pick over each 25N trace's puddles and bombs, slowed-chase outcomes.

**Deaths** (25N, 25H): his melee 215 (21 pulls), 88; Mutated Plague 147
(12), 2; Mutated Slime/Slime Puddle 56 (11), 12; Expunged Gas 54 (6), 488
(28); Malleable Goo 27, 2; Eruption 15, 109 (26); Transformation 14, 96;
Bloat 10, 70; Unbound Plague 0, 20. 25N killed 13, all clean; wipes 3 in
P2, 14 in P3, 3 of them B past the berserk. 25H closest 27% (icch12, C).

**Verdict on round 27:**

- **Drink walk through a held cast:** holds. Rides failing 3 to 0, every
  first ride by 0:17.2, no 25N P1 wipe (2).
- **No heroic P1 ooze spit (296):** holds. 242/296 failing 7 to 0; the
  25H driver met 80% with a median 71 energy (target 70+), no 25H
  eruption death before 80%.
- **Onward-leg rank backed out:** slowed kiter deaths with 10 or fewer
  dead 7 to 3 (target under 4); slowed catches 7 to 10 (3, 7; under 7) and
  25H boxed slowed chases 29 to 34 (24) missed, but boxed ran 14-34 with
  and without the rank, so it doesn't track it.
- Kept targets met: 25N clean 13 (11+), 239 0, out of puddles 1, 252 3.
  Missed: healers off the stack 7 (3; icch11 at 0:50 the only one before
  the 25H wipe cascade), and every 25N P3 figure: his melee 215 (200),
  Mutated Plague 147 (115), plague holders 15 (11), off-tank in taunt
  range 7 (5), berserk wipes 3 (1); no add 11 (6); 25H Expunged Gas 488
  (380).

**1. The P3 holder drags him with its back turned** (plague holders 15
25N pulls, his melee 215, Mutated Plague 147). A player can't dodge,
parry or block a swing from behind, and the holder's stand lies past the
spot, so on each spot move it walks there facing away. `--drag` over the
27 25N pulls with a P3 swing: the spot moved 4.7 times a minute (median
4.9); the holder walked with him behind 36% of the time held (24-47%),
taking 0.74 swings a second at 19.1k against 0.51 at 13.3k facing him or
still (25H, 3 pulls: 26%). Of 268 P3 moves a puddle growing over the spot
made 103, a new puddle 62, bombs 41, a puddle at full size 12, the move
back and the rest 50; a spot lived a median 9.4 s, 96 of 250 under 6 s.
iccn26 went 34, 12, 20, 3, 25, 1, 14 in 45 s, its tank dying at 7:42
walking to a stand under 28k and 32k swings. The pick read puddles at
their current size with a yard to spare while each grows 0.33 yd a
second. Bug. Fix: `TableSpot` (a new spot and the move back) counts each
puddle nobody eats at its size 15 s on, at most 27.5 yd; the held spot's
own check and spot 34 read current sizes. Every difficulty and size;
puddles a driver eats are read as before. Review: read 15 s on, 34 went
unpicked at P3's start in iccn1 (either pick margin), iccn16 and iccn17
(the 3 yd move back only), his first swing 20 yd off on 22, failing 239.
Replaying the 25N P3 pick: 0 s ahead 252 moves (3.8 a minute), 93 yd of
drag a minute; 10 s 190, 76; 15 s 172 (2.6 a minute), 72; 20 s 169, 72;
30 s 140, 67: 15 s takes nearly all of 20 s's gain.

**Not picked:** the 25H transition re-pick (question 1). Slowed catches
killing 15-23 (icch3, icch5, icch15, icch20, iccn14), each kiter boxed
1-4 legs: not root-caused. iccn4's 77% wipe: after Tear Gas a bloat
landed 17.4 yd from a cat at the north rim, the driver at 34 energy,
caught in 2.4 s at 9 stacks, 23 dead: an unslowed chase. No add at a
transition 12 (the cap); Divine Sacrifice 8, off-tank in taunt range 7,
Blink 6, not root-caused.

**Reader:** `--drag` (P3 spot moves a minute; the bot tank he hits
walking with him behind against facing him or still: seconds, share,
swings, rate, damage a second), with tests. Not in the summary: it reads
a cause, not the deaths.

**Next window should show:** 25N P3 spot moves under 3.5 a minute (4.7),
the holder walking with him behind under 30% of the time held (36%);
plague holders at most 11 (15), his melee under 200 (215), Mutated Plague
under 115 (147); 25N clean 13+; 239 failing 0 (0). Back-out: P3 spot
moves not under 4.0 a minute, or Mutated Slime deaths over 80 (56).

**Shared code:** none touched. **Questions:** State 1 and 2.

## Round 29 (build `6a0189be0`, round 28's code)

**Read:** window reports `w179-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide`, `--drag`, `--transition`,
`--abom`, `--chases` and `--plague` over all 60; scratch: Ritual of Souls
channels at the pull, Mutated Slime deaths against the P3 spot moves, P3
move lengths, the 82% gate's hold against the driver's energy.

**Deaths** (25N, 25H): his melee 173 (24 pulls), 119 (29); Mutated Plague
173 (11), 0; Mutated Slime/Slime Puddle 85 (17), 10; Expunged Gas 79 (5),
415 (27); Eruption 68 (12), 165 (26); Choking Gas Explosion 35, 24;
Transformation 31, 103; Malleable Goo 25, 4; Bloat 16, 59; Unbound Plague
0, 16. 25N killed 8 (13), all clean; wipes 8 in P2 (3), 14 in P3, 2 past
the berserk. 25H closest 26% (icch2, B).

**Verdict on round 28 (puddles read 15 s on):** backed out by its own
condition, Mutated Slime deaths 56 to 85 (over 80). Spot moves fell 4.7 to
3.4 a minute (under 4.0) and 114 to 95 yd a minute, but the median move
grew 20 to 24 yd: moves off 34 ran 48-81 yd (iccn1 34 to 16, 66 yd, then
16 to 27, 8 deaths at 7:12-7:15; iccn23 34 to 29, 81 yd), and Mutated
Slime deaths with a tank up rose 15 to 39, 3-10 s after such moves. The
holder walked with him behind 36% to 33% (under 30% missed); his melee 215
to 173 (met), plague holders 15 to 11 (met), Mutated Plague 147 to 173
(missed), 239 0 to 3 (iccn3, iccn25, iccn29). 25N P2 wipes 3 to 8, not
root-caused; P2 puddles are eaten and were read as before.

**Decision 305:** 111 bots channelled Ritual of Souls before the pull, none
past the pull's first second in 60 pulls; every first ride by 0:17.25.

**1. Decision 303** (25H gas cloud kited 27, kiters healed 11, Expunged
Gas 415). The driver met 80% with a median 71 energy (55-99), 6 of 30
spat an ooze in the transition, and the re-pick ran unslowed (typically 2
unslowed chases with many dead against 1 slowed). From 82% the gate held a
median 28 s and the crossing to 80% took a median 33 s; energy at 82% a
median 80, 10 of 30 reaching 90 before 80%, P1 cloud spits spending it.
Built: the tick reads the ridden abomination's energy; on heroic P1 with a
driver the gate holds as `4` while it has under 90, after the add and
experiment holds and inside the 45 s cap; the driver spits no ooze in the
heroic transition until he resumes. Heroic only, 10 and 25. Reader: 303
fails on a transition ooze spit, gate `4` counts as held.

**2. Decision 306** (25N his melee 173, Mutated Slime 85, plague holders
11). Round 28's look-ahead is backed out. Once a puddle fouls 34 (latched
for the pull), a fouled spot moves to the clear one nearest it (within 0.5
yd, the wider), else the widest, and the move back toward the table
stops; before that, as on `c65fdb234`. The holder: the core's
`MovePointBackwards` runs an inverted-orientation spline, so the unit
moves backwards (MOVEMENTFLAG_BACKWARD) at run-back speed, 4.5 yd/s base
against 7; `MoveTo`'s `backwards` already wraps it (Anub'arak). The stand
walk backs when the bot is a holding tank he is hitting and its stand lies
over 90 degrees off its bearing to him, in P3 at every size. Cost: each
drag takes about 1.5 times as long.

**Review:** the backward walk is P3 only, as decision 306 is: P1-P2 drags
were never measured, and a slower drag off a bomb or puddle there is a new
risk. The transition ooze hold covers the 80% transition only (303), not
the 35% one, where the abomination's energy goes with it on resume. The
energy hold reads the ridden abomination whoever drives it, a human too.
A tie in the nearest-the-fouled pick is within 0.5 yd of the nearest
clear spot, whatever the scan order.

**Not picked:** the 25H gate leak (question 1). 25N P1-P2 catches after a
slow ran out (iccn22 at 1:37, its spit 17 s before the bloat), Blink 9,
P2 wipes 8: not root-caused.

**Reader:** `--drag` adds yards spot to spot a minute and the longest
move; 303 reads the 80% transition; gate `4` counts as held; tests.

**Next window should show:** 25H `303 no heroic ooze spit` failing 0 (6
with a transition spit), the driver meeting 80% with a median 90+ energy
(71), the re-pick slowed in most pulls, gas cloud kited at most 20 (27),
Expunged Gas under 415. 25N: the holder walking with him behind under 10%
of the time held (33%), spot moves under 3.5 a minute (3.4) with a median
under 22 yd (24), Mutated Slime under 60 (85) and under 20 with a tank up
(39), his melee under 173, plague holders at most 9 (11), clean 10+ (8).
Back out the energy hold if 25H `no add at a transition` fails over 15
(12) or under 27 pulls reach 80% (30); the transition spit hold if 25H
Eruption deaths pass 200 (165); the nearest-the-fouled pick if P3 spot
moves pass 4.7 a minute or Mutated Slime 85; the backward walk if his
melee passes 200.

**Shared code:** none touched (`MoveTo`'s `backwards` already existed).
**Questions:** State 1.

## Round 30 (build `67d59dd12`, round 29's code)

**Read:** window reports `w182-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide`, `--drag`, `--transition`,
`--abom`, `--chases`, `--plague` and the postmortem over all 60; scratch:
P1 damage rate and add lives per design, P3 tank damage taken holding and
tank cooldowns, the brake's time under each holder, bomb blasts and goo
against `pp.stack`, the 82% and 37% holds' leak, transition spits against
80%.

**Deaths** (25N, 25H): his melee 119 (16 pulls), 110 (29); Mutated Plague
72 (9), 0; Expunged Gas 51 (5), 345 (21); Eruption 41 (9), 183 (24);
Mutated Slime/Slime Puddle 37 (9), 28 (8); Choking Gas Explosion 33 (8), 4;
Malleable Goo 33 (10), 20 (2); Transformation 22, 74; Bloat 13, 56; Unbound
Plague 0, 20. 25N killed 17 (8), 16 clean; 25H killed 2 (icch28 A, icch6
C), the first heroic kills.

**Verdict on round 29.** 303 (energy hold): the driver met 80% with a
median 91 energy (71; A 93, B 77, C 99), 25H gas cloud kited 27 to 22
(target 20), Expunged Gas 415 to 345, Eruption 183 (back-out 200). Its
back-out condition, 25H `no add at a transition` over 15, tripped (17): 16
pulls met 80% with an add up, holds lasting 37-131 s and leaking 0.9-2.8%.
303 is the user's decision and 316 targets that leak, so kept; judge it
again on 316's build. 303's ooze spit failed 5 (6), see fix 3. 306: the
holder walked with him behind a median 12% (33%, target 10%), his melee
173 to 119, Mutated Slime 85 to 37, plague holders 9 (target 9), 25N clean
8 to 16. Spot moves rose 3.4 to 4.9 a minute, over the 4.7 back-out, but
the yards a minute fell 95 to 84 and every harm figure fell: the
nearest-the-fouled pick is the user's 306, so kept.

**1. Decision 316** (25H `no add at a transition` 17). The heroic gate
opens at 84%, not 82%, so a hold leaking up to 2.9% ends above 81%.

**2. The ooze stack point clear of bombs and goo** (25N Choking Gas
Explosion 33, Malleable Goo 33; 25N stackers 116 hits in 13 pulls, 25H 65
in 7). Root cause: `Dodges()` skips stack duty, and the stack point, 1.5 yd
toward his table, ignored every hazard: iccn20's 2:30 blast hit 17
stackers, inside the gas at 1.9 yd; iccn16's goo killed 8 (A's P2 wipe);
icch22's goo 24. Built: the point stays while nothing reaches within a yard
of it; else the ring point nearest it, 1.5, 2.75 or 4 yd off the victim
(16 bearings, in the room), clear of gas, armed blasts, goo landing within
2 s, every bomb's 10 yd blast, goo in flight and puddles; else the base
point if only blasts and goo still to come cover it; else a ring point
clear of all but those; else one clear of gas and puddles; else the base
point. A stacker inside gas, an armed blast or landing goo walks out even
within 1.5 yd of the point. Within 4 yd the eruption is still shared.
Reader: `--guide` `stack out of blasts and goo`, hits of either on a bot
whose `pp.stack` names a victim; test. Review: the lane's last resort, the
dodge's nearest clear spot up to 30 yd off, was backed out as a plan
change (decision 38, question 2); 84 of the 116 25N hits and 43 of the 65
25H came from a blast or goo covering every point within 4 yd (the
blast's bomb, the goo's landing point, at radius plus 1 yd).

**3. The transition ooze hold from 80% itself** (303 failing 5). icch12,
icch16 and icch21 spat on the P1 ooze 0-106 ms after 80%: the bots see
phase 2 one hit before he turns passive, with the gate already off. Built:
on heroic, phase 2 holds ooze spits until he has resumed once. icch9 and
icch30 spat 2.4-3.4 s before his first swing, after he turned aggressive:
the reader reads the resume off that swing; not changed.

**Not picked:** 25N 35% leak (question 1); B's roster gap (State); 25H 237
stacked 15, Blink 8, iccn8's goo at 5:12 killing 10 who dodged to one
point: not root-caused.

**Next window should show:** no Choking Gas Explosion or Malleable Goo hit
on a stacker but from a blast or goo covering every point within 4 yd of
the victim (on `67d59dd12` 25N 32 of 116, 25H 22 of 65); 25H `no add at a
transition` under 10 (17), driver energy at 80% a median 90+ in B (77);
25H 303 ooze spit at most 2 (5); 25H transition re-pick unslowed in under
3 pulls (8).
Back out the stack point if eruption deaths pass 60 on 25N (41) or 220 on
25H (183), or `healers off the ooze stack` fails over 6 (3).

**Shared code:** none touched. **Questions:** State 1 and 2.

## Round 31 (build `fecf2eaa0`, round 30's code)

**Read:** window reports `w184-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide`, `--transition` and
`--puddles` over all 60 and over `67d59dd12`'s 60; scratch: the driver's
energy as each pair landed, the 25H gate's timeline, transition kiters
against eruptions, per-design tallies.

**Deaths** (25N, 25H; `67d59dd12` in brackets): Mutated Plague 175 in 10
pulls (72), 1; Expunged Gas 71 in 4 (51), 322 in 22 (345); his melee 65 in
19 (119), 98 (110); Eruption 6 (41), 161 (183); Mutated Slime/Slime Puddle
37 (37), 80 in 14 (28 in 8); Transformation 7, 101 (74); Bloat 6, 81 (56);
Choking Gas Explosion 10 (33), 16; Malleable Goo 10 (33); Unbound Plague
16 (25H).

**Verdict on round 30.** 316: 25H pulls meeting 80% with an add up fell
16 to 11 (A 4 to 3, B 6 to 4, C 6 to 4), short of under 10; the driver met
80% with a median 99 energy (A 99, B 98.5, C 99; B 77), the re-pick still
unslowed in 8 pulls (icch1, 3, 6, 10, 14, 27, 28, 29; target under 3).
Kept: the user's decision; question 3 asks about its cost. The stack
point holds: blast and goo hits on stackers 181 to 63 (25N A 24 to 15, B
51 to 22, C 41 to 11; 25H A 52 to 0, B 3 to 15, C 10 to 0), pulls 20 to
8; its back-outs stay clear (eruption deaths 25N 41 to 6, limit 60; 25H
183 to 161, limit 220; healers off the ooze stack 3 to 2, limit 6). The
transition ooze hold failed 5 to 9 (A 1 to 2, B 0 to 7, C 4 to 0): fix 1.

**1. The transition ooze hold until he is back in melee** (303 failing
9). Every spit came after the bots' `resumedMs` (`PutricideTick.cpp:107`,
read at `PutricideAbomination.cpp:417`), his react state turning
aggressive at the table, and 0.5-6.1 s before his first swing, the
reader's resume, as he walked back (spit against swing): icch22 2:55.7 /
3:01.8, icch2 3:08.1 / 3:11.2, icch14 3:25.5 / 3:27.4, icch17 3:02.3 /
3:03.2, icch23 3:33.7 / 3:34.2, icch26 3:10.7 / 3:12.9, icch5 2:59.4 /
3:02.7, icch7 2:57.5 / 2:58.0, icch8 3:04.0 / 3:04.5. Built:
`PpState::backInMeleeMs` latches the first scan he is aggressive with his
victim in melee reach, or 10 s after the flip, and clears while he is
passive; heroic phase 2 holds ooze spits until it is set. The cap keeps a
victim he can't reach from holding the spit for good. His swing tests the
same `IsWithinMeleeRange` (`UnitAI::DoMeleeAttackIfReady`), with his attack
timer run down on the walk, so the latch lands within one 200 ms scan of
his first swing.

**Reader:** `--puddles` shows the abomination's energy as each pair
landed (`-` unridden); test.

**Not picked:** question 3; eruptions throwing transition kiters holding
in the stack (7 thrown closer to the cloud, 7 on `67d59dd12`; decision 237
runs the cloud through the stack as the green erupts); 25N P1-P2 wipes
(iccn15's P1 bloat dropped after 0.4 s and re-picked on a stale slow,
iccn4 and iccn23 boxed slowed kiters); Divine Sacrifice 1 eruption short a
pull in 9; 6 mages with Blink free staying or finding no landing.

**Next window should show:** 25H 303 ooze spit at most 1 (9), every ooze
spit after his first swing; watch 25H `no add at a transition` (11), 252
(11) and the driver's energy at each pair (`--puddles`). Back out the
melee latch if the 25H transition re-pick runs unslowed in more than 8
pulls (8) or 25H Expunged Gas passes 360 (322).

**Shared code:** none touched. **Questions:** State 1-3.

## Round 32 (build `9afb6ab40`, round 31's code)

**Read:** window reports `w187-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide` over all 60, `--puddles`
and `--abom` over 25H; scratch: blast and goo hits on ooze stackers
against the 4 yd ring, his victim's distance at each transition ooze spit,
Eat Ooze casts at full energy in older traces.

**Deaths** (25N, 25H; `fecf2eaa0` in brackets): Expunged Gas 88 in 4
pulls (71), 256 in 17 (322); his melee 73 in 15 (65), 103 (98); Eruption
41 in 8 (6), 141 in 24 (161); Mutated Plague 50 in 3 (175), 11; Malleable
Goo 49 in 5 (10), 6; Mutated Slime/Slime Puddle 30 (37), 91 in 13 (80);
Transformation 21 (7), 127 (101); Bloat 13 (6), 56 (81); Choking Gas
Explosion 13 (10), 10 (16); Unbound Plague 17 (16, 25H).

**Verdict on round 31.** The melee latch holds: 25H transition ooze spits
9 to 2 (A 2 to 1, B 7 to 1, C 0), both with his victim already in reach:
icch2's tank 1.0 yd off him at 3:40.4, the spit at 3:42.7, his first
landed swing at 3:43.9; icch7's victim 7.9 yd off as he turned aggressive
at 2:55.5, the spit at 2:55.7, the swing at 2:58.6. Avoided swings write no
`dmg` row, so the reader's resume lagged: reader fix below, 0 failing.
Back-outs clear: the re-pick unslowed in 8 pulls (icch1, 2, 4, 8, 9, 10,
11, 24; limit more than 8), 25H Expunged Gas 256 (limit 360).

**1. The gate from 39%** (decision 317, amends 281; 25N `no add at a
transition` 8). iccn1, 4, 5, 8, 12, 16, 26 and 27 met 35% with a cloud or
ooze up after 37% holds of 42-66 s leaking 0.8-1.7%: past the cap the push
started at 35.3-36.2% with the add alive. Built: `GATE_PHASE2_PCT` 39
(`PutricideTargets.cpp:35`).

**2. Ooze stackers step out** (decision 318, amends 38; `stack out of
blasts and goo` 19). 95 of 136 blast and goo hits on stackers came with
every point within 4 yd of the victim covered (25N goo 76, blast 13; 25H
goo 6); iccn30's two goos killed 18. Built
(`PutricideStack.cpp:257-315`, `:360`): when an armed blast or landing goo
plus 1 yd covers every ring point outside a puddle, one at least,
`StepOut` keeps the stacker's own spot if clear, else takes the nearest on
2 yd rings round it in the room and within 30 yd of the victim, a yard
clear of gas, armed blasts and landing goo and out of puddles (goo in
flight too where it can). Once it lands the ring clears and they walk
back. The other 41 hits came with the ring open, mostly stackers walking
in from afar: not changed.

**3. The full driver eats the newest pair** (decision 320, amends 217;
252 11, 237 stacked before the pick 20). Pairs landing at 99 energy got 0
eats, and at 75 the driver stopped mid-pair as it crossed 96 (icch18,
icch12, icch2 `--puddles`). Built: the scan stamps each puddle's first
sighting and the newest one's (`PutricideTick.cpp:213-225`); while an eat
would overflow, `Edible` (`PutricideAbomination.cpp:48-57`) keeps the meal
and picks only puddles first seen within 6 s of the newest, and the plan's
eat gate lets those through (`:465`). The core's 1 s cooldown paces the
eats: older eats at full energy came at least 1 s apart.

**Reader:** 303's 80% window now ends at his first swing or his first
snapshot with his victim within 8 yd (or 10 s after it first shows), each
10 s or more after 80%; the late window opens at 39%; test. All 9
`fecf2eaa0` spits still fail.

**Not picked:** 13 25H pulls meeting 80% with an add up after 62-77 s
holds (not root-caused); the 25H re-pick unslowed 8 (Known gaps); Divine
Sacrifice 10, Blink 10, plague holders healed 9.

**Next window should show:** 25N `no add at a transition` at 35% in at
most 3 pulls (8); `stack out of blasts and goo` at most 3 (19), stacker
hits under 30 (136), 25N Malleable Goo deaths under 15 (49); 25H `252
pairs eaten as they land` at most 2 (11), `237 stacked before the pick`
at most 10 (20), Slime Puddle deaths under 60 (91), `--puddles` pairs
landing over 96 energy eaten; 303 0 (2).
Back out 317 (ask the user) if the 25N median kill passes 8:30 (7:52) or
more than 2 25N wipes last past 9:30 (2); 318 if Eruption deaths pass 60
on 25N (41) or 200 on 25H (141), or `healers off the ooze stack` or `ooze
stack on the table side` fails over 3 (1, 1); 320 if `abomination out of
puddles` fails over 10 (7), Slime Puddle kills the abomination in more
than 3 25H pulls, or 25H Transformation deaths pass 160 (127).

**Shared code:** none touched. **Questions:** none.

## Round 33 (build `55efd424b`, round 32's code)

**Read:** window reports `w189-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide`, `--transition`, `--adds`
and `--puddles` over all 60, `--phases` over 25N and `--abom` over 25H
here and on `9afb6ab40`; the new `--gate` over both builds' 120 traces;
scratch: blast and goo hits on ooze stackers against the victim's distance
from the room's centre.

**Deaths** (25N, 25H; `9afb6ab40` in brackets): his melee 143 in 16 pulls
(73), 104 (103); Mutated Plague 129 in 9 (50); Expunged Gas 97 in 8 (88),
418 in 27 (256); Mutated Slime/Slime Puddle 50 (30), 12 (91); Eruption 23
(41), 92 (141); Bloat 12, 100 (56); Malleable Goo 12 (49); Transformation
8, 96 (127); Choking Gas Explosion 7, 9; Unbound Plague 12, Adhesive 11
(25H).

**Verdict on round 32.**
317 (39%): back-out fired, so it is the user's call (Open questions).
- 25N median kill 8:54 (7:52), and 5 wipes ran past 9:30: iccn4, 5, 8, 11
  and 12.
- `--gate`: the 39% hold ran a median 95 s to 35% (31 s from 37%), pp.gate
  holding 67.2 s (26.5).
- The first push came at a median 48 s and 37.9% (23 s, 35.8%), with an
  add up in all 27 holds (20 of 25); 18 of 27 pushed twice or more (4).
- 35% was met with an add up in 13 (8). P2 lasted a median 5:25 (4:30), and
  P3 wipes rose to 12 (7); 6 of 9 25N cloud catches came from clouds left
  from 35% (iccn9, 13, 24, 26, 27, 28).
- Root cause in the Fight model's gate line (`PutricideTargets.cpp:203-228`).
  The 84% hold shows the same: a median 94-95 s to 80% on both builds, the
  first push near 50 s and 82.4% with an add up, and 80% met with an add up
  in 14 of 30 (13). That root-causes 316's open gap.

318: partial.
- Stack out fails fell from 19 to 11 (8, 3; target at most 3) and stacker
  hits from 136 to 53 (target under 30).
- 25N goo deaths fell from 49 to 12 (target met).
- Back-outs clear: Eruption deaths 23 and 92, healers off the stack 3, table
  side 0.

320: holds.
- 252 failed 0 (11), 237 stacked 3 (20), 25H Slime Puddle deaths 12 (91).
- Back-outs clear: out of puddles 0, Transformation 96.
- Side effect: the 25H driver met 80% with a median 90.5 energy (98.5), 11
  under 80 (7). Transition chases ran unslowed 67 times in its first 50 s,
  over 19 pulls (18 over 8). Kept, one build being no trend; transition-window
  deaths still fell from 153 to 132.

**1. Stackers by his table** (20 of the 53 hits, 2 pulls).
- iccn19: goo cast at 6:17.4 landed at 6:20.9 on a victim 52.5 yd from the
  centre, 12 hits, 7 dead, opening the wipe.
- iccn8, 5:02.9: a blast on a victim 51 yd out, 8 hits.
- Cause: `OozeStackPoint` keeps only ring points within 42 yd of the centre
  (`PutricideStack.cpp:352-361`). Past about 46 yd the ring is empty,
  `StruckRing` of an empty ring is false (`:282-295`), and the stacker takes
  the base point inside the hazard.
- Built (`:363-368`): with an empty ring, `StepOut` runs while an armed blast
  or landing goo plus 1 yd, or a goo in flight, covers the base point; else
  the stacker keeps the base point.

**2. Stackers walking in** (the other 33 hits, mostly blasts with a full ring).
- iccn14: stackers dodged a blast at 5:10.4, then a new victim's stack at
  5:10.96 walked them back through it: 6 hits and 4 dead at 5:12.2.
- iccn19, 2:29-2:32: stackers walked 30 yd from near him through the bomb
  area, 8 hits.
- Also icch18 6:42 (6), icch21 7:57 (4), iccn30 2:30 (3).
- Cause: `GetPpStackWalk` walked straight to the point, and nothing checked
  the walk.
- Built (`:258-280`, `:461-468`), for a point clear of armed blasts and
  landing goo: a stacker within 1 yd of one walks to the nearest spot clear
  of them (2 yd rings to 30 yd, nearest the point first). One whose straight
  walk crosses one holds, and `IccPutricideStackAction` stops it there, free
  to cast (`PutricideActions.cpp:311-318`). Holds last 2 s at most: a blast
  is armed from 8 s and goes off at 10, and goo counts within 2 s of landing.

**Reader:**
- New `--gate`: each hold split by `pp.gate` state, with his health, the
  adds and the energy, plus the experiments cast and the adds at the
  crossing.
- The stack-out line now counts hits on a victim with no ring point in the
  room apart. Over this window that gives 20, all in iccn19 and iccn8.
- Tests added.

**Not picked:** gas cloud kited 37 (320's reserve, the gate); plague holders
healed 17 (late P3s); Blink 10 (jumps not landing farther, not root-caused).

**Next window should show:**
- `stack out of blasts and goo` at most 3 (11).
- Stacker hits under 20 (53), 0 of them on a victim with no ring point in
  the room (20).
- 25N Choking Gas Explosion deaths under 5 (7).

Back out round 33's walk-in hold:
- if Eruption deaths pass 60 on 25N (23) or 200 on 25H (92);
- or if `healers off the ooze stack` fails in more than 3 pulls (3).

Back out 320 (restore 217's stop at 100) if the 25H driver again meets 80%
with a median under 95 energy and `gas cloud kited` fails in more than 25
25H pulls (28).

**Shared code:** none touched. **Questions:** State 1.

## Round 34 (no new window; builds on round 33's `31f80dc48`)

**Read:** the window reports `w189-professor-putricide-25n-job1.md` and
`-25h-job2.md` again (round 32's code on `55efd424b`, judged in Round 33);
decisions 325, 330 and 331 and the video study
(`facts/professor-putricide-video.md`); the new `--transition` cloud block
over the 30 25H traces; `unit` rows' `mhp` for a2.

**Verdict:** none. No window ran round 33's code (`31f80dc48`, merged
untested) or this round's, so Round 33's verdicts stand. Deaths as there.

**a1, the 25H transition cloud** (30 pulls, `--transition`):
- Born 0-5 s after 80%; none died before he resumed (+38-42 s), keeping a
  median 73% health (53-95). 16 died a median 52 s after spawning (42-112),
  8 despawned in a wipe at 17-93%, 6 outlived the pull.
- Spits on it in the 52 s after 80%: 1 in 14 pulls, 2 in 16 (videos: 4).
- Gas Variable bots within 30 yd until he resumed: a median 3 of 12 living
  (1-8). They dealt a median 26% of its damage; most of the rest (median
  49%) landed after the Variables dropped.
- The first, slowed bloat's kiter ran a median 36 yd off the stack's
  middle (later bloats 31): the kite and the stack sat apart.
- So the 237 kite-through never brought the cloud into the Gas Variable
  half's reach by his table, which 330 moves to the disc.

**a2:** 25H adds 2,642,640 (25N 2,114,112), the template's 1,976,450
(1,581,160) x 1.337; him 65.26M (54.39M), x1.3. Videos: adds 2.32M (A) and
1.98M (B), him 52.7M and 50.2M. Boss doc Mechanics.

**a3:** the spot numbering reworded in the boss doc and the reader: 2-9 at
8 yd from 0 degrees, 10-17 at 16 yd from 22.5, each in steps of 45.

**Built:**
1. 325 (`Jobs/PutricideAbomination.cpp` `UpdateReserve`, `MayEat`): on
   heroic from the 84% gate's opening, the newest puddle landed since is
   saved (`pp.reserve`), so each pair's second once both are down. In P1
   it is eaten at any energy until its radius is under 5.25 yd (5 stacks,
   duty `trim`), once, then left; a superseded one is eaten whole at any
   energy. From P2 it is edible like any puddle while an eat doesn't
   overflow 100. Cleared in P3.
2. 330 (`PutricideCommon.h` `ICC_PP_DISC_STACK`, `PutricideStack.cpp`
   `DiscStackPoint`): in P2's heroic transition the pre-stack is (4361.23,
   3222.87), 12 yd at 67.5 degrees off the centre, while no puddle edge plus
   a yard or bomb blast reaches within 4 yd; else the nearest clear point
   on 2-8 yd rings (16 bearings); else the spot. The 35% transition keeps
   the table point and its 13 yd reach check (the disc point lies 20.4 yd
   from spot 22). The slowed kite's leg ends follow the new point.
3. 331: `GATE_PHASE2_PCT` 39 to 37 (`PutricideTargets.cpp`).

**Reader:** `--transition` adds the saved puddle (stacks at 80%, eats until
he resumes) and the cloud block above; `--guide` adds `325 one puddle saved
for 80%`, 252 leaves saved puddles out, 237 stacked reads 80% against the
disc point (8 yd), 303 from 37%. Tests added.

**Next window should show** (25H unless noted; Round 33's targets too):
- `325` passing in most pulls reaching 80%; 252 failing at most 3 (0).
- `237 stacked before the pick` at 80% within 8 yd of the disc point,
  failing at most 5 (3).
- Transition cloud: a median under 40% health as he resumes (73%), dead
  before then in most pulls (0), Gas Variable bots within 30 yd a median
  6+ (3), 3+ spits in the 52 s after 80% (median 2).
- `gas cloud kited` under 20 (28); Expunged Gas deaths under 300 (418).
- 25N: median kill under 8:30 (8:54), at most 2 wipes past 9:30 (5),
  35% met with an add up in at most 10 pulls (13).

**Back out:**
- 325 (every puddle eaten as it lands again) if Slime Puddle deaths pass
  60 (12) or 252 fails in more than 3 pulls (0).
- 330 (the table pre-stack at 80% again) if `237 stacked before the pick`
  fails in more than 5 pulls (3) or deaths in the transition's first 50 s
  pass 132 (132).
- 331 is the user's: if 25N meets 35% with an add up in more than 12
  pulls (13 at 39%, 8-12 at 37%), ask.
- Round 33's walk-in hold and 320 back-outs stand.

**Navprobe before merge:** (4361.23, 3222.87, 389.40), the 80% pre-stack,
and its 2-8 yd rings.

**Shared code:** none touched. **Questions:** none.

## Round 35 (build `6bfeb8f2b`, rounds 33-34's code; user-ordered)

**Read:** `w195-professor-putricide-25n-job1.md` and `-25h-job2.md`
(`6bfeb8f2b`, 30 + 30 pulls, 60 raids at once) and
`w199-professor-putricide.md` (25N on the upstream merge `9aed8c1b4`, 33
traces); `--guide` and `--transition` over every trace; decisions 341-346;
the user's 25H recording, trace `631_6_professor-putricide_1797795476`.

**Deaths:** 25N `6bfeb8f2b` 20 clean kills; wipes iccn19 (63%) and iccn2
(35%) to Expunged Gas after an eruption, 8 in P3 (Mutated Plague 102 in
7 pulls, his melee 87, Mutated Slime 55). 25H 1 kill (icch2, 5 deaths);
10 wipes in the 80% transition's first 50 s (Expunged Gas chains), 7 more
at 72-82%, 12 in P3 (his melee, Mutated Plague in icch1 and icch21,
eruptions in icch27 and icch30). 25N `9aed8c1b4`: 20 clean, Mutated
Plague 102, his melee 101, Mutated Slime 43, Expunged Gas 42.

**Verdict on rounds 33-34** (their first window):
- 33: stack out of blasts and goo 25N 3 of 29 (8), 25H 0 of 13 (3): holds.
- 325: 0 of 29 25H pulls fail, 252 0 (0); the driver met 80% with a
  median 100 energy (90.5): holds.
- 330: Gas Variable bots within 30 yd of the transition cloud a median 9
  (3), yet it kept 67% as he resumed (73%), dead before in 3 of 29 (0),
  2 spits (2). Both back-outs fired (237 stacked 7, transition deaths
  273); 330 is the user's, so question 1, not a back-out.
- 331: 25N `no add at a transition` 9 (13), clean 20 (15), median kill
  7:58 (8:54), 4 wipes past 9:30 (target 2): holds.
- Missed: 25H `gas cloud kited` 27 (target 20), Expunged Gas 375 (300).

**Picked:** the user's 341-345, nothing else.

1. **341.** `PushLeadMs` (`PutricideTargets.cpp:91`) read the 80% lead
   off the last add's kill rate: in the recording ~130k a second against
   ~200k on him, a 14 s lead, so a due experiment held every gap, every
   hold reached its cap and the driver idled (1:13-1:15, 1:36-1:52,
   2:16-2:29). Fix: `UpdateGateState` (`:213`) writes `5`, open, on
   heroic P1 above 83% with no ooze or cloud, which `IsPpGateHolding`
   excludes, so the brake lets go and the slash takes him;
   `TrackBossLoss` (`PutricideTick.cpp:98`) keeps his health lost over
   the last 20 s the raid was on him (no add, no hold, not passive), and
   the P1 lead reads that, 5 s of it at least, else 10 s.
2. **342.** The flank turn (`FlankOf`, old `PutricideStands.cpp:213`)
   only took puddles within 10 yd of the spot: on `6bfeb8f2b` he stood
   within 6 yd of the meal's edge at 0-13% of 25H eats, a median 13-20
   yd off. Fix: `MealHold` (`:347`) takes the driver's meal (`pp.meal`),
   picks a point 3 yd off its edge (`PickMealPoint`, `:278`: a tangent
   from afar, nearer the holder; else 32 bearings out from him), kept
   while the gap stays 1-6 yd and 3 yd off other puddles. The holder
   drags him there, then stands square to the radius, the side nearer it
   first. `UpdateMeleeStand` (`:389`) puts melee damage dealers on him at
   his far side, turned up to 90 degrees to clear puddles by growth plus
   a yard. No meal: the holder stays unless a puddle reaches it.
3. **343.** The kite action called `UseNitroBoosts` on every accepted
   walk (old `PutricideActions.cpp:279`), and class Sprint and Dash ran
   free: 25H uses a median 24-31 yd off the cloud. Fix:
   `GetPpKiteBoost` (`PutricideKite.cpp:310`), node `icc putricide kite
   boost` above the kite: Nitro Boosts, else a rogue's Sprint, else a
   cat's Dash, once the cloud's body is within 8 yd; class `sprint` and
   `dash` blocked while live.
4. **344.** `UpdateRejuver` (`PutricideHeals.cpp:98`, `pp.rejuv`): the
   lowest-guid restoration druid bot not riding, driving, kiting or an
   ooze victim, P1-P2; `GetPpRejuvTarget` (`:109`) casts on the charmed
   abomination under 92 energy within 40 yd and in sight, with no own
   Rejuvenation on it.
5. **345.** No circle was ever placed. Fix: a between-pulls node in his
   lab walks each warlock bot to (4356.64, 3232.90) and summons it there
   (`GetPpCirclePrepull`, `PutricideStands.cpp:919`); live, a warlock
   parked on its slot re-summons with none up, or in P3 on the table spot
   with its circle over 12 yd off (`IsPpCircleDue`, `:939`); `pp.circle`
   per warlock.

**Reader:** `pp.gate` `5`, five `--guide` lines (341-345, the Nitro line
replaced by 343's), tests for each. On `6bfeb8f2b` 25H: 341 fails 24 of
24 (dealers on him 0-2% of the open time), 342 30 of 30 (melee inside
the meal 0-2%), 343 30 of 30 (plus class Sprint and Dash off kites), 344
30 of 30 (no cast), 345 n/a (no key); the recording: 341 6% of 2.5 s,
342 1% of 58 eats (median 16 yd off), 343 1 of 18 uses close, 8 off a
kite.

**Retunes** (lane numbers, back-outs):
- 343's 8 yd read off the cloud's body (14.6 yd between centres; the
  catch at 9.4): raise to 12 if 25H `gas cloud kited` fails over 27
  pulls (27) or 25N over 7 (7).
- 342's point 3 yd off the edge, kept within 1-6: move to 5 if 25H Slime
  Puddle deaths pass 60 (34) or 25N Mutated Slime 80 (55).
- 341's 20 s loss window: shorten to 10 s if the 341 line passes but 25H
  `no add at a transition` fails over 15 (24).

**Next window should show:**
- 341 passing in most 25H pulls it applies to; 25H `no add at a
  transition` under 15 (24), Expunged Gas under 300 (375).
- 342 passing in most pulls; 236 by his table at most 4 (4).
- 343 passing every pull, no class Sprint or Dash off a kite.
- 344 passing in every pull with a restoration druid bot.
- 345 passing every pull with a warlock bot; Blink at most 4 (8).

**Navprobe before merge:** (4356.64, 3232.90, 389.40), the pre-pull
Demonic Circle point, 9.9 yd south of spot 22. Meal points and melee
stands are derived at run time.

**Shared code:** none. **Questions:** State 1-3.

## Round 36 (build `0da797d16`, round 35's code; user-ordered)

**Read:** `w201-professor-putricide-25n-job3.md` and `-25h-job4.md`
(`0da797d16`, 30 + 30 pulls); `--guide` over every trace; decisions
360-365.

**Deaths:** 25N 22 kills, 20 clean; wipes iccn25 and iccn14 at 33%
(Expunged Gas chains at 7:09-7:12), 5 past 9:30 (his melee 91 in 9
pulls, Mutated Slime 59, Mutated Plague 31). 25H 2 kills (icch13 A, 3
deaths; icch17 B, 1); Expunged Gas 232 (375), Eruption 220 (125), his
melee 130, Transformation 111, Mutated Plague 57; 18 wipes at 62-86%.

**Verdict on round 35** (its first window; `6bfeb8f2b` in brackets):
- 341: 25H dealers on him 10-49% of the open span (0-2%), line 3 of 25
  passes; `no add at a transition` 19 (24). Moved, not done; the back-out
  (341 passing, no-add over 15) did not fire.
- 342: him 0-6 yd off the meal's edge at 5-37% of eats (0-13%), a median
  7.5-14 yd (13-20); fails 60. No back-out fired (Slime Puddle 30, 25N
  Mutated Slime 59).
- 343: 25H 26 pass, 1 fail, 25N 7 pass: holds; cloud kited 25H 19 (27).
- 344: Rejuvenation 32-84% of ridden snapshots (no cast); fails 41.
- 345: 2-3 of 3 warlocks with a circle (none); fails 14; Blink 9 (8).
- Composition: 25N A 7, B 4 (5), C 9 (8) clean; 25H A 1, B 1, C 0.

**Built:** the user's 360, 361, 362 (c), 364, 365; nothing else but the
pet hold, which 364 needs.

1. **360.** `PushLeadMs` (`PutricideTargets.cpp:91`) reads
   `BossLossPerMs` at both transitions; the add kill rate
   (`TrackAddKills`, `addKillPerMs`) is gone.
2. **361, 362 (c).** `PlaceStand` (`PutricideStands.cpp:647`) gives every
   caster and healer off other duties a place outside heroic P3
   (`Places`, :537), seeded where it stands. `PlaceBroken` (:573) checks
   room, reach of `AimOf`'s aim (:543: ranged a live ooze's kill pick, else
   him, 30/35 yd, the hunter floor; healers his victim, else the waiter,
   else him, 34.5), puddles with growth, gas, armed blasts, landing goo,
   and on heroic 4.5 yd off `UpdateSpacers`' still bots and places
   (`PutricideStands.cpp:958`). Broken: `PickPlace` (:617), rings 1.5 yd
   to 50 yd, 24 bearings, stricter margins, the nearest ring first.
   `UpdateStand` (:997) runs places before `pp.stay`; the slot group runs
   only in heroic P3 (`AssignSlots` behind `PlagueBounces`). `pp.place`.
3. **364.** `TickPpOpening` (`PutricideTick.cpp`) with him idle in the
   lab: Festergut's readiness (alive, login grace, blessings, a ritual
   portal 10 s) then `UpdateOpeningPlaces` (`PutricideStands.cpp:1258`):
   hunters spot 22's back row, healers then casters its group slots, melee
   toward 22, each past `OpeningClearance` (aggro range + combat distance
   + 3, pets' reach and follow distance added), spaced 4.5 (melee 2.5) by
   `OpeningPoint`. Node `icc putricide opening` walks it; `opening hold`
   owns movement; Ritual of Souls held once ready. `pp.openlead`,
   `pp.openheld`.
4. **Pet hold.** `icc putricide pet hold` (Festergut's): passive, positive
   autocasts off, `pet acid spit` blocked, from the opening's readiness
   until a tank held him 2 s, or 5 s after the engage (`UpdatePetHold`,
   `pp.petsfree`, `pp.petbuffs`).
5. **365.** `PreStacking` and `TransitionStackAt`
   (`PutricideStack.cpp:102`, :111) stack only at 35%; the disc point is
   gone. A rooted victim still draws the stack and the slowed kite at 80%.

**Reader:** 236 judges his table share only; 237 stacked reads 35% only;
new lines 361 casters and healers still, 362 ranged in reach of oozes,
364 opening places, tank first at the pull; tests for each. Baselines on
`0da797d16` (25N, 25H): moving 30%, 38% and 135, 172 yd a minute (target
20%, 80); in reach off a stack 57%, 62% (85%); first damage 5.6 s, 5.6 s
(4.5), ranged and healers 57, 58 yd from spot 22 (20); tank first 6, 3
of 30.

**Retunes** (lane numbers, back-outs):
- Puddles 2 yd ahead when picking: raise to 4 if 25N Mutated Slime
  passes 80 (59) or 25H Slime Puddle 60 (30).
- Opening clearance 3 yd past his aggro range: raise to 5 if `tank first
  at the pull` names a player bot other than a tank in over 3 pulls.
- Place keep margin 0.75 yd, pick margin 1.75: raise both by 1 if 25N
  Choking Gas Explosion plus Malleable Goo deaths pass 40 (23).

**Next window should show:**
- 361 passing most pulls; 362 off-stack reach 85%+.
- 364 first damage 4.5 s or less, the raid within 20 yd of spot 22.
- Tank first at the pull in every pull.
- 25H 80% transition's first 50 s under 200 deaths (259); 237 stacked
  passing at 35%; 25N `no add at a transition` under 13.
- 25N clean 20+, 25H Ooze Eruption at most 220.

**Navprobe before merge:** the opening places, simulated for a 25-man
raid (z 389.40), 26-35 yd south of him: hunters (4356.64, 3224.78),
(4351.68, 3225.48); healers (4356.69, 3234.30), (4351.78, 3234.68),
(4346.77, 3236.07), (4354.19, 3229.89), (4361.52, 3234.85), (4359.18,
3229.90); casters (4365.88, 3236.17), (4342.49, 3238.21), (4348.55,
3231.67), (4370.03, 3238.28), (4364.77, 3231.71), (4343.80, 3232.44),
(4338.64, 3241.12), (4370.02, 3233.68), (4374.62, 3236.62); melee
(4358.81, 3232.92), (4356.93, 3231.31), (4354.01, 3232.89), (4360.96,
3231.69), (4351.88, 3231.62), (4357.00, 3228.31); back-row reach
(4343.26, 3230.74) to (4370.02, 3230.74). Places in the fight are derived
at run time within 42 yd of the centre.

**Shared code:** none. **Questions:** State 1-2.

## Round 37 (build `910f38ce5`, round 36's code; user-ordered)

**Read:** `w204-professor-putricide-25h-job1.md`, `-25n-job2.md` (30 + 30
pulls), `--guide`, `--catches`, `--steps` over every trace; decisions
374-380; the core script.

**Deaths:** 25H Expunged Gas 301 (18 pulls), his melee 129, Eruption 101,
Mutated Plague 47, Transformation 39, Bloat 31, Unbound Plague 19, Slime
Puddle 9; 25N his melee 68, Mutated Slime 27, Mutated Plague 26, Expunged
Gas 14.

**Verdict on round 36** (`0da797d16` in brackets):
- 365: the 80% transition's first 50 s killed 186 (259): holds.
- Pet hold: first target no tank in 10 pulls (51): holds; players taking
  him over 3 pulls fired its back-out, the margin 3 to 5 yd (now 374's).
- 361: moving 18% (25N) and 29% (25H), 90 and 138 yd a minute (30, 38; 135,
  172); 362 reach 83% and 84.5% (57, 62): moved, not done.
- 360: no add at a transition 25N 6 (13), 25H 17 (19).
- 364: failed. First damage 5.6 s as before; the readiness waited for
  blessings, so the raid stood at the entrance in 29 of 60. No other
  back-out fired (Mutated Slime 27, bomb and goo deaths 18).
- Clean: 25N A 9, B 7, C 9; 25H A 2, B 2, C 4.

**From the core script:** nothing hits the raid as a whole in the first
10 s (State). Two slimes at 6 yd: the stand ends within 200 ms of the first
one's landing and 6 yd take 1-1.3 s, so about one tick of each (25H 14k,
25N 11k), fanning over the open half to places 10.75 yd off, 13.75 off the
saved one.

**Built, all seven, at every difficulty:**
1. **374** `UpdateOpeningReady` (`PutricideTick.cpp:317`): no blessing wait.
   `UpdateOpeningStand` (`PutricideStands.cpp:1133`): W for all, 0.3 yd.
   `UpdateSpot` (:889): `pp.wall` to the first slime, 16 s at most.
2. **375** `UpdateReserve` (`PutricideAbomination.cpp:266`), `Edible` (:65).
   On normal the last eats start at the 37% gate: Tear Gas stuns the rider.
   The driver keeps the ride through the heroic 35% transition.
3. **376** `UpdateHold` (`PutricideStands.cpp:339`).
4. **377** `AtPpTable` (`PutricideState.cpp:156`): to his table once he
   drinks or fights again; the pre-stack is gone.
5. **378** `PutricideKite.cpp`: `PlanRoute` (:326), `HoldsHere` (:439),
   for a slowed cloud only: an unslowed one's kiter has its casts cut. In a
   slowed catch the old code held from a 49 yd gap to 19, then `locked`.
6. **379** `PutricideRound.cpp`, `RoundHold` (`PutricideStands.cpp:465`),
   `LeavesStraight` (`PutricideDodge.cpp:79`).
7. **380** `PlagueBounces`, the group and its slots are gone; the pass line
   runs in P3 (the decision's assumption).
8. **345**: the third warlock is always the Affliction one, channelling Ritual
   of Souls: the duty asked `CanCastSpell`, false while it channels or walks
   (`GetPpCirclePrepull`, `PutricideStands.cpp:1049`). Not the pet hold.

**`--guide`, `910f38ce5` value (25H; 25N) and aim:**

| Line | Was | Aim |
|---|---|---|
| 374 on W at the pull, then to the first slime | 0 of 23; 0 of 24, 0% | all, 90%+ |
| 374 Disengage, Blink before it | 0; 0 (nobody near him) | 0 |
| 374 first slimes off W | 43.5, 50; 43, 46 yd | 8 at most |
| 364 first damage | 5.6; 5.65 s | 4.5 |
| Tank first (fails) | 4; 6 | 0 |
| 375 wall slime alive to 35% | 0 of 30; 0 of 30 | all |
| 375 picks under 45 energy, a pull | 2 of 8; 0 of 4 | 0 |
| 376 within 12 yd of (4388, 3213) | 0%, 39 yd off; 0%, 38 | 50%+ |
| 342 melee in a slime | 4%; 8% | 5% at most |
| 377 raid from his table at 35% | 12 yd | 20+ |
| 378 catches, their dead | 28, 302 (15 unslowed); 2, 17 | 0 |
| 378 chases with no turn back | 78%; 86% | 80%+ a pull |
| 379 turns; bot-seconds in streaks | 244, 121; 326, 159 | 40 s a pull |
| 380 P3 length; raid damage a second | 91 s, 117k; 102 s, 178k | shorter |
| 380 Unbound Plague deaths | 19, 3 pulls in P3 | 0 in P3 |
| 345 circle (fails) | 20; 27 | 0 |

**Next window should show** the aims above, 25H Ooze Eruption at most 101,
Expunged Gas under 150, 25H clean 12+, 25N 25+.

**Retunes and back-outs** (lane numbers):
- Saved slime bitten from 7.5 to 5 yd: bite to 9 if the energy line fails
  over 10 25H pulls with it alive; cap 20 to 15 if Slime Puddle passes 30
  (25H 9) or 25N Mutated Slime 50 (27).
- Hold gap 3.5 yd off its edge: to 6 if 342 fails over 15 pulls.
- 376: 25H Eruption over 150 with the ooze's first eruption under 10 s: hold
  him 10 yd toward the centre.
- Opening margin 5 yd: 7 if a player but a tank is first in over 3 pulls,
  with 345's circle spot 2 yd farther off: it lies 30 yd from him, and 23 of
  aggro plus 7 would pin warlocks there.
- Kite hold from 24 yd, kept to 16: both up 4 if slowed catches pass 10.
- 380: Unbound Plague deaths in P3 over 10: receivers from the 6th second.
- Kite planner cost: 12 legs, 24 routes; halve the beam if the map update
  slows.

**Navprobe before merge** (z 389.40; W done): the green spawn (4388, 3213)
with stands 9.1 yd round it; hold points on the line from W, (4394.7, 3224.2)
by a 5 yd slime, (4392.1, 3219.9) by a 10 yd one; tank and melee there
(4402.5, 3219.5), (4386.9, 3228.9); places by W, (4390, 3225), (4404, 3222),
(4390, 3240). All others derive at run time on `OnPpFloor`
(`PutricideCommon.cpp:48`): 42 yd of the centre, or 20 of W half a yard
inside its wall line.

**Not changed:** `RedirectRunning` (shared `RaidOpener.cpp`) frees a rogue
from the opener hold for Tricks on anyone, 33 of 60 pulls. **Shared code:**
none; the ICC README's key list. **Questions:** none.

## Round 38 (build `18506d3c4`, round 37's code; user-ordered: 414 (l))

**Read:** `w205-professor-putricide-25h-job1.md`, `-25n-job2.md` (30 + 30
pulls); `--guide`, `--catches`, `--gate`, `--steps` over all 60 traces; the
25H recordings `631_3_professor-putricide_1798106806` (pull 1) and
`_1798107385` (pull 2).

**Deaths:** 25H Expunged Gas 256 (14 pulls), melee 100, Eruption 93 (18),
Mutated Plague 66 (5), Slime Puddle 44 (43 in P3), Transformation 36, Bloat
19, Unbound Plague 14; 25N melee 62, Mutated Slime 51 (P3), Mutated Plague 18.

**Verdict on round 37:** 374 (on W 60 of 60, first damage inside 4.5 s in 53),
375's wall slime, 377, 380, 342, 362 and the circle hold; 376 in 37 of 60; 378
halved the catches (17 of 256, 28 of 294), not in the heroic transitions; 379
holds but for P3. Fired back-outs, none taken:
- Opening margin: a healer or ranged bot first in 14 pulls, for 0.2-2 s from
  52 yd, nobody hit before the tank had him. The reader now says so.
- Saved slime cap: all but 1 of the 95 slime deaths are P3 pairs.
- Kite hold +4 yd: the slowed catches (15) have the causes below.

**Root causes and fixes** (`src/Ai/Raid/ICC/Putricide/`):
1. **Kiter thrown or led back** (13 slowed catches in the transitions).
   `ChaseFor` drew the route to the ooze stack at 0.1 a yard, up to 24 cost
   against 12 for a catch, and `DangersFor` skipped the eruption. icch28 4:36
   thrown from a 31 yd gap to 10; icch22 5:23 and icch4 5:13 thrown aside,
   then walked back into it. Now 15 yd off every other rooted victim, 4 a
   second, in every phase; a leg at a cloud under 30 yd off costs up to 6.
2. **Hopeless route kept.** One planned before the spit landed had gap 0, so
   `RouteKept` never dropped it: icch5 5:41 turned from 27 yd into the cloud.
   A route under 16 yd is planned again every 400 ms, the safer kept.
   Caught routes now score by how late.
3. **Boost** assumed for the whole route (pull 1, 8:09-8:18: turned past the
   cloud, Nitro ended, caught) and fired at 9.5-10 yd, the catch's distance.
   Now 7 yd/s once it ends; used from 12 yd (343, lane may tune).
4. **Pull 2, 4:57 of the video: Killing Spree, not an eruption.** Icijaf cast
   it 0.7 s before the bloat landed; it dragged him back every 0.5 s, then
   his kite walk was refused as a duplicate for 2.5 s: `WalkTo` restarted the
   stall clock at each refusal. Caught at 9 stacks, 22 dead. The spree is
   blocked while a cloud picks and for the kiter; the clock runs from the
   last accepted walk.
5. **P3 pockets** (all 4 25N wipes, icch1, 7, 17). Grown slimes closed round
   the raid, `PpRoundPoint` fell back to the straight line and the dodge
   turned it back: iccn4 25 alive at 8%, 5 healers and 10 ranged turning for
   38 s, then his tank died and the plague healed him to 20%. `UpdatePpFloor`
   maps the dry floor; places, and the P1-P2 hold point, leave ground about
   to close (204 of 223 still had a dry way), a bot already shut in wades once
   or stands and casts. His P3 spots don't read it.
6. **Gate.** 14 experiment holds begun within 0.9% of the crossing all leaked
   over it, 8 with an add up; pull 1 at 0.7% too, two oozes and a cloud. No
   such hold within 1%.

**Replay** (`PlanRoute` in Python over the window's 387 chases, eruptions and
slimes as traced), caught old and new: transitions slowed 23, 3 of 130; other
slowed 6, 3 of 236; unslowed 21, 15 of 21. Seconds within 15 yd of the stack
0.79, 0.36 a chase.

**Reader:** 414 replaces 237's kite line; 379 counts only turns by the dodge;
374's slimes spare one drawn by a tank or the driver; 239's first swing is
heroic only (Tear Gas); the first target passes when a tank has him before he
hits anyone; `--steps` adds `pp.wade` and `closing`.

**Next window should show** (25H, 25N; was): 414 fails 0 (23, 9); slowed
transition catches 3 at most (13); Expunged Gas under 100 (256); 379 streaks
40 s at most a pull (mean 30, 71; worst 403); no `Killing Spree` on a kiter;
transitions with an experiment up 8 at most of 60 (10); 25N clean 25+, 25H 14+.

**Back-outs** (lane numbers):
- Boost 12 yd: 8 if boosts are on cooldown for 5 unslowed chases it saved
  before, or two uses a fight are spent on slowed clouds.
- Eruption cost 4, toward cost 6: 2 and 3 if other slowed catches pass 5 (2).
- Gate 1%: 0.5 if over 8 of 60 transitions meet an experiment's add.
- Wades: if Slime Puddle and Mutated Slime deaths pass 44 and 51, the longest
  wade 4 to 2 s; if the hold point moves over 20 (25N) or 25 (25H) times a
  minute from 0:11 to 35% (`--spots`, 17 and 21 on `18506d3c4`), drop the
  closing rule from `HoldFouled`, keep it for places.

**Navprobe:** none; every new point derives at run time on `OnPpFloor`.
**Shared code:** none. **Questions:** none.

## Round 39 (build `24171ceaa`, round 38's code; user-ordered: 422)

**Read:** `window218/early/q-professor-putricide-3.md` (23 valid pulls 25H)
and `-1.md` (5 of 25N): `--guide`, `--window`, `--catches`, `--gate`,
`--steps` over all 28 traces; the video study's `facts/ours.md`, `walks.md`.

**Deaths:** 25H Expunged Gas 95, Mutated Plague 95, his melee 95, Eruption
87, Transformation 20, Slime Puddle 19, goo 18, Unbound Plague 9, Bloat 6;
25N melee 31, goo 3, blast 1.

**Verdict on round 38** (aim; found):
- Slowed transition catches 3 at most; 3, two of them killing 22 and 23
  (13 before). All catches above 2 stacks 10 of 205 chases, 0 of 22 at 25N.
- Expunged Gas under 100; 95 in 23 pulls (256 in 30). No Killing Spree on a
  kiter. Holds.
- 414 fails 0; 14 of 23 and 0 of 5, all 25 s or less: 22 s near the stack, 6
  walks at the cloud, 4 kiters hit by an eruption. Better, not done.
- 379 streaks 40 s at most; 16 of 23 and 4 of 5 pulls, worst 87 s (403).
- Experiment's add up at 8 of 60 crossings at most; 8 of 44 at 25H alone.
  **Its back-out fired**, change 1 replaces the rule.
- Clean 25H 14+ of 30, 25N 25+; 7 of 23, 4 of 5. The boost, eruption and wade
  back-outs did not fire.

**25H wipes, first cause:** an add up at a crossing 7, a caught cloud 2, his
tank dead as he returned 2, P3 too slow 2, an ooze living 60 s at 35% 1.

**The seven changes**, a commit each, at every size and difficulty but 2.
"Was" is 25H on `24171ceaa`, 25N in brackets.

| # | Now | Was | Should show |
|---|---|---|---|
| 1 `82bb470c9` | No crossing while an ooze or cloud lives, for 8.5 s from a cast, or with the next cast due before he would cross at his measured rate | a third add at 11 of 44 (2 of 5 at 35%) | 2 of 60 at most |
| 2 `6586f6f39` | Heroic transitions: ranged and healers fight within 14 yd of (4364.6, 3225.6), going back to 9 | 28, 18% of the time there; 199/125, 195/123 yd a minute | 60%+; about 82/86, 95/89 |
| 3 `16fd02325` | 12 share an eruption: who stands there, then the nearest free ones who arrive in time | 9 or fewer at 34, 46%; 39% of the called not hit | 24, 36%; under 20% |
| 4 `59fe8dd1f` | A place is wherever a dodge, throw or stack left the bot; 4.5 yd only near a plague carrier | 4.7 new places a minute (3.7) | 3 at most |
| 5 `4d8dd5c04` | Melee take the nearest clear point behind him; as he crosses on heroic, straight to where the ooze appears | 229 yd a minute P2, 222 P3 (228, 200); 10% near the ooze | 180 at most; 50%+ |
| 6 `562447986` | He stays until a slime, bomb, closing floor or lost line forces a move | 121 yd a minute P2, 139 P3 (106, 156) | 90 at most |
| 7 `126ef98bf` | Bites from within 13 yd of the slime's middle, at any energy | 47% of bites reach, slime median 16 yd (48%, 17) | 90%+, 9 yd at most |

**While change 1 holds:** the raid kills the add, the holder keeps him, the
abomination stops swinging at him. Bloodlust comes in P3 only, so it is never
due in a hold; his strategy has no potion rule, so potions follow the bots'
own. The abomination still slows clouds, spits on no ooze (303) and refills
from slimes. An add that cannot be killed stops counting at 60 s, an
experiment 10 s overdue too; the energy hold still ends at 45 s. Within 0.6%
only a live add or a cast stops him. With a cast every 35-40 s holds chain, so
from 120 s after the gate began only a cast under 8.5 s old holds him (added
in review; Estimate: from 84% a median 86 s, over two or three casts). A hold
leaks 1.0-1.3% in 10 s, so a long one can still drift over: that is what the
back-out counts.

**Changes 2 and 3 meet:** nobody waits for a victim. Bots fight from the
place; when the ooze picks a victim elsewhere, those who can be there before
the hit go: up to 28 yd off with the victim 25 yd from the ooze, 17 yd at 10.
After the hit those past 14 yd walk back to 9. For a far victim fewer than 12
come; the replay's 24 and 36% count that. The normal transition gets no
place and no waiting spot: Tear Gas stuns the raid.

**Reader:** a line per change, `422.1` to `422.7`; `--window` prints all
seven over report files; 375 and 342 count only bites that reach, 376
measures to where the ooze appears.

**Next window should also show:** about 3.4 healers within 40 yd of his tank
in the first 10 s back after 35% (2.8), 25H clean 14+ of 30.

**Back-outs** (each reverts its commit; 53 pulls of `18506d3c4` and
`24171ceaa`, then `24171ceaa` alone):
- 1: over 2 of 60 crossings with a third add (of an experiment
  just cast: 14 of 100, 8 of 44; any add: 11 of 44).
- 2 and 3, together: hits on 9 or fewer in transitions over 34 / 43% at 80 /
  35% (34 / 43; 34 / 46).
- 4: over 23 Unbound Plague deaths in 53 pulls (23; 9 in 23).
- 5: melee slime time over 1.3 s a minute, 1.4 at 25N (1.3, 1.4 on
  `24171ceaa`).
- 6: over 4 tank or melee slime deaths in P3 in 23 pulls (4, and 0 in
  5 at 25N, on `24171ceaa`).
- 7: none, a bug under 375.

**Lane numbers:** place 14 and 9 yd, sharers 9 and 8 yd from the victim,
melee arc 75 and 85 degrees, carrier 10 yd, hold point 10 yd from the ooze
(15), push 2 s of slack, 1.5 once begun, the whole hold 120 s.

**Risks taken:** from the place's far side a cloud at its spawn (35 yd) is out
of reach until it moves; 376's 12 yd may still miss, since he stays where he
was forced.

**Navprobe:** (4364.6, 3225.6, 389.4) and eight points 9 yd round it are on
floor (the plan's probe). New: `ICC_PP_OOZE_SPAWN` corrected to (4380.4,
3206.6, 389.4), read from traces, between probed rings; it only aims melee and
the hold point, whose points derive on `OnPpFloor`. **Shared code:** none.
**Questions:** none.

## Round 40 (build `24171ceaa`, round 38's code; user-ordered: 421)

**Read:** `--ahead --window` over 35 pulls at 25N and 53 at 25H on `18506d3c4`
and `24171ceaa`; a replay of all their phase 3s and those of `910f38ce5` at 25N
(64 and 47).

**The failure:** in P3 his swings land 25-28k, and at 25N 7 of 35 pulls lost a
tank from 60% health or more within 4 s, at 25H 5 of 47, no heal under way at
the first swing of any. A heal was under way at 35% of his swings.

**Fix:** the shared predictive healing on his P3 swings (`PutricidePredict.cpp`,
boss doc's Duties): two healers time their cast heal to land 0.3 s after a
swing that would leave the tank under 40%, one where the raid has 2 or 3; every
healer's instants go on a tank the next swing would kill. The tank taking him
over counts from the moment he turns to it. A healer with a kite, a plague, an
ooze walk or a dodge does neither, so round 39's changes keep their bots. One
path at every size and difficulty, with a real player or without; players'
heals count as under way.

**Replay**, tanks killed in P3, without and with it (pulls in brackets):

| | our gear | item level 245 | 226 |
|---|---|---|---|
| 25N, 64 P3s | 12 (10), 5 (4) | 21 (17), 10 (8) | 49 (37), 27 (20) |
| 25H, 47 P3s | 3 (3), 0 | 9 (8), 2 (2) | 23 (20), 12 (11) |

Scaled how: tank health x0.93 and x0.83, his swings through armor x0.97 and
x0.92 (25,000 assumed), heals and shields x0.91 and x0.82. Swings with a heal
under way go from 34 to 54% in our gear at 25N, 41 to 64, 44 to 81%. The cost:
12-28 heals ahead a minute, a quarter of it overheal, 3-8 heals on the raid a
minute not cast. The replay cannot heal the raid less and see it die: hence the
raid death back-out.

**Next window should show** (`--ahead --window`; was, 25N of 35 P3s, 25H of 21
on `24171ceaa`):

| Line | Was | Aim | Back out |
|---|---|---|---|
| tank dead within 4 s from 60%+ | 7 pulls, 3 | 3 of 30 at 25N | - |
| tanks his swings killed | 17 in 8, 6 in 4 | 8 in 30 pulls | in 12 of 30 pulls |
| heal under way at a swing | 35%, 35% | 50% | - |
| health a swing left, lowest tenth | 39%, 34% | 45% | - |
| kills of the pulls that reached P3 | 30 of 35, 9 of 21 | 27 of 30 | under 23, 6 of 30 |
| healer mana 45, 90 s into P3 | 77, 77%; 51, 58% | same | under 65%; 45% at 90 s |
| raid deaths to the first tank death | 1.23, 8.33 a pull | same | over 2, 13 |

At item level 245 and 226 the replay loses tanks in 8 and 20 of 64 P3s with
it, 17 and 37 without. Pulls of round 39's code without this round's, read with
`--ahead --window`, make a better Was.

**Apart from round 39's back-outs:** all of these read P3 alone, and 39's P3
ones (5, 6 and Unbound Plague) count slimes and the plague by name. If the raid
death line fires, take those out first. In doubt, half a window with
`Playerbots.RaidPredictiveHealing = 0`: `--ahead --window` prints both halves.
Backing out is a revert of this round's commit.

**Result** at 25H (window 220, 27 P3s, read 2026-12-27): stays. No tank dead within 4 s from 60% or more and none killed by his swings (3 in 21
and 6 in 4 pulls), 25 kills of 27 (9 of 21), the lowest tenth of a tank's health after a swing 48% (34%), a heal under way at 40% of his
swings (35, aim 50). Healer mana 46 and 55% (51, 58), under the 65% line that 25H never met before it either; raid deaths 2.19 a pull (8.33).

**Shared code**, a commit each before this one: a cast's top roll read in one
place (`bd210f754`); an absorb soaks only its own damage types, Anti-Magic
Shell and Zone by their percent (`cb627a433`); Power Word: Shield counted as an
absorb, not a heal, one at a time (`437a187bc`). The last two move every boss
with the prediction: replayed on the Lich King, Sindragosa and Thorim the share
of big hits with a heal under way fell by at most 1.1 points (Sindragosa 25H
2.5), inside the back-outs.

**Reader:** `--ahead` and its window. Tested. **Navprobe:** no new place.
**Questions:** none.

### Round 39 (422), judged on window 220: all seven changes stay

| Change | Aim | Now |
|---|---|---|
| 1 no crossing with an add | a third add at 2 of 60 | 2 of 57 |
| 2 transition place | 60%+ of the time there; 82/86, 95/89 yd a minute | 72, 71%; 153/133, 151/118: walks more than wanted |
| 3 twelve to an eruption | hits on 9 or fewer 24, 36%; under 20% of the called missing | 30, 29%; 11% |
| 4 place where a dodge ends | 3 new places a minute | 3.0; 9 Unbound Plague deaths |
| 5 melee nearest behind him | 180 yd a minute; 50%+ near the ooze | 184 in P2, 132 in P3; 97% |
| 6 he moves when forced | 90 yd a minute | 73 in P2, 105 in P3, no slime deaths |
| 7 bites within 13 yd | 90%+ reach, slime 9 yd | 96%, 6 yd |

## Round 41 (step `positions` on window 220's 30 pulls at 25H)

**Read:** [the plan](../plans/professor-putricide-r41-positions.md): where ranged and healers walk, why, and a replay of nine
layouts. No layout wins more than about 2 s of a 7:05 kill.

- *Half the walks back into his reach began in casting range:* our 30 yd ignored his combat reach. Now 36 yd, hunters 41;
  a live ooze keeps 30 and 35, its combat reach is 2. Replay: ranged walk 9% less, 17% in P2 and P3.
- *The ooze stack stays.* The walks reader called 88-92% of its steps not needed as it did not know that the eruption is
  shared: with sharers counted 64-78%. Without its walkers 302 of 428 eruptions hit 9 or fewer, not 114. `WALK_JOBS` names it.
- *Rejected in the replay:* home kept to 20 yd (3 s more, but hits on 9 or fewer at 80% go to 39%, past 34), 8 sharers
  (under 1 s), 38 yd, healers to 37.5 yd.

**Next pulls must show** (30 at 25H, `--window`): `422.4` yards a bot-minute in the phases, ranged and healers, 55 → 50, out at
55 or more; eruptions on 9 or fewer in P1 and P2 23%, out over 30%.

**Not studied yet:** melee walk 855 bot-seconds a pull in P2 and P3, 250 of them not needed by the reader (about 10 s of kill); the
holds before 80 and 35% last 52 s a pull.

**Verdict** on `f7be4cbe4` (window 231, 30 pulls at 25H): stays. `422.4` 53 yd a bot-minute (A 55, B 53, C 51), short of
the aim of 50 and under the 55 to back out; eruptions on 9 or fewer in P1 and P2 25% (A 20, B 22, C 31), under 30.
Clean kills 28 of 30, 25 before it.

## Round 42 (step `positions`, on window 231's 30 pulls at 25H)

**Read:** [the plan](../plans/professor-putricide-r42-positions.md): what melee walks cost and why, with a replay of every melee
stretch on him. Its two baselines, read again by the new reader lines: 0.08 and 0.01 casts a second, 143 s away from him.

**Picked:** melee walking inside his reach, 5.8 s of kill at most, the one large walk nobody needs.

- *A stand walk took every turn until it ended.* `IccPutricideStandAction` returned true with the walk already under way,
  so nothing below it ran: in his reach melee cast 0.08 times a second in the middle of a walk, 0.67 standing.
- *Only points at the rim of his reach, or at the bot's own distance, counted* (`MeleeSpot`): a bot coming from his
  front ran round or past him. Walking turned away from him it deals 4.1k a second, facing him 14.7k, standing 16.0k.

**Changes**, a commit each:

1. `102ce2721`: once under way, a damage dealer's walk to a melee, round or place stand gives its turn back. Other movers
   stay blocked, a spell with a cast time is refused on the move. Healers not: their hold keeps `ReachHeal`, a freed turn
   could start a second walk. Tanks, dodges, stack, kite and plague as before.
2. `92bc1215f`: melee points at 2, 4 and 6 yd from him too; arc, slime margins and shortest walk unchanged. Replay:
   seconds turned away in his reach 125 to 64 a pull, yards 8% fewer, less damage missed in 30 of 30 pulls.

Both run at every size and difficulty, with a player or without. Worth 4 to 6 s of a 6:57 kill, a guess: kill time cannot
show it, the designs differ by 40 s.

**Next pulls must show** (30 at 25H, `--window`):

| Line | Now | Aim | Back out |
|---|---|---|---|
| `r42 casts on a stand walk`, melee (ranged) | 0.08 (0.01) | 0.30 (0.15) | 1: under 0.15 (0.05) |
| `r42 melee steps away from him`, s a pull | 142 | 90 | 2: over 125 |
| `422.5` melee yards a minute, P2 / P3 | 181 / 122 | 167 / 112 | 2: both at or over now |
| `422.5` seconds a minute in a slime | 1.0 | same | 2: over 1.5 |
| `422.6` his yards a minute, P2 / P3 | 84 / 88 | same | 2: either over 100 |
| Unbound Plague deaths in 30 pulls | 1 | same | 2: 5 |

**Risks:** melee nearer him bring a slime at their feet nearer him, about 0.1 more moves a pull (guess); a bot that has
just cast may dodge later, as one that stands does.

**Round 41's verdict:** stays, `422.4` 53 yd (A 55, B 53, C 51), aim 50, out at 55; details in history.

**Places to check:** none, the new points hang on him and pass `StandFouled`'s floor test. **Shared code:** none.
**Reader:** two `r42` lines in `--window`, tested. **Questions:** none.

**Verdict** on `1831815cc` (30 pulls at 25H): stays, both aims met in every design, though one limit was broken.

| Line | A / B / C | Aim |
|---|---|---|
| melee casts a second on a stand walk | 0.62 / 0.60 / 0.59 | 0.30 |
| ranged | 0.26 / 0.35 / 0.33 | 0.15 |
| melee steps away from him, s a pull | 88 / 73 / 92 | 90 |
| `422.5` yards a minute, P2; P3 | 167, 184, 163; 120, 106, 105 | 167; 112 |
| in a slime, s a minute; his yards, P2 / P3 | 0.8; 80 / 92 | 1.0; 84 / 88 |
| Unbound Plague deaths | 3 / 2 / 4 | 1, out at 5 |

The nine plague deaths are not its doing: no carrier in a pass over 5 s began a cast or was moved by another rule, no
melee was a receiver in one, and `7a4835dc6`, before it, had nine too. Their cause is in round 43. Kills 27 (28), median
6:17, 6:22, 6:16 (6:57, 6:57, 6:16): C did not move, so the gain cannot be called this round's.

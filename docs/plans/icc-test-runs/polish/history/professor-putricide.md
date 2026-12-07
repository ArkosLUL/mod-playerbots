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

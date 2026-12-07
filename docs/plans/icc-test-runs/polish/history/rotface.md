# Polish history: Rotface

## Round 1 (build `e01f91cf8`)

Read: `w126-rotface-25n-job9.md`, `w126-rotface-25h-job10.md`; all 60 traces
(25N `631_223`-`631_277`, 25H `631_253`-`631_300`) by scratch scans: deaths
by root cause, gas cast geometry, births, flood dodges, and a simulation of
outer-slot holders kept outside. Then the new `--vilegas` and `--births` on
`631_253` (icch5, kill, 6 deaths) and `631_283` (icch4, wipe, 33).

Deaths by mechanic (report): 25N Big Ooze melee 67, his melee 4 (0:01),
explosion 1. 25H Big Ooze melee 168, his melee 87, Vile Gas 73174 85, 73020
32, Radiating Ooze 30, Weak Radiating Ooze 13, explosion 6, Mutated Infection
5, Slime Spray 1. By root cause, 25H: a new Big Ooze's opening swing 122, gas
117, his melee on non-tanks while a tank was confused 46, other Big Ooze melee
46, Radiating Ooze 30, his melee on a tank 13, after both tanks died 13, Weak
Radiating 13; 25N: opening swing 57 of 72.

**Picked: the Vile Gas cascade (163).** Root cause: `boss_rotface.cpp:315`
`SelectTargetList(targets, minTargets, Random, 0, -5.0f, true)` takes players
beyond 5 yd plus both combat reaches (14.5 yd) only while 8 stand there, else
anyone. 133 of 556 casts found fewer, 29 of the 322 with two or fewer dead.
Those early ones cluster at flood handovers (0:33-0:38, then every 25 s): outer
ranged dodged the warning inward (`rf.dodge flood move 8-10`, the nearest
clear spot lies toward him), walked chords through the middle to new slots, or
overflowed to inner slots. Trace: icch4 `0:38.357 rf.vilegas Ichean` (melee),
`out 7`; 73020 at 0:41.93 on 10 (8 melee, the main tank Icheam); Icheai,
Icheat, Icheaf dead at 0:43.92 (73174/73020), Icheai and Icheay at 0:45.92.
A gassed tank: icch5 `2:27.277 rf.vilegas Ichfas`, 73020 at 2:30.30 on
Ichfas, Ichfay and the main tank Ichfaa; 69248 on Ichfaa at 2:33.77; Ichfap
(ranged) dies to his 46.3k melee at 2:35.44. Core: `ThreatManager.cpp:129`
suppresses a confused victim that isn't taunting. Simulation: with outer-slot
holders kept outside, early short casts fall from 29 to 6 (late 104 to 89).

**Fix** (bug within the decision "healers inside 14.5 yd, ranged outside";
heroic only, Rotface files only): `KeepsOutOfVileGasPick` and
`VileGasPickCircle` (`RotfaceStands.cpp:302-313`, constants `RF_VILE_GAS_PICK`,
`RF_VILE_GAS_PICK_MARGIN` in `RotfaceCommon.h`). `FindRfDodgeSpot`
(`RotfaceHazards.cpp:188-254`) tries an `out` attempt after the melee one: no
spot or walk inside min(pick + 2, own distance - 0.5); skipped inside a ticking
flood or its last 1.5 s. `GetRfStandWalk` routes through `RouteRoundGasPick`
(`RotfaceStands.cpp:105`): the outer-ring point nearest the slot, every 15
degrees, whose leg stays outside the pick range, off hazards and out of the
spray; with none, a straight walk. Reader: `--births` (birth, opening swing, death, kiter distance) and
`--vilegas` (`out`, `hit`, `short`, gas deaths, deaths to his melee on a
confused tank), both in `--summary`, with tests. Same code at 10 and 25; normal
unchanged. Shared code: none.

**Next window should show:** 25N as on `e01f91cf8`. 25H: `--vilegas` near no
`short` cast before 2:00 and fewer overall, fewer gas deaths and fewer killed
by his melee on a confused tank; `--dodges` `flood out` rows in place of most
outer ranged `flood move`. Then pick Q1's answer or the second gas path.

## Round 2 (build `fbd076c73`)

Read: `w128-rotface-25n-job9.md`, `w128-rotface-25h-job10.md`; all 30 25H
traces (`631_269`-`631_301`) and the 30 of `e01f91cf8` by scratch scans: each
gas cast's victim, its yards from him, the hit set, deaths up to the next
cast, time since the last explosion; who stood inside on short casts; melee
beyond his pick range after each explosion; a replay of each explosion's
marks for spots inside his pick range; time per role on the other ring. Then
the new `--bursts`, `--vilegas` and `--spread` on `631_292` (icch9, kill, 14).

Deaths by mechanic (report): 25N Big Ooze melee 71 (58 opening swings),
explosion 3, Radiating Ooze 3, his melee 2. 25H Big Ooze melee 183 (116
opening swings), 73174 109, his melee 59, 73020 37, Radiating Ooze 34,
explosion 10, flood 4, Weak Radiating 3, Mutated Infection 3, Slime Spray 2.
Gas casts by cause (552 casts, 146 gas and 26 his-melee deaths): short and
outside explosions 72 casts, 73 + 7 (melee victims 23 casts, 57 + 5); under
explosion marks with a melee victim 24 casts, 57 + 3; the rest 16 + 16.

**Verdict on r1** per composition, short casts outside explosions and their
gas + his-melee deaths, `e01f91cf8` to `fbd076c73`: A 42 to 24 casts, 29 to
27 deaths; B 28 to 24, 24 to 34; C 43 to 24, 44 to 19. Holds, partial: fewer
short casts, half the deaths to his melee on a confused tank, but the short
casts left still find the pile. The rise in gas deaths (117 to 146) is the
explosion path, 8 to 57 deaths; melee stood beyond his pick range after
explosions as often on both builds (54% / 55% at 4 s), and r1 never touched
melee, so no regression call from one build.

**Picked: Vile Gas on the melee pile**, both remaining paths, independent
and each small.

Root cause 1, short casts: `AssignSlots` kept any held usable slot whatever
its ring (`RotfaceStands.cpp:176-190` before), so a ranged a flood pushed onto
an inner slot stayed there after the flood moved on. In 10 pulls ranged held
inner slots 6.9k s (20% of their slot time), 6.6k s in spans over 30 s, while
5-8 outer slots stood unheld in 92% of those samples. 37 of the 72 short
casts would have had 8 beyond with those ranged outside; 61 gas + 3 his-melee
deaths fell after them. Trace: icch11 `631_269` 0:53.101 `out 6`, three ranged
on inner slots, `rf.vilegas` Ichlax (melee, 5 yd), hit 9, 7 died.

Root cause 2, explosion: a melee bot's first dodge (within 9 yd of him, clear
by 2.5 yd, walk clean) finds nothing among the pile's, the tank's and the
pets' marks, so the pile takes `mark cross 12-14` to 15-19 yd and stays until
the last mark lands (`IsRfHazardHeld`, `RotfaceHazards.cpp:305`): 393 of 791
melee beyond 14.5 yd 2 s after the marks, 450 of 785 at 6 s. A cast picks
among the ~20 beyond, the pile included: icch9 `631_292` explosion 3:18.8,
`mark cross 12` on every melee at 3:23, `3:27.112 rf.vilegas Ichjaj` (melee,
19 yd, out 22), hit 10, 6 died. On all 24 such casts the non-melee beyond his
range numbered 8 or more, so a pile kept inside is not picked. The replay
finds a spot within 13.5 yd of him clear of every mark by 0.75 yd for 79% of
melee (64% within 12.5).

**Fix** (bugs within "healers inside 14.5 yd, ranged outside" and "melee and
the main tank within 9 yd of him first"; heroic only, Rotface files only):

- `AssignSlots` (`RotfaceStands.cpp:175-219`): a healer or ranged on the
  other ring keeps its slot only while its own ring has no usable free slot;
  else it is re-placed after those who lost theirs. Not the lone healer.
- `FindRfDodgeSpot` (`RotfaceHazards.cpp:180-287`): melee duty bots (melee
  damage dealers, the holder) try `in` after `move` within 9 yd: inside
  `VileGasKeepIn` (his pick range less 1 yd, 13.5), clear by 2.5 then 0.75
  yd, the walk free to cross marks more than 2.5 s from landing, on a 1 yd /
  11.25 degree grid capped at that reach. `VileGasKeepIn` in
  `RotfaceStands.cpp`, `RF_VILE_GAS_KEEP_IN_MARGIN` in `RotfaceCommon.h`.
- Reader: `--bursts` (each explosion: ooze yards, melee beyond his pick range
  2 and 6 s after the marks, their mark dodges), `--vilegas` tags `marks` and
  `died`, `--spread` time on the other ring; tests.

Same code at 10 and 25; normal unchanged. Shared code: none.

**Decision 16, shields at a birth** (all difficulties). A new Big Ooze attacks
the nearest player (`boss_rotface.cpp:445`, `:477`), but threat on a
physically immune one is suppressed (`ThreatManager.cpp:127`), so it turns to
the top other threat, as a Little Ooze does off a shielded victim. Divine
Shield 642 and Ice Block 45438 purge Mutated Infection (school 40), so either
is the carrier's cure; Hand of Protection is physical only; Deterrence only
parries. icch9 `631_292`: cure duty on Ichjap 3:39.423, born 3:39.728, Ichjap
46.6k, died. So the carrier's shield lands before its cure (which waits up to
2 s); the partner's goes out with the cure, since an early one turns its
Little Ooze away from the merge. Code: `RotfaceShields.cpp`,
`CureWaitsForShield` in `UpdateDispel` (`RotfaceCures.cpp:111`), node `icc
rotface shield`, party Hand of Protection blocked; never a tank or the kiter.
Reader: `--births` shields within 10 yd, `--carriers` `rf.shield` duties.

**Decision 17, heroic healers outside.** Its condition holds on w128 (13 short
casts outside explosions before 3:00, 6 on melee), and the ring return does
not close the same shortfall: sending home the ranged on inner slots brings 12
of the 13 to 8 beyond, healers outside too all 13; of the 59 later ones,
ranged inside bring 33, with healers 46 (scratch scan). So `AssignSlots`
(`RotfaceStands.cpp:181`) makes the outer ring the healers' own on heroic with
three or more healers in the raid, players counted; two stay inside, as two on
the outer ring can both be 44 yd from the kiter. Reader: `--spread` counts
their inner slots as the other ring.

**Next window should show:** 25N as on `fbd076c73` but for `--births`. Both:
`--births` a shield beside most births, opening-swing deaths well under 58
(25N) and 116 (25H), births per pull about as before (a Little Ooze turned off
its shielded victim must still merge), `--carriers` shield duties. 25H:
`--bursts` melee beyond his pick range well under 393/791 and 450/785, with
`mark in` dodges; `--vilegas` melee victims tagged `marks` near none (27
casts, 60 deaths); short casts under 72 and their deaths under 80;
`--spread` ranged on inner slots well under 23.8k s over 30 pulls, healers on
outer slots.

## Round 3 (build `0f8518b8e`)

Read: `w130-rotface-25n-job9.md`, `w130-rotface-25h-job10.md`; all 30 25H
traces (`631_262`-`631_300`) and the 30 25N (`631_218`-`631_267`) by scratch
scans: deaths by cause per composition, his target while his tank lived, how
his tank got confused, Big Ooze holders over time, each switch off the kiter
with the casts behind it, the kiter's casts while towing, casts on Big Oozes
by everyone else mapped to the action that fired them; postmortem of icch11
`631_273`, icch2 `631_287`, icch20 `631_266`, icch26 `631_292`, icch27
`631_275`. Then the new `--grabs` on `631_292`, `631_275`, `631_295`.

Deaths by mechanic (report): 25N Big Ooze melee 46 (37 opening swings), his
melee 3, explosion 2, Radiating Ooze 1. 25H Big Ooze melee 102 (61 opening),
his melee 56, Vile Gas 50, explosion 19, Radiating Ooze 13, flood 5. By
composition: A 37 (opening 16, gas 7, his melee 5); B 157 (his melee 49, gas
30, opening 25, later Big Ooze melee 20, explosion 14, Radiating 10); C 60
(opening 22, later Big Ooze melee 15, gas 13).

**Verdict on r2** per composition, as in State: ring return and healers out
hold (short casts A 6, B 14, C 5; deaths 0, 15, 9); the `in` dodge holds
(melee beyond his pick range 2 s after the marks A 43/267, B 32/256, C
14/291); shields hold, partial (opening deaths A 16, B 23, C 22 at 25H; 10,
13, 14 at 25N). `--spread` ranged on inner slots rose 23.8k to 31.8k s,
expected with healers on the outer ring.

**Picked: Big Oozes off the kiter**, two sources, both small.

Big Ooze time on the kiter A 93%, B 77%, C 75% (25N 96, 90, 90); on his tank B
395 s, A 13, C 30; on ranged A 204, B 443, C 923 s.

Root cause 1, B: his tank is a warrior. `TankWarriorStrategy.cpp:225-231`
fires `heroic throw on snare target` (falls back to `taunt on snare target`)
at `ACTION_INTERRUPT`, and `GenericWarriorStrategy.cpp:68` `shockwave on snare
target`; `SnareTargetValue.cpp:12-58` takes any attacker in spell range moving
after a non-tank, here every ooze. `icc rotface kiter taunts` blocks the
kiter only. His tank cast Taunt on Big Oozes 79 times in 10 B pulls; each
then stood at him. icch11 `631_273`: ooze born 2:10.712, `taunt on snare
target` 2:11.300 and 2:21.806, on him 2:11-2:44 while the bear sat in
`pickup` 2:10.951-2:45.653; his tank died 2:44.081 (two ooze swings 50k, his
melee 54k), then 19 to his melee, wipe. icch2 `631_287` 0:51.295: the ooze 4
yd from him on his tank, slots squeezed, 7 beyond his pick range, gas hit 12,
6 died. Ooze time on his tank per B pull: 98 s (icch20, wipe), 95, 53 (wipe),
42, 36, 33 (wipe), 17, 12, 10 (clean), 2 (clean).

Root cause 2, B and C: DoT spreaders, `<dot> on attacker`
(`CastDebuffSpellOnAttackerAction`, Family::DebuffOnAttacker, outside
`icc rotface targeting`'s families): 2.6k casts on Big Oozes over 30 pulls
(corruption, unstable affliction, curse of agony, immolate, serpent sting,
shadow word: pain, vampiric touch, living bomb). A bear's ranged threat while
towing is Faerie Fire (Feral), 188 casts in 2299 s (C); a Death Knight's Icy
Touch 314 and Death Coil 102 in 1912 s (A). Switches off the kiter past the
opening swing in C: 81 to ranged, warlocks 42, priests 26, mostly with their
DoTs in the 8 s before; icch27 `631_275` 2:40-3:55 the shadow priest took the
ooze four times right after Misery, Shadow Word: Pain, Vampiric Touch. Later
Big Ooze melee deaths on a warlock or priest who had dotted that ooze: B 6,
C 9.

Classified a bug: the resolver (`RotfaceTargets.cpp:41-64`) gives everyone
but the kiter him, and only the kiter's duty takes an ooze.

**Fix** (`RotfaceDefinition.cpp:67-68`, every difficulty, 10 and 25): rule
`icc rotface ooze grabs`, all roles while he is live, blocks
Family::DebuffOnAttacker and `taunt on snare target`, `heroic throw on snare
target`, `shockwave on snare target`. The single-target DoTs stay on him. A has
no warrior and only loses DoTs on oozes. Reader: `--grabs` (time by holder,
each switch off the kiter with the casts behind it, casts on Big Oozes by
others), tests. Shared code: none.

Not picked: Starfall's stars still reach oozes 30 yd out (A, B balance
druid, 24 s of B's ooze time); healers' wand and Judgement on oozes (B
holy paladin 160 s, mostly no cast before the switch).

**Next window should show:** `--grabs` Big Oozes on the kiter near 93% in B
and C at 25H (77%, 75%) and 25N (90%, 90%), on his tank near 0 (395 s),
no DoT or Taunt casts on them (2.6k, 79), `icc rotface ooze grabs` vetoes;
25H later Big Ooze melee (B 20, C 15) and Radiating Ooze (B 10) down, no B
wipe opened by his tank dying under an ooze; A and 25N at least as on
`0f8518b8e`.

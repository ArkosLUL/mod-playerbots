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

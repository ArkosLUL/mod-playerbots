# Polish log: Rotface (25N, 25H)

Trace slug `rotface`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-rotface`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4445.7, 3095, 360.39); DC engages him
on the main tank; Precious is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Reader `tools/botobs/bosses/rotface.py`
(`--summary` is `--births` and `--vilegas`), tests in
`tools/botobs/tests/test_rotface.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/rotface.md`.

## State

**Fight model.** The main tank holds him at his spawn; the kiter (the other
tank) waits at the ooze spot, picks up each Big Ooze and kites it on the 36 yd
ring. Mutated Infection every 14 s (6 s by 6:00) puts a Little Ooze on its
victim once cured; carriers walk to the Big Ooze and are cured there, and two
Little Oozes merging make a new Big Ooze. That ooze is born on one of the two
carriers and swings at once at the nearest player, 37-50k at 25H: usually the
carrier just cured. A flood every 25 s covers a quadrant, 4-5 of the 13 outer
slots. 25H adds Vile Gas every ~20 s: Putricide picks among players more than
14.5 yd from Rotface while 8 stand there, else anyone; the hit set (8 yd round
the victim) is fixed at the cast and lands 3-4 s later; gas and its carriers'
pulses confuse, and a confused main tank loses his hold, so he swings 46-51k at
the next on threat. What kills 25H raids: gas on the melee pile or the main
tank and his swings after it, and the Big Ooze's opening swing; at 25N only the
opening swing.

**Compositions on `e01f91cf8`** (10 pulls per design): 25N clean A 9, B 10,
C 10, all kills: meets the done rule. 25H clean A 3, B 5, C 3; 9 wipes (A 3,
B 2, C 4), 427 deaths.

**Open failures, ranked** (deaths over 30 pulls each):

1. Vile Gas cascade, 25H 163 (gas 117, his melee while a tank was confused
   46): 133 of 556 casts found fewer than 8 beyond 14.5 yd, and landed on the
   melee pile or the main tank. At flood handovers outer ranged dodged the
   warning 8-10 yd inward or cut across the middle to new slots. Fix in r1,
   unjudged. A second path: a ranged victim within 8 yd of the main tank gasses
   it with enough players outside (icch5 2:27).
2. A new Big Ooze's opening swing, 25N 57 of 72, 25H 122. No stand answers
   it. Q1.
3. Other Big Ooze melee, 25H 46 (ranged 20, kiter 13, melee 7, healers 6),
   and Radiating Ooze 30, late in long pulls.
4. His first swings at 0:01 on melee, 4 at 25N and 4 at 25H: DC engages from
   27 yd. Generic, not picked.
5. A flood leaves 8-9 outer slots for 9-10 ranged: ranged overflow inward and
   healers outward. Q2 if 1 persists.

**Fixes in place:**

- r1: heroic outer-slot holders beyond the gas pick range keep out of it: their
  dodges try spots 2 yd past it first, walks outside it (`rf.dodge` branch
  `out`), unless a flood ticks or is 1.5 s from ticking on them; their slot
  walks round the outer ring by 15-degree points. Verdict pending.

**Tried and rejected:**

- Stepping out of the gas after the cast: the hit set is fixed at the cast;
  321 of 327 players within 8 yd of the victim at the cast were hit, almost
  none beyond.
- Any stand against the opening swing: the Big Ooze is born on a carrier, so
  a carrier is 0-2 yd from it whatever the kiter does (kiter 2-16 yd off on
  icch5's five births).

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; two tanks for every boss, no third; four healers at 25 unless a fifth
is shown necessary; the loop runs without asking. Done call: 8 of 10 clean per
roster design at 25N and at 25H, then the 10N and 10H checks; 25N met on
`e01f91cf8`, 25H not.

**Open questions:**

- Q1 (r1): stop the Big Ooze's opening swing with a physical immunity on the
  two carriers of a merge that makes a new Big Ooze: the carrier's own (Divine
  Shield, Ice Block, Deterrence), else a paladin bot's Hand of Protection,
  else nothing. Costs a 5-minute cooldown and Forbearance; covers 4-5 births a
  pull only with two or three paladins. Recommendation: yes, it is the top
  25N death and the second at 25H.
- Q2 (r1): on heroic, healers to the outer ring so 8 stay beyond the pick
  range through a flood. Costs heal reach to the main tank (outer slots are
  up to 26.5 yd from him) and makes healers gas targets. Recommendation: only if the
  r1 window still shows early `short` casts.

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

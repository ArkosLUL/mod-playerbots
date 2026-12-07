# Polish log: Rotface (25N, 25H)

Trace slug `rotface`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-rotface`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4445.7, 3095, 360.39); DC engages him
on the main tank; Precious is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Reader `tools/botobs/bosses/rotface.py`
(`--summary` is `--births` and `--vilegas`; `--bursts`, `--spread`, `--births`
and `--carriers` judge the r2 fixes), tests in
`tools/botobs/tests/test_rotface.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/rotface.md`. Older rounds:
`history/rotface.md`.

## State

**Fight model.** The main tank holds him at his spawn; the kiter (the other
tank) waits at the ooze spot, picks up each Big Ooze and kites it on the 36 yd
ring. Mutated Infection every 14 s (6 s by 6:00) puts a Little Ooze on its
victim once cured; carriers walk to the Big Ooze and are cured there, and two
Little Oozes merging make a new Big Ooze. That ooze is born on one of the two
carriers and swings at once at the nearest player, 37-50k at 25H: usually the
carrier just cured. A flood every 25 s covers a quadrant, 4-5 of the 13 outer
slots. A Big Ooze at 5 stacks explodes: every player and pet is marked, and
everyone dodges off the marks and waits until the last lands, 6-12 s. 25H adds
Vile Gas every ~20 s: Putricide picks among players more than 14.5 yd from
Rotface while 8 stand there, else anyone; the hit set (8 yd round the victim)
is fixed at the cast and lands 3-4 s later; gas and its carriers' pulses
confuse, and a confused main tank loses his hold, so he swings 46-51k at the
next on threat. What kills 25H raids: the gas on the melee pile (8-14 hit, each
pulsing on the rest) and his swings after it, and the Big Ooze's opening swing;
at 25N only the opening swing. The pile meets the gas two ways: a cast finding
fewer than 8 beyond his pick range, or the pile itself beyond it after an
explosion's dodge.

**Compositions on `fbd076c73`** (10 pulls per design): 25N clean A 10, B 9,
C 10, all kills: meets the done rule. 25H clean A 5, B 1, C 2; 7 wipes (A 2,
B 3, C 2), 444 deaths (`e01f91cf8`: A 3, B 5, C 3, 9 wipes, 427).

**Open failures, ranked** (deaths over 30 pulls on `fbd076c73`):

1. A new Big Ooze's opening swing, 25H 116, 25N 58 of 79. No stand answers
   it; shields in r2 (decision 16).
2. Vile Gas short casts outside explosions, 25H 72 casts, 73 gas + 7 his
   melee deaths: ranged held inner slots (swapped by a flood, never sent back)
   and dead ranged late in long pulls. Fix in r2 (ring return; healers out,
   decision 17).
3. Vile Gas on the melee pile under explosion marks, 25H 24 casts, 57 gas + 3
   his melee deaths: the pile dodges 15-19 yd out together. Fix in r2.
4. Other Big Ooze melee 25H 67 and Radiating Ooze 34, late in long pulls.
5. His first swings at 0:01 on melee: DC engages from 27 yd. Generic, not
   picked.

**Fixes in place:**

- r1: heroic outer-slot holders keep out of his pick range in dodges (`out`)
  and slot walks. Verdict on `fbd076c73`: holds, partial: short casts outside
  explosions 113 to 72 (A 42 to 24, B 28 to 24, C 43 to 24), his melee on a
  confused tank 46 to 26; deaths on short casts barely moved (79 to 73 gas).
- r2: heroic healers and ranged return to their own ring once it has room;
  heroic melee and his tank dodge inside his pick range (`in`). Pending.
- r2: the two players of a merge that makes a new Big Ooze shield first
  (`rf.shield`, all difficulties); heroic with 3+ healers puts healers
  on the outer ring. Pending.

**Tried and rejected:**

- Stepping out of the gas after the cast: the hit set is fixed at the cast;
  321 of 327 players within 8 yd of the victim at the cast were hit, almost
  none beyond.
- Any stand against the opening swing: the Big Ooze is born on a carrier, so
  a carrier is 0-2 yd from it whatever the kiter does (kiter 2-16 yd off on
  icch5's five births).

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; two tanks for every boss, no third; four healers at 25 unless a fifth
is shown necessary; the loop runs without asking; 16, the two players of a
merge that makes a new Big Ooze take a physical immunity (own, else a paladin
bot's Hand of Protection, else none); 17, heroic healers to the outer ring
while early Vile Gas still lands on melee or tanks. Done call: 8 of 10 clean
per roster design at 25N and at 25H, then the 10N and 10H checks; 25N met on
`e01f91cf8` and `fbd076c73`, 25H not.

**Open questions:** none.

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

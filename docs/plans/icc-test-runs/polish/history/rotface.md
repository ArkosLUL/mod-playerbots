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

## Round 4 (build `98994c87b`)

Read: `w132-rotface-25n-job9.md`, `w132-rotface-25h-job10.md`; the 30 25H
(`631_261`-`631_300`) and 30 25N (`631_226`-`631_271`) traces by scratch
scans: gas casts by where the victim stood and the slots held, Rotface's
target over time and each switch off a tank, births by kind, the kite duty
against the tank he opened on (every Rotface trace on disk); `--grabs`,
`--bursts`, `--births`, `--vilegas` on all 30 25H; postmortem of icch2
`631_279`, icch17 `631_278`, icch26 `631_269`, icch9 `631_283`.

Deaths by mechanic (report): 25N Big Ooze melee 30, explosion 6, his melee 3.
25H Big Ooze melee 51 (44 opening swings), his melee 24, Vile Gas 21,
explosion 5, Mutated Infection 3, Radiating Ooze 3. By composition: A 22
(opening 13, his melee 5); B 35 (Big Ooze 14, 11 of them opening; gas 11; his
melee 6); C 51 (icch9's wipe 30; opening 20, his melee 13, gas 9). B's three
unclean pulls: icch2 kill 12 (gas 0:55 and 5:07, his melee 2), icch26 kill 8
(gas under marks 3, two late births), icch17 kill 6 (his melee at 0:01 and
0:06, the bear kiter dead under two Big Oozes at 4:14, a birth at 4:40).

**Verdict on r3**, by its target: holds in every composition. `--grabs` Big
Oozes on the kiter 25H A 97.6%, B 90.3%, C 89.3%, 25N 97.9, 97.2, 97.1%; his
tank 25H B 12 s, C 90 s; no DoT, Taunt, Heroic Throw or Shockwave on them
(left: Starfall A 500, B 556; healers' Shoot and Judgement). Later Big Ooze
melee B 20 to 3, C 15 to 4; Radiating Ooze B 10 to 0; his melee in B 49 to
6; no B wipe.

**Picked: the main tank kiting after an opening threat flicker** (B's worst
pull). Not the top count, but the top B failure that is a bug: the opening
swing is the known gap with shields in place, and the gas victims inside his
pick range are a capacity limit of the rings (Q1).

icch2 `631_279`: he opens on the warrior Ichcaa (0:00.242), flicks to a healer
(0:00.973) and to the bear Ichcab (0:02.246, Feral Charge and Faerie Fire).
`RefreshDuties` (`RotfaceTick.cpp:166-172`) makes the bear the holder, and
`ElectKiter` (`RotfaceKite.cpp:179-199`) skips the holder, so the kite duty
goes to the warrior at 0:02.043 and is kept: a kept tank always stays
(`return kept && (IsTankPlayer(kept) || !tankFree)`). Generic taunts are
blocked for the kiter, so the flagged main tank never takes him back; the bear
holds him 86.6% of the pull. Its threat loses him to the frost DK 0:17-0:22,
0:25-0:31 and 0:37-0:54; off his victim, the bear gets Mutated Infection at
0:47.172 (the infection skips only his victim), walks 45 yd to the Big Ooze,
Growls him over at 0:54.455, and he walks off the melee pile: the 0:55.759 cast
picks Ichcam at 16.2 yd and hits 10 (2 deaths). Later he takes the warlock
twice (4:57, 5:15). On disk, a whole pull with the opening tank kiting while
the other tank lived: 25H 4 of 123 (deaths 3, 33 wipe, 22, 12), 25N 5 of 124
(1-4); every one has him leave the assist tank for a damage dealer within
seconds (icch2 0:04.239, iccn17 0:20.547).

Classified a bug: the duty ranks an assist tank first, and the damage dealer
kiter already yields once a tank other than the main tank is free.

**Fix** (`RotfaceKite.cpp`, every difficulty, 10 and 25): `ElectKiter` lets a
kept main tank yield the duty, like a damage dealer, once a tank other than
the main tank is free, unless a Big Ooze is on him (`Towing`). Once off the
duty, the flagged main tank's own lose-aggro taunt takes Rotface back. Reader:
`--tanks` (his time by target, the tank he opened on and its kite time while
another tank lived, his spans past 10 s on anyone but a tank), tests. Shared
code: none.

Not picked: Q1; melee `in` dodges finding no spot under marks (icch26 2:02:
5 of 9 melee `tight`, `move` or `cross`, inner-ring marks covering the band
inside his pick range); stray merges after an emergency cure under 35% beside
a second carrier (icch5 4:28).

**Next window should show:** `--tanks` no pull where the tank he opened on
kites while the other tank lives (a flick onto the assist tank hands the duty
back at the next span on someone else); 25H B 8 or more clean; A, C and 25N at
least as on `98994c87b`.

## Round 5 (build `6e1e78f04`)

Read: `w135-rotface-25n-job7.md`, `w135-rotface-25h-job8.md`; the 30 25H
(`631_203`-`631_240`) and 30 25N (`631_177`-`631_222`) traces by scratch
scans: deaths by cause and composition, kiter elections and swaps against the
tank he opened on, each kiter death with the oozes on it and its duty and
dodge rows before, pickups with an ooze already on the kiter, the kiter's
track against its oozes in icch20 `631_225`, icch9 `631_232`, icch24
`631_227`, icch15 `631_224`; `--tanks` and `--vilegas` on all 30 25H.

Deaths by mechanic (report): 25N Big Ooze melee 22 (19 opening swings),
explosion 4, his melee 2; A 5, B 13, C 10. 25H Big Ooze melee 83 (50
opening), his melee 53, Vile Gas 26, Radiating Ooze 11, explosion 9,
Mutated Infection 2. Unclean: A icch1 kill 9, icch10 kill 6, icch25 kill 8;
B icch2 kill 8, icch8 kill 6, icch20 wipe 30; C icch9 kill 15, icch15 wipe
31, icch24 kill 13, icch30 kill 6.

**Verdict on r4**, by its target: holds in A, B and C and cost nothing. Its
yield fired in 3 of 30 25H pulls, all inside the first 12 s, and he went back
to the main tank within 1-2 s; `--tanks` shows no pull where the tank he
opened on kited past 4.8 s while the other tank lived (25N 3.2 s). The drop
from 10/7/9 to 7/7/6 comes from tank kiter deaths (6 pulls, both wipes) and
gas casts on the pile; tank kiter deaths per build run 10 (`0f8518b8e`), 3
(`98994c87b`) and 6 pulls, so that is variance in a standing failure, not r4.
No shared code changed between the two builds.

**Picked: the tank kiter caught by the ooze it kites** (both wipes' opener).
The opening swing is the known gap with shields in place; his melee is
mostly downstream of kiter deaths and gas.

- icch20 `631_225`: the bear Ichvab tows the 0:32 ooze; the 2:13 birth turns
  `rf.bigooze` to `pickup` with flood dodges in between, the 0:32 ooze swings
  from 2:18.97 and kills it at 2:21.05; kiters die in turn to the wipe.
- icch9 `631_232`: Ichjab `pickup` from 2:10.7 for the 2:10.5 birth; the 0:34
  ooze swings from 2:18.7 and kills it at 2:20.75.
- icch15 `631_224`: Ichpab towing the 2:22 ooze dodges `sticky` 3:01-3:03
  beside it; swings from 2:56.65, dead at 3:05.99; the wipe follows.
- icch24 `631_227`: Ichzab's spray dodge at 4:00.8 lands between two oozes;
  dead at 4:06.34.
- Across builds a pull's first tank kiter death came from the ooze it was
  kiting in 5 of 6 such pulls here, 3 of 3 on `98994c87b`, 7 of 10 on
  `0f8518b8e`.

Root cause: `ModeOf` (`RotfaceKite.cpp:229-236`) returns `Pickup` for the
loose ooze `DutyOoze` (`:217`) prefers whatever ooze is on the kiter, so the
pickup walk ends the kite while the towed ooze closes at 4 yd/s; and the
kiter's dodge (`RotfaceHazards.cpp:165-203`) counts no Big Ooze as a hazard,
so a sticky or spray dodge can end beside its own ooze. Classified a bug: the
strategy already kites any Big Ooze on the kiter.

**Fix** (every difficulty, 10 and 25): `ModeOf` kites the nearest Big Ooze on
the kiter (`TowedOozes`) instead of a pickup while that ooze is within
`KiteGo` (15 yd, 9 for a damage dealer kiter carrying a Little Ooze) and it
would kite it, not hold it; the taunt on the loose ooze still fires from
30 yd. A kiting kiter's dodge spots clear every ooze on it by 11 yd plus the
margin, its walk crosses none it stands 11 yd from, and the 32.5 yd keep-out
holds while it kites one. On 25N pickups with such an ooze within 15 yd add up
to 23 s over 30 pulls, so normal barely sees it.

**Decision 36** (`RotfaceStands.cpp`, heroic): a healer or ranged whose own
ring is the outer and finds no usable outer slot takes an overflow spot
(`rf.slot` 21): one of 36 points 17.25 yd round him, within 21.5 yd of the
spawn, at least 16.5 yd from him, clear like a slot, in the widest gap to held
stands (gaps over 9.75 yd alike), then the nearest; kept while it stays so,
left for a free outer slot. Not the lone healer; hunters too. Its holders keep
out of his pick range in dodges and walks like outer-slot holders.

Reader: `--kiterdeaths` (each kiter death: Big Oozes on it, their damage in
the 10 s before, its last duty and dodge rows), in `--summary`; `--spread`
time on overflow spots; tests. Shared code: none.

Not picked: the opening swing (known gap); his melee at the pull (generic).

**Next window should show:** `--kiterdeaths` no tank kiter killed by the ooze
it kites after a `pickup`, `sticky` or `spray` row; at 25H `--spread` time on
overflow spots, fewer `short` casts in `--vilegas` and gas deaths under 26;
no wipe opened by a kiter death; 25H at least A 7, B 7, C 6; 25N as on
`6e1e78f04`.

## Round 6 (build `42a171ef9`)

Read: `w139-rotface-25n-job1.md`, `w139-rotface-25h-job2.md`; the 30 25H
(`631_79`-`631_221`) and 30 25N (`631_2`-`631_66`) traces through
`--kiterdeaths`, `--tanks`, `--oozes`, `--grabs`, `--births`, `--carriers`
and scratch scans (deaths by cause per composition, births by the infection
that ended and a live Big Ooze beside them, Little Ooze spawn distance and
life, infected players' health, `rf.bigooze` mode time, gas casts), the same
scans on the 25H traces of `6e1e78f04`, `98994c87b` and `0f8518b8e`.

Deaths by mechanic (25H): Big Ooze melee 78 (65 opening swings), his melee
29, Vile Gas 17, Radiating Ooze 16, explosion 8, Mutated Infection 8, flood
8, Sticky 3, Weak Radiating 3. A 61 (opening 25, his melee 7, gas 6, kiter
under its ooze 4), B 75 (opening 24, his melee 20, Radiating 8, flood 5), C 34
(opening 16, gas 7). Unclean: A icch1 9, icch7 11, icch13 7, icch25 8, icch28
8; B icch8 15, icch17 7, icch23 7, icch26 wipe 31; C icch15 7. 25N: Big Ooze
melee 26 (23 opening), explosion 7, his melee 1; all clean.

**Verdict on r5**, by its targets. Kiter: deaths of the kiter to Big Ooze
melee past the opening 21 to 6; B and C hold, A does not (icch7 1:47 after
`spray move 2`, `spray move 6`; icch22 4:57 after `sticky move 14`, `sticky
move 8`; icch28 1:56 after `flood` moves, 3:31 after `sticky`, `pickup`); no
wipe opened by a kiter death. Overflow: holds (see State). A's fall from 7 to
5 clean is its opening swing, 11 to 25, not r5's targets.

**Picked: births beside a live Big Ooze**, the part of the top failure (the
opening swing) the strategy means to prevent.

- `--births` across four builds, 25H: births beside a live Big Ooze 20, 15,
  18, 32 on `0f8518b8e`, `98994c87b`, `6e1e78f04`, `42a171ef9`, lethal 14, 9,
  13, 24; on `42a171ef9` 18 `low cure`, 11 `lapse`, 2 `littles`, 1 `cure`.
  25N: 1 of 91 births.
- Little Oozes spawned more than 8 yd from every live Big Ooze: 99, 78, 83,
  134 on those builds, median life 7.3-8.0 s; within 8 yd median 0 s
  (absorbed at once). 25N 16.
- icch16 `631_160` 3:00.370: Ichqab self-cured 7 yd off the kited oozes at
  2:51.4, its Little Ooze spawned 10 yd off and trailed it behind the oozes for
  8 s; Ichqaq, infected at 2:51.7, walked to the same oozes, crossed that
  Little Ooze at (4440, 3105), fell to 30% and was cured beside it at 2:59.878:
  a Big Ooze born at (4444, 3106) hit it for 64.1k, dead.
- icch26 `631_221`: the birth at 3:22.378, 34 yd from the live ooze, killed
  Icicap, then hit the main tank Icicaa (63.9k in 3 swings), dead at 3:39 and,
  soulstoned, 3:40; Rotface spent 122.9 s on others, 17 deaths.

Root cause (code on `42a171ef9`): carriers skip every Little Ooze as a hazard
(`RotfaceHazards.cpp:141-152`), the carrier walk heads straight for the Big
Ooze (`RotfaceCarriers.cpp:32-56`), and a cure fires anywhere under 35%
(`RotfaceCures.cpp:110-113`), so an infected carrier crossing another's
trailing Little Ooze is cured or lapses beside it. A bug: the strategy merges
every Little Ooze into the live Big Ooze. Why more on this build is open:
infected players under 40% 2% to 4% of their infected time, cures under 36%
81 to 137, healers within 40 yd unchanged (3.1); more multi-hit gas from the
overflow spots is a guess.

**Fix** (every difficulty, 10 and 25): `StrayLittleOozes`
(`RotfaceCommon.cpp`): while a Big Ooze not bursting lives, another player's
Little Ooze more than 8 yd from every such one. An infected carrier but the
kiter dodges strays by 10 yd (`stray`, `RotfaceHazards.cpp`), its walk waits
while it would cross one (`RotfaceCarriers.cpp`), and an infected player but
the kiter gets no cure duty within 10 yd of one, the emergency cure included
(`RotfaceCures.cpp`). With no live Big Ooze nothing changes, so the merge at
the ooze spot runs as before. Review addition: a carrier is no melee duty in
its dodges (`IsMeleeDuty`, `RotfaceHazards.cpp`), since the first dodge
attempt kept melee within 9 yd of him and heroic `in` inside his pick range,
so a melee carrier's `stray` dodge on the kite ring would run back to him: on
this build 61 of 323 melee carrier dodges at 25H went 15+ yd to within 12 yd
of him, ranged carriers' none. A walk already in flight is not cut when a
stray blocks it; the 10.5 yd `stray` dodge stops it. Shared code: none.

Reader: `--births` names how each birth's second Little Ooze came out (`cure`,
`low cure`, `lapse`, `littles`) and the yards to a live Big Ooze `beside` it;
the header counts those births and their kills; `--dodges` counts carriers'
dodges of 15+ yd by role and those ending within 12 yd of him; tests.

Not picked: his melee once the main tank dies (Q1, a plan change); A's kiter
deaths after dodges (4); Mutated Infection deaths (8, the hold may add some).

**Next window should show:** at 25H `--births` under 10 births beside a live
Big Ooze and under 8 of them lethal (32, 24); `--dodges` `stray` rows;
`--dodges` melee carrier dodges of 15+ yd within 12 yd of him near 0 (61);
Mutated Infection deaths not above 8; 25H at least A 5, B 6, C 9; 25N all
clean.

## Round 7 (build `6e62e1cd2`)

Read: `w142-rotface-25n-job6.md`, `w142-rotface-25h-job7.md`; the 30 25H
(`631_173`-`631_272`) and 30 25N (`631_121`-`631_161`) traces through
`--births`, `--dodges`, `--tanks`, `--kiterdeaths`, `--vilegas` and a scratch
scan of deaths by cause per composition; `postmortem.py` on icch11 and icch25.

Deaths by mechanic (25H): Big Ooze melee 75 (52 opening swings), Vile Gas 25
(15 from carriers' pulses), his melee 22, Radiating Ooze 18, explosion 8,
Mutated Infection 8, Weak Radiating 3, flood 2, Sticky 1, Little Ooze 1. A 57
(opening 20, gas 14, his melee 5, Radiating 5), B 74 (his melee 17, opening
13, Radiating 10, gas 9), C 32 (opening 19). Unclean: A icch19 11, icch22 17,
icch25 12; B icch8 6, icch11 wipe 31, icch17 6, icch29 13; C icch21 8. 25N:
Big Ooze melee 29 (27 opening), explosion 4, his melee 4; all clean.

**Verdict on r6**, by its targets. Births beside a live Big Ooze at 25H 32 to
15, lethal 24 to 12: B (8 to 3) and C (7 to 4) hold, A in part (9 to 5, 6 of
its 8 in icch22). The `low cure` births it aimed at fell 18 to 4, `lapse` 11 to
5; `littles` rose 2 to 5. Misses its "under 10, under 8 lethal" mark. Carrier
dodges of 15+ yd: 13, one ending within 12 yd of him (a healer); melee 2, none
within 12 yd of him (61). `stray` dodges in 27 of 30 pulls. Mutated Infection
deaths 8, unchanged. At 25N births beside a live one 1 to 6 (3 `littles`, 2
`lapse`, 1 `cure`, all 2:47-4:00): one build, no regression call.

**The wipe, icch11** (`631_173`, B): the bear kiter Ichlab died at 4:22.2 with
both Big Oozes on it after `wade`, `pickup` and `flood move 14` rows; the
damage dealer kiters Ichlai 4:22.8, Ichlam 4:30.6 and Ichlan 4:36.0 each died
to one of the two (51-55k in 10 s); the main tank Ichlaa died to his melee at
4:59.9 and, raised, at 5:10.2; he then killed 10 more. Decision 52 could not
act: no tank lived.

**Picked: decision 52** (the prompt's change set): when the main tank dies, the
surviving tank takes him. No case on this build; icch26 on `42a171ef9` (r6) is
the evidence: the main tank died at 3:39, he spent 122.9 s on others, 17
deaths and the wipe. Not picked as a second fix: the opening swing (top, not
small); kiter deaths (20); Vile Gas (A 6 to 14 on one build, no regression
call).

Root cause (code on `6e62e1cd2`): `ElectKiter` (`RotfaceKite.cpp`) excludes
only the tank he hits (`st.holder`), so with the main tank dead the surviving
tank stays the kiter; a kiter's generic taunts are blocked (`icc rotface kiter
taunts`, `RotfaceDefinition.cpp`) and its resolver target is its Big Ooze
(`RotfaceTargets.cpp`), so no bot taunts him.

**Fix** (every difficulty, 10 and 25): `RefreshDuties` (`RotfaceTick.cpp`)
stamps `tankHeldMs` while his victim is a tank, bot or human. `ElectTaker`
(`RotfaceKite.cpp`, `rf.taker`): with exactly one live tank, a bot, after 2 s
off the tanks and with a DK or paladin damage dealer bot alive, that tank is
the taker, kept until another tank lives or it dies. `ElectKiter` skips it, so
the one-tank rule elects a DK, then a paladin damage dealer. Off the kite its
taunts unblock and its target is him, a skull ignored (`RotfaceTargets.cpp`);
the class `lose aggro` taunt fires since he is on a non-tank, and once he is
on it, it is the holder at the tank spot. It gets no cure walk
(`RotfaceCures.cpp`). One live tank only: with two, a main tank confused by
Vile Gas (6 s) taunts him back itself, and naming the kiter would swap the jobs
on every gassed main tank. A raised tank ends the taker; a flagged main tank
then taunts him back and the damage dealer kiter yields to the freed tank.
Shared code: none.

Reader: `--tanks` prints each taker with when he left the tanks and when it
held him; tests.

**Next window should show:** in a pull whose main tank dies while the kiter
lives, a `--tanks` `taker` line holding him within about 5 s of his leaving
the tanks and no span past 10 s on others after it; no `taker` line while both
tanks live; the r6 marks (at 25H under 10 births beside a live Big Ooze, under
8 lethal); 25H at least A 7, B 6, C 9; 25N all clean.

## Round guide (build `6e62e1cd2`)

Read: `rotface.video.md` (video, sheet, "On our server"), the review's Rotface
section, the sheet map, the older guides where the video is silent; `--guide`
on `631_272`, `631_263` (25H) and `631_161`, `631_157` (25N); a scratch scan of
kiter swings by `rf.bigooze` mode over the window.

**Tactics changed** (every difficulty, 10 and 25):

- Kite from the pickup: `TowMode` (`RotfaceKite.cpp`) returns `Run` for a
  tank kiter unless it carries an ooze; `KiteMode::Tank`, `KITE_TANK_REACH`,
  `RF_KITE_FROM_STACKS` and the `tank` note value are gone.
- First infection: `FirstCarrierAway` (`RotfaceCures.cpp`) readies the cure
  once no Little Ooze or mergeable Big Ooze lives, a bot carrier stands within
  2.5 yd of the ooze spot (a human anywhere), no one else is infected and no
  one but the kiter is within 10 yd.
- Healers out: `AssignSlots` (`RotfaceStands.cpp`) drops the heroic gate on 3+
  healers.
- Heroism: `icc rotface lust` (`RotfaceRaidCooldowns.cpp`), 5 s after the
  tick's first run, the lowest-guid ready shaman, with no lust in the raid;
  generic Heroism and Bloodlust blocked.
- Divine Sacrifice: `UpdateSacrifice` names the paladin nearest his spawn with
  it ready and Divine Guardian talented, at 50%+, in the cast's last second;
  15 s lockout after any Divine Sacrifice or Guardian aura; the action drops
  the redirect (`FinishRaidCover`). Generic Divine Sacrifice blocked.
- Infected defensive: `GetRfInfectedDefensive` (`RotfaceDefensives.cpp`), the
  next `NextMagicDefensive` button covering up to 5 s, never Divine Protection
  (Forbearance blocks the merge shields) or Cloak (it strips the disease).

**Answers replaced:** 17 (healers outer on heroic only) by healers outer at 3+
healers on every difficulty. The boss doc's hold under 3 stacks and "first
cure not at all" rows are replaced too.

**Dead code removed:** `IccInstanceState::rotfaceVileGasWaitUntil` and
`rfExplosionSlotMemory` (`rf.explosionslot`, never written) in
`Shared/ICCScripts.h`; the `Tank` kite mode and its constants. `icc rotface
totem` never fired in the newest traces but answers the opt-in Cleansing
Totem, so it stays.

**Baseline `--guide`** (old build):

| Line | 25H `631_272` | 25H `631_263` | 25N `631_161` | 25N `631_157` |
|---|---|---|---|---|
| lust | FAIL 12.8 s | FAIL 3.4 s | PASS 4.1 s | FAIL 3.8 s |
| healers out | PASS 93% | PASS 94% | FAIL 29% | FAIL 13% |
| first cure | FAIL 0/2 away | FAIL 0/3 (1 joined) | FAIL 0/1 (2 joined) | FAIL 0/1 (1 joined) |
| kite | FAIL 3.6/ooze | FAIL 2.5 | FAIL 3.7 | FAIL 4.0 |
| sacrifice | FAIL 0/3 | FAIL 0/4 | FAIL 0/2 | FAIL 0/2 |
| infected defensive | FAIL 1/4 | FAIL 1/3 | FAIL 0/2 | FAIL 1/5 |

Lines with no case print `n/a`: lust with no shaman in the raid, healers out
under 3 healers. Left out: first infections joined by a second before their
end, explosions with no holy or protection paladin off its 2 min cooldown or
within 21 s of the last Divine Sacrifice, infections within a minute of the
player's own defensive.

**Next window's `--guide` should show:** lust PASS (4-8 s) in every pull with
a shaman; healers out PASS at 25N and 25H; first cure 80%+ away; at most 2
kiter swings per Big Ooze; Divine Sacrifice on 80%+ of explosions; infected
defensive 70%+. Also the r7 marks: a `--tanks` `taker` line only when the main
tank dies while the kiter lives; 25H at least A 7, B 6, C 9; 25N all clean.
Watch births beside a live Big Ooze (the first carrier's Little Ooze now waits
at the ooze spot) and kiter deaths after `pickup` rows.

## Round 8 (build `f1cd37a61`)

Read: `w144-rotface-25n-job7.md`, `w144-rotface-25h-job8.md`; the 30 25H
(`631_204`-`631_276`) and 30 25N traces, and the 60 of `6e62e1cd2`, through
`--tanks`, `--kiterdeaths`, `--guide` and scratch scans: deaths by cause,
births by place, infection ends, carrier-to-ooze chases, auras on carriers,
flood stalker positions, a kite-reversal replay.

Deaths by mechanic (25H): Big Ooze melee 92 (56 opening swings, 19 on the
kiter, 10 never picked up, 5 off the kiter, 2 other), his melee 33, Vile Gas
33, Radiating Ooze 16, explosion 10, Weak Radiating 6, Mutated Infection 3,
Sticky 2, flood 2, Slime Spray 1; A 63, B 104, C 31. 25N: Big Ooze melee 31
(30 opening swings), his melee 3, explosion 2. On the two rings (decision 73)
25H 104 deaths (opening swings 33, 24 of them carriers; gas 19), 25N 18 (all
opening swings, 16 carriers): the same root as 105.

**Verdict on the guide round** (`--guide`, pulls passing, A/B/C at 25H, all
at 25N, of 10 and 30 unless named): lust 10/10/10, 30; healers out 10/10/10,
14 (A 7, B 4, C 3); first cure 6/5/6, 18; kite 10/9/8, 30; sacrifice 2/8 of
9/3, 18; infected defensive 10/9 of 9/6 of 9, 27 of 29. Lust, kite, infected
defensive and 25H healers out hold, the rest in part; but 25H clean fell A 7
to 4, B 6 to 2 (C 9) and deaths rose 163 to 198 (the failure below).

**Failure (105, 73): Big Oozes born in the raid.** 87 of 150 25H births came
in the raid (r < 28 yd), 37 lethal; 30 on `6e62e1cd2`. Infections ending while
a Big Ooze lived ended beside one (8 yd) 64% at 25H, 73% at 25N (`6e62e1cd2`
70%, 84%); lapses away from it 54 to 132 (in the raid 33 to 92); 126 of the
131 lapsing carriers never came within 6 yd of it. Single-ooze lapses at 25H
(93): carrier 36 yd off at the infection (median), 16 yd short at its end,
having walked 71 yd while the
ooze walked 43 and swept 81 degrees; cured ones the ooze swept 41. Cause: kiting
from the pickup (guide round) runs the ooze round the ring, and
`GetRfCarrierWalk` (`RotfaceCarriers.cpp`) aimed at its current spot,
re-aimed past 2 yd: a tail chase closing 3 yd/s. Example icch16: Ichqax held
at him by `stray` dodges, its infection lapsed 1.5 yd from his spawn, the
birth at 2:19 killed it; icch11 Ichlac's walk `blocked` 5 s under gas, then
17 yd short.

The route is a cause, but the sheet's fixed arc can't be built here (stalkers
37013 at 37-40 and ~50 yd: a flood wets 100-115 degrees of the kite ring and
moves on every 25 s; a reversal replay put the kiter 0.3-6.7 yd from its ooze
and the aura at 23-30 yd). So the carrier side is fixed.

**Fixes** (every difficulty, 10 and 25):

- Meet, not chase: `InterceptPoint` (`RotfaceCarriers.cpp`) walks a carrier
  to the first point on a Big Ooze's line to its victim, short of its melee
  range, it reaches within 4 yd no later than the ooze at their run speeds,
  else the line's end; its own ooze, a still one or a Little Ooze target keep
  the old aim. The walk stops within 4 yd of the ooze, not the point.
- Nitro Boosts (114), none spent on `f1cd37a61`: an infected carrier whose
  run to that point outlasts its infection less 2 s (`IsRfCarrierRush`); the
  kiter in `kite`/`wade` with its ooze in swing reach, melee range plus 1 yd
  (`IsRfKiteRush`). Both after the walk (`RushAfter`, `RotfaceActions.cpp`).
- Hand of Freedom (106): `UpdateCarrierFreedom` (`RotfaceKite.cpp`) names, per
  carrier (players included) with a snare or root, no Hand of Freedom and its
  target past 6 yd, a bot itself (own Freedom, Every Man for Himself, Escape
  Artist) or the nearest paladin bot in 30 yd and sight, not the kiter or its
  freer, one carrier each, kept while valid (`rf.carrierfreedom`). Carrier
  slows on `f1cd37a61` (infections): 25H gas slow 50, gas root 46, flood 11,
  Sticky 1; 25N flood 15, Sticky 3. Freedom's immunity strips only snare and
  root mechanics (`Unit::RemoveAurasWithMechanic`), so it lifts the flood's
  alone; generic party Freedom already reached 3 of 7 and 8 of 10.

No new coordinates: every point is read off live units.

**Next window should show:** `--guide` `merge` 80%+ (64% / 73% now), lapses
away from a live Big Ooze back toward 54 and fewer than 37 lethal births in
the raid at 25H; `nitro` PASS with uses on carriers and kiters, kiter deaths
under 19; `carrier freedom` 70%+ where it has cases; 25H at least A 7, B 6,
C 9; 25N all clean; the guide round's lines no worse.

## Round 9 (build `f094c7a60`)

Read: `w145-rotface-25n-job15.md`, `w145-rotface-25h-job16.md`; the 30 25H
and 30 25N traces through `--guide` (before and after the reader fixes),
`--births`, `--kiterdeaths`, `--spread`, `--carriers` and scratch scans:
uncovered explosions against the named paladin's casts, first infections'
carrier positions and cure duties, healers' slots over time, carrier slows
against freer names, infected DKs' casts.

Deaths by mechanic: 25H Big Ooze melee 65 (45 opening swings), Vile Gas 49,
his melee 34, explosion 15, Radiating Ooze 9, Mutated Infection 3, Slime
Spray 2, flood 1, Sticky 1; A 55, B 38, C 86. C fell 9 to 4 clean with no
single cause: the icch9 wipe (32), the rest 6-10 deaths spread over gas, Big
Ooze melee, his melee and explosions. 25N: Big Ooze melee 17 (15 opening
swings), his melee 5 (0:00-0:04), explosion 2.

**Verdict on r8**: holds, partial (State, fixes in place).

**Reader fixes** (`--guide`), each from pulls read by hand: `sacrifice`
counted an explosion still casting at the kill (icch18 5:11) and a paladin
confused by Vile Gas through the window (icch22, icch8); `first cure` counted
infections cut by the kill (icch1, icch2, iccn20) or the carrier's death
(icch9 7:40), and one landing as another ended, cured together (iccn5 3:28,
iccn14); `carrier freedom` counted slows gone within 0.25 s (icch20, iccn21).
Pulls passing, old to new reader: 25N first cure 17 to 22, sacrifice 14 to
17; 25H first cure 14 to 15, sacrifice 16 to 18; carrier freedom pulls with a
case 11 to 6 at each.

**Failures and causes:**

1. Divine Sacrifice, 67% (25N) and 82% (25H) of explosions. 34 uncovered ones
   had a named paladin that never cast: it is on the global cooldown and the
   window was the cast's last 1 s; the named one is mostly the protection main
   tank or a holy paladin mid-rotation (iccn12 Icnmaa: Holy Shield 3:16.848,
   named 3:17.287, the cast ended 3:17.993). The node also ranked below the
   dodge.
2. Healers out at 25N, 16 pulls failing, bot healers outside 59% of the time:
   the go-home rule was heroic only, so a healer swapped inward by the first
   flood stayed there all fight (iccn27 Icodac inside from 0:08, Icodba from
   0:31; `--spread` healers on inner slots 489.5 s).
3. First cure, 88% (25N) and 72% (25H) of first infections.
   `GetRfCarrierWalk` gave no walk while a hazard covered the ooze spot, so
   the carrier stood where it was (icch3 Ichdax 42 yd off 1:59-2:06; iccn17,
   iccn26). A carrier dodging the spray waited 9 yd off the spot while the
   cure wanted 2.5 yd (iccn16 Icnqae 0:21-0:26). In infections landing with
   the first explosion's cast the carrier stood on the spot, but outer-slot
   ranged and healers who dodged marks outward held 6-10 yd from it until the
   marks landed, inside the 10 yd the cure wants clear (review: iccn11 Icnlap
   with Icnlaq 6.8 and Icnlau 9.5 yd off 2:04-2:11, iccn15 Icnpat with Icnpba
   5.9, iccn27 Icodac with Icodak 9.5), so the infection lapsed.
4. Carrier freedom, 2 of 6 (25H) slows freed: `CanFree` (`RotfaceKite.cpp`)
   asked `CanCastSpell`, which fails on the global cooldown, so no paladin was
   named or the duty flickered (icch16 named 3.8 s late).
5. Infected defensive (3 pulls) and merge: open failures 6 and 1.

**Fixes** (every difficulty, 10 and 25; no shared code):

- `SACRIFICE_LEAD_MS` 1000 to 2500 (`RotfaceRaidCooldowns.cpp`); the sacrifice
  node at ACTION_EMERGENCY + 7, above the dodge (`RotfaceDefinition.cpp`).
- `CanFree` reads Hand of Freedom's own cooldown, silence and cost
  (`HandOfFreedomReady`), not the global cooldown; the cast still waits for
  it. It serves the kiter's and the carriers' freers.
- `AssignSlots` (`RotfaceStands.cpp`): the go-home rule on every difficulty.
- `GetRfCarrierWalk` (`RotfaceCarriers.cpp`) walks to `CarrierSpot`: the kite
  ring point nearest the ooze spot in 10-degree steps up to 60 clear of the
  spray and hazards, the first carrier's 12.5 yd from all but the kiter; of a
  step's two sides the one nearer the kiter, so two carriers meet (review),
  the first carrier's the one nearer itself. `FirstCarrierAway`
  (`RotfaceCures.cpp`) cures a bot first carrier 30 yd or more from his spawn
  with no one but the kiter within 11 yd (`IsFirstCarrier` shared by both).

**Next window should show:** `--guide` `sacrifice` 90%+ of explosions;
`first cure` 90%+ of first infections; 25N `healers out` 25 of 30 or more;
`carrier freedom` 70%+ where it has cases; `merge`, the other lines and 25H
clean (A 5, B 9, C 4) no worse; 25N all clean.

## Round 10 (build `f6aff54e5`)

Read: `w147-rotface-25n-job15.md`, `w147-rotface-25h-job16.md`; the 30 25H
and 30 25N traces through `--guide` (before and after the reader fix),
`--births`, `--carriers` and scratch scans: first infections' paths, ring
points and dodges, slot histories, Hand of Freedom casts by target, infected
DKs' runic power, merge misses by how the infection ended.

Deaths by mechanic: 25H Big Ooze melee 38 (24 pulls), his melee 15 (10 pulls,
median 0:02), Vile Gas 15, explosion 9, Radiating Ooze 2, Mutated Infection
1; A 26, B 23, C 31; not clean icch16 (A) 6, icch20 (B) 7, icch30 (C) 6. 25N:
Big Ooze melee 23 (13 pulls), his melee 3 (0:01), explosion 1.

**Verdict on r9**: sacrifice holds; carrier freedom not held at 25H; healers
out and first cure partial (State, fixes in place).

**Reader fix** (`--guide`): the kill removes every infection with time left
15-215 ms before the end record, which `first cure` counted as lapses and
`merge` as misses. Left out now (`kill_cut`, those with time left within
0.5 s of the end); icch8's real 12 s lapse (none left, 412 ms before) still
counts. Pulls passing, old to new reader: first cure 25N 17 to 23, 25H 20 to
23; merge 25H 27 to 29.

**Failures and causes:**

1. First cure, 90% at both sizes, 15 misses in 14 pulls: 8 lapses (6 at
   1:59-2:00, icch8 at 5:16), 1 Abolish tick (icch26 Icicai 4:17.779), 6 cured
   among others (4 with a walker 9.1-9.7 yd off, 2 low-health cures at about 1
   yd). `CarrierSpot` searched round the ooze spot, so the first carrier
   walked across the room into the spray cone and the first explosion's
   marks, whose dodges pushed it back: iccn17 Icnral, target (4478.5, 3122.1)
   east of a carrier west, spray dodges 2:00.4-2:05.9 took it from 31 back to
   12 yd; iccn14 Icnoaf, target at bearing 135 from 35-50, spray then mark
   dodges. Every lapse was under marks; trip length alone did not predict it.
   With its cure duty open the carrier walked on out of reach (iccn17 duty
   2:02.904, gone by 2:03.9). The fallback, the ooze spot itself, had no
   spacing (iccn30 Icogaf 9.5 yd from hunter Icogak; icch11 Ichlar with Ichlas
   5.9 yd).
2. 25N healers out, 9 pulls failing (A 3, B 6): `AssignSlots` let ranged keep
   the dry outer slots, so a healer a flood sent inside found none of its own
   ring free and swapped inner slots every 200 ms (iccn22: healers on inner
   slots 833 s; Icnwab's slot history). 25H passes through the overflow.
3. Carrier freedom, 25H 3 of 10 slowed carriers freed (7 of 9 pulls failing),
   25N 4 of 5: the generic `hand of freedom on party` cast 688 of 764 25H
   Hands of Freedom and 75 of 171 25N on other slowed players (862 generic
   acts against 124 `icc rotface freedom`); in 5 25H cases no freer was named,
   every paladin on cooldown.
4. Infected defensive, 25H 85 of 96, 25N 103 of 110: 17 of 18 misses were
   non-tank DKs under the 20 runic power Anti-Magic Shell and Icebound
   Fortitude cost (Icnfai 3.08%, Icnvai 5.46%, Ichgai 10.77%), pressing 3-7 s
   later once it built.
5. Merge, 92% (25N) and 90% (25H): misses expired 22 and 27, Abolish tick 6
   and 1, cure 1 and 18. Priests always cast Abolish Disease (552, 438 casts;
   Cure Disease 528 never); its ticks (10872) cure a re-infected player 0.2-3
   s in wherever it stands (iccn5 Icnfar, iccn16 Icnqal, iccn14 Icnoar). The
   expiries were not traced.

**Fixes** (every difficulty, 10 and 25; no shared code, the multiplier uses
`RaidActionCache` and `RaidSpellIdRef` unchanged):

- `CarrierSpot` (`RotfaceCarriers.cpp`): the first carrier searches from its
  own bearing in 10-degree steps up to 180 either way, 13.5 yd from all but
  the kiter, else the ring point at its bearing; `GetRfCarrierWalk` holds a
  spot-bound carrier while its cure duty stands. `RF_FIRST_CURE_CLEAR` 11 to
  12 yd (`RotfaceCommon.h`).
- `ReadyCure` (`RotfaceCures.cpp`): Cure Disease before Abolish Disease.
- `AssignSlots` (`RotfaceStands.cpp`): healers settled before ranged; a slot a
  ranged holds costs a healer 1000 (a hunter's 2000), the other ring 100000.
- `RotfaceDefinition.cpp`: `hand of freedom on party` blocked while live.
- `IccRotfaceRunicReserveMultiplier` (`RotfaceMultipliers.cpp`) over
  `IsRfRunicPowerHeld` (`RotfaceDefensives.cpp`): a DK bot but a tank or the
  kiter casts no runic power spell, but those two, below the cheaper ready
  one's cost.

**Next window should show:** `--guide` `first cure` 95%+ of first
infections, none lapsing at 1:59-2:00; 25N `healers out` 28 of 30 or more;
`carrier freedom` 70%+ of slowed carriers freed; `infected defensive` with no
DK missing; `merge` 90%+ with no Abolish tick among its misses; the other
lines and clean (25N 10/10/10, 25H 9/9/9) no worse.

## Round 11 (builds `f12edcb70` 25H, `2ecfc013c` 25N)

Read: `w148-rotface-25h-job16.md`, `w148b-rotface.md`; the 60 traces
through `--guide` (before and after the reader fix) and scratch scans: first
infections' paths, ring points and dodges, Hand of Freedom casts and
cooldowns, Vile Gas confusion over infections, merge misses by time and end,
kiter swings against Sticky Ooze.

Deaths by mechanic: 25H Big Ooze melee 36 (21 pulls), Vile Gas 19 (73174 11,
73020 8), his melee 13 (10 pulls, median 0:17), explosion 9, Radiating Ooze 5,
Mutated Infection 2, Slime Spray 1; A 29, B 27, C 29; not clean icch13 (A) 6,
icch8 (B) 7, icch17 (B) 6, icch26 (B) 6, icch27 (C) 8. 25N: Big Ooze melee 15
(13 pulls), explosion 4 (3 pulls), his melee 4 (0:01); A 12, B 8, C 3.

**Verdict on r10**: Cure Disease first, healers before ranged, the party Hand
of Freedom block and the DK runic reserve hold; the first carrier's ring point
holds in part (State, fixes in place).

**Reader fix** (`--guide`): three rules counted what no bot could do.
`carrier freedom`: icch12 (C) Ichmae slowed 2:03.095, cured at the merge 0.25
s later; icch16 (A) Ichqav slowed 1:38.066, both paladins in 30 yd (Ichqan,
Ichqaa) had cast Hand of Freedom at 1:19.708 and 1:33.822. Now the slow must
last 1 s within the infection, and a paladin in 30 yd must have no Hand of its
own in the 25 s before. `infected defensive`: icch28 (A) Icieaw infected
5:16.166-5:17.849, confused 5:15.123-5:17.865; now left out when confused
through the 3 s. `merge`: icch21 (C) 12 of 16, Ichwaf confused from 1:53.5
to its end at 1:59.3; now left out when confused through the last 2.5 s (the
sacrifice rule's lead). Pulls failing, old to new: 25H carrier freedom 2 of 6
with a case to 0 of 4, infected defensive 1 to 0, merge 1 to 0.

**Failures and causes:**

1. First cure, 7 misses in 6 pulls (25H 99 of 104, 25N 79 of 81), every one
   under explosion marks (calm first infections 60 of 60 cured away):
   - mark ping-pong (4): `CarrierSpot`'s walk crossed a mark more than 2.5 s
     from landing; the dodge stepped it 4 yd back out and the walk returned:
     icch12 Ichmai 5:17.7-5:22.2 at 11-16.6 yd from his spawn, icch23 Ichyan
     2:05-2:08 at 13-17, icch25 Icibas 2:00-2:03.5 at 24-27, icch25 Icibad
     3:20-3:26 at 25.7-29.2, then cured among others under 35%;
   - the point picked again each tick from the bearing it walked on (3):
     icch25 Icibas (2:03.7) and icch23 Ichyan (2:08) walked through the
     centre, iccn26 Icobax (2:04.3) a long chord north;
   - others' mark dodges parked by the point (2): iccn1 Icnbat at 36 yd, warlock
     Icnbak and shaman Icnbad 8.6 and 9.9 yd off for 2:04-2:11.8; iccn26
     curer Icobae `mark move 10` to 7.9 yd off for 2:04.8-2:10, the duty from
     2:03.388 dropped;
   - icch27 Icidae pinned 5:16.3-5:18.4 at 26%, cured among others under 35%:
     nothing to fix.
2. Kite, icch17 (State, open failure 6): no fix this round, the share under
   Sticky Ooze small and the standing kiter not traced.
3. Merge at 1:38-1:40: a plan change (question 1). iccn3 Icndaj: the ooze in
   the quadrant-3 flood at 26-28 yd, the carrier at its edge at 11-14 yd,
   lapse 1:39.1. Flood dodges in the last 4 s: 14 of 22 25N misses, 37 of 335
   hits.

**Fixes** (every difficulty, 10 and 25; no shared code):

- `GetRfHazardKind` (`RotfaceHazards.cpp`): a mark more than 2.5 s from
  landing fires no dodge for a carrier whose straight carrier walk leaves its
  circle (radius + 0.5) before then at its run speed (`CarrierWalksOut`,
  `Hazard::leftMs`).
- `UpdateFirstSpot` (`RotfaceCarriers.cpp`, from `TickRfEncounter`): the
  first carrier's ring point latched in `RfState::firstSpots`, kept while 0.5
  yd clear of hazards and 12 yd from all but the kiter, else searched again
  from it; `CarrierSpot` returns it.
- `FindRfDodgeSpot`: each attempt first with circles of 12 yd plus its margin
  round another first carrier's latched point, a human's position
  (`FirstSpotsToClear`; not for the kiter), then without.

**Next window should show:** `--guide` `first cure` 97%+ of first infections
at both sizes, no first carrier dodging back and forth across a mark
(`rf.dodge` `mark` rows); 25H B 8 clean or more; the other `--guide` lines
passing every pull, and 25N clean, no worse.

## Round 12 (build `5d8570dba`)

Read: `w149-rotface-25n-job15.md`, `w149-rotface-25h-job16.md`; the 60 traces
through `--guide` and scratch scans: first infections' ring search replayed
against floods, marks and spacing, the spray cone over the first carriers'
walks, merge misses by cause, flood ticks per ground stalker against slots and
dodges, kiter swings under flood stacks, the core's flood spells.

Deaths by mechanic: 25H Big Ooze melee 37 (21 pulls), his melee 15 (8, median
1:41), explosion 7 (6), Vile Gas 6 (73020 4, 73174 2), Weak Radiating Ooze 2,
Radiating Ooze 1, Mutated Infection 1, Ooze Flood 1; A 23, B 30, C 17; not
clean icch13 (A) 8, icch5 (B) 7, icch23 (B) 6. 25N: Big Ooze melee 26 (20
pulls), explosion 5 (3), his melee 4 (3, at 0:01); A 15, B 12, C 8.

**Stop rules:** the done rule holds at both sizes, `--guide` fails in 10
pulls. `first cure` was picked in rounds 9, 10 and 11 and still fails 3 pulls:
**stuck**, so no change (question 2). Two fixes were drafted, compiled clean
through pb-check and reverted.

**Verdict on r11** (first cure, pulls failing A/B/C): 25N 1/1/0 to 1/0/0, 25H
1/1/2 to 0/0/2; first infections cured away 25H 99/104 to 85/87, 25N 79/81 to
82/83; no mark back-and-forth among the misses left. Holds; 25H B clean 7 to 8.

**Failures and causes:**

1. Merge, 4 pulls (icch12 C 10/14, icch20 B 11/16, icch22 A 12/16, iccn12 C
   10/13). Of 75 misses in a scratch scan, 48 came at a flood (the kiter
   wading, or the carrier's flood dodge): question 1. Others: low cures 6,
   lapses within 9 yd 8, spray back-and-forth 3 (iccn2 Icncap 4:01-4:07,
   icch14 Ichoaj, icch5 Ichfaq), stray holds 3, gas 2, sticky 1, none 4.
2. First cure, 3 pulls:
   - iccn1 (A) Icnbah, infected 1:59.6 at the centre: replayed, no ring point
     was both clear of the south-east flood and the marks and 13.5 yd from the
     raid (dodged out to 29-32 yd) until 2:06.6, so the fallback point at its
     own bearing lay in the flood and `GetRfCarrierWalk` gave no walk for 6.3
     s; walked 2:06.3, duty 2:11.319, lapsed 2:11.596. A hazard-only search
     found a point at about 238 degrees from 2:00. Draft: `UpdateFirstSpot`
     and `CarrierSpot` retry the search without the spacing before the
     fallback point.
   - icch18 (C) Ichsav, infected 1:59.611: its latched point (about 270
     degrees) lay across the 2:00 spray cone (axis about 250) from the
     carrier, so walk and spray dodge alternated 2:00.3-2:06.8; cured under
     35% at 2:08.6, nearest 6.9 yd. Draft: while he sprays, the first
     carrier's point (kept or searched) needs a straight walk clear of the
     cone (samples every 1.5 yd against `ClearOfSpray` at 0.5 yd), and a
     carrier walk to a ring point waits while its line crosses the spray.
   - icch15 (C) Ichpaj, infected 4:18.134: a flood dodge, then sprayed and a
     20 yd spray dodge, cured under 35% at 4:24.44 with two players 7.5-8.6 yd
     off: no bot fault found.
3. Floods the bots never see flooding, 4 of 30 25H pulls: icch21 (C) 1:27
   north-east 63 degrees, icch9 (C) 1:52 south-west 206, icch22 (A) 1:52
   south-east 297, icch7 (A) 4:07 north-east 25: a ranged held an outer slot
   within 24 yd of the ticking ground stalker through the flood (8, 3, 3 and
   10 ticks on it), which `SpotUsable` forbids for a stalker in `st.wet`. In
   icch21 the raid dodged the warning off that stalker (Ichwad 18.7 to 28.8
   yd), then `AssignSlots` gave Ichwap slot 9, 18.5 yd from it, at 1:32.4 and
   again 1:46.1. In the core the ground stalker casts 69788 on itself from the
   warning's tick, so `Scan`'s `HasAura` should see it; cause unknown, traces
   don't carry stalker auras. Next: a probe of every stalker `Scan` sees
   warned or flooding, and a reader section pinning each flood's ticks to its
   ground stalker against it.
4. Kite, icch21 (C): the bear kiter took a leg at 1:37.2 into that unseen
   north-east flood, stood 1:39.8-1:43.2 under 10 stacks (about 0.7 yd/s),
   5 swings 1:45.6-1:57.3; paladins 34-57 yd off (question 3).
5. Infected defensive, icch2 (B) Ichcas: druid infected 1:27.373 during a 30
   yd flood dodge started 1:27.259, no action evaluated until Barkskin at
   1:31.141. Not root-caused.
6. Carrier freedom, iccn7 (A) Icnhal: slowed 1:38.263, duty to the main-tank
   paladin 1:38.426, lapsed 1:39.300: a 1 s window.

**Fixes:** none (stuck).

**Next window:** none from this round; `5d8570dba` stands until question 2 is
answered.

## Round 13 (build `852104884`)

`852104884` runs round 11's Rotface code (`5d8570dba`) again; round 12 was
stuck. Read: `w150-rotface-25n-job15.md`, `w150-rotface-25h-job16.md`; the 60
traces through `--guide` before and after this round's reader changes, and
scratch scans: first infections' walks against the spray and the raid,
merge misses by cause, carrier freedom rows, the kiter's path speed under
flood slows.

Deaths by mechanic: 25H Big Ooze melee 44 (22 pulls), his melee 27 (13),
Radiating Ooze 16 (7), explosion 14 (9), Vile Gas 18 (73174 12 in 9, 73020 6
in 4), Ooze Flood 3, Mutated Infection 2, Weak Radiating Ooze 1; A 34, B 40,
C 51; not clean icch12 (C) wipe 31, icch17 (B) 7, icch19 (A) 7, icch11 (B),
icch13 (A) and icch23 (B) 6. 25N: Big Ooze melee 28 (19 pulls), his melee 9
(7, at 0:01), Ooze Flood 1; A 8, B 14, C 16; not clean iccn6 (C) 6.

**Stop rules:** not polished (25H B clean 7, `--guide` fails). `first cure`
goes on under decision 177: r11 held for its cause.

**Verdict on r11** (first cure, rerun on `852104884`): pulls failing A/B/C
25N 1/0/0 to 0/0/1, 25H 0/0/2 to 0/0/2; first infections cured away 25H 85/87
to 97/100, 25N 82/83 to 79/80; no mark back-and-forth among the misses, each
miss a new cause below. Holds.

**Failures and causes:**

1. First cure, 4 pulls on the old reader:
   - iccn21 (C) Icnvag, melee, infected 1:59.6 at the centre: its latched
     point lay across the 2:00 spray, so walk and spray dodge alternated
     2:00-2:06; lapsed 2:11.8, 28 yd out. icch9 (C) Ichjad, shaman healer:
     the same at 27-29 yd, bearing 80-88, 2:03-2:07, with overflow ranged
     dodging the spray beside it; lapsed.
   - icch24 (C) Ichzaj, melee: at 33.4 yd, bearing 294, by 2:04.5, but
     overflow ranged Ichzal on a mark dodge (`out`) came within 8.3 yd; the
     spacing search moved its point about 127 degrees to the north-east and
     the walk crossed the centre; lapsed 2:11.7.
   - iccn18 (C) Icnsav: reader artifact, cure at 3:22.546 judged on the
     3:22.267 snapshot (9.3 yd off); 3:22.605 shows 12.4.
   Fix (`RotfaceCarriers.cpp`): `FindFirstSpot` takes only points within
   reach (run speed times infection left less 2 s) whose straight walk clears
   the spray (`WalkClearOfSpray`, 1.5 yd samples, 0.5 yd margin), retrying
   without the spacing before the fallback (round 12's iccn1 draft);
   `UpdateFirstSpot` drops a point whose walk crosses the spray;
   `GetRfCarrierWalk` waits while a ring walk would cross it (round 12's
   icch18 draft). Reader: `snapshot_near`.
2. Kiter freedom (decision 178), new `--guide` line: 25H 26 flood slows held
   the moving kiter, a live Big Ooze on it, under 3.5 yd/s over 2 s in 20
   pulls, 7 freed within 6 s (icch24 Ichzab 1:48.880 never; icch9 1:45.131
   freed 1:46.296); 25N none. The review dropped 3 rows after an explosion,
   whose invisible ooze still targets the kiter. Of the 19 unfreed, at the
   judged sample the nearest non-tank paladin bot stood beyond 30 yd in 13
   (icch14's at 30), in reach with the ooze beyond 20 yd in 4, and icch7 (A),
   2:53-3:06: the wading DK kiter on 6.7% runic power stayed its own freer
   for an Anti-Magic Shell it couldn't pay for (`CanCastSpell` skips the
   cost), so no paladin was named; `SelfFreedom` now checks it (`CanPayFor`,
   review).
   Fix (`RotfaceKite.cpp`): `NearRoot` (a root, or a snare or root slow of
   50%+) frees the kiter wherever its ooze is; with no paladin bot in 30 yd
   and sight, `FreedomWalker` names the nearest non-tank, non-carrier,
   non-cure-walker paladin bot with the Hand ready, which walks to 25 yd of
   it, else 28 (`icc rotface freer walk`, `FindReachSpot` moved from the cure
   walk to `RotfaceHazards.cpp`), its stand released (`RotfaceStands.cpp`).
   `GetRfFreedom` now checks 30 yd and sight itself: `CanCastSpell` passes an
   out-of-range target.
3. Merge, iccn6 (C) 11/14, icch17 (B) 14/19. Of 82 misses: the carrier's
   flood dodge at the edge while the ooze trailed through the flood 42, the
   kiter wading 14, a flood slow 2, other 24. Fix (decision 164):
   `CarrierWades`; `HazardsFor` drops floods for it; `rf.carrier` `wade`;
   `Wet::floodLeftMs` from the active aura, or the warning plus 20 s
   (`RotfaceTick.cpp`).
4. Carrier freedom, icch19 (A) Ichtag: the duty released at 1:58.97 as it
   came within 6 yd of its ooze (6.6 to 5.1 yd): reader artifact, the slow
   now ends at merge touch.
5. Sacrifice, icch12 (C) wipe: at the 4:44 explosion the named paladin Ichmaa
   (protection, the taker from 4:45.8) had its own Divine Shield up (to
   4:49.8) and cast nothing; the holy paladin died at 4:35. Not chased.

**Next window** should show: `kiter freedom` 70%+ of near-rooted 25H kiters
freed (7 of 26) and fewer Big Ooze swings on wading kiters; `first cure`
passing every pull, no first carrier trading steps with the spray; merge
misses at a flood's edge falling, with `rf.carrier` `wade` rows; Ooze Flood
deaths no higher (25H 3); 25H B clean 8 or more.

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

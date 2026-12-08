# Polish log: Rotface (25N, 25H)

Trace slug `rotface`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-rotface`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4445.7, 3095, 360.39); DC engages him
on the main tank; Precious is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Tanks: A prot paladin holds, blood
DK kites; B prot warrior holds, bear kites; C prot paladin holds, bear kites.
Reader `tools/botobs/bosses/rotface.py` (`--summary` is `--births`,
`--kiterdeaths` and `--vilegas`; `--grabs` judges r3, `--tanks` r4,
`--kiterdeaths` and `--spread` r5, `--births` `beside`, `--dodges` `stray` and
carrier dodges r6), tests in `tools/botobs/tests/test_rotface.py`. Mechanics
and decisions: `docs/raids/icecrown-citadel/rotface.md`. Older rounds:
`history/rotface.md`.

## State

**Fight model.** The main tank holds him at his spawn; the kiter (the other
tank) waits at the ooze spot, picks up each Big Ooze and kites it on the 36 yd
ring. Mutated Infection every 14 s (6 s by 6:00) puts a Little Ooze on its
victim once cured, lapsed or dead; it never lands on his victim, so a tank who
lost him can get it. Carriers walk to the Big Ooze and are cured there, and two
Little Oozes merging make a new Big Ooze. That ooze is born on one of the two
carriers and swings at once at the nearest player, 37-64k at 25H: usually the
carrier just cured. A Little Ooze spawned more than 8 yd from the live Big Ooze
trails its owner (median 7-8 s); one that meets another on the way makes an
extra Big Ooze beside the live one, mostly after a cure under 35% or a lapsed
infection at 25H (15-32 a build), almost never at 25N. A Big Ooze moves 4 yd/s,
so a kiter that stops for a few seconds is caught. A flood every 25 s covers a
quadrant, 4-5 of the 13 outer slots. A Big Ooze at 5 stacks explodes: every
player and pet is marked, and everyone dodges off the marks and waits until the
last lands, 6-12 s. 25H adds Vile Gas every ~20 s: Putricide picks among
players more than 14.5 yd from Rotface while 8 stand there, else anyone; the
hit set (8 yd round the victim) is fixed at the cast and lands 3-4 s later; gas
and its carriers' pulses confuse, and a confused main tank loses his hold, so he
swings 46-51k at the next on threat. What kills 25H raids on `42a171ef9`: a new
Big Ooze's opening swing (65 of 170 deaths, 24 from births beside a live one);
his melee (at the pull, on confused tanks, and on the raid once the main tank
dies, since no bot tank takes him then: the one wipe); Vile Gas; Radiating
Ooze. At 25N the opening swing.

**Compositions on `42a171ef9`** (10 pulls per design): 25N clean A 10, B 10,
C 10, all kills, 34 deaths (A 13, B 13, C 8): meets the done rule. 25H clean
A 5, B 6, C 9; 1 wipe (B icch26), 170 deaths: A 61, B 75, C 34
(`6e1e78f04`: A 7, B 7, C 6, 2 wipes, 186).

**Open failures, ranked** (25H deaths over 30 pulls on `42a171ef9`):

1. A new Big Ooze's opening swing 65 (A 25, B 24, C 16); 25N 23. Births beside
   a live Big Ooze 32, 24 lethal (A 9, B 8, C 7): fix in r6. Births with none
   live 111, 41 lethal: shields (r2) answer them in part.
2. His melee 29 (A 7, B 20, C 2): 17 in icch26 after the main tank died at
   3:39 (122.9 s on others; Q1), the pull's first seconds, 5 on confused tanks.
3. Vile Gas 17 (A 6, B 4, C 7); casts hitting two or more 141 to 287 since the
   overflow spots.
4. Radiating Ooze 16; Big Ooze melee past the opening 13, 6 of them a kiter
   under its own ooze (A 4, after `spray`, `sticky`, `pickup` rows);
   explosion 8; Mutated Infection 8; flood 8.

**Fixes in place:**

- r1: heroic outer-slot holders keep out of his pick range in dodges (`out`)
  and slot walks. Holds, partial (`fbd076c73`).
- r2: heroic healers and ranged return to their own ring once it has room;
  healers own the outer ring at 3+ healers. Holds on `0f8518b8e`: short casts
  outside explosions 72 to 25, deaths after them 80 to 24.
- r2: heroic melee and his tank dodge inside his pick range (`in`). Holds:
  melee beyond it 2 s after the marks 393/791 to 89/814 (`0f8518b8e`), 87/798
  (`98994c87b`).
- r2: the two players of a merge that makes a new Big Ooze shield first
  (`rf.shield`). Holds, partial: births with no live Big Ooze lethal 47, 35,
  37, 41 on `0f8518b8e` to `42a171ef9`.
- r3: no debuffs on other attackers and no snare-target Taunt, Heroic Throw or
  Shockwave while he is live (`icc rotface ooze grabs`). Holds on
  `98994c87b`: Big Oozes on the kiter 25H A 98%, B 90%, C 89%.
- r4: the main tank hands the kite duty back once the other tank is free and
  no ooze is on him (`ElectKiter`). Holds on `6e1e78f04` and `42a171ef9`: the
  tank he opened on kited at most 2.3 s while the other tank lived.
- r5: the kiter kites a Big Ooze on it within 15 yd before a pickup, and a
  kiting kiter's dodges clear its oozes by 11 yd. Holds in B and C on
  `42a171ef9` (kiter deaths under its own ooze B 7 to 1, C 13 to 1), not in A
  (1 to 4, after dodges).
- r5: heroic overflow spots past his pick range (decision 36). Holds on
  `42a171ef9`: `short` casts 20 to 2, gas deaths 26 to 17, deaths to his
  melee on a confused tank 18 to 5; casts hitting two or more 141 to 287.
- r6: while a Big Ooze lives, an infected carrier but the kiter keeps 10 yd off
  a stray (another's Little Ooze more than 8 yd from every live Big Ooze): its
  walk waits, it dodges (`stray`), it gets no cure within 10 yd; a melee
  carrier dodges like ranged, not back to his melee range. Pending.

**Tried and rejected:**

- Stepping out of the gas after the cast: the hit set is fixed at the cast;
  321 of 327 players within 8 yd of the victim at the cast were hit, almost
  none beyond.
- Any stand against the opening swing: the Big Ooze is born on a carrier, so
  a carrier is 0-2 yd from it whatever the kiter does (kiter 2-16 yd off on
  icch5's five births on `0f8518b8e`).

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; two tanks for every boss, no third; four healers at 25 unless a fifth
is shown necessary; the loop runs without asking; 16, the two players of a
merge that makes a new Big Ooze take a physical immunity (own, else a paladin
bot's Hand of Protection, else none); 17, heroic healers to the outer ring
while early Vile Gas still lands on melee or tanks; 36, on heroic a healer or
ranged left without an outer spot takes one about 16.5 yd out in the widest
clear gap. Done call: 8 of 10 clean per roster design at 25N and at 25H, then
the 10N and 10H checks; 25N met on `e01f91cf8`, `fbd076c73`, `0f8518b8e`,
`98994c87b`, `6e1e78f04` and `42a171ef9`, 25H not.

**Open questions:**

- Q1 (r6): when the main tank dies, should the surviving bot tank (the kiter)
  take Rotface and hand the oozes to a Death Knight or paladin damage dealer,
  as the one-tank rule already does at the pull? Today the kiter keeps kiting
  and no bot tank takes him, so he kills a player every few seconds: icch26 on
  `42a171ef9`, 17 deaths in 122.9 s and the wipe. The cost is a damage dealer
  kiter (no threat multiplier, so heal threat pulls oozes off it sooner).
  Recommended: yes, hand over once no tank holds him for 2 s.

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

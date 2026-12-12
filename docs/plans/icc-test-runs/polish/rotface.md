# Polish log: Rotface (25N, 25H)

Trace slug `rotface`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-rotface`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4445.7, 3095, 360.39); DC engages him
on the main tank; Precious is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 5 healers (decision 61); 10 2 tanks, 2 healers. Tanks: A prot paladin
holds, blood DK kites; B prot warrior holds, bear kites; C prot paladin holds,
bear kites. Reader `tools/botobs/bosses/rotface.py` (`--summary` is
`--births`, `--kiterdeaths` and `--vilegas`; `--grabs` judges r3, `--tanks` r4,
`--kiterdeaths` and `--spread` r5, `--births` `beside`, `--dodges` `stray` and
carrier dodges r6, `--tanks` `taker` r7, `--guide` the guide round, `--guide`
`merge`, `carrier freedom` and `nitro` r8, `--guide` `sacrifice`, `first cure`,
`healers out` and `carrier freedom` r9; r10's `--guide` leaves out infections
the kill removes), tests in `tools/botobs/tests/test_rotface.py`. Mechanics and
decisions: `docs/raids/icecrown-citadel/rotface.md`. Older rounds:
`history/rotface.md`.

## State

**Fight model.** The main tank holds him at his spawn; the kiter (the other
tank) waits at the ooze spot, picks up each Big Ooze and kites it on the 36 yd
ring from the pickup on, counter-clockwise first, which runs the ooze round the
ring (81 degrees in 12 s, median). Mutated Infection every 14 s (6 s by 6:00)
puts a Little Ooze on its victim once cured, lapsed or dead; it never lands on
his victim, so a tank who lost him can get it. Carriers meet the Big Ooze on
its line to its victim and are cured there, and two Little Oozes merging make a
new Big Ooze. That ooze is born on one of the two carriers and swings at once
at the nearest player, 37-64k at 25H: usually the carrier just cured. A Little
Ooze spawned more than 8 yd from the live Big Ooze (a lapse or cure away from
it) trails its owner (median 7-8 s); one that meets another on the way makes an
extra Big Ooze, in the raid when the lapse came in it. A Big Ooze moves 4 yd/s,
so a kiter that stops for a few seconds is caught. A flood every 25 s covers a
quadrant, 4-5 of the 13 outer slots and 100-115 degrees of the kite ring. A Big
Ooze at 5 stacks explodes: every player and pet is marked, and everyone dodges
off the marks and waits until the last lands, 6-12 s; infections at about 1:59
and 3:17 land while marks fly, the first with the 2:00 Slime Spray. 25H adds
Vile Gas every ~20 s: Putricide picks among players more than 14.5 yd from
Rotface while 8 stand there, else anyone; the hit set (8 yd round the victim)
is fixed at the cast and lands 3-4 s later; gas and its carriers' pulses
confuse, slow and root (no mechanic, so no freedom lifts them), and a confused
main tank loses his hold, so he swings 46-51k at the next on threat. Divine
Sacrifice and Hand of Freedom are on the 1.5 s global cooldown, which a busy
tank or healer paladin is often in. Abolish Disease ticks for 12 s and cures a
re-infected player wherever it stands. The kill removes every infection with
time left 0-0.5 s before the trace's end record. What kills 25H raids on
`f6aff54e5`: Big Ooze melee 38 of 80 deaths (26 births' opening swings
lethal); his melee 15, in the first seconds; Vile Gas 15; explosions 9. At 25N
Big Ooze melee, 23 of 27.

**Compositions on `f6aff54e5`** (10 pulls per design, five healers at 25): 25N
clean A 10, B 10, C 10, all kills, 27 deaths (A 5, B 13, C 9): meets the done
rule. 25H clean A 9, B 9, C 9, all kills, 80 deaths (A 26, B 23, C 31): meets
it for the first time (`f094c7a60`: A 5, B 9, C 4, 1 wipe, 179).

**Mechanics missed** (decision 131; `--guide` with r10's reader, pulls failing
of 10, A/B/C): 25N healers out 3/6/0, first cure 0/3/4, merge 2/2/2, infected
defensive 1/0/1, carrier freedom 1 of 3 pulls with a case; 25H first cure
3/3/1, infected defensive 0/4/1, merge 0/0/1, carrier freedom 7 of 9. Lust,
kite, sacrifice, nitro and 25H healers out pass every pull. r10 answers all but
merge's expired infections.

**Open failures, ranked** (25H deaths over 30 pulls on `f6aff54e5`):

1. Big Ooze melee 38 (65 on `f094c7a60`); 25N 23 (17). Of 126 25H births 26
   lethal: cure 15, lapse 6, littles 4, low cure 1; 25N 21 of 93: cure 17,
   lapse 4. Merge misses, 25H 46 of 481 infections ending while a Big Ooze
   lived: expired 27, cure 18, Abolish tick 1; 25N 29 of 351: expired 22,
   Abolish tick 6, cure 1. Expiries not root-caused.
2. His melee 15 in 10 pulls, first death median 0:02 (34); 25N 3 at 0:01 (DC
   engages from 27 yd).
3. Vile Gas 15 (73020 8, 73174 7; 49).
4. Explosion 9 in 6 pulls, median 2:56 (15); Divine Sacrifice covered every
   one.
5. Radiating Ooze 2 (9), Mutated Infection 1 (3). Kiter deaths not read this
   round.

**Fixes in place:**

- r1: heroic outer-slot holders keep out of his pick range in dodges (`out`)
  and slot walks. Holds, partial (`fbd076c73`).
- r2: heroic healers and ranged return to their own ring once it has room;
  healers own the outer ring at 3+ healers (every difficulty since the guide
  round). Holds on `0f8518b8e`: short casts outside explosions 72 to 25,
  deaths after them 80 to 24.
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
  no ooze is on him (`ElectKiter`). Holds on `6e1e78f04` to `6e62e1cd2`: the
  tank he opened on kited at most 3.4 s while the other tank lived.
- r5: the kiter kites a Big Ooze on it within 15 yd before a pickup, and a
  kiting kiter's dodges clear its oozes by 11 yd. Holds in B and C on
  `42a171ef9` (kiter deaths under its own ooze B 7 to 1, C 13 to 1), not in A
  (1 to 4, after dodges).
- r5: heroic overflow spots past his pick range (decision 36). Holds on
  `42a171ef9`: `short` casts 20 to 2, gas deaths 26 to 17, deaths to his
  melee on a confused tank 18 to 5; casts hitting two or more 141 to 287.
- r6: while a Big Ooze lives, an infected carrier but the kiter keeps 10 yd off
  a stray: its walk waits, it dodges (`stray`), it gets no cure within 10 yd;
  a melee carrier dodges like ranged. Holds in part on `6e62e1cd2`: 25H births
  beside a live Big Ooze 32 to 15, lethal 24 to 12; melee carrier dodges of
  15+ yd ending within 12 yd of him 61 to 0.
- r7: once he has spent 2 s on no tank and the one live tank is a bot, it
  takes him and a DK or paladin damage dealer kites (`rf.taker`, decision
  52). Holds on `f1cd37a61`: named in 2 25H kills, holding him in 4.3 and
  4.4 s.
- guide: kite from the pickup; first infection cured away from others;
  healers outer at 3+ healers; Heroism 5 s in; Divine Sacrifice
  (`rf.sacrifice`); infected defensive. Lust, kite, 25H healers out and, since
  r9, sacrifice hold on `f6aff54e5`; the rest in part (r10).
- r8: carriers meet a moving Big Ooze on its line to its victim; Nitro Boosts
  for an infected carrier that can't reach it in time and for the kiter in its
  ooze's swing reach; Hand of Freedom on a snared or rooted carrier
  (`rf.carrierfreedom`). Holds, partial, on `f094c7a60`: merge 64% to 83% at
  25H, 73% to 90% at 25N; opening-swing deaths 56 to 45 and 30 to 15; kiter
  deaths 19 to 8; 90% and 92% on `f6aff54e5`.
- r9: Divine Sacrifice in the cast's last 2.5 s, above the dodge: holds, every
  explosion at both sizes on `f6aff54e5` (82 and 64). A freer named by Hand of
  Freedom's own cooldown: not held at 25H, 3 of 10 slowed carriers freed (the
  generic party cast spent the cooldowns, r10). Go home on every difficulty:
  partial, 25N healers out 14 to 21 of 30 (r10). The ooze-spot ring point and
  the first cure 30 yd out: partial, first cure 72% to 90% (25H), 88% to 90%
  (25N) (r10).
- r10: the first carrier's ring point searched from its own bearing, 13.5 yd
  clear, held once its cure duty stands, cure 12 yd clear; priests' Cure
  Disease first; healers placed before ranged; generic party Hand of Freedom
  blocked; DK runic power kept for Anti-Magic Shell or Icebound Fortitude.
  Pending.

**Tried and rejected:**

- Stepping out of the gas after the cast: the hit set is fixed at the cast;
  321 of 327 players within 8 yd of the victim at the cast were hit, almost
  none beyond.
- Any stand against the opening swing: the Big Ooze is born on a carrier, so
  a carrier is 0-2 yd from it whatever the kiter does (kiter 2-16 yd off on
  icch5's five births on `0f8518b8e`).
- Holding a Big Ooze under 3 stacks at the ooze spot (from the rebuild to r7):
  it drew two thirds of the kiter's swings; the video guide kites at once.
- Carriers aimed at the kited ooze's current spot (to r7): a tail chase at 3
  yd/s that lapsed 16 yd short (Round 8).
- The sheet's fixed back-and-forth kite arc (decision 105): floods wet
  100-115 degrees of the kite ring and move on every 25 s, and a turn back
  past the ooze in the 19.5 yd between the outer ring and the wall put the
  kiter 0.3-6.7 yd from it with its aura at 23-30 yd (scratch replay).
- Curing the first carrier only within 2.5 yd of the ooze spot (guide round to
  r8): marks and the spray held carriers 6-10 yd off it until the infection
  lapsed (Round 9).
- The first carrier's ring point near the ooze spot (r9): its walk across the
  room met the 2:00 spray and the first explosion's marks, and the dodges sent
  it back and forth until it lapsed (Round 10).

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; the loop runs without asking; 61, two tanks and five healers at 25,
two and two at 10; 62, the video guide is the main tactic source; 16, the two
players of a merge that makes a new Big Ooze take a physical immunity (own,
else a paladin bot's Hand of Protection, else none); 17 replaced by the guide
round: healers with ranged on the outer ring at 3+ healers on every
difficulty; 22, with 2 healers they stay inside; 36, on heroic a healer or
ranged left without an outer spot takes one about 16.5 yd out in the widest
clear gap; 52, once no tank holds him for 2 s, the other tank takes him and
hands the oozes to a DK or paladin damage dealer; 73, the two rings stay; 105,
the fixed kite arc only if our route is the cause; 106, Hand of Freedom (not
Protection) on a slowed carrier; 114, Nitro Boosts only where the run decides
a death; 131, every mechanic in every pull, so a missed one is fixed even
where the done rule is met. Done call: 8 of 10 clean per roster design at 25N
and at 25H, then the 10N and 10H checks; 25N met on `e01f91cf8`,
`fbd076c73`, `0f8518b8e`, `98994c87b`, `6e1e78f04`, `42a171ef9`,
`6e62e1cd2`, `f1cd37a61`, `f094c7a60` and `f6aff54e5`; 25H first met on
`f6aff54e5` (A 9, B 9, C 9).

**Open questions:** none.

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

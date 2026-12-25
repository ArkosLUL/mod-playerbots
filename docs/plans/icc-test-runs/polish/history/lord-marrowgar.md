# Polish history: Lord Marrowgar

Older rounds of [the polish log](../lord-marrowgar.md), oldest first.

## Round 1 (baseline `e01f91cf8`)

**Read:** `w126-lord-marrowgar-25n-job1.md`, `w126-lord-marrowgar-25h-job2.md`
(30 valid pulls each); every 25h trace through scratch scripts, now
`--slices`; `postmortem.py --bot/--track/--vetoes/--probes lm.stand` on icch12
(`631_37_…005`), icch21 (`631_52_…020`), icch30 (`631_55_…066`), icch14
(`631_46_…025`).

**Deaths:** 25n: Bone Slice 58 (13 pulls, median first 1:32), his melee 5
(iccn26's wipe). 25h: Bone Slice 753 (30 of 30), Impaled 37, Coldflame 23, his
melee 19, Bone Storm 15; the first death is the main tank in 26 of 30 pulls.
Kills icch14 (B, 4), icch16 (A, 6), icch9 (C, 14), icch19 (A, 16).

**`--slices` over the 30 25h pulls:** 926 swings at a tank: the other tank
in reach (within 5 yd, or hit by the same swing) 570, farther 191 (on a spike
56, no stand 52), dead 165; non-tanks hit beside a tank 170 (143 killed);
swings at a non-tank 309 (485 killed). 25n: in reach 790, farther 187 (spike
44, no stand 38); 25 killed beside a tank, 20 under non-tank swings (iccn26).

**Picked:** the main tank dies to a Bone Slice it takes alone. Root cause, two
paths that take the off-tank out of the stack:

- `GetLmTarget` returned nothing for tanks (`MarrowgarTargets.cpp:106`, DPS
  only), so `icc lm targeting` let `tank assist` run and it picked Bone Spikes;
  `icc lm stand hold` keeps `Reach`, so `reach melee` walked the off-tank to
  them. icch12: Ichmab `tank assist` 0:15.782, Bone Spike 36619 at 0:15.99,
  `reach melee` to (-404.6, 2226.2); again 0:32.67-0:39; Ichmaa took a lone
  82k at 0:40.154 with Ichmab 8.3 yd off and died, he turned on Ichmax at
  0:40.48. icch30: Icigab on a spike 0:20.0-0:24.2; the stand walk back was
  `held by combat` 2.7 s behind the `reach melee` booking.
- The off-tank stand dropped whenever the main tank moved
  (`MarrowgarStands.cpp:154`, `mainTank->isMoving()`): on the walk-in and
  after storms the off-tank had no stand, generic movers booked long walks
  (`tank face` 4.4 s on icch30 at 0:08.455), and the stand walk failed `held
  by combat`. icch21: Ichwab parked at (-383.2, 2201.5) 0:04.8-0:08 while
  Ichwaa walked him to the spot; Ichwaa took lone 71k (absorbed) and 77k at
  0:10.049 and 0:11.412, Ichwab 19.3 and 8.2 yd off, and died.

**Fix (bug):** `GetLmTarget` gives main-tank and off-tank duty bots him, so
`tank assist` is blocked and `icc lm attack target` holds them on him; the
off-tank stand follows the main tank's live position, moving or not (relatch
past 2 yd). Marrowgar files only; no shared code.

**Next window should show:** 25h `--slices` farther well under 191 per 30
pulls with on a spike 0 and no stand near 0, first tank deaths with the other
tank within 5 yd, fewer swings at non-tanks; 25n still 8+ clean per design.
Watch `--probes lm.stand` on the off-tank for relatch churn while the main
tank walks (it follows in hops: its own booked walk holds the next one).

**Previous fix:** none (round 1).

## Round 2 (build `fbd076c73`)

**Read:** `w128-lord-marrowgar-25n-job1.md`, `w128-lord-marrowgar-25h-job2.md`
(30 valid pulls each); every trace of both through scratch scripts, now
`--recentre`; main-tank timelines (move and act rows) on icch6
(`631_31_…311`) storm ends 1:19.145 and 2:53.193; tank deaths on icch2,
icch5, icch8, icch11, icch14, icch30.

**Deaths:** 25n: Bone Slice 61 (17 pulls, median first 1:33), Impaled 2, his
melee 1. 25h: Bone Slice 281 (22 of 30, median first 1:41), Impaled 19, his
melee 15, Coldflame 12, Bone Storm 11, Saber Lash 10 and Deathbound Ward melee
7 (icch30). Kills A 9, B 3, C 8.

**`--slices` over 30 pulls:** 25h: the other tank in reach 1363, farther 70
(spike 0, no stand 0), dead 39; non-tanks hit beside a tank 96 (83 killed);
swings at a non-tank 92 (150 killed); a tank died in 18 pulls. 25n: in reach
1055, farther 70, dead 3; beside a tank 79 (45 killed); non-tank swings 9.

**`--recentre` (new) over the post-storm phases:** 25h: 60 pulls in 62
phases, 41 still open as Bone Slice resumed, 186 swings during one, him over
5 yd off his spot at 40 of 60 resumptions (over 10 yd at 32). 25n: 58 pulls,
18 open, 44 swings, over 5 yd at 16 of 40. Engage pulls: 2-3 open of 30.

**Picked:** the post-storm pull runs into Bone Slice: the main tank walks
while he slices, the off-tank trails, and he walks through the inner group.
Root cause, three paths:

- The pull is decided only on `BossSettled && GetVictim() == bot`
  (`MarrowgarStands.cpp:70`): after a storm he chases first, and Bone Spike
  Graveyard's 3 s cast roots him, reading as settled mid-chase. Of the 41
  open pulls, 8 started 1-5 s into the phase and 14 at 5 s or later.
- `icc lm stand hold` keeps `Reach` on tank stands
  (`MarrowgarDefinition.cpp:37`): `reach melee` booked 135 tank walks at 25h
  (main tank on a pull 36, on its tank stand 43, off-tank 56), 16 at 25n.
  icch6 2:53.193: him 44 yd off; Ichgaa's pull stand at +0.14 s to (-413.9,
  2198.2), but `reach melee` walked it toward him at +0.0, +2.3, +2.8 and +4.2
  to (-402.1, 2220.2); he stopped 20.7 yd from it at +6.5, inside 22.25, so
  he stood.
- The pull walk then never fired 2:57.8-3:05.3 (`icc lm move to stand` first
  at 3:05.276): with the stand held and 22 yd off, `GetLmStandWalk` refuses
  only a walk ending in or crossing a live patch, and heroic patches last 8 s
  (patches aren't in the trace; by elimination). He reached his spot 3:08.7,
  the pull ended 3:09.2, 4 swings landed during it. The other 19 open pulls
  started within 1 s and ran over 8 s, as this one did.

**Fix (bug):** the main tank's first stand call in a normal phase after a
storm (`LmState::recentreDue`, set in `TickLmEncounter`) decides the pull from
his position then; the settled check also needs him not casting; no pull
starts from 5 s before Bone Slice to the next storm (`RECENTRE_LEAD_MS`);
tank stands (`tank`, `pull`, `offtank`) get `icc lm tank stand hold`, attacks
only, and `icc lm stand hold` keeps reach and heal reach for inner and bait
stands. Marrowgar files and its reader only; no shared code.

**Next window should show:** 25h `--recentre` well under 41 open pulls and
186 swings during one per 30 pulls; `--slices` farther no worse than 70 and
fewer non-tanks hit beside a tank; a tank death in under 18 pulls; 25n still
8+ clean per design. A pull still open at Bone Slice with no `icc lm move to
stand` row is the Coldflame stall.

**Previous fix (r1, tanks on him, off-tank follows the main tank):** worked.
25h farther 191 → 70, on a spike 56 → 0, no stand 52 → 0; Bone Slice deaths
753 → 281; clean 1 → 16 of 30; 25n held at A 9, B 9, C 10.

## Round 3 (build `0f8518b8e`)

**Read:** `w130-lord-marrowgar-25n-job1.md`, `w130-lord-marrowgar-25h-job2.md`
(30 valid pulls each); `--recentre --slices` on every 25h trace and
`--slices` on every 25n trace; Coldflame patches (snapshot `hz` rows) and
heads against the main tank's pull walk in every open 25h pull; main-tank
timelines on icch16 (`631_45_…275`) 2:56-3:14 and icch20 (`631_54_…304`)
1:20-1:52; heals on the tanks in the 6 s before each first tank death.

**Deaths:** 25n: Bone Slice 12 (7 pulls, median first 1:34). 25h: Bone Slice
302 (22 of 30, median first 1:44), Coldflame 19, Impaled 15, Bone Storm 11,
his melee 2 (icch8), one each Saber Lash and Deathbound Ward. Kills A 8, B 4,
C 9.

**`--slices` over 30 pulls:** 25h: other tank in reach 1354, farther 69, dead
34; beside a tank 93 (80 killed); non-tank swings 108 (170 killed); a tank
died in 18 pulls. 25n: in reach 1129, farther 13, dead 0; beside a tank 19
(12 killed); no tank died.

**`--recentre`:** 25h: 62 post-storm pulls in 56 phases, 34 open as Bone Slice
resumed, 85 swings during one, him over 5 yd off his spot at 29 of 56
resumptions; every pull started within 1 s of the storm's end. 25n: 51 pulls,
2 open, 0 swings. Engage pulls (25h): 4 of 33 open, 17 swings.

**Picked:** the post-storm pull held by Coldflame (9 first tank deaths, 219
deaths in phases with a pull open at Bone Slice). Root cause:
`GetLmStandWalk` (`MarrowgarStands.cpp`) refuses a walk whose stand lies
within 6 yd of a patch or whose path passes within 5 yd of one, and the tank
waits. Open 25h pulls: while the main tank stood still mid-pull, a patch was
on the walk or by the pull point in 1340 of 1349 snapshots (walking 422,
parked 312). icch16: storm ends 2:58.184 with him on the 180 anchor (-418.0,
2211.0); pull stand 2:58.510 to (-383.37, 2211.29); patches from 2:55.0-2:55.6
lie 3.6-3.7 yd from it; the 2:59.995 head runs east (o 6.15) along the walk
and lays (-387, 2207) at 3:02.085, 5.7 yd from the pull point, alive to
3:10.0. No `icc lm move to stand` row 2:58.5-3:10.438; Bone Slice resumed
3:08.35 with him 16.6 yd off; Bone Spike Graveyard's cast at 3:10.758 rooted
him; 5 Bone Slice deaths 3:16-3:21. icch20: main tank dodged to (-402.0,
2202.4) at 1:22.0 and stood 21.1 yd from him to 1:43.7; Bone Slice resumed
1:30.1 with him 17.2 yd off; the pull ended 1:47.8 and the walk back to the
tank spot left the off-tank 6.9 yd behind: main tank dead at 1:51.1 to 68k
alone.

**Fix (bug):** tank stands (`tank`, `pull`, `offtank`) cross Coldflame:
`TankWalk` takes the stand when it is clear, else the clear point nearest it
on the line back toward the tank (1 yd steps, at least 2.5 yd ahead,
`ValidateFloorPoint`), else holds; the dodge holds a tank walking to a clear
spot (`IccLmDodgeColdflameAction::TankWalkClear`). New probe `lm.walk` (`full`,
`short`, `held`, `none`); `--recentre` adds the main tank's `held` and `short`
time in its pulls. Marrowgar files and its reader only; no shared code.

**Next window should show:** 25h `--recentre` well under 34 open post-storm
pulls and 85 swings during one, `short` walks in them; `held` stays, since
it also counts the wait on the short point while Coldflame covers the pull
point (icch16: 6 yd short 3:04-3:10); first tank deaths in phases with a
pull open well under 9; 25n still 8+ clean per design. Coldflame deaths on
tanks would show the cost of crossing.

**Question (target order):** spikes on healers first? At 25h a healer was
Impaled in 5 of the 10 pulls where stacked tanks died, out of the heals for
the spike's life (icch17: holy paladin Impaled 1:56.8-2:02.8, tank dead
2:05.0). Answered after the round: yes (plan decision 28).

**Decision 28 (added after the round):** a spike holding a healer
(`PlayerbotAI::IsHeal`, by spec for a human) goes first for every damage
dealer that reaches it. `ReadSpikes` flags those spikes (`spikeHealer`);
in `GetLmTarget` melee take the nearest healer's spike within 10 yd and
outside the 8 yd main-tank keepout before any other, and ranged split by
guid over the healers' spikes before the far or all-spike pools; the storm
reach limits and a player's skull still apply. New `lm.spike` value
`healer`; new reader section `--impaled` (Impaled spans per role, each
healer span listed). Marrowgar files and its reader only; no shared code.
Baseline on `0f8518b8e` (`--impaled` over the 60 pulls above): 25h healers
198 spans, median 2.6 s, mean 2.9 s, 28 over 4 s, others 904, median 3.2 s,
371 over 4 s (B worst: healers median 3.1 s, 13 over 4 s); 25n healers 80,
median 1.8 s, 2 over 4 s, others 412, median 2.0 s.

**Next window should show for it:** `--spikes` with `healer` picks; 25h
healer spans' median well under 2.6 s and well under 28 over 4 s; fewer
stacked-tank deaths with a healer Impaled (5 of 10 here); others' spans may
lengthen, but Impaled deaths no worse than 15 at 25h; 25n still 8+ clean
per design.

**Previous fix (r2, pull decided as the storm ends, tank stands keep no
reach):** worked on its targets. Late pull starts 22 of 41 → 0 (all within 1
s); tank reach walks 135 → 15; swings during a pull 186 → 85; open pulls 41
of 60 → 34 of 62 (open phases A 8 of 20, B 7 of 16, C 16 of 20). 25n open
18 → 2, swings 44 → 0, clean A 10, B 10, C 10. 25h clean unchanged (A 6, B 2,
C 6 vs 6, 2, 8; no regression call from one build).

## Round 4 (build `98994c87b`)

**Read:** `w132-lord-marrowgar-25n-job1.md`, `w132-lord-marrowgar-25h-job2.md`
(30 valid pulls each); `--recentre` and `--slices` on every trace, `--impaled`
over all 60; main-tank timelines icch17 (`631_44_…209`) 1:22-1:46, icch24
(`631_49_…233`) 2:45-3:00, icch7 (`631_38_…205`) 0:00-0:20 and 2:52-3:11;
icch20 (`631_53_…216`) off-tank track, acts and snapshot cast column; `hz`
patches by the pull walk in icch17 and icch7; heals on the tanks in icch26
(`631_60_…234`) 0:33-0:39.4; snapshot casts of 58887 after the engage in all
60.

**Deaths:** 25n: Bone Slice 6 (iccn22 5, iccn30 1). 25h: Bone Slice 133,
Impaled 6, his melee 5, Bone Storm 5, Coldflame 4. icch20 B wipe: off-tank in
a Ritual of Souls channel at the door 0-12.9 s, main tank dead alone 0:18.
icch26 B wipe: stacked tanks, bear dead 0:39, warrior 0:43. icch17 B wipe:
phase 2 from 180, pull held 7.4 s, healer and ranged 1:35 walking past the
held tank, main tank 1:45.8 on the walk back, off-tank 16 yd behind. icch24
C wipe: phase 3 from 180, held 9.1 s, ranged and healer 3:03, main tank 3:08.9
with the off-tank 9 yd off. icch7 A kill 8: two melee at 0:16 (he walked onto
the tank spot), phase 3 held 12.4 s, off-tank 25-36 yd off 3:05-3:08. icch14
B 4: phase 3 from 180, four melee 3:04-3:06, main tank 3:06 with the off-tank
15 yd off. icch5, icch29 (B), icch28 (A) 3 each; icch27 (C) 2, phase 3 held
6.9 s.

**`--slices` (25h, 30 pulls):** in reach 1474, farther 35, dead 26; beside a
tank 28 (27 killed); non-tank swings 49 (83 killed); a tank died in 10 pulls,
6 with the other tank within 5 yd, 4 with it 9-39 yd off.

**`--recentre`:** 25h: 80 pulls, 23 open at Bone Slice (post-storm 18 of 50,
engage 5 of 30), 19 swings during one (15 post-storm), short 27 s, held
135 s; deaths in a phase's first 25 s 52: from 180 (8-30 yd off) 19 phases
39, from 60/300 32 phases 3, engage 8, near the spot 2. 25n: 85 pulls, 2
open, 0 swings, 4 deaths.

**Picked:** the recentre from the 180 anchor held by Coldflame. Root cause,
two paths in `MarrowgarStands.cpp`:

- `TankWalk` looked for a clear point only on the segment from the stand back
  toward the tank, and the lines aimed at the raid on the stack run along that
  segment. icch17 1:28.5-1:35.0: tank at (-390.5, 2205.8), 9 yd short of the
  pull point (-383.37, 2211.29); patches every 7 yd from (-400.9, 2211.3) to
  (-365.9, 2211.9) covered the segment, while (-383.4, 2205.3), 6 yd south of
  the pull point, sat 7.1 yd from the nearest. icch7 2:52.9-3:00.5: held from
  the start, storm patches and a line along the walk.
- `MainTankSpot` ended a pull only at 5 yd (`RECENTRE_DONE`) or on the pull
  point. icch17: he stood 6.0 yd off from 1:28.7 while the tank waited out the
  patch; the pull ended 1:40.3, and the walk back passed 3.5 yd from his
  centre at 1:43.5 with Bone Slice live since 1:33.7. Of the 18 open
  post-storm pulls, he stood within 8 yd before Bone Slice in 8 (icch17 5.0 s
  before, icch24 4.8 s).

Second, independent and small: icch20's bear channelled Ritual of Souls
(58887) from before the engage to 12.9 s; `icc lm move to stand` FAILED at
0:00.302 (`WalkTo` refuses under `IsMovementPreventedByCasting`) and the
Coldflame dodge's interrupt freed it at 13.1 s. 23 of 60 pulls had a member
channelling past the engage, up to 18.5 s; a tank only here.

**Fix (bug):** `TankWalk` searches rings round the stand 1 yd apart, out to
2.5 yd nearer the stand than the tank, on 9 bearings 22.5° apart over the
half facing the tank, nearest the tank first; a pull ends once he settles
within 8 yd (`RECENTRE_START`) or the tank is on the pull point
(`RECENTRE_DONE` still resets the pull count); `IccLmMoveToStandAction`
breaks a pinning cast before a tank stand walk. Reader: `--recentre` adds the
deaths in each phase's first 25 s (column `dead`). Marrowgar files and its
reader only; no shared code. The uncommitted draft left by the cut-off lead
(inner bots crossing Coldflame into him, constants only) was edited back out.

**Next window should show:** 25h `--recentre` well under 18 open post-storm
pulls and 15 swings during one, held well under 135 s, deaths in a phase's
first 25 s from the 180 anchor well under 39; no tank channelling 58887 after
the engage; tank Coldflame deaths still near 0 (the cost of crossing
sideways); 25h A and C 8+ clean; 25n still 8+ clean per design.

**Previous fix (r3, tanks walk through Coldflame):** worked in part. Open
post-storm pulls 34 of 62 → 18 of 50, swings during one 85 → 15, first tank
deaths in a phase with a pull open 9 of 18 → 4 of 10; held time stayed (135 s).
**Decision 28 (healer spikes first):** worked. 25h healers 213 spans, median
1.7 s (2.6), 15 over 4 s (28), B worst at 2.0 s; others median 3.3 s (3.2),
351 over 4 s (371); Impaled deaths 15 → 6. 25n healers median 1.1 s (1.8).
25h clean A 6 → 9, B 2 → 7, C 6 → 9.

## Round 5 (build `6e1e78f04`)

**Read:** `w135-lord-marrowgar-25n-job1.md`, `w135-lord-marrowgar-25h-job2.md`
(30 valid pulls each); `--summary`, `--slices` and `--recentre` on all 30
25h traces; wipe timelines icch26 (`631_58_…938`) Icicaa 0:00-0:10, icch5
(`631_33_…893`) main tank and his track 0:00-0:20, icch23 (`631_53_…919`) bear
2:53-3:06; over the last four builds (120 25h pulls): main tank stance aura
gains, plain swings on it in the first 10 s, Daze (1604) gains; snapshot casts
of 58887 after the engage; Coldflame deaths by role.

**Deaths:** 25n: Bone Slice 1 (iccn2 0:14). 25h: Bone Slice 116, Impaled 7,
his melee 5, Coldflame 5, Bone Storm 3, own Impale 1. icch26 B wipe: main
tank out of stance dead 0:06 to three plain swings (28k, 30k, 31k), bear alone
under Bone Slice 0:10-0:20. icch23 B wipe: main tank dead 0:06 out of stance,
back up; phase 3 from 180 main tank dead 3:06 with the bear 11-15 yd off.
icch29 B wipe: main tank dead 0:06 out of stance; phase 3 main tank dead 3:05
with the bear 8 yd off. icch5 B wipe: main tank Dazed 7.5 s on its walk, he
followed it 14 yd past his spot onto the tank spot, 11 inner bots splashed
0:18-0:19, main tank dead 0:30. icch3 C kill 5: phase 3 from 180, pull open
15.2 s, 5 splashed 3:10-3:13. icch30 C 4, icch15 C 2 (main tank 0:11,
stacked), icch1, icch7, icch10, icch11 1 each.

**`--recentre` (25h, by where the phase opened):** engage 30 phases, 7 pulls
open at Bone Slice, 23 swings during one, 25 deaths in the first 25 s (8 on
`98994c87b`); from 180 23 phases, 2 open, 1 swing, held 34 s, 11 deaths (39);
from 60/300 31 phases, 3 open, 4 swings, held 26 s, 5 deaths (3).

**Picked:** the B engage, 24 of the 25 engage deaths. Root cause: the
protection warrior main tank holds no stance from the trace's start (its
death auras at 0:06 carry none of 71, 2457, 2458), and the class
`defensive stance` node (`ACTION_HIGH + 9`, `TankWarriorStrategy.cpp:156`)
sits below the stand walk (`ACTION_RAID + 4`, `MarrowgarDefinition.cpp`),
which `IccLmMoveToStandAction` keeps winning while it walks; when the move gate
makes it wait, `set facing` (37) wins instead. icch26 Icicaa 0:00.2-0:06.2:
`icc lm move to stand` OK x18, then `heroic throw` OK, `shield block` and
`thunder clap` IMPOSSIBLE, `set facing` OK x14, the walk again x6;
`defensive stance` first ran 0:06.893, after its Soulstone. Over four builds
the B main tank took the stance at 9.2-9.6 s (as its walk parked) in 24 of 40 pulls, at 1.1-2.8 s in 11
(icch5's had lost its stand as he opened on someone else), after a death in
5; all five 0:06 deaths were out of stance. Plain swings on it out of stance:
120, median 27.9k; in Defensive Stance 170, median 24.2-24.7k (A 22.0k, C
24.7k at the engage); Shield Block and Taunt need the stance.

**Fix (bug):** `icc lm tank stance` (`ACTION_RAID + 8`): a warrior with the
main tank or off-tank duty out of Defensive Stance casts it
(`IsLmTankStanceDue`, `MarrowgarDefensives.cpp`), the Blood-Queen and Twin
Val'kyr pattern. Warriors only: every bear off-tank shifted by 1.5 s. Reader:
`--stance` (each warrior or druid tank's stance or form gained in the pull,
and his plain swings on it before then, or its death out of one), with tests.
Marrowgar files and its reader only; no shared code.

**Not taken:** the Dazed chase (icch5) is an engage plan change, not small;
in State's open questions.

**Next window should show:** 25h `--stance` with every B main tank in
Defensive Stance within a second of the engage and no main tank dead before
0:10; B plain swings on the main tank in the first 10 s near 24.5k median; B
8+ clean; A and C still 8+ clean; 25n 8+ clean per design.

**Previous fix (r4, clear point over the half facing the tank, pull ends
within 8 yd, walk breaks a pinning cast):** worked. Post-storm pulls open as
Bone Slice resumed 18 of 51 → 5 of 54, swings during one 15 → 5, held 135 →
60 s, deaths in a phase's first 25 s from 180 39 → 11 (60/300 3 → 5); no
tank channelled Ritual of Souls past the engage (1 on `98994c87b`); no tank
died to Coldflame. 25h clean A 9 → 10, C 9 → 10; B 7 → 6 from the engage.

## Round 6 (10-man check, build `42a171ef9`)

**Read:** `w139-lord-marrowgar-10n-job11.md`, `w139-lord-marrowgar-10h-job12.md`
(30 valid pulls each); `w138-lord-marrowgar-25h-job2.md` and `-25n-job1.md`
for the r5 verdict and the 25-man done call (`71b843665`). All 60 10-man
traces scanned for deaths with duty, phase and Impaled at death, swings at a
non-tank with both tanks up, Impaled spans by duty and phase (25h for
comparison), who targeted each spike; icch28 (`631_482_…483`) rogue and main
tank timelines 0:00-0:30, damage dealt by member at 5/10/15/20 s in icch7,
icch9, icch10, icch15, icch28; spike and boss `unit` max health at 10N, 25N,
10H, 25H; `--stance` on every B pull of w138 25h, w139 10h and 10n.

**Deaths:** 10n: 1 (iccn27 disc priest 0:23, Bone Slice after a rogue took
him at 0:16). 10h: Impaled 61, Coldflame 51, Bone Slice 51, Bone Storm 16,
own Impale 1, his melee 1. Wipes: icch28 A rogue took him 0:22, both healers
dead to Bone Slice by 0:29; icch9 C rogue 0:14, both healers dead by 0:34;
icch10 A rogue 0:17, disc priest dead 0:21, then Impaled and storm deaths;
icch24 C rogue 0:21, disc priest dead 0:21, then Impaled deaths; icch19 A
rogue 0:14 (no death), storm Coldflame on two at 1:05, Impaled; icch25 A
Impaled deaths, both healers by 2:41, tanks from 3:04; icch29 B disc priest
splashed 2:07, storm
and Impaled; icch6, icch27 C Impaled cascades; icch30 C Coldflame on Impaled
bots. Not clean kills: icch14 B 8 (rogue 0:18), icch26 B 7 (storm, bait
spikes), icch3 C 7 (Coldflame on Impaled), icch12 C 10 (bait spikes 15.7 s,
39.7 s).

**Picked first, a plan question:** 10H spikes. Impaled was on 121 of the
181 dead. Normal-phase bait spikes: 117, median 11.0 s, 96 over 8 s, 19 died
on the spike (10n 68, 5.0 s, none; 25h 299, 6.1 s, 3). Per bait spike only
the other ranged target it (`lm.spike` `far`, mostly 85-100% of the span);
every melee holds `boss`, 11-58 yd off (most 25-35). Spike health 113,400 at
10H against 39,060
at 10N; 25H has the same 113,400 with 19 damage dealers. The targeting rule
(`GetLmTarget`, `MarrowgarTargets.cpp:111` on HEAD: melee within 10 yd only)
works as written, so the lever is who takes a bait's spike: question in
State.

**Picked second, a bug:** the engage threat. The strategy means the tanks to
hold him; no damage dealer has a brake (`GetLmTarget` returned him whatever
its threat, `MarrowgarTargets.cpp:159`, `:193`; `docs/engine/pitfalls.md:723`).
icch28: rogue Icieaf's Tricks held on the main tank 0:01.7-0:07.7, Heroism at
0:05.2, Killing Spree 0:10.9; by 0:20 it had dealt 389k against the paladin
main tank's 44k and the DK off-tank's 33k (icch10 411k / 35k, icch9 262k /
31k); his target turned to it at 0:21.805, the first swing 0:22.018 took the
disc priest beside it from 100% (32,292), the holy paladin died 0:29.555. 25h
on `71b843665` shows none (more redirects at 25).

**Fix (bug):** threat brake for damage dealer bots, the
`docs/raids/README.md` pattern: `UpdateBrake` (`MarrowgarTargets.cpp`, run in
the tick) holds a bot at 90% of the top living tank's threat on him, frees it
under 80% (`lm.brake`); `GetLmTarget` then gives a spike if one is in reach,
else nothing (`lm.spike` `brake`); `icc lm brake stop` (`ACTION_RAID + 5.5`)
drops the swing, auto-repeat and current target on him, and Blade Flurry or
Sweeping Strikes (they carry its hits on a spike beside him onto him);
`icc lm brake` multiplier zeroes spells and melee at him, and area spells and
Killing Spree cast from or aimed within 20.25 yd of him;
`icc lm brake hold` blocks the generic pickers. Every difficulty: the threat
race is not heroic-only. Reader: `--brake` (spans, swings at a non-tank with
every tank alive), and `--slices` counts those swings apart; tests.
Marrowgar files and its reader only; no shared code.

**Next window should show:** 10h `--brake` with no swing at a non-tank while
both tanks live (39 on `42a171ef9`) and no healer dead before 0:40; brake
spans on the rogue in the first 30 s; 10n still 8+ clean per design; 25n and
25h still passing when next pulled.

**Previous fix (r5, warrior tanks take Defensive Stance first):** worked.
Every warrior main tank had it within 0.04 s at 25h (`71b843665`) and within
0.11 s at 10h and 10n (`42a171ef9`), no plain swing before it; no B main tank
died out of it at 25h (icch20's died in it to the first Bone Slice at 0:10;
before, 5 of 40 died at 0:06 out of it); 25h B 6 → 8
clean, A 10, C 9: the 25-man done rule is met.

## Round guide (video guide, baseline `f89dd28f9`)

**Read:** `_guides/text/lord-marrowgar.video.md` with the sheet's phase 1 and
Bone Storm maps, its review section and the boss's "Outside the guides"
lines; the older guides where it is silent. Baseline traces on `f89dd28f9`:
25H `631_162_…743`, `631_163_…752`; 25N `631_247_…187`, `631_255_…222`; 10H
`631_75_…290`, `631_87_…300`; node coverage on 255, 162 and 87.

**Tactics already as the guide says:** him tanked mid-room, unmoved, pulled
back after storms; both tanks sharing Bone Slice (our 5 yd split, not a
frontal cone); melee and casters under him; 6-8 baits at range, hunters
first; spikes killed at once, a healer's first; the storm stack with anchors
stepping off the cross; taunt back after the storm.

**Tactics changed** (all difficulties, one code path; Marrowgar files, its
reader and tests, plus the Marrowgar row of `ICCSeams.cpp`):

1. Storm cover rotation (`DealLmStormCover`, tick): each 6 s window of three
   ticks from the second tick (25: five, 10: three) dealt 1.5 s ahead to one
   holder, Divine Sacrifice, Divine Hymn, Tranquility, Aura Mastery (only on
   a paladin holding Frost Resistance Aura), each once a storm, the late
   windows first when fewer are ready. Replaces the shared threshold deal,
   which dealt nothing in any baseline storm.
2. Personal saves in a storm window for non-tank bots
   (`GetRaidPersonalDefensive`, `icc lm storm defensive`, `icc.personal`).
3. Hunters soak: the bait slot order puts the first two baits (hunters) on
   the ring slots nearest the 60 and 300 anchors (baseline 0 of 2).
4. Anchor hunters cast Deterrence as he comes within 10 yd and face him
   (`icc lm anchor deterrence`).
5. Frost Resistance Aura while a non-tank bot paladin lives (ICC hook
   `resistSchools`; baseline 0 ticks under it, 0-30% resisted).
6. Heroism from 5 s with the main tank within 3 yd of its spot, else 15 s
   (hook `burstWindow`; baseline 3.4-6.2 s, main tank 10-31 yd off).
7. Review: a healer paladin bot casts Avenging Wrath as the storm aura
   lands (`icc lm storm wrath`), the guide's healer cooldown the rotation
   lacked (no healer paladin cast it in the six baseline pulls).

**Answers replaced:** none. No decision set storm covers, soaks, Deterrence,
Heroism, healer cooldowns or a resistance aura; 28, 49, 50 and 61 stand.

**Dead code removed:** Marrowgar's `GetRaidCover` call (its Anti-Magic Zone
filter with it) and the lead-in-only cover hold (`RaidHitLeadIn`), both
replaced by the rotation; `lm.cover` replaces its `icc.cover` deals (the
reader reads both). Coverage: `icc lm storm cover` never fired (that deal),
`icc lm tank stance` never (warrior tanks already in stance: a real
mechanic, kept), `icc lm brake` none in 162 (fires elsewhere, kept).

**Baseline `--guide`** (162, 163 / 247, 255 / 75, 87): heroism FAIL in all
six; slice shared and slice clear PASS; stack inside FAIL 163 (2 ticks), 75
(8), 87 (4); baits PASS; frost aura FAIL all (0 ticks under it); spikes PASS
but 87 (10.1 s); healer spikes PASS; hunter soaks FAIL all (0 of 2); storm
covers FAIL all (none); deterrence n/a (no hunter soak); storm wrath FAIL
162, 247 (0 of 2), 87 (0 of 3), n/a without a healer paladin; personal
saves n/a at 25, FAIL 0 of 2 cast at 10H; back on spot FAIL 247 (8.7 yd),
255 (8.2).

**Next window's `--guide` should show:** heroism PASS; frost aura PASS with
resisted up about 10 points; hunter soaks PASS (2 of 2 at 25, 1 at 10);
deterrence PASS, at most one tick landing under it; storm covers cast in
every storm with no gap over 2 s from the first cast; storm wrath PASS
where a healer paladin plays; personal saves PASS
where anyone drops under 25%; the rest no worse, and no new deaths in storms
or on the anchors.

## Round 8 (build `f094c7a60`, decision 131)

**Read:** reports `w145-lord-marrowgar-25n-job21.md` and `-25h-job22.md`
(30/30 valid each), `--guide` on all 60 traces, `--covers` on icch19; scratch
reads of inner Coldflame ticks with `lm.dodge` and Killing Spree casts, tank
taunt casts with his snapshot target, the engage victim timeline in B, the
main tank's closest pass after a pull, bots under 25% in storms, and
Deterrence per anchor with cooldown and Impaled.

**Deaths:** 25N Bone Slice 23 in 5 pulls (iccn23 8 and iccn8 7 dead, both B),
his melee 3 at 0:06; 25H Bone Slice 44 in 8 (icch8 B wiped, 32 dead after
the main tank died at 0:11), Coldflame 7, Bone Storm 6, his melee 5 at 0:07,
Impaled 4.

**Previous fix (guide) verdict**, per composition at 25N/25H: heroism, hunter
soaks and storm wrath PASS in all 60 (were FAIL); frost aura PASS 56, FAIL
at 81-89% in icch24 (C), icch19, icch7 (A), icch26 (B); Deterrence cast in
most soak storms but FAIL 19 (4 / 15); covers cast every storm but FAIL 16
(3 / 13); personal saves FAIL 19 at 25H, 0 offered. Worked but for
Deterrence, covers and personal saves, below.

**Picked, worst first:**

1. Stack inside (31; 7 / 24). Root cause: Killing Spree's teleport (57840,
   TARGET_DEST_TARGET_BACK) puts the rogue 6.5 yd behind him, inside a line's
   first patch (10.1 yd out, 4.5 yd reach). Then the dodge's `MoveTo` came
   back as a duplicate for 5 s: `WalkTo` stamped `walkIssuedMs` on every
   refused retry, so the 500 ms stall clear never ran (Icifag issued 99333,
   refused 99662-104137, moved 104448). 86 of the 107 ticks were `locked`.
   Fix: `icc lm killing spree hold` while live (the brake multiplier's
   Killing Spree clause dropped); `WalkTo` stamps only an issued move
   (`MarrowgarActions.cpp`).
2. Back on spot (22; 14 / 8). (a) Engage: an off-tank taunt at 0.6-2.4 s in
   every pull, 74 of 109 off-tank taunts with him on the main tank; in B the
   warrior's one Taunt was spent and he walked east after the bear (iccn2, 8,
   11, 17, 20, 23, 26; icch5, 8, 17, 20, 26, 29). Fix: `icc lm off-tank
   taunts` (`Family::Taunt`, off-tank duty, main tank alive and not it).
   (b) The walk back from the pull point passed within 3 yd of him in 57 of
   76 phases and he backed off west: iccn25 3.4 → 11.6 yd off, ending at
   x −413.0 as the 11.5 yd back-off predicts; 9 of 14 post-pull misses.
   Fix: `RoundHim` (`MarrowgarStands.cpp`), the pull walk included.
3. Personal saves (19 at 25H). 62 of 68 lows were Impaled or had him within
   13 yd; the fixed 28 yd tick predicted about a quarter of the near damage.
   Fix: `GetLmStormHit` per bot, distance to his path. Review: 31 of the 68
   lows were on a spike, and Impaled is a stun (`SPELL_AURA_MOD_STUN`;
   `CanCastSpell` refuses under `UNIT_STATE_LOST_CONTROL`), so they can cast
   no save: the hit's Impaled term (it could only offer a healthstone that
   fails) is dropped, and `--guide` counts a bot low only off a spike.
   Regraded on `f094c7a60`: personal saves FAIL 12, all 25H.
4. Deterrence (19) and covers (16): reader rules. Deterrence: a hunter he
   reached late in storm N is reached early in N+1 inside the 90 s cooldown
   (459, 476, 496, 495), and the six left after that were all Impaled hunters.
   Covers: all 13 at 25H were the third storm cut by the kill with nothing
   cast (late-first deal starts at +18.5 s); iccn11 and iccn23 had nothing
   ready; iccn8 cut by the kill. Regraded on `f094c7a60`: Deterrence 0 FAIL,
   covers 1 (icch19).

Not fixed: slice clear (follows item 2), frost aura range, icch19's skipped
window, the 0:06 melee deaths (expected to drop with the taunt hold).

**Shared code touched:** none.

**Next window should show:** stack inside PASS in all but spike-pinned
pulls, no `locked` after a Killing Spree (none cast while live); back on
spot under 8 yd in at least 55 of 60, `round` spans on every walk back; no
off-tank taunt while the main tank lives; personal saves offered and cast by
75% of the bots low off a spike; Deterrence and covers PASS; fewer B deaths at 0:06; pulls
still open as Bone Slice resumes no more than on `f094c7a60` (`--recentre`).

## Round 9 (build `f6aff54e5`, decision 145)

**Read:** reports `w147-lord-marrowgar-25n-job21.md` and `-25h-job22.md`
(39 valid: 28 at 25n, 11 at 25h; 21 cut by the instance reset left out),
`--guide`, `--brake` and `--recentre` on all 39, `--covers` and `--slices`
on single pulls; scratch reads of his victim per snapshot in the first 15 s,
threat per tank, Consecration and Death and Decay casts against `lm.brake`
notes, the main tank's dodges after a pull, storm lows with `lm.personal`
picks, and out-of-aura Coldflame ticks with Impaled spans.

**Deaths:** 25N Bone Slice 31 in 4 pulls (iccn17 B wiped, 29 dead from
0:09), his melee 6 in 3 (iccn2 0:08, iccn23 0:06, 4 in iccn17's wipe),
Impale 1; 25H Bone Slice 31 in 5 (icch8 B wiped, main tank dead at 0:11),
Impaled 3, his melee 2 at 0:07, Bone Storm 2, Coldflame 1.

**Previous fix (r8) verdict**, per composition 25N A/B/C, 25H A/B/C: stack
inside 2 (0/0/1, 0/0/1), worked; no off-tank taunt while the main tank
lived, worked; back on spot 11 (1/3/2, 0/5/0), none from the walk back after
a pull, worked; personal saves 4 (0/1/0, 0/3/0), worked in part; Deterrence
0 and covers 3 FAIL, reader rules held. Early melee deaths not fewer (4 in
39 against 8 in 60): item 1 below.

**Picked, worst first:**

1. Engage threat (back on spot 8, slice clear 4, slice shared 1, both wipes).
   He took a damage dealer at 4.3-7.0 s in 13 pulls (25N 1/7/0, 25H 0/4/1),
   each one that had laid Consecration or Death and Decay at 2.5-3.6 s:
   iccn17 Icnran Consecration 2.6 s, `lm.brake` 1 at 4.9 s, his victim at
   6.7 s; icch8 Ichiam Death and Decay 3.1 s, brake 4.3 s, victim 4.7 s.
   The brake stops casts, not the ground aura's ticks. And it measured the
   top tank: in B the bear off-tank led the walking warrior (iccn8 at 4.0 s,
   7,619 to 5,121 damage dealt, read as threat), so 90% of the bear passed 110% of the main tank, his
   victim (`ReselectVictim`, melee range). Ground spells from 5 s on never
   took him (iccn14 5.1 and 8.4 s, icch2 8.0 s). Fix: `UpdateBrake` measures
   his victim while it is a living tank (`MarrowgarTargets.cpp`);
   `IsLmOpening` and `IccLmBrakeMultiplier::LeavesGroundArea` hold spells
   with `SPELL_EFFECT_PERSISTENT_AREA_AURA` (Consecration 48819, Death and
   Decay 49938) cast from or aimed within 20.25 yd of him until Bone Slice
   opens in the first normal phase (`MarrowgarMultipliers.cpp`).
   Review: the damage dealer taken was in all 13 the target of a rogue's
   generic Tricks of the Trade (cast ~0.5 s, buff 1.3-1.7 s, 6 s redirect),
   picked because the walking main tank was past its 20 yd (iccn8: both
   rogues on Icniaw at 0.52 s); the 16 pulls with no Tricks on a melee had
   ground spells at 2.2-3.3 s and no takeover. The redirected threat is
   invisible to the brake. Fix: `icc lm tricks hold` blocks the generic
   "tricks of the trade" while its pick is not a tank (`IsLmTricksOffTank`,
   `MarrowgarTargets.cpp`); `--brake` lists Tricks on a non-tank (iccn8:
   4, the later three braked 6.9-13.0 s in the pull). The ground hold stays: B's two
   Tricks targets with none by 5 s were not taken (iccn14, icch2).
2. Post-pull chase (back on spot 2, 25N C: iccn24 1:21, iccn21 2:55). The
   pull ended with him standing 19.9-20.6 yd from the main tank at the pull
   point (-383.37, 2211.29); a Coldflame dodge to (-380.54, 2214.12) took it
   past his 22.25 yd leash, he walked after it, then followed its `round`
   walk north to y 2233, 22 yd off his spot as Bone Slice resumed. Fix: his
   victim's dodge on a tank stand, while he stands, first takes a spot within
   `LM_CHASE_HOLD` 21.25 yd of him (`FindLmDodgeSpot` leash,
   `MarrowgarColdflame.cpp`, `MarrowgarActions.cpp`), else any spot.
3. Decision 145: `DealWindow` deals at most one of Divine Hymn and
   Tranquility a storm (`StormCover::eightMinute`, `MarrowgarDefensives.cpp`).
   icch9's first storm cast both (+13.6 s, +18.5 s).
4. Reader: frost aura counts ticks off a spike only, as stack inside does.
   icch9's 6 and icch2's 7 free ticks were all on Impaled hunters at the 300
   anchor, 46-50 yd from the holder. Regraded: FAIL 3 → 2 (icch9 and icch2
   pass, icch3 now fails at 7 of 8: its one free tick was a bait 44 yd off).

Not fixed: icch2's late engage walk; slice clear after a storm (item 2 of
State); personal saves in icch20 and icch23 (question); icch9's second
storm, two covers for five windows.

**Shared code touched:** none. The shared threat brake pattern in
`docs/raids/README.md` still reads "against the top tank".

**Next window should show:** no damage dealer as his victim in the first
15 s, no Tricks of the Trade on a non-tank (`--brake`), no Consecration or Death and Decay from one before 10 s; back on spot,
slice clear and slice shared PASS in B; no 0:06-0:08 melee deaths; no chase
after a main tank dodge (`--recentre` under 8 yd as Bone Slice resumes); no
storm with both Divine Hymn and Tranquility (`--covers`); stack inside,
Deterrence, heroism, soaks and wrath still PASS; kills no slower (25N
3:01-3:15, 25H 3:55-4:33 on `f6aff54e5`).

## Round 10 (build `2ecfc013c`, decision 135)

**Read:** reports `w148b-lord-marrowgar-25n-job5.md` and `-25h-job6.md` (60
valid, 30 each); `--guide`, `--slices`, `--brake`, `--recentre`, `--covers`
and `--stance` on all 60; scratch reads of his victim and both tanks' tracks
in the first 12 s, the main tank's `lm.stand`/`lm.walk` on the engage, the
tanks' gap at each Bone Slice opening, every lone swing by its time since
Bone Slice resumed, non-tanks hit beside a tank, stack inside and frost aura
ticks, icch9's soaks, and melee Berserk uptime at 25n.

**Deaths:** 25N Bone Slice 4 in 2 pulls (iccn15 two ranged at 0:29 and 1:32;
iccn26 a healer at 3:08 and the main tank alone at 3:12). 25H Bone Slice 82 in
7 (wipes icch2 B 32, icch13 A 33, icch20 B 31; icch19 A 5 at 3:08-3:11),
Bone Storm 13 in 6, Impaled 8 in 3, Coldflame 7 in 5, his melee 1.

**Berserking (decision 135):** at 25n every melee bot but the death knights
carries Berserk (59620) again, 190 of 190: combat 55.0%, assassination
48.3%, arms 47.0%, retribution 44.6%, enhancement 52.1% (Berserking, not
Black Magic), feral 29.6% (33.2% on window 144's build); death knights'
Unholy Strength 59.3% frost, 66.4% unholy. 25N kills 2:52-3:19, median 3:05
(3:08 on `f6aff54e5`).

**Previous fix (r9) verdict**, 25N A/B/C, 25H A/B/C: Tricks of the Trade on a
non-tank 0 of 60 (13 engages of 39 before); swings at a non-tank with every
tank alive 0; no damage dealer Consecration or Death and Decay before 10.0 s
(six at 10.0-10.4 s); no melee death at 0:06-0:08 (4 pulls before); back on
spot 0/0/1, 2/2/0, 5 of 60 (11 of 39), none an engage takeover or a chase
after a dodge; no storm cast both Divine Hymn and Tranquility. Worked. 25H
clean 9/8/10.

**Picked:** lone Bone Slice as it resumes (both tanks share every swing).
The reader's new resume offset counts 50 swings at a tank with the other tank
past 5 yd in Bone Slice's first 4 s, in 31 of 60 pulls (5/7/3, 4/6/6); 12
were the first swing at 10.0 s, 9 of them B (icch8 95k and icch20 83k killed
the warrior; icch5, icch11, icch14 and icch23 took 58-69k). The off-tank's
stand sat 2 yd beside the main tank's live position (`DesiredStand`,
`MarrowgarStands.cpp`), relatched past 2 yd, so it chased a walking main
tank: icch23's bear trailed 8-10 yd from 4.5 s to 10.0 s, every other `icc lm
move to stand` a `wait`. The engage walk ends on the pull point; the B
warrior parks there at 9.6-10.4 s, so the trail is still open as Bone Slice
opens. After a 180 storm the main tank walks 35 yd east and round him back,
the off-tank 5-14 yd behind (iccn28 1:25-1:29, iccn15 1:32-1:35).

Fix (bug, Marrowgar only): before Bone Slice resumes in a normal phase, an
off-tank stands beside the main tank's held stand (`tank`, `pull` or `round`
spot) while the main tank walks to it and that spot is clear of Coldflame
(`OffTankBeside`); else beside the main tank, as before. A human main tank
holds no stand, so its off-tank follows it. Not after Bone Slice resumes: a
`round` stand runs 7 yd ahead of the main tank. Reader: `--slices` prints
each lone swing's seconds since Bone Slice resumed and counts those in its
first 4 s, with tests.

Not fixed (root causes in State items 2-10): icch13's stuck main tank needs
a navprobe; icch2's main tank died to shared swings; inner bots crossing
tanks that Coldflame held east of him; stack inside on standless walkers;
frost aura range after storms; icch9's Impaled soak; personal saves offered
and uncast, unread.

**Shared code touched:** none.

**Next window should show:** `--slices` "in Bone Slice's first 4 s" about
35 (50 in 31 pulls on `2ecfc013c`, 15 with the main tank parked as it
resumed); the 10 s swing shared in every pull whose main tank parks by then
and no main tank dead at 0:10; fewer slice shared and slice clear FAILs;
back on spot, heroism, soaks, wrath, Deterrence and Tricks still as on
`2ecfc013c`; kills no slower (25N median 3:05, 25H 4:06).

## Round 11 (build `5d8570dba`, decisions 150, 151)

**Read:** reports `w149-lord-marrowgar-25n-job21.md` and `-25h-job22.md` (60
valid, 30 each); `--guide`, `--slices`, `--recentre`, `--covers` and
`--brake` on all 60; scratch reads of the main tank's `lm.stand`, `lm.walk`
and `move` rows in every phase opening on a `round` stand (here and on
`2ecfc013c`), where each storm ended and where the tanks dodged, and every
bot under 25% in a storm with its casts from the storm's start.

**Deaths:** 25N Bone Slice 1 (iccn8 B, its main tank alone at 3:02). 25H
Bone Slice 44 in 11 pulls (icch29 B 9, icch23 B 10, icch13 A 7, icch16 A 5,
icch2 B 4), Coldflame 10 in 6 (icch16 5), Impaled 7 in 3 (icch13 5), Bone
Storm 6 in 4 (icch16 3). Wipes: icch13 A at 52%, icch29 B at 17%.

**Stop rules:** not polished (25h `--guide` FAILs, 8/8/10 clean). Not stuck.
This is the third pick of a Coldflame-held recentre (r3, r4): if `stood`
still shows it next window, call stuck.

**Previous fix (r10) verdict**, 25N A/B/C, 25H A/B/C: pulls with a lone swing
in Bone Slice's first 4 s 5/7/3, 4/6/6 → 4/3/1, 3/3/4 (swings 50 → 20); the
10 s swing lone 12 → 1 (icch26 B, warrior dead at 0:11, off-tank 11.7 yd
off); slice shared 0/0/1, 1/2/0 → 0/0/0, 2/0/0; slice clear 8 → 8. Worked
in part. Back on spot 5 → 10 is not r10's: 10 phases opened on a `round`
stand on `2ecfc013c` too, 5 standing 5-14 s (icch2 and icch13 wiped there).

**Decision 151:** `--covers` shows Aura Mastery dealt and cast in 30 of 60
25n storms and 41 of 86 25h; no hook.

**Decision 150:** `--guide` personal saves now count the bot's own saves
(`own_saves`: an untriggered cast on itself of a class save or healthstone)
from 3 s before the storm to 2 s after it fell low. 13 FAILs → 8 (0/0/0,
3/4/1); the rest mostly storms that offered nothing (State item 4).

**Picked:** the 25h `round` walk standing still after a storm (State items
2, 3 and 9; 6 pulls, 4 of them wipes or 10+ dead). 10 phases opened on a
`round` stand, all 25h (25n none); in 7 (6 pulls) the main tank stood 5.8-9.5
s before Bone Slice resumed, 51 s; 78 s over every 25h phase (25n worst
2.9 s). In icch2,
icch16, icch29, icch23 and icch4 he was 13-27 yd off his spot as it resumed.
Root cause (bug): a storm ending on the 180 anchor leaves the tanks dodged
`tight` 8 yd west of him at (−426.0, 2211) (icch2, icch29, icch23, icch20),
the east side under an earlier cross at (−406.2, 2211). `RoundHim`'s only
point, 30° round at 13.5 yd, falls at x ≈ −429.7: past the floor's edge
(x −427) and 3.5 yd from the cross's 135° and 225° rays, whose 8 s heroic
patches cover it. `TankWalk`'s short point clamps to the tank itself: its
`move` rows read `there` again and again at (−427.0, 2211.3) in icch23 and
(−426.9, 2212.0) in icch29 until the patches expire. icch4 1:20 stalls the
same way with him at (−418, 2232.6) after a dodge north.

**Fix** (Marrowgar only, `RoundHim` in `MarrowgarStands.cpp`): each step
tries 30°, 60° and 90° (13.5, 15.1 and 18.4 yd, inside his 21.25 yd chase
hold) and takes the first whose point is within 1 yd of
`ValidateFloorPoint` and 6 yd clear of Coldflame; else the first on the
floor; else the old 30° point. Runs at every size and difficulty: a normal
3 s patch or an on-floor point simply keeps the 30° step. Reader:
`--recentre` adds `stood`, a main tank on a `round` stand, walk not `none`,
moving under 0.3 yd between samples up to 1 s apart, until Bone Slice
resumes; `--guide` personal saves count unoffered own saves. Tests for both.

Not fixed: icch13's overshoot (one pull); item 1's walk back (question);
the personal save prediction near his charges (item 4); stack inside, frost
aura and Deterrence (2-3 pulls each).

**Shared code touched:** none.

**Review:** icch29's tanks also dropped off the floor's west edge at 3:01
(State item 9); the 60° and 90° steps head in from that edge, the 30° one
still runs along it. A 60° or 90° step leads the off-tank 14-22 yd ahead of
the main tank (30°: 7 yd), so a round walk still taking one as Bone Slice
resumes can leave the main tank alone; and from 11.5 yd a 90° step dips to
9.8 yd of him, so he may back off.

**Next window should show:** `--recentre` `stood` with no 25h phase at 5 s
or more (7 phases in 6 pulls, 51 s on `5d8570dba`) and 25n no worse
than 2.9 s; back on spot under 10 and slice clear under 8 FAILs, no 25h wipe
from a stalled round walk; lone swings in Bone Slice's first 4 s at most 20;
personal saves at most 8; heroism, soaks, covers, wrath and Tricks as on
`5d8570dba`; kills no slower (25N median 3:06, 25H 4:16).

## Round 12 (build `852104884`, decision 176)

**Read:** reports `w150-lord-marrowgar-25n-job21.md` and `-25h-job22.md` (60
valid, 30 each); `--guide`, `--slices` and `--recentre` on all 60; scratch
reads of every lone swing in Bone Slice's first 4 s (his offset from his
spot, the main tank's `lm.stand`/`lm.walk` and both tanks' gap from 3 s
before it resumed), every non-tank hit beside a tank (its duty, stand,
spike rule and track), the B engages' tank and boss tracks (icch20, icch8),
and icch23's post-storm pull.

**Deaths:** 25N Bone Slice 1 (iccn29 B, its main tank alone at 3:03, the
bear 6.5 yd off). 25H Bone Slice 41 in 9 pulls (icch26 B wipe at 23%: 28;
icch27 C 3 and icch28 A 2 ranged and icch1 A 2 melee splashed beside a
walking main tank; main tanks at 3:03-3:09 in icch20 B and icch7 A alone,
icch8 B with the bear 2.0 yd off; icch10 A and icch9 C a ranged walking past
a parked main tank), Coldflame 3 in 2 (icch26, icch21), Bone Storm 2 in 2
(icch9, icch7).

**Stop rules:** not polished: `--guide` FAILs in 19 pulls (25n 3, 25h 16).
Not stuck; see the stuck watch in State.

**Previous fix (r11 + `2f7785951`) verdict:** `--recentre` `stood` at 25h:
phases of 5 s or more 7 in 6 pulls (51 s) → 0, worst 4.5 s (icch27 C 2:57),
then icch7 A 1.8 s; 25n worst 0.3 s (2.9 s before). Back on spot 1/0/1,
3/4/1 → 0/0/0, 1/5/1, none a stalled `round` walk. No bot fell off the
west edge. Slice clear 8 → 6, personal saves 8 → 3. Worked. Lone swings in
Bone Slice's first 4 s rose 20 in 18 pulls → 39 in 26 (25n 8 → 16 pulls);
one build, not called a regression.

**Picked:** lone Bone Slice as it resumes (State item 1), with decision 176.
Of 39 lone swings in its first 4 s, 36 found him within 8 yd of his spot;
23 hit a main tank still walking to its stand, 13 one that had just parked
(12 of them walking 2 s before), the off-tank 5-15 yd behind. Root cause
(the strategy as built): from the moment Bone Slice resumes the off-tank
follows the main tank's live position, relatched every 2 yd
(`OffTankBeside`, `MarrowgarStands.cpp`), while the main tank walks on at
full speed. iccn23 B 3:05: 2 s before, the main tank on `round` with the
bear 2.3 yd off; it then walked 24 yd round him to the tank spot and the
bear fell 3.0 → 7.6 yd behind, three swings of 37-59k. iccn8 B 1:30: from
3 s before the bear trailed the walking main tank by 8-9 yd, bound for its
spot beside the main tank's `round` point ahead; the main tank, still
walking at the +0.4 s swing, parked at +1.1 s. Before it resumes the
off-tank leads to the main tank's stand (r10), which in iccn8 kept it
chasing a point ahead of the main tank while both walked round.

**Fix** (decision 176, Marrowgar only): from 2 s before Bone Slice resumes,
with him within 8 yd of his spot, the off-tank stands beside the main tank's
live position (`WalkBackTogether`), and the main tank's stand walk stops
(`lm.walk` `wait`, `StopMoving` with the last move cleared, a dodge in
flight excepted) while the nearest living off-tank off a spike is over 4 yd
off, and walks on once it is within 3 yd or parked on its stand
(`WaitsForOffTank`). Checked throughout the phase, not once: iccn23's bear
was beside at −2 s and fell behind on the walk. A human off-tank counts by
spec. Runs at every size and difficulty. Reader: `--slices` names each lone
swing's victim's `lm.walk` and counts those in Bone Slice's first 4 s with
him within 8 yd of his spot; `--recentre` adds `waited` per phase and
leaves a `wait` out of `stood`. Tests for both.

Not fixed: the B engage (open question); icch23's pull dragging him along
the walk (one pull); slice clear's walkers, stack inside and frost aura (not
root-caused this round); personal saves (storms that offered none).

**Shared code touched:** none.

**Next window should show:** `--slices` lone swings in Bone Slice's first 4
s with him within 8 yd of his spot near 0 (36 in 25 pulls on `852104884`)
and slice shared passing everywhere; `--recentre` `waited` mostly 1-4 s a
phase, back on spot no worse than 7 FAILs and `stood` still under 5 s;
slice clear no worse than 6; heroism, soaks, covers, wrath, Deterrence and
Tricks as on `852104884`; kills no slower (25N median 3:05, 25H 4:10).

## Round 13 (build `347e9b710`, decisions 183, 184)

**Read:** reports `w151-lord-marrowgar-25n-job21.md` and `-25h-job22.md` (60
valid, 30 each); `--guide`, `--slices` and `--recentre` on all 60; scratch
reads of every main tank `wait` span against Bone Slice resuming (cut at
death), the tank and boss tracks of each `back on spot` FAIL (icch20, icch26,
icch29, iccn7, iccn26) and of the A and B engages (icch1, icch29), every
non-tank hit beside a tank, every `stack inside` tick, every bot low in a
storm off a spike; `postmortem.py` on the icch8 wipe.

**Deaths:** 25N Bone Slice 1 (iccn26 B, the main tank alone at 3:05 after a
post-storm pull left him 17.3 yd off, the bear 11.5 yd behind). 25H Bone
Slice 63: icch8 B wipe 28 (main tank dead to shared swings at 0:31, 37-39k a
swing from 53%, the bear 2.0 yd off; rezzed, dead the same way at 1:55),
icch20 B wipe 27 (phase 3: him 14.4 yd off after the pull, the bear held by
Coldflame 10-16 yd behind; the parked main tank took 70k alone at 3:08.9),
icch7 A 6, icch26 B 1, icch22 A 1. Bone Storm 8 in 6, Impaled 5 in 4,
Coldflame 3 in 3.

**Stop rules:** not polished: `--guide` FAILs in 23 pulls (25n 6, 25h 17).
Stuck: lone Bone Slice as it resumes (State); not picked.

**Previous fix (r12, decision 176) verdict:** lone swings in Bone Slice's
first 4 s with him within 8 yd of his spot 36 in 25 pulls → 9 in 8 (pulls
25N A/B/C 1/0/2, 25H 1/2/2); all lone swings in its first 4 s 39 in 26 → 15
in 11. Worked in part. 7 of the 9 hit a main tank on `wait` for an off-tank
5-27 yd off, left behind on the post-storm pull by Coldflame (`held` or
`short`; icch22's 39.8 yd at −2 s); icch9's main tank was parked, the bear
9.1 yd off. Back on spot 7 → 9 (25n 0 → 4, all post-storm, none a stalled
walk), slice clear 6 → 6.

**Decision 184:** keep the wait through the normal phase. Wait spans starting
after Bone Slice resumed: 65.5 s in 60 pulls, 46.0 s of them starting in its
first 4 s, where the 36 → 9 came from; the other 19.5 s are 53 stop-and-go
spans of 0.1-0.6 s on walks begun earlier, with 4 lone and 3 shared swings
and no Coldflame tick on the waiting main tank. Cutting it to end as Bone
Slice resumes drops the part that works. The harm found is another (picked
2). icch8's `waited` 72.0 s was a dead main tank's last `wait` running on:
5.7 s with the reader fix.

**Picked 1, decision 183 (engage spot):** he walks 15-26 yd toward the door
in every engage and follows the main tank's pull back; in B he was still off
as Bone Slice opened in icch20 (15.2 yd, a Bone Spike Graveyard cast rooting
him at 9 yd until 14 s) and icch26 (9.7 yd, on his spot 0.5 s later).
`PullFits` (`MarrowgarStands.cpp`) bars any pull from 5 s before Bone Slice
resumes, so an engage leaving him settled off his spot (icch5's Dazed chase
14 yd past it, earlier) stays so until the first storm. **Fix:** the engage's
phase (`sliceWindow` 1) is exempt from that cutoff: the main tank pulls him
back whenever he settles over 8 yd off, up to three pulls, every difficulty;
no door wait.

**Picked 2, slice clear (bug):** of 12 non-tank hits beside a tank outside
the icch8 wipe, 7 were beside a main tank on `wait`. icch7 A 3:01-3:06: the
post-storm pull from 180 left the main tank on its pull point by the storm
stack, healers by heroic spikes around it (Ichhao Impaled 0.8 yd off); it
waited for the bear, `held` by Coldflame 4.2-4.5 yd off from 3:02 to 3:04.5,
so the wait never ended; swings at +0.1 s (as it began), +2.6 s (in it)
and +3.9 s (on the stop-and-go walk after) killed 3, 2 and 1 healers and
ranged. icch26's main tank waited on a `held` bear 3:02.3-3:03.2 too.
Root cause (`WaitsForOffTank`, `MarrowgarStands.cpp`): the wait ends on
distance or the off-tank parked, never on an off-tank that cannot come.
**Fix:** the main tank walks on while the nearest off-tank's walk to its
stand is `held`, by the search its own walk runs (`FindTankWalk`, split out
of `TankWalk`); review: a real-player off-tank, which holds no stand, by
the same search toward the main tank. icch26's hit at 3:04.4 and icch22's
at 1:33.3 came with the bear `short`, still coming: not changed.

**Reader:** `--recentre` ends each tank's `lm.walk` span at its death and
adds `off`, his time over 8 yd off his spot from Bone Slice resuming to the
phase's end, with a total line. Tests for both.

**Not fixed:** back on spot after a storm (question 2: a pull after the
cutoff); personal saves (the known gap); stack inside (bots walking in before
their stand latches, or flung by a charge); lone swings (stuck); Deterrence
in icch9.

**Shared code touched:** none.

**Next window should show:** `--recentre` with no engage phase `off` over a
few seconds and any engage pull after +10 s ending with him within 8 yd; no
main tank `wait` while the off-tank is `held`, and non-tank hits beside a
waiting main tank under 7; lone swings in Bone Slice's first 4 s with him
on his spot no worse than 9; back on spot no worse than 9;
heroism, soaks, covers and wrath as on `347e9b710`; kills no slower (25N
median 3:05, 25H 4:04).

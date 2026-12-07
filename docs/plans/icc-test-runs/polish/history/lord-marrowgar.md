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

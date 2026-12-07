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

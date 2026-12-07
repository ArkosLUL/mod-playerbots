# Polish log: Lord Marrowgar (25N, 25H)

Trace slug `lord-marrowgar`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-marrowgar`: dropped inside his door at (-358, 2211, 42.3); DC engages him
on the main tank; his room's trash despawned; the ICC zone buff is off. Comps:
25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/lord_marrowgar.py` (sections in its docstring;
`--summary` prints `--slices`), tests in
`tools/botobs/tests/test_lord_marrowgar.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lord-marrowgar.md`. Older rounds:
`history/lord-marrowgar.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. **Done call:** 25n meets
it on `98994c87b` (clean A 10, B 10, C 10), as on `0f8518b8e`, `fbd076c73` and
`e01f91cf8`; 25h on `98994c87b` is short on B only (A 9, B 7, C 9): work on
25h B, and no change may cost 25n or 25h A and C. 10n waits for 25h.

**Fight model** (`98994c87b`):

- Normal phase, then Bone Storm (cast at 45-50 s, then every 90-95 s; 30 s at
  25). Bone Slice is every swing from 10 s after the engage and 10 s after
  each storm: up to 3 targets within 5 yd (centre to centre) of his victim,
  damage split over all of them, avoided ones included. A tank alone takes
  60-94k at 25h, over its 54-61k health: one swing kills it. Two tanks split
  it, about 30-40k each a swing every 1.25 s.
- Chase: he stands while his victim is within 22.25 yd; past it he walks after
  it until it stands still; a victim within 10.9 yd makes him back off to 11.5
  yd. A walking main tank drags him, and the inner group after him, through
  Bone Slice, and the off-tank trails it.
- Storms end with him on an anchor: 180 (-418, 2211), 16.6 yd off his spot
  west of the tank spot, or 60/300, 45 yd off. From 180 the recentre pull walks
  east 35 yd to (-383.4, 2211.3), onto the storm stack, where the Coldflame
  lines aimed at the raid run along it (at 25h a patch lasts 8 s), then back
  west 32 yd past him and through the inner group to the tank spot. From
  60/300 it walks west, clear of the raid.
- 25h: a pull still open at Bone Slice gets the walk-back sliced: raiders
  beside the tank die, the off-tank trails and the main tank dies alone; once
  a tank dies the swings go to damage dealers and kill 2-3 a swing. Stacked
  tanks also die to the shared swings when healing falls behind.
- 25n: patches last 3 s; tanks survive the shared swings.

**Compositions on `98994c87b`** (10 pulls each):

| | 25n | 25h |
|---|---|---|
| A | 10 clean | 9 clean, kill with 8 (icch7) |
| B | 10 clean | 7 clean, wipes icch17, icch20, icch26 |
| C | 10 clean | 9 clean, wipe icch24 |

**Open failures**, ranked by 25h deaths:

1. Recentre from the 180 anchor held by Coldflame: 18 of 50 post-storm pulls
   open at Bone Slice, held 135 s in all; the 19 phases from 180 took 39 of
   52 deaths in a phase's first 25 s (60/300: 32 phases, 3), wipes icch17,
   icch24. r4 fix below.
2. Stacked tanks die to the shared swings when healing falls behind: 6 of 10
   first tank deaths, wipe icch26 (B: bear took 91k in 6.4 s, 12k healing on
   it). Next lever a fifth healer, which decision 8 allows only once the four
   perform.
3. Engage: a Ritual of Souls channel past the engage (icch20's off-tank 13 s,
   wipe; r4 fix for tanks); he follows the main tank onto the tank spot and
   backs off it (icch7 0:16, two melee).
4. Threat after a tank dies: non-tank swings 49 killed 83. Candidate: a
   threat brake for damage dealers (Festergut, Deathwhisper precedent).
5. Inner splash beside a tank: 28 hit (27 killed), mostly inner bots walking
   to their stand past a tank still pulling.
6. Minor at 25h: Impaled 6, his melee 5, Bone Storm 5, Coldflame 4.

**Fixes in place:**

- r1: tanks target only him; the off-tank's stand follows the main tank.
  Worked: 25h farther 191 → 70 (35 on `98994c87b`).
- r2: post-storm pull decided as the storm ends, not from 5 s before Bone
  Slice; tank stands keep no reach. Worked: late starts 22 → 0.
- r3: tank stands walk through Coldflame to the clear point nearest the
  stand. Worked in part: open post-storm pulls 34/62 → 18/50, swings in one
  85 → 15; held remained.
- r3 (decision 28): a spike holding a healer goes first. Worked: 25h healers
  Impaled median 2.6 → 1.7 s, over 4 s 28 → 15, Impaled deaths 15 → 6.
- r4: clear point searched over the stand's half facing the tank; a pull ends
  with him settled within 8 yd; a tank stand walk breaks a pinning cast.
  Verdict due next window.

**Rejected:** a third tank in the Bone Slice stack (user: two tanks for every
ICC boss). Inner bots crossing Coldflame into him after a storm (r4 draft):
lines aimed at the baits still run along the 180 pull walk, and it does not
shorten the pull.

**User answers in force:** two tanks at 10 and 25, no lane proposes a third;
four healers at 25 unless a fifth is shown necessary, the four made to
perform first; the loop runs without asking; a spike holding a healer goes
first for every damage dealer that reaches it (decision 28).

**Open questions:** none. If r4 leaves the 180 phases dying, the next lever is
a plan change: where the 180 storm ends, or tanking him from there instead of
pulling him back.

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

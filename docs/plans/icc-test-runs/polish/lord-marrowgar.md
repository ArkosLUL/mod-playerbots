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
it on `0f8518b8e` (clean A 10, B 10, C 10), as on `fbd076c73` and `e01f91cf8`;
work on 25h, and no change may cost 25n. 10n waits for 25h.

**Fight model** (`0f8518b8e`):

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
  west of the tank spot, or 60/300, 45 yd off. The main tank's recentre pull
  walks 18 yd past his spot, through the raid's side of the room, where the
  Coldflame lines run (aimed at players past 22.75 yd); at 25h a patch lasts
  8 s.
- 25h: a pull still open at Bone Slice gets a tank alone or the inner group
  sliced; once a tank dies the swings go to damage dealers and kill 2-3 a
  swing. Stacked tanks also die to the shared swings when healing falls
  behind.
- 25n: patches last 3 s; tanks survive the shared swings.

**Compositions on `0f8518b8e`** (10 pulls each):

| | 25n | 25h |
|---|---|---|
| A | 10 clean | 6 clean, kills with 7, 7 deaths, wipes icch7, icch19 |
| B | 10 clean | 2 clean, kills with 17, 7 deaths, 6 wipes |
| C | 10 clean | 6 clean, kills with 9, 6, 6 deaths, wipe icch18 |

**Open failures**, ranked by 25h deaths:

1. Post-storm pull held by Coldflame: 34 of 62 post-storm pulls open as Bone
   Slice resumed, 85 swings during one, 9 of 18 first tank deaths in such a
   phase (219 of 353 deaths). The main tank stood still with a patch within 6
   yd of the pull point or 5 yd of the walk (`GetLmStandWalk`). r3 fix below.
2. Stacked tanks die to the shared swings: 10 of 18 first tank deaths with the
   other tank within 5 yd; tanks took 110-200k in the last 6 s against 40-80k
   healing on them; a healer Impaled in 5 of those 10 pulls; healers also spend
   on Coldflame and Impaled raiders. Composition B worst (2 of 10 clean).
   Healers' spikes now go first (r3, decision 28); next a fifth healer,
   which decision 8 allows only once the four perform.
3. Threat after a tank dies: non-tank swings 108 killed 170 at 25h. Candidate:
   a threat brake on him for damage dealers (Festergut, Deathwhisper
   precedent).
4. Inner splash beside a tank: 93 hit (80 killed) at 25h, 19 (12) at 25n.
5. Engage: walk-in melee kills the main tank (icch8 0:06); the off-tank 8-13
   yd off at the first Bone Slice (icch5 0:10, icch10 0:21).
6. Minor at 25h: Coldflame 19, Impaled 15, Bone Storm 11.

**Fixes in place:**

- r1: tanks target only him; the off-tank's stand follows the main tank while
  it walks. Worked: 25h farther 191 → 70, on a spike 0, clean 1 → 16 of 30.
- r2: the post-storm pull is decided as the storm ends; "settled" excludes his
  casts; no pull starts from 5 s before Bone Slice to the next storm; tank
  stands keep no reach. Worked on its targets (late starts 22 → 0, tank reach
  walks 135 → 15, swings during a pull 186 → 85; 25n open pulls 18 → 2); the
  Coldflame hold remained.
- r3: tank stands walk through Coldflame to the clear point nearest the stand
  (`lm.walk`); the dodge holds while a tank walks to a clear spot. Verdict
  due next window.
- r3 (decision 28): a spike holding a healer goes first for every damage
  dealer that reaches it (`lm.spike` `healer`). Baseline `--impaled` on
  `0f8518b8e`: healer spans 25h median 2.6 s, 28 of 198 over 4 s; 25n
  1.8 s, 2 of 80. Verdict due next window.

**Rejected:** a third tank in the Bone Slice stack (user: two tanks for every
ICC boss).

**User answers in force:** two tanks at 10 and 25, no lane proposes a third;
four healers at 25 unless a fifth is shown necessary, the four made to
perform first; the loop runs without asking; a spike holding a healer goes
first for every damage dealer that reaches it (decision 28).

**Open questions:** none.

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

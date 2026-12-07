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
it on `fbd076c73` (clean A 9, B 9, C 10), as on `e01f91cf8`; work on 25h, and
no change may cost 25n. 10n waits for 25h.

**Fight model** (`fbd076c73`):

- Normal phase, then Bone Storm (cast at 45-50 s, then every 90-95 s; 30 s at
  25). Bone Slice is every swing from 10 s after the engage and 10 s after
  each storm: up to 3 targets within 5 yd (centre to centre) of his victim,
  damage split over all of them, avoided ones included. A tank alone takes
  60-94k at 25h, over its 54-61k health: one swing kills it. Two tanks split
  it.
- Chase: he stands while his victim is within 22.25 yd; past it he walks after
  it until it stands still; a victim within 10.9 yd makes him back off to 11.5
  yd. A walking main tank drags him, and the inner group after him, through
  Bone Slice, and the off-tank trails it.
- 25h: storms end with him off his spot (over 8 yd in 54 of 62); the main
  tank's recentre pull then runs into Bone Slice resuming, a tank takes a
  swing alone, and once a tank dies the swings go to damage dealers and kill
  2-3 a swing.
- 25n: tanks survive the shared swings; most deaths are inner bots hit beside
  a tank.

**Compositions on `fbd076c73`** (10 pulls each):

| | 25n | 25h |
|---|---|---|
| A | 9 clean, a 6-death kill | 6 clean, kills with 9, 6, 6 deaths, a wipe |
| B | 9 clean, a 30-death wipe | 2 clean, a 10-death kill, 7 wipes |
| C | 10 clean | 8 clean, 2 wipes (icch30 pulled a Deathbound Ward) |

**Open failures**, ranked by 25h deaths:

1. Post-storm recentre pull into Bone Slice: 41 of 60 pulls still open as it
   resumed, 186 swings during one (`--recentre`). r2 fix covers the late
   starts and reach walks; left: a heroic Coldflame patch (8 s) on the pull
   walk stalls it. Candidates: route the walk round patches, or end a pull
   that can't finish before Bone Slice (main tank holds where it stands).
2. Threat after a tank dies (18 of 30 25h pulls): non-tank swings 92 killed
   150. Candidate: a threat brake on him for damage dealers (Festergut,
   Deathwhisper precedent).
3. Inner splash beside a tank: 96 hit (83 killed) at 25h, 79 (45) at 25n; he
   walks onto or backs off his victim with the inner arc 2 yd from his centre.
4. Composition B (protection warrior main tank, bear off-tank) loses tanks
   while both stand stacked: 2 of 10 clean at 25h (icch2, icch5, icch8, icch11;
   bear at 0:22 on icch11). Not read in depth yet.
5. Walk-in melee: his plain swings kill the main tank walking him from the
   door (icch14 0:06).
6. Minor at 25h: Impaled 19, Coldflame 12, Bone Storm 11.

**Fixes in place:**

- r1: tanks target only him; the off-tank's stand follows the main tank while
  it walks. Worked: 25h farther 191 → 70, on a spike 0, clean 1 → 16 of 30.
- r2: the post-storm pull is decided as the storm ends; "settled" excludes his
  casts; no pull starts from 5 s before Bone Slice to the next storm; tank
  stands keep no reach. Verdict due next window.

**Rejected:** a third tank in the Bone Slice stack (user: two tanks for every
ICC boss).

**User answers in force:** two tanks at 10 and 25, no lane proposes a third;
four healers at 25 unless a fifth is shown necessary; the loop runs without
asking.

**Open questions:** none.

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

# Polish log: Lord Marrowgar (25N, 25H)

Trace slug `lord-marrowgar`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-marrowgar`: dropped inside his door at (-358, 2211, 42.3); DC engages him
on the main tank; his room's trash despawned; the ICC zone buff is off. Comps:
25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/lord_marrowgar.py` (sections in its docstring;
`--summary` prints `--slices`), tests in
`tools/botobs/tests/test_lord_marrowgar.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lord-marrowgar.md`. Older rounds:
`history/lord-marrowgar.md` (none yet).

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. **Done call:** 25n meets
it on `e01f91cf8` (clean A 10, B 8, C 9); work on 25h, and no change may cost
25n. 10n waits for 25h.

**Fight model** (`e01f91cf8`):

- Normal phase, then Bone Storm (cast at 45-50 s, then every 90-95 s; 30 s at
  25). Bone Slice is every swing from 10 s after the engage and 10 s after
  each storm: up to 3 targets within 5 yd (centre to centre) of his victim,
  damage split over all of them, avoided ones included. A tank alone takes
  60-94k at 25h, over its 54-61k health: one swing kills it. Two tanks split
  it.
- 25h wipe chain: the main tank takes a Bone Slice alone and dies (median
  ~0:34); he goes to the top-threat damage dealer, the off-tank's taunt holds
  him 3 s, then a damage dealer again; each swing at the inner group (2 yd from
  him) kills 2-3. Wipes 0:55-4:20.
- 25n: tanks survive the shared swings; most deaths are inner bots hit beside
  the main tank in the first seconds of Bone Slice after a storm, when he
  settles on the main tank.

**Compositions on `e01f91cf8`** (10 pulls each):

| | 25n | 25h |
|---|---|---|
| A | 10 clean | 0 clean, 2 kills (6, 16 deaths) |
| B | 8 clean, a 30-death wipe, a 6-death kill | 1 clean (4 deaths), 9 wipes |
| C | 9 clean, a 9-death kill | 0 clean, 1 kill (14 deaths) |

**Open failures**, ranked by 25h deaths (`--slices` counts 1-3):

1. Main tank alone in a Bone Slice: 24 of 29 first tank deaths with the
   off-tank 5-40 yd off (on a spike, walking back from one, or without a stand
   while the main tank walked). r1 fix.
2. Threat after the main tank dies: swings at non-tanks killed 485 at 25h.
   Damage dealers outrun the off-tank. Candidate: a threat brake on him for
   damage dealers (Festergut, Deathwhisper precedent), if r1 leaves it.
3. Post-storm splash on the inner group: 25 of 63 deaths at 25n, 143 at 25h.
   The inner arc is 2 yd from his settled centre round the tank-spot bearing;
   with him on the main tank it lies inside the tank's 5 yd. Candidate bug fix
   (the arc is meant to be far from Bone Slice).
4. Walk-in melee: the main tank dies to 21-30k plain swings walking him from
   the door to its spot, 0:06-0:07, 3 of 30 25h pulls.
5. Minor at 25h: Impaled 37, Coldflame 23, Bone Storm 15.

**Fixes in place:**

- r1: tanks target only him (no spike via `tank assist`); the off-tank's stand
  follows the main tank while it walks. Verdict due next window.

**Rejected:** a third tank in the Bone Slice stack (user: two tanks for every
ICC boss).

**User answers in force:** two tanks at 10 and 25, no lane proposes a third;
four healers at 25 unless a fifth is shown necessary; the loop runs without
asking.

**Open questions:** none.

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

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
it on `6e1e78f04` (clean A 10, B 10, C 10), as on `98994c87b`, `0f8518b8e`,
`fbd076c73` and `e01f91cf8`; 25h on `6e1e78f04` is short on B only (A 10, B 6,
C 10; `98994c87b` 9, 7, 9): work on 25h B, and no change may cost 25n or 25h A
and C. 10n waits for 25h.

**Fight model** (`6e1e78f04`):

- Normal phase, then Bone Storm (cast at 45-50 s, then every 90-95 s; 30 s at
  25). Bone Slice is every swing from 10 s after the engage and 10 s after
  each storm: up to 3 targets within 5 yd (centre to centre) of his victim,
  damage split over all of them, avoided ones included. A tank alone takes
  60-94k at 25h, over its 54-61k health: one swing kills it. Two tanks split
  it, about 30-40k each a swing every 1.25 s.
- Engage: he walks out from his spot to meet the main tank (to about x -375);
  it walks through him and 40 yd on to its stand, the pull point past the tank
  spot, under his plain swings (25h median 22-25k, 28k on a warrior out of
  Defensive Stance) for 9 s. A swing from behind can Daze (1604) the walking
  tank; slowed, it lets him follow it past his spot onto the tank spot.
- Chase: he stands while his victim is within 22.25 yd; past it he walks after
  it until it stands still; a victim within 10.9 yd makes him back off to 11.5
  yd. A walking main tank drags him, and the inner group after him, through
  Bone Slice, and the off-tank trails it.
- Storms end with him on an anchor: 180 (-418, 2211), 16.6 yd off his spot
  west of the tank spot, or 60/300, 45 yd off. From 180 the recentre pull walks
  east 35 yd onto the storm stack, where Coldflame lines aimed at the raid run
  along it (at 25h a patch lasts 8 s), then back west past him and through the
  inner group to the tank spot. From 60/300 it walks west, clear of the raid.
- 25h: once a tank dies the swings go to damage dealers and kill 2-3 a swing.
  Stacked tanks also die to the shared swings when healing falls behind.
- 25n: patches last 3 s; tanks survive the shared swings.

**Compositions on `6e1e78f04`** (10 pulls each):

| | 25n | 25h |
|---|---|---|
| A | 10 clean | 10 clean |
| B | 10 clean | 6 clean, wipes icch5, icch23, icch26, icch29 |
| C | 10 clean | 10 clean |

**Open failures**, ranked by 25h deaths:

1. Engage, B: the warrior main tank walks to its stand out of Defensive
   Stance for 9 s and died at 0:06 in 3 of 10 B pulls (5 of 40 over four
   builds; paladin main tanks 0 of 80); in 3 of the 4 wipes. r5 fix below.
2. Engage: a Dazed main tank lets him follow it onto the tank spot, the inner
   group within 5 yd of it: icch5, 11 splashed, a wipe (Dazed in 2 of 30).
   Lever is a plan change on the engage walk (see open questions).
3. The off-tank trails the main tank round Coldflame after a 180 storm:
   icch23, icch29 main tank dead as Bone Slice resumed with the bear 8-15 yd
   off, both wipes; icch3 pull open 15 s, 5 splashed. Swings at a tank with
   the other tank past 5 yd 15 (35 on `98994c87b`).
4. Stacked tanks die to the shared swings when healing falls behind (icch11,
   icch15, icch30). Next lever a fifth healer, which decision 8 allows only
   once the four perform.
5. Threat after a tank dies: non-tank swings 38 killed 84. Candidate: a
   threat brake for damage dealers (Festergut, Deathwhisper precedent).
6. Inner splash beside a tank: 22 killed (27 on `98994c87b`), icch5 11 and
   icch3 5 of them (items 2, 3).
7. Minor at 25h: Impaled 7, Coldflame 5 (no tank), Bone Storm 3; members
   other than tanks still channel Ritual of Souls past the engage (10 of 30,
   up to 15 s).

**Fixes in place:**

- r1: tanks target only him; the off-tank's stand follows the main tank.
  Worked: 25h farther 191 → 70 (15 on `6e1e78f04`).
- r2: post-storm pull decided as the storm ends, not from 5 s before Bone
  Slice; tank stands keep no reach. Worked: late starts 22 → 0.
- r3: tank stands walk through Coldflame to the clear point nearest the
  stand. Worked in part: open post-storm pulls 34/62 → 18/51.
- r3 (decision 28): a spike holding a healer goes first. Worked: Impaled
  deaths 15 → 6 (7 on `6e1e78f04`).
- r4: clear point searched over the stand's half facing the tank; a pull ends
  with him settled within 8 yd; a tank stand walk breaks a pinning cast.
  Worked: open post-storm pulls 18/51 → 5/54, swings during one 15 → 5, held
  135 → 60 s, deaths in a phase's first 25 s from 180 39 → 11; no tank
  channelling; no tank Coldflame death.
- r5: a warrior tank duty out of Defensive Stance casts it first
  (`icc lm tank stance`, above the stand walk). Verdict due next window.

**Rejected:** a third tank in the Bone Slice stack (user: two tanks for every
ICC boss). Inner bots crossing Coldflame into him after a storm (r4 draft):
lines aimed at the baits still run along the 180 pull walk, and it does not
shorten the pull. Forcing bear form on druid tanks (r5): they shift by 1.5 s
on their own, and it would undo caster form for Rebirth.

**User answers in force:** two tanks at 10 and 25, no lane proposes a third;
four healers at 25 unless a fifth is shown necessary, the four made to
perform first; the loop runs without asking; a spike holding a healer goes
first for every damage dealer that reaches it (decision 28).

**Open questions:** none yet. If the Dazed engage chase keeps costing B
pulls once r5 lands, the lever is a plan change: the main tank waits for him
inside the door and backs him to the tank spot facing him, instead of
walking through him with its back turned.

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

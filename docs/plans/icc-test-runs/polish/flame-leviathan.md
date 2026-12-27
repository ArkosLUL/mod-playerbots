# Polish log: Flame Leviathan (25-man, four towers)

Trace slug `flame-leviathan`, raid `uld`: 25-man on pools `uld1`-`uld30` (ilvl
226, design A/B/C by (n-1) mod 3), DC scenario `uld-leviathan`: the raid boards
beside the vehicle line, DC stages the fleet inside the arena and pulls. Hard
mode is all four towers, read off his `mhp` 268.9M (88.4M at 10); the report's
hard mode column stays `-`. Reader `tools/botobs/bosses/flame_leviathan.py`
(`--summary`; `--energy` ends in a `score:` line to average over a window; also
`--pyrite`, `--riders`, `--hulls`, `--vents`, `--ram`, `--fury`, `--inferno`,
`--kite`, `--adds`, `--corners`, `--rides`, `--turns`, `--passing`, and for this
round `--stands`), tests in `tools/botobs/tests/test_botobs.py`
(`FlameLeviathanReader`). Mechanics and decisions:
`docs/raids/ulduar/flame-leviathan.md`. Older rounds:
`history/flame-leviathan.md`.

## State

**Fight model.** Everything happens from 5 siege engines, 5 demolishers and 5
choppers (2 each at 10). A crewed bot is immune to his area damage, so deaths
are bots on foot after their hull died. His health goes to Blue Pyrite from the
demolishers (10 stacks each, 10 s, 5 energy a barrel off a bar of 50 that only
crates refill, 25 each) and to Systems Shutdown: two gunners catapulted onto
him kill his four turrets, then he is stunned 20 s at +50% damage. While its
gunner rides, a demolisher gets no crates unless a spare takes the gun (r10).
Hulls die to Battering Ram on the Pursued hull, Mimiron's Inferno, Missile
Barrage and Flame Vents that nobody interrupted. At 10 a pull is a race a demolisher out of the cycle loses.

**Status on `b2819878e`** (r10, window 243, 30 pulls at 25, all hard mode): 30 kills,
median A 3:30, B 3:28, C 3:38 (target 4:27 met), 0.27 vehicles lost, 6.9 stacks, 0.26
of 5 guns empty.

**On `38b8f5668`** (window 244, 30 pulls at 25, all hard mode): 30 kills, all clean, median A 3:42, B 3:23, C 3:27, 7.0
stacks, 0.23 vehicles lost, 0.23 of 5 guns empty: the same play, and round 11's baseline.

**On `7bb049ffc`** (window 241, 30 pulls at 25, all hard mode): 30 kills,
all clean, median A 4:30, B 4:14, C 4:45 (target 4:27), mean 4:33, 0.87 vehicles
lost, 5.4 stacks, 1.7 of 5 guns empty.

**On `9c5770c57`** (window 212, 30 pulls at 25, all hard mode): 30
kills, all clean, mean 4:33 (5:34), 0.73 hulls lost (1.27), 14 deaths (24). r8
holds: `dry` 20% (36; aim 15), 5.8 stacks (4.7; 6.5), 11.4 crates a minute (15),
spill 6% (40), 47 cannon hits a minute on him (60). No back-out met.

**Before r8, on `9aed8c1b4`** (30 pulls at 25, all hard mode): 30 kills, clean
A/B/C 10/10/10, mean 5:34 (A 5:38, B 5:10, C 5:55), 1.27 hulls lost a pull. The
user called it done at 25 and 10; it is open again only for proposals 1 and 2
of `docs/plans/ulduar-speedrun-study/ulduar-speedrun-study.PLAN.md`. 10-man was
last measured on `20de5e95b` (clean 8/8/8).

**Open failures**:

1. Demolishers trail him: 12% of their station time past 70 yd, 4.7 yd/s, and a
   fire detour each. r10's stands: 6.4% and 3.7 yd/s, solved but for the last third.
2. 1.7 guns empty, 39 s from a load to the next gunner, no crates meanwhile.
   Solved by r10's spares: 0.26, 1.6 s.
3. A driver that kites or dodges throws no barrel: 5.8 lost stacks of 5 or more
   a pull. Row 3 of the video study (turn, throw, turn back) is round 11.
4. The same demolisher loads again the next wave in 32% of waves.
5. Throw misses: 49 of 292 at 25, 41 of 162 at 10; 9 of 12 at a standing boss.
6. 10-man Flame Vents: 63 channels ran full in 27 pulls, the reserve 50-180 yd
   out. 10-man Lash on foot is the top death there.

**Fixes in place** (verdict in brackets):

- r1: rider cap 2 at 25 and 1 at 10, riders ranged damage dealers but never
  hunters, no Blink, Frost Nova, Disengage or charge on his seats, a loaded
  gunner gets back on its gun at a shutdown. (holds)
- r2: a rider's turn goes into its seat offset; riders attack the nearest
  activated turret. (works at 10 and 25)
- r3: the kite goes round fire even under Ram; no rider leaves as stranded
  while its Hookshot Aura lasts. (works)
- r4: the kite starts at the node furthest from his bearing, a detour turns 90
  degrees at most; a catapult passenger unloads once its demolisher is chased.
  (works in part)
- r5: ferry and pickup legs go round the Inferno. (works)
- r6: no load while the gunner's crate flies or another demolisher overlaps;
  ranged gunners get the demolisher guns first. (gun seats lost 0)
- r7: a fire detour keeps its side; riders rotate by demolisher; only a bot's
  chopper is a pickup. (turn-backs 39.7% to 12.6% of drive legs; loads reach all
  five demolishers in 29 of 30 pulls, repeats remain, failure 3)
- r8: crates where they fit and to the next thrower first, a full bar before a
  load, burst to 10; only demolisher gunners shoot lifts, with a led shot. Its
  back-outs: mean kill later than 5:04, over 2 hulls lost a pull. (holds on
  `9c5770c57`)
- r9: a kiting or dodging driver throws the refresh in passing. (no gain: on
  `f43c5bc90`, window 214, 2.8 barrels a pull, 2.7 land, yet stacks lost kiting
  and dodging 6.7 (5.6, aim 4.7); mean kill 4:33, 0.77 hulls lost, demolishers
  turn back 22% of legs: all as before, 30 of 30 clean, no back-out met)
- r10, 25-man only: demolishers stand still while the place is good; two spare
  gunners on choppers (unmeasured)
- 10-man on `f43c5bc90`: 29 kills of 38, clean A 7, B 8, C 6 of 10 (8/8/8 on
  `20de5e95b`); Lash on foot 42 deaths,
  Mimiron's Inferno 31, all six hulls lost in each wipe

**Rejected.** Heading limits on the riders' turrets (r2: the limit was a bot
gap). Aiming throws from behind him (r2: every seat reaches every turret once
riders turn). Skipping the kite's fire detour under Ram's debuff (r3: hulls
burned with him 72 yd away). Kite start at the nearest node with 50-70 yd
clearance (r4: 9-36% of starts still toward him). Latching the kite detour until
reached (r4: the same stall on a 7 s cycle). From the study: shooting before
the pull (26), crates by chopper, siege engines ramming his nose, lit tar. Replayed for
r10: today's 8 yd margin round every burning patch (5 s slower), at least 35 yd
from him (3 s slower, more driving).

**User answers in force.** Riders kill all his turrets; ranged damage dealers
only, no hunters; 2 at 25 and 1 at 10, the other gunners shoot lifts; throws up
to 70 yd; a gunner still loaded at the stun gets back on its gun. Ranged gunners
are ferried first, a non-ranged one gives up its gun to them. Riders swap
between demolishers from wave to wave, and the whole cycle works with a real
player in the raid. 2026-12-23: a demolisher is topped up before it throws its
gunner, so the next thrower gets crates before the emptiest demolisher, also
when part of the 25 is lost, and loads once the bar is about full; siege gunners
help kill the adds, which the cannon takes before him. ICC plan decision 404,
2026-12-23: the refresh in passing, then the 10-man check, which is the
orchestrator's. Decision 444, 2026-12-26: all four rows of the video study, 1 and
2 first; 3 and 4 are round 11, and 4 loosens the full bar only while a spare
waits. No pyrite before the pull, no hunters thrown, a real player keeps any
seat, 10-man's seats stay.

**Open question.** May demolishers stand still at 10 too? 444 says "10-man as it
is", so r10 is gated to 25; at 10 the stands replay 16 s faster.

## Round 10 (decision 444, rows 1 and 2, on `3a9b15526`)

**Read.** `w241-flame-leviathan.md` and its 30 traces (`7bb049ffc`), all by script; 38 pulls of `f43c5bc90` at 10. No
failed pull. Plan: `plans/flame-leviathan-r10-build.md`; tactic: the user's pick from the
[video study](../../leviathan-video-study/leviathan-video-study.PLAN.md).

**Verdict on r9:** no gain, no harm. Stacks lost kiting or dodging 5.8 a pull (A 5.9, B 5.7, C 5.8; aim under 4.7), 2.4
passing barrels, 0.87 vehicles lost, mean 4:33, demolishers turn back on 22% of legs. Kept: row 3 builds on it.

**1. Demolishers stand still** (`FlameLeviathanStands.cpp`, 25-man, for `FetchCrate` and their fan of stations). Limits and
grid are the replay's. The reason to walk is one of five, noted in `fl.stand`: he is too far or too near, a hazard, two
hulls on one spot, no crate in reach when one is wanted. Where the code differs from `joint()`, replayed first (mean of
30 pulls, recorded 4:33):

| Variant | Time | Driving | In a patch, each |
|---|---|---|---|
| `joint()` as written | 3:58 | 2.5 yd/s | 6.9 s |
| ways round fire instead of through it | 4:04 | 2.8 | 2.4 s with the reticle counted as fire, 0.5 s in patches |
| the 8 yd margin of today's dodge kept round every patch | 4:09 | 3.1 | 0.4 s |
| 1 yd round patches, 8 yd round the reticle and 2 s of its way | 4:04 | 2.9 | 0.1 s |
| that, clear of Hammer marks, topped up before a throw: **built** | **4:06** | 3.0 | 0.1 s |
| built + a spare on the gun 5 s after a load | **3:50** | 3.2 | 0.1 s |

- So a demolisher's hazard dodge now leaves the Inferno to the stand rule until the hull burns, or both would steer.
  Hammer marks and Hodir's Fury are dodged first, as before.
- Safety in the replay: within 25 yd of him 75 → 13 demolisher-s a pull, within 20 yd of the chased vehicle 20 → 36 s,
  in reach of his Ram 1.3 → 2.3 s, two on one spot 211 → 35 s.
- `joint()` also drives a hull back that stands outside the grid. Left out, and the last two rows are replayed without it.
- **Not at 10** (444, "10-man as it is"; the review took it out): demolishers keep the fan of stations, `FetchCrate` and
  the 8 yd dodge there. The rule replays 4:54 → 4:38 at 10, driving 4.6 → 2.8 yd/s, 17 → 3 s near him. If the user wants
  it, `TakesStands` is the one gate.

**2. Two spare gunners at 25** (`SeatPlan`, `AssignFerries`). Three choppers, two ranged damage dealers who may ride on
their back seats. A spare's chopper waits beside the next demolisher to throw; the gun is open as soon as its gunner sits
in the catapult. 10-man keeps its plan, its order of pickups, and the gun shut while its gunner sits in the catapult
(`GunHolder`). Needed with it:

- a passenger waits for the pull on his seat, he used to get off before it;
- a chased gunner whose gun is taken stays in the catapult; off it for a shutdown or after 10 s (0.4 a pull) he stands
  beside the demolisher, and the chopper that brought the spare fetches him;
- riders are picked up first, as three back seats are fewer than five;
- while he fights nobody walks to a hull outside the arena, or a thrown rider would leave for the two empty choppers
  behind the Shield Wall and the cycle would lose him.

**Real player, read in the code, seat by seat.** Siege driver and gunner: untouched. Demolisher driver: his hull stays
where he puts it, the others keep 11 yd off, spares serve his gun; he throws himself. Demolisher gunner: loads when he
likes, then a spare takes his gun; no spare waits beside him before. Chopper driver: one of the three, never told to
ferry, so spares board bots' choppers only. Back seat: a bot drives him to the next gun, kept free for him for 5 s. On
him or on foot: a bot's chopper comes for him, and he is a spare from then on.

**Result** (window 243, 30 pulls on `b2819878e`): 30 kills, medians A 3:30, B 3:28, C 3:38 (4:30, 4:14, 4:45).
Stacks 6.9, past 70 yd 6.4%, 3.7 yd/s, 0.27 vehicles lost, 46.7 crates; guns empty 0.26, 1.6 s to the next gunner, dry in a
stun 2.5%, stuns 37.9 s apart, 0.23 deaths on foot. No back-out met, both changes stay. Just short: past 70 yd and the speed.

**Must show** (`--stands`, last line, mean of 30 pulls at 25; `7bb049ffc` in brackets):

| | Must show | Back out if |
|---|---|---|
| 1 | stacks 6.5 (5.4), past 70 yd 5% or less (12.0), 3.5 yd/s or less (4.7) | over 1.2 vehicles lost a pull (0.87), or under 45 crates (51.0) |
| 2 | guns empty 0.5 or fewer (1.7), 1.5-10 s from load to the next gunner (median 39), dry in a stun 2.7% or less (5.4) | gap between stuns past 50 s (44.3), or over 0.8 deaths on foot a pull (0.47) |

- By design: A 4:38, 5.3 stacks, 1.1 lost; B 4:11, 5.7, 0.4; C 4:48, 5.2, 1.1 (means).
- The study's back-out for 2 is a gap of 45 s from 39 on window 230; this build's pulls already have 44.3, so 50 keeps
  its 6 s. Its "18% past 70 yd" and "5.1 yd/s" do not come back from its own pulls: 13.9% and 4.7 by the same rule.
- Each comes out alone, with the review's fix to it: 1 is "Let Leviathan's demolishers stand still to throw" and "Keep
  Leviathan's demolishers driving at 10-man", 2 is "Keep Leviathan's demolisher guns manned at 25" and "Keep
  Leviathan's gun swaps out of 10-man".
- Watch `fl.stand`: `hazard` or `crowd` far ahead of `far` means the hulls shuttle.

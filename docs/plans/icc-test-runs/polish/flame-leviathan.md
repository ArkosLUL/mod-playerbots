# Polish log: Flame Leviathan (25-man, four towers)

Trace slug `flame-leviathan`, raid `uld`: 25-man on pools `uld1`-`uld30` (ilvl
226, design A/B/C by (n-1) mod 3), DC scenario `uld-leviathan`: the raid boards
beside the vehicle line, DC stages the fleet inside the arena and pulls. Hard
mode is all four towers, read off his `mhp` 268.9M (88.4M at 10); the report's
hard mode column stays `-`. Reader `tools/botobs/bosses/flame_leviathan.py`
(`--summary`; `--energy` ends in a `score:` line to average over a window; also
`--pyrite`, `--riders`, `--hulls`, `--vents`, `--ram`, `--fury`, `--inferno`,
`--kite`, `--adds`, `--corners`, `--rides`, `--turns`, `--passing`,
`--stands`), tests in `tools/botobs/tests/test_botobs.py`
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
gunner rides, a demolisher gets no crates unless a spare takes the gun (25 only).
Hulls die to Battering Ram on the Pursued hull, Mimiron's Inferno, Missile
Barrage and Flame Vents that nobody interrupted. At 10 a pull is a race a demolisher out of the cycle loses.

**Status on `b2819878e`** (r10, window 243, 30 pulls at 25, all hard mode): 30 kills,
median A 3:30, B 3:28, C 3:38 (target 4:27 met), 0.27 vehicles lost, 6.9 stacks, 0.26
of 5 guns empty.

**On `38b8f5668`** (window 244, 30 pulls at 25, all hard mode): 30 kills, all clean, median A 3:42, B 3:23, C 3:27, mean
3:31, 7.0 stacks, 0.23 vehicles lost, 0.23 of 5 guns empty: the same play, and round 11's baseline.

**Older at 25** (30 kills of 30 each): `7bb049ffc` mean 4:33, 5.4 stacks, 1.7 guns empty; `9c5770c57` mean 4:33;
`9aed8c1b4`, before r8, mean 5:34, 1.27 vehicles lost.

**At 10** last measured on `f43c5bc90`, before the stands: 29 kills of 38, clean A 7, B 8, C 6 of 10 (8/8/8 on
`20de5e95b`), 3.75 stacks, 14.1% past 70 yd, 4.6 yd/s; Lash on foot 42 deaths, the Inferno 31, all six vehicles lost in
each wipe. r11 needs its own pulls there.

**Open failures**:

1. Demolishers trail him: 12% of their station time past 70 yd, 4.7 yd/s, and a
   fire detour each. r10's stands: 6.4% and 3.7 yd/s, solved but for the last third.
2. 1.7 guns empty, 39 s from a load to the next gunner, no crates meanwhile.
   Solved by r10's spares: 0.26, 1.6 s.
3. 10.3 stacks of 5 or more lost a pull at 25: 3.4 kiting (2.6 with fuel and him in reach: r11's turn), 0.9 dodging,
   6.0 at the station, cause unread.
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
- r10, 25-man: demolishers stand still while the place is good; two spare gunners on choppers. (works: mean 4:33 to
  3:31, no back-out met on two builds)
- r11: the stands at 10 too; at 25 a chased demolisher turns to throw, and a gunner loads once a spare is there.
  (unmeasured)
- r12: the turn at 10 too (457). (works: 1.17 turns a pull, median 3:31 and 3:26 to 3:14, 30 of 30 clean; stacks lost in reach 1.40, aim 1.0 missed)

**Rejected.** Heading limits on the riders' turrets (r2: the limit was a bot
gap). Aiming throws from behind him (r2: every seat reaches every turret once
riders turn). Skipping the kite's fire detour under Ram's debuff (r3: hulls
burned with him 72 yd away). Kite start at the nearest node with 50-70 yd
clearance (r4: 9-36% of starts still toward him). Latching the kite detour until
reached (r4: the same stall on a 7 s cycle). From the study: shooting before
the pull (26), crates by chopper, siege engines ramming his nose, lit tar. Replayed for
r10: today's 8 yd margin round every burning patch (5 s slower), at least 35 yd
from him (3 s slower, more driving). For r11: a turn that ends in his Ram's reach
(0.8 s faster, 2.3 s more a pull in reach).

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
seat, 10-man as it is. Decision 453, 2026-12-27: the stands at 10 too, its seats stay.

Decision 457, 2026-12-27: a chased demolisher turns to throw at 10 too, so `MayStartTurn` has no size gate since round 12, a
one-line change without a lane. Replayed on the 38 pulls of `f43c5bc90`: 1.8 turns a pull, 8 s faster, 1.4 s more a pull in
his Ram's reach. **30 pulls at 10 must show** 1 turn a pull or more (0) and at most 1.0 stacks lost in reach while chased (1.67);
out under 27 kills of 30 (60 of 60), or over 1.0 vehicles lost a pull (0.33).

**Result** (window 250, `1a067e078`, 30 pulls at 10): 30 clean kills, median 3:14 (3:31 and 3:26 in windows 247 and 248). 1.17 turns, 1.40 stacks lost in reach while chased, 0.23
vehicles lost, 5.62 stacks, past 70 yd 8.4%, 3.65 yd/s. No back-out met: it stays.

## Round 11 (decisions 444, rows 3 and 4, and 453, on `916110a81`)

**Read.** `w244-flame-leviathan.md` and its 30 traces (`38b8f5668`), all by script; 38 pulls of `f43c5bc90` at 10. No
failed pull at 25. Plan: `plans/flame-leviathan-r11-build.md`.

**Verdict on r10:** holds on a second build. Per design A / B / C (means): 6.9 / 6.9 / 7.2 stacks (aim 6.5), 0.3 / 0.2 /
0.2 vehicles lost (out over 1.2), 40 / 40 / 38 s between stuns (out past 50), 50 / 42 / 44 crates. B and C are under the 45
of its back-out, which was set for pulls of 4:33: a minute it is 12.8 crates against 11.2, so nobody is short. Both
changes stay.

**Replayed first**, on the 30 pulls' own places, one rule changed (the vehicle lags by its stops for the rest of the chase):

| Variant at 25 | Time | Turns | Lost with fuel, in reach | In his Ram's reach |
|---|---|---|---|---|
| as it is | 3:32 | 0 | 2.2 | 7.7 s |
| turn from 40 to 70 yd | 3:27 | 3.9 | 0.4 | 11.2 s |
| that, not while driving round fire | 3:28 | 3.3 | 0.8 | 10.0 s |
| that, only if he stays out of Ram's reach, clear of reticle and Hammer: **built** | **3:28** | 2.6 | 1.1 | 8.3 s |
| load beside a spare, each wave's last load moved up | under 1 s sooner | | | |

- **3 is worth 3 s** (the study: 6 s on top of round 10).
- **4 is worth under 1 s, not the study's 5.** Of 194 loads after the first wave 57 had a spare in hopping range, and half
  of those spares had waited 1.4 s or less. Seats open to load is a median 1.1 s, and three in four loads go at 80%
  fuel or more. A wave's last load comes 0.7 s sooner, so the 35 s between stuns the study wants are out of reach by
  this. Built all the same: the user's pick, and it costs nothing.

**1. The stands at 10** (first commit). The 25-man gate is gone, and with it what only 10 still used: the fan of stations
for demolishers, `FetchCrate`, the 8 yd margin round every patch. Grid, limits and reasons to walk are round 10's. The
other 25-man checks hold back seats, ferries and spares: untouched.

**2. A chased demolisher turns, throws, drives on** (`TurnsToThrow`, 25 only). He is behind it, the stack is due and would
run out before Pursued does, he is at most 70 yd away and can't reach Ram's cast range (40 yd from his centre) in the 1.3 s it
stands, so in fact from 47 to 53 yd by his speed. The barrel leaves after 0.65 s, facing him. Not with a loaded catapult, a
frozen vehicle, fire on the leg or any hazard on the spot, and such a hazard ends the stop. The stop is the reason to stand, and
only this. A try that fails waits 8 s, or it would stop again for the same stack. The turn clears the booked move: the way on is
the same node, and `IsDuplicateMove` refuses that for 5 s after it was booked, so it would have stood up to 3.7 s longer.

**3. A gunner loads beside a spare** (`HasSpareBeside`): somebody on a back seat, dealt to that gun, within the 10 yd from which
he hops. A crate in flight still holds the load. At 10 nobody is a spare, so the full bar stays.

**Real player, read in the code, seat by seat.** Demolisher driver: no turn and no stand for him, the others keep 11 yd off at 10
too; his bot gunner may load on a lower bar, he throws himself. Demolisher gunner: loads when he likes; his bot driver turns in
a chase. In the catapult: no turn with him loaded. Back seat: he counts as the spare, so the gunner loads when he arrives; the
gun is his for 5 s, then a bot may take it. Chopper driver: never told to ferry. On him, siege driver, siege gunner: nothing
new reaches them.

**Result** (window 247, `bffe98533`, 30 pulls a size): 25 30 clean kills at 3:20, 10 30 clean at 3:31 (21 of 30, 4:29). At 25: 1.37 turns, 1.67
stacks lost in reach, 5.8 Rams, 0.33 vehicles lost, 38.2 s between stuns, dry after a load 4.9%, on foot 0.57 dead. At 10: 5.39 stacks, past
70 yd 9.6%, 3.96 yd/s, 0.33 vehicles lost, 1.67 stacks lost while chased. Turns, and all three at 10, short of their aim; no back-out met:
everything stays.

**Must show** (last line of `--passing` and `--stands`, means of 30 pulls; `38b8f5668` at 25 and `f43c5bc90` at 10 in brackets):

| | Must show | Back out if |
|---|---|---|
| stands at 10 | stacks 4.5 (3.75), past 70 yd 7% or less (14.1), 3.7 yd/s or less (4.6), 24 kills of 30 (29 of 38) | under 21 kills of 30, or over 2.2 vehicles lost a pull (1.76) |
| turn, 25 | 2 turns a pull or more (0), stacks lost kiting with fuel and in reach 1.6 or fewer (2.6) | over 7 Rams at a demolisher a pull (5.5), or over 0.6 vehicles lost (0.23) |
| load, 25 | 39 s or less between stuns (39.2) | dry in the 30 s after a load over 6% (2.8), or riders on foot die over 0.8 a pull (0.23) |

- By design at 25, stacks lost kiting with fuel and in reach: A 3.0, B 2.5, C 2.3; Rams at a demolisher 6.1, 5.4, 4.9.
- Kill time at 25: 3:28 mean or sooner (3:31); a pull varies by 17 s, so 30 pulls can't prove 3 s. Judge by the table.
- Each comes out alone: "Let Leviathan's demolishers stand at 10-man too", "Let chased Leviathan demolishers turn and throw"
  with the review's "Let a chased demolisher drive on after its throw", "Load Leviathan's catapult once a spare is there".
- New places: none. At 10 the grid is round 10's 504 points, all on the floor.
- Watch in the trace: `fl.drive` `kite:turn` longer than 1.5 s means the drive ticks too seldom for the stop. A demolisher that
  still stands after it, under `kite`, had its move refused.

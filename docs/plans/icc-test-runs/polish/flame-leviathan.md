# Polish log: Flame Leviathan (25-man, four towers)

Trace slug `flame-leviathan`, raid `uld`: 25-man on pools `uld1`-`uld30` (ilvl
226, design A/B/C by (n-1) mod 3), DC scenario `uld-leviathan`: the raid boards
beside the vehicle line, DC stages the fleet inside the arena and pulls. Hard
mode is all four towers, read off his `mhp` 268.9M (88.4M at 10); the report's
hard mode column stays `-`. Reader `tools/botobs/bosses/flame_leviathan.py`
(`--summary`; `--energy` ends in a `score:` line to average over a window; also
`--pyrite`, `--riders`, `--hulls`, `--vents`, `--ram`, `--fury`, `--inferno`,
`--kite`, `--adds`, `--corners`, `--rides`, `--turns`), tests in
`tools/botobs/tests/test_botobs.py` (`FlameLeviathanReader`). Mechanics and
decisions: `docs/raids/ulduar/flame-leviathan.md`. Rounds 1-7:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/flame-leviathan.md`.

## State

**Fight model.** Everything happens from 5 siege engines, 5 demolishers and 5
choppers (2 each at 10). A crewed bot is immune to his area damage, so deaths
are bots on foot after their hull died. His health goes to Blue Pyrite from the
demolishers (10 stacks each, 10 s, 5 energy a barrel off a bar of 50 that only
crates refill, 25 each) and to Systems Shutdown: two gunners catapulted onto
him kill his four turrets, then he is stunned 20 s at +50% damage. While its
gunner rides, a demolisher gets no crates. Hulls die to Battering Ram on the
Pursued hull, Mimiron's Inferno, Missile Barrage and Flame Vents that nobody
interrupted. At 10 a pull is a race a demolisher out of the cycle loses.

**Status on `9c5770c57`** (window 212, 30 pulls at 25, all hard mode): 30
kills, all clean, mean 4:33 (5:34), 0.73 hulls lost (1.27), 14 deaths (24). r8
holds: `dry` 20% (36; aim 15), 5.8 stacks (4.7; 6.5), 11.4 crates a minute (15),
spill 6% (40), 47 cannon hits a minute on him (60). No back-out met.

**Before r8, on `9aed8c1b4`** (30 pulls at 25, all hard mode): 30 kills, clean
A/B/C 10/10/10, mean 5:34 (A 5:38, B 5:10, C 5:55), 1.27 hulls lost a pull. The
user called it done at 25 and 10; it is open again only for proposals 1 and 2
of `docs/plans/ulduar-speedrun-study/ulduar-speedrun-study.PLAN.md`. 10-man was
last measured on `20de5e95b` (clean 8/8/8).

**Open failures**:

1. A driver that kites or dodges throws no barrel: 113 of 208 lost stacks of 5
   or more, 3.8 a pull. Found in r8, outside its scope, see its question.
2. The same demolisher loads again the next wave in 32% of waves.
3. Throw misses: 49 of 292 at 25, 41 of 162 at 10; 9 of 12 at a standing boss.
4. 10-man Flame Vents: 63 channels ran full in 27 pulls, the reserve 50-180 yd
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
  five demolishers in 29 of 30 pulls, repeats remain, failure 2)
- r8: proposals 1 and 2, below. (next window)

**Rejected.** Heading limits on the riders' turrets (r2: the limit was a bot
gap). Aiming throws from behind him (r2: every seat reaches every turret once
riders turn). Skipping the kite's fire detour under Ram's debuff (r3: hulls
burned with him 72 yd away). Kite start at the nearest node with 50-70 yd
clearance (r4: 9-36% of starts still toward him). Latching the kite detour until
reached (r4: the same stall on a 7 s cycle). From the study: shooting before
the pull (26), crates by chopper, siege engines ramming his nose, lit tar.

**User answers in force.** Riders kill all his turrets; ranged damage dealers
only, no hunters; 2 at 25 and 1 at 10, the other gunners shoot lifts; throws up
to 70 yd; a gunner still loaded at the stun gets back on its gun. Ranged gunners
are ferried first, a non-ranged one gives up its gun to them. Riders swap
between demolishers from wave to wave, and the whole cycle works with a real
player in the raid. 2026-12-23: a demolisher is topped up before it throws its
gunner, so the next thrower gets crates before the emptiest demolisher, also
when part of the 25 is lost, and loads once the bar is about full; siege gunners
help kill the adds, which the cannon takes before him.

## Round 8 (study proposals 1 and 2, no other change agreed)

**Data.** `w198-flame-leviathan.md`, 30 pulls on `9aed8c1b4`, traces
`603_622`-`603_655`, all through the fixed reader.

**Deaths.** 24 over 30 pulls, all on foot: Mimiron's Inferno 13 (in 8 pulls),
Hodir's Fury 4, Battering Ram 3, Missile Barrage 3, Flame Vents 1. No wipe.

**Previous fix (r7).** Turn-backs and pickups hold. The rotation reaches every
demolisher but repeats still come (failure 2).

**Reader.** It took the snapshot's power percent for energy, and a demolisher
and its gun seat hold 50 (`creature_template.ManaModifier` 0.5), so every
demolisher figure was doubled. Fixed, with the new `--energy`.

**Baseline, means of 30 pulls.**

| Figure | Now |
|---|---|
| kill time / hulls lost | 5:34 / 1.27 |
| `dry` / mean stacks | 36% / 4.7 |
| crates | 90 a pull, 16.2 a minute |
| energy at the grab | median 25-29 of 50; 41 of 90 above 30; 40% of the energy spilled |
| gunner loads | 13.4 a pull, median 27 energy, 5.3 at 40 or more |
| dry with the gunner away | 50% of the time |
| first shutdown / stun end to next load | 0:49 / 1.4 s |

The study's 5:23 is a median from first to last hit. Its condition on the
throw holds: over 249 rides (median 46 s) a demolisher sat dry 93% of the ride
after a load under 5 energy, 69% at 5-24, 52% at 25-39, 25% at 40 or more.

### Proposal 1: play the 50 energy

**Root cause.** The grab ceiling was 75 energy, more than the whole bar, so a
gunner took a crate at any energy while others were empty. The burst rule
stopped at 6 stacks unless 70 energy were there, so it never reached 10 outside
a stun but by refreshes.

**Fix** (`Jobs/FlameLeviathanFuel.*`, `FlameLeviathanCatapult.cpp`,
`FlameLeviathanActions.cpp`):

- The pool is read with `GetMaxPower(POWER_ENERGY)`. A gunner grabs only when
  the whole 25 fits, the crate still in flight counted.
- A crate goes to the next throwers first, then to the emptiest demolisher that
  reaches it; a gunner gives way for 2 s at most.
- From the stun until his seats are filled, the next throwers also take a crate
  that spills up to 10.
- A gunner loads at 40 of 50 or more; one already there goes ahead of the turn.
  After a seat has waited 10 s the turn alone decides. New probe `fl.slots`.
- Barrels go up to 10 stacks above a reserve of 10 energy, 20 while the gunner
  is away, none in a stun.
- Detour to a crate under 15 energy (30 before), or while a seat waits for that
  gunner. Crates already taken no longer draw a detour.

**Replay** of the 30 pulls (crates from the lifts that fell, drivers' kite and
dodge times kept): the old rules give `dry` 32% and 4.8 stacks, the new ones
17% and 5.9, loads at 43 energy, a mean wait of 2.4 s, 8% of loads at the limit
and the first wave never held up. With a fifth fewer crates: 24% and 5.3. Limits
of 8-16 s, a full mark of 35-45 and reserves of 5-30 change `dry` by under 2
points. So expect about one stack more and ~40 s, half of the study's 80 s: the
targets of 15% and 6.5 stacks are at the edge of what sharing alone gives. What
stays dry had its nearest crate 49-80 yd off.

**Next window.** `dry` under 15%, stacks above 6.5, no grab above 30 except the
next throwers' (`--energy` counts them as top-ups when their load follows within
20 s). Back out if the mean kill is later than 5:04 or a pull loses over 2
hulls. Watch the first shutdown (0:49) and the seat wait: much longer means the
limit of 10 s is too long.

### Proposal 2: lifts for the demolisher gunners only

**Checked.** Siege gunners opened on 145 lifts a pull, as many as demolisher
gunners, at 10 of their 100 energy a rocket. The study's 37 cannon hits a minute
come from combat logs; the traces did not hold hits on him, now they do.

**Fix** (`FlameLeviathanActions.cpp`, `FlameLeviathanTargets.cpp`,
`FlameLeviathanTick.cpp`): the lift branch is out of the siege gunner's turn,
which goes shield, adds at its post, any add, him. A demolisher gunner waits out
the flight of its rocket before it shoots at that lift again, and shoots
another or fires Mortar meanwhile.

**Added to hold the crates: the shot is led.** The study took the flight for
140 yd/s; it is a lob at 30 yd/s, 3.2 s to 80 yd, while a lift flies 7 yd/s, and
half the first shots go out past 60 yd, where unled ones hit 0-47%. Replayed
over 10 pulls (88 lifts each, demolisher gunners alone, by the time each lift
really fell): repeated unled shots 16 hits, led ones with the flight wait 26,
and with the closest pass judged where the rocket lands 54. To undo only this,
aim at the lift itself in `ShootLift`.

**Next window.** Crates still 85 a pull, read as 15 a minute since pulls should
get shorter, and over 60 cannon hits a minute on him. Else siege gunners shoot
lifts again, only while no crate lies in the arena.

At 10 only two demolisher gunners are left for the lifts, one while the other
rides, so run a 10-man check once 25 has passed.

### Review

- **Shared code touched:** `PlayerbotAI::CastVehicleSpell(spell, x, y, z)`, called
  only by this boss. The led rocket goes through it, and it refused any aim over
  60 degrees off the gun's front, then turned the gun wrong by the hull's own
  heading. Of the 4344 lift shots of demolisher gunners in the 30 pulls, 2556 lie
  outside that arc off the hull's front, and 1632 stay outside after the wrong
  turn. Now it fires at any angle within 100 yd, as the overload for a unit target
  does, and turns the gun the right way beyond.
- The 10 s limit on the wait for a full bar started over when the wave's first
  gunner landed on him: for one scan he counted as rider and claim.
- The next thrower's place for crates skips a demolisher that is chased or has no
  usable driver, since it cannot throw; before, it held the place all the same.
- Bots now leave crates to a human gunner on an emptier demolisher too, and a grab
  that failed after the 2 s of giving way no longer starts those 2 s again.

### Bugs met, not fixed

**Question 1.** A driver that kites or dodges throws nothing, because the urgent
drive takes his whole turn: 3.8 stacks of 5 or more lost a pull, more than any
other cause. May he throw a refresh in passing, when the stack is about to run
out, he is in range and the hull already faces him? The barrel has no cast time,
so the hull neither stops nor turns; one fleeing straight away from him still
throws nothing. Recommendation: yes, after this round has passed a window.

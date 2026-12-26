# Flame Leviathan: older rounds

Rounds 1-7: `git show 0d6a8c262^:docs/plans/raid-test-runs/polish/flame-leviathan.md`.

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

**Agreed, for the next round (404).** A driver that kites or dodges throws nothing, because the urgent
drive takes his whole turn: 3.8 stacks of 5 or more lost a pull, more than any
other cause. He throws a refresh in passing, when the stack is about to run out,
he is in range and the hull already faces him. The barrel has no cast time, so
the hull neither stops nor turns; one fleeing straight away from him still throws
nothing. Then the 10-man check.

## Round 9 (decision 404, on `2615b5376`)

**Read.** `w212-flame-leviathan.md` and its 30 traces `603_*_flame-leviathan_179802*.ndjson` (`9c5770c57`), all by
script. Deaths 14 in 30 pulls, no wipe: Mimiron's Inferno 11 in 7 pulls, Hodir's Fury 2, Missile Barrage 1.

**Verdict on r8:** kept, its back-outs far off (mean kill 4:33 against 5:04, 0.73 hulls against 2).

**Root cause.** `FlameLeviathanDriveUrgentTrigger` (`ACTION_RAID + 3`) takes the driver's tick while he kites, dodges a
tower hazard or backs out of Ram, so `DemolisherAction` (`+ 1`) never runs. He also writes no `fl.pyrite` there, so r8's
count off that note was wrong. Counted off the barrels that landed (`dmg` 62489), a pull:

| Stacks of 5 or more lost | a pull |
|---|---|
| all | 15.8 |
| driver kiting / dodging | 2.9 / 2.7 |
| of those, him in reach and in the hull's front 120°, energy for a barrel | 1.7 (2.1 at 180°) |
| of those, dry / gunner in the catapult | 0.8 / 0.7 |

A barrel costs the drive nothing: 1,196 throws of driving demolishers against 23,647 samples without one give the same
speed after as before (median 0.99 against 1.00), as many stops (5.6 against 5.4%) and turns over 20° (31 against 27%).

**The fix** (this boss's files only). After the kite, hazard and ram branches have steered, the drive calls
`ThrowInPassing`: one barrel if his own stack stands, no barrel is in flight, the stack is down to the refresh lead, he
is in the hull's front 120° (`CAST_ANGLE_IN_FRONT`) and in the spell's 10-70 yd, and the bar has 5 energy. It issues no
move and no turn. The count of barrels in flight moved from the vehicle action to the driver's slot in the instance
state (`Mine(bot).barrels`), read by both actions, or both would refresh. The refresh at a station is unchanged. New
note `fl.pass`, new section `--passing`. The review added one exception: chased, no throw that takes the gunner's bar
under the 25 of an Increased Speed he can pay for now, since a barrel drains that bar too. Read in the code: none of the
2 throws a kite would have allowed in these 30 pulls hit it, but demolishers kite 16% of the time on a bar of 25-29.

**10-man, read in the code.** Same path: spells, costs and the aura are the same at 10, nothing keys on raid size. With
two demolisher gunners on the lifts a stack lost costs more there (a re-burst is 50 energy, two crates; the passing
refresh 5). Like the refresh at a station it ignores the reserve, so it can spend a demolisher's last 5 energy; the
next crate then fits all the same. No bot rule for a human driver: he throws his own.

**Next window should show** (`--passing`, last line, means of 30 pulls): kiting + dodging 5.6 → under 4.7 (±0.3), at
least one passing barrel a pull that lands. "In reach and in front" is what the throw missed: under 0.8 (1.7). **Back
out** if hulls lost pass 1.27 a pull (0.73), the mean kill is later than 5:04 (4:33) or demolishers turn back on over
25% of their legs (`--turns`, 20.5%).

**Not fixed, for later.** The 10.3 other stacks lost a pull are the bigger half and unread. Widening the arc to 180°
would add at most 0.4 a pull.

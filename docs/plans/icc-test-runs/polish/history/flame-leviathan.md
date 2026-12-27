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

## Round 10 (decision 444, rows 1 and 2, on `3a9b15526`)

**Read.** `w241-flame-leviathan.md` and its 30 traces (`7bb049ffc`), all by script; 38 pulls of `f43c5bc90` at 10. No
failed pull. Plan: `plans/flame-leviathan-r10-build.md`; tactic: the user's pick from the
[video study](../../../leviathan-video-study/leviathan-video-study.PLAN.md).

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

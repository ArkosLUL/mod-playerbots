# Polish log: Flame Leviathan (25-man, four towers)

Trace slug `flame-leviathan`, raid `uld`: 25-man on pools `uld1`-`uld30` (ilvl
226, design A/B/C by (n-1) mod 3), DC scenario `uld-leviathan`: the raid boards
beside the vehicle line, DC stages the fleet inside the arena and pulls. Hard
mode is all four towers, read off his `mhp` 268.9M (88.4M at 10); the report's
hard mode column stays `-`. Reader `tools/botobs/bosses/flame_leviathan.py`
(`--summary`; `--energy` ends in a `score:` line to average over a window; also
`--pyrite`, `--riders`, `--hulls`, `--vents`, `--ram`, `--fury`, `--inferno`,
`--kite`, `--adds`, `--corners`, `--rides`, `--turns`, and for this round
`--passing`), tests in `tools/botobs/tests/test_botobs.py`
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

1. A driver that kites or dodges throws no barrel: 5.6 lost stacks of 5 or more
   a pull. This round's fix; it can save 1.7 of them at most.
2. The other 10.3 lost stacks of 5 or more a pull, with the driver at its
   station, at a crate or throwing its gunner. Cause unread; r8's count off
   `fl.pyrite` missed most of them.
3. The same demolisher loads again the next wave in 32% of waves.
4. Throw misses: 49 of 292 at 25, 41 of 162 at 10; 9 of 12 at a standing boss.
5. 10-man Flame Vents: 63 channels ran full in 27 pulls, the reserve 50-180 yd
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
- 10-man on `f43c5bc90`: 29 kills of 38, clean A 7, B 8, C 6 of 10 (8/8/8 on
  `20de5e95b`); Lash on foot 42 deaths,
  Mimiron's Inferno 31, all six hulls lost in each wipe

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
help kill the adds, which the cannon takes before him. ICC plan decision 404,
2026-12-23: the refresh in passing, then the 10-man check, which is the
orchestrator's.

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

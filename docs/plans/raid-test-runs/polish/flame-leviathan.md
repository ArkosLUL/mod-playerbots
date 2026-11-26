# Polish log: Flame Leviathan (25-man, four towers)

Reader `tools/botobs/bosses/flame_leviathan.py` (`--summary` is `--mechanics`; also `--riders`,
`--hulls`, `--pyrite`, `--vents`, `--ram`, `--fury`, `--inferno`, `--kite`, `--adds`, `--corners`,
`--rides`), tests in `tools/botobs/tests/test_botobs.py` (`FlameLeviathanReader`). Design doc
`docs/raids/ulduar/flame-leviathan.md`. Older rounds: `history/flame-leviathan.md`.

## State

**Setup.** Trace slug `flame-leviathan`, raid `uld`, DC row `uld-leviathan`: the raid boards beside
the vehicle line, DC stages the fleet inside the arena and pulls. Hard mode is all four towers; the
trace shows it as his `mhp` 268.9M at 25-man, 88.4M at 10-man (every window56 pull had it; the
report's hard mode column stays `-`). 25-man: 5 each of siege engine, demolisher, chopper; 10-man: 2
each. Since `2676bc65a` the boss folder is split into state, tick and job files; only the tick writes
shared state, and state no tick refreshed for 1 s reads as missing.

**Fight model.** Everything happens from vehicles; a crewed bot is immune to his AoE, so deaths
are bots on foot after their hull died (10n: Lash from the Freya adds kills most of them once the
choppers are gone or their rear seats full). Hulls die to Battering Ram on the Pursued hull, Flame
Vents when the reserve engine misses (500 yd, every hull), Missile Barrage (no answer) and Mimiron's
Inferno. Boss damage is Blue Pyrite from the demolishers plus Systems Shutdown (riders kill his
turrets: 20 s stun at +50% damage taken, 10-18% of his health a stun at 10n). A 10n pull is a race:
wipes trail kills by 7-11% of his health at 2:00-3:00 and lose the fleet at 5-7 min. What loses it
is a demolisher out of the cycle: dead early, starved of crates, or without a gun (no throw, crate
grab or Increased Speed). Until r6 a gunner that loaded with its own crate grab in flight cost its
demolisher the gun seat for the pull (round 6). Gathering Speed makes him faster all fight. Riders
turn and reach every activated turret.

**Compositions on 6d49b57ea (window56, r5's code).**

| Design | 25n clean | 10n clean (valid pulls) |
|---|---|---|
| A | 9/10 (uld19 kill 7) | 5/6 (uld1 wipe 11) |
| B | 10/10 | 3/5 (uld2 wipe 11, uld23 wipe 10) |
| C | 8/9 (uld21 wipe 29; uld30 no valid pull) | 3/4 (uld27 wipe 12) |

25n: every kill hard mode; not polished only for uld30's missing pull and C's one wipe. 10n: 15 valid
of 55; from 18:15 local the server ran slow (lane compiles), so 10 of the 15 ran with slow bot
reactions; outside it A 2/3, B 1/2. 10n trend A 4/9 → 6/8 → 5/6, B 5/9 → 6/10 → 3/5, C 6/10 → 3/9
→ 3/4 (too few pulls to call).

**Open failures, ranked (10n).**

1. Lost gun seats (fixed r6): 10n 10 in 15 valid pulls, 25n 25 in 29; in 3 of the 5 valid wipes
   (25n uld21 lost 4 of 5 guns).
2. Flame Vents: 22-28% of hull damage in the two 10n wipes outside the slow stretch, demolishers
   dead at 3:07-4:27; r5: 63 channels ran full in 27 pulls, the reserve 50-180 yd out.
3. Lash on foot, the top death (10n valid 26 of 58): bots whose hulls died.
4. Throw misses: r5 10n 41 of 162, 25n 49 of 292; at a standing boss 9 of 12 missed.
5. Kite turn-backs: r5 A 10n 30%.
6. Who holds a gun or a rear seat (Q2, built r6): non-ranged bots held guns in 4 of 15 valid 10n
   pulls and 13 of 29 25n pulls.

**Fixes in place.**

- r1: rider cap 2/1, riders ranged DPS but never hunters, Blink/Frost Nova/Disengage/charges
  blocked on his seats, a loaded gunner unloads to its gun at shutdown. Verdict r3: holds.
- r2: a bot's turn on a turning seat goes into its seat offset (shared `ServerFacade::SetFacingTo`);
  riders attack the nearest activated turret. Verdict r3: works on A, B, C at 10 and 25.
- r3: the kite detours round fire even under Ram (margin 0 inside his Ram cast range); a rider never
  leaves stranded while its Hookshot Aura 62336 lasts. Verdict r4: works.
- r4: kite starts at the node running furthest from his bearing; a kite detour turns ≤90° or
  reroutes; a catapult passenger unloads once its demolisher is Pursued or the ram target. Verdict
  r5: works in part (A 10n turn-backs 30%).
- r5: ferry and pickup legs detour round the Inferno unless the goal is in fire's band; probe
  `fl.gunseat`; reader `--rides`. Verdict r6: works (bounced legs down 2-4x a pull, bounced rides to
  a gun 10n 20%, 25n 10%).
- r6: no catapult load while the gunner's crate grab flies or another demolisher overlaps; the tick
  deals ferries ranged DPS first, a non-ranged gunner steps off for a rider ferried to it, a
  passenger with no gun to go to gets off for an unserved raider. Verdict: next window.

**Ideas rejected.**

- r1's heading limits (turret within ±90° of his heading, a front rider held to the front pair, the
  15 s stall jump, the facing-based stranded jump), r2: riders can turn; the limit was a bot gap.
- Q1 of r1 (aim throws from behind him so riders land on rear seats), r2: with turning every seat
  reaches every activated turret, so only the landing side matters.
- Skipping the kite's fire detour while Ram's 20 s debuff is up, r3: hulls burned with him 72 yd
  away.
- Kite start at the nearest node whose leg keeps a 50-70 yd clearance from him, r4: in replay it
  still left 9-36% of starts within 90° of his bearing; the most-away node left 0-4%.
- Latching the kite detour until reached, r4 (reasoned, not run): a backward detour then shuttles on
  a ~7 s cycle instead of a tick, the same stall.

**User answers in force.** (2026-11-25) Riders kill all of his turrets, not only their own seat's
pair; riders are ranged DPS, hunters excluded (turrets inside a hunter's minimum range, r1); 2 riders
at 25 and 1 at 10, the other demolisher gunners stay and shoot down the Pyrite carriers; the throw
stays capped at 70 yd; a gunner still in the catapult when the stun starts gets back on its gun.
Riders can turn. Window 54's Q1 (time the gunner throw against the Pursued switch) was dropped;
raise it again only if the traces show it anew. (2026-11-26, r5 Q2) Ranged DPS are ferried to
demolisher guns first, a non-ranged gunner gives its gun to a ranged DPS ferried to it, and a
chopper rear-seat passenger with nowhere to go gets off once a raider on foot has no pickup (built
r6 with riders ahead of hunters, swaps only to riders, and no passenger leaving for a lower-tier
raider).

**Open questions.** None.

## Round 6 (build 6d49b57ea, window56)

**Data.** `window56-flame-leviathan-10n-job7.md` (15 valid of 55), `window56-flame-leviathan-25n-job6.md`
(29 valid of 31). All 44 valid traces through `--rides` (and the new gun seat lines), the wipes
outside the slow stretch through `--hulls`; trace scans of every `fl.gunseat` loss against the casts
before it (Grab Crate 62482, Load into Catapult 64414). Hard mode in every pull (mhp 268.9M / 88.4M).
Only uld4, uld1, uld7, uld2, uld5 10n started before the 18:15 slow stretch.

**Deaths, valid pulls, all on foot.** 10n (15): Lash 26, Inferno 10, Vents 8, Barrage 6, Ram 4,
Fury 4; wipes uld1 11, uld2 11, uld23 10, uld27 12. 25n (29): Inferno 14, Lash 10, Ram 10, Fury 9,
Vents 7, Barrage 3; uld21 wipe 29, uld19 kill 7, the rest ≤4. uld1 and uld2 10n lost both
demolishers at 3:07-4:27 to Vents (22-28% of hull damage) and Barrage.

**Previous fix (r5), by mechanic.** `--rides` per design, pickups bounced / rides to a gun bounced:
10n A 7/29, 5/24; B 7/24, 4/18; C 5/17, 2/14 (r5 50/130, 29/95); 25n A 29/118, 10/101; B 44/128,
13/112; C 35/107, 7/87 (r5 70/247, 53/222). Legs bounced a pull 10n ferry 3.1 (r5 14.4), pickup 4.1
(7.1); fire detours ferry 66 / 320, pickup 11 / 79. Rides that never reached a gun 10n 14 in 15
pulls (r5 35 in 27), 25n 53 in 29 (25 in 20): the rise is the lost gun seats below. Works.

**Failure picked: demolishers lose their gun seat.** `fl.gunseat` answered r5's probe: every gun held
30 s or more was "no gun seat", the demolisher's mechanic seat (accessory 33167) gone. uld17 25n
(`603_203`): Uldlaq's Grab Crate 62482 at 6.856, Load into Catapult at 7.559, demolisher 1534 read
no gun seat from 7.689 to the end; Uldlaq came back via a chopper and regunned 1528. Cause: Grab
Crate is a 40 yd/s missile and `spell_vehicle_grab_pyrite` (`boss_flame_leviathan.cpp`) reads
`GetCaster()->GetVehicleBase()` on landing: a gunner in seat 3 makes that the demolisher, whose
passenger 1 (the mechanic seat, not a player) it ejects, and `Unit::_ExitVehicle` unsummons an
accessory that leaves its vehicle. Over the 44 traces: 35 losses; loads within 0.5 s of the gunner's
own grab lost the seat 10 of 10, 0.5-1 s 16 of 16, 1-1.5 s 5 of 14, 1.5-2 s 0 of 9, later 4 of 338
(no grab 0 of 72). The 4 others had a second gunner's Load into Catapult hit the same demolisher
within 120 ms: 16 loads went into another demolisher, all with one within 4 yd of the gunner (<2 yd
13 of 23, 2-4 yd 3 of 39, beyond 0 of 411). A bug: the strategy intends each gunner to load into
its own demolisher.

**Second: Q2 as answered.** Gun time held by non-ranged bots in 4 of 15 10n and 13 of 29 25n pulls;
rear seats held with no free gun while a raider on foot had no pickup 266 s (6 pulls) 10n, 1690 s
(8, 1035 of it uld21's wipe) 25n.

**Fix.** `FlameLeviathanActions.cpp`: the turret action records each crate grab (crate, flight at
`ULDUAR_FL_GRAB_CRATE_SPEED` plus `_LAND_SLACK_MS` 1 s) and `LoadIntoCatapult` holds while it flies
or the crate stands free (5 s cap). `FlameLeviathanCatapult.cpp`: no load with another live
demolisher within `ULDUAR_FL_CATAPULT_STACK_YD` 4.5 yd of the gunner; `FlameLeviathanCanRide`
(Common) is the rider test. `FlameLeviathanCrew.cpp` `TickSeats`: `AssignFerries` deals `fl.ferry`
(riders, hunters, rest; sticky, then origin, then nearest gunnerless; a rider left over takes the
nearest gun a non-ranged bot holds); `DealDrops` sets `fl.drop` on a non-ranged bot gunner once its
rider's chopper is within 10 yd, and on idle bot passengers for unserved raiders (lowest tier first,
never for a lower tier); who left goes to `fl.yield` (last for pickups, never unserved, barred from
the reserved gun in `TickSeats` and `FlameLeviathanBoarding.cpp`). The passenger hops only onto a
gunnerless demolisher. Same code with a real player: humans are never told to leave or swapped off
a gun; a human passenger is ferried like a bot. No shared code. Reader `--rides` gains lost gun
seats by cause, gun time by holder, idle rear-seat time and `fl.drop` counts (tested).

**Next window should show.** `--rides`: gun seats lost 0 (10n 10, 25n 25), none "grab in flight";
rides that never reached a gun with none ≲0.3 a pull (10n 0.7, 25n 0.9); gun time "other" lower;
`fl.drop` on gunners where non-ranged bots held guns (the mechanic seat's seat 0, VehicleSeat 3077 of
vehicle 345, carries `CAN_ENTER_OR_EXIT` in `A:/WOW/dbc`); idle rear-seat time down. `--mechanics`:
more throws and stuns a pull. Outcome: no 25n wipe like uld21; 10n B and C ≥ A's clean rate.

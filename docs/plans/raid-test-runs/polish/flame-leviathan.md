# Polish log: Flame Leviathan (25-man, four towers)

Reader `tools/botobs/bosses/flame_leviathan.py` (`--summary` is `--mechanics`; also `--riders`,
`--hulls`, `--pyrite`, `--vents`, `--ram`, `--fury`, `--inferno`, `--kite`, `--adds`, `--corners`,
`--rides`), tests in `tools/botobs/tests/test_botobs.py` (`FlameLeviathanReader`). Design doc
`docs/raids/ulduar/flame-leviathan.md`. Older rounds: `history/flame-leviathan.md`.

## State

**Setup.** Trace slug `flame-leviathan`, raid `uld`, DC row `uld-leviathan`: the raid boards beside
the vehicle line, DC stages the fleet inside the arena and pulls. Hard mode is all four towers; the
trace shows it as his `mhp` 268.9M at 25-man, 88.4M at 10-man (every window55d pull had it; the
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
is a demolisher out of the cycle: dead early, starved of crates (`dry` up to 85% of its time), or
its gun empty so no throw, crate grab or Increased Speed. Gathering Speed makes him faster all
fight. Riders turn and reach every activated turret.

**Compositions on 82c682723 (window55d, r4's code).**

| Design | 25n clean | 10n clean |
|---|---|---|
| A | 5/5 (5 pools no valid pull) | 6/8 (uld13 wipe 11, uld25 kill 8; uld1, uld7 no valid pull) |
| B | 7/7 (3 pools none) | 6/10 (wipes uld2, uld17, uld26, uld29, 10-11 each) |
| C | 8/8 (2 pools none) | 3/9 (wipes uld9, uld12, uld15, uld18, uld24, uld30, 12-13; uld6 none) |

25n: every valid pull a hard-mode kill with ≤4 deaths; server freezes voided 27 pulls (orchestrator's
problem). 10n trend: A 4/9 → 6/8, B 5/9 → 6/10, C 6/10 → 3/9 (one build, not yet a regression).

**Open failures, ranked (10n).**

1. Chopper legs bounce off the Inferno dodge (r5 fix): gunners sit in rear seats while their gun is
   empty, rear seats stay full, riders who jump get no pickup. The fix skips a goal inside fire's
   band: in window55d that held for 65-73% of bounced pickups (the raider stands by the fire), 3-7%
   of bounced ferries.
2. Unboardable demolisher guns: an empty gun nobody is ferried to or regunned on for 2-4 min (uld13,
   uld9 10n, uld21 25n); `FlameLeviathanGunnerless` reads it manned, cause unknown (r5 probe
   `fl.gunseat`).
3. Flame Vents 24.5% of 10n hull damage: 63 channels ran full with nobody firing in 27 pulls (wipes
   3.5 a pull, kills 1.5); the reserve started 50-180 yd out, often the posted engine after the
   reserve was Pursued.
4. Throw misses: 10n 41 of 162, 25n 49 of 292; at 10n a throw at a standing boss (just after a stun,
   `FlameLeviathanThrowAim` takes no lead) missed 9 of 12.
5. Kite turn-backs still 30% of A 10n kite legs (uld22 55%, uld18 41%, uld13 37%).
6. Non-ranged gunners (Q2): a healer whose hull died takes an empty gun and never loads (uld18,
   uld30 10n), or sits in a rear seat with nowhere to go (uld9 10n, 3 min).

**Fixes in place.**

- r1: rider cap 2/1, riders ranged DPS but never hunters, Blink/Frost Nova/Disengage/charges
  blocked on his seats, a loaded gunner unloads to its gun at shutdown. Verdict r3: holds.
- r2: a bot's turn on a turning seat goes into its seat offset (shared `ServerFacade::SetFacingTo`);
  riders attack the nearest activated turret. Verdict r3: works on A, B, C at 10 and 25.
- r3: the kite detours round fire even under Ram (margin 0 inside his Ram cast range); a rider never
  leaves stranded while its Hookshot Aura 62336 lasts. Verdict r4: works; Inferno r5: 10n 8.8-13.2%
  of hull damage, 25n 2.7-4.7%.
- r4: kite starts at the node running furthest from his bearing; a kite detour turns ≤90° or
  reroutes; a catapult passenger unloads once its demolisher is Pursued or the ram target. Verdict
  r5: works in part on A, B, C at 10 and 25 (starts toward him 23-25% → 3-15%, stalls ≤3.9%, Ram
  share of 10n hull damage 18-22% against 17-45% in wipes, `gunner catapult` spans 1); A 10n
  turn-backs 30%.
- r5: ferry and pickup legs detour round the Inferno (`ferry:detour`, `pickup:detour`) unless the
  goal is in fire's band; tick probe `fl.gunseat`; reader `--rides`. Verdict: next window.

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

**User answers in force (2026-11-25).** Riders kill all of his turrets, not only their own seat's
pair; riders are ranged DPS, hunters excluded if the turrets sit inside a hunter's minimum range
(they do, r1); 2 riders at 25 and 1 at 10, the other demolisher gunners stay and shoot down the
Pyrite carriers; the throw stays capped at 70 yd; a gunner still in the catapult when the stun
starts gets back on its gun. Riders can turn: a Death Knight thrown onto a front seat faced the rear
turrets and killed all four alone. Window 54's Q1 (time the gunner throw against the Pursued switch)
was dropped as overtaken by the refactor; raise it again only if the traces show it anew (r5:
`gunner his seat` spans 10n median ~7 pts, 5 of 24 over 40; 25n median ~18, 4 of 10 over 40; down
from 20/35, not raised).

**Open questions.** Q2 (r5): who may hold a demolisher gun and a chopper rear seat. Recommended:
the ferry delivers ranged DPS first, and a non-ranged gunner gives its gun to a ranged DPS ferried
to it; a passenger with no gunnerless demolisher gets off when a raider on foot has no pickup.

## Round 5 (build 82c682723, window55d)

**Data.** `window55d-flame-leviathan-10n-job4.md` (27 valid of 40),
`window55d-flame-leviathan-25n-job3.md` (20 valid of 47). All 47 valid traces through `--hulls`, `--kite`, `--vents`, `--pyrite`,
`--mechanics` and the new `--rides`; frozen 10n pulls through a boss-health scan. Hard mode in every
pull (mhp 268.9M / 88.4M).

**Deaths, all on foot.** 10n (40 pulls): Lash 82, Vents 32, Ram 28, Fury 27, Inferno 25, Barrage 12;
each wipe 10-13. Of the 127 deaths in valid 10n wipes, 54 came with a chopper alive and 51 of those
had no pickup assigned. 25n (47): Inferno 28, Fury 14, Vents 12, Ram 9, Barrage 7, ≤4 a
valid pull. 10n hull damage by spell: Vents 24.5%, Barrage 22.5%, Ram 20.0%, Inferno 11.8%, Hammer
10.3%, Lash 9.7%.

**Previous fix (r4), by mechanic.** `--kite` per design, 10n / 25n: starts within 90° of his bearing
A 3/6%, B 11/10%, C 10/15% (was 23-25%); closing over 8 yd 10-15% / 11-16% (27-28%); turn-backs A
30/21%, B 10/16%, C 19/10% (28-29%); reroutes 28 / 20; stalled 1.6-3.9% (4.6-5.4%). Ram share of
10n hull damage A 21.9%, B 18.0%, C 20.7% (wipes 17-45%); Ram the top cause of the first hull lost
in 4 of 11 10n wipes (r4: 7); `gunner catapult` spans 1 (3), `fl.unload pursued` 5. Works in part.

**Failure picked: ferry and pickup legs bounce off the Inferno dodge.** uld9 10n (`603_354`): Ulddah
was thrown from demolisher 1481 at 2:14, boarded Ulddak's chopper at 2:58; Ulddak's `fl.drive` went
`ferry`, `hazard:inferno`, `ferry` every 1-2 s from 2:59 to 3:32 at ~(280, -15), 45 yd short of 1481
at (273, 31), which died at 3:35 with its gun empty since 2:14. Over all valid pulls a ferry run
ended in an Inferno dodge 388 of 618 times at 10n (63%), 612 of 1007 at 25n (61%); pickups 49% /
46%; station runs, which detour, 21% / 15%. A bounced ride back to a gun took a median 25.1 s
against 3.3 s (10n), 20.0 against 3.2 (25n); a bounced walk to a pickup 6.2 against 2.9, 5.1 against
2.3. `--rides` baseline: 10n pickups bounced 50 of 130, rides to a gun 29 of 95, rides that never
reached a gun 18 with a ferry leg (13 bounced) and 17 with none; 25n 70 of 247, 53 of 222, 12 (6) and
13. In 10n wipes a demolisher's gun sat empty with a ranged bot in a rear seat for 24% of live
demolisher time, 10% in kills. Cause: `FlameLeviathanDriveAction::Ferry()` and `Pickup()`
(`FlameLeviathanActions.cpp`) drove straight at the goal, while `HoldStation` routes through
`DetourAroundFire`. A bug: the strategy intends the ride.

**Second, probe only: unboardable guns.** uld13 10n (`603_347`): Uldhag sat in Uldhai's chopper
1:15-5:23; its demolisher 1487's gun was empty 2:11-5:25 and Uldhai never ran `ferry` after 1:17.
uld9 10n: 1487's gun empty 3:16-5:39 with Ulddah and Ulddac aboard choppers, no ferry. uld21 25n
(`603_215`): demolisher 1540's gun empty 2:14-5:19; Uldpau's chopper went `station` with Uldpap (its
gunner) aboard at 2:41, and Uldpap regunned another demolisher at 3:00. `FlameLeviathanFerryTarget`
and boarding take only guns `FlameLeviathanGunnerless` calls free, so it read them manned; the trace
cannot show the core's seat registry, and throw timing does not separate these from the 363 of 403
throws whose gun was manned again. `fl.gunseat` notes it.

**Fix.** `FlameLeviathanActions.cpp`: `Ferry`/`Pickup` take `boss` and the branch name;
`DetourToClearGoal` runs `DetourAroundFire(boss, goal, true)` unless the goal lies inside a fire's
reach + 8 yd margin, where no detour clears it (straight, as before), and the leg notes
`ferry:detour` / `pickup:detour`. `FlameLeviathanCrew.cpp` `TickSeats` sets `fl.gunseat` per driven
demolisher (gun seat passenger, else catapult passenger, `0`, or the demolisher's own guid when it
has no gun seat) and drops it to `0` once undriven; `FlameLeviathanState.h` holds it, the tick's
reset clears it. Same code with a real player: the legs belong to whoever drives the chopper; the
probe reads the core. No shared code. Reader `--rides` (helpers `fire_bounces`, `gun_seat_state`,
tested); doc updated.

**Review.** A dead demolisher kept its last `fl.gunseat` holder to the pull's end, which `--rides`
listed as a stale seat; now pruned. `--rides` no longer fails on a chopper driver without `fl.drive`
notes (a real player). Replaying `DetourToClearGoal` on window55d's bounced legs: ferries detour
(mostly turning 1.2-1.8 rad), 65-73% of pickups keep the goal in fire's band and stay straight.

**Next window should show.** `--rides`: legs bounced 10n ferry ≲100 (388), pickup ≲140 (192);
bounced rides to a gun ≲10% (10n 31%, 25n 24%); fire detours taken >0; fewer rides that never
reached a gun (10n 35). `--hulls`: no `ferry`/`pickup` driver share rising at `station`'s cost.
`fl.gunseat`: for every gun `--rides` lists, whether the core holds a bot elsewhere (stale seat), no
seat, or nothing (then the bug is in the ferry target). Outcome: fewer 10n Lash deaths with a
chopper alive, B and C 10n back to ≥6 clean; 25n still clean.

**Question Q2 (plan).** A chopper rear seat or demolisher gun goes to whoever reaches it: a healer
whose hull died sat in a rear seat 3 min with no gunnerless demolisher (uld9 10n) while a rider
walked to its death, and healers took empty guns and never loaded again (uld18, uld30 10n), ending
that demolisher's throws. Choices: keep; ferry ranged DPS first and have a non-ranged gunner give
the gun to a ranged DPS ferried to it; also drop a rear-seat passenger with nowhere to go once a
raider on foot has no pickup. Recommended: both, after this window's `fl.gunseat` reading.

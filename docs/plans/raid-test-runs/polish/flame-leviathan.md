# Polish log: Flame Leviathan (25-man, four towers)

Reader `tools/botobs/bosses/flame_leviathan.py` (`--summary` is `--mechanics`; also `--riders`,
`--hulls`, `--pyrite`, `--vents`, `--ram`, `--fury`, `--inferno`, `--kite`, `--adds`, `--corners`,
`--rides`, `--turns`), tests in `tools/botobs/tests/test_botobs.py` (`FlameLeviathanReader`). Design
doc `docs/raids/ulduar/flame-leviathan.md`. Older rounds: `history/flame-leviathan.md`.

## State

**Setup.** Trace slug `flame-leviathan`, raid `uld`, DC row `uld-leviathan`: the raid boards beside
the vehicle line, DC stages the fleet inside the arena and pulls. Hard mode is all four towers; the
trace shows it as his `mhp` 268.9M at 25-man, 88.4M at 10-man (every window56 pull had it; the
report's hard mode column stays `-`). 25-man: 5 each of siege engine, demolisher, chopper; 10-man: 2
each. Since `2676bc65a` the boss folder is split into state, tick and job files; only the tick writes
shared state, and state no tick refreshed for 1 s reads as missing. In a manual raid a human leads
and his bots follow him outside combat; once crewed, follow cannot run (`IMPOSSIBLE` all pull), so
the fight plays as in unattended runs.

**Fight model.** Everything happens from vehicles; a crewed bot is immune to his AoE, so deaths
are bots on foot after their hull died (10n: Lash from the Freya adds kills most of them once the
choppers are gone or their rear seats full). Hulls die to Battering Ram on the Pursued hull, Flame
Vents when the reserve engine misses (500 yd, every hull), Missile Barrage (no answer) and Mimiron's
Inferno. Boss damage is Blue Pyrite from the demolishers plus Systems Shutdown (riders kill his
turrets: 20 s stun at +50% damage taken, 10-18% of his health a stun at 10n). A 10n pull is a race:
wipes trail kills by 7-11% of his health at 2:00-3:00 and lose the fleet at 5-7 min. What loses it
is a demolisher out of the cycle: dead early, starved of crates, or without a gun (no throw, crate
grab or Increased Speed). A demolisher whose gunner rides his seats fires no pyrite meanwhile, so
riders rotate between demolishers (r7). Gathering Speed makes him faster all fight. Riders turn and
reach every activated turret.

**Compositions on 6d49b57ea (window56, r5's code).**

| Design | 25n clean | 10n clean (valid pulls) |
|---|---|---|
| A | 9/10 (uld19 kill 7) | 5/6 (uld1 wipe 11) |
| B | 10/10 | 3/5 (uld2 wipe 11, uld23 wipe 10) |
| C | 8/9 (uld21 wipe 29; uld30 no valid pull) | 3/4 (uld27 wipe 12) |

25n: every kill hard mode; not polished only for uld30's missing pull and C's one wipe. 10n: 15 valid
of 55; from 18:15 local the server ran slow (lane compiles), so 10 of the 15 ran with slow bot
reactions; outside it A 2/3, B 1/2. 10n trend A 4/9 → 6/8 → 5/6, B 5/9 → 6/10 → 3/5, C 6/10 → 3/9
→ 3/4 (too few pulls to call). The manual 25-man pull (2026-12-01): kill at 6:06, 1 death.

**Open failures, ranked (10n).**

1. Flame Vents: 22-28% of hull damage in the two 10n wipes outside the slow stretch, demolishers
   dead at 3:07-4:27; r5: 63 channels ran full in 27 pulls, the reserve 50-180 yd out.
2. Lash on foot, the top death (10n valid 26 of 58): bots whose hulls died.
3. Throw misses: r5 10n 41 of 162, 25n 49 of 292; at a standing boss 9 of 12 missed. Manual pull 3
   of 15, one at a standing boss its only death (Starfall on foot, 0:55).
4. Drive turn-backs (fixed r7): 40% of all drive legs within 1 s of the leg before over 30 25n
   traces of 2026-11-29, 61% of station and ferry detour legs; manual 38%. Kite r5 A 10n 30%.
5. Riders from the same demolishers (fixed r7): manual, two gunners made 10 of 16 loads; `--pyrite`
   at 0 stacks theirs 68% and 52%, but 61% and 19% for demolishers that sent 2 and 3.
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
  passenger with no gun to go to gets off for an unserved raider. Verdict r7: gun seats lost 0 in
  the manual pull and the 30 25n traces (window56 25 in 29); ferry order and drops not yet judged.
- r7: a fire detour keeps its side; riders rotate by demolisher (fewest sends, then longest ago,
  6 s cap on waiting); only a bot's chopper is a pickup. Verdict: next window.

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
raider). (2026-12-01, manual notes) Riders swap between demolishers from wave to wave; the whole
cycle from catapult to the chopper ride back to a demolisher must work with a real player in the
raid (r7).

**Open questions.** Runner follow (r7 Q1, below).

## Round 7 (manual raid 2026-12-01, pre-merge build)

**Data.** The user's manual 25-man pull `603_1_flame-leviathan_1796118888.ndjson` (he drove a
chopper, his bots crewed the rest; hard mode, kill at 6:06) through `--mechanics`, `--rides`,
`--pyrite`, `--hulls`; for the oscillation, the same pull and 30 unattended 25n traces of 2026-11-29
(all hard mode) through a turn-back scan, then `--turns`. No FL report in window 106.

**Deaths.** Manual: 1, Starfall on foot at 0:55 after his throw missed a standing boss (open
failure 3).

**Previous fix (r6), by mechanic.** `--rides` gun seats lost: manual 0, 30 25n traces 0 (window56
25 in 29), none "grab in flight". Works. Ferry order and `fl.drop` not judged on one manual pull.

**Note 1-2 (oscillation, follow): the fire detour, not follow.** Follow's action reads
`IMPOSSIBLE` on every crewed bot all pull; before the pull, following him, bots made 3 turn-backs in
555 move steps. In the pull, 38% of drive legs turned back more than 120° on the leg before within
1 s, by branch mostly `station:detour` and `ferry:detour`: `DetourAroundFire` re-fanned from the new
bearing each tick and the two sides of a trail traded places as the hull moved. One ferry
(Soulrot's passenger) stood 27 s. The 30 unattended traces show the same: 39.7% of legs, 61% of
station and ferry detour legs, so test runs do not miss what a following raid does here.

**Note 3 (same riders).** Manual: two gunners made 10 of 16 loads; `--pyrite` has theirs at 0
stacks 68% and 52% of the pull, but one that sent 2 at 61% and one that sent 3 at 19%, so loads
alone do not set the dry share (review). Cause: `FlameLeviathanWantsCatapult`
checked only the gunner itself, never who rode before, so any ready gunner loaded until the cap
filled.

**Note 4 (whole cycle).** Throw, landing, turret kills, shutdown jump and pickups ran; 3 of 15
throws missed (open failure 3). Bug: `FlameLeviathanPickupValid` took any chopper with a free rear
seat, the user's included: one bot sat 47 s in his rear seat and one 206 s, never back on a gun,
and demolisher 3356, its gunner gone, died Pursued without Increased Speed.

**Fix.** `FlameLeviathanActions.cpp`: `DetourAroundFire` ranks the fan by the side last taken
(`_detourSide`; the other side needs a leg more than `ULDUAR_FL_DETOUR_SIDE_STEPS` 2 fan steps
tighter), the side lapsing after `_SIDE_HOLD_MS` 3 s without a detour or a goal shift of
`_GOAL_SHIFT` 15 yd.
Replayed closed-loop over 889 detour runs in 13 traces: turn-backs station 28172 → 4285, ferry 1193
→ 29, pickup 161 → 23, same median time to goal. `FlameLeviathanCatapult.cpp`:
`FlameLeviathanCatapultTurn` (No/Wait/Go) replaces `FlameLeviathanWantsCatapult`; ready bot gunners
queue by their demolisher's sends this pull, then last send, then guid (`catapultSends`,
`catapultLastSend` in the state, written in `ClaimSeat`); `LoadIntoCatapult` loads on Go or after
`ULDUAR_FL_CATAPULT_TURN_WAIT_MS` 6 s of Wait. `FlameLeviathanCrew.cpp`: a pickup needs a bot
driver. Same code with a real player: a human gunner never queues and his loads count as no send;
his chopper is no pickup, while he is picked up like a bot. No shared code. Reader: `--turns`;
`--mechanics` loads by demolisher and next-wave repeats; `--rides` human-chopper rides, out of the
leg figures (tested).

**Next window should show.** `--turns`: turn-backs well under 40% of legs, `station:detour` and
`ferry:detour` down 80% or more. `--mechanics`: "loading again in the next wave" near 0, loads
spread over all five demolishers at 25n; `--pyrite`: dry share more even across demolishers; no
loss in throws or stuns a pull. In a manual pull, `--rides` human-chopper rides 0.

**Points to navprobe.** None.

**Q1: change the runner so bots follow a master in the raid?** On this fight no: follow cannot run
while crewed, and unattended traces turn back as often as the manual pull. Recommended: no runner
change on Flame Leviathan's account; leave it to bosses fought on foot, where a following master
could pull bots off their spots.

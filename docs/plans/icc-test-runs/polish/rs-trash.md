# Polish log: Ruby Sanctum trash (25-man normal)

Trace slug `rs-trash` for every pack, raid `rsn` (never `rsh`: heroic is the same), DC scenarios `rs-trash-b`,
`rs-trash-e`, `rs-trash-f` and `rs-trash-g`, one job each. Pools `rsn1`-`rsn30` (design A/B/C by (n-1) mod 3) in the gear
`icch` wears, 2 tanks and 5 healers at 25. Reader `tools/botobs/bosses/rs_trash.py`, which also judges kill or wipe,
since such a trace never ends as a kill; tests in `tools/botobs/tests/`. Mechanics, duties and probes:
`docs/raids/ruby-sanctum/trash.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic table with
its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/trash.md`.

## State

**Fight model.** B: a Commander, two Invokers, two Assaulters; his Rallying Shout 5-8 s in strengthens every mob within
20 yd of him, so he is dragged out first. E: an Assaulter and two Invokers, whose Flame Wave only a silence stops. F: two
Assaulters with Shockwave cones and an Invoker. G: two Elites that stun their tanks. No sleep, stun, fear or polymorph
works on any of them. The other four packs play like one of these.

**Status.** Never pulled. Rebuilt without cheats in `321f47478`; the live server has run that code since the build of
2026-12-24 23:30.

**The first pulls must show** (25N): on B nobody in the Commander's reach at the first shout, no Flame Wave hit, the
Commander dead last (`--shouts`, `--waves`, `--pack`). For DC's rows: the whole pack comes at once, and after a wipe the
dead mobs are back and the next pull holds the whole pack.

**Open failures, fixes in place, tried and rejected.** None yet.

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 9: the second tank drags the Commander out before
his first shout, the pack dies first, he dies last. 13: trash is test-pulled too. No Death Grip or root on a straying mob
and a kicker elected per cast: the lane's choices, told to the user, who hasn't objected.

**Open questions.** None.

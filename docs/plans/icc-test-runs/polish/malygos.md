# Polish log: Malygos (25N)

Trace slug `malygos`, raid `eoe` (25N, pools eoe1-eoe30, ilvl 213, design
A/B/C by (n−1) mod 3), DC scenario `eoe-malygos`: the raid drops at the
entrance's landing point and the main tank uses the Focusing Iris. Comps: 25
2 tanks, 5 healers. Reader `tools/botobs/bosses/malygos.py` (`--summary` runs
`--breath` and `--aggro`; `--guide` for the decision 354 tactics, `--sparks`,
`--brake`, `--tricks`, `--deaths`, `--speed` for the speed kill), tests in
`tools/botobs/tests/test_malygos.py`. Mechanics and decisions:
`docs/raids/eye-of-eternity.md`. Map 616 has no navmesh, vmaps or terrain:
every spot comes from the floor tiers in the boss doc, never navprobe.

## State

Two Phase 1s: the normal one, and the speed kill behind
`Playerbots.MalygosSpeedKill` (default 0, header key `malygos-speed-kill`).
Pulls of the two never share a window or a verdict.

### Normal Phase 1

**Fight model.** P1 to 50%: Arcane Breath (60072, 56272 at 10) is a 60°,
40 yd cone on his victim; its 5 s aura then explodes (61079, 56279) for
about 20k on every ally within 10 yd of each carrier, summons included. He
lands on one of four bearings (−135.95°, +46.51°, +134.45°, −44.60°) and the
layout rotates onto it: tank +46, stack +12 (clamped to 15 yd from him),
hunters −14, grip DK +4.5, flank spot +12 and 24 yd to his left. Power Spark
corpses carry 55852 for 60 s, pulsing 55849 (+50% damage) within 8 yd. P2 and
P3 deaths are Arcane Storm (61694), unavoidable, and Vortex. Floor: 266.10
out to r 29, 267.25 from 30.5 to 47.5, 268.25 to the 55.5 edge.

**Compositions on `d8e1b007f`** (30 pulls, one per pool): 28 kills, clean A
10, B 7, C 10, so B is not done (eoe8 wipe 29 deaths, eoe17 kill with 8, eoe23
wipe 30). Median 6:35, one death. The 10-man check is still to come.

**Open failures**, by pulls missed on `d8e1b007f`:

1. **A summon takes the breath and blows up on the raid** (5 of 30, both
   wipes): Treant in eoe8, eoe23 and eoe25, Army of the Dead ghoul in eoe3,
   Shadowfiend in eoe12, 21 of the raid hit each time between 0:18 and 0:37.
   Nothing holds those summons back in P1. Not fixed in round 2, which may
   not change the normal Phase 1. Recommended: hold Force of Nature, Army of
   the Dead and Shadowfiend while he can breathe, and keep them for the
   Nexus Lords.
2. DPS threat cap 19/30, mostly a moment in the first 10 s after landing.
3. Pool shift 3/27, off-tank on the flank 2/30.

**Fixes in place:** round 1 (worked: 24 to 28 kills, Tricks 22/22, aggro
holders 6/6, off-tank on the flank 28/30): flank spot for the off-tank,
breath carriers and stray victims; DPS threat brake 90/80% (`malygos.brake`);
Tricks only onto the main tank; damage dealers into Power Spark pools; tanks
off grip duty. Round 2, untested: the brake ends at 50%.

**Rejected:** the flank on his right (clockwise): a breath there would have
caught a stack member in 4.7% of P1 samples against 4.1% on the left. Victim
walks to the tank spot (the old rule): it dragged the cone through the stack.

**User answers in force** (decision 354, `icc-test-runs.PLAN.md`): (a)
non-tank damage dealers shift into a Power Spark pool near him, the corpse
moved up to 5 yd toward him, only outside the breath cone and 15 yd from the
tank spot, in melee reach for melee; casters take one out of melee reach
without the melee; healers, tanks, the grip DK and hunters stay put. (b) The
off-tank stands on a flank spot about 24 yd from the stack. (c) In P1 DPS
threat stops at 90% of the main tank's (lane may tune). (d) Tricks of the
Trade only onto the main tank. (e) Anyone but the main tank who takes the
breath or holds his aggro goes to the flank spot until the explosion is over.
2026-12-24: the threat brake ends at 50%.

**Done rule:** the general one (8 of each design's 10 pulls clean, then the
10-man check), with every `--guide` check passing in every pull it applies
to.

### Speed kill

Built in round 2, never pulled. How it runs: the boss doc's "P1 — the speed
kill"; why and against what: `docs/plans/malygos-speed-kill/`.

**The user's, not to retune:** 1 health before Phase 2; three pools or more
before the burn; Bloodlust and every damage cooldown, melee included, in the
burn; cooldowns of 90 s or less from the pull; sparks collected from the
start; without a Death Knight or two warlocks the normal Phase 1, said to a
real player in raid chat. Built from the plan without its ideas for a burn that
falls short: those go to the user first.

**Compositions:** at 25 every design has two or three Death Knights and three
warlocks; at 10 all have three warlocks but only A a Death Knight, its
off-tank, so B and C play the normal Phase 1.

**Done when** 8 of 10 pulls per design are clean kills with four pools or more
at the burn (three with two warlocks), no spark reached him before 50%, and at
25 he enters Phase 2 at 1 health in most pulls.

**Rejected** (in the planner model, Round 2): the pool spot at 16 yd (sparks
freed there reach his 12 yd in a second); freeing all sparks in one second;
gripping again from 16-17 yd (spends the grip the next spark needs).

**Open questions:** none blocking.

## Round 2

**Read:** `w202-malygos.md` and its 30 traces (`616_61`-`616_90`), the core's
`boss_malygos.cpp`, `spell_warl_banish`, `spell_dk_death_grip`, and the plan.

**Round 1's verdict** (`d8e1b007f` against `9aed8c1b4`): A 10 (8), B 7 (9), C 10
(7) clean; 28 kills (24). Deaths by mechanic: Arcane Storm 50 (15 pulls), Arcane
Breath explosion 39 (2 pulls), Arcane Barrage 6, Arcane Breath 4, Vortex 3,
melee 2. Its back-out conditions did not trigger.

**Found on the way:** the explosion that wiped eoe8 (0:33) and eoe23 (0:18) was
a druid's Treant's, the main tank being 34 and 22.6 yd from the stack
(`616_67`, `616_82`). `--breath` and `breath carriers out` now count summons.

**Built:** the speed kill, whole (user order, no failure picked). New
`Util/EoEEncounter_SpeedKill`, `Util/EoESpeedKillSparks.cpp`,
`Util/EoESpeedKillState.h`, `Action/EoEActions_SpeedKill`; one gate,
`MalygosSpeedKillRuns`; three live multipliers; `e.Tick` now also between pulls
for the raid chat line. Shared: the setting in `PlayerbotAIConfig` and the conf
file, the header key in `RaidObsConfig.cpp`, texts 30015-30022 in
`2026_12_24_99_ai_playerbot_eoe_texts.sql`. With it off only the brake changes.

**Fixed in review** (read from the code, no pull): a warlock cast Banish again
the moment his own landed, on an order up to 50 ms old, and so ended it 1.5 s
later, in a loop; a fetch lost its grip once the next warlock was casting;
ranged spent cooldowns on the freed sparks before the burn. Smaller: the release
waited for real players on the pool spot; a breath carrier kept his duty; taunts
were held with the damage; bots shot banished sparks after a fall back; the
gripper could spend his GCD while the spark flew.

**For the user:** Shadowfiend, Army of the Dead, Force of Nature, Feral Spirit
and Fire Elemental stay banned in the burn, though the order was "we need
everything". They cannot reach him in the air, and one that takes the breath
blows up on the raid.

**Planner checked against a model, not the game** (scratch Python: spark
timers, walk speed 4.8-6.0 yd/s, 5% resists, cooldowns, runes; 100 pulls a
setup). 25 with two Death Knights: 88 burned with four pools, 11 with three,
median 2:37, 0.1 sparks a pull reaching him; three Death Knights better; two
warlocks 91 with three pools at 2:03; 10 with one Death Knight 78 with three or
more, 0.6 sparks a pull reaching him. Expect worse in the game.

**New spots** (r from centre, all on the flat 266.10 tier; navprobe cannot
answer map 616), for the four bearings in State's order:

| | tank r 23 | pool r 18 | hunters r 28 | flank r 25 |
|---|---|---|---|---|
| −135.95° | (754.78, 1324.27) | (754.09, 1283.27) | (753.93, 1273.27) | (779.39, 1300.85) |
| +46.51° | (755.00, 1278.28) | (753.92, 1319.26) | (753.66, 1329.26) | (729.40, 1300.61) |
| +134.45° | (777.39, 1301.05) | (736.40, 1301.44) | (726.40, 1301.54) | (754.16, 1276.27) |
| −44.60° | (731.40, 1301.11) | (772.39, 1301.40) | (782.39, 1301.47) | (754.22, 1326.27) |

**Next window must show**, setting on and the server's Banish fix live, 25N and
10N: `speed kill ran` everywhere but 10N B and C, which note `malygos.sk.back
why=knight`; no `why=early` and refreshes within 600 ms; Banishes at the pool
spot holding `at=spot`, none cut short in a grip's flight; four pools at the
burn; 1 health at the adds. Setting off: the threat brake silent below 50% and
nothing else different.

**Back out or retune if:**

- `why=early` shows, or refreshes land over 600 ms late:
  `SPEED_KILL_REFRESH_LAG_MS` 200 to 350 for the first, to 100 for the second.
- Sparks reach him at the release: `SPEED_KILL_RELEASE_GAP_MS` 1500 to 2500.
- Sparks reach him while collecting: pool spot −18 to −20, knights with it.
- He passes 50% before the burn: `SPEED_KILL_STOP_HEALTH_PCT` 55 to 57.
- `back why=banish`: the server's fix is missing, no bot change.

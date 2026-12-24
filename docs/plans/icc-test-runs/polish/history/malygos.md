# Polish history: Malygos

Older rounds of [the polish log](../malygos.md), oldest first.

## Round 1 (build d8e1b007f, first fix)

**Read:** the `9aed8c1b4` window report (30 pulls) and all 30 traces with
scratch readers, then the new reader's `--guide` on every pull.

**Deaths by mechanic:** Arcane Breath explosion 61079 84 (7 pulls), Arcane
Storm 61694 56 (16 pulls, median 5:54), Arcane Breath 60072 45 (5 pulls),
Vortex 12, melee 7, Arcane Barrage 3, Arcane Shock 1.

**Failures and causes** (code at `ef207241e`):

1. **Off-tank in the stack** (30/30). `MalygosTargetAction` puts a tank on
   the boss and the old layout parked him on the stack; his threat from
   there took Malygos, and the cone turned onto the raid.
2. **Tricks onto melee** (30/30). The main tank is 34 yd from the stack,
   past Tricks' 20 yd, so `TricksOfTheTradeTargetValue`
   (`RogueValues.cpp:41-44`) fell through to the highest attack power melee
   DPS (`:46-72`), who then held him.
3. **DPS over the tank** (29/30): nothing capped DPS threat in P1.
4. **Stray victims walk through the cone** (20/20).
   `EoEActions_Shared.cpp:39` made any victim the tank
   (`aggro.mainTank || aggro.victim`), walking it to the tank spot, and
   `Phase1NotBossTank` (`EoEDefinition_Malygos.cpp:33`) freed it from the
   movement block.
5. **Carriers explode in the stack** (20/21). No rule moved a breathed bot:
   a melee caught behind the tank blew up 0-4 yd from the stack, catching 20
   (13 died in the 40% wipe).
6. **Pools out of reach** (8/25): 9 of 39 gripped corpses lay 8.4-16 yd off
   the clamped stack. Tanks also did 11 of 91 grips (melee DKs 80).

**Fix:** as in State, all EoE code: `EoEEncounter_Malygos.cpp`
(`ResolveMalygosP1Hold`, `FindPowerSparkPool`, the brake),
`EoEActions_Shared.cpp`, `EoETriggers`, `EoEMultipliers`,
`EoEDefinition_Malygos.cpp`, `EoEStrategy` (now forwards `OnTick`),
`EoEData.h`. No shared code.

**New spots** (r from centre, tier): flank (762.45, 1275.68),
(745.24, 1326.49), (728.86, 1293.03), (779.79, 1309.94) for the four
bearings in the order above, each r 26.8 on 266.10, 2.2 yd inside its step,
24.0 yd from the stack spot and 41.6 from the tank spot. Pool spots move with
each corpse, capped at r 47 (inside the 267.25 tier's 47.5 step).

**Next window must show:** every `--guide` check passing where it applies;
`malygos.brake` latching on damage dealers in P1; `malygos.spot` jobs
`flank` for the off-tank and `breath` or `aggro` only briefly; no Arcane
Breath deaths in the stack; clean kills at least as many as A 8, B 9, C 7.

**Back out if:**

- A damage dealer is still his victim in P1 in more than one pull: lower
  `MALYGOS_THREAT_CAP` to 0.85. If P1 runs over 15% longer than on
  `9aed8c1b4` with no DPS victim, raise it to 0.95.
- A breath at the flank catches a stack member: move the flank up to 5 yd
  further round (counter-clockwise), staying inside r 29.
- Pool shifts put a damage dealer in the cone or under an explosion: drop
  `POWER_SPARK_POOL_SHIFT` to 3.
- A healer sent to the flank as a stray victim (41.6 yd from the tank spot,
  past `HealDistance`) costs a main tank death: ask about keeping healers on
  the stack.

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

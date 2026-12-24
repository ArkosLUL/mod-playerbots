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

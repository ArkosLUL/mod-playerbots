# Polish log: Malygos (25N)

Trace slug `malygos`, raid `eoe` (25N, pools eoe1-eoe30, ilvl 213, design
A/B/C by (n−1) mod 3), DC scenario `eoe-malygos`: the raid drops at the
entrance's landing point and the main tank uses the Focusing Iris. Comps: 25
2 tanks, 5 healers. Reader `tools/botobs/bosses/malygos.py` (`--summary` runs
`--breath` and `--aggro`; `--guide` for the decision 354 tactics, `--sparks`,
`--brake`, `--tricks`, `--deaths`), tests in
`tools/botobs/tests/test_malygos.py`. Mechanics and decisions:
`docs/raids/eye-of-eternity.md`. Map 616 has no navmesh, vmaps or terrain:
every spot comes from the floor tiers in the boss doc, never navprobe.

## State

**Fight model.** P1 to 50%: Arcane Breath (60072, 56272 at 10) is a 60°,
40 yd cone on his victim; its 5 s aura then explodes (61079, 56279) for
about 20k on every ally within 10 yd of each carrier. He lands on one of four
bearings (−135.95°, +46.51°, +134.45°, −44.60°) and the layout rotates onto
it: tank +46, stack +12 (clamped to 15 yd from him), hunters −14, grip DK
+4.5, flank spot +12 and 24 yd to his left. Power Spark corpses carry 55852
for 60 s, pulsing 55849 (+50% damage) within 8 yd. P2 and P3 deaths are
Arcane Storm (61694), unavoidable, and Vortex. Floor: 266.10 out to r 29,
267.25 from 30.5 to 47.5, 268.25 to the 55.5 edge.

**Compositions on `9aed8c1b4`** (30 pulls, one per pool): 24 kills, clean A
8, B 9, C 7, so not done. Six wipes: three in P1 at 87-91% inside 1:50, two
at 50-54%, one at 40% after 10:51. Five began with the cone turned onto the
stack (the off-tank's threat in four, a melee after Tricks in one); the 40%
wipe lost 13 at 0:25 to a breathed melee blowing up in the stack.

**Open failures**, by pulls missed on `9aed8c1b4` (`--guide`, applicable
pulls): off-tank on the flank 30/30; Tricks on the main tank 30/30; DPS
threat cap 29/30; aggro holders to the flank 20/20; breath carriers out
20/21; pool shift 8/25. All six predate their fix; round 1 is untested.

**Fixes in place** (round 1, untested): flank spot for the off-tank, breath
carriers and stray victims (`ResolveMalygosP1Hold`, `malygos flank` at
`ACTION_EMERGENCY + 1`, forced walk); DPS threat brake 90/80% of the main
tank's threat (`malygos.brake`); Tricks zeroed unless onto the main tank;
damage dealers into Power Spark pools; tanks off grip duty; the P1 movement
block now exempts only the main tank.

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

**Done rule:** the general one (8 of each design's 10 pulls clean, then the
10-man check), with every `--guide` check passing in every pull it applies
to.

**Open questions:** none blocking. Watch whether the off-tank pulls him from
the flank (his threat there is not braked) and whether a breath on several
bots stacks their explosions on the off-tank at the flank.

## Round 1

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

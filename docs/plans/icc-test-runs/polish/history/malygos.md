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

## Round 3

**Read:** `w216-malygos-25n-job3.md` with its 30 traces (`616_64`-`616_93`,
`17981193*`), `w216-malygos-10n-job4.md`, `w217-malygos.md` (56 traces, 30
valid), `boss_malygos.cpp`, `Spell::EffectPullTowards`.

**Round 2's verdict:** the brake ending at 50% did what it should, and the
normal Phase 1 lost nothing (29 kills against 28). The speed kill ran in all 30
and kills whenever it burns (24 of 24); it burns too seldom with four pools.
Its Banish refreshes were on time, its back-out for sparks reaching him while
collecting (pool −18 to −20) triggered.

**Deaths by mechanic**, 25 speed kill: Arcane Storm 94 (5 pulls), Arcane Breath
14, Arcane Barrage 10, the explosion 7.

**Why sparks reached him** (`--speed`, positions at each grip):

- **Grips flew past him.** Death Grip pulls in a straight line at about 30
  yd/s; from ±45° to the pool spot that passes about 6 yd from him, and he takes
  the buff within 12. Of 46 grips passing within 8 yd, 21 fed him inside 1.5 s
  and 12 were noted as missed; of 105 that stayed 12 yd clear, none did. All
  the bad ones came from the tank's side.
- **Banish where they walk aimed too near**: `PlanWalking` clamped to 15.5-22 yd
  and the Banish landed at a median 13. 50 of the 62 on the tank's side were
  lost.
- **A loose spark does not stand still in a Vortex** (the plan said so): 9 of 9
  walked all 16 s, one from 103 yd to 11. Nobody banished those beyond 27 yd.
- **He lands on held sparks.** Every Vortex ends on the centre, but the regrip
  measured from where he had parked, up to 12 yd toward the tank. 12 sparks
  held at the pool spot lay 10-13 yd from the centre when he landed. A renewal
  with no Chains and no second warlock lets one drift 4-7 yd.

**Built** (user order 414 d-g):

- d: no grip whose flight passes within 14 yd of him unless it only moves away;
  a side place for sparks from the tank's side; Banish at 22-30 yd; before a
  Vortex every loose spark banished; regrip under 16 yd from him or the centre;
  a rune kept for Chains; at the release, sparks no ready grip can bring stay
  banished.
- e: `why=sparks` is gone; from 5:00 after the landing the release needs no
  number of pools.
- f: `MalygosHoldsSummons` and `malygos summon`, both strategies.
- g: 25 players only, conf text with it.

Reader: `--speed` and `sparks kept from him` name each spark's side, new checks
`grips clear of him` and `summons for the Lords`. Fixed: it took the speed
kill's bearing from where he was at his first lost health, 90° off in about ten
pulls, and failed `off-tank on the flank` for it (16 of 30; now 6, all of them
pulls that fell back).

**Planner model** (scratch Python, 160-300 pulls a setup; the old rules in it
lose 3.7-3.9 of 6.5 sparks a pull, the window 3.1 of 5.8). New rules, three
Death Knights: 96% with four pools, 0.2 sparks a pull reaching him, burn at
2:37. Two: 61% with four and the rest three but for a few, 0.7, 3:16. Expect
worse in the game.

**New spots** for the four bearings in State's order, all on the 266.10 tier.
navprobe cannot answer map 616; bots stood at r 20-25 all round in the traces of
both windows. The side places are for him on the centre and move with him,
within r 28; forward stands are capped at r 40, where every 30° sector has
samples.

| | pool r 20 | knights r 21 | side places r 23.5 |
|---|---|---|---|
| −135.95° | (754.06, 1281.27) | (754.04, 1280.27) | (733.85, 1289.86), (774.55, 1289.18) |
| +46.51° | (753.87, 1321.26) | (753.84, 1322.26) | (774.43, 1313.55), (733.74, 1312.48) |
| +134.45° | (734.40, 1301.46) | (733.40, 1301.47) | (742.84, 1321.73), (742.45, 1281.03) |
| −44.60° | (774.39, 1301.41) | (775.39, 1301.42) | (766.29, 1281.00), (766.00, 1321.70) |

**Next window must show**, setting on, 25: no `back why=sparks`; `grips clear of
him` passing everywhere; `to=side` grips followed by a `hold` within 3 s; far
fewer sparks reaching him than 92 of 175, the tank's side no worse than the
pool's; four pools at most burns. Either setting: `summons for the Lords`
passing, no explosion by a summon, `malygos summon` casting in P2.

**Back out or retune if:**

- Sparks gripped to a side place still reach him: `SPEED_KILL_SIDE_DISTANCE`
  23.5 to 26.
- Death Knights reach the side place too late (`grip` under 24 yd from him):
  `SPEED_KILL_FORWARD_FROM` 70 to 85.
- A Banish where they walk is late or out of reach: `SPEED_KILL_WALK_BANISH_NEAR`
  and `FAR` 22/30 to 20/26.
- Melee lose damage before 55%: pool spot −20 back to −18, knights to −19,
  `SPEED_KILL_MELEE_SLIDE` 7 to 5.
- Burns from 5:00 leave him over 30%: a question for the user, not a retune.

## Round 4 (2026-12-25)

**Read**: `g-predict.PLAN.md` part 3; no new window. Phase 1 of the 30 valid
normal pulls at 25 of `9bf26f496` and the 30 of 2026-12-21, and of the 30 speed
kills and 30 normal pulls at 10 of `d0bdaba21`. 26 of the 56 on `9bf26f496`
froze 4-5 s and are left out.

**Asked**: heals ahead of Arcane Breath on his tank, for raids in lower gear,
unless a replay shows they save nobody.

**Replay**, as in Sartharion's Round 6 ([log](sartharion.md), scale included:
health 88% at item level 200, 73% at 183). His breath from its cast's start, the
explosion from its aura and his swings counted.

| Main tank dead in Phase 1, without / with heals ahead | 213 | 200 | 183 |
|---|---|---|---|
| normal, 25, 60 pulls | 2 / 2 | 3 / 3 | 5 / 5 |
| speed kill, 25, 30 pulls | 0 / 0 | 0 / 0 | 1 / 1 |
| normal, 10, 30 pulls | 0 / 0 | 0 / 0 | 0 / 0 |

The same with healing 20 and 40% weaker, healers slow to answer, no 25% button,
floors 25-70% and 0-2 healers ahead. Why:

- The breath's cast is 1.0 s, less than any heal, so an answer starts late.
- He was at full health before 93-98% of the breaths: a heal ahead has nothing
  to add.
- He died to a breath over his whole health (33-37k after a Power Spark), to
  two or more carriers blowing up at once or to an Arcane Storm on top, not
  between two heals.
- The explosion on him alone comes 5 s after the breath, and ordinary heals had
  him up by then.

**Decided**: left out in both Phase 1s; no strategy code changed. A heal ahead
would have cost 1-1.5 casts a minute at 213.

**Reader**: `--ahead`, `--ahead --window`: tank deaths to the breath, the health it
left, a cast heal under way, each beside the older builds' figures.

**Figures to compare** (`--ahead --window`): no tank dead within 4 s from 60% or
more in any set; the breath left him, lowest tenth and lowest, 39% and 21% on
`9bf26f496`, 45% and 18% in the speed kills, 63% and 37% at 10.

**Take it up again** if a pull shows him dead to a breath from under full health
with no cast heal under way.

## Round 5 (2026-12-25)

**Read:** the 47 pulls of `7a4835dc6` with the setting on (`616_66`-`616_340`,
stamps 1798192854 to 1798194768), an analyst's report on them, `spell_dk.cpp`,
`spell_warlock.cpp`, the spell data of Banish and Chains of Ice.

**Round 3's verdict** (speed kill): no `why=sparks`, no grip past him, no summon
before the Lords: met. Sparks reaching him 46 of 233, from 92 of 175: met. Four
pools at most burns: A only (12 of 18, B 5 of 13, C 4 of 14). Tank side no worse
than the pool's: not met. Its back-outs' counts are there (15 of 94 sparks
gripped to a side place later reached him, 18 of 96 side grips came under 24
yd), but the causes below explain the losses, so no constant moved. Round 4
changed no code.

**What keeps 31 of 45 burns past the third Vortex:** the fourth spark, every
time. Health, the 12 s rule and the raid's places block none.

- 12 of 31 had lost one of the first three. **The cause of the largest group:**
  a renewal before a Vortex skipped Chains of Ice because the aura of an older
  one was still there. It slows 95% and loses 10% each second, so after 2 s it no
  longer holds:

  | At the renewal | renewals | lost 4 yd or more |
  |---|---|---|
  | a new Chains | 131 | 5 |
  | Chains 2-10 s old, a knight in reach | 12 | 9 |
  | none, no knight in reach (side places) | 6 | 5 |

- In 17 of the other 19 the fourth came with three warlocks holding and too few
  grips ready (19 of 31 had none). Nobody restrained it, so the raid killed it
  off the spot or it reached him.
- 24 of 31 released within 3 s of the landing, 17 with three pools or fewer:
  after a Vortex the code waited for a fourth only while one was already walking.

**The warlock deaths:** `616_190`, `616_279`, one breath on the whole clump. The
tank's first Taunt only drew level with the damage dealers, and one at 90% kept
swinging and passed him.

**Built**, speed kill only:

1. Chains count while they slow 80% or more. A renewal under 16 yd from him waits
   for Chains or a second warlock until 6.5 s before the Vortex. A knight steps
   up to 8 yd (5.4 for a side place): the only new walk, for sparks he cannot
   reach from his place.
2. A loose spark with no free warlock: the holder of the spark nearest him on the
   pool spot banishes it, which frees his own, and the raid kills that one.
   Replayed on the 31 late burns (positions up to the swap only): a swap in 19,
   10 of them for a release before the third Vortex; 14 of the 24 that burned
   with three pools or fewer get one.
3. After a Vortex that came 30 s or more into the hold (was 40) it waits for four
   until 15 s before the next, then takes three; with a pool among the three and
   no spark walking, at once. 14 of 45 pulls reached 55% 0-5 s before the second
   Vortex: that one must not count, or six of the late burns would have gone
   with three before the third. A pool counts with 25 s left, was 30.
4. Threat brake 50/40% for 20 s after he lands.
5. With a pool up, a spark held off the pool spot is fetched even while another
   walks in: the pool's 60 s are running.

Reader: `--speed` names spent sparks and the renewals that lost ground.

**New stands** (z 266.10, r 19.4; they move with him): a knight chaining at a side
place, for the four bearings in history's order: (749.21, 1282.57), (758.96,
1282.41); (758.77, 1320.18), (749.03, 1319.92); (735.66, 1306.32), (735.57,
1296.57); (773.21, 1296.53), (773.14, 1306.28).

**Next window must show**, setting on, 25: `free why=swap` in most pulls whose
fourth comes with no grip ready; four pools in 8 of 10 burns (was 21 of 45);
half the burns before the third Vortex (was 14 of 45); renewals losing 4 yd or
more under 5% (was 20 of 154); sparks reaching him under 25 in 233; no breath on
five or more in the first 30 s; 1 health in most A and B pulls. C may stay short.

**Back out or retune if:**

- A spark freed by a swap reaches him or is not killed within 4 s in more than 1
  of 10 swaps: `SPEED_KILL_SWAP_LAND_MS` 4500 to 6000; still so, take 2 out.
- Swaps end with three pools or fewer in more than half: `SPEED_KILL_POOL_LEFT_MS`
  back to 30000, so only the sure ones are made.
- The wait after a Vortex brings a fourth in under 3 of 10: take 3 out.
- Renewals miss their time before a Vortex (`free why=end` during one) more than
  now: `SPEED_KILL_VORTEX_UNCHAINED_MS` 5000 to 7000.
- 55% comes over 10 s later than the median 2:13: `SPEED_KILL_OPENING_MS` 20000
  to 12000.

## Round 6 (2026-12-26)

**Read:** round 5's 30 pulls on `dda78e56e` (`616_32`-`616_61`, stamps
1798274826 to 1798274870), the boss script, the plan
[malygos-r6-tactics](../plans/malygos-r6-tactics.md) and its replay, run again.

**Round 5's verdict:** met, everything stays.

| | aim | now |
|---|---|---|
| four pools at the burn | 8 of 10 | 26 of 30 (A 9, B 9, C 8) |
| burn before the third Vortex | half | 21 of 30 (A 6, B 7, C 8) |
| renewals losing 4 yd or more | under 5% | 2 of 71 |
| sparks that reached him | under 25 in 233 | 18 of 145, same share as 29 |
| a breath on five or more in the first 30 s | none | none |
| 1 health in most A and B pulls | | 7 and 7 of 10 |

Back-outs, none met: all 5 spent sparks were dead within 0.6 s, 4 of the 5
burns had four pools; 8 of the 9 burns after the third Vortex got four; no
Banish ended during a Vortex; 55% at 2:08 (2:13). The two parts under question
stay: a spent spark's pulls kill 317 s after the landing, the four that lost
the fourth with no grip left 353, and three pools burned at once would take
about 405.

**Picked:** the 71 s the adds live. Their 6.1M health needs about 25 s from
four pools, but 43% of the ranged stood in none by T0+7 and nearly all left by
T0+15. Two causes, both in the traces and the code:

- At T0 the speed kill is over while `GetMalygosPhase` answers Phase 1 for up
  to 500 ms, so the normal Phase 1's places went out: 128 walks by ranged.
- The first bubble lands at T0+10 and `malygos seek bubble` took the rest.

**Built**, setting on and after a burn only:

1. Ranged hold the burn spot while a pool is up, then stand, or walk under the
   nearest Scion (20 yd ring) when nothing is in reach. No bubble before T0+50
   or over 50% health. Healers: only a bubble within 36 yd of the burn spot.
   The only new walk is the one to a Scion: standing there hits nothing.
2. Every second ranged takes a Scion first.
3. The flight parks at the first drake's bearing; at 1% or less when Phase 3
   starts, only Flame Spike.

Two things the plan did not have: a ranged bot that went under 50% stays on
the bubble rule until 80% (while no bubble is up it keeps its place), and a druid or shadow priest with its summon ready
takes a Lord first, or 414 f's summons would go on a Scion they cannot reach.

Replayed again with the 50% rule in: 115 of 290 ranged get there by T0+50 (62
before T0+32), which costs 1 s: last add at 43.5 s, 48 with pools worth 55%.

Reader: `--speed` ends with the last Lord and last add after T0, the ranged's
share in three pools, deaths by T0+50 and Phase 3's length. New note
`malygos.sk.out`.

**Next window must show**, setting on, 25, 30 pulls:

| | now | must be |
|---|---|---|
| last add dead after T0, median | 71 s | 50 or less (replay 42-48) |
| ranged in three pools or more, T0+2 to T0+28 | 26% | 70% or more |
| kill, median | 5:07 (A 5:18, B 4:56, C 5:24) | about 4:40 (A 4:52, B 4:30, C 5:02) |
| he dies after Phase 3 starts at 1 health | 0.7 s, eoe23 11.6 s | within 2 s in every pull |

**Back out:**

- 1, if the last add dies at a median T0+60 or later, or more than 3 of 30
  pulls lose a ranged or healer between T0 and T0+50.
- 2, if the last Lord dies after T0+35 (24 now) while the last add misses
  T0+50.
- 3, if a drake dies in the first 7 s of Phase 3.

**Places** (map 616, height 266.1): the burn spot, already in use, and the
ring 20 yd from (754.395, 1301.27); bots stood on all 36 of its 10° bearings
in these pulls. The flight ring, 45 yd at 261.1, is today's.

# Malygos speed kill: an optional Phase 1

The user (2026-12-22) is happy with the current Malygos strategy and wants a setting that swaps in
another Phase 1 for a fast kill. **Status: plan only. Nothing is built; three questions below are open,
and building and testing each need the user's go.**

The user's idea: tank him at the centre, as far as possible from every Power Spark spawn. Hold damage
cooldowns and Bloodlust until he is at 53% with at least three spark pools on one spot. Until then keep
sparks away with crowd control. Near 55% damage slows down, the sparks are let go, Death Knights grip
them onto one spot, they are stunned or chained and killed there, and the ranged burn him down during the
change to Phase 2.

Mechanics, layout and code names: [eye-of-eternity.md](../../raids/eye-of-eternity.md). Boss script:
`src/server/scripts/Northrend/Nexus/EyeOfEternity/boss_malygos.cpp` in the server repo.

## What the server does

- **The burn window is real.** At 50% he is only pacified: he walks to the centre, rises 32 yd above it
  and turns non-attackable 22.5 s after reaching it. Ranged reach him the whole time. Melee (22.8 yd
  reach, 3D) lose him about a second after he leaves the ground.
- **He cannot die before Phase 3.** `SetInvincibility(true)` floors him at 1 health until
  `EVENT_START_PHASE_3`. The burn never skips the adds; what it saves is Phase 3.
- **Pools multiply.** Each corpse casts its own 55849 (+50%, 8 yd, 60 s), and `SpellInfoCorrections.cpp`
  gives it `SPELL_ATTR3_DOT_STACKING_RULE`, so pools of different corpses run side by side (seen in 14 of
  30 pulls). Two make 2.25 times the damage, three 3.4, four 5.1.
- **Banish does not work on a spark**, nor do Cyclone, Polymorph, Hex, Fear or any knockback
  (`creature_immunities` -335 at 10, -336 at 25). Roots, snares, stuns, Freezing Trap and Death Grip do.
  Cast in game on 2026-12-22, on GM Island, three times each on 30084 and 32187: Banish rank 2 and Fear
  refused as immune, Entangling Roots and Hammer of Justice held the spark still, Death Grip pulled it,
  Chains of Ice only slowed it. Freezing Trap was not cast.
- **Entangling Roots** (53308): 27 s, 30 yd, 1.5 s cast, one target per druid, no diminishing returns on
  creatures. It breaks after 2,652 damage in total, its own ticks included, so recast by about 18 s.
- **Sparks**: the first 10-15 s after he lands, then every 20-30 s, from one of four corners 94-107 yd out,
  6 yd/s straight at him, +50% damage and haste to him at 12 yd. A held spark lives until it is killed.
- **Vortex**: 30 s after he lands, then 60 s after each Vortex landing. It lasts 14.5 s, delays the next
  spark by 25 s, and 50% cannot trigger while it runs. No Vortex comes once he has passed 50%.

## What our pulls show

30 pulls at 25, window 202 (`d8e1b007f`, characters at item level 213, traces
`616_61`-`616_90_malygos_17978684*`), medians:

| | Time | His health |
|---|---|---|
| Pull to 50% | 1:30 | Bloodlust at 0:04 |
| 50% to the adds | 0:25 | 50% to 42% |
| Adds | 1:30 | |
| Adds dead to first Phase 3 hit | 0:26 | |
| Phase 3 | 2:41 | 42% to 0, so 1% costs 3.8 s |
| Kill | 6:30 (5:56-8:46) | |

- Sparks appear at 0:12, 1:01 and 1:26. The first Vortex lasts from 0:30 to 0:44, the second starts at
  1:48 (2 pulls).
- **The threat brake runs on after 50%, a fault in the current strategy.** `GetMalygosPhase` still answers
  P1 until he turns non-attackable, so `malygos.brake` holds damage dealers against a boss who attacks
  nobody. Where it held ranged under 10% of 0:04-0:24 after 50% (7 pulls) he lost 9.0% before the adds
  and they kept 98% of their casts; where it held them half of it or more (12 of 28) 5.2% and 44%.

**Expected** (a calculation, untested): with three pools, Bloodlust, cooldowns and no brake he enters Phase
2 at about 15-20% instead of 42%, so Phase 3 falls to about 1:00-1:15 and the kill to about 5:00-5:50 on
these characters. Phase 3 damage does not grow with gear and the burn does, so better gear gains more.

## Design

**Setting**: `Playerbots.MalygosSpeedKill`, default 0, beside the Ulduar hard-mode options in
`conf/playerbots.conf.dist` and `PlayerbotAIConfig`, and in the trace header's `hardmode` block. Off, not
one bot behaves differently. It runs at 10 and 25. Phase 2 and 3 stay as they are.

**Places**, as offsets from the centre, the main tank's bearing being 0°. Every one lies on the flat inner
floor (r 29 or less). `MALYGOS_LANDING_ANGLES` gives the four corners.

| Who | Where | Why |
|---|---|---|
| Main tank | 23 yd, 45° off the line opposite his landing corner | he parks on the centre, exactly there after the first Vortex; no spark walks through the tank |
| Melee, ranged but hunters | the pool spot, 16 yd, on one of the two rear corners (±135°) | behind him, out of the breath, 36 yd from the tank |
| Healers | on the tank's side of the pool spot | both in reach |
| Hunters | 28 yd behind him until 50%, then the pool spot | their minimum range is gone once he hovers |
| Off-tank, breath carriers, stray victims | the other rear corner, 25 yd | explosions clear of the raid |
| Druid holding a spark | up to 6 yd behind the centre | Roots reach every bearing out to 30 yd |

**Steps**

1. **From the pull:** no Bloodlust, no damage cooldowns (question 1). Nobody attacks a held spark, pets and
   area damage included.
2. **Hold:** a druid roots each spark about 30 yd out, recasts by 18 s and always within 5 s before a
   Vortex. Order: balance, restoration, an idle bear off-tank, feral. A second spark needs a second druid;
   without one, Chains of Ice, then Freezing Trap or Frost Nova slow it.
3. **First pool early.** A Death Knight grips once every 35 s and a pool lasts 60 s, so two of them can
   stack three sparks only if the first dies about 35 s before the burn: when the second spark appears
   (about 1:01), the first is released, gripped and killed on the pool spot. The second is held.
4. **Damage stops at 55%** for everyone but the main tank until step 5.
5. **Release** the second and third spark when both are on the platform: one grip each, Chains of Ice and a
   stun at once, everyone kills them on the pool spot. A spark must die more than 12 yd from him.
6. **Burn** at 53% or less with three pools: Bloodlust, cooldowns, potions, no threat brake.
7. **After 50%:** ranged, hunters now included, stay in the pools and on him until he turns
   non-attackable. Then Phase 2 as today, with 20-30 s of the pools left for the adds.

**Vortex rule:** the burn starts only if 50% can be reached before the next Vortex. These characters get to
53% around 1:35-1:45, right before the second one at 1:48. Missing it, they hold the sparks through it,
and burn with the fourth spark's pool, about 45 s later. Damage is paced so he never passes 50% early.

**When it cannot work:** without a Death Knight the normal Phase 1 runs even with the setting on. With one,
or with no druid, the burn starts with two pools. If three are not down one minute after the second Vortex
lands, it starts with what is there.

**Reuse:** `RaidBurstWindowMultiplier` (as OS, ToC and ICC do) for steps 1 and 6,
`ResolveMalygosP1Hold` for the places, `PullPowerSparkAction` for grip and chains, `FindPowerSparkPool`,
the threat brake's latch pattern for step 4.

**Check before building:** whether Death Grip moves a rooted spark (else release first); how many druids and
Death Knights the 10-man test groups have; how far a spark still walks at each end of a Vortex (about 5 s
of the 14.5 looks free).

## Questions for the user

1. **Short cooldowns at the pull?** Damage cooldowns of 90 s or less would be ready again for the burn at
   about 1:40. Recommended: use them at the pull, hold the rest and Bloodlust.
2. **Melee cooldowns:** melee can hit him only 1-2 s after 50%. Recommended: keep theirs for the first
   Nexus Lords, with the pools still up.
3. **Release the threat brake at 50% in the normal strategy too?** Recommended: yes. It adds up to about 4%
   before Phase 2 in the pulls it holds, about 15 s of Phase 3.

## Testing

Reader checks in `tools/botobs/bosses/malygos.py`: sparks held and lost, pools stacked at the burn, health
at the burn and when the adds come, cooldowns used early, sparks that reached him. Then one window with the
setting on, 25 and 10, against the table above, then one with it off to show nothing changed. The setting
is server-wide, so the two cannot share a window.

**Done when** 8 of 10 pulls per test group are clean kills with three or more pools at the burn, no spark
reached him before 50%, and the median kill is under 5:50 at 25.

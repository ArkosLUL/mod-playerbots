# Malygos speed kill: an optional Phase 1

The user (2026-12-22) is happy with the current Malygos strategy and wants a setting that swaps in
another Phase 1 for a fast kill. **Status:** the user ordered the build on 2026-12-24, after Banish on the
sparks went into AzerothCore. Nothing is built; the build starts with the answers to the questions below. Its
test window runs after the raid polish round of decision 409, never beside another boss's window.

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
- **Banish works on a spark** once the server has its fix (core `cf27b0149`, upstream PR 29158), which needs
  the SQL imported (`ac-db-import`) and a restart; until then sparks refuse it. Rank 2 (18647): 1.5 s cast,
  30 yd, 30 s, one target per warlock, no diminishing returns. A banished spark stands still and is immune to
  everything, so area damage can't kill it and Death Grip can't pull it; at the end it walks on at once. A
  second Banish by the same warlock ends the first one (`spell_warl_banish`), so a refresh must land after the
  old one runs out, and a release on demand is one more cast. It still hands over its buff if he comes within
  12 yd.
- Roots, snares, stuns, Freezing Trap and Death Grip work too; Polymorph, Hex, Fear and knockbacks don't.
  Entangling Roots (27 s) breaks after 2,652 damage, so not beside the raid.
- **Death Grip and Chains of Ice by the same Death Knight land a median 0.5 s apart** (65 of 84 grips, window
  202). The chained spark then drifts about 1 yd in 2 s, long enough for a Banish cast. A spark has 54,385
  health at 25 and dies in 2-3 s.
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
floor (r 29 or less). `MALYGOS_LANDING_ANGLES` gives the four corners, which lie at ±45° and ±135°.

| Who | Where | Why |
|---|---|---|
| Main tank | 23 yd, 45° off the line opposite his landing corner | he parks on the centre, exactly there after the first Vortex; no spark walks through the tank |
| Pool spot: Death Knights, melee, warlocks, ranged but hunters | 180°, 16 yd | behind him, out of the breath, 4 yd outside his 12 yd; all four spark lines come within Death Grip's 31.5 yd of it |
| Healers | on the tank's side of the pool spot | both in reach |
| Hunters | 28 yd behind him until 50%, then the pool spot | their minimum range is gone once he hovers |
| Off-tank, breath carriers, stray victims | 90°, 25 yd | 29 yd off the pool spot, explosions clear of the raid |

**Steps**

1. **From the pull:** no Bloodlust, no damage cooldowns (question 1).
2. **Collect** (question 4): each spark is gripped to the pool spot as soon as it is in reach, chained by the
   same Death Knight, and banished there by a warlock whose cast starts with the grip. One warlock keeps one
   spark: it starts the next Banish with about 1.3 s left on the old one, so that it lands right after the end,
   Chains of Ice or Frost Nova holding the spark meanwhile. A spark from the two corners on the tank's side is
   in reach for only 6 yd before his 12 yd (1 s of walking), and a grip has 35 s cooldown: when the grip isn't
   ready or would come too late, a warlock banishes the spark where it walks, and the grip follows when that
   Banish ends.
3. **Through a Vortex:** a spark stands still while it lasts, but walks within 2 s of its end, with 4 yd to his
   12. So every Banish is renewed before a Vortex if it would end during it or up to 3 s after.
4. **Damage stops at 55%** for everyone but the main tank until step 5.
5. **Release:** at 55% or less with three sparks held, or two and a third on its grip, the warlocks end their
   Banishes in the same second and everyone kills the sparks where they stand.
6. **Burn** at 53% or less with three pools: Bloodlust, cooldowns, potions, no threat brake.
7. **After 50%:** ranged, hunters now included, stay in the pools and on him until he turns
   non-attackable. Then Phase 2 as today, with 20-30 s of the pools left for the adds.

**Vortex rule:** the release waits unless 50% can be reached before the next Vortex. Sparks come at about 0:12,
1:01 and 1:26, the second Vortex at 1:48. Without cooldowns at the pull these characters are probably not at 53%
by then, so the usual burn starts right after it, at about 2:05, with three or four sparks held and 60 s to the
next. Damage is paced so he never passes 50% early.

**When it cannot work:** the normal Phase 1 runs even with the setting on when the raid has no living Death
Knight or fewer than two warlocks (question 5). At 25 every test group has two or three Death Knights and three
warlocks. At 10 all have three warlocks, but only group A a Death Knight, its off-tank, who then does the grips.
If three sparks are not held one minute after the second Vortex lands, the burn starts with what is there.

**Reuse:** `RaidBurstWindowMultiplier` (as OS, ToC and ICC do) for steps 1 and 6,
`ResolveMalygosP1Hold` for the places, `PullPowerSparkAction` for grip and chains, `FindPowerSparkPool`,
the threat brake's latch pattern for step 4.

**Prove early**, in the first pulls with the setting on: that a Banish started with the grip lands on the spark
at the pool spot and not in its flight, that a renewed one lands after the old one's end and not on it, and how
far a spark walks at each end of a Vortex.

**Ruled out:** rooting sparks 30 yd out with druids (the plan before Banish worked: the raid's area damage breaks
Roots near the pool spot, and each held spark would need its own grip at the burn, 35 s apart per Death Knight,
so the first pool had to be spent early). Holding sparks on their own lines without a grip: the lines are 18 yd
apart at 13 yd from him, so the pools would not overlap.

## Questions for the user

1. **Short cooldowns at the pull?** Damage cooldowns of 90 s or less would be ready again for the burn at
   about 1:40. Recommended: use them at the pull, hold the rest and Bloodlust.
2. **Melee cooldowns:** melee can hit him only 1-2 s after 50%. Recommended: keep theirs for the first
   Nexus Lords, with the pools still up.
3. **Release the threat brake at 50% in the normal strategy too?** Recommended: yes. It adds up to about 4%
   before Phase 2 in the pulls it holds, about 15 s of Phase 3.
4. **Collect the sparks early?** Grip each to the pool spot as it comes and banish it there, instead of holding
   it far out and gripping at the end. Recommended: yes. Any number of sparks stacks with one Death Knight.
5. **Raids without a Death Knight or with fewer than two warlocks:** normal Phase 1 even with the setting on.
   Recommended: yes.

## Testing

Reader checks in `tools/botobs/bosses/malygos.py`: sparks held and lost, pools stacked at the burn, health
at the burn and when the adds come, cooldowns used early, sparks that reached him. Then one window with the
setting on, 25 and 10, against the table above, then one with it off to show nothing changed. The setting
is server-wide, so the two cannot share a window.

**Done when** 8 of 10 pulls per test group are clean kills with three or more pools at the burn, no spark
reached him before 50%, and the median kill is under 5:50 at 25.

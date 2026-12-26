# Malygos speed kill: an optional Phase 1

The user (2026-12-22) is happy with the current Malygos strategy and wants a setting that swaps in
another Phase 1 for a fast kill. **Goal** (the user, 2026-12-26, decision 441): the shortest time from the
pull to the kill. Burning him to 1 health before Phase 2, the goal until then, is only a means.
**Status:** built in polish round 2 (merged `d0bdaba21`), first pulled in window 216 (Test pulls, below).
Decisions 6 to 9, on the sparks that reached him, were built in polish round 3 and pulled in window 221. Polish
round 5 built what keeps a fourth spark (Vortex rule, below) and was pulled in window 228. Polish round 6 has
the ranged fight the Phase 2 adds from the pools and waits for a window with the setting on, 25 only. How it
runs, its trace keys and its `--guide` checks are in the boss doc's "P1 — the speed kill" and "What a trace
answers". Only Malygos reads the setting, so its pulls can share a window with other bosses, but pulls
with the setting on and off cannot share one.

**Built differently from Design:** the pool spot is 20 yd behind him (Death Knights 21), not 16, since each
Banish renewal costs a spark up to 1 yd and a Vortex sets him down on the centre; sparks from the tank's side
are gripped to a side place first, then to the pool spot, since a straight grip would fly them past him; the
sparks are freed 1.5 s apart, not in the same second, since two Death Knights cannot chain four at once; ranged
spend their cooldowns when the burn starts, 4-10 s after the release, melee and Bloodlust at the release.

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
  spark by 25 s, and 50% cannot trigger while it runs. No Vortex comes once he has passed 50%. A loose spark
  walks all through it, 5.5-8 yd/s for 16 s (one from 103 yd to 11); the raid is lifted 2.2-2.8 s after it
  starts and is down again after 15-17 s.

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

**What 1 health takes** (a calculation from the same pulls, the burn itself untested). While he hovers, ten
ranged with no pool and no brake take about 0.28% a second off him. Bloodlust counted as 1.3 times and
cooldowns as 1.25 times that, over 22.5 s:

| Pools | Off him after 50% | Left |
|---|---|---|
| 3 | 35% | 15% |
| 4 | 52% | 1 health, nothing to spare |
| 5 | 78% | 1 health |

So the burn waits for the fourth spark. From 1 health the first hit of Phase 3 kills him: about 4:50 in
all, against 6:30. Better gear shortens the burn, not the rest.

## Design

**Setting**: `Playerbots.MalygosSpeedKill`, default 0, beside the Ulduar hard-mode options in
`conf/playerbots.conf.dist` and `PlayerbotAIConfig`, and in the trace header's `hardmode` block. Off, not
one bot behaves differently. It runs at 25 only (decision 9). After a burn it changes Phase 2 and 3 too
(polish round 6): [the boss doc](../../raids/eye-of-eternity.md#after-the-burn-the-adds-from-the-pools).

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

1. **From the pull:** no Bloodlust and no damage cooldown longer than 90 s. Shorter ones are used at the pull
   and held again from 1:00, so all are ready for the burn.
2. **Collect:** each spark is gripped to the pool spot as soon as it is in reach, chained by the
   same Death Knight, and banished there by a warlock whose cast starts with the grip. One warlock keeps one
   spark: it starts the next Banish with about 1.3 s left on the old one, so that it lands right after the end,
   Chains of Ice or Frost Nova holding the spark meanwhile. A spark from the two corners on the tank's side is
   in reach for only 6 yd before his 12 yd (1 s of walking), and a grip has 35 s cooldown: when the grip isn't
   ready or would come too late, a warlock banishes the spark where it walks, and the grip follows when that
   Banish ends.
3. **Through a Vortex** a loose spark walks on while nobody can act. So every Banish is renewed before a Vortex
   if it would end during it or up to 3 s after, and every loose spark is banished before the raid is lifted.
4. **Damage stops at 55%** for everyone but the main tank until step 5.
5. **Release** at 55% or less with three sparks held and the fourth on its grip: the warlocks end their
   Banishes in the same second and everyone kills the sparks where they stand. Bloodlust, every damage
   cooldown and potion, melee included, go with the release: with four pools 53% to 50% lasts about a second.
6. **Burn** once the pools are down: everyone on him, no threat brake.
7. **After 50%:** ranged, hunters now included, stay in the pools and on him until he turns
   non-attackable. Melee stay on him until he is out of reach, then use what they can cast that far. Then
   Phase 2 as today, with 20-30 s of the pools left for the adds.

**Vortex rule:** the release waits unless 50% can be reached before the next Vortex. Sparks come at about 0:12,
1:01 and 1:26, the second Vortex at 1:48, the fourth spark at about 2:15, in reach at about 2:25. The third
Vortex comes at about 3:03. So the usual burn starts at about 2:30. When the fourth spark would come too late
for that Vortex, the raid holds through it and burns after the landing with every spark held by then. Damage is
paced so he never passes 50% early.

**Keeping the fourth** (round 5): three warlocks hold three sparks, and in 17 of 31 late burns the fourth came
with too few Death Grips ready. So one held spark is spent: its warlock banishes the fourth, which frees his
own on the pool spot, and its pool burns 60 s, long enough for the grips to come back. After the third Vortex the
raid no longer burns with what it holds, as the Vortex rule has it, but waits for a fourth until 15 s before the
next one, since four pools end the fight 2:16 sooner than three.

**When it cannot work:** the normal Phase 1 runs even with the setting on when the raid has no living Death
Knight or fewer than two warlocks, and always at 10. At 25 every test group has two or three Death Knights
and three warlocks. With two warlocks two sparks are held and the third on its grip starts the release.

**The bots say so to a real player:** when a real player is in the raid, one bot writes in raid chat that the
speed kill is on but can't be done, and what is missing (a Death Knight, or warlocks and how many), so the
player can fix it: once when the raid stands on the platform before the pull, again when the raid's make-up
changes the answer, and in the fight when a death sends the raid back to the normal Phase 1. Precedent for the
text: `SayToRaid` with `GetBotTextOrDefault` in `ToC/Anubarak/Jobs/AnubarakSends.cpp`.

**In the normal strategy too:** the threat brake ends at 50% instead of when he turns non-attackable (the user,
2026-12-24). Nothing else changes with the setting off.

**Reuse:** `RaidBurstWindowMultiplier` (as OS, ToC and ICC do) for steps 1 and 6,
`ResolveMalygosP1Hold` for the places, `PullPowerSparkAction` for grip and chains, `FindPowerSparkPool`,
the threat brake's latch pattern for step 4.

**Prove early** (`malygos.py --speed`), in the first pulls with the setting on: that a Banish started with the
grip lands on the spark at the pool spot and not in its flight, that a renewed one lands after the old one's end
and not on it, and how far a spark walks at each end of a Vortex.

**Ruled out:** rooting sparks 30 yd out with druids (the plan before Banish worked: the raid's area damage breaks
Roots near the pool spot, and each held spark would need its own grip at the burn, 35 s apart per Death Knight,
so the first pool had to be spent early). Holding sparks on their own lines without a grip: the lines are 18 yd
apart at 13 yd from him, so the pools would not overlap.

## Decisions (the user, 2026-12-24)

1. Damage cooldowns of 90 s or less are used at the pull; longer ones and Bloodlust wait for the burn.
2. Melee spend their cooldowns in the burn as well, not on the Nexus Lords: "the goal is to burn Malygos to 1 hp
   during this window so we need everything".
3. The threat brake ends at 50% in the normal strategy too.
4. Sparks are collected from the start, each gripped to the pool spot and banished there.
5. Without a Death Knight or with fewer than two warlocks the normal Phase 1 runs, and the bots "clearly indicate
   this to a real player".

After window 216, decision 414 d to g of the [test loop's plan](../icc-test-runs/icc-test-runs.PLAN.md), all
built in polish round 3:

6. **Sparks are banished much farther from him, and the missed grips fixed.** Banish where they walk now lands 22
   to 30 yd from him (it aimed for 15.5 to 22 and landed at a median 13). The missed grips and most that ended on
   him were pulled past him: no grip flies within 14 yd of him now, and tank-side sparks go by a side place,
   23.5 yd from him. Before a Vortex every loose spark is banished, however far out.
7. **After five minutes it burns with the pools it has,** two included. The fall back for want of sparks is gone.
   The burn still waits for 55%, 12 s to the next Vortex and the damage dealers on the pool spot. It takes any
   number of pools, none included, since waiting costs the enrage.
8. **Treants, Army of the Dead and Shadowfiend wait in Phase 1, in the normal strategy too,** and go on the Nexus
   Lords once one is on the ground. With Feral Spirit and Fire Elemental they stay out of the burn.
9. **10 players stay on the normal Phase 1,** whoever is in the raid.

**If the burn falls short of 1 health**, ideas to put to the user, not to build: wait for a fifth spark; hold
him 25-30 yd off the centre, since he walks back for about 2.5 s after 50% while everyone can still hit him;
start the burn on a Vortex landing, since 50% can't trigger until he has landed.

## Testing

Reader checks in `tools/botobs/bosses/malygos.py`: sparks held and lost by the side they came from, grips past
him, pools stacked at the burn, health at the burn and when the adds come, cooldowns used early, summons before
the Lords. Then one window with the setting on, 25 only, against the table above, then one with it off for the
held summons. The setting is server-wide, so the two cannot share a window.

### Test pulls

Window 216 (`d0bdaba21`, 2026-12-24), setting on, 30 pulls each:

- **25: 26 kills, all clean** (A 10, B 9, C 7). It ran to the burn in 24 pulls and all 24 killed him. The other
  6 gave up at about 5:02 without enough sparks (`back why=sparks`): 2 kills at 9:25 and 9:35, 4 wipes, three
  of them to the enrage.
- **The pools decide it:** 4 at the burn (5 pulls) left him at 0-3%, 3 of them at 1 health, median kill 5:44;
  3 pools (15) left 16%, 7:17; 2 pools (4) left 25%, 7:56. The normal strategy's median is 6:46 (window 202).
- **Sparks:** 92 of 175 reached him. Gripped first: 69 of 97 kept. Banished first where they walk: 14 of 64
  kept, frozen at a median 13 yd from him, inside a second of his 12 yd once free. The rest of the losses:
  grips that missed (11) or ended on him within half a second (15), sparks nobody touched (14), and 13 lost
  while banished, last renewed at a median 17 yd from him. Banish renewals were on time (224-264 ms). By side:
  75 of 93 from the tank's side reached him, 17 of 82 from the pool's.
- **10: 26 kills of 30**, all in the normal Phase 1 with the brake ending at 50% (A 10, B 8, C 8), median 8:04.

Window 221 (`7a4835dc6`, 2026-12-25), setting on, 25, 47 pulls read: 45 kills, both wipes to one breath in the
first 20 s. Pools at the burn 4 / 3 / 2 in 21 / 22 / 2 pulls; 1 health in 13 of the 21, 1 of the 22, none of the
two. By group, 1 health: A 8 of 18, B 6 of 13, C 0 of 14, which brings nine ranged damage dealers, not ten. What the
three ideas above would be worth on these pulls:

- **A fifth spark** would cover all six four-pool burns that missed (they lacked 0.3 to 5.5 s of damage, stalled
  pulls left out), but no pull had a fifth in hand before the third Vortex, so it costs a later burn.
- **Holding him off the centre** (+2.5 s): five of those six, none of the 15 three-pool misses.
- **A burn from a Vortex landing:** 25 of 45 releases were one already, with no gain: four pools gave 1 health in
  2 of 6 there and in 11 of 13 elsewhere.

Window 228 (`dda78e56e`, 2026-12-26), setting on, 25: 30 kills of 30, all clean, median 5:07, four pools in 26,
1 health in 14 (A 7, B 7, C 0).

**Done when** 8 of 10 pulls per test group are clean kills and a round finds nothing more that shortens the kill
(decision 441).

# Malygos speed kill, round 6: kill the adds inside the pools

Goal: decision 441, a shorter kill with `Playerbots.MalygosSpeedKill` on, 25-man normal. Figures come from round 5's 30 pulls and are
**measured** unless marked. "T0" is the moment he turns untouchable and the adds appear. Scripts: `malygos-r6/` in the session's
scratchpad.

## Answer

Today's plan always wins, median 5:07. The loss is phase two: the adds have 6.1M health and live a median 71 s
(58 to 81), because the ranged leave the Power Spark pools (four pools, 5 times the damage) for the bubbles while the pools last until
T0+32. If they stay, the replay has the adds dead at T0+42 to 50 and the kill at about 4:40, 23 to 26 s sooner. The 43 s wait at 55%
cannot shrink: the fourth spark decides it. Both round 5 parts under question stay.

## Where the time goes

| Part | Now | Can it shrink? |
|---|---|---|
| Landing to release | 171 s | Hardly. The 4th spark appears 130 to 150 s after the landing and walks 11 to 13 s; all 21 early pulls release at 146 to 162 s. |
| Release to T0 | 29 s | No: 22.5 s hover (`boss_malygos.cpp:512`). |
| T0 to the last add dead | 71 s | **Yes** |
| Last add to the kill at 1 health | 23 to 26 s | No: a check every 3 s, then 10, 2, 7 and 6 s (`:599`, `:615`, `:298`). |

Two facts of the script (sourced, and seen in the pulls):

- **A cliff at T0+55 s** (`:520`, `:570`): his Surge of Power cancels the "are the adds dead" check, which answers again at about T0+68.
  Dead by 54 s saves 14 s more.
- The Scions circle at 7.8° a second, 30 yd out and 20 yd up. From the pool spot, 20 yd out, about three of eight are in reach at
  once, and nearly all pass within 30 s.

## The changes

All run only with the setting on, after a burn (`releasedAt` set, no fall back). Off, nothing changes.

### 1. The ranged stay in the pools until they are gone (about 20 s)

**Now** two things empty the pools:

- **A fault at T0.** The speed kill ends the moment he is untouchable (`EoEEncounter_SpeedKill.cpp:164`), but `GetMalygosPhase` still
  answers phase one from its cache for up to 500 ms. In that gap `ResolveMalygosP1Hold` (`EoEEncounter_Malygos.cpp:442`) hands out the
  **normal** strategy's spots: 130 walks by ranged in 30 pulls, mostly 14 to 30 yd. By T0+7, 43% of them stand in no pool.
- **The first bubble** lands at T0+10 and `malygos seek bubble` takes the rest.

**Instead:**

1. From T0 every ranged damage dealer holds `burnSpot` while `CountPools(burnSpot, 1000)` is above 0, tolerance 3 yd. No bubble.
2. Pools gone, still no bubble until T0+50: it stands while any add is in reach. With none in reach it walks to the point 20 yd from
   the centre on the bearing of the nearest Scion. **Needed:** without this walk 10 to 14 replayed pulls end past 54 s, some worse than today.
3. Below 50% health, or from T0+50, today's bubble rule applies.
4. Healers keep the bubbles, but only one within 36 yd of `burnSpot`; else they hold their speed kill place (8 yd). The first bubble was
   39 to 47 yd off in 6 of 30 pulls.
5. Melee, tanks, pets and disks as today.

**Source:** the speed kill's design meant it, "20-30 s of the pools left for the adds" (`malygos-speed-kill.PLAN.md:127`), never built;
decision 354 (damage dealers stand in a pool while they can hit); the boss script; the pulls.

**Arithmetic.** In four pools a ranged bot does about 21 to 40,000 a second, by class; in a bubble 4,700. Ten at a cautious 24,700, less
target changes, make 200,000. The 4.7M left at T0+10 need 24 s, more since the Scions must come round.

**Replay** on all 30 pulls: recorded add paths, reach 31.65 yd, 1 s lost at each change of target. Its model of today ends at 75 s
against 71 recorded, 6% off.

| Replay | Adds dead | Median kill | Past 54 s |
|---|---|---|---|
| Recorded | 71 s | 5:07 | 30 of 30 |
| Change 1 alone | 50 s | 4:42 | 4 |
| **Changes 1 and 2** | **42 s** | **4:37** | 1 |
| Same, pools worth 55% | 48 s | 4:40 | 5 |
| Same, melee at half | 48 s | 4:42 | 5 |

With 1 and 2: A 5:20 to 4:52, B 4:57 to 4:30, C 5:25 to 5:02; every pull gains, 6 to 38 s.

**Risk.** The bubble halves damage. With every sheltered hit doubled up to T0+45, two hits in 30 pulls would have killed, **both on
healers**, hence rule 4; nine more left someone under 25%, hence rule 3. Arcane Storm hit nobody in phase two. Arcane Barrage starts
at T0+20, about 11,000 unsheltered.

**Start at** `EoEEncounter_SpeedKill.cpp:164` (keep the time and `burnSpot` after `over`), `EoEActions_Shared.cpp:30` (hold in the
phase one and phase two branch), `EoETriggers.cpp:32`.

**Must move:** last add dead at a median T0+50 or earlier (71); ranged time in 3+ pools from T0+2 to T0+28 at 70% or more (26%).
**Back out** if the last add dies at T0+60 or later, or more than 3 of 30 pulls lose a ranged or healer between T0 and T0+50.

### 2. Every second ranged takes a Scion first (about 5 s on top)

**Now** all ranged shoot a Lord in reach first, so Scions circle out of reach while a Lord would come to the raid anyway.
**Instead,** while change 1 runs, every second ranged damage dealer in group order (not by guid) takes the nearest Scion in reach first,
the rest a Lord; each takes the other kind when its own is out of reach. Haste is still stolen.

**Source:** the script's paths. **Replay:** 50 to 42 s; all ranged on Scions first gives 44 s, so the split is not delicate.
**Risk:** Lords live longer, so the first disks come later; Lord hits on ranged and healers are rare (87 in 30 pulls, up to 13,400).
**Start at** `EoEActions_Shared.cpp:126`. **Must move:** as change 1. **Back out** if the last Lord dies after T0+35 (23 now) while the
last add misses T0+50.

### 3. Phase three opens without a detour (small)

- **The flight parks where it mounts.** Its first point is always −90° on the ring, and a drake on the ring turns forward only
  (`EoEEncounter_Drakes.cpp:104`, `:172`). In eoe23 all 25 flew the long way round and a boss at 1 health lived 11 s longer. Change 1
  may make that more common (guess). Instead the first latched heading is the first drake's own
  bearing; sweeping forward round Static Fields stays.
- **Almost dead: only Flame Spike.** At 1% or less when phase three starts, all 25 drakes cast it, healers too; shields against the Surge
  stay. Engulf in Flames spreads its damage over 14 s, too slow here. 0.25% took 13.9 s and 0.46% 13.6 s; at the opening's 16,000 a
  second or more, 4 and 7 s.

**Worth** 11 s in 1 of 30 pulls, 7 to 10 s in 2 of 30. **Source:** `eye-of-eternity.md`, "P3 — drakes". No replay: too few pulls.
**Risk:** low. **Start at** `EoEActions_Drakes.cpp:117`. **Must move:** at 1 health he dies within 2 s of phase three's start in
every pull. **Back out** if a drake dies in those seconds.

## Round 5's two parts: keep both

- **A held spark spent early** (5 pulls): landing to kill 317 s; the four that lost the fourth spark with both Death Grips spent: 353 s.
- **The wait after the third Vortex** (7 pulls): 353 s. Burning at once with three pools: about 195 + 30 + 180 = 405 s.

Few pulls each. No constant moves.

## Attacked and dropped

- **Burn with three pools sooner:** saves about 30 s, costs about 85 in phase three.
- **Free the sparks before the fourth is gripped** (3 s): half the burns have no second to spare, a missed grip costs 80.
- **A druid roots a loose fourth spark:** about 55 s in each of four pulls, but only two or three had a grip back in time, and it is a
  new duty. Next round, if late burns stay near a third.

## Order of building

All three in one round, one window, setting on, 25 only, 30 pulls: 1 and 2 share code, and each has its own figure. Add to `malygos.py --speed`: last Lord and last add after T0, ranged share in 3+ pools, seconds from phase three to the kill.
Update `eye-of-eternity.md`, and in the speed kill plan the Goal line and "Phase 2 and 3 stay as they are".

**Places** (map 616, height 266.1): the pool spot, already in use, and the ring 20 yd from (754.395, 1301.27); bots stood there on every
10° bearing in these pulls. The flight ring (45 yd, height 261.1) is today's.

## For the user

- No ruling is in the way. Two settled rules change while the setting is on: ranged skip the bubbles for up to 50 s, and half of
  them no longer take Lords first.
- The guide caches hold nothing on him. A 25-man speed kill video would show whether players do the same; not needed to build.

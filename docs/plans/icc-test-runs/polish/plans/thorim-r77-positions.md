# Thorim round 77: where the raid stands in phase two

**Built** after the user's yes to section 6 (decision 459), with the seventh spot at (2097.0, -249.0, 420.15): (2095.0, -247.0)
has no floor one yard north or west of it. Its replay and what was built are in [round 77](../thorim.md). The reader fix
is `edafefbe5`. Of the 25 kills in section 5, 24 are hard kills.

Marks: **measured** (a command printed it), **sourced** (sheet and line), **guess**. "Camp" means the ranged and healers, "ring" the melee.

## 1. Answer

- **Don't build a new layout this round.** No draft clearly cuts chain crossings or deaths. Over 60 pulls today's replay has 28 crossed chains and the best full draft 29; deaths to chains and cones together are 1.11 against 1.09 a pull (measured).
- **What a new layout does save is walking:** 8 s less a camp bot a pull (20.8 to 12.8 s), in all 60 pulls. That's about 4 s of casting in a 196 s phase (measured).
- **What it costs:** camp bots with fewer than two healers within 40 yd go from 2% to 12% of the time (measured).
- **Build the reader fix instead.** The walk judge doesn't know the Lightning Charge cone, so it calls every shelter walk useless. With the cone in, needless walking in the phase 2 rule drops from 77% to 53% for ranged (measured).

## 2. The layout that came closest

"Solver, seven spots". The camp works like the ring does now: only the covered spot moves, and it stays where it lands.

| Role | Place | Who walks, when | How far | Why |
|---|---|---|---|---|
| Tanks, ring | as today | as today | as today | user answers in force |
| Camp, 6 spots | today's homes, two bots each, three with one healer | a spot covered by the lit cone, Sif's landing or Blizzard | to the nearest point clear of all three, 11 yd from the other spots; no walk home | walks home and other walks with no orb lit and no landing are about half of the camp's walking (11.0 of 23.2 s, measured) |
| Camp, 7th spot | (2095.0, -247.0), 21 yd from him; 43.1 yd at 158° from the arena centre | almost never: 3 of 732 cones and 12 of 447 landings reach it (measured) | - | the only gap between the cones |

Source: six filmed raids stand one or two to a spot, 10+ yd apart, all round the floor; a seventh uses five groups of 2-3 (sourced: `ulduar-speedrun-study/facts/thorim.md:97-100`). "Only the covered slot moves" is the ring's own rule (sourced: `docs/raids/ulduar/thorim.md`, Phase 2).

**Needs navprobe, floor unchecked:** (2095.0, -247.0, 420.15): one healer and one ranged. The z is that of bots recorded within 2.5 yd in 10 of 60 pulls.

## 3. Replay

60 pulls (windows 243 and 245, designs A, B and C, 20 each), from his opening release to the kill or the sixth death. Every draft ran three times with different reaction delays. Chains keep their recorded time, each replayed from every possible first target.

**How close it is** (measured):

- The chain model rebuilds 478 of 513 recorded chains exactly, and finds 45 crossings where 48 were recorded.
- Today's rules, replayed against the recorded positions: yards +1%, walking -10%, cone hits -2%, rooted -15%, crossings -16%. **Blizzard time comes out twice too high**, so don't use that column.

| A pull | Recorded | Today | 7th spot only | Solver, 6 spots | Solver, 7 spots | 7 spots, walking home |
|---|---|---|---|---|---|---|
| Walking, s a camp bot | 23.2 | 20.8 | 20.0 | 13.2 | **12.8** | 19.2 |
| Chains that cross | 0.55 | 0.46 | 0.50 | 0.42 | 0.48 | 0.43 |
| of them camp to camp | 0.31 | 0.23 | 0.22 | 0.19 | 0.21 | 0.18 |
| Chain deaths, expected | 0.92 | 0.83 | 0.74 | 0.78 | 0.68 | 0.71 |
| Camp cone hits | 1.72 | 1.69 | 1.99 | 1.62 | 1.59 | 1.76 |
| Cone deaths, expected | 0.36 | 0.27 | 0.38 | 0.44 | 0.41 | 0.55 |
| **Both deaths** | 1.28 | 1.11 | 1.12 | 1.22 | **1.09** | 1.26 |
| Rooted | 1.22 | 1.04 | 1.16 | 0.74 | 0.62 | 0.64 |
| Seconds over 34 yd from him | 2.9 | 2.9 | 2.3 | 0.9 | 0.8 | 0.8 |
| Under two healers in 40 yd | 1% | 2% | 2% | 16% | 12% | 1% |

Solver with seven spots against today, paired by pull (95% range, measured): walking -8.1 s (-9.0 to -7.1), chain deaths -0.16 (-0.26 to -0.06), cone deaths +0.14 (-0.01 to +0.30), **both -0.02 (-0.20 to +0.17)**. By design, both deaths: A -0.06, B -0.15, C +0.15.

**Why the places don't solve it** (measured):

- 21 of the 33 crossings expected on the recorded positions come at +42, +87, +117 and +192 s, when a chain lands during or just after a Sif landing. The camp is walking then, wherever its homes are.
- A chain lands 0.5-2 s after the orb lights and the cone about 3 s later. Waiting for the chain costs cone hits; not waiting costs crossings. Every setting traded one for the other.
- What cuts chain deaths is spots of two, not fewer crossings: two spots that meet then make four hops, not six. The fourth hop killed 17 of 60, the sixth and later 24 of 24.
- Kept on the east side, the camp has no room and loses that gain.
- Ring to ring and ring to tank make 0.16 of the crossings a pull, and 28 of the 75 chain deaths are ring bots. No camp layout reaches those.

**Where the best draft is worse than today:** cones at about +121 s, just after a landing (21 cone hits at +120-160 s in 60 pulls against 9). In one run 9 of 21 were slowed within 6 yd of the edge and 6 rooted. Late cone hits kill: 6 of 6 after +160 s, 1 of 70 in the first 40 s.

**Also tried:** holding the step out of Sif's landing for a chain due within 3.2 s: chain deaths -0.02 a pull, too few to see.

**What the replay cannot show:**

- Ring bots keep their recorded steps, which avoided the recorded camp and not the drafted one, so camp-to-ring crossings read too high in every draft.
- Expected deaths rest on few cases: 10 cone deaths in 87 recorded hits.
- Healing, line of sight and floor aren't modelled, nor are the chains before +13.5 s (12 of the 48 recorded crossings).
- About 40 settings were tried, so the best one flatters itself a little.

Scripts, in `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/window245/lanes/thorim-r77`: `extract.py` (pulls to pickles), `sim.py` (replay), `final2.py <draft>` and `ci.py` (table and ranges), `last.py` (crossings), `judge2.py` (walk judge with the cone).

## 4. What to change in the code

**Now, reader only, no pulls needed:** add `walk_areas(trace)` to `tools/botobs/bosses/thorim.py`. For each pair from `cone_windows` (`:1847`) return `raidobs.areas.cone` at the cast, centred on Thorim, facing `lit_orb_spot` (`:699`), 80° wide, 150 yd. `halion.py:564` shows the hook. Over the whole fight the ranged's needless share goes from 78% to 68% and their lost casting from 28 to 24 s a bot; healers 21 to 18 s (measured).

Phase 2 positioning then costs the ranged about 66 s of casting a pull, all bots together, not 97 (derived). The two gauntlet rules cost 66 and 44 s (page), so they're the larger target for a `positions` round.

**Only if the user wants the walking gain** (all under `src/Ai/Raid/Uld/Thorim/Jobs/`):

- `ThorimCommon.h:166` and `ThorimCommon.cpp:62`: seven slots and the new spot, after navprobe.
- `ThorimCamp.cpp:262` (`EnsureRangedSlot`): healers one to a spot on slots 1, 3, 5 and 6, then the least loaded.
- `ThorimCamp.cpp:323` (`ThorimRangedSpot`): one answer for all slots an instance, as `SolveRingBearings` gives the ring, in place of the shelter table (`:50`). Keep the nearest-edge exit (`:139`): without it cone hits rise from 1.5 to about 2.1 a pull.
- `ThorimFrostNova.cpp:281` (`ThorimFrostNovaStep`): ask the same solver instead of one search a bot.

## 5. How the test decides

For the reader fix: rerun the board on window 245. "Lightning Charge" must show among the reasons for the phase 2 rule, and the ranged's needless share must fall to about 68%.

If the layout is built, over 30 pulls:

| | Now | Aim | Out |
|---|---|---|---|
| Walking after the opening, s a camp bot | 23 | ≤ 16 | ≥ 20 |
| Camp deaths to chains and cones, a pull | 0.87 | ≤ 0.7 | ≥ 1.1 |
| Hard kills in 30 | 25 | ≥ 25 | ≤ 21 (guess) |

"Now" is measured on the 60 pulls (42 camp chain deaths, 10 cone deaths); kills are window 245's.

## 6. For the user

- **Rulings in the way:** none. Every draft keeps the chain waits, the step out of Sif's landing, the ±105° side slots, the waiting tank's spot and four healers.
- **Question:** is 4 s more casting a camp bot a pull worth 12% of the time with fewer than two healers in reach, when deaths come out even? If yes, build section 4's second part.

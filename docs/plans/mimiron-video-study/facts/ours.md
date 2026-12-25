# Our own Mimiron Firefighter pulls, measured

From the traces of window 214 (2026-12-23, build `f43c5bc90`): 30 pulls, 29 kills, 25-man, two tanks, four healers, item level 226. Figures are medians over
the 29 kills unless said otherwise. Scripts and parsed pulls: `D:/OBSRecordings/mimiron-study/replay/`.

**TLDR**
1. The 25 bots walk 27,400 yd a pull. Phase 4 takes 8,300, phase 3 6,340, the three handovers 6,000.
2. Phase 3's length is the biggest swing: 114 s with two core landings (19 kills), 147 s with three (10 kills).
3. A weak first landing is melee arriving late: every second they are missing on average costs 1.4 points of the unit's health.
4. They are late twice for one reason: nobody reads the yellow beam that marks an Assault Bot's pad 8 s before the bot appears.
5. In phase 4 the raid walks because the pile does: 110 yd a pull, 43 of them behind the tank as he comes out of Shock Blast. Half of phase 4's walking is
   the formation following (`arc spread`, 4,050 of 8,280 yd).
6. Melee leave a Shock Blast 0.5 s into its 4 s cast, stand 2 s at 20 yd although it reaches 15.2, and are out of reach 6 s a blast.
7. A pile that stands still takes no more fire damage than one that moves, and a new tank spot does not lower it. Flames are 9% of phase 4's damage.
8. A Water Spray hits only at the moment of its cast, and one fire bot never sprays twice within 5 s. Our sidestep treats its lane as always live.

## Phase 3

| Moment | s into the phase | Notes |
|---|---|---|
| Yellow beam 1 on a pad | 1 | npc 33856 casts 63292; the bot appears 8 s later on that spot |
| Assault Bot 1 appears / dies | 10 / 27 | 1.13M health with Emergency Mode |
| Beam 2, Assault Bot 2 appears / dies | 31, 40 / 75 | |
| Core 1 looted, used, unit lands | 28, 41, 45 | loot 0.6 s after the bot dies, landing 4.9 s after use |
| Landing 1 | 45 to 64 | unit 88% to 49%, 39 points [28 to 48] |
| Beam 3, Assault Bot 3 appears / dies | 84, 93 / 127 | a landing delays every spawn timer by 23 s |
| Core 2 used, unit lands | 95, 99 | from 40% |
| Landing 3, in 10 kills | 140 | from 9% |

**Damage a second in the first 41 s:** ranged 10.6k on the unit, 19.5k Assault Bot, 7.3k Junk Bots, 4.5k Bomb Bots; melee 11.7k Assault Bot, 6.6k Junk Bots. A
landed unit takes 93k from ranged and 84k from melee. In the air it loses 11.8k a second plus 3.0k for each ranged bot aiming at it. Ranged are within 31 yd
of it 90% of the time.

**Melee and Assault Bot 1.** They wait in handover 2's wall pocket until phase 3 opens (boss doc: "Melee, refused a `p3wedge` slot, keep the pocket").

| Pad row | Pulls | Melee away when it appears | s until they reach it | s to kill it, ranged helping |
|---|---|---|---|---|
| North-east, next to the pocket | 10 | 15 yd | 0.9 | 14.6 |
| South-east | 6 | 80 yd | 8.1 | 17.0 |
| West | 13 | 73 yd | 19.8 | 20.2 |

A melee bot in reach does 6.9k a second to it, so nine kill it alone in about 18 s. From where they stand today, melee alone would be later than 41 s in 13 of
29.

**Melee and the landed unit.** Points taken by landing 1 = 44.4 less 1.42 for every second the average melee bot is out of reach (r = -0.87). Mean 4.9 s,
worst over 12. 12 of 29 pulls lost 3 to 19 points this way, nearly all of them the long ones. Causes, in this order:
- The core is used at the moment the next Assault Bot appears, 34 to 41 yd away, and melee run to that one first. They are 21 yd from the unit when it lands
  in the weakest third of pulls, 9 to 13 in the strongest.
- The Water Spray sidestep then blocks the way in: 35 moves in a weak landing against 4 in a strong one.

**Water Spray (64619).** 52 a phase 3, 1.3 hits a pull. All 67 hits came in the same instant as the cast (0 ms cast time). The shortest gap between two sprays
of one bot was 5.08 s, the usual one 5.6. Core: spray, 5 s pause, turn to the nearest flame, walk to 5 yd, spray. Sidesteps cost about 1,440 yd in phase 3 and
260 in handover 3. By yards, 27% start under 3 s after that bot's last spray and 36% with its next one over 4 s away.

### Replay

Each pull's own health curve and damage rates with the change put in (`sim4.py`). The model of today is 3 s off at the median, so differences under 5 s mean
nothing.

| Change | Phase 3 median / mean / worst | Slower than today in |
|---|---|---|
| Today | 119 / 128 / 172 s | |
| A: melee under the unit when it lands | 118 / 126 / 165 | 3 of 29 |
| E: core used from the next bot's beam on, 9 s earlier | 118 / 126 / 165 | 9 |
| A + E | 108 / 119 / 159 | 2 |
| B: ranged on the unit until landing 1, Bomb Bots first (needs D), with D and E | 107 / 115 / 160 | 1 |
| A + B + D + E | 104 / 107 / 140 | 0 |
| **A + B + C + D + E** | **94 / 99 / 140** | **0** |

D is melee standing on the pad when the bot appears. C is the second core used at once when the unit is at or under 40%. C alone gains nothing: 128 mean,
slower in 11. Why E costs no spawn: the beam's own 8 s timer is not one of the delayed events, so once beam 2 is up its bot comes on time whatever lands.

## Phase 4

132 s, 115k a second, 8,300 yd. The pile (Leviathan carrying VX-001 and the unit) moves 110 yd a pull in 7.6 drags.

| Drag | Yd a pull | Why |
|---|---|---|
| Out of Shock Blast | 43 | tank runs to 20 yd, stands, the pile comes 11.2 yd after him; 3.8 blasts a phase |
| To a new tank spot | 37 | `UpdateMimironPhase4TankSpot`: more than 3 fires within 14 yd, 30 s hold; 2.7 a pull |
| Out of a Frost Bomb | 15 | tank's 34 yd flee |
| Rest | 15 | |

- **Shock Blast reaches 15 yd**, 4 s cast. The tank is at 20 yd 2 s into it and waits there. The blast goes, the pile covers 8.4 yd in the next second. The
  spot it ends on is where he fled to, never where it was, so drags add up instead of cancelling out.
- **Ranged and healers' places travel 2,256 yd a pull.** About 1,430 of it is the pile's own path, the rest the turns for the Laser Barrage. A block that
  stays put until a place is under 16 or over 36 yd from the pile still travels 1,165: a tolerance alone saves little while the pile keeps drifting one way.
- Walking by mechanic, tank / melee / ranged / healers: calm 36 s 233 / 801 / 497 / 186; Shock Blast 31 s 234 / 1,085 / 699 / 331; barrage 31 s
  115 / 459 / 650 / 248; bomb 37 s 255 / 1,172 / 948 / 386.
- **Walking by the rule that moved the bot,** yd a pull, melee / ranged / healers: `arc spread` 1,542 / 1,577 / 648; Frost Bomb 426 / 472 / 190; barrage
  260 / 312 / 111; Shock Blast 358 / 43 / 36; `reach melee` 439 of melee.
- **Melee and Shock Blast** (631 cases): out of reach 0.5 s after the cast starts, 15.5 yd out at 1 s, 20 yd from 2 s to 4 s, back 6.5 s after the cast
  starts, [5.2 to 9.5]. That is 6 s without a swing, 3.8 times a pull. The way out takes 1.2 s. The blast reaches 15.2 yd (boss doc); our run stops at 18 plus
  2. Six hits in 29 kills, all of them on bots still 5 to 15 yd from it.
- Shock Blast is no danger to ranged: their places are 18 to 24 yd out. Their 699 yd in those windows are the pile's drag.
- **Fire does not punish a pile that stays.** Damage taken in phase 4: Hand Pulse 75%, Flames 9%, Plasma Ball 9%, Bomb Bots 4%. Flames on ranged and healers,
  in thousands a second, by how long the pile has been in place: 0.9 under 10 s, 0.5 at 10 to 20 s, 1.6 at 20 to 30 s, 0.4 at 30 to 40 s, 0.6 past 40 s (few
  cases past 30 s, 133 s in all).
- **A new tank spot buys nothing we can measure:** 69 of them, 17 yd away. Fires within 14 yd go from 5 to 0, the raid's flames damage is 1.7k a second in the
  10 s before and 1.7k after.
- Calmest ten pulls (pile path 41 yd a minute) against the busiest ten (63): flames 1.4k against 1.7k, 132 against 138 s, 1.3 against 3.0 deaths. The
  correlations over all 29 are weak (0.03 to 0.18), so this only says that less movement does no harm.
- The parts lose 0.35 to 0.47% a second. The unit is the last to repair by 2 to 7 s. Heroism about 16 s in.

## Phases 1, 2 and the handovers

| | Length | Walks | What stands out |
|---|---|---|---|
| Pull | 13 s | 1,090 | from the north pocket |
| Phase 1 | 81 s | 3,160 | 178 yd of `set behind` by melee, though the Leviathan has no frontal; 138 of `combat formation move` by ranged |
| Handover 1 | 48 s | 2,150 | hold place about 40 yd out and back |
| Phase 2 | 82 s | 2,940 | |
| Handover 2 | 24 s | 2,110 | wall pocket 60 yd out and back |
| Phase 3 | 119 s | 6,340 | 1,440 of fire bot sidesteps, 226 of `set behind` |
| Handover 3 | 32 s | 1,740 | wall pocket again |

Distance from the boss: phase 1 ranged 21, healers 29; phase 2 ranged 24, healers 18; phase 4 ranged 23, healers 18, melee 8. Raid health 98 / 85 / 98 / 89%
in the four phases; healing wasted 42 / 29 / 41 / 31%.

The hold band, both pockets, the fire bots left alive and the off-tank on the unit are the user's calls. They are listed for size, not as targets.

# Professor Putricide 25H, round 44: fewer new places for ranged and healers

Read: window 268's 30 pulls at 25 heroic, build `5149ee4bc`. A bot-second is one bot walking for one second. Marks: `measured`,
`sourced`, `guess`; replay figures are named as such.

## 1. Answer

- **Do not spend a night on this.** In phases 1 to 3 none of 27 changes to the place rules saves a clear amount (replay).
- One clean cut is left, in the heroic transitions: pick the home place within 12 yd of home, not 9. Replay: 8 to 9% less walking
  there, about 26 bot-seconds a pull, 2 s a bot. Kill time should not move: he sets how long a transition lasts.
- Healers hardly heal on a stand walk: 0.10 casts a second, ranged 0.34, healers standing 0.78 (`measured`). Round 42's change, given
  to healers, is worth about 20 instants a pull, 2% of their casts (`guess`).
- Both can ride along with another build: no floor check, no ruling broken.
- **Why the scoreboard keeps sending this step:** it counts the ruled walks home as not needed. Without them the healers' loss is
  4.6%, under its 5% limit, not 6.4% (`measured`). Fix that first (section 4, change 1).

## 2. The layout

**Why ranged and healers take a new place.** Counts a pull are `measured`, the last column is replay.

| Cause | Places | Where it comes from | Avoidable? |
|---|---|---|---|
| Home, transitions | 64 | an eruption throws them about 26 yd, they walk back | Ruled (422), section 6 |
| Reach, phases | 61 | he, his tank or the ooze moved | Never walking into reach saves 19%, far too long out of reach; every milder rule 1 to 3% |
| Slime | 44 | 2.2 of them stand where a phase 2 slime lands; in phase 3 half are slimes over 10 s old that grew | No: standing apart or farther off saves nothing |
| Goo | 31 | 2 stand where a goo lands, one its target | No, same reason |
| Room edge | 25 | 15 leave the wall as the first slimes land there, the rest are thrown out | No: ruled opening (374) |
| Plague spacing | 13 | a carrier within 10 yd | Ruled (422); dropping it saves 3% |

**What would change**

| Role | Place | Who walks, when | How far | Why |
|---|---|---|---|---|
| Ranged, healers, both transitions | any clear point within **12 yd** (now 9) of home (4364.6, 3225.6) | as today, once over 14 yd off | up to 3 yd less a trip | home doesn't move, so a place at 12 yd lasts as long as one at 9 |
| All, phases 1 to 3 | as today | as today | as today | nothing better found |

Source for 12: a place is kept to 14 yd (`sourced`: `PutricideStands.cpp:121`).

**Places that need navprobe:** none. No new fixed place; the ring ends 28 yd from the room's centre, inside the probed rings
(`sourced`: boss doc, Floor probes), and each point still passes today's floor test.

## 3. Replay

Scratch folder `professor-putricide-r44`: `extract.py`, `prep.py` (read once), `sim.py` (replay), `cmp.py`, `attack3.py`, `noise.py`. All 30
pulls, 4 to 8 runs each. Every ranged and healer follows a copy of today's rules; slimes and goo aimed at a bot land where the replay
puts it, and an ooze follows its victim there. He, tanks and melee stay as recorded.

**How close today's replay comes**, a pull:

| | Recorded | Replayed |
|---|---|---|
| Yards, ranged / healers | 3,827 / 1,845 | 3,614 / 1,750 |
| Yards in the transitions, both | 2,465 | 2,257 |
| Transition eruptions on 9 or fewer | 2.1 | 2.4 |
| New places for reach / slime, phases | 61 / 44 | 64 / 52 |

**Over a fifth off:** places for spacing (13, replayed 48), goo hits (0.4, 2.4), blast hits (0.5, 1.6), healers' yards in phase 1 (24%
too many). Trust differences, not those totals. With spacing off, the ten drafts tried ranked much the same.

| Draft | All walking, median (range) | Pulls better | Cost |
|---|---|---|---|
| Today again, other random delays | -1% (-4 to +4) | 17 | this is the noise |
| **Home picked within 12 yd** | **-3% (-8 to +1)** | **29** | none seen: hits on 9 or fewer 34.6 → 35.1% |
| Within 13 yd | -5% (-11 to -2) | 30 | 34 → 37% |
| Home kept to 20 yd, picked within 14 | -9% (-15 to -6) | 30 | 34 → 39% |
| Ranged off home, ooze dead or at 10% | -3% (-9 to +2) | 25 | a ruling, section 6 |
| The two healers who never share, up to 25 yd from home | -3% (-8 to +1) | 29 | 34 → 35% |
| Ranged up to 38 (43) yd from him | -2% (-8 to +1) | 26 | too small |
| Ooze reach 32.5 (37.5) yd, now 30 (35) | -1% (-6 to +3) | 23 | too small |
| Wait 3 s before walking to an ooze | -3% (-8 to +2) | 26 | out of its reach 66 → 99 s |
| Wait 1.5 s before any walk into reach | -2% (-8 to +4) | 21 | out of his reach 30 → 49 s |
| Healers stay if three others reach the tank | -3% (-6 to +4) | 25 | out of his reach 36 → 104 s |
| Places away from the others | 0% (-9 to +8) | 16 | - |
| Phase 3 places 6 yd clear of growing slimes | 0% (-2 to +2) | 11 | - |

**Where the winner does worse:** it saves nothing in `631_52` and 6 bot-seconds in `631_64` and `631_54`. Eruptions on 9 or fewer rise most
in `631_51`, by 0.8 of about 7; design B goes from 31 to 32%.

**What it cannot show:** healing, deaths, kill time, and healers' casts on a walk. That change rests on the measured gap and on round
42, where it took ranged from 0.01 to 0.31 casts a second (`sourced`: round 42's plan, line 103; the reader).

## 4. What to change in the code

1. **The scoreboard, worth doing now.** `tools/botobs/raidobs/walks.py:325` can only call a whole rule a job. Let a boss reader name
   single walks: a stand walk whose last `pp.place` note says `home` is a job here, as `WALK_JOBS` (`professor_putricide.py:4113`) does for the stack.
2. **Healers use their turn on a stand walk.** `Jobs/PutricideStands.cpp:1152`, `IsPpDealerStride`: true for a healer holding
   `STAND_PLACE` too. The stand hold (`PutricideDefinition.cpp:133`) lets `ReachHeal` through: block it for a healer during such a walk,
   beside `:140`, or a freed turn could start a second walk. Leave stack, dodge, plague and kite walks alone.
3. **Home.** `Jobs/PutricideStands.cpp:122`: `HOME_PICK` 9 → 12.

## 5. How the test decides

Only if 2 or 3 ride along: 30 pulls at 25 heroic, `--window`. Under 28 kills both go out.

| Figure | Now | Aim | Back out |
|---|---|---|---|
| 2: healers' casts a second in the middle of a stand walk (add them at `professor_putricide.py:2559`, `:2585`) | 0.10 | 0.30 | under 0.20 |
| 3: `422.2` yards a minute, ranged / healers, at 80%; at 35% | 142 / 124; 122 / 111 | 130 / 114; 112 / 102 | no lower in either |
| 3: `422.3` transition eruptions on 9 or fewer | 63 of 211 (30%) | same | over 34% |

## 6. For the user

**Rulings, nothing planned against them:**

- **Home in the heroic transitions (422)** is the dearest: 26% of the replayed walking, 194 bot-seconds a pull. It earns it: without it
  56% of the transitions' eruptions hit 9 or fewer, not 34%.
- Part of it buys little: ranged walk back even when the ooze is dead or nearly dead, about 17 bot-seconds a pull. Of 52 oozes at
  10% or less with nobody rooted 3 erupted again; at 20% 25 of 60 did (`measured`).
- **Walking into reach of a live ooze (361, 362 c):** waiting 3 s first saves 3%, for 33 bot-seconds more out of its reach.

**Not studied:** the melee's walks; round 42 covers their places. No idea here lacks a source.

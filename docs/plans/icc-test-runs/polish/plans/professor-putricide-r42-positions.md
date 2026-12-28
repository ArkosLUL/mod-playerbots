# Professor Putricide 25H, round 42: where the melee stand, and what they do on the way

Read: window 231's 30 pulls at 25 heroic; 12 of window 233's at 25 normal as a check. A bot-second is one bot for one second.
Marks: `measured`, `sourced`, `guess`; replay figures are named as such.

## 1. Answer

- **Build two small changes**, no floor check, no ruling broken. Together about 4 to 6 s of a 6:57 kill (`guess`), 3 to 4 of it melee.
- **1. A stand walk gives its turn back**, so damage dealers hit on the way. Now the walk takes them all: in the middle of one, in his
  reach, melee cast 0.08 times a second, standing 0.67 (`measured`).
- **2. Melee may stop close behind him**, not only at the rim of his reach. Replay: bot-seconds walked in his reach but turned away
  from him 125 → 64 a pull, yards 8% fewer, less damage missed in 30 of 30 pulls.
- Cost: more melee within 6.5 yd of him, so a slime at their feet lands nearer him.
- Walks to the oozes and the cloud stay: needed or ruled.

## 2. Where the walks come from

Bot-seconds a pull, all 8 or 9 melee (`measured`). Last column: damage missed against standing in reach (16k a second), as
seconds of kill in phases 1 to 3, median. It is a ceiling: energy saved on a walk is spent after it.

| State | P1 | 80% | P2 | 35% | P3 | Ceiling | What would spare it |
|---|---|---|---|---|---|---|---|
| To him, out of reach | 64 | 22 | 77 | 36 | 69 | 10.4 s | little: the pull's run, ways back from adds, his moves |
| **To him, already in reach** | 60 | 7 | 101 | 14 | 80 | **5.8 s** | **changes 1 and 2** |
| Dodge | 35 | 25 | 91 | 21 | 32 | 5.9 s | not studied; 41% needed for a hit (page) |
| No target: hold or threat | 69 | 1 | 39 | 1 | 18 | 4.9 s | ruled holds, section 7 |
| To an ooze, out of reach | 31 | 50 | 57 | 46 | 0 | 3.3 s | nothing: they must reach it |
| To a cloud, out of reach | 10 | 60 | 55 | 48 | 1 | 2.5 s | ruling 363 |
| Round a slime to an add | 25 | 0 | 37 | 0 | 0 | 2.4 s | ruling 379 |
| Thrown | 26 | 28 | 37 | 23 | 0 | 2.3 s | nothing |

- **Behind him:** the walks to his back start 68 times a pull in P2 and 85 in P3. Most time in P2: back from an add or a throw, 106 of
  172 s, 48 of it already in his reach. In P3: he moved (54 of 146 s), after a dodge (34), he turned (20) (`measured`).
- **Why in reach costs so much:** facing him on a walk they deal 14.7k a second, turned away 4.1k, standing 16.0k (`measured`).
  Today's rule offers only points at 9 yd or at their own distance (`PutricideStands.cpp:498`), so a bot coming from his front runs round or past him.
- **Two rules to and fro: not found.** 1 to 2% of P2's 35 trips to an add end within 5 s. At 80% a fifth of the 6.6 cloud trips
  never reach it, 4 bot-seconds a pull.
- **Walks to an add cost nothing once in reach** (15 to 22k a second, `measured`): `reach melee` lets them hit as they go.

## 3. The layout

| Role | Place | Who walks, when | How far | Why |
|---|---|---|---|---|
| Melee on him, all phases | nearest clear point within 75° of his back (else 90°, as today), at 2, 4, 6 yd **or** today's distances | as today: out of reach, off his back, in slime or a blast | to the first point that fits | ruling 342, 422; they deal as much at 3 to 6.5 yd (16.5k, 16.8k) as at 8.5 to 10.5 (15.5k, 16.3k) (`measured`) |
| Melee on an add | as today | as today | as today | rulings 363, 379, 237 |
| Damage dealers on a stand walk | as today | as today, but they use instants on the way | | same change on Sindragosa: "Holds, every aim met" (`sourced`: polish/sindragosa.md:79) |

**Places that need navprobe:** none. The new points hang on him and pass today's `StandFouled` floor test.

## 4. Replay

Scripts: scratch folder `professor-putricide-r42`, `sim.py` (replay), `m1` to `m7` (measurements). Each stretch in which a
melee bot has him as target is replayed from where it stood; he, his victim, slimes and bombs as recorded.

**How close it comes** (median a pull, recorded / replayed): yards P1 427 / 375, P2 1,377 / 1,215, P3 1,184 / 1,083: 9 to 12% short.
**Out of reach misses the one-fifth rule** (P2 105 / 64 s, P3 88 / 60), and in P3 replayed bots stand nearer him. Trust
differences, not totals; I claim nothing on time out of reach.

| Draft | Yards | Turned away in reach, P1 / P2 / P3 | In slime, P2 / P3 | Missed damage saved a pull | Pulls better |
|---|---|---|---|---|---|
| Today | | 11 / 58 / 51 s | 8.9 / 12.3 s | | |
| **A: also 2, 4, 6 yd** | -8% (-12 to -2) | 4 / 29 / 30 | 6.5 / 7.6 | **865k (97k to 1.9M)** | 30 of 30 |
| B: also 4, 6 yd | -6% | 5 / 33 / 33 | 6.5 / 8.5 | 736k | 30 of 30 |
| C: aim at where he is being dragged | -4% | 11 / 50 / 51 | 9.9 / 12.3 | -93k: longer out of reach | 5 of 30 |

- The raid deals about 250k a second in P2 and P3, so A is worth 2.5 to 3.5 s of kill (`guess`; the low end prices a second turned
  away at the 0.5 to 0.6 s of damage a regression gives).
- At 25 normal: 1.07M, 12 of 12 pulls better.
- **Change 1 is not in the replay.** Melee spend 130 bot-seconds a pull in the middle of a walk in his reach. At `reach
  melee`'s rate (0.30 casts a second) or a little more that is 1 to 2 s of kill (`guess`). Ranged walk 130 such seconds in P1 to P3 at
  0.01 casts a second: 1 to 2 s more (`guess`).

**Where A does worse:** longer in slime by over 0.5 s in 5 pulls, in gas in 6, longer out of reach in 1. Time within 6.5 yd of him in P2 goes from 31 to 211 of
727 bot-seconds. A slime at the feet of a bot that near moved him in 89% of 9 cases, at 6.5 to 11 yd in 73% of 70 (`measured`): about 0.1 more moves
a pull (`guess`). Pairs of
melee within 3 yd stay the same over the fight, 9% more in P3, where Unbound Plague could jump a little more.
**Change 1's risk** (`guess`): a bot that has just cast may turn to a dodge later, as one that stands does today.

**What it cannot show:** goo, his answer to slimes that land elsewhere, healing, kill time.

## 5. What to change in the code

All in `src/Ai/Raid/ICC/Putricide/`, one commit each so either can go back alone.

1. **The turn.** `Classes/PutricideActions.cpp:559-562`, `IccPutricideStandAction::Execute`: when the walk is already in flight to the
   same spot, return false for a damage dealer; when a walk is issued, return true as now. New predicate beside `IsPpReachingTank`
   (`Jobs/PutricideStands.cpp:1138`): `IsRaidDpsBot(bot)` and a held stand `STAND_MELEE`, `STAND_ROUND` or `STAND_PLACE`. Model: `IsSgDealerStride`,
   `Sindragosa/Jobs/SindragosaWalks.cpp`, commit `7bb049ffc`. `NotePpWade` must still run.
   - Safe as other movers stay blocked by `icc putricide stand hold` and `spell movers` in `PutricideDefinition.cpp`, and
     `PlayerbotAI.cpp:3571` refuses a cast with a cast time on the move.
   - Leave healers out: that hold keeps `ReachHeal`, so a freed turn could start a second walk. Leave tanks, dodge, stack, kite and plague as they are.
2. **The places.** `Jobs/PutricideStands.cpp:498`: add 2, 4 and 6 yd to the radii, as constants beside `MELEE_BEARINGS`. The pick stays "shortest walk", angles
   and slime margins too.
3. **The reader.** `tools/botobs/bosses/professor_putricide.py`, `--window`: add the first two rows of section 6. Direction must come from the steps, not
   the facing: casting turns a bot. `m7.py` has both.

## 6. How the test decides

Kill time will not show it: the designs differ by 40 s. 30 pulls at 25 heroic, `measured` now:

| Figure | Now | Aim | Back out |
|---|---|---|---|
| Change 1: casts a second in the middle of a stand walk, melee in his reach (ranged anywhere) | 0.08 (0.01) | 0.30 (0.15) | under 0.15 (0.05) |
| Change 2: seconds a pull melee step away from him in his reach, stand walks, P1 to P3 | 142 | 90 | over 125 |
| `422.5` melee yards a minute, P2 / P3 | 181 / 122 | 167 / 112 | change 2: both at or over now |

Guards: `422.6` his yards a minute, P2 84, P3 88: change 2 goes out if either passes 100. Slime `422.5`: 1.0 s a minute, out over 1.5.
Unbound Plague deaths: 1 in 30 pulls, out at 5.

## 7. For the user

- **Rulings in the way:** none is broken. What they cost the melee, as ceilings: clouds (363) 2.5 s of kill, round slimes
  (379) 2.4 s.
- **The holds (316, 331, 341), nothing proposed.** They last a median 17.5 s before 80% and 20.5 s before 35%, by `pp.gate`; round 41
  counted 52 s by damage stopped. Of the melee's 327 bot-seconds in them **30% are on an add in reach, 39% on the way to one, thrown or
  dodging, 31% without a target**. Of those 101, 69 pass while the next experiment is due and nothing else lives; 31 while an add
  lives that they may not hit, mostly a cloud about to pick again (`measured`, the reason a `guess`).
- **Left open:** walking to the green ooze's spawn before it appears, in the hold before an ooze. Under 1 s (`guess`), not
  replayed. Dodges, 5.9 s at most, were not studied for want of time.

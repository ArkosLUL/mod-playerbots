# Our Val'kyr phase at 25 heroic: server rules, 62 pulls, replay

62 pulls of 27 December 2026: 31 of window 247 (`bffe98533`), 31 of window 251 (`cae373483`, round 58 with Bloodlust in wave two). Both still had
the limit of 6 siphoners; `cd3671c36` raised it to 12 afterwards. Figures are measured unless marked **Estimate** or **Replay**. "C" is the middle of
the platform, "r" yards from it, bearings in degrees as in the boss doc. A siphoner is a Val'kyr done with her player.

## 1. Rules read in the core and the data

| Rule | Where |
|---|---|
| A 25 heroic Val'kyr flies 5.6 yd/s, 2.8 at the strongest slow: Wings of the Damned stops slows at half speed. Roots, freezes and knockbacks do nothing | `creature_template` 39122, `creature_immunities` -219 |
| She flies to the drop marker nearest to the grab. The ten markers stand at r 64 to 68, Z 845.9, bearings 15, 53, 80, 106, 125, 241, 267, 295, 320, 343 | `boss_the_lich_king.cpp`, `npc_valkyr_shadowguard`, `EVENT_CHARGE` |
| In heroic she becomes a siphoner in every case: at half health and also after a drop over the edge | same, `GoSiphon` |
| Nobody carried can attack or cast: her seat (6186) lacks the flag for it | `VehicleSeat.dbc`, `Spell.cpp` `CheckCast`, `CombatHandler.cpp` |
| Tanks he hit in the last 60 s and the Defile target are never taken | `spell_the_lich_king_valkyr_target_search` |
| Once dropped, a player may cast at once. Only falling to Z 700 kills | same file; `LichKingFall.cpp` |

**The three ways back.** The floor holds out to 47 to 49 yd on every flight line (navprobe with platform 9257 and precipice 9256 placed). The drop is at
r 64 to 65, 5 yd above the floor, facing outward. Without help a player is below the floor 0.7 s later.

| Class | Spell | What it does from the drop | Limits |
|---|---|---|---|
| Hunter | Disengage 781 | 20 yd/s back, 7.5 up: about 24 yd, landing near r 42 | He faces outward already, so no turn. Within 0.5 s. Our general code for a bot's own jump assumes level ground, 15.6 yd, which ends at r 49 on the rim: lay the jump with the real height |
| Mage | Blink 1953 | 20 yd forward at the same height, to r 44 | Turn to C first. Only while `MOVEMENTFLAG_FALLING` is set, which `KeepFalling` clears. Within 0.7 s |
| Warlock | Demonic Circle: Teleport 48020 | to the circle | 40 yd reach, so the circle must lie on the flight line. 30 s cooldown, a wave comes every 45 s. No hurry: 3 s of falling are fine |

One circle at bearing 281, r 30 (509.35, -2154.11, 840.86) is 36 yd from both main drop points, 267 and 295. They took 86% of our drops. The marker at 125
(12%, used from the third camp) needs a circle of its own near bearing 125, r 30.

## 2. Who is lost

1,296 grabs: 746 fell to their death, 459 let go over the floor, 64 died in the air, 27 unclear.

| | Of about 23 who can be taken | Share of the 746 falls |
|---|---|---|
| 3 warlocks, 2 hunters, 2 mages | 7 | 235 (31%), 3.8 a pull |
| everybody else | 16 | 511 |

Two of three waves take at least one of the seven (counted: 1 - 16 x 15 x 14 / (23 x 22 x 21) = 68%).

| Wave | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| Pulls that reach the next one | 60 | 59 | 59 | 57 | 52 | 48 | 38 | 30 |
| Alive at its start | 24.6 | 24.1 | 22.9 | 21.4 | 20.4 | 18.6 | 16.9 | 15.0 |
| Dead by a drop | 0.4 | 1.2 | 1.5 | 1.7 | 1.9 | 2.4 | 2.6 | 2.7 |
| Dead otherwise | 0.6 | 0.0 | 0.6 | 1.0 | 0.9 | 1.4 | 0.8 | 4.1 |
| His health in % | 69.3 | 65.5 | 61.2 | 58.2 | 55.5 | 53.0 | 51.2 | 49.2 |

With 15 or more alive, 8.0 of 10.2 deaths a pull are drops. So the phase is lost at the edge, and the later deaths follow from it.

## 3. Why the raid cannot free three

- **She crosses r 48.5 a median 19.6 s after the grab** (10th to 90th percentile 13.4 to 23.6) and drops at 22.5 to 25 s. She stands stunned 30% of the time.
- **A wave needs 5.84M** (three times half of 3.89M). With 16 to 18 dealers on foot the raid puts 2.3M on the three in 8 s, 3.5M in 12, 4.4M in 16, 5.1M in
  20.
- **Per head we are level with real raids.** 5.1M in 20 s is 255k a second. `inv` (no zone buff) frees three of 2.99M in about 17 s, 264k a second. Ours have
  1.3 times the health, which is settled (443). Without self-savers there is nothing left to close that gap.
- A dealer on foot gives the called one about 10.5k a second and each uncalled one in the pile 4k (15 or more on foot; 9k and 2.8k with fewer than 9).

| Dealers on foot | 16 to 18 | 14 to 15 | 12 to 13 | 10 to 11 | 7 to 9 |
|---|---|---|---|---|---|
| Freed of 3 | 2.1 | 1.7 to 1.9 | 1.0 | 0.6 | 0.1 |

**With one self-saver left alone a wave needs 3.89M.** That is what 16 dealers do in 17 to 18 s.

## 4. Where his damage goes

| A dealer on foot gives him, k a second | 0 to 6 siphoners up | 7 to 12 | 13 or more |
|---|---|---|---|
| between waves, 15 or more on foot | 9.9 | 5.5 | |
| between waves, 12 to 14 | 9.7 | 5.8 | 3.6 |
| while somebody is carried, 15 or more | 5.5 | 4.2 | |

- **The siphoner limit nearly halves his damage once it is passed.** Three come a wave, so a limit of 6 is passed in wave three, 12 in wave five.
- **Hunters box him.** In 52% of their calm time on him they stand too near to shoot: the ranged pile is a median 8.5 yd from him (5.2 to 11.9). Steady Shot
  falls from 16 to 20 a minute to 5, Raptor Strike and Mongoose Bite rise to 5 to 6. 8.3k a second inside, 11.5k outside. The other ranged lose nothing there.
- **He needs 149k a second** from the pull to the Berserk (round 58's plan). In phase two he gets about 113k in the first waves and 60 to 75k later.

## 5. Flight lines

| | |
|---|---|
| Marker flown to | 267 in 58% of carries, 295 in 27%, 125 in 12%, 241 in 3% |
| All three on one line (within 8°) | 90% of waves: the camp rule of the first study works |
| From grab to marker | median 54 yd (48 to 59); 64 from C itself |
| Seconds to r 50 by that length | 48 to 52 yd: 19.0; 52 to 56: 20.0; 56 to 60: 21.2 |

The camp's plan (240, r 8) gives 57 yd, the players are taken at a median r 11. Farther in, at (235, r 5), the flight is 3 yd longer, but the pile may only be
3 yd wide before the wave splits. Worth about 1 s: not proposed.

## 6. Replay

Wave by wave, 1,500 runs a row, drawn from the rates of sections 3 and 4, our roster, resurrections and other deaths as recorded. The burst of each wave is
fitted to the recorded drop deaths. The recorded plan comes out at 15.4 alive in wave six against 18.6 recorded, partly because the record counts only pulls
that got there, and his health there at 54.5 against 53.0. So read the rows against each other, not as a forecast.

"Back" is the share of the three classes' drops that end on the floor. "Left alone" means their Val'kyrs are not called.

| Plan | Alive in wave six | Lost to drops, waves 1 to 6 | His health in wave six | Reach 40% by wave nine |
|---|---|---|---|---|
| **Today** (limit 12, Bloodlust in wave two) | 16.0 | 8.8 | 51.6 | 7% |
| Warlocks back 85%, still called | 17.3 | 7.5 | 51.3 | 9% |
| Warlocks back 85%, left alone | 17.8 | 6.9 | 50.9 | 12% |
| Warlocks and hunters back 85%, left alone | 18.7 | 5.7 | 50.3 | 17% |
| All three classes back 85%, still called | 18.6 | 5.7 | 50.9 | 15% |
| **All three back 85%, left alone** (A) | **19.3** | **4.9** | **49.8** | **27%** |
| A at 100%, 70%, 50% | 20.3, 18.3, 17.1 | 3.6, 6.2, 7.6 | 49.3, 50.4, 50.8 | 36%, 17%, 10% |
| Siphoners never shot, nothing else | 16.0 | 9.0 | 50.7 | 18% |
| Hunters out of his melee reach, nothing else | 15.9 | 8.9 | 51.2 | 9% |
| A, siphoner limit 18 | 19.4 | 4.8 | 48.5 | 45% |
| **A, siphoners never shot** (B) | **19.4** | **4.7** | **48.5** | **60%** |
| B, hunters out of his melee reach | 19.4 | 4.8 | 48.0 | 64% |
| **B, the three classes stand apart** | **19.5** | **4.8** | **47.8** | **68%** (wave seven, 310 s) |
| the same with 70% back | 18.4 | 6.0 | 48.4 | 53% |

**Tried and out:** "do not start on a Val'kyr that cannot be freed in time". It costs lives (16.0 to 14.6 alive) and gives him no more damage in the end.

**Not in the replay:** that more living healers and shields also save others; that more siphoners hurt the raid more (0.6 to 0.9k a second each, round 58,
against 36k in all), so the rows without a limit are the best case; what happens when a self-saver lands in a Defile.

## Method

Copies of the traces, parsed once; scripts `a1` to `a9`, `b1` to `b7`, `seat.py`, `probe.sh` in the session's scratch folder `lkv/`, not kept. The rates come
from the health bars of the Val'kyrs and `lk.focus`, the fate from `lk.drop`.

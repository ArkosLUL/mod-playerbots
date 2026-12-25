# Marrowgar 25H: our own pulls

30 pulls of window 199 (2026-12-20, `631_1041` to `631_1075`), all kills. Scripts in `lm/` (the plan's Files); the script behind a figure is named next to it.

**In short**
1. **Bots sink through the floor:** 28 times in 18 of 30 pulls (23 hunters, 5 warlocks), 22 of them within 12 s after a storm, 6 in the first 13 s. It is the
   cause of 5, likely 6, of our 6 Impaled deaths. The places of the outside group are derived from where he stands, and right after a storm he stands on an
   anchor.
2. **A storm costs 28% of our damage, nearly all melee's:** they reach him 33% of the time. Two storms: about 3.3M, 14 s of 192.
3. **Healing has room:** in a storm 65% of it is wasted, 66k a second.
4. **Half of all walking is the storms':** 2,870 of 5,600 yd a pull (cast 449, storm 1,408, first 10 s after it 1,009).
5. The calm parts are fine: he doesn't move, tanks 2%, inside bots 8 to 9%, baits 17% of the time, and nobody's place shifts.
6. Bone Slice kills 8 in 4 pulls (`slice2.py`), and in 3 of them the tanks were still finding their places, 7 to 15 yd apart, as it resumed: 1052 and 1074
   after a storm (it splits onto the ranged beside his victim), 1073 at the pull. In 1068 they split up at 183 s, just as it resumed. Nothing of its own to
   fix: a storm that ends nearer to his spot shortens the scramble.

## The falls (`fall.py`, `fallcost.py`, `imp.py`, `ign.py`)

- **What happens:** `BaitSlot(from, index)` (`Jobs/MarrowgarCommon.cpp:40`) lays the outside places 31 yd from `from`, his settled position (`StandBoss`,
  `Jobs/MarrowgarStands.cpp`). A storm ends with him on an anchor, settled within 0.5 s. From the anchor at (-367, 2181.6) the hunter on it is ordered to
  (-343.2, 2161.6), from the one at (-367, 2240.4) to (-343.2, 2260.4). `ValidateFloorPoint` keeps x and y there, `UpdateStand` then takes the raw point, and
  the walk sinks: 0.3 to 0.5 s after the order the bot loses 6 to 8 yd of height a second.
- **navprobe:** those points are off the mesh, ground at z -155.8. Of the ring 31 yd round each of the two anchors 11 of 36 headings are. The ring round his
  own spot is solid on the whole entrance side (off only from 140 to 240 degrees, behind the tanks).
- **The six at the start** go to (-346, 2237) and (-347, 2237): he was pulled 10 yd toward the door, the places moved with him past the wall.
- **Cost:** 21 bot seconds a pull under the floor at 2.4k damage a second against a hunter's 10.4k. A spike that lands on such a bot stands at z 21.8, 2, -6,
  -17, -155.6: nobody can target it, the ranged ordered to it stand still without a target (27 bot seconds a pull at 3.9k), no healer reaches the victim, dead
  8 to 11 s later.
- Deaths: pulls 1052, 1056, 1062, 1068, 1072; 1063 with a spike at z 39.3, 3 yd under the floor, 46 s long.
- Not only after storms: once he ended 45 yd off his spot, all inside bots and baits also run toward places round the anchor for a moment and back.

## Time (`first.py`, `curve.py`)

| | Normal 1 | Storm 1 | Normal 2 | Storm 2 | Normal 3 |
|---|---|---|---|---|---|
| Length, s | 48 | 30 | 59 | 30 | 20 |
| His health at its start | 100% | 68% | 56% | 21% | 10% |
| His health lost a second | 0.67% | 0.40% | 0.56% | 0.37% | about 0.5% |
| Melee damage a second | 138k | 71k | 125k | 70k | 106k |
| Ranged | 126k | 100k | 106k | 98k | 103k |

- In a storm, melee deal 85 to 110k a second in the 2 s blocks when he passes, 23 to 60k in the others.
- **After a storm** he is 45 yd off his spot (median), back within 8 yd after 5.2 s, 90% of the time within 8.6 s; melee reach him 45% in the first 2 s, then
  80 to 90% until 14 s. About 1 s a storm.
- **The start:** melee in reach after 1.8 s, first damage 2.8 s, ranged 3.8 s. Against 150k a second later, the first 10 s lose about 1.6M, 7 s, part of it
  unavoidable. Heroism at 8.7 to 22 s, a median 12, so it ends 1 to 11 s into the first storm in the later half.
- **Spikes:** 31 a pull, 113.4k health each. Inside him they live 1.7 s, 14 to 25 yd out 3.7 s, outside 5.3 s (p90 8.9). Bots spend 113 seconds a pull on
  them.
- Threat stops: melee 22, ranged 37 bot seconds a pull. Nothing to win.

## Storms (`curve.py`, `heal.py`, `land.py`, `storm.py`)

- Damage taken 35.4k a second from Bone Storm, 4.5k from spikes and Coldflame; healed 36k that counts, 66k wasted (outside a storm 16k and 65k). A bot's
  lowest health in a storm: median 81%, tenth percentile 62%, 0.2 bots a storm under 35%.
- What a hit does: 12.2k / sqrt(distance - 9), 13.6k within 3 yd, 4.6k at 15, 3.4k at 21, 2.5k at 33.
- Charges: 231 of 352 land on an anchor, 81 beside one on its holder who had stepped away, 40 on somebody else.
- **Why a holder is off his anchor** (`whyoff.py`): he drops the cross at the holder's feet, the holder dodges it, and the next charge at that player ends
  there. In 93 of the 121 off-anchor charges the player's last order was a Coldflame dodge. Such a charge ends 21 yd from the middle of the raid at the tenth
  percentile (32 for one on an anchor) and is followed by 4.1 hits over 9k instead of 2.1. With anchors nearer to the raid a holder must dodge along the ring,
  never inward.

**The model on other layouts** (the raid stays inside his spot and doesn't walk; anchor angles: 180 is the tanks' side, 0 the entrance)

| Anchors | Melee reach | Mean hit on the raid | Hits over 9k a storm | Coldflame cross passes the raid at |
|---|---|---|---|---|
| Today: 34 yd, 180/60/300, raid 17 yd from him at the start | 25% (measured 33%) | 2.9k (2.8k) | 0 | 8.8 yd |
| 20 yd, 180/60/300 | 100% | 5.0k | 1.9 | 5.2 yd, too close: bots dodge at 5 |
| 21 yd, 180/65/295 | 100% | 4.9k | 1.7 | 7.2 yd |
| **21 yd, 180/70/290** | 100% | 4.8k | 1.9 | 8.9 yd |
| 21 yd, 180/75/285 | 100% | 4.8k | 1.9 | 10.5 yd |
| 20 yd, 180/90/270 | 100% | 4.8k | 1.9 | 14.1 yd, but he crosses the raid between 90 and 270 |
| 20 yd, two opposite soaks (90/270) | 100% | 7.5k | 7.1 | 14.1 yd: every charge crosses the raid |
| 24 yd, 180/65/295 | 48% | 4.4k | 1.7 | 8.2 yd |

- One of the hits over 9k is always the first tick: it lands as the cast ends, with the raid still inside him.
- navprobe `--nav 0x09`: rings of 18, 20, 21 and 22 yd round his spot are solid (z 42.0) and see his spot on all 24 headings.
- Worth (Estimate): melee at their normal 125k a second in both storms, 3.2M; no walk at the cast and after it, about 0.4M: **15 s, a median near 2:57**. Bone
  Storm then does about 60k a second against 102k raw healing. **Walking about -2,000 of 5,600 yd.**
- Closer anchors also put a soak's spike within everybody's 28 yd: ten of our storm spikes stood untouched for 3 to 22 s because no ranged bot was near
  enough.

**Does the raid survive it?** (`survive2.py`, `firsthit.py`: all 60 recorded storms replayed with the bots' own health, other damage and heals)

| Storm | Lowest health of a bot, median | Tenth percentile | Bots under 35% a storm | Deaths a storm |
|---|---|---|---|---|
| Today's hits | 72% | 53% | 0.7 | 0.02 |
| Soaks at 21 yd, heals stay on whom they were cast (healers never react) | 50% | 21% | 5.9 | 0.85 |
| Same, heals over 2.5k that would be wasted go to the lowest bot | 57% | 37% | 2.2 | 0.03 |
| Same, with 20% less damage in the first 10 s | 63% | 43% | 0.85 | 0.02 |

- The two middle rows are the bounds; the truth lies between them and only a test tells where. Soaks at 20 or 24 yd give the same picture.
- **The first hit is the risk, not the storm:** it lands as the cast ends, before he has moved a yard, 12.2k on everybody within 10 yd of his centre in every
  layout. 124 of the 132 bots under 35% are at their lowest right then, and they enter the storm at a median 63% health. So the healers must fill everybody up
  in the 3 s cast, and a raid cooldown belongs on the first seconds.

## Outside group and spikes (`bait.py`, `ign.py`, `steady.py`, `slot.py`)

- Eight outside: 2 hunters, 3 warlocks, 1 shaman, 1 priest, 1 druid or mage. The core needs one player beyond 22.75 yd who isn't Impaled; with nobody out
  there a line starts 10.1 yd from him and still misses everybody inside 5.6 yd, but may run over the tanks.
- They move 61 to 95 yd a minute, twice the inside bots. In the calm parts: 167 yd a pull dodging, 401 walking back, 158 walking to a spike.
- **A healer's spike takes every ranged bot** (`GetLmTarget`, `Jobs/MarrowgarTargets.cpp`, the pool is the healers' spikes alone): of 21 spikes left alone for
  3 s or more between storms, 14 waited behind one. None of those on solid ground killed anybody.
- Coldflame hits a pull: baits 3.1 between storms and 5.4 in them, tanks 4.5, inside bots 4.1 and 2.6.

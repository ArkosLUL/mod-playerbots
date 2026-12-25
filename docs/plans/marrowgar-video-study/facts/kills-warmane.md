# Seventeen Marrowgar kills on Warmane: where the raid stands in a storm, what a storm costs, who walks

## TLDR

1. **A storm costs these raids 14% of their damage on him (median of 14), us 29% by the same count.** The nearer the soaks, the less: 18 to 24 yd from the
   raid lose 7% on average (9 raids), 25 to 33 yd lose 24% (4 raids). Ours stand 34 yd out.
2. **In 13 of the 14 raids whose map can be read the raid is one pile between two opposite soaks,** and he runs through it on every charge. One soak is the
   main tank, who stays about where he tanked. One raid does it on our own axis (tank at the back, soak toward the door) and loses nothing in storms 2 and 3.
3. **Melee keep hitting.** In one guild's three kills seven melee deal 14.5k a second in storms and 14.2k outside them. Our melee as a group fall to about
   55%.
4. **Outside him stand one or two hunters, nobody else,** in all 13 raids that can be counted. Ours: 8 bots.
5. **People inside him don't walk between storms:** 0 to 9 yd a whole kill in 8 of 10, at most 30. Nobody walks at the cast but one feral. After a storm he is
   fought near where it ended.
6. **The price is health, not deaths** (measured in two kills): the raid's mean is 82 to 89% in a storm and the lowest player at 55 to 66%, with 3 or 4
   healers. That is what our storm model predicts. The first tick hurts most.

## Basis

All 25 heroic but the last row. "Pool" is his health. Lordaeron has no zone buff, Icecrown has one (30%, Inference). Ours: 30% buff, 40.8M, 2 tanks, 5
healers.

| Name | Video | Recording player | Server, date | Pool | Length | Bloodlust after |
|---|---|---|---|---|---|---|
| **rog** | `0IoUr2qYHvc` | combat rogue, 3 healers | Lordaeron 2026-09, guild G | 47.1M | 3:14 | 2.5 s |
| **mage** | `xC8C_V5LCLI` | fire mage | Lordaeron 2026-10, guild G | 47.1M | 3:27 | none, debuff still up |
| **sham** | `NmVwq2A2ky4` | restoration shaman, 4 healers | Lordaeron 2026-08, guild G | 47.1M | 3:27 | none, debuff still up |
| **mage2** | `OdT7-LNsfbQ` | fire mage | Lordaeron 2021-11 | 47.1M | 3:13 | 5 s |
| **sham3h** | `7o901aG9uGc` | restoration shaman, 3 healers | Lordaeron 2022-11 | 47.1M | 3:14 | 10.5 s |
| **ptank** | `2at4qSsQGt0` | paladin tank | Lordaeron 2020-09 | 47.1M (Inference) | 4:06 | not timed |
| **boom** | `uUT5_X0edjA` | balance druid | Lordaeron 2023-07, guild O | 47.1M | 4:10 | not timed |
| **ret** | `wifjnYNSgCU` | retribution paladin | Lordaeron 2020-10 | 47.1M | 4:17 | not timed |
| **fury** | `AFYeGC7fXdU` | fury warrior | Lordaeron 2023-04, guild O | 47.1M | 4:24 | 4.5 s |
| **disc** | `QOIGoxz0Bls` | discipline priest | Lordaeron 2024-12 | 47.1M | 4:39 | not timed |
| **demo** | `o_m60eqm5N0` | demonology warlock | Lordaeron 2023-06, guild O | 47.1M | 4:40 | not timed |
| **feral** | `ljUhLwH1Zak` | feral druid | Lordaeron 2023-03 | 47.1M | 4:44 | not timed |
| **hunt** | `IzDYo4QdpSc` | hunter | Lordaeron 2023-03, guild O | 47.1M | 4:44 | 6.6 s |
| **hpal2h** | `f5zO3JRv8y8` | holy paladin, 2 healers, 1 tank | Icecrown 2023-03 | 31.4M (Inference) | 1:40 | not timed |
| **speed** | `OAqSHrH0L-o` | speed kill, 1 tank, 1 healer | Icecrown 2023-06 | 31.4M | 1:07 | 3.4 s |
| **rank1** | `P6AqkR5IKHY` | demonology warlock, fastest kill | 2026-03 | 31.4M (Inference) | about 0:52 | not timed |
| **ptankI** | `_yWBTfyu-Ys` | paladin tank | Icecrown 2019, **25 normal** | 23.7M | 1:49 | 3 s |

- **`bMGy74pdqm0` is a Lady Deathwhisper kill,** not his. The plan lists it for this sheet by mistake.
- **The best match for us: rog, mage, sham, mage2, sham3h.** 228 to 244k damage a second on him over the kill, ours 212k (40.8M in 192 s). The other Lordaeron
  raids deal 166 to 191k. hpal2h, speed and rank1 deal 314 to 600k: useless for lengths.
- **Seventeen videos are not seventeen raids:** rog, mage and sham are one guild, boom, fury, demo and hunt another.
- Frames: `build-icc-wt/_guides/img/video/lord-marrowgar-kill/`, `<name>-MMSS.jpg` in video time, and the sheets named below.
- **How exact.** His health: read 4 times a second, to 0.1% in most, in 1% steps in rog, mage, sham, ptank and hpal2h. Storm times: from the boss mod's
  timers, about 0.5 s (sham3h's storm ends about 2.5 s). The recorder's own place: minimap against known coordinates, 0.1 yd in rog and 0.5 yd in mage where
  the screen shows them. Other players: dots on the minimap, about 3 yd. ret and disc turn their maps, so only distances were read there.

## 1. His health through the fight

Health in percent as a storm lands and as it ends, with the video time. "Ratio" = health lost a second in storms against the phases between them, **the first
phase left out** because Bloodlust falls in it. Ours by the same count: 0.385 against 0.545% a second = **0.71**.

| Video | Storm 1 | Storm 2 | Storm 3 | Between, k/s | Storm, k/s | Ratio | Each storm |
|---|---|---|---|---|---|---|---|
| rog | 69 at 1:02, 56 at 1:32 | 26 at 2:32, 12 at 3:02 | | 234 | 204 | **0.87** | 0.83, 0.91 |
| mage | 74 at 0:58, 61 at 1:28 | 33 at 2:28, 19 at 2:58 | | 226 | 207 | **0.92** | 0.91, 0.94 |
| sham | 75 at 0:58, 62 at 1:28 | 33 at 2:28, 19 at 2:58 | | 230 | 211 | **0.92** | 0.91, 0.93 |
| mage2 | 65 at 0:57, 51 at 1:27 | 33 at 2:07, 20 at 2:37 | | 222 | 214 | **0.96** | 1.00, 0.95 |
| sham3h | 69 at 0:58, 55 at 1:30 | 37 at 2:08, 21 at 2:40 | 2 at 3:18, dead 3:22 | 225 | 224 | **0.99** | 0.90, 1.06 |
| ptank | 76 at 0:57, 66 at 1:27 | 48 at 2:11, 36 at 2:41 | 21 at 3:26, 8 at 3:56 | 182 | 178 | **0.98** | 0.86, 1.04, 1.08 |
| ret | 74 at 0:51, 66 at 1:21 | 49 at 2:08, 37 at 2:38 | 22 at 3:19, 10 at 3:49 | 169 | 172 | **1.02** | 0.78, 1.12, 1.17 |
| boom | 76 at 1:14, 66 at 1:44 | 41 at 2:44, 31 at 3:14 | 6 at 4:16, dead 4:36 | 190 | 161 | **0.85** | 0.85, 0.86, 0.82 |
| disc | 78 at 0:41, 69 at 1:11 | 48 at 2:11, 39 at 2:41 | 16 at 3:43, 6 at 4:13 | 170 | 144 | **0.84** | 0.87, 0.75, 0.90 |
| hunt | 78 at 0:58, 69 at 1:28 | 48 at 2:28, 40 at 2:58 | 19 at 3:58, 9 at 4:28 | 167 | 138 | **0.82** | 0.89, 0.72, 0.87 |
| fury | 77 at 1:10, 68 at 1:40 | 46 at 2:40, 37 at 3:10 | 12 at 4:10, 2 at 4:40 | 187 | 142 | **0.76** | 0.78, 0.73, 0.77 |
| demo | 78 at 1:06, 69 at 1:36 | 48 at 2:36, 40 at 3:06 | 17 at 4:06, 8 at 4:36 | 175 | 131 | **0.74** | 0.77, 0.75, 0.73 |
| feral | 78 at 1:08, 71 at 1:38 | 49 at 2:38, 40 at 3:08 | 16 at 4:08, 8 at 4:38 | 176 | 126 | **0.72** | 0.70, 0.74, 0.69 |
| hpal2h | 47 at 0:59, 25 at 1:29 | | | 361 | 231 | **0.64** | |
| ptankI, 25N | 48 at 1:01, 27 at 1:31 | | | 213 | 168 | **0.79** | |

- **Phase 1, 40 s of Bloodlust, then the rest up to the storm:** rog 340k, 206k; mage2 348k, 240k; fury 247k, 178k; speed 486k, 376k; ptankI 271k, 194k.
  sham3h 329k and hunt 237k under Bloodlust, no rest to speak of. speed reaches storm 1 at 18% and dies 17 s into it, rank1 at 7 to 10% and dies within
  seconds.
- **The first 10 s of a storm are the worst:** 0.79 of normal (median of 14), the other 20 s 0.90. That is when the raid shifts and the second soak runs out.
- Storms last 30 s. The first is cast 45 to 47 s after the pull (mage2 49.5, ret 48.4). The next comes 90 s later in 9 raids, 70 to 77 s later in mage2,
  sham3h, ptank and ret.

## 2. Bone Storm: one pile between two opposite soaks

Sheets: `warmane-map-storm-1`, `warmane-map-storm-2` (world grid, entrance up, red dot = recorder), `warmane-map-cast` (3 s before to 9 s after it lands),
`ret-storm2-steps`, `warmane-map-ret-disc`.

| Video | Soak to the middle of the pile, median | Ratio |
|---|---|---|
| sham | 18 yd | 0.92 |
| mage | 19 yd | 0.92 |
| **ret** | 19 yd (18 to 22) | 1.02 |
| rog | 20 yd | 0.87 |
| sham3h | 23 yd | 0.99 |
| boom | 23 yd | 0.85 |
| mage2 | 23 yd | 0.96 |
| hunt | 24 yd | 0.82 |
| ptank | 24 yd | 0.98 |
| demo | 25 yd | 0.74 |
| disc | 27 yd | 0.84 |
| fury | 28 yd | 0.76 |
| feral | 32 yd | 0.72 |

- Near soaks go with a small loss: rank correlation -0.66 over 13 kills. It fits his 23 yd reach and **supports the distance in our storm model** (all in
  reach at 20 yd, half at 24). It doesn't prove the cause: the raids with far soaks also deal less overall, and fury and demo are one guild.
- **Layout.** The pile is 10 to 15 yd across. The main tank stays about where he tanked, about 20 yd from the raid's new place, and is soak one. The second
  tank (death knight or paladin) runs to the other side and is there 4 to 9 s after the storm lands. In fury hunters are soak two (`warmane-map-storm-2`), in
  ret the recorder himself, who is back in the pile between charges. The outside hunters walk into the pile about 2 s after it lands (`warmane-map-cast`).
- **The axis runs along the rim** (left and right seen from the door) in 12 kills, so the Coldflame cross, which lies on the world diagonals, passes the pile
  on both sides (`fury-0255`, `fury-0302`, `boom-0136`). **ret is our case:** tank on the platform's far side, pile on its door edge, soak toward the door
  (`ret-storm2-steps` 2:12 to 2:15, 2:27 to 2:30).
- **He crosses the raid on every charge.** fury's storm 2: over the pile at 2:43, 2:48, 2:55, 3:03, 3:09 (`fury-storm2-steps`). ptankI's camera shows it from
  outside (`ptankI-storm1-steps`, 1:07 to 1:25).
- **The exception is hpal2h:** one tank, no pile, players 10 to 25 yd round him (`hpal2h-0115`). It loses the most, 36%. speed's map is too blurred to read.
- **Nobody walks at the cast:** 0 yd in 9 of 12 inside or soaking recorders, 3 to 4 in sham3h and speed, 11 to 12 in feral's later storms. The shift, one walk
  of 10 to 22 yd away from the main tank, comes in the 3 to 8 s after the storm lands.

**Melee keep hitting him.** The damage meters of guild G show totals for the top six (`warmane-meters`), k a second, damage on spikes included:

| | Storm 1 | Between | Storm 2 | After |
|---|---|---|---|---|
| warrior (rog) | 14.2 | 15.4 | 16.0 | 11.0 |
| warrior (mage) | 13.3 | 17.7 | 16.7 | 15.0 |
| warrior (mage) | 16.0 | 16.0 | 16.0 | 12.9 |
| warrior (sham) | 17.6 | 13.5 | 14.3 | 11.3 |
| warrior (sham) | not listed | 15.5 | 14.8 | 15.9 |
| rogue (sham) | 11.5 | 14.0 | 12.5 | 15.0 |
| death knight (sham) | 13.3 | 13.2 | 11.7 | 11.6 |

- Mean 14.5k in storms, 14.2k outside. Only the best six show, so weak ones are missing. The recorder of rog lands a hit in nearly every second of storm 1
  (`rog-storm1-steps`), fury's too (`fury-storm2-steps`).
- fury, soaks at 28 yd: in storm 1 two rogues fall to about half, the warriors don't (Estimate from rounded rates).
- **They pay for it with steps:** melee recorders walk 42 to 59 yd in a storm to follow him (feral once 78), ranged and healers 16 to 50.

**What it does to the raid's health** (bars of all 25 raid frames, twice a second)

| | rog storm 1 | rog storm 2 | mage storm 1 | mage storm 2 | Between |
|---|---|---|---|---|---|
| Mean health | 88% | 82% | 89% | 87% | 98 to 99% |
| Lowest player, median over time | 66% | 55% | 57% | 56% | 75 to 99% |
| Share of readings at 90% or more | 47% | 32% | 56% | 46% | 93 to 98% |
| Share under 60% | 2% | 9% | 3% | 5% | 0 to 1.5% |
| The same in the first 2.5 s | 0% | 17% | 5% | 4% | |

- Ours in a storm: 87% of readings at 90% or more, lowest bot 81%. **Our storm model puts the lowest bot at 50 to 57% with soaks at 21 yd: these raids live
  there and lose one player in two kills.**
- rog's storm 2 opens with melee at 34 to 59% on the first tick (`rog-raidhealth-storm2`). A death knight Impaled soon after is dead by 2:45 (`rog-0245`), the
  one death in this kill.
- rog heals about 55 to 59k a second in storms and 21 to 28k between (Estimate: the meter's top four plus their 88% share). **The model says 60k for soaks at
  20 yd.**
- Hits on the recorder, few of them legible, so weak evidence: median 4.6k in rog (soaks 20 yd), 2.4k in fury (28 yd).

## 3. Between storms: who stands outside, who walks

- **1 or 2 hunters outside in all 13 heroic raids that can be counted** (`warmane-map-between-1`, `-2`, `-3`, `warmane-map-ret-disc`), on the side away from
  the tank, mostly 26 to 39 yd from the pile, in mage 18 to 25. sham and hpal2h have one, the others two most of the time; mage2 has a priest with them in its
  last phase. Casters and healers stand in the pile. ptank's map is too blurred to count.
- **The lines go to them.** `hunt-0039`, `hunt-0050`, `hunt-lines`: the lines run from him past the recorder, none through the pile.
- The outside hunter moves 13% of the time between storms, 42 yd a minute. Our baits: 17%, 61 to 95 yd a minute.

**The recorder's walk, in yards** (between = from 10 s after a storm to the next cast; a storm = cast, storm and 10 s after it, storms cut short by the kill
left out)

| Recorder | First 15 s | Between, whole kill | Each storm | Of it: cast, storm, after | A minute, whole kill |
|---|---|---|---|---|---|
| mage | 39 | 1 | 19 | 0, 19, 0 | 23 |
| sham | 43 | 0 | 26 | 0, 22, 4 | 27 |
| mage2 | 38 | 30 | 24 | 0, 17, 7 | 36 |
| demo | 52 | 9 | 38 | 0, 24, 13 | 37 |
| boom | 44 | 25 | 37 | 0, 23, 14 | 41 |
| sham3h | 29 | 0 | 55 | 3, 42, 10 | 47 |
| hpal2h | 34 | 8 | 58 | 0, 33, 25 | 60 |
| rog, melee | 36 | 0 | 72 | 0, 46, 27 | 56 |
| fury, melee | 54 | 5 | 65 | 0, 53, 12 | 58 |
| feral, melee | 49 | 6 | 90 | 8, 55, 27 | 69 |
| ptank, soak | 0 | 4 | 90 | 0, 69, 21 | 66 |
| hunt, outside | 41 | 98 | 106 | 0, 75, 31 | 97 |
| **ours, mean bot** | | about 110 with the start | **57** | 9, 28, 20 | 70 |

- **An inside player stands still for the whole phase between storms.** Spikes land in the pile, so nobody walks to one. Ours inside move 8 to 9% of that
  time.
- In a storm casters and healers walk 19 to 58 yd, melee and soaks 65 to 90, our mean bot 57. What differs: ours walk to stand far from him, theirs to stay on
  him.

## 4. The five seconds after a storm

- **He is hit from the first second.** Health lost in the first 5 s: 0.89 of the normal rate (median of 14, 0.80 to 1.08), so about half a second lost a
  storm. `warmane-after-storm` (rog, mage, mage2, fury, boom, ptank, from 1 s before the end to 8 s after): he stands over the raid or beside it within 0 to 5
  s. In ptank he comes straight onto the paladin, who simply keeps him.
- **Where he is fought next, three habits:** (a) rog, mage, sham: about where the storm ended, the raid moves 0 to 9 yd, and the fight drifts along the rim.
  (b) mage2, sham3h, ptank, feral: tank and raid change sides at each storm, 13 to 24 yd. (c) fury, boom, hunt, demo: back to the old place, about 16 yd.
- No raid takes him back over a long way. Ours has to: he ends a storm 45 yd off his spot and is back within 8 yd after 5.2 s.

## 5. The rest, briefly

- **Pull.** Health lost against the rate of seconds 15 to 45: 0.29 in the first 5 s, 0.96 in the next 5 (medians). Ours 0.21 and 0.63, about 2 s. The videos
  don't show why ours start slower.
- **Bloodlust** 2.5 to 10.5 s after the pull, median 4.5 (7 raids), over before the first storm lands in 6 of 7, in sham3h a second into it. Ours at 8.7 to 22
  s, median 12.
- **Spikes,** from sham3h's kill messages: 2.5 to 6.7 s between storms (median 4.1), 3.8 to 5.3 s in storms (4.4), worst 7.9. Ours inside live 1.7 s: nothing
  to learn. Spike health 113.4k, as ours (demo).
- **Raid cooldowns.** sham3h casts Divine Sacrifice **at the cast of each of its three storms**, 1 to 2 s before it lands, two paladins in turn (0:56, 2:06,
  3:16 in its chat). sham and ptankI cast it about 1 and 3 s after storm 1 landed (0:59, 1:04).
- **Deaths:** one in rog, none seen in mage and sham. The others were not counted.

## What would change ours

Ranked by worth. Seconds are Estimates on our 192 s.

1. **Soaks at about 20 yd, the raid staying together between them.** The gap is distance: with soaks at 25 to 33 yd these raids lose nearly as much as we do.
   - *Worth:* a ratio of 0.87 to 0.95 instead of 0.71 is 10 to 14 s, near the model's 15.
   - *Walking:* **less,** by the model 2,000 of 5,600 yd a pull, if the raid stays put and only the soaks walk. The videos' shift of 10 to 22 yd and their
     melee's chase would eat most of that, so don't copy those.
   - *Which angles:* the videos all use two opposite soaks and are hit on every charge. The model's 180/70/290 at 21 yd spares the pile the crossing. **No
     video shows it, so only a test can tell.** ret shows that 180/0 works on our axis, at the price of a crossing each charge.
   - *Against:* health in storms falls to the level of the table in section 2; heroic patches live 8 s and our bots dodge within 5 yd, so the cross must miss
     the pile; 24 yd is already too far, so the anchors leave little slack.
2. **Cover the first tick.** It lands with the whole raid within 10 yd of him and is the lowest point of rog's storm 2. sham3h has Divine Sacrifice up before
   every landing, our rotation starts at the second tick.
   - *Worth:* no time, it is what makes 1 safe. *Walking:* **none.**
   - *Against:* one cover fewer for the later windows. Divine Sacrifice has 2 min, storms come every 90 s: every storm needs two paladins, as in sham3h.
3. **Two hunters as baits, not eight.** All 13 countable raids; our boss doc says one bait is all the core needs.
   - *Worth:* 2 to 3 s: six ranged dealers stop dodging, and their spikes live 1.7 s instead of 5.3.
   - *Walking:* **less,** about 500 yd a pull. Warlocks also stop falling through the floor (5 of 28 falls).
   - *Against:* both hunters spiked by one cast, about 1% of casts, sends a line at a random player: it starts 10 yd out and misses the pile, but may cross
     the tanks. The guides behind our eight ask for 6 to 8.
4. **After a storm fight him near where it leaves him, and lay the bait places from the tank spot, not from where he stands.** With 1 he ends about 21 yd off
   instead of 45, so the pile needn't leave.
   - *Worth:* about 1 s, and the falls, which cause 5 of our 6 Impaled deaths. *Walking:* **less,** most of the 1,009 yd after storms (already counted in 1).
   - *Against:* changing sides like mage2 or feral needs places on both sides of the floor. Not worth scripting: keep one spot.
5. **Find out why our inside bots move at all between storms.** Ten inside recorders: 0 to 30 yd a kill. Ours move 8 to 9% of the time, about 1,000 yd a pull
   (Estimate).
   - *Worth:* hardly any time. *Walking:* **less,** up to 1,000 yd. *Against:* part of it is needed (dodges, spikes on their arc round him). Read from the
     traces who walks and what for first.
6. **Heroism at about 5 s instead of 12.** Six of seven raids have it over before storm 1; ours runs 1 to 11 s into it in the later half of the pulls.
   - *Worth:* under 1 s, less still once 1 is built. *Walking:* **none.** *Against:* it waits for the main tank to stand on its spot; ungated it once went out
     with the tank 10 to 31 yd off.

**Not for us:** three or four healers (roster), the one-storm kills (gear), melee running after him in a storm (walking, not needed at 21 yd), changing sides
at each storm.

## What the videos can't show

- A layout with three soaks at about 20 yd. Nobody plays it.
- Where his centre is to better than about 5 yd, so whether each melee is in reach at a given second. The meters stand in for it, in one guild only.
- How many of the pile a charge or the cross hits, and by how much.
- The raid's health in the other raids, and who died there and why.
- Why their pulls start faster than ours.

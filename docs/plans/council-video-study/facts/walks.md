# Walks: which ones our bots do not need, and what they cost

## TLDR

1. **Ranged and healers need 9 to 28% of their own walking, melee about 80%, tanks under 20%.** A pull (4:10) holds 7,390 yd of own walking, 4,560 of it not
   needed, 3,710 of that by ranged and healers. Another 2,150 yd are throws, 1,500 of them by Kinetic Bombs.
2. **Build: no stack at all. Everybody stays where he stands, and spreads at Valanar's cast only if he shares.** Replay C: ranged and healers walk 1,560 yd a
   pull, not 4,470, and the ranged win about 24 s of their damage (Estimate); fewer shared vortex and Flames hits, Inferno balls about as today. Both stacks
   at node 13 with the same spread: 2,990 yd, 21 s. Today's code with three small changes: 1,230 yd less, 12 s. Stacks are the user's call.
3. **A Shock Vortex moves the whole stack for nothing.** It lands exactly 13.0 yd off its target and hits to 12, but we give up a node within 14.25 yd: 121 of
   214 vortices moved about 14 bots each. Bots standing 12.5 to 14.0 yd off one were never hit (791 looks).
4. **Keleseth's stack is laid out for a spot where he is not.** At 25H he fights a median 23 yd from his planned place. Node 13 has each empowered prince in
   reach 97% of the time; today's Keleseth stack has him 78%. Holding him 18 to 25 yd off both others fails in replay C: his holder leaves for nuclei and he
   follows.
5. **Walking is 27% of all damage taken** (Shadow Prison, 1.7M a pull after absorbs) and so of what healers heal; 59% of it comes from own steps not needed.
6. **Own walking costs 39 s of the raid's damage a pull, the part not needed 23 s** (Estimate). A second walked costs a ranged bot 1.0 s of its damage, melee
   0.9.

## How judged

- The 30 valid 25H pulls of window 199 (`631_1227` to `631_1256`, 28 kills, mean 4:10 with the wipes, 3:59 without): 15,736 walks. Method as in the
  [Putricide sheet](../../putricide-video-study/facts/walks.md): a walk is a run of steps under one order, 0.7 yd or more; throws and charges apart.
- **Needed** if, standing still from its start, the bot would within 8 s have been hit by a vortex or by Flames, or have cost or taken more Empowered Shock
  Vortex hits than it did (12 yd round each player within 30 yd of Valanar), or put its own ball on more people; or been out of reach of its target for longer
  than the walk took, beginning within 3 s. Nucleus and bomb walks: needed if one was taken that was out of reach, or no other shooter had it.
- **Extra**: yards beyond the shortest walk that would have done. **Early**: the need came later than that. **Not**: no need, or no better off after it.
- Reach used, middle to middle: ranged 33.5 yd (hunters 38.5), heals 38.5, melee 5.6. Ranged did cast at Valanar from 30.5 to 33.25 yd 451 times.
- Hand check: 15 walks of different kinds in six traces against the raw rows (1235, 1238, 1242, 1246, 1251, 1253). 14 agreed. One is a matter of 0.5 yd: 1242
  3:05.7, Taldaram 34 yd off as the bot left for the stack, called early. Two faults found while building it are fixed: ways back that ended still out of
  reach counted as extra, and two bombs landing together counted twice.

## Needed against not needed

Yards a minute per bot. "Not needed" is extra + not + early, as a share of own walks. V, K, T: Valanar, Keleseth, Taldaram empowered (99, 70 and 81 s a pull).

| Phase | Role | All | Thrown | Own walks | Needed | Extra | Not | Early | **Not needed** | Seconds a minute: needed / not / thrown |
|---|---|---|---|---|---|---|---|---|---|---|
| V | ranged | 101 | 18 | 83 | 12 | 14 | 30 | 27 | **86%** | 1.7 / 10.6 / 0.8 |
| | healers | 60 | 15 | 45 | 13 | 10 | 13 | 9 | **72%** | 1.9 / 4.9 / 0.7 |
| | melee | 140 | 44 | 94 | 75 | 12 | 5 | 1 | **19%** | 10.6 / 2.7 / 2.0 |
| K | ranged | 93 | 17 | 76 | 16 | 20 | 34 | 6 | **79%** | 2.3 / 9.1 / 0.7 |
| | healers | 108 | 18 | 90 | 8 | 14 | 54 | 14 | **91%** | 1.2 / 12.5 / 0.7 |
| | melee | 106 | 14 | 86 | 71 | 10 | 5 | 0 | **17%** | 10.2 / 2.3 / 0.5 |
| T | ranged | 100 | 21 | 79 | 16 | 22 | 35 | 6 | **79%** | 2.4 / 9.5 / 0.8 |
| | healers | 111 | 23 | 88 | 9 | 18 | 51 | 10 | **90%** | 1.4 / 12.0 / 0.9 |
| | melee | 77 | 20 | 54 | 45 | 6 | 3 | 0 | **17%** | 6.4 / 1.5 / 0.8 |
| V / K / T | tanks | 75 / 59 / 60 | 25 / 28 / 26 | 46 / 31 / 33 | 7 / 6 / 5 | | | | **84 / 81 / 84%** | 1.1 / 5.5, 0.8 / 3.7, 0.8 / 4.1 |
| V / K / T | Keleseth's stand-in | 82 / 176 / 106 | 20 / 18 / 19 | 62 / 159 / 86 | 41 / 88 / 41 | | | | **34 / 45 / 52%** | 6.2 / 3.7, 13.3 / 11.6, 6.2 / 7.4 |

## By the rule that ordered it

Per pull, summed over the bots, ranked by yards not needed. "Prison" is the Shadow Prison damage ticking during these walks, "idle" the seconds of them
without a cast or global cooldown (melee: out of reach of the empowered prince). Files are in `src/Ai/Raid/ICC/BloodPrinces/`.

| # | Walk | Walks | Yards | Needed | **Not needed** | Seconds | Idle | Prison | Decided at |
|---|---|---|---|---|---|---|---|---|---|
| 1 | Ranged, healers: to the stack as Keleseth or Taldaram is empowered | 51 | 1,288 | 13% | **1,125** | 193 | 158 | 364k | `StackNode` `Jobs/BloodPrincesStands.cpp:115`, dealt :530; stacks `Jobs/BloodPrincesCommon.h:69` |
| 2 | ... the stack moves off a Shock Vortex | 44 | 634 | 9% | **576** | 98 | 69 | 157k | `NodeUsable` `BloodPrincesStands.cpp:106` with `VORTEX_CLEAR` `BloodPrincesCommon.h:106` |
| 3 | ... from the stack to the spread as Valanar is empowered | 15 | 365 | 7% | **338** | 54 | 41 | 136k | ranged deal `BloodPrincesStands.cpp:562`; healers :138, out of his zone by :50 |
| 4 | ... back to the node after a throw | 16 | 458 | 32% | **313** | 67 | 52 | 198k | `HoldStand` :399, 2.5 yd off is enough (`BloodPrincesCommon.h:96`) |
| 5 | Ranged, Valanar: node taken by another ranged bot | 15 | 316 | 9% | **286** | 46 | 35 | 147k | :568, one pass in guid order |
| 6 | Ranged, Valanar: node lost because he moved | 17 | 302 | 14% | **261** | 45 | 33 | 131k | he himself is the anchor: `State/BloodPrincesTick.cpp:114`; 18 / 31 yd to keep |
| 7 | Stack: other new node, mostly back once a vortex ends | 14 | 243 | 10% | **218** | 37 | 25 | 71k | as row 2 |
| 8 | Ranged: spread at the pull | 15 | 214 | 0% | **213** | 31 | 28 | 47k | as row 6; nodes dealt with him 15 yd off his spot |
| 9 | Ball victims, and stepping clear with a ball | 19 | 241 | 28% | **173** | 38 | 24 | 97k | `GetBpcBallWalk` `Jobs/BloodPrincesFlames.cpp:217` |
| 10 | Tanks: back to the spot after a throw | 6 | 193 | 24% | **148** | 27 | 20 | 72k | `UpdateStand` `BloodPrincesStands.cpp:762` |
| 11 | Melee: round a vortex back to the prince | 28 | 530 | 75% | **132** | 76 | 67 | 153k | `RejoinSpot` `Jobs/BloodPrincesVortex.cpp:194` |
| 12 | Melee: scatter for Empowered Shock Vortex | 25 | 295 | 61% | **116** | 42 | 29 | 76k | `UpdateScatter` `BloodPrincesStands.cpp:601` |
| 13 | Ranged, healers: back to the node after a ball, bomb or drift | 15 | 149 | 30% | **104** | 24 | 16 | 53k | as row 4 |
| 14 | Melee: to the prince (new one 535 yd, he moved 328, after a throw 227, pull 156, rest 34) | 92 | 1,280 | 94% | **80** | 184 | 157 | 309k | generic reach melee |
| 15 | Stand-in: to a Dark Nucleus | 16 | 258 | 74% | **68** | 41 | 37 | 151k | `GetBpcNucleusWalk` `Jobs/BloodPrincesNuclei.cpp:204` |
| 16 | Tanks: first way to the spot | 2 | 55 | 0% | **55** | 8 | 5 | 15k | as row 10 |
| 17 | Shooters: to a bomb, to a shot at one | 18 | 130 | 64% | **47** | 19 | 10 | 53k | `BombApproach` `Jobs/BloodPrincesBombs.cpp:261` |
| 18 | Ranged, healers: scatter for Empowered Shock Vortex | 3 | 48 | 40% | **29** | 7 | 5 | 19k | as row 12 |
| | Thrown: bombs / Empowered Shock Vortex / vortex | 40 / 19 / 4 | 1,502 / 460 / 136 | | | 60 / 23 / 6 | 37 / 20 / 4 | 122k / 58k / 19k | 3.0 landings a pull, 2.3 a kill |

Soak walks do not show: 5 in 30 pulls.

## The walks looked at

**The stack and Shock Vortex (rows 2, 7).** In Keleseth's and Taldaram's phases the 15 ranged and healers share one node.

- A vortex lands 13.0 yd off its target (169 standing targets, 13.0 from the 5th to the 95th percentile). If the target stands in the stack, the vortex is
  13.0 yd off the node, under our 14.25: 1227 1:08.7, 1227 1:48.9, 1228 3:26.6, 1230 1:09.8. The whole stack goes 13.5 yd or more to the next node.
- 4.0 vortices a pull do that. At 2.9 of them the node was 12 to 14.25 yd off, at 0.5 under 12. Of the 55 bots moved a pull, 6 stood within 12 yd of the vortex.
- Hit range: 791 looks of 1.6 s at bots standing 12.5 to 14.0 yd off a live vortex, no hit; the farthest hit on a standing bot 11.8 yd.
- A node 13.0 yd off with 0.75 yd of slack for parking is still 12.25 yd off. So 12.75 yd would do for nodes. (Walks round a vortex use the same constant and
  can keep it.)

**Where the stacks are (row 1).**

- Keleseth's stack, node 21, is meant for a tank on (4655, 2789.5). At 25H a stand-in holds him and "stays where its last grab left it" (the user's call, boss
  doc). So he stands round (4648, 2776), 23 yd (median) from the place planned for him, his owner within 3 yd of the tank spot 7% of the time.
- A vortex then moves the stack on: 26% of Keleseth's phase it stands at node 15, 27 yd from the planned spot and often out of his reach. 1238 1:20 to 1:25:
  at least 11 bots at node 15, Keleseth 43 yd away. For 40% of Taldaram's phase the stack is at nodes 8, 12 or 14 instead of 13; node 12 is 36 yd from his
  spot.
- Ranged out of reach of the empowered prince: V 7%, K 26%, T 17% of the time. Standing on their node, not walking: 80 s a pull in K, 40 s in T, and in reach
  from node 13 in 80 and 40 of those seconds.

| Place, prince in reach (33.25 yd) of it, as recorded | V | K | T | Owner within 38.5 yd (V / K / T) | Bots stood there |
|---|---|---|---|---|---|
| **Node 13 (4655.00, 2762.50)**, Taldaram's stack today | 97% | 97% | 97% | 98 / 93 / 98% | 516 bot-seconds a pull |
| Node 21 (4666.69, 2782.75), Keleseth's stack today | 98% | 78% | 7% | 98 / 79 / 94% | yes |
| Node 14 (4666.69, 2769.25), best of the others | 99% | 83% | 97% | 99 / 83 / 98% | yes |
| (4647, 2763), 31 yd off Valanar's spot, **Estimate** | 83% | 96% | 64% | 95 / 95 / 95% | 1 bot-second a pull |

**The spread in Valanar's phase (rows 3, 5, 6, 8).**

- The ranged give up 58 nodes a pull in it and get 4.5 new ones a minute each. A node given up had been held a median 1.0 s (90th percentile 7.3 s).
- **22 of the 58 lose the node to a ranged bot dealt before it, 2 to one dealt later.** The deal goes through the ranged once, in guid order; a bot early in
  the list that needs a new node may take the one a later bot stands on. The healers' deal has two passes (keep first, then new ones) and does not do this.
  Example 1246 2:42.0: a bot casting at 30 yd, nobody it would hurt, goes 36 yd.
- 16 are "too far from him", 12 "too near". At the pull he is 15 yd off his spot and gets there after about 6 s, while the nodes are measured from where he
  is. A ranged bot gets a median 4 nodes in the first 15 s (up to 9) and walks 480 yd with the others of its kind, all of it before the first cast at 0:18.
  1238 0:00 to 0:09: one bot is given nodes 47, none, 46, none, 43 and crosses the room for 60 yd.
- What needs these yards is the cast: it starts 17.5 s into his first phase and a median 12.5 s into later ones (earliest 6.2), and once more 30 s after that.

**Changes of prince.** Healers walk most then: 38 and 29 of their 90 and 88 yd a minute in K and T. Half of that in K and 70% in T has no need at all behind it.

**Balls.** The Inferno victim is a healer in 90 of 108 explosions. 120 Inferno balls took a median 126 Flare hits against the 25 they need; 4 of 108 went off
with stacks (1232 3:07.7, 1233 6:17.5 and 6:32.5, 1244 4:27.5). Without the ranged's and healers' hits 12 balls would have had fewer than 25, against 9 today.

**Melee.** Their yards are mostly right. What sends them is Keleseth's place (33 yd from Valanar, 41 from Taldaram; the other two stand 13.5 apart), throws,
and bombs that land.

## What walking costs

**Shadow Prison**, a pull: 1,109 ticks, 2.66M raw, 1.73M that got through and 0.38M absorbed. All damage taken is 6.54M, so it is **27%** of it, and as much
of the 6.39M the healers heal that counts.

| | Ranged | Healers | Melee | Stand-in | Tanks |
|---|---|---|---|---|---|
| Share of its own damage taken | 46% | 43% | 48% | 21% | 2% |

- By what moved the bot: own walks 92% (not needed 59%, needed 33%), throws 8%. Ranged's and healers' walks that were not needed alone: 1.22M raw, 46% of all
  of it.
- 62% of the ticks come at 1 to 4 stacks with 38% of the damage, 11% at 9 or more with 24%. The highest count in a pull is a median 25, at most 53.
- Of 102 deaths it was the last hit in 7 and a quarter or more of the last 10 s in 19.

**Damage lost.** Same regression as in the Putricide sheet: 10 s windows of the same bot in the same phase (standard error 0.03 to 0.08, melee in K 0.12).

| | V | K | T | All |
|---|---|---|---|---|
| A second walked, ranged: seconds of its damage | 1.06 | 0.83 | 0.77 | 1.00 |
| ... melee | 0.94 | 0.24 | 1.00 | 0.92 |
| Casting or in cooldown, ranged: standing / walking | 95 / 25% | 78 / 22% | 96 / 29% | |
| In reach of the empowered prince, melee: standing / walking | 72 / 18% | 59 / 14% | 87 / 14% | |
| Damage a second, ranged / melee | 11.9k / 10.4k | 7.9k / 7.2k | 10.7k / 11.5k | |

- All own walking: 21% of a ranged bot's damage and 18% of a melee bot's. For the raid 39 s of damage a pull, 23 s of it on yards not needed: Valanar's spread
  (rows 3, 5, 6, 8) 10 s, to the stacks 4 s, stack off vortices 3 s (Estimate).
  `ours.md` finds 30 s by another count, at the raid's steady 256k a second instead of the mean 173k used here: 7.7M damage against 6.7M.
- Healers: a second walked costs 0.3 s of their raw healing and nothing measurable of the healing that counts. Their gain is the Shadow Prison not taken.

## Replay

Three replays: A for the first idea, which needs new places, B for the second, which needs new rules, C for the best version of both.

**A. The code's own node orders, played through with one rule changed** (deal every 250 ms, 7 yd/s, rest at 6 stacks, everybody else and all throws as
recorded). It hits play closely: 3,931 yd a pull against 3,939, 4.4 / 3.2 / 3.2 new nodes a minute against 4.5 / 3.0 / 3.2. Walks to nodes only, ranged and
healers.

| Change | Yards a pull | Ranged, V / K / T a minute | Healers | Ranged out of reach | Shared vortex hits a cast, them / others | Flames hits a pull |
|---|---|---|---|---|---|---|
| None (control) | 3,931 | 74 / 74 / 74 | 29 / 79 / 71 | 11 / 20 / 15% | 4.4 / 7.4 | 39 |
| 1. Node limit round a vortex 12.75 yd, not 14.25 | 3,430 | 75 / 55 / 63 | 28 / 61 / 60 | 10 / 19 / 11% | 4.0 / 7.4 | 37 |
| 2. One stack at node 13 for K and T | 3,222 | 74 / 49 / 64 | 26 / 41 / 58 | 11 / 11 / 14% | 4.2 / 7.4 | 40 |
| 3a. Ranged keep first, then deal | 3,896 | 72 / 73 / 74 | 29 / 79 / 71 | 11 / 20 / 15% | 4.7 / 7.5 | 39 |
| 3b. ... and measured from his spot, not from him | 3,767 | 63 / 75 / 74 | 29 / 79 / 71 | 8 / 20 / 14% | 4.3 / 7.6 | 39 |
| **1 + 2 + 3b** | **2,705** | **63 / 45 / 49** | **25 / 37 / 43** | **7 / 9 / 9%** | 3.8 / 7.2 | 38 |
| No stacks: the spread deal in all phases, places kept while they reach | 3,236 | 74 / 80 / 69 | 15 / 23 / 30 | 12 / 29 / 15% | 3.9 / 7.4 | 12 |
| ... with 1 and 3b | 2,637 | 59 / 65 / 54 | 16 / 19 / 28 | 9 / 26 / 11% | 3.6 / 7.4 | 14 |
| Node 13 in all three phases, today's scatter at the cast | 2,540 | 67 / 28 / 30 | 65 / 24 / 31 | 13 / 6 / 10% | **15.2 / 9.2** | 57 |

New nodes for a ranged bot in V fall from 4.4 to 1.6 a minute with 3b. Shadow Prison on ranged and healers falls by 29% with 1 + 2 + 3b. Vortex hits in K and
T rise from about 1 to 3 a pull with 1 alone and stay at 1 with 1 + 2 + 3b.

**B. Everybody stands until something it could know of forces it**: a vortex near its end of 4.5 s, 1 s out of reach, a ball on it, a bomb nobody else
reaches, the cast (seen 0.3 s in, places picked with everyone's position known). Melee follow one simple rule in all rows, so read them only against each
other. This replay walks 15 to 35% more than play when given today's orders, so savings are on the low side.

| Idea, own yards a minute V / K / T | Ranged | Healers | Melee | Shared hits a cast: ranged and healers / melee / owners | Ranged out of reach |
|---|---|---|---|---|---|
| As played | 83 / 76 / 79 | 41 / 93 / 90 | 96 / 90 / 59 | 4.3 / 6.1 / 1.4 | 7 / 26 / 17% |
| Today's orders in this replay | 112 / 96 / 107 | 52 / 108 / 116 | 104 / 105 / 61 | 2.4 / 6.4 / 1.9 | 5 / 24 / 14% |
| Stand where you are, spread at the cast only if shared | **30 / 20 / 29** | **28 / 32 / 32** | 104 / 98 / 55 | 1.2 / 4.6 / 1.2 | 9 / 7 / 11% |
| Stacks as today, no spread before the cast | 28 / 45 / 57 | 25 / 67 / 68 | 103 / 103 / 56 | 1.2 / 4.2 / 1.2 | 8 / 4 / 10% |
| Node 13 all fight, spread at the cast | 53 / 28 / 40 | 55 / 29 / 48 | 104 / 101 / 60 | 1.3 / 5.4 / 1.6 | 6 / 5 / 8% |
| One place 30.5 to 34 yd off Valanar | 77 / 31 / 41 | 69 / 32 / 46 | 105 / 100 / 58 | 1.1 / 3.3 / 1.0 | 11 / 4 / 10% |
| "Stand where you are", Keleseth's track moved to a median 7 yd from Valanar's spot | 29 / 25 / 25 | 26 / 44 / 31 | **95 / 81 / 40** | 2.1 / 5.4 / 1.7 | 9 / 10 / 9% |

**Verdict on the three ideas**

1. **One place that reaches every prince: yes for Keleseth and Taldaram (node 13), no for Valanar.** It saves 710 yd a pull alone and halves the time out of
   Keleseth's reach. In Valanar's phase 15 bots on one node cost 11 more shared hits a cast with today's scatter. With a better one (replay B) they walk 53 yd
   a minute there, against 30 for those who just stay where they are, since all go back to node 13 after each cast. No stack at all does better still: replay C.
2. **Spread only at the cast and only for those who share: the biggest saving, about 900 yd a pull**, all in Valanar's phase, with no more hits than today if
   the places are dealt with everyone's position known. 4 s are enough for the ways (7 yd/s). It needs that new deal: today's, bot by bot to free nodes, gives
   15 shared hits a cast.
3. **Princes closer together: 370 yd of melee a pull, at a price.** With Keleseth's track moved to 7 yd from Valanar, his owner and the melee on him come into
   the Empowered Shock Vortex (0.9 more shared hits a cast on ranged and healers, 0.8 on melee) and more under bombs (0.64 against 0.38 a minute in his
   phase). He was within 4 yd of that place for 22 s of 125 minutes: **Estimate**. Places 18 to 25 yd off both are in replay C.

**C. Own place all fight, against keeping the stacks.** Replay B with floor vortices clear from 12.75 yd, balls that fly to where the replay has their victim
and count their Flare hits on the way, today's soak rule, and a stand-in who walks for nuclei with Keleseth following him. "Own place" is where a bot stands:
it leaves for a vortex, a ball, a bomb, reach or a shared cast, and stays where that ends. One random run each, so 0.3 hits or 3 balls between two rows mean
nothing.

| Variant, own yards a minute V / K / T | Ranged | Healers | Melee | Stand-in | Ranged out of reach | Two healers in reach of the owner of V / T / K | Shared hits a cast: ranged and healers / melee / owners | Flames hits a pull | Inferno balls left with stacks | Yards a pull, ranged and healers | Saved against play: yards, seconds |
|---|---|---|---|---|---|---|---|---|---|---|---|
| As played | 83 / 76 / 79 | 41 / 93 / 90 | 96 / 90 / 59 | 62 / 159 / 86 | 7 / 26 / 17% | 95 / 93 / 90% | 4.3 / 6.1 / 1.4 | 50 | 3 of 106 | 4,470 | |
| Today's orders in this replay | 112 / 96 / 106 | 49 / 104 / 108 | 103 / 105 / 61 | as played | 5 / 24 / 14% | 95 / 92 / 88% | 2.5 / 6.9 / 1.9 | 51 | 3 of 105 | 5,680 | |
| **1. Own place, Keleseth as recorded** | **30 / 19 / 28** | **26 / 28 / 30** | 104 / 98 / 55 | as played | 9 / 7 / 10% | 89 / 89 / 91% | **1.0** / 4.6 / 1.2 | **14** | 5 of 99 | **1,560** | **2,910, 24 s** |
| 1b. ... with the replay's stand-in | 29 / 22 / 29 | 25 / 21 / 32 | 105 / 89 / 57 | 82 / 156 / 77 | 9 / 8 / 11% | 89 / 88 / 94% | 1.3 / 4.6 / 1.3 | 17 | 8 of 101 | 1,560 | 2,910, 24 s |
| 1c. ... but back to a fixed place from over 5 yd | 43 / 51 / 41 | 40 / 47 / 39 | 104 / 102 / 60 | as played | 9 / 5 / 10% | 90 / 94 / 91% | 1.6 / 4.0 / 1.3 | 11 | 3 of 103 | 2,530 | 1,940, 20 s |
| 2a. As 1b, Keleseth to the foot's middle (4655, 2756) | 31 / 19 / 29 | 27 / 22 / 33 | 102 / 101 / 53 | 110 / 172 / 100 | 9 / 6 / 11% | 89 / 88 / 95% | 1.5 / 4.5 / 1.6 | 18 | 6 of 102 | 1,580 | 2,890, 24 s |
| 2b. ... the foot's left (4660, 2766) | 30 / 20 / 30 | 26 / 22 / 32 | 105 / 93 / 57 | 101 / 159 / 96 | 9 / 7 / 11% | 89 / 88 / 95% | 1.3 / 4.8 / 1.6 | 17 | 5 of 103 | 1,560 | 2,910, 24 s |
| 2c. ... the left end of the stairs (4666, 2778) | 30 / 20 / 29 | 26 / 23 / 31 | 106 / 95 / 57 | 104 / 172 / 93 | 9 / 6 / 11% | 90 / 89 / 88% | 1.0 / 4.1 / 1.4 | 15 | 5 of 97 | 1,570 | 2,900, 24 s |
| **3. Stacks at node 13 in K and T, own place in V** | 33 / 57 / 67 | 28 / 64 / 75 | 102 / 101 / 60 | as played | 9 / 4 / 9% | 94 / 88 / 92% | 2.9 / 4.9 / 1.2 | 44 | 4 of 104 | 2,990 | 1,480, 21 s |
| 4. As 1, spread as V starts | 32 / 20 / 28 | 28 / 26 / 30 | 103 / 100 / 55 | as played | 9 / 7 / 11% | 90 / 90 / 92% | 0.9 / 4.6 / 1.3 | 15 | 6 of 101 | 1,590 | 2,870, 24 s |
| 4b. As 3, spread as V starts | 36 / 59 / 67 | 30 / 64 / 76 | 102 / 101 / 60 | as played | 9 / 4 / 9% | 94 / 88 / 92% | 1.5 / 4.5 / 1.2 | 44 | 5 of 105 | 3,090 | 1,380, 21 s |

"Left with stacks" is under 25 Flare hits. How far to trust it: the stand-in walks 82 / 156 / 77 yd a minute against 62 / 159 / 86 recorded, Keleseth stands
at (4643, 2771) against (4648, 2776), an Inferno ball gets a median 125 Flare hits against 126. Melee follow a simple rule: compare them with "today's
orders", not with play. Seconds are ranged only: about 17 (variant 3: 11) from not walking and 8 (10) from standing in reach; against "today's orders" the
sums are 26 and 23.

- **Own place holds up.** Over variant 3 it saves 1,430 yd a pull, nearly all in K and T. Shadow Prison on ranged and healers is 0.7M raw a pull
  against 2.1M in play; with the stacks it stays at 2.2M (Estimate, high where the replay walks too much). Each owner has two healers in reach 94 to 95% of
  his own phase.
- **After a throw, do not walk back** (1c): going back to one's place costs 970 of the 2,910 yd.
- **Inferno does not need the stack.** 5 of 99 balls keep stacks against 4 of 104 with the stacks and 3 of 106 as played. They are short chases, mostly 2 to 4
  s, and partly the same balls in all versions (1233 6:17, 1244 4:28). Left out: 1 to 8 balls a row whose victim the replay had within 10 yd of Taldaram,
  where the game marks nobody.
- **Bombs:** at 12% of the recorded shots no ranged bot was in reach, 30% with the stacks, 6% as played.
- **Late start** (1.3 s into the cast instead of 0.3): own place 0.9 shared hits, stacks 3.2; melee 7.3 and 7.8. **Spreading as V starts** halves the hits of
  the stacks and does nothing for own place, whose people are spread already. Not needed with 1, worth it with 3.
- **A near Keleseth: the foot's middle is the best of the three and still not worth it.** He is 18 to 25 yd from both others in 11% of the pull there (5 and
  2% at the other two, 3% as recorded), a median 30 yd from Valanar and 35 from Taldaram in his phase. Nuclei appear 35 to 60 yd off him, his holder goes for
  them and he follows. It saves the melee nothing and costs the stand-in 60 to 90 yd a pull. Bots walked over all three places in all 30 pulls but stood on
  none, Keleseth was within 2 yd of them 0.5 to 1.6 s a pull: **Estimate**.
- **What does shorten the melee's way is the holder standing still**: no nucleus more than 12 yd of walking away while Keleseth is empowered, wherever he is
  held, saves 230 yd of melee and 115 of the stand-in a pull. Price: under 3 nuclei for 28% of his phase, not 11%.

**I would build 1.** Variant 3 is the version to take if the stacks have to stay; it needs the same new deal at the cast. It failed if, over 30 pulls:

| Look at | Today | Failed if |
|---|---|---|
| Inferno balls going off with stacks | 4 of 108 | more than 1 in 10 |
| Shared hits a cast on ranged and healers | 4.3 | over 2.5 |
| ... on everybody, first cast of the second Valanar phase (`ours.md`) | 15 | not under 12 |
| Ranged out of reach of the empowered prince, V / K / T | 7 / 26 / 17% | over 12% in any |
| An owner with fewer than two healers in reach, his own phase | 4 to 15% | over 10% |
| Bombs landing a pull | 3.0 | over 3.5 |
| Own yards of ranged and healers a pull | 4,470 | over 2,500 |

The limits are my choice, a little above what the replay shows.

## Ranked: what to change

Worth in seconds of a pull, **Estimate**: ranged seconds saved at the prices above, over the raid's mean 173k damage a second. Healers' walking and the damage
of Shadow Prison are not in it. **Row 1 takes the place of rows 2, 4 and 5**, with row 3's limit inside it. Rows 2 to 5 are the way that keeps the stacks: 2
to 4 together about 12 s, with 5 about 21 s.

| # | Change | Yards a pull | Worth | What it risks |
|---|---|---|---|---|
| 1 | **No stack: stay where you stand, all fight.** Spread at the cast only if shared, with a deal over all; no way back after a throw: `StackNode` `BloodPrincesStands.cpp:115`, `HoldStand` :399, ranged deal :562, `UpdateScatter` :601 | 2,910 | 24 s | Against the user's call to stack by the sheet, so ask first. Over the whole pull Valanar's and Taldaram's owners have two healers in reach 4 to 6 points less often; late or cut casts in the 4 s. The largest build |
| 2 | Keleseth's stack at node 13: `ICC_BPC_KELESETH_STACK` `BloodPrincesCommon.h:69` | 710 | 9 s, 7 of them from standing in reach | Keeps the stack and only moves it. Node 13 is 23 yd from Valanar, not empowered then |
| 3 | Nodes count as clear from 12.75 yd off a vortex: `NodeUsable` `BloodPrincesStands.cpp:106` | 500 | 2 s | About two more vortex hits a pull (12k and a throw of 42 yd) if done without row 2 |
| 4 | Ranged keep their node before anyone is dealt a new one, and nodes are measured from his tank spot while he is near it: :562, `BloodPrincesTick.cpp:114` | 165 | 2 s | None seen; a prince held far off his spot needs the old anchor |
| 5 | No spread before the cast in Valanar's phase, then only those who share, with a deal over all: :562, `UpdateScatter` :601 | about 900 | 8 s | As row 1 in the 4 s, and worse if late: 3.2 shared hits a cast. Spread as V starts instead: 1.5 hits for 100 yd more |
| 6 | The stand-in walks at most 12 yd for a nucleus while Keleseth is empowered: `GetBpcNucleusWalk` `Jobs/BloodPrincesNuclei.cpp:204` | 230 of melee, 115 of his own | under 1 s | Fewer nuclei against the lances. Only after a look at his deaths there |

Not on the list because they are needed: melee to a new prince (3% not needed), melee back after a throw (5%), the stand-in's nuclei (26%).

## Not settled

- The price of a second walked is a correlation. In Keleseth's phase it is low for melee (0.24): they lose his reach for other reasons as well.
- Replay B's spread at the cast knows everybody's place and starts at once. Whether bots do that with 250 ms ticks and running casts needs a test.
- Thrown yards (1,500 by bombs) follow from landings, not from walks; the ways back are priced here, the landings are in `ours.md`.
- Replay C's ball flies straight at a victim that only walks clear of the others; the real one first steps straight away from the ball, which helps.
- What the stand-in's lances do with 3.1 nuclei instead of 4.4 (row 6) is not in any replay.
- Whether healers standing where they are heal as well as in a stack: reach is counted, totems, auras and healing done are not.

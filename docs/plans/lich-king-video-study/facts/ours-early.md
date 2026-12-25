# Our bots: phase one, the first winter and the first 20 s of phase two (25H)

**Data.** Round 45 (`7a4835dc6`, `0cbe79887`): 19 pulls whose longest freeze is 2 s or less, traces plus the combat logs of 17 (none for 2/92813 and
15/92834). A pull is named `instance/last five digits of its start`. Window 217 (round 42, `9bf26f496`): combat logs only, its traces were not copied yet;
pulls named by the first 8 characters of the log. Its first batch (30 pulls, 16:47) hit a server freeze and wiped in phase one; the second (31 pulls, 16:53 to
16:58) has no gap over 1.3 s. "217" below means those 31. Damage and deaths come from the logs, matched to the traces within 1 ms; walks, places and targets
from the traces. Second 0 of phase two is the moment the bots note it, 7 s after the Quake cast starts. "+" and "-" seconds count from there. Scripts: scratch
`lk-early/`.

**TLDR**
1. **Phase one does not wipe us on a healthy server:** 0 of 31 in 217 (1.1 deaths a pull). Round 45's three wipes there are all the same death: the free tank
   with no healer within 40 yd, at ring step 7 or 8.
2. **The raid breaks in the 27 s round the change of phase** (-7 to +20 s): 5.7 deaths a pull in 217, 10.3 in round 45, against 1.3 and 2.3 in the whole
   winter before it. Killers: Ice Burst and Soul Shriek (217: 63 and 46 of 178; round 45: 15 and 78 of 164).
3. **Both come from one rule:** at the Quake cast every winter place is dropped, everyone runs in to 38 yd and waits, spirit tanks among them. The spirits
   then face the raid, and the raid runs into the last spheres. A replay with one tank taking every spirit aside cuts the Soul Shriek hits from 158 to 19.
4. **A Shambling at the Quake costs 11 to 16 deaths, and it depends on one moment:** with 70% before the fourth summon (3:17) no pull carried one (0 of 32,
   both windows), after it 12 of 15 did. 217 makes it in 26 of 31 pulls, round 45 in 6 of 16.
5. **Fresh spirits kill with their first swing** (29 non-tanks from 116 spirits): the tank's taunt waits for the unroot and lands a few tenths of a second
   after the swing. Where the tank had hit it first, it went to him in 12 of 12.
6. **Phase one's time and walks:** the 90% threat brake costs the most (about 430 bot seconds a pull), 51% of the ranged yards changed nothing, because one
   trap makes all three lines of the ring walk.

## 1. Which deaths start it

| Period | 217, a pull (30) | Round 45, a pull (15) | Killers, 217 | Killers, round 45 |
|---|---|---|---|---|
| Phase one | 1.1 (median 0) | 1.3 (median 0) | Shockwave, ghouls, Infest | Shambling melee and Shockwave, ghouls |
| Winter up to -7 s | 1.3 | 2.3 | spirit melee 25 of 40, Ice Burst 8, Soul Shriek 6 | spirit melee 19 of 36, Soul Shriek 7, one Shockwave 5, plague 4 |
| -7 to 0 s | 1.6 | 2.9 | Ice Burst 26 of 50, Soul Shriek 17 | Soul Shriek 36 of 47 |
| 0 to +20 s | 3.6 | 7.1 | Ice Burst 37 of 128, Soul Shriek 29, his melee 20, spirit melee 19 | Soul Shriek 47 of 115, spirit melee 20, his melee 14 |

(Pulls that reach the winter. One of each window with a phase one of 9 to 10 min, `b60d4835` and 143/94111, is left out of the means but kept in the killers.
The plan's 5.9 a pull in phase one counts the three wipes.) Alive in round 45 by the traces, battle resurrections counted: 24.6 at the winter, 21.3 at phase
two, 16.1 at +20 s (3.8 healers, 1.6 tanks).

**What the raid carries in decides it.** Deaths from -7 to +20 s:

| At the Quake cast | 217 | Round 45 |
|---|---|---|
| one spirit or none, no Shambling | 25 pulls, mean 3.2, median 1 | 4 pulls, 4.2, 2 |
| two or three spirits, no Shambling | 3 pulls, 12.7, 9 | 3 pulls, 4.7, 5 |
| a Shambling | 3 pulls, 19.7, 20 | 9 pulls, 14.6, 12 |

**Pull by pull, round 45** (70% in trace time):

| Pull | What cripples it |
|---|---|
| 2/92813 (wipe) | free tank (druid) 2:16.7, step 8 at 2:08.9; healers in reach -5 to 0 s: 3, 2, 1, 0, 0, 1. Freeze burst 2:00 to 2:06. The third Shambling is never held |
| 15/92834 (wipe) | free tank (warrior) 2:11.0, step 7 at 2:06.8; 3, 2, 1, 0, 0, 0. Freeze burst just before. Same end |
| 137/94134 (wipe) | free tank (paladin) 2:14.0, step 7 at 2:08.2; nobody in reach for 12 s, the tank 16 yd off its place. **No freeze before it** |
| 3/92813 | free tank 2:34.6 with 5 healers in reach: two swings of 59k and 61k from an enraged Shambling at 11%; -1.5 s one Shriek hits 9 |
| 5/92814 | -4.0 s one Shriek hits 16, 11 die; his tank +4.0 s to one swing (73k plus 34k absorbed) |
| 6/92831 | three die to Infest 2:01 to 2:21 in a freeze burst; -3.2 s one Shriek hits 16, 6 die |
| 14/92833 | leftover Shambling's Shockwave kills 5 in the winter (4:01.5); two Ice Bursts kill 13 |
| 18/92833 | ghouls kill the damage death knight three times; his tank 4:03.2 (62k, 59k, 55k swings), the spare tank 5:09 under three spirits and a Shambling |
| 19/92841, 21/92841, 24/92843, 22/92842 | one Shriek each: 13 hit at +5.4 s, 18 at -4.1 s, 16 at -3.2 s, 11 at +0.2 s |
| 23/92842 | Shriek at +4 s kills 3, then the leftover Shambling's Shockwave kills three healers |
| 182/93910 | free tank 3:56.5 under two spirits (30 to 38k swings plus the Shriek), his tank 4:36.0, a Shriek kills 7 |
| 180/93918 | his tank at +1.8 s: one swing of 115k from full health |
| 143/94111 | free tank 2:08, phase one lasts 9 min; -0.2 s one Shriek hits 14 |
| 7/92821, 17/92832, 20/92843 | nothing: 2, 0 and 0 deaths round the change |

**Rule behind the phase one wipes.** The free tank's spot is laid 4 yd past the foremost Shambling it holds (`Jobs/LichKingStands.cpp:102`, `AddTankStand`),
checked for floor and nearness of the pile only. As the Shamblings follow the tank, the spot creeps: a median 9 to 14 yd from its place on the ring, 14 to 17
at the 75th percentile, 16 to 19 at the three deaths. At steps 6 to 9 the inner place itself jumps furthest while the healers wait up to 8 s for his tank
(`Jobs/LichKingRound.cpp:288`, `StaysBehind`), and only the free tank's own healer is aimed at the pile (`:228`, `HealAim`). Its health: mean 70% with nobody
in reach, under 40% in 24% of those seconds; 92% and 1% with three or more. Its lowest health in the 10 s after a step: median 70 to 76% at steps 1 to 4, 37%
at step 7, 34% at step 8. 217 lost its free tank once, `b60d4835` at 2:48 to a Shambling: that pull needed 10 min for phase one. Sight is not the problem: 141
of 2,022 direct heals on tanks landed with the line through an ice shard's middle.

## 2. Phase one's time

**His health.** 70% at a median 3:18 [3:01 to 4:04] in round 45. 90% at 0:48, 80% at 2:00, 75% at 2:40. The winter cast follows 7 s later: 3:25, against 3:10
in 217.

| Seconds | 0-10 | 10-20 | 20-30 | 30-40 | 40-50 | 50-110 | 110-120 | 120-140 | 140-190 |
|---|---|---|---|---|---|---|---|---|---|
| On him, k/s, 217 | 158 | 422 | 309 | 267 | 248 | 212 | 195 | 146 | 175 |
| On him, k/s, round 45 | 163 | 430 | 299 | 268 | 228 | 183 | 172 | 139 | 176 |

**Where the raid's damage goes** (60M a pull, 304k/s): him 40.2M (67%), ghouls 16.7M (28%), Shamblings 3.0M (5%); the plague adds 18 to 20M on the Shamblings.
**The plan's "share on him 85%, ghouls 5" does not hold by target.** He is not healed: Plague Siphon only raises his hits (about 14 stacks after 2:00, swings
before armour and absorbs from about 48k to 55-66k).

**What lowers it:**

| Cause | Size a pull | Evidence |
|---|---|---|
| Threat brake at 90%, free under 80% (`Jobs/LichKingTanks.cpp:48-49`, `:677`) | 183 bot s of melee, 243 of ranged; 31 stops of a median 13 s | "no target" is 13% of melee and 15% of ranged time, nearly all brake |
| Melee out of reach | 142 s walking, 44 s standing | 9.0 and 2.8% of their time |
| On ghouls and Shamblings | melee 237 s, ranged 110 s | ranged help costs about 70k/s from 1:57 to 2:15 |
| Area fillers (Fan of Knives, Swipe, Flamestrike) | about 0.9M on him (**Estimate**) | 5.9k on him a cast against 8.3k for Mutilate |
| Ring steps | 9.0 steps, 10 to 15 s of raid damage | damage falls to 87% at 2 to 3 s after a step, back at 5 s |
| Stop at 71% for Infest | median 0 s; used in 8 of 16, over 1 s in two (10 s in pull 18, 6.5 s in 24) | `lk.infeststop` |
| Traps, sight, broken casts | small | in reach and standing 67% of ranged, 51% of melee time |

- **Brake by his tank's class:** warrior 16 to 48 bot s, blood death knight 348 to 517, bear 179 to 1,071 (18/92833: 70% only at 4:04, with a warrior in the
  raid). By dealer: affliction 28% of its time, fire 27, arms 22, demonology 18, frost death knight 17.
- **Shamblings:** summoned 0:16, 1:17, 2:17, 3:17; they live about 126, 95 and 51 s. At 70% one is alive in 13 pulls, two in 2, none in 1; 4.9M health left on
  average.

| 70% reached | One alive | Two | Three | Health left, mean |
|---|---|---|---|---|
| as now | 13 | 2 | 0 | 4.9M |
| 20 s sooner | 11 | 4 | 0 | 4.8M |
| 40 s sooner | 4 | 12 | 0 | 8.6M |
| 60 s sooner | 2 | 11 | 3 | 8.7M |

**Faster is not better at every size.** What counts is being before the 3:17 summon: the older ones are dead by the Quake, the fourth has 34 to 95% left
there. 10 s sooner would put about 14 of round 45's 16 pulls before it (now 6; 26 of 31 in 217). 40 s sooner would bring two half-healthy ones.

**Replay of the brake** (real threat and damage of each bot, 16 pulls; today's rule replays 70% at 195 s against 198 real):

| Rule | 70% sooner, s |
|---|---|
| ranged stop at 100% of his tank's threat, free under 90% (Lady Deathwhisper's 3a) | 5.8 |
| Soulshatter, Feign Death, Vanish only (3b) | 4.6 |
| both | 10.7 |
| both and Hand of Salvation | 15.1 |
| his tank makes 30% more threat | 19.0 |
| no brake at all (the ceiling) | 22.3 |

## 3. Infest

| | Phase one (151 casts) | First of phase two (16 casts, 14 s after the Quake) |
|---|---|---|
| get it | 23.2 of 24.8 alive (4.6 fully absorbed) | 15.7 of 18.9 |
| gone after, median / 75% / 90% | 1.0 / 2.9 / 4.0 s | 4.9 s; 49% keep it over 5 s |
| die with it / to it | 9 / 4 | 53 / 21 |
| under 90% health at 0, 1, 2, 3, 4, 5 s | 12.4, 9.4, 6.2, 3.9, 2.7, 2.1 | 13.5, 12.9, 12.1, 11.1, 10.5, 9.1 |
| healers in those 5 s | 87% casting or in the global cooldown, 8% walking, 1% idle | 52% casting, 26% walking, 18% dead |
| their healing in 5 s | 152k others, 60k tanks (28%) | 132k others, 85k tanks (40%) |

Phase one's Infest is solved: three of the four deaths fell in one freeze burst (6/92831). Phase two's is a **result, not a cause**: 217, with 17.7 alive at
+20 s, lost one bot to it in 31 pulls. The healers' walk there is the stack walk (`icc lich king stack`), 11% of the time with no cast.

## 4. The plague

97 landings in 16 pulls, one every 30 s from 0:29. Off after a median 2.3 s (10% 1.3, 90% 4.0). Lands on ranged 38, melee 35, healers 20, tanks 4.

- **First jump:** a Shambling 74, a ghoul 3, a player 6, **nobody 14**. Ranged deliver 32 of 38, healers 16 of 20, melee 23 of 35.
- **9 to 10 of the 14 are one rule:** a carrier 30 to 42 yd from the pile when it lands counts as too far (`Jobs/LichKingPlague.cpp:141`, `:309`), walks away
  from all and is cured alone: 3/92813 2:02.5, 6/92831 1:32.6, 22/92842 1:33.1, 143/94111 2:32.9 and 3:03.5. Mostly melee beside him between 1:32 and 3:03.
- **Damage to Shamblings:** 20.5M a pull [19.8 to 21.8], 62% of a Shambling's life under it, 5 to 9 stacks in 11.6 ticks a pull, at most 18. On ghouls 0.8M.
  It jumps from a Shambling onto a tank 4.1 times a pull and is dispelled back. No tick on a player before the winter; four healers died to it in winters of
  5/92814 and 182/93910.

## 5. The first winter

67 s from the winter cast to phase two. Spirits come at +3, +23 and +43 s after the cast, take 4.15M each.

| | 217 | Round 45 |
|---|---|---|
| first dies, s after the cast; dead before the Quake | 32; 29 of 30 | 38; 13 of 15 |
| second | 53; 25 of 30 | 61; 3 of 15 |
| third | 84 (17 s into phase two); 0 of 26 | 105; 0 of 14 |
| spirits at the Quake cast (none, 1, 2, 3) | 4, 21, 5, 1 | 0, 4, 10, 2 |
| health of the youngest one there | 60 to 96% | 81 to 96% |
| damage on spirits / Shamblings / ghouls / spheres | 8.8 / 1.7 / 3.0 / 0.5M | 7.1 / 2.6 / 3.0 / 0.5M |

- **Time of the dealers, round 45:** melee on a spirit 59%, leftover 22%, spirit brake 11%, dead 5%. Ranged on the leftover 38%, spirit 25%, **spheres 21% for
  0.5M damage**.
- **What a clean entry needs:** three spirits are 12.5M in the 51 s they can be hit, 245k/s on spirits alone, more than all winter damage (206k/s). The third
  has 13.5 s of fire. So the floor is **one nearly full spirit**, which 217 reaches in 25 of 31 pulls. The way there is 70% before 3:17; the rest is what that
  last spirit and the last spheres do to us.

**The first swing.** Spirits are rooted 3 s, then turn on the highest threat (core `boss_the_lich_king.cpp`, `EVENT_RAGING_SPIRIT_UNROOT`). 116 spirits of
both windows:

| Before the unroot | Spirits | First swing on a tank | Non-tank killed by it |
|---|---|---|---|
| its tank had hit it hardest | 12 | 12 | 0 |
| tank and others, others more | 69 | 51 | 17 |
| only others | 30 | 20 | 10 |
| nobody | 5 | 3 | 2 |

The victim had the most damage on it in 21 of 30: Consecration, Sweeping Strikes, Whirlwind, Blizzard splashing over from the spirit beside it. The swing
comes 2.7 to 3.8 s after the call, the taunt at 3.1 to 3.5 s: the taunt duty skips a rooted spirit (`Jobs/LichKingTanks.cpp:486`). A taunt before the unroot
sticks as long as someone is on the spirit's list (core `ThreatManager.cpp:553, 580`: it lifts the tank to the highest threat and makes it the target while
its 3 s last): 111 of 116 had someone. The hits kill from full health (41 to 96k after absorbs).

**Soul Shriek on non-tanks, a pull:** winter up to -7 s 1.1 (217: 0.5), -7 to 0 s 6.2 (1.0), 0 to +6 s 4.2 (2.7), +6 to +20 s 2.9 (1.1). In the winter places
it hits almost nobody.

**Why they stand there.** `Jobs/LichKingStands.cpp:495` drops every winter place once the Quake casts, `Jobs/LichKingWalks.cpp:224` sends everyone past 40 yd
to 38 yd on its own bearing. The spirit tank leaves its gap for the same ring, its spirit 5 to 10 yd behind it at r 43 to 49 faces inward over the raid. They
wait 4 to 5 s. The clock puts Shrieks exactly here: the first comes 12 to 15 s after a spirit's call, the next ones 12 to 15 s apart, so the third spirit's
second one falls at 0 to +6 s, on the walk in, and the second spirit's third at -8 to +1 s, in the hold. 217 has mostly the third left, round 45 both, which
is the difference between the two rows of numbers above. Then the spirit follows its tank to the spot 5 yd beside the stack (`Jobs/LichKingStack.cpp:41`) with
its face to the raid all the way. The next tank for him holds at least one spirit in 9 of 16 pulls, because `WinterTankFor` (`Jobs/LichKingSpirits.cpp:80`)
counts a Shambling on the free tank as two. Frame: `ours1201-0540.jpg` (overhead recording 5:40 to 5:58): 5:46 to 5:50 the raid packed at the rim with the
spirits, 4 dead, 5:52 phase two.

**Spheres.** They appear 10 yd from him 8 s into the winter, then every 7.5 s, and crawl at 3 yd/s. Bursts a pull: 1.45 in 217, 0.75 in round 45, which has
the 28 yd rule of decision 414. **Inference:** that rule helps. 41 of 45 bursts of 217 and all 12 of round 45 fall between -7 and +6 s, in two clusters:

- **-6 to -3 s:** a sphere already at the raid when all ranged run at the same moment (106 of 146 walking at -6 s, casts halved).
- **+1.5 to +5.6 s:** the sphere born at -5 s. The raid runs into it: in round 45's five the nearest player went 21 to 24 yd from 0 to the burst, the sphere
  10 to 13. 62 to 65 of about 72 ranged walk then, 4 to 12 cast, though most have it as their target.

**Replay of the change** (16 pulls, real spirits, spheres and Shriek times, new places and victims; two settings of how fast spheres die, the first fits the
12 real bursts):

| Rule | Shriek hits on non-tanks | Bursts, fast / slow | At the stack, s |
|---|---|---|---|
| real | 176 | 12 | |
| today, replayed | 158 (an earlier version of the model 199) | 12 / 21 | +4.3 |
| raid straight in at the cast, tanks as now | 191 | **34 / 34** | +0.1 |
| **today's walk, one tank takes every spirit and waits at (180, 38) until each has shrieked** | **19** | 10 / 20 | +4.3 |
| the same tank waiting on its own bearing at 30 yd | 48 | 12 / 21 | +4.3 |
| straight in, ranged stop for a sphere within 25 yd, that tank at (180, 38) | 2 to 4 | 9 / 13 | +2.9 to 3.9 |
| **raid leaves its winter places 3 s after the cast, the same stop, that tank** | **5** | **3 / 13** | +5.3 to 6.2 |

Leaving at 3 s is safe on the clock: in the replay nobody of the raid is past 46 yd at the shatter (-0.4 s), 2 s to spare. The tank must leave at the cast.
(180, 38) is 33 yd from the stack, in reach of its healers; the mirror place (290, 38) is not, and lets 35 hits through.

## 6. Walks

Yards a head, median: phase one melee 368, tanks 236, healers 183, ranged 167. Winter melee 99, tanks 60, ranged 32, healers 21. Quake (7 s) 13 to 21. First
20 s of phase two melee 31, ranged 36, healers 26, tanks 56.

"Needless" = target already in reach and in sight, no trap, cone, storm or Shockwave on the old spot for 8 s.

| Who, phase one | Order | Yards a pull | Judged |
|---|---|---|---|
| melee, 3,062 | `reach melee` to him 992, to a Shambling 445 | | 94% were out of reach |
| | step out of his front (`Jobs/LichKingWalks.cpp:409`) 387, `set behind` 364 | | position only: 67% of `set behind`, 27% of the steps |
| | trap 163, out of a cone 117, ghoul 104 | | needed |
| ranged, 1,595 | `stand middle` 1,295 | | **51% needless**, 36% trap, 12% out of reach |
| | `stand cover` (hunters) 127 | | 67% needless |
| healers, 917 | `stand middle` 797 | | 51% needless, 37% a tank out of reach |
| tanks, 485 | holder 259, free tank 184 | | needed |

Needless share: phase one melee 15%, ranged 51%, healers 45%; winter melee 14%, ranged 5%, healers 21%.

**Why half of the ring walk is needless.** One new trap within 10.5 yd of any of the three places steps all three lines (`Jobs/LichKingRound.cpp:123`,
`TakeNewTrap`). 143 of 144 steps had a trap; of 191 traps 108 were nearest the camp, 59 him, 13 the pile, 11 elsewhere. **Replay, only the fouled place moves,
to the nearest clear spot:**

| Yards a pull | His place | Camp | Pile |
|---|---|---|---|
| now | 138 (8.6 moves) | 142 (10.1) | 97 (8.2) |
| 8 / 10.5 / 9 yd clear of traps | 21 (3.8) | 65 (7.1) | 20 (3.6) |
| 7 yd clear | 17 | 37 | 8 |

A clear spot was found every time. The camp ends 30 yd from its winter place against 67 yd from its first place, so health steps would still be needed towards
the end. What it can't show: whether the raid keeps clear of Shambling cones on places that no longer turn with the ring.

## 7. Candidate changes

Ordered by worth. "Walking" is against today.

| # | Now | Change | Expected | Walking | Decision it touches |
|---|---|---|---|---|---|
| 1 | spirit tanks run in with the raid, wait among it, then lead the spirits through it | at the Quake cast the tank that will not hold him takes every spirit, waits at (180, 38) until each has shrieked once since the cast, then goes beside him | Shriek hits 158 to 19 (replay); **Estimate** 3 to 4 deaths a pull fewer in round 45, about 1 in 217 | none for the raid, one tank 10 to 20 yd more | 324: the place beside him stays, only the arrival changes |
| 2 | everyone runs at the cast, waits at 38 yd, runs on into the last sphere | the raid keeps its winter place 3 s longer, walks straight in, ranged stop while a sphere is within 25 yd | bursts 12 to 3 (21 to 13 with the slow setting); 217 lost 2 a pull to them | same yards, one stop less | the 38 yd rule; 414's sphere range stays |
| 3 | the taunt waits until a spirit is unrooted | taunt it 0.5 to 1 s before (a taunt lasts 3 s) | most of 34 deaths in 45 pulls | none, melee hold their place | none; r2's "taunt 2.5 s before a Shambling emerges" failed because the aura ran out first |
| 4 | the free tank's spot creeps up to 19 yd from its place | never more than 5 yd from it | seconds with no healer in reach 2.6 to 0 a pull, with one or none 4.2 to 0.1; all three wipes had this | less for the tank | 309, 386: in their spirit |
| 5 | everyone stops at 90% of his tank's threat | Lady Deathwhisper's rules: ranged at 100%, free under 90%; Soulshatter, Feign Death, Vanish; then Salvation. A warrior holds him if there is one | 70% 11 to 15 s sooner: round 45's pulls before the 3:17 summon 6 to about 14 | none | "the 90% threat brake stays" (402, said of Shamblings): ask. 431 is the precedent |
| 6 | one trap moves all three lines | only the fouled place moves, to the nearest clear spot | up to 10 s of raid damage; camp 142 to 65 yd, him 138 to 21, pile 97 to 20 | **largest cut**: 51% of ranged and healer yards | 386, 402 (the ring walk): ask |
| 7 | area fillers into the ghouls | single target only on him: no Fan of Knives, Swipe (Cat), Flamestrike, Shadowfury, Explosive Trap; Divine Storm, Starfall, Consecration, Chain Lightning stay | 2.3% more on him, 70% 4 to 5 s sooner, 2.9M less on ghouls (**Estimate**) | none | extends 349 |
| 8 | a carrier 30 yd or more away walks off and is cured alone | it runs at the pile and is cured at the last moment, or at a ghoul by him | one plague in seven back | the same yards, other way | 308 |
| 9 | melee `set behind` and front steps, 751 yd a pull | step only when he faces them within his swing arc, not for position | up to about 350 yd a pull (**Estimate**) | less | none |

**Order.** 1 to 3 hit what kills on a healthy server, cost no walking and don't depend on each other. 4 is the one phase one wipe we make ourselves. 5 to 7
buy the same thing, 70% before 3:17; 217 has it in 26 of 31, so they matter most for slow raids. More than 20 s sooner starts to cost (section 2).

**Risks.** 1: one tank under two nearly full spirits for up to 10 s; that killed 182/93910's free tank in the winter, so it wants a cooldown there. In 217 25
of 31 pulls have at most one by then. 2: a server freeze between the cast and the shatter would drop the raid with the floor, and 2 s to spare is less than
today's. 3: the taunt must stay off a spirit a player tank holds. 4: a spot 5 yd out may leave a Shambling's cone over the camp; not replayed.

**Looked at, not worth it:** the stop at 71% (median 0 s), dropping the ranged help on a Shambling (18 s a pull, about 1M on him), the raid straight in at the
cast (bursts nearly triple), heals ahead in phase one (no effect on Infest either way: 4 deaths with it, 0 without, three in one freeze).

## Not settled

- The main figures of 217 are from logs only. Threat brake, walks, healers in reach and plague need its traces: rerun `lk-early/*.py 42` once they are in the
  cache.
- Whether 217's 15 s faster phase one comes from the server's health or from the code between the builds.
- What a lost plague costs in Shambling life; why he hits a fresh tank for 107 and 115k in one swing at the start of phase two (5/92814, 180/93918).
- The replay keeps the real Shriek times and lets victims change only with the tank; it doesn't follow what survivors would do afterwards.

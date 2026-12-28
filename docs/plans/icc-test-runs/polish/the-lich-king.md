# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off at 25n, 30% at 25h (decision 205). Comps: 25 2 tanks, 5
healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings`, `--shockwave`, `--spirits`, `--shriek`
and `--infest`; `--guide` judges the guides' tactics and the user's by plan
decision number; `--ahead` lists 413's and 414's casts, spikes and saves; `--aims`
measures 402, 403, 410, 413, 414, 416, 423, 433, 445, 447, 463, 465, 470, 471 and rounds 48 to 70, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived (decision 177's form: rounds go on while each fix
holds for its own cause) for `winter adds`, `308 plague`, `add tank` and `enrage`, and 323's per-difficulty
back-out (332); 405 and 409g have none. Newest judged: round 68, 30 pulls a size on `5149ee4bc`: 25h no kill, best 17%; 25n 20 kills.
69 and 70 have no pulls yet.

**Fight model** (builds `71cd04ca2` to `aeb1f818d`):

- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about 12 yd/s; nearer, he stays.
- His swings land 0.21 a second on a tank facing him, 0.36 on one with its back to him; at 25h a median 41-47k, p90 56-63k, 1.7-1.9 s
  apart, in phase two 38k and up to 65k, 0.94 s apart with Soul Reaper's haste, whose delayed hit is 44k, up to 84k.
- Phase one (386, 447): three groups, each stepping for itself. Shamblings spawn in a 15 yd disc 15 yd in front of him,
  summoned at about 0:16, 1:16, 2:16, 3:16, out 5 s later; heal threat sends an
  untaunted one to a healer.
- The first winter comes at 3:05 at 25h, at 2:19 at 25n.
- His 70% phase change waits while he casts (the 1 s Shambling summon, the
  ghoul channel). 75-70% takes a median 24.5 s at 25n, 40 s at 25h. At 70% he
  walks to C and casts the winter 2.5 s later; its aura reaches 45 yd, the
  south edge 46 at 165-195°.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M, an Ice
  Sphere 26k and 78k.
- A stun cancels a Shambling's 1 s Enrage cast. Enraged it hits for 85-95k for 5 s, else 20-30k (25h).
- Winters: a Pain and Suffering strip hits a median 5-6. Ice Spheres walk to a random player from
  10 yd round him at about 3 yd/s, first shot at a median 5 s before one bursts.
  A Raging Spirit every 20 s, rooted 3 s, two to four in the second winter; its first Soul Shriek
  (17 yd, ±52°, ±30° at 10n, from the spirit at its victim) comes 12-15 s after
  it appears. A spirit stops 5 yd from its tank, a Shambling 3.
- Soul Reaper's strike: 40 s after a Quake (1.7 late at the median), then 30.5 s after the last, never early, 0.3 late (p95 3.1). A median 54k, p95 74k,
  shadow; 7-12 s after a heroic Frostmourne return. A taker past 30 yd
  never taunts; Hand of Reckoning and Taunt can miss, with no fallback, and
  Soul Shriek's silence blocks the first.
- The floor: a walk to a target with no floor under it leads down; a bot standing or on a walk laid before stays up. The ring falls at each Quake (floor to 46-50 yd left). The second winter's cast takes the whole floor for 1.5 s.
- A Soul Reaper falls in nearly every landing of the Vile Spirits.
- Phase three at 25n starts at a median 8:19 with 39% left. The second and fourth Harvest Soul come 7-9 s after a Vile
  Spirits cast: six ticks of 11.6k on 27k health, then up to 60 s inside. A lost one
  triples his swings for 15 s, 47k to 154k on a tank's 61k: 15.8 deaths a minute, else 2.0, 3.3 with one tank.
- Inside the sword: the warden has 252k, Terenas 315k, healing himself 5k a second. A full Soul Rip does 180k; dealers win at
  35-50 s, priests at a median 55 of the 60.
- A Vile Spirits wave costs the raid 175k damage, 73k of it the soaker's; a spirit has 260k health, a wave 2.6M. They
  wake 16.5 s or more after it and burst mostly 22-32 s after it, a fifth after the next cast. Heroic: cast at R+10 and R+40 s (R: the return), in later windows
  R+20.5 and R+50.5; the second's are down by R+3.5 s of the next.
- A carrying Val'kyr flies at Z 845-846, a median 57 yd out: ranged reach her
  from 39.5 yd (3D), melee from the edge until she is about 51 yd out. She flies to the drop
  spot nearest the grab. At the edge
  she lets go 64-68 yd out. Killed (normal) or at half (heroic) she lets go nearer in,
  at 49-54 yd over the rim wall. Three grabs 1 s
  apart, each hanging 3-7 s, then 5.6 yd/s, about 3 slowed: an unfreed carry lasts 21 s at 25h. One has
  3.89M there (1.3 modifier) and 1.00M at 25n; 15 dealers on foot do 165-190k a second on the called one. She appears 2.9 s
  before the grab, the first 86-93 s after his 70%, 23.8-26.7 s after the Quake cast. A let-go past 50 yd out kills.
- A bot walk's booked move refuses a re-aim at the same priority for up to 5 s: `wait` in trace `move` records.
- Heroic sword: about 2.5 Spirit Bombs fall a second, 1.5 on players, up to 25 yd from the middle, each blast known 9.5 s ahead; two within 2 s kill.
  One member dead at the return, 48.5 s after the cast, mostly ends the pull.
- Shockwaves of one Shambling come 20.1-24.8 s apart.

**Compositions** (`2ec4d1f28`, 30 pulls a size, 10 a design; wipes: sixth death, his health then):

| | 25n kills (clean) | 25n wipes | 25h wipes | He would die at, 25h |
|---|---|---|---|---|
| A | 7 (1) | 9:55, 28% | 9:31, 40% | 15:45 |
| B | 6 (1) | 9:35, 30% | 8:54, 40% | 15:09 |
| C | 7 (2) | 9:35, 28% | 9:24, 40% | 15:52 |

At 25h A loses most to Val'kyr drops (4.5 a pull, 3.0 in B, C): no warrior or bear tank, two stuns fewer.

**Open failures** by cost (on `2ec4d1f28` unless said):

1. 25h, too slow even with nobody dead (Berserk 15:00): 130k a second in phase two, 115k without Bloodlust there (r68; back by r70).
2. 25h, Val'kyr drops: 9.1 a pull, 3.6 dead of them in waves one to six. Her health stays (443).
3. 25h, Spirit Bursts between two trips: 97 dead in 28 clean windows. No cause proven yet.
4. 25h, the second winter: 3.9 dead each in 23: 41 to Ice Burst, 17 in its storm's first 8 s, 11 to Raging Spirits (r69).
5. Vile Spirits, 25n: Spirit Burst 1.24 dead a wave (r69; 1.03 to 1.11 before).
6. 25h, Infest in phase two: 64 dead with 12 or more alive, 37 of them in a carry, most from its twelfth cast on (r68's question);
   114 on `5149ee4bc`, without Bloodlust in a wave.
7. 25h, his tank dead in phase three with the raid up: 15 in 8 pulls, cause unknown.
8. 25h, phase one Shockwave: 16 dead in 2 pulls, the raid walking past with no stun kept.
9. 25h, Soul Shriek within 40 s of the second Quake (22 dead on `1831815cc`); in phase two and the first winter about 25 (`2aad9b056`): a lone tank at the plain holder spot,
   the free tank leading in, `KeepReaperReach` pulling it between spirit and raid (one pull, 10 dead).
10. Lost Harvests, 25n (`a3b22a94c`): 7 of 94 inside, 3 of 97 in the drain; a tank dead within 20 s of 5 of 10.
11. Raging Spirits, 25n (`cae373483`): 2.7 dead a pull, nearly all after the sixth death (the doc's Known gaps).
12. Guide misses, 25h: `386 ghouls`, `233a frenzy`, `386 front` (5% is too tight), `233e fm cover`, not costed.

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r48 work, but for the phase two heal hold, loose adds, ghouls on the death knight, `405 valkyr`, 25h's spheres, one line at 25n
  (47%), bursts on three or more and first swings.
- r49 to r57 (Harvest Soul, Defile, heals ahead, area stuns, 447, Soul Rip): work. Missed: lost Harvests, bursts.
- r58 to r61 (no fire on a Val'kyr past 50 yd, Bloodlust in wave two (replaced by r68, back by r70), a Defile's target kept off the raid, three classes back alone from a drop, nobody shoots
  a Vile Spirit): work.
- r62, the sword's bombs dodged by their landing times, a Shadowfury kept for the way out: work; barred from Frenzies: out (r64).
- r63, heals over time before each Infest, group heals right after it: cover up, deaths not down (122, 152; 185 and 96 without it). It stays (471).
- r64, nobody shoots a siphoner (134k a second on him with 13 or more up, 72k before), the second Quake's wait (1 dead in 21, 1.5 a winter before), Soul
  Reaper's strike forecast (2 tanks lost, 9 before): work.
- r66, bombs dodged across the whole sword, raises and raid heals inside, a Rebirth kept a trip (24 of 26 trips clean, 7 of 22 before); the first circle before the
  first wave; the free tank stands for his own Shockwave: work.
- r67, the second winter's one pile, leftovers first, one crossing between two trips, boots pressed as the storm starts: stay. Two sphere shooters: work until the Quake.
  Its broken casts never ran, its casters beside the middle cost lives at 25n: both mended by r69.
- r68, Bloodlust at the pull and in the first window after his sword: out (r70). Weak raiders healed up before Infest: stays for one more judgement.
- r69, casts broken as the second winter starts, its side picked by the shortest way out, spheres first before the walk in, casters beside the middle only after his
  sword: no pulls yet.
- r70, Bloodlust in the second Val'kyr wave again: no pulls yet.

**Ideas tried and rejected** (more in the boss doc's Duties and at the end of `history/the-lich-king.md`):

- Everybody 28 yd out from 41% (r67): 12.7% of the damage on him. One shooter on the second winter's spheres: 52% burst.
- Bloodlust at the pull and after his sword at 25h (r68): the verdict in round 70.
- A third sphere shooter (r69): with two, 4% burst until the Quake. Standing 3 s at the second Quake: raiders in the Soul Shrieks.
- Both tanks leaving 1.5 s after the second Quake's cast (r66): 29 hit in 51 shrieks, r64's waits 8.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), two tanks only (7), druids Innervate healers (8), Infest shields
(47), five healers at 25 (61), the video guides (62), every difficulty unless
heroic only (30); 86-97, 114, 123, 146, 159, 173, 174, 190, 192, 200, 218, the
animated guide (225, 226-233); 33, 47, 146, 200, 218 lane may tune (234);
279, 289, 304, 305, 307-309, 311, 312, 314, 315, 319, 323, 324, 332, 347, 349,
350, 371, 373. 386's ring walk with 447's step a group and first winter on the side nearest him, its ghouls on a DPS death knight. 390: the holder faces him on every
step, no Distracting Shot. 402: a trap is walked off towards the next place; four ranged on spheres, the rest on the
leftover (lane may tune); the stop at 71% (lane may tune) for Infest. 403: ranged help on a Shambling (lane may
tune), no pet on him or a sphere in a winter. 405: no cheats. 409g: a dropped bot dies as a player does. 410:
three tight winter groups, the spirit tanks in the gaps, the free tank on its Shambling first (radii and bearings
within 5 yd, the split and the guards lane may tune; groups further apart or a fourth asked first). 412: hunters
misdirect a fresh Shambling, then each spirit. 413, 414: predictive healing in phases one and two (floor, lead, return
health lane may tune), a leftover Shambling before any spirit; spheres from 28 yd at 25h (lane may tune). 416: every
damage dealer on one Val'kyr, a healer's first, damage cooldowns kept for the waves (when in one lane may tune).
423: one melee keeps a stun for a Shockwave while the raid runs past. 424: the shared prediction fixed. 433: the
study's picks 1 to 13 and 15 to 17, still open 8, 11, 13, 15 and 12, which changes 402's 90% threat stop and comes in a round of
its own (5 replaces 86, 146 and 173, 7 416's follow for ranged and healers); 25h judged by how far it gets, 25n by kills. 443: the Val'kyrs
keep their 1.3 health modifier; the free tank may taunt Vile Spirits that fly past him (94 still bars Army of the Dead, stuns
and knockbacks on them); heals ahead of the hits on his tank in phase three too (both r52's). 445: everyone alive as the
first Val'kyrs come at 25h, and more speed after the first let-go (r53). 446: area stuns on
all three (r54). 447: phase one's groups step each for itself (r55).
455: the free tank keeps leftover adds at the camp while he is dragged, with healers in reach, never his holder (r58).
463: the four Val'kyr study proposals, one round each in its order: the first is round 60, the
second (nobody shoots a siphoner, replaces 461) round 64.
465: ranged stay on him through the Vile Spirits (r61). 470: the third study's proposals, 1 and 2 r66, 3 (replaces 410's gaps in the second winter) and 4 r67, 5 r68, judged out, so 460 holds again (r70).
471: the free tank stands for his own running Shockwave on the way out (r66); r63's heals stay; raiders under 60% healed up before each Infest (r68). 467: heals over time before each Infest, group heals kept for right after it (r63).
Every mechanic is polished until bots do it in every pull.

**Open questions:** one healer an Infested member (r68); the edge stand with siphoners alive (r69); (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50).

## Round 69 (the second winter's start and its last spheres, casters back in the stack at 25n)

**Read:** 30 pulls a size on `2ec4d1f28` (window 267) against `1831815cc` (window 265); the second winters of both replayed tick by tick.

**Verdict on round 67** (25h, A / B / C, before → now):

| Figure | A | B | C | |
|---|---|---|---|---|
| Into Raging Spirits by the Quake, M | 6.0 → 5.1 | 6.5 → 7.6 | 6.5 → 6.1 | one pile stays (all: 5.8 → 6.3, aim 8 missed) |
| Dead in the storm's first 8 s | 1 → 11 | 0 → 0 | 2 → 6 | its broken casts never ran (1) |
| Spheres burst, % | 20 → 23 | 6 → 18 | 10 → 27 | two shooters stay; the walk in is the cause (3) |
| Walking between two trips, melee / ranged, % | 43/38 → 42/28 | 45/36 → 48/27 | 43/36 → 41/24 | one crossing stays: ranged met the 30 |
| Spirit Burst dead a clean window | 4.3 → 3.4 | 3.1 → 3.4 | 3.9 → 3.5 | no change |

Leftovers first stays: all dead in 8 of 24 windows, at a median 45 s (aim 21). Boots pressed by 6 s went from 62 to 77%. Casters beside the middle: out at 25n (4).

**Infest** (phase one 22 → 3 dead, phase two 0.85 → 0.59 a minute): most likely chance. No commit between the builds touches Infest or the healers, and 13 of the 22 fell in one pull.

**The change**, one commit an item, each goes back alone:

1. **Casts broken for the second winter** (`88cd8104a`). `BreakForWinter` had lost its call from the tick in `c56ff002b`, so round 67's break never ran: 6 of 15 dead were held by
   Volley, Blizzard or Hurricane, 2 never moved. Called again, from the winter's start until the storm lands.
2. **Out of it the shortest way** (`6340f6585`). A puddle anywhere on a way out ranked before the distance, so the side lay a median 63° off the raid's bearing and the runs were
   40-53 yd; in 16 of 23 winters the raid stood towards 105-255°, where no side was allowed. Now puddles on the groups' places still rule a side out (433), then the
   fewest yards inside the storm win, a puddle yard counting 2, and 105, 120, 240 and 255° are allowed as in the first winter.
   Replayed: raiders with three ticks or more 140 → 48 at 25h, 94 → 34 on `1831815cc`, 22 → 2 at 25n; seconds in a puddle a raider 0.21 → 0.23. With item 1, 12 of the 15 dead get out. A dearer puddle yard, or the cost squared, left more of them in it.
3. **Spheres before the walk in** (`21cb50f12`). The number of shooters is not the cause: 5 of 118 spheres burst before the Quake (4%, the replay said 7), 37 of 66 after it; the
   same on `1831815cc` (0 of 113, 17 of 47). Ranged shot spirits up to the Quake with a sphere in reach, then walked in. Now all ranged take spheres first in the storm's last 8 s, and the
   raid stops for one within 25 yd on this walk in too, as at the first Quake. Replayed: 33 bursts → 17.
4. **Casters with the stack until his sword** (`9175f6f64`). At 25n bursts on the tank fell from 5.9 to 4.4 a wave, on others they rose from 3.0 to 4.7; how many one burst hits stayed the same
   (28% on three or more). The soaker has 27 yd to catch them before the middle camp, 37 before the stack. So the camp by the middle waits for the raid's return from his sword, which normal never has.

**Why anybody walks:** out of the storm, a median 5 yd less than before. At 25n casters cross with the stack again, 54 yd, not 32.

**Next pulls must show** (30 a size, `--window`):

| Figure | Now | Aim | Out |
|---|---|---|---|
| 25h, dead in the storm in its first 8 s | 17 in 23 winters | 5 | over 17: 2 |
| 25h, hit by it three times or more in those 8 s | 66 | under 30 | over 66: 2 |
| 25h, spheres burst in the second winter | 42 of 184 | under 12% | over 25%: 3 |
| of those, after the Quake | 37 of 66 | under 1 in 4 | |
| 25h, Ice Burst dead there | 41 | 15 | |
| 25h, puddle dead there | 4 | 4 | over 8: 2 |
| 25h, into Raging Spirits by the Quake | 6.3M | 8M | under 5.8M: 3 |
| 25h, dead to Soul Shriek within 40 s of the second Quake (the stop for a sphere keeps raiders there longer) | 17 | 17 | over 22: 3 |
| 25h, second winter deaths each | 3.9 | 2.5 | |
| 25n, bursts on three or more | 344 | 175 | |
| 25n, Spirit Burst dead a wave | 1.24 | 1.03 | over 1.24: 4 |
| 25n, bursts on a tank | 54% | 65% | |

Item 1 has no limit: it only does what round 67 meant.

**Reader:** `--aims` counts spheres burst before and after the second Quake and the members the storm hit three times or more.
**Places to check** (z 840.857; used only by the second winter): pile (478.19, -2073.65), (465.85, -2081.97), (465.85, -2167.35), (478.19, -2175.67), its tank 5 yd further out: (475.96, -2069.17),
(462.54, -2078.22), (462.54, -2171.10), (475.96, -2180.15); groups (489.64, -2072.50), (476.62, -2077.89), (476.62, -2171.43), (489.64, -2176.82), on the pile's side (468.56, -2083.60), (459.13, -2094.07), (459.13, -2155.25), (468.56, -2165.72) and, across from the pile, (508.80, -2070.91),
(494.71, -2071.40), (494.71, -2177.92), (508.80, -2178.41); free tank aside (465.76, -2127.97), (467.91, -2137.66), (467.91, -2111.66), (465.76, -2121.35).
**Shared code:** none. No new probe.
**Question:** 440's edge stand from 43 to 40% needs no living Val'kyr, but siphoners aren't shot (463), so at 25h one lived in all 43 second winters and the raid starts 10 yd from the
middle. At 25n 46 of 60 start from the edge, 29 yd out, and nobody dies in the storm. May the raid go there with only siphoners alive? Recommended only if
the storm still kills over 5; it replaces round 67's question about waiting 28 yd out.

## Round 70 (Bloodlust back in the second Val'kyr wave)

**Read:** 30 pulls a size on `5149ee4bc` (window 268) against `2ec4d1f28` (window 267), both with round 68's reader. A small build of its own, no lane.

**Verdict on round 68** (25h):

| Figure | Before | Now | Limit | |
|---|---|---|---|---|
| He loses in a first window after the sword, with / without one | 4.2% | 5.7 / 3.6% | aim 5.5 | met, but only 8 of 30 pulls had it |
| 70% reached | 3:05 | 2 s earlier | | the pull's Bloodlust buys nothing |
| Damage a second in phase two | 130k | 115k | | out |
| Second winters begun with 20 or more alive | 19 (17 on `1831815cc`) | 13 | out under 13 | at the limit |
| Dead to Infest in phase two | 64 (87) | 114 | out over 110 | out |
| Dead in the second full wave | 1.08 | 0.88 | out over 0.75 | no worse: the 0.13 the limit rests on was luck |

**The change:**

1. **Bloodlust in the second wave** where the carriers' health asks for it (25h), by the rule of r58, inside r68's structure: one shaman, the next one in the first window
   after a return or before the Berserk, long damage cooldowns kept for that. 25n and 10-man keep the pull's.
2. **The lift before Infest stays.** 142 raiders under 60% got a healer, 18 were still under it at the hit. Infest deaths rose with the slower waves, so it is judged again with Bloodlust back.

**Next pulls must show** (30 at 25h, `--window`, with round 69's):

| Figure | Now | Aim | Out |
|---|---|---|---|
| Bloodlust in the second wave, of the pulls that reach it | 0 | 90% | |
| Dead to Infest in phase two | 114 | 60 | over 87: the lift |
| Damage a second in phase two | 115k | 130k | |
| Second winters begun with 20 or more alive | 13 | 19 | |

**Places, shared code, probes:** none new; `lk.lustplace` has 4 to 6 more.

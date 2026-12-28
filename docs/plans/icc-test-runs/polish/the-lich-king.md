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
measures 402, 403, 410, 413, 414, 416, 423, 433, 445, 447, 463, 465, 470, 471 and rounds 48 to 71, then what the heals ahead cost (424); `--window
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
69 and 70 run in window 271 and are not judged: their tables of what must show are the last two rounds of `history/`.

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
9. 25h, Soul Shriek within 40 s of the second Quake (22 dead on `1831815cc`); in phase two and the first winter about 25 (`2aad9b056`): the doc's Known gaps,
   and `KeepReaperReach` pulling the free tank between spirit and raid.
10. Lost Harvests, 25n (`a3b22a94c`): 7 of 94 inside, 3 of 97 in the drain; a tank dead within 20 s of 5 of 10.
11. Raging Spirits, 25n (`cae373483`): 2.7 dead a pull, nearly all after the sixth death (the doc's Known gaps).
12. Guide misses, 25h, not costed: `386 ghouls`, `233a frenzy`, `233e fm cover`.

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r48 work, but for the phase two heal hold, loose adds, ghouls on the death knight, `405 valkyr`, 25h's spheres, one line at 25n
  (47%), bursts on three or more and first swings.
- r49 to r62 (Harvest Soul, Defile, heals ahead, area stuns, 447, Soul Rip, three classes back alone from a drop, nobody on a Vile Spirit, bombs dodged by
  their landing times): work. Missed: lost Harvests, bursts.
- r63, heals over time before each Infest, group heals right after it: cover up, deaths not down. It stays (471).
- r64, nobody shoots a siphoner, the second Quake's wait, Soul Reaper's strike forecast: work.
- r66, bombs dodged across the whole sword, raises and raid heals inside, a Rebirth kept a trip; the first circle before the first wave; the free tank stands for his own Shockwave: work.
- r67, the second winter's one pile, leftovers first, one crossing between two trips, boots pressed as the storm starts: stay. Two sphere shooters: work until the Quake.
  Its broken casts and its casters beside the middle: mended by r69.
- r68, Bloodlust at the pull and in the first window after his sword: out (r70). Weak raiders healed up before Infest: stays for one more judgement.
- No pulls yet: r69 (casts broken as the second winter starts, its side by the shortest way out, spheres first before the walk in, casters beside the middle only
  after his sword), r70 (Bloodlust in the second Val'kyr wave again), r71 (hunters, mages and warlocks apart from the pile in phase two).

**Ideas tried and rejected** (more in the boss doc's Duties and at the end of `history/the-lich-king.md`):

- Everybody 28 yd out from 41% (r67): 12.7% of the damage on him. One shooter on the second winter's spheres: 52% burst.
- Bloodlust at the pull and after his sword at 25h (r68): 115k a second in phase two for 130k, 114 dead to Infest there for 64 (r70).
- Of the seven only warlocks, mages or hunters apart, or all of them at (281, 30) or (240, 22): replayed, no better (r65's plan).
- A third sphere shooter (r69): with two, 4% burst until the Quake. Standing 3 s at the second Quake: raiders in the Soul Shrieks.
- Both tanks leaving 1.5 s after the second Quake's cast (r66): more hit by shrieks.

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
second (nobody shoots a siphoner, replaces 461) round 64, the third (kept against its plan's advice, 471) round 71.
465: ranged stay on him through the Vile Spirits (r61). 470: the third study's proposals, 1 and 2 r66, 3 (replaces 410's gaps in the second winter) and 4 r67, 5 r68, judged out, so 460 holds again (r70).
471: the free tank stands for his own running Shockwave on the way out (r66); r63's heals stay; raiders under 60% healed up before each Infest (r68). 467: heals over time before each Infest, group heals kept for right after it (r63).
Every mechanic is polished until bots do it in every pull.

**Open questions:** one healer an Infested member (r68); the edge stand with siphoners alive (r69); (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50).

## Round 71 (463's round three: hunters, mages and warlocks apart from the pile in phase two)

**Read:** no new pulls; 30 a size on `5149ee4bc` (window 268) with this round's three reader lines, for the "before". The plan is
`plans/the-lich-king-r65-positions.md`, "The move, if you want it all the same"; it advises against it, the user keeps it (471).

**Verdict on rounds 69 and 70:** none yet, both run in window 271.

**The change** (one code path for every size and difficulty; "the seven" are the hunter, mage and warlock dealers, however many there are):

1. **Their place:** all at (238, 30), seats 1 yd apart, within 2 yd. A puddle on it: (281, 30), else slid up to 20 yd; back once it is clear. Healers, shamans, shadow priests
   and moonkins stay in the pile. From 43%, at the edge, everybody stands as before.
2. **Always in the healers' reach:** a place counts only within 34 yd of the camp, and with none they stand in the pile. The plan's fallback alone breaks this: (281, 30) is 38.9 yd
   from the camp at (150, 12), and heals, the lift before Infest and the heals over time all end at 38.5. From (238, 30) the three camps are 22, 27 and 32 yd off. So nothing
   in the heals themselves had to change.
3. **The step in:** with him out of reach of the seat, a bot standing in his reach and within 36 yd of the camp stays there and casts; any other walks to 2 yd inside
   his reach on the line to its seat, and back once the seat reaches him. Not while its target is a Val'kyr, on a circle walk or with a spell home due. After the called Val'kyr they walk as before.
4. **Defile on one of them:** it runs toward the middle, off the pile, 12 yd clear of everybody. Running along the ring instead is no better in the replay (25h +1.3k a second for +1.4k, 25n -0.6k
   for -0.4k), so the plan's rule stays. When the target can't run, they spread round their own place.
5. **The circle** at (241, 32), at the second place (281, 30). The walk in goes winter, circle, 3 yd to the seat. The third camp's (125, 30) is gone.

6. **A leftover Shambling** in phases two and three is now shot by ranged within 30 yd plus both combat reaches (33.5), as spirits are, not within 30. From (238, 30) its tank's spot is
   on the edge of 30: in phase two at 25h on `5149ee4bc` 37% of a Shambling's time was within 30 yd of that place and 94% within 33.5, but it lives only 1.6 s a pull there.
   A leftover Raging Spirit (21.5 s a pull) was within 33.5 yd for 69%. Farther ones they leave to the pile and shoot him.

**Why anybody walks:** out of a puddle on the place, after the called Val'kyr, in to him. Replayed: 21 s more a pull for the seven together at 25h.

**Next pulls must show** (30 a size, `--window`; the first three rows are the new lines, 12 or more alive):

| Figure | `5149ee4bc` | Now (window 271) | Aim | Out |
|---|---|---|---|---|
| 25h, dead to Infest in phase two: the seven / the others | 40 / 74 | | no more | the seven over 5 more than Now |
| 25h, healers within 38.5 yd of one of the seven as it lands; fewer than 3 | 4.7; 2% | | 4.3; 6% | under 3.8 |
| 25h / 25n, they walk, of their time on foot | 11 / 12% | | 12 / 13% | |
| the same, seconds a pull together | 204 / 147 | | 225 / 161 | over 300 at 25h |
| 25h, one of them deals a second: on him / Val'kyrs / the rest | 6.7k / 9.6k / 0.4k | | +0.2k together | under Now by 1k |
| 25n, the same | 4.9k / 3.3k / 0.3k | | no less | |
| their time on a place apart (`p2 apart`) | 0% | 0% | over 50% | |
| 25h, warlocks carried and called for `reach` | 16 of 75 | | 25 | |
| 25h, others hit as a Defile lands | 0.03 | | 0.1 | over 0.3 |

Read the seven's damage against Now, not against `5149ee4bc`: that build had no Bloodlust in a wave. Infest deaths at 25n are 0 on `5149ee4bc`, so only 25h judges them.
The round goes back out as one commit; the reader lines stay.

**Reader:** `--aims` and `--window` have three lines, on older traces too: Infest deaths of the seven and the others with the healers in reach, their walking, their damage by target.
**Places to check** (z 840.857): (487.73, -2150.10), seats within 2 yd of it; the circle (488.12, -2152.65). (509.35, -2154.11) was checked in round 60.
**Shared code:** none. No new probe; `lk.stack` has `p2 apart N` and a ` reach` at its end.
**Question:** none.

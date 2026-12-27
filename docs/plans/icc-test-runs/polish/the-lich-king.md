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
measures 402, 403, 410, 413, 414, 416, 423, 433, 445, 447 and rounds 48 to 56, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived (decision 177's form: rounds go on while each fix
holds for its own cause) for `winter adds`, `308 plague`, `add tank` and `enrage`, and 323's per-difficulty
back-out (332); 405 and 409g have none. Newest results: 30 pulls a size on
`3a9b15526` (rounds 54 and 55); 56 has no pulls yet.

**Fight model** (builds `71cd04ca2` to `aeb1f818d`):

- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about
  12 yd/s; nearer, he stays.
- His swings land 0.21 a second on a tank facing him, 0.36 on one with its back
  to him; a median 41-47k at 25h, p90 56-63k, 1.7-1.9 s apart. Phase two: a median 38k and up to 65k
  at 25h, 1.86 s apart, 0.94 with Soul Reaper's haste, whose delayed hit is 44k, up to
  84k.
- Phase one (386, 447): three groups, each stepping for itself. Shamblings spawn in a 15 yd disc 15 yd in front of him,
  summoned at about 0:16, 1:16, 2:16, 3:16, out 5 s later; heal threat sends an
  untaunted one to a healer.
- 25h draws a median 9 Shadow Traps before the first winter, at 3:05; 25n has
  none and gets there at 2:19.
- His 70% phase change waits while he casts (the 1 s Shambling summon, the
  ghoul channel). 75-70% takes a median 24.5 s at 25n, 40 s at 25h. At 70% he
  walks to C and casts the winter 2.5 s later; its aura reaches 45 yd, the
  south edge 46 yd at 165-195°.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M, an Ice
  Sphere 26k and 78k.
- Necrotic Plague: 15 s, a tick every 5 s (100k at 25n, 150k at 25h a
  stack), the first 5 s after landing. A removal jumps it with its stacks
  to the nearest unit in reach: a player 10 yd 3D, an add 10 yd from its
  combat reach in 2D, measured at the removal.
- A stun cancels a Shambling's 1 s Enrage cast. Enraged it hits for 85-95k for 5 s, else 20-30k (25h).
- Winters: Pain and Suffering is a strip 7 yd to each side of the line from him
  through a random target, every 1.25-2.25 s, hitting a median 5-6. Ice Spheres walk to a random player from
  10 yd round him at about 3 yd/s, first shot at a median 5 s before one bursts.
  A Raging Spirit every 20 s, rooted 3 s; its first Soul Shriek
  (17 yd, ±52°, ±30° at 10n, from the spirit at its victim) comes 12-15 s after
  it appears. A spirit stops 5 yd from its tank, a Shambling 3.
- Soul Reaper comes 7-12 s after a heroic Frostmourne return. A taker past 30 yd
  never taunts; Hand of Reckoning and Taunt can miss, with no fallback, and
  Soul Shriek's silence blocks the first.
- The floor: a walk to a target with no floor under it leads down; a bot standing or on a walk laid before stays up. The ring falls at each Quake (floor to 46-50 yd left). The second winter's cast takes the whole floor for 1.5 s.
- Vile Spirits come 20 s after the second Quake, then every 30 s, and land 15 s later; a Soul Reaper 40 s after it,
  then every 30.5 s, so one falls in nearly every landing.
- Phase three at 25n starts at a median 8:19 with 39% left; the five kills came at a median 13:36, 1:24 before the
  Berserk. Harvest Soul comes 14 s after the second Quake, then every 75 s, so the second and fourth 7-9 s after a Vile
  Spirits cast: six ticks of 11.6k on 27k health, then up to 60 s inside. A lost one
  triples his swings for 15 s, 47k to 154k on a tank's 61k: 15.8 deaths a minute, else 2.0, 3.3 with one tank.
- Inside the sword: the warden has 252k, Terenas 315k, healing himself 5k a second. Soul Rip is an 8 s channel, 180k in all,
  first at 12-15 s, then 23-27 s later; dealers win at 35-50 s, priests at 57-59 of the 60.
- A Vile Spirits wave costs the raid 175k damage, 73k of it the soaker's; killing one spirit takes 2.6M. The first is
  there 1.3-2.9 s after the cast; they wake 16.5 s or more after it and burst mostly 22-32 s after it, a fifth after the
  next cast, the last a median 1.0-1.2 s and 90% within 3.4 s after that one. Crossing to the other side takes 8 to 9 s.
- A carrying Val'kyr flies at Z 845-846, a median 57 yd out: ranged reach her
  from 39.5 yd (3D), melee from the edge until she is about 51 yd out. She flies to the drop
  spot nearest the grab. At the edge
  she lets go 64-68 yd out. Killed (normal) or at half (heroic) she lets go nearer in,
  at 49-54 yd over the rim wall. Three grabs 1 s
  apart, each hanging 3-7 s, then about 3 yd/s slowed: an unfreed carry lasts 21 s at 25h. One has
  3.89M there (1.3 modifier) and 1.00M at 25n; 15 dealers on foot do 165-190k a second on the called one. She appears 2.9 s
  before the grab, the first 86-93 s after his 70%, 23.8-26.7 s after the Quake cast. A let-go past 50 yd out kills.
- A bot walk's booked move refuses a re-aim at the same priority for up to 5 s: `wait` in trace `move` records.

**Compositions on `aeb1f818d`** (30 pulls at 25n, 10 a design):

| 25n | Kills, clean | Wipes: sixth death, his health then | Lost Harvests | Spirit Burst deaths a pull; passengers dropped |
|---|---|---|---|---|
| A | 3, 1 | 9:14, 39% | 7 of 22 | 6.4; 37 of 150 |
| B | 2, 1 | 10:02, 29% | 7 of 26 | 8.7; 5 of 122 |
| C | 2, 1 | 10:08, 29% | 11 of 30 | 8.0; 4 of 109 |

25h (`3a9b15526`, 10 a design): no kill; sixth death A 6:23 at 61%, B 6:42 at 57%, C 7:32 at 56%. At that
pace he dies at 15:29 to 16:44, past the Berserk.

**Open failures** by cost (25n: 1 to 3 and 5 on `aeb1f818d`, the rest on `be4cc1a46`; 25h on `3a9b15526`):

1. His tank in phase three, 25n: dead with the raid up 44 times in 19 of 29 pulls, 33 within 20 s of a lost Harvest.
2. Lost Harvests, 25n (r54): 25 of 78, 7 in the drain, 18 inside: 8 of 11 healers, 6 of 8 druids, 3 of 7 hunters.
3. Vile Spirits, 25n: Spirit Burst 7.7 deaths a pull, 2.9 with two thirds up, mostly two bursts within 3 s; no fix found.
4. Soul Shriek, 25n: 55 dead in 13 pulls, 7-8 to single casts in three (the doc's Known gaps).
5. Val'kyr drops, 25n (r54): 46 of 381 passengers dead, A 37 of 150.
6. Defile, 25n: none hit five others since r51.
7. Before the first Val'kyrs at 25h (445): 66 dead in 12 of 28 pulls, 23 in phase one, most after the free tank's death (r56).
   Val'kyrs: 54 of 77 passengers of the first wave lived, 168 of 551 in all; 12.5 a pull over the edge. Her health stays (443).
8. Raging Spirits, 25n: 19 dead in the second winter with two thirds up; first swings 16 of 187.
9. Damage at 25h: 65k a second on him in phase two.
10. Infest at 25h, phase two: 1.21 deaths a minute; picks 8 and 11 are for 25h.
11. Third Shamblings at 25h: 28 of 30 outlive phase one, 40 s old and out of time; 40 of 42 leftovers die in the winter.
12. Guide misses, 25h: `386 ghouls` 30, `233a frenzy` 30 (the saves answer some, the check wants a button; one death), `413 ahead` 21
    (74% of 75%), `323 dps` 20 (85% of 90%), `386 front` 18, 16 of them with no hit: its 5% line is too tight.

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r40 (to 409g): work. Partial: the phase two heal hold, loose adds, ghouls on the death knight, `405 valkyr`.
- Work: r41 to r46 but for 25h's spheres; r47, r48 (433), one camp for the grabs, only a Defile's
  target runs, the free tank on the Vile Spirits. Missed: one line at 25n (47%), bursts on three or more, first swings.
- r49 (433's 9), the Harvest Soul won inside, its victim kept through the drain, the strong save in Soul Reaper's haste, the
  second winter's side measured from the raid; r50, a wave kept open until its spirits are born, a second stop for death
  knights and shadow priests; r51, the crossing at the cast before a Harvest Soul, the drain's healers standing, a Val'kyr
  wave finished past 41%, a Defile target breaking its cast: work. Missed: lost Harvests, by the fights inside.
- r52 (443), heals ahead on his tank in phase three, the free tank taunting Vile Spirits that fly past: works. Missed: bursts.
- r53 (445), Val'kyrs shot before the grab, a hammer each, a fresh Shambling kept until hit, throws saved: works, 10 of 30
  pulls to 40% (3), first wave let go 51 of 61. Missed: no hammer on 26 of 61 first carriers.
- r54 (446), Soul Rip stopped by feral druids, healers' fights at 75 and 60%, area stuns counted for all they reach: works, a Val'kyr stands
  still 6.3 s in 25h's first wave; 25n frees 355 of 375 (335 of 381). Missed: lost Harvests, 24 of 75, now hunters' (4 of 9 back) and
  warlocks' (3 of 7).
- r55 (447), a step a group, the first winter's side, the camp's way out: work. Its free tank's way out killed it: mended in r56.
- r56, that way inside healers' and hunters' reach, the winter plague cured at once: no pulls yet.

**Ideas tried and rejected** (more in the boss doc's Duties, the older ones at the end of `history/the-lich-king.md`):

- The heal hold for a tank in phase three (reasoned): its stack walk is the side flip away from Vile Spirits.
- Predicted saves in phase three (r52, reasoned): they would spend the externals and buttons kept for Soul Reaper.
- A strong save after a lost Harvest (r49): a tank dead after 14 of 16; after 15 of 18 without it.
- Another order of Val'kyrs (replayed, r53): 34 to 37 of 66 let go in time against 35; spread evenly 19.
- Shields first for a Vile Spirit's target (measured, r54): 34 of 82 dead were one, about 13 saved in 30 pulls.
- The free tank leaving with the raid (replayed, r56): 51 raider-seconds in Shamblings' fronts against 11.
- Waiting aside at the Quake until no shriek falls on the walk in (replayed, r56): helps 2 pulls in 60.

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
Every mechanic is polished until bots do it in every pull.

**Open questions:** (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50); leftovers while he is dragged (round 56).

## Round 56 (25h, phase one's end: the free tank's way out; the winter plague)

**Read:** window 242's 30 pulls at 25h and 30 at 25n on `3a9b15526`, against window 240's 30 at 25h on `f9419357b`.

**Round 55's verdict:** 25h breaks three outs: 23 dead in phase one (13), 10 to Shockwave past its victim (5), leftovers in 29 pulls
(23). By design, dead in phase one, window 240 to 242: A 4 to 2, B 1 to 16, C 4 to 5. The rest is met: no raider hit by Remorseless Winter
(7), 70% at 2:55 (3:00), 16.4 walks a raider by the analyst's count (24.6). 25n: met. Steps, side and the camp's way out stay (447); the free
tank's part is mended, not taken out:

- *Taken out whole*, as the analyst and round 55's outs had it, the tank leaves with the raid. Window 240 is no measure of that: its raid had walked
  to the end place, the tank at r 50, before 70%, and 447 struck that walk. Replayed on window 242's tracks, leaving on time and
  straight: 51 raider-seconds in fronts a pull, 25-35 when 2-8 s earlier.

**Root causes:**

1. *The free tank dies on its way out*, 4 of 30 (B 3), 5 to 11 s after setting off. `PickRoute` priced only raiders swept, so it led the
   Shamblings behind the raid, both tank healers 41-61 yd off in two, and one Enraged with no hunter within 35 yd: each killing blow was 85-95k,
   others 20-30k. 32 of the 48 Shambling kills in phase one and the winter follow these four, 13 two more tank deaths. The middle's step into the held
   fronts is not it: no phase one cast on the free tank had its place in the cone.
2. *The plague waits on the tank in the winter.* `PileBound` was phase one's only, so with its Shambling 3 yd off the cure came at the tick:
   22 of 32 stays lasted 2 s or more (14 of 19 in window 240). In one the 10-stack tick, 1.28M, killed it, and nine by the next Shockwave.
3. *Leftovers are dragged through the stack* (not fixed, question 1). The leftover spot turns with him toward the first carrier, so the
   free tank crosses the camp ahead of its spirit or Shambling: 11 casts, 88 hit, 26 dead over both windows, 21 of them to one Shockwave.
   Ten Soul Shrieks then hit 66; 39 from the camp spot hit 15.

**Built** (one code path, every size):

1. `Jobs/LichKingWayOut.cpp`: 15 yd of price for each 2 yd out of all healers' 38 yd, and of all hunters' 34; off at its way's length / 7
   before 70%, without the 3 s on top (it left a median 17.7 s ahead). Replayed, as built then to now: raider-seconds in fronts 17.7 to 10.7, no healer
   1.2 to 0 s, no hunter 8.4 to 2.4 s, way 78 to 66 yd.
2. `Jobs/LichKingPlague.cpp`: outside phase one a tank with a Shambling on it counts as at the pile, so the cure is phase one's.

Who walks and why: the free tank only, to be out before the winter lands.

**Reader:** `--aims` has a line for all three (`leftover_tank_row`), with a test.

**Next pulls must show** (30 at 25h; `--aims`, `--window`):

| Change | Figure | Before | Aim | Out |
|---|---|---|---|---|
| 1 | pulls with the free tank dead before phase two | 6 | 1 | 4 |
| 1 | dead in phase one; to Shockwave past its victim | 23; 10 | 9; 3 | 14; 6 |
| 1 | on its way out, no healer; no hunter in reach, s a pull | 2.0; 4.0 | 0.3; 2 | 1.5; 4 |
| 1 | raiders hit by Remorseless Winter | 0 | 0 | 8 |
| 2 | winter plagues on a tank beside its Shambling for 2 s or more | 22 of 32 | 2 | 10 |
| - | phase two's first 60 s, Soul Shriek and Shockwave hits past a tank | 59 | the same, for question 1 | |
| - | Shamblings alive at the first winter | 42 | 42, no gain expected | 48, a flag |
| - | 70%; walks a raider, phase one | 2:55; 16.4 | the same | 3:00; 18 |
| - | dead before the first Val'kyrs | 66 in 12 pulls | 25 | |

Out alone: 1 by `SendTank`, so the free tank goes at the winter; 2 by `PileBound`. 25n: 70% at 2:06 and 2 deaths in phase one no worse.

**Not fixed:** two one-off causes on the walk into phase two (Known gaps); the free tank under two Shamblings, one Frenzied, at 3:15 with
healers in reach; spirits turning through the middle group at the Quake's taunts, 1-2 dead in 5 of 60 pulls.

**Places:** none new. **Shared code:** none.

**Question 1:** may the free tank keep a leftover spirit or Shambling at the camp while he is dragged toward a Val'kyr? Decision 324 wants it
beside him for the stack's cleave, and he is dragged up to 34 yd away. Recommended: yes, for the 26 dead of cause 3; not replayed. It was
built in `6a60c4118` (`Jobs/LichKingStack.cpp`) and taken out in review. Leave the holder out if it is built: with a leftover on him he would
stand at the camp too, and the Lich King would not be dragged at all.

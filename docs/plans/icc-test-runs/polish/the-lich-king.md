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
measures 402, 403, 410, 413, 414, 416, 423, 433, 445, 447 and rounds 48 to 55, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived (decision 177's form: rounds go on while each fix
holds for its own cause) for `winter adds`, `308 plague`, `add tank` and `enrage`, and 323's per-difficulty
back-out (332); 405 and 409g have none. The newest results are round 52's at 25n, `aeb1f818d`, and round
50's at 25h, `94dc0dac7`, 30 pulls each. Rounds 43 to 53 are settled (53
by window 240, 30 pulls at 25h of `f9419357b`: the plan's Status), 54 and 55 have no pulls yet.

**Fight model** (builds `71cd04ca2` to `aeb1f818d`):

- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about
  12 yd/s; nearer, he stays.
- His swings land 0.21 a second on a tank facing him, 0.36 on one with its back
  to him; a median 41-47k at 25h, p90 56-63k, two in a row 1.7-1.9 s apart took
  13 of 19 main tanks there, before `lk.ahead`. Phase two: a median 38k and up to 65k
  at 25h, 1.86 s apart, 0.94 with Soul Reaper's haste, whose delayed hit is 44k, up to
  84k. A player backs up at 4.5 yd/s, runs at 7; the move code takes a re-issue to one spot
  in the other direction only once the last move is cleared.
- Phase one (386, 447): three groups round the ring. Shamblings spawn in a 15 yd disc 15 yd in front of him,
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
- A stun cancels a Shambling's 1 s Enrage cast.
- Winters: Pain and Suffering is a strip 7 yd to each side of the line from him
  through a random target, every 1.25-2.25 s, hitting a median 5-6. Ice Spheres walk to a random player from
  10 yd round him at about 3 yd/s, first shot at a median 5 s before one bursts.
  A Raging Spirit every 20 s, rooted 3 s; its first Soul Shriek
  (17 yd, ±52°, ±30° at 10n, from the spirit at its victim) comes 12-15 s after
  it appears. A spirit stops 5 yd from its tank, a Shambling 3.
- Soul Reaper comes 7-12 s after a heroic Frostmourne return. A taker past 30 yd
  never taunts; Hand of Reckoning and Taunt can miss, with no fallback, and
  Soul Shriek's silence blocks the first.
- The floor: a walk's path takes the height of whatever lies below it, so a walk
  to a target with no floor under it leads down; a bot standing or on a walk laid
  before stays up. The ring falls at each Quake (floor to 46-50 yd left). The
  second winter's cast lands after 2.5 s and takes the whole floor for 1.5 s.
- Vile Spirits come 20 s after the second Quake, then every 30 s, and land 15 s later; a Soul Reaper 40 s after it,
  then every 30.5 s, so one falls in nearly every landing.
- Phase three at 25n starts at a median 8:19 with 39% left; the five kills came at a median 13:36, 1:24 before the
  Berserk. Harvest Soul comes 14 s after the second Quake, then every 75 s, so the second and fourth 7-9 s after a Vile
  Spirits cast: six ticks of 11.6k on 27k health, then up to 60 s inside. A lost one
  triples his swings for 15 s, 47k to 154k on a tank's 61k: 15.8 deaths a minute, else 2.0, 3.3 with one tank.
- Inside the sword: the warden has 252k, Terenas 315k and starts at half, healing himself 5k a second. Soul Rip is an 8 s channel, 180k in
  all, half of it back to the warden, first at 12-15 s, then 23-27 s later; dealers win at 35-50 s, priests at 57-59 of the 60.
- A Vile Spirits wave costs the raid 175k damage, 73k of it the soaker's; killing one spirit takes 2.6M. Its first spirit is
  there 1.3-2.9 s after the cast; they wake 16.5 s or more after it and burst mostly 22-32 s after it, a fifth after the
  next cast, the last a median 1.0-1.2 s and 90% within 3.4 s after that one. Crossing to the other side takes 8 to 9 s.
- A carrying Val'kyr flies at Z 845-846, a median 57 yd out: ranged reach her
  from 39.5 yd (3D), melee from the edge until she is about 51 yd out. She flies to the drop
  spot nearest the grab (1,527 of 1,531 flights). At the edge
  she lets go 64-68 yd out; the script's Z 700 kill ends a player's fall 4-9 s
  later. Killed (normal) or at half (heroic) she lets go nearer in,
  at 49-54 yd over the platform's rim wall (floor read at Z 818-838). Three grabs 1 s
  apart, each hanging 3-7 s, then about 3 yd/s slowed: an unfreed carry lasts 21 s at 25h. One has
  3.89M there (1.3 modifier) and 1.00M at 25n; 15 dealers on foot do 165-190k a second on the called one. She appears 2.9 s
  before the grab, the first 86-93 s after his 70%, 23.8-26.7 s after the Quake cast. A let-go past 50 yd out kills.
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `aeb1f818d`** (30 pulls at 25n, 10 a design):

| 25n | Kills, clean | Wipes: sixth death, his health then | Lost Harvests | Spirit Burst deaths a pull; passengers dropped |
|---|---|---|---|---|
| A | 3, 1 | 9:14, 39% | 7 of 22 | 6.4; 37 of 150 |
| B | 2, 1 | 10:02, 29% | 7 of 26 | 8.7; 5 of 122 |
| C | 2, 1 | 10:08, 29% | 11 of 30 | 8.0; 4 of 109 |

25h (`94dc0dac7`, 10 a design): no kill; sixth death A 7:17 at 58%, B 7:02 at 58%, C 8:36 at 51%. At the pace since the
pull he dies at 15:59 to 17:03, past the Berserk.

**Open failures**, ranked by what they cost (25n: 1 to 3 and 5 on `aeb1f818d`, the rest on `be4cc1a46`; `--guide` misses are `b41aa01fd`'s,
25h; 25n of 30):

1. His tank in phase three, 25n: dead with the raid up 44 times in 19 of 29 pulls, 33 within 20 s of a lost Harvest.
2. Lost Harvests, 25n (r54): 25 of 78, 7 in the drain, 18 inside: 8 of 11 healers, 6 of 8 druids, 3 of 7 hunters.
3. Vile Spirits, 25n: Spirit Burst 7.7 deaths a pull, 2.9 with two thirds up, mostly two bursts within 3 s; no fix found.
4. Soul Shriek, 25n: 55 dead in 13 pulls, 7-8 to single casts in three. Causes in the doc's Known gaps, not fixed.
5. Val'kyr drops, 25n (r54): 46 of 381 passengers dead, A 37 of 150.
6. Defile, 25n: 2 wipes in phase two, 35 dead there, before r51; none hit five others since.
7. Val'kyrs at 25h (r53): 51 of 79 passengers of the first wave lived, 177 of 576 in all; 12.6 a pull over the edge. Her
   health stays (443). Before the first wave 25 dead in 12 of 30 pulls.
8. Raging Spirits, 25n: 19 dead in the second winter with two thirds up; first swings 16 of 187.
9. Damage at 25h: 73k a second on him in phase two.
10. Infest at 25h, phase two: 1.24 deaths a minute; picks 8 and 11 are for 25h.
11. Shamblings and ghouls: `386 ghouls` 30; 30, `386 two dead` 3; 21.
12. Walks in phase one at 25h (r55): about 8 steps, 149 yd a raider.

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r40 (to 409g): work. Partial: the phase two heal hold, loose adds, ghouls on the death knight, `405 valkyr`.
- Work: r41 (410, 412), three winter groups and Misdirection, but for 25h's spheres; r42 (413), heals ahead; r43 (414, 416),
  the same in phase two, one Val'kyr at a time; r44 (423), a stun kept for a Shockwave, cooldowns for the first wave; r45 (424),
  Shockwaves in the forecast; r46 (433), the spirits aside at the Quake, the raid straight in, taunts before the root ends.
- r47, r48 (433), one camp for the grabs, only a Defile's target runs, the second winter off the puddle, the free tank on the Vile
  Spirits: work. Missed: one line at 25n (47%), bursts on three or more, first swings.
- r49 (433's 9), the Harvest Soul won inside, its victim kept through the drain, the strong save in Soul Reaper's haste, the
  second winter's side measured from the raid: works. Missed: healers inside (r54).
- r50, a wave kept open until its spirits are born, a second stop for death knights and shadow priests: works.
- r51, the crossing at the cast before a Harvest Soul, the drain's healers standing, a Val'kyr wave finished past 41%, a Defile
  target breaking its cast: works. Missed: lost Harvests, by the fights inside (r54).
- r52 (443), heals ahead on his tank in phase three, the free tank taunting Vile Spirits that fly past: works. Missed: bursts.
- r53 (445), Val'kyrs shot before the grab, a hammer each, a fresh Shambling kept until hit, throws saved: works, 10 of 30
  pulls to 40% (3), first wave let go 51 of 61. Missed: no hammer on 26 of 61 first carriers.
- r54 (446), Soul Rip stopped by feral druids, healers' fights at 75 and 60%, area stuns counted for all they reach: at 25h it works, a
  Val'kyr stands still a median 6.3 s in the first wave and 5.0 s later, 65 of 77 freed in the first wave. 25n: lost Harvests 24
  of 75 (25 of 78), so no fall in all, but what it changed works: druids back 4 of 4 (2 of 8), healers 6 of 14 (3 of 11), paladins 3 of 3. Now
  hunters (4 of 9 back) and warlocks (3 of 7) lose. A Val'kyr stands still 6.5 s, then 5.3 s (4.1; 4.0), 355 of 375 passengers lived (335 of 381).
  It stays.
- r55 (447), a step a group in phase one, the first winter's side, the way out: three of its outs are met at 25h (window 242), see round 55.

**Ideas tried and rejected** (more in the boss doc's Duties, the older ones at the end of `history/the-lich-king.md`):

- The heal hold for a tank in phase three (reasoned): its stack walk is the side flip away from Vile Spirits.
- Predicted saves in phase three (r52, reasoned): they would spend the externals and buttons kept for Soul Reaper.
- A strong save after a lost Harvest (r49): a tank dead after 14 of 16; after 15 of 18 without it.
- Another order of Val'kyrs (replayed, r53): 34 to 37 of 66 let go in time against 35; spread evenly 19.
- Shields first for a Vile Spirit's target (measured, r54): 34 of 82 dead were one, about 13 saved in 30 pulls.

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
healer inside the sword (round 50); balance druids and holy paladins beside the warden (round 54).

## Round 55 (phase one: each group steps for itself, and leaves for the first winter by itself)

**Result at 25h** (window 242, 30 pulls on `3a9b15526`): no kill, median wipe at 54.5% (46.5% in window 240). He falls faster, 70% at a
median 2:55 (3:00), but the Shamblings outlive phase one:

| Figure | Window 240 | Window 242 | Out |
|---|---|---|---|
| deaths in phase one | 9 | 23 | 13 |
| dead to a Shambling's Shockwave past its victim, phase one | 3 | 10 | 5 |
| third Shambling dead by the winter | 15 of 30 | 2 of 30 | |
| second Shambling dead by the winter | 27 of 30 | 20 of 30 | |
| leftover Shamblings in the winter; dead to them there | 24; 0 | 42; 27 | 23 pulls |
| pulls missing `386 front`; `386 two dead` | 9; 3 | 18; 11 | |
| dead before the first Val'kyr wave | 49 in 12 pulls | 66 in 12 | |

The plague jumped from one Shambling to the next 116 times (150) and to a raider 137. Read, not proven: the middle steps alone now, so
it ends up in the held Shamblings' fronts, and the plague finds a raider before the next Shambling. The steps are the user's (447), so
round 56 keeps them and fixes where the Shamblings face and stand; the way out (5) comes out if that is not enough.
25n: no ring step, 70% at 2:06 (2:15), 2 deaths in phase one (3): met.

**Read:** no new pulls. The replays run on the 30 pulls at 25h of `94dc0dac7` and the 30 at 25n of `aeb1f818d`, every design. Built from
`plans/the-lich-king-r55-positions.md` (decision 447); round 54 is built beside it and starts at phase two.

**Rounds before:** 53 has no pulls yet, nothing of it changed. 51 and 52, on `aeb1f818d` at 25n: both stay (State, Fixes in place).

**Root cause:** `TakeNewTrap` moved one row for all three groups. A trap within 10.5 yd of any place moved everyone a drawn stop on, 14 to
30 yd: 57 of 328 traps moved one group only, 143 of 312 in the replay. The end place at 240° had to be reached on his health too, so
25n, which has no traps, walked nine stops for nothing: 8.6 walks and 136 yd a raider.

**Built** (one code path, every size; nothing reads the difficulty):

1. *A step a group* (`Jobs/LichKingRound.cpp`): the fouled one takes the place with the fewest raider yards; the limits are in the boss doc.
   The healers' wait goes by his step, a trap is walked off for any group's.
2. *The inner place follows its Shamblings*, on steps and between them.
3. *The health walk, the end place and the warlocks' circle are gone.*
4. *The first winter's side* is the allowed one nearest him (`PickFirstSide`); groups, gaps and the walk aside hang off it.
5. *The way out* (`Jobs/LichKingWayOut.cpp`): a third of the camp goes when its run is due, a free tank with a leftover 11 to 14 s ahead
   with a healer, by a waypoint round the raid, given up once a trap lands within 6 yd of it. Its gap is the first winter's only.

Who walks and why: a group whose place a trap fouls, as the throw kills; the camp and the free tank to r 54 to 62, as the winter does.

**Where the build differs from the plan:**

- The first aside spot at side ± 80°, r 38, is up to 46 yd from the camp at (240, 8), whose healers reach 41.5: it is pulled to 36 yd from
  there, on the side of the free tank's gap.
- Between steps the inner place stays within 32 yd of the middle, not 36, so healers keep the free tank in reach; the replay gives the
  same figures.
- The free tank's way out with rule 2 in it sweeps 8.1 raider-seconds at 25h, not 5.0; straight across 21.

**Reader:** `--round` gives a step list a group, who set off ahead of 70% and the side; `386 steps` asks a step only of a fouled group,
`386 end` wants 90% of ranged and healers on the side as Remorseless Winter lands; `--aims` and `--window` have a line for the round.
Older traces show no step.

**Next pulls must show** (30 at 25h; `--window`, the page's walking tables):

| Figure | Before | Aim | Out |
|---|---|---|---|
| walks a raider, phase one | about 8 | 6 | 7.5 or more |
| yards of a ranged's stand walks | 147 | 95 | 125 or more |
| damage on him a second, phase one | 220k, 70% after 183 s | 225k, 179 s | under 220k |
| deaths in phase one; to Shockwave | 8; 2 | 8; 2 | 13; 5 |
| plagues that ended on no add | 9 of 167 | 9 | 16 |
| Remorseless Winter hits | 11 | 5 | 12 |
| pulls with a leftover Shambling | 17 | 17 | 23 |

If only the last two fail, 5 comes out and 1 to 4 stay. At 25n (before: 70% 135 s after the pull, 3 deaths by then): no ring step at all
and neither figure worse.

Half the walks is out of reach at 25h: about 7 of 11 traps fall on the middle. The replay cannot show trap hits, kills or damage, and
shows time in Shamblings' fronts far too low (1.7 against 15.4 raider-seconds recorded), so Shockwave is the risk to look at first.

**If it fails:** deaths to Shockwave up: `386 front`, and `--round` for steps of the middle toward the inner place. Remorseless Winter up:
how long ahead the camp left in `--aims`; its spare is 2 s.

**Places** (x, y at z 840.857; every pick asks the live floor, navprobe has not seen these):

| First winter's side | gaps, r 62 | aside, free tank at 12.75; at -12.75 |
|---|---|---|
| 30 | (549.16, -2082.57), (562.84, -2106.27) | (492.20, -2096.36); (528.01, -2153.74) |
| 45 | (536.71, -2072.22), (556.07, -2091.58) | (484.38, -2098.98); (532.78, -2145.62) |
| 60 | (522.02, -2065.45), (545.72, -2079.13) | (477.13, -2103.49); (535.22, -2137.03) |
| 75 | (506.06, -2062.71), (532.50, -2069.79) | (470.90, -2109.89); (535.50, -2128.49) |
| 90 | (489.95, -2064.19), (517.31, -2064.19) | (466.26, -2118.08); (533.85, -2120.41) |
| 105 | (474.76, -2069.79), (501.20, -2062.71) | (465.77, -2127.97); (530.53, -2113.11) |
| 120 | (461.54, -2079.13), (485.24, -2065.45) | (467.92, -2137.66); (525.77, -2106.83) |
| 240 | (485.24, -2183.87), (461.54, -2170.19) | (531.46, -2148.41); (469.15, -2112.43) |
| 255 | (501.20, -2186.61), (474.76, -2179.53) | (534.66, -2139.91); (465.77, -2121.35) |

**Questions:** none new.

**Shared code:** none.

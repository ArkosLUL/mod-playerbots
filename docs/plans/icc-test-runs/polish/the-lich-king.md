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
measures 402, 403, 410, 413, 414, 416, 423, 433, 445, 447 and rounds 48 to 58, then what the heals ahead cost (424); `--window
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
`bffe98533` (rounds 56 and 57); 58 has no pulls yet.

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
- Vile Spirits come 20 s after the second Quake, then every 30 s, landing 15 s later; a Soul Reaper 40 s after it,
  then every 30.5 s, so one falls in nearly every landing.
- Phase three at 25n starts at a median 8:19 with 39% left. Harvest Soul comes 14 s after the second Quake, then every 75 s, so the second and fourth 7-9 s after a Vile
  Spirits cast: six ticks of 11.6k on 27k health, then up to 60 s inside. A lost one
  triples his swings for 15 s, 47k to 154k on a tank's 61k: 15.8 deaths a minute, else 2.0, 3.3 with one tank.
- Inside the sword: the warden has 252k, Terenas 315k, healing himself 5k a second. Soul Rip is an 8 s channel, 180k in all,
  first at 12-15 s, then 23-27 s later; dealers win at 35-50 s, priests at a median 55 of the 60. A dealer with a stop
  wins 43 of 43, one without 2 of 11.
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

**Compositions on `bffe98533`** (30 pulls a size, 10 a design):

| 25h | Wipes: sixth death, his health then | He would die at |
|---|---|---|
| A | 6:58, 59% | 17:12 |
| B | 7:43, 53% | 16:31 |
| C | 7:19, 56% | 16:17 |

25n: 8 kills in 30 (7 on `3a9b15526`: A 3, B 0, C 4).

**Open failures** by cost (`bffe98533`, 30 pulls a size; 25n's 3, 4 and 8 on `be4cc1a46`):

1. 25h, too slow even with nobody dead: 149k a second would make the Berserk. The dealers lack 0.8 to 1.2M a Val'kyr from wave two on (r58).
2. 25h, Val'kyr drops: 13.8 a pull, 269 of 678 let go in time; the first wave 77 of 84, wave two 1.28 of 3 alive (r58). Her health stays (443).
3. Vile Spirits, 25n: Spirit Burst 8.3 deaths a pull, mostly two bursts within 3 s; no fix found.
4. Soul Shriek, 25n: 55 dead in 13 pulls, 7-8 to single casts in three (the doc's Known gaps).
5. Lost Harvests, 25n: 23 of 84, 12 in the drain, 11 inside, 6 of them restoration druids; a tank dead within 20 s of 21. The drain comes next at 25n.
6. Infest, 25h phase two: 1.34 deaths a minute, 110 of 145 in a carry (r58).
7. Leftover adds in a carry, 25h (r58, 455).
8. Raging Spirits, 25n: 19 dead in the second winter with two thirds up; first swings 16 of 187.
9. Val'kyr drops, 25n: 342 of 375 let go in time.
10. Phase one, 25h: 10 dead in 30 pulls; Shockwaves on the free tank's way out (r58).
11. Third Shamblings at 25h: most outlive phase one and die in the winter.
12. Guide misses, 25h: `386 ghouls`, `233a frenzy` (the saves answer some, the check wants a button), `413 ahead` (74% of 75%), `323 dps` (85%
    of 90%), `386 front`, mostly with no hit: its 5% line is too tight.

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r40 (to 409g): work. Partial: the phase two heal hold, loose adds, ghouls on the death knight, `405 valkyr`.
- Work: r41 to r46 but for 25h's spheres; r47, r48 (433), one camp for the grabs, only a Defile's
  target runs, the free tank on the Vile Spirits. Missed: one line at 25n (47%), bursts on three or more, first swings.
- r49 (433's 9), the Harvest Soul won inside, its victim kept through the drain, the strong save in Soul Reaper's haste, the
  second winter's side measured from the raid; r50, a wave kept open until its spirits are born, a second stop for death
  knights and shadow priests; r51, the crossing at the cast before a Harvest Soul, the drain's healers standing, a Val'kyr
  wave finished past 41%, a Defile target breaking its cast: work. Missed: lost Harvests.
- r52 (443), heals ahead on his tank in phase three, the free tank taunting Vile Spirits that fly past: works. Missed: bursts.
- r53 (445), Val'kyrs shot before the grab, a hammer each, a fresh Shambling kept until hit, throws saved: works.
- r54 (446), Soul Rip stopped by feral druids, healers' fights at 75 and 60%, area stuns counted for all they reach: works. Missed: lost Harvests.
- r55 (447), a step a group, the first winter's side, the camp's way out: work. Its free tank's way out: mended in r56.
- r56, that way inside healers' and hunters' reach, the winter plague cured at once: works; its Shockwaves mended in r58.
- r57, Soul Rip stopped by beast mastery and survival hunters, warlocks and holy paladins: works. Its Cyclone is out (r58).
- r58, no fire on a Val'kyr past 50 yd, cooldowns kept for Infests in a carry, Bloodlust in wave two, leftovers at the camp, the way
  out after a Shockwave: no pulls yet.

**Ideas tried and rejected** (more in the boss doc's Duties, the older ones at the end of `history/the-lich-king.md`):

- The heal hold for a tank in phase three (reasoned): its stack walk is the side flip away from Vile Spirits.
- Predicted saves in phase three (r52, reasoned): they would spend the externals and buttons kept for Soul Reaper.
- A strong save after a lost Harvest (r49): a tank dead after 14 of 16; after 15 of 18 without it. Every cooldown, the tanks in turn or
  kiting (replayed, r57): 1.6 of 20 kept at best.
- Another order of Val'kyrs (replayed, r53): 34 to 37 of 66 let go in time against 35; spread evenly 19.
- Shields first for a Vile Spirit's target (measured, r54): 34 of 82 dead were one, about 13 saved in 30 pulls.
- The free tank leaving with the raid (replayed, r56): 51 raider-seconds in Shamblings' fronts against 11.
- Cyclone on Soul Rip (measured, r57): 0 of 6 restoration druids back.
- A stun, or another side, for the Shockwave as the free tank sets off (r58, reasoned): no melee stunner near, those hit stand where it starts.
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
455: the free tank keeps leftover adds at the camp while he is dragged, with healers in reach, never his holder (r58).
Every mechanic is polished until bots do it in every pull.

**Open questions:** (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50); siphoners from 12 up instead of 6 (round 58).

## Round 58 (25h, the Val'kyr phase: five changes from the researched plan)

**Plan:** `plans/the-lich-king-r58-tactics.md`, read off 60 pulls at 25h, 30 on `a5e750673` and 30 on `bffe98533`. No pull of this round yet.

**Verdict on r56** (`a5e750673` against `3a9b15526`, 25h): deaths before the first wave 66 to 34, into phase two 2.1 to 0.7 a pull, Shriek hits
there 2.5 to 0.5, first wave lived 54 of 77 to 67 of 76, free tank dead before phase two 6 pulls to 4. Its back-outs were met there on phase one's
dead (31, out 14) and Shockwave deaths past the victim (21, out 6). On `bffe98533` those are 10 and 5, and 4 of its Shockwaves
into the raid came on the way out, so it stays and change 5 mends it.

**Verdict on r57** (`bffe98533`): 25n 8 kills (7). Beast mastery, survival and warlocks back 9 of 9: stays. Restoration druids 0 of 6:
Cyclone goes out by its back-out. Holy paladin 1 of 1: the Hammer stays. Lost Harvests 23 of 84 (aim 16, out 24), dead in the drain 12 (flag 8, a later
round), tank deaths after a lost one 21 (flag). Intimidation on Vile Spirits 0. At 25h it holds a Val'kyr 0.7 s longer and frees no
more: 1.99 a wave with 14 dealers, 1.95 before. Stays.

**Picked, 25h:** he would die at 16:17 to 17:12 even with nobody dead. From wave two on each Val'kyr lacks 0.8 to 1.2M at 47 yd; damage is short, not aim.

**Root cause and change,** one commit each, all sizes and difficulties, one code path:

1. `cdde52739`, `Jobs/LichKingValkyrs.cpp` `PickFocus`: nobody is called onto a carrier over 50 yd from C; a let-go there kills anyway. With none
   inside, they hit him (ranged the siphoners while more than 6 are up) and the damage cooldowns wait. Replayed: 1.1M a pull more on him, no life lost. The plan's other half, siphoners from
   12 up instead of 6, is **not built**: decision 433's pick 6 says "more than 6" and has no `(lane may tune)`.
2. `842fb9a40`, `Jobs/LichKingInfest.cpp` `DealCover`: the next ready cooldown went on every Infest, so by wave three none was left. Phase two now:
   always one in a carry, also when it starts during the 2 s cast; in the calm only with two ready by the next Infest. Shortest cooldown first.
3. `969124397`, new `Jobs/LichKingLust.cpp`, row `wave lust` over the heals ahead: Bloodlust waits for wave two where a wave needs more than the dealers do in 21 s (25h
   only at this gear), later waves with 14 dealers, else phase three. Let go in phase one from 90 s on if the pace puts 70% past the fourth
   Shambling's summon at 3:16; replayed, 1 to 6 of 60 pulls.
4. `83aac1e7b`, `Jobs/LichKingStack.cpp`: while he is dragged, the free tank with a leftover on it stands on the leftover spot laid from the camp,
   stepping toward the healers until 2 are within 38 yd (455). Its stand moves a median 15 yd, so it walks less.
5. `64e3d05fe`, `Jobs/LichKingWayOut.cpp` `ShockwaveNear`: with a Shockwave due within 8 s the free tank waits for it, 6 s at most. In all three bad
   ones it had just set off. Replayed on 60 pulls: Shockwaves in the walk's first 8 s 33 to 12, 43 pulls wait, a median 5.1 s.

`e0eddeab0`: Cyclone out of `StopRip`, `StopKnown` and `BreakForRip`.

**Reader** (`8634c4c4a`): `--aims` has four new phase two lines, `--guide` `lust` takes a kept one. "Before" below is that reader on `bffe98533`.

**Next pulls must show** (30 at 25h, `--window`; the last row at 25n):

| Change | Figure | Before | Aim | Out |
|---|---|---|---|---|
| all | median wipe; sixth death | 51%; 7:26 | 49%; 7:45 | none alone |
| 1 | health carriers lost past 50 yd, a pull | 1.63M | under 0.3M | over 1M, or first wave lived under 64 of 84 |
| 2 | Infests in a carry covered, 12 or more alive | 46% of 209 | 70% | under 55% |
| 2 | Infest deaths, 12 or more alive, phase two | 145 | 125 | over 160 |
| 3 | passengers alive in wave two, of 3 | 1.28 | 1.75 | under 1.45 |
| 3 | first Bloodlust in wave two | 0 of 30 | 24 | under 15 |
| 3 | 70%; pulls with a fourth Shambling | 2:56; 0 | 3:07; 1 | 3:15; 4 |
| 4 | dead to a leftover's Shriek or Shockwave in a carry | 8 | 2 | over 6, or 2 free tanks dead with one on them |
| 5 | Shockwaves into the raid on the way out | 4 | 2 | over 6 |
| 5 | free tanks caught by the first winter | 0 | 0 | 2 |
| Cyclone | 25n kills; lost Harvests | 8; 23 of 84 | 8; 20 | 4 kills or fewer |

**Out alone:** 1 by `LOST_R`; 2 by `CoverSpared` returning true; 3 by `WaveNeedsLust` returning false; 4 by `campLeftover`; 5 by `ShockwaveNear`.

**Places:** none new; the camp's leftover spot is the one it holds undragged. **Shared code:** none.

**Siphoners from 12 up instead of 6** (461, the user's yes; window 254, 30 pulls at 25h on `cd3671c36`, against window 251):

| | 251 | 254 |
|---|---|---|
| Median end; best | 50.5%; 40% | 47.0%; 39% |
| His loss a second between waves, 7 to 9 up, 14 or more dealers | 96k | 144k (aim 130k, out under 100k) |
| Life Siphon deaths, 12 or more alive; all | 10; 70 | 14; 104 (out over 25 of the first) |
| Infest deaths in phase two | 220 | 194 |
| Passengers alive in waves one, two, three | 2.36, 2.04, 1.36 | 2.46, 1.92, 1.33 |
| Dropped past the edge a pull | 10.1 | 12.4, as the raid sees more waves |

It stays. 463's second round takes the limit away.

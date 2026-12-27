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
measures 402, 403, 410, 413, 414, 416, 423, 433, 445, 447 and rounds 48 to 59, then what the heals ahead cost (424); `--window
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
`cae373483` (round 58); 59 has no pulls yet.

**Fight model** (builds `71cd04ca2` to `aeb1f818d`):

- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about 12 yd/s; nearer, he stays.
- His swings land 0.21 a second on a tank facing him, 0.36 on one with its back to him; at 25h a median 41-47k, p90 56-63k, 1.7-1.9 s
  apart, in phase two 38k and up to 65k, 0.94 s apart with Soul Reaper's haste, whose delayed hit is 44k, up to 84k.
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
- A Vile Spirits wave costs the raid 175k damage, 73k of it the soaker's; a spirit has 260k health, a wave 2.6M. The first is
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

- Shockwaves of one Shambling come 20.1-24.8 s apart. Defile comes 38 s after a Quake, then every 32.5 s, up to 6 s late, moved to 5 s after a Val'kyr wave it
  would meet, and at once after a heroic Frostmourne.

**Compositions on `cae373483`** (30 pulls a size, 10 a design; wipes: sixth death, his health then):

| | 25n kills (clean) | 25n wipes | He dies at | 25h wipes | He would die at |
|---|---|---|---|---|---|
| A | 5 (0) | 9:19, 30% | 13:35 | 6:56, 57% | 15:55 |
| B | 3 (3) | 9:45, 28% | 12:53 | 8:07, 53% | 16:26 |
| C | 4 (1) | 8:34, 39% | 12:36 | 8:15, 53% | 16:49 |

**Open failures** by cost (`cae373483`):

1. 25h, too slow even with nobody dead (Berserk 15:00). The dealers lack 0.8 to 1.2M a Val'kyr from wave two on.
2. 25h, Val'kyr drops: 10.2 a pull (13.8), 261 of 585 let go in time; waves one to three 2.36, 2.04 and 1.36 of 3 alive. Her health stays (443).
3. Vile Spirits, 25n: Spirit Burst 7.8 deaths a pull, two or more bursts within 4 s on healthy members. Only the question of r59 is left.
4. Lost Harvests, 25n: 19 of 86, 7 in the drain, 12 inside, 4 of them restoration druids (r59); a tank dead within 20 s of 12.
5. Infest, 25h phase two: 162 dead, 100 in a carry; no cooldown is ready for more.
6. Raging Spirits, 25n: 2.7 dead a pull, nearly all after the sixth death; Soul Shriek 36 dead (the doc's Known gaps).
7. Shockwaves on the way into the first winter: 19 dead at 25n, 17 at 25h (r59).
8. Defile targets carried back into the raid: a wipe at 25n, 31 dead at 25h in 4 pulls (r59).
9. Phase one, 25h: 15 dead in 30 pulls. Third Shamblings: 26 of 27 leftover ones die in the winter.
10. Leftover adds in a carry, 25h: 10 dead, 4 of them with the free tank at the camp (455).
11. Guide misses, 25h: `386 ghouls`, `233a frenzy` (the saves answer some, the check wants a button), `413 ahead` (72% of 75%), `323 dps` (87%
    of 90%), `386 front`, mostly with no hit: its 5% line is too tight.

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r48 work, but for the phase two heal hold, loose adds, ghouls on the death knight, `405 valkyr`, 25h's spheres, one line at 25n
  (47%), bursts on three or more and first swings.
- r49 to r54 (the Harvest Soul won inside, a wave kept open until its spirits are born, the crossing at the cast before a Harvest Soul, a Defile target
  breaking its cast, heals ahead in phase three, Val'kyrs shot before the grab, area stuns): work. Missed: lost Harvests, bursts.
- r55 to r57 (447's step a group, the first winter's side, the way out inside healers' and hunters' reach, more classes stopping Soul Rip): work.
- r58, no fire on a Val'kyr past 50 yd, Bloodlust in wave two, leftovers at the camp: work. Its saved cooldowns and its wait for a Shockwave are out (r59).
- r59, no way back into the raid for a Defile's target, a stone for the druid: no pulls yet.

**Ideas tried and rejected** (more in the boss doc's Duties, the older ones at the end of `history/the-lich-king.md`):

- The heal hold for a tank in phase three (reasoned): its stack walk is the side flip away from Vile Spirits.
- Predicted saves in phase three (r52, reasoned): they would spend the externals and buttons kept for Soul Reaper.
- A strong save after a lost Harvest (r49): a tank dead after 14 of 16; after 15 of 18 without it. Every cooldown, the tanks in turn or
  kiting (replayed, r57): 1.6 of 20 kept at best.
- Another order of Val'kyrs (replayed, r53): 34 to 37 of 66 let go in time against 35; spread evenly 19.
- Shields first for a Vile Spirit's target (measured, r54): 34 of 82 dead were one, about 13 saved in 30 pulls.
- Cyclone on Soul Rip (measured, r57): 0 of 6 restoration druids back.
- A stun, or another side, for the Shockwave as the free tank sets off (r58, reasoned): no melee stunner near, those hit stand where it starts.
- The free tank waiting out a Shockwave before the way out (measured, r58): he then leaves with the camp, 5 to 19 dead at 25n.
- Raid cooldowns saved for Infests in a carry (measured, r58): none is ready for 84 of 87 uncovered ones, the calm's dead 35 to 62.
- A looser stand against Spirit Bursts (replayed, r59): 0-7% fewer hits. Ranged keeping one Vile Spirit to its death: 3-7%.
- Cancelling Killing Spree on a Defile's target (r59): the core takes it for a harmful spell and refuses a player that too.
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
460: Bloodlust stays at the second Val'kyr wave. 461: ranged leave siphoners alone until more than 12 are up (window 254: stays, its table at the
end of round 58 in `history/the-lich-king.md`). 463: the four Val'kyr study proposals, one round each in its order, the first as round 60.
Every mechanic is polished until bots do it in every pull.

**Open questions:** (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50); ranged off the Vile Spirits (round 59).

## Round 59 (25n's phase three; round 58 judged at 25h)

**Read:** `cae373483`, 30 pulls at 25n and 30 at 25h, against the 60 of `bffe98533` and the reports of both.

**25n, 12 kills** (A 5, B 3, C 4; 8 before), the sixth death of the wipes at 9:19, 9:45 and 8:34 with him at 30, 28 and 39%. What broke the 18:

| Wipes | Cause | Answer |
|---|---|---|
| 4 (631_75, 79, 84, 90) | a Shockwave on the way into the first winter, 3-4 dead each | change 5 out |
| 3 (631_78, 88, 89) | the restoration druid dies inside the sword 66.4 s in and gives him Harvested Soul; the next Harvest comes 7.5 s later, its victim takes 27-30k a tick, both tanks die | stone |
| 1 (631_77) | a Defile carried back onto 24 members | Defile |
| 3 (631_74, 76, 86) | a victim dead in the drain, every save on cooldown | none: 37 of 38 with a save lived |
| 7 | Spirit Bursts, two or more within 4 s on members at 85% or more | question |

**Verdict on r58, 25h** (no kill, median end 50.5% against 51.0; sixth death A 6:56, B 8:07, C 8:15 against 6:58, 7:43, 7:19):

1. Past 50 yd: 0.96M a pull (1.63M, aim 0.3, out over 1M), 68 of 84 first passengers alive. **Stays.** Still going there: damage over time and
   its procs, Death and Decay, poisons and seals of the melee, and pets (862 s of aiming in 30 pulls).
2. Cooldowns for a carry's Infest: 53% covered (out under 55), 162 dead (out over 160). **Out.** 84 of 87 uncovered ones had none ready: order can't
   make more, and the calm's dead rose from 35 to 62.
3. Bloodlust at wave two: 26 of 30, 2.04 passengers (aim 1.75), 70% at 3:02, a fourth Shambling in 1. **Stays.**
4. The free tank at the camp: by the count it was set on, every Shriek and Shockwave in a carry, 10 dead (8 before, aim 2, out over 6), so its back-out is met.
   6 of the 10 came with him elsewhere and the add on somebody else (631_35, 631_44). With him there it is 17 casts, 13 hits, **4 dead**, none by a Shockwave.
   **Stays** on those 4, and the figure is now that count. Not mended: 3 of the 4 (631_59) died as he led a spirit he had just taunted from 27 yd off through the camp, 1 after a spirit had left him for the other tank.
   Neither is the place's fault, and one pull each is too little to lay a way round from.
5. The wait for a Shockwave: 7 into the raid on the way out (out over 6). **Out.** They come 20.1-24.8 s apart, so a wait begun at 12 s ends at 18 without
   one, and he leaves with the camp: 5.9 to 1.2 s ahead of 70% at 25n, 15 of the 19 dead in the 18 pulls he led by under 1 s.
6. Cyclone out: 12 kills at 25n. **Stays out.**

**Changes,** one commit each, every size and difficulty:

1. Defile. 7 of 1,316 in 120 pulls landed on five or more within 7 yd; in 6 the target's own ability had carried it back: Killing Spree (3 of the 3 rogues
   targeted in one), and `edge cast`, which knows no Defile, by Demonic Circle: Teleport (2) and Disengage (1). `EdgeDuty` casts nothing home while the bot is the
   target. `IsLkSpreeHeld` holds Killing Spree from 2.5 s before a Defile is due to 9 s after or its landing. Against 1,316 casts the clock is 0.1 s early to
   6.3 s late, but for one 25 s off; it holds 94 of 738, all 3 bad ones among them. The core refuses to cancel the spree (its second effect takes enemies), so none is cancelled.
2. The stones: main tank, then a paladin, a druid, the rest (`StoneSlot`). It was a paladin and a discipline priest. Out of the sword at 25n on both builds: druids 0 of 10, priests 12 of 15.
3. Round 58's 5 and 2 back out.

**Reader:** `opens` counts only casts with the free tank at the camp; `--aims` has the Defiles landing on five or more with what moved the target, and
whom he got Harvested Soul from. `--round`'s first camp stand is mostly the free tank's own healer, who leaves with him: that is why "the camp also left later".

**Replayed and dropped:** a looser stand against Spirit Bursts, 5 yd bursts 0-7% fewer hits, 6 yd up to 23% in one pull; ranged keeping one spirit to its death, 3-7%.

**Next pulls must show** (30 a size, `--window`):

| Change | Figure | Before | Aim | Out |
|---|---|---|---|---|
| Defile | landed on five or more, moved by its own ability | 25n 1, 25h 4 | 0 | 2 in either size, or Killing Sprees at 25n under 5.5 a pull (6.6) |
| stone | Harvested Soul from a healing druid, 25n | 4 | 1 | 3; or healing priests back under 7 in 10 |
| 5 back | dead to Shockwaves in the first winter, 25n | 19 | 6 | over 12: look again |
| 5 back | Shockwaves into the raid on the way out, 25h | 7 | 4 | over 7: look again |
| 2 back | Infest dead in phase two, 12 or more alive, 25h | 162 | 145 | over 180: look again |
| r58's 4 | dead at the camp to a leftover's cone, 25h | 4 | 4 | over 6 |
| all | kills, 25n | 12 | 15 | none alone |

**Out alone:** `IsLkSpreeHeld` returning false; the target's test in `EdgeDuty`; the `stable_sort` in `StoneSlot`.

**Places:** none new. **Shared code:** none.

**Question:** ranged damage dealers stop shooting Vile Spirits and stay on him. They spend 16% of phase three aiming at them, a median 1.2 s on each, and killed 8 of
1,848. Staying on him gives him 0.2-0.3M more a wave, 9-13% more damage: he dies 25-35 s sooner, about one wave fewer. A target order, so not mine. Recommended:
yes, back if Spirit Burst deaths a wave rise by a fifth.

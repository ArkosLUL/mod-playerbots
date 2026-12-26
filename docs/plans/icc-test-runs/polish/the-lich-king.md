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
measures 402, 403, 410, 413, 414, 416, 423, 433, 445 and rounds 48 to 54, then what the heals ahead cost (424); `--window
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
50's at 25h, `94dc0dac7`, 30 pulls each. Rounds 43 to 52 are settled, 53 and 54 have no pulls yet.

**Fight model** (builds `71cd04ca2` to `aeb1f818d`):

- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about
  12 yd/s; nearer, he stays.
- His swings land 0.21 a second on a tank facing him, 0.36 on one with its back
  to him; a median 41-47k at 25h, p90 56-63k, two in a row 1.7-1.9 s apart took
  13 of 19 main tanks there, before `lk.ahead`. Phase two: a median 38k and up to 65k
  at 25h, 1.86 s apart, 0.94 with Soul Reaper's haste, whose delayed hit is 44k, up to
  84k. A player backs up at 4.5 yd/s, runs at 7; the move code takes a re-issue to one spot
  in the other direction only once the last move is cleared.
- Phase one (386): one walk round the ring, three lines stepping together (stops
  in the doc's Layout). Shamblings spawn in a 15 yd disc 15 yd in front of him,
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
- r53 (445), Val'kyrs shot before the grab, a hammer each, a fresh Shambling kept until hit, throws saved: no result yet.
- r54 (446), Soul Rip stopped by feral druids, healers' fights at 75 and 60%, area stuns counted for all they reach: no result yet.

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
350, 371, 373. 386's ring walk, its ghouls on a DPS death knight. 390: the holder faces him on every
step, no Distracting Shot. 402: a trap is walked off towards the next place; four ranged on spheres, the rest on the
leftover (lane may tune); the stop at 71% (lane may tune) for Infest. 403: ranged help on a Shambling (lane may
tune), no pet on him or a sphere in a winter. 405: no cheats. 409g: a dropped bot dies as a player does. 410:
three tight winter groups, the spirit tanks in the gaps, the free tank on its Shambling first (radii and bearings
within 5 yd, the split and the guards lane may tune; groups further apart or a fourth asked first). 412: hunters
misdirect a fresh Shambling, then each spirit. 413, 414: predictive healing in phases one and two (floor, lead, return
health lane may tune), a leftover Shambling before any spirit; spheres from 28 yd at 25h (lane may tune). 416: every
damage dealer on one Val'kyr, a healer's first, damage cooldowns kept for the waves (when in one lane may tune).
423: one melee keeps a stun for a Shockwave while the raid runs past. 424: the shared prediction fixed. 433: the
study's picks 1 to 13 and 15 to 17, of which 1, 2, 3 and 10 are r46's, 4 to 7 r47's (5 replaces 86, 146
and 173, 7 replaces 416's follow for ranged and healers), 16 and 17 r48's, 9 r49's and 8, 11, 13 and 15 later rounds';
12 changes
402's 90% threat stop and comes in a round of its own; 25h judged by how far it gets, 25n by kills. 443: the Val'kyrs
keep their 1.3 health modifier; the free tank may taunt Vile Spirits that fly past him (94 still bars Army of the Dead, stuns
and knockbacks on them); heals ahead of the hits on his tank in phase three too (both r52's). 445: everyone alive as the
first Val'kyrs come at 25h, and more speed after the first let-go (r53). 446: area stuns on
all three (r54). 447: phase one's groups step each for itself (r55).
Every mechanic is polished until bots do it in every pull.

**Open questions:** (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50); balance druids and holy paladins beside the warden (round 54).

## Round 54 (25n: fights won inside the sword, area stuns on every Val'kyr they reach)

**Read:** the 30 pulls at 25n of `aeb1f818d` (rounds 51 and 52 together), 10 a design, and the 30 of `748899009` (round 51 alone). Healthstones
work since the first (33% of the times under 35% health, 7 before), so part of the change is theirs. Round 53 has no pulls: not judged, kept.

**Verdict on rounds 51 and 52: both stay.**

| Figure (A, B, C) | Aim | Result | |
|---|---|---|---|
| r51 victims dead in the drain | under 1 in 10 | 7 of 78 (1, 2, 4), 6 of 40 on `748899009` | holds |
| r51 lost Harvests | 10 | 25 of 78 (7, 7, 11), 16 of 40 | missed: 18 of them inside |
| r51 a Defile's target caught casting sets off after | 300 ms | 311 ms (737) | holds |
| r51 members a late burst hits | under 1.6 | 1.13, 1.79 on `748899009` | noisy, stays |
| r52 cast heal under way at his big hits, phase three | 50%, out under 35% | 49% (58, 42, 46) | holds |
| r52 his tank dead there with the raid up | 15, out: no fall | 44 (7, 17, 20), 36 before | its out is met, see below |
| r52 bursts on a tank before the next cast | 85% | 80% | short |
| r52 Spirit Burst deaths a pull | under 6, out over 9 | 7.7 (6.4, 8.7, 8.0) | short |
| r52 free tank dead by a burst | out over 1 in 8 waves | 8 of 161 | holds |
| r52 healers caught casting ahead | out at 3 | 1 | holds |

33 of the 44 tank deaths come within 20 s of a lost Harvest, a median 8.6 s after it, while his swings are tripled: no heal answers those, so
the deaths don't show the heals ahead failing, and they stay.

**Root causes:**

- *Druids can't stop Soul Rip.* Back out of the sword: 2 of 8 feral and balance. Dire Bear Form can't be cast from cat or moonkin form (attribute
  0x10000), so the `bear` duty failed until something else took the form off. That was Innervate for a healer 400 yd away, whose
  prerequisite is caster form: two ferals changed form every 1.6 s for the whole fight. Balance druids stood out of Bash's reach.
- *Healers run into the 60 s.* 3 of 11 back, the priests at 57-59 s. They healed Terenas to 98% and again under 80%. A model
  fitted to 46 returns of damage dealers (off by 2.9 s) and the priests ends 2.5 s sooner for a priest, 1.7 s for a shaman, at 75 and 60%.
  Paladins did 0.96k a second: Judgement and Shield of Righteousness out of reach, Consecration and Holy Wrath not on the list.
- *Beast mastery hunters* spent Intimidation in the rotation, at 0 and 23 s inside.
- *Area stuns are dealt as if they hit one Val'kyr* (446), and the class rotations cast half of them: 10 of 18 Shadowfuries, 7 of 8 Shockwaves.
- *A's drops:* 29 of 233 with 17 or more damage dealers alive on both builds (B 10 of 243, C 12 of 210): on `aeb1f818d` 5 to 7 of 15
  in wave 5, grabbed 27-30 yd out up to 25 s before the second winter, about 6 in wave 4 after a Defile on the camp, 2 to 3 in wave 3. A deals
  her 173k a second, the others 201-205k, and brings the fewest hammers. No rule of A's own, so the stuns are the fix.

**446's replay** (411 recorded waves; r53's rules, then area stuns counted for all they reach; a radius of 5 or 12 yd changes nothing):

| Waves | Stands still, s a carrier | Let go inside 50 yd |
|---|---|---|
| 25n first | 4.6, then 5.6 | 114, 115 of 117 |
| 25n later | 3.6, then 5.1 | 351, 365 of 405 (A 120, 125; B 130, 134; C 101, 106) |
| 25h first | 5.0, then 5.8 | 22, 25 of 39 |
| 25h later | 4.2, then 5.4 | 19, 22 of 54 |

The analyst's "cannot tell, do not build yet" had no replay. This one holds them longer in both sizes, so it is built.

**Built** (all sizes and difficulties; each comes out alone):

1. *The sword* (`Jobs/LichKingFrostmourne.cpp`, normal's only): a cat's Maim, then out of its form and into bear for Bash; healers at 75 and
   60%, healing while no nuke is ready; three paladin nukes more, idle until question 1 is answered; Innervate and Intimidation held inside, `cat form` while a bear waits on Bash.
2. *Area stuns* (`ElectAreaStun`, `AreaStunCatch`): the doc's Duties. `wave stun hold` keeps the rotation's own for them, not at the push.

Out alone: 1 by its thresholds, `MaimReady` or the blocks; 2 with `ElectAreaStun` and `wave stun hold`.

**Reader:** `freed` on normal is 15% health or less, as only her death frees him there: 346 of 381, where 50.5% counted some carried to the drop. The way
back is split by class, the time standing by first and later waves.

**Next pulls must show** (30 at 25n, `--window`):

| Change | Before (`aeb1f818d`) | Aim | Out |
|---|---|---|---|
| 1 lost Harvests | 25 of 78 | 15 | no fall |
| 1 feral druids back (balance, 1 of 3, waits for question 1) | 1 of 5 | 3 in 4 | 1 in 4 or less |
| 1 healers back | 3 of 11 | half | under 1 in 4: the thresholds |
| 1 his tank dead in phase three, raid up | 44 | 25 | |
| 2 stands still, first wave; later, average | 4.1; 4.0 s | 5; 5 s | under 4 s later |
| 2 passengers alive | 335 of 381 (A 113 of 150) | 350 | under 85% |
| 2 25h: passengers alive, first wave | 51 of 79 | no fewer | fewer |

**Not built:** a shield first for a Vile Spirit's target. Only 34 of the 82 dead off the tanks were one, and it would save about 13 in 30 pulls.
7 of 78 still die in the drain, one cause each. Heroism missing in phase three is Exhaustion until 10:00, which costs little.

**Places:** none new. **Shared code:** none.

**Question 1:** may balance druids and holy paladins walk to 2.5 yd from the warden, as restoration druids do since r49? It is 16 yd, over
the 5 a lane may move a stand. Without it a balance druid has no stop for Soul Rip (1 of 3 back) and a paladin's Judgement, Shield of
Righteousness, Consecration and Holy Wrath don't reach. Recommended: yes; it is one condition in `WardenWalk`.

For the record: a restoration druid loses inside whatever the bots do, as the model ends its fight at 62-65 s with both
Rips stopped.

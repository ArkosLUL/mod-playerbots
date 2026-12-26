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
measures 402, 403, 410, 413, 414, 416, 423, 433 and rounds 48 to 51, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived (decision 177's form: rounds go on while each fix
holds for its own cause) for `winter adds`, `308 plague`, `add tank` and `enrage`, and 323's per-difficulty
back-out (332); 405 and 409g have none. The newest results are `be4cc1a46`'s (round 50, 30 pulls at 25n); rounds 43
to 50 are settled.

**Fight model** (builds `71cd04ca2` to `be4cc1a46`):

- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about
  12 yd/s; nearer, he stays.
- His swings land 0.21 a second on a tank facing him, 0.36 on one with its back
  to him; a median 41-47k at 25h, p90 56-63k, two in a row 1.7-1.9 s apart took
  13 of 19 main tanks there, before `lk.ahead`. Phase two: a median 38k and up to 65k
  at 25h, 1.86 s apart, 0.94 with Soul Reaper's haste, whose delayed hit is 44k, up to
  84k. A player backs up at 4.5 yd/s
  whatever its speed buffs, runs at 7; the move code takes a re-issue to one spot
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
- A Shambling's swing on a non-tank is 30-78k; three up kill about three times
  as fast as two. A stun cancels its 1 s Enrage cast.
- Infest's ticks kill cloth in about 5 s unless healed past 90%.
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
- The last Defile before 40% lands 0.1-13 s before the second winter, 20-30° off his bearing at 22-40 yd with
  the target running sideways, and lies there for all of the walk out.
- Vile Spirits come 20 s after the second Quake, then every 30 s, and land 15 s later; a Soul Reaper 40 s after it,
  then every 30.5 s, so one falls in nearly every landing.
- Phase three at 25n starts at a median 8:19 with 39% left; the five kills came at a median 13:36, 1:24 before the
  Berserk. Harvest Soul comes 14 s after the second Quake, then every 75 s, so the second and fourth 7-9 s after a Vile
  Spirits cast: six ticks of 11.6k on 27k health, then up to 60 s inside. A lost one
  triples his swings for 15 s, 47k to 154k on a tank's 61k: 15.8 deaths a minute, else 2.0, 3.3 with one tank.
- A minute into phase three a kill has 0 dead, a wipe 3; all five kills entered it with one Raging Spirit, 6 of 23 wipes with two.
- A Vile Spirits wave costs the raid 175k damage, 73k of it the soaker's; killing one spirit takes 2.6M. Its first spirit is
  there 1.3-2.9 s after the cast; they wake 16.5 s or more after it and burst mostly 22-32 s after it, a fifth after the
  next cast, the last a median 1.0-1.2 s and 90% within 3.4 s after that one. Crossing to the other side takes 8 to 9 s.
- A carrying Val'kyr flies at Z 845-846, a median 57 yd out: ranged reach her
  from 39.5 yd (3D), melee from the edge until she is about 51 yd out. She flies to the drop
  spot nearest the grab (1,527 of 1,531 flights; the ten are in the doc's Duties). At the edge
  she lets go 64-68 yd out; the script's Z 700 kill ends a player's fall 4-9 s
  later, immune or not. Killed (normal) or at half (heroic) she lets go nearer in,
  at 49-54 yd over the platform's rim wall (floor read at Z 818-838). Three grabs 1 s
  apart, each hanging 3-7 s, then about 3 yd/s slowed: an unfreed carry lasts 21 s at 25h. One has
  3.89M there (1.3 modifier) and 1.00M at 25n; 15 dealers on foot do 165-190k a second on the called one. The first grab comes
  86-93 s after his 70%, 23.8-26.7 s after the Quake cast.
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `be4cc1a46`** (30 pulls at 25n, 10 a design):

| 25n | Kills, clean | Wipes: sixth death, his health then | Phase three | Spirit Burst deaths a pull; past the edge |
|---|---|---|---|---|
| A | 3, 3 | 8:59, 38% | 10 of 10 | 4.0; 17 |
| B | 2, 0 | 9:31, 31% | 10 | 8.6; 5 |
| C | 0, 0 | 9:51, 32% | 8 (two Defile wipes at 53 and 54%) | 9.9; 8 |

C's roster lacks no class or duty the others have: 0 of 10 is within chance at 5 of 30.

25h (`360f5758b`): best 40%, median 53%; it waits for the answer on the Val'kyrs' health.

**Open failures**, ranked by what they cost (25n on `be4cc1a46`; `--guide` misses are `b41aa01fd`'s, 25h; 25n of 30):

1. Lost Harvests, 25n (r51): 18 of 71, a tank dead after 15, the start of 10 of 25 wipes. 10 die in the drain, 8 inside.
2. His tank in phase three, 25n (question 1): dead with the raid up 36 times in 17 of 28 pulls, the start of 7 wipes with no
   other cause. A cast heal under way at 27% of his hits there, 59% in phases one and two: nobody heals ahead in it.
3. Vile Spirits, 25n: Spirit Burst 7.6 deaths a pull; the free tank dead in 18 of 182 waves; 137 of 1543 bursts on three or more.
4. Soul Shriek, 25n: 55 dead in 13 pulls, 7-8 to single casts in three. Causes in the doc's Known gaps, not fixed.
5. Val'kyr drops, 25n (r51): 30, 13 of them let go of at 41%; A 17.
6. Defile, 25n (r51): 2 wipes in phase two, 35 dead there.
7. Val'kyrs at 25h: 0.74 freed a wave. Damage, not play (r48): her health modifier is the user's.
8. Raging Spirits, 25n: 19 dead in the second winter with two thirds up; first swings 16 of 187.
9. Damage at 25h: 73k a second on him in phase two; `323 dps` 20; 13.
10. Infest at 25h, phase two: 1.24 deaths a minute; picks 8 and 11 are for 25h.
11. Shamblings and ghouls: `386 ghouls` 30; 30, `386 two dead` 3; 21, `386 front` 9; 13.
12. Heals ahead: `413 ahead` 20; 25, `414 ahead` 5; 22.
13. `233a frenzy` 29 at 25h; `233c shriek` 11; 5; `valkyr drag` 0; 11, `edge casters` 3 of 24; 9 of 13, `push` 1 of 4; 8,
    `healer split` 2; 7.

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r40 (to 409g): work. Partial: the phase two heal hold (r12-r28), loose adds (r30-r34), ghouls on the
  death knight (r35-r37), `405 valkyr` (r39).
- Work: r41 (410, 412), three winter groups and Misdirection, but for 25h's spheres; r42 (413), heals ahead; r43 (414, 416),
  the same in phase two, one Val'kyr at a time; r44 (423), a stun kept for a Shockwave, cooldowns for the first wave; r45 (424),
  Shockwaves in the forecast; r46 (433), the spirits aside at the Quake, the raid straight in, taunts before the root ends.
- r47 (433), one camp for the grabs, ranged and healers standing in a carry, only a Defile's target runs, siphoners after
  him: works. Missed: one line at 25n (47%), first swings.
- r48 (433), the second winter off the puddle, the free tank on the Vile Spirits, the spirits aside at the second Quake too:
  works. Missed: bursts on three or more, first swings.
- r49 (433's 9), the Harvest Soul won inside, its victim kept through the drain, the strong save in Soul Reaper's haste, the
  second winter's side measured from the raid: works. Missed: healers inside.
- r50, a wave kept open until its spirits are born, a second stop for death knights and shadow priests: works. The crossing once
  the old spirits are gone: works, but took the drain's healers along (r51).
- r51, the crossing at the cast before a Harvest Soul, the drain's healers standing, a Val'kyr wave finished past 41%, a Defile
  target breaking its cast: no result yet.

**Ideas tried and rejected** (more in the boss doc's Duties, the older ones at the end of `history/the-lich-king.md`):

- The heal hold for a tank in phase three (r28, reasoned): its stack walk is the side flip away from Vile Spirits.
- A strong save after a lost Harvest (r49): a tank dead after 14 of 16; after 15 of 18 without it.
- Freeing every Val'kyr wave past 41% (measured, r51): the 18 grabbed after it all lived without it.
- Freeing the called Val'kyr faster by stopping area spells (measured, r48): their casters do no less to her.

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
and knockbacks on them); heals ahead of the hits on his tank in phase three too. Neither of the last two is built yet.
Every mechanic is polished until bots do it in every pull.

**Open questions:** (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50).

## Round 51 (the drain's healers, a Val'kyr wave at 41%, the Defile's target)

**Read:** the 30 pulls at 25N of `be4cc1a46`, 5 kills (A 3, B 2, C 0), whose figures these are.

**Round 50, settled** (18 or more alive):

| 25N | Before | Now (A, B, C) | Verdict |
|---|---|---|---|
| 1 waves without a soaker | 8 of 79 | 0 of 149 | works |
| 1, 2 Spirit Burst deaths a pull | 12.1 | 7.6 (4.0, 8.6, 9.9) | aim 8.5, works |
| 2 raid hit a burst after the next cast | 1.95 | 1.17 (0.88, 1.36, 1.26) | aim 1.0, **missed**; fell, stays |
| 2 killed there | 48 in 57 waves | 47 in 133 | aim 26 **missed**, the rate more than halved |
| 2 a quarter still crossing as the spirits wake | 5 of 79 | 19 of 149 | over its back-out, stays: below |
| 3 his tank dead in a covered Soul Reaper | 7 of 66 | 7 of 114 | stays |
| 4 death knights and shadow priests back | 2 of 5 | 13 of 13 | works |
| pulls at 10% | 1 | 5 | aim 3 to 5, met |

The 19 late waves cost nothing themselves: 7.37 members hit against 7.39, 1.05 deaths against 1.15. In 17 of them the raid stood on
the centre line, which the reader splits by sign. The cost of crossing later was the Harvest Soul's, below.

**Root causes:**

- *What starts the 25 wipes:* a tank dead within 20 s of a lost Harvest Soul 10, his tank dead with no such cause 7, a tank in a
  Spirit Burst 3, a Defile on the camp 2, Soul Shriek 2, Soul Reaper 1. Kills lose 2 of 22 Harvests, wipes 16 of 49.
- *The drain's healers walked off.* Every second Harvest lands 7 to 9 s after a Vile Spirits cast, now in the middle of the crossing.
  On those, with the sides changed 3.5 s or more after the cast 6 of 9 victims died in the drain, sooner 2 of 21; on `e548a2feb`
  0 of 11. Their healers stood 3 to 14 yd off, walked 25 to 45 yd and cast nothing. All drains: 10 of 71 dead, 7 of 18 where the
  healers walked 10 yd or more, 3 of the other 53.
- *The push let go of carried players.* At 41% the damage left the Val'kyrs: of 15 passengers carried by then 13 died, of
  18 grabbed later none, as the winter's cast 5 to 6 s on despawns the Val'kyrs over the ice.
- *A Defile's target finished its cast.* 51 of 323 were caught casting and set off a median 737 ms late (up to 2181), the rest 111. All
  6 Defiles that hit five or more others were theirs, both of C's phase two wipes among them.
- *C* lacks no class or duty the others have; 0 of 10 is within chance at 5 of 30.

**Built** (all sizes; 1 and 2 act only on normal, as only its Harvest Soul has a drain to heal, 3 and 4 on both):

1. *The raid crosses at the cast when a Harvest Soul is due within 12 s* (`Jobs/LichKingVile.cpp`), round 50's wait kept elsewhere
   and on heroic, where Harvest Souls puts the flying spirits to sleep.
2. *The drain's two healers stand while the victim lives* (`Jobs/LichKingWalks.cpp`), as phase two's already do for a tank. Less
   walking; they follow once it is over, and a puddle still moves them.
3. *A Val'kyr wave carrying at 41% is finished before the push* (`Jobs/LichKingValkyrs.cpp`); a later one is ignored as before.
4. *A Defile's target breaks its cast* (`Jobs/LichKingDefile.cpp`), so it walks at once.

**Reader:** `--ahead`, `--aims` and `--window` have lines for the walked drains, the Defile's first step and the heals under way in phase
three; `--guide` counts passengers carried at 41% that died, where it had judged the drop itself.

**Next pulls must show** (30 at 25N, `--window`; 18 or more alive):

| Change | Before | Aim | Out |
|---|---|---|---|
| 1, 2 dead in the drain | 10 of 71 | 4 | over 1 in 10 after 40 |
| 2 drains whose healers walked 10 yd | 18 of 71 | 3 | |
| 1 raid hit a burst after the next cast | 1.17 | no more | over 1.6, or over 9 Spirit Burst deaths a pull: 1 out, 2 stays |
| 1, 2 lost Harvests | 18 of 71 | 10 | |
| 3 dead of those carried at 41% | 13 of 33 | 3 | no fall, or 41% to the winter over a median 20 s |
| 4 a target caught casting sets off after | 737 ms | 300 | no fall |
| 4 Defiles hitting five or more others | 6 | 0 | |
| pulls at 10% | 5 of 30 | 8 (a guess) | |

**Not fixed:** Soul Shriek, 55 dead in 13 pulls, whose causes are in the boss doc's Known gaps; three drains without a healer in reach
(two with the healers 37 to 87 yd off).

**Places:** none new.

**Questions:**

1. May healers cast ahead on his tank in phase three too, as 413 has it for phases one and two? A cast heal is under way at 27% of his
   hits of 25k or more there (kills 30, wipes 25), against 59%, and with the raid up his tank died 36 times in 17 of 28 pulls.
   Recommended: yes, it is now the largest cause nothing answers.
2. Still open: the free tank taunting Vile Spirits (decision 94), and a video of a healer inside the sword.

**Next:** question 1; 433's pick 12 in a round of its own, as it changes 402's threat stop.

**Shared code:** none.

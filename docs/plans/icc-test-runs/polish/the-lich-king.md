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
measures 402, 403, 410, 413, 414, 416, 423, 433, 445, 447, 463, 465, 470, 471 and rounds 48 to 68, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived (decision 177's form: rounds go on while each fix
holds for its own cause) for `winter adds`, `308 plague`, `add tank` and `enrage`, and 323's per-difficulty
back-out (332); 405 and 409g have none. Newest, round 66, 30 pulls a size on `1831815cc` (window 265): 25h no kill, best 21%; 25n 18 kills.
67 and 68 have no verdict yet.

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

**Compositions** (30 pulls, 10 a design; 25n on `a3b22a94c`, 25h on `1831815cc`; wipes: sixth death, his health then):

| | 25n kills (clean) | 25n wipes | 25h wipes | He would die at, 25h |
|---|---|---|---|---|
| A | 6 (3) | 9:34, 29% | 8:19, 45% | 15:09 |
| B | 6 (4) | 9:51, 28% | 9:12, 42% | 15:30 |
| C | 8 (2) | 8:52, 34% | 10:26, 39% | 17:11 |

At 25h A loses most to Val'kyr drops (3.6 a pull, 1.8 in B, C): no warrior or bear tank, two stuns fewer.

**Open failures** by cost (on `1831815cc` unless said):

1. 25h, too slow even with nobody dead (Berserk 15:00): 130k a second in phase two (r68).
2. 25h, Val'kyr drops: 8.5 a pull, 3.3 dead of them in waves one to six. Her health stays (443).
3. 25h, Infest in phase two: 87 dead with 12 or more alive, 53 of them in a carry, most from its twelfth cast on, nine in ten to its ticks (r68's question).
4. 25h, Spirit Bursts between two trips: 87 dead in 24 clean windows (r67).
5. Vile Spirits, 25n (`a3b22a94c`): Spirit Burst 1.11 dead a wave; no fix is left.
6. 25h, the second winter: 2.5 dead each in 20, 13 to Ice Burst, 13 to Raging Spirits; 3 in its storm's first 8 s (r67).
7. 25h, Soul Shriek within 40 s of the second Quake: 22 dead; in phase two and the first winter about 25 (`2aad9b056`): a lone tank at the plain holder spot (13 of 24 casts
   hit), the free tank leading in, `KeepReaperReach` pulling it between spirit and raid (one pull, 10 dead).
8. 25h, his tank dead in phase three with the raid up: 10 in 6 of 20 pulls.
9. Lost Harvests, 25n (`a3b22a94c`): 7 of 94 inside, 3 of 97 in the drain; a tank dead within 20 s of 5 of 10.
10. Raging Spirits, 25n (`cae373483`): 2.7 dead a pull, nearly all after the sixth death (the doc's Known gaps).
11. Guide misses, 25h: `386 ghouls`, `233a frenzy`, `386 front` (5% is too tight), `233e fm cover`, not costed.

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r48 work, but for the phase two heal hold, loose adds, ghouls on the death knight, `405 valkyr`, 25h's spheres, one line at 25n
  (47%), bursts on three or more and first swings.
- r49 to r57 (Harvest Soul, Defile, heals ahead, area stuns, 447, Soul Rip): work. Missed: lost Harvests, bursts.
- r58 to r61 (no fire on a Val'kyr past 50 yd, Bloodlust in wave two (replaced by r68), a Defile's target kept off the raid, three classes back alone from a drop, nobody shoots
  a Vile Spirit): work.
- r62, the sword's bombs dodged by their landing times, a Shadowfury kept for the way out: work; barred from Frenzies: out (r64).
- r63, heals over time before each Infest, group heals right after it: cover up, deaths not down (122, 152; 185 and 96 without it). It stays (471).
- r64, nobody shoots a siphoner (134k a second on him with 13 or more up, 72k before), the second Quake's wait (1 dead in 21, 1.5 a winter before), Soul
  Reaper's strike forecast (2 tanks lost, 9 before): work.
- r66, bombs dodged across the whole sword, raises and raid heals inside, a Rebirth kept a trip (24 of 26 trips clean, 7 of 22 before); the first circle before the
  first wave; the free tank stands for his own Shockwave: work.
- r67, the second winter's one pile, two sphere shooters, casts broken and boots pressed as it starts; one crossing between two trips, casters beside the
  middle: no verdict yet.
- r68, Bloodlust at the pull and in the first window after his sword; weak raiders healed up before Infest: no pulls yet.

**Ideas tried and rejected** (more in the boss doc's Duties, the older ones at the end of `history/the-lich-king.md`):

- A strong save after a lost Harvest (r49, r57): 1.6 of 20 tanks kept at best.
- The free tank waiting for a Shockwave due before the way out (r58): he then leaves with the camp, 5 to 19 dead at 25n.
- Raid cooldowns saved for a carry (r58): none is ready for 84 of 87 uncovered Infests.
- Everybody 28 yd out from 41% (r67): 12.7% of the damage on him. One shooter on the second winter's spheres: 52% burst.
- Bloodlust as the raid returns, or under 20 s before the next trip (replayed, r68): 15% less on him than from +18 s, half of it wasted.
- Casters in the ring's middle after a crossing (r67): twice the raiders hit.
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
465: ranged stay on him through the Vile Spirits (r61). 470: the third study's proposals, 1 and 2 r66, 3 (replaces 410's gaps in the second winter) and 4 r67, 5 (replaces 460) r68.
471: the free tank stands for his own running Shockwave on the way out (r66); r63's heals stay; raiders under 60% healed up before each Infest (r68). 467: heals over time before each Infest, group heals kept for right after it (r63).
Every mechanic is polished until bots do it in every pull.

**Open questions:** one healer an Infested member (r68); 28 yd out from 41% (r67); (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50).

## Round 68 (the third study's proposal 5, two Bloodlusts; 471's weak raiders before each Infest)

**Read:** 30 pulls a size on `1831815cc` (window 265); 19 windows between two trips there replayed second by second.

**Verdict on round 66: all of it stays** (30 pulls at 25h, the designs together; before on `a3b22a94c`):

| Figure | Before | Now |
|---|---|---|
| Trips into his sword with 15 or more, nobody dead at the return | 7 of 22 | 24 of 26 |
| Dead inside, all trips; raised there, dead again | | 56 of 670; 13, 0 |
| Warlocks grabbed in wave one without a circle | 12 of 12 (`2aad9b056`) | 0 of 15 |
| Free tank dead before phase two | 4 of 30 | 3 of 30 |
| His own Shockwave into the raid on the way out | 3 | 1, 13 dead |

25h: 0 of 30, median 39% left, best 21%; sixth death at 8:19, 9:12, 10:26 (A, B, C). 25n: 18 of 30. Round 67 runs in window 267 and is not judged here;
nothing of it changed.

**The change**, one commit an item, each goes back alone:

1. **Two Bloodlusts** (`96033738a`, replaces 460). One at the pull; the next in the first window after a return once three in four living dealers are free of the first's debuff, 15 s after
   the return, at the latest 22 s after it if a leftover spirit still lives.
   - **Why then:** damage on him over 40 s, first windows (11): 2.86M from the return on, 3.29M from +15 s, 3.36M from +18, 3.31M from +21, 2.54M from +30. Later windows
     (8) are best from +3 to +9 s (3.1M), but only a pull whose first window was missed uses one.
   - **Replayed over the 30 pulls:** 14 of the 20 that see phase three get it, all in the first window at 10:32 to 11:52, with 20 s or more of it left in 13; the other six end first. At 25n 28 of 30, at 10:04 in most.
   - **Due inside his sword:** the shaman waits for the return. **In a Quake, or under 20 s before a trip:** it waits for the next window, as most of its 40 s would be lost. **Debuff gone in
     mid-window:** at once, if 20 s are left. **12 s after a Vile Spirits cast** it waits too: 60 to 90% walk.
     So a window with a cast at 10 s opens at 22 s, spirit or not.
   - **No window left before the Berserk:** it goes at once, in phase two (from about 12:20) or three.
   - **One shaman** casts both. Dead, it is waited for; two or more, the lowest living one that is ready. A raised shaman no longer wastes one on a raid that can't take it (4 pulls).
   - **Nobody casts in the first 2 minutes:** the first one waits for the window too.
   - **Normal:** the same rule without trips: as the debuff ends in phase three, not in a crossing, spirits dead or 22 s after the Quake.
   - **Long cooldowns** (2 to 3 min) wait for it from the second winter on, if that costs no use before the Berserk; trinkets too.
2. **Weak raiders healed up before Infest** (`9d7caa5ef`, 471). In the 8 s before it lands each raider under 60% gets one free healer (`lk.lift`): the one already on it, one standing, no
   tank healer, the nearest, and only one that has the mana and can cast now (on the walk: an instant). Power Word: Shield without Weakened Soul, else the class's big heal that
   still lands in time, a late one if none does. Tank healers and the healer ahead only with every tank
   in reach above 85% and nothing planned (413, 424). The other raid healers pick somebody else, and that healer gives no heal over time.
   - **Who the dead were** (12 or more alive, no tanks): the brief's 87 are phase two's alone, about 120 in all. **Most could not have been lifted:** only 29 raiders were under 60% as an Infest
     landed, 12 of them died. The other nine in ten stood mostly full and died 6 to 15 s after it, as its ticks outgrew the heals.
   - **Of the 29**, 18 had been weak for 2 s or more with a healer within 40 yd, who healed others; 7 of those died, 5 at one Infest with two healers left. So it saves under 10 in 30 pulls.
   - By health before the hit: under 40% all 6 died, 40 to 80% one in seven, above 80% 3%, full 0.4%.
   - **Healers decide it:** with all five alive 309 Infests killed 19, with two to four 36 killed 62.

**Why anybody walks:** neither item adds a walk.

**Next pulls must show** (30 at 25h, `--aims`, `--window`; before on `1831815cc`):

| Figure | Before | Aim | Out |
|---|---|---|---|
| Bloodlust at the pull; again in a window | 1; 2 | 28; every pull with one | |
| What he loses, first window with 20 or more back | 4.2% (8 without one) | 5.5% with one | 4.2% or less over 8: 1 out |
| Second winters begun with 20 or more alive | 17 of 30 | 17 | under 13: 1 out |
| Dead in the second full wave's first 45 s | 0.13 | 0.5 | over 0.75: 1 out |
| Raiders under 60% as an Infest lands | 29 | 15 | |
| Dead to phase two's Infests, 12 or more alive | 87 | under 80 | over 110: 2 out |
| Tank deaths by 6:15 | 16 | 16 | over 20: 2 out |

**For round 67's verdict:** its Spirit Burst limit (out over 2.2 dead a clean window) rests on `a3b22a94c`; `1831815cc`, without it, has 3.6 in 24 windows, as more come back alive.

**Reader:** lines for both in `--aims` and `--window`; probes `lk.lustplace` (for `lk.lust`) and `lk.lift`. Fixed: an Infest up for over 10 s was counted as a new landing, so a
later real one on weak raiders was lost (638 landings are 589; a shield 0.62% dead, a heal over time 0.83%, neither 3.64%).
**Places to check:** none. **Shared code:** none.
**Question:** may the raid healers share the Infested members, one healer each, nearest to 90% first? Now every free healer takes the same lowest one, and about 30% of their single heals
after a hit land on somebody another is healing. That is where nine in ten of the dead are. Recommended as the next round on Infest.

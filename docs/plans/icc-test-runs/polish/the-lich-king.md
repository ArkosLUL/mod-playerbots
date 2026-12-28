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
measures 402, 403, 410, 413, 414, 416, 423, 433, 445, 447, 463, 465, 470, 471 and rounds 48 to 67, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived (decision 177's form: rounds go on while each fix
holds for its own cause) for `winter adds`, `308 plague`, `add tank` and `enrage`, and 323's per-difficulty
back-out (332); 405 and 409g have none. Newest, round 64, 30 pulls a size on `a3b22a94c` (window 264): 25h no kill, best 33%; 25n 20 kills, 9 clean.
66 and 67 have no verdict yet.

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

**Compositions** (30 pulls, 10 a design, on `a3b22a94c`; wipes: sixth death, his health then):

| | 25n kills (clean) | 25n wipes | 25h wipes | 25h best point, median | He would die at, 25h |
|---|---|---|---|---|---|
| A | 6 (3) | 9:34, 29% | 8:51, 40% | 39% | 16:03 |
| B | 6 (4) | 9:51, 28% | 9:21, 40% | 39% | 15:29 |
| C | 8 (2) | 8:52, 34% | 9:49, 40% | 39% | 16:15 |

At 25h A loses most to Val'kyr drops (3.2 a pull, 2.0 in B, C): no warrior or bear tank, two stuns fewer.

**Open failures** by cost (on `a3b22a94c` unless said):

1. 25h, too slow even with nobody dead (Berserk 15:00): 126k a second in phase two.
2. 25h, Val'kyr drops: 9.0 a pull, 3.3 dead of them in waves one to six. Her health stays (443).
3. 25h, Infest in phase two: 91 dead with 12 or more alive, 39 of them in a carry.
4. 25h, the second winter: 20 dead in its storm in the first 8 s, 19 to Ice Burst, 17 to his strip in 22 pulls (r67 for the first).
5. Vile Spirits, 25n: Spirit Burst 9.2 deaths a pull; no fix is left.
6. 25h, Soul Shriek in phase two and the first winter, about 25 dead with the raid up (`2aad9b056`): a lone tank at the plain holder spot (13 of 24 casts hit), the
   free tank leading in (6 of about 10), `KeepReaperReach` pulling it between spirit and raid (one pull, 10 dead).
7. 25h, the free tank dead before phase two in 4 of 30 pulls.
8. Lost Harvests, 25n: 7 of 94 inside, 3 of 97 in the drain; a tank dead within 20 s of 5 of 10.
9. 25h, Shockwaves on the way into the first winter: 12 into the raid, 3 the free tank's own, 5 dead (r66).
10. 25h, his sword: 15 of 22 trips with 15 or more end with somebody dead, 5.2 a trip (3 of 12, 0.9 on `2aad9b056`).
11. Raging Spirits, 25n (`cae373483`): 2.7 dead a pull, nearly all after the sixth death (the doc's Known gaps).
12. Guide misses, 25h: `386 ghouls`, `233a frenzy` (saves answer some), `386 front` (5% is too tight); not costed: `edge walk`,
    `233e fm cover`.

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r48 work, but for the phase two heal hold, loose adds, ghouls on the death knight, `405 valkyr`, 25h's spheres, one line at 25n
  (47%), bursts on three or more and first swings.
- r49 to r57 (Harvest Soul, Defile, heals ahead, area stuns, 447, Soul Rip): work. Missed: lost Harvests, bursts.
- r58 to r61 (no fire on a Val'kyr past 50 yd, Bloodlust in wave two, a Defile's target kept off the raid, three classes back alone from a drop, nobody shoots
  a Vile Spirit): work.
- r62, the sword's bombs dodged by their landing times, a Shadowfury kept for the way out: work; barred from Frenzies: out (r64).
- r63, heals over time before each Infest, group heals right after it: cover up, deaths not down (122, 152; 185 and 96 without it). It stays (471).
- r64, nobody shoots a siphoner (134k a second on him with 13 or more up, 72k before), the second Quake's wait (1 dead in 21, 1.5 a winter before), Soul
  Reaper's strike forecast (2 tanks lost, 9 before): work.
- r66, bombs dodged across the whole room, raises and raid heals inside, a Rebirth kept a trip; the first circle before the first wave; the free tank
  stands for his own Shockwave: no verdict yet.
- r67, the second winter's one pile, two sphere shooters, casts broken and boots pressed as it starts; one crossing between two trips, casters beside the
  middle: no pulls yet.

**Ideas tried and rejected** (more in the boss doc's Duties, the older ones at the end of `history/the-lich-king.md`):

- A strong save after a lost Harvest (r49, r57): 1.6 of 20 tanks kept at best.
- The free tank waiting for a Shockwave due before the way out (r58): he then leaves with the camp, 5 to 19 dead at 25n.
- Raid cooldowns saved for Infests in a carry (r58): none is ready for 84 of 87 uncovered ones.
- A safe angle for the free tank leading a spirit into the first winter (r64): too few such casts to tell.
- A looser stand against Spirit Bursts (replayed, r59): 0-7% fewer hits.
- Everybody 28 yd out from 41% (replayed, r67): 12.7% of the damage on him there. One shooter on the second winter's spheres: 52% burst.
- Casters in the ring's very middle after a crossing (replayed, r67): twice the raiders hit.
- Both tanks leaving 1.5 s after the second Quake's cast begins (replayed, r66): 29 hit in 51 shrieks, r64's 1.5 and 2.5 s 8.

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
460: Bloodlust stays at the second Val'kyr wave. 463: the four Val'kyr study proposals, one round each in its order: the first is round 60, the
second (nobody shoots a siphoner, replaces 461) round 64.
465: ranged stay on him through the Vile Spirits (r61). 470: the third study's proposals, 1 and 2 r66, 3 (replaces 410's gaps in the second winter) and 4 r67, then 5, which replaces 460.
471: the free tank stands for his own running Shockwave on the way out (r66); r63's heals stay. 467: heals over time before each Infest, group heals kept for right after it (r63).
Every mechanic is polished until bots do it in every pull.

**Open questions:** 28 yd out from 41% (r67); (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50).

## Round 67 (the third study's proposals 3 and 4, the second winter's first seconds)

**Read:** 30 pulls a size on `a3b22a94c` (window 264), and replays over 49 to 67 second winters and 16 to 19 clean returns of three builds at 25h.

**Verdict on round 64: all of it stays** (30 pulls at 25h, the designs together):

| Figure | Before (`2aad9b056`) | Aim, out | Read |
|---|---|---|---|
| He loses between waves, 13 or more siphoners up | 72k | 130k, under 80k | 134k |
| Life Siphon kills (12 or more alive) | 48 (14) | 50 (15), over 25 | 33 (8) |
| Free tank dead before phase two | 4 | 1, over 4 | 4 |
| Shadowfury ready as it leaves | 19 | 18, under 12 | 21 |
| Dead to Soul Shriek in the second Quake's first 4 s | 1.5 a winter | 0.3, over 1 | 1 in 21 winters |
| Tanks killed by a Soul Reaper's strike, phase two, raid up | 9 | 5, over 12 | 2 |

Round 66 runs in window 265 and is not judged here; nothing of it changed.

**The change**, one commit an item, each goes back alone:

1. **One pile in the second winter** (`bf414087d`). Both spirit tanks hold on one spot, 11.5° off the winter's side at r 57, the free tank's half; the group across
   from it stands at 20.5°, not 25.5°, so its spells reach (30.7 yd, 34.2 at worst). Every cone passes 65° or more off each group and 98° off the melee
   (52° is the cone), with two, three or four spirits. Nobody shoots him before the Quake.
   - **Spheres, replayed over 336:** nobody on them, 99% burst; one hunter 52%; two in the middle group 7%, as with everybody now (12%). So two shooters, hunters first; a raid
     without hunters takes two other ranged (16%). Everybody else helps only within 12 yd of a sphere's target.
   - **The leftover** lost its melee at R+12 s (R: the return), as the free tank went off to soak at the cast, 15-20 s before a spirit was down. It goes once one wakes now.
2. **One crossing** (`9d5cb5128`). A Vile Spirits cast 20 s or less before his next Harvest Souls (heroic only, nothing else takes the raid away) starts none: the raid crosses at its
   return, or 25 s after the cast if no sword came. From the first return on ranged and healers stand beside the ring's middle, 5 yd to his side, and after a crossing 16 yd past it, 8 yd
   aside, so they walk 32 yd, not 54; the melee stay with him. A Defile's target there runs outward, so the middle stays free.
   - **Why 16 yd and not the middle itself** (181 spirits replayed): raiders hit a wave 2.4 in the one stack now, 5.0-5.9 at (14, 5), 2.7 at (8, 16). Soaking stays measured from the melee.
   - In the later windows the first cast at R+20.5 still needs its own crossing: its spirits burst before the sword. So there it is two, the first while dealers hit little.
   - From the review: the limit without a sword was 15 s, but the sword comes 13.7 to 19.7 s after that cast (10 first windows, up to 21.5 by the script), so at least 7
     of 10 would have crossed twice. A Defile's spread for casters beside the middle is laid from their own camp, not from him.
3. **The second winter's first seconds** (`241af11b5`). They start late for two reasons: a cast under way (56 of 76 late ranged), and Nitro Boosts on cooldown (135
   of 940) or held for a run that costs 75% of the health. Now the raid breaks every cast in the second winter's first 2.5 s, and everybody but a tank
   presses the boots for any storm tick there. The first winter is as before.
   - **The brief's idea, everybody out from 41%, was replayed and not built:** 12.7% of the damage on him in that stretch, limit 3%.
   - **Taken out in the review:** from 41% on, a caster whose boots aren't ready waiting 28 yd out on the winter's side. It moves a stand 18 yd against the boss doc's
     "No move ahead at 41.5%" and isn't in the study, so it is a question.

**Why anybody walks:** item 2's walks are the crossing itself; items 1 and 3 add none.

**Next pulls must show** (30 at 25h, `--aims`, `--window`; before on `a3b22a94c`):

| Figure | Before | Aim | Out |
|---|---|---|---|
| Into Raging Spirits by the second Quake's landing | 5.8M | 8M | |
| Spirits under 60% back from the sword, clean returns | at most 1 | at most 1 | |
| The leftover dead after a clean return | 0 of 7 windows | 21 s | |
| Dead to Soul Shriek (28 pulls of the study) | 53 | fewer | over 53 in 28: 1 out |
| Spheres burst in the second winter | 18 of 169 | 12% | over 25%: a third shooter |
| Walking between two trips, melee; ranged | 47%; 33% | under 30% | |
| Changes of side a window | 1.7 | 1 in the first | |
| Spirit Burst dead a clean window | 1.6 (2.2 over three builds) | 1 | over 2.2: 2 out |
| Spirit Burst dead a wave at 25n, where the casters stand beside the middle too | 1.11 | 1 | over 1.5: the middle camp out on normal |
| Dead in the storm in the second winter's first 8 s | 20 (30 of all causes) | 3 | over 20: 3 out |

**Where the plan and the brief were off:** 5.8M goes into spirits by the Quake, not 5M; "at most one spirit under 60%" holds already; one crossing is true of the first window only;
the brief's 16 dead are 20 when a tick up to 2 s before the death counts.

**Reader:** three lines in `--aims` and `--window` (pile, storm, between two trips); `lk.stack` has `p3 <side> middle <n>`. No new probe.
**Places to check** (z 840.857): the camps (503.63 ± 8, -2129.66), (503.63 ± 8, -2119.66), (503.63 ± 8, -2140.66), (503.63 ± 8, -2108.66); the pile, for a winter at 0°, (559.49, -2113.30) or (559.49, -2136.02), its tank to (564.4, -2112.3), the far
group (554.21, -2143.58) or (554.21, -2105.74), the same turned with the winter's side.
**Shared code:** none. **Question:** may casters without ready Nitro Boosts wait 28 yd out on the winter's side from 41% on, while no Val'kyr is carried? It costs about 2% of the
damage on him there and saves them the storm's 2 ticks. Recommended: only if the storm still kills over 3 in these pulls.

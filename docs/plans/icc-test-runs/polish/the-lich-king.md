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
measures 402, 403, 410, 413, 414, 416, 423, 433, 445, 447, 463, 465, 470, 471 and rounds 48 to 66, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived (decision 177's form: rounds go on while each fix
holds for its own cause) for `winter adds`, `308 plague`, `add tank` and `enrage`, and 323's per-difficulty
back-out (332); 405 and 409g have none. Newest, rounds 62 and 63, 60 pulls at 25h (windows 261, 263): no kill, best 23%; 30 a size at 25n: 15 kills
both, 6 and 9 clean. 64 and 66 have no pulls yet.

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
  A Raging Spirit every 20 s, rooted 3 s; its first Soul Shriek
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
  wake 16.5 s or more after it and burst mostly 22-32 s after it, a fifth after the
  next cast.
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

**Compositions** (30 pulls, 10 a design; wipes: sixth death, his health then; 25n and 25h on `2aad9b056`, in brackets 25h on `3f392d3a3`):

| | 25n kills (clean) | 25n wipes | 25h wipes | 25h best point, median | He would die at, 25h |
|---|---|---|---|---|---|
| A | 6 (5) | 8:46, 33% | 9:06, 44% (7:29, 54%) | 40% (54%) | 16:01 |
| B | 3 (1) | 9:49, 26% | 8:28, 44% (5:00, 69%) | 39% (55%) | 15:02 |
| C | 6 (3) | 9:35, 28% | 9:16, 46% (8:44, 45%) | 40% (40%) | 16:59 |

At 25h A loses most to Val'kyr drops (4.8 of its first six dead, 2.2 in B, C): no warrior or bear tank, two stuns fewer.

**Open failures** by cost (25h on `2aad9b056`, 25n on `0e72df4a2` unless said):

1. 25h, too slow even with nobody dead (Berserk 15:00): 114k a second in phase two, 72k between waves with 13 or more siphoners up (r64).
2. 25h, Val'kyr drops: 9.6 a pull, 3.5 dead of them in waves one to six, the largest killer with the raid up (125 of 293). Her health stays (443).
3. 25h, Infest in phase two: 122 dead with 12 or more alive (185 on `3f392d3a3`), 70 of them in a carry (r63), 152 and 75 in window 263.
4. 25h, Soul Shriek at the second Quake, 27 dead in 18 (r64); in phase two and the first winter about 25 more with the raid up: a lone tank at the
   plain holder spot (13 of 24 casts hit), the free tank leading in (6 of about 10), `KeepReaperReach` pulling it between spirit and raid (one pull, 10 dead).
5. Vile Spirits, 25n: Spirit Burst 8.3 deaths a pull (`2aad9b056`); no fix is left.
6. 25h, Soul Reaper's strike: 9 to 16 tanks in 30 pulls with the raid up in phase two (r64).
7. 25h, Ice Burst in the second winter: 17 with the raid up, in 5 pulls (5 on `3f392d3a3`), not traced.
8. Lost Harvests, 25n: 7 of 94 inside, 3 of 97 in the drain; a tank dead within 20 s of 5 of 10.
9. 25h, Shockwaves on the way into the first winter: 12 into the raid, 3 the free tank's own, 5 dead (r66).
10. 25h, his sword: 3 of 12 trips with 15 or more end with somebody dead, 0.9 a trip (10 of 17, 2.8 on `3f392d3a3`) (r66).
11. Raging Spirits, 25n (`cae373483`): 2.7 dead a pull, nearly all after the sixth death (the doc's Known gaps).
12. Guide misses, 25h: `386 ghouls`, `233a frenzy` (saves answer some), `386 front` (5% is too tight); not costed: `edge walk`,
    `233e fm cover`.

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r48 work, but for the phase two heal hold, loose adds, ghouls on the death knight, `405 valkyr`, 25h's spheres, one line at 25n
  (47%), bursts on three or more and first swings.
- r49 to r57 (Harvest Soul, Defile, heals ahead, area stuns, 447, Soul Rip): work. Missed: lost Harvests, bursts.
- r58, no fire on a Val'kyr past 50 yd, Bloodlust in wave two, leftovers at the camp; r59, no way back into the raid for a Defile's target, a
  stone for the druid: work.
- r60, warlocks, hunters and mages back alone from a drop, hunters 12 yd from him; r61, nobody shoots a Vile Spirit: work.
- r62, the sword's bombs dodged by their landing times, a Shadowfury kept for the way out: work, stay; barred from Frenzies: out (r64).
- r63, heals over time before each Infest, group heals right after it: cover up (members with neither 4.8 to 1.7 and 2.0), deaths not down (122, 152; 185 and 96 without it). It stays (471).
- r64, nobody shoots a siphoner; tanks wait with their spirits at the second Quake; Soul Reaper's strike forecast: no pulls yet.
- r66, bombs dodged across the whole room, raises and raid heals inside, a Rebirth kept a trip, the raid full before the cast; the first circle before the
  first wave; the free tank stands for his own Shockwave on the way out: no pulls yet.

**Ideas tried and rejected** (more in the boss doc's Duties, the older ones at the end of `history/the-lich-king.md`):

- A strong save after a lost Harvest (r49, r57): 1.6 of 20 tanks kept at best with every cooldown, the tanks in turn or kiting.
- The free tank waiting for a Shockwave due before the way out (measured, r58): he then leaves with the camp, 5 to 19 dead at 25n.
- Raid cooldowns saved for Infests in a carry (measured, r58): none is ready for 84 of 87 uncovered ones, the calm's dead 35 to 62.
- A safe angle for the free tank leading a spirit into the first winter (measured, r64): about 10 such casts in 90 pulls, too few to tell.
- A looser stand against Spirit Bursts (replayed, r59): 0-7% fewer hits.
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
465: ranged stay on him through the Vile Spirits (r61). 470: the third study's proposals, 1 and 2 r66, then 3 with 4, then 5, which replaces 460.
471: the free tank stands for his own running Shockwave on the way out (r66); r63's heals stay. 467: heals over time before each Infest, group heals kept for right after it (r63).
Every mechanic is polished until bots do it in every pull.

**Open questions:** (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50).

## Round 66 (the third study's proposals 1 and 2, the warlocks' circle, the free tank's stop)

**Read:** 30 pulls each at 25h on `94687f26f`, `3f392d3a3` and `2aad9b056` (windows 260, 261, 263) with the new reader, and the study's replays.
**Verdict on round 64:** none, its pulls run now (window 264). This round is built on top of it.

**The change**, one commit an item, so each goes back alone; one code path, the sword's part heroic only, as the whole raid goes in only there:

1. **Nobody dead at the return from his sword.** Each one dead then feeds him 15 s of +500%; the reader's dead and his Harvested Souls agree in every trip that somebody came back from.
   - a. Bomb dodges reach 28 yd from the room's middle, not 20: the bombs fall up to 25 out, so near the rim there was one side to step to. Height as before.
   - b. Healers on the move cast one instant a global cooldown. Divine Hymn and Tranquility go at 9 and 24 s after the cast, where the raid is lowest;
     the caster stands only where no blast lands.
   - c. Every druid with a Rebirth raises inside, healers' bodies first, until 6 s before the return. The raised one is healed first for 10 s: 15 of
     38 raised so far died again.
   - d. In the 8 s before the cast the raid and free healers fill every non-tank under 98%; on the move anybody under 95%, tanks too.
   - e. From the review: the Rebirth hold also covers the second after the return, when he still reads as phase Frostmourne; a druid out of a body's reach
     gives it up for one in reach; the raid heal cuts the healer's cast only once it can stand; a dead player master no longer blocks the raise of a tank or healer.
2. **Second Quake: nothing changed.** 51 shrieks replayed, raiders hit: tanks leaving at once 300, the study's 1.5 s for both 29, round 64's
   1.5 and 2.5 s 8. The study's worry, the ring, goes 6.5 s after the cast begins, not 5: a tank leaving at 2.5 s is within 44 yd at 5.3 s.
3. **The first circle** goes down on the way into phase two. It asked for time to walk back too, and any grab "coming" barred it, so 8 of 250 warlocks had one. Replayed,
   249 have it before the Val'kyrs appear at 21.2 s; the first grab comes at 24.0 s at the earliest. A Val'kyr's edge duty can't take the bot off first.
4. **The free tank stands on the way out** while his own Shambling's Shockwave is being cast (471), 1.25 s at most. Trap, plague and boundary walks still win.
5. The boss doc's lost souls rule is right now: dead at the return counts, whenever it happened; raised inside before it, or dead in the cast's 6 s, does not.

**What keeping a Rebirth a trip costs in phase two** (one kept, dealers only; tanks and healers are raised as before, a median 1 s after they fall):

| | Pulls |
|---|---|
| Dealers raised with the last Rebirth, who now stay dead | 3 in 30 on `2aad9b056`, 8 in all 90 |
| Tanks; healers raised in phase two, as before | 6; 1 in 30 on `2aad9b056` |
| Second winter, dealers who now stay dead | 5 in 30 on `2aad9b056`, 14 in the 60 before |
| No Rebirth ready at the first, second, third trip | 11 of 39, 7 of 13, 3 of 4 |

**Next pulls must show** (30 at 25h, `--aims` and `--window`; before: `94687f26f`; `3f392d3a3`; `2aad9b056`):

| Figure | Before | Aim | Out |
|---|---|---|---|
| Trips entered with 15 or more, nobody dead at the return | 3 of 7; 7 of 17; 9 of 12 | 8 in 10 | under 7 in 10: look at who died and to what |
| Dead at the return, a trip | 5.7; 2.8; 0.9 | 0.3 | |
| Blasts on half the raid, a trip | 1.14; 0.88; 0.42 | 0.1 | |
| Snapshots under Z 1049, or past 28 yd | 0 | 0 | 1: a out |
| Raised inside; dead again | 7; 5 — 21; 5 — 10; 5 | under 1 in 3 | over 1 in 2: c's raises only for healers |
| Trips with a Rebirth ready | 8 of 10; 14 of 26; 13 of 19 | every first trip | |
| Raid heal at 8-16 s; 22-31 s | 1; 0 — 5; 1 — 2; 0 trips | 8 in 10; 5 in 10 | a healer dead while it stands for one, twice: b's raid heals out |
| Health at the cast | 86; 90; 94% | 97% | |
| Casts a minute by a healer that walks | 15 | 25 | |
| Dead to a Soul Shriek at the second Quake, a pull | 1.7 (study) | under 0.5 | a tank falls with the ring |
| Warlocks of wave one called for want of a circle | 12 of 15; 14 of 14; 12 of 12 | 2 | over 5: 3 out |
| The free tank's own Shockwaves into the raid on the way out; dead | 1; 7 — 1; 12 — 3; 5 | 0 | |
| Free tank dead before phase two | 1; 6; 4 | 1 | over 4: 4 out |

**Where the plan and the brief were off:** the ring goes 6.5 s after the cast begins; walking healers cast 15 a minute, not 5; "10 of 29 clean, 3.9 dead a trip"
is from before `2aad9b056`, on which it is 9 of 12 and 0.9; "7 Shockwaves killed 12" counts every one on the way out.

**Reader:** the trip, circle and own Shockwave lines in `--aims` and `--window`; new probes `lk.raise`, `lk.rebirths`, `fm channel` in `lk.stack`, `gap shock` in `lk.stand`.
**Places to check:** the Frostmourne room between 20 and 28 yd round (495.71, -2523.76, 1049.95): navprobe has no floor there and nobody has stood past 20 yd.
**Shared code:** none. **Question:** none.

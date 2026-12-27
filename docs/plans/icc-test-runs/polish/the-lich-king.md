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
measures 402, 403, 410, 413, 414, 416, 423, 433, 445, 447, 463, 465 and rounds 48 to 64, then what the heals ahead cost (424); `--window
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
both, 6 and 9 clean. 64 has no pulls yet.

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
  next cast. Crossing to the other side takes 8 to 9 s.
- A carrying Val'kyr flies at Z 845-846, a median 57 yd out: ranged reach her
  from 39.5 yd (3D), melee from the edge until she is about 51 yd out. She flies to the drop
  spot nearest the grab. At the edge
  she lets go 64-68 yd out. Killed (normal) or at half (heroic) she lets go nearer in,
  at 49-54 yd over the rim wall. Three grabs 1 s
  apart, each hanging 3-7 s, then 5.6 yd/s, about 3 slowed: an unfreed carry lasts 21 s at 25h. One has
  3.89M there (1.3 modifier) and 1.00M at 25n; 15 dealers on foot do 165-190k a second on the called one. She appears 2.9 s
  before the grab, the first 86-93 s after his 70%, 23.8-26.7 s after the Quake cast. A let-go past 50 yd out kills:
  5 yd up, past the floor's height 0.7 s later.
- A bot walk's booked move refuses a re-aim at the same priority for up to 5 s: `wait` in trace `move` records.
- Heroic sword: about 2.5 Spirit Bombs fall a second, 1.5 on players, each blast known 9.5 s ahead; two within 2 s kill.
- Shockwaves of one Shambling come 20.1-24.8 s apart. Defile comes 38 s after a Quake, then every 32.5 s, up to 6 s late, moved to 5 s after a Val'kyr wave it
  would meet, and at once after a heroic Frostmourne.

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
5. Vile Spirits, 25n: Spirit Burst 8.3 deaths a pull (`2aad9b056`), two or more within 4 s on healthy members; no fix is left.
6. 25h, Soul Reaper's strike: 9 to 16 tanks in 30 pulls with the raid up in phase two (r64).
7. 25h, Ice Burst in the second winter: 17 with the raid up, in 5 pulls (5 on `3f392d3a3`). Cause not traced.
8. Lost Harvests, 25n: 7 of 94 inside, 3 of 97 in the drain; a tank dead within 20 s of 5 of 10.
9. 25h, Shockwaves on the way into the first winter: 7 into the raid, 12 dead, 1 not stopped (3 on `3f392d3a3`).
10. 25h, his sword: Spirit Bombs 1.8 a trip, Wicked Spirits 0.5.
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
- r63, heals over time before each Infest, group heals right after it: cover up (members with neither 4.8 to 1.7 and 2.0), deaths not down (122, 152; 185 and 96 without it). The user decides.
- r64, nobody shoots a siphoner; tanks wait with their spirits at the second Quake; Soul Reaper's strike forecast: no pulls yet.

**Ideas tried and rejected** (more in the boss doc's Duties, the older ones at the end of `history/the-lich-king.md`):

- A strong save after a lost Harvest (r49, r57): 1.6 of 20 tanks kept at best with every cooldown, the tanks in turn or kiting.
- The free tank waiting for a Shockwave due before the way out (measured, r58): he then leaves with the camp, 5 to 19 dead at 25n.
- Raid cooldowns saved for Infests in a carry (measured, r58): none is ready for 84 of 87 uncovered ones, the calm's dead 35 to 62.
- A safe angle for the free tank leading a spirit into the first winter (measured, r64): about 10 such casts in 90 pulls, too few to tell.
- A looser stand against Spirit Bursts (replayed, r59): 0-7% fewer hits.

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
465: ranged stay on him through the Vile Spirits (r61). 467: heals over time before each Infest, group heals kept for right after it (r63).
Every mechanic is polished until bots do it in every pull.

**Open questions:** (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50). May the free tank, due to leave for the first winter, first let its own Shambling's running Shockwave cast end
(1.25 s)? Round 58 waited for one still to come. Round 62 left 4 unstopped in 60 pulls, 23 dead to all of them. Recommended: yes.

## Round 64 (463's round two; why pulls broke early; two root causes behind them)

**Read:** 30 pulls a size on `3f392d3a3` (round 62) and on `2aad9b056` (round 63), `94687f26f`'s 30 at 25h as the baseline. All with the countdown but the baseline.

**Verdict on round 62**, 25h (`3f392d3a3`; `2aad9b056`):

| Figure | Aim, out | Read | A, B, C |
|---|---|---|---|
| Dead to Spirit Bombs, a trip (16.1) | under 4, over 10 | 4.5; 1.8 | 2.0, 8.7, 3.0 on the first |
| Two blasts within 2 s | 15%, 40% | 3%; 6% | |
| Shadowfury ready as the free tank leaves (1 of 30) | 24, under 15 | 23; 19 of 29 | 7, 10, 6; 7, 9, 3 |
| Way-out Shockwaves not stopped (5), dead to them (19) | 2 and 5, over 5 and 15 | 3 and 11; 1 and 12 | |
| Free tank dead before phase two (1) | 1, over 4 | **6; 4** | 2, 4, 0; 1, 3, 0 |

The dodge and the hold stay in every design. The bar on Frenzies met its back-out and is out.

**Why pulls broke early:** six dead before 5:00 in 5, 8 and 4 of 30 (`94687f26f`, `3f392d3a3`, `2aad9b056`): mostly chance, and not the countdown, on in the
last two. What broke each on `3f392d3a3`:

| Pull | First cause | Round 62? |
|---|---|---|
| 631_11 | a Frenzy at 2:23 no stun answered, the free tank dead 1.3 s later | in part, 27 of the 53 dead before the first winter |
| 631_15 | Shamblings on the free tank, the warlock 43 yd off | no |
| 631_16 | the free tank's way out, a Shockwave into the melee in spite of a Hammer of Justice 0.5 s before (why, unknown) | no |
| 631_23 | the free tank at 67% dead to a Shockwave, the stuns just spent (not in the brief) | no |
| 631_30 | melee turning to a Frenzied Shambling, then the free tank walking off | no |
| 631_1, 631_2, 631_5 | Soul Shriek and spirit melee as phase two starts | no |
| 631_25 | an Infest while the healers walk in | no |

Shamblings swing at a tank 0.17 times a second on all three builds.

**The change**, one code path for every size:

1. **Siphoners** (463): `SIPHONERS_BEFORE_HIM` and `SIPHONER_LOW_PCT` are out, no `siphon` rule left in `lk.target`. Focus, stuns and pets were checked:
   nothing else picks one but a player's skull. The free tank still taunts them.
2. **Shadowfury** goes on a Frenzied Shambling again when nobody else can stun it, there is no Tranquilizing Shot and the raid isn't crossing its cone.
3. **Second Quake:** nearly every spirit shrieks between 0.3 s before and 3.1 s after its cast (67 casts in 42 winters). The tanks stand outside with the spirits facing out, where
   466 of 473 casts hit nobody; they walked in at once and turned the cones over the raid, about 30 of 50 hit. Now the free tank stays 1.5 s and
   his holder 2.5 s, the first while a bot tank has a spirit, the second with one on it. Replayed over the recorded places: no group hit in the first 3.2 s (0.3 to
   1.4 before), both within 44 yd 5.7 s after the cast at the latest, the ring breaks at 6.6. The free tank's gap in that winter now lies on the side it leaves to
   (the two tanks swap gaps in a west winter), as its way crossed the raid in 7 of 37; a side changed in the winter's first second picks the gaps again.
4. **Soul Reaper's strike** is in the forecast (`AddReaperStrike`), as heals ahead and saves only knew hits that announce themselves. 36 tanks in 90 pulls died on it in phase
   two with the raid up, 30 of 70 with his swing in the last 0.6 s and no cut up, 27 of 704 else. A strike that kills leaves no aura, and
   left the bots without a due time before: now his tank's death at the due time restarts the clock (another tank lived on in 26 of 44 such kills on the two
   newer builds). 414's rule holds: a save only where the next hits would kill, none kept. Phase three gets the heals only.

**Next pulls must show** (30 at 25h, `--window`; before: `94687f26f`; `3f392d3a3`; `2aad9b056`). 1 and 2-4 come out separately:

| Figure | Before | Aim | Out |
|---|---|---|---|
| He loses between waves, 13 or more siphoners up | 65k; 54k; 72k | 130k | under 80k with the next line worse: 1 back to 18 |
| Life Siphon kills (12 or more alive) | 49 (16); 67 (15); 48 (14) | 50 (15) | over 25 with 12 or more alive (461's limit): 1 back to 18. Over 60 in all: the user decides |
| Free tank dead before phase two | 1; 6; 4 | 1 | over 4: not the bar, look again |
| Shadowfury ready as it leaves | 1; 23; 19 | 18 | under 12: barred from Frenzies again |
| Dead to Soul Shriek in the second Quake's first 4 s, a winter | 1.8; 2.6; 1.5 | 0.3 | over 1: 3 out |
| A spirit tank fallen at the second Quake | not counted | 0 | 2: 3 out (`FREE_STAY_MS`, `HOLDER_STAY_MS`) |
| Tanks killed by a Soul Reaper's strike, phase two, raid up | 11; 16; 9 | 5 | over 12, or over 6 paladins dead to Hand of Sacrifice (2-3): 4 out |

463 names 25 Life Siphon kills, read since window 254 as those with 12 or more alive (14 there, 104 in all); the 60 in all is the session's figure, not the user's.
`3f392d3a3` had 67 with the old rule, so the total alone can't tell.

**Not built:** the first winter's lead-in and a lone tank's place (State, 4), too few casts or a new stand.

**Reader:** in `--aims` and `--window` the siphoner line, the Soul Reaper strikes and the second Quake's first 4 s. `reaper deaths` and
phase two's deaths within 10 s of a Soul Reaper now count strikes that kill: they leave no aura, so both missed them.
**Places:** none. **Shared code:** none. **Question:** the running Shockwave (State).

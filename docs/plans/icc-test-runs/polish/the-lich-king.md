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
measures 402, 403, 410, 413, 414, 416, 423, 433, 445, 447, 463, 465 and rounds 48 to 63, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived (decision 177's form: rounds go on while each fix
holds for its own cause) for `winter adds`, `308 plague`, `add tank` and `enrage`, and 323's per-difficulty
back-out (332); 405 and 409g have none. Newest results, rounds 60 and 61, 30 pulls a size: 25h no kill, median end 40.0%
(49.0% on `7c35375cf`), best 36% (`94687f26f`); 25n 17 kills, 10 clean. 62 and 63 have no pulls yet.

**Fight model** (builds `71cd04ca2` to `aeb1f818d`):

- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about 12 yd/s; nearer, he stays.
- His swings land 0.21 a second on a tank facing him, 0.36 on one with its back to him; at 25h a median 41-47k, p90 56-63k, 1.7-1.9 s
  apart, in phase two 38k and up to 65k, 0.94 s apart with Soul Reaper's haste, whose delayed hit is 44k, up to 84k.
- Phase one (386, 447): three groups, each stepping for itself. Shamblings spawn in a 15 yd disc 15 yd in front of him,
  summoned at about 0:16, 1:16, 2:16, 3:16, out 5 s later; heal threat sends an
  untaunted one to a healer.
- The first winter comes at 3:05 at 25h, after a median 9 Shadow Traps, at 2:19 at 25n.
- His 70% phase change waits while he casts (the 1 s Shambling summon, the
  ghoul channel). 75-70% takes a median 24.5 s at 25n, 40 s at 25h. At 70% he
  walks to C and casts the winter 2.5 s later; its aura reaches 45 yd, the
  south edge 46 yd at 165-195°.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M, an Ice
  Sphere 26k and 78k.
- A stun cancels a Shambling's 1 s Enrage cast. Enraged it hits for 85-95k for 5 s, else 20-30k (25h).
- Winters: a Pain and Suffering strip hits a median 5-6. Ice Spheres walk to a random player from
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

**Compositions** (30 pulls, 10 a design; wipes: sixth death, his health then; 25n on `0e72df4a2`, 25h on `94687f26f`):

| | 25n kills (clean) | 25n wipes | He dies at | 25h wipes | He would die at |
|---|---|---|---|---|---|
| A | 7 (3) | 9:21, 33% | 13:35 | 9:12, 45% | 16:25 |
| B | 5 (4) | 10:10, 22% | 13:36 | 9:29, 43% | 16:25 |
| C | 5 (3) | 9:08, 34% | 13:39 | 9:36, 42% | 16:49 |

No design is weakest at 25h: best health a median 44, 40 and 40%, ranges overlapping.

**Open failures** by cost (25h on `94687f26f`, 25n on `0e72df4a2` unless said):

1. 25h, too slow even with nobody dead (Berserk 15:00), 105k a second in phase two (82k).
2. 25h, Spirit Bombs in his sword: 258 dead in 16 trips (r62).
3. 25h, Infest in phase two: 133 dead, 96 of them with 12 or more alive, two thirds in a carry (r63).
4. 25h, Val'kyr drops: 10.9 a pull, 3.6 dead of them in waves one to six (8.6), melee most. Her health stays (443).
5. Vile Spirits, 25n: Spirit Burst 8.6 deaths a pull, 1.03 a wave, two or more within 4 s on healthy members; no fix is left.
6. 25h, second winter, 17 pulls: Soul Shriek 34 dead, most 0.5 to 3.1 s after the second Quake as the raid walks in past a tank-held spirit, 12 of 19
   casts on his holder. Cause open: `UpdateQuakeWalk` gives that walk no detour.
7. Lost Harvests, 25n: 7 of 94 inside, 3 of 97 in the drain; a tank dead within 20 s of 5 of 10.
8. Raging Spirits, 25n (`cae373483`): 2.7 dead a pull, nearly all after the sixth death (the doc's Known gaps).
9. Shockwaves on the way into the first winter: 25h 12 into the raid, 19 dead; 25n 17, 10 dead (r62).
10. Wicked Spirits in the sword, 25h: 35 dead in 16 trips.
11. Guide misses, 25h: `386 ghouls`, `233a frenzy` (the check wants a button, saves answer some), `386 front` (its 5% line is too tight); not costed yet
    `edge walk` (16 of 17), `233e fm cover` (10 of 15).

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r48 work, but for the phase two heal hold, loose adds, ghouls on the death knight, `405 valkyr`, 25h's spheres, one line at 25n
  (47%), bursts on three or more and first swings.
- r49 to r57 (Harvest Soul, Defile, heals ahead, area stuns, 447, Soul Rip): work. Missed: lost Harvests, bursts.
- r58, no fire on a Val'kyr past 50 yd, Bloodlust in wave two, leftovers at the camp: work.
- r59, no way back into the raid for a Defile's target, a stone for the druid: work, both stay (r62).
- r60, warlocks, hunters and mages back alone from a drop, hunters 12 yd from him: works, all three stay (r62); 95% come back.
- r61, nobody shoots a Vile Spirit: works, stays (r63).
- r62, the sword's bombs dodged by their landing times, a Shadowfury kept for the way out: no pulls yet.
- r63, heals over time before each Infest, group heals right after it: no pulls yet.

**For 463's round two** (nobody shoots siphoners on heroic), a round of its own, baseline `94687f26f`:

- As many siphoners as before round 60, a median 12 up at wave six, but they kill less: Life Siphon 49 (123), Infest a minute with over 6 up 1.49 (2.31).
- Ranged aim at one for 14.5% of phase two, two thirds of that with 12 or fewer up, at those under 10% health: drop `SIPHONER_LOW_PCT`'s rule with
  `SIPHONERS_BEFORE_HIM`'s, else it wins a third.
- The study's back-out, Life Siphon over 25 in 30 pulls, is passed already (49): use 60.

**Ideas tried and rejected** (more in the boss doc's Duties, the older ones at the end of `history/the-lich-king.md`):

- A strong save after a lost Harvest (r49, r57): 1.6 of 20 tanks kept at best with every cooldown, the tanks in turn or kiting.
- The free tank waiting for a Shockwave due before the way out (measured, r58): he then leaves with the camp, 5 to 19 dead at 25n.
- Raid cooldowns saved for Infests in a carry (measured, r58): none is ready for 84 of 87 uncovered ones, the calm's dead 35 to 62.
- A looser stand against Spirit Bursts (replayed, r59): 0-7% fewer hits. Ranged keeping one Vile Spirit to its death: 3-7%.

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
460: Bloodlust stays at the second Val'kyr wave. 461: ranged leave siphoners alone until more than 12 are up (stays, its table at the
end of round 58 in `history/the-lich-king.md`). 463: the four Val'kyr study proposals, one round each in its order, the first is round 60.
465: ranged stay on him through the Vile Spirits (r61). 467: heals over time before each Infest, group heals kept for right after it (r63).
Every mechanic is polished until bots do it in every pull.

**Open questions:** (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50). May the free tank, due to leave for the first winter, first let its own Shambling's running Shockwave cast end
(1.25 s)? Round 58 waited for one still to come. Recommended: yes, if round 62 leaves over 2 unstopped (14 of 34 dead in 60 pulls came so).

## Round 63 (467: heals over time before each Infest)

**Read:** `94687f26f`, 30 pulls at 25h, for the baseline; `0e72df4a2`, 30 at 25n (window report and reader output), rounds 60 and 61 on a server
that kept up. Plan: `plans/the-lich-king-r63-build.md`.

**Verdict on round 62:** no pulls yet; it plays by itself, its table is at the end of `history/the-lich-king.md`.

**Verdict on round 61: it stays**, every design. 25n: Spirit Burst deaths a wave 1.03 (aim 1.02, out over 1.33), ranged aim at a spirit 0% (16%),
79k a second on him with 18 of 25 alive (70k, aim 76k), 17 kills (12 and 16 before, aim 18).

**Why:** an Infest (25h, 12 or more alive, no tanks) finds 11.8 members with a shield, 3.1 with a heal over time only, 4.8 with neither. Dead of
those hit: 0.45, 0.94 and 1.75%; up a median 1, 2 and 3 s. There are casts to spare: the holy priest wands 3.2 times in the 8 s before.

**The change**, one code path for every size and difficulty (`Jobs/LichKingHots`):

- While `lk.infest` is `1`, each healer with one gets a member of its own (`lk.hot`): Rejuvenation, Renew, or Riptide when ready. A member is
  open without a shadow absorb that lasts to the landing or a heal over time that lasts a tick (3 s) past it.
- Order: Weakened Soul past the landing first, then the most health points. Tanks are left out, their own healers have them.
- Nobody starts one with under 25% mana, a member in reach under half health, a raid cooldown to cast or a Harvest Soul's victim to heal.
  The row sits below spike answers, saves, shields, heals ahead and dispels. All three are instant, so walks go on.
- Wild Growth and Circle of Healing wait in the last 6 s (their cooldown), Chain Heal while it would land before the hit, about 2 s. A late
  Infest makes all three wait longer, up to 5 s (5% come over 1.2 s late, 1% over 2.1 s). None waits with a member in reach under half health.

**Where it leaves the plan:** the plan keeps healers in `healsAhead` out. At 25 those are always the paladin and the restoration druid, so 467's
druid would never cast. He takes part under the plan's own 10-man rule: only while every tank in reach is above 85%, 71% of the
samples, and any heal ahead due goes first. The others can't carry it: the holy priest is under 25% mana at 22% of the Infests and ends phase two at
19%, the druid at 61%. Tank healers by role stay out while another healer with such a spell lives.

**Doubts:**

- Wild Growth alone covers 1.1 members an Infest today and now comes after the hit, so 6 are open, not 5.
- At 25n no Infest kills in phase two, so there the change only costs mana.

**Next pulls must show** (30 at 25h, `--window`; the baseline is the new reader's on `94687f26f`):

| Figure | Before | Aim | Out |
|---|---|---|---|
| Members an Infest finds with neither, 12 or more alive | 4.8 | 1.5 | over 3.5: the healers don't get to it, look again |
| Infest deaths in phase two, 12 or more alive | 96 | 60 | over 85: the round out |
| Tank deaths by 6:15 | 9 | 9 | over 13: the druid out (`healsAhead`) |
| Healer mana at phase two's end | 38% | 38% | under 28%: the round out |
| Wild Growth; Circle of Healing; Chain Heal within 2 s after the hit | 24; 55; 81% | 60; 80; 85% | below before: that hold out |
| The holy priest's Renew; the druid's Rejuvenation in the 8 s before | 0.9; 1.5 | 2.5; 3 | none alone |

**The plan's figures against the reader's**, same 30 pulls: hits the same within 2%. The plan has 81 of 138 dead with neither, the reader 60 of 119: it
leaves out the 36 who fell from a Val'kyr with Infest on, and counts 17 more at landings where the plan's script had fewer than 12 alive.

**Reader:** `Infest covers`, `casts in the 8 s before an Infest` and `healer mana` in `--aims` and `--window`. **Places:** none. **Shared
code:** none. **Question:** none.

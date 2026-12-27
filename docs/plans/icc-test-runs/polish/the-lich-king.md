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
measures 402, 403, 410, 413, 414, 416, 423, 433, 445, 447, 463, 465 and rounds 48 to 62, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived (decision 177's form: rounds go on while each fix
holds for its own cause) for `winter adds`, `308 plague`, `add tank` and `enrage`, and 323's per-difficulty
back-out (332); 405 and 409g have none. Newest results: 30 pulls a size on `94687f26f` (rounds 60 and 61): 25h no kill, median end 40.0%
(49.0% on `7c35375cf`), best 36%; 25n 9 kills on a lagging server (16 on `7c35375cf`). 62 has no pulls yet.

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

**Compositions** (30 pulls, 10 a design; wipes: sixth death, his health then; 25n on `94687f26f`, the lagging window):

| | 25n kills (clean) | 25n wipes | He dies at | 25h wipes | He would die at |
|---|---|---|---|---|---|
| A | 2 (0) | 9:01, 35% | 13:37 | 9:12, 45% | 16:25 |
| B | 4 (2) | 9:15, 30% | 12:30 | 9:29, 43% | 16:25 |
| C | 3 (1) | 9:16, 31% | 12:49 | 9:36, 42% | 16:49 |

No design is weakest at 25h: best health a median 44, 40 and 40%, ranges overlapping.

**Open failures** by cost (`94687f26f`, 25n figures on `cae373483` unless said):

1. 25h, too slow even with nobody dead (Berserk 15:00), 105k a second in phase two (82k).
2. 25h, Spirit Bombs in his sword: 258 dead in 16 trips (r62).
3. 25h, Infest in phase two: 133 dead, two thirds in a carry; no cooldown is ready for more.
4. 25h, Val'kyr drops: 10.9 a pull, 3.6 dead of them in waves one to six (8.6), melee most. Her health stays (443).
5. Vile Spirits, 25n: Spirit Burst 7.8 deaths a pull, two or more bursts within 4 s on healthy members; no fix is left, r61 trades for speed.
6. 25h, second winter, 17 pulls: Soul Shriek 34 dead, most 0.5 to 3.1 s after the second Quake as the raid walks in past a tank-held spirit, 12 of 19
   casts on his holder. Cause open: `UpdateQuakeWalk` gives that walk no detour.
7. Lost Harvests, 25n: 9 of 69 inside, 4 of 73 in the drain (`94687f26f`); a tank dead within 20 s of 7 of 13.
8. Raging Spirits, 25n: 2.7 dead a pull, nearly all after the sixth death (the doc's Known gaps).
9. Shockwaves on the way into the first winter: 25h 12 into the raid, 19 dead; 25n 12, 7 dead (r62).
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
- r61, nobody shoots a Vile Spirit: open until 30 more 25n pulls. On the lagging ones Burst deaths a wave 1.69 (out over 1.33), aim at a spirit 0%.
- r62, the sword's bombs dodged by their landing times, a Shadowfury kept for the way out: no pulls yet.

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
465: ranged stay on him through the Vile Spirits, out if a wave's Spirit Bursts kill a fifth more (r61).
Every mechanic is polished until bots do it in every pull.

**Open questions:** (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50). May the free tank, due to leave for the first winter, first let its own Shambling's running Shockwave cast end
(1.25 s)? Round 58 waited for one still to come. Recommended: yes, if round 62 leaves over 2 unstopped (14 of 34 dead in 60 pulls came so).

## Round 62 (the sword's Spirit Bombs; a stun ready for the way out; rounds 59 and 60 judged)

**Read:** `94687f26f`, 30 pulls at 25h and 30 at 25n, and the 30 at 25h on `7c35375cf`. The 25n pulls ran on a lagging server at 500-580 s, so
round 61 stays open.

**Verdict on round 60: all three classes stay.** 25h, `7c35375cf` to `94687f26f`:

| Figure | Before | Now | Limit | |
|---|---|---|---|---|
| Drops back on the floor: warlocks; hunters; mages | 0 | 68 of 77; 55 of 55; 50 of 50 | 50% | met |
| Dead by a drop in waves 1-6, a pull | 8.6 | 3.6 | 8 | met |
| Alive at wave six; his health | 18; 51.1% (`cd3671c36`) | 22; 47.5% | - | met |
| Called ones freed a wave | 1.10 of 2.85 | 1.16 of 1.53 beside one left alone, else 1.45 of 2.79 | 40% | met |
| Steady Shots a minute on him; time under 10 yd | 4.1; 73% | 10.0; 35% | 6; 40% | short of 12 and 20% |
| `called circle` | - | 15 of 101 | 25% | short of 10% |

At 25n 23 of 23, 24 of 24 and 26 of 26 come back; hunters are under 10 yd 52% of the time there.

**Verdict on round 59's open lines:** healing priests back 4 of 6 and 7 of 9, 11 of 15 (out under 7 in 10), no Harvested Soul from a druid: the stone
order stays. Killing Sprees at 25n 6.7 and 6.3 a pull (out under 5.5), 0.27 a rogue's minute in both: stays.

**1. Spirit Bombs wipe the raid in his sword (25h).** Half the pulls now end at 39-40% there or just after it. 16 trips in 15 pulls: 302 in, 314
died, 258 to bombs, mostly to two blasts within 2 s. Root cause: `LeaderDodge` kept 13 yd off every bomb in the air, then off all under 14 yd up, about 15
of them. In a 20 yd ring no such spot is left, so it read `stuck` and stood 2 to 7 s under bombs about to land.

- Each bomb's blast is known 9.5 s ahead (doc, Mechanics). About 2.5 fall a second, 1.5 of them on the pile.
- Now: the group stands until one is due on it within 5 s, then takes the nearest walk no known blast catches on the way or at its end, 12 yd clear, else
  10.8, else the one with the fewest and latest.
- The group's place follows the leader onto each dodge spot. After a 2 yd step it could stay on the old place (three times in the 16 trips, 11 to 22
  raiders), which the smaller 10.8 yd berth no longer forgives. The simulation leaves this out: there the group always follows.
- Simulated with the traces' rates, 80 trips: two blasts within 2 s in 61-76% of the trips before, 1-5% now; blasts on the group 3.5-4.4 before, 0.4-0.6
  now; walking 60% before, 45% now. The old rule's share matches the pulls.

**2. No stun left for the way out's Shockwave (25h).** 10 and 12 casts into the raid, 6 and 7 stopped, 15 and 19 dead (the 30 in the State were all moves). All
were the free tank's own Shambling.

- What makes one deadly at 25h: not health (full, 27-38k), no Enrage. It hits for 43-227k, and the group still stands on its ring stands, up to 10 in one cone.
- All 13 stopped ones drew a stun. In the 9 others no melee kept one, the free tank's own was 8 to 39 s old, and the warlock's Shadowfury, 20 s
  cooldown, 4 to 17 s old, or the warlock dead (one, 4 dead). 180 and 183 Shadowfuries in phase one went out by the warlock's own rotation, 46 and
  44 on a call.
- Holding it off the rotation is not enough: 2 of the 8 went out on a call, and in 3 more a Frenzied one stood to draw it, 15 dead together.
- Now: with a Shambling alive no Shadowfury by rotation; from 34 s before the forecast 70% and on every move none on a Frenzy, and on an Enrage only
  with nobody else and no Tranquilizing Shot.
- Reach is no limit: 11 to 36 yd in those casts, 39.5 with the Shambling's 8 yd. 30 of the 34 dead had a living warlock in reach.

**Next pulls must show** (30 at 25h, `--window`; the last two lines from 25n; `7c35375cf` in brackets):

| Figure | Before | Aim | Out |
|---|---|---|---|
| Dead to Spirit Bombs, a trip | 16.1 | under 4 | over 10: the walk rule out (`LeaderDodge`) |
| Two blasts within 2 s, of those inside | 67% | under 15% | over 40%: same |
| Dead to Wicked Spirits, a trip | 2.2 | 2 | over 5: stand longer (`BOMB_SOON_MS` 4000) |
| Shadowfury ready as the free tank leaves | 1 of 30 | 24 | under 15: the hold leaks, look again |
| Way-out Shockwaves into the raid not stopped | 5 (4) | 2 | over 5: both Shadowfury rules out |
| Dead to them | 19 (15) | 5 | over 15: same |
| The free tank dead before phase two | 1 of 30 | 1 | over 4: the Frenzy rule out (`furyKept`) |
| Way-out Shockwaves into the raid not stopped, 25n | 7 (6) | 3 | none alone |
| Round 61's four lines | | | its table, end of `history/the-lich-king.md` |

**Doubt:** the free tank's Shamblings are stunned less in phase one. Followers walk 2 yd behind the leader at the median, 5 at p80: the 0.5 s trail covers
3.5.

**Not built:** the free tank standing still while its own Shambling casts. It set off 0 to 0.7 s into three of the casts (14 dead) and turned the cone onto
the camp, but this is round 58's ruled-out wait in small. See Open questions.

**Reader:** the `Shadowfury` and `heroic trips` lines of `--aims` and `--window`. **Places:** none. **Shared code:** none.

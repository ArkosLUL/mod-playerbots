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
measures 402, 403, 410, 413, 414, 416, 423, 433, 445, 447, 463, 465, 470, 471 and rounds 48 to 74, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived (decision 177's form: rounds go on while each fix
holds for its own cause) for `winter adds`, `308 plague`, `add tank` and `enrage`, and 323's per-difficulty
back-out (332); 405 and 409g have none. Newest judged: rounds 69 and 70, 30 pulls a size on `3877c84c9`: 25h no kill, best 12%; 25n 19 kills.
Round 71 is out (windows 273 and 274, the verdict is in the last round of `history/`); round 72 is on test without it.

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

**Compositions** (`3877c84c9`, 30 pulls a size, 10 a design; wipes: sixth death, his health then):

| | 25n kills (clean) | 25n wipes | 25h wipes | He would die at, 25h |
|---|---|---|---|---|
| A | 7 (2) | 8:35, 29% | 10:17, 42% | 17:33 |
| B | 4 (3) | 9:04, 28% | 9:18, 40% | 15:21 |
| C | 8 (6) | 9:22, 30% | 9:19, 41% | 16:26 |

At 25h A loses most to Val'kyr drops (3.6 of a pull's first six deaths, 2.5 in B, C): no warrior or bear tank, two stuns fewer.

**Open failures** by cost (on `3877c84c9` unless said):

1. 25h, too slow even with nobody dead (Berserk 15:00): 127k a second in phase two.
2. 25h, Val'kyr drops: 3.9 dead of them a pull in waves one to six. Her health stays (443).
3. 25h, Spirit Bursts between two trips: 89 dead in 32 clean windows before the Berserk, 13 after it. Two bursts within a second on the stack; no mend
   within the rulings found (r72).
4. 25h, the second winter: 2.7 dead each.
5. 25h, Infest in phase two: 75 dead with 12 or more alive, 45 in a carry, nearly all from its tenth cast on (r68's question).
6. Vile Spirits, 25n: Spirit Burst 1.08 dead a wave.
7. 25h, his tank dead in phase three with the raid up: 10 before the Berserk, 6 after it, in 7 of 21 pulls. Seven within 13 s of a return that crosses (r72's
   change), two to a swing and Soul Reaper's strike within a second (r72's question).
8. 25h, phase one Shockwave: 16 dead in 2 pulls (`2ec4d1f28`), the raid walking past with no stun kept.
9. 25h, Soul Shriek within 40 s of the second Quake: 17 dead; in phase two and the first winter about 25 (`2aad9b056`): the doc's Known gaps,
   and `KeepReaperReach` pulling the free tank between spirit and raid.
10. Lost Harvests, 25n (`a3b22a94c`): 7 of 94 inside, 3 of 97 in the drain; a tank dead within 20 s of 5 of 10.
11. Raging Spirits, 25n (`cae373483`): 2.7 dead a pull, nearly all after the sixth death (the doc's Known gaps).
12. Guide misses, 25h, not costed: `386 ghouls`, `233a frenzy`, `233e fm cover`.

**Fixes in place** (what each does: the boss doc's Duties):

- r1 to r67 work, but for the phase two heal hold, loose adds, ghouls on the death knight, `405 valkyr`, 25h's spheres, one line at 25n
  (47%), bursts on three or more, first swings and lost Harvests. r63's heals over time cover the raid at each Infest, deaths not down: they stay (471).
  r67's broken casts and its casters beside the middle: mended by r69.
- r68, Bloodlust at the pull and in the first window after his sword: out (r70). Weak raiders healed up before Infest: stays.
- r69, casts broken as the second winter starts, its side by the shortest way out, spheres first before the walk in, casters beside the middle only after his
  sword; r70, Bloodlust in the second Val'kyr wave: stay.
- No pulls yet: r71 (hunters, mages and warlocks apart from the pile in phase two), r72 (the Defile after his sword off the raid's way).

**Ideas tried and rejected** (more in the boss doc's Duties and at the end of `history/the-lich-king.md`):

- Everybody 28 yd out from 41% (r67): 12.7% of the damage on him. One shooter on the second winter's spheres: 52% burst.
- Bloodlust at the pull and after his sword at 25h (r68): 115k a second in phase two for 130k, 114 dead to Infest there for 64 (r70).
- Of the seven only warlocks, mages or hunters apart, or all of them at (281, 30) or (240, 22): replayed, no better (r65's plan).
- A third sphere shooter (r69): with two, 4% burst until the Quake. Standing 3 s at the second Quake: raiders in the Soul Shrieks.
- Healers who stop for a due spike in phase three (r72): the engine gives a moving healer instants only, so there is no cast to stop for.
- A looser stack against Spirit Bursts (r72): replayed, 0-14% fewer raiders hit.
- Both tanks leaving 1.5 s after the second Quake's cast (r66): more hit by shrieks.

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
second (nobody shoots a siphoner, replaces 461) round 64, the third (kept against its plan's advice, 471) round 71.
465: ranged stay on him through the Vile Spirits (r61). 470: the third study's proposals, 1 and 2 r66, 3 (replaces 410's gaps in the second winter) and 4 r67, 5 r68, judged out, so 460 holds again (r70).
471: the free tank stands for his own running Shockwave on the way out (r66); r63's heals stay; raiders under 60% healed up before each Infest (r68). 467: heals over time before each Infest, group heals kept for right after it (r63).
Every mechanic is polished until bots do it in every pull.

**Open questions:** a save on his tank for a Soul Reaper strike forecast to kill in phase three (r72); one healer an Infested member (r68); the edge stand with siphoners alive (r69); (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50).

## Round 72 (the Defile after his sword, 25h phase three)

**Read:** 30 pulls at 25h on `3877c84c9` (window 271, rounds 69 and 70 in, 71 not), 21 of them in phase three; 25n's 30 for the verdict only.

**Verdict on round 69: stays.**

| Figure | Before | Now | Aim | |
|---|---|---|---|---|
| 25h, dead in the storm's first 8 s | 17 | 5 | 5 | met |
| 25h, hit by it three times or more | 66 | 13 | under 30 | met |
| 25h, spheres burst in the second winter | 42 of 184 | 20 of 175 | under 12% | met |
| of those, after the Quake | 37 of 66 | 8 of 48 | under 1 in 4 | met |
| 25h, Ice Burst dead there | 41 | 18 | 15 | near |
| 25h, puddle dead there | 4 | 1 | 4 | met |
| 25h, into Raging Spirits by the Quake | 6.3M | 5.8M | 8M | missed, at its limit; the spheres it pays for are gone, so it stays |
| 25h, dead to Soul Shriek within 40 s of the Quake | 17 | 17 | 17 | met |
| 25h, second winter deaths each | 3.9 | 2.7 | 2.5 | near |
| 25n, bursts on three or more | 344 | 161 | 175 | met |
| 25n, Spirit Burst dead a wave | 1.24 | 1.08 | 1.03 | near |

**Verdict on round 70: stays**, the lift before Infest too. Phase two's damage 115k → 127k a second (aim 130k), its Infest deaths 114 → 75 (aim 60, out over 87), second winters
begun with 20 or more 13 → 16 (aim 19), a later Bloodlust in 29 of 30.

**1. His tank dead with the raid up** (failure 7): 16 in 7 pulls, 10 before the Berserk. The other 6 are the Berserk's; the reader now splits them.

- 7 of the 10 fall within 13 s of a return from his sword, at 6 returns. He casts Defile within a second of it onto the stacked raid, which at the second and later returns also starts over the middle to
  its new camp. The target ran by the camp from before the crossing and towards the middle, so the puddle landed on the raid's way: whoever stood within 13 yd stepped off, waited out the
  cast and then walked round it.
- 13 such returns with 17 or more alive: half the healers were over at a median 6.8 s. His first swings land at 4-8 s, Soul Reaper's strike at 7-11 s. Later than 6 s his tank died in 5
  of 7, sooner in 1 of 6. Good landings went outward, (245°, 35.7) in one; bad ones across, (143°, 19.6), (39°, 20.1).
- The report's cause, healers walking, is true of every such return, so it does not tell the deaths apart. Its mend (a hold on `DueSpike`) can't work: `CanAnswer` gives a moving healer only
  instants, which it casts on the walk anyway.
- Two more (631_80, 11:22 and 11:52) had healers standing: a swing and Soul Reaper's strike 0.8 and 0.1 s apart, no save up. No heal answers that: the question below.

**2. Spirit Bursts** (failure 3), no change. 80 of the 89 dead before the Berserk had another burst within 8 s before, a median 0.6 s, 49 with no heal between: ten spirits wake within
5 s and one soaker catches few. He is named 1-2.7 s before the first descends and in place in time. Only 7 deaths fall within 13 s of a return, so the two failures do not share a cause.
A looser stack replayed: 0-14% fewer hits.

**The change** (phase three, every size and difficulty):

1. **The target runs off everyone's way** when more than half of those with a place (of the players only a tank) have 10 yd or more to it: to the nearest spot within 18 yd that is 12 yd or more from every
   raider's line to its place, away from the camp, 40 yd from the middle at most. None there: the old rule.
2. **The crossing is known first:** the tick picks the camp before the run spot (phase two too), and picks the spot again when the camp moves within 1 s of the cast,
   as well as the spread from a target that does not run.
3. **Who is clear in time walks on:** a raider whose own walk takes it 14 yd off the landing before the cast ends no longer stops for it. Not the soaker nor whoever walks a trap off.

**Why anybody walks:** nobody walks more; the target runs up to 18 yd, not 30. Replayed on those returns, raiders that go straight / wait / go round: 292 / 27 / 53 → 369 / 1 / 2; at first
returns 258 / 21 / 67 → 303 / 17 / 26.

**Next pulls must show** (30 at 25h, `--window`):

| Figure | Now | Aim | Out |
|---|---|---|---|
| Half the healers over after a return that crosses | 6.8 s | 5.5 s | |
| later than 6 s | 7 of 13 | 2 | over 40% |
| His tank dead within 13 s of one | 6 of 13 | 2 | 6 of 13 or more |
| His tank dead with the raid up, before the Berserk | 10 | 5 | |
| Spirit Burst dead a clean window, before the Berserk | 2.8 | no more | over 3.4 |
| Dead to a Defile in phase three | 0 | 0 | 3 |
| Others hit as one lands at a return | 0 in 42 | 0 | over 0.1 each |
| Puddle hits in the 32 s after a return's Defile | 37 in 42 | fewer | over 80 |

**Reader:** `--aims` and `--window` have a line on the returns the raid crosses at, and say how many burst and tank deaths come after the Berserk.
**Places to check:** none fixed; the run spots are picked live on accepted floor. Typical ones (z 840.857): (519.4, -2092.3), (488.8, -2092.9), (488.8, -2156.4), (521.6, -2157.0).
**Shared code:** none. No new probe.
**Question:** may a save (his own button or another's) go up in phase three when the forecast says Soul Reaper's strike will kill him? Today they wait there until after the strike, and 12 of
61 strikes killed him. Recommended, only for a strike forecast to kill; a yes changes the cooldown plan, a no leaves the deaths where a swing lands with the strike.

## Round 74 (area spells and the last wave in phase two, proposals 5 and 6 of the race study)

**Read:** 30 pulls a size on `fa6d0178e` (window 276: round 72 in, 71 out), 25h and 25n; four older 25h windows (265, 267, 268, 271) for the replays. No verdict on round 73, whose pulls are not
flown yet; round 72's is in round 73's entry.

**1. Area spells between waves.** With nobody to be freed coming or carried, the dealers of a 25h pull cast 58 area spells (mage 19, hunter 11, druid 11, rogue 10, priest 8), 77% of them with two or more
siphoners within 16 yd of him. Two siphoners and he already are the three targets the class rotations want, and nobody needs a siphoner dead. A caster gives him less by it than by its single-target spells.

- **Change** (`2e603c157`): the class rotations' Blizzard, Hurricane, Volley, Mind Sear, Rain of Fire, Flamestrike, Fan of Knives and cat Swipe are held in phase two between waves, and one still channelled at the last
  let-go is cut (`splash stop`). Free again once a Val'kyr of the next wave can be attacked, a median 2.6 s before the grab; in 3 of 67 waves (12 pulls) none could before it.
- **Never during a carry,** an ignored wave included. **Leftover adds:** the hold is off while a Shambling, ghoul or spirit lives. Replayed: 1 of 123 calm seconds a pull has one alive, and leaving area spells on for it
  costs nothing (6.0 s stays 6.0). At 25h two or more never stood in the pile.
- **Replayed, phase two's length** at each spec's own rates: 6.0 s shorter at 25h, better in 20 of 20 finished pulls (A 9.1, B 3.5, C 5.1); 4.6 to 9.3 s in the older windows. 25n 0.4 s: no siphoners there, 2 casts a pull.

**2. The last wave.** Waves fought from 41.3 to 43.4% took 20-48 s to the winter, the 4 ignored ones 1.4-10.8 s with nobody dead.

- **Change** (`57b6433f0`, `e46ecd30a`): a wave is ignored as well when the raid takes him to 40% within 20 s of the grab on heroic, 12 s on normal. The rate is this pull's own: his loss between its waves for each living dealer on foot,
  times 0.8, less one dealer for each Val'kyr of a wave, three at 25 man and one at 10. 41% stays as the floor, a wave already carrying is still finished, stuns and slows go on.
- **Review** (`e46ecd30a`): it is judged from the first Val'kyr shown, attackable or not, as in the replay. Before, a wave none of which could be attacked before the grab was always fought, and the first of three
  counted as one, so more waves than replayed would have been ignored. The choice also holds now while everybody carried comes back alone.
- **Why not 10.8k a dealer:** the sheet's number is 25h's; between waves a dealer gives 12.6k there and the like of 16.3k at 25n. The 0.8 is what ignored waves gave of the calm's rate (a median 0.84), less what change 1 adds to that calm.
- **Replayed as built:** 25h window 276: 3 more waves in 20 finished pulls, 8.9 s each, 0 dead for 0. All 103 finished 25h pulls: 12 waves, 9.1 s each, 10 dead for 11, so 0.8 a wave, over the plan's aim of 0.3; most in window 267.
- **25 normal:** 16 s would ignore 2 waves in 26 pulls and kill 3 for 1, 20 s kills more. At 12 s none of the 26 changes, so nothing is gained or lost there yet.

**Why anybody walks:** nobody walks for either change. In an ignored wave the ranged no longer step after a Val'kyr and he is not dragged.

**Next pulls must show** (30 a size, `--window`):

| Figure | Now | Aim | Out |
|---|---|---|---|
| 25h, area spells between waves, a minute | 25.8 | under 5 | |
| 25h, on him between waves, up to 6 / 7-12 siphoners | 186k / 188k | 195k / 197k | change 1: under 180k in both |
| 25h, phase two's length in the pulls that finish it | 269 s, median 279 | 262 s | change 1: longer, with the damage above not up |
| 25h, waves ignored above 41% | 0 | 3 to 5 | |
| 25h, dead in each of those | - | 0.3 | change 2: over 1 |
| 25h, second winters begun with 20 or more alive | 17 of 30 | 17 | |
| 25n, phase two's length | 183 s | no longer | change 1: over 190 s |
| 25n, waves ignored above 41%, dead in each | 0 | 0.3 | change 2 on normal: over 1 |
| 25n, kills | 19 of 30 | 19 | under 15 |

Each change comes out alone, change 2 as `e46ecd30a` and `57b6433f0` together. 25h's phase two also moves with round 73, so judge change 1 by the casts and the damage between waves first.

**Reader:** `--aims` and `--window` say phase two's length, the area spells between waves by class with the siphoners in reach, and the waves grabbed at 43.5% or less, ignored or fought, with their seconds and dead. Traces log
no damage on creatures, so what an area spell hit is read from who stood in its reach.
**Places to check:** none new.
**Shared code:** none. No new probe: an ignored wave has a passenger to free and no `lk.focus`.
**Question:** none.

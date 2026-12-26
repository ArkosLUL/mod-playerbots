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
measures 402, 403, 410, 413, 414, 416, 423, 433 and rounds 48 to 50, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived (decision 177's form: rounds go on while each fix
holds for its own cause) for `winter adds`, `308 plague`, `add tank` and `enrage`, and 323's per-difficulty
back-out (332); 405 and 409g have none. The newest results are `e548a2feb`'s (round 49, 30 pulls at 25n); rounds 43
to 49 are settled.

**Fight model** (builds `71cd04ca2` to `e548a2feb`):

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
- Phase three at 25n starts at a median 8:19 with 39% left; 20 or more alive do 59k a second on him, so 10% comes about
  14:53, 7 s before the Berserk, a minute sooner in C. 27 of 30 pulls enter it with 20 or more. Harvest Soul comes 14 s
  after the second Quake, then every 75 s: six ticks of 11.6k on 27k health, then up to 60 s inside. A lost one
  triples his swings for 15 s, 47k to 154k on a tank's 61k: 15.8 deaths a minute, else 2.0, 3.3 with one tank.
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

**Compositions on `e548a2feb`** (30 pulls at 25n, 10 a design; 0 clean, 1 kill at 13:36 in C):

| 25n | Sixth death, his health then | Best, median | Second winter; phase three | Spirit Burst deaths; past the edge |
|---|---|---|---|---|
| A | 8:48, 39% | 28, 34% | 10; 9 of 10 | 124; 24 |
| B | 9:11, 36% | 18, 32% | 10; 10 | 126; 5 |
| C | 9:25, 37% | 10 (the kill), 31% | 10; 10 | 112; 2 |

25h (`360f5758b`): best 40%, median 53% (49% in round 47); it waits for the answer on the Val'kyrs' health. 29 of window 232's 31
raids had no healthstones (the soulwell failed before the pull; not this strategy's).

**Open failures**, ranked by what they cost (25n on `e548a2feb`; `--guide` misses are `b41aa01fd`'s, 25h; 25n of 30):

1. Vile Spirits, 25n (r50): Spirit Burst 12.1 deaths a pull, the largest cause of the collapse in 16 of 30; 148 of 985 bursts on
   three or more. A third of the dead in the 10 waves without a soaker, 48 as the raid crossed into the last wave.
2. Val'kyr drops in design A, 25n: 22 of its first 60 deaths.
3. Lost Harvests, 25n: 16 of 42, a tank dead after 14 of them. Healers inside 1 of 10 back.
4. The Berserk, 25n: 7 s of margin with the raid alive; next picks 13 (4-5 s) and 15.
5. Val'kyrs at 25h: 0.74 freed a wave. Damage, not play (r48): her health modifier is the user's.
6. Raging Spirits, 25n: 18 dead in the second winter with two thirds up; first swings 14 of 182.
7. Damage at 25h: 73k a second on him in phase two; `323 dps` 20; 13.
8. Infest at 25h, phase two: 1.24 deaths a minute; picks 8 and 11 are for 25h.
9. Shamblings and ghouls: `386 ghouls` 30; 30, `386 two dead` 3; 21, `386 front` 9; 13.
10. Heals ahead: `413 ahead` 20; 25, `414 ahead` 5; 22.
11. `233a frenzy` 29 at 25h; `233c shriek` 11; 5; `valkyr drag` 0; 11, `edge casters` 3 of 24; 9 of 13, `push` 1 of 4; 8,
    `healer split` 2; 7.

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r40 (to 409g): work. Partial: the phase two heal hold (r12-r28), loose adds (r30-r34), ghouls on the
  death knight (r35-r37), `405 valkyr` (r39).
- r41 (410, 412), three winter groups and Misdirection: works, the 25h spheres partial. r42 (413), heals ahead of
  the hits: works. r43 (414, 416), the same in phase two, one Val'kyr at a time: works. r44 (423), a stun kept for a
  Shockwave, cooldowns for the first wave: works. r45 (424), Shockwaves in the forecast: works.
- r46 (433), the spirits aside at the Quake, the raid straight in, taunts before the root ends: works.
- r47 (433), one camp for phase two's grabs, ranged and healers standing in a carry, only a Defile's target runs,
  siphoners after him, no ghoul taunts in a winter: works. Missed: one line at 25n (47%), first swings.
- r48 (433), the second winter on his side off the puddle, the free tank on the Vile Spirits, the spirits aside at
  the second Quake too: works. Missed: Spirit Burst deaths, bursts on three or more, first swings.
- r49 (433's 9), the Harvest Soul won inside by damage dealers, its victim kept through the drain, the strong save in Soul
  Reaper's haste, the second winter's side measured from the raid: works. Missed: healers inside.
- r50, a wave kept open until its spirits are born, the crossing once the old ones are gone, a second stop for death knights and
  shadow priests: no result yet.

**Ideas tried and rejected** (more in the boss doc's Duties, the older ones at the end of `history/the-lich-king.md`):

- A threat brake alone against spirit flips (r5): spells in flight, procs and DoTs carry a braked DPS past it.
- A cure slack past jump reach (r27): the core's player reach is exactly 10 yd 3D.
- The heal hold in phase three (r28, reasoned): its stack walk is the side flip away from Vile Spirits.
- An immune damage dealer 10 yd ahead for the Vile Spirits (to r47): 95 of 445 bursts on three or more (433).
- The second winter always north (to r47): 433.
- A strong save after a lost Harvest (r49): a tank dead after 14 of 16.
- The second winter's side only kept as first picked (replayed, r49): its way out fouled in one more pull.
- Freeing the called Val'kyr faster by stopping area spells (measured, r48): their casters do no less to her.
- The free tank's spot clamped to 5 yd (replayed, r46): the cone on a camp member twice as often.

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
12 is left out for the brake;
the Val'kyrs keep their 1.3 health modifier until the user decides;
25h judged by how far it gets, 25n by kills. The 90% threat brake stays.
Every mechanic is polished until bots do it in every pull.

**Open questions:** the Val'kyrs' 1.3 health modifier and (150, 8) as the first camp (both with round 48); the test harness waiting
during his outro (round 49); the free tank taunting Vile Spirits, a video of a healer inside the sword, pick 12 against the brake
(round 50).

## Round 50 (phase three: the Vile Spirits, and a second stop in the sword)

**Read:** the plan `plans/the-lich-king-r50-tactics.md`; the 30 pulls at 25N of `e548a2feb`, 1 kill, whose figures these are. The
plan's scripts were run again and agree with it, but for the two points under Reader.

**Round 49, settled** (18 or more alive):

| 25N | Before | Now (A, B, C) | Verdict |
|---|---|---|---|
| 1 back from his sword | 17 of 32 | 26 of 37 (3 of 8, 13 of 17, 10 of 12) | works for damage dealers, 25 of 27; healers 1 of 10, **missed** |
| 2 dead in the drain | 12 of 44 | 5 of 42 (1 of 9, 1 of 18, 3 of 15) | aim 1 in 10, just missed; stays |
| 3 a tank dead within 20 s of a lost one | 21 of 27 | 14 of 16 (6 of 6, 4 of 5, 4 of 5) | over its back-out of 3 in 4: out |
| 2, 3 his tank dead in a covered Soul Reaper | 7 of 63 | 7 of 66 | under the back-out |
| 4 dead in the second winter's first 12 s | 36 in 29 | 3 in 30 | aim 5, works |
| pulls at 10% | 1 | 1 (C) | aim 3 to 8, **missed** |

**Root causes:**

- *A wave closed before it was born.* `UpdateVileWave` ended a wave 2.0 s after its cast when it saw no spirit, and the first one
  comes 1.3 to 2.9 s after it. Then nobody soaks and the raid stands tight: 9 of 80 waves with both tanks alive (A 5, C 4; the
  reader counts who lives 5 s in, 8 of 79), 12.6 deaths each, against 1.5 in a kept one.
- *Crossing into the last wave.* Raid and soaker changed sides at the cast, while old spirits still flew in 56 of 75 waves. In kept
  waves a burst before the next cast hits 0.58 of the raid and lands on a tank in 76%, after it 1.95 and 40%.
- *One stop in the sword.* Two death knights cast Mind Freeze, the Rip ran on, and nothing else was tried; one of three shadow
  priests had no stop.

**Built:**

1. *A wave ends no sooner than 5 s after its cast* (`Jobs/LichKingVile.cpp`).
2. *The raid crosses once the old spirits are gone.* Side, soaker and stands stay while a woken spirit lives, at most 4 s after
   the cast, less once a puddle reaches his tank's place or one of the raid's. The new spirits sleep until 16.5 s, crossing takes 8 to 9 s.
   The shields still count from the cast. Nobody walks more; the walk only starts later.
3. *No strong save after a lost Harvest.* The one in Soul Reaper's haste stays (433's pick 9).
4. *A second stop in the sword:* Strangulate for a death knight, Silence, then Dispel Magic, for a shadow priest. All land: the Rip is
   a magic channel that a silence stops, and Dispel Magic is allowed in Shadowform (spell data).

One code path for all sizes; 1 and 2 act on heroic too, 4 only on normal, as heroic has no warden.

**Reader.** `--vile`, `--aims` and `--window` have a line for 1 and 2. Two of the plan's figures were wrong:

- It counts 55 deaths after the next cast; they are 48 members, as a member in two bursts at once was counted twice.
- "The button was pressed in 4, and a tank died each time": the strong save came in 3, and in one of them (631_17, 23 alive) the
  tank that pressed it lived; the fourth cut is a Survival Instincts in the one pull without a dead tank (631_25). So cuts may help
  there. It goes by its back-out all the same: in the other 11 no cut came, most of them spent before.

**Next pulls must show** (30 at 25N, `--window`; 18 or more alive):

| Change | Before | Aim | Out |
|---|---|---|---|
| 1 waves without a soaker 5 s in, two tanks alive | 8 of 79 (A 4, C 4) | 0 | |
| 1, 2 Spirit Burst deaths a pull | 12.1 | under 8.5 | not under 11 with the line above at 0 |
| 2 raid hit a burst after the next cast | 1.95 (A 1.56, B 2.58, C 1.42) | under 1.0 | no fall over 40 waves |
| 2 killed there | 48 in 57 waves | under 26 | |
| 2 a quarter of the raid still crossing as the spirits wake | 5 of 79 | no more | over 1 in 10 |
| 3 his tank dead in a covered Soul Reaper | 7 of 66 | - | over 1 in 5 |
| 4 death knights and shadow priests back | 0 of 2, 2 of 3 | 3 in 4 | under half after 8 |
| pulls at 10% | 1 of 30 | 3 to 5 (a guess) | |

A gains nothing from 2 in the replay (25 raid hits to 23; B 117 to 63, C 78 to 32); it gains from 1.

**If it fails:** the raid parked by C as the spirits wake: a puddle on the new side slides the stack there, most of
today's 5 of 79 waves.

**Places:** none new.

**Next:** the free tank taunting spirits that pass him (the plan's 5), once 2 is judged and question 1 is answered. Then
`raid-positions` with the looser stand: loose without a soaker 1.36 raid hits a burst, tight behind him 2.43. Of the approved picks 13
and 15 for the margin at 25N, 8 and 11 for 25H.

**Questions:**

1. May the free tank taunt Vile Spirits? Decision 94 holds back Army of the Dead, stuns and knockbacks on them until pulls meet
   them, which they now do. Recommended: yes.
2. A video of a healer, best a holy paladin, winning inside the sword on normal: healers came back 1 of 10 times.
3. Pick 12 (looser threat rules) is in decision 433, but "the 90% threat brake stays" is in the answers above. Which holds? The brake
   costs all 18 dealers together 209 s a pull in A, 387 s in C. Recommended: pick 12 as approved, in a round of its own.

**Shared code:** none.

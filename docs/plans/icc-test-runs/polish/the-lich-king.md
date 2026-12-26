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
measures 402, 403, 410, 413, 414, 416, 423, 433 and round 48, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived (decision 177's form: rounds go on while each fix
holds for its own cause) for `winter adds`, `308 plague`, `add tank` and `enrage`, and 323's per-difficulty
back-out (332); 405 and 409g have none. The newest results are `b41aa01fd`'s (round 47); rounds 43 to
47 are settled by them.

**Fight model** (builds `71cd04ca2` to `b41aa01fd`):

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
  10 yd round him at about 3 yd/s, first shot at a median 5 s before one bursts
  (`d0bdaba21`). A Raging Spirit every 20 s, rooted 3 s; its first Soul Shriek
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

**Compositions on `b41aa01fd`** (30 pulls a size, 10 a design, all wipes, 0 clean): 25n A, B, C lose the sixth raider at
8:36, 8:34, 8:37 with him at 39%, best 25, 24, 26%; 27 reach the second winter, 19 the Vile Spirits; the kill would
come at 13:27-14:04. 25h 7:17-7:50 at 55-59%, best 40% in each; all reach phase two, 2 the second winter; the kill
would come at 16:26-16:46, past the Berserk at 15:00.

**Open failures**, ranked by what they cost, pulls missed on `b41aa01fd` (25h; 25n of 30):

1. Val'kyrs at 25h: 13.8 deaths a pull over the edge, `valkyr drops` 30; 10, `416 edge` 28; 0. Damage, not play (r48): her
   health modifier is the user's.
2. Vile Spirits, 25n (r48): Spirit Burst 7.3 deaths a pull.
3. The last Defile on the second winter's places, 25n (r48): 150 dead in 7 of 27 winters.
4. His melee, 25n: 7.7 deaths a pull, most after the raid has broken; `reaper swap` 9; 1, `414 tanks` 10; 1.
5. Raging Spirits (r48): Soul Shriek from the second Quake on 46 deaths in 22 pulls at 25n, first swings 4; 10.
6. Damage at 25h: 73k a second on him in phase two; `323 dps` 20; 13.
7. Infest at 25h: 3.8 deaths a pull, late in phase two, 1.84 a minute with over 6 siphoners up.
8. Shamblings and ghouls: `386 ghouls` 30; 30, `386 two dead` 3; 21, `386 front` 9; 13.
9. Heals ahead: `413 ahead` 20; 25, `414 ahead` 5; 22.
10. `233a frenzy` 29 at 25h; `233c shriek` 11; 5; `valkyr drag` 0; 11, `edge casters` 3 of 24; 9 of 13, `push` 1 of 4; 8,
    `healer split` 2; 7, `edge walk` 2 of 2; 6 of 27, `lust` 0; 5.

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r40 (to 409g): work. Partial: the phase two heal hold (r12-r28), loose adds (r30-r34), ghouls on the
  death knight (r35-r37), `405 valkyr` (r39).
- r41 (410, 412), three winter groups and Misdirection: works, the 25h spheres partial. r42 (413), heals ahead of
  the hits: works. r43 (414, 416), the same in phase two, one Val'kyr at a time: works. r44 (423), a stun kept for a
  Shockwave, cooldowns for the first wave: works. r45 (424), Shockwaves in the forecast: works.
- r46 (433), the spirits aside at the Quake, the raid straight in, taunts before the root ends: works.
- r47 (433), one camp for phase two's grabs, ranged and healers standing in a carry, only a Defile's target runs,
  siphoners after him, no ghoul taunts in a winter: works. Missed: one line at 25n (47%), freed a wave at 25h
  (0.64), first swings at 25n (10).
- r48 (433), the second winter on his side off the puddle, the free tank on the Vile Spirits, the spirits aside at
  the second Quake too: no result yet.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2): the 3 s aura fades first.
- A threat brake alone against spirit flips (r5): spells in flight, procs and DoTs carry a braked DPS past it.
- Dragging him out at 70% (r10): more walk-back damage than melee chase saved.
- A cure slack past jump reach (r27): the core's player reach is exactly 10 yd 3D.
- The heal hold in phase three (r28, reasoned): its stack walk is the side flip away from Vile Spirits.
- Trap squares (229, 308, 371; r23-r35): melee crossed traps (386).
- The free tank picking up every ghoul wave with a DPS death knight alive (372, r35): the plague sat on ghouls.
- Guards alone on the spheres (to r40): under one bot on each.
- The rest: the boss doc's Duties.
- Melee on one Val'kyr, ranged on the next (VG, to r42): 33 of 142 freed in the first
  wave at 25h (416).
- An external and a button on every Soul Reaper in phase two (174, 190, to r42): spent on
  hits that could not kill (414).
- The Quake hold at 38 yd in the first winter (to r45): the spirits came in through the raid (433).
- The stun kept between walks too (r44): 1 Enrage in 11 open at 25h.
- Only ranged stopping for a sphere on the walk in, melee and healers from 12 yd (r46): 53 bursts at 25h.
- An immune damage dealer 10 yd ahead for the Vile Spirits (to r47): 95 of 445 bursts on three or more (433).
- The second winter always north (to r47): 433.
- Spirits dealt to the tank holding fewest (to r47): it stood 20-38 yd off, the other 3-16.
- Freeing the called Val'kyr faster by stopping area spells (measured, r48): their casters do no less to her.
- The camp at C behind him (to r46): 15; 13% of full waves flew on one line, 0.66; 2.29 freed (433).
- The spread 3 s before each Defile, ranged and healers walking after a carrier, siphoners first (to r46): 433.
- The free tank's spot clamped to 5 yd (replayed, r46): the cone on a camp member twice as often.
- The floor rescue (`lk.floorsnap`, to r38): it hid our own walks through the floor (405).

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
and 173, 7 replaces 416's follow for ranged and healers), 16 and 17 r48's and 8, 9, 11 to 13 and 15 later rounds';
the Val'kyrs keep their 1.3 health modifier until the user decides;
25h judged by how far it gets, 25n by kills. The 90% threat brake stays.
Every mechanic is polished until bots do it in every pull.

**Open questions:** the Val'kyrs' 1.3 health modifier; (150, 8) as the first camp (both with round 48).

## Round 48 (decision 433, 16 and 17, and heroic's Val'kyrs)

**Read:** the plan `plans/the-lich-king-r48-build.md`, the study's `kills-phase3.md`, `--window` and the reader's new
lines over 30 pulls a size of `b41aa01fd`, whose figures these are, 25H; 25N.

**Round 47, settled: all of it stays.**

| Line | Before | Now | Verdict |
|---|---|---|---|
| full waves on one line | 15; 13% | 77% of 153; 47% of 90 | aim 70, **missed at 25N** |
| freed a wave | 0.66; 2.29 | 0.64; 2.73 | aim 1.3, **missed at 25H** |
| over the edge a pull | 10.8; 3.3 | 16.3; 0.6 | aim 5, **missed at 25H** |
| yards a member at a Defile | 37; 40 | 17; 14 | aim 15 |
| others hit as it lands, puddle hits | 0.07; 0.11, 1.0; 1.3 | 0.07; 0.37, 0.9; 2.2 | under the back-out of 1.0 |
| damage a second on him, phase two | 48k; 76k | 73k; 109k | aim 60k, works |
| tank deaths a minute there | 0.11; 0.02 | 0.07; 0.01 | works |
| Infest deaths a minute, over 6 siphoners | 2.99; 0.12, 4.75 | 0.90; 0.40, 1.84 | works at 25H |
| raiders killed by a first swing | 14; 33 | 4 of 93; 10 of 173 | aim 5, **missed at 25N** |
| early taunts lost | 3; 23 | 5 of 70; 5 of 116 | works |
| pulls with an Ice Burst into phase two | 41 of 54; 17 of 59 | 10; 3 of 30 | works |

**Root causes:**

- *Second winter, 25N.* The plan names spirits (29) and his strip (22); the last Defile kills 150 of the 219. It lay 20-30° off
  his bearing at 32-40 yd, where the target had run sideways off the edge camp, on the north places in 7 of 27 winters: 21
  or more dead in 6. Everything else kills 69.
- *Spirits there.* 11 of the 29 with two thirds of the raid up, 13 by Soul Shriek; the rest in raids the puddle had
  broken. The tanks walked theirs in to 38 yd among everybody: from the second Quake to 40 s after it 75 shrieks hit 307
  and killed 46 in 22 pulls. First swings: spirits were dealt by count, to a tank 20-38 yd off with the other at 3-16,
  so the taunt ended on the way.
- *Vile Spirits.* The free tank soaked 9 of 80 waves, a damage dealer 68: 95 of 445 bursts on three or more, 219 dead.
- *Val'kyrs, 25H.* Not enough damage. She has 3.89M and lets go at 1.945M; the called one loses 165-190k a second with 15
  dealers on foot, about 96k with 10. The first goes at 11 s, a second needs 20-22 s, and the unfreed are over the edge at
  21.2. Freed a wave: 14 or more dealers alive 1.15 (71 waves), 10 to 13 0.43 (37), fewer 0 of 135 passengers; alive by
  wave 17.6, 16.9, 15.8, 14.6, 12.8, 11.0, 9.4. Area damage takes none from
  the called one; start and change cost 1-2 s each; three grabbed within 9 yd free 1.89, 9-13 yd 1.1. **With her 1.3 modifier 1.3 a wave is out of reach; expect 0.7-0.8.**

**Built:**

1. *Second winter's side* (`PickWinterSide`, `lk.winterdeg`). In its first second: the side with the fewest places and ways
   out fouled by a puddle, then the nearest to his bearing, 0 to 90 and 270 every 15°. All but north only where the floor
   reads at 46 yd over ±30°. Groups, gaps and radii turn with it; phase three starts on that half. From 43% a Defile's target runs
   toward C. Reason to walk: the winter's own walk out, no longer than before when north is clear.
2. *Free tank on the Vile Spirits* (`LichKingVile.cpp`). 20-25 yd ahead of the stack, into each woken spirit within 25 yd and
   under 8 yd up, a 12 s button from 10 yd on; the holder keeps him and its own button for that Soul Reaper; a
   tank healer each; priests shield everybody for 20 s from the cast. A player as the other tank has the same job. No
   living second tank: 6 yd nodes. Reason to walk: his
   bursts happen off the raid.
3. *Raging Spirits.* The free tank takes them aside at the second Quake too, 80° off the raid's way, at most 30 yd from
   phase three's stack, and holds a leftover beside him there. Spirits go to the nearest tank, each held one counting
   10 yd, a Shambling 40.
4. *Val'kyrs.* The camp at (240, 8), 2 yd on: 57 yd to the drop spot for 55.

**Next pulls must show** (30 a size, `--window`):

| Change | Before 25H; 25N | Aim | Out |
|---|---|---|---|
| 1 second winter deaths, a puddle's | 8.5; 8.1 a winter, 150 at 25N | none by one lying as it starts | over 8.5; 8.1 a winter |
| 1 his strip's | 0; 22 | under 11 | |
| 1 the sixth death after the second winter | 0; 18 of 30 | 24 at 25N | |
| 2 bursts on three or more | 95 of 445 | none | |
| 2 Spirit Burst deaths a pull, 25N | 7.3 | under 3 | |
| 2 free tank dead in a wave | 2 of 80 | - | over 1 in 4 |
| 2 his tank dead in a covered Soul Reaper | 1 of 9 | - | over 1 in 5 |
| 3 killed by a spirit there, 25N | 29 | under 10 in 27 | |
| 3 Soul Shriek deaths, 40 s from the second Quake | 46 in 22 | under 10 | |
| 3 killed by a first swing | 4; 10 | under 5 | |
| 4 freed a wave; over the edge a pull, 25H | 0.64; 16.3 | 0.75; 15 (plan: 1.3; 8) | fewer than 0.64 |

The plan's aim for the sixth death, half the pulls, was met already (18 of 30).

**If it fails:** `lk.winterdeg` always 0 with a puddle there: the broken floor does not read at 46 yd over ±30° on any other side, so
narrow the check to the five places. The free tank out of its healer's reach: 20 yd first.

**Places** for the floor check, map 631, z 840.86: camp (499.63, -2131.59), him (504.63, -2131.59). The second winter's, on the
**broken** platform (display 9257) at 46 yd, on the whole one at 54 and 57, every 5° over 0-120° and 240-360°: (549.63, -2124.66)
at 0°, (526.63, -2084.82) 60°, (503.63, -2078.66) 90°, (480.63, -2084.82) 120°, (526.63, -2164.50) 300°, (503.63, -2170.66) 270°,
(480.63, -2164.50) 240°. Aside at the second Quake (510.23, -2087.24), (510.23, -2162.08) north, else 80° off the side at 38 yd; in phase three 30 yd
from the stack, (506.69, -2121.82) and (506.69, -2127.50). The soak spot (503.63, -2119.66) with the stack in the west,
(503.63, -2129.66) in the east, up to 13 yd round it off a puddle.

**Questions:**

1. The Val'kyrs' 1.3 health modifier (433 left it to this test). With it 15 living dealers free one a wave, without it (2.99M)
   all three in 19-23 s. Recommended: take it off if 25H should get past phase two at this gear.
2. The first camp at (150, 8): 5.0 yd to spare for 4.6, 58 yd of flight, 11 yd from today's. Recommended only if 25N stays
   under 70% on one line.

The edge stand moved from 0° to 345° (440, answered after the round began): him (536.47, -2133.46), camp (531.64, -2132.17), floor checked.

**Shared code:** none.

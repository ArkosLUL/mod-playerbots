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
measures 402, 403, 410, 413, 414, 416, 423 and 433, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived in decision 177's form
(rounds go on while each fix holds for its own cause) for `winter adds`
(picked r21-r23, r33, r38), `308 plague` (`226 plague` r20, r22, r24, r26, r27;
r30, r35, r36) and `add tank` (192; r13-r15, r17, r19, r20, r24, r27-r32);
`enrage` (r18) stays waived; 323's per-difficulty back-out is waived too
(332), and 405 and 409g have none: no floor cheat, a drop kills. The newest
results to judge by are `9bf26f496`'s (round 42). Freezes spoiled every build since, so rounds
43 to 45 are judged only for what bots do (round 46); who dies is open for all four.

**Fight model** (builds `71cd04ca2` to `9bf26f496`):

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
  as fast as two. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim
  from wherever it stands: a 104° cone (90° at 10n) to about 20 yd plus anyone
  within 2 yd of its centre. A stun cancels its 1 s Enrage cast.
- Infest lands at about 0:07 then every 22.5 s in phase one; its ticks
  kill cloth in about 5 s unless healed past 90%.
- Winters: Pain and Suffering is a strip 7 yd to each side of the line from him
  through a random target, every 1.25-2.25 s, hitting a median 5-6. Ice Spheres walk to a random player from
  10 yd round him at about 3 yd/s, first shot at a median 5 s before one bursts
  (`d0bdaba21`). A Raging Spirit every 20 s, rooted 3 s; its first Soul Shriek
  (17 yd, ±52°, ±30° at 10n, from the spirit at its victim) comes 12-15 s after
  it appears. A spirit stops 5 yd from its tank, a Shambling 3.
- Soul Reaper comes 7-12 s after a heroic Frostmourne return. A taker past 30 yd
  never taunts; Hand of Reckoning and Taunt can miss, with no fallback; Soul
  Shriek's silence (73800) blocks Hand of Reckoning.
- The floor: a walk's path takes the height of whatever lies below it, so a walk
  to a target with no floor under it leads down; a bot standing or on a walk laid
  before stays up. The ring falls at each Quake (floor to 46-50 yd left). The
  second winter's cast lands after 2.5 s and takes the whole floor for 1.5 s;
  bots wait on the spurs at 46 yd. The script kills under Z 700.
- A carrying Val'kyr flies at Z 845-846, a median 57 yd out: ranged reach her
  from 39.5 yd (3D), melee from the edge until she is about 51 yd out. At the edge
  she lets go 64-68 yd out; the script's Z 700 kill ends a player's fall 4-9 s
  later, immune or not. Killed (normal) or at half (heroic) she lets go nearer in,
  at 49-54 yd over the platform's rim wall (floor read at Z 818-838). Three grabs 1 s
  apart, each hanging 3-7 s, then about 3 yd/s slowed: a carry lasts 22.6 s at 25h, 19.5 at
  25n. One has 4.31M and 1.00M; 17 dealers do 190k a second at 25h. The first grab comes
  86-93 s after his 70%, 23.8-26.7 s after the Quake cast.
- The first Quake is cast 62.5 s after he takes C for the winter; the ring breaks 6.6 s after the
  cast, phase two starts at 7 s, Infest comes at 14 s. The winter's spirits come 4, 24 and 44 s
  into it, so some are due to shriek on the walk in.
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `9bf26f496`** (28 pulls at 25h, 30 at 25n, all wipes, 0 clean; the median
low): 25n A 44%, B 54%, C 39%, 30 of 30 reaching phase two, 12 the second winter, 8 phase
three, best 32%; 25h A 64%, B 65%, C 65%, 28 of 28 phase two, none the second winter, best
55%.

**Open failures**, ranked by pulls missed on `9bf26f496` (25h of 28 + 25n of 30):

1. Val'kyrs (r43): `valkyr drops` 56 (26, 30), 437 deaths (187, 250); `416 focus` 54, `416
   edge` 32 (20, 12), `405 valkyr` 30 (12, 18), `416 freed` 22 (15, 7), `valkyr drag` 14 (2,
   12).
2. Phase two's tanks and healing (r43): `414 ahead` 57, `414 tanks` 26 (14, 12), `reaper
   deaths` 14 of 55 (4, 10); his melee 519 deaths (237, 282), Infest 260 (165, 95).
3. Shamblings and ghouls: `386 ghouls` 58, `386 two dead` 32 (4, 28), `323 dps` 28 (19, 9),
   `308 plague` 22 (11, 11), `386 front` 15 (9, 6), `add tank` 9 (6, 3).
4. `413 ahead` 41 (14, 27), 75% being judged at 25h only; `413 mana` 3 at 25h, all B.
5. Raging Spirits (r46): `233c shriek` 39 of 55 (22, 17), their melee 151 deaths (57, 94);
   `233b burst` 36 of 37 (23, 13). The change to phase two takes 4.8; 0.3 a pull.
6. 25h `233a frenzy` 28 of 28; `enrage` 9 (5, 4).
7. `defile spread` 17 of 57 (6, 11), `infest cover` 14 (5, 9), `227 p2 shield` 14 (8, 6),
   `healer split` 5 at 25n.
8. The walk's end: `386 end` 18 (10, 8), `386 places` 12 at 25h.
9. Late, 25n: `push` 6 of 12, `edge walk` 6 of 12, `side` 4 of 8, `232 spurs` 4 of 12.

**Fixes in place:**

- r1-r40 (to 409g; the boss doc's Duties say what each does): work. Partial: the phase two
  heal hold (r12-r28), loose adds (r30-r34), ghouls on the death knight (r35-r37), `405
  valkyr` (r39).
- r41 (410, 412): three winter groups, the spirit tanks between them, the Shambling
  before the spirits, Misdirection on both. Works; the 25h spheres partial.
- r42 (413): heals ahead of the hits, saves one at a time. Works at both sizes, no
  tank of his lost in phase one.
- r43 (414, 416): the same in phase two, its leftover Shamblings first, one Val'kyr at a
  time. Bots do it; deaths and Val'kyrs freed still to judge.
- r44 (423): one melee stun kept for a Shockwave into the raid, 2-3 min damage cooldowns of
  the first winter kept for the first wave. Works; since r46 the stun is kept only while the raid
  walks, and Cold Blood and Feral Spirit are in the wave's row.
- r45 (424): Shockwaves in the forecast, no spike breaking a dying member's heal, the
  discipline priest heals ahead last. Work; one healer a hit changed nothing (9.3; 9.4%).
- r46 (433): the free tank takes the spirits aside at the Quake, the raid walks straight in, spirits
  taunted before their root ends, the free tank within 5 yd of its place. No result yet.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2): the 3 s aura fades first, and a
  taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): spells in flight, procs
  and DoTs carry a braked DPS past 130% by the taunt aura's end.
- Dragging him out at 70% (r10): more walk-back damage than melee chase saved.
- A cure slack past jump reach (r27): the core's player reach is exactly 10
  yd 3D; the 9.7-10 yd misses it chased jumped to nobody.
- The heal hold in phase three (r28, reasoned): its stack walk is the side
  flip away from Vile Spirits.
- Trap squares (229, 308, 371; r23-r35): melee crossed traps (386).
- The free tank picking up every ghoul wave with a DPS death knight alive (372,
  r35): the plague sat on a ghoul for a third of each Shambling's life.
- Guards alone on the spheres (to r40): under one bot on each.
- The boss doc's Duties hold the rest: the 72% hold, the leftover 16 yd north, 11 yd off traps,
  Distracting Shot, two winter clusters.
- Melee on one Val'kyr, ranged on the next (VG, to r42): 33 of 142 freed in the first
  wave at 25h (416).
- An external and a button on every Soul Reaper in phase two (174, 190, to r42): spent on
  hits that could not kill (414).
- The Quake hold at 38 yd in the first winter (to r45): the spirits came in through the raid (433).
- The stun kept between walks too (r44): 1 Enrage in 11 open at 25h.
- Only ranged stopping for a sphere on the walk in (replayed, r46): 9; 20 bursts against 1; 4.
- The free tank's spot clamped to 5 yd (replayed, r46): the cone on a camp member twice as often.
- The floor rescue (`lk.floorsnap`, to r38), widened, or the wait moved inside its
  44 yd: it hid our own walks through the floor (405).

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), two tanks only (7), druids Innervate healers (8), Infest shields
(47), five healers at 25 (61), the video guides (62), every difficulty unless
heroic only (30); 86-97, 114, 123, 146, 159, 173, 174, 190, 192, 200, 218, the
animated guide (225, 226-233); 33, 47, 146, 200, 218 lane may tune (234);
279, 289, 304, 305, 307-309, 311, 312, 314, 315, 319, 323, 324, 332, 347, 349,
350, 371, 373. 386's ring walk, its ghouls on a DPS death
knight, judged by how fast the plague kills the Shamblings. The holder faces him on every step, its
healers walk once it stands, no Distracting Shot (390). 402: a step's trap is
walked off towards the next place; no stand behind a shard; four ranged on
spheres, the rest on the leftover Shambling (lane may tune); no Hymn of Hope or
Divine Hymn round a phase one Infest; the stop at 71% (lane may tune) for
Infest, 10 s at most and never past the next summon. 403: ranged help on a
Shambling at 50% from 20 s before the third or while three are up (lane may
tune), no pet on him or a sphere in a winter. 405: no cheats, the floor is
handled as a real raid does. 409g: a dropped bot dies as a real player does,
nobody walks to or resurrects it. 410: three tight winter groups, the spirit
tanks in the gaps, the free tank on its Shambling first (radii and bearings
within 5 yd, the split and the guards lane may tune; groups further apart or a
fourth asked first). 412: hunters misdirect a fresh Shambling, then each spirit, in
both winters. 413: predictive healing whole, phase one, every size (floor, lead,
return health lane may tune). 414: the same in phase two, no save kept for a first swing;
a leftover Shambling before any spirit there; spheres from 28 yd at 25h (lane may tune).
416: every damage dealer on one Val'kyr until she lets go, a healer's first, damage
cooldowns kept for the waves (when in one lane may tune). 423: one melee keeps a stun for a
Shockwave while the raid runs past, no detour; the first winter's 2-3 min damage cooldowns
wait for the first wave. 424: the shared prediction fixed for an upstream PR, the
discipline priest heals ahead last; then 30 pulls at 25h each with it on and off. 433: the
study's picks 1 to 13 and 15 to 17, of which 1, 2, 3 and 10 are r46's and the rest later rounds';
25h judged by how far it gets, 25n by kills. The 90% threat brake stays.
Every mechanic is polished until bots do it in every pull.

**Open questions:** none.

## Round 46 (decision 433: the walk into phase two, the free tank's spot)

**Read:** the plan `plans/the-lich-king-r46-build.md`, the study's replays, `--window` over 90
pulls at 25H (`7a4835dc6`, half with the heals ahead off) and 60 at 25N (`9e5afc2f4`), and over the 28
and 30 valid ones of `9bf26f496`. All but 8 of the 150 had a freeze over 2 s.

**Rounds 43 to 45**, for what bots do; who dies waits for the next pulls:

| Line | Was 25h; 25n | Now | Verdict |
|---|---|---|---|
| r43 dealers on the same Val'kyr | 68; 70% | 96-97; 100% | works |
| r43 ranged, melee walking in a carry | 38, 39; 41, 41% | 27, 41; 29, 39% | aim 20%, better |
| r43 first wave freed | 17 of 67; 74 of 81 | 12 of 113; 126 of 153 | open, see below |
| r43 cast heal at his phase two hits | 43; 45% | 56; 51% (off 38%) | aim 60%, better |
| r44 Shockwaves into the raid stopped | 0 of 4; 1 of 6 | 48 of 76; 25 of 30 | 63; 83%, aim 3 in 4 |
| r44 Enrages open, 5 s clear of a gap | 5 of 301; 4 of 319 | 20 of 225; 9 of 342 | **out** at 25h |
| r44 2-3 min cooldowns in the winter | 55; 59 | 0; 0 | works |
| r44 held ones cast on the wave | - | 14 of 62; 54 of 110 | **out**, under half |
| r45 broken on a target under 25% | 4; 1 | 0; 1 | works |
| r45 cast heal at big hits | 59; 53% | 55; 51% | at the line, stays |
| r45 cast heal at Shockwave | 30; 35% | 56; 46% | works |
| r45 shields a minute | 19.8; 19.2 | 24.5; 20.3 | works |
| r45 heals within 0.7 s of another's | 10.4; 9.3% | 9.3; 9.4% | no effect, aim 4% |
| r45 followed onto a later cast | 33; 111 | 69; 157, none let go | not gone, harmless |

- Heals ahead on against off at 25h, 45 pulls each: his tank lost in phase one in 18; 25, the free
  one in 17; 28.
- 416's back-out (under 89% freed at 25n, now 82%) isn't taken: the raid arrives with 1.7 dead
  and not 0.3, half the held cooldowns came late, and her health drops 9.7%. Judge it next.
- Leftovers into phase two (21 of 52 pulls that got there at 25h, line 2 in 28) come with a 70% at
  3:29 and not 3:03, so the fourth Shambling is out in 44 of 59. 28 yd stays until pulls without freezes.

**Backed out, as r44 wrote it:**

- *The kept stun* answers every Enrage while no step (8 s), way out (12 s) or Quake (14 s) is on
  (`RaidWalks`, `LichKingControl.cpp`). Of 28 open ones at 25h with 21 or more up the keeper stood
  within 8 yd in 24, in 13 with its stun never used that pull.
- *Cold Blood and Feral Spirit* join the wave's row (`ClassCooldowns`). Cold Blood went on it for 18 of
  67 rogues alive and not carried, Feral Spirit for 46 of 60 shamans.

**Built**, the plan's order:

1. *Aside.* From the Quake's cast every spirit is the free tank's, those on his next tank too: by
   taunt, the second one 8 s later as the cooldown allows. It walks to (180, 38) at the cast, waits
   there until each has shrieked since the cast (read off the silence it leaves), 15.5 s at most, with a
   button, and then takes 324's place. A walking Shambling counts for it no longer as a reason to leave
   the spirits. With only a Shambling it goes there too, until phase two. Its taunt and button outrank the
   walk, which takes every tick (review). Melee leave its adds alone meanwhile.
2. *Straight in.* Everybody else stands 3 s and walks to its own phase two spot. Spheres come first
   for ranged; one within 25 yd stops a ranged dealer, within 12 yd melee and healers. Nitro only for a
   bot the ring would drop.
3. *Early taunt*, 2 s after a spirit is first seen, if somebody but its tank or a player tank leads its
   threat.
4. *Leash.* The free tank's spot lies within 5 yd of its place. Clamped there, a cone caught a camp
   member in 4.8; 5.3% of samples (2.7; 3.0% today); by the spot that catches fewest, 2.9; 3.2%.

**Replay of 1 and 2** (round 45's 15 pulls; `9bf26f496`'s 28): Soul Shriek hits 158 to 37; 168 to 19,
bursts 13 to 1; 38 to 4.

**Next pulls must show** (30 a size, no freezes, `--window`; before is `9bf26f496`'s valid pulls):

| Line | Was 25h; 25n | Aim | Out |
|---|---|---|---|
| deaths into phase two a pull | 4.8; 0.3 | under 3; no more | |
| Soul Shriek hits on non-tanks there | 4.2; 3.6 | under 3 | |
| pulls with an Ice Burst there | 23 of 28; 11 of 30 | 1 in 3 | |
| the free tank dead there | 4 of 28; 0 of 30 | none | over 1 in 5: 1 and 2 |
| raiders killed by a first swing | 17; 29 | under 5 | |
| early taunts lost | - | none | over 1 in 5: 3 |
| no healer in the free tank's reach | 0.9; 0.1 s | 0 | |
| phase one deaths to Shockwave | 2; 7 | no more | more: 4 |
| Enrages open | 5 of 301; 4 of 319 | no more | |
| held cooldowns cast on the wave | 14 of 62; 54 of 110 | 75% | |

**If it fails:** taunts lost with somebody on the list: the call to first sight took over 1 s, so taunt
later. Bursts up: melee and healers stop from 25 yd too. The free tank dead aside with two spirits: its
healers walked in at 3 s and left its reach.

**Places** (the platform is a gameobject, so by recorded pulls): `aside` (465.63, -2124.66, 840.86),
stood on in 25 pulls in phase two and 48 in phase one, all at 840.86; 28 to 40 yd out on that side the same.

**Questions:** none. **Shared code:** none.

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
results are `f31924e91`'s (round 46); rounds 43 to 46 are settled by them.

**Fight model** (builds `71cd04ca2` to `f31924e91`):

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
- A carrying Val'kyr flies at Z 845-846, a median 57 yd out: ranged reach her
  from 39.5 yd (3D), melee from the edge until she is about 51 yd out. She flies to the drop
  spot nearest the grab (1,527 of 1,531 flights; the ten are in the doc's Duties). At the edge
  she lets go 64-68 yd out; the script's Z 700 kill ends a player's fall 4-9 s
  later, immune or not. Killed (normal) or at half (heroic) she lets go nearer in,
  at 49-54 yd over the platform's rim wall (floor read at Z 818-838). Three grabs 1 s
  apart, each hanging 3-7 s, then about 3 yd/s slowed: a carry lasts 22.6 s at 25h, 19.5 at
  25n. One has 4.31M and 1.00M; 17 dealers do 190k a second at 25h. The first grab comes
  86-93 s after his 70%, 23.8-26.7 s after the Quake cast.
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `f31924e91`** (54 pulls at 25h, 59 at 25n, all wipes, 0 clean; the sixth
death): 25n A 7:58 at 43%, B 8:44 at 40%, C 9:08 at 39%, 55 of 59 reaching the second winter, 49
phase three; his health falls to a kill at 14:28-14:45, the Berserk at 15:00. 25h A 6:14 at 65%, B
5:52 at 66%, C 5:56 at 66%, a median wipe at 8:21 with him at 60-63%, 54 of 54 phase two, none the
second winter.

**Open failures**, ranked by what they cost, pulls missed on `f31924e91` (25h of 54, 25n of 59):

1. Val'kyrs (r47): `valkyr drops` 52, 55, 10.8; 3.3 raiders a pull over the edge; `416 edge` 46,
   8, `valkyr drag` 4, 47, `405 valkyr` 12, 17, `416 freed` 8, 4.
2. Infest in phase two at 25h (r47): 2.99 deaths a minute (0.12 at 25n), 4.75 with over 6
   siphoners up, most at the casts while a Val'kyr carries (2 and 6).
3. Damage at 25h (r47): 48k a second on him in phase two (76k at 25n); `323 dps` 38, 11.
4. Raging Spirits (r47): their melee kills 22 in the first winter at 25h, 39 there and 80 in the
   second at 25n; first swings 14; 33. `233b burst` 41, 33, Ice Burst deaths 37; 19; `233c
   shriek` 19, 7.
5. Shamblings and ghouls: `386 ghouls` 54, 56, `386 two dead` 6, 54, `386 front` 15, 20.
6. Heals ahead: `413 ahead` 33, 48, `414 ahead` 23, 47; `414 tanks` 20, 5, `reaper swap` 9, 4,
   `reaper deaths` 9, 4.
7. `233a frenzy` 50 at 25h; `enrage` 6, 6; `227 p2 shield` 11 at 25h.
8. Late, 25n: `edge walk` 29, `lust` 26, `push` 15, `healer split` 15, `sacrifice` 13, `232
   spurs` 10.

**Fixes in place:**

- r1-r40 (to 409g; the boss doc's Duties say what each does): work. Partial: the phase two
  heal hold (r12-r28), loose adds (r30-r34), ghouls on the death knight (r35-r37), `405
  valkyr` (r39).
- r41 (410, 412): three winter groups, the spirit tanks between them, the Shambling
  before the spirits, Misdirection on both. Works; the 25h spheres partial.
- r42 (413): heals ahead of the hits, saves one at a time. Works at both sizes, no
  tank of his lost in phase one.
- r43 (414, 416): the same in phase two, its leftover Shamblings first, one Val'kyr at a
  time. Works, the first wave freed 65 of 126 at 25h, 142 of 146 at 25n.
- r44 (423): one melee stun kept for a Shockwave into the raid, 2-3 min damage cooldowns of
  the first winter kept for the first wave. Works; since r46 the stun is kept only while the raid
  walks, and Cold Blood and Feral Spirit are in the wave's row.
- r45 (424): Shockwaves in the forecast, no spike breaking a dying member's heal, the
  discipline priest heals ahead last. Work; one healer a hit changed nothing (9.3; 9.4%).
- r46 (433): the free tank takes the spirits aside at the Quake, the raid walks straight in, spirits
  taunted before their root ends, the free tank within 5 yd of its place. Works; first swings and
  Ice Bursts missed their aim.
- r47 (433): one camp for phase two's grabs, ranged and healers standing in a carry, only the target
  runs from a Defile, siphoners after him, no ghoul taunts in a winter, a throw at a held spirit. No
  result yet.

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
- The rest: the boss doc's Duties.
- Melee on one Val'kyr, ranged on the next (VG, to r42): 33 of 142 freed in the first
  wave at 25h (416).
- An external and a button on every Soul Reaper in phase two (174, 190, to r42): spent on
  hits that could not kill (414).
- The Quake hold at 38 yd in the first winter (to r45): the spirits came in through the raid (433).
- The stun kept between walks too (r44): 1 Enrage in 11 open at 25h.
- Only ranged stopping for a sphere on the walk in (replayed, r46): 9; 20 bursts against 1; 4.
  Melee and healers stopping at 12 yd, ranged only within 40 yd of C (r46): 53 bursts at 25h.
- The camp at C behind him (to r46): 15; 13% of full waves flew on one line, 0.66; 2.29 freed (433).
- The spread 3 s before each Defile (86, 146, 173, to r46): 37; 40 yd a member for 0.07; 0.11 hit (433).
- Ranged and healers walking after a carrier, ranged on siphoners first (416, 25h, to r46): 433.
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
knight. 390: the holder faces him on every step, no Distracting Shot. 402: a trap is walked
off towards the next place; four ranged on spheres, the rest on the leftover Shambling (lane may
tune); no Hymn round a phase one Infest; the stop at 71% (lane may tune) for Infest, 10 s at most,
never past the next summon. 403: ranged help on a Shambling at 50% from 20 s before the third or
while three are up (lane may tune), no pet on him or a sphere in a winter. 405: no cheats. 409g: a
dropped bot dies as a real player does, nobody walks to or resurrects it. 410: three tight winter groups, the spirit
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
study's picks 1 to 13 and 15 to 17, of which 1, 2, 3 and 10 are r46's, 4 to 7 r47's (5 replaces 86, 146
and 173, 7 replaces 416's follow for ranged and healers) and the rest later rounds'; the Val'kyrs keep
their 1.3 health modifier until 4 is tested;
25h judged by how far it gets, 25n by kills. The 90% threat brake stays.
Every mechanic is polished until bots do it in every pull.

**Open questions:** (150, 12) as the first camp, its grabs with 7.2 yd to spare against 4.8 at (250,
10); recommended only if under 70% of waves fly on one line. The edge stand from 43% to 40% at 345°
instead of 0° (round 47).

## Round 47 (decision 433: phase two on one spot)

**Read:** the plan `plans/the-lich-king-r47-build.md`, the study's facts and `--window` over 54 pulls at
25H and 59 at 25N of `f31924e91`; every figure below is that build's, 25H; 25N.

**Rounds 43 to 46, settled:**

| Line | Now | Verdict |
|---|---|---|
| r46 deaths into phase two, Soul Shriek hits there | 1.1; 0.1, 1.0; 0.4 a pull | works (4.8; 0.3, 4.2; 3.6) |
| r46 the free tank dead there, no healer in its reach | 1; 0 pulls, 0.0 s | works |
| r46 raiders killed by a first swing | 14; 33 | aim 5, **missed** |
| r46 pulls with an Ice Burst there | 41 of 54; 17 of 59 | aim 1 in 3, **missed** at 25H |
| r44 held cooldowns on the wave | 106 of 116; 107 of 111 | works |
| r43 first wave freed | 65 of 126; 142 of 146 | works; 416's back-out not met |
| r43 cast heal at his phase two hits | 64; 56% | aim 60% |
| r43 walking in a carry, melee, ranged | 40, 29; 41, 32% | aim 20%, change 2 |
| r44 Shockwaves on a move stopped | 9 of 11; 10 of 11 | works |
| r45 heals within 0.7 s of another's | 10.3; 9.7% | no effect, harmless |

**Root causes of the two misses:**

- *First swing.* All 19 untaunted first-winter spirits that swung at a raider had their tank's taunt spent on a
  Drudge Ghoul 4.5 s before to 1.8 s after. Early taunts lost (3; 23): the 3 s aura ends while the spirit
  walks in from 27 yd; 26 of 194 were lost with no hit behind them, 1 of 120 with one. Most untaunted ones (47 of
  59; about 109 of 121) needed none: a tank led the list already.
- *Ice Burst.* 53 bursts at 25H. Ranged stopped for a sphere only within 40 yd of C, so they walked 54 to 40 yd with one
  in reach; melee and healers, stopping at 12 yd, ended at 4-9.

**Built:**

1. *Camp* (`LichKingStack.cpp`). For all of phase two at (250, 10), nodes 1 yd apart within 2 yd, him 5 yd north of it.
   A Val'kyr flies to the drop spot nearest the grab, and 4.8 yd round the camp all go to the one at 267. A puddle on it
   moves the set to (300, 12), then (150, 12). Reason to walk: once from the winter, then only for a puddle. No row for
   area spells: the classes' own rotations put 29-70% of their casts into three within 8 yd.
2. *Standing in a carry.* Ranged and healers keep the camp; only he, the tanks and melee go with her, him at most 34 yd
   from it. A ranged walks past 38 yd, to 10 yd inside its reach. Carried members get heals and shields. From 43%
   the edge place is the camp until 40%, through a carry too, or healers would walk 34 yd to (250, 10) in it.
3. *Defile.* The target runs 12 yd, towards C first; whoever is within 13 yd steps off. All spread only from a player or a
   stunned bot, ranged and healers round the camp in a carry. The timer model is gone.
4. *Siphoners* after him, but over 6 up or under 10%.
5. *First swing.* No tank taunts a ghoul in a winter. New `icc lich king spirit throw`: a tank's class throw at a
   spirit it holds, until in melee reach.
6. *Ice Burst.* From 44 yd of C on, everybody but a tank stops for a sphere within 25 yd: round 46's own fallback.

**Next pulls must show** (30 a size, `--window` and `--aims`):

| Change | Before 25H; 25N | Aim | Out |
|---|---|---|---|
| 1 full waves on one line | 15% of 201; 13% of 262 | 70% | |
| 1 freed a wave | 0.66; 2.29 | 1.3 at 25H | fewer than before |
| 1 over the edge a pull | 10.8; 3.3 | under 5; 1.5 | |
| 2 Infest deaths, casts 2, 4, 6 | 61, 11, 87 (3, 5: 16, 35); 6, 0, 1 | as few as 3 and 5 | |
| 2 tank deaths a minute of phase two | 0.11; 0.02 | no more | more |
| 3 yards walked a member at a Defile | 37; 40 | under 15 | |
| 3 others hit as it lands | 0.07; 0.11 | no more | over 1.0, or 2 wipes in 30 by a puddle in the camp |
| 3 puddle hits a Defile | 1.0; 1.3 | no more | |
| 4 damage a second on him in phase two | 48k; 76k | 60k at 25H | |
| 4 Infest deaths a minute, all, over 6 siphoners up | 2.99, 4.75; 0.12, - | fewer | more over 6 up |
| 5 raiders killed by a first swing | 14; 33 | under 5 | over 1 in 5 throws' spirits still lost |
| 6 pulls with an Ice Burst | 41 of 54; 17 of 59 | 1 in 3 | deaths into phase two over 3 a pull |

25H is judged by how far it gets, 25N by kills. The Val'kyrs keep their 1.3 health modifier until change 1 is read.

**If it fails:** grabbed on one spot and still two lines: the pile is wider than 4.8 yd, so try (250, 12), 5.3. A puddle in the
camp: the run goes to 16 yd. His tank dies in a carry: 34 yd down to 28.

**Places** for the floor check, map 631, z 840.86: camps (500.21, -2134.06), (509.63, -2135.05), (493.24, -2118.66);
him 5 yd at +x of each, (505.21, -2134.06), (514.63, -2135.05), (498.24, -2118.66), the holder 3 yd more. All lie within 20 yd
of C.

**Questions:** (1) Should (150, 12) be the first camp? Its grabs have 7.2 yd to spare against 4.8, the flight is as long.
Recommended only if under 70% of waves fly on one line. (2) Should the edge stand, 43% to 40%, move from (0, 34) to
(345, 34), 9 yd? At 0° the camp lies halfway between the drop spots at 343 and 15, so a wave grabbed there splits, and in
28 of 59 pulls at 25N one was. Recommended. **Shared code:** none.

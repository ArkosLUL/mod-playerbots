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
measures 402, 403, 410, 413, 414 and 416; `--window <report>` sums both over a window),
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
results are `9bf26f496`'s (round 42's build, window 217).

**Fight model** (builds `71cd04ca2` to `9bf26f496`):

- His intro ends at E (465.07, -2123.47), 2 yd from the middle line's first
  stop; at the engage he swings at his first victim (top threat) at once.
- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about
  12 yd/s; nearer, he stays.
- His swings land 0.21 a second on a tank facing him, 0.36 on one with its back
  to him; a median 41-47k at 25h, p90 56-63k, two in a row 1.7-1.9 s apart took
  13 of 19 main tanks there, before `lk.ahead`. Phase two: a median 38k and up to 65k
  at 25h, 1.86 s apart, 0.94 with Soul Reaper's haste, whose delayed hit is 44k, up to
  84k. A player backs up at 4.5 yd/s
  whatever its speed buffs, runs at 7; the move code takes a re-issue to one spot
  in the other direction only once the last move is cleared.
- Phase one (386): one walk round the ring, three lines stepping together,
  stops as (θ, yd from C) in the doc's Layout, the stairs at 180. Ghouls spawn
  beside him at 10 s then every 30 s; Shamblings in a 15 yd disc 15 yd in front
  of him, summoned at about 0:16, 1:16, 2:16, 3:16, out 5 s later. Each is in
  zone combat from its spawn, passive 5 s, then attacks its top threat, else a
  random non-tank; heal threat sends an untaunted one to a healer.
- Ice shards 41 yd out at 43°, 137°, 223°, 317°, solid until the first winter
  opens them: a bot without sight of its target stands idle, healers can't see
  it.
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
  combat reach in 2D, measured at the removal. Each removal gives him a
  Plague Siphon stack.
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
  25n. One has 4.31M and 1.00M; 17 dealers do 190k a second at 25h.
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
5. Raging Spirits: `233c shriek` 39 of 55 (22, 17), their melee 151 deaths (57, 94); `233b
   burst` 36 of 37 (23, 13).
6. 25h `233a frenzy` 28 of 28; `enrage` 9 (5, 4).
7. `defile spread` 17 of 57 (6, 11), `infest cover` 14 (5, 9), `227 p2 shield` 14 (8, 6),
   `healer split` 5 at 25n.
8. The walk's end: `386 end` 18 (10, 8), `386 places` 12 at 25h.
9. Late, 25n: `push` 6 of 12, `edge walk` 6 of 12, `side` 4 of 8, `232 spurs` 4 of 12.

**Fixes in place:**

- r1-r11: no non-tank on-attacker DoTs or healer target pickers; the emerge
  taunt; a per-Shambling brake; Misdirection and Tricks on the holder, Infest
  shields, AoE taunts never with him in reach. Work.
- r12-r28 (146-233, 279, 289): Defile pre-spread, instant stuns, externals held
  for Soul Reaper, held cures, plague nitro, the stand walk re-aim. Work; the
  phase two heal hold partial.
- r30-r34 (307-324, 347-351): Shambling, plague and reaper duties, the engage
  seat, the leftover spirit beside him, melee opening out of his reach, no
  phase one channels. Work; loose adds partial.
- r35-r37 (371-373, 386, 390): the 3 yd trap trigger, the ring walk, held facing, the
  plague's goals, the holder backing up. Work; ghouls on the death knight partial.
- r38 (402, 403): steps from 85%, traps left towards the next place, the 71% stop for
  Infest, ranged help on a Shambling, pets home. Works.
- r39 (405): nobody walks in the second winter's gap, no floor cheat. Works; `405
  valkyr` partial.
- r40 (409g): a bot a Val'kyr drops with no floor under it falls to its death. Works.
- r41 (410, 412): three winter groups, the spirit tanks between them, the Shambling
  before the spirits, Misdirection on both. Works; the 25h spheres partial.
- r42 (413): heals ahead of the hits, saves one at a time. Works at both sizes, no
  tank of his lost in phase one.
- r43 (414, 416): the same in phase two, its leftover Shamblings first, one Val'kyr at a
  time. No result yet.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2): the 3 s aura fades first, and a
  taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): spells in flight, procs
  and DoTs carry a braked DPS past 130% by the taunt aura's end.
- Dragging him out at 70% (r10): more walk-back damage than melee chase saved.
- Focus and the 72% hold (253, 277, 288, 310; r21-r32): a 25h Shambling took
  60-86 s against 60 s summons (323).
- The leftover spirit 16 yd north of the free tank (33, r7-r32): replaced by
  the spot beside him (324).
- A cure slack past jump reach (r27): the core's player reach is exactly 10
  yd 3D; the 9.7-10 yd misses it chased jumped to nobody.
- The heal hold in phase three (r28, reasoned): its stack walk is the side
  flip away from Vile Spirits.
- Shamblings faced outward from C (r12-r31) or into the nearest ice shard (321,
  r32-r35): a member stood in a held one's cone in 26% of 25h samples.
- Every stand 11 yd off traps (r12-r34): four live traps leave nowhere to
  stand; 371 keys on the 3 yd trigger instead.
- Trap squares (229, 308, 371; r23-r35): melee crossed traps (386).
- The free tank picking up every ghoul wave with a DPS death knight alive (372,
  r35): the plague sat on a ghoul for a third of each Shambling's life.
- A hunter's Distracting Shot on each new Shambling (386, r36): 47 of 96
  casters dead within 12 s (390).
- Two winter clusters 60° apart (to r40): built for a 104° cone that is a strip
  (410). Guards alone on the spheres: under one bot on each.
- Melee on one Val'kyr, ranged on the next (VG, to r42): 33 of 142 freed in the first
  wave at 25h (416).
- An external and a button on every Soul Reaper in phase two (174, 190, to r42): spent on
  hits that could not kill (414).
- The floor rescue (`lk.floorsnap`, to r38), widened, or the wait moved inside its
  44 yd: it hid our own walks through the floor (405).

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), two tanks only (7), druids Innervate healers (8), Infest shields
(47), five healers at 25 (61), the video guides (62), every difficulty unless
heroic only (30); 86-97, 114, 123, 146, 159, 173, 174, 190, 192, 200, 218, the
animated guide (225, 226-233); 33, 47, 146, 200, 218 lane may tune (234);
279, 289, 304, 305, 307-309, 311, 312, 314, 315, 319, 323, 324, 332, 347, 349,
350, 371, 373. The ring walk of 386, its stops, steps, triangle, rim side,
circles at the end place and ghouls on a DPS death knight, judged by how fast
the plague kills the Shamblings. The holder faces him on every step, its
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
cooldowns kept for the waves (when in one lane may tune). The 90% threat brake stays.
Every mechanic is polished until bots do it in every pull.

**Open questions:** 1 and 2, in Round 43. Round 42's two are answered (414 b and c).

## Round 43 (build `9bf26f496`'s results, decisions 414 and 416)

**Read:** `w217-the-lich-king-25h-job1.md` and `w217-the-lich-king-25n-job2.md`, only the
pulls that count (28 and 30; the rest had server freezes), window 216's 60 for the
carries, `boss_the_lich_king.cpp`'s Val'kyr and Soul Reaper scripts, the shared
`RaidPredictiveHealing`.

**Stop rules:** waived, the scope is the user's: 414 a-c and 416 whole.

**Verdict on r42 (413, phase one):** works, no back-out met.

| Line | `d0bdaba21` 25h; 25n | Aim | `9bf26f496` |
|---|---|---|---|
| pulls losing his tank; the free tank | 6, 5; 2, 1 | 3, 3 at 25h | 0, 0; 0, 1 |
| cast heal under way at his hits | 43%; 48% | 75% at 25h | 74% (1019); 65% (707) |
| Shockwaves killing 5+ after a tank's death | 0; 0 | 0 | 0; 0 |
| pulls reaching the winter | 29; 30 of 30 | 29; 30 | 28 of 28; 30 of 30 |
| saves on top of another | 110 of 403; 74 of 307 | under 10 | 0 of 270; 0 of 141 |
| paladin mana at its end | 56%; 52% | over 25% | 46%; 50% |
| other deaths | 52; 10 | no more | 8; 11 |

Three B pulls at 25h ended phase one with a paladin under 25% (12% lowest), not looked
into. First winter deaths to Shamblings are 18 at 25h (5): 17 to three Shockwaves of the
free tank's as the raid crosses its front (question 1), none by a rule of r42.

**Move of `LichKingPredict` into shared code** (no pull has run on it yet): read side by
side, one difference: a queued next-swing strike now counts at its weapon percent,
which he and his adds never use in phase one.

**Root causes:**

- *Phase two's tanks:* a heal under way at 43% of his hits at 25h, his haste after a Soul
  Reaper, and saves spent on every one of them whether it could kill or not.
- *Leftover Shamblings:* both 25h pulls (24 dead) had the free tank walk in holding it and
  die 3.4 and 4.6 s into phase two, unhealed while its healers ran in.
- *Val'kyrs:* 190k a second over three of them; dealers walked 34-40% of a carry, a third
  aimed at another one; the shared tank gate held every damage cooldown on them (134
  casts on a Val'kyr against 319 on him); tank healers held off the stack were grabbed
  17-27 yd out, next to the edge.

**Built:**

- *414 a:* `PredictsHits` in phase two, spirits and Soul Reaper's delayed hit included, a
  save only for a predicted death. The two tank healers heal ahead and feed the coming
  Soul Reaper taker; the free and raid healers only answer spikes, Infest first. The
  review capped Anti-Magic Shell at half the tank's health, as the core does. A healer on
  a trap or Defile run no longer counts for a spike (phase one too): the run outranks it.
- *414 b:* the free tank takes loose and rising Shamblings before spirits, held on the
  leftover spot; its healers stand for it from phase two's first second.
- *414 c:* spheres from 28 yd at 25h.
- *416:* `lk.focus`, one Val'kyr for every damage dealer, a healer's first; stuns, slows
  and Infernos on the waiting ones first; ranged stand and shoot till 27 yd; edge casters
  walk out only once she is 25 yd off; damage cooldowns in phase two only while one
  carries; no healer holds the stack walk for a tank from 5 s before a wave to 6 s after.
- *Cooldowns:* no clash with the holds before it. Lust, Army, Mirror Image and the summons
  are held in phase one and the winters only; in phase two 416's rule alone decides. The
  shared burst gate saves its names for bosses, so a row of his own casts them on her
  (`lk.burst`): the user wants no shared code changed for cooldowns on adds (409 a).
- *Reader:* `reaper cover` and `valkyr split` judged the old rules, replaced by `reaper
  deaths` and the 414 and 416 lines; `--ahead` and `--aims` cover phase two and the waves.

**Next window must show** (30 pulls a size, `--window`):

| Line | `9bf26f496` 25h; 25n | Aim |
|---|---|---|
| first waves freeing one, two | 13, 3 of 28 (both windows 25, 7 of 59); 30, 29 of 30 | 90%, half at 25h |
| first wave freed at 25n | 74 of 81 (both 145 of 163) | 89% or more |
| over the edge a pull | 8.8 (both 8.0); 5.4 | 5 or fewer at 25h |
| dealers on a Val'kyr on the same one | 68%; 70% | 90% |
| ranged, melee walking while one carries | 38%, 39%; 41%, 41% | 20%, no more |
| pulls losing his tank with the raid up in phase two; the free one | 12, 5; 12, 0 | 5, 2; 5, 0 |
| cast heal under way at his hits there | 43%; 45% | 60% |
| killed by a leftover Shambling there | 24; 0 | 5; 0 |
| spheres burst | 40 of 224; 13 of 240 | 22 at 25h |

**Back out:**

- *416:* at 25n fewer than 89% of the first wave freed: the old split there.
- *Standing till 27 yd:* Infest deaths over 5.9 a pull at 25h, or `405 valkyr` missed in
  more than 12 and 18 pulls: follow from 20 yd.
- *Cooldowns in waves only:* fewer than 6 cast on a wave a pull at 25h: open from phase
  two's start.
- *414 a:* paladin mana at phase two's end under 20% on average (31; 38), or Infest deaths
  as above: heals ahead off there, saves and spikes stay.
- *No heal hold round a grab:* his tank dead inside those 11 s in 3 pulls: 2 s before.
- *28 yd:* leftover Shamblings alive into phase two in more than 2 pulls of 28, or first
  winter spirit deaths over 34 at 25h: 23 yd.

**What would point to another cause:** `416 focus` passing with the first wave still
unfreed: damage, not aim (question 2). His tank dead with a heal landing on time: the size
of a hasted pair, not the timing.

**Navprobe:** no new fixed coordinate.

**Missed, not coded:** State's open failures 3 and 5-9.

**Questions:**

1. At 25h three Shockwaves killed 17 as the raid ran past the free tank's Shambling, two
   3-4 s into the first winter, one as it came back in. Should a melee stun stop that cast
   while the raid is on the move? (a) Yes, one stunner kept for it; (b) no. Recommend (a).
2. Some cooldowns of 2-3 min go in the first winter and are still down at the first wave
   90 s later (Feral Spirit, Avenging Wrath, Cold Blood, about one each a pull). Hold
   them for the wave? (a) Yes, if the next window misses the first wave's aim; (b) no.
   Recommend (a).

**Shared code:** `raidobs/healing.py`'s `prediction_row` takes a phase's spans.
`RaidPredictiveHealing` is unchanged, no bug found.

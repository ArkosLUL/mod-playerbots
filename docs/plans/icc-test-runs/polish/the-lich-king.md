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
and `--infest`; `--guide` judges the video guide's tactics, then the
animated guide's by plan decision number), tests in
`tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived in decision 177's form
(rounds go on while each fix holds for its own cause) for `winter adds`
(picked r21-r23, r33), `308 plague` (`226 plague` r20, r22, r24, r26, r27;
r30, r35, r36) and `add tank` (192; r13-r15, r17, r19, r20, r24, r27-r32);
`enrage` (r18) stays waived; 323's per-difficulty back-out is waived too
(332). Round 37's build is untested: the newest results are `f77e72c6e`'s
(round 36's build).

**Fight model** (builds `71cd04ca2` to `f77e72c6e`):

- His intro ends at E (465.07, -2123.47), about (178.2°, 38.6), 2 yd from the
  middle line's first stop; at the engage he swings at his first victim (top
  threat) at once if in reach.
- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about
  12 yd/s; nearer, he stays.
- His swings land 0.21 a second on a tank facing him, 0.36 on one with its back
  to him. A player backs up at 4.5 yd/s whatever its speed buffs, runs at 7;
  the move code takes a re-issue to one spot in the other direction only once
  the last move is cleared.
- Phase one (r36, 386): one walk round the ring, three lines stepping together,
  stops as (θ, yd from C), the stairs at 180. Outer, him, the holder, melee:
  (139, 33) (106, 32) (77, 30) (47, 34) (15, 33) (345, 30) (313, 32) (284, 32)
  (264, 43). Middle, ranged and healers: (175, 38) (150, 27) (114, 22) (70, 18)
  (22, 20) (337, 19) (289, 19) (250, 24) (239, 32). Inner, the off-tank and its
  Shamblings: (147, 16) (75, 8) (26, 14) (344, 15) (302, 16) (272, 19) (250,
  24) (239, 32) (234, 42) (230, 50). `lk.step` 0-9 pairs them in the doc's
  Layout. Ghouls spawn beside him at 10 s then every 30 s; Shamblings in a 15
  yd disc 15 yd in front of him, summoned at about 0:16, 1:16, 2:16, 3:16, out
  5 s later. Each is in zone combat from its spawn, passive 5 s, then attacks
  its top threat, else a random non-tank; heal threat sends an untaunted one to
  a healer.
- Ice shards 41 yd out at 43°, 137°, 223°, 317°.
- 25h draws a median 9 Shadow Traps before the first winter, at 3:08 on the
  ring walk (2:35 before it); 25n has none and gets there at 2:20 (2:01).
- His 70% phase change waits while he casts (the 1 s Shambling summon, the
  ghoul channel): a crossing during a summon brings the new Shambling into
  the winter. 75-70% takes a median 24.5 s at 25n, 40 s at 25h. At 70% he
  walks to C and casts the winter 2.5 s later; its aura reaches 45 yd, the
  south edge 46 yd at 165-195°.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. In
  the kill videos the plague kills them (a 12-stack one 37.6% to 9.2% in 3
  s) while they sit at 96-99% from the raid.
- Necrotic Plague: 15 s, a tick every 5 s (100k at 25n, 150k at 25h a
  stack), the first 5 s after landing. A removal jumps it with its stacks
  to the nearest unit in reach: a player 10 yd 3D, an add 10 yd from its
  combat reach in 2D, measured at the removal. Each removal gives him a
  Plague Siphon stack. The pile is in reach from about 35 yd.
- A Shambling's swing on a non-tank is 30-78k. Its Shockwave (every 20-25 s,
  1.25 s cast) goes at its victim from wherever it stands: a 104° cone (90°
  at 10n) to about 20 yd plus anyone within 2 yd of its centre. A stun
  cancels its 1 s Enrage cast.
- Tranquilizing Shot (19801): 35 yd, 8 s cooldown, refused within the
  target's melee range.
- Shadow Traps (25h): at a random player every 15.5 s, arm after 5 s, live 60
  s (four down at once); then any unit within 3 yd, pets and totems too,
  throws everyone within 10 yd.
- Infest at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one; its ticks
  kill cloth in about 5 s unless healed past 90%.
- At 25n each winter a Raging Spirit (2.66M) every 20 s; Soul Shriek (17
  yd, ±52°, ±30° at 10n) points from the spirit at its victim and turns on
  the raid wherever a spirit tank walks through its spirit.
- Phase two frame 0, C (503.63, -2124.66): holder (0°, 3), free tank (20°,
  4), stack centre (180°, 5).
- Defile 38 s after each Quake, then every 32.5 s; Val'kyr 20 s after the
  first Quake, then every 45 s. Soul Reaper 40 s after each Quake's cast
  start, then every 30.5 s (a 1 s retry out of melee), 7-12 s after a
  heroic Frostmourne return; its 5 s DoT ends with +100% melee haste on him
  for 5 s. Berserk at 15:00. A taker past 30 yd never taunts; Hand of
  Reckoning and Taunt can miss, with no fallback; Soul Shriek's silence
  (73800) blocks Hand of Reckoning.
- Every tank button but Frenzied Regeneration (1.5 s) and every taunt is
  off the global cooldown.
- The second winter: bots wait on the spurs at 46 yd; 11 members each fell
  through the floor 45-49 yd from C in two pulls, cause unchecked.
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `f77e72c6e`** (10 pulls each, all wipes, 0 clean; the
median of each pull's lowest point): 25n A 69%, B 68%, C 68%, 30 of 30 reaching
the first winter, 26 phase two, 10 the second winter, best 38%; 25h A 71%, B
70%, C 69%, 20 the first winter, 16 phase two, best 63%.

25n deaths: Raging Spirit melee 193, Shockwave 163, Shambling melee 116, his
melee 107, Soul Shriek 103, Infest 61; median wipe 4:42. 25h: Shambling melee
210 (7.0 a pull), his melee 160, Shockwave 159, Raging Spirit melee 131, Soul
Shriek 94, Infest 72, Ice Burst 58; median wipe 4:24.

**Open failures**, ranked by pulls missed on `f77e72c6e` (25n + 25h):

1. The main tank's walk: `390 holder` 60 (30, 30). Picked in r37.
2. The Shamblings: `386 ghouls` 57 (27, 30), `386 front` 57 (29, 28), `add
   tank` 42 (23, 19), `386 two dead` 37 (27, 10), `390 taken` 18 (8, 10; picked
   in r37), `308 plague` 14 (8, 6).
3. First winter: `233b burst` 30 (14, 16), `233c shriek` 27 (17, 10), `winter
   adds` 25 (16, 9), Raging Spirit melee.
4. `enrage` 28 (16, 12), 25h `233a frenzy` 24 of 27.
5. 25n phase two: valkyr drag 13, edge casters 10, drops 9, push 7, `232 spurs`
   7 of 10, healer split 7; 25h `348 front` 9.

**Fixes in place:**

- r1-r6: no non-tank on-attacker DoTs, healer target pickers or phase one
  Army; Shamblings taunted first, in the emerge's last 1.5 s; a
  per-Shambling brake; melee out of its 2 yd boundary; winter healers first
  in the tank cluster; DPS take a spirit only once settled 3 s. Work.
- r8-r11 (47, 62): Misdirection and Tricks on the holder, Infest shields,
  the video guide's tactics, AoE taunts never with him in reach. Work.
- r12-r20, r24, r26-r28 (146-233, 279, 289): Defile pre-spread, instant
  stuns, the free tank's reach, fetch and trap re-latch, externals held for
  Soul Reaper, melee out of held cones to 22 yd, the cover hunter, held
  cures, the pile, plague nitro, the stand walk re-aim. Work; the pile spot
  and phase two heal hold partial.
- r30-r32 (307-315, 319, 321): Shambling, plague and reaper duties, the
  engage seat, the shard facing for held adds, the swap taunt over the
  Defile run. Partial: loose adds.
- r33 (323, 324): DPS on him, the plague on the Shamblings; the leftover
  spirit beside him. Partial: 25h Shambling melee 8.8 to 4.9 a pull, 6.5
  after r34's drag.
- r34 (347-351): melee open out of his reach and no phase one channels work
  (0 of 60 missed on two builds); 351's drag got 25h into the winter alive,
  replaced by 386's walk.
- r35 (371-373): the trap clearances on its trigger work, the ghoul pickup by
  class partial; the rest replaced by 386.
- r36 (386): the walk, its steps, slides and seats, the held facing (a member in
  a cone 26% to 9%), the plague's goals (on the Shamblings 31% to 68% of their
  life), traps on the rim side: work. Ghouls on the death knight partial.
  Distracting Shot removed by 390.
- r37 (390): round 37's Picked list. Untested.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2): the 3 s aura fades first, and a
  taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): spells in flight, procs
  and DoTs carry a braked DPS past 130% by the taunt aura's end.
- Dragging him out at 70% (r10): more walk-back damage than melee chase
  saved, and him out of the ranged's 30 yd reach.
- Focus and the 72% hold (253, 277, 288, 310; r21-r32), with its variants: a
  25h Shambling took 60-86 s against 60 s summons, so 3-6 spawned and his
  lowest stayed 71-73%; replaced by the plague (323).
- The leftover spirit 16 yd north of the free tank (33, r7-r32): replaced by
  the spot beside him (324).
- A cure slack past jump reach (r27): the core's player reach is exactly 10
  yd 3D; the 9.7-10 yd misses it chased jumped to nobody.
- The heal hold in phase three (r28, reasoned): its stack walk is the side
  flip away from Vile Spirits.
- Backing out the reach cap at its tripped line (r29-r31, reasoned): the
  extra own hits came from the face spot, then the healers' square.
- Shamblings faced outward from C (r12-r31), then into the nearest ice shard
  (321, r32-r35): a member stood in a held one's cone in 26% of 25h samples;
  386 faces them away from both camps.
- Every stand 11 yd off traps (r12-r34): four live traps leave nowhere to
  stand; 371 keys on the 3 yd trigger instead.
- Trap squares (229, 308, 371; r23-r35) and turning the layout by his health
  (351, r34-r35): the raid stayed by the stairs, melee crossed traps, ghouls
  shared the pile; replaced by 386's walk.
- The free tank picking up every ghoul wave with a DPS death knight alive (372,
  r35): the plague sat on a ghoul beside the pile for a third of each
  Shambling's life.
- A hunter's Distracting Shot on each new Shambling (386, r36): its first swing
  one-shots the hunter, 47 of 96 casters dead within 12 s (390).
- Leading a first-winter leftover east past the tank cluster (r35's question):
  moot, the way from 386's end place to the off-tank's winter spot (267°, 62)
  crosses neither cluster.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), two tanks only (7), druids Innervate healers (8), phase two's
leftover spirit tanked by the spare tank (33, its spot amended by 324),
Infest shields (47), five healers at 25 (61), the video guides (62), every
difficulty unless heroic only (30); 86-97, 114, 123, 146, 159, 173, 174,
190, 192, 200, 218. The animated guide (225, 226-233); 33, 47, 146, 200, 218
lane may tune (234). Within 10 yd of him the free tank fetches from its own
place's side (279, 289). Polishing goes on (287). Tank healers put the reaper
taker first from 5 s before the due Soul Reaper (304). Shared, outside this
lane: Ritual of Souls stops at the pull (305). No Shambling melee deaths (307):
every phase one plague to the pile (308); one tank healer per tank in phase
one, externals on the free tank holding 2+ Shamblings under a line (lane may
tune) or a Frenzied one (309); no soulstone, battle res or stand-in for a dead
free tank (311); Misdirection and Tricks onto the free tank at each emerge
(312); the free tank's button on every reaper taunt, none else from 15 s before
unless under 40% (314, amends 304); its taunt kept from 8 s before (315). The
swap taunt over the Defile run (319). DPS stay on him all phase one, the pile's
plagues kill the Shamblings, the free tank keeps a leftover through the first
winter, heroic melee kill a Frenzied one (323, 332). A leftover phase two
spirit is tanked beside him, Soul Shriek off the stack (324). 347, 349 and 350:
round 34. Clearances on the trap's trigger (371), 373's plague ends. The ring
walk of 386, its stops, steps, triangle, the rim side, circles at the end place
and the ghouls on a DPS death knight, with how fast the plague kills the
Shamblings as its measure; it replaces 371's squares, 372, 351's drag, 348's
hold, 321's shard and AT. The holder faces him on every step, its healers walk
once it stands, no Distracting Shot (390). Every mechanic is polished until
bots do it in every pull.

**Open questions:** round 37's.

## Round 37 (build `f77e72c6e`'s results, decision 390)

**Read:** `w207-the-lich-king-25h-job1.md` and `w207-the-lich-king-25n-job2.md`
(30 pulls each), all 60 traces, through `--window` and one-off counts of his
swings, the healing and each member's movement round every step.

**Stop rules:** the set is the user's.

**Verdicts on r36 (386)**, 25h; 25n, the target in brackets:

- Works: every trap at a place stepped for; trap hits 3 from 1 trap (0; 81
  before); a member in a held front in 9%; 8% of samples (5%; 26% before);
  Shockwave deaths 159 at 25h (under 210); the plague on the first two
  Shamblings 68 and 49%; 68 and 41% of their lives (31, 41; 41, 36), first tick
  after 21 and 22 s; 21, 22 (31, 22; 27, 21).
- Partial: dead by the winter 26 and 20 of 30; 7 and 3 (19, 23; 7, 0), after 129
  and 89 s; 124 and 90 (124, 64). They live longer, his winter coming at 3:08;
  2:20 (2:35; 2:01). Ghouls on their holder 54%; 58% (75%).
- Worse: the first winter reached by 20 of 30 at 25h (28 before), 413 dead in
  phase one there, 59 at 25n.
- By composition, `--window` misses A / B / C: two dead 25h 5 / 3 / 2, 25n 9
  each; places 25h 1 / 0 / 0; end 25h 0 / 1 / 2; 308 plague 2 / 3 / 1 and 1 / 4 /
  3; add tank 7 / 8 / 4 and 8 / 8 / 7.

**Its back-outs:** three fired. The taunt held for a distracted Shambling
(hunters killed in more than 3 pulls) goes with 390b. The other two read wrong:
`386 end` missed 11 and 22 (over 6) only because the reader held the Shamblings
to 5 yd of a place the code keeps them 8 from; read at 10, 3 and 0 miss. `308 plague` missed 10 at 25n
(over 5), 5 of them landings on a Shambling past 10 yd but inside its combat
reach, which the reader left out; the other misses came 1.7-4.4 s after landing,
none from waiting for a bare goal.

**Why phase one kills at 25h:** 24 of 37 main tank deaths came within 4 s of a
step. It ran 83% of its walking samples with its back to him (85% at 25n): his
swings landed 0.36 a second there and 0.21 facing him, 15.0k against 8.6k a
second (25n 9.9k, 5.9k). 75-88% of the healers left with it, and healing on it
in a step's first 2 s was half of what followed (7.7-8.6k against 15-17k). Then
33 of 56 hunters died within 12 s of their Distracting Shot (25n 14 of 40).

**Picked:**

1. 390a: the holder backs up (4.5 yd/s, so 5-6 s a step) while he hits it and
   stands over 90° off its way, on stand walks only (98% of its walking); a trap
   dodge stays a run.
2. 390a: every healer but the off-tank's waits until he stands at his new place
   (8 s at most), at its old seat or, on steps 1-3, the first spot in reach of
   the walk's end; a trap within 7 yd of it or a holder out of reach or sight
   sends it on.
3. The steps start at 90% and come 8 s apart, 5.5 s when two or more are due.
   Replayed on the 60 traces: all 50 pulls that reached the winter are at the
   end by 70%, his last move (step 8) a median 19 s (25n) and 51 s (25h) before.
4. 390b: Distracting Shot gone, with its walk, its taunt hold and probe; the
   off-tank taunts each Shambling as it forms.
5. Bug: the off-tank hopped between `addtank` and `addtank face`, 258 and 257
   turns within 3 s, its face spot leading the Shamblings out of the 8 yd that
   allowed it. A Shambling now counts as at the place up to 14 yd past it along
   `away` too (`AtPile`); replayed 87 and 138, the rest the walk's own steps.
6. Bug: warlocks took their end seat a step early and died in the cones of the
   Shamblings still walking through (7 pulls); they wait for them to pass.
7. Reader: `390 holder`, `390 taken`, the off-tank's turns, the holder's deaths,
   the two misreads above; 186 tests pass.

**Trap checks:** he has no cone in phase one, so a turn during a step hits
nobody; the waiting healers stand 122° or more off the held Shamblings' facing.

**Retunes and back-outs:**

- Steps from 90%, 8 s and 5.5 s apart: 85% and 5.5 s if his last move (step 8)
  starts under 8 s before 70% in more than 3 pulls or `386 end` misses pass 6.
- A waiting healer leaves for a trap within 7 yd: 10.5 if a throw hits a waiting
  one in more than 2 pulls.
- Backing up from 90° off: from 120° if he is off his place (`386 places`) in
  more than 6 of 30.
- 14 yd past the place: 10 if the plague is on the first Shambling under 60% of
  its life.

**Next window must show** (window 207 in brackets, 25h; 25n): main tank deaths
within 4 s of a step under 8 (24; 0), its back to him in 20% or less (83%; 85%);
no hunter killed by a new Shambling, `390 taken` missed under 5 (10; 8); phase
one deaths under 206; 29 (413; 59); 28 of 30 at the first winter at 25h (20);
the Shamblings no worse: 26 and 20 dead; 7 and 3, after 129 and 89 s; 124 and
90, the plague on them 68 and 49%; 68 and 41%; quick turns under 140 (258; 257).

**Navprobe** (phase one floor; the healers' spots with 5 yd to four sides, and
in sight of the walk's end beside them):

| Spot | Polar | World X Y |
|---|---|---|
| healers' wait, step 1; end of his walk | (160, 29.8); (95, 34) | 475.6 -2114.5; 500.9 -2090.4 |
| healers' wait, step 2; end | (140, 24.4); (64, 32) | 484.9 -2109.0; 517.3 -2096.1 |
| healers' wait, step 3; end, past the 43° shard | (105, 19.9); (38, 38) | 498.5 -2105.4; 533.6 -2101.6 |
| off-tank 18 yd past I9, I10 (floor-checked live) | (220, 56), (220, 65) | 461.0 -2160.4, 453.9 -2167.0 |

**Question:**

1. At 25h nearly every step is a trap's, and half the healers stood within 7 yd
   of it, so they still walk with the main tank. If 8 or more main tanks still
   die within 4 s of a step, seat two of the five healers 12 yd further along the
   walk, so one trap moves only part of them? (a) Yes; (b) no. Recommend (a),
   only on that result.

Round 36's question (every second ghoul wave to the off-tank) is not asked: the
first two Shamblings died in 46 of 60, over its 42.

Shared code: none.

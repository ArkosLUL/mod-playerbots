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
(332). Round 36's build is untested: the newest results are `910f38ce5`'s
(round 35's build).

**Fight model** (builds `71cd04ca2` to `910f38ce5`):

- His intro ends at E (465.07, -2123.47), about (178.2°, 38.6), 2 yd from the
  middle line's first stop; at the engage he swings at his first victim (top
  threat) at once if in reach.
- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about
  12 yd/s; nearer, he stays.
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
- 25h draws a median 9 Shadow Traps before the first winter at 2:35 (2:21-3:20);
  25n has none and gets there at 2:01.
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

**Compositions on `910f38ce5`** (10 pulls each, all wipes, 0 clean; the
median of each pull's lowest point): 25n A 69%, B 68%, C 67%, 18 of 30 ending
at 67-69%, 9 reaching the second winter, best 38%; 25h A 69%, B 70%, C 69%,
28 of 30 reaching the first winter, 14 phase two, best 62%.

25n deaths: his melee 211, Raging Spirit melee 206, Shockwave 141, Soul Shriek
134, Infest 81; median wipe 4:00. 25h: Raging Spirit melee 216, Shockwave 210,
Shambling melee 164 (5.5 a pull), Soul Shriek 105, his melee 93, Pain and
Suffering 46, Infest 40, Drudge Ghoul melee 25; median wipe 3:45.

**Open failures**, ranked by pulls missed on `910f38ce5` (25n + 25h):

1. The Shamblings outlive the plague (the user's measure): `386 two dead` 44
   (30, 14), with `386 ghouls` 59 (30, 29), `386 front` 53 (23, 30), `add tank`
   47 (21, 26) and `308 plague` 26 (5, 21). Picked in r36.
2. First winter: `233c shriek` 31 (23, 8), `winter adds` 27 (10, 17), `233b
   burst` 24 (11, 13), Raging Spirit melee.
3. `enrage` 28 (10, 18), 25h `233a frenzy` 27.
4. `healer split` 23 (17, 6), `reaper cover` 12 (9, 3); 25n valkyr split,
   drag and drops 8, 8 and 7, `232 spurs` 9 of 9, `edge casters` and `push` 7.
5. 25h `386 traps` 7 pulls (81 hits), `348 front` 5, `351 winter` 4.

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
- r35 (371-373) on `910f38ce5`: the squares and his place in them work; the
  free tank's pickup partial (41% and 33% to 57% and 56% of ghoul samples),
  the held facing worse. All but the trigger-keyed trap clearances and the
  pickup by class replaced by 386.
- r36 (386): the ring walk, round 36's Picked list. Untested.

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
walk of 386, its stops, steps, triangle, Distracting Shot, the rim side,
circles at the end place and the ghouls on a DPS death knight, with how fast
the plague kills the Shamblings as its measure; it replaces 371's squares, 372,
351's drag, 348's hold, 321's shard and AT. Every mechanic is polished until
bots do it in every pull.

**Open questions:** round 36's.

## Round 36 (build `910f38ce5`'s results, decision 386)

**Read:** `w204b-the-lich-king-25h-job3.md` and `w204b-the-lich-king-25n-job4.md`
(30 pulls each), all 60 traces through the reader's new `--window`; 386's
drawing and transcript lines 35-101.

**Stop rules:** the set is the user's.

**Verdicts on r35 (`910f38ce5`), pulls missed A / B / C:** 371 squares 0 at
both, his place 25n 0, 25h 2 / 1 / 2: works. 371 traps 25h 1 / 3 / 3, 81 hits
from 7 traps crossed, 10-14 members a throw: its 10-hit back-out fired, and 386
replaces the squares. 372 ghouls missed in 59 of 60, 57% and 56% on the free
tank (41%, 33%), there after 11.7 s (15.6, 17.7). 373 plague 25n 1, 25h 2 / 4 /
1: works. 351 winter 25n 0, 25h 3 / 1 / 0. 350a facing 25n 23, 25h 30 of
30, a member in a held one's front in 26% of 25h samples (9%): worse.

**Where the plague's time goes** (`--window`, both raids):

- Not the dispel: a median 0.2 s after `delivered`, 12 of 202 later than 1 s;
  the carrier's walk takes 1.8 s (25h) and 2.1 s (25n).
- A fresh one lands on a ghoul in 70 of 138 (25h) and 54 of 93 (25n), on a
  Shambling in 36 and 36, on nobody in 26 and 2, on a member in 6 and 1.
- Leaving a Shambling it goes to a ghoul in 88 of 146 and 60 of 103.
- So it sits on a ghoul for 35% and 34% of the first and second 25h
  Shambling's life (25n 31%, 25%), on another Shambling for 18% and 23%
  (12%, 35%); the first waits 12% and 14% of its life for a first plague.

**Picked** (386 whole, `Jobs/LichKingRound.{h,cpp}`):

1. The walk: stops and step table, a step per trap within 10.5 yd of a place,
   his health from 85% to 71.5% for the rest, places sliding off traps.
2. The triangle: `away` turns every held Shambling off both camps; camp seats
   within 4.2 yd; the cover hunter keeps its seat when it can.
3. The plague's goal is a held Shambling, a bare one first, from the camps'
   side; carriers walk round a trap instead of isolating.
4. The ghouls on a DPS death knight by him (`AssignGhoulTank`), the free tank
   only without one; Distracting Shot from the second Shambling on.
5. Traps passed on the rim side (`DetourTo`); circles at (239°, 32); the first
   winter's clusters mirrored beside the walk's end (`WinterDeg`).
6. Removed: squares, his squares, the drag, AT, the shard and their checks.
7. Reader: `--life`, `--round`, `--window`, eight `386` guide lines, the
   `--shockwave` bands off the camps. 178 tests pass.

**Counter-finding:** a ghoul's death or expiry also adds a stack. By hand the
second 25h Shambling may be only 50-75% down at 2:35, against 23 of 30 dead.

**Rosters:** all three designs carry two DPS death knights and two hunters, so
the off-tank's ghoul path runs only once both are dead: no window tests it.

**Retunes and back-outs:**

- Walk from 85%, 3 s a step: from 90% if `386 end` misses pass 6 of 30.
- Slide 14 yd at most: 8 if `386 places` misses with `slid` places pass 6.
- Seats 1.1·√(n + ½) yd: 1.6 if one throw hits more than 8 of the camp.
- Bare goal awaited until 2 s to the tick: dropped if `308 plague` misses pass
  21 (25h) or 5 (25n).
- The taunt held for a distracted Shambling (60°, 10 yd, 3 s): 1.5 s if `add
  tank` misses pass 26 (25h) or Shamblings kill hunters in more than 3 pulls.
- Ghouls on the death knight: back to 372 if ghoul melee kills over 40 (25).
- Free tank's first winter spot (267°, 62): stay at the last stop until the
  cast ends if a leftover's Shockwave kills over 10 in its first 10 s.

**Next window must show** (window 204's figure in brackets, 25h; 25n): first two
Shamblings dead by the winter in more than 19 and 23 of 30 (7 and 0), after
under 124 and 64 s; the plague on them over 31% and 41% of their life (41%,
36%), its first tick under 31 and 22 s (27, 21); Shockwave deaths under 210
(141); a member in a held one's front 5% (26%); trap hits 0 (81); ghouls on
their holder 75% (56%, 57%); the first winter no later than 2:35 (2:01).

**Navprobe** (phase one floor, or the first winter's for the last four; stops
are 386's own): the free tank 4 yd past the inner place, each also for sight of
the middle place.

| Spot | Polar | World X Y |
|---|---|---|
| step 0, 1 | (142, 12), (156, 13) | 494.0 -2117.2, 492.0 -2119.5 |
| step 2, 3 | (51, 5), (10, 13) | 506.7 -2120.8, 516.3 -2122.5 |
| step 4, 5 | (329, 14), (288, 16) | 515.7 -2132.0, 508.5 -2139.9 |
| step 6, 7 | (261, 20), (241, 25) | 500.4 -2144.4, 491.4 -2146.9 |
| step 8, 9, by the 223° shard | (230, 45), (227, 53) | 475.0 -2159.0, 467.6 -2163.8 |
| holder's pull past O9 | (259, 49) | 494.1 -2172.3 |
| spirit holder | (294, 62) | 528.8 -2181.3 |
| free tank, 10N | (267, 62), (280, 62) | 500.4 -2186.6, 514.4 -2185.7 |
| tank slots, first and last column | (287, 51), (334, 51) | 518.5 -2173.4, 549.5 -2146.9 |
| ranged slots, first and last column | (227, 57), (207, 51) | 464.8 -2166.3, 458.1 -2147.6 |
| ranged slots 9 and 10 | (234, 51), (233, 57) | 473.5 -2165.8, 469.4 -2170.2 |

**Question:**

1. If the second 25h Shambling dies in fewer than 23 of 30 and the first two
   together in fewer than 42 of 60, the ghouls may have been its stack-builders.
   Then let the off-tank keep every second ghoul wave at the pile? (a) Yes; (b)
   keep them all on the death knight. Recommend (a), only on that result.

**Review:** the ninth ranged winter slot (used in 1 of 30 25N pulls) and later ones fell at 200° and
below, on or past the platform's edge by the stairs: now up from 227. A carrier whose goal catches the
plague re-picks the bare one; the cover spot is the nearest to the seat within 15 yd; a tank's way
round a trap stays latched.

Shared code: none.

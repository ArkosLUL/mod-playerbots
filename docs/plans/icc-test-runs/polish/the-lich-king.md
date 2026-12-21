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
r30, r35) and `add tank` (192; r13-r15, r17, r19, r20, r24, r27-r32);
`enrage` (r18) stays waived; 323's per-difficulty back-out is waived too
(332). Round 35's build is untested: the newest results are `0da797d16`'s
(round 34's build).

**Fight model** (builds `71cd04ca2` to `0da797d16`):

- His intro ends at E (465.07, -2123.47), about (178.2°, 38.6), inside his
  first square; at the engage he swings at his first victim (top threat) at
  once if in reach.
- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about
  12 yd/s; nearer, he stays.
- Phase one (r35), a frame along south (s) and west (w) from C: healers in
  square 1 (s 16, w 0), ranged in 2 (26, -10) and 3 (16, -10), 4 (26, 0)
  spare, his 5 (36, 0) and 6 (26, 10), each 10 yd; AT (17, 17), 17 / 28.5 /
  27 yd from squares 1-3, 26 from him. Ghouls spawn beside him at 10 s then
  every 30 s; Shamblings in a 15 yd disc 15 yd in front of him, summoned at
  about 0:16, 1:16, 2:16, 3:16, out 5 s later. Each is in zone combat from
  its spawn, passive 5 s, then attacks its top threat, else a random
  non-tank; heal threat sends an untaunted one to a healer.
- Ice shards 41 yd out at 43°, 137°, 223°, 317°; AT faces the 137° one
  (473.65, -2096.70), 17 yd off.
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

**Compositions on `0da797d16`** (10 pulls each, all wipes, 0 clean; the
median of each pull's lowest point): 25n A 69%, B 56%, C 68%, 18 of 30
wiping in the first winter at 68-69%, 5 reaching 39%; 25h A 69%, B 72%, C
70%, best 67%.

25n deaths: his melee 199, Raging Spirit melee 180, Soul Shriek 159,
Shockwave 130, Infest 111; median wipe 4:06. 25h: Shambling melee 195 (6.5 a
pull), Shockwave 156, Raging Spirit melee 138, his melee 125, Soul Shriek 87,
Infest 84, Drudge Ghoul melee 53, Pain and Suffering 44, Remorseless Winter
23; median wipe 3:41.

**Open failures**, ranked by pulls missed on `0da797d16` (25n + 25h):

1. `372 ghouls` 60 (r35); `350a facing` 47 (22, 25); `add tank` 45 (20, 25).
2. `308 plague` 35 (9, 26), `373 plague` 31 (7, 24), 25h `350b back` 28 and
   `229 squares` 24 (r35 replaces both checks' squares).
3. `351 winter` 31 (12, 19), and with it a leftover Shambling led through the
   tank cluster: Shockwave killed 53 at 25n in the winter's first 10 s, in 13
   pulls (18 in 9 on `6bfeb8f2b`), 24 in 8 at 25h (r35's question).
4. First winter Raging Spirit melee and Soul Shriek: `233c shriek` 31 (24,
   7), `winter adds` 28 (14, 14), `233b burst` 20 (12, 8).
5. 25h `348 front` 21, `233a frenzy` 21, `enrage` 15; 25n `valkyr drag` 15,
   split 12, drops 10.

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
- r34 (347-351) on `0da797d16`: melee open out of his reach and no phase one
  channels work; the front partial; the held facing doesn't; the drag gets
  25h into the winter alive (Remorseless Winter deaths 167 to 23) but costs
  Shambling deaths while it turns.
- r35 (371, 372): round 35's Picked list. Untested.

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
- Shamblings faced outward from C (r12-r31): at AT the front points at the
  raid; the shard facing (321) replaces it.
- Every stand 11 yd off traps (r12-r34): four live traps empty the squares;
  371 keys on the 3 yd trigger instead.
- Two groups sharing a clean square when none is free (r35, simulated): twice
  the group moves to keep 4% more seats off traps.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), two tanks only (7), druids Innervate healers (8), phase two's
leftover spirit tanked by the spare tank (33, its spot amended by 324),
Infest shields (47), five healers at 25 (61), the video guides (62), every
difficulty unless heroic only (30); 86-97, 114, 123, 146, 159, 173, 174,
190, 192, 200, 218. The animated guide (225, 226-233); 33, 47, 146, 200, 218
lane may tune (234). Within 10 yd of him the free tank fetches from its AT
side (279, 289). Polishing goes on (287). Tank healers put the reaper taker
first from 5 s before the due Soul Reaper (304). Shared, outside this lane:
Ritual of Souls stops at the pull (305). No Shambling melee deaths (307):
every phase one plague to the pile (308); one tank healer per tank in phase
one, externals on the free tank holding 2+ Shamblings under a line (lane may
tune) or a Frenzied one (309); no soulstone, battle res or stand-in for a
dead free tank (311); Misdirection and Tricks onto the free tank at each
emerge (312); the free tank's button on every reaper taunt, none else from
15 s before unless under 40% (314, amends 304); its taunt kept from 8 s
before (315). The swap taunt over the Defile run (319); the free tank turns
its Shamblings' front into the nearest ice shard (321). DPS stay on him all
phase one, the pile's plagues kill the Shamblings, the free tank keeps a
leftover through the first winter, heroic melee kill a Frenzied one (323,
332). A leftover phase two spirit is tanked beside him, Soul Shriek off the
stack (324). 347, 349, 350 and 351's drag: round 34. The guide's trap squares
(371 a and c, replacing 229's and 308's squares, 322 and 348's L1), the free
tank picks up the ghouls (372 a). Every mechanic is polished until bots do it
in every pull.

**Open questions:** round 35's.

## Round 35 (build `0da797d16`'s results, decisions 371-373)

**Read:** `w201-the-lich-king-25n-job1.md` and `w201-the-lich-king-25h-job2.md`
(30 pulls each) and their 60 traces through the new `--guide` lines; the
guide's frames 0212-0235 and 0400-0411.

**Stop rules:** the set is the user's.

**Verdicts on r34 (`0da797d16`):** 347 and 349 met in all 60 pulls. 348 25n
met, 25h 18% (39%), missed in A 6, B 7, C 8. 350a not met (25n 22, 25h 25
pulls; hits past the free tank 97 to 104 and 37 to 35), reach samples up a
third: no back-out. 351: past 45 yd a median 92% at 25n (80%), 84% at 25h
(48%), Remorseless Winter 167 to 23; but its back-out fired: 25h Shambling
melee plus Shockwave 351 against 264, 169 of 229 phase one deaths to them in
the quarter of phase one the layout turned (25n: 10).

**Picked:**

1. 371 (a): the guide's six 10 yd squares (`SQUARES`, `Jobs/LichKingStands.cpp`),
   seats on a 4×4 grid in each group's own (`SeatGroup`), a fouled square left
   for the nearest free one (`MoveFouledSquares`), AT beside the block. Traps
   key on their 3 yd trigger (`TRAP_CLEAR` 11 to 6), or no square stays usable.
2. 371 (c): he is moved to the nearest free one of his two squares, else of the
   block (`hisSquare`, `HolderSpot`). The first draft put the holder 3 yd past the
   new square's centre, within his 7.5 yd stop, so he would have moved 5 yd or
   not at all; it now walks 7 yd past the centre until he is 2 yd inside.
3. 372 (a): the free tank's pickup by class (`AssignPickup`,
   `Jobs/LichKingTanks.cpp`, `lk.pickup`) once a wave is 2.5 s out, a loose,
   due or rising Shambling first. Baseline on the free tank: 40.5% of ghoul
   samples at 25n, 32.5% at 25h, first after 15.6 and 17.7 s. From the review:
   its rotation leaves Avenger's Shield and Death and Decay to the pickup
   (`IsLkPickupSpellHeld`), since the shield went out at 0:03, 0:34 and 1:05 and
   was on cooldown at 157 of 184 waves with a paladin free tank; Faerie Fire
   (Feral) for a druid, which held a Shambling, so couldn't walk to Swipe, at 55
   of 72 waves; runes checked before Death and Decay; no Righteous Defense on
   his victim.
4. 351: the turn paced by his health (`UpdateDrag`), 15° for each eleventh of
   75-71% and at most one step every 1.9 s: about 3 s a step at 25h, where
   75-70% takes 40 s, 2 s as before at 25n, where it takes 24.5 s. One rule at
   every difficulty (decision 30), in place of the first draft's heroic 3 s.
5. Reader: `--ghouls`, plague carries by end, square moves, `371 squares`,
   `371 his`, `371 traps`, `372 ghouls`, `373 plague`. Tests: 175 pass.

**Retunes and back-outs:**

- Trap clearance 6, dodge under 5: back toward 11 if 25h `371 traps` passes 10
  hits over 30 pulls (4), or a throw drops anyone off the platform.
- AT (140°, 30) to (135°, 24): back if 25h `add tank` misses pass 25 or
  Shockwave deaths on `square` stands rise.
- Holder 3 yd at 20° north of west: due west if a Shambling's first snapshot is
  under the platform (Z 840.9), unchecked past the stairs' 46 yd edge.
- Melee opening (150°, 23) to (160°, 30), by his square: back if the `347
  reach` median passes 3 s.
- Turn paced by health: back to 2 s a step if 25h deaths to Shamblings while
  turning stay over 169, or `351 winter`'s median falls under 84% (25n 92%).
- Pickup walk: dropped if 25h Shamblings' first victims off tanks rise.
- Pickup hold: dropped if 25h `add tank` misses with a paladin free tank rise.

**Next window must show:** `371 squares` 75% in every pull; `371 his` 75%;
`371 traps` at most 4 hits; `372 ghouls` 75%, reached within 8 s; `373 plague`
lost 25% or less at 25h (42%; 25n 11%); 25h Shambling melee plus Shockwave
under 351, ghoul melee under 53.

**Navprobe** (world X Y; phase one floor, all turned with `lk.drag`):

| Spot | Polar | Frame 0 | Frame 180 |
|---|---|---|---|
| square 1, healers | 180°, 16 | 487.63 -2124.66 | 519.63 -2124.66 |
| square 2, ranged | 201.04°, 27.86 | 477.63 -2134.66 | 529.63 -2114.66 |
| square 3, ranged | 212°, 18.87 | 487.63 -2134.66 | 519.63 -2114.66 |
| square 4, spare | 180°, 26 | 477.63 -2124.66 | 529.63 -2124.66 |
| square 5, his | 180°, 36 | 467.63 -2124.66 | 539.63 -2124.66 |
| square 6, his | 158.96°, 27.86 | 477.63 -2114.66 | 529.63 -2134.66 |
| AT | 135°, 24 | 486.66 -2107.69 | 520.60 -2141.63 |
| holder's pull past 5 | 180°, 43 | 460.63 -2124.66 | 546.63 -2124.66 |
| holder, intro | 180°, 30 | 473.63 -2124.66 | - |
| melee opening, 2.5 yd round | 160°, 30 | 475.44 -2114.40 | - |

Squares reach 5 yd each way from their centres (5's corners at r 41.3). The
arcs between: every 15° from frame 0 through the west (lower θ) to 180. The
boss doc's Layout already says these settle; it changes if one doesn't.

**Questions:**

1. Where does the free tank hold a leftover Shambling as the first winter
   starts? The turned layout leaves AT east of the tank cluster (-45°), while
   his winter spot is west of it (7°, 62): the Shambling chases him through the
   cluster and its Shockwave killed 53 at 25n in the first 10 s. (a) East, past
   the cluster's last column on AT's side, facing away from the raid; (b) as
   now. Recommend (a).

Shared code: none.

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
r30) and `add tank` (192; r13-r15, r17, r19, r20, r24, r27-r32); `enrage`
(r18) stays waived; 323's per-difficulty back-out is waived too (332), the
plague polished until it kills Shamblings before the first winter at both
difficulties. Round 34's build is untested: the newest results are
`6bfeb8f2b`'s (round 33's build); the upstream merge `9aed8c1b4` read the
same at 90-120 raids at once.

**Fight model** (builds `71cd04ca2` to `6bfeb8f2b`):

- His intro ends at E (465.07, -2123.47), about (178.2°, 38.6); at the
  engage he swings at his first victim (top threat) at once if in reach
  (none dies before 0:23 with r31's engage seat).
- He runs from E along y ≈ -2124.6 at about 12 yd/s and has the holder at
  0.2 s. Melee waiting at the drop reached him 4-10 s later (median 5.2 s).
- Phase one (r34): the holder at L1 (180°, 6), him about (179°, 13.5), AT
  (140°, 30) 21 yd from him (r33: L1 at 12, 19 yd); melee open at (150°,
  23). Squares: healers at (181.5°, 34.9), 23.4 yd from AT, 21.4
  from him, 4.2 from E (the spare while he engages); ranged at (213°, 18.5)
  and (195.6°, 28.3), 30.3 and 27.2 yd from AT; the spare (213°, 35.5) 39.2
  yd, 22.3 from E. Ghouls spawn beside him at 10 s then every 30 s;
  Shamblings in front of him, 1-30 yd out, summoned at about 0:16, 1:16,
  2:16, 3:16, out 5 s later, a median 28 yd from AT, 44-57 yd at 25h once
  traps move him. Each is in zone combat from its spawn, passive 5 s, then
  attacks its top threat, else a random non-tank; heal threat sends an
  untaunted one to a healer.
- Ice shards 41 yd out at 43°, 137°, 223°, 317°: the 137° one (473.65,
  -2096.70) is 11.2 yd from AT on a 129° heading; the 223° one sits behind
  squares 2 and 4.
- His 70% phase change waits while he casts (the 1 s Shambling summon, the
  ghoul channel): a crossing during a summon brings the new Shambling into
  the winter. 73-70% takes a median 22 s, 75-70% 36 s. At 70% he walks to C
  and casts the winter 2.5 s later; its aura reaches 45 yd, the south edge
  46 yd at 165-195°, so a raid in the south runs 67-86 yd to the north
  clusters (25H, `631_4`: 5 of 22 past 45 yd 5.5 s after the cast).
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. The
  raid pushes him about 7.5 s a percent at 25n, 10-11 s at 25h. With every
  DPS on it from its emerge a Shambling died a median 39-45 s after its
  first victim at 25n, 60-86 s at 25h, past the 60 s between summons. In
  the kill videos the plague kills them (a 12-stack one 37.6% to 9.2% in 3
  s) while they sit at 96-99% from the raid.
- Necrotic Plague: 15 s, a tick every 5 s (100k at 25n, 150k at 25h a
  stack), the first 5 s after landing. A removal jumps it with its stacks
  to the nearest unit in reach: a player 10 yd 3D, an add 10 yd from its
  combat reach in 2D, measured at the removal. Each removal gives him a
  Plague Siphon stack. A carrier at 7 yd/s runs 24.5 yd before 1.5 s short
  of the tick, so the pile is in reach from about 35 yd.
- A Shambling's swing on a non-tank is 30-78k. Its Shockwave (every 20-25 s,
  1.25 s cast) goes at its victim from wherever it stands: a 104° cone (90°
  at 10n) to about 20 yd plus anyone within 2 yd of its centre. A stun
  cancels its 1 s Enrage cast.
- Tranquilizing Shot (19801): 35 yd, 8 s cooldown, refused within the
  target's melee range.
- Shadow Traps (25h): arm after 5 s, trigger at 3 yd, knock back everyone
  within 10 yd, one every 15.5 s, near AT, the free tank's reach spot, L1
  and between the squares and the pile.
- Infest at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one; its ticks
  kill cloth in about 5 s unless healed past 90%.
- At 25n each winter a Raging Spirit (2.66M) every 20 s; Soul Shriek (17
  yd, ±52°, ±30° at 10n) points from the spirit at its victim and turns on
  the raid wherever a spirit tank walks through its spirit.
- Phase two frame 0, C (503.63, -2124.66): holder (0°, 3), free tank (20°,
  4), stack centre (180°, 5). The tanks take a median 113k in its first 8 s
  at 25n.
- Defile 38 s after each Quake, then every 32.5 s; Val'kyr 20 s after the
  first Quake, then every 45 s. Soul Reaper 40 s after each Quake's cast
  start, then every 30.5 s (a 1 s retry out of melee), 7-12 s after a
  heroic Frostmourne return; its 5 s DoT ends with +100% melee haste on him
  for 5 s, so the taker faces hasted swings 5-10 s after the cast. Berserk
  at 15:00. A taker past 30 yd never taunts (the trigger refuses); Hand of
  Reckoning and Taunt can miss, with no fallback; Soul Shriek's silence
  (73800) blocks Hand of Reckoning.
- Every tank button but Frenzied Regeneration (1.5 s) and every taunt is
  off the global cooldown.
- The second winter: bots wait on the spurs at 46 yd; 11 members each fell
  through the floor 45-49 yd from C in two pulls, cause unchecked.
- A bot walk's booked move refuses a re-aim at the same priority until its
  lock runs out (up to 5 s): the `wait` refusals in trace `move` records.

**Compositions on `6bfeb8f2b`** (10 pulls each, all wipes, 0 clean; the
median of each pull's lowest point): 25n A 49%, B 68%, C 68%, 20 of 30
wiping in the first winter at 66-69%, the rest reaching about 39%; 25h A
69%, B 70%, C 69%, the first winter's Remorseless Winter killing in 24.

25n deaths: Raging Spirit melee 193 (6.4 a pull), Soul Shriek 165, his
melee 146, Shockwave 96, Infest 96, Remorseless Winter 44; median 32
deaths, 4:26 (10:26). 25h: Remorseless Winter 167 (first a median 3:15),
Shambling melee 146 (4.9 a pull, 8.8), Shockwave 118 (175), Raging Spirit
melee 114, his melee 87, Pain and Suffering 86, Ice Burst 55, Soul Shriek
54; median 32 deaths, 3:55.

**Open failures**, ranked by pulls missed on `6bfeb8f2b` (25n + 25h), the
r34 lines read off its traces:

1. The first winter: `351 winter` 53 (29, 24 of 24), a median 80% and 48%
   of the living raid past 45 yd 5.5 s after the cast (r34).
2. `347 reach` 60, a median 5.2 s; `349 channels` 60, 73 and 95 casts a
   pull (r34).
3. `350a facing` 47 (19, 28), members in held cones in 3% and 14% of the
   samples; `308 plague` 45 (16, 29); `add tank` 36 (15, 21).
4. 25h `348 front` 30 (39% of melee samples in front or in a cone), `350b
   back` 30 (44% of dodges back), `229 squares` 26 (r34).
5. 25n Raging Spirit melee and Soul Shriek in the first winter; on
   `00b1d1cb9`: `233c shriek` 29, `valkyr drag` 24, `233a frenzy` 23.

**Fixes in place:**

- r1-r2: no non-tank on-attacker DoTs, healer target pickers or phase one
  Army; Shamblings taunted first, in the emerge's last 1.5 s.
- r3-r4: a per-Shambling brake; melee out of its 2 yd boundary.
- r5-r6: winter healers first in the tank cluster; DPS take a spirit only
  once settled 3 s. Work.
- r8-r11 (47, 62): Misdirection and Tricks on the holder, Infest shields,
  the video guide's tactics, AoE taunts never with him in reach. Work.
- r12-r20, r24, r26-r28 (146-233, 279, 289): Defile pre-spread, instant
  stuns, the free tank's reach, fetch and trap re-latch, externals held for
  Soul Reaper, melee out of held cones to 22 yd, the cover hunter, held
  cures, the pile, plague nitro, the stand walk re-aim. Work; the pile spot
  and phase two heal hold partial.
- r30 on `69c58383e` (decisions 307-315): 25h Shambling melee 13.4 to 6.1
  a pull; plague, first victims, buttons missed. Partial.
- r31 on `56e84e0b1`: the engage seat works; the reaper reach holds (no
  taker past 30 yd); square 1's move: free tank hits on it 57 to 26.
- r32 on `00b1d1cb9` (321, 319): the shard facing works for held adds (the
  free tank's own hits past its victim 75 to 23 at 25h, 17 to 2 at 25n);
  25h Shockwave and Shambling melee deaths still rose (loose adds); the
  swap taunt over the Defile run holds (no miss on a run), 3 new misses
  from silenced or idle paladins. Partial.
- r33 on `6bfeb8f2b` (323, 324): 25h Shambling melee 8.8 to 4.9 a pull,
  Shockwave 5.8 to 3.9; the first winter now the top 25h killer; 25n
  wipes moved into the first winter (20 of 30), 323's back-out fired there,
  waived (332). Partial.
- r34 (347-351): round 34's Picked list. Untested.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2): the 3 s aura fades first, and a
  taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): spells in flight, procs
  and DoTs carry a braked DPS past 130% by the taunt aura's end.
- Dragging him out at 70% (r10): more walk-back damage than melee chase
  saved, and him out of the ranged's 30 yd reach.
- Focus and the 72% hold (253, 277, 288, 310; r21-r32), with its variants
  (from 80%, a fixed 15 s lead, the holder braked, a higher hold): a 25h
  Shambling took 60-86 s against 60 s summons, so 3-6 spawned and his
  lowest stayed 71-73%; replaced by the plague (323).
- The leftover spirit 16 yd north of the free tank (33, r7-r32): 25n spirit
  melee and Soul Shriek stayed the second and third killers; replaced by
  the spot beside him (324).
- A cure slack past jump reach (r27): the core's player reach is exactly
  10 yd 3D; the 9.7-10 yd misses it chased jumped to nobody.
- The heal hold in phase three (r28, reasoned): its stack walk is the side
  flip away from Vile Spirits.
- Backing out the reach cap at its tripped line (r29-r31, reasoned): the
  extra own hits came from the face spot, then (r30) the healers' square,
  its Shamblings a median 6 yd from AT.
- Shamblings faced outward from C (r12-r31): at AT the front points at the
  raid; the shard facing (321) replaces it.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), two tanks only (7), druids Innervate healers (8), phase two's
leftover spirit tanked by the spare tank (33, its spot amended by 324),
Infest shields (47), five healers at 25 (61), the video guides (62), every
difficulty unless heroic only (30); 86-97, 114, 123, 146, 159, 173, 174,
190, 192, 200, 218. The animated guide (225, 226-233); 33, 47, 146, 200, 218
lane may tune (234). Within 10 yd of him the free tank fetches from its AT
side (279), kept at every difficulty (289). Polishing goes on (287). Tank
healers put the reaper taker first from 5 s before the due Soul Reaper
(304). Shared, outside this lane: Ritual of Souls stops at the pull (305).
No Shambling melee deaths (307): every phase one plague to the pile,
squares moved so a carrier reaches it before the first tick (308, replacing
226's first two and 278); one tank healer per tank in phase one, externals
on the free tank holding 2+ Shamblings under a line (lane may tune) or a
Frenzied one (309); no soulstone, battle res or stand-in for a dead free
tank (311); Misdirection and Tricks onto the free tank at each emerge (312);
the free tank's button on every reaper taunt, none else from 15 s before
unless under 40% (314, amends 304); its taunt kept from 8 s before (315).
The swap taunt over the Defile run (319); the free tank turns its
Shamblings' front into the nearest ice shard (321). The trap squares stay
(322). DPS stay on him all phase one, the pile's plagues kill the
Shamblings, the free tank keeps a leftover through the first winter, heroic
melee kill a Frenzied one; every difficulty, a back-out per difficulty if
its phase one gets worse (323, replacing 253, 277, 288, 310). A leftover
phase two spirit is tanked beside him, Soul Shriek off the stack (324).
332: see Polishing; 347-351: round 34's Picked list. Every mechanic is
polished until bots do it in every pull.

**Open questions:** round 34's.

**Watch next:** round 34's list.

## Round 34 (build `6bfeb8f2b`'s results, decisions 347-351)

**Read:** round 33's reports `w196-the-lich-king-25n-job1.md` and
`w196-the-lich-king-25h-job2.md` (30 pulls each), the upstream merge check's
`w197-the-lich-king-25n-job2.md` and `w197-the-lich-king-25h-job3.md` on
`9aed8c1b4` (90-120 raids at once, weighed lower: the same picture, 25h
Shambling melee 6.1 a pull). The decisions' 25H trace
`631_4_the-lich-king_1797794053` (shadow priest Icijao, Blood tank Icijam).
Scratch: the six new `--guide` lines over w196's 60 traces; his 80/75/73/70%
times over 242 traces.

**Stop rules:** the set is the user's (347-351, 352 builds it with
Putricide r35); 332 waives 323's back-out.

**Verdicts on r33 (`6bfeb8f2b`):** 323 at 25h: Shambling melee 8.8 to 4.9 a
pull, Shockwave 5.8 to 3.9 (both met: 146 + 118 under 480), the first winter
in 24 pulls (met: 9); deaths moved to Remorseless Winter (167). 323 at 25n:
the back-out fired (phase two in 10 of 30, under 28; median low 68% B and C),
waived by 332. 324: 25n Soul Shriek 165, Raging Spirit melee 193, both now in
the first winter where 20 of 30 pulls wipe; not judged in phase two.

**Picked** (every difficulty; the user's 347-351):

1. 347: melee DPS bots stand at (150°, 23), spread 2.5 yd by guid, while he
   engages (`melee opening`, `MeleeOpening`, `Jobs/LichKingStands.cpp`): 11.5
   yd off his run, out of his reach, about 11 yd from him once the holder
   has him.
2. 348: L1 (180°, 12) to (180°, 6): him about (179°, 13.5), 6 more yd behind
   him before the healers' square (melee 7.4 yd off it, was 5.4); no
   reachable L1 under the kept squares and AT gets melee past 22 yd of the
   pile (best about 17-19.6 yd near C), so the cones are answered by 350a.
   The holder's trap dodge first takes a spot no nearer AT than L1 less 3 yd
   (`UpdateTrap`). A melee DPS bot on him within 60° of his facing (until
   70°) and its reach plus 3 yd steps to the first clean ring spot behind
   him (`lk.boundary` `front`, `InFrontOfHim`, `Jobs/LichKingWalks.cpp`).
3. 349: `icc lich king channel hold` blocks Blizzard, Hurricane, Volley,
   Mind Sear and Rain of Fire in phase one (`IsLkChannelHeld`).
4. 350a: holding Shamblings, `addtank reach` picks from the straight spot and
   those 27 and 21 yd from the emerging one every 15°: fewest members in its
   held Shamblings' cones (22 yd, 60°, 3.5 yd boundary) as they turn to it
   along the walk and chase to 3 yd short, then all facing the shard, then
   the shortest walk; kept while those cones stay empty (`ReachSpot`).
5. 350b: a ranged stand whose seat is clear but whose straight walk crosses a
   trap walks to a waypoint within 20 yd with both legs clear (`DetourTo`),
   again from each one reached; the priest's 1:18-1:53 hold came from the
   sweep round its seat failing with traps 727, 731, then 799 by the line.
   Review: from 1:53 to 2:22 its seat (square 4) sat 3.2 yd from trap 768,
   where `DetourTo` never ran; on `6bfeb8f2b`'s 30 25H pulls such fouled-seat
   holds came to about 3400 bot-seconds against 4100 for clear seats. A
   ranged stand whose sweep finds no spot it can walk to straight now detours
   to the sweep's first spot 12 yd off traps (`SweepAround` `direct` false).
6. 351: from 75% the phase one layout (L1, AT, the shard, the squares) turns
   15° every 2 s toward lower θ through the west to 180° (`UpdateDrag`,
   `FrameSpot`, `lk.drag`): turning east would sweep the free tank's
   Shamblings' cones over the raid. The squares end by the clusters; the
   reader's `229 squares` and `350b back` turn with it.

Reader: `347 reach`, `348 front`, `349 channels`, `350a facing`, `350b back`,
`351 winter`; `--shockwave` counts `front` steps. Tests: 169 pass.

**Retunes and back-outs:**

- The drag from 75% (decision: about 73%), 15° / 2 s (24 s): 73-70% takes
  about 22 s. Back to 73% if the median 75-70% time passes 41 s (36: ranged
  walk about 110 yd); slow to 15° / 3 s if 25h Shambling melee plus
  Shockwave deaths pass 264 (146 + 118).
- L1 (180°, 6): back toward (180°, 12) if 25h `add tank` misses pass 21 or
  Shockwave deaths pass 118 (Shamblings spawn 2-5 yd further from AT).
- Reach spot: back to the straight spot if 25h `350a facing` hits on the
  free tank's casts rise or its reach walks double.

**Next window must show:** `347 reach` median 3 s or less (5.2); `348
front` 25h 10% or less (39%); `349 channels` 0 (73, 95 a pull); `350a
facing` 25h 5% or less (14%); `350b back` 25h 75% (44%); `351 winter` 90% at
both (80%, 48%), 25h Remorseless Winter deaths under 167, 25n first winter
wipes under 20; `lk.drag` reaching 180 before 70% in most pulls.

**Navprobe** (polar at C, phase one floor): L1 (180°, 6) = (497.63,
-2124.66), the holder; melee opening (150°, 23) = (483.71, -2113.16), melee
spread 2.5 yd round it before the pull. Drag frame 180 (each 15° step between
lies on these arcs from the r33 spots): L1 (0°, 6) = (509.63, -2124.66); AT
(320°, 30) = (526.61, -2143.94), the free tank; shard (317°, 41) =
(533.62, -2152.62), what AT faces; squares (1.5°, 34.9) = (538.52,
-2123.75), (33°, 18.5) = (519.15, -2114.58), (15.6°, 28.3) = (530.89,
-2117.05), (33°, 35.5) = (533.40, -2105.33). Arcs: AT r 30 from 140° to
-40° through 90°; squares r 18.5-35.5 from 181.5-213° to 1.5-33°.

**Questions:**

1. 351 says ranged go to squares on the drag's side; built as the whole
   layout turning with him, ranged walking about 110 yd in 24 s. Keep, or
   jump the squares once to the final frame? Recommend keep: a jump crosses
   C, his cone and the pile.
2. 348: past 22 yd of every held cone is out of reach while 322 keeps the
   squares; accept 17-19.6 yd with the cones faced off members (350a)?
   Recommend yes.

Shared code: none.


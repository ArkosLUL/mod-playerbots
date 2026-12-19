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
(r18) stays waived. Round 33's build is untested: the newest results are
`00b1d1cb9`'s (round 32's build).

**Fight model** (builds `71cd04ca2` to `00b1d1cb9`):

- His intro ends at E (465.07, -2123.47), about (178.2°, 38.6); at the
  engage he swings at his first victim (top threat) at once if in reach
  (none dies before 0:23 with r31's engage seat).
- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (140°, 30)
  19 yd from him. Squares: healers at (181.5°, 34.9), 23.4 yd from AT, 15.4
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
  the winter.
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

**Compositions on `00b1d1cb9`** (10 pulls each, all wipes, 0 clean; furthest
phase, then the median of each pull's lowest point; best 38-39% at 25n,
69-70% at 25h):

| | 25n | 25h |
|---|---|---|
| A | phase three 2, second winter 3, phase two 5; 48% | phase two 1, first winter 3, phase one 6; 73% |
| B | phase three 1, second winter 3, phase two 6; 45% | first winter 3, phase one 7; 72% |
| C | phase three 3, second winter 2, phase two 5; 44% | phase two 1, first winter 4, phase one 5; 71% |

25n deaths: his melee 200, Raging Spirit melee 171, Soul Shriek 165, Infest
147, killed by him 70, Remorseless Winter 57, Defile 55, Soul Reaper 17,
Shockwave 14; median 32 deaths, 10:26. 25h: Shambling melee 265 (8.8 a
pull), Shockwave 175, his melee 112, Remorseless Winter 104, Infest 63,
Raging Spirit melee 60, ghoul melee 53; median 32 deaths, 4:08. No death
before 0:27.

**Open failures**, ranked by pulls missed on `00b1d1cb9` (25n + 25h):

1. `308 plague` 44 (16, 28): 25h `stranded` by traps; at 25n melee DPS on
   the adds' sides until the emergency cure jumps it onto one; the squares
   stay (322).
2. `233c shriek` 30 (29, 1); 25n Raging Spirit melee 171 and Soul Shriek
   165 (r33 pick 2).
3. `add tank` 25 (3, 22): 25h Shambling melee 265 and Shockwave 175, mostly
   loose Shamblings off the free tank (r33 pick 1).
4. `valkyr drag` 24 (25n); `233a frenzy` 23 (25h); `healer split` 21 (16,
   5); `233b burst` 20 (13, 7); `229 squares` 20 (25h); `enrage` 18 (25h);
   `nitro` 15 (10, 5); `valkyr split` 15 and `valkyr drops` 14 (25n).
5. 25n `232 spurs` 12, `edge walk` 9, `reaper cover`, `edge casters`,
   `push` 8; `winter adds` 8 of 12 (25h); `reaper swap` 5 (25n).

**Fixes in place:**

- r1-r2: no non-tank on-attacker DoTs, healer target pickers or phase one
  Army; Shamblings taunted first, in the emerge's last 1.5 s.
- r3-r4: a per-Shambling brake; melee out of its 2 yd boundary.
- r5-r6: winter healers first in the tank cluster; DPS take a spirit only
  once settled 3 s. Work.
- r8-r9 (47): Misdirection and Tricks on the holder; Infest shields. Work.
- guide (62), r10: stuns and Tranquilize on Enrage, reaper swap, a raid
  cooldown per Infest, Val'kyr split and push, phase three, soulstones,
  nitro, valkyr drag, edge casters.
- r11: AoE taunts never with him in reach; holder AoE held near Shamblings.
- r12-r17 (146, 159, 173, 174, 190, 192): Defile pre-spread, instant stuns
  on Enrage, the free tank's reach and trap re-latch, tank forms, trap
  walks, externals held for Soul Reaper, melee out of held cones. Hold.
- r18 (200): the cover hunter. r19 (218): the fetch of a far Shambling.
- animated (226-233), r20: cures held all fight, the pile on the free
  tank's adds, plague nitro. Work.
- r24 (279): the fetch from AT's side holds at 25h.
- r26 (289, 226): the stand walk re-aims mid-walk, works; the pile spot
  clear of members, partial.
- r27 (192): the melee cone check to 22 yd, the boundary sweep round the
  bot, trap dodges off Shambling cones. Work.
- r28 on `3f864d085`: phase two tank healers hold the stack walk to heal;
  partial.
- r30 on `69c58383e` (decisions 307-315): 25h Shambling melee 13.4 to 6.1
  a pull; plague, first victims, buttons missed. Partial.
- r31 on `56e84e0b1`: the engage seat works; the reaper reach holds (no
  taker past 30 yd); square 1's move: free tank hits on it 57 to 26.
- r32 on `00b1d1cb9` (321, 319): the shard facing works for held adds (the
  free tank's own hits past its victim 75 to 23 at 25h, 17 to 2 at 25n);
  25h Shockwave and Shambling melee deaths still rose (loose adds); the
  swap taunt over the Defile run holds (no miss on a run), 3 new misses
  from silenced or idle paladins. Partial.
- r33: decision 323 (DPS on him, the plague kills the Shamblings, no focus
  or hold) and 324 (the leftover spirit beside him). Untested.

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
Every mechanic is polished until bots do it in every pull.

**Open questions:** none (the video study's Q1-Q3: 322 a, 323 b, 324 b).

**Watch next:** round 33's list.

## Round 33 (build `00b1d1cb9`'s results, decisions 322-324)

**Read:** round 32's first reports `w191-the-lich-king-25n-job1.md` and
`w191-the-lich-king-25h-job2.md` (30 pulls each, report HEAD `52df0527b`).
Scratch on the 60 traces: `--guide` and `--phases` per pull; the free
tank's Shockwave casts by turn off the shard line, hits by the victim's
duty, its stand moves; each reaper swap miss with the taker's casts, auras
and distance.

**Deaths:** State's table and lists.

**Stop rules:** 192 and 287 waive stuck for `add tank` and `winter adds`;
the set is the user's (322-324).

**Verdicts on r32 (`00b1d1cb9`):**

- Decision 321, the shard facing: 25h free tank casts 247, past 45° off
  the shard line 22 (at most 20: missed; 51), past 90° 16 (at most 5:
  missed; 18); its own hits past its victim 23 (at most 40: met; 75), 25n
  2 (at most 5: met; 17), every 25n cast within 45°. 25h Shockwave deaths
  175 (under 120: missed; 164), Shambling melee 265 (under 200: missed;
  235). The hits came from adds off the free tank: non-tank victims' casts
  55 hit 93, the holder's 14 hit 25; of the 175 Shockwave deaths 157 stood
  within 45° of the add's front, only 43 of those adds on a tank.
- Decision 319, the swap taunt over the Defile run: 25n `reaper swap` 5 (at
  most 2: missed; 3), none on a Defile run in taunt range (met). iccn24
  5:47.5, iccn19 5:47.8, iccn28 5:42.8: a paladin free tank holding a phase
  two leftover spirit 12.7-27.8 yd from him elected the `reaper` taunt and
  cast no Hand of Reckoning in 3 s, nor any taunt in the 10 s before;
  iccn28's carried Soul Shriek's silence (73800) from 5:41.9, iccn19's
  ended 5:46.6, iccn24 none (cause unchecked). iccn14 6:21.8 Taunt at 1.2
  yd and iccn7 11:00.5 Hand of Reckoning at 3.6 yd cast without taking
  (inference: resisted).
- The engage seat: no death before 0:27 (before 0:05: met).
- Back-outs kept: 25h free tank stand moves 995 (line 1430), refused 27
  (52); casts past 45° 22 (25); 25n refused 0 (10).

**Picked** (every difficulty, the user's 323 and 324):

1. Decision 323: focus and the 72% hold removed (`UpdateFocus`,
   `FocusShambling`, `PushOutrunsShambling`, `lk.focus`, the focus walk
   `PickFocus`); phase one DPS take him, heroic melee a Frenzied Shambling
   (`PhaseOnePick`, `Jobs/LichKingTargets.cpp`). The Shambling add brake
   now runs in every phase (`UpdateBrake`, `Jobs/LichKingTanks.cpp`); in
   phases two and three DPS take the lowest living Shambling before spirits
   (`leftover`, `LatePhasePick`), ranged within 30 yd. Reader: `--focus`
   becomes `--leftovers` (each first-winter Shambling's snapshots on a tank
   and on anyone else, alive into phase two); `winter adds` now passes with
   leftovers only on a tank and none into phase two; `226 dps` becomes `323
   dps` over every phase one DPS cast (90% on him); `277 focus` removed.
   Tests: 162 pass.
2. Decision 324: the leftover spot (`LeftoverSpot`, `LeftoverFace`,
   `Jobs/LichKingStack.cpp`): B 5 yd beside him at frame ±90° (90° first,
   a fouled B takes the other); the tank 2.5 yd past the in-combat spirits
   within 8 yd of B, on the line from the stack centre through their
   centroid, so Soul Shriek at the tank points off the stack and the
   holder; a fouled spot slides up to 4 yd. Replaces 16 yd north (min 12,
   slide 8, turns 0/±90°).

**Not picked:** `308 plague` (322 keeps the squares); `233a frenzy`;
`valkyr drag` and split; the reaper silence (one of three; a Righteous
Defense fallback for later); 25h loose Shamblings' cones (323 changes how
many live).

**Retunes and back-outs:**

- Decision 323, per difficulty: back out at 25n if phase two is reached in
  under 28 of 30 (30) or the median low worsens past 50% (44-48%); at 25h
  if the first winter comes in under 9 of 30 (12) or Shambling melee plus
  Shockwave deaths pass 480 (440).
- The leftover spot (B 5 yd, face 2.5 yd, held 8 yd, slide 4 yd): back
  toward 16 yd north if 25n phase two Soul Shriek deaths (`--shriek`
  `two`) pass 36 or `233c shriek` misses pass 29. It acts in phase two
  only: on `00b1d1cb9` Raging Spirits killed 91 of their 338 there, and
  `--shriek` counts 87 first winter, 36 phase two, 25 second winter.

**Next window must show:** 25h `323 dps` passing in 25 of 30, the first
winter in 12 or more (12), Shambling melee under 265, Shockwave deaths
under 175, `winter adds` misses at most 4 (8 of 12); 25n phase two in 30,
the median low 48% or better, `233c shriek` under 29, phase two Soul
Shriek deaths under 36, `reaper swap` at most 2 (5).

**Review fixes:** a spirit within 8 yd of B on its stack side no longer
counts toward the leftover tank point (reasoned: one taunted in the stack
would pin the tank 2.5 yd past it, inside the stack or by the holder, the
spirit in melee reach never moving); in the winters a DPS bot braked on a
leftover Shambling skips it, melee on the held one waiting
(`spiritbrake`), since the add brake now runs there.

**Navprobe** (phase two frame 0, both moving with the spirits and the drag
frame): leftover B west (90°, 5) = (503.63, -2119.66), its empty-spot tank
point (505.40, -2117.89); B east (-90°, 5) = (503.63, -2129.66), tank point
(505.40, -2131.43); each 7 yd from C, 9.6 from the stack centre.

**For later:** `308 plague` stranded and crowded carriers; Frenzy buttons
and stun holds; a Righteous Defense on the holder after a resisted or
silenced reaper taunt; 25n takers dying in his haste; a walk round a trap
for square stands; the second winter's falls.

**Questions:** none.

Shared code: none.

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

**Stuck rule** waived for `add tank` and `enrage` (plan decision 192, in
decision 177's form): rounds go on while each round's fix holds for its own
cause, and stop once one fails. `add tank` picked in r13-r15, r17, r19 and
r20, `enrage` in r18. Counting: `226 plague` picked in r20 and r22, `winter
adds` in r21 and r22.

**Fight model** (builds `71cd04ca2` to `7f46b4b07`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (140°, 30)
  19 yd from him, ranged and healers on four squares at 195-230°, 18.5-35.5
  yd, 27-41 yd from AT; S2 and S3 (the ranged groups) sit 41.4 and 39.2 yd
  from AT, past every caster's 30 yd. Ghouls spawn beside him at 10 s then
  every 30 s; Shamblings in front of him, 1-30 yd out, summoned at about
  0:16, 1:16, 2:16, 3:16 (within 1 s), out 5 s later, a median 28 yd from
  AT, 44-57 yd at 25h once traps move him. Each is in zone combat from its
  spawn, passive 5 s, then attacks its top threat, else a random non-tank.
- His 70% phase change waits while he casts (the 1 s Shambling summon, the
  ghoul channel): a crossing during a summon brings the new Shambling into
  the winter.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. 75%
  comes at about 1:40 at 25n, 2:00-2:45 at 25h. Under the hold he drains
  0.01-0.06% a second at 25n, 0.002-0.014 at 25h (DoTs, Mirror Image, Risen
  Ghoul; Mirror Image has no CharmInfo, so no brake stops it).
- Necrotic Plague: 15 s, a tick every 5 s (100k at 25n, 150k at 25h per
  stack), the first 5 s after landing. A dispel jumps it with its stacks,
  expiry or death adds one; it jumps to the nearest unit within 10 yd,
  player, ghoul or Shambling. A carrier lands before the state tick lists it.
  Each removal gives him a Plague Siphon stack (+2% physical).
- A Shambling's swing on a non-tank is 30-78k (73.8k enraged on the free
  tank). Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits a 104° cone (90° at 10n) out to about 20 yd
  plus anyone within 2 yd of its centre. A victim change mid-cast turns the
  cone. The free tank's death turns its Shambling onto the holder within
  0.1 s. A stun cancels its 1 s Enrage cast.
- Tranquilizing Shot (19801): 35 yd, 8 s cooldown, flies at 40 yd/s; the
  core refuses it within the target's melee range.
- Shadow Traps (25h): arm after 5 s, trigger at 3 yd, knock back everyone
  within 10 yd, last 60 s or until triggered, one every 15.5 s; they land
  near AT, the free tank's reach spot and L1, and between the squares and
  the pile. Anyone within 10.5 yd dodges.
- Infest lands at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one, 14.0k
  a member at 25h; its ticks kill cloth in about 5 s unless healed past 90%.
- At 25n each winter a Raging Spirit (2.66M) spawns every 20 s; DPS wait until
  it has stood 3 s at a tank. Soul Shriek turns on the raid wherever a spirit
  tank walks through its spirit, and on phase two's walk in.
- Defile: 38 s after each Quake, then every 32.5 s; a Val'kyr wave (20 s
  after the first Quake, then every 45 s) within 5 s of it moves one of them.
- Externals: the first Soul Reaper comes about 100 s after the first winter
  starts; Guardian Spirit and Pain Suppression have 3 min cooldowns.
- The second winter: the ring is down until its cast; bots wait on the spurs
  at 46 yd.

**Compositions on `7f46b4b07`** (10 pulls each, all wipes, 0 clean; furthest
phase, then best and median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase three 2, second winter 1, phase two 5, first winter 1, phase one 1; 39%, 68% | phase two 1, first winter 2, phase one 7; 69%, 70% |
| B | phase two 9, phase one 1; 42%, 69% | phase two 2, phase one 8; 69%, 72% |
| C | phase two 10; 50%, 68% | phase two 1, phase one 9; 70%, 74% |

25n deaths: his melee 243, Raging Spirit melee 178, Soul Shriek 152,
Shockwave 104, Infest 83; median wipe 5:36. 25h: Shambling melee 281,
Shockwave 264, his melee 141, ghoul melee 75, Infest 69; median 3:55.

**Open failures**, ranked by pulls missed on `7f46b4b07` (25n + 25h):

1. `226 plague` 44 (25n 7/5/6, 25h 9/9/8): the first two onto a member in
   12 of 60 at 25n, 30 of 60 at 25h; r22 isolates carriers with no walk.
2. `add tank` 43 (25n 4/6/5, 25h 10/8/10): at 25h the free tank dies under
   two or more Shamblings in 19 of 30 (9 before focus); at 25n the first
   Shambling's Shockwave into the melee as the free tank fetches it off him
   (iccn4, 14, 19; question 3).
3. `233c shriek` 28 (25n 8/7/10); `229 squares` 24 at 25h (9/8/7).
4. `healer split` 21; `enrage` 19 (25h 5/8/5, mostly after the hunters
   died); `233a frenzy` 19 at 25h; `233b burst` 17; `valkyr drag` 16;
   `valkyr split` and `drops` 12 each; `holder adds` 11; `nitro` 11.
5. `winter adds` 8 (25n 3/2/0, 25h 2/0/1): r22's hold lead and 72%.
6. `reaper cover` 9, `227 p2 shield` 8, `231 inferno` 6, `ghouls` 6,
   `253 focus` 3 (25h; never on in 6 25h pulls).
7. No guide line: his melee 243 and Raging Spirit melee 178 at 25n; ghoul
   melee 75 at 25h.

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first.
- r2: the emerge taunt in the last 1.5 s; ghouls spared the taunt 55.5-63 s
  after the last Shambling.
- r3: a per-Shambling brake. r4: melee out of its 2 yd boundary.
- r5, r6: winter healers first in the tank cluster; DPS brake on held spirits
  and take one only once settled 3 s. Works.
- r7 (decision 33): phase two's leftover spirit 16 yd north of the free
  tank's spot. Partial in B.
- r8: class Misdirection and Tricks only on the holder. r9 (decision 47):
  phase one shields before each Infest. Work.
- guide (decision 62): Enrage stuns and Tranquilize, reaper swap and
  external, a raid cooldown per Infest, a non-paladin holder, the Val'kyr
  split and 41% push, phase three 32 yd out, lust again in phase three.
- r10 (decisions 86-97, 114, 123): soulstones, nitro, valkyr drag, edge
  casters.
- r11: AoE taunts never with him in reach; the holder's area damage held near
  a Shambling it may pull; braked pets moved off. Works.
- r12: Defile pre-spread (decision 146); only instant stuns on an Enrage cast.
- r13, r14: the free tank's reach and trap re-latch; tank forms from the
  intro.
- r15-r17 (decisions 159, 173, 174, 190, 192): trap walks, Defile spread,
  externals held for Soul Reaper, melee out of held Shamblings' cones. Hold.
- r18 (decision 200): the cover hunter. Holds.
- r19 (decision 218): the free tank fetches a far Shambling; wider boundary
  rings, the holder's buttons from 70%, Beacon and paladin heals, Anti-Magic
  Shell and Shadow Ward on Infest.
- animated (decisions 226-233) on `bb27ea40b`: 25h first winter in 13 (0
  before); `229 squares` PASS at 25n; `228 redirects` mostly PASS.
- r20 on `fffd5c2d1`: disease cures held all fight, the pile on the free
  tank's adds, plague nitro against the next tick, no fetch off a held
  Shambling. Works.
- r21 on `7f46b4b07`: decision 253 (focus from 75%, the hold from 71%, the
  ranged focus walk, kept by 272); warlock bots learn Inferno. Works:
  `winter adds` 47 to 8, `231 inferno` 28 to 6, `253 focus` misses 3.
- r22: the hold from 72% and also 15 s before a due Shambling; the holder
  unbraked under the hold; a pile plague carrier with no walk isolates
  (`stranded`). Verdict pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2, reasoned): the 3 s aura fades first,
  and a taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): spells in flight, procs and
  DoTs carry a braked DPS past 130% by the taunt aura's end.
- Dragging him out at 70% (r10's check): about 1.6 s more walk-back damage
  for about 2.6 s of melee chase, and him out of the ranged's 30 yd reach.
- Focus from 80% at 25h (r22, reasoned): saves the free tank in about 2 of
  the 9 early deaths; killing the first Shambling before the second needs
  about 88% (question 1).

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), loop order, two tanks only (7), druids Innervate healers (8),
phase two's leftover spirits 12+ yd north of the spare tank's spot (33),
Infest shields (47), five healers at 25 (61), the video guides (62), every
difficulty and size unless heroic only (30); 86, 87, 88, 92, 95, 96, 97, 114,
123, 146, 159, 173, 174, 190; kept as they are: 90, 94; the stuck rule waived
for `add tank` and `enrage`, melee out of a held Shambling's cone (192); the
cover hunter (200); the fetch outward from C (218); r19's polish. The
animated guide (225): the first two phase one plagues on the add pile, later
ones away from everyone (226, replacing 11, 91, 206); 227; 228; the trap
squares and AT along the ring (229); 230; Inferno as backup Val'kyr stun in
waves 1-3 (231); 232; 233; 33, 47, 146, 200 and 218 lane may tune (234).
Focus (253): from 75% while a Shambling lives DPS switch to it, nobody takes
him under 71% until it dies, both lane may tune; replaces 226's DPS on him.
The ranged focus walk kept (272). Every mechanic is polished until bots do
it in every pull, not some.

**Open questions** (recommendation after each):

1. At 25H, switch DPS to a held Shambling from the pull, not from 75%? The
   free tank died under two or more Shamblings in 19 of 30 25H pulls, 9
   before 75% (reached at 2:00-2:45; the second Shambling is out at 1:21),
   e.g. icch9 at 2:00 to a 73.8k enraged hit. Recommended: yes at 25H (the
   72% hold stays), 25N keeps 75%, where phase one holds.
2. Should a pile plague whose carrier can't reach the pile before the first
   tick isolate too? Squares are 27-41 yd from AT against about 4 s to the
   tick; about 20 walkers on `7f46b4b07` were cured short of it and the jump
   took a melee, tank or healer. Recommended: yes, isolate any carrier over
   20 yd from the pile, so at 25H only plagues near the pile and the free
   tank's own grow there; the other way is moving AT or the squares over
   5 yd.
3. Change the fetch (218) when the Shambling stands by him? The free tank
   goes 2.5 yd past it outward from C, which there points its cone through
   the melee behind him: 25n's first Shambling killed 7-10 at 0:36 in
   iccn4, 14 and 19. Recommended: within 10 yd of him, the free tank stands
   on its AT side, so the cone points toward AT.

**Watch next** (the window after r22): see round 22.

## Round 22 (build `7f46b4b07`)

**Read:** the window reports for `7f46b4b07` (25n job 5, 25h job 6, 30
pulls each); `--guide` on all 60, `--adds` at 25h; scratch scripts: focus
and hold spans against his health and the Shambling summons, drain sources
under the hold, plague carriers' walks and landings, free tank deaths by
Shamblings on it, Shockwave hits by victim stand, his melee on non-tanks
under the hold. Plan decisions 218, 226, 253, 272. The core's 70% phase
change (`HasUnitState(UNIT_STATE_CASTING)` guard).

**Deaths:** 25n his melee 243, Raging Spirit melee 178, Soul Shriek 152,
Shockwave 104, Infest 83; 25h Shambling melee 281, Shockwave 264, his melee
141, ghoul melee 75, Infest 69.

**Verdict on r21:** 25n `winter adds` 10/10/10 to 3/2/0, 25h 9/4/4 to
2/0/1 (targets under 15 and 9 met); `253 focus` misses 3 (25h);
`231 inferno` 27 to 6 at 25n; `229 squares` still PASS at 25n, so the walk
stays (272 keeps it anyway). Phase one Infest deaths did not double (79 to
83), so 75% stays. The 71% back-out fired: he crossed 70% under the hold
with a Shambling alive (iccn13 71.0% to 70% in 19 s, icch16 70.6% to 70%
in 45 s). The holder's brake back-out fired too: his melee on a non-tank
under the hold with the holder alive in 5 pulls (9 counting a dead
holder). 25h first winter 19 to 6: one build, no regression call.

**Picked:** `winter adds` (8), `226 plague` (44), and the holder's brake.

**Root causes:**

1. Six of eight winter adds (iccn11, 19, 23, 28, icch6, 7): the last
   Shambling died, `lk.focus` dropped to `0`, DPS took him to 70.1-70.8%,
   and the next summon came while he was within 1% of 70. His phase change
   waits out the cast, so the new Shambling came along (icch7: summoned
   3:16.845, phase 3:16.851). The other two drained under the hold.
2. 22 of the 42 first-two plague misses, all at 25h: `PlagueWalkSpot`
   found no spot (every line from the square to the pile, 24-43 yd off,
   passes within 10.5 yd of a trap), so the carrier noted `walk` with no
   add, stood still and was emergency cured 4.2-4.7 s after landing; the
   jump took a neighbour. About 20 more walked and were cured short of the
   pile (question 2).

**Fixes:**

- `UpdateFocus` (`Jobs/LichKingTanks.cpp`) takes `now`; `FOCUS_HOLD_PCT`
  72; `ShamblingSoon` holds (`2`) under 72% with no Shambling alive from
  `FOCUS_LEAD_MS` (15 s) before the next summon (`shamblingMs` + 60 s) to
  3 s late.
- `UpdateBrake`: the hold no longer brakes the holder.
- `UpdatePlague` (`Jobs/LichKingPlague.cpp`): a pile-bound carrier whose
  `PlagueWalkSpot` fails, and that isn't `delivered`, latches
  `plagueNoPile` (`State/LichKingState.h`) until the plague ends and
  isolates; `PileBound` is false for it, so its curer dispels on
  `isolated`. `lk.plague` notes it `stranded`.
- Reader: `--focus` (each focus span with his health at both ends, the
  Shamblings alive at its start, those alive into the first winter with
  their first sighting); `226 plague` also counts the first two landing on
  a member; tests.

**Retunes and back-outs:** 72% (back-out of 71%): back to 71% if 25n
phase two falls under 24 of 30 (27) with `winter adds` not under 5. The
15 s lead: cut to 8 s if 25n Infest deaths pass 125 (83). The holder
unbraked: brake him again if he crosses 70% under a hold with a Shambling
alive in over 2 pulls per difficulty.
`stranded`: drop it if 25h first-two plagues onto an add fall under 25 of
60 (30).

**Next window should show:** `winter adds` under 3 of 30 at 25n (5) and
under 2 at 25h (3); `--focus` holds starting with no Shambling up before
summons and no Shambling first seen with him under 71% outside a hold;
`253 focus` misses 3 or fewer; 25h first-two plagues onto a member under
15 of 60 (30), `stranded` carriers at 25h; his melee on a non-tank under
the hold with the holder alive in 3 pulls or fewer. No worse: 25n phase two
in 27, 25h first winter in 6, median lows 68% and 72%.

**Question:** State, open questions 1-3.

Shared code: none.

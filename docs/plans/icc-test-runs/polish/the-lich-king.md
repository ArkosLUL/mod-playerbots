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
r20, `enrage` in r18.

**Fight model** (builds `71cd04ca2` to `bb27ea40b`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (140°, 30)
  19 yd from him, ranged and healers on four squares at 195-230°, 18.5-35.5
  yd. Ghouls spawn beside him (155-205°, 20-24 yd) at 10 s then every 30 s;
  Shamblings spawn in front of him (median 1.2° off his facing), 1-30 yd out,
  at about 0:16, then every 60.4-61.1 s: a median 28 yd from AT (63
  of 160 over 30 yd on `bb27ea40b`), 44-57 yd at 25h once traps move him.
  Each is in zone combat from its spawn, passive 5 s, then attacks its top
  threat, else a random non-tank. A ghoul wave emerges about 5 s before each
  Shambling.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. With
  DPS on him (226) he reaches 70% at about 2:05 at 25n, the second Shambling
  (out at about 1:21) still alive in 29 of 30. Each plague removal gives him
  a Plague Siphon stack (+2% physical); 7-81 at 25h on `50b75b0cb`.
- Necrotic Plague: 15 s, a tick every 5 s (100k at 25n, 150k at 25h per
  stack), the first 5 s after landing. A dispel jumps it with its stacks,
  expiry or death adds one; it jumps to the nearest unit within 10 yd,
  player, ghoul or Shambling. On the pile it cycles Shambling to free tank
  and back, a stack per 15 s. A carrier lands before the state tick lists it
  (r20).
- A Shambling's swing on a non-tank is 30-78k. Its Shockwave (every 20-25 s,
  1.25 s cast) goes at its victim from wherever it stands and hits a 104°
  cone (90° at 10n) out to about 20 yd plus anyone within 2 yd of its
  centre; hits land within 52° of its snapshot facing. A victim change
  mid-cast turns the cone. No slow lands on it; one stunned on its walk in
  fires at the free tank from 8-30 yd across whoever stands between (r19).
  A held one fires across the raid once the free tank walks off it to reach
  or fetch the next (r20). A Shadow Trap by L1 left melee no clear 4 yd
  boundary spot (r19). A stun cancels its 1 s Enrage cast; a completed cast
  first shows gone in the snapshots at 1,014 ms or later. Holy Wrath travels
  20 yd/s. The free tank's death turns its Shambling onto the holder within
  0.1 s.
- Tranquilizing Shot (19801): 35 yd, 8 s cooldown, flies at 40 yd/s; the
  core refuses it (TOO_CLOSE) within the target's melee range.
- Shadow Traps (25h) land within 2-6 yd of AT or the free tank's reach spot
  in about one pull in four, and at L1. Anyone within 10.5 yd dodges.
- Infest lands at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one, 14.0k
  a member at 25h (a non-tank has 26-34k); its ticks kill cloth in about 5 s
  unless healed past 90%.
- At 25n each winter a Raging Spirit (2.66M) spawns every 20 s; DPS wait until
  it has stood 3 s at a tank (r6). Soul Shriek turns on the raid wherever a
  spirit tank walks through its spirit, and on phase two's walk in from the
  Quake hold, where the free tank's leftover spirit follows it (r16).
- Defile: 38 s after each Quake, then every 32.5 s; a Val'kyr wave (20 s
  after the first Quake, then every 45 s) within 5 s of it moves one of them
  5 s past the other. Heroic Harvest Souls cancels it; the return recasts it.
- Externals: the first Soul Reaper comes about 100 s after the first winter
  starts; Guardian Spirit and Pain Suppression have 3 min cooldowns.
- The second winter: the ring is down until its cast; the 42 yd hold died to
  Remorseless Winter (108 at 25n on `f1cd37a61`), 46 yd on the spurs since
  round animated. Reached in 1 of 60 pulls on `72e8bfe59`, none on
  `bb27ea40b`.

**Compositions on `bb27ea40b`** (10 pulls each, all wipes, 0 clean; furthest
phase, then best and median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase two 8, first winter 2; 68%, 69% | first winter 5, phase one 5; 69%, 72% |
| B | phase two 8, first winter 2; 68%, 69% | first winter 4, phase one 6; 69%, 72% |
| C | phase two 5, first winter 4, phase one 1; 45%, 69% | first winter 4, phase one 6; 69%, 71% |

25n deaths: Shockwave 304, Raging Spirit melee 217, Soul Shriek 125,
Shambling melee 90, his melee 88, Infest 39, Ice Burst 27; median wipe 3:27.
25h: Shambling melee 282, Shockwave 274, Remorseless Winter 96, ghoul melee
86, his melee 83, Raging Spirit melee 41, Pain and Suffering 40; median 3:14.

**Open failures**, ranked by pulls missed on `bb27ea40b` (25n + 25h; `226
dps`, 60, was a reader miscount fixed in r20):

1. `add tank` 57 (25n A 9, B 9, C 9; 25h 30): Shockwave from a held
   Shambling while the free tank walks off to fetch the next (r20); `addtank
   face` hits at 25n (46, not root-caused); loose Shamblings on the 25h
   squares (71 hits past the victim).
2. `226 plague` 54 (25n A 7, B 8, C 9; 25h 30): first two cured on landing
   or as late emergencies; r20.
3. `winter adds` 42 (25n A 10, B 10, C 9; 25h A 5, B 4, C 4): DPS on him
   (226); open question 1.
4. `enrage` 35 (25n A 3, B 3, C 6; 25h A 7, B 8, C 8): not root-caused
   since r18.
5. `229 squares` 20 at 25h (A 7, B 8, C 5), not root-caused; `healer split`
   15 (8 and 7).
6. `233c shriek` 16 at 25n (A 7, B 7, C 2); `233a frenzy` 11 at 25h (Frenzy
   on a tank with its buttons down, or on a stunned Shambling, which
   `FrenzyOn` skips); `233b burst` 11 at 25n; `ghouls` 11 at 25h; `231
   inferno` 12 (no stones before `4c188fed2`).
7. `holder adds` 8, `227 p2 shield` 7, `228 redirects` 7; at 25n `valkyr
   split`, `drops`, `drag` and `reaper cover` 3 each, `reaper swap` 2.
8. No guide line: 25n Raging Spirit melee 217, Soul Shriek 125; his melee at
   both; 25h Remorseless Winter 96.

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first.
- r2: the emerge taunt in the last 1.5 s; ghouls spared the taunt 55.5-63 s
  after the last Shambling.
- r3: a per-Shambling brake. r4: melee out of its 2 yd boundary. (r3's kill
  of each held Shambling and the 72% line, and r13's line wait, gave way to
  round animated.)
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
  a Shambling it may pull; braked pets moved off; raid healers yield to group
  heals. Works.
- r12: Defile pre-spread (decision 146); only instant stuns on an Enrage cast.
- r13: the free tank's reach, tank forms from the intro. r14: a trap-fouled
  free tank re-latches within 27 yd of its reach Shambling.
- r15 (decisions 159, 173, 174): trap walks, Defile spread and 174 work;
  159 partial. r16 (decision 190): holds.
- r17 (decision 192): melee out of held Shamblings' cones, the free tank's
  dodge outward. Holds.
- r18 (decision 200): the cover hunter; Tranquilize skips a hunter too close
  and keeps a call 1.5 s past the shot. Holds on `72e8bfe59`.
- r19 (decision 218 and the agreed polish): the free tank fetches a
  Shambling over 8 yd off (its walk drags a held one's cone: narrowed in
  r20); the boundary step's wider rings, the holder's buttons from 70%,
  Beacon and paladin heals, Anti-Magic Shell and Shadow Ward on Infest: not
  judged.
- animated (decisions 226-233) on `bb27ea40b`, against `50b75b0cb`: 25h
  first winter in 13 (0 before), 25n phase two in 21 (28); `226 dps` PASS
  once read right; `229 squares` PASS at 25n (30), 25h 10 of 30; `228
  redirects` 28 of 29 at 25n, 7 of 13 at 25h; `227 p2 shield` 8 of 15;
  `226 plague`, `233a frenzy`, `233b burst`, `233c shriek` fail; `231
  inferno` untested (no stones); 232, 233d, 233e not reached.
- r20: class disease cures held all fight, plague nitro against the next
  tick, the pile is the adds on the free tank or stand-in, no fetch while the
  free tank holds another Shambling within 8 yd. Verdict pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2, reasoned): the 3 s aura fades first,
  and a taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): spells in flight, procs and
  DoTs carry a braked DPS past 130% by the taunt aura's end.
- Dragging him out at 70% (r10's check): about 1.6 s more walk-back damage
  for about 2.6 s of melee chase, and him out of the ranged's 30 yd reach.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), loop order, two tanks only (7), druids Innervate healers (8),
phase two's leftover spirits 12+ yd north of the spare tank's spot (33),
Infest shields (47), five healers at 25 (61), the video guides (62), every
difficulty and size unless heroic only (30); 86, 87, 88, 92, 95, 96, 97, 114,
123; the Defile pre-spread (146); the new holder's spirits at the leftover
spot (159); chasers in reach prespread (173); Pain Suppression and Guardian
Spirit held for Soul Reaper from the first winter (174, 190); kept as they
are: 90 (no Anesthetic Poison), 94 (Vile Spirits extras wait); the stuck rule
waived for `add tank` and `enrage`, melee out of a held Shambling's cone and
the free tank's dodge outward (192); the cover hunter (200); the free tank
fetches a Shambling over 8 yd off (218); r19's polish: the holder's
defensives from about 70%, externals on it under about 60%, Beacon kept on
the holder with paladin heals on the free tank and Infested members,
Anti-Magic Shell and Shadow Ward on Infest. The animated guide (225): the
first two phase one plagues on the add pile, later ones away from everyone,
DPS on him (226, replacing 11, 91, 206); shields before phase two Infests
(227); winter redirects onto spirit tanks (228); the trap squares and AT
along the ring (229, replacing 119); spots navprobed once navprobe reads
gameobject floors (230); Inferno as backup Val'kyr stun in waves 1-3 (231,
replacing 93); the second winter now (232); Frenzy buttons, the sphere step
(10 yd, lane may tune), the cone-safe walk into phase two, shields before and
a raid cooldown on each heroic Harvest Souls (233); 33, 47, 146, 200 and 218
lane may tune (234). Every mechanic is polished until bots do it in every
pull, not some.

**Open questions** (recommendation after each):

1. Should DPS leave him for a living Shambling before the first winter (a
   change to 226)? Recommended: yes. From 75%, while a Shambling lives, DPS
   switch to it, and nobody takes him under 71% until it dies (both numbers
   lane may tune). Why: with every DPS on him, he reaches 70% at about 2:05
   at 25n, and the Shambling that came out at about 1:21 is still alive in 29
   of 30 pulls (13 of 13 at 25h). In the winter it follows the free tank to
   the spirit stands, and its Shockwave hits the melee there and the ranged
   and healers on the winter slots behind them: 126 hits past its target at
   25n, 103 of those members died. Keeping 226 as it is keeps these deaths; a
   cone step can move melee, not the ranged and healers on their slots.

**Watch next** (the window after r20): see round 20.

## Round 20 (build `bb27ea40b`)

**Read:** the window reports for `bb27ea40b` (25n job 1, 25h job 2, 30 pulls
each, traces `631_1` to `631_30` and `631_31` to `631_60`), `--guide` on all
60; one-off scratch scripts: Shockwave hits past the victim by phase, victim
duty and stand; the fate of phase one's first two plagues; the plague chain
and carriers' walks; Shamblings' spawn distance from AT. Plan decisions 218
and 225-251; the core's plague scripts. Warlocks had no Infernal Stones, so
no Inferno was cast.

**Deaths:** 25n Shockwave 304 (26 pulls, first at a median 1:25), Raging
Spirit melee 217, Soul Shriek 125, Shambling melee 90, his melee 88; 25h
Shambling melee 282 (30), Shockwave 274 (30, first 1:49), Remorseless
Winter 96, ghouls 86, his melee 83. Shockwave hits past the victim (died
within 1 s): 25n phase one 172 (143), first winter 126 (103), phase two 36
(36); 25h phase one 222 (209), first winter 27 (27).

**Verdict on round animated** (per mechanic and composition, State): its
phase one let 25h reach the first winter (13 of 30; median lowest 72%, 80%
on `72e8bfe59`) but raised 25n Shockwave deaths to 304 (44 there);
25n reached phase two in 21 against 28 on `50b75b0cb`.

**Picked:** `add tank` (57 pulls) and `226 plague` (54); `226 dps` (60) is a
reader fix.

**Root causes:**

1. The free tank's fetch drags a held Shambling's cone. Shockwave on the free
   tank on its `addtank fetch` walk over 8 yd off: 25n 22 casts hit 94 past
   it, 78 died, in 16 pulls; 25h 29, 54, 47 in 15. Mostly the first
   Shambling, held at AT for 10 s, firing at 1:20-1:28 as the second
   emerges and the free tank walks off to it: `FetchShambling`
   (`Jobs/LichKingStands.cpp`) ignored another one held within 8 yd.
2. Fresh plagues cured on landing: of phase one's first two (60 per
   difficulty), a class cure without an `lk.cure` note removed 14 at 25n and
   13 at 25h within 1 s. `IccLichKingCureHoldMultiplier`
   (`Classes/LichKingMultipliers.cpp`) held class cures only while
   `IsLkCureHeld` found a carrier, listed at the next state tick.
3. Late emergencies: 22 of 60 at 25h (9 at 25n) cured as `emergency`, 23
   and 36 `delivered`. The walk went to the nearest add, often a loose ghoul
   among the squares (`PlagueWalkSpot`, `NearestJumpUnit` in
   `Jobs/LichKingPlague.cpp`), and `IsLkPlagueRunTight`
   (`Jobs/LichKingWalks.cpp`) timed it against the plague's 15 s, so nitro
   never fired.
4. Reader: `226 dps` counted triggered casts (Death and Decay, disease
   spreads) on adds; untriggered casts were 98.8-99.7% on him.

**Fixes** (under `src/Ai/Raid/ICC/LichKing/`):

- `IccLichKingCureHoldMultiplier` zeroes class disease cures all fight and
  combined cures on a carrier; `IsLkCureHeld` removed.
- `IsLkPlagueRunTight` times the walk against the next tick
  (`GetPeriodicTimer`) less `PLAGUE_TICK_MARGIN_MS`, now in
  `Jobs/LichKingPlague.h`.
- The pile is the adds on the free tank or stand-in (`InPile`, `PileUp`),
  any add while they hold none; `JumpPick::pile` decides `delivered` in
  `UpdatePlague` and `DueRule` (`Jobs/LichKingDispels.cpp`).
- `FetchShambling` holds while another emerged Shambling of the free tank's
  is within 8 yd (218, lane may tune).
- Reader: `226 dps` counts untriggered casts only, with a test.

**Back out:** the fetch hold if Shockwave deaths from a Shambling over 8 yd
off its free tank don't fall, or a far stunned Shambling's casts rise; the
pile restriction if first-two `emergency` cures rise; the plague walk's nitro
if first-two carriers' first winter Remorseless Winter deaths rise (2 of 58
at 25n, 6 of 26 at 25h on `bb27ea40b`): its 3 min cooldown outlasts phase
one, and 45 and 19 of them used one in that winter.

**Next window should show:** of phase one's first two plagues, `delivered`
over 36 of 60 at 25n and 23 at 25h, no class cure within 1 s, the plague
walk's nitro used; `addtank fetch` Shockwave deaths near 0 and `add tank`
misses under 27 and 30; `226 dps` PASS; `231 inferno` cast. No worse: 25h
first winter in 13, 25n phase two in 21.

**Question:** State, open question 1.

Shared code: none.

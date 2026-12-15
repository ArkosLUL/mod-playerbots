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
cause, and stop once one fails. `add tank` picked in r13-r15, r17 and r19,
`enrage` in r18.

**Fight model** (builds `71cd04ca2` to `50b75b0cb`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (140°, 30)
  19 yd from him since round animated (was (160°, 24), 8.4 yd), ranged and
  healers on four squares at 195-230°, 18.5-35.5 yd. Ghouls spawn beside him
  (155-205°, 20-24 yd) at 10 s then every 30 s; Shamblings spawn in front of
  him (median 1.2° off his facing, 90th percentile 41°), 1-30 yd out (median
  15.6), at about 0:16, then every 60.4-61.1 s: up to about 34 yd from the old
  AT at 25n, 44-57 yd at 25h once traps move him. Each is in zone combat from its spawn, passive 5 s, then attacks
  its top threat, else a random non-tank. A ghoul wave emerges about 5 s
  before each Shambling.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. 25h
  never leaves phase one, with the buff too (median wipe 4:18, him at a
  median 80%, `72e8bfe59`); the first tank dies at a median 2:59, the holder
  first in about 20 of 30 pulls, and most Shockwave and Shambling deaths
  follow. Each plague removal gives him a Plague Siphon stack (+2% physical);
  passed add to add, each plague hopped about five times, 7-81 stacks at 25h
  on `50b75b0cb`.
- A Shambling's swing on a non-tank is 30-78k. Its Shockwave (every 20-25 s,
  1.25 s cast) goes at its victim from wherever it stands and hits a 104°
  cone (90° at 10n) out to about 20 yd plus anyone within 2 yd of its
  centre; hits land within 52° of its snapshot facing. A victim change
  mid-cast turns the cone. No slow lands on it; one stunned on its walk in
  fires at the free tank from 8-30 yd across whoever stands between (r19
  fetch). A Shadow
  Trap by L1 left melee no clear 4 yd boundary spot, so they stood in the
  cone (r19). A stun cancels its 1 s Enrage cast; a completed cast first
  shows gone in the snapshots at 1,014 ms or later. Holy Wrath travels 20
  yd/s. The free tank's death turns its Shambling onto the holder within
  0.1 s.
- Tranquilizing Shot (19801): 35 yd, 8 s cooldown, flies at 40 yd/s; the
  core refuses it (TOO_CLOSE) within the target's melee range.
- Shadow Traps (25h) land within 2-6 yd of AT or the free tank's reach spot
  in about one pull in four, and at L1. Anyone within 10.5 yd dodges.
- Infest lands at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one, 14.0k
  a member at 25h (a non-tank has 26-34k); its ticks kill cloth in about 5 s
  unless healed past 90%. No member carried Anti-Magic Shell or Shadow Ward
  at any hit on `72e8bfe59` (r19).
- Tanks: Beacon of Light follows the class node's lowest tank, the free tank
  for long stretches (25h: 2,419 s against the holder's 4,437); externals
  went mostly to non-tanks (25h: 106, the holder 12); the holder's buttons
  came only under 40% (r19).
- He loses 0.15-0.2% a second while pushed in phase one (`f12edcb70`).
- At 25n each winter a Raging Spirit (2.66M) spawns every 20 s; DPS wait until
  it has stood 3 s at a tank (r6). Soul Shriek turns on the raid wherever a
  spirit tank walks through its spirit, and on phase two's walk in from the
  Quake hold, where the free tank's leftover spirit follows it (r16).
- Defile: 38 s after each Quake, then every 32.5 s; a Val'kyr wave (20 s
  after the first Quake, then every 45 s) within 5 s of it moves one of them
  5 s past the other. Heroic Harvest Souls cancels it; the return recasts it.
- Externals: the first Soul Reaper comes about 100 s after the first winter
  starts; Guardian Spirit and Pain Suppression have 3 min cooldowns.
- The second winter: the ring is down until its cast, so the winter stands
  held at 42 yd, inside Remorseless Winter's 45 yd (108 deaths at 25n on
  `f1cd37a61`); 46 yd on the spurs since round animated. Reached in 1 of 60
  pulls on `72e8bfe59` and 1 of 30 at 25n on `50b75b0cb`.

**Compositions on `72e8bfe59`** (10 pulls each, all wipes, 0 clean; best and
median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase two 10, best 64%, median 68% | phase one only, 71%, 80% |
| B | phase two 10, best 55%, median 69% | phase one only, 73%, 80% |
| C | phase two 10 (second winter 1), best 39%, median 64% | phase one only, 71%, 80% |

25n deaths: Infest 251, his melee 227, Soul Shriek 204, Raging Spirit melee
122, Shockwave 44, Shambling melee 24, Ice Burst 18, Remorseless Winter 15;
median wipe 5:39. 25h: Shambling melee 318, Shockwave 252, his melee 215,
ghoul melee 112, Infest 57; median 4:18.

On `50b75b0cb` (30 pulls each, all wipes, not read in a round): 25n reached
phase two in 28, the second winter in 1; 25h never left phase one, best 71%.
25h: Shambling melee 368, his melee 250, Shockwave 240; 25n: Infest 206,
spirits 291 (Soul Shriek 152, melee 139).

**Open failures**, ranked by pulls missed on `72e8bfe59`; round animated
rebuilt phase one, so the add checks start over:

1. `add tank` 28 of 30 at 25h (A 10, B 9, C 9): far free tank casts (15,
   28 dead), melee in a cone beside a trap (46 hits), loose Shamblings after
   the first tank death (64 dead); r19. 6 at 25n (A 1, B 4, C 1).
2. `enrage` 18 at 25h (A 7, B 5, C 6), 1 at 25n: 18 of 28 open ones with
   every hunter dead, 8 with a living one within 35 yd, not root-caused.
3. `valkyr drops` 11, `valkyr drag` 11, `valkyr split` 10 (25n); not
   root-caused.
4. `holder adds` 8 at 25h (B 4, C 4), 6 at 25n (B 4, C 2).
5. `ghouls` 6 and `healer split` 6 at 25h, `healer split` 2 at 25n.
6. 25n `edge casters` 5, `winter adds` 3, `reaper cover` 3; `push`, `reaper
   swap`, `edge walk`, `defile spread` 1 each.
7. No guide line: 25n Infest 251, his melee 227, Soul Shriek 204 (r16's
   causes), Raging Spirit melee 122; 25h tank deaths (r19).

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
  Shambling over 8 yd off; the boundary step tries wider rings beside a
  trap; the holder's buttons from 70%, an external on it under 60%; Beacon
  on the holder, paladin tank healers on the free tank and Infested members;
  Anti-Magic Shell and Shadow Ward on Infest. Verdict pending.
- animated (decisions 226-233): plague pile then isolate, DPS on him;
  shields before phase two Infests and heroic Harvest Souls; winter redirects
  onto spirit tanks; trap squares, AT (140, 30); Inferno on Val'kyr; spurs
  at 46 yd; Frenzy buttons, the sphere step, the cone-safe walk, the
  Frostmourne landing cover. Verdict pending.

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

1. Inferno (231) needs an Infernal Stone (5565) per cast, and bots carry
   none, so it never fires. Recommended: stock warlock bots with it where
   their reagents are refilled (`PlayerbotFactory` reagent init or the DC
   pool refresh), a shared change outside this boss's lane.

**Watch next** (the window after round animated): every numbered `--guide`
line PASS where it applies (thresholds and baselines in round animated);
r19's watch list still holds: 25h free tank casts more than 8 yd off near 0,
Beacon time and externals on the holder up, members warded at each Infest.
No worse: 25h `enrage` 18, his median lowest 80%; `healer split` 2 and 6.

## Round animated (guide fold-in on `bd94ea8f4`)

**Read:** `build-icc-wt/_guides/text/the-lich-king.video.md` § From the
animated guide, `tactics/the-lich-king.md` (its table checked against the
code), plan decisions 225-251; `--guide` and `postmortem.py --coverage` on
`631_177_the-lich-king_1797199817` and `631_175_..._1797199786` (25n),
`631_190_..._1797199951` and `631_187_..._1797199927` (25h), all on
`50b75b0cb`. Not a test round: no stop rule, no verdict on r19.

**Built** (files under `src/Ai/Raid/ICC/LichKing/`):

- 226: `LkState::plagueCast` numbers phase one's fresh plagues
  (`UpdatePlagueCasts`); `PileBound` (`Jobs/LichKingPlague.cpp`) sends the
  first two, the free tank's and stand-in's, and a jumped one beside an add
  to the pile, the rest isolate 12 yd off members and adds; `DueRule`
  (`Jobs/LichKingDispels.cpp`) cures by it. Phase one DPS stay on him;
  heroic melee take a Frenzied Shambling (`Jobs/LichKingTargets.cpp`).
- 227, 233d: `ShieldWindow` covers phase two (first Infest 14 s after the
  Quake), `HarvestWindow` heroic Harvest Souls; `lk.infest` 1 and 2.
- 228: row `icc lich king spirit redirect` (`ACTION_RAID + 4.25`), a
  `RaidRedirectThreatAction` onto the spirit's tank, exempt from the brake.
- 229: `SQUARES`, `AssignSquares`, `MoveFouledSquares`
  (`Jobs/LichKingStands.cpp`); `ADD_TANK_SPOT` (140, 30).
- 231: `CountWaves`, `ElectInferno` (`Jobs/LichKingValkyrs.cpp`),
  `LkReadyInferno` and the ground cast (`Jobs/LichKingControl.cpp`).
- 232: `SPUR_HOLD` 46 replaces the 42 yd hold.
- 233a: `FrenzyOn` (`Jobs/LichKingTanks.cpp`) fires the tank button and
  human call. 233b: `SphereStep` (`winter sphere`, `SPHERE_NEAR` 10 kept).
  233c: `ShriekDetour` (`Jobs/LichKingWalks.cpp`) on the stack walk.
  233e: `AssignInfestCover` covers the Frostmourne landing from inside.

**Answers replaced:** 11, 91 and 206 (226), 119 (229), 93 (231); 47
widened (227, 233); the boss doc's holder-only redirect rule narrowed (228).

**Skipped:** a warlock's Demonic Circle from the edge (Teleport range to
64-68 yd unchecked); Divine Shield before a pick (decision 231 took Q5's
option 2 alone); Vile Spirits taunts, Army of the Dead and Typhoon (decision
94 waits); n/a here: splitting Enrages (the random timer drifts them), three
winter groups (one 104° cone spans them), the 54% carry break (50% here),
mid-air Disengage, off-healing and the tank's Soul Reaper timing (real
players only).

**Dead code removed:** `lk.line` (`UpdateLine`, `TrackPush`, `PushInTime`,
the line and push fields), the ranged lattice (`Lattice`,
`AssignRangedNodes`, `rangedNode` and its constants), `IsolateMode`,
`DAMAGED_HOLD`, `SPELL_LK_TRANQUILIZING_SHOT`, the `shambling` and
`addbrake` target rules; reader `LINE_WAIT`, `show_line`. Coverage: every
never-fired node handles a phase or mode these pulls never reached.

**`--guide` baselines** (25n 177 / 25n 175 / 25h 190 / 25h 187):

| Line | Threshold | Baseline |
|---|---|---|
| 226 plague | first two with an add nearest in 10 yd, later ones nobody in 10 yd | first two 2, 2, 1, 1 onto an add; later 0 of 4, 0 of 5, 0 of 9, 1 of 10 clean; FAIL |
| 226 dps | 90% on him | 42%, 41%, 42%, 38% FAIL |
| 227 p2 shield | a third | 3 of 24, 1 of 68 FAIL; 25h - |
| 228 redirects | every winter, onto a tank a spirit attacks | 0 of 1, 0 of 1 FAIL; 25h - |
| 229 squares | 75% within 6 yd | 0%, 0%, 1%, 5% FAIL |
| 231 inferno | one or more, each warlock once, waves 1-3 | 0 in 1 and 2 waves FAIL; 25h - |
| 232 spurs | 0 | - (second winter not reached) |
| 233a frenzy | every one | 25h 1 of 4, 2 of 5 FAIL |
| 233b burst | 0 | - (no Ice Burst hit) |
| 233c shriek | 0 | 6 hit over 4, 8 over 8 FAIL; 25h - |
| 233d harvest, 233e fm cover | a third; every one | - (heroic phase three not reached) |

**Navprobe before the merge** (Z 840.857, gameobject floor): AT (480.65,
-2105.38); squares (488.11, -2134.74), (485.59, -2146.47), (473.86,
-2143.99), (476.37, -2132.27); the spurs at 46 yd from C on the winter slot
bearings, e.g. (549.63, -2124.66) at 0°, (535.00, -2158.30) at 313°, spirit
spurs (549.29, -2130.27) and (549.29, -2119.05), ranged (526.63, -2084.82)
at 60° to (490.18, -2080.67) at 107°; sphere steps anywhere 50-61 yd out
while the ring stands.

**Question:** Infernal Stones (State, open question 1).

Shared code: none (the redirect action subclasses `RaidRedirectThreatAction`
without changing it).

**Next window should show:** `226 plague` and `229 squares` PASS at 25n and
25h, `226 dps` at 90%, `227 p2 shield` a third, `228 redirects` every winter,
`233a frenzy` every one, `233c shriek` near 0; `231 inferno` stays FAIL
until warlocks carry Infernal Stones. Then judge Plague Siphon peaks (7-81
at 25h) and whether the adds still die before the first winter
(`winter adds`).

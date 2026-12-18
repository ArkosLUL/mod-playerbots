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

**Fight model** (builds `71cd04ca2` to `fffd5c2d1`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (140°, 30)
  19 yd from him, ranged and healers on four squares at 195-230°, 18.5-35.5
  yd; S2 and S3 (the ranged groups) sit 41.4 and 39.2 yd from AT, past every
  caster's 30 yd (r21). Ghouls spawn beside him at 10 s then every 30 s;
  Shamblings in front of him, 1-30 yd out, at about 0:16, then every
  60.4-61.1 s, a median 28 yd from AT, 44-57 yd at 25h once traps move him.
  Each is in zone combat from its spawn, passive 5 s, then attacks its top
  threat, else a random non-tank. A ghoul wave emerges about 5 s before each
  Shambling.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. With
  DPS on him he reaches 70% at about 2:05 at 25n, the second Shambling (out
  at about 1:21) still alive (30 of 30 at 25n on `fffd5c2d1`). Each plague
  removal gives him a Plague Siphon stack (+2% physical).
- Necrotic Plague: 15 s, a tick every 5 s (100k at 25n, 150k at 25h per
  stack), the first 5 s after landing. A dispel jumps it with its stacks,
  expiry or death adds one; it jumps to the nearest unit within 10 yd,
  player, ghoul or Shambling. A carrier lands before the state tick lists it.
- A Shambling's swing on a non-tank is 30-78k. Its Shockwave (every 20-25 s,
  1.25 s cast) goes at its victim from wherever it stands and hits a 104°
  cone (90° at 10n) out to about 20 yd plus anyone within 2 yd of its
  centre. A victim change mid-cast turns the cone. One stunned on its walk in
  fires at the free tank across whoever stands between; a held one fires
  across the raid once the free tank walks off it (r20). A stun cancels its
  1 s Enrage cast. The free tank's death turns its Shambling onto the holder
  within 0.1 s.
- Tranquilizing Shot (19801): 35 yd, 8 s cooldown, flies at 40 yd/s; the
  core refuses it within the target's melee range.
- Shadow Traps (25h) land near AT or the free tank's reach spot in about one
  pull in four, and at L1. Anyone within 10.5 yd dodges.
- Infest lands at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one, 14.0k
  a member at 25h; its ticks kill cloth in about 5 s unless healed past 90%.
- At 25n each winter a Raging Spirit (2.66M) spawns every 20 s; DPS wait until
  it has stood 3 s at a tank. Soul Shriek turns on the raid wherever a spirit
  tank walks through its spirit, and on phase two's walk in.
- Defile: 38 s after each Quake, then every 32.5 s; a Val'kyr wave (20 s
  after the first Quake, then every 45 s) within 5 s of it moves one of them.
- Externals: the first Soul Reaper comes about 100 s after the first winter
  starts; Guardian Spirit and Pain Suppression have 3 min cooldowns.
- Inferno (1122) is warlock class quest 7603's reward, not a trainer spell;
  bots learn quest spells only with `Playerbots.PreQuests` (0), so no
  warlock knew it before r21.
- The second winter: the ring is down until its cast; bots wait on the spurs
  at 46 yd. Reached in 2 of 60 pulls on `fffd5c2d1`.

**Compositions on `fffd5c2d1`** (10 pulls each, all wipes, 0 clean; furthest
phase, then best and median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase three 1, second winter 1, phase two 8; 39%, 62% | phase two 1, first winter 8, phase one 1; 69%, 69% |
| B | phase two 10; 45%, 68% | phase two 1, first winter 4, phase one 5; 69%, 70% |
| C | phase two 10; 53%, 68% | phase two 1, first winter 4, phase one 5; 69%, 70% |

25n deaths: his melee 296, Soul Shriek 170, Raging Spirit melee 163,
Shockwave 90, Infest 79; median wipe 5:37. 25h: Shockwave 237, Shambling
melee 212, Remorseless Winter 129, Pain and Suffering 79, Raging Spirit melee
70; median 4:33.

**Open failures**, ranked by pulls missed on `fffd5c2d1` (25n + 25h):

1. `winter adds` 47 (25n 10/10/10; 25h A 9, B 4, C 4): DPS on him; r21
   builds 253.
2. `add tank` 46 (25n A 8, B 4, C 8; 25h A 8, B 8, C 10): 25h loose
   Shamblings on non-tanks (71 hits past the victim in phase one), free tank
   hits (75); 25n first winter (62 hits past the victim, 51 died).
3. `226 plague` 34 (25n A 5, B 2, C 4; 25h A 5, B 10, C 8).
4. `233c shriek` 30 (25n 29) and `231 inferno` 28 (25n 27): r21 found
   Inferno unknown to the bots.
5. `enrage` 27 (25h A 7, B 7, C 9); `229 squares` 24 at 25h (A 9, B 8,
   C 7); `healer split` 19; `233b burst` 19; `233a frenzy` 15 at 25h.
6. `valkyr drag` 13, `valkyr split` 10, `valkyr drops` 10 at 25n; `holder
   adds` 9; `ghouls` 7 and `nitro` 7, mostly 25h; `227 p2 shield` 7.
7. No guide line: his melee 296 and Raging Spirit melee 163 at 25n; 25h
   Remorseless Winter 129 and Pain and Suffering 79.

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
  Shambling. Works: 25n Shockwave deaths 304 to 90, phase one hits past the
  victim 172 to 22; `226 plague` misses 24 to 11 (25n), 30 to 23 (25h);
  `226 dps` PASS in 60; 25n phase two in 30 (21), 25h first winter in 19
  (13).
- r21: decision 253 (focus from 75%, the hold from 71%, the ranged focus
  walk); warlock bots learn Inferno from level 50. Verdict pending.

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
123, 146, 159, 173, 174, 190; kept as they are: 90, 94; the stuck rule waived
for `add tank` and `enrage`, melee out of a held Shambling's cone (192); the
cover hunter (200); the fetch (218); r19's polish. The animated guide (225):
the first two phase one plagues on the add pile, later ones away from
everyone (226, replacing 11, 91, 206); 227; 228; the trap squares and AT
along the ring (229); 230; Inferno as backup Val'kyr stun in waves 1-3
(231); 232; 233; 33, 47, 146, 200 and 218 lane may tune (234). Focus (253,
2026-12-18): from 75% while a Shambling lives DPS switch to it, nobody takes
him under 71% until it dies, both lane may tune; replaces 226's DPS on him.
Every mechanic is polished until bots do it in every pull, not some.

**Open questions** (recommendation after each):

1. Keep the ranged focus walk? Under 253 a ranged DPS bot whose square is
   over 28 yd from the focus Shambling walks to 26 yd of it, 12-17 yd off its
   square (with the Shambling at AT: S2's group to (198°, 20.9 yd), S3's to
   (193°, 28.2 yd)), and back once it dies. S2 and S3 sit 39-41 yd from AT,
   so without the walk their ranged can't reach it and stay on him, or idle
   under the hold. Recommended: keep it; the other way is to let only the
   melee switch, which slows each kill by about a third.

**Watch next** (the window after r21): see round 21.

## Round 21 (build `fffd5c2d1`)

**Read:** the window reports for `fffd5c2d1` (25n job 1, 25h job 2, 30
pulls each), `--guide` on all 60, `--shockwave --plague --shamblings --adds`
on all 60; scratch scripts: Shockwave hits past the victim by phase and
victim duty, Val'kyr stuns and Inferno readiness per wave, free warlocks
near unstunned carriers. Plan decisions 218, 225-234, 253. The core's
`trainer_spell`, quest 7603 and `SpellMgr.cpp` diminishing returns.

**Deaths:** 25n his melee 296, Soul Shriek 170, Raging Spirit melee 163,
Shockwave 90 (304 on `bb27ea40b`), Infest 79; 25h Shockwave 237, Shambling
melee 212, Remorseless Winter 129, Pain and Suffering 79. Shockwave hits past
the victim (died within 1 s): 25n phase one 22 (19), first winter 62 (51),
phase two 19 (17); 25h phase one 185 (170: free tank 75, loose on non-tanks
71, holder 21, stand-in 18), first winter 40 (38).

**Verdict on r20:** the fetch hold works at 25n (phase one hits past the
victim 172 to 22; `add tank` misses 27 to 20), partly at 25h (222 to 185, 30
to 26). The cure hold and pile restriction work at 25n (`226 plague` 24 to
11), partly at 25h (30 to 23). `226 dps` PASS in all 60.

**Picked:** `winter adds` (47 pulls), the user's decision 253; `231 inferno`
(28), the user's question.

**Root causes:**

1. With every DPS on him (226), he reaches 70% while the second Shambling
   lives: 30 of 30 at 25n, 17 of 19 at 25h reaching the winter. It follows
   the free tank into the winter, where 25n's 62 Shockwave hits past the
   victim killed 51.
2. No Inferno in 60 traces: `LkReadyInferno` (`Jobs/LichKingControl.cpp:483`)
   needs `KnownReady(member, SPELL_LK_INFERNO)`, and no warlock bot knew the
   spell. `PlayerbotFactory::InitAvailableSpells`
   (`src/Bot/Factory/PlayerbotFactory.cpp:3826`) learns trainer spells; 1122
   is quest 7603's reward (via 1413), learnt only with `PreQuests` (`:732`,
   0 in the config, no env override). Not DR or immunity: 22703 is a cast
   stun the Val'kyrs (immunities -219, no stun) take, and carriers were held
   by no elected stunner in about 99% of carrying samples, with free
   warlocks within 28 yd at 63-100% mana in waves 1-3.

**Fixes:**

- `UpdateFocus` (`Jobs/LichKingTanks.cpp`, called from `RefreshDuties`) sets
  `lk.focus`: `1` in phase one at 75% or under while any Shambling lives,
  `2` at 71% or under (`FOCUS_FROM_PCT`, `FOCUS_HOLD_PCT`).
- `UpdateBrake`: under `2` every bot, the holder too, is braked on him.
- `PhaseOnePick` (`Jobs/LichKingTargets.cpp`): DPS bots under focus take the
  lowest held Shambling they aren't braked on, ranged within 30 yd
  (`focus`), after heroic melee's Frenzy pick.
- `UpdateCover` (`Jobs/LichKingStands.cpp`) also walks a ranged DPS bot whose
  seat is over 28 yd (26 once latched) from `FocusShambling` to 26 yd of it
  toward its square, seat offset kept, else a cover spot at any side
  (`lk.stand` `focus <add>`).
- Review: a focus spot is re-picked past 29 yd of its Shambling
  (`FOCUS_KEEP`), not 30: one held on its walk to AT can leave the spot
  29-30 yd off, and a bot parked up to 1 yd beyond it fails the `focus`
  pick's 30 yd.
- `PlayerbotFactory::InitClassSpells` teaches warlocks Inferno from level 50
  (shared code; reaches bots by maintenance, like the stones).
- Reader: `253 focus` guide line, `226 dps` outside `lk.focus`, `229
  squares` without `focus` walks, `focus` picks in `--shamblings`, `lk.focus`
  a phase one key; tests.

**Retunes and back-outs:** 75% (user's, lane may tune): raise to 78% if
`winter adds` still misses in over 15 of 30 at 25n; lower to 73% if 25n
phase one Infest deaths double (79). 71%: raise to 72% if he still crosses
70% with a Shambling alive under the hold. The holder's brake under the
hold: drop it if his melee lands on a non-tank during a hold in over 3
pulls. The focus walk (28/26 yd): drop it if ranged on `focus` walks take
over 10 Shockwave deaths per difficulty or `229 squares` falls under 75% at
25n. Inferno: drop it if a warlock bot casts it outside `lk.valkyr`
`inferno`.

**Next window should show:** `lk.focus` `1` and `2` in every pull past 75%,
`253 focus` PASS; `winter adds` under 15 of 30 at 25n and under 9 at 25h;
25n first winter Shockwave hits past the victim under 31 (62); `lk.stand`
`focus` walks from S2 and S3; `231 inferno` with Inferno casts in waves 1-3
at 25n; `226 dps` PASS. No worse: 25n phase two in 30, 25h first winter in
19, median lows 68% and 70%.

**Question:** State, open question 1.

Shared code: `PlayerbotFactory::InitClassSpells` (`src/Bot/Factory/PlayerbotFactory.cpp`).

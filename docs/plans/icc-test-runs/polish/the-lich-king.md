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
r20, `enrage` in r18. Counting: `winter adds` picked in r21, r22 and r23 (a
miss after r23 is stuck), `226 plague` in r20 and r22.

**Fight model** (builds `71cd04ca2` to `251390026`):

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
  the winter, first seen up to 20 ms after the winter starts.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. 75%
  comes at about 1:40 at 25n, 2:05-2:56 at 25h. Under the hold he drains a
  median 0.02% a second at 25n (0.008-0.057; DoTs, Mirror Image, Risen
  Ghoul, the holder about 0.003), 0.002-0.014 at 25h. The raid pushes him
  about 7.5 s a percent at 25n, 10-11 s at 25h (6k and 7k a second per DPS
  member). A 25n Shambling under focus dies 45-60 s after its summon, a
  fresh one 36-43 s after its emerge.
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
  tank walks through its spirit, and on phase two's walk in; like Shockwave
  it takes anyone within 2 yd of the spirit's centre.
- Defile: 38 s after each Quake, then every 32.5 s; a Val'kyr wave (20 s
  after the first Quake, then every 45 s) within 5 s of it moves one of them.
- Externals: the first Soul Reaper comes about 100 s after the first winter
  starts; Guardian Spirit and Pain Suppression have 3 min cooldowns.
- The second winter: the ring is down until its cast; bots wait on the spurs
  at 46 yd.

**Compositions on `251390026`** (10 pulls each, all wipes, 0 clean; furthest
phase, then best and median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase two 10; 50%, 69% | phase two 1, phase one 9; 69%, 71% |
| B | phase two 8, first winter 1, phase one 1; 41%, 70% | phase one 10; 71%, 72% |
| C | phase three 1, phase two 9; 39%, 69% | phase two 1, first winter 1, phase one 8; 69%, 72% |

25n deaths: Raging Spirit melee 198, his melee 189, Soul Shriek 172,
Shockwave 121, Shambling melee 79, Infest 63; median pull 5:45. 25h:
Shambling melee 345, Shockwave 290, his melee 138, ghoul melee 72, Infest
30; median 4:00.

**Open failures**, ranked by pulls missed on `251390026` (25n + 25h):

1. `add tank` 46 (25n 5/5/6, 25h 10/10/10): at 25n 12 of 16 are a winter
   add's Shockwave at the spirit stands, the rest the first Shambling
   beside him (decision 279, r24); at 25h the free tank dies under two or
   more (decision 277, r24).
2. `226 plague` 39 (25n 5/3/3, 25h 8/10/10; r24's rule for far carriers
   not applied): the first two onto a member 3 and 3 of 60; at 25h
   stranded carriers isolate, so only 30 of 60 reach an add (decision 278,
   r24); at 25n a later plague catches someone.
3. `233c shriek` 26 (25n 9/8/8): see round 23's findings (history).
4. `229 squares` 25 at 25h (9/7/9, 49-74% in a square).
5. `healer split` 22 (raid healers 43-50% on the rest); `233a frenzy` 22 at
   25h; `enrage` 21 (25n 0/4/2, 25h 5/5/5).
6. `winter adds` 18 at 25n (5/8/5 of 29): r23.
7. `233b burst` 17, `231 inferno` 14, `valkyr drag` 13, `holder adds` 11,
   `valkyr drops` 10, `ghouls` 10, `253 focus` (now `277 focus`) 8 (25h: no
   held Shambling to pick), `nitro` 7, `valkyr split` 6, `tanks` 6,
   `reaper cover` 5.
8. No guide line: Raging Spirit melee 198 and his melee 189 at 25n; ghoul
   melee 72 at 25h.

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
- r21 on `7f46b4b07`: decision 253 (focus from 75%, the hold, the ranged
  focus walk, kept by 272); warlock bots learn Inferno. Works.
- r22 on `251390026`: the hold from 72% (holds); the holder unbraked under
  it (holds: his melee on a non-tank there in 1 25n pull); `stranded` pile
  carriers isolate (works: first two onto a member 30 to 3 at 25h). Its 15 s
  lead failed: `winter adds` 5 to 18 at 25n.
- r23: the hold's lead is the raid's push time to 70%. Verdict pending.
- r24 (decisions 277-279): focus from the pull, far pile carriers isolate
  (`far`), the fetch from AT's side within 10 yd of him. Verdict pending.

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
- A fixed 15 s hold lead (r22): a 25n Shambling dies 45-60 s after its
  summon, so the lead shut the push and holds of 60-128 s drained him
  through 70% with the next one up.
- Braking the holder again (r22's back-out, reasoned on r23): he drains a
  median 0.019% a second braked (`7f46b4b07`), 0.022 unbraked; the holds'
  length, not the holder, did the crossing.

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
Focus (253, 277): from the pull at every difficulty (277) while a Shambling
lives DPS switch to it, nobody takes him under 72% until it dies (lane may
tune); replaces 226's DPS on him. The ranged focus walk kept (272). A
phase-one pile plague whose carrier stands over 20 yd from the pile
isolates (278). Within 10 yd of him the free tank fetches its Shambling
from its AT side (279, amends 218). Every mechanic is polished until bots
do it in every pull, not some.

**Open questions:** none.

**Watch next** (the window after r24): see round 24; round 23's measures
and back-outs (history) still stand.

## Round 24 (build `251390026`)

**Read:** no window since round 23 merged (`ff22e67b6`): the same window
reports for `251390026` (25n job 1, 25h job 2, 30 pulls each). `--focus`,
`--shamblings`, `--plague` and `--guide` on all 60, then the new
`--shamblings` and `--shockwave` lines and `226 plague` rule on all 60;
`--focus` and `--shamblings` on iccn29, 2, 10; scratch: the first
Shambling's victim, distances and the free tank's `lk.stand` from 0:20 to
0:40 in iccn27 (`251390026`) and iccn4 and 14 (`7f46b4b07`).

**Deaths:** as round 23 (history). No verdict on r23; its back-outs stand.

**Picked:** the user's answers to round 22's questions, decisions 277-279,
aimed at `add tank` (46) and `226 plague` (39).

**Evidence:**

1. 277: with focus from 75% (25n a median 1:38, 25h 2:05-2:56), a
   Shambling was still alive when the next emerged in 31 of 89 25n gaps
   (one in every pull: the first at the second's emerge) and 81 of 97 25h
   gaps. A fresh 25n Shambling under focus died 36-43 s after its emerge
   (iccn2 2:22-3:05 and 3:22-4:01, iccn10 2:22-3:02, iccn4 3:22-3:58). Cost
   estimate at 25n: about 20 s of push a cycle plus braked DPS on him
   (75% to 73.5% in 24-31 s under the switch), so 72% near 4:30 and the
   first winter near 5:15 (3:37 median now); Berserk is at 15:00.
2. 278: first-two plagues landing over 20 yd from the pile (the free
   tank's and stand-in's adds, any add while they hold none): 25n 34 of 60
   in 24 pulls, none ending with nobody in reach; 25h 31 of 60, 25 did
   (`stranded`).
3. 279: iccn4 and 14 on `7f46b4b07`: the first Shambling on the free tank
   1.5-2 yd from him; the fetch (0:27-0:29) went 2.5 yd past it outward
   from C, it chased the free tank and at 0:36.5 fired at it from 9-10 yd
   off him into the melee behind him. iccn27 on `251390026` is a different
   case: the Shambling, 7.1 yd from him, went to the holder at 0:27.2 and
   again at 0:35.2, 3 s after the free tank's taunt at 0:32.15 (the aura
   ended with the holder's threat higher); its 0:36.26 cast was on the
   holder, 6 died. 279 leaves that one as is (Known gaps). Free tank casts
   with the Shambling within 10 yd of him on `251390026`: 25n 14 in 10
   pulls (none past 90° off the line to AT, 2 hit, 1 died), 25h 16 in 8
   pulls (6 past 90°, 34 hit, 31 died). Review: of those 25h hits, 21 (19
   died) came from the past-90° casts and 13 (12 died) from casts already
   within 90° of the line to AT, which 279 can't move: icch24 2:05 (him
   dragged by traps 7 yd from AT, 8 hit, 7 died), icch19 2:39, icch27 1:04.

**Fixes:**

- `UpdateFocus` (`Jobs/LichKingTanks.cpp`): no 75% gate, focus `1` from
  the pull while a Shambling lives; the 72% hold and its push lead as r23.
- `UpdatePlague` (`Jobs/LichKingPlague.cpp`): a carrier turning pile-bound
  (not yet walking or delivered) with no pile add within 20 yd
  (`FarFromPile`) isolates, kept till its plague ends (`LkBotState::
  plagueFar`, `lk.plague` `far`).
- `StandFor` (`Jobs/LichKingStands.cpp`): a fetched Shambling within 10 yd
  of him (`FETCH_BY_HIM`) is fetched from 2.5 yd toward AT, not 2.5 yd
  outward from C.
- Reader: `226 plague` judges a first-two plague whose carrier stood over
  20 yd from the pile at the cast by the later rule; `253 focus` is
  `277 focus`; `--shamblings` counts emerges with any earlier Shambling
  still alive; `--shockwave` bands the free tank's casts within 10 yd of him
  by the turn off the line to AT. Tests for each.

**Retunes:** none (20 yd, 10 yd and the focus start are the user's).

**Back-outs** (each asks the user before reverting their decision):

- 277: restore 75% at 25n if 25n reaches the first winter in under 20 of
  30 pulls (29) or any pull meets Berserk; at 25h if Shamblings alive at
  the next emerge stay over half the gaps (81 of 97) with `add tank` not
  under 25 (30).
- 278: walk far carriers again if under three quarters of far first-two
  plagues end on nobody, or Necrotic Plague deaths pass 15 at either
  difficulty (25h 7).
- 279: fetch outward again if 25h free tank casts within 10 yd of him hit
  more than 34 past the victim, or 25n deaths there pass 5 (1).

**Next window should show:** 277: `--shamblings` a `focus` pick within
about 5 s of each emerge; alive at the next emerge 25n under 10 of the
gaps (31 of 89), 25h under half (81 of 97); `add tank` 25h under 25 (30),
25n under 10 (16); `277 focus` PASS everywhere; 25n first winter in 24+
of 30 (29), median start under 5:30 (3:37). 278: `--plague` `far` on
first-two carriers over 20 yd; `226 plague` far ones onto nobody in every
pull, first two onto a member at most 3 of 60 each. 279: no free tank
cast within 10 yd of him past 90° off the line to AT (25h 6 of 16), 25h
hits past it under 14 (34; 13 from casts already within 90°). Round
23's measures also stand: 25n `winter adds` under 9 of 30 (18), at most 3
Shamblings first seen within 1 s of a winter start; 25n Infest deaths
under 125 (63).

**Question:** none.

Shared code: none.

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
  member). A 25n Shambling under focus dies 45-60 s after its summon.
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
   (question 3); at 25h the free tank dies under two or more (question 1).
2. `226 plague` 39 (25n 5/3/3, 25h 8/10/10): the first two onto a member 3
   and 3 of 60; at 25h stranded carriers isolate, so only 30 of 60 reach an
   add (question 2); at 25n a later plague catches someone.
3. `233c shriek` 26 (25n 9/8/8): see round 23's findings.
4. `229 squares` 25 at 25h (9/7/9, 49-74% in a square).
5. `healer split` 22 (raid healers 43-50% on the rest); `233a frenzy` 22 at
   25h; `enrage` 21 (25n 0/4/2, 25h 5/5/5).
6. `winter adds` 18 at 25n (5/8/5 of 29): r23.
7. `233b burst` 17, `231 inferno` 14, `valkyr drag` 13, `holder adds` 11,
   `valkyr drops` 10, `ghouls` 10, `253 focus` 8 (25h: no held Shambling to
   pick), `nitro` 7, `valkyr split` 6, `tanks` 6, `reaper cover` 5.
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
Focus (253): from 75% while a Shambling lives DPS switch to it, nobody takes
him under 72% until it dies, both lane may tune; replaces 226's DPS on him.
The ranged focus walk kept (272). Every mechanic is polished until bots do
it in every pull, not some.

**Open questions** (recommendation after each):

1. At 25H, switch DPS to a held Shambling from the pull, not from 75%? The
   free tank died under two or more Shamblings in 19 of 30 25H pulls on
   `7f46b4b07`, 9 before 75% (reached at 2:00-2:45; the second Shambling is
   out at 1:21), e.g. icch9 at 2:00 to a 73.8k enraged hit; on `251390026`
   `add tank` missed in 30 of 30 25H pulls. Recommended: yes at 25H (the 72%
   hold stays), 25N keeps 75%, where phase one holds.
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
   iccn4, 14 and 19 on `7f46b4b07`, 6 in iccn27 on `251390026`.
   Recommended: within 10 yd of him, the free tank stands on its AT side,
   so the cone points toward AT.

**Watch next** (the window after r23): see round 23.

## Round 23 (build `251390026`)

**Read:** the window reports for `251390026` (25n job 1, 25h job 2, 30
pulls each); `--guide`, `--focus`, `--adds`, `--shamblings`, `--plague`
and `--tanks` on all 60; `--shockwave` on iccn15, 17, 27, 29; `--shriek`
and `--spirits` on iccn4, 6, 10, 28; `--focus` on the 30 25n pulls of
`7f46b4b07`. Scratch scripts: casts on him under the hold by role, his
melee on non-tanks under the hold, phase two Soul Shriek hits by the
victim's and the hit members' `lk.stack`.

**Deaths:** 25n Raging Spirit melee 198, his melee 189, Soul Shriek 172,
Shockwave 121, Shambling melee 79; 25h Shambling melee 345, Shockwave 290,
his melee 138, ghoul melee 72, Infest 30. 25h wipes at a median 72%: 27
pulls never leave phase one.

**Verdict on r22:** `winter adds` at 25n 5 to 18 of 29 (target under 3):
the lead failed. 25h first winter in 3 (6), phase two in 2 (4); no 25h
winter add. 25n phase two in 28 (27), so the 72% back-out (under 24) did
not fire. 25h first two plagues onto a member 30 to 3 of 60 (target under
15), onto an add 30 (back-out under 25 not fired): `stranded` works. His
melee on a non-tank under the hold: 25n 1 pull (target 3 or fewer; 2 on
`7f46b4b07` by the same scan), 25h 13 pulls, where tanks die under
Shamblings. `253 focus` 8 at 25h (3): DPS under focus with no held
Shambling to pick. The holder back-out's wording fired (he crossed 70%
under the hold with a Shambling up in 18 25n pulls), but not its cause: see
root cause 1. Infest deaths 63 at 25n (back-out at 125 not fired).

**Picked:** `winter adds` (18, third pick), and the reader's count of it.

**Root causes:**

1. Every 25n winter add came from a hold that never let go. The first two
   Shamblings die on the switch at about 73.5%; DPS take him to 72% at
   2:05-2:23, inside the 15 s lead of the 2:16 summon, so the hold starts.
   That Shambling dies 45-60 s after its summon, at or after the next lead
   (45 s), so the hold runs on: spans of 60-128 s (iccn2 2:05-4:01, iccn20
   2:19-4:18, iccn23 2:22-4:30) against 10-78 s on `7f46b4b07`. He drains
   a median 0.022% a second there (0.019 on `7f46b4b07` with the holder
   braked; casts on him under the hold are the holder's, then a mage's
   Winter's Chill, Death and Decay, Blade Flurry, totems), so he reaches
   70.0-70.5% by the next summon and crosses with that Shambling up
   (iccn11: summoned 3:16.99 at 70.0%, winter 3:23). Pushes from 71% take
   7.5-10 s (iccn14, 15, 19, 22, 27, 30, 1: 7.0-7.8 s a percent); 25h 9-11.
2. Reader: `winter adds` counted only Shamblings seen before the winter
   started; iccn17's (4:16 summon, winter 4:17.171) was first seen 16 ms
   after, so it passed with a winter add.

**Fixes:**

- `UpdateFocus` (`Jobs/LichKingTanks.cpp`) takes `members`;
  `PushOutrunsShambling` replaces `ShamblingSoon`: with no Shambling alive
  under 72%, the hold starts only once the next summon (to 3 s late) comes
  before the push would end: his health over 70% at `PUSH_DPS_PER_MEMBER`
  (6000) a second per living DPS member, plus `PUSH_MARGIN_MS` (3 s). At
  25n that is 17.7 s from 72%, 10.3 s from 71%, 5.2 s from 70.3%; at 25h
  27.8 s from 72%, 15.4 s from 71%. Replayed by hand on iccn2, 10 and 21
  (the third Shambling dead 45-49 s after its summon at about 71%) it
  pushes; iccn13 (60 s) still holds.
- Reader: `winter_shamblings` counts every Shambling alive 1 s into the
  first winter; test `test_a_shambling_first_seen_in_the_winter_fails`.
  25n `winter adds` on `251390026` is 18 by it (17 before).

**Retunes and back-outs:** the push lead (6k per DPS member, 3 s margin):
raise the margin to 6 s if 4 or more 25n Shamblings are first seen within
1 s of the winter start (summoned in the crossing; 3 now, iccn16, 17 and
20, all under the hold); back to
the fixed 15 s lead if 25n `winter adds` is not under 18. Holder unbraked
kept: brake him again if the 25n median drain under the hold passes 0.03% a
second with `winter adds` not under 9.

**Findings for later** (`233c shriek`, 25n): about 190 phase two hits
past the victim. By the victim's `lk.stack`: the free tank on `leftover`
29 casts, 80 hits (22 on `p2 spirit` melee 0.6-2.0 yd behind the spirit,
inside its boundary, though the walk is 3 yd behind with 1 yd park; 10
casts while a drag frame turned the leftover spot, `p2 drag leftover`);
the holder with a spirit and no able spare tank (`p2 holder`, e.g. iccn10
after the free tank died at 4:11) 13 casts, 47 hits, the spirit coming
from north through the holder into the stack; a non-tank 16 casts, 55
hits; an Army of the Dead ghoul or Shadowfiend 2 casts, 19 hits. Decision
33 puts the leftover north of the spare tank's spot; `LeftoverSpot` turns
it with the drag frame.

**Next window should show:** 25n `winter adds` under 9 of 30 (18), `--focus`
holds that end when the last Shambling dies with the winter before the next
summon, at most 3 Shamblings first seen within 1 s of a winter start; 25n
`add tank` under 10 (16). No worse: 25n phase two in 28, 25h first winter
in 3, median lows 69% and 72%, 25n Infest deaths under 125 (63).

**Question:** State, open questions 1-3 (still with the user).

Shared code: none.

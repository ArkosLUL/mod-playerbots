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

**Stuck** on `ba5375e96` (round 25), no code change until open question 1
is answered: `winter adds` (picked r21-r23) still misses 4 of 28 25n pulls,
`226 plague` (r20, r22, r24) 42 of 60, and the waiver for `add tank`
(decision 192 in 177's form: rounds go on while each fix holds for its own
cause; picked r13-r15, r17, r19, r20, r24) ends, r24's 277 failing its aim
at 25h and 279 at 25n. `enrage` (r18) stays waived.

**Fight model** (builds `71cd04ca2` to `ba5375e96`):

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
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. The
  raid pushes him about 7.5 s a percent at 25n, 10-11 s at 25h (6k and 7k a
  second per DPS member), so a 25h Shambling costs about 62 s of the whole
  raid, more than the 60 s between summons. With every DPS on it from its
  emerge (`ba5375e96`) a Shambling dies a median 39-45 s after its first
  victim at 25n (24-97), 60-86 s at 25h (31-131). Under the hold he drains
  a median 0.02% a second at 25n (0.008-0.057; DoTs, Mirror Image, Risen
  Ghoul, the holder about 0.003), 0.002-0.014 at 25h. With DPS on him until
  75% (`251390026`), 75% came at about 1:40 at 25n, 2:05-2:56 at 25h.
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
- Berserk at 15:00 (spell 47008).
- The second winter: the ring is down until its cast; bots wait on the spurs
  at 46 yd. In iccn25 and iccn28 (`ba5375e96`) 11 members each fell through
  the floor (12 deaths) 24-34 s into it, 45-49 yd from C, by the crack
  triggers at 47-51; cause unchecked.

**Compositions on `ba5375e96`** (10 pulls each, all wipes, 0 clean; furthest
phase, then best and median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase three 1, second winter 2, phase two 7; 39%, 67% | phase one 10; 76%, 83% |
| B | phase two 8, phase one 2; 51%, 69% | phase one 10; 71%, 84% |
| C | phase two 10; 46%, 68% | phase one 10; 73%, 82% |

25n deaths: his melee 229, Soul Shriek 178, Raging Spirit melee 155, Infest
88, Shockwave 85, Shambling melee 59; median pull 6:53. 25h: Shambling melee
352, Shockwave 278, ghoul melee 136, his melee 108, Infest 86; median 4:51.

**Open failures**, ranked by pulls missed on `ba5375e96` (25n + 25h):

1. `add tank` 45 (25n 5/5/5, 25h 10/10/10): at 25h the free tank dies under
   two or more (one still alive at the next emerge in 75 of 112 gaps); at
   25n 22 killing casts: 14 on a tank (6 the third Shambling's first, at
   2:38-2:41; iccn18 2:40 and iccn5 5:02 the free tank's fetch run past one
   beside him, round 25), 5 on a ranged member 10-28 yd off, 3 on a melee
   member.
2. `226 plague` 42 (25n 9/3/6, 25h 8/8/8): later plagues onto someone 18 of
   194 (25n) and 26 of 195 (25h); the first two onto a member 7 and 3 of 60.
   Not root-caused.
3. `233c shriek` 26 (25n 9/8/9; round 23's findings in history); `enrage`
   26 (25n 2/2/0, 25h 8/7/7).
4. `229 squares` 25 at 25h (9/8/8).
5. `233a frenzy` 20 at 25h; `healer split` 18; `ghouls` 17 at 25h (7/5/5);
   `valkyr drag` 16; `valkyr split` 15.
6. `holder adds` 11, `reaper cover` 10, `233b burst` 10, `nitro` 8, `tanks`
   7, `valkyr drops` 7, `227 p2 shield` 6, `edge casters` 5, `231 inferno`
   5, `277 focus` 5 (25h: 24-49% of the casts on a Shambling), `winter
   adds` 4, `reaper swap` 4, `infest cover` 3, `defile spread`, `228
   redirects`, `push`, `232 spurs` 2 each, `lust`, `edge walk`, `side` 1.
7. No guide line: his melee 229 and Raging Spirit melee 155 at 25n; ghoul
   melee 136 at 25h; the second winter's falls (24 in 2 pulls; `232 spurs`
   counts only Remorseless Winter deaths).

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
- r8, r9 (decision 47): Misdirection and Tricks only on the holder; phase
  one shields before each Infest. Work.
- guide (decision 62), r10 (86-97, 114, 123): Enrage stuns and Tranquilize,
  reaper swap and external, a raid cooldown per Infest, a non-paladin
  holder, the Val'kyr split and 41% push, phase three 32 yd out, lust again
  there; soulstones, nitro, valkyr drag, edge casters.
- r11: AoE taunts never with him in reach; the holder's area damage held near
  a Shambling it may pull; braked pets moved off. Works.
- r12-r14: Defile pre-spread (146); only instant stuns on an Enrage cast;
  the free tank's reach and trap re-latch; tank forms from the intro.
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
  it (holds); `stranded` pile carriers isolate (works).
- r23 on `ff22e67b6`: the hold's lead is the raid's push time to 70%. Works:
  25n `winter adds` 18 to 4 of 28.
- r24 on `28812e801` (decisions 277-279): focus from the pull holds at 25n
  (alive at the next emerge 31 of 89 gaps to 5 of 103), fails at 25h (81 of
  97 to 75 of 112, `add tank` 30, his low 71-72% to 82-84%); far pile
  carriers isolate, works (28 of 29 and 26 of 27 onto nobody); the fetch
  from AT's side holds at 25h (hits by him 34 to 13), fails at 25n (deaths
  there 1 to 12). Questions 2-4.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2, reasoned): the 3 s aura fades first,
  and a taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): spells in flight, procs and
  DoTs carry a braked DPS past 130% by the taunt aura's end.
- Dragging him out at 70% (r10's check): about 1.6 s more walk-back damage
  for about 2.6 s of melee chase, and him out of the ranged's 30 yd reach.
- Focus from 80% at 25h (r22, reasoned): saves the free tank in about 2 of
  the 9 early deaths; killing the first Shambling before the second needs
  about 88% (answered by decision 277).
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

**Open questions** (round 25 has them in full, each recommended yes):

1. Keep polishing, the stuck rule waived for `winter adds` and `226 plague`
   in decision 177's form and kept for `add tank`.
2. Focus from 75% again at 25h (277's 25h back-out).
3. Focus from the pull kept at 25n (277's Berserk back-out wording fired,
   not its cause).
4. The fetch from AT's side kept at 25n (279's 25n back-out), the next
   round fixing the fetch run.

**Watch next:** nothing until the user answers; the next round judges against
round 25's verdicts.

## Round 25 (build `ba5375e96`)

**Read:** window reports `w163-the-lich-king-25n-job1.md` and
`w163-the-lich-king-25h-job2.md` (30 pulls each, all wipes; the first pulls
of r23 and r24). `--guide`, `--focus`, `--shamblings`, `--plague`,
`--shockwave` and `--phases` on all 60. Scratch: Berserk (47008) in the 25n
traces; positions round the free tank's Shockwaves within 10 yd of him in
iccn4, 5, 18 and 21; Shambling kill times by summon order; deaths under Z
800 in iccn25 and iccn28.

**Deaths** (`251390026` in brackets): 25n his melee 229 (189), Soul Shriek
178 (172), Raging Spirit melee 155 (198), Infest 88 (63), Shockwave 85
(121), Shambling melee 59 (79), median 6:53 (5:45); phase two in 28 (28),
second winter 3, phase three 1, medians 67-69% (69-70%). 25h Shambling melee
352 (345), Shockwave 278 (290), ghoul melee 136 (72), his melee 108 (138),
Infest 86 (30), median 4:51 (4:00); every pull ends in phase one (first
winter in 3), medians 82-84% (71-72%), best 71% (69%).

**Stop rules:** stuck (State). No code change; the back-outs that fire undo
user decisions, so they go to the user (questions 2-4).

**Verdict on r23** (the push lead): works. 25n `winter adds` 18 to 4 of 28
(target under 9), none first seen within 1 s of a winter start, so neither
back-out fires; 25n Infest deaths 88 (back-out 125). The 4 (iccn2, 7, 17,
30): holds from 70.7-72% with the next summon due, then his drain carried
him through 70% 11-34 s after that Shambling emerged (iccn17: hold 3:12 at
72.0%, Shambling 748 first seen 4:17.5 at 70.1%, winter 4:33.6). `add tank`
25n 15 (target under 10, 16).

**Verdict on r24:**

- 277: 25n a Shambling alive at the next emerge 31 of 89 gaps to 5 of 103;
  first winter in 28 of 30 at a median 4:08 (3:37); `277 focus` PASS in 30.
  Back-out wording fires (a pull met Berserk): iccn13 and iccn19 cast it at
  15:00, after 9:57 and 9:35 in phase two, the first winter on time (4:04,
  4:16). 25h: alive at the next emerge 81 of 97 to 75 of 112, `add tank`
  30: back-out fires (over half, `add tank` not under 25). A 25h Shambling
  under focus dies a median 65 s after its first victim (first summon; 60
  s second, 74 s third), so the focus can't end the overlap; it took the
  damage off him and the ghouls (`ghouls` 17 misses, ghoul melee 72 to
  136). `277 focus` 25h fails 5 (icch2, 7, 10, 25, 28: 24-49%).
- 278: works. Far first-two plagues onto nobody 28 of 29 (25n), 26 of 27
  (25h); Necrotic Plague deaths 6 at each (back-out 15). First two onto a
  member 7 (3) at 25n, 3 (3) at 25h.
- 279: 25h free tank casts within 10 yd of him past 90° off the line to AT
  6 of 16 to 2 of 9, hits past the victim 34 to 13, deaths 31 to 12: holds.
  25n deaths there 1 to 12: back-out fires (over 5). iccn18 2:40.3 (4
  died): Shambling 714 left him at (162°, 15.1) for the free tank at AT,
  whose fetch began at the cast; the tank ran from (143°, 26.4) to (153°,
  18.5) during it, past the Shambling at (148°, 21.4): the fetch note ended
  within 5 yd, the run went on, the cone faced 180° off the line to AT.
  iccn5 5:02.3 (5 died): the same run, (141°, 29.7) to (185°, 24.5) past
  the Shambling at (175°, 24.2), onto squares 1 and 3. iccn21 0:37.6 (2)
  and iccn4 2:41.5 (1): cones at AT as planned, the dead melee inside the 2
  yd boundary (iccn21's Shambling at (205°, 12.6), so its line to AT also
  crossed the holder at L1, who lived).

**Mechanics missed:** State's open failures; against `251390026`: `winter
adds` 18 to 4, `231 inferno` 14 to 5, `233b burst` 17 to 10, `valkyr
split` 6 to 15, `ghouls` 10 to 17, `reaper cover` 5 to 10, `enrage` 21 to
26, `healer split` 22 to 18, the rest within 3.

**Picked:** none (stuck).

**For later:** the fetch run (end the walk, not only the note, once the
fetch ends within 5 yd, or re-aim it at the Shambling's current spot); the
second winter's falls (State, fight model; `232 spurs` passed iccn28 with
11 fallen).

**Next window:** none needed for this round: nothing changed.

**Questions** for the user:

1. **Keep polishing the Lich King?** I recommend yes, with the stuck rule
   waived for `winter adds` and `226 plague` the way decision 192 waives it
   for `add tank`, and that waiver kept. The loop stopped because two
   mechanics picked in three rounds are still missed: a Shambling alive
   when the first winter starts (4 of 28 25N pulls, 18 before round 23) and
   a plague not ending on an add or on nobody (42 of 60). The 4 Shamblings
   share one cause: the raid stopped hitting him at 70.7-72% to wait for
   the next Shambling, and the damage still landing on him (DoTs, pets, the
   holder) took him through 70% 11-34 s after it came out, before the raid
   could kill it (a median 39-45 s).
2. **Start the Shambling focus at 75% again on 25H?** I recommend yes:
   round 24's condition for going back fired. On 25H the whole raid needs a
   median 60-86 s to kill each Shambling, and one comes every 60 s, so
   focusing from the pull still left one alive when the next came out in 75
   of 112 cases (81 of 97 before), and the free tank died under two in all
   30 pulls. Meanwhile his lowest health went from 71-72% to 82-84% and no
   pull reached the first winter (3 before).
3. **Keep the focus from the pull on 25N?** I recommend yes. Round 24's
   condition for going back fired there too, as iccn13 and iccn19 reached
   Berserk at 15:00. But both reached the first winter on time (4:04, 4:16;
   median 4:08) and met Berserk after nearly 10 min of phase two with a
   thinned raid. On 25N the focus works: a Shambling still alive when the
   next came out fell from 31 of 89 cases to 5 of 103.
4. **Keep the free tank fetching from AT's side (decision 279) on 25N?** I
   recommend yes, with the next round fixing the fetch walk. On 25N,
   Shockwaves from its Shambling within 10 yd of him killed 12 (1 before;
   round 24's limit 5). 9 came from two casts (iccn18 2:40, iccn5 5:02): the
   tank ran from AT to a spot beside where the Shambling had stood, the
   Shambling walked to meet it, the run carried the tank past it, and the
   cone turned onto the players by him and on the squares. The other 3 were
   melee inside the Shambling's 2 yd boundary. On 25H the rule works: hits
   there fell from 34 to 13.

Shared code: none.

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
and `--infest`; `--guide` judges the video guide's tactics), tests in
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

**Fight model** (builds `71cd04ca2` to `72e8bfe59`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (160°, 24)
  8.4 yd from him. Ghouls spawn beside him (155-205°, 20-24 yd) at 10 s then
  every 30 s; Shamblings spawn in front of him (median 1.2° off his facing,
  90th percentile 41°), 1-30 yd out (median 15.6), at about 0:16, then every
  60.4-61.1 s: up to about 34 yd from AT at 25n, 44-57 yd at 25h once traps
  move him. Each is in zone combat from its spawn, passive 5 s, then attacks
  its top threat, else a random non-tank. A ghoul wave emerges about 5 s
  before each Shambling.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. 25h
  never leaves phase one, with the buff too (median wipe 4:18, him at a
  median 80%, `72e8bfe59`); the first tank dies at a median 2:59, the holder
  first in about 20 of 30 pulls, and most Shockwave and Shambling deaths
  follow.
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
- `lk.line` leaks: pets, Death and Decay, Starfall and procs; about 0.035% a
  second over long holds, 0.15-0.2% while pushed (`f12edcb70`).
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
  hold at 42 yd, inside Remorseless Winter's 45 yd (108 deaths at 25n on
  `f1cd37a61`). Reached in 1 of 60 pulls on `72e8bfe59`.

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

**Open failures**, ranked by pulls missed on `72e8bfe59`:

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
- r3 (decision 11): DPS kill each held Shambling; a per-Shambling brake; every
  non-holder off him at 72% while one lives. r4: killable once held; melee
  out of its 2 yd boundary.
- r5, r6: winter healers first in the tank cluster; DPS brake on held spirits
  and take one only once settled 3 s. Works.
- r7 (decision 33): phase two's leftover spirit 16 yd north of the free
  tank's spot. Partial in B.
- r8: Misdirection and Tricks only on the holder. r9 (decision 47): phase one
  shields before each Infest. Work.
- guide (decision 62): Enrage stuns and Tranquilize, reaper swap and
  external, a raid cooldown per Infest, a non-paladin holder, the Val'kyr
  split and 41% push, phase three 32 yd out, lust again in phase three.
- r10 (decisions 86-97, 114, 123): soulstones, nitro, valkyr drag, edge
  casters.
- r11: AoE taunts never with him in reach; the holder's area damage held near
  a Shambling it may pull; braked pets moved off; raid healers yield to group
  heals. Works.
- r12: Defile pre-spread (decision 146); only instant stuns on an Enrage cast.
- r13: the free tank's reach, tank forms from the intro, the line wait. r14:
  a trap-fouled free tank re-latches within 27 yd of its reach Shambling.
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

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2, reasoned): the 3 s aura fades first,
  and a taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): spells in flight, procs and
  DoTs carry a braked DPS past 130% by the taunt aura's end.
- Dragging him out at 70% (r10's check): about 1.6 s more walk-back damage
  for about 2.6 s of melee chase, and him out of the lattice's 30 yd reach.
- Holding `lk.line` before every due Shambling (r11, reasoned): it would stop
  the pushes that took him through 70% before the fourth one; r13 holds only
  a push its measured rate can't finish.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), loop order, two tanks only (7), druids Innervate healers (8),
DPS kill each Shambling once the add tank holds it, him above 70% while one
lives (11), phase two's leftover spirits 12+ yd north of the spare tank's
spot (33), Infest shields in phase one (47), five healers at 25 (61), the
video guides (62), every difficulty and size unless heroic only (30); 86,
87, 88, 91, 92, 95, 96, 97, 114, 123; the Defile pre-spread (146); the new
holder's spirits at the leftover spot (159); chasers in reach prespread
(173); Pain Suppression and Guardian Spirit held for Soul Reaper from the
first winter (174, 190); kept as they are: 90 (no Anesthetic Poison), 93 (no
Infernal), 94 (Vile Spirits extras wait), 119 (loose centre stack), heroic
phase one (206); the stuck rule waived for `add tank` and `enrage`, melee
out of a held Shambling's cone and the free tank's dodge outward (192); the
cover hunter (200); the free tank fetches a Shambling over 8 yd off (218);
r19's polish: the holder's defensives from about 70%, externals on it under
about 60%, Beacon kept on the holder with paladin heals on the free tank and
Infested members, Anti-Magic Shell and Shadow Ward on Infest. Every mechanic
is polished until bots do it in every pull, not some.

**Open questions** (recommendation after each):

1. The second winter (108 Remorseless Winter deaths at 25n on
   `f1cd37a61`): reached in 1 of 60 pulls on `72e8bfe59`. Recommended:
   defer until phase two holds again.

**Watch next** (the window after r19):

- 25h `--shockwave`: free tank casts more than 8 yd off near 0 (15, 28
  dead), `addtank fetch` walks where one stalls; Shockwave deaths below 252;
  melee hits within 8 yd of a Shambling beside a trap near 0.
- 25h `--tanks`: Beacon time on the holder well above the free tank (4,437 s
  and 2,419 s); externals on the holder well above 12; holder buttons from
  70%; the first tank death later than 2:59, holder deaths below 75.
- `--infest`: members warded at each landing, hit or not (0 of 16,306
  hits); 25n Infest deaths below 251.
- No worse: 25h `enrage` 18, Shambling melee 318, his median lowest 80%;
  `healer split` 2 and 6, `add tank` 6 at 25n.

## Round 19 (build `72e8bfe59`)

**Read:** `w154-the-lich-king-25n-job5.md` and `w154-the-lich-king-25h-job6.md`
(30 pulls each, all wipes; 25h ran with decision 205's buff for the first
time, so it is not like-for-like with `eb505e4c1`), `--guide`,
`--shockwave`, `--adds` and `--tanks` on all 60 traces; scratch reads:
Shockwave deaths by victim duty before and after the first tank death, the
free tank's distance at each cast, melee hits within 8 yd of a Shambling
against `lk.boundary` and trap distances with a spot simulation, tank deaths
by role, externals by target, Beacon of Light time by role, wards at
Infest hits.

**Deaths by mechanic:** see State. Per pull, 25n: Infest 8.4, his melee 7.6,
Soul Shriek 6.8; 25h: Shambling melee 10.6, Shockwave 8.4, his melee 7.2.

**Stop rules:** not polished (no kill). Stuck waived for `add tank` and
`enrage` (192); r18 holds for its cause, so rounds go on. `add tank`
picked: decision 218 asks for it and its other causes are bugs.

**Verdict on r18** (decision 200; before, `eb505e4c1`): holds.

- 25h open Enrages with every living hunter past 35 yd: A 1 (icch10 1:12,
  47 and 40 yd), B 1 (icch5 2:30), C 0; 2 of 28 (13 of 29). 18 had every
  hunter dead; 8 a living one within 35 yd (icch17, icch21 twice, icch26,
  icch28, icch3, icch4, icch7), not root-caused.
- `lk.stand cover`: a median about 24 yd, 91-97% of seconds within 30 yd,
  for every hunter in every pull.
- Second Tranquilizing Shots on one Enrage: 0 at 25n, about 1 at 25h
  (icch19: 6 shots, 5 Enrages); 29 of 51 and 15 of 68 before.
- 25h `enrage` 18 (16): longer pulls (median 4:18, 2:45) with more Enrages,
  most open ones after the hunters died. 25n `enrage` 1 and `add tank` 6 no
  worse.

**Failures and causes:**

- `add tank` 25h, 28 of 30. Shockwave deaths past the victim by its duty,
  before or after the first tank death: free tank before 64 (191 casts),
  after 16; holder after 36; non-tank before 23, after 64; other 14.
  1. 15 free tank casts more than 8 yd off its Shambling killed 28, 22
     before any tank died (icch21 2:24 19.5 yd, 7; icch25 2:37 29.8 yd, 7;
     icch20 2:18 10.1 yd, 3; icch3 3:02 12.3 yd, 3); 25n 1 (iccn7, 11.2 yd,
     no hit). The free tank stayed at AT: decision 218.
  2. 46 of 47 melee hits within 8 yd of a Shambling came with `lk.boundary`
     `none` and a trap within 15 yd, typically L1's about 9 yd off. icch4
     1:03.8: Shambling at (163°, 19.7), free tank 3.3 yd off, six melee
     between them for over 3 s; the trap at (180°, 12) lived 0:17-1:17 and
     the pull's first boundary note came at 1:17.3. `UpdateBoundary`
     (`Jobs/LichKingWalks.cpp`) tried only 4 yd back-half spots, all inside
     the trap's 11 yd. Simulated: 38 of 47 solvable with 4-4.5 yd rings at
     75°, 42 with an 8 yd ring; 13 had a 4 yd back spot yet no step,
     unexplained.
  3. After the first tank death Shamblings run loose on non-tanks. Tanks:
     holder first in about 20 of 30, holder 75 deaths, free 23; externals
     to non-tanks 106, the holder 12; buttons only under 40%; Beacon on the
     free tank in 47 of 124 applications (icch21 347 s on it, 0 on the
     holder): the bots don't keep it on the holder. The agreed polish.
- Infest: 0 of 16,306 hits on a member with Anti-Magic Shell or Shadow Ward.
- Not re-read: `ghouls`, `holder adds`, `healer split`, the Val'kyr checks,
  `edge casters`, 25n Soul Shriek and Infest.

**Fix:**

- Decision 218: `FetchShambling` (`Jobs/LichKingStands.cpp`) gives the free
  tank its own Shambling over 8 yd off (not within 2.5 yd of C); `StandFor`
  sends it 2.5 yd past it from C, within 27 yd of the taunt's Shambling,
  latched (`LkBotState::fetchAdd`) until within 5 yd and the Shambling not
  stunned or rooted; `lk.stand` `addtank fetch`.
- `UpdateBoundary`: rings in turn, the first with a spot wins: 4 yd, the
  bot's melee reach less 0.5, at 90° off the victim bearing, both at 75°,
  then 8 yd at 90° and 75°.
- `Jobs/LichKingTanks.cpp`: the holder's buttons and human call under 70%;
  `AssignReaperExternal` also takes a holder under 60% with no Soul Reaper,
  Hand of Sacrifice only from the first winter.
- `Jobs/LichKingHealers.cpp`: `GetLkBeaconTarget` (row `icc lich king
  beacon`, +1.75) keeps paladin healers' Beacon on the holder, `IsLkBeaconHeld`
  blocks the class beacon nodes; a paladin tank healer with it there heals
  the free tank or Infested members first (`BeaconFeed`).
- `GetLkInfestWard` (`Jobs/LichKingInfest.cpp`, row `icc lich king infest
  ward`, +9.75): Anti-Magic Shell in the Infest cast (tank DKs phase one
  only), Shadow Ward in phase one's window or phase two's cast.
- Reader: `--shockwave` far free tank casts and fetch walks, `--tanks`
  externals by target and Beacon time by role, `--infest` warded; tests.

Shared code: none.

**Next window should show:** see Watch next.

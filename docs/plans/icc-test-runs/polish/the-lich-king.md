# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers.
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
cause, and stop once one fails. `add tank` picked in r13-r15 and r17.

**Fight model** (builds `71cd04ca2` to `ab30657c7`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (160°, 24)
  8.4 yd from him. Ghouls spawn beside him (155-205°, 20-24 yd) at 10 s then
  every 30 s; Shamblings spawn in front of him (median 1.2° off his facing,
  90th percentile 41°), 1-30 yd out (median 15.6), at about 0:16, then every
  60.4-61.1 s: up to about 34 yd from AT at 25n, 44-57 yd at 25h once traps
  move him. Each is in zone combat from its spawn, passive 5 s, then attacks
  its top threat, else a random non-tank. A ghoul wave emerges about 5 s
  before each Shambling. The fourth spawns at 3:16-3:21.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. At 25h
  the raid never leaves phase one (median wipe 2:51, him at a median 89%);
  the first Shambling often still lives at the second spawn, and the raid
  falls apart from about 1:20 (second Shambling, the 1:15 and 1:38 Infests,
  tank deaths).
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits a 104° cone (90° at 10n) out to about 20 yd
  plus anyone within 2 yd of its centre; against its snapshot facing hits
  land within 52° (r17). A victim change mid-cast turns the cone. At 25h
  melee stand in front of a held one, since the trap guard drops set-behind
  within 20 yd of a trap (r17). A stun cancels its 1 s Enrage cast; a
  completed cast first shows gone in the snapshots at 1,014 ms or later, and
  one stunned in its last 300 ms can too. Holy Wrath travels 20 yd/s. At AT a
  Shambling is in reach of the holder's area damage and of an area taunt
  aimed at it, which also takes him; r11 holds both. The free tank's death
  turns its Shambling onto the holder within 0.1 s.
- Tranquilize calls only a hunter in reach with the shot ready; at 25h
  hunters stand 33-56 yd from a Shambling 26-36 yd out from C (r17).
- Shadow Traps (25h) land within 2-6 yd of AT or the free tank's reach spot
  in about one pull in four. Anyone within 10.5 yd dodges, forced and
  interrupting; since r15 walks keep out, but a dodge or re-latch could put
  the free tank inward of its Shambling (r16, r17).
- Infest lands at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one, 14.0k
  a member at 25h (a non-tank has 26-34k); its ticks kill cloth in about 5 s
  unless group heals clear it (25n, `f1cd37a61`: 1.3% of those hit died with
  four healers alive, 25.5% under r10's split heals).
- `lk.line` leaks: pets, Death and Decay, Starfall and procs took him up to 2%
  while it held on `f094c7a60`; about 0.035% a second over long holds on
  `f12edcb70`, 0.15-0.2% while pushed.
- At 25n each winter a Raging Spirit (2.66M) spawns every 20 s; DPS wait until
  it has stood 3 s at a tank (r6); a killed one lives a median 36-40 s. Soul
  Shriek turns on the raid wherever a spirit tank walks through its spirit.
  Phase two opens with the raid walking in from the Quake hold (38 yd) past
  the free tank, whose leftover spirit follows it in to (4°, 20) and Shrieks
  at it, across the walkers (r16). After a phase two role flip the new
  holder's spirits leave it after a median 1.0 s, 90th percentile 12.0 s.
- Defile: 38 s after each Quake, then every 32.5 s; a Val'kyr wave (20 s
  after the first Quake, then every 45 s) within 5 s of it moves one of them
  5 s past the other. The first Defile lands while the first wave still
  carries. Heroic Harvest Souls cancels it; the return recasts it at once.
- Externals: the first Soul Reaper comes about 100 s after the first winter
  starts; Guardian Spirit and Pain Suppression have 3 min cooldowns, and
  phase one spends 3 and 2 (25n, `ab30657c7`).
- The second winter: the ring is down until its cast, so the winter stands
  hold at 42 yd, inside Remorseless Winter's 45 yd (108 deaths at 25n on
  `f1cd37a61`). Nitro Boosts can't fix it. Reached in 1 of 60 pulls on
  `ab30657c7`.
- Tank forms: his hits on a warrior holder without Defensive Stance run
  53-72k against 58.7k health, 41-45k with it.

**Compositions on `ab30657c7`** (10 pulls each, all wipes, 0 clean; best and
median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase two 10, best 52%, median 68% | phase one only, 85%, 89% |
| B | phase two 10, best 49%, median 68% | phase one only, 87%, 89% |
| C | phase two 10 (one to the second winter), best 39%, median 68% | phase one only, 87%, 89% |

25n deaths: Soul Shriek 247, his melee 221, Infest 184, Raging Spirit melee
159, Shambling melee 28, Shockwave 27, Ice Burst 19, Remorseless Winter 14,
Soul Reaper 14, Defile 14; median wipe 5:49. 25h: Shambling melee 289,
Shockwave 228, his melee 225, ghoul melee 121, Infest 107; median 2:51.

**Open failures**, ranked by pulls missed on `ab30657c7`:

1. `add tank` 27 of 30 at 25h (A 10, B 8, C 9): melee in a Shambling's cone
   or 2 yd, the free tank inward of its Shambling (r17 fix). 6 at 25n:
   Shamblings alive into the winter hit melee at the spirit stands.
2. `enrage` 22 of 30 at 25h (A 9, B 8, C 5), 2 at 25n; 26 of 31 open ones
   after more than 5 deaths, 5 with both hunters out of reach (question 2).
3. `ghouls` 18 of 30 at 25h.
4. `healer split` 12 at 25h (A 6, B 5, C 1), 1 at 25n.
5. `valkyr drag` 11 of 29, `valkyr drops` 8 of 30, `valkyr split` 8 of 26;
   not root-caused.
6. `holder adds` 5 and 3; `winter adds` 4 of 30.
7. `defile spread` 5 of 21; `reaper cover` 3 of 17; `reaper swap` 2 of 14;
   `edge casters` 1 of 14; iccn24 alone: `edge walk`.
8. No guide line: 25n Soul Shriek 247 (r16's causes), his melee 221, Infest
   184, Raging Spirit melee 159.

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first.
  Works.
- r2: the free tank's emerge taunt in the last 1.5 s; ghouls spared its taunt
  55.5-63 s after the last Shambling. Works at 25n and for 25h's first.
- r3 (decision 11): DPS kill each held Shambling; a per-Shambling brake; every
  non-holder off him at 72% while one lives. Works at 25n.
- r4: a Shambling killable once held; melee out of its 2 yd boundary. Works;
  the cone in front stayed open (r16).
- r5: winter healers first in the tank cluster; DPS brake on held spirits.
- r6: DPS take a spirit only once settled 3 s. Works.
- r7 (decision 33): phase two's leftover spirit 16 yd north of the free
  tank's spot; melee behind their spirit. Works in A and C, partial in B.
- r8: Misdirection and Tricks only on the holder. Works.
- r9 (decision 47): phase one shields before each Infest. Works.
- guide (decision 62): Enrage stuns and Tranquilize, reaper swap and
  external, a raid cooldown per Infest, a non-paladin holder, the Val'kyr
  split and 41% push, phase three 32 yd out, lust again in phase three. On
  `ab30657c7`: infest cover, tanks and lust everywhere, reaper swap 12/14,
  valkyr split 18/26, valkyr drops 22/30.
- r10 (decisions 86-97, 114, 123): soulstones, nitro and valkyr drag
  (`f094c7a60`) work; edge casters 13/14 on `ab30657c7`.
- r11: AoE taunts never with him in reach; the holder's area damage held near
  a Shambling it may pull; braked pets moved off; raid healers yield to group
  heals. Holder adds and 25n add tank work.
- r12: Defile pre-spread (decision 146); only instant stuns on an Enrage cast.
- r13: the free tank's reach, tank forms from the intro, the line wait. Works
  at 25n (add tank 24/30 on `ab30657c7`, the misses in the winter).
- r14: a trap-fouled free tank stand re-latches within 27 yd of its reach
  Shambling; reader `enrage` and `holder adds` rules. Partial: the free tank
  is the first victim more often, add tank unchanged.
- r15 (decisions 159, 173, 174), on `347e9b710`: trap walks (fresh dodges
  5,647 to 1,883), Defile spread (16/20 from 12/24) and 174 work; 159
  partial (new holder's spirits off after a median 1.0 s, 1.7 before).
- r16 (decision 190), verdict on `ab30657c7`: holds. Bot Guardian Spirit and
  Pain Suppression in the first winter before the first Soul Reaper 0 and 0
  (9 and 5); reaper cover 14/17 (10/15). Raging Spirit melee 159 (133) and
  Soul Reaper deaths 14 (11) rose, not traced to it.
- r17 (decision 192): melee DPS step out of any Shambling's cone as well as
  its 3 yd; the free tank's trap dodge and re-latch keep outward of the
  Shambling it holds. Verdict pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (r2, reasoned): the 3 s aura fades first,
  and a taunt only matches top threat, so healing threat retakes it.
- A threat brake alone against spirit flips (r5): the taunt matches only the
  threat DPS built before it, and spells in flight, procs and DoTs carry a
  braked DPS past 130% by the aura's end.
- Dragging him out at 70% (r10's check): about 1.6 s more walk-back damage
  for about 2.6 s of melee chase, and him out of the lattice's 30 yd reach.
- Holding `lk.line` before every due Shambling (r11, reasoned): it would stop
  the pushes that took him through 70% before the fourth one; r13 holds only
  a push its measured rate can't finish.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off, loop order,
two tanks only (7), druids Innervate healers (8), DPS kill each Shambling once
the add tank holds it, him above 70% while one lives (11), phase two's
leftover spirits held 12+ yd north of the spare tank's spot (33), Infest
shields in phase one (47), five healers at 25 (61), the video guides folded
in (62), every difficulty and size unless heroic only (30); r10's set: 86,
87, 88, 91, 92, 95, 96, 97, 114, 123; the Defile pre-spread (146); the new
holder's spirits at the leftover spot (159); chasers in reach prespread
(173); Pain Suppression and Guardian Spirit held for Soul Reaper from the
first winter (174, 190); kept as they are: 90 (no Anesthetic Poison), 93 (no
Infernal), 94 (Vile Spirits extras wait), 119 (loose centre stack, 13 spots
6 yd apart); the stuck rule waived for `add tank` and `enrage`, melee out of
a held Shambling's cone and the free tank's dodge outward (192). Every
mechanic is polished until bots do it in every pull, not some.

**Open questions** (recommendation after each):

1. The second winter (108 Remorseless Winter deaths at 25n on
   `f1cd37a61`): reached in 1 of 60 pulls on `ab30657c7`. Recommended:
   defer until phase two holds again.
2. (r17) Hunters into Tranquilizing Shot's reach at 25h? Why it matters:
   `enrage` fails 22 of 30 there, and an open Enrage triples a Shambling's
   swing. In 5 early open ones both hunters lived 33-56 yd from a Shambling
   26-36 yd out from C (ranged stand on the R1 lattice, across C from AT),
   so none was called. Recommended: while a Shambling lives in phase one,
   the hunter bot nearest it keeps within 30 yd of it on its C side, behind
   the cone, then returns to its node. Lattice nodes nearest AT can't reach
   one 36 yd out.

Answered: question 2 plan decision 200 (yes).

**Watch next** (the window after r17):

- 25h `--shockwave`: free tank hits past the victim in the cone within 8 yd
  near 0 (45 melee on its own Shambling on `ab30657c7`) and inside another
  Shambling's 2 yd down (16); `lk.boundary` cone steps present; the free
  tank's casts turned past 45° fewer than 23 of 108.
- 25h `add tank` below 27/30 and Shockwave deaths below 228, with Shambling
  melee (289), the Shamblings killed and his lowest point (median 89%) no
  worse: the step must not cost the adds their DPS.
- 25n `add tank` (24/30), Shockwave deaths (27) and the rest no worse.

## Round 17 (build `ab30657c7`)

**Read:** `w152-the-lich-king-25n-job5.md` and `w152-the-lich-king-25h-job6.md`
(30 pulls each, all wipes), `--guide` on all 60 traces; scratch reads: every
Shockwave hit past its victim by the victim's `lk.tank` duty, the hit
member's role and pick, its distance and angle off the Shambling's snapshot
facing, and a trap dodge in the 6 s before; the free tank's casts by the
cone's turn off the line out from C; tracks round icch7 0:38, icch9 1:38 and
icch19; open Enrages with both hunters' distance to the Shambling and the
`lk.enrage` call; bot externals by phase before the first Soul Reaper.

**Deaths by mechanic:** see State.

**Stop rules:** not polished (no kill). `add tank` (r13-r15) and `enrage`
(guide, r12, r14) meet the stuck rule; plan decision 192 waives it for both.
`add tank` is picked; `enrage`'s open cause needs hunters moved, a plan
change (question 2).

**Verdict on r16** (decision 190; 25n pass A/B/C; before, `347e9b710`):
reaper cover fails 3/0/0 of 17 (4/0/1 of 15); bot Guardian Spirit and Pain
Suppression in the first winter before the first Soul Reaper 0 and 0 (9 and
5), phase one 3 and 2. Holds. Raging Spirit melee 159 (133) and Soul Reaper
deaths 14 (11) rose; no trend read ties them to it.

**Failures and causes:**

- `add tank` 25h, 27 of 30 (A 10, B 8, C 9; 28 on `347e9b710`): 205
  Shockwave hits past the victim, 199 died. By the victim's duty at the
  landing: free tank 101 (melee on its own Shambling in the cone 45, mostly
  3.3-4.7 yd at the first Shockwave about 0:37-0:38; melee on another
  Shambling 25, 16 inside its 2 yd; melee on him 5; healers and ranged 19),
  non-tank 74 (healers 34, ranged 17, melee on him 19), holder 20, stand-in
  10. Against the snapshot facing every hit lands within 52° but one at 55°
  and one at 60°: the 104° fallback cone. Causes:
  1. Melee stand in front of a held Shambling at 25h only: block `icc lich
     king trap guard` (`IsLkTrapNear`) drops set-behind within 20 yd of a
     trap, which only heroic has; at 25n no melee died so.
  2. `UpdateBoundary` (`Jobs/LichKingWalks.cpp`) moved a bot only inside 3
     yd of its pick Shambling (else the nearest), never out of a cone, off
     another Shambling, or with him as its pick. icch9 1:38: two Shamblings
     on the free tank, 7 melee inside the other's 2 yd; icch19 alike.
  3. The free tank's casts: 85 within 45° of the line out from C (17 with
     hits), 14 at 45-90° (5), 9 past 90° (3); half of those past 45° had a
     trap dodge in the 6 s before. icch7: the trap sweep put the tank at r
     13.4, inward of its Shambling at r 15.9; the 0:38 Shockwave killed 12.
     `SweepAround` and the trap dodge took the nearest clear spot on any side.
- `add tank` 25n, 6 of 30: Shamblings alive into the winter or the Quake hit
  melee at the spirit and leftover stands (iccn4 and iccn14 inside 2 yd,
  iccn18 in the cone at 17-19 yd): a `winter adds` cause, not phase one's.
- `enrage` 25h, 22 of 30 (A 9, B 8, C 5): 31 open, 26 after more than 5
  deaths. In the other 5 (icch13, 25, 28, 4, 27) both hunters lived 33-56 yd
  from a Shambling 26-36 yd out from C, and `AssignTranquilize`
  (`Jobs/LichKingControl.cpp`) calls only a hunter in reach with the shot
  ready, so none was called. A fix moves hunters: question 2.
- Not re-read: `ghouls` (18 at 25h), the Val'kyr checks, `healer split` (12
  at 25h), `defile spread`, 25n Soul Shriek (Round 16's cause stands).

**Fix** (decision 192, `add tank`):

- `Jobs/LichKingWalks.cpp` `UpdateBoundary`: any Shambling with a victim
  fouls a melee DPS bot that isn't it inside 3 yd (`step`) or within the
  bot's melee reach plus 2 yd and 60° of its bearing to the victim (`cone`),
  held to 3.5 yd and 70°; the bot walks to the nearest back-half spot of its
  pick (4 yd from a Shambling, its melee reach less 2 yd from him) no
  Shambling fouls, a fouled one only when its own Shambling fouls it.
  `lk.boundary` writes `step` or `cone` with the fouling Shambling
  (`State/LichKingTick.cpp`, `State/LichKingState.h`).
- `Jobs/LichKingTraps.cpp`, `Jobs/LichKingStands.cpp`, `FacesOutward` in
  `Jobs/LichKingCommon.cpp`: while a Shambling is on the free tank, its trap
  dodge and stand sweep first take spots within 45° of the line out from C
  through it; a swept spot past 70° is retried each second.
- Reader: `--shockwave` sums the hits by the victim's `lk.tank` duty (cone
  hits split at 8 yd), sorts the free tank's casts by the cone's turn off
  the line out from C, and counts `lk.boundary` steps by rule; tests.

Shared code: none.

**Next window should show:** see Watch next.

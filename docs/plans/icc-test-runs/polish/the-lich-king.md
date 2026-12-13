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
cause, and stop once one fails. `add tank` picked in r13-r15 and r17,
`enrage` in r18.

**Fight model** (builds `71cd04ca2` to `eb505e4c1`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (160°, 24)
  8.4 yd from him. Ghouls spawn beside him (155-205°, 20-24 yd) at 10 s then
  every 30 s; Shamblings spawn in front of him (median 1.2° off his facing,
  90th percentile 41°), 1-30 yd out (median 15.6), at about 0:16, then every
  60.4-61.1 s: up to about 34 yd from AT at 25n, 44-57 yd at 25h once traps
  move him. Each is in zone combat from its spawn, passive 5 s, then attacks
  its top threat, else a random non-tank. A ghoul wave emerges about 5 s
  before each Shambling. The fourth spawns at 3:16-3:21.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. At 25h
  the raid never leaves phase one (median wipe 2:45, him at a median 88%);
  the first Shambling often still lives at the second spawn, and the raid
  falls apart from about 1:20 (second Shambling, the 1:15 and 1:38 Infests,
  tank deaths). The first tank dies at a median 1:33; 113 of 139 Shockwave
  hits past the victim came after it (`eb505e4c1`).
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits a 104° cone (90° at 10n) out to about 20 yd
  plus anyone within 2 yd of its centre; against its snapshot facing hits
  land within 52° (r17). A victim change mid-cast turns the cone. The free
  tank never walks to its Shambling: one stunned on its walk in Shockwaves
  the tank from 8.8-18.4 yd across whoever stands between (r18). A stun
  cancels its 1 s Enrage cast; a completed cast first shows gone in the
  snapshots at 1,014 ms or later, and one stunned in its last 300 ms can
  too. Holy Wrath travels 20 yd/s. At AT a Shambling is in reach of the
  holder's area damage and of an area taunt aimed at it, which also takes
  him; r11 holds both. The free tank's death turns its Shambling onto the
  holder within 0.1 s.
- Tranquilizing Shot (19801): 35 yd, 8 s cooldown, flies at 40 yd/s; the
  core refuses it (TOO_CLOSE) within the target's melee range, seen at 4 yd.
  At 25h the ranged lattice leaves hunters 33-57 yd from a Shambling 26-36
  yd out from C (r17, r18).
- Shadow Traps (25h) land within 2-6 yd of AT or the free tank's reach spot
  in about one pull in four. Anyone within 10.5 yd dodges, forced and
  interrupting (walks keep out since r15).
- Infest lands at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one, 14.0k
  a member at 25h (a non-tank has 26-34k); its ticks kill cloth in about 5 s
  unless group heals clear it (25n: 1.3% of those hit died with four
  healers alive, 25.5% under r10's split heals).
- `lk.line` leaks: pets, Death and Decay, Starfall and procs; about 0.035% a
  second over long holds, 0.15-0.2% while pushed (`f12edcb70`).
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
  `f1cd37a61`). Nitro Boosts can't fix it. Reached in 0 of 60 pulls on
  `eb505e4c1`.
- Tank forms: his hits on a warrior holder without Defensive Stance run
  53-72k against 58.7k health, 41-45k with it.

**Compositions on `eb505e4c1`** (10 pulls each, all wipes, 0 clean; best and
median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase two 10, best 59%, median 66% | phase one only, 84%, 88% |
| B | phase two 10, best 59%, median 68% | phase one only, 86%, 89% |
| C | phase two 10, best 59%, median 68% | phase one only, 86%, 89% |

25n deaths: his melee 234, Infest 224, Soul Shriek 210, Raging Spirit melee
139, Shockwave 49, Shambling melee 30, Ice Burst 17, Soul Reaper 17; median
wipe 5:58. 25h: Shambling melee 282, his melee 255, Shockwave 169, ghoul
melee 136, Infest 121; median 2:45.

**Open failures**, ranked by pulls missed on `eb505e4c1`:

1. `add tank` 25 of 30 at 25h (A 10, B 7, C 8): mostly the cascade after
   the first tank death; before it, the free tank far from its stunned
   Shambling (icch14, icch7; question 2). 6 at 25n: iccn17 alike, the rest
   in the winter and phase two.
2. `ghouls` 19 of 30 at 25h (A 6, B 7, C 6); not root-caused.
3. `enrage` 16 of 30 at 25h (A 4, B 5, C 7), 1 at 25n: 13 of 29 open with
   every living hunter past 35 yd (r18 fix), most others with hunters dead.
4. `valkyr split` 11 of 25, `valkyr drops` 9 of 30, `valkyr drag` 9 of 27;
   not root-caused.
5. `healer split` 9 at 25h (A 4, B 2, C 3), 4 at 25n.
6. `winter adds` 6 of 30; `holder adds` 4 and 1.
7. `defile spread` 4 of 21; `edge casters` 4 of 14; `reaper cover` 2 of 17;
   `reaper swap` 2 of 16.
8. No guide line: 25n his melee 234, Infest 224, Soul Shriek 210 (r16's
   causes), Raging Spirit melee 139.

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first.
  Works.
- r2: the free tank's emerge taunt in the last 1.5 s; ghouls spared its taunt
  55.5-63 s after the last Shambling. Works at 25n and for 25h's first.
- r3 (decision 11): DPS kill each held Shambling; a per-Shambling brake; every
  non-holder off him at 72% while one lives. Works at 25n.
- r4: a Shambling killable once held; melee out of its 2 yd boundary. Works.
- r5: winter healers first in the tank cluster; DPS brake on held spirits.
- r6: DPS take a spirit only once settled 3 s. Works.
- r7 (decision 33): phase two's leftover spirit 16 yd north of the free
  tank's spot; melee behind their spirit. Works in A and C, partial in B.
- r8: Misdirection and Tricks only on the holder. Works.
- r9 (decision 47): phase one shields before each Infest. Works.
- guide (decision 62): Enrage stuns and Tranquilize, reaper swap and
  external, a raid cooldown per Infest, a non-paladin holder, the Val'kyr
  split and 41% push, phase three 32 yd out, lust again in phase three. On
  `eb505e4c1`: infest cover, tanks and lust everywhere, reaper swap 14/16,
  valkyr split 14/25, valkyr drops 21/30.
- r10 (decisions 86-97, 114, 123): soulstones, nitro and valkyr drag
  (`f094c7a60`) work; edge casters 10/14 on `eb505e4c1`.
- r11: AoE taunts never with him in reach; the holder's area damage held near
  a Shambling it may pull; braked pets moved off; raid healers yield to group
  heals. Holder adds and 25n add tank work.
- r12: Defile pre-spread (decision 146); only instant stuns on an Enrage cast.
- r13: the free tank's reach, tank forms from the intro, the line wait. Works
  at 25n (add tank 24/30, the misses in the winter).
- r14: a trap-fouled free tank stand re-latches within 27 yd of its reach
  Shambling; reader `enrage` and `holder adds` rules. Partial.
- r15 (decisions 159, 173, 174): trap walks, Defile spread and 174 work;
  159 partial.
- r16 (decision 190): holds. Reaper cover 15/17 on `eb505e4c1`.
- r17 (decision 192), verdict on `eb505e4c1`: holds. 25h hits past the free
  tank's victim 28 (101), in its cone within 8 yd 4 (45); its casts turned
  past 45° 12 of 103 (23 of 108); Shockwave deaths 169 (228).
- r18 (decision 200): a cover hunter within 30 yd of each phase one
  Shambling, on its C side out of every cone; Tranquilize skips a hunter too
  close to shoot and keeps a call 1.5 s past the shot. Verdict pending.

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
a held Shambling's cone and the free tank's dodge outward (192); the hunter
nearest a phase one Shambling within 30 yd of it on its C side (200). Every
mechanic is polished until bots do it in every pull, not some.

**Open questions** (recommendation after each):

Answered: question 2 plan decision 218 (yes).

1. The second winter (108 Remorseless Winter deaths at 25n on
   `f1cd37a61`): reached in 0 of 60 pulls on `eb505e4c1`. Recommended:
   defer until phase two holds again.
2. (r18) Should the free tank walk to its Shambling when it stands more than
   8 yd off? Why it matters: a Shambling stunned or slowed on its walk in
   Shockwaves the tank from where it stands, across whoever is between. On
   `eb505e4c1` that was most Shockwave deaths before any tank died: icch14
   (17.5 yd, 8 died), icch7 (8.8 yd, 10 died), iccn17 (18.4 yd, 6 died).
   Recommended: yes, the free tank walks to within 5 yd of it, keeping
   outward of it from C as r17's dodge does, then back to AT with it.

**Watch next** (the window after r18):

- 25h `--adds`: `lk.stand cover` on a hunter in every pull with a phase one
  Shambling, median about 24 yd, 90% or more within 30 yd; open Enrages
  with every living hunter past 35 yd 0 (13 of 29 on `eb505e4c1`).
- Second Tranquilizing Shots on one Enrage near 0 (15 of 68 at 25h, 29 of
  51 at 25n); no call on a hunter within its Shambling's melee range.
- 25h `enrage` below 16/30, with Shockwave (169) and Shambling melee (282)
  deaths, the Shamblings killed and his lowest point (median 88%) no worse:
  a cover hunter must not stand in a cone nor cost the adds their DPS.
- 25n `enrage` (1/30), `add tank` (6/30) and the rest no worse.

## Round 18 (build `eb505e4c1`)

**Read:** `w153-the-lich-king-25n-job5.md` and `w153-the-lich-king-25h-job6.md`
(30 pulls each, all wipes), `--guide`, `--shockwave` and `--adds` on all 60
traces; scratch reads: Shockwave hits past the victim by duty and comp, the
first tank death against them, the free tank's distance to its Shambling at
each cast; every open Enrage with each hunter's distance and life, every
Tranquilizing Shot with its `lk.enrage` call, the caller's distance and a
second shot on the same Enrage.

**Deaths by mechanic:** see State. Per pull, 25n: his melee 7.8, Infest
7.5, Soul Shriek 7.0; 25h: Shambling melee 9.4, his melee 8.5, Shockwave
5.6.

**Stop rules:** not polished (no kill). Stuck waived for `add tank` and
`enrage` (192); r17 holds for its cause, so rounds go on. `enrage` picked:
decision 200 asks for it, and `add tank`'s open cause is a plan change
(question 2).

**Verdict on r17** (decision 192; before, `ab30657c7`): holds.

- 25h hits past the free tank's victim: A 12 (cone within 8 yd 1), B 14 (1),
  C 2 (2); all 28 (101), in that cone 4 (45), inside the 2 yd 2. Its casts
  turned past 45°: A 5 of 38, B 4 of 31, C 3 of 34 (23 of 108). Cone steps
  A 372, B 291, C 301. Holder hits 10 (20), stand-in 2 (10), non-tank
  victims 99 (74). Shockwave deaths 169 (228), Shambling melee 282 (289),
  `add tank` 25 (27), his median lowest 88% (89%): the adds kept their DPS.
- 25h free tank hits in the cone past 8 yd from the Shambling: 22, 19 of
  them from one it never reached (icch14 0:40 17.5 yd off, 9; icch7 1:26
  8.8 yd off, 10): question 2.
- 25n Shockwave 49 (27): iccn17 0:39 (B, free tank 18.4 yd off a Shambling
  stunned on its walk in, 6 died), the rest in the winter and phase two
  (iccn4, 5, 10, 21). Cone steps A 456, B 557, C 453. Not from r17.

**Failures and causes:**

- `enrage` 25h, 16 of 30 (A 4, B 5, C 7): 29 open Enrages. 82 of 83
  Tranquilizing Shots (25h) and 78 of 80 (25n) came from the `lk.enrage`
  call, so the call decides them.
  1. 13 of 29 (icch24, 13, 28, 12, 19, 15, 11, 6) with every living hunter
     39-57 yd off: ranged stands come from the lattice alone (`StandFor`,
     `Jobs/LichKingStands.cpp`), and `TranquilizeKnown`
     (`Jobs/LichKingControl.cpp`) calls only a hunter in reach. Decision 200.
  2. icch28 2:29 (Icieau) and icch6 2:12 (Ichgau): the call sat on a hunter
     4 yd from its Shambling that never shot. `InReach` checked only the
     spell's 0 yd minimum; the core adds the target's melee range for a
     ranged spell and fails TOO_CLOSE, so `CanCastSpell` refused.
  3. Two shots on one Enrage: 15 of 68 Tranquilized at 25h, 29 of 51 at 25n.
     The shot puts the caller on cooldown before it lands, `AssignTranquilize`
     dropped the caller (`TranquilizeKnown` wants it ready) and called and
     `BreakCast` the next hunter, spending its 8 s on an Enrage already
     answered.
  4. The rest: hunters dead after more than 5 deaths; icch14 1:35 its one
     living hunter on cooldown.
- `add tank` 25h: see the verdict; 113 of 139 hits past the victim came after
  the first tank death (median 1:33).
- Not re-read: `ghouls` (19 at 25h), the Val'kyr checks, `healer split`,
  `defile spread`, `edge casters`, 25n Soul Shriek (Round 16's cause stands).

**Fix** (decision 200, `enrage`):

- `AssignAddHunters` (`Jobs/LichKingControl.cpp`, run by `RefreshDuties` in
  `State/LichKingTick.cpp`): in phase one each Shambling gets the nearest
  living hunter bot, kept while both live (`LkState::addHunter`).
- `UpdateCover` (`Jobs/LichKingStands.cpp`): that hunter's ranged stand moves
  to 20-27 yd from its Shambling, within 60° of its bearing to C (kept to
  75°), on the floor, clear of traps, every Shambling's 3.5 yd and every
  cone toward a victim (22 yd, 70°); 12-30 yd, else re-picked each second;
  back to its node once the Shambling dies or phase one ends. `lk.stand`
  writes `cover <shambling>` (`State/LichKingState.h`).
- `InReach`: a ranged-flag spell is out of reach within its minimum plus the
  target's melee range, as the core's TOO_CLOSE; stun and slow calls share
  it, and only hunter shots carry the flag.
- `AssignTranquilize`: a caller whose shot left less than 1.5 s of its
  cooldown spent keeps the call, no `BreakCast` (`JustShot`).
- Reader: `--adds` prints the open Enrages with each hunter's distance and
  `lk.stand` cover per hunter; test.

Shared code: none.

**Next window should show:** see Watch next.

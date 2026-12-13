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

**Stuck** since r16: `add tank` was picked in r13, r14 and r15 and still fails
28 of 30 at 25h on `347e9b710`; no polish change until question 2 is answered.

**Fight model** (builds `71cd04ca2` to `347e9b710`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5), AT (160°, 24)
  8.4 yd from him. Ghouls spawn beside him (155-205°, 20-24 yd) at 10 s then
  every 30 s; Shamblings spawn in front of him (median 1.2° off his facing,
  90th percentile 41°), 1-30 yd out (median 15.6), at about 0:16, then every
  60.4-61.1 s: up to about 34 yd from AT at 25n, 44-57 yd at 25h once traps
  move him. Each is in zone combat from its spawn, passive 5 s, then attacks
  its top threat, else a random non-tank. A ghoul wave emerges about 5 s
  before each Shambling. The fourth spawns at 3:16-3:21.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. At 25h
  the raid never leaves phase one (median wipe 2:37, him at 86-92%); the first
  Shambling often still lives at the second spawn, and the raid falls apart
  from about 1:20 (second Shambling, the 1:15 and 1:38 Infests, tank deaths).
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits a 90° cone out to about 20 yd plus anyone within
  2 yd of its centre; a victim change mid-cast turns the cone. Melee 3-6 yd in
  front of a held one die in the cone (r16). A stun cancels its 1 s Enrage
  cast; a completed cast first shows gone in the snapshots at 1,014 ms or
  later, and one stunned in its last 300 ms can too. Holy Wrath travels 20
  yd/s. At AT a Shambling stands within reach of the holder's Thunder Clap,
  Swipe and Shockwave and of a Challenging Shout aimed at it, which also takes
  him; r11 holds both. The free tank's death turns its Shambling onto the
  holder within 0.1 s.
- Shadow Traps (25h) land within 2-6 yd of AT or the free tank's reach spot
  in about one pull in four. Anyone within 10.5 yd dodges, forced and
  interrupting; since r15 walks keep out, 1,883 fresh dodges in 30 pulls
  (5,647 before), but a dodge still moves the free tank and the melee round
  its Shambling, often into its cone (r16).
- Misdirection and Tricks of the Trade go only onto the holder while the
  caster's pick is him (r8).
- Infest lands at about 0:07, 0:30, 0:52, 1:15 and 1:38 in phase one, at 25h
  for 14.0k a member, half a non-tank's 26-34k, its ticks then kill cloth in
  about 5 s. Group heals clear it: with four healers alive 1.3% of members
  hit died per phase two Infest at 25n on `f1cd37a61`, 25.5% once r10's split
  heals replaced them.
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
  starts. With decision 174's hold none went out in phase two before it, but
  healers spent Guardian Spirit 11 times in phase one and 9 in the first
  winter, Pain Suppression 2 and 5 (25n, 20 pulls, `347e9b710`); both have 3
  min cooldowns.
- The second winter: the ring is down until its cast, so the winter stands
  hold at 42 yd, inside Remorseless Winter's 45 yd (108 deaths at 25n on
  `f1cd37a61`). Nitro Boosts can't fix it.
- Tank forms: his hits on a warrior holder without Defensive Stance run
  53-72k against 58.7k health, 41-45k with it.

**Compositions on `347e9b710`** (10 pulls each, all wipes, 0 clean; best and
median of each pull's lowest point):

| | 25n | 25h |
|---|---|---|
| A | phase two 10, best 44%, median 68% | phase one only, 86%, 89% |
| B | phase two 10 (one to phase three), best 39%, median 68% | phase one only, 86%, 89% |
| C | phase two 10, best 62%, median 68% | phase one only, 86%, 90% |

25n deaths: Soul Shriek 273, his melee 236, Infest 216, Raging Spirit melee
133, Shambling melee 17, Remorseless Winter 12, Soul Reaper 11, Shockwave 10;
median wipe 5:34. 25h: Shambling melee 242, his melee 216, Shockwave 206,
ghoul melee 152, Infest 148; median 2:37.

**Open failures**, ranked by pulls missed on `347e9b710`:

1. `add tank` 28 of 30 at 25h (A 10, B 10, C 8), 2 at 25n: stuck (r13-r15).
   Melee in a held Shambling's cone, free tank trap dodges inward (r16).
2. `ghouls` 22 of 30 at 25h.
3. `enrage` 21 of 30 at 25h, 1 at 25n; 15 of 29 open ones with both hunters
   dead. Picked in the guide round, r12 and r14: meets the stuck rule too.
4. `valkyr split` 15 of 28, `valkyr drops` 12 of 30, `valkyr drag` 8 of 29;
   not root-caused.
5. `healer split` 8 at 25h, 4 at 25n.
6. `holder adds` 6 and 4; `winter adds` 4 of 30.
7. `reaper cover` 5 of 15 (decision 190, r16); `reaper swap` 2 of 13.
8. `edge casters` 5 of 15; `defile spread` 4 of 20.
9. iccn17 alone: `lust` (phase three), `edge walk`, `side`.
10. No guide line: 25n Soul Shriek 273 (phase two walk in 78, a spirit on the
    holder at (0, 3) 67, r16), his melee 236, Infest 216, Raging Spirit melee
    133.

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first.
  Works.
- r2: the free tank's emerge taunt in the last 1.5 s; ghouls spared its taunt
  55.5-63 s after the last Shambling. Works at 25n and for 25h's first.
- r3 (decision 11): DPS kill each held Shambling; a per-Shambling brake; every
  non-holder off him at 72% while one lives. Works at 25n.
- r4: a Shambling killable once held; melee out of its 2 yd boundary. Works
  for the boundary; the cone in front stays open (r16).
- r5: winter healers first in the tank cluster; DPS brake on held spirits.
- r6: DPS take a spirit only once settled 3 s. Works.
- r7 (decision 33): phase two's leftover spirit 16 yd north of the free
  tank's spot; melee behind their spirit. Works in A and C, partial in B.
- r8: Misdirection and Tricks only on the holder. Works.
- r9 (decision 47): phase one shields before each Infest. Works.
- guide (decision 62): Enrage stuns and Tranquilize, reaper swap and
  external, a raid cooldown per Infest, a non-paladin holder, the Val'kyr
  split and 41% push, phase three 32 yd out, lust again in phase three. On
  `347e9b710`: infest cover, tanks everywhere, lust 29/30 at 25n, reaper swap
  11/13, valkyr split 13/28, valkyr drops 18/30.
- r10 (decisions 86-97, 114, 123): soulstones, nitro and valkyr drag
  (`f094c7a60`) work; edge casters 10/15 on `347e9b710`.
- r11: AoE taunts never with him in reach; the holder's area damage held near
  a Shambling it may pull; braked pets moved off; raid healers yield to group
  heals. Holder adds and 25n add tank work.
- r12: Defile pre-spread (decision 146); only instant stuns on an Enrage cast.
- r13: the free tank's reach, tank forms from the intro, the line wait. Works
  at 25n (add tank 28/30 on `347e9b710`).
- r14: a trap-fouled free tank stand re-latches within 27 yd of its reach
  Shambling; reader `enrage` and `holder adds` rules. Partial: the free tank
  is the first victim more often, add tank unchanged.
- r15 (decisions 159, 173, 174), verdict on `347e9b710`: trap walks work
  (fresh dodges 5,647 to 1,883, after a stand 1,890 to 46, after set-behind
  1,781 to 51) but add tank stays 2/30 at 25h and ghouls fall 12 to 8;
  Defile spread works (16/20 from 12/24; landings under 5 yd: spread 36%
  from 50%, valkyr 47% from 80%); edge casters 10/15 (11/12); decision 174
  holds (phase two externals before the first Soul Reaper 16 to 0), reaper
  cover 10/15 (14/16) with the first winter's spend left; decision 159
  partial (new holder's spirits off after a median 1.0 s, 1.7 before).
- r16 (decision 190): Pain Suppression and Guardian Spirit held from the
  first winter. Verdict pending.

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
6 yd apart). Every mechanic is polished until bots do it in every pull, not
some. No stuck waiver.

**Open questions** (recommendation after each):

Answered: question 2 and the `enrage` stuck rule, plan decision 192 (both
keep polishing).

1. The second winter (108 Remorseless Winter deaths at 25n on
   `f1cd37a61`): reached in 1 of 60 pulls on `347e9b710`. Recommended:
   defer until phase two holds again.
2. (r16) Waive the stuck rule for `add tank` in decision 177's form, rounds
   going on while each round's fix holds for its own cause? Why it matters:
   the stuck rule stops every Lich King round, and Shockwave past its victim
   killed 182 at 25h. Each round fixed its own cause and held: r13's reach
   (25n add tank 26-28/30), r14's re-latch (25h first Shambling on the free
   tank 53 of 75, from 44 of 71), r15's trap walks (fresh dodges 5,647 to
   1,883). What kills now is plain in the traces (Round 16): melee
   3-6 yd in front of a held Shambling, outside the 3 yd boundary, die in its
   cone, 87 of 182, and a trap dodge can put the free tank on the C side of
   its Shambling. Recommended: grant it, and build the drafted fix in Round
   16 (melee leave the cone, the free tank's dodge keeps the outer side).

**Watch next** (the window after r16, decision 190 only):

- 25n `reaper cover` up from 10/15; bot Guardian Spirit and Pain Suppression
  casts in the first winter 0 (9 and 5, `--tanks`); Soul Reaper deaths
  (11), Raging Spirit melee (133) and first winter deaths no higher.
- Everything else as on `347e9b710`: no polish change.

## Round 16 (build `347e9b710`)

**Read:** `w151-the-lich-king-25n-job5.md` and `w151-the-lich-king-25h-job6.md`
(30 pulls each, all wipes), `--guide` on all 60 traces; 25h `--traps`,
`--shamblings`, `--adds`, `--shockwave`, `--tanks`; 25n `--tanks`, `--shriek`,
`--defile`, `--spirits`; scratch reads: every Shockwave hit past its victim
by victim, cone side, the hit member's role, distance and trap dodge in the
10 s before; tracks before icch27 0:38.8, icch29 0:59.3, icch19 0:38.0;
phase two Shriek hits by the victim's duty and the members hit; bot
externals by phase before the first Soul Reaper; open Enrages against living
hunters.

**Deaths by mechanic:** see State.

**Stop rules:** not polished (no kill). `add tank` was picked in r13, r14 and
r15 and fails 28 of 30 at 25h: **stuck**, no polish change (question 2).
`enrage` meets the rule too. Plan decision 190, the user's own order, is
built.

**Verdict on r15** (25h pass A/B/C; before, `852104884`): add tank 0/0/2
(0/2/0); ghouls 3/1/4 (12 in all); healer split 6/8/8 (23); trap fresh
dodges A 617, B 562, C 704 (5,647 in all). 25n: defile spread fails 1/1/2 of
20 (12 of 24); reaper cover fails 4/0/1 of 15 (2 of 16); edge casters fails
2/2/1 of 15 (1 of 12). Details in Fixes in place.

**Failures and causes:**

- `add tank` (stuck): 188 Shockwave hits past the victim at 25h, 182 died.
  Melee within 6 yd of a Shambling the free tank held with its cone pointing
  out from C 67 (18 after a trap dodge in the 10 s before), pointing in 7; on
  the holder 13; far casts on non-tanks, Shamblings loose after tank deaths,
  about 45. icch29: melee stood on the C side (147-149°, 18) of the Shambling
  at (152°, 21) from 0:24 to 0:45; trap 781 at 0:49 moved the free tank and
  them; after the dodge they stood at (150-152°, 29-31), outward of the free
  tank at (150°, 29), 3.4-4.0 yd off the Shambling in its cone for 9 s, 8
  died at 0:59.3. icch19 0:38.0: the free tank dodged trap 782 to (174°, 28),
  melee came back from his side via trap reach, 3.8 yd at +29°, 6 died.
  icch2 0:37.9 and icch8 0:40.5: melee 4.2-4.7 yd at +2 to +44° with no
  dodge, 6 and 5 died. icch27 0:38.8: the free tank's dodge took it to
  (142°, 13), inward of its Shambling at (143°, 16); the cone at C killed 8
  melee at 4.7 yd and 4 ranged and healers at 11.8-16.4 yd. Cause:
  `UpdateBoundary` (`Jobs/LichKingWalks.cpp:127`) moves a melee DPS bot only
  within `BOUNDARY_ENTER` 3 yd; one 3-6 yd in front is in melee reach and
  never moves; nothing keeps the free tank's dodge or re-latch spot outward
  of its Shambling.
  **Drafted, not built:** `UpdateBoundary` also steps a melee DPS bot within
  its melee reach of a held Shambling whose bearing from it lies within 60°
  of its victim's (the 90° cone plus 15°) to the same back-half ring spot;
  the free tank's trap sweep (`SweepAround`, `Jobs/LichKingTraps.cpp`) and
  dodge prefer spots farther from C than its Shambling.
- Soul Shriek 25n (no guide line, not fixed): phase two 112 casts, 72 past
  the victim, 403 hits, 193 died (winter1 188, 53, 246, 90). At the opening
  the free tank walks the leftover spirit in from the Quake hold to (4°, 20)
  with it behind, so its cone at the tank sweeps the raid walking in beside
  it: 36 casts, 210 hits, 78 died (iccn25 5:09.6: the holder, a healer, 8
  melee and 2 ranged at -20° to +1°, 20-24 yd; iccn6 4:16.2: 16 hit, 13
  died). A spirit on the holder at (0, 3): 12 casts, 100 hits, 67 died.
- Externals before the first Soul Reaper (25n, 20 pulls): Guardian Spirit
  one 11, winter1 9, two 0; Pain Suppression 2, 5, 0; Hand of Sacrifice 4,
  8, 9.
- `enrage` 25h: 29 open, 15 with both hunters dead, 14 with one or two
  alive, mostly 1:28-2:50 in falling pulls (icch13 0:51 and icch19 1:13
  early).
- Not re-read: `ghouls`, the Val'kyr checks, `healer split`, `holder adds`,
  `winter adds`, `edge casters`, the 4 `defile spread` misses.

**Fix:** decision 190 (`Jobs/LichKingTanks.cpp` `IsLkExternalHeld`): the
external hold runs from the first winter, not phase two.

- Reader: `--tanks` counts the externals cast before the first Soul Reaper
  cast by phase (the scratch read above, r15's too); test.

Shared code: none.

**Next window should show:** see Watch next.

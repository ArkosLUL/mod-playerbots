# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off. Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings`, `--shockwave`, `--spirits`, `--shriek`
and `--infest`), tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Fight model** (builds `71cd04ca2` to `26d4d4ec6`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5). Ghouls spawn
  beside him (155-205°, 20-24 yd) at 10 s then every 30 s; Shamblings spawn in
  front of him among the raid (2-18 yd from C) at about 0:16, then every
  60.4-61.1 s. Each is in zone combat from its spawn, passive 5 s, then
  attacks its top threat, else a random non-tank (core
  `boss_the_lich_king.cpp` `StartMovementEvent`). A ghoul wave emerges about
  5 s before each Shambling.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. With
  every DPS on him the raid takes him to 76-79% by 1:20 at 25n and 86-93% at
  25h. Since r4 the DPS start on a Shambling once it stands at its tank: at
  25n 99 of 104 die, 8-55 s after the DPS start (median 29 s); at 25h 16 of
  59, in 38-68 s.
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits the cone plus anyone within 2 yd of its centre
  at any bearing; a victim change mid-cast turns the cone. Class stuns still
  pin one away from its tank now and then.
- Infest lands at about 0:07, 0:30, 0:52 and 1:15, at 25h on 24-25 members
  for 13.3k (median), half a non-tank's 26-34k; its ticks (2k, +15% a tick)
  then kill a cloth member in about 5 s. The first two clear (median 4-5 s).
  At the third the four healers cast all the time yet put 36k/s on the
  infested against 35k/s of ticks and 8k/s of other damage: a median 8 die
  with it on, 9 at the fourth, then the tanks fall and his melee and the adds
  finish the raid: wipes 1:24-2:22, never out of phase one. Throughput, not
  mana (open question 1).
- At 25n each winter a Raging Spirit (2.66M) spawns every 20 s, rooted 3 s,
  then attacks its top threat; a taunt only matches that top threat and
  forces it for 3 s. Since r6 DPS wait until it has stood 3 s at a tank:
  first-winter flips off a live tank fell from 76 to 34. A killed spirit
  lives a median 36-40 s, so the third and often the second outlive the
  winter of about 70 s: 40 leftovers in 26 pulls.
- Soul Shriek, a 15 yd cone at its victim, turns on the raid wherever a spirit
  tank walks through its spirit: at the Quake hold the spirit tanks walk from
  the rim in to 38 yd beside the raid (`26d4d4ec6`: 17 casts hit 146, 60
  died), and in phase two the free tank walks in from there to (20, 4), its
  spirits trailing outward with their cones on the raid walking in (18 casts,
  170 hit) and then on the stack 9 yd away (18 casts, 232 hit). Spirits loose
  on non-tanks add 25 casts and 92 hits, spirits on the holder 6 and 50.

**Compositions on `26d4d4ec6`** (10 pulls each, all wipes, 0 of 10 clean):

| | 25n | 25h |
|---|---|---|
| A | 4:27-13:48, phase two 10 (alive 17-25), winter2 2; Soul Shriek 122, Infest 65, Raging Spirit 54, his melee 40 | 1:35-2:07; Infest 160, his melee 54, Shambling 45, ghouls 42 |
| B | 3:24-5:22, phase two 7 (alive 6-22), 3 phase-one wipes; his melee 79, Raging Spirit 66, Soul Shriek 63, Shambling 33 | 1:32-2:18; Infest 102, ghouls 66, his melee 59, Shambling 53 |
| C | 4:37-6:08, phase two 9 (alive 15-24); Soul Shriek 91, Raging Spirit 67, his melee 64, Infest 45 | 1:24-2:22; Infest 131, his melee 68, ghouls 59, Shambling 43 |

**Open failures**, ranked by deaths over the 60 pulls on `26d4d4ec6`:

1. Soul Shriek at 25n: 276 (phase two 204, the Quake hold 60). Phase two's
   leftovers: decision 33, built r7. Next: the Quake hold and the walk in.
2. Infest at 25h: 393 (open question 1); 25n 128, 122 of them in phase two.
3. Raging Spirit melee at 25n: 187 (first winter 47, phase two 131).
4. His melee: 183 at 25n (phase one 49, 45 of them B's; phase two 129),
   181 at 25h.
5. Drudge Ghoul melee: 167 at 25h.
6. Shamblings: melee 141 and Shockwave 62 at 25h; at 25n Shockwave 42 and
   melee 41, mostly B's three phase-one wipes.

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first,
  holds its taunt off ghouls while one emerges, picks its own Shambling first.
  Verdict: works in all six comps.
- r2: the free tank taunts and picks a Shambling in its emerge's last 1.5 s
  (`emerge`), and spares ghouls its taunt 55.5-63 s after the last Shambling
  appeared. Verdict: works at 25n and for 25h's first Shambling.
- r3 (decision 11): DPS kill each held Shambling, lowest first, ranged within
  30 yd; a per-Shambling threat brake (`lk.addbrake`); every non-holder off him
  at 72% while a Shambling lives (`lk.line`). Verdict: works at 25n; at 25h
  kills stay rare.
- r4: a Shambling is killable only once held at its tank, and melee DPS step
  out of its 2 yd boundary (`lk.boundary`). Verdict: works.
- r5: winter healers first in the tank cluster; DPS threat brake on held
  Raging Spirits (`lk.spiritbrake`). Verdict: works in A and C, partial in B.
- r6: DPS take a Raging Spirit only once settled: its victim a tank player in
  its melee reach for 3 s, braked off it till then (`lk.spiritwait`).
  Verdict: works in all three: first-winter spirit melee 111 to 47 (A 28 to
  10, B 42 to 24, C 41 to 13), flips off a live tank 76 to 34, deaths after a
  spirit left a live tank 86 to 10; cost: phase two's Soul Shriek 143 to 204
  with more alive there.
- r7 (decision 33): while a spirit lives in phase two the free tank holds it
  16 yd north of its (20, 4) spot (`lk.stack` `p2 leftover`); melee DPS stand
  3 yd behind their spirit from its victim; ranged pick a spirit within 30 yd
  only. Verdict: pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (reasoned in r2, never pulled): the 3 s
  aura fades first, and a taunt only matches top threat, so healing threat
  retakes it before the free tank hits it.
- A threat brake alone against spirit flips (r5): the taunt matches only the
  threat DPS built before it, and spells in flight, procs and DoTs carry a
  braked DPS past 130% by the aura's end.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off, loop order,
two tanks only (7), four healers at 25 unless a fifth is shown necessary,
druids Innervate healers (8), DPS kill each Shambling once the add tank holds
it, him above 70% while one lives (11, in since r3; "holds" read as "stands at
its tank" since r4), phase two's leftover spirits held 12+ yd north of the
spare tank's spot (33, built r7 at 16 yd).

**Open questions:**

1. A fifth healer at 25h? Infest is 25h's top killer (393 on `26d4d4ec6`):
   at the third one the four healers cast all the time yet put 36k/s on the
   infested against 35k/s of ticks, so a median 8 die with it on, 9 at the
   fourth. A fifth adds about a quarter. Recommendation: yes at 25h only, the
   design's italic healer (A holy priest, B resto druid, C holy paladin) for
   a DPS; 25n keeps four, its Infest deaths come in phase two after the
   spirits. Still with the user.

**Watch next:**

- r7 (25n, `--shriek` phase two): casts past the victim and members hit far
  under 62 and 547, deaths far under 204; the median spirit spot near the
  free tank at about (4, 20), not (14, 7); `lk.stack` `p2 leftover` on the
  free tank while a spirit lives, `p2 spirit` on melee behind it. Casts on the
  walk in (victim 8 yd or more off its spot) will remain. Cost: leftovers
  living no longer, his melee in phase two not above 129.
- Phase two while a spirit lives (one outlived phase two in 23 of 26 pulls on
  `26d4d4ec6`): a Soul Reaper swap walks the spirits back to
  (0, 3) (`lk.taunt` `reaper`, then `--shriek` hits off the holder); at
  heroic, siphoners beyond C sit past the free tank's taunt range.
- The Quake hold's Soul Shriek (17 casts, 146 hit, 60 died).
- B's three phase-one wipes on `26d4d4ec6` (his melee on a tank, Shockwave):
  a trend only if the next builds repeat it.
- 25h Infest per the answer to question 1.

## Round 7

**Read:** `w136-the-lich-king-25n-job1.md` and
`w136-the-lich-king-25h-job2.md` (head `26d4d4ec6`, 30 pulls each, one per
pool); all 60 traces through the new reader section `--shriek` and scratch
scripts (deaths per phase and composition; first-winter spirit rows per
composition; each phase-two Soul Shriek's spirit and victim spots and whom it
hit, with their `lk.stack` notes; the first winter's Soul Shrieks split at
the Quake); rows cited from 25n `631_11_…_1796680142` (iccn11, B).

**Deaths by mechanic:** 25n Soul Shriek 276, Raging Spirit melee 187, his
melee 183, Infest 128, Shockwave 42, Shambling melee 41; by phase one 133 (his
melee 49, Shockwave 39, Shambling 36; 101 of them B's, three B pulls wiped
there), first winter 134 (Soul Shriek 61, spirit melee 47), phase two 597
(Soul Shriek 204, spirit melee 131, his melee 129, Infest 122), second winter
30, three 18. 25h all in phase one: Infest 393, his melee 181, ghouls 167,
Shambling melee 141, Shockwave 62.

**Verdict on r6** (first winter, `a0320f695` to `26d4d4ec6`): works in all
three. Spirit melee A 28 to 10, B 42 to 24, C 41 to 13; flips off a live tank
76 to 34 (A 10, B 14, C 10); deaths after a spirit left a live tank 86 to 10,
before a tank held it 59 to 31. The first DPS pick comes a median 10.4 s (A),
15.2 s (B), 12.0 s (C) after a spirit appears, not 0.4 s; a killed spirit
lives a median 35.5, 40.4 and 36.7 s (37 before). Leftovers into phase two
40 in 26 pulls (41 in 26 before). Cost: phase two's Soul Shriek 143 to 204,
7.8 a pull against 5.1, with more alive there (A 17-25).

**Picked:** Soul Shriek at 25n (276), phase two's 204: plan decision 33, the
user's answer to r6's open question 1.

**Root cause** (`--shriek` and scratch, phase two at 25n: 73 casts, 62 hit
past the victim, 547 members hit, 207 dead within 1 s): with the free tank
at (20, 4) (`Jobs/LichKingStack.cpp:33` `FREE_OFFSET`), 9 yd from the stack,
its spirit stood outward of it, where the tank had dragged it in from the
Quake hold, and pointed the cone through C onto K2: 18 casts there hit 232.
The walk in from the Quake hold, spirits trailing outward, hit 170 in 18
casts; loose spirits on non-tanks 92 in 25; spirits on the holder 50 in 6.
Melee DPS on a spirit within 12 yd of him left their node and stood where
reach parked them, often in the cone (`OnLeftoverSpirit`,
`Jobs/LichKingWalks.cpp:139`). iccn11: phase two at 4:24.6; 4:28.573 a
spirit at (9, 18) on the free tank at (11, 11) hits 13 walking in at
(-32..13, 9-13); 4:31.069 one at (14, 7) on the free tank at (20, 4) hits 16
in the stack (ranged nodes, healers, the holder, four melee on the spirit),
11 dead.

**Fix** (`src/Ai/Raid/ICC/LichKing/`):

- `Jobs/LichKingStack.cpp` `UpdateStack`, `StackSpotOf`: in phase two, while
  `LkState` holds a Raging Spirit in combat, the free tank's stack spot is 16
  yd north of its (20, 4) spot in the anchor's frame, at (523.39, -2123.29,
  840.857), polar (4°, 19.8); a puddle there slides it up to 8 yd, 12 yd or
  more off (20, 4); `lk.stack` `p2 leftover`. 16, not 12: a spirit outward of
  the tank aims its cone (15 yd plus bounding radii) at C, and from 12 yd it
  would reach the holder at (0, 3). Phase three unchanged. Decision 33's
  navprobe reads no floor here (boss doc Layout); `PlatformAccepts` checks the
  spot live.
- `Jobs/LichKingWalks.cpp` `UpdateBot`, phases two and three: a melee DPS
  bot whose pick is a spirit with another victim walks 3 yd behind it from
  that victim (on the platform, off puddles), `p2 spirit`; else, within 12 yd
  of him, leaves its node as before. Without it a melee bot on a spirit 20 yd
  out would swing between its node and reach.
- `Jobs/LichKingTargets.cpp` `LatePhasePick`, phases two and three: ranged
  DPS take a spirit only within 30 yd, as in the winters; else him (K2's far
  nodes stand 29 yd from the new spot, up to 32 from a spirit outward of it).
- Reader `--shriek` (in `--summary`): per phase the Soul Shrieks past the
  victim, members hit and dead within 1 s; phase two's median spirit and
  victim spots. Test.
- Boss doc: Layout, the Raging Spirit row, `GetLkTarget`, Decisions, Known
  gaps, Targets, Test runs, What a trace answers.

Not fixed: the Quake hold (17 casts hit 146) and the walk in from it (both
come from a spirit tank walking through its spirit); Infest at 25h (open
question 1); his melee; B's phase-one wipes.

Shared code: none.

**Next window should show:** see Watch next r7; also no `p2 leftover` outside
phase two and no fall in spirits killed in phase two.

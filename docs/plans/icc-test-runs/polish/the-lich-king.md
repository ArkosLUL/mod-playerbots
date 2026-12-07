# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off. Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings`, `--shockwave`, `--spirits` and
`--infest`), tests in `tools/botobs/tests/test_the_lich_king.py`. Mechanics
and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`. Older rounds:
`history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Fight model** (builds `71cd04ca2` to `4f95646ef`):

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
  pin one away from its tank now and then (casts 6 yd or more off: 25n 4,
  25h 9).
- Infest lands at about 0:07, 0:30, 0:52 and 1:15. At 25h the first two clear
  (median 4-5 s), the third leaves a third of the raid dying under it with the
  lowest healer still at about 67% mana (throughput, not mana); the holder and
  the free tank fall around it, then his melee and the ghouls finish the raid:
  wipes 1:16-2:31, never out of phase one.
- At 25n the first winter comes in 26 of 30 pulls, phase two in 25, the
  second winter twice. Each winter a Raging Spirit (2.66M) spawns every 20 s,
  rooted 3 s, then attacks its top threat; the spirit tank's taunt matches
  that and forces it for 3 s, after which a member past 110% (melee) or 130%
  (ranged) of the tank takes it. Soul Shriek is a 15 yd cone at its victim.
  Leftover spirits go to the free tank at (20, 4) in phase two, 9 yd from the
  stack at K2.

**Compositions on `4f95646ef`** (10 pulls each, all wipes, 0 of 10 clean):

| | 25n | 25h |
|---|---|---|
| A | 4:31-11:24, phase two 10, winter2 1; Raging Spirit 109, Soul Shriek 71, his melee 46, Infest 40 | 1:42-2:23; Infest 149, ghouls 65, his melee 44, Shambling 40 |
| B | 3:48-5:53, phase two 5, 4 wipe in phase one; his melee 91, Raging Spirit 83, Shockwave 49, Shambling 34 | 1:16-1:50; Infest 129, his melee 58, Shambling 56, ghouls 41 |
| C | 4:15-15:04, phase two 10, winter2 1; Raging Spirit 100, Soul Shriek 97, his melee 55, Infest 21 | 1:24-2:31; Infest 119, his melee 71, ghouls 64, Shambling 46 |

**Open failures**, ranked by deaths over the 60 pulls on `4f95646ef`:

1. Raging Spirits at 25n: melee 292, Soul Shriek 194. r5 targets the first
   winter's melee (165 there) and the free spirit tank's deaths.
2. Infest at 25h: 397 (25n 63).
3. His melee: 192 at 25n (59 on tanks: phase one 24, phase two 35; not split
   further), 173 at 25h.
4. Drudge Ghoul melee: 170 at 25h, 22 at 25n.
5. Shamblings: melee 142 at 25h, 44 at 25n; Shockwave 65 at 25n, 58 at 25h.
6. Soul Shriek outside the winter spots: 25n 29 casts hit 209 at the phase
   two stack, 9 hit 42 at the Quake hold (open question 1).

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
  at 72% while a Shambling lives (`lk.line`). Verdict: works at 25n (alive at
  the first winter from 60 of 60 to 10); at 25h kills stay rare.
- r4: a Shambling is killable only once held at its tank, and melee DPS step
  out of its 2 yd boundary (`lk.boundary`). Verdict: works; Shockwave 229 to
  65 (25n) and 110 to 58 (25h), inside-boundary deaths 77 to 2 and 48 to 2.
- r5: winter healers first in the tank cluster; DPS threat brake on held
  Raging Spirits (`lk.spiritbrake`). Verdict: pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (reasoned in r2, never pulled): the 3 s
  aura fades first, and a taunt only matches top threat, so healing threat
  retakes it before the free tank hits it.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off, loop order,
two tanks only (7), four healers at 25 unless a fifth is shown necessary,
druids Innervate healers (8), DPS kill each Shambling once the add tank holds
it, him above 70% while one lives (11, in since r3; "holds" read as "stands at
its tank" since r4).

**Open questions:**

1. Phase two keeps every leftover spirit on the free tank at (20, 4), 9 yd
   from the stack (boss doc Layout, from the WT diagram), so Soul Shriek's
   15 yd cone sweeps the stack: 29 casts hit 209 members at 25n, 8 tank
   deaths. Recommendation: while a spirit lives, the free tank holds it 12 yd
   or more north of him on the holder's side, spirit between them and the
   free tank outward, so the cone points away from K2; back to (20, 4) once
   none lives. The holder and the stack stay as they are.

**Watch next:**

- r5 (25n, `--spirits`): the (7, 62) spirit tank dying in the first winter far
  under 17 of 24, its nearest healer about 13 yd (44) and its healing over
  1.8k/s; spirits leaving a live tank near 0 (89 per 30 pulls, 67 in the first
  winter) and deaths "after it left a live tank" far under 142;
  `lk.spiritbrake` present; the first spirit's life not far over 35 s (median,
  23-54 s). If spirits outlive the winter: the cap needs a looser share or
  Misdirection and Tricks of the Trade on the spirit tanks. The brake also
  runs in phase two, where a longer-lived spirit on the free tank 9 yd from
  the stack means more Soul Shriek there: its hits at the stack not above 29
  casts and 209 members.
- 25h Infest, the largest single mechanic: the healers keep mana but clear
  too slowly. Next ideas, before any fifth healer: heal the member nearest
  90% first, healer idle time (priests' wands), tank buttons while the holder
  is under it.
- His melee at 25n, mostly B: split by who held him and when.

## Round 5

**Read:** `w131-the-lich-king-25n-job5.md` and `w131-the-lich-king-25h-job6.md`
(head `4f95646ef`, 30 pulls each, one per pool), and all 60 traces through
the reader (`--phases`, `--shamblings`, `--shockwave`, the new `--spirits`)
and scratch scripts (each first-winter spirit's victim changes against the
taunts and hits on it; first-winter deaths by role; Soul Shriek casts and hits
by phase and radius; the winter slots); rows cited from 25n
`631_154_…_1796667468` (iccn28) and `631_138_…_1796667379` (iccn14).

**Deaths by mechanic:** 25n Raging Spirit melee 292, Soul Shriek 194, his
melee 192, Shockwave 65, Infest 63, Shambling melee 44, Remorseless Winter 25.
25h Infest 397, his melee 173, ghouls 170, Shambling melee 142, Shockwave 58.

**Verdict on r4:** works at both. `--shockwave` 25n: 11 casts past their
victim (28 of 154 casts 6 yd or more off before, now 4, killing 33), 2 inside
the boundary (77); `lk.boundary` steps in all 30 pulls (626). 25h: 2 inside
(48), 9 far casts killing 22 (19, 25). Shockwave deaths 229 to 65 and 110 to
58, Shambling melee 137 to 44 (25n) and 172 to 142 (25h). 25n reaches the
first winter in 26 (21) and phase two in 25 (15); B's four phase-one wipes
(iccn5, 17, 23, 26) die to Shockwave, Shambling melee and his melee. 25h kills
16 Shamblings (7).

**Picked:** the first winter's Raging Spirits at 25n, the top killer since
Shockwave fell: melee 165 there (ranged 97, melee 38, tanks 19, healers 11).

**Root cause**, two bugs against the intent that each spirit stays on its
spirit tank:

1. The free spirit tank stood out of heal range. `AssignWinterSlots` laid the
   tank cluster out as tanks, melee, then healers, so the healers took the
   arc's far east end. `--spirits` winter1: the (7, 62) tank's nearest living
   healer is a median 44 yd off (heal range 40) and it takes 1.8k/s from
   healers; it died in 17 of 24 pulls, the (-7, 62) tank (30 yd, 3.1k/s) in 3
   of 18. iccn28: Icoeam at (7, 62) 1.0k/s, healer 44 yd, died 3:51.480;
   iccn14: Icnoaa 3.5k/s, healer 44 yd, died 3:45.104. Its spirit then turns
   on the cluster.
2. No threat cap on a spirit. The add brake covered only phase-one
   Shamblings, so DPS on a spirit from its spawn outran the tank's taunt: in
   the first winter a spirit left a live tank 67 times (to ranged 46, melee
   19, healers 2), 64 times for a member that hit it in the 4 s before, 36
   times 2.99-3.28 s after the last taunt on it (the aura's end). iccn28:
   spirit 781 on a tank after 5.0 s, then 2 flips to melee; 822 after 6.3 s,
   3 flips to ranged.

**Fix** (`src/Ai/Raid/ICC/LichKing/`):

- `Jobs/LichKingStands.cpp:252` `AssignWinterSlots`: the cluster's healers
  (half rounded up, 10N all) take the first slots, each followed by one of
  the tanks and melee (sphere guards in their middle off 10N), then the rest:
  at 25 the healers stand at (0, 51) and (-6.7, 51), 11-17 yd from both
  spirit spots.
- `Jobs/LichKingTanks.cpp:301` `UpdateBrake`: the per-unit DPS threat brake
  (90% of its tank's threat until 80%) now covers each Raging Spirit in
  combat on a tank player, in every phase (`LkState::spiritBrake`, probe
  `lk.spiritbrake`); `IsLkAddBraked` reads both sets, so the brake
  multiplier, trigger and target hold apply unchanged.
- `Jobs/LichKingTargets.cpp:124` `WinterPick` and `:344` `LatePhasePick`: DPS
  skip a spirit they are braked on; a melee bot braked on the held spirit,
  or any DPS left with nothing, waits (`lk.target` `spiritbrake`).
- Reader `--spirits` (in `--summary`): per spirit the time to a tank, flips
  off a live tank by role, its end; deaths to spirits by cause; per winter
  each spirit tank's healing and nearest healer; `lk.spiritbrake`. `--infest`
  folds the casts everyone cleared into one line (iccn28 summary 2.4 KB).
  Tests.
- Boss doc: Layout, Duties (Brake, pickers), Decisions, Known gaps, Test
  runs, What a trace answers.

Not fixed: Soul Shriek at the stack and the Quake hold (open question 1;
the hold's 9 casts follow tanks walking in to 38 yd); spirits reaching a
tank late (median 3.5 s, 18 of 74 over 5 s, 3 never; 71 deaths before a
tank held one); area damage near a spirit isn't held; his melee at 25n.

Shared code: none.

**Next window should show:** see Watch next r5; also no rise in Pain and
Suffering or Soul Shriek deaths on healers in the tank cluster, and
Remorseless Winter deaths not above 25.

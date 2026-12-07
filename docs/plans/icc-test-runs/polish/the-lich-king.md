# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off. Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings`, `--shockwave` and `--infest`), tests in
`tools/botobs/tests/test_the_lich_king.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/the-lich-king.md`. Older rounds:
`history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Fight model** (builds `71cd04ca2` to `d98c29b4a`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5). Ghouls spawn
  beside him (155-205°, 20-24 yd) at 10 s then every 30 s; Shamblings spawn in
  front of him among the raid (2-18 yd from C) at about 0:16, then every
  60.4-61.1 s. Each is in zone combat from its spawn, passive 5 s, then
  attacks its top threat, else a random non-tank (core
  `boss_the_lich_king.cpp` `StartMovementEvent`). A ghoul wave emerges about
  5 s before each Shambling.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. With
  every DPS on him the raid takes him to 76-79% by 1:20 at 25n and 86-93% at
  25h. Since r3 the DPS kill each held Shambling: at 25n in 11-72 s from
  their start (median 31-37 s per comp), 96 killed over 30 pulls; at 25h 7.
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits the cone plus anyone within 2 yd of its centre
  at any bearing; a victim change mid-cast turns the cone.
- Class stuns pin a Shambling away from its tank (25n: HoJ 93, Charge Stun 75,
  Intimidation 59, Intercept 91, Deep Freeze 27, Gnaw 24, Bash 8); DPS
  threat and Tricks of the Trade then flip it to a melee DPS.
- Infest lands at about 0:07, 0:30, 0:52 and 1:15. At 25h the first two clear
  (median 4-5 s), the third leaves a third of the raid dying under it with the
  lowest healer still at about 67% mana (throughput, not mana); the holder and
  the free tank fall around it, then his melee and the ghouls finish the raid:
  wipes 1:01-2:21, never out of phase one.
- At 25n phase one now holds to 2:53-4:20 where Shockwave lets it (A 10 of
  10, B 5, C 6); in the first winter the Raging Spirits (melee, Soul Shriek)
  kill the tank cluster; phase two in 15 of 30, the second winter once.

**Compositions on `d98c29b4a`** (10 pulls each, all wipes, 0 of 10 clean):

| | 25n | 25h |
|---|---|---|
| A | 4:26-8:51, phase two 8; Raging Spirit 98, Soul Shriek 53, Shockwave 42 | 1:34-2:21; Infest 151, ghouls 55, his melee 47, Shambling 46 |
| B | 1:40-5:33, phase two 4; Shockwave 84, Raging Spirit 64, Shambling 58 | 1:01-2:18; Infest 110, Shambling 58, his melee 52, ghouls 48 |
| C | 1:47-5:30, phase two 3; Shockwave 103, his melee 53, Raging Spirit 49 | 1:31-2:21; Infest 100, Shambling 67, his melee 52, ghouls 50 |

**Open failures**, ranked by deaths over the 60 pulls on `d98c29b4a`:

1. Shamblings: Shockwave 339 (25n 229, 196 of them in phase one; 25h 110),
   melee 308. r4 targets Shockwave.
2. Infest at 25h: 361 (third cast onward).
3. First-winter Raging Spirits at 25n: melee 211, Soul Shriek 85.
4. His melee: 151 at 25h, 138 at 25n.
5. Drudge Ghoul melee: 153 at 25h, 33 at 25n.

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first,
  holds its taunt off ghouls while one emerges, picks its own Shambling first.
  Verdict: works in all six comps (early Shambling deaths gone in 26 of 30
  25n pulls).
- r2: the free tank taunts and picks a Shambling in its emerge's last 1.5 s
  (`emerge`), and spares ghouls its taunt 55.5-63 s after the last Shambling
  appeared. Verdict: works at 25n (54 of 60 first on a tank) and for 25h's
  first Shambling (28 of 30).
- r3 (decision 11): DPS kill each held Shambling, lowest first, ranged within
  30 yd; a per-Shambling threat brake (`lk.addbrake`); every non-holder off him
  at 72% while a Shambling lives (`lk.line`). Verdict: works at 25n (alive at
  the first winter from 60 of 60 to 10, the winter from 1:44-2:05 to
  2:53-4:20), but its deaths moved into phase one as Shockwave (r4); at 25h
  kills stay rare.
- r4: a Shambling is killable only once held (its victim a tank in its melee
  reach, then within 8 yd), and melee DPS step out of its 2 yd boundary
  (`lk.boundary`). Verdict: pending.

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

**Open questions:** none.

**Watch next:**

- r4: `--shockwave` no one inside the boundary and far casts rare; Shockwave
  deaths far under 229 (25n) and 110 (25h); `lk.boundary` steps; B and C
  reaching the winter like A. If far casts stay: stuns the holder and pets
  still land (next idea: no stun on a Shambling away from its tank), ranged
  flips at 25h 1.5-3.5 s after DPS start, Tricks of the Trade onto melee DPS
  (generic, `RogueValues.h`).
- 25h Infest, the largest single mechanic: the healers keep mana but clear
  too slowly. Next ideas, before any fifth healer: heal the member nearest
  90% first, healer idle time (priests' wands), tank buttons while the holder
  is under it.
- Raging Spirits in the first winter, now the top killer at 25n A.

## Round 4

**Read:** `w129-the-lich-king-25n-job7.md` and `w129-the-lich-king-25h-job8.md`
(head `d98c29b4a`, 30 pulls each, one per pool), and all 60 traces through
the reader and scratch scripts (per Shockwave cast its victim at landing, the
distance and every hit; stuns on Shamblings; each Shambling's kill time;
phases reached; Shambling deaths split by phase); rows cited from 25n
`631_218_…_1796661371` and `631_237_…_1796661496`.

**Deaths per composition** (top mechanics over 10 pulls; wipe range):

- 25n A 4:26-8:51: Raging Spirit 98, Soul Shriek 53, Shockwave 42, Shambling
  35, his melee 31.
- 25n B 1:40-5:33: Shockwave 84, Raging Spirit 64, Shambling 58, his melee 54.
- 25n C 1:47-5:30: Shockwave 103, his melee 53, Raging Spirit 49, Shambling 44.
- 25h A 1:34-2:21: Infest 151, ghouls 55, his melee 47, Shambling 46.
- 25h B 1:01-2:18: Infest 110, Shambling 58, his melee 52, ghouls 48.
- 25h C 1:31-2:21: Infest 100, Shambling 67, his melee 52, ghouls 50.

**Verdict on r3:** works for its target at 25n. `--shamblings` sends 16-19 DPS
to each Shambling from about 0:21, 1:22, 2:22 and 3:22; 96 are `gone`, 11-72
s after the DPS start (median A 31, B 37, C 37 s), and 10 are alive at the
first winter (60 of 60 on `3a80eba9f`). The first winter moves from 1:44-2:05
to 2:53-4:20 and phase two comes in 15 of 30 (A 8, B 4, C 3). Shambling
deaths at 25n drop from 478 to 366, but the mix moved: phase one now carries
Shockwave 196 (A 22, B 78, C 96) and melee 80, so B and C wipe in phase one in
9 of 20 pulls. 25h: 7 killed (A 6, C 1, 35-76 s), `lk.line` never fires (he
stays over 72%), Shambling melee 172 and Shockwave 110 against 161 and 76.
`lk.addbrake` totals 0:26-11:09 per pull.

**Picked:** Shockwave, 339 deaths (with Shambling melee 308 the top family at
647); not the r2-r3 failure (Shamblings alive into the winter), which r3 fixed.

**Root cause**, two bugs against the intent that cones go off the raid:

1. Melee inside its boundary. The core's cone check passes any target within
   `IsWithinBoundaryRadius`, exact distance under max(its boundary radius,
   `MIN_MELEE_REACH` 2.0) at any bearing. `ReachCombatTo` (MeleeDistance 0.75)
   parks melee 0.3-2 yd off a target that moves and, once in range, never
   moves them out. `631_218` 1:42.180: reach melee puts Icodas at (96, 20.3),
   1.4 yd from Shambling 733; he is 0.6 yd off when its 2:03.5 Shockwave kills
   6 inside. About 10% of standing melee samples sit within 2 yd. `--shockwave`
   inside deaths: 25n 77, 25h 48 (12 and 1 on `3a80eba9f`, before DPS joined).
2. Casts 6 yd or more from its victim: 25n 28 of 154 kill 105, 25h 19 of 76
   kill 25; most follow a stun within 8 s. r3's `tanked` asked only that the
   victim be a tank, so DPS piled on a Shambling pinned away from its tank and
   took its threat. `631_237` Shambling 652 is pinned at (188, 4.7) from
   0:26.9 to 0:35.2 (pet Intimidation 0:23.1, holder HoJ 0:26.5, Charge Stun
   0:28.5, HoJ 0:32.5, Intercept 0:34.4); its 0:38.17 Shockwave flips mid-cast
   to Icndas, a feral druid carrying Icndag's Tricks of the Trade, and kills
   14. `631_218` Shambling 647 stands 26.6 yd off its tank at 0:36.7.

**Fix** (`src/Ai/Raid/ICC/LichKing/`):

- `State/LichKingTick.cpp:113` `Scan`: `AddInfo::held` replaces `tanked`: its
  victim a tank player in its melee reach, then kept while within 8 yd
  (`LkState::heldAdds`); `Jobs/LichKingTanks.cpp:285` `KillableShambling`
  reads it, so the pick and the add brake wait until it stands at its tank
  (`lk.line` still holds him while any Shambling lives).
- `Jobs/LichKingWalks.cpp:75` `UpdateBoundary`: a melee DPS whose pick is a
  Shambling on someone else, or with no pick (braked) the nearest Shambling
  (review fix: braked melee idle inside took 22 of the 132 inside hits),
  within 3 yd of its centre (3.5 once stepping),
  walks to the nearest of 16 spots 4 yd out on its back half, floor-checked
  and clear of traps (`WalkKind::Boundary` after plague, before trap reach;
  `GetLkStandWalk` runs it); probe `lk.boundary`. `TickLkEncounter` now
  computes the pick for melee DPS in phase one while a Shambling exists.
- Reader `--shockwave` (in `--summary`): per cast the victim and its distance,
  others hit inside 2 yd and in the cone, deaths; `lk.boundary` steps; tests.
- Boss doc: Shambling row, Duties (boundary, held), Decisions, Known gaps,
  Test runs; `docs/engine/pitfalls.md` cone entry: reach melee keeps nobody
  out.

Not fixed: stuns from the holder and pets still pin one away from its tank,
now with no DPS on it; ranged flips at 25h; Tricks of the Trade on melee DPS.

Shared code: none. pb-check (`PB_JOBS=4`) green.

**Next window should show:** `--shockwave` no one inside and far casts rare;
Shockwave deaths far under 229 (25n) and 110 (25h); `lk.boundary` steps in
most 25n pulls; `--shamblings` DPS a few seconds later than now with kill
times like 11-72 s; B and C reaching the first winter like A; Shambling melee
deaths in phase one not above 80 at 25n.

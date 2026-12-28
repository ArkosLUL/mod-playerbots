# Polish history: The Lich King

Older rounds of [the polish log](../the-lich-king.md), oldest first.

## Round 1 (build `71cd04ca2`)

**Read:** `w124-the-lich-king-25n-job1.md` and `w124-the-lich-king-25h-job2.md`
(head `71cd04ca2`, two builds after it). Traces 25n: A
`631_1_the-lich-king_1796590235`, B `631_5_the-lich-king_1796590219`, C
`631_6_the-lich-king_1796636227`; 25h: A `631_2_…_1796636227`, B
`631_3_…_1796636227`, C `631_4_…_1796636227`.

**Deaths per pull** (by cause): 25n A Raging Spirit 15, Soul Shriek 9,
Shambling 3, his melee 2, Shockwave 1; 25n B Shockwave 13, Raging Spirit 8,
Shambling 7; 25n C Shambling 19, Shockwave 9, his melee 2, Raging Spirit 2;
25h A Infest 14, Shambling 6, ghoul 5, his melee 4, Shockwave 3; 25h B his
melee 8, Infest 8, Shambling 8, Shockwave 5; 25h C Shockwave 13, Shambling 11,
his melee 5.

**Picked:** Shamblings on non-tanks (98 deaths, every pull).

**Root cause**, three threat leaks and a starved free tank:

- Non-tanks put threat on adds. Casts aimed at Shamblings by non-tanks in
  25n C's phase one: healers' Shoot 69 (Icndae 41, Icndac 28), three
  warlocks' Seed of Corruption 48 (`seed of corruption on attacker`), Serpent
  Sting, Living Bomb, Corruption, Shadow Word: Pain; the same in every pull.
  The Seeds land during the 5 s emerge (0:16.7-0:17.4), so the Shambling
  emerges onto a warlock: 25n C 647 on Icndav at 0:21.2, then back and forth
  between Icndal and the free tank Icndab until Icndal dies at 0:55.9; 712
  emerges at 1:22.2 on Icndal and kills Icndal, Icndar, Icndap, Icndad and
  Icndaf by 1:37.
- Healers run `dps assist` (Icndae OK at 0:12.36) and take ghouls, then
  Shamblings, as targets: `icc lich king target hold` and the resolver cover
  tanks and DPS only (`IsLkTargetHeld`, `LichKingTargets.cpp:496` at head).
- Army of the Dead ghouls take the first Shambling in four of six pulls
  (first victim) and hold it 8-30 s in the melee by him; 25h C's 6 Shockwave
  deaths came while its victim was an army ghoul.
- The free tank's pick was the nearest loose add, else its lowest own
  (`PhaseOnePick`, `LichKingTargets.cpp:176`): with ghouls always loose it
  stood at AT on a far ghoul, so 25n C Icndab cast 4 Swipes and 4 Mauls in
  110 s and never built threat on its Shamblings. Its taunt went to the
  nearest loose add (`AssignTaunts`, `LichKingTanks.cpp:222`): at 1:21.9 it
  taunted ghoul 701, and 712, emerged at 1:22.2, waited until 1:33.7.

**Fix** (bug: the strategy already says DPS ignore the adds and the add tank
holds the pile):

- `LichKingDefinition.cpp:79-83`: `icc lich king add dot hold` blocks
  `DebuffOnAttacker` for non-tanks while live; `healer target hold` blocks a
  healer's target pickers while live, and `ResolveTarget` hands a healer him
  in phase one, two, three and the outro (no skull), so a holy paladin keeps
  Judgement of Light; `army hold` blocks
  `army of the dead` in phase one and the winters.
- `AssignTaunts`: the free tank's taunt goes to the nearest loose Shambling
  first, and to no ghoul while a Shambling is still emerging.
- `PhaseOnePick`: the free tank picks its own lowest Shambling, else the
  nearest loose add (a Shambling first), else its lowest own add.
- Reader: `--shamblings` (each Shambling's first victim, time on tanks /
  non-tanks / others, victim changes; non-tank casts on Shamblings and ghouls)
  in `--summary`; Enrage and Frenzy now counted from casts, since aura rows
  never cover creatures (the old count read 0 with Enrage cast 9 times).

Shared code: none. pb-check (`PB_JOBS=4`) green.

**Next window should show** in `--shamblings`: each Shambling on a tank except
its first seconds after emerging, no first victim an army ghoul, non-tank
casts on Shamblings near zero (Tranquilizing Shot and heroic Frenzy duties
only); healers' `lk.target` `boss` in phase one; `lk.taunt` `add` on each
Shambling within about a second of emerging; Shambling melee and Shockwave
deaths far under 98 over six pulls. 25n should reach the first winter with
most of the raid alive.

**Verdict on the previous fix:** none, first round.

## Round 2 (build `6fb528b18`)

**Read:** `w125-the-lich-king-25n-job7.md` and `w125-the-lich-king-25h-job8.md`
(head `6fb528b18`, 30 pulls each, one per pool), and all 60 traces through
the reader and scratch scripts; rows cited below from 25n B
`631_204_…_1796645079` and 25n A `631_210_…_1796645187`.

**Deaths per composition** (top mechanics over 10 pulls; wipe range):

- 25n A 2:36-3:03: Shockwave 93, Raging Spirit 82, Shambling 82, ghouls 18.
- 25n B 2:23-4:01: Shambling 87, Shockwave 71, Raging Spirit 54, ghouls 26.
- 25n C 2:44-3:11: Raging Spirit 111, Shambling 81, Shockwave 51, Soul
  Shriek 19.
- 25h A 1:37-2:03: Infest 144, ghouls 57, his melee 54, Shambling 40.
- 25h B 1:20-1:50: Infest 106, his melee 71, ghouls 49, Shambling 47.
- 25h C 1:31-2:20: Infest 113, his melee 72, Shambling 59, ghouls 51.

**Verdict on r1:** works at 25n A, B, C: Shambling melee and Shockwave now
start at the first winter (median first death 2:00, against 0:21-1:37 on
`71cd04ca2`), and 26 of 30 pulls lose one member or none before it. What is
left: a member dies in a Shambling's first second at 0:21 (pulls 1, 10, 12)
or 1:21 (11, 29), and a DK's Death and Decay still ticks on Shamblings. 25h
A, B, C: no early collapse from Shamblings, but 6 pulls lose a member at
0:21-0:28 to an emerging one; the raid dies at the third Infest before
Shamblings matter. Over both, 63 of 117 Shamblings emerge onto a non-tank
member (28 healers, 24 ranged, 11 melee), 12 onto a pet, 42 onto a tank.

**Picked:** Shamblings alive into the first winter at 25n (Shambling melee
250, Shockwave 215, median first death 2:00). Every 25n pull enters the
winter with both Shamblings at 26-100% and 5-12 ghouls; the plague, the only
thing meant to kill them, does not. In the winter the free tank walks, forced,
to its spirit spot (7°, 62) beside the tank cluster with the pile on it and
dies 3-15 s in (1:40-2:24): `631_210` free tank Icntam 80% to 43% at 1:47,
dead at 1:56.9 despite two Lay on Hands; the loose Shamblings' Shockwave and
melee then hit the cluster. Killing them is a kill-order change: asked (State,
open questions), not implemented.

**Second, independent and small (bug):** a Shambling emerges onto its top
threat before the free tank's taunt. `631_204`: Shambling 660 seen at
0:16.195; the free tank Icniab picks loose ghouls through its emerge
(`lk.target loose` 656, 657, 659); 660 emerges at 0:21.233 onto Icniao
(ranged), who dies at 0:21.642; `lk.taunt add 660` at 0:21.784, 660 on
Icniab at 0:21.955. `AssignTaunts` (`LichKingTanks.cpp`) taunted only an
emerged add on someone else, so the taunt always trails the first swing.

**Fix:**

- `LichKingTick.cpp` `Scan`: each add's first-seen time (`LkState::addSeen`,
  `AddInfo::seenMs`).
- `LichKingTanks.cpp` `RisingShambling`: the Shambling nearest the free tank
  in the last 1.5 s of its 5 s emerge; `AssignTaunts` elects `emerge` on it
  when no emerged Shambling is loose. The taunt goes out 3.5-5 s after the
  spawn and its 3 s aura spans the emerge.
- `LichKingTargets.cpp` `PhaseOnePick`: the free tank's pick is that
  Shambling (`lk.target emerge`), so its own threat holds once the aura
  fades.
- Review: `AssignTaunts` (`ShamblingDue`) holds the free tank's taunt off
  ghouls in phase one 55.5-63 s after the last Shambling appeared
  (`LkState::shamblingMs`). On `6fb528b18` the second one appeared 60.4-61.1 s
  after the first, and the free tank's 8 s taunt cooldown ran through the
  emerge window of 20 of 59 second Shamblings, 15 of them after a ghoul taunt.
- Reader `--infest` (each cast: members hit, cleared past 90% with median and
  longest hold, deaths with it on, living healers' mana at the cast), in
  `--summary`; tests. 25h baseline over 30 pulls: casts 1 and 2 cleared in a
  median 4-5 s (2 and 20 died); cast 3 hit 715, cleared 468, 247 died, lowest
  healer mana median 67%; cast 4 265 died, mana 44%.

Shared code: none. pb-check (`PB_JOBS=4`) green.

**Next window should show:** `lk.taunt emerge` on each Shambling about 3.5-4 s
after it appears, the second one's too (no free tank ghoul taunt in the 4.5 s
before it), and `lk.target emerge` on the free tank; in `--shamblings`
the free tank as first victim of every Shambling spawned in range, non-tank
first victims far under 63 of 117; no death at 0:21-0:28 or 1:21-1:28 from a
Shambling. Infest rows at 25h unchanged (no Infest change this round).

## Round 3 (build `3a80eba9f`)

**Read:** `w127-the-lich-king-25n-job7.md` and `w127-the-lich-king-25h-job8.md`
(head `3a80eba9f`, 30 pulls each, one per pool), and all 60 traces through the
reader and scratch scripts (each Shambling's first victim, emerge taunt
timing, last snapshot; his health at 1:00 and 1:20); rows cited from 25n
`631_217_…_1796654872` and `631_209_…_1796654679`.

**Deaths per composition** (top mechanics over 10 pulls; wipe range):

- 25n A 2:43-3:14: Shambling 109, Shockwave 68, Raging Spirit 64, Soul Shriek
  19.
- 25n B 2:45-3:16: Shambling 89, Raging Spirit 68, Shockwave 62, Pain and
  Suffering 24.
- 25n C 2:39-4:45: Shambling 84, Raging Spirit 78, Shockwave 66, Soul Shriek 28.
- 25h A 1:29-2:21: Infest 135, ghouls 63, Shambling 53, his melee 53.
- 25h B 1:22-2:19: Infest 104, his melee 72, ghouls 51, Shambling 45.
- 25h C 1:36-2:33: Infest 110, his melee 69, Shambling 63, ghouls 50.

**Verdict on r2:** works. `lk.taunt emerge` lands on every 25n Shambling 3.4-4.5
s after it appears (both of them), and 54 of 60 emerge onto a tank (A 19 and
a pet, B 17, C 18); a member dies in a Shambling's first seconds in 2 pulls
(B: `631_209` heal at 1:21.9, `631_218` heal at 1:22.8), against 5 of 30 on
`6fb528b18`. 25h: the first Shambling onto a tank in 28 of 30, one early death
(`631_207` A, heal 0:21.2); the second onto a non-tank in 17 of 30, 9 of them
with no emerge taunt, because by 1:21 the free tank is dead or has taken the
holder's place (`--tanks`), the Infest collapse, not the taunt.

**Picked:** Shamblings alive into the first winter at 25n: melee 282 and
Shockwave 196 there (median first deaths 2:03 and 2:06), the top two at 25n
with the Raging Spirits they let through. All 60 25n Shamblings outlive the
winter's start: `631_217` Shambling 653 at 13% at 2:13 with the winter at
1:48, 678 at 55% at the end; he is at 76-79% at 1:20 in every pull. The
plague is the only thing meant to kill them and doesn't: a kill-order choice
the user answered with decision 11.

**Fix** (`src/Ai/Raid/ICC/LichKing/`):

- `State/LichKingTick.cpp` `Scan`: `AddInfo::tanked`, its victim a tank player.
- `Jobs/LichKingTanks.cpp`: `KillableShambling` (emerged, in combat,
  tanked); `UpdateLine` sets `lk.line` in phase one while a Shambling lives and
  he is at 72% or under, and `BrakedOnBoss` reads it as a brake on him for
  every non-holder; `UpdateBrake` adds the add brake per DPS bot
  (`LkBotState::brakedAdds`, 90% of the Shambling's victim's threat until 80%,
  `lk.addbrake`), since DPS out-threat a fresh taunt within seconds;
  `IsLkBrakedOn` for him or a Shambling.
- `Jobs/LichKingTargets.cpp` `PhaseOnePick`: a DPS bot's pick is a Frenzied
  Shambling (heroic melee, unbraked), else the lowest killable Shambling it
  isn't braked on, ranged only within 30 yd (`shambling`); a melee bot braked
  on one waits (`addbrake`), a ranged one turns to him; else him.
  `IsLkTargetHeld` holds a bot braked on either with nothing to pick.
- Brake trigger, stop action and multiplier stop and zero on any unit the bot
  is braked on. Area damage near a Shambling stays with the splash hold, so
  ghouls stay plague fodder.
- 72%: 2% over the winter's trigger (1.6M at 25n, 2.7M at 25h) for DoTs
  already ticking, pets and the holder, none of which the brake stops.
- Reader `--shamblings`: per Shambling the DPS sent to it and its last
  snapshot (`gone` or alive at the end), `lk.line` spans, `lk.addbrake` totals;
  tests.

Shared code: none. pb-check (`PB_JOBS=4`) green.

**Next window should show:** at 25n most DPS on each Shambling from about
0:22 and 1:22 (`--shamblings`), each `gone` before the first winter, which
starts later than 1:44-2:05; Shambling melee and Shockwave deaths in the first
winter far under 478; `lk.line` only with one alive under 72%; `lk.addbrake`
present, its time and the kill time saying whether the cap needs
Misdirection; no rise in Necrotic Plague deaths. 25h: fewer Shambling deaths
(161 melee, 76 Shockwave); Infest unchanged.

## Round 4 (build `d98c29b4a`)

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

## Round 5 (build `4f95646ef`)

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

## Round 6 (build `a0320f695`)

**Read:** `w133c-the-lich-king-25n-job4.md` and
`w133c-the-lich-king-25h-job5.md` (head `a0320f695`, 30 pulls each, one per
pool); all 60 traces through the reader (`--phases`, `--spirits`) and
scratch scripts (deaths per phase; each spirit flip off a live tank with the
new victim's `lk.spiritbrake`, `lk.target` and the time since the last taunt;
per spirit its first DPS cast, first taunt and arrival at its tank; Infest
damage, healing and healer activity at 25h; the spirit figures per
composition on `4f95646ef`'s 60 traces too); rows cited from 25n
`631_480_…_1796675906` (iccn24).

**Deaths by mechanic:** 25n Raging Spirit melee 238, Soul Shriek 201, his
melee 151, Infest 104, Shockwave 68, Shambling melee 41, Pain and Suffering
36, Remorseless Winter 27; by phase one 65, first winter 287 (spirit melee
111, Soul Shriek 57, Shockwave 43), phase two 484 (Soul Shriek 143, his melee
123, spirit melee 99, Infest 98), second winter 87. 25h Infest 356, ghouls
173, Shambling melee 161, his melee 151, Shockwave 97, all in phase one.

**Verdict on r5** (first winter, `4f95646ef` to `a0320f695`): A works (spirit
melee 58 to 28, Soul Shriek 22 to 7, spirit tanks dead 7 of 20 to 2 of 20);
C works (58 to 41, 44 to 22, 10 of 20 to 5 of 18); B partial (in the winter
10 times, not 6: spirit melee 49 to 42, Soul Shriek 10 to 28, tanks dead 5
of 10 to 10 of 19). The (7, 62) tank's nearest healer 13 yd (44), its
healing 3.1k/s (1.8k); phase two reached 25 to 28; deaths after a spirit
left a live tank 142 to 86. Flips off a live tank 87 to 76 (this round's
count): the brake doesn't stop them. Pain and Suffering in the first winter 8
to 14 (C 5 to 12), Remorseless Winter 25 to 27.

**Picked:** Raging Spirits at 25n (439). Phase two's 242 are leftovers on the
free tank by the stack, open question 1, not built; this round takes the
first winter's 76 flips off a live tank (ranged 59, melee 16, healer 1).

**Root cause**, a bug against the intent that each spirit stays on its spirit
tank: DPS start on a spirit at its spawn, before any tank holds it.
On `a0320f695` `WinterPick` (`Jobs/LichKingTargets.cpp:88`) handed ranged DPS
any spirit in combat within 30 yd and melee any after the held one,
`LatePhasePick` (`:303`) any in combat. Medians over 84 first-winter spirits:
the first DPS cast 0.4 s after it appears, the first taunt 3.5 s, at its tank
(a tank its victim within
6 yd) 5.0 s. A taunt only matches the top threat (`Spell::EffectTaunt`,
`MatchUnitThreatToHighestThreat`), so the threat DPS built before it, plus
spells in flight, procs and DoTs once the brake engages, pass 130% by the
aura's end: 47 of 72 flips came 2.9-3.4 s after the last taunt on the spirit,
and 59 of 76 new victims were braked at the flip or in the 3 s before.
iccn24 spirit 724: appears 3:00.455, ten ranged cast at it from 3:00.515, it
attacks Icnyan (elemental) 3:03.242, Icnyaa taunts 3:03.540, Icnyan braked
3:04.686 with a Lightning Bolt and an Overload still landing, the spirit on
Icnyan 3:06.736, then Icnyar, Icnyal, Icnyar until the next Hand of
Reckoning 3:11.032.

**Fix** (`src/Ai/Raid/ICC/LichKing/`):

- `State/LichKingTick.cpp:137` `Scan`: a spirit is settled once a tank
  player, its victim, has held it in its melee reach (then within 8 yd) for
  3 s (`SPIRIT_SETTLE_MS`); a new victim restarts the count
  (`LkState::spiritHolds`).
- `Jobs/LichKingTanks.cpp` `UpdateBrake`: a DPS bot is braked on an
  unsettled spirit while a bot tank can take it (a winter: either spirit
  tank; else the free tank), `lk.spiritwait`, so the pickers skip it, melee
  by the held spirit wait, and the brake's stop, multiplier and target hold
  keep `dps assist` off it (review: a bare no-pick let `dps assist` choose;
  on `a0320f695` its first cast after one hit a Raging Spirit 181 times in
  the 25N winters).
- Reader `--spirits`: per spirit how many DPS bots `lk.target` handed it and
  how long after it appeared the first did; `lk.spiritwait` spans. Test.
- Boss doc: Mechanics, Duties (`GetLkTarget`), Decisions, Known gaps, Test
  runs, What a trace answers.

Not fixed: phase two's leftovers (open question 1); Infest at 25h, which is
throughput (open question 2: at the third Infest 24 members take 13.3k, the
healers busy 100% of the time put 36k/s on them against 35k/s of ticks; the
only idle is priests' wands, 68 casts over 148 priest windows); B's spirit
tanks; his melee in phase two.

Shared code: none.

**Next window should show:** see Watch next r6; also no rise in deaths
"before a tank held it" on the spirits' summoners and no fall in spirits
killed inside the first winter.

## Round 7 (build `26d4d4ec6`)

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

## Round 8 (build `42a171ef9`)

**Read:** `w139-the-lich-king-25n-job5.md` and
`w139-the-lich-king-25h-job6.md` (head `42a171ef9`, 30 pulls each, one per
pool); all 60 traces through the reader (`--shriek`, `--shockwave`,
`--infest`, `--spirits`) and scratch scripts (deaths per phase and
composition; phase-two tank deaths against the first Soul Reaper; healer
casts, moves and shields around each Infest; Shambling and his victim changes
against Misdirection and Tricks windows), then the new `--redirects`; the
three cached guides against the code (decision 39). Rows cited from 25n
`631_302_…_1796718417` (iccn20, B) and 25h `631_307_…_1796718457` (icch18,
C).

**Deaths by mechanic:** 25n his melee 197, Soul Shriek 186, Raging Spirit
melee 157, Infest 111, Shockwave 95, Shambling melee 42, Ice Burst 33,
Remorseless Winter 27; by phase one 158 (Shockwave 69, his melee 37, Shambling
29, ghouls 19; 133 of them B's), first winter 167, two 483 (his melee 154,
Infest 103, Soul Shriek 98, spirit melee 95), second winter 71, three 38.
Reached: first winter 26, phase two 25, second winter 4, three 4. 25h all in
phase one: Infest 383, his melee 177, Shambling melee 168, ghouls 151,
Shockwave 69.

**Verdict on r7** (phase two, `26d4d4ec6` to `42a171ef9`): works in A and C,
partial in B. Soul Shriek deaths in phase two 204 to 98 (A 92 to 35, B 48 to
32, C 64 to 31; pulls reaching phase two A 10, B 7 to 6, C 9); `--shriek`
phase two 75 casts, 53 past the victim, 279 hit, 91 dead within 1 s (73, 62,
547, 207); the median victim spot (4, 20) in most pulls, the free tank on its
leftover spot. Spirit melee in phase two 131 to 95 (A 35 to 32, B 42 to 29,
C 54 to 34). Cost: his melee in phase two 129 to 154 (A 35 to 79, B 34 to 50,
C 60 to 25), with more alive into it. The first winter's Soul Shriek 61 to
64: the Quake hold is untouched.

**Guides against the code** (WT = Warcraft Tavern 10/25, WH = Wowhead; paths
under `src/Ai/Raid/ICC/LichKing/`; core = `boss_the_lich_king.cpp`, which
wins: Infest every 22-23 s, not 20):

| Tactic | Guide | Strategy (file:line) | Verdict |
|---|---|---|---|
| Holder | him near the centre, faced off the raid (WT, WH) | L1 (180°, 12), raid round C (`Jobs/LichKingStands.cpp:34-41`, `:105-109`) | matches |
| Adds | off-tank picks up ghouls and Shamblings, faced off the raid (WT, WH) | free tank's taunts and emerge (`Jobs/LichKingTanks.cpp:240-270`) at AT (90, 22) (`Jobs/LichKingCommon.h:116`, `Jobs/LichKingStands.cpp:111-116`); Misdirection and Tricks turned Shamblings onto the holder | bug, fixed this round |
| Ghouls | ignored, plague fodder (WT, WH) | area damage held near them (`Classes/LichKingMultipliers.cpp:79-103`) | matches |
| Shamblings | tanked, not killed (WT, WH) | DPS kill held ones (`Jobs/LichKingTargets.cpp:271-289`, `Jobs/LichKingTanks.cpp:285-288`) | differs, user decision 11 |
| Enrage | Tranquilizing Shot or Anesthetic Poison (WH) | hunters only (`Jobs/LichKingControl.cpp:151`) | differs, question 6 |
| Frenzy | stun the Shambling (WH) | heroic stun chain (`Jobs/LichKingControl.cpp:184`), melee kill it (`Jobs/LichKingTargets.cpp:262-269`) | matches |
| Necrotic Plague | dispel onto an add, or isolated (WT, WH) | carrier walks to the pile or isolates (`Jobs/LichKingPlague.cpp:29`, `:90`), one curer (`Jobs/LichKingDispels.cpp:119`, `:138`) | matches |
| Plague Siphon | the holder kept topped as his swing ramps (WT, WH) | healers' engine; the holder's buttons from 15 stacks (`Jobs/LichKingTanks.cpp:40`, `:453-454`) | matches |
| Infest | heal everyone past 90% (WT, WH) | healers' engine | matches |
| Infest | Power Word: Shield over the raid first (WH) | none: priests' generic nodes | differs, question 1 |
| Shadow Trap | step away (WT, WH) | dodge and reach (`Jobs/LichKingTraps.cpp:108`, `:161`) | matches |
| Remorseless Winter | to the ice past 45 yd; kill the adds, then cure the plague isolated (WT, WH) | winter radii 51/57 (`Jobs/LichKingStands.cpp:43-48`); leftover adds (`Jobs/LichKingTargets.cpp:160-181`); isolate (`Jobs/LichKingPlague.cpp:90`) | matches |
| Pain and Suffering | spread off its cone (WT) | two clusters (`Jobs/LichKingStands.cpp:203-288`) | matches |
| Raging Spirits | tanked at once, faced out, burned (WT, WH) | one per spirit tank (`Jobs/LichKingSpirits.cpp:82-131`), taunts (`Jobs/LichKingTanks.cpp:215-226`), DPS after the settle (`:357-361`) | matches |
| Soul Shriek | dispel the silence (WH) | `Jobs/LichKingDispels.cpp:182` | matches |
| Ice Spheres | ranged, hunters first (WH) | sphere guards (`Jobs/LichKingStands.cpp:242-250`), nearest to its victim (`Jobs/LichKingTargets.cpp:129-142`) | matches |
| Quake | back in before the edge falls (WT, WH) | `Jobs/LichKingWalks.cpp:45`, `:216` | matches |
| Phase two stack | him at the centre, raid stacked at his back (WT, WH) | holder (0, 3), stack (180, 5) (`Jobs/LichKingStack.cpp:32-34`, `:91`) | matches |
| Leftover spirits | off-tank holds them on top of him, cleaved (WT) | 16 yd north of the free tank's spot (`Jobs/LichKingStack.cpp:39`, `:55`) | differs, user decision 33 |
| Defile | target runs out; spread for each cast (WT), regroup (WH) | target runs, Nitro past 15 yd (`Jobs/LichKingDefile.cpp:39`, `:235`; `Classes/LichKingActions.cpp:29-50`); the stack stays | differs, question 3 |
| Soul Reaper | tank swap, planned externals (WH) | swap and the tank's buttons (`Jobs/LichKingTanks.cpp:204-206`, `:443-475`) | differs, question 2 |
| Val'kyrs | stuns, slows, focus; heroic: off at 50% (WT, WH) | buckets, stuns, slows (`Jobs/LichKingValkyrs.cpp:87`, `:165`); siphon taunts (`:318`) | matches |
| Val'kyrs | him dragged to them for cleave (WH) | holder stays (`Jobs/LichKingStack.cpp:32`) | differs, question 4 |
| Val'kyrs | warlocks and hunters by the edge (WH) | they stack (`Jobs/LichKingStack.cpp:170`) | differs, question 5 |
| Vile Spirits | raid to the far side, a soaker pops them (WT, WH) | side flip, soaker, Frost Trap (`Jobs/LichKingVile.cpp:89`, `:110`, `:185`) | matches |
| Harvest Soul | kill the warden, kick Soul Rip, heal Terenas (WH) | `Jobs/LichKingFrostmourne.cpp:163` | matches |
| Heroic Frostmourne | one group, Wicked Spirits killed, bombs dodged (WH) | leader dodge (`Jobs/LichKingFrostmourne.cpp:97`), Wicked Spirits (`Jobs/LichKingTargets.cpp:459-486`) | matches |
| Return | spread off the Defile on landing (WH) | Defile run (`Jobs/LichKingDefile.cpp:235`) | matches |
| Composition | 2 tanks, healers per raid size (WT, WH) | 2 tanks, 4 healers at 25 (decision 39) | matches |

**Picked:** threat redirects. Infest, the top killer, shows no bug: healers
cast all the time, and the missing shield blanket is question 1. The
redirects are a bug behind the Shamblings (237 at 25h, 137 at 25n) and B's
phase-one wipes.

**Root cause:** Misdirection (`misdirection on main tank`) and both Tricks of
the Trade actions (`tricks of the trade on main tank`; `tricks of the trade`
on the rogue's target value, its top-AP melee after 10 s) ran unheld; the
recipient takes its caster's threat on any unit, and the brakes
(`Classes/LichKingMultipliers.cpp:39-65`) hold the caster, not the recipient.
`--redirects` on `42a171ef9`, windows: 25n Misdirection holder 501, other
tank 91, Tricks holder 212, melee 322, other tank 30; 25h Misdirection
holder 152, other tank 13, Tricks holder 45, melee 78, other tank 4. Turns
onto a recipient: 25n a Shambling 15 (holder 7, free tank 5, melee 3), a
spirit 39 (holder 28), him onto a melee 15; 25h him onto a melee 23, a
Shambling 14 (holder 8). A Shambling at AT turned onto the holder at L1 fires
Shockwave across the raid: 8 such casts killed 47 at 25n. iccn20: 1:39.758
Shambling 688's Shockwave on the holder Icnuaa 21.1 yd off, 11 in the cone,
11 died, the turn inside Icnuar's Tricks; the same in iccn26 at 0:40 (13
died), iccn17 1:40 (10), iccn21 1:41 (7), and iccn9 1:41 onto a melee with
Tricks (8). icch18: him onto Ichsam (melee) at 0:09.429 inside Ichsag's
Tricks and 0:11.686 inside Ichsat's; Ichsam dead at 0:13.56 to a 44.7k swing.

**Fix:**

- `Classes/LichKingMultipliers.{h,cpp}` `IccLichKingRedirectMultiplier`,
  live (`LichKingDefinition.cpp`): zeroes `CastMisdirectionOnMainTankAction`,
  `CastTricksOfTheTradeOnMainTankAction` and `CastTricksOfTheTradeAction`
  unless the recipient is the holder and the caster's resolver pick is him.
  The pull's redirect onto the holder stays.
- Reader `--redirects` (not in `--summary`): windows by recipient, `holder`
  off `lk.tank`; each turn of him, a Shambling or a Raging Spirit onto a
  window's recipient. Tests.
- Boss doc: Rules, Decisions, Test runs, What a trace answers.

Not fixed: Infest at 25h (question 1); phase two's entry, its tank deaths in
the first 10 s not yet traced to a cause; the Quake hold.

Shared code: none.

**Next window should show:** see Watch next r8.

## Round 9 (build `f89dd28f9`)

**Read:** `w141-the-lich-king-25n-job1.md` and
`w141-the-lich-king-25h-job2.md` (head `f89dd28f9`, 30 pulls each, one per
pool); all 60 traces through the reader (`--redirects`, `--infest`,
`--shockwave`, `--shamblings`) and scratch scripts (deaths by phase and
mechanic; tank deaths around phase two's start with their last hits, his
victims and the tanks' `lk.taunt`, `lk.stack`, `lk.defensive`; Power Word:
Shield casts and shielded members per phase one Infest; Shamblings killed and
Shockwaves on the holder from afar, against the `42a171ef9` traces).

**Deaths by mechanic:** 25n Raging Spirit melee 197, Soul Shriek 181, his
melee 135, Infest 134, Remorseless Winter 63, Shockwave 52, Shambling melee
49, Pain and Suffering 46; by phase one 36, first winter 247 (spirit melee
82, Soul Shriek 47, Shockwave 43, Shambling 39), two 409 (Infest 121, his
melee 104, Soul Shriek 97, spirit melee 54), second winter 175, three 61.
Reached: first winter 30, phase two 26, second winter 10, three 5. 25h all in
phase one: Infest 354, ghouls 173, Shambling melee 161, his melee 158,
Shockwave 83.

**Verdict on r8** (redirects, `42a171ef9` to `f89dd28f9`): works in all six
comps. Windows: 25n Misdirection holder 354 (other tank 1), Tricks holder 152
(melee 322 before); 25h Misdirection holder 112 (tank 1), Tricks holder 38
(melee 78 before). Turns: him onto a melee 25h 23 to 0, 25n 15 to 0; him onto
the holder 25h 27 (18 before 0:20, meant); a Shambling onto the holder 25n 5
(15 onto recipients before), 25h 10 (14); a spirit 39 to 1. Shockwaves on the
holder from more than 10 yd: 25n 5 casts killing 42 to 0, 25h 3 killing 5 to
1 killing 3. 25n phase one deaths 158 to 36 (Shockwave there 69 to 9), B's
phase-one wipes 4 to 0, phase two reached 25 to 26, the second winter 4 to
10. Cost: 25h Shamblings killed 12 to 5 of about 60 (25n 86 of 103 to 87 of
101); 25h Shockwave deaths 69 to 83.

**Phase two's entry** (decision 48's gate): not fixed. Pulls with a tank
death within 11 s of its start: A 2 of 10, B 6 of 7, C 6 of 9 (`42a171ef9`:
4 of 10, 5 of 6, 6 of 9); 16 of the 28 deaths the bear druid's: iccn11
Icnlab (holder) +1.7 s and +7.1 s to his melee after spirit melee and Soul
Shriek; iccn3 Icndab +6.5 s, +8.9 s spirit melee 22-26k; iccn24 Icnyab
+3.3 s, +10.6 s; iccn29 Icofab -8.9 s. So decision 48 waits.

**Picked:** Infest (488 over both difficulties, 354 at 25h), by decision 47.
No bug behind it: the strategy left shields to the priests' generic nodes,
3.4 shield casts in the 12 s before each 25h landing, 0.6-3.2 members
shielded at each hit. The phase two entry is not small (a tank's survival
through the Quake hold), so it is next round's candidate.

**Fix:**

- `Jobs/LichKingInfest.{h,cpp}`: `UpdateInfest` in the duty pass reads his
  Infest cast (start = now less its elapsed cast time) and opens `lk.infest`
  in phase one from 8 s before each landing: the first from the pull (cast
  at 5 s, lands at 7 s), the next 24.5 s after the last cast began, open
  through a cast and at most 5 s past a late one. `GetLkInfestShieldTarget`:
  a priest bot, Power Word: Shield known and ready, shields the member with
  the lowest health points in range (40 yd) and sight without Weakened Soul.
- `IccLichKingInfestShieldTrigger` and `Action` at `ACTION_RAID` + 9.5 (below
  the plague cure and walk, above every heal).
- Reader `--infest`: members shielded at each hit (an absorb on the hit's
  stamp counts, the hit's own removal comes first), the `lk.infest` windows
  and shields cast inside them. Tests.
- Boss doc: Infest row, Duties, Decisions, Targets, Test runs, What a trace
  answers.

Not fixed: phase two's entry; Infest in phase two (question 1); the Quake
hold's Soul Shriek.

Shared code: none.

**Next window should show:** see Watch next r9.

## Round guide (build `f89dd28f9`)

**Read:** the video guide `_guides/text/the-lich-king.video.md` with its
sheet maps (`img/sheet/the-lich-king/`), the review's section on it, and the
older WT and WH guides where it is silent. Baseline `--guide` (new reader
section) on the four newest traces, build `f89dd28f9`: 25n
`631_12_the-lich-king_1796730473` (A), `631_20_the-lich-king_1796730471`
(A), 25h `631_59_the-lich-king_1796730553` (C),
`631_60_the-lich-king_1796730550` (A). `postmortem.py --coverage` on
`631_20` and `631_60`: every silent node handles a phase those pulls never
reached or a case that never arose (totem swap), none dead.

**Baseline** (25n `631_12`, `631_20`; 25h `631_59`, `631_60`):

| Line | `631_12` | `631_20` | `631_59` | `631_60` |
|---|---|---|---|---|
| enrage | 4: tranq 3, open 1 FAIL | 4: tranq 4 PASS | 3: tranq 2, open 1 FAIL | 3: tranq 1, gone 1, open 1 FAIL |
| reaper swap | - | 2/2 PASS | - | - |
| reaper cover | 0/1 FAIL | 0/7 FAIL | - | - |
| infest cover | 0/12 FAIL | 0/20 FAIL | 1/4 FAIL | 2/4 PASS |
| lust | PASS | PASS | PASS | PASS |
| tanks | paladin holder FAIL | FAIL | FAIL | FAIL |
| valkyr split | 1/2 FAIL | 3/9 FAIL | - | - |
| valkyr drops | 0 PASS | 0 PASS | - | - |
| push | - | 17 DPS on a bucket past 41% FAIL | - | - |
| side | - | 18.7 yd FAIL | - | - |

No Enrage was cut short in its cast (`stopped` 0 everywhere); no return from
Frostmourne.

**Root cause, Enrage:** `AssignTranquilize` picked a hunter only while
`CanCastSpell` passed in the 250 ms duty pass, global cooldown and casting
included, so a busy hunter was skipped and nothing else answered on normal.

**Tactics changed** (all difficulties unless the mechanic is heroic only):

- Enrage: two stunners per cast, global cooldown under the cast's time left,
  dropping their cast; hunters assigned at any global cooldown, kept, and
  pulled off a cast for a landed Enrage; chained stuns on one no hunter
  answers (`Jobs/LichKingControl.cpp`, `State/LichKingTick.cpp` reads the
  cast).
- Soul Reaper: the free tank taunts on every one; one external per victim
  (Pain Suppression, Hand of Sacrifice, Guardian Spirit; `lk.external`).
- Infest: one raid cooldown per hit in phases one and two and per heroic
  return, in turn over Aura Mastery, Divine Sacrifice, Anti-Magic Zone,
  Divine Hymn, Tranquility (`lk.cover`); their class nodes blocked in phases
  one and two (`Jobs/LichKingInfest.cpp`).
- Tanks: a non-paladin holder first (`PreferredHolder`).
- Val'kyrs: melee on the first carrier, ranged on the second; the free tank
  out of the pool; from 41% in phase two no buckets and no siphoner pick.
- Phase three anchor 32 yd out (`SIDE_R`, was 20); lust also in phase three
  once no Raging Spirit lives.
- Review: the cover holder's cast is broken inside its window (it waited on
  `CanCastSpell`, so a healer mid heal or moving missed it); the add tank's
  Enrage button waits while a stun holds the Shambling.

**Answers replaced:** plan decision 48 (externals waited on phase two's
entry); the boss doc's WH lines "swap once the tank has nothing left",
"Enrage answered by hunters only, stuns only on heroic Frenzy", "lust in
phase one" and balanced Val'kyr buckets.

**Dead code removed:** `ReaperUncovered` (`LichKingTanks.cpp`),
`HoldsRagingSpirit` and the balanced `DealBuckets` (`LichKingValkyrs.cpp`;
`IccBalancedGroupSizes` stays, Blood-Queen, Marrowgar and Saurfang use it),
the reader's "Frenzy is heroic only" branch. `ICC_BUCKET_MARKERS`,
`IccRtiNameForBucket` and `IccEnsureIconOn` have no caller but sit in shared
`ICCSharedHelpers`, left alone.

**Not applicable:** heroic Spirit Warden (normal only here); the sheet's
"Wicked Spirits" are two adds, both handled; dragging him to the edge at 40%
(he walks to C wherever he stands).

**New coordinates** (z 840.857, gameobject floor, navprobe can't read it):
phase three anchors (him) east (503.63, -2156.66), west (503.63, -2092.66);
holder (503.63, -2159.66), (503.63, -2089.66); free tank (505.00,
-2160.42), (502.26, -2088.90); stack centres (503.63, -2151.66),
(503.63, -2097.66), nodes within 4 yd of them.

Shared code: none.

**Next window should show:** `--guide` per pull: `enrage` open 0 with
`stopped` above 0; `reaper swap` every one; `reaper cover` two thirds or more,
`lk.external` notes on each; `infest cover` half or more, `lk.cover` notes at
each Infest; `return cover` every heroic return; `lust` PASS; `tanks` PASS in A
and C (B has no paladin); `valkyr split` every wave; `valkyr drops` 0; `push`
no bucket past 41%; `side` 28 yd or more (was 18.7). r9 (`--infest`):
`lk.infest` windows in every phase one pull, members shielded at each 25h hit
well above 0.6-3.2. Cost: healer throughput while Divine Hymn or Tranquility
channel; the Shambling melee and Shockwave deaths with stunners leaving casts;
Val'kyr drops at 25n after the 41% push.

## Round 10 (build `f1cd37a61`)

**Read:** `w144-the-lich-king-25n-job17.md` and
`w144-the-lich-king-25h-job18.md` (head `f1cd37a61`, 30 pulls each), `--guide` on all 60 traces, the new
guide lines (below) run back over them, and scratch reads of the traces:
Nitro Boosts by walk and phase, Remorseless Winter ticks per walker, the
Shambling spawn spots against candidate add tank spots, and his walk at 70%.

**Deaths by mechanic:** 25n Raging Spirit melee 259, Soul Shriek 203, his
melee 146, Remorseless Winter 108, Infest 95; 25h his melee 256, Shambling
melee 206, ghoul melee 182, Shockwave 161, Infest 144.

**Failure:** the user fixed the change set to the guide decisions above, so
no failure was picked from the ranking. Evidence per decision:

- 91 ghouls: ghoul melee killed 182 at 25h, in all 30 pulls; the splash hold
  kept area damage off them (a median 4 of 12 dead by the wipe).
- 92 add tank: Shockwave killed 161 at 25h, 137 of 138 members hit past the
  victim; AT at (90°, 22) sat a median 22.9 yd (90th percentile 37.1) from
  the spawns, its cone pointing across the floor.
- 96 healers: a tank was the first death in 15 of 30 25h pulls; healing had
  no split.
- 114 Nitro: a median 26 boosts a pull at 25n, mostly winter stands where
  they changed nothing (deaths 3 among users, 1 among walkers); 18 uses at
  25n and 17 at 25h fit no hazard at all.
- 86, 87, 88, 123 phase two: members stood a median 1.9 yd apart at Defile
  landings, him 19.5 yd from the nearest Val'kyr, 5.5 yd from C at 40%; no
  Circle or Disengage ever cast.
- 95, 97: no Divine Sacrifice on Vile Spirits (phase three reached in 8
  pulls), stones only from the default warlock strategies.

**Fix** (every difficulty and size; the heroic siphon untouched):

- 91: splash holds only Shamblings not yet at their tank or ones the bot is
  braked on; ghouls are cleaved (`Jobs/LichKingPlague.cpp`).
- 92: AT moved to (160°, 24); a free tank holding a Shambling within 8 yd of
  it stands 2.5 yd past it from C (`addtank face`), so the cone points out.
  The old pile point stays as the lattice's cut, keeping 13 nodes
  (`Jobs/LichKingStands.cpp`, `LichKingCommon.h`).
- 96: `lk.healer` assigns two tank healers (paladin, discipline priest,
  druid, shaman, holy priest first), one free from five, the rest raid; a
  split heal node at ACTION_RAID + 1.5 heals the lowest tank under the
  almost-full threshold or the lowest other member under medium
  (`Jobs/LichKingHealers.cpp`).
- 97: warlocks by guid stone the main tank and the first two healers, from
  30 yd, between pulls too; their own `soulstone` held on the Frozen Throne.
- 95: one paladin bot a wave with Divine Sacrifice ready and 50% health,
  Divine Guardian first, casts it once a woken Vile Spirit is within 12 yd of
  the stack (`Jobs/LichKingVile.cpp`, `lk.vile` `sacrifice`).
- 86: at each Defile cast the other bots, not tanks, edge casters, chasers,
  soaker or trapper, walk to their node offset × 4 from the stack centre, 14
  yd off the landing (`Jobs/LichKingDefile.cpp`, `spread`).
- 87: while a Val'kyr carries, the phase two set turns to the first carrier
  and drags him up to 32 yd toward it (`p2 drag`); the leftover spirit spot
  turns 90° either way when fouled (`Jobs/LichKingStack.cpp`).
- 88: warlock and hunter DPS on a carrier stand 36 yd out on its bearing
  (`edge`); a warlock lays Demonic Circle: Summon at its node; within 3 s of
  the wave's end one 12 yd off Teleports, a hunter Disengages
  (`Jobs/LichKingValkyrs.cpp`, edge cast node).
- 123: from 43% to 40% with no carrier he goes 34 yd north (`p2 edge`); DPS in
  reach hit him on both walks back to C (`walkback`,
  `Jobs/LichKingTargets.cpp`). The 70% check in the core
  (`boss_the_lich_king.cpp:774-791`: passive, MovePoint to C, attackable, 2.5
  s cast on arrival, he runs at about 12 yd/s): dragging him from (179°,
  19.5) to the intro stop at 38.6 yd adds about 1.6 s of walk but costs about
  2.6 s of melee chase and leaves the lattice's reach, so no 70% drag.
- 114: Nitro only on a walk past 8 yd that is late without it: plague under
  its time left plus 0.5 s, Quake over its cast's time left, Defile over its
  2 s cast, winter stands where the time outside 45 yd after the landing
  costs 75% of health (`Jobs/LichKingWalks.cpp`, `Classes/LichKingActions.cpp`).
- Reader: ten `--guide` lines with tests (`healer split`, `soulstones`,
  `ghouls`, `add tank`, `valkyr drag`, `edge casters`, `edge walk`, `defile
  spread`, `sacrifice`, `nitro`); `edge` joins the Val'kyr bucket rules.
- Review: the edge walk waited only for no carrier, so it began in a new
  wave's 2.5 s before its grab and beside heroic siphoners; it now starts
  once no Val'kyr lives and holds until one carries. The Vile Spirits
  sacrifice drops Divine Sacrifice once Divine Guardian is up, as every
  other cover does.

**Skipped by composition:** no warlock, no stones or Circle; no hunter, no
Disengage; no paladin with Divine Sacrifice ready, no Vile sacrifice; under
four healers one tank healer, under five no free one.

**New coordinates** (z 840.857, gameobject floor, navprobe can't read it):
AT (481.08, -2116.45), the free tank, with the Shamblings it holds about 2.5
yd inward near (483.43, -2117.31); edge anchor (537.63, -2124.66), him, with
the holder at r 37 and the stack at r 29 on that bearing; the drag anchor up to 32 yd from C
on the first carrier's bearing; edge casters 36 yd from C on their carrier's
bearing; Defile spread spots up to 16 yd from the stack centre.

Shared code: none.

**Verdict on the previous fix:** see the guide row in Fixes in place.

**Next window should show:** see Watch next.

## Round 11 (build `f094c7a60`)

**Read:** `w145-the-lich-king-25n-job5.md` and `w145-the-lich-king-25h-job6.md`
(30 pulls each, all wipes), `--guide` on all 60 traces and on the 60 of
`f1cd37a61`, `--phases`, `--shamblings` and scratch reads: Shambling victims
by tank role, AoE taunts against his distance, role swaps, `lk.line` spans
with his health, casts on him under the line, deaths per Infest hit by
healers alive.

**Deaths by mechanic:** 25n Soul Shriek 209, his melee 171, Infest 169,
spirit melee 157, Shockwave 101, Shambling melee 52; by phase against
`f1cd37a61`: phase one 7 → 95 (Shockwave 52), the first winter 98 → 243,
phase two 586, held a median 38.9 s (274.5). 25h Shambling melee 241, his
melee 213, Shockwave 199, Infest 177, ghoul melee 143, all in phase one.

**Failures and causes:**

- Shamblings on the holder: their time on the holder at 25n went from 10.8 s
  to 155.4 s over 30 pulls; phase one role swaps with both tanks alive 1 →
  53 (25h 45 → 51). Of 23 Challenging Shouts and Roars at 25n, 22 had him
  within 15.5 yd and 18 role swaps came right after one (iccn2 0:50.650: the
  free tank's shout took him, `lk.tank` flipped, the old holder taunted the
  add back). `AoeTauntSpell` (`Jobs/LichKingTanks.cpp`) checked only the
  spell. 20 Shamblings turned from the free tank onto the holder, most after a
  holder Thunder Clap, Swipe (Bear) or Shockwave, the add 9.4-10.7 yd off at
  AT: the splash multiplier let every tank through
  (`Classes/LichKingMultipliers.cpp:81`).
- Shamblings into the first winter: under `lk.line` non-holders still hit him
  (25n: about 1,100 pet casts, Shadow Bite 318, Frostbolt 253; Death and
  Decay 111, Starfall 50): `IccLichKingBrakeStopAction` stopped the bot, never
  its pets. Lines lasted 1-83 s from 70.3-72% down to 70%.
- Infest: deaths per hit with four healers alive, 25n phase two 1.3% → 25.5%,
  three 3.5% → 18.8%; 25h phase one four 21.3% → 29.0%. The split heal node
  (`LichKingDefinition.cpp:77`, ACTION_RAID + 1.5) casts single-target heals
  ahead of the engine's Chain Heal, Circle and Prayer of Healing, and under
  five healers nobody keeps the engine.
- Enrage open (25n 3 → 14 in phase one) follows the flips above.

**Fix** (every difficulty and size):

- No Challenging Shout or Roar while him within its 10 yd reach plus 2 yd,
  at the election and the cast (`Jobs/LichKingTanks.cpp`).
- In phase one, with a free tank assigned, the holder's area damage within 12
  yd of a Shambling not on it is held while that one is not yet held at its
  tank or its victim leads the holder's threat by under 40k
  (`HolderMayFlip`, `Jobs/LichKingPlague.cpp` `GetLkSplashAdds`); the free
  tank stays unheld.
- The brake also fires on a braked bot's pet or guardian whose victim it is
  braked on: the minion's cast stops, it goes to the bot's pick, else all
  are called back (`Classes/LichKingTriggers.cpp`, `LichKingActions.cpp`).
- Raid healers skip the split while the engine's `group heal setting` fires
  (`Jobs/LichKingHealers.cpp`).
- Reader: `--guide` `holder adds` and `winter adds`, `--tanks` phase one
  holder swaps and area taunts near him, with tests. On
  `f094c7a60` `holder adds` passes 18/30 at 25n and 16/30 at 25h, `winter
  adds` 13/29 at 25n (27/30, 22/30 and 30/30 on `f1cd37a61`).

Shared code: none.

**Verdict on the previous fix:** r10 in Fixes in place.

**Next window should show** (`--guide` per pull):

- `holder adds` 0 at 25n and 25h; `--tanks` no Challenging Shout or Roar
  with him within 15.5 yd (22 of 23 at 25n, 13 of 14 at 25h), phase one
  holder swaps to the free tank near 0 (55 at 25n, 37 at 25h); `add tank`
  back to 30/30 at 25n.
- `winter adds` 0 at 25n; `--shamblings` no pet casts on him under `lk.line`
  (about 1,100 on `f094c7a60`).
- `--infest`: deaths per phase two Infest hit back near `f1cd37a61` (1-5%
  with three or four healers); Chain Heal, Circle and Prayer of Healing back
  in the healers' mix; `healer split` must not drop.
- `enrage` back to 28/30 at 25n; phase two held as long as on `f1cd37a61`
  (median 274.5 s against 38.9 s).
- Cost: the holder's threat on him (more brake trips), Thunder Clap's slow on
  him less often, Infest deaths at 25h phase one.

## Round 12 (build `f6aff54e5`)

**Read:** `w147-the-lich-king-25n-job5.md` and `w147-the-lich-king-25h-job6.md`
(30 pulls each, all wipes), `--guide` on all 60 traces, `--tanks`, `--adds`,
`--shamblings`, `--infest`, `--defile` and 25n `--phases`, and scratch reads:
Enrage casts against the Shambling snapshots and stun casts (stop time,
stunners, call to cast), Defile and Val'kyr cast times from the Quake, group
heals a minute by phase and casts on him under `lk.line`, both against
`f094c7a60`.

**Deaths by mechanic:** 25n Soul Shriek 240, Infest 212, his melee 199,
spirit melee 134, Shockwave 56, Shambling melee 36, Ice Burst 30; phase two
held a median 50 s. 25h Shambling melee 305, his melee 178, Infest 174,
Shockwave 164, ghoul melee 151, all in phase one.

**Failures and causes:**

- Enrage: the reader called a cast stopped only when the Shambling showed no
  cast by 850 ms, but a completed cast first shows none at 1,014 ms or later,
  and a stun landing 0.8-1.0 s in still cut 6 of 14 casts (0.5-0.8 s: 42 of
  50). Read as "no cast before its cast time ends", `enrage` passes 22/30 at
  25n (A 7, B 7, C 8) and 10/30 at 25h (2, 4, 4), not 17 and 6. Of the 41
  phase one Enrages still open: about 11 had only Holy Wrath called (20
  yd/s travel; a lone one cast at 264-398 ms mostly missed, with another
  stunner it held only under 450 ms); about 12 had no stun call, mostly 25h
  Shamblings loose on non-tanks with no stunner in reach; the rest were
  called 0.2-0.5 s in (200 ms scan, then the 250 ms duty pass) and landed at
  0.70-0.97 s or missed, or a paladin tank's Hand of Reckoning (RAID + 13)
  went before its stun (RAID + 8). Call to cast: Hammer of Justice a median
  117 ms (tail 640), Kidney Shot 50 ms.
- Defile spread fails 11 of 19: spreading at the 2 s cast is too late
  (decision 146). On 25n traces Defile came at Quake + 38.5-38.7 s, then
  every 32.5 s, pushed to the wave + 5 s whenever a Val'kyr wave (Quake + 20
  s, then 45 s) fell within 5 s (205.2-205.4, 340.4, 475.6 s).
- 25h adds (`add tank` 6/30, `ghouls` 9/30) and `edge casters` 4/27: not
  root-caused this round.

**Fix** (every difficulty and size):

- Defile pre-spread: `UpdateQuake` records the Quake's cast start
  (`Jobs/LichKingWalks.cpp`); `UpdateDefileDue` and `DetectDefileCast`
  (`Jobs/LichKingDefile.cpp`) keep the next Defile and Val'kyr wave as the
  script schedules them, and from 3 s before the due cast until it starts (at
  most 2.5 s past due) the bots that spread walk to their spread spots
  (`lk.defilerun` `prespread`); the cast re-picks spots with the landing
  check as before.
- Enrage: only instant stuns on the cast, at assignment and cast, so no Holy
  Wrath or Intimidation; both stay for unanswered Enrages and Frenzy
  (`Jobs/LichKingControl.cpp`). The scan that first sees a new Enrage cast
  reruns the duties at once (`State/LichKingTick.cpp`).
- Reader: `enrage` reads stopped as no cast before its cast time ends;
  `--defile` counts the `prespread` bots before each cast; tests.

Shared code: none.

**Verdict on the previous fix:** r11 in Fixes in place.

**Next window should show:** see Watch next.

## Round 13 (build `f12edcb70`)

**Read:** `w148-the-lich-king-25n-job5.md` and `w148-the-lich-king-25h-job6.md`
(30 pulls each, all wipes), `--guide` on all 60 traces, `--tanks`, `--adds`,
`--shamblings`, `--shockwave`, `--shriek`, `--defile` and `--phases`, and
scratch reads: each emerge against the free tank's distance to its spawn,
spawn bearing and range from him over 183 Shamblings, tank forms and hits on
tanks at the pull, Enrage casts against stun calls, his health at each line
release and Shambling spawn, Val'kyr waves against deaths and the pull's end.

**Deaths by mechanic:** see State, Compositions.

**Failures and causes:**

- `add tank`: the free tank stands at AT and never closes past Taunt's 30 yd.
  Emerges with it more than 30 yd off: 12 of 61 at 25h, 11 of 108 at 25n;
  each had its emerge taunt elected but never cast (`GetLkTauntTarget` needs
  30 yd and the movement owner vetoes reach), and went first to a non-tank.
  Killing Shockwaves at 25h by victim: holder 41, free tank 27, ranged 20,
  melee 16, healer 9, stand-in 4 (icch1: the holder died at 1:22.5, the free
  tank took over at L1 with its Shambling, and the cone killed 6). At 25n
  they come mostly in winter1 (3:37-4:50) off a Shambling alive into it, at
  the spirit and tank cluster spots (45 deaths, the free tank its victim).
- Tank forms: in B at 25h (warrior and druid tanks) the warrior lacked
  Defensive Stance at the pull in 7 of 10 and died in 6 (icch2, 29, 8, 14,
  23, 11); the druid out of Bear Form took a 103k hit (icch11), iccn23's
  druid 72.9k at 3.3 s. The class stance trigger (HIGH + 9) ranks under the
  raid rows, and nothing takes the form in the intro.
- `winter adds`: in 7 of 10 failures (iccn14, 24, 13, 28, 19, 17, 15) the
  line released at 70.9-73.5% when the third Shambling died, too close to
  the fourth spawn at 0.15-0.2% a second, so it spawned with him at 70.x%.
  In 3 (iccn25, 26, 4) leaks over a long hold took him from 71.5-71.8% to
  70% in about 42 s (a Water Elemental's Frostbolt, the holder DK, Deep
  Wounds, Starfall).
- `edge casters`: mostly the reader, judging waves the wipe cut off (iccn14,
  3, 30, 1, 13, 19 and the last of iccn25, 8, 28, 11, 9) and waves whose edge
  casters all died first (iccn20, 29).
- Soul Shriek at 25n, not fixed: phase two 112 casts, 62 past the victim, 326
  hits, 134 deaths; winter1 184 casts, 54 past, 251 hits, 105 deaths. iccn30:
  the holder died, the roles flipped, and both spirits followed the new
  holder to (0, 3) beside the stack (question 2).

**Fix** (every difficulty and size):

- Free tank reach (`Jobs/LichKingStands.cpp`): its elected taunt's Shambling,
  else the nearest emerging one, more than 27 yd from its stand sends it to
  27 yd of that Shambling (`lk.stand` `addtank reach`), unless it holds one
  and the walk would pass 12 yd, dragging that one's cone toward the raid.
  Covers 9 of 12 misses at 25h and all 11 at 25n.
- Tank forms: a node at RAID + 14.5 (`IccLichKingTankStanceTrigger` and
  action, `GetLkTankStance` in `Jobs/LichKingTanks.cpp`) puts a bot tank in
  Defensive Stance, else Dire Bear or Bear Form, from the intro on; it and
  the caster form block run between pulls on the Frozen Throne
  (`IsLkTankFormDue`).
- Line wait (`UpdateLine`): the push rate is measured while no Shambling lives
  and the line is off; once none lives and he is at 72% or under, decided
  once, the line holds (`lk.line` 2) when (pct - 70) / rate, plus 2.5 s if
  decided at a kill under the line, outlasts the time to the next spawn (60 s
  after the last), until 5 s past due; under 3 s measured, it pushes. On this
  window it would hold iccn14, 28, 19, 15, 24, 13 and 17 (and leak case
  iccn4) and keep iccn10, 22 and 29's pushes; iccn3 is a borderline wrong
  hold. Review: without the 2.5 s, iccn13, 24 and 4 push and miss (rate
  0.24, 0.225 and 0.21% a second since the pull, 0.18 or less after the kill);
  replayed on six builds' 25n pulls it cuts wrong pushes from 7 to 1 with no
  new wrong wait.
- Reader: `edge casters` judges only waves ending 3 s before the pull's end
  with a warlock or hunter alive; `--shamblings` prints `lk.line` 2 waits;
  tests.

Shared code: none.

**Verdict on the previous fix:** r12 in Fixes in place.

**Next window should show:** see Watch next.

## Round 14 (build `5d8570dba`)

**Read:** `w149-the-lich-king-25n-job5.md` and `w149-the-lich-king-25h-job6.md`
(30 pulls each, all wipes), `--guide` on all 60 traces, `--shockwave`,
`--shamblings`, `--adds`, `--defile` and `--tanks`, and scratch reads: each
emerge against the free tank's `lk.stand`, its distance to the Shambling and
the nearest trap; Enrage casts against stun casts, Tranquilizing Shot and the
hunters' range; holder-add turns against deaths; Defile casts against Val'kyr
waves and the ranged spread; externals against Soul Reaper; forms and hits on
tanks at the pull.

**Deaths by mechanic:** see State, Compositions. Killing Shockwaves at 25h by
victim: free tank 55 (mostly melee 2-7 yd from it at the AT face spot; icch8
1:40 killed 15 with the soulstoned free tank off AT), ranged 42, melee 26,
holder 25, healer 13.

**Failures and causes:**

- `add tank` 25h: Shadow Traps landed within 2-6 yd of AT (icch10, 14, 30, 1,
  12, 25). `SweepAround` re-latches the stand to the clear spot nearest the
  bot, here at r 31-34 from C and 31-46 yd from the emerging Shambling, so the
  emerge taunt (30 yd) never cast and it went to a non-tank. icch22: the
  reach spot sat 2.2 yd from a trap and the re-latch never moved toward it.
  icch23, 17 and 3: holding the first Shambling, still alive at 1:16, the
  12 yd cap kept it put. 8 emerges came with no free tank alive.
- `add tank` 25n (6): iccn26 0:37 first Shambling loose onto ranged (5 died);
  iccn5 and iccn23 a Shambling alive into winter, at the Quake and spirit
  spots; iccn2 and iccn18 one melee inside its 2 yd boundary; iccn16 2:39 it
  walked 11 yd to the free tank through his melee (6 died).
- `enrage` (reader): 11 of 34 "open" took a stun (mostly Hammer of Justice)
  cast 714-984 ms into the 1 s cast; no Enrage aura followed, the hunter's
  duty dropped and the Shambling didn't swing for 5-6 s, yet the next
  snapshot came after the cast time. Real opens at 25h: about 17 with both
  hunters dead, icch19 0:51 and icch16 1:14 with the hunter at 40-44 yd,
  icch20 2:28 and icch15 1:50 with it at 4 yd; 25n iccn5 5:37, both dead.
- `holder adds` (reader): most 25h turns were the free tank dying. Threat
  turns: iccn8 0:22, iccn27 0:29, icch2, 10, 1, 21 (two), 15.
- `defile spread`: question 3; later Defiles prespread 14-17 bots.
- `reaper cover`: question 4.

**Fix** (every difficulty and size; only heroic has traps):

- Free tank trap sweep (`Jobs/LichKingStands.cpp`, `Jobs/LichKingTraps.cpp`):
  `AddTankReach` hands its Shambling (the taunt's, else the nearest emerging
  one; none past the 12 yd hold cap) to `UpdateStand`. A fouled stand's
  `SweepAround` keeps to spots within 27 yd of it, else takes any clear spot
  and sweeps again after 1 s; a re-latched spot past 27 yd of it sweeps
  again. Covers the six AT cases and icch22.
- Reader: `enrage` reads a stun cast inside the Enrage cast, after its last
  snapshot still casting, as stopped once the Shambling is seen past the
  cast (a stun with a later snapshot still casting missed: iccn5 4:28 and
  one in icch15 were Tranquilized); `holder adds` skips a turn the free tank died just
  before (9 such turns, each 13-223 ms after the death); tests. Fails
  re-judged: enrage 27 to 17, holder adds 14 to 8.

Shared code: none.

**Verdict on the previous fix:** r13 in Fixes in place.

**Next window should show:** see Watch next.

## Round 15 (build `852104884`)

**Read:** `w150-the-lich-king-25n-job5.md` and `w150-the-lich-king-25h-job6.md`
(30 pulls each, all wipes), `--guide` on all 60 traces, `--tanks`, `--traps`,
`--defile`, `--spirits`, and scratch reads (now reader lines where reusable):
first Shambling victims; the walk before each fresh trap dodge; members within
5 yd at each Defile landing by duty and spread targets over time; external
casts before the first Soul Reaper; spirits on a new phase two holder.

**Deaths by mechanic:** see State.

**Failures and causes:**

- Trap dodge loop (25h, under `add tank`, `ghouls`, `healer split`):
  `SegmentClearOfTraps` (`Jobs/LichKingTraps.cpp`) kept stand, sweep, plague
  and boundary walks only `TRAP_SEGMENT` 3.5 yd off a trap, while anyone within
  `TRAP_TRIGGER` 10.5 yd dodges, forced and interrupting, and the generic
  set-behind step has no trap check. Of 5,647 fresh dodges (`--traps`), the
  walk in the 1.5 s before was a stand 1,890, set behind 1,781, reach melee
  201, plague walk 62, none 1,713; by mover melee set behind 1,781, ranged
  stand 784, heal stand 594, free tank stand 272, holder stand 155. icch17's
  Ichran shuttles set behind and dodge 1:19-1:26; bots there dodged up to 51
  times, healers up to 33 in a pull.
- `add tank` 25h: see r14's verdict; the first victims not the free tank came
  at the 1:21 second Shambling (icch27, 12, 6, 4 a healer; icch5 ranged) with
  the free tank on `addtank reach` or `face`, icch27's shuttling stand and
  dodge 1:16.8-1:20.
- `defile spread` 25n 12 of 24 (landings failing: first 15 of 24, second 9 of
  11, later 20 of 32). Spread spots were `stackCentre + 4 × (node -
  stackCentre)` with `node = rank % nodes.size()` (`UpdateStack`,
  `Jobs/LichKingStack.cpp`): 23 bots on 19 nodes shared spots. Of 646 arrived
  spread walkers 345 still had a neighbour under 5 yd: 73 on the same spot,
  about 150 on spots 1-4 yd apart, 51 beside a bot with no walk. Spots came
  off the live stack frame each pass, so 446 of 1,180 targets jumped past 8
  yd when the drag frame turned (iccn22 Icnwad 6:55.4: (484.4, -2091.7) to
  (504.5, -2122.5)). Under 5 yd at landings: edge casters 58 of 72 (one shared
  spot, `EdgeDuty`), bucket DPS 47 of 60, tanks 71 of 100.
- `reaper cover` and decision 174: see the State's externals line.
- Decision 159's taunt lag (25n): 75 phase two flips, 0 spirits on the new
  holder in 51, 1 in 18, 2 in 6; off after a median 1.7 s, 90th percentile
  17.1 s, max 39.2 s, 3 never; in the long cases the holder walked 14-44 yd
  meanwhile (iccn17 4:27.8, 33.8 s).
- `valkyr drag`, `split`, `drops`, 25h `enrage`, 25n `add tank`, `holder
  adds`, `winter adds`: not re-read this round.

**Fix** (every difficulty and size; traps heroic only):

- Trap walks (`Jobs/LichKingTraps.cpp`, `LichKingDefinition.cpp`): a walk
  starting 10.5 yd or more from a trap keeps out of its 10.5 yd (3.5 yd
  from closer), for stands, sweeps, plague and boundary walks; block `icc lich
  king trap guard` drops set-behind and rear-flank steps in phase one within
  20 yd of a trap (`IsLkTrapNear`).
- Defile spread (`Jobs/LichKingDefile.cpp`, `State/LichKingTick.cpp`,
  `State/LichKingState.h`): `UpdateSpread` deals spots once per spread
  window (prespread or cast) off a 37-spot 8 yd lattice within 24 yd of the
  stack centre, 5 yd off the holder and free tank spots, melee nearest him
  then the rest by guid, one each. Decision 173: `Spreads` lets a chaser
  spread while its carrier is in reach, and a bucketed bot's spot is pulled
  into its carrier's reach (ranged 27 yd, melee its reach less 1) each pass.
- Edge casters (`Jobs/LichKingValkyrs.cpp`): bucket mates 10° apart.
- Decision 174 (`LichKingDefinition.cpp`, `Jobs/LichKingTanks.cpp`): block
  `icc lich king external hold` on `pain suppression`, `pain suppression on
  party` and `guardian spirit on party` from phase two; the `lk.external`
  duty casts by spell id.
- Decision 159 (`Jobs/LichKingStack.cpp`): in phase two a holder with a living
  spirit on it takes the leftover spot while another tank, bot or player, can
  act (`p2 holder leftover`), then (0, 3).
- Reader: `--traps` the walk before each fresh dodge, `--defile` crowds by
  duty, `--tanks` spirits on a new phase two holder; tests.

Shared code: none.

**Verdict on the previous fix:** r14 in Fixes in place.

**Next window should show:** see Watch next.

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

## Round animated (guide fold-in on `bd94ea8f4`)

**Read:** `build-icc-wt/_guides/text/the-lich-king.video.md` § From the
animated guide, `tactics/the-lich-king.md` (its table checked against the
code), plan decisions 225-251; `--guide` and `postmortem.py --coverage` on
`631_177_the-lich-king_1797199817` and `631_175_..._1797199786` (25n),
`631_190_..._1797199951` and `631_187_..._1797199927` (25h), all on
`50b75b0cb`. Not a test round: no stop rule, no verdict on r19.

**Built** (files under `src/Ai/Raid/ICC/LichKing/`):

- 226: `LkState::plagueCast` numbers phase one's fresh plagues
  (`UpdatePlagueCasts`); `PileBound` (`Jobs/LichKingPlague.cpp`) sends the
  first two, the free tank's and stand-in's, and a jumped one beside an add
  to the pile, the rest isolate 12 yd off members and adds; `DueRule`
  (`Jobs/LichKingDispels.cpp`) cures by it. Phase one DPS stay on him;
  heroic melee take a Frenzied Shambling (`Jobs/LichKingTargets.cpp`).
- 227, 233d: `ShieldWindow` covers phase two (first Infest 14 s after the
  Quake), `HarvestWindow` heroic Harvest Souls; `lk.infest` 1 and 2.
- 228: row `icc lich king spirit redirect` (`ACTION_RAID + 4.25`), a
  `RaidRedirectThreatAction` onto the spirit's tank, exempt from the brake.
- 229: `SQUARES`, `AssignSquares`, `MoveFouledSquares`
  (`Jobs/LichKingStands.cpp`); `ADD_TANK_SPOT` (140, 30).
- 231: `CountWaves`, `ElectInferno` (`Jobs/LichKingValkyrs.cpp`),
  `LkReadyInferno` and the ground cast (`Jobs/LichKingControl.cpp`).
- 232: `SPUR_HOLD` 46 replaces the 42 yd hold.
- 233a: `FrenzyOn` (`Jobs/LichKingTanks.cpp`) fires the tank button and
  human call. 233b: `SphereStep` (`winter sphere`, `SPHERE_NEAR` 10 kept).
  233c: `ShriekDetour` (`Jobs/LichKingWalks.cpp`) on the stack walk.
  233e: `AssignInfestCover` covers the Frostmourne landing from inside.

**Answers replaced:** 11, 91 and 206 (226), 119 (229), 93 (231); 47
widened (227, 233); the boss doc's holder-only redirect rule narrowed (228).

**Skipped:** a warlock's Demonic Circle from the edge (Teleport range to
64-68 yd unchecked); Divine Shield before a pick (decision 231 took Q5's
option 2 alone); Vile Spirits taunts, Army of the Dead and Typhoon (decision
94 waits); n/a here: splitting Enrages (the random timer drifts them), three
winter groups (one 104° cone spans them), the 54% carry break (50% here),
mid-air Disengage, off-healing and the tank's Soul Reaper timing (real
players only).

**Dead code removed:** `lk.line` (`UpdateLine`, `TrackPush`, `PushInTime`,
the line and push fields), the ranged lattice (`Lattice`,
`AssignRangedNodes`, `rangedNode` and its constants), `IsolateMode`,
`DAMAGED_HOLD`, `SPELL_LK_TRANQUILIZING_SHOT`, the `shambling` and
`addbrake` target rules; reader `LINE_WAIT`, `show_line`. Coverage: every
never-fired node handles a phase or mode these pulls never reached.

**`--guide` baselines** (25n 177 / 25n 175 / 25h 190 / 25h 187):

| Line | Threshold | Baseline |
|---|---|---|
| 226 plague | first two with an add nearest in 10 yd, later ones nobody in 10 yd | first two 2, 2, 1, 1 onto an add; later 0 of 4, 0 of 5, 0 of 9, 1 of 10 clean; FAIL |
| 226 dps | 90% on him | 42%, 41%, 42%, 38% FAIL |
| 227 p2 shield | a third | 3 of 24, 1 of 68 FAIL; 25h - |
| 228 redirects | every winter, onto a tank a spirit attacks | 0 of 1, 0 of 1 FAIL; 25h - |
| 229 squares | 75% within 6 yd | 0%, 0%, 1%, 5% FAIL |
| 231 inferno | one or more, each warlock once, waves 1-3 | 0 in 1 and 2 waves FAIL; 25h - |
| 232 spurs | 0 | - (second winter not reached) |
| 233a frenzy | every one | 25h 1 of 4, 2 of 5 FAIL |
| 233b burst | 0 | - (no Ice Burst hit) |
| 233c shriek | 0 | 6 hit over 4, 8 over 8 FAIL; 25h - |
| 233d harvest, 233e fm cover | a third; every one | - (heroic phase three not reached) |

**Navprobe before the merge** (Z 840.857, gameobject floor): AT (480.65,
-2105.38); squares (488.11, -2134.74), (485.59, -2146.47), (473.86,
-2143.99), (476.37, -2132.27); the spurs at 46 yd from C on the winter slot
bearings, e.g. (549.63, -2124.66) at 0°, (535.00, -2158.30) at 313°, spirit
spurs (549.29, -2130.27) and (549.29, -2119.05), ranged (526.63, -2084.82)
at 60° to (490.18, -2080.67) at 107°; sphere steps anywhere 50-61 yd out
while the ring stands.

**Question:** Infernal Stones (State, open question 1).

Shared code: none (the redirect action subclasses `RaidRedirectThreatAction`
without changing it).

**Next window should show:** `226 plague` and `229 squares` PASS at 25n and
25h, `226 dps` at 90%, `227 p2 shield` a third, `228 redirects` every winter,
`233a frenzy` every one, `233c shriek` near 0; `231 inferno` stays FAIL
until warlocks carry Infernal Stones. Then judge Plague Siphon peaks (7-81
at 25h) and whether the adds still die before the first winter
(`winter adds`).

## Round 20 (build `bb27ea40b`)

**Read:** the window reports for `bb27ea40b` (25n job 1, 25h job 2, 30 pulls
each, traces `631_1` to `631_30` and `631_31` to `631_60`), `--guide` on all
60; one-off scratch scripts: Shockwave hits past the victim by phase, victim
duty and stand; the fate of phase one's first two plagues; the plague chain
and carriers' walks; Shamblings' spawn distance from AT. Plan decisions 218
and 225-251; the core's plague scripts. Warlocks had no Infernal Stones, so
no Inferno was cast.

**Deaths:** 25n Shockwave 304 (26 pulls, first at a median 1:25), Raging
Spirit melee 217, Soul Shriek 125, Shambling melee 90, his melee 88; 25h
Shambling melee 282 (30), Shockwave 274 (30, first 1:49), Remorseless
Winter 96, ghouls 86, his melee 83. Shockwave hits past the victim (died
within 1 s): 25n phase one 172 (143), first winter 126 (103), phase two 36
(36); 25h phase one 222 (209), first winter 27 (27).

**Verdict on round animated** (per mechanic and composition, State): its
phase one let 25h reach the first winter (13 of 30; median lowest 72%, 80%
on `72e8bfe59`) but raised 25n Shockwave deaths to 304 (44 there);
25n reached phase two in 21 against 28 on `50b75b0cb`.

**Picked:** `add tank` (57 pulls) and `226 plague` (54); `226 dps` (60) is a
reader fix.

**Root causes:**

1. The free tank's fetch drags a held Shambling's cone. Shockwave on the free
   tank on its `addtank fetch` walk over 8 yd off: 25n 22 casts hit 94 past
   it, 78 died, in 16 pulls; 25h 29, 54, 47 in 15. Mostly the first
   Shambling, held at AT for 10 s, firing at 1:20-1:28 as the second
   emerges and the free tank walks off to it: `FetchShambling`
   (`Jobs/LichKingStands.cpp`) ignored another one held within 8 yd.
2. Fresh plagues cured on landing: of phase one's first two (60 per
   difficulty), a class cure without an `lk.cure` note removed 14 at 25n and
   13 at 25h within 1 s. `IccLichKingCureHoldMultiplier`
   (`Classes/LichKingMultipliers.cpp`) held class cures only while
   `IsLkCureHeld` found a carrier, listed at the next state tick.
3. Late emergencies: 22 of 60 at 25h (9 at 25n) cured as `emergency`, 23
   and 36 `delivered`. The walk went to the nearest add, often a loose ghoul
   among the squares (`PlagueWalkSpot`, `NearestJumpUnit` in
   `Jobs/LichKingPlague.cpp`), and `IsLkPlagueRunTight`
   (`Jobs/LichKingWalks.cpp`) timed it against the plague's 15 s, so nitro
   never fired.
4. Reader: `226 dps` counted triggered casts (Death and Decay, disease
   spreads) on adds; untriggered casts were 98.8-99.7% on him.

**Fixes** (under `src/Ai/Raid/ICC/LichKing/`):

- `IccLichKingCureHoldMultiplier` zeroes class disease cures all fight and
  combined cures on a carrier; `IsLkCureHeld` removed.
- `IsLkPlagueRunTight` times the walk against the next tick
  (`GetPeriodicTimer`) less `PLAGUE_TICK_MARGIN_MS`, now in
  `Jobs/LichKingPlague.h`.
- The pile is the adds on the free tank or stand-in (`InPile`, `PileUp`),
  any add while they hold none; `JumpPick::pile` decides `delivered` in
  `UpdatePlague` and `DueRule` (`Jobs/LichKingDispels.cpp`).
- `FetchShambling` holds while another emerged Shambling of the free tank's
  is within 8 yd (218, lane may tune).
- Reader: `226 dps` counts untriggered casts only, with a test.

**Back out:** the fetch hold if Shockwave deaths from a Shambling over 8 yd
off its free tank don't fall, or a far stunned Shambling's casts rise; the
pile restriction if first-two `emergency` cures rise; the plague walk's nitro
if first-two carriers' first winter Remorseless Winter deaths rise (2 of 58
at 25n, 6 of 26 at 25h on `bb27ea40b`): its 3 min cooldown outlasts phase
one, and 45 and 19 of them used one in that winter.

**Next window should show:** of phase one's first two plagues, `delivered`
over 36 of 60 at 25n and 23 at 25h, no class cure within 1 s, the plague
walk's nitro used; `addtank fetch` Shockwave deaths near 0 and `add tank`
misses under 27 and 30; `226 dps` PASS; `231 inferno` cast. No worse: 25h
first winter in 13, 25n phase two in 21.

**Question:** State, open question 1.

Shared code: none.

## Round 21 (build `fffd5c2d1`)

**Read:** the window reports for `fffd5c2d1` (25n job 1, 25h job 2, 30
pulls each), `--guide` on all 60, `--shockwave --plague --shamblings --adds`
on all 60; scratch scripts: Shockwave hits past the victim by phase and
victim duty, Val'kyr stuns and Inferno readiness per wave, free warlocks
near unstunned carriers. Plan decisions 218, 225-234, 253. The core's
`trainer_spell`, quest 7603 and `SpellMgr.cpp` diminishing returns.

**Deaths:** 25n his melee 296, Soul Shriek 170, Raging Spirit melee 163,
Shockwave 90 (304 on `bb27ea40b`), Infest 79; 25h Shockwave 237, Shambling
melee 212, Remorseless Winter 129, Pain and Suffering 79. Shockwave hits past
the victim (died within 1 s): 25n phase one 22 (19), first winter 62 (51),
phase two 19 (17); 25h phase one 185 (170: free tank 75, loose on non-tanks
71, holder 21, stand-in 18), first winter 40 (38).

**Verdict on r20:** the fetch hold works at 25n (phase one hits past the
victim 172 to 22; `add tank` misses 27 to 20), partly at 25h (222 to 185, 30
to 26). The cure hold and pile restriction work at 25n (`226 plague` 24 to
11), partly at 25h (30 to 23). `226 dps` PASS in all 60.

**Picked:** `winter adds` (47 pulls), the user's decision 253; `231 inferno`
(28), the user's question.

**Root causes:**

1. With every DPS on him (226), he reaches 70% while the second Shambling
   lives: 30 of 30 at 25n, 17 of 19 at 25h reaching the winter. It follows
   the free tank into the winter, where 25n's 62 Shockwave hits past the
   victim killed 51.
2. No Inferno in 60 traces: `LkReadyInferno` (`Jobs/LichKingControl.cpp:483`)
   needs `KnownReady(member, SPELL_LK_INFERNO)`, and no warlock bot knew the
   spell. `PlayerbotFactory::InitAvailableSpells`
   (`src/Bot/Factory/PlayerbotFactory.cpp:3826`) learns trainer spells; 1122
   is quest 7603's reward (via 1413), learnt only with `PreQuests` (`:732`,
   0 in the config, no env override). Not DR or immunity: 22703 is a cast
   stun the Val'kyrs (immunities -219, no stun) take, and carriers were held
   by no elected stunner in about 99% of carrying samples, with free
   warlocks within 28 yd at 63-100% mana in waves 1-3.

**Fixes:**

- `UpdateFocus` (`Jobs/LichKingTanks.cpp`, called from `RefreshDuties`) sets
  `lk.focus`: `1` in phase one at 75% or under while any Shambling lives,
  `2` at 71% or under (`FOCUS_FROM_PCT`, `FOCUS_HOLD_PCT`).
- `UpdateBrake`: under `2` every bot, the holder too, is braked on him.
- `PhaseOnePick` (`Jobs/LichKingTargets.cpp`): DPS bots under focus take the
  lowest held Shambling they aren't braked on, ranged within 30 yd
  (`focus`), after heroic melee's Frenzy pick.
- `UpdateCover` (`Jobs/LichKingStands.cpp`) also walks a ranged DPS bot whose
  seat is over 28 yd (26 once latched) from `FocusShambling` to 26 yd of it
  toward its square, seat offset kept, else a cover spot at any side
  (`lk.stand` `focus <add>`).
- Review: a focus spot is re-picked past 29 yd of its Shambling
  (`FOCUS_KEEP`), not 30: one held on its walk to AT can leave the spot
  29-30 yd off, and a bot parked up to 1 yd beyond it fails the `focus`
  pick's 30 yd.
- `PlayerbotFactory::InitClassSpells` teaches warlocks Inferno from level 50
  (shared code; reaches bots by maintenance, like the stones).
- Reader: `253 focus` guide line, `226 dps` outside `lk.focus`, `229
  squares` without `focus` walks, `focus` picks in `--shamblings`, `lk.focus`
  a phase one key; tests.

**Retunes and back-outs:** 75% (user's, lane may tune): raise to 78% if
`winter adds` still misses in over 15 of 30 at 25n; lower to 73% if 25n
phase one Infest deaths double (79). 71%: raise to 72% if he still crosses
70% with a Shambling alive under the hold. The holder's brake under the
hold: drop it if his melee lands on a non-tank during a hold in over 3
pulls. The focus walk (28/26 yd): drop it if ranged on `focus` walks take
over 10 Shockwave deaths per difficulty or `229 squares` falls under 75% at
25n. Inferno: drop it if a warlock bot casts it outside `lk.valkyr`
`inferno`.

**Next window should show:** `lk.focus` `1` and `2` in every pull past 75%,
`253 focus` PASS; `winter adds` under 15 of 30 at 25n and under 9 at 25h;
25n first winter Shockwave hits past the victim under 31 (62); `lk.stand`
`focus` walks from S2 and S3; `231 inferno` with Inferno casts in waves 1-3
at 25n; `226 dps` PASS. No worse: 25n phase two in 30, 25h first winter in
19, median lows 68% and 70%.

**Question:** State, open question 1.

Shared code: `PlayerbotFactory::InitClassSpells` (`src/Bot/Factory/PlayerbotFactory.cpp`).

## Round 22 (build `7f46b4b07`)

**Read:** the window reports for `7f46b4b07` (25n job 5, 25h job 6, 30
pulls each); `--guide` on all 60, `--adds` at 25h; scratch scripts: focus
and hold spans against his health and the Shambling summons, drain sources
under the hold, plague carriers' walks and landings, free tank deaths by
Shamblings on it, Shockwave hits by victim stand, his melee on non-tanks
under the hold. Plan decisions 218, 226, 253, 272. The core's 70% phase
change (`HasUnitState(UNIT_STATE_CASTING)` guard).

**Deaths:** 25n his melee 243, Raging Spirit melee 178, Soul Shriek 152,
Shockwave 104, Infest 83; 25h Shambling melee 281, Shockwave 264, his melee
141, ghoul melee 75, Infest 69.

**Verdict on r21:** 25n `winter adds` 10/10/10 to 3/2/0, 25h 9/4/4 to
2/0/1 (targets under 15 and 9 met); `253 focus` misses 3 (25h);
`231 inferno` 27 to 6 at 25n; `229 squares` still PASS at 25n, so the walk
stays (272 keeps it anyway). Phase one Infest deaths did not double (79 to
83), so 75% stays. The 71% back-out fired: he crossed 70% under the hold
with a Shambling alive (iccn13 71.0% to 70% in 19 s, icch16 70.6% to 70%
in 45 s). The holder's brake back-out fired too: his melee on a non-tank
under the hold with the holder alive in 5 pulls (9 counting a dead
holder). 25h first winter 19 to 6: one build, no regression call.

**Picked:** `winter adds` (8), `226 plague` (44), and the holder's brake.

**Root causes:**

1. Six of eight winter adds (iccn11, 19, 23, 28, icch6, 7): the last
   Shambling died, `lk.focus` dropped to `0`, DPS took him to 70.1-70.8%,
   and the next summon came while he was within 1% of 70. His phase change
   waits out the cast, so the new Shambling came along (icch7: summoned
   3:16.845, phase 3:16.851). The other two drained under the hold.
2. 22 of the 42 first-two plague misses, all at 25h: `PlagueWalkSpot`
   found no spot (every line from the square to the pile, 24-43 yd off,
   passes within 10.5 yd of a trap), so the carrier noted `walk` with no
   add, stood still and was emergency cured 4.2-4.7 s after landing; the
   jump took a neighbour. About 20 more walked and were cured short of the
   pile (question 2).

**Fixes:**

- `UpdateFocus` (`Jobs/LichKingTanks.cpp`) takes `now`; `FOCUS_HOLD_PCT`
  72; `ShamblingSoon` holds (`2`) under 72% with no Shambling alive from
  `FOCUS_LEAD_MS` (15 s) before the next summon (`shamblingMs` + 60 s) to
  3 s late.
- `UpdateBrake`: the hold no longer brakes the holder.
- `UpdatePlague` (`Jobs/LichKingPlague.cpp`): a pile-bound carrier whose
  `PlagueWalkSpot` fails, and that isn't `delivered`, latches
  `plagueNoPile` (`State/LichKingState.h`) until the plague ends and
  isolates; `PileBound` is false for it, so its curer dispels on
  `isolated`. `lk.plague` notes it `stranded`.
- Reader: `--focus` (each focus span with his health at both ends, the
  Shamblings alive at its start, those alive into the first winter with
  their first sighting); `226 plague` also counts the first two landing on
  a member; tests.

**Retunes and back-outs:** 72% (back-out of 71%): back to 71% if 25n
phase two falls under 24 of 30 (27) with `winter adds` not under 5. The
15 s lead: cut to 8 s if 25n Infest deaths pass 125 (83). The holder
unbraked: brake him again if he crosses 70% under a hold with a Shambling
alive in over 2 pulls per difficulty.
`stranded`: drop it if 25h first-two plagues onto an add fall under 25 of
60 (30).

**Next window should show:** `winter adds` under 3 of 30 at 25n (5) and
under 2 at 25h (3); `--focus` holds starting with no Shambling up before
summons and no Shambling first seen with him under 71% outside a hold;
`253 focus` misses 3 or fewer; 25h first-two plagues onto a member under
15 of 60 (30), `stranded` carriers at 25h; his melee on a non-tank under
the hold with the holder alive in 3 pulls or fewer. No worse: 25n phase two
in 27, 25h first winter in 6, median lows 68% and 72%.

**Question:** State, open questions 1-3.

Shared code: none.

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

## Round 26 (build `ba5375e96`, no new window)

**Read:** round 25's reports `w163-the-lich-king-25n-job1.md` and
`w163-the-lich-king-25h-job2.md` (30 pulls each) and decisions 287-289.
Scratch on the same 60 traces: the free tank's `move` records round iccn18
2:40 and iccn5 5:02; every phase one plague's end, cure and the units in
reach; then `--guide`, `--plague` and `--shockwave` with this round's
reader.

**Deaths:** round 25's (State); nothing ran.

**Stop rules:** 287 waives stuck for `winter adds` and `226 plague`.

**Picked:**

1. Decision 288: focus from 75% on heroic (`FOCUS_FROM_HEROIC_PCT`,
   `LichKingTanks.cpp` `UpdateFocus`), from the pull on normal.
2. Decision 289, the fetch walk. iccn18: the fetch move at 2:39.6 to (156.4,
   17.1) booked a COMBAT lock; its re-aim at 2:40.0 was refused (`wait`),
   the `addtank fetch` note ended at 2:40.5 within 5 yd, the walk back to AT
   was refused at 2:41.1 and issued at 2:41.7, after the 2:40.3 cast landed
   at 2:41.5 (4 died). iccn5: the fetch at 4:59.2 to (193.8, 25.4), refused
   at 4:59.8, 5:00.9 and 5:02.0; the 5:02.3 cast killed 5. Over all 60 the
   free tank's stand moves: 25n 1139 issued, 971 refused; 25h 872 and 663.
   Fix: the stand walk lowers its own booking one step under its new move
   while it walks (`IccLkWalkAction::WalkTo` `reaim`), as its forced walks
   already did; a stand spot moving over 0.5 yd re-aims at once.
3. `226 plague`. The reader judged a later plague on the free tank (cured
   onto its adds by 226's design) as one meant for nobody: fixed, 42 to 38
   misses. `--plague`'s new miss list on the rest:
   - Pile plagues onto a member (25n 7, 6 of them 0.5-1.1 yd off; 25h 3,
     0.6-1.3 yd; iccn4 Icneah 0:34.7, iccn25 Icnzas 1:05.0): the raid-side
     spot 2 yd off the add sits in the melee on the Shambling's back. Fix:
     bearings up to 90° either way in 30° steps, the first with no member
     within 3.5 yd, else the first trap-clear one; re-picked at most each second while
     a member stands within 2.5 yd.
   - Later plagues onto members 9.4-10.0 yd off (25n 3, 25h 4): the cure
     rule came from the 250 ms duty tick and was cast later. Fix:
     `GetLkCureTarget` re-checks it on live positions.
   - Later plagues onto adds (25n 7, 25h 8): 3 `isolated` cures with the
     add 9.6-9.9 yd off: the core reaches an add 10 yd from its combat
     reach in 2D, the bot measured 10 yd 3D to a 200 ms old centre. Fix:
     jump reach and the isolate circles count an add's combat reach and
     live position. The other 12 ended with the carrier still isolating:
     6 `emergency` cures 4.0-4.4 s in (add 0.6-7.4 yd off), 6 deaths.
   - Left: those 12 isolate walks; 25h 13 pile carriers ending on nobody
     (trap-blocked walks), 3 plagues ending without a jump; 25h later
     plagues onto members 0.3-1.2 yd off: 3 carriers dying within 0.3 s
     of the cast, 1 `emergency` cure after 4.2 s on a jumped one still
     walking to the pile.

**Retunes and back-outs** (lane-tuned numbers):

- `DELIVER_CLEAR` 1.5 yd (3.5 from the spot), `DELIVER_KEEP` 0.5, 30° steps
  to 90°: back to the raid-side spot if pile plagues onto a member exceed
  round 25's 7 (25n) or 3 (25h), or pile ones ending on nobody pass 2 (25n).
- The stand re-aim: back out if 25n Shockwave deaths within 10 yd of him
  stay over 5, or the free tank's refused stand moves don't fall under 100
  per 30 pulls.
- Live cure re-check and add reach: back out if Necrotic Plague deaths pass
  15 at either difficulty.

**Verdicts:** r24 and r25 as round 25 (no new window): 277 holds at 25n,
fails at 25h (now 288); 278 works; 279 holds at 25h, failed at 25n on the
walk (now 289).

**Next window must show:** 25h `lk.focus` first set at or under 75%, his
median low back near 71-72% and `add tank` under 30; 25n a Shambling alive
at the next emerge in at most 5 of about 100 gaps still; the free tank's
refused stand moves under 100 per 30 pulls and 25n Shockwave deaths within
10 yd of him at most 5; `226 plague` pile plagues onto a member under 7 and
3, later ones onto someone under 10 (25n) and 16 (25h).

**For later:** `winter adds` (holds draining him through 70% before the
Shambling dies); 25h trap-blocked pile walks (a walk round traps); later
carriers not clear of adds a second before the first tick; the
second winter's falls; `tanks` with a paladin holder he picked.

**Questions:** none.

Shared code: none.

## Round 27 (build `241489236`)

**Read:** round 26's first reports `w171-the-lich-king-25n-job1.md` and
`w171-the-lich-king-25h-job2.md` (30 pulls each). Scratch on the 60
traces: `--guide`, `--plague` and `--phases` per pull; Shockwave hits past
the victim by the victim's duty and each hit melee's `lk.trap` and
`lk.boundary` at the landing; positions at chosen casts; the 25n first
tank deaths; Soul Shriek hits by the spirit's victim stand; `229 squares`
samples by stand, distance and nearest trap.

**Deaths:** State's table and lists.

**Stop rules:** 287 waives stuck for `226 plague`, 192 for `add tank`.

**Verdicts on r26:** 288 partial: the 25h median low came back to 72-73%
(82-84%), `add tank` stayed 30 of 30. 289 works: 25n `add tank` 15 to 1,
Shockwave deaths 85 to at most 8 (those within 10 yd of him not counted
apart); the free tank's refused stand moves 0 a pull at 25n, 1-3 at 25h.
226 partial: pile plagues onto a member 25n 3 (met, under 7), 25h 4
(missed, under 3); 25h pile ones onto nobody 13 to 4; later ones onto
someone 25n met, 25h about 19 (missed, under 16). Read by the jump aura
(review), 25h pile ones onto a member 1 and later ones onto someone 12,
both met; pile ones onto nobody 5.

**Picked:**

1. `add tank` at 25h. The free tank's 71 hits past the victim (59 on
   melee), by the hit member's state:
   - trap `hold` 33: a melee whose pick is him and whose reach a trap
     blocks stands 1.4-3 yd from the free tank's Shambling (icch14 1:38, six
     melee on `lk.trap hold`, `lk.target boss`; icch4 2:03.5, 6 died).
     `UpdateBoundary` searched spots only round its pick, him 25 yd off
     across the trap, so `SegmentClearOfTraps` failed every one. Fix: with no
     ring spot, `BoundarySweepSpot` tries rings 2-16 yd round the bot at 16
     bearings, on the floor, trap-clear and fouled by no Shambling, taking
     the one nearest the pick in the first ring that has any. Review: the
     sweep checks spots at the leave bounds (3.5 yd, 70°), since a spot
     clean only at the enter bounds left the arriving bot fouled, stepping
     again from there.
   - no walk or stand 18: icch30 2:50.546, melee on Shambling 673 stood
     7.6 yd and 50° into Shambling 760's cone, both on the free tank; 5
     died. `FoulOf` ignored a cone past the bot's melee reach plus 2 yd.
     Fix: `SHOCKWAVE_REACH` 20 plus the 2 yd slack.
   - trap `dodge` 6: `UpdateTrap` ignored Shamblings, landing dodges beside
     the pile (icch4: healer Ichead and melee). Fix: after the free tank's
     outward pass, a spot no Shambling fouls (`ShamblingFouls`) first, then
     any trap-clear one.
2. `226 plague`, later plagues onto members at 25h: 7 at 9.7-10.0 yd
   (icch3, 12, 15, 16, 20, 21, 24), and icch17 onto a tank at 9.9. Review:
   none of them gave a member the jump aura (73787); 11 of the 13 25h
   member landings were the reader's 1 s nearest samples, up to 0.1 s
   off the removal (icch15: Ichpak 9.7 yd at the 2:33.659 sample, about
   10.5 yd at 2:33.755, walking off). The core's player reach is 10 yd 3D
   from the carrier, checked in the cure's own tick, so the lane's 1.5 yd
   cure slack was dropped. Fix: the reader takes a member landing from a
   jump aura within 0.25 s of the removal, else the nearest add in reach
   (`226 plague` on `241489236`: 25n 7 to 8, one real jump at a sampled
   10.6 yd in; 25h 21 to 14).
3. Reader: `229 squares` counted the cover hunter (6.3% of samples), whose
   `cover` stand leaves the squares by decision 200; left out now like
   `focus` (25h 24 to 17 misses). The rest (25.7% of samples) are bots on a
   square stand held off it by a trap; not fixed.

**Not picked:** `233c shriek` (State 2): four causes, none dominant. 25n
his melee: tank deaths early in phase two, not root-caused. `valkyr drag`:
a third of the misses sit at the threshold.

**Retunes and back-outs:**

- The 22 yd cone check and the sweep: back out if a composition's 25n
  median low rises over 70% or 25h's over 75% (melee stepping out of his
  reach), unless the free tank's hits on melee fall under 30.
- The trap dodge's clean pass: back out if `--traps` hits a 25h pull rise a
  third over `241489236`'s.

**Next window must show:** 25h the free tank's Shockwave hits on melee past
its victim under 20 (59), none on a bot in trap `hold`, more `lk.boundary`
steps, Shockwave deaths under 250 (294); `226 plague` by the jump-aura
reader 25h at most 14, 25n at most 8; `229 squares` at most 17 by this
reader; 25n `add tank` at most 2 and Shockwave deaths at most 8 still.

**For later:** a walk round a trap for square stands and pile walks;
`233c shriek`'s four causes; the 25n early phase two tank deaths; the 25h
Shamblings outliving the summon gap under 288; the second winter's falls.

**Questions:** none.

Shared code: none.

## Round 28 (build `add6f2e78`)

**Read:** round 27's first reports `w175-the-lich-king-25n-job1.md` and
`w175-the-lich-king-25h-job2.md` (30 pulls each). Scratch on the 60
traces: `--guide` per pull; `--shockwave`, `--shamblings`, `--focus` and
`--traps` at 25h, `--adds` at 25h; `--shriek`, `--spirits`, `--phases` and
`--tanks` at 25n; Shockwave hits past the victim by the free tank's state;
each emerge against the free tank's held Shambling and reach walk; tank
deaths, damage and healing in phase two's first seconds; the free tank's
health at each reaper taunt.

**Deaths:** State's table and lists.

**Stop rules:** 192 waives stuck for `add tank`; the phase two tank deaths
are a first pick.

**Verdicts on r27:** the free tank's cone fixes work at 25h (all three
comps, median lows 72-73%, within the back-out's 75%): its hits past the
victim 71 to 34, on melee 59 to 14 (met, under 20), melee in trap `hold`
33 to 2 (missed, 0), Shockwave deaths 294 to 218 (met, under 250); `add
tank` still 30 of 30 from the free tank dying and missed emerges. 25n
`add tank` 2, Shockwave deaths 8 (both met); 25n median lows 65-67%, under
the 70% back-out. Trap hits 5 in 30 25h pulls (at most 2 a pull), no
back-out. `226 plague` by the jump aura: 25n 6 (met), 25h 18 (missed).
`229 squares` 20 (missed, at most 17).

**Picked:**

1. 25n tank deaths early in phase two (7 of 29 pulls within 11 s: iccn29
   +1.6 s, iccn21 +3.8, iccn26 +4.1, iccn12 +5.5, iccn13 +5.9, iccn11 +6.2,
   iccn1 +10.3). iccn21 (`631_23_the-lich-king_1797684021`): at 5:18.4
   every healer started an `icc lich king stack` walk from its square; the
   bear holder took his 30k swings and spirit hits of 11-13k, got 14k
   healing and died at 5:22.16; one tank healer cast Sacred Shield on the
   free tank meanwhile. The stack node (`LichKingDefinition.cpp:83`, RAID
   + 3) outranks the split heal (`:87`, RAID + 1.5), so the walk wins every
   tick the tank is low. Tank healers healed the tanks 9-102k (median 33k)
   of a median 113k taken in the first 8 s. Fix (every difficulty and
   size): `IsLkTankHealDue` (`Jobs/LichKingHealers.cpp:210`), a tank healer
   whose split heal has a tank under the almost-full threshold (92% here,
   `AC_PLAYERBOTS_ALMOST_FULL_HEALTH`) in heal reach; in phase two it
   holds the plain stack walk (`Jobs/LichKingWalks.cpp:689`, `lk.stack`
   ending ` heal`). Defile, Val'kyr, edge and spirit walks run first and
   are untouched; a tank past heal reach releases the walk.
2. `add tank` at 25h, missed emerges while the free tank holds a Shambling:
   by the reach walk needed, up to 12 yd 5 of 56 missed, 12-20 yd 4 of 4,
   20-28 yd 5 of 5, past 28 yd 3 of 3; the missed ones went to healers 9,
   melee 3, ranged 2. icch16 (`631_47_the-lich-king_1797684096`): Shambling
   730 rose at (277°, 17), 51 yd from the free tank, went to a melee then
   the holder, whose Shockwave at 1:40.44 killed 9; the free tank taunted
   only at 1:35.7. `AddTankReach` (`Jobs/LichKingStands.cpp:221`) dropped
   the walk past `REACH_WALK_HELD`. Retune: 12 to 28 yd (`:44`), covering 9
   of the 12.
3. Reader: `--tanks` ends with phase two's pickup line (tank deaths within
   15 s, the tanks' damage taken and the tank healers' healing on them in
   8 s, tank healers holding to heal); tests.
4. Review: the hold dropped the walk but not its spline, so a healer whose
   walk began before a tank was in reach and low walked on, refused
   cast-time heals (iccn21 both walked from +0.1 s, due from +1.3 s;
   iccn13 one from +0.2, due +0.6). The split heal now stops a held
   healer and clears its booking (`Classes/LichKingActions.cpp`). The edge
   set (43-40%) skips the hold: within heal reach of the holder 37 yd out,
   held healers would wait near C for the second winter's run. In phase
   two a tank sits under 92% in about half the snapshots (12 25n pulls), so
   held healers lag set moves; watch `valkyr drops` and second winter
   deaths.

**Not picked:** the free tank's first Soul Reaper taunt at low health
(question 1); `233c shriek`'s four causes; `enrage` (hunters dead);
`233a frenzy` (buttons spent); `226 plague` at 25h; `229 squares`.

**Retunes and back-outs:**

- The 28 yd held cap: back out to 12 if the 25h free tank's own Shockwave
  hits past the victim rise over 50 (34), hits on the holder over 40
  (about 30), or 25n `add tank` over 4 (2).
- The heal hold is a bug fix; back it out if 25n Soul Shriek deaths rise
  over 170 (132) with tank healers among the first dead in phase two.

**Next window must show:** 25n the `--tanks` pickup line with a tank death
within 15 s in at most 2 of the pulls reaching phase two (7 of 29), the
tank healers' healing on the tanks in 8 s a median over 60k (33k), and
`heal` holds seen; 25h emerges missed with a reach walk past 12 yd at most
3 (12), hits past the victim on non-tanks and the holder with the free tank
alive under 30 (37); the r27 gains kept (free tank's hits at most 50).

**For later:** the 25h free tank dying under 2-4 Shamblings; `233c
shriek`; a walk round a trap for square stands; the second winter's falls.

**Questions:** 1 (State).

Shared code: none.

## Round 29 (build `3f864d085`)

**Read:** round 28's first reports `w178-the-lich-king-25n-job1.md` and
`w178-the-lich-king-25h-job2.md` (30 pulls each). Scratch on the 60
traces: `--guide` per pull; `--tanks` pickup line at 25n; each Soul Reaper
takeover at 25n (the taker's health at its taunt, button, death within 15
s, tank healers' healing in the 5 s before); Shockwave hits past the victim
at 25h by the free tank's state and the cone's turn off the line out from
C; emerges against the free tank's held Shamblings; Soul Shriek deaths by
winter and role; tank deaths in the 5 s before a Soul Reaper; Spell.dbc
global cooldowns of the tank buttons and taunts.

**Deaths:** State's table and lists.

**Stop rules:** 192 waives stuck for `add tank`; 304 is the user's pick.

**Verdicts on r28:**

- Heal hold (25n): tank healers' healing on the tanks in phase two's first
  8 s a median 88k (met, over 60k; 33k), `heal` holds in all 30 pulls
  (met), a tank dead within 15 s in 6 of 30 (missed, at most 2; 3 of them
  with one tank healer left). Back-out line (Soul Shriek over 170 with tank
  healers among the first dead): Shriek 177, but 114 in the first winter,
  before the hold, and 45 in phase two (3 tank healers); tank healers were
  among phase two's first three deaths in 5 pulls, tanks in 23 slots. Kept.
- 28 yd cap (25h): missed emerges with the free tank alive 22 to 14,
  measured on both builds by its distance to the Shambling at its first
  victim; hits on non-tanks and the holder with it alive 37 to 16 (met,
  under 30); holder hits 30 to 22 (under 40); 25n `add tank` 3 (under 4).
  Its own hits 34 to 57 tripped the over-50 line: 24 from cones turned past
  90° (5 before).

**Picked:**

1. Decision 304. At 25n 158 takeovers in 20 pulls: 7 takers under 70% at
   the taunt, 2 with a button, 1 died (iccn26 Icobab 42% with Barkskin);
   iccn22 (`631_23_the-lich-king_1797689001`) paladin Icnwaa used Divine
   Protection at 5:41 as the free tank, so none at its 62% taunt at 6:59.8.
   Tank healers put a median 10k on the first taker in the 5 s before.
   `UpdateReaper` and `IsReaperDue` (`Jobs/LichKingTanks.cpp`) time the due
   Soul Reaper off its aura on any member (40 s after a Quake's cast start,
   30.5 s after the last, 7 s after a heroic return), the window from 5 s
   before to 10 s after; the free tank elected for its reaper taunt under
   70% opens its button window (`GetLkTankDefensive`), and a tank healer's
   split heal takes it first in that window while under almost-full and in
   reach (`ReaperTaker`, `Jobs/LichKingHealers.cpp`), ahead of the Beacon
   feed. Every difficulty and size, every reaper taunt. Review: with no bot
   tank free, a human tank not holding him is the taker (`LkReaperTaker`),
   healed first and called to its button the same way.
2. 25h free tank's own Shockwave hits (`add tank`): its face spot was 2.5
   yd past one held Shambling from C, so one farther out aimed back across
   C. icch19 (`631_54_the-lich-king_1797689076`): Shamblings at (146°,
   28.1), (149°, 25.5) and (153°, 25.5) with the tank at (149°, 27.3).
   `AddTankStand` (`Jobs/LichKingStands.cpp`) now stands on the line out
   from C through the centre of its held Shamblings within 8 yd, 2.5 yd
   past the farthest; none held, or the centre within 2.5 yd of C, keeps
   the old fallback. Bug fix, every difficulty.
3. Reader: `--tanks` lists each Soul Reaper takeover (taker's health at its
   reaper taunt, button, death within 15 s, tank healers' healing in the
   5 s before); tests.

**Not picked:** questions 1 and 2; `233c shriek` (first winter melee);
`healer split`; `enrage`; `226 plague` at 25h; `229 squares`; `valkyr drag`
17 to 23 (unexamined).

**Retunes and back-outs:**

- The 28 yd cap stays past its tripped line: back to 12 if the 25h free
  tank's own hits past the victim stay over 50 after the face fix (57),
  other hits with it alive rise over 30 (16), or 25n `add tank` over 4 (3).
- The face spot is a bug fix; back it out if its own 25h hits rise over 57
  or Shockwave deaths over 280 (251).
- The reaper window's 10 s late tail: cut to 3 s if tank deaths in the 5 s
  before a Soul Reaper rise over 6 at 25n (2 of 193).

**Next window must show:** 25h the free tank's own hits past the victim at
most 34 (57), turns past 90° at most 5 (24), other hits with it alive under
30 (16); 25n `--tanks` takeovers under 70% with a button in all but one (2
of 7), takeover deaths within 15 s at most 5 (11), tank healers' healing on
the first taker in the 5 s before a median over 20k (10k); `reaper swap`
at most 2 (2).

**For later:** the 25h free tank dying under 2-4 Shamblings; `233c
shriek`; a walk round a trap for square stands; the second winter's falls.

**Questions:** 1 and 2 (State).

Shared code: none.

## Round 30 (build `d4ae82a96`'s results, decision 307's set)

**Read:** round 29's first reports `w181-the-lich-king-25n-job1.md` and
`w181-the-lich-king-25h-job2.md` (30 pulls each), the facts in
`facts/the-lich-king-shambling.md`. Scratch on the 60 traces: `--guide`,
`--tanks`, `--plague`, `--shockwave` per pull; reaper swaps (taker distance,
last taunt, DR, cast within 3 s); plague carriers' distance to the nearest
pile add at landing, walk times, ticks and the nearest curer; each
Shambling's first victim with the free tank's distance 3.5 s after its
spawn; a search for a square within a run of the pile, 11 yd off him, clear
of held cones and the squares kept.

**Deaths:** State's table and lists.

**Stop rules:** 192 and 287 waive stuck for `add tank` and the plague; the
set is the user's (307-315).

**Verdicts on r29 (`d4ae82a96`):**

- 304 (25n, 223 takeovers): takers under 70% with a button 1 of 7 (all but
  one: missed), deaths within 15 s 12 (at most 5: missed; 11), tank healers
  on the first taker a median 9k (over 20k: missed; 10k). Most deaths came
  at 73-100% with no button (Icnnam 100%, Vampiric Blood, died at +5.5 s):
  314 replaces the 70% line.
- Face spot (25h): the free tank's own hits past its victim 51 (at most 34:
  missed; 57), turns past 90° 21 (at most 5: missed; 24), Shockwave deaths
  231 (under 280). Kept.
- `reaper swap` 10 (at most 2: missed): question 1.

**Picked** (every difficulty unless named):

1. 308 (`Jobs/LichKingPlague.cpp`): 25n first steps isolate 187 of 235, 25h
   178; 12 ticks on members, 9 with no curer within 30 yd (icch22 free tank
   Ichxam 466k at 5.0 s, curer 31.7 yd; healers' S1 sat 30.3 yd from AT).
   `PileBound` takes every phase one plague; `FarFromPile` isolates only a
   carrier whose distance less jump reach and the add's reach exceeds its
   run to 1.5 s before the tick; isolation spots within 27 yd of a curer
   while one exists. `SQUARES` (`Jobs/LichKingStands.cpp`): healers (174°,
   32.5), ranged (213°, 18.5) and (195.6°, 28.3), spare (213°, 35.5); (230.4°,
   28.3) dropped. Navprobe pending.
2. 309 (`Jobs/LichKingHealers.cpp` `tankHealerOf`): with two tank healers in
   phase one the first (a paladin, Beacon on the holder) heals only the free
   tank, the second only the holder. `AssignReaperExternal`: the free tank
   holding 2 Shamblings under 60% or a Frenzied one, ahead of a low holder;
   Divine Sacrifice from a paladin in its party within 30 yd added last.
3. Fix 3 (`GetLkTankDefensive`): its own button on 3 Shamblings, or 2
   under 60%.
4. 310 (`UpdateFocus`): heroic, no hold while none lives or the free tank
   holds the only one.
5. 312: node `icc lich king shambling redirect` (`ACTION_RAID + 4.25`):
   Misdirection or Tricks onto the free tank from 1.5 s before each emerge
   to 10 s after, charges shot at that Shambling.
6. 314, 315 (`ReaperKept`): the reaper taunt's button at any health (bots
   and the human call); from 15 s before the due Soul Reaper the taker's
   other buttons only under 40%; from 8 s before no spirit or siphon taunt.
7. Fix 2 (`State/LichKingTick.cpp` `addTanked`): a Shambling is killable
   (focus, brake, splash) 3 s after its first tank victim.
8. Fix 1: a spell triggering an area spell (Mind Sear) counts as splash;
   node `icc lich king splash stop` (`ACTION_RAID + 9.25`) breaks a running
   area channel whose radius plus 3 yd reaches an unheld Shambling.
9. Fix 5: `REACH_WALK_HELD` 28 to 35 yd, the reach walk forced and never
   rested.
10. 311: nothing built. Reader: `308 plague` (every plague onto an add, onto
    nobody past 35 yd), new `SQUARES`; tests.

**Not picked:** `233c shriek`, `healer split`, `enrage`, `valkyr drag`, the
five untried swap taunts (question 1).

**Retunes and back-outs:**

- 60% load line (309, fix 3): to 70% if the 25h free tank still dies first
  in over 20 of 30 with no external on it; to 50% if 25n `reaper cover`
  rises over 12 (12).
- 3 s settle: to 1.5 s if 25h `277 focus` misses rise over 5 (2).
- 35 yd reach cap: back to 28 if the 25h free tank's own hits past its
  victim rise over 60 (51) or Shockwave deaths over 280 (231).
- The far rule's 0.5 s lag: to 1 s if over 3 carriers whose walk ran take
  a tick.

**Next window must show:** 25h Shambling melee under 200 (402), Shambling
first victims off a tank with the free tank alive at most 5 (17 of 135),
`308 plague` misses at most 5 per size, ticks on members at most 3 (12),
`229 squares` at most 10 (18), the first winter in 10 of 30 (2);
`--redirects` a window on the free tank at each emerge with a hunter or
rogue alive; 25n takeovers with a button at the taunt in all but two and
deaths within 15 s at most 5 (12), `reaper swap` at most 2 (10).

**For later:** `233c shriek`; a walk round a trap for square stands; the
second winter's falls.

**Questions:** 1 (State).

**Review fixes:** the splash stop and the triggered-area test count only enemy area effects (they
cut Divine Hymn and Tranquility, the Infest covers); a trap walk replaces a booked move (the forced
reach walk held it up to 5 s); the human free tank is called under the load; `--plague` ticks count
jumped plagues (icch22's 466k was one, unlisted before).

Shared code: none.

## Round 31 (build `69c58383e`'s results, decision 307's set)

**Read:** round 30's first reports `w185-the-lich-king-25n-job1.md` and
`w185-the-lich-king-25h-job2.md` (30 pulls each). Scratch on the 60 traces:
`--guide`, `--tanks`, `--plague`, `--shamblings`, `--adds`, `--redirects`,
`--shockwave` per pull; first deaths and their spots; each reaper swap miss
(taker distance, taunt casts and results, notes); stranded and crowded
plague carriers; the free tank's Shockwave hits by the hit bot's `lk.stand`,
against round 29's 25h traces (`w181`).

**Deaths:** State's table and lists.

**Stop rules:** 192 and 287 waive stuck for `add tank` and the plague; the
set is the user's (307-315).

**Verdicts on r30 (`69c58383e`, A/B/C alike unless named):**

- 25h Shambling melee 183 (under 200: met; 402); first winter 11 of 30
  (10: met; 2); Shamblings first on a non-tank 18 of 104 (at most 5:
  missed; 17 of 135), 25n 1 of 113.
- `308 plague` 13 and 28 pulls, 24 and 67 misses (at most 5 a size:
  missed); ticks on members 8 (at most 3: missed; 12); `229 squares` 23
  (at most 10: missed; 18).
- 25n takeovers with a button 98 of 172 (all but two: missed), deaths
  within 15 s 9 (at most 5: missed; 12); `reaper swap` 5 (at most 2:
  missed; 10; 6 before the reader fix).
- `--redirects`: 39 (25h) and 33 (25n) turns onto a window's recipient;
  not read per emerge.
- Back-outs: the 25h free tank died first in 0 (line 20) and 25n `reaper
  cover` 10 (line 12): 60% kept. `277 focus` 2 (line 5): 3 s settle kept.
  The free tank's own hits past its victim 86 (line 60; 326 casts made 51 on
  `d4ae82a96`, 234 made 86): tripped, but 57 hit square 1 with its
  Shamblings a median 6 yd from AT; Shockwave deaths 168 (line 280). Reach
  cap kept, the square moved (fix 3). 1 tick after a walk ran (line 3): far
  rule kept.

**Picked** (every difficulty):

1. The engage death (43 of 60; A 13, B 12, C 18): the healers' paladin,
   standing 6.6 yd from E on r30's square (174°, 32.5), took his first
   swing at 0:00 (icch3 Ichdba 66.9k at 0:00.004, him 7 yd off); r29's
   squares, 25 yd off, had none. `StandFor` (`Jobs/LichKingStands.cpp`):
   while he engages (out of combat, then up to 10 s until his victim is a
   tank) a group whose square centre is within 12 yd of E takes the free
   square, spread kept (`square <n> engage`).
2. `reaper swap` (25n): of 6 misses, iccn10 (Defile puddle exit to 33.6
   yd, taunt failed out of range, never retried), iccn7 (Defile run to 30.9
   yd, taunted 4.2 s late), iccn23 and iccn3 (`p2 drag leftover`/`free`
   walks to 39.5 and 34.7 yd) were takers past 30 yd, where the trigger
   refuses; iccn21 twice a resisted Hand of Reckoning from 5-6 yd; iccn19 a
   Val'kyr-carried spare (reader). `UpdateBot` (`Jobs/LichKingWalks.cpp`):
   while `IsLkReaperTauntKept`, the free tank's stack spot past 25 yd from
   him moves to 25 yd on that line (it steers its Defile and puddle exits
   too), unless off the platform or in a puddle (`lk.stack` adds `reaper`).
   Reader: `reaper swap` counts a spare only alive and on `lk.tank` 1 or 2.
3. The free tank's cones (25h): its own hits past its victim 86, 71 on
   `square` bots, 57 on square 1 (r29: 13 of 51). `SQUARES[0]` (174°, 32.5)
   to (181.5°, 34.9) = (468.74, -2125.57), 5.0 yd straight off AT: 23.4 yd
   from AT, 15.4 from him, 4.2 from E (fix 1 covers the engage). Navprobe
   pending, as for r30's squares. Reader `SQUARES` follows.

**Not picked:** `308 plague` (25h trap routing, 25n melee off the adds'
sides: for later), `233c shriek`, `233b burst`, `healer split`, the
resisted Hand of Reckoning (2), question 1 (with the user).

**Retunes and back-outs:**

- Square 1 at (181.5°, 34.9): back to (174°, 32.5) if 25h ticks on members
  rise over 8 (8) or `308 plague` 25n misses over 24 (24).
- The reaper reach at 25 yd: to 27 if 25n Defile deaths rise over 25 (19).
- The engage seat's 12 yd and 10 s: to the intro only if a healer dies to
  his melee before 0:10 in over 2 pulls a size.

**Next window must show:** no death before 0:05 (43 of 60), `square 4
engage` on the healers at the engage; the 25h free tank's own Shockwave
hits past its victim at most 40 (86), at most 10 on square 1 (57); 25n
`reaper swap` at most 2 (5), `lk.stack` `reaper` on takers that drifted;
25h Shambling melee still under 200 (183), the first winter in 10 or more
(11); takeover deaths at most 5 (9); `229 squares` at most 15 (23).

**For later:** `308 plague` stranded carriers at 25h (a walk round a trap's
circle) and melee crowding the adds' sides at 25n; a Righteous Defense on
the holder after a resisted reaper taunt; `233c shriek`; a walk round a trap
for square stands; the second winter's falls.

**Questions:** 1 (State).

Shared code: none.

## Round 32 (build `56e84e0b1`'s results, decisions 319 and 321)

**Read:** round 31's first reports `w188-the-lich-king-25n-job1.md` and
`w188-the-lich-king-25h-job2.md` (30 pulls each). Scratch on the 60 traces:
`--guide` and `--shockwave` per pull; the free tank's hits by the hit bot's
`lk.stand` and its own; each cast replayed faced exactly into the 137°
shard; each reaper swap miss; takeovers; plague misses; Frenzy answers.

**Deaths:** State's table and lists.

**Stop rules:** 192 and 287 waive stuck for `add tank`; the set is the
user's (319, 321).

**Verdicts on r31 (`56e84e0b1`):**

- Fix 1, the engage seat: `square 4 engage` in 60 of 60; no death before
  0:23 (none before 0:05: met; 43 of 60).
- Fix 2, the reaper reach: no taker past 30 yd off a stack walk; 25n
  `reaper swap` 3 (at most 2: missed; 5): iccn16 7:23.7 a taker on a Defile
  run and puddle exit to about 40 yd; iccn21 5:41.2 Growl 4.5 s late from
  16-18 yd, ready, no Defile, the trigger never active, the taker at (44°,
  38.9) beside the 43° shard (inference: line of sight); iccn24 9:05.5 the
  second winter 1.07 s later (reader, fixed).
- Fix 3, square 1: the 25h free tank's own hits past its victim 75 (at
  most 40: missed; 86), on square 1 26 (at most 10: missed; 57); 25n 17,
  all square 1 healers 18-22 yd off under `addtank face` turned 30-41°;
  25n Shockwave deaths 18 (44).
- 25h Shambling melee 235 (under 200: missed; 183); first winter 12 (10:
  met; 11); 25n takeover deaths 14 of 169 (at most 5: missed; 9 of 172);
  `229 squares` 19 (at most 15: missed; 23).
- Back-outs: square 1 kept (25h member ticks 7, line 8; 25n plague misses
  18, line 24); the reaper reach kept (25n Defile deaths 13, line 25); the
  engage seat kept (no death before 0:10).

**Picked** (every difficulty):

1. Decision 321 (video fix a2): 25h free tank casts 268, hits by its note
   `addtank face` 41, `addtank reach` 15 (3 casts), `addtank` 12. Causes:
   the face spot 2.5 yd past the adds, re-latched only on a 2 yd move
   (iccn2 0:27-0:39: an add sliding 1.3 yd, the cone turned 30-41°), with
   outward at 140° about 28° from square 1; icch29 1:21.7 square 3's trap
   dodge put healers behind an add while the tank stood inward on a reach
   walk, and its face walk turned the cone onto them (9 hits); trap sweeps
   moving squares to 156-163°. Each cast faced exactly into the shard: 25n
   members in the cone 20 to 0, 25h 59 to 34 (20 melee the boundary step
   moves, 11 healers and 2 ranged in squares, 1 holder). `AddTankStand`
   (`Jobs/LichKingStands.cpp`): the free tank 4 yd past its held
   Shamblings' foremost on the line from their centre to the 137° shard
   (`ADD_SHARD`), never within 5 yd of its centre; re-latched at 0.5 yd
   while its Shambling faces over 15° off its shard line. Trap dodges,
   re-latches and sweeps pick within 20° of that line, keep within 30°
   (`FacesShard`). Melee boundary steps and trap dodges also avoid the
   cone toward the shard of a Shambling the free tank or stand-in holds
   within 8 yd of AT (`TurnsToShard`, `Jobs/LichKingWalks.cpp`). Reader:
   `--shockwave` turns read off the line to the shard (r31 by that line:
   25h 51 of 268 past 45°, 18 past 90°; 25n 9 of 109, 0).
2. Decision 319: node `icc lich king reaper taunt` (`ACTION_EMERGENCY +
   4.5`, over the Defile run's + 4) runs the taunt action only for an
   elected reaper taunt (`IsLkReaperTauntDue`, `Jobs/LichKingTanks.cpp`);
   past 30 yd it still refuses. Reader: `reaper swap` leaves out a Soul
   Reaper whose 3 s reach a phase step (iccn24 8 of 8 now); test.
3. Video fix a1: the boss doc's stale ghoul cleave lines.

**Not picked:** `308 plague` (with Q1); `233c shriek`, `233b burst` (25n
phase two, with Q3); `233a frenzy` (12 of 14 sampled 25h Frenzies drew no
button, spent earlier, e.g. Survival Instincts 1:35 then Frenzies
1:46-2:39; creature auras aren't traced, so stun holds can't be read); the
reach walk's cones (15 hits, 3 casts); iccn21's shard line of sight (one
pull); 25n takeover deaths; Q1-Q3.

**Retunes and back-outs:**

- The face spot 4 yd past the foremost Shambling (was 2.5 past the
  farthest from C): to 2.5 if the 25h free tank's stand moves issued rise
  over 1430 (715) or refused over 52 (26).
- Pick within 20°, keep within 30° of the shard line (were 45° and 70° off
  the line from C): to 30° and 45° if 25h free tank casts past 45° off the
  shard line stay over 25 (51).
- Re-latch at 0.5 yd past a 15° turn (else 2 yd): to 2 yd if 25n stand
  moves refused rise over 10 (0).
- The shard clearance 5 yd from its centre: navprobe decides.

**Next window must show:** 25h free tank casts past 45° off the shard line
at most 20 (51), past 90° at most 5 (18); its own hits past its victim at
most 40 (75), at most 10 on squares (square 1 26); 25n at most 5 (17); 25h
Shockwave deaths under 120 (164); 25h Shambling melee under 200 (235); 25n
`reaper swap` at most 2 (2), none on a Defile run in taunt range; the
engage seat still clear before 0:05.

**Navprobe:** the face spot with Shamblings at AT, about 4 yd from AT
toward the shard, (138.7°, 33.9) = (478.13, -2102.27), moving with them,
never within 5 yd of the shard at (137°, 41) = (473.65, -2096.70), a GO.

**For later:** `308 plague` stranded and crowded carriers (Q1); Frenzy
buttons and stun holds; the reach walk's cones; a Righteous Defense on the
holder after a resisted reaper taunt; 25n takers dying in his haste; a
walk round a trap for square stands; the second winter's falls.

**Questions:** Q1-Q3 (State).

Shared code: none.

## Round 33 (build `00b1d1cb9`'s results, decisions 322-324)

**Read:** round 32's first reports `w191-the-lich-king-25n-job1.md` and
`w191-the-lich-king-25h-job2.md` (30 pulls each, report HEAD `52df0527b`).
Scratch on the 60 traces: `--guide` and `--phases` per pull; the free
tank's Shockwave casts by turn off the shard line, hits by the victim's
duty, its stand moves; each reaper swap miss with the taker's casts, auras
and distance.

**Deaths:** State's table and lists.

**Stop rules:** 192 and 287 waive stuck for `add tank` and `winter adds`;
the set is the user's (322-324).

**Verdicts on r32 (`00b1d1cb9`):**

- Decision 321, the shard facing: 25h free tank casts 247, past 45° off
  the shard line 22 (at most 20: missed; 51), past 90° 16 (at most 5:
  missed; 18); its own hits past its victim 23 (at most 40: met; 75), 25n
  2 (at most 5: met; 17), every 25n cast within 45°. 25h Shockwave deaths
  175 (under 120: missed; 164), Shambling melee 265 (under 200: missed;
  235). The hits came from adds off the free tank: non-tank victims' casts
  55 hit 93, the holder's 14 hit 25; of the 175 Shockwave deaths 157 stood
  within 45° of the add's front, only 43 of those adds on a tank.
- Decision 319, the swap taunt over the Defile run: 25n `reaper swap` 5 (at
  most 2: missed; 3), none on a Defile run in taunt range (met). iccn24
  5:47.5, iccn19 5:47.8, iccn28 5:42.8: a paladin free tank holding a phase
  two leftover spirit 12.7-27.8 yd from him elected the `reaper` taunt and
  cast no Hand of Reckoning in 3 s, nor any taunt in the 10 s before;
  iccn28's carried Soul Shriek's silence (73800) from 5:41.9, iccn19's
  ended 5:46.6, iccn24 none (cause unchecked). iccn14 6:21.8 Taunt at 1.2
  yd and iccn7 11:00.5 Hand of Reckoning at 3.6 yd cast without taking
  (inference: resisted).
- The engage seat: no death before 0:27 (before 0:05: met).
- Back-outs kept: 25h free tank stand moves 995 (line 1430), refused 27
  (52); casts past 45° 22 (25); 25n refused 0 (10).

**Picked** (every difficulty, the user's 323 and 324):

1. Decision 323: focus and the 72% hold removed (`UpdateFocus`,
   `FocusShambling`, `PushOutrunsShambling`, `lk.focus`, the focus walk
   `PickFocus`); phase one DPS take him, heroic melee a Frenzied Shambling
   (`PhaseOnePick`, `Jobs/LichKingTargets.cpp`). The Shambling add brake
   now runs in every phase (`UpdateBrake`, `Jobs/LichKingTanks.cpp`); in
   phases two and three DPS take the lowest living Shambling before spirits
   (`leftover`, `LatePhasePick`), ranged within 30 yd. Reader: `--focus`
   becomes `--leftovers` (each first-winter Shambling's snapshots on a tank
   and on anyone else, alive into phase two); `winter adds` now passes with
   leftovers only on a tank and none into phase two; `226 dps` becomes `323
   dps` over every phase one DPS cast (90% on him); `277 focus` removed.
   Tests: 162 pass.
2. Decision 324: the leftover spot (`LeftoverSpot`, `LeftoverFace`,
   `Jobs/LichKingStack.cpp`): B 5 yd beside him at frame ±90° (90° first,
   a fouled B takes the other); the tank 2.5 yd past the in-combat spirits
   within 8 yd of B, on the line from the stack centre through their
   centroid, so Soul Shriek at the tank points off the stack and the
   holder; a fouled spot slides up to 4 yd. Replaces 16 yd north (min 12,
   slide 8, turns 0/±90°).

**Not picked:** `308 plague` (322 keeps the squares); `233a frenzy`;
`valkyr drag` and split; the reaper silence (one of three; a Righteous
Defense fallback for later); 25h loose Shamblings' cones (323 changes how
many live).

**Retunes and back-outs:**

- Decision 323, per difficulty: back out at 25n if phase two is reached in
  under 28 of 30 (30) or the median low worsens past 50% (44-48%); at 25h
  if the first winter comes in under 9 of 30 (12) or Shambling melee plus
  Shockwave deaths pass 480 (440).
- The leftover spot (B 5 yd, face 2.5 yd, held 8 yd, slide 4 yd): back
  toward 16 yd north if 25n phase two Soul Shriek deaths (`--shriek`
  `two`) pass 36 or `233c shriek` misses pass 29. It acts in phase two
  only: on `00b1d1cb9` Raging Spirits killed 91 of their 338 there, and
  `--shriek` counts 87 first winter, 36 phase two, 25 second winter.

**Next window must show:** 25h `323 dps` passing in 25 of 30, the first
winter in 12 or more (12), Shambling melee under 265, Shockwave deaths
under 175, `winter adds` misses at most 4 (8 of 12); 25n phase two in 30,
the median low 48% or better, `233c shriek` under 29, phase two Soul
Shriek deaths under 36, `reaper swap` at most 2 (5).

**Review fixes:** a spirit within 8 yd of B on its stack side no longer
counts toward the leftover tank point (reasoned: one taunted in the stack
would pin the tank 2.5 yd past it, inside the stack or by the holder, the
spirit in melee reach never moving); in the winters a DPS bot braked on a
leftover Shambling skips it, melee on the held one waiting
(`spiritbrake`), since the add brake now runs there.

**Navprobe** (phase two frame 0, both moving with the spirits and the drag
frame): leftover B west (90°, 5) = (503.63, -2119.66), its empty-spot tank
point (505.40, -2117.89); B east (-90°, 5) = (503.63, -2129.66), tank point
(505.40, -2131.43); each 7 yd from C, 9.6 from the stack centre.

**For later:** `308 plague` stranded and crowded carriers; Frenzy buttons
and stun holds; a Righteous Defense on the holder after a resisted or
silenced reaper taunt; 25n takers dying in his haste; a walk round a trap
for square stands; the second winter's falls.

**Questions:** none.

Shared code: none.

## Round 34 (build `6bfeb8f2b`'s results, decisions 347-351)

**Read:** round 33's reports `w196-the-lich-king-25n-job1.md` and
`w196-the-lich-king-25h-job2.md` (30 pulls each), the upstream merge check's
`w197-the-lich-king-25n-job2.md` and `w197-the-lich-king-25h-job3.md` on
`9aed8c1b4` (90-120 raids at once, weighed lower: the same picture, 25h
Shambling melee 6.1 a pull). The decisions' 25H trace
`631_4_the-lich-king_1797794053` (shadow priest Icijao, Blood tank Icijam).
Scratch: the six new `--guide` lines over w196's 60 traces; his 80/75/73/70%
times over 242 traces.

**Stop rules:** the set is the user's (347-351, 352 builds it with
Putricide r35); 332 waives 323's back-out.

**Verdicts on r33 (`6bfeb8f2b`):** 323 at 25h: Shambling melee 8.8 to 4.9 a
pull, Shockwave 5.8 to 3.9 (both met: 146 + 118 under 480), the first winter
in 24 pulls (met: 9); deaths moved to Remorseless Winter (167). 323 at 25n:
the back-out fired (phase two in 10 of 30, under 28; median low 68% B and C),
waived by 332. 324: 25n Soul Shriek 165, Raging Spirit melee 193, both now in
the first winter where 20 of 30 pulls wipe; not judged in phase two.

**Picked** (every difficulty; the user's 347-351):

1. 347: melee DPS bots stand at (150°, 23), spread 2.5 yd by guid, while he
   engages (`melee opening`, `MeleeOpening`, `Jobs/LichKingStands.cpp`): 11.5
   yd off his run, out of his reach, about 11 yd from him once the holder
   has him.
2. 348: L1 (180°, 12) to (180°, 6): him about (179°, 13.5), 6 more yd behind
   him before the healers' square (melee 7.4 yd off it, was 5.4); no
   reachable L1 under the kept squares and AT gets melee past 22 yd of the
   pile (best about 17-19.6 yd near C), so the cones are answered by 350a.
   The holder's trap dodge first takes a spot no nearer AT than L1 less 3 yd
   (`UpdateTrap`). A melee DPS bot on him within 60° of his facing (until
   70°) and its reach plus 3 yd steps to the first clean ring spot behind
   him (`lk.boundary` `front`, `InFrontOfHim`, `Jobs/LichKingWalks.cpp`).
3. 349: `icc lich king channel hold` blocks Blizzard, Hurricane, Volley,
   Mind Sear and Rain of Fire in phase one (`IsLkChannelHeld`).
4. 350a: holding Shamblings, `addtank reach` picks from the straight spot and
   those 27 and 21 yd from the emerging one every 15°: fewest members in its
   held Shamblings' cones (22 yd, 60°, 3.5 yd boundary) as they turn to it
   along the walk and chase to 3 yd short, then all facing the shard, then
   the shortest walk; kept while those cones stay empty (`ReachSpot`).
5. 350b: a ranged stand whose seat is clear but whose straight walk crosses a
   trap walks to a waypoint within 20 yd with both legs clear (`DetourTo`),
   again from each one reached; the priest's 1:18-1:53 hold came from the
   sweep round its seat failing with traps 727, 731, then 799 by the line.
   Review: from 1:53 to 2:22 its seat (square 4) sat 3.2 yd from trap 768,
   where `DetourTo` never ran; on `6bfeb8f2b`'s 30 25H pulls such fouled-seat
   holds came to about 3400 bot-seconds against 4100 for clear seats. A
   ranged stand whose sweep finds no spot it can walk to straight now detours
   to the sweep's first spot 12 yd off traps (`SweepAround` `direct` false).
6. 351: from 75% the phase one layout (L1, AT, the shard, the squares) turns
   15° every 2 s toward lower θ through the west to 180° (`UpdateDrag`,
   `FrameSpot`, `lk.drag`): turning east would sweep the free tank's
   Shamblings' cones over the raid. The squares end by the clusters; the
   reader's `229 squares` and `350b back` turn with it.

Reader: `347 reach`, `348 front`, `349 channels`, `350a facing`, `350b back`,
`351 winter`; `--shockwave` counts `front` steps. Tests: 169 pass.

**Retunes and back-outs:**

- The drag from 75% (decision: about 73%), 15° / 2 s (24 s): 73-70% takes
  about 22 s. Back to 73% if the median 75-70% time passes 41 s (36: ranged
  walk about 110 yd); slow to 15° / 3 s if 25h Shambling melee plus
  Shockwave deaths pass 264 (146 + 118).
- L1 (180°, 6): back toward (180°, 12) if 25h `add tank` misses pass 21 or
  Shockwave deaths pass 118 (Shamblings spawn 2-5 yd further from AT).
- Reach spot: back to the straight spot if 25h `350a facing` hits on the
  free tank's casts rise or its reach walks double.

**Next window must show:** `347 reach` median 3 s or less (5.2); `348
front` 25h 10% or less (39%); `349 channels` 0 (73, 95 a pull); `350a
facing` 25h 5% or less (14%); `350b back` 25h 75% (44%); `351 winter` 90% at
both (80%, 48%), 25h Remorseless Winter deaths under 167, 25n first winter
wipes under 20; `lk.drag` reaching 180 before 70% in most pulls.

**Navprobe** (polar at C, phase one floor): L1 (180°, 6) = (497.63,
-2124.66), the holder; melee opening (150°, 23) = (483.71, -2113.16), melee
spread 2.5 yd round it before the pull. Drag frame 180 (each 15° step between
lies on these arcs from the r33 spots): L1 (0°, 6) = (509.63, -2124.66); AT
(320°, 30) = (526.61, -2143.94), the free tank; shard (317°, 41) =
(533.62, -2152.62), what AT faces; squares (1.5°, 34.9) = (538.52,
-2123.75), (33°, 18.5) = (519.15, -2114.58), (15.6°, 28.3) = (530.89,
-2117.05), (33°, 35.5) = (533.40, -2105.33). Arcs: AT r 30 from 140° to
-40° through 90°; squares r 18.5-35.5 from 181.5-213° to 1.5-33°.

**Questions:**

1. 351 says ranged go to squares on the drag's side; built as the whole
   layout turning with him, ranged walking about 110 yd in 24 s. Keep, or
   jump the squares once to the final frame? Recommend keep: a jump crosses
   C, his cone and the pile.
2. 348: past 22 yd of every held cone is out of reach while 322 keeps the
   squares; accept 17-19.6 yd with the cones faced off members (350a)?
   Recommend yes.

Shared code: none.

## Round 35 (build `0da797d16`'s results, decisions 371-373)

**Read:** `w201-the-lich-king-25n-job1.md` and `w201-the-lich-king-25h-job2.md`
(30 pulls each) and their 60 traces through the new `--guide` lines; the
guide's frames 0212-0235 and 0400-0411.

**Stop rules:** the set is the user's.

**Verdicts on r34 (`0da797d16`):** 347 and 349 met in all 60 pulls. 348 25n
met, 25h 18% (39%), missed in A 6, B 7, C 8. 350a not met (25n 22, 25h 25
pulls; hits past the free tank 97 to 104 and 37 to 35), reach samples up a
third: no back-out. 351: past 45 yd a median 92% at 25n (80%), 84% at 25h
(48%), Remorseless Winter 167 to 23; but its back-out fired: 25h Shambling
melee plus Shockwave 351 against 264, 169 of 229 phase one deaths to them in
the quarter of phase one the layout turned (25n: 10).

**Picked:**

1. 371 (a): the guide's six 10 yd squares (`SQUARES`, `Jobs/LichKingStands.cpp`),
   seats on a 4×4 grid in each group's own (`SeatGroup`), a fouled square left
   for the nearest free one (`MoveFouledSquares`), AT beside the block. Traps
   key on their 3 yd trigger (`TRAP_CLEAR` 11 to 6), or no square stays usable.
2. 371 (c): he is moved to the nearest free one of his two squares, else of the
   block (`hisSquare`, `HolderSpot`). The first draft put the holder 3 yd past the
   new square's centre, within his 7.5 yd stop, so he would have moved 5 yd or
   not at all; it now walks 7 yd past the centre until he is 2 yd inside.
3. 372 (a): the free tank's pickup by class (`AssignPickup`,
   `Jobs/LichKingTanks.cpp`, `lk.pickup`) once a wave is 2.5 s out, a loose,
   due or rising Shambling first. Baseline on the free tank: 40.5% of ghoul
   samples at 25n, 32.5% at 25h, first after 15.6 and 17.7 s. From the review:
   its rotation leaves Avenger's Shield and Death and Decay to the pickup
   (`IsLkPickupSpellHeld`), since the shield went out at 0:03, 0:34 and 1:05 and
   was on cooldown at 157 of 184 waves with a paladin free tank; Faerie Fire
   (Feral) for a druid, which held a Shambling, so couldn't walk to Swipe, at 55
   of 72 waves; runes checked before Death and Decay; no Righteous Defense on
   his victim.
4. 351: the turn paced by his health (`UpdateDrag`), 15° for each eleventh of
   75-71% and at most one step every 1.9 s: about 3 s a step at 25h, where
   75-70% takes 40 s, 2 s as before at 25n, where it takes 24.5 s. One rule at
   every difficulty (decision 30), in place of the first draft's heroic 3 s.
5. Reader: `--ghouls`, plague carries by end, square moves, `371 squares`,
   `371 his`, `371 traps`, `372 ghouls`, `373 plague`. Tests: 175 pass.

**Retunes and back-outs:**

- Trap clearance 6, dodge under 5: back toward 11 if 25h `371 traps` passes 10
  hits over 30 pulls (4), or a throw drops anyone off the platform.
- AT (140°, 30) to (135°, 24): back if 25h `add tank` misses pass 25 or
  Shockwave deaths on `square` stands rise.
- Holder 3 yd at 20° north of west: due west if a Shambling's first snapshot is
  under the platform (Z 840.9), unchecked past the stairs' 46 yd edge.
- Melee opening (150°, 23) to (160°, 30), by his square: back if the `347
  reach` median passes 3 s.
- Turn paced by health: back to 2 s a step if 25h deaths to Shamblings while
  turning stay over 169, or `351 winter`'s median falls under 84% (25n 92%).
- Pickup walk: dropped if 25h Shamblings' first victims off tanks rise.
- Pickup hold: dropped if 25h `add tank` misses with a paladin free tank rise.

**Next window must show:** `371 squares` 75% in every pull; `371 his` 75%;
`371 traps` at most 4 hits; `372 ghouls` 75%, reached within 8 s; `373 plague`
lost 25% or less at 25h (42%; 25n 11%); 25h Shambling melee plus Shockwave
under 351, ghoul melee under 53.

**Navprobe** (world X Y; phase one floor, all turned with `lk.drag`):

| Spot | Polar | Frame 0 | Frame 180 |
|---|---|---|---|
| square 1, healers | 180°, 16 | 487.63 -2124.66 | 519.63 -2124.66 |
| square 2, ranged | 201.04°, 27.86 | 477.63 -2134.66 | 529.63 -2114.66 |
| square 3, ranged | 212°, 18.87 | 487.63 -2134.66 | 519.63 -2114.66 |
| square 4, spare | 180°, 26 | 477.63 -2124.66 | 529.63 -2124.66 |
| square 5, his | 180°, 36 | 467.63 -2124.66 | 539.63 -2124.66 |
| square 6, his | 158.96°, 27.86 | 477.63 -2114.66 | 529.63 -2134.66 |
| AT | 135°, 24 | 486.66 -2107.69 | 520.60 -2141.63 |
| holder's pull past 5 | 180°, 43 | 460.63 -2124.66 | 546.63 -2124.66 |
| holder, intro | 180°, 30 | 473.63 -2124.66 | - |
| melee opening, 2.5 yd round | 160°, 30 | 475.44 -2114.40 | - |

Squares reach 5 yd each way from their centres (5's corners at r 41.3). The
arcs between: every 15° from frame 0 through the west (lower θ) to 180. The
boss doc's Layout already says these settle; it changes if one doesn't.

**Questions:**

1. Where does the free tank hold a leftover Shambling as the first winter
   starts? The turned layout leaves AT east of the tank cluster (-45°), while
   his winter spot is west of it (7°, 62): the Shambling chases him through the
   cluster and its Shockwave killed 53 at 25n in the first 10 s. (a) East, past
   the cluster's last column on AT's side, facing away from the raid; (b) as
   now. Recommend (a).

Shared code: none.

## Round 36 (build `910f38ce5`'s results, decision 386)

**Read:** `w204b-the-lich-king-25h-job3.md` and `w204b-the-lich-king-25n-job4.md`
(30 pulls each), all 60 traces through the reader's new `--window`; 386's
drawing and transcript lines 35-101.

**Stop rules:** the set is the user's.

**Verdicts on r35 (`910f38ce5`), pulls missed A / B / C:** 371 squares 0 at
both, his place 25n 0, 25h 2 / 1 / 2: works. 371 traps 25h 1 / 3 / 3, 81 hits
from 7 traps crossed, 10-14 members a throw: its 10-hit back-out fired, and 386
replaces the squares. 372 ghouls missed in 59 of 60, 57% and 56% on the free
tank (41%, 33%), there after 11.7 s (15.6, 17.7). 373 plague 25n 1, 25h 2 / 4 /
1: works. 351 winter 25n 0, 25h 3 / 1 / 0. 350a facing 25n 23, 25h 30 of
30, a member in a held one's front in 26% of 25h samples (9%): worse.

**Where the plague's time goes** (`--window`, both raids):

- Not the dispel: a median 0.2 s after `delivered`, 12 of 202 later than 1 s;
  the carrier's walk takes 1.8 s (25h) and 2.1 s (25n).
- A fresh one lands on a ghoul in 70 of 138 (25h) and 54 of 93 (25n), on a
  Shambling in 36 and 36, on nobody in 26 and 2, on a member in 6 and 1.
- Leaving a Shambling it goes to a ghoul in 88 of 146 and 60 of 103.
- So it sits on a ghoul for 35% and 34% of the first and second 25h
  Shambling's life (25n 31%, 25%), on another Shambling for 18% and 23%
  (12%, 35%); the first waits 12% and 14% of its life for a first plague.

**Picked** (386 whole, `Jobs/LichKingRound.{h,cpp}`):

1. The walk: stops and step table, a step per trap within 10.5 yd of a place,
   his health from 85% to 71.5% for the rest, places sliding off traps.
2. The triangle: `away` turns every held Shambling off both camps; camp seats
   within 4.2 yd; the cover hunter keeps its seat when it can.
3. The plague's goal is a held Shambling, a bare one first, from the camps'
   side; carriers walk round a trap instead of isolating.
4. The ghouls on a DPS death knight by him (`AssignGhoulTank`), the free tank
   only without one; Distracting Shot from the second Shambling on.
5. Traps passed on the rim side (`DetourTo`); circles at (239°, 32); the first
   winter's clusters mirrored beside the walk's end (`WinterDeg`).
6. Removed: squares, his squares, the drag, AT, the shard and their checks.
7. Reader: `--life`, `--round`, `--window`, eight `386` guide lines, the
   `--shockwave` bands off the camps. 178 tests pass.

**Counter-finding:** a ghoul's death or expiry also adds a stack. By hand the
second 25h Shambling may be only 50-75% down at 2:35, against 23 of 30 dead.

**Rosters:** all three designs carry two DPS death knights and two hunters, so
the off-tank's ghoul path runs only once both are dead: no window tests it.

**Retunes and back-outs:**

- Walk from 85%, 3 s a step: from 90% if `386 end` misses pass 6 of 30.
- Slide 14 yd at most: 8 if `386 places` misses with `slid` places pass 6.
- Seats 1.1·√(n + ½) yd: 1.6 if one throw hits more than 8 of the camp.
- Bare goal awaited until 2 s to the tick: dropped if `308 plague` misses pass
  21 (25h) or 5 (25n).
- The taunt held for a distracted Shambling (60°, 10 yd, 3 s): 1.5 s if `add
  tank` misses pass 26 (25h) or Shamblings kill hunters in more than 3 pulls.
- Ghouls on the death knight: back to 372 if ghoul melee kills over 40 (25).
- Free tank's first winter spot (267°, 62): stay at the last stop until the
  cast ends if a leftover's Shockwave kills over 10 in its first 10 s.

**Next window must show** (window 204's figure in brackets, 25h; 25n): first two
Shamblings dead by the winter in more than 19 and 23 of 30 (7 and 0), after
under 124 and 64 s; the plague on them over 31% and 41% of their life (41%,
36%), its first tick under 31 and 22 s (27, 21); Shockwave deaths under 210
(141); a member in a held one's front 5% (26%); trap hits 0 (81); ghouls on
their holder 75% (56%, 57%); the first winter no later than 2:35 (2:01).

**Navprobe** (phase one floor, or the first winter's for the last four; stops
are 386's own): the free tank 4 yd past the inner place, each also for sight of
the middle place.

| Spot | Polar | World X Y |
|---|---|---|
| step 0, 1 | (142, 12), (156, 13) | 494.0 -2117.2, 492.0 -2119.5 |
| step 2, 3 | (51, 5), (10, 13) | 506.7 -2120.8, 516.3 -2122.5 |
| step 4, 5 | (329, 14), (288, 16) | 515.7 -2132.0, 508.5 -2139.9 |
| step 6, 7 | (261, 20), (241, 25) | 500.4 -2144.4, 491.4 -2146.9 |
| step 8, 9, by the 223° shard | (230, 45), (227, 53) | 475.0 -2159.0, 467.6 -2163.8 |
| holder's pull past O9 | (259, 49) | 494.1 -2172.3 |
| spirit holder | (294, 62) | 528.8 -2181.3 |
| free tank, 10N | (267, 62), (280, 62) | 500.4 -2186.6, 514.4 -2185.7 |
| tank slots, first and last column | (287, 51), (334, 51) | 518.5 -2173.4, 549.5 -2146.9 |
| ranged slots, first and last column | (227, 57), (207, 51) | 464.8 -2166.3, 458.1 -2147.6 |
| ranged slots 9 and 10 | (234, 51), (233, 57) | 473.5 -2165.8, 469.4 -2170.2 |

**Question:**

1. If the second 25h Shambling dies in fewer than 23 of 30 and the first two
   together in fewer than 42 of 60, the ghouls may have been its stack-builders.
   Then let the off-tank keep every second ghoul wave at the pile? (a) Yes; (b)
   keep them all on the death knight. Recommend (a), only on that result.

**Review:** the ninth ranged winter slot (used in 1 of 30 25N pulls) and later ones fell at 200° and
below, on or past the platform's edge by the stairs: now up from 227. A carrier whose goal catches the
plague re-picks the bare one; the cover spot is the nearest to the seat within 15 yd; a tank's way
round a trap stays latched.

Shared code: none.

## Round 37 (build `f77e72c6e`'s results, decision 390)

**Read:** `w207-the-lich-king-25h-job1.md` and `w207-the-lich-king-25n-job2.md`
(30 pulls each), all 60 traces, through `--window` and one-off counts of his
swings, the healing and each member's movement round every step.

**Stop rules:** the set is the user's.

**Verdicts on r36 (386)**, 25h; 25n, the target in brackets:

- Works: every trap at a place stepped for; trap hits 3 from 1 trap (0; 81
  before); a member in a held front in 9%; 8% of samples (5%; 26% before);
  Shockwave deaths 159 at 25h (under 210); the plague on the first two
  Shamblings 68 and 49%; 68 and 41% of their lives (31, 41; 41, 36), first tick
  after 21 and 22 s; 21, 22 (31, 22; 27, 21).
- Partial: dead by the winter 26 and 20 of 30; 7 and 3 (19, 23; 7, 0), after 129
  and 89 s; 124 and 90 (124, 64). They live longer, his winter coming at 3:08;
  2:20 (2:35; 2:01). Ghouls on their holder 54%; 58% (75%).
- Worse: the first winter reached by 20 of 30 at 25h (28 before), 413 dead in
  phase one there, 59 at 25n.
- By composition, `--window` misses A / B / C: two dead 25h 5 / 3 / 2, 25n 9
  each; places 25h 1 / 0 / 0; end 25h 0 / 1 / 2; 308 plague 2 / 3 / 1 and 1 / 4 /
  3; add tank 7 / 8 / 4 and 8 / 8 / 7.

**Its back-outs:** three fired. The taunt held for a distracted Shambling
(hunters killed in more than 3 pulls) goes with 390b. The other two read wrong:
`386 end` missed 11 and 22 (over 6) only because the reader held the Shamblings
to 5 yd of a place the code keeps them 8 from; read at 10, 3 and 0 miss. `308 plague` missed 10 at 25n
(over 5), 5 of them landings on a Shambling past 10 yd but inside its combat
reach, which the reader left out; the other misses came 1.7-4.4 s after landing,
none from waiting for a bare goal.

**Why phase one kills at 25h:** 24 of 37 main tank deaths came within 4 s of a
step. It ran 83% of its walking samples with its back to him (85% at 25n): his
swings landed 0.36 a second there and 0.21 facing him, 15.0k against 8.6k a
second (25n 9.9k, 5.9k). 75-88% of the healers left with it, and healing on it
in a step's first 2 s was half of what followed (7.7-8.6k against 15-17k). Then
33 of 56 hunters died within 12 s of their Distracting Shot (25n 14 of 40).

**Picked:**

1. 390a: the holder backs up (4.5 yd/s, so 5-6 s a step) while he hits it and
   stands over 90° off its way, on stand walks only (98% of its walking); a trap
   dodge stays a run.
2. 390a: every healer but the off-tank's waits until he stands at his new place
   (8 s at most), at its old seat or, on steps 1-3, the first spot in reach of
   the walk's end; a trap within 7 yd of it or a holder out of reach or sight
   sends it on.
3. The steps start at 90% and come 8 s apart, 5.5 s when two or more are due.
   Replayed on the 60 traces: all 50 pulls that reached the winter are at the
   end by 70%, his last move (step 8) a median 19 s (25n) and 51 s (25h) before.
4. 390b: Distracting Shot gone, with its walk, its taunt hold and probe; the
   off-tank taunts each Shambling as it forms.
5. Bug: the off-tank hopped between `addtank` and `addtank face`, 258 and 257
   turns within 3 s, its face spot leading the Shamblings out of the 8 yd that
   allowed it. A Shambling now counts as at the place up to 14 yd past it along
   `away` too (`AtPile`); replayed 87 and 138, the rest the walk's own steps.
6. Bug: warlocks took their end seat a step early and died in the cones of the
   Shamblings still walking through (7 pulls); they wait for them to pass.
7. Reader: `390 holder`, `390 taken`, the off-tank's turns, the holder's deaths,
   the two misreads above; 186 tests pass.

**Trap checks:** he has no cone in phase one, so a turn during a step hits
nobody; the waiting healers stand 122° or more off the held Shamblings' facing.

**Retunes and back-outs:**

- Steps from 90%, 8 s and 5.5 s apart: 85% and 5.5 s if his last move (step 8)
  starts under 8 s before 70% in more than 3 pulls or `386 end` misses pass 6.
- A waiting healer leaves for a trap within 7 yd: 10.5 if a throw hits a waiting
  one in more than 2 pulls.
- Backing up from 90° off: from 120° if he is off his place (`386 places`) in
  more than 6 of 30.
- 14 yd past the place: 10 if the plague is on the first Shambling under 60% of
  its life.

**Next window must show** (window 207 in brackets, 25h; 25n): main tank deaths
within 4 s of a step under 8 (24; 0), its back to him in 20% or less (83%; 85%);
no hunter killed by a new Shambling, `390 taken` missed under 5 (10; 8); phase
one deaths under 206; 29 (413; 59); 28 of 30 at the first winter at 25h (20);
the Shamblings no worse: 26 and 20 dead; 7 and 3, after 129 and 89 s; 124 and
90, the plague on them 68 and 49%; 68 and 41%; quick turns under 140 (258; 257).

**Navprobe** (phase one floor; the healers' spots with 5 yd to four sides, and
in sight of the walk's end beside them):

| Spot | Polar | World X Y |
|---|---|---|
| healers' wait, step 1; end of his walk | (160, 29.8); (95, 34) | 475.6 -2114.5; 500.9 -2090.4 |
| healers' wait, step 2; end | (140, 24.4); (64, 32) | 484.9 -2109.0; 517.3 -2096.1 |
| healers' wait, step 3; end, past the 43° shard | (105, 19.9); (38, 38) | 498.5 -2105.4; 533.6 -2101.6 |
| off-tank 18 yd past I9, I10 (floor-checked live) | (220, 56), (220, 65) | 461.0 -2160.4, 453.9 -2167.0 |

**Question:**

1. At 25h nearly every step is a trap's, and half the healers stood within 7 yd
   of it, so they still walk with the main tank. If 8 or more main tanks still
   die within 4 s of a step, seat two of the five healers 12 yd further along the
   walk, so one trap moves only part of them? (a) Yes; (b) no. Recommend (a),
   only on that result.

Round 36's question (every second ghoul wave to the off-tank) is not asked: the
first two Shamblings died in 46 of 60, over its 42.

Shared code: none.

## Round 38 (build `59a710cf1`'s results, decisions 402 and 403)

**Read:** `w209-the-lich-king-25h-job1.md` and `w209-the-lich-king-25n-job2.md`
(30 pulls each), all 60 traces, through `--window` and one-off counts of
freezes, hymns, spheres and Pain and Suffering; the 25h recording's trace.

**Stop rules:** waived, the set is the user's.

**Deaths**, 25h: his melee 162, Shambling melee 147, Raging Spirit melee 147,
Shockwave 135, Soul Shriek 132, Infest 82, Ice Burst 74; median wipe 4:35. 25n:
Raging Spirit melee 220, Shockwave 151, his melee 100, Shambling melee 99, Soul
Shriek 93, Infest 89, falls through the floor 77; median wipe 4:28.

**Verdict on r37 (390)**, 25h; 25n, the target in brackets:

- Works: main tank deaths within 4 s of a step 7; 1 (under 8), its back to him
  4%; 3% (20%), `390 taken` missed 1; 0 (under 5), the Shamblings no worse: 27
  and 22 dead before the winter; 8 and 1 (26, 20; 7, 3).
- Partial: phase one deaths 269; 8 (206; 29), the winter reached 25; 30 (28),
  hunters killed by a Shambling 7; 0 (0), quick turns 238; 135 (140).
- `--window` misses A / B / C: end 25h 2 / 5 / 4, 25n 1 / 5 / 2; places 25h 2 / 5
  / 2, 25n 1 / 0 / 0; holder 25h 2 / 3 / 2, 25n 0 / 1 / 0; two dead 25h 2 / 5 / 2,
  25n 9 / 10 / 10; 308 plague 6 / 1 / 5 and 4 / 1 / 1; add tank 6 / 7 / 3 and 6 /
  5 / 8.
- Its back-outs: `386 end` over 6 (11; 8) and `386 places` over 6 (9) fired; no
  throw hit a waiting healer; the plague was on the first 65%; 67% (60%).

**Picked, each its own commit, in order:**

1. Back-outs: steps from 85%, 5.5 s apart; the holder backs up only from 120°
   off its way.
2. Shards. Every frozen melee stood 1.6-3.9 yd from the 43° shard at r 38-41
   after he left outer stop 4: stop 4 moves 3 yd in, and stops, slides, seats,
   dodges, reach and boundary spots need sight (`lk.boundary` `sight`).
3. Traps: a step's trap is walked off towards the next place (`step`).
4. Infest: the stop at 71%, Infested healed first, hymns held, healers finish a
   cast that fits before the trap arms, slides as short as they can be. The
   slide used to take the spot farthest from the other places, not the nearest.
5. Ranged help, guarded by the next summon.
6. First winter: four guards, two by the gap in the tank cluster and two west;
   six seats in reach of the leftover, taken once the free tank holds it there.
   Melee and free tank take the Shambling before ghouls.
7. Pets passive in winters, sent only at held adds past 46 yd. All 33 Mirror
   Images went for him whatever their mage shot, so that spell is held for the
   whole winter, not only while he is the only target.
8. Reader: `--aims`.

One clock of the next summon (`LichKingClock`, its own commit) serves 4 and 5:
it goes only with both. The commit on pet orders goes with 7.

**Review:** the clock counts to the summon's cast, not the Shambling's appearing
1 s later, and his pace from 45 s in; 4 and 5 keep 4 s spare, 5 2 s once
helping. Living ranged replace dead sphere guards. The sight rule for spots ends
with phase one.

**25n check:** no traps, no freeze, one phase one Infest death: 1 and 4-7 act
there, 2 and 3 have nothing to do.

**Next window must show** (`--aims` on `59a710cf1` in brackets, 25h; 25n), and
each point's back-out:

| Point | Aim | Back out if |
|---|---|---|
| 1 | `386 end` and `386 places` missed in 6 or fewer (11, 9; 8, 1), `390 holder` 7 or fewer (7; 1) | main tank deaths within 4 s of a step 8 or more: backing up from 90° again |
| 2 | no pull frozen (3 of 30; 0) | `386 places` over 9: stop 4 at 34 yd again |
| 3 | walks over 60° off the way: ranged under 10% (716 of 2,303), healers 10% (263 of 1,202) | over 2 trap throws (2) |
| 4 | Infest deaths in the casts within 6 s of 70% 5 or fewer (26 in 11), all phase one 30 or fewer (63; 1), no stop over 10 s | 70% over 10 s later without help, or casts 2-6 kill over 10 (6; 1) |
| 5 | three up 5 s a pull or less (15; 5) | 70% over 15 s later (3:04.5; 2:19.3) or over 6 of 30 pulls past the fourth summon (4 of 25; 0): 10 s lead; ranged pulls off a tank over 6 (3; 1): off |
| 6 | ranged without a target under 35% (59%; 61%), 75% of leftovers dead in the winter (15 of 27; 44 of 72) | Ice Burst deaths over 74; 21: six guards |
| 7 | pets in the storm under 10% (55%; 45%) | a spirit or Shambling pulled off its tank by a pet in over 2 pulls: pets stay home |

**Navprobe**, for the orchestrator (floor with 5 yd to four sides; sight with
the shards placed):

| Spot | Polar | World X Y | Sight to |
|---|---|---|---|
| outer stop 4; its holder's walk end | (47, 31); (35.6, 34) | 524.8 -2102.0; 531.3 -2104.9 | middle stop 4 (509.8 -2107.7) |
| winter seats 1-3 | (254, 51), (254, 57), (247, 51) | 489.6 -2173.7, 487.9 -2179.5, 483.9 -2171.7 | the leftover (500.4 -2186.6) |
| winter seats 4-6 | (248, 57), (241, 51), (242, 57) | 482.2 -2177.5, 478.5 -2169.1, 476.8 -2175.0 | the same |
| west guards | (234, 51), (236, 57) | 473.5 -2165.8, 471.7 -2171.9 | C and the seats |
| east guards | (300, 51), (299, 57) | 529.5 -2168.6, 531.3 -2174.5 | C and (270, 51) |

Kept, but near a shard's shadow by my geometry: melee behind him at outer stop 1
(139, 33); middle 4 to its walk end; middle 9 (239, 32) to the free tank past
inner 9 and 10 (234, 42), (230, 50).

**Missed, not picked** (ranked): ghouls off their holder 57; Enrage 35; Soul
Shriek hits 34; the second 25n Shambling alive at the winter 29; Frenzy with no
button 27 of 28 at 25h; the Val'kyr split 18 of 31; the falls in the second
winter (question 2).

**Why they fall** (25n): the drop starts 3.5-6.3 s after he turns to
the second winter, as his cast swaps the platform (`DESTROYED`, then 1.5 s later
the whole floor), and nearly all stood at 45-46 yd. `FloorSnap`
(`LichKingTick.cpp:374`) puts back only bots within 44 yd of C.

**Questions:**

1. (Window 213: they killed 5 at 25h, so the ban stays by its own rule; 13 at
   25n, all in two casts.) The hymn ban also takes Divine Hymn out of phase one's raid cooldown turn.
   On `59a710cf1` it covered 60 of the 2nd-6th Infests at each size with no
   death; the 90 and 84 without it killed 6 and 1. If those casts kill over 10 at
   25h now, may a priest channel it again as such an Infest lands? (a) Yes; (b)
   keep the ban. Recommend (a), only on that result.
2. In the second winter the server takes the floor away for 1.5 s, and bots
   waiting at the edge fall to their death, up to 19 at once. A rescue that puts
   a fallen bot back on the floor exists (a cheat, `lk.floorsnap`) but stops 2 yd
   short of where they wait. Widen it to 50 yd from the centre for that cast?
   (a) Yes; (b) no, move the wait inside 44 yd, into the winter's first ticks.
   Recommend (a): the fall is a server fault, not a mechanic.
   **Answered: neither, the cheat goes** (plan decision 405). The falls are our
   fault: only bots ordered to the ring while the floor is away sink.

Shared code: none.

## Verdict on round 38 (window 213, `d7cf9fb65`)

30 wipes at each size, the lows as before. 25h; 25n, `59a710cf1` in brackets:

| Point | Result | Line |
|---|---|---|
| 1 | `386 end` 7; 9 (11; 8), `386 places` 12; 2 (9; 1), `390 holder` 3; 2 (7; 1), holder deaths within 4 s of a step 4; 2 (7; 1) | held |
| 2 | frozen 0 (3; 0) | `386 places` over 9 is met, but each of the 12 misses is the held Shamblings' share, not stop 4's: kept |
| 3 | off the way: ranged 1 of 2,391, healers 0 of 1,253 | trap throws 4 (2), over its 2, one member each: kept, the user's order; watch |
| 4 | Infest deaths in the last 6 s 1 (26), all phase one 35; 14 (63; 1), longest stop 10.2 s | casts 2-6 killed 5; 13 (6; 1): held at 25h, 25n's 13 fell in two casts |
| 5 | three up 4; 4 s (15; 5), 70% at 3:14.0; 2:19.2, past the fourth 5 of 24 | held |
| 6 | ranged without a target 23%; 17% (59; 61), leftovers dead 9 of 17; 48 of 61 | Ice Burst 60; 22 (74; 21): 25n one over its 21, kept |
| 7 | pets in the storm 12%; 22% (55; 45) | adds pulled off a tank in 1; 0 pulls: held |

Of the 25h raids 6 fell in phase one, 5 in the first winter and 19 in phase two; at 25n 1, 0 and 29, 11 of
them seeing the second winter. Phase two's Infests kill 2.1 each at 25h as before (182 in 85, was 127 in 62): the rise
in Infest deaths is longer phase twos.

## Round 39 (build `d7cf9fb65`'s results, decision 405)

**Read:** `w213-the-lich-king-25h-job1.md` and `w213-the-lich-king-25n-job2.md`
(30 pulls each), all 60 traces, and every Lich King trace on disk (2,419) for
Frostmourne.

**Stop rules:** waived, the scope is the user's: the floor cheat goes and its
causes are fixed, nothing else.

**Verdict on r38:** held, point by point in the last section of
`history/the-lich-king.md`.

**Deaths**, 25h: his melee 167, Shambling melee 145, Infest 132, Shockwave 130,
Soul Shriek 114, Raging Spirit melee 111. 25n: Raging Spirit melee 168, his melee
162, Shockwave 154, Soul Shriek 145, Infest 69, Shambling melee 57, killed by the
script under the floor 54.

**Why they sink** (25h; 25n, with the cheat on):

1. *Second winter's gap* (25n, 11 pulls): `RingStandable` called every state but
   `DAMAGED` a whole ring, so `DESTROYED` sent all to their ring places at once:
   `icc lich king stand`, 230 bots; 205 sank and 55 died (218 and 174 by
   decision 405's narrower count). 163 bots still waiting for
   theirs: none sank.
2. *Phase two*: 681; 1,644 dips. 493; 1,093 follow `reach melee`, 168; 472
   `reach spell`: the target, a Val'kyr or a bot she dropped, was past 44 yd in
   2,219 of the 2,225 with a known target, under the floor in the other 6. The
   rest: resurrect walks to a body on the fallen ring, plague walks to a spot
   chosen before the Quake, the stack. 42 fell 15 yd or more, most came back; 5; 7
   died there without her help.
3. *Disengage off the edge*: 38 of the 98 our edge casters did at 25n leapt
   outward. `SetFacingTo` turns a bot on its next update, so the leap took the
   old facing.
4. *Frostmourne*: no sink and no rescue in any trace. Five 25n pulls had one
   member inside, 2-40 s, height steady at 1051, no walk given; no heroic pull
   got there. Nothing to fix; walks there stay unproven.

**Built**, each its own commit, in order:

1. The gap. `DESTROYED` counts as no ring; while it lasts one movement hold
   (`floor gap`) refuses every new walk of any strategy, and `floor gap spells`
   Charge, Blink, Disengage, Killing Spree and the two Intercepts. A walk under
   way goes on. The core turns the state and the collision back in one call.
2. The broken ring. `floor guard` holds reach walks, tank facing, set-behind and
   charges to a unit past 44 yd or under the floor, and a Blink or Disengage
   landing there. A chaser of a carrier past the edge walks toward her to 43 yd
   out at most (`lk.valkyr` `ledge`): ranged shoot her all the way, melee until
   about 51 yd, then he is their target. A plague spot is chosen anew once its
   floor is gone. The edge Disengage turns first, then leaps.
3. Reader: `405 deaths`, `405 dips`, `405 gap`, `405 valkyr` in `--guide`.
4. `lk.floorsnap` and `IccRaidCheat` removed, both floors.

**Next window must show**, `d7cf9fb65` in brackets (25h; 25n), the Val'kyr's own
drops left out. No back-out: a miss means a cause is left.

| Line | Aim |
|---|---|
| `405 gap` | 0 walks, 0 sunk (none got there; 230 and 205 of 230 members) |
| `405 dips` | 0 (667; 1,848) |
| `405 deaths` | 0 (5; 62) |
| `405 valkyr` | 10% or less (9.7%; 11.8%), and with her past the ring under 24%; 34% |
| `valkyr drops` | no more than 7; 8 pulls |
| `232 spurs` | no more than 9 of 11: all stand 1.5 s longer on the spurs, 1 yd past the aura |

**What would point to a third cause:**

- `405 gap` with members sunk without a walk: a walk under way is laid anew when a
  bot's speed changes or a stun ends (`PointMovementGenerator`), seen in no trace.
- `405 dips` naming a walk of ours (`stand`, `stack`, `defile`) or, in phase two,
  `reach` with a target inside 44 yd: the walk ended on the floor and still sank.
- `405 dips` naming `Charge`, `Disengage` or `Blink`: a leap past the guard.
- `frostmourne` in either line: that floor fails as well.

**Navprobe:** nothing, no new coordinates. The ledge is computed live on the
standing floor, 43 yd out at most.

**Missed, not coded** (ranked, for the fight's own build): State's open failures
1-3 and 5-7, then

- a bot a Val'kyr drops stands in the air and walks back (question 1);
- he sinks up to 20 yd under the floor for 2-12 s in 10 of 60 pulls (5; 5), each
  time with such a bot as his victim, so melee can't reach him.

**Question:**

1. A Val'kyr that reaches the edge drops her player to his death. A dropped bot
   only hangs in the air and walks back, since a fall is made by a real player's
   game client and bots have none. Should a dropped bot die too? (a) Yes: every
   drop costs a member, as in a real raid, and he no longer sinks after a bot
   standing in the air; (b) no, leave it. Recommend (a): coming back is a free
   pass like the cheat was.

Shared code: `IccRaidCheat` left `Shared/ICCSharedHelpers`; no other caller.

**Review:** causes 1-3 borne out on the 60 traces. Fixed:

- A chaser whose way to its `ledge` spot a puddle closed stood idle with reach
  held; it now goes back to him. One dropped past the edge walks in before it
  shoots.
- `floor guard intervene`: Intervene could run at a dropped bot past the edge.
- The plague spot's floor check runs only on the broken ring: it could move spots
  in phase one and the first winter too.

Left: 155 of the 230 bots in the gap were still walking as the floor went, 142
of them inside 45 yd, so a walk under way must now hold 1.5 s. The traces show
only its first 0.3 s; `405 gap` settles it.

## Round 40 (build `f43c5bc90`'s results, decision 409g)

**Read:** `w214-the-lich-king-25h-job3.md` and `w214-the-lich-king-25n-job4.md`
(30 pulls each), all 60 traces, and in the core `Player::HandleFall`,
`EnvironmentalDamage`, `MotionMaster::MoveFall` and `boss_the_lich_king.cpp`.

**Stop rules:** waived, the scope is the user's: 409g and nothing else.

**Verdict on r39:** in State, "Fixes in place".

**How a real player's drop ends:** by the script, not by fall damage. Every 5 s it
kills any player under Z 700 (`Unit::Kill`, which asks for no immunity). A client
falls from Z 846 to 700 in about 4.0 s, so the player dies 4-9 s after the drop,
Divine Shield or not. Only when he no longer runs his script (a wipe) does the fall
go on to the flat Z 0 the map reads there, about 15.6 s, where `HandleFall` deals
its damage and immunities count. That kill works on bots: 48 sunk ones on older
builds died with `cause: script`.

**Why bots lived** (`f43c5bc90`, 25h; 25n): nothing on the server moves a bot down.

1. 140; 122 living members let go past the edge, in 21; 22 pulls. 46; 20 of them
   died within 16 s, none to the fall: Infest 22; 10, his melee 22; 5, a Raging
   Spirit 1; 4, Soul Reaper 1; 1. The rest walked back in 4-9 s.
2. He turns to a dropped bot 0.0-0.7 s after the drop and his path to it leads
   straight down: under the floor to Z 798-835 in 9; 4 pulls. That is 13 of 60;
   the "10 of 60" of round 39 was `d7cf9fb65`'s.

**Built:**

1. *The fall* (`Jobs/LichKingFall`). Any bot's tick, every 200 ms, notes who a
   Val'kyr carries, and once she lets go whether floor reads under it (`lk.drop`:
   `carried`, then `floor` or `fall`). On `fall` it stops casting, attacking and
   walking, loses its threat and drops at real gravity (`MoveFall`). The script
   does the killing; a fall that reaches the ground lands through `HandleFall`.
   The ring that fell at a Quake counts as no floor, and so does a release by the
   second winter's despawn.
2. *Nothing else until it dies*: a multiplier zeroes its every action, its ticks
   end early, and no duty, external, cure or election counts it.
3. *The body*: no resurrect target for anyone, and no Soulstone or Reincarnation
   of its own, until it lives again after the wipe.
4. *Reader*: the mechanic "dropped past the edge by a Val'kyr" in the window
   report; `409 drops`, `409 floor`, `409 his dips` in `--guide`; `--valkyrs`
   lists each member let go. Infest, Soul Shriek, spirit, reaper taker and `232
   spurs` counts leave these deaths out.

Real players are never touched: only bots are noted as carried.

**Next window must show**, `f43c5bc90` in brackets (25h; 25n). No back-out: the
user ordered it, a miss means a cause is left.

| Line | Aim |
|---|---|
| `409 drops` | every one dead, 0 acted, 0 back up (missed in 20 of 21; 21 of 22 pulls) |
| `409 his dips` | 0 with a dropped bot as his victim (9 of 26; 4 of 29) |
| `409 floor` | 0 dropped over floor dead under it (not measured before) |
| `405 deaths` | 0 beside the drops (0; 0) |

Deaths in phase two will rise: 94 and 102 dropped members lived on before. So
compare pulls by phase reached, not by deaths. `valkyr drops` (11; 3) will fail in
every pull with a drop, as it should.

**What would point to another cause:**

- `409 drops` with members alive and no `lk.drop` in the trace: the 200 ms scan
  missed the ride.
- `lk.drop` `floor` for one let go 50 yd or more out in phase two, or `fall` for
  one inside 46: the collision read of the broken ring is wrong at that spot. It
  is the one part no trace could prove before the pulls.
- Deaths later than 9 s after `fall`: the script wasn't running, or the drop
  stopped on the way.
- `409 his dips` over 0: his victim kept despite the threat reset.

**Navprobe:** nothing, no new coordinates.

**Missed, not coded:** State's open failures. No new cause found.

**Question:** none.

**Shared code:** `GenericTriggers.cpp` (`SelfResurrectTrigger`) and
`PartyMemberToResurrect.cpp` ask `IsLkFallBody`, beside the ToC and Yogg-Saron
checks and false on every other map. `tools/raidtest/pulls.py`: a new reader
hook, `death_mechanics(trace)`; every other reader keeps its report.

## Round 41 (build `0a1cfda74`'s results, decision 410)

**Read:** `w215-the-lich-king-25h-job3.md` and `w215-the-lich-king-25n-job4.md`
(30 pulls each), all 60 traces and window 214's 60, `boss_the_lich_king.cpp`,
`Spell.cpp` (`SelectImplicitConeTargets`) and `HasInLine`.

**Stop rules:** waived, the scope is the user's: 410 whole.

**Verdict on r40 (409g):** the fall works. Of 261 falls every one let go from 54
yd out dropped into the void and died a median 4-8 s later. One flaw: 12 let go
49.5-53.7 yd out came down on the platform's steep rim wall at Z 818-838, counted
as landed, and 9 of them (25n) walked back up and fought; those gave his dips too.

| Line | `f43c5bc90` (25h; 25n) | `0a1cfda74`, Spirit of Redemption left out |
|---|---|---|
| `409 drops` missed | 20 of 21; 21 of 22 | 1 of 14; 10 of 26, all on the rim |
| `409 his dips` | 9 of 26; 4 of 29 | 1 of 23; 2 of 30, all on the rim |
| `409 floor` | not measured | 0 of 2; 0 of 21 |

A holy priest's Spirit of Redemption after such a death read as "back up": the
reader now leaves it out.

**Built:**

1. *Groups* (`LichKingStands`): 410's bearings at r 54, each a 0.8 yd spiral, so
   14 bots fit in 3 yd. Healers and ranged split evenly, melee in the middle, a
   guard a group and a fourth in the middle. On the spurs the same at r 46.
2. *Gaps* (`LichKingSpirits`): each spirit tank in one gap a winter, its pile at r
   57. It leads the pile in from beyond, then stands on its outer side: at the old
   spots piles faced a median 57-65° off outward, the tank 5 yd to one side.
3. *The Shambling first*: target, taunt and walk (`gap fetch`) of the free tank,
   or of the last bot tank with it dead; a spirit goes to the tank with less to
   hold. Nobody else, pets and area damage included, hits one not yet held 3 s.
4. *Spheres:* any ranged shoots one within 18 yd of its target first. Guards alone
   don't do it: those killed at 25h died a median 14 yd off, 26-27% burst with all
   four alive, first shot 8 s in, under one bot on each.
5. *The rim* (`LichKingFall`): a fall that touches ground above Z 801 slides 2 yd
   outward and goes on.
6. *Reader and sheet*: 410's figures per winter in `--winters` and summed in
   `--aims`; `fightmodel.py static` prints a CONE_LINE spell as a strip.

7. *Hunters* (412, `LichKingRedirects`, added after the review): one hunter's
   Misdirection on each fresh Shambling, then each spirit, rooted ones too.

Gone: the clusters, seats and spirit spots, the 28 yd spirit walk.

**Fixed in review**, none of it met by a bot raid with both tanks up:

- A lone tank holding a Shambling never walked into taunt reach of a spirit at the
  third group (39 yd off, 27 needed), so nobody took it: it goes now, Shambling along,
  its cone near the middle group for some 3 s. Back out: Shockwave deaths in the
  middle group during a `gap reach`.
- With a human tank: the bot tank taunted the Shambling off it, led and reached for
  its spirits, and melee stood idle in the middle group beside what it held.
- Two loose Shamblings within 10 yd got one taunt, no Challenging Shout or Roar.

**Checked:** a spirit is taunted from the gap for the two groups beside it (15 yd),
for the third after a walk of up to 14 yd inside its 3 s root. On its way it can't
shriek: the first comes 12-15 s after it appears. A Shambling can Shockwave on its
way in: from I10 (230, 50) to the 227.75 gap its cone points at the tank past it,
outward; one fetched among the groups is the open risk.

**Next window must show** (deaths in the first winter; 30 pulls a size):

| Line | `f43c5bc90` 25h; 25n | `0a1cfda74` 25h; 25n | Aim 25h; 25n |
|---|---|---|---|
| to Shamblings | 22; 120 | 57; 58 | 5; 20 or fewer |
| to Raging Spirits | 89; 100 | 96; 64 | 44; 50 or fewer |
| to Ice Burst | 33; 7 | 79; 8 | 33; 7 or fewer |
| spheres burst | 60 of 208; 27 of 238 | 65 of 205; 26 of 240 | fewer |
| members a strip hit, median | 5; 5 | 5; 5 | 7 or fewer |
| to the strip | 14; 1 | 29; 1 | 14 or fewer at 25h |
| second winter 25n: spirits, Ice Burst | 66, 8 in 14 | 32, 2 in 8 | no more a pull |

And `409 drops` and `409 his dips` 0 with a dropped member, `412 redirects` 60% or
more (0 of 5 in two pulls of `0a1cfda74`).

**Back out:**

- Strip median over 7, or over 14 strip deaths at 25h: groups further apart or a
  fourth one, asked first.
- *4* (18 yd): leftover Shamblings alive into phase two up from 4 of 22 at 25h
  with Ice Burst deaths not down: guards only again.
- *7*: spheres bursting on a group up while `lk.target` shows hunters on `redirect`:
  Shamblings only, spirits left to the taunt.
- *5*: a dropped member read under the platform and alive 16 s later: end the
  slide at the first ground.

**What would point to another cause:** Shambling deaths with `lk.target` on it and
`gap fetch` noted: the taunt was down or resisted, not the order. Spirit deaths on
a member whose tank held a Shambling: two loads on one tank, so split by hand.

**Navprobe** (display 9257, ring down): group seats at r 46 on -25.5, 0 and 25.5
±3.5°, the tanks on ±12.75. Display 9276: a tank up to 6.5 yd to either side of
its gap's bearing at r 50-62.

**Missed, not coded:** State's open failures 1 and 3-7.

**Question:**

1. In phase two leftover Shamblings killed 72 at 25n on `0a1cfda74` (30 on
   `f43c5bc90`): the free tank goes to its spirit and ignores them. Should it keep
   410's order there too, the Shambling first, held on the leftover spot beside
   him? (a) Yes; (b) no, let r41 kill them in the winter and look again.
   Recommend (a): the same loss, the same cure.

**Shared code:** none in C++. `tools/botobs/gamedata/gamedata.py` and `sheet.py`
(the strip), with a test; every other cone prints as before.

## Round 42 (build `d0bdaba21`'s results, decision 413)

**Read:** `w216-the-lich-king-25h-job1.md` and `w216-the-lich-king-25n-job2.md`
(30 pulls each), their 60 traces and window 215's 60 for the figures before 413,
`PlayerbotAI::UpdateAI`, `UnitAI`'s swing timer, the Shockwave's script.

**Stop rules:** waived, the scope is the user's: 413 whole.

**Verdict on r41 (410, 412):** works at both sizes; no back-out met. Deaths in the
first winter, 30 pulls a size:

| Line | Before, 25h; 25n | Aim | `d0bdaba21` |
|---|---|---|---|
| to Shamblings | 57; 58 | 5; 20 | 5; 23, 15 of those melee beside one (below) |
| to Raging Spirits | 96; 64 | 44; 50 | 54; 38 |
| to Ice Burst | 79; 8 | 33; 7 | 46; 0 |
| spheres burst | 65 of 205; 26 of 240 | fewer | 47 of 232; 15 of 240 |
| his strip: median hit, deaths | 5; 5, 29 | 7, 14 | 6; 5, 2 |
| second winter 25n: spirits, Ice Burst | 32, 2 in 8 | no more a pull | 29, 9 in 14 (3 pulls) |
| `409 drops`, `409 his dips` missed | 11, 3 | 0 | 3, 1, both 25h |
| `412 redirects` missed | all | 60% a pull | 4 of 29; 3 of 30 |

The 25h spheres are the miss: first shot at a median 5.0 s before the burst, three
bots on it 3 s before (question 2).

**Bugs of r41, fixed:**

1. *Dead in her arms* (`LichKingFall`): three 25h members died while a Val'kyr held
   them past the edge, took a Soulstone or Reincarnation there and walked back in.
   Such a death counts as a fall now (`lk.drop` `body`): no self or raid resurrect.
2. *Melee beside a Shambling* (`MeleeSpiritStand`): they stood 3 yd inward of the
   pile and followed only once it had moved 2 yd, so 15 died within 1.9 yd of one,
   inside the 2 yd its Shockwave always hits. Now 4 yd off every Shambling, inside
   their reach, followed from 1 yd.
3. *Reader:* a Val'kyr still up as the second winter starts carried its member (three
   false `405 dips`), and the floor came back 44 ms early once (a false `405 gap`).

**Built (413), phase one, every size:**

- *(a)* `LichKingPredict` (own file, opened per phase by `PredictsHits`): swing timers
  of him and each held Shambling, sized at their maximum in their state now. Floor
  40%, landing 0.3 s after the hit, let go 0.2 s before landing at 90%.
- *(b)* `lk.spike`: a death within 2.5 s asks instants, then the fastest heals, each
  healer once, none whose heal can't change the fall.
- *(c)* `LichKingSaves`: one at a time, 1.5 s apart, for a predicted death, a Frenzied
  Shambling or 15 Siphon stacks; in the first 10 s only for a death. `save hold`
  keeps every other row off the buttons.
- *(d)* healers whose place a step moves dodge the trap, heal, and follow once he
  stands. *(e)* the free tank taunts him from where it stands. *(f)* a returned main
  tank takes him back at 70%. *(g)* no taunt during a Shockwave, or where the turn
  points it at three or more of a camp (a non-tank's Shambling excepted).

Review fixed: heals ahead, spikes and saves cover a player off-tank; the second tank
healer takes the tank no heal follows yet; heals ahead yield to a dying raid member; a
plague carrier answers a spike with instants only; a spike drops no resurrection; a
stronger own button before an external; the first tank dead stays the returning one when
both die in turn, and gets a tank healer; melee within 3.5 yd of a Shambling count
against a taunt only in its cone; no Righteous Defense on a Shockwaving Shambling's victim.

Checked by replaying `0a1cfda74`: the 40% floor asks for a heal at the first hit of
each of the seven two-hit deaths, 35% misses one; it asks at 86% of his swings, ten
heals landing a minute, a paladin casting 44% of its time.

**Next window must show** (phase one, 30 pulls a size, `--guide` 413 and `--aims`):

| Line | `d0bdaba21` 25h; 25n | Aim |
|---|---|---|
| pulls losing his tank; the free tank | 6, 5; 2, 1 | 3, 3 at 25h; no more at 25n |
| cast heal under way at his hits | 43%; 48% | 75% |
| Shockwaves killing 5+ after a tank's death | 0 (3 on `0a1cfda74`) | 0 |
| pulls reaching the winter | 29; 30 | 29; 30 |
| saves on top of another | 110 of 403; 74 of 307 | under 10 |
| paladin mana at its end | 56%; 52% | over 25% |
| other deaths | 52; 10 | no more |
| first winter: melee dead within 2 yd of a Shambling | 0; 15 | 0 |

**Back out:**

- *(a)* paladin mana under 25%, or other phase one deaths above 52 at 25h: floor 35%
  first if only mana fails, else heals ahead off.
- *(c)* a tank dead with `lk.save` never noted and its button ready: siphon back to a
  tank's health; dead with all on cooldown: siphon from 20 stacks.
- *(f)* the returned tank dead within 20 s of its taunt in 2 pulls: 90%.
- *Melee 4 yd off:* first winter Shamblings outliving it more often than 5 of 60 at
  25n: 3 yd, followed from 1 yd.

**What would point to another cause:** a tank dead with heals landing on time and
`lk.ahead`'s size far under the hit: the size model, not the timing. Many `broken`
casts: walks still cut them.

**Navprobe:** no new fixed coordinate; every place is found live on checked floor.

**Missed, not coded:** a Shambling's cone at a winter's end, its tank walking in past
it: 12 deaths in 3 pulls (question 1 would cover it). A rogue's Sprint running out in
the floor gap sank it 4 yd once. State's open failures 2, 3 and 5-8.

**Questions:**

1. After the first winter the free tank drops its Shambling for its spirit: 41 dead
   in 4 of the 5 25n pulls with one left (72 on `0a1cfda74`). Should it keep the
   Shambling first in phase two too, held beside him and led in from the ring last?
   (a) Yes; (b) no, only kill it faster in the winter. Recommend (a).
2. At 25h one Ice Sphere in five still bursts: ranged start on it 18 yd from its
   target, 5 s before. (a) From 28 yd; (b) one more guard; (c) leave it. Recommend
   (a): the leftover Shamblings die in time now, so the shots are free.

**Shared code:** `PlayerbotAI::UpdateAI` spares the one cast `MarkHealAhead` marked from
the full-health interrupt; the mark ends with that cast, and only this fight sets it.

## Round 43 (build `9bf26f496`'s results, decisions 414 and 416)

**Read:** `w217-the-lich-king-25h-job1.md` and `w217-the-lich-king-25n-job2.md`, only the
pulls that count (28 and 30; the rest had server freezes), window 216's 60 for the
carries, `boss_the_lich_king.cpp`'s Val'kyr and Soul Reaper scripts, the shared
`RaidPredictiveHealing`.

**Stop rules:** waived, the scope is the user's: 414 a-c and 416 whole.

**Verdict on r42 (413, phase one):** works, no back-out met.

| Line | `d0bdaba21` 25h; 25n | Aim | `9bf26f496` |
|---|---|---|---|
| pulls losing his tank; the free tank | 6, 5; 2, 1 | 3, 3 at 25h | 0, 0; 0, 1 |
| cast heal under way at his hits | 43%; 48% | 75% at 25h | 74% (1019); 65% (707) |
| Shockwaves killing 5+ after a tank's death | 0; 0 | 0 | 0; 0 |
| pulls reaching the winter | 29; 30 of 30 | 29; 30 | 28 of 28; 30 of 30 |
| saves on top of another | 110 of 403; 74 of 307 | under 10 | 0 of 270; 0 of 141 |
| paladin mana at its end | 56%; 52% | over 25% | 46%; 50% |
| other deaths | 52; 10 | no more | 8; 11 |

Three B pulls at 25h ended phase one with a paladin under 25% (12% lowest), not looked
into. First winter deaths to Shamblings are 18 at 25h (5): 17 to three Shockwaves of the
free tank's as the raid crosses its front (question 1), none by a rule of r42.

**Move of `LichKingPredict` into shared code** (no pull has run on it yet): read side by
side, one difference: a queued next-swing strike now counts at its weapon percent,
which he and his adds never use in phase one.

**Root causes:**

- *Phase two's tanks:* a heal under way at 43% of his hits at 25h, his haste after a Soul
  Reaper, and saves spent on every one of them whether it could kill or not.
- *Leftover Shamblings:* both 25h pulls (24 dead) had the free tank walk in holding it and
  die 3.4 and 4.6 s into phase two, unhealed while its healers ran in.
- *Val'kyrs:* 190k a second over three of them; dealers walked 34-40% of a carry, a third
  aimed at another one; the shared tank gate held every damage cooldown on them (134
  casts on a Val'kyr against 319 on him); tank healers held off the stack were grabbed
  17-27 yd out, next to the edge.

**Built:**

- *414 a:* `PredictsHits` in phase two, spirits and Soul Reaper's delayed hit included, a
  save only for a predicted death. The two tank healers heal ahead and feed the coming
  Soul Reaper taker; the free and raid healers only answer spikes, Infest first. The
  review capped Anti-Magic Shell at half the tank's health, as the core does. A healer on
  a trap or Defile run no longer counts for a spike (phase one too): the run outranks it.
- *414 b:* the free tank takes loose and rising Shamblings before spirits, held on the
  leftover spot; its healers stand for it from phase two's first second.
- *414 c:* spheres from 28 yd at 25h.
- *416:* `lk.focus`, one Val'kyr for every damage dealer, a healer's first; stuns, slows
  and Infernos on the waiting ones first; ranged stand and shoot till 27 yd; edge casters
  walk out only once she is 25 yd off; damage cooldowns in phase two only while one
  carries; no healer holds the stack walk for a tank from 5 s before a wave to 6 s after.
- *Cooldowns:* no clash with the holds before it. Lust, Army, Mirror Image and the summons
  are held in phase one and the winters only; in phase two 416's rule alone decides. The
  shared burst gate saves its names for bosses, so a row of his own casts them on her
  (`lk.burst`): the user wants no shared code changed for cooldowns on adds (409 a).
- *Reader:* `reaper cover` and `valkyr split` judged the old rules, replaced by `reaper
  deaths` and the 414 and 416 lines; `--ahead` and `--aims` cover phase two and the waves.

**Next window must show** (30 pulls a size, `--window`):

| Line | `9bf26f496` 25h; 25n | Aim |
|---|---|---|
| first waves freeing one, two | 13, 3 of 28 (both windows 25, 7 of 59); 30, 29 of 30 | 90%, half at 25h |
| first wave freed at 25n | 74 of 81 (both 145 of 163) | 89% or more |
| over the edge a pull | 8.8 (both 8.0); 5.4 | 5 or fewer at 25h |
| dealers on a Val'kyr on the same one | 68%; 70% | 90% |
| ranged, melee walking while one carries | 38%, 39%; 41%, 41% | 20%, no more |
| pulls losing his tank with the raid up in phase two; the free one | 12, 5; 12, 0 | 5, 2; 5, 0 |
| cast heal under way at his hits there | 43%; 45% | 60% |
| killed by a leftover Shambling there | 24; 0 | 5; 0 |
| spheres burst | 40 of 224; 13 of 240 | 22 at 25h |

**Back out:**

- *416:* at 25n fewer than 89% of the first wave freed: the old split there.
- *Standing till 27 yd:* Infest deaths over 5.9 a pull at 25h, or `405 valkyr` missed in
  more than 12 and 18 pulls: follow from 20 yd.
- *Cooldowns in waves only:* fewer than 6 cast on a wave a pull at 25h: open from phase
  two's start.
- *414 a:* paladin mana at phase two's end under 20% on average (31; 38), or Infest deaths
  as above: heals ahead off there, saves and spikes stay.
- *No heal hold round a grab:* his tank dead inside those 11 s in 3 pulls: 2 s before.
- *28 yd:* leftover Shamblings alive into phase two in more than 2 pulls of 28, or first
  winter spirit deaths over 34 at 25h: 23 yd.

**What would point to another cause:** `416 focus` passing with the first wave still
unfreed: damage, not aim (question 2). His tank dead with a heal landing on time: the size
of a hasted pair, not the timing.

**Navprobe:** no new fixed coordinate.

**Missed, not coded:** State's open failures 3 and 5-9.

**Questions:**

1. At 25h three Shockwaves killed 17 as the raid ran past the free tank's Shambling, two
   3-4 s into the first winter, one as it came back in. Should a melee stun stop that cast
   while the raid is on the move? (a) Yes, one stunner kept for it; (b) no. Recommend (a).
2. Some cooldowns of 2-3 min go in the first winter and are still down at the first wave
   90 s later (Feral Spirit, Avenging Wrath, Cold Blood, about one each a pull). Hold
   them for the wave? (a) Yes, if the next window misses the first wave's aim; (b) no.
   Recommend (a).

**Shared code:** `raidobs/healing.py`'s `prediction_row` takes a phase's spans.
`RaidPredictiveHealing` is unchanged, no bug found.

## Round 44 (decision 423, no new results)

**Read:** window 218's `early/q-the-lich-king-3.md` (16 pulls at 25h) and
`early/q-the-lich-king-1.md` (23 at 25n; the order said 25 of each, the files and the plan's
Status hold these), window 217's 28 and 30 pulls on `9bf26f496` for a before without
freezes, one trace at a time.

**Stop rules:** waived, the scope is 423 a and b whole.

**Round 43: no verdict, by order.** Freezes spoiled window 218 (`24171ceaa`), its pulls are
repeated. Still to judge, 30 pulls a size, `--window`:

| Line | `9bf26f496` 25h; 25n | Aim |
|---|---|---|
| first waves freeing one, two | 13, 3 of 28 (both windows 25, 7 of 59); 30, 29 of 30 | 90%, half at 25h |
| first wave freed at 25n | 74 of 81 (both 145 of 163) | 89% or more |
| over the edge a pull | 8.8 (both 8.0); 5.4 | 5 or fewer at 25h |
| dealers on a Val'kyr on the same one | 68%; 70% | 90% |
| ranged, melee walking while one carries | 38%, 39%; 41%, 41% | 20%, no more |
| pulls losing his tank with the raid up in phase two; the free one | 12, 5; 12, 0 | 5, 2; 5, 0 |
| cast heal under way at his hits there | 43%; 45% | 60% |
| killed by a leftover Shambling there | 24; 0 | 5; 0 |
| spheres burst | 40 of 224; 13 of 240 | 22 at 25h |

Its back-outs, still to judge:

- *416:* at 25n fewer than 89% of the first wave freed: the old split there.
- *Standing till 27 yd:* Infest deaths over 5.9 a pull at 25h, or `405 valkyr` missed in
  more than 12 and 18 pulls: follow from 20 yd.
- *Cooldowns in waves only:* fewer than 6 cast on a wave a pull at 25h: open from phase
  two's start.
- *414 a:* paladin mana at phase two's end under 20% on average (31; 38), or Infest deaths
  as above: heals ahead off there, saves and spikes stay.
- *No heal hold round a grab:* his tank dead inside those 11 s in 3 pulls: 2 s before.
- *28 yd:* leftover Shamblings alive into phase two in more than 2 pulls of 28, or first
  winter spirit deaths over 34 at 25h: 23 yd.

Pointing to another cause: `416 focus` passing with the first wave still unfreed is damage,
not aim; his tank dead with a heal landing on time is the size of a hasted pair.

**Root causes:**

- *(a)* No rule stunned a Shockwave on purpose, and Enrages had used up the one stun in
  reach: the melee DPS stand 20-35 yd off in phase one. The free paladin's Hammer of Justice
  went 7 s before `631_121`'s Shockwave at 3:02.8 (9 dead), the free warrior's Shockwave 9 s
  before `631_93`'s at 4:24.5 (5 dead), the free druid's Bash 46 s before `631_155`'s at
  2:40.9 (3 dead), a DPS paladin with a ready stun 10-11 yd off. On the run the trap and
  Quake walks also outranked the stun row.
- *(b)* The shared burst gate keeps most named cooldowns off adds, but not Cold Blood and
  Feral Spirit. Both are 3 min, cast 10-60 s into the winter, and the first grab comes
  86-93 s after its start (12 pulls), 23.8-26.7 s after the Quake cast.

**Built:**

- *423 a, the stun:* `AssignStunKeeper` (`LichKingControl.cpp`) keeps one melee bot's single
  target stun, tank or DPS but not his tank: the keeper so far, the Shambling's victim, the
  nearest. Nobody walks for it, and with the first dead or its stun down the next ready one
  keeps his. In phase one, the winters and 14 s from a Quake cast a Shockwave that will catch
  anyone but its victim calls it plus a second stunner in reach, from a row above the Quake and
  trap walks (`lk.stunkeep`, `lk.stun`); later the stuns are the Val'kyrs'.
- *When both are due the Shockwave wins.* The kept stun goes on an Enrage or Frenzy only if
  no hunter and no other stunner takes it and nobody crosses that Shambling's front in the
  next 5 s. Everyone else's stuns still go on the 1 s Enrage cast as before.
- *423 b, the hold:* a multiplier (`icc lich king wave hold`), first winter only, him above
  41%: a ready damage cooldown or on-use trinket of 2-3 min that would still be down at the
  first grab waits for it. One back in time, longer ones, defensives and heals go as today.
  From phase two on 416's rule decides, so the hold ends as a Val'kyr carries.
- *Reader:* two lines in `--aims` and `--window`, `423 stuns` and `423 cooldowns` in
  `--guide`, all but the vetoes and `lk.stunkeep` readable on older builds.

**Next window must show** (30 pulls a size, `--window`):

| Line | `9bf26f496` 25h; 25n | Aim |
|---|---|---|
| Shockwaves into the raid on a move, stopped | 0 of 4; 1 of 6 | 3 in 4 |
| dead to them | 18; 10 | 4; 3 |
| Enrages left open | 5 of 301; 4 of 319 | no more |
| 2-3 min cooldowns cast in the first winter | 55; 59 | 3 or fewer |
| held ones cast on the first wave | none held | 75% |

**Back out:**

- *a:* over 1 Enrage in 30 left open, or the free tank dying to an enraged Shambling in 2
  pulls more than before (0; 1 lost in phase one): the kept stun answers every Enrage while
  no walk round the ring or to the edge is under way.
- *b:* first winter spirit deaths over 34 at 25h with the ranged no longer on spheres than
  before (else 28 yd goes first): Feral Spirit is free again.
- *b:* fewer than half the held ones cast on the wave: they join the `lk.burst` row.

**What would point to another cause:** a stun kept and called but the cast landing: the
keeper's global cooldown outlasts the 1.25 s cast (up to a third of the time, reasoned);
then it keeps that free too. No keeper in reach: melee DPS too far off, a question for the
user, since a detour was ruled out. The kept stun spent on a Shockwave that hit nobody: the
call's cone (70°, 22 yd; the spell's is 52°, 20) is wide, replayed on `9bf26f496` it calls 85
of 517, all 10 that hit past their victim among them; then narrow it.

**Navprobe:** no new coordinate. **Missed, not coded:** State's open failures. **Questions:**
none. **Shared code:** none changed.

## Round 45 (decision 424: the shared heals ahead, his priest, the Shockwave)

**Read:** `early/q-the-lich-king-3.md` (16 pulls at 25h) and `-1.md` (23 at 25n) of
`24171ceaa`, `--window`; `g-predict.PLAN.md` part 4, measured on the same pulls. Freezes
spoiled them, so they say what the heals do, never who dies.

**Stop rules:** waived, the scope is the decision's.

**Rounds 43 and 44: no verdict, still to judge** in the next window with this one:

| Line (r43, r44) | `9bf26f496` 25h; 25n | Aim |
|---|---|---|
| first waves freeing one, two | 13, 3 of 28; 30, 29 of 30 | 90%, half at 25h |
| first wave freed at 25n | 74 of 81 (with the window before 145 of 163) | 89% or more |
| over the edge a pull | 8.8; 5.4 | 5 or fewer at 25h |
| dealers on a Val'kyr on the same one | 68%; 70% | 90% |
| ranged, melee walking while one carries | 38, 39%; 41, 41% | 20%, no more |
| phase two pulls losing his tank with the raid up; the free one | 12, 5; 12, 0 | 5, 2; 5, 0 |
| cast heal under way at his hits there | 43%; 45% | 60% |
| killed by a leftover Shambling there | 24; 0 | 5; 0 |
| spheres burst | 40 of 224; 13 of 240 | 22 at 25h |
| Shockwaves into the raid on a move, stopped | 0 of 4; 1 of 6 | 3 in 4 |
| dead to them | 18; 10 | 4; 3 |
| Enrages left open | 5 of 301; 4 of 319 | no more |
| 2-3 min cooldowns in the first winter | 55; 59 | 3 or fewer |
| held ones cast on the first wave | none held | 75% |

Their back-outs (reasons in the history's rounds 43 and 44):

- *416:* under 89% of the first wave freed at 25n: the old split there. *Cooldowns in waves:*
  under 6 on a wave a pull at 25h: open from phase two's start.
- *Standing till 27 yd:* Infest deaths over 5.9 a pull at 25h, or `405 valkyr` missed in over
  12 and 18 pulls: follow from 20 yd. *Heal hold round a grab:* his tank dead inside
  those 11 s in 3 pulls: 2 s before.
- *414 a:* paladin mana at phase two's end under 20% on average, or Infest as above: heals
  ahead off there, saves and spikes stay.
- *28 yd:* leftover Shamblings into phase two in over 2 pulls of 28, or first winter spirit
  deaths over 34 at 25h: 23 yd.
- *423 a:* over 1 Enrage in 30 open, or the free tank dying to an enraged Shambling in 2
  pulls more (0; 1): the kept stun answers every Enrage while no walk is under way.
- *423 b:* spirit deaths over 34 at 25h once 28 yd is out: Feral Spirit is free. Under half
  the held ones cast on the wave: they join `lk.burst`.

**What was wrong** (25h; 25n):

- Two healers for one hit: 10.4; 9.3% of the landed heals ahead within 0.7 s of another's.
- A later cast taken for the heal ahead, by spell id: 33 of 1,591; 111 of 2,684, 3; 11 let go.
- Casts broken for a spike: 67 in 16 pulls, 6 of their targets dead within 4 s; 35 and none.
- Shockwave was not in the forecast: 30; 35% of its big hits on a tank met a cast heal,
  of all big hits 59; 53%.
- The discipline priest, second in the tank healers' rank, did 38; 33% of the heals ahead and
  19.7; 19.2 shields a minute (25.8; 21.6 on `0a1cfda74`, before there were any).

**Built.** Shared: one healer a hit, the cast followed and not its spell, no spike breaking a
dying member's heal (here `IsDying`, low if Infested), Beacon of Light copies only where they
land. His own:

- *Shockwave* (`AddShockwaves`, `LichKingPredict.cpp`): every one being cast, for its victim
  and any tank in its cone. One a stun will stop (r44) counts until its cast ends. 85 of 184
  hit nobody at 25h, so about half of what it adds never lands.
- *The priest* (`AssignAhead`, `LichKingHealers.cpp`): `lk.healsahead` names as many healers
  as heal the tanks, discipline priests last. `lk.healer`, the stones and the taker's heals
  are as before, so he still heals and shields the tanks and answers spikes.

**Replayed** (the freed healers do nothing in it): pairs 10.4 to 4.2; 9.3 to 3.7%, the ones
left tanks under the floor even with the first heal; heals ahead landed 988 to 814; 1,826 to
1,533; big hits with a direct heal 59.1 to 57.0; 53.3 to 52.3%. The rule against breaking a dying
member's heal spares every one of the dead.

**Next window must show** (30 pulls a size, `--window`, the lines after `--aims`):

| Line | `24171ceaa` 25h; 25n | Aim | Out |
|---|---|---|---|
| heals ahead within 0.7 s of another's | 10.4; 9.3% | under 4% | |
| big hits with a cast heal under way | 59; 53% | no fewer | under 55; 49% |
| heals followed onto a later cast | 33; 111 | none | |
| broken for a spike on a target under 25% | 4; 1 | none | |
| Shockwave's big hits with a cast heal under way | 30; 35% | 50% | 30; 35% or less |
| shields a minute alive | 19.8; 19.2 | 24 at 25h | under 21 |

- **Then the comparison** at 25h: the same build with `Playerbots.RaidPredictiveHealing` off,
  30 pulls, the same number of raids; the reader splits a window by it. Off, the saves see the
  whole shortfall and go sooner, so read `413 saves` and his tank's deaths together.
- **Way out:** big hits under the line: one healer a hit (`363a6dacc`). Shockwave no better:
  delete `AddShockwaves` and its call. Shields under 21 a minute: the heals ahead were not what
  held the priest up, so he goes back to his rank (`3730c93bf`). The same if Infest deaths rise at
  25h while his shields do too: the druid or shaman named instead is missed on the raid.
- **Pointing elsewhere:** a Shockwave met by a heal and the tank dead: the hit with a
  Shambling's swing beside it is the size of the tank, a save's job.

**Navprobe:** no new coordinate. **Missed, not coded:** State's open failures. **Questions:**
none. **Shared code:** `RaidPredictiveHealing`, `healing.py`, the switch.

## Round 46 (decision 433: the walk into phase two, the free tank's spot)

**Read:** the plan `plans/the-lich-king-r46-build.md`, the study's replays, `--window` over 90
pulls at 25H (`7a4835dc6`, half with the heals ahead off) and 60 at 25N (`9e5afc2f4`), and over the 28
and 30 valid ones of `9bf26f496`. All but 8 of the 150 had a freeze over 2 s.

**Rounds 43 to 45**, for what bots do; who dies waits for the next pulls:

| Line | Was 25h; 25n | Now | Verdict |
|---|---|---|---|
| r43 dealers on the same Val'kyr | 68; 70% | 96-97; 100% | works |
| r43 ranged, melee walking in a carry | 38, 39; 41, 41% | 27, 41; 29, 39% | aim 20%, better |
| r43 first wave freed | 17 of 67; 74 of 81 | 12 of 113; 126 of 153 | open, see below |
| r43 cast heal at his phase two hits | 43; 45% | 56; 51% (off 38%) | aim 60%, better |
| r44 Shockwaves into the raid stopped | 0 of 4; 1 of 6 | 48 of 76; 25 of 30 | 63; 83%, aim 3 in 4 |
| r44 Enrages open, 5 s clear of a gap | 5 of 301; 4 of 319 | 20 of 225; 9 of 342 | **out** at 25h |
| r44 2-3 min cooldowns in the winter | 55; 59 | 0; 0 | works |
| r44 held ones cast on the wave | - | 14 of 62; 54 of 110 | **out**, under half |
| r45 broken on a target under 25% | 4; 1 | 0; 1 | works |
| r45 cast heal at big hits | 59; 53% | 55; 51% | at the line, stays |
| r45 cast heal at Shockwave | 30; 35% | 56; 46% | works |
| r45 shields a minute | 19.8; 19.2 | 24.5; 20.3 | works |
| r45 heals within 0.7 s of another's | 10.4; 9.3% | 9.3; 9.4% | no effect, aim 4% |
| r45 followed onto a later cast | 33; 111 | 69; 157, none let go | not gone, harmless |

- Heals ahead on against off at 25h, 45 pulls each: his tank lost in phase one in 18; 25, the free
  one in 17; 28.
- 416's back-out (under 89% freed at 25n, now 82%) isn't taken: the raid arrives with 1.7 dead
  and not 0.3, half the held cooldowns came late, and her health drops 9.7%. Judge it next.
- Leftovers into phase two (21 of 52 pulls that got there at 25h, line 2 in 28) come with a 70% at
  3:29 and not 3:03, so the fourth Shambling is out in 44 of 59. 28 yd stays until pulls without freezes.

**Backed out, as r44 wrote it:**

- *The kept stun* answers every Enrage while no step (8 s), way out (12 s) or Quake (14 s) is on
  (`RaidWalks`, `LichKingControl.cpp`). Of 28 open ones at 25h with 21 or more up the keeper stood
  within 8 yd in 24, in 13 with its stun never used that pull.
- *Cold Blood and Feral Spirit* join the wave's row (`ClassCooldowns`). Cold Blood went on it for 18 of
  67 rogues alive and not carried, Feral Spirit for 46 of 60 shamans.

**Built**, the plan's order:

1. *Aside.* From the Quake's cast every spirit is the free tank's, those on his next tank too: by
   taunt, the second one 8 s later as the cooldown allows. It walks to (180, 38) at the cast, waits
   there until each has shrieked since the cast (read off the silence it leaves), 15.5 s at most, with a
   button, and then takes 324's place. A walking Shambling counts for it no longer as a reason to leave
   the spirits. With only a Shambling it goes there too, until phase two. Its taunt and button outrank the
   walk, which takes every tick (review). Melee leave its adds alone meanwhile.
2. *Straight in.* Everybody else stands 3 s and walks to its own phase two spot. Spheres come first
   for ranged; one within 25 yd stops a ranged dealer, within 12 yd melee and healers. Nitro only for a
   bot the ring would drop.
3. *Early taunt*, 2 s after a spirit is first seen, if somebody but its tank or a player tank leads its
   threat.
4. *Leash.* The free tank's spot lies within 5 yd of its place. Clamped there, a cone caught a camp
   member in 4.8; 5.3% of samples (2.7; 3.0% today); by the spot that catches fewest, 2.9; 3.2%.

**Replay of 1 and 2** (round 45's 15 pulls; `9bf26f496`'s 28): Soul Shriek hits 158 to 37; 168 to 19,
bursts 13 to 1; 38 to 4.

**Next pulls must show** (30 a size, no freezes, `--window`; before is `9bf26f496`'s valid pulls):

| Line | Was 25h; 25n | Aim | Out |
|---|---|---|---|
| deaths into phase two a pull | 4.8; 0.3 | under 3; no more | |
| Soul Shriek hits on non-tanks there | 4.2; 3.6 | under 3 | |
| pulls with an Ice Burst there | 23 of 28; 11 of 30 | 1 in 3 | |
| the free tank dead there | 4 of 28; 0 of 30 | none | over 1 in 5: 1 and 2 |
| raiders killed by a first swing | 17; 29 | under 5 | |
| early taunts lost | - | none | over 1 in 5: 3 |
| no healer in the free tank's reach | 0.9; 0.1 s | 0 | |
| phase one deaths to Shockwave | 2; 7 | no more | more: 4 |
| Enrages open | 5 of 301; 4 of 319 | no more | |
| held cooldowns cast on the wave | 14 of 62; 54 of 110 | 75% | |

**If it fails:** taunts lost with somebody on the list: the call to first sight took over 1 s, so taunt
later. Bursts up: melee and healers stop from 25 yd too. The free tank dead aside with two spirits: its
healers walked in at 3 s and left its reach.

**Places** (the platform is a gameobject, so by recorded pulls): `aside` (465.63, -2124.66, 840.86),
stood on in 25 pulls in phase two and 48 in phase one, all at 840.86; 28 to 40 yd out on that side the same.

**Questions:** none. **Shared code:** none.

## Round 47 (decision 433: phase two on one spot)

**Read:** the plan `plans/the-lich-king-r47-build.md`, the study's facts and `--window` over 54 pulls at
25H and 59 at 25N of `f31924e91`; every figure below is that build's, 25H; 25N.

**Rounds 43 to 46, settled:**

| Line | Now | Verdict |
|---|---|---|
| r46 deaths into phase two, Soul Shriek hits there | 1.1; 0.1, 1.0; 0.4 a pull | works (4.8; 0.3, 4.2; 3.6) |
| r46 the free tank dead there, no healer in its reach | 1; 0 pulls, 0.0 s | works |
| r46 raiders killed by a first swing | 14; 33 | aim 5, **missed** |
| r46 pulls with an Ice Burst there | 41 of 54; 17 of 59 | aim 1 in 3, **missed** at 25H |
| r44 held cooldowns on the wave | 106 of 116; 107 of 111 | works |
| r43 first wave freed | 65 of 126; 142 of 146 | works; 416's back-out not met |
| r43 cast heal at his phase two hits | 64; 56% | aim 60% |
| r43 walking in a carry, melee, ranged | 40, 29; 41, 32% | aim 20%, change 2 |
| r44 Shockwaves on a move stopped | 9 of 11; 10 of 11 | works |
| r45 heals within 0.7 s of another's | 10.3; 9.7% | no effect, harmless |

**Root causes of the two misses:**

- *First swing.* All 19 untaunted first-winter spirits that swung at a raider had their tank's taunt spent on a
  Drudge Ghoul 4.5 s before to 1.8 s after. Early taunts lost (3; 23): the 3 s aura ends while the spirit
  walks in from 27 yd; 26 of 194 were lost with no hit behind them, 1 of 120 with one. Most untaunted ones (47 of
  59; about 109 of 121) needed none: a tank led the list already.
- *Ice Burst.* 53 bursts at 25H. Ranged stopped for a sphere only within 40 yd of C, so they walked 54 to 40 yd with one
  in reach; melee and healers, stopping at 12 yd, ended at 4-9.

**Built:**

1. *Camp* (`LichKingStack.cpp`). For all of phase two at (250, 10), nodes 1 yd apart within 2 yd, him 5 yd north of it.
   A Val'kyr flies to the drop spot nearest the grab, and 4.8 yd round the camp all go to the one at 267. A puddle on it
   moves the set to (300, 12), then (150, 12). Reason to walk: once from the winter, then only for a puddle. No row for
   area spells: the classes' own rotations put 29-70% of their casts into three within 8 yd.
2. *Standing in a carry.* Ranged and healers keep the camp; only he, the tanks and melee go with her, him at most 34 yd
   from it. A ranged walks past 38 yd, to 10 yd inside its reach. Carried members get heals and shields. From 43%
   the edge place is the camp until 40%, through a carry too, or healers would walk 34 yd to (250, 10) in it.
3. *Defile.* The target runs 12 yd, towards C first; whoever is within 13 yd steps off. All spread only from a player or a
   stunned bot, ranged and healers round the camp in a carry. The timer model is gone.
4. *Siphoners* after him, but over 6 up or under 10%.
5. *First swing.* No tank taunts a ghoul in a winter. New `icc lich king spirit throw`: a tank's class throw at a
   spirit it holds, until in melee reach.
6. *Ice Burst.* From 44 yd of C on, everybody but a tank stops for a sphere within 25 yd: round 46's own fallback.

**Next pulls must show** (30 a size, `--window` and `--aims`):

| Change | Before 25H; 25N | Aim | Out |
|---|---|---|---|
| 1 full waves on one line | 15% of 201; 13% of 262 | 70% | |
| 1 freed a wave | 0.66; 2.29 | 1.3 at 25H | fewer than before |
| 1 over the edge a pull | 10.8; 3.3 | under 5; 1.5 | |
| 2 Infest deaths, casts 2, 4, 6 | 61, 11, 87 (3, 5: 16, 35); 6, 0, 1 | as few as 3 and 5 | |
| 2 tank deaths a minute of phase two | 0.11; 0.02 | no more | more |
| 3 yards walked a member at a Defile | 37; 40 | under 15 | |
| 3 others hit as it lands | 0.07; 0.11 | no more | over 1.0, or 2 wipes in 30 by a puddle in the camp |
| 3 puddle hits a Defile | 1.0; 1.3 | no more | |
| 4 damage a second on him in phase two | 48k; 76k | 60k at 25H | |
| 4 Infest deaths a minute, all, over 6 siphoners up | 2.99, 4.75; 0.12, - | fewer | more over 6 up |
| 5 raiders killed by a first swing | 14; 33 | under 5 | over 1 in 5 throws' spirits still lost |
| 6 pulls with an Ice Burst | 41 of 54; 17 of 59 | 1 in 3 | deaths into phase two over 3 a pull |

25H is judged by how far it gets, 25N by kills. The Val'kyrs keep their 1.3 health modifier until change 1 is read.

**If it fails:** grabbed on one spot and still two lines: the pile is wider than 4.8 yd, so try (250, 12), 5.3. A puddle in the
camp: the run goes to 16 yd. His tank dies in a carry: 34 yd down to 28.

**Places** for the floor check, map 631, z 840.86: camps (500.21, -2134.06), (509.63, -2135.05), (493.24, -2118.66);
him 5 yd at +x of each, (505.21, -2134.06), (514.63, -2135.05), (498.24, -2118.66), the holder 3 yd more. All lie within 20 yd
of C.

**Questions:** (1) Should (150, 12) be the first camp? Its grabs have 7.2 yd to spare against 4.8, the flight is as long.
Recommended only if under 70% of waves fly on one line. (2) Should the edge stand, 43% to 40%, move from (0, 34) to
(345, 34), 9 yd? At 0° the camp lies halfway between the drop spots at 343 and 15, so a wave grabbed there splits, and in
28 of 59 pulls at 25N one was. Recommended. **Shared code:** none.

## Round 48 (decision 433, 16 and 17, and heroic's Val'kyrs)

**Read:** the plan `plans/the-lich-king-r48-build.md`, the study's `kills-phase3.md`, `--window` and the reader's new
lines over 30 pulls a size of `b41aa01fd`, whose figures these are, 25H; 25N.

**Round 47, settled: all of it stays.**

| Line | Before | Now | Verdict |
|---|---|---|---|
| full waves on one line | 15; 13% | 77% of 153; 47% of 90 | aim 70, **missed at 25N** |
| freed a wave | 0.66; 2.29 | 0.64; 2.73 | aim 1.3, **missed at 25H** |
| over the edge a pull | 10.8; 3.3 | 16.3; 0.6 | aim 5, **missed at 25H** |
| yards a member at a Defile | 37; 40 | 17; 14 | aim 15 |
| others hit as it lands, puddle hits | 0.07; 0.11, 1.0; 1.3 | 0.07; 0.37, 0.9; 2.2 | under the back-out of 1.0 |
| damage a second on him, phase two | 48k; 76k | 73k; 109k | aim 60k, works |
| tank deaths a minute there | 0.11; 0.02 | 0.07; 0.01 | works |
| Infest deaths a minute, over 6 siphoners | 2.99; 0.12, 4.75 | 0.90; 0.40, 1.84 | works at 25H |
| raiders killed by a first swing | 14; 33 | 4 of 93; 10 of 173 | aim 5, **missed at 25N** |
| early taunts lost | 3; 23 | 5 of 70; 5 of 116 | works |
| pulls with an Ice Burst into phase two | 41 of 54; 17 of 59 | 10; 3 of 30 | works |

**Root causes:**

- *Second winter, 25N.* The plan names spirits (29) and his strip (22); the last Defile kills 150 of the 219. It lay 20-30° off
  his bearing at 32-40 yd, where the target had run sideways off the edge camp, on the north places in 7 of 27 winters: 21
  or more dead in 6. Everything else kills 69.
- *Spirits there.* 11 of the 29 with two thirds of the raid up, 13 by Soul Shriek; the rest in raids the puddle had
  broken. The tanks walked theirs in to 38 yd among everybody: from the second Quake to 40 s after it 75 shrieks hit 307
  and killed 46 in 22 pulls. First swings: spirits were dealt by count, to a tank 20-38 yd off with the other at 3-16,
  so the taunt ended on the way.
- *Vile Spirits.* The free tank soaked 9 of 80 waves, a damage dealer 68: 95 of 445 bursts on three or more, 219 dead.
- *Val'kyrs, 25H.* Not enough damage. She has 3.89M and lets go at 1.945M; the called one loses 165-190k a second with 15
  dealers on foot, about 96k with 10. The first goes at 11 s, a second needs 20-22 s, and the unfreed are over the edge at
  21.2. Freed a wave: 14 or more dealers alive 1.15 (71 waves), 10 to 13 0.43 (37), fewer 0 of 135 passengers; alive by
  wave 17.6, 16.9, 15.8, 14.6, 12.8, 11.0, 9.4. Area damage takes none from
  the called one; start and change cost 1-2 s each; three grabbed within 9 yd free 1.89, 9-13 yd 1.1. **With her 1.3 modifier 1.3 a wave is out of reach; expect 0.7-0.8.**

**Built:**

1. *Second winter's side* (`PickWinterSide`, `lk.winterdeg`). In its first second: the side with the fewest places and ways
   out fouled by a puddle, then the nearest to his bearing, 0 to 90 and 270 every 15°. All but north only where the floor
   reads at 46 yd over ±30°. Groups, gaps and radii turn with it; phase three starts on that half. From 43% a Defile's target runs
   toward C. Reason to walk: the winter's own walk out, no longer than before when north is clear.
2. *Free tank on the Vile Spirits* (`LichKingVile.cpp`). 20-25 yd ahead of the stack, into each woken spirit within 25 yd and
   under 8 yd up, a 12 s button from 10 yd on; the holder keeps him and its own button for that Soul Reaper; a
   tank healer each; priests shield everybody for 20 s from the cast. A player as the other tank has the same job. No
   living second tank: 6 yd nodes. Reason to walk: his
   bursts happen off the raid.
3. *Raging Spirits.* The free tank takes them aside at the second Quake too, 80° off the raid's way, at most 30 yd from
   phase three's stack, and holds a leftover beside him there. Spirits go to the nearest tank, each held one counting
   10 yd, a Shambling 40.
4. *Val'kyrs.* The camp at (240, 8), 2 yd on: 57 yd to the drop spot for 55.

**Next pulls must show** (30 a size, `--window`):

| Change | Before 25H; 25N | Aim | Out |
|---|---|---|---|
| 1 second winter deaths, a puddle's | 8.5; 8.1 a winter, 150 at 25N | none by one lying as it starts | over 8.5; 8.1 a winter |
| 1 his strip's | 0; 22 | under 11 | |
| 1 the sixth death after the second winter | 0; 18 of 30 | 24 at 25N | |
| 2 bursts on three or more | 95 of 445 | none | |
| 2 Spirit Burst deaths a pull, 25N | 7.3 | under 3 | |
| 2 free tank dead in a wave | 2 of 80 | - | over 1 in 4 |
| 2 his tank dead in a covered Soul Reaper | 1 of 9 | - | over 1 in 5 |
| 3 killed by a spirit there, 25N | 29 | under 10 in 27 | |
| 3 Soul Shriek deaths, 40 s from the second Quake | 46 in 22 | under 10 | |
| 3 killed by a first swing | 4; 10 | under 5 | |
| 4 freed a wave; over the edge a pull, 25H | 0.64; 16.3 | 0.75; 15 (plan: 1.3; 8) | fewer than 0.64 |

The plan's aim for the sixth death, half the pulls, was met already (18 of 30).

**If it fails:** `lk.winterdeg` always 0 with a puddle there: the broken floor does not read at 46 yd over ±30° on any other side, so
narrow the check to the five places. The free tank out of its healer's reach: 20 yd first.

**Places** for the floor check, map 631, z 840.86: camp (499.63, -2131.59), him (504.63, -2131.59). The second winter's, on the
**broken** platform (display 9257) at 46 yd, on the whole one at 54 and 57, every 5° over 0-120° and 240-360°: (549.63, -2124.66)
at 0°, (526.63, -2084.82) 60°, (503.63, -2078.66) 90°, (480.63, -2084.82) 120°, (526.63, -2164.50) 300°, (503.63, -2170.66) 270°,
(480.63, -2164.50) 240°. Aside at the second Quake (510.23, -2087.24), (510.23, -2162.08) north, else 80° off the side at 38 yd; in phase three 30 yd
from the stack, (506.69, -2121.82) and (506.69, -2127.50). The soak spot (503.63, -2119.66) with the stack in the west,
(503.63, -2129.66) in the east, up to 13 yd round it off a puddle.

**Questions:**

1. The Val'kyrs' 1.3 health modifier (433 left it to this test). With it 15 living dealers free one a wave, without it (2.99M)
   all three in 19-23 s. Recommended: take it off if 25H should get past phase two at this gear.
2. The first camp at (150, 8): 5.0 yd to spare for 4.6, 58 yd of flight, 11 yd from today's. Recommended only if 25N stays
   under 70% on one line.

The edge stand moved from 0° to 345° (440, answered after the round began): him (536.47, -2133.46), camp (531.64, -2132.17), floor checked.

**Shared code:** none.

## Round 49 (phase three: the Harvest Soul, and 433's pick 9)

**Read:** the plan `plans/the-lich-king-r49-tactics.md`; the 30 pulls at 25N of `360f5758b`, whose figures these are. The plan's
scripts were run again and agree with it, but for the two points under Reader.

**Round 48, settled: all of it stays.**

| 25N | Before | Now | Verdict |
|---|---|---|---|
| second winter deaths, a puddle's | 8.1 a winter, 150 | 2.9, 29 | works; the 29 are change 4's |
| his strip's | 22 | 4 | aim 11, works |
| sixth death after it | 18 of 30 | 24 | aim 24, works |
| bursts on three or more | 95 of 445 | 96 of 1032 | aim none, **missed** |
| Spirit Burst deaths a pull | 7.3 | 7.7 | aim 3, **missed** |
| free tank dead in a wave; his tank in a covered Soul Reaper | 2 of 80; 1 of 9 | 11 of 126; 7 of 63 | under the back-outs |
| killed by a spirit there; Soul Shriek after the Quake | 29; 46 in 22 pulls | 45, 32 of them in three broken raids; 29 in 28 | aim 10; 10, **missed** |
| killed by a first swing | 10 | 17 of 180 | aim 5, **missed** |

25H: freed a wave 0.74 (0.64, aim 0.75), over the edge 15.7 (16.3, aim 15), just missed.

**Root causes:**

- *Lost Harvests.* 27 of 44 with 18 or more alive are lost, 12 in the drain and 15 of 32 inside. Harvested Soul then triples his
  swings for 15 s (a median 27k to 77k before mitigation): 15.8 deaths a minute, 2.0 otherwise. A tank dies within 20 s in 21 of
  the 27; with 15 or more alive 67 tank deaths followed 34 lost ones within 16 s, 32 of them with no save running.
- *Inside.* Soul Rip deals 180k to Terenas unless stopped. A damage dealer that stopped it came back in 11 of 13, else in 8 of 21.
  Arms warriors arrived in Battle Stance, where Pummel fails; nobody used a stun; a bot in the middle of a cast doesn't run its own
  tick, so it stopped late or never. All five healers that got in died: they healed Terenas to 80% and stood idle, so his damage
  stayed low and the warden outlived the 60 s.
- *The drain.* Six ticks of 11.6k on 27k health, and no code knew the victim. Survivors got 51k from four healers, the dead 13k
  from two.
- *Second winter.* 222 and 224 turned to 270° after the first pick, as the ways were measured from him, not the raid, and the pick
  was made anew each tick for a second: 32 dead in one puddle.

**Built:**

1. *Inside the sword* (`LichKingFrostmourne.cpp`, `lk.harvest`). Berserker Stance on arrival, for a warrior with Pummel. No kick
   ready: a stun, or Bash through bear form. The raid outside breaks the cast of a bot inside that has a stop as the Rip
   starts. Healers dispel first (shaman: Wind Shear, druid: Bash), heal themselves under 50%, bring Terenas to 98%, then hit the
   warden until he is under 80%. Reason to walk: a druid healer goes once to melee range of the warden, about 15 yd, for Bash.
2. *The drain* (`lk.drainheal`, `lk.drainsave`). Priests shield non-tanks 8 s ahead on normal too, by its 75 s timer. Two raid
   healers (one at 10) heal the victim alone, even at full health; a priest among them casts none of a Vile Spirits wave's shields
   meanwhile, as the second Harvest starts 9 s into one and priests cast 4.6 shields a drain there. Hand of Sacrifice, else Pain
   Suppression, on it when two or more outside cooldowns are ready.
3. *His tank after a lost one, and with Soul Reaper's haste* (pick 9; `lk.defensive` `strong N`). While he strikes harder his
   tank presses its strongest cut at once, and one outside cooldown follows when no cut of its own runs or is ready.
4. *Second winter's side.* Ways and bearing are measured from the raid's middle, and the first pick is left only for one with
   fewer fouls.

Heroic: only 3 and 4 act; it has no warden and singles nobody out. 10 normal is the same as 25.

**Reader.** His outro is a kill now (`pull_outcome`), and its deaths don't count: 233 reached 10% at 14:30 with 13 alive and was booked
as a wipe. Val'kyr drops: the window report's 32 falls were right, 23 of them in A; the reader missed passengers of a
Val'kyr killed past the edge. It counts drops now, 33 with one that lived, so older "over the edge" figures don't compare.
The plan's healers, 0 of 8 back, are 0 of 5: three priests died in the drain and entered as a Spirit of Redemption.
`--frostmourne` and `--aims` tell each Harvest, `--aims` the second winter's first 12 s.

**Next pulls must show** (30 at 25N, `--window`):

| Change | Before | Aim | Out |
|---|---|---|---|
| 1 back of those who entered, 18 or more alive | 17 of 32 | 3 in 4 | half or less over 20 |
| 2 dead in the drain, 18 or more alive | 12 of 44 | under 1 in 10 | 1 in 4 |
| 3 a tank dead within 20 s of a lost one | 21 of 27 | under half | 3 in 4 |
| 2, 3 his tank dead in a covered Soul Reaper (`--vile`) | 7 of 63 | - | over 1 in 5 |
| 4 dead in the second winter's first 12 s | 36 in 29 | under 5 | five by one puddle on the way |
| pulls at 10% | 1 of 30 | 3 to 8 (a guess) | |

**If it fails:** healers still at the 60 s limit: read `lk.harvest` `nuke` against `heal`; no source gives a healer's damage inside.
Demonology warlocks have no known stop. No save left for a Soul Reaper: the drain's cooldown goes first.

**Places:** none new. The druid's is beside the warden, map 631, z 1049.95.

**Questions:**

1. May the test harness wait during his outro? It calls a wipe once all are dead for 15 s
   (`mod-dungeon-clear/src/TestRun/DcTestRunVerdict.h:61`), his script raises them after about 2:40. Recommended: yes. Until then
   the reader calls the kill.
2. A video of a healer inside the sword on normal would settle the healers' damage there.

**For `raid-positions`:** standing looser under the Vile Spirits (the plan's 5): a burst hits up to 13 on the 4 yd stack, but
today's 6 yd layout reaches the soaker's place.

**Shared code:** none for the bots; `tools/raidtest/pulls.py` leaves out a death the boss reader names None.

**Rejected ideas taken out of State in round 50:**

- Taunting 2.5 s before the emerge (r2): the 3 s aura fades first.
- Dragging him out at 70% (r10): the walk back cost more.
- Trap squares (229, 308, 371; r23-r35): melee crossed traps (386).
- The free tank picking up every ghoul wave with a DPS death knight alive (372, r35): the plague sat on ghouls.
- Guards alone on the spheres (to r40): under one bot on each.
- Melee on one Val'kyr, ranged on the next (VG, to r42): 33 of 142 freed in the first
  wave at 25h (416).
- An external and a button on every Soul Reaper in phase two (174, 190, to r42): spent on
  hits that could not kill (414).
- The Quake hold at 38 yd in the first winter (to r45): the spirits came in through the raid (433).
- The stun kept between walks too (r44): 1 Enrage in 11 open at 25h.
- Only ranged stopping for a sphere on the walk in, melee and healers from 12 yd (r46): 53 bursts at 25h.
- Spirits dealt to the tank holding fewest (to r47): it stood 20-38 yd off, the other 3-16.
- The camp at C behind him (to r46): 15; 13% of full waves flew on one line, 0.66; 2.29 freed (433).
- The spread 3 s before each Defile, ranged and healers walking after a carrier, siphoners first (to r46): 433.
- The floor rescue (`lk.floorsnap`, to r38): it hid our own walks through the floor (405).

## Round 50 (phase three: the Vile Spirits, and a second stop in the sword)

**Read:** the plan `plans/the-lich-king-r50-tactics.md`; the 30 pulls at 25N of `e548a2feb`, 1 kill, whose figures these are. The
plan's scripts were run again and agree with it, but for the two points under Reader.

**Round 49, settled** (18 or more alive):

| 25N | Before | Now (A, B, C) | Verdict |
|---|---|---|---|
| 1 back from his sword | 17 of 32 | 26 of 37 (3 of 8, 13 of 17, 10 of 12) | works for damage dealers, 25 of 27; healers 1 of 10, **missed** |
| 2 dead in the drain | 12 of 44 | 5 of 42 (1 of 9, 1 of 18, 3 of 15) | aim 1 in 10, just missed; stays |
| 3 a tank dead within 20 s of a lost one | 21 of 27 | 14 of 16 (6 of 6, 4 of 5, 4 of 5) | over its back-out of 3 in 4: out |
| 2, 3 his tank dead in a covered Soul Reaper | 7 of 63 | 7 of 66 | under the back-out |
| 4 dead in the second winter's first 12 s | 36 in 29 | 3 in 30 | aim 5, works |
| pulls at 10% | 1 | 1 (C) | aim 3 to 8, **missed** |

**Root causes:**

- *A wave closed before it was born.* `UpdateVileWave` ended a wave 2.0 s after its cast when it saw no spirit, and the first one
  comes 1.3 to 2.9 s after it. Then nobody soaks and the raid stands tight: 9 of 80 waves with both tanks alive (A 5, C 4; the
  reader counts who lives 5 s in, 8 of 79), 12.6 deaths each, against 1.5 in a kept one.
- *Crossing into the last wave.* Raid and soaker changed sides at the cast, while old spirits still flew in 56 of 75 waves. In kept
  waves a burst before the next cast hits 0.58 of the raid and lands on a tank in 76%, after it 1.95 and 40%.
- *One stop in the sword.* Two death knights cast Mind Freeze, the Rip ran on, and nothing else was tried; one of three shadow
  priests had no stop.

**Built:**

1. *A wave ends no sooner than 5 s after its cast* (`Jobs/LichKingVile.cpp`).
2. *The raid crosses once the old spirits are gone.* Side, soaker and stands stay while a woken spirit lives, at most 4 s after
   the cast, less once a puddle reaches his tank's place or one of the raid's. The new spirits sleep until 16.5 s, crossing takes 8 to 9 s.
   The shields still count from the cast. Nobody walks more; the walk only starts later.
3. *No strong save after a lost Harvest.* The one in Soul Reaper's haste stays (433's pick 9).
4. *A second stop in the sword:* Strangulate for a death knight, Silence, then Dispel Magic, for a shadow priest. All land: the Rip is
   a magic channel that a silence stops, and Dispel Magic is allowed in Shadowform (spell data).

One code path for all sizes; 1 and 2 act on heroic too, 4 only on normal, as heroic has no warden.

**Reader.** `--vile`, `--aims` and `--window` have a line for 1 and 2. Two of the plan's figures were wrong:

- It counts 55 deaths after the next cast; they are 48 members, as a member in two bursts at once was counted twice.
- "The button was pressed in 4, and a tank died each time": the strong save came in 3, and in one of them (631_17, 23 alive) the
  tank that pressed it lived; the fourth cut is a Survival Instincts in the one pull without a dead tank (631_25). So cuts may help
  there. It goes by its back-out all the same: in the other 11 no cut came, most of them spent before.

**Next pulls must show** (30 at 25N, `--window`; 18 or more alive):

| Change | Before | Aim | Out |
|---|---|---|---|
| 1 waves without a soaker 5 s in, two tanks alive | 8 of 79 (A 4, C 4) | 0 | |
| 1, 2 Spirit Burst deaths a pull | 12.1 | under 8.5 | not under 11 with the line above at 0 |
| 2 raid hit a burst after the next cast | 1.95 (A 1.56, B 2.58, C 1.42) | under 1.0 | no fall over 40 waves |
| 2 killed there | 48 in 57 waves | under 26 | |
| 2 a quarter of the raid still crossing as the spirits wake | 5 of 79 | no more | over 1 in 10 |
| 3 his tank dead in a covered Soul Reaper | 7 of 66 | - | over 1 in 5 |
| 4 death knights and shadow priests back | 0 of 2, 2 of 3 | 3 in 4 | under half after 8 |
| pulls at 10% | 1 of 30 | 3 to 5 (a guess) | |

A gains nothing from 2 in the replay (25 raid hits to 23; B 117 to 63, C 78 to 32); it gains from 1.

**If it fails:** the raid parked by C as the spirits wake: a puddle on the new side slides the stack there, most of
today's 5 of 79 waves.

**Places:** none new.

**Next:** the free tank taunting spirits that pass him (the plan's 5), once 2 is judged and question 1 is answered. Then
`raid-positions` with the looser stand: loose without a soaker 1.36 raid hits a burst, tight behind him 2.43. Of the approved picks 13
and 15 for the margin at 25N, 8 and 11 for 25H.

**Questions:**

1. May the free tank taunt Vile Spirits? Decision 94 holds back Army of the Dead, stuns and knockbacks on them until pulls meet
   them, which they now do. Recommended: yes.
2. A video of a healer, best a holy paladin, winning inside the sword on normal: healers came back 1 of 10 times.
3. Pick 12 (looser threat rules) is in decision 433, but "the 90% threat brake stays" is in the answers above. Which holds? The brake
   costs all 18 dealers together 209 s a pull in A, 387 s in C. Recommended: pick 12 as approved, in a round of its own.

**Shared code:** none.

**Rejected ideas taken out of State in round 51:**

- A cure slack past jump reach (r27): the core's player reach is exactly 10 yd 3D.
- An immune damage dealer 10 yd ahead for the Vile Spirits (to r47): 95 of 445 bursts on three or more (433).
- The second winter always north (to r47): 433.
- The second winter's side only kept as first picked (replayed, r49): its way out fouled in one more pull.
- The free tank's spot clamped to 5 yd (replayed, r46): the cone on a camp member twice as often.
- A threat brake alone against spirit flips (r5): spells in flight, procs and DoTs carry a braked DPS past it.

## Round 51 (the drain's healers, a Val'kyr wave at 41%, the Defile's target)

**Read:** the 30 pulls at 25N of `be4cc1a46`, 5 kills (A 3, B 2, C 0), whose figures these are.

**Round 50, settled** (18 or more alive):

| 25N | Before | Now (A, B, C) | Verdict |
|---|---|---|---|
| 1 waves without a soaker | 8 of 79 | 0 of 149 | works |
| 1, 2 Spirit Burst deaths a pull | 12.1 | 7.6 (4.0, 8.6, 9.9) | aim 8.5, works |
| 2 raid hit a burst after the next cast | 1.95 | 1.17 (0.88, 1.36, 1.26) | aim 1.0, **missed**; fell, stays |
| 2 killed there | 48 in 57 waves | 47 in 133 | aim 26 **missed**, the rate more than halved |
| 2 a quarter still crossing as the spirits wake | 5 of 79 | 19 of 149 | over its back-out, stays: below |
| 3 his tank dead in a covered Soul Reaper | 7 of 66 | 7 of 114 | stays |
| 4 death knights and shadow priests back | 2 of 5 | 13 of 13 | works |
| pulls at 10% | 1 | 5 | aim 3 to 5, met |

The 19 late waves cost nothing themselves: 7.37 members hit against 7.39, 1.05 deaths against 1.15. In 17 of them the raid stood on
the centre line, which the reader splits by sign. The cost of crossing later was the Harvest Soul's, below.

**Root causes:**

- *What starts the 25 wipes:* a tank dead within 20 s of a lost Harvest Soul 10, his tank dead with no such cause 7, a tank in a
  Spirit Burst 3, a Defile on the camp 2, Soul Shriek 2, Soul Reaper 1. Kills lose 2 of 22 Harvests, wipes 16 of 49.
- *The drain's healers walked off.* Every second Harvest lands 7 to 9 s after a Vile Spirits cast, now in the middle of the crossing.
  On those, with the sides changed 3.5 s or more after the cast 6 of 9 victims died in the drain, sooner 2 of 21; on `e548a2feb`
  0 of 11. Their healers stood 3 to 14 yd off, walked 25 to 45 yd and cast nothing. All drains: 10 of 71 dead, 7 of 18 where the
  healers walked 10 yd or more, 3 of the other 53.
- *The push let go of carried players.* At 41% the damage left the Val'kyrs: of 15 passengers carried by then 13 died, of
  18 grabbed later none, as the winter's cast 5 to 6 s on despawns the Val'kyrs over the ice.
- *A Defile's target finished its cast.* 51 of 323 were caught casting and set off a median 737 ms late (up to 2181), the rest 111. All
  6 Defiles that hit five or more others were theirs, both of C's phase two wipes among them.
- *C* lacks no class or duty the others have; 0 of 10 is within chance at 5 of 30.

**Built** (all sizes; 1 and 2 act only on normal, as only its Harvest Soul has a drain to heal, 3 and 4 on both):

1. *The raid crosses at the cast when a Harvest Soul is due within 12 s* (`Jobs/LichKingVile.cpp`), round 50's wait kept elsewhere
   and on heroic, where Harvest Souls puts the flying spirits to sleep.
2. *The drain's two healers stand while the victim lives* (`Jobs/LichKingWalks.cpp`), as phase two's already do for a tank. Less
   walking; they follow once it is over, and a puddle still moves them.
3. *A Val'kyr wave carrying at 41% is finished before the push* (`Jobs/LichKingValkyrs.cpp`); a later one is ignored as before.
4. *A Defile's target breaks its cast* (`Jobs/LichKingDefile.cpp`), so it walks at once.

**Reader:** `--ahead`, `--aims` and `--window` have lines for the walked drains, the Defile's first step and the heals under way in phase
three; `--guide` counts passengers carried at 41% that died, where it had judged the drop itself.

**Next pulls must show** (30 at 25N, `--window`; 18 or more alive):

| Change | Before | Aim | Out |
|---|---|---|---|
| 1, 2 dead in the drain | 10 of 71 | 4 | over 1 in 10 after 40 |
| 2 drains whose healers walked 10 yd | 18 of 71 | 3 | |
| 1 raid hit a burst after the next cast | 1.17 | no more | over 1.6, or over 9 Spirit Burst deaths a pull: 1 out, 2 stays |
| 1, 2 lost Harvests | 18 of 71 | 10 | |
| 3 dead of those carried at 41% | 13 of 33 | 3 | no fall, or 41% to the winter over a median 20 s |
| 4 a target caught casting sets off after | 737 ms | 300 | no fall |
| 4 Defiles hitting five or more others | 6 | 0 | |
| pulls at 10% | 5 of 30 | 8 (a guess) | |

**Not fixed:** Soul Shriek, 55 dead in 13 pulls, whose causes are in the boss doc's Known gaps; three drains without a healer in reach
(two with the healers 37 to 87 yd off).

**Places:** none new.

**Questions:**

1. May healers cast ahead on his tank in phase three too, as 413 has it for phases one and two? A cast heal is under way at 27% of his
   hits of 25k or more there (kills 30, wipes 25), against 59%, and with the raid up his tank died 36 times in 17 of 28 pulls.
   Recommended: yes, it is now the largest cause nothing answers.
2. Still open: the free tank taunting Vile Spirits (decision 94), and a video of a healer inside the sword.

**Next:** question 1; 433's pick 12 in a round of its own, as it changes 402's threat stop.

**Shared code:** none.

**Rejected idea taken out of State in round 52:** freeing the called Val'kyr faster by stopping area spells (measured, r48): their casters do
no less to her.

## Round 52 (phase three: heals ahead of the hits, the free tank's taunt)

**Read:** the 30 pulls at 25N of `be4cc1a46` again, for the baseline. Built from `plans/the-lich-king-r52-build.md` (decision 443 b, d).

**Round 51: not judged,** no pulls yet and nothing of it changed. Its table of what must move closes `history/the-lich-king.md`; the pulls
of round 51 alone are what to judge both rounds against.

**Root causes** (18 or more alive):

- *Nobody healed ahead.* The rule stopped at phase two. At his hits of 25k or more a cast heal was under way at 38% of 261 with a tank
  healer standing in reach, at 5% of the others, so a third of the hits are out of reach while healers may not be held.
- *Spirits flew past the free tank.* In 8 pulls 126 of 150 bursts on him were spirits chasing a raid member through his place, 12 were
  chasing him; he never taunted one.

**Built** (all sizes and difficulties; each comes out alone):

1. *Heals ahead and spike answers in phase three* (`Jobs/LichKingPredict.cpp`). What follows the phase:
   - Raging Spirits and Soul Reaper's haste count in every phase, and the Spirit Bursts due on a tank are forecast, as the soaker's own
     hits are those (median 11.7k, up to 20.2k).
   - The predicted saves stay with phases one and two: externals and tank buttons are kept for Soul Reaper.
   - The Harvest Soul's victim and its two healers never heal ahead; the shields before a landing rank above it.
   - No healer is held. With a crossing or puddle walk due it gives instants only; casting ahead where a puddle reaches, it breaks off.
     The walk is looked at again as a heal ahead is cast: it does not update during a cast, so a second heal could follow before the crossing.
2. *The free tank taunts the woken spirit nearest the stack that chases somebody else* (`Jobs/LichKingVile.cpp`), within 30 yd, 10 yd or
   more off the stack, after any Raging Spirit. He neither attacks nor follows it. Its row had to go above his soak walk, which takes every
   tick while it runs.

Out alone: 1 with phase three taken from `PredictsHits`; 2 with the `icc lich king vile taunt` row and the `vile` election.

Neither adds a walk.

**Reader:** `--ahead` and `--window` split the heals under way in phase three by a healer standing in reach, list its spike answers and
count healers caught casting ahead (dead to a Defile or Spirit Burst within 4 s); `--vile`, `--aims` and `--window` show bursts on a tank
before the next cast, the taunts and the free tank's deaths by bursts.

**Next pulls must show** (30 at 25N, `--window`; 18 or more alive):

| Change | Before (A, B, C) | Aim | Out |
|---|---|---|---|
| 1 cast heal under way at his hits of 25k or more, phase three | 27% of 394 (24, 31, 23) | 50% | under 35% |
| 1 his tank dead there with the raid up | 36 in 17 of 28 pulls (11, 18, 7) | 15 | no fall |
| 1 healers caught casting ahead | 0 | 0 | 3 or more in 30 pulls |
| 2 bursts on a tank before the next cast | 75% of 989 (87, 68, 71) | 85% | |
| 2 free tank dead by a burst | 9 of 133 waves (2, 3, 4) | no more | over 1 in 8 waves |
| 1, 2 Spirit Burst deaths a pull | 7.6 (4.0, 8.6, 9.9) | under 6 | over 9 |
| pulls at 10% | 5 of 30 | 10 (a guess) | |

The plan's figures for 2 (76%, 4 of 57 waves) are `e548a2feb`'s, not this build's; the table has the right ones. He starts at 1 in 15 waves,
so the back-out is under twice that.

**If it fails:** 1 at 35 to 50% with healers standing at under 60% of the hits: the walks are the limit, not the rule. 2 near its back-out:
no taunt while he is under 40%, first.

**Places:** none new.

**Next:** judge 51 and 52 apart by the pulls of 51 alone; 433's pick 12 in a round of its own, as it changes 402's threat stop.

**Questions:** none new; the open ones are in State.

**Shared code:** none.

**Taken out of State in round 53:** the last Defile before 40% lands 0.1-13 s before the second winter, 20-30° off his bearing at 22-40 yd
with the target running sideways, and lies there for all of the walk out; Infest's ticks kill cloth in about 5 s unless healed past
90%; a minute into phase three a kill has 0 dead, a wipe 3, and all five kills entered it with one Raging Spirit, 6 of 23 wipes with two.

## Round 53 (25h: the raid whole at the first Val'kyrs, and more of them let go in time)

**Read:** the 30 pulls at 25h of `94dc0dac7` (round 50), 10 a design. Built from `plans/the-lich-king-r53-tactics.md` (decision 445).

**Rounds 51 and 52: not judged,** no pulls yet; nothing of them changed.

**Root causes:**

- *Nobody shoots a Val'kyr before the grab.* `UpdateValkyrs` called one only once somebody was carried. She is there 2.9 s before that; no
  ranged aimed at her 1.5 s after she appeared, in 219 waves. She can be hurt then: 397 of 576 lost health before the grab, to
  splash, the first a median 0.5 s after she appeared. Why the script's not-attackable flag does not hold is not found.
- *Hammers of Justice went by internal id.* 29 of 79 carriers of the first wave had none in 9 s, 121 of 226 in waves 1 to 3 (the plan's 68 of
  138 are the waves of three with 16 dealers alive).
- *The free tank left a fresh Shambling for the old one.* 9 of 91 went to a raider within 16 s, eight of them with no hit of his before
  the 3 s taunt faded, as his pick went back to the lowest and his throw was spent; Raging Spirits 9 of 83.

**Built** (all sizes and difficulties; each comes out alone):

1. *Ranged shoot one from her appearance, phase two* (`early` in `Jobs/LichKingTargets.cpp`, `EarlyFor`): from where they stand,
   melee only one in reach, so it adds no walk. Damage cooldowns, stuns and his drag still wait for the carrier; not once he is at 41%.
2. *The free tank keeps a fresh Shambling until he has held it in melee for 3 s* (`IsFreshShambling`), above the lowest one unless that one is not
   firmly his. He throws at it, and his throws are held off anything else (`icc lich king throw hold`) from 6 s before a Shambling
   stands up or a spirit's taunt is due, and while one is unsettled. Icy Touch, Judgement and Avenger's Shield count as throws; Death
   Coil and the ghoul pickup's Death Grip do not. While a throw is kept he does not walk to a ghoul wave (Death Knights do).
3. *One Hammer of Justice a carrier before any other stun* (`ElectHammers`): one paladin each, 0.8 to 4 s after the grab, once her hover is over. Until then
   its paladin is kept and no other stun goes on her; past 4 s today's order returns. With too few hammers the ones not called come first.
   A player's hammer on her counts as hers.

Out alone: 1 with the `early` rule; 2 with `IsFreshShambling` in the pick and the throw hold; 3 with `ElectHammers`.

**Reader:** a let-go counts by the lowest health from the snapshot before it to 1.5 s after, at 50.5% or less: 216 of 576, 170 before. `--aims` and
`--window` print the rows below.

**Next pulls must show** (30 at 25h and 30 at 25n, `--window`):

| Change | Before | Aim | Out |
|---|---|---|---|
| 1 ranged aiming at a Val'kyr 1.5 s after a wave appears | 0% | 70% | |
| 1, 3 passengers alive after the first wave | 51 of 79 (65%) | 75% | 65% or less: 1 |
| 1, 3 let go within 50 yd, first wave | 53 of 79 | up | |
| 2 fresh Shamblings lost within 16 s | 9 of 91 | 2 | 9 or more |
| 2 any Shambling that left a tank for ranged (`pulled off a tank`) | 4 in 30 pulls | 4 | over 4 |
| 2 Raging Spirits lost within 16 s | 9 of 83 | 6 | |
| 2 deaths before the first wave | 25 in 12 pulls | 19 | |
| 3 first-wave carriers without a hammer in 9 s | 29 of 79 | 8 | |
| 3 time standing still, first wave, median | 5.1 s | 6 s | under 5.1 s |
| 1 25n: passengers alive, first wave and all | 72 of 72, 321 of 357 | no fewer | under 85% of all: 1 |
| 2 25n: Shamblings and Raging Spirits lost | 1 of 79, 14 of 90 | 1, 8 | |

Decision 445's own aims (8 deaths, 70 of 79 alive, 6.5% of her health a second after the first let-go) are out of reach of these three: the plan
expects 17 to 19 deaths and 59 to 64 alive, and found nothing that lifts the damage after the first let-go.

**If it fails:** 1 with ranged still at 0%: she is not attackable for them, look at `UNIT_FLAG_NON_ATTACKABLE` as she appears. 3 with hammers
dealt but no more standing: diminishing returns from another stun before the hammer.

**Places:** none new.

**Next:** Cheap Shot on the last Val'kyr, the plan's change 4, in a round of its own; 433's pick 12 likewise.

**Questions:** none new.

**Shared code:** none.

**Taken out of State in round 54:** guide misses of 30 pulls each on `b41aa01fd`, 25h; 25n: 12. Heals ahead: `413 ahead` 20; 25, `414 ahead` 5; 22. 13. `233a frenzy` 29 at 25h; `233c shriek` 11; 5; `valkyr drag` 0; 11, `edge casters` 3 of 24; 9 of 13, `push` 1 of 4; 8, `healer split` 2; 7. Rejected in round 51, measured: freeing every Val'kyr wave past 41%, as the 18 grabbed after it all lived without it.

## Round 54 (25n: fights won inside the sword, area stuns on every Val'kyr they reach)

**Read:** the 30 pulls at 25n of `aeb1f818d` (rounds 51 and 52 together), 10 a design, and the 30 of `748899009` (round 51 alone). Healthstones
work since the first (33% of the times under 35% health, 7 before), so part of the change is theirs. Round 53 has no pulls: not judged, kept.

**Verdict on rounds 51 and 52: both stay.**

| Figure (A, B, C) | Aim | Result | |
|---|---|---|---|
| r51 victims dead in the drain | under 1 in 10 | 7 of 78 (1, 2, 4), 6 of 40 on `748899009` | holds |
| r51 lost Harvests | 10 | 25 of 78 (7, 7, 11), 16 of 40 | missed: 18 of them inside |
| r51 a Defile's target caught casting sets off after | 300 ms | 311 ms (737) | holds |
| r51 members a late burst hits | under 1.6 | 1.13, 1.79 on `748899009` | noisy, stays |
| r52 cast heal under way at his big hits, phase three | 50%, out under 35% | 49% (58, 42, 46) | holds |
| r52 his tank dead there with the raid up | 15, out: no fall | 44 (7, 17, 20), 36 before | its out is met, see below |
| r52 bursts on a tank before the next cast | 85% | 80% | short |
| r52 Spirit Burst deaths a pull | under 6, out over 9 | 7.7 (6.4, 8.7, 8.0) | short |
| r52 free tank dead by a burst | out over 1 in 8 waves | 8 of 161 | holds |
| r52 healers caught casting ahead | out at 3 | 1 | holds |

33 of the 44 tank deaths come within 20 s of a lost Harvest, a median 8.6 s after it, while his swings are tripled: no heal answers those, so
the deaths don't show the heals ahead failing, and they stay.

**Root causes:**

- *Druids can't stop Soul Rip.* Back out of the sword: 2 of 8 feral and balance. Dire Bear Form can't be cast from cat or moonkin form (attribute
  0x10000), so the `bear` duty failed until something else took the form off. That was Innervate for a healer 400 yd away, whose
  prerequisite is caster form: two ferals changed form every 1.6 s for the whole fight. Balance druids stood out of Bash's reach.
- *Healers run into the 60 s.* 3 of 11 back, the priests at 57-59 s. They healed Terenas to 98% and again under 80%. A model
  fitted to 46 returns of damage dealers (off by 2.9 s) and the priests ends 2.5 s sooner for a priest, 1.7 s for a shaman, at 75 and 60%.
  Paladins did 0.96k a second: Judgement and Shield of Righteousness out of reach, Consecration and Holy Wrath not on the list.
- *Beast mastery hunters* spent Intimidation in the rotation, at 0 and 23 s inside.
- *Area stuns are dealt as if they hit one Val'kyr* (446), and the class rotations cast half of them: 10 of 18 Shadowfuries, 7 of 8 Shockwaves.
- *A's drops:* 29 of 233 with 17 or more damage dealers alive on both builds (B 10 of 243, C 12 of 210): on `aeb1f818d` 5 to 7 of 15
  in wave 5, grabbed 27-30 yd out up to 25 s before the second winter, about 6 in wave 4 after a Defile on the camp, 2 to 3 in wave 3. A deals
  her 173k a second, the others 201-205k, and brings the fewest hammers. No rule of A's own, so the stuns are the fix.

**446's replay** (411 recorded waves; r53's rules, then area stuns counted for all they reach; a radius of 5 or 12 yd changes nothing):

| Waves | Stands still, s a carrier | Let go inside 50 yd |
|---|---|---|
| 25n first | 4.6, then 5.6 | 114, 115 of 117 |
| 25n later | 3.6, then 5.1 | 351, 365 of 405 (A 120, 125; B 130, 134; C 101, 106) |
| 25h first | 5.0, then 5.8 | 22, 25 of 39 |
| 25h later | 4.2, then 5.4 | 19, 22 of 54 |

The analyst's "cannot tell, do not build yet" had no replay. This one holds them longer in both sizes, so it is built.

**Built** (all sizes and difficulties; each comes out alone):

1. *The sword* (`Jobs/LichKingFrostmourne.cpp`, normal's only): a cat's Maim, then out of its form and into bear for Bash; healers at 75 and
   60%, healing while no nuke is ready; three paladin nukes more, idle until question 1 is answered; Innervate and Intimidation held inside, `cat form` while a bear waits on Bash.
2. *Area stuns* (`ElectAreaStun`, `AreaStunCatch`): the doc's Duties. `wave stun hold` keeps the rotation's own for them, not at the push.

Out alone: 1 by its thresholds, `MaimReady` or the blocks; 2 with `ElectAreaStun` and `wave stun hold`.

**Reader:** `freed` on normal is 15% health or less, as only her death frees him there: 346 of 381, where 50.5% counted some carried to the drop. The way
back is split by class, the time standing by first and later waves.

**Next pulls must show** (30 at 25n, `--window`):

| Change | Before (`aeb1f818d`) | Aim | Out |
|---|---|---|---|
| 1 lost Harvests | 25 of 78 | 15 | no fall |
| 1 feral druids back (balance, 1 of 3, waits for question 1) | 1 of 5 | 3 in 4 | 1 in 4 or less |
| 1 healers back | 3 of 11 | half | under 1 in 4: the thresholds |
| 1 his tank dead in phase three, raid up | 44 | 25 | |
| 2 stands still, first wave; later, average | 4.1; 4.0 s | 5; 5 s | under 4 s later |
| 2 passengers alive | 335 of 381 (A 113 of 150) | 350 | under 85% |
| 2 25h: passengers alive, first wave | 51 of 79 | no fewer | fewer |

**Not built:** a shield first for a Vile Spirit's target. Only 34 of the 82 dead off the tanks were one, and it would save about 13 in 30 pulls.
7 of 78 still die in the drain, one cause each. Heroism missing in phase three is Exhaustion until 10:00, which costs little.

**Places:** none new. **Shared code:** none.

**Question 1:** may balance druids and holy paladins walk to 2.5 yd from the warden, as restoration druids do since r49? It is 16 yd, over
the 5 a lane may move a stand. Without it a balance druid has no stop for Soul Rip (1 of 3 back) and a paladin's Judgement, Shield of
Righteousness, Consecration and Holy Wrath don't reach. Recommended: yes; it is one condition in `WardenWalk`.

For the record: a restoration druid loses inside whatever the bots do, as the model ends its fight at 62-65 s with both
Rips stopped.

## Round 55 (phase one: each group steps for itself, and leaves for the first winter by itself)

**Result at 25h** (window 242, 30 pulls on `3a9b15526`): no kill, median wipe at 54.5% (46.5% in window 240). He falls faster, 70% at a
median 2:55 (3:00), but the Shamblings outlive phase one:

| Figure | Window 240 | Window 242 | Out |
|---|---|---|---|
| deaths in phase one | 9 | 23 | 13 |
| dead to a Shambling's Shockwave past its victim, phase one | 3 | 10 | 5 |
| third Shambling dead by the winter | 15 of 30 | 2 of 30 | |
| second Shambling dead by the winter | 27 of 30 | 20 of 30 | |
| leftover Shamblings in the winter; dead to them there | 24; 0 | 42; 27 | 23 pulls |
| pulls missing `386 front`; `386 two dead` | 9; 3 | 18; 11 | |
| dead before the first Val'kyr wave | 49 in 12 pulls | 66 in 12 | |

The plague jumped from one Shambling to the next 116 times (150) and to a raider 137. Read, not proven: the middle steps alone now, so
it ends up in the held Shamblings' fronts, and the plague finds a raider before the next Shambling. The steps are the user's (447), so
round 56 keeps them and fixes where the Shamblings face and stand; the way out (5) comes out if that is not enough.
25n: no ring step, 70% at 2:06 (2:15), 2 deaths in phase one (3): met.

**Read:** no new pulls. The replays run on the 30 pulls at 25h of `94dc0dac7` and the 30 at 25n of `aeb1f818d`, every design. Built from
`plans/the-lich-king-r55-positions.md` (decision 447); round 54 is built beside it and starts at phase two.

**Rounds before:** 53 has no pulls yet, nothing of it changed. 51 and 52, on `aeb1f818d` at 25n: both stay (State, Fixes in place).

**Root cause:** `TakeNewTrap` moved one row for all three groups. A trap within 10.5 yd of any place moved everyone a drawn stop on, 14 to
30 yd: 57 of 328 traps moved one group only, 143 of 312 in the replay. The end place at 240° had to be reached on his health too, so
25n, which has no traps, walked nine stops for nothing: 8.6 walks and 136 yd a raider.

**Built** (one code path, every size; nothing reads the difficulty):

1. *A step a group* (`Jobs/LichKingRound.cpp`): the fouled one takes the place with the fewest raider yards; the limits are in the boss doc.
   The healers' wait goes by his step, a trap is walked off for any group's.
2. *The inner place follows its Shamblings*, on steps and between them.
3. *The health walk, the end place and the warlocks' circle are gone.*
4. *The first winter's side* is the allowed one nearest him (`PickFirstSide`); groups, gaps and the walk aside hang off it.
5. *The way out* (`Jobs/LichKingWayOut.cpp`): a third of the camp goes when its run is due, a free tank with a leftover 11 to 14 s ahead
   with a healer, by a waypoint round the raid, given up once a trap lands within 6 yd of it. Its gap is the first winter's only.

Who walks and why: a group whose place a trap fouls, as the throw kills; the camp and the free tank to r 54 to 62, as the winter does.

**Where the build differs from the plan:**

- The first aside spot at side ± 80°, r 38, is up to 46 yd from the camp at (240, 8), whose healers reach 41.5: it is pulled to 36 yd from
  there, on the side of the free tank's gap.
- Between steps the inner place stays within 32 yd of the middle, not 36, so healers keep the free tank in reach; the replay gives the
  same figures.
- The free tank's way out with rule 2 in it sweeps 8.1 raider-seconds at 25h, not 5.0; straight across 21.

**Reader:** `--round` gives a step list a group, who set off ahead of 70% and the side; `386 steps` asks a step only of a fouled group,
`386 end` wants 90% of ranged and healers on the side as Remorseless Winter lands; `--aims` and `--window` have a line for the round.
Older traces show no step.

**Next pulls must show** (30 at 25h; `--window`, the page's walking tables):

| Figure | Before | Aim | Out |
|---|---|---|---|
| walks a raider, phase one | about 8 | 6 | 7.5 or more |
| yards of a ranged's stand walks | 147 | 95 | 125 or more |
| damage on him a second, phase one | 220k, 70% after 183 s | 225k, 179 s | under 220k |
| deaths in phase one; to Shockwave | 8; 2 | 8; 2 | 13; 5 |
| plagues that ended on no add | 9 of 167 | 9 | 16 |
| Remorseless Winter hits | 11 | 5 | 12 |
| pulls with a leftover Shambling | 17 | 17 | 23 |

If only the last two fail, 5 comes out and 1 to 4 stay. At 25n (before: 70% 135 s after the pull, 3 deaths by then): no ring step at all
and neither figure worse.

Half the walks is out of reach at 25h: about 7 of 11 traps fall on the middle. The replay cannot show trap hits, kills or damage, and
shows time in Shamblings' fronts far too low (1.7 against 15.4 raider-seconds recorded), so Shockwave is the risk to look at first.

**If it fails:** deaths to Shockwave up: `386 front`, and `--round` for steps of the middle toward the inner place. Remorseless Winter up:
how long ahead the camp left in `--aims`; its spare is 2 s.

**Places** (x, y at z 840.857; every pick asks the live floor, navprobe has not seen these):

| First winter's side | gaps, r 62 | aside, free tank at 12.75; at -12.75 |
|---|---|---|
| 30 | (549.16, -2082.57), (562.84, -2106.27) | (492.20, -2096.36); (528.01, -2153.74) |
| 45 | (536.71, -2072.22), (556.07, -2091.58) | (484.38, -2098.98); (532.78, -2145.62) |
| 60 | (522.02, -2065.45), (545.72, -2079.13) | (477.13, -2103.49); (535.22, -2137.03) |
| 75 | (506.06, -2062.71), (532.50, -2069.79) | (470.90, -2109.89); (535.50, -2128.49) |
| 90 | (489.95, -2064.19), (517.31, -2064.19) | (466.26, -2118.08); (533.85, -2120.41) |
| 105 | (474.76, -2069.79), (501.20, -2062.71) | (465.77, -2127.97); (530.53, -2113.11) |
| 120 | (461.54, -2079.13), (485.24, -2065.45) | (467.92, -2137.66); (525.77, -2106.83) |
| 240 | (485.24, -2183.87), (461.54, -2170.19) | (531.46, -2148.41); (469.15, -2112.43) |
| 255 | (501.20, -2186.61), (474.76, -2179.53) | (534.66, -2139.91); (465.77, -2121.35) |

**Questions:** none new.

**Shared code:** none.

## Round 56 (25h, phase one's end: the free tank's way out; the winter plague)

**Read:** window 242's 30 pulls at 25h and 30 at 25n on `3a9b15526`, against window 240's 30 at 25h on `f9419357b`.

**Round 55's verdict:** 25h breaks three outs: 23 dead in phase one (13), 10 to Shockwave past its victim (5), leftovers in 29 pulls
(23). By design, dead in phase one, window 240 to 242: A 4 to 2, B 1 to 16, C 4 to 5. The rest is met: no raider hit by Remorseless Winter
(7), 70% at 2:55 (3:00), 16.4 walks a raider by the analyst's count (24.6). 25n: met. Steps, side and the camp's way out stay (447); the free
tank's part is mended, not taken out:

- *Taken out whole*, as the analyst and round 55's outs had it, the tank leaves with the raid. Window 240 is no measure of that: its raid had walked
  to the end place, the tank at r 50, before 70%, and 447 struck that walk. Replayed on window 242's tracks, leaving on time and
  straight: 51 raider-seconds in fronts a pull, 25-35 when 2-8 s earlier.

**Root causes:**

1. *The free tank dies on its way out*, 4 of 30 (B 3), 5 to 11 s after setting off. `PickRoute` priced only raiders swept, so it led the
   Shamblings behind the raid, both tank healers 41-61 yd off in two, and one Enraged with no hunter within 35 yd: each killing blow was 85-95k,
   others 20-30k. 32 of the 48 Shambling kills in phase one and the winter follow these four, 13 two more tank deaths. The middle's step into the held
   fronts is not it: no phase one cast on the free tank had its place in the cone.
2. *The plague waits on the tank in the winter.* `PileBound` was phase one's only, so with its Shambling 3 yd off the cure came at the tick:
   22 of 32 stays lasted 2 s or more (14 of 19 in window 240). In one the 10-stack tick, 1.28M, killed it, and nine by the next Shockwave.
3. *Leftovers are dragged through the stack* (not fixed, question 1). The leftover spot turns with him toward the first carrier, so the
   free tank crosses the camp ahead of its spirit or Shambling: 11 casts, 88 hit, 26 dead over both windows, 21 of them to one Shockwave.
   Ten Soul Shrieks then hit 66; 39 from the camp spot hit 15.

**Built** (one code path, every size):

1. `Jobs/LichKingWayOut.cpp`: 15 yd of price for each 2 yd out of all healers' 38 yd, and of all hunters' 34; off at its way's length / 7
   before 70%, without the 3 s on top (it left a median 17.7 s ahead). Replayed, as built then to now: raider-seconds in fronts 17.7 to 10.7, no healer
   1.2 to 0 s, no hunter 8.4 to 2.4 s, way 78 to 66 yd.
2. `Jobs/LichKingPlague.cpp`: outside phase one a tank with a Shambling on it counts as at the pile, so the cure is phase one's.

Who walks and why: the free tank only, to be out before the winter lands.

**Reader:** `--aims` has a line for all three (`leftover_tank_row`), with a test.

**Next pulls must show** (30 at 25h; `--aims`, `--window`):

| Change | Figure | Before | Aim | Out |
|---|---|---|---|---|
| 1 | pulls with the free tank dead before phase two | 6 | 1 | 4 |
| 1 | dead in phase one; to Shockwave past its victim | 23; 10 | 9; 3 | 14; 6 |
| 1 | on its way out, no healer; no hunter in reach, s a pull | 2.0; 4.0 | 0.3; 2 | 1.5; 4 |
| 1 | raiders hit by Remorseless Winter | 0 | 0 | 8 |
| 2 | winter plagues on a tank beside its Shambling for 2 s or more | 22 of 32 | 2 | 10 |
| - | phase two's first 60 s, Soul Shriek and Shockwave hits past a tank | 59 | the same, for question 1 | |
| - | Shamblings alive at the first winter | 42 | 42, no gain expected | 48, a flag |
| - | 70%; walks a raider, phase one | 2:55; 16.4 | the same | 3:00; 18 |
| - | dead before the first Val'kyrs | 66 in 12 pulls | 25 | |

Out alone: 1 by `SendTank`, so the free tank goes at the winter; 2 by `PileBound`. 25n: 70% at 2:06 and 2 deaths in phase one no worse.

**Not fixed:** two one-off causes on the walk into phase two (Known gaps); the free tank under two Shamblings, one Frenzied, at 3:15 with
healers in reach; spirits turning through the middle group at the Quake's taunts, 1-2 dead in 5 of 60 pulls.

**Places:** none new. **Shared code:** none.

**Question 1:** may the free tank keep a leftover spirit or Shambling at the camp while he is dragged toward a Val'kyr? Decision 324 wants it
beside him for the stack's cleave, and he is dragged up to 34 yd away. Recommended: yes, for the 26 dead of cause 3; not replayed. It was
built in `6a60c4118` (`Jobs/LichKingStack.cpp`) and taken out in review. Leave the holder out if it is built: with a leftover on him he would
stand at the camp too, and the Lich King would not be dragged at all.

## Round 57 (25n, phase three: the fights inside the sword)

**Read:** window 242's 30 pulls at 25n on `3a9b15526` (A, B, C 10 each), every lost fight inside replayed. Round 56 has no pulls and is not judged.

**Verdict on r54 and r55 at 25n:** r54's druid stop holds, balance and feral 4 of 4 back; lost Harvests did not move, 24 of 75 against 25 of 78, the loss
went from druids to hunters and warlocks. r55's figures at 25n are met.

**Picked:** the fights inside. 18 of 24 lost Harvests end there and 21 of 24 cost a tank within 20 s. A dealer with a stop 9 to 24 s in came
back 43 of 43 times, one without 2 of 11. Four of six drain deaths follow a lost fight, in his 15 s of tripled swings.

**What A and C have that B has not:** nothing in play. B lost 8 of its 16 Harvests, A 5 of 29, C 11 of 30, and 5 of B's 8 were classes with no
working stop: 2 survival hunters, 2 demonology warlocks, a restoration druid.

**Root causes:**

1. *Intimidation never worked as a duty.* `ReadyIntimidation` asked `CanCastSpell` with the hunter as target; the spell takes a beast only, so it said no.
   The raid outside, asking without that check, broke his Steady Shot every 0.4 s through the whole Rip (31, C). No hunter
   stunned a Val'kyr or a Shambling for a duty either.
2. *The class spent it on Vile Spirits*, 61 times in 20 pulls, 12 and 1 s before the hunter was taken (33 A, 47 C). Decision 94 bars that stun anyway.
3. *Survival:* Wyvern Sting is in the talent build and no strategy casts it. The warden is not immune: his row bars fear and horror only.
4. *Demonology:* every warlock bot carries Infernal Stones, and Inferno was ready in all 4 lost fights.
5. *Restoration druid:* Bash answers the first Rip only; the second gives 180k on Terenas and heals the warden 90k.
6. *Holy paladin:* Holy Wrath had cause 1's fault (demons and undead only, asked on the bot), and Hammer of Justice was ready and unused.

**Replayed** (a model fitted to 43 dealers' returns, median error 1 s):

| Class | Before | With the change |
|---|---|---|
| holy paladin | 8 to 31k short at 60 s | back at 49 to 56 s |
| restoration druid | 70 to 105k short | 58 to 59 s, or 2 to 23k short: a coin flip |
| hunters, warlocks | killed by the Rip | as every dealer with a stop, 35 to 50 s |

**Built** (one code path, every size and difficulty):

1. `Jobs/LichKingControl.cpp`: Intimidation asked and cast on the pet; Inferno aimed at the sword's floor inside it.
2. `Jobs/LichKingFrostmourne.cpp`: Silencing Shot, Spell Lock and Wyvern Sting as kicks; Inferno after the stuns; Cyclone when Bash is down. A stop under
   way is not broken from outside, a warlock's cast is broken for its pet's Spell Lock too, and nobody nukes a cycloned warden: the
   druid heals Terenas.
3. Same file: a holy paladin opens with Hammer of Justice, and Holy Wrath goes off.
4. `vile stun hold`: no Intimidation from the class in phase three on the platform.

Nobody walks for any of it.

**Not built, the holder after a lost Harvest:** 20 of them replayed, best case. Kept alive: none as he stands, 0.4 with his own buttons, 1.2 with
every outside cooldown, 1.6 with the tanks in turn. He moves 12 yd/s, so kiting fails; two tanks far apart
taunting in turn still take 5 to 6 hits of 47 to 154k on 61k health. Only fewer lost fights help.

**Reader:** the "healers who walked" were a fault: yards counted after the victim's death. Up to it none walked 10 yd (0 of 75). The Harvest line in `--aims` now
splits hunters and warlocks by spec and counts the new stops; a line counts Vile Spirits stunned by Intimidation.

**Next pulls must show** (30 at 25n; `--aims`, `--window`; raid up):

| Change | Figure | Before | Aim | Out |
|---|---|---|---|---|
| 1, 2, 4 | beast mastery, survival, demonology back | 2 of 11 | two in three | under half |
| 2, 3 | restoration druids and holy paladins back | 0 of 4 | half | none of 4 or more |
| 1 to 4 | Harvests lost | 24 of 75 | 16 | 24 |
| 4 | Vile Spirits stunned by Intimidation | 61 | 0 | 5 |
| 1 to 4 | a tank dead within 20 s of a lost one | 21 | 12 | 21, a flag |
| 1 to 4 | Harvests dead in the drain | 6 | 2 | 8, a flag |
| 1 | passengers freed | 354 of 375 | the same | under 90% |
| all | kills | 7 | 12 | 4, a flag |

25h: Intimidation now also stuns Shamblings and Val'kyrs there. Passengers of the first wave let go (54 of 77) and deaths in phase one (23) no worse.

**Out alone:** Intimidation by `ReadyIntimidation` returning 0; Wyvern Sting by its `KICKS` entry; Inferno and Cyclone by their part of `StopRip` and `StopKnown`;
the Hammer by `CastLkWardenNuke`'s first line; the hold by its `Block` row.

**Places:** none new. **Shared code:** none. Deathwhisper's `IntimidationReady` has cause 1's fault too; not touched.

**Questions:** none new; round 56's question 1 is still open.

## Round 58 (25h, the Val'kyr phase: five changes from the researched plan)

**Plan:** `plans/the-lich-king-r58-tactics.md`, read off 60 pulls at 25h, 30 on `a5e750673` and 30 on `bffe98533`. No pull of this round yet.

**Verdict on r56** (`a5e750673` against `3a9b15526`, 25h): deaths before the first wave 66 to 34, into phase two 2.1 to 0.7 a pull, Shriek hits
there 2.5 to 0.5, first wave lived 54 of 77 to 67 of 76, free tank dead before phase two 6 pulls to 4. Its back-outs were met there on phase one's
dead (31, out 14) and Shockwave deaths past the victim (21, out 6). On `bffe98533` those are 10 and 5, and 4 of its Shockwaves
into the raid came on the way out, so it stays and change 5 mends it.

**Verdict on r57** (`bffe98533`): 25n 8 kills (7). Beast mastery, survival and warlocks back 9 of 9: stays. Restoration druids 0 of 6:
Cyclone goes out by its back-out. Holy paladin 1 of 1: the Hammer stays. Lost Harvests 23 of 84 (aim 16, out 24), dead in the drain 12 (flag 8, a later
round), tank deaths after a lost one 21 (flag). Intimidation on Vile Spirits 0. At 25h it holds a Val'kyr 0.7 s longer and frees no
more: 1.99 a wave with 14 dealers, 1.95 before. Stays.

**Picked, 25h:** he would die at 16:17 to 17:12 even with nobody dead. From wave two on each Val'kyr lacks 0.8 to 1.2M at 47 yd; damage is short, not aim.

**Root cause and change,** one commit each, all sizes and difficulties, one code path:

1. `cdde52739`, `Jobs/LichKingValkyrs.cpp` `PickFocus`: nobody is called onto a carrier over 50 yd from C; a let-go there kills anyway. With none
   inside, they hit him (ranged the siphoners while more than 6 are up) and the damage cooldowns wait. Replayed: 1.1M a pull more on him, no life lost. The plan's other half, siphoners from
   12 up instead of 6, is **not built**: decision 433's pick 6 says "more than 6" and has no `(lane may tune)`.
2. `842fb9a40`, `Jobs/LichKingInfest.cpp` `DealCover`: the next ready cooldown went on every Infest, so by wave three none was left. Phase two now:
   always one in a carry, also when it starts during the 2 s cast; in the calm only with two ready by the next Infest. Shortest cooldown first.
3. `969124397`, new `Jobs/LichKingLust.cpp`, row `wave lust` over the heals ahead: Bloodlust waits for wave two where a wave needs more than the dealers do in 21 s (25h
   only at this gear), later waves with 14 dealers, else phase three. Let go in phase one from 90 s on if the pace puts 70% past the fourth
   Shambling's summon at 3:16; replayed, 1 to 6 of 60 pulls.
4. `83aac1e7b`, `Jobs/LichKingStack.cpp`: while he is dragged, the free tank with a leftover on it stands on the leftover spot laid from the camp,
   stepping toward the healers until 2 are within 38 yd (455). Its stand moves a median 15 yd, so it walks less.
5. `64e3d05fe`, `Jobs/LichKingWayOut.cpp` `ShockwaveNear`: with a Shockwave due within 8 s the free tank waits for it, 6 s at most. In all three bad
   ones it had just set off. Replayed on 60 pulls: Shockwaves in the walk's first 8 s 33 to 12, 43 pulls wait, a median 5.1 s.

`e0eddeab0`: Cyclone out of `StopRip`, `StopKnown` and `BreakForRip`.

**Reader** (`8634c4c4a`): `--aims` has four new phase two lines, `--guide` `lust` takes a kept one. "Before" below is that reader on `bffe98533`.

**Next pulls must show** (30 at 25h, `--window`; the last row at 25n):

| Change | Figure | Before | Aim | Out |
|---|---|---|---|---|
| all | median wipe; sixth death | 51%; 7:26 | 49%; 7:45 | none alone |
| 1 | health carriers lost past 50 yd, a pull | 1.63M | under 0.3M | over 1M, or first wave lived under 64 of 84 |
| 2 | Infests in a carry covered, 12 or more alive | 46% of 209 | 70% | under 55% |
| 2 | Infest deaths, 12 or more alive, phase two | 145 | 125 | over 160 |
| 3 | passengers alive in wave two, of 3 | 1.28 | 1.75 | under 1.45 |
| 3 | first Bloodlust in wave two | 0 of 30 | 24 | under 15 |
| 3 | 70%; pulls with a fourth Shambling | 2:56; 0 | 3:07; 1 | 3:15; 4 |
| 4 | dead to a leftover's Shriek or Shockwave in a carry | 8 | 2 | over 6, or 2 free tanks dead with one on them |
| 5 | Shockwaves into the raid on the way out | 4 | 2 | over 6 |
| 5 | free tanks caught by the first winter | 0 | 0 | 2 |
| Cyclone | 25n kills; lost Harvests | 8; 23 of 84 | 8; 20 | 4 kills or fewer |

**Out alone:** 1 by `LOST_R`; 2 by `CoverSpared` returning true; 3 by `WaveNeedsLust` returning false; 4 by `campLeftover`; 5 by `ShockwaveNear`.

**Places:** none new; the camp's leftover spot is the one it holds undragged. **Shared code:** none.

**Siphoners from 12 up instead of 6** (461, the user's yes; window 254, 30 pulls at 25h on `cd3671c36`, against window 251):

| | 251 | 254 |
|---|---|---|
| Median end; best | 50.5%; 40% | 47.0%; 39% |
| His loss a second between waves, 7 to 9 up, 14 or more dealers | 96k | 144k (aim 130k, out under 100k) |
| Life Siphon deaths, 12 or more alive; all | 10; 70 | 14; 104 (out over 25 of the first) |
| Infest deaths in phase two | 220 | 194 |
| Passengers alive in waves one, two, three | 2.36, 2.04, 1.36 | 2.46, 1.92, 1.33 |
| Dropped past the edge a pull | 10.1 | 12.4, as the raid sees more waves |

It stays. 463's second round takes the limit away.

## Round 59 (25n's phase three; round 58 judged at 25h)

**Read:** `cae373483`, 30 pulls at 25n and 30 at 25h, against the 60 of `bffe98533` and the reports of both.

**25n, 12 kills** (A 5, B 3, C 4; 8 before), the sixth death of the wipes at 9:19, 9:45 and 8:34 with him at 30, 28 and 39%. What broke the 18:

| Wipes | Cause | Answer |
|---|---|---|
| 4 (631_75, 79, 84, 90) | a Shockwave on the way into the first winter, 3-4 dead each | change 5 out |
| 3 (631_78, 88, 89) | the restoration druid dies inside the sword 66.4 s in and gives him Harvested Soul; the next Harvest comes 7.5 s later, its victim takes 27-30k a tick, both tanks die | stone |
| 1 (631_77) | a Defile carried back onto 24 members | Defile |
| 3 (631_74, 76, 86) | a victim dead in the drain, every save on cooldown | none: 37 of 38 with a save lived |
| 7 | Spirit Bursts, two or more within 4 s on members at 85% or more | question |

**Verdict on r58, 25h** (no kill, median end 50.5% against 51.0; sixth death A 6:56, B 8:07, C 8:15 against 6:58, 7:43, 7:19):

1. Past 50 yd: 0.96M a pull (1.63M, aim 0.3, out over 1M), 68 of 84 first passengers alive. **Stays.** Still going there: damage over time and
   its procs, Death and Decay, poisons and seals of the melee, and pets (862 s of aiming in 30 pulls).
2. Cooldowns for a carry's Infest: 53% covered (out under 55), 162 dead (out over 160). **Out.** 84 of 87 uncovered ones had none ready: order can't
   make more, and the calm's dead rose from 35 to 62.
3. Bloodlust at wave two: 26 of 30, 2.04 passengers (aim 1.75), 70% at 3:02, a fourth Shambling in 1. **Stays.**
4. The free tank at the camp: by the count it was set on, every Shriek and Shockwave in a carry, 10 dead (8 before, aim 2, out over 6), so its back-out is met.
   6 of the 10 came with him elsewhere and the add on somebody else (631_35, 631_44). With him there it is 17 casts, 13 hits, **4 dead**, none by a Shockwave.
   **Stays** on those 4, and the figure is now that count. Not mended: 3 of the 4 (631_59) died as he led a spirit he had just taunted from 27 yd off through the camp, 1 after a spirit had left him for the other tank.
   Neither is the place's fault, and one pull each is too little to lay a way round from.
5. The wait for a Shockwave: 7 into the raid on the way out (out over 6). **Out.** They come 20.1-24.8 s apart, so a wait begun at 12 s ends at 18 without
   one, and he leaves with the camp: 5.9 to 1.2 s ahead of 70% at 25n, 15 of the 19 dead in the 18 pulls he led by under 1 s.
6. Cyclone out: 12 kills at 25n. **Stays out.**

**Changes,** one commit each, every size and difficulty:

1. Defile. 7 of 1,316 in 120 pulls landed on five or more within 7 yd; in 6 the target's own ability had carried it back: Killing Spree (3 of the 3 rogues
   targeted in one), and `edge cast`, which knows no Defile, by Demonic Circle: Teleport (2) and Disengage (1). `EdgeDuty` casts nothing home while the bot is the
   target. `IsLkSpreeHeld` holds Killing Spree from 2.5 s before a Defile is due to 9 s after or its landing. Against 1,316 casts the clock is 0.1 s early to
   6.3 s late, but for one 25 s off; it holds 94 of 738, all 3 bad ones among them. The core refuses to cancel the spree (its second effect takes enemies), so none is cancelled.
2. The stones: main tank, then a paladin, a druid, the rest (`StoneSlot`). It was a paladin and a discipline priest. Out of the sword at 25n on both builds: druids 0 of 10, priests 12 of 15.
3. Round 58's 5 and 2 back out.

**Reader:** `opens` counts only casts with the free tank at the camp; `--aims` has the Defiles landing on five or more with what moved the target, and
whom he got Harvested Soul from. `--round`'s first camp stand is mostly the free tank's own healer, who leaves with him: that is why "the camp also left later".

**Replayed and dropped:** a looser stand against Spirit Bursts, 5 yd bursts 0-7% fewer hits, 6 yd up to 23% in one pull; ranged keeping one spirit to its death, 3-7%.

**Next pulls must show** (30 a size, `--window`):

| Change | Figure | Before | Aim | Out |
|---|---|---|---|---|
| Defile | landed on five or more, moved by its own ability | 25n 1, 25h 4 | 0 | 2 in either size, or Killing Sprees at 25n under 5.5 a pull (6.6) |
| stone | Harvested Soul from a healing druid, 25n | 4 | 1 | 3; or healing priests back under 7 in 10 |
| 5 back | dead to Shockwaves in the first winter, 25n | 19 | 6 | over 12: look again |
| 5 back | Shockwaves into the raid on the way out, 25h | 7 | 4 | over 7: look again |
| 2 back | Infest dead in phase two, 12 or more alive, 25h | 162 | 145 | over 180: look again |
| r58's 4 | dead at the camp to a leftover's cone, 25h | 4 | 4 | over 6 |
| all | kills, 25n | 12 | 15 | none alone |

**Out alone:** `IsLkSpreeHeld` returning false; the target's test in `EdgeDuty`; the `stable_sort` in `StoneSlot`.

**Places:** none new. **Shared code:** none.

**Question:** ranged damage dealers stop shooting Vile Spirits and stay on him. They spend 16% of phase three aiming at them, a median 1.2 s on each, and killed 8 of
1,848. Staying on him gives him 0.2-0.3M more a wave, 9-13% more damage: he dies 25-35 s sooner, about one wave fewer. A target order, so not mine. Recommended:
yes, back if Spirit Burst deaths a wave rise by a fifth.

**Ideas tried and rejected, moved here from the State:**

- Waiting aside at the Quake until no shriek falls on the walk in (replayed, r56): helps 2 pulls in 60.
- Cancelling Killing Spree on a Defile's target (r59): the core takes it for a harmful spell and refuses a player that too.
- A stun, or another side, for the Shockwave as the free tank sets off (r58, reasoned): no melee stunner near, those hit stand where it starts.
- Another order of Val'kyrs (replayed, r53): 34 to 37 of 66 let go in time against 35; spread evenly 19.

## Round 60 (463's round one: warlocks, hunters and mages save themselves; the hunters' seats)

**Read:** `cd3671c36`, 30 pulls at 25h (round 58 with 461), in its report, its reader output and with the lines this round adds. Round 59 has no
pulls yet, so **no verdict on it**; its aims stand (end of `history/the-lich-king.md`) and are read from the pulls this round plays in too, except
its Killing Spree and stone lines, which need 25n.

**Why:** 252 passengers died by a drop in waves one to six, 8.4 a pull; of the 359 in all waves 115 were warlocks, hunters or mages. None cast anything: the fall
multiplier stops them, and the general knockback answer would land a Disengage level with its start, over the void.

**Do the three spells go through in the fall?** By the core's code yes, all three; no pull has shown it yet.

| Spell | What could stop it | What the code says |
|---|---|---|
| Demonic Circle: Teleport 48020 | needs 62388, given by the circle's 1 s tick | ticks while carried too, up to 40 yd; from the drops at 267 and 295° 36 yd |
| Disengage 781 | `CheckCast` refuses it only while rooted; `EffectLeapBack` throws along the bot's back | `_ExitVehicle` takes the root off. The bots' `SMSG_MOVE_KNOCK_BACK` answer flies 15.6 yd on the level, short of the floor: laid again with the 5 yd it is up, 24 yd, r 40-44 |
| Blink 1953 | without `MOVEMENTFLAG_FALLING` it walks the ground below | with the flag and 20 yd of air below it goes 20 yd level, r 44-48, then falls the 5 yd |

The bot is free 0.2 s after the drop at Z 845.5 and passes the floor's height at 0.7 s: no cast time, no global cooldown running (passengers only
swing). A refused cast is tried again every tick while there is height, the warlock's while the circle is in reach; `lk.back` keeps the first reason.

**The change** (one commit; every size and difficulty; only bots count):

1. `LichKingReturns`: `LeftAlone` marks a Val'kyr whose passenger's spell is known, paid for, ready 1 s before she reaches her drop spot, and ends on floor from
   there, or whose circle lies within 39 yd of it. She is no target, gets no stun, slow, hammer or drag, and holds no area stun back; with only such ones carried everybody
   stays on him at home. Any other answer: called as before.
2. `TryReturn` in the fall casts it for real, facing set, the falling flag on for Blink only; the bot stays off all other actions until it stands, then
   walks by the usual rules.
3. The circle, 30 yd out at 281°, at 125° with the camp at (150, 12): laid on the walk in at the Quake, again in a calm when it is gone, older than 5 min or
   the camp has changed, if there and back fits before the next wave. Nobody sets off from 5 s before a wave is due to 6 s after: she comes
   1.1 to 3.0 s after the clock (224 waves). It was laid at the stack, 58 yd from the drop.
4. Hunters stand on seven seats round (173°, 9) from him, out of his melee reach on the pile's far side: 12 yd from where he
   stands, 81% of samples 10 or more. A seat 4 yd further from the healers; nobody walks more often.

**10-man and normal:** the same code. There she dies instead of siphoning, so one left alone costs no siphoner: she drops the bot and
leaves. A 10-man wave is one Val'kyr, so with one of the three classes on her nobody turns from him.

**Next pulls must show** (30 at 25h, `--window`):

| Figure | Before | Aim | Out |
|---|---|---|---|
| Drops back on the floor, warlocks; hunters; mages | 0 of 47; 34; 35 | 70% each | under 50%: that class out (`ReturnSpellOf`) |
| Deaths by a drop in waves 1-6, a pull | 8.4 | under 6 | over 8 with the classes at 70%: look again |
| Alive at wave six; his health | 18; 51.1% | 20; 49% | none alone |
| Called passengers freed a wave | 1.22 of 2.85 | half of them | under 40%: look again |
| Steady Shots a minute on him with nobody carried | 4.4 (3.1 under 10 yd, 7.1 beyond) | 12 | under 6 with the seats kept: seats out (`farNodes`) |
| Their time under 10 yd of him | 68% | 20% | over 40%: the seats don't hold |
| Warlocks `called circle` | - | under 10% | over 25%: the lay on the walk in fails |

**Doubt:** beyond 10 yd they shoot 7.1 Steady Shots a minute, in phase one 16.7, so distance alone may not bring 12. On a siphoner they
channel Volley and no Steady Shot, which is why the line counts only their time on him.

**Places, floor unchecked:** seats round (495.7, -2130.5), (505.7, -2134.0) and (489.3, -2117.6), each 1 yd, Z 840.86; landings on the ten drop
bearings 15, 53, 80, 106, 125, 241, 267, 295, 320 and 343° at r 40-44 (Disengage) and r 44.2-47.7 (Blink). The bot asks the floor at each landing itself and is
called where it reads none. **Collision unchecked:** the level line at Z 845.5-845.9 from r 64-68 to r 44 on those bearings with the ring broken: a wall there ends a
Blink short (`failed short`).

**Reader:** the lines above in `--aims` and `--window`; `lk.alone` and `lk.back`; a bot back by its spell is no miss of `409 drops`, no drop's
death and no return of `edge casters`; `416 freed` asks only for those called.

**Shared code:** none. **Question:** none.

## Round 61 (465: ranged stay on him through the Vile Spirits)

**Read:** `cae373483`, 30 pulls at 25n (round 59's study of them). No verdict on r59 or r60: neither had pulls yet (r59's is in the State).

**Why:** ranged DPS spent 16% of phase three aiming at Vile Spirits, 1.2 s on each, and killed 8 of 1,848. That time on him is worth 9 to
13% more damage in the phase, so he dies 25 to 35 s sooner, about one Vile Spirits wave.

**The change** (every size and difficulty): `ResolveTarget` has no `vile` rule any more, so ranged fall through to him as melee do. The free
tank's soak, taunts and the stun hold stay. A player's skull on a spirit still counts.

**Next pulls must show** (30 at 25n, `--window`; 25h seldom gets there):

| Figure | Before | Aim | Out |
|---|---|---|---|
| Spirit Burst deaths a wave | 1.11 (252 in 227); r59 1.02 (250 in 246) | 1.02 or less | over 1.33, a fifth more (465) |
| Ranged aiming at a spirit | 16% | 0% | over 2%: a class action picks them |
| Damage a second on him with 18 of 25 alive | 70k | 76k | none alone |
| Kills of 30 | 12, r59 16 | 18 | none alone |

**Reader:** the last `phase three` line of `--aims`, and `a wave` in the Vile Spirits line. **Shared code:** none. **Question:** none.

**Ideas tried and rejected, moved here from the State in round 62:**

- The heal hold for a tank in phase three (reasoned): its stack walk is the side flip away from Vile Spirits.
- Predicted saves in phase three (r52, reasoned): they would spend the externals and buttons kept for Soul Reaper.
- Shields first for a Vile Spirit's target (measured, r54): 34 of 82 dead were one, about 13 saved in 30 pulls.
- Cyclone on Soul Rip (measured, r57): 0 of 6 restoration druids back.

## Round 62 (the sword's Spirit Bombs; a stun ready for the way out; rounds 59 and 60 judged)

**Read:** `94687f26f`, 30 pulls at 25h and 30 at 25n, and the 30 at 25h on `7c35375cf`. The 25n pulls ran on a lagging server at 500-580 s, so
round 61 stays open.

**Verdict on round 60: all three classes stay.** 25h, `7c35375cf` to `94687f26f`:

| Figure | Before | Now | Limit | |
|---|---|---|---|---|
| Drops back on the floor: warlocks; hunters; mages | 0 | 68 of 77; 55 of 55; 50 of 50 | 50% | met |
| Dead by a drop in waves 1-6, a pull | 8.6 | 3.6 | 8 | met |
| Alive at wave six; his health | 18; 51.1% (`cd3671c36`) | 22; 47.5% | - | met |
| Called ones freed a wave | 1.10 of 2.85 | 1.16 of 1.53 beside one left alone, else 1.45 of 2.79 | 40% | met |
| Steady Shots a minute on him; time under 10 yd | 4.1; 73% | 10.0; 35% | 6; 40% | short of 12 and 20% |
| `called circle` | - | 15 of 101 | 25% | short of 10% |

At 25n 23 of 23, 24 of 24 and 26 of 26 come back; hunters are under 10 yd 52% of the time there.

**Verdict on round 59's open lines:** healing priests back 4 of 6 and 7 of 9, 11 of 15 (out under 7 in 10), no Harvested Soul from a druid: the stone
order stays. Killing Sprees at 25n 6.7 and 6.3 a pull (out under 5.5), 0.27 a rogue's minute in both: stays.

**1. Spirit Bombs wipe the raid in his sword (25h).** Half the pulls now end at 39-40% there or just after it. 16 trips in 15 pulls: 302 in, 314
died, 258 to bombs, mostly to two blasts within 2 s. Root cause: `LeaderDodge` kept 13 yd off every bomb in the air, then off all under 14 yd up, about 15
of them. In a 20 yd ring no such spot is left, so it read `stuck` and stood 2 to 7 s under bombs about to land.

- Each bomb's blast is known 9.5 s ahead (doc, Mechanics). About 2.5 fall a second, 1.5 of them on the pile.
- Now: the group stands until one is due on it within 5 s, then takes the nearest walk no known blast catches on the way or at its end, 12 yd clear, else
  10.8, else the one with the fewest and latest.
- The group's place follows the leader onto each dodge spot. After a 2 yd step it could stay on the old place (three times in the 16 trips, 11 to 22
  raiders), which the smaller 10.8 yd berth no longer forgives. The simulation leaves this out: there the group always follows.
- Simulated with the traces' rates, 80 trips: two blasts within 2 s in 61-76% of the trips before, 1-5% now; blasts on the group 3.5-4.4 before, 0.4-0.6
  now; walking 60% before, 45% now. The old rule's share matches the pulls.

**2. No stun left for the way out's Shockwave (25h).** 10 and 12 casts into the raid, 6 and 7 stopped, 15 and 19 dead (the 30 in the State were all moves). All
were the free tank's own Shambling.

- What makes one deadly at 25h: not health (full, 27-38k), no Enrage. It hits for 43-227k, and the group still stands on its ring stands, up to 10 in one cone.
- All 13 stopped ones drew a stun. In the 9 others no melee kept one, the free tank's own was 8 to 39 s old, and the warlock's Shadowfury, 20 s
  cooldown, 4 to 17 s old, or the warlock dead (one, 4 dead). 180 and 183 Shadowfuries in phase one went out by the warlock's own rotation, 46 and
  44 on a call.
- Holding it off the rotation is not enough: 2 of the 8 went out on a call, and in 3 more a Frenzied one stood to draw it, 15 dead together.
- Now: with a Shambling alive no Shadowfury by rotation; from 34 s before the forecast 70% and on every move none on a Frenzy, and on an Enrage only
  with nobody else and no Tranquilizing Shot.
- Reach is no limit: 11 to 36 yd in those casts, 39.5 with the Shambling's 8 yd. 30 of the 34 dead had a living warlock in reach.

**Next pulls must show** (30 at 25h, `--window`; the last two lines from 25n; `7c35375cf` in brackets):

| Figure | Before | Aim | Out |
|---|---|---|---|
| Dead to Spirit Bombs, a trip | 16.1 | under 4 | over 10: the walk rule out (`LeaderDodge`) |
| Two blasts within 2 s, of those inside | 67% | under 15% | over 40%: same |
| Dead to Wicked Spirits, a trip | 2.2 | 2 | over 5: stand longer (`BOMB_SOON_MS` 4000) |
| Shadowfury ready as the free tank leaves | 1 of 30 | 24 | under 15: the hold leaks, look again |
| Way-out Shockwaves into the raid not stopped | 5 (4) | 2 | over 5: both Shadowfury rules out |
| Dead to them | 19 (15) | 5 | over 15: same |
| The free tank dead before phase two | 1 of 30 | 1 | over 4: the Frenzy rule out (`furyKept`) |
| Way-out Shockwaves into the raid not stopped, 25n | 7 (6) | 3 | none alone |
| Round 61's four lines | | | its table, end of `history/the-lich-king.md` |

**Doubt:** the free tank's Shamblings are stunned less in phase one. Followers walk 2 yd behind the leader at the median, 5 at p80: the 0.5 s trail covers
3.5.

**Not built:** the free tank standing still while its own Shambling casts. It set off 0 to 0.7 s into three of the casts (14 dead) and turned the cone onto
the camp, but this is round 58's ruled-out wait in small. See Open questions.

**Reader:** the `Shadowfury` and `heroic trips` lines of `--aims` and `--window`. **Places:** none. **Shared code:** none.

## Round 63 (467: heals over time before each Infest)

**Read:** `94687f26f`, 30 pulls at 25h, for the baseline; `0e72df4a2`, 30 at 25n (window report and reader output), rounds 60 and 61 on a server
that kept up. Plan: `plans/the-lich-king-r63-build.md`.

**Verdict on round 62:** no pulls yet; it plays by itself, its table is at the end of `history/the-lich-king.md`.

**Verdict on round 61: it stays**, every design. 25n: Spirit Burst deaths a wave 1.03 (aim 1.02, out over 1.33), ranged aim at a spirit 0% (16%),
79k a second on him with 18 of 25 alive (70k, aim 76k), 17 kills (12 and 16 before, aim 18).

**Why:** an Infest (25h, 12 or more alive, no tanks) finds 11.8 members with a shield, 3.1 with a heal over time only, 4.8 with neither. Dead of
those hit: 0.45, 0.94 and 1.75%; up a median 1, 2 and 3 s. There are casts to spare: the holy priest wands 3.2 times in the 8 s before.

**The change**, one code path for every size and difficulty (`Jobs/LichKingHots`):

- While `lk.infest` is `1`, each healer with one gets a member of its own (`lk.hot`): Rejuvenation, Renew, or Riptide when ready. A member is
  open without a shadow absorb that lasts to the landing or a heal over time that lasts a tick (3 s) past it.
- Order: Weakened Soul past the landing first, then the most health points. Tanks are left out, their own healers have them.
- Nobody starts one with under 25% mana, a member in reach under half health, a raid cooldown to cast or a Harvest Soul's victim to heal.
  The row sits below spike answers, saves, shields, heals ahead and dispels. All three are instant, so walks go on.
- Wild Growth and Circle of Healing wait in the last 6 s (their cooldown), Chain Heal while it would land before the hit, about 2 s. A late
  Infest makes all three wait longer, up to 5 s (5% come over 1.2 s late, 1% over 2.1 s). None waits with a member in reach under half health.

**Where it leaves the plan:** the plan keeps healers in `healsAhead` out. At 25 those are always the paladin and the restoration druid, so 467's
druid would never cast. He takes part under the plan's own 10-man rule: only while every tank in reach is above 85%, 71% of the
samples, and any heal ahead due goes first. The others can't carry it: the holy priest is under 25% mana at 22% of the Infests and ends phase two at
19%, the druid at 61%. Tank healers by role stay out while another healer with such a spell lives.

**Doubts:**

- Wild Growth alone covers 1.1 members an Infest today and now comes after the hit, so 6 are open, not 5.
- At 25n no Infest kills in phase two, so there the change only costs mana.

**Next pulls must show** (30 at 25h, `--window`; the baseline is the new reader's on `94687f26f`):

| Figure | Before | Aim | Out |
|---|---|---|---|
| Members an Infest finds with neither, 12 or more alive | 4.8 | 1.5 | over 3.5: the healers don't get to it, look again |
| Infest deaths in phase two, 12 or more alive | 96 | 60 | over 85: the round out |
| Tank deaths by 6:15 | 9 | 9 | over 13: the druid out (`healsAhead`) |
| Healer mana at phase two's end | 38% | 38% | under 28%: the round out |
| Wild Growth; Circle of Healing; Chain Heal within 2 s after the hit | 24; 55; 81% | 60; 80; 85% | below before: that hold out |
| The holy priest's Renew; the druid's Rejuvenation in the 8 s before | 0.9; 1.5 | 2.5; 3 | none alone |

**The plan's figures against the reader's**, same 30 pulls: hits the same within 2%. The plan has 81 of 138 dead with neither, the reader 60 of 119: it
leaves out the 36 who fell from a Val'kyr with Infest on, and counts 17 more at landings where the plan's script had fewer than 12 alive.

**Reader:** `Infest covers`, `casts in the 8 s before an Infest` and `healer mana` in `--aims` and `--window`. **Places:** none. **Shared
code:** none. **Question:** none.

## Round 64 (463's round two; why pulls broke early; two root causes behind them)

**Read:** 30 pulls a size on `3f392d3a3` (round 62) and on `2aad9b056` (round 63), `94687f26f`'s 30 at 25h as the baseline. All with the countdown but the baseline.

**Verdict on round 62**, 25h (`3f392d3a3`; `2aad9b056`):

| Figure | Aim, out | Read | A, B, C |
|---|---|---|---|
| Dead to Spirit Bombs, a trip (16.1) | under 4, over 10 | 4.5; 1.8 | 2.0, 8.7, 3.0 on the first |
| Two blasts within 2 s | 15%, 40% | 3%; 6% | |
| Shadowfury ready as the free tank leaves (1 of 30) | 24, under 15 | 23; 19 of 29 | 7, 10, 6; 7, 9, 3 |
| Way-out Shockwaves not stopped (5), dead to them (19) | 2 and 5, over 5 and 15 | 3 and 11; 1 and 12 | |
| Free tank dead before phase two (1) | 1, over 4 | **6; 4** | 2, 4, 0; 1, 3, 0 |

The dodge and the hold stay in every design. The bar on Frenzies met its back-out and is out.

**Why pulls broke early:** six dead before 5:00 in 5, 8 and 4 of 30 (`94687f26f`, `3f392d3a3`, `2aad9b056`): mostly chance, and not the countdown, on in the
last two. What broke each on `3f392d3a3`:

| Pull | First cause | Round 62? |
|---|---|---|
| 631_11 | a Frenzy at 2:23 no stun answered, the free tank dead 1.3 s later | in part, 27 of the 53 dead before the first winter |
| 631_15 | Shamblings on the free tank, the warlock 43 yd off | no |
| 631_16 | the free tank's way out, a Shockwave into the melee in spite of a Hammer of Justice 0.5 s before (why, unknown) | no |
| 631_23 | the free tank at 67% dead to a Shockwave, the stuns just spent (not in the brief) | no |
| 631_30 | melee turning to a Frenzied Shambling, then the free tank walking off | no |
| 631_1, 631_2, 631_5 | Soul Shriek and spirit melee as phase two starts | no |
| 631_25 | an Infest while the healers walk in | no |

Shamblings swing at a tank 0.17 times a second on all three builds.

**The change**, one code path for every size:

1. **Siphoners** (463): `SIPHONERS_BEFORE_HIM` and `SIPHONER_LOW_PCT` are out, no `siphon` rule left in `lk.target`. Focus, stuns and pets were checked:
   nothing else picks one but a player's skull. The free tank still taunts them.
2. **Shadowfury** goes on a Frenzied Shambling again when nobody else can stun it, there is no Tranquilizing Shot and the raid isn't crossing its cone.
3. **Second Quake:** nearly every spirit shrieks between 0.3 s before and 3.1 s after its cast (67 casts in 42 winters). The tanks stand outside with the spirits facing out, where
   466 of 473 casts hit nobody; they walked in at once and turned the cones over the raid, about 30 of 50 hit. Now the free tank stays 1.5 s and
   his holder 2.5 s, the first while a bot tank has a spirit, the second with one on it. Replayed over the recorded places: no group hit in the first 3.2 s (0.3 to
   1.4 before), both within 44 yd 5.7 s after the cast at the latest, the ring breaks at 6.6. The free tank's gap in that winter now lies on the side it leaves to
   (the two tanks swap gaps in a west winter), as its way crossed the raid in 7 of 37; a side changed in the winter's first second picks the gaps again.
4. **Soul Reaper's strike** is in the forecast (`AddReaperStrike`), as heals ahead and saves only knew hits that announce themselves. 36 tanks in 90 pulls died on it in phase
   two with the raid up, 30 of 70 with his swing in the last 0.6 s and no cut up, 27 of 704 else. A strike that kills leaves no aura, and
   left the bots without a due time before: now his tank's death at the due time restarts the clock (another tank lived on in 26 of 44 such kills on the two
   newer builds). 414's rule holds: a save only where the next hits would kill, none kept. Phase three gets the heals only.

**Next pulls must show** (30 at 25h, `--window`; before: `94687f26f`; `3f392d3a3`; `2aad9b056`). 1 and 2-4 come out separately:

| Figure | Before | Aim | Out |
|---|---|---|---|
| He loses between waves, 13 or more siphoners up | 65k; 54k; 72k | 130k | under 80k with the next line worse: 1 back to 18 |
| Life Siphon kills (12 or more alive) | 49 (16); 67 (15); 48 (14) | 50 (15) | over 25 with 12 or more alive (461's limit): 1 back to 18. Over 60 in all: the user decides |
| Free tank dead before phase two | 1; 6; 4 | 1 | over 4: not the bar, look again |
| Shadowfury ready as it leaves | 1; 23; 19 | 18 | under 12: barred from Frenzies again |
| Dead to Soul Shriek in the second Quake's first 4 s, a winter | 1.8; 2.6; 1.5 | 0.3 | over 1: 3 out |
| A spirit tank fallen at the second Quake | not counted | 0 | 2: 3 out (`FREE_STAY_MS`, `HOLDER_STAY_MS`) |
| Tanks killed by a Soul Reaper's strike, phase two, raid up | 11; 16; 9 | 5 | over 12, or over 6 paladins dead to Hand of Sacrifice (2-3): 4 out |

463 names 25 Life Siphon kills, read since window 254 as those with 12 or more alive (14 there, 104 in all); the 60 in all is the session's figure, not the user's.
`3f392d3a3` had 67 with the old rule, so the total alone can't tell.

**Not built:** the first winter's lead-in and a lone tank's place (State, 4), too few casts or a new stand.

**Reader:** in `--aims` and `--window` the siphoner line, the Soul Reaper strikes and the second Quake's first 4 s. `reaper deaths` and
phase two's deaths within 10 s of a Soul Reaper now count strikes that kill: they leave no aura, so both missed them.
**Places:** none. **Shared code:** none. **Question:** the running Shockwave (State).

## Round 66 (the third study's proposals 1 and 2, the warlocks' circle, the free tank's stop)

**Read:** 30 pulls each at 25h on `94687f26f`, `3f392d3a3` and `2aad9b056` (windows 260, 261, 263) with the new reader, and the study's replays.
**Verdict on round 64:** none, its pulls run now (window 264). This round is built on top of it.

**The change**, one commit an item, so each goes back alone; one code path, the sword's part heroic only, as the whole raid goes in only there:

1. **Nobody dead at the return from his sword.** Each one dead then feeds him 15 s of +500%; the reader's dead and his Harvested Souls agree in every trip that somebody came back from.
   - a. Bomb dodges reach 28 yd from the room's middle, not 20: the bombs fall up to 25 out, so near the rim there was one side to step to. Height as before.
   - b. Healers on the move cast one instant a global cooldown. Divine Hymn and Tranquility go at 9 and 24 s after the cast, where the raid is lowest;
     the caster stands only where no blast lands.
   - c. Every druid with a Rebirth raises inside, healers' bodies first, until 6 s before the return. The raised one is healed first for 10 s: 15 of
     38 raised so far died again.
   - d. In the 8 s before the cast the raid and free healers fill every non-tank under 98%; on the move anybody under 95%, tanks too.
   - e. From the review: the Rebirth hold also covers the second after the return, when he still reads as phase Frostmourne; a druid out of a body's reach
     gives it up for one in reach; the raid heal cuts the healer's cast only once it can stand; a dead player master no longer blocks the raise of a tank or healer.
2. **Second Quake: nothing changed.** 51 shrieks replayed, raiders hit: tanks leaving at once 300, the study's 1.5 s for both 29, round 64's
   1.5 and 2.5 s 8. The study's worry, the ring, goes 6.5 s after the cast begins, not 5: a tank leaving at 2.5 s is within 44 yd at 5.3 s.
3. **The first circle** goes down on the way into phase two. It asked for time to walk back too, and any grab "coming" barred it, so 8 of 250 warlocks had one. Replayed,
   249 have it before the Val'kyrs appear at 21.2 s; the first grab comes at 24.0 s at the earliest. A Val'kyr's edge duty can't take the bot off first.
4. **The free tank stands on the way out** while his own Shambling's Shockwave is being cast (471), 1.25 s at most. Trap, plague and boundary walks still win.
5. The boss doc's lost souls rule is right now: dead at the return counts, whenever it happened; raised inside before it, or dead in the cast's 6 s, does not.

**What keeping a Rebirth a trip costs in phase two** (one kept, dealers only; tanks and healers are raised as before, a median 1 s after they fall):

| | Pulls |
|---|---|
| Dealers raised with the last Rebirth, who now stay dead | 3 in 30 on `2aad9b056`, 8 in all 90 |
| Tanks; healers raised in phase two, as before | 6; 1 in 30 on `2aad9b056` |
| Second winter, dealers who now stay dead | 5 in 30 on `2aad9b056`, 14 in the 60 before |
| No Rebirth ready at the first, second, third trip | 11 of 39, 7 of 13, 3 of 4 |

**Next pulls must show** (30 at 25h, `--aims` and `--window`; before: `94687f26f`; `3f392d3a3`; `2aad9b056`):

| Figure | Before | Aim | Out |
|---|---|---|---|
| Trips entered with 15 or more, nobody dead at the return | 3 of 7; 7 of 17; 9 of 12 | 8 in 10 | under 7 in 10: look at who died and to what |
| Dead at the return, a trip | 5.7; 2.8; 0.9 | 0.3 | |
| Blasts on half the raid, a trip | 1.14; 0.88; 0.42 | 0.1 | |
| Snapshots under Z 1049, or past 28 yd | 0 | 0 | 1: a out |
| Raised inside; dead again | 7; 5 — 21; 5 — 10; 5 | under 1 in 3 | over 1 in 2: c's raises only for healers |
| Trips with a Rebirth ready | 8 of 10; 14 of 26; 13 of 19 | every first trip | |
| Raid heal at 8-16 s; 22-31 s | 1; 0 — 5; 1 — 2; 0 trips | 8 in 10; 5 in 10 | a healer dead while it stands for one, twice: b's raid heals out |
| Health at the cast | 86; 90; 94% | 97% | |
| Casts a minute by a healer that walks | 15 | 25 | |
| Dead to a Soul Shriek at the second Quake, a pull | 1.7 (study) | under 0.5 | a tank falls with the ring |
| Warlocks of wave one called for want of a circle | 12 of 15; 14 of 14; 12 of 12 | 2 | over 5: 3 out |
| The free tank's own Shockwaves into the raid on the way out; dead | 1; 7 — 1; 12 — 3; 5 | 0 | |
| Free tank dead before phase two | 1; 6; 4 | 1 | over 4: 4 out |

**Where the plan and the brief were off:** the ring goes 6.5 s after the cast begins; walking healers cast 15 a minute, not 5; "10 of 29 clean, 3.9 dead a trip"
is from before `2aad9b056`, on which it is 9 of 12 and 0.9; "7 Shockwaves killed 12" counts every one on the way out.

**Reader:** the trip, circle and own Shockwave lines in `--aims` and `--window`; new probes `lk.raise`, `lk.rebirths`, `fm channel` in `lk.stack`, `gap shock` in `lk.stand`.
**Places to check:** the Frostmourne room between 20 and 28 yd round (495.71, -2523.76, 1049.95): navprobe has no floor there and nobody has stood past 20 yd.
**Shared code:** none. **Question:** none.

## Round 67 (the third study's proposals 3 and 4, the second winter's first seconds)

**Read:** 30 pulls a size on `a3b22a94c` (window 264), and replays over 49 to 67 second winters and 16 to 19 clean returns of three builds at 25h.

**Verdict on round 64: all of it stays** (30 pulls at 25h, the designs together):

| Figure | Before (`2aad9b056`) | Aim, out | Read |
|---|---|---|---|
| He loses between waves, 13 or more siphoners up | 72k | 130k, under 80k | 134k |
| Life Siphon kills (12 or more alive) | 48 (14) | 50 (15), over 25 | 33 (8) |
| Free tank dead before phase two | 4 | 1, over 4 | 4 |
| Shadowfury ready as it leaves | 19 | 18, under 12 | 21 |
| Dead to Soul Shriek in the second Quake's first 4 s | 1.5 a winter | 0.3, over 1 | 1 in 21 winters |
| Tanks killed by a Soul Reaper's strike, phase two, raid up | 9 | 5, over 12 | 2 |

Round 66 runs in window 265 and is not judged here; nothing of it changed.

**The change**, one commit an item, each goes back alone:

1. **One pile in the second winter** (`bf414087d`). Both spirit tanks hold on one spot, 11.5° off the winter's side at r 57, the free tank's half; the group across
   from it stands at 20.5°, not 25.5°, so its spells reach (30.7 yd, 34.2 at worst). Every cone passes 65° or more off each group and 98° off the melee
   (52° is the cone), with two, three or four spirits. Nobody shoots him before the Quake.
   - **Spheres, replayed over 336:** nobody on them, 99% burst; one hunter 52%; two in the middle group 7%, as with everybody now (12%). So two shooters, hunters first; a raid
     without hunters takes two other ranged (16%). Everybody else helps only within 12 yd of a sphere's target.
   - **The leftover** lost its melee at R+12 s (R: the return), as the free tank went off to soak at the cast, 15-20 s before a spirit was down. It goes once one wakes now.
2. **One crossing** (`9d5cb5128`). A Vile Spirits cast 20 s or less before his next Harvest Souls (heroic only, nothing else takes the raid away) starts none: the raid crosses at its
   return, or 25 s after the cast if no sword came. From the first return on ranged and healers stand beside the ring's middle, 5 yd to his side, and after a crossing 16 yd past it, 8 yd
   aside, so they walk 32 yd, not 54; the melee stay with him. A Defile's target there runs outward, so the middle stays free.
   - **Why 16 yd and not the middle itself** (181 spirits replayed): raiders hit a wave 2.4 in the one stack now, 5.0-5.9 at (14, 5), 2.7 at (8, 16). Soaking stays measured from the melee.
   - In the later windows the first cast at R+20.5 still needs its own crossing: its spirits burst before the sword. So there it is two, the first while dealers hit little.
   - From the review: the limit without a sword was 15 s, but the sword comes 13.7 to 19.7 s after that cast (10 first windows, up to 21.5 by the script), so at least 7
     of 10 would have crossed twice. A Defile's spread for casters beside the middle is laid from their own camp, not from him.
3. **The second winter's first seconds** (`241af11b5`). They start late for two reasons: a cast under way (56 of 76 late ranged), and Nitro Boosts on cooldown (135
   of 940) or held for a run that costs 75% of the health. Now the raid breaks every cast in the second winter's first 2.5 s, and everybody but a tank
   presses the boots for any storm tick there. The first winter is as before.
   - **The brief's idea, everybody out from 41%, was replayed and not built:** 12.7% of the damage on him in that stretch, limit 3%.
   - **Taken out in the review:** from 41% on, a caster whose boots aren't ready waiting 28 yd out on the winter's side. It moves a stand 18 yd against the boss doc's
     "No move ahead at 41.5%" and isn't in the study, so it is a question.

**Why anybody walks:** item 2's walks are the crossing itself; items 1 and 3 add none.

**Next pulls must show** (30 at 25h, `--aims`, `--window`; before on `a3b22a94c`):

| Figure | Before | Aim | Out |
|---|---|---|---|
| Into Raging Spirits by the second Quake's landing | 5.8M | 8M | |
| Spirits under 60% back from the sword, clean returns | at most 1 | at most 1 | |
| The leftover dead after a clean return | 0 of 7 windows | 21 s | |
| Dead to Soul Shriek (28 pulls of the study) | 53 | fewer | over 53 in 28: 1 out |
| Spheres burst in the second winter | 18 of 169 | 12% | over 25%: a third shooter |
| Walking between two trips, melee; ranged | 47%; 33% | under 30% | |
| Changes of side a window | 1.7 | 1 in the first | |
| Spirit Burst dead a clean window | 1.6 (2.2 over three builds) | 1 | over 2.2: 2 out |
| Spirit Burst dead a wave at 25n, where the casters stand beside the middle too | 1.11 | 1 | over 1.5: the middle camp out on normal |
| Dead in the storm in the second winter's first 8 s | 20 (30 of all causes) | 3 | over 20: 3 out |

**Where the plan and the brief were off:** 5.8M goes into spirits by the Quake, not 5M; "at most one spirit under 60%" holds already; one crossing is true of the first window only;
the brief's 16 dead are 20 when a tick up to 2 s before the death counts.

**Reader:** three lines in `--aims` and `--window` (pile, storm, between two trips); `lk.stack` has `p3 <side> middle <n>`. No new probe.
**Places to check** (z 840.857): the camps (503.63 ± 8, -2129.66), (503.63 ± 8, -2119.66), (503.63 ± 8, -2140.66), (503.63 ± 8, -2108.66); the pile, for a winter at 0°, (559.49, -2113.30) or (559.49, -2136.02), its tank to (564.4, -2112.3), the far
group (554.21, -2143.58) or (554.21, -2105.74), the same turned with the winter's side.
**Shared code:** none. **Question:** may casters without ready Nitro Boosts wait 28 yd out on the winter's side from 41% on, while no Val'kyr is carried? It costs about 2% of the
damage on him there and saves them the storm's 2 ticks. Recommended: only if the storm still kills over 3 in these pulls.

**Ideas tried and rejected, moved here from the State in round 68:** a safe angle for the free tank leading a spirit into the first winter (r64): too few such casts to tell.
A looser stand against Spirit Bursts (replayed, r59): 0-7% fewer hits.

## Round 68 (the third study's proposal 5, two Bloodlusts; 471's weak raiders before each Infest)

**Read:** 30 pulls a size on `1831815cc` (window 265); 19 windows between two trips there replayed second by second.

**Verdict on round 66: all of it stays** (30 pulls at 25h, the designs together; before on `a3b22a94c`):

| Figure | Before | Now |
|---|---|---|
| Trips into his sword with 15 or more, nobody dead at the return | 7 of 22 | 24 of 26 |
| Dead inside, all trips; raised there, dead again | | 56 of 670; 13, 0 |
| Warlocks grabbed in wave one without a circle | 12 of 12 (`2aad9b056`) | 0 of 15 |
| Free tank dead before phase two | 4 of 30 | 3 of 30 |
| His own Shockwave into the raid on the way out | 3 | 1, 13 dead |

25h: 0 of 30, median 39% left, best 21%; sixth death at 8:19, 9:12, 10:26 (A, B, C). 25n: 18 of 30. Round 67 runs in window 267 and is not judged here;
nothing of it changed.

**The change**, one commit an item, each goes back alone:

1. **Two Bloodlusts** (`96033738a`, replaces 460). One at the pull; the next in the first window after a return once three in four living dealers are free of the first's debuff, 15 s after
   the return, at the latest 22 s after it if a leftover spirit still lives.
   - **Why then:** damage on him over 40 s, first windows (11): 2.86M from the return on, 3.29M from +15 s, 3.36M from +18, 3.31M from +21, 2.54M from +30. Later windows
     (8) are best from +3 to +9 s (3.1M), but only a pull whose first window was missed uses one.
   - **Replayed over the 30 pulls:** 14 of the 20 that see phase three get it, all in the first window at 10:32 to 11:52, with 20 s or more of it left in 13; the other six end first. At 25n 28 of 30, at 10:04 in most.
   - **Due inside his sword:** the shaman waits for the return. **In a Quake, or under 20 s before a trip:** it waits for the next window, as most of its 40 s would be lost. **Debuff gone in
     mid-window:** at once, if 20 s are left. **12 s after a Vile Spirits cast** it waits too: 60 to 90% walk.
     So a window with a cast at 10 s opens at 22 s, spirit or not.
   - **No window left before the Berserk:** it goes at once, in phase two (from about 12:20) or three.
   - **One shaman** casts both. Dead, it is waited for; two or more, the lowest living one that is ready. A raised shaman no longer wastes one on a raid that can't take it (4 pulls).
   - **Nobody casts in the first 2 minutes:** the first one waits for the window too.
   - **Normal:** the same rule without trips: as the debuff ends in phase three, not in a crossing, spirits dead or 22 s after the Quake.
   - **Long cooldowns** (2 to 3 min) wait for it from the second winter on, if that costs no use before the Berserk; trinkets too.
2. **Weak raiders healed up before Infest** (`9d7caa5ef`, 471). In the 8 s before it lands each raider under 60% gets one free healer (`lk.lift`): the one already on it, one standing, no
   tank healer, the nearest, and only one that has the mana and can cast now (on the walk: an instant). Power Word: Shield without Weakened Soul, else the class's big heal that
   still lands in time, a late one if none does. Tank healers and the healer ahead only with every tank
   in reach above 85% and nothing planned (413, 424). The other raid healers pick somebody else, and that healer gives no heal over time.
   - **Who the dead were** (12 or more alive, no tanks): the brief's 87 are phase two's alone, about 120 in all. **Most could not have been lifted:** only 29 raiders were under 60% as an Infest
     landed, 12 of them died. The other nine in ten stood mostly full and died 6 to 15 s after it, as its ticks outgrew the heals.
   - **Of the 29**, 18 had been weak for 2 s or more with a healer within 40 yd, who healed others; 7 of those died, 5 at one Infest with two healers left. So it saves under 10 in 30 pulls.
   - By health before the hit: under 40% all 6 died, 40 to 80% one in seven, above 80% 3%, full 0.4%.
   - **Healers decide it:** with all five alive 309 Infests killed 19, with two to four 36 killed 62.

**Why anybody walks:** neither item adds a walk.

**Next pulls must show** (30 at 25h, `--aims`, `--window`; before on `1831815cc`):

| Figure | Before | Aim | Out |
|---|---|---|---|
| Bloodlust at the pull; again in a window | 1; 2 | 28; every pull with one | |
| What he loses, first window with 20 or more back | 4.2% (8 without one) | 5.5% with one | 4.2% or less over 8: 1 out |
| Second winters begun with 20 or more alive | 17 of 30 | 17 | under 13: 1 out |
| Dead in the second full wave's first 45 s | 0.13 | 0.5 | over 0.75: 1 out |
| Raiders under 60% as an Infest lands | 29 | 15 | |
| Dead to phase two's Infests, 12 or more alive | 87 | under 80 | over 110: 2 out |
| Tank deaths by 6:15 | 16 | 16 | over 20: 2 out |

**For round 67's verdict:** its Spirit Burst limit (out over 2.2 dead a clean window) rests on `a3b22a94c`; `1831815cc`, without it, has 3.6 in 24 windows, as more come back alive.

**Reader:** lines for both in `--aims` and `--window`; probes `lk.lustplace` (for `lk.lust`) and `lk.lift`. Fixed: an Infest up for over 10 s was counted as a new landing, so a
later real one on weak raiders was lost (638 landings are 589; a shield 0.62% dead, a heal over time 0.83%, neither 3.64%).
**Places to check:** none. **Shared code:** none.
**Question:** may the raid healers share the Infested members, one healer each, nearest to 90% first? Now every free healer takes the same lowest one, and about 30% of their single heals
after a hit land on somebody another is healing. That is where nine in ten of the dead are. Recommended as the next round on Infest.

**Ideas tried and rejected, moved here from the State in round 69:** A strong save after a lost Harvest (r49, r57): 1.6 of 20 tanks kept at best. The free tank waiting for a Shockwave due before the way out (r58): he then leaves with the camp, 5 to 19 dead at 25n. Raid cooldowns saved for a carry (r58): none is ready for 84 of 87 uncovered Infests. Bloodlust as the raid returns, or under 20 s before the next trip (replayed, r68): 15% less on him than from +18 s, half of it wasted. Casters in the ring's middle after a crossing (r67): twice the raiders hit.

## Round 69 (the second winter's start and its last spheres, casters back in the stack at 25n)

**Read:** 30 pulls a size on `2ec4d1f28` (window 267) against `1831815cc` (window 265); the second winters of both replayed tick by tick.

**Verdict on round 67** (25h, A / B / C, before → now):

| Figure | A | B | C | |
|---|---|---|---|---|
| Into Raging Spirits by the Quake, M | 6.0 → 5.1 | 6.5 → 7.6 | 6.5 → 6.1 | one pile stays (all: 5.8 → 6.3, aim 8 missed) |
| Dead in the storm's first 8 s | 1 → 11 | 0 → 0 | 2 → 6 | its broken casts never ran (1) |
| Spheres burst, % | 20 → 23 | 6 → 18 | 10 → 27 | two shooters stay; the walk in is the cause (3) |
| Walking between two trips, melee / ranged, % | 43/38 → 42/28 | 45/36 → 48/27 | 43/36 → 41/24 | one crossing stays: ranged met the 30 |
| Spirit Burst dead a clean window | 4.3 → 3.4 | 3.1 → 3.4 | 3.9 → 3.5 | no change |

Leftovers first stays: all dead in 8 of 24 windows, at a median 45 s (aim 21). Boots pressed by 6 s went from 62 to 77%. Casters beside the middle: out at 25n (4).

**Infest** (phase one 22 → 3 dead, phase two 0.85 → 0.59 a minute): most likely chance. No commit between the builds touches Infest or the healers, and 13 of the 22 fell in one pull.

**The change**, one commit an item, each goes back alone:

1. **Casts broken for the second winter** (`88cd8104a`). `BreakForWinter` had lost its call from the tick in `c56ff002b`, so round 67's break never ran: 6 of 15 dead were held by
   Volley, Blizzard or Hurricane, 2 never moved. Called again, from the winter's start until the storm lands.
2. **Out of it the shortest way** (`6340f6585`). A puddle anywhere on a way out ranked before the distance, so the side lay a median 63° off the raid's bearing and the runs were
   40-53 yd; in 16 of 23 winters the raid stood towards 105-255°, where no side was allowed. Now puddles on the groups' places still rule a side out (433), then the
   fewest yards inside the storm win, a puddle yard counting 2, and 105, 120, 240 and 255° are allowed as in the first winter.
   Replayed: raiders with three ticks or more 140 → 48 at 25h, 94 → 34 on `1831815cc`, 22 → 2 at 25n; seconds in a puddle a raider 0.21 → 0.23. With item 1, 12 of the 15 dead get out. A dearer puddle yard, or the cost squared, left more of them in it.
3. **Spheres before the walk in** (`21cb50f12`). The number of shooters is not the cause: 5 of 118 spheres burst before the Quake (4%, the replay said 7), 37 of 66 after it; the
   same on `1831815cc` (0 of 113, 17 of 47). Ranged shot spirits up to the Quake with a sphere in reach, then walked in. Now all ranged take spheres first in the storm's last 8 s, and the
   raid stops for one within 25 yd on this walk in too, as at the first Quake. Replayed: 33 bursts → 17.
4. **Casters with the stack until his sword** (`9175f6f64`). At 25n bursts on the tank fell from 5.9 to 4.4 a wave, on others they rose from 3.0 to 4.7; how many one burst hits stayed the same
   (28% on three or more). The soaker has 27 yd to catch them before the middle camp, 37 before the stack. So the camp by the middle waits for the raid's return from his sword, which normal never has.

**Why anybody walks:** out of the storm, a median 5 yd less than before. At 25n casters cross with the stack again, 54 yd, not 32.

**Next pulls must show** (30 a size, `--window`):

| Figure | Now | Aim | Out |
|---|---|---|---|
| 25h, dead in the storm in its first 8 s | 17 in 23 winters | 5 | over 17: 2 |
| 25h, hit by it three times or more in those 8 s | 66 | under 30 | over 66: 2 |
| 25h, spheres burst in the second winter | 42 of 184 | under 12% | over 25%: 3 |
| of those, after the Quake | 37 of 66 | under 1 in 4 | |
| 25h, Ice Burst dead there | 41 | 15 | |
| 25h, puddle dead there | 4 | 4 | over 8: 2 |
| 25h, into Raging Spirits by the Quake | 6.3M | 8M | under 5.8M: 3 |
| 25h, dead to Soul Shriek within 40 s of the second Quake (the stop for a sphere keeps raiders there longer) | 17 | 17 | over 22: 3 |
| 25h, second winter deaths each | 3.9 | 2.5 | |
| 25n, bursts on three or more | 344 | 175 | |
| 25n, Spirit Burst dead a wave | 1.24 | 1.03 | over 1.24: 4 |
| 25n, bursts on a tank | 54% | 65% | |

Item 1 has no limit: it only does what round 67 meant.

**Reader:** `--aims` counts spheres burst before and after the second Quake and the members the storm hit three times or more.
**Places to check** (z 840.857; used only by the second winter): pile (478.19, -2073.65), (465.85, -2081.97), (465.85, -2167.35), (478.19, -2175.67), its tank 5 yd further out: (475.96, -2069.17),
(462.54, -2078.22), (462.54, -2171.10), (475.96, -2180.15); groups (489.64, -2072.50), (476.62, -2077.89), (476.62, -2171.43), (489.64, -2176.82), on the pile's side (468.56, -2083.60), (459.13, -2094.07), (459.13, -2155.25), (468.56, -2165.72) and, across from the pile, (508.80, -2070.91),
(494.71, -2071.40), (494.71, -2177.92), (508.80, -2178.41); free tank aside (465.76, -2127.97), (467.91, -2137.66), (467.91, -2111.66), (465.76, -2121.35).
**Shared code:** none. No new probe.
**Question:** 440's edge stand from 43 to 40% needs no living Val'kyr, but siphoners aren't shot (463), so at 25h one lived in all 43 second winters and the raid starts 10 yd from the
middle. At 25n 46 of 60 start from the edge, 29 yd out, and nobody dies in the storm. May the raid go there with only siphoners alive? Recommended only if
the storm still kills over 5; it replaces round 67's question about waiting 28 yd out.

## Round 70 (Bloodlust back in the second Val'kyr wave)

**Read:** 30 pulls a size on `5149ee4bc` (window 268) against `2ec4d1f28` (window 267), both with round 68's reader. A small build of its own, no lane.

**Verdict on round 68** (25h):

| Figure | Before | Now | Limit | |
|---|---|---|---|---|
| He loses in a first window after the sword, with / without one | 4.2% | 5.7 / 3.6% | aim 5.5 | met, but only 8 of 30 pulls had it |
| 70% reached | 3:05 | 2 s earlier | | the pull's Bloodlust buys nothing |
| Damage a second in phase two | 130k | 115k | | out |
| Second winters begun with 20 or more alive | 19 (17 on `1831815cc`) | 13 | out under 13 | at the limit |
| Dead to Infest in phase two | 64 (87) | 114 | out over 110 | out |
| Dead in the second full wave | 1.08 | 0.88 | out over 0.75 | no worse: the 0.13 the limit rests on was luck |

**The change:**

1. **Bloodlust in the second wave** where the carriers' health asks for it (25h), by the rule of r58, inside r68's structure: one shaman, the next one in the first window
   after a return or before the Berserk, long damage cooldowns kept for that. 25n and 10-man keep the pull's.
2. **The lift before Infest stays.** 142 raiders under 60% got a healer, 18 were still under it at the hit. Infest deaths rose with the slower waves, so it is judged again with Bloodlust back.

**Next pulls must show** (30 at 25h, `--window`, with round 69's):

| Figure | Now | Aim | Out |
|---|---|---|---|
| Bloodlust in the second wave, of the pulls that reach it | 0 | 90% | |
| Dead to Infest in phase two | 114 | 60 | over 87: the lift |
| Damage a second in phase two | 115k | 130k | |
| Second winters begun with 20 or more alive | 13 | 19 | |

**Places, shared code, probes:** none new; `lk.lustplace` has 4 to 6 more.

## Round 71 (463's round three: hunters, mages and warlocks apart from the pile in phase two)

**Read:** no new pulls; 30 a size on `5149ee4bc` (window 268) with this round's three reader lines, for the "before". The plan is
`plans/the-lich-king-r65-positions.md`, "The move, if you want it all the same"; it advises against it, the user keeps it (471).

**Verdict on rounds 69 and 70:** in round 72.

**The change** (one code path for every size and difficulty; "the seven" are the hunter, mage and warlock dealers, however many there are):

1. **Their place:** all at (238, 30), seats 1 yd apart, within 2 yd. A puddle on it: (281, 30), else slid up to 20 yd; back once it is clear. Healers, shamans, shadow priests
   and moonkins stay in the pile. From 43%, at the edge, everybody stands as before.
2. **Always in the healers' reach:** a place counts only within 34 yd of the camp, and with none they stand in the pile. The plan's fallback alone breaks this: (281, 30) is 38.9 yd
   from the camp at (150, 12), and heals, the lift before Infest and the heals over time all end at 38.5. From (238, 30) the three camps are 22, 27 and 32 yd off. So nothing
   in the heals themselves had to change.
3. **The step in:** with him out of reach of the seat, a bot standing in his reach and within 36 yd of the camp stays there and casts; any other walks to 2 yd inside
   his reach on the line to its seat, and back once the seat reaches him. Not while its target is a Val'kyr, on a circle walk or with a spell home due. After the called Val'kyr they walk as before.
4. **Defile on one of them:** it runs toward the middle, off the pile, 12 yd clear of everybody. Running along the ring instead is no better in the replay (25h +1.3k a second for +1.4k, 25n -0.6k
   for -0.4k), so the plan's rule stays. When the target can't run, they spread round their own place.
5. **The circle** at (241, 32), at the second place (281, 30). The walk in goes winter, circle, 3 yd to the seat. The third camp's (125, 30) is gone.

6. **A leftover Shambling** in phases two and three is now shot by ranged within 30 yd plus both combat reaches (33.5), as spirits are, not within 30. From (238, 30) its tank's spot is
   on the edge of 30: in phase two at 25h on `5149ee4bc` 37% of a Shambling's time was within 30 yd of that place and 94% within 33.5, but it lives only 1.6 s a pull there.
   A leftover Raging Spirit (21.5 s a pull) was within 33.5 yd for 69%. Farther ones they leave to the pile and shoot him.

**Why anybody walks:** out of a puddle on the place, after the called Val'kyr, in to him. Replayed: 21 s more a pull for the seven together at 25h.

**Next pulls must show** (30 a size, `--window`; the first three rows are the new lines, 12 or more alive):

| Figure | `5149ee4bc` | Before (`3877c84c9`) | With it (`bdce08680`; `c534348a3`) | Aim | Out |
|---|---|---|---|---|---|
| 25h, dead to Infest in phase two: the seven / the others | 40 / 74 | 27 / 48 | **45** / 92; **36** / 66 | no more | the seven over 5 more than Now |
| 25h, healers within 38.5 yd of one of the seven as it lands; fewer than 3 | 4.7; 2% | 4.7; 2% | 4.7; 3%, both | 4.3; 6% | under 3.8 |
| 25h / 25n, they walk, of their time on foot | 11 / 12% | 10 / 12% | 11 / 11%; 10% | 12 / 13% | |
| the same, seconds a pull together | 204 / 147 | 191 / 146 | 180 / 140; 180 | 225 / 161 | over 300 at 25h |
| 25h, one of them deals a second: on him / Val'kyrs / the rest | 6.7k / 9.6k / 0.4k | 6.9k / 9.9k / 0.4k | 7.1k / 8.7k / 0.6k; 7.1k / 8.9k / 0.6k | +0.2k together | under Now by 1k |
| 25n, the same | 4.9k / 3.3k / 0.3k | 4.9k / 3.3k / 0.3k | 5.5k / 2.9k / 0.3k | no less | |
| their time on a place apart (`p2 apart`) | 0% | 0% | 98%; 99% | over 50% | |
| 25h, warlocks carried and called for `reach` | 16 of 75 | 10 of 69 | 5 of 64; 2 of 70 | 25 | |
| 25h, others hit as a Defile lands | 0.03 | 0.03 | 0.06; 0.04 | 0.1 | over 0.3 |

Read the seven's damage against Now, not against `5149ee4bc`: that build had no Bloodlust in a wave. Infest deaths at 25n are 0 on `5149ee4bc`, so only 25h judges them.
The round goes back out as one commit; the reader lines stay.

**Verdict: out** (`840ead958`, merged as `fa6d0178e`), by its first limit (471) in both windows, 273 and 274. Standing apart they deal 0.6k to 0.8k a second less at 25h, all of it on the
Val'kyrs, and Infest kills more in the pile too, though as many healers reach both. 25n: 17 and 15 kills, 19 before.
Window 276 without the round (`fa6d0178e`): Infest killed 45 / 85 again, so its deaths swing that much by chance (64 to 137 in all, windows 267 to 276) and the limit proved nothing. The round
stays out for the damage: 17.2k a second each again, 9.6k on the Val'kyrs; 25n back at 19 kills.

**Reader:** `--aims` and `--window` have three lines, on older traces too: Infest deaths of the seven and the others with the healers in reach, their walking, their damage by target.
**Places to check** (z 840.857): (487.73, -2150.10), seats within 2 yd of it; the circle (488.12, -2152.65). (509.35, -2154.11) was checked in round 60.
**Shared code:** none. No new probe; `lk.stack` has `p2 apart N` and a ` reach` at its end.
**Question:** none.

## Round 72 (the Defile after his sword, 25h phase three)

**Read:** 30 pulls at 25h on `3877c84c9` (window 271, rounds 69 and 70 in, 71 not), 21 of them in phase three; 25n's 30 for the verdict only.

**Verdict on round 69: stays.**

| Figure | Before | Now | Aim | |
|---|---|---|---|---|
| 25h, dead in the storm's first 8 s | 17 | 5 | 5 | met |
| 25h, hit by it three times or more | 66 | 13 | under 30 | met |
| 25h, spheres burst in the second winter | 42 of 184 | 20 of 175 | under 12% | met |
| of those, after the Quake | 37 of 66 | 8 of 48 | under 1 in 4 | met |
| 25h, Ice Burst dead there | 41 | 18 | 15 | near |
| 25h, puddle dead there | 4 | 1 | 4 | met |
| 25h, into Raging Spirits by the Quake | 6.3M | 5.8M | 8M | missed, at its limit; the spheres it pays for are gone, so it stays |
| 25h, dead to Soul Shriek within 40 s of the Quake | 17 | 17 | 17 | met |
| 25h, second winter deaths each | 3.9 | 2.7 | 2.5 | near |
| 25n, bursts on three or more | 344 | 161 | 175 | met |
| 25n, Spirit Burst dead a wave | 1.24 | 1.08 | 1.03 | near |

**Verdict on round 70: stays**, the lift before Infest too. Phase two's damage 115k → 127k a second (aim 130k), its Infest deaths 114 → 75 (aim 60, out over 87), second winters
begun with 20 or more 13 → 16 (aim 19), a later Bloodlust in 29 of 30.

**1. His tank dead with the raid up** (failure 7): 16 in 7 pulls, 10 before the Berserk. The other 6 are the Berserk's; the reader now splits them.

- 7 of the 10 fall within 13 s of a return from his sword, at 6 returns. He casts Defile within a second of it onto the stacked raid, which at the second and later returns also starts over the middle to
  its new camp. The target ran by the camp from before the crossing and towards the middle, so the puddle landed on the raid's way: whoever stood within 13 yd stepped off, waited out the
  cast and then walked round it.
- 13 such returns with 17 or more alive: half the healers were over at a median 6.8 s. His first swings land at 4-8 s, Soul Reaper's strike at 7-11 s. Later than 6 s his tank died in 5
  of 7, sooner in 1 of 6. Good landings went outward, (245°, 35.7) in one; bad ones across, (143°, 19.6), (39°, 20.1).
- The report's cause, healers walking, is true of every such return, so it does not tell the deaths apart. Its mend (a hold on `DueSpike`) can't work: `CanAnswer` gives a moving healer only
  instants, which it casts on the walk anyway.
- Two more (631_80, 11:22 and 11:52) had healers standing: a swing and Soul Reaper's strike 0.8 and 0.1 s apart, no save up. No heal answers that: the question below.

**2. Spirit Bursts** (failure 3), no change. 80 of the 89 dead before the Berserk had another burst within 8 s before, a median 0.6 s, 49 with no heal between: ten spirits wake within
5 s and one soaker catches few. He is named 1-2.7 s before the first descends and in place in time. Only 7 deaths fall within 13 s of a return, so the two failures do not share a cause.
A looser stack replayed: 0-14% fewer hits.

**The change** (phase three, every size and difficulty):

1. **The target runs off everyone's way** when more than half of those with a place (of the players only a tank) have 10 yd or more to it: to the nearest spot within 18 yd that is 12 yd or more from every
   raider's line to its place, away from the camp, 40 yd from the middle at most. None there: the old rule.
2. **The crossing is known first:** the tick picks the camp before the run spot (phase two too), and picks the spot again when the camp moves within 1 s of the cast,
   as well as the spread from a target that does not run.
3. **Who is clear in time walks on:** a raider whose own walk takes it 14 yd off the landing before the cast ends no longer stops for it. Not the soaker nor whoever walks a trap off.

**Why anybody walks:** nobody walks more; the target runs up to 18 yd, not 30. Replayed on those returns, raiders that go straight / wait / go round: 292 / 27 / 53 → 369 / 1 / 2; at first
returns 258 / 21 / 67 → 303 / 17 / 26.

**Next pulls must show** (30 at 25h, `--window`):

| Figure | Now | Aim | Out |
|---|---|---|---|
| Half the healers over after a return that crosses | 6.8 s | 5.5 s | |
| later than 6 s | 7 of 13 | 2 | over 40% |
| His tank dead within 13 s of one | 6 of 13 | 2 | 6 of 13 or more |
| His tank dead with the raid up, before the Berserk | 10 | 5 | |
| Spirit Burst dead a clean window, before the Berserk | 2.8 | no more | over 3.4 |
| Dead to a Defile in phase three | 0 | 0 | 3 |
| Others hit as one lands at a return | 0 in 42 | 0 | over 0.1 each |
| Puddle hits in the 32 s after a return's Defile | 37 in 42 | fewer | over 80 |

**Reader:** `--aims` and `--window` have a line on the returns the raid crosses at, and say how many burst and tank deaths come after the Berserk.
**Places to check:** none fixed; the run spots are picked live on accepted floor. Typical ones (z 840.857): (519.4, -2092.3), (488.8, -2092.9), (488.8, -2156.4), (521.6, -2157.0).
**Shared code:** none. No new probe.
**Verdict and the answer to the question:** in round 73.
**Question:** may a save (his own button or another's) go up in phase three when the forecast says Soul Reaper's strike will kill him? Today they wait there until after the strike, and 12 of
61 strikes killed him. Recommended, only for a strike forecast to kill; a yes changes the cooldown plan, a no leaves the deaths where a swing lands with the strike.

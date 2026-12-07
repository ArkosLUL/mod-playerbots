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

# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off. Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings` and `--infest`), tests in
`tools/botobs/tests/test_the_lich_king.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/the-lich-king.md`. Older rounds:
`history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Fight model** (builds `71cd04ca2`, `6fb528b18`, `3a80eba9f`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5). Ghouls spawn
  beside him (155-205°, 20-24 yd) at 10 s then every 30 s; Shamblings spawn in
  front of him among the raid (2-18 yd from C) at about 0:16 and 1:16 (the
  second 60.4-61.1 s after the first). Each is in zone combat from its spawn,
  passive 5 s, then attacks its top threat, else a random non-tank (core
  `boss_the_lich_king.cpp` `StartMovementEvent`). A ghoul wave emerges about
  5 s before each Shambling.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. With
  every DPS on him the raid takes him to 76-79% by 1:20 at 25n (about 230k
  raid DPS) and 86-93% at 25h.
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second; its Shockwave cone follows its victim.
- Infest lands at about 0:07, 0:30, 0:52 and 1:15. At 25h the first two clear
  (median 4-5 s), the third leaves a third of the raid dying under it with the
  lowest healer still at about 67% mana (throughput, not mana); the holder and
  the free tank fall around it (the free tank often holder by 1:21), then his
  melee and the ghouls finish the raid: wipes 1:22-2:33, never out of phase
  one.
- At 25n phase one holds to the first winter (1:44-2:05) with both Shamblings
  alive in all 60 cases on `3a80eba9f` (the plague doesn't kill them) and 5-12
  ghouls; the free tank dies under them on its forced walk to the spirit spot
  (7°, 62) beside the tank cluster, then Shamblings and Raging Spirits kill
  the cluster: wipes 2:39-4:45, phase two rarely.

**Compositions on `3a80eba9f`** (10 pulls each, all wipes, 0 of 10 clean):

| | 25n | 25h |
|---|---|---|
| A | 2:43-3:14; Shambling 109, Shockwave 68, Raging Spirit 64 | 1:29-2:21; Infest 135, ghouls 63, Shambling 53, his melee 53 |
| B | 2:45-3:16; Shambling 89, Raging Spirit 68, Shockwave 62 | 1:22-2:19; Infest 104, his melee 72, ghouls 51 |
| C | 2:39-4:45; Shambling 84, Raging Spirit 78, Shockwave 66 | 1:36-2:33; Infest 110, his melee 69, Shambling 63 |

**Open failures**, ranked by deaths over the 60 pulls on `3a80eba9f`:

1. Shamblings: melee 443, Shockwave 272; at 25n in the first winter, every
   Shambling still alive there (r3 kill order).
2. Infest at 25h: 349 (third cast onward).
3. First-winter Raging Spirits at 25n: melee 210, Soul Shriek 63.
4. His melee: 194 at 25h, the holder among them; 48 at 25n.
5. Drudge Ghoul melee: 164 at 25h, 34 at 25n.

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first,
  holds its taunt off ghouls while one emerges, picks its own Shambling first.
  Verdict: works in all six comps (Shambling deaths before the first winter
  from 98 over six pulls to one or none in 26 of 30 25n pulls).
- r2: the free tank taunts and picks a Shambling in its emerge's last 1.5 s
  (`emerge`), and spares ghouls its taunt 55.5-63 s after the last Shambling
  appeared. Verdict: works at 25n A, B, C (54 of 60 first on a tank, early
  deaths in 2 pulls against 5) and for 25h's first Shambling (28 of 30); 25h's
  second goes to a non-tank in 17 of 30 once the free tank is dead or holder.
- r3 (decision 11): DPS kill each held Shambling, lowest first, ranged within
  30 yd; a per-Shambling threat brake (`lk.addbrake`); every non-holder off him
  at 72% while a Shambling lives (`lk.line`). Verdict: pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (reasoned in r2, never pulled): the 3 s
  aura fades first, and a taunt only matches top threat, so healing threat
  retakes it before the free tank hits it.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off, loop order,
two tanks only (7), four healers at 25 unless a fifth is shown necessary,
druids Innervate healers (8), DPS kill each Shambling once the add tank holds
it, him above 70% while one lives (11, in since r3).

**Open questions:** none.

**Watch next:**

- r3: `--shamblings` DPS on each Shambling from about 0:22 and 1:22, each
  `gone` well before the first winter; `lk.line` only while one lives;
  `lk.addbrake` time per pull and the kill time tell how hard the threat cap
  binds. Over about 45 s a kill, next idea: Misdirection and Tricks of the
  Trade onto the free tank (bots aim both at the main tank today).
- Melee at the pile sit within the plague's 10 yd jump of ghouls: watch
  Necrotic Plague deaths and `--plague` `emergency` cures.
- 25h Infest: the healers keep mana but clear too slowly. Next ideas, before
  any fifth healer: heal the member nearest 90% first, healer idle time
  (priests' wands), tank buttons while the holder is under it.
- Raging Spirits in the first winter (25n), once Shamblings no longer kill
  the cluster.

## Round 3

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

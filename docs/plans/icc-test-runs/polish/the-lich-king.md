# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off. Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings`), tests in
`tools/botobs/tests/test_the_lich_king.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Fight model** (from round 1's six pulls, build `71cd04ca2`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5). Ghouls spawn
  beside him (155-205°, 20-24 yd) at 10 s then every 30 s; Shamblings spawn in
  front of him among the raid (2-18 yd from C) at 15 s then every 60 s. Each
  emerges 5 s later onto its top threat, else a random non-tank, and keeps the
  top (core `boss_the_lich_king.cpp` `StartMovementEvent`, line 498). A ghoul
  wave emerges about 5 s before each Shambling (0:16 and 0:21, 1:16 and 1:22),
  so a taunt spent on a ghoul is on cooldown when the Shambling lands.
- A Shambling's swing on a non-tank is 30-78k: one or two kill. Its Shockwave
  cone follows its victim, so a Shambling loose in the raid also kills the
  people near that victim.
- First winter at about 2:00 (25n); 25h never reached it.
- What kills raids now: Shamblings on non-tanks, then the first winter's
  Raging Spirits (25n), Infest (25h) and his melee once the holder dies.

**Compositions on `71cd04ca2`** (one pull each, all wipes):

| | 25n | 25h |
|---|---|---|
| A | 3:13, 32 deaths, reached phase two; Raging Spirit 15, Soul Shriek 9, Shambling 4 | 1:50, 33; Infest 14, Shambling 9, ghouls 5 |
| B | 2:43, 31, first winter; Shockwave 13, Raging Spirit 8, Shambling melee 7 | 2:04, 31; his melee 8, Infest 8, Shambling 13 |
| C | 2:28, 32, first winter; Shambling melee 19, Shockwave 9 | 1:33, 31; Shambling 24, his melee 5 |

**Open failures**, ranked by deaths over the six pulls:

1. Shamblings on non-tanks: melee 54, Shockwave 44. Round 1 fix, unread.
2. First-winter Raging Spirits: melee 25, Soul Shriek 9 (25n, mostly A).
3. Infest at 25h: 22.
4. His melee: 21, mostly after the holder died; 25h C lost a melee DK to
   him at 0:13.
5. Drudge Ghoul melee: 9 (25h).

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers (whole fight;
  the resolver hands healers him outside the winters), no Army of the Dead
  in phase one and the winters; the free tank taunts Shamblings first, holds
  its taunt off ghouls while a Shambling emerges, and picks its own Shambling
  first. Verdict: pending.

**Ideas tried and rejected:** none.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md` (zone buff off, loop order).

**Open questions:** none for the user.

**Watch next:**

- Deaths in a Shambling's first seconds (random non-tank before the taunt
  lands). If they stay, a taunt or ranged pull during the 5 s emerge is the
  next idea; it changes the documented "taunt each emerged add".
- Shamblings alive into the first winter (84-96% at 2:00 in 25n C): their
  Shockwave in the winter tank cluster. If those deaths show once phase one
  holds, ask the user whether DPS kill Shamblings in phase one instead of
  leaving them to the plague.

## Round 1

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

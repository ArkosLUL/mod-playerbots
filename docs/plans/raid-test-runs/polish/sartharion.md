# Polish log: Sartharion (25N, three drakes)

Trace slug `sartharion`, raid `os`, DC scenario `os-sartharion`: dropped on the platform's south floor
at (3236, 500), 52 yd from him; DC engages him on the main tank; every trash entry despawned (his engage
calls in every creature within 500 yd); all three drakes up, the hard mode. A wipe despawns the drakes
still alive or killed in the pull and respawns them 20 s later. Comps: 25 3 tanks, 5 healers, a hunter;
10 2 tanks, 3 healers, a hunter. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--waves`,
`--corridor`, `--drag`, `--offtank`, `--realm`, `--targets`, `--windows`, `--defensives`,
`--portal`, `--tankheal`, `--drakebreath`, `--loose`, `--deaths`), tests in
`tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions:
`docs/raids/obsidian-sanctum/sartharion.md`. Older rounds: `history/sartharion.md`.

## State

Done rule: 8 of 10 clean kills per roster design at 25n, then the 10n check. The report counts a
kill whatever the drake count: confirm three drake landings in `--offtank` (a `Tenebron`, `Shadron`
and `Vesperon spot` anchor each) for each counted kill.

**Fight model (windows 80-81).** Drag settles by 0:10. Drakes first take damage at Tenebron
~0:40, Shadron ~1:14-1:18, Vesperon ~2:12-2:17; Gift of Twilight ~1:30 sends the squad (17 DPS, 2
healers, the second off-tank) into the realm, mostly back within 10-15 s now. Waves at 20 s, then
every 25 s. What kills the raid: the main tank dies (Flame Breath 15-30k with Power of Shadron, his
melee 12-28k, ~38k health under Power of Vesperon), almost always while every healer is out of his
range, then Sartharion turns on the raid (`--loose`): Flame Breath, his melee and Cleave are 516 of
the ~900 deaths. Tenebron's first breath (~0:50) lands in the ranged/healer line nearly every pull.

**Composition status, build after 67df0b13c (r1, window 81, 29 pulls):** A 3/10 clean (os1, os4,
os19), B 1/10 (os8; os14 reset), C 3/9 (os9, os12, os30, all deathless; os15 never set up: Obspaf
recorded as healer with dps talents). Median deaths 31. Every kill had all three drakes land.

**Open failures, ranked:**

1. Main tank dies out of heal range (Q1). 21 of 23 first deaths with every platform healer past
   40 yd (42-57 yd), 17 inside a wave (11 left, 6 right). By design: a wave puts him on 513 / 490
   and the healers on 551 / 535.5.
2. Tenebron's wave fallback is the raid line (Q2): his first breath hit the raid in 27 of 29 pulls,
   394 hits, 29 killed; 25 with the off-tank on `Tenebron corridor` (3249.85, 535.5 or 551).
3. Area taunts swing Sartharion (fixed r2): 6 swaps onto a non-main tank in 4 pulls (Challenging
   Shout 4, Roar 2); os28's at 1:26.6 turned him north and his breath killed 13 at 1:29.
4. Pull swap: A's resto druid casts Wild Growth at 0:00.75 and is one-shot by his melee at 0:02
   walking north past him at X 3236, 5 of 10 A pulls; os21 (C) lost its threat to ranged at 0:11, he walked
   16 yd off his spot and breathed 13 dead at 0:18.
5. Fissure drift: a fissure counts for 10 s though it blasts at 5.1 s; the stacked line steps east
   each time. Between waves every healer was out of the main tank's range 197 of 2797 s (117 s with
   all of them east of the line's band).
6. Realm churn: os6, one bot entered and left every ~200 ms from 2:55 (476 visits): worth entering
   (Gift or Torment) with no add visible inside.
7. Off-tank under two drakes when Vesperon lands before Shadron dies (w80 A); not re-checked.

**Fixes in place:**

- r1 portal walks go onto the portal. Confirmed: exit waits over 3 s A 30 visits / 111 s, B 1 / 3 s,
  C 40 / 234 s over 10/10/9 pulls, against 829 / 184 / 956 s in one pull each in w80.
- r1 shifted bots skip the opener. Confirmed: one hold and one free per damage dealer in all 29.
- r2 area taunts (Challenging Shout, Challenging Roar) zeroed for assist tanks on the platform
  within 10 yd plus the 2.66 yd leeway plus his reach (+2, 32.66 yd) of him, Righteous Defense when
  its ally is his victim. Verdict pending.

**Tried and rejected:** none yet.

**User answers in force:**

- Q1 (2026-11-29, yes): under a left wave two healers take the main tank's gap (Y ~508, X 3240-3250; navprobe:
  on mesh, settled Z 58.73-58.74), the rest stay; right waves stay split; and the main tank spends a
  defensive at each split while Shadron or Vesperon live.
- Q2 (2026-11-29, yes): Tenebron's tank spot moves to (3266, 561) (navprobe: on mesh 0.26 yd, settled Z 58.48),
  its right-wave fallback (3266, 535.5) (0.10 yd, Z 58.62).

**Open questions:** None.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A.

## Round 2 (window 81, build after 67df0b13c)

Read `window81-sartharion.md` (session scratchpad `window81/window81/`) and all 29 traces with the
reader (`--windows --offtank --portal --loose`, then the new sections), `postmortem.py --death`,
`--probes`, `--threat 28860` and scratch scans of snapshots, `dmg`, `heal` and `cast` rows.

**Deaths by mechanic:** Flame Breath 220, his melee 211, Cleave 85, Shadow Breath 39, Twilight
Shift 36, Vesperon 18, Shadron 14, Tenebron 10, Lava Blaze 10. Per pull: the main tank dies (first
death median ~2:30, 0:59 to 9:36), the rest of the raid within 20-60 s of it; early 2-4 dead to
Tenebron at ~0:50 in 12 pulls; a healer at 0:02 in 6.

**r1 verdict:** both fixes confirmed (State). Entry walks over 3 s remain (3-15 s, waves and fissure
steps on the way); the "never in" ones are walks a realm call or the wipe ended.

**Picked: the wipe chain.** `--tankheal` on every pull: 21 of 23 first main-tank deaths with every
healer on the platform out of range (os11 0:58.9 nearest 47 yd; os28 1:45.4 45 yd; os5 1:39.5
47 yd), 17 inside a wave. In the 10 s before each death he took 29-78k and got 4-47k effective
healing. Between waves he is 35 yd from the line, but the line drifts:
in os22 three fissures stepped every healer east to X 3256-3266 (`sartharion avoid twilight fissure`
moves at 60.5, 83.2, 93.7 s), 41-65 yd from him, and `SartharionRaidHoldAction` keeps X while a
wave is up and while the spent fissure still stands. Root cause is the layout: plan change, Q1.

**Fixed: area taunts.** `--loose` now counts any target but the main tank. os28 1:26.613 the
off-tank (warrior, on Shadron) cast Challenging Shout; Sartharion switched to him at
1:28.65, faced 90°, and his Flame Breath (cast 1:27.37) killed 13 on the raid line at 1:29.37. The
same in os16 (1:53), os22 (1:21, 1:25) and os3 (bear, Challenging Roar 1:20, 1:22). Cause:
`SartharionOffTankBossMultiplier` zeroes a Taunt-family action only when its target is the boss,
and an area taunt targets the bot's own target; Challenging Shout 1161 and Roar 5209 hit within
10 yd plus the caster's leeway (`Spell.cpp:1401`, `GetLeewayBonusRadius` 2.66 yd for any player
at run speed, moving or not) plus the enemy's combat reach (`effectiveRange += GetCombatReach()`),
30.66 yd for him. Shouts from Shadron's spot landed at 30.47 (os22) and 30.51 yd (os28) and missed
at 30.77 (os1) and 30.79 (os4). Fix (`SartharionMultipliers.cpp`): for an assist tank on the
platform the two shouts are zeroed within 10 + leeway + his reach + 2 yd of him (the lane's first
cut left the leeway out, 30 yd, which missed both 30.5 yd shouts; caught in review), Righteous
Defense when its ally (`current target`'s victim) is his victim.

**Not picked, independent:** Tenebron's breath (Q2). `--drakebreath`: 67 casts hit someone besides
the off-tank, 586 hits, 36 killed; Tenebron's first, 0:45-0:51, in 27 of 29 pulls. os3: right
wave at 45.3 s, the off-tank walks to (3249.85, 535.5), Tenebron lands at ~49 s and follows, breath
at 50.4 s; at 64.8 s the off-tank leaves for Shadron's spot with Tenebron trailing, and the 1:08
breath hits the line's west end. `OffTankAnchor` (`SartharionDrakes.cpp:178-196`) keeps the spot's
X and takes `SafeCorridorY`, the raid's, by design.

**Reader:** `--tankheal` (each main tank death, the `haz` wave live at it, the nearest unshifted
healer), `--drakebreath` (Shadow Breaths besides the off-tank, his anchor, kills within 500 ms),
`--loose` off the main tank; all three in `SUMMARY` (os28's summary 2.2 KB). Tests in
`test_obsidian_sanctum.py`.

**Next window should show:** no stretch in `--loose` on a non-main tank before the main tank dies,
no Challenging Shout or Roar from an assist tank on the platform within 32.66 yd of him, Shadron's
spot included (`--vetoes` shows `sartharion
off-tank boss lock` on them), no raid breath while the main tank holds him. Kill rate will not move
on this alone: Q1 and Q2 carry the wipes.

**Q1 (plan): keep the main tank healable through waves?** Each wave (~11 s of every 25) puts him on
his own gap (Y 513 left, 490 right) and the healers on the raid's (551 / 535.5), 47-54 yd apart
against 40 yd of heal range; 21 of 23 first main-tank deaths had every healer out of range, and
the raid dies once he does. Options: (a) under a left wave the healers take his gap, Y ~508 at
X 3240-3250, 20-28 yd from him and outside both of Sartharion's cones; nothing safe reaches his
right hold, so right waves stay split; (b) he spends a defensive at each split while Shadron or
Vesperon live, rather than waiting for Shadron at 50%; (c) keep it. (a) leaves the off-tank's drakes
unhealed for the left waves, so two healers could follow him and the rest stay. Recommended: (a)
with two healers, plus (b).

**Q2 (plan): move Tenebron's tank spot east?** His spot (3249.85, 563.4) clears neither wave
pattern, so every wave parks the off-tank at that X on the raid's corridor Y, inside the
ranged/healer line, and Tenebron's first breath hit the raid in 27 of 29 pulls (394 hits, 29
killed). Options: (a) move the spot to (3266, 561): it clears the left wave, and the right-wave
fallback (3266, 535.5) is 9 yd east of the line with the drake breathing south, away from it; (b)
keep the spot and send only the wave fallback to X 3266; (c) keep it. Recommended: (a), after a
navprobe check of (3266, 561) (inside the swept 520-566 floor band).

**Shared code touched:** none (Sartharion multiplier, reader, test, docs).

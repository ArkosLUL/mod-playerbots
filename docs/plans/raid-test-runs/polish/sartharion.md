# Polish log: Sartharion (25N, three drakes)

Trace slug `sartharion`, raid `os`, DC scenario `os-sartharion`: dropped on the platform's south floor
at (3236, 500), 52 yd from him; DC engages him on the main tank; every trash entry despawned (his engage
calls in every creature within 500 yd); all three drakes up, the hard mode. A wipe despawns the drakes
still alive or killed in the pull and respawns them 20 s later. Comps: 25 3 tanks, 5 healers, a hunter;
10 2 tanks, 3 healers, a hunter. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--waves`,
`--corridor`, `--drag`, `--offtank`, `--realm`, `--targets`, `--windows`, `--defensives`,
`--portal`, `--tankheal`, `--wavecover`, `--drakebreath`, `--loose`, `--deaths`), tests in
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
range, then Sartharion turns on the raid (`--loose`): Flame Breath, his melee and Cleave (his victim
plus the 9 nearest within 10 yd of it) are 516 of the ~900 deaths. Tenebron's first breath (~0:50)
landed in the ranged/healer line nearly every pull before r3.

**Composition status, build after 67df0b13c (r1, window 81, 29 pulls):** A 3/10 clean (os1, os4,
os19), B 1/10 (os8; os14 reset), C 3/9 (os9, os12, os30, all deathless; os15 never set up: Obspaf
recorded as healer with dps talents). Median deaths 31. Every kill had all three drakes land. No
pull yet of r2 or r3.

**Open failures, ranked:**

1. Main tank dies out of heal range. 21 of 23 first deaths with every platform healer past 40 yd,
   17 inside a wave; `--wavecover` baseline: no healer in range through any of 130 left and 139
   right waves, a button up in 25 of each. r3 builds Q1.
2. Tenebron's first breath on the raid, 27 of 29 pulls, 394 hits, 29 killed. r3 builds Q2.
3. Area taunts swing Sartharion (r2, unjudged): 6 swaps onto a non-main tank in 4 pulls.
4. Pull swap: A's resto druid casts Wild Growth at 0:00.75 and is one-shot by his melee at 0:02
   walking north past him at X 3236, 5 of 10 A pulls; os21 (C) lost its threat to ranged at 0:11, he
   walked 16 yd off his spot and breathed 13 dead at 0:18.
5. Fissure drift: a fissure counts for 10 s though it blasts at 5.1 s; the stacked line steps east
   each time. Between waves every healer was out of the main tank's range 197 of 2797 s.
6. Realm churn: os6, one bot entered and left every ~200 ms from 2:55 (476 visits): worth entering
   (Gift or Torment) with no add visible inside.
7. Off-tank under two drakes when Vesperon lands before Shadron dies (w80 A); not re-checked.

**Fixes in place:**

- r1 portal walks go onto the portal. Confirmed: exit waits over 3 s A 30 visits / 111 s, B 1 / 3 s,
  C 40 / 234 s over 10/10/9 pulls, against 829 / 184 / 956 s in one pull each in w80.
- r1 shifted bots skip the opener. Confirmed: one hold and one free per damage dealer in all 29.
- r2 area taunts (Challenging Shout, Challenging Roar) zeroed for assist tanks on the platform
  within 32.66 yd of him, Righteous Defense when its ally is his victim. Not pulled yet.
- r3 Q1: under a left wave two bot healers take the main tank's gap (corridor note `gap`); the main
  tank spends a button at each split (right wave, or a left one nobody took the gap for) while
  Shadron or Vesperon live. Review: a player's healer counts toward the split, a healer past Y 532
  keeps going south. Not pulled yet.
- r3 Q2: Tenebron's tank spot (3266, 561), right-wave fallback (3266, 535.5); the off-tank's idle
  spot stays at (3249.85, 563.38). Not pulled yet.

**Tried and rejected:** none yet.

**User answers in force:**

- Q1 (2026-11-29, yes): under a left wave two healers take the main tank's gap (Y ~508, X 3240-3250;
  navprobe: on mesh, settled Z 58.73-58.74), the rest stay; right waves stay split; and the main tank
  spends a defensive at each split while Shadron or Vesperon live. Built r3.
- Q2 (2026-11-29, yes): Tenebron's tank spot moves to (3266, 561) (navprobe: on mesh 0.26 yd,
  settled Z 58.48), its right-wave fallback (3266, 535.5) (0.10 yd, Z 58.62). Built r3.

**Open questions:** None.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A.

## Round 3 (window 81 again, build after f84354390)

r2 is merged but no window has pulled it, so window 81 (r1's build) stays the newest data: no
verdict on r2. This round builds the two answered plan changes. Read `window81-sartharion.md` and
scanned all 29 traces with scratch scripts (left-wave band exits, his position and facing under
left waves, the off-tank's right-wave escapes, healer cover per wave), then the new `--wavecover`.

**Deaths by mechanic (w81, unchanged):** Flame Breath 220, his melee 211, Cleave 85, Shadow Breath
39, Twilight Shift 36. The chain per pull: main tank dead (median ~2:30) while every healer is out
of range, then the raid within 20-60 s.

**Q1 built: two healers take the gap under a left wave.** Evidence for the shape:

- Out of range: 128 of 135 left and all 149 right waves had a moment from 3.6 to 11 s with no
  healer within 40 yd of him; `--wavecover`: a healer in range throughout 0 of 130 left, 0 of 139
  right.
- Walk: healers leaving the home hold north (13 yd to clear the band) exit at median 2.0 s, p90
  2.8 s (655 exits); south to the gap is 20 yd, about 2.9 s plus the same reaction, against the
  wave reaching X 3240-3250 at about 5.5-6.4 s (moves from 3.6 s at 10.5 yd/s).
- Cones: with him on the main tank under a left wave, a fixed (3245, 508) fell inside a widened cone
  in 314 of 3260 boss rows; os16 had him at (3231.6, 515.1) facing 192°, his Tail Lash cone over the
  gap's east half. So the spot is the first of X 3245/3240/3250 by Y 508/512/504 outside both
  cones, re-picked only when the healer's own spot turns unsafe.
- Cleave is not victim-only: 56909 has 10 chain targets, DefenseType melee, so `Spell.cpp:2204`
  takes the nearest within 10 yd of his victim in his front 180°. The gap is 19-29 yd from the main
  tank, clear of it.

Code: `SartharionTsunami.cpp` `TankGapHealers` (bot healers on the platform, non-squad first, then
guid, `min(2, n - 1)`), `TankGapSpot`, `TankGapFor` (cached per bot and ms), `SafeCorridorY`
returns the gap Y and notes `gap`, `CorridorHoldX` carries its X into `sartharion tsunami
corridor` and `sartharion raid hold`. Only a healer still on the home hold (Y ≤ 537.5) turns south.
Review fix: one past the band's middle line (Y < 532) keeps going even when a death or realm entry
unassigns it or every spot is in a cone (it used to turn back north through the band), and `n`
counts a player's healers, one standing in the gap filling a slot.

**Q1 built: a button at each split.** `MainTankCooldownWindowOpen` also opens on `MainTankSplit`
(his own wave reading right, or left with no assigned healer taking the gap) while Shadron or
Vesperon is alive (`VesperonGone` added beside `ShadronGone`). The trigger fires at the split's
start and `NextTankDefensive` answers `covered` while one runs. A human main tank gets the call with
"the wave keeps the healers out of range".

**Q2 built: Tenebron's spot (3266, 561).** It clears every left line (11 yd off 572), so left waves
leave him there; a right wave walks him to (3266, 535.5). Timing check: from the old spot's Y 563.4
the off-tank cleared the right band in 127 of 127 waves, median 3.27 s, max 3.88 s; the new spot is
21.5 yd inside it and the wave reaches X 3266 at 4.7 s. The idle spot with no drake down stays at
the old (3249.85, 563.38) (`OFFTANK_IDLE_SPOT`), where a Lava Blaze on the home hold is inside his
30 yd taunt; the landing node walks him the 16 yd 3 s before Tenebron touches down 17 yd west of
him.

**Reader:** `--wavecover` (per wave side: a healer in range of the main tank from 3.6 to 11 s, a
button aura on him, the uncovered waves, his death in one), in `SUMMARY`, capped at five listed
waves plus every fatal one; os10's summary 2.7 KB. Test in `test_obsidian_sanctum.py`.

**Next window should show:**

- `--corridor`: `gap 508.0` (or 512/504) holders, two per 25-man pull, two at 10 outside the realm.
- `--wavecover`: a healer in range throughout on nearly every left wave (was 0 of 130), a button
  up on most right waves before Shadron's latch (was 25 of 139); main-tank deaths no longer inside
  left waves.
- `--drakebreath`: no Tenebron breath on the raid at ~0:45-0:51 (was 27 of 29), anchor `Tenebron
  spot` through left waves.
- No Flame Tsunami hit on a `gap` healer or on the off-tank leaving (3266, 561).
- r2: no `--loose` stretch on a non-main tank before the main tank dies.

**Shared code touched:** none (Sartharion jobs and actions, reader, test, docs).

# Polish log: Sartharion (25N, three drakes)

Trace slug `sartharion`, raid `os`, DC scenario `os-sartharion`: dropped on the platform's south floor
at (3236, 500), 52 yd from him; DC engages him on the main tank; every trash entry despawned (his engage
calls in every creature within 500 yd); all three drakes up, the hard mode. A wipe despawns the drakes
still alive or killed in the pull and respawns them 20 s later. Comps: 25 3 tanks, 5 healers, a hunter;
10 2 tanks, 3 healers, a hunter. Main tank: A and C a prot paladin, B a prot warrior. Reader
`tools/botobs/bosses/sartharion.py` (`--summary`; `--waves`, `--corridor`, `--drag`, `--offtank`,
`--realm`, `--targets`, `--windows`, `--defensives`, `--portal`, `--tankheal`, `--wavecover`,
`--drakebreath`, `--loose`, `--deaths`), tests in `tools/botobs/tests/test_obsidian_sanctum.py`.
Mechanics and decisions: `docs/raids/obsidian-sanctum/sartharion.md`. Older rounds:
`history/sartharion.md`.

## State

Done rule: 8 of 10 clean kills per roster design at 25n, then the 10n check. The report counts a
kill whatever the drake count: confirm three drake landings in `--offtank` (a `Tenebron`, `Shadron`
and `Vesperon spot` anchor each) for each counted kill.

**Fight model (windows 80-85).** Drag settles by 0:10. Waves at 20 s, then every 25 s (0:20, 0:45,
1:10, 1:35, 2:00 ...). Tenebron lands ~0:40, Shadron 1:13-1:18, Vesperon 2:11-2:15. Gift of
Twilight (Sartharion immune, +50% fire) cast at 1:30-1:35, again at 2:09-2:20 while Shadron lives;
the squad (17 DPS, 2 healers, the second off-tank) is in the realm ~1:30-1:46. Twilight Torment
(+75% fire and shadow taken) on every player 2:43-2:47 for ~10 s, again ~3:28 while Vesperon
lives. The main tank has ~31k health under Power of Vesperon; his Flame Breath is 15-16k median, up
to 33k in 1:15-1:40, his melee 9-11k, rising with each drake death. What kills the raid: the main
tank dies, then Sartharion turns on the raid (`--loose`): his melee, Flame Breath and Cleave are 926
of 1,193 deaths in w85.

**Composition status, build after 9d1285d56 (r3, window 85, 71 pulls over three jobs):** A 12 of 22
clean (17 kills), B 6 of 24 (7 kills), C 9 of 25 (12 kills). Clean kills per 10: w81 (r1) 3/1/3,
w84 (r2) 5/2/3, w85 (r3) 5.5/2.5/3.6. Every counted kill had all three drakes land. No pull yet of
r4 or r5.

**Open failures, ranked:**

1. Main tank dies, then the raid: he died in 45 of 71 pulls. First deaths in a Gift wave 12 (B 8),
   a Torment wave 7 (B 3, C 3), another wave 22 (14 after 4:00), no wave 4. r5
   builds Q3 for the first two; the rest is the watch item below.
2. Realm exit stuck: 72 Twilight Shift deaths in 18 pulls, squad melee calling the exit 8-12 yd off
   the portal and never walking. r4 fixes it.
3. Tenebron's first breath still sweeps the raid in 5 of 58 pulls (14-20 hit, 2 killed), and his
   ~1:08 breath hits 1-8 beside the off-tank in about 29.
4. Pull swap: Sartharion takes a healer or hunter pet at 0:01-0:03 in about 24 of 58 pulls; A's
   healer dies at 0:02 in 4 of 17.
5. Tenebron's melee kills a melee DPS at 0:36-0:57 (18 deaths, 15 of 71 pulls).
6. Fissure drift (a fissure counts for 10 s though it blasts at 5.1 s); a fissure in the main
   tank's gap moves both gap healers at the Gift wave (os23, 615_62_1795983377). Not counted.
7. Realm churn (w81 os6) and the off-tank under two drakes (w80 A): not re-checked.

**Watch (r5):** under r3 the Shadron latch spent his buttons on cooldown once Shadron died; Q3 drops
it, so after the last drake only the 25% button is left, and at 25% one melee kills him. If main
tank first deaths after 4:00 (14 in w85) rise over two builds, ask Q4: a button at each wave after
the last drake.

**Fixes in place:**

- r1 portal walks go onto the portal. Confirmed w81.
- r1 shifted bots skip the opener. Confirmed w81.
- r2 area taunts zeroed for assist tanks near him. Confirmed w85: no `--loose` stretch on a
  non-main tank in 58 pulls (was 6 in 4).
- r3 Q1 gap healers (two bot healers on the main tank's gap under a left wave). Confirmed w85:
  healer in range throughout 311 of 318 left waves (was 0 of 130).
- r3 Q2 Tenebron's spot (3266, 561). Mostly confirmed w85: first breath on the raid in 16 of 58
  (was 27 of 29), 2 killed (was 29).
- r4 Sartharion's portal use waits for the server's 7.78 yd sphere (`InOsPortalUseRange`), not
  the use box. Not pulled yet.
- r5 Q3 main tank buttons only at a wave under Gift of Twilight or Twilight Torment, or under 25%
  (`MainTankCooldownWindow`); replaces r3's split buttons and the Shadron-50% latch. Not pulled yet.

**Tried and rejected:**

- r3 split buttons (a button at each split while Shadron or Vesperon live): they went at
  0:20-1:10, where he takes the least, leaving none for the Gift and Torment waves. Replaced r5.

**User answers in force:**

- Q1 (2026-11-29, yes): under a left wave two healers take the main tank's gap (Y ~508, X 3240-3250;
  navprobe: on mesh, settled Z 58.73-58.74), the rest stay; right waves stay split. Built r3; its
  split buttons are replaced by Q3.
- Q2 (2026-11-29, yes): Tenebron's tank spot moves to (3266, 561) (navprobe: on mesh 0.26 yd,
  settled Z 58.48), its right-wave fallback (3266, 535.5) (0.10 yd, Z 58.62). Built r3.
- Q3 (2026-11-29, yes): the main tank spends its defensives at any wave while Gift of Twilight (~1:35
  wave) or Twilight Torment (~2:50 wave) is up, and at 25% health; this replaces Q1's split buttons
  and the Shadron-50% window. Built r5.

**Open questions:** None.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A. The main tank drops his
target while Gift of Twilight is up (Sartharion immune); he keeps the aggro.

## Round 5 (window 85 again, build after 9d1285d56)

r4 is merged but no window has pulled it, so window 85 (r3's build) stays the newest data: no
verdict on r4. This round builds Q3. Read `window85-sartharion-25n-job1.md`, then `raidtest.py
report --head 9d1285d56 --pulls 3` (71 valid pulls now, three jobs), and a scratch scan of all 71:
the main tank's `sartharion.wave` spans, Torment aura rows on him, Gift casts, his buttons and his
first death.

**Deaths by mechanic (71 pulls):** Sartharion melee 457, Flame Breath 236, Cleave 233, Twilight
Shift 72, Lava Blaze 40, Vesperon 37, Shadow Breath 29, Lava Strike 29, Shadron 24, Tenebron 18,
Twilight Torment 57988 4. The 13 pulls added since r4 change no picture: A 12/17/22, B 6/7/24,
C 9/12/25 clean/kills/pulls.

**Built: Q3.** Evidence for the shape, from the scan:

- Gift wave: B's warrior with no button up at 1:35 died at 1:39.5-1:41.1 in 7 pulls (os2 x2,
  os5 615_63_1795983379, os23 x3, os29 615_28; six had spent both on the splits, os5 kept Shield
  Wall but the gap healers closed his window); with Shield Wall at 1:35.5-1:35.9 he lived through
  the wave in all 4 (os8 x2, os17 615_101; os5 615_63_1795983196 died at 1:51, 3 s after it ran
  out).
- The window is readable from the platform: Torment shows as 58835 aura rows on the main tank
  (from 2:43.5-2:47.1), the Gift on Sartharion is what the squad already enters on. Of 71 pulls,
  143 waves before his first death met one: 86 Gift (1:35.0-1:36.6, a few 2:00-2:26), 57 Torment
  (2:50, one 3:40).
- His own wave lasts long enough to cast in: a left wave stays `left` for him 5.4 s median (p10
  5.3 s, 468 waves), a right one until it reaches him.

Change: `MainTankCooldownWindow` (`SartharionWindows.cpp`) is `low` under 25%, else `gift` or
`torment` while `ClassifyTsunamiWave` is not `none` and Gift of Twilight is on Sartharion or
Twilight Torment on him, else closed. `SartharionMainTankCooldownTrigger` and `CallHumanTanks`
read it, so a human tank gets the same call ("a wave under Gift of Twilight"). Gone:
`tankCooldownWindowOpen` and its `sartharion.tankcdwindow` latch, `MAIN_TANK_COOLDOWN_SHADRON_PCT`,
`MainTankSplit`, `TankGapCovered`, `VesperonGone`. `UnderTwilightTorment` now serves the realm
entry too.

**Reader:** the window is probed as `sartharion.mtwindow` (`gift`/`torment`/`low`/`none`, the main
tank's own note); `--windows` (in `--summary`) lists each window with the button that went up in it
or the one already running. Test in `test_obsidian_sanctum.py`.

**Next window should show:**

- `--windows`: a `gift` window at ~1:35 with a button (warrior Last Stand, paladin Divine
  Protection) and a `torment` one at ~2:50 (warrior Shield Wall; paladin none, his Divine
  Protection is on cooldown till ~3:35, Ardent Defender only).
- `--defensives`: no main tank button before the first Gift unless he fell under 25%.
- Main tank first deaths in a Gift wave well under 12 (B 8) and in a Torment wave under 7 (B 3);
  B's warrior through the 1:35 wave. If he still dies there with Last Stand up, the weakest-first
  order (shared `RaidTankDefensive`) spends Last Stand before Shield Wall: ask before changing it.
- r4: `--portal` with no "no walk" visit (was 58); Twilight Shift deaths near none (was 72).
- The watch item in State.

**Shared code touched:** none (Sartharion jobs, state and trigger, reader, test, boss doc).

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
Twilight (Sartharion immune, +50% fire) at 1:30-1:34; the squad (17 DPS, 2 healers, the second
off-tank) is in the realm ~1:30-1:46. Twilight Torment (+75% fire and shadow taken) ~2:43-2:46 for
~10 s. The main tank has ~31k health under Power of Vesperon; his Flame Breath is 15-16k median,
up to 33k in 1:15-1:40, his melee 9-11k, rising with each drake death. What kills the raid: the
main tank dies, then Sartharion turns on the raid (`--loose`): his melee, Flame Breath and Cleave
are 729 of 941 deaths in w85. His first deaths cluster at 1:39-1:53 (the Gift wave), 2:10-2:28
and 2:54-3:00 (Torment).

**Composition status, build after 9d1285d56 (r3, window 85, 58 pulls, one per pool plus a second
job):** A 10 of 17 clean (14 kills), B 6 of 24 (7 kills), C 8 of 17 (9 kills). Trend of clean
kills per 10: w81 (r1) 3/1/3, w84 (r2) 5/2/3. Every counted kill had all three drakes land. No pull
yet of r4.

**Open failures, ranked:**

1. Main tank dies in the acolyte windows: first deaths in 35 of 58 pulls, B 18 of 24 (10 at
   1:30-2:30), C 10 of 17, A 7 of 17 (none before 2:30). His buttons go on the first splits
   (0:20-1:10), so none is left under Gift or Torment; paladins survive the Gift wave on Ardent
   Defender (14 saves at 1:37-1:45 in 34 A and C pulls), the warrior has none. Q3.
2. Realm exit stuck: at least 51 of 71 Twilight Shift deaths (17 pulls) were squad melee that
   called the exit 8-12 yd off the portal and never walked. r4 fixes it.
3. Tenebron's first breath still sweeps the raid in 5 of 58 pulls (14-20 hit, 2 killed), and his
   ~1:08 breath hits 1-8 beside the off-tank in about 29.
4. Pull swap: Sartharion takes a healer or hunter pet at 0:01-0:03 in about 24 pulls; A's healer
   dies at 0:02 in 4 of 17.
5. Tenebron's melee kills a melee DPS at 0:36-0:57 (15 deaths, 13 pulls).
6. Fissure drift (a fissure counts for 10 s though it blasts at 5.1 s); a fissure in the main
   tank's gap moves both gap healers at the Gift wave (os23, 615_62_1795983377). Not counted.
7. Realm churn (w81 os6) and the off-tank under two drakes (w80 A): not re-checked.

**Fixes in place:**

- r1 portal walks go onto the portal. Confirmed w81.
- r1 shifted bots skip the opener. Confirmed w81.
- r2 area taunts zeroed for assist tanks near him. Confirmed w85: no `--loose` stretch on a
  non-main tank in 58 pulls (was 6 in 4).
- r3 Q1 gap healers (two bot healers on the main tank's gap under a left wave). Confirmed w85:
  healer in range throughout 311 of 318 left waves (was 0 of 130).
- r3 Q1 split buttons. Work as built but go at 0:20-1:10 (31 of 34 first right waves): right waves
  with a button A 36/159, B 56/100, C 29/107. Q3.
- r3 Q2 Tenebron's spot (3266, 561). Mostly confirmed w85: first breath on the raid in 16 of 58
  (was 27 of 29), 2 killed (was 29).
- r4 Sartharion's portal use waits for the server's 7.78 yd sphere (`InOsPortalUseRange`), not
  the use box. Not pulled yet.

**Tried and rejected:** none yet.

**User answers in force:**

- Q1 (2026-11-29, yes): under a left wave two healers take the main tank's gap (Y ~508, X 3240-3250;
  navprobe: on mesh, settled Z 58.73-58.74), the rest stay; right waves stay split; and the main tank
  spends a defensive at each split while Shadron or Vesperon live. Built r3.
- Q2 (2026-11-29, yes): Tenebron's tank spot moves to (3266, 561) (navprobe: on mesh 0.26 yd,
  settled Z 58.48), its right-wave fallback (3266, 535.5) (0.10 yd, Z 58.62). Built r3.

- Q3 (2026-11-29, yes): the main tank spends its defensives at any wave while Gift of Twilight (~1:35 wave) or
  Twilight Torment (~2:50 wave) is up, and at 25% health; this replaces Q1's split buttons and the
  Shadron-50% window.

**Open questions:** None.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A. The main tank drops his
target while Gift of Twilight is up (Sartharion immune); he keeps the aggro.

## Round 4 (window 85, build after 9d1285d56)

Read `window85-sartharion-25n-job1.md` (30 pulls), then `raidtest.py report --pulls 3` over all
58 valid pulls on the build (a second job was still running). Reader `--summary --offtank
--corridor --defensives` on all 58, `postmortem.py --death/--bot`, and scratch scans of button
auras per wave, the main tank's damage per wave, Ardent Defender heals, realm visits and exit calls.

**Deaths by mechanic (58 pulls):** Sartharion melee 345, Flame Breath 220, Cleave 164, Twilight
Shift 71, Vesperon 28, Lava Blaze 27, Shadron 23, Shadow Breath 19, Tenebron 15, Lava Strike 15.
The 28 wipes follow a main tank death; B's os2, os5, os23 and os29 wiped on all 12 of their pulls.

**r3 verdict.** Gap healers: confirmed (State). Split buttons: the main tank's damage in the 25 s
after waves 0-2 is 49-61k median, after the 1:35 wave 87-89k (max 139k); no tank died in waves 0
and 2, one in wave 1, ten in wave 3. Yet the buttons went first: os23 615_62_1795983196 Last Stand
0:20.593, Shield Wall 1:10.509, dead 1:41.110 in the right wave at 1:35. Left waves kill at the
Gift too: os23 615_62_1795983377 melee 15.7k at 1:35.3 and 15.2k at 1:37.3, Flame Breath 24.6k at
1:39.7 on a 31k tank; no direct heal 1:31.7-1:39.7 (two healers in the realm, both gap healers
walking and dodging a fissure at (3256, 512), the fifth on Y 551). Tenebron: mostly confirmed.
r2: confirmed. Three drake landings in all 30 counted kills.

**Picked: the main tank in the acolyte windows (plan, Q3).** Not a bug: the split rule does what
Q1 (b) asked, "at each split ... rather than waiting for Shadron at 50%".

**Fixed: the realm exit.** `--portal` (now from the first `OK` exit call): 58 visits shifted
over 3 s with no walk, 1290 s in all, 56 of them 8.3-12.4 yd off the portal. os15
615_70_1795983348: Obspas at (3238.95, 534.98), 9.8 yd from the Normal Portal (3247.29, 529.804),
`sartharion exit twilight portal` `OK` every ~0.23 s from 1:42.03, no move row, Twilight Shift
1090 a second from 1:42, dead 2:00.068; seven more melee the same, then the main tank at 2:10.
Cause: the actions gated the use on `GameObject::IsAtInteractDistance`, display 1327's box (x 0,
y ±2.2327, size 2, grown by 5.5: ±5.5 by ±9.97 yd), turned 1.4558 rad on this spawn, so his
local offset (4.18, 8.88) is inside it; the server's `HandleGameObjectUseOpcode`
(`SpellHandler.cpp:342`) tests `IsWithinDistInMap(player, GetInteractionDistance())`, 5.5 + 0.78
+ 1.5 = 7.78 yd, and drops the use; `UseOsPortal` returns true regardless (`OSShared.cpp`), so
the action never walked. Fix: `InOsPortalUseRange` (OS shared) is the handler's own test; both
Sartharion portal actions (`SartharionActions.cpp:442, 457`) use it, else walk onto the portal.
The solo drakes' `DrakePortalAction` (`DrakesActions.cpp:65`) keeps the box gate, so a bot 8-10
yd north or south of their portal can stall the same way: theirs to judge.

**Reader:** `--portal` times a visit's exit from its first `OK` exit call and lists each that
never walked with its distance off the portal; `--defensives` lists each main-tank button aura
with the wave live. Tests in `test_obsidian_sanctum.py`.

**Next window should show:** `--portal` with no "no walk" visit (was 58); Twilight Shift deaths
near none (was 71 in 17 pulls); no melee left shifted after ~1:46. Q3's deaths stay until it is
answered.

**Q3 (plan): hold the main tank's buttons for the acolyte windows?** His buttons (warrior Last
Stand 3 min, Shield Wall 5 min; paladin Divine Protection 2 min) go on the 0:20-1:10 splits, when he
takes the least, and none is left for the 1:35 wave under Gift of Twilight (+50% fire) or the 2:50
wave under Twilight Torment, where his deaths cluster. A paladin lives through the Gift wave on
Ardent Defender (14 saves at 1:37-1:45); B's warrior has no such save and dies there in 10 of 24
pulls. Options: (a) he spends a button at the start of any wave, left or right, while Gift of
Twilight is on Sartharion or Twilight Torment is on him, and at 25% health; no split button before
the first Gift and no Shadron-at-50% latch; (b) keep r3's split rule but start it at the first
Gift; (c) keep r3. Recommended: (a). It covers the Gift wave and the Torment wave with one button
each for the warrior, the Gift wave for the paladin, and runs the same for a human tank.

**Shared code touched:** none outside OS (Sartharion actions, `OSShared`, reader, test, docs,
`docs/engine/pitfalls.md`).

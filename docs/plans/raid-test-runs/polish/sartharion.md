# Polish log: Sartharion (25N, three drakes)

Trace slug `sartharion`, raid `os`, DC scenario `os-sartharion`: dropped on the platform's south floor
at (3236, 500), 52 yd from him; DC engages him on the main tank; every trash entry despawned (his engage
calls in every creature within 500 yd); all three drakes up, the hard mode. A wipe despawns the drakes
still alive or killed in the pull and respawns them 20 s later. Comps: 25 3 tanks, 5 healers (one holy
paladin), a hunter or two; 10 2 tanks, 3 healers, a hunter. Main tank: A and C a prot paladin, B a prot
warrior. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--waves`, `--corridor`, `--drag`,
`--offtank`, `--drakes`, `--realm`, `--targets`, `--windows`, `--defensives`, `--beacon`, `--portal`, `--tankheal`,
`--wavecover`, `--drakebreath`, `--flamebreath`, `--loose`, `--deaths`), tests in
`tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions:
`docs/raids/obsidian-sanctum/sartharion.md`. Older rounds: `history/sartharion.md`.

## State

Done rule: 8 of 10 clean kills per roster design at 25n, then the 10n check. The report counts a
kill whatever the drake count: confirm three drake landings in `--offtank` (a `Tenebron`, `Shadron`
and `Vesperon spot` anchor each) for each counted kill.

**Fight model (windows 80-90).** Drag settles by 0:10. Flame Breath every 10 s: the first lands at
0:08 mid-drag (1-3 hit every pull), the second at ~0:18. Waves at 20 s, then every 25 s (0:20, 0:45,
1:10, 1:35, 2:00 ...). Tenebron lands ~0:40, Shadron 1:13-1:18, Vesperon 2:11-2:15. Gift of Twilight
(Sartharion immune, +50% fire) at 1:30-1:35, again at 2:09-2:26 while Shadron lives; the squad (17
DPS, 2 healers, the second off-tank) is in the realm ~1:30-1:46, melee back onto a drake. Twilight
Torment (+75% fire and shadow taken) 2:43-2:47 for ~10 s, again ~3:28 while Vesperon lives. The main
tank has ~31k health under Power of Vesperon; his Flame Breath 15-16k median, up to 33k in 1:15-1:40,
his melee 9-11k. What kills the raid: the main tank dies, then Sartharion turns on the raid
(`--loose`): his melee, Cleave and Flame Breath are 856 of 1,031 deaths in w88. A damage dealer
topping the main tank's threat mid Flame Breath turns that breath onto the raid line.

**Composition status, build fea718ac9 (r6, window 90; two newest pulls per pool of 69):** A 13 of 20
clean (13 kills), B 6 of 20 (10), C 14 of 20 (15); all 41 kills of the 69 with three drake landings.
Clean per 10: w81 (r1) 3/1/3, w84 (r2) 5/2/3, w85 (r3) 5.5/2.5/3.6, w88 (r5) 5/2.7/5, w90 (r6)
6.5/3/7. r7 runs in window 91 (not judged here), r8 not pulled yet.

**Open failures, ranked (w90, 69 pulls; r7 and r8 not in it):**

1. Main tank dies in 41 of 69 pulls (A 10 of 23, B 21 of 25, C 10 of 21), then the raid. First
   deaths: 32 in or within 6 s of a right wave (A 9, B 18, C 5), 6 at a left one, 3 between; 5 in the
   Gift window, 11 at 2:44-3:08, 13 after 4:00 (B 7). Sartharion hits B's warrior 17% harder than A's
   and C's paladins (median 18.9k against 16.1k-16.3k after 3:20). r7, r8 shout and Q6.
2. Flame Breath on the raid at 0:18, the drag left him facing north: 4 pulls (A 2, B 1, C 1), 48 dead
   in that cast, all wiped; w88 1. r8.
3. A loose Tenebron: 33 melee deaths before the main tank's (B 19, A 9, C 5), 0:41-1:13; in B 8 of 13
   pulls with a right wave at 0:45. r8.
4. Vesperon at his landing (2:12-2:20) on melee, healers, ranged: 26 deaths in 19 pulls; on a
   non-tank 4.1 s a pull in A with the off-tank over 15 yd away 2.5 s of it. r8's chase covers it.
5. Flame Breath on melee back from the realm at 1:49 and 2:00, behind a drake inside his cone: 18 dead
   in 9 pulls (next pick: `SartharionDrakeRearAction` tests no Sartharion cone).
6. Shadow Breath on the raid: 24 deaths, 11 of them one cast (os8 `615_7` 1:27: the off-tank's fissure
   dodge at (3247, 539) on his way to Shadron's spot turned Shadron along the line).
7. Whelps 1:21-1:58: 14 deaths in 7 pulls, all three line healers at once in os21 `615_118` and os22
   `615_20`.
8. Pull swap: Sartharion on a pet or healer at 0:01-0:03 in 27 pulls, 5 healers dead.
9. Fissure drift: a line healer past 38.5 yd of him 8-12% of the between-wave time (w88).
10. Realm churn (w81 os6) and the off-tank under two drakes (w80 A): not re-checked.

**Fixes in place:**

- r1 portal walks go onto the portal. Confirmed w81.
- r1 shifted bots skip the opener. Confirmed w81.
- r2 area taunts zeroed for assist tanks near him. Confirmed w85.
- r3 Q1 gap healers (two bot healers on the main tank's gap under a left wave). Confirmed w85.
- r3 Q2 Tenebron's spot (3266, 561). Mostly confirmed w85.
- r4 portal use waits for the server's 7.78 yd sphere (`InOsPortalUseRange`). Confirmed w88: 1
  no-walk visit in 45 pulls (was 58), no Twilight Shift death (was 72).
- r5 Q3 main tank buttons only at a Gift or Torment wave or under 25% (`MainTankCooldownWindow`).
  Gift confirmed for B (Gift-window deaths 2 of 22, was 8 of 24); Torment not (B 5, C 3, A 1 of 22,
  each with its last button spent 2:08-2:34); a paladin never presses at the Gift (Q5).
- r6 threat brake: damage dealers hold damage on him from 90% of the main tank's threat until under
  80% (`sartharion.brake`). Confirmed w90: no Flame Breath on a damage dealer (w88 3, 39 dead); swaps
  to a player 3 (w88 9), all C, each already held 1.4-4.4 s; kill median 7:40 (w88 7:27).
- r7 Q4 beacon: the holy paladin keeps Beacon of Light on the main tank (`sartharion beacon`,
  `--beacon`). In window 91.
- r7 Q5 held button: his last button waits for the first Torment wave (`gift held`, `low held`), no
  Avenging Wrath, and no Lay on Hands on himself while it waits (Q7). In window 91.
- r7 bubble: no Divine Shield for the main tank (w88: 7 casts, 42 dead within 15 s). In window 91.
- r8 Q6: the beacon paladin is the last healer picked for the portal squad. Not pulled yet.
- r8 drag: the corner is left only once Sartharion has stopped. Not pulled yet.
- r8 chase: the off-tank closes on a drake off him (`sartharion.chase`, `--drakes`). Not pulled yet.
- r8 shout: a warrior main tank keeps Demoralizing Shout on him (`--defensives`). Not pulled yet.

**Tried and rejected:**

- r3 split buttons (a button at each split while Shadron or Vesperon live): they went at
  0:20-1:10, where he takes the least, leaving none for the Gift and Torment waves. Replaced r5.

**User answers in force:**

- Q1 (2026-11-29, yes): under a left wave two healers take the main tank's gap (Y ~508, X 3240-3250;
  navprobe: on mesh, settled Z 58.73-58.74), the rest stay; right waves stay split. Built r3.
- Q2 (2026-11-29, yes): Tenebron's tank spot moves to (3266, 561) (navprobe: on mesh 0.26 yd,
  settled Z 58.48), its right-wave fallback (3266, 535.5) (0.10 yd, Z 58.62). Built r3.
- Q3 (2026-11-29, yes): the main tank spends its defensives at any wave while Gift of Twilight (~1:35
  wave) or Twilight Torment (~2:50 wave) is up, and at 25% health; this replaces Q1's split buttons
  and the Shadron-50% window. Built r5.
- Q4 (a) (2026-11-30, yes): the holy paladin keeps Beacon of Light on the main tank all fight. Built r7.
- Q5 (a) (2026-11-30, yes): no Avenging Wrath for the main tank; while Vesperon lives his last
  defensive waits for the first Torment wave (a 25% or second-Gift window before it gets none); a paladin
  skips the Gift. Built r7.
- Q6 (a) (2026-11-30, yes): the portal squad's healers are the lowest-guid ones without the beacon
  duty; the beacon paladin goes only when too few others are left. Built r8.
- Q7 (2026-11-30, yes): the paladin main tank's own Lay on Hands stays barred while his last button
  waits, as r7 built it.

**Open questions:** none.
The main tank's death was picked in r2, r4, r6 and r7 (the last on the user's Q4 and Q5); r8 builds Q6
and fixes three bugs beside it.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A. The main tank drops his
target while Gift of Twilight is up (Sartharion immune); he keeps the aggro. The banner lists
`sartharion.brake` as absent on a pull where no damage dealer neared his threat.

## Round 8 (window 90, build fea718ac9; builds Q6)

Read `window90-sartharion-25n-job1.md` and `-job6.md` (69 pulls, 60 counted), the reader on all 69 and
scratch scans: who a drake was on and the off-tank's distance, Sartharion's place after the drag, the
main tank's damage taken by design and phase, buttons ready at each late death. Window 91's 66 traces
only for the two bugs r7 can't touch (drag, Tenebron); r7 itself not judged.

**Stop rules.** Not polished (A 13, B 6, C 14 of 20). Not stuck: the picks are new.

**r6 verdict (threat brake): confirmed.** No Flame Breath on a damage dealer in 69 pulls (w88: 3 casts
on C, 39 dead, all wiped). Swaps to a player at 0:08-0:30: 3 pulls, all C (os6 `615_5` 0:12.2, os15
`615_105` 0:11.8, os21 `615_118` 0:12.7; w88 9), each on a bot held for 1.4-4.4 s (its DoTs and pet run
on), one dead. A bot was held in 65 of 69 pulls, median 4 bots. Kill median A 7:32, B 7:19, C 7:52,
all 7:40 against w88's 8:02 / 6:35 / 7:46 / 7:27 (r6's 6:48 was the median of every pull, not of
kills): +13 s.

**Deaths by mechanic (69 pulls):** Sartharion melee 303, Flame Breath 289, Cleave 142, Vesperon 48,
Tenebron 38, Shadow Breath 32, Lava Blaze 25, Shadron 24, Twilight Shift 21, whelps 20, Lava Strike 19.

**Built: Q6.** `OsPortalSquadOf(bot, lastHealer)` sorts that healer last; `ElectPortalSquad` passes
`BeaconDutyBot` (the first living holy paladin bot by guid, now the one test both the beacon node and
the squad read). One bot healer always stays out, so he is that one: at 3 bot healers two others go,
at 2 the other one. Solo drakes pass none and keep their squad.

**B, beyond r7.** 18 of 25 not clean; main tank's first death at 2:50-2:58 in 5 (Torment, r7), a right
wave after 4:00 in 4, 2:20-2:36 in 3, 3:28-3:48 in 3, the drag, a Shadow Breath on the line (1:27) and a
right wave at 1:19 in one each. Tenebron was loose 5 s or more in 9 pulls, 8 of them not clean; the
other 16 lost 10.

1. **Tenebron loose (B 12.0 s a pull, A 2.5, C 0.9; B's w88 2.9).** A right wave at 0:45 walks the
   off-tank from (3266, 561) to the corridor and back at 0:51, out of his own swing both ways; a ranged
   goes over him (os14 `615_13` 0:49.1 hunter, 0:51.2 mage), Tenebron stands on the raid line at
   (3255, 537), his taunts are diminished (Hand of Reckoning 0:40, 0:48, 0:56, Righteous Defense 0:43,
   0:54, 1:02, two bear Growls between) and he holds the spot 26 yd away from 0:54 to 1:04, his hold
   `FAILED` (arrived), `reach melee` vetoed by his own-movement rule: 4 dead. Same in os5 `615_6`, os17
   `615_114`, os20 `615_103` twice, os11 `615_100` twice, os26 `615_111`. Right wave at 0:45: B 8 of 13
   pulls loose 5+ s, 20 dead; left: 1 of 11. w88 3 of 10, w91 5 of 15; A 2, 3, 1; C none.
   Fix: `UpdateOffTankChase` (tick) and `ChaseStand` (`SartharionDrakes.cpp`): the newest landed drake
   off him 1 s sends him to a stand in melee reach on the spot's side of it, kept until it is back on
   him 4 s. This replaces "he taunts from his spot and never chases" for that case only; the stand is
   wave-safe, clamped and out of Sartharion's cones, else the spot as before.
2. **No attack power debuff on him in B.** Demoralizing Shout 0 casts in 131 minutes of a warrior main
   tank (`TankWarriorStrategy` lists it last, under Devastate and Revenge); A's and C's paladins keep
   Vindication on him (608 and 723 casts). His hits on the warrior: median 18.9k against 16.1k after
   3:20, 10.8k against 9.3k at 0:30-1:00; late deaths are 3 hits of 20-24k inside 3.6 s. Fix:
   `sartharion demoralize` (RAID + 2), Anub'arak's precedent: -410 takes 10.5% off a hit.

**The drag race (A 2, B 1, C 1; all four wiped).** os6 `615_115` (pull 1): the dwell ran out at 0:09.26
with Sartharion still running, 19.7 yd off and inside the 20.8 yd melee test; the tank stepped off, the
chase followed him to (3222.7, 493.5), he turned with the tank's walk north and stood at (3222, 497)
facing 94; the 0:18 breath hit 14 and killed 12 on the raid line. Latches struck while he moved: 22 of
201 (w88, w90, w91), 6 so misplaced; struck after he stopped: 179, none. Fix: the latch also waits for
`!boss->isMoving()`.

**Reader:** `--drakes` (in `--summary`), `--drag` names whether he had stopped and where he stood 6 s
later, `--realm` the squad's healers, `--defensives` the shout's uptime. Tests in
`test_obsidian_sanctum.py`.

**Next window should show:**

- `--realm`: the beacon paladin in no squad; `--beacon` `in the realm 0 s` in every A and B pull, copies
  onto him in right waves in the Gift and Torment windows too.
- `--drag`: `stopped` in every pull, facing 130-165, no Flame Breath on the raid at 0:18 (4 pulls).
- `--drakes`: B's Tenebron off every tank under 5 s a pull (12.0), off-tank far under 2 s (8.7), under 5
  Tenebron melee deaths before 1:20 (20); A and C no worse. Watch: a Shadow Breath on the line while
  `sartharion.offtank` reads `chase` (`--drakebreath` names the anchor).
- `--defensives`: B's shout up 90%+ of the main tank's life; his melee hits within 5% of A's and C's.
- B's first deaths at a right wave well under 18 of 25; A and B in the Gift window (4 of 48) down.

**Shared code touched:** `OSShared.{h,cpp}` `OsPortalSquadOf` takes an optional last healer; the solo
drakes' call is unchanged.

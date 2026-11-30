# Polish log: Sartharion (25N, three drakes)

Trace slug `sartharion`, raid `os`, DC scenario `os-sartharion`: dropped on the platform's south floor
at (3236, 500), 52 yd from him; DC engages him on the main tank; every trash entry despawned (his engage
calls in every creature within 500 yd); all three drakes up, the hard mode. A wipe despawns the drakes
still alive or killed in the pull and respawns them 20 s later. Comps: 25 3 tanks, 5 healers (one holy
paladin), a hunter or two; 10 2 tanks, 3 healers, a hunter. Main tank: A and C a prot paladin, B a prot
warrior. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--waves`, `--corridor`, `--drag`,
`--offtank`, `--realm`, `--targets`, `--windows`, `--defensives`, `--portal`, `--tankheal`,
`--wavecover`, `--drakebreath`, `--flamebreath`, `--loose`, `--deaths`), tests in
`tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions:
`docs/raids/obsidian-sanctum/sartharion.md`. Older rounds: `history/sartharion.md`.

## State

Done rule: 8 of 10 clean kills per roster design at 25n, then the 10n check. The report counts a
kill whatever the drake count: confirm three drake landings in `--offtank` (a `Tenebron`, `Shadron`
and `Vesperon spot` anchor each) for each counted kill.

**Fight model (windows 80-88).** Drag settles by 0:10. Flame Breath every 10 s: the first lands at
0:08 mid-drag (1-3 hit every pull), the second at ~0:18. Waves at 20 s, then every 25 s (0:20, 0:45,
1:10, 1:35, 2:00 ...). Tenebron lands ~0:40, Shadron 1:13-1:18, Vesperon 2:11-2:15. Gift of Twilight
(Sartharion immune, +50% fire) at 1:30-1:35, again at 2:09-2:26 while Shadron lives; the squad (17
DPS, 2 healers, the second off-tank) is in the realm ~1:30-1:46, melee back onto a drake. Twilight
Torment (+75% fire and shadow taken) 2:43-2:47 for ~10 s, again ~3:28 while Vesperon lives. The main
tank has ~31k health under Power of Vesperon; his Flame Breath 15-16k median, up to 33k in 1:15-1:40,
his melee 9-11k. What kills the raid: the main tank dies, then Sartharion turns on the raid
(`--loose`): his melee, Cleave and Flame Breath are 856 of 1,031 deaths in w88. A damage dealer
topping the main tank's threat mid Flame Breath turns that breath onto the raid line.

**Composition status, build d4ef8aa94 (r4 + r5, window 88, 66 pulls over two jobs):** A 11 of 22
clean (15 kills), B 6 of 22 (9), C 11 of 22 (13). Clean per 10: w81 (r1) 3/1/3, w84 (r2) 5/2/3, w85
(r3) 5.5/2.5/3.6, w88 (r5) 5/2.7/5. No pull yet of r6.

**Open failures, ranked (w88):**

1. Main tank dies in 44 of 66 pulls, then the raid (~800 deaths from his death on). First deaths:
   31 in or within 6 s of a right wave (B 14 of 19), 8 at a left wave, 5 between; 3 in the Gift
   window (was 12 of 71), 9 in the Torment window (was 7), 15 after 4:00 (was 14 of 71). Q4 and Q5.
2. Flame Breath on the raid with him alive: 111 deaths in 22 pulls. A player over his threat at
   0:10-0:23 in 9 pulls (a pet in 1 more), the breath on the raid in 3 (C, 39 dead, all wiped): r6.
   At 1:25-2:05 with him on the main tank: 30 dead in 11 pulls, mostly melee back from the realm on
   a drake-rear spot inside his cone (next pick: `SartharionDrakeRearAction` tests no Sartharion
   cone). The 0:08 drag breath: 7 deaths. os28 `615_78_1795990730`: the drag left him at (3222,
   498) facing north, 15 hit at 0:18 (once).
3. Drake melee on melee DPS before he died: Vesperon 32 (20 pulls, ~2:15), Tenebron 28 (16 pulls,
   0:36-0:57), Shadron 13.
4. Tenebron's Shadow Breath on the raid: 13 deaths in 10 pulls.
5. Pull swap: Sartharion on a pet or healer at 0:01-0:03 in ~20 pulls, rarely lethal.
6. Fissure drift: healer fissure steps go east 443 times, west 2 (46 pulls); a line healer is past
   38.5 yd of him 8-12% of the between-wave time, and right after a right wave he dies with every
   healer 47-66 yd off (os9 `615_8`, os16 `615_14`).
7. Realm churn (w81 os6) and the off-tank under two drakes (w80 A): not re-checked.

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
  80% (`sartharion threat brake`, `sartharion.brake`). Not pulled yet.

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

- Q4 (a) (2026-11-30, yes; not built): the holy paladin keeps Beacon of Light on the main tank all fight.
- Q5 (a) (2026-11-30, yes; not built): no Avenging Wrath for the main tank; while Vesperon lives his last
  defensive waits for the first Torment wave (a 25% or second-Gift window before it gets none); a paladin
  skips the Gift.

**Open questions:** none. The main tank's death is picked for the third time (r2, r4, r6); Q4 and Q5
build it.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A. The main tank drops his
target while Gift of Twilight is up (Sartharion immune); he keeps the aggro. The banner lists
`sartharion.brake` as absent on a pull where no damage dealer neared his threat.

## Round 6 (window 88, build d4ef8aa94)

Read `window88-sartharion-25n-job1.md` (30 pulls) and `-job5.md` (36), `raidtest.py report --head
d4ef8aa94 --pulls 3 --scenario os-sartharion` (66 valid pulls, 1,031 deaths), the reader on all,
`postmortem.py --death/--bot`, and scratch scans: each main tank death (wave, window, buttons, the
10 s before), his snapshot target under each Flame Breath, Avenging Wrath, Beacon holders.

**Stop rules.** Not polished (A 11, B 6, C 11 clean of 22). Not stuck: the main tank's death was
picked in r2 and r4; this third pick is two plan questions.

**Deaths by mechanic (66 pulls):** Sartharion melee 426, Flame Breath 245, Cleave 185, Vesperon 39,
Tenebron 30, Lava Blaze 29, Shadow Breath 21, Lava Strike 19, Shadron 14. Before the main tank's
first death: Flame Breath 111 (22 pulls), Vesperon 32, Tenebron 28, Shadow Breath 13, Shadron 13.

**r5 verdict (Q3), by composition:**

- B (warrior): Gift-window first deaths 2 of 22 (was 8 of 24), confirmed. Torment-window 5 of 22
  (was 3 of 24): os2 `615_66`, os5 `615_70`, os11 `615_68`, os17 `615_18`, os23 `615_88` each spent
  Shield Wall 2:09-2:33 on a 25% window or the second Gift wave (os17 `gift 2:26.351 Shield Wall`).
- A, C (paladin): no button at the Gift window in any pull. 42 of 42 paladin Gift windows fall in
  the 30 s Avenging Wrath marker 61987, which `RaidTankDefensive` treats as a Divine Protection lock:
  os3 `615_2` Avenging Wrath 1:17.498 as the burst window opened (1:17.455), `gift 1:35.379 no
  button`, marker gone 1:47.518. Divine Protection first goes at 1:45-2:48 on a 25% window in 16
  of 44 paladin pulls, leaving the Torment wave none (C 3, A 1 Torment-window deaths), at the
  Torment wave in 22. Only 1 paladin first death in the Gift window (os30 `615_27` 1:50); Ardent
  Defender carries him there.
- r4: confirmed (State).

**Picked: the main tank's death (plan, Q4 and Q5).** 31 of 44 first deaths come in or within 6 s
of a right wave, the split Q1 keeps: os16 `615_14` right wave 2:51-3:01, every line healer stepped
east off a fissure to (3263, 536), 47-63 yd off, he died at 3:04 on 14k of heals over the last
10 s; os9 `615_8` the same at (3268, 536), dead 3:28. The holy paladin's beacon sits on the
off-tank 76% of his life, on him 2% (`PaladinTankToBeaconValue.cpp:24`: lowest tank inside
`HealDistance` 38.5 of the paladin, 75% swap margin); beacon copies onto him 104k across 66 pulls,
onto the off-tank 2.4M.

**Fixed: a damage dealer over the main tank's threat (failure 2, independent).** os6
`615_5_1795990223`: Flame Breath cast at 0:16.139 facing 135° on the main tank; the hunter Obsgak's
Chimera Shot 0:16.820 and its Serpent tick 0:17.794 carry him past 130%; snapshot 0:18.008 has
Sartharion on Obsgak facing 60°; the breath lands 0:18.28 on 21, 15 dead; back on the tank 0:18.299.
Same in os6 `615_62_1795990856` (hunter from 0:14.5, 11 dead) and os27 `615_82_1795990785` (warlock
0:17.76, 13 dead); all three wiped. Swaps to a player at 0:10-0:23 with no breath in them in 6 more
pulls (hunters 4, druids 2), to a pet in 1. Cause: nothing caps a damage dealer's threat on him;
ranged shoot him from the home hold (his 18 yd combat reach), and Misdirection went at 0:00 (30 s
cooldown).

Change: `UpdateSartharionThreatBrake` (`SartharionTargets.cpp`, each bot's tick) puts a damage
dealer on the platform in `sartharion.brake` at 90% of the main tank's threat on Sartharion and out
under 80%; `SartharionThreatBrakeMultiplier` (Spell and Melee families) zeroes its actions aimed at
him and its area damage within 30 yd of him while it is in. Drakes and adds stay open. Same code
with a player: his own threat is his.

**Reader:** `--flamebreath` (in `--summary`) lists each Flame Breath that hit someone besides the
main tank while he lived, with Sartharion's snapshot target just before it landed, plus the brake's
holds. Test in `test_obsidian_sanctum.py`.

**Next window should show:**

- `--flamebreath`: no cast `on <damage dealer>` (was 3 lethal, 39 dead) and the brake held in most
  pulls around 0:08-0:30; no snapshot swap to a player at 0:10-0:23 (was 9 pulls).
- Kill times within ~20 s of w88's median 6:48: the brake costs boss damage only near his threat.
- The main tank's deaths unchanged until Q4 and Q5 are answered.

**Q4 (plan): Beacon of Light on the main tank all fight?** A right wave puts him 54 yd from every
healer for ~11 s (Q1 kept that split), and 31 of 44 of his first deaths come in or right after one.
The holy paladin's beacon sits on the off-tank (76% of the time), because the generic choice takes
the lowest tank within 38.5 yd of the paladin and the main tank stands 35-54 yd off. Beacon copies
every heal the paladin lands on anyone within 60 yd of its holder, and the raid line is 54 yd from his
right hold, so his ~1.5k healing per second would reach the main tank through every right wave
(he gets ~3.4k from all healers now). Options: (a) the holy paladin bot keeps Beacon on the main tank
all fight; (b) only from the first right wave; (c) keep. Recommended: (a). The off-tank loses
~36k of beacon heals a pull and keeps his own buttons.

**Q5 (plan): keep the main tank's last button for the first Torment wave?** 9 of 44 first deaths
fall in the Torment window, each after his last button went at 2:08-2:34 on a 25% window or the
second Gift wave; it goes before the Torment wave in 16 of 44 paladin and 9 of 22 warrior pulls.
A paladin also never presses at the Gift: his Avenging Wrath at the burst opening
locks Divine Protection for 30 s (42 of 42 windows), though Ardent Defender carries him there (1
death). Options: (a) no Avenging Wrath for the main tank, and while Vesperon lives his last button
waits for the first Torment wave (a 25% or second-Gift window before it gets none); a paladin skips
the Gift; (b) only block Avenging Wrath, so Q3 runs as written (Divine Protection at the Gift, none
at Torment); (c) keep. Recommended: (a). Risk: a 25% moment at 2:08-2:34 goes unbuttoned.

**Shared code touched:** none (Sartharion state, job, multiplier, definition, reader, test, boss doc).

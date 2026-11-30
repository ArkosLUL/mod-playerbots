# Polish log: Sartharion (25N, three drakes)

Trace slug `sartharion`, raid `os`, DC scenario `os-sartharion`: dropped on the platform's south floor
at (3236, 500), 52 yd from him; DC engages him on the main tank; every trash entry despawned (his engage
calls in every creature within 500 yd); all three drakes up, the hard mode. A wipe despawns the drakes
still alive or killed in the pull and respawns them 20 s later. Comps: 25 3 tanks, 5 healers (one holy
paladin), a hunter or two; 10 2 tanks, 3 healers, a hunter. Main tank: A and C a prot paladin, B a prot
warrior. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--waves`, `--corridor`, `--drag`,
`--offtank`, `--realm`, `--targets`, `--windows`, `--defensives`, `--beacon`, `--portal`, `--tankheal`,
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
(r3) 5.5/2.5/3.6, w88 (r5) 5/2.7/5. No pull yet of r6 (window 90) or r7.

**Open failures, ranked (w88):**

1. Main tank dies in 44 of 66 pulls, then the raid (~800 deaths from his death on). First deaths:
   31 in or within 6 s of a right wave (B 14 of 19), 8 at a left wave, 5 between; 3 in the Gift
   window (was 12 of 71), 9 in the Torment window (was 7), 15 after 4:00 (was 14 of 71), 12 before
   the first Torment wave. The first Torment wave: 0 of 31 died with a button, 8 of 23 with none. r7.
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
  80% (`sartharion threat brake`, `sartharion.brake`). In window 90, no verdict yet: `--flamebreath`
  with no cast on a damage dealer (w88 3, 39 dead), no swap to a player at 0:10-0:23 (w88 9 pulls),
  kill times within ~20 s of w88's median 6:48.
- r7 Q4 beacon: the holy paladin keeps Beacon of Light on the main tank (`sartharion beacon`,
  `--beacon`). Not pulled yet.
- r7 Q5 held button: his last button waits for the first Torment wave (`gift held`, `low held`), no
  Avenging Wrath, and no Lay on Hands on himself while it waits. Not pulled yet.
- r7 bubble: no Divine Shield for the main tank (w88: 7 casts, 42 dead within 15 s). Not pulled yet.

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

**Open questions:** Q6, keep the beacon paladin out of the portal squad (round 7; recommended yes).
Q7 (confirm): Q5 names only his button and Avenging Wrath, but r7 also bars a paladin main tank's Lay on
Hands on himself while that button waits (round 7; recommended keep).
The main tank's death was picked in r2, r4, r6 and r7, the last on the user's Q4 and Q5.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A. The main tank drops his
target while Gift of Twilight is up (Sartharion immune); he keeps the aggro. The banner lists
`sartharion.brake` as absent on a pull where no damage dealer neared his threat.

## Round 7 (builds Q4 and Q5; window 88, build d4ef8aa94, is the baseline)

Read `window88-sartharion-25n-job1.md` and `-job5.md` (66 pulls), the reader on all 66 traces and
scratch scans: beacon holders and copies, each main tank button, lock, Lay on Hands and Divine Shield,
his dips under 25%, his first Torment wave. No pull of r6 read, so no verdict on it.

**Stop rules.** Not polished (w88: A 11, B 6, C 11 clean of 22). The main tank's death is the fourth
pick (r2, r4, r6, r7); the user's Q4 and Q5 answers order this build.

**Q4, baseline.** The holy paladin's beacon sat on the main tank 1.8% of his life, on others 96%,
moved 64 times in 66 pulls: cast on him at 0:00, then on the off-tank or third tank at 0:04 as the
drag takes him past 38.5 yd (most pulls). It copied 105k onto him in all, 22k in right waves. Of the
18.3M (with overheal) the paladin landed under right waves before his first death, 75% was on
someone within 60 yd of him, 9% farther, 8% in the realm, 8% on himself. DBC: cast range 60 yd (range
index 14), radius 60 yd (53651, index 48); the glyph makes it 90 s.

Built: `SartharionHealing.{h,cpp}`, node `sartharion beacon` (RAID + 2): the first living holy
paladin bot by guid casts it on the living main tank when missing or under 15 s (a 90 s beacon from
0:00 refreshes ~1:15, before the realm trip at 1:30). Rule `sartharion beacon hold` blocks `beacon of
light on tank` / `on main tank` for him while the main tank lives, in the realm too, so the generic
choice returns when he dies. Seam: Saurfang's beacon duty (`IccDbsMarkHealAction` +
`IccDbsBeaconDutyMultiplier`), so `PaladinTankToBeaconValue` is untouched.

**Q5, baseline.** The first Torment wave met a button in 31 pulls, no death within 12 s; none in 23,
8 dead (warrior 5 of 8, paladin 3 of 15). All 15 bare paladins were under Forbearance, 13 from Divine
Protection on a 25% or Gift window, 2 from their own Lay on Hands (os13 `615_64` 1:43, os22 `615_83`
2:37; os1 `615_1` 0:56 got it at 2:56).

Built: `LastTankDefensiveHeld` in `SartharionWindows.cpp`: while Vesperon lives and no wave has
reached the main tank under Torment (latch `sartharion.tormentwave`, struck by the tick), the Gift
and 25% windows stay closed while exactly one button is ready; the note reads `gift held` / `low
held`. A paladin has one, so he skips the Gift; a warrior's Last Stand still goes there. A human
tank's calls follow the same window. `avenging wrath` is blocked for the main tank all fight.

**Bugs beside Q5, fixed with it:**

- **His own Lay on Hands takes the held button.** Forbearance locks Divine Protection 2 min, and
  with Divine Protection held and no Avenging Wrath marker nothing else stops it: 37 dips under 25%
  came before the Torment wave in the paladin pulls. `sartharion main tank forbearance` vetoes it on
  himself while the button is held (all 15 self-casts went through `lay on hands on party`, so it
  tests the target); other paladins' Lay on Hands on him puts up none and stays. Of 20 such dips with
  no button and no Lay on Hands he lived 18, so the hold should cost less than the Torment deaths. It
  goes past Q5's wording, hence Q7; none of the dips came before 0:50, where its Forbearance would be
  gone by the Torment wave.
- **Divine Shield on the main tank**: 7 casts in w88, Sartharion on the raid within 4 s each time, 42
  deaths in the 15 s after (os30 `615_79` 3:17 10 dead, os16 `615_14` 8:19 9 dead, os7 `615_74` 5:06 a
  clean kill lost). Blocked for him all fight. Off-tanks bubbled 7 times, each in a lost pull: not
  touched.

**Reader:** `--beacon` (holders until the main tank's first death, copies onto him, in right waves,
realm time); `--windows` names the lock behind `no button` and the first Torment wave; `--defensives`
lists his locks with the cast behind each. Tests in `test_obsidian_sanctum.py`.

**Next window should show** (r6 shows only in `--flamebreath`, its brake holds and swaps at
0:08-0:30; nothing below reads those):

- `--beacon`: on the main tank 95% or more of his life, no cast on others after 0:05; C copies six
  figures onto him a pull, tens of thousands in right waves (was 1.6k and 0.3k).
- First deaths in or within 6 s of a right wave well under 31 of 66, C first: A and B lose the beacon
  while their paladin is shifted (Q6).
- `--windows`: the first `torment` window with a button, or one running, in every pull he reaches it
  alive (was 31 of 54), no first death in it (was 8). A and C read `gift held`; `--defensives` no
  Avenging Wrath marker, no Divine Shield, no Lay on Hands lock before the first Torment wave.
- `--loose`: no stretch opening on a main tank still alive after 0:30.
- Watch: first deaths before the first Torment wave, 12 of 66 in w88. More than 16 of 66 and the hold
  costs more than it saves.
- Watch: no Avenging Wrath lowers a paladin's threat at 1:13-1:33, so brake holds then and kill times
  (w88 median 6:48) may rise over window 90's.

**Q6 (plan): keep the beacon paladin out of the portal squad?** The squad takes the two lowest-guid
healers. The holy paladin is one of them in A and B, never in C: shifted over the Gift wave in 36 of
40 pulls and the first Torment wave in 34 of 36. Phase 16 hides his heals from the beacon, so A and B
have none in the two waves that kill the main tank most. Options: (a) the squad's healers are the
lowest-guid ones without the beacon duty, he goes only when too few others are left; (b) keep.
Recommended: (a): another healer does the realm as well, and only his beacon reaches a right wave.

**Shared code touched:** `RaidTankDefensive.{h,cpp}`: new `ReadyTankDefensiveCount`, the readiness
test moved into a helper both use; no other boss calls it and no existing answer changes.

# Sartharion polish history (25N, three drakes)

Rounds moved out of `../sartharion.md`, oldest first.

## Round 1 (window 80, build after 314ce38e2)

Read `window80-sartharion.md`; traces `615_5_sartharion_1795973119` (B),
`615_1_sartharion_1795973118` (C), `615_2_sartharion_1795973119` (A) with `postmortem.py --probes`,
`--bot`, `--track`, `--death`, `--threat 28860` and the reader.

**Deaths per pull.**

- B, wipe 2:14, 29: main tank 1:19 in a right wave (55% to 34%, no heal for 5.6 s, Flame Breath),
  soulstoned, dead again 1:47; Sartharion loose 1:47-2:05; Flame Breath x13 at 1:50 on the raid
  line, his melee x6.
- C, wipe 3:22, 32: Void Blast and Shadow Breath on a ranged at 1:00; main tank one-shot at 2:50
  (24k breath, Twilight Torment up, Shadron at 10-20%); loose 2:51-3:17; Flame Breath x11, his
  melee x5, Shadron x4.
- A, wipe 3:52, 30: druid healer 0:02 (pull swap); off-tank 2:10 to Shadron with Vesperon landing;
  main tank 3:18, loose 3:18-3:48; his melee x8, Cleave x5.

**Picked: the realm portal walks.** Every pull lost its ranged to the realm. `--portal`, shifted
over 3 s after walking to the exit: A 18 visits / 829 s (10 ranged 64 s each, a healer 39 s), B 11
/ 184 s (ranged 16 s, the second off-tank 32 s), C 19 / 956 s (8 ranged 83 s, both realm healers
37 s); Twilight Shift damage 1108k, 331k, 1289k. Never got in at the first visit: 4 melee in A, 8
in C. Shadron took 60 s for his last 10-20% in C while the ranged sat shifted; B never got him
under 70%.

Root cause, `SartharionActions.cpp:442-458` (before): `MoveTo(portal, GetInteractionDistance() -
1)`. `MoveTo(WorldObject*)` measures `GetDistance`, edge to edge (bot 1.5 + GO 0.78, 0.389 times
template size 2), so the walk stopped 6.78 yd from the centre; `IsAtInteractDistance` tests display
1327's rotated box plus 5.5 yd. Every stuck `r:"there"` move (544 exit, 38 entry) sat at 6.8 or 7.2
yd, bearing 40-110 for the exit and 130-160 for the entry, while most successful uses ran 5.4-6.8
yd (snapshot lag spreads the rest). Obsbag (A) entered from 5.85 yd at 1:31, walked 0.55 yd outward
at 1:43 for the exit, then stood at (3248.9, 536.9) shifted to 2:45.9, 100% to 22%.

**Fix:** both portal actions walk onto the portal: `MoveTo(portal, 0.0f, MOVEMENT_COMBAT)` ends 2.3
yd from its centre, inside the box on any bearing. The wave check on the portal's Y is unchanged.

**Second, independent: `os.opener` churn** (467 flips in A, 795 in C, 85 in B). `RaidOpener.cpp`
`ReadOpener` rebuilds the instance's boss list from the reading bot's grid sweep; a shifted bot sees
no Sartharion and empties it, and the next platform read re-engages him (`engagedMs = now`), holding
DPS 2 s more. Free-to-hold flips run exactly inside the shifted spans: A 90.8-166.9 s against shifts
90.5-165.9, B 95.2-119.2 against 94.4-118.9, C 94.5-191.2 against 94.5-189.7. Fix in OS
`RaidWide`, which the three solo drake fights run too, core `RaidOpener` untouched:
`OsOpenerHoldMultiplier` returns 1 for a shifted bot, and both opener triggers refuse one.

**Reader:** `--portal` (realm visits from 57620 spans, exit waits, entry walks that never got in)
and `--loose` (stretches Sartharion's snapshot target was not a tank, with the tank death before),
the latter in `SUMMARY`; tests in `test_obsidian_sanctum.py`.

**Next window should show:** `--portal` with no exit wait over 3 s and no "never in" but a walk the
realm call ended; `os.opener` flips only at the pull; Shadron dead well before Vesperon lands
(~2:15); then judge the main tank's wave deaths on their own.

**Same pattern elsewhere:** `Drakes/Classes/DrakesActions.cpp:67-68` walks to the same ring (drake
lanes own it).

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

## Round 9 (windows 91 and 92, builds 59007f607 and 4680e14ab; judges r7 and r8)

Read both windows' two reports (66 and 62 pulls, 60 and 60 counted), the reader on all 128 traces plus
w90's 69, and scratch scans: each main tank death with the wave, buttons, healers and soulstone, his hits
by phase, Ardent Defender procs, each drake's victim, every tank taunt, each Flame Breath death's stand.

**Stop rules.** Not polished (A 15, B 10, C 17 of 20). Not stuck: the bugs fixed are new, the main
tank's death goes to the user.

**r7 verdict (w91 against w88/w90).** Beacon on the main tank 100% of his life in every pull, right-wave
copies A 66k, B 34k, C 41k a pull (was 1.6k in C). The first Torment wave met a button in all 55 pulls
that reached it, one first death there (C; was 8 of 54). No Divine Shield stretch. First deaths before
the Torment wave 11 of 66, under the 16 that would have undone the hold. Main tank first deaths A 10 of 23
to 2 of 20, B 21 of 25 to 14 of 23, C 10 of 21 to 8 of 23. **A confirmed, C confirmed, B half**: its
Torment deaths went to the 2:25 right wave, where Shield Wall is held (2:25-3:05 deaths B 7 of 25 in w90,
4 of 23, then 4 of 21).

**r8 verdict (w92).** Q6: realm 0 s, no paladin in a squad, B's right-wave copies 34k to 50k: **confirmed
A, B**. Drag: stopped in all 62, facing 132-142, nobody dead at 0:18 (w90 49 in 5 pulls, w91 14 in 2 of C):
**confirmed, 2 of C's 8 lost w91 pulls were this**. Shout: up 84-96%, his hits after 3:05 18.8k to 16.6k, A and C
16.3k and 16.7k: **confirmed B**. Chase: B's Tenebron off every tank 15.9 to 3.5 s a pull, off-tank far
12.8 to 0.2, melee deaths before 1:20 14 to 6: **confirmed B**; **A worse**, 20 dead to a Shadow Breath
under a chase anchor, two wipes (os10, os25); C level.

**B's 13 to 10 is noise.** Every pull 15 of 23 to 11 of 21, Fisher p 0.54. Its main tank died less (14 of
23 to 10 of 21); what fell is what came after: 6 of those 14 pulls still ended clean, 0 of 10. w91's six
died at 3:36-7:34, eight of w92's ten before 3:50.

**Why B.** What starts 9 of its 10 unclean pulls is the main tank dying at a right wave (1:19, 1:45,
2:33, 2:37, 2:40, 3:48, 3:49, 5:31, 5:51), 31-81k taken in it and 6-35k healed (copies and HoTs); the
tenth, os2, lost 7 to Tenebron and whelps before its 2:50 one. Its holy paladin keeps the beacon (21 of 21), its tank's health, hits and
Flame Breaths match A's and C's. What it lacks is Ardent Defender: 67 procs in A's and C's 84 pulls, 0 in
B. Right waves after 1:40 that killed the tank or took a proc: A 19 of 259, C 27 of 235, B 19 of 184.
Same danger, but A's and C's paladin gets up.

**Q8 (plan): who heals the main tank under a right wave?** He walks to (3220, 490) and the nearest healer
is 45-60 yd off for ~9 s. Over w91-92 he first died between a right wave and the next in 35 of 932 (B 22 of
264), a left one, where two healers stand in his gap, in 5 of 894 (B 1 of 267). Options:
(a) the same two bot healers take (3227, 526) under a right wave: 36.7 yd from him, in the right gap, 0.5 yd
clear of the band with a 1 yd tolerance (his own hold's), inside the raid's reach too; in the real Tail Lash
cone 2% of the wave (3.2k, 6.9k at most, 2 s stun), and they stay on the line while a drake's breath covers
it (Shadron, 23% of his time up); Q1's "right waves stay split" goes; (b) a protection paladin main-tanks
Sartharion where the raid has one and the warrior takes the drakes: B gets A's tanks, a raid without one
gains nothing; (c) both; (d) keep. Recommended: (a): it answers the cause for all three designs, and a
warrior main tank stays playable. Owed before building: navprobe on (3227, 526) (bots stood at X 3227-3228,
Y 522-538).

**Built (bugs, all in A's and B's lost pulls):**

1. **Second off-tank.** In A (blood death knight) he held a drake 8.0 s a pull (w90 3.7, B 2.0, C 3.6):
   os10 `615_8` 0:41 Death Grip, Icy Touch, 0:45 Dark Command walk Tenebron from (3262, 561) to
   (3249, 556), his 0:50 breath kills 7 on the line. `LeavesDrakesToOffTank`: his tank target excludes
   drakes and Sartharion, picks and taunts on a drake are zeroed.
2. **Off-tank taunts.** 1,010 of his 1,263 taunts hit a drake already on him (lose-aggro fires on a Blaze,
   the hold swaps the target back). 49 of A's 119 needed ones met an immune drake, 9 took; 67 of the
   other 70 did. `DrakeTauntWasted`.
3. **Chase.** os25 `615_138`: 1:15.8 the Tenebron chase walks him back east off Shadron's landing spot
   (the landing walk's `dup` let the hold's move win), Shadron lands on the line; 1:23 chasing Shadron
   turns Tenebron east, 17 hit, 7 dead. The anchor is now the inbound drake's spot from 3 s out, and no
   chase while another drake is on him.
4. **Melee in Flame Breath** (`SartharionDrakeRearAction`, w90's pick): Shadron at (3229, 540) facing
   south, rear (3227, 545), 41 dead in w91-92. Rear spots in the cone give way to the drake's side: on the
   24 fatal casts behind Shadron the rule finds a stand in 21 (none in os1 `615_1`, him at (3226, 537)).

**Reader:** `--drakes` adds the second off-tank's stretches and the off-tank's taunts, `--flamebreath` the
dead on a drake; `--drag` read the snapshot before the latch (25 false `still moving`), now the one after.

**Next window should show:**

- `--drakes`: the second off-tank's stretches under 1 s a pull (A 8.0), taunts on a drake already his
  under 2 a pull (A 27.8, B 10.2, C 13.0), Tenebron off every tank no worse than 1.0 / 3.5 / 0.8 s.
- `--drakebreath`: A's dead under 8 (32), none under a `chase` anchor with another drake on him.
- `--flamebreath`: dead on a drake 1:15-2:15 under 8 (26); melee damage on Shadron holding up (his death
  median no later than w92's).
- A 17 or more of 20, C level; B moves little without Q8.
- Watch: Lava Blazes and whelps on the raid (the second off-tank should hold more, not fewer); him
  standing idle in front of a drake.

**Shared code touched:** `OSStrategy.{h,cpp}` now appends target exclusions (Sartharion's own, empty
outside his fight); solo drakes unchanged.

## Round 10 (builds Q8; baseline windows 91 and 92, builds 59007f607 and 4680e14ab)

Read both windows' job 1 reports, the pull tables of their second jobs, and all 128 traces (948 right waves
with the main tank up, 30 of them fatal) through the new `--wavehots` and scratch scans:
each HoT's cover on him, every healer's distance, mana and casts around the summon, his walk. r9 gets no
verdict here: window 94 runs it.

**Stop rules.** Not polished (w92 A 15, B 10, C 17 of 20). Not stuck: the main tank's death is the user's Q8
decision, built now for the first time.

**The failure, measured.** `--wavehots` reproduces the orchestrator's figures:

| | right waves | died in | kinds of 7 | HoTs and shields | Beacon | rest | taken |
|---|---|---|---|---|---|---|---|
| A | 344 | 1 | 4.17 | 22.7k | 7.1k | 7.8k | 39.2k |
| B | 267 | 19 | 4.02 | 21.3k | 6.9k | 5.9k | 41.5k |
| C | 337 | 10 | 4.06 | 21.7k | 6.9k | 6.7k | 38.4k |

- HoT healing rises with the kinds: 18.6k at three, 21.8k at four, 25.0k at five, 29.0k at six, 34.8k at
  seven (a fatal wave ends early, so it counts fewer).
- The HoTs run out inside the gap (mean): the best Renew covers 7.4-7.9 s of the 11, Earth Shield 9.0,
  Rejuvenation 5.0, Lifebloom 3.5, Riptide 3.1, Regrowth 2.0, Prayer of Mending 0.5. The class nodes renew one only
  once it is gone (`BuffOnMainTank`), and the rest only land on whoever is hurt most: he is at 100% (median)
  as a wave starts.
- The healers have the time: from 6 s before the summon to 1.5 s after it the two priests fire 3.1 wand shots
  between them, the druid 1.6 Rejuvenations on others, the shaman one Chain Heal on others. Anyone under 45%
  then in 3% of waves.
- And mostly the mana (64 of the traces): medians 47-62% at 2-4 min; under 35% discipline priest 3% of
  waves (2-3 min), 21-24% (3-6 min), 63% (6-8 min), holy priest 1%, 5-10%, 45%, shaman 2-4%, druid 0%.
- In reach: 97% of healers 2 s before the summon, 96% at it, 84% at +1 s, 14% at +2 s. No right wave before
  1:00 killed him (0 of 144).

**Built (Q8):** `sartharion wave hot` (`SartharionHealing.cpp` `WaveHotFor`, MEDIUM_HEAL + 0.9: under the
dispels, the low-health and the group heals, above the medium ones; the holy paladin has no part).
- The side is random and only the summon shows it, so the window opens 7 s before every wave on a clock the
  tick keeps (`UpdateTsunamiClock`, `TsunamiForecastFor`: first at 20 s, then 25 s after the last summon
  `ClassifyTsunamiWave` saw; 1,732 gaps median 25.05 s, as the tracker bot noted them). A left summon shuts
  it, a right one keeps it open 3 s or until he is out of 40 yd.
- Each HoT has its own lead, so a short one is not spent early: Regrowth 7 s, Rejuvenation and Earth Shield 6,
  Renew and Riptide 4, Lifebloom 1.5, Prayer of Mending 1, Wild Growth only once the wave is a right one.
- Each healer casts its own only (both priests a Renew), recasts one only if it would end within 6 s of the
  summon (Lifebloom and Wild Growth 4; Earth Shield under 4 of its charges), none under 35% mana.
- Bots only act for themselves, so a player healing or tanking changes nothing; nothing depends on raid size.
- Half the pre-casts precede a left wave. They heal him there too.

**Reader:** `--wavehots`: kinds that healed him per right wave, their casters, HoT, Beacon, other healing and
damage, the node's casts (its `OK` act rows with the cast beside them), each healer's lowest mana at a right
wave, every fatal wave, the `sartharion.wavehot` gates. Test in `test_obsidian_sanctum.py`.

**Next window should show** (`--wavehots`, per right wave):

- kinds 5.5 or more (4.0-4.2), HoTs and shields 27-30k or more (21-23k): Rejuvenation 90% (59%), Lifebloom
  85% (57-69%), Regrowth 75% (22%), Riptide 75% (38%), Renew and Earth Shield level, Prayer of Mending 45% (30%:
  its 10 s cooldown is not saved for this).
- B's deaths in right waves under 8 of 267 (19); C under 6 of 337 (10). If B still dies in right waves, the two
  healers at (3227, 526) come (Q8).
- Watch: the priests' mana (lowest at a right wave; discipline under 35% from 3:00 in 21-24% of waves), raid
  deaths outside right waves, Wild Growth and Rejuvenation on the raid, `sartharion.wavehot` `mana` gates. Low
  mana earlier than before is a reason to raise the gate or drop the leads before 1:00.

**Q9 (plan): should the main tank leave later for a right wave?** He sets off 0.7 s after the summon (median)
and stands safe at 2.9 s (99% by 3.6), but the wave cannot reach him before ~9.0 s (damage from +3.6 s at
10.5 yd/s, 57 yd to within 8.5 yd of him). So he waits 6 s at the far spot for nothing, and is out of
reach 1.8-10.9 s. Leaving 3 s later makes that 4.8-10.9 s: a third of the gap gone, 3 s more of every healer,
safe by 6.6 s in 99%, 2.4 s to spare. Options: (a) the main tank's own right-wave walk
starts 3 s after the summon; (b) keep. Recommended: (a), after the window that judges r10, so each change
gets its own reading; it moves nobody else and needs no new spot.

**Shared code touched:** none (Sartharion's folder only).

## Round 11 (window 97, build a0e2d1def, 10n; window 96, build 62bd17742, 25n, judges r10)

Read: window 97 jobs 1 and 5 (73 pulls with an end, all traces), window 96 jobs 1 and 4 (62 traces), both
through the reader, the new `--platform` and scratch scans.

**r10 verdict (w96 against w91-92): confirmed.**

| | right waves | died in | kinds of 7 | HoTs and shields | Regrowth | Riptide | Prayer of Mending |
|---|---|---|---|---|---|---|---|
| A | 185 (344) | 0 (1) | 5.76 (4.17) | 28.0k (22.7k) | 61% | 65% | 54% |
| B | 170 (267) | 4 (19) | 5.89 (4.02) | 27.5k (21.3k) | 60% | 73% | 67% |
| C | 195 (337) | 3 (10) | 5.69 (4.06) | 26.6k (21.7k) | 60% | 64% | 58% |

Renew, Rejuvenation, Lifebloom and Earth Shield 94-100%; taken level (40k). B's deaths in right waves 7.1% to
2.4%. 25n met: nothing of it is touched.

**Stop rules.** 10n not polished (0 of 73); not stuck (first 10n round).

**What ends the pulls.** 55 of 73 first deaths came with at least five bots in the realm, 7 more with some, 1 within
10 s after a trip, 10 with nobody in (A 5, B 2, C 3). 135 tanks and 70 healers died on the platform during a trip; 181 trips left one healer
out, 34 none.

| | pulls | reset / wipe | first death | first to die: healer / main tank / off-tank / damage dealer | damage dealers in the realm, 1:29 to it |
|---|---|---|---|---|---|
| A | 24 | 14 / 10 | 2:56 | 12 / 1 / 5 / 6 | 48% |
| B | 25 | 11 / 14 | 2:32 | 11 / 8 / 3 / 3 | 48% |
| C | 24 | 19 / 5 | 2:51 | 11 / 4 / 5 / 4 | 47% |

Wipe or reset is only whether the squad was out when the tanks fell. A typical pull, os12 `615_12` (C): squad in at 2:45, off-tank dead
2:50, the one healer 2:55, main tank 3:06, reset with seven alive in the realm.

**What the 25-man plan does wrong with ten:**

1. The squad took two of three healers (bug, fixed): `OsPortalSquadOf` kept one out at any size.
2. Nobody re-checks it (bug, fixed): 25 of 434 healer entries were by the last healer on the platform (w96 0 of
   304), os1 `615_101`: healer dead 2:59, both squad healers back in 3:07, tanks dead 3:20.
3. No second off-tank, whose job the adds on the raid are (bug, fixed): 1.6 class taunts on an add a pull, his
   10 at 25; an add on a healer 40 of 121 s, in 32 of them within 30 yd with every drake the off-tank's, room for 5.2.
4. All damage goes in for every acolyte (plan, Q10).
5. Not the trouble: positions, the gap healers, the beacon, opener, brake, per-member damage (as at 25), blazes while the
   damage dealers are out (0.3-2 alive, as at 25).

**Built:**

- `OsPortalSquadOf` takes the healers to keep out (Sartharion 2, solo drakes 1 as before): three bot healers send one,
  two send one, four and five still two.
- `LastPlatformHealer` (`sartharion.realm` `lasthealer`): the last living healer outside, player or bot, never enters.
- `OffTankAddTauntTarget`, only in a raid with no second off-tank: his class taunt on a Lava Blaze or whelp on a
  healer, while every landed drake is his and none is inbound.
- Bots only act for themselves; 25n unchanged: five bot healers, a second off-tank, no last-healer entry in w96.

**Reader:** `--platform` (in `--summary`): trips with the healers left out and platform deaths, the damage dealers' share, acolytes,
adds on healers, the off-tank's add taunts, who was alive and shifted at the end. Test `EmptyPlatform`.

**Q10 (plan): how ten players take the three drakes.** Shadron's acolyte makes Sartharion immune and his fire 50% stronger, so
at 25 the squad goes in and it dies in 7 s. At 10 an acolyte takes five damage dealers 15-22 s, Shadron's and Vesperon's
come back 32 s after each death, and the damage dealers spend half the fight on them. Nobody hits Sartharion while a drake lives,
so his immunity costs a 10-man nothing until Shadron is dead.
(a) The 10-man guide's way, three drakes up: ignore Shadron's portal and kill Shadron on the platform; go in only for
Vesperon's acolyte (all five damage dealers, one healer; a second if they die in there, failure 7), kill that one only
and come out. The price is +50% fire on the main
tank from 1:30 to Shadron's death (est. 3:10) without a break.
(b) Three drakes, both realms as now, with r11's one healer in and two out.
(c) Kill the drakes first (each passed alone at 10) and check Sartharion alone.
Recommended: (a). With all three healers out the main tank died in 0 of 281 waves, and 10 of 73 first deaths came outside the
trips. Reckoned from 17.4k a second on drakes: Shadron dead ~3:10, Vesperon ~5:30, Sartharion by 9-11 min; tight at ilvl 213. If two
windows of (a) kill in under half the pulls, (c) is the next question.

**Next window should show** (r11 alone, before Q10): every trip `2 healer(s) left out`, none 0; first deaths of a
lone healer under 10 of 60 (34 of 73); off-tank add taunts 4 or more a pull (medians A 3, B 1, C 1), an add on a healer under
15% of the time to the first death (medians A 19%, B 30%, C 18%); drakes off every tank no worse; no kill expected, the first death later than w97's (2:56 / 2:32 / 2:51). Watch: damage dealers dead in the
realm on the 2:43 trip (failure 7).

**Shared code touched:** `Shared/OSShared` (a defaulted parameter, the solo drakes unchanged).

## Round 12 (window 98, build b59b5c059, 10n, judges r11)

Read: window 98 jobs 3 and 6 (75 pulls, all traces), window 97 jobs 1 and 5 for the baseline; the reader, the new `--pace`,
scratch scans.

**r11 verdict: works as built, not enough.** 213 of 251 trips left two healers out (w97 1 of 216; most others follow a
healer's death), 0 of 75 first deaths were a lone healer (31 of 73), 16 resets (44).

| | pulls | off-tank add taunts, median | an add on a healer | first death | end |
|---|---|---|---|---|---|
| A | 25 | 7 (3) | 19% (19%) | 2:55 (2:56) | 3:31 (3:17) |
| B | 24 | 6 (1) | 15% (30%) | 2:53 (2:32) | 3:15 (2:53) |
| C | 26 | 5.5 (1) | 17% (18%) | 2:57 (2:51) | 3:32 (3:13) |

Missed: an add on a healer under 15% (only B moved), a later first death in A and C. Drakes off tanks no worse.

**Why Flame Breath tops the list.** It is not his facing: of its 148 deaths 45 are the main tank, 102 the raid after his death, 1 earlier. Under Gift and Torment at once it hits for 35-40k (47k at most) on 30k health: 22 of those 43 breaths killed him, from full
health too. Both are up when a trip runs into the next acolyte, and long trips have one cause:

**Late entries.** 98 of 313 trips had a member shifting 3 s or more after the acolyte; 57 of 75 pulls had one at Shadron's second or
Vesperon's first. 163 of the 287 entries met a Twilight Fissure by the portal (a fissure counted 10 s, it blasts at 5.1 s; with a wave behind it,
19 s late on average), 32 a wave alone. os2 `615_31`: ranged in 2:15.8, melee stopped at 2:17.3, in at 2:27, Shadron's
acolyte dead 2:44, Vesperon's up since 2:42, main tank dead 2:40.

**Where the damage goes.** Melee are out of reach of their drake 37% of the time (42 / 34 / 35): walking to a landing while
another drake is down 8%, the walks back to its rear, fissure dodges 6%, waves 7%. At 2:00-2:15 the five do 10-15k a second,
at 0:55-1:05 26k. Heroism, potions and every cooldown go at 1:12-1:27; 15 of Heroism's 40 s run in the realm.

**Also found:** os27 `615_58`, the best pull (Shadron dead 4:15, all ten alive, Vesperon 71%): the squad killed his leftover
acolyte (100 to 32%) under Torment before Vesperon's and died, 4:36-4:42. The last button stayed held under 25% health in 29 of 75 pulls.

**Built, all only in a raid with one off-tank** (25n unchanged):

1. A fissure stops counting when spent and for a squad bot that beats it to the portal (bug).
2. Melee meet a landing only while no drake is down (bug).
3. Realm focus: the add nearest death; a dead drake's acolyte is no target, no reason to stay (bug).
4. Under 30% a shifted bot leaves by the portal unless its focus is at 15% or less (of 264 visits that fell there 126 died, 94 of 147
   deaths had the time from 35%); a damage dealer enters at 60%. Under 80% under Torment it presses its own
   button (Anti-Magic Shell: 0 casts in 75 pulls).
5. Burst on Tenebron from 95%, on the off-tank; Gift holds it only with no drake down; Army of the Dead waits for the whelps.
6. Main tank: a button under both auras, his held one too; no hold under 25%. Off-tank: 60% with two drakes on him.
7. Healers hold X 3244 ±3.5 (17% of their time between waves was over 40 yd from him).
8. The holy paladin runs Fire Resistance Aura (A, B).

Reader: `--pace` (in `--summary`), test `DrakePace`. Shared code: none.

**Q11 (plan): which acolyte first when both are fresh?** Today Shadron's. (a) Vesperon's first: Torment is +75% on everyone and
triples what the squad takes, Gift only +50% fire on the main tank. (b) Shadron's, as now. Recommended: (a).
**Q12 (plan): who stays out of the realm?** Today all five damage dealers go. (a) The mage stays out on every trip and kills blazes and whelps,
then the drake: they are a quarter of what kills the off-tank (1.7k of 6.7k a second) and a third of what the healers out there take, the
platform is short 1.5-2k a second of healing, the acolyte lives 4 s longer, and the priest heals four instead of five. (b) All five, as now. Recommended: (a),
in the window after r12's, so each gets its own reading.

**Can (b) kill?** Not at what the five do now: see State. r12 is worth about +2.5k a second (melee uptime, Heroism on
Tenebron) and fewer dead in the realm, so 21-22k: Shadron 4:33, kill ~9:00, past the healers' mana and with Torment up
40% of the time. What the user's next choice has to weigh: +6k a second, or fewer trips.

**Next window should show** (30 pulls): late entries at Shadron's second and Vesperon's first in under 10 pulls (w98 57 of 75); melee out of
reach under 28% (37%); Tenebron dead by 1:45 (2:02), no second hatch; died shifted under 1 a pull (1.9), retreats 2 or more; Flame Breaths under both auras killing him under 10% of
pulls (29%); first death after 3:10. Watch: threat on Tenebron at 0:36-0:50 (`--drakes`), whelps living longer, the off-tank.

## Round 13 (window 100, build 6b58fc1e0, 10n, judges r12; builds Q11 and Q12)

Read: window 100 jobs 2 and 4 (73 pulls, all traces), window 98's 75 for the baseline; the reader, scratch scans.

**r12 verdict: the raid lives 13 s longer and fewer die shifted; the two fixes meant to add damage did nothing.** w98 in brackets:

| | pulls | first death | end | died shifted | Tenebron dead | melee out of reach | pulls with a late entry at Shadron's 2nd / Vesperon's 1st |
|---|---|---|---|---|---|---|---|
| A | 24 | 3:05 (2:55) | 4:12 (3:31) | 0.5 (2.1) | 1:53 (2:04) | 39% (42) | 19 of 24 (19 of 25) |
| B | 26 | 3:03 (2:53) | 3:45 (3:15) | 0.5 (1.4) | 1:55 (2:00) | 36% (34) | 19 of 26 (20 of 24) |
| C | 23 | 3:11 (2:57) | 3:48 (3:32) | 1.0 (2.3) | 1:54 (2:03) | 37% (35) | 16 of 23 (18 of 26) |

- **Met:** died shifted under 1 (1.9), retreats 5.3 a pull (6.8 / 4.4 / 4.6), damage dealers lost first in the realm 8 of 73 (15 of 75).
- **Half:** Tenebron at 1:12 32% (53%), at Shadron's first acolyte 9% (25%), dead 1:54 (2:03), not 1:45; every pull still hatched.
  Flame Breaths under both auras: 15 of 42 killed him, 21% of pulls (22 of 43, 29%), not 10%. First death 3:08 (2:55), not 3:10.
- **Missed:** late entries (54 of 73 pulls, 57 of 75; the share met by a fissure fell from 1.3 a pull to 0.7, the rest wait out the
  2:25 wave or walk 28 yd from the east spot). Melee out of reach (37%, 37%): the landing walk is gone (15.5 to 0.3 s a pull), and
  the same seconds went into running after the drakes the off-tank drags.
- **Costs.** (1) The first trip: the off-tank or a healer dead at 1:33-1:46 in 13 of 73 (4 of 75). Whelps live 42 s (28) since
  Heroism and potions are gone when they hatch, and Shadron's first acolyte 16 s (13). With Tenebron dead at the acolyte 0 of 10, alive 13 of 63. (2) The first Torment wave met a
  button in 50 of 63 (65 of 65), since none is held under 25%; the main tank died in it in 2 (2). Both come from choices the
  user is being asked about, so neither is backed out: burst on Tenebron took 16 points more off him, and the kept button saved nobody.

**Where the damage goes.** Out of reach 103 melee-seconds a pull, 5.5k a second each: 53 while the off-tank walks a drake (landings 72 yd,
out of a wave and back 116), 31 to and from the portal, 20 standing still in a wave's gap. `615_43` 0:45-0:54: Tenebron stays on his spot under a
left wave, the corridor dodge sends melee from (3254, 563) to Y 551, 13 yd off him, and they stand there 7 s though (3255, 559) is as clear:
`reach melee` is held while a wave lives, and `drake rear` fires only for a bot not behind him. `615_39` 0:48-0:53 the same at the right wave's spot, 12 yd along one gap.

**Built, all only in a raid with one off-tank** (25n unchanged):

1. **Q11**: Vesperon's acolyte counts 10% lower, so it goes first when both are fresh and stays so. It will seldom matter: of 68 overlaps in 73
   pulls 5 were fresh, the rest met a Shadron's already worked on, which r12's nearest-death rule finishes.
2. **Q12**: `PlatformDealer`, struck with the squad: the lowest-guid mage bot. All three designs bring one (arcane), so no composition is without;
   a raid with none keeps out its lowest-guid other caster bot, one with no caster nobody. His death picks no other. While an acolyte is up he
   kills adds within 30 yd, blazes before whelps and the lowest health first, then the drake; between trips he is on the drake. He
   does 2.7k a second in the realm against 6.5k outside, the biggest loss of the five.
3. **Melee's stand under a wave** (bug, `MeleeWaveStand`): in reach of their drake on ground the wave misses, outside the breaths and fissures.
   Review: never ahead of its flank, where a parry hastens the drake on the off-tank; in w100 only such a point was clear
   16% of melee's wave seconds on a drake.

Reader: `--platform` (both acolytes up, which of two fresh ones died first, what the dealer kept out hit), `--pace` (Tenebron at the first acolyte, melee out of reach under
a wave), tests. Shared code: none.

**Q13 (plan): how does a 10-man get Tenebron dead before the first realm trip?** Today the lone off-tank leaves Tenebron's spot at 1:07 and drags him, at about
40%, 45 yd west to meet Shadron: for 12 s he loses 16k a second instead of 38k, 15% of his health, and he is at 9% when the acolyte
comes; the squad then leaves him, Shadron and six whelps on the off-tank for 20 s (failure 2). (a) Shadron is held where Tenebron and Vesperon are, the east rim (3266, 556), taunted as
he comes into range, so nothing is dragged west at 1:07 and east at 2:05, and melee stand outside Flame Breath; and the squad enters the first portal only once a Tenebron at
15% or less is dead (4-7 s, one more breath under Gift). Costs: Shadron is on a healer or caster for 2-4 s, and the walk to the portal is 28 yd, not 16.
(b) Only the second: no new spot. (c) As now. Recommended: (a); it holds whatever Q10's answer becomes.

**Can (b) kill?** No, not with r12, Q11, Q12 and the wave stand: see State. (b) needs 28k a second on the drakes with the squad out, without
Heroism; the raid does 20k, r13 brings about 1.5k and longer trips. The same model with Shadron's portal ignored kills at 7:32 with 21.5k, 6:20 with 25k.

**Next window should show** (30 pulls): melee out of reach under a wave below 40% (56%), in all below 32% (37%); Tenebron dead at the first acolyte in a third
of the pulls (10 of 73); off-tank or healer dead at 1:30-1:50 under 8% (18%); `kept out` with no entry, adds over half of his time with an acolyte up;
an add on a healer under 12% of the time (16%); the drakes lose 24k with the squad out (22.6k). No kill expected. Watch: trips longer
than 24 s, melee killed by Shadow Breath or Flame Breath under a wave, the mage's deaths.

## Round 14 (window 96, build 62bd17742, 25n; the user: melee stay on Sartharion once the drakes are dead)

Read: window 96 jobs 1 and 4 (62 pulls, all traces), the reader with a new `--stretch` over all, scratch scans. No fix is judged:
r13 is not pulled. Figures are the 57 kills', the window's last drake dead at 3:11 / 3:10 / 3:10.

**It is the case, and the last 10% is the worst of it.** Every damage dealer put Lava Blazes first. From the last drake's death:

| | stretch | 70-10%: time, he loses | 10-0%: time, he loses | melee on him 70-10% / 10-0% | on him and in reach | blazes 70-10% / 10-0%, up |
|---|---|---|---|---|---|---|
| A | 267 s | 137 s, 54k/s | 130 s, 9.7k/s | 50% / 4% | 14% | 31 / 204, 1.0 / 9.1 |
| B | 238 s | 123 s, 60k/s | 114 s, 11.0k/s | 55% / 4% | 17% | 25 / 178, 0.8 / 8.3 |
| C | 306 s | 138 s, 55k/s | 169 s, 7.4k/s | 52% / 2% | 13% | 28 / 277, 0.8 / 9.6 |

Above 10% 0.2 blazes a second (91k each, 18k health a second); under it 1.6, which is 145k health a second against the raid's 155k,
so he only lost what splashed. All 4 wipes and the kill with 6 deaths fell in this stretch (the one reset came before it).

**What melee do on him.** Their own damage in reach is 43 / 45 / 50k a second (A / B / C, 5.5-7.2k each; 3.0-3.6k each over the
stretch). They stand at (3246, 513), 19 yd off, 100° off his facing: per pull 3.5 Tail Lashes (4.3k, 2 s stun), 0.4 Flame Breaths (11k), 0.6
Cleaves; a left wave leaves them there. **A right wave costs 16 s, not 11**: damage 2k each until 14 s after the summon, 4.6k at
15, 7.3k at 17 (`s11` scan). The main tank's walk to his right hold turns the tail onto the dodge's path, so `sartharion flank` queues,
fires once the dodge ends and walks them 20 yd west to (3227, 535), where the wave passes 2 s later; on the way back it goes west
again (`615_123` 4:31-4:46). **A wave hit a melee 51 times, 47 of them a pick that changed mid-wave** (blaze: corridor 551, him: 513,
through the band; `615_12` 4:37 took 6 melee), 3 a Killing Spree that cancelled the dodge, 1 a Feral Charge into the wave just past.

**The other questions.** Threat: the brake held 0.00-0.14% of their time; the trace has no threat, and on an assumed 3k a second for the
tank the top melee stays under 90% of him for 4 minutes. Reach: 20.83 yd is right (his 18 + 1.5 + 1.33). Where blazes are: 1% of them on the main tank (93%
out of ranged's reach), every other within 30 yd of five or more ranged. Switching: ranged flip between living blazes 26 times a
minute under 10% at no loss but a warlock's (9.3k at none in 10 s, 6.5k at 5-8). Berserk: his damage does not change under 30%. Burst:
potions, Heroism, Army and elementals all go at 1:14 and Heroism cannot come twice; the 2-3 min buttons are back at 3:10-3:20, so they now
land on him; nothing to hold.

**Built, both sizes, from the last drake's death only** (`sartharion.drakesgone`; a drake alive or circling leaves everything as it was):

1. **Targets**: melee damage dealers on Sartharion; ranged on the nearest blaze in their spell range (28.5 yd plus reaches), else on him.
   Nearest over lowest: ten on one 91k blaze are one volley, and under 10% their area damage does most of it.
2. **Waves** (bug): melee keep the melee corridor whatever their victim is, the nearer gap under a left wave.
3. **Right wave** (bug): for 14 s from its summon the flank tests his tail at rest, not where the tank's swap points it. They wait
   at (3247, 535.5) and come straight back, about 10 s after the summon, for a lash in one wave of three.
4. **No Charge, Feral Charge, Killing Spree** from 3 s before a wave to its end.

Considered, not built: dodging a right wave 3 s later (+2 s of 25; a lash's stun in that window costs all melee the dodge, 20k over 10 s).
Reader: `--stretch`, tests. Shared code: none.

**Expected at 25n** (model, A / B / C): over 10% 115 / 110 / 113 s, under it 30 / 29 / 27 s; kill 5:40 / 5:30 / 5:35 (median 7:28 / 7:09 /
8:35). Under 10% ranged kill 1.0 blazes a second at 10 up and 0.07 more with each blaze more: 15-17 up at his death, 3k a second on the raid.

**Q14 (plan): once Sartharion is under 10% health, should the ranged also stop killing Lava Blazes and hit him?** Under 10% the blazes come
faster than the ranged can kill them (1.6 a second with 91k health each; the ranged kill about 1 a second), so they pile up until he dies, and
every second he lives Lava Strike costs the raid about 16k. (a) Yes, from 10% every damage dealer hits him: he should die in about 14 s instead
of 30, with about 22 blazes alive on whoever they spawned on (4k damage a second over the whole raid). (b) No, the ranged stay on the
blazes to the end: your direction, as built. (c) Only under 5%. Recommended: (a), unless the next window's last 10% already takes under 30 s.

**Next window should show** (60 pulls 25n; `--stretch`): melee on him 95% or more over and under 10%, in reach over 70% (13-17%): 88% away from a right
wave, 25% in its 15 s (3-5%); the stretch under 175 s in every design (267 / 238 / 306), under 10% below 45 s (130 / 114 / 169); no
tsunami on melee from a changed pick (Flame Tsunami ticks 4.0 / 1.2 / 13.3 a pull, under 2); wipes after the last drake at most 1 of 60 (4 of
62); clean A 19 of 20, B 17, C 18 or more. Watch: blazes up under 10% over 20, healers' deaths there, Tail Lash on melee (up to 8 a
pull is the price), the brake over 2%, a melee dead to Flame Breath. 10n: no pull reaches it (`sartharion.drakesgone` stays 0).

## Round 15 (window 102, build 75756280d, 10n, judges r13; builds Q13 (a))

Read: window 102 jobs 1 and 2 (76 pulls, all traces), window 100's 73 as the baseline; the reader with the new `--mtbreath`,
`--landings`, `--whelps`, scratch scans.

**r13 verdict: the wave stand works, the mage out gained and lost.** w100 in brackets:

| | pulls, kills | first death | end | Tenebron dead | Shadron 2:43 | melee out of reach / under a wave | mage dead by 2:10 |
|---|---|---|---|---|---|---|---|
| A | 27, 3 | 3:31 (3:05) | 4:42 (4:12) | 1:34 (1:53) | 48% (61) | 31 / 41% (39 / 62) | 5 (2) |
| B | 24, 0 | 1:42 (3:03) | 3:32 (3:45) | 1:32 (1:55) | 56% (68) | 26 / 36% (36 / 53) | 9 (3) |
| C | 25, 0 | 1:39 (3:11) | 3:28 (3:48) | 1:27 (1:54) | 54% (66) | 26 / 38% (37 / 55) | 16 (1) |

- **Met:** melee under a wave 39% (below 40), in all 29% (below 32); Tenebron dead at the first acolyte 42 of 76 (a third); the mage never entered,
  adds 68% of his time with an acolyte up; died shifted 0.2 a pull (0.7).
- **Half:** off-tank or healer dead 1:25-1:52 7 of 76, A 0, B 1, C 6 (13 of 73; under 8%); an add on a healer 15% (19%; under 12); Vesperon's acolyte first
  in 2 of 6 fresh pairs, so Q11 neither helps nor hurts. The drakes lose 22.5k a second with the squad out (24k): four damage dealers now pace the trips, 24 s (21).
- **Harm:** whelps killed someone before 2:10 in 30 of 76 pulls (8 of 73), the mage in 23. Not backed out: the cause is below, and the mage alive is
  worth 13 points of Shadron at 2:43 (47% against 60%).

**What the kills had.** os13, os19, os7 (A): Tenebron dead 1:28-1:40, Shadron 4:24-5:10, whelps on the off-tank (76 / 61 / 21%) or ghouls, the mage alive, one death in all, at 5:44. Their Divine
Protection ran at 3:40 in two (spent at 1:39 under 25%, so ready for the second overlap), the third's at 2:42 and 4:55. Mana was no
limit. The 24 A wipes had the same Tenebron and realm share (65-70%) and fell to a breath (11), the off-tank (7) or healers (5). **B**: its warrior has
no Ardent Defender; Last Stand went at the first Gift wave (1:35) in 24 of 24 pulls, so 8 of 9 unbuttoned breaths under both auras killed him; he died at 2:45-3:15 in ten
pulls, at 3:41-3:51 in eight. **C**: no beacon, no Fire Resistance Aura, a bear that cannot reach the whelps: 16 mages dead by 2:10, a healer or the off-tank in 6 by 1:52.

**Built, only in a raid with one off-tank** (25n unchanged):

1. **Q13 (a).** Shadron's spot is (3266, 556). *Loose 2-4 s:* from 42 yd he would reach a caster first, and his hit is 9-18k (4 dead in w102), so for his
   landing the off-tank stands at (3259, 551.5), 34 yd from it, inside the 36 a taunt reaches (combat reaches count; the code tested 30 centre to centre), and goes back once he has him. *The wait:* at 15% or less, for
   up to 15 s (12 s at 20k a second; one breath under Gift, 3%), never once someone is shifted. The mage helps. `sartharion.tenebronwait`.
2. **Flame Breath on the main tank** (failure 1, 32 of 73). (a) No button for Gift alone while Vesperon lives: 3% against 56%. (b) A button goes up in the last 1.7 s of the
   breath's cast: pressed as the window opened, 5 s early, a 12 s one covered one breath in 49 of 82 under Torment (A, B); timed it covers two.
   (c) From 1:00 until Shadron dies a paladin main tank runs Fire Resistance Aura whenever no other paladin's reaches him: A resisted 0% in right waves (79% of those breaths without
   it), C 13% all fight, 20.6% with it; 10 of their 33 killing breaths would have left him alive.
3. **Whelps** (failure 4, bug). In 1:15-1:55 the mage cast Blizzard and Flamestrike 489 times in 645, on six 91k whelps at the raid line: all six turned on him
   once the death knight's ghouls left with him at 1:33 (`615_53` 1:31, dead 1:34). Ranged hold area damage within 12 yd of a whelp on no tank while Tenebron
   lives (his 8k a second goes into Tenebron instead) or an acolyte is up; single target as Q12 says. The lone off-tank's add taunt takes them off the mage after healers.

Shared code: none. Reader: three sections, test `LoneOffTank`.

**Q15 (plan): at 10, should the squad stop entering the realm for Shadron's acolyte?** Shadron doubles every Flame Breath on the main tank until he dies; after his death one of 129
killed a tank (at 34% health). From 2:20 to his death the squad is in the realm 70% of the time, so he lives to 4:24 at best, and 32 of 73 wipes are a breath in that time. (a) Never
enter for his acolyte; the squad enters only for Vesperon's. At the 17k a second he loses with the squad out he dies about 2:50, as the first Torment comes, and Gift ends with him. Cost: Gift is up from 1:33 to 2:50, seven breaths at 24k before
resist (19k through; 3% each kill him). Only Sartharion, whom nobody hits then, is immune. (b) As now: both. (c) Enter for his first acolyte only: Shadron about 3:10-3:40. Recommended: (a). It is Q10 (a), which you kept for
the case (b) does not kill; (b) has killed 3 of 76, all in A.

**Next window should show** (60 pulls): Tenebron dead by 1:25 (1:30), at the first acolyte in 60% of pulls, no one hit by Shadron in his first 10 s in 90% (`--landings`: held at once or within 1 s); the mage dead by 2:10 in under 8 pulls
(30), whelp deaths before 2:10 under 10 pulls; breaths under both auras under a button 70% (44%), two breaths a button (`--mtbreath`); Fire Resistance Aura on 95% of A's and C's breaths from 1:00 to his death; main tank dead 2:45-3:15 in B under 4 of 24 (10); first
death after 3:00 in B and C. Kills: A above 3, B and C some. Watch: healers dead to whelps, Shadow Breath on the raid line's east end at 1:16-1:20, adds on healers (the off-tank is 30 yd off), first Gift wave deaths in B.

## Round 16 (window 104, build da72b9f32, 25n, judges r14; window 102 for Q15 (c), 10n)

Read: window 104 jobs 2 and 4 (60 pulls, all traces, `--stretch` over all); window 102's 76 and window 100's 73 traces for the acolytes (new
`--acolytes`, scratch scans). r15 is not pulled and not touched.

**r14 verdict at 25n: every expectation met, confirmed; nothing to back out.** (w96 in brackets)

| | clean of 20 | last drake to kill | model | under 10% | melee on him over / under 10% | on him and in reach: else / right wave's 15 s / all | kill |
|---|---|---|---|---|---|---|---|
| A | 20 (19 asked) | 117 s (267) | 145 | 17 s (130) | 99 / 100% (50 / 4) | 92 / 37 / 78% (14) | 5:03 (7:28) |
| B | 18 (17) | 108 s (238) | 139 | 16 s (114) | 100 / 100% (55 / 4) | 94 / 37 / 76% (17) | 4:52 (7:09) |
| C | 20 (18) | 112 s (306) | 140 | 17 s (169) | 99 / 100% (52 / 2) | 94 / 40 / 76% (13) | 4:59 (8:35) |

Tsunami ticks on melee 0 (4.0 / 1.2 / 13.3 a pull; under 2 asked), Flame Breath and Cleave on melee 0, Tail Lash 3.3 / 2.3 / 2.8 a pull, threat brake 0.0%,
blazes 6-7 up under 10% (27 at most once), Lava Strike 10-12k a second there, nobody dead after the last drake in a kill. Late wipes 1 of 60 (1 asked): B os2, its
warrior main tank dead in a right wave at 1:19 and, revived, at 3:47, no button, no healer in range; the other wipe, B os11, is the same at 2:35, before
the last drake. Both are the known split (`--wavecover`), not r14's. He loses 76-80k a second over 10% and 71-74k under it (54-60k and 7-11k).

**Q14: not built.** The user wants ranged on him under 10% unless that takes less than 30 s: it takes 17 / 16 / 17 s (A / B / C), 10-27 s in the 58 kills, none at 30.

**Built, Q15 (c), only in a raid with one off-tank** (25n: the new notes are read by nothing there):

1. **When the first acolyte is over**: when Gift first falls off Sartharion after it went up, seen by any bot on the platform (its death or Shadron's).
   In 149 pulls of two builds it died 1:42-2:24 and was never alive at Vesperon's first (2:42-2:45). If it were, the squad is in for both and the one nearest
   death goes first, as r12 and r13 have it; once it dies only Vesperon's counts. Shadron dead: his acolyte was already worth no trip.
2. **After it**: no bot enters for Gift alone (`sartharion.realm` says `ignored`); in the realm for Vesperon's the squad kills only that and
   walks out (81 exits with an acolyte still up in w102: 0.8 s median, 4.1 s at p90, nobody died; a live Shadron's acolyte hits for 0.1k a second there).
3. **Who does what under a later Gift**: the four damage dealers and the squad's healer stay out, so three healers and five damage dealers;
   all five hit Tenebron if he still lives, then Shadron. **The mage too**: he takes adds only while an acolyte the squad enters for is up.
   With the squad out the off-tank takes 0.1k a second from blazes of 1.8k, 1.7 up whether the mage is on them or not; Shadron loses 19.2k a second
   with him, 17.7k with him on adds a third of the time.
4. Kept as they were: one healer in and two out, entry at 60% (healers 30%), retreat under 30%, the Tenebron wait, the last healer, Fire Resistance Aura,
   every button rule, ranged's hold near a loose whelp (it still runs under any acolyte).

Entries for Vesperon's first from the platform: he opens at 2:42-2:45, the wave comes at 2:50, so 5-8 s; melee need 2.1-2.9 s from Shadron's spot, no left wave
in the way (one 0-2 s after the portal costs 9-11 s, as at Shadron's second in w102).

**What the numbers say about the price.** The user expects the stretch with both auras to shrink. Per pull it grows: the squad used to end Gift by killing the second acolyte
by 2:44, so both were up 8 / 5 / 2 s (0.6 breaths a pull, 16 of 48 killed him); now Gift is up until Shadron dies, so the whole first Torment,
21-23 s, is both: two breaths, one button. What shrinks is the time Shadron lives, 4:24-5:10 in the kills, to about 3:00-3:45. If the next window
shows main tank deaths at 2:45-3:08, (a) of Q15 (never in) has no such stretch.

Shared code: none. Reader: `--acolytes`, `sartharion.gift` for every Gift reading (`--mtbreath`, `--pace`), test `ShadronsLaterAcolytes`.

**Next window should show, 10n** (60 pulls; r15's expectations stand, `--acolytes`): no squad bot inside for a later acolyte alone (174 / 106 / 111 bot-seconds a
pull); Shadron at Vesperon's first acolyte A 25%, B 35%, C 25% or less (48 / 56 / 52); the drakes lose 17k a second or more under a later Gift with
the squad out; Shadron dead before 3:45 in 50% of A, 30% of B and C (0 of 76), the raid in the realm under 40% of 2:20 to his death (70%); both auras about 22 s a pull, 70% of
those breaths under a button, under 10% killing him (33%); main tank dead to a breath 2:40-4:42 under 15 of 60 (32 of 76). Kills: A 6 of 20, B and C 2 each.
Watch: main tank 2:45-3:08, off-tank under two drakes 2:45-3:30 (more blazes?), squad's late entries for Vesperon's, exits with Shadron's acolyte up.
**25n** (Q14): no change to judge, no window needed for r16.

## Round 17 (windows 105 and 106: builds 282e569a9 and 891b80df7, 10n, judge r15 and r16)

Read: window 105 jobs 2 and 4 (73 pulls, r15+r16) and window 106 job 21 (15 pulls, the same play on the post-merge core), every
trace through scratch scans; `--mtbreath`, `--windows`, `--defensives`, `--acolytes`, `--trips`, `--landings` on the main tank deaths.
Resumed from an earlier run of this round that stopped at a pause; its realm changes are now Q16, not built.

**Verdicts (w105, A / B / C; w106 agrees).** r16: inside for a later acolyte of Shadron's alone 4 / 1 / 3 bot-seconds a pull
(asked none; 174 / 106 / 111); Shadron at Vesperon's first 29 / 32 / 26% (asked 25 / 35 / 25); dead before 3:45 18 / 8 / 10 pulls
(asked 50 / 30 / 30%); the drakes lose 23.4 / 21.1 / 22.2k a second under a later Gift (asked 17k); both auras 23 / 22 / 24 s, its
breaths under a button 73 / 91 / 73% (asked 70%); kills 17 / 2 / 7 (asked 6 / 2 / 2). Confirmed. Main tank dead to a breath
2:40-4:42 in 4 / 14 / 12 (asked under 15 of 60 in all): B misses it. r15: mage dead by 2:10 in 1 / 3 / 3 (asked under 8; 30
of 76 before), whelp deaths by 2:10 in 3 / 5 / 4 pulls (asked under 10; 30 of 76), breaths under both auras buttoned 80% (asked
70%). Confirmed but for B's main tank at 2:45-3:15 (10 of 26; asked under 4 of 24).

**Deaths by mechanic (w105, 73 pulls):** Flame Breath 160, Sartharion's melee 81, Vesperon's 53, Lava Blaze 52, Twilight Shift 51,
Shadron's melee 35, Torment 29, whelps 27, Lava Strike 26. What started each wipe: State's ranking.

**Picked: B's main tank under both auras** (A 2, B 17, C 7 wipes). `--windows` on all 26: B's warrior pressed Last Stand in the
`both` window at 2:40-2:45 in 15 of 17, and died to the second or third breath under it (35-41k through). Last Stand adds health
and cuts nothing; Shield Wall (60%) went unused in 13 of them. `NextTankDefensive` (`RaidTankDefensive.cpp:60`) offers the
warrior's buttons shortest cooldown first, and a running one blocks the next (`PickDefensive` returns it as covering).
Under Gift the main tank also drops Sartharion (the invalid-target trigger, `drop target` at 99; trace 615_89 at 1:26.8) and idles: his
actions fall from 1.5-2.5 to 0.9-1.1 a second and Sartharion's swings land 0.17-0.21 times a second against 0.13-0.14 off Gift.

**Fixes.**

1. Under both auras a warrior main tank presses Shield Wall first, and nothing while it runs; Last Stand follows it
   (`NextMainTankButton`; a human main tank is called the same, `ReadyMainTankButton`).
2. At 10 the main tank keeps Sartharion as his target while Gift is up (`MainTankKeepsTarget` blocks `drop target`).
3. Second, small: healers deal no damage under Torment at 10 (`SartharionHealerTormentMultiplier`). Every damaging hit of theirs
   cost them about 2.5k: 959 procs, 2.36M in 103 pulls, three in four on the priests (the disc priest's wand: 7.7k casts), a third
   in the realm.
4. The post-merge flight: the core no longer raises the drakes' flight speed rate, so `FindInboundDrake`'s `> 2.0` rate test never
   passed in w106 and the landing node (off-tank's landing anchor, melee meeting a landing, no add taunts while one is inbound) went
   dead. A drake now counts as inbound while airborne on a spline ending within 2.5 yd of its landing, ETA the spline's time left.
   Both sizes; boss-local.

**Q16, the realm squad's deaths.** In w105 the squad lost 82 members in the realm before the main tank died: they retreat at 30%
(r12, the user's), but at 2-34 yd from the exit they die in the 1-3 s the walk takes; a left wave summoned in the 9 s before keeps
the exit shut (36); 33 died after the squad's healer had, and a squad down a damage dealer kills the acolyte 1 time in 9. Choice: (a) keep it; (b) retreat at 30% plus 1.5% per yard of walk and keep leaving until 80%, stay only for an acolyte at
6% (not 15%), step out under a left wave the bot outruns to the left corridor, and once a squad damage dealer or the squad's
healer is dead nobody enters for Vesperon's acolyte under Torment (those inside leave unless it is at 20%), leaving Torment up
until it dies or a new squad trip. Recommended (b): it turns most of the 82 into exits, and a short squad's trip feeds the realm
for a 1-in-9 kill. Its code was written (`sartharion.squadshort`, `sartharion.realmretreat`); `--trips` reads the trips either way.

**Next window should show** (10n, 15+ pulls a design, `--windows`, `--mtbreath`, `--trips`, `--landings`): B's main tank on Shield
Wall at the first breath under both auras, Last Stand after it; B's main tank dead to a breath 2:40-3:10 in under a third of B
(17 of 31); his `drop target` gone under Gift and swings on him near 0.14 a second; Torment procs on healers' own damage near none
(about 9 a pull); `sartharion drake landing position` firing again (about 8 a pull, none in w106) and Shadron held at once.
Clean kills: A 8 of 10, B 4 of 10, C 5 of 10. Watch: realm deaths (Q16), C's Divine Protection spent before Torment, Judgement of Light gone under Torment.
**25n:** the landing read is shared; a 25n window should show landings held as in w104.

Shared code: none (all under `src/Ai/Raid/OS/Sartharion`). Reader: `--trips` (Vesperon's acolytes, the realm's damage, healers'
Torment procs), test `VesperonTrips`.

## Round 18 (window 107, build 4d5cf030b, 10n + 25n, judges r17, builds Q16 (b))

Read: window 107 job 9 (10n, 30 pulls, one a pool) and job 10 (25n, 15 pulls), every 10n trace through `--deaths`, `--mtbreath`,
`--defensives`, `--windows`, `--landings`, `--portal`, `--trips`, `--acolytes`, `--pace` and the new `--exits`, and scratch scans
of Torment procs and swings on the main tank; the 25n traces' `--landings` against window 104's.

**Deaths (10n, 30 pulls, median 2):** Flame Breath 37 (10 pulls), own Twilight Shift 17 (8), Sartharion's melee 16 (8), Vesperon's
16 (7), Torment 14 (9), Shadron's 14 (7), Lava Blaze 11 (6), Shadow Breath 8 (6). What started each of the 12 wipes: the realm
squad 6 (B os5, os8, os23, os29; C os18, os24), the main tank to Flame Breath 4 (A os25, B os17 and os20, C os27; 3:03-3:43), the
off-tank 1 (A os28), a platform healer 1 (B os2). 25n: 15 kills, 8 deaths in all (Vesperon's melee 4, Tenebron's 2).

**Picked: the realm squad (Q16 b, the user's answer).** `--exits` on all 30: 37 deaths inside. 19 had been called out under
30% and died before the exit took them; 19 died under a left wave with the exit held, 13 of them with a moment under
the new line when the walk plus the dodge to the gap beat the wave front (os8 Obsiak and Obsiag at 0 yd, os23 Obsxai and Obsxaj
at 0 yd); 25 died with the squad short a member; 16 stayed for an acolyte at 15% or less, 8 of them with it at 7-15% (os8
Obsiaj, acolyte 9%). A short squad went in for Vesperon's acolyte 12 times, killed it in 8 and lost 16 members (w105 1 kill in 9).
Root cause: `RetreatsFromRealm` (`Jobs/SartharionRealm.cpp`) called out at a flat 30% whatever the walk, dropped the call once
healed back over it, and held the bot in for any acolyte at 15%; `SartharionExitTwilightPortalAction::Execute`
(`Classes/SartharionActions.cpp`) refused the exit whenever `WaveClearsY` failed, so a bot at the exit stood still under a wave it
could outrun; `TwilightRealmWorthEntering` sent a squad with a dead member in for Vesperon's acolyte.

**Fix (10 only, on `loneOffTank`):**

- `UpdateRealmRetreat` (tick) puts a bot in `sartharion.realmretreat` under 30% plus 1.5% a yard of walk past the exit's 7.78 yd
  reach (`PortalUseReach`), holds it until 80%, and keeps it in only for an acolyte at 6% or less. `RetreatsFromRealm` reads it.
- `OutrunsLeftWave` (`Jobs/SartharionTsunami.cpp`) lets the exit through under a left wave when the walk to the reach (1 yd inset)
  and the dodge to Y 551 at 7 yd/s, plus 0.6 s, beat the front (8.5 yd half width ahead of a centre leaving X 3211 at 3.4 s at
  14.5 yd/s). Review refit it from 3.6 s at 10.5 yd/s: the wave speeds up to ~15 yd/s, and over 482 left waves (the 75 newest
  traces) the old front ran 0.3 s late at the median, 0.9 s at worst; the new one is the earliest. Outrunnable realm deaths in
  w107: 10 of 19, was 13.
- `UpdateSquadShort` sets `sartharion.squadshort` once a damage dealer of the squad or every healer sent is dead.
  `TwilightRealmWorthEntering` then keeps it out of Vesperon's acolyte (`sartharion.realm` `short`), and a bot inside with Shadron's
  trip done or Shadron gone gives up (`giveup`) unless the acolyte is at 20% or less. Shadron's first is still entered.
- Reader `--exits`: when the squad went short, bots kept out, give-ups; each realm death with the leave line, the walk, the call,
  the acolyte, the wave and whether it was outrunnable, the squad. Tests `RealmExits`.

**Next window should show (10n):** realm deaths well under 37 in 30 pulls and the realm no longer the top wipe starter; `retreat`
calls at 30-50% from 2-15 yd; deaths under a left wave only where `--exits` reads no outrun; `short` skips and `giveup` calls.
Watch Torment uptime and main tank breath deaths in pulls where a short squad skips Vesperon's acolyte (it lives longer now), and
a healed retreater re-entering at once (entry 60%, release 80%). 25n untouched by the gate: 15 of 15 again.

**Verdict on r17** (window 107: 10n A 8, B 3, C 7 of 10 clean, expected 8 / 4 / 5; 25n 15 of 15):

- Warrior Shield Wall first under both auras: confirmed. First in every B pull; B's main tank dead to a breath 2:40-3:10 in 2 of
  10 (w105+w106: 15 of 17 died under Last Stand). Main tank dead to a breath 2:40-4:42 in 9 of 30 pulls (A 2, B 4, C 3), was 30
  of 73. B's shortfall is the realm, 4 of its 7 wipes.
- Sartharion kept targeted under Gift: confirmed, no `drop target`; swings on the main tank 0.12-0.15 a second under Gift, 0.15-0.17
  off it.
- Healers hold damage under Torment: partial. Procs 6.0 a pull (9.3), 14k a pull (23k); 73 of 179 come from their own Twilight
  Shift, which the hold doesn't touch.
- Landings off the glide spline, both sizes: confirmed. 10n landing node a median 7 acts a pull (none in w106); Shadron held at once
  (median 0.0 s, 17 of 30), hits on others at Shadron's and Vesperon's 7.3k and 3.1k (w106 12.3k and 7.8k). 25n against w104:
  Tenebron held a median 1.10 s (0.32 s), hits on others at Tenebron's 4.6k (6.3k), Shadron's 1.1k (1.4k), Vesperon's 9.4k (15.1k);
  Vesperon landing deaths in 3 of 15 pulls (18 of 60). Watch Tenebron's slower hold.

## Round 19 (window 108, build f33624de4, 10n + 25n, judges r18; stuck)

Read: window 108 job 5 (10n, 30 pulls) and job 6 (25n, 15); every 10n trace through `--exits`, `--trips`, `--acolytes`, `--windows`,
`--mtbreath`, `--tankheal`, `--deaths`; postmortems of the seven wipes' main tank deaths and the nine realm healer deaths; scratch
scans of healer externals and tank buttons per pull, and of button presses against breath landings over w105-w108 (10n).

**Stop rules.** Not polished: 10n A 8, B 10, C 5 of 10 clean; 25n 15 of 15. **Stuck:** the main tank under both auras was picked
in r12 (buttons under both auras), r15 (timed to the breath, none for Gift alone, his Fire Resistance Aura) and r17 (a warrior's
Shield Wall first) and still starts 4 of the 7 wipes (os30's, a fifth, came under Torment alone). Each fix held for its
target: dead to a breath 2:40-4:42 in 30 of 73 pulls (w105), 9 of 30 (w107), 7 of 30 now, all paladins. Nothing changes until
Q17 or a waiver.

**Verdict on r18** (w107 in brackets): confirmed for the realm. Realm deaths 13 (37), none started a wipe (6 of 12); B 10 of 10 (3).
Of the 13, 9 are the squad's healer (failure 2 in State), 6 died under a left wave, 1 of them outrunnable (19, 10); 1 stayed for an
acolyte at 15% or less (16); 6 were called out first. A short squad kept bots out of Vesperon's acolyte in 19 pulls and gave up
inside in 13. The watch item came true: a give-up under Gift left both auras 31 s (os21, a hunter dead to Pyrobuffet 2:48), 42 s
(os25, the squad's healer dead 3:04) and 41 s (os24); the paladin main tank died at 3:11 and 3:22 and lived in os24 on a Guardian
Spirit at 3:12.

**Deaths (10n, 105, median 1.5):** Flame Breath 32 (7 pulls), Sartharion's melee 18, own Twilight Shift 10 (9 pulls, the realm
healer), Vesperon's melee 8, Lava Blaze 6, Shadow Breath 6, Shadron's melee 5, whelps 5, Pyrobuffet 3, Torment 3. Wipe starters:
the main tank 5 (A os19; C os3, os18, os21, os30), platform healers 1 (A os25), the off-tank 1 (C os12); the main tank died in all 7.

**The failure (stuck): the paladin main tank under a both-aura overlap past 25 s.** Killing blows were single breaths: os3 30.4k
at 92%, os12 32.7k at 93%, os19 33.7k and os21 33.8k at 100%, os25 30.0k at 98%, os18 27.4k at 60%; each time Ardent Defender's
save had gone 10-51 s before and Divine Protection was on Forbearance. Both auras lasted 20-27 s in 11 of 13 A / C kills; in the wipes 29 (os12),
31 (os21), 30 (os19), 39 (os18), 42 s (os25). Two roads to a long overlap:

- Vesperon's second acolyte (3:33-3:39) with Shadron alive at 12-16%: os12, os18, os19, all wipes, 2-15 s after it spawned. Shadron
  was 51% and 60% at 2:40 in os19 and os18 (a ranged dead at 0:57 to Shadow Breath; a 41 s first trip). The squad then enters and
  leaves him to the mage. In kills Shadron died 3:06-3:36, before that acolyte.
- r18's give-up under Gift (above): os21, os25.

os3 is a third, smaller cause: Divine Protection at 2:49.199, breaths on him at 2:50.828 and 3:01.263, 10.43 s apart; it ran out
64 ms before the second. Over 347 button presses inside a breath's cast (w105-w108), all 233 made within 1.5 s of the landing
covered two breaths; 18 of the 114 made earlier missed the second (breaths 10.4-11.1 s apart). The press follows the window by
0-0.3 s in 121 of 141, 1.35 s at most. `BREATH_BUTTON_LEAD_MS` 1700 to 1300 (`SartharionWindows.cpp:29`, 10n only) covers two
breaths up to 10.6 s apart; 1 of 141 presses would then land after the first breath. Built only with a waiver.

Guardian Spirit, C's holy priest's: generic, on whoever falls under 15% first. It went to others before 2:40 in 7 of 10 C pulls
(0:02-1:31; os21's priest cast it on himself at 1:31 and died at 1:43), to others inside an overlap in os6 and os12 (3:40, the main
tank dead at 3:41), to the main tank in os18 (3:11), os24 (3:12, lived) and os15 (3:53).

**Q17 (plan): how should a 10-man end or survive Gift and Torment together past 25 s?** A paladin main tank has one button, locked
2 min after use, and Ardent Defender's one save; past that each breath kills him about half the time.
(a) When Vesperon's acolyte comes up while Shadron lives at 25% or less, the squad stays on the platform and finishes him (14-19 s
at the 21-28k a second the drakes lose with the squad out, against 19-31 s for a trip), then enters. Meets os18 in time (Shadron
dead about 3:47, the main tank at 3:52), os19 barely (3:41 against 3:42), os12 not (2 s in). At Vesperon's first it meets 17
of 29 pulls, shortening that overlap but adding Torment alone (13-16k breaths); r16 judged that case even, so (a) may be limited
to his second and later.
(b) While Shadron lives, a short squad still enters and stays for Vesperon's acolyte; r18's skip and give-up start at his death.
Meets os21, os24, os25; a short squad lost 1.3 members a trip and killed it 8 times in 12 (w107).
(c) C's holy priest keeps Guardian Spirit for the main tank, cast as a breath lands under both auras with no button up and him in
reach. Meets os3 and os12 once each. (d) None of these.
Recommended: (a) for Vesperon's second and later acolytes, (b) and (c), with a waiver for the lead fix; all at 10 only. On w108
that turns C's os3, os18, os21 (C 8 of 10) and likely A's os19, os25; B had no such pull.

**Not picked.** The realm healer (State failure 2): Shadron's leftover acolyte melees her at the portal, against r16's 0.1k a second
on the squad. Whelps at 1:30-1:43 (5). os25's platform healers; os12's off-tank. 25n: no wipe, 10 deaths, nothing new.

**Next window:** nothing changed for Sartharion; a re-pull of this build only re-measures r18.

Shared code: none touched.

## Round 20 (no pulls since window 108; builds Q17 (a), (b), (c) and the waived lead fix, 10n only)

Read: State, r19, window 108 job 5 (10n, 30 pulls, build f33624de4); a scratch scan of every both-aura Flame Breath on the
main tank in A and C's wipes and overlaps (os3, os6, os9, os12, os15, os18, os19, os21, os24, os25, os27, os30): button up,
Ardent Defender's 66233 lockout, Guardian Spirit, damage through.

**Stop rules.** Not polished: w108 10n A 8, B 10, C 5 of 10. Stuck (r19) waived by Q17's yes (2026-12-05).

**Verdict on r19:** none, it changed nothing and nothing was pulled since. Deaths are r19's (w108): Flame Breath 32 in 7 pulls,
all on the main tank's death; the paladin main tank started 5 of 7 wipes.

**The failure (r19's, unchanged): the paladin main tank under a both-aura overlap past 25 s.** New from the scan: the first
unbuttoned both-aura breath met a ready Ardent Defender in all 12 traces, and the first lethal one was saved by it in the 11
that had one (0k through: os3 and os15 2:40, os12 3:00, os6, os18, os19, os21, os24, os27, os30 3:01, os25 3:11; os9 met none
lethal); the killing breath came with the lockout up: os3 3:01 (30k), os12 3:41 (32k), os21 3:11 (33k), os18 3:52 (27k; 3:41 took 25k and lived), A os19
3:42, os25 3:22. So a Guardian Spirit cast beside a ready Ardent Defender would mostly go unused (the core orders neither
absorb, and the save fired every time), and one cast at the next breath meets the killing one in os3, os12 and os21. It lasts
10 s and breaths land 10.2-11.1 s apart, so it covers one breath only: os18's 3:41 cast would expire before 3:52.

**Fix (all 10n, `LoneOffTankRaid`; 25n play unchanged):**

- (a) `UpdateVesperonTrip` (`SartharionRealm.cpp:307`): a platform bot's tick reads Torment off the main tank; its first fall
  latches `sartharion.vesperontrip`; a later rise with Shadron landed at 25% or less (`SHADRON_FINISH_PCT`, line 39)
  latches `sartharion.finishshadron` until Shadron dies or Torment falls. While it holds, `TwilightRealmWorthEntering`
  (line 135) keeps the squad out (realm call `shadron`), the mage's add pick follows it back to the drake, and Vesperon's
  adds are not worth killing (line 199), so anyone shifted walks out. Decided once at the rise, so the squad never splits
  on a Shadron crossing 25% mid-walk.
- (b) A short squad enters Vesperon's acolyte while Shadron lives (line 135), and its give-up waits for his death (line 100).
- (c) `GuardianSpiritKept` holds the holy priest's `guardian spirit on party` while Shadron and Vesperon live
  (`SartharionDefinition.cpp:122`); `sartharion guardian spirit due` / `sartharion guardian spirit` (`ACTION_RAID + 7`) casts
  it on the main tank while a Flame Breath is cast on him under both auras with no button running past the landing or
  ready, Ardent Defender spent (no talent counts as spent), him within 40 yd and in sight (`SartharionHealing.cpp:109`,
  note `sartharion.guardianspirit`). The whole 2 s cast serves: GS lasts 10 s, and a priest mid-heal cannot cast until done.
  Bots only (`IsOsDutyBot`), as every OS duty.
- Waiver: `BREATH_BUTTON_LEAD_MS` 1700 to 1300 (`SartharionWindows.cpp:30`); `FlameBreathLeftMs` (line 101) now serves both.
- Reader: `--mtbreath` counts breaths under Guardian Spirit and tallies its calls; `--exits` lists the Shadron holds and the
  bots held out; tests extended.

**Next window should show (10n):** no squad bot shifted for Vesperon's acolyte while `.finishshadron` is 1, and Shadron dead
within about 20 s of it; no `giveup` while Shadron lives; in C, Guardian Spirit on the main tank only during both-aura
breaths (none on others before 2:40) with `due` after Ardent Defender's save; buttons covering two both-aura breaths 10.4-10.6 s
apart. Overall: C at 8 of 10 clean with A and B holding 8, the paladin main tank's breath deaths past 25 s of both auras down
from 4 of 30 pulls. Watch: Torment alone longer when the squad finishes Shadron first (13-16k breaths, r16 judged even).

Shared code: none touched.

## Round 21 (window 112, build 27261bc0f, 10n, judges r20)

Read: State, r20, window 112 (10n, 30 pulls, r20) and window 108 job 5 (r18/r19); `--mtbreath`, `--defensives`, `--exits`,
`--deaths` and the new `--bothbreaths` on every w112 pull and on w107/w108's B and C pulls; Guardian Spirit keep vetoes
against the deaths within 4 s in every w112 C pull.

**Stop rules.** Not polished: A 6, B 6, C 6 of 10. Stuck: the both-aura failure is picked a fifth time; Q17's waiver covers
r20's parts, and r21 only fixes (c)'s miss.

**Deaths (12 wipes, by the death that started each):** the main tank to a both-aura breath 6 (B os14, os17, os20 3:01; A os28
2:51; C os9, os18 3:11); the off-tank 3 (A os25, C os21 2:47, C os27 3:05 after a healer to a Lava Blaze 2:59); Lava Strike
A os19; early deaths B os5; the realm healer A os7. By mechanic Flame Breath 45 in 11 pulls (first 3:11 median), Sartharion's
melee 26 in 9, Vesperon's 20 in 11, Lava Blaze 12 in 9: the deaths after a tank falls.

**Verdict on r20, each part on the pulls where it fired and where it did not:**

- (a) never fired: no `.finishshadron` 1, Shadron died before Vesperon's second acolyte in every pull. It cannot cost a pull.
- (b) fired in os5, os9, os11, os19, os21, os25: 1 kill (os11), the first death before it in 3. w108's r18 skip lost 4 of 4
  short squads. Even: kept.
- (c) cast twice: os9 2:59.5 saved the 3:01 breath (0k through), the tank dead 3:11 (Ardent Defender spent 2:51, Divine
  Protection 1:40); os24 3:09.8 ran out unused, Torment fell before the 3:11 landing. Missed os18 (below). The keep vetoed
  the class node at 2:46.6 in os21 with the off-tank at 32% on Shadron and Vesperon; he died 2:47.5 and the pull wiped. Other
  deaths within 4 s of a veto: os9 2:56 in the realm, os18 3:16 after the main tank, os12 1:36 a ranged to a whelp in a clean
  kill. C's main tank breath deaths 4 to 2,
  C clean 5 to 6. Kept: the keep cost os21, but without it the spirit goes to whoever falls under 15% first (before 2:40 in 7
  of 10 C pulls, w108), so Q20 narrows it instead.
- (d) Divine Protection took two both-aura breaths in 16 of 17 A / C pulls (w108 13 of 18); every B Shield Wall took two.
  Confirmed.
- B fell 10 to 6 with no r20 part on it: no holy priest, (b) not in os14/os17/os20, Last Stand at 2:59-3:00 as in w107/w108.

No r20 part explains the drop: kills 18 / 23 / 18 in w107 / w108 / w112, and w107 lost B to the same 3:01 breath 3 times.

**B's 3:01 breath (`--bothbreaths`, B of w108 and w112):** Shield Wall from 2:40 covers 2:40 and 2:50, Last Stand from
2:59-3:00 the 3:01. After a right first Torment wave: nearest healer 43-50 yd, no Fire Resistance Aura, 37-44k through
(w108 os5, os11, os23, os26, os29 lived at 37-42k; w112 os14 44k, os20 41k died). After a left one: 27-36 yd, aura up,
17-24k (w112 os17 37k under it, died at 83%). Q18.

**A os28, C os9:** Divine Protection at 1:39 / 1:40 under 25% on a Gift breath (r12: no hold there), so 2:40 met Forbearance:
os28 Ardent Defender 2:40, dead 2:51 (31k through); os9 Ardent Defender 2:51, Guardian Spirit 3:01, dead 3:11 (36k). Q19.

**The failure fixed: C's Guardian Spirit missed a killing breath (os18).** At 3:11 (landing 3:11.287) Divine Protection was
spent on 2:40 and 2:50, Ardent Defender's save on 3:01 (0k through), the spirit ready; the priest cast Prayer of Healing
3:09.089-3:11.327 across the landing, and 33k through killed the tank. Root cause: a bot mid-cast runs no trigger
(`PlayerbotAI.cpp:336-417` yields while a spell prepares), so `sartharion guardian spirit` (`SartharionDefinition.cpp:71`)
could fire only after the heal, past the landing; r20's "the whole 2 s cast serves" held only for a free priest (os9, os24).

**Fix (10n, `LoneOffTankRaid`):** `InterruptForGuardianSpirit` (`SartharionHealing.cpp:297`), from every bot's
`TickSartharion` before the tracker gate (`SartharionTick.cpp:66`): while a Flame Breath is cast, a holy priest duty bot on
the platform with the spirit off cooldown, a `due` call, and a cast still running 0.5 s before the landing or any channel
(`CastOutlastsBreath`, line 149) gets `RequestSpellInterrupt()` and a `sartharion.guardianspirit` `interrupt` note; his next
update cuts the cast (`PlayerbotAI.cpp:346`) and the existing node casts the spirit. `GuardianSpiritCall` is split so both
share its checks; `GuardianSpiritDueOn` keeps the `unable` step. Reader: `--bothbreaths` (wave and how long it ran, nearest
platform healer, button / Fire Resistance Aura / spirit, before and through, the priest's cast across the landing), tested.

**Next window should show (10n, C):** `interrupt` notes followed by a `due` and the spirit on the main tank before the landing;
no killing both-aura breath on C's main tank with the spirit ready and the priest casting across it in `--bothbreaths`. A and
B unchanged by r21; their both-aura deaths wait on Q18 and Q19, os21's kind on Q20.

Shared code: none touched.

## Round 22 (window 115, build 2424ffe5f, 10n, judges r20 and r21; builds Q19 (a), Q20 (a))

Read: State, r21, windows 115 (r21), 112 (r20) and 108 job 5 (r18/r19); per pull of all 90 `--summary`, `--windows`,
`--mtbreath`, `--bothbreaths`, `--exits`, `--deaths`, plus scratch reads of each wipe's first deaths, the 2:40 breath
against Torment's arrival, every main tank button, Guardian Spirit casts against the deaths, the short squad's entries,
the off-tank's last 12 s, the first Vesperon trip's realm deaths with the 2:25 and 2:50 wave sides, Hymn of Hope.

**Stop rules.** Not polished: A 5, B 5, C 4 of 10. Stuck waived (Q17); this round builds the user's answers.

**Deaths (16 wipes):** by start in State's ranking: early 6, the main tank to a breath 5 (B os17, os26 3:00-3:01, os23 2:40;
A os10, C os3 3:00), the off-tank B os5, the realm C os21, B os29, platform A os7, C os15. By mechanic Flame Breath 56 in 15
pulls (first 3:10 median), Sartharion's melee 32 in 13, Vesperon's 29 in 13, Lava Blaze 22 in 13, Shadron's 19 in 8.

**What raised the wipe rate (10n kills 23 / 18 / 14 of 30, w108 / w112 / w115).** Early deaths are steady (5 of 9, 4 of 6,
6 of 9 such pulls wiped). Wipes with nobody dead before 2:30 went 2 of 21, 8 of 24, 10 of 21, from classes that each grew
on its own: B's 3:00-3:01 breath 0 / 3 / 2 (plus w115 os23 at 2:40 and os29 at 3:10), Divine Protection spent under 25%
before Torment w112 os28, os9, w115 os10, os3, the off-tank dying first with two drakes 1 / 3 / 6, first-trip realm deaths
0 / 2 / 7 pulls (6 of w115's under a left 2:50 wave). The breath against Torment's arrival moved too (State, At 10); it
decides whether the 2:40 breath meets a button. Vesperon's first acolyte took 23.5 / 26.0 / 25.4 s (medians), Shadron at
2:43 21 / 20 / 27%. Hymn of Hope in the realm 4 / 8 / 8 pulls, one linked to a wipe (w115 os30): watched only.

**Each r20 / r21 part on the pulls where it fired:** none cost a pull, none taken out.

- r20 (a) `.finishshadron` latched in w115 B os8 (3:36) and A os28 (3:44), both kills; never in w112.
- r20 (b) the short squad entering while Shadron lives: 4 kills in 11 firings over w112 / w115, r18's skip 1 in 5 (w108).
- r20 (c) the Guardian Spirit cast saved the 3:09-3:11 breath (0k through) in w112 os9, w115 os18 (a kill), os21, os30;
  the keep cost w112 os21 only, which Q20 narrows. w115 C's only main tank breath death (os3) was `reach`, after
  Divine Protection went under 25% at 2:36.
- r20 (d) the 1.3 s lead: every w115 A / C press covered two both-aura breaths; no press missed its window.
- r21 never fired: no `interrupt` note in w115, no priest cast across a killing breath.

**Q19 built (A, C).** w115 A os10: Divine Protection at 1:39.5 under 25% on a Gift breath, the both window at 2:40.7 found
Forbearance, Ardent Defender saved 2:50, 3:00 35k through killed him. C os3: pressed at 2:36.1 under 25%, it covered the
Gift-only 2:40 and was gone for 3:00 (34k). Fix: `WindowHeld`'s `Low` case at 10 is `DivineProtectionKeptForTorment`
(`SartharionWindows.cpp:148`): a paladin main tank, Vesperon alive, Torment not yet on him nor his first trip over,
Ardent Defender unspent and Divine Protection his ready button. Ardent Defender fires only on a killing blow, so a tank
healed back up spends nothing. `SartharionMainTankForbearanceMultiplier` (`SartharionMultipliers.cpp:117`) now also bars
every paladin's Lay on Hands on the main tank meanwhile: its Forbearance would lock the kept button. `ArdentDefenderReady`
moved from the healing job to `SartharionWindows` for both.

**Q20 built (C).** `GuardianSpiritKept` (`SartharionHealing.cpp:280`) lets the priest's class node go when
`GuardianSpiritYieldsToOffTank` (line 142) holds: his `party member to heal` is the off-tank, both alive, and the main
tank has a button running or ready with Ardent Defender unspent. Its note `sartharion.spiritkeep` says `keep` or
`offtank` each time the node is weighed (review: its own key, since on `.guardianspirit` it would flip with the call
every tick of a both-aura breath). Reader: `--mtbreath` prints `Guardian Spirit keep: held the class node N, first; let
it go to the off-tank N, first; cast on the off-tank <times>`, tested.

**Next window should show (10n):** A / C: `low held` on the paladin main tank before 2:40 when under 25% with Ardent
Defender unspent, no Divine Protection before Torment's arrival while that save is unspent, and no main tank death at
2:50-3:00 with it spent before 2:40; no Lay on Hands on him while `low held`. Watch: a death under 25% before 2:40 with `low held` (two hits inside the
heal, Ardent Defender's save then the next). C: `offtank` notes with the spirit on the off-tank only while the main tank
holds a button and Ardent Defender, `keep` otherwise; no off-tank death right after a `keep` in that state. B unchanged
(Q18); 25n unchanged. Next pick after r22's window: the off-tank under two drakes or the first trip's realm deaths under
a left 2:50 wave.

Shared code: none touched.

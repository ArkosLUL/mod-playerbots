# Polish log: Sartharion (25N, three drakes)

Trace slug `sartharion`, raid `os`, DC scenario `os-sartharion`: dropped on the platform's south floor
at (3236, 500), 52 yd from him; DC engages him on the main tank; every trash entry despawned (his engage
calls in every creature within 500 yd); all three drakes up, the hard mode. A wipe despawns the drakes
still alive or killed in the pull and respawns them 20 s later. Comps: 25 3 tanks, 5 healers (one holy
paladin), a hunter or two; 10 2 tanks, 3 healers, a hunter. Main tank / off-tank / second off-tank: A
prot paladin / prot warrior / blood DK, B prot warrior / prot paladin / bear, C prot paladin / blood DK
/ bear. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--waves`, `--corridor`, `--drag`,
`--offtank`, `--drakes`, `--realm`, `--targets`, `--windows`, `--defensives`, `--beacon`, `--portal`,
`--tankheal`, `--wavecover`, `--drakebreath`, `--flamebreath`, `--loose`, `--deaths`), tests in
`tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions:
`docs/raids/obsidian-sanctum/sartharion.md`. Older rounds: `history/sartharion.md`.

## State

Done rule: 8 of 10 clean kills per roster design at 25n, then the 10n check. The report counts a
kill whatever the drake count: confirm three drake landings in `--offtank` (a `Tenebron`, `Shadron`
and `Vesperon spot` anchor each; `landing` is only inbound) for each counted kill.

**Fight model (windows 80-92).** Drag settles by 0:10. Flame Breath every 10 s: the first lands at
0:08 mid-drag (1-3 hit every pull), the second at ~0:18. Waves at 20 s, then every 25 s (0:20, 0:45,
1:10, 1:35, 2:00 ...), side random. Tenebron lands ~0:40, Shadron 1:13-1:18, Vesperon 2:11-2:15. Gift
of Twilight (Sartharion immune, +50% fire) at 1:30-1:35, again at 2:09-2:26 while Shadron lives; the
squad (17 DPS, 2 healers, the second off-tank) is in the realm ~1:30-1:46, melee back onto a drake.
Twilight Torment (+75% fire and shadow taken) 2:43-2:47 for ~10 s, again ~3:28 while Vesperon lives.
The main tank has 31-33k health; his Flame Breath is 17k median to 1:35, 22k (33k at most) in
1:35-1:50, 9k once Shadron is dead; melee 9-10k to 1:35, 16-17k after 3:05, every 1.4 s by then. What
kills the raid: the main tank dies in a right wave, out of every healer's reach for ~9 s; Sartharion
turns on the raid (`--loose`).

**Composition status.** Window 92 (4680e14ab, r8): A 15 of 20 clean, B 10, C 17 (16 each needed); all
47 kills of the 62 with three drake landings. Window 91 (59007f607, r7): A 17, B 13, C 12; all 51 kills
of the 66 with three. Clean per 10: w81 (r1) 3/1/3, w84 (r2) 5/2/3, w85 (r3) 5.5/2.5/3.6, w88 (r5)
5/2.7/5, w90 (r6) 6.5/3/7, w91 (r7) 8.5/6.5/6, w92 (r8) 7.5/5/8.5.

**Open failures, ranked (w92, 62 pulls):**

1. Main tank dies at a right wave: first death between a right wave and the next 17 of 62 (A 1, B 10,
   C 6), left 2. Q8. A paladin survives on Ardent Defender; B's warrior has none.
2. Shadow Breath on the raid: 35 dead before the main tank (A 32). The second off-tank took the drake,
   the off-tank's taunts met an immune one, or a chase turned another drake. r9.
3. Flame Breath on melee behind Shadron, 1:30-2:00: 26 dead in 9 pulls (A 19 in 5). r9.
4. Vesperon at his landing (2:12-2:20) on melee, healers, ranged: 26 dead in 20 pulls; the off-tank is
   still on his way from Shadron's spot (43 yd, sent 3 s ahead). Next pick.
5. Tenebron's first seconds: 18 melee deaths in 14 pulls (w91 27, w90 35).
6. The main tank's soulstone stands him up at 14% under the same wave: dead again within 7 s in 5 of B's
   10, three of them with Shield Wall held for the Torment wave.
7. Twilight Shift: 4 dead in os9 `615_10` 2:29-2:53 (C's one kill over 5 deaths), not re-checked.
8. Whelps 1:21-1:58: 3 (w90 14). Pull swap at 0:01-0:03: 3 dead, all A (w91 9).

**Fixes in place:**

- r1 portal walks go onto the portal. Confirmed w81.
- r1 shifted bots skip the opener. Confirmed w81.
- r2 area taunts zeroed for assist tanks near him. Confirmed w85.
- r3 Q1 gap healers (two bot healers on the main tank's gap under a left wave). Confirmed w85; left
  waves 5 first deaths in 894 (w91-92).
- r3 Q2 Tenebron's spot (3266, 561). Mostly confirmed w85.
- r4 portal use waits for the server's 7.78 yd sphere (`InOsPortalUseRange`). Confirmed w88.
- r5 Q3 main tank buttons only at a Gift or Torment wave or under 25% (`MainTankCooldownWindow`).
  Confirmed w88-91.
- r6 threat brake, 90% / 80% of the main tank's threat (`sartharion.brake`). Confirmed w90.
- r7 Q4 beacon on the main tank (`sartharion beacon`, `--beacon`). Confirmed w91: 100% of his life.
- r7 Q5 held button (`gift held`, `low held`), no Avenging Wrath, no Lay on Hands on himself while held
  (Q7). Confirmed w91 for A and C; for B it moved deaths from the Torment wave to the 2:25 one.
- r7 bubble: no Divine Shield for the main tank. Confirmed w91 (0 stretches off a living tank).
- r8 Q6 beacon paladin out of the portal squad. Confirmed w92.
- r8 drag: the corner is left only once Sartharion has stopped. Confirmed w92.
- r8 chase (`sartharion.chase`, `--drakes`). Tenebron confirmed for B; turned breaths onto A's line.
- r8 shout: a warrior main tank keeps Demoralizing Shout on him (`--defensives`). Confirmed w92.
- r9 drake rear: melee leave a rear spot in Flame Breath for the drake's side. Not pulled yet.
- r9 second off-tank leaves the drakes to the off-tank. Not pulled yet.
- r9 taunts: none on a drake already on the off-tank, or immune. Not pulled yet.
- r9 chase yields to a landing (`landing` anchor) and to another drake on him. Not pulled yet.

**Tried and rejected:**

- r3 split buttons (a button at each split while Shadron or Vesperon live): they went at
  0:20-1:10, where he takes the least, leaving none for the Gift and Torment waves. Replaced r5.

**User answers in force:**

- Q1 (2026-11-29, yes): under a left wave two healers take the main tank's gap (Y ~508, X 3240-3250),
  the rest stay; right waves stay split. Built r3.
- Q2 (2026-11-29, yes): Tenebron's tank spot moves to (3266, 561), its right-wave fallback
  (3266, 535.5). Built r3.
- Q3 (2026-11-29, yes): the main tank spends its defensives at any wave while Gift of Twilight (~1:35
  wave) or Twilight Torment (~2:50 wave) is up, and at 25% health. Built r5.
- Q4 (a) (2026-11-30, yes): the holy paladin keeps Beacon of Light on the main tank all fight. Built r7.
- Q5 (a) (2026-11-30, yes): no Avenging Wrath for the main tank; while Vesperon lives his last
  defensive waits for the first Torment wave (a 25% or second-Gift window before it gets none); a paladin
  skips the Gift. Built r7.
- Q6 (a) (2026-11-30, yes): the portal squad's healers are the lowest-guid ones without the beacon
  duty; the beacon paladin goes only when too few others are left. Built r8.
- Q7 (2026-11-30, yes): the paladin main tank's own Lay on Hands stays barred while his last button
  waits, as r7 built it.

**Open questions:** Q8 (round 9): who heals the main tank under a right wave.
The main tank's death was picked in r2, r4, r6 and r7; r9 asks about it and fixes three other bugs.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A. The main tank drops his
target while Gift of Twilight is up (Sartharion immune); he keeps the aggro. The banner lists
`sartharion.brake` as absent on a pull where no damage dealer neared his threat.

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

# Polish log: Sartharion (25N, three drakes)

Trace slug `sartharion`, raid `os`, DC scenario `os-sartharion`: dropped on the platform's south floor
at (3236, 500), 52 yd from him; DC engages him on the main tank; every trash entry despawned (his engage
calls in every creature within 500 yd); all three drakes up, the hard mode. A wipe despawns the drakes
still alive or killed in the pull and respawns them 20 s later. Comps: 25 3 tanks, 5 healers, a hunter;
10 2 tanks, 3 healers, a hunter. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--waves`,
`--corridor`, `--drag`, `--offtank`, `--realm`, `--targets`, `--windows`, `--defensives`,
`--portal`, `--loose`, `--deaths`), tests in `tools/botobs/tests/test_obsidian_sanctum.py`.
Mechanics and decisions: `docs/raids/obsidian-sanctum/sartharion.md`.

## State

Done rule: 8 of 10 clean kills per roster design at 25n, then the 10n check. The report counts a
kill whatever the drake count: confirm three drake landings in `--offtank` for each counted kill.

**Fight model (window 80, first live pulls).** Drag settles by 0:10 in every pull. Tenebron lands
~0:40 and dies ~1:21; Shadron lands ~1:20, Gift of Twilight ~1:30 sends the whole squad (17 DPS, 2
healers, the second off-tank) into the realm; Vesperon lands ~2:15. What kills the raid: the main
tank dies (Flame Breath 15-26k on a ~31k tank under Power of Shadron, Power of Vesperon's -25%
health, Twilight Torment's +75%), nobody else holds Sartharion (the off-tank is locked off him), and
his breath and cleave walk down the raid line (`--loose`). Sartharion was at 63-76% at the wipes.

**Composition status, build after 314ce38e2:** A 0/1 (wipe 3:52, 30), B 0/1 (wipe 2:14, 29), C 0/1
(wipe 3:22, 32). No kill yet.

**Open failures, ranked:**

1. Main tank death, then Sartharion loose on the raid: Flame Breath 35, his melee 20, Cleave 6.
   Fed by failure 2 (Shadron and his +100% fire aura outlive the realm visit; realm healers
   stuck). B's tank also died inside a right wave with no heal landing for 5.6 s, before any realm
   visit: watch after the r1 fix, not yet a question.
2. Realm portal walks end outside the portal's use box (fixed r1).
3. Pull swap: Sartharion takes a healer or pet for ~1 s at 0:01 in every pull (healing threat
   before the tank has any) and one-shot A's druid at 0:02 as the raid walks north past him. 1
   death.
4. Off-tank under two drakes when Vesperon lands before Shadron dies (A's off-tank 2:10 to Shadron).

**Fixes in place:**

- r1 portal walks go onto the portal (`MoveTo(portal, 0)`), enter and exit. Verdict pending.
- r1 shifted bots skip the opener (`OsOpenerHoldMultiplier`, both opener triggers, OS `RaidWide`
  so the solo drakes too): `os.opener` churn. Verdict pending.

**Tried and rejected:** none yet.

**User answers in force:** none.

**Open questions:** none.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A.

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

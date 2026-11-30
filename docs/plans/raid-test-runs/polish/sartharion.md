# Polish log: Sartharion (25N, three drakes)

Trace slug `sartharion`, raid `os`, DC scenario `os-sartharion`: dropped on the platform's south floor
at (3236, 500), 52 yd from him; DC engages him on the main tank; every trash entry despawned (his engage
calls in every creature within 500 yd); all three drakes up, the hard mode. A wipe despawns the drakes
still alive or killed in the pull and respawns them 20 s later. Comps: 25 3 tanks, 5 healers (one holy
paladin), a hunter or two; 10 2 tanks, 3 healers, a hunter. Main tank / off-tank / second off-tank: A
prot paladin / prot warrior / blood DK, B prot warrior / prot paladin / bear, C prot paladin / blood DK
/ bear. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--waves`, `--corridor`, `--drag`,
`--offtank`, `--drakes`, `--realm`, `--targets`, `--windows`, `--defensives`, `--beacon`, `--portal`,
`--tankheal`, `--wavecover`, `--wavehots`, `--drakebreath`, `--flamebreath`, `--loose`, `--deaths`), tests in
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
kills the raid: the main tank dies in a right wave; Sartharion turns on the raid (`--loose`). A right
wave: he sets off 0.7 s after the summon, stands safe at 2.9 s (the wave reaches him at ~9 s), is out of
every healer's reach 1.8-10.9 s, at 100% health (median) as it starts.

**Composition status.** Window 92 (4680e14ab, r8): A 15 of 20 clean, B 10, C 17 (16 each needed); all
47 kills of the 62 with three drake landings. Window 91 (59007f607, r7): A 17, B 13, C 12; all 51 kills
of the 66 with three. Clean per 10: w81 (r1) 3/1/3, w84 (r2) 5/2/3, w85 (r3) 5.5/2.5/3.6, w88 (r5)
5/2.7/5, w90 (r6) 6.5/3/7, w91 (r7) 8.5/6.5/6, w92 (r8) 7.5/5/8.5.

**Open failures, ranked (w92, 62 pulls):**

1. Main tank dies at a right wave: first death between a right wave and the next 17 of 62 (A 1, B 10,
   C 6), left 2. r10 (Q8). A paladin survives on Ardent Defender; B's warrior has none.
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
- r9 drake rear: melee leave a rear spot in Flame Breath for the drake's side. In window 94.
- r9 second off-tank leaves the drakes to the off-tank. In window 94.
- r9 taunts: none on a drake already on the off-tank, or immune. In window 94.
- r9 chase yields to a landing (`landing` anchor) and to another drake on him. In window 94.
- r10 Q8 HoTs on the main tank before each wave (`sartharion wave hot`, `--wavehots`). Not pulled yet.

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
- Q8 (2026-11-30): HoTs on the main tank before a right wave first (built r10). The two healers at
  (3227, 526), navprobe clean, come only if B still dies in right waves after the window that judges r10.

**Open questions:** Q9 (round 10): when the main tank leaves for a right wave.
The main tank's death was picked in r2, r4, r6 and r7, r9 asked about it, r10 builds the answer (Q8).

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A; `.wavehot` the same per
healer. The main tank drops his target while Gift of Twilight is up (Sartharion immune); he keeps the
aggro. The banner lists `sartharion.brake` as absent on a pull where no damage dealer neared his threat.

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

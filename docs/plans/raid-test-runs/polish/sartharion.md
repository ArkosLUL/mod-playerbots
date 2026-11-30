# Polish log: Sartharion (25N and 10N, three drakes)

Trace slug `sartharion`, raid `os`, DC scenario `os-sartharion`: dropped on the platform's south floor
at (3236, 500), 52 yd from him; DC engages him on the main tank; every trash entry despawned (his engage
calls in every creature within 500 yd); all three drakes up, the hard mode. A wipe despawns the drakes
still alive or killed in the pull and respawns them 20 s later. Comps: 25 3 tanks, 5 healers (one holy
paladin), a hunter or two; 10 2 tanks, 3 healers, 5 damage dealers. 25 main tank / off-tank / second
off-tank: A prot paladin / prot warrior / blood DK, B prot warrior / prot paladin / bear, C prot paladin /
blood DK / bear. 10 (members by name suffix): main tank / off-tank, healers (the first one named goes into
the realm): A prot paladin / blood DK, disc priest, holy paladin, resto shaman; B prot warrior / bear, disc
priest, holy paladin, resto shaman; C prot paladin / bear, disc priest, resto shaman, holy priest. Damage
dealers the same in all three: rogue, mage, frost death knight, hunter, enhancement shaman. No second off-tank, no
warlock (no soulstone), C no beacon. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--waves`,
`--corridor`, `--drag`, `--offtank`, `--drakes`, `--realm`, `--targets`, `--windows`, `--defensives`,
`--beacon`, `--platform`, `--pace`, `--portal`, `--tankheal`, `--wavecover`, `--wavehots`, `--drakebreath`,
`--flamebreath`, `--loose`, `--deaths`), tests in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics
and decisions: `docs/raids/obsidian-sanctum/sartharion.md`. Older rounds: `history/sartharion.md`.

## State

Done rule (the user): 25n met in window 96; the 10-man check is 8 of 10 clean kills per roster design at
10n. A kill counts only with three drake landings in `--offtank` (a `Tenebron`, `Shadron` and `Vesperon`
spot anchor each; `landing` is only inbound). **The 25-man play must not change**: gate a 10-man change on
`LoneOffTankRaid` (no second off-tank at the pull), as all of r12 is.

**Fight model, both sizes.** Drag settles by 0:10. Flame Breath every 10 s from 0:08. Waves at 20 s, then
every 25 s, side random. Tenebron lands 0:31-0:40, Shadron 1:13-1:18, Vesperon 2:11-2:15. Eggs hatch at 1:20 into
six whelps, again at 2:22 if Tenebron lives; Tenebron dead before 1:20 hatches none. Acolytes: Shadron's (Gift
of Twilight: Sartharion immune, +50% fire) 1:29-1:33, Vesperon's (Twilight Torment: +75% fire and shadow taken,
1712 per damaging hit) 2:43-2:47, each again 32 s after it dies. An acolyte runs to the squad and fights within
10 yd of the portal; it outlives its drake.

**At 25 (met).** Tenebron dead 1:22, Shadron 2:15, Vesperon 3:09, Sartharion 7:35 (medians). An acolyte dies
in 7-10 s, two realm trips a pull, 6% of the fight, three healers out.

**At 10 (w98, 75 pulls).** Health: each drake 1.59M (25: 3.63M), Sartharion 4.08M (12.5M), acolyte 272k
(453k), whelp 91k, Lava Blaze 36k; tanks and main tank ~30k, damage dealers ~22k. The drakes lose 21.5k a second
from Tenebron's landing to 1:29, 17.6k later with the squad out, 3.2k with it in; a damage dealer does 4.0k on a
drake alone. Tenebron 50% at 1:12, dead 2:02, Shadron 62% and Vesperon 93% at the end; Shadron died twice (3:50,
4:15). Trips 19-20 s, 40% of 1:29 to the first death. Taken a second from 2:42: main tank 2.3k, off-tank 3.7k,
platform healers 1.3k, others out 0.7k, against 6-6.5k healed by two; squad 6.6k against its disc priest's 7.5-8k. Flame
Breath on the main tank 15k to 1:29, 17k under Gift, 21k under Torment, 35-40k under both. Healers' mana 51-67% at 3:00.

**What (b) needs** (one damage dealer rate, acolytes every 32 s; a model, not a trace): drakes losing 28k a second
with the squad out have Shadron dead 2:42, before Vesperon's acolyte, and kill at 6:02. At 25k: 3:30 and 7:13; at
22k: 4:33 and 8:57; at 19k (now): 6:04 and 11:10. The raid falls at 2:55 (first death) to 3:30, its mana
lasts to about 6:30. With Shadron's acolyte skipped once he is under 50%, 22k gives 3:38 and 8:05.

**Composition status.** 25n: window 96 (62bd17742, r10) A 20 of 20 clean, B 17, C 18 (16 needed); all 57
kills of 62 with three landings. 10n, no kill: window 97 (a0e2d1def, r10) 0 of 24 / 25 / 24; window 98 (b59b5c059,
r11) 0 of 25 / 24 / 26.

**Open failures at 10, ranked (w98, what ended 75 pulls, A / B / C):**

1. The main tank, 30 (8 / 14 / 8): 45 Flame Breath deaths, 22 of them of the 43 breaths under both auras; B's
   warrior at 2:40-2:50 with Shield Wall held. r12.
2. The off-tank, 25 (11 / 5 / 9), 2:54-3:00: 6.7k a second in his last 10 s (Shadow Breath 1.4k, Vesperon 1.4k, Shadron
   1.2k, blazes 1.0k, whelps 0.7k), 3.6k healed. r12 in part; Q12.
3. The squad under Torment, 13 (4 / 1 / 8): 146 died shifted, at +14 to +18 s; a trip takes 18-20 s. r12.
4. The platform healers, 7 (2 / 4 / 1): Lava Strike, blazes, whelps. Q12.
5. Realm trips take the fight: (b) itself.

**Fixes in place (all confirmed at 25 unless said):**

- r1 portal walks go onto the portal; shifted bots skip the opener. r4 portal use waits for the server's
  7.78 yd sphere.
- r2 area taunts zeroed for assist tanks near him. r3 Q1 gap healers under a left wave; Q2 Tenebron's spot
  (3266, 561).
- r5 Q3 main tank buttons only at a Gift or Torment wave or under 25%. r7 Q5 his last button held for the
  first Torment wave, no Avenging Wrath, Lay on Hands (Q7) or Divine Shield on himself. r8 a warrior keeps
  Demoralizing Shout on him.
- r6 threat brake, 90% / 80%. r8 drag: the corner is left only once Sartharion has stopped.
- r7 Q4 beacon on the main tank; r8 Q6 its paladin goes into the realm last.
- r8 chase (`sartharion.chase`), r9 it yields to a landing and to another drake on him; second off-tank off the drakes.
- r10 Q8 HoTs before each wave.
- r11 (10): two healers out, the last living one never enters, the lone off-tank's taunts on adds off healers:
  works as built (round 12), not enough.
- r12 (10): eight changes, not pulled yet (round 12).

**Tried and rejected:**

- r3 split buttons (a button at each split while Shadron or Vesperon live): they went at
  0:20-1:10, where he takes the least, leaving none for the Gift and Torment waves. Replaced r5.
- r12 healers' externals on the main tank under both auras: Pain Suppression is in the realm, Hand of Sacrifice (30 yd)
  out of his reach; only C's Guardian Spirit would count.

**User answers in force:**

- Q1 (2026-11-29, yes): under a left wave two healers take the main tank's gap (Y ~508, X 3240-3250),
  the rest stay; right waves stay split. Built r3.
- Q2 (2026-11-29, yes): Tenebron's tank spot (3266, 561), its right-wave fallback (3266, 535.5). Built r3.
- Q3 (2026-11-29, yes): the main tank spends its defensives at any wave while Gift of Twilight or Twilight
  Torment is up, and at 25% health. Built r5.
- Q4 (a) (2026-11-30, yes): the holy paladin keeps Beacon of Light on the main tank all fight. Built r7.
- Q5 (a) (2026-11-30, yes): no Avenging Wrath for the main tank; while Vesperon lives his last
  defensive waits for the first Torment wave; a paladin skips the Gift. Built r7.
- Q6 (a) (2026-11-30, yes): the portal squad's healers are the lowest-guid ones without the beacon duty;
  the beacon paladin goes only when too few others are left. Built r8.
- Q7 (2026-11-30, yes): the paladin main tank's own Lay on Hands stays barred while his last button waits.
- Q8 (2026-11-30): HoTs on the main tank before a right wave (built r10).
- Q10 (b) (2026-11-30, "for now"): 10n keeps both realms, with r11's one healer in and two out; (a) (ignore
  Shadron's portal) and (c) (drakes first) come back only if (b) does not kill, after a fair try: not built, not asked.
- r11's 10n job changes (2026-11-30, yes): one healer in, the lone off-tank's taunts on adds off healers.

- Q11 (a) (2026-11-30, yes): Vesperon's acolyte first when both are fresh. Q12 (a) (2026-11-30, yes): the mage stays out
  of the realm, built in the window after r12's. Both to build in round 13.

- r12's 10n choices (2026-11-30, yes): tank buttons under both auras and no hold under 25%, realm retreat under 30% and entry
  at 60%, Fire Resistance Aura, realm focus by lowest health, burst on Tenebron.

**Open questions:** none. Q9 (leave 3 s later for a right wave) is withdrawn.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A; `.wavehot` the same per healer. The
main tank drops his target while Gift of Twilight is up (Sartharion immune); he keeps the aggro. The banner
lists `sartharion.brake` as absent on a pull where no damage dealer neared his threat, `.beacon` in a raid
with no holy paladin (10n C). After the main tank's death the stripped squad steps in and out of an empty realm
several times a second until the evade ends. `--drakes` counts a dead Tenebron's stale last row as loose (w98: 3 stretches of
35-60 s). A window's second pull of a pool starts with Heroism and long cooldowns spent.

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

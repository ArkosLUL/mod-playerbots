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
warlock (no soulstone), C no beacon. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--stretch`, `--waves`,
`--corridor`, `--drag`, `--offtank`, `--drakes`, `--realm`, `--targets`, `--windows`, `--defensives`,
`--beacon`, `--platform`, `--pace`, `--portal`, `--tankheal`, `--wavecover`, `--wavehots`, `--drakebreath`,
`--flamebreath`, `--loose`, `--deaths`), tests in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics
and decisions: `docs/raids/obsidian-sanctum/sartharion.md`. Older rounds: `history/sartharion.md`.

## State

Done rule (the user): 25n met in window 96; the 10-man check is 8 of 10 clean kills per roster design at
10n. A kill counts only with three drake landings in `--offtank` (a `Tenebron`, `Shadron` and `Vesperon`
spot anchor each; `landing` is only inbound). **The 25-man play must not change** but for what the user orders (r14): gate a
10-man change on `LoneOffTankRaid` (no second off-tank at the pull), as all of r12 and r13 is. r14 is being tested at 25n (60 pulls);
the 25n bar must hold there.

**Fight model, both sizes.** Drag settles by 0:10. Flame Breath every 10 s from 0:08. Waves at 20 s, then
every 25 s, side random. Tenebron lands 0:31-0:40, Shadron 1:13-1:18, Vesperon 2:11-2:15. Eggs hatch at 1:20 into
six whelps, again at 2:22 if Tenebron lives; Tenebron dead before 1:20 hatches none. Acolytes: Shadron's (Gift
of Twilight: Sartharion immune, +50% fire) 1:29-1:33, Vesperon's (Twilight Torment: +75% fire and shadow taken,
1712 per damaging hit) 2:43-2:47, each again 32 s after it dies. An acolyte runs to the squad and fights within
10 yd of the portal; it outlives its drake.

**At 25 (met).** Tenebron dead 1:22, Shadron 2:15, Vesperon 3:09, Sartharion 7:35 (medians). An acolyte dies
in 7-10 s, two realm trips a pull, 6% of the fight, three healers out. From 3:10 he is at 70% and the fight is only him, waves and Lava
Blazes: 0.2 a second to 10%, then 1.6 (91k each), Lava Strike 16k a second on the raid. Before r14 that took 238-306 s, 114-169 s of it
under 10%, and held every late wipe.

**At 10 (w100, 73 pulls).** Health: each drake 1.59M (25: 3.63M), Sartharion 4.08M (12.5M), acolyte 272k
(453k), whelp 91k, Lava Blaze 36k; tanks and main tank ~30k, damage dealers ~22k. Tenebron 32% at 1:12, 9% at Shadron's
first acolyte, dead 1:54; Shadron 63% and Vesperon 96% at 2:43; Shadron died once (5:04). The drakes lose 22.6k a second with the
squad out (20k without Heroism), 2.7k with it in; 38-40k at 0:57-1:08, Heroism up and all five in reach (6.5-7.5k each), 16k at 1:12-1:24
after the off-tank dragged Tenebron to Shadron's spot. Melee out of reach 37%: 56% of the time under a wave, 31% else. A trip 20 s, an acolyte's
life 16 s (first), 20-21 s later; half the damage dealers shifted 52% of 1:29 to the first death. Off-tank in his last 10 s:
5.6k a second taken, 3.0k healed (Shadron 2.0k, Vesperon 1.4k, blazes 0.8k, Torment procs 0.5k, whelps 0.3k). Healers' mana 62% at 2:00,
50% at 3:00, 46% at 4:00, 26% at 5:00, so about 6:00.

**Can (b) kill? Not expected, r13 included** (model of drake rates and trips; it gives w100 Shadron dead 6:10; the one pull that
killed him did at 5:04, the longest had him at 14% at 5:33). Rates are damage a second on the drakes with the squad out, without Heroism: w100 20k: Shadron 6:10, kill 11:08; r13 at
21.5k with the mage out: Shadron 4:50-5:10, kill 9:15-9:35; with Q13 (a) 24.5k: 4:11, 7:53; 27k: 6:45; 29k: 6:10;
33k, every damage dealer always in reach: 5:00. The healers last to about 6:00, the raid's first death is at 3:08, its longest pull 6:14.

**Composition status.** 25n: window 96 (62bd17742, r10) A 20 of 20 clean, B 17, C 18 (16 needed); all 57
kills of 62 with three landings; r14 changes the play after the last drake, 60 pulls due. 10n, no kill: window 97 (a0e2d1def, r10) 0 of 24 / 25 / 24; window 98 (b59b5c059,
r11) 0 of 25 / 24 / 26; window 100 (6b58fc1e0, r12) 0 of 24 / 26 / 23.

**Open failures at 10, ranked (w100, first deaths of 73 pulls: off-tank 21, healer 16, main tank 14, melee 11, ranged 11):**

1. Under Torment or the trips, 2:05-4:20: 54 pulls, 28 of them after 3:20. Off-tank, main tank (15 of 42 Flame Breaths under both
   auras killed him) and healers fall while the squad is in; the trips take the fight: (b) itself.
2. The first trip, 1:33-1:46: the off-tank or a healer dead in 13 (1 / 8 / 4; w98 4), to whelps, Tenebron and Shadron. Tenebron
   dead by then: 0 of 10, alive 13 of 63. r13 (wave stand, mage out); Q13.
3. Melee out of reach 37%: half of it behind the off-tank's drake walks (205 yd a pull), a fifth standing still in a wave's gap
   (r13), a quarter on the way to and from the portal.
4. A melee on Tenebron before 1:00 (his melee or breath): 4.

**Open failures at 25 (w96, 62 pulls):** wipes after the last drake 4 (the main tank on a right wave or in the last 10%; r14 shortens both),
someone dead to Vesperon's landing (2:11-2:18) in 17 pulls, to Tenebron before 1:00 in 9.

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
- r11 (10): two healers out, the last living one never enters, the lone off-tank's taunts on adds off healers.
- r12 (10), verdict in round 13: retreat and entry health, realm focus, the burst on Tenebron, melee off the landing, spent fissures,
  main tank button under both auras, healers' X, Fire Resistance Aura. Kept; the user is being asked about them.
- r13 (10): Q11, Q12, melee's stand under a wave; not pulled yet.
- r14: from the last drake's death melee stay on him, ranged take blazes in reach, melee's waves there; not pulled yet.

**Tried and rejected:**

- r3 split buttons (a button at each split while Shadron or Vesperon live): they went at
  0:20-1:10, where he takes the least, leaving none for the Gift and Torment waves. Replaced r5.
- r12 healers' externals on the main tank under both auras: Pain Suppression is in the realm, Hand of Sacrifice (30 yd)
  out of his reach; only C's Guardian Spirit would count.
- r14 dodging a right wave 3 s later: a Tail Lash stun in that window costs all melee the dodge. Lowest-health blaze first for ranged: ten on
  one is one volley.
- r13 melee's return to the platform (they walk to the raid line): 18 times in 73 pulls on a drake, the rest at 0:08.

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
- Q11 (a) (2026-11-30, yes): Vesperon's acolyte first when both are fresh. Built r13.
- Q12 (a) (2026-11-30, yes): the mage stays out on every trip and kills blazes and whelps, then the drake. Built r13.
- 2026-11-30: once the drakes are dead melee stay on Sartharion and ranged deal with the blazes, at 25 and 10. Built r14.
- r12's 10n choices (2026-11-30, yes): tank buttons under both auras and no hold under 25%, realm retreat under 30% and entry
  at 60%, Fire Resistance Aura, realm focus by lowest health, burst on Tenebron.

**Open questions:** Q13 (history, round 13; being asked), Q14 (round 14). Q10's other options stay. Q9 (leave 3 s later for a right wave) is withdrawn.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A; `.wavehot` the same per healer. The
main tank drops his target while Gift of Twilight is up (Sartharion immune); he keeps the aggro. The banner
lists `sartharion.brake` as absent on a pull where no damage dealer neared his threat, `.beacon` in a raid
with no holy paladin (10n C), `.platformdealer` at 25. After the main tank's death the stripped squad steps in and out of an empty realm
several times a second until the evade ends. His Berserk at 30% shows in no hit of his. `--drakes` counts a dead Tenebron's stale last row as loose. A window's second pull of a
pool starts with Heroism and long cooldowns spent. A late entry at Shadron's second acolyte (2:18-2:23) mostly waits out the 2:25 wave.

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

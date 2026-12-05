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
`--flamebreath`, `--loose`, `--mtbreath`, `--acolytes`, `--trips`, `--landings`, `--whelps`, `--deaths`), tests in
`tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions: `docs/raids/obsidian-sanctum/sartharion.md`.
Older rounds: `history/sartharion.md`.

## State

Done rule (the user): 25n met in window 96 and again in window 104 (r14); the 10-man check is 8 of 10 clean kills per roster design at
10n. A kill counts only with three drake landings in `--offtank` (a `Tenebron`, `Shadron` and `Vesperon`
spot anchor each; `landing` is only inbound). **The 25-man play must not change** but for what the user orders (r14): gate a
10-man change on `LoneOffTankRaid` (no second off-tank at the pull), as all of r12, r13 and r15-r17 is, but r17's landing read.

**Fight model, both sizes.** Drag settles by 0:10. Flame Breath every 10.2 s from 0:08. Waves at 20 s, then every 25 s, side
random. Drakes are called at 0:20, 1:00, 2:00; since the core's new flight (merged with 6bd204bb7) each stops 4 s, glides
at 15 yd/s and lands at 0:30, 1:10, 2:08-2:09 (before: 0:33-0:37, 1:12-1:16, 2:10-2:14), on the same spots. Eggs hatch 42 s
after Tenebron lands into six whelps, again a minute later if he lives. Acolytes: Shadron's (Gift of Twilight: Sartharion
immune, +50% fire) about 16 s after he lands, Vesperon's (Twilight Torment: +75% fire and shadow taken, 1712 per damaging
hit) about 32 s after, each again 32 s after it dies. An acolyte fights within 10 yd of the portal and outlives its drake;
Gift ends with Shadron's death.

**At 25 (met).** Tenebron dead 1:22, Shadron 2:15, Vesperon 3:08, Sartharion 5:03 / 4:52 / 4:59 (A / B / C, w104). An acolyte
dies in 7-10 s, two realm trips a pull. The last stretch is 108-117 s, 16-17 s of it under 10%; one late wipe in 60.

**At 10.** Health: each drake 1.59M (25: 3.63M), Sartharion 4.08M (12.5M), acolyte 272k (453k), whelp 91k, Lava Blaze 36k;
tanks ~30k, damage dealers ~22k. With r16 (w105): Tenebron dead 1:14-1:27; Shadron at 26-32% at Vesperon's first acolyte,
dead at 3:25-3:28 (median); both auras 22-24 s a pull, from 2:40 until Vesperon's acolyte or Shadron dies, two or three
breaths of 32-41k through on an unbuttoned main tank (11-12k with neither aura, 20-24k under Gift alone). A trip for Vesperon's: 4 damage dealers and a
healer kill it within 40 s 71 times in 99, losing 0.46 a trip; with 3 damage dealers 1 in 9 (1.44 lost), with no healer 2 in 7.

**Composition status.** 25n: window 104 (da72b9f32, r14) A 20 of 20 clean, B 18, C 20 (16 needed); window 96 (r10) A 20, B 17, C 18.
10n clean: w97-w100 (r10-r12) 0 of ~74 each window; w102 (r13) 3 / 0 / 0 of 27 / 24 / 25; w105 (282e569a9, r15+r16) 15 of 22,
2 of 26, 7 of 25; w106 (891b80df7, post-merge, same play) 4 of 5, 0 of 5, 1 of 5. r17 not pulled.

**Open failures at 10, ranked (w105 + w106, 88 pulls, wipes by what started them):**

1. Main tank to Flame Breath under both auras, 2:40-3:21: 26 (A 2, B 17, C 7). B's warrior pressed Last Stand first in 15 of 17 and
   died under it (r17). A paladin had spent Divine Protection at 25% before Torment in 3 (A 1, C 2; Forbearance at both; r12's
   no hold under 25%).
2. The realm squad dying in there: 13 (A 2, B 6, C 5), and A's kills with 7 and 9 deaths. 82 deaths in the realm before the
   main tank's in w105, each under 30% for 1-3 s at 2-34 yd from the exit: 36 with a left wave in the 9 s before (exit shut), 33
   after the squad's healer died (Q16).
3. Healers on the platform: 10 (A 3, B 3, C 4): whelps 1:35-1:49, Lava Strike and blazes 2:54-3:12.
4. The off-tank: 7 (A 1, B 2, C 4), under two drakes and Torment, 3:02-4:05.
5. Post-merge: the landing node never fired in w106 (600 casts in w105's 73 pulls): Shadron held 1.0 s after touchdown (0.0), hits on
   others at Shadron's and Vesperon's landings 12.3k and 7.8k (7.7k and 3.2k), r17.

**Open failures at 25 (w104, 60 pulls):** 2 wipes, both B's warrior main tank to Sartharion's melee in a right wave with no button
(os11 2:35, os2 3:47); someone dead to Vesperon's landing (2:11-2:18) in 18 pulls, to Tenebron before 1:00 in 12.

**Fixes in place (all confirmed at 25 unless said):**

- r1 portal walks onto the portal; r4 portal use waits for the server's 7.78 yd sphere.
- r2 area taunts zeroed for assist tanks near him. r3 Q1 gap healers under a left wave; Q2 Tenebron's spot (3266, 561).
- r5 Q3 main tank buttons only at a Gift or Torment wave or under 25%; r7 Q5 his last one held for the first Torment wave, no
  Avenging Wrath, Lay on Hands (Q7) or Divine Shield on himself; r8 a warrior keeps Demoralizing Shout on him.
- r6 threat brake 90% / 80%; r8 drag leaves the corner once he has stopped.
- r7 Q4 beacon on the main tank; r8 Q6 its paladin enters the realm last.
- r8 chase, r9 it yields to a landing and to another drake on him; second off-tank off the drakes. r10 Q8 HoTs before each wave.
- r11 (10) two healers out, the last never enters, the lone off-tank's taunts on adds off healers.
- r12 (10, the user's) retreat and entry health, realm focus, burst on Tenebron, melee off the landing, spent fissures, button under
  both auras, healers' X, Fire Resistance Aura. r13 (10) melee's stand under a wave; Q11; Q12 mage out.
- r14 from the last drake's death melee stay on him, ranged take blazes: confirmed (w104).
- r15 (10) buttons timed to the breath, none for Gift alone, paladin main tank's Fire Resistance Aura, area damage held near a loose
  whelp, add taunts off the mage: confirmed (w105: buttoned breaths under both 80%, was 44%; mage dead by 2:10 in 7 of 73, was 30
  of 76); B's main tank still dies at 2:50-3:01 (r17).
- r16 (10) Q15 (c), the squad enters for Shadron's first acolyte only: confirmed (w105: 1-4 bot-seconds inside for a later one, was
  106-174; Shadron dead before 3:45 in 36 of 73, was 0 of 76; kills 26 of 73, was 3 of 76).
- r17 (10) a warrior main tank presses Shield Wall first under both auras, nothing on top of it; the main tank keeps Sartharion
  targeted under Gift; healers hold damage under Torment. Both sizes: inbound drakes read off their glide spline. Not pulled.

**Tried and rejected:**

- r3 split buttons at 0:20-1:10 left none for the Gift and Torment waves (r5).
- r12 healers' externals on the main tank under both auras: Pain Suppression is in the realm, Hand of Sacrifice out of reach.
- r13 melee's return to the platform: 18 of 73 pulls on a drake.
- r14 dodging a right wave 3 s later: a Tail Lash stun costs all melee the dodge. Lowest-health blaze first: ten on one is one volley.
- r15 backing the mage out of Q12 (the user's choice); its area damage was what drew the whelps.
- r16 finishing a Shadron at 15% before entering for Vesperon's acolyte: same main tank risk. The mage on adds under a later Gift:
  blazes cost the off-tank 0.1k a second either way.

**User answers in force:**

- Q1 (yes): under a left wave two healers take the main tank's gap (Y ~508, X 3240-3250); right waves stay split. r3.
- Q2 (yes): Tenebron's spot (3266, 561), right-wave fallback (3266, 535.5). r3.
- Q3 (yes): main tank buttons at any wave under Gift or Torment, and at 25%. r5; at 10 r15 keeps them off Gift alone.
- Q4 (a): the holy paladin keeps Beacon of Light on the main tank. r7.
- Q5 (a): no Avenging Wrath for the main tank; while Vesperon lives his last button waits for the first Torment wave. r7.
- Q6 (a): the squad's healers are the lowest-guid ones without the beacon duty. r8.
- Q7 (yes): a paladin main tank's own Lay on Hands stays barred while his last button waits.
- Q8: HoTs on the main tank before a right wave. r10.
- Q10 (b), "for now": 10n keeps both realms, one healer in and two out (r11), now under Q15 (c).
- Q11 (a): Vesperon's acolyte first when both are fresh. r13. Q12 (a): the mage stays out on every trip. r13.
- 2026-11-30: once the drakes are dead melee stay on Sartharion, ranged take the blazes, 25 and 10. r14.
- Q13 (a): the off-tank holds Shadron near Tenebron's spot (3266, 556); the first portal waits for a Tenebron at 15% or less. r15.
- Q14 (a), unless that stretch is under 30 s: ranged on him under 10%. Not built: 16-17 s (w104).
- Q15 (c), "Try c)": 10n enters for Shadron's first acolyte only, and for each of Vesperon's. r16.
- r12's 10n choices (yes): tank buttons under both auras, no hold under 25%, realm retreat under 30% (stay if the acolyte is at 15%
  or less), entry at 60%, Fire Resistance Aura, realm focus by lowest health, burst on Tenebron.

**Open questions:** Q16 (round 17): the realm bundle against the squad's deaths in there, recommended (b). Q9 is withdrawn.

**Explained, not defects:** `sartharion.wave` and `.corridor` flips are each wave's none-side-none cadence per bot; `.wavehot` the
same per healer. At 25 the main tank drops his target while Gift is up (Sartharion immune) and keeps the aggro. The banner lists
`sartharion.brake` absent where no damage dealer neared his threat, `.beacon` with no holy paladin (10n C), `.platformdealer` at 25.
An acolyte is in a snapshot only while a bot is shifted: Gift is `sartharion.gift`. After the main tank's death the stripped squad
steps in and out of an empty realm until the evade ends. His Berserk at 30% shows in no hit. `--drakes` counts a dead Tenebron's
stale last row as loose. A window's second pull of a pool starts with Heroism and long cooldowns spent.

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

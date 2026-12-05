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
`--flamebreath`, `--loose`, `--mtbreath`, `--acolytes`, `--trips`, `--exits`, `--landings`, `--whelps`, `--deaths`), tests
in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions: `docs/raids/obsidian-sanctum/sartharion.md`.
Older rounds: `history/sartharion.md`.

## State

Done rule (the user): 25n met in window 96 and again in window 104 (r14); the 10-man check is 8 of 10 clean kills per roster design at
10n. A kill counts only with three drake landings in `--offtank` (a `Tenebron`, `Shadron` and `Vesperon`
spot anchor each; `landing` is only inbound). **The 25-man play must not change** but for what the user orders (r14): gate a
10-man change on `LoneOffTankRaid` (no second off-tank at the pull), as all of r12, r13, r15-r18 is, but r17's landing read.

**Fight model, both sizes.** Drag settles by 0:10. Flame Breath every 10.2 s from 0:08. Waves at 20 s, then every 25 s, side
random. Drakes are called at 0:20, 1:00, 2:00; since the core's new flight (merged with 6bd204bb7) each stops 4 s, glides
at 15 yd/s and lands at 0:30, 1:10, 2:08-2:09 (before: 0:33-0:37, 1:12-1:16, 2:10-2:14), on the same spots. Eggs hatch 42 s
after Tenebron lands into six whelps, again a minute later if he lives. Acolytes: Shadron's (Gift of Twilight: Sartharion
immune, +50% fire) about 16 s after he lands, Vesperon's (Twilight Torment: +75% fire and shadow taken, 1712 per damaging
hit) about 32 s after, each again 32 s after it dies. An acolyte fights within 10 yd of the portal and outlives its drake;
Gift ends with Shadron's death.

**At 25 (met).** Tenebron dead 1:22, Shadron 2:15, Vesperon 3:08, Sartharion 5:03 / 4:52 / 4:59 (A / B / C, w104). An acolyte
dies in 7-10 s, two realm trips a pull. The last stretch is 108-117 s, 16-17 s of it under 10%; one late wipe in 60, none in 15 (w107).

**At 10.** Health: each drake 1.59M (25: 3.63M), Sartharion 4.08M (12.5M), acolyte 272k (453k), whelp 91k, Lava Blaze 36k;
tanks ~30k, damage dealers ~22k. With r16 (w105): Tenebron dead 1:14-1:27; Shadron at 26-32% at Vesperon's first acolyte,
dead at 3:25-3:28 (median); both auras 22-24 s a pull, from 2:40 until Vesperon's acolyte or Shadron dies, two or three
breaths of 32-41k through on an unbuttoned main tank (11-12k with neither aura, 20-24k under Gift alone). A trip for Vesperon's: 4 damage dealers and a
healer kill it within 40 s 71 times in 99, losing 0.46 a trip; with 3 damage dealers 1 in 9 (1.44 lost), with no healer 2 in 7;
a short squad in w107 8 of 12, losing 16. A left wave shuts the exit for 7-9 s.

**Composition status.** 25n: window 107 (4d5cf030b, r17) A 5 of 5 clean, B 5, C 5 (4 needed); window 104 (r14) A 20 of 20, B 18,
C 20. 10n clean: w97-w100 (r10-r12) 0 of ~74 each window; w102 (r13) 3 / 0 / 0 of 27 / 24 / 25; w105 (282e569a9, r15+r16) 15 of 22,
2 of 26, 7 of 25; w106 (891b80df7, post-merge, same play) 4 of 5, 0 of 5, 1 of 5; w107 (r17) 8 of 10, 3 of 10, 7 of 10. r18 not pulled.

**Open failures at 10, ranked (w107, 30 pulls, 12 wipes by what started them):**

1. The realm squad dying in there: 6 (B 4, C 2). 37 realm deaths: 19 called out under 30% first, 19 under a left wave with the
   exit held (10 could have outrun it), 25 with the squad short a member, 16 staying for an acolyte at 15% or less. r18 (Q16 b).
2. Main tank to Flame Breath, 3:03-3:43: 4 (A 1, B 2, C 1). Dead to a breath 2:40-4:42 in 9 of 30 pulls (A 2, B 4, C 3; w105 30 of
   73). A paladin had spent Divine Protection at 25% before Torment (r12's no hold under 25%) in earlier windows.
3. The off-tank: 1 (A, Shadow Breath 3:23). Earlier under two drakes and Torment, 3:02-4:05.
4. Healers on the platform: 1 (B, Lava Strike 1:19 and 2:58). Their Torment procs 6.0 a pull, 73 of 179 off their own Twilight Shift.

**Open failures at 25 (w107, 15 pulls):** no wipe; Vesperon's melee 4 deaths in 3 pulls (2:10), Tenebron's 2 in 2 (0:31); Tenebron
held a median 1.10 s after touchdown (w104 0.32 s). w104: B's warrior main tank to Sartharion's melee in a right wave, 2 wipes.

**Fixes in place (all confirmed at 25 unless said):**

- r1 portal walks onto the portal; r4 portal use waits for the server's 7.78 yd sphere.
- r2 area taunts zeroed for assist tanks near him. r3 Q1 gap healers under a left wave; Q2 Tenebron's spot (3266, 561).
- r5 Q3 main tank buttons only at a Gift or Torment wave or under 25%; r7 Q5 his last one held for the first Torment wave, no
  Avenging Wrath, Lay on Hands (Q7) or Divine Shield on himself; r8 a warrior keeps Demoralizing Shout on him.
- r6 threat brake 90% / 80%; r8 drag leaves the corner once he has stopped.
- r7 Q4 beacon on the main tank; r8 Q6 its paladin enters the realm last.
- r8 chase, r9 it yields to a landing and to another drake on him; second off-tank off the drakes. r10 Q8 HoTs before each wave.
- r11 (10) two healers out, the last never enters, the lone off-tank's taunts on adds off healers.
- r12 (10, the user's) entry health, realm focus, burst on Tenebron, melee off the landing, spent fissures, button under both auras,
  healers' X, Fire Resistance Aura; its realm retreat is r18's now. r13 (10) melee's stand under a wave; Q11; Q12 mage out.
- r14 from the last drake's death melee stay on him, ranged take blazes: confirmed (w104).
- r15 (10) buttons timed to the breath, none for Gift alone, paladin main tank's Fire Resistance Aura, area damage held near a loose
  whelp, add taunts off the mage: confirmed (w105).
- r16 (10) Q15 (c), the squad enters for Shadron's first acolyte only: confirmed (w105: Shadron dead before 3:45 in 36 of 73, was 0).
- r17 (10) a warrior main tank presses Shield Wall first under both auras: confirmed (w107, B dead to a breath 2:40-3:10 in 2 of 10;
  was Last Stand first in 15 of 17). The main tank keeps Sartharion targeted under Gift: confirmed. Healers hold damage under
  Torment: partial (procs 6.0 a pull, was 9.3; their own Twilight Shift's not covered). Both sizes, inbound drakes read off their
  glide spline: confirmed (10n Shadron held at once, 25n Vesperon landing deaths 3 of 15 pulls, was 18 of 60).
- r18 (10, Q16 b) realm leave line 30% plus 1.5% a yard of walk to the exit's reach, held to 80%, kept only for an acolyte at 6%;
  the exit through a left wave it outruns (front refit in review: 3.4 s, 14.5 yd/s); a short squad skips Vesperon's acolyte,
  those inside give up unless it is at 20%. Not pulled.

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
- Q16 (b): at 10 the realm squad leaves at 30% plus 1.5% a yard of walk, stays only for an acolyte at 6%, steps out under a wave
  it outruns, and a squad short a member skips Vesperon's acolyte. r18.
- r12's 10n choices (yes): tank buttons under both auras, no hold under 25%, entry at 60%, Fire Resistance Aura, realm focus by
  lowest health, burst on Tenebron; its retreat under 30% (stay for an acolyte at 15%) is Q16 (b) now.

**Open questions:** none. Q9 is withdrawn.

**Explained, not defects:** `sartharion.wave` and `.corridor` flips are each wave's none-side-none cadence per bot; `.wavehot` the
same per healer. At 25 the main tank drops his target while Gift is up (Sartharion immune) and keeps the aggro. The banner lists
`sartharion.brake` absent where no damage dealer neared his threat, `.beacon` with no holy paladin (10n C), `.platformdealer` at 25,
`.realmretreat` at 25 and where nobody inside fell under the leave line. An acolyte is in a snapshot only while a bot is shifted:
Gift is `sartharion.gift`. After the main tank's death the stripped squad steps in and out of an empty realm until the evade ends.
His Berserk at 30% shows in no hit. `--drakes` counts a dead Tenebron's stale last row as loose. A window's second pull of a pool
starts with Heroism and long cooldowns spent.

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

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
**Stuck (r19):** the main tank under both auras, picked r12, r15, r17, still starts 4 of 7 10n wipes (w108). No code on it
without Q17's answer or a waiver.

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
a short squad in w107 8 of 12, losing 16. A left wave shuts the exit for 7-9 s. A paladin main tank lives through about
25 s of both auras: Divine Protection takes two breaths (2 min Forbearance after), Ardent Defender saves one, and an unbuttoned
breath then is 26-34k through on about 31k (w108: 11 of 13 A / C kills had 20-27 s; past 27 s he died 5 times in 6, the
sixth lived on a Guardian Spirit).

**Composition status.** 25n: window 108 (f33624de4, r18) A 5 of 5 clean, B 5, C 5 (4 needed), as w107 (r17); window 104 (r14)
A 20 of 20, B 18, C 20. 10n clean: w97-w100 (r10-r12) 0 of ~74 each window; w102 (r13) 3 / 0 / 0 of 27 / 24 / 25; w105 (282e569a9,
r15+r16) 15 of 22, 2 of 26, 7 of 25; w106 (891b80df7, post-merge) 4 of 5, 0 of 5, 1 of 5; w107 (r17) 8 / 3 / 7 of 10; w108 (r18)
8 / 10 / 5 of 10: A and B pass, C short.

**Open failures at 10, ranked (w108, 30 pulls, 7 wipes by what started them):**

1. The paladin main tank (A, C) to a Flame Breath: 5 (A os19; C os3, os18, os21, os30), past 25 s of both auras in os18, os19,
   os21. Stuck. Overlaps run long when Vesperon's second acolyte (3:33-3:39) meets Shadron alive at 12-16% (os12, os18, os19),
   or when the squad goes short in Vesperon's first and gives it up (r18: os21, os25; os24 lived on Guardian Spirit). os3:
   Divine Protection went 1.63 s before a breath and ran out 64 ms before the next (`BREATH_BUTTON_LEAD_MS` 1700, see r19).
   os30: Torment alone, right wave, at 25%. B's warrior never met a long overlap.
2. The squad's healer in the realm: 9 deaths, all in kills. She stands at the portal or her raid hold (3244, 535.5), 2-4 yd from
   Shadron's leftover acolyte, takes its 2.5-4.8k swings on Twilight Shift's 1.9k a second, and drops through the 30% leave line
   between two health samples (os2: 31% to 8% on one swing), called out in 2 of 9. Her death makes the squad short, so Vesperon's
   later acolytes are skipped and Torment stays for the rest of the fight.
3. Platform healers: 1 (A os25: Lava Blaze 2:55, Pyrobuffet 3:04, then the squad short and the main tank at 3:22).
4. The off-tank: 1 (C os12, Shadron 3:04).
5. Whelps at 1:30-1:43: 5 deaths in 5 pulls (four ranged, one healer), during Shadron's first acolyte.

**Open failures at 25 (w108, 15 pulls):** no wipe, 10 deaths: B os14's main tank to a breath at 2:00 with no healer in range, 3
more after; Vesperon's and Sartharion's melee 3 each. w104: B's warrior main tank to Sartharion's melee in a right wave, 2 wipes.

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
  those inside give up unless it is at 20%: confirmed (w108: realm deaths 13 in 30 pulls, was 37; none started a wipe, was 6;
  B 10 of 10). Price: a give-up under Gift left both auras 31-42 s, two paladin main tanks dead (os21, os25), Q17.

**Tried and rejected:**

- r3 split buttons at 0:20-1:10 left none for the Gift and Torment waves (r5).
- r12 healers' externals on the main tank under both auras: Pain Suppression is in the realm, Hand of Sacrifice out of reach.
  Not weighed then: C's holy priest is on the platform, and Guardian Spirit reaches 40 yd (Q17 c).
- r13 melee's return to the platform: 18 of 73 pulls on a drake.
- r14 dodging a right wave 3 s later: a Tail Lash stun costs all melee the dodge. Lowest-health blaze first: ten on one is one volley.
- r15 backing the mage out of Q12 (the user's choice); its area damage was what drew the whelps.
- r16 finishing a Shadron at 15% before entering for Vesperon's first acolyte: same main tank risk, since Divine Protection
  covers that overlap. Vesperon's second, with the button gone, is Q17 (a). The mage on adds under a later Gift:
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

**Open questions:** Q17 (r19): how a 10-man ends or survives a both-aura overlap past a paladin main tank's 25 s; (a) finish
Shadron first when Vesperon's acolyte meets him at 25% or less, (b) a short squad's skip and give-up wait for Shadron's death,
(c) C's holy priest keeps Guardian Spirit for the main tank, (d) none. Recommended (a)+(b)+(c), and a stuck waiver for the
Divine Protection lead fix. Q9 is withdrawn.

**Explained, not defects:** `sartharion.wave` and `.corridor` flips are each wave's none-side-none cadence per bot; `.wavehot` the
same per healer. At 25 the main tank drops his target while Gift is up (Sartharion immune) and keeps the aggro. The banner lists
`sartharion.brake` absent where no damage dealer neared his threat, `.beacon` with no holy paladin (10n C), `.platformdealer` at 25,
`.realmretreat` at 25 and where nobody inside fell under the leave line. An acolyte is in a snapshot only while a bot is shifted:
Gift is `sartharion.gift`. After the main tank's death the stripped squad steps in and out of an empty realm until the evade ends.
His Berserk at 30% shows in no hit. `--drakes` counts a dead Tenebron's stale last row as loose. A window's second pull of a pool
starts with Heroism and long cooldowns spent.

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

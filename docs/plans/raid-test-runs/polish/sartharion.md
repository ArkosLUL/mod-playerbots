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
10-man change on `LoneOffTankRaid` (no second off-tank at the pull), as all of r12, r13, r15-r18, r20 is, but r17's landing read.
**Stuck (r19), waived by Q17 (2026-12-05):** the main tank under both auras, picked r12, r15, r17, started 4 of 7 10n wipes
(w108); r20 builds Q17 (a), (b), (c) and the button lead fix.

**Fight model, both sizes.** Drag settles by 0:10. Flame Breath every 10.2 s from 0:08. Waves at 20 s, then every 25 s, side
random. Drakes are called at 0:20, 1:00, 2:00; since the core's new flight (merged with 6bd204bb7) each stops 4 s, glides
at 15 yd/s and lands at 0:30, 1:10, 2:08-2:09, on the same spots. Eggs hatch 42 s
after Tenebron lands into six whelps, again a minute later if he lives. Acolytes: Shadron's (Gift of Twilight: Sartharion
immune, +50% fire) about 16 s after he lands, Vesperon's (Twilight Torment: +75% fire and shadow taken, 1712 per damaging
hit) about 32 s after, each again 32 s after it dies. An acolyte fights within 10 yd of the portal and outlives its drake;
Gift ends with Shadron's death, Torment with Vesperon's. Ardent Defender's save leaves 66233 on the tank for 120 s.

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
8 / 10 / 5 of 10: A and B pass, C short. No pulls since (r19 changed nothing); r20 untested.

**Open failures at 10, ranked (w108, 30 pulls, 7 wipes by what started them):**

1. The paladin main tank (A, C) to a Flame Breath: 5 (A os19; C os3, os18, os21, os30), past 25 s of both auras in os18, os19,
   os21. Overlaps ran long when Vesperon's second acolyte (3:33-3:39) met Shadron alive at 12-16% (os12, os18, os19; r20 a),
   or when the squad went short in Vesperon's first and gave it up (r18: os21, os25; os24 lived; r20 b). os3: Divine
   Protection went 1.63 s before a breath and ran out 64 ms before the next (r20: lead 1.3 s). r20 c gives C one more save.
   os30: Torment alone, right wave, at 25%. B's warrior never met a long overlap.
2. The squad's healer in the realm: 9 deaths, all in kills. She stands at the portal or her raid hold (3244, 535.5), 2-4 yd from
   Shadron's leftover acolyte, takes its 2.5-4.8k swings on Twilight Shift's 1.9k a second, and drops through the 30% leave line
   between two health samples (os2: 31% to 8% on one swing), called out in 2 of 9. Her death makes the squad short, which
   skips Vesperon's acolytes once Shadron is dead (r20).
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
- r20 (10, Q17) Vesperon's later acolyte meeting Shadron at 25% or less waits for his death (`.finishshadron`); a short
  squad's skip and give-up start at Shadron's death; a holy priest keeps Guardian Spirit (class node held while Shadron and
  Vesperon live) and casts it on the main tank during a both-aura Flame Breath with no button up or ready and Ardent
  Defender spent; button lead 1.7 s to 1.3 s: untested.

**Tried and rejected:**

- r3 split buttons at 0:20-1:10 left none for the Gift and Torment waves (r5).
- r12 healers' externals on the main tank under both auras: Pain Suppression is in the realm, Hand of Sacrifice out of reach.
  C's holy priest's Guardian Spirit, on the platform at 40 yd, was not weighed then: r20 builds it.
- r13 melee's return to the platform: 18 of 73 pulls on a drake.
- r14 dodging a right wave 3 s later: a Tail Lash stun costs all melee the dodge. Lowest-health blaze first: ten on one is one volley.
- r15 backing the mage out of Q12 (the user's choice); its area damage was what drew the whelps.
- r16 finishing a Shadron at 15% before entering for Vesperon's first acolyte: same main tank risk, since Divine Protection
  covers that overlap. Vesperon's second and later, with the button gone, are r20 (Q17 a). The mage on adds under a later Gift:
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
- Q17 (yes, 2026-12-05), 10 only: (a) for Vesperon's second and later acolytes, Shadron at 25% or less is finished first;
  (b) while Shadron lives a short squad still enters and stays; (c) C's holy priest keeps Guardian Spirit for the main tank;
  the stuck waiver for `BREATH_BUTTON_LEAD_MS` 1700 to 1300. r20; Q16 (b)'s short-squad skip now waits for Shadron's death.

**Open questions:** none. Q9 is withdrawn.

**Explained, not defects:** `sartharion.wave` and `.corridor` flips are each wave's none-side-none cadence per bot; `.wavehot` the
same per healer. At 25 the main tank drops his target while Gift is up (Sartharion immune) and keeps the aggro. The banner lists
`sartharion.brake` absent where no damage dealer neared his threat, `.beacon` with no holy paladin (10n C), `.platformdealer` at 25,
`.realmretreat` at 25 and where nobody inside fell under the leave line, `.guardianspirit` without a holy priest (A, B, 25) or a
breath under both auras. An acolyte is in a snapshot only while a bot is shifted:
Gift is `sartharion.gift`. After the main tank's death the stripped squad steps in and out of an empty realm until the evade ends.
His Berserk at 30% shows in no hit. `--drakes` counts a dead Tenebron's stale last row as loose. A window's second pull of a pool
starts with Heroism and long cooldowns spent.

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

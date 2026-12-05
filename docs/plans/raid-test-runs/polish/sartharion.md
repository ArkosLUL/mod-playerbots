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
`--flamebreath`, `--loose`, `--mtbreath`, `--bothbreaths`, `--acolytes`, `--trips`, `--exits`, `--landings`, `--whelps`, `--deaths`), tests
in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions: `docs/raids/obsidian-sanctum/sartharion.md`.
Older rounds: `history/sartharion.md`.

## State

Done rule (the user): 25n met (w96, w104); the 10-man check is 8 of 10 clean kills per roster design at 10n. A kill
counts only with three drake landings in `--offtank` (a `Tenebron`, `Shadron` and `Vesperon` spot anchor each; `landing`
is only inbound). **The 25-man play must not change** but for what the user orders (r14): gate a 10-man change on
`LoneOffTankRaid` (no second off-tank at the pull), as all of r12, r13, r15-r18, r20-r22 is, but r17's landing read.
**Stuck (r19), waived by Q17 (2026-12-05):** the main tank under both auras; r22 builds the user's Q19 and Q20 answers on it,
Q18 kept as is.

**Fight model, both sizes.** Drag settles by 0:10. Flame Breath every 10.2 s from 0:08. Waves at 20 s, then every 25 s, side
random. Drakes are called at 0:20, 1:00, 2:00; with the core's new flight each stops 4 s, glides
at 15 yd/s and lands at 0:30, 1:10, 2:08-2:09, on the same spots. Eggs hatch 42 s
after Tenebron lands into six whelps, again a minute later if he lives. Acolytes: Shadron's (Gift of Twilight: Sartharion
immune, +50% fire) about 16 s after he lands, Vesperon's (Twilight Torment: +75% fire and shadow taken, 1712 per damaging
hit) about 32 s after, each again 32 s after it dies. An acolyte fights within 10 yd of the portal and outlives its drake;
Gift ends with Shadron's death, Torment with Vesperon's. Ardent Defender's save leaves 66233 on the tank for 120 s.

**At 25 (met).** Tenebron dead 1:22, Shadron 2:15, Vesperon 3:08, Sartharion 5:03 / 4:52 / 4:59 (A / B / C, w104). An acolyte
dies in 7-10 s, two realm trips a pull. The last stretch is 108-117 s, 16-17 s of it under 10%; one late wipe in 60, none in 15 (w107).

**At 10.** Health: each drake 1.59M (25: 3.63M), Sartharion 4.08M (12.5M), acolyte 272k (453k), whelp 91k, Lava Blaze 36k;
tanks ~30k, damage dealers ~22k. Tenebron dead 1:11-1:35; Shadron at 20-27% (medians) at Vesperon's first acolyte, dead
3:10-3:47. Both auras run from 2:40 until Vesperon's acolyte (killed in a median 23-26 s) or Shadron dies: breaths at 2:40,
2:50, 3:00-3:01, often 3:10-3:11, 32-41k through on an unbuttoned main tank (11-12k with neither aura, 20-24k under Gift
alone). Where the 2:40 breath falls against Torment's arrival shifts per window (core map tick, not ours): within 0.11 s in
26 of 28 w115 pulls, 0.3-0.73 s after it in w112, 0.08-0.4 s after in w108. A paladin main tank lives about 25 s of both:
Divine Protection takes two breaths (2 min Forbearance after), Ardent Defender saves one, then 26-34k through on about 31k.
A warrior's Shield Wall takes 2:40 and 2:50, Last Stand alone 3:00-3:01: 37-48k through without the holy paladin's Fire
Resistance Aura, which a right first Torment wave puts 44-50 yd off, 17-24k under it. A trip for Vesperon's: 4 damage
dealers and a healer kill it within 40 s 71 times in 99; with 3 damage dealers 1 in 9, with no healer 2 in 7. A left wave
shuts the exit for 7-9 s.

**Composition status.** 25n: w108 (f33624de4, r18) A 5 of 5 clean, B 5, C 5 (4 needed), as w107; w104 A 20 of 20, B 18, C 20.
10n clean A / B / C: w105 15 / 2 / 7 of ~24; w107 (r17) 8 / 3 / 7 of 10; w108 (r18) 8 / 10 / 5; w112 (r20) 6 / 6 / 6;
w115 (2424ffe5f, r21) 5 / 5 / 4, every miss a wipe. r22 untested.

**Open failures at 10, ranked (w115, 16 wipes by what started them):**

1. Early deaths before 2:30: 6 (A os1, os13, os22; C os6 whelps on the healers, os27, os30). Pulls with one wiped 6 of 9
   (w112 4 of 6, w108 5 of 9): steady, not the drop.
2. The main tank to a breath: 5. B os17, os26 at 3:00-3:01 (Last Stand, no Fire Resistance Aura, 46-48k), os23 at 2:40
   (the breath on Torment's tick, no button): Q18, kept as is. A os10, C os3: Divine Protection spent under 25% at 1:39 /
   2:36, dead at 3:00 after Ardent Defender's save (os3 Guardian Spirit `reach`): Q19, r22.
3. The off-tank with two drakes on him: died before the main tank in 6 w115 wipes (w112 3, w108 1); first death in B os5.
   65-69k taken in his last 12 s, half of it Shadron's and Vesperon's melee.
4. The first trip for Vesperon's acolyte: realm deaths 2:40-3:20 in 7 pulls (w112 2, w108 0), 6 of them under a left 2:50
   wave; first death in C os21 (2:54). B os29: Shadron's leftover acolyte killed the squad's healer at 3:04.
5. Platform: A os7 Lava Strike on two healers at 2:55; C os15 a ranged to Vesperon at 2:57.

**Open failures at 25:** no wipe in w108 (B os14's main tank to a breath at 2:00, no healer in range); w104 2 wipes, B's
warrior main tank to Sartharion's melee in a right wave.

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
  healers' X, Fire Resistance Aura. r13 (10) melee's stand under a wave; Q11; Q12 mage out.
- r14 from the last drake's death melee stay on him, ranged take blazes: confirmed (w104).
- r15 (10) buttons timed to the breath, none for Gift alone, paladin main tank's Fire Resistance Aura, area damage held near a loose
  whelp, add taunts off the mage: confirmed (w105).
- r16 (10) Q15 (c), the squad enters for Shadron's first acolyte only: confirmed (w105).
- r17 (10) a warrior main tank's Shield Wall first under both auras, the main tank on Sartharion under Gift: confirmed (w107).
  Healers hold damage under Torment: partial. Both sizes, inbound drakes read off their glide spline: confirmed.
- r18 (10, Q16 b) realm leave line 30% plus 1.5% a yard of walk, kept only for an acolyte at 6%, the exit through a left wave it
  outruns, a short squad skips Vesperon's acolyte: confirmed (w108: realm deaths 13 in 30 pulls, was 37).
- r20 (10, Q17), judged on w112 and w115: (a) `.finishshadron` latched in 2 kills only; (b) a short squad entering while
  Shadron lives, 4 kills in 11 (r18's skip 1 in 5); (c) Guardian Spirit saved the 3:09-3:11 breath in w112 os9, w115 os18
  (kill), os21, os30, its keep cost only w112 os21 (Q20); (d) lead 1.3 s, Divine Protection took two both-aura breaths in
  every w115 A / C press. Kept: none cost a pull.
- r21 (10) any bot's tick cuts the holy priest's cast across a both-aura breath while Guardian Spirit is due: never fired in
  w115 (no `interrupt`), no breath death with him casting across it.
- r22 (10, Q19 a, Q20 a): untested.

**Tried and rejected:**

- r3 split buttons at 0:20-1:10 left none for the Gift and Torment waves (r5).
- r12 healers' externals on the main tank under both auras: Pain Suppression is in the realm, Hand of Sacrifice out of reach.
- r13 melee's return to the platform: 18 of 73 pulls on a drake.
- r14 dodging a right wave 3 s later: a Tail Lash stun costs all melee the dodge. Lowest-health blaze first: ten on one is one volley.
- r15 backing the mage out of Q12 (the user's choice); its area damage was what drew the whelps.
- r16 finishing a Shadron at 15% before Vesperon's first acolyte: Divine Protection covers that overlap. The mage on adds under a
  later Gift: blazes cost the off-tank 0.1k a second either way.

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
- r12's 10n choices (yes): tank buttons under both auras, entry at 60%, Fire Resistance Aura, realm focus by lowest health, burst
  on Tenebron; its retreat is Q16 (b) now, its "no hold under 25%" Q19 now.
- Q17 (yes, 2026-12-05), 10 only: (a) for Vesperon's second and later acolytes, Shadron at 25% or less is finished first;
  (b) while Shadron lives a short squad still enters and stays; (c) C's holy priest keeps Guardian Spirit for the main tank;
  the stuck waiver for `BREATH_BUTTON_LEAD_MS` 1700 to 1300. r20; Q16 (b)'s short-squad skip now waits for Shadron's death.
- Q18 "Keep as is for now" (2026-12-05): B's warrior keeps the 3:01 breath on Last Stand, no healer moved for his aura.
- Q19 (a) (2026-12-05), 10 only: before Vesperon's first acolyte a paladin main tank keeps Divine Protection under 25% while
  Ardent Defender is unspent. r22.
- Q20 (a) (2026-12-05), 10 only: the Guardian Spirit keep yields to a dying off-tank while the main tank has a button running
  or ready and Ardent Defender unspent. r22.

**Open questions:** none.

**Explained, not defects:** `sartharion.wave` and `.corridor` flips are each wave's none-side-none cadence per bot; `.wavehot` the
same per healer. At 25 the main tank drops his target while Gift is up (Sartharion immune) and keeps the aggro. The banner lists
`sartharion.brake` absent where no damage dealer neared his threat, `.beacon` with no holy paladin (10n C), `.platformdealer` at 25,
`.realmretreat` at 25 and where nobody inside fell under the leave line, `.guardianspirit` without a holy priest (A, B, 25) or a
breath under both auras, `.spiritkeep` without that priest or a heal his class node weighed; `.guardianspirit`'s `unable` after a
cast is the cooldown. An acolyte is in a snapshot only while a bot is shifted: Gift is `sartharion.gift`. After the main
tank's death the stripped squad steps in and out of an empty realm until the evade ends. His Berserk at 30% shows in no hit. `--drakes` counts a dead Tenebron's stale last row as
loose. A window's second pull of a pool starts with Heroism and long cooldowns spent. A breath at 0k through is Ardent
Defender's or Guardian Spirit's save.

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

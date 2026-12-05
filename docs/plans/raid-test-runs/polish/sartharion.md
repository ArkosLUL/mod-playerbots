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
`LoneOffTankRaid` (no second off-tank at the pull), as all of r12, r13, r15-r18, r20-r23 is, but r17's landing read.
**Stuck (r19), waived by Q17 (2026-12-05):** the main tank under both auras; r22 builds the user's Q19 and Q20 answers on it,
r23 fixes Q20's yield, Q18 kept as is.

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
Divine Protection takes two breaths (2 min Forbearance after), Ardent Defender saves one, then 26-34k through on about 31k;
C's Guardian Spirit saves one more, but its 3 min cooldown (no glyph) leaves it out of the overlap if cast in the 3 min before.
A warrior's Shield Wall takes 2:40 and 2:50, Last Stand alone 3:00-3:01: 37-48k through without the holy paladin's Fire
Resistance Aura, which a right first Torment wave puts 44-50 yd off, 17-24k under it. A trip for Vesperon's: 4 damage
dealers and a healer kill it within 40 s 71 times in 99; with 3 damage dealers 1 in 9, with no healer 2 in 7. A left wave
shuts the exit for 7-9 s.

**Composition status.** 25n: w108 (f33624de4, r18) A 5 of 5 clean, B 5, C 5 (4 needed), as w107; w104 A 20 of 20, B 18, C 20.
10n clean A / B / C: w105 15 / 2 / 7 of ~24; w107 (r17) 8 / 3 / 7 of 10; w108 (r18) 8 / 10 / 5; w112 (r20) 6 / 6 / 6;
w115 (r21) 5 / 5 / 4; w117 (0209cdfb1, r22) 7 / 5 / 2, every miss but C os24 (8 deaths) a wipe. r23 untested.

**Open failures at 10, ranked (w117, 16 misses by what started them):**

1. Early deaths before 2:00: 9 pulls, 7 wiped (w115 6 of 9, w112 4 of 6, w108 5 of 9): steady. Whelps first in 6 (the
   kept-out mage os13, os14, os23, os12; healers os15, os29), Lava Strike 3, Lava Blaze 2, Shadow Breath 1.
2. The main tank to a breath: 5. B os20, os26 at 3:00 (Q18, kept: the 2:40 Gift breath took him under 25%, Shield Wall
   at 2:40.5 covered 2:50 only, Last Stand alone 29-42k). C os27 at 3:10: Guardian Spirit spent on the off-tank at 1:44
   (r23). C os3 4:22, os21 4:42, Shadron dead, a 12k Torment breath on a low tank: os21 a right wave held all three
   healers 51 yd off for 10 s (68% to 7%); os3 healers in range, no direct heal on him 4:12-4:22.
3. A / C main tank past every save (os10, os13, os30 at 3:11-3:21: Divine Protection 2:50 / 3:00, Ardent Defender 3:10,
   the next kills) where Vesperon's first acolyte lived 38-43 s after early or realm deaths.
4. The off-tank before the main tank: A os25 (3:13), C's bear os6, os30 (3:05), os18 (4:21); w115 6, w112 3, w108 1.
5. The first trip's realm deaths: os10, os30 (2:55-3:00, os30 under a left wave), os9 (kill); w115 7 pulls, w112 2.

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
- r20 (10, Q17): (a) Shadron finished in 2 kills; (b) short squad in while Shadron lives, 4 kills in 11; (c) the spirit
  saved the 3:09-3:11 breath 4 times; (d) 1.3 s lead, two breaths a press: kept, none cost a pull (w112, w115).
- r21 (10) any bot cuts the holy priest's cast across a breath while the spirit is due: never fired (w115, w117).
- r22 (10) Q19 (a): confirmed (w117: `low held` in 4 pulls, no press under 25% before 2:40 with Ardent Defender unspent, no
  2:50-3:00 death, no Lay on Hands on him). Q20 (a): its yield took an off-tank at 62-78% too (C os15, os27, no save).
- r23 (10) the Q20 yield only to an off-tank under 25% by his own health: untested.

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
  or ready and Ardent Defender unspent. r22; r23 reads "dying" as under 25% by his own health.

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

## Round 23 (window 117, build 0209cdfb1, 10n, judges r22)

Read: State, r22, window 117's report; per pull of all 30 `--mtbreath`, `--windows`, `--deaths`, `--bothbreaths`,
`--tankheal`, `--platform`, `--trips`, `--acolytes`, `--exits`, `--whelps`; scratch reads of the off-tank's health at each
Guardian Spirit cast, its save heal 48153, every Lay on Hands and Guardian Spirit cast with its target, Ardent Defender's
66233, the main tank's last 15 s with healer distances in os3 and os21, the kept-out mage's casts under the whelps.

**Stop rules.** Not polished: A 7, B 5, C 2 of 10 (25n met). Stuck waived (Q17).

**Deaths (15 wipes, C os24 a kill with 8):** by start in State's ranking: early 4 (os13, os14, os15, os29) plus os25, os30
weakened by one, the main tank to a breath 5 (B os20, os26 3:00; C os27 3:10, os3 4:22, os21 4:42), the off-tank C os6,
os18, the realm A os10, os23 late after an early death. By mechanic Flame Breath 45 in 14 pulls (first 3:21 median),
Vesperon's melee 30, Sartharion's 26, Lava Blaze 16, Shadron's 13, whelps 11 in 6 (first 1:34), Torment 10, Lava Strike 9.

**r22 on the deaths it targeted.**

- Q19 (A, C): `low held` fired in A os4 (1:43, 2:40), os13 (2:11), C os9 (1:47), os24 (1:39); no Divine Protection under 25%
  before 2:40 with Ardent Defender unspent anywhere (C os15's 2:03 press came after his save at 1:39.5); no main tank death
  at 2:50-3:00 (w115: A os10, C os3); no Lay on Hands on a paladin main tank. Confirmed. A / C main tank breath deaths moved
  to 3:11-3:21 (os10, os13, os30): Divine Protection took 2:50 and 3:00, Ardent Defender 3:10, the next killed him, with
  Vesperon's first acolyte alive 38-43 s (os13 at 100%, os30 74%) after early or realm deaths.
- Q20 (C): the yield fired in os15 1:31 (off-tank 78%), os27 1:44 (62%), os30 1:40 (16%), os9 3:01 (6%); the save heal
  48153 came only in os9 (3:04, 24k, a kill). os27: Ardent Defender saved at 3:07.8, the 3:10 breath found the spirit
  on cooldown (`unable`, 3 min, no glyph) and killed him (30k): the wipe. os30's 3:21 death was `reach` (57 yd, right wave)
  either way.

**Picked: the Q20 yield on an off-tank who was not dying (bug).** Q20 (a) gives the spirit to a dying off-tank.
`GuardianSpiritYieldsToOffTank` (`SartharionHealing.cpp:143`) checked only that the off-tank was the priest's
`party member to heal`; the node it frees is `guardian spirit on party` under `party member critical health` (relevance
36.2 in os27 at 1:44.660). It fired on a resto shaman under 25% (os27 8.5% at 1:42.2-1:43.8, os15 back from
Reincarnation at 20% at 1:29.5); its queued cast went to whoever was the heal target by then: the off-tank at 62%
(snap 1:44.033 61.99%, 1:45.248 65.69%) and 78% in os15. Fix: the yield also needs the off-tank under
`sPlayerbotAIConfig.CriticalHealth` (25%) by his own health, read when the cast runs. It keeps os30's and os9's casts
and drops os15's and os27's. C only (the only holy priest), 10 only (the keep is off without a lone off-tank).

Reader: `--mtbreath`'s keep line prints each cast on the off-tank with his health then and whether its save fired
(`cast on the off-tank 1:44 at 62% no save`), tested.

**Not picked.**

- Early deaths: steady (7 of 9 such pulls wiped; w115 6 of 9). Whelps on the kept-out mage (os13, os14, os23, os12) with 1-3
  Flamestrike / Blizzard casts each, as in the kill os1 (3 / 3): area damage is no longer what tells them apart.
- B os20, os26: the 2:40 Gift breath took the warrior under 25%, `low` pressed Shield Wall at 2:40.5, it covered 2:50 only,
  Last Stand alone took 3:00 (42k, 29k): Q18's case, kept as is.
- C os21: a right wave at 4:30 held all three healers 51 yd from the main tank for 10 s, 68% to 7% under Torment; os3: healers
  at 24-33 yd, no direct heal on him 4:12-4:22 (Renew, Earth Shield ticks only), two 12k breaths. One pull each.

**Next window should show (10n):** C: `offtank` notes and casts on the off-tank only under 25% (`--mtbreath` reads his
health at each cast); the spirit ready for the main tank's 3:08-3:21 breaths unless a dying off-tank took it; no
`unable` with the off-tank's cast above 25%. A / B unchanged. Next pick: the first Vesperon trip's 38-43 s acolytes behind
the 3:11-3:21 deaths, or the off-tank first in C (bear: os6, os18, os30).

Shared code: none touched.

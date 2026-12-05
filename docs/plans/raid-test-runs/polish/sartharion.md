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
`LoneOffTankRaid` (no second off-tank at the pull), as all of r12, r13, r15-r18, r20, r21 is, but r17's landing read.
**Stuck (r19), waived by Q17 (2026-12-05):** the main tank under both auras, picked r12, r15, r17, r20, started 6 of 12 10n wipes
in w112; r21 only fixes r20 (c)'s miss under the waiver, the rest waits on Q18-Q20.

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
tanks ~30k, damage dealers ~22k. Tenebron dead 1:14-1:27; Shadron at 26-32% at Vesperon's first acolyte, dead 3:25-3:28
(w105). Both auras run from 2:40 until Vesperon's acolyte or Shadron dies: breaths at 2:40, 2:50, 3:01, in 2-4 pulls of 10
a composition 3:11 (w112), 32-41k through on an unbuttoned main tank (11-12k with neither aura, 20-24k under Gift alone). A
paladin main tank lives about 25 s of it: Divine Protection takes two breaths (2 min Forbearance after), Ardent Defender saves
one, then 26-34k through on about 31k. A warrior's Shield Wall takes 2:40 and 2:50, Last Stand alone 3:01: 37-44k through
without the holy paladin's Fire Resistance Aura, which a right first Torment wave puts 44-50 yd off, 17-24k under it. A trip
for Vesperon's: 4 damage dealers and a healer kill it within 40 s 71 times in 99; with 3 damage dealers 1 in 9, with no
healer 2 in 7. A left wave shuts the exit for 7-9 s.

**Composition status.** 25n: w108 (f33624de4, r18) A 5 of 5 clean, B 5, C 5 (4 needed), as w107; w104 A 20 of 20, B 18, C 20.
10n clean A / B / C: w97-w102 3 of ~370; w105 15 / 2 / 7 of ~24; w107 (r17) 8 / 3 / 7 of 10; w108
(r18) 8 / 10 / 5; w112 (27261bc0f, r20) 6 / 6 / 6, every miss a wipe. r21 untested.

**Open failures at 10, ranked (w112, 30 pulls, 12 wipes by what started them):**

1. The main tank to a both-aura breath: 6. B os14, os17, os20 at 3:01 on Last Stand alone (os14, os20 41-44k with no Fire
   Resistance Aura after a right wave, os17 37k under it; w107 three, w108 none): Q18.
   A os28, C os9: Divine Protection went under 25% on a Gift breath at 1:39-1:40, so the overlap ran a save short (dead 2:51,
   3:11): Q19. C os18 3:11: the priest's Prayer of Healing ran across the breath, Guardian Spirit ready: r21.
2. The off-tank: 3 (A os25, C os21, os27; w107 3, w108 1). os21: the Guardian Spirit keep held the priest's class node at
   2:46.6 with him at 32%, dead 0.9 s later: Q20. os27: a healer to a Lava Blaze 2:59, him to Vesperon 3:05.
3. The squad's healer in the realm (w108 9 deaths in kills; w112 A os7's wipe): Shadron's leftover acolyte, 2-4 yd off at the
   portal or her hold (3244, 535.5), swings 2.5-4.8k on top of Twilight Shift, through the leave line between samples.
4. Lava Strike (A os19, 3:21), early deaths (B os5); whelps at 1:30-1:43: 6 deaths in 5 pulls.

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
- r20 (10, Q17), w112: (a) `.finishshadron` never latched, Shadron always died before Vesperon's second acolyte: untested.
  (b) a short squad enters while Shadron lives: 6 pulls, 1 kill, 3 with the first death before it; r18's skip lost 4 of 4:
  even. (c) Guardian Spirit for the main tank: os9's 3:01 save (dead 3:11), os24's 3:09.8 unused (Torment fell first), os18
  missed (r21), the keep cost os21 (Q20); C's main tank breath deaths 4 to 2. (d) lead 1.3 s: confirmed, Divine Protection
  took two both-aura breaths in 16 of 17 A / C pulls (13 of 18).
- r21 (10) any bot's tick cuts the holy priest's cast or channel still running 0.5 s before a both-aura breath lands while
  Guardian Spirit is due: untested.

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
- r12's 10n choices (yes): tank buttons under both auras, no hold under 25%, entry at 60%, Fire Resistance Aura, realm focus by
  lowest health, burst on Tenebron; its retreat is Q16 (b) now.
- Q17 (yes, 2026-12-05), 10 only: (a) for Vesperon's second and later acolytes, Shadron at 25% or less is finished first;
  (b) while Shadron lives a short squad still enters and stays; (c) C's holy priest keeps Guardian Spirit for the main tank;
  the stuck waiver for `BREATH_BUTTON_LEAD_MS` 1700 to 1300. r20; Q16 (b)'s short-squad skip now waits for Shadron's death.

**Open questions (r21, 10 only):**

- **Q18**, B's warrior at the 3:01 breath: Shield Wall is out, Last Stand adds no mitigation, and after a right first Torment
  wave the holy paladin is beyond his Fire Resistance Aura's 40 yd: 37-44k through, about his whole health (os14, os20 died;
  w108's five lived). (a) The holy paladin holds (3227, 526), 36.7 yd from his right hold, through that wave, an exception to
  Q1's split (its cone risks: the boss doc's right-wave gap). (b) Leave it. Recommended: (a).
- **Q19**, r12 holds no Divine Protection under 25%, so a Gift breath at 1:39-1:40 spent it in A os28 and C os9 and
  Forbearance left the overlap a save short. (a) Before Vesperon's first acolyte, hold it there while Ardent Defender is
  unspent: that save fires only on a killing blow, so a tank healed back up spends nothing. (b) Keep r12. Recommended: (a).
- **Q20**, the Guardian Spirit keep held C's priest at 2:46.6 in os21 with the off-tank at 32% on two drakes, dead 0.9 s
  later. (a) It yields to the off-tank while the main tank has a button running or ready and Ardent Defender unspent: his next
  unsaved breath is then 3:11 (2 of 10 C pulls), the off-tank's death a wipe every time. (b) Keep it. Recommended: (a).

**Explained, not defects:** `sartharion.wave` and `.corridor` flips are each wave's none-side-none cadence per bot; `.wavehot` the
same per healer. At 25 the main tank drops his target while Gift is up (Sartharion immune) and keeps the aggro. The banner lists
`sartharion.brake` absent where no damage dealer neared his threat, `.beacon` with no holy paladin (10n C), `.platformdealer` at 25,
`.realmretreat` at 25 and where nobody inside fell under the leave line, `.guardianspirit` without a holy priest (A, B, 25) or a
breath under both auras; its `unable` after a cast is the cooldown. An acolyte is in a snapshot only while a bot is shifted:
Gift is `sartharion.gift`. After the main tank's death the stripped squad steps in and out of an empty realm until the evade ends.
His Berserk at 30% shows in no hit. `--drakes` counts a dead Tenebron's stale last row as loose. A window's second pull of a pool
starts with Heroism and long cooldowns spent. A breath at 0k through is Ardent Defender's or Guardian Spirit's save.

## Round 21 (window 112, build 27261bc0f, 10n, judges r20)

Read: State, r20, window 112 (10n, 30 pulls, r20) and window 108 job 5 (r18/r19); `--mtbreath`, `--defensives`, `--exits`,
`--deaths` and the new `--bothbreaths` on every w112 pull and on w107/w108's B and C pulls; Guardian Spirit keep vetoes
against the deaths within 4 s in every w112 C pull.

**Stop rules.** Not polished: A 6, B 6, C 6 of 10. Stuck: the both-aura failure is picked a fifth time; Q17's waiver covers
r20's parts, and r21 only fixes (c)'s miss.

**Deaths (12 wipes, by the death that started each):** the main tank to a both-aura breath 6 (B os14, os17, os20 3:01; A os28
2:51; C os9, os18 3:11); the off-tank 3 (A os25, C os21 2:47, C os27 3:05 after a healer to a Lava Blaze 2:59); Lava Strike
A os19; early deaths B os5; the realm healer A os7. By mechanic Flame Breath 45 in 11 pulls (first 3:11 median), Sartharion's
melee 26 in 9, Vesperon's 20 in 11, Lava Blaze 12 in 9: the deaths after a tank falls.

**Verdict on r20, each part on the pulls where it fired and where it did not:**

- (a) never fired: no `.finishshadron` 1, Shadron died before Vesperon's second acolyte in every pull. It cannot cost a pull.
- (b) fired in os5, os9, os11, os19, os21, os25: 1 kill (os11), the first death before it in 3. w108's r18 skip lost 4 of 4
  short squads. Even: kept.
- (c) cast twice: os9 2:59.5 saved the 3:01 breath (0k through), the tank dead 3:11 (Ardent Defender spent 2:51, Divine
  Protection 1:40); os24 3:09.8 ran out unused, Torment fell before the 3:11 landing. Missed os18 (below). The keep vetoed
  the class node at 2:46.6 in os21 with the off-tank at 32% on Shadron and Vesperon; he died 2:47.5 and the pull wiped. Other
  deaths within 4 s of a veto: os9 2:56 in the realm, os18 3:16 after the main tank, os12 1:36 a ranged to a whelp in a clean
  kill. C's main tank breath deaths 4 to 2,
  C clean 5 to 6. Kept: the keep cost os21, but without it the spirit goes to whoever falls under 15% first (before 2:40 in 7
  of 10 C pulls, w108), so Q20 narrows it instead.
- (d) Divine Protection took two both-aura breaths in 16 of 17 A / C pulls (w108 13 of 18); every B Shield Wall took two.
  Confirmed.
- B fell 10 to 6 with no r20 part on it: no holy priest, (b) not in os14/os17/os20, Last Stand at 2:59-3:00 as in w107/w108.

No r20 part explains the drop: kills 18 / 23 / 18 in w107 / w108 / w112, and w107 lost B to the same 3:01 breath 3 times.

**B's 3:01 breath (`--bothbreaths`, B of w108 and w112):** Shield Wall from 2:40 covers 2:40 and 2:50, Last Stand from
2:59-3:00 the 3:01. After a right first Torment wave: nearest healer 43-50 yd, no Fire Resistance Aura, 37-44k through
(w108 os5, os11, os23, os26, os29 lived at 37-42k; w112 os14 44k, os20 41k died). After a left one: 27-36 yd, aura up,
17-24k (w112 os17 37k under it, died at 83%). Q18.

**A os28, C os9:** Divine Protection at 1:39 / 1:40 under 25% on a Gift breath (r12: no hold there), so 2:40 met Forbearance:
os28 Ardent Defender 2:40, dead 2:51 (31k through); os9 Ardent Defender 2:51, Guardian Spirit 3:01, dead 3:11 (36k). Q19.

**The failure fixed: C's Guardian Spirit missed a killing breath (os18).** At 3:11 (landing 3:11.287) Divine Protection was
spent on 2:40 and 2:50, Ardent Defender's save on 3:01 (0k through), the spirit ready; the priest cast Prayer of Healing
3:09.089-3:11.327 across the landing, and 33k through killed the tank. Root cause: a bot mid-cast runs no trigger
(`PlayerbotAI.cpp:336-417` yields while a spell prepares), so `sartharion guardian spirit` (`SartharionDefinition.cpp:71`)
could fire only after the heal, past the landing; r20's "the whole 2 s cast serves" held only for a free priest (os9, os24).

**Fix (10n, `LoneOffTankRaid`):** `InterruptForGuardianSpirit` (`SartharionHealing.cpp:297`), from every bot's
`TickSartharion` before the tracker gate (`SartharionTick.cpp:66`): while a Flame Breath is cast, a holy priest duty bot on
the platform with the spirit off cooldown, a `due` call, and a cast still running 0.5 s before the landing or any channel
(`CastOutlastsBreath`, line 149) gets `RequestSpellInterrupt()` and a `sartharion.guardianspirit` `interrupt` note; his next
update cuts the cast (`PlayerbotAI.cpp:346`) and the existing node casts the spirit. `GuardianSpiritCall` is split so both
share its checks; `GuardianSpiritDueOn` keeps the `unable` step. Reader: `--bothbreaths` (wave and how long it ran, nearest
platform healer, button / Fire Resistance Aura / spirit, before and through, the priest's cast across the landing), tested.

**Next window should show (10n, C):** `interrupt` notes followed by a `due` and the spirit on the main tank before the landing;
no killing both-aura breath on C's main tank with the spirit ready and the priest casting across it in `--bothbreaths`. A and
B unchanged by r21; their both-aura deaths wait on Q18 and Q19, os21's kind on Q20.

Shared code: none touched.

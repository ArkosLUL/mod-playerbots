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
`--flamebreath`, `--loose`, `--mtbreath`, `--landings`, `--whelps`, `--deaths`), tests in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics
and decisions: `docs/raids/obsidian-sanctum/sartharion.md`. Older rounds: `history/sartharion.md`.

## State

Done rule (the user): 25n met in window 96; the 10-man check is 8 of 10 clean kills per roster design at
10n. A kill counts only with three drake landings in `--offtank` (a `Tenebron`, `Shadron` and `Vesperon`
spot anchor each; `landing` is only inbound). **The 25-man play must not change** but for what the user orders (r14): gate a
10-man change on `LoneOffTankRaid` (no second off-tank at the pull), as all of r12, r13 and r15 is. r14 runs at 25n in window 104 (60 pulls);
the 25n bar must hold there.

**Fight model, both sizes.** Drag settles by 0:10. Flame Breath every 10 s from 0:08. Waves at 20 s, then
every 25 s, side random. Tenebron lands 0:31-0:40, Shadron 1:13-1:18, Vesperon 2:11-2:15. Eggs hatch 42 s after he
lands (1:14-1:18) into six whelps, again a minute later if Tenebron lives; dead before that he hatches none. Acolytes: Shadron's (Gift
of Twilight: Sartharion immune, +50% fire) 1:29-1:33, Vesperon's (Twilight Torment: +75% fire and shadow taken,
1712 per damaging hit) 2:43-2:47, each again 32 s after it dies. An acolyte runs to the squad and fights within
10 yd of the portal; it outlives its drake.

**At 25 (met).** Tenebron dead 1:22, Shadron 2:15, Vesperon 3:09, Sartharion 7:35 (medians). An acolyte dies
in 7-10 s, two realm trips a pull, 6% of the fight, three healers out. From 3:10 he is at 70% and the fight is only him, waves and Lava
Blazes: 0.2 a second to 10%, then 1.6 (91k each), Lava Strike 16k a second on the raid. Before r14 that took 238-306 s, 114-169 s of it
under 10%, and held every late wipe.

**At 10 (w102, 76 pulls, r13).** Health: each drake 1.59M (25: 3.63M), Sartharion 4.08M (12.5M), acolyte 272k
(453k), whelp 91k, Lava Blaze 36k; tanks and main tank ~30k, damage dealers ~22k. Tenebron 24% at 1:12, dead 1:30 (w100 1:54), dead at Shadron's
first acolyte in 42 pulls. Shadron 62% at 2:20, 52% at 2:45; the squad out, he loses 17k a second with the mage alive, 12.5k with it dead. A trip 24 s
(four damage dealers), acolytes live 19 / 24 / 25 s: from 2:20 to his death (4:24, 4:27, 5:10 in the kills) the squad is in the realm 70% of the time. Melee
out of reach 29% (37%), under a wave 39% (56%). Healers' mana, kills: 62% at 2:00, 48% at 4:00, 29% at 5:00, 28% at 6:00, 55% at 8:00. After Shadron the
kills met nothing that kills the main tank (a breath 8k, 13k under Torment) and took 6:00 more for Vesperon and Sartharion (before r14).

**Flame Breath on the main tank, Shadron up** (w100 + w102, before resist and absorb / through / killed him unbuttoned): neither aura 16k / 10k / 1%;
Gift 24k / 19k / 3% (642); Torment 28k / 21k / 11% (263); both 42k / 27k / 56% (55). Under a button 1% (262). One every 10.2 s.

**Can (b) kill? Yes, 3 of 76, A only** (os13, os19, os7; all three with the mage alive, whelps on the off-tank or ghouls, no death before 5:44). It
does not scale: 70% of 2:20-4:24 in the realm leaves 10 or more breaths at 11% and several at 56% before Shadron dies. Q15.

**Composition status.** 25n: window 96 (62bd17742, r10) A 20 of 20 clean, B 17, C 18 (16 needed); all 57
kills of 62 with three landings; r14 changes the play after the last drake, window 104 due. 10n clean: window 97 (a0e2d1def, r10) 0 of 24 / 25 / 24; window 98 (b59b5c059,
r11) 0 of 25 / 24 / 26; window 100 (6b58fc1e0, r12) 0 of 24 / 26 / 23; window 102 (75756280d, r13) 3 of 27 / 0 of 24 / 0 of 25.

**Open failures at 10, ranked (w102, 73 wipes by the first main tank, off-tank or healer dead):**

1. Flame Breath on the main tank 32 (A 11, B 12, C 9), 2:40-4:42: r15 buttons and aura; Shadron's slow death behind it, Q15.
2. The off-tank 18 (A 7, B 5, C 6), under two drakes, Torment and 4-6 Lava Blazes at 2:52-3:06 and 3:46-4:58. The mage alive
   kills the blazes; his buttons go at 40 / 60% as they come up.
3. Healers 21 (A 5, B 6, C 10): Lava Strike 7 (2.2 hit per strike, up to 17k in 5 s under Torment), whelps 6, blazes 3, 1:21-1:48 and 2:56-3:51.
4. The mage dead to whelps at 1:33-2:02 in 23 pulls (A 3, B 9, C 11), no wipe by itself, but no kill and no dead Shadron in the 30 pulls it
   was dead by 2:10: r15.
5. C's hunter takes Sartharion at 0:08-0:10 for 1-2 s, just after the drag (4 of 25 pulls, w100 3 of 23; A 1 of 51, B none): he settles at (3224, 500)
   instead of (3227, 504), facing 190-200 degrees, and breaths hit the melee on a drake (ends 1:39, 2:05, 2:09, 3:13). The brake catches it late.
6. Melee to Tenebron before 1:00: 5.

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
- r12 (10), kept by the user, verdict in round 13: retreat and entry health, realm focus, the burst on Tenebron, melee off the landing, spent fissures,
  main tank button under both auras, healers' X, Fire Resistance Aura.
- r13 (10): melee's stand under a wave confirmed; Q11 seldom matters (6 fresh pairs in 76 pulls); Q12's mage out: the
  user's choice stays, its area damage was the harm (r15).
- r14: from the last drake's death melee stay on him, ranged take blazes in reach, melee's waves there; window 104.
- r15 (10): Q13 (a), main tank buttons timed to the breath and none for Gift alone, paladin main tank's Fire Resistance Aura, ranged area
  damage held near a loose whelp, add taunts off the mage; not pulled yet.

**Tried and rejected:**

- r3 split buttons (a button at each split while Shadron or Vesperon live): they went at
  0:20-1:10, where he takes the least, leaving none for the Gift and Torment waves. Replaced r5.
- r12 healers' externals on the main tank under both auras: Pain Suppression is in the realm, Hand of Sacrifice (30 yd)
  out of his reach; only C's Guardian Spirit would count.
- r14 dodging a right wave 3 s later: a Tail Lash stun in that window costs all melee the dodge. Lowest-health blaze first for ranged: ten on
  one is one volley.
- r13 melee's return to the platform (they walk to the raid line): 18 times in 73 pulls on a drake, the rest at 0:08.
- r15 backing the mage out of Q12: the user's choice; only its area damage drew the whelps (w100, all five in: 8 of 73 pulls with a
  whelp death before 2:10, w102 30 of 76).

**User answers in force:**

- Q1 (2026-11-29, yes): under a left wave two healers take the main tank's gap (Y ~508, X 3240-3250),
  the rest stay; right waves stay split. Built r3.
- Q2 (2026-11-29, yes): Tenebron's tank spot (3266, 561), its right-wave fallback (3266, 535.5). Built r3.
- Q3 (2026-11-29, yes): the main tank spends its defensives at any wave while Gift of Twilight or Twilight
  Torment is up, and at 25% health. Built r5. At 10 r15 keeps them off Gift alone, so one is left for both auras (r12's choice).
- Q4 (a) (2026-11-30, yes): the holy paladin keeps Beacon of Light on the main tank all fight. Built r7.
- Q5 (a) (2026-11-30, yes): no Avenging Wrath for the main tank; while Vesperon lives his last
  defensive waits for the first Torment wave; a paladin skips the Gift. Built r7.
- Q6 (a) (2026-11-30, yes): the portal squad's healers are the lowest-guid ones without the beacon duty;
  the beacon paladin goes only when too few others are left. Built r8.
- Q7 (2026-11-30, yes): the paladin main tank's own Lay on Hands stays barred while his last button waits.
- Q8 (2026-11-30): HoTs on the main tank before a right wave (built r10).
- Q10 (b) (2026-11-30, "for now"): 10n keeps both realms, with r11's one healer in and two out; (a) (ignore
  Shadron's portal) and (c) (drakes first) come back only if (b) does not kill, after a fair try; (a) is asked again as Q15.
- r11's 10n job changes (2026-11-30, yes): one healer in, the lone off-tank's taunts on adds off healers.
- Q11 (a) (2026-11-30, yes): Vesperon's acolyte first when both are fresh. Built r13.
- Q12 (a) (2026-11-30, yes): the mage stays out on every trip and kills blazes and whelps, then the drake. Built r13.
- 2026-11-30: once the drakes are dead melee stay on Sartharion and ranged deal with the blazes, at 25 and 10. Built r14.
- Q13 (a) (2026-11-30, yes): the off-tank holds Shadron near Tenebron's spot (3266, 556), and the first portal is entered only once a
  Tenebron at 15% or less dies. Built r15.
- Q14 (a) (2026-11-30, yes): ranged also hit him under 10%; to be built after window 104 runs r14.
- r12's 10n choices (2026-11-30, yes): tank buttons under both auras and no hold under 25%, realm retreat under 30% and entry
  at 60%, Fire Resistance Aura, realm focus by lowest health, burst on Tenebron.

**Open questions:** Q15 (round 15; it is Q10 (a) with numbers). Q9 (leave 3 s later for a right wave) is withdrawn.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A; `.wavehot` the same per healer. The
main tank drops his target while Gift of Twilight is up (Sartharion immune); he keeps the aggro. The banner
lists `sartharion.brake` as absent on a pull where no damage dealer neared his threat, `.beacon` in a raid
with no holy paladin (10n C), `.platformdealer` at 25. After the main tank's death the stripped squad steps in and out of an empty realm
several times a second until the evade ends. His Berserk at 30% shows in no hit of his. `--drakes` counts a dead Tenebron's stale last row as loose. A window's second pull of a
pool starts with Heroism and long cooldowns spent. A late entry at Shadron's second acolyte (2:18-2:23) mostly waits out the 2:25 wave.

## Round 15 (window 102, build 75756280d, 10n, judges r13; builds Q13 (a))

Read: window 102 jobs 1 and 2 (76 pulls, all traces), window 100's 73 as the baseline; the reader with the new `--mtbreath`,
`--landings`, `--whelps`, scratch scans.

**r13 verdict: the wave stand works, the mage out gained and lost.** w100 in brackets:

| | pulls, kills | first death | end | Tenebron dead | Shadron 2:43 | melee out of reach / under a wave | mage dead by 2:10 |
|---|---|---|---|---|---|---|---|
| A | 27, 3 | 3:31 (3:05) | 4:42 (4:12) | 1:34 (1:53) | 48% (61) | 31 / 41% (39 / 62) | 5 (2) |
| B | 24, 0 | 1:42 (3:03) | 3:32 (3:45) | 1:32 (1:55) | 56% (68) | 26 / 36% (36 / 53) | 9 (3) |
| C | 25, 0 | 1:39 (3:11) | 3:28 (3:48) | 1:27 (1:54) | 54% (66) | 26 / 38% (37 / 55) | 16 (1) |

- **Met:** melee under a wave 39% (below 40), in all 29% (below 32); Tenebron dead at the first acolyte 42 of 76 (a third); the mage never entered,
  adds 68% of his time with an acolyte up; died shifted 0.2 a pull (0.7).
- **Half:** off-tank or healer dead 1:25-1:52 7 of 76, A 0, B 1, C 6 (13 of 73; under 8%); an add on a healer 15% (19%; under 12); Vesperon's acolyte first
  in 2 of 6 fresh pairs, so Q11 neither helps nor hurts. The drakes lose 22.5k a second with the squad out (24k): four damage dealers now pace the trips, 24 s (21).
- **Harm:** whelps killed someone before 2:10 in 30 of 76 pulls (8 of 73), the mage in 23. Not backed out: the cause is below, and the mage alive is
  worth 13 points of Shadron at 2:43 (47% against 60%).

**What the kills had.** os13, os19, os7 (A): Tenebron dead 1:28-1:40, Shadron 4:24-5:10, whelps on the off-tank (76 / 61 / 21%) or ghouls, the mage alive, one death in all, at 5:44. Their Divine
Protection ran at 3:40 in two (spent at 1:39 under 25%, so ready for the second overlap), the third's at 2:42 and 4:55. Mana was no
limit. The 24 A wipes had the same Tenebron and realm share (65-70%) and fell to a breath (11), the off-tank (7) or healers (5). **B**: its warrior has
no Ardent Defender; Last Stand went at the first Gift wave (1:35) in 24 of 24 pulls, so 8 of 9 unbuttoned breaths under both auras killed him; he died at 2:45-3:15 in ten
pulls, at 3:41-3:51 in eight. **C**: no beacon, no Fire Resistance Aura, a bear that cannot reach the whelps: 16 mages dead by 2:10, a healer or the off-tank in 6 by 1:52.

**Built, only in a raid with one off-tank** (25n unchanged):

1. **Q13 (a).** Shadron's spot is (3266, 556). *Loose 2-4 s:* from 42 yd he would reach a caster first, and his hit is 9-18k (4 dead in w102), so for his
   landing the off-tank stands at (3259, 551.5), 34 yd from it, inside the 36 a taunt reaches (combat reaches count; the code tested 30 centre to centre), and goes back once he has him. *The wait:* at 15% or less, for
   up to 15 s (12 s at 20k a second; one breath under Gift, 3%), never once someone is shifted. The mage helps. `sartharion.tenebronwait`.
2. **Flame Breath on the main tank** (failure 1, 32 of 73). (a) No button for Gift alone while Vesperon lives: 3% against 56%. (b) A button goes up in the last 1.7 s of the
   breath's cast: pressed as the window opened, 5 s early, a 12 s one covered one breath in 49 of 82 under Torment (A, B); timed it covers two.
   (c) From 1:00 until Shadron dies a paladin main tank runs Fire Resistance Aura whenever no other paladin's reaches him: A resisted 0% in right waves (79% of those breaths without
   it), C 13% all fight, 20.6% with it; 10 of their 33 killing breaths would have left him alive.
3. **Whelps** (failure 4, bug). In 1:15-1:55 the mage cast Blizzard and Flamestrike 489 times in 645, on six 91k whelps at the raid line: all six turned on him
   once the death knight's ghouls left with him at 1:33 (`615_53` 1:31, dead 1:34). Ranged hold area damage within 12 yd of a whelp on no tank while Tenebron
   lives (his 8k a second goes into Tenebron instead) or an acolyte is up; single target as Q12 says. The lone off-tank's add taunt takes them off the mage after healers.

Shared code: none. Reader: three sections, test `LoneOffTank`.

**Q15 (plan): at 10, should the squad stop entering the realm for Shadron's acolyte?** Shadron doubles every Flame Breath on the main tank until he dies; after his death one of 129
killed a tank (at 34% health). From 2:20 to his death the squad is in the realm 70% of the time, so he lives to 4:24 at best, and 32 of 73 wipes are a breath in that time. (a) Never
enter for his acolyte; the squad enters only for Vesperon's. At the 17k a second he loses with the squad out he dies about 2:50, as the first Torment comes, and Gift ends with him. Cost: Gift is up from 1:33 to 2:50, seven breaths at 24k before
resist (19k through; 3% each kill him). Only Sartharion, whom nobody hits then, is immune. (b) As now: both. (c) Enter for his first acolyte only: Shadron about 3:10-3:40. Recommended: (a). It is Q10 (a), which you kept for
the case (b) does not kill; (b) has killed 3 of 76, all in A.

**Next window should show** (60 pulls): Tenebron dead by 1:25 (1:30), at the first acolyte in 60% of pulls, no one hit by Shadron in his first 10 s in 90% (`--landings`: held at once or within 1 s); the mage dead by 2:10 in under 8 pulls
(30), whelp deaths before 2:10 under 10 pulls; breaths under both auras under a button 70% (44%), two breaths a button (`--mtbreath`); Fire Resistance Aura on 95% of A's and C's breaths from 1:00 to his death; main tank dead 2:45-3:15 in B under 4 of 24 (10); first
death after 3:00 in B and C. Kills: A above 3, B and C some. Watch: healers dead to whelps, Shadow Breath on the raid line's east end at 1:16-1:20, adds on healers (the off-tank is 30 yd off), first Gift wave deaths in B.

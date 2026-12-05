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
`--flamebreath`, `--loose`, `--mtbreath`, `--acolytes`, `--landings`, `--whelps`, `--deaths`), tests in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics
and decisions: `docs/raids/obsidian-sanctum/sartharion.md`. Older rounds: `history/sartharion.md`.

## State

Done rule (the user): 25n met in window 96 and again in window 104 (r14); the 10-man check is 8 of 10 clean kills per roster design at
10n. A kill counts only with three drake landings in `--offtank` (a `Tenebron`, `Shadron` and `Vesperon`
spot anchor each; `landing` is only inbound). **The 25-man play must not change** but for what the user orders (r14): gate a
10-man change on `LoneOffTankRaid` (no second off-tank at the pull), as all of r12, r13, r15 and r16 is.

**Fight model, both sizes.** Drag settles by 0:10. Flame Breath every 10 s from 0:08. Waves at 20 s, then
every 25 s, side random. Tenebron lands 0:31-0:40, Shadron 1:13-1:18, Vesperon 2:11-2:15. Eggs hatch 42 s after he
lands (1:14-1:18) into six whelps, again a minute later if Tenebron lives; dead before that he hatches none. Acolytes: Shadron's (Gift
of Twilight: Sartharion immune, +50% fire) 1:29-1:33, Vesperon's (Twilight Torment: +75% fire and shadow taken,
1712 per damaging hit) 2:43-2:47, each again 32 s after it dies. An acolyte runs to the squad and fights within
10 yd of the portal; it outlives its drake.

**At 25 (met).** Tenebron dead 1:22, Shadron 2:15, Vesperon 3:08, Sartharion 5:03 / 4:52 / 4:59 (A / B / C, w104). An acolyte dies
in 7-10 s, two realm trips a pull, 6% of the fight, three healers out. From 3:08 he is at 70% and the fight is only him, waves and Lava
Blazes: 108-117 s since r14 (238-306), 16-17 s of it under 10% (114-169), one late wipe in 60.

**At 10 (w102, 76 pulls, r13).** Health: each drake 1.59M (25: 3.63M), Sartharion 4.08M (12.5M), acolyte 272k
(453k), whelp 91k, Lava Blaze 36k; tanks and main tank ~30k, damage dealers ~22k. Tenebron 24% at 1:12, dead 1:30 (w100 1:54), dead at Shadron's
first acolyte in 42 pulls. Shadron 62% at 2:20, 52% at 2:45; the squad out, he loses 17k a second with the mage alive, 12.5k with it dead. A trip 24 s
(four damage dealers), acolytes live 19 / 24 / 25 s: from 2:20 to his death (4:24, 4:27, 5:10 in the kills) the squad is in the realm 70% of the time. Melee
out of reach 29% (37%), under a wave 39% (56%). Healers' mana, kills: 62% at 2:00, 48% at 4:00, 29% at 5:00, 28% at 6:00, 55% at 8:00. After Shadron the
kills met nothing that kills the main tank (a breath 8k, 13k under Torment) and took 6:00 more for Vesperon and Sartharion (before r14).

**Flame Breath on the main tank, Shadron up** (w100 + w102, before resist and absorb / through / killed him unbuttoned): neither aura 16k / 10k / 1%;
Gift 24k / 19k / 3% (642); Torment 28k / 21k / 11% (263); both 42k / 27k / 56% (55). Under a button 1% (262). One every 10.2 s.

**Shadron's later acolytes** (w102 + w100, 149 pulls): his first dies at 1:42-2:24 (median 1:51), never still alive at
Vesperon's first (2:42-2:45), with him at 90%. The second came at 2:16-2:35 and kept the squad in until Vesperon's; with the squad out the drakes lose
19.9 / 18.4 / 19.1k a second (A / B / C, mage alive; 14.6-16.9k dead), in 3-4k. (b), both realms, killed 3 of 76, all A. r16 (Q15 c) keeps the squad out: on
each pull's own rates he is at 22 / 32 / 19% at 2:45 (48 / 56 / 52%) and dead at about 3:00-3:45. **Its price**: Gift stays up under a whole Torment,
21-23 s and two breaths (w102 8 / 5 / 2 s a pull, 0.6 breaths), resting on r15's timed button, which covers two.

**Composition status.** 25n: window 104 (da72b9f32, r14) A 20 of 20 clean, B 18, C 20 (16 needed), all 58 kills with three
landings; window 96 (r10) A 20, B 17, C 18. 10n clean: window 97 (a0e2d1def, r10) 0 of 24 / 25 / 24; window 98 (b59b5c059,
r11) 0 of 25 / 24 / 26; window 100 (6b58fc1e0, r12) 0 of 24 / 26 / 23; window 102 (75756280d, r13) 3 of 27 / 0 of 24 / 0 of 25; r15 and r16 not pulled.

**Open failures at 10, ranked (w102, 73 wipes by the first main tank, off-tank or healer dead):**

1. Flame Breath on the main tank 32 (A 11, B 12, C 9), 2:40-4:42: r15 buttons and aura; Shadron's slow death behind it, r16.
2. The off-tank 18 (A 7, B 5, C 6), under two drakes, Torment and 4-6 Lava Blazes at 2:52-3:06 and 3:46-4:58. The mage alive
   kills the blazes; his buttons go at 40 / 60% as they come up.
3. Healers 21 (A 5, B 6, C 10): Lava Strike 7 (2.2 hit per strike, up to 17k in 5 s under Torment), whelps 6, blazes 3, 1:21-1:48 and 2:56-3:51.
4. The mage dead to whelps at 1:33-2:02 in 23 pulls (A 3, B 9, C 11), no wipe by itself, but no kill and no dead Shadron in the 30 pulls it
   was dead by 2:10: r15.
5. C's hunter takes Sartharion at 0:08-0:10 for 1-2 s, just after the drag (4 of 25 pulls, w100 3 of 23; A 1 of 51, B none): he settles at (3224, 500)
   instead of (3227, 504), facing 190-200 degrees, and breaths hit the melee on a drake (ends 1:39, 2:05, 2:09, 3:13). The brake catches it late.
6. Melee to Tenebron before 1:00: 5.

**Open failures at 25 (w104, 60 pulls):** 2 wipes, both B's warrior main tank to Sartharion's melee in a right wave with no button (os11 2:35, os2
1:19 and 3:47, the late one); someone dead to Vesperon's landing (2:11-2:18) in 18 pulls, to Tenebron before 1:00 in 12.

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
- r14: from the last drake's death melee stay on him, ranged take blazes in reach, melee's waves there; confirmed (window 104).
- r15 (10): Q13 (a), main tank buttons timed to the breath and none for Gift alone, paladin main tank's Fire Resistance Aura, ranged area
  damage held near a loose whelp, add taunts off the mage; not pulled yet.
- r16 (10): Q15 (c), the squad enters for Shadron's first acolyte only (`sartharion.shadrontrip`), Vesperon's alone is killed after it; not pulled yet.

**Tried and rejected:**

- r3 split buttons (a button at each split while Shadron or Vesperon live): they went at
  0:20-1:10, where he takes the least, leaving none for the Gift and Torment waves. Replaced r5.
- r12 healers' externals on the main tank under both auras: Pain Suppression is in the realm, Hand of Sacrifice (30 yd)
  out of his reach; only C's Guardian Spirit would count.
- r14 dodging a right wave 3 s later: a Tail Lash stun in that window costs all melee the dodge. Lowest-health blaze first for ranged: ten on
  one is one volley.
- r13 melee's return to the platform (they walk to the raid line): 18 times in 73 pulls on a drake, the rest at 0:08.
- r16 the squad finishing a Shadron at 15% before it enters for Vesperon's acolyte (about 20 of 60 pulls would meet it): both auras 13 s instead of 22,
  then 24 s of Torment alone; the main tank's risk is about the same. The mage on adds under a later Gift: with the squad out the off-tank takes 0.1k
  a second from blazes (1.7 up either way), and he is 3-4k a second on Shadron.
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
- Q10 (b) (2026-11-30, "for now"): 10n keeps both realms, with r11's one healer in and two out; it
  killed 3 of 76, replaced by Q15 (c).
- r11's 10n job changes (2026-11-30, yes): one healer in, the lone off-tank's taunts on adds off healers.
- Q11 (a) (2026-11-30, yes): Vesperon's acolyte first when both are fresh. Built r13.
- Q12 (a) (2026-11-30, yes): the mage stays out on every trip and kills blazes and whelps, then the drake. Built r13.
- 2026-11-30: once the drakes are dead melee stay on Sartharion and ranged deal with the blazes, at 25 and 10. Built r14.
- Q13 (a) (2026-11-30, yes): the off-tank holds Shadron near Tenebron's spot (3266, 556), and the first portal is entered only once a
  Tenebron at 15% or less dies. Built r15.
- Q14 (a) (2026-11-30, yes unless that stretch is under 30 s): ranged also hit him under 10%. Not built: it is 17 / 16 / 17 s (w104, 10-27 in 58 kills).
- Q15 (c) (2026-11-30, "Try c)"): 10n enters for Shadron's first acolyte only, and for every one of Vesperon's. Built r16.
- r12's 10n choices (2026-11-30, yes): tank buttons under both auras and no hold under 25%, realm retreat under 30% and entry
  at 60%, Fire Resistance Aura, realm focus by lowest health, burst on Tenebron.

**Open questions:** none. Q9 (leave 3 s later for a right wave) is withdrawn.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A; `.wavehot` the same per healer. The
main tank drops his target while Gift of Twilight is up (Sartharion immune); he keeps the aggro. The banner
lists `sartharion.brake` as absent on a pull where no damage dealer neared his threat, `.beacon` in a raid
with no holy paladin (10n C), `.platformdealer` at 25. An acolyte is in a snapshot only while a bot is shifted: Gift is `sartharion.gift`. After the main tank's death the stripped squad steps in and out of an empty realm
several times a second until the evade ends. His Berserk at 30% shows in no hit of his. `--drakes` counts a dead Tenebron's stale last row as loose. A window's second pull of a
pool starts with Heroism and long cooldowns spent. A late entry at Shadron's second acolyte (2:18-2:23) mostly waits out the 2:25 wave.

## Round 16 (window 104, build da72b9f32, 25n, judges r14; window 102 for Q15 (c), 10n)

Read: window 104 jobs 2 and 4 (60 pulls, all traces, `--stretch` over all); window 102's 76 and window 100's 73 traces for the acolytes (new
`--acolytes`, scratch scans). r15 is not pulled and not touched.

**r14 verdict at 25n: every expectation met, confirmed; nothing to back out.** (w96 in brackets)

| | clean of 20 | last drake to kill | model | under 10% | melee on him over / under 10% | on him and in reach: else / right wave's 15 s / all | kill |
|---|---|---|---|---|---|---|---|
| A | 20 (19 asked) | 117 s (267) | 145 | 17 s (130) | 99 / 100% (50 / 4) | 92 / 37 / 78% (14) | 5:03 (7:28) |
| B | 18 (17) | 108 s (238) | 139 | 16 s (114) | 100 / 100% (55 / 4) | 94 / 37 / 76% (17) | 4:52 (7:09) |
| C | 20 (18) | 112 s (306) | 140 | 17 s (169) | 99 / 100% (52 / 2) | 94 / 40 / 76% (13) | 4:59 (8:35) |

Tsunami ticks on melee 0 (4.0 / 1.2 / 13.3 a pull; under 2 asked), Flame Breath and Cleave on melee 0, Tail Lash 3.3 / 2.3 / 2.8 a pull, threat brake 0.0%,
blazes 6-7 up under 10% (27 at most once), Lava Strike 10-12k a second there, nobody dead after the last drake in a kill. Late wipes 1 of 60 (1 asked): B os2, its
warrior main tank dead in a right wave at 1:19 and, revived, at 3:47, no button, no healer in range; the other wipe, B os11, is the same at 2:35, before
the last drake. Both are the known split (`--wavecover`), not r14's. He loses 76-80k a second over 10% and 71-74k under it (54-60k and 7-11k).

**Q14: not built.** The user wants ranged on him under 10% unless that takes less than 30 s: it takes 17 / 16 / 17 s (A / B / C), 10-27 s in the 58 kills, none at 30.

**Built, Q15 (c), only in a raid with one off-tank** (25n: the new notes are read by nothing there):

1. **When the first acolyte is over**: when Gift first falls off Sartharion after it went up, seen by any bot on the platform (its death or Shadron's).
   In 149 pulls of two builds it died 1:42-2:24 and was never alive at Vesperon's first (2:42-2:45). If it were, the squad is in for both and the one nearest
   death goes first, as r12 and r13 have it; once it dies only Vesperon's counts. Shadron dead: his acolyte was already worth no trip.
2. **After it**: no bot enters for Gift alone (`sartharion.realm` says `ignored`); in the realm for Vesperon's the squad kills only that and
   walks out (81 exits with an acolyte still up in w102: 0.8 s median, 4.1 s at p90, nobody died; a live Shadron's acolyte hits for 0.1k a second there).
3. **Who does what under a later Gift**: the four damage dealers and the squad's healer stay out, so three healers and five damage dealers;
   all five hit Tenebron if he still lives, then Shadron. **The mage too**: he takes adds only while an acolyte the squad enters for is up.
   With the squad out the off-tank takes 0.1k a second from blazes of 1.8k, 1.7 up whether the mage is on them or not; Shadron loses 19.2k a second
   with him, 17.7k with him on adds a third of the time.
4. Kept as they were: one healer in and two out, entry at 60% (healers 30%), retreat under 30%, the Tenebron wait, the last healer, Fire Resistance Aura,
   every button rule, ranged's hold near a loose whelp (it still runs under any acolyte).

Entries for Vesperon's first from the platform: he opens at 2:42-2:45, the wave comes at 2:50, so 5-8 s; melee need 2.1-2.9 s from Shadron's spot, no left wave
in the way (one 0-2 s after the portal costs 9-11 s, as at Shadron's second in w102).

**What the numbers say about the price.** The user expects the stretch with both auras to shrink. Per pull it grows: the squad used to end Gift by killing the second acolyte
by 2:44, so both were up 8 / 5 / 2 s (0.6 breaths a pull, 16 of 48 killed him); now Gift is up until Shadron dies, so the whole first Torment,
21-23 s, is both: two breaths, one button. What shrinks is the time Shadron lives, 4:24-5:10 in the kills, to about 3:00-3:45. If the next window
shows main tank deaths at 2:45-3:08, (a) of Q15 (never in) has no such stretch.

Shared code: none. Reader: `--acolytes`, `sartharion.gift` for every Gift reading (`--mtbreath`, `--pace`), test `ShadronsLaterAcolytes`.

**Next window should show, 10n** (60 pulls; r15's expectations stand, `--acolytes`): no squad bot inside for a later acolyte alone (174 / 106 / 111 bot-seconds a
pull); Shadron at Vesperon's first acolyte A 25%, B 35%, C 25% or less (48 / 56 / 52); the drakes lose 17k a second or more under a later Gift with
the squad out; Shadron dead before 3:45 in 50% of A, 30% of B and C (0 of 76), the raid in the realm under 40% of 2:20 to his death (70%); both auras about 22 s a pull, 70% of
those breaths under a button, under 10% killing him (33%); main tank dead to a breath 2:40-4:42 under 15 of 60 (32 of 76). Kills: A 6 of 20, B and C 2 each.
Watch: main tank 2:45-3:08, off-tank under two drakes 2:45-3:30 (more blazes?), squad's late entries for Vesperon's, exits with Shadron's acolyte up.
**25n** (Q14): no change to judge, no window needed for r16.

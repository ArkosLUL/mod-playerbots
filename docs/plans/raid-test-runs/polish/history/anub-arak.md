# Anub'arak polish history (25-man heroic)

Rounds moved out of `../anub-arak.md`, oldest first.

## Round 1 (build f863bb8b6)

**Data.** Window report `check42-anub-arak.md` (job 1), its 15-row pull table.
Valid: toc2 `649_2_…1795595889`, `…1795596327`; toc5 `649_5_…1795595892`,
`…1795596073`; toc6 `649_6_…1795595893`, `649_7_…1795596939`; toc1
`649_1_…1795595889`, `649_8_…1795596970`; toc4 `649_4_…1795595891`,
`…1795596260`; toc3 `649_3_…1795595891`, `649_9_…1795597051`. Voided (engaged
before the start step): `649_6_…1795596344`, `649_1_…1795596367`,
`649_3_…1795596329`. Kill references CT and CU. Sections read: `--phases`,
`--burrowers`, `--tanks`, `--healers`, `--dps`.

**Deaths.** Burrower melee 420 of 487 in 15 pulls, then Anub'arak melee 21,
Penetrating Cold 18. First side tank death per valid pull:

| Pull | Wipe | First side tank death |
|---|---|---|
| toc2 …5889 | P3 6:29, 27.2% | Tocyab (bear) 1:06, wave 2 |
| toc2 …6327 | P2 1:42, 72.1% | Tocyab 1:03, wave 2 (three on him, two from wave 1) |
| toc5 …5892 | P2 2:15, 72.1% | Tocvaz (paladin) 1:05, wave 2 (Righteous Defense off a healer at 22% gave him four) |
| toc5 …6073 | P3 9:16, 15.6% | Tocvab 8:32, wave 8 |
| toc6 …5893 | P3 6:54, 22.1% | Tocwaz (DK) 5:46, wave 6 |
| toc6 …6939 | P3 7:11, 21.2% | Tocwaz 3:31, wave 4 |
| toc1 …5889 | P1d 7:19, 35.5% | Tocxam (DK) 3:28, wave 4 |
| toc1 …6970 | P2c 7:01, 31.4% | Tocxaz (warrior) 1:07, wave 2 |
| toc4 …5891 | P1c 5:23, 57.7% | Tocuaz (warrior) 1:09, wave 2 |
| toc4 …6260 | P3 8:32, 29.9% | Tocuaz 6:04, wave 6 |
| toc3 …5891 | P3 6:44, 22.5% | Toczab (bear) 5:15, wave 5 |
| toc3 …7051 | P3 7:06, 10.6% | Toczaz (DK) 6:07, wave 6 |

**Failure picked: side tanks die on a phase 1's second wave with every long
defensive cooling.**

- `AnubarakSideTankNeedsDefensive` (`ToCHelpers_Anubarak.cpp:5564`) fires at 5
  Expose Weakness stacks whatever the tank's health, and `NextTankDefensive`
  (`RaidTankDefensive.cpp:59`, weakest first) hands warriors Last Stand then
  Shield Wall, paladins Divine Protection, bears Barkskin then Frenzied
  Regeneration and Survival Instincts, DKs Vampiric Blood then Icebound
  Fortitude. The keep (`AnubarakSideTankDefensiveKept`, `:5572`) held the 120 s+
  ones only from his 50%.
- So each phase 1's first wave took them: 67 of 85 long casts outside phase 3
  went at 50%+ health (`--tanks`), for example toc4 …5891 Tocuaz Last Stand
  0:21.2 at 74% and Shield Wall 0:38.3 at 93%, toc1 …6970 Tocxaz 83% and 74%,
  toc5 …5892 Tocvaz Divine Protection 0:21.1 at 86%.
- Every first side tank death came with each of its long defensives cast 21-147
  s before (`--tanks` death rows, within the 120-300 s cooldowns): Tocuaz 1:09.6
  under two burrowers, 100% to 3% in 15 s, Shield Wall 31 s and Last Stand 48 s
  before.
- Healing is not the gap: in phase 1 the side tanks of four test pulls received
  219-420k heals, CT's 257k and 420k, CU's 133k and 224k.

**Classification: bug.** The defensive is meant to carry the side tank through
the waves; spent at full health on the wave that didn't need it, it is gone for
the one that kills.

**Fix.** `AnubarakSideTankDefensiveKept` keeps a 120 s+ pick while the tank is
at 50%+ on heroic from the pull to `Swarm`, not only from his 50%
(`ANUBARAK_SIDE_DEFENSIVE_KEEP_PCT` removed). Barkskin and Vampiric Blood still
go at 5 stacks; normal is unchanged. Reader: `--tanks` lists the long defensives
a side tank cast outside phase 3 at 50%+ health and, per side tank death, its
last cast of each.

**Next window should show.** `--tanks` long defensives at 50%+ outside phase 3:
0 of N on every pull (`anub.defensive kept` rows instead), and fewer first side
tank deaths on waves 2 and 4, each with a long defensive cast under 50% in that
wave. Judge per composition; A's warriors and B's paladin, whose only long
buttons these are, should gain most.

**Previous fix.** None (first round).

## Round 2 (build 37cc72a94, window 46)

**Data.** `window46-anub-arak.md` (job 2: r1 plus the ritual walk fix
21376d9f9), 12 valid pulls, first then second per pool: toc1
`649_7_…1795603120`, `…1795603732`; toc4 `649_10_…1795603232`, `…1795603841`;
toc2 `649_8_…1795603140`, `…1795603740`; toc5 `649_11_…1795603242`,
`…1795603659`; toc3 `649_9_…1795603202`, `…1795603473`; toc6
`649_12_…1795603253`, `…1795603727`. Kill references CT, CU. Sections:
`--tanks`, `--phases`, `--burrowers`, `--dps`, `--healers`, `--pull`; scratch
reads of death auras, mana, cooldown reuse, heal split.

**Deaths.** Burrower melee 337 of 388, Anub'arak melee 18, Penetrating Cold 12.
First side tank death per pull:

| Pull | Wipe | First side tank death |
|---|---|---|
| toc1 …3120 | P3 9:12, 9.2% | Tocxaz (warrior) 5:52, wave 6 |
| toc1 …3732 | P2b 4:04, 63.6% | Tocxaz 0:26, wave 1 |
| toc4 …3232 | P3 9:22, 11.1% | Tocuaz (warrior) 6:01, wave 6 |
| toc4 …3841 | P3 8:21, 30.0% | Tocuaz 1:18, wave 2 |
| toc2 …3140 | P3 8:56, 9.6% | Tocyab (bear) 8:09, wave 8 |
| toc2 …3740 | P2b 4:32, 48.2% | Tocyab 3:02, wave 3 |
| toc5 …3242 | P1c 6:10, 47.1% | Tocvab (bear) 1:07, wave 2 (battle res, lived to 5:14) |
| toc5 …3659 | P2b 4:01, 51.7% | Tocvab 2:54, wave 3 |
| toc3 …3202 | P1b 3:43, 62.6% | Toczab (bear) 2:45, wave 3 |
| toc3 …3473 | P1c 6:08, 30.6% | Toczab 5:07, wave 5 |
| toc6 …3253 | P3 7:01, 20.6% | Tocwab (bear) 5:54, wave 6 |
| toc6 …3727 | P2b 4:32, 55.6% | Tocwaz (DK) 2:48, wave 3 |

**Re-pull.** Second pulls ran 4:01-8:21 against 3:43-9:22. Death auras: same
raid buffs and Well Fed on all 25 per pull. Cooldowns reset (toc1 Tocxaz Shield
Wall at 7:44 and again 2:55 later at 0:27). Healer mana at the engage: toc1
100/85/85/85, toc3 100/80/81/88, toc4 96/86/82/82, toc5 90/81/84/73, toc6
100/90/97/85, toc2 100/100/100/93; at 2:30-2:50 mean 58-80% in both pulls, no
consistent gap. Engage positions match (`--pull`). Answer: a DC refresh matter
(mana), not the cause; the short second pulls are the side tank failure on wave
3, which toc3's first pull shows too.

**Failure picked: side tanks die at 9 stacks with no long defensive ready.**

- No keep at a death: the last `anub.defensive` before each of 36 side tank
  deaths outside phase 3 is a cast or `covered`, never `kept`; their highest
  health in the 6 s before was 80-100% (one 79.6%). By cast times and death
  auras a long defensive was ready at 3 of them, each blocked by a running one:
  toc1 …3732 Tocxaz 0:26 (Last Stand up, Shield Wall ready), toc3 …3473 Toczab
  5:07 (Barkskin, Frenzied Regeneration), Toczaz 5:09 (Vampiric Blood, Icebound
  Fortitude).
- One tick kills: toc5 …3242 Tocvab 1:07.5 at 55% took 23.3k and 24.8k at
  1:07.827 (postmortem death 0).
- Per hit at 9 stacks test equals CT/CU per class (paladin 9.0-13.3k vs Bulwark
  9.6-12.5k, DK 12.6-15.2k vs Felesta 13.8-15.5k); landed burrower hits a second
  of contact 0.34-0.69 vs 0.29-0.37; side tank burrower damage in phase 1
  6.9-11.6k/s vs 4.5-6.2k/s (CT 1.48M on both side tanks to 5:43, toc1 …3120
  2.5M to 5:52).
- Healing: in the 12 s before each first side tank death the dying tank got
  about a third of the four healers' output, the rest the main tank, the other
  side tank and DPS (toc3 …3202 Toczaf 0 on Toczab, 54k on DPS). Over phase 1
  the side tanks already get 38-59% of it (median 45%) against CT/CU's 39%.
- Rotations match the kills (casts a minute: Felesta Rune Strike 8.8-9.7, Blood
  Boil 5.5-5.9; test DKs 7.3-11.5, 4.8-8.1; Bulwark and test paladins Holy
  Shield 4.8-5.8); burrower lives 30-46 s against 32-43 s.
- Review, scratch reads over the same contact and landed hits as `--tanks`:
  - Gaps between one burrower's consecutive landed hits on a side tank: the
    commonest is 1.2 s in 13 of 14 pulls, 1.3 s in CU, so swings come as fast; one-swing
    gaps over one- to three-swing gaps (0.95-1.5, 2.15-2.75, 3.35-4.0 s) 0.40-0.84
    (median 0.71) against CT/CU 0.51-0.66.
  - Split by the burrower inside or outside the tank's front 180° at the
    snapshot (no dodge, parry or block from behind): front 0.18-0.57 landed a
    second of contact (median 0.33), back 0.53-0.91, back share 15-86% (median
    28%); CT/CU front 0.19-0.28, back 0.53-0.70, back share 13-34%.

**Classification: plan change** (Q1). Nothing the strategy intends fails: the
keep holds, defensives go under 50%, rotations match.

**Change.** Reader only. `--tanks`: a defensive's health is now after the last
logged hit or heal when that is newer than the snapshot (the snapshot overstated
it by up to 30 points: Tocxaz Last Stand 0:20.0 read 55%, was 38%); burrower
contact seconds and landed hits a second per side tank before phase 3; each tank
death's last `anub.defensive` and highest health in the 6 s before. `--pull`:
healer mana at the engage. Tests added.

**Next window should show.** Same code, so the same failure. With Q1 answered (a
fifth healer): side tank burrower damage healed per second up, the first side
tank death later than wave 3 in most pulls, and phase 1 loss per phase still
near 20%.

**Previous fix (r1) verdict.** Works as built: long defensives at 50%+ 4 of 79
(A 2, B 1, C 1). By composition the first side tank death came on a phase 1's
second wave in A 3 of 4 (r1 4 of 4), B 2 of 4 (r1 4 of 4), C 1 of 4 (r1 3 of 4);
on the first wave after a submerge in A 0, B 2, C 3 (r1: C 1). A gained (3 of 4
to phase 3), C lost (1 of 4); one build, so no call.

## Round 3 (build 37cc72a94, window 46, no new pulls)

**Data.** `window46-anub-arak.md` as r2 (12 valid pulls; r2 changed only the
reader). Kill references CT, CU, CV. New `--tanks` facing split over all 15;
scratch reads: walks behind by mover, hold walk start distance and hold kind,
burrower hit size per Expose Weakness stack, gaps between landed hits.

**Deaths.** As r2: burrower melee 337 of 388, Anub'arak melee 18, Penetrating
Cold 12; every wipe began with a side tank death (first ones r2's table).

**Avoidance comparison (Q1).** The trace carries no stats and reading gear needs
the database (Docker), so this compares what the stats do to burrower swings:

- Per swing standing with the burrower in front (gaps up to 6 s between one
  burrower's landed hits, 1.22 s a swing): test 0.55 (614 gaps), user 0.55
  (139). Paladins Tocvaz 0.54, Tocyaz 0.51 vs Bulwark 0.57; DKs Tocuam 0.56,
  Tocwaz 0.45, Tocxam 0.51, Toczaz 0.56 vs Felesta 0.50; bears 0.51-0.63,
  warriors 0.59-0.62 (no counterpart).
- Defense: burrowers are level 83, so a tank under 540 would take crits; no
  tank's hits, scaled by 1 + 0.25 a stack, cluster at twice its median (the
  few at 1.62-1.81 are on paladins, Bulwark too, and one bear). Median scaled hit: pool paladins 3.89k
  vs Bulwark 3.66k, DKs 4.22-5.03k vs Felesta 4.87k.
- So no gear gap for the roster.

**Failure picked: side tank burrower hits, Q1's facing part.**

| Contact (before phase 3) | Test (12) | User (CT, CU, CV) |
|---|---|---|
| seconds | 5036 | 1467 |
| walking / behind share | 36% / 29% | 30% / 21% |
| landed a second, all | 0.43 | 0.34 |
| standing front | 0.29 | 0.23 |
| walking behind | 0.61 | 0.51 |
| walking front | 0.34 | 0.36 |
| standing behind (seconds) | 66 | 12 |
| hits from beyond 6 yd (apart) | 232 | 49 |

Split rates count only hits with the burrower within 6 yd at the snapshot, as
the contact seconds do (review fix; counting the rest read walking behind 0.70
and 0.59, walking front 0.52 and 0.50).

- Behind while walking is 95% of behind time; its mover was `anubarak assist
  tank hold burrower` 91% (6 test pulls, 853 of 932 s) and 93% (user).
- By hold: walks to the rim (centre to rim, rim re-issues) carry 53% of it
  (test 696 of 1310 s, user 165 of 315), walks to the centre the rest.
- Cause: the hold walk `MoveTo` runs forward (`ToCActions_Anubarak.cpp` hold
  walk, `GetAnubarakSideTankHold`), so a walking unit faces its path and the
  burrowers trail at its back, where the core rolls no dodge, parry or block.
- Per-hit size and per-swing avoidance match, so the rest of the gap is time
  (walking 36% vs 30%) and swings a second in front (0.29 vs 0.24 landed).

**Change.** `AnubarakSideTankBacksUp`: with every burrower on the side tank on
Permafrost and more of those within 8 yd behind the walk than ahead
(`BackUpKeepsFront`, pure, native test), the hold walk goes backwards; the spike
check times it at `MOVE_RUN_BACK`. `anub.backup` `back`/`fore`/`none`/`frost`.
Reader `--tanks`: the facing split per side tank, landed a swing, `anub.backup`
rows; tests. Boss doc: the rule and r3's facts. No shared code.

**Expected size.** Backing up is 1.56 times slower (4.5 vs 7 yd/s, both under
the slow). Rim walks are ~14% of test contact at 0.61 a second (~23% of the
in-contact landed hits); backed up they take ~22%: at the walking-front 0.34 a
second that saves ~13% of a rim walk's hits, ~3% of all landed burrower hits
(~6% at the standing 0.29); at 0.39 a second it saves none. Too small to read off
one window's deaths, so judge it by the split.

**Next window should show.** `anub.backup back` rows on every bot side tank;
`--tanks` walking-behind seconds down (test 27% of contact) and walking-front
up; walking landed a second under 0.61; all landed a second under 0.43 per side
tank; first side tank death later than r2's table, per composition. If walking
hits a second sit near 0.39 and the total doesn't drop, backing up only trades
speed: ask the rim crawl question.

**Previous fix (r2) verdict.** r2 changed only the reader and no pulls ran
since, so r1's verdict stands (works).

## Round 4 (build 0200b8827, window 50, stuck)

**Data.** `window50-anub-arak.md`: 12 valid pulls on r3's build, first then
re-pull per pool: toc1 `649_19_…1795614139`, `…4604`; toc4 `649_22_…4270`,
`…4687`; toc2 `649_20_…4259`, `…4734`; toc5 `649_23_…4313`, `…4765`; toc3
`649_21_…4269`, `…4745`; toc6 `649_24_…4394`, `…4848`. Baselines window 46 (12,
`…179560xxxx`) and window 49 (6, `649_19-25_…17956114xx-19xx`, built 14:27
before r3). `--tanks` and `--phases` on all 30; scratch reads: facing split per
composition, behind time by mover and `anub.backup`, gait under each value,
burrower damage per class, first side tank death by class.

**Deaths.** Burrower melee 318 of 386.

| Pull | Wipe | Burrower / other deaths | First side tank death |
|---|---|---|---|
| toc1 …4139 | P3 24.0% | 31 / Anub 2 | Tocxaz (warrior) 5:56 P1c |
| toc1 …4604 | P3 27.1% | 28 / Anub 3, Cold, Slash | Tocxam (DK) 1:09 P1 |
| toc4 …4270 | P2c 48.6% | 30 / Impale 2 | Tocuaz (warrior) 3:29 P1b |
| toc4 …4687 | P1c 60.7% | 33 / - | Tocuaz 1:18 P1 |
| toc2 …4259 | P3 20.4% | 25 / Anub 2, Swarm, Cold, Shadow Strike | Tocyab (bear) 5:59 P3 |
| toc2 …4734 | P3 21.0% | 27 / Mandibles 2, Anub 2 | Tocyab 5:53 P3 |
| toc5 …4313 | P3 26.8% | 27 / Anub 3, Cold | Tocvab (bear) 3:41 P1b |
| toc5 …4765 | P1b 61.2% | 26 / Impale, Anub, Mandibles, Shadow Strike, Slash | Tocvaz (paladin) 2:42 P1b |
| toc3 …4269 | P3 10.1% | 21 / Anub 4, Cold 4, Swarm 2, Shadow Strike, Mandibles | Toczab (bear) 1:11 P1 |
| toc3 …4745 | P3 5.3% | 21 / Cold 6, Anub 5, Swarm | Toczab 1:13 P1 |
| toc6 …4394 | P3 24.1% | 26 / Anub 3, Mandibles 2, Cold, Slash | Tocwab (bear) 2:43 P1b |
| toc6 …4848 | P3 14.5% | 23 / Mandibles 4, Cold 4, Anub 2 | Tocwab 5:59 P1c |

**Stop rules.** Not polished (no kill). Stuck: failure 1 was picked r1, r2 and
r3 and is still first (above); r3 set r4 to report stuck unless the user waived
it, and the prompt restated only the 4-healer answer. No strategy change.

**Previous fix (r3) verdict: half works, no effect on hits or deaths.**

| Contact before phase 3 | A (w46 / w49 → w50) | B | C |
|---|---|---|---|
| walking behind share | 31 / 30% → 26% | 26 / 24% → 16% | 24 / 25% → 21% |
| walking front share | 8 / 7% → 18% | 12 / 8% → 15% | 6 / 8% → 18% |
| landed a second | 0.39 / 0.37 → 0.39 | 0.38 / 0.33 → 0.32 | 0.37 / 0.39 → 0.37 |
| walking behind, landed a second | 0.60 / 0.57 → 0.68 | 0.61 / 0.56 → 0.57 | 0.62 / 0.60 → 0.71 |

Against r3's list: `anub.backup back` on all 24 side tanks, yes; walking behind
27% → 21% of contact, walking front 6-12% → 15-18%, yes; walking landed 0.49 a
second (0.54, 0.52), but walking behind 0.65 (0.61); all landed 0.40 with hits
from beyond 6 yd (0.43), 11 of 24 side tanks at 0.43+; first side tank death
(median, r2's table) A 2:23 (3:35), B 4:47 (2:58), C 1:58 (3:58): one build,
noise.

Where behind time went (hold walk, last `anub.backup`, share of contact, landed
a second): `frost` 9.6% 0.64, `back` 6.5% 0.69, `fore` 2.6% 0.76; `reach melee`
1.6%. In front: `back` 10.5% 0.28 (93% backward gait), `frost` 2.3% 0.40,
`fore` 2.2% 0.31. Before r3 (18 pulls) hold walks were 24.6% behind at 0.61 and
5.9% front at 0.35. Under `back`, 315 of 825 s walking ran forward (97% forward
gait). Of 257 flips to `back`, 26 issued a hold walk within 0.3 s, 50 after
`wait` rejections 0.3-2.6 s later, 181 none before the next change; 161 of the
257 met a logged `wait` rejection first, the rest none logged (rejections are
throttled to one a second per action in the trace). Cause:
`MovementAction::MoveToImpl` drops the move at `IsWaitingForLastMove`
(MovementActions.cpp:1059, same priority; 2515 of the 2516 logged hold walk
rejections) or `IsDuplicateMove` (:1047, same destination; 1), neither
comparing `backwards`, so a flip with the forward walk running changes nothing
(ToCActions_Anubarak.cpp:435-440).

**Side tank class (new read).** 30 pulls, before phase 3 or the tank's death:

| Class | Tank-pulls | Landed a second | Burrower damage a contact second | First side tank death |
|---|---|---|---|---|
| bear | 20 | 0.43 | 6.1k | 17 of 20 (B 9, C 8) |
| warrior | 10 | 0.45 | 5.1k | 7 of A's 10 |
| blood DK | 20 | 0.40 | 4.5k | 3 of A's 10, 2 of C's 10 |
| prot paladin | 10 | 0.38 | 3.5k | 1 of B's 10 |
| Felesta, Bulwark (CT, CU, CV) | 3 each | 0.33, 0.34 | 3.7k, 3.0k | Felesta in CU, Bulwark in CV, both in phase 3 |

The 4 bear deaths in window 50 with `anub.defensive kept` (Toczab 1:13, Tocvab
3:41, Tocwab 2:43 and 2:57) had frenzied regeneration ready, Tocvab survival
instincts too, and 94-100% top health in the 6 s before.

**Change.** None to the strategy. Boss doc: r3's measured result and the class
read. This log.

**Questions** (State has them in full). Q2, a plan change: in heroic pick the
side tanks by class (prot paladin, blood DK, prot warrior, bear last), the one
left over on him; recommended yes among bots. Q3: waive the stuck rule to
re-issue the hold walk when the back-up decision flips; recommended only with
Q2.

**Next window should show.** Same code, same failure. If Q2 is built: the bear
(B, C) and the warrior (A) on him; side tank burrower damage a contact second
nearer 3.5-4.5k; first side tank death later than this table per composition.

## Round 5 (build 0200b8827, no new pulls, Q2 built)

**Data.** No pulls since r4: `window50-anub-arak.md` (12 valid pulls on r3's
build, read in r4). New read, his first melee targets: the pools' toc1
`649_19_…4139`, toc2 `649_20_…4259`, toc3 `649_21_…4269` opened on `aa` at
0.6-1.1 s and it kept him; CT opened on Felesta (2 hits), Ecoterrorist from
7.8 s, CU Felesta 5 hits, Ecoterrorist from 7.7 s. DC's scenario row
(`DcTestDungeonRegistry.cpp:475`, 3 tanks at 25 and 10) and its aggro start
(`DcTestRunRepull.cpp:504` `EngageWithTarget(tank)`, 0 threat, `tank` = the
flagged slot, `DcTestRunJob.cpp:1220`).

**Deaths.** As r4: burrower melee 318 of 386; the first death a side tank in 11
of 12 pulls.

**Stop rules.** Not polished (no kill). Stuck since r4 on failure 1; the user's
Q2 answer (yes) waives it for this build, Q3 (no) leaves the hold walk as is.

**Previous fix.** r4 changed nothing; r3's verdict stands (half works).

**Failure and cause.** Failure 1 through the roster: the jobs came from the flag
(`StableMainTankGuid`: the flag holder on him; `RankSideTanks`: the other tanks
by bots first, assistants, group order), so B and C held burrowers with the bear
(6.1k a contact second, first to die in 17 of its 20 pulls) and A with the
warrior (5.1k) while the paladin (3.5k) sat on him in A and C.

**Change (Q2, a plan change the user asked for).**

- `ToCHelpers_Anubarak.cpp` `AnubarakMainTank`: heroic, a flagged human tank
  keeps him; else the tank-strategy bots, alive and in the map, rank paladin, DK,
  warrior, druid, assistants first within a class, and the one ranked third
  takes him (second of two, the only one), latched in `state.mainTank` for the pull
  (`ClearPullLatches` clears it), so a side tank's death never moves him. Normal
  keeps the flag, else the first living tank.
- `RankSideTanks`: heroic ranks bots before humans as before, then tank-strategy
  before tank-by-spec (a cat with Thick Hide never outranks a real tank), class,
  assistants. Dropped the `walked` skip: a no-op, since the walked main is the
  first living tank and nothing before it passed the same filter.
  `GetAnubarakPrepullTanks` uses both, so the pre-pull stands match the pull.
- `ToCActions_Anubarak.cpp` main tank hold: also taunts him off a bot side tank
  (`anub.pickup taunt`). The aggro start opens him on `aa`, a side tank in every
  design now, and the hold only taunted off a non-tank while `anubarak taunt
  guard` blocks the class taunt with him on a tank.
- 10 man: the same order; two tanks give the better one the side, DC's three
  give two sides.
- Boss doc: the heroic pick, taunt guard, `pickup` row. No shared code.

Picks per design (25H; the 10H check the same): A on him `az` warrior,
burrowers `aa` paladin + `am` DK; B on him `ab` bear, burrowers `aa` warrior +
`az` paladin; C on him `ab` bear, burrowers `aa` paladin + `az` DK (the user's
setup). Class spells the flag aims (`... on main tank`: Beacon of Light, Sacred
Shield, Earth Shield, Power Word: Shield, Renew, Lifebloom, Fear Ward, Thorns)
now land on `aa`, a side tank; Misdirection and Tricks stay blocked all fight
(`anubarak redirect guard`).

**Next window should show.** `anub.side0`/`side1` the side tanks above, `--tanks`
naming the main tank above; `anub.pickup taunt` from him in the first seconds
and him off `aa` within about 2 s, not the user's 7.7 s. Side tank burrower
damage a contact second nearer 3.5-4.5k (B was bear + paladin, now warrior +
paladin; C bear + DK, now paladin + DK; A warrior + DK, now paladin + DK); first
side tank death later than r4's medians (A 2:23, B 4:47, C 1:58); burrower melee
under 318 of 386. Watch the bear on him in B and C (the user's kills had one)
and the warrior in A, and whether the paladin side tank holds where B's did (1
first death in 10). No change in what the hold walk does.

## Round 6 (build f306fd18b, window 52)

**Data.** `window52-anub-arak.md`: 12 pulls on toc1-toc6, 11 valid (toc3's
re-pull engaged before DC's start step). Read `--phases`, `--tanks`,
`--swarm`, `--healers`, `--threat`, `--pull`, `--burrowers` on all of them and
on CT and CU, plus scratch scans of taunts, snare-taunt casts, phase 3 tank
heals by healer, healer movement and max health from swarm ticks.

**Deaths.** 380 in 12 pulls: burrower melee 296, Anub'arak melee 42,
Penetrating Cold 15, Mandibles 8, Freezing Slash 6, Shadow Strike 6, Leeching
Swarm 5, Impale 2. First deaths: C toc3 bear 6:31 (P3 +45 s), toc6 bear 6:47
(+72 s), 6:20 (+31 s); A toc4 warrior 7:57 (+39 s, after 5 Mandibles deaths),
6:38 (+36 s, after a healer), toc1 DK side 5:45 (P1c); B toc2 paladin side 6:35
(+38 s), warrior side 6:28 (+36 s), toc5 paladin side 5:53 (P1c).

**Stop rules.** Not polished (no kill). Not stuck: phase 3 is a new failure.

**Previous fix (r5).** Works on its mechanic, per composition: C 3 of 3 pulls
reach phase 3 with no death (window 50: first side tank death median 1:58); A 3
of 4 with at most one (toc1's re-pull collapsed in P1b; median was 2:23); B 3
of 4 (toc5's re-pull lost its warrior side tank to him at 0:19, below; median
was 4:47). Burrower melee 296 of 380, now inside phase 3 cascades. The main tank
had him by 0.7 s (toc5 Growl 0.59 s).

**Failure and cause: the main tank dies first in phase 3 with its long
defensives gone.**

- The chain (`AnubarakLeechingSwarmOnTankTrigger`, `ToCTriggers_Anubarak.cpp:173`)
  casts one `NextTankDefensive` at a time in `Swarm`, but the class nodes cast
  the same buttons anytime: bear `medium health` → Frenzied Regeneration
  (`BearDruidStrategy.cpp:121`), `low health` → Survival Instincts
  (`FeralDruidStrategy.cpp:87`), warrior `low health` → Shield Wall
  (`TankWarriorStrategy.cpp:235`).
- `--tanks` (new main tank line): bears spent them before phase 3 at 50%+
  (toc3 Survival Instincts 0:02 51%, Frenzied Regeneration 3:30 96%; toc2 0:18
  63%, 3:34 100%; toc5 3:30 100%; toc6 FR 5:16 56%, SI 5:31 53%), A's warrior
  Shield Wall 2:38 at 100%. CT and CU's bear: 0 of 0, Barkskin only.
- So phase 3 had gaps: toc3 SI 5:48-6:08 and Barkskin, FR cooling until 6:30,
  bear dead 6:31.7 (171k taken in 12 s, 137k healed); toc6 …1847 SI and Barkskin
  out by 6:09, dead 6:20.1 (72% to 0 in 6 s: swarm 5-7.5k a tick, Freezing Slash
  8.7k, a 19k swing at 29%); toc4 …1923 Last Stand 6:02.7, class Shield Wall
  6:08.0 on top, both gone by 6:23, dead 6:39.0.
- Classification: bug. The strategy means the main tank to chain its buttons
  through phase 3 (boss doc, Phase 3); class nodes spend or stack them, as r1
  found for side tanks.

**Change.**

- `ToCDefinition_Anubarak.cpp`: `anubarak main tank defensive keep` blocks the
  pickup tank's class `last stand`, `shield wall`, `divine protection`,
  `frenzied regeneration`, `survival instincts`, `icebound fortitude` in heroic
  from the pull to `Swarm` at 50%+ health; `anubarak swarm tank defensive
  chain` blocks the same in `Swarm` at 50%+ while one of its tank buttons runs
  (`RunningTankDefensive`), every difficulty. The chain's own casts go by spell
  id and are untouched. Barkskin, Vampiric Blood and Anti-Magic Shell stay free.
- Second, small: `anubarak tank snare taunt guard` blocks `taunt on snare
  target` and `heroic throw on snare target` for a side tank or the pickup
  tank. toc5's re-pull: a warlock took him at 14.78 s, the warrior side tank
  Tocvaa (burrowers on it) cast Taunt through `taunt on snare target` at
  14.80 s and died at 19.39 s to 43.5k and 55.7k swings; toc4 …1327's warrior
  main tank snare-taunted a burrower.
- Reader `--tanks`: the main tank's long defensives outside phase 3 at 50%+,
  its phase 3 casts with another of its own up, the three rules' vetoes; tests.
- Boss doc: Phase 3, the RAID+6 row, the taunt guard, What a trace answers.
- No shared code. A human main tank is untouched (blocks only reach bots).

**Re-pull problems.**

- toc5's re-pull collapse (2:00, him at 75.5%): failure 3 (the standoff, a
  warlock's pull) and the snare taunt above.
- toc3's re-pull: DC logistics, not the strategy. DC's run log has pull 1's
  wipe at …786.8 and pull 2's engage at …789.8; the raid was revived at the drop
  point (745, 135) 1.1 s before the engage, and at the first sample hunter
  Toczak and his wolf (revived at 30%) targeted him, the wolf casting Dash and
  Rabid at the engage. The trace keeps only snapshots before the engage, so the
  opener is not provable; no node of ours runs before `AnubarakEngaged`. For
  the orchestrator: DC revived before his reset finished.

**Next window should show** (toc1-toc30, ten pulls per design). `--tanks`: the
main tank's long defensives outside phase 3 at 50%+ 0 of N on every pull with
`anubarak main tank defensive keep` vetoes, and no long one cast on another
above 50% in phase 3; Survival Instincts and Frenzied Regeneration (bears) or
Last Stand and Shield Wall (A's warrior) cast in phase 3 one after the other.
Main tank first deaths in phase 3 under 5 of 9 and later than +31-72 s (C) and
+36-39 s (A). No Taunt from a side tank on him. Watch B's side tanks on wave 7
and whether phase 3 lasts long enough for a kill.

**Q4 (plan change, not built): C's healer duties in phase 3.** The duty rule
(boss doc, Duty) gives priests and druids `cold` and paladins and shamans
`tank`, moving one only when all sit on one side, so C (disc, holy priest,
resto druid, resto shaman) has one tank healer for three tanks; A, B and the
kills have two. In toc6 …1847's last 8 s before the bear died only the shaman
cast big heals on it. Choice: keep the class split, or balance to two `tank`
healers at 25 (the druid over, Nourish and HoTs on tanks). Recommendation:
balance to two `tank` healers whenever the class split leaves one; it matches
the kills' layout and costs the carriers one of three `cold` healers.

## Round 7 (build 90d00fe28, window 54)

**Data.** `window54-anub-arak.md`: 30 valid pulls, one per pool. Read
`--phases`, `--tanks`, `--burrowers`, `--swarm` on all 30, `--healers`,
`--burrowers`, `--tanks` on CT and CU; scratch scans of side tank deaths'
rewind rows, DPS branch shares in phase 3, Shadow Strike move rows, taunts on him.

**Deaths.** 922 in 30 pulls: burrower melee 649, Anub'arak melee 109,
Penetrating Cold 79, Leeching Swarm 42,
Freezing Slash 14, Mandibles 12, Impale 11, Shadow Strike 5. First phase 3 tank
death: B side `aa` (warrior) toc2 +17.6 s, toc5 +28.7, toc8 +34.7, toc17 +34.7,
toc20 +41.1, toc23 +36.2, toc26 +39.8, toc29 +45.4, toc14 `az` +32.6; C side
`az` (DK) toc3 +64.3, toc6 +39.6, toc12 +55.1, toc21 +79.7, toc24 +42.5, toc27
+61.5, `aa` toc15 +8.0, main bear toc9 +28.0, toc30 +34.2; A side toc1 `am`
+81, toc4 `am` +15.7, toc7 `aa` +34.1, toc10 `aa` +59.3, toc13 `am` +79.9,
toc22 `am` +82.9, toc25 `am` +57.9, main warrior toc16 +69.0, toc19 +82.7.

**Stop rules.** Not polished (A 1, B 0, C 0 clean of 10). Not stuck: phase 3
side tanks are a new pick.

**Previous fix (r6), by its mechanic.** Main tank first in phase 3: A 2 of 9,
at +69 and +83 s (window 52: 2 of 3 at +36-39 s); B 0 of 9; C 2 of 9 at +28 and
+34 s (window 52: 3 of 3 at +31-72 s). Long defensives outside phase 3 at 50%+:
13 of 39 per `--tanks` (failure 5), with 4-13 `main tank defensive keep` vetoes
a pull on bears. Phase 3 chain: Last Stand then Shield Wall 6-18 s later on A's
warriors; bears' Survival Instincts and Frenzied Regeneration 6-19 s apart.
Snare taunt guard vetoes in 5 A pulls; no side tank Taunt (355) on him, and the
Hands of Reckoning checked (toc9, toc11, toc12) came 0.1-3.5 s after the main
tank died. Verdict: works in A and B, partly in C.

**Failure and cause: job tanks walk off for Shadow Strike.**

- `ComputeStrikeDuties` (`ToCHelpers_Anubarak.cpp:3959`) gives a cast whose
  victim can't interrupt to the lowest-guid member within 30 yd with one ready,
  and `anubarak interrupt shadow strike` (EMERGENCY+3, `ToCActions_Anubarak.cpp:340`)
  walks it into reach. `aa`, a side tank in every design, is the lowest guid;
  the B/C bear `ab` on him the next.
- New `--burrowers` lines: job tanks walked up to 28 yd for 78 casts, 49
  holding burrowers, 31 in phase 3; 25 of those burrowers submerged to full off
  Permafrost within 20 s. toc8: Toccaa (33%, two on it) walked 22.3 yd at
  6:09.9, #302 and #303 went under at 6:14.3 at 67% and 27%, 15.8-18.2 yd off
  the patch with Toccaa 1.7-5.6 yd off them, came back full, and with wave 7's
  #674 killed it: from 38k at 6:26.45 to dead at 6:27.68, two swarm ticks
  (11.5k, 5.2k) and four burrower hits (34k). In all 11 phase 3s with such a
  submerge (B 8 of 9) the walker died 18-35 s later. B and C's bear `ab` walked
  13-21 yd in phase 3 of 7 pulls (toc8 while on him).
- Classification: bug. The side tank swarm leash and the hold mean side tanks
  to keep their burrowers on Permafrost and the main tank to hold him; the
  interrupt walk bypasses both.

**Change.**

- `ComputeStrikeDuties`: the open fallback skips the side tanks and the pickup
  tank (`PickupGuid`); as a cast's victim they still interrupt in place. A human
  tank is skipped the same way, so a bot takes the cast. Every difficulty
  (Shadow Strike is heroic only).
- Reader `--burrowers`: each Shadow Strike walk of a tank holding a side or
  him, `own` when the casting burrower nearest its point was on the walker (the
  victim path, kept) else `open`, its yards, burrowers on it, those under
  within 20 s; tests.
- Boss doc: Shadow Strike paragraph, What a trace answers.
- No shared code.

**Next window should show.** `--burrowers` strike walks: no `open` ones (72 of
78 in window 54); `own` ones stay (6, 3-16.5 yd, 5 of their burrowers under).
Phase 3 submerges with the side tank alive and within 6 yd: well under window
54's. B's `aa` first phase 3 death later than +17.6-45.4 s or gone; first phase
3 tank deaths later in B and C. Shadow Strike deaths not above 5 in 30, and its
duty now on healers and DPS (Q5 watches the holy paladin's walks).

## Round 8 (build 2676bc65a, window 55)

**Data.** `window55-anub-arak.md`: 30 valid pulls, one per pool, the first build
after the boss folder refactor. Read `--phases`, `--tanks`, `--burrowers`,
`--swarm`, `--dps`, `--healers` on all 30 and on CT, CU, CV; window 54's 30 on
`--phases`, `--dps`, `--burrowers` for the refactor check; scratch scans of
phase 3 taunts, heals onto tanks by duty, `anub.dps` in the opener, strike walks
by role, his opener targets; the new `--p3open` on all 33.

**Deaths.** 940 in 30: burrower melee 693, Anub'arak melee 121, Penetrating
Cold 56, Leeching Swarm 37, Freezing Slash 19, Mandibles 5, Shadow Strike 4,
Impale 4, Hand of Sacrifice 1. Every wipe ended in phase 3, five after three
submerges (toc2, toc4, toc5, toc10, toc14). First phase 3 side tank death: A
`am` toc4 +60, toc10 +81, toc16 +44, toc19 +86, toc25 +64, `aa` toc13 +96, toc28
+108 (A's warrior on him first in toc7, toc13, toc28); B `aa` toc2 +50, toc8 +35,
toc11 +46, toc20 +90, toc23 +53, toc26 +16, `az` toc14 +70, toc17 +56; C `az`
toc3 +54, toc9 +35, toc12 +53, toc15 +25, toc30 +32, `aa` toc6 +56. Side tank
deaths in P1c: C `az` toc18, toc21, toc24, toc27; B toc29 both.

**Stop rules.** Not polished (A 1, B 0, C 0 of 10). Not stuck: phase 3 side
tank deaths picked in r7 and r8.

**Previous fix (r7), by its mechanic.** `--burrowers` strike walks of job tanks:
`open` 1 (Toctai, a melee bot holding him after the main tank died) against 72
of 78; `own` 6 (2.6-13.8 yd, 1 burrower under after). Shadow Strike deaths 4.
First phase 3 side tank death in B median +36 to +51 s; A and C about the same.
Verdict: works in B, no change in A and C.

**Failure and cause: the next phase 3 wave lands on the push's wave.**

- `--p3open`: the push latched at 36-44%, so phase 3 began 11-27 s after the
  5:36 wave; the timer runs on, so the next landed +16-33 s (two-submerge
  pulls) with 1-6 left from phase 1 alive in 19 of 24 (toc8: dead +20.2, +22.2,
  +30.4, +38.2, landing +20.2). CT, CU, CV latched at 30-36%, began 0-12 s after
  it, landing +33-45 s with 0-1 alive. The wave died no slower here (last
  +24-51 s against +31-57); melee spent about half the opener on him in both
  (toc8 `berserk` 81 of 161 melee seconds, CT `boss` 150 of 259, CU 72%).
- The new burrowers open on healers. A side tank holding two then taunts a
  third off one: 51 such taunts with the other side tank alive (36 off a
  healer), the taunter dead within 20 s after 45 (CT, CV: 2, both lived). toc8
  Toccaa (warrior): its two landed 21k in 14 s to 6:30; Taunt at 6:24-6:30
  (Vigilance resets it) put three on, 19-32k a second, dead 6:36.2, 14.9 s
  after the landing. The first side tank death came 6-30 s after the landing
  in 12 pulls with leftovers alive, 22-78 s with none (toc1, the kill, none).
- Classification: plan change. The push leaving that wave, the berserk pace
  and taking a third off a healer are all the plan; a faster kill of that
  wave is a target order: Q6.
- Failure 2 read on the way: toc24 side 1's wave 5 (#291, #292) sat 2.4-3.2 yd
  from its patch centre with no melee stand, side 1 melee 0 s on burrowers
  4:51-5:34 (on him), the wave lived into wave 6 and Toctaz died under four at
  5:45.9; toc18 side 1 and toc29 side 0 the same.

**Change.** No strategy change. Reader: new `--p3open`, in `--summary`: the
next wave's landing, the push's wave's health at phase 3 and deaths, those
alive at the landing, `anub.dps` seconds until they died or the landing, side
tank taunts onto a third with the other side tank alive and the tank's death
within 20 s, the first side tank death against the landing; tests. Boss doc:
Known gaps, What a trace answers. No shared code.

**Next window should show.** Phase 3 as in window 55 (no strategy change);
`--p3open` in each pull's summary. With Q6 built: melee `burrower` seconds in
the opener up from about half, the push's wave dead before the landing in
about half the pulls, fewer taunts onto a third.

## Round 9 (build 2676bc65a, window 55, no new pulls, Q6 built)

**Data.** No new pulls: Anub'arak was not in window 56, so the newest is still
`window55-anub-arak.md` (30 valid pulls, r7 code), read in r8. New this round:
scratch scans on all 30 window 55 traces of melee `anub.dps` in the phase 3
opener (its start to the next wave's landing or its leftovers' last death, as
`--p3open` cuts it) against their side's `anub.focus0`/`anub.focus1` and the
leftovers' `anub.bside`, and of each leftover's distance from its side tank
with that side unfocused.

**Deaths.** As r8: 940 in 30, burrower melee 693, his melee 121, Penetrating
Cold 56, Leeching Swarm 37, Freezing Slash 19; every wipe ended in phase 3, a
side tank first in 25 of 29.

**Stop rules.** Not polished (A 1, B 0, C 0 of 10). Not stuck: the phase 3 side
tank deaths were picked in r7 and r8, r8 with no strategy change; r9 builds the
user's answer to Q6 for them.

**Previous fix (r8).** Reader only (`--p3open`), no window since: no verdict.
r7's verdict stands (r8).

**Failure: the push's wave in phase 3's opener (r8, Q6 yes).**

- Melee bot-seconds in the 30 openers: on a focus left from phase 1 2,319
  (`burrower`); on him with their side's focus a leftover 1,995 (`berserk`);
  on him with no focus on their side and a leftover alive there 906, with none
  left 209 (`boss`); capped on the focus 145; on him with a leftover focus out
  of stand 70. Ranged were on burrowers nearly all of theirs (toc8 198 of 202,
  toc3 233 of 239).
- Cause: `GetAnubarakDpsTarget` (AnubarakTargets.cpp:271-273 before the
  change) sent heroic phase 3 melee to him on `SwarmBerserkBehind` whichever
  burrower their focus was: with a leftover as their focus the pace took 46%
  of their seconds (1,995 of 4,314). A plan change, answered by Q6.
- The 906 seconds with no focus: of the samples with a leftover on its own
  side tank, 45% stood within 5 yd of it, 14% at 5-6 yd, 41% further (walking
  in); focusing them is a different rule (r9 rejected idea).

**Change.** `AnubarakTargets.cpp` `GetAnubarakDpsTarget`, heroic phase 3 melee
only: when the pace would send the bot to him, its focus if it is a leftover
(`state.swarmBurrowers`), else `SwarmLeftover`, else him (`berserk`); with no
usable focus (none, no stand, capped), `SwarmLeftover` before him.
`SwarmLeftover`: its side's leftovers (any side outside the split) that
`IsFocusableBurrower` takes, `MeleeReachesBurrower` and not threat-capped,
lowest health, guid breaking a tie; `anub.dps` `left`. `IsFocusableBurrower`
moved out of `AnubarakBurrowers.cpp`'s anonymous namespace. Ranged, phases 1
and 2 and normal mode unchanged; 10H runs the same code; a human only changes
picks through the skull row, as before. Boss doc: the melee stand paragraph,
Known gaps, `dps` probe row. No shared code. pb-check passed.

**Next window should show.** `--p3open`: melee `left` seconds where `berserk`
was (1,995 in window 55) and `berserk` near 0 while leftovers live; the push's
wave dead before the next landing in about half the pulls (5 of 24 in window
55); fewer side tank taunts onto a third (51); the first phase 3 side tank
death later. Cost to watch: about 0.8M (2%) more on him at the landing; a
phase 3 wipe on his Berserk would be new.

## Round 10 (build 42db19dba, window 57, stuck)

**Data.** `window57-anub-arak.md` (30 valid pulls on r9's build, 30 wipes) and
`window55-anub-arak.md` (r7's build) as the baseline. `--p3open`, `--phases`,
`--burrowers` on all 60 and CT, CU, CV; `--swarm`, `--dps` toc19;
`--spheres` toc22. Scratch scans on the 60 and the three: `anub.dps` per phase
3 wave from its landing to its death or the next landing; each side's
`anub.focus0`/`anub.focus1` while its side tank held a wave burrower, the empty
samples by why no burrower qualified; held burrowers' yards to their tank;
burrower swings on side tanks by yards.

**Deaths.** 890 in 30 (window 55 940): burrower melee 616 (693), his melee
116, Penetrating Cold 61, Leeching Swarm 55 (37), Freezing Slash 17,
Mandibles 16, Impale 6, Shadow Strike 2. 29 wipes in phase 3, toc14 in P2c.
Phase 3 length median A 114 s (117), B 104 (94), C 112 (86). A side tank died
in 28 of 29 phase 3s (toc13 none), then the burrower cascade; the first phase 3
death was a side tank in 10 (17 of 30), a DPS or healer in 18.

**Stop rules.** Not polished (0 of 10 each). Stuck: phase 3 side tank deaths
were picked r7, r8, r9 and are still present. No strategy change; Q7.

**Previous fix (r9), against r8's `--p3open` read.**

- Melee opener seconds: `berserk` 2,022 to 0, `left` 2,472, `burrower` 2,364
  to 1,984, `boss` 1,231 to 803. As predicted.
- The push's wave dead at the next landing 12 of 29 (6 of 28; predicted about
  half).
- Side tank taunts onto a third with the other side tank alive 51 to 41 (off a
  healer 36 to 28), a death within 20 s after 45 to 27.
- First phase 3 side tank death, median from phase 3 / from the landing: A +81
  / +57 to +80 / +56 s, B +51 / +22 to +68 / +46, C +33 / +9 to +53 / +25.
- Costs: no Berserk wipe; two-submerge pulls' first phase 3 wave (wave 7) died
  in 12 of 23 (8 of 24) but 49-69 s after its landing (39-65); A's wipes higher
  on him, its one kill gone (one build: no regression call).
- Verdict: works in B and C, no change in A; kept.

**Failure: phase 3 waves outlive the 45 s timer (read under the stuck one).**

- Wave 7 lived 49-69 s where it died, CT, CU, CV 39-42 s; in 11 of 23 it
  outlived the pull. The first side tank death came under it in 13 of 23, 8 more
  0.5-30 s after wave 8 landed on what was left (`--burrowers` p3wave rows).
- Over wave 7's life melee spent a median 74% of their seconds on him (window
  55 67%, the kills 48-53%), ranged 47% (33%, 19-38%). toc22: melee `boss` 304
  bot-seconds against `burrower` 51, ranged 330 against 120.
- The side's focus latch sat empty: with its side tank holding a wave burrower,
  41-66% of phase 3 side-seconds by composition and half-window (window 55
  48-65%; phase 1 32-38%; the kills 49%, phase 1 40%). Over wave 7's life
  alone (review scan, any burrower held) a median 62% (20-89%), the kills
  29-48%: there they differ. toc22 wave 7 (up 6:20.9): `anub.focus0` empty
  6:15.8-6:35.5 and 6:36.0-7:00.4, `anub.focus1` 6:33.5-6:54.8; from 6:38.6
  all four sat 5.0-5.5 yd off their standing side tanks at 74-98%, both tanks
  at 6+ stacks from 6:41.4 and still gaining them; `anub.focus1` took #737
  at 6:54.8 as it came to 4.8 yd, `anub.focus0` #735 at 7:00.4 likewise.
- Cause, mostly: `HeldByTank` (AnubarakBurrowers.cpp:119-128) settles a
  burrower only within `ANUBARAK_FOCUS_SETTLE` 5 yd of its tank
  (AnubarakCommon.h:77). Of phase 3 held time 24-53% was empty with every held
  burrower past it (phase 1 20-27%, the kills 31%). From +10 s of their wave,
  held burrowers sat 5.0-5.5 yd from their tank 9-41% of phase 3 (A 25-34, B
  34-41, C 9-19; phase 1 3-9; the kills 12), the tank walking 5-24% of it; in 6
  pulls their swings on side tanks landed from 5.0-5.5 yd 14-25% in phase 3
  (phase 1 5-7%; the kills 14 and 7): in reach, hitting, not settled.
- With a 6 yd settle that part falls to 16-34% of held time; a burrower would
  then qualify for 8-18% (now 1-4%), and 3-20% (now 0-3%) would fail
  Permafrost instead (off it past the 25 s free time). Part of the gap, not all.
- Classification: bug (settled stands for no longer walking in from its exit;
  a burrower swinging at its tank has settled), inside the stuck failure.

**Change.** None to the strategy. Boss doc Known gaps: r9's result, the phase
3 wave life and settle read. No shared code.

**Q7 (stuck waiver).** The stuck rule bars more changes on phase 3 side tank
deaths. Under them sits a bug: a burrower becomes a DPS focus only once its
side tank stands within 5 yd of it, but burrowers swing from up to about 5.5 yd
and in phase 3 park at 5.0-5.5 yd from their tank for 9-41% of the time, so
that side's focus sits empty, the DPS fall to him, and the first phase
3 wave lives 49-69 s against a 45 s timer (the kills 39-42 s). The fix: count a
burrower settled once it is in melee reach of its tank (the core's melee range
between them) instead of a fixed 5 yd, the 4 s hold and the 6+ stack call
unchanged, every phase and difficulty, `AnubarakBurrowers.cpp` only, the same
with or without a real player. Waive the stuck rule for one round to build it?
Recommended yes: it is a bug, small and local; it would give a focus in about a
quarter of the empty time, the rest being burrowers further off or held off
Permafrost past their free time.

**Next window should show.** Same code, same failure. With Q7 built: phase 3
focus empty under 41-66% toward phase 1's 32-38%; wave 7 dead inside 45 s more
often than 0 of 23; melee and ranged on him over wave 7's life under 74% and
47%; the first phase 3 side tank death later in A.

## Round 11 (build 42db19dba, window 57, no new pulls, Q7 built)

**Data.** No pulls since r10: window 57 (`window57-anub-arak.md`, 30 valid,
30 wipes on r9's build) is still the newest; the last traces are its
2026-11-26 20:32 ones. Scratch scan on window 57's `649_57_anub-arak_1795717925`
and CT: each burrower's 2D yards to its tank target, both unmoved between
samples.

**Deaths.** As r10: 890 in 30, burrower melee 616, his melee 116, Penetrating
Cold 61, Leeching Swarm 55; 29 wipes in phase 3, a side tank dead in 28 of them.

**Stop rules.** Not polished (0 of 10 each). Stuck on phase 3 side tank
deaths, waived for this round by the user's Q7 answer.

**Previous fix (r9).** No new data; r10's verdict stands (works in B and C, no
change in A).

**Failure: held burrowers outside the settle reach (r10's read).**

- The burrower display 29325 has combat reach 3 in the core's
  `creature_model_info` (`data/sql/updates/db_world/2026_11_06_01.sql:2287`).
  `ChaseMovementGenerator` aims at `CONTACT_DISTANCE` plus both reaches, 5.0 yd
  3D from a 1.5 player (`TargetedMovementGenerator.cpp:256`), and re-plans only
  once the target moves (:323), so a burrower parks where its shortened path
  ends. `GetMeleeRange` is 3 + 1.5 + 4/3 = 5.83 yd (`Unit.cpp:807-811`), plus
  `LEEWAY_BONUS_RANGE` 2.66 while both run (`Object.cpp:1765-1775`).
- Still pairs: 649_57 2,496 samples, 89.8% within 5.0 yd, 9.3% at 5.0-5.83,
  0.9% past; CT 1,575, 78.5 / 19.7 / 1.8%. A hard edge at the melee range; a
  0.389 reach would park them at 2.4 yd. So 9-20% of parked burrowers were
  swinging at their tank and never settled.
- `HeldByTank` (`AnubarakBurrowers.cpp:119-128`) took a 2D 5 yd cut
  (`ANUBARAK_FOCUS_SETTLE`). Bug, inside the stuck failure; Q7 approved it.

**Change.**

- `HeldByTank`: held is `burrower->IsWithinMeleeRange(holder)`, the core's own
  swing test (3D, 5.83 yd standing, 8.49 while both run). It feeds
  `TrackSettles`' 4 s watch, the 6+ stack call, and through `BurrowerSettled`
  the side focus, `AnubarakBurrowerNear` and `AnubarakLooseBurrowerReaches`.
  `ANUBARAK_FOCUS_SETTLE` removed from `AnubarakCommon.h`. Every phase and
  difficulty, 10 and 25, one path with or without a real player.
- Reader: `MELEE_YD` and `FOCUS_SETTLE` = 3 + 1.5 + 4/3 (2D, no leeway), so
  the settle reads, melee on unheld burrowers, healer reach and the phase 3
  ring (5.58, as the code's) agree; printouts at 5.8 yd, tests updated.
- Boss doc: the burrower's reach under Adds, the settled rule, the phase 3
  ring at 5.58 yd, the reader caveat, Known gaps.
- No shared code.

**Next window should show.** Phase 3 focus empty while its side tank holds a
wave burrower under r10's 41-66%, toward phase 1's 32-38%; wave 7 dead inside
45 s in more than 0 of the two-submerge pulls (the kills 39-42 s); melee and
ranged on him over wave 7's life under 74% and 47%; the first phase 3 side tank
death later than A +81, B +51, C +33 s (medians from phase 3). Costs to check:
no rise in `--burrowers` picks flagged `before its tank` (now 5.8 yd) or in
burrowers pulled off a side tank by a non-tank within 15 s; phase 1 burrower
deaths and push timing as window 57.

## Round 12 (build 26ff1522a, window 61, stuck)

**Data.** `window61-anub-arak.md` (30 valid pulls on r11's build) against
window 57 (`window57-anub-arak.md`, r9's build) and CT, CU, CV. `--phases`,
`--p3open`, `--burrowers`, `--dps`, `--tanks` on all 63; the new `--p3waves`
on the 60. Scratch scans: each phase 3 wave's DPS split and empty focus by
cause (now `--p3waves`), first phase 3 tank death by slot, tank damage, heals
and absorbs over phase 3's first 40 s.

**Deaths.** 887 in 30 (890): burrower melee 601 (616), his melee 105,
Penetrating Cold 67, Leeching Swarm 47, Mandibles 27, Impale 17, Freezing
Slash 16, Shadow Strike 6. 3 kills: toc4 A (4 deaths, clean), toc7 A (12),
toc30 C (9). 26 wipes in phase 3, toc22 A in P1c (DK side tank dead to the
spike in P2b, then wave 5). Three submerges in 14 (7). First phase 3 tank
death: a side tank in 17 of 28, the main tank in 11 (8 of 29).

**Stop rules.** Not polished (A 1, B 0, C 0 clean of 10). Stuck: phase 3 side
tank deaths picked r7, r8, r9 and r11 and still present; Q7's waiver covered
r11 only. No strategy change; Q8.

**Previous fix (r11), by its mechanic** (the first phase 3 wave; wave 7 in
two-submerge pulls).

- Its side's focus empty while the side tank held a burrower, median A 60 to
  36%, B 57 to 29%, C 58 to 38%; with a burrower the reader reads due while
  empty 14-28 to 0 points.
- Wave 7 dead inside 45 s in 12 of 15 (0 of 23), lives 34-42 s (49-69; CT, CU,
  CV 39-42); not in toc2 (B), toc3, toc27 (C).
- Over its life melee on him a median 58-65%, ranged 28-37% (74%, 47%).
- First phase 3 side tank death, median from phase 3: A +80 to +88, B +68 to
  +50, C +53 to +85 s; two-submerge pulls A +80 to +92, B +79 to +83, C +50 to
  +88. B's fall is its five three-submerge pulls (+14 to +77).
- Verdict: works in A, B and C; kept. Costs, one build (no regression call):
  three submerges 7 to 14, none with a P1c push, P1c starting at 53-59% (P1b
  median 20.2-20.9% off him, was 21.6-21.9); DPS pulls off a side tank within
  15 s 64 to 120 (healer pulls 355 to 421), never back on a tank 18 to 35;
  picks flagged `before its tank` 186 to 432 of about 1,900, 233 at 5.8-8.5 yd
  (inside the core's run leeway), 110 at 8.5-15.

**Failure: the second phase 3 wave (read under the stuck one).**

- In two-submerge pulls wave 8 outlived the pull in 12 of 15 (the rest died
  41-61 s in); the first side tank death came 10-31 s after its landing, him
  at 14-21% then (CT 9.4, CU 15.4, CV 10.9).
- `--p3waves`, second phase 3 wave, medians A, B, C: focus empty 50, 46, 55%
  (`settling` 26, 23, 38; `walking` 13, 19, 18; `unfrosted` and `due` 0); melee
  on him 80, 62, 70%, ranged 42, 48, 45% (first wave 74, 72, 65 and 28, 30,
  35). The kill CU's wave 8 sat empty 28-35% (settling 10-15), melee 45% and
  ranged 33% on him, and died in 42 s; the wipe CV's read like the pools
  (53-63%, settling 38-39), its main tank dead +15 s.
- Why `settling` lasts: unproven. Candidates: Expose Weakness (10 s) gone
  between waves, so the 6-stack call waits on fresh stacks; healer pulls and
  taunt swaps restarting the 4 s hold; a moving side tank.
- toc19 (A): the warrior died at wave 7 +39.7 s and rose on its Soulstone, on
  him again 0.5 s later (side 0's paladin held him 0.2 s, twice); side 1's DK
  never took him. In wave 8 its second burrower sat on a healer 7:07.5-7:21.0
  before the DK took it; side 1 empty 78% (walking 35, settling 43), the DK
  dead +26.1 s.
- Main tank over phase 3's first 40 s, medians A, B, C: taken 11.0, 12.6,
  12.3k/s, healed 10.8, 12.0, 11.7k/s, absorbed 0.8, 1.2, 1.2k/s (CT, CU, CV
  13.9, 13.4, 2.2). C's bear died first of the tanks in 6 of 10.
- Not classified: under the stuck failure, cause unproven.

**Change.** None to the strategy. Reader: new `--p3waves` (in `--summary`):
per heroic phase 3 wave its landing, his health then, its life and first
`leave`; DPS bot samples on him and on it by role over its life; per side the
empty focus share while its side tank held a burrower, by `left`, `walking`,
`settling`, `unfrosted`, `due` (a `leave` verdict, the core's melee range with
the run leeway, the 4 s hold, 6 stacks, the 25 s free time); tank deaths to
the next landing, main or side; tests. Boss doc: Known gaps (the second phase
3 wave, the phase 3 main tank), What a trace answers. No shared code.

**Q8 (stuck waiver).** The stuck rule bars more changes on phase 3 side tank
deaths. r11's waiver made the first phase 3 wave die like the kills' and
brought 3 kills; the side tanks now die under the second wave, which outlives
the pull in 12 of 15 two-submerge pulls while its side's focus sits empty half
its life, mostly with burrowers held in the tank's reach but short of the 4 s
hold (the kill CU's: under a third, dead in 42 s). Waive the stuck rule for
r13 to find why the hold runs long there and fix it if it is a bug (every
phase and difficulty, burrower files only, the same
with or without a real player)? Recommended yes: same mechanic as r11, one
wave later, and `--p3waves` now reads it per pull. The alternative is to leave
phase 3 and take failure 2 (three submerges, 14 of 30).

**Next window should show.** Same code, same failure; `--p3waves` in each
pull's summary. Three submerges back toward 7 of 30 or held at 14 tells
whether r11's phase 1 cost is real.

## Round 13 (build 0241babb6, window 62, stuck, Q8 answered)

**Data.** `window62-anub-arak.md` (30 valid pulls, r11's code again) and
`window61-anub-arak.md` (30, the same code), CT, CU, CV. `--p3waves` on all 63
(with this round's new line). Scratch scans over the 60 pools and the 3 kills:
per side first contact to first pick, the empty focus split by what began it
(before the first pick, a pick dropped from a living burrower, after its kill),
each drop's cause, the first tank death per phase 3 wave, side tank long
defensives round the second phase 3 wave, `anub.dps` by role per wave up to its
first tank death.

**Deaths.** 818 in 30 (887): burrower melee 576, his melee 95, Penetrating
Cold 75, Mandibles 24, Freezing Slash 17, Leeching Swarm 16, Impale 10, Shadow
Strike 4. 5 kills, all A: toc16 (2), toc19 (0), toc28 (2) clean, toc1 (8),
toc25 (7). 24 wipes in phase 3, toc18 C in P1d. Three submerges in 15 (14).

**Stop rules.** Not polished (A 3, B 0, C 0 clean of 10). Failure 1 stuck;
Q8's waiver covered this round's root cause and a fix if a bug.

**Previous fix.** r12 changed nothing. r11's (the first phase 3 wave) on its
second build, two-submerge pulls: dead inside 45 s A 5 of 5, B 3 of 4, C 0 of 6
(12 of 15 in window 61); C's side tank dead first under it +8.8 to +20.9 s in 4
(Toczaz, Tocgaz, Tockaz, Tcrdaz: the DK `az`), Tcrgaa (paladin) +11.5, main
toc6 +25.5. One build, no regression call.

**Q8: why the second phase 3 wave's focus sits empty.**

- The hold itself, first contact (a burrower of the wave in its tank's melee
  reach, the run leeway counted) to the focus first taking one, medians:
  window 62 wave 7 A 4.1, B 4.0, C 3.9 s, wave 8 A 4.2, B 4.1, C 0.5 (n 12);
  window 61 wave 7 4.0-4.1, wave 8 A 4.0, B 4.0, C 6.6. CT, CU, CV 8.2, 10.1
  (the 5 yd rule). The hold does not run long.
- Up to the wave's first tank death each side held a median 24.9 and 13.8 s
  (A, windows 62 and 61), 9.0 and 8.2 (B), 11.5 and 9.8 (C), its focus empty
  34-43%, 48-79%, 53-82%: segments before the first pick run a median
  5.9-6.6 s, the walk-in plus the hold, as under wave 7 (5.4-6.3).
- After the first tank death picks drop with each side tank's death: focus
  dropped from a living burrower within 1.5 s of its side tank dying A 26, B
  38, C 26 times (both windows); the rest (A 24, B 26, C 19) spread over
  non-tank victims, in-reach blips between snapshots, hold walks and ownership
  moves, none over 7 in a design. Before the death those drops fill 5-10% of
  the held time.
- DPS up to the first tank death match wave 7: ranged on burrowers A 65% (71),
  B 45% (66), C 60% (63), CT, CU, CV 40% (67).
- Classification: not a bug; the hold does what the doc says, as long as
  under the first wave.

**What kills the second wave's tanks.** First tank death a side tank's in 34
of 52 (main 11, none 7), a median 12-20 s after the landing. Every side tank
alive at the landing had cast each long defensive it used in the 120 s before
(A 34 of 36, B 28 of 30, C 30 of 30; CT, CU, CV 6 of 6); one cast under it A
14, B 2, C 5 (CT, CU, CV 3 of 6). His health at the landing, window 62
two-submerge pulls: 13.0-22.4%, median 19.0 (window 61 18.8; CT, CU, CV
9.4-15.4%). Review: that does not keep the tanks alive. Side tanks alive at
the landing died under it A 18 of 36, B 28 of 30, C 29 of 30 (both windows);
CT's and CU's none, CU's through the wave's whole 41.6 s at 15.4% (him dead
64 s after it landed), CV's both +23-26 s at 10.9%; three-submerge pulls met
it at a median 15.0-16.4% and lost 35 of 41 (two-submerge 40 of 55). His
health sets how long the tanks must last, not whether they die 12-20 s in.

**Change.** Reader: `--p3waves` adds per wave the empty share up to its first
tank death and per side the first contact to first pick (in `--summary`);
tests. Boss doc: Known gaps (the second phase 3 wave), What a trace answers.
No strategy code, no shared code.

**Q9 (stuck).** Q8 is answered: the hold isn't why the second phase 3 wave
lives. Its side tanks die 12-20 s after it lands with their long defensives
cooling, as the kills' were. The kills had him at 9.4-15.4% there against our
19%, set by phase 1: the bots take 17-24% off him in P1b against the kills'
25-26%, and a third submerge came in 15 of 30 (7 before r11). That gap does
not keep tanks alive, though: CU's side tanks lived through the whole wave at
15.4%, ours die under it at lower health too. Leave phase 3 and take failure 2
next round, the damage on him in phase 1? Recommended yes: it needs no stuck
waiver, closes a measured gap against the kills, shortens how long the tanks
must last under that wave and cuts the third submerges. The alternative,
another waiver to find why our side tanks die under that wave where CU's
lived, has a gap to aim at but no candidate cause yet: their long defensives
were as spent as the kills'.

**Next window should show.** Same code. `--p3waves`' new line in each summary:
first contact to first pick near 4 s under both waves.

## Round 14 (build e976e0bd8, window 63, question only)

**Data.** `window63-anub-arak.md` (30 valid pulls, r11's code a third time),
`window62-anub-arak.md` and `window61` (the same code), `window57` (r9's
build) and CT, CU, CV: 123 traces. The new `--p1budget` on all; `--dps`,
`--phases`, `--burrowers` on samples, `--p3waves` on windows 62 and 63.
Scratch scans: damage dealt per role, class and phase; burrower and scarab
health taken per phase and wave; burst auras per phase; the push's estimate
against the real time to 30%.

**Shared change.** `e976e0bd8` switched `BossStateGateOpen` to fight-only; ToC
runs on `ToCGate` (`ToCEncounterGate.h:56`, no between-pulls member) and no ToC
definition has a `BetweenPulls` item or `OnFightEnd`, so `ItemOpen` is
`gate.open` and `NoteFightEnd` never runs for Anub'arak. Untouched; the drop is
more three-submerge pulls (A 8, was 5).

**Deaths.** 969 in 30 (818): burrower melee 660, his melee 112, Leeching
Swarm 74 (toc10 20 at the Berserk), Penetrating Cold 56, Mandibles 33, Impale
17, Freezing Slash 13, Shadow Strike 3, scarab 1. No kills; toc18 C wiped in
P1 at 2:18; three submerges in 19, five of A's dead to the Berserk at 0.9-3.0%.

**Stop rules.** Not polished (0 clean). Failure 1 is new (Q9), so not stuck.

**Previous fix.** r13 changed no strategy code. `--p3waves`' first contact to
first pick, two-submerge pulls, wave 1 and 2 of phase 3: A 0.1 / 3.0 s (n 4
each), B 5.8 / 7.8, C 4.0 / 4.3; near 4 s where samples allow. r11 on its
third build: first phase 3 wave dead inside 45 s A 1 of 2, B 1 of 2, C 4 of 6.

**Failure: phase 1 damage (Q9).**

- His loss, medians per design, P1 / P1b: window 63 A 24.2 / 19.1, B 24.9 /
  19.4, C 27.4 / 22.5; window 62 25.6-26.7 / 20.0-20.1; window 57 (r9) 24.8-27.1
  / 21.6-21.9; CT, CU, CV 27.3-31.4 / 25.0-26.1.
- `--p1budget`, P1b medians, windows 57, 61, 62, 63: raid 13.03, 12.91, 12.75,
  12.87M; burrowers 4.44, 4.74, 4.83, 4.73M; scarabs 0.80-0.86M; him 7.69,
  7.28, 7.10, 6.99M; rest -0.02 to 0.09M (median 0.03). CT, CU, CV: raid
  14.76, 14.98, 14.91M (Deathsong 1.25, 1.23, 1.14M, 95-96% on him), burrowers
  4.46-5.04M, scarabs 0.82-1.22M.
- Same throughput, more late wave (scratch scan, deaths' last health left
  out): wave 4 taken in P1b 1.39M (r9) against 1.65-1.73M on r11; P1b's loss
  falls 2.76% per M of it (119 pulls, r -0.50;
  wave 2 in P1 3.22%, r -0.52). Per M taken while he is up the submerge takes
  1.02 (wave 2) and 0.92 (wave 4) M less of it (r -0.81, -0.82), scarabs in the
  submerge +0.08 / -0.04 and in the next phase 1 -0.06 / +0.03 M, nothing of
  the wave carried on, the next phase 1's loss rate unchanged. Seen range while
  up 0.5-2.5M, in the submerge up to 3.0M.
- Raw damage: P1 per DPS slot (median of 20 pulls per design) totals 163-167k/s
  for 18 bots, the kills' 17 bots 164k/s; P1b 150-157 against 160, the pools'
  rogues, enhancement, hunters and casters 5-15% under. Melee moving P1b 18-23%
  (kills 18%), ranged 3-6% (4%), idle 1-4%. No Blood Fury or Berserking in
  the pools (kills 10-11 and 3 a phase 1).
- The three-submerge pulls end P1c at 31.5-44.1% (median 36-37): 6-7% short,
  Deathsong's two phase 1s' worth.
- Classification: not a bug. The strategy plays phase 1's adds like the kills;
  the gap is the pools' raw damage. The one lever is when the late wave dies, a
  kill-order change: Q10.

**Change.** Reader: `--p1budget` (not in `--summary`), tests. Boss doc: DPS
row 4's reason, Known gaps (third submerges), What a trace answers. No
strategy code, no shared code.

**Q10.** In every phase 1 the wave landing 30 s before he submerges (waves 2,
4, 6) is killed while he is up as soon as it settles. Its burrowers soak a
median 1.6M of the raid's damage then, which would have gone on him: 2.8-3.2%
of his health per million. Whatever is left of that wave when he goes down dies
in the submerge, which already takes 0.5-3.0M of it with no scarabs left over
and nothing carried into the next phase 1. Should the DPS leave that wave to its
side tanks while he is up (no focus, `left` or other-side pick; still killed if
its side loses its side tank) and kill it once he submerges? Every difficulty;
in P1c it only changes pulls where the push doesn't latch, since the push
already leaves that wave. Recommended yes: up to about 4.5% more off him in each
of P1 and P1b, against the 6-7% the three-submerge pulls miss by, and A lost
five to the Berserk at 0.9-3.0%. The cost: each side tank holds two untouched
burrowers about 30 s longer and into the submerge, with 9 Expose Weakness stacks
and Shadow Strikes from 30 s on; and the submerge may not absorb a whole wave
plus scarabs every time. The alternative is to accept the pools' raw damage gap
and go back to phase 3, which needs a stuck waiver.

**Next window should show.** Same code. Three submerges stay at 14-19 of 30 and
`--p1budget` keeps the late wave at about 1.6M while he is up.

## Round 15 (build 75bd5a0f4, window 64, changed)

**Data.** `window64-anub-arak.md` (27 rows) and the report regenerated with
`--head 75bd5a0f4` (all 30: toc4-6 ran first, as `649_5_…1795877655`,
`649_4_…1795877655`, `649_6_…1795877656`); window 63's traces for the old core.
`--phases`, `--p1budget`, `--p3waves` on all 30; `--tanks`, `--dps`, `--pull`,
`--threat` on samples. Scratch scans: each bear tank's form at each emerge and
his hits until it came back, the bear's mana in the submerges, what each caster
form shift ran for, DPS target shares in the submerges.

**Deaths.** 906 in 30: burrower melee 584, his melee 148, Penetrating Cold 70,
Leeching Swarm 34, Shadow Strike 25, Impale 16, Freezing Slash 15, Mandibles
14. Kills toc1, toc4 (A), toc11 (B). Wipes in P1b toc14, toc26 (B), in P1c
toc18 (C), the rest in phase 3; three submerges in 6.

**Stop rules.** Not polished (kills A 2, B 1, C 0 of 10). Not stuck: the
failure picked is new.

**Previous fix.** r14 changed no strategy code. On the new core three submerges
fell to 6 of 30 (19) and phase 1's loss rose (State); r11, first phase 3 wave
dead inside 45 s: A 5 of 8, B 2 of 8, C 0 of 5.

**Failure: the bear main tank comes up in caster form.**

- toc26 (B) Tcrcab: `caster form` at 1:28.4, 8.5 s into the submerge (rel 13,
  out of combat: `add all loot`, `clean quest log` rows), then about 20
  `rejuvenation on party`; mana 69% at 1:40, 14% at 2:14, 6.7% at 2:26.0. He
  emerged at 2:26.4; `anubarak main tank hold boss` walked it to him (pickup
  `attack`, `drag`), `mana potion` at 2:26.9; one 49.2k melee hit at 2:30.55
  killed it, the raid dead by 3:01. toc14 (B) Tocjab the same: caster 1:23.5,
  mana 0.8% at 2:14, 47.0k at 2:29.8.
- B and C's 20 pulls (`--tanks`' new emerge list): out of form at 32 of 42
  emerges, back after a median 3.2 s (0.4-15.9) in 27, never in 5; his hits
  landed at 16 (mostly one of 33-57k); dead to them toc6 P1c +4.4 s, toc14 P1b
  +3.5, toc24 P1c +8.9, toc26 P1b +4.1, toc30 P1c +15.8 (5 hits, 125k; mana
  0.9% at the emerge, its acts the hold walk, Nature's Grasp, Barkskin,
  Healthstone). 56 caster form shifts: Rejuvenation on party 42, Mark of the
  Wild 4, a revive 2. Window 63 (old core): 37 of 49, back after a median 3.2 s
  (1.6-5.8), his hits at 8, 3 dead.
- Root cause: `AnubarakMainTankKeepsBear` (`AnubarakKite.cpp:1092`) blocked
  `caster form` only in a submerge's last 10 s, after the bear had gone caster
  and spent its mana; nothing shifts it back: the non-combat engine has no form
  node, and once he is up the hold walk (RAID+1) outranks the class `dire bear
  form` (28). A bug: the hold meant it to meet the emerge in form.

**Fix.** `AnubarakMainTankKeepsBear` holds from the pull to the end for the
druid main tank bot, except while the Anub'arak battle res picks it (never the
pickup while he is up); the block is renamed `anubarak main tank bear hold`.
New node `anubarak main tank bear form` (RAID+6.8, under the battle res, over
the hold walk): alive, unmarked, out of Bear and Dire Bear Form, it casts Dire
Bear Form, else Bear Form. Every difficulty, the same with a human anywhere.
Reader: `--tanks` lists each emerge with a living tank out of the form it held
before, when and by which act row it came back, his hits meanwhile; test. Boss
doc: node row, the bear bullet, Known gaps (new-core budget), What a trace
answers. No shared code.

**Next window should show.** `--tanks`' emerge list empty in B and C, or back
within 1-2 s by `anubarak main tank bear form`; no bear death to his melee in
a P1b or P1c's first 20 s; no P1b collapse in B.

**Q10, re-asked.** In every phase 1 the wave landing 24-24.5 s before he
submerges (waves 2, 4, 6) is killed while he is up. Should the DPS leave it to
its side tanks until he submerges (still killed if its side loses its side
tank) and kill it in the submerge? Window 64: it soaks a median 1.17M of the
raid's damage in P1 and 1.04M in P1b (old core 1.6M); each million is 2.83% of
him, so up to about 3.3% and 2.9% more off him by P1c. That would have taken 5
of the 6 three-submerge pulls (P1c ended at 31.9-36.2%) into phase 3 in P1c,
and starts phase 3 about 15-20 s earlier in the rest: the three kills started
it at 5:40-5:46, the 18 two-submerge wipes at a median 5:51, so the second
phase 3 wave (7:07) lands on him lower. The cost: the submerge already takes
1.3-2.4M of that wave plus 1.1-3.6M of scarabs (the raid deals 2.9-5.7M there,
melee without a target 28-30% of it), and some of the wave lives into the next
phase 1 in 9 of 30 P1b. Leaving the whole wave (3.0M) adds about 1.0-1.2M to
the submerge, so more of it may land beside the next phase 1's first wave, 5 s
after the emerge, and the side tanks hold two untouched burrowers at 9 Expose
Weakness stacks about 24 s longer. Recommended yes, built next round so window
65 reads the bear fix alone.

## Round 16 (build 3309198bf, window 65, changed)

**Data.** `window65-anub-arak.md` (30 valid pulls, r15's code). `--phases`,
`--tanks`, `--p1budget` (with its new late wave lines) and `--p3waves` on all
30. No scratch scans.

**Deaths.** 876 in 30: burrower melee 586, his melee 136, Penetrating Cold 79,
Leeching Swarm 29, Freezing Slash 14, Shadow Strike 13, Impale 11, Mandibles 7,
scarab 1. Kills toc7, toc25, toc19 (A, 2, 3 and 6 deaths). Wipes before phase
3: toc2, toc8 (B, in P1c after both side tanks died in P2b, toc2's first to the
spike), toc6 (C, in P2b, the DK side tank dead at 1:20). Three submerges toc16,
toc17, toc24; the rest wiped in phase 3.

**Stop rules.** Not polished (kills A 3, B 0, C 0 of 10, the rule wants 8).
Not stuck: phase 1 damage was picked in r14 (question only) and now.

**Previous fix (r15, the bear keeps bear form).** Works: `--tanks`' emerge list
is empty in all 30 (window 64: B and C out of form at 32 of 42 emerges, 5
bears dead to his hits), no tank form or stance lost while he was up, no B wipe
in P1b (window 64 2). B and C main tanks died before phase 3 only inside
collapses (toc6 1:26, toc2 5:21, toc8 5:34).

**Failure: phase 1 damage, the late wave (Q10, answered yes 2026-11-28).**

- `--p1budget`: the late wave (w2, w4, w6, landing 0:56, 3:16.5, 5:37.5, 24 s
  before each submerge) took a median 0.97M while he was up in P1 (0.49-1.68)
  and 0.98M in P1b (0.58-1.47). The new lines: the focus held it 7-17 s a
  phase 1, its last burrower died a median 30 s into the submerge (wave 2
  18.5-65.2 s), and some lived into the next phase 1 in 3 of 30 P1b and 11 of
  29 P1c. In P1c the push already leaves wave 6 (its focus 0-3.5 s in 19 of 25).
- His loss: P1 27.2-27.6%, P1b 22.1-23.2%, medians per design; at 2.83% per M
  the wave costs him about 2.7% in each. The three-submerge P1c ended at 32.6%
  (toc17), 34.6% (toc24) and 35.1% (toc16).
- Code: `GetAnubarakDpsTarget` (`AnubarakTargets.cpp:240`) takes its side's
  focus (`SideFocus`, `AnubarakBurrowers.cpp:321`) as soon as a settled
  burrower on Permafrost qualifies, he up or down; nothing reads the wave.

**Fix.** `TrackWaves` (`AnubarakTick.cpp:590`) marks a burrower late when first
seen while he is up, not in `Swarm`, with `SurfacedLeftMs` 35 s or less
(`BurrowerExit::late`). New `TrackLateWave` (`:613`), once per instance per ms
after the side tanks and waves refresh: while he is up and both side tanks are
usable (`UsableSideTank`: alive, unmarked, not holding him), the living late
burrowers first seen in this phase 1 sit in `lateLeft` (`ObsGuidSet`
`anub.lateleft`), else it empties. `LeftToSideTank` reads it beside the phase 3
leave, so neither side's focus takes one and no DPS bot picks it while he is
up; the burrower guard already zeroes any DPS action on a burrower other than
its pick. The submerge, a side tank lost, marked or holding him, or the next
phase 1 ends the leave, and the focus takes it as before; a burrower once out
stays out (review: a battle res or a new side tank brings none back, since
`SideFocus` keeps a latch it already holds). Every difficulty and
size; a human side tank counts as usable like a bot, and a player's skull still
wins. Reader: `--p1budget` prints per late wave the longest `anub.lateleft`
hold and the focus time while its phase 1 lasted, then each burrower's death by
phase (`late_wave_rows`); tests. Boss doc: DPS row 4, the late wave paragraph,
Known gaps, the key table, `--p1budget`. No shared code.

**Next window should show.** Per late wave `left` about 23-24 s and `focus`
0.0 s (more only where a side tank died); w2* and w4* taken while he is up down
from about 1.0M to the side tanks' own damage; his P1 loss near 30% and P1b
near 25-26%; three submerges 0-1; phase 3 starting about 15-20 s earlier
(two-submerge median 5:48). Costs to watch: the late wave's last death (now a
median +30 s into the submerge), burrowers living into the next phase 1 (3 of
30 P1b, 11 of 29 P1c), and side tanks first dead under a late wave before
phase 3 (4 pulls: toc6, toc8, toc15, toc18). If those rise, the next lever is
ending the leave when a side tank holding it drops low (a plan change: ask).

## Round 17 (build 8b01793b7, window 66, changed)

**Data.** `window66-anub-arak.md` (30 valid pulls, r16's code). `--phases`,
`--p1budget`, `--tanks`, `--burrowers`, `--spike`, `--spheres`, `--threat`,
`--dps`, `--p3waves`, `--p3open` and the new `--frenzy` on all 30;
`--burrowers`, `--tanks`, `--phases`, `--spike` on window 65's 30;
`postmortem.py` on all 30.
Scratch scans, folded into `--frenzy`: hit gaps by burrowers near, side tank
spacing against cross-side frenzy, frenzy per tank death.

**Deaths.** 875 in 30: burrower melee 574, his melee 131, Penetrating Cold 75,
Leeching Swarm 36, Shadow Strike 25, Mandibles 14, Impale 10, Freezing Slash
10. Kills toc19, toc22 (A, 4 and 5), toc11 (B, 22), toc15 (C, 7). Wipes before
phase 3: toc5, toc26, toc23 (B), toc10 (A, three submerges); 22 in phase 3.

**Stop rules.** Not polished (kills A 2, B 1, C 1). Not stuck: side tanks lost
before phase 3 is a new pick.

**Previous fix (r16, Q10).** The leave held: `left` 23.9-24.9 s and focus 0.0 s
in 59 of 60 late waves (toc23 w4 14.8 s, its side tank dead). Taken while he
was up: w2 0.10-0.61M (0.49-1.68), w4 0.06-0.72 (0.58-1.47). His loss, medians A
/ B / C: P1 30.4 / 29.4 / 31.6% (27.2-27.6), P1b 25.1 / 22.0 / 25.7
(22.1-23.2); B's P1b sits low in its pulls with a dead side tank or a w2
leftover (toc14 18.4, toc23 19.3). Three submerges 1 (toc10; 3). Phase 3 at a
two-submerge median 5:39.2 / 5:36.2 / 5:38.5 (5:48), 9 s, not the predicted
15-20. Costs: Expose Weakness 5+ seconds per late wave on a side tank w2 51.7 s
(40.3), w4 46.5 (35.8); late burrowers into the next phase 1, w2 7 of 30 (3),
w4 13 (11); late wave self-submerges w2 15 (9), w4 39 (26); side tanks first
dead in a submerge 7 (3), pulls losing one before phase 3 11 (10). Verdict:
works, kept; B paid for it in P2b.

**Failure: side tanks lost in the submerge under the late wave.**

- First deaths: P2b toc5 3:53.6, toc26 3:53.1, toc7 3:53.2, toc19 3:55.3, toc18
  3:53.0; P2 toc27 1:51.3, toc24 1:36.5. The second submerge's first mark lands
  at +6.6 s (3:47.6).
- `--frenzy` per death, the most burrowers near one on it over the 10 s before:
  3 in toc5, toc26, toc7, toc24, toc23 (one side tank left), 2 in toc27, 1 in
  toc18, toc19 (a 9-stack pair, 129-154k in 10 s, on `anubarak avoid spike` or
  `reach melee`). All submerge tank deaths: 15 of 20 with 2+ near.
- Four-in-one: a side tank marked at 3:47.6 (toc7 Tocbaa, toc26 Tcrcaz) hands
  its pair to the other (`anub.bside`, a marked side tank's go to the other),
  which taunts one at once (toc7 Dark Command, toc26 Taunt, `--burrowers` 3+ on
  one side tank) and dies 5.6 and 5.1 s after the mark; toc5 Tocvaz took four
  by two Righteous Defense when Tocvaa died and lasted 3.1 s. In window 65,
  the late wave partly down, the other side tank outlived 4 of 5 such marks.
- Holds: `GetAnubarakSideTankHold` (`AnubarakSideTanks.cpp:321`) faces both
  rims at the anchor, the spots' midpoint, and `SideHoldDirs`
  (`AnubarakPursuit.h:598`) turned them only while the burrowers 4 yd in on the
  rim line stood under 14 yd apart, patches under 22 yd. Burrowers stand 3 yd
  off their tank on any side (own offset toward the other tank median -2.9 yd,
  p90 -0.1). `--frenzy` over window 66, a burrower within 7 yd of each side
  tank: one of each side's within 12 yd of the other's 72 of 88 samples under
  8 yd apart, 154 of 1,353 at 8-10, 36 of 1,452 at 10-12, 8 of 1,164 at 12-14,
  5 of 20,663 past 14 (window 65 8%, 4%, 0.2%). toc24 (patches 22.4 yd apart):
  holds 8.4 yd apart all of P2, 106 of 116 samples, Toctaz dead at 1:36.
- Classification: the holds are a bug (the rule exists to keep the sides past
  Spider Frenzy's 12 and its model lets them in); the hand-off is a plan
  (Q11); the self-submerges a new tactic (Q12).

**Fix.** `GetAnubarakSideTankHold` passes the rim (7 yd) as `SideHoldDirs`'
inset, so the two holds themselves stand 14 yd apart: patches under 28 yd
apart turn (24 yd 45°, 22.4 yd 60°), 28+ unchanged. Window 66 pulls that change:
toc2, toc3, toc4, toc5, toc8, toc12, toc15, toc23, toc24 (22-28 yd, unturned
before) and toc10, toc18, toc29 (under 22, turned less before). Normal's ±12
spots (24 yd) now turn 45° every pull. Every difficulty and size; a human side
tank's hold is never walked by a bot. Native test `CloseHoldsTurnApart` checks
the rim: 30 yd unturned, 24 yd 45°, toc24's pair 60°. Reader `--frenzy` (not in
`--summary`), tests. Boss doc: Spider Frenzy's stacking, the hold rule, Known
gaps (self-submerges, four-in-one), `--frenzy`. No shared code. Review: the
turn takes R's side; held on the patch line, his side swapped the holds 61
times in window 66's phase 1s under 28 yd (toc18's side 0 walked between its
two at 3:08 and 3:16); every phase 2 he sat on R's side. Phase 3 turns alike.

**Next window should show.** In pulls whose patches latch under 28 yd apart,
`--frenzy` samples at 8-14 yd near zero and cross-side close samples under 1%
(window 66 at 8-12 yd 190 of 2,805); side tank deaths with 2+ near outside a
hand-off down; no side tank walking across its patch between mirrored holds
while he is up; no change where patches sit 28+ apart. Q10's numbers hold (P1
near 30%, three submerges 0-1).

**Q11.** While he is down, a side tank marked by the spike or dead hands its
two burrowers to the other side tank, which then holds four in one Spider
Frenzy cluster, 8 times a held pair's swings at 9 Expose Weakness stacks: in
window 66 toc7 and toc26 lost that tank 5.6 and 5.1 s after the second
submerge's first mark, toc5 3.1 s after its first side tank died, and B's
three pre-phase 3 wipes came out of it. Should the main tank, which only holds
its own scarabs while he is down, take that pair instead, held on the empty
side's patch 14+ yd from the other pair, and hand it back once its side tank is
usable or at the emerge? Recommended yes, every difficulty: it costs the main
tank Expose Weakness stacks that fall off 10 s after the pair leaves it, and
it must be back for the emerge. Phase 3 has no free tank, so its four-in-one
cascade (66 of 135 phase 3 tank deaths with 2+ near) stays.

**Q12.** A burrower off Permafrost under 80% casts Submerge (67322, 2 s,
interruptible; interrupted, it waits 16 s) and comes back at full health 31 s
later. Window 66 had 81 such in phase 3 giving back 26.3M, 27 in P2b (10.4M)
and 24 in P1c (9.0M), most 9-26 yd off their patch after a side tank's spike
dodge, rescue walk or a kite, and the late wave's rose (w4 39, was 26).
Should the Shadow Strike interrupter rota (one interrupter per casting
burrower) also take a burrower's Submerge, the side tank holding it first?
Recommended yes, every difficulty: each one caught keeps 0.2-0.6M of the raid's
damage. It acts in phase 3 too, which Q9 left: say if it should stay out of the
swarm.

## Round 18 (build e2c25d67a, window 67, changed)

**Data.** `window67-anub-arak.md` (30 valid pulls, r17's code). `--phases`,
`--frenzy`, `--p1budget`, `--burrowers`, `--tanks` and the new `--subcasts`
and `--standin` on all 30 and window 66's 30; `--scarabs` and `--healers` on
toc28 and toc7. Scratch scans, folded into `--subcasts` and `--standin`: the
Submerge casts and their outcome, 3+ burrowers on one side tank while he was
down.

**Deaths.** 937 in 30: burrower melee 637, his melee 111, Penetrating Cold 96,
Leeching Swarm 36, Mandibles 22, Shadow Strike 15, Freezing Slash 11, Impale 9.
Kill toc13 (A, 3). Wipes before phase 3: toc18 (C, 4:08, P2b), toc21 (C, 5:45,
P1c); 27 in phase 3.

**Stop rules.** Not polished (kills A 1, B 0, C 0). Not stuck: this round
builds Q11 and Q12; side tanks lost before phase 3 is picked a second time.

**Previous fix (r17).** Its target held in every composition: samples with a
burrower on each side tank and the holds under 14 yd apart A 977 to 47, B 1,095
to 8, C 1,897 to 89; one of each side's within 12 yd of the other's in them A 16
to 8, B 39 to 1, C 143 to 38; past 14 yd 10 of 25,167 (5 of 20,663). Side tank
deaths outside phase 3 A 9 to 5, B 17 to 7, C 11 to 17; tank deaths in the
submerge with 2+ near one on it 9 of 12 (15 of 20). Kills fell 4 to 1 (trend 3, 3, 4, 1), one
build. P1 and P1b flat, phase 3 at the same time. The new loss is P1c (first
side tank deaths 6, was 1): with a w4 leftover in P1c and both side tanks alive
5 of 8 pulls lost one there (window 66 0 of 6). The leftover is a w4 burrower
that went under in P2b (toc24 #333 at 13% on its DK side tank 9 yd off, back
4:53.5 as w5 landed 4:52.5); with five up one side holds three, its DK gripping
the third (toc7 4:58.2, toc25 4:59.7, toc27 4:58.2), dead 4-16 s later (toc24
444k taken, 390k healed in 12 s). In window 66 three such 3-on-one runs in P1c
lived 12-22 s (toc13, toc22, toc9); why these died isn't traced (toc25, toc27
took 8-9 heals in their last 12 s). toc28 and toc11's P1c side tanks died to
Mandibles (214k and 112k scarab in 12 s; Tcream 37 stacks in P2b). None of it
follows from the holds' spacing. Verdict: works, kept.

**Picked: Q11 and Q12, the user's answers of 2026-11-29.** Side tanks lost in
the submerge (2 picks) and the burrowers' self-submerges that seed the P1c
third.

- Four-in-one: `BurrowerOwners` (`AnubarakBurrowers.cpp`) gave a marked or dead
  side tank's pair to the other side; window 66 toc7, toc26, toc5 lost it 3-6 s
  later. 3+ on one side tank while he was down: window 67 8 runs in 7 pulls,
  45.5 s (window 66 14 in 10, 159 s).
- Self-submerge: the Shadow Strike rota never looked at 67322; kicks can't stop
  it (`Spell::EffectInterruptCast` needs PreventionType silence, 67322 has 0, no
  `SpellInfoCorrections` entry), stuns can (`Unit::SetStunned` calls `CastStop`;
  -207 has no stun). Window 67: 147 casts, 137 under, 57.5 lives back.

**Fix.** Q11: the tick latches `anub.standin` (heroic, `Submerged`, exactly
one side tank dead or marked, the main tank alive, unmarked, a tank);
`SideHolderGuid` makes the main tank that side's holder for `UsableSideTank`,
`BurrowerOwners` and `GetAnubarakBurrowerTankSide`, so it runs the side tank
pickup and hold on that side's hold. It ends at the emerge, the side tank
usable again or the main tank lost; the main tank skips the gather while a
selectable burrower is on it, so a hand-back happens at the hold. Q12:
`ComputeStrikeDuties` takes Submerge casters too; `AnubarakReadyInterrupt`
offers a Submerge caster only stuns in reach (`AnubarakSpellInReach`, moved
from the actions' `InSpellReach`), and the new `anubarak burrower casting
submerge` → `anubarak stun burrower submerge` at EMERGENCY+3.1 casts it, no
walk; the Hand reserve blocks it like the Shadow Strike interrupt. A human
main tank gets the side's job, and if it leaves the burrowers loose the
5 s human grace hands them to the bot side tank. Both run at 10 and 25, the
stand-in in heroic only, the stun in every difficulty. Reader `--subcasts`,
`--standin`, tests. Boss doc: the Submerge claim corrected, stand-in, Submerge
duty, known gaps, keys. No shared code. Review: the battle res pick
(`GetAnubarakBattleResTarget`) skips the main tank while a burrower is on it,
so B and C's bear stand-in doesn't shift out under its pair once no other
druid has Rebirth.

**Next window should show.** `--standin` spans in pulls with a side tank
marked or dead while he is down, the other side tank's peak at 2 in them, the
main tank alive through them and no main tank death within 10 s of an `emerge`
end; 3+ burrowers on one side tank while he was down well under 8 runs; side
tank deaths in the submerge under 12. `--subcasts` stunned casts in every
phase, under-share below 137 of 147 and lives back below 57.5; fewer w4
leftovers into P1c and P1c first side tank deaths under 6. P1 near 30%, P1b
near 25%.

## Round 19 (build 1c6935688, window 68, question only)

**Data.** `window68-anub-arak.md` (30 valid pulls, r18's code). `--phases`,
`--frenzy`, `--subcasts`, `--standin`, `--tanks`, `--p3waves`, `--p1budget`,
`--scarabs` and postmortem on all 30; `--subcasts`, `--standin`, `--phases`,
`--tanks` on window 67's 30; `--scarabs` on windows 64-67 and CT, CU, CV.
Scratch scans, folded into `--scarabs`: stacks by the victim's yards from the
gather and how it moved, gathered melee on scarabs out of reach, scarab lives
by their time near the gather; scratch only: stun duty holders per Submerge
cast, a victim's kite track (toc30 Tcrgai).

**Deaths.** 875 in 30: burrower melee 537, his melee 154, Penetrating Cold 80,
Leeching Swarm 36, Mandibles 29, Freezing Slash 16, Shadow Strike 14, Impale 9.
Kills toc28, toc7, toc1 (A, 1, 4, 7). Wipes: toc8 (B, P1c, 5:49), 26 in phase
3. Before the raid's first phase 3 tank death (toc8's 31 left out): Mandibles
26, burrower melee 21 (11 side tanks), Penetrating Cold 19, Impale 9.

**Stop rules.** Not polished (kills A 3, B 0, C 0 of 10). Not stuck: Mandibles is a
new pick; side tanks before phase 3 (r17, r18) not picked again.

**Previous fix (r18).** Both parts did what they target, in every composition
(State, fixes): stand-ins in 10 pulls with the main tank alive; 3+ on one side
tank while down 8 runs to 1; Submerge under 137/147 to 69/152, lives back 57.5
to 30.2. Pulls losing a side tank before phase 3 15 to 9 (A 2, B 3, C 4), P1c
first side tank deaths 6 to 4. Kills 1 to 3 (trend 3, 4, 1, 3). Verdict:
works, kept. The 54 casts under with no stun holder had no member with a stun
ready in reach.

**Picked: Mandibles in the submerge.** Rising over four builds in every
composition (`--scarabs`, a pull's raid Mandibles A 0.48 → 1.23M, B 0.64 →
1.51, C 0.94 → 1.52 from window 64 to 68), now the top killer of non-tanks
before phase 3; CT, CU, CV took 11-37 stacks a pull, the pools 62.

- Since r16 the ranged spend the submerge on the late wave (80% of their P2
  samples, toc30 `--dps`), so `GetAnubarakDpsTarget`'s branch 8 (scarabs within
  30 yd, `AnubarakTargets.cpp:320`) rarely runs and scarabs die to gathered
  melee, branch 2 (within 10 yd, `:278`).
- Gathered melee hit only scarabs in their 7.7 yd reach: `anubarak gather hold`
  blocks `reach melee` (`AnubarakDefinition.cpp:233`); 6,818 of 16,608 scarab
  target seconds out of it (window 64 8,465 of 16,257: not what rose).
- `ScarabKiteStep` (`AnubarakStands.cpp:138`) takes only steps ending farther
  from the scarab, nearest the gather among those, so a scarab arriving from
  the rim walks its victim off the gather. toc30 Tcrgai: kite east from 1:46.7
  to the rim, `none` at 1:50.715, `anubarak gather` at 1:50.818 walked it back
  through the scarab (8.4 → 1.4 yd by 1:51.5), then the kite took it past the
  gather to the far rim, a stack every 2.0 s at 4.2-6.8 yd from 1:53.0 (+0.4
  yd/s on the scarab), 28 stacks by its death at 2:25.9.
- Windows 64 → 68, submerge stacks 10+ yd off the gather 330, 520, 773, 823,
  1,040 (within 10 yd 482 → 765); scarabs spending under a quarter of their life
  within 10 yd of it lived a median 16.2, 17.5, 21.2, 21.5, 24.4 s, those
  spending a quarter to three quarters 15.0-17.6. Window 68's 1,831 submerge stacks: on a kite walk 932, standing
  546, other walks 353.
- Classification: plan change (where the victim walks, who kills scarabs).

**Change.** Reader `--scarabs`: the three reads above (`submerge_scarab_reads`),
tests. Boss doc: Known gaps (submerge scarabs off the gather), What a trace
answers. No strategy code, no shared code.

**Q13: heroic submerge scarabs.** Mandibles deaths 14 → 29 and its damage 0.69
→ 1.42M a pull over five builds, as the ranged moved to the late wave (r16) and
the victim kite keeps dragging scarabs off the gathered melee (above). Choice:
(a) while he is down in heroic, a scarab's victim within 10 yd of the gather
stands there instead of kiting, one outside walks to it, and gathered melee
may step into reach of a scarab within 10 yd of the gather; (b) ranged take a
scarab on a raid member 10+ yd off the gather before their side's burrower
focus while he is down; (c) keep. Recommended (a): it keeps r16's late wave on
the ranged and puts each scarab in the melee's reach within seconds, where now
one off the gather lives 24 s; cost: a victim at the gather takes the hits
until the melee kill it, about 3-5 stacks. (b) aims at window 64's far scarab
lives (16 s) but takes ranged off the late wave, whose leftovers seeded the P1c
side tank deaths (r18). (a) sets aside the user's call that the victim walks
away (2026-11-04, every difficulty) for the heroic submerge only; phase 1 and
normal keep the kite either way.

**Next window should show.** Same code: a second build of r18, its marks as
above; `--scarabs` near the same split.

## Round 20 (build 1c6935688, window 68, changed)

**Data.** `window68-anub-arak.md` (30 valid pulls, r18's code); window 69 pulls
r18's second build and its report is not ready. Round 19's reads stand
(history); `--scarabs` rerun on toc30 `649_57_anub-arak_1795937063` only to
check the reader.

**Deaths.** As r19: 875 in 30, burrower melee 537, his melee 154, Penetrating
Cold 80, Leeching Swarm 36, Mandibles 29 (15 pulls, first a median 4:42; 22
before phase 3), Freezing Slash 16, Shadow Strike 14, Impale 9.

**Stop rules.** Not polished (kills A 3, B 0, C 0 of 10). Not stuck: Mandibles
picked r19 (question) and now; a third pick with it still present stops it.

**Previous fix.** r19 changed no code; r18's verdict (works) stands.

**Picked: Mandibles in the submerge, built as Q13 (a).** Root cause (r19): the
kite (`ScarabKiteStep`, `AnubarakStands.cpp:139`) steps its victim away from
the scarab, so one arriving from the rim walks it off the gather; gathered
melee took only a scarab within 10 yd of themselves (DPS branch 2) and never
stepped to one (`anubarak gather hold` blocks `reach melee`,
`AnubarakDefinition.cpp:233`). Window 68: 1,831 submerge stacks, 932 on kite
walks, 1,040 10+ yd off the gather; gathered melee 6,818 of 16,608
scarab-target seconds out of reach.

**Change.**

- `GetAnubarakScarabKite` (`AnubarakStands.cpp:681`): a gathered victim
  (`AnubarakGathers` plus `GatherCentre`: heroic, he is down) never kites,
  `anub.scarabkite` `stand` within 10 yd of R, else `gather`, leaving it to the
  RAID+0.5 gather node. Determination `hold` and the `none` cases come first, as
  before.
- `AnubarakScarabVictimStands` (`:775`): a non-tank gathered bot within 10 yd of
  R with a scarab on it takes no gather walk off its slot (`anub.gather`
  `stand`); farther out the gather walk takes it to its slot.
- `GetAnubarakGatherScarab` (`:736`): a gathered melee DPS bot whose target is a
  scarab within 10 yd of R stays in its reach (`scarab` when over 6 yd off its
  slot), else steps to 1.5 yd inside `GetMeleeRange`, refused on the spike's
  danger or path or within 8.5 yd of a patch (then the plain gather).
  `AnubarakGatherAction` walks it (`reach`), re-aimed past 3 yd.
- DPS branch 2 (`GatheredMeleeScarab`, `AnubarakTargets.cpp:109`): the nearest
  scarab in melee reach or within 10 yd of R.
- `ANUBARAK_GATHER_SCARAB_REACH` 10 (`AnubarakCommon.h`).
- Reader `--scarabs`: `reach` and `scarab` count as gathered melee, the
  walking-in seconds print; `GATHER_SCARAB_YD` reads the new constant; test
  `GatheredMeleeSteppingToAScarab`.
- Boss doc: node rows, gather, branch 2, Scarabs (user call), Known gaps, trace
  table.

No shared code. Normal, phase 1 and phase 3 run as before (`GatherCentre`
needs heroic with him down); a real player only changes who stands.

**Next window should show (r20's build).** `--scarabs`: submerge stacks on a
kite walk near 0 (932 of 1,831), stacks 10+ yd off the gather well under 1,040,
gathered melee out-of-reach time under 41% with `reach` seconds present, more
scarab lives mostly near the gather and shorter; Mandibles deaths (29, 22
before phase 3) and raid Mandibles (1.42M a pull) down in every composition.
Costs to watch: standing stacks within 10 yd (3-5 a victim expected), healer
Mandibles deaths, melee Impale deaths in the submerge.

## Round 21 (build f3e80e652, window 70, question only)

**Data.** `window70-anub-arak-25h-job2.md` (30 valid pulls, r20's code),
`window69-anub-arak.md` (30, r18's second build), `window68`'s for the scarab
baseline. `--scarabs`, `--phases` on all 90; `--p1budget`, `--subcasts`,
`--tanks`, `--frenzy`, `--standin` on window 70's 30; `--dps`, `--burrowers`,
`--healers`, `--swarm` on toc4, toc5, toc29. Scratch scans: Shadow Strike casts
by cast time and burrowers near, deaths before the first phase 3 tank death
(windows 69-70), held burrowers' yards from the gather and melee targets in the
submerge, phase 3 side tank long defensives against their deaths. The extra
job on this build was still writing; left out.

**Deaths.** 875 in 30: burrower melee 521, his melee 135, Penetrating Cold 98,
Leeching Swarm 63, Shadow Strike 25, Freezing Slash 15, Mandibles 13, Impale 5.
Kills toc4, toc7 (A, 5, 5), toc11 (B, 4), toc27 (C, 29).

**Stop rules.** Not polished (kills A 2, B 1, C 1 of 10). Not stuck: Mandibles
not picked again; side tanks in the submerge asked a third time (Q14); phase 3
stuck, so Q15 asks a waiver.

**Previous fix (r20).** `--scarabs`, window 68 → 70: submerge stacks on a kite
walk 918 → 0 (A 272, B 291, C 355 → 0), 10+ yd off the gather 1,040 → 232
(A 318 → 75, B 340 → 87, C 382 → 70), all 1,805 → 1,177; gathered melee out of
reach 41 → 32% with 1,362 s walking in; raid Mandibles a pull A 1.23 → 0.92M, B
1.51 → 1.01, C 1.52 → 1.18 (window 69 1.04, 1.18, 1.32); Mandibles deaths 29 →
13 (A 7 → 4, B 8 → 6, C 14 → 3). Costs: stacks within 10 yd 765 → 945 (the
victims standing); one healer Mandibles death (toc13, phase 3); no melee
Impale death in a submerge. Verdict: works in every composition; kept.

**Shadow Strike (a fact, no failure).** 66379 makes every eligible burrower
cast at once (toc1 212.1 s: four casts, 323.6 s: five); cast times 8 / 4 / 2 /
1 / 0.5 / 0.25 s, on 5 pulls 12 of 15 8 s casts with no burrower within 12 yd
and 65 of 69 4 s casts with one. Before phase 3 7 of 370 landed (316 took 4 s);
in phase 3 22 of 230, 20 deaths, 12 of them at 2 s or less. Boss doc corrected
(Adds, Spells, Shadow Strike duty).

**Failure 1: side tanks in the submerge under the late wave (Q14).**

- Window 70: 8 tank deaths to burrowers in 5 pulls while the late wave was up
  in a submerge (toc5 Tocvaa 3:53 +12 s with a held pair, then Tocvaz holding
  three to 4:04 with the main tank marked 3:47.7-4:10.6; toc18 Tocnaz 1:33 and
  3:43; toc13 Tociam 3:59; toc15 Tockaz 3:55; toc9's stand-in bear 4:01); 7
  pulls carried 9 late burrowers into the next phase 1 (P1b toc25, toc28 2,
  toc9; P1c toc14, toc5 2, toc1, toc18).
- The late wave dies a median 19-21 s (first) and 43-44 s (last) into its
  submerge, so each side tank holds its 9-stack pair about 44 s from the
  landing. Only the ranged hit it: a gathered melee bot takes a scarab or a
  loose burrower within 10 yd, else nothing (`AnubarakTargets.cpp:310`). With
  a burrower held, gathered melee had no target in 36,284 of 86,619 samples
  (42%); the held burrowers stood a median 21.7 yd from the gather (p10 16.4,
  p90 28.4). toc4 `--dps`: melee 19.5k/s in P2b against 77.6k/s in P1b.
- Classification: plan (melee assignment and position in the submerge).

**Failure 2: phase 3 side tank long defensives (Q15).**
`AnubarakSideTankDefensiveKept` (`AnubarakSideTanks.cpp:407`) keeps a 120 s+
pick at 50%+ only in phases 1 and 2, so in phase 3 the 5-stack trigger spends
it at any health. Window 70: 55 such casts in phase 3, 25 at 50%+; under wave 6
28 (17 at 50%+), under wave 7 6, where the side tanks die. 20 of 53 first
phase 3 side tank deaths came after the tank cast one at 50%+ earlier in phase
3 (toc29 Tcrfaz Divine Protection 5:40.4 at 90%, dead 6:47.7; toc17 Tocmaz
5:40.7 at 100%, dead 6:49.9), 17 with none cast in phase 3. toc29's median
tank health sat 56-92% to 6:31. Classification: bug class of r1, inside
the stuck failure and the 2026-11-04 call's span, so a question.

**Q14.** In heroic the late wave is left to its side tanks for the 24.5 s
before he submerges and dies in the submerge, where only the ranged hit it:
the gathered melee take scarabs near the gather or nothing, idle 42% of the
time a burrower is held. Each side tank holds its 9-stack pair about 44 s; in
window 70 8 tank deaths in 5 pulls came there and 7 pulls carried late
burrowers into the next phase 1. Should two melee a side (the first two of its
`anub.dside` group) walk to their side's focus at the hold (a median 22 yd
off) while a burrower of their side is held, staying on it until their side
has none, then walk back, the rest keeping the scarabs? Recommended yes,
heroic submerge only: about twice the damage on the late wave, its pair off the
side tank 10-20 s sooner. Costs: fewer melee on scarabs (r20's gain), melee
near the tank patches when the spike is kited to one, two walks a submerge.
Alternatives: all melee, or leave it.

**Q15 (stuck waiver).** r1 keeps a heroic side tank's 120 s+ defensives
(Shield Wall, Last Stand, Divine Protection, Icebound Fortitude, Survival
Instincts, Frenzied Regeneration) while it is at 50%+ health, but only until
phase 3, so there it spends them at 5 Expose Weakness stacks whatever its
health. Window 70: 25 of 55 went at 50%+, 17 under the first wave (5:37.5),
leaving them cooling under the second (6:22.5), where the side tanks die; 20 of
53 first phase 3 side tank deaths followed one. Waive the stuck rule to keep
them at 50%+ through phase 3 too, as the main tank's r6 rule does? Recommended
yes: r1's keep worked outside phase 3 (4 of 79 at 50%+, no death with one
kept). The doubt: r13 found the kills' side tanks had theirs cooling at the
second wave as well, so it may not turn wipes into kills.

**Next window should show.** Same code (question only): a second build of r20,
its `--scarabs` near window 70's.

## Round 22 (build f3e80e652, window 70, changed)

**Data.** No new window: `window70-anub-arak-25h-job2.md` (30 valid pulls,
r20's code) as in r21. New `--sidemelee` on all 30; `--tanks` on toc29; a
scratch scan of each side's focus and melee stand over its held span.

**Deaths.** As r21: 875 in 30, burrower melee 521, his melee 135, Penetrating
Cold 98, Leeching Swarm 63, Shadow Strike 25, Freezing Slash 15, Mandibles 13,
Impale 5. Kills toc4, toc7 (A), toc11 (B), toc27 (C).

**Stop rules.** Not polished (kills A 2, B 1, C 1). Not stuck: this round
builds the user's Q14 and Q15. Failure 2 is now picked a third time (r17, r18,
r22), so it is stuck at r23 if still present; failure 1 runs under Q15's waiver.

**Previous fix.** r21 changed nothing; r20's verdict (works) stands.

**Failure 2: side tanks in the submerge under the late wave (Q14).**

- `--sidemelee` baseline, window 70, per submerge and side whose tank held a
  burrower (A 40, B 42, C 40 rows): the first two melee of the side's
  `anub.dside` group stood within 6 yd of a side burrower 1 / 3 / 2% of the
  held span, at the gather 89 / 87 / 88%; 91 / 85 / 89% of their 0.26-0.32M a
  row went on scarabs. The side's last burrower died a median 39.0 / 41.8 /
  42.6 s into the submerge; 5 / 3 / 2 burrowers were carried into phase 1; 2 /
  3 / 4 side holder deaths came in submerges.
- Scratch: over those spans a side focus was latched in 17,696 of 21,029
  samples (84%), a melee stand (4.5 yd off it, 8 off every patch) existed in
  14,096 of them (80%), flipping a median twice a span.
- Built (`AnubarakBurrowers.cpp:389` `TrackSideMelee`, from `RefreshDpsFocus`):
  heroic, while he is down, a side latches (`sideMeleeOn`) once a burrower it
  owns (`BurrowerOwners`) is held by its `SideHolderGuid` (stand-in included),
  until it owns none; its first two living melee bots by guid of `anub.dside`
  go into `anub.sidemelee` (an ObsGuidSet). `AnubarakSideMeleeFocus`
  (`AnubarakTargets.cpp:265`): an unmarked holder gets its side's focus if it
  is alive, selectable, has a stand (`MeleeReachesBurrower`) and the bot is not
  threat capped on it. `GatherState` (`AnubarakStands.cpp:212`) leaves such a
  bot out of the gather unless a scarab is on it within 15 yd (Q13 a: a victim
  outside R walks to it); `GetAnubarakDpsTarget` picks it after `loose`
  (`anub.dps` `side`) and notes `anub.gather` `side`, so the reader's gather
  centre drops it. No focus with a stand, or capped: it gathers until one
  returns. A dead one of the two is replaced by the next melee bot; a marked
  one keeps its slot and kites.
- Reader: `--sidemelee` (`side_melee_rows`, test `SideMeleeInTheSubmerge`),
  reading `anub.sidemelee` or, on older traces, the first two melee of the
  group. Boss doc: Side melee paragraph, gather, Known gaps, trace table.
- Review: no heroic submerge DPS used `anubarak melee burrower stand` before,
  and unlike the gather walk it had no spike guard (the dodge hold doesn't
  block it). Its trigger now skips a dodge-held bot and the walk waits
  (`anub.mstand` `wait`) while its way crosses the spike's track. Window 70's
  9 holder deaths in submerges came +2.7 to +37.9 s in (median +17.6), so
  the early ones (+2.7, +12-15 s) likely stay.

**Failure 1: phase 3 side tank long defensives (Q15).** r21's read: 25 of 55
went at 50%+ in phase 3, 20 of 53 first phase 3 side tank deaths after one.
Built: `AnubarakSideTankDefensiveKept` (`AnubarakSideTanks.cpp:398`) drops its
phase gate, so heroic keeps a 120 s+ pick at 50%+ in `Swarm` too. `--tanks`
prints the phase 3 count (`swarm_long_defensive_rows`; toc29 1 of 2).

Both heroic only, at 10 and 25. A real player changes only who holds: a human
side tank holds by guid, a human melee is outside `anub.dside`. No shared code.

**Next window should show.** `--sidemelee`: the duty melee within 6 yd of a
side burrower well over half the held span (1-3% before), most of their damage
on burrowers, the last side burrower dead before a median 30 s into the
submerge (39-43 s), fewer carried (10) and fewer holder deaths in submerges
(9); walks per row low (flipping stands would show there). `--tanks`: phase 3
side tank long defensives at 50%+ near 0 (25 of 55), phase 3 side tank deaths
with one kept absent. Costs: Mandibles deaths and scarab lives near the gather
(`--scarabs`, 13 deaths), melee Impale or Shadow Strike deaths in the submerge.

## Round 23 (build 253ef11e8, window 73, stuck)

**Data.** `window73-anub-arak-25h-job2.md` (30 valid pulls, r22's code),
`window72-anub-arak.md` (30, r20's third build) as the baseline. `--sidemelee`,
`--tanks`, `--phases`, `--p3open` on all 60; `--frenzy`, `--healers` toc26.
Scratch scans: the duty melee's `anub.dps` picks against the side focus latch
and the focus's yards from its patch centre over held spans (6 pulls), tank
max health per slot (window 73). The extra job on this build (instances
100-119) was still writing; left out.

**Deaths.** 853 in 30: burrower melee 548, his melee 114, Penetrating Cold 101,
Leeching Swarm 35, Shadow Strike 16, Freezing Slash 15, Impale 13, Mandibles 11.
Kills toc16, toc1, toc28 (A, 1, 7, 6), toc26 (B, 8). Wipes toc24 in P1b, toc12
in P1c (C), 24 in phase 3.

**Stop rules.** Not polished (kills A 3, B 1, C 0 of 10). Stuck: failure 2 was
picked r17, r18, r22 and is still present (holder deaths in submerges 9 / 11 /
10, windows 70 / 72 / 73); failure 1 stuck since r10. No strategy change; Q16.

**Previous fixes (r22).**

- Q14, `--sidemelee` A / B / C (42 / 40 / 38 rows; window 72 in brackets): the
  duty melee within 6 yd of a side burrower a median 42 / 51 / 39% of the held
  span (0 / 0 / 0), at R 44 / 35 / 40% (93 / 91 / 86), 70 / 93 / 66% of their
  damage on burrowers (0); the last side burrower dead a median 33.0 / 33.9 /
  36.2 s into the submerge (38.7 / 38.6 / 44.4); carried 4 / 0 / 4 (2 / 1 /
  9); holder deaths in submerges 2 / 2 / 6 (1 / 0 / 10); 4 walks a row.
  Costs: Mandibles 11 deaths (9), Impale 13 (10, 2 of them melee), Shadow
  Strike 16 (17). Verdict: works on its mechanic, not on the deaths; kept.
- 7 rows under 5% on (toc11 twice, toc13, toc17, toc19, toc20, toc22): the
  side focus latched, the duty bots picked `none` or a scarab at R. The focus
  stood a median 1.3-3.3 yd from its patch centre, under 3.5 yd 86-100% of the
  span (rows over 50% on: 4.2 yd), where no stand 4.5 yd off it clears the 8
  yd patch clearance (`MeleeBurrowerStand`, `AnubarakTargets.cpp:164`;
  `ANUBARAK_MELEE_PATCH_CLEARANCE`, `AnubarakCommon.h:67`). Failure 12.
- Q15, `--tanks`: side tank long defensives in phase 3 at 50%+ 7 of 52 (39 of
  56; window 70 25 of 55): A 4 of 18, B 1 of 23, C 2 of 11, five at 0-2
  stacks. First phase 3 side tank death a median 108 / 79 / 62 s into phase 3
  (85 / 66 / 71); two phase 3 side tank deaths with `kept` last (toc7, toc13).
  Verdict: works, kills flat; kept.

**Failure 2 read (stuck).**

- Windows 72-73: 24 side tanks died to burrowers under the late wave, 16 in the
  submerge (+3.5 to +25 s), 8 while he was up (the wave's +14 to +24 s): C's DK
  `az` 15, A's DK `am` 2, paladins 6, B's warrior 1. Max health matches (C's DK
  55-58k, A's 54-58k); C's healers have no holy paladin.
- Each took 83-194k from burrowers in 12 s against 50-140k healed, healers in
  range (toc26 `--healers`), a held pair at 9 stacks (toc26 `--frenzy` most 1
  near, load 4.0).
- The new `--tanks` lines: side tank long defensives before phase 3 fell on
  phase 1's early wave 93, its late wave 27, a submerge 28 (window 72 73 / 32 /
  37), most under 50%. 23 of the 24 had theirs cooling, the last spent on
  that phase 1's early wave in 14, the late wave in 6, a submerge in 3; window
  72 toc10 Toceam fell from 100% in under 6 s with Icebound Fortitude kept.
- 8 of the 24 are a tank dying again in the same submerge after a soulstone
  or battle res (review): per tank, 16 died, 9 C's DK, 15 cooling, the last
  spent on the early wave in 9, the late wave in 4, a submerge in 2.
- So r1's keep at 50%+ lets the early wave, which the focus kills while he is
  up, spend them, and the late pair each side tank holds 40-60 s meets them
  cooling. Plan (defensive timing, r1's user call) under a stuck failure: Q16.
- Cost side: side tanks died under an early wave 13 times in 6 pulls over the
  two windows, most inside collapses (toc24, toc22).

**Change.** None to the strategy. Reader: `--tanks` prints the side tanks'
long defensives before phase 3 by where they fell and each side tank death then
by where its last fell (`defensive_slot`, `side_defensive_slots`; test). Boss
doc: Side melee result and stand gap, RAID+6.5's Q15 result, Known gaps (late
wave deaths), `--tanks`. No shared code.

**Q16 (stuck waiver, failure 2).** Heroic side tanks hold phase 1's late wave
from its landing into the submerge (Q10), a 9-stack pair for 40-60 s. r17
(holds apart), r18 (stand-in, Submerge stuns) and r22 (side melee) left their
deaths there at 9-11 a window. In windows 72-73, 16 side tanks died to
burrowers under it (8 more deaths after a soulstone or battle res), 9 of them
C's blood DK; 15 had their 120 s+ defensives cooling, the last spent on that
phase 1's early wave in 9, since r1 keeps them only at 50%+ and the early wave
takes the tank under that. Options:
(a) heroic side tanks keep their 120 s+ defensives through each phase 1's early
wave unless under an emergency line (start at 35%), so they are ready for the
late wave; (b) end Q10's leave once the late wave's side tank drops under 50%
(r17 set it aside while the deaths sat in the submerge; 8 of the 16 now come
while he is up), which costs part of Q10's phase 1 damage on him; (c) accept
failure 2 as Q10's price; (d) leave failure 2 and work failure 3 (non-tanks
dying in phase 3 before its first tank death, 29-41 a window), which needs a go
since Q9 left phase 3. Recommended (a) for one build: it costs him nothing and
targets the gap in 9 of 16 side tanks. Risk: a side tank dying under an early
wave (13 in two windows). Heroic only, 10 and 25; a human side tank's buttons stay
its own.

**Next window should show.** Same strategy (stuck): a second build of r22, its
`--sidemelee` and `--tanks` near window 73's. With Q16 (a) built: early wave
long defensives (93) down to emergencies, late wave deaths with the last spent
on the early wave (14 in two windows) near 0, late wave deaths (24) down;
early wave side tank deaths (13 in 6 pulls) not up.

## Round 24 (build c05038f7a, window 75, changed)

**Data.** `window75-anub-arak.md` (30 valid pulls, r22's second build; r23
changed reads only), `window73-anub-arak-25h-job2.md` (30, r22's first build)
as the baseline. On all 60 the side melee rows (`side_melee_rows`), `--tanks`'
defensive rows, slots and tank deaths, `p3_opener`, the wipe phase. Scratch
scans only; no single pull dug further.

**Deaths.** 827 in 30: burrower melee 507, his melee 159, Penetrating Cold 70,
Leeching Swarm 39, Shadow Strike 21, Freezing Slash 12, Impale 11, Mandibles 8.
Kills toc28, toc1, toc4, toc19 (A, 0, 1, 2, 28), toc11 (B, 31), toc12, toc27
(C, 5, 20). Wipes: 22 in phase 3, toc25 (A) in P2d (side tanks dead in P2, P2c,
P1d, P2d; 26 deaths in P1d-P2d). Early deaths: toc8 a healer to Shadow Strike
at 0:33 and its side tank at 1:16, toc22 a melee to his melee at 0:35.

**Stop rules.** Not polished (clean A 3, B 0, C 1 of 10). Failure 2 is stuck
(r17, r18, r22), its waiver Q16 (a) answered yes for one build: built here.
Failure 1 stays under Q9.

**Previous fixes (r22, second build; window 73 in brackets).**

- Q14, side melee A / B / C (43 / 40 / 40 held rows): on a side burrower a
  median 58 / 42 / 57% of the held span (42 / 51 / 39), at the gather 14 / 30 /
  22% (44 / 35 / 40), burrowers 88 / 77 / 95% of their damage (69 / 93 / 65);
  the last side burrower dead a median 32.2 / 34.3 / 31.5 s into the submerge
  (33.0 / 33.9 / 36.2); sides carrying burrowers into phase 1 5 / 2 / 1 (2 / 0
  / 3); holder deaths in submerges 9 / 2 / 2 (2 / 2 / 6). Verdict: holds on its
  mechanic, holder deaths 13 (10) not down; kept.
- Q15, phase 3 side tank long defensives at 50%+: 9 of 56 (7 of 52). First
  phase 3 side tank death a median 46 / 66 / 71 s in (108 / 79 / 62; window 72
  85 / 66 / 71): A earlier on one build, B and C within the trend; non-tanks
  dead in phase 3 before its first tank death 13 (41). Verdict: works on its
  mechanic, no regression called; kept.

**Failure 2 (Q16 a).**

- Side tank long defensives before phase 3 by where they fell: early 92, late
  28, submerge 24 (window 73 93 / 27 / 28). The early ones by health at the
  cast: 72 at 35-50%, 1 at 50%+, 19 under 35% (window 73 70 / 1 / 22).
- Who cast the early ones (the OK act row at the cast): the encounter's
  `anubarak side tank defensive` 78 (64 at 35-50%: under r1's 50% line it is
  not kept), the class nodes 11 (Icebound Fortitude 9, `GenericDKStrategy.cpp:68`
  "low health"; Last Stand, Divine Protection 1 each), 3 unattributed. So the
  keep needs both the encounter's line (`AnubarakSideTankDefensiveKept`,
  `AnubarakSideTanks.cpp`) and a block on the class nodes, which fire under 45%
  (`TankWarriorStrategy.cpp:235` Shield Wall too), inside the new 35-50% band.
- Side tank deaths before phase 3: 16 (window 73 19); by where: submerge 11,
  late 2, early 3 (9 / 3 / 7); by where the last long one fell: early 11, late
  3, submerge 2 (13 / 6 / 0). Of the 13 under the late wave or in the submerge,
  9 had spent the last on the early wave (window 73 8 of 12). Counting each
  tank's first death only (the rest follow a soulstone or battle res, toc20
  Tocpaa's 0.3 s after): 5 of 8 in both windows (review). C's DK `az` 3 of
  the 16 (toc18, toc30 twice), A's DK `am` 4 (toc19, toc25 twice each).

**Change (Q16 a).** Heroic, a side tank's 120 s+ defensive is kept at 35%+ in
`Surface` until that phase 1's late wave lands, 50%+ elsewhere as before:
`AnubarakSideTankKeepsLongDefensives` (`AnubarakSideTanks.cpp`) feeds
`AnubarakSideTankDefensiveKept` (note `kept early` at 35-50%) and the new block
`anubarak side tank defensive keep` on the six long buttons' class nodes
(`AnubarakDefinition.cpp`). The late wave is the phase's last wave first seen
with 35 s or less left (`AnubarakLateWaveLanded`, `AnubarakCommon.cpp`;
`ANUBARAK_LATE_WAVE_LEFT_MS` moved from `AnubarakTick.cpp` to
`AnubarakCommon.h`). A bear side tank's Frenzied Regeneration class node (under
65%) is now blocked at 50%+ too, as the main tank's is; no test roster has one.
Normal and a human side tank unchanged. Reader: `--tanks` prints the early ones
at 35%+ and side tank deaths before phase 3 by where they fell, and the new
block's vetoes (`early_kept_rows`, `side_death_slots`; test). Boss doc:
RAID+6.5's keep, the `defensive` key, the last-phase-1 gap, `--tanks`. No
shared code.

**Next window should show.** `--tanks`: early ones at 35%+ (73) near 0, early
long casts (92) down to the emergencies (about 20), `anubarak side tank
defensive keep` vetoes on Icebound Fortitude and Shield Wall, `kept early`
rows; side tank deaths under the late wave or in the submerge (13) down, those
with the last spent on the early wave (9; 5 of 8 tanks) near 0; early wave
side tank deaths (3, window 73 7) not up, none with `kept early` as the last
verdict.

## Round 25 (build 1bab554cb, window 78, question only)

**Data.** `window78-anub-arak-25h-job2.md` (30 valid pulls, r24's build),
`window75-anub-arak.md` (30, baseline). `--tanks`, `--burrowers`, `--frenzy`,
`--p3open`, `--p3waves`, `--swarm` on all 30; `--tanks` on window 75's; CT,
CU, CV. Scratch: keep rows and vetoes before each tank death, his phase 3
target, toc15 P1c positions.

**Deaths.** 859 in 30: burrower melee 572, his melee 133, Penetrating Cold 75,
Leeching Swarm 31, Shadow Strike 21, Mandibles 11, Freezing Slash 8, Impale 7,
scarab 1. Kills toc7, toc13, toc16 (A, 0, 2, 15), toc21 (C, 10). Wipes: 23 in
phase 3 (his health at the end 1.6-17.5%: toc30 1.6, toc20 1.9, toc28 2.0,
toc1 2.1, toc8 2.6, toc3 4.2, five at 5.9-6.3); toc2 (B) P2b 4:20, toc6 (C)
P1c 5:29, toc14 (B) P2c 6:20. Early deaths: toc22 two melee to his melee at
0:14-0:17, toc9 a melee to Shadow Strike at 0:33.

**Stop rules.** Not polished (clean A 2, B 0, C 0). Failure 1 stays stuck
under Q9; failure 2 under Q16's waiver, now judged.

**Previous fix (Q16 a, r24), window 75 in brackets.**

- Side tank long defensives on a phase 1's early wave A / B / C 4 / 14 / 9
  (36 / 29 / 27), at 35%+ 0 / 0 / 0 (26 / 22 / 25); late wave 61 (28),
  submerge 30 (24). `anubarak side tank defensive keep` vetoed Icebound
  Fortitude and Shield Wall in every pull.
- Side tank deaths before phase 3 A 2 / B 9 / C 9 (8 / 4 / 4); under the late
  wave or in the submerge 2 / 7 / 1 (7 / 3 / 3), none with the last spent on
  the early wave (6 / 2 / 3).
- Early wave side tank deaths 10 (3): toc6 5, toc15 2, toc14 2, toc9 1. None
  had a long one ready or `kept early` in its last 12 s (scratch over keep
  notes, vetoes and act verdicts: Divine Protection, Icebound Fortitude and
  Shield Wall IMPOSSIBLE, cooling). toc6, toc14, toc15 had 5+ burrowers on
  the tank; toc9 Tocdaz (C's DK) died at 2:42 with Icebound Fortitude spent at
  P2's start 83 s before: a late wave cast leaves the next early wave without
  one, the cost of the 120 s cycle.
- Phase 3: first side tank deaths by wave after `Swarm` (before / first /
  second / later) 1 / 7 / 32 / 10 (7 / 17 / 21 / 7); first one a median 79 /
  82 / 78 s in where one died (46 / 66 / 70).
- Kills A 3, B 0, C 1 (4 / 1 / 2), inside the eight-build band.
- Verdict: works on its mechanic in all three, and moved phase 3's first side
  tank deaths a wave later; B's and C's pre-phase 3 rise sits in collapse
  pulls with 5+ burrowers on a tank. Kept.

**Failure: phase 3 tank deaths (stuck, Q9).**

- Kills against wipes: the first phase 3 side tank death 107-139 s in or none
  (toc7) against 7-95 s in 20 of 23 wipes (toc29, toc25, toc5 107-138 s, him
  6-14% at the end).
- Damage is not the gap: his health at the 7:07.5 wave pools 2.3-19.4%, CT
  9.4, CU 15.4, CV 10.9; the swarm 5.5-7.8M in the kills, 3.9-6.9M in the
  pools' phase 3s over 100 s; per 5 s heals onto tanks about 60-270k in both
  (`--swarm`).
- Side tank long defensives in phase 3 by wave after `Swarm` (new `--tanks`
  line), all / at 35-50%: before 25 / 16, first 22 / 20, second 7 / 2, later
  3 / 2. Most first phase 3 side tank deaths had their long ones cooling,
  cast 50-100 s before (34 of 50; toc28 Tcream Icebound Fortitude 5:47 at
  41%, dead 6:44; toc30 Tcrgaa Divine Protection 5:52 at 41%, dead 6:50.7).
  The second wave goes by count, not clock: 20 of 31 under 6:22.5 in the 17
  pulls in phase 3 before 5:37.5, 12 of 19 under 7:07.5 in the 10 after.
- CT and CU, in phase 3 from 5:43.3 and 5:47.7: Bulwark's Divine Protection
  6:51.2 at 51% and 6:39.8 at 72%, under their first wave (6:22.5), with 90 s
  between casts (the pools' paladins about 120 s); CT's side tanks lived,
  CU's DK died 6:43 and the raid held.
- The main tank died first in 9 of 26 phase 3s; Anub'arak then took a side
  tank holding burrowers (toc8 Toccaz +78 s, toc12 Tocgaa +79 s).
- Classification: plan change (defensive timing, r1's and Q15's user calls)
  inside a stuck failure: Q17.

**Side merge and carried waves (read, not fixed).** toc15 P1c: spots (792.0,
143.6) and (764.5, 130.0), 30.7 yd apart; the early wave went to healers,
Tockaa (side 0) walked 30 yd and held its pair at (762, 127-134) beside side
1's spot, its `anubarak assist tank hold burrower` moves home waiting (`r`
`wait`, 1.3-4.4 s) behind `reach melee` moves 299.0-303.9 s; both side tanks
dead at 305.7 and 306.7. toc14 merged from P2 (50 of 85). toc6: P1b's late
wave, 3 of 4 back to full in P2b, met P1c's early wave. One build: no bug or
regression called.

**Change.** Reader only: `--tanks` prints a side tank's phase 3 long
defensives by the wave after `Swarm` they fell under, all and at 35-50%, and
each side tank's first phase 3 death by that wave (`swarm_slot`,
`swarm_defensive_slots`; test). Boss doc: RAID+6.5's Q16 result, Known gaps
(phase 3's second wave), `--tanks`. No strategy code, no shared code.

**Q17 (stuck waiver inside Q9's span, failure 1).** Kills stay at A 2-4, B
0-1, C 0-2 and no bug fix moves them: phase 3 damage matches the kills, and a
raid lives or dies on its side tanks lasting the second phase 3 wave. 32 of 50
first phase 3 side tank deaths fall there, most with the long defensives
spent on the first wave at 35-50% (36 of 47 casts before the second landing),
since Q15 keeps them only at 50%+. Options: (a) heroic side tanks keep their
120 s+ defensives at 35%+ in `Swarm` until its second wave lands, Q16 (a)'s
line one wave on, so they're ready there; (b) leave phase 3 as Q9 says and
accept the plateau. The kills don't back (a): in phase 3 after 5:37.5, their
Bulwark spent his under their first wave at 51% and 72%, which Q15 already
keeps. Recommended (a) for one build: it costs him nothing, and Q16 (a) did
the same in phase 1 and moved these deaths a wave later. Risk: first-wave
deaths (7, window 75 17) back up. Heroic only, 10 and 25; a human side
tank's buttons stay its own.

**Next window should show.** Same strategy code (an extra job on 1bab554cb
may run): `--tanks`' new line near 1 / 7 / 32 / 10 first deaths. With Q17 (a)
built: phase 3 long casts at 35-50% before the second landing (36) near the
emergencies, first phase 3 side tank deaths under the second wave (32) down,
under the first (7) not above window 75's 17, the first one later than 79 /
82 / 78 s.

## Round 26 (build 1bab554cb, window 78, changed)

**Data.** `window78-anub-arak-25h-job2.md` (30 pulls, r24's build) and
`window78-anub-arak-25h-job4.md` (39 more on it): 69 pulls, same strategy
code. `--tanks` on all 69 (scratch sum of its phase 1 and phase 3 slot
lines), `--summary` on all 69 for phase 3 reached, `--tanks` death rows on
toc9 (C, `649_74`).

**Deaths (69).** Burrower melee 1309, his melee 285, Penetrating Cold 178,
Leeching Swarm 75, Shadow Strike 52, Freezing Slash 36, Mandibles 30, Impale
17, scarab 4. Clean/kills A 5/9 of 21, B 0/0 of 23, C 0/1 of 25. Wipes
before phase 3: B toc2, toc14; C toc6, toc15, toc3, toc18, toc27 (job4's
two-pull pools). The rest wiped in phase 3.

**Stop rules.** Not polished. Failure 1 stuck under Q9; Q17's waiver lets
this round build (a).

**Previous fix.** r25 changed the reader only. Q16 (a) (r24) over all 69:
side tank long casts on a phase 1's early wave 75 (A 11 / B 35 / C 29), none
at 35%+; late wave 122, submerge 72. Side tank deaths before phase 3 by where
they fell: early 23, late 9, submerge 20; by where the last long one fell:
early 10, late 30, submerge 9, none 3. Verdict unchanged: works on its
mechanic. C carries 37 of the 52 (19 under an early wave, 21 with the last
spent on a late wave) and 5 of the 7 pre-phase 3 wipes, against window 75's
4 in 10 pulls: Q16's cost (a late wave cast still cooling at the next early
wave) or collapse pulls; one build, so watched, not called.

**Failure: side tanks die under phase 3's second wave (failure 1, Q17 a).**
Over 69 pulls, side tank long casts in phase 3 by wave after `Swarm`
(before / first / second / later) 54 / 45 / 18 / 7, at 35-50% 34 / 39 / 10 /
4; first phase 3 side tank deaths 8 / 26 / 63 / 17. job4's 39 alone 7 / 19 /
31 / 7: the first wave's share (30%) above job2's (14%), near window 75's
(33%). Cause (r25): Q15 keeps them only at 50%+, so 73 of the 99 cast before
the second landing went at 35-50% and are cooling under it (r25: 34 of 50
first deaths had theirs cast 50-100 s before; job4's toc9 Tocdaz cast
Icebound Fortitude at 41% at 5:49.0, before the first landing at 6:23.1, and
died under it at 6:47.2 with it cooling). Plan change, answered (a).

**Change.**

- `AnubarakSideTanks.cpp` `SideTankKeepsToLowLine`: in `Swarm` the 35% line
  holds while `anub.wave` is under `swarmWave` +
  `ANUBARAK_SIDE_SWARM_KEEP_WAVES` (2), then Q15's 50%. `swarmWave` is
  `anub.wave` at the swarm flip (`AnubarakTick.cpp`), read before that tick's
  `TrackWaves`, so a wave landing in that tick counts after `Swarm`, as the
  reader's `swarm_slot` does.
- `AnubarakSideTankDefensiveKept` notes `kept swarm` for a hold under 50% in
  `Swarm`. `anubarak side tank defensive keep` blocks the class nodes on the
  same line.
- Review: `GetAnubarakColdSelfSave` (`AnubarakHealing.cpp`) skips a save
  the keep holds (`AnubarakSideTankKeepsDefensive`). The EMERGENCY+2 Cold
  save cast 16 of window 78's 19 phase 3 side tank long casts at 50%+, all
  Divine Protection (13 of the 99 before the second landing), past Q15's
  keep too; toc9 Tocdaa's at 100% at 5:41.5 was cooling at its 6:54.8
  death. Of the 99, RAID+6.5 cast 66 and class nodes 12 (both gated by
  the keep), 8 have no act row within 300 ms.
- Heroic only, 10 and 25; it blocks bot actions, so a human side tank's
  buttons stay its own. No shared code, no reader change.
- Boss doc: RAID+6.5, its Known gap, the `defensive` key, EMERGENCY+2.

**Next window should show.** `kept swarm` rows in phase 3; `--tanks`' phase
3 casts at 35-50% before the second landing (before + first: 73 of 99) near
0, casts under the second (18) up, none from `anubarak penetrating cold self
save` while kept; first phase 3 side tank deaths under the
second wave (63 of 114) down, under the first (26 of 114) not above window
75's share (17 of 52), and none with `kept swarm` as the last verdict while
a long one was ready. Kills don't judge it.

## Round 27 (build 314ce38e2, window 80, changed)

**Data.** `window80-anub-arak.md` (30 valid pulls, r26's build). `--tanks`,
`--summary`, `--phases`, `--swarm`, `--healers` on all 30 (scratch sums of
`--tanks`' phase 3 slot lines, of `--swarm`'s first ten 5 s rows, of the
summaries' wave tank deaths; `kept swarm` rows counted in the traces).

**Deaths (30).** Burrower melee 551, his melee 180 (6.0 a pull, windows 75-78
3.8-5.3), Penetrating Cold 93, Leeching Swarm 48, Freezing Slash 20, Shadow
Strike 13, Impale 9, Mandibles 8. Clean/kills A 1/1, B 0/0, C 0/0. Wipes
before phase 3: toc28 (A, third submerge, 30 burrower deaths 5:09-6:04). The
rest wiped in phase 3, the first tank death 6:04-8:13, but in toc5, toc8,
toc9, toc18 a side tank's within 10 s of phase 3.

**Stop rules.** Not polished. Failure 1 stuck under Q9; Q17's grant was one
build. Kills unmoved for ten builds: stuck, Q18.

**Previous fix (Q17 a): did not help, backed out.** It held what it targeted:
94 `kept swarm` rows; phase 3 side tank long casts at 35-50% before the second
landing 1 of 45 (window 78 73 of 99), at 50%+ 0 of 57 (19 of 124). But the
tanks cast moments later under 35%, still before that landing: 45 of 57 (79%,
window 78 99 of 124, 80%), under the second wave 8 (18 in 69 pulls). First
phase 3 side tank deaths before / first / second / later: A 0 / 2 / 8 / 6, B
2 / 6 / 10 / 2, C 2 / 1 / 16 / 0; all 4 / 9 / 34 / 8, the second's share
62% (window 78 55%), the first's 16% (23%). No death had a `kept` verdict
last. The first phase 3 side tank death a median 105 / 69 / 70 s in for A /
B / C (window 78's first 30: 79 / 82 / 78). The grant's one build is spent,
so backed out.

**Failure: phase 3 tank collapse (failure 1, stuck).** Same as r25-r26 by
wave. New, by roster (window 80, the first 50 s of phase 3 from `--swarm`):

| | A | B | C |
|---|---|---|---|
| healer bot heals per 5 s, all / tanks | 222k / 135k | 211k / 145k | 177k / 109k |
| swarm on tanks per 5 s | 109k | 109k | 101k |
| his loss in those 50 s | 9.5% | 9.6% | 11.6% |
| tank on him, median first death | 7:29 (warrior, toc13 lived) | 6:52 (bear) | 6:33 (bear) |
| on him first of the tanks | 5 of 9 | 2 of 10 | 7 of 10 |

The tank on him spends Survival Instincts, Frenzied Regeneration and
Barkskin (bear) or Last Stand and Shield Wall (warrior) 5:20-6:00 in every
pull (`--tanks` defensive rows); its deaths take 70-188k in 12 s against
39-153k healed (toc3 Toczab 163k / 99k, toc12 Tocgab 119k / 92k). B's
warrior side tank (`aa`) died first of the tanks in 6 of 10 (toc2, toc5,
toc8, toc20, toc23, toc29), B's bear on him 2. A, with the user's healer set
and a plate tank on him, kills 17 of 51 over four builds; B and C 3 each.

**Change.** Back out Q17 (a), keep r26's Cold save skip:

- `AnubarakSideTanks.cpp`: `SideTankEarlyWave` again (Surface before the late
  wave), the `Swarm` branch gone; `AnubarakSideTankDefensiveKept` notes `kept
  early` under 50%, else `kept`.
- `swarmWave` (`AnubarakState.h`, `AnubarakTick.cpp`) and
  `ANUBARAK_SIDE_SWARM_KEEP_WAVES` (`AnubarakCommon.h`) removed.
- `AnubarakSideTankKeepsDefensive` and its use in `GetAnubarakColdSelfSave`
  stay: they enforce Q15's 50% line, which the Cold save broke.
- Boss doc: RAID+6.5 (the tried line with window 80's result, the Cold
  skip's), the `defensive` key, Known gaps (the roster split). Heroic only, no
  shared code, no reader change.

**Next window should show.** r24's strategy plus the Cold skip: no `kept
swarm` rows; phase 3 side tank long casts at 35-50% before the second landing
back near window 78's share (73 of 99), at 50%+ still near 0; first phase 3
side tank deaths near window 78's 8 / 26 / 63 / 17 split; kills about r24's
(A 2-4, B 0-1, C 0-2 per 10).

**Q18 (plan change; the boss is stuck).** For ten builds kills sat at A 1-4,
B 0-1, C 0-2 of 10, and no strategy fix moves them: phase 3 damage matches
the kills, and each raid dies when its three tanks run out of long
defensives about a minute into Leeching Swarm. The fixes left in the
strategy only move when a cooldown is pressed (Q15, Q16, Q17), not how much
the tanks can survive. What moves it is the healing and tank budget, a roster
call:

- (a) A fifth healer at 25H for this boss: DC's `totc-anubarak` scenario takes
  each roster's fifth healer in for a DPS (C gets the holy paladin it lacks,
  A a holy priest, B a resto druid). C heals 20% less than A and B and its
  bear on him dies first; the user's own kills had C's tanks with A's healer
  set. Cost: one DPS of 19. Scaling window 80's phases by 18/19 puts P1c
  12-19 s longer and phase 3 that much later: toc18 (70.4 s) would join toc28
  in a third submerge, toc10, toc17, toc19, toc22, toc5 come within 2.5 s of
  it. Judge by the tank on him and the side tanks living past the second
  phase 3 wave, and third submerges.
- (b) Accept the plateau: take Anub'arak 25H off the loop with the code as it
  stands (A about a third of its pulls, B and C about one in twenty), or set
  this boss a lower done rule.
- (c) B's tank jobs: the warrior on him (A's best case), bear and paladin on
  the burrowers. Undoes Q2 for B, where before Q2 bear side tanks died first
  in 17 of 20; it does nothing for C.

Recommended (a) for one build, (b) if it doesn't move kills. Even A, with the
user's healer set and a warrior on him, kills only a third, so 8 of 10 per
composition needs more healing than four healers give; (c) trades one weak
job for another. (a) runs the same code with or without a real player; it is
a DC scenario change outside this module.

## Round 28 (build 67df0b13c, window 81, question only)

**Data.** `window81-anub-arak.md` (30 valid pulls, r27's code, five healers
at 25 by DC `e97abe2`). `--phases`, `--swarm`, `--tanks`, `--healers`,
`--summary` on all 30 and on window 80's 30 (scratch sums: `--swarm`'s first
ten 5 s rows, the first phase 3 tank death by slot from `--phases`, `--tanks`'
phase 3 long cast lines, the summaries' wave landings).

**Deaths (30).** Burrower melee 559, his melee 110 (3.7 a pull, window 80
6.0), Penetrating Cold 73, Leeching Swarm 27, Shadow Strike 21, Impale 10,
Freezing Slash 7, Mandibles 5, Divine Sacrifice 1. Clean/kills A 1/2, B 0/1,
C 1/3. Every wipe ended in phase 3: toc25 (A) after a third submerge (P1c
74.7 s, phase 3 at 7:22), toc28 (A) 15.6 s in after a 73.7 s P1c with its DK
side tank dead twice and 7 burrowers up.

**Stop rules.** Not polished: kills 2 / 1 / 3 of 10 against 8. Failure 1
stuck under Q9; Q18's one build spent.

**Previous change (r27, Q17 a backed out): as meant.** No `kept swarm` rows
(window 80 94); phase 3 side tank long casts before the second landing after
`Swarm` 52 of 78, 46 of those at 35-50% (window 78 73 of 99), at 50%+ 3 of 78.
First phase 3 side tank deaths before / first / second / later 2 / 11 / 21 /
20 (window 80 4 / 9 / 34 / 8): the second's share 39% (62%), the rest later.

**Q18 (a) verdict: phase 3 tank survival moved in B and C, kills a little.**
Window 80 (four healers) → window 81 (five), per composition:

| | A (+ holy priest) | B (+ resto druid) | C (+ holy paladin) |
|---|---|---|---|
| bot heals per 5 s, phase 3's first 50 s, all / tanks | 222k / 135k → 234k / 139k | 211k / 145k → 234k / 159k | 177k / 109k → 234k / 144k |
| swarm on the raid per 5 s, same span | 284k → 284k | 273k → 300k | 275k → 299k |
| tank on him, median death into phase 3 | 119 → 99 s | 78 → 112 s | 65 → 138 s |
| first phase 3 tank death by slot | `az` 5, `am` 3 → `am` 5, `aa` 3, `az` 2 | `aa` 6 → 8 (warrior), `ab` 2 → 2, `az` 2 → 0 | `ab` 7 → 3, `az` 2 → 7 (DK), `aa` 1 → 0 |
| first phase 3 side tank death, median | 7:30 → 7:32 | 6:48 → 7:13 | 6:40 → 7:52 |
| all three tanks alive past the second phase 3 wave | 2 of 9 → 3 of 9 | 1 of 8 → 1 of 9 | 0 of 9 → 4 of 10 |
| P1c median; phase 3 start | 55 → 66 s; 5:41 → 5:54 | 50 → 62 s; 5:38 → 5:49 | 43 → 57 s; 5:31 → 5:44 |
| his loss in phase 3's first 50 s | 9.5 → 5.7% | 9.6 → 6.6% | 11.6 → 5.9% |
| his health at the 7:07.5 wave | 13.0 → 21.0% | 10.9 → 19.5% | 9.1 → 19.9% |
| clean / kills of 10 | 1 / 1 → 1 / 2 | 0 / 0 → 0 / 1 | 0 / 0 → 1 / 3 |

C, which lacked a holy paladin, gained most: its bear on him lives over a
minute longer and in 4 of 10 all three tanks pass the second wave (0 before).
B's bear gained 34 s, A's warrior nothing (119 → 99 s). The first tank
to die is now a side tank. The cost is damage: one DPS of 19 and more raid
health for the swarm to drain put him near 20% at the 7:07.5 wave (CT 9.4, CU
15.4, CV 10.9), a wave longer for the tanks; P1c at 70 s+ 2 → 4 pulls, third
submerges 1 → 1; kills 8:07-9:29 against Berserk at 10:00. Kills 1 → 6 of
30: C's 3 tops its four-healer 0-2, A's 2 and B's 1 sit in their ranges.

**Failure.** Failure 1 again (stuck): no strategy bug found; no code change.

**Q19 (plan change; the boss is stuck).** Two calls:

- Keep the fifth healer at 25H (DC `totc-anubarak` at 5) or go back to four.
  Recommended keep: it moved phase 3 survival (C's tank on him 65 → 138 s,
  all three tanks past the second wave 4 of 10 against 0) and kills (1 → 6
  of 30), with no more wipes before phase 3. It costs about 8-11 points of
  his health at the 7:07.5 wave.
- Kills sit at 1-3 of 10 against the done rule's 8, so (b), accept the
  plateau, is next: (b1) take Anub'arak 25H off the loop with the code as it
  stands (about A 2, B 1, C 3 kills per 10), or (b2) set this boss a lower
  done rule (2 of 10 kills per composition held on none of the last four
  builds). Recommended (b1): the last strategy fixes (Q15-Q17) moved when
  cooldowns are pressed, not how long the tanks last, and the fifth healer
  bought survival with damage; a lower rule would wait for a lucky build,
  not measure a fix.
  (c), B's warrior on him and the bear on burrowers, stays not recommended:
  B's warrior side tank now dies first in 8 of 10, but bear side tanks died
  first in 17 of 20 before Q2.

**Next window should show.** No code change. If Anub'arak stays in the loop
with five healers, window 81 again: kills near A 2, B 1, C 3 of 10, the tank
on him dying 100-140 s into phase 3, P1c 57-66 s.

## Round 29 (build 67df0b13c, window 81, changed)

**Data.** `window81-anub-arak.md` (30 valid pulls, r27's code, five healers;
judged in r28, no build since). Guides: `anub-arak.wt25.md` (Warcraft Tavern
25 with its Heroic Mode section), `anub-arak.tth.md`, `anub-arak.rcheck.md`;
no Wowhead page needed. Scratch scans over all 30, folded into the new
`--strikes`: Shadow Strike casts, landings and kills by cast time, each
cast's first stop by caster role and kind, the burrower's landed melee on a
tank in the 4 s after it, tank Holy Wrath and Shockwave on a strike or not;
phase 3 Cold and swarm deaths before the first tank death by class.

**Deaths (30).** Burrower melee 559, his melee 110, Penetrating Cold 73,
Leeching Swarm 27, Shadow Strike 21, Impale 10, Freezing Slash 7, Mandibles
5, Divine Sacrifice 1. Clean/kills A 1/2, B 0/1, C 1/3.

**Stop rules.** Not polished (2 / 1 / 3 kills against 8). Failure 1 stuck
under Q9; Q19 keeps the boss in the loop for guide-backed changes.

**Previous change (r28): none** (question only); window 81 stands as r28
judged it.

**Guides against ours, heroic 25, cost from window 81.**

| Guide | Ours | Cost |
|---|---|---|
| Side tanks AoE-stun their adds' Shadow Strike (Shockwave, Holy Wrath); others call external stuns | one kick per caster, the victim's first; tanks spend Holy Wrath and Shockwave as threat | 26 of 695 casts landed, 21 dead (13 at casts of 2 s or less); a burrower lands 1.05 hits (11.1k) on a tank in the 4 s after a kick, 0.38-0.44 (3.7-4.6k) after a stun; 493 kicks, 88 stuns, 57 area stuns; tanks cast 262 Holy Wraths and 61 Shockwaves, 45 on a strike; healers stopped 138 casts. **Built** |
| 6 spheres never respawn: two at the pull left and right of him, the rest for kites | east pair, four for kites, refills follow the spheres left | none seen |
| Adds safely inside the frost patch | held on the rim, burrowers 3.5-5.7 yd in | none seen |
| AoE paced so a wave dies just before the next; ignore adds once he is low | per-side focus; phase 3 waves die +38-48 s of 45; left only within his last 10 s (r10) | none to recover |
| Defensive or Healthstone on Penetrating Cold; Aura Mastery per round; 1-3 healers on Cold | carriers' own saves and items, one Frost Aura paladin's Aura Mastery, priests and druids `cold` | Cold 24 deaths before the first phase 3 tank death (8 healers) |
| Mages, moonkins, healers with a shaman or shadow priest | DC's party layout | swarm 7 before the first tank death; rejected |
| Raid low in phase 3, cancel stamina buffs | low, no cancel (user call) | stays |
| Main tank: a defensive per Freezing Slash, all for phase 3 | 120 s+ kept until `Swarm` (r6) | Freezing Slash 7, phase 3 only |
| Add tanks paladin or warrior, any class on him | Q2's class rank, A's DK on adds | A's DK first phase 3 tank death 5 of 10; rejected |
| Healers stand on the main tank against healing aggro, move with side tanks | R, phase 3 behind the patches (user call), the burrower lead | stays |
| Back-right kite, Hand of Protection | the kite planner and Hands (user calls) | Impale 10 |

**Change (guide: "Use AoE stuns such as Shockwave or Holy Wrath to interrupt
Shadow Strike").** `ComputeStrikeDuties` (`AnubarakBurrowers.cpp`) groups the
casters by victim; each group goes to one ready Holy Wrath (10 yd round the
caster), Shockwave (10 yd, front 90°) or Shadowfury (8 yd round the first
caster, in range) reaching all of them in place and no other burrower but
the victim's: the victim's first, else the lowest-guid member within 30 yd but
a side or pickup tank. The duty carries the spell (`StrikeDuty::areaStun`),
cast by the Shadow Strike and Submerge actions; `anub.areastun` probes it.
`anubarak side tank area stun reserve` blocks a heroic side tank's class
`holy wrath`, `shockwave` and `shockwave on snare target` while he is up,
and its area threat skips holy wrath, so Holy Wrath (30 s) is ready each
30.5 s round. Every side 0 holds a paladin, B's side 1 a warrior; A's and
C's DK side gets a ret's Holy Wrath or a destro's Shadowfury when one
reaches. Every difficulty; normal has no Shadow Strike, and the reserve is
heroic. No shared code.

**Next window should show.** `--strikes`: side tanks' Holy Wrath and
Shockwave while he is up nearly all on a strike (45 of 323); area stops well
over window 81's 57, kicks under 493; the burrower's landed melee after a stop
falling toward 0.4 a stop; Shadow Strike landed under 26 and deaths under 21;
side 0 paladins and B's warrior lasting longer into phase 3.

## Round 30 (build 9d1285d56, window 85, changed)

**Data.** `window85-anub-arak-25h-job2.md` (30 valid pulls, r29's code) and
`window81-anub-arak.md` (r27's code) as the baseline; an extra job's traces
from `649_84_anub-arak_1795983671` on were still being written, left out.
Reader runs over all 60: `--strikes`, `--burrowers`, `--tanks`, `--summary
--phases` and the new `--loose`.

**Deaths (window 85).** Burrower melee 636, his melee 98, Penetrating Cold
87, Leeching Swarm 34, Shadow Strike 16, Freezing Slash 16, Mandibles 14,
Impale 13. Clean/kills A 0/0, B 0/1, C 1/1. First tank death in phase 3's
first wave (by 7:07) in 7 pulls (window 81 10); two wipes before phase 3 (toc29, toc18).

**Stop rules.** Not polished. Failure 1 stuck under Q9; Q19 keeps the loop.

**Verdict on r29, `--strikes` (window 81 > 85, the reader's Shadowfury fix
applied to both).** Area stops 44 > 305, kicks 500 > 376, stuns 89 > 24;
the burrower's landed melee on a tank in the 4 s after a stop 0.90 > 0.70
(area 0.43, kick 0.95, stun 0.21); landed 26 > 21, killed 21 > 17,
unstopped 62 > 47. Side tanks' Holy Wrath and Shockwave while he is up: 42 of
283 on a strike > 114 of 125 (A's warrior on him is not a side tank). The area
stun duty works on its mechanic.

**Did the keep cost threat?** No. `--loose`, before the first tank death:
burrowers on a non-tank 345 s > 364 s over 30 pulls, landed hits on
non-tanks 27 > 44, non-tanks killed 9 > 6. By side: the kept sides (paladins,
B's warrior) 279 s > 197 s; B's warrior 64 s > 31 s with 3 > 0 hits although
its pickups lost to healers within 15 s rose 17 > 39 (back in a median 0.7
s); the DK sides, which keep nothing, 65 s > 167 s, 22 hits mostly in toc9,
toc4 and toc18.

**What hurt: the Holy Wrath keep.** Paladin side tanks cast Holy Wrath while
he is up 262 > 84 times (8.7 > 2.8 a pull): it needs a strike it fits (every
caster in 10 yd, no other burrower), and it went out on a strike only 75
times. An off-strike Holy Wrath stuns both burrowers 3 s: window 81's 240
cut the burrowers' landed melee on the paladin in the next 3 s 268 > 129
(`--strikes`). The paladins' burrowers landed more per contact second
before phase 3 (`--tanks`): A 0.356 > 0.382, B 0.335 > 0.392 (every B pull
0.35-0.47 against 0.31-0.37), C 0.371 > 0.374, while the warrior (0.384 >
0.382) and the DKs (0.331 > 0.345, 0.344 > 0.338) held. Holy Wrath's 30 s
cooldown against the 30.5 s strike cycle allows one either way, so spending
it off the strike only loses the strike's stop to a kick or Hammer of
Justice (both available).

**Change.** `anubarak side tank shockwave reserve` (renamed from `... area
stun reserve`) blocks only `shockwave` and `shockwave on snare target`; the
side tank area threat (`GetAnubarakSideTankAoe`) casts Holy Wrath again in
heroic; `IsAnubarakAreaStun` removed. The area stun duty stays and still
takes a paladin's Holy Wrath when it is ready at a strike. No shared code.
Reader: `--loose` (new), `--strikes` adds each stop's time into its cast,
the melee 3 s either side of a tank's off-strike Holy Wrath or Shockwave, and
counts a Shadowfury logged with no target (window 85's area stops 244 >
305 and unstopped 94 > 47 with it).

**Next window should show.** Paladin side tanks' Holy Wrath while he is up
back near 8.7 a pull, most off a strike; their burrowers' landed hits a
contact second before phase 3 back to 0.34-0.37; area stops down from 305
(rets, destros and B's warrior stay), stuns (Hammer of Justice) back up from
24; landed strikes near 21, not over 26; `--loose` unchanged.

**Q20: stop Shadow Strike late in its cast?** A burrower doesn't swing while
casting (`npc_nerubian_burrower::UpdateAI` returns on `UNIT_STATE_CASTING`),
and the duty stops it at once: a median 0.12 s into a 4 s cast, 0.09 s into an
8 s one, 95 s of cast a pull given back to swings (window 85). (a) The holder
keeps its duty from the cast's start but fires only once about 2 s of the
cast is left (at once for casts of 2 s or less): about 49 s a pull less
burrower swinging, near 18 landed hits (200k) off the side tanks, 9 of them
in phase 3. The risk is a late stop: from the assignment today's reaction is
p95 1.15 s, p99 2.4 s on 4 s casts, so a 2 s lead might let through about 1.4%
more casts (8 of 564 4 s stops came over 2 s in, each a 40k hit on a random player).
(b) Keep stopping at once. Recommended (a) with a 2 s lead, judged on
`--strikes` landings and `--tanks` hits a contact second.

## Round 31 (build after 4af23a6d6, window 87, changed)

**Data.** `window87-anub-arak-25h-job1.md` (30 valid pulls, r30's code) and
`window85-anub-arak-25h-job2.md` (r29's code) as the baseline. Over all 60,
`strike_stops` with the stopper's last OK act, `tank_area_stuns`,
`side_tank_contact` and `loose_side_rows`; per window 87 duty stop, the
holder's own casts and GCD at the cast's 2 s mark; `--spike` on toc16, toc18.

**Deaths (window 87).** Burrower melee 623, his melee 135, Penetrating Cold
89, Leeching Swarm 26, Shadow Strike 17, Impale 13, Mandibles 13, Freezing
Slash 7. Clean/kills A 0/0, B 0/0, C 1/3. Two wipes in the first submerge:
toc16 and toc18, the side 1 DK marked (2:01, 1:54) and dead to the spike
(2:17, 2:18), the raid under the burrowers after.

**Stop rules.** Not polished. Failure 1 stuck under Q9; Q19 keeps the loop;
this round builds Q20 (a).

**Verdict on r30 (window 85 > 87).** Paladin side tanks' Holy Wrath while he
is up 2.8 > 8.5 a pull (A 3.3 > 8.2, B 2.4 > 9.0, C 2.7 > 8.4), on a strike
75 > 19. Their burrowers' landed hits a contact second before phase 3: A
0.382 > 0.395, B 0.392 > 0.354, C 0.374 > 0.387, but the DKs, unchanged,
went 0.345 > 0.362 and 0.338 > 0.359 and B's warrior 0.382 > 0.345, so no
paladin effect shows. Strikes landed 21 > 21, killed 17 > 17 (A 7 > 3, B 2 >
8, C 8 > 6); area stops 305 > 254, stuns 24 > 54, kicks 376 > 340,
unstopped 47 > 36. `--loose`: 365 > 358 s, hits on non-tanks 44 > 33, killed
6 > 1. Works as built; kept.

**Failure: Q20, stops at the cast's start.** `npc_nerubian_burrower::UpdateAI`
returns while `UNIT_STATE_CASTING` (`boss_anubarak_trial.cpp:597`). In window
87 the 488 stopped 4 s casts were stopped a median 0.11 s in, 480 of them over
2 s before the end, the 99 stopped 8 s casts 0.14 s in. Of the 4 s stops 400
(reader `--strikes` duty) came from `anubarak interrupt shadow strike`, which
casts in the tick it is assigned
(median 0 ms after its `interrupter` note, that note 0.12 s into the cast),
and 88 from class actions (Mind Freeze, Wind Shear, Kick, Shadowfury over all
cast times 56, 38, 19, 7) that `anubarak burrower guard` lets through on a
casting burrower (`AnubarakMultipliers.cpp`, and a tank returns before that
check). Holding each stop to the cast's last 2 s gives back about 46 s of
casting a pull (P1 27, P3 19).

**The late stop risk.** A bot runs no AI while its own cast is preparing
(`PlayerbotAI.cpp:416`), and `CanCastSpell` checks strict, so a member on its
GCD reads not ready (`Spell.cpp:5958`) and the per-tick duty moves on. At the
2 s mark the window 87 holders would have been busy in their own cast or GCD a
median 0.27 s (p90 1.36, max 1.77 s): kicks, off the GCD, 0 (p90 0.66 s
casting), area stuns and stuns 0.84-1.05 s.

**Change.** `AnubarakStrikeStopInMs` (`Jobs/AnubarakBurrowers.cpp`): a
burrower's Shadow Strike cast left less 2 s, 0 at 2 s or less. `anubarak
interrupt shadow strike` casts only at 0; its trigger fires then, or earlier
to walk a kick or stun into reach. `ComputeStrikeDuties` passes over a member
whose preparing cast runs past that moment (a Submerge's stop is due at once,
so any running cast). `anubarak burrower guard` zeroes every bot's interrupt
or stun at a burrower whose strike stop isn't due, tanks included. No shared
code. Reader `--strikes`: per cast time the duty's stops and the others' (the
stopper's last OK act within 0.4 s) with medians, early (over 2 s before the
end) and close (under 0.5 s).

**Next window should show.** 4 s stops a median 2.0-2.4 s in, early near 0
(480 now; an area stun aimed at another unit is not held), duty and others
alike; 8 s ones near 6 s; close few; landed strikes not
over about 28 (21), killed near 17; the side tanks' burrower hits a contact
second before phase 3 below 0.345-0.395; burrower melee under 20.8 a pull;
`--subcasts` Submerge stops unchanged.

## Round 32 (build b9de8e356, window 89, changed)

**Data.** `window89-anub-arak-25h-job1.md` (30 pulls) and `-job2.md` (48), r31's
code; `window87-*` job1 and job2 (73 pulls, r30's code) as the baseline. Over
all 151: phase 3's start, his health at each landing, damage, the swarm, heals
and mana per 20 s (now `--race`), wave lives and DPS picks, each first tank
death's last 8 s, tank long and outside defensives, every mana tool, `act` rows.

**Deaths (78 pulls).** Burrower melee 1,665, his melee 331, Penetrating Cold 219,
Leeching Swarm 71, Shadow Strike 55, Freezing Slash 35, Mandibles 27, Impale 24.

**Stop rules.** Not polished (A 1, B 0, C 3 of 26). Failure 1 stuck under Q9;
Q19 keeps the loop. Failure 2 is new.

**Verdict on r31 (Q20 a), window 87 > 89: backed out, then put back before any pull
(the user, 2026-11-30).** 4 s stops moved (a median
0.13 > 2.08 s in), but the side tanks' burrowers landed as before: hits a
contact second before phase 3 A 0.373 / 0.357 > 0.366 / 0.367 (paladin / side
1), B 0.353 / 0.359 > 0.352 / 0.373, C 0.375 / 0.340 > 0.371 / 0.347; burrower
damage a second in phase 3 A 3.0 / 4.5k > 2.7 / 4.7k, B 2.4 / 4.3k > 3.0 / 4.4k,
C 2.6 / 3.6k > 2.8 / 4.0k. The cost: 4 s casts unstopped 50 of 1,325 > 145 of
1,306, strikes landed 0.59 > 0.88 and killed 0.52 > 0.71 a pull (A 0.58 > 0.54, B
0.46 > 0.77, C 0.52 > 0.81). Burrower melee 21.0 > 21.3 a pull.

**What the kills did (11 kills, 132 wipes that reached phase 3). The limit is tank
survival first and healing (mana) second, not damage.** Same damage, Heroism,
raid health and mana as wipes (State); their first tank lived 169 s against 102,
their waves died in 37 and 43 s against 47 and 60+, phase 3 took 4 new waves
against 3, and he stood lower at each landing (24.6 / 17.1 / 9.8% at 6:22 / 7:07 /
7:52 against 28.3 / 19.9 / 13.4). Phase 3 from before the 5:37.5 wave (7 of 73 in
window 89): 2 kills, 3 wipes at 4-7%, 2 early wipes.

**Failure 2: the healers run dry.** Found in the action rows:

- The cat druids (A `ar`, C `as`) tried `anubarak innervate healer` 60 times a
  phase 3 minute and cast none (0.9 a pull before it). Its node sat at 26; the
  prerequisite drops Cat Form, then the class `cat form` (28) shifts back before
  the cast, 11 times a minute, 70% of phase 3 in cat, damage 0.84-0.89 of phase
  1's where other melee do 1.1-1.2. toc19 (kill): 524 tries, 1 cast.
- Shadowfiend (two priests) and Mana Tide wait for the class 50% and 40%: first
  casts at a median 3:19 and 5:35, so phase 3 saw 0.42 and 0.57 a bot (cooldown 5
  min). Innervates waited for 50%: 2 a druid in 9 min, 3 fit.

**Failure under it, small: no attack power debuff.** Warrior tanks' Demoralizing
Shout is the last default action: A's main tank 0.2 a minute in phase 1, 0 in
phase 3; B's side 1 tank 0.5 and 0. It takes 10.8% off a burrower's hit, 10.5%
off his. B's side 1 tank dies first in 15 of its 23, its first tank a median 67 s in.

**Change.** r31 backed out (put back after, see the verdict). Innervate's node to
`ACTION_MEDIUM_HEAL + 8.5`, from caster form only out of a feral form, at 70%
mana; `anubarak shadowfiend due` and `anubarak mana tide due` at 70% (heroic);
`anubarak demoralize due` (every difficulty), held while a burrower no tank holds in
melee, but its own side's, is in the shout's 10 yd (review). Anub'arak files only. Reader:
`--race`; `--healers` counts Shadowfiend, Mana Tide and the Innervate tries.

**Next window should show.** `--healers`: cat druids 2+ Innervates a pull, under
10 failed acts; first Shadowfiend and Mana Tide about 2:00, phase 3 casts 0.8+ a
bot. `--race`: mana 45%+ at +60 s (33), 25%+ at +120 (10), still 60%+ at its
start (63); heals on tanks with overheal 38k/s+ at +80-120 s (31); shouts 1.5+
a minute, B's side 1 hits at 7+ stacks 10.5k (11.8k). First tank death past 102
s. Strikes landed and killed as in window 89 (0.88, 0.71 a pull), the late stop kept.

**Q21. In heroic phase 3, should all ranged DPS kill the weaker side tank's
burrowers first?** Each wave is four burrowers, two on each of the two side tanks.
When phase 3's second wave comes up with all three tanks alive, one of them is dead
within 45 s in 68% of pulls, usually 23 s after the wave came up, with both its
burrowers still alive. The first tank to die was the one on side 1 (the blood death
knight in A and C, the warrior in B) in 51 of 72 pulls and the paladin on side 0 in
4: burrowers hit the paladin for 2.7-3.0k a second and side 1's tank for 4.0-4.7k.
Today half of the ranged DPS shoot each side, so on both sides one burrower dies
about 30 s after the wave came up and the other about 43 s.
(a) All ranged DPS shoot the burrowers of the weaker tank first (the order is
paladin, death knight, warrior, druid), then the paladin's; melee stay as they are.
By the damage, side 1's two should die about 20 and 30 s in, side 0's about 37 and
45. A small change to the target order, against the "DPS split by side" call.
(b) A side tank at 7 or more Expose Weakness runs round its Permafrost patch for
about 10 s while its burrowers crawl after it at 20% speed, so the stacks run out.
By the hit sizes that takes off about 60% of its burrower damage, but it's new
movement and the tank builds less threat while it runs.
(c) (a) now, and (b) if (a) isn't enough. (d) Neither.
Recommended: (a).

## Round 33 (build fea718ac9, window 90, changed)

**Data.** `window90-anub-arak.md` (30 pulls, r31's code), window 89's 78 and window 87's 73 (stops at once) as the
baseline. Every Shadow Strike of the 181 pulls by how it ended (`--strikes`, new), timelines of all 61 landed 4 and
8 s ones of windows 89 and 90 (`interrupter` and `areastun` rows, the duty's acts and walks, own casts, positions),
each stop's miss by the burrower's sampled cast after it, every duty Holy Wrath by its yards.

**Deaths (30 pulls).** Burrower melee 653, his melee 127, Penetrating Cold 99, Leeching Swarm 37, Shadow Strike 27,
Freezing Slash 16, Impale 6, Mandibles 5.

**Stop rules.** Not polished (0 of 30). Failure 1 stuck under Q9, Q19 keeps the loop; the user set this round's failure
(the late stop's cost). r32 is in window 91: not judged here.

**What "unstopped" was.** Window 89's 145 of 1,306 4 s casts with no listed stop: 60 burrowers died mid cast, 31 were
ended by Spell Lock, 13 by Silencing Shot (neither counted, as in window 87's 50), 21 landed, the rest pets' stuns and late wipes.
The real cost is landed 4 and 8 s strikes: 11 in 73 pulls (87), 41 in 78 (89), 20 in 30 (90).

**Why a late stop fails (61 landed, more than one cause each).** In 32 a bot stood idle in reach 1 s before the end,
its kick or Hammer ready.

- 55: the duty sat on a bot out of reach. 30 on the victim tank, walking its hold past melee range (window 89 3:32.0
  toc26's paladin 5 > 18 yd, no stop, two mages at 21 yd): `ComputeStrikeDuties` gave a caster its victim
  whenever `AnubarakReadyInterrupt` found a kick, which checks no reach. 46 on a walker, the lowest guid with a kick
  off cooldown within 30 yd, refused (`wait`) or too slow (89 6:54.0: a rogue from 29 yd, a DK in melee free). At the
  cast's start a walker had 4 s and a second try.
- 16: a warlock with no mana held it for Shadowfury (`CanCastSpell` uses `TRIGGERED_IGNORE_POWER_AND_REAGENT_COST`),
  failed the cast and held it on.
- 16: a stop tried missed or came late. A DK tank's Mind Freeze misses 4%, a resto shaman's Wind Shear 7%, DPS 0-3%.
- Holy Wrath from over 8 yd ended 41 of 99 casts, from inside 120 of 132 (code allowed 12.5).
- 3 fit none of these. No multiplier ever vetoed the duty, and a busy or GCD-locked holder already lost it per tick.

Silencing Shot ends a Shadow Strike (87 of 87) and wasn't held for the last 2 s: 66 of 68 early in windows 89 and 90.

**Change (Anub'arak files only).** `Jobs/AnubarakBurrowers.cpp`: a stopper must be able to pay (`CanStopWith`);
`AnubarakReadyInterrupt` prefers a tool in reach; the victim takes its caster only in reach and free by the due
moment; else `StopOptionFor` ranks members by when they could stop it (in reach first, then a late own cast, then
the nearest walker; healers 0.25 s later), casters with the fewest in reach first; 0.5 s overdue the duty moves to
the next in reach, an area stun's too; a failed attempt passes the bot over 0.5 s (`anub.stopfail`); duties planned
from 2 s before the stop (an 8 s cast's walkers no longer leave 6 s early), memo 50 ms, Holy Wrath's reach 8 yd.
`interrupter` says `walk`. Burrower guard: silences wait for the last 2 s too. Reader: `--strikes` outcomes, misses,
landed ones with holders and idle bots; Spell Lock and Silencing Shot count as kicks, Holy Wrath reaches 9 yd.

**Next window should show.** `--strikes`: landed 4 and 8 s strikes 0.2 a pull or less (0.53, 0.67); "idle in reach" at
most 1 in 5 of them (32 of 61); killed 0.5 a pull (0.71, 0.9); 4 s casts landed or run out under 1% (3%); 4 s stops
still a median 2.0-2.2 s in, Silencing Shot's too; `interrupter` `walk` rare; `stopfail` a few a pull at most. Burrower
melee, Submerge stuns (`--subcasts`) and healers' figures not moved by this.

## Round 34 (build 59007f607, window 91, changed)

**Data.** `window91-anub-arak-25h-job5.md` and `-job7.md` (61 pulls, r32's code; r33 not in it), windows 87, 89 and 90
(181 pulls) as the baseline. Over all 242: `race_rows`, `healer_mana`, `attack_power_shouts`, per phase 3 wave each
side's burrower deaths and each tank death, each first tank death's last 8 s, tank casts, `loose_side_rows`; windows
91 and 87-90 the DPS bots' targets and `anub.dps` per side.

**Deaths (61 pulls).** Burrower melee 1,143, his melee 179, Penetrating Cold 168, Leeching Swarm 55, Shadow Strike 39,
Freezing Slash 23, Impale 22, Mandibles 10, Divine Sacrifice 1.

**Stop rules.** Not polished (A 5, B 1, C 7 kills of 20, 20, 21). Failure 1 stuck under Q9; Q19 keeps the loop and the
user set this round's change (Q21).

**Verdict on r32 (windows 89-90 > 91): works, kept.** Kills 4 of 108 > 13 of 61: A 1 of 36 > 5 of 20, B 0 of 36 > 1 of
20, C 3 of 36 > 7 of 21; the first tank dies +100 > +112 s (A 102 > 115, B 68 > 112, C 110 > 109).

- Innervate did most: cat druids' casts a pull 0.83 and 0.92 > 2.75, failed tries 240 and 273 > 5.6 and 6.5, all
  druids' A 5.1 > 8.1, C 3.2 > 5.6, B 4.2 > 5.1 (no cat). Mana at +120 s A 10 > 18%, C 10 > 18%, B 13 > 14; healers'
  casts a minute there 40, 39, 37 > 44, 45, 40; the cats deal 6.3 and 7.0 > 9.3 and 8.8k/s in phase 3.
- Mana cooldowns: first Shadowfiend 3:04-4:04 > 1:50-2:48, Mana Tide 5:20-6:05 > 1:15-1:30; phase 3 casts a bot 0.34-0.57
  and 0.49-0.68 > 0.53-0.86 and 0.84-0.95. B has only these and the shout: one kill, mana +1 at +120 s.
- Shout: 0.2 and 0 (A), 0.5 and 0 (B) a minute > 1.6 and 1.8, 2.0 and 1.6. His hits on A's main tank 18.3 > 16.0k in
  phase 3; B's side 1 burrower hits at 7+ stacks 12.2 > 11.7k (10.5 hoped). C has none and gained most.
- Missed: mana 34% at +60 s (45 hoped, 33) and 17% at +120 (25, 11); heals on tanks with overheal 32.5k/s at +80-120
  (38, 31), 27.6 after +120 (24). Strikes landed 0.88 and 0.97 > 0.74, killed 0.64 a pull.

**B against A and C.** In State. Its wipes end like theirs; it never gets past the third wave: the warrior died under
it in all 5 pulls that reached it with three tanks (A lost one in 3 of 8, C in 5 of 9).

**Found under it, B's own bug.** `GetAnubarakSideTankAoe` picked Cleave every tick while it already waited for the next
swing (`CastSpell` of an on-next-swing spell always succeeds), at `ACTION_RAID + 2.5` over the whole class rotation:
196 Cleave casts a contact minute, 17 global cooldowns a minute (A's warrior on him 33), Shield Slam 1.9 (9.9),
Revenge 1.2 (6.7), 2.0k/s dealt against 3.7k. Independent of Q21, small.

**Change (Anub'arak files only).** Q21 (a): `AnubarakWeakerSide` (`Jobs/AnubarakTanks.cpp`, by `SideTankClassRank`, r5's
order); `GetAnubarakDpsTarget` gives a ranged bot in heroic `Swarm` the weaker side's focus, else the other's, both ahead
of a scarab (`anub.dps` `weak`, `strong`); threat caps as before; no weaker side (one dead or marked, two of one class):
the split. Cleave: a queued one isn't picked again (`anub.saoe` `queued`), `heroic strike` vetoed while one is queued.
Reader: `--p3sides`. No shared code.

**Next window should show (30 pulls; r33 and r34 in it).** `--p3sides`: ranged `weak` first, over half their seconds to
side 1's second death; side 1's two dead a median +20-25 and +30-35 s (27-40 and 38-52), side 0's +37 and +45 (32-39 and
41-56); ranged samples on side 1's 45%+ (31-41). With three tanks alive the second wave kills one in 35% or less (45),
the third in 50% or less (59); the first dead tank side 1's in under half (35 of 55), **the paladin's share no more than
20% (9)**; side tank holding 3+ no oftener. B's warrior: 28+ global cooldowns a contact minute (17), Shield Slam 7+,
3k/s dealt, Cleave under 60 (196). r33's marks (`history`). Mana as here.

## Round 35 (build 59d5574f9, window 93, changed)

**Data.** The four reports of windows 92 (71 pulls, r33) and 93 (62, r33 and r34), window 91's 61 (r32) as the
baseline. Over all 194: `race_rows`, `p3_side_rows`, `p3_wave_rows`, `strike_stops`, tank deaths with their last 10 s,
burrowers on each tank per snapshot, swarm damage by victim, heals by spell and target, healers' casts, mana drops and
state per sample, burrower health curves per side, ranged damage per spell.

**Deaths (window 93, 62 pulls).** Burrower melee 1,379, his melee 220, Penetrating Cold 166, Leeching Swarm 61, Shadow
Strike 26, Freezing Slash 22, Impale 19, Mandibles 18.

**Stop rules.** Not polished. Failure 1 stuck under Q9, Q19 keeps the loop; the prompt set the verdicts.

**Kills by build (Fisher).** 91 > 92 (r33 in): 13/61, 10/71, p 0.36 (A 5/20, 6/23; C 7/21, 4/25). 92 > 93 (r34 in): 4/62,
p 0.17. 91+92 > 93: 23/132, 4/62, p 0.046; A and C 22/89, 4/42, p 0.059; B 1/43, 0/20. First tank death, log rank: 91 v
92 p 0.75, 91+92 v 93 p 0.105.

**r33 (late stops by reach): works, kept.** Landed 4 and 8 s strikes 0.41 > 0.13 > 0.03 a pull (0.2 hoped), all landed
0.74 > 0.46 > 0.48, killed 0.64 > 0.41 > 0.42; 4 s casts landed or run out 2.0 > 0.4 > 0.3%. Not behind the fall: it
saves deaths, and the first tank dies no earlier (+112 > +116 s).

**r34's Cleave: works, kept; B doesn't gain.** B's warrior in phase 3, a minute: Cleave 176 > 29, Shield Slam 1.6 > 5.5,
Revenge 1.0 > 3.8, global cooldowns about 17 > 25 (28 hoped), dealt 2.0 and 2.2 > 2.4k/s (3 hoped). Its first death
+112, +99 > +108 s, kills 1/43 > 0/20. It can't touch A and C, where the kills fell.

**r34's focus (Q21 a): does what it says, costs more than it gives.** Waves no tank died in, window 92 > 93:

- Side 1: its two dead 31 and 39 > 27 and 34 s after the landing (20-25, 30-35 hoped); burrowers 3.6 > 2.8k/s on its
  tank, two on it 58 > 49% of its time.
- Side 0, the paladin: 33 and 42 > 43 and 49 s (37, 45 hoped), the second alive at the next landing in 49 > 79%;
  burrowers 3.1 > 4.2k/s on him (A 3.3 > 4.9), two on him 55 > 70%. Both tanks together 6.7 > 7.0k/s.
- First dead the paladin 11 of 118 > 13 of 61 (p 0.036; the cap was 20%), side 1 40 of 67 > 38 of 61 (under half hoped).
  With three tanks alive the second wave kills one in 43 > 43% (35 hoped), the third in 65 > 86% (50 hoped; 91+92 v 93
  32/51, 20/23, p 0.053). 3+ on a side tank no oftener (2-3%).
- Why: a held pair swings 4 times as much as one, so what counts is each side's seconds with two up. One side after the
  other: T and 3T (T: one burrower's death under all ranged); the split: 2T and 2T; one of each in turn: T and 2T.

So: r33 and the Cleave fix cleared; the focus moved the damage to the paladin and fits the third wave's losses; the
fall in kills alone is within chance.

**Q22 to the user.** I recommend (c). Where should Anub'arak's ranged DPS shoot in heroic phase 3? Since your Q21 (a) they
kill both burrowers of the weaker side tank (death knight, or B's warrior) before they shoot the paladin's two. The
weaker tank is safer: burrowers hit it for 2.8k a second, 3.6k before. But the paladin's two live about 10 s longer, and
he takes 4.2k a second, 3.1k before. He was the first tank to die in 13 of 61 pulls (11 of 118 before), and phase 3's
third wave killed a tank in 20 of the 23 pulls that reached it with all three tanks alive (32 of 51 before). Kills went
from 23 of 132 to 4 of 62; that alone can still be luck. Two burrowers side by side swing twice as fast, so a pair hits
four times as hard as one, and killing one of each pair early matters most.

- (a) Keep it. (b) Back to the split: half the ranged on each side.
- (c) All ranged shoot the side whose tank holds more burrowers, the weaker tank's when equal: one of the weaker tank's,
  one of the paladin's, the weaker tank's last, the paladin's last. Each tank's pair should break as early as under (a)
  for the weaker tank and as under (b) for the paladin.

**Failure picked: 2, the healers' mana.** Healers bring 62% to phase 3 in every composition. `--healmana` (new), windows
91-93: before phase 3 they spend 35-60% of their mana a minute, half of it on members who need no heal (a tank at 90%+,
a Cold carrier at 70%+, anyone else at 85%+): paladin 21-26, priest 29-37, shaman 20-28, druid 26-34% a minute. 58-69% of
all healing is overheal (P1 12.3k/s healed, 27.4 over). Rejuvenation and Wild Growth blankets, shields and HoTs on
healthy members, Chain Heal and Holy Light at 85%+ from the class "almost full" lines (92% here), five healers on one
carrier. The class `save mana` rule (`ConserveManaStrategy.cpp:57`) starts at 60% mana, so that is where they stop.

**Change (Anub'arak files only).** `AnubarakManaHoldMultiplier` (`anubarak mana hold`): heroic, before `Swarm`, a healer
bot's class heal on such a member is zeroed, the marked kiter never; on a tank or carrier HoTs, shields and Prayer of
Mending still go. `GetAnubarakPenetratingColdHealTarget`: in heroic the direct heal from 70% (90, as a marked carrier
still), skipping one another healer's cast is heading for; the cover as before. Reader: `--healmana`, `--p3sides` `2+ on
it`. No shared code.

**Next window should show (30 pulls).** `--healmana`: mana at the last phase 1's end 80%+ (62), overheal under 55% (58-69),
on the full paladin and shaman under 10, druid under 12, priest under 25% a minute. `--race`: 80%+ at phase 3's start (62),
50%+ at +60 s (35), 30%+ at +120 (17), heals on tanks with overheal 38k/s+ at +80-120 s (32). No more deaths before phase
3: 1.1-2.7 a pull, Cold and Impale not up. The first tank death +130 s+ (+109); kills by composition. Unmoved: strikes.

## Round 36 (build 59d5574f9, no new pulls, changed)

**Data.** The six reports of windows 91-93 (194 pulls, 188 to phase 3: 177 with two submerges, 11 with three). Over all:
`phase_spans`, `budget_rows`, `dps_rows`, `push_reads`, `mark_windows`, `spent_patches`, `threat_rows`, melee seconds in
reach of their target, per bot damage against its slot's median, `anub.burst`, deaths before phase 3. r35 is merged and
not pulled: not judged.

**Stop rules.** Not polished. The user set this round's goal (State).

**Two submerges against three (means).**

| | two (177) | three (11) |
|---|---|---|
| at 1:20 / 2:26 / 3:41 / 4:47 (medians) | 72.0 / 71.3 / 47.5 / 47.0% | 74.0 / 73.4 / 53.0 / 52.6% |
| raid (on him) P1, P1b, P1c k/s | 165 (123), 159 (113), 153 (102) | 154 (112), 144 (99), 140 (95) |
| off the anchor before the submerge drag P1, P1b, P1c | 4, 11, 11 s | 24, 28, 24 s |
| idle drag legs in the three phase 1s | 0.8, 3+ in 15 | 6.1, 3+ in 8 |
| DPS dead by 3:41, kiters dead P2 / P2b | 0.25, 0.17 / 0.16 | 0.73, 0.55 / 0.18 |
| kite patches spent P2 / P2b (tank patches) | 1.4 / 1.5 (0.02 / 0.05) | 1.3 / 1.5 (0) |
| a wave carried into P1b / P1c | 5 / 8 pulls | 0 / 0 |
| at 6:02 | phase 3 since a median 15 s | 30.1, 30.4, 30.7, 30.9, 31.6, 32.4, 33.2, 34.1, 34.6, 34.8, 35.9% |

Phase 1 is 80.0 and 74.5 s in every pull. No pull under 50.8% at 3:41 came to a third submerge (11 of the 32 at or over
it). Ten two-submerge pulls had under 5 s to spare (0.7-4.8 s, 0.3-2.1% of him), four of them toc10. Patches, all three
designs alike: 2 flying, 2 kite, 2 tank as he goes down first, 0-1 flying, 2 kite, 2 tank second; left at phase 3 A 0 / 1
/ 2 in 18 / 26 / 12, B 13 / 32 / 12, C 12 / 35 / 17. Spent by the kites as planned (a median 23 s into theirs, 1 in 20
under 12 s); tank patches went in 10 of 376 submerges: 11 patches, 7 to a running kite's spike, 1 to a marked side
tank's patch walk, 3 with no kite on. No tank popped one before its window, no burrower spends any. A third submerge met 0 / 1 / 2 kite spheres or patches in 2 / 6 / 3 and cost a kiter in 5.

**Failure picked: idle drag legs.** In P1 A's raid damage follows the melee's (r 0.92), the melee's his own walking
(-0.69; B -0.50, C -0.28). `GetAnubarakDragPoints` offered the hold its alternates (4 and 7.5 yd off the anchor, then
`DragDetours`' points 12 yd either side of a patch within 11.5 yd of his line to the anchor) although he stood on the
anchor: `GetAnubarakDragLeg` gives the anchor no leg within 8 yd, so the action went on to the first detour over 8 yd
off. A pair under 23 yd apart, or him 1+ yd toward a patch, is enough: the tank walks 14-26 yd off, he follows, the
anchor leg brings him back, and again. `649_83_..._1796033258` (toc19): patches 21.6 yd apart, 0:04.9 at (774.8,135.3), 2.6
yd off the anchor, leg to (774,163); 14 legs, 196 yd, 41 s off the anchor, melee 44k/s (65), him 21.5% (28). 206 legs
(P1 91, P1b 53, P1c 62) in 66 of 188 pulls. P1 with none: 0.9 s off the anchor. Pulls with six or more: 8 of 15
three submerges; with two or fewer 3 of 165. Phase 3 too: 31 pulls, 2 kills, against 25 of 157 without.

**Change (Anub'arak files only).** `GetAnubarakDragPoints`: within `ANUBARAK_DRAG_START` of the anchor, only the anchor.
Same for every difficulty, with or without a player. Reader: `--submerges`; `--threat` the idle legs and the seconds off
the anchor. No shared code. A leg in flight, the detours from over 8 yd off and the submerge drag are as before.

**Not a bug left in the 2-submerge margin.** Gear (failure 4), two DPS dead by 4:05 (failure 5); off-anchor seconds at
0.05-0.1% of him each put the 11 at 22.7-27.7% (6), 30.2-30.8% (4) and 32.1% (toc22) at 6:02. No plan question: a late
phase 3 is rarely a kill.

**Next window should show (30 pulls).** `--submerges`: no drag leg on the anchor in any phase 1, off the anchor P1 2 s or
less, P1b and P1c 13 or less; third submerges 1 or none (11 of 188); P1 a median 28%+ in A and B with the 10th percentile
25.5%+ (window 93's melee-dip pulls gone), phase 3 from 5:46 or sooner, 1 of 10 with under 7 s to spare. `--threat` P3:
no leg on the anchor. No more side tank deaths before phase 3, no more time in Permafrost for the melee. r35's marks (history).

## Round 37 (build 6f4010b9a, window 95, changed)

**Data.** `window95-anub-arak-25h-job2.md` and `-job3.md` (74 pulls, 73 count; r35 in, r36 not), windows 91-93's six reports
(194 pulls) as the baseline. Over all 268: `heal_mana_rows`, `race_rows`, `p3_side_rows`, `p3_wave_rows`, deaths before phase
3 with their last 6 s; windows 93 and 95 each healer cast by target and its health then; windows 92 and 95 the side Q22's
rule gives per snapshot. **Pools toc5, toc10, toc14, toc18 left out of every figure below but the deaths** (State): 61 pulls in
window 95.

**Deaths (74 pulls).** Burrower melee 1,455, his melee 245, Penetrating Cold 200, Leeching Swarm 81, Mandibles 49, Freezing
Slash 33, Shadow Strike 23, Impale 23.

**Stop rules.** Not polished. Failure 1 stuck under Q9; Q19 keeps the loop, the prompt set the round.

**r35 (mana hold): does what it says, gains little; kept.** Window 93 > 95:

| | 93 | 95 | A | B | C | hoped |
|---|---|---|---|---|---|---|
| mana, phase 3's start (93 > 95) | 64 | 67 | 65 > 70 | 66 > 64 | 63 > 66 | 80+ |
| +60 s | 36 | 40 | 40 > 40 | 35 > 38 | 33 > 41 | 50+ |
| +120 s | 15 | 18 | 18 > 21 | 12 > 14 | 13 > 19 | 30+ |
| overheal before it | 63 | 62 | 63 > 62 | 64 > 61 | 63 > 62 | under 55 |
| deaths before it, pulls that reach it | 0.85 | 0.98 | 1.32 > 0.53 | 0.62 > 1.82 | 0.56 > 0.70 | not up |
| first tank death (medians, +s) | 113 | 129 | 114 > 139 | 109 > 125 | 122 > 120 | 130+ |

- On the full, percent of mana a minute: paladin 23 > 14, shaman 23 > 16, druid 30 > 22, priest 33 > 37 (10, 10, 12, 25
  hoped); all spent 46 > 39, 48 > 43, 45 > 44, 54 > 60. Direct heals on a carrier 10-12 casts a minute a healer > under 0.5. The
  vetoes hold (Wild Growth, Chain Heal, Holy Light 4-6 a minute).
- The freed casts go where the hold lets them: Renew, shields, Rejuvenation, Regrowth, Riptide on carriers and tanks at 90%+
  (Renew on them 4.2 > 5.8 a minute), and direct heals on tanks at 70-90% (Holy Light 5.1 > 6.8). The priest spends more
  than before; overheal hardly moves, since a lasting heal is overheal too.
- Deaths before phase 3: the median 0 in both; the mean is up through two of B's pulls (toc11, a 4:06 spike on the bear, 21;
  toc2, 0:02, 6; it died so in window 92 too). Pulls lost before it 0 of 53 > 5 of 61 (failure 4); a tank died there in 16% of
  pulls (14% of 166), a median 2 s after 90% health (3.5 s), heals landing on it. No link to the hold found.
- Kills: 4 of 53 > 11 of 61 (p 0.16; 23 of 113 in 91-92, p 0.84). The first tank's +16 s is within the windows' spread
  (112, 124, 115, 130).

**Q22 (c): the baseline (r34's focus, windows 93+95 against 91+92's split, waves no tank died in).** Side 1's two dead at a
median 27 and 34 s (31 and 40), side 0's first 43 (33), its second alive at the next landing in 70% (38); two on the tank 46%
of a wave (58) and 74% (57), burrower damage on it 2.6 (3.3) and 3.7 (2.7)k/s. Paladin first dead 24 of 105 (9 of 104). In
window 95 76% of the ranged samples on a burrower sat on the rule's side: they shoot side 1 while its tank holds more (and
on ties), and the other 24% is r34's "both of side 1 first", with the paladin holding two.

**Change (Anub'arak files only).** `GetAnubarakRangedSide` (`Jobs/AnubarakTanks.cpp`) replaces `AnubarakWeakerSide`: each usable
side tank's living burrowers with it as their victim (what `--p3sides` counts), more wins, on a tie the class rank's weaker, no
weaker one (one tank, same class) the split. One usable tank: all ranged on its side, ahead of a scarab (before: split).
`GetAnubarakDpsTarget`: `anub.dps` `more`, `weak`, `rest` (`strong` is gone); melee, caps, the skull, spheres, the late wave
and every other difficulty and phase as before. The focus latch per side stays, so a half dead pick is kept when the side
comes back. No shared code; same with or without a player. Reader: `--p3sides` gives the ranged's samples on the rule's side
and that side's changes with no burrower death (1.3 a wave in window 92, 1.6 in 95: mostly the 2-1 to 2-2 while the wave
lands; no latch needed).

**Next window should show (30 pulls; r35, r36 and r37 in it).** `--p3sides`: on the rule's side 88%+ of the ranged's burrower
samples (76), `weak` and `more` 65%+ of their seconds; side 0's first dead a median +34 s or sooner (43), its second alive at
the next landing in 60% or less (70), side 1's first +28 s (27) and second +42 s (34); two on the paladin 60% or less of a
wave (74), on side 1's tank 50% (46); the paladin 3.0k/s or less (3.7), side 1's tank 3.0k/s or less (2.6). First dead tank the
paladin in no more than 15% (23). With three tanks alive the third wave kills one in 50% or less (58-86), the second 34% or
less (34). `--healmana`: r35's 67% at the start holds. r36's marks (`history`).

**Not picked.** B's toc2 bear died at 0:02 in windows 92 and 95: his first two hits, 30k and 33k, 2 s apart, no heal between.

## Round 38 (build a0e2d1def, windows 96 and 97, changed)

**Data.** The four reports (window 96 68 pulls, r36; window 97 72, r37), windows 91, 92, 93, 95 as the baseline, 404 pulls in
all. Over them: each swarm tick charged to what had healed its victim (`--p3budget`), damage by role, target and 3 s of a
wave, healers' mana by spell and target, tank deaths, burrower Submerges, every replay below. toc5, toc10, toc14 and toc18
left out of anything against windows up to 95. Deaths, windows 96 / 97: burrower melee 1,313 / 1,419, his melee 263 / 298,
Penetrating Cold 225 / 257, swarm 86 / 79, Shadow Strike 33 / 20.

**Stop rules.** Not polished. The prompt set the round: step back.

**r36 (the anchor drag): works, kept.** `--submerges`: idle legs 150 (114 pulls) to 0 (121), third submerges 9 to 3; A 2 of 41,
B 0 of 38, C 1 of 42. P1 27.8 / 27.7 / 28.2% (p10 26.3), phase 3 from 5:49 / 5:44 / 5:42, under 7 s to spare in 4 of 120
(hoped 5:46, 1 of 10).

**r37 (Q22 c): built right, no better; kept as the user's answer, Q24 asks.**

| | split (91-92) | Q21 (93-96) | Q22 (97) | hoped |
|---|---|---|---|---|
| ranged on the rule's side | 64% | 75% | 92% | 88+ |
| side 0 / side 1 first dead, s | 33 / 31 | 43 / 27 | 37 / 27 | 34 / 28 |
| second alive at next landing, side 0 / 1 | 38 / 30% | 72 / 8 | 69 / 51 | 60 / - |
| two on the tank, side 0 / 1 | 57 / 58% | 74 / 46 | 67 / 47 | 60 / 50 |
| burrowers on the tank, k/s | 2.7 / 3.3 | 3.6 / 2.6 | 3.4 / 2.8 | 3.0 / 3.0 |
| raid, 10-60 s of phase 3, A / B / C | 192 / 185 / 194 | 185 / 181 / 186 | 186 / 180 / 188 | |
| first tank dead, mean, A / B / C | 132 / 91 / 125 | 132 / 116 / 133 | 146 / 124 / 133 | |
| third wave kills a tank, A / B / C | 53 / 100 / 50% | 64 / 78 / 55 | 38 / 89 / 92 | 50 |
| kills, A / B / C | 11/38, 1/34, 11/41 | 10/60, 3/51, 10/60 | 4/20, 0/22, 3/22 | |

Kills: split against both p 0.08; no design alone under 0.2. It costs 3% of the raid's damage (each death idles the 8 ranged on
it 2 s) and buys tanks 8-14 s (B 33, with r33-r36 in it).

**The budget and the levers** (budget in State; replay: his health per second less x k/s, a kill if he is dead before half the
raid is; kills of 10 A / B / C, windows 96-97, now 1.3 / 0.7 / 1.5): +5 2.1 / 1.0 / 1.9, +8 2.8 / 1.9 / 2.7, +10 4.1 / 1.9 /
3.1, +15 5.2 / 2.6 / 4.6, +20 5.6 / 3.9 / 5.7, +30 7.3 / 7.3 / 8.0.

1. Late waves sent under instead of killed (Q23): 3.4 / 1.2 / 3.1 more kills of 10, alone.
2. The swarm's food on the raid: 18 of 23k/s is more than it needs; reachable 4.5 (Q25), HoTs 0.7.
3. Ranged damage: warlocks' mana 4 (built), target changes 4-5 (Q24), wasted global cooldowns 2.5 (built).
4. Healers' mana, tanks' top-off, potions, Heroism's second, resistance: under 1k/s each.

**8 of 10 can't be reached at this gear by tuning:** it needs 37 / 33 / 29k/s more on him (his health is 1.3 times the DB's by the
server's setting, 16 of it), tuning found 6-7: 2-3 kills of 10. With Q23, Q24 and Q25 yes 6.5 / 5.4 / 7.4; 8 in each only if the
tanks also live 15 s longer, which Q23 should buy (a tank's burrower damage a wave 153k to about 40k, stacks gone each time)
and nothing has shown yet.

**Change (Anub'arak files only, every difficulty, same with or without a player).** `GetAnubarakManaTopUp` in `Swarm`: a warlock
bot under 60% mana with no Penetrating Cold Life Taps when 1.2k health (the `hot` line) is left; the class tap needs 45%.
Blocks in `Swarm`: `death pact` (joins the self save hold), `deterrence` with no burrower on the hunter, a DPS shaman's
`water shield` from 30% mana, `hand of freedom on party` for a tank standing still. Reader: `--p3budget`. No shared code.

**Next window should show.** `--p3budget`: wands a warlock 2 or less a phase 3 (7.4), 2+ Life Taps a warlock-minute, its mana at
+90 s 35%+ (17); ranged 60-120 s 7.6k/s+ (7.0); raid 60-120 s 165+ (159 / 159 / 162). Per phase 3: DPS Death Pacts 0.3 (2.1),
Hands of Freedom 7 (17), Deterrences 0.3 (1.8); elemental Water Shields 1 a minute (4.3). Warlock deaths before the first tank's
no more than 0.18 a pull. Kills about 2.4 / 1.3 / 2.2 of 10.

**Q23. Phase 3's late waves: send them under instead of killing them?** A burrower off Permafrost under 80% health burrows (2 s),
is away 34-37 s (45 seen) and comes back full. Killing a wave costs 3.0M, 41% of the raid's damage; sending it under 0.6-0.9M
every 40 s. From a given health of his, the side tanks would hold a landing wave off Permafrost, the ranged take each burrower
to 79% and stop, nobody stuns the burrowing, all else on him. (a) from his 22%, normally the 7:07 wave: recommended; 4.7 / 1.9 /
4.6 kills of 10 at 0.9M a wave (5.4 / 3.0 / 5.5 at 0.75M, 1.9 / 0.7 / 1.7 at 1.2M); with r38 5.8 / 3.7 / 6.1. (b) from 17%, the last
wave: 4.3 / 1.9 / 3.6. (c) every phase 3 wave: 2.3 / 0.7 / 2.5. (d) no.

**Q24. The ranged in phase 3 (Q22)?** (a) They shoot a side only while its tank holds two or more; its last one is for that side's
melee and they go to him: recommended, about +4-5k/s, with r38 4.1 / 1.9 / 3.1 kills of 10. (b) Back to the split by side: +5k/s,
tanks die 8-14 s sooner (B 33), about even. (c) Leave Q22.

**Q25. Less swarm food in phase 3?** Paladins judge Wisdom for Light (3.5k/s to non-tanks, 0.4 to tanks; every melee keeps 0.5-1.4k/s of
other healing against the 0.2 it needs) and the shadow priest drops Vampiric Embrace (1.4): (a) both, recommended: +4.5k/s, with r38
4.1 / 1.9 / 3.1 kills of 10; (b) only Light, +3k/s; (c) leave both (your calls of 2026-11-04 and -05).

## Round 39 (build 6b58fc1e0, window 100, changed)

**Data.** Window 100's two reports (66 pulls, r38), window 97's (72, r37) as the baseline, 138 traces; over them each phase 3
burrower's life second by second, side tank deaths by the burrowers on it, every Submerge cast and what broke it, taunts and what
they kept, the layouts at 141 landings. No pull before window 96 compared (toc5, toc10, toc14, toc18). Deaths, window 100: burrower
melee 1,173, his melee 201, Penetrating Cold 163, swarm 99, Mandibles 28, Shadow Strike 23, Freezing Slash 21, Impale 16.

**Stop rules.** Not polished. The prompt set the round: the user's answers.

**r38 (Life Tap, wasted global cooldowns): works, kept.**

| | window 97 | window 100 | hoped |
|---|---|---|---|
| wands a warlock, Life Taps a warlock-minute, mana at +90 s | 7.6, 2.4, 17% | 0.0, 7.1, 62% | 2, 2+, 35% |
| warlock / non-tank deaths before the first tank's, a pull | 0.15 / 1.53 | 0.19 / 1.44 | 0.18 |
| ranged 60-120 s A / B / C, k/s | 6.9 / 7.1 / 6.9 | 7.4 / 7.0 / 7.7 | 7.6 |
| raid 60-120 s A / B / C | 158 / 160 / 161 | 162 / 156 / 166 | 165 |
| Death Pacts, Freedoms, Deterrences a phase 3, Water Shields a minute | 2.1, 17, 1.8, 4.3 | 0.5, 8.2, 0.1, 0.7 | 0.3, 7, 0.3, 1 |
| first tank dead, mean, A / B / C | 142 / 129 / 134 | 125 / 127 / 129 | |
| kills of 10 A / B / C | 1.8 / 0.4 / 1.3 | 2.4 / 1.3 / 3.3 | 2.4 / 1.3 / 2.2 |

B's ranged did not gain. Kills 8 of 72 to 15 of 66 (p 0.11).

**Q23's details, from the traces.**

- *How often he does it.* A wave lands each 45 s, a sent one is back after 35.1 (2 s cast, 33 under): sent as it arrives it is back
  (+50) on the next landing's contact (+51), four on each tank, and after under 10 s on its tank it comes back on a healer. At his
  19.7% and about 85k/s kept he lives some 80 s past the 7:07 landing: that wave goes once, at most twice, the 7:52 one once.
- *So when.* A pair costs a death knight 0.7% a second, three 5-9%, one nothing: the tank may hold two, the third makes the ranged
  send one first (up + back within 8 s + landing within 12 s). Replayed over window 100's health at that landing, its rates and the
  death rates, a kill if he dies within 12 s of the first tank death, kills of 10 A / B / C: killing waves 1.4 / 0.5 / 1.9 (real
  2.4 / 1.3 / 3.3), this 4.5 / 3.3 / 5.6 with a tenth of the casts broken, 5.2 / 3.7 / 6.0 with none, 3.0 / 2.1 / 4.3 with a
  quarter. Flat in the leads (8, 12 s) and the 4.5% stop; one of each pair early, or the weaker side's, loses 0-1.
- *Where.* Landing waves are still met on the patch's rim (taunts over 32 yd are lost at 3 s in 30%, 4% under it), then led 16+ yd
  off every patch, 16-24 yd from the rim, 19 off him, 34 from healers (its tank stays there for those coming back, and for a landing
  while it holds an older one). They crawl off the patch while it is out of reach.
- *A wave on Permafrost at 22%* is killed there; if a sent wave's pick-up takes its tank off the patch first, its rest go under free.
- *The tank under 9 stacks:* it holds at most two either way; nothing else. *Main tank:* stays on him. *Healers, paladins:* stands
  unchanged (holds within their reach), Holy Wrath and other stuns wait while one goes under. *Cooldowns:* none moved; Heroism is
  one a pull (+15 s), its damage counts alike at 22%; potions go at the pull, one a combat.
- *Area damage:* only DPS bots' within 10 yd of one not due; a burrower already under 80% can't be hurt out of its cast (152 of the
  190 not stunned or killed went under), stuns and knock backs can: Shadowfury, Holy Wrath, Kidney Shot, Shockwave broke them.

**Change (Anubarak files only; heroic phase 3, same with or without a player, a human side tank's side is killed as before).** New
`AnubarakSends`, `AnubarakSendPlanner.h` (nativetest). Side tank hold, pick and Holy Wrath, strike duties, burrower guard, owners of
those under, `GetAnubarakRangedSide` (Q24: a side under two is `last`), `last` and `send` picks. Reader: `--p3sends`; `--p3sides`
counts Q24's rule and no bot dead before the wave; a burrower's Permafrost reach 9.4 yd. No shared code.

**Next window should show** (`--p3sends`, against window 100 from 22% on): he keeps 65k/s+ to the first tank death (47), that death
85 s+ after 22% (64), him at 6% or less (12.7); 85% of Submerge casts under, 85% of those back on the same tank, 230k or less a
send; three or more on a side tank 8 s or less a pull (1.2, shorter lives), no four; `unpicked` sends a fifth or less. Before 22%:
`last` and `boss` in `--p3sides`, raid 10-60 s no lower than 184. Non-tanks dead to burrowers before the first tank death no more.
Kills of 10 A / B / C 4.5 / 3 / 5.5. **Back Q23 out** at 300k+ a send, under half the casts under, or he keeps under 47k/s from 22%;
re-time it, not out, if tanks die as a wave comes back with three on one.

## Round 40 (build da72b9f32, window 104, changed)

**Data.** Window 104's two reports (63 pulls, r39), window 100's (66, r38) as the baseline, 129 traces: each pull's `--p3sends`,
every phase 3 pick-up second by second (tank and burrower positions, facing, landed hits), tank deaths by what the tank was doing.
toc5, toc10, toc14, toc18 are in (both windows are after the re-gear). Deaths: burrower melee 457 (7.3 a pull, 17.8 before), Penetrating
Cold 77, his melee 66, Impale 19, Mandibles 14, swarm 12, Shadow Strike 8, Freezing Slash 6.

**Stop rules.** Not polished: A 15 of 21 (needs 8 of 10), B 16 of 20, C 19 of 22. Kills rose 23% to 79% (A 24 to 71, B 12 to 80, C 33 to 86).

**r39's verdict, A / B / C (window 100's value): works, kept.**

| | A | B | C | hoped |
|---|---|---|---|---|
| he keeps from 22% to the first tank death, k/s (47) | 82 | 84 | 92 | 65 |
| first tank death after 22%, median, survivors counted (64) | 68 | 85 | 82 | 85 |
| him at it (12.7%) | 9.9 | 7.9 | 4.9 | 6 |
| Submerge casts that went under | 56 of 57 | 41 of 41 | 55 of 57 | 85% |
| back on the same tank, it alive till then (all) | 4 of 4 (6 of 18) | 1 of 1 (1 of 5) | 1 of 1 (1 of 7) | 85% |
| a send | 179k | 207k | 170k | 230k |
| three or more on a side tank, s a pull; four | 0.5; 0 | 0; 0 | 0.1; 0 | 8; 0 |
| `unpicked` sends | 32% | 22% | 13% | 20% |
| non-tanks dead before the first tank, to burrowers loose in phase 3, a pull (0.03) | 0.19 all | | | no more |
| kills of 10 (2.4 / 1.3 / 3.3) | 7.1 | 8.0 | 8.6 | 4.5 / 3 / 5.5 |

Only the tank death in A and C fell short. Most returns come after it and land on the raid. Unpicked ones had been held 12 s, picked 24.

**Failure picked: the side tank dies leading a sent wave to its hold.** `--p3leads` over 63 pulls (170 sent pick-ups): the tank
leaves its stand 17 yd, median; it walks 3.9 s with one in contact, 2.4 with its back to it, takes 3.0 hits (DK 3.9), stands on the
hold at +16.7 s; 26 tanks died before that (DK 17 of 61). Cause, three parts:

- *It runs out.* `reach melee` passes the swarm leash for a burrower under 40 yd from the hold and not yet on the tank, and books a 15 yd
  walk (toc22 7:10.74, `hms` 4794). The taunt lands 0.6 s later at 32 yd, the walk runs on: 13 yd out on the far side. (toc8 5:42: Charge
  and Intercept, 42 yd out, dead at 5:49.8, but 0.6 s before phase 3: the leash is phase 3's.)
- *It goes back the wrong way.* From beyond or inside its own patch the hold is on the other side (rim and hold 87 degrees apart seen from
  the patch, median, 167 at p90), and `DetourWaypoint` from inside goes out radially (toc19 7:11-7:19: (761, 119) to (756, 124), away from
  (783, 117)); or the burrower off Permafrost calls it to the patch centre first.
- *With its back to them.* `AnubarakSideTankBacksUp` refuses once one is off Permafrost, here always.

**Fix (Anubarak files only).** `AnubarakSideTankSwarmLeash` also holds for a burrower still running (victim out of its melee reach); charging
closers wait for the same; with none held the tank walks to its stand. `PickMeet` (nativetest): 9 yd off the patch, the rim's bearing turned
towards the hold until the straight way clears every patch (r39 rejected meeting them at the hold: taunts too far);
`GetAnubarakSendStand` gives meet, hold or none; a clipped walk goes by the meet; the lead backs up off Permafrost. The leash in every
phase 3, the rest heroic from 22%, 10 and 25.

**The reviewer's flag (human side tank).** `AnubarakSendsSide` no longer asks who the tank is. `anub.sendfrost`: a sent burrower on
Permafrost within 8 yd of its tank, the tank due at the hold and no 3 yd nearer it for 12 s, is killed as before until it is off it
(review: was "within 3 yd of one place", which a human moving about on his patch never met, leaving his pair at 79% for good).
The fight used no call, so a raid line plus a minimap ping (`SayToRaid`, `Ping`, both existing) to a human tank over 8 yd from the hold,
every 10 s (review: healers also keeping a human's patch in reach was backed out, a player-only branch). A bot raid: none
(1,021 stands in window 104 read, longest 10.5 s; the next window must show no `anub.sendfrost` row).

**Next window should show** (`--p3leads`, `--p3sends`): sent waves 8 yd or less off the stand (17), 1 s or less with its back to one (2.4), 2
hits or less a lead (3.0), on the hold by +13 s (16.7); tanks dead before the hold 5 or less in 60 pulls (26); first tank deaths after 22%
median +90 s or later (68 / 85 / 82), 5 or fewer of them on a lead (17); seconds loose on non-tanks in phase 3 no more than 4.9 a
pull, non-tanks they kill 0.19; r39's numbers no worse; kills of 10 A 8, B 9, C 9. **Back the leash out** (keep the meet) if loose time
doubles or the first burrower is taken 2 s later than +4.3 s.

## Round 41 (build f33624de4, window 108, question only)

**Data.** Window 108's report (59 valid of 60, r40, 2 a pool), window 107's (60, r39 after the upstream merge) as the baseline;
`--p3leads`, `--p3sends`, `--p3budget`, `--loose`, `--p3open`, `--p3waves`, `--spheres`, `--spike` on all 119, `--submerges` on
window 108's. Deaths: burrower melee 329 (5.6 a pull, 9.3 in window 107), Penetrating Cold 66, his melee 41, Impale 16, Mandibles
12, Shadow Strike 9, swarm 8, Freezing Slash 3.

**Stop rules.** Not polished, by kills (the user's done rule): A 14 of 19, B 18 of 20, C 17 of 20. Not stuck: this failure is new.

**r40's verdict (window 107 on r39 → 108 on r40): works, kept.** No back-out: loose time fell, the first pick came sooner.

| | 107 | 108 | hoped |
|---|---|---|---|
| sent lead: yards off its stand, median | 17 | 10 | 8 |
| walked with one in contact / its back to one, s | 3.3 / 1.7 | 0.9 / 0.2 | - / 1 |
| hits a lead | 2.0 | 0.4 | 2 |
| on the hold, median | +16.1 s | +15.5 s | +13 |
| tanks dead before the hold A / B / C | 5 / 7 / 9 | 2 / 2 / 1 | 5 all |
| sends with a tank death after 22% | 14 / 13 / 17 of 20 | 10 of 19 / 4 / 6 of 20 | |
| first tank death after 22%, median, survivors counted | 75 / 64 / 60 s | 92 s / none / none | 90 |
| phase 3 seconds loose on non-tanks; non-tanks killed, a pull | 4.3; 0.10 | 3.4; 0.05 | 4.9; 0.19 |
| first pick after first contact, median | 5.7 s | 4.0 s | 6.3 |
| kills of 10 | 6.5 / 7.5 / 6.5 | 7.4 / 9.0 / 8.5 | 8 / 9 / 9 |

**Not clean, by the first tank death** (17 pulls): on the hold under a pair after 22% 8 (145 deaths, 3 wipes: toc10, toc25 after
a third submerge, toc26; 5 kills over 5 with him at 1.9-5.5%: toc4, toc6, toc13, toc18, toc20); a tank patch gone for good 3
(98, 3 wipes); the opener 2 (66, 2: toc19, toc22 +6 s); within 15 s of 22% 2 (63, 2: toc9, toc14); the main tank 2 kills (25).

**Failure picked: a side loses its tank patch in phase 2.** 7 of 59 pulls, 5 wiped (5 of the 10 wipes, 164 deaths; window 107 3 of
3), `--spheres` `gone` rows:

- *For good* in toc15, toc28, toc30 (no sphere flying since P2b): the side bare into phase 3 (`no tank patch` 127-153 s), its
  burrowers never a focus, since `IsFocusableBurrower` (`AnubarakBurrowers.cpp:484`) wants Permafrost above 10% (toc30 wave 6
  side 1 focus empty 93%, `unfrosted` 91). P1c's waves lived (toc30 #392 95%, #393 96%; toc15 #314 96%, #381 62%; toc28 #401,
  #402), its tank held 3-5 and died 26-61 s into phase 3, then the raid. Each had a P2b kite patch unspent on the floor: toc30
  #203 42 yd off the side's spot, toc28 #204 59, toc15 #205 64 (23-47 from the room centre); `ServesSide`
  (`AnubarakCommon.cpp:49`) latches one only within 30 yd (`ANUBARAK_TANK_PATCH_LATCH`).
- *Back* from a flying sphere: toc22 (a grip 15 yd off, 9 s after the emerge; 7 burrowers at phase 3, a side tank dead +6 s),
  toc9 (a far grip 41 yd off; side 0 dead 7 s after 22%), toc11, toc20 (kills).
- *How it goes* (`--spike`, 667 marks in both windows): all 12 losses began with the spike within 12.5 yd of the patch. toc22's
  came before any mark: he went under 10.0 yd off side 1's, the spike rose 10.3 yd off it at 3:44.5 and stood on it at 3:49.0,
  first mark 3:53.2. At the mark under 11 yd, 6 of 6, spent at its first test (11.5 yd): re-marks from where the last kite ended
  (toc30 after Tcrgaj died 10 yd off it, toc28 after Tcreac died, toc9 after a Vanish), the submerge's first mark on a side DK by
  the patches (toc15 Tockaz 3:47.5 in its own, window 107 toc30 Tcrgaz spent the other side's). 11-14 yd, 5 of 85: ring runs
  10-20 s in passing the east patches (Known gap). Farther, 0 of 572.

**Classification: plan change.** In 7 of 12 the patch was gone when the mark went out; what a bare side does next sets a new
position or kill order.

**Q26: a side whose tank patch is gone with no sphere left to replace it.** Heroic's six spheres are all down by phase 3 in 42 of
59 pulls, so a patch the spike spends in the second submerge stays gone; nobody may shoot that side's burrowers off Permafrost
(they burrow and come back full), so its tank holds every wave until it dies: 3 of 3 wiped. 35 of 59 pulls had an unspent kite
patch on the floor at phase 3.

- (a) The bare side latches the nearest unspent patch at any distance, as a far grip already may: its tank, melee and the far-grip
  healer split follow it, him held between the two patches, sends from 22% as usual. Window 108's were 42-64 yd off the spot (24
  yd off the other side's patch), 55-69 yd from that patch. Keeping the spot where the lost patch lay would have caught toc30's
  only (19.6 yd off it; toc28's 31.7, toc15's 61.8).
- (b) Its burrowers are sent under (r39's rule) whenever its tank would hold more than two: they never die and the side gains two a
  wave, more than 35 s under can keep off one tank.
- (c) As now.

**Recommended: (a).** It reuses the far-grip layout; the cost is that side's longer walks.

**Change.** None to code or reader. Boss doc Known gaps: a bare side with no sphere left, the spike's yards at the mark. No shared
code.

**Next window should show.** No change: r40's numbers again on a second build (kills of 10 A 7+, B 9, C 8+; tanks dead before the
hold 5 or less). With Q26 (a) built: no side bare in phase 3 while a patch lies on the floor.

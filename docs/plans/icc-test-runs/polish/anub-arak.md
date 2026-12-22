# Polish log: Anub'arak (25-man heroic)

Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak`, pools `toc1`-`toc30` (design A/B/C by
(n-1) mod 3), 3 tanks and 5 healers at 25. Reader `tools/botobs/bosses/anub_arak.py` (`--help`; for this
round `--pairs`, `--p1budget`, `--frenzy`), tests in `tools/botobs/tests/test_anub_arak.py`. Mechanics,
decisions and the roster table: `docs/raids/trial-of-the-crusader/anubarak.md`. Rounds 1-42: `git show
0d6a8c262^:docs/plans/raid-test-runs/polish/anub-arak.md` and `.../polish/history/anub-arak.md` there.

## State

**Fight model.** He submerges 80 s after the engage and 74.5 s after each emerge, for 66.3 s; phase 3 at
30%, Berserk at 10 min; 35.35M health. Heroic burrower waves (4, 753k each, 2 a side tank) land 11 and 56 s
into the first phase 1, 5 and 50 s into later ones, every 45 s in phase 3. A burrower off Permafrost under
80% submerges and comes back full. It chases to 5.0 yd and swings from up to 5.83. Spider Frenzy doubles its
attack speed per other burrower within 12 yd. Phase 3: Leeching Swarm takes 30% of current health a second
and heals him by it; a side tank dies under one burrower never, two 0.4% a second, three 5.6%.

**What kills raids** (60 pulls read one by one on r40-r42's code, 17 wipes by first tank death): the main
tank on his melee under the swarm 6, a side tank on the hold under a pair 4, a third submerge 4 (all A), the
opener with phase 1's leftovers alive 3, a tank patch lost in phase 2 1.

**Status on `59a710cf1`** (window 211, 30 pulls, r43): kills A 9, B 10, C 8 of 10, the done rule met; clean 8, 9,
7; median kill 7:47. Deaths: burrower melee 98 (9 pulls), Penetrating Cold 27, his melee 19, Impale 11, Mandibles
9, Shadow Strike 3. Side tanks lost to a burrower before phase 3: 2 of 30 pulls (`649_24`, on a wave with a tank
patch missing; `649_26`, in the submerge). Third wipe `649_15`, 3.2% left. Before, on `9aed8c1b4` (window 198,
r42): 5, 7, 10 of 10; clean 4, 5, 8; 7:44; burrower melee 201; 4 pulls losing a side tank.

**Open failures, ranked** (untouched by r43, which only carries out decision 398):

1. The main tank under the swarm with the healers dry, its long defensives spent by +30 s.
2. A side tank on the hold under a pair. Untried: the patch kept between tank and burrowers; the top-off line
   by what a tank holds. Sends from 26% (the study's proposal 3) are not agreed.
3. A's third submerge: phase 3 from 7:15 on. The user wants it after two submerges. Not looked into.
4. The opener: wave 7 on phase 1's leftovers.
5. Kiters dead to the spike before phase 3 (67 in 188 pulls), most on a `patch+hand` plan with no Hand.
6. Penetrating Cold 1.3 a pull; Shadow Strike 0.2.

**Fixes in place** (all kept, all work unless said):

- Side tanks: r1, r22, r24 long defensives kept for `Swarm`; r3 hold walks back up; r5 heroic jobs by class;
  r11 held means melee range (mixed); r16 the late wave is left to them; r17 holds 14 yd apart; r18 the
  stand-in; r34 no re-picked Cleave; r40 phase 3's leash and the send meet.
- Main tank: r6 long defensives until `Swarm`; r15 the druid stays in bear form; r36 no detours on the anchor.
- Damage dealers: r9 `left`; r22 side melee in the submerge; r37 (Q22 c) phase 3's ranged on the side whose
  tank holds more; r39 sends from 22% (kills 15 of 66 to 50 of 63); r38 no Life Tap or idle tools in the swarm.
- Stops: r7, r31 (Q20 a), r33 Shadow Strike stopped in its last 2 s; r18 Submerge stuns; r29, r30 area stuns.
- Healing and mana: r26 Cold saves; r32 Innervate, mana cooldowns from 70%, the warriors' shout; r35 mana hold
  (gains little).
- Kite: r42 (Q26) no kite ends on a tank patch, spike passes near one ranked down.
- r43: burrower pairs about 17 yd apart on patches 27-34.5 yd apart, the ranged's shared side, ground spells on
  the wave's shared point (decision 398). Safe, no faster (window 211).

**Ideas rejected** (reasons in the old log): burrowers held at the patch centre (melee crossed the slow);
holds 8 yd apart (Toctaz dead at 1:36); bigger hits on test tanks; forms between waves; backing up to the
centre; the rim crawl; a taunt cap; phase 3 waves left to the side tanks before his last 10 s; another bear
defensive order; the 4 s settle and the push's 0.75; ending the late wave's leave early; ignoring waves once
low; melee's Berserk pace as a cause; sends at once or one of a pair early; Heroism moved; a bare side's
burrowers sent under; more Submerge stuns.

**User answers in force.** Done rule: 8 of 10 kills per composition on one build, whatever the deaths
(2026-11-28); "Anubarak is good enough" (2026-12-05, `3aa1dd053`); decision 398 reopens him for this change
only. Q2: one code path with or without a real player, no bot-only branch. Q3: no re-issued hold walk. Q18,
Q19: five healers at 25H. Q20 (a): the late Shadow Strike stop stays. Q22 (c): phase 3's ranged on the side
holding more, the weaker tank's on a tie, melee keep their split. Q23, Q24 (a): sends from 22%. Q25: Light and
Vampiric Embrace stay, don't ask again. Q26: side patches never stop the spike's kite. The raid should reach
phase 3 after two submerges. Army of the Dead and sends from 26% (the study's proposals 2, 3): not agreed.

**Open questions.** None. Aiming the two tank patches 27-31 yd apart for every pull is dropped: a wave in one
spell's reach takes no more of his health (window 211).

## Round 43 (HEAD 513524305, no new window, changed)

**Task.** Decision 398: the burrower pairs about 17 yd apart instead of 28, so one area spell reaches all
four, "nothing else changes in his fight in that window; out again if more side tanks die". The brief's stop
rules and its "fix every missed mechanic" step are off.

**Read.** The study `docs/plans/toc-speedrun-study/facts/anubarak.md`, window 198's report and its 30 traces
(`649_91` to `649_123`, 1797763685-838), the core's `ChaseMovementGenerator`.

**Measured first.**

- Patches are not 30 yd apart but 20.3-42.2 (median 31.7), fixed per pull by where the spheres fell.
- A burrower moves only once its tank is over 5.0 yd off (it swings to 5.83) and stops 5.0 yd short: behind a
  tank that walked 6-8 yd they trail 4.2-4.6 yd, 0.4-0.8 aside. So a pair stays where it met the tank while
  the tank backs up within that leash, and it is the meeting place that sets how far apart the pairs stand.
- Replaying that rule on 140 real pick-ups gives today's pairs back within 1.5 yd. New holds against today's,
  the 52 waves with patches 27-34.5 yd apart: pairs 18.9 yd apart (26.2), every burrower in one 8 yd spell's
  reach in 88% of waves (6), opposite ones within 12 yd never, off the ice never, too near the centre for a
  melee stand 6% (48), settled 18.8 s after landing (14.7), tanks 25 yd apart (20).
- By patch distance, waves in one spell's reach: 26 yd 100% but opposite pairs within 12 yd 4.2% of the time;
  27-30 100%, 31 94%, 32 88%, 33 82%, 34 59%, 35 26%, 36 19%, 37 0%. So 27-34.5 takes the new holds, the rest
  keeps today's: **10 of the 30 pulls**. The study's 28 s is for all of them; expect 8-10 s on the median.

**Change** (`src/Ai/Raid/ToC/Anubarak/`; no shared code):

- `Jobs/AnubarakPursuit.h` `NearHoldsOf`, `AreaAims` (pure, native tests); `Jobs/AnubarakSideTanks.cpp`
  `TrackNearHolds`, `NextNearHold`, `GetAnubarakSideTankHold`: the side tank waits at its meet, up to 11.2 yd
  from its patch toward the other, and backs up to 3 yd from the centre once its pair is on it. The late wave,
  the sends and a side without a tank keep today's holds. The wait uses r40's leash in phase 1 too
  (`AnubarakSideTankWaitsIn`): a quarter of the tanks that run out meet their pair 15+ yd off that line.
- `Jobs/AnubarakTargets.cpp` `TrackWaveAims` (`anub.together`): while one 8 yd spell reaches all of them the
  ranged share one side's focus, as in phase 3. Melee keep their side, since all four are never in reach.
- `GetAnubarakWaveArea` with `anubarak wave decay` (HIGH+9.5) and `anubarak wave area` (HIGH+4.5): Death and
  Decay, Flamestrike, Blizzard, Volley and Hurricane on the point with the most of the four and him, three or
  more and more than any point on one side reaches, at any patch distance; not under the push, nor on a sphere or
  grip duty. The burrower guards are unchanged and the point obeys them.
- Reader `--pairs`, with tests; `anub.near0`/`near1`, `anub.together`, `anub.area`.
- Review: a mage, hunter or druid on a sphere duty would have channelled on the wave instead (the two overlap in
  20 of window 198's 30 pulls, 4.9 s a pull). At three targets on either point the class's own cast stays, so far
  patches keep the focused pair's. Healers' stands behind the patches are picked against the backed-up tanks
  (`GetAnubarakSideTankRest`): against the meet, 2-3 of 5 stands lay over 39 yd from them in `649_93`, `649_96` and
  `649_97`, a second walk each. A tank drawn to the centre stays until the burrower is on the ice; it went back and
  forth 3 yd. The replay on the first 14 s too: opposite burrowers within 12 yd in 1 of 52 waves, 3.9 s.

**Holds for `navprobe`**, patches → meet → back, side 0 then side 1 (z 142.1-142.6):

| Trace | Apart | Patches | Meet | Back |
|---|---|---|---|---|
| `649_110` | 27.8 | (776.9, 152.4) (775.7, 124.5) | (776.5, 143.7) (776.1, 133.2) | (776.8, 149.4) (775.8, 127.5) |
| `649_96` | 28.9 | (782.8, 145.6) (762.0, 125.5) | (776.2, 139.2) (768.6, 131.9) | (780.6, 143.5) (764.1, 127.6) |
| `649_100` | 30.7 | (776.2, 152.8) (761.9, 125.6) | (771.5, 143.9) (766.6, 134.5) | (774.8, 150.1) (763.3, 128.3) |
| `649_101` | 31.1 | (781.3, 148.2) (775.8, 117.6) | (779.5, 138.1) (777.6, 127.7) | (780.8, 145.2) (776.3, 120.5) |
| `649_97` | 31.2 | (779.9, 153.4) (748.8, 155.9) | (769.6, 154.2) (759.0, 155.1) | (776.9, 153.6) (751.8, 155.7) |
| `649_105` | 31.3 | (783.5, 156.9) (773.3, 127.3) | (780.1, 147.1) (776.6, 137.1) | (782.5, 154.0) (774.3, 130.2) |
| `649_93` | 31.7 | (785.5, 153.9) (764.2, 130.6) | (778.4, 146.2) (771.3, 138.3) | (783.5, 151.7) (766.2, 132.8) |
| `649_118` | 33.4 | (783.9, 157.7) (776.7, 125.1) | (781.5, 146.8) (779.1, 136.1) | (783.3, 154.8) (777.3, 128.1) |
| `649_103` | 33.9 | (783.8, 143.9) (769.7, 113.1) | (779.1, 133.7) (774.3, 123.3) | (782.5, 141.2) (770.9, 115.8) |
| `649_108` | 34.1 | (776.0, 143.9) (769.7, 110.4) | (773.9, 132.9) (771.7, 121.4) | (775.4, 140.9) (770.2, 113.4) |

In game every hold is floor-checked as the patches latch; one that fails keeps today's holds for that pull.

**Next window (25H, 30 pulls) should show**, before in brackets, on the first wave of each phase 1 with the
patches 27-34.5 yd apart (`--pairs`):

- the pairs 20 yd apart or less in the median (24.3), every burrower and him in one spell's reach in 60% of
  samples or more (9.5%), held burrowers off the ice 2% or less (0.2%);
- him losing 17.5% or more in the first phase 1's first wave (15.5%);
- Volley and Blizzard on over 4 targets a tick (2.9, combat logs), `anub.area` casts at 4 or more;
- over all pulls: median kill 7:36 or less (7:44).

**Back out** if more than 4 of 30 pulls lose a side tank to a burrower before phase 3, or if opposite burrowers
sit within 12 yd in over 2.5% of samples (0.16%).

**Result** (window 211, `59a710cf1`, 11 pulls in the range): no back-out fires, every speed aim missed.

- Side tanks lost before phase 3: 2 pulls. Opposite burrowers within 12 yd: 0.27% of phase 1 samples, 0.73 in the
  range.
- In the range: pairs 22.0 yd apart (24.1), in reach in 36% of samples (9), off the ice 0.9%; him 16.0% in the first
  wave (15.3), 13.0 in the later first waves (12.2). Patches 27-31 yd: 70%+ of samples in reach in 10 of 16 waves;
  31-34.5: none of 14, the pairs 24.4 yd apart, wider than the replay's 88%. Not looked into.
- Waves in reach against the rest, him: 15.3 and 15.6% in the first wave, 11.9 and 12.4 in the later ones.
- Targets a tick at fight 22-44 s, combat logs: Volley 3.1, Blizzard 3.0 (2.9); at 27-31 yd 3.6 and 3.3.
- Median kill 7:47, phase 3 from 5:39 (5:41), its length in kills 126 s (124).

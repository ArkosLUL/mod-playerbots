# Polish history: Anub'arak

Older rounds of [the polish log](../anub-arak.md), oldest first. Rounds up to 42:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/history/anub-arak.md`.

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

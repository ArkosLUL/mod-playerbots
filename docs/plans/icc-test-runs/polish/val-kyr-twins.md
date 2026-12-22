# Polish log: Twin Val'kyr (25H, 25N)

Trace slug `val-kyr-twins`, raid `toc`, scenario `totc-twins`, pools `toc1`-`toc30` (design A/B/C by
(n-1) mod 3). Reader `tools/botobs/bosses/val_kyr_twins.py` (`--summary` is the banner, `--deaths` and
`--specials`; `--window <report>` pools a window's reach, steps and kill times), tests in
`tools/botobs/tests/test_val_kyr_twins.py`, native tests `tools/nativetest/twin_valkyr_*_test.cpp`.
Mechanics and the whole plan: `docs/raids/trial-of-the-crusader/twin-valkyr.md`. Rounds 1-4:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/val-kyr-twins.md`.

## State

**Fight model.** One shared health pool; each twin's Surge hits every holder of the other colour every
2 s. A special every 45 s: a Vortex kills the wrong colour, a Pact shield must break inside 15 s or
the twins heal 50%. Orbs roam at 7 yd/s and blast 6 yd. Berserk at 6 min heroic. The raid stacks beside
a portal of the colour it doesn't hold, soakers ring it, the tanks stand 13 yd off the stack past the
portal, the twins between them. What kills raids: a healed Pact, then berserk or a slow collapse, and
harmful orbs on the stack.

**Compositions** (25H, `9aed8c1b4`, 28 valid pulls): A 9 of 9 clean, B 9 of 10, C 8 of 9; 27 kills,
median 4:07 from the engage. Not clean: toc5 (B, a kill with 13 dead), toc24 (C, berserk at 6:00). 25N
was never pulled.

**Done call.** Passed the done rule on `e2c25d67a` (25H and 10H) and closed. Reopened 2026-12-22 for
decision 392 only: the stop rules don't apply.

**Open failures, ranked.**

1. The twins hover off the stack: round 5, untested.
2. Harmful orbs on the stack, slow kills after Pact swaps, lust-backed brutes that heal: the boss
   doc's `## Test runs`, not picked.

**Fixes in place.**

- r1-r3: harness pulls, the guides' stack, soak staging, orb cover, tank stance first: work.
- r4: no heroic brute without lust, the wall soak slot: works (clean 10/9/10 at 25H, 9/10/10 at 10H).
- r5: the tanks step in for a twin off the stack: verdict in the next window.

**Tried and rejected.** The door plan (orb stalkers among its stands), the 2026-10 centre stack without
soakers, Touch swaps, an opener taunt on a twin already on her tank.

**User answers in force.** Soakers are ranged DPS only; Aura Mastery plus Divine Sacrifice while the
soakers are away; soakers wait by Light 1 before the pull; brute a Pact of the raid's own colour only
with lust; one soak slot behind the tanks. Decision 392: a twin parked out of the melee's reach is
brought back by her tank stepping toward the raid until she follows, then stepping back; the stack, the
soakers and the tank spots stay where they are.

**Open questions.** None.

## Round 5 (2026-12-22, decision 392)

**Data.** All 77 traces on disk (12-02 to 12-20, all 25H), both window reports of `9aed8c1b4`, the
core's `ChaseMovementGenerator`.

**Verdict on r4.** Holds: every composition over the 8-of-10 bar on `9aed8c1b4`.

**Baseline** (`--window` on `9aed8c1b4`'s 28 pulls; held time is from 10 s after the engage and each
camp change):

| | all | A | B | C |
|---|---|---|---|---|
| neither twin in true melee reach (11.8 yd in 3D) | 48% | 50% | 52% | 44% |
| neither within 12 yd flat, decision 392's measure | 25% | 21% | 32% | 23% |
| Fjola / Eydis over 10 yd off the stack | 65 / 76% | 67 / 69% | 65 / 82% | 63 / 75% |
| melee behind the twin they hit | 92% | 94% | 91% | 92% |
| kills, median from the engage | 27 of 28, 4:07 | 4:07 | 4:13 | 4:03 |

The 26% of the decision is the flat measure, which counts a twin 10.2-12 yd off as in reach although no
swing lands there. Compare the next window on both rows. Tank deaths: 6 in 2 of the 28 pulls (toc5's
collapse, toc24's berserk).

**Root cause.** 14.5 out-of-reach episodes a pull, 795 of 3 s or more over the 77, 27 s long on average;
in nine of ten the tank had been over 3.4 yd off its spot in the 4 s before (88% of the times she left
the stack, against 40% of the samples with her on it). She doesn't move while her tank is within 6.7 yd
of her on the ground, on any side; past that she flies at 10.4 yd/s to a point 2 yd beyond a moving tank
and stops up to 0.4 s after it stands still (`TargetedMovementGenerator.cpp` `DoUpdate`; 675 tank walks
in the traces match a replay of it). So an orb dodge, or the last yards of the walk back from the lead
point, puts her on top of her tank 13 yd off the stack, and the tank's return to its spot no longer
moves her. The one lead only started from 7.5 yd off the spot.

**Fix** (`Classes/TwinValkyrActions.cpp` `StepDue`, `StepsIn`, `JudgeStep`, `WalkToSpot`; numbers in
`Jobs/TwinValkyrTankStep.h`, gates in `TwinValkyrStepOpen` and `TwinOrbStepClear`).

- The step: out along the tank's own lane to 7.5 yd past her plus 0.8 for each yard she is beyond 10 off
  the stack, never past the stack; wait 0.6 s and until she stops; walk home. Lanes 5 yd apart, so the
  tanks never cross.
- The walk home stops up to 2.4 yd short of the spot when going on would pull her back out (she follows
  past 6.7 yd). Without that a replay kept only two thirds of the steps. It holds for every walk home.
- Replayed on 466 parked twins from the traces: 99-100% end inside 10 yd of the stack (median 6.4, p90
  8.9), 3.1 s a step; with a twin that holds to 9.1 yd (down on the floor) 44% on the first step and all
  by the third, hence the 2 yd deeper after each miss.
- While her tank stands past her, about 3 s a step, she faces the stack; the walk home turns her back.
  Twin Spike and her swings hit only him.
- A miss is counted once he is home and she has stopped, and no step starts before that. Counted as he
  turned back, a walk home that dragged her out again read as a hit: steps would repeat every 3 s
  without ever reaching the 15 s pause.
- The orb gate: 48% of steps start at once, 1.2 s mean wait, 3.3 s at p90.
- Expected from those: about 5 s out of reach per episode instead of 27.

**New coordinates for navprobe** (z 394.6). The lanes run from each tank spot to level with the stack:
Light camp Fjola (590.8, 170.3) to (581.6, 161.1), Eydis (594.3, 166.8) to (585.1, 157.5), a lone tank
(592.6, 168.5) to (583.4, 159.3); Dark camp Fjola (594.2, 113.0) to (585.0, 122.1), Eydis (590.7, 109.4)
to (581.5, 118.5), a lone tank (592.5, 111.2) to (583.2, 120.3). Players stood within 1.5 yd of the
points from the portal inward in 41-76 of the 77 traces.

**Retunes with their back-outs.**

- Step 7.5 yd past her: 9 if under 80% of steps read `in`.
- Home up to 2.4 yd short: 0 if a soak catch or a tank death traces to a tank short of its spot.
- Pause 3 s, 15 after three misses: 6 and 30 if melee behind falls under 90%.
- The whole step goes if tank deaths outside a collapse or berserk pass 3 in 28 pulls or the median kill
  is slower than 4:10.

**Reader.** `--reach` (one pull) and `--window <report>` (pooled, by composition), from the four
`tv_*.py` scratch scripts; `tv.step` probe on the tanks.

**Next window should show** (25H and 25N): neither twin in reach under 10% on the flat row and well
under 48% on the true one, melee behind 90% or more, most steps `in` in about 3-4 s, median 25H kill
under 4:10, 27 kills of 28 or better, no more tank deaths than above.

**Result, window 209:** every aim met. 25H 29 of 30 kills at 3:23 (4:07), 25N 30 of 30 at 2:21; neither
twin in reach 7% flat and 12% true (25, 48), melee behind 93 and 90%, steps `in` 78 and 76% in 3.4 s.
The 9 yd back-out (under 80% `in`) fired and is not taken up: the kill time is well past the aim.

**Questions for the user.** None.

**Shared code.** None changed.

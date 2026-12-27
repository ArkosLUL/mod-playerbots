# Blood Prince Council round 23: the last two picks of the video study, and Bloodlust at normal

Scenario `icc-blood-prince-council`, 25 heroic first, one code path for every size and difficulty. The tactics are the user's picks (decision 427 in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`): build them as written. Round 22 built the others.

**Source, read it first:** `docs/plans/council-video-study/council-video-study.PLAN.md` § Proposals, rows 3 and 5, with the back-outs under the table;
`facts/ours.md` and `facts/walks.md` beside it. Round 22, with its table of aims: `docs/plans/icc-test-runs/polish/blood-prince-council.md`.

**The changes, one commit each:**

1. **Proposal 5, bomb shooters** (`Jobs/BloodPrincesBombs.cpp`: `AssignBombs`, `ShotFor`). A bomb is shot from 7 s before it lands, whether it still
   rises or not, under a height limit; no second cast while a shot flies. Nobody in reach: the one who arrives first, and a second spot when a vortex
   covers the first. "Bombs only when low" is softened by the user's pick, not gone: a bomb a pet or a bot follows up reaches the Blood-Queen at z 402.
2. **Proposal 3's second half:** dealers outside Keleseth's melee reach stop at 110% of his holder's threat, not at 90% (`BRAKE_CAP`,
   `Jobs/BloodPrincesTargets.cpp`). Those inside keep 90%. Its condition is met: round 22's threat holds, see the table.
3. **Bloodlust at 25 normal** comes in 15 of 30 pulls, at a median 2:30, against 30 of 30 at 0:07 on heroic. Find why from the 25N pulls and the shared
   lust's own conditions (the study's row 4 names one: a boss a tank spec has held), and get it into the opener at every size from this boss's own files.

**Baseline and round 22's verdict:** window 239, 30 pulls a size, all kills, 25H median 3:24, 25N 3:20. Its traces are named at the end of the two pages.
The reader's `--changes` and `--guide` figures over them are already read, do not run it again: `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/window257/bpc/25h-job8.txt` and `25n-job4.txt`
beside it. Page for 25N: `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/window257/bpc/page25n.md`. Every row of round 22's table stays inside its back-out:

| Row | was | 25H | 25N |
|---|---|---|---|
| under the floor | 6 of 30 pulls | 0 | 0 |
| Bloodlust | 2 of 30 | 30, at 0:07 | 15, at 2:30 |
| Keleseth on a member not holding him | 19 of 28 kills | 4 of 30 | 2 of 30 |
| dealers braked from 0:40 | 45 to 51% | 28% | 8% |
| own places, yards a pull | 4,322 | 1,446 | 1,146 |
| ranged out of reach V/K/T | 8/27/18% | 11/10/13%, 13 in Taldaram's phase against a limit of 12 | 7/7/8% |
| bombs landing a pull | 2.9 | 2.1 | 1.7 |

So one limit is broken by a point: say whether round 22's places cause it and mend it if the fix is small.

**Back-outs for this round, over 30 pulls:** 5: over 3.0 landings a pull or a bomb over 25 yd up. 3: Keleseth on a member not holding him in over 9 of 30
kills. Bloodlust: a dealer killed by Valanar's melee in his first phase. Aims are yours to state from the pulls, as a table in the polish log: landings a
pull, seconds of cast time bombs cost the shooters, share braked, kill time.

**What must still hold:** hands off a bomb but for its shooter and the duty pet; no pets on bombs all fight (they climb); own places keep their walking;
154, 161, 163, 257, 265 and 266 under "User answers in force".

**When done:** round 22's verdict and round 23 in the polish log, the boss doc's Duties and Known gaps true to the code, the reader's rows for the changes
with a test, this file deleted once the log carries it.

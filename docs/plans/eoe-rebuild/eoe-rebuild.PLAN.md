# Malygos: less code, cheaper, no flip-flopping, same results

The user's ask (2026-12-28): "I want you to be an orchestrator of the loop that starts a workflow that simplifies the
strategy; fixes hot paths, group scans, etc to ensure the strategy is optimized in terms of performance; ensures that there
are no bot jittering/oscillation/flip flopping between two targets. It is also important to ensure that the results of clean
kills, median kill time do not drop. Let's do this for EoE"

Scope: `src/Ai/Raid/EoE/` (31 files, 6,516 lines, 5,044 of them code without blanks, comments and includes), both Phase 1s
(normal and `Playerbots.MalygosSpeedKill`), Phase 2 and Phase 3, 10 and 25. Model and method: the closed raid rebuild
(`git show 021af51d2:docs/plans/raid-rebuild/raid-rebuild.PLAN.md`).

## Status

| Step | State |
|---|---|
| Flip-flop figures of the old code | done, "Limits" below; causes in [eoe-rebuild.FLIPS.md](eoe-rebuild.FLIPS.md) once the analyst answers |
| The user's go for "What the go covers" | given, 2026-12-28 |
| Window 0, old code: results and timing | open |
| Round 1, rewrite and hot paths | open |
| Round 2, flip-flops | open |

## The loop

The orchestrator runs the rounds. One round is one run of the workflow `build-toc-wt/raid-simplify-lane.js`: a lead does the
work on branch `rr/eoe` in worktree `build-toc-wt/rr-eoe`, then one fresh reviewer compares old with new and fixes what it
finds. Brief: [g-rebuild.PLAN.md](g-rebuild.PLAN.md).

1. **Window 0** on the old code (below). The lead of round 1 may start beside it with 3 compile jobs.
2. **Round 1, same play:** the row helpers in place of the classes, one view of the fight per bot and tick, then the hot
   paths. `tools/pblint/contract.py` must show no unexplained difference. Merge, window, verdict.
3. **Round 2, flip-flops:** each cause in `eoe-rebuild.FLIPS.md` gets its own commit, so one that costs kills goes alone. Merge,
   window, verdict.
4. **More rounds** only for a limit that was missed: read the traces, fix the cause, one commit each.
5. **Stop** when every limit is met, or after round 4 with a question to the user. Then the lasting facts move to
   `docs/raids/eye-of-eternity.md` and this folder goes.

Rounds 1 and 2 stay apart so that a drop in results names its round.

## Windows

The server is shared: the session "Raid progression loop" holds it and says when `src/` is free. Traces are read only while no
window runs, or by one low-priority process. The setting for the speed kill is server-wide (`AC_PLAYERBOTS_MALYGOS_SPEED_KILL`
in a compose file of its own window), so its raids never share a window with normal ones.

| Pulls | Window 0, old code | After each round |
|---|---|---|
| 25N, normal | 30 | 30 |
| 10N, normal | 30, same window | 30, same window |
| 25N, speed kill | none: 30 pulls of window 234 | 30 |
| Timing with `pmon`, 25N normal and speed kill | 10 each | 10 each after round 1 and at the end |

Timing: `build-toc-wt/perf/_pmon/pmon_window.py` and `compare_dumps.py`, a row's cost per bot pass, never totals a second.
Missed by a kill or two, or by under 5% of kill time: 30 more pulls before a verdict.

## Limits

**Results**, against window 0 (speed kill: window 234, 30 clean kills of 30, median 4:23, average 4:28). Older normal pulls:
57 clean of 60, no wipe, medians 6:04 to 6:21 (`3d49bc45e`); 10N 26 kills of 30 at 8:04 (`d0bdaba21`).

- Clean kills: no fewer than the old code's less one a design, and no design under 8 of 10.
- Median kill time: at most 3% over the old code's. The goal is not slower at all.
- Every row that ran before still runs (`coverage_compare.py`); in round 2 only the rows the fixes name may run less.
- `malygos.py --guide`: no tactic fails in more pulls than before.

**Server time:** Malygos' rows cost less per bot pass than in window 0, and no single row costs more without a reason.

**Flip-flops**, a pull, summed over the raid: `eoe_jitter.py` and `suspects.py`. Old code:

| | normal 25 (30 pulls) | speed kill (30 pulls) | after round 2 |
|---|---|---|---|
| goal flips: sent to B and back to A within 3 s | 79 | 31 | a quarter |
| turnbacks: walked one way, then back, within 1 s | 72 | 39 | half |
| target flips A, B, A within 3 s | 26 | 3 | only targets that died or left reach |
| pulls with two movers pacing a bot (`suspects.py`) | 30 of 30 | 24 of 30 | none in Phase 1 and 3, under 5 of 30 in Phase 2 |

The biggest: the tank between `malygos position` and `reach melee` in Phase 1 (21 goal flips a normal pull); melee in
Phase 2 between `set behind`, `reach melee` and `malygos board disk`; ranged between Malygos and a Power Spark (19). A raider
without a drake in Phase 3 plays Phase 1 at height 0, where the platform was, for minutes (6 of 30 pulls).

Lists of the reference traces and the old figures: `build-toc-wt/perf/_pmon/eoe-refs/`.

## Settled

- Both Phase 1s keep every tactic, place, distance, time and threshold (the boss doc's **User call** marks and
  `docs/plans/icc-test-runs/polish/malygos.md`, "The user's, not to retune"). Round 2 may add a margin, a latch, a rule that
  silences one of two movers, or separate start and stop distances, and names each in the boss doc.
- Mistakes found in the old code, but not a flip-flop, are copied and listed here; the user picks which get fixed. A crash or a
  read of freed memory is fixed at once.
- Everything a boss needs stays in his folder: no change to shared raid code or class code.
- Names and results that `RaidPrePull.cpp`, `RaidStrategyContext.h`, `RaidObsConfig.cpp` and the configuration read stay as they
  are.
- Upstream draft PR #2877 is not part of this.

## What the go covers

Worktree `build-toc-wt/rr-eoe` with branch `rr/eoe` and commits there; the merge into `Custom` of each round that passed its
review and checks; the server builds, restarts and windows above, timed with the progression loop's session. Not covered: a
push, a revert, a tactic change.

## Old mistakes found

None yet.

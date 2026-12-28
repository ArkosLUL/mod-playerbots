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
| Flip-flops of the old code | measured ("Limits" below), causes and fixes in [eoe-rebuild.FLIPS.md](eoe-rebuild.FLIPS.md) |
| The user's go for "What the go covers" | given, 2026-12-28 |
| Window 0, old code: results and timing | 60 result pulls done ("Limits" below), reports in `build-toc-wt/perf/_pmon/eoe-refs/`; timing runs done, `build-toc-wt/perf/_pmon/eoe-before/{normal,speed}` (`2ec4d1f28`, `cc967baf5`) |
| Round 1, rewrite and hot paths | done and reviewed 2026-12-28, `dff7bafb5` to `d3313bbd5` on `rr/eoe`: code lines 5,044 to 4,101. Merged as `54c9858d5`; its pulls are ordered, timing goes to `build-toc-wt/perf/_pmon/eoe-after1/{normal,speed}` |
| Round 1, result, speed kill off | 25N (window 268): 29 of 30 clean, median 6:10, flip-flops as before. **Server time missed:** Malygos' rows cost 5 to 6% more a bot pass than before (`malygos target` -47%, but +0.6 executed actions and +23 multiplier calls a pass, because four rows found nothing to do only in `Execute`). Fix: `74555e935`, goes in with round 2. `malygos tick` +1 µs a pass stays: it builds the view that the other rows read. 10N: 23 of 30, median 7:48 (old 23, 7:37) |
| Round 1, speed kill on | timing raids (window 269): 10 of 10 clean, median 4:17, two slow ones in B (5:02, 6:28); server time +7% a pass, same cause. The 30 pulls: 30 of 30 clean, median 4:26 (A 4:22, B 4:37, C 4:44), average 4:47, within the limits. The average is up because 11 of 40 kills (timing raids included) took 5:00 or more, old 4 of 40. That is spawn luck: a Power Spark that spawns less than 8 s before a Vortex always reaches him, in both builds, and the script's random timer gave 8 such sparks against 4. Spawn to first grip is the same (median 12.5 s, old 12.4), so is grip to Banish (1.4 s, old 1.3) |
| Round 2, flip-flops | done and reviewed 2026-12-28, `2b219997a` to `9020e2206` on `rr/eoe`, plus `74555e935` and `772f188f1` (also reviewed); merged as `70e2e8723`, pulled in window 270 with the speed kill off only |
| Round 2, result, speed kill off (window 270) | 25N: 30 of 30 clean, median 6:01, the ten timing raids 10 of 10. 10N: 28 of 30, median 7:51, 14 s over the old code and 1 s over the limit. Phases 1 and 2 are as long as before, the drake phase has a median of 198 s against 172 s; round 2 changed nothing in its attack code, so 30 more pulls decide. Flip-flops a pull: goal 19.6, turnbacks 43.2, targets 5.0 without Power Sparks (aim 2, see round 3). **Server time met:** Malygos' rows 1% under the old code net of the server's own speed, 8% without the timer's cost (0.024 µs a call; round 2 has 141 calls a pass against 118). Pools, Surge damage and row coverage as before |
| Round 3, targets and rules | done and reviewed 2026-12-28, `762878f16`, `5a9ff003e`, `73c491646` on `rr/eoe`: ranged swap add for add of one kind only from out of reach to in reach, in place of fix 6's margin (replay on 30 pulls: 1.4 swaps back a pull against 3.1, target in reach 70% of the time against 67%), and three pairs of rules merged. Merged as `8e31f5fac`: window 271 runs the speed kill (timing in `eoe-after3/speed`, then 30 pulls), window 272 30 at 25N and 30 at 10N with it off |
| Round 3, result, speed kill on (window 271) | 30 of 30 clean, median 4:28 (4:25 with the timing raids), within the limits. Flip-flops a pull: targets 2.8, goal 17.6, turnbacks 34.0 |
| Round 3, result, speed kill off (window 272) | 25N: 30 of 30 clean, median 6:10 (limit 6:17). Flip-flops a pull: targets 20.9, of which 18.0 are the swap to a Power Spark and back, goal 20.9, turnbacks 46.8 (`eoe-refs/jitter-round3-25n.json`). 10N: 29 of 30 clean, median 7:49 (old code 7:37, limit 7:50), targets 9.3, goal 18.0, turnbacks 21.0 (`eoe-refs/jitter-round3-10n.json`) |
| Round 4, performance advice | brighton-chi's rules held against the code: [eoe-rebuild.PERF-ADVICE.md](eoe-rebuild.PERF-ADVICE.md). `e28da1b79` (tank hold timer moves once a tick, all raids) and `3b1f9700d` on `rr/eoe`, reviewed (`505cc7008`: a main tank without tank strategy never waits), merged as `c534348a3`. Taken: findings 1, 2, 4, 5, 7 (energy check in front, the full check stays, or a refused cast counts as done), 8, 11 to 15, and of 3 only "in combat" before the state lookup. Left: 6, 9, 10 (too small), 16 (would make timed stuns late), 17 (wrong: `CountPools` runs while the view is built, `CreaturesOf` would call itself without end). 18 to 20 belong to #2876, #2985 and the countdown PR. Window 274 runs 30 pulls at 25N with the speed kill on, window 275 30 with it off |
| Round 4, result, speed kill on (window 274) | 30 of 30 clean, median 4:22 (round 3 4:28). Flip-flops a pull: targets 2.0, goal 17.7, turnbacks 30.3 (`eoe-refs/jitter-round4-speed.json`). |
| Round 4, result, speed kill off (window 275) | 25N: 30 of 30 clean, median 6:00 (old code 6:06, limit 6:17); the build also holds the druids' form after Rebirth (`ec5f27c32`). Flip-flops a pull: targets 19.9 (old 25.8), of which 15.9 are the swap to a Power Spark and back, goal 23.1 (old 79.3), turnbacks 43.4 (old 71.5) (`eoe-refs/jitter-round4-25n.json`). |
| Round 4, server time, speed kill off (before window 276) | 10 of 10 clean, dump in `eoe-after4/normal`. Raid code costs 7.7% less a bot pass than the old code, net of the server's own speed (round 2: 0.6% less): actions -23%, multipliers +1%, triggers +10%, nearly all of it `malygos tick`, which builds the view the other rows read. One run a build, and trace readers ran beside its first minute, so read it as "not dearer", not as an exact figure. |
| Round 4, server time, speed kill on (before window 277) | 10 of 10 killed, dump in `eoe-after4/speed`. Raid code costs 8.1% less a bot pass than the old code, net of the server's own speed: actions -17.5%, multipliers -6.1%, triggers -2.8%. The server-time limit is met with the speed kill on and off |
| Round 4, 10N (window 276) | 28 of 30 clean (old code 23), median 8:00, 10 s over the limit of 7:50; by design 8:03, 8:14, 7:49. Both wipes come after 10:30 and are Arcane Storm deaths only, the old code's cause. Part of the gap is which pulls the median counts: the old one leaves out 7 wipes, the new one 2. With a wipe counted as the slowest pull the medians are 8:06 and 7:54. Drake phase over all pulls: 97 s from its start to 30% health against 100 s, and all 30 pulls reach 20% against 27. No verdict yet: 30 more pulls run with round 5. Flip-flops a pull as in round 3: targets 10.9, goal 18.5, turnbacks 21.4 (`eoe-refs/jitter-round4-10n.json`) |
| Round 5, old mistakes | the user's yes, 2026-12-28: the five mistakes left under "Old mistakes found", reviewed by a fresh agent, no bug found. Merged as `ded1e7e6a` with the tinker, ready check and healer commits of `rr/eoe`. Pulls: window 280 30 at 10N (they also decide round 4's 10N median) and 30 at 25N with the speed kill off, window 281 30 with it on |
| Round 5, speed kill off (window 280) | Reports in `eoe-refs/w280-malygos-*.md`. 25N: 29 of 30 clean, median 6:09 (limit 6:17). The lost pull is a new kind and its cause is open: `616_86_malygos_1798497706`, design A, an Arcane Breath at 0:28 caught 11 raiders standing with the main tank, 10 died, wipe at 1:48 with him at 92%. 10N: 29 of 30 clean, median 8:02. With window 276 that is 57 of 60 clean at 8:02 against 23 of 30 at 7:37: 12 s over the limit of 7:50. With wipes counted as the slowest pulls it is 8:04 against 7:54; that gap of 10 s has a 90% range of -7 to +35 s, so 60 pulls do not prove the new code slower, nor that it is not. All three wipes come after 10:30 and are Arcane Storm deaths, as in the old code |

## Next steps (2026-12-29, 00:55)

1. Find the cause of window 280's lost 25N pull. Known: he stood still at (717, 1265) facing the raid from 0:20.4 on, with the main
   tank (721, 1269) and the raid (728, 1276) both in front of him, so the first breath took both. Before that `malygos position` sent
   the main tank to (734, 1282) at 0:17.5 and to (721, 1269) at 0:19.9. Open: whether kills show the same first walk, and which rule
   turns him there but not here (the countdown's pull, `cd44fb891`, or round 5). Trace copy in `eoe-refs/`, scripts `wipe2.py` and
   `wipe3.py` in `build-toc-wt/eoe-ingame/eoe`. Then read the window's flip-flops against `eoe-refs/jitter-round4-*.json`. Read the 30
   pulls with the speed kill on, which come first in the next server session and from the same build. Until those have run, nothing goes
   into `src/` or `conf/` on `Custom`. Ask the user whether 8:02 at 10N is fine for 95% clean kills in place of 77%.
2. In-game test of the countdown and Malygos PRs on the temporary server (user's yes, 2026-12-28). Everything lies in
   `build-toc-wt/eoe-ingame/ingame`: `tree-eoe` holds the merged sources (`eoe-malygos-port` + `raid-healer-combat-mode`, with the
   switch `EOETEST_HEALER_OFF`), `apply-eoe.sh` copies them into the volume `prtest-src` and builds (stopped after 49 of 739 files; run
   it again, it goes on), `up.sh <run> [-e NAME=VALUE]`, `down.sh`, `pair.sh <run> "<tests>" [-e ...]`. Start `prtest-db` first
   (`docker start prtest-db`), and apply `banish.sql` to `a_world` for the speed kill. Tests in `ghost/`: `TestCountdown`,
   `TestCountdownGluth`, `TestCountdownMarrowgar`, `TestReadyCheckOff` (with `AC_PLAYERBOTS_APPLY_INSTANCE_STRATEGIES=0`),
   `TestMalygosTen`, `TestMalygosSpeed` (with `AC_PLAYERBOTS_MALYGOS_SPEED_KILL=1`). Not written yet: a human main tank, Kel'Thuzad.
   Tell the session "Raid progression loop" before a build. None of these new tests has run yet.
3. Fill the TODOs in the two PR texts, then ask the user for the go on texts, push and opening as drafts.
4. Tell the session "Playerbots, individual-progression, and AzerothCore contributions" when `prtest-*` can go.
5. Bring the rest of "What `Custom` takes over" in [eoe-rebuild.COUNTDOWN-PR.md](eoe-rebuild.COUNTDOWN-PR.md) to `Custom`.
6. Close the loop: lasting facts to `docs/raids/eye-of-eternity.md`, delete this folder.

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

**Results** of the old code:

| | clean kills | kills | median | by design (A, B, C) |
|---|---|---|---|---|
| 25N, window 0 (`a3b22a94c`) | 30 of 30 | 30 | 6:06 | 6:04, 6:13, 6:20 |
| 25N, older (`3d49bc45e`) | 57 of 60 | 60 | 6:04 to 6:21 | |
| 10N, window 0 | 23 of 30 | 23 | 7:37 | 9, 6 and 8 kills; B's deaths are to Arcane Storm |
| 10N, older (`d0bdaba21`) | 26 of 30 | 26 | 8:04 | |
| speed kill, window 234 (`be4cc1a46`) | 30 of 30 | 30 | 4:23, average 4:28 | 4:26, 4:16, 4:24 |

The old code's ten timing raids with the speed kill off: 10 of 10 clean, median 6:40, from 5:29 to 7:32. Over both windows one
kill varies by about 30 s, so the median of ten raids says little and that of 30 is good to about 7 s.

- Clean kills at 25: no design loses more than one. At 10 the old code itself swings from 23 to 26 of 30: under 22, or under 23 with
  another cause than Arcane Storm, 30 more pulls decide.
- Median kill time: at most 3% over the old code's. The goal is not slower at all.
- Every row that ran before still runs (`coverage_compare.py`); in round 2 only the rows the fixes name may run less.
- `malygos.py --guide`: no tactic fails in more pulls than before.

**Server time:** Malygos' rows cost less per bot pass than in window 0, and no single row costs more without a reason.

**Flip-flops**, a pull, summed over the raid: `eoe_jitter.py` and `suspects.py`. Old code:

| | normal 25 (30 pulls) | speed kill (30 pulls) | after round 2 |
|---|---|---|---|
| goal flips: sent to B and back to A within 3 s | 79 | 31 | 27 and 20 |
| turnbacks: walked one way, then back, within 1 s | 72 | 39 | 45 and 30 |
| target flips A, B, A within 3 s, without the 19 at Power Sparks | 7 | 3 | 2 and 2 |
| `malygos position` against `reach melee` in `suspects.py`, Phase 1 and 3 | 29 of 30 pulls | 4 of 30 | none |

Round 1 must leave these figures as they are. The causes, the aim of each fix and what is right as it is:
[eoe-rebuild.FLIPS.md](eoe-rebuild.FLIPS.md).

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
- Upstream draft PR #2877 comes right after this loop (the user, 2026-12-28: "prioritize this Malygos effort so that after it
  finishes we can work on porting it to the upstream PR"). So Malygos' windows go first: 268 round 1 without the speed kill, 269
  with it, 270 round 2 without, 271 with. See "Port to upstream".

## What the go covers

Worktree `build-toc-wt/rr-eoe` with branch `rr/eoe` and commits there; the merge into `Custom` of each round that passed its
review and checks; the server builds, restarts and windows above, timed with the progression loop's session. Not covered: a
push, a revert, a tactic change.

## Port to upstream

The user (2026-12-28): the speed kill goes into #2877 too, the pull countdown gets a PR of its own, and RaidObs is the only thing in
which upstream may differ from `Custom`. The tool that films boss fights stays local as well; no Malygos code touches it. Each branch,
push, PR and text needs its own go.

Order, each PR on the one before: #2876 framework, #2985 helpers, new countdown PR, #2877 Malygos (mirrors `Custom` `5a52d91ea` now).
The countdown branch also merges the potion PRs #3175 and #3176 (`offensive-potions`), the user's idea of 2026-12-28: the countdown's
potion step and the speed kill need them. #2877 also needs the tinker PR (branch `tinker-usage`).
State and texts, all built and local: [eoe-rebuild.COUNTDOWN-PR.md](eoe-rebuild.COUNTDOWN-PR.md) (also lists what `Custom`
takes over from it), [eoe-rebuild.TINKER-PR.md](eoe-rebuild.TINKER-PR.md) and
[eoe-rebuild.MALYGOS-PR.md](eoe-rebuild.MALYGOS-PR.md) (#2877, branch `eoe-malygos-port`). A fourth small one keeps healers in combat mode:
[eoe-rebuild.HEALER-PR.md](eoe-rebuild.HEALER-PR.md) (branch `raid-healer-combat-mode`, no other PR needed).
The big PRs stay drafts without `/self-review` for now; the tinker PR is the one the user reviews (user, 2026-12-28).

- **#2985** lacks `RaidRows`, `RaidFight` and `RaidGeometry`, and is behind `Custom` in `RaidCombatHelpers`, `RaidBurstWindow`,
  `RaidSplash`, `RaidRedirectThreat`, `RaidDifficulty` and `EncounterHelpers`.
- **Countdown:** `RaidPrePull*` and `RaidWaiting*` include headers of single raids (`EoEPrePull.h`, `ToCPrePullHelpers.h`,
  `*WaitingBosses.h`, `OSData.h`, `OnyData.h`). Upstream needs the shared part without them; each raid's part goes into that raid's PR.
  ICC, Naxxramas, Onyxia, Ruby Sanctum and AQ40 have no PR, so their part waits. State: `docs/plans/raid-pre-pull/`.
- **Engineering tinkers** (`TinkerUtils`, `1869919de`) are only on `Custom`; the speed kill reads one cooldown through them. They need
  a small PR of their own.
- **RaidObs** goes out of the Malygos code: 16 lines name it.

## Old mistakes found

Copied by round 1. Round 2 fixed the two that caused flip-flops (a raider without a drake read Phase 1 in Phase 3, `FightAdds`
stopped the pet on every tick), round 5 the other five:

- `GetMalygosPhase` answered Phase 1 for up to 500 ms after the speed kill's Phase 2 had begun.
- `EndMalygosFight` reset the pet stuns through one bot only.
- With nothing in reach, a ranged bot left a Scion just out of reach for a far Lord, then swapped back (`FightAdds`).
- A melee bot that owed a disk ride and stood beside the beam could alternate between the dodge and the disk (`SurgeToDodge`).
- A pet went to the Lord nearest its owner on each tick, so it could swap between two (`SendPetToLord`).

Seen by round 5's review and left, all rare:

- A melee bot whose free disks are all behind the beam may alternate between `reach melee` and the dodge.
- A pet holding a Lord in the air changes only when the Lord nearest its owner is on the ground.
- A ranged bot swaps between Lord and Scion when a Lord steps in and out of reach while a Scion stays in reach.

If a row stops running after round 1, look first at: `d3bc30f39` for the Phase 2 adds, `fdda45f1f` for Tricks, the brake and the
drakes, `a90179d1d` for the speed kill's places and pet stuns, `bd21f99b4` for the cooldown and fire vetoes.

Make the test window runner retry a pool whose run failed before pulling, instead of failing the boss's whole job (the user's decision, 2026-11-26).

Situation: `tools/raidtest/window.py` runs a list of jobs (one boss scenario each) across a raid's roster pools (`uld1`-`uld30`, `toc1`-`toc30`), starting runs on DC over SOAP. Today one pool's trouble fails the job on every pool through `Window.fail`:

- `start()` (around line 268): DC refuses a start (`dc.StartRefused`), for example "pool member X is logged in" while a character from an earlier failed run is still online.
- `judge()` (around line 339): a run ends with no pull, for example `setup_failed` at `spawning_bots` when its roster did not finish logging in before DC's spawn timeout.
- The check around line 325: a run left `.dc test status` with no record in DC's run log.

In window 55b one ToC run that failed spawning failed the Northrend Beasts job on all 30 pools, and the next job's first spawn failure did the same to Faction Champions. DC now (`modules/mod-dungeon-clear` commit `7c36d1e`) logs runs in oldest first and logs out a character whose login lands after its run gave up, so such a pool is usable again shortly after.

Task: in the worktree `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-runner-aborted` on branch `rt/runner-pool-retry` (already created from `Custom`):

- Each of the three cases above frees the pool and puts it back to the same job for a later try, after a back-off you choose (long enough for DC to log out stray characters; a minute is a reasonable start). Each pool gets at most 2 retries per job per window; after the last failure the job skips that pool and goes on with the others.
- A job still fails as a whole when the failure is evidently not about one pool: at least when its first 3 tries, on 3 different pools, all fail before a pull with no run of the job reaching a pull (a broken scenario or DC row). `dc.DriverOffline` keeps stopping the window as today.
- The window log names every retry and every skipped pool with its reason; the job's report and the window table show skipped pools and their reasons; a job with skipped pools ends `done` when every other pool finished. Pulls, the done rule and pull counting are unchanged.
- Add tests in `tools/raidtest/tests/test_window.py` for: a retry that then pulls, a pool skipped after its retries while other pools finish, a refused start retried, and a job failed by 3 different pools failing first.

Boundaries: never start, stop, build or exec into a Docker container other than pb-check's own check containers, never call SOAP, never run the runner's `cycle` or `window` commands, never merge, push, amend, rebase, branch or force. Do not edit `docs/plans/raid-test-runs/raid-test-runs.PLAN.md` (the orchestrator edits it concurrently); report what it should say about the new behaviour instead. Write no code comments except a one-line hazard warning where an edit would silently break something. Commit messages go to `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/commit-msg-aj-<n>.txt`, committed with `git commit -F`. Run `PB_REPO=<worktree> ~/.claude/scripts/pb-check <changed paths>` and, from the worktree, `python -m unittest discover -s tools/raidtest/tests` before the last commit.

Return as the report: the behaviour in a few lines (back-off, retry limit, when a job still fails), the commits, the test results, and the text the plan's "Mechanics" bullet on windows should gain. Status `done`, or `blocked` with the reason.

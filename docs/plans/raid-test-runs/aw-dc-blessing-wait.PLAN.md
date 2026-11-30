Make mod-dungeon-clear (DC) test runs wait, before each pull, until the paladins have blessed the raid, so a test raid starts a fight with the buffs a real raid leader would wait for.

Situation:

- A test run's `Prepare` phase (`src/TestRun/DcTestRepull.cpp`, around `Action::Start`) pulls once every member is alive and in place, the refresh queue is empty, the settle time (`kSettleMs`) has passed and the focus is ready. Nothing looks at buffs.
- Evidence: `docs/plans/raid-test-runs/polish/yogg-saron.md`, State, "Shared code, not Yogg's" (on branch `rt/polish-yogg-saron-r61`). In window 101, 44 of 63 pulls had a paladin still blessing after the pull began (18 of 60 in window 98), and 35% of design B's, 21% of C's and 10% of A's melee fought phase 1 without Blessing of Kings. 5 of B's 6 four-cycle pulls had three or more such melee.
- The user agreed on 2026-11-30: the runner waits until every bot has its blessings, at most 60 seconds, then pulls anyway. Blessings only; other class buffs stay as they are.
- In the fork, each bot's blessings come from `src/Ai/Class/Paladin/PaladinBlessingHelper.h`, `PaladinBlessingRegistry.h` and `Actions/PaladinBlessingAction.cpp`. Read them for who blesses whom with what: the wait must ask the same question the paladins' own code answers, not a second rule about which blessing a class should have.

Task, in the DC worktree `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-dc-w5` on branch `fix/blessing-wait` (already created from `local/wrath-raid-tests`), following DC's `CLAUDE.md`:

1. Add a blessing condition to the readiness sample (`DcTestRepull::Sample`) and the hold flags beside it. It is met when every blessing the paladins' own assignment gives to a member in the instance is on that member, so it stays unmet while a paladin bot still has one to cast or a member still lacks one. A raid with no paladin meets it at once.
2. `Prepare` does not start the pull until it is met or 60 s have passed since the members, refresh, settle and focus conditions were first all met. After 60 s the pull starts and the run log says which members still lacked what. The live status (`.dc test status` and the live JSON) shows the hold like the other holds.
3. It applies to every pull of every raid run, the first and the re-pulls after a wipe. Five-man and plain runs with no paladin must not change. The wait must not count as a stall for the no-progress or overall limits, and must not restart when a member moves.
4. Add or extend gtests for the condition and the 60 s cap.

Boundaries: never start, stop, build or exec into a Docker container, never call SOAP, never run the runner's `cycle` or `window` commands, never merge, push, amend, rebase, branch or force. Change DC only; if the condition needs something from the fork, use what the fork already exposes and report what is missing instead of editing it. Nothing here compiles DC; the orchestrator's capped rebuild does, so read every declaration the change calls. DC keeps its own comment style. Commit messages go to `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/commit-msg-aw-<n>.txt`, committed with `git commit -F`, with the trailer `Session: raid-test-runs AW`.

Return as the report: what the condition asks and where (file and line), what the run log and `.dc test status` show while it holds and when it gives up, the commits, how a window's pulls would show it worked (which trace or log field), and any questions for the user with recommendations. Status `done`, or `blocked` with the reason.

Make mod-dungeon-clear (DC) able to put a roster member's talents back to the spec its pool record holds, whatever the class, and find what took pool `os15`'s healer off its spec.

Situation:

- Pool `os15` (raid `os`, 27 members, record `G:/DevStuff/GitHub/azerothcore-wotlk-pb/env/dist/logs/dc/dc_roster_os15.json`) records Obspaf (druid, guid 543217, account `dcrosteros151`) as `resto pve heal`, but every run on the pool since 2026-11-29 18:15 UTC fails at setup with `pool 'os15' records Obspaf as heal but its talents read dps` (`src/TestRun/DcTestRunJob.cpp:1191`), so the pool never pulls. The OS pools were created on 2026-11-29 around 16:53-17:20 UTC; `os15` was first started at 18:15, so whether it was ever right is unknown.
- `.dc test roster respec os15` (`src/DungeonClearCommand.cpp:1357`, work in `src/TestRun/DcRosterManager.cpp`) answered `respec started for 3 death knight(s), the other 24 member(s) left alone`: respec only handles death knights today.

Task, in the DC worktree `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-dc-w5` on branch `fix/roster-respec-mismatch` (already created from `local/wrath-raid-tests`), following DC's `CLAUDE.md`:

1. From the code, establish what can leave a pool member's talents on a spec other than its record (pool creation, gearing, the pre-pull refresh's `maintenance`, which can re-init talents for alt bots, or anything else), and whether the same can happen to members of other pools. Cite file and line.
2. Make `.dc test roster respec <pool>` restore every member whose talents disagree with its recorded spec, any class, leaving members that already match alone, and report per member what it did. If the cause in step 1 can recur at run time, also make it not happen (or have the run's setup restore the member instead of failing), whichever the code supports more simply.
3. Add or extend a gtest where the suite covers the code path.

Boundaries: never start, stop, build or exec into a Docker container, never call SOAP, never run the runner's `cycle` or `window` commands, never merge, push, amend, rebase, branch or force. Nothing here compiles DC; the orchestrator's capped rebuild does, so read every declaration the change calls. DC keeps its own comment style. Commit messages go to `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/commit-msg-au-<n>.txt`, committed with `git commit -F`, with the trailer `Session: raid-test-runs AU`.

Return as the report: the cause with file and line, whether other pools are exposed, the change and its commits, the exact command the orchestrator should run on `os15` after the next rebuild and what its output should say, and any questions for the user with recommendations. Status `done`, or `blocked` with the reason.

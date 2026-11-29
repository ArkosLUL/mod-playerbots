Make mod-dungeon-clear (DC) roster creation and full-roll gearing wait for and confirm their character saves, the way roster respec now does, so a pool member can no longer end up with mixed or lost talent rows.

Situation:

- DC `71de602` (merge of `46b2d49`, "let roster respec put any member back on its recorded spec") made `.dc test roster respec <pool>` wait until a member's login save is in `character_talent` before changing talents, and confirm the new rows landed afterwards (`src/TestRun/DcRosterManager.cpp`, `DcRosterPool::SpecDrift`). The same lane found the likely cause of pool `os15`'s talentless healer, unproven: at creation, `src/Util/DcBotProvisioning.cpp:101` (`Randomize`, which saves a random spec's talents) and the final save in `FinishItem` (`src/TestRun/DcRosterManager.cpp`, around line 757 at `46b2d49`) can land out of order with `AC_CHARACTER_DATABASE_WORKER_THREADS: "4"` (`G:/DevStuff/GitHub/azerothcore-wotlk-pb/configurationOverrides/ServerPerformance.env`), leaving rows the next login resets. Its reviewer named the same gap for `create` and `gear` full rolls.
- The user approved this follow-up on 2026-11-29 and kept the four character database workers.

Task, in the DC worktree `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-dc-w5` on branch `fix/roster-save-guard` (already created from `local/wrath-raid-tests`), following DC's `CLAUDE.md`:

1. Find every path in `.dc test roster create` and `.dc test roster gear` (full roll and any other mode that rewrites talents or glyphs) that saves a member more than once or changes talents while an earlier save may still be queued.
2. Reuse respec's wait-and-confirm helpers there: wait for queued saves before rewriting talents, confirm the final talents reached the database, and report a member whose rows did not land as failed instead of done.
3. Leave respec's own behaviour unchanged. Add or extend a gtest where the suite covers the code path.

Boundaries: never start, stop, build or exec into a Docker container, never call SOAP, never run the runner's `cycle` or `window` commands, never merge, push, amend, rebase, branch or force. Nothing here compiles DC; the orchestrator's capped rebuild does, so read every declaration the change calls. DC keeps its own comment style. Commit messages go to `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/commit-msg-av-<n>.txt`, committed with `git commit -F`, with the trailer `Session: raid-test-runs AV`.

Return as the report: each guarded path with file and line, the commits, what a `create` or `gear` reply and `.dc test roster list <pool>` should show afterwards, and any questions for the user with recommendations. Status `done`, or `blocked` with the reason.

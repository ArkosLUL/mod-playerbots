Build two Icecrown Citadel test rows in mod-dungeon-clear (DC): `icc-deathbringer-saurfang` and `icc-sindragosa` (plan decision 126 in `icc-test-runs.PLAN.md` beside this file). Their designs, open points and the ICC facts they rest on are that plan's sections "Stage B: new generic DC steps" and "Facts"; the nine built rows are "Stage A: built". Read DC's `CLAUDE.md` first and follow it, except that the branch is already set: work in the DC worktree `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-dc-icc` on branch `rt/dc-icc-b`, cut from `local/wrath-raid-tests`.

Each row needs a generic DC step it doesn't have yet:

- Sindragosa: on the fresh instance, kill the whelps, handlers and both drakes through the death hooks, so her summon and landing run as in a real clear, then start once she is attackable. Add her roster patch (36853 is a summon, not on the roster).
- Saurfang: get his Alliance event NPC (37200) and guards shown after `preDone`, then start the intro through the NPC's gossip, a C++ menu with no DB id. Every pull replays the intro.

Both boss strategies in mod-playerbots assume exactly these starts: Saurfang's opening stands and Army of the Dead timing count from that gossip (`src/Ai/Raid/ICC/Saurfang`, polish log `polish/deathbringer-saurfang.md`), and Sindragosa's strategy holds her where she lands, (4419.19, 2484.57, 203.385) (`src/Ai/Raid/ICC/Sindragosa`). An engage start breaks both.

For every open point in the plan's two bullets, settle what the core script answers with file:line (`src/server/scripts/Northrend/IcecrownCitadel/` under `G:/DevStuff/GitHub/azerothcore-wotlk-pb`), build for it, and list what only a live pull can answer. Keep every existing row and every non-ICC run behaving as before. Add gtests beside the existing ones (`t/TestTestDungeonRegistry.cpp`, `t/TestBossRoster.cpp`).

Boundaries:

- Write only in the DC worktree, plus commit message files. Don't edit the core or mod-playerbots: if a row can only work with a core hook or a strategy change, stop and report it as a question with your recommendation.
- Never build, run the gtests, or touch Docker, SOAP or the live server: the orchestrator syntax-checks the changed files after the lane, so read every declaration you call in the core (`G:/DevStuff/GitHub/azerothcore-wotlk-pb/src`) and the fork's mod-playerbots (`G:/DevStuff/GitHub/azerothcore-wotlk-pb/modules/mod-playerbots`, heavily diverged from stock).
- Commit on `rt/dc-icc-b` with `git commit -F`, each message in a file `commit-msg-dc-stage-b-<n>.txt` in `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad`, ending with the trailer `Session: icc-test-runs stage-b` and no AI trailer. Never merge, push, amend, rebase or branch.

Report, as markdown:

- Per row: `preDone`, the start step, how readiness is detected, the wipe path and the success test, each with its core file:line.
- Every new absolute coordinate (drop points, waits) as x, y, z, o and what stands there. The orchestrator navprobes them before the merge, so give each with its reason.
- Each generic step you added and why existing rows can't reach it.
- What only a live pull can answer, and the questions for the user, if any.

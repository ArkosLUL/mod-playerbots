Two changes in mod-dungeon-clear (DC), from the plan `icc-test-runs.PLAN.md` beside this file. Read DC's `CLAUDE.md` first and follow it, except that the branch is already set: work in the DC worktree `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-dc-icc` on branch `rt/dc-icc-c`, cut from `local/wrath-raid-tests`.

1. **Fresh cooldowns at every test run's start** (plan decision 274): before a `.dc test` run's first pull, give every member the refresh the wipe reset gives before a re-pull (spell cooldowns, Sated 57724 and Exhaustion 57723, see `src/TestRun/DcTestRunRepull.cpp` ~1149), so no member carries a cooldown or Sated from the previous run. Every raid's rows get it; ordinary clears outside a test run don't change.
2. **Row `icc-gunship`** (decision 275): the design, its open points and the ICC facts it rests on are the plan's sections "Stage C: Gunship" and "Facts"; the built rows are "Stage A: built" and "Stage B: new generic DC steps". The pools are all Alliance, so the raid ship is the Skybreaker. The row has no killable focus, so DC needs either a roster patch or a row whose success and wipe come from boss state 2 alone; choose and say why. The dock position is not known offline: board members by a position relative to the ship found at run time where the core allows it, and list any absolute coordinate you cannot avoid as live-only. Each wipe must wait for the core's own teleport to the Rampart and the new ship before DC moves anyone.

The fork's Gunship strategy (`G:/DevStuff/GitHub/azerothcore-wotlk-pb/modules/mod-playerbots/src/Ai/Raid/ICC/Gunship`, doc `docs/raids/icecrown-citadel/icecrown-gunship-battle.md` in that module) assumes every bot fetches its own rocket pack from Zafod 37184 before the battle (doc section "Roster") and reads its deck from its transport while the ship still flies: the start must leave the bots on the raid ship and within the pack's range of Zafod, and give them time to fetch the packs before Muradin's gossip, on the first pull and after every wipe.

For every open point, settle what the core script answers with file:line (`src/server/scripts/Northrend/IcecrownCitadel/boss_icecrown_gunship_battle.cpp` and `instance_icecrown_citadel.cpp` under `G:/DevStuff/GitHub/azerothcore-wotlk-pb`), build for it, and list what only a live pull can answer. Keep every existing row and every non-ICC run behaving as before, item 1 aside. Add gtests beside the existing ones (`t/TestTestDungeonRegistry.cpp`, `t/TestBossRoster.cpp`).

Boundaries:

- Write only in the DC worktree, plus commit message files. Don't edit the core or mod-playerbots: if the row can only work with a core hook or a strategy change, stop and report it as a question with your recommendation.
- Never build, run the gtests, or touch Docker, SOAP or the live server: the orchestrator syntax-checks the changed files after the lane, so read every declaration you call in the core (`G:/DevStuff/GitHub/azerothcore-wotlk-pb/src`) and the fork's mod-playerbots (`G:/DevStuff/GitHub/azerothcore-wotlk-pb/modules/mod-playerbots`, heavily diverged from stock).
- Commit on `rt/dc-icc-c` with `git commit -F`, each message in a file `commit-msg-dc-stage-c-<n>.txt` in `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad`, ending with the trailer `Session: icc-test-runs stage-c` and no AI trailer. Never merge, push, amend, rebase or branch.

Report, as markdown:

- Item 1: where the refresh now runs and which runs get it.
- The row: `preDone`, the start step (boarding, the rocket pack wait, the gossip), how readiness is detected, the wipe path and the success test, each with its core file:line.
- Every new absolute coordinate as x, y, z, o and what stands there, with its reason; the orchestrator navprobes them before the merge (a ship deck is a gameobject floor: say so for any point on one).
- Each generic step you added and why existing rows can't reach it.
- What only a live pull can answer, and the questions for the user, if any.

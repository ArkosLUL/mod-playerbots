Build plan decision 205 of `icc-test-runs.PLAN.md` (beside this file) in mod-dungeon-clear (DC): heroic Icecrown Citadel test runs fight with the 30% zone buff on every raid member and on every pet or guardian they own, for the whole of every pull, re-pulls after a wipe included. Normal runs keep decision 1 exactly as today. Read DC's `CLAUDE.md` first and follow it, except that the branch is already set: work in the DC worktree `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-dc-heroic-buff` on branch `rt/dc-heroic-buff`, cut from `local/wrath-raid-tests` at `f96e3c2`.

Facts (core paths under `G:/DevStuff/GitHub/azerothcore-wotlk-pb/src`):

- Every ICC row's `preData` writes `DATA_BUFF_AVAILABLE` (251) = 0 (`IccRow`, `src/TestRun/DcTestDungeonRegistry.cpp:223-233`), which strips the server's own buff. That stays: the server-wide level (`sWorldState->GetIccBuffLevel()`, live config `ICC.Buff.Progressive` on) must neither leak into tests nor be changed.
- The 30% spells: Strength of Wrynn 73828 (Alliance, every pool today) and Hellscream's Warsong 73822 (Horde), `scripts/Northrend/IcecrownCitadel/instance_icecrown_citadel.cpp:117-123`.
- Trap: these spells are area-dependent. `SpellArea::IsFitToRequirements` (`game/Spells/SpellMgr.cpp` ~1236-1252) passes them only while `DATA_BUFF_AVAILABLE != 0` and the spell equals `GetActiveIccBuff(player)`, the server-wide level, so `Player::UpdateAreaDependentAuras` probably strips a hand-added 73828 at the next area update (unverified). Whether a strip and re-add costs a bot health depends on how the aura's health effect is removed (unverified). Find a DC-only way that keeps the buff on through the pull without that cost; if none holds, stop and report it as a question with your recommendation, since a core hook is the user's call.
- Pets: the instance buffs owned minions and guardians only while the buff is available (`OnCreatureCreate` ~517, `GetsIccBuff` ~1315, `SpellMgr::ApplyIccBuff`), so DC must cover them, ones summoned mid-pull included (Army of the Dead, Shadowfiend, Feral Spirit, a revived hunter pet).
- Wipe revives: `DcTestRunJob::ReviveAndSendHome` (`src/TestRun/DcTestRunJob.cpp:2943`); auras drop on death.

Keep every non-ICC run and every normal ICC run behaving as before. Add gtests beside the existing ones in `t/` for what can be tested without a server.

Boundaries:

- Write only in the DC worktree, plus commit message files. Don't edit the core or mod-playerbots.
- Never build, run the gtests, or touch Docker, SOAP or the live server: the orchestrator compiles the change in the rebuild after the merge, so read every declaration you call in the core and in the fork's mod-playerbots (`G:/DevStuff/GitHub/azerothcore-wotlk-pb/modules/mod-playerbots`, heavily diverged from stock).
- Commit on `rt/dc-heroic-buff` with `git commit -F`, each message in a file `commit-msg-dc-heroic-buff-<n>.txt` in `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad`, no AI trailer. Never merge, push, amend, rebase or branch.

Report, as markdown:

- How the buff reaches members and pets, and when it is re-applied, with file:line.
- How the area-aura trap is handled, with the core lines that bear it out.
- What a live pull must confirm, and the trace field or DC log line that shows it.
- Anything left open.

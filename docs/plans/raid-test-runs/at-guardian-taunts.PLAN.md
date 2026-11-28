# Lane AT: no bot guardian autocasts a taunt, anywhere

Work only in the mod-playerbots worktree `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-guardian-taunts`, on branch `rt/guardian-taunts` (already checked out from Custom). The effort is `docs/plans/raid-test-runs/raid-test-runs.PLAN.md`.

**Why.** Core `c3e629753` ("Enable autocast by default for pets and guardians") turns on autocast for a guardian's spells. A bot enhancement shaman's Spirit Wolves now cast Twin Howl, a taunt, on whatever they fight. At Thorim in window 64 he went to a wolf 93 times in phase 2. The shared `TogglePetSpellAutoCastAction` (`src/Ai/Base/Actions/PetsAction.cpp`, `Execute`) turns taunt autocast off when the group has another tank, but it only reads `bot->GetPet()`, never the guardians in `bot->m_Controlled`. Thorim r41 added `ThorimTickGuardianTaunts` (`src/Ai/Raid/Uld/Thorim/Jobs/ThorimPets.cpp`, called from `State/ThorimTick.cpp`) to turn guardian taunt autocasts off at Thorim only. The user's decision (2026-11-28): move it into shared code now, so it holds for every boss and all content.

**Task.**

- Make the shared code turn off taunt autocast on bot-owned guardians, under the same rule it applies to pets: a taunt stays off while the group has a tank other than the bot. Reuse what `TogglePetSpellAutoCastAction` already tests for a taunt.
- A guardian summoned mid-fight must have its taunt off before its first autocast. Wolves last 45 s and come back with every cast. Find when the shared toggle runs: the strategies that list `toggle pet spell`, and their triggers. Make it reach a fresh guardian in time, without a per-tick cost on bots that have no guardian.
- Check every bot guardian the classes summon (Spirit Wolves, ghouls, Army of the Dead, treants, Shadowfiend, Mirror Image, Gargoyle, infernal and doomguard, and any other) for autocastable spells with a taunt or attack-me effect. Name each one found in the doc.
- Remove `ThorimTickGuardianTaunts` and its call. Keep `tools/botobs/bosses/thorim.py --pettaunts` working: either the shared code writes a note the reader reads, or the reader drops the part that read `thorim.guardiantaunt`. Update the reader's tests either way.
- Document the rule where shared pet behaviour is documented, and change the Thorim doc's § Pets (`docs/raids/ulduar/thorim.md`) to point at it. Add a line to the Thorim polish log's newest round (`docs/plans/raid-test-runs/polish/thorim.md`): lane AT moved the fix into shared code.

**Boundaries.**

- Bots' guardians only. A real player's guardians stay as the player set them.
- Write no new code comments.
- Run no Docker beyond `pb-check`'s own check containers: no SOAP, server or live run.
- Make no changes outside mod-playerbots.
- No branch, merge, push, amend or rebase.
- Check with `PB_JOBS=4 PB_REPO=G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-guardian-taunts ~/.claude/scripts/pb-check <changed paths>`. If its pblint step fails with "Argument list too long", run `python -I tools/pblint/pblint.py src` instead.
- Commit on `rt/guardian-taunts`. Write each message to `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/commit-msg-at-guardian-<n>.txt` and use `git commit -F`. Other lanes share that folder.

**Report** as your final message:

- what changed, with commits;
- each guardian checked and what it autocasts;
- when the shared toggle now reaches a fresh guardian;
- what a trace should show at Thorim and elsewhere;
- what can't be verified without a live run;
- questions for the user, each with a recommendation.

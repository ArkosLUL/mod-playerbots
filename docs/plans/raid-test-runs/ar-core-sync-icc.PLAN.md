Icecrown Citadel lane of `ar-core-sync.PLAN.md` beside this file: read that first. Worktree `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-core-sync-icc`, branch `rt/core-sync-icc` (already created from `Custom`); lane name `icc`.

Verified break, first: `0247ee63b` stores the Sindragosa gauntlet controller (37503) only in ObjectData slot `DATA_SINDRAGOSA_GAUNTLET_NPC` = 47, so `GetGuidData(37503)` now returns an empty guid. `GauntletController` in `src/Ai/Raid/ICC/Sindragosa/SindragosaGauntlet/State/SindragosaGauntletState.cpp` looks it up by `NPC_SG_GAUNTLET_CONTROLLER` (`src/Ai/Raid/ICC/Sindragosa/Jobs/SindragosaAddsCommon.h`), so the whole gauntlet strategy never activates. `docs/raids/icecrown-citadel/sindragosa.md` and `docs/raids/icecrown-citadel/README.md` describe the old lookup.

`0247ee63b` rewrites the whole instance script, so check every instance lookup the ICC strategies make (`GetGuidData`, `GetData`, `GetCreature`, data ids, ObjectData slots, boss states) against the new instance script and header, and fix each one that moved.

Docs only: `2521e8afb` stops absorbs on the Blood Mirror target from soaking the copied damage, which makes the absorb lines in `docs/raids/icecrown-citadel/blood-queen-lana-thel.md` stale. `docs/raids/icecrown-citadel/icecrown-gunship-battle.md` names a member, `GunshipGUID`, that `0247ee63b` renamed. Check the strategy code around Blood Mirror for the same absorb assumption.

ICC has no test harness, so no live pull can confirm any of this: report every runtime claim as unverified.

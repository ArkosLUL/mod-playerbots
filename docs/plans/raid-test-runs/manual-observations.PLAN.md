Polish rounds driven by the user's manual raid: read the common part, then only your boss's section.

Common part, for every lane:

- On 2026-12-01 (Ulduar, 25-man normal with the server's hard-mode toggles, instance 1) and 2026-12-02 (ToC, 25-man heroic, instance 2) the user led their own alt bots in game: a real player in the raid, the bots theirs to command and following them outside combat. Unattended test runs differ there: mod-dungeon-clear's headless driver (`modules/mod-dungeon-clear/src/TestRun/DcTestDriver.cpp`) is every bot's master but stays out of the group, parked away from the raid.
- The notes in your section are the user's, verbatim. Each is a request: fix it when it is a bug, build it when it names a tactic, answer it from code and trace when it is a question. Ask instead (with your recommendation) only where a note leaves a real choice open, the trace contradicts it, or building it would break another part of the fight.
- This replaces g-polish step 2 (no stop rules this round) and its window reports: your evidence is the manual raid's traces named in your section (in `G:/DevStuff/GitHub/azerothcore-wotlk-pb/env/dist/logs/botobs/`), read with your boss's reader as you would a window's. Judge the previous round's fix (step 3) only where these traces show its mechanic.
- Those traces come from the build before Custom merged upstream (core `25ab67131`, fork `5288814be`). None of your boss's core scripts changed in that merge; bot cooldown checks now go through SpellHistory (fork `6d12c7b89`), so re-read any cooldown finding against the current code.
- Window 106, a post-merge run of every boss (15 pulls each, nobody online), is writing its reports under `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/window106/w106/`. Read your boss's report if it is there when you start; never wait for it.
- You cannot run navprobe. List every new coordinate your change adds in the round entry and the summary under "points to navprobe": the orchestrator checks them before the merge.

Flame Leviathan (`flame-leviathan`), trace `603_1_flame-leviathan_1796118888.ndjson`:

1. Bots oscillate a lot, potentially due to them having "follow" enabled
2. If the first point turns out to be true and "follow" impacts the fight, we need to change the runner and recheck the other strategies. A real player playing with bots have them follow him
3. I noticed that the same pair of ranged DPS was catapulted on FL to kill the turrets. I believe a better way is to swap them between the waves so that their Demolishers don't have to fight the whole fight without pyrite
4. Verify that the whole sequense starting with catapulting the bot onto the FL and ending with choppers driving bots back to their demolishers works without bugs

For 1 and 2: find the cause of the oscillation in the trace and code. If following the player causes it, fix the strategy so a real player's presence doesn't move bots off their jobs; the runner change in note 2 is mod-dungeon-clear's, not yours: report whether test runs miss what a following raid does, and recommend the change as a question.

XT-002 (`xt-002`), trace `603_1_xt-002-deconstructor_1796127398.ndjson`:

One of the Gravity Bombs pulled many melee bots including MT which made the positioning worse. MT started oscillating back and forth, and while the pull was successful it didn't look pretty. MT should be able to recover XT-002 position so he returns to how he was positionined at the start of the fight

The user's follow-up, 2026-12-05: "Regarding XT - the MT went back to his spot but XT was facing him diagonally and this screwed the positioning of other melee bots". So the tank's own spot is not enough: the recovery must also bring XT-002's facing back to the start-of-fight line, or the melee spots must follow where XT-002 actually faces. Find in the trace which of the two the melee placement keys on and fix it there.

Hodir (`hodir`), trace `603_1_hodir_1796134042.ndjson`:

Do bots use nitro boosts to spread and to get into position to recieve Storm Cloud?

They don't: nothing under `src/Ai/Raid/Uld/Hodir` calls `UseNitroBoosts` or `NitroBoostsReady` (`src/Util/EncounterHelpers.h`). Add it for those two walks where the walk is long enough to matter; Iron Assembly's `IronAssemblyUseNitroBoosts` (`src/Ai/Raid/Uld/IronAssembly/Jobs/IronAssemblyMeltdown.cpp`) is the precedent.

Thorim (`thorim`), traces `603_1_thorim_1796134889.ndjson`, `603_1_thorim_1796137611.ndjson`, `603_1_thorim_1796137978.ndjson`. The user called Thorim done on 2026-11-30; these notes reopen it. "Mindflay" in note 3 is a priest bot of that raid (trace roster).

1. Off-tank didn't use the lever in one of the manual pulls.
2. Off-tank cheats by using the lever the moment the arena is clear, there is a use time for real people
3. In the first pull when Phase 2 started Thorim aggroed on Mindflay and went to the gauntlet which costed the pull
4. Mages spend mana and GKDs polymorfing adds when Phase 2 starts instead of letting the raid kill them
5. When the entertainers at the start of the fight are about to die the whole gauntlet squad should be ready near the gates to not waste time walking there
6. Currently bots try to dodge Smash from Runic Collosus by running all the way to the other side of the room. I believe it is enough to do a couple of steps to the side from the middle to avoid it. This should also shave a bit of time for gauntlet squad

For 6, size the step from Smash's real area in the spell data, not from the note's "couple of steps".

Mimiron (`mimiron`), trace `603_1_mimiron_1796138888.ndjson`:

1. Between phases bots do not handle fires in an efficient way. Fire appears randomly on several characters and then follows them. Before the fight starts bots should wait roughly at X: 2779.4382 Y: 2618.191 Z: 364.32318 which means the fires will appear on them and then they have to follow across the whole arena to reach the place where FL MK2 is tanked. Between phases bots should wait in the pockets similar to X: 2779.4382 Y: 2618.191 Z: 364.32318 so that fire patches are grouped there and the center of arena remains clear

The point is where the user stood in game. The between-phase pockets are the request. The sentence about before the fight may instead describe where bots wait today: settle it from the trace (where the raid stands before the pull, where the first fires start and trail) and ask if it still reads as a pre-pull spot.

Northrend Beasts (`northrend-beasts`), trace `649_2_gormok-the-impaler_1796202926.ndjson`:

Gormok: Ranged bots try to reach the snobold that is too far from them but they get leased back into their position. They shouldn' spend time reaching the far snobold and remain on positions

Icehowl: While Icehowl is dazed and taking additional damage I saw ranged DPS spending time on repositioning while the clearly could hit Icehowl. This window is critical for dealing damage to the boss so bots should just damage him as soon as they can reach them

Twin Val'kyr lane of `ar-core-sync.PLAN.md` beside this file: read that first. Worktree `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-polish-val-kyr-twins`, branch `rt/core-sync-twins` (already created from `Custom`); lane name `twins`.

Verified break, first: `0e017fbd9` turns Light and Dark Essence (34567, 34568) into spellclick NPCs with no gossip flag. `TwinValkyrEssenceActionBase::AcquireEssence` in `src/Ai/Raid/ToC/TwinValkyr/Classes/TwinValkyrActions.cpp` still sends a gossip hello, so no bot takes an essence, in the fight or in the pre-pull `TwinsEssenceFirst` step of `src/Ai/Raid/ToC/RaidWide/ToCStagingHelpers.cpp` (that step is yours to change). `src/Ai/Raid/ICC/Svalna/Classes/SvalnaActions.cpp` shows the `HandleSpellClick` pattern.

Leads:

- Touch: `0e017fbd9` clears a same-colour Touch through the essence aura's apply hook, which probably does not run when an aura is refreshed. The re-take of a held colour in `WantedEssence` / `TwinEssenceGossipDue` (`src/Ai/Raid/ToC/TwinValkyr/Jobs/TwinValkyrEssence.cpp`) may then loop.
- Orbs: `b0e4f3cba` spawns orbs from Bullet Stalkers around the arena edge, some inside the entrance tunnel near the `RANGED_SLOTS` / `HUNTER_SLOTS` stands in `src/Ai/Raid/ToC/TwinValkyr/Jobs/TwinValkyrDoor.cpp`, and lets them wander. The door plan in `docs/raids/trial-of-the-crusader/twin-valkyr.md` assumes orbs never reach the tunnel, and `TwinValkyrOrbIncomingTrigger` has no door exclusion. `TWIN_ORB_SPENT_DISPLAY_ID` in `src/Ai/Raid/ToC/TwinValkyr/State/TwinValkyrTick.cpp` is probably dead now that orbs die.

Docs only: `docs/raids/trial-of-the-crusader/twin-valkyr.md` is stale for `90a20c9f3`, `aa8472c40`, `cc0b3ce39`, `dc64e13d2` and `0eafa2d1c`; also check `e72eb22a9`, `0becd73b0`, `916341a3c`, `6150144e5` and `c7d914358`.

Live questions: the spellclick reach (from what distance a bot's click takes the essence); whether re-clicking a held colour clears a Touch; how often orbs reach the tunnel stands. The orchestrator pulls the fight as DC scenario `totc-twins` at 25-man heroic.

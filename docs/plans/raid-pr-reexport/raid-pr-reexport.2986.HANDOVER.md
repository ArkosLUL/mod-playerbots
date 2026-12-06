# feat(Raid/Ulduar): Handle every boss's mechanics, hard modes included

## Pull Request Description

**Disclaimer:** Ulduar's hard modes have a big RNG factor, and a lot of them are gear checks for the tanks, healers or DPS. The better the gear, the less bullshit-per-minute can happen. I wouldn't try them below an average raid item level of 226.

Stacked on #2876 (the raid encounter framework) and #2985 (shared raid helpers). Until those are merged this diff shows them too. This PR's part is `src/Ai/Raid/Uld/`, the four hard mode options in `PlayerbotAIConfig` and `playerbots.conf.dist`, and its registration in `Playerbots.cpp` and `BuildSharedValueContexts.cpp`.

This replaces the Ulduar strategy. The old one is 11 files and about 7.5k lines and uses `BotCheatMask::raid` in 21 places. The new one covers all 14 bosses in 10 and 25 man, hard modes included, and doesn't use `BotCheatMask` at all.

It's built on #2876's encounter definitions: each boss has one definition with its triggers, actions, rules and multipliers, behind a gate that's only open while that boss is in progress, plus the few steps that set up its pull. Each boss has its own folder under `src/Ai/Raid/Uld/`: `<Boss>Definition.cpp` with its rows, rules and tick, `Classes/` with thin actions, triggers and multipliers, `State/` with the fight state only the boss's tick writes, and `Jobs/` with one file per job. `Shared/` holds what no boss owns, like hard mode detection and target picks, and thin headers at the root pull it together, so the contexts and registration didn't change. That's where the 466 files come from.

Bots never start a hard mode, they play the one the raid starts. Four bosses have an option, because their hard mode changes the plan before it shows up:

- `Playerbots.UlduarVezaxHardMode`: leave the Saronite Vapors alive and stop damaging Vezax at 15% (tanks at 2%) until the Animus spawns.
- `Playerbots.UlduarIronAssemblyHardMode`: kill Steelbreaker last.
- `Playerbots.UlduarXT002HardMode`: burn the Heart instead of stopping at 15%.
- `Playerbots.UlduarMimironHardMode`: the Firefighter positions, fire and Frost Bomb handling.

Flame Leviathan's towers, Freya's Elders, Thorim's Sif and Yogg-Saron's Keepers need no option. Bots react to those mechanics whenever they show up.

Notes for some of the bosses:

- **Flame Leviathan**: 2 real players should share one Demolisher to deal with the turrets and stun Leviathan.
- **Iron Assembly**: it's a DPS check. Losing more than 2 characters in Phase 3 is most likely a wipe, same as in a real raid.
- **Auriaya**: fight her near the corridor to Vezax.
- **Hodir**: a bot with good enough gear can solo tank him.
- **Thorim**: two well geared tanks, and paladins should be the best fit. The main tank should be a bot, and it'll stay with the arena squad. You should go with the gauntlet squad, since bots follow their master.
- **Freya**: it's best if you take the off-tank yourself, it's the most important role in this fight. Bring 2 DKs, so each Detonating Lasher wave gets its own Army of the Dead. One DK's cooldown won't be back in time for the second wave.
- **Mimiron**: a bot with good enough gear can solo tank him. Bring extra healers, I tested with 5. Between phases the bots don't handle the flames on their own, but you can use the `summon` command to choose where they land.
- **General Vezax**: a bot can solo tank him. Don't use a paladin for it, they run into mana issues.
- **Yogg-Saron**: always ask Freya for help, however many Keepers you take. 1-light is doable, 0-light isn't. Bots use Nitro Boosts to run through the Dragon Soul illusion, so it's worth having them on the melee bots. With Freya as the only Keeper, Phase 3 works a lot like a real raid's 0-light strategy, which you can find on Wowhead or similar sites.
- **Algalon**: bots get into position before the pull but won't start the fight themselves. You need 2 well geared tanks and smart use of personal and raid wide defensives. Bots with Nitro Boosts enchanted also use them to reach the black hole. Bring at least one Shadow Priest with Glyph of Dispersion to soak Big Bang. Without the glyph, Dispersion isn't back in time for every one.

## Feature Evaluation

- Minimum logic: per boss, one trigger per mechanic, each behind that boss's gate.
- Processing cost: nothing runs outside Ulduar.
    - Most of the heavy scans live in per instance state (`RaidInstanceState`) and refresh on a throttle, so the bots of a raid share them instead of searching on their own. The state is freed with the instance.
    - Mimiron and Yogg-Saron cache their heaviest scans for one trigger pass (`EncounterTriggerPassId`).
    - A boss's shared fight state is only written by its tick, the once per tick hook from #2876, so no answer depends on which bot asked first. The tick only runs while that boss's gate is open.
    - A few reads are cached per bot per tick in `thread_local`s, since a bot's whole tick runs on one map thread.
    - Not everything is cached yet. Some triggers still scan nearby units or walk the group in `IsActive`. They use short radii and only run while their boss's gate is open. Happy to move them behind cached values if you want that before merge.

## How to Test the Changes

1. Take a raid of bots into Ulduar, 10 or 25 man. `ulduar` is applied automatically on map 603 with `Playerbots.ApplyInstanceStrategies = 1`, which is the default.
2. Pull the bosses. Read the notes above first, some fights need a certain setup.
3. For a hard mode, start it the usual way (leave the towers up, keep the vapors alive, press Mimiron's button, ...). For Vezax, Iron Assembly, XT-002 and Mimiron, turn that boss's option on first.

## Impact Assessment

- Does this change increase per-bot/per-tick processing or risk scaling poorly with thousands of bots?
    - - [ ] No, not at all
    - - [x] Minimal impact (**explain below**)
    - - [ ] Moderate impact (**explain below**)

Only bots inside Ulduar run any of it, and only for bosses whose gate is open. See Feature Evaluation for the scans that aren't cached yet.

- Does this change modify default bot behavior?
    - - [ ] No
    - - [x] Yes (**explain why**)

Only in Ulduar, which is the point of the PR. The hard mode handling for Vezax, Iron Assembly, XT-002 and Mimiron stays off unless its option is on.

- Does this change add new decision branches or increase maintenance complexity?
    - - [ ] No
    - - [x] Yes (**explain below**)

Ulduar goes from 11 files and about 7.5k lines to 466 files and about 80k lines.

## AI Assistance

Was AI assistance used while working on this change?
- - [ ] No
- - [x] Yes (**explain below**)

Yes. I used Claude Code to read the core's Ulduar boss scripts and spell data, write and refactor the strategy, and port it from my fork and clean it up for this repo's guidelines. I haven't reviewed the code line by line, there's too much of it. I tested it in game on my fork instead, over more than 10 Ulduar lockouts.

## Code Provenance / Attribution

Was any code in this PR copied or adapted from a sister / upstream project (e.g. CMaNGOS playerbots,
 MaNGOS, another module)?
- - [x] No, all code in this PR is original
- - [ ] Yes (**name the project and the original author(s) below**)

## Final Checklist

- - [x] Changes are understood and tested for server stability and performance impact.
- - [x] Any new bot dialogue lines are translated.
- - [x] New source files use the GPLv2 header.
- - [x] Documentation updated if needed (Code comments, Conf comments, WiKi commands).
- - [x] New and modified files do not introduce new compiler warnings.

## Notes for Reviewers

- It's a draft so people can test it on their servers. I tested it over more than 10 Ulduar lockouts on my fork, not on test-staging's core. It builds against test-staging with gcc and clang and the CI flags, no warnings, and cppcheck comes back clean.
- The history has the first export and, on top of it, a re-export that replaced the whole folder with the per boss layout: the old tree out with the shared files, one commit per boss, then a few small cleanups. Only the tip builds, since the shared headers name every boss.
- The resistance aura picks for Algalon's Cosmic Smash (fire), Mimiron's Water Spray (frost), and Yogg-Saron's Dark Volley and Malady of the Mind (shadow) only help on a core where those spells partially resist, which test-staging's does since azerothcore/azerothcore-wotlk#28265. Sif's spells resist there since azerothcore/azerothcore-wotlk#27927.
- Not cheats, but worth knowing: Mimiron hands the Magnetic Core to a bot with `StoreNewItem`, and bots that fall through the floor on Auriaya, Kologarn, Thorim and Yogg-Saron get put back with `NearTeleportTo`. On Algalon, a bot mage's Ice Block gets removed the same way clicking it off would.
- A few generic pieces from my fork that the fights were tested with aren't in here, and could be their own PRs: a battle res target that skips a player whose Soulstone or Reincarnation is still up (Algalon's and Yogg-Saron's Rebirths use the normal res target here), paladin "aura mastery" and "hand of sacrifice on party" actions, and a Tricks of the Trade action that goes on a melee damage dealer when the main tank doesn't need the threat (test-staging's only goes on the main tank, which is what Vezax uses here).
- The only new chat line is Razorscale's "set as main tank" yell, which comes over from the old strategy.
- This also replaces the XT-002 strategy, so it overlaps #2653.
- Like #2877, a few actions still do more than one job. Happy to split them if you'd rather have one job per action.


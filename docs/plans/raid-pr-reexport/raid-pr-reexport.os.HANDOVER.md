# feat(Raid/OS): Handle Sartharion and his drakes, hard mode included

## Pull Request Description

**Disclaimer:** [yours]

Stacked on #2876 (the raid encounter framework) and #2985 (shared raid helpers), next to #2986 and #3064. Until those are merged this diff shows them too. This PR's part is `src/Ai/Raid/OS/` only. The strategy key stays `wotlk-os`, so nothing else needed rewiring.

This replaces the Obsidian Sanctum strategy. It's built for the 3 drake kill, and fewer drakes need no special handling. 10 and 25 man run the same code.

What bots do:

- **Sartharion**: the main tank drags him to the south corner and holds him there facing away. Ranged and healers hold two lanes, dodge the tsunamis by moving along them, and stay inside the Range Markers so Pyrobuffet doesn't hit them. Melee stand on his north flank, never behind him. The off-tank picks up each drake on its own spot, facing away. Hunters Tranquilizing Shot the enraged Lava Blazes.
- A realm squad picked at the pull goes through the portal to kill the acolytes. Burst and lust wait until Shadron has landed or died and Gift of Twilight is off. The main tank's cooldowns are timed to Gift of Twilight and Twilight Torment. Once all drakes are dead, melee stay on Sartharion and ranged take the Lava Blazes.
- **Drakes alone**: the tank holds the drake where it picks it up. DPS take a skull you placed first, then the disciple in the realm, then Tenebron's whelps, then the drake. A realm squad goes in for Shadron and Vesperon. Shadron's burst waits out Gift of Twilight. Bots dodge the fissures.
- In every fight, DPS wait until a tank has held the boss for 2 s, at most 5 s from the pull.

## How to Test

1. Take a raid of bots with two tanks into Obsidian Sanctum, 10 or 25 man. `wotlk-os` is applied automatically on map 615 with `Playerbots.ApplyInstanceStrategies = 1`, which is the default.
2. For hard mode, leave the drakes alive and pull Sartharion. For the drakes alone, pull each one first.
3. Bots should take their spots and play the mechanics above on their own.

## Impact Assessment

**1. Performance cost at scale**
- [ ] None
- [x] Minimal (explain below)
- [ ] Moderate or high (explain below)

Nothing runs outside map 615, and an encounter's logic only runs during its fight.

- The fight state lives in `RaidInstanceState` from #2876 and only the boss's tick writes it, so the bots of a raid share one answer.
- The tsunami, fissure, target and tank gap reads are cached per bot.
- Some triggers still search nearby units or walk the group in `IsActive`: Tranquilizing Shot, the threat redirect, and entering and leaving the twilight realm. Each sits behind the fight's gate and a role or Twilight Shift check. Happy to move them behind cached values if you want that before merge.

**2. Does this change what bots do by default?**
- [ ] No
- [x] Yes (explain why the new default is better)

Only in Obsidian Sanctum, which is the point of the PR.

## AI Use and Self-Review

**Did you use AI while writing this change?**
- [ ] No
- [x] Yes (say what you used it for and which parts it wrote)

Yes. I used Claude Code to read the core's Obsidian Sanctum scripts and spell data, write and refactor the strategy, and port it from my fork and clean it up for this repo's guidelines. It wrote all of the code. Tested it in game.

- [x] I have read and understood the [AC guidelines for AI Agentic Engineering](https://www.azerothcore.org/wiki/agentic-engineering) (required if you ticked Yes)

## Code Provenance

Was any code copied or adapted from another project (CMaNGOS playerbots, MaNGOS, another module)?
- [x] No, all code is original
- [ ] Yes (name the project and original authors below)

## Checklist

- [x] New bot chat lines are translated (see comment above), or there are none.
- [x] New source files use the GPLv2 header.

## Notes for Reviewers

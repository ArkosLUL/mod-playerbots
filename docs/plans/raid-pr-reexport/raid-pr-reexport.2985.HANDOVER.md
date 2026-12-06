# feat(Raid): Add shared helpers for raid boss strategies

## Pull Request Description

Stacked on #2876 (the raid encounter framework). Until that one's merged this diff shows its changes too. This PR is the commits from "Tell encounter code why a move was not issued" on.

These are the shared pieces the Ulduar rework (#2986), Trial of the Crusader (#3064) and Obsidian Sanctum (#OS) call from several bosses:

- `MovementAction::TryMoveTo` returns a `MoveOutcome`, so encounter code with several spots to pick from can tell "no path there" apart from "still walking to the last one". `MoveTo` keeps its bool and now wraps it.
- `EncounterHelpers`: the nearest spot clear of several hazards, derived points snapped onto the floor, class taunts, frontal cone dodges, Nitro Boosts and a spell's cooldown after talents.
- `RaidTankDefensive`, `RaidHumanTankCall` and `BurstCooldowns` pick the defensive cooldown a bot should press ahead of a big hit, tell a human tank when to press theirs, and let an encounter hold burst cooldowns until a tank has held the boss for a while.
- `RaidAntiFear`, `RaidRedirectThreat` and `RaidSplash` are base classes an encounter subclasses for Fear Ward and Tremor Totem, or Misdirection and Tricks of the Trade, plus a check for actions that hit an area.
- `BossNatureAspectHoldMultiplier` keeps the nature resistance hunter in Aspect of the Wild. Without it the hunter's own aspect nodes recast Dragonhawk on the next GCD. `FindBossByName` scans all possible targets, since a bot on an add never has the boss on its threat list.
- `RaidDefensive` picks the personal button a bot presses before a hit the encounter sees coming: a class defensive, its immunity on a lethal hit, or a healthstone. `RaidResistAura` gives each wanted resistance aura to one paladin, and Aspect of the Wild to the nature resistance hunter.
- `RaidDifficulty.h` reads 10 or 25 man from the map instead of the group. A group left on 25 Heroic in Ulduar, Naxxramas or Eye of Eternity plays 25 Normal but still reports 25 Heroic, so a check on the group's setting treats it as 10 man.
- `RaidDirectTargeting` puts bots on a target an encounter picks in code, no raid icons: it sends the pet along, keeps a skull a player placed, and clears old cross or square marks so they don't pull bots off the pick.
- `RaidCombatHelpers` answers what raid encounters keep asking per action per tick: is this bot DPS, does this action splash, which heal can it land. `RaidSplash` keeps its per action answers, so a multiplier doesn't look them up again on every call.
- `RaidBurstWindow` holds burst cooldowns until an encounter opens its window, with one multiplier for the whole raid. `RaidOpener` holds DPS on a fresh boss until a tank has held it for 2 s, or 5 s from the pull, and hunters and rogues can free themselves early with a redirect.
- `RaidDefensive` also spends raid cooldowns on a hit the whole raid takes: one bot each gets Aura Mastery, Divine Sacrifice, Anti-Magic Zone, Divine Hymn or Tranquility. `RaidResistAura` can ask for Aura Mastery on frost too, and a paladin on a resistance aura hands it over to a cheaper one mid-fight, so a pick made during a wipe doesn't stick for whole pulls. That also changes which paladin holds the aura on Iron Assembly in #2986.
- `EncounterHelpers::SegmentCrossesCircle` lets an encounter turn down a walk through a hazard, since the hazard sweep only checks where the bot ends up.
- `RaidTankDefensive` skips a button the bot can't pay for (a death knight without the runes, too little rage or mana), and only counts a running one as cover when it lasts past the hit. `ReadyTankDefensiveCount` and `HeldTankDefensiveNames` let an encounter count and hold every tank defensive.
- `GetRaidLeaderOnInstance` finds who leads the raid when the master isn't there: the master if it's on the instance, else the group leader if it is.
- `MovementAction::JumpTo` takes optional speeds, so an encounter can set how fast a bot jumps. Both default to run speed, so existing jumps don't change.
- Hysteria is on the burst cooldown list, so a burst window holds it like the others.
- `ResurrectBringsBackInsane` tells when a res would bring a Yogg-Saron raider back Insane. Only Ulduar's battle res uses it, the res picker itself doesn't change.
- `IsRaidDpsBot` looks up the bot's AI once instead of three times.
- `PlayerbotAI::CastVehicleSpell(spellId, x, y, z)` casts a vehicle spell at a spot on the ground. `PlayerbotAI.h` already declared it, but nothing defined it. Flame Leviathan in #2986 uses it to aim the Demolisher's passenger throw.
- A paladin fix: every rank of Hand of Protection counts as a hand now. Only rank 1 did, so a level 80 paladin could stack another hand on a target that already had its Hand of Protection.

Nothing calls the new pieces yet, so on its own the only behaviour change is the Hand of Protection fix.

## Feature Evaluation

- Minimum logic: helpers and base classes only. The logic runs in the encounters that use them.
- Processing cost: nothing until an encounter uses them. `MoveTo` does the same work as before, it just goes through `TryMoveTo` now. The hazard helpers only run when an encounter asks for a spot, and the nature resistance hold checks the action name before it looks up the hunter, since it runs for every queued action.

## How to Test the Changes

Nothing to see in game on its own. Bots should behave exactly as before, movement included, since `MoveTo` now goes through `TryMoveTo`. To see it working, test #2986, #3064 or #OS, which are stacked on this branch.

## Impact Assessment

- Does this change increase per-bot/per-tick processing or risk scaling poorly with thousands of bots?
    - - [x] No, not at all
    - - [ ] Minimal impact (**explain below**)
    - - [ ] Moderate impact (**explain below**)

Nothing calls into it until an encounter uses it.

- Does this change modify default bot behavior?
    - - [ ] No
    - - [x] Yes (**explain why**)

Only the Hand of Protection fix: a level 80 paladin no longer puts another hand on a target that already has its Hand of Protection.

- Does this change add new decision branches or increase maintenance complexity?
    - - [ ] No
    - - [x] Yes (**explain below**)

It's about 3600 lines of new shared code. In exchange the Ulduar, Trial of the Crusader and Obsidian Sanctum bosses don't each carry their own copy.

## AI Assistance

Was AI assistance used while working on this change?
- - [ ] No
- - [x] Yes (**explain below**)

Yes. I used Claude Code to move these helpers out of my fork's raid strategies and clean them up for this repo's guidelines. I haven't reviewed the code line by line. I tested it in game on my fork instead, through the Ulduar strategy over more than 10 lockouts, and through Trial of the Crusader on 25 normal and 25 heroic.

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

- The nature resistance hunter only counts as eligible above the mana where Aspect of the Viper takes over (`LowMana / 2`), so the role only moves on a real mana drop.
- test-staging's `BossNatureResistanceTrigger` picks the first living hunter, while the hold uses that mana based pick, so the two can name different hunters.
- `RaidAntiFear`'s trigger walks the group in `IsActive`. Happy to put a cached value behind it.
- It's merged with test-staging's SpellHistory change (#3095), so its cooldown checks go through `GetSpellHistory()`.



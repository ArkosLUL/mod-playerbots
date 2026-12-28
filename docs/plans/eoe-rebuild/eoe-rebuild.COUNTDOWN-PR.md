# Countdown PR: draft text, and what `Custom` has to take over

Branch `raid-pull-countdown` (worktree `build-uldpr-wt/raid-pull-countdown`), local only, tip `a3a209ff9`. On `raid-shared-helpers`
`44ff96aed` plus `offensive-potions` `25cd4b8f9`. Reviewed 2026-12-28. Compiled in parts, never linked or run in game.
`aa94fa36e` (`RaidRows`, `RaidFight`, `RaidGeometry`) moves to #2985.

Open: the test on a temporary server (list below), `/self-review` (only the user can start it), the user's go on the text, push,
opening as a draft.

Decided here, tell the user with the text:

- The setting is on by default, like on `Custom`.
- `618c0c9a1` gives tanks the Indestructible Potion like on `Custom`; #3176 has none for tanks. Can be left out.
- `444d635e2` removes options of the waiting places that only Naxxramas, Icecrown and Ruby Sanctum use on `Custom`. They come with those
  raids' PRs, like each raid's own places.

## What `Custom` takes over, after window 271

1. The registration: no raid includes and tables in `RaidPrePull.cpp` and `RaidWaitingPlaces.cpp`; each raid calls `RegisterRaidPrePull`
   or `RegisterRaidWaitingBosses` from its `AddSC_` function. Obsidian Sanctum, Onyxia, Eye of Eternity and ToC need such a function.
2. Two bugs that `Custom` has too (`d7a8486ea`): with `ApplyInstanceStrategies = 0` or `nc -raid prepull` bots never answer a ready
   check near a selected boss, and `TickRaidWaiting` uses the boss without checking that he still exists.
3. The ready check reply: one state byte, no bot id before it.
4. The SQL file with the translations, the config text, the changed "no boss is waiting" whisper.
5. Stays local: the RaidObs notes, `NoteDerived` and `NoteDerivedUnit`, `RaidPrePullAlternate`, the soulwell names until #3007 is merged.

The countdown code runs with `Custom`'s own potion code unchanged.

## Test on the temporary server

- Boss without a row: ready check, `/rw pull 10`; bots walk, answer, pull at zero, early casts land after the tank has him.
- `/rw pull 0` with and without a count, `pull 10 force`, a human main tank, a wipe and a second try, a ready check without a boss.
- Gluth (also from the ledge) and Kel'Thuzad: bots stay with the leader.
- A raid with upstream's older strategies, such as Icecrown: nothing drags bots off their places.
- `ApplyInstanceStrategies = 0`: bots answer ready checks.
- One potion before zero, the next one in the fight.

## Text

Title: `feat(Raid): Let the raid leader count down a boss pull`

---

## Pull Request Description

Stacked on #2985 and #3176 (which itself needs #2876 and #3175). Until those are merged this diff shows their changes too.

Raid bots start a boss fight cold: they don't drink a potion or use Misdirection before the pull, and their first casts only start once the tank is already there. Now the raid leader can count down a pull like with real players.

1. Kill the enemies around the boss, select him and do a ready check within 60 yards. The bots walk to safe places around him and answer when they stand there.
2. Send `/rw pull 10`. In the last seconds they use Army of the Dead, Mirror Image, Misdirection, Tricks of the Trade, a potion and their own buffs, and put shields and heals on the main tank. Long casts are timed to hit just after the tank has the boss.
3. At zero the main tank bot pulls. If a player is the main tank, they pull.

`/rw pull 0` cancels, and `/rw pull 10 force` starts although some bots aren't ready. If something is missing (a bot is dead, low on mana or not in place) the bots say what it is.

It works on bosses that stand still and that the raid can attack. Each raid can register its own places and timing. In this PR only Naxxramas does, because Gluth and Kel'Thuzad attack everyone within 50 yards, so they get no countdown. Malygos (#2877), Trial of the Crusader (#3064), Ulduar (#2986) and Obsidian Sanctum (#3109) will register theirs.

Two smaller things come with it. Tanks also carry an Indestructible Potion now and drink it before a counted pull. And the bots' answer to a ready check was sent in the wrong format, so the server misread it. That's fixed for every ready check.

`Playerbots.RaidPrePull = 0` turns the countdown off.

## How to Test

1. Take a raid of bots to a boss that stands still. TODO: name the bosses from the test.
2. Clear the area, select the boss and do a ready check. The bots spread out around him out of his reach and answer "ready" one by one.
3. Send `/rw pull 10`. They count down, use their cooldowns and potions in the last seconds, and the main tank bot pulls at zero.
4. Send `/rw pull 10` again on another try and `/rw pull 0` right after it. The bots stop the count.
5. Do a ready check with no boss selected. It works as before.
6. Select Gluth and do a ready check. The bots stay with you, and `/rw pull 10` tells you there's no countdown for him.

## Impact Assessment

**1. Performance cost at scale**
- [ ] None
- [x] Minimal (explain below)
- [ ] Moderate or high (explain below)

Only bots inside a raid instance get the new strategy. It has three triggers and two multipliers, and all of them stop at one lookup while no countdown or ready check is running. The places are worked out when the leader does the ready check.

**2. Does this change what bots do by default?**
- [ ] No
- [x] Yes (explain why the new default is better)

A ready check next to a selected boss sends the bots to their places, and `pull 10` in raid chat is the countdown now. Without either, the only change is that tanks carry the extra potion. It's what players expect from a ready check and a pull timer.

## AI Use and Self-Review

**Did you use AI while writing this change?**
- [ ] No
- [x] Yes (say what you used it for and which parts it wrote)

Yes. I used Claude Code to write this on my fork, where my raids use it, and to port it to test-staging. It wrote all of the code and the translations. TODO: name the in-game test once it is done.

- [ ] I have read and understood the [AC guidelines for AI Agentic Engineering](https://www.azerothcore.org/wiki/agentic-engineering) (required if you ticked Yes)

**Review before submitting**
- [ ] I ran a self-review. Tool and model: ______

## Code Provenance

Was any code copied or adapted from another project (CMaNGOS playerbots, MaNGOS, another module)?
- [x] No, all code is original
- [ ] Yes (name the project and original authors below)

## Checklist

- [x] New bot chat lines are translated (see comment above), or there are none.
- [x] New source files use the GPLv2 header.

## Notes for Reviewers

- A raid registers its places and timing while scripts load (`RegisterRaidWaitingBosses`, `RegisterRaidPrePull`). After that the lists are only read, so the map threads need no lock.
- `RaidPrePullSchedule.h` and `RaidWaitingGeometry.h` hold the timing and the maths for the places without any game types.

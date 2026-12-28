# Healer PR: draft text, and what `Custom` has to take over

Branch `raid-healer-combat-mode` (worktree `build-uldpr-wt/raid-healer-combat-mode`), local only, tip `a69b9b21f` on `upstream/test-staging`
`781fec99c`. Ordered by the user 2026-12-28, so that RaidObs stays the only difference from `Custom`. Stands alone, no other PR needed.

It does what `Custom`'s `raid healer engine` does (`src/Ai/Raid/RaidHealerEngine.{h,cpp}`, 160 lines with a strategy, trigger, action,
multiplier and three contexts) with 44 lines: `PlayerbotAI::DoNextAction` puts the healer into the combat engine, and `drop target` leaves
it there. Differences, both from the review of 2026-12-28:

- The healer first gets 2 s in the non-combat engine. Upstream's older raids (Gruul, Hyjal, BT, TK, SWP, ZA, Karazhan, Naxxramas) block
  `dps assist` only in the combat engine, so a switch at once would leave healers without a target for the whole fight.
- It holds only while a living group member who isn't a healer is in sight and in heal range. The combat engine has no `follow`, so a
  healer around a corner would stay there.

`Custom` takes it over later and drops `RaidHealerEngine.{h,cpp}`, its three contexts, the two lines in `ApplyInstanceStrategies`, its
name in `GetInstanceStrategies`, and the doc paragraph in `docs/raids/README.md`. `tools/botobs/bosses/anub_arak.py` reads the old nodes.

Tested 2026-12-28 on the temporary server (upstream's strategies, fix on and off through a test-only switch), Gruul made unattackable
for 34 to 38 s while he kept fighting and the raid took 25% of its health every 4 s:

| | Fix off (2 runs) | Fix on (2 runs) |
|---|---|---|
| Healers outside the combat engine | the whole time | 1 to 3 s, then back in it |
| Power Word: Shield in 20 s | 0, 0 | 3, 5 |
| Mana potion or injector | none | priest and druid, both runs; once Innervate too |
| Priest put 60 yd away, 16 s later (last run of each) | 42 yd from the tank | 10 yd from the tank |
| After the kill | non-combat engine | non-combat engine |

Malygos is no example: he can't be attacked for 4 s after the iris, and healers lose their target for 1 to 2 s when Phase 2 starts.

Open: `/self-review` (only the user can start it), the user's go on the text, push, opening.

## Text

Title: `fix(Raid): Keep healers in combat mode when a boss leaves them no target`

---

## Pull Request Description

A bot without a target goes back to its non-combat strategies. For healers that's a problem in raids, because some boss phases leave them with nothing to attack, like a boss that flies up or the wait between two waves of adds. The raid can still take damage then, but the non-combat strategies have no shields and no mana potions, so they heal worse until there's something to attack again.

Now a healer bot stays in combat mode while a raid boss fight is running and it's in combat itself. It first gets two seconds to pick a new target the old way, because some raids only allow that outside combat mode. And it only stays while it can see someone from the group who isn't a healer, otherwise it follows like before, so it doesn't get left behind around a corner.

Outside boss fights, in dungeons, on vehicles and for everyone who isn't a healer nothing changes.

## How to Test

1. Take a raid of bots with a discipline priest to Gruul and start the fight.
2. Target him and type `.debug setvalue 59 34111490`. Now he can't be attacked, but he keeps fighting. Use `.damage` on a few bots so there's enough to heal.
3. Before: after about a second the priest stops using Power Word: Shield, and healers that are low on mana don't drink a potion.
4. After: two or three seconds later the priest shields again, and healers use their mana potions.
5. Target Gruul and type `.debug setvalue 59 557056` to make him attackable again, then kill him. The healers go back to normal, so they drink, buff and follow.

## Impact Assessment

**1. Performance cost at scale**
- [ ] None
- [x] Minimal (explain below)
- [ ] Moderate or high (explain below)

The new check first asks if the bot is in combat and in a raid, so for almost every bot it ends there. It only runs for bots that are in combat without a target, and it stops at the first group member it can see.

**2. Does this change what bots do by default?**
- [ ] No
- [x] Yes (explain why the new default is better)

Healers in a raid boss fight keep using all of their heals and cooldowns when they have no target.

## AI Use and Self-Review

**Did you use AI while writing this change?**
- [ ] No
- [x] Yes (say what you used it for and which parts it wrote)

Yes. I used Claude Code to find out why healers stop shielding when there's nothing to attack, and it wrote all of the code. The steps above were run in game with AzerothGhost, with and without the change.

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

- Some raid strategies already block `drop target` for this reason, like Lady Vashj's. I left those rules alone, since they cover more than healers.

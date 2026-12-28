# Tinker PR: draft text

Branch `tinker-usage`, `b0529810d`, local only, base `upstream/test-staging` `57707acec`. Checks passed.
Tested 2026-12-28 on the temporary server, twice with the same result: warrior, mage and priest with engineering got the enchant from
`maintenance` and used it about once a minute on a boss dummy (0 to 3 s, 61 to 65 s, 121 to 130 s), never out of combat. A rogue
without engineering kept its enchant and used nothing.
Open: `/self-review` (only the user can start it), the user's go on this text, push, opening.

Title: `feat(Ai/Base): Let engineers use Hyperspeed Accelerators in combat`

---

## Pull Request Description

Hyperspeed Accelerators is the engineering glove enchant that gives 340 haste for 12 seconds, once a minute. Bots never used it. They also never picked it, because an enchant with a "Use:" effect counted as worth nothing when a bot chose its glove enchant.

Now a bot with engineering weighs its haste like it does for on-use trinkets, and uses it in combat at the same moments as its trinkets.

It counts as a DPS cooldown, so a raid strategy that holds cooldowns holds it too. On Bloodlord Mandokir bots don't use it under his gaze, same as trinkets.

I left the other engineering enchants out because none of them gives bots a stat to fight with (rockets, parachute, Nitro Boosts and so on).

## How to Test

1. Take a level 80 DPS bot, select it and send `.setskill 202 450 450` for engineering. Relog the bot.
2. Send it `maintenance`. If the haste is worth more to it than its other glove enchants, its gloves now have Hyperspeed Accelerators.
3. Let it fight something that lives for a minute or two, like a raid training dummy. It gets the Hyperspeed Acceleration buff together with its on-use trinkets, and again about once a minute.
4. Do the same with a bot without engineering. Nothing changes for it.

## Impact Assessment

**1. Performance cost at scale**
- [ ] None
- [x] Minimal (explain below)
- [ ] Moderate or high (explain below)

Only bots with engineering get the new action. When it's time for cooldowns, it looks at the gloves' enchant and at one spell cooldown, and stops there if either doesn't fit.

**2. Does this change what bots do by default?**
- [ ] No
- [x] Yes (explain why the new default is better)

Bots with engineering do a bit more damage or healing, like a player with that profession.

## AI Use and Self-Review

**Did you use AI while writing this change?**
- [ ] No
- [x] Yes (say what you used it for and which parts it wrote)

Yes. I used Claude Code, and it wrote all of the code. The steps above were run in game with AzerothGhost, on a warrior, a mage and a priest with engineering and a rogue without it.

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

- The gloves are used through `CMSG_USE_ITEM`, the same way `UseTrinketAction` does it.

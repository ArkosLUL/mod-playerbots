# fix(Bot): Do not cancel a heal that removes a heal absorb

## Pull Request Description

Bots cancel a heal when their target reaches full health, because another healer was faster. A player with a heal absorb like Lord Jaraxxus' Incinerate Flesh can be at full health and still need the heal, since only healing takes the absorb off. Bots cancelled those heals too, so the absorb stayed.

Bots now finish the heal when the target has a heal absorb.

Healer bots don't pick a player at full health on their own, so today you only see this when you order the heal. The Trial of the Crusader strategy in #3064 picks the player with Incinerate Flesh and needs this change.

## How to Test

1. Get Incinerate Flesh from Lord Jaraxxus on a player who is at full health.
2. Order a healer bot to heal that player with `cast`. Before, the bot stopped the cast right away, now it finishes it and the absorb gets smaller.
3. Order a heal on a player at full health without an absorb. The bot still cancels it.

## Impact Assessment

**1. Performance cost at scale**
- [x] None
- [ ] Minimal (explain below)
- [ ] Moderate or high (explain below)

**2. Does this change what bots do by default?**
- [ ] No
- [x] Yes (explain why the new default is better)

A heal on a player with a heal absorb is no longer wasted.

## AI Use and Self-Review

**Did you use AI while writing this change?**
- [ ] No
- [x] Yes (say what you used it for and which parts it wrote)

I used Claude Code to find the cause and write the fix. It wrote all of the code. My raids on Lord Jaraxxus have run it on my fork since October.

- [ ] I have read and understood the [AC guidelines for AI Agentic Engineering](https://www.azerothcore.org/wiki/agentic-engineering) (required if you ticked Yes)

**Review before submitting**
- [ ] I ran a self-review. Tool and model: Claude Code, Opus 5.6

## Code Provenance

Was any code copied or adapted from another project (CMaNGOS playerbots, MaNGOS, another module)?
- [x] No, all code is original
- [ ] Yes (name the project and original authors below)

## Checklist

- [x] New bot chat lines are translated (see comment above), or there are none.
- [x] New source files use the GPLv2 header.

## Notes for Reviewers


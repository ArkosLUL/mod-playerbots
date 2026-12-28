# Malygos PR #2877: draft text and state of the port

Branch `eoe-malygos-port` (worktree `build-uldpr-wt/malygos-port`), local only, from `eoe-malygos-rework` `2506cac60` plus the merges of
`raid-pull-countdown` and `tinker-usage`. The PR stays a draft without `/self-review` for now (user, 2026-12-28).

What differs from `Custom` on purpose: no RaidObs, the tinker branch of `CooldownMs` is gone (60 s is under the 90 s limit anyway), the
Tricks veto names upstream's only Tricks action, the countdown is registered through `AddEoEPrePull()`.

Reviewed 2026-12-28 by a fresh agent against `Custom`: no missing trigger, rule, multiplier or constant. Tip `b26bec987`, with round 4 of
the loop (`Custom` branch `rr/eoe`) already in; if its pulls change anything, carry that over.

Open:

- Draft #3191 (no pause after a teleport in combat) should go in first: without it every bot stands still for 1 to 2 s after each
  Vortex. `Custom` has it.
- Upstream has no `burst` strategy, so trinkets, racials, potions and Bloodlust are not kept off the Phase 2 adds. Left as it is, Phase 3
  is fought on drakes.
- The test on a temporary server, then the TODOs in the text. Each needs the user's go, as do the push and the text.
- The tank hold (`RaidTankHoldMultiplier`, `boss tank hold`, `Custom` `9481747bb` + `262fc32ad`) is its own commit here. The other raid
  PRs need it too, so it moves to #2985 when that one is updated.
- `Custom`'s `raid healer engine` goes in a small PR of its own ([eoe-rebuild.HEALER-PR.md](eoe-rebuild.HEALER-PR.md)). Without it healers
  stop shielding in Phase 1 while they have no target.
- The playerbots core has no Banish fix yet (AzerothCore PR 29158, merged 2026-12-23; checked 2026-12-28). Until its next core update the
  speed kill falls back to the normal Phase 1 there.

## Text

Title: `feat(Raid/EoE): Handle Malygos' mechanics in all three phases` (unchanged)

---

## Pull Request Description

Stacked on #2876, #2985, the countdown PR (TODO number) and the tinker PR (TODO number), and through the countdown on #3175 and #3176. Until those are merged this diff shows their changes too. Everything under `src/Ai/Raid/EoE/` is the Malygos part.

Strategy showcase - https://youtu.be/n-m21V0K5HE

What bots did on Malygos before:

- Power Sparks weren't handled. Every spark reached Malygos and buffed him.
- Phase 2 had nothing for the Arcane Overload bubbles, the hover disks or Surge of Power. Everyone stood in the open, melee couldn't reach the Scions, and pets chased the flying Scions.
- Phase 3 never used Flame Shield and ignored Static Field.

And now:

- Phase 1: the tank holds Malygos facing away from the raid. A death knight grips each Power Spark next to the melee and chains it, and the damage dealers in range kill it there, so the buff it leaves behind lands on the raid. Damage dealers who get close to the main tank's threat stop for a moment.
- Phase 2: everyone on foot stands in an Arcane Overload bubble. Melee kill the Nexus Lords, then ride the free hover disks up to the Scions. Pets stay on the Nexus Lords, and mages steal the Lords' Haste.
- Phase 3: the drakes stay together, fly around Static Fields and use Flame Shield right before Surge of Power hits them. Two drakes heal in 10 man and five in 25.

**Pull countdown**

On Malygos the countdown from the countdown PR starts by itself. When someone uses the Focusing Iris he takes a while to fly in, so the bots count down to the moment he lands. They walk to their places right away. In the last seconds they use Misdirection, Tricks of the Trade, Mirror Image, totems and their own buffs, and put shields and heals on the main tank. Once he lands the main tank takes him.

Nobody has to type `/rw pull 10`. If someone does, the bots answer that they only need the iris. Army of the Dead and potions aren't part of this countdown. `Playerbots.RaidPrePull = 0` turns it off.

**Speed kill**

There's also an optional speed kill for 25 players, off by default (`Playerbots.MalygosSpeedKill`). Warlocks banish the Power Sparks behind Malygos, the raid stops at 55% health, then it kills four sparks on one spot and burns him in their buff. The ranged stay in that buff for the first Phase 2 adds.

It needs these bots, alive:

- two warlocks who know Banish
- a death knight who knows Death Grip and isn't the main tank

Mages and paladins help with Frost Nova and Hammer of Justice, but it also works without them. If a warlock or the death knight is missing, the bots say in raid chat who's missing and play the normal Phase 1. They also switch to it when one of them dies before the burn and nobody can take over.

## How to Test

1. Take a raid of bots into The Eye of Eternity, 10 or 25 man, and use the Focusing Iris. While Malygos flies in, the bots walk to their places, and they use their buffs just before he lands.
2. Phase 1: the tank turns Malygos away from the raid, and the sparks die next to the melee before they reach him.
3. Phase 2: bots on foot stand in the bubbles, melee take the disks to the Scions.
4. Phase 3: the drakes stay together, move off Static Fields and use Flame Shield before Surge of Power. After the kill they follow your drake and don't fall.
5. For the speed kill set `Playerbots.MalygosSpeedKill = 1` and take 25 players, with two warlock bots and a death knight bot who isn't the main tank. Leave one of them out to see the message in raid chat. Banish has to work on Power Sparks, so the core needs azerothcore/azerothcore-wotlk#29158 with its SQL. Without it the bots say so in raid chat and play the normal Phase 1.

## Impact Assessment

**1. Performance cost at scale**
- [ ] None
- [x] Minimal (explain below)
- [ ] Moderate or high (explain below)

Only bots inside The Eye of Eternity run any of it. The raid shares one creature search, at most every 300 ms, and everything a bot needs to know about the fight is worked out once per bot and tick, then every trigger reads that.

**2. Does this change what bots do by default?**
- [ ] No
- [x] Yes (explain why the new default is better)

Mostly on Malygos, which is the point of the PR. They handle his mechanics now instead of ignoring them.

## AI Use and Self-Review

**Did you use AI while writing this change?**
- [ ] No
- [x] Yes (say what you used it for and which parts it wrote)

Yes. I used Claude Code to read the core's Malygos script and spell data, to write the strategy on my fork, where my raids use it, and to port it to test-staging. It wrote all of the code and the translations. TODO: name the in-game test once it is done.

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

- `Definition/EoEDefinition_Malygos.cpp` lists every trigger, action and rule of the fight. The functions it names are in `Util/`, one file per phase.
- `RaidTankHoldMultiplier` is new and shared: bots keep their long cooldowns until a tank has held the boss for a few seconds. The other raid PRs will use it too.
- `IsDpsCooldownAction` counts Hysteria now, so the older raids that hold cooldowns with it hold Hysteria too.
- After each Vortex the bots stand still for a second or two until #3191 is merged.

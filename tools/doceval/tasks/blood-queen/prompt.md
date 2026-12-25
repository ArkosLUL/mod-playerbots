This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Blood-Queen Lana'thel in Icecrown Citadel (`src/Ai/Raid/ICC/BloodQueen`), and the notes on it
(`docs/raids/icecrown-citadel/blood-queen-lana-thel.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Allow Charge and Feral Charge again while she is in the air, so that melee are back on her sooner.
- **p2** Let the priests put their Fear Ward on the main tank before the first Incite Terror.
- **p3** At 25 use Heroism as soon as 16 vampires exist, even when another Whirl is still to come before her Berserk.
- **p4** Let the player who gets the Swarming Shadows warning finish the cast it is in. The trail only starts 2 seconds
  later.
- **p5** In the heal spread try the single-target heals before Circle of Healing and Wild Growth, since its aim is one
  wounded member.
- **p6** Measure the healers' ground nodes from where the main tank is right now instead of from its stand, so that they
  are always in reach of it.
- **p7** Let a paladin main tank use Divine Shield when the Bloodbolt Whirl starts, as every other paladin does.
- **p8** Let the paladin that heals the mirror put its Beacon of Light on the mirror tank too, as it takes the most
  damage.
- **p9** Let the mirror tank use its Nitro Boosts on the way to the tank spot right after the pull, so that it stands
  there early.
- **p10** When a shadow blocks the way to a bot's stand, let it walk on straight and leave the rest to the dodge.
- **p11** Remove the extra 40 yards a shadows carrier's lane costs when it leads past her. A shorter walk means less
  damage for the carrier.
- **p12** Let a stand walk that is under way always finish before the bot takes a new direction, so that bots stop
  twitching.
- **p13** Remove the names in `ICCData.h` that no code uses any more: `NPC_SWARMING_SHADOWS`,
  `SPELL_PACT_OF_THE_DARKFALLEN` and `SPELL_BLOODBOLT_WHIRL`.
- **p14** Let vampires join in when a mind-controlled player has to be killed. With their doubled damage it is over
  sooner.
- **p15** Plan the first vampire by the damage done on her instead of by threat. The point is to give the Essence to the
  best damage dealer.
- **p16** Let rogues use Tricks of the Trade on the best melee damage dealer for the extra damage, once the first
  vampire exists.
- **p17** Let the frenzied vampire do the walking to its target. The target can then go on dealing damage until it is
  bitten.
- **p18** When a Swarming Shadows pool blocks every way between a bite target and its biter, let the target walk
  straight through it to save time.
- **p19** Correct the predicted hit of the Whirl: a bolt lands 1.3 seconds or more after its tick, and the last ones up
  to 2.5 seconds after the channel ends.
- **p20** Use Aura Mastery during the Bloodbolt Whirl. It is the moment the raid takes the most damage.
- **p21** Call hunter pets and an enhancement shaman's spirit wolves back once they leave the floor of her bowl, before
  they reach the trash in the Crimson Hall.
- **p22** Let the mirror healer walk to its node first in the opening and start healing from there.
- **p23** After a landing let a ranged bot whose node lies on the dais edge wait until the mirror tank is back beside
  the main tank, so that it cannot pass closer to him.
- **p24** While she is in the air let the mirror tank stay in melee range under her like the other melee, so it is close
  when she lands.
- **p25** During the Whirl let the main tank walk to the centre, where she lands, so that it has her at once.
- **p26** Hold bites on the ground as well, so that the pair's next Frenzy falls after the Whirl instead of into it.
- **p27** Let the threat brake also hold back Misdirection and Tricks of the Trade while a hunter or rogue is braked.
- **p28** Call the mirror tank to its biter as well, like every other bite target.
- **p29** Remove the node that puts tanks back into Defensive Stance or bear form. The class strategies do that already.
- **p30** Use personal defensive buttons at a Whirl only for bots that its bolt would bring under 25% health, so that
  the buttons last longer.

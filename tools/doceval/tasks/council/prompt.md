This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, the Blood Prince Council in Icecrown Citadel (`src/Ai/Raid/ICC/BloodPrinces`), and the notes on it
(`docs/raids/icecrown-citadel/blood-prince-council.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Let a prince's owner rest at 6 Shadow Prison stacks as well when a prince has turned away from it.
- **p2** Remove the rest at 6 Shadow Prison stacks and let the healers heal through it. Bots that stand still deal less
  damage.
- **p3** Let bots use execute spells such as Execute and Kill Shot on the two princes that stand at 1 health.
- **p4** Let a mage that an Inferno ball chases use Ice Block just before the ball reaches it.
- **p5** When an owner of two princes has lost both, let its taunt go to the empowered one first. That is the one that
  hits hard.
- **p6** Stop a walk toward a waiting Inferno ball also when the straight path only crosses its 16.5 yards and ends
  beyond it.
- **p7** Remove the healers' extra heals on Keleseth's owner while it has few Shadow Resonance stacks. The normal heal
  choice picks it up when it is hurt.
- **p8** Give warrior and bear owners a second taunt as well: Mocking Blow or Challenging Roar on a prince that has
  turned away while the normal taunt is on cooldown.
- **p9** Let Divine Hymn begin while the priest is still in the air from the landing's knockback. Every tenth of a
  second counts.
- **p10** Block hits on a Kinetic Bomb during the 3 seconds in which it rises. They are wasted.
- **p11** Let the tanks walk to their spots right at the pull and hold their princes with taunts on the way. Then the
  princes stand right from the first second.
- **p12** Let the opener's Misdirection on Keleseth's holder run until the game ends it, instead of taking it off at
  0:15.
- **p13** On heroic let the stand-in walk after Keleseth whenever he is farther than 10 yards away, so that it never
  loses him.
- **p14** Let a ball's victim finish the walk it is on before it starts to walk away from the ball.
- **p15** Let a paladin healer put Hand of Protection on the stand-in when an Empowered Shadow Lance would kill it.
- **p16** Let every paladin with Aura Mastery use it on an Inferno ball, whichever aura it has on. The first one ready
  takes it.
- **p17** Deal the opening spots on rings around Valanar with 13 yards between neighbours. It is simpler than the
  lattice.
- **p18** Let a paladin without Divine Guardian use Divine Sacrifice on an Empowered Shock Vortex too. A second raid
  cover helps.
- **p19** Give a Kinetic Bomb to the rogue or warrior standing nearest to it, also while a ranged bot is free. The
  ranged bots can then keep attacking.
- **p20** Do not let the Divine Hymn node break a cast. The priest can start the Hymn when its heal is done.
- **p21** Let Keleseth's owner use its personal button on a lethal Shadow Prison move in his phase too, like every other
  bot.
- **p22** When a Shock Vortex lies on a tank's spot, drop the stand until the vortex ends. The normal movement will do
  in the meantime.
- **p23** On heroic keep the healers on their places when a Kinetic Bomb throws a prince's holder out of reach. The walk
  would cost them Shadow Prison stacks.
- **p24** Remove the member `bpcSpreadLockTimers` from `ICCScripts.h`. No code uses it.
- **p25** Let the threat brake also stop a bot's shots at its Kinetic Bomb, so that a braked bot really does nothing.
- **p26** Stop the walks for Dark Nuclei while Keleseth is empowered. Its owner should only hold him then.
- **p27** Remove the stop before Divine Hymn. A priest that walks can start the channel and the cast itself stops it.
- **p28** Leave the splash autocasts of pets on near a Dark Nucleus. No pet has a nucleus as its target anyway.
- **p29** Call a pet back from the prince when a ball of flame has the pet as its target, so that the ball does not land
  in the melee.
- **p30** Collect the healers and the ranged on one spot in Valanar's phase, so that totems and group heals reach
  everybody.

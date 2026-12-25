This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Festergut in Icecrown Citadel (`src/Ai/Raid/ICC/Festergut`), and the notes on it
(`docs/raids/icecrown-citadel/festergut.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Let the holder drag him by standing at the full chase stop beyond his spawn, without the deduction for the
  overshoot.
- **p2** Remove the opening spots and let everybody walk in at the pull. That makes the code before the pull much
  simpler.
- **p3** Do the walk to the tank spot first and take Defensive Stance or bear form when the tank stands there.
- **p4** Let bots use Nitro Boosts on the walk to their opening spots, so that the raid is ready sooner.
- **p5** Let a relieved tank stop attacking completely until its Gastric Bloat has run out, instead of the threat brake.
- **p6** Put a third tank that holds him on the close spore anchor, so that the other two tanks can stay on their tank
  spots.
- **p7** Let the brake also cancel a Killing Spree that is already running when the rogue goes over the limit in the
  first seconds.
- **p8** Let a paladin whose own Hand of Sacrifice has brought it low be healed first when Pungent Blight is near, so
  that it can still cast Divine Sacrifice.
- **p9** Allow a far anchor to flip at any time of a wave. A stack must never stand in goo.
- **p10** Move the melee legs to wherever he has settled, so that they need no release when he stands off his spawn.
- **p11** Let a tank down to its last ready button use it at 2 Inhaled Blight. The healers need the help then as well.
- **p12** When no other tank can take him at 9 Gastric Bloat, let a mage or a rogue taunt-swap with Hand of Protection
  or Evasion until the stacks are gone.
- **p13** Let the victim of a Vile Gas walk away from its neighbours instead of having the neighbours move.
- **p14** Let the bot tanks swap at 6 Gastric Bloat, so that no tank ever comes near the explosion.
- **p15** Let a holder walk to him and drag him back also in the middle of a spore wave when he stands 4 yards off his
  spawn.
- **p16** Let rogues put Tricks of the Trade on the best damage dealer. The 15% extra damage helps against the 5 minute
  Berserk.
- **p17** After a Malleable Goo has flipped a far anchor, leave it on its new spot until goo fouls that one too.
- **p18** Let a healer walk back to its slot at once after it has waited out a goo, also in the seconds in which Vile
  Gas is due.
- **p19** Let a paladin that has been dealt Divine Sacrifice for Pungent Blight go on casting its other spells until the
  cover window opens.
- **p20** At 25 use one stack for all the ranged and healers during the Gas Spores. One anchor is simpler than two.
- **p21** Let a paladin keep its Divine Shield up after it has removed Gastric Bloat, so that it takes no damage for
  some seconds.
- **p22** Give the ranged the 18 yard ring first. From there the walk to the far spore anchors is shorter.
- **p23** Let a stand walk also break a positive channel such as Hymn of Hope when a spore stack is waiting for the
  priest.
- **p24** When a stack shift would leave the group's fixed player out of reach, do not shift but let the members dodge
  one by one.
- **p25** Hold only the pet's own attack commands before a tank has him, and let `pet acid spit` through, since that one
  is cast by the hunter's node.
- **p26** Exempt the healers from the opening brake. They do no damage worth mentioning anyway.
- **p27** Cut the hit that the raid cover for Pungent Blight is dealt on by the lowest number of Inoculated stacks in
  the raid.
- **p28** Start the raid test's engage only when the bots stand on their opening spots, since some pulls engaged before
  their walk had even begun.
- **p29** Let the damage dealers' brake start at 90% of the holder's threat and end at 80%, as for the tanks. That is
  safer.
- **p30** Let the healers shield and top everybody up in the last seconds before Pungent Blight lands.

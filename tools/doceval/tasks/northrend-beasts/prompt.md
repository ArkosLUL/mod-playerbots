This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, the Northrend Beasts in the Trial of the Crusader (`src/Ai/Raid/ToC/NorthrendBeasts`), and the notes on it
(`docs/raids/trial-of-the-crusader/northrend-beasts.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Stop reading the slime pools when both worms are dead.
- **p2** Let the swap tank taunt Gormok as soon as the holder has 3 Impale stacks, also when it still carries stacks of
  its own.
- **p3** Let the tank turn its back to a wall at Icehowl, so that Whirl cannot throw it, and measure how many bots each
  breath freezes.
- **p4** Let the bots dodge only the start and the end point of the charge, because only these two are tested.
- **p5** Leave the Fire Bomb to the generic avoid aoe action and delete the own dodge.
- **p6** Work out the breath bearings from scratch on every tick while Icehowl walks after his tank.
- **p7** Let all DPS kill Dreadscale first and keep Acidmaw for the end.
- **p8** Let the melee stand at 8 to 13 yards from Icehowl, so that they do not lose reach of him.
- **p9** Give the melee's snobold pick a range test, so that melee bots do not walk across the room to a snobold on a
  ranged bot.
- **p10** Use one movement action for the slime pools and a second one for the walk to a Burning Bile carrier, so that
  each stays simple.
- **p11** Keep the Burning Bile spread rule running for the bots that still carry it after both worms are dead.
- **p12** Keep the melee away from a slime pool by the size it has at the end of its life, so that they only have to
  move once.
- **p13** Let all DPS kill the last two snobolds before Gormok dies, so that nothing is left when the worms come.
- **p14** Update the melee stands behind the mobile worm on every tick while the worm walks, so that they always fit.
- **p15** Let Gormok's victim dodge the Fire Bomb too, since the hit costs it 5 to 6 thousand health.
- **p16** When no spot fits every rule, drop the reach to the target first and keep the 10 yard spread.
- **p17** Test only the end point of a worm walk for pools, not the way there.
- **p18** Let a paladin with Paralytic Toxin press Divine Shield once it is paralysed, and not earlier.
- **p19** Deal the tank duties with IsMainTank and the assist index instead of the shared deal. That is shorter and
  works for two and three tanks.
- **p20** Take the direction of Icehowl's charge from his facing after he has jumped back.
- **p21** Let the melee bots with Burning Bile stay in the melee group and keep hitting the worm, since the healers can
  heal the pulses.
- **p22** Let the mobile worm's holder taunt back when the worm has turned to another tank during Spew.
- **p23** Cast Hand of Protection on the tank Gormok is hitting once it has 5 Impale stacks, because it needs the reset
  the most.
- **p24** Move a bot to another breath bearing as soon as one holds one bot fewer than its own.
- **p25** Add Army of the Dead to the cooldowns that death knights press in Icehowl's daze.
- **p26** While a worm is under ground, let its duty follow the form it had when it went down.
- **p27** Switch the melee to Acidmaw as soon as Dreadscale has less health than Acidmaw, and back as soon as it has
  more.
- **p28** Let the ranged damage dealers walk to their breath places five seconds before the daze ends, as the healers
  do.
- **p29** Save Nitro Boosts for Icehowl's first daze instead of spending them on a short cure walk.
- **p30** Let the mobile worm's holder keep walking its worm out of a slime pool while the worm casts Spew.

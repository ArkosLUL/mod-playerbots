This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, the Lich King in Icecrown Citadel (`src/Ai/Raid/ICC/LichKing`), and the notes on it
(`docs/raids/icecrown-citadel/the-lich-king.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Cap the free tank's walk to a Shambling it has to taunt at 12 yards while it holds another one, so it never
  drags that one's cone over the raid.
- **p2** Let the melee bot that keeps a stun ready use it on the first Enrage cast in its reach. Enrages come more often
  than Shockwaves cast on a move.
- **p3** Let a bot that dies in a Val'kyr's arms past the edge get up again with its Soulstone, which saves a battle
  resurrection.
- **p4** Add Holy Wrath to the stuns that are called on an Enrage cast. A paladin often has it ready while everything
  else is down.
- **p5** Count the next two swings of each attacker instead of one when deciding whether a tank needs a heal ahead of
  the hit.
- **p6** Let warlocks and mages cast Rain of Fire and Blizzard on the ghouls in phase one; three or more of them stand
  together in the melee.
- **p7** In phase two, hold a leftover Raging Spirit 16 yards north of the stack, so Soul Shriek reaches nobody.
- **p8** When the free tank fetches a stunned Shambling within 10 yards of him, let it come from the side away from the
  platform's centre, so the cone points at the rim.
- **p9** From the second Shambling on, let all ranged damage dealers stay on a Shambling until it is dead, so fewer are
  up at once.
- **p10** Remove the code in `PlayerbotFactory::InitClassSpells` that teaches Inferno. Warlock bots learn their spells
  from the trainer list anyway.
- **p11** Allow Mirror Image in the winters again. The images attack what their mage attacks.
- **p12** Let hunter bots pull a new Shambling to the inner line with Distracting Shot, so the free tank does not have
  to walk to it.
- **p13** Let healers use their wands on a Shambling while nobody needs a heal. It costs no mana.
- **p14** Let melee damage dealers follow a Val'kyr past the broken ring with the ordinary reach walk, instead of a
  special ledge walk.
- **p15** Keep every stand and walk 11 yards off each Shadow Trap, so that its 10 yard throw can never hit anybody.
- **p16** At the start of a winter let the free tank take the Raging Spirits first. They come free after 3 seconds, and
  a Shambling can wait.
- **p17** Let healers cast Pain Suppression and Guardian Spirit on a spirit tank in the first winter. They would be
  wasted otherwise.
- **p18** In a Val'kyr wave put the melee on the first Val'kyr and the ranged on the second, and everybody on the third,
  as the video guide does.
- **p19** Start the Defile spread with the cast itself instead of 3 seconds before it is due, so the raid stays stacked
  for longer.
- **p20** Let a paladin tank cast Avenger's Shield whenever it is ready in phase one. It is its best area threat.
- **p21** At the last steps of the ring walk send the warlocks to their last place together with the other ranged,
  instead of letting them wait at the place before.
- **p22** On a step of the ring walk let the main tank run to the next place instead of walking backwards. The step then
  takes 3 seconds instead of 5 or 6.
- **p23** At 41.5% walk the raid to its places for the second winter, so nobody is late when his cast starts.
- **p24** In phase three hold him 40 yards out instead of 32, for more distance between the two sides.
- **p25** Let the free tank, too, walk backwards on its own steps while it holds Shamblings, so that their swings come
  from the front.
- **p26** Give the melee's walk round a trap to its target (`reach`) and the walk round a puddle to a Val'kyr the 15
  second limit that the stands have.
- **p27** Let a chaser's walk to a Val'kyr go round the second puddle in its line as well, not only the first.
- **p28** Remove the Lich King members of `IccInstanceState` that no code writes any more.
- **p29** When the free tank is dead, let a damage dealing paladin or death knight taunt the next Shambling.
- **p30** Move the Cleansing Totem replacement into one shared helper, since Rotface has the same code.

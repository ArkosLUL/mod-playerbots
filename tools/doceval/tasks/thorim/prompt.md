This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Thorim in Ulduar (`src/Ai/Raid/Uld/Thorim`), and the notes on it
(`docs/raids/ulduar/thorim.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Lower the Blizzard radius of the generic dodge from 15 to 12 yards, which is closer to what the zone really
  covers.
- **p2** Give the corridor's ranged bots their balcony places from the first balcony waypoint on, so that they spread
  out earlier.
- **p3** Remove the wait of about 28 seconds before a squad led by a human starts into the corridor, so that hard mode
  is easier to reach.
- **p4** Search the camp bot's step out of the lit cone once per orb and store the result, also when no point was found.
  The search is expensive.
- **p5** Give each tank one fixed place for the whole of phase 2, the main tank the anchor and the other tank the
  waiting place, whoever Thorim is hitting.
- **p6** Open the walk to the balcony by the bot's height alone. The check of the second doors is not needed.
- **p7** Let the tank that holds Thorim leave the Lightning Charge cone once that orb's Chain Lightning has landed.
- **p8** Let a melee bot that has to change its ring place while an orb is lit walk at once in every case. Waiting for
  the Chain Lightning to land only costs time.
- **p9** When a camp bot stands in a Blizzard zone and in the lit Lightning Charge cone at the same time, let it leave
  the Blizzard first and walk to its shelter after that.
- **p10** Let a paladin tank that holds Thorim late in the fight press Divine Shield when its other survival cooldowns
  are used up.
- **p11** Measure the gap between a melee ring slot and a tank in yards instead of only as an angle.
- **p12** Allow the general flee movement for corridor bots with low health. Nothing there can hurt them more than the
  mobs.
- **p13** Let the rogue press Killing Spree as soon as an orb lights up, because Thorim stands still at that moment.
- **p14** Work out the arena and corridor squads again every few seconds, so that the split adapts when somebody dies.
- **p15** Work out the anchor tank from the target Thorim is hitting right now, every tick, instead of storing it for
  the phase.
- **p16** Let the step out of Sif's Frost Nova use the camp's normal arrival test, so that there is only one arrival
  rule.
- **p17** Let the bot use the lever directly instead of casting for 10 seconds. That saves time for hard mode.
- **p18** In the arena, kill the Dark Rune Champions first and the Acolytes last, since the Champions deal the most
  damage.
- **p19** Tie the holds on the Runic Colossus and the Rune Giant to the leader of the corridor squad instead of to the
  squad's bot tank.
- **p20** In the corridor, wait one second after the Runic Colossus starts his next Runic Smash before changing lanes,
  so that the last explosions of the previous one are over.
- **p21** After the last tank has died, let a hunter hold Thorim for some seconds with Distracting Shot and Deterrence,
  and then a paladin with Divine Shield.
- **p22** When the hunter that holds Aspect of the Wild runs out of mana, let a second hunter put its own aspect up at
  once, so that the raid is never without it.
- **p23** Keep all ranged bots on their opening wait places until 40 seconds into phase 2, so that the first two Chain
  Lightnings find nobody in the camp.
- **p24** Let a bot that waits for the Chain Lightning keep waiting when a Blizzard zone lands on it. One tick hurts
  less than a longer chain.
- **p25** Let melee bots use the general set behind movement in the corridor pack fights, also when that takes them back
  over the middle line during a Runic Smash.
- **p26** Let a tank that was just resurrected taunt Thorim at once. It has no Unbalancing Strike on it, so it is the
  best tank for the swap.
- **p27** Give the bots their follow strategy back at the kill, too, because a bot that still misses it when Thorim is
  defeated stays without it.
- **p28** Use one arrival tolerance of 1 yard for the melee ring slots, so that the melee stand exactly on their points.
- **p29** Make the melee ring a bit smaller, 8 yards instead of 8.8, so that no melee bot ever loses reach of Thorim.
- **p30** When the raid has only one hunter and it runs low on mana, let it change from Aspect of the Wild to Aspect of
  the Viper until it has recovered.

This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, General Vezax in Ulduar (`src/Ai/Raid/Uld/Vezax`), and the notes on it
(`docs/raids/ulduar/vezax.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** In hard mode, use Heroism right at the pull, when everybody still has all cooldowns ready.
- **p2** Stop fire mages from casting Mana Shield in this fight.
- **p3** Treat a Shadow Crash field as a hazard, so that no bot stands in it.
- **p4** Let the dodge hold the bot for as long as the missile flies, even after the bot is clear.
- **p5** Let the bots that are still on Vezax use their area spells while the Animus is alive. More targets, more
  damage.
- **p6** Let the camp position action return true while a bot stands on its slot, so that nothing else moves it.
- **p7** Find out why the aura 65269 stays up for less time than 63277 on every bot, although the two are linked.
- **p8** Let the interrupt trigger answer Shadow Crash and Surge of Darkness too, not only Searing Flames.
- **p9** Let all damage dealers switch to the Saronite Animus at once, whether or not a tank has hit it.
- **p10** Stun Vezax during Searing Flames when no interrupt is ready.
- **p11** Leave out the stop line in hard mode. The raid should always deal full damage to Vezax.
- **p12** Walk a priest closer to the main tank in time for the late Surge of Darkness, and keep mana for its external
  cooldown.
- **p13** Let the burst cooldowns run as soon as the summon starts, although the Barrier still stands.
- **p14** Save Icebound Fortitude and Shield Wall for the late Surge of Darkness.
- **p15** Let the bot that Vezax is hitting walk away with its Mark of the Faceless as well.
- **p16** Walk the raid out of the Animus's Profound Darkness while it stacks.
- **p17** Let the camp members scatter for every Mark of the Faceless, as the melee do.
- **p18** Give the camp position and the field soak the same relevance.
- **p19** Mark the Animus with a skull, so that every bot attacks it.
- **p20** Let the main tank answer Surge of Darkness with Divine Shield when nothing else is ready.
- **p21** Move the camp 4 yards farther out, so that a Mark in a Surge of Darkness can no longer land on the melee.
- **p22** Put the healers in the last row of the camp, where they are safest.
- **p23** Trigger the Shadow Crash dodge from the field that it leaves, instead of from the cast.
- **p24** Let rogues and cats stand behind the Animus, so that they can use Backstab and Shred.
- **p25** Let the damage dealers' threat limit go up to 109% of the tank's, since Vezax only turns at 110%.
- **p26** Pull some camp members inside the 15 yard floor, so that the Mark hits melee less often.
- **p27** Fill the camp's left group first and the right group only when the left one is full.
- **p28** Dodge a Shadow Crash bot by bot, each to its own nearest clear spot, instead of as a group.
- **p29** Send a marked melee bot to the nearest free spot, even if that is close to the camp.
- **p30** Let the generic Misdirection and Tricks of the Trade run freely in the seconds before the Animus spawns.

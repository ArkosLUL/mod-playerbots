This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Sindragosa in Icecrown Citadel (`src/Ai/Raid/ICC/Sindragosa`), and the notes on it
(`docs/raids/icecrown-citadel/sindragosa.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Let a bot that hides behind an ice tomb stand up to 3 yards off the line through it. That is still out of her
  sight.
- **p2** Let a retribution paladin in reach use Hand of Sacrifice on the holder in the last phase.
- **p3** Put the heroic carriers' places only 15 yards apart, so that they are nearer to her.
- **p4** Bring back a saved `rti` icon for the ice tombs, so that all ranged bots break the same one.
- **p5** Use Nitro Boosts also to reach a stand faster after the Cold, since they are ready most of the time.
- **p6** Let the free tank wait at the melee place M on the ground, so that it can deal damage.
- **p7** Let the swapping tank taunt from wherever it stands, so that a swap is never late.
- **p8** Let heroic damage dealers with Unchained Magic cast up to 2 stacks in the last phase, like the normal ones.
- **p9** Remove the dodge's extra yard, so that last-phase stands can lie 11 yards from the tomb spot.
- **p10** Let the healers use the ranged damage dealers' place, so that the raid has only one.
- **p11** Let bots Disengage or Blink out of Blistering Cold in whatever direction they face at that moment.
- **p12** Let gripped heroic carriers go on casting until Blistering Cold begins.
- **p13** Test in a pull whether a hiding melee bot can hit the newest ice tomb through its ice block.
- **p14** Let rogues use Tricks of the Trade on whoever is best at the pull.
- **p15** Let carriers with Instability walk through the raid to their planned place, however long that takes.
- **p16** Have the unprobed tank and melee stands checked with navprobe before you rely on their floor.
- **p17** Keep an older ice tomb of the last phase alive for as long as a stacked bot hides behind it.
- **p18** Move a paladin's Beacon of Light to the new holder also when the paladin was in a tomb while the tanks
  swapped.
- **p19** Let the strongest damage dealer stand in for the tank swap when the raid has only one bot tank.
- **p20** Let a bot tank turn her toward the west, so that her tail points away from the raid.
- **p21** Let a last-phase beacon freeze at the nearest free spot instead of always at the same tomb spot.
- **p22** Let the free tank start the swap at once in the last phase, even with 2 or 3 stacks of Mystic Buffet.
- **p23** Swap the tanks in the middle between two Frost Breaths instead of right after one.
- **p24** Start the healers' external cooldowns on every holder at 3 stacks, whatever its class and buttons.
- **p25** Give the tank a taunt from behind its ice tomb, as the animated guide does.
- **p26** Use the fixed carrier places in normal mode as well.
- **p27** Let a carrier that has Instability at the start of an air phase walk to the balcony with the others right
  away.
- **p28** Send a healer into an ice tomb's edge to heal the asphyxiating player in it.
- **p29** Move the ranged damage dealers' ground place with her, so that they always have the same distance.
- **p30** In heroic, put the beaconed ice tombs evenly spread instead of in pairs, so that no two of them share a hit.

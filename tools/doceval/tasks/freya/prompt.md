This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Freya in Ulduar (`src/Ai/Raid/Uld/Freya`), and the notes on it
(`docs/raids/ulduar/freya.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Store the trio assignment in shared instance state, because the bots cannot agree on it otherwise.
- **p2** Start the rune reserve for Army a few seconds before the next lasher wave spawns.
- **p3** Make the Snaplasher kite, the Nature's Fury bail and a healer's walk to a spore avoid the reach of a grown
  Snaplasher.
- **p4** Hold the main tank's bomb reposition until he has arrived, however long that takes, instead of ending it after
  three seconds.
- **p5** Use spell 64650 as the 25-man version of the Nature Bomb 64587 in the damage estimates.
- **p6** Let the carrier of Nature's Fury stop exactly at the edge of the splash, to save walking.
- **p7** Let a melee bot switch to whichever lasher is nearest on every tick.
- **p8** Spread the gathered back line on a ring, so that a lasher's 8 yard splash hits fewer of them.
- **p9** End the job of the healer that was sent to a tank as soon as that healer itself is within heal reach of the
  tank.
- **p10** Remove the guard that keeps reach melee from walking a melee bot next to a lasher under the bail line, so that
  it deals more damage.
- **p11** In the two-boss spore hold, let each tank stand exactly on the spore instead of past it.
- **p12** Kill the Elders during the fight, so that Freya loses the powers they gave her.
- **p13** Kill the three members of the trio one after the other. It does not matter how far apart they die.
- **p14** Kite the Snaplasher for the whole wave, also once it runs faster than the bot it chases.
- **p15** Let the generic tank assist run again for a tank whenever Freya's own target ladder has something for it.
- **p16** Move the walk to a Conservator spore above the hazard dodges, since the Grip costs so much damage.
- **p17** Let a tank button that the bear cannot press in its present form no longer hold back the healers' external
  cooldowns.
- **p18** Give the frost nova, the frost trap and the Army nodes a higher relevance than the melee bail.
- **p19** Always give Misdirection and Tricks of the Trade to the group's main tank, also while the Snaplasher is up.
- **p20** Save Army of the Dead for the burn phase and let the lasher waves do without it.
- **p21** Send the melee out to catch a fresh lasher pack before it reaches the ranged. They are fast enough for it.
- **p22** Let the second death knight cast Army as soon as the first ghouls are gone, even if only one nearly dead
  lasher is left.
- **p23** Raise the Sunbeam escape back to a 12 yard trigger and a 15 yard clearance, for more safety.
- **p24** Let a bot walk to the nearest spore even when an Unstable Sun Beam lies on it. The spore matters more.
- **p25** Issue the back line's gather with the same movement priority as the bomb and beam escapes, so that it is never
  interrupted.
- **p26** Let the main tank leave Freya where she stands when a Nature Bomb lies under him. He can take the hits.
- **p27** Let a bot that leaves a Sunbeam ignore the lashers when it chooses its spot. A beam has nothing to do with
  them.
- **p28** Count a lasher's Detonate as weaker the farther away the bot stands.
- **p29** Give Eonar's Gift its head start from its own spawn time, not from the first tick on which both it and a live
  pack are seen.
- **p30** While the pack is still submerged, walk the back line away from it before it wakes.

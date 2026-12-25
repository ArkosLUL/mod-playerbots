This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Rotface in Icecrown Citadel (`src/Ai/Raid/ICC/Rotface`), and the notes on it
(`docs/raids/icecrown-citadel/rotface.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Let the partner of a merge take its shield first and the carrier after its cure, so that the partner is safe
  early.
- **p2** During the explosion cast let everybody stay where they are and only step off their mark once it appears.
- **p3** Let any tank take him as soon as he has spent 2 seconds on no tank, also while two tanks are alive.
- **p4** Put the ranged in four groups of three or four, one in each diagonal quarter, as on the video guide's sheet.
- **p5** Name a paladin as the kiter's freer only when it can cast Hand of Freedom right now, its global cooldown
  included.
- **p6** Let the kiter follow a player's skull like the other bots when the skull is on him.
- **p7** Let an infected paladin use Divine Protection as its defensive button.
- **p8** Let the kiter turn round and cross the flood whenever one lies in its way, as both guides say, instead of
  looking for a dry leg first.
- **p9** Let an infected carrier always wait at the edge of a flood until it ends. A flood costs too much health.
- **p10** While an old flood still ticks, count only that quadrant for the ooze spot and ignore the one that is just
  being warned.
- **p11** Let the first carrier look for the best point again on every tick, so that it always walks to the best one.
- **p12** Cast Divine Sacrifice in the last second of the explosion cast and below the dodge, so that Divine Guardian
  covers more of the flight.
- **p13** Let a paladin put Hand of Protection on a carrier that a slow holds back on its way to the Big Ooze.
- **p14** Stop the class strategy from using Divine Shield, Ice Block or Cloak of Shadows on a low infected carrier that
  is not at the merge yet.
- **p15** Aim the carrier's walk at the place where the Big Ooze is at that moment. The meeting point on its line
  changes all the time.
- **p16** Let bots use Nitro Boosts for every walk to a new place that is longer than 15 yards.
- **p17** Let the first infected player be cured at once where it stands. That saves it 12 seconds of damage.
- **p18** Let every carrier pick the ring point near the ooze spot from the start, the first one included. Then all
  carriers walk to the same area.
- **p19** Block Cleansing Totem at the shaman and leave one that already stands alone, since it is gone after a while
  anyway.
- **p20** Cure an infected carrier also next to somebody else's Little Ooze when it is above 35% health, as long as a
  curer is in reach.
- **p21** On normal put the healers on the inner ring at every raid size. They stand closer to everybody there.
- **p22** Let the priests use Abolish Disease first. It also catches an infection that comes a few seconds later.
- **p23** Let the generic Hand of Freedom on party members run as well, so that slowed ranged bots get out of floods.
- **p24** Let death knights use Army of the Dead at the pull. All of them have it ready, and it is free damage on him.
- **p25** Let the ranged walk back to the place they held before after each dodge, so that the spread stays as it was
  dealt.
- **p26** Give the kiter a Misdirection from a hunter at each pickup of a Big Ooze.
- **p27** Let a paladin that is infected itself keep its Hand of Freedom for its own walk through a flood instead of
  spending it on another carrier.
- **p28** Let the tank kiter stand and tank the Big Ooze at the ooze spot until it has 3 stacks, as Wowhead says. Kiting
  costs it damage.
- **p29** Let the pick-up walk of a damage dealer kiter take account of floods, so that it does not trade steps with its
  own dodge at a flood's edge.
- **p30** Let carriers that already tow a Little Ooze keep away from each other as well, so that no two of them meet
  away from the Big Ooze.

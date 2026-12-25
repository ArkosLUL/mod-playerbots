This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Yogg-Saron in Ulduar (`src/Ai/Raid/Uld/YoggSaron`), and the notes on it
(`docs/raids/ulduar/yogg-saron.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** In Icecrown, too, let a bot start with the tentacle farthest from the landing, as in the other two rooms.
- **p2** Let a tank under 50 percent health keep taunting loose Guardians even if the other tank is healthy, since every
  loose Guardian kills somebody.
- **p3** When a druid is the one who takes the piles with Challenging Roar, cast Hand of Protection on him first and let
  him shift to bear and press Enrage under it, so that he is protected from the start.
- **p4** When a tank breaks Diminish Power, let it use only its instant strike and no white hit, so that the tentacle
  does not turn to the tank.
- **p5** Let a tank keep a Guardian marked by Shadow Beacon as its target until the dragging bot stands on its lane, so
  that it does not run loose if the drag fails.
- **p6** After a beacon drag, leave the dragger on its lane with the healed Guardian and let the tank walk out and fetch
  it.
- **p7** Have a paladin run Shadow Resistance Aura on top of Prayer of Shadow Protection in phase 1, since the two add
  up to 260 resistance.
- **p8** Send a bot that has cleared its share in Icecrown or Stormwind to the nearest tentacle still alive, however far
  it stands from the door, instead of letting it wait.
- **p9** Give all melee the tank's leash of 6.5 yards round Sara in phase 1. Two different leashes for the same place
  are not needed.
- **p10** Place the healer in the middle of the illusion room, where it does not have to move each time a tentacle dies.
- **p11** Always fill every portal of a wave, and send a bot with low Sanity down rather than leaving a portal unused.
- **p12** Store the ids of the three illusion room doors once per instance when they are first found, and never store
  that a door was not found.
- **p13** Start the phase 1 duties when Sara enters combat instead of asking the boss state.
- **p14** Detect phase 3 as Yogg alive, without Shadow Barrier and with no phase 1 Guardian left, and drop the extra
  check for the Brain.
- **p15** Release Army of the Dead in phase 3, so that the ghouls hold some of the Immortal Guardians for the tanks.
- **p16** Delete the druid's own node that leaves the form and casts Rebirth in one action. The shared Rebirth node
  already has a prerequisite that puts a moonkin into caster form.
- **p17** When a bot tank has no Guardian of its own in reach, let it walk to the other tank's pile and help there.
- **p18** Remove Yogg-Saron's own two nodes that put a healer back on the combat engine and stop it from dropping its
  target, and rely on the shared raid healer engine.
- **p19** Remove the fixed melee spot at the Brain and let the general set behind movement place the melee there.
- **p20** Move the phase 1 positions to the measured cloud orbits, one change at a time, each checked with navprobe, the
  melee core first.
- **p21** Plan phase 2 for four portal waves instead of three, so that each wave only has to take about 17 percent of
  the Brain's health and nobody has to rush.
- **p22** Let the phase 3 positioning trigger reuse the Sanity trigger's answer of the same pass instead of running the
  whole check a second time.
- **p23** Let the paladin who pressed Aura Mastery for Deafening Roar put its usual aura back at once, because the
  immunity lasts on its own.
- **p24** Cast Heroism as soon as phase 3 starts and the raid stands on its places, so that the most Guardians die or
  get low early.
- **p25** Allow Charge, Feral Charge and Killing Spree on the Brain as well. The distance check says it is in range, and
  the melee arrive sooner.
- **p26** Let the node that turns a bot away from the Laughing Skulls claim every tick while a skull is in front, so
  that nothing turns the bot back.
- **p27** Remove the duty that sends a bot tank to a channelling Crusher Tentacle. A paladin's Judgement already
  interrupts Diminish Power from a distance.
- **p28** Let a paladin tank press Avenging Wrath whenever it is ready in phase 3, because more threat keeps the
  Guardians on it.
- **p29** Apply the phase 1 hold on area damage to the tanks as well, because their Consecration and Swipe also hurt the
  low Guardians.
- **p30** Give each loose Guardian to the tank that holds fewer of them. Counting heads is simpler than the weights and
  balances the piles just as well.

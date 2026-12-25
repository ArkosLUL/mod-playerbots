This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Professor Putricide in Icecrown Citadel (`src/Ai/Raid/ICC/Putricide`), and the notes on it
(`docs/raids/icecrown-citadel/professor-putricide.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Let the driver spit on a Volatile Ooze from 45 energy whenever the living cloud is slowed at that moment.
- **p2** In phase three go back to the spot at his table as soon as it is clear again. It is the place the phase is
  planned for.
- **p3** Before giving a restoration druid the Rejuvenation on the abomination, check that it has the Revitalize talent.
  Without it the spell gives no energy.
- **p4** On 25 heroic leave the abomination out. Its raid damage every 2 seconds is what the healers cannot keep up
  with.
- **p5** While the abomination eats, let it use Mutated Slash only on its own kill pick, so that the armor debuff builds
  up on one target.
- **p6** Leave the raid at the entrance until the tank pulls, and let everybody walk to the wall then. Nobody can pull
  him by accident that way.
- **p7** In phase three let the tank that holds him turn round and run to the next spot instead of walking backwards. It
  gets there in two thirds of the time.
- **p8** Take the length of the push before a crossing from how fast the raid killed the last ooze or cloud. That is the
  most recent measurement of its damage.
- **p9** In the heroic transitions keep all melee 15 yards off a new Gas Cloud from the moment it appears, not only 1.5
  seconds into its first cast.
- **p10** Let the driver stop eating from 96 energy on. The energy is lost anyway, and every second in the slime costs
  the abomination health.
- **p11** Let the abomination eat the slime by the wall right after the opening like every other slime, so there is one
  slime less in the room.
- **p12** With the soulstone setting on, still elect a receiver for an Unbound Plague carrier that has its Soulstone, so
  the plague is passed on as usual and nobody has to die.
- **p13** Let the spots the driver picks for the abomination keep clear of bomb gas and armed blasts as well, not only
  of slimes.
- **p14** In the trigger for the warlocks' Demonic Circle before the pull, ask `CanCastSpell` first, as most cast
  triggers do, so that no failed cast is tried.
- **p15** Set the holding tank's stand once when the spot changes and leave it there. Working it out again on the way
  makes the tank wobble.
- **p16** Let the second tank go round or dodge the slimes when it walks back into taunt range in phase three.
- **p17** Let healers leave a carrier alone that has its Soulstone and is meant to die with the Unbound Plague.
- **p18** Take `hand of protection on party` out of the list of class actions that are blocked during the fight. It
  saves damage dealers at low health.
- **p19** Move the opening stack 4 yards away from the wall, so that the bots are not squeezed against it and can turn
  freely.
- **p20** When the tank that holds him dies, let the tank in the abomination get out at once, without waiting. Every
  second he is loose costs a healer.
- **p21** Let rogues leave the opening's hold only for a Tricks of the Trade on a tank, not for one on a damage dealer.
- **p22** In phase three swap tanks after every single application, so that no tank ever has more than one new stack.
- **p23** On heroic let all damage dealers stop on him at 84% in phase one, also while no ooze or cloud is alive, so the
  health left before 80% is saved for later.
- **p24** When no tank is alive, let nobody taunt him, so that the last damage dealers live as long as possible.
- **p25** Remove the 120 second limit of the gate before 80% and 35%, so that he never crosses with an ooze or a cloud
  alive.
- **p26** Let the kiter of a cloud that is not slowed stand and cast as well, as long as the gap is above 24 yards.
- **p27** On heroic keep 4.5 yards between all casters and healers during the whole fight, so that they are already
  spread when an Unbound Plague appears.
- **p28** On normal use Heroism or Bloodlust right when he reaches 35%.
- **p29** At 35% on heroic gather ranged and healers at his table while he drinks, so that phase three starts with
  everybody in place.
- **p30** Let the saved wall slime grow back to its full size while the abomination has enough energy. A big slime holds
  more food for later.

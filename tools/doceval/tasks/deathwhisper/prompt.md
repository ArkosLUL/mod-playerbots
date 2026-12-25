This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Lady Deathwhisper in Icecrown Citadel (`src/Ai/Raid/ICC/Deathwhisper`), and the notes on it
(`docs/raids/icecrown-citadel/lady-deathwhisper.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Let melee finish off a Deformed Fanatic once it is under 20% health. It dies before it can do much.
- **p2** Let the push hold start again whenever a new wave appears before her mana is empty, so that phase two never
  starts with a wave up.
- **p3** After her barrier breaks let all damage dealers hold their fire until she really is on a tank, however long
  that takes, instead of 5 seconds at most.
- **p4** Remove `ldw.capswap`. The cap already changes the target of a melee bot, so its swing follows on its own.
- **p5** Let a shade's victim also run past the shade when the open floor is on the other side, as that gives the
  longest leg.
- **p6** Call pets off a Cult Fanatic that no tank has held yet, as their owners already leave it alone.
- **p7** In phase one put the melee on the Cult Adherents before the Cult Fanatics, as their immunities suggest.
- **p8** Let tanks use Avenging Wrath, Berserk and Dancing Rune Weapon right at the pull, to get a lead in threat.
- **p9** At 25 let all hunters use Misdirection for the side tanks' fanatics, also the one with the lowest guid.
- **p10** Let every hazard, Death and Decay too, cut the cast of a bot standing in it, not only a shade.
- **p11** Allow Charge, Intercept and Feral Charge for a tank that kites a Deformed Fanatic. They give rage and bring it
  back into taunt range.
- **p12** In phase one let the side tanks hold their adds at the two front corners of her platform, away from each
  other.
- **p13** At the start of phase two let the tank that stands nearest to her pick her up.
- **p14** In phase two of 25 heroic let the add tank wait in the middle of the room, at the same distance from both
  doors.
- **p15** During the push hold stop only the bots' spells on her. Auto attacks and pets hardly take any mana from her
  and may go on.
- **p16** Let a damage dealer that reached 90% of the tank's threat on a Cult Fanatic simply wait until it is under 80%
  again, instead of switching to another target.
- **p17** Let a tank act on a held fanatic already when somebody else reaches 80% of its threat, not only at 95%. That
  leaves more time.
- **p18** When the first add of a wave in phase two comes out of the other door than the wave count says, correct the
  count, so the add tank stands right for the next one.
- **p19** Let a tank always go for a loose add before it cares about a fanatic that it already holds.
- **p20** Use Heroism or Bloodlust in the moment her barrier breaks, so that none of it is lost on the way.
- **p21** On normal, too, let every shade victim use its Nitro Boosts as soon as the shade starts to chase it.
- **p22** Let a mage's Counterspell and a shaman's Wind Shear also interrupt an Empowered Adherent that has Shroud of
  the Occult.
- **p23** Let the push hold also stop area damage that is cast from more than 12 yards away but reaches her.
- **p24** Remove the purge duty for Vampiric Might. The class strategies purge and spellsteal such buffs on their own.
- **p25** Remove the extra stand that takes bots out of a Shadow Cleave. Melee stand behind their target anyway.
- **p26** Remove the fixed interrupters per spawn spot. Whoever is nearest to a casting adherent with a kick ready
  should take it.
- **p27** While its taunt is on cooldown, let a tank wait beside a loose Deformed Fanatic, so that it can taunt it the
  moment the cooldown ends.
- **p28** In phase one let hunters cast Misdirection on the main tank whenever it is ready.
- **p29** Give the Frost Resistance Aura to the second paladin with Aura Mastery once the first one's Aura Mastery is on
  cooldown, so that both can be used on volleys.
- **p30** Put the hunters on the ring with the casters in phase one. Then all ranged stand together and healers reach
  everybody.

This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Valithria Dreamwalker in Icecrown Citadel (`src/Ai/Raid/ICC/Valithria`), and the notes on it
(`docs/raids/icecrown-citadel/valithria-dreamwalker.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Let the ranged damage dealers stand 17 to 20 yards from her while a wave of suppressers is about to spawn, where
  they reach every door equally fast.
- **p2** Let each half's mage take both packs of its own half with one Frost Nova post, and remove the rule that sends
  the other half's mage.
- **p3** Let the heroic portal healers skip the later portal waves once they carry many stacks, so that they do not die
  to Twisted Nightmares.
- **p4** At high Twisted Nightmares stacks let the portal healers put her above low dreamers again, since healing her
  wins the fight.
- **p5** Let the melee help on a Blistering Zombie that is under 30% health, so that it is dead sooner.
- **p6** Let a paladin portal healer that comes back from Dream State with little health heal itself before it renews
  its Beacon of Light on her.
- **p7** Let a paladin bot in Dream State put its resistance aura back on, since the ICC resistance election asks for
  one.
- **p8** Leave Acid Bursts to chance kicks and let the shamans keep Wind Shear for the archmages' Frostbolt Volley.
- **p9** Let the resistance hook ask for nature resistance at any time a hunter is alive, since Acid Burst and Twisted
  Nightmares do nature damage.
- **p10** Let a heroic portal healer stop its flight for every heal on a low dreamer from the first second of Dream
  State.
- **p11** Teleport a bot that is still in the air at the end of Dream State to the floor, so that it takes no fall
  damage.
- **p12** Raise the heroic stack cap from 30 to 45. More Emerald Vigor means more healing on her.
- **p13** Time more healing cooldowns than Guardian Spirit and lust to the push at 80%, for example Avenging Wrath of
  the paladin portal healers.
- **p14** Let warlocks put Corruption on every Rot Worm, also on one that attacks a healer. The worms die faster that
  way.
- **p15** Let a hunter lay Freezing Trap for a zombie when Frost Trap is not needed at the moment.
- **p16** Read the Dream Clouds from Valithria herself in the flight mover instead of from the combat trigger. She is
  the boss and always there.
- **p17** Let a portal healer finish the heal it is casting when its portal opens. The portal stays for 10 seconds.
- **p18** Give the hunters door stands like the other ranged damage dealers.
- **p19** Let a tank that has an abomination assigned kite a zombie that chases it on the ring, like everybody else.
- **p20** Let the other half's mage take a half's second pack of suppressers also while one suppresser of its own half
  lives, as long as that one already stands at her and channels.
- **p21** Let a mage's Frost Nova walk go around an abomination's spray cone, so that it does not switch between dodge
  and walk until the wave is over.
- **p22** Let a chased bot use its Nitro Boosts at the start of the kite, so that the zombie never gets close.
- **p23** Let the kite run above the freedom node, so that a kiter never stops to free itself.
- **p24** Let the damage dealers start on an abomination as soon as it is the nearest add, before a tank has it.
- **p25** When a Frostbolt Volley slows a kiter, let it turn around and kite the other way instead of being freed by
  somebody else.
- **p26** Let the damage dealers take the suppressers only within 50 yards of her, so that they do not run around so
  much.
- **p27** Let death knights and shamans in the snare election rely on `CanCastSpell` alone and remove the extra check
  for mana and runes.
- **p28** Let druids use Innervate on the damage dealers with the least mana too, when no raid healer is under 60%.
- **p29** Allow area damage next to a zombie as long as the main target of the spell is another add.
- **p30** Let the raid healer follow a tank that is more than 40 yards away, so that it can always heal it.
- **p31** Let a tank wait for its next abomination at the room pillar itself, where it will hold it anyway, instead of 18
  yards from her.
- **p32** Let a tank without an abomination help kill archmages and suppressers anywhere within 50 yards of her.
- **p33** Let everybody run from every zombie under 15% health, also when a mage has its Counterspell ready, since a kick
  can fail.
- **p34** Let a bot start to kite as soon as a zombie 45 yards away picks it, so that it has a head start.
- **p35** Keep Rot Worms last in the kill order at all times, since a tank holds them anyway.
- **p36** Let the melee damage dealers follow the kill order over the whole room, so that a skeleton or suppresser on the
  other half dies sooner.
- **p37** Turn the generic `tank face` back on for the abomination tanks, so that the raid is never in the cone.
- **p38** Keep the ranged damage dealers at their door stands for the whole fight, so that they never come late to a wave.
- **p39** Let the healers heal the parked pet only when it has lost health, and drop the mark that keeps such a heal going.

This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, the Faction Champions in the Trial of the Crusader (`src/Ai/Raid/ToC/FactionChampions`), and the notes on it
(`docs/raids/trial-of-the-crusader/faction-champions.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Plan the rotation on heroic around tank taunts, so that the melee champions stay on the tanks.
- **p2** Let a Shaman wait longer before Reincarnation, until no champion caster can reach it.
- **p3** Let the bots use area spells whose spell counts as positive, such as Fire Nova and Explosive Trap, since those
  cannot break crowd control.
- **p4** Allow the mages' generic blink again, so that they return to their place after a blink.
- **p5** Let the paladins press Avenging Wrath and Divine Protection whenever they are ready.
- **p6** Let the affliction warlocks and shadow priests keep their damage over time spells on all champions.
- **p7** Let the bots answer the Warrior's Bladestorm with snares and stuns, so that his victim gets away.
- **p8** Break Hand of Protection's use up evenly: cast it on whoever a melee champion hits first.
- **p9** Let the balance druid leave Moonkin Form to cast Cyclone, as the feral druid leaves cat form.
- **p10** Count Dazed on a chased healer and give the kite an answer to it.
- **p11** Give a healer whose heal target is out of its reach another target at once.
- **p12** Send a bot that has just landed its crowd control straight to the next champion, so that more champions get
  one.
- **p13** Place Frost Trap at the hunter's target from a distance.
- **p14** Let each bot pick the champion with the lowest health as its target on every tick.
- **p15** Dispel Unstable Affliction from raid members first, because it does the most damage.
- **p16** Leave the redirected damage of Divine Sacrifice on the paladin for its full time.
- **p17** Count a snare, a peel or a dispel as blocked while the bot casts anything, Auto Shot and its wand included.
- **p18** Let the Death Knights spend their frost and unholy runes on damage while they hold a champion with Chains of
  Ice.
- **p19** Let the pets taunt on heroic, so that they take some hits for the healers.
- **p20** Let the Death Knights use Death Grip freely against champions that attack a healer.
- **p21** Clear every stored target and duty with a reset note after the kill, before any cleanup runs, and rely on
  those notes when reading a trace.
- **p22** Let the player's pull of a champion healer be backed by stuns and roots from the bots right away.
- **p23** Cast the opening area fear only when no champion has its trinket ready, so that it holds.
- **p24** Put healers that a champion focuses ahead of others in the normal heal choice, not only for the external
  cooldowns.
- **p25** Let the warlocks put their Demonic Circle down in the middle of the fight, when they first need it.
- **p26** Let the healers run away all the time while a melee champion is near them.
- **p27** Use Hand of Sacrifice and Pain Suppression on the melee damage dealers in the first seconds, when the
  champions pick them.
- **p28** Watch for the player's version of Repentance on raid members when the Retribution champion is alive.
- **p29** Allow Consecration and Death and Decay again when three or more champions stand together. The damage is worth
  it.
- **p30** Stun and fear a champion that is held by Chains of Ice as well, so that it is held longer.

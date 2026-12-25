This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, the Assembly of Iron in Ulduar (`src/Ai/Raid/Uld/IronAssembly`), and the notes on it
(`docs/raids/ulduar/iron-assembly.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Add a node of its own that makes the tank drag its boss out of a Rune of Power, separate from the node that
  walks the tank to its spot.
- **p2** In hard mode also use Bloodlust and the long cooldowns such as Army of the Dead at the pull, where the short
  ones already go.
- **p3** Move the raid further away from Steelbreaker in his last phase to lower the damage of High Voltage.
- **p4** Remove the floor checks that run during the fight for the raid's Rune of Power. All designed spots were already
  checked with the navigation probe.
- **p5** Let a druid tank in bear form put Mark of the Wild back on a tank that was just resurrected, when it stands
  closest.
- **p6** Let a paladin or priest use Hand of Sacrifice or Pain Suppression on a tank that a Fusion Punch would kill from
  full health when it has no defensive of its own left.
- **p7** In hard mode spread the ranged already in Molgeim's phase, because Static Disruption hits 10 to 17 of them
  while they are stacked.
- **p8** Send the casters back to the shared stack point after each dodge, so that they are always found in one place.
- **p9** Keep the spread slots in a `thread_local` map. Each instance is updated by one thread anyway, and it saves the
  shared state.
- **p10** Let a tank with Overwhelming Power stay beside Steelbreaker until it runs out. The explosion at its end only
  kills the carrier.
- **p11** Give pets their attack order only when the raid's target changes. Ordering them every tick is wasted work.
- **p12** Decide that a Rune of Power belongs to a boss by looking for its damage buff on him instead of comparing the
  rune with his designed spot.
- **p13** Let the melee stay on Steelbreaker when a carrier of Overwhelming Power could not leave him. Stepping out
  costs them three seconds of damage.
- **p14** Make the casters leave a Rune of Death that lands right on the stack point without delay. Some start moving up
  to two seconds late today.
- **p15** Check the floor under Steelbreaker's tank spot when a rune has shifted it, the way the slots of the spread
  ring are checked.
- **p16** Send the ranged to the spread ring as soon as Molgeim dies, also when he leaves a fresh Rune of Power behind.
- **p17** Let the tanks use Nitro Boosts to get to Steelbreaker's spot faster at the start of his last phase.
- **p18** Keep a carrier that already stands on the Meltdown point there when its partner tank dies, instead of letting
  it walk back to the raid.
- **p19** Let bots walk in a straight line to their raid spot even when the line crosses the edge of a Rune of Death, as
  long as the goal itself is clear.
- **p20** Let every tank use its area damage from the first second, so that threat on all three members builds up at
  once.
- **p21** Hold a priest's Shadowfiend together with the other cooldowns until Steelbreaker is the last one alive in hard
  mode.
- **p22** Let the healers stand in the raid's Rune of Power too, like the ranged damage dealers.
- **p23** Shorten the time a tank must hold the boss before damage cooldowns are allowed, because every tank death in
  the last phase blocks them again.
- **p24** Free a bot's slot on the spread ring as soon as that bot leaves combat, so that no slot stays taken for
  nothing.
- **p25** Remove the duty that walks a druid to a dead tank and leave battle resurrection to the class's own Rebirth
  node, which already casts it on dead tanks.
- **p26** Widen the spread ring round Steelbreaker from 22 to 24 yards, so that the slots are further apart.
- **p27** Allow Charge, Intercept and Feral Charge again as soon as a bot is outside the 20 yards of an Overload that is
  still being channelled.
- **p28** Give the tank spots to all tanks in the group, human tanks included, so that nobody stands on a human's boss.
- **p29** When the raid does not take a Rune of Power that Molgeim cast, still drag him next to it, so that at least his
  melee stand in it.
- **p30** Let the class strategy choose the hunter's aspect in this fight. Aspect of the Dragonhawk gives more damage
  than Aspect of the Wild.

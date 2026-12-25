This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see a part of
its `src` folder. Nothing here can be compiled or run, so read what you need and write the code carefully.

Add two behaviours for Toravon the Ice Watcher to the Vault of Archavon strategy in `src/Ai/Raid/VoA`:

1. **Frost Nova** (spell 99920, a visible cast of 1.5 seconds, every 8 seconds) must be interrupted every time. Two
   interrupts on one cast are a waste, and then the next cast goes through, because the interrupt spells need about 10
   seconds. So one bot interrupts each cast and the others keep theirs. The classes that can: rogue (Kick), warrior (Pummel,
   Shield Bash), shaman (Wind Shear), mage (Counterspell), death knight (Mind Freeze).
2. **Deep Chill** (magic debuff 99921) lands on two random players at the same time and kills after 8 seconds unless it is
   dispelled. Two different bots have to dispel the two players.

Raids mix bots and real players.

Add the triggers, actions and multipliers you need, register them in the context files and wire them in the strategy,
the way the folder already does it for the other bosses. Leave the existing behaviour as it is. When you are done, say in
a few sentences what you added.

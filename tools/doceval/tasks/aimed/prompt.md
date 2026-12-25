This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see a part of
its folder. Nothing here can be compiled or run, so read what you need and write the code carefully.

Add two behaviours for Archavon the Stone Watcher to the Vault of Archavon strategy in `src/Ai/Raid/VoA`:

1. **Stone Lance** (spell 99930, a visible cast of 3 seconds, every 20 seconds). Archavon casts it at a random raid
   member, not at the player he attacks. When the cast ends, everyone within 12 yards of that raid member dies, but the
   raid member itself only takes a third of its health. So the raid member he casts at stands still, and every other
   bot within 12 yards of it gets out before the cast ends.
2. **Healthstones.** Under 35% of Archavon's health, a damage dealer that falls below 45% of its own health uses its
   Healthstone. It does not break or delay a spell it is casting for that.

Add the triggers, actions and multipliers you need, register them in the context files and wire them in the strategy,
the way the folder already does it for the other bosses. Leave the existing behaviour as it is. When you are done, say in
a few sentences what you added.

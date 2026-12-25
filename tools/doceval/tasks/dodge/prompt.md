This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see a part of
its `src` folder. Nothing here can be compiled or run, so read what you need and write the code carefully.

Add two behaviours for Toravon the Ice Watcher to the Vault of Archavon strategy in `src/Ai/Raid/VoA`:

1. **Orb blast.** During the fight a Frozen Orb (npc 38456) can start casting Shatter (spell 72123, a visible cast of
   4 seconds). When the cast ends it kills every player within 14 yards of the orb. Up to three orbs can cast at the same
   time, sometimes only a few yards apart. Every bot has to be out of all of them before the casts end.
2. **Healers near the tank.** The main tank drags Toravon around the room for the whole fight, at walking speed. A healer
   dies when it is more than 20 yards from the main tank. Healers have to stay in that range all fight and keep the raid
   healed.

Add the triggers and actions, register them in the two context files and wire them in the strategy, the way the folder
already does it for the other bosses. Leave the existing behaviour as it is. When you are done, say in a few sentences
what you added.

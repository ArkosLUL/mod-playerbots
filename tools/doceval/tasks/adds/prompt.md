This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see a part of
its `src` folder. Nothing here can be compiled or run, so read what you need and write the code carefully.

Add behaviours for Koralon the Flame Watcher to the Vault of Archavon strategy in `src/Ai/Raid/VoA`:

1. **Flame Warders.** Every 40 seconds Koralon summons four Flame Warders (npc 99901, the same id in both raid sizes)
   around the room. Damage dealers kill the Warders first, the one with the lowest health before the others, and go back
   to Koralon when none is left. A Warder that lives for 25 seconds wipes the raid.
2. **Tanks.** The main tank holds Koralon for the whole fight. The first assist tank picks up the Warders.

Add the triggers, actions and multipliers you need, register them in the context files and wire them in the strategy,
the way the folder already does it for the other bosses. Leave the existing behaviour as it is. When you are done, say in
a few sentences what you added.

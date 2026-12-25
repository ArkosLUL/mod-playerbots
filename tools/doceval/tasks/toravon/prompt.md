This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see a part of
its folder. Nothing here can be compiled or run, so read what you need and write the code carefully.

Add two behaviours for Toravon the Ice Watcher to the Vault of Archavon strategy in `src/Ai/Raid/VoA`:

1. **Frostbite.** Toravon's hits stack Frostbite (aura 99905, the same id in both raid sizes) on the main tank. At 4
   stacks or more, one bot at a time protects him with Pain Suppression, Guardian Spirit or Hand of Sacrifice. Two of
   them at once are a waste, and a tank with nobody's help at 6 stacks dies.
2. **Orb call.** Each time Toravon summons Frozen Orbs, one bot tells the raid in raid chat that the ranged kill the orbs
   now, once for each wave. A server owner can switch this call off in the settings file. It is on by default.

Add the triggers, actions and multipliers you need, register them in the context files and wire them in the strategy,
the way the folder already does it for the other bosses. Leave the existing behaviour as it is. When you are done, say in
a few sentences what you added.

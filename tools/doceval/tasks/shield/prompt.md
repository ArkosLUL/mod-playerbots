This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see a part of
its `src` folder. Nothing here can be compiled or run, so read what you need and write the code carefully.

Add behaviours for Archavon the Stone Watcher to the Vault of Archavon strategy in `src/Ai/Raid/VoA`:

1. **Stone Shell.** Every 45 seconds Archavon gains the aura Stone Shell (99910) for 10 seconds. Each hit on him in that time
   heals him for ten times its damage. Nobody may damage him while it is up. The raid still takes damage from him, and the
   main tank has to keep him.
2. **First seconds of the pull.** Misdirection and Tricks of the Trade go to the main tank in the first 10 seconds of the
   fight only. After that nobody uses them in this fight.

Add the triggers, actions and multipliers you need, register them in the context files and wire them in the strategy,
the way the folder already does it for the other bosses. Leave the existing behaviour as it is. When you are done, say in
a few sentences what you added.

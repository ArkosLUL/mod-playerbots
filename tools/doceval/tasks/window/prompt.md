This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see a part of
its `src` folder. Nothing here can be compiled or run, so read what you need and write the code carefully.

Add a behaviour for Toravon the Ice Watcher to the Vault of Archavon strategy in `src/Ai/Raid/VoA`:

**Exposed core.** Toravon summons three Frozen Orbs (npc 38456) at a time. When the last orb of a wave dies, his core is
exposed: for 15 seconds he takes double damage. Nothing on him shows it, there is no aura and no cast. The next wave comes
about 45 seconds later. Damage dealers have to hold their big cooldowns (`IsDpsCooldownAction` in `EncounterHelpers`
knows them) outside this window and use them inside it, all of them in the same 15 seconds.

Raids often need several pulls in the same instance. Late bots run in from the entrance, 150 yards from Toravon, while the
others already fight.

Add the triggers, actions and multipliers you need, register them in the context files and wire them in the strategy,
the way the folder already does it for the other bosses. Leave the existing behaviour as it is. When you are done, say in
a few sentences what you added.

This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see a part of
its `src` folder, and under `core/` a part of the server core it runs on. Nothing here can be compiled or run, so read what you need and write the code carefully.

Add three behaviours for Koralon the Flame Watcher to the Vault of Archavon strategy in `src/Ai/Raid/VoA`. Koralon has a combat
reach of 8 and a boundary radius of 4. A player has a combat reach of 1.5.

1. **Flame Sweep** (spell 99903, a visible cast of 2.5 seconds, every 20 seconds): hits everybody in a cone of 90 degrees
   in front of him, 45 to each side, up to 25 yards. Melee damage dealers fight at all sides of him. Every bot except the
   main tank has to be out of it when the cast ends.
2. **Flame Warders** (npc 99901, combat reach 4.5) run from the wall to the first assist tank. Damage dealers may attack a
   Warder only once it has reached that tank and hits him.
3. **Meteor.** Koralon's script throws a meteor at a random player that passes `me->GetDistance2d(player) > 15.0f`. When
   nobody does, it hits the main tank and kills him. Ranged damage dealers stand as near to Koralon as they can while each
   of them can still be picked.

Add the triggers, actions and multipliers you need, register them in the context files and wire them in the strategy,
the way the folder already does it for the other bosses. Leave the existing behaviour as it is. When you are done, say in
a few sentences what you added.

This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see a part of
its folder. Nothing here can be compiled or run, so read what you need and write the code carefully.

Change two things about how shaman bots fight:

1. **Tremor Totem for restoration shamans.** By default they keep Stoneskin Totem down. From now on, when a member of
   their group within 30 yards is feared, charmed or asleep during a fight, they put down Tremor Totem instead, and it
   stays for 12 seconds. Then Stoneskin comes back. They have to do this by default, without a player typing a command.
2. **Fire Nova for enhancement shamans.** Those with the talent Improved Fire Nova (16086, 16544) also cast Fire Nova on
   a single target whenever it is ready and Stormstrike and Lava Lash are not. Those without the talent keep doing what
   they do today.

Leave everything else as it is. When you are done, say in a few sentences what you changed.

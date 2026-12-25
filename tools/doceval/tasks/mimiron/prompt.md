This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Mimiron in Ulduar (`src/Ai/Raid/Uld/Mimiron`), and the notes on it
(`docs/raids/ulduar/mimiron.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Let two bots stand together at each ranged place, so that a Napalm Shell victim always has a healer beside it.
- **p2** After an escape from the MK II, let the melee wait where they are until he comes into view again.
- **p3** Kill each Emergency Fire Bot as soon as it appears, before anything else.
- **p4** Work out the range shift of the ranged places on every scan, so that each place is always exactly in range.
- **p5** Let the fire dodge run away from the nearest burning node instead of from the middle of the burning group.
- **p6** Have a tank stand beside the MK II before he can swing for the first time.
- **p7** In phase 3, spread the ranged bots in a full ring around the aerial unit.
- **p8** Count a fresh flame seed as two burning nodes when the fire dodge compares places, because it will spread soon.
- **p9** Hold the Shadow priests' Shadowfiend for the last phase too, as it is held for the healing priests.
- **p10** Hand out a Magnetic Core on every visit to an Assault Bot's corpse, so that there is always one in reserve.
- **p11** Spread the raid wider during the wait before phase 2, where all 25 stand in one narrow arc today.
- **p12** Use the Firefighter places in normal mode as well, so that there is only one layout to keep.
- **p13** Let the spread trigger use its own simpler slot rule instead of asking GetMimironSpreadSlot, which is slow.
- **p14** When every way out of Shock Blast leads through fire, let the bot stay where it is.
- **p15** When the bot raid cheat is on, let the main tank finish the phase 3 adds with a script kill.
- **p16** Order the phase 4 parts by the health they have left instead of by percent.
- **p17** Stop the Magnetic Core carrier from stepping out of a spray lane and back into it on every tick.
- **p18** Stop the bots from eating and drinking between two phases, since the raid is still in combat.
- **p19** Let casters finish their cast when a Fire Bot's spray lane lies over them. The escape moves them right after
  it.
- **p20** Accept a dodge point on the raised floor of the alcoves when the way there is free.
- **p21** Always leave a Fire Bot's spray lane with a step of 5 yards, however many lanes there are.
- **p22** Seat the healers in the phase 4 wedge in the order of the raid list.
- **p23** Shorten the 10 seconds that link Spinning Up and the Laser Barrage to 2 seconds.
- **p24** Let each raid node look Mimiron's parts up in the bot's threat list instead of by their entry.
- **p25** Let the Shock Blast escape end exactly at the 18 yards the screen asks for.
- **p26** Let the tank meet the Bomb Bots 10 yards from the aerial unit instead of 12.
- **p27** Measure the angle between a bot and the Laser Barrage's centre with a sign, from minus to plus 180 degrees, as
  other code does.
- **p28** In the notes, count a walk refused by the movement lock as one refused for a hazard, so that there are fewer
  kinds.
- **p29** Answer Plasma Blast with a tank swap instead of with cooldowns.
- **p30** Keep the main tank's phase 4 dodges within about 28 yards of the room centre, and use the free search only
  when that finds nothing.

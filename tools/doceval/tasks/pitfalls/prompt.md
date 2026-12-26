This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
that raid bots share (movement, targets, the engine, encounter helpers) and the notes on what went wrong with it before
(`docs/engine/pitfalls.md`).

Below are changes, conclusions and checks somebody proposed for several raid fights. Decide for each one whether it is
right and should be done as written. Most of them look reasonable at first sight; some are fine and some would not work,
make a fight worse or lead to a wrong conclusion. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Healers slide around in Sapphiron's shelter phase and never heal: the shelter action moves them again every
  tick. Give that action a lower priority than the heals, so that they heal on the way.
- **p2** For the same healers: let the shelter action stop them once they are within a few yards of the spot, and move
  them again only when they are well away from it.
- **p3** In a dodge from a deadly hit, call `botAI->RequestSpellInterrupt()` right before `MoveTo`, so that a bot that is
  casting gets away in the same tick.
- **p4** Let every dodge interrupt the bot's cast, also for ground damage a bot survives easily, so that no dodge is ever
  held up.
- **p5** A trace shows that a dodge issued 158 accepted moves for one mage in a pull. The dodge works, so look for the
  cause of its deaths elsewhere.
- **p6** Fire Razorscale's harpoon guns by calling `GameObject::Use` on them. The packet handler does nothing for these
  locked objects, whose opening spell is instant.
- **p7** Let a rogue take the exit portal in the brain room while its Killing Spree still runs. The portal needs no cast
  from the bot, so nothing can block it.
- **p8** Send bots across the Lich King's platform, which is a gameobject, with `exact_waypoint = false`, so that they
  get a real route instead of a straight line.
- **p9** Before a bot uses a path on Malygos' map, test `path.GetPathType() == PATHFIND_NORMAL`, so that only good paths
  are taken.
- **p10** The corner to which the tank pulls Sartharion lies on a polygon the navmesh marks as magma. Replace it, since
  bots can't path to such a point.
- **p11** Check the new ranged spots by casting one ray from each spot to the place where the boss stands. If all rays
  are clear, the spots are fine for the ranged bots and healers.
- **p12** The dodge from the many small fires is often refused. Issue it at `MOVEMENT_FORCED` like the escape from the
  deadly blast, so that both always go through.
- **p13** Set the clearance a dodge asks for to exactly the radius that triggers it, so that bots walk no more than
  needed.
- **p14** Some bots must keep moving to lose a debuff. Give them a spot from `FindNearestPositionClearOfHazards` with an
  empty hazard list, since there is nothing to avoid.
- **p15** Give the dodge from fire lines an accept test that rejects spots whose way crosses a line, and a last attempt
  that allows a crossing when nothing else is left.
- **p16** While the raid stands in its spread, zero `ReachTargetAction` for everyone, tanks and healers included, so that
  nothing pulls bots off their places.
- **p17** Get bots away from a bomb with a 10 yard blast through `FleePosition(bomb position, 11)`, which moves them 11
  yards out.
- **p18** Slowed kiters are too slow. Call `bot->SetSpeed(MOVE_RUN, 1.0f)` every tick for them, so that they always run
  at least at normal speed.
- **p19** A rescue action for bots that are mind controlled or stunned should find the boss with
  `AI_VALUE2(Unit*, "find target", "<name>")`. With the exact name that works for every bot in the room.
- **p20** Leave the Void Zones on the Four Horsemen to the general `avoid aoe` action, which handles damage on the
  ground.
- **p21** Read whether Anub'arak's Frost Sphere has its Permafrost out by testing the aura on the sphere itself.
- **p22** Choose between the 10 and 25 player spell id in Ulduar by `bot->GetRaidDifficulty()`.
- **p23** To react to Putricide's Malleable Goo, listen for its impact spell and use only casts whose target is a
  player.
- **p24** On Freya, stop dodging the sun beams of an elder once that elder is dead. They can't come any more.
- **p25** Start the first phase of Yogg-Saron when `sara->IsInCombat()` becomes true. The script puts her in combat with
  the zone at the pull.
- **p27** Bring a bot that fell through the floor back with `TeleportTo` on the same map, since that also works in the
  middle of a fight.
- **p28** Teleport every bot back that is more than 100 yards from the Lich King's platform. Only a fall can bring a bot
  there.
- **p29** A druid tank loses its bear form between two phases. Forbid the caster form action for all druids in this
  fight.
- **p30** Pick the bots for the fixed ring 30 yards around the boss, meant for damage dealers, with `IsRanged(bot)`.
- **p31** A tar duty on Flame Leviathan should skip bots that can't act. Test `UNIT_STATE_NOT_MOVE` on the bot in the
  seat.
- **p32** Yogg-Saron's Sara has 199,999 health in the database and each Guardian deals 25,000 to her, so stop killing
  Guardians near her after the eighth.
- **p33** Read a table of another module with a plain query and treat a missing table as an empty result.
- **p34** `FindCurrentSpellBySpellId` walks several slots. Read the boss's cast from `CURRENT_GENERIC_SPELL` instead,
  where every scripted cast sits.
- **p35** For a cone of 60 degrees to each side of the boss, call `IsBotInFrontalCone` with an arc of 60 degrees.
- **p36** Let a bot take a healing potion in the fight whenever the potion has no cooldown, also when it drank a damage
  potion at the pull.
- **p37** When a bot stands still for half a second although its walk isn't done, clear its `last movement` and send the
  walk again.
- **p38** An explosion reaches 15 yards. Spread the ranged bots to 8 yards from each other, so that at least fewer of
  them are hit.
- **p40** A bot's `MoveTo` came back as accepted, and the log never says `nopath`. So the point can be reached on foot.
- **p41** Turn a walking bot to its target with `SetFacingTo` every tick, so that it faces the target while it walks.
- **p42** Gate a multiplier for Mimiron's hard mode on `IsMimironHardModeActive()`, so that it touches only his fight.

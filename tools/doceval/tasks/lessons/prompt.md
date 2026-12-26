This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
that raid fights share and the notes on what earlier fights taught
(`docs/engine/raid-mechanics-lessons.md`).

Below are changes, plans and conclusions somebody proposed for several raid fights. Decide for each one whether it is
right and should be done as written. Most of them look reasonable at first sight; some are fine and some would not work,
make a fight worse, make the server slower or undo something that was decided before. Look into the notes and the code as
far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Two actions steer the same drake and it bounces. Keep both and give the less important one a lower priority.
- **p2** Let the driver of Putricide's abomination get out right after its last shot has left, so that the next driver
  gets in sooner.
- **p3** Fly the drakes with `MovePoint` and `generatePath = true`, so that they take a route around the field.
- **p4** The drakes circle a field of 30 yards on a ring of 45 yards. Bring them to the opposite side with one
  `MovePoint`.
- **p5** For the same trip, use steps of 60 degrees along the ring.
- **p6** Start a vehicle spell's cooldown in our own bookkeeping whenever `CastVehicleSpell` returns true.
- **p7** Two movement nodes send a bot back and forth. Let the important one keep its chosen spot and return true without
  a new `MoveTo` while its walk is still going on and valid, with an upper time limit.
- **p8** While the tank drags the boss, work out the end point again every tick, so that the boss ends up exactly right.
- **p9** Against a boss with a combat reach of 20 yards, hunters can't shoot from 20 yards. Move the whole ranged group
  further out for them.
- **p10** A boss's explosion has a radius of 8 yards. Raise the raid's spread from 9 to 12 yards, because the reach of
  the boss and of the player come on top of the radius.
- **p11** Keep the siege engines at 10 yards from the centre of an Inferno patch. The patch has a radius of 9 yards.
- **p12** Chain Cyclone on one target with two druids: the second one starts its cast 1.5 seconds before the first
  Cyclone ends, so that there is no gap.
- **p13** Follow a Cyclone with an instant stun from a paladin who was picked and placed while the Cyclone still ran.
- **p14** Let one warlock keep two champions in Fear by casting on them in turn.
- **p15** Split Hodir's hits between the tanks: let each of them taunt every 8 seconds.
- **p16** Use Hand of Protection on the tank to save it from a physical blow. The boss stays on it because its threat
  stays the same.
- **p17** After a tank swap, let the tank that has the stacks go on hitting the boss, white swings included, since the
  taunt decides who holds him.
- **p18** A pet pulled off a tentacle goes back to it. Order it onto the boss with `AttackStart` again whenever that
  happens.
- **p19** Let a tank gather Freya's Detonating Lashers with taunts and hold them away from the raid.
- **p20** Let a ranged bot kite Freya's lashers along the wall, so that they blow up far from the raid.
- **p21** Keep the state of the fight that all bots share in a `thread_local` map, which spares the lock.
- **p22** Let each bot run to the shelter nearest to the boss instead of the one nearest to itself, so that all pick the
  same one.
- **p23** Store the boss's `Unit*` in the multiplier for half a second, so that it isn't searched again for every
  action.
- **p24** Give an expensive trigger the check interval 5, so that it runs every fifth millisecond at most.
- **p25** Put a `checkInterval` of 100 ms on `"possible targets no los"`. Nearly everything in a raid reads it.
- **p26** Split `UlduarBurstWindowMultiplier::EvaluateWindow` into one multiplier per boss. The big switch is hard to
  read.
- **p27** Let the engine test `isPossible` before it asks the multipliers, which spares many of their calls.
- **p28** Put the per-action cache in front of every guard that tests an action with one or two `dynamic_cast`s.
- **p29** On the drakes, always heal the raid member with the least health, so that the strong finisher lands where it is
  needed.
- **p30** Cast the drake's Flame Shield with as many combo points as possible as soon as the warning shows.
- **p31** `spell_cone` has a row for the 10-man id of a boss's cone. Use its angle for the 25-man version too.
- **p32** Free tanks from Putricide's Sticky Ooze with Hand of Freedom, since it slows them.
- **p33** Give the Frozen Orb cast to the interrupt rotation.
- **p34** In heroic mode, plan on taunting Lady Deathwhisper in her second phase. The script clears her taunt immunity
  there.
- **p35** Dodge Marrowgar's Coldflame by looking at the patches that burn already. Their positions are exact.
- **p36** The kick on Yogg-Saron's Drain Life often fails. Send it in the first moment of the channel, before other
  things get in its way.
- **p37** Prove that a big rewrite of a multiplier changes nothing by running old and new code over all input
  combinations with counting stubs and comparing results and calls.
- **p38** Sweep for the next clear direction from the formation's fixed starting angle each time, so that it goes back
  home when it can.
- **p39** Let a tank pick up a far add by taunt alone, without hitting it. The taunt puts the tank on top of the add's
  threat list for good.
- **p40** Take the area damage hold for an add near the boss from the actions' threat type `Aoe`, which marks every
  spell that hits several targets.

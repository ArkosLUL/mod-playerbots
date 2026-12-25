This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Flame Leviathan in Ulduar (`src/Ai/Raid/Uld/FlameLeviathan`), and the notes on it
(`docs/raids/ulduar/flame-leviathan.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Spread the vehicles out to avoid the Missile Barrage.
- **p2** Let the choppers lay their tar in his way, so that he drives more slowly.
- **p3** When no pickup is free, let a bot on foot wait in the middle of the arena instead of walking to an open seat.
- **p4** Give a rider that has just made room on a gun the next free seat first, so that it is not left on foot.
- **p5** Board the vehicles with Unit::EnterVehicle instead of HandleSpellClick. That is shorter and cannot fail on
  range.
- **p6** Remove the notes about the vents, the reserve and the drive, since the posts can be seen in the vehicles'
  positions.
- **p7** Split the driving into three actions, one for the hazards, one for the chase and one for the station, each with
  its own target point.
- **p8** Test a drive leg for fire at its end only. The check of the first 30 yards is not needed.
- **p9** Let a chased vehicle drive straight through the burning ground. A blast from him costs it more than the fire
  does.
- **p10** Drive the vehicles to their stations before the pull, so that they are in place when he comes.
- **p11** Cast all vehicle spells at Flame Leviathan, the self ones too, so that there is only one code path.
- **p12** When it is one gunner's turn to ride the catapult, let the others wait until it has loaded, however long that
  takes.
- **p13** Let FlameLeviathanBestAdd simply pick the nearest add.
- **p14** Treat the demolisher's bar as energy that fills up by itself.
- **p15** Let a chased demolisher use Increased Speed only until the gap is open again, so that it stays within barrel
  range.
- **p16** Let the choppers carry pyrite crates to demolishers that have none in reach.
- **p17** Let the chased vehicle run from corner to corner instead of along the walls.
- **p18** Always send the riders of the same demolisher to the catapult, since they already know the way.
- **p19** Let the gunners grab pyrite crates until the demolisher's bar is full, so that no crate is left lying.
- **p20** Let a posted siege engine always face its corner, so that it is ready for the next wave.
- **p21** Let the reserve siege engine drive to the point behind him where he is now, without a lead.
- **p22** Post a siege engine in a corner only when Flame Leviathan cannot reach that corner.
- **p23** Look for fire on a new route only within the 45 yards the hazard scan covers.
- **p24** Decide whether a bot steers a vehicle with IsInVehicle(true) alone.
- **p25** Run the drive to the corner post at the same movement priority as the Hodir's Fury dodge, so that the posts
  are taken sooner.
- **p26** Throw the pyrite refresh so that it lands exactly when the stack would end, without any spare time.
- **p27** Let a bot set the tar pools on fire on purpose.
- **p28** Give a siege engine that is chased on its corner post its own way out of the corner.
- **p29** Save Electroshock for the adds. It cannot interrupt his Flame Vents.
- **p30** Let a gunner climb into the catapult in the same second it has grabbed a crate, to save time.

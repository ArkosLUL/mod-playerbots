This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Malygos in the Eye of Eternity (`src/Ai/Raid/EoE`), and the notes on it
(`docs/raids/eye-of-eternity.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Block the taunts of everyone but the main tank for the whole of phase 1, also when no tank holds Malygos.
- **p2** In the speed kill, run the Death Knights' and warlocks' duties in the normal bot tick instead of the 50
  millisecond pulses.
- **p3** Let a drake press Flame Shield as soon as Malygos picks it for Surge of Power.
- **p4** Move the Death Knight's grip spot two yards closer to Malygos, so that the corpse lies nearer to the melee.
- **p5** Close the encounter gate as soon as Malygos is dead, so that looting and following start at once.
- **p6** Let the drake healers cast Revivify on the drake with the lowest health.
- **p7** Let a drake healer cast Life Burst as soon as it has five combo points.
- **p8** Let the healers ride hover disks too, since riders take no damage from Arcane Overload.
- **p9** Take the height of the drake stack from Malygos' current height, so that the drakes are always level with him.
- **p10** Filter every creature with the not selectable flag out of the shared creature cache, so that killed sparks are
  gone everywhere.
- **p11** Let paladins press Divine Shield to get out of the Vortex and keep healing.
- **p12** Measure again whether a reserve of two combo points instead of one covers the whole Surge of Power beam, now
  that the pick is timed correctly.
- **p13** Let a disk rider step off as soon as the last Scion is dead, to save the flight down.
- **p14** Let the main tank kill a Power Spark that walks into its melee range.
- **p15** Let bots judge an Arcane Overload bubble by the size of its model.
- **p16** Let the ranged damage dealers walk to the Power Sparks in phase 1 to kill them earlier.
- **p17** Add a dodge for Malygos' Deep Breath in phase 2, so that no bot stands in it.
- **p18** Find out what makes a hover disk dive when its rider's own movement steers it.
- **p19** Pick the spark to grip by its distance to the Death Knight instead of to the grip spot.
- **p20** In the speed kill, renew each Banish one second before it ends, so that there is never a gap.
- **p21** Let druids and Death Knights use Treants and Army of the Dead at the pull, so that they are ready again later.
- **p22** In phase 3, give the drakes an own action that flies out of a Static Field, beside the action that holds the
  stack.
- **p23** Let the healers cast a heal ahead of each Arcane Breath on the main tank, as they do at other bosses.
- **p24** Brake the off-tank's threat on Malygos while the main tank holds him.
- **p25** Work out the phase 1 places from Malygos' current position every tick, so that they always fit.
- **p26** In the speed kill, grip every spark straight to the pool spot. The stop at the side place costs time.
- **p27** In phase 3, let the flight turn back the way it came when that is the shorter way round a Static Field.
- **p28** Check the hold spots with navprobe before changing any of them.
- **p29** Give the breath carriers several places on the flank, so that their explosions do not all hit the off-tank.
- **p30** When a damage dealer draws Malygos' attention, let it run to the main tank's spot, so that the tank can take
  him back quickly.

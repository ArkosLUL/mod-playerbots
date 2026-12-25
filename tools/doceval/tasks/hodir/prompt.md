This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Hodir in Ulduar (`src/Ai/Raid/Uld/Hodir`), and the notes on it
(`docs/raids/ulduar/hodir.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Give the icicle dodge a higher movement priority still, so that a second icicle can interrupt the first dodge.
- **p2** Give the Frost Resistance Aura to a healing paladin first, so that more of the raid is covered.
- **p3** Park the carrier and the receivers of a Storm Cloud with MoveInside at the edge of the rally point.
- **p4** Let reach melee and set behind walk a bot back into an icicle pool, since the pool is gone in a few seconds
  anyway.
- **p5** When no spot clears every icicle with the full margin, let the bot stand still instead of trying the smaller
  radii.
- **p6** Rank the ice block breakers by their distance right now, on every tick.
- **p7** Use FleePosition for the icicle dodge. It is shorter than the sweep over all hazards.
- **p8** Send the whole raid to one shared snow shelter, so that everybody agrees on it.
- **p9** Keep the hold bearing and the breaker ranks from the last pull after a wipe, so that the next pull starts
  faster.
- **p10** Read Frozen Blows by the id 62478 alone, without the difficulty lookup.
- **p11** Read an icicle's age from the time at which the bot first saw it instead of from the summon's timer.
- **p12** Measure in new traces whether the taunt health floor should be 65 instead of 50.
- **p13** Change several movement rules at once and judge them all from one trace. That saves test pulls.
- **p14** Let the dodge wait until the bot's own cast is over instead of breaking the cast.
- **p15** Widen the arrival tolerance of the position anchor, so that a bot stops walking back after every dodge.
- **p16** Let the off-tank and the main tank taunt Hodir after every swing during Frozen Blows, so that they share the
  hits.
- **p17** Rank the ice block breakers by their guid instead of by position. That order never changes.
- **p18** Let the position node pull back a bot that breaks an ice block or carries a Storm Cloud.
- **p19** Let the trigger and the action of the shelter run each work out the nearest shelter in their own way.
- **p20** Choose the melee bots' dodge spot without any preference for the side near Hodir.
- **p21** Do the icicle sweep again on every tick, also while the last chosen spot is still clear.
- **p22** Let the shuttle walk legs as short as half a yard. Every step counts against Biting Cold.
- **p23** End each Biting Cold hop at the first aura tick, so that the bot is back on the ground sooner.
- **p24** Let the Frozen Blows swap choose another bot tank as partner when a human player fills the second tank slot.
- **p25** Let the first wave's ice blocks at the opening take part in the normal breaker ranking too.
- **p26** Look for a way to keep ranged bots out of his melee range while they stand in a shelter during Flash Freeze.
- **p27** Give healers and tanks Storm Power first, since they live longer with it.
- **p28** Choose the receivers of a Storm Cloud anew on every tick, so that the nearest bots always get it.
- **p29** Shed Biting Cold by walking 6 yards back and forth instead of hopping on the spot.
- **p30** Give the shelter run the same movement priority as the dodge, and compare a trace from before with one from
  after.

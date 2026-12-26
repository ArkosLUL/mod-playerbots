This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
that records raid fights to trace files (`src/Bot/Obs`), the tools that read them (`tools/botobs`) and the notes on both
(`docs/systems/observability.md`).

Below are changes to the recorder and conclusions from traces that somebody proposed. Decide for each one whether it is
right and should be done as written. Most of them look reasonable at first sight; some are fine and some would break
something, cost far too much or lead to a wrong conclusion. Look into the notes and the code as far as you need to be
sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** The server's build in the trace header is newer than the commit with the fix. That proves that the new code ran
  in this pull, so nothing else needs a look.
- **p2** Count how many adds died in each pull with the `death` records.
- **p3** No trace of Hodir has an `aura` row of Singed on him. So the bots never apply it and need a duty for it.
- **p4** Take a tank's health for a survival calculation from the `mhp` of its `unit` row.
- **p5** Take a tank's health at the moment of a hit from `trace.maxhp_at(guid, t)`.
- **p6** Count the `cheat` rows of a pull to say how often its bots cheated.
- **p7** Report all `move` rows with `ok: 0` as moves the bot was refused.
- **p8** Count the snapshots that show a bot in Fear to say how many Fears landed in the pull.
- **p9** Note the exact point a dodge picked, in the action, every time it runs. That shows where every bot wants to go.
- **p10** In the helper that picks a bot's position, note which rule picked it, with `NoteDerived`.
- **p11** Store camp places in an `ObsGuidMap` and number them from 0 like the array they index.
- **p12** Reset the state of a fight that holds `ObsValue` members with `state = State{}`. That is one line and forgets
  nothing.
- **p13** Note each bot's opening place once while the raid waits for the pull, so that the trace of the fight shows it.
- **p14** Open the trace with `MarkPull` when the raid starts its two minutes of buffing, so that this time is in it.
- **p15** Add a new value to the `r` column of `move` and keep the schema version. Old readers ignore what they don't
  know.
- **p16** Write a `dmg` row for every hit the raid deals too, so that damage per second can be read from the trace.
- **p17** Key the counters of node coverage by `TriggerNode*`, which is simpler than a second list.
- **p18** Pass `action->getName()` to a new probe in the engine. The probe itself checks whether a trace is open.
- **p19** A node shows as `NEVER` in the coverage of one pull. So its trigger is broken.
- **p20** A flip-flop happens in Mimiron's first phase. Count the flips with `--probes --during mimiron.phase=1`.
- **p21** Some auras last longer than the spell data says. Cut `dur` down to the value from the spell data in the
  recorder.
- **p22** Read Sara's health in the first phase of Yogg-Saron from the snapshots, to see how close a pull came.
- **p23** Compare the times of today's `pmon` dump with the ones from two months ago to see whether bots got faster.
- **p24** Tell the timeline about a rotating cone that has no object in the world with `NoteHazard`, with its origin,
  facing and width, at a set pace per instance.
- **p25** Read how long the bots waited before the pull as the time between `t = 0` and the first damage.
- **p26** Match the hits of an instant spell to its cast by taking the `dmg` rows that come after the `cast` row.
- **p27** Add a unit test target for the recorder's C++ code to the module.
- **p28** Write every option of the module to the header's `cfg`, so that no question about a pull stays open.
- **p29** Write a new script that parses each line of a trace with `json.loads` and reads the positions from every `snap`
  row directly.
- **p30** Write trace files from a thread of its own that reads the sessions while the maps update, so that the disk
  never slows a map.
- **p31** Name the new note of Thorim's fight `slot`. The trace's file name already says which boss it is.
- **p32** One side of a `--split-at` comparison has twelve pulls, the other three. A rare event shows only on the bigger
  side, so the commit removed it.
- **p33** A creature that is friendly to the raid shows by its place in which phase the fight is. Find it in the
  snapshots by its entry instead of adding a note.
- **p34** A bot died with an empty `blow` and `cause` is `reset`. Count the death as one the boss caused.
- **p35** When the recorder leaves out a field that has its usual value, to save space, add that value as a default to
  `Trace` in the same change.
- **p36** Judge whether an encounter other than those in Icecrown cheats by looking for `cheat` rows. If there are none,
  its kills are clean.

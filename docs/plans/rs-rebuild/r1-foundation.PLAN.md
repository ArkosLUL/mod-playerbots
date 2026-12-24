# Lane r1-foundation: Ruby Sanctum on boss folders, gates and traces

Puts `src/Ai/Raid/RS/` on this fork's raid structure so that later lanes can rebuild each boss inside its
own folder, in parallel, and so that a pull leaves a readable trace. Tactics stay as they are: the boss
lanes rewrite them after an interview with the user, so spend nothing on improving code they will replace.
`rs-rebuild.PLAN.md` beside this file binds you (naming contract, conventions, lane rules).

Models: Obsidian Sanctum (`src/Ai/Raid/OS/`, `docs/raids/obsidian-sanctum/`) for the shape, ICC
(`src/Ai/Raid/ICC/Shared/`) for boss-state names and recorded cheats.

## Build

1. **Layout.** `Baltharus/`, `Saviana/`, `Zarithrian/`, `Halion/`, `Trash/`, `Shared/`, and `RaidWide/`
   only if something belongs there, in the boss folder shape of `docs/raids/README.md`. Move the code out
   of the flat files; the raid root keeps the strategy, the contexts and thin umbrella headers. Halion's
   code splits by what it does (physical realm, twilight realm, phase three, adds), so that two people
   could work on it at once. No file from the old `Action/` folder remains.
2. **Definitions and gates.** One definition per boss, behind the gate that matches its boss state in the
   core instance script: read when each state really becomes and stops being `IN_PROGRESS`, Halion's intro
   states included, and use a gate of its own where a boss's state comes late or not at all. Trash code
   runs only while no boss is in progress. Keep every node's priority and every multiplier's order.
3. **State.** Per-instance state moves to `RaidInstanceState<State>`, one struct per boss, with the tick as
   its only writer and a reset when the fight ends. Exception: what `RSScripts.cpp` learns from creature
   updates (cutter orbs, corporeality, meteor marks) may keep the script as its writer if a bot's tick
   can't read it; say why in the raid doc.
4. **Server script split.** `RSScripts.cpp` both reads the fight and changes it. Separate the two: the
   readers go beside Halion's state; everything that changes the fight (auras added to or taken off
   players, the root, the teleport, forced threat) goes into one file, unchanged in effect.
5. **Cheats recorded.** Every place that changes the fight, in that file or in an action, goes through one
   helper that writes a trace note under a key of its boss's prefix (`hal.tankaura`), the way
   `IccRaidCheat` and `IccNoteCheat` do. Whether the `raid` cheat setting gates it stays exactly as today.
   List each one in the raid doc: key, what it does, what it hides from the bots.
6. **Traces.** Register the slugs (`RaidObs::NameBossStates`), the trigger and note prefixes in
   `tools/botobs/raidobs/encounter.py`, and add probes for what a reader needs first: each boss's phase,
   Halion's corporeality step in both realms, which realm each bot is in, who holds each dragon, the
   cutter's firing times. No trace of map 724 exists, so test the readers on synthetic pulls as the other
   bosses' tests do.
7. **Readers.** `tools/botobs/bosses/<slug>.py` for the four bosses with a short `SUMMARY` that says what
   killed the raid and when; the boss lanes extend them.
8. **Raid doc.** `docs/raids/ruby-sanctum/README.md` (encounter table, instance script facts, code layout,
   cheat table, what a trace answers), and its row in `docs/raids/README.md`. No boss files yet. Two
   research lanes are writing `docs/plans/rs-rebuild/facts/*.md` in the main tree right now: don't wait for
   them and don't edit them.

Behaviour that may change, and nothing else: code that used to run outside its own fight no longer does.
Report any other difference you find you caused, and any bug you notice in moved code without fixing it.

## Owns

`src/Ai/Raid/RS/`, the four new readers and their tests, `docs/raids/ruby-sanctum/`, the Ruby Sanctum rows
in `encounter.py`, `docs/raids/README.md` and the shared registration sites. `src/Ai/Raid/Raid*` stays as it
is; a shared change you need goes in the report.

## Checks

From the worktree, with a 600000 ms timeout, in the foreground:
`PB_JOBS=4 PB_REPO=<worktree> ~/.claude/scripts/pb-check <changed and new files> src/Ai/Raid/RS src/Ai/Raid/RaidStrategyContext.h src/Bot/PlayerbotAI.cpp`.
It compiles strictly and runs pblint, codestyle and the Python and native suites. On `INCOMPLETE`, rerun
with `PB_MAX_FANOUT=all`. Then compare old and new wiring mechanically: every trigger, action, priority and
multiplier name the old strategy registered is registered once in the new one.

## Close

Commit on `rs/r1-foundation` with `git commit -F <file>`, the file outside the repo with the lane's name in
its own, worded per the `use-conversational-language` skill: subject at most 72 characters, at most three
body lines, only a why the diff can't show. No AI attribution. Staged by explicit path.

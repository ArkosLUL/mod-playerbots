# Lane brief: rewrite done bosses with the same play and less code

Your prompt names the bosses, their folders and docs, the worktree and the branch. Work only there. The goal per boss: it
plays exactly as now, costs no more server time, and has clearly less code. Playing the same always wins over the line
count: report the real number and squeeze nothing.

## Read first

- `docs/raids/README.md`, sections "Encounter definitions", "Boss folder shape", "Encounter rules" and "Row helpers".
- The shared helpers: `src/Ai/Raid/RaidRows.{h,cpp}`, `RaidFight.{h,cpp}` and `RaidGeometry.h`.
- The worked example in `src/Ai/Raid/Uld/XT002/`: `XT002Definition.cpp`, `Jobs/XT002Common.{h,cpp}` and
  `Jobs/XT002Carrier.cpp`; for tanks `OS/Sartharion/Jobs/SartharionTanks.cpp`, for near-equal fights in one table
  `OS/Drakes/`. Open more only for a question these leave open.
- Your boss docs, whole: with the old code they are the specification.
- `docs/engine/pitfalls.md`, when you touch what it covers.

## The pattern

- **One decision per behaviour.** A job function returns a stand, target, button or nothing and drives both halves of its
  row. Trigger and action classes go; a class stays only where a shared base needs it, and for a trigger on a shared
  action (`Node<T>("rear flank", …)`), which pblint reads only in that form.
- **One view of the fight per bot and world tick** (`RaidTickViews`) in place of guards repeated in every trigger and
  of separate per-tick caches, costly fields through `Once`. Drop the view at the start of the bot's own update, as
  Sartharion's tick does.
- **One creature list per instance and phase** in place of searches per bot, where the old search was not already shared.
- **The tick stays the only writer of shared state.**
- **Tables in place of copies**: sizes, modes, sides, near-equal adds.
- **What the shared helpers already do goes**: group loops, nearest and lowest pickers, arcs, stand searches.

## What must stay the same

- Every trigger, action, rule and multiplier name, priority, mover flag, check interval, and the order of rules and
  multipliers: a trace names the first rule that stops an action.
- The class an action descends from (`ClassifyAction` in `RaidEncounter.cpp`).
- Every note key, its values and when it is written. The key stays a literal in a call `declared_keys()` can read.
- Every coordinate, distance, time and threshold.
- The code path for a raid with a real player, checked line by line: no test pull runs it.
- What code outside the folder calls, a tactic or behaviour no trace shows, and hazard comments.

A mistake you find in the old code you **copy** and report: file, what it does, what it costs, the fix. Only a crash or a
read of freed memory you fix at once, in a commit of its own.

## Traps

- A trigger that now stays quiet when its action has nothing to do is fine only if no lower row, rule or note depended on
  its firing. Check who reads the trigger's side effects before you drop one.
- An action can run a tick after its trigger, from the queue, so it decides again. It may not trust the trigger's answer.
- An old class member that lasts over ticks (a latch, a cooldown, a chosen spot) is state: it moves to the bot's slot in the
  state, never into the view.
- `thread_local` memos and lists in the old code can be older than one tick on purpose. Keep their refresh interval.
- A value read (`AI_VALUE`) can have side effects or its own cache interval. Keep its place and order when it does.
- Two units at exactly the same distance may be picked in another order. That is allowed; name it.
- A walk that keeps its leg tests arrival before it shrinks the saved distance, or a bot nudged off its spot searches anew.
- `near` is a macro in the core. `ObjectGuid` needs a projection in `std::ranges::sort`.

## Steps

1. **Map.** Per boss, list each behaviour (row, rule, multiplier, tick job) with its old code and what the new form makes of
   it. Count code lines (no blanks, comments, includes) and estimate what goes. **Under 15% for a boss: leave that boss
   as it is** and report the map in five lines. A boss that is mostly planner or healing math may keep those files whole.
2. **Rewrite** one job at a time, reading the old job and its doc section first, and delete the old code in the same step.
   Whole files are quicker to write than many small edits.
3. **Contract**: `python tools/pblint/contract.py <boss folder>`. Fix every difference, or name it with the reason; give
   every hint a reason.
4. **Read old against new** once, behaviour by behaviour from your map, with the old file from `git show`: the contract check
   sees no condition. Where a multiplier or rule hangs on many flags, compare the old and the new logic over every
   combination in a small script in your scratch folder, and make sure that it catches a deliberately broken version.
5. **Check** in one foreground call with a 600000 ms timeout: `PB_JOBS=3 PB_TEST_JOBS=4 PB_REPO=<worktree> ~/.claude/scripts/pb-check
   <every changed or deleted path> src/Ai/Raid/RaidStrategyContext.h src/Bot/PlayerbotAI.cpp`. Never more than 3 jobs, and
   never two checks at a time: a compile check with 16 jobs froze the live server during test pulls. One check per
   batch of edits. Exit 4 means every slot was busy: run it again until
   one is free, and never report that as a failed check. While the file `../rr-hold` beside your worktree exists, a timing
   run needs a quiet machine: wait for it to go (`until [ ! -e ../rr-hold ]; do sleep 20; done`) before each check.
6. **Docs**: the boss doc names the new code. Mechanics and measured facts stay. Load `compact-docs-writer` before; its
   approval step is already given.
7. **Commit** on the lane branch, one commit per boss: `git add` of your files, `git commit -F <file>`, message by the
   `use-conversational-language` skill, subject at most 72 characters, no AI trailer.

## Boundaries

Change no tactic, no other boss, and nothing in the shared raid code (`src/Ai/Raid/*.{h,cpp}`, `src/Util`, the raid's
`Shared/`): what you miss there goes in your report, unless your prompt gives you that folder. No new code comments but a
one-line hazard warning. Never merge, push, amend, rebase, reset, restore, stash or switch branches. Never build or touch Docker,
except pb-check's own containers. Never read `tools/raidtest/.env`. Read no traces: raids are fighting on this machine,
and heavy reads freeze the server.

## Report

Per boss: code lines before and after; the contract check's result with each remaining difference and its reason; the old
mistakes; what differs on purpose; the parts only a raid with a real player runs; what you miss in the shared code. Then the
pb-check result, and which rows the test pulls should watch.

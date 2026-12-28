# Lane brief: Malygos

You work on `src/Ai/Raid/EoE/` in worktree `build-toc-wt/rr-eoe`, branch `rr/eoe`. Your prompt names the round. The plan with
the limits is [eoe-rebuild.PLAN.md](eoe-rebuild.PLAN.md).

## Read first

1. `git show 021af51d2:docs/plans/raid-rebuild/g-rebuild.PLAN.md`: the brief of the closed raid rebuild. Its sections "Read
   first", "The pattern", "What must stay the same", "Traps", "Steps" and "Boundaries" bind you, with the changes below.
2. `docs/raids/eye-of-eternity.md`, whole: with the old code it is the specification.
3. Round 2 on: `eoe-rebuild.FLIPS.md` beside this file.

## What differs from that brief

- **The folder has no `State/`, `Classes/`, `Jobs/` split.** Give it the boss folder shape of `docs/raids/README.md`, or keep the
  flat one if that is shorter. `EoEStrategy`, both contexts, `EoEPrePull.h`, `NPC`, `SPELL` and tuning names other files read
  stay.
- **The speed kill's spark planner** (`EoESpeedKillSparks.cpp`) is mostly planning math on 50 ms pulses. Tidy it, but do not
  redesign it: 26 of 30 burns depend on its order of steps.
- **`Playerbots.MalygosSpeedKill` off must change nothing**: compare both settings, 10 and 25 players, in your old against new
  reading.

## Round 1: same play, less code, less server time

First commit or commits: the rewrite. Then the hot paths, in commits of their own, results unchanged:

- Phase 2 reads `possible targets no los` for every bot and tick, in `MalygosTargetAction` and again for each mage in
  `GetHastedLord`: a grid search a bot. The shared creature list holds both kinds of add. Check that it gives the same set
  (range, line of sight, attackable) before you swap it.
- `GetEoECreatureGuids` runs one grid search per creature entry every 300 ms, up to eight an instance: one search can sort
  all entries. Keep the 300 ms.
- One bot asks for the live sparks, the hold spot, the pools and its aggro several times a tick, in triggers, `isUseful`,
  `Execute` and multipliers, each time through `ObjectAccessor` and a new vector: one view a tick.
- `GetGroupMainTank` walks the group for every bot and tick in the threat brake and for every Tricks check: once an
  instance and tick.
- `GetPlaces` computes seven spots with sine and cosine on every call: they are fixed once he has landed.
- `AllowPetStuns` walks each pet's spell book every tick, `TellRealPlayers` the group: only when the answer can change.
- The drake healer list is copied for every bot and tick, the flight list built by a group walk.
- Multipliers run on every action a bot considers: test the action's kind first and look up the boss last.

Look for more of the kind. If `build-toc-wt/perf/_pmon/eoe-before/` holds a timing dump, start with its dearest rows. No
cached value may be older than today's, and none may carry over from one bot to the next.

## Round 2: no flip-flops

`eoe-rebuild.FLIPS.md` ranks the causes with file and line. Fix each in a commit of its own, the dearest first:

- **Target:** keep the current one until another beats it by a clear margin, or it dies or leaves reach by more than it
  needed to enter.
- **Two movers:** one owner for each moment; the other is silenced by a rule or its trigger, not outranked.
- **One mover, two spots:** latch the choice, or start walking farther out than you stop.
- **Bubbles, disks, adds of equal worth:** a pick by order in the group, kept by GUID.

Change no tactic, spot or threshold for it, and say in the boss doc what each margin or latch is. A fix that slows a dodge or
lets a bot stand in danger is not one. Where a flip is right (its target died, a new danger landed), leave it and say so.
Read traces only when your prompt allows it.

## Report

As in the old brief, plus: the hot paths fixed, each with calls or searches a tick before and after; each flip-flop with its
commit, or why it stays; what the next window must show and the figure at which a fix has to go.

# x1-framework

Branch `raid-encounter-framework` (#2876), worktree
`G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-uldpr-wt/raid-encounter-framework`. The overview's
Decisions, "Every lane" and the export base bind you.

1. Merge `upstream/test-staging` into the branch and resolve conflicts. Custom merged the same
   upstream commit, so its versions of a conflicted file show a resolution to start from; keep the
   branch's own additions.
2. Bring the framework to Custom's content at the export base: the files the PR changes
   (`git diff --name-only upstream/test-staging...raid-encounter-framework`), first of all
   `src/Ai/Raid/RaidEncounter.{h,cpp}` and `src/Ai/Raid/RaidEncounterRules.h`, minus RaidObs and
   trace-only code (`traceName`, `Describe*`/`Note*`, trace keys), minus what only ICC calls
   (`UnitGate`, `UnitGateDetail`, and anything else no caller outside `src/Ai/Raid/ICC/` reaches on
   Custom). It must carry `EncounterGate{open, live, betweenPulls}`, `BossStateGateOpen`/`Live`/
   `BetweenPulls` and `BossStateGate`, the `FightLive`/`BetweenPulls` rules, between-pull items and
   their reset hooks, `LiveMultiplier`, `CaresActionIndex` with `CaresTable`, `PassBossStates`/
   `CurrentGatePass`, `ItemOpen` and `EncounterTriggerPassId`. A framework file Custom changed that
   the PR doesn't touch yet joins it only when one of those pieces needs it.
3. The branch has no raid of its own calling the framework; every changed TU must still compile.
   Custom's native test (`tools/nativetest/raid_encounter_rules_test.cpp`) stays out.
4. One commit for the upstream merge, then commits for the port (`feat(Raid): ...`, or
   `perf(Raid): ...` for the shared action index).

Report as prTextNotes what #2876's body must now say: a boss's rules open only while its fight is
in progress, between-pull items opt in with `BetweenPulls` and say what resets after a wipe, the
gate struct and `LiveMultiplier`, the shared cares index.

## Task list

## Decisions for review

## Blocked

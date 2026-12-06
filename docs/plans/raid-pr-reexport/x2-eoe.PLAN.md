# x2-eoe

Branch `eoe-malygos-rework` (#2877), worktree
`G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-uldpr-wt/eoe-malygos-rework`. Starts after
`x1-framework` committed. The overview's Decisions, "Every lane" and the export base bind you.

1. Merge `upstream/test-staging`, then `raid-encounter-framework` (x1's head), into the branch;
   resolve conflicts.
2. Port Custom's EoE changes: `git diff eoe-malygos-rework 727851556 -- src/Ai/Raid/EoE` (Custom's
   EoE has no RaidObs). Expect the comment removal, the definitions on the new gate struct and any
   later Malygos fixes. `src/Util/RaidDifficulty.h` lives on the helpers branch, which EoE does not
   stack on: keep EoE's own difficulty reads unless Custom's EoE needs nothing else from it, and
   log the choice.
3. Wiring and string-called names resolve on the branch; every EoE TU compiles.

Report as prTextNotes the behaviour changes #2877's body must name, one line each.

## Task list

## Decisions for review

## Blocked

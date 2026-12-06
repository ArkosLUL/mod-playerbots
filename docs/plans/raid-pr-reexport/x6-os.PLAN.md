# x6-os

New branch `obsidian-sanctum-rework` from `raid-shared-helpers` (after `review-base`), worktree
`G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-uldpr-wt/obsidian-sanctum-rework`: from the main
tree, `git worktree add -b obsidian-sanctum-rework <worktree> raid-shared-helpers`. The overview's
Decisions, "Every lane", "Export adaptations" and the export base bind you.

1. Export `src/Ai/Raid/OS` per "Export adaptations". Upstream's OS (`OSActionContext.h`,
   `OSActions.*`, `OSMultipliers.*`, `OSStrategy.*`, `OSTriggerContext.h`, `OSTriggers.*`) goes in
   the first commit; Custom's keeps the `wotlk-os` strategy name, so check what its wiring changes
   beyond the include paths.
2. Any chat text or SQL Custom's OS needs: port it with upstream ids, as the ToC brief describes
   for ToC's texts.
3. Commits: (1) `feat(Raid/OS): ...` removing the old OS with the raid-wide base (root files,
   `RaidWide/`, `Shared/`, wiring), (2) the drakes (`Drakes/` with the Tenebron, Shadron and
   Vesperon definitions), (3) Sartharion. Only the tip has to build.

prTextNotes also, from `docs/raids/obsidian-sanctum/` on Custom: what the strategy does per
encounter in a few lines; hard mode (drakes left alive at the pull, 0 to 3); one code path for 10
and 25; two tanks required; how it moves and casts (README "Cheats"); what each boss doc's "Test
runs" section says was cleared, at which size, by unattended bot pulls; what still wipes it.

## Task list

## Decisions for review

## Blocked

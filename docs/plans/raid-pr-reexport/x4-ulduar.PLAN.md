# x4-ulduar

Branch `ulduar-rework` (#2986), worktree
`G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-uldpr-wt/ulduar-rework`. Starts after
`review-base`. The overview's Decisions, "Every lane", "Export adaptations" and the export base
bind you.

1. Merge `raid-shared-helpers` (it carries upstream and the framework) into the branch.
2. Re-export `src/Ai/Raid/Uld` per "Export adaptations". Big lane: you may split it into at most 2
   implementers by boss folders with disjoint files; the root and `Shared/` files, wiring and config
   stay with the finisher.
3. Ulduar's own adaptations, from the Ulduar plan ("PR-branch-only adaptations" and the Status
   rows `p3-ulduar` to `p5-sync (6)`), wherever Custom's code still has the shape they apply to:
   `AppendTargetExclusionsFor(..., candidates)` → upstream's `AppendTargetExclusions(set, type)`
   (Yogg-Saron's `candidates` early-out → `BossStateGateLive`); `UldValueContext` registered in
   `BuildSharedValueContexts.cpp` and `AddSC_UlduarBotScripts` in `src/Script/Playerbots.cpp`;
   the `Playerbots.Ulduar<Boss>HardMode` options in `PlayerbotAIConfig` and
   `conf/playerbots.conf.dist`, equal to Custom's Ulduar block, an option with no caller dropped;
   Freya's lasher trap hold checks only `CastExplosiveTrapAction`; "offensive potion" and "use
   tinker" out of the opener burst check. A `NextTankDefensive(..., "<trace key>")` call compiles
   as `physicalOnly = true` once the key goes: check each by hand.
4. Commits per "Export adaptations" 7, one per boss folder, `refactor(Raid/Ulduar): ...` or
   `feat(Raid/Ulduar): ...`.

prTextNotes also: whether Mimiron's core `StoreNewItem` call and the floor-fall `NearTeleportTo`
rescues are still there (the old text names them instead of claiming no cheats), and the behaviour
changes since the last push from `git log 653e2c09e..727851556 -- src/Ai/Raid/Uld` (the Freya's
Ward and harpoon port already went out), at most three lines per boss.

## Task list

## Decisions for review

## Blocked

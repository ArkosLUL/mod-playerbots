# x3-helpers

Branch `raid-shared-helpers` (#2985), worktree
`G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-uldpr-wt/raid-shared-helpers`. Starts after
`x1-framework` committed. The overview's Decisions, "Every lane" and the export base bind you.

1. Merge `upstream/test-staging`, then `raid-encounter-framework` (x1's head), into the branch.
   Expected conflicts: `src/Util/EncounterHelpers.{h,cpp}` (both sides' helpers kept, in upstream's
   sections, as Custom resolved them) and the branch's own cooldown calls, which upstream #3095
   (`6d12c7b89`) moved to SpellHistory: convert them as Custom's versions of the same code do.
2. Bring every helper the PR carries
   (`git diff --name-only raid-encounter-framework...raid-shared-helpers`) to Custom's content at
   the export base, RaidObs and trace parameters stripped, keeping only symbols that Custom's
   `src/Ai/Raid/Uld`, `src/Ai/Raid/ToC` or `src/Ai/Raid/OS` call at the export base. Add the helpers
   those three call that the branch lacks (OS is new: it includes `RaidOpener`, `RaidBurstWindow`,
   `RaidDirectTargeting`, `RaidCombatHelpers`, `RaidTankDefensive`, `RaidHumanTankCall`,
   `RaidResistAura` among others). Shared helpers that live outside `src/Ai/Raid/` (as
   `MovementActions`, `BurstCooldowns`, `GenericBuffUtils`, `PaladinHelper`, `BossAura*`) count
   too.
3. The earlier ports' helper adaptations still hold (Ulduar plan Status `p2-helpers` and `p5-sync`
   rows, ToC plan Wave 2 and its "PR text notes" (p2)): trace names dropped, "aura mastery" out of
   `RaidCoverClassNodes`, no Trap Launcher, the two-argument `IsRaidAreaDamage` left out. Upstream
   helpers keep their behaviour and every old signature; no alignment with upstream's overlapping
   helpers (overview Decisions).
4. One commit for the upstream merge, one for the framework merge, then the port grouped by helper
   area.

Report as prTextNotes what #2985's body must add or drop (new helpers, removed ones, changed
defaults), one line each.

## Task list

## Decisions for review

## Blocked

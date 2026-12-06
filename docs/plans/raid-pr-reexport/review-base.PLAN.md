# review-base

Fresh reviewer of stages 1–2 on `raid-encounter-framework`, `eoe-malygos-rework` and
`raid-shared-helpers` (worktrees `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-uldpr-wt/<branch>`;
keep this brief's working copy in the framework worktree). The change under review is every
commit and merge since the heads in the overview's Context table. The overview's Decisions, "Every
lane" and the export base bind you. You did not write any of it and get no report from the lanes
that did: check every claim against the code.

1. Upstream merges: each conflict resolution keeps both sides' intent; nothing upstream added
   went missing.
2. Parity: every difference between a ported file and Custom at the export base is RaidObs or
   trace removal, an ICC-only piece left out, or an adaptation the overview or the briefs
   `x1-framework`, `x2-eoe`, `x3-helpers` list. Anything else is a bug.
3. Upstream rules, and that every string-called name resolves on its branch.
4. Fix bugs and minors: on Custom first when Custom has them too, else on the branch. A framework
   fix then merges down into `eoe-malygos-rework` and `raid-shared-helpers`. One commit per fix.

## Task list

## Decisions for review

## Blocked

# review-parity

Fresh reviewer of one export lane; the workflow prompt names the raid, branch and worktree. The
overview's Decisions, "Every lane", "Export adaptations" and the export base bind you, with the
raid's own brief (`x4-ulduar`, `x5-toc` or `x6-os`) for its listed adaptations. You did not write
any of it and get no report from the lane: check every claim against the code.

1. `git diff 727851556:src/Ai/Raid/<Raid> <branch>:src/Ai/Raid/<Raid>`: classify every hunk as
   RaidObs or trace removal, a listed adaptation, or neither. Neither is a bug.
2. The same for the lane's wiring, config and SQL hunks against Custom, and for any helper commit
   the lane put on `raid-shared-helpers`.
3. Upstream rules; every string-called name resolves on the branch; no mod-spell-tweaks spell; a
   GPLv2 header on every file; no case-insensitive basename clash.
4. Fix bugs and minors: on Custom first when Custom has them too, else on the branch. One commit
   per fix.

## Task list

## Decisions for review

## Blocked

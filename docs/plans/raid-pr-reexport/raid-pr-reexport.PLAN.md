# Raid PR re-export: bring the draft stack up to Custom and open the Obsidian Sanctum draft

## Context

The raid stack on upstream `mod-playerbots/mod-playerbots` (base `test-staging`, head branches on
`origin` = the user's fork) is all drafts; every local branch equals `origin` and last merged
upstream at `889e9dd6e`:

| PR | Branch | Head | Worktree (`G:/DevStuff/GitHub/azerothcore-wotlk-pb/…`) |
|---|---|---|---|
| #2876 framework | `raid-encounter-framework` | `2b39e938f` | `build-uldpr-wt/raid-encounter-framework` |
| #2877 EoE | `eoe-malygos-rework` (on framework) | `b984c3968` | `build-uldpr-wt/eoe-malygos-rework` |
| #2985 helpers | `raid-shared-helpers` (on framework) | `8fa7a9c68` | `build-uldpr-wt/raid-shared-helpers` |
| #2986 Ulduar | `ulduar-rework` (on helpers) | `f0d4fe5d1` | `build-uldpr-wt/ulduar-rework` |
| #3064 ToC | `trial-of-the-crusader` (on helpers) | `43803f774` | `build-tocpr-wt/trial-of-the-crusader` |
| new OS | `obsidian-sanctum-rework` (on helpers) | — | `build-uldpr-wt/obsidian-sanctum-rework` |

`upstream/test-staging` is at `6d12c7b89`, 14 commits ahead; GitHub reports #2877, #2985, #2986 and
#3064 conflicting. Custom already merged `6d12c7b89` (its `EncounterHelpers` and SpellHistory
call sites show the resolved forms). Since the last syncs Custom moved Ulduar, ToC and OS to the
per-boss folder layout (`docs/raids/README.md`), removed code comments (`c163ec11a`), reworked the
encounter gate (`ba5d5a178`: `EncounterGate{open, live, betweenPulls}`, a boss's rules open only
while it is `IN_PROGRESS`, between-pull items opt in), shares one cares action index per engine
(`21bc17c84`), and took the test-loop fixes and the Ulduar/ToC perf cuts.

The adaptation lists of the earlier exports still apply where this plan doesn't override them:
`docs/plans/ulduar-upstream-pr/ulduar-upstream-pr.PLAN.md` ("What Ulduar needs that upstream lacks"
with the "PR-branch-only adaptations" paragraph after its table; Decisions and the Status rows
`p3-ulduar` to `p5-sync (6)`) and `docs/plans/toc-upstream-pr/toc-upstream-pr.PLAN.md` (Decisions,
the Wave 3 adaptation list, "PR text notes").

## Decisions (user, 2026-12-06)

- **Full re-export** of Ulduar and ToC from Custom, not a delta sync. **Export base: Custom
  `727851556`** for every lane (read it with `git show`/`git archive`, never a checkout in the main
  tree).
- **#2876 takes Custom's gate API**: `EncounterGate{open, live, betweenPulls}`, `BossStateGate*`,
  `LiveMultiplier`, between-pull items, the shared cares action index, per-pass boss states. The
  exports then keep Custom's shape: no `LiveMultiplier` → `Multiplier` rename, no plain gate
  pointers. ICC-only pieces (`UnitGate`, `UnitGateDetail`) stay out.
- **New draft OS PR**, branch `obsidian-sanctum-rework` from `raid-shared-helpers`, replacing
  upstream's `src/Ai/Raid/OS/` (10 files, 753 lines) with Custom's (81 files, ~7.5k lines), shaped
  like the ToC PR: commit 1 removes the old OS, then a raid-wide base, then the encounters.
- **brighton-chi's review on #2985** (2026-11-26): no helper alignment in this effort
  (`EncounterHelpers::IsTauntAction` vs `Family::Taunt`, `IsDpsCooldownAction` vs `BurstCooldowns`
  stay as Custom has them). The gate hole he names (every unkilled boss's rules running through
  trash) is closed by the #2876 port. A reply is drafted for the user's go at publishing.
- **No perf numbers in any PR text**; per-check cost is argued from the code.
- **A capped full build** of the stack runs before any push.
- Everything stays draft. Every push, PR open, PR text edit and comment waits for the user's go on
  that step and its wording.
- Standing: PR branches take upstream by merge, never rebase; RaidObs is never in a PR; Custom is
  the source of truth, so a bug Custom shares is fixed on Custom first, then carried over.

## Stages

Script `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-uldpr-wt/reexport-wave.js`; one brief per
lane beside this plan. A stage starts only when the one before landed cleanly.

| Stage | Lanes |
|---|---|
| 1 | `x1-framework` |
| 2 | `x2-eoe`, `x3-helpers` |
| 3 | `review-base`: one fresh reviewer over the stage 1–2 changes |
| 4 | `x4-ulduar`, `x5-toc`, `x6-os`, each followed by its own fresh `review-parity` |
| 5 | this session: cppcheck, capped build, publishing (below) |

## Every lane

- **Authority**: commits on the lane's PR branch, merges of `upstream/test-staging` or a stack
  parent into it, creating `obsidian-sanctum-rework` and its worktree (`x6-os`), and a fix the
  brief sends to Custom first (staged by explicit path, other sessions edit Custom). Never push,
  rebase, amend, `reset --hard`, force, stash or clean; never open or edit a PR; never start, stop,
  restart or exec into a Docker container (pb-check's throwaway containers are fine); never build
  the server. Never ask the user: settle questions from this plan and log them in the brief.
- PR branches have no `docs/`: keep the lane's working copy of its brief (Task list, Decisions for
  review, Blocked) at `<worktree>/.agents/plans/raid-pr-reexport/<lane>.PLAN.md`, which upstream's
  `.gitignore` ignores.
- **Checks**, from the worktree, on every branch the lane changed:
  `PB_REPO=<worktree> ~/.claude/scripts/pb-check <every changed and new file>` (on `INCOMPLETE`
  rerun with `PB_MAX_FANOUT=all`); `git grep -n "RaidObs\|ObsValue\|ObsGuid" HEAD -- src` empty;
  `git ls-files src | xargs -n1 basename | tr A-Z a-z | sort | uniq -d` lists no file the lane
  added (upstream CI builds on Windows and macOS).
- **Commits**: subject `type(Scope/Subscope): Summary`, at most 72 characters, worded per the
  `use-conversational-language` skill, no AI attribution. Message written first to a fresh file
  under `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-uldpr-wt/_msg-reexport/`, then
  `git commit -F`.
- **Upstream rules**: `git show upstream/test-staging:AGENTS.md` and `.agents/docs/*` (O(1)
  trigger `IsActive`, guarded shared state, no raw `Unit*` across ticks, no cheats, naming).

## Export adaptations (`x4`–`x6`)

1. `git rm -r -q src/Ai/Raid/<Raid>` on the branch, then
   `git -C <main tree> archive 727851556 src/Ai/Raid/<Raid> | tar -x -C <worktree>`.
2. Strip RaidObs (API in `src/Bot/Obs/RaidObs*.h` on Custom): includes, `RaidObs::` calls,
   `if (RaidObs::Active())` blocks, trace-only functions, fields, labels and out-params;
   `ObsValue<T>` → `T`, `ObsGuidMap` → `std::unordered_map`, `ObsGuidSet` → `GuidUnorderedSet`,
   fixing `.Raw()`/`.Set()`; then delete locals left set-but-unused. Logic that only looks like a
   trace call stays (`Track*`, ToC's `kitePatchesSpent`). Trace names and keys go wherever the
   stack's signatures drop them (`EncounterDefinition`, `RaidOpenerConfig`, `RaidResistAuraConfig`,
   `RaidDefensiveScope`, `Next*Defensive`/`CallHumanTankDefensive`).
3. Every string-called action, trigger or strategy name must have an upstream creator
   (`git grep 'creators\["<name>"\]' HEAD -- src`); Block lists drop the rest ("aura mastery",
   "hand of sacrifice on party", "tricks of the trade", ...). Custom-only generic behaviour
   (`RaidHealerEngine` and the like) stays out and goes into prTextNotes. No mod-spell-tweaks spell
   (Trap Launcher 425777–425782).
4. GPLv2 header on every file (copy it from any existing file under `src/Ai/Raid/` on the branch).
5. Wiring from Custom for this raid only: `src/Ai/Raid/RaidStrategyContext.h`,
   `src/Bot/Engine/BuildShared{Action,Trigger,Value}Contexts.cpp`, `src/Bot/PlayerbotAI.cpp`,
   `src/Script/Playerbots.cpp` (`AddSC_`), and config options with their `conf/playerbots.conf.dist` block
   where the raid has them. Nothing else in those files.
6. No docs, `tools/` or native tests. Comments as Custom has them (hazard lines only).
7. Commits: the old raid tree removed together with the raid-wide base (root files, shared folder,
   wiring), then one commit per encounter folder. Only the tip has to build.
8. A shared helper the raid calls that `raid-shared-helpers` lacks goes there as its own commit
   (ported like `x3-helpers` does), then merges into the lane's branch. The three export lanes run
   at once: hold `mkdir G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-uldpr-wt/_helpers.lock` while
   working in the helpers worktree, and `rmdir` it after the commit.
9. Report as `prTextNotes`: the new layout in a few lines (from `docs/raids/README.md`), file and
   line counts, every adaptation and dropped Custom-only dependency, and the behaviour changes since
   the branch's last push (from Custom's log for the raid, grouped by boss, one line each).

## Status

| Stage | Lane | State | Commits / heads | Decisions for review | Gaps |
|---|---|---|---|---|---|
| 1 | x1-framework | pending | | | |
| 2 | x2-eoe | pending | | | |
| 2 | x3-helpers | pending | | | |
| 3 | review-base | pending | | | |
| 4 | x4-ulduar | pending | | | |
| 4 | x5-toc | pending | | | |
| 4 | x6-os | pending | | | |

## Publishing (this session, each step on the user's go)

1. cppcheck 2.13 (`cppcheck --force --inline-suppr --suppressions-list=./.suppress.cppcheck src/`
   in a throwaway `ubuntu:24.04` `docker run --rm`) on all six branches; empty report required.
2. Capped full build (approved): `ulduar-rework`, `trial-of-the-crusader` and
   `obsidian-sanctum-rework` merged together into module and core `test-staging` in a throwaway
   container (`-j 8`, 8 CPUs; an uncapped build once crashed Docker and the live server), CI flags,
   g++ and clang, 0 errors and 0 warnings, `worldserver` links.
3. Push the five branches (fast-forwards) and `obsidian-sanctum-rework`; open the OS draft to
   `test-staging`, title via the `pr-title` skill.
4. Texts via `handover` + `use-conversational-language`, shown before posting: every body updated
   from its `*.HANDOVER.md` (the Ulduar and ToC layout paragraphs rewritten, #2876 the gate
   change), a new OS body, the reply to brighton-chi. The user writes disclaimers and edits
   per-boss notes. Never call 10-man untested where the fights play the same.

## PR text notes

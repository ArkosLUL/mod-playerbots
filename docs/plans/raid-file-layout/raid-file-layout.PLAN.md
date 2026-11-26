# Raid boss folders and boss shape (Uld, ToC, ICC)

## Context

Raid code under `src/Ai/Raid/{Uld,ToC,ICC}` is laid out by layer (`Action/ Trigger/ Multiplier/ Definition/ Util/`).
Each boss's logic piles into one "brain" file in `Util/`:

| Brain file | Lines |
|---|---|
| `ToCHelpers_Anubarak.cpp` | 9.5k |
| `UldEncounter_YoggSaron.cpp` | 5.8k |
| `UldEncounter_Algalon.cpp` | 5.7k |
| `UldEncounter_Thorim.cpp` | 4.1k |
| `ToCHelpers_FactionChampionsDefence.cpp` | 3.6k |
| `ICCHelpers_LichKing.cpp` | 3.2k |

The core's biggest boss script is 3.6k. Brains hold a big state struct plus file-local helpers, so new code can't
go anywhere else. Shared state is written from queries, trigger `IsActive`, actions and server scripts.

User decisions (2026-11-25):
- **B**: one folder per boss.
- **C**: every boss gets the same internal shape, and shared state gets one writer, the tick. **Both steps for every
  boss of Uld, ToC and ICC now**, each boss retested after.
- **Polish loop**: stays paused until every boss has had both steps; it then retests them all.
- **Upstream drafts** (Ulduar #2986, ToC #3064): untouched during the refactor, then re-exported from Custom.
- **D**: add an automatic file-size check (warn over 1,500 lines, fail when a file over 3,000 grows).
- **No live checks in this plan**: the polish loop retests each boss after its step 2.
- **ICC gets both steps now** without a test harness. The user reworks ICC after Ulduar and ToC.
- **Execution**: Marrowgar ran as the pilot; the rest run in waves of 4 parallel lanes (wave 1: Sindragosa, Jaraxxus,
  Festergut, Hodir), each wave launched on the user's "go".
- **Link check**: static checks plus the loop's own build. No throwaway builds.
- **File names**: boss files drop the raid prefix, `<Stem><Kind>` (`MarrowgarActions.h`, `MarrowgarState.h`) and the
  face `<Folder>.h`; raid-level files (`Shared/`, `RaidWide/`, root) keep it without the underscore
  (`ToCStagingDefinition.cpp`). One rename commit after wave 1 merges, with a pblint check for duplicate file names
  (module, other modules and core headers, case-insensitive); waves 2+ use the new names. Old brains keep their names
  until their split; namespaces and include guards stay.
- **Subfolders** (2026-11-26): split boss folders get stem and role subfolders in one move pass after the last lane
  merges (Phase 3c).

First step after approval: save this plan as `docs/plans/raid-file-layout/raid-file-layout.PLAN.md`.

## Target layout (B)

Includes stay bare filenames. CMake globs `src/**` and puts every directory on the include path
(`modules/CMakeLists.txt:205-224`, `src/cmake/macros/AutoCollect.cmake:25-73`), so folders need no build edits.

Two naming constraints:
- Every basename must stay unique tree-wide. There are no duplicates today.
- No raid ToC file may match a dungeon `TOC*` file case-insensitively. That breaks Windows and macOS builds.

```
src/Ai/Raid/<Raid>/
  <Raid>Strategy, contexts (incl. UldValueContext.h), <Raid>Definitions.h, umbrella headers
  Shared/     code with no definition used by several stems: Data, EncounterGate, Scripts, BotScripts, Seams,
              HardMode, Targets, *_Shared files (incl. UldSharedActions.h)
  RaidWide/   stems whose definition uses ToCRaidWideGate / IccRaidWideGate (ToC Staging, Opener, ResistAura;
              ICC RaidWide, HeroicBuffs)
  <Boss>/     one folder per boss doc in docs/raids/<raid>/
```

Stem → folder. A doc covering several stems holds them all; every file is mapped.
- **Uld:** one folder per stem (14). `YoggSaronPile.h` goes to `YoggSaron/`.
- **ToC:**
  - `Anubarak/`, with `AnubarakKitePlanner.h` and `AnubarakPursuit.h`
  - `FactionChampions/`: FC, Ball, Defence, `FactionChampionsGripChain.h`
  - `NorthrendBeasts/`: NB, Gormok, Jormungars, Icehowl
  - `Jaraxxus/`
  - `TwinValkyr/`
- **ICC:** one folder per stem, except:
  - `LichKing/`: LichKing and LichKingLate
  - `Sindragosa/`: Sindragosa, Adds, Drakes, Gauntlet
  - `Svalna/`: Svalna and SvalnaGauntlet

## Boss shape (C)

The file table is `docs/raids/README.md` § "Boss folder shape"; `StateWrite.h` is created in 3b.

Other shape rules:
- Each boss's internals go in their own namespace. Names like `Refresh`, `StateFor` and `FindState` exist in several
  bosses today and would collide at link time once they are no longer file-local.
- The old brain files (`UldEncounter_*`, `ToCHelpers_<Stem>`, `ICCHelpers_<Stem>`) disappear.
- A small boss may have one job file.

### Write-path classes

This taxonomy is frozen after the pilots, before parallel lanes.

| Class | Where it lives |
|---|---|
| **Shared election** (stored, read by other bots: duties, phase reads, plans) | Tick, behind exactly the role, phase and heroic guards of its consumers today. Keeps its per-instance per-ms memo. |
| **Bot-private latch** (only its own bot writes and reads it, incl. latches keyed on query arguments, e.g. `AnubarakBurrowerThreatCapped(bot, burrower)` 5509, `GetAnubarakDragLeg` 5268, `YoggSaronWalkMakingProgress` 2753) | Stays in its job query, in a per-bot sub-store reached through `Mine(self)`. Not shared state. |
| **First-asked clock** (shared, started when a guard first asks, e.g. `IsMimironTankDragReady` 1844-1859) | Tick, behind the asking guard. |
| **Memo** (cache of a pure function of state and world) | `thread_local`, keyed by (instance, ms), outside the store. No `mutable`, no `const_cast`. |
| **Action claim** (`Claim…`/`Release…`/`Note…`) | Named setter in `State.cpp`, called at commit time. A setter that invalidates an election re-runs it itself (`TrackAnubarakGripCast` 8029). Setters never call the refresh (8025, 9300 do today). |
| **Script event** (`UldBotScripts.cpp:137,157`, `ICCScripts.cpp:113-128`) | Named `On…` setter. |
| **Gate memo** (`ToCEncounterGate.cpp:190-216`, `RaidEncounter.cpp:317-337`) | Exempt. |
| **Raid-level writer** (ToC `FactionChampionsTakePullRequest`, `UpdateToCStagingPark`) | Stays in the strategy's `OnTick`, ungated, after the definition loop. |

Rules every tick follows:
- The first line is the cheap live test, the pattern at `ToCHelpers_Anubarak.cpp:1734`. Between pulls every gate not
  yet killed is open.
- A tick never changes strategies. `Engine::addStrategy` re-inits the map being looped (`Engine.cpp:457-471`), so
  Thorim's `ChangeStrategy("+follow master")` stays an action while its state reset moves to the tick.

The read accessor returns null unless the encounter is live and the state fresh: it copies the lazy writer's liveness
check and carries a freshness stamp, as `CorpseInSlimePool` does (Jormungars 2863). A plain `Find` would hand
staging (`GetAnubarakTankPatch` 4830 → static stands 4921-4927) the last pull's state.

Every reader outside the boss folder must work on stale or missing state. Build that list by grep, including:
- dead-engine readers, which never tick (`GenericTriggers.cpp:302,306`, `PlayerbotAI.cpp:1947-1948`)
- `UldValueContext.h`
- `RSMultipliers.cpp:17`
- `UldStrategy.cpp:16-26`
- `ICCSeams.cpp`
- `ToCStagingHelpers.cpp:618-645`

Enforcement:
- The compiler enforces const reads.
- pblint fails any other file that includes `*StateWrite.h`, and any `mutable` or `const_cast` in a boss folder.
- Setter call sites are checked by review.

## Phase 0: preconditions

1. Window 53b's lanes are merged (lane `rt/polish-anub-arak-r6` already is; HEAD `683e55864`).
2. The loop is paused with no lane open.
3. Check: no `rt/*` branch is ahead of Custom under `src/Ai/Raid/{Uld,ToC,ICC}`, and no worktree under
   `build-toc-wt/` or `build-icc-wt/` is dirty. PR branches and `backup/*` are expected to be ahead; ignore them.

## Phase 1: folder move (B), one commit per raid, inside the pause

Pure `git mv`: basenames and contents unchanged, so renames pass `merge-lane.sh`. The same commit fixes what the move
breaks:

- **`tools/botobs`:**
  - `tests/test_toc_naming.py:30-32` and `tests/test_icc_naming.py:31-32` → `rglob("<Raid>Definition_*.cpp")`
  - `CHAMPIONS_HEADER` in `test_faction_champions.py:31`, `test_trial_of_the_crusader.py:29`, `test_toc_naming.py:31`
  - `bosses/anub_arak.py` `KITE_PLANNER_HEADER` (around line 8833)
  - `bosses/algalon.py:123`; also make `algalon_source()` raise instead of returning `""`
- **`tools/nativetest/*_test.cpp:7`:** includes in the 4 tests. The kite planner and pursuit headers stay in one
  folder.
- **Docs:**
  - Paths in the permanent docs: 32 files under `docs/raids`, `docs/engine`, `docs/systems`.
  - The ICC boss docs' `Code:` lines become `src/Ai/Raid/ICC/<Folder>/`.
  - Rewrite the layout sections of `docs/raids/README.md` and the three raid READMEs. Also fix the stale umbrella
    names (`ToC README:186-188`, `ICC README:51`).
  - Live plan rules only: `icc-rebuild.PLAN.md:177,209` and `raid-test-runs.PLAN.md:177-182`. Add a note that older
    file:line refs point at `<move commit>^` (precedent `raid-test-runs.PLAN.md:309`).
- **Outside the repo:**
  - `raid-boss-strategy-recipe/SKILL.md:32-39`
  - memory files `raid-findings-doc-location.md`, `ulduar-hardmode-detection.md`, `icc-rebuild-orchestration.md`
  - `build-toc-wt/perf/_pmon/run3/compare.py:198`
- **Process:** doc and skill edits run through `/compact-docs-writer` and `/compact-skill-creator` first.

## Phase 2: faces, conventions and tooling (inside the same pause, behaviour-neutral)

- **Faces.** Create every `<Raid><Stem>.h` as a forwarding header now, and point all cross-folder includers at it
  once:
  - `ICCSeams.cpp:10-20`
  - `UldStrategy.cpp:10-13`
  - `UldValueContext.h`
  - `ToCRaidStrategy.cpp`
  - `ToCResistAuraHelpers.cpp:4-6`
  - `GenericTriggers.cpp:27-28`
  - `RSMultipliers.cpp:17`
  - `Build*Contexts.cpp`

  Boss lanes then touch only their own folder plus `<Raid>Definitions.h` and umbrella headers.
- **ToC tick loop.** `ToCRaidStrategy.cpp:9` `OnTick` loops over `ToCEncounterDefinitions()` first, before the
  `_legacyRtiChecked` early return. `FactionChampionsTakePullRequest` and `UpdateToCStagingPark` follow it, unchanged
  and ungated, and the RaidWide definitions stay last.

  This is neutral: `EncounterDefinition::OnTick` checks `_tick` before reading the gate (`RaidEncounter.cpp:688-692`).
  Each ToC 3b that adds a tick moves its gate's first read earlier in the pass; recheck that per
  `docs/engine/raid-mechanics-lessons.md:492-495`.
- **pmon.** Add a scope per definition tick (`RaidEncounter.cpp:688-692`), so the loop's measurements see work moved
  out of triggers.
- **pblint:**
  - Namespace: every free function in a boss folder sits inside that boss's namespace. This rules out link-time name
    collisions, since pb-check stops before the link step.
  - Size, raid `.cpp` and `.h`: over 1,500 lines warns. Growing a file already over 3,000 lines (compared with the
    merge-base with Custom) fails. Brains still waiting for their 3a are listed as warn-only, and each 3a removes its
    entry.
  - Include guards: unique (no basename rule).
  - The `StateWrite.h` and `mutable`/`const_cast` rules from Boss shape.
- **`merge-lane.sh`:**
  - Run pblint against the merge-base.
  - Comment check: fail on added comment lines whose normalized text isn't among the lane's removed comment lines.
    The license header is exempt.
- **`pb-check`:**
  - Run the botobs naming tests when `src/Ai/Raid/**` changes.
  - Pass changed headers too, so out-of-raid includers compile.
- **`raidobs/probes.py` `declared_keys`:** make it independent of file order. Resolve the `yogg.beaconstage` holder/
  event conflict (`YoggSaronActions.cpp:1829` vs `UldEncounter_YoggSaron.cpp:5617`).
- **`docs/raids/README.md`:** a new "Boss folder shape" section (table, write-path classes, tick rules). Fix the
  passages this plan contradicts:
  - :408-409, static store in the boss `.cpp`
  - :120, "not migrated, by choice: deeper Mimiron and Thorim modules"
  - :52-57, tick only does housekeeping
  - :44-45 and :440, per-layer paths

  Update the recipe skill to match.

## Phase 3: per boss, 3a split then 3b writes (two commits per stem folder)

**3a split, behaviour-neutral.** Carve the brain, and the decision logic in action and trigger files, into State,
Tick and jobs, moving bodies verbatim. Lazy writes stay where they are, and there is no `StateWrite.h` yet.
Duplicate movement-booking helpers fold into one only where the copies are identical. Checks:
- A line-multiset script: the normalized lines of the old files equal those of the new files, except includes,
  declarations, namespace lines and removed `static`.
- The (key, kind) inventory of RaidObs probe keys is unchanged.
- No namespace-scope dynamic initializer (e.g. `CHAMPION_ENTRY_SET`, `ToCEncounterGate.cpp:74`) is used during
  another file's dynamic initialization.
- `ULDUAR_ALGALON_RING_SLOTS` and its row comments go to the file `algalon.py` points at.

**3b writes, behaviour change.**
1. Switch every reader to the const accessor first; the compile errors are the write-path inventory.
2. Classify each write path per the table and move it.
3. Add `StateWrite.h`, and `e.Tick` for ToC definitions.

Starting inventories from the exploration:
- **Anubarak:**
  - `ReadPhase` 1731 (per-ms memo, about 55 query callers, incl. `LatchesFor` 1884)
  - elections `ResolveDuties` 7890 (consumer guard: ranged dps, 7911-7913), `RefreshColdHeals` 7145 (behind
    `AnubarakSwarmHealing`), `DeriveProtection` 4051, `DeriveEscort` 8386, `DeriveFreedom` 8434, `BurrowerOwners` 4201,
    `PlanKite` 2832, `ReadKiteStage` 2897, `BehindWindow` 8840, `GetAnubarakShadowStrikeDuty` 9487
  - action setters 9298, 8023, 5391
- **Yogg-Saron:**
  - `YoggSaronPortalWaveState` 899, `YoggSaronPortalPlan` 1094, `YoggSaronBeaconDragGuardian` 1689
  - also 2206, 2567, 3940, 3152/3223, 5086
- **Algalon:**
  - `GetAlgalonShelter` 4593, `GetAlgalonHandlerConstellation` 4807, `GetAlgalonKiteSpot` 5172, `DropKite` 5014,
    `AlgalonBoostHideRun` 4522
  - the state struct leaves the public header
- **Thorim:**
  - `GetThorimSquad` 2416, `TickRunicSmash` 1279 (via queries), `RingSlotBearing` 1242, `TryGetThorimPhase2Spot` 3045,
    `ThorimChainWaitDue` 947
  - the wipe reset `ResetThorimEncounterState` 3998 moves from the action node to the tick
  - update `raid-mechanics-lessons.md:160-170`
- **Mimiron:** the side-effect multipliers (`MimironFightStateFor` 1849); update `raid-mechanics-lessons.md:648-649`.
- **Ignis:** no tick today; `GetIgnisDrivenConstruct` 182, `GetIgnisMainTankPosition` 336.
- **ICC:**
  - LK-late action setters 2110, 2169, 2198
  - Marrowgar lazy scans `ReadSpikes` 699, `ScanColdflame` 623
  - delete the unused LK fields at `ICCScripts.h:89-97`

This plan runs no live pulls. The polish loop retests every boss once the last lane merges. ICC has no
loop harness, so its 3b is checked only statically. Record that as a known gap in the ICC README for the user's ICC
rework.

**Order and execution:**
1. Pilots, one after another, in this session. Each sets part of the template:
   - ICC Marrowgar: mechanics
   - ICC Sindragosa: a folder with several definitions and gates
   - ToC Jaraxxus: the first ToC tick
2. Freeze the write-path classes into `docs/raids/README.md`.
3. About 8 waves of about 4 parallel worktree lanes, run as a workflow. Each wave launches only on the user's "go".
   - Each lane is one stem folder: a lead and one fresh reviewer, with 3a and 3b as two commits merged together
     through `merge-lane.sh`, one lane at a time.
   - Wave order: Anub'arak, Yogg-Saron, Algalon, Thorim, FC Defence, Lich King (+Late), Mimiron, Jormungars, Iron
     Assembly, then the remaining bosses.
4. Once the last lane merges, hand the user a prompt that resumes the loop on the new layout.

Link errors are caught by the pblint namespace rule and the line-multiset check. Whatever slips through shows up in
the loop's next `build.sh` run. Because lanes merge one at a time, a failed build points at one lane, and that lane is
fixed before the next merge.

## Phase 3c: subfolders, one move pass after the last lane merges

Rule, from the file name without extension, in split folders (not `Shared/`, `RaidWide/`):
1. **Stem level.** A file whose name starts with an extra definition stem (the `*Definition.cpp` prefixes
   `folder_names` builds, longest match) goes to `<Folder>/<Stem>/`. The main stem and stems without a definition
   (`SindragosaAdds`, `LichKingLate`) stay at the folder level.
2. **Role level, inside each stem level.** The face and `*Definition.cpp` stay; `*State`, `*StateWrite` and
   `*Tick*` go to `State/`; `*Actions`, `*Triggers` and `*Multipliers` to `Classes/`; the rest (jobs, `Common`,
   planners) to `Jobs/`.

An `.h`/`.cpp` pair always lands together: pb-check pairs a header with the `.cpp` in its own directory.

One commit, tooling first:
- pblint: `_split_folder` and `folder_names` glob recursively (flat globs silently skip a moved folder's checks or
  turn extra stems' names into false `boss-namespace` errors). A `boss-layout` check (every file where the rule
  puts it, no quoted include with `/` under `src/Ai/Raid`) with a test in `tools/botobs/tests/` that patches
  `pblint.SRC` and `REPO` and clears the lru-cached helpers.
- `git mv` by a script that imports the rule from pblint.
- Docs: `docs/raids/README.md` "Boss folder shape" (rule, pblint list), the ToC and ICC README stem lines, the
  `faction-champions.md` path, the `raid-boss-strategy-recipe` skill (definition location), and the
  `raid-test-runs.PLAN.md` note that older `file:line` refs point at `<move>^`.
- Checks: `movecheck.py` 0/0 per folder, `git diff -M --stat` only 100% renames, pb-check, pblint over
  `src/Ai/Raid`. The new include directories cost one full modules rebuild.

## Phase 3d: shared ICC helpers, after the last lane merges

Helpers ICC folders copied into their own namespaces (`IsTankPlayer`, `IsDutyBot`, `MembersOnMap`, `NoteDerived`,
`IccInstance`) move once into `ICC/Shared/ICCSharedHelpers.{h,cpp}`: identical bodies only, a differing copy stays
in its folder.

## Phase 4: close-out

- Fold durable content into `docs/raids/README.md` and the raid READMEs, and delete this plan.
- Remove the warn-only size entries; none should remain.
- Re-export both upstream drafts from Custom with their original p3 export steps (RaidObs strip and adaptations, in
  `docs/plans/ulduar-upstream-pr/` and `docs/plans/toc-upstream-pr/`), not as delta syncs. Update the layout paragraphs
  of both PR texts. Pushing, and the PR wording, each need the user's explicit go.

## Verification (every commit)

- Run `~/.claude/scripts/pb-check` over every changed path plus `src/Ai/Raid/<Raid>`, `tools/botobs` and
  `tools/nativetest`.
- A split passes all `.cpp` of the raid plus changed headers. Expect `INCOMPLETE`, then rerun with
  `PB_MAX_FANOUT=all`.
- Phase 1: `git diff -M --stat` shows only 100% renames under `src/`, and the probe (key, kind) inventory is unchanged.
- 3a and 3b: also the checks listed under Phase 3.
- No live pulls and no throwaway builds. The loop's standing build is the link check. After Phase 1 that build
  recompiles the whole modules target, because the include list changes.

# Lane t-tests: unattended pulls for the Naxxramas bosses

Lets the runner in `tools/raidtest/` pull all 15 Naxxramas bosses through mod-dungeon-clear (DC, `modules/mod-dungeon-clear`, its own
repo, whose `CLAUDE.md` binds you there). How rows, pools and windows work: `docs/systems/raid-test-runs.md`. Closest
example, both repos: the Ruby Sanctum rows (`git show 452e44e` in DC, `git show aa213e39a` here) and
`docs/plans/rs-rebuild/rs-tests.PLAN.md`. [naxx-rebuild.PLAN.md](naxx-rebuild.PLAN.md) binds you: facts, naming contract, lane rules.

## Build

1. **A parent row** `naxx` (map 533) and one scenario row a boss, `naxx-<boss>`, for 10N and 25N, in
   `src/TestRun/DcTestDungeonRegistry.cpp`. The test there that expects no `naxxramas` row stays true.
2. **Per row**, each with its evidence:
   - the drop point, which is also the revive point: outside the boss's pull range, inside his closed door where he has
     one, on the floor and with a direct path, checked with navprobe;
   - what has to be true before he can be pulled: doors, earlier bosses (`preDone`), trash that would join
     (`preDespawn`), an intro (Kel'Thuzad), Thaddius's Stalagg and Feugen, the Four Horsemen's four targets, Gothik's gate,
     Razuvious's Understudies and Obedience Crystals (10N and 25N differ), Sapphiron's arrival;
   - the start step: who gets pulled and by whom;
   - what a wipe leaves behind that the next pull would meet, and what the server clears by itself;
   - the comp per size: tanks, healers, classes a tactic cannot do without. 25N Razuvious needs two priests.
3. **The runner:** raid key `naxx` in `tools/raidtest/` (`dc.py`, `pools.py`, `DEFAULT_DIFF` 25n), using the pools the plan's decisions
   name, and its tests. Existing pools of another raid need a mapping, since pool names start with the raid's key.
4. **First window:** `docs/plans/naxx-rebuild/first-window.jobs.json`: every boss at 25N and at 10N on three rosters, one of each
   design, `cap` 2.

Read what the instance script does from the copy in `modules/mod-individual-progression/src/naxx40Scripts/`, for the reason under
"Facts" in the plan. The boss scripts are the core's.

## Where and how

DC work in `build-toc-wt/nx-dc-tests` on `nx/dc-tests`, branched from DC's `Custom`; work here in `build-toc-wt/nx-t-tests` on
`nx/t-tests`. DC cannot be compiled whole outside the server build: run its scenario row tests on their own, as the Ruby
Sanctum lane did, and list what only the build can show. Python tests and `pb-check` here.

Commits as in `s-split.PLAN.md` § Close, one set per repo.

Report: the table of rows with evidence, what could not be checked before a pull, and the steps the orchestrator runs
(build, pools, window).

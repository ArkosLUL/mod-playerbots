# Obsidian Sanctum rebuild to the Ulduar/ToC/ICC conventions, with RaidObs

## Status

Phases 0-6 done on `os/rebuild` (worktree `build-toc-wt/os-rebuild`) and merged into `Custom` as
`44f2ef65b`; the fresh review's fixes are `0b36b330e`. Not built or pulled yet: the next worldserver
build needs a CMake re-run (new folders `OS/Sartharion`, `OS/Drakes`, `OS/Shared`, `OS/RaidWide`).
Phase 7 started 2026-11-29: the runner knows raid `os`, and each fight has a polish log and a row in
`raid-test-runs.PLAN.md` § Bosses. DC's rows are DC `45779a3` on `local/wrath-raid-tests` (parent
`os`, scenarios `os-sartharion`, `os-tenebron`, `os-shadron`, `os-vesperon`, map 615 in the gear
tiers' WotLK set, gtests), uncompiled until the next rebuild. Drops are navprobed on the bot filter: the
Sartharion drop reaches the drag corner, each drake drop reaches its perch's portal, and each drake
reaches its drop on the creature filter. The user handed the windows to the polish loop: a smoke window
first (each fight at 25n on one pool per design, `os1`-`os12`, traces read with
`postmortem.py --verify --probes --coverage`), then OS joins its boss groups. Left here: once the done
rule holds, fold this plan into the OS docs and delete `docs/plans/os-rebuild/`.
Built differently from the plan: no off-tank `BetweenPulls` parking (his gate is closed before the
pull, and Tenebron's tank spot is 12 yd from Sartharion); the fissure dodge keeps its axis-ordered
candidates; unit searches stay per bot, memoised (phase-filtered grid searches); `ValidateFloorPoint`
not used (it cannot reject a point, the dodges must).

## Context

`src/Ai/Raid/OS/` (Sartharion, map 615, ~3,000 lines, strategy key `wotlk-os`) was last reworked
2026-07..09, before the boss-folder shape, direct targeting, the shared `Raid*` building blocks and the
43 conventions (`docs/plans/icc-rebuild/icc-rebuild.PLAN.md` § Conventions) existed. It already runs
on an encounter definition and writes `sartharion.*` RaidObs probes (commit `694efe5e2`), but:

- **Layout**: flat raid folder (`Definition/`, `Action/`, `Util/`), raid-wide `OsHelpers` namespace,
  three trigger-name prefixes (`os …`, `sartharion …`, bare `twilight portal …`), 13 Blocks + 4
  multipliers all named `"sartharion"` (veto credits unreadable), rows without `Name` on two classes.
- **State**: `RaidInstanceState` used with `For()` only; writes happen inside queries (`StateFor`
  stamps clocks, portal squad elected on first query, burst/tank-cooldown latches set from a
  multiplier/trigger, drag latches from an action); no `Find` accessor, no `OnFightEnd`;
  `state = EncounterState();` (`OSEncounter.cpp:57`) resets ObsValues by struct copy, so traces never
  hear a latch's opening 0.
- **Shared layer not used**: own targeting (`PriorityTarget` + always-true `sartharion dps`, no human
  skull, pets by hand) instead of `RaidDirectAttackAction`; own burst multiplier instead of
  `RaidBurstWindowMultiplier`; no `RaidOpener` (the doc's open gap "melee DPS have no post-pull hold");
  no `CallHumanTankDefensive`; own taunt (`TauntSpellFor`), own fissure candidates, own floor check,
  per-bot grid searches every tick (`GetSartharion` 200 yd, `ClassifyTsunamiWave`, drake/fissure finds).
- **Movement**: blanket Blocks on `GENERIC_MOVERS`/`FORMATION_MOVERS`, no `OwnMovement`/`Mover` rows.
- **Humans hold duties**: human healers fill portal-squad slots, human hunters take Tranquilizing Shot
  slots, `PlatformEyes` borrows humans.
- **Solo drakes unsupported**: a drake pulled alone (boss states 1-3) has no definition; only the
  ungated `sartharion dps` and `twilight portal exit` run. Solo Shadron casts Gift of Twilight 57835
  (aura 38 damage immunity, all schools) until his Disciple in the realm dies, and portal entry is gated
  on Sartharion, so **bots can never kill Shadron alone**; 0/1/2-drake Sartharion is impossible.
- **RaidObs tooling missing**: no `OS_PREFIXES` in `tools/botobs/raidobs/encounter.py`, no
  `tools/botobs/bosses/sartharion.py` reader or test; `sartharion.defensive` is invisible to
  `declared_keys()` (key passed through `NextTankDefensive`).
- **No live verification**: no `615_*` trace on disk; the unattended test loop knows only Ulduar/ToC.
- No cheats exist in OS (grep clean); keep it that way.

Outcome: OS on the boss-folder shape and the 43 conventions, all four encounters (Sartharion with 0-3
drakes, Tenebron, Shadron, Vesperon solo) playable by bots at 10 and 25, fully traced and readable,
and polished in the test loop.

## Decisions (user, 2026-11-29)

- All three solo drake fights get their own encounter.
- OS joins the unattended raid test loop as the last phase; windows start only on the user's go.
- Two tanks stay required (no DPS off-tank fallback); the doc records why (Power of Shadron 58105 on a
  landed drake against a DPS-geared bot). One log line per pull, as today.
- Work in worktree `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/os-rebuild` on branch
  `os/rebuild` (from `Custom`); one commit per finished phase (each green on pb-check); one `--no-ff`
  merge into `Custom` at the end of phase 6. No push, amend, rebase or force.
- Standing rules that apply: humans hold no duties and a player's skull wins; no raid icons/`rti`;
  tanks use defensives every boss (both tanks); one code path for 10/25 (map 615 has no heroic
  difficulty; "normal + heroic" here means 10 and 25 with 0-3 drakes); the core script decides
  mechanics, guides decide tactics, the script wins a conflict; shared `src/Ai/Raid/Raid*` files stay
  unchanged unless the user approves a change; no code comments except one-line hazard warnings.

## Naming contract (fix before coding, list in the raid README's boss table)

| Encounter | Boss state (`obsidian_sanctum.h`) | Trace slug | Trigger prefix | Note prefix |
|---|---|---|---|---|
| Sartharion (drakes as adds) | 0 `DATA_SARTHARION` | `sartharion` | `sartharion ` | `sartharion.` (existing keys kept) |
| Tenebron alone | 1 | `tenebron` | `tenebron ` | `tenebron.` |
| Vesperon alone | 2 | `vesperon` | `vesperon ` | `vesperon.` |
| Shadron alone | 3 | `shadron` | `shadron ` | `shadron.` |
| Raid-wide (opener, burst) | — | — | `os ` | `os.` |

A node several encounters use is built once per encounter under that encounter's prefix (explicit-name
`Node("trig", …, "act", …, prio)` rows), so coverage attributes it. No prefix is a prefix of another.

## Target layout

Read `docs/raids/README.md` § "Boss folder shape" and copy `src/Ai/Raid/Uld/Vezax/` (Ulduar) and
`src/Ai/Raid/ICC/Marrowgar/` (ICC) file for file.

- `src/Ai/Raid/OS/Sartharion/`: `SartharionDefinition.cpp`, face `Sartharion.h`,
  `Classes/Sartharion{Actions,Triggers,Multipliers}.{h,cpp}`, `Jobs/` (Tanks, Corridors/Tsunami, Realm,
  Targets, Melee, Holds, Defensives, Burst, Common), `State/Sartharion{State,StateWrite}.h`,
  `State/SartharionState.cpp`, `State/SartharionTick.cpp`; namespace `OsSartharion`.
- `src/Ai/Raid/OS/Drakes/`: the three solo definitions as stems (`Tenebron`, `Shadron`, `Vesperon`,
  placed where pblint `boss-layout` puts extra stems), sharing a `Drakes` State/Tick and jobs;
  namespace `OsDrakes`.
- `src/Ai/Raid/OS/Shared/`: what no encounter owns but several use: raid data (map id, platform floor
  bands, Range Marker, room boxes), floor/marker clamps, Twilight Realm/portal logic, Shadow Fissure
  dodge, drake landing/rear geometry. Boss ids live in their boss folders (README G27).
- Root: `OSStrategy.{h,cpp}` walking `OsEncounterDefinitions()` (ticks, nodes, multipliers, then
  `os burst window` last, like `ICCStrategy.cpp:47`), `OSDefinitions.h`, contexts looping
  `RegisterTriggers/RegisterActions` like `UldTriggerContext.h`, thin umbrella headers.
- Add `"OS"` to `SHAPE_RAIDS` in `tools/pblint/pblint.py:823` so `boss-shape`/`boss-layout`/
  `boss-namespace`/`file-size` cover it.
- Docs: `docs/raids/obsidian-sanctum.md` becomes `docs/raids/obsidian-sanctum/README.md` (boss table
  with the naming contract, trigger names, cheat table "none", code layout, per-instance state,
  raid-wide keys), `sartharion.md`, `drakes.md` (a section per drake). Fix every inbound link
  (`grep -rn obsidian-sanctum.md docs`: pitfalls, raid-mechanics-lessons, observability,
  consumables-and-burst, raids/README, vault-of-archavon, ulduar/mimiron).

## Phases

Each phase ends with one `pb-check` over every path changed so far (from the worktree:
`PB_REPO=<worktree> ~/.claude/scripts/pb-check <paths> src/Ai/Raid/OS src/Ai/Raid/RaidStrategyContext.h src/Bot/PlayerbotAI.cpp`;
if pblint fails with "Argument list too long", run `python -I tools/pblint/pblint.py src/Ai/Raid`),
then a commit of exactly that phase's files (subject ≤72 chars, `type(Raid/OS): …`). Load the
`raid-boss-strategy-recipe` skill before code, and run `/compact-docs-writer` before writing any
`docs/` file (standing approval in `CLAUDE.local.md`). Never start/stop Docker containers or call SOAP
outside phase 7.

### 0. Setup
`git worktree add -b os/rebuild <core>/build-toc-wt/os-rebuild Custom` (from the module repo). Copy
this plan to `docs/plans/os-rebuild/os-rebuild.PLAN.md` in the worktree; commit.

### 1. Research and mechanics tables (docs only)
- Guides: add `tools/guides/sources/os.json` (slugs `sartharion`, `tenebron`, `shadron`, `vesperon`,
  overview; Warcraft Tavern `wt25` + `wt10` URLs, found via the tool's fetch, never another route;
  `instant-carry` overview); cache `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/_guides-os`;
  `fetch` then `convert` per `docs/systems/guide-sources.md` (add the `os` row there). Wowhead only if
  the user saves pages into the cache's `wowhead/`.
- Per encounter, from `src/server/scripts/Northrend/ChamberOfAspects/ObsidianSanctum/` (re-read after
  core `758144d7d`, `3dc20601b`), the DBC CSVs (`modules/mod-spell-tweaks/data/dbc-reference/`),
  `spelldifficulty.reference.csv` and `acore_world` (memory: mysqlsh creds): a mechanics table with
  every ability at 10N/25N (ids, timers, radii, the guide's answer, the bot's answer or gap). Solo drakes
  differ from called drakes: `isCalledBySartharion` branches (Disciple vs Acolyte, Gift 57835 on Shadron
  himself vs 58766 on Sartharion, Twilight Torment 57935 vs 58835, egg positions
  `TenebronEggsPos[0]`), where a solo drake engages and fights, whether it patrols.
- Navprobe every new stand (solo drake tank spots, raid spots, portal walk) with `los`, using the
  `azerothcore-wotlk-pb_ac-client-data` volume (CLAUDE.md, `docs/engine/pitfalls.md`).
- Verify the claim that `Creature::GetEntry()` keeps the base entry on 25-man (core `Creature.cpp`), so
  the `…H` entry ids in `OSData.h` are dead; drop them in phase 2 if confirmed.
- Write the split doc tree with mechanics tables, decisions (with source) and "Targets for the next
  pull" (25 first). Commit.

### 2. Restructure, behaviour-preserving
- Move files into the target layout; rename namespaces; one `Name` constexpr per row class (add to
  `SartharionDpsTrigger`, `TwilightPortalExitTrigger`); rename triggers/actions to the contract
  prefixes; give every rule, Exclusive and multiplier a unique descriptive name.
- State per README § "Per-instance state" / G24: `static RaidInstanceState<SartharionEncounterState>`
  in `SartharionState.cpp`, `extern` in `SartharionStateWrite.h`, const `SartharionStateOf` accessor
  (`Find`, null unless live and fresh), named setters. Move every write into `TickSartharion`: clock
  stamps, portal-squad election, burst and tank-cooldown latches, drag latches (the action requests,
  the tick latches); per-tick unit scans (Sartharion, landed/inbound drakes, tsunamis, fissures,
  blazes, acolytes, eggs) done once in the tick and read from state (convention 33). Keep
  `SartharionSnapshotFor` semantics. `e.OnFightEnd(ResetSartharionEncounter)`; resets emit (assign each
  ObsValue/ObsGuidSet explicitly, never struct-copy; latches assigned every pass so a trace hears its
  opening value, `observability.md` "assign it every pass").
- Contexts and strategy walk the definition list. Delete `OSHelpers.h` and old `creators[]` entries
  (pblint `definition-rows`).
- No behaviour change: diff the node ladder (names aside), priorities, rule sets and multiplier order
  against the old code. Commit.

### 3. Sartharion on the shared layer (behaviour changes)
- **Targeting**: one resolver (`Jobs/SartharionTargets`) per role, `GetRaidHumanSkull` first, every
  branch an in-combat unit; action on `RaidDirectAttackAction` (`src/Ai/Raid/RaidDirectTargeting.h`),
  pet commanded before the early return; trigger fires only when the bot's victim or its pet is off the
  pick; `OwnTargeting` predicate "resolver returns a unit"; the ungated `sartharion dps` node goes
  (solo drakes get their own in phase 4).
- **Opener**: `RaidOpenerConfig OS_OPENER{OS_MAP_ID, "os.opener", …}` like `ICC/Shared/ICCSeams.h:40`,
  closing the "melee DPS have no post-pull hold" gap; keep the main tank's 5 s drag dwell intact.
- **Burst**: `RaidBurstWindowMultiplier(botAI, "os burst window", &OsLiveBurstWindow)` at the root,
  window function = today's latch (Shadron landed or gone, no 58766 on Sartharion, enrage backstop),
  lust allowed in the same window; register names in `IsBurstCooldownAction` if any are new.
- **Defensives**: keep `NextTankDefensive` for the main tank; add the off-tank's window on landed drakes
  (Power of Shadron peaks, low health) with class nodes held via `IsHeldTankDefensive`; a human tank in
  either seat gets `CallHumanTankDefensive(…, "sartharion.humancall")` (example
  `ICC/Marrowgar/State/MarrowgarTick.cpp:260`).
- **Taunts** via `CastClassTaunt`/`ClassTauntReady` (`src/Util/EncounterHelpers.h`), skip taunt DR 3.
- **Movement**: replace blanket generic/formation-mover Blocks with `OwnMovement` + `EncounterRow::Mover`
  rows per hold/dodge; block `reach melee`/`reach spell` by name, never `ReachTargetAction` whole; keep
  the specific Blocks the doc justifies (move random, run away, flee, blink back, disengage, avoid aoe,
  collision, enemy contact, caster form for tanks, mount); `Block` spell movers. Off-tank pre-pull
  parking becomes a `BetweenPulls` Mover row. Default `LiveMultiplier`; plain `Multiplier` only where it
  must act between pulls.
- **Fissure dodge** through `FindNearestPositionClearOfHazards` with clearance = 5.5 + tolerance +
  margin, keeping the per-role axis order (main tank Y only between waves, none under a wave; off-tank Y
  first; others X first) via its candidate set; if it can't express that, keep the candidates and record
  why in `sartharion.md`. Floor checks via `ValidateFloorPoint` where equivalent.
- **Humans hold no duties**: portal squad, Tranquilizing Shot slots and `PlatformEyes` from duty bots
  only (`IsDutyBot` as ICC uses it); `IsRaidDpsBot` for DPS roles.
- Run `pblint --spell-difficulty`; remap any id that is in `spelldifficulty` at its call site.
- New probes (literal keys at the call site): `sartharion.target` per resolver branch,
  `sartharion.humancall`, opener via its config key. Commit.

### 4. Solo drake encounters
- Three definitions in `OS/Drakes/`, each `BossStateGate` on its boss id with its trace slug, sharing the
  `Drakes` state/tick and `Shared/` jobs: tank spot and facing (breath away from the raid), raid stand,
  Shadow Fissure dodge, rear melee, resolver with skull override, tank defensives, opener/burst windows.
- Realm: Shadron and Vesperon pulls send a duty-bot squad (DPS + healers, never the main tank) into the
  portal to kill the Disciple (Shadron: lifts 57835 immunity, so burst waits for it; Vesperon: lifts
  Twilight Torment 57935); Tenebron per the guide (eggs/whelps), decided in phase 1's doc. Reuse the
  realm logic Sartharion uses (re-entry normal, refcounted portal, `PlatformEyes`).
- Probes: `<drake>.target`, `<drake>.realm`, `<drake>.squad`, `<drake>.defensive`, burst latch. Commit.

### 5. RaidObs tooling
- `encounter.py`: `OS_PREFIXES` (contract prefixes → slug, `os ` → raid-wide) added to
  `node_encounter`'s tuple; `NOTE_PREFIXES` only if a prefix isn't derivable; no `BOSS_ALIASES` (solo
  drakes are their own fights). Update `observability.md` tables if they list per-raid rows.
- `tools/botobs/tests/test_os_naming.py` on `test_icc_naming.py`'s model (every registered trigger has an
  owner; parse the new file names and explicit-name rows).
- Readers `tools/botobs/bosses/sartharion.py`, plus `tenebron.py`, `shadron.py`, `vesperon.py` (shared
  views in `obsidian_sanctum.py`, like `icecrown_citadel.py`), on `onyxia.py`'s skeleton: banner refuses
  another encounter's trace; `PROBE_KEYS` includes `sartharion.defensive`; sections for waves/corridors
  (from `haz` rows + `sartharion.wave`/`.corridor`), drag, off-tank and drakes, realm/squad, targets,
  burst/opener, defensives, deaths; a `--summary` the test loop's done rule can read. Tests per reader
  like `test_onyxia.py` (synthetic pulls, probe-missing line, every section prints, `EveryView` on
  `fixtures/full-v13.ndjson`).
- Each boss doc ends with "What a trace answers" (keys + reader flags). Commit.

### 6. Review, docs fold, merge
- One fresh `general-purpose` reviewer over `git diff Custom...os/rebuild` (given the code and the
  conventions file, not this session's conclusions); fix its bugs and minors here.
- Fold the durable content into the boss docs (decisions, traps, gaps; drop retired ones such as the
  doc's "melee DPS have no post-pull hold" once built). Commit.
- Merge: `git -C <module> merge --no-ff os/rebuild` into `Custom` (main checkout; check `git status`
  first, other sessions merge too). The user's rebuild needs a CMake re-run (files moved/added).

### 7. Test loop (server actions only on the user's go)
- DC lane in `modules/mod-dungeon-clear` (read its `CLAUDE.md`; branch `local/wrath-raid-tests`, no new
  branch; ask the user before its first commit): registry row for map 615 in
  `src/TestRun/DcTestDungeonRegistry.cpp` (level 80, entrance from `areatrigger_teleport` 5243), entry
  access in `DcDungeonAccess::GrantEntry`, scenarios `os-sartharion` (trash cleared, three drakes up)
  and `os-tenebron`/`os-shadron`/`os-vesperon` (one drake pulled alone); gtests under `t/`. Model on
  `docs/plans/raid-test-runs/a1-dc-raid-support.PLAN.md` and `j-dc-toc-stage-start.PLAN.md`.
- Runner: `"os"` in `tools/raidtest/dc.py` `RAIDS`, `pools.py` `POOLS_PER_RAID` (30) and
  `DEFAULT_DIFF` (`25n`), roster pools for map 615 via DC's roster setup (lane A3's pattern); tests in
  `tools/raidtest/tests/`.
- Add Sartharion and the drakes to `docs/plans/raid-test-runs/raid-test-runs.PLAN.md` § Bosses with a
  `polish/<slug>.md` log each; they join the loop's boss groups (`u-loop-speedup.PLAN.md` section D/E:
  done at 8 of 10 clean pulls per roster design, 25n first then the 10n check; Sartharion counted on the
  3-drake scenario). Polish lanes follow the loop's mechanics (`raid-polish-lane.js`).
- When the done rule holds: fold this plan into the OS docs and delete `docs/plans/os-rebuild/`; commit.

## Verification

- Per phase: `pb-check` green (strict clang++/g++ compile, pblint incl. the new OS shape checks,
  codestyle, botobs/raidtest Python suites, native tests); phase 2 also a node/rule/multiplier ladder
  diff showing no behaviour change.
- `python -I tools/pblint/pblint.py --spell-difficulty` clean for OS.
- `python -m unittest` over `tools/botobs/tests` (new readers, naming test) and `tools/raidtest/tests`.
- First live pulls (phase 7, user's go, after the user's rebuild with a CMake re-run):
  `postmortem.py <trace> --verify --probes --coverage` passes with no declared key silent; each reader
  runs every section on its own trace and refuses the others; trace files named `615_<inst>_<slug>_…`
  for all four slugs.
- Done: Sartharion 3-drake at 8 of 10 clean per roster design at 25n, then the 10n check; each solo
  drake killed clean at both sizes (Shadron proves the realm squad lifts 57835).

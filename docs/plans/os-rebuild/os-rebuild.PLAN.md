# Obsidian Sanctum: rebuild the strategy with half the code

## Context

`src/Ai/Raid/OS/` is 8,800 lines in 81 files. It plays well: with all three drakes up, 30 of 30
clean 25-man kills in window 208, and clean solo drakes at both sizes. But it grew round by round, so
the same work is written many times: a trigger decides something and its action decides it again, about
12 creature searches and 10 group loops are nearly identical, eight stand searches share one shape,
and the three solo drakes have three copies of one fight.

Goal: write it again from what we know now, with the **same play**, no more server time, and about
**half the code**: target 4,500 lines, limit 5,000. Keeping every behaviour comes before the line
count. I report the real number, also if it is missed, and don't squeeze code to reach it.

## Settled decisions (the user, 2026-12-25)

| Topic | Decision |
|---|---|
| Behaviours | Keep every one, also those no recorded pull needed |
| Trial for other raids | Yes. The row helpers stay in `OS/` but hold nothing specific to it; moving them to the shared code is decided after good pulls |
| Mistakes in the old code | Copy them first, list them, fix after the test pulls, one commit each. Only a crash or a read of freed memory is fixed at once and reported |
| Other OS work | None planned by the user, so the old code stays as it is |
| Branch | `rt/os-rebuild` in a worktree under `build-toc-wt/`, commits there |
| Merge | Before the test pulls, after checks and review, on the user's go, as one merge commit that one revert undoes. `tools/raidtest/build.sh` builds the main checkout, so the server cannot run an unmerged branch |
| Old results to compare with | The recorded ones and window 222 (25-man; planned for 220). No extra pulls of the old code for play |
| Good enough | 25-man at least 27 of 30 kills and median kill at most 4:15; 10-man at least 14 of 30; every solo drake pull a kill. If missed: find the cause and fix it; no cause found, ask about a revert |
| Server time | 10 raids with `pmon` on before the merge and 10 after, each on the user's go. The OS share must not rise |
| Code that needs a real player | Checked by reading only |
| Play improvement | "Fewer small steps" comes after the rewrite, as its own commit with its own pulls |

**Assumed:** upstream draft PR #3109, the shared raid framework and other raids are not part of this.

## Status

Steps 1 to 11 are done: merged into `Custom` as `494a75ef1` on 2026-12-25 and tested the same day, every limit
met. Step 12 is merged (`edda3c60f`): the four old mistakes are fixed, one commit each, and the "fewer small steps"
change is in. Its pulls run in window 225: Sartharion 30 at each size against the table below, Shadron and Vesperon 5 at
each size for the portal fix. The row helpers moved to `src/Ai/Raid/` since ([raid-rebuild](../raid-rebuild/raid-rebuild.PLAN.md)).
Watch in the pulls: back-and-forth walks of the melee (6.2 a pull between
`reach melee` and the flank, 5.0 with the landing, 3.2 with the drake rear), about 9 small healer walks a pull, and
whether melee now leave a living drake too early for the next landing.

| Fight | Limit | New code |
|---|---|---|
| Sartharion, 25-man | 27 of 30, median 4:15 | window 223: 30 of 30, median 3:53; the timing raids 10 of 10 |
| Sartharion, 10-man | 14 of 30 | 28 of 30, median 6:29 |
| Each solo drake, 25-man and 10-man | every pull a kill | 60 of 60, no deaths |
| OS rows' share of `updateAiTotalTime` | 6.15% (old code) | 5.77%: triggers 3.70, multipliers 1.28, actions 0.79 |

- The old code (build `9e5afc2f4`) made 54 of 54 at 25-man in window 222, median 4:12 with 2 to 3 s freezes in
  most pulls, and 10 of 10 on a quiet server, median 3:53. So the rewrite did not make 25-man kills faster.
- The new code's build also stops summons from taking the boss's level in mod-dungeon-scale, which takes 3 to
  10% health off his adds. The 10-man gain (old builds: 14 to 18 of 30) is not proof for the rewrite.
- Both 10-man wipes began with a tank's death at about 3:00 (`615_220_sartharion_1798210596`,
  `615_221_sartharion_1798210606`); why the tanks died was not read.
- Every OS row that ran before still runs. Fissure dodges, melee time in reach, realm trips and bots sent back
  and forth by two movers are no worse in the traces.
- Dumps and reports: `build-toc-wt/perf/_pmon/os-before`, `os-after`, `os-pulls`.

The new code is 5,807 lines in 46 files (old: 8,797 in 81), so the 5,000 limit is missed. About 690 of those
lines are licence headers, includes and guards, 960 are blank.

The script comparison (step 6) found every row, rule, multiplier, priority, order and note text equal.
The reviewer (step 7) found no lost behaviour; the two small differences and the extra work per bot they
found are fixed. What still differs from the old code, on purpose:

- A trigger fires only when its action has something to do, and an action left in the queue checks its
  conditions again.
- Raid members are counted when they are in the same instance, not on the same map id. The hunter order for
  Tranquilizing Shot counts only this raid's living hunter bots in the instance.
- `sartharion.corridor` starts for the main tank after his drag, not during it. A human off-tank now gets a
  `sartharion.wave` row.
- Which of two units at exactly the same distance is picked can differ.

## Mistakes in the old code, copied, then fixed in step 12

No recording was checked for what they cost.

1. **The main tank stands 1 to 2 yd off his wave lane without moving.** The dodge fires from 1 yd off, its
   move only from 2 yd, and while it fires no other mover may run. `WaveDodge` in `SartharionWaves.cpp`.
2. **A squad healer who goes offline counts as a lost damage dealer**, so the portal squad reads as short
   even with another healer alive. `SquadLostMember` in `SartharionRealm.cpp`.
3. **The 2 s clocks of loose Lava Blazes are cleared while the tracker bot is in the realm**, because it
   sees no blaze from there. Only for a moment after the last drake's death. `UpdateLooseBlazes` in
   `SartharionTargets.cpp`.
4. **The solo drakes and Sartharion test the portal's reach in two ways**: the use box for the drakes, the
   server's 7.78 yd range for him. The box reaches further north and south than the server allows, which
   once left squad bots standing at Sartharion's exit. `DrakePortalInReach` in `DrakesFight.cpp`.

## What must not change

`docs/raids/obsidian-sanctum/{README,sartharion,drakes}.md` and the old code are the specification.

- Every trigger, action, rule and multiplier name; every priority; the order of the rules (the first
  rule that stops an action is the one a trace names).
- Every note key (`sartharion.*`, `os.*`, `tenebron.*`, `shadron.*`, `vesperon.*`), its values and
  when it is written, and the trace slugs. The readers in `tools/botobs/bosses/` depend on them.
- Every measured coordinate, distance, time and threshold. None is re-derived.
- Each action's base type (`MovementAction`, `AttackAction`, plain `Action`): `ClassifyAction` in
  `src/Ai/Raid/RaidEncounter.cpp` uses it to choose which rules apply.
- Strategy key `wotlk-os`, `OSStrategy`, `OSActionContext` and `OSTriggerContext`, the only parts
  used outside the folder.
- The folder shape pblint enforces (`State/`, `Classes/`, `Jobs/`), and the two hazard comments in
  `OSData.h` and `OSStrategy.cpp`.

## Design

**1. One decision per behaviour.** A job function returns `std::optional` of a stand, a cast or a
target. Its row uses that one function for both halves:

```cpp
rows.Node("sartharion drake rear", When(&DrakeRear), "sartharion drake rear", MoveTo(&DrakeRear),
          ACTION_MOVE + 6, EncounterRow::Mover);
```

- `When`, `MoveTo`, `Tank` (an `AttackAction`), `AttackPick` (on `RaidDirectAttackAction`), `Cast`,
  `Press` and `Do` live in `Shared/OSRows.h`. `OsRows::Node` passes them to `EncounterBuilder::Node`, so
  the framework does not change.
- Names stay literals in `*Definition.cpp`. pblint and `test_os_naming.py` already read that form.
- This removes nearly all trigger and action classes. Real classes stay only where a shared base needs
  them (`RaidRedirectThreatAction`, `RaidResistAura*`) and for the four triggers of the shared action
  `rear flank`, which pblint reads only as `Node<T>("rear flank", …)`.

**2. One view of the fight per bot and tick** (`Jobs/SartharionFight.{h,cpp}`): live or not, boss,
the wave that can still reach this bot, on the platform or in the realm, roles, landed and inbound
drakes, active mechanic. It replaces five separate per-tick caches and the guard repeated in almost
every trigger. The views of one instance sit in one table per world tick, so another raider's facts come
from `ViewOf(member)`. A bot's own update starts with a fresh view (`ForgetView`).

**3. One creature list per instance and phase** (`OsCreaturesNear`), instead of 200 yd grid searches per
bot. A search only finds creatures in the searching bot's phase, so each phase has its own list, built
again every world tick. `Lowest` and `NearestTo` replace the nearest and lowest-health loops.

**4. One geometry core** (`Shared/OSGeometry.h`, no game types): a cone (`Covers(point)`), wave lanes,
`Settle(point)` (wave lane, then platform limits) and "cheapest allowed stand from candidates". Every
mover uses it.

**5. 10-man differences as data:** two constant tactic sets, two off-tanks or one, instead of about 20
scattered `LoneOffTankRaid` checks. The set is chosen by the same live test as today.

**6. Solo drakes from one table** (ids, disciple, realm or not, burst rule, note keys) in one
`Drakes/DrakesDefinition.cpp`. It keeps three definitions with literal row names. About 1,440 lines
become about 400.

**7. State:** the same fields and the same single writer (the tick), with one accessor and one helper
that writes the unchanged values again each tick.

| Part | Now | Target |
|---|---|---|
| Sartharion | ~6,700 | ~3,450 |
| Drakes | ~1,440 | ~400 |
| Shared, raid-wide, root | ~650 | ~650, including rows and geometry |

## Steps

1. Save this plan as `docs/plans/os-rebuild/os-rebuild.PLAN.md`. Create the worktree and the branch
   from the current `Custom`, with the plan on the branch.
2. Save the contract from the old code: a scratchpad script lists all row, rule and multiplier names
   with priority and order, all note keys, and all numeric constants.
3. Write the shared parts (rows, geometry, creature lists, roster table) and
   `tools/nativetest/os_geometry_test.cpp`.
4. Write Sartharion again job by job, reading the old job and its doc section first: state and tick,
   waves and dodges, tanks and front, drakes and flank, targets, realm, healing (keep
   `RaidPredictiveHealing` as is), defensives and windows. Delete the old file in the same step. Put
   each mistake found in the old code on a list in the plan.
5. Write the solo drakes, then the raid-wide rows and `OSSeams`.
6. Compare the contract script's output for old and new. Every difference is fixed or explained.
7. One fresh reviewer compares old and new behaviour by behaviour, with the docs as the list. Extra
   care, line by line, for what no test pull runs: `CallHumanTanks`, `HumanTankOn`,
   `GetRaidHumanSkull`, and the rarely used behaviours. Fix what it finds.
8. Update the three OS docs and the `SartharionPredict.cpp` mention in `docs/raids/README.md` for the
   new structure (through `compact-docs-writer`). Mechanics and measured facts stay; "Unit searches
   stay per bot" in the known gaps is replaced. Commit.
9. **Stop and ask** for the 10 `pmon` raids on the old code and for the merge. Report line counts,
   check results and the list of old mistakes.
10. On the go: bring in changes made on `Custom` since the branch started, run `pb-check` again, merge.
11. **Stop** with the list of test pulls; the user picks the window. Judge them by the limits above.
12. After good pulls: the user chooses from the list of old mistakes. The "fewer small steps" change
    gets its own commit and pulls: the wave lane's start distance 3.5 yd without a wave, and no chase while a
    damage dealer walks to his own stand (the tank hold and the raid line stay: `sartharion.md`, "Known-open
    gaps"). Then move what lasts into the docs and delete the plan.

I write it myself in one session, without parallel agents: every part leans on the same shared core.
The only extra agent is the reviewer in step 7.

## Verification

**Without the server**
- `PB_REPO=<worktree> ~/.claude/scripts/pb-check <all changed and deleted paths>
  src/Ai/Raid/RaidStrategyContext.h src/Bot/PlayerbotAI.cpp`: strict compile, pblint, codestyle,
  reader tests (`test_os_naming.py`, `test_obsidian_sanctum.py`), native tests. If it says
  `INCOMPLETE`, repeat it with `PB_MAX_FANOUT=all` in the background.
- Geometry tests cover cone edges, all wave lanes, the platform limits, and "no allowed stand".
- The contract comparison shows no unexplained difference.

**Test pulls of the new code (the user starts them)**

| Fight | Pulls | Old code |
|---|---|---|
| Sartharion, 3 drakes, 25-man | 30 | 27 to 30 kills of 30, median kill 4:00; window 222 adds round 6 |
| Sartharion, 3 drakes, 10-man | 30 | 14 to 18 kills of 30 in the last builds (2026-12-05), one earlier build 23 |
| Each solo drake, 25-man and 10-man | 10 each | every pull a clean kill (2026-11-29) |

- `a2aea4f09` turns predictive healing on in every second raid, so raids with it are compared only with
  raids with it, and the same for raids without it.
- The old 10-man and solo drake results are older than several OS changes. If the new code is worse
  there, the recordings must show whether the rewrite caused it, and this may stay unclear.
- Read with `sartharion.py --across` and `--summary`, and `postmortem.py --coverage`. Compare how often
  a row **ran**, not how often it fired: a trigger that now knows its action has nothing to do fires
  less often. Every row that ran before must still run.
- Trace reads wait until no test window is running: heavy disk reads can freeze the server.

**Server time:** `build-toc-wt/perf/_pmon/pmon_window.py` with 10 Sartharion raids on each build,
outside normal test pulls. Compare the share of the OS rows, never absolute times
(`docs/systems/observability.md`, "Timing a bot").

## Risks

- **A rare case gets lost.** No pull may show it, so steps 6 and 7 check it in the code.
- **Untested code reaches `Custom`** between the merge and the pulls. The user's own OS raids use it too.
- **More lookups per bot.** `ViewOf` and `SartharionStateOf` each take a lock and a map lookup, at about 130
  places. The `pmon` raids show whether the removed creature searches outweigh that.

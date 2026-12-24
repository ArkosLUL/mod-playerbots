# Ruby Sanctum test pulls: rows and pools

Plan for wave 4 of [rs-rebuild.PLAN.md](rs-rebuild.PLAN.md): unattended pulls of Baltharus, Saviana, Zarithrian, Halion
and one trash pack of each kind through mod-dungeon-clear (DC, `modules/mod-dungeon-clear`, its own repo). How rows,
pools, windows and the done rule work in general is in [raid-test-runs.md](../../systems/raid-test-runs.md); only what
Ruby Sanctum adds is here.

**Status 2026-12-24:** the code is written, on DC's branch `rs/dc-tests` (worktree `build-toc-wt/rs-dc-tests`) and
mod-playerbots' `rs/t-tests` (worktree `build-toc-wt/rs-t-tests`), neither merged. No server has run it, so what only a
build or a pull can show is listed under [Not settled](#not-settled). Next is step 1 under [Steps](#steps).

**In short:** one parent row, four boss rows and four trash rows, two kinds of pools (`rsn`, `rsh`, 30 each), one server
restart.

**Decided by the user:** heroic pools may wear everything except heroic Ruby Sanctum loot, Icecrown heroic items
included. 10-man heroic raids may wear 25-man normal loot, so `rsh` serves both sizes. The runs pull trash too, one pack
of each kind that plays differently.

`CORE` = `src/server/scripts/Northrend/ChamberOfAspects/RubySanctum/`, `DC` = `modules/mod-dungeon-clear/src/`.

## Rows

One row serves every size and difficulty; the job's `diff=` picks them. Map 724, level 80, success
`BossStateEquals(<id>, kEncounterDone)`, `RoomClear::Off`, `kRaidScenarioOverallTimeoutS`, no `preData`, no
`heroicZoneBuff` (a row that sets none gives heroic runs no buff, which is decision 3).

| Row | Focus, boss id | Drop x, y, z, o | `preDone` | Start | Comps (tanks/healers) | Jobs |
|---|---|---|---|---|---|---|
| `rs` (parent) | none | 3274, 533.531, 87.665, 3.16 (areatrigger 5869) | | | | none |
| `rs-baltharus` | 39751, 0 | 3153.1, 430.5, 84.7, 4.712 | none | `{}` | 25: 2/5, 10: 2/2 | 25n, 10n |
| `rs-saviana` | 39747, 2 | 3177, 606, 77.6, 2.26 | none | `{}` | 25: 2/5, 10: 2/2, both `NeedClass(CLASS_HUNTER, 1)` | 25n, 10n |
| `rs-zarithrian` | 39746, 1 | 3010, 505, 89.2, 0.53 | 0, 2 | `AggroStart({}, true)` | 25: 2/5, 10: 2/2 | 25n, 10n |
| `rs-halion` | 39863, 6 | 3156, 498.3, 72.7, 1.571 | 0, 2, 1 in this order | `AggroStart({}, true)`, `firstPullAfterS = 45` | 25n: 2/5, 10n: 2/2, **25h: 3/5, 10h: 2/3**; needs below | 25n, 10n, 25h, 10h |

- **`preDespawn`, every row:** trash 40417, 40419, 40421, 40423. Zarithrian also 39751, 39747; Halion also 39751, 39747,
  39746, so no earlier boss can evade back to NOT_STARTED (as the ICC rows do).
- **Drops** are navprobed with clear sight to the boss and outside his about 23 yd aggro: 41, 40, 46 and 35 yd
  (`facts/probes-*.md`). They are also the revive points after a wipe.
- **Halion needs** (`NeedClass`): 25n and 25h `SHAMAN 2`, `HUNTER 2`; 10h `SHAMAN 2`; 10n none, because asking for two
  shamans there would swap a healer.
- **No roster anchor is needed:** all four are kill credits with one static spawn (`instance_encounters` 887-894), and
  `BossSpawnIndex` falls back from heroic to the normal rows for this map (`BossSpawnIndex.cpp:~18-33`).
- **A comp per difficulty:** `SizedComp::heroic`; `CompFor` prefers the heroic comp on a heroic run and else takes the
  plain one. Two Halion rows would avoid it, but the runner counts pulls per scenario.
- **No heroic jobs for the three minibosses:** heroic changes only Halion. `creature_template.difficulty_entry_2/3` is 0 for
  39746, 39747 and 39751, their scripts only ask for 25-man, and the loot is the same.
- **Entry:** `dungeon_access_requirements` holds nothing for map 724, but mod-individual-progression refuses it below tier 17
  (see Pools).

### How each fight starts and resets

- **Zarithrian** is not selectable and immune until states 0 and 2 are DONE (`CORE/instance_ruby_sanctum.cpp:146-156`, again
  in his `Reset()`, `boss_general_zarithrian.cpp:~101-109`), so `preDone` opens both him and his walls. The walls shut at
  the pull and open on a wipe; drop and revive point are inside them.
- **Halion's intro** starts by itself when state 1 turns DONE (`instance_ruby_sanctum.cpp:157-162`) and runs 16.5 s. The
  controller writes states 3, 4 and 5 and makes him visible (`boss_halion.cpp:~643-676`), so don't put 3-5 into
  `preDone`. DC waits at least 30 s after the refresh (`kSettleMs`); `firstPullAfterS` is only a guard.
- **After a wipe** the core undoes everything found so far, so rows need no reset code:
  - Halion despawns when he evades and respawns after 20 s (`CREATURE_FLAG_EXTRA_HARD_RESET`, `CreatureAI.cpp:271-276`), then
    stays invisible and passive for 30 s more (`boss_halion.cpp:222-233, 356-359`). That is 50 to 55 s, and a quick revive,
    refresh and settle is done sooner, so his start also waits until he is visible (`SampleFocus` in
    `DC/TestRun/DcTestRunRepull.cpp`). His reset takes the realm aura and debuffs off, removes the Twilight Halion and the
    adds, resets corporeality.
  - The twilight portals 202794, 202795, 202796 remove themselves within about a second whenever state 6 isn't IN_PROGRESS:
    `smart_scripts` (source type 1, event 60, action 41) with a `conditions` row (type 22, group 2). This answers the open
    note "the phase two portal may outlive a wipe" in `rs-rebuild.PLAN.md`: it doesn't.
  - Combustion and consumption patches live 60 s and belong to the player, not to Halion. A last patch could
    just reach the next pull if DC is quick; they lie at the rim, away from the drop.
  - Zarithrian's adds and Baltharus's clones despawn with their boss; Saviana gets gravity back when she is home.

### Trash packs

Success is `FocusSpawnsDead()`: every spawn id in the row's `focusSpawns` has no living body and a respawn time set (a
decayed corpse leaves the map, so "no body" alone proves nothing). Comps 25: 2/5, 10: 2/2; plain aggro start, which sets
every living mob of the pack on the main tank; 5 s grace after the last death, so the trace still gets a snapshot.

| Row | Pack, spawn ids | Drop x, y, z, o | What it tests |
|---|---|---|---|
| `rs-trash-b` | B: Commander 202824, Invokers 202801, 202802, Assaulters 202812, 202813 | 3121, 533.3, 72.9, 2.01 | second tank drags the Commander out, pack dies first |
| `rs-trash-e` | E: Assaulter 202816, Invokers 202807, 202808 | 3274, 533.531, 87.665, 4.383 | small caster pack |
| `rs-trash-f` | F: Assaulters 202817, 202818, Invoker 202809 | the same point, 1.587 | two Shockwave cones |
| `rs-trash-g` | G: Elites 202819, 202820 | 3077.3, 439.6, 78.7, 2.72 | two hard hitters that stun their tanks |

- **Why these:** A, C and D patrol, so a drop and revive point near them would be a guess; A plays like B, C and D like E,
  H like G.
- **Other packs stay out:** `preDespawn` removes all four trash entries but spares the row's own spawns. The minibosses
  stay up, as in a real raid; the nearest is over 80 yd away.
- **After a wipe** DC waits until the survivors are home, then respawns the dead ones (`Respawn(true)` on a corpse,
  `Map::ForceCreatureRespawn` once it is gone, tried again every 10 s) and starts only with the pack whole.
- **No roster anchor is needed:** the row names no `focusEntries`, so DC never looks for one on its roster.
- **POV videos** can't follow a trash pack: DC's watch camera aims by `focusEntries`.

**The trace** comes from lane `b-minibosses`: slug `rs-trash`, the pack's letter in the note `rs.pack`, opened with
`RaidObs::MarkPull`. The runner matches it by slug, instance, time and scenario, so it needs nothing from the note. Such a
trace never ends `kill`: it closes `idle` after 30 s without combat, `wipe` when more than half the raid died in combat,
or `mapgone` when DC ends the run first, which happens after a kill and after the last allowed wipe. `mapgone` voids a
pull that is no kill. So `tools/botobs/bosses/rs_trash.py` must define `pull_outcome(trace)`, as `freya.py` does:

- `kill` when pack mobs (40417, 40419, 40421, 40423) were seen and none is in the last snapshots (snapshots leave out the
  dead, and no record says a creature died);
- else `wipe` when more than half the roster died, `mapgone` or not;
- else the recorded end.

`pull_progress(trace)`, the pack's health left, fills the report's health column; no trash mob is boss-flagged. Once
`encounter.py` knows the node prefix `rs trash`, at least one such node must fire in every kind of pack: a trace whose own
nodes were asked and never fired gets the warning `strategy-off`, which voids the pull.

## Pools

| Pool | Pulls | `ilvl` | `tier` | `exclude` | `reputation` | `names` | Count |
|---|---|---|---|---|---|---|---|
| `rsn<n>` | 25n, 10n | 270 | 17 | `icc heroic, ruby sanctum` | `ashen verdict` | rsn1-25 `Rsnb`-`Rsnz`, rsn26-30 `Rsob`-`Rsof` | 30 |
| `rsh<n>` | 25h, 10h (Halion only) | 283 | 17 | `ruby sanctum heroic` | `ashen verdict` | rsh1-25 `Rshb`-`Rshz`, rsh26-30 `Rsib`-`Rsif` | 30 |

- **Members:** the 27 `member` lines of `dc_roster_icch<n>.conf`, unchanged, so pool n keeps design A, B or C by (n-1) mod 3.
  Templates live in `env/dist/logs/dc/`. No character's name starts with `Rs` today.
- **Tier 17, not the ICC pools' 16:** mod-individual-progression turns characters below 17 away from map 724
  (`IndividualProgressionPlayer.cpp:~805`), and `dcroster*` accounts count as players' accounts (`BotAccountsRegex` is
  `^RNDBOT.*`). An `icch` pool therefore can't stand in.
- **`ilvl` is the average DC aims for,** not a cap. The ICC heroic pools aim for 270 and reach 265.1 on average. 283 aims as far above
  the loot of `rsh`. Unreachable is fine: DC keeps the best it found.
- **30 each,** because the done rule wants 10 pools per design. Pool 31 of each kind only when POV videos are wanted.

**No member or spec is missing.** DC takes tanks, healers and damage dealers in template order:

| | A | B | C |
|---|---|---|---|
| First two tanks | prot paladin, blood DK | prot warrior, bear | prot paladin, bear |
| Third tank (25h) | prot warrior | prot paladin | blood DK |
| 10n healers | holy paladin, disc priest | holy paladin, disc priest | disc priest, resto shaman |
| Third healer (10h) | resto shaman | resto shaman | holy priest |
| 25-man healers | + resto shaman, resto druid, holy priest | + resto shaman, holy priest, resto druid | + holy priest, resto druid, holy paladin |

- **Hunters** (Saviana's Enrage, Misdirection for the Inferno): two at 25, one at 10. The Inferno's Embers exist only on 25h.
- **Shamans** (a Heroism in each realm): three at 25, two at 10h. At 10n A and B have one, which `tactics/halion.md` row
  30 covers: one Heroism at 52% for everybody.
- **Paladins:** at least one in every fill. Zarithrian's swap at 2 stacks works with any two tanks.

## Gear cap

Item levels in `acore_world`:

| | 10 normal | 25 normal | 10 heroic | 25 heroic |
|---|---|---|---|---|
| Icecrown bosses and chests | 251 | 264 | 264 | 277 |
| The Lich King | 258 | 271 | 271 | 284 |
| Ruby Sanctum (Halion only) | 258, 12 items | 271, 16 items | **271**, 12 items | **284**, 16 items |

The minibosses drop only Emblems of Frost.

- **An item level limit can't express the rule:** normal 25-man and heroic 10-man Ruby Sanctum loot are both 271. The heroic loot must be excluded by
  where it drops: gear source `ruby sanctum heroic` (`DC/TestRun/DcRosterGear.cpp`), as `icc heroic` does it.
- **It hits exactly** 54556-54567 and 54576-54591. DC also excludes items with the name and item level of an excluded
  one; no normal 25-man item shares a name with a heroic 10-man one, so nothing else is lost.
- **The BiS dataset doesn't choose pool gear.** `PlayerbotFactory::InitEquipment` scores every equippable epic with the stat weights and never switches the
  BiS bonus on (`SetBisBonus` is called only in `ItemUsageValue.cpp` and `TellLosAction.cpp`). The item cache holds the
  Ruby Sanctum items, so without an exclusion heroic ones would be worn. The dataset only picks gems and enchants.

## Steps

"Windows" says whether a step disturbs another session's test windows. Every step needs the user's go. Commands run in Git
Bash from `modules/mod-playerbots`; `soap` stands for `python tools/raidtest/soap.py`.

| # | Step | Where | Restart | Windows |
|---|---|---|---|---|
| 1 | Container compile check of `rs/dc-tests`, and navprobe the trash drops, below | throwaway containers | no | no |
| 2 | Merge `b-minibosses`, `b-halion`, `rs/t-tests` and DC's `rs/dc-tests`, below | code | no | **yes:** nothing may merge during a build, and a `prebuilt` window refuses a moved tree |
| 3 | Build and restart under the server lock. Check that CMake picked up the new Ruby Sanctum files | server | **yes** | **yes:** ends every running pull, so only between windows |
| 4 | Write 3 + 3 templates (`rsn1-3`, `rsh1-3`), below | files | no | no |
| 5 | Create the pools, one at a time, below | live characters and login databases | no | **yes:** load on the world thread, so between windows |
| 6 | `python tools/raidtest/gear_audit.py`, `python tools/raidtest/gear_group_audit.py`; no `rsh` member wears 54556-54567 or 54576-54591, no `rsn` member any Halion item | read only | no | no |
| 7 | Window 1, then the later ones under First runs | server | as `window.sh` does | **yes:** same lock |
| 8 | The other 27 + 27 pools: steps 4 to 6 again | files, live databases | no | **yes** |

No config change is needed: `AC_PLAYERBOTS_RANDOM_GEAR_SCORE_RATIO=1` and the unobtainable items are already set.

**1. Navprobe** ([how to run it](../../engine/pitfalls.md), `--map 724`): the settled Z of each drop, a full path and clear
sight from it to its pack.

| Drop | To |
|---|---|
| 3121.0 533.3 72.9 | pack B 3100 578 74 |
| 3274 533.531 87.665 | pack E 3255 478 80 and pack F 3273 596 83 (paths are known, sight isn't) |
| 3077.3 439.6 78.7 | Elites 3031.67 448.93 88.69 and 3047.01 464.25 87.80; if that fails, try the drop 3085.3 431.6 78.9 |

**2. Merge.** `merge-lane.sh` refuses DC's comment style, so DC goes by hand, its message in a file outside the repo:

```sh
tools/raidtest/merge-lane.sh rs/t-tests "feat(raidtest): run the Ruby Sanctum pools"
git -C ../mod-dungeon-clear merge-tree --write-tree --name-only HEAD rs/dc-tests
git -C ../mod-dungeon-clear merge --no-ff -F <message file> rs/dc-tests
```

**3 and 7. Build, restart and window** in one: `tools/raidtest/window.sh <jobs.json> <head sha> <out dir> <label>`.

**4. A template** `env/dist/logs/dc/dc_roster_<pool>.conf` is `dc_roster_icch<n>.conf` with `ilvl`, `tier`, `exclude`,
`names` and the first comment line changed as in the table under Pools; every key must be found exactly once.

**5. Per pool**, waiting for each command to finish; `list` must show 27 members, tier 17, the item level and full death
knight talents:

```sh
soap ".dc test roster create rsn1"
soap ".dc test roster respec rsn1"
soap ".dc test roster professions rsn1"
soap ".dc test roster list rsn1"
```

## First runs

| Window | Jobs | Raids | Purpose |
|---|---|---|---|
| 1 | the four boss rows and four trash rows, 25n, on `rsn1`-`rsn3`, `cap` 2 | 24 | do the rows work, does each strategy run |
| 2 | the same rows, 10n, on `rsn1`-`rsn3`; Halion 25h and 10h on `rsh1`-`rsh3` | 30 | sizes, heroic comps, heroic mechanics |
| 3 | after step 8: the minibosses, trash and Halion 25n on `rsn`, Halion 25h on `rsh`, 30 pools each | 270 | the done rule |
| 4 | 10-man check: the same rows at 10n, Halion 10h, 30 pools each | 270 | the done rule |

A job: `{"boss": "halion", "scenario": "rs-halion", "raid": "rsh", "diff": "25h", "pools": ["rsh1", "rsh2", "rsh3"], "cap": 2}`.
The other bosses are `baltharus-the-warborn`, `saviana-ragefire` and `general-zarithrian`; every trash row's is
`rs-trash`. While fewer than 30 pools of a kind exist, every job names its `pools`.

**Before window 2**, on every row:

- At least two of three pools give a valid pull: no trace warning (`batch.py --strict`), started by DC's own start step and not before it, the
  right boss slug, the comp from the table.
- On Halion, `halion.py --cheats` lists none of the cheats his lane removed. The other readers have no such flag: their
  code has no cheat left.
- After a wipe, the next pull on the same run is valid too; on trash, DC's log says the dead mobs were respawned and
  the next pull holds the whole pack.

And per boss, from its reader in `tools/botobs/bosses/`. For the minibosses and trash, the last lines of
`docs/raids/ruby-sanctum/<slug>.md` (`trash.md` for trash) list the flags and what a first pull must show.

| Reader | Must show |
|---|---|
| `baltharus_the_warborn.py` | `--tanks`: only tanks hold him and the clones. `--tempests`: none hits a non-tank. `--brands`: marked ranged and healers run out |
| `saviana_ragefire.py` | `--beacons`: carriers away from the stack. `--enrages`: removed by the hunter |
| `general_zarithrian.py` | `--armor`: swaps at 2 stacks. `--adds`: each wave dead before its first explosion. `--pull`: nobody locked out |
| `rs_trash.py` | `--shouts`: the Commander away from his pack at the first shout. `--waves`: nobody hit by a Flame Wave. `--pack`: he dies last |
| `halion.py` | `--phases`: all three reached by at least one pull. `--realms`: everybody in the realm he was given. `--tanks`: a tank on each dragon |

**Before window 3:** the same for heroic. In addition, 25h fields three tanks and five healers, 10h two and three, `--cutter` shows no
mass deaths, and `--corporeality` stays near the middle.

**Stop and ask the user** when heroic Halion pulls are clean but end at the 8 minute berserk (decision 3). The raid needs about
230,000 damage a second at 25 and 42,000 at 10.

## Not settled

Only a build or a pull can show these:

- That `DcTestRunJob.cpp` and `DcTestRunRepull.cpp` compile and DC's full gtest suite passes: only the pure files and
  their tests ran, outside the core build.
- The trash rows live: sight from each drop, that packs E, F and G come to the raid as one, that a respawned pack stands
  whole at home, and that `rs_trash.py` reads kills and wipes right.
- The average item level `rsh` pools really reach; about 277 is an estimate from the loot table. Even so, 25-man heroic
  may miss the 8 minute limit.
- How long creating a pool takes.
- That the rows work live: Halion attackable after the intro on the first pull, bots staying put at each drop until the start, and every reset point
  above, which was read in code and database rows only.
- Whether a combustion or consumption patch from a wipe can still lie there at the next pull.

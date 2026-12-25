# Obsidian Sanctum (map 615)

Strategy key `wotlk-os`, one strategy for every encounter, code in `src/Ai/Raid/OS/`. Cross-raid
conventions are in [../README.md](../README.md). Mechanics come from
`src/server/scripts/Northrend/ChamberOfAspects/ObsidianSanctum/`, tactics from the guides listed in
`tools/guides/sources/os.json` ([guide-sources.md](../../systems/guide-sources.md)); on a conflict the
script wins.

| Encounter | Doc | Boss state | Trace slug | Trigger prefix | Note-key prefix |
|---|---|---|---|---|---|
| Sartharion, with every drake still alive as an add | [sartharion.md](sartharion.md) | 0 | `sartharion` | `sartharion ` | `sartharion.` |
| Tenebron alone | [drakes.md](drakes.md#tenebron) | 1 | `tenebron` | `tenebron ` | `tenebron.` |
| Vesperon alone | [drakes.md](drakes.md#vesperon) | 2 | `vesperon` | `vesperon ` | `vesperon.` |
| Shadron alone | [drakes.md](drakes.md#shadron) | 3 | `shadron` | `shadron ` | `shadron.` |

Raid-wide nodes use `os `, raid-wide notes `os.`. A node several encounters run is registered once
per encounter under that encounter's prefix, so coverage credits the fight it ran in. No prefix may
begin another: coverage credits the first one a node's name starts with.

Hard mode is the number of drakes left alive at Sartharion's pull (0 to 3), the raid's choice made by
killing drakes alone first. Map 615 has no heroic difficulty: 10 and 25 are the two sizes, and every
encounter runs one code path for both.

**Two tanks are required** in every encounter. With one, the off-tank duties stay off and one log line
per pull says why. No damage dealer takes them: a landed drake under Power of Shadron 58105 (+100%
fire taken by the raid) and Twilight Revenge stacks kills a DPS-geared bot.

## Instance script

- Boss states are `DATA_SARTHARION` 0, `DATA_TENEBRON` 1, `DATA_VESPERON` 2, `DATA_SHADRON` 3
  (`obsidian_sanctum.h`), mirrored as `OS_DATA_*` because the header sits under `scripts/`. Its
  object data registers the same four ids, so `GetGuidData` resolves Sartharion and each drake
  without a grid search.
- A drake Sartharion calls (`isCalledBySartharion`) sets no boss state while he is `IN_PROGRESS`, so
  his pull is one trace. A drake pulled alone sets its own state, despawns its summons on death and
  permanently binds the raid.
- At Sartharion's engage each drake alive and not `DONE` joins: it adds a loot mode, casts its Power
  aura, and Sartharion casts Will of Sartharion 61254 if any joined.
- `OnPlayerLeave` strips Twilight Shift, both Twilight Torments, Pyrobuffet and Fade Armor.
- `Creature::GetEntry()` keeps the 10-man entry on a 25-man spawn (`Creature.cpp`, "normal entry
  always"), so the 25-man creature entries never match a live unit; look units up by the 10-man entry.

## Spell ids by difficulty

OS's remaps live only in `acore_world.spelldifficulty_dbc`, not in the client DBC CSV:

| Spell | 10 | 25 |
|---|---|---|
| Flame Breath | 56908 | 58956 |
| Tail Lash | 56910 | 58957 |
| Shadow Breath | 57570 | 59126 |
| Shadow Fissure | 57579 | 59127 |
| Void Blast | 57581 | 59128 |

Every other OS id is the same at both sizes. Code that reads one of these remaps it at the call
site.

## Drake mechanics

Each drake brings the same two abilities to its solo fight and to Sartharion's. Its timers start when
it gets a victim: at the pull alone, on landing when called.

| Ability | Id 10 / 25 | Timer | Reach | Answer |
|---|---|---|---|---|
| Shadow Breath | 57570 / 59126 | 10 s, then 17.5 s | frontal cone 60° wide, 15 yd (`spell_cone`; radius index 18) | the tank faces the drake away from the raid; nobody else in front |
| Shadow Fissure | 57579 / 59127, npc 30641 | 20 s, then 22.5 s, on a random target | Void Blast 57581 / 59128 fires once 5.1 s after the spawn (`smart_scripts` update at 5100 ms), 4.0 yd plus 1.5 reach, so 5.5 yd; the fissure stays 10 s, its summon's duration | step out |

The fissure is `UNIT_FLAG_NOT_SELECTABLE` all its life (`unit_flags` 33554432), so the default
target search drops it and only a search with `requireSelectable = false` finds it. A drake loses
that flag on landing, which is how a landed drake is told from a patrolling one.

**Twilight Realm.** A drake's portal (`GO_TWILIGHT_PORTAL` 193988) shifts whoever uses it into phase 16,
where its helpers stand (eggs, acolytes, disciples). Twilight Shift has two ids, 57620 and 57874, and
the instance script strips only 57620: both count as shifted. A shifted bot sees only phase 16 and a
phase-1 bot never sees the realm, since grid searches carry the searcher's phase mask even with a
purely geometric checker. Coordinates are shared across phases.

## Code layout

The [boss folder shape](../README.md#boss-folder-shape): `Sartharion/` holds his definition, classes,
jobs and state; `Drakes/` the three solo drake fights ([drakes.md](drakes.md#code)). `Shared/` holds
the raid-wide ids (`OSData.h`), the platform and cone geometry without game types (`OSGeometry.h`),
the row helpers (`OSRows.h`), what both folders run (creature lists, duty-bot and shift tests, taunt,
the portal squad pick) and the seams (`OSSeams.cpp`): one hooks row per encounter with its burst window
and opener bosses, read for the live encounter. `RaidWide/` is an always-open definition with the rule
that [keeps redirects for the pull](sartharion.md#only-the-main-tank-ever-touches-sartharion) and the
opener (`os opener …`), which a shifted bot never reads: its phase-filtered sweep finds no boss
and empties the opener's shared list, re-arming the boss for every platform DPS
([pitfall](../../engine/pitfalls.md#things-the-bot-cannot-see)). Namespaces are `OsSartharion`,
`OsDrakes` and `ObsidianSanctum` for `Shared/`. The root strategy and contexts walk
`OsEncounterDefinitions()`; the last multiplier is `os burst window`. No node runs outside a
definition.

**One decision per behaviour.** A job function takes the bot and returns a stand, a target or a button,
or nothing. Its row uses that function twice (`OSRows.h`): `When(&Fn)` fires while it returns something,
`MoveTo(&Fn)`, `Cast`, `Press`, `Do` or `AttackPick` act on it. So a trigger never fires for an action
with nothing to do. A rule takes the same functions through `Rule<&Fn>`, a hand-written veto through
`OsVeto`.

**What a bot reads is built once per world tick**: `ViewOf(bot)` (the boss, the wave that can still reach
the bot, landed and inbound drakes) and one creature list per instance and phase (`OsCreaturesNear`),
since a grid search carries the searcher's phase. Numbers that differ with one off-tank are the two
`SartharionTactics` rows, chosen by `SartharionTacticsOf`.

Sartharion's state is one `RaidInstanceState` per instance, written only by `TickSartharion` while his
boss state is `IN_PROGRESS` and erased by the fight-end reset; the main tank's drag is written through
named setters. `SartharionStateOf` returns it only while the fight is live and a tick has refreshed it
in the last second.

## Cheats

None. Bots move through `MoveTo`, cast through `CastSpell`, and use a portal through
`CMSG_GAMEOBJ_USE` after an interaction-range check, as a player's click does.

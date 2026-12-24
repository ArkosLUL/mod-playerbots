# Ruby Sanctum (map 724)

Strategy key `rs`, one strategy for every encounter, code in `src/Ai/Raid/RS/`. Cross-raid conventions
are in [../README.md](../README.md). Mechanics come from
`src/server/scripts/Northrend/ChamberOfAspects/RubySanctum/`; where a guide disagrees, the script wins.

| Encounter | Folder | Boss state | Trace slug | Trigger prefix | Key prefix |
|---|---|---|---|---|---|
| [Baltharus the Warborn](baltharus-the-warborn.md) | `Baltharus/` | 0 | `baltharus-the-warborn` | `rs baltharus ` | `bal.` |
| [Saviana Ragefire](saviana-ragefire.md) | `Saviana/` | 2 | `saviana-ragefire` | `rs saviana ` | `sav.` |
| [General Zarithrian](general-zarithrian.md) | `Zarithrian/` | 1 | `general-zarithrian` | `rs zarithrian ` | `zar.` |
| [Halion](halion.md) | `Halion/` | 6 | `halion` | `rs halion ` | `hal.` |
| [Trash](trash.md) | `Trash/` | none | `rs-trash` | `rs trash ` | `rs.` |

A new prefix needs a row in `RS_PREFIXES` or `NOTE_PREFIXES` (`tools/botobs/raidobs/encounter.py`).

## Gates

All four bosses are `BossAI`: `IN_PROGRESS` at the engage, `NOT_STARTED` on a reset, `DONE` at death. So
`BossStateGate` fits each, Halion included:

- **His intro never opens his gate.** States 3 to 5 (`DATA_HALION_INTRO1`, `INTRO2`, `INTRO_DONE`) go
  straight from `NOT_STARTED` to `DONE`, and 6 moves only at his engage.
- **State 6 spans all three phases.** He stays in combat, stunned, through phase two. Twilight Halion has
  object data but no state, and the death of either dragon kills the other.

Trash has `RsTrashGate`: open and live while `InstanceScript::IsEncounterInProgress()` is false and a
Charscale fights the raid. Its tick opens the trace with `MarkPull`. Zarithrian's Flamecallers belong to his
fight, not to trash.

## Instance script

- `RsEncounterId` mirrors the `DataTypes` the code uses, because `ruby_sanctum.h` sits under `scripts/`.
- **`GetCreature` finds every boss but Saviana**, who is in no object data list: look her up by name. It
  works across realms, so a bot in either one reads both dragons and the orb carrier.
- Infernos, embers, meteor flames and the combustion and consumption patches are in `SummonObjectData`,
  which only hands them to their boss's summon list: `GetCreature` returns none of them.
- Zarithrian can't be attacked until Saviana and Baltharus are `DONE`. His flame walls shut behind the
  pull; Halion's flame ring shuts 5 s into his.
- Boundaries: Halion a circle of 48.5 yd round (3156.04, 533.27), Zarithrian an ellipse round
  (3013.41, 529.49) reaching 45 yd in x and 100 in y.
- Heroic changes Halion only; the other three run their 10 or 25-man template on both difficulties.
- **Realms are phase masks**, 1 physical and 32 twilight (aura 74807), on the same coordinates. A grid
  search sees the searcher's realm only.
- **Phase two** starts below 75%: Halion's display changes, Twilight Halion spawns with his health, and
  damage to either is copied to the other. **Phase three** starts below 50% on Twilight Halion.
- **Corporeality** (phase three): each dragon wears one of eleven auras, step 0 to 10, always 10 minus the
  other's. Checked 7 s in, then every 10 s: the dragon hit harder since the last check goes down a step
  and deals and takes less. A window in which one realm dealt nothing heals both dragons.

## Code layout

The [boss folder shape](../README.md#boss-folder-shape). Halion's geometry, the split between the realms
and the beam timing are in `Halion/Jobs/HalionPlan.h`, which includes no game header, so
`tools/nativetest/halion_plan_test.cpp` covers it.

`Shared/` holds the ids (`RSData.h`), the gates, helpers several folders use (`RSShared`), the tank seats,
stands, taunts and row bases of the three minibosses and the trash (`RSMiniboss`, `RSMinibossRows`), and map
724's `AllCreatureScript` and boss state names (`RSScripts`). `Halion.h` holds what that script calls.
`RSDefinitions.h` lists the definitions; its order is the order of nodes and multipliers.

State is one `RaidInstanceState` per boss, written by its tick and by setters a bot calls for its own
entry, and erased by `OnFightEnd`. **Part of Halion's is written by the creature script**
(`HalionScripts.cpp`): meteor marks, flames, patches and living adds. None can be looked up through the
instance script, so a tick would need a grid search from its own realm, and with every ticking bot in the
twilight realm would miss a mark. The script writes only into a state a tick has opened, so nothing
outlives the fight.

## Cheats

None in any encounter, trash included.

## What a trace answers

One reader per encounter in `tools/botobs/bosses/`, over what `ruby_sanctum.py` shares; `--summary` says what
killed the raid and when. Every encounter's own doc has the rest of its keys and sections.

| Question | Reader and section | Probes |
|---|---|---|
| Which phase, and which phase each death fell in | all, `--phases` (Zarithrian `--adds`, trash `--pack`), `--deaths` | `<prefix>.phase` |
| Who held each boss, and when that was no tank | all, `--tanks` | `bal.holder`, `sav.holder`, `zar.holder`, `hal.tank`, `hal.twitank` |
| Where the marked ran, and whom a mark cost | `baltharus_the_warborn.py --brands`, `saviana_ragefire.py --beacons` | `bal.run`, `sav.run` |
| Whether the tanks swapped in time | `general_zarithrian.py --armor` | `zar.holder`, `zar.armor` |
| Which trash pack, and whether the Commander was out of its reach | `rs_trash.py --pack`, `--shouts` | `rs.pack`, `rs.near` |
| Halion's clock, adds, debuffs, realms, beams and cooldowns | `halion.py` | [halion.md](halion.md#what-a-trace-answers) |

What a probe's value does not say:

- Every probe is read by a bot's tick: up to one tick late, and silent while no bot lives.

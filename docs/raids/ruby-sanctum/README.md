# Ruby Sanctum (map 724)

Strategy key `rs`, one strategy for every encounter, code in `src/Ai/Raid/RS/`. Cross-raid conventions
are in [../README.md](../README.md). Mechanics come from
`src/server/scripts/Northrend/ChamberOfAspects/RubySanctum/`; where a guide disagrees, the script wins.

| Encounter | Folder | Boss state | Trace slug | Trigger prefix | Key prefix |
|---|---|---|---|---|---|
| [Baltharus the Warborn](baltharus-the-warborn.md) | `Baltharus/` | 0 | `baltharus-the-warborn` | `rs baltharus ` | `bal.` |
| [Saviana Ragefire](saviana-ragefire.md) | `Saviana/` | 2 | `saviana-ragefire` | `rs saviana ` | `sav.` |
| [General Zarithrian](general-zarithrian.md) | `Zarithrian/` | 1 | `general-zarithrian` | `rs zarithrian ` | `zar.` |
| Halion | `Halion/` | 6 | `halion` | `rs halion ` | `hal.` |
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

The [boss folder shape](../README.md#boss-folder-shape). Halion has one definition, state and tick, and
four stems of classes and jobs, so that two people can work on him at once:

| Stem | Covers |
|---|---|
| `HalionPhysical` | start position, tank, cones, meteor, combustion |
| `HalionTwilight` | tank, cones, cutter, consumption |
| `HalionPhaseThree` | portals, the split between realms, holding damage for corporeality |
| `HalionAdds` | Infernos and embers |

`Shared/` holds the ids (`RSData.h`), the gates, helpers several folders use (`RSShared`), the tank seats,
stands, taunts and row bases of the three minibosses and the trash (`RSMiniboss`, `RSMinibossRows`), map 724's
`AllCreatureScript` and boss state names (`RSScripts`), and every cheat (`RSCheats`). `Halion.h` is his
face for it. `RSDefinitions.h` lists the definitions; its order is the order of nodes and multipliers.

State is one `RaidInstanceState` per boss, written by its tick and by setters a bot calls for its own
entry, and erased by `OnFightEnd`. **Two parts of Halion's are written by the creature script**
(`HalionScripts.cpp`): meteor marks and living adds. Neither can be looked up through the instance script,
so a tick would need a grid search from its own realm, and with every ticking bot in the twilight realm
would miss a mark. The script writes only into a state a tick has opened, so nothing outlives the fight.

## Cheats

Whatever changes the fight goes through `Shared/RSCheats.cpp`, which writes a `cheat` record
([observability.md](../../systems/observability.md)); a reader's `--cheats` lists them. `raid` in
`Playerbots.BotCheats` (`BotCheatMask::raid`) gates the first table only.

The three minibosses and the trash have none.

**Gated**, from a tank's own action:

| Key | Does | Hides |
|---|---|---|
| `hal.addthreat` | a million threat and a fixate on whatever isn't on the tank | pick-ups, loose adds, tank swaps |
| `hal.threat`, `hal.twithreat` | a million threat on a dragon that isn't on the tank | building threat after a phase change, which clears the list |
| `hal.twifixate` | fixates Twilight Halion on his tank | the same, inside |

**Not gated**, from an action:

| Key | Does | Hides |
|---|---|---|
| `hal.nitro` | Nitro Boosts 54861 on a combustion or consumption carrier, and on the tank leaving a meteor | whether the walk is short enough |
| `hal.combustionoff`, `hal.consumptionoff` | takes the bot's own debuff and mark off at the drop spot | the healers' dispel and its timing |
| `hal.portalbarrier` | Magic Barrier 38112 for 5 s after entering in phase two, and on the way out in phase three when the cutter comes | the hits taken on arrival and from the cutter |
| `hal.realmexit` | takes the realm aura 74807 off when the exit portal left it on | an exit that failed |

**Not gated**, from the creature script, whatever the bots do:

| Key | Does | Hides |
|---|---|---|
| `hal.tankaura` | Pain Suppression on every living bot tank, checked every 2 s | tank damage in both realms |
| `hal.addbuff` | Empowered Blood 70227 on every bot in the physical realm while an Inferno or ember lives | whether the raid can kill the adds |
| `hal.breathbarrier` | Magic Barrier on every bot but tanks in the realm of a breathing dragon, until 1 s after | bots standing in the breath |
| `hal.consumebarrier` | heroic: Magic Barrier on a bot with Soul Consumption, until 2 s after | its damage |
| `hal.rescue` | heroic, Halion at 51% or less: Magic Barrier on physical tanks down to 46%; at 50% or less, 5 s on any other tank at half health with a living healer in its realm | tank deaths around the phase-three switch |
| `hal.humancombustion`, `hal.humanconsumption` | takes a human's debuff off 35 yd from the centre, or 42 yd from Twilight Halion | the bots' dispel of humans |
| `hal.root`, `hal.twiroot` | roots a dragon while the main tank lives, or while a tank is in the realm | tank positioning |
| `hal.teleport` | puts Twilight Halion back home past 3 yd | the same |

`portal->Use(bot)` is no cheat: it is called in range, as a player's click is.

## What a trace answers

One reader per encounter in `tools/botobs/bosses/`, over what `ruby_sanctum.py` shares; `--summary` says what
killed the raid and when. The minibosses' and the trash's keys and sections are in their own docs.

| Question | Reader and section | Probes |
|---|---|---|
| Which phase, and which phase each death fell in | all, `--phases` (Zarithrian `--adds`, trash `--pack`), `--deaths` | `<prefix>.phase` |
| Who held each boss, and when that was no tank | all, `--tanks` | `bal.holder`, `sav.holder`, `zar.holder`, `hal.tank`, `hal.twitank` |
| Where the marked ran, and whom a mark cost | `baltharus_the_warborn.py --brands`, `saviana_ragefire.py --beacons` | `bal.run`, `sav.run` |
| Whether the tanks swapped in time | `general_zarithrian.py --armor` | `zar.holder`, `zar.armor` |
| Which trash pack, and whether the Commander was out of its reach | `rs_trash.py --pack`, `--shouts` | `rs.pack`, `rs.near` |
| Who crossed when, and who never reached the realm it was given | `halion.py --realms` | `hal.realm`, `hal.side` |
| Corporeality in both realms | `halion.py --corporeality` | `hal.corpphys`, `hal.corptwi` |
| When the cutter fired, and whom it hit | `halion.py --cutter` | `hal.cutter` |

What a probe's value does not say:

- Every probe is read by a bot's tick: up to one tick late, and silent while no bot lives.

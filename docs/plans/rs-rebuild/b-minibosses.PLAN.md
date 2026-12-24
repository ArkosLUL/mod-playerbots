# Lane b-minibosses: Baltharus, Saviana, Zarithrian and the trash to the settled play

Built on branch `rs/b-minibosses`. The play is in `tactics/<slug>.md`, the lasting facts in
`docs/raids/ruby-sanctum/<slug>.md` and `trash.md`. This file holds what a reviewer should look at, what is open, and what
goes to the closeout. Code paths are below `src/Ai/Raid/RS/`.

## Shape

Each folder: `<Name>Definition.cpp`, `Classes/` (header-only rows), `Jobs/` (one file per question a row asks), `State/`
(state, tick, setters). The tick decides everything once per 0.5 s for the raid (0.2 s for marks and casts); triggers and
actions only read. `Shared/RSMiniboss` holds what all four use: tank seats, taunts, stands, threat cap, floor checks.
`Shared/RSMinibossRows` holds the row bases: walk, taunt, yield, self-cast, defensive, target.

New and deleted `.cpp` files need a CMake re-run.

## Choices to look at

| Choice | Where | Source |
|---|---|---|
| A marked player who stands still: from 2 s bots step 11.5 yd away from him, from 3.5 s from any still in the stack | `Saviana/Jobs/SavianaAirPhase.cpp`, `TrackSavianaMarks`, `UpdateSavianaStep` | ours, asked for in the lane brief. Blast 5 s after the mark, reach 10 yd (74456); 11.5 yd take 1.6 s at 7 yd/s |
| The tank who takes the landing never joins the stack and doesn't run when marked | `SavianaAirPhase.cpp` `AssignRuns`, `SavianaPlaces.cpp` | ours. His place is 26 yd from the stack; she lands on his threat |
| Seven run places at 18 yd, the tank's side left out | `SavianaAirPhase.cpp` `RUN_DEGREES` | ours. Six marks at most; 13.8 yd apart. Between probed floor points of `facts/probes-tactics.md` |
| Baltharus's run places by hand, not by a search | `Baltharus/Jobs/BaltharusPlaces.cpp` `RUN_SPOTS` | probed points only; a grid search round four carriers at once would move them against each other |
| Five healers in the group at 125° | same, `GROUP_DEGREES` | the only sector within 38 yd of both tank places (`facts/probes-tactics.md`) |
| Tank button at Baltharus only when a Tempest really covers him | `BaltharusDefensives.cpp` `TEMPEST_REACH` 15.25 | script: cone 15 yd, his melee 16.3 |
| Zarithrian: button for a late swap, an unwarded Roar or low health, not at each swap | `ZarithrianDefensives.cpp` `DefensiveNeed` | ours: the holder never passes 2 stacks when the swap is on time |
| Priests and shamans at (3018.5, 509) and (3018.5, 551) | `ZarithrianPlaces.cpp` `PLACES` 1, 2 | Tremor Totem reaches 30 yd (8143), they stand 28.7 and 27.2 yd from the holder. **Not probed themselves**, they lie between probed points |
| Bot tank pulls Zarithrian himself once ordered on him, others wait | `ZarithrianApproach.cpp`, `BetweenPulls` in the definition | the settled way in |
| Generic interrupts blocked while an Invoker fights | `Trash/TrashDefinition.cpp` | a kick does nothing to Flame Wave (75413, prevention type) |
| Commander's place searched at the pull | `TrashPlaces.cpp` `PickCommanderSpot` | pack A patrols, so no fixed place fits |
| `divine shield` blocked only at Zarithrian | the three definitions | there it would drop him for certain and the clearing trick needs it; elsewhere it is the generic last resort |

## Old bugs gone

- A raid icon on a Baltharus tank stopped it holding its spot: no code reads or sets icons any more, but for a real
  player's skull.
- The assist tank turned a boss the main tank held: the seat decides who taunts, the others yield.
- Saviana's slots were never released: a run is dropped when the mark and the confusion are gone.
- The air phase was judged by `IsLevitating()`: it is her react state now.
- Trash play ran near sleeping packs: the gate wants a Charscale that fights the raid.

## Known gaps

- **Nothing was pulled.** Every place and time is checked against script, DBC and probes only.
- Baltharus on 25-man with two clones: up to 24 marks at once. Some carriers find no free run and stay (`bal.run` 255).
- A marked human who stands still costs his neighbours on Baltharus 10%; bots don't step away from him.
- Pets aren't moved in Saviana's air phase, and pets of ordered bots may pull Zarithrian before the tank does.
- A shaman outside the holder's group can't free him from the Roar.
- With one tank the Commander isn't dragged out.
- No rogue answers Saviana's Enrage; no Death Grip or root on straying trash.
- The generic "divine shield" at critical health can drop Baltharus or Saviana off a paladin tank.

## For the closeout

- **Shared code that could take a change**, none made here: `GetAntiFearWardTarget` (`RaidAntiFear`) prefers the main tank
  even while another tank holds the boss, so Zarithrian elects his priest itself. Walk, stand and seat helpers in
  `RSMiniboss` resemble Festergut's and could move to `src/Ai/Raid/`.
- **Raid-wide rows:** `RaidTankHoldMultiplier` and `RaidBurstWindowMultiplier` are declared per boss, since
  `RSStrategy.cpp` has no raid-wide rows. Hoist them if Halion ends up with the same.
- **`show_cheats`** in `tools/botobs/bosses/ruby_sanctum.py` is used by `halion.py` alone. The other four readers have no
  `--cheats`: their code has no cheat left.
- **Unused after both boss lanes:** check `Shared/RSShared.*`, `RSCheats.*` and `RSData.h` for leftovers.
- **Zarithrian's lane call** uses the bot text key `rs_zarithrian_lane` with an English default; no row in the text table.
- The fact sheets and the tables of the four encounters can go: their lasting content is in `docs/raids/ruby-sanctum/`.

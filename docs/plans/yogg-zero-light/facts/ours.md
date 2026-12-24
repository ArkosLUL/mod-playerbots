# Yogg-Saron without Keepers: what our own pulls say

Measured on our newest 60 pulls that reached phase 3 (30 of 2026-12-20, 30 of 2026-12-06; Freya only, 25-man, 44 kills). No pull without
Keepers exists yet, so everything about 0 light below is a replay or a model. **Estimate** marks a derived figure.

## TLDR

1. **Freya gives +10% damage, +20% healing received and the five Sanity Wells** (62670: auras 79, 118; 61 is her size). Nothing else changes:
   Deafening Roar comes with any Keeper missing (`boss_yoggsaron.cpp:706`), and our code already takes the "no Thorim" path for it all.
2. **Sanity can be solved.** Without wells a median 3 raiders a pull go insane, the first about 126 s into phase 3, mostly melee. A rule that
   turns the bots who are running short away *before* a gaze brings that to about 0 for 3-5% of damage dealer time.
3. **Phase 3 is the real question.** December's race model gives today's tactic 87 / 76 / 54% wins with Freya (optimistic / middle / pessimistic fit;
   real: 44 of 60, 73%) and 62 / 64 / 7% without her 10% damage. Damage dealers all on Yogg, as in the films, gives 0-7%.
4. **Every Sanity figure here assumes three portal waves.** Without Freya's damage most pulls need a fourth, which costs more Sanity:
   [skulls-gaze-portals.md](skulls-gaze-portals.md) has the figures with it.
5. **The cheapest next proof is a test window with no Keeper.** It needs one new scenario row, no strategy change.

## Sanity

| | Seconds | Sanity the raid loses a pull | From |
|---|---|---|---|
| Phase 1 | 145 | 0 | |
| Phase 2 | 274 | 862 | Psychosis 395, skull gaze 347, Brain Link 54, Malady 66 |
| Phase 3 | 195 | 907 | Yogg's Lunatic Gaze, all of it |

- The wells give 894 a pull back (median), to 22 raiders. They cost ~161 raid seconds inside a well in phase 2 and ~63 in phase 3, plus the walks.
- **Unavoidable drain can't drive anybody insane:** Psychosis (12) and Malady (3) skip anyone at 40 Sanity or less (`boss_yoggsaron.cpp:2975`).
- Replay without wells, same hits (each Psychosis on a bot at 40 or less moved to the fullest):

| | Phase 3 starts at, median / lowest tenth | End, median / lowest tenth | Go insane |
|---|---|---|---|
| Melee | 53 / 32 | 16 / −2 | 23% |
| Ranged | 76 / 52 | 26 / 0 | 11% |
| Tanks | 76 / 52 | 46 / 12 | 3% |
| Healers | 76 / 52 | 70 / 42 | 0% |

  5 of 60 pulls have nobody insane. With half of Yogg's gaze hits 47 have none. Every insane raider dies.
- **The brain team holds up through three waves** (a fourth isn't in these pulls). Bots a pull over the bench line of 60 when the portals open: melee 9.2, 8.4, 5.8 of 9.3 in waves 1, 2, 3, ranged 9.6, 9.3,
  8.7 of 9.7. Over 50, the last trip's line: 7.5 melee in wave 3. Ranged fill the gaps. A trip costs a melee 11.6 Sanity to the skulls, a ranged 8.9.

### Yogg's gaze lands before anyone can turn

- 64163 fires 64164 twice over: its second effect (140, force cast) at once, then its aura at 1, 2, 3 and 4 s. This is in the spell's own data.
- **83% of the ticks our bots take are the one at 0 s** (5354 of 6460, 30 pulls). By role a gaze costs melee 0.86 ticks, ranged 1.15, tanks 0.76, healers 0.13
  (they keep their backs to him all phase). Turning faster gains almost nothing.
- He gazes 7 s into phase 3, then every 13-22 s at random (`events.Repeat`): 11 a pull. So a bot that always hits him pays about 4 Sanity a gaze, 44-52 a phase.
- **Budget rule, replayed on 60 pulls:** a bot, healers aside, with less Sanity than 4 per gaze still to come (+5) faces away from 13 s after the last gaze until
  the next one, 4.5 s on average.

| | Insane a pull | Pulls with none | Damage dealer time lost |
|---|---|---|---|
| Phase 3 as long as now, no rule | 2.9 | 5 of 60 | - |
| the same with the rule | 0.1 | 57 | 2.7% |
| Phase 3 15% longer, no rule | 4.3 | 1 | - |
| the same with the rule | 0.1 | 56 | 4.9% |

  The time is an upper bound (**Estimate**): a bot whose target stands 65° or more off Yogg can keep hitting it while turned (`yogg.gaze` `angled`).

- **A fixed limit does as well as the budget.** Same 60 pulls, phase 3 15% longer, tanks and healers never turning. "10 less" starts phase 3 with 10 Sanity less each, a rough
  fourth portal wave:

| Turns early when under | Insane a pull | Early turns a pull | Insane, 10 less | Early turns, 10 less |
|---|---|---|---|---|
| never | 4.40 | 0 | 7.72 | 0 |
| 9 | 0.18 | 19 | 0.30 | 38 |
| 13 | 0.07 | 26 | 0.25 | 48 |
| **17** | 0.07 | 34 | 0.23 | 60 |
| the budget, 4 per gaze to come +5 | 0.07 | 47 | 0.25 | 76 |

  17 rather than 13 leaves room for one failed turn, since the replay lets every early turn succeed. Tanks left out cost 0.05 insane a pull. The replay has no wells in it, so it says
  nothing about turning early while Freya's stand.

## The phase 3 race without Freya

December's model ([its study](../../ulduar-speedrun-study/facts/yogg-saron.md)), 400 runs a fit. Wins in % for the optimistic / middle / pessimistic fit:

| Case | Kill at | Wins |
|---|---|---|
| Freya, as today | +176 / 183 / 191 s | 87 / 76 / 54 |
| No Freya: raid damage −10% | +197 / 216 / 221 s | 62 / 64 / 7 |
| the same, tanks 25% likelier to die (a guess at −20% healing) | same | 52 / 54 / 4 |
| that, ranged leave the Guardians at 15% instead of 12% | +195 / 207 / 213 s | 47 / 24 / 0 |
| that, everybody on Yogg from the start | +162 s | 7 / 2 / 0 |
| No Freya, tanks half as likely to die | +197 / 216 / 221 s | 80 / 80 / 32 |
| No Freya +25%, raid damage back to today's | +177 / 186 / 192 s | 80 / 60 / 40 |
| No Freya +25%, 20% more raid damage than that case's 0.9 | +161 / 170 / 175 s | 86 / 84 / 70 |

It ranks ideas; it isn't a forecast, and it has no Sanity in it. What it says: win back the 10% damage or halve the tank deaths. An earlier burn line makes it worse.

## What our strategy ties to Freya

| Place | Today | With no Keeper |
|---|---|---|
| `Classes/YoggSaronTriggers.cpp` `YoggSaronSanityTrigger` | walks to a well under 40, tops up when the platform is idle | never fires: no well |
| `Classes/YoggSaronTriggers.cpp` `YoggSaronSanityConservationTrigger` | at 15 or less with no well, stands behind Yogg and turns away | fires for about half the melee before the end (their median ends at 16), nearly benching them; the early turn replaces it in phase 3 |
| `Jobs/YoggSaronPortals.cpp` `YoggSaronBenchLowSanity` | under 60 (50 on the last trip) sits a wave out | works, ranged fill in |
| `mod-dungeon-clear` `DcTestDungeonRegistry.cpp:687`, `uld-yogg` | writes Freya's bit before the first pull | needs a second row with a mask of 0 |

Paths are under `src/Ai/Raid/Uld/YoggSaron/`.

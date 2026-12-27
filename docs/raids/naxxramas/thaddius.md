# Thaddius

Slug `thaddius`, prefix `thaddius.` ([Naxxramas](README.md)). Code: `src/Ai/Raid/Naxx/Thaddius/`; nodes `thaddius`
prepull split, phase thaddius, phase transition, raid low, power surge, off target, phase pet lose aggro, off add place,
redirect threat. Script `boss_thaddius.cpp`.

## Mechanics

Thaddius 15928 (40-player raid 351000), health 5.0M (10) / 39.5M (25); Stalagg 15929 (351001) and Feugen 15930 (351002),
1.1M / 2.7M each. Berserk 6 min after he wakes, none before.

| Ability | Script | Bots |
|---|---|---|
| Fall together | An add at 1 health lies down; the other has 5 s to follow, else the first gets up at full health and heals it | The lower one is held |
| Magnetic Pull 28337 | Every 20 s: both tanks fly to the other platform, the threat goes with them, both adds stunned 3 s | The owners change with them |
| Power Surge 54529 / 28134 (Stalagg) | 10 s after the pull, then every 19 s: +100 / 200% attack speed for 10 s | One tank button |
| Static Field 28135 / 54528 (Feugen) | Every 3 s, 2.5k / 3.5k to everyone within 60 yd | Healing |
| Tesla coil | An add 28 yd off its spawn: 6.6-8.4k chain shocks on the raid | The tank stands still |
| Waking | About 13 s after the second fall, empty threat list | Jump, tank first |
| Polarity Shift 28089 | 3 s cast, 20 s after he wakes, then every 30 s: a random charge for everyone. Every 5 s, first 5 s after the shift, each player hits everyone of the other charge within 13 yd for 4.5k, and has +10% damage per player of his own charge there | Two camps |
| Chain Lightning 28167 / 54531 | Every 15 s, 4.5k / 7.5k on five players | Healing |
| Ball Lightning 28299 | 20k on the highest threat when nobody is within 12.8 yd of him | Tank jumps first |

**A felled add never dies in the phase**: it feigns death, unselectable, at 1 health, until Thaddius wakes. Ask
`EncounterHelpers::IsDownOrFeigning`, never `IsAlive`.

## Before the pull

Each player has a side (`thaddius.side`), dealt evenly by role and latched in the fight; each add has a tank who owns it
(`thaddius.stalaggtank`, `thaddius.feugentank`). Once the raid leader is in the room (100 yd of its middle, over z 295) and out
of combat, everyone waits on the catwalk 5 yd below his add's platform: (3423.0, -2959.1, 307.4) for Stalagg, 39 yd off,
(3480.1, -3017.5, 306.9) for Feugen, 40 yd off. On a platform every point is within 20 yd of the add, inside its 23 yd aggro.

The leader is `GetRaidLeaderOnInstance`: a bot's master can be on another map.

## Stalagg and Feugen

- **Owners**: a player's tank gets the add he holds. A dead owner is replaced by a free tank, else by the plate damage
  dealer of that half with the most health. Magnetic Pull swaps owners, that dealer too. Only the owner taunts, and only his
  add; no other tank row picks one.
- Each half follows the [tank lead](README.md#tank-lead) of its owner, healers those of both: a heal on one tank is threat on the
  other add too, once that had him on its list.
- **Places**: tanks at (3436.1, -2920.0) and (3522.9, -3002.6), 20 yd from the spawns; each fights his add where they meet until he
  has a grip on it, for with his back to it he hits nothing. Ranged and healers at (3441.0, -2942.0)
  and (3500.5, -2997.9). Nobody chases an add off its platform, nobody changes sides.
- **Balance** (`thaddius.held`): from 30% on, the lower add is held when it is 5 points ahead, until 2 points; at 5% always;
  once both are under 8%, never. Held means: no swing, shot, channel, pet or area damage from that half. Its tank goes on until 8%.
- Damage cooldowns and Heroism wait for his first shift.

## Thaddius' own phase

- **Crossing**: to the nearest of the two platform edges, then the jump; the tank first, the others up to 4 s later. His
  ground is z 299 to 308 within 60 yd of him: the catwalk and the ramps out of the slime, 90 yd off, have that height too.
- **Camps**: minus (3508.3, -2920.1), plus (3519.7, -2931.7), 16 yd apart, for melee, casters, healers and the tank;
  hunters behind them at (3504.5, -2916.2) and (3524.2, -2935.9), 14 yd from him and in the stack. A player without a charge waits
  at (3504.7, -2936.7), out of both. All of his platform north-west of him is a pit.
- **Nobody flees**: a bot at a camp keeps its attack moves and loses every other movement row, jumps included.
- **Shift cast**: no spell starts that ends more than 1 s after it lands. Instants go on.
- **Cooldowns** (`thaddius.burst`): free 5 s after the first shift has landed.
- One raid cooldown with three players under 40%, one at a time.
- Hunters and rogues redirect to the owner, later to his tank, while the target is above 95%, without a dump shot.

## Decisions

| Choice | Why |
|---|---|
| Ranged with the melee of their charge | 16 yd to cross takes 2.3 s; the old 32 yd took 6 s, and the first hit comes after 5 |
| No spread for Chain Lightning | It would cost the stacks |
| Cooldowns after the first shift | The stacks multiply them |
| 13.5 yd at least between the camps | The charges reach 13 yd |

## Tried and dropped

- **The add nearest a tank is his**: when the raid was not split at the pull, both tanks took Stalagg, Feugen came across, and half
  the raid stood at an empty platform (6 of 6 first pulls).
- **The master as raid leader**: the split before the pull never ran in a test run, whose master stands on another map.
- **Walking to the tank place right after the taunt**: no hit for up to 7 s, so the first shot, or a shield on the other tank, took
  Feugen.
- **A damage stop that only refused spells**: swings, auto shots and pets went on; 1 to 9 revivals a pull.
- **`flee` from "enemy too close"** at the camps: 43 of 43 walks with one were late, 4 of 31 without.
- **Asking `IsAlive` about the adds** kept the raid at two feigning ones until 1.7 s before he woke.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `thaddius.phase`, `thaddius.holder` | raid | `1` adds, `2` crossing, `3` Thaddius; who he is on |
| `thaddius.side` | per player | `1` Stalagg, `2` Feugen |
| `thaddius.stalaggtank`, `thaddius.feugentank` | raid | The owner of each add |
| `thaddius.stalagg.opened`, `.braked`, `thaddius.feugen.opened`, `.braked` | raid, per player | The tank lead at each add |
| `thaddius.held` | raid | The held add, `0` none |
| `thaddius.shifts`, `thaddius.burst` | raid | Shifts landed; `1` once cooldowns are free |
| `thaddius.camp` | per bot | `minus`, `plus`, `minus far`, `plus far`, `feet`, `no charge`, `crossing` |
| `thaddius.target`, `thaddius.defensive` | per bot | The resolver's pick, `none` under a hold; the tank button |

`tools/botobs/bosses/thaddius.py`: `--split` (who waited at his place at the pull; each add's platform, tank and half), `--adds`
(falls, revivals, holds), `--crossing`, `--charges` (walks per shift, late ones, casts that ran over, flights), `--burst`, `--tanks`,
`--deaths`, `--summary`.
Its flaws: "no note" for the split when that was written before the pull opened the trace, and a Polarity Shift that lands after the
kill counts everybody as late.

# Heigan the Unclean

Slug `heigan-the-unclean`, prefix `heigan` ([Naxxramas](README.md)). Code: `src/Ai/Raid/Naxx/Heigan/`. Script `boss_heigan.cpp`,
eruptions in `instance_naxxramas.cpp`.

## Mechanics

Boss 15936 (40-player raid 351005), health 3.99M (10) / 12.06M (25), no berserk, no adds. He starts on the ledge.

| | Slow dance, 90 s, in the arena | Fast dance, 45 s, on the ledge |
|---|---|---|
| Eruptions | 15 s, then every 10 s, last at 85 s | 7 s, then every 4 s, last at 43 s |
| Safe place | 1, 2, 3, 4, 3, 2, 1, 2 | 1, 2, 3, 4, 3, 2, 1, 2, 3, 4 |
| Spell Disruption 29310 | From 12-15 s every 10 s, 30 yd exact: casts take four times as long for 10 s | None |
| Decrepit Fever 29998 / 55011 | 17 s, then every 22-25 s, 20 yd exact: half the maximum health, 3.0k / 4.5k every 3 s for 21 s, a disease | None |
| Plague Cloud 29350 | None | From 1 s: 30122 for 7.5k every 2 s within 21 yd of him |

- **Eruption 29371**: 6.7-7.4k within 6 yd of each floor object in the three other sections. The order carries no chance, so it follows from the
  start of the dance.
- **The fast dance** teleports him up, passive but attackable. When it ends he turns aggressive and **walks** down: nothing teleports him.
- He reaches 7.5 yd, so 30 yd spells hit him from 39 yd.

40 players: the same dance, Spell Disruption 25 yd, three players teleported away at 40 s.

## Places

| Place | Spot | Room |
|---|---|---|
| 1, 2, 3, 4 | (2794.9, -3668.1), (2775.5, -3674.4), (2762.3, -3684.6), (2756.0, -3704.0), z 273.67 | 12.0 / 3.9 / 11.6 / 8.8 yd to the next section; steps 20.4 / 16.7 / 20.4 yd |
| Ledge | (2794.3, -3706.7) z 276.5 | 37-39 yd from each place, 19 yd from the nearest floor object; 42 yd to place 1 |

The boss tank parks within 2 yd of the place, melee within 3, or 2.5 yd in towards him when he is out of their reach: he stands 8 to 11 yd
off, they reach 10.3. Ranged and healers dance 2.5 yd in towards the ledge, since from the place itself he is up to 39.3 yd away. Shamans who deal damage
stand 3 yd towards the arena on the ledge: their shocks reach 25 yd.

## The dance

- **Clock** (`Jobs/HeiganClock.cpp`): from the pull (slow, above 99% health) or a change of dance. He is in the fast one while passive or in the cloud.
- **Step** 0.25 s after each eruption to the next safe place. After the last one of a dance everybody but the ranged goes to place 1, the first safe one of the next.
- **Boss tank**: first gets him, for 8 s at most, then walks to place 1. From then on he never leaves the dance and taunts from it.
- **Ranged and healers**: ledge from the pull and from 43.25 s of the fast dance; to place 1 at 85.25 s of the slow one.
- **Without a clock** (nobody saw the pull): ledge while he is in the arena; the boss tank stays with him.
- **Casts**: spells with a cast time and channels only if they end before the bot's own next step; none on the way. Instants and melee abilities always.
- **No charges, no Killing Spree** from a place: they end beside him, often in the next section.
- **Late**: whoever cannot walk it before the next eruption or the cloud uses Nitro Boosts, Sprint or Dash (`heigan.hurry`). The class leaves those alone.
- **Aspect of the Pack**: the first hunter from the start of the fast dance to 41 s, unless a player's hunter has it on. No other Pack or Cheetah: a daze kills.

## Tanks, fever, cooldowns

- **One tank.** The second dances, hits under the [tank lead](README.md#tank-lead), never taunts, and takes over when the first dies.
- **Redirects** wait from the start of the fast dance to its last eruption, so that they are ready when he comes down.
- **Decrepit Fever**: tank first, then one patient per curer, by guid (`DiseasedFor`). The class cures are off, and the one who has the tank drops his cast.
- **Tank button**: the fever is 2 s old and still on him.
- **Cooldowns and Heroism**: with the start of damage. Held when the slow dance (for ranged: their time on the ledge) has less than 15 s
  left, and in the fast dance; free below 10% health.

## Decisions

| Choice | Why |
|---|---|
| Ranged on the ledge | Out of Spell Disruption, and no step costs a cast |
| Casts are refused, not cut | A bot's AI sleeps while it casts, so a step cannot interrupt. A slowed Arcane Blast once held a mage at place 3 for 6 s of the fast dance |
| Leaving at 85.25 s | The first cloud hit comes at 91 s at the earliest, and 21 yd are 3 s |

## Tried and dropped

- **A dance keyed on him casting Eruption**: the floor casts it, so it never moved.
- **The phase read off his place**: he starts on the ledge and walks off it after every fast dance, so it was wrong at the pull and after each of those.
- **Leaving the ledge at 78 s**: 7 s of casting lost, one more eruption to dodge, and a late Decrepit Fever hit 21 players instead of the melee.
- **No abilities in the last 2.5 s before an eruption**: melee and tanks lost two thirds of their casts in that time.
- **Melee and tank free to move in the fast dance**: they walked into the cloud 2-7 times a pull.
- **Places at z 264**: 9.7 yd under the floor.

## What a trace answers

**Eruption damage is in no trace**: the server logs a game object's hit past the hook that records them. The reader takes it from the health of those in an
erupting section.

| Key | Shape | Says |
|---|---|---|
| `heigan.phase`, `heigan.clock` | raid | `1` slow, `2` fast; `1` when the bots know the eruption times |
| `heigan.place` | raid | Safe place for the next eruption, `0` without a clock |
| `heigan.holder` | raid | Who he is on |
| `heigan.opened`, `heigan.braked` | raid, per player | The tank lead |
| `heigan.fevered` | raid | Players with Decrepit Fever |
| `heigan.pack` | raid | The hunter with Aspect of the Pack |
| `heigan.burst.held.melee`, `heigan.burst.held.ranged` | raid | `1` while their cooldowns wait |
| `heigan.job` | per bot | `boss tank`, `boss tank, free` (before he has him), `dances`, `ledge`, `free` |
| `heigan.hurry`, `heigan.defensive` | per bot | The speed button; the tank button |

`tools/botobs/bosses/heigan_the_unclean.py`: `--dance` (**eruption and cloud hits**), `--ledge` (when the ranged left and came back), `--casts` (per role, and
just before an eruption; melee out of his reach), `--fever`, `--pack`, `--burst`, `--tanks`, `--deaths`, `--summary`.

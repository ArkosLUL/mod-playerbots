# Grobbulus

Slug and prefix `grobbulus` ([Naxxramas](../naxxramas.md)). Code: `src/Ai/Raid/Naxx/Grobbulus/`. Script `boss_grobbulus.cpp`.

## Mechanics

Boss 15931 (40-player raid 351003), health 3.81M (10) / 12.42M (25), berserk at 12 / 9 min. One phase. Room centre C (3281.23, -3310.38),
floor 292.6, open all round to 45 yd.

| Ability | Script | Bots |
|---|---|---|
| Poison Cloud 28240 (creature 16363 / 351089) | Every 15 s under him, stays 75 s. Radius `2 + 1.2 x (combat reach - 2)`: 6.5 yd after 15 s, 11 after 30, 20 after 60. 2.8-3.2k / 3.7-4.3k a second | He moves on, the others leave it |
| Mutating Injection 28169 | From 20 s on, every 18 s at full health, 6 s at none. A random player, never his victim. Runs 10 s, a disease | Own spot, then a dispel |
| Mutagen Explosion 28206 | When the injection ends, **by a dispel too**: 9.5-10.5k within 20 yd, and a cloud at the player's feet | Nobody near |
| Slime Spray 28157 / 54364 | At 10 s, then every 20 s: 42° in front, 46.5 yd, one Fallout Slime per player hit | Only the main tank in front |
| Fallout Slime 16290 (351067) | 76k / 189k health, 600 damage within 15 yd every 2 to 3 s | Off-tank and half the ranged |

## Play

- **Stops** (`grobbulus.stop`): 12, 35 yd from C, 30° apart. The first is the one nearest to him; one on as soon as a new cloud lies under
  him, the way round he always took. Once he stands there, the main tank steps 5 yd outside him, so he faces the wall. He stands 32 to 33 yd
  from C: his full-grown clouds end 12 yd short of it.
- **Ranged and healers** at C, 5 yd. If a cloud reaches it, all go to the nearest dry place up to 15 yd away.
- **Melee and the off-tank** behind him on C's side, turned up to 90° when a cloud is in the way. They chase him while he moves.
- **Injection** (`grobbulus.spot`): fixed when it lands. The nearest place, 26 to 42 yd from C, that is 21 yd from everybody (another
  injected bot counts at its spot), 4 yd outside every cloud and 20 yd from his next three stops. A way through a cloud counts 15 yd more.
- **Dispel** once the player is at the spot with nobody within 21 yd: melee first, ranged last. The first healer with a disease dispel in
  reach, then any other bot. A player with an injection is dispelled by the same rule.
- **Slimes**: the off-tank takes one that no tank has and holds it 22 yd from C, 40° ahead of him. Every second ranged dealer kills
  them, from three slimes on all of them. The off-tank never taunts the boss while a tank has him.
- **Cooldowns** (`grobbulus.burst`) wait until he stands at his first stop, 15 s at most.
- **Brake** (`grobbulus.brake`): a melee over 90% of the main tank's threat stops hitting him until it is under 80%, as on Patchwerk. A
  death knight once drew him 1 s before the first Slime Spray: it hit 23 of 25, and their slimes killed the raid.
- **Tank button** (`grobbulus.defensive`): under 50% health in the 2 s before a Slime Spray.
- **Raid cooldown**: within 5 s of a blast that hit somebody else, by the shared low-raid rule.

## Decisions

| Choice | Why |
|---|---|
| Stops 35 yd from C, not 40 | He stops 2 to 3 yd short of the tank, and a 30 yd spell reaches 38 yd to his middle. With 40 he would stand 37 yd from C, too far for half the camp |
| A stop per cloud, not per clock | A clock of its own ran out of step with his 15 s |
| Injected ranged cast only as far as they reach | Their spot is on the far side of C, out of range of him |

## Tried and dropped

- **Injected melee 18 yd off, injected ranged behind him**: the blast reaches 20 yd. In a 25-player pull all seven injections hit others,
  up to twelve at once.
- **8 stops** (27 yd apart).

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `grobbulus.holder` | raid | Who he is on |
| `grobbulus.stop` | raid | The stop, 0 to 11 |
| `grobbulus.burst` | raid | `1` once damage cooldowns are free |
| `grobbulus.brake` | per bot | `1` while a melee holds back for the tank's threat |
| `grobbulus.spot` | per injected bot | Its place, `0` when the injection is gone |
| `grobbulus.target`, `grobbulus.defensive` | per bot | The resolver's pick; the tank's button |

`tools/botobs/bosses/grobbulus.py`: `--stops`, `--injections` (**way to the spot, who was near, who was hit**), `--clouds`, `--spray`,
`--slimes`, `--burst`, `--buttons`, `--tanks`, `--deaths`, `--summary`.

# Anub'Rekhan

Slug `anub-rekhan`, prefix `rekhan.` ([Naxxramas](../naxxramas.md)). Code: `src/Ai/Raid/Naxx/Anubrekhan/`; nodes
`anub'rekhan` aspect of the pack, tank cooldown, swarm position, redirect threat, frost nova, guard place,
position, choose target. Script `boss_anubrekhan.cpp`. C is the room centre (3272.49, -3476.27, 287.08); he spawns
36 yd east of it.

## Mechanics

Boss 15956 (40-player raid 351009), one phase, berserk at 10 min. Health 2.90M (10) / 8.79M (25). Combat reach 10 yd.
Speed 7.0 yd/s normally, like a player's.

| Ability | Script | Bots |
|---|---|---|
| Impale 28783 / 56090 | 15 s, then every 20 s: 4.8-7.3k and a throw into the air in a **29° cone from him, 46.5 yd to a player's centre**, at a random player, tanks too | Spaced by bearing; nobody dodges |
| Locust Swarm 28785 / 54021 | 70-120 s, then every 90 s: 3 s cast, up 16 / 20 s, slows him to 6.0 yd/s on both sizes. A pulse every 2 s (28786 / 54022) hits all within **25 / 30 yd of his centre**: 6 s nature damage, stacks to 99, silences and pacifies | The kite, below |
| Crypt Guard 16573 (351082) | 25: two stand by him at the pull; 10: one at +17.5 s; both: one more at (3331.2, -3476.6) 3 s after each swarm's cast starts. 235k / 521k health, a three-target cleave, Frenzy 8269 under 30%, Acid Spit 28969 / 56098 stacking on its tank. Immune to stun, root and snare | The second tank's; first kill |
| Corpse Scarab 16698 (351083) | 10 from every dead guard, 5 from every dead **player**, at the corpse, onto random players. Many drop through the floor (z 120-167) and stay in combat there at full health | Frost Nova, then area damage; one 10 yd below the floor is ignored, or the melee stand above it for the rest of the fight |

A creature's area spell adds no target size, so the swarm's reach is exact. `avoid aoe` sees neither Impale nor the
swarm ([pitfalls](../../engine/pitfalls.md#things-the-bot-cannot-see)).

## Duties

- **Boss tank**: 9 yd north-east of his spawn until the first swarm, so he faces away from the raid; later where the
  last kite ended. A human tank who holds him takes the duty.
- **Ranged and healers** (`slot`): 22 / 26 yd from him, on bearings spread over 240° towards C. The bearing is latched
  until the next swarm and the place moves only once he drifted it 8 yd.
- **Guard tank**: takes every guard no tank holds, newest first, and stands 10 yd from him, 45° behind his outer side:
  15 yd put the guard out of spell range from the far slots.
- **Targets**: a player's skull, guards by lowest guid, scarabs (on a healer first, then on others), then him. Tricks
  and Misdirection go to his tank for 10 s, then to whoever tanks the bot's own guard or boss target.
- **Bursts** are held in a swarm and from 15 s before a predicted one, not once he is nearly dead.

## Locust Swarm

- **His tank** leaves on the cast bar round a circle of 43 / 45 yd on C, away from the side he stands on, and walks on
  only while he is within reach + 2 yd.
- **A hunter** (`pack`) stands on C's edge nearest that tank with Aspect of the Pack up from the cast to the end; the
  class aspects are blocked meanwhile. The aspect reaches 40 yd plus body sizes, and dazes only on direct hits.
- **The guard's tank** takes it to a wall place 35 yd from C, 70° behind the run; melee kill it there and wait there
  without a target.
- **Ranged and healers** stack on C in a 4 / 2 yd ring, from 3 s before each predicted swarm (from the cast on the
  first), and shoot the guard, then him.
- **Tank buttons**: one a swarm, without a pack hunter or once he is inside the reach by 2 yd. The guard's tank has one
  at 5 Acid Spit stacks or in Frenzy, at any time.

## Decisions

| Choice | Why | Alternative |
|---|---|---|
| Pack for the whole swarm | On a circle the slowed boss cuts the corner: model 0-1 pulses, against 4-7 when it is dropped once the tank is ahead and 7-9 without it | The user's "until he is far enough ahead" |
| Tank place north-east of the spawn | Model: no pulse at the first swarm, against 1-2 from due east | At his spawn's outer side |
| Nobody dodges Impale | **Tried and reverted**: moves in a 3 s pre-warning cost more casting than the splash | - |
| Bearing latched | **Tried and reverted**: read anew each tick it threw bots between the ends of the arc | - |
| Stack on C | **Tried and reverted**: a stack anchored on him trailed his run and he swept through it | - |
| One Impale on the stack each swarm | 20 s window against a 20 s period | - |

Class movement is off for every placed bot, or `reach melee`, `reach spell` and the healers' walk to the kiting tank
pull them out of the stack.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `rekhan.phase`, `rekhan.holder` | raid | `1` normal, `2` swarm up, `3` its cast; who he is on |
| `rekhan.swarms`, `rekhan.pack`, `rekhan.bursthold` | raid | Swarms begun; the hunter with the aspect duty; `1` while cooldowns wait |
| `rekhan.duty` | per bot | `boss`, `kite` walking, `ahead` far enough, `guard`, `guard wall`, `pack`, `wall`, `stack`, `slot`, `free` |
| `rekhan.target`, `rekhan.defensive` | per bot | The resolver's pick; the tank button |

`tools/botobs/bosses/anub_rekhan.py`: `--swarms` (cast and up times, the tank's delay and nearest gap against the
reach, seconds of the aspect, the guard's tank at the wall, everyone a pulse hit); the summary has a line per swarm.

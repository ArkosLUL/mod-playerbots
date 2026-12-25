# Anub'Rekhan: proposed play

Audit: [../audit/anub-rekhan.md](../audit/anub-rekhan.md). Facts: [../facts/anub-rekhan.md](../facts/anub-rekhan.md). Guides:
`wt25`, `wt10` (Warcraft Tavern boss pages), `ov25`, `ov10` (its raid overviews), `bc25`, `bc10` (wowtbc.gg raid
pages, `naxxramas.wtbc*.md`). C is the room centre (3272.49, -3476.27). "Model" is a calculation, not a measured pull.

**The fight here.** 2.90M health on 10, 8.79M on 25, berserk at 10 min. One phase: Impale every 20 s, a Locust Swarm after
70 to 120 s and then every 90 s. A 25-man raid at an estimated 60-75k damage per second kills him in about 2:15 to 2:45
with the guards, so it sees one or two swarms.

| # | Mechanic | Guides | What our server does | What our bots do today | Proposed play |
|---|---|---|---|---|---|
| 1 | Where he is tanked | At his spawn, guards close by for cleave, nobody but tanks in front (`wt25, ov25`) | Spawn 36 yd east of C, reach 10 yd | Wherever the main tank stands | Main tank holds him at his spawn, back to the wall, so he faces east and the raid is behind him |
| 2 | Tanks | 1 on him, 1 or 2 on guards (`wt25`) | 2 guards at the pull on 25, 1 at +17.5 s on 10, 1 more per swarm | Same | 2 tanks on both sizes. No swap |
| 3 | Pull | Both tanks run in together (`wt25`) | The guards join by his call for help | Generic opener | As the guides, with the shared opener: hunters and rogues redirect to the main tank |
| 4 | Impale | Half circle, nobody in line with him and another player (all) | 29° cone from him, 46.5 yd to a player's centre, random player, 4.8-7.3k and a throw into the air | Fixed slots 20-28 yd out over 240° | Keep the slots and the latch. Space them by bearing only. Nobody dodges it: a step costs more casting than the hit |
| 5 | Kill order | Guards first, then him; scarabs with area damage (all) | Guard 235k / 521k health, stacks Acid Spit on its tank, 10 scarabs from each corpse | Guards by lowest guid, then scarabs, then him | Keep. Melee and ranged on the same guard. A player's skull wins |
| 6 | Guard place | Beside him, facing away from the raid (all) | Cleave hits 3 targets, 110% | 15 yd beyond him | Keep outside swarms |
| 7 | Scarabs | Frost Nova, then area damage (all) | They run at random players; 25,200 health on 25, 2 on 10 (broken data, 12,600 is right; see `thaddius.md`) | One by one | Mages nova where the guard dies, area damage on 3 or more. Never stand to wait for them |
| 8 | Locust Swarm: main tank | Run along the edge, 30 yd ahead; Aspect of the Pack (all) | 3 s cast, then 16 / 20 s; reaches 25 / 30 yd; stacks every 2 s, silences. He runs 6.0 yd/s | Starts when the aura is up, at 7.0 yd/s. Model: hit by every pulse, about 75k | **Question 1.** Leave on the cast bar; one hunter gives Aspect of the Pack; walk on only while he is closer than the reach + 2 yd. Model: 0 or 1 pulse |
| 9 | Locust Swarm: guard and its tank | Opposite side of the room (`wt25, ov25`) | New guard 3 s after the cast begins, at (3331.2, -3476.6) | Dragged along with him, in the swarm | **Question 1.** Off tank takes both to the wall he is leaving, 35 yd from C, 70° behind his start |
| 10 | Locust Swarm: melee | On the guard, not on him (`wt25`) | - | Idle on C | **Question 1.** Kill the guard at the wall |
| 11 | Locust Swarm: ranged, healers | Middle of the room, shoot the guard or him (all) | His nearest point to C in the model: 36 yd with a slow tank, about 31 yd with a fast one on 25 | Idle on C, 5 yd ring | On C, 2 yd ring on 25 and 4 yd on 10; ranged shoot the guard, then him. The one Impale on the stack is accepted, as today |
| 12 | Tank cooldowns | None named; defensives in the guard's Frenzy (`wt25`) | Guard Frenzy under 30%, Acid Spit stacks | None | One button per swarm for the main tank if he is hit at all; one for the guard tank at 5 stacks or in Frenzy |
| 13 | Raid cooldowns, Heroism | Silent | Berserk is far away | Burst at the pull | Heroism at the pull after the tanks' 3 s. Hold personal cooldowns in the 15 s before a swarm and during it |
| 14 | Dispels, interrupts | None | Nothing to dispel or kick | None | None |
| 15 | After a wipe | - | Dead players leave 5 scarabs each; guards vanish with his reset | Slots reset per bot | Swarm state and slots in the raid state, dropped on reset |

## Questions for the user

**1. What should the raid do during Locust Swarm?** You tuned this part yourself in August, so I ask before changing it.
Anub'Rekhan moves at 6 yards a second during the swarm and your main tank runs at 7. The swarm reaches 25 yards on 10 players
and 30 yards on 25 players. So the tank never gets out of it: by my calculation every pulse hits him, for about 75,000
nature damage in total, and he is too far away for the healers. Nobody has measured this in a pull yet. The off tank also
follows the boss with the new Crypt Guard, so he stands in the swarm too, and the other damage dealers do nothing for 16 to
20 seconds.

- **A. Full guide play (recommended).** The main tank leaves when the 3 second cast starts, and one hunter turns on Aspect of
  the Pack until the tank is far enough ahead. The off tank takes the new Crypt Guard to the opposite wall, and melee and
  ranged kill it there. The tank takes almost no swarm damage, and the raid loses almost no damage time. Without a hunter,
  the tank still leaves at the cast and uses one defensive cooldown.
- **B. Only the off tank and the damage dealers change.** They kill the Crypt Guard at the opposite wall, and the main tank
  runs as today. He still takes the full swarm.
- **C. Keep today's play.** We look at it again after the first recorded pull.

## Assumptions

1. Two tanks on both sizes, no tank swap.
2. Guards die before the boss; the raid never leaves the last guard alive to keep him company.
3. Nobody dodges Impale, and nobody moves ahead of its clock (tried and reverted).
4. The stack for the swarm is a fixed place, never a point that follows the boss (tried and reverted).

## Places

| Who | Where | navprobe |
|---|---|---|
| Swarm stack | C, z 287.08 | On mesh, path and sight clear |
| Kite circle | 43 yd round C on 10, 45 yd on 25 | 32 of 32 points on mesh at 40, 41, 42, 43 and 45 yd. 43 yd: all in sight of C, lowest floor 286.26. 45 yd: slope down to 284.4, 4 of 32 points hidden from C |
| Off tank and new guard in the swarm | 35 yd round C, 70° behind the boss's bearing at the cast, on the side he runs away from | 32 of 32 points on mesh, level and in sight of C. Model: 40 yd from him at the nearest |

## Numbers a lane may tune

- Kite radius 43 to 45 yd: smaller keeps healers in reach (40 yd plus reaches), larger keeps the 25-man stack out of the swarm.
- Gap the tank keeps: swarm reach + 2 yd. Too large a gap makes the boss cut through the middle.
- Stack ring 2 yd / 4 yd; ranged ring 20 to 28 yd; drift band 8 yd; burst hold 15 s before a swarm.

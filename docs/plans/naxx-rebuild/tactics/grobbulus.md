# Grobbulus: proposed play

Audit: [../audit/grobbulus.md](../audit/grobbulus.md). Facts: [../facts/grobbulus.md](../facts/grobbulus.md). Guide tags as in
[instructor-razuvious.md](instructor-razuvious.md). C is the room centre (3281.23, -3310.38). "Injection" is Mutating Injection.
"Model" is a calculation, not a measured pull.

**The fight here.** 3.81M health on 10, 12.42M on 25, berserk at 12 / 9 min. One phase: a poison cloud under him every 15 s that grows
for a minute, and injections that come faster as he gets weaker. Model: dead after 2:20 to 2:40, with 9 clouds of his and 12 injections.

| # | Mechanic | Guides | What our server does | What our bots do today | Proposed play |
|---|---|---|---|---|---|
| 1 | Pull | Pull him away from the ramp, straight to a wall (`wt25, wt10`) | Patrols ramp and room; brings all living giants with him | Where met | Pull while he is in the room, all six giants dead. Main tank takes him to the nearest stop of the circle |
| 2 | Tanks | 2: one on him, one for slimes (all) | - | 2, no job for the second | 2 on both sizes. No swap. The off-tank damages him between slimes |
| 3 | Where he is tanked | Along the walls, round the room (all) | Flat square, about 105 by 110 yd | 8 stops, 35 yd from C | 12 stops, 40 yd from C, clockwise as today. He stands about 32 yd from C, so a full-grown cloud ends 12 yd from C |
| 4 | When he moves | After each cloud (all) | Cloud every 15 s; 6.5 yd big when the next one comes, 11 at 30 s, 20 at 60 s | By a clock that is not in step | One stop on (16.6 yd) as soon as a new cloud lies under him. Otherwise the tank stands |
| 5 | Facing | Away from the raid, always (all) | Spray: 42° cone, 46.5 yd, one slime per player hit | Nobody turns him | Tank on the outside, he faces the wall. Nobody else ever in front |
| 6 | Melee | One stack behind him (all) | - | Anywhere round him | Behind him on the side of C. The stack follows him, which costs them about 2 s per stop |
| 7 | Ranged, healers | One stack (all) | He is 32 yd from C at every stop | At C, 5 yd | Same, C within 5 yd. They never move except with an injection |
| 8 | Injection: where to | 20 yd away from all, back along the way they came (`wt25`); next to the last cloud (`bc25`) | Blast 9.5-10.5k, exactly 20 yd, after 10 s or at a dispel, and it leaves a cloud | 18 yd, or behind him into the melee | The nearest spot 21 yd from every other player, 4 yd outside every cloud, 20 yd away from the next three stops. Melee: back along the circle. Ranged: about 30 yd from C on the far side from him |
| 9 | Injection: dispel | As soon as the player is clear (`wt25, wt10`) | A disease. A melee bot loses 10 s of damage, about 1 in 19 bots all the time | Never | Dispel once the spot is reached and nobody is within 21 yd. Ranged keep casting there, so they are dispelled last. Never earlier |
| 10 | Injected tank | Not named | Never his victim, but the off-tank can get it | Like melee | Off-tank leaves his slime and goes, like melee |
| 11 | Clouds | Never stand in one (all) | 2.8-3.2k / 3.7-4.3k a second | Nothing | Every bot leaves a cloud by its real size now plus 2 yd. Main tank only with his next stop |
| 12 | Fallout Slimes | Off-tank takes them out of the melee, ranged kill them (all) | 76k / 189k health, 15 yd poison, about 600 per 2 to 3 s | Generic | As the guides. One slime every 20 s: one tank, half the ranged, dead in about 6 s |
| 13 | Heroism, cooldowns | Heroism in the fight (`wt25`) | Late injections come every 7 s | At the pull | At the pull, when he stands at his first stop: the end of the fight is the hard part |
| 14 | Tank and raid cooldowns | - | Spray 12-13k on the tank every 20 s | None | Tank: one button when he is under 50% as a Spray is due. A raid cooldown only if a blast hits more than one player |
| 15 | Interrupts | None | Nothing to kick | None | None |
| 16 | After a wipe | - | Clouds and slimes vanish with his reset | The clock stays | Stop number and injection spots in the raid state, dropped on reset |

## Questions for the user

None. All guides play him the same way, and today's two injection rules hit the raid.

## Assumptions

1. Two tanks, two healers on 10 and four on 25.
2. The two sizes play alike. Plan with 20 yd clouds on both; on 25 they stay 3 yd smaller.
3. A real player with an injection is dispelled by the same rule: only when nobody is within 21 yd.
4. A real player who tanks him leads: bots follow his place and count the stops from there.
5. The 40-player version keeps its own cloud script and gets the same play by name.

## Places

| Who | Where | navprobe |
|---|---|---|
| Main tank | 12 stops, 40 yd round C, every 30° | 12 of 12 on mesh, floor 292.595, clear sight to C. 45 yd: 24 of 24 as well |
| Ranged and healers | C, 5 yd | Today's place. Full-grown clouds of his end 12 yd away |
| Injected ranged | About 30 yd from C, opposite him | Circles of 35 and 40 yd are clear all round, so the room allows it everywhere |

The ramp corner (3228, -3364) lies outside the circle: the nearest stop is 38 yd from it.

## Numbers a lane may tune

- Circle 35 to 45 yd; 8 to 12 stops (step 17 to 25 yd at his feet). A larger step costs melee more walking, a smaller one leaves them
  less room between clouds.
- Injection distance 20.5 to 23 yd; cloud margin 1.5 to 4 yd.
- How many ranged turn to a slime: enough to kill it in 4 to 8 s.

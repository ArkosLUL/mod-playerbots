# Gluth: proposed play

Audit: [../audit/gluth.md](../audit/gluth.md). Facts: [../facts/gluth.md](../facts/gluth.md). Guide tags as in
[instructor-razuvious.md](instructor-razuvious.md). "Wounds" are stacks of Mortal Wound. The kiter is the player who keeps the zombies
away from him. "Model" is a calculation, not a measured pull.

**The fight here.** 3.63M health on 10, 10.97M on 25, berserk at 6 min. One phase. Zombies come every 10 s, and each one he eats heals him
by 5%. Decimate at 1:50 on 10 and 1:30 on 25 takes everyone to 5% health. Model: dead after 2:10 to 2:30, so one Decimate.

| # | Mechanic | Guides | What our server does | What our bots do today | Proposed play |
|---|---|---|---|---|---|
| 1 | Pull | Main tank drops in first, raid right behind (all) | The fight starts with the first player in the room | Generic | As the guides. Main tank runs him to the door |
| 2 | Place | Far side, away from the grates (all) | Zombies need 55 / 49 yd to get in his reach | At the door | Same |
| 3 | Boss tanks | 2 (all) | - | 2, on 10 the second one 75 yd away | 2, side by side at the door on both sizes |
| 4 | Swap | After 3 to 4 wounds (`bc25`), "a few" (`wt25`) | One wound every 10 s, 15 s long, -10% healing each | At 5, one way only | The other tank taunts at 3 wounds if he has none left. Same rule both ways |
| 5 | Enrage | One hunter or rogue removes it at once (all) | Every 22 s; 25: +100% speed, +50% damage | All hunters at once | One hunter by order. No hunter: a rogue with Anesthetic Poison. Nobody: a tank cooldown |
| 6 | Zombie kiter, 25 | A paladin tank, or anyone who holds them all (`wt25`); the whole raid slows (`bc25`) | Two every 10 s, 8.0 yd/s, 1M health each | Third tank if there is one | Third tank, who takes a damage dealer's place |
| 7 | Zombie kiter, 10 | One kiter, any class (`wt10`) | One every 10 s, 6.0 yd/s | Nobody | **Question 1** |
| 8 | Kite circle | Back of the room (all) | He notices a zombie within 20 yd | Near the ranged | Moved to the back, see places: 54 yd from him, 26 from the ranged |
| 9 | Slows | Earthbind, Frost Trap, Frost Nova (all) | Zombies can be slowed, rooted, stunned | Traps at the ranged | One Earthbind Totem and one Frost Trap in the middle of the circle, renewed. Nothing on a zombie that is under way from the grate |
| 10 | Healthy zombies | Not killed, kited (all) | 0.65M / 1.3M with our x1.3 | Hunters shoot them | Only the kiter touches them |
| 11 | Decimate: tank | Heal or shield him first; health cooldowns **after** it (`wt25, wt10`) | He is stunned for 3 s, then hits | Nothing | Known clock. Healers finish casts at the 3 s mark: all on the tank first. The tank presses Last Stand or its like at once, and a damage reduction button just before he moves. Shield (discipline) within the 3 s |
| 12 | Decimate: zombies | Everyone on them, area damage (all) | They walk 2.5 yd/s to him, 5% health left | One after the other | Every damage dealer on a zombie, nearest to him first, each one a different one; area damage on groups. Model: 9 s before the first is in reach |
| 13 | Decimate: raid | Healthstones (`wt10`) | Nothing else hits the raid | Heals | Raid heals after the tank is above 60%. No healthstone for damage dealers |
| 14 | Ranged, healers | Stacked away from him, off the grates (all) | - | Two places, 3 yd | Same places, nobody moves |
| 15 | Heroism, cooldowns | Silent | Berserk far away | At the pull | At the pull. Personal cooldowns that are ready again at Decimate are held for it from 15 s before |
| 16 | After a wipe | - | Zombies vanish | Per-bot clock | Swap, kiter, clock in the raid state, dropped on reset |

## Questions for the user

**1. Who should keep the zombies away from Gluth when we play with 10 players?**
Every 10 seconds one zombie climbs out of the floor and runs to Gluth. If he eats it, he heals 5% of his health. Both tanks are busy with
Gluth, so today nobody holds the zombies. By my calculation he can eat 11 of them before Decimate, the moment when all zombies drop to 5%
health and the raid kills them. That would heal him for about 2 million, more than half of his health.

- **A. One ranged damage dealer runs in circles with them, a hunter if we have one (recommended).** On 10 players the zombies are slower than a
  player, so this is safe. We lose most of the damage of one bot, about 600,000 over the fight, but he does not get the 2 million back.
- **B. A third tank does it.** That is the safest way to hold them. But the raid then has five damage dealers instead of six, and every
  10-player test group for this boss needs a third tank.
- **C. Nobody, and the raid just kills him.** Simple, but the fight gets about a minute longer, and it goes wrong if a few more zombies
  arrive.

## Assumptions

1. 25-player test groups for this wing have a third tank. On 25 the zombies are faster than players, so a damage dealer can't kite them.
   Without a third tank, the ranged with the most slows kites.
2. No Fear Ward, and further tanks beyond the third kite too (settled earlier, `naxxramas.md:133-141`).
3. If the kiter dies, the next in the same order takes over in the same tick.
4. A real player who holds the zombies is the kiter; no bot takes them from him.
5. The 40-player version finds him and the zombies by name.

## Places

Navprobe, map 533. Floor 297.76 at the door. The spawn grates are at (3267.9, -3172.1), (3253.2, -3132.3) and (3308.3, -3185.8).

| Who | Where | navprobe |
|---|---|---|
| Holder | (3331.48, -3109.06), as today | On mesh, clear sight to ranged and healers. He then stands near (3321, -3119) (Model) |
| Second boss tank | Within 5 yd of the holder, at his side | Same floor |
| Ranged, healers | (3301.45, -3139.29), (3303.09, -3135.24), as today | On mesh, clear sight, 28 and 24 yd from him |
| Kite circle | 12 points, 12 yd round (3282, -3157) | 12 of 12 on mesh and in sight of the healers. 54.5 yd from him, 26 from the ranged, 30 from the healers |
| Totem and trap | (3282, -3157) | On mesh |

With the old circle, 41 yd from him, a decimated zombie at the near edge reaches him after about 3 s. With the new one it needs 9 to 18 s.

## Numbers a lane may tune

- Swap at 3 or 4 wounds. Circle 10 to 14 yd. Hold of cooldowns before Decimate 10 to 20 s.
- Share of the raid that goes back to him before the last zombie is dead: from 2 zombies left on.

# Noth the Plaguebringer: proposed play

Audit: [../audit/noth-the-plaguebringer.md](../audit/noth-the-plaguebringer.md). Facts:
[../facts/noth-the-plaguebringer.md](../facts/noth-the-plaguebringer.md). Guide tags as in [anub-rekhan.md](anub-rekhan.md).

**The fight here.** 3.63M health on 10, 10.97M on 25. 110 s on the ground, then 70 s on his balcony with three waves of adds, and so
on. Berserk when he comes down for the fourth time, about 9 min after the pull. The play the user settled in his own raids stays; the rows below
repair what never worked and add what is missing.

| # | Mechanic | Guides | What our server does | What our bots do today | Proposed play |
|---|---|---|---|---|---|
| 1 | Where he is tanked | Near his spawn, raid in the middle (`wt25`) | Spawn (2671.65, -3489.11); blinks away on 25 | Where the main tank stands | Unchanged: no fixed place, the tank goes to him after each blink |
| 2 | Tanks | 1 on him, 1 or 2 on adds (`wt25`) | - | Same | 2 tanks, no swap. The main tank takes adds too when no other tank lives |
| 3 | Pull | Nothing special | Curse at 15 s, warriors at 14 s | Generic | Shared opener |
| 4 | Curse | Remove within 10 s or wipe (all) | 3 / 10 players at 15, 40, 65, 90 s; explodes 15 / 30 yd round the player | Decursers split by index | Keep; decurser k takes curses k, k + n and so on, and drops his cast for it. Tanks first, then healers |
| 5 | Blink, 25 players | Tank taunts, damage waits (all) | 26, 56, 86 s of each ground phase; threat gone | Window from the clock, taunt, everyone on him stops | Keep. The stop ends when he has attacked the tank for 1 s |
| 6 | Cripple, 25 players | Mass Dispel at once (`wt25, bc25`) | Everyone within 45 yd, 15 s; dispellable magic | Nothing | One priest casts Mass Dispel on the melee and the main tank as the window opens. Second priest on the ranged. Paladins cleanse the main tank first |
| 7 | Warriors | Off tank brings them to him, cleave (`wt25`) | 2 / 3 every 30 s, 104k / 130k health | Ranged kill them, melee stay on him | Keep (user's correction). The add tank stops his pack within 25 yd of the healers and stands still |
| 8 | Balcony, champions | Tanks collect them, area damage; ranged 25 yd away (all) | Shadow Shock 25 yd, Mortal Strike on the tank | Victims walk them to the add tank | Keep. Ranged and healers stay 26 yd from champions once a tank holds them |
| 9 | Balcony, guardians | Kill first (`bc10, ov25`) | Arcane Explosion, 1.5 s cast, 30 yd, 52k / 84k health | First in the order, no kick | Keep the order. Kick rota on each guardian's cast, melee first, then the ranged with a kick |
| 10 | Target order | Adds, then him | - | By role | Player's skull wins. Ranged: guardian, champion, warrior, him. Melee: him; on the balcony the add a tank holds |
| 11 | Tank buttons | Shields under Mortal Strike (`wt25`) | - | None | Add tank: one button from 3 adds on him or under 40%. Main tank: one if a blink leaves him crippled and under 50% |
| 12 | Heroism, cooldowns | Silent | He is untouchable for 70 s | At the pull, held on the balcony | At the pull. Personal cooldowns also held in the last 15 s before a balcony |
| 13 | After a wipe | - | Adds leave with his reset | Clock renewed after 10 s | Clock in the raid state, dropped on reset |

## Questions for the user

None. No source gives evidence against the play you settled, and the repairs don't change who fights what.

## Assumptions

1. Melee stay on Noth and ranged kill the adds, against the guides, because the user's raids settled it.
2. One priest does Mass Dispel at every blink: it has no cooldown in this client's data, only its 1.5 s cast. Paladins and Dispel Magic cover the rest.
3. Nobody spreads for a curse; removing it is the answer.

**Uncertain until a pull.** How many of the 10 places of a Mass Dispel hit the right players, with the melee spread by the blink. Whether the raid
needs more than two ground phases on 25 is unmeasured too.

## Places

No new coordinate. His spawn point: floor z 261.35 on a 3x3 grid, on mesh. The room clamp (60 yd round (2684.94, -3502.53)) stays.

## Numbers a lane may tune

- Blink window: 1.5 s before, up to 4 s after. Healer leash of the add tank 25 yd. Champion handover 10 yd. Ranged 26 yd from champions.

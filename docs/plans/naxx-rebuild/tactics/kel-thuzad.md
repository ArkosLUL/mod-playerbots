# Kel'Thuzad: proposed play

Audit of today's code: `../audit/kel-thuzad.md`. Server facts: `../facts/kel-thuzad.md`. Guide tags: `tools/guides/sources/naxx.json`
(`wt25`/`wt10` Warcraft Tavern, `wtbc25` wowtbc.gg, `almar`). "Middle" is (3716.19, -5106.58). "Tank side" is the direction from the
middle to the main tank, heading 166°.

**The fight here.** Phase one: 228 s of adds, he can't be hit. Phase two: 19.0M health on 25, 6.8M on 10, about 3 minutes at 110,000
damage a second; from 45% on, 4 Guardians on 25 and 2 on 10. No berserk.

| # | Mechanic | Guides | What our server does | Our bots today | Proposed play |
|---|---|---|---|---|---|
| 1 | Phase one, where | All in the middle (all) | Packs parked 55 yd out come when someone gets near | Within 20 yd of the middle | Keep. Healers 5 yd around the middle, ranged between 8 and 15 yd, spread over all sides |
| 2 | Soldiers (71) | Ranged kill them before they touch anyone (all) | Slow, 5.7k health; a touch is 5k on the whole raid | Second choice after weavers | Ranged: any soldier within 15 yd of a player first, the nearest one. Melee leave them |
| 3 | Soul Weavers (8) | Ranged, at a distance (all) | Slow; 197k health; in reach 7.5k and a 30 yd throw | First choice | After near soldiers: the weaver, from 28 yd on. Nobody waits in its reach |
| 4 | Abominations (12) | Tanks and melee; swap tanks when Mortal Wound stacks (`wt25`) | One every 18.5 s, 270k health, -10% healing per stack | Both tanks at one point | First tank takes the first, second tank the next. Melee on the one with less health |
| 5 | Interrupts | Every Frostbolt, by an order; everyone ready (all) | Every 2-10 s, 2 s cast, 30k on the tank. Volley can't be interrupted | All at once | Order by cooldown and range, melee first: one per cast, the next in line covers when the first is dead, frozen or chained. Mages get a row |
| 6 | Tank and boss | In the middle, tank in front (`wt25`) | He walks to his victim | Tank 7.2 yd from the middle at 166° | Keep |
| 7 | Frost Blast | Ranged 10 yd apart, melee in camps around him (`wt25`: one on each side, the tank's is the fourth) | At once on all within 10 yd of a random player, again from each victim after 1 s. 26% of max health a second, 5 s: a full victim without a heal dies at the 4th second | Melee 3 yd apart; two ranged rings; run away afterwards | Three melee camps 8 yd from him: both sides and behind, 11.3 yd apart. One ring of ranged and healers, 28 yd out with 13-16 players, 24 yd with up to 12. Nobody runs. Every victim gets its own healer at once, before any other heal |
| 8 | Detonate Mana | Spacing; melee step out (`wt25`) | 5 s, then the carrier's whole mana pool as damage to allies within 10 yd, 25k and more: deadly | Everyone runs, nothing else for 5 s | A ranged or healing carrier steps 3 yd outwards (31 yd from the middle, 11.9 yd to both neighbours), goes on casting and comes back. A melee carrier steps between two camps, 15 to 18 yd out, and comes back |
| 9 | Shadow Fissure | Leave the circle at once (all) | 4 yd. First blast after 2 s, then every 2 s for 10 s, deadly | 13 yd circle; a caster can't leave | Who stands within 5.5 yd stops the cast and steps to 6 yd, towards the middle on the ring, between two camps for melee. Everyone else goes on. Back when it is gone. The step avoids certain death |
| 10 | Chains (25 only) | Control all three at once: Cyclone, Polymorph and more (all) | 3 players, never his victim, 20 s, +200% damage, +500% healing | One druid, one victim | Lady Deathwhisper's duties: one controller per victim, renewed until it ends, area damage off near them. No damage on them, ever |
| 11 | Guardians | Off-tanks take them, damage stays on him (all) | From 45%+20 s, one every 5 s, 80 yd out, first on his victim. 8.2M health, tauntable | Each off-tank takes from the other | One off-tank taunts each as it comes within 30 yd and holds them behind the melee, 18 yd out. The next tank steps in if he dies or is chained |
| 12 | Kill order in phase two | Left-over adds, then him (`wtbc25`) | Only adds already fighting stay | The same | Soldiers, then him; weavers and abominations only for ranged and the tank who has them |
| 13 | Heroism | At 45% (`wt25`) | Guardians get stronger every 15 s | No plan | At 45%: the 40 s fall on the hardest part |
| 14 | Damage cooldowns | Save for 45% (`wt25`) | He dies about 80 s after 45% | Only under 45% | Those of 2 minutes and less at the start of phase two and again when ready; longer ones wait for Heroism at 45% |
| 15 | Tank cooldowns | - | A Frostbolt that gets through plus his melee, 30k + 33-45k before armour | None | One when a cast has no interrupter left; one for the off-tank from his third Guardian on |
| 16 | Raid cooldowns | Volley needs area healing (`wt25`) | 7-9k on everyone every 15-30 s | None | One for the second volley under 45%, one when three or more are under 40% or frozen |
| 17 | Class jobs | - | Totems don't pull adds | No totems in phase one | Totems allowed. Pets stay on a short leash in phase one |
| 18 | After a wipe | - | Adds go, he returns | Per-bot state | Per-instance state, cleared by the reset |

## Questions for the user

None. Every guide plays the parts we have to change the same way, and the server's numbers decide the rest.

## Assumptions

- The main tank's place and the "everyone in the middle" of phase one stay as today.
- Heroism at 45%, as every guide with an opinion says. It could also run when phase two starts; nothing here is a race.
- Two tanks are enough: four Guardians together hit softer than he does. A third tank deals damage.
- Chained raiders are never killed, only held.
- 10-player version: same play, no Chains, two Guardians, up to 12 on the 24 yd ring.
- 40-player version: same play with entries 351019 and 351073 to 351076; its script has the Chains commented out.

## Places

Navprobe, map 533: rings of 8, 14, 18, 24, 28 and 33.5 yd around the middle are on the mesh all round, settled height 141.3 inside,
142.0 from 24 yd on, with free sight to the middle. Path from the main tank to the Guardian place: 24.9 yd, normal.

| Who | Place |
|---|---|
| Main tank | (3709.19, -5104.86), today's |
| Melee camps, off-tank in the rear one | 8 yd from him: (3714.3, -5114.3), (3724.0, -5108.5), (3718.1, -5098.8). To the tank 10.8 yd and more |
| Ring of 16, 10.9 yd apart | 28 yd, first place 11.25° from the tank side: (3688.2, -5105.3), then every 22.5°. Healers on places 1, 4, 7, 9, 12, 15: every place has three healers in reach, tank and camps all six |
| Ring of 12 | 24 yd, first place 15° from the tank side, 12.4 yd apart |
| Guardians | (3725.5, -5122.0), 18 yd out, 135° from the tank side; 10.9 yd from the ring, 13.6 from the camps. On the ring of 12 leave the place behind it empty |

## Numbers a lane may tune

Soldier distance 15 yd; fissure 5.5 yd (never under 4.5); ring 27-29 yd; camps 7.5 to 8.3 yd from him (he is hit up to 8.8); Guardian
taunt from 30 yd; the interrupt order.

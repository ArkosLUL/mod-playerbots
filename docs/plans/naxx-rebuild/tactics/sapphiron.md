# Sapphiron: proposed play

Audit of today's code: `../audit/sapphiron.md`. Server facts: `../facts/sapphiron.md`. Guide tags: `tools/guides/sources/naxx.json`
(`wt25`/`wt10` Warcraft Tavern, `wtbc25` wowtbc.gg, `almar`). Distances run from his centre; he is huge: melee range is 24.8 yd.

**The fight here.** 17.0M health on 25, 5.4M on 10; berserk 15 min plus 35 s per flight, no concern. On the ground for 45 s,
then a flight of about 35 s, then 45 s again; under 11% he stays down. At 110,000 damage a second that is two flights on 25. Frost
Aura hits everyone for 1600 (10: 1200) every 2 s all the time.

| # | Mechanic | Guides | What our server does | Our bots today | Proposed play |
|---|---|---|---|---|---|
| 1 | Tank and place | One tank, turn him away from the entrance or to Kel'Thuzad's door, don't move him (all) | He comes 17.7 yd off his spawn; faces 256° | Tank at (3512.1, -5274.1) | Keep. The other tanks are damage dealers here |
| 2 | Cleave, Tail Sweep | Everyone on one side of him (all) | Cleave in front, every 10 s; tail cone 82° behind him to 30 yd, 2.5k and a throw | Two sides, some in front (after each landing) | One side for the whole fight: his right (heading 165°) |
| 3 | Where the raid stands on the ground | `wt25`: stacked for healing. `wtbc25`: spread on one side. `almar`: melee at the hind leg | Nothing on the ground hits a group except Chill patches | Two points, 5 and 30 yd | Ranged and healers on 17 places, each 10.5 yd from the next (**question 1**). Melee together at his hind leg, 8 yd out, 20° behind his flank and 28° clear of the tail cone |
| 4 | Life Drain | Decurse at once (all) | 5 players (10: 2) every 24 s, 5k per 3 s for 12 s, heals him double | Decurse below every walk; the victim walks away | Nobody walks. Mage, druid, resto shaman decurse above all other rows; two on the same victim never |
| 5 | Chill (Blizzard) | Step out; a tank may stay (`wtbc25`) | 3 yd patch for 10 s, 6k per 2 s, half speed; 2-3 blizzards at once walk at random | Random side steps | Shortest way out, 5 yd, once; back when the patch is gone. The step costs under a second of casting, the patch 6k. Tank stays |
| 6 | Before the bolts | Top everyone up, stay loosely spread (`wt25`, `wtbc25`) | 8 s from his walk home to the first hit | Nothing | The 17 places are already spread. Melee and tanks take their 8 places when he walks home; five of those lie in melee range, so they go on hitting him |
| 7 | Icebolt | - | 3 bolts (10: 2), 2-3 s apart, 7.5k to all within 10 yd of the victim | All stacked behind block 1 | Nobody moves until the last bolt has landed. Ranged go on shooting, healers fill up |
| 8 | Hide | Behind a block when all bolts are out (all) | Explosion 9.5 s after the last block appears, 112-187k. Cover is 1.5 yd to each side of the line, a player who still melees within 24.8 yd has none | 2.5 yd tolerance, attack never stopped | When the last block stands (3 on 25, 2 on 10, or no new one for 4 s): each to the nearest block, 4 yd behind it, at most 1 yd off the line. Attack stopped as soon as the last block stands and until he has landed |
| 9 | While hidden | Shoot as long as you can (`wt25`) | He can be hit in the air | Idle | Healers heal; damage dealers use what needs no sight of him. Nobody leaves for damage |
| 10 | After the breath | Back to the same places | He is on the ground 3.25 s later, attacks after 4.75 s | Arc on the other side | Straight back to rows 1 to 3 |
| 11 | Under 11% health | Stay on the ground play | No more flights | Same | Same |
| 12 | Frost resistance | Aura or totem (`wtbc25`) | 1600 every 2 s on 25 players is 20,000 healing a second | Nobody | One paladin with Frost Resistance Aura, else a shaman's totem; `RaidResistAura` already does this in Icecrown |
| 13 | Heroism, cooldowns | - | First flight at 45 s | On the ground, any time | At the pull: Heroism's 40 s end just before he flies |
| 14 | Raid cooldowns | - | The bolts come on top of the aura | None | One per flight, from the second bolt on; two if there are more than two flights |
| 15 | Interrupts, soaks, dispels besides row 4 | None | None | None | None |
| 16 | After a wipe | - | He goes home and drops everything | Per-bot state, reset out of combat | Per-instance state, cleared by the reset |

## Questions for the user

**1. How does the raid stand while he is on the ground?** The guides disagree, and both ways work here.
- **A. Ranged and healers stand 10 yards apart the whole time, all on his right side (my recommendation).** When he flies up,
  he throws three ice bolts, and each one hits everybody within 10 yards for 7,500 damage. If they already stand apart, nobody has
  to walk for that. A Blizzard then also hits one player instead of a group. The price: healing spells that
  reach several players close together, such as Circle of Healing, Wild Growth and Chain Heal, may reach fewer of them.
- **B. The raid stands close together and spreads out each time he flies up.** Group healing is stronger on the ground. But
  everybody walks and stops casting twice per flight, and whoever arrives late takes extra ice bolt damage.

## Assumptions

- The last bolt starts the hiding, no guide starts it at the first one.
- The tank place stays today's; he is not turned further.
- 10-player version: same play, two bolts. He is immune to frost damage there, so a frost mage or frost death knight in the
  test raid is a weak pick, not a bug.
- 40-player version: same play with entry 351018; every number is per block, not per raid size.

## Places

Navprobe, map 533: all 25 on the mesh, settled height 137.3-138.1. Sight to his ground place was checked on whole rings of 10 to 50 yd
around it: free everywhere. Paths between places were not probed; the floor is open. Closest pair 10.5 yd.
"Heading" is from his ground place (3517.3, -5253.7), facing 256°; his right side is 165.5°.

| Who | Places |
|---|---|
| Healers first, then ranged | 26 yd: headings 130, 154, 177, 201. 37 yd: 124, 141, 157, 174, 190, 207. 48 yd: 127 to 204 in steps of 12.7. Six of the first ten reach the tank (22-40 yd): give those to the healers |
| Melee on the ground | 8 yd at 145°, (3510.8, -5249.2), his hind leg (inside his body model, today's 5 yd is too) |
| Melee while he flies | 12.2 yd from his spawn (3522.4, -5236.8): headings 139, 191, 242, 293 and 88 |
| Tanks and melee left over | (3503.9, -5260.4), (3511.6, -5267.6), (3499.1, -5272.3) |

Longest run to the nearest of three random blocks, 5000 draws: median 39 yd, 95% under 53, worst 64 (9.1 s of 9.5): a bot
that has more than 45 yd to every block must leave as soon as the last bolt is on its way.

## Numbers a lane may tune

10.5 yd between places (never under 10.2); 4 yd behind the block (2 to 8); 1 yd off the line (1.5 is the edge); the 4 s of row 8;
the melee place (145° ± 10).

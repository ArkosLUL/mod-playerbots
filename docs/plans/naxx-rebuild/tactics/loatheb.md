# Loatheb: proposed play

Audit of today's code: [../audit/loatheb.md](../audit/loatheb.md). Server facts: [../facts/loatheb.md](../facts/loatheb.md). Guide
tags as in [anub-rekhan.md](anub-rekhan.md).

**The fight here.** 8.70M health on 10, 26.29M on 25 (×1.3 counted), berserk at 12 min, one phase. The real limit is Inevitable Doom:
every 15 s from 4:30 on, with 3 s of healing in every 20 s. He should be dead by about 6:00, which needs about 24k raid damage a
second on 10 and 73k on 25. So the spores' 50% critical strike buff decides the fight.

| # | Mechanic | Guides | What our server does | Bots today | Proposed play |
|---|---|---|---|---|---|
| 1 | Tank and pull | One tank, Loatheb faces the exit portal (`wt25, wt10`) | Swing every 1.25 s, 20.5k raw on 25. No cleave | (2910.2, -4010.0) | Same place, facing south, Loatheb 8 yd north of him at about (2910, -4002). Redirects at the pull |
| 2 | Damage groups | DPS at one leg, healers behind; a buffed group moves to the other leg (`wt25`) | A spore buffs 5 players within exactly 10 yd | One line behind him, places turn with him | **Fixed places, nobody rotates.** Group A at (2917.2, -4000.0), group B at (2902.8, -4000.0), both in melee range and 14.4 yd apart. Group C, ranged only, at (2909, -3982), 20 yd from A and B. 25: three groups of five, melee fill A and B first, casters fill the rest. 10: all six damage dealers in A. Hunters stand on the outer side of their group, 14 yd from his centre |
| 3 | Healers and spare damage dealers | In the back (`wt25`) | Range 40 yd | 22 yd behind him | (2924, -3981) and (2894, -3981): 15 yd from C, 20 yd from A and B, 32 yd from the tank. No spore dies near them |
| 4 | **Spores** | A Death Knight grips it into the group (`wt25`); kill it once the assigned group is within 10 yd (`bc25`) | At 15 s, then every 35 s, 40 yd out, 2.0 / 2.8 yd/s, 1,260 / 3,150 health. Taunt and grip work | Shot far out, buff lost | **Nobody hits a spore until it is in the due group's place.** 25: A, B, C in turn, so each group is buffed 90 of every 105 s. 10: A every time. The free tank taunts it and stands 12 yd past the group's place on the line from the spore, so it walks into the group and he takes no buff. A Death Knight of the due group grips it instead when it is in range. The group kills it when it is within 3 yd of the place and all five are within 8 yd |
| 5 | No free tank | Silent | None | None | A hunter of the due group turns it with Distracting Shot, which does no damage, or the whole due group walks up to 12 yd to it. If neither works within 25 s, kill it wherever two of the due group are near |
| 6 | Main tank and the buff | Never let a spore die on him (`wt25, ov25`) | The buff removes all threat for 90 s | Spores near him are killed on him | A spore closer than 11 yd to him is taunted away, never killed there |
| 7 | Area damage | None | One splash kills a spore | Free | No area damage that reaches a spore. Pets stay on Loatheb |
| 8 | **Necrotic Aura** | Heals are cast so they land as it ends; heals over time run on through it (`wt25`); Lifebloom ends in the window (`bc25`) | 17 s on, 3 s off, from 10 s. **A tick during it heals nothing** | Heals blocked until 1.5 s before the end | A heal starts when the aura has less left than its cast time. Order in the window: tank, then the lowest. Heals over time go up in the aura's last 3 s, so each ticks once in the window. Then one or two more heals. A druid times Lifebloom to bloom there |
| 9 | Healers during the aura | Shields, then damage (`wt25, wt10, bc25`) | Healer damage is off on this map | Idle | Shields first: discipline keeps Power Word: Shield on the tank, then on the lowest; a paladin keeps Sacred Shield on the tank. Then damage on Loatheb while mana is above 40% |
| 10 | Tank cooldowns | Silent; his swings are called weak (`wt25`) | About 98k in 17 s on 25 before he avoids any | Reactive | One button per aura while any is ready, from the first on: his own, then Pain Suppression, Guardian Spirit, Hand of Sacrifice. On 10 the damage is half: from the third aura on |
| 11 | **Inevitable Doom** | Ice Block, Divine Shield and Cloak of Shadows remove it (`bc25, wt25`) | 4,000 / 5,000, 10 s after each cast; 2:00, every 30 s up to 4:30, then every 15 s | Nothing | Shadow protection on everyone before the pull: priest's prayer, else the paladin's aura. From the seventh Doom (4:45) on: each class button that removes it, one per player, as soon as he has less than 60% health. Raid buttons (Divine Sacrifice, Aura Mastery with the resistance aura, Anti-Magic Zone) one per Doom from 4:45 |
| 12 | Healthstone, potion, self-heals | In the window (`wt25`) | They heal nothing in the aura | Used at any time | Only in the window. Health potion only below 40% |
| 13 | Damage cooldowns | Not named | Buff 50% critical strike for 90 s | Own buff or 45 s | With the player's own first buff. Spare damage dealers at the pull. Potion with them |
| 14 | Heroism | Not named | None | With the same gate | When the last group has its first buff: about 1:45 on 25, the second spore on 10 (about 1:10) |
| 15 | Deathbloom | Heal through | 2,700 / 3,000 in 6 s, every 30 s | None | Nothing of its own |
| 16 | A wipe | None | Spores despawn with him | Timer cleared | Spore count, due group and Doom count in raid state, cleared on reset |

## Questions for the user

None. The guides agree, and the server's own rules decide the rest.

## Assumptions

1. Fixed places replace the guides' walk to the other leg. The walk only sorts who has the buff; bots know that without it.
2. Healers deal damage here through a rule of this fight, and the server setting that forbids it on map 533 stays as it is.
3. Raid damage per second is an estimate; no Naxxramas pull was recorded.
4. A fourth group would not help: one spore per 35 s feeds 13 players on average.

## Uncertain until a pull

- Whether the free tank can lead a spore through group C, whose place lies on its way in from the north. If not, C walks to it.
- How many of the five stand within 10 yd when it dies. The trace counts 29232 per spore; the goal is 5 of 5 due players.
- How much shadow resistance cuts Doom (no number was checked).

## Places

All on the mesh with 3x3 grids, z 273.3 to 274.1. Both healer places see the tank and groups A and B. All points 12 yd round the three
group places are on the mesh and in sight (a ring of 16; A and B were checked with rings round (2924.2, -4000) and (2895.8, -4000)).
40 yd round his spawn 16 of 16 points are on the mesh and in sight.

## Numbers a lane may tune

Kill distance 3 yd and gather distance 8 yd (keep under 10); tank 12 yd past the place (above 10); fallback 25 s; healer damage mana
line; Doom health line 60%; Heroism time.

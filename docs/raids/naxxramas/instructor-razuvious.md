# Instructor Razuvious

Slug `instructor-razuvious`, prefix `razuvious.` ([Naxxramas](README.md)). Code: `src/Ai/Raid/Naxx/Razuvious/`; nodes
`razuvious` prepull position, command understudy, tank cooldown, control position, mind control, use obedience crystal, taunt
understudy, heal patient, position, target. Script `boss_razuvious.cpp`; the 40-player raid has `boss_razuvious_40.cpp` in
`mod-individual-progression`, where bots control nothing: tanks take the Understudies, the rest hit him, none of the holds, places
or heals below run.

"Study" in the code is a Death Knight Understudy.

## Mechanics

Razuvious 16061 (351036 on 40), 4.35M (10) / 13.14M (25) health, reach 3 yd, no berserk, one phase. He kills any player he hits:
32-37k a swing on 25. Understudies 16803 (351084 on 40): two on 10, four on 25, 404k health, summoned again by his reset.

| Ability | Script | Bots |
|---|---|---|
| Start | Whoever touches or controls an Understudy pulls him, and he pulls all of them | No quiet preparation |
| Unbalancing Strike 55470 | Every 20 s on whoever holds him, 350% weapon damage | Taken by the Understudy |
| Disrupting Shout 55543 / 29107 | Every 15 s, 60 yd: 4.3-4.7k / 7.1-7.9k | None, the room is too small to leave it |
| Jagged Knife 55550 | Every 10 s on a random player within 46 yd: 5.1-5.9k and 2k a second for 5 s | One healer |
| Mind Control 605 (25) | 60 s, cast 3 s, starts within about 24 yd centre to centre, breaks beyond 26. Damage on the priest shortens it | The time left is read off the aura |
| Force Obedience 55479 (10) | From a crystal 29912, instant, 90 s, 100 yd, takes the free Understudy nearest to the player. A step ends it | They stop before the click; the pair is read afterwards |
| Understudy | Taunt 29060: 5 yd, holds him 20 s, 20 s cooldown. Bone Barrier 29061: 75% less damage for 20 s, 30 s cooldown. Blood Strike 61696 | A bot casts them triggered, so the code keeps the cooldowns |

He follows the last taunt that landed. When it ends he goes back to the top of his threat list, a player. A controlled Understudy
is in nobody's healing list, and to area damage it is a friend; a free one is not.

## Places

The raid always comes from the west: a corridor (x 2706-2736) opens into a round room of 30 yd round (2770, -3099.4), floor
267.685, with no way round him before the pull.

| Who | 25 | 10 |
|---|---|---|
| Before the pull, the next two controllers but the main tank | (2729, -3097.5), (2729, -3101): 29 yd from his patrol, he notices at 26 | the same |
| Controllers | (2735, -3099.3), a step nearer if their Understudy is beyond 22 yd | At the crystals, (2798.4, -3110.2) and (2798.4, -3088.7) |
| He | (2751, -3099.3) | (2776, -3099.4) |
| Ranged and healers | (2725, -3099.3) | (2762, -3099.4): 38 yd to both crystals |
| Spare Understudies with the main tank | (2741, -3113) | none |

Checked with `navprobe` for floor, mesh and sight. Until the first taunt everybody waits at (2725, -3099.3); after it, ranged and
healers hold their place while he is within 33 yd of it, melee are free.

## The fight

- **Controllers** (`razuvious.first`, `razuvious.second`): two. On 25 priests, shadow before holy before discipline; on 10 the
  tanks, then melee, ranged, healers. One who dies or has no mana is replaced in the same tick. A real player who controls an
  Understudy takes one seat, still 10 s after his control ended; on 10 a real tank has the first 10 s to click.
- **Pairs**: on 25 each controller keeps one Understudy, the nearest free one at the pull. A dead one is replaced by a spare.
- **Turns** (`razuvious.turn`): when the last taunt has 0.7 s left, or he is loose, the controller whose taunt is ready is called,
  the one who holds him last. He presses Bone Barrier and the taunt in one tick. A lone controller taunts every 20 s, 10 of every
  30 without a barrier.
- **Renewal**: a controller lets go once the other one holds him for 8 s or more and his own control would not last through his
  next turn. That is after every turn with Mind Control, after every second with a crystal. A lone one never lets go.
- **No Polymorph**: a sheep refuses the attack order, and without a victim its chase stands still even after the sheep ends. So a
  controlled Understudy that isn't on him gets the order again.
- **Drift**: the Understudy that holds him walks back when it is 10 yd from its place, on 25 any that is 22 yd from its priest.
- **Damage hold**: until an Understudy holds him nobody attacks, pets, swings and auto shots included, also on a real player's
  character that plays itself; tanks may hit spare Understudies. Only tanks cast, the others just on an ally under 50% health. 20 s at
  most, none if nobody can control. Heroism and damage cooldowns wait for the same moment.
- **Tanks** on 25: the main tank takes both spares and drags them aside, the off-tank any that got loose, else he hits Razuvious.
  Nobody taunts him.
- **Healing**: one healer, discipline or druid first, keeps the Understudy that holds him above 95%, two below 50%, all with one
  controller. The last in that order heals Jagged Knife victims to 85%.
- **Area damage and chains** stop while a free Understudy is within 10 yd of him.
- **A player he hits** presses a defensive of his own.

## Decisions

| Choice | Why |
|---|---|
| Damage waits for the first taunt | 15-19 players shot at 0:02, and he killed one or two of them before an Understudy had him at 9 s |
| Heals, shields and totems wait too | Cast at 0:01 they were the only threat he had: on 10 he killed the shaman healer in 8 of 30 pulls |
| Everything west of him on 25 | He and the Understudies run at the raid; the ring's east side is 70 yd away, past him |
| No fixed offset between the first two controls | Renewing right after an own turn keeps them apart by itself |
| No threat redirect | A player on top of his threat list is the next one he hits |
| Two priests, not all of them | The others heal; only two taunts fit into 20 s |

## Tried and dropped

- **Every priest casts Mind Control**, from 28.5 yd: out of reach until an Understudy ran closer, all on the same one, and no
  spare tanked: three of four died to the raid.
- **Each controller decides alone** when to taunt: both went at once, or one without its barrier, and nobody renewed: 4 s without
  a holder at 1:07.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `razuvious.holder` | raid | Whom he is on. An Understudy from the first taunt on |
| `razuvious.opened` | raid | `1` once damage is free |
| `razuvious.first`, `razuvious.second` | raid | The controllers |
| `razuvious.firststudy`, `razuvious.secondstudy` | raid | Their Understudies |
| `razuvious.turn` | raid | The controller called to taunt, `0` once it landed |
| `razuvious.playerseats` | raid | Seats real players have |
| `razuvious.studyhealer` | per bot | `1` while it heals the Understudy that holds him |
| `razuvious.knifehealer` | raid | Who heals Jagged Knife victims |
| `razuvious.duty`, `razuvious.target` | per bot | `cast control`, `control`, `guard` (his Understudy holds him), `spares`, `tank`, `study healer`, `healer`, `wait`, `damage`; the resolver's pick |
| `razuvious.defensive` | per bot | The button of a player he hit |

`tools/botobs/bosses/instructor_razuvious.py`: `--control` (first control, renewals and how long each took), `--turns` (first
taunt, late taunts, seconds he was loose and on whom), `--studies` (lowest health, deaths), `--support` (his health at the first
taunt, Heroism, knives, buttons), `--tanks`, `--deaths`, `--summary`.

A controlled Understudy's place, health, casts and hits are missing from the trace, and its last place stays in it unchanged: read
them in the Chronicle log.

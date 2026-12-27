# Maexxna

Slug `maexxna`, prefix `maexxna.` ([Naxxramas](README.md)). Code: `src/Ai/Raid/Naxx/Maexxna/`; nodes `maexxna` cure
poison, tank cooldown, tank save, abolish poison, heal tank, cocoon position, totem position, cleansing totem, frost
nova, frost trap, position, choose target. Script `boss_maexxna.cpp`.

**Her room is a bowl over nothing**: z 293.6 in the middle, 299.4 at her spawn (3511.4, -3921.6), 302.6 behind it, 300 to
305 at the foot of the wall. A place given with a z under the floor settles at 158.6, far below the room, so every place
here carries its own, checked with `navprobe`.

## Mechanics

Boss 15952 (40-player raid 351006), health 3.26M (10) / 9.88M (25), combat reach 20 yd: a 30 yd spell reaches her from 51 yd
off her centre. No berserk. She evades beyond 100 yd of (3486.6, -3890.6).

**A fixed 40 s round**, counted from the pull and the same in every size:

| At | Ability | Script | Bots |
|---|---|---|---|
| 20 s | Web Wrap 28622 | 1 / 2 random players, never her victim, are thrown at the west wall; 2 s later stunned for 60 s at 2.9-3.6k every 2 s; 4 s after that the cocoon 16486 (351079) stands, 5.0k / 12.6k health | A crew breaks it |
| 30 s | Eight Maexxna Spiderlings 17055 (351088) | At her centre, each at a random player, 6.3k / 12.6k health; can be rooted, slowed and stunned; bite with Necrotic Poison every 6-9 s | Dead before the spray |
| 40 s | Web Spray 29484 / 54125 | Everyone stunned for 4 / 6 s, 1.75-2.25k / 5.2-5.8k. On 25 the stunned tank takes about 34k of melee, 90k in a Frenzy | Heals and buttons before it |

Off the round: **Poison Shock** 28741 / 54122 every 10 s, a 90° cone, 31.5 yd to a player's centre, and any angle within 2 yd
of hers. **Necrotic Poison** 54121 / 28776 on her victim at 5 s, then every 30 s: healing taken -75 / -90% for 30 s.
**Frenzy** 54123 / 54124 once under 30%: +50 / 75% damage, +50% attack speed.

**Where a cocoon stands**: at the wall if the victim stood within 55 yd of it, else on the way there: a throw flies at
most 28 yd/s, so the stun catches the victim in the air. On the floor or hanging up to 20 yd above it. Now and then a
throw doesn't move a bot at all.

## Duties

- **Boss tank**: runs through her to (3507, -3933), 12 yd south-east of her centre, and stands: she looks away from the raid.
- **Damage** follows the [tank lead](README.md#tank-lead). Without spiderlings the second tank never taunts.
- **Melee**: behind her at (3513, -3910), 12 yd from her centre. They never leave for a cocoon.
- **Ranged**: a 3 yd ring round (3521.6, -3878.6), 44 yd from her and in reach of her. **Healers**: a 3 yd ring round (3517, -3897),
  37 yd from the tank.
- **Second tank**: with the melee, and from 3 s before a wave at (3519.5, -3887) between the two groups. He takes every spiderling
  no tank holds, and those on the boss tank. If the boss tank dies, he is the first in the list and gets her.
- **Targets**: a player's skull, the bot's own cocoon, the nearest spiderling in reach (melee: in melee range), then her.

## Cocoons

As soon as a player is stunned he gets a crew (`maexxna.crew`), a healer's first: 2 bots on 10, 3 a cocoon on 25,
ranged damage dealers, hunters before the nearest. Nobody else shoots it. A player who targets the cocoon takes a bot's
place.

A crew bot stays where it is if it reaches the victim and sees it; the distance counts height. Otherwise it walks to the
nearest of 16 checked spots from which it does, while the cocoon still forms, and back to its slot once the victim is
free.

## Spiderlings

Mages use Frost Nova with three loose ones within 9 yd. The hunter with the lowest guid outside the crews lays a Frost Trap in
the ranged group in the last 3 s before a wave.

## Web Spray

The clock is the pull, then the last spray seen on a raider.

- **From 5 s before**, healers put their shield and heals over time on her tank, then heal him to 95%, above every other
  heal. A druid keeps Abolish Poison on him.
- **From 2 s before**, one tank button that lasts through it. With none ready, Pain Suppression, Guardian Spirit or Hand of
  Sacrifice; **in the Frenzy** one of those comes on top. A human tank gets the call `maexxna.humancall`.
- The class spends none of his buttons while he is above 35% health: they are for the sprays.
- **Necrotic Poison** comes off before anything else a curer does, low tank or not. The first shaman in the tank's party drops a
  Cleansing Totem within 27 yd of him, walking to the melee place for it if he must.

## Decisions

| Choice | Why |
|---|---|
| Never stop below 30% | The burn is shorter than a wait; the tank gets two covers per spray instead. If pulls show tank deaths in a spray in the Frenzy: stop at 32% while the next spray is less than 20 s away |
| She stays at her spawn | Dragging her 34 yd to the wall would save the crew 5-18 yd a cocoon |
| Ranged and healers in two groups, 18 yd apart | One group can't reach both her tank and the wall |
| No Earthbind Totem | The class's earth totem would replace it at once; Frost Trap does the same |
| No `rear flank` | See below |

## Tried and dropped

- **`rear flank`** put its point at her own height. Behind her the floor is higher, the point fell through it, and the bots
  with it: all 53 falls of the first six pulls came 1.3-2.9 s after such a move.
- **A cocoon row beside `dps assist`**: the two took the target from each other every tick, and 23 of 38 cocoons never had a
  spell cast at them.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `maexxna.phase`, `maexxna.holder` | raid | `1` above 30%, `2` below; who she is on |
| `maexxna.opened`, `maexxna.braked` | raid, per player | The tank lead |
| `maexxna.sprays` | raid | Web Sprays so far |
| `maexxna.crew` | per bot | The wrapped player it frees |
| `maexxna.duty` | per bot | `boss`, `spiderlings`, `cocoon`, `healer`, `ranged`, `melee` |
| `maexxna.target`, `maexxna.defensive`, `maexxna.humancall` | per bot | The resolver's pick; the tank button; the call to a human tank |

`tools/botobs/bosses/maexxna.py`: `--cocoons` (where each stood, how long it held, who shot it and when), `--sprays` (the
tank's health, cover and poison, spiderlings alive), `--floor` (who fell through), `--tanks`,
`--deaths`, `--summary`.

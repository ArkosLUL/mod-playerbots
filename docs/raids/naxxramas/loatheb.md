# Loatheb

Slug and prefix `loatheb` ([Naxxramas](README.md)). Code: `src/Ai/Raid/Naxx/Loatheb/`. Script `boss_loatheb.cpp`.

## Mechanics

Boss 16011 (40-player raid 351020), health 8.70M (10) / 26.29M (25), spawn (2909, -3997), one phase, no cleave. His script leaves the
fight beyond 50 yd of the spawn. Floor 273.6.

| Ability | Script | Bots |
|---|---|---|
| Necrotic Aura 55593 | At 10 s, then every 20 s, for 17 s: healing taken -100% on everyone, heal-over-time ticks included. Absorbs work | Heals land in the 3 s between two |
| Spore 16286 (351066) | At 15 s, then every 35 s, about 40 yd out, 2.0 / 2.8 yd/s, 1,260 / 3,150 health. Can be taunted and gripped | Led into a group |
| Fungal Creep 29232 | The spore's own database script casts it on death: up to 5 players within exactly 10 yd get +50% critical strikes and make no threat, 90 s | See Spores |
| Deathbloom 29865 / 55053 | At 5 s, then every 30 s: 2,700 / 3,000 nature in 6 s | Healed through |
| Inevitable Doom 29204 / 55052 | 4,000 / 5,000 shadow, 10 s after each cast: at 2:00, every 30 s until 4:30, then every 15 s | See Doom |
| Berserk 26662 | 12 min | Dead before |

From the seventh Doom on the raid loses about 25,000 health a minute each, against 3 s of healing in 20: he has to be dead by about 6:00.

## Places

Fixed, nobody rotates; a group with the buff stays where it is.

| Who | Place |
|---|---|
| Boss tank | (2910.2, -4010), facing south, Loatheb 8 yd north of him |
| Group A, B | (2917.2, -4000), (2902.8, -4000). Melee up to 3 yd in if he stands out of their reach. Hunters on the same line, 14 yd from his centre |
| Group C | (2909, -3982), ranged only |
| Healers, damage dealers without a group | (2924, -3981), (2894, -3981), in turn |

Seats go out melee first, five to a group, and stay for the fight. With 10 players everyone sits in A.

## Spores

- **Due group** (`loatheb.spore.due`): the one whose last spore is the longest ago, C only for a spore from north of him, since one from
  the south dies in the melee on its way there; A every time on 10. Nobody else is meant to get the buff.
- **Leader** (`loatheb.spore.leader`): a player's tank who has it, else a Death Knight of the due group with Death Grip in range, else the free
  tank, else a hunter of the due group with Distracting Shot. He stands 12 yd past the group's place on the line from the spore, so it walks
  through the group and he stays out of the buff.
- **A paladin leads with Righteous Defense** on the spore's victim: Hand of Reckoning also hits for damage on a target that is on somebody else
  (`SpellEffects.cpp`, `EffectTaunt`), and one hit kills a spore. While the spore is on the boss tank he can't, since that would taunt Loatheb
  too.
- **Open** (`loatheb.spore.open`): within 3 yd of the place with all due bots within 8 yd of it, and more than 11 yd from the boss tank, whose
  threat the buff would clear. Until then no spell may hit it: area damage, ground effects, Living Bomb, Starfall and strikes that
  reach a second target (Hammer of the Righteous, Avenger's Shield, Revenge, Maul, Heart Strike, Pestilence) included. Warlock pets' Cleave,
  Wandering Plague and the fire elemental's Fire Nova still do. One that stands within 12 yd of the place on somebody who is no tank
  (gripped, distracted) is in place there, and the group walks to within 4 yd of it.
- **Late**: 25 s without a leader, 33 s with one. Two of the group near it are enough then, and the group walks up to 12 yd to meet it;
  after 45 s it dies anywhere but near the boss tank.
- **No Army of the Dead**: its ghouls taunt a spore into the melee.

## Healing and the tank

- A heal starts only if it lands outside the aura: by its cast time, by the first tick of a heal over time, by the bloom of Lifebloom.
- In the window one healer for each 20% the tank misses heals him, by guid; the others heal the lowest.
- During the aura: Power Word: Shield on the tank, then damage on Loatheb above 40% mana, done 3 s before the window. The server setting that
  forbids healers damage on this map stays as it is.
- Healthstones, healing potions, Tranquility and Divine Hymn only in the window.
- **Tank button**, one per aura from the first (25) or the third (10), in its last 12 s: his own, else one save from outside. A player who
  tanks is called instead. His class rows keep the buttons back above 35% health.

## Doom

From the seventh on: Ice Block, Divine Shield or Cloak of Shadows under 60% health, tanks excepted; Ice Block ends as soon as Doom is gone.
One raid cover 2.5 s before each lands (`loatheb.doom.saver`): Divine Sacrifice, Aura Mastery with the shadow aura up, Anti-Magic Zone.
A paladin holds Shadow Resistance Aura only in a raid without a priest.

## Cooldowns

Personal ones wait for the player's own first Fungal Creep, or for 60 / 95 / 130 s in group A / B / C; players without a group use theirs at the
pull. Heroism once every group was fed, on 10 after the second spore, or at the last of those times (`loatheb.heroism.free`).

## Decisions

| Choice | Why |
|---|---|
| Fixed places | Places behind his live facing made the whole raid walk whenever he turned |
| Three groups | A spore feeds 5 players for 90 of the 105 s until the group's next one; a fourth group would starve |
| `neglect threat` set on every action | `ThreatMultiplier` clears it on every read |

## Tried and dropped

- **One ranged per side shooting the spore to get its attention**: the first shots killed it 35 yd out. The buff reached nobody on 10 and at most
  6 players a pull on 25.
- **Cooldowns after 45 s without the buff**: with no buff arriving that was a plain delay.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `loatheb.holder` | raid | Who he is on |
| `loatheb.auras`, `loatheb.covered` | raid | Necrotic Auras so far; the last one with a button on the tank |
| `loatheb.spores`, `.spore.due`, `.spore.leader`, `.spore.open` | raid | Spores so far; for the oldest alive its group (1 A, 2 B, 3 C), leader and whether it may die |
| `loatheb.dooms`, `.doom.saver` | raid | Dooms so far, who covers this one |
| `loatheb.heroism.free` | raid | `1` once Heroism may go |
| `loatheb.job` | per bot | `boss tank`, `spore tank`, `group A` to `group C`, `spare`, `healer`, `melee over the seats` |
| `loatheb.target`, `.defensive`, `.escape`, `.aura`, `.humancall` | per bot | The resolver's pick, tank button, button against Doom, shadow aura, call to a player who tanks |

`tools/botobs/bosses/loatheb.py`: `--phases` (melee out of his reach), `--spores` (**who led it, who hit it, where it died, how many of its
group got the buff**), `--auras` (tank's lowest health, his button, what the window healed), `--doom`, `--burst`, `--tanks`, `--deaths`, `--summary`.

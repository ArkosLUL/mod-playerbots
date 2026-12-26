# Noth the Plaguebringer

Slug `noth-the-plaguebringer`, prefix `noth` ([Naxxramas](../naxxramas.md)). Code: `src/Ai/Raid/Naxx/Noth/`. Script `boss_noth.cpp`.

## Mechanics

Boss 15954 (40-player raid 351008), health 3.63M (10) / 10.97M (25). He resets beyond 80 yd of (2684.8, -3502.5). Floor 261.2 in the
middle to 262.1; the wall starts 44 yd from the middle in the north, 47 yd elsewhere.

**Fixed times, no health limits**: 110 s on the ground, 70 s on his balcony, and so on. Each phase starts its clock anew.

| Ground, at | Script | Bots |
|---|---|---|
| 14, 44, 74, 104 s | 2 / 3 Plagued Warriors 16984 (351087), 104k / 130k health, Cleave | Ranged kill them, add tank holds them |
| 15, 40, 65, 90 s | Curse 29213 / 54835 on 3 / 10 players; after 10 s it explodes (29214 / 54836) 15 / 30 yd round each | Removed |
| 26, 56, 86 s, 25 players only | Threat list emptied, Cripple 29212 / 54814 on everyone within 45 yd (-50% speed and stats, no melee haste, 15 s, magic), Blink 29208 | See Blink |

Balcony: `UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_DISABLE_MOVE`, rooted, passive. Waves at 8, 38 and 68 s, all three alike: first balcony 2 / 4 champions,
second 1 / 2 champions and as many guardians, later ones 2 / 4 guardians. After the **third** balcony (about 540 s) Berserk 68378.

- **Champion** 16983 (351086), 104k / 130k: Shadow Shock 25 yd every 13-15 s, Mortal Strike on the tank.
- **Guardian** 16981 (351085), 52k / 84k: Arcane Explosion 54890 / 54891, 1.5 s cast, 30 yd, every 8-11 s.
- Every add is in combat with the whole raid at once and comes from one of five alcoves 25-50 yd out.

40 players: blinks at 35, 65 and 95 s, 20 curses every 50-60 s, 3 warriors, balconies of 4 / 2 + 2 / 4.

## Tanks and targets

- **Boss tank** on him, no fixed place. **Add tank** (every other tank; the boss tank when he is the only one): loose adds first, guardian, champion,
  warrior, the nearest of a kind. A tank with both jobs goes for loose adds, but stays on the boss while the raid holds fire.
- **Ranged**: guardian, champion, warrior, then him; within a kind one a tank has, then the lowest guid, so all shoot the same add.
- **Melee**: him. On the balcony everyone takes adds a tank holds before loose ones.
- A player's skull wins, except on him while the raid holds fire.

## Blink

- **Hold** (`noth.blink.hold`): from 1.5 s before each blink until the boss tank has him in melee range for 1 s, 4 s after it at most. Everyone but
  tanks leaves him: swings, shots, pets, spells and area damage near him. Adds are fair game, since only his own list is emptied.
- The boss tank taunts if somebody else has him; hunters and rogues redirect to the boss tank for 10 s.
- **Cripple**: the first priest, healers last, casts Mass Dispel on the melee and the boss tank as soon as the auras show, the second on the
  ranged, if at least five count (the tank for three). One paladin cleanses the boss tank. The class dispels do the rest.

Neither Cripple nor Blink has a cast. The clock opens the hold, the aura on the raid confirms it and sets the time of the next one.

## Curse

Tanks first, then healers. Each decurser has his own patient, by guid, within reach and sight, and gets the next one when his is done. All of them drop their
cast when a curse lands. Their class nodes are off (`CLASS_CURSE_CURES`).

## Adds

- **Add tank**: walks to a loose add beyond 5 yd. With the pack he stands still within 30 yd of a healer (38 with champions, whose Shadow Shock keeps
  healers away); with warriors he steps to 5 yd from a player who comes within 3.
- **A champion's victim** walks it to 10 yd from the add tank and waits there.
- **Ranged and healers** keep 26 yd from champions a tank holds.
- **Kicks** (`noth.kicker`): per Arcane Explosion one interrupter, melee first, then ranged, tanks last; the next one after 0.5 s.
- **Tank button**: with 3 adds on him or below 40%; the boss tank when crippled and below 50%.

Places bots work out stay within 42 yd of the middle.

## Cooldowns

Free at the pull. Held on the balcony and in the last 15 s before it, unless he is below 10% (`noth.burst.held`).

## Decisions

| Choice | Why |
|---|---|
| Melee stay on him, ranged kill the adds | Settled in the user's own raids, against the guides |
| Mass Dispel after the Cripple, not on the clock | Started 1.5 s early it lands before the auras |
| Hold ends on melee range, not on his target | He blinks 20 yd away, so his target says little until the tank is back at him |

## Tried and dropped

- **Main tank free to pick**: he took an add on the balcony and never went back, since a main tank sticks to his current target.
- **Champion victims running away**: the add follows in a straight line and the tank never catches it.
- **Muting casters while a curse is up**: cost druids, shamans and mages about 40% of their time and removed nothing.
- **All decursers on the first player in the group**: the last of ten curses then ran out.
- **Reading Cripple off his cast**: it never shows.
- **Clamping to 60 yd round the middle**: beyond 44 yd that is partly inside the wall.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `noth.phase`, `noth.balconies` | raid | `1` ground, `2` balcony; balconies so far |
| `noth.holder` | raid | Who he is on |
| `noth.blinks`, `noth.blink.hold` | raid | Blinks so far; `1` while nobody may hit him |
| `noth.cursed` | raid | Players cursed now |
| `noth.guardian.casts`, `noth.kicker` | raid | Arcane Explosions started; who was asked last |
| `noth.burst.held` | raid | `1` while cooldowns wait |
| `noth.job` | per bot | `boss tank`, `add tank`, `boss and add tank`, `brings champion`, `melee`, `ranged`, `healer` |
| `noth.target`, `noth.defensive` | per bot | The resolver's pick; the tank button |

`tools/botobs/bosses/noth_the_plaguebringer.py`: `--blinks` (**who had him, the hold, how long Cripple stayed**), `--curses`, `--adds` (per wave when a tank
had each add), `--kicks`, `--burst`, `--tanks`, `--deaths`, `--summary`.

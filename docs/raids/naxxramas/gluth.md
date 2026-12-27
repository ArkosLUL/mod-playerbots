# Gluth

Slug and prefix `gluth` ([Naxxramas](README.md)). Code: `src/Ai/Raid/Naxx/Gluth/`. Script `boss_gluth.cpp`.

## Mechanics

Boss 15932 (40-player raid 351004), health 3.63M (10) / 10.97M (25). Zombie Chow 16360 (351069), 0.65M / 1.3M, 6.0 / 8.0 yd/s: on 25
faster than a player. Floor 297.7 at the door and the circle, 296.7 where the ranged stand.

| Ability | Script | Bots |
|---|---|---|
| Mortal Wound 25646 / 54378 | Every 10 s on his victim: -10% healing, stacks, 15 s | Tank swap |
| Enrage 28371 / 54427 | At 22 s and every 22 s, for 8 s. 10: +25% speed and damage; 25: +100% and +50% | One Tranquilizing Shot |
| Zombies | From 10 s on every 10 s, one on 10, two on 25. They start on him and turn to whoever hurts them or heals | Kiter |
| Eating | He turns to a zombie about 20 yd away, centre to centre, and eats all within 10 yd of him: +5% of his health each | Nothing healthy may get near |
| Decimate 28374 / 54426 | At 110 s (10) / 90 s (25), then as often. Instant: never a visible cast, only his own 3 s stun. Players and zombies drop to 5%; the zombies turn passive and walk to him at 2.5 yd/s | See below |
| Berserk 26662 | 6 min | Dead before |

He resets when nobody living is within 50 yd. He casts no fear; the 40-player version does (Terrifying Roar 29685) and Decimates
every 105 s after the first.

## Tanks

- The holder runs him to the door (3331.48, -3109.06); every other boss tank waits 5 yd beside him.
- **Swap** (`gluth.wounds`): the next boss tank without a wound taunts at 3 wounds, both ways; at 2 in the last 3 s before Decimate, so
  the tank healed up from 5% has none. No tank has him: the first one without a wound
  taunts, but not while he eats a zombie. Generic taunts are off while a tank has him.
- **Enrage**: the first hunter by guid in range with the shot and its mana. Nobody after 1.5 s: the holder presses a button that is ready
  again by Decimate.
- Hunters and rogues redirect to the holder for 10 s, the generic redirects are off.
- The [tank lead](README.md#tank-lead) holds back only the boss tank who still has wounds: relieved, he would pull Gluth back.

## Zombies

- **Kiter** (`gluth.kiter`): every tank beyond the second. None on 25: the ranged with the most slows, hunter, mage, shaman, warlock,
  then any. None on 10: nobody. Picked anew each tick, so a dead one is replaced at once. A player who has two or more zombies and half
  of all is the kiter.
- **Circle**: 12 places, 49 yd or more from him. 10: 17 yd round (3284, -3155). 25: 12 yd round (3282, -3157), where the slows lie. The
  kiter steps on when a zombie of his is within 14 / 8 yd.
- **Lap on 10**: a zombie on a steady lap follows about half the radius behind him, and it hits up to 6.3 yd. So he never stops or turns
  round while chased.
- **Open**: a zombie that rises in front of the kiter dazes him and the pack catches up. He dies in about one pull in ten.
- **Loose zombie**: he goes to the side towards Gluth, on 10 only when nothing chases him, and takes the one nearest to Gluth: with a
  taunt, else with a tank's ranged spell, else with a shot, but that only while the zombie is on Gluth. A shot never wins one back from
  another raider.
- **Tank form first**: a druid without his bear form has no taunt, so every tank takes his form before anything else here.
- **Slows**, on 25 only, since on 10 a zombie is slower than a player: one hunter's Frost Trap and one shaman's Earthbind Totem in the middle, renewed when gone. Both only from the ranged camp, never
  in the 10 s before an Enrage or Decimate, nor below 20% of his health. The shaman's other earth totems and Call of the Elements are off.
- Nobody else picks a healthy zombie or puts a debuff on one. Starfall is off: it takes each new zombie from 36 yd away.

## Decimate

- **Tank**: Last Stand, Survival Instincts, Vampiric Blood, Lay on Hands or Frenzied Regeneration at once; Shield Wall, Icebound
  Fortitude, Divine Protection or Barkskin 2 s later. Class rows keep them until then, but for a tank under 35%.
- **Healers**: only the tank until he is above 60%, for 10 s at most; a priest's Power Word: Shield in the 3 s stun.
- **Damage dealers**: each a zombie of his own, those nearest to Gluth first, up to three on one; ranged only within spell range. Three or
  more low ones within 8 yd: Starfall, Blizzard, Volley or Rain of Fire. No Healthstone for 15 s.
- **Cooldowns** (`gluth.burst.held`) are held in the 15 s before it while he is above 20%.

## Decisions

| Choice | Why |
|---|---|
| No Fear Ward | Nothing here fears |
| Heals start with Decimate, not before | Bots break off a heal on a tank at full health |
| Shot aimed at him by name | The generic Tranquilizing Shot goes to the current target, often a zombie |
| Slows with a 26 yd walk each | A zombie he does not eat is worth 5% of his health, a walk costs one dealer about 8 s |

Not built: a rogue's Anesthetic Poison against Enrage, since no bot puts that poison on.

## Tried and dropped

- **Circle round (3293.6, -3149.0)**: 41 yd from him and 12 yd from the ranged. A tank held 69-77% of the zombies there, and he still ate
  up to six (30% of his health) in one 25-player pull.
- **12 yd circle on 10**: the zombies ran 5.5 yd behind the kiter and hit him all the way round, more so when he turned round for a new
  one. He died in half of the pulls, and Gluth ate the zombies.
- **Second tank under the tank lead all the time**: he stood idle for up to 40% of the pull.
- **Hunters shooting zombies on their way to him**: the zombies then ran into the ranged and healers.
- **Decimate read off his cast**: it never shows.
- **A druid kiter in caster form**: he shot Moonfire at zombies others held, had no mana after 30 s and never taunted. Gluth ate about
  75 zombies a pull, and four of the five raids with him lost to the Berserk.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `gluth.phase` | raid | `2` during the 3 s after Decimate |
| `gluth.holder`, `gluth.wounds` | raid | Who he is on, Mortal Wounds on that tank |
| `gluth.opened`, `gluth.braked` | raid, per player | The tank lead |
| `gluth.kiter` | raid | The first kiter, 0 for none |
| `gluth.burst.held` | raid | `1` while cooldowns wait for Decimate |
| `gluth.job` | per bot | `holder`, `waits`, `kiter`, `lays slow`, `melee`, `ranged`, `healer` |
| `gluth.target`, `gluth.defensive` | per bot | The resolver's pick; the button against an Enrage that stayed |

`tools/botobs/bosses/gluth.py`: `--swaps`, `--zombies` (kiter, slows, **what he healed by eating, as a share of his health**), `--enrage`,
`--decimate` (tank health, zombies killed and eaten), `--burst`, `--tanks`, `--deaths`, `--summary`.

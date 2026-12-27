# Grand Widow Faerlina

Slug `grand-widow-faerlina`, prefix `faerlina.` ([Naxxramas](README.md)). Code: `src/Ai/Raid/Naxx/Faerlina/`;
nodes `faerlina` widow's embrace, mind control, priest position, tank cooldown, tank save, avoid rain, cleansing
totem, cure poison, redirect threat, position, choose target. Script `boss_faerlina.cpp`. She stands at
(3353.25, -3620.1) on a round floor at z 261.0; two steps at y -3636 lead south to the entrance side at z 259.1.

## Mechanics

Boss 15953 (40-player raid 351007), one phase, no berserk. Health 2.90M (10) / 8.79M (25), combat reach 2.55 yd.

| Ability | Script | Bots |
|---|---|---|
| Frenzy 28798 / 54100 | 60-80 s, then a minute after the last Frenzy or Embrace, for 30 min: +150% damage, +50 / 75% attack speed. No dispel type: Tranquilizing Shot does nothing. On 25 about 28k a hit every 1.1 s | An Embrace before it is due |
| Widow's Embrace 28732 / 54097 | Ends a Frenzy, **puts the next one off by a minute whenever it lands**, and stops the volleys for its 30 s, on both sizes | One every 45 / 48 s |
| Poison Bolt Volley 28796 / 54098 | Every 7-15 s on the **whole raid**: 3.0 / 3.8k and 1.6 / 2.0k every 2 s for 8 s, stacks to 3 | Totem and cures |
| Rain of Fire 28794 / 54099 | Every 8-18 s under a random player, 6 s: 2.5 / 3.2k every 2 s within 11.5 yd of its middle | Step out |
| Naxxramas Worshipper 16506 (351081) | Four, 84k / 210k health, 3-9 yd from her; Fireball at whoever holds them | Kept alive: each is one Embrace |
| Naxxramas Follower 16505 (351080) | Two, not on 10, 419k health: charge at a random player every 16-21 s, a 10 yd silence every 11-15 s | First kill |

**Who gives the Embrace**

- 10 and 40 players: a worshipper that dies within 15 yd of her centre. It can't be charmed.
- 25 players: only a **mind-controlled** worshipper that casts 54097 within 17.5 yd; the script then kills it. A dead one
  does nothing.
- 40 players: one before her Frenzy delays it by 30 s only, so there the raid waits for the Frenzy.

## Duties

- **Boss tank**: north of her at (3353.25, -3612.5), so that she faces the wall and melee stand south.
- **Second tank** (`worshippers`): at (3341.5, -3618), 12 yd west of her: inside the Embrace, outside most cleaves. He
  hits the healthiest one, and may use area damage only while one is loose.
- **Third tank** (`followers`): at (3361, -3617). Without one the boss tank takes them.
- **Ranged and healers** (`slot`): two rows south of her, 20.5 and 24.5 yd out, 4 yd apart. Every slot has z 261.0: from
  25 of them on, the outer ones stand on the round floor, where z 259.1 would send a bot below the map.
- **Targets**: a player's skull, the raid's sacrifice, followers, then her; never another worshipper. Tricks and
  Misdirection follow that pick to the tank who has it.
- **Splash hold**: an area spell waits while a worshipper stands within its own radius + 2 yd (10 yd for a chain) of
  where it lands. Damage-over-time spells for "any attacker" never pick one either.
- **Open**: on 10 most worshippers still die to splash before their Embrace is due. A fight longer than about 1:30 may meet a Frenzy
  with none left.

## Embrace clock

Counted from the pull, then from the last Embrace; a Frenzy that got through makes it due at once.

- **10 players, 45 s**: every damage dealer kills the worshipper with the lowest guid that stands within 14 yd of her.
- **25 players, 48 s**: a priest (`control`), damage dealers before healers, walks 3 s ahead to (3344, -3634), or on to
  17 yd from the nearest worshipper, casts Mind Control and gives the Embrace with the charmed one's spell as soon as
  he has it. The next priest follows if he dies, is silenced or out of mana, or his cast fails. Rain doesn't move him.
  While a **player** controls a worshipper no bot does.

## Tank, poison, Rain

- **In a Frenzy** her tank uses his buttons one after the other; with none ready, one Pain Suppression, Guardian Spirit
  or Hand of Sacrifice at a time. A human tank gets the same as calls.
- **Cleansing Totem** is every shaman's water totem for the whole fight (Mana Tide is let through).
- **Cures**: every bot that can remove poison takes its own patient, tanks first, then the lowest health, skipping those a
  Cleansing Totem or Abolish Poison already serves. Healers heal instead while a tank is under 40%. The class cures are
  blocked, they pick in list order.
- **Rain**: the shortest way out that keeps 30 yd to her (healers 36). The two tanks at her side step only in its first
  2 s; later the walk costs more than the last hit. Nobody walks back into it, and melee wait outside if their place is
  covered.

## Decisions

| Choice | Why |
|---|---|
| The Embrace before the Frenzy, where the guides use it after | It buys the same minute either way, and the tank never sees a Frenzy |
| Worshippers aren't stunned or controlled otherwise | The priest needs them; they are immune to most of it |
| No Heroism for a Frenzy | It goes at the pull like every other cooldown |

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `faerlina.phase`, `faerlina.holder` | raid | `1` calm, `2` Frenzy, `3` Embrace; who she is on |
| `faerlina.worshippers`, `faerlina.embraces`, `faerlina.embracedue` | raid | How many live; Embraces landed; `1` while one is due |
| `faerlina.sacrifice`, `faerlina.priest` | raid | The worshipper to kill; the priest with the duty |
| `faerlina.duty` | per bot | `boss`, `worshippers`, `followers`, `control`, `slot`, `free` |
| `faerlina.target`, `faerlina.defensive`, `faerlina.humancall` | per bot | The resolver's pick; the tank button; the call to a human tank |

`tools/botobs/bosses/grand_widow_faerlina.py`: `--embraces` (how late, who gave it, worshippers left, Frenzies),
`--poison` (how long a volley stayed), `--rain`, `--tanks`, `--deaths`, `--summary`.

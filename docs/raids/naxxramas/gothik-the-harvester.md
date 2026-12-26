# Gothik the Harvester

Slug `gothik-the-harvester`, prefix `gothik.` ([Naxxramas](../naxxramas.md)). Code: `src/Ai/Raid/Naxx/Gothik/`; nodes `gothik`
tank cooldown, interrupt, cure plague, taunt, leave knight, stay on living side, position, choose target. Script
`boss_gothik.cpp`; the 40-player raid has `boss_gothik_40.cpp` in `mod-individual-progression` and plays the same.

A wall along y -3360.78 cuts the room: living side south, dead side north, one gate between them.

## Mechanics

Gothik 16060 (351035 on 40), 1.09M (10) / 3.26M (25) health, reach 7.5 yd, no berserk. He takes no damage and holds
`UNIT_FLAG_DISABLE_MOVE` on his balcony (z 285.5) until phase 2. He resets when he leaves x 2618 to 2767, y -3435 to -3285.

| Ability | Script | Bots |
|---|---|---|
| Waves | First at 0:30, 23 of them, the last at 4:05. Living adds appear at y -3430, x 2670 / 2692 / 2714. 25: three trainees and two knights a wave, 10 and 40: two and one; always one rider | Everybody on the living side |
| Spectral adds | Each dead living add comes back on the dead side, a rider as a rider and a horse | They stand idle until the gate opens |
| Gate | Checked at 2:00: opens if one side is empty, about 2:03 in a trace. Else he opens it below 30% | Its state is read off the game object, never off the clock |
| After the gate opens | Every new add goes at the player nearest to **him** | The main tank stands nearest to the balcony |
| Shadow Mark 27825 | Living knight, 8 yd round it, 15 s | Only its tank inside |
| Shadow Bolt Volley 27831 / 55638 | Living rider every 5 s: 5.7-6.3k on 25, **only marked players** | Follows from the mark |
| Death Plague 55604 / 55645 | Living trainee, 15 s, a disease | Cured, tanks first |
| Arcane Explosion 27989 / 56407 | Spectral trainee every 2.5 s, 20 yd: 0.7k each | Killed in the opening, away from the ranged |
| Whirlwind 56408, Drain Life 27994 / 55646, Stomp 27993 | Spectral knight 5 yd, rider 20 yd, horse 10 yd. Unholy Frenzy only on the rider itself | Tanks hold them |
| Phase 2 | 4:34: he lands on the living side, then changes sides every 20 s until 30%. Each landing clears his threat, and he stands passive for 2 s (not on 40, where he goes for the farthest player) | The raid follows |
| Shadow Bolt 29317 / 56405 | 1 s cast without a pause, 2.9-3.5k / 4.5-5.5k on whoever holds him | Kicked |
| Harvest Soul 28679 | Every 15 s, -10% stats, up to 9 | Speed |

He does not stay where he lands: between two bolts he walks to his victim. A tank who meets him at the landing keeps him there.

## Places

Floor 267.68 everywhere, checked with `navprobe` for floor, mesh and sight through the open gate.

| Who | Where |
|---|---|
| Ranged and healers in the waves | (2691.2, -3387), 5 yd round it, 26 yd from the gate |
| Main tank, second tank in the waves | (2678, -3400), (2693, -3402): 15 yd apart, so melee can hit the riders clear of the knight's mark |
| Main tank, second tank at the gate | (2680.5, -3369), (2689, -3367) |
| Ranged and healers in phase 2, he is living side | (2695, -3377), 37 yd from his landing (2706, -3412.5) |
| The same, he is dead side | (2692.5, -3358) in the opening, 37 yd from his landing (2692.7, -3321), 19 yd from the other place |

## The fight

- **Targets** (`gothik.target`): spectral rider, living rider, spectral knight, horse, living knight, spectral trainee, trainee; a
  pick is kept until it dies. Melee leave living knights and anything within 9 yd of one to the ranged, and stay within 10 yd of
  the gate. A player's skull wins, except over a tank's job.
- **Tanks** (`gothik.duty`): main tank riders and horses, the others knights, trainees untanked. A tank fetches what is not on
  him and brings it to his place, but never takes one from a real player who tanks it or from a tank with the same job. Taunts go
  out within 30 yd.
- **Knights**: whoever else is within 8.5 yd of a living knight steps out to 11.
- **The gate** (`gothik.pile`): from 1:55 both tanks wait in front of it, and stay for at least 8 s after it opened and as long as
  more than three spectral adds fight. Then they take trainees too. With three adds on him a tank presses a defensive.
- **Cooldowns** wait for phase 2. At the gate only personal ones that are ready again by 4:34 go out, never Heroism.
- **Before he lands**: from 4:24 ranged and healers stand at the living side's phase 2 place.
- **Phase 2**: ranged and healers step to the other place (`gothik.north`) when he is more than 38 yd from theirs and nearer to
  the other. Melee follow him. Main tank living side, second tank dead side: he taunts as soon as Gothik goes for anyone else, any
  other tank 5 s after the landing. The tank who is free waits at the other place from 6 s before the next change.
- **Leftover adds** come first while more than three of them fight (`gothik.addsfirst`).
- **Kicks** (`gothik.kicker`): one bot per bolt, melee first, then the shortest cooldown; the next one after 0.4 s.
- **If the gate is still shut** in phase 2, because players split the raid, nobody walks at it: each bot fights what is on its own
  side.

## Decisions

| Choice | Why |
|---|---|
| Everybody on the living side in phase 1 | No death in six pulls, and it opens the gate at 2:00 |
| Two standing places at the gate | Held on the living side, the raid did nothing for 20 of every 40 s: a 10-player pull lost 25 s on one landing |
| His distance decides the step, not his side | He walks after his victim, so a place can stay in range after a change |
| Only **fighting** adds count in phase 2 | Up to nine spectral adds stand idle north of the gate to the end; waking them costs more than it gives |
| No threat redirect | His threat is cleared every 20 s, and each add has its own tank |

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `gothik.phase` | raid | `1` waves, `2` he is down |
| `gothik.holder` | raid | Whom he is on |
| `gothik.gate` | raid | `1` once the gate is open |
| `gothik.pile` | raid | `1` while the tanks hold the opening |
| `gothik.landings` | raid | Counts his landings |
| `gothik.deadside` | raid | `1` when the last landing was on the dead side |
| `gothik.north` | raid | `1` when the ranged belong in the opening |
| `gothik.addsfirst` | raid | `1` while adds come before him |
| `gothik.kicker` | raid | Who was asked to stop the bolt |
| `gothik.side` | per bot | `living` or `dead`, where it stands |
| `gothik.duty`, `gothik.target` | per bot | `riders`, `knights`, `living tank`, `dead tank`, `melee`, `ranged`, `healer`; the resolver's pick |
| `gothik.defensive` | per bot | A tank's button at the gate |

`tools/botobs/bosses/gothik_the_harvester.py`: `--gate` (opened, tanks there, marks and volleys), `--sides` (each landing: his
health, when a tank had him, how many ranged had stepped across), `--kicks`, `--support` (Heroism, Death Plague, buttons),
`--tanks`, `--deaths`, `--summary`.

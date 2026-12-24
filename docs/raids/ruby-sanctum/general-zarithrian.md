# General Zarithrian

Slug `general-zarithrian`, prefix `zar.` ([README](README.md)). Code: `src/Ai/Raid/RS/Zarithrian/`; nodes `rs
zarithrian` shield, taunt, fear answer, tank defensive, redirect, stand, yield, target; between pulls pull and
approach. Script `boss_general_zarithrian.cpp`. Distances run from centre to centre; +x is north, +y is west.

## Mechanics

Boss 39746, Onyx Flamecaller 39814 (25-man 39805, 39815). Heroic is the same fight as normal. Health 5.4M (10)
/ 18.3M (25) with this server's x1.3, a Flamecaller 202k / 741k before it. No berserk. He and his adds take
taunts without diminishing returns and are immune to all other control, **interrupt, silence, stun and grip
included**.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Cleave Armor 74367 | 9 s, then 15 s, on his victim: −20% armor a stack, five at most, 30 s; can't be avoided and deals no damage | Swap at 2, or one paladin clears himself | Swap at 2: 24, 54, 84 s; the old holder is clean when he is needed again |
| Intimidating Roar 74384 | 14 s, then 30 s: 4 s of stun and fear on everyone in sight within 100 yd, broken by any damage. **While his victim is feared he turns on whoever isn't** | Fear Ward, Tremor Totem | The holder gets the first ward and totem |
| Flamecallers | Pairs at 18, 58, 98 s, on 25-man a second pair 2 s later. They run 100 yd along the lanes, fight from 28.5 s on at E (3003.8, 501.3) and W (3015.0, 561.8), 62 yd apart, and never evade | Free tank holds, raid kills | Brought onto him and killed there |
| Lava Gout 74394 / 74395 | Add on its victim, three 2 s casts, then 8 s off: about 2k a second each | Kick it | Can't be kicked; the add tank takes it |
| Blast Nova 74392 / 74393 | Add, 20-30 s after it starts to fight, then as often: 2.5 s cast, 6-8k within 20 yd | Kick it | Dead before it |

**Reset edge.** An ellipse round (3013.4, 529.5), 45 yd in x and 100 in y, read on him every 2.5 s: only 8.7
yd north of his spawn (3049.7, 528.1).

**Way in.** He can't be attacked until Baltharus and Saviana are dead. He pulls at 23 yd in sight, and the
north opening is 34 yd wide with him in it, so nobody passes. The flame walls shut 7 yd north of him at the
pull and close both add lanes too. The lanes come in 50 yd from him: the east one past Elite pair G, the west
one past pair H ([trash](trash.md)). **Shut walls stop a bot's sight, spells and charges but not its walk**,
since the pathfinder's mesh has no doors.

**What clears Cleave Armor:** only Divine Shield, Ice Block or Hand of Protection. Each makes him leave the
covered tank within a second, unless the tank taunts him first and drops the shield inside the taunt's 3 s.

## Duties

- **Holder** (`zar.duty` 1): on (3000, 531), so he stands at (3014, 530), 30 yd from both lane ends and 44 yd
  from the edge.
- **Swap**: once the holder has 2 stacks the seat goes to a bot tank with none, from 3 on to one with fewer,
  who taunts at once. With only a human to relieve him the bots call the human's taunt; a bot taunts off a
  worn human holder.
- **Add tank** (2): waits on (3010, 531), takes each add with single and area taunts; hunters and rogues send
  him their threat while an add is loose. With three tanks two share the adds. He yields on the boss at 90% of
  the holder's threat until under 80%.
- **Alone** (one tank left): he takes only adds within 20 yd of the boss. A paladin at 4 stacks taunts,
  shields and drops the shield (`zar.shield`); no tank may use Divine Shield here otherwise.
- **Roar** (`zar.roar` 1 from 8 s before one is due): one priest wards the holder, a shaman of his group keeps
  Tremor Totem down, a warrior holder uses Berserker Rage in the cast (`zar.fear`). Priests and shamans get
  the two side places (3018.5, 509) and (3018.5, 551): **Tremor Totem reaches 30 yd**, and from the others he
  is out of it.
- **Places** (`zar.place`): fourteen round his north half, at most two bots on each. Healers nearest.
- **Targets** (`zar.target`): a player's skull; adds first, ranged from their landing, melee once one is
  within 20 yd of him; him alone at 10% or less.
- **Tank buttons** (`zar.defensive`, physical only): a swap 1.5 s late, a Roar on an unwarded holder, under
  40% health. A human holder gets the same as calls (`zar.humancall`).
- **No Heroism**: Halion comes within the debuff's 10 minutes.

Between pulls, within 130 yd of the platform:

- **Bots keep 28 yd off him.** One whose path to its leader comes nearer walks a lane whose Elites are dead,
  else waits.
- **A bot tank ordered on him** goes to (3010, 531) and pulls with his taunt; the other bots wait for that.
- **One bot tells the raid once** to use the east lane when a human nears the north opening.
- Bots left outside walk in through the shut walls.

## Decisions

| Choice | Source | Alternative |
|---|---|---|
| Middle of the platform, each wave killed on him | the user | At his spawn, adds held and ignored: the filmed 25-man kills, with half our adds |
| Swap at 2 | the user | 3 stacks, or one paladin all fight |
| Defensive only when the swap is late | the holder never goes past 2 otherwise | One each swap |
| Holder warded before any healer | the script turns him on whoever is free of the fear | Main tank first, the generic rule, blocked here |
| Bots may walk through the shut walls | the user kept it | They stay out for that pull |

## Known gaps

- Nothing here was seen in a trace yet.
- The third wave lands at 109 s, inside the Roar cast at 104 s: only a warded or totemed tank picks it up at
  once.
- A shaman outside the holder's group can't free him; bots don't rearrange groups.
- Pets of bots ordered on him may pull before the tank does.
- The side places are 16.6 and 11.4 yd from the lane ends: an add that stays there 20 s hits them with its
  Nova.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `zar.phase` | raid | `1` no adds, `2` adds up, `3` he is at 10% or less |
| `zar.holder`, `zar.armor` | raid | Who he is on, and that player's stacks |
| `zar.adds`, `zar.focus` | raid | Adds in the fight, the one the ranged shoot |
| `zar.roar`, `zar.warder`, `zar.totem` | raid | `1` coming, `2` just over; the priest and shaman on duty |
| `zar.duty`, `zar.yield`, `zar.shield` | per tank | `1` boss, `2` adds; `1` off him for threat; `taunt`, `on`, `off` |
| `zar.place`, `zar.stand`, `zar.target` | per bot | Place 1-14; `held`, `walk`, `none`; `add`, `boss`, `skull`, `none` |
| `zar.fear`, `zar.defensive` | per bot | `ward`, `totem`, `rage`; the button |
| `zar.humancall` | per call | The taunt or button a human tank was told to press |

No probe can show the approach, since the trace opens at the pull: `--pull` reads it off the snapshots before.

`tools/botobs/bosses/general_zarithrian.py`: `--pull` (whom he took first, who stood within 28 yd, who was
locked out), `--adds` (landing, lifetime, holders, Novas), `--tanks`, `--armor` (stacks at each swap, time
past 2), `--roars` (answers, feared, whom he turned on), `--places`, `--targets`, `--defensives`, `--deaths`,
`--summary`.

First pull, 25N: every swap at 2 stacks, each wave dead before a Nova, no add on a healer past 3 s, no Roar
with the holder feared, nobody north of him at the pull.

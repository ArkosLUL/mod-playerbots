# Ruby Sanctum trash

Slug `rs-trash`, prefix `rs.` ([README](README.md)). Code: `src/Ai/Raid/RS/Trash/`; nodes `rs trash` step,
interrupt, taunt, tank defensive, redirect, stand, disarm, target, melee flank. The mobs run on SmartAI, so
their timers come from `smart_scripts`. +x is north, +y is west; the entrance (3285, 533) is the north end.

**When it runs.** `RsTrashGate`: no encounter in progress and a Charscale fighting the raid. A pack that joins
a boss fight stays in the boss's trace, and that boss's targets take it as a `stray`. The tick opens the trace
with `MarkPull` once a bot and a mob are in combat, before any note, since earlier notes are lost.

## Packs

No boss's script needs one dead, and they come back after 14 days. The letter is found by spawn id
(`rs.pack`).

| Pack | Mobs | At | Kill it before |
|---|---|---|---|
| A | Commander, 2 Invokers, 2 Assaulters | (3066, 421), patrols to 45 yd from Baltharus | Baltharus |
| B | the same | (3100, 578) | |
| C | Assaulter, 2 Invokers | (3223, 449), patrols to 64 yd from Baltharus; his wave throws players near it | Baltharus |
| D | the same | (3241, 624), patrols to 40 yd from Saviana | Saviana |
| E | the same | (3255, 478) | |
| F | 2 Assaulters, Invoker | (3273, 596) | |
| G | 2 Elites | (3032, 449), (3047, 464), in the east lane to Zarithrian | Zarithrian |
| H | 2 Elites | (3059, 612), (3067, 592), in his west lane | |

Attacking a leader of A to D brings his pack, attacking a member may not. E to H join by their own aggro.
Aggro range about 22 yd, run speed 10 yd/s.

## Mechanics

Heroic is the same as normal. `GetEntry()` returns the 10-man id on every size. **Immune to sleep, sap, stun,
fear, polymorph and knockout**, so the guides' crowd control fails; interrupt, silence, root, slow, disarm,
Death Grip and taunts work.

| Mob, health 10 / 25 | Ability | Script | Bots |
|---|---|---|---|
| Invoker 40417, 0.5M / 1.9M | Scorch 75412 / 75419 | 2-6 s, then 8-12 s: 1 s cast on its victim, 8k / 12k | One elected kick per cast |
| | Flame Wave 75413 | 9-14 s, only with someone within 10 yd: 2.5 s cast, 9-10k within 10 yd, thrown back, slowed. **A kick does nothing, a silence stops it** | Silences are kept for it; after 0.7 s without one, step out |
| Assaulter 40419, 0.7M / 2.4M | Cleave 15284, Shockwave 75417 / 75418 | Shockwave 9-12 s, then 13-16 s: 13-15k / 16-20k and a 2 s stun, 15 yd deep, cone 90° / 24° | Tank stands behind the pack, melee behind the mobs |
| Elite 40421, 1.1M / 3.8M | Skull Crack 15621 | Swings every 1.25 s; stuns the tank 2 s | One per tank, disarmed in turn |
| Commander 40423, 1.1M / 3.8M | Mortal Strike 13737 | −50% healing, 5 s | |
| | **Rallying Shout 75414** | 5-8 s, then 50 s: 50 s on every mob within 20 yd but himself. A mob under it deals 25% more for each ally within 8 yd, so five in one clump deal double. His death doesn't end it | Dragged out of reach before the first |

## Duties

- **Second tank** (`rs.duty` 2): taunts the Commander at once and holds him at least 25 yd from the pack. The
  spot is found as he joins: 33 yd from the pack's, to the side of the raid, on floor with a straight path, 30
  yd from any sleeping Charscale and 35 from any boss's spawn. On Elites he takes the second one.
- **If the shout landed on two or more mobs** for another 8 s, he takes every second one, so that they stand
  apart.
- **Pack tank** (1): with an Assaulter in the pack he stands 6 yd behind it, seen from the raid, so that it
  faces away. Hunters and rogues send him their threat while a mob is loose.
- **Kill order** (`rs.focus`): a player's skull, then Invokers, Assaulters, Elites, **the Commander last**. A
  mob counts once a tank has it, or 3 s after it joined.
- **Area damage** waits until 3 s after every mob is on a tank, 9 s at most. The wait and both tank spots start
  over when another pack is left after the first one died.
- **Ranged and healers** step back when an Invoker or Assaulter comes within 17 yd (`rs.step`).
- **Generic interrupts are blocked** while an Invoker lives, else a kick is spent on a Flame Wave.
- **Tank buttons** (`rs.defensive`): two Elites or two rallied mobs on him, an Elite under 50% health,
  anything under 40%. A human holder gets the same as calls (`rs.humancall`).
- **No Heroism**, and no bot pulls a pack by itself.

## Decisions

| Choice | Source | Alternative |
|---|---|---|
| Commander out, pack first, him last | the user; the pack's four die to area damage, he only hits his tank | Him first; no drag |
| No crowd control | the immunities above | |
| Clear A and C, D, G before their bosses | patrols and lanes above | |
| A runtime spot for the Commander | pack A patrols; at A the south has no floor, at B neither | Fixed spots |

## Known gaps

- Nothing here was seen in a trace yet: above all whether the Commander's spot is found and reached before 5
  s.
- With one tank the Commander isn't dragged out.
- A straying mob is only taunted back: no Death Grip, no root.

## What a trace answers

`MarkPull` traces never end as `kill`: 30 s without combat ends them `idle`, and the test tool closing the
instance `mapgone`. So `rs_trash.py` judges the pull (`pull_outcome`): `kill` when every Charscale that fought
is gone from the last snapshot, `wipe` when more than half the roster died, else what the end record says.
`pull_progress` is the health the pack has left.

| Key | Shape | Says |
|---|---|---|
| `rs.pack`, `rs.mobs` | raid | The letter, `?` for an unknown spawn; mobs in the fight |
| `rs.phase` | raid | `1` pick-up, `2` pack, `3` only the Commander left |
| `rs.near`, `rs.rally` | raid | Mobs within 20 yd of the Commander; mobs under his shout |
| `rs.focus` | raid | The kill target |
| `rs.duty`, `rs.stand` | per tank | `1` pack, `2` Commander or second mob, `3` free; `held`, `walk`, `none` |
| `rs.target` | per bot | `tank`, `skull`, `focus`, `none` |
| `rs.step` | per bot | `wave` out of a Flame Wave, `back` from the pack, `stuck`, `none` |
| `rs.kick`, `rs.disarm`, `rs.defensive` | per bot | `wave` or `scorch`; `first` or `second` Elite; the button |
| `rs.humancall` | per call | The button a human tank was told to press |

`tools/botobs/bosses/rs_trash.py`: `--pack` (letter, duration, each mob's life and holders), `--tanks`,
`--shouts` (mobs in reach and under each), `--waves` (each Flame Wave cut or not, by whom, whom it hit;
Scorches landed), `--places`, `--targets`, `--defensives`, `--deaths`, `--summary`.

First pull, pack B on 25N: nobody in the Commander's reach at the first shout, no Flame Wave hit, the
Commander dies last.

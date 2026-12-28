# The windows between two trips into his sword, 25 heroic: the slow start and the Spirit Burst deaths

Data: 75 windows with 20 or more back (windows 265, 267, 268, 271), 104 landings of Vile Spirits, 1025 bursts, 236 Spirit Burst deaths.
R = the return, the moment he turns aggressive. "First" = the window after the first trip, "later" = the others. "New wave" = cast in this
window, "old wave" = cast before the trip. "Late spirit" = the one the core bug brings. 1% of him = 1.341M. k/s = thousand damage a second.
Scripts and outputs: `D:/OBSRecordings/lich-king-study/replay4/h1/` (`o_*.txt`). Simulator: `sim.py`, checked under Evidence 5.

## TLDR

1. **The free tank runs at where a spirit is, not at where it comes down.** Letting him meet it on its line, 4 yd up, cuts the dead of a
   landing from 1.6 to 0.6 (38 first), 1.4 to 1.05 (16 later new), 2.1 to 1.0 (19 old). He walks 14 yd less, nobody else moves.
2. **He needs a strong button at every landing.** He had one in 41 of 84 and died in 12 of 83. With one at each the model has none dead.
3. **A leftover spirit crosses among the raid and shrieks into it:** 30 of the 45 shriek deaths of 40 first windows. Its tank setting off first,
   14 yd to the side away from the casters, brings raiders in the cone from 2.4 to 0.6 a shriek. No damage lost.
4. **"Nobody shoots the leftover" is worth 3.4M (2.5%), once, but not yet.** As buttons go now, holding two kills the soaker in 39% of landings
   against 6% with none: a loss. With a button at every landing 0 to 3%: then up to 2.5M net, the largest gain here. So 2 comes first.
5. **Most of the slow start is not waste.** 34% of the first 42 s goes into leftover spirits, 23% into walks, nearly all needed.
   Each 1M of leftover health at R costs 23k/s for the whole window, 1.3M: the cure is the second winter, not the window.
6. **Bigger than all of it, and open: tanks die in 37 of 75 windows.** 30 of 138 Soul Reaper strikes kill the holder, 0 of 45 with a button and
   half his health. The second strike of a window finds a button on him in 18%.

## Changes, ranked

Worth in his health is an **Estimate**: lives by the price list below, for a pull with three returns (first new, old, new, old landing).

| # | change | before to after, replayed | worth a pull | walking |
|---|---|---|---|---|
| 1 | soaker meets a spirit on its line, 4 yd up; not under 50% health | dead 1.59 to 0.57, 1.39 to 1.05, 2.08 to 0.97 | 3.6 lives, 1.3M | his 76 to 62 yd |
| 2 | a strong button on him at every landing, his or an outside one | with rule 1 he dies in 5 to 14% of landings, then 0% (model) | 0.36 tanks, 1.1M | none |
| 3 | tank with a leftover crosses first, 14 yd aside of the casters | raiders in its cone a shriek 2.4 to 0.6 (59 shrieks) | 0.5 lives, 0.3M | his +6 yd |
| 4 | melee on him stay 4.5 s into his Vile Spirits cast, then run | 1.26M to 1.41-1.47M in 20 s (8 windows) | 0.15-0.2M a later window | none |

| # | starts in (`src/Ai/Raid/ICC/LichKing/Jobs/`) | risk |
|---|---|---|
| 1 | `LichKingVile.cpp`: `LandingVile`, `VileWalk` | more bursts on him: without 2 about 0.2 more dead tanks a pull |
| 2 | `LichKingVile.cpp`: `SoakButton`; `LichKingSaves.cpp`: `PickExternal` | Soul Reaper wants the same buttons (see Open) |
| 3 | `LichKingStack.cpp`: `LeftoverSpot`; `LichKingWalks.cpp`: `UpdateBot` | low; no leftover, no effect |
| 4 | `LichKingVile.cpp`: `Cross`; `LichKingStack.cpp`: `UpdateStack` | low; no gain while a spirit is up |

1 needs 2: more bursts on him (5.5 to 7.5 a landing, 3.9 to 5.5 in the worst 4 s). Build both in one round.

**Rule 1 as a script.** For each woken spirit not on him: the line from it to its victim's place. Its height falls evenly along it, so the point
4 yd up lies at 4 / height of the way back from the victim. Take points at least 9.5 yd off stack and camp that he reaches in time, at 7 yd/s
against 6.1. Go to the one whose time runs out first, look again every 0.5 s. No such point: his place, as now. Under 50% health: his place.

| how exact it must be (73 landings, no floor) | on him only | raiders hit | dead |
|---|---|---|---|
| his rule now | 5.6 | 9.7 | 1.77 |
| meets, true speed / speed guessed at 6.1 | 7.6 / 7.6 | 4.7 / 4.8 | 0.51 / 0.53 |
| meets 5 yd up / 3 yd up | 7.8 / 6.9 | 4.5 / 6.5 | 0.38 / 0.97 |
| meets, looks once a second / tank at 6 yd/s | 7.3 / 7.5 | 5.7 / 5.1 | 0.64 / 0.58 |

A taunt each 4 s in place of 8 s (two taunts, where the class has them) gives a further 0.06 to 0.4 a landing. No taunt at all costs 0.3 to 0.5
on new waves, nothing on old ones.

## What everybody should do in the first 30 s

| when | he | free tank | melee | casters and healers | spirits |
|---|---|---|---|---|---|
| R to R+9 | Defile at once, first swing at R+3.7 | takes every leftover, stands still beyond it | as now | to the waiting camp, as now | backs to the raid |
| R+9.2, the cast | channels to R+15, 63 yd in 5 s | with a leftover: off at once, aside | behind it; on him: stay 4.5 s | cross as now | behind their tank |
| R+20 to R+24 | in place | leftover beside him, as now | spirit, then him | spirit, then him | backs to the raid |
| R+24 to R+40, landing | | button, meets spirits | as now | as now | follow the tank |
| later R to R+17, old wave | as above | button first, meets spirits | cross at R, as now | cross at R, as now | wake at R+6.5 |

## Evidence

### 1. Clock (75 windows)

He is **not** passive until R+6.5. The core turns him aggressive at R (`EVENT_START_ATTACK`, moved to 1 s after the teleport back): Defile at R+0,
first step R+3.3, first swing R+3.7 (p10 3.4, p90 5.5, 72 windows), members back at R-1.0. R+6.5 is when the **old Vile Spirits** wake.
First window: Vile Spirits R+9.2 and R+39.2, Defile R+0 and R+32.5, Reaper R+7 to 9 or R+16 to 20 and 30.5 s later, sword at R+56.
Returns at 11:02, 12:42 and 14:25 (medians of 58, 36, 25 pulls).

### 2. Where the first 42 s go (54 windows of 267, 268, 271)

Share of what the living dealers would do standing on him at their own rate from R+42 on (about 9.4M a first window).

| | first (31) | later, late spirit (15) | later, none (8) |
|---|---|---|---|
| dealt to spirits | 33.6 | 30.1 | 0 |
| under rate on spirits | 6.6 | 8.5 | 0 |
| melee walking / ranged walking | 12.4 / 10.9 | 21.9 / 17.9 | 21.6 / 13.3 |
| on him under rate | 6.8 | 6.1 | 9.9 |

First windows by leftover health at R: under 0.3M 187k/s (4 windows), 2 to 4M 134k/s (18), 4 to 6M 75k/s (18); r -0.77.
Leftovers in 40 first windows: 1.4 with 3.78M. All dead at a median 33 s in the 27 where they die (p75 45 s), still up at the end in 9.
Of the damage aimed at a spirit 0.15 reaches him; aimed at him 0.11 reaches a spirit beside him (933 bins).
Warm up: a caster does 20% of its rate in the 1.5 s after a long walk, 36 to 46% up to 3 s, a melee 50% and 61 to 72%.

### 3. What the walks are for (seconds a window, all of a role together, first 42 s)

| | melee | ranged | healers | needed? |
|---|---|---|---|---|
| first, R to the cast | 20.6: seat 11.9, behind a spirit 5.9 | 34.0: waiting camp 29 | 20.2 | yes: it shortens the crossing |
| first, crossing (11 s) | 59.9: **behind a spirit 40.7**, seat 13.4 | 31.7: camp 27, Frost Trap 3.9 | 27.8 | yes, see below |
| first, after | 20.9: behind a spirit 11.1 | 13.7 | 5.9 | mostly |
| later, R to the cast | 72.2: seat 45.2, spirit 15.3, cone 8.7 | 53.2 | 30.0 | yes: old wave |
| later, crossing | 52.8 | 43.7 | 27.2 | yes: new wave |

- Walking behind a dragged spirit looks like waste and is not: melee do 1.43M in the 20 s from the cast, 0.97M of it on the spirit. Staying on
  him and running after him would give 1.17 to 1.33M (31 windows, his recorded track).
- He covers 63 yd at 12 yd/s, melee run 7. So leaving him at +0 s wastes 2 s at the far end; +4.5 s is the best start, +6 s no better.
- Short seat walks (under 6 yd, from R+20): melee 7.3, ranged 6.0 a window, together 0.09M. Not worth a change.

### 4. Who dies to Spirit Burst (75 windows, 236 deaths)

- 104 ranged, 97 healers, 24 melee, 11 tanks. 92 at the seats beside the middle, 71 `loose` (no free tank left), 51 in the stack, 10 behind a spirit.
- Two bursts within 4 s kill 127, three 53. A burst takes a median 21.5k of 36 to 47k; median health before the first is full. So not healing.
- First windows R+30 to 45; later R+10 to 20 (old wave, 61 dead) and R+35 to 50 (new wave, 78).

| landing | n | bursts on tanks only | raiders hit | dead | no free tank |
|---|---|---|---|---|---|
| first, new | 40 | 5.7 of 10 | 10.0 | 1.55 | 7% |
| later, new | 25 | 3.3 | 12.8 | 3.1 | 34% |
| later, old | 27 | 4.4 | 9.1 | 2.3 | 21% |

- Split by the late spirit: second windows with it 127 dead in 23, without 12 in 4. It kills the tank, not the soak: with a spirit on him the
  soaker still takes 6.1 spirits alone (40 landings), without 5.1 (33), but he dies in 10 of 49 against 2 of 34.
- **Which spirits get through** (338 of 778 with a soaker): the ones bound for melee 55%, ranged 42%, healers 35%. He came within a median 5 yd,
  but was 12 yd off at the burst. 5% of them had been taunted, 31% of the others.
- **Why he misses:** they fly a straight line from 15.5 yd up to the victim's feet and burst within 5.0 yd in 3D. They are low enough only on the
  last 0.29 of it, about 18 yd. He starts at any spirit under 8 yd and follows it from behind at 7 yd/s against 6.1. **Inference**, fits the replay.

### 5. The simulator against the recordings

First landings (38): recorded 5.9 on tanks only, 9.9 raiders hit, 1.29 dead; simulated 5.5, 9.6, 1.59. Old (19): 5.7 / 10.4 / 2.89 against
5.3 / 11.0 / 2.08. Later new (16): 4.8 / 13.1 / 2.81 against 5.9 / 8.6 / 1.39, too kind, so read that row with care.
His health: recorded dead 2 of 34 without a spirit and 10 of 49 with one, lowest health 50% and 31%; model 0.5% and 24%, 45% and 18%.
Layout check: window 265 had casters in the stack: 6.6 on tanks only, 7.0 raiders hit (8 landings), later builds 5.8 and 10.6 (30).
Simulated 7.6 and 5.5 against 6.0 and 8.5: same direction and size.

### 6. Soaker's health in the loop, targets redrawn (54 new landings x2, 19 old x4)

| | new: raiders dead / soaker dead | old |
|---|---|---|
| now, button in half, no spirit / one on him | 1.31 / 2%, 1.44 / 4% | 2.09 / 4%, 1.79 / 7% |
| meets, floor 50%, button in half, none / one | 0.60 / 1%, 0.73 / 8% | 0.82 / 4%, 1.07 / 12% |
| meets, button always, none / one | 0.49 / 0%, 0.66 / 0% | 0.75 / 0%, 0.67 / 0% |

### 7. Soul Shriek (241 casts between trips, 558 raiders hit, 73 dead, 45 of them in first windows)

Free tank standing still in first windows: 43 casts, 16 raiders hit, 1 dead. On the move in the crossing: 33 casts, 80 hit, 17 dead; the holder with one in the
crossing: 9 casts, 48 hit, 10 dead, so the free tank should hold every spirit before the cast. Replay of the crossing (59 shrieks):

| the tank with the spirit | in the cone at the shrieks | whole crossing |
|---|---|---|
| as recorded, among the raid | 2.4 | 2.3 |
| waits 8 s, crosses last | 1.0 | 1.1 |
| first, straight | 0.4 | 1.6 |
| **first, 14 yd aside** / 22 yd aside | **0.6** / 0.9 | **0.6** / 0.7 |

### 8. Price list (all **Estimate**)

- A living dealer takes 9k/s off him in a first window, about 10k later. Of three lives 1.6 are dealers. Dead dealers stay dead (219 of 243).
- One life in the first landing 0.59M, old wave of the second window 0.43M, its new wave 0.29M, old wave of the third 0.12M. Healers priced at 0.
- A dead tank: 7.5 raiders die in the next 25 s against 1.4 to 2.0 at the same second without, he loses 50 to 80k/s less: about 4M, less late.
  Some of it is a raid that was failing anyway, so take 4M as the top.

## The fallback: nobody shoots the leftovers, the free tank holds them

Gain: 3.9M aimed at spirits a first window (31) would give 3.4M on him, melee no longer behind a spirit counted in. Once a pull: 2.5% of him.

- **Can he hold them?** Between landings yes: two do 13.9k/s to him, one 7.8k, healers gave up to 27k; 1 dead in 252 s with two.
- **And soak?** Only with a button. His recorded bursts (72 landings) with 0, 1, 2 spirits added, model: dead in 6, 18, 39%, lowest health 39, 22,
  6%. With a button in each: 0% dead, lowest 67, 56, 48%. Recorded: 2 of 34 with none, 10 of 49 with one, 2 dead in the 22 s with two.
- **The shrieks:** none on raiders while he stands ahead of the raid, facing away. While he runs to soak they turn: 2.4 raiders in the cone at any
  second (simulated), and a landing sees nearly two shrieks. About 2 more dead a pull.
- **How long?** They live on in every later window, so he pays in four landings, and cannot take him over in a Soul Reaper's haste.
- **As buttons go now:** about 1.2 more dead tanks and 2 more raiders a pull, some 4M (**Estimate**) against 3.4M. Do not build it.
- **With a button at every landing:** 2 more dead raiders (0.9M) against 3.4M, so up to 2.5M. Try it in a round of its own once 2 is seen to hold.
  Healers then carry 8 to 14k/s more on him in every window; not modelled.

## Ruled out, with numbers

| idea | why not |
|---|---|
| Fallback with the healthy spirit only, the weak one killed | gives about 2.5M; one spirit on him in every landing: dead in 20% against 6% recorded |
| Casters beside the melee, (9, 30) on the new side | with rule 1 dead 0.63 to 0.20 (new), 0.88 to 0.39 (old), but see below |
| Casters 4 yd or 6 yd apart in today's camp | with rule 1 dead 0.59 and 0.98 against 0.63 |
| He is tanked nearer the middle, so the crossing is short | dead a landing 1.17 now, 1.94 at 10 yd, 2.90 at 20 yd; with rule 1 0.59, 1.23, 2.96 |
| One camp near the middle for both sides, (16, 4) | 2.37 dead, 1.38 with rule 1; also rejected in round 67 |
| Crossing at the second cast, before the sword (window 265) | next window starts 1.4M better, R+42 to 60 loses 2.0M (6 and 9 windows) |
| Melee let a dragged spirit go | no gain, see 3 |
| Fewer seat changes | 0.09M a window |

Casters beside the melee is the next step once 1 and 2 hold: the soaker then dies in 16 to 24% of old waves without a button, every caster walks
14 yd more a crossing (0.17M each time, four a pull), and it reopens the user's call 470. Lives yes, his health no.

## Open

- **Soul Reaper's strike on the holder** (138 strikes, 30 dead within 2 s, median 78k before cuts). No button: 75% health or more 6 of 60 dead,
  50 to 75% 8 of 13. Button: 0 of 45 from 50% up. Under 50%: 16 of 20, button or not. Buttoned 76% before R+12, 18% after R+25, where 15 of 67 die.
  A swap comes after the strike and cannot help it. The saves are forecast already (`LichKingSaves.cpp`); why the second one is bare is not traced.
- Buttons: a window has two strikes and one or two landings. Whether both tanks' and the healers' buttons cover all four is not counted.
- "No late spirit" rests on 8 later windows. It reaches first windows only at about R+48, so their figures hold as they stand.
- 13 of 81 landings of 267 to 271 had no soaker at all, 3 to 9 dead each. That is the price of the dead tanks above.

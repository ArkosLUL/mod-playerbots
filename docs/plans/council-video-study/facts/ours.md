# Ours: Blood Prince Council 25 heroic, what our bots do and what it costs

## TLDR

1. **A kill takes 3:52 (median), and 82 s of it are lost (mean 90)** against the raid's own steady rate (256k a second, 0.65% of the pool; whole fight 0.43%).
2. **Changes of prince cost most: 35 s a kill, 7.7 s each.** Most ranged stand in reach of the new prince at once, yet first hit him 6 to 10 s later: all of
   them walk to their stand first, in Keleseth's and Taldaram's phase one shared node. Melee walk 26 to 37 yd whenever Keleseth is part of the change.
3. **Keleseth's phase runs at 46% of the steady rate.** His holder is a DK damage dealer doing 3.6k a second against 14.7k for a normal dealer, so the threat
   brake stops 1% of the raid at the start of the phase and half of it at the end.
4. **Heroism is almost never cast: 28 of 30 pulls had none**, with three shamans ready. Two of our own rules exclude each other (moment 10).
5. **Bots sink through the floor of the stage** and die of Shadow Prison on the way: 4 of 30 pulls, first cause of 1 of the 2 wipes (2 of 5 in window 198).
   Cause: the walk to a nucleus takes the walker's own height for its goal, never the stage's.
6. **6 of the 7 wipes are chains of Empowered Shadow Lances** at one death every 2 to 3 s, once Keleseth is off his holder.

## Basis

- **Window 199, 30 valid 25H pulls** (`631_1227` to `631_1256`, build `9aed8c1b4`, 30 raids at once): 28 kills, 2 wipes. Every number is from these unless it
  says otherwise. **Window 198** (120 raids at once, 25 kills in 30) is used only for its five wipes and one count, always named.
- Pool 39.65M, 30% buff. Raid: 2 tanks, 5 healers, 18 damage dealers; one of them holds Keleseth.
- Spread is written median [10th to 90th percentile]. Places are polar, median over pulls.
- **Damage** is per hit, by source, pet and target, from the combat log events Chronicle keeps (a trace's own `dealt` counts pets and idle princes in). Check:
  hits on the empowered prince add up to 0.97 to 1.00 of the pool in all 28 kills.
- **Seconds lost** = damage missing against each dealer's own average while it stands in reach, unhindered, in a quiet stretch, divided by the raid's sum of
  those averages. Each dealer's each second has one moment and one state, so the parts add up to 90 s, the mean (median 82 [65 to 119]). The best 20 s stretch
  of a pull is 0.70% [0.63 to 0.78] a second.

## What costs us most, ranked

Seconds of fight lost a kill, mean over the 28 kills. Each second is counted once.

| # | Moment | Lost s | 10th to 90th | Each | Main parts |
|---|---|---|---|---|---|
| 1 | Change of prince | 35.0 | 27 to 42 | 7.7 s, 4.5 a kill | walking 12.3, standing out of reach 4.6, Prison rest 4.4, slow restart 5.2, holder 4.1 |
| 2 | Rest of Keleseth's phases | 18.7 | 12 to 28 | about 13 s, 1.4 a kill | **threat brake 8.0**, slower damage 2.7, standing 2.0, holder 1.9 |
| 3 | After a Kinetic Bomb landing | 10.3 | 1 to 20 | 4.5 s, 2.3 a kill | Prison rest out of reach 3.8, walking back 2.6, holder thrown 2.0 |
| 4 | Empowered Shock Vortex | 9.9 | 4 to 15 | 3.5 s, 2.9 a kill | the 4 s cast 3.2, after it 6.8 (Prison rest 3.1, walking back 2.0) |
| 5 | The pull | 6.2 | 6 to 7 | once | ranged walking to their nodes 3.3 |
| 6 | Rest of Taldaram's and Valanar's phases | 4.8 | 0 to 8 | | small walks, bomb shots |
| 7 | Dead dealers | 4.2 | 0 to 10 | median 0.1 | `1237` alone 55 s, seven others 4 to 14 |
| 8 | After a Shock Vortex hit | 1.0 | 0 to 3 | | |

**The same 90 s by what the dealer was doing:** walking out of reach 15.2, **walking while in reach 15.0** (13.3 of it ranged), resting Shadow Prison out of
reach 14.6, holding Keleseth 12.0, standing out of reach 9.1, threat brake 9.0, bomb shots 5.3, dead 4.2, working but slower 3.3, no target 1.1, chased by a
ball 0.7, on an idle prince 0.5.

- **Not in the table: Heroism.** Never cast in 27 of 28 kills. Worth about 4 s in Keleseth's phase as he is fought now, about 8 s in a phase where the raid
  really hits (Estimate: 20 to 25% more damage for 40 s).
- **Damage on princes that take none is 12.5% [10.7 to 14.2] of the pool**: ranged 5.3, tanks 3.6 (they need the threat), melee 3.2. Most of it falls in the
  20 s after a change, DoTs and casts under way: 3.1 s of raid damage a change. It overlaps row 1, so don't add it.
- **Inferno balls cost no damage** anybody can see: the raid stays at 69 to 74% of steady through a ball's flight, as before it.
- By role, in seconds of the raid's fight (pets counted with their owner):

| | Change | Rest of Keleseth's | Bomb landing | Vortex cast | Pull | Rest of the others | Dead | All |
|---|---|---|---|---|---|---|---|---|
| Ranged | **18.4** | 9.6 | 3.7 | 1.0 | 3.8 | 3.5 | 1.6 | 42 |
| Melee | 12.4 | 7.3 | 4.6 | 7.4 | 1.9 | -0.6 | 2.6 | 36 |
| Keleseth's holder | 4.1 | 1.9 | 2.0 | 1.6 | 0.4 | 1.9 | | 12 |

- Of the pool ranged do 50.6%, melee 39.5%, ranged pets 4.3%, tanks 2.1%, melee pets 1.6%.

| Phase | Phases | Rate, % of steady | Lost s |
|---|---|---|---|
| Valanar, first | 28 | 90 [84 to 95] | 4.6 |
| Valanar, second | 28 | **55** [38 to 72] | 21.3 |
| Taldaram, first / second | 28 / 18 | 70 [55 to 80] / 70 [53 to 73] | 14.0 / 13.9 |
| Keleseth, first / second | 28 / 11 | **46** [32 to 58] / 38 [27 to 58] | 25.2 / 27.2 |

**The number of Keleseth phases sets the length:** 3:42 with one (12 kills), 4:12 with two (16). So a kill is 30 s longer when Keleseth is the first random
prince (4:15 against 3:45). His seconds explain the length better (correlation 0.77) than deaths (0.65) or the raid's rate (0.34).

## The ten moments

### 1. The pull

- The raid opens stacked at the centre, healers already spread round 289°,14. Valanar reaches his place in 10 s: 350°,38 with his tank at 350°,40; Taldaram
  333°,42, tank 333°,45. They stand 13 yd apart from then on, all fight.
- Keleseth is picked up by the DK dealer (27 of 30) at the centre, and stays there: 353°,14 at 10 s, 346°,8 at 20 s. At 5 s he is on a healer in 57% of the
  pulls, at 10 s in 10%.
- Melee run with Valanar (352°,26 at 5 s, 351°,34 at 10 s). Ranged walk to their nodes at 0°,28 while in reach.
- Raid damage: 25% of steady at 4 s, half at 7 s, full at 12 s, then 100 to 130% on cooldowns to 20 s. No Heroism.

### 2. Valanar empowered, and his Empowered Shock Vortex

- Between casts melee stand on one spot behind him (351°,34 to 36), ranged on nodes round 0°,28 (nearest neighbour 13.5 yd), healers round the centre.
- Casts: 2.9 a kill. In the first phase at 0:17.5 [0:16 to 0:20]; in the second at 13 s [11 to 17] after the change and 30 s later.
- 17 members are within 30 yd as he casts. Melee run 13 yd out and are thrown 11 yd [0 to 27]; first hit on him 2.4 s after the landing, for a tenth of them
  15 s. Melee damage falls from 37 to 10% of the raid's steady rate for 5 s and needs 20 s to come back (`1227` 0:15.1, `1228` 0:17.7).

| Cast | n | Hits by a neighbour's vortex | Closer than 10 yd to somebody | Deaths |
|---|---|---|---|---|
| First phase | 28 | 4 [2 to 10] | 4 of 18 | 0 |
| **First of the second phase** | 28 | **15 [7 to 44]** | 8 of 17 | **13** |
| Second of that phase | 24 | 6 [2 to 15] | 5 of 19 | 1 |

- The dangerous one is always the same: the raid is still arriving from Taldaram's or Keleseth's shared node, at 6 Prison stacks. Worse if a bomb landed just
  before: 28.7 neighbour hits on average (11 casts) against 12.0 without (41 later casts). `1237`: bomb 2:35.3, cast 2:35.9, 87 hits, five dead at 2:40.0.

### 3. The change of the empowered prince

The Invocation flies at 25 yd a second, so targets turn 0.8 to 2.0 s after it. All medians, holder left out.

| Change | Princes apart | Melee short of him | Melee first hit | Ranged already in reach | Ranged first hit | Ranged walk in 10 s | Lost s |
|---|---|---|---|---|---|---|---|
| Valanar to Taldaram | 13 yd | 9 yd | 2.8 s | 66% | 7.1 s | 35 yd | 6.7 |
| Taldaram to Valanar | 14 | 8 | 2.7 | 70% | 6.4 | 33 | 5.2 |
| Valanar to Keleseth | 41 | 32 | 6.4 | 38% | 10.0 | 27 | 7.7 |
| Taldaram to Keleseth | 43 | 35 | 7.6 | 88% | 7.8 | 23 | 9.7 |
| Keleseth to Valanar | 33 | 26 | 6.6 | 94% | 5.9 | 21 | 7.6 |
| Keleseth to Taldaram | 42 | 37 | **9.0** [5.1 to 22.7] | 53% | 8.3 | 27 | 9.4 |

- Raid damage: 9% of steady in the first second, 3% in the second, 21% at 4 s, 50% at 10 s, 60% at 14 s. Before the change it was 70%.
- **Ranged:** once in reach they need another 5.5 to 7.6 s, in every kind of change. They walk to the shared node (or back to their own), and stop shooting
  for it. Even princes 13 yd apart cost 6.7 s this way.
- **Melee:** first step 1.1 to 2.5 s after the change. A tenth needs 17 to 31 s or more when Keleseth is part of it: a Shock Vortex in the way (`bpc.dodge`
  `rejoin`), then 6 Prison stacks and a rest out of reach. `1227` Ichbax 1:32 to 1:57: stands 5 s, walks round a vortex, rests 9 s at 274°,32, first hit 1:56.

### 4. Keleseth empowered

- **Where:** Keleseth is about the centre, not at his planned place 51°,26: 38°,11 with a wide spread, 18 yd from it. Ranged and healers all on one node at
  26°,31, melee with him. Valanar and Taldaram stay on the stage, 34 and 42 yd from him.
- **Holder:** a DK damage dealer (88% of the time), a paladin or mage once it is dead. A tank has him 1% of his phases. It holds 4 Dark Nuclei [2 to 5], walks
  172 yd a minute for them, is within 6 yd of him 24% [10 to 44] of the phase and does 3.6k [2.0 to 6.8] a second.
- **The brake grows with the phase**, share of living dealers held off him:

| Seconds in | 0 | 5 | 10 | 15 | 20 | 25 | 30 | 35 | 40 | 45 |
|---|---|---|---|---|---|---|---|---|---|---|
| Braked | 1% | 3% | 5% | 14% | 19% | 26% | 31% | 36% | 45% | 51% |

- **It still does not hold him:** he turned on a member that does not hold him in 19 of 28 kills. Of the 14 turns longer than 1 s that hit a dealer, 11 were
  on one already braked: in the 6 s before they had done 11 to 132k, the holder 3 to 58k. One lance kills (65 to 86k), or the second after a shield took the
  first. The DK taunts at once or 3 to 5 s later, and its taunt is 8 s away again (`1228` 1:51.6 taunt 1:51.7, he is back on the warlock by 1:57.5; `1241`
  0:58.3 taunt 0:55.3 and 1:03.4; `1240` 2:00.9).
- Deaths here: 18 of the 39 in kills, 13 of them members that did not hold him.

### 5. Taldaram empowered

- Taldaram 333°,43 on his tank 333°,45, melee on him, ranged and healers all on one node at 337°,18, 25 yd off.
- **Inferno balls:** 108, two a phase. Chase starts 3.0 s after the cast begins, lasts 4.3 s [2.2 to 6.9], 34 yd [21 to 57], and changes its victim once: it
  marks a ranged (57) or healer (26) and goes off on a **healer 90 times of 108**, by healing threat, at 333°,19, which is the shared node.
- That node soaks it by accident: 20 different members take 131 Flare hits, so the ball has no stacks left and Flames do 11.6k to 12 members. No death in the
  kills. With few alive, or a ball that jumps late, it kills (`618` below).
- Plain balls (234, other phases) go off on a healer 165 times at 356°,22, 1 to 2 members hit.

### 6. Kinetic Bombs

- **Up at once:** three 37% of the time, two 34%, one 17%, none 12%; mean 2.0. 2.7 new ones a minute, half live their full 60 s.
- **Who:** one hunter most of the time (59% of shots: Steady Shot, Auto Shot, Aimed Shot), then mages 19%. A bomb takes 11 shots [1 to 20] and 5 pet hits, hit
  8 yd over its ground (pets 6). Bomb shots cost 5.3 s a kill.
- **Landings: 65 of the 306 bombs of the 28 kills, 2.3 each [1 to 4]** (69 hits on the raid, four bombs hit it twice). Median 53 yd from the centre.
- **A landing** hits 17 members, throws them 38 yd, takes 145k health and costs 4.5 s of damage. **16 of the 39 deaths in kills came within 12 s after one**,
  by what meets the raid next: a Vortex cast (`1237`, `1227` 2:23.5 then three dead 2:33.0), a lance (`1238` 1:12.7 then 1:16.8), Prison (`1230` 3:55.5,
  `1245` 3:07.4 and 3:13.5).

**Why the 65 land.** Never for want of a deal: each had a living shooter and a pet, dealt 0.14 s after it appeared (at most 0.3 s). What the shooter did:

| | New, first fall (33) | Older (32) | All |
|---|---|---|---|
| Out of reach as the window opens | 20 | 6 | 26 |
| In reach, a cast at the prince under way or its own shot too slow | 2 | 17 | 19 |
| Thrown by another bomb or the Empowered Vortex | 2 | 7 | 9 |
| In reach, but walking to a stand or dodging | 5 | 1 | 6 |
| Chased by a ball | 2 | 1 | 3 |
| Another action first (Ice Barrier `1229` 3:36.2, Evocation `1255` 3:33.8) | 2 | 0 | 2 |
| No shooter, or dead | 0 | 0 | 0 |

- New by phase: Taldaram 15, Keleseth 12, Valanar 6; by seconds since the change: 6 before 12 s, 10 to 30 s, 17 later. Older: Valanar 14, Taldaram 10,
  Keleseth 8; 9, 15, 8.
- **New bombs land by distance.** Shooter in reach at the deal: 8 of 202 land (4%); up to 45 yd off 6 of 54; farther 19 of 50 (38%). The late ones take their
  first step 1.7 s after the deal, the caught ones 0.1 s: 14 of 25 went on casting at the prince, 4 rested Prison. For 8 the one approach spot lay near a
  Shock Vortex, so they got no walk at all (`1229` 1:53.5, `1231` 2:13.6, `1245` 2:31.8).
- **Older bombs land by the 3 s refusal.** 30 of 32 shooters were in reach at the last hit, 7.1 s before the ground. `ShotFor` refuses while Unstable, the
  first 3 s; the cast under way, 1.3 to 2.1 s of cast and 0.5 to 1.3 s of flight eat the rest. A hit while Unstable is not wasted: the 3 s of lift start anew.
- **41 of 65 miss by a hair:** the shooter's own shot arrives within 1.3 s of the landing, 28 before it and 13 after (`1256` 2:38.0 same instant, `1228`
  2:34.9 0.3 s after). Pets, 44 yd off for new bombs and 26 for older ones as the window opens, hit within 1.3 s of 25 landings.

**Rules that would save most** (`BloodPrincesBombs.cpp`; all savings and costs are **Estimates**, nothing was run):

1. **`ShotFor` (`:244`, `:247`): shoot from 7 s before the landing, counting the rest of the rise, Unstable or not.** Keep `WindowHeight` (`:49`) at 5 s and a
   height limit. **Saves about 25 of 65** (18 older, 7 new); a replay of each landing says 42 (29, 13), too kind as it knows no other mishaps. The 18 come
   from real falls: 0.8% land with a second hit inside 3 s (13 of 1612), 1.9% without (31 of 1644), which may partly be easier moments. Costs about 3 s of
   damage a kill, if no second cast starts while the own shot flies (6.5 s without that check); no walking. The 25 give back about 4 s, so it pays mainly in
   deaths.
2. **`AssignBombs` (`:222` to `:231`): out of reach, rank by arrival (cast left, walk, cast), not by class, and leave at the deal; `BombApproach` (`:286`)
   tries another spot when its one is in a Vortex.** **Saves about 10 of the 33 new ones** (range 5 to 13; replay 20). Costs 0.4 s a kill. Walks get shorter:
   9 yd instead of 12 (mean of the 103 bombs dealt out of reach), 53 of them to another shooter, mostly shaman or priest.

Both: about 30 of 65 (replay 49). Neither helps a shooter thrown just before (`1234` 2:32.2, `1253` 3:01.3) or a bomb 55 to 60 yd from every free ranged
(`1231` 2:13.6, `1239` 3:33.9).

### 7. Shock Vortex on the floor

- 7 a pull [6 to 9], each 30 s, 4 members [0 to 14] within 13 yd as one lands. They leave: ranged and healers one node (13.5 yd), melee and tanks 6 yd.
- It hits 0.5 members on average (3.8 hits a pull). Tanks barely drag: a prince with one within 15 yd moves 0 to 3 yd in 6 s.
- The cost is indirect: melee walk round them on the way to a new prince (moment 3), and the way back to Keleseth is shut (wipe `1233`).

### 8. Dark Nuclei outside Keleseth's phase

- The same DK holds him near the centre (34°,9) and takes the nuclei: 3 on it [1 to 5] of 5 alive. It walks 93 yd a minute [41 to 148] for them.
- As his phase begins it has 2 [2 to 3] when he is first at 0:45, 3 [1 to 5] later; 40 s in 5 and 3.
- **These walks end under the floor** in `1234`, `1235`, `1244` and `1246`, see below.

### 9. Shadow Prison

| | Ranged | Healers | Melee | Holder | Tanks |
|---|---|---|---|---|---|
| Time at 6 stacks or more | 22% | 18% | 18% | 30% | 9% |
| Highest stack, median | 10 | 9 | 8 | 17 | 8 |
| Resting, seconds a pull | 82 | 55 | 40 | 34 | 28 |

- 26% of all damage the raid takes, second to the princes' melee (35%). What moves them: the walk to the shared node and back (61 to 72 yd a minute for
  ranged), bomb throws, melee walks to a prince.
- Resting is free while in reach. Out of reach it costs 14.6 s a kill, two thirds of it melee.
- Four deaths to it in the kills outside a Vortex landing: two under the floor, two after bombs.

### 10. The end

- Length of the kills 3:52 [3:32 to 4:30], shortest 3:25.4 (`1232`), longest 5:13.5 (`1237`). Order: Valanar, then Taldaram and Keleseth in either order (16
  and 12 kills), Valanar again. 11 of 28 kills without a death (3:43 against 4:02 with one).
- **Heroism and Bloodlust: 2 of 30 pulls** (`1233` 0:50.2, `1238` 3:07.5), by a healer 3 to 4 s into Keleseth's phase, its target Valanar until then. In
  window 198 also 3 of 30, each by a healer 2 to 5 s into that phase, target Valanar.
  - No raid was Sated: the death records of the 17 other pulls with a death never carry it, and other shaman cooldowns went out at 0:07 to 0:15.
  - Why: our rule opens it only while Keleseth is empowered (`BloodPrincesCommon.cpp:144`), and the general rule wants the target boss on a **tank** for a few
    seconds (`TankHasHeldBoss`, today in `src/Util/EncounterHelpers.cpp`). At 25H Keleseth is on a damage dealer. So only a healer that has not yet turned
    from Valanar can cast it.
- Divine Sacrifice 81 times for 91 Vortex casts, in all 30 pulls. Divine Hymn 45 times in 26, mostly after a landing. Aura Mastery 25 in 19, in Taldaram's
  phase. Pain Suppression and Guardian Spirit about once a pull, in Keleseth's.

## Deaths

**39 in the 28 kills:**

| Killer | Deaths | Set up by | Where to look |
|---|---|---|---|
| Empowered Shadow Lance | 18 | 13 on members past the DK's threat, 5 on his holder | `1231` 2:04.7, `1249` 1:07.3, `1256` 3:35.8 to 3:48.5 |
| Neighbours' Empowered Vortex | 14 | first cast of the second Valanar phase (13), a landing just before (10) | `1237` 2:40.0, `1227` 2:33.0, `1255` 2:30.9 |
| Shadow Prison | 4 | two under the floor, two after bombs | `1235` 0:32.1, `1246` 1:34.9, `1230` 4:00.0, `1245` 3:15.0 |
| Valanar's melee | 3 | his tank thrown by the bomb and the Vortex, dealers passed its threat | `1237` 2:51.6 to 2:56.5 |

Two of the 14 Vortex deaths were Prison ticks in the same instant (`1227`).

**Under the floor.** Walking on the raised stage (31 to 43 yd from the centre, 4 to 27° and 337 to 346°), a bot sinks at 7 yd a second, 25 to 105 yd deep, and
either comes up again or dies of Prison stacks. Twice it was 270 yd below at once.
- Window 199: 4 of 30 pulls, each time the DK holding Keleseth: `1234` 1:14.1 (back at 1:25), `1235` 0:11.0, `1244` 0:16.3, `1246` 1:27.0. The last three
  died. Window 198: 4 of 30 pulls, 12 falls (`605`, `606`, `614`, `626`). Four more dips of 10 yd for 1 to 2 s (`1233`, `1243`, `599`, `614`).
- **Cause of 9 of the 16 falls, all four of 199: `GetBpcNucleusWalk`** (`BloodPrincesNuclei.cpp:215`, the same at `b3823b9de`). Its goal keeps the walker's
  height, 361.2 to 361.5; the stage there is at 363.5 to 364.1. Goals up to 2 yd under the stage: 97 walks, 78 got there, none sank. More than 2 yd: 117
  walks, 19 got there, 12 sank. Inference from the core: a path point drops to the first floor below its height plus 2 yd, here the ground 270 yd down.
- `1235` and `606` are the same walk, from 344°,1 to 13°,37 and to 4°,35. The bot is at exactly that place, height 92 and 88, in the next sample. Inference: a
  bot's first walk counts as low activity for 4.5 s, and such a bot is teleported to the end of a path over 150 yd (`MovementActions.cpp:4114`).
- The other 7 (`614`, 0:51 to 0:58) follow from one: the holder sank on such a walk at 0:29, Keleseth came after him and stood at 341°,41, height 359.9, 4 yd
  under the stage, 0:38 to 0:57. `reach melee` looks for the floor from his height and sent the melee to height 96.5.
- Not the cause: `bpc.dodge`, `bpc.regain` and the stands. No fall follows one; 6402 of their 6403 walks onto the stage aimed within 1 yd of its floor.

**The two wipes of window 199:**
- `1244` (5:10.7). The DK holder sinks at 0:16.3 and dies at 0:34.1 with 23 Prison stacks. The next DK has Keleseth for 11 s before his phase, with 14 to 21k
  damage in 6 s against 52 to 79k: five braked dealers and the DK dead 0:57 to 1:11, three more by 1:30. Second Keleseth phase: ten more, 7 alive at 3:50.
- `1233` (8:13.5). At 1:06 the holder leaves Keleseth for a nucleus 19 yd the other way. He turns on a warlock; a Shock Vortex shuts the way back and the
  holder waits 36 yd off (`bpc.regain` `wait`, 1:12 to 1:32) while he kills a braked dealer every 2.2 s, nine in all. His third phase takes ten more. Best
  20.7% of the pool.

**The five wipes of window 198** (kept out of every number above):
- `606` (2:50.9): the DK holder is 274 yd under the floor from 0:13.2 to the end. At 0:45.5 nobody holds Keleseth: 14 dead by 1:27, healers first.
- `614` (8:45.4): seven melee sink on their way to Keleseth 0:51 to 0:58, five die of Prison 1:01 to 1:08, then eight lance deaths by 1:32. 57% of the pool
  left.
- `617` (5:49.4): at 0:59.9 he leaves the DK, 4 yd away, for braked ranged: four dead by 1:10. A bomb at 1:13.3 throws the DK 40 yd, dead 1:19.5, the next at
  1:33. Second Keleseth phase 14 dead.
- `599` (10:10.9, berserk): bomb 1:08.7 throws the DK, dead 1:12.3; two more holders by 1:22.6. Second Keleseth phase 13 deaths, the last twelve run into the
  berserk.
- `618` (4:43.1): at 3:43.3 an Inferno ball jumps from its victim to a healer on the shared node, one Flare hit before that: ten dead at once at 77 to 115k.

## To correct

- **Boss doc, Known gaps, "`heroism` read n/a, likely Sated from there too":** not Sated, see moment 10. "Lust already waits for Keleseth's phase" is true,
  and at 25H it waits for ever.
- **Reader `--guide` `heroism`** says n/a when nobody casts it, so the hole never shows as a FAIL.
- **Reader `--climb`** looks only over 20 yd up. It says "off the floor: none" for `1235` and `1244`, whose DKs were 270 and 70 yd below.
- **Reader `idle princes`** passes with 0 casts (`1227`, `1228`) while 13.6 and 13.4% of the pool goes on idle princes: it skips DoTs and casts under way at a
  change.
- **Plan and boss doc, Keleseth's place 51°,26:** at 25H he is never fought there, his holder stays near the centre (38°,11 in his phase).
- **`bpc.ball` keeps its last value** after a ball is gone (`1227` Ichbai `plain clear` from 0:26.6 on): take a ball's victim from the ball's own target.
- **`vortex spread`** averages over a pull. The first cast of the second Valanar phase is the problem, the first phase is nearly fine.
- Checked and right: reader and I agree on `1228` (71 neighbour hits, flicks 1:51.6 and 1:57.6) and `1227` (35 neighbour hits, one landing 2:23.5, 11 bombs).

## Not settled

- What Keleseth's phase would give with a real tank on him at 25H: no pull has one.
- Why three walks with a goal 2.5 to 2.9 yd under the stage stayed on it (`1241` 3:22.5, `1249` 3:44.3, `624` 0:15.9), and proof of the teleport in `1235` and
  `606`: the trace logs neither path nor teleport.
- How much of the ranged walk at a change is needed: `facts/walks.md`.
- What Heroism is worth here: too few casts to measure.
- Whether the holder's threat or his long absence for nuclei weighs more in a flick: at the start of one it is 3 to 20 yd off him, on both.

## Pull list

`631_<n>_blood-prince-council_<epoch>`, window 199's epochs are 179777 plus the four digits given.

- 199: 1227, 1228 5912; 1229, 1230, 1232 5924; 1231 5935; 1233 5928; 1234 5923; 1235 5946; 1236 5950; 1237 5970; 1238 5948; 1239, 1240 5947; 1241, 1244 5965;
  1242, 1243 5964; 1245, 1246 5963; 1247 5979; 1248 5975; 1249 5976; 1250 5978; 1251 5999; 1252, 1253 5992; 1254 6031; 1255 6014; 1256 6077.
- 198, wipes: 599 1797769475; 606 1797769505; 614 1797769538; 617 1797769575; 618 1797769576.

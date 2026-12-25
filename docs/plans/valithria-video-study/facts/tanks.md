# Ours: Valithria 25 heroic, the tanks, the length of the kill and the deaths

## TLDR

1. **The spot.** Tank with his back to the pillar, as far out as the floor goes: **west (0, +32.3), east (0, -31.3)**, offsets from her. The abomination
   then stops 4.6 yd inward, at **(0, +27.7) and (0, -26.7)**, 14 to 17° off straight outward. The two sides need their own number, the pillars are not equally far out (33.15 and 31.95
   yd).
2. **He must not wait there.** A tank at the pillar stops it on the outside, facing the raid. He waits at today's 18 yd stand, taunts at 30 yd, and walks out
   once it is within 8 yd of him: there 9.6 s after its spawn, before the first spray (never before 9.8 s).
3. **Gain: 137 of 221 spray dodges and 630 of 1030 yd a kill gone**, hits on others 6 down to about 2, tank walks per abomination 96 to 30 yd. Cost: 3.5 yd
   more for each melee turn onto it, about 2% of their walking.
4. **Today it is held 13 to 14 yd short of the face and sideways** (60° off outward), since generic `tank face` turns it. And a tank walks 1436 yd a kill,
   **78% of it with no abomination to hold**, running after archmages and suppressers. That is the bigger walking lever for tanks.
5. **Portal waves set the length:** 6 waves 5:36 to 6:01, 7 waves 6:07 to 6:33, 8 or 9 waves 7:00 to 7:55. Dead portal healers and lost Emerald Vigor add
   waves. **A bug costs about 37 s a kill (Estimate): the holy paladin's heals on the parked pet are cancelled at once**, 38 of 8048 finished.
6. **75 deaths in 29 kills:** zombies 28, abomination melee 22, worms 22, spray 2, Nightmares alone 1. The spot surely helps 4, probably 7 more; a tank who
   waits at his stand could save up to 20 of the 22 abomination deaths.

## Basis

- **Window 25H of 2026-12-20, `631_1257` to `631_1286`**: 29 kills, wipe `1269`. Numbers are from the kills unless it says otherwise. The recorded pull
  `631_196` is a cross-check only: held at y 19.3, 55° off outward, 7 abominations, the same picture.
- Offsets are from her spawn (4203.65, 2483.89); "outward" is away from her along y. West +y, east -y. Spread is median [10th to 90th percentile].
- Tanks: paladin 19, druid 19, death knight 10, warrior 10. Healers always druid, paladin, two priests, shaman; one priest stays outside on the raid.
- Floor and sight: `navprobe`, map 631. Replays move the tank and the abomination by the core's chase rules and leave every other bot where it was
  (**Inference**: in a real pull they would move a little less). The judge gives 221 dodges and 183 hits for today; the trace has 219 and 199.
- **Not in a trace:** damage by target and threat. So what tanks' damage is worth, and why an abomination leaves a tank, is not measured.

## Part 1: the abominations

### Today

7.3 a kill (112 west, 99 east in all). 197 of 210 go to the tank of their own half; the holder is named 0.2 s after the spawn and never changes.

| From its spawn | Value |
|---|---|
| Its first victim | ranged 91, melee 72, healer 32, tank 14 |
| His tank's distance to his 18 yd stand then | 15.5 yd [0 to 37]; within 6 yd only 31%, over 20 yd 44% |
| First on a tank | 3.9 s [1.0 to 8.7], 53 yd from her [31 to 75] |
| Lost again to somebody else for 3 s or more | 58 of 211 |
| Tank on his stand / abomination settled | 6.7 s [4.3 to 12.1] / 10.3 s [6.8 to 16.5] |
| Held at | y 19.1 [15.2 to 21.7], 3.2 yd to the side; **14.3 yd short of the west face, 12.7 of the east** |
| Facing | 60° off outward [33 to 119]: outward 24%, sideways 58%, inward 17% of the time |
| Moves after settling | it 4.5 yd (mean 9.7), the tank 9.7 yd (mean 18) |
| Life | 44 s [34 to 56]; 40 of 211 still lived at the kill |

**Why sideways:** the generic `tank face` turns a mob 108° off the group's average bearing, and no rule of ours blocks it. While it runs in, `reach melee` and
`icc valithria tank stand` take turns every 0.2 s and the tank dances: `1265` 2:20 to 2:47, `1278` 3:56 to 4:37, `1262` 1:05 to 1:27; `1257` 0:05 to 0:35 it
stood 84° off for 16 s.

**The tanks' own walks:** moving 53% of the time [45 to 61], 230 yd a minute [186 to 268], 1436 yd a kill each [1189 to 1706].

| Both tanks together | Minutes a kill | Yd a minute | Share of yards | Ordered by |
|---|---|---|---|---|
| **No abomination** | 7.4 | 305 | **78%** | `reach melee` 56%, tank stand 27%, `reach spell` 11% |
| His abomination is coming | 0.7 | 374 | 9% | |
| Holding it over 6 yd away | 0.5 | 421 | 7% | |
| Holding it | 4.05 | 39 | 5% | tank stand 60%, `tank face` 23%, dodge 10% |

Without an abomination he hunts for 140 s a kill archmages, 75 s worms, 61 s suppressers, 44 s skeletons anywhere within 50 yd of her
(`ValithriaTargets.cpp:36,171`). That is also why he is 15 yd from his stand when the next one comes.

**Gut Spray:** first one 9.8 to 13 s after the spawn, then every 10.0 to 13.0 s, never sooner (677 casts, 23.3 a kill).

- 199 hits on others (6.9 a kill): melee 112, ranged 42, healers 27, the other tank 18. 159 of them in the cone, 36 within the 2 yd core. 114 of 677 casts hit
  one.
- **Dodges: 219 a kill, 973 yd** (melee 114, ranged 100, healers 5). 47 a kill pull a melee out of reach of his target, at most 123 melee-seconds.
- **153 of the 219 and 681 of the 973 yd are walked while no spray can come for 1.5 s or more**, since the dodge knows only the cone, not the timer.

**Worms:** 56 a kill, born on the corpse 19 yd from her. First victims melee 611, ranged 609, healers 208, tanks 193; 83% of them bite, the first bite 0.5 s
after birth; 74% get to a tank, after 0.7 s. Life 5.5 s [1.7 to 16]. Damage a kill with Flesh Rot: melee 0.40M, tanks 0.17M, ranged 0.13M, healers 0.05M.

### The spot

What each side calls a column is a wall pillar 8 to 10 yd wide that runs back to the side wall.

| | West | East |
|---|---|---|
| Flat face, for 2.5 yd to each side of the axis | 33.15 yd | 31.95 yd |
| Walkable floor ends | 32.4 | 31.35 |
| **Tank** (moved out 0.3 and 0.5 yd after the replay, which had 32.0 and 30.8) | **(0, +32.3)** | **(0, -31.3)** |
| **Abomination stops at** | **(0, +27.7)** | **(0, -26.7)** |
| Replayed resting place | 1.1 to 1.4 yd aside, 14° off outward | 1.1 to 1.5 yd aside, 17° off |

- **Why 4.6 yd:** combat reaches 2.625 + 1.5, plus 0.5, is where a chasing creature stops; it hits up to 5.46 yd. Under 2.7 yd it backs off. Checked: 92
  archmages stopped at 4.2 to 4.3 yd, their own sum (2.25 + 1.5 + 0.5). It follows only once he is farther off than that.
- **Cone:** 104°, 9.5 yd centre to centre, and anyone within 2 yd. From the resting place it covers the tank, the pillar and empty floor beside it.
- **Floor:** 3x3 grid at 1 yd, both sides: 364.87 to 364.88 at all nine points; the outer row is the edge of the mesh. In
  steps of 0.1 yd afterwards (the user: "with tanks back touching the column"): it ends at 32.38 west and 31.36 east, so 32.3 and 31.3 are the last points on
  it, 0.85 and 0.65 yd from the stone. A character can't walk closer. If a bot fidgets there, 32.0 and 30.8 are the fallback.
- **Sight from the tank's grid:** clear to her, the raid healer (5, 0), the other tank, all portal places, melee behind the abomination and the door stands at
  30 to 35 yd. Hidden only: adds on the door line beyond 40 to 50 yd.
- **Way in:** creature paths from the doors run round the pillar (57 yd), a normal path. A tank waiting at the pillar would meet it on the outer flank.

**How he gets there** (210 abominations replayed, tank speed 7.0; recorded runs 7.1):

1. Without an abomination he waits at 18 yd, as the stand is today.
2. His own comes: taunt at 30 yd, stay. On him 5.2 s after the spawn [4.5 to 8.0].
3. It is within 8 yd and the line from it to the pillar place is within 35° of outward: he walks out through it, it turns and follows. **There at 9.6 s [9.0
   to 12.6]**, 14 yd of walking. If the line is worse he stays at 18 yd until it is.
4. Dead: back to 18 yd.

| Waiting place, yd | 12 | 15 | **18** | 20 | 22 | 24 |
|---|---|---|---|---|---|---|
| Reaches the pillar after | 11.0 s | 10.3 | **9.6** | 9.2 | 8.9 | 8.8 |
| Off outward there | 5° | 9° | **16°** | 21° | 27° | 34° |

5 of the 210 were dead before they got there.

### The replay

| A kill | Today | Pillar | Pillar, and dodge only near the spray's time | Today's place, same timer |
|---|---|---|---|---|
| Spray dodges | 221 | **84** | **23** | 72 |
| Yards of them | 1033 | **403** | **99** | 342 |
| Hits on others, nobody dodging | 6.3 | at most 4.3 | | |
| Tank's yards while his abomination lives | 96 | 30 | | |
| The abomination's yards once taunted | 39 | 28 | | |

- **Hits: about 2 a kill with the dodge (Estimate).** Half of the 4.3 stood beside the pillar because our own dodge of today's abomination had sent them
  there.
- **Melee behind it** stand at y 23.4 (22.2 east). From there the archmages they switch to are 5 yd closer (19 a kill), skeletons 8 closer (10.5), suppressers
  as far as now (3.7). But bots turn onto it 96 times a kill, 30.7 yd away instead of 27.6: **+335 yd a kill for eight melee, about 2%**.
- Suppressers on the walk-in lines (63°, 117°, 243°, 297°) pass 10.9 yd from that melee spot, 8.2 today, so they still hold them there. The spray's cone stays
  18 yd clear of those lines.
- **Raid healer to tank: 31 yd [24 to 33]**, 20.7 now; over 40 yd 2.1% of the time, 0.9 now. Fine.
- **Worms** are born 7 to 8 yd farther out. First victims, tanks aside, then stand 24.3 yd away on average instead of 19.3, 12% within 10 yd instead of 30%.
  About 1 s more before the first bite. The tank stands beside them, so the taunts stay as quick.
- **Pushed off his place:** 3 times a kill today while holding (bursts 2.1, columns 0.5, voids 0.3). At the pillar bursts 0.4, columns 0.03, voids 0.

**What a push should do there:** a Column of Frost: one step along the wall to (5.5, 31.0) or (-5.5, 31.0), east (±5.5, -29.8), both on the mesh; the
abomination turns about 60° and still looks away from the raid. An Acid Burst (9 to 20k): stay, unless under 50%. A Mana Void: the same step, or stay for a
class without mana. Then back. Never inward through it.

### Code places

| Where (`src/Ai/Raid/ICC/Valithria/`) | Change |
|---|---|
| `Jobs/ValithriaCommon.h:68`, `Jobs/ValithriaCommon.cpp:57` | 18 yd stays as the waiting place; new pillar place per side, 32.3 and 31.3 |
| `Jobs/ValithriaTanks.cpp:161-181` | `GetVdTankStand`: hold at the pillar once it is within 8 yd and 35°, else 18 yd |
| `Jobs/ValithriaTanks.cpp:37` | `TANK_STAND_SLACK` 6 yd fits the waiting place only; at the pillar 1 yd |
| `ValithriaDefinition.cpp:88-92` | block `Family::TankFace`, `Reach` and `Charge` for a tank waiting or holding (`FreyaDefinition.cpp:277` does it) |
| `Jobs/ValithriaTargets.cpp:171-181` | a tank without an abomination takes only what comes near his stand, not all within 50 yd of her |
| `Jobs/ValithriaHazards.cpp:86` | dodge spots end 30 yd from her (`VD_FLOOR_RADIUS`), so a tank at the pillar is sent inward; give him the two side steps |
| `Jobs/ValithriaHazards.cpp:136-150` | timer gate for `Sprayed`: spawn time and last spray per abomination in `State/ValithriaState.h` |
| `tools/botobs/bosses/valithria_dreamwalker.py` | `--abominations` measures the tank against 18 yd |

**Rules that become rarer or unneeded:** the spray dodge (62% gone, 90% with the timer), and the generic `tank face` on this boss altogether.

## Part 2: what sets the length

She has to be healed from 50 to 100% (18M of 36M); the kill is 6.5 s after 100%. She hardly gains while the portal healers dream (34 of 277
five-percent marks), so length comes in steps of one portal wave, about 46.5 s:

| Portal waves | Kills | Length | Portal healers dead | Stacks, 3:20 to 4:50 | Suppressers channelling | Push opens (80%) | Guardian Spirit on her |
|---|---|---|---|---|---|---|---|
| 6 | 11 | 5:36 to 6:01 | 3 in 3 kills | 24.8 | 46 s | 4:05 | 9 |
| 7 | 12 | 6:07 to 6:33 | 3 in 3 | 22.8 | 58 s | 4:34 | 10 |
| 8 | 4 | 7:00 to 7:22 | **7 in 4** | 18.8 | 81 s | 4:38 | 3 |
| 9 | 2 | 7:45 and 7:54 | 4 in 2 | 19.6 | 136 s | 4:43 | 0 |

- **Correlation with the length:** mean stacks -0.73, seconds portal healers are dead 0.67, heals cast -0.60, suppression 0.01. A fit: 0.34 s longer per dead
  healer-second, 13.5 s shorter per mean stack (explains 69%).
- **Stacks:** six-wave kills gain 7, 7, 6, 7 a dream in the first four, the slow ones 6, 6, 5, 5. After dream 2 a gap of 2 stacks is there and stays.
- **Suppressers cost little:** with none at all a kill would end 4.6 s sooner [1.7 to 24].
- **Who heals her (Estimate,** from finished casts, stacks and suppression; no heal on her is traced**):** shaman 38%, druid 29%, portal priest 28%, holy
  paladin 5%, the raid's priest nothing.
- **Bloodlust** falls with the push in all 30, 4:00 to 5:20. Half its 40 s goes by while the healers are in the dream (19.9 to 25.6 s outside).
- She is at 97% [90 to 100] when the last dream starts. In 8 of 29 kills staying out to heal instead would have ended it 14 to 27 s sooner (Estimate): `1258`,
  `1260`, `1265`, `1270`, `1272`, `1280`, `1281`, `1286`.

**The paladin bug.** On this boss a holy paladin beacons her and casts Holy Light on a hunter pet parked beside her, for Beacon to copy it. In 30 pulls he
started 8048 and finished **38**; the recorded pull 166 and 6. Cast on her directly he finishes 268 of 286. Cause: `src/Bot/PlayerbotAI.cpp:418` cuts a heal
on a target at full health, and a parked pet always is. Seen at `1257` 1:02, `1259` 2:15 to 2:25. Lost: about 5.7 points of her health a kill, **37 s [17 to
63]** (Estimate): median 6:16 to 5:38. Fix: `MarkHealAhead()` after the cast at `Classes/ValithriaActions.cpp:135-136` (as `RaidPredictiveHealing.cpp:900`
does), or heal her directly. The reader's `--guide` counts casts started, so it reads the pet beacon as working. No walking in it.

## Deaths

75 in the 29 kills, four kills with none.

| Killed by | Deaths | Who | Would the pillar have changed it? |
|---|---|---|---|
| Blistering Zombie | 28 | 20 ranged, 4 melee, 4 portal healers | no; 5 had a spray dodge in the last 8 s, those perhaps |
| **Abomination, melee** | 22 | 11 ranged, 5 melee, 6 portal healers | 7 probably, up to 20 with a waiting tank (below) |
| **Worms** | 22 | 7 melee, 6 ranged, 6 portal healers, a healer, 2 tanks | rarely, 1 s more |
| Gut Spray, mostly | 2 | a ranged, a portal healer | yes |
| Twisted Nightmares alone | 1 | a portal healer in the dream at 39 stacks | no |

- **Abomination melee: it is a fresh one every time**, last blow 4.5 to 19 s after its spawn (median 9), one or two hits, 20 to 63k in all. 16 of the 22 had
  been on a tank and left again: he taunted from afar, still ran, the taunt ended, and it went back to a warlock, mage, hunter or healer (`1258` 3:12, `1272`
  1:15, `1276` 5:46, `1285` 4:55). In the replay it already follows a tank from the 18 yd stand before 20 of the 22 last blows, and is at the pillar before 7
  to 8. **Not proven:** if a taunt from 30 yd holds it until he hits it.
- **Portal healers, 18 deaths, 17 with an add's blow on top of their own Nightmares** (11 to 78k in 10 s at 6 to 39 stacks). They wait at the portal ring, 23
  to 30 yd out, right where a fresh abomination comes in: `1257` 4:54, `1259` 4:03, `1260` 4:07, `1273` 3:11, `1286` 5:41 and 7:13. The six kills with 8 or 9
  waves lost 11 of them. Guarding them from a loose abomination is worth more to the length than anything at the pillar.
- **Spray deaths:** `1270` 3:24, `1274` 4:13; in part `1283` 3:12 and `1261` 2:28 (18k each, last blow).
- **Worms:** the bitten had 2 to 5 worms on them born 5 to 18 s before. Melee stood 3 to 14 yd from the corpse, ranged up to 30.
- **Tanks die only of old worms:** Flesh Rot stacks without end while one bites, and kill order puts worms last. `1286` 6:31: three worms on the druid for 46
  s, 69 stacks, 96k of rot in 8 s. `1286` 7:48: 45 stacks. 82 of 1621 worms lived over 20 s, in 19 of 29 kills.

**`1286`, 13 deaths** (one tank row is doubled). First wrong: 0:49 and 0:54 a zombie at the west walk-in, (-18, 42), kills two melee shamans who had no
target, one of them still on a `reach melee` walk. The costly ones are the portal healers: druid 3:51, priest 5:41, shaman 7:13, paladin 7:35, so three
healers from 5:41 on and 95% for the last minute. Then both tanks die of old worms, 6:31 and 7:48, and the kill comes 6 s after the second.

**Wipe `1269`.** First wrong: 3:14 a portal priest dies to an abomination no tank had for its first 12 s (the pattern above). She is at 95% at 7:00 when an
abomination dies at (1, -15): of its eight worms some live 72 s, since archmages, suppressers and zombies come first. They kill four by 7:28 and both tanks at
7:48 (21 and 29 stacks); then two abominations are loose and it is over. A finished paladin heal (about 6 points of her health) would have won it before 7:11
(**Inference**).

## Proposals, best first

| # | What | Gain | Walking |
|---|---|---|---|
| 1 | Finish the paladin's heal on the pet | about 37 s a kill | none |
| 2 | A tank with no abomination stays at his stand | there for the next one; up to 20 of the 75 deaths | each tank up to -1000 yd a kill (Estimate) |
| 3 | Pillar place per side, `tank face` blocked | 137 dodges and 4 spray hits a kill, 4 to 11 of the 75 deaths | dodges -630 yd, melee +335, each tank -240 |
| 4 | Spray dodge only from 8.5 s after spawn or last spray | 61 more dodges | -304 yd on top of 3; -690 without 3 |
| 5 | Worms that bite a tank for over 10 s go up in the kill order | the tank deaths of `1286`, the turn of `1269` | almost none, they are within 20 yd |
| 6 | Portal healers skip a portal that opens at 97% or more | 14 to 27 s in 8 of 29 kills | saves the walk to it |

Numbers 3 and 4 belong together. Number 2 costs the tanks' damage on archmages and suppressers, which no trace shows.

## To correct

- **Plan, "The room":** floor "up to 36 yd" is wrong. The mesh ends at 32.4 west and 31.35 east; beyond it `navprobe` only finds the nearest polygon.
- **Boss doc, spray dodge:** "the generic stand-behind parks melee 1.2-1.5 yd from an abomination's centre" no longer holds. Melee hit it from 4.9 yd [3.4 to
  5.3], 0.7% closer than 2.
- **Boss doc, pet and beacon:** the copy off the pet hardly ever happens (see the paladin bug).

## Checked afterwards

- **Portal healers' time outside the dream** (176 to 189 s each a kill): druid 70% on her, priest 73%, shaman 68%, paladin 23% plus 47% on the pet (the
  cancelled heals). Walking 7 to 13%, standing without a cast 3 to 8%. So the pet is the only big waste.
- **A free tank for zombies:** in the whole life of 361 zombies the tank of their half held no abomination in 49%, only the other half's tank was free in
  another 41%, both were busy in 10%. A zombie lives 16.8 s and hits a tank for 18k (at most 23k) every 2.4 s, a ranged for 42k (at most 97k). An abomination
  hits a tank for 12 to 14k.

## Not settled

- If a taunted abomination stays on a tank who waits for it. A test pull shows it; a trace has no threat.
- What the tanks' damage on archmages, suppressers and skeletons is worth.
- The walks of damage dealers in general, in `walks.md`.

## The pulls

| Pull | Length | Waves | Deaths (healers) | Stacks | Push | Suppr. s | | Pull | Length | Waves | Deaths (healers) | Stacks | Push | Suppr. s |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| `1279` | 5:36 | 6 | 1 (0) | 24 | 4:04 | 31 | | `1258` | 6:16 | 7 | 2 (0) | 24 | 4:33 | 52 |
| `1275` | 5:36 | 6 | 0 (0) | 26 | 4:01 | 39 | | `1260` | 6:19 | 7 | 3 (1) | 24 | 4:01 | 57 |
| `1257` | 5:37 | 6 | 5 (1) | 28 | 3:55 | 120 | | `1264` | 6:20 | 7 | 0 (0) | 23 | 4:32 | 56 |
| `1277` | 5:41 | 6 | 0 (0) | 28 | 4:03 | 36 | | `1281` | 6:20 | 7 | 2 (0) | 23 | 4:36 | 68 |
| `1263` | 5:41 | 6 | 0 (0) | 25 | 4:28 | 39 | | `1276` | 6:22 | 7 | 3 (1) | 23 | 4:36 | 31 |
| `1274` | 5:41 | 6 | 4 (0) | 26 | 3:58 | 19 | | `1259` | 6:25 | 7 | 2 (1) | 20 | 4:38 | 31 |
| `1273` | 5:47 | 6 | 1 (1) | 21 | 4:05 | 41 | | `1283` | 6:31 | 7 | 2 (0) | 22 | 4:46 | 56 |
| `1271` | 5:52 | 6 | 2 (0) | 24 | 4:29 | 41 | | `1261` | 6:33 | 7 | 5 (0) | 20 | 4:37 | 85 |
| `1262` | 5:54 | 6 | 4 (0) | 23 | 4:34 | 58 | | `1268` | 7:00 | 8 | 5 (2) | 19 | 4:37 | 59 |
| `1282` | 5:57 | 6 | 2 (0) | 25 | 4:09 | 43 | | `1270` | 7:08 | 8 | 2 (2) | 16 | 4:38 | 69 |
| `1284` | 6:01 | 6 | 2 (1) | 23 | 4:32 | 43 | | `1285` | 7:11 | 8 | 4 (2) | 22 | 4:38 | 92 |
| `1280` | 6:07 | 7 | 1 (0) | 25 | 4:26 | 88 | | `1278` | 7:22 | 8 | 2 (2) | 19 | 5:20 | 103 |
| `1265` | 6:08 | 7 | 1 (0) | 23 | 4:27 | 46 | | `1272` | 7:45 | 9 | 3 (1) | 20 | 4:49 | 111 |
| `1266` | 6:15 | 7 | 2 (0) | 23 | 4:35 | 76 | | `1286` | 7:54 | 9 | 13 (4) | 19 | 4:37 | 162 |
| `1267` | 6:16 | 7 | 2 (0) | 24 | 4:34 | 49 | | `1269` | wipe 8:23 | | 31 (6) | 23 | 4:38 | 390 |

Stacks: portal healers' mean from 3:20 to 4:50. Suppr. s: seconds a suppresser channelled on her, all added up. Scripts: `scratchpad/vd-tanks/`.

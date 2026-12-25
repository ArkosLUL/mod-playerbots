# Our bots: phase 1, the push and the first 30 s of phase 2

Measured over the 30 pulls of window 199 (25H, `631_1166` to `631_1196` without 1178; ids below are the last four digits). Damage comes from the combat logs of
the same pulls, matched to the traces within 1 ms. Check: damage on her up to the break is 18.25M at the median, her mana pool is 18.19M. Deaths, holds and
walks come from the traces. "Raid second" = 200k damage, what the raid deals in phase 1 with no add up.

**TLDR**
1. **Phase 1 is as long as wave 4 lives, not as long as her mana lasts.** Her mana is at 5% at a median 2:36, wave 4 spawns at 2:23 and dies at about 3:00, the
   break comes at 3:04. More damage on her alone wins nothing: it only moves the 5% moment closer to that wave's spawn.
2. **The push hold is right, its end is wrong.** 7 of 30 pulls broke with a fresh wave of 7 up (0-10 s old). Those took 61 s longer to bring her to 50% health,
   had 2.6 deaths in the first 30 s against 0.8, and hold 2 of the 3 wipes. 4 of the 7 came after a hold that ended 0.3 to 3.5 s too late to beat the wave.
3. **The change of phase costs about 13 raid seconds, not 45 s.** The adds held up there have to die anyway.
4. **After the break she is on a non-tank for 3.3 s (median), and that is the largest cause of death here:** 28 of 62, mainly warlocks and mages at 90% health
   or more. The hits that draw her were mostly in flight already; half of the hunters' Misdirections at the break are wasted, because the open hold stops their
   shots too.
5. **40% of the phase 1 yards are not needed** (2,850 of 7,090 a pull, run-in left out): Shadow Cleave stands with no cleave due 768 yd, the walk back to the
   platform spot 714, melee running to adds that die, switch or come by themselves 610.
6. **Melee lose the first 7 s of every wave** running at adds that are on their way to the stands beside her: 5.7k/s a bot there against 12.1k/s on her.

## 1. The barrier

The raid deals about 32.4M in phase 1: 18.25M on her, 14.2M [10.6-18.0] on adds. On her: ranged 84.6%, melee 12.7%, tanks 2.5%. On adds: melee 58.3%, ranged
32.6%, tanks 8.8%. Decision 29 keeps ranged on her on heroic; `ldw.target` shows her for 84-94% of a ranged bot's free phase, melee for 9-17%.

| Part of the pull | s | On her, k/s (melee, ranged, tanks) | On adds, k/s |
|---|---|---|---|
| 5-50 s | 45 | 88 (6, 81, 2) | 74 (53, 14, 6) |
| 50-95 s | 45 | 112 (15, 94, 3) | 81 (47, 26, 8) |
| 95-140 s | 45 | 124 (15, 105, 3) | 79 (45, 26, 7) |
| 140 s to the push hold | 21 | 139 (26, 109, 4) | 64 (35, 23, 6) |
| push hold | 21.5 | **25** (dots) | 104 (43, 53, 7) |
| hold's end to the break | 3 | 93 | 13 |
| break to +15 s | 15 | 103 (36, 60, 7) | 43 |
| +15 to +30 s | 15 | 174 (69, 96, 9) | 23 |

- **Waves** are first seen at 0:06, 0:52, 1:37, 2:23, 3:08, 3:54 (45.5 s apart). A wave of 7 has 3.43M health, 17 raid seconds. Phase 2 cancels the waves still
  due; the next wave then comes 45 s after the break, with 3 adds.
- **Waves before the break:** 4 in 22 pulls, 5 in seven, 6 in one. Break at a median 3:04 [2:29-3:57]. Her mana at the spawns of waves 2, 3, 4: 77, 48, 21%.
- **Add life in s, 25 / 50 / 75%:** fanatic 21 / 28 / 34 (longest 48), deformed 24 / 29 / 36, reanimated 35 / 39 / 44; adherent 26 / 32 / 37 (68), empowered 30
  / 34 / 39, reanimated 39 / 45 / 56. The same in every wave. Entrance adds live 6 s longer than door adds.
- **The last add of a wave dies 42-44 s after its spawn:** the raid is exactly at its limit. Still alive at the next spawn: 0.4 to 0.8 adds at the mean, none in
  two thirds of the waves.
- **Every break before 3:08:** 8 pulls missed it. They have her at 50% health at a mean 6:18, the 22 others at 5:07. So at most 71 s for each of those pulls, 19
  s over all 30: four of the 8 only reached 5% mana at 3:06 or later (1175, 1176, 1185, 1196), so they were slower pulls anyway.
- **Every break before 2:23** would need 3.8M more on her by then, 15% more raid damage from the pull on (**Estimate**). Not in reach.

**Damage per bot, standing still:** melee on an add in reach 14.4k/s, on her 13.6k/s, walking 6.0k/s; ranged on her 15.3k/s. Free-phase averages: melee 8.9k/s,
ranged 13.5k/s. Melee walk out of reach 26% of the time and have no target 13% (99 gaps of 0.2-0.5 s a pull, one after each kill).

## 2. The push hold and the open hold

Rules: `ldw.push` from 5% mana while an add is up, 45 s at most, once a pull; `ldw.open` until she has been on a tank for 3 s, 5 s at most off one.

| Pull | 5% mana | Hold | Mana % at its end | Break | Adds (wave's age) | First on a tank, s | On a non-tank, s of 15 | Raid damage on her back to 80%, s | Bloodlust, s | Deaths, 30 s |
|---|---|---|---|---|---|---|---|---|---|---|
| 1166 | 2:30.1 | 2:30.1, 26 s | 1.8 | 3:00.2 | 0 | 4.3 | 4.1 | 8 | 7 | 2 |
| 1167 | 2:41.0 | 2:41.1, 18 s | 2.3 | 3:02.2 | 0 | 0.0 | 0.5 | 5 | 4 | 0 |
| 1168 | 2:26.0 | 2:26.0, 29 s | 1.6 | 3:00.2 | 0 | 3.2 | 2.9 | 6 | 6 | 0 |
| 1169 | 2:37.0 | 2:37.2, 17 s | 0.5 | 2:56.0 | 0 | 2.5 | 2.2 | 5 | 6 | 1 |
| 1170 | 2:22.0 | 2:23.4, 6 s | 0.0 | 2:29.0 | 7 (6 s) | 3.7 | 5.5 | 30 | 40 | 3 |
| 1171 | 3:03.0 | none | - | 3:08.0 | 0 | 1.2 | 1.3 | 7 | 5 | 1 |
| 1172 (wipe) | 2:43.0 | 2:43.1, 19 s | 2.6 | 3:06.0 | 0 | 3.0 | 3.0 | 6 | 6 | 4 |
| 1173 | 2:40.1 | 2:40.1, 22 s | 2.3 | 3:06.1 | 0 | 2.7 | 2.7 | 6 | 6 | 0 |
| 1174 | 2:30.0 | 2:30.1, 16 s | 0.0 | 2:46.3 | 5 (24 s) | 0.6 | 4.7 | 22 | 15 | 1 |
| 1175 | 3:08.0 | 3:08.2, 36 s | 2.3 | 3:49.1 | 0 | 0.1 | 1.6 | 7 | 5 | 1 |
| 1176 (wipe) | 3:07.9 | 3:08.8, 9 s | 0.0 | 3:18.1 | 7 (10 s) | 0.4 | 8.4 | 34 | 39 | 4 |
| 1177 | 2:33.0 | 2:33.1, 26 s | 3.0 | 3:04.1 | 0 | 6.7 | 6.8 | 16 | 10 | 1 |
| 1179 | 2:23.9 | 2:24.0, 14 s | 0.0 | 2:37.4 | 7 (14 s) | 0.1 | 0.2 | 24 | 21 | 0 |
| 1180 | 2:34.9 | 2:35.1, 26 s | 1.0 | 3:04.7 | 0 | 0.3 | 1.6 | 4 | 4 | 0 |
| 1181 | 2:29.0 | 2:29.1, 33 s | 0.3 | 3:03.1 | 0 | 0.8 | 0.9 | 3 | 4 | 0 |
| 1182 | 2:39.0 | 2:40.0, 17 s | 1.4 | 3:00.0 | 0 | 4.2 | 4.3 | 10 | 7 | 0 |
| 1183 | 2:26.0 | 2:26.1, 25 s | 0.0 | 2:51.2 | 6 (28 s) | 0.0 | 6.5 | 14 | 15 | 0 |
| 1184 | 2:54.0 | 2:54.1, 12 s | 2.3 | 3:09.9 | 7 (0 s) | 0.3 | 2.0 | 0 | 25 | 1 |
| 1185 (wipe) | 3:06.0 | 3:06.1, 1 s | 4.1 | 3:12.7 | 7 (4 s) | 0.8 | 4.1 | 32 | 37 | 4 |
| 1186 | 2:23.0 | 2:23.2, 9 s | 0.0 | 2:32.2 | 7 (9 s) | 6.8 | 6.5 | 30 | 42 | 2 |
| 1187 | 3:05.0 | none | - | 3:09.1 | 0 | 2.6 | 6.1 | 16 | 11 | 1 |
| 1188 | 2:43.0 | 2:43.2, 45 s | 1.1 | 3:34.0 | 4 (25 s) | 7.5 | 7.6 | 18 | 18 | 2 |
| 1189 | 2:28.0 | 2:28.1, 29 s | 1.8 | 3:01.0 | 0 | 2.0 | 2.0 | 5 | 5 | 0 |
| 1190 | 2:35.0 | 2:35.2, 11 s | 0.0 | 2:46.1 | 6 (25 s) | 0.8 | 8.8 | 22 | 23 | 2 |
| 1191 | 2:30.0 | 2:30.1, 28 s | 0.9 | 3:01.0 | 0 | 0.2 | 13.2 | 26 | 24 | 2 |
| 1192 | 2:39.0 | 2:39.2, 45 s | 1.9 | 3:35.3 | 6 (26 s) | 13.0 | 13.0 | 22 | 17 | 0 |
| 1193 | 2:32.0 | 2:32.1, 34 s | 1.5 | 3:09.0 | 7 (1 s) | 1.9 | 2.0 | 34 | 5 | 3 |
| 1194 | 2:26.9 | 2:26.9, 34 s | 0.3 | 3:03.1 | 0 | 3.4 | 3.5 | 8 | 7 | 1 |
| 1195 | 2:44.9 | 2:45.1, 16 s | 3.4 | 3:07.1 | 0 | 1.1 | 1.3 | 6 | 4 | 0 |
| 1196 | 3:09.0 | 3:09.2, 41 s | 2.2 | 3:56.6 | 7 (3 s) | 0.9 | 0.9 | 34 | 39 | 1 |

- **Clean break, no adds: 17 pulls. A wave 14-28 s old: 6. A wave of 0-10 s: 7** (1170, 1176, 1184, 1185, 1186, 1193, 1196).

| Mean | Clean (17) | 14-28 s old (6) | Fresh (7) |
|---|---|---|---|
| Break until she has 80% health | 36 s | 52 s | 83 s |
| Break until 50% | 124 s | 137 s | **186 s** |
| Deaths in 30 s | 0.82 | 0.83 | **2.57** |
| Wipes | 1 | 0 | 2 |

- Each 1M of add health left at the break costs 13.6 s (standard error 1.3) until 80% and 17.3 s (2.4) until 50%. Killing 1M in the hold costs 9.6 s. **So
  holding pays, second for second, as long as adds live and no new wave comes.** Its last part, under 0.4M add health, is worth nothing either way.
- **Why adds were up in 13 breaks:** 7 leaked through the hold (1170, 1174, 1176, 1179, 1183, 1186, 1190), 4 met a wave spawning in the drain after it (1184 by
  0.3 s, 1193 by 0.6, 1196 by 2.8, 1185 by 3.5), 2 ran into the 45 s cap (1188, 1192).
- **The leak is dots and can be foreseen:** 87k/s in the first 2 s, 40 at 2-4 s, 24 at 8 s, 6 after 20 s; after 3 s three quarters of it or more is dots:
  Ignite, Corruption, Immolate, Shadow Word: Pain. It grows with the damage on her in the 3 s before the hold: 199-312k/s before 6 of the 7 leaked holds,
  85-187k/s before 19 of the 21 others. Those 6 began within 8 s of a wave's spawn, with 11-20 damage dealers on her: 5% is too little for that.
- **What held damage dealers do:** all go to the adds, most to one: for 45% of the hold only one add has 3 or more bots on it. Ranged deal 7.6k/s instead of
  13.5 (add in reach 50% of the time at 9.6k/s, no target 22%), melee 6.5k/s (28% walking, no target 20%). The raid deals 147k/s with 7 adds up, 119 with 5, 106
  with 3, 88 with 1.
- **Cost of the change of phase:** hold 1.5M, its end 0.3M, first 15 s of phase 2 0.8M; 2.6M together, 13 raid seconds.
- **Where:** her tanks bring her within 9 yd of the middle after a median 9 s [4-25]. She is on a tank 83% of the first 30 s.
- **Open hold:** a median 5 s, up to three separate holds. Over those seconds she is on a non-tank 3.3 s of the first 15 [1.7-6.4]. It buys lives in that time;
  its last 3 s ("settle") cost about 0.3M.
- **Bloodlust** comes in all 30 pulls. Clean break: at +5.8 s, 222k/s of its 40 s on her, 3k/s on adds. With adds: at +22.8 s, 112k/s on her, 32k/s on adds.

## 3. Replays

**Assumptions.** Each pull keeps its real mana and add health up to the moment a rule changes something. From there 0.5 s steps: raid damage on adds and on her
by number of adds up and age of the wave, as measured above, scaled to the pull; leak by the damage before the hold; 40, 69, 109, 121k/s in the first four half
seconds after the hold. 10 to 30 runs a pull with 8% scatter. A rule's worth is the time until she has 50% health: the break plus the cost of the adds left. Two
cost models give the two numbers: A, the straight line above; B, 7.4 s per 1M for a wave older than 13 s and 18.3 s for a fresh one, as the three groups show.
Deaths by the group means. What it can't show: whether pulls that broke into a fresh wave were worse for other reasons too; 7 pulls carry that cost.

**Check.** Today's rule replayed: break at a median 183.8 s (real 183.6), fresh waves 8 (7), clean 19 (17), 27 of 30 breaks within 6.5 s, half within about 1.7
s. It misses the two pulls that ran into the 45 s cap: their adds lived longer than the averages say.

| Rule | Break, median | Hold, s | Fresh / older / clean | Against today, s (A / B) | Deaths |
|---|---|---|---|---|---|
| today | 184.8 | 21.5 | 7.2 / 3.8 / 19.0 | | |
| (a) no hold | 165 | 0 | 14.9 / 13.4 / 1.7 | +3 / -2 | +0.44 |
| (b) hold only while the wave is under 13 s old or due in 3 s | 165 | 6 | 3.1 / 26.8 / 0 | +2 / -12 | -0.24 |
| hold from 8% in every case | 187 | 25 | 11 / 1.3 / 17.7 | +8 / +10 | +0.22 |
| **D: today, but let go in time to break 1 s before the next wave** | 184.8 | 20.3 | 4.1 / 3.8 / 22.1 | **-8 / -8** | -0.18 |
| D, and from 7% when a wave under 13 s old is up | 186 | 22.6 | 3.1 / 2.3 / 24.6 | -9 / -8 | -0.24 |
| D, 7%, and hold for a wave due within 6 s | 186 | 27.8 | 1.0 / 0.6 / 28.4 | -10 / -8 | -0.36 |
| D, 7%, and let go once the wave is 25 s old | 175 | 13.5 | 3.1 / 24.4 / 2.5 | -8 / -12 | -0.24 |
| today, adds dying 15% / 30% faster in the hold | 181 / 179 | 18 / 17 | 5.4 / 4.7 fresh | -8 / -11 | -0.12 |
| melee on her until adds come, today's hold | 183 | 24 | 9.7 / 7.0 / 13.3 | -3 / -3 | +0.15 |
| D and melee on her until adds come | 183 | 20.5 | 5.9 / 7.0 / 17.1 | **-15 / -14** | -0.08 |
| D, 7% and melee on her | 184 | 22.8 | 5.1 / 3.1 / 21.8 | -17 / -15 | -0.12 |
| D, melee on her, adds dying 15% faster in the hold | 178 | 17.9 | 5.9 / 4.1 / 20.0 | **-18 / -18** | -0.08 |
| (c) half the melee on her with 1-2 adds left | 184 | 22 | 7.9 / 3.0 / 19.1 | -2 / 0 | 0 |
| (e) Bloodlust at 5% mana | 179 | 17 | 4.4 / 3.0 / 22.6 | -12 / -11, less about 10 lost later (**Estimate**) | -0.16 |
| (e) Bloodlust at the pull | 183 | 21 | 6.4 / 2.9 / 20.7 | -9 / -9, less about 14 lost later (**Estimate**) | -0.05 |

- **Melee on her until adds come** is put in as 1.65M more on her and 0.27M more add health at the 5% moment (three waves of 0.55M and 0.09M). With 1.1M or with
  0.4M the gain is 1 s less.
- **(a), (b).** Going without the hold trades 20 s of waiting for adds that cost as much later. (b) rests on 6 pulls and is only good in cost model B. Decision
  history agrees with caution: the 25 s cap of `72e8bfe59` broke with 4-10 adds up and her melee killed 34 within 30 s. There was no open hold then.
- **(d) Area damage on her too:** the area hits that could also take her and don't are worth 0.05M a pull at today's stands, 0.11M with the stands 4 yd nearer:
  half a percent of her mana. Only 20% of melee damage on adds is area damage, held adds stand a median 13.7 yd from her, and melee stand on their far side.
  What reaches her is what already does (0.84M a pull). **Drop it.**
- **(e) Bloodlust** in phase 2 gives 1.9M on her after a clean break. At the pull it gives 0.9M on her and 0.8M on adds, in the push 0.5M on her after the break
  is left. No gain: **keep it.**

## 4. Walks

| Yards a pull, phase 1 | melee | ranged | healers | tanks | all |
|---|---|---|---|---|---|
| All | 4,339 | 2,349 | 1,373 | 1,298 | 9,360 |
| Run-in from the stairs, first 12 s: the test's start, not the strategy | 770 | 933 | 297 | 267 | 2,267 |
| The rest | 3,569 | 1,417 | 1,076 | 1,031 | 7,093 |
| of it not needed | 1,458 (40%) | 552 (38%) | 539 (50%) | 298 (28%) | 2,847 (40%) |

| Order | Yards a pull | Not needed | Why not, and the rule behind it |
|---|---|---|---|
| melee `reach melee` | 2,018 | 610 | target switched 278 or died 222 before they arrived, or came to them 85; the pick ignores distance (`DpsPick`: tier, current target, lowest health) |
| cleave stand (melee 760, ranged 128, healers 108) | 996 | 768 | no Shadow Cleave came there in the next 8 s; the rule looks at the cone, not at when a cleave can come |
| `platform` (ranged 535, healers 495) | 1,030 | 714 | target, or every tank, already in reach and sight; the rule sends a bot back from 2.5 yd off its spot |
| `dodge` | 1,032 | 349 | nothing hit there in 8 s |
| `door` (tanks) | 433 | 55 | the rest brings adds along |
| tanks `reach melee`, leaps | 411 | 187 | switched target |
| healer stand | 203 | 9 | |

- Without the run-in, `platform` is 38% of the ranged yards and 46% of the healers'.
- **A fanatic's first cleave comes 14.5-15.7 s after its spawn (earliest 13.9), the next ones 9.5 s apart or more.** 332 of the melee's 760 cleave yards fall in
  the first wave or the first 8 s of a later one.
- **717 of the melee's `reach melee` yards fall in the first 8 s of waves 2 to 4,** running at adds still on their way.
- **Death and Decay:** 5.4 pools a pull, 42% on the platform. There it catches 11-12 bots at once, because the ring is 3.5 yd wide. On a grid of 4.6 by 5.4 yd
  over the same platform a pool would catch 5.9, and stepping out would take 28 yd, not 66 (replay over the 68 pools there; floor from walked positions,
  `navprobe` still to do).
- First 30 s of phase 2: melee 671 yd, ranged 421, healers 310, tanks 241 a pull. 30 s after the break ranged and healers stand a median 24 yd from where they
  were, 31 yd from her. Phase 2 dodges are not judged here: the judge does not know the shades.

## 5. Deaths: 62, of them 25 before the break, 25 in the first 10 s, 12 until +30 s

| Cause | Deaths | What happened | What would have avoided it |
|---|---|---|---|
| Her melee | 28 in 17 pulls: 2 at the break, 22 in 10 s, 4 later | 23 ranged, 4 healers, 1 melee, at 90-100% health, one swing of 36-67k, 3-11 yd from her on the platform | a tank with threat in the first second, see below |
| Fanatics on melee, phase 1 | 12 | cleave and melee swings; 8 of the 12 more than 15 yd from any stand, where the melee had run to meet the adds | melee waiting at the stands |
| Other adds | 5 | 4 on ranged and healers after breaks into a wave (1185, 1193 twice, 1196); 1 melee by an adherent (1185, 2:51) | rule D for the 4 |
| Dominated player | 13 | Chain Lightning of a dominated shaman into the platform ring (1182, 1185, 1189, 1195 three at once); paladins' Holy Shock and Consecration in phase 2 (1166, 1171, 1172 four, 1184) | faster control; the grid does not help, neighbours stay within 10 yd |
| Dominated, killed by the raid | 4 | all at the first Mind, 0:30: area spells already on the ground or on their way (1175, 1181, 1182, 1194) | stop area damage earlier before 0:30 only (decision 290) |

- **The first second after the break.** Threat is wiped, the open hold stops new casts. Still, ranged land 89k of direct hits in flight and 56k of dots in the
  first 3 s, all tanks together 16k. Of 88 non-tanks she turned to in 5 s, 51 had mostly direct hits, 29 mostly dots.
- **Hunters cast Misdirection onto a tank in nearly every break** (34 casts at -1.5 to +2.5 s), but 16 of the 34 then land under 5k in 6 s: the open hold blocks
  every shot at her (`IccLadyDeathwhisperBrakeMultiplier`) and 26 of 34 hunters have no target 2 s later.
- **Who holds the adds in phase 1:** a door fanatic is on a tank after 4.5 s (90%: 8.9), an entrance one after 8.6 (14.4); adherents after 6.2 (18.5) and 10.5.
  Over their life fanatics are off a tank 27-36% of the time, adherents 39-44%, mostly on melee (134 s a pull) and healers (116 s).
- **Where they die:** a median 4 yd from the nearest stand; 16% of door fanatics and 18% of door adherents more than 15 yd off.

## 6. Dominate Mind

- 3 players at 0:30, then every 43 s: 4.9 casts a pull up to +30 s. The due window (`ldw.dmdue`) lasts 2.1 / 3.8 / 4.8 s and opens 1.4-4.4 s before the cast.
- Area damage falls from 60k/s to 15k/s for 13 s. **The hold costs 0.73M a pull in phase 1, 3.5 raid seconds** (held bots against their own mean at the same
  wave age; free bots in the same windows lose nothing). The three victims' own lost damage is about 1.1M.
- For 45% of the held time (melee and ranged) the target is more than 10 yd from every victim: held only because the bot itself, or the wider 15 yd, is close. A
  hold by the spell's own spot and radius would free about 0.3M a pull, 1.5 raid seconds, at a risk to the 4 deaths above. **Not worth it.**

## 7. Proposals, best first

Seconds are until she has 50% health, per pull, over all 30. Limits are for one window of 30 pulls at 25H. Together 1, 3 and 6 win about 18 s in the replay.

| # | Today | Change | Why, and how sure | Walking | Touches | Back out when |
|---|---|---|---|---|---|---|
| 1 | The push hold ends when the last add dies or after 45 s | It also ends when the time to the next wave is what her mana still needs (about 3 s at 1.5%, 4 s at 2.3%) plus 1 s | 8 s and 0.2 deaths. **Sure** for 1184, 1193, 1196, which missed by 0.3-2.8 s; both cost models agree | none | decision 291; row "The push waits for the wave". The wave lead backed out on `7f46b4b07` waited for a wave to come (median break 3:46); this one goes before it and never waits longer than today | more than 5 breaks with a wave under 10 s old (now 7), or median break past 3:10 |
| 2 | The open hold stops hunters under Misdirection | A hunter whose Misdirection, or rogue whose Tricks, runs on her pickup tank may hit her at once | aimed at the 28 deaths to her melee. **Estimate**: a third of them, 0.3 a pull | none | row "Bot damage dealers hold fire on her while she is on no tank": the hold stays for all others | non-tank deaths to her melee in the first 10 s not under 18 (now 22) |
| 3 | Melee run at a new wave from its spawn | While the barrier holds, melee with no add within about 12 yd of the front stands hit her until one is | with 1 in place 6 to 7 s more, without 1 only 3; fewer melee caught away from the stands (8 deaths). **Fairly sure** of the damage (12.1 against 5.7k/s), less of the adds: they lose 0.27M a wave. More pulls then reach 5% just as wave 4 spawns, so fresh breaks go from 4 back to 6 | up to 700 yd a pull less for melee | decision 42 and row "While the barrier holds, melee take fanatics before adherents": the order stays, only the start moves. Entrance and spot duties stay | adds alive at the next spawn over 1.2 at the mean (now 0.6), or a tank death to fanatics in more than 2 pulls |
| 4 | A platform bot walks back from 2.5 yd off its spot | It goes back only when its target, or for healers a tank, is out of reach or sight, or hunters are too near her | 714 yd a pull not needed. **Sure** of the yards | 700 yd less | decision 212, row "Platform spots held". The 8 yd band of `f094c7a60` failed because generic movers ran free; they stay blocked | ranged damage on her in phase 1 more than 3% down, or more healer walks than now |
| 5 | A non-tank leaves a fanatic's cone whenever it is in it | Only when that fanatic's cleave can come within 2 s: from 12 s after its spawn, 7.5 s after its last | 768 of 996 yd a pull had no cleave; about 0.4M melee damage, 2 s. **Fairly sure**; first check that the bots can see the last cleave | up to 750 yd less | row "Non-tank bots step out of every fanatic's Shadow Cleave cone" | cleave hits on non-tanks over 13 a pull (now 9.5) |
| 6 | In the hold melee and casters all take fanatics first | In the hold melee take adherents first, casters keep fanatics | 45% of the hold has one crowded target. 15% faster adds are worth 2.5 s with 1 in place. **Estimate**: bots in smaller groups deal 5-20% more, but nobody has tried it | none | decision 42: it was made while ranged were on her; in the hold they are not | hold longer than 24 s at the median |
| 7 | Platform ring of 3.5 yd | A grid of about 4.6 by 5.4 yd over the platform, hunters in the back row | half as many bots in each pool there, about 170 yd a pull. **Fairly sure** | less | row "Platform spots held", decision 212 | more healer stands or ranged out of sight of her than now |
| 8 | The hold starts at 5% | From 7% when a wave under 13 s old is up | alone 1 s and 1 fresh break less in 30, with 3 in place 2 s. **Weak**: only the leaked holds gain | none | decision 291 | median break past 3:10 |

**Not proposed:** no hold, melee and ranged swapping roles, Bloodlust earlier, stands nearer to her for area damage, a looser area hold at Dominate Mind
(sections 3 and 6). Letting go once the wave is 25 s old could win 4 s more, but only in one cost model and from 6 pulls: test it after 1 and 2, if at all.

## 8. What only videos of real raids can answer

- Do they wait for wave 4 to die, or push with it half dead? With what mana, and who stops hitting her?
- Who leaves her for a wave in phase 1, and do melee meet the adds or wait beside her?
- Where do ranged and healers stand at the push: on her platform, or already out in the room, so that she runs past the tanks first?
- Does anybody hit her in the first seconds of phase 2, and with what does the tank pick her up?
- Are the stacked adds killed with area damage? Ours get only 20% of their melee damage from it.

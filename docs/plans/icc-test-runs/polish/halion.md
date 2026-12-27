# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Newest pulls read: `b57adc3b1`, round 11, 60 at 25H and 30 at 25N (window 255, no countdown): **worse than round 10**, 3 kills of 60 (11). Result
at the end of this file.

**Fight model.** Phase one outside to 75%, phase two in the twilight realm to 50%, then both realms at once; berserk
after 8 min. Outside a meteor every 40 s with four arms of flame, on 25H with an Inferno and up to 12 Embers. Combustion
outside and Consumption inside mark a player who carries the blast out of the raid. Inside, one beam on normal and two
on heroic turn through the middle every 29 s from 21-23 s after 75%, whoever is inside; 42-48k every 0.3 s on heroic.
**A normal raid dies in the dragon's mouth**, once he turns away from his tank. **A heroic raid dies in phase three: a tank falls
and his dragon takes the raid. Before that it dies at one stroke, his Cleave through a clump standing before his mouth.**
Every heroic swing, Cleave and breath is 22-39k, and two or three come within 2-4 s. **The third wave is marked at
1:45**; how he stands to 75% then decides the way in: the tank goes by 12 s after 75% or after the first volley, 30 s.

**Status per composition**

| | Newest build pulled | Valid pulls | Result |
|---|---|---|---|
| 25N A, B, C | `b57adc3b1` | 10, 10, 10 | 10, 10 and 9 kills, 4:34 |
| 25H A, B, C | `b57adc3b1` | 20, 20, 20 | 2, 1 and 0 kills, median 7:44 |
| 10N, 10H | none | 0 | never pulled |

**The race at 25H.** A raid that loses nobody would kill him at 7:46 (A), 8:02 (B) or 8:03 (C); 22 of 42 such raids make 8:00. 75% at
1:58 and 1:59, 50% at 3:56 and 3:57 (windows 250, 251).

**Open failures, ranked by cost (25H, 60 pulls of round 10)**

1. A tank dies under a dragon at step 7 or higher: 16 of 37 first tank deaths, 15% of phase three. Round 11, change 2.
2. An Inferno late on Halion's tank: 35 of 210 waves, 217 of 288 Inferno deaths. Round 11, change 1.
3. The clock, see above. For the user.
4. Healers with Consumption: 22 of 146 dead. Round 11, change 4.
5. A dragon loose inside for 8 s after his tank died. Round 11, change 3.
6. Cleave through the clump: 19 and 18 dead in 30 pulls.
7. Holy paladin killed by his Sacrifice: 6 of 137. Dusk Shroud 12 and 8 dead with 20 up.
8. `rs halion stand` costs the ranged 87 s of casting a pull (141). For `raid-positions`.
9. Two of 210 waves found both hunters 37 yd or more off: no Misdirected shot.
10. 25N: Halion turned on a warlock for one Cleave, eight ranged dead (724_62, 1 of 30). They stood right, 96-123° off his mouth. Most
    likely threat (guess).

**Measured, not worth a change.** A death knight or paladin tank leaves the inside dragon's attack power high (0 and 51-61%
weakened, a warrior 92-97%): weakening cut a paladin's swings by 3%.

**Fixes in place**

| Round | What | Verdict |
|---|---|---|
| before 1, `e1422c816` | damage cooldowns held before 75% and 50% | works |
| before 1, `e1422c816` | Death Grip on Embers, druids shift out of the snare | seen working on 25H, no cost found |
| 1 | twilight tank stands for the next volley from the end of the last | works |
| 1 | either dragon led home once and stopped there | works |
| 1 | HoTs 6 s and external 2 s before 75%, healers in 1 s after the tank | works |
| 1 | carrier slot 13 yd from others and in a dispeller's reach | works |
| 1 | Heroism waits until those leaving the realm have left | works |
| 2 | tank buttons earlier on 25H, the lure, no Avenging Wrath for tanks | stay |
| 2 | constant beam speed, short steps, walks round patches | works |
| 3 | no area taunt by Halion, all or nobody at the entry, first lead and healers wait, slots off the exits | works: no first tank inside dead within 15 s of the entry (6 of 19), two cone deaths between 0:30 and 1:00 (95) |
| 4 | predictive tank healing, paladin in and Discipline out, realm buffs, rest angle, warrior tank's shout | works, all stay |
| 5 | arrival on the clump's side, last moment at 75% | works |
| 5, 6 | tank's abilities on the Inferno, his swings on Halion | works: held 81% in phase three, he never circles |
| 5, 6 | one hunter keeps Misdirection at 50%, the other gives it to Halion's tank | works |
| 5 | carriers healed first; burn | stay; begun with 24 or 25 up, the burn lost 0 to 6 in 30 s |
| 6 | brake against the realm's tank, no flip under a meteor | work |
| 6 | healer dispelled from 70% under Freedom | out in 7: 3 of 22 died at 60-90% |
| 7 | group heals inside, Innervate, carriers from 90% | work |
| 7 | loose Inferno burned; Ember tank spares it | works, 6.7 of 7.4 ranged shoot it (3.7 of 6.9); stays |
| 7 | Heroism at the pull | 75% 10 s earlier, 50% at 3:59.5, past its out of 3:57: gone (449). In phase three again 50% comes at 4:01.5, the median wipe at 18% (23%) |
| 8 | falling meteor counts, last moment for the tank, mouth check, Ember tank within 14 yd | works, all stay: tank late in 2 of 30 pulls (10), none dead at the mouth on arrival (0.5 a pull) |
| 9 | brake 100/95% after 20 s, redirects inside to the tank | works: stopped 0 s (109), all 416 redirects on a tank, Infernos held 95% (81) |
| 9 | Ember tank 3 yd out in phase three | works: Ember health 1.38 (1.58) |
| 9 | Expose Armor a realm | works, 79 and 69% (58 and 34); gaps repaired in 10 |
| 9 | nobody stops for corporeality | out met narrowly: stop at step 2 or lower in 10 |
| 10 | clump never in the tank's gap | works half: Cleave deaths 37 to 19 and 18 |
| 10 | points saved for Expose; Sacrifice from 90%; dispel from 75% | stay |
| 10 | externals not on a tank at 80% or more | stays, neither cost nor saved a tank (replay) |
| 10 | every second dealer stops at step 2 or lower | inside stays, outside replaced in 11 |
| 11 | Inferno left alone until held, hunters step aside; outside dealers balance; next tank at the portal; healer heals himself; first tank stands | not pulled |

**Tried and rejected** (native simulation, `halion_plan_test.cpp`, unless said)

- Pulling back to a fixed spot 20 yd past home from 3 yd off (the old rule): the running dragon follows the tank past
  home and never rests there. Leading home without the stop: same, he runs into the tank.
- `WALK_KEEP` at 3.0 yd with the dragon 3-5 yd off home: beams pass 2.4 yd from members; 3.4 keeps 2.5 yd.
- Measuring the beams' speed over 1 s samples: half of all forecasts for the next volley were off by 7.5° or more, the
  worst by 18.5°. A constant: 2.3° and 7.2°.
- The clump's tail side open to 14° with the shorter steps: a slow bot ends 138.8° off his mouth, Tail Lash starts at
  139°.
- The exit portals as a hard hazard for a Consumption slot in phase two: carriers pass within 3.2 yd of a beam. Now only
  preferred.
- The tank's rest angle at 45-50° and nothing else: melee still 20-30% of their time in front, and his old wait window
  sends him past it and back.
- The tank's swings on the Inferno too: the core then circles Halion round him, 32 dead by his cones in phase one (30 pulls).
- The raid's brake on an Inferno measured against Halion's tank wherever it stands: a loose one is out of his reach, so
  everybody above him would stop and it would burn the ball for longer (round 5, from the recorded places).
- Chain Heal inside at 12 a minute: the shaman's time is full with the tank's heals (round 8).
- The Ember tank at the ball's far edge, 5 yd: melee have an Ember in reach 62% of the time in phase three (95), 48% in phase one (92).
  In phase one any step out costs more than it saves (replay of window 242's places, round 9).
- No threat brake at all: 55 crossings of 110% in 27 pulls, 4 with one (replay, round 9).
- Steering the clump out of his mouth once the beams fire: the beams close the way for 9 s, the gap must be right before (round 10).
- Expose Armor outside too (A and C, a hunter's worm keeps 41-46%): about 0.15% of him, below what 30 pulls show (round 10).
- Another order of the tanks' cooldowns, or saving them for a burst: 23-29 deaths either way (replay finds 23 of 40, round 11).
- One healer fewer in either realm: 4-8 times the tank deaths (round 11).
- Healers dispelled from 70% under Freedom: 10% of all carriers dead, 6% before (round 6).

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers.** 4: tanks and healers 2 and 5
(25N), 2 and 2 (10N), 3 and 5 (25H), 2 and 3 (10H). 10: Heroism in phase three, one per realm, 25H too again (449). 15: Death Grip, the
druids' shift and the cooldown hold. `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: **432 c**, a player a dragon
turns on after his tank died runs to the tank's place until another tank taunts him. **439**, the five changes of round
4; the bots' default talents never change; Heroism early in phase one was tried (rounds 7 and 8) and taken out; the Ember tank goes in for phase two only if the first tank there still dies with the five built (6 of 30
now, all in raids already below 20: not met). **Lay on Hands stays exactly as it is** ("Let's wait for now, I don't think Lay on Hands is a make or break change").

**Open questions**

- **The clock.** With nobody lost 4 of 13 pulls of A, 8 of 15 of B and 8 of 14 of C still miss 8:00. Health at 1.25 instead of 1.3 would let
  about 8 of 10 make it (guess). Recommended: keep 1.3 and read round 11 first, then decide with its pulls.
- One more damage dealer inside in phase three? The split is 11 and 6, fixed by class. Recommended: leave it, change 2 of round 11
  does the same without moving anybody.

**Ideas, no source or not tested.** Melee stop on Halion from 77% while the third meteor's Inferno lives: all go in about 12 s sooner.
A damage stop, so it needs a plan. A potion before the pull through `Playerbots.RaidPrePull`: about 2 s (guess).

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save. What an Ember's health costs a real raid: a 25H log or video from an add tank.

## Round 11

**Read.** The 60 pulls at 25H of windows 250 and 251, the plan `plans/halion-r11-tactics.md`, and each claim that carries a change
run again.

**Verdict on round 10** (30 and 30 pulls; kills A 4+1, B 2+1, C 2+1, was 8 in 30)

| Change | Figure | Aim | 250 / 251 | Verdict |
|---|---|---|---|---|
| 1 clump | Cleave deaths, 37 before; beams a minute | 6; out over 0.07 | 19 / 18; 0.04 / 0.12 | stays: 10 of 251's 20 hits are one pull (724_98), 0.06 without it |
| 2 Expose | armor debuff inside, phases two and three | 85% | 81, 73 / 80, 72% | stays |
| 3 corporeality stop | stopped a pull; step 8 or higher | out over 20 s; 1.2% | 13 / 26 s; 1.8 / 1.9% | outside replaced by change 1 below, inside stays. The seconds counted dead bots too: living ones, 20 up, 10 and 12 s added up |
| 4 externals | tanks dead in phase three; bursts | out over 80; 7 | 80 / 91; 15 / 20 | stays though its limit was met in 251: replay 23-24 of these deaths with it, 26 without |
| 5 Sacrifice from 90% | healing paladins dead | 0 | 3 of 67 / 3 of 70 | stays |
| 6 carriers from 75% | dead; held over 8 s | 5%; out over 12% | 5, 7 / 6, 11% | stays; healers 15% dead, change 4 below |

**Changed**, one commit each

1. *Nothing touches an Inferno before Halion's tank has held it 2 s* (`964eab1b5`). The wait bound only the chosen target; area
   spells and damage over time hit it first in nearly every wave. 35 of 210 waves reached him later than 4.2 s and hold 217 of 288
   Inferno deaths. In nine waves the hunters shot under 3 times (95 dead): it runs to one within 3 s and stops 10 yd off,
   and both stand on one spot. The one it is not after now steps aside in their ring. Starfall waits from the marker on.
   Soulshatter stays free (912 of 1591 casts came within 20 s of a wave).
2. *Outside dealers balance the dragons by what they shoot* (`9319d7e75`). At step 7 or higher 15.1% of the time, and 16 of 37 first
   tank deaths fall there. From 6 up nobody takes an Ember, at 7 half the ranged leave the Inferno for Halion, at 4 or lower no
   more on Halion than dealers inside (6, then 4). Replay: 7.0 and 8.4% to 0.8 and 3.2%; 9 of 17 first deaths survive.
3. *The next inside tank waits at the portal* (`9477b2541`). He stood 33 yd off until the beams ended. Replay: 5.1 s for 8.5.
4. *A healer with Consumption heals himself* (`93e973849`). 0.7 of his 2.9 casts went to himself; 22 of 146 died, 11 still waiting for
   90%. Freedom comes once he stands.
5. *The first tank stands until Halion rests, other tanks wait until the first lead is over* (`01afa96c7`, `72eeb9510`). In 724_52 and
   724_56 he halted at 0.6 s and led on at 0.9 s, Halion still running: 18 yd off. Only for a tank within 25 yd of home, where
   Halion comes to rest by himself (32 of 60 pulls, 3 of them ran 6-19 yd off); the 28 taunted from farther were all led home once, in
   6-10 s, and standing first would cost 4 s (simulation).
6. *Reader* (`43bb6f0dc`): five lines at the end of `--ahead`, `balance_row`. The old corporeality seconds are gone.

Walks: only the hunters' step aside (20 yd at most, else no shot) and the next tank's way to the portal are new.

**Next 60 pulls must show** (25H, `--ahead --window`)

| Change | Figure | Now | Must show | Back if |
|---|---|---|---|---|
| all | kills | 11 | 19 | no verdict from kills alone |
| all | raid deaths a minute, phase three, 20 up | 2.4-2.8 | 1.7 | over 2.8 |
| 1 | Infernos late on his tank; waves killing three | 35 of 210; 27 | 12; 10 | held in phase three under 85% (89, 85) |
| 2 | step 7 or higher, 20 up; first tank deaths there | 15.1%; 16 of 37 | 5%; 5 | over 10%, over 12, or over 60 s of living dealers' time stopped a pull (11) |
| 3 | next tank inside after a death there | 8.1 s (n 27) | 5.5 s | over 10 dead within 5 s of coming in (8) |
| 4 | healer carriers dead | 15% (n 146) | 7% | over 15%, or all carriers held over 8 s over 12% (7, 11) |
| 5 | 50% | 3:56, 3:57 | the same | later than 3:57 |
| all | 25N | 59 of 60, 4:30 | the same | under 57, or after 4:40 |

**The plan, checked.** Its limit for change 3, three tanks dead within 5 s of arriving, was already passed: 8 of 27. The warlock's spell
came first in 209 of 210 waves, not 206. Change 1's gain is a guess on the high side: area damage and damage over time on a fresh Inferno
hardly differ between late and prompt waves (18 and 15k), so the hunters' missing shots may weigh more. Two of the nine waves
had both hunters 37-53 yd off: not answered. The plan left new places for hunters to `raid-positions`; their step aside stays in the
old ring instead. Its limit for change 4, healers held over 8 s, was already passed (16%), so all carriers are counted.

**Places.** 6 yd round the entry portals (3191.0, 533.3, 72.9) and (3121.0, 533.3, 72.9): floor on all sixteen points probed. The
hunters' ring is the old one.

**Result** (window 255, 60 pulls at 25H, `--ahead --window`): 3 kills (A 2, B 1, C 0), 25N 29 of 30 at 4:34.

| Change | Figure | Aim | Out | Measured |
|---|---|---|---|---|
| all | raid deaths a minute, phase three, 20 up | 1.7 | 2.8 | 2.77 |
| 1 | Infernos late on his tank; waves killing three | 6%; 5 in 30 | held in phase three under 85% | 20%; 31 in 60; held 87% (84% in phase one) |
| 2 | step 7 or higher; first tank deaths there | 5%; 5 of 40 | 10%; 12; 60 s stopped | 8.7%; 5 of 37; 54 s (6 before) |
| 3 | next tank inside after a death there | 5.5 s | over 10 dead in 5 s | 5.9 s; 8 |
| 4 | healer carriers dead | 7% | 15% | 11% |
| 5 | 50% | 3:56 | 3:57 | 3:58, **out** |

75% falls at 2:16.7 (1:58). **He keeps more health from the first seconds on**, median % left of the pulls that got that far:

| At | Rounds 9 and 10 (windows 246, 250, 251) | Round 11 |
|---|---|---|
| 0:15 | 97.0 to 97.4 | 97.6 |
| 1:00 | 86.8 | 88.0 |
| 1:30 | 81.3 | 83.0 |
| 1:45 | 77.5 | 79.5 |
| 4:00 | 48.2 to 48.6 | 51.4 |

That is about 8% less damage in phase one. The server isn't the cause: window 251 had more snapshots late and was as fast as 246. The server's
combat logs of these 60 pulls and the 120 before (Chronicle, damage to each unit in 5 s steps) locate it, 1.41M less on Halion by 1:45:

- 0.20M in the first 15 s: the first tank stands until Halion rests (`01afa96c7`).
- 0.74M round the first wave, 0.47M round the second: in their first 10 s Embers take 151k a second (186k) and Infernos 42k (68k), then live
  5 to 10 s longer. That is most likely the hold on area spells near a fresh Inferno (`964eab1b5`), and it did not make the waves safer.

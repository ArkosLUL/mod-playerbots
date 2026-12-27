# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Newest pulls read: round 10, 30 at 25H and 30 at 25N on `1a067e078` (window 250) and 30 at 25H on `cae373483` (window 251, no change to him),
every second one with the raid pull countdown (458). At 25H 11 kills of 60, 9 clean.
The open failures below are still round 9's; round 10's figures are in its result table.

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
| 25N A, B, C | `1a067e078` | 10, 10, 10 | 10, 10 and 9 kills, 4:30 |
| 25H A, B, C | `1a067e078` | 10, 10, 10 | 4, 2 and 2 kills, all clean, median 7:45 |
| 10N, 10H | none | 0 | never pulled |

**The race at 25H.** A raid that keeps its people now gets there: 8 kills at a median 7:51, and six more with 22 or more up at 8:00
had 0.2, 0.6, 0.9, 1.0, 2.7 and 4.7% left. 75% at 1:58, 50% at 3:52 (A 3:52, B 3:58, C 3:51).

**Open failures, ranked by cost (25H, `a5e750673`)**

1. Raiders killed by a Cleave while a tank holds him: 37, B 17, C 12, A 8. Four pulls lost with 21 to 25 up. Round 10, change 1.
2. A tank dies from 60% or more in two or three hits: 10 deaths before 8:00 in 6 pulls (6 more at the Berserk). 20 of 28 tanks who died
   with the raid up had no external left at all. Round 10, changes 3 and 4, answer a part.
3. Holy paladin killed by his Sacrifice in phase two with 25 up: both pulls lost to Dusk Shroud. Round 10, change 5.
4. Dusk Shroud 30 dead with 20 up; Consumption 7% of the carriers.
5. B's inside dragon at step 7 or higher for 12% of phase three (A 6, C 7). See the open question.
6. `rs halion stand` still costs the ranged 87 s of casting a pull (141). For `raid-positions`.
7. Halion turned on the ball at 0:46, eight dead (1 of 30): a fire mage's cast under way as the brake began.
8. Six of 107 waves killed three or more (19 of 111), 7 Infernos got loose.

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
| 9 | nobody stops for corporeality | out met narrowly, step 8 or higher 2.2% (1.2, limit 2): stop at step 2 or lower in 10 |
| 10 | clump never in the tank's gap, points saved for Expose, narrow stop for corporeality, externals and Sacrifice later, dispel from 75% | not pulled |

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
- Healers dispelled from 70% under Freedom: 10% of all carriers dead, 6% before (round 6).

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers.** 4: tanks and healers 2 and 5
(25N), 2 and 2 (10N), 3 and 5 (25H), 2 and 3 (10H). 10: Heroism in phase three, one per realm, 25H too again (449). 15: Death Grip, the
druids' shift and the cooldown hold. `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: **432 c**, a player a dragon
turns on after his tank died runs to the tank's place until another tank taunts him. **439**, the five changes of round
4; the bots' default talents never change; Heroism early in phase one was tried (rounds 7 and 8) and taken out; the Ember tank goes in for phase two only if the first tank there still dies with the five built (6 of 30
now, all in raids already below 20: not met). **Lay on Hands stays exactly as it is** ("Let's wait for now, I don't think Lay on Hands is a make or break change").

**Open questions**

- One more damage dealer inside in phase three? The split is 11 and 6, fixed by class. In B the inside dragon grows, in A the outside
  one (11% at step 7 or higher), so a fixed number helps one and hurts the other. Recommended: leave it, and read the stop at step 2
  first; if B still stands at step 7 or higher over 10% of the time, let the split follow the raid's damage.
- His 1.3 health modifier: not due, clean raids now kill him in time.

**Ideas, no source or not tested.** Melee stop on Halion from 77% while the third meteor's Inferno lives: all go in about 12 s sooner.
A damage stop, so it needs a plan. A potion before the pull through `Playerbots.RaidPrePull`: about 2 s (guess).

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save. What an Ember's health costs a real raid: a 25H log or video from an add tank.

## Round 10

**Read.** The 30 pulls at 25H of `a5e750673`, the analyst report on them, and all its claims that carry a change run again. Extra:
292 volleys and 383 carriers read one by one, the planner replayed over 290 recorded volleys with seven forecast errors each (-9° to 9°).

**Verdict on round 9.** Kills 0 to 8 (A 4, B 1, C 3).

| Change | Figure | Before | Aim | Now |
|---|---|---|---|---|
| 1 corporeality | step 8 or higher with 21 up | 1.2% | out over 2% | **2.2%** (A 3.9, B 2.6, C 0.4): out met, replaced by change 3 |
| 1 | pulls with a tank dead at step 7 or higher | 19 | out at 22 | 18 |
| 2 threat | stopped in phase two; redirects on a tank | 109 s; 12% | 30 s; 90% | 0 s; 100% of 416: stays |
| 2 | dragon on no tank after 50% | 0.34 s a minute | out over 0.3 | 0.18 |
| 2 | Infernos held in phase three | 81% | out under 73% | 95% |
| 3 Expose | armor debuff inside, phases two and three | 58, 34% | 85% | 79, 69% (B 55, 59; C's phase three 54): stays, repaired |
| 4 Ember tank | Ember health in phase three | 1.58 | 1.45 | 1.38: stays |
| all | left at 8:00 with 22 up | 2.9 to 7.5% | 2% or dead | 0.2 to 4.7%, four of six under 2 |

**Changed**

1. *The clump never takes the tank's gap* (`HalionPlan.h`, `HalionClump.cpp`). In 4 of 292 volleys three or more of it stood in the gap
   before his mouth as the beams began, and those four pulls hold 31 of the 37 dead. In all four a
   Consumption patch had moved the flank (72 to 112° for 97); the flank was picked by patches alone, and the gap by the
   lead modulo 90°, so the tank's gap looked as good as the next one. Then the beams held them there for 9 s. Now the lead
   counts from the tank's own gap and a flank or a side step that ends in it loses to any other. Replay: 40 people in
   the wrong gap before, 0 of 24,192 after; beam time 3.5 s before, 0.3 s at most after, over 290 volleys; 0.05 s
   a head and volley in a patch; walks 0.4 to 0.6 yd longer, for a place out of his mouth.
2. *Points saved for Expose Armor.* 91 gaps, median 39.5 s between two, longer than it lasts: Rupture and Slice and Dice took the points
   just before it ended, and a rogue needs about 10 s for new ones. From 11 s before the end he keeps them; refresh at 5 s (3).
3. *Every second damage dealer stops at step 2 or lower*, not in the burn. Round 9's out was met; the old limit, 3, cost 129 s.
4. *Externals not on a healthy tank*: at 80% health or more no longer for a volley or an Inferno (25H, from phase two on). Half of all
   280 went up there. In replay none of the 36 in phase three was needed that early; 6 of 28 dead tanks would have had one.
5. *A healing paladin gives Sacrifice from 90%.* 2 of 16 who gave it at 80 to 89% died of it, 0 of 54 from 90% with 15 or more up. Both pulls were lost.
   The class node keeps to it too (`RsHalionHelpMultiplier`): it gave 2 of the 84, at 55 and 64%, to a caster nearly dead, who now gets
   Hand of Protection instead.
6. *Carriers dispelled from 75%*, healers still 90%: at 60 to 79% 6 of 79 died, from 80% on 3 of 170.
7. *Reader*: `--ahead` has five lines on tanks and Cleaves (`guard_row`). The front-half line no longer aims at 20%: the flank is
   planned 97° off, so 30% in front of 90° is the plan.

**Next pulls must show** (25H, `--ahead --window`)

| Change | Figure | Now | Must show | Back if |
|---|---|---|---|---|
| all | kills | 8 of 30 | 15 | under 8 |
| 1 | killed by a Cleave under a tank before 8:00 | 37 | 6 | beams hit over 0.07 a minute (0.03) |
| 2 | armor debuff inside | 79, 69% | 85% in both | the inside rogues' damage a second falls over 3% against the casters' |
| 3 | step 8 or higher with 21 up | 2.2% | 1.2% | stopped over 20 s a pull (median) |
| 4 | bursts before 8:00; externals at 80% or more | 10; 50% | 7; 25% | over 80 tanks dead in phase three before 8:00 (80), or an outside tank dead within 10 s of taking an Inferno in 3 pulls |
| 5 | healing paladins dead of Sacrifice | 3 of 84 | 0 | first tank inside dead before 50% in over 3 of 30 (0) |
| 6 | carriers dead | 7% | 5% | held over 8 s over 12% (6) |
| all | 25N | 30 of 30, 4:30 | the same | below 8 of 10 a design |

**Analyst and task, checked.** The walk into his mouth starts with the flank picked after a patch, not with the beam dodge. The 16 burst
deaths hold 6 at the Berserk. One back-out was met after all (change 1).

**Places.** None new: all lie in the ring of 12 to 28 yd round the middle that is probed.

**Result** (window 250, `1a067e078`, 30 pulls at 25H):

| Change | Figure | Before | Aim | Now |
|---|---|---|---|---|
| all | kills; clean | 8; 5 | 15 | 8; 8: just above its back-out, no gain |
| 1 | killed by a Cleave under a tank before 8:00; beams | 37; 0.03 | 6; out over 0.07 | 19; 0.04: stays, half the aim |
| 2 | armor debuff inside, phases two and three | 79, 69% | 85% | 81, 73%; the rogues' damage not read |
| 3 | step 8 or higher with 21 up; stopped a pull | 2.2%; 0 s | 1.2%; out over 20 s | 1.8%; 13 s: stays |
| 4 | bursts before 8:00; externals at 80% or more | 10; 50% | 7; 25% | 15; 31% |
| 4 | tanks dead in phase three before 8:00 | 80 | out over 80 | 80 |
| 5 | healing paladins dead of Sacrifice | 3 of 84 | 0 | 3 of 67 |
| 6 | carriers dead; held over 8 s | 7; 6% | 5%; out over 12% | 5; 7%: stays |
| all | raid deaths a minute in phase three | 1.91 | none | 2.44 |
| all | 25N | 30 of 30, 4:30 | the same | 29 of 30, 4:30 |

**Again in window 251** (`cae373483`, 30 pulls at 25H): 3 kills, 1 clean. Beams 0.12, stopped 26 s a pull, 91 tanks dead in phase three before
8:00, 20 bursts, Cleaves 18, step 8 or higher 1.9%, carriers 6% dead and 11% held, Sacrifice 3 of 70: the outs of changes 1, 3 and 4 and of
the kills are met. Round 11 judges the 60 together.

The 25N loss (`rsn6`, 724_62): at 2:51 one Cleave of the physical dragon, on his tank and 4 yd off home, killed 8 ranged outside.

**The countdown** (15 pulls each, without against with): 25H 5 and 3 kills, 75% at 1:59.8 and 1:53.9; 25N 15 and 14 kills, 4:31.5 and
4:25.8. 30 more pulls at 25H in window 251. Three faults for round 11, from its session:

1. The main tank walks on 0.6 to 0.7 s after the taunt, so Halion still runs 18 yd off (3 of 30 counted pulls: 724_52, 724_56, 724_90). He
   stands still from the taunt until Halion rests.
2. A second death knight tank took him at 2.7, 4.3 and 7.0 s with Icy Touch (3 of 15 counted pulls with one: 724_32, 724_52, 724_66), and the
   only two deaths of the first 40 s are in two of them. The other tanks wait longer than the damage dealers.
3. `WaitsForTheFirstLead` can end once he rests at home instead of after 3 s.

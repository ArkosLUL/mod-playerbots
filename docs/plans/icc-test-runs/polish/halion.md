# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Newest pulls read: `ec1f000a6`, round 15, 60 at 25H and 30 at 25N: 19 kills of 60 (21, 22 and 23 in rounds 14 to 12), 30 of 30 at 25N, 4:24.

**Verdict on round 15: stays.** Killed by his swings in the 20 s after 50%: 5 (16; aim 6). A dealer had him in 10 pulls in the first 7 s (20) and 16 in the first 20 s (30); dealers leave at 4.9 s (3.6); ticks of 45k
just after 13 (20; aim 4); Righteous Defense 19 casts. Step 7 or higher 12.8% (19.9; limit 10): missed, but going back brings the 19.9 again; first tank dead there 10 of 44. Embers 1.40, Infernos on
three or more 40. Worse, with no cause looked for yet: Cleave under a tank 49 dead (36; round 13's limit was 43), 18 on a walk past his mouth (7); among each pull's first six deaths
1.4 a pull in B, 0.4 in A and C.

**Fight model.** Phase one outside to 75%, phase two in the twilight realm to 50%, then both realms at once; berserk
after 8 min. Outside a meteor every 40 s with four arms of flame, on 25H with an Inferno and up to 12 Embers. Combustion
outside and Consumption inside mark a player who carries the blast out of the raid. Inside, one beam on normal and two
on heroic turn through the middle every 29 s from 21-23 s after 75%, whoever is inside; 42-48k every 0.3 s on heroic.
**A normal raid dies in the dragon's mouth**, once he turns away from his tank. **A heroic raid dies in phase three: a tank falls
and his dragon takes the raid. Before that it dies at one stroke, his Cleave through a clump standing before his mouth.**
Every heroic swing, Cleave and breath is 22-39k, and two or three come within 2-4 s. **The third wave is marked at
1:44**; 75% in the 6.5 s after that mark sends the tank in after the first volley, 30 s, else he goes by 12 s after 75%.

**Status per composition**

| | Newest build pulled | Valid pulls | Result |
|---|---|---|---|
| 25N A, B, C | `cc967baf5` | 10, 10, 10 | 30 kills |
| 25H A, B, C | `cc967baf5` | 20, 20, 20 | 8, 6 and 7 kills |
| 10N, 10H | none | 0 | never pulled |

**The race at 25H.** 75% at 1:38, 50% at 3:19, kills at a median 7:14. Every design is fast enough until its sixth death, so deaths decide: 35 of 39
wipes had a tank among the first six dead after 50%. Halion's tanks die alike in all three designs, and C's death knight inside is no weak spot.

**Open failures, ranked by cost (25H, 60 pulls of round 14)**

1. A tank goes from 60% or more to dead within 4 s: 38 before 8:00 on round 15 (31, 26). Not one cause (round 13): 1.36 of his pool in hits (1.15 when he lives), an
   external up in 6% (19%), healing between hits 0.31 of the pool (0.70), 43, 6.6, 2.1 and 0.5% dead with 1, 2, 3 and 4 healers in the realm. What
   thins the healers is 2 to 4.
2. A dragon at step 7 or higher: 12.8% of phase three on round 15 (19.9), first tank deaths there 10 of 44.
3. Waves killing three or more: 40 of 239, late Infernos no longer. It gets loose after about the seventh death.
4. Cleave under a tank: 49 dead on round 15 (36), 18 on a walk past his mouth (7). The rest die as he turns, no free spot.
5. A dealer has Halion in the first 20 s after 50%: 16 pulls on round 15 (30), 5 killed (16).
6. The Ember tank who steps in for Halion's tank dies at 1.42 a minute in B (druid), 0.49 in C, against 0.16 to 0.36 for the first. Not looked into.
7. A death knight standing in as the Ember tank dies to Embers. The heals ahead count no Ember.
8. A healer has him right after 50%: 5 pulls (10), three of them the Discipline priest in A at 0.5 to 1.5 s.
9. `rs halion stand` costs the ranged 83 s of casting a pull. For `raid-positions`.

**Measured, not worth a change.** A death knight or paladin tank leaves the inside dragon's attack power high (0 and 51-61%
weakened, a warrior 92-97%): weakening cut a paladin's swings by 3%. Howling Blast and Pestilence on the Embers' pile: 3% of the melee's
damage to them.

**Fixes in place**

| Round | What | Verdict |
|---|---|---|
| before 1, `e1422c816` | damage cooldowns held before 75% and 50% | works |
| before 1, `e1422c816` | Death Grip on Embers, druids shift out of the snare | seen working on 25H, no cost found |
| 1 | twilight tank stands for the next volley from the end of the last | works |
| 1 | either dragon led home once and stopped there | works |
| 1 | HoTs 6 s and external 2 s before 75%, healers in 1 s after the tank | works |
| 1 | carrier slot 13 yd from others and in a dispeller's reach | works |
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
| 7 | Heroism at the pull | 75% 10 s earlier, 50% at 3:59.5, past its out of 3:57: gone then, back in 13 |
| 8 | falling meteor counts, last moment for the tank, mouth check, Ember tank within 14 yd | works, all stay: tank late in 2 of 30 pulls (10), none dead at the mouth on arrival (0.5 a pull) |
| 9 | brake 100/95% after 20 s, redirects inside to the tank | works: stopped 0 s (109), all 416 redirects on a tank, Infernos held 95% (81) |
| 9 | Ember tank 3 yd out in phase three | works: Ember health 1.38 (1.58) |
| 9 | Expose Armor a realm | works, 79 and 69% (58 and 34); gaps repaired in 10 |
| 9 | nobody stops for corporeality | out met narrowly: stop at step 2 or lower in 10 |
| 10 | clump never in the tank's gap | works half: Cleave deaths 37 to 19 and 18 |
| 10 | points saved for Expose; Sacrifice from 90%; dispel from 75% | stay |
| 10 | externals not on a tank at 80% or more | stays, neither cost nor saved a tank (replay) |
| 10 | every second dealer stops at step 2 or lower | inside stays, outside replaced in 11 |
| 11 | outside dealers balance; next tank at the portal; healer heals himself; hunters step aside | stay: step 7 or higher 8.7% (15.1), 5.9 s (8.1), 11% dead (15) |
| 11 | area spells held off a fresh Inferno; first tank stands | out in 12: 1.4M less damage by 1:45, Infernos late as often |
| 12 | melee stay on Halion, area damage on the pile; last waves left to the Ember tank; Light inside | work, all stay |
| 12 | one melee more inside from 6:15 | replaced in 14: from 50% on (471) |
| 13 | Heroism at the pull | stays: 75% before the third meteor in 57 of 60 pulls (17), kills 22 of 60 (23) |
| 13 | Misdirection readied before the landing, tank's ranged pull | stays: late Infernos 2% (20), ranged pull 78% (17) |
| 14 | other tanks and healers off a waking dragon; walks round his mouth; out of a patch under beams | work, all stay: 0 of 60 (22), 7 Cleave deaths on a walk (24), 5 dead in their patch (17) |
| 14 | a melee more inside from 50% on | stays: dealers stop 9 s (73); the steps it raised are answered in 15 |
| 15 | dealers leave once the outside tank holds, mages after their Ignite; Righteous Defense; Embers left at step 5, Infernos at 6 | stay: 5 killed after 50% (16), step 7 or higher 12.8% (19.9) |

**Tried and rejected** (native simulation, `halion_plan_test.cpp`, unless said)

- Pulling back to a fixed spot 20 yd past home from 3 yd off: the running dragon never rests there. Leading home without the stop: same.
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
- The brake on an Inferno measured against Halion's tank wherever it stands: a loose one would burn the ball for longer (round 5).
- Chain Heal inside at 12 a minute: the shaman's time is full with the tank's heals (round 8).
- The Ember tank at the ball's far edge, 5 yd: melee have an Ember in reach 62% of the time in phase three (95), 48% in phase one (92).
  In phase one any step out costs more than it saves (replay of window 242's places, round 9).
- No threat brake at all: 55 crossings of 110% in 27 pulls, 4 with one (replay, round 9).
- Steering the clump out of his mouth once the beams fire: the beams close the way for 9 s, the gap must be right before (round 10).
- Expose Armor outside too (A and C, a hunter's worm keeps 41-46%): about 0.15% of him, below what 30 pulls show (round 10).
- Another order of the tanks' cooldowns, or saving them for a burst: 23-29 deaths either way (replay finds 23 of 40, round 11).
- One healer fewer in either realm: 4-8 times the tank deaths (round 11).
- No area spell near a fresh Inferno: 20% late (17%), he had 2% more health at 1:45 (round 11, 60 pulls).
- The first tank stands from his taunt until Halion rests: 0 of 60 off home past 12 s, 1 of 90 without it, for 0.06 to 0.09M of damage.
- Hunters who wait after the landing until their shots at Halion have hit: 11.6% of waves never held by 6 s, 7.9% as it was (replay, round 13).
- The tank turning Halion to reach the Inferno: it lands 20 to 34 yd off, at most 51° from Halion, so his ranged pull does it (round 13).
- Healers dispelled from 70% under Freedom: 10% of all carriers dead, 6% before (round 6).
- Dealers held off longer after 50%: with the taunt ready 0 of 10 died whom he turned on; mages hit for 100 to 167k at once, no short wait covers it (round 14). Waiting inside is another thing (round 15).
- Externals never held back while his own button is ready: saves at most 3 of 28 (round 14).
- Another split instead of earlier thresholds, a melee out and a ranged in: step 7 or higher 17% (20) (replay, round 15).

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers.** 4: tanks and healers 2 and 5
(25N), 2 and 2 (10N), 3 and 5 (25H), 2 and 3 (10H). 10: Heroism, at the pull since **464**'s proposal 5 replaced 449. 15: Death Grip, the
druids' shift and the cooldown hold. `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: **432 c**, a player a dragon
turns on after his tank died runs to the tank's place until another tank taunts him. **439**, the five changes of round
4; the bots' default talents never change; the Ember tank goes in for phase two only if the first tank there still dies with the five built (6 of 30
now, all in raids already below 20: not met). **464**, the second study's five proposals, all built. **442**: what only this boss needs stays in his folder. **458**: the raid countdown at the pull, on by default since `b2f0af436`. **Lay on Hands stays exactly as it is** ("Let's wait for now, I don't think Lay on Hands is a make or break change").

**Open questions**

- B: the paladin outside and the warrior inside, as a test? Built in round 15 (`a30d48ac9`) and taken out again in its review: another tank on Halion is
  the user's choice. By round 14's rates it wins nothing: 0.35 tanks lost a minute of holding for 0.36. For it speaks only Righteous Defense outside,
  and just 2 of the 16 killed after 50% were in B.

Answered: **471**, one melee more inside from 50% on, yes. Heroism later in the fight is not built: death takes the debuff off.

**Ideas, no source or not tested.** A potion before the pull through `Playerbots.RaidPrePull`: about 2 s (guess).

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save. What an Ember's health costs a real raid: a 25H log or video from an add tank.

## Round 15

**Read.** The 60 pulls of round 14 at 25H beside the 60 of round 13, the brief and the analyst's report.

**Round 14 stays.** 21 kills of 60 (22), 25N 30 of 30, median 7:14 (7:28). Two of its limits broke, both mended here.

| Figure | Round 13 | Round 14 | Limit | |
|---|---|---|---|---|
| another tank took him, first 20 s: pull, 50% | 8, 22 | 0, 0 | 8, 22 | met |
| killed by his swings in the 20 s after 50% | 11 | 16 | 11 | **broken**, 1 |
| outside tank dead within 25 s after 50% | 2 of 58 | 3 of 60 | 1 in 10 | met |
| Cleave deaths under a tank; on a walk | 43; 24 | 36; 7 | 43; 20 | met, aim 20 missed |
| patch stays of 4 ticks or more; dead there | 29; 17 | 4; 5 | 29; 17 | met |
| dealers stopped for corporeality | 73 s | 9 s | 81 s | met |
| step 7 or higher in phase three; first tank dead there | 9.3%; 6 of 37 | 19.9%; 10 of 41 | 10%; 12 | **broken**, 2 |
| Tail Lash, beams hit, a minute | 0.35, 0.03 | 0.18, 0.04 | 0.6, 0.07 | met |

The spare tanks' 12 s are not what the dealers pay for: no turn began with a spare tank.

**1. A dealer brings his threat out of the twilight realm.** 37 turns on a dealer in the 20 s after 50% (25 in round 13), 11 of them before he had cast anything at Halion.
Damage on one dragon is dealt again to the other by the same attacker (`SPELL_COPY_DAMAGE`), and it makes threat there once he stands in that realm. So a bolt in flight or a
dot still ticking on the inside dragon counts outside, and the hold on casting cannot stop it.

- Seven turns came 0.7 to 2.4 s after 50%, by 7 to 20k, before the tank had any threat. They cost him his taunt.
- A mage's Ignite adds up while he crits: each crit pushes the tick 2 s back. It pays 45 to 190k in one tick, about 2 s after his last crit. 20 such ticks fell within 4 s of leaving (8 in round
  13), against 13k that the tank had dealt. 11 turns were mages, 6 of them died.
- 22 turns were warlocks, 5 died: four of the early ones, the rest at 4 to 19 s by what they cast outside. Only the second taunt and a taunt not spent before help there.

*Change.* Dealers who go out stay on the inside dragon until the tank outside has held Halion (`WaitsForOutsideTank`), 8 s at most. Hunters and rogues with a redirect ready go at once, for it is the tank's best early threat (two early turns were hunters). A mage with 20k or
more a tick stops casting and waits at the exit until the Ignite is gone (`WaitsForIgnite`). Nobody waits when the next volley would close the way. The dealer who waited longer *outside* was turned down in round 14; this one goes on
casting, and the new evidence is where the threat comes from.

*Second taunt.* Death follows a turn by 0 to 1.4 s with the taunt spent. A paladin who tanks a dragon now casts Righteous Defense on the victim: no global cooldown, 8 s, 40 yd (`GetHalionDefended`). By the
recorded turns it was in time for 8 to 10 of the 16; it was never cast before.

**2. The dealers turned back to Halion too late.** 52 of the 56 first stays at step 7 had the inside ahead. Over a whole pull the two sides are level (75 and 69k a second), but each wave takes the outside dealers for 20 to 30 s: checks went up in 65, 82 and
39% of cases 0-10, 10-20 and 20-30 s after a wave, 8% later. With the seventh dealer inside the steps swing round 5.7 (5.0 to 5.4 before), and the
rules only answered at 6 and 7. *Change:* no Ember for outside dealers from step 5, every second ranged off a held Inferno from 6; the cap at 4 stays.

| Replay of the checks | step 7 or higher | step 3 or lower | ranged on Embers |
|---|---|---|---|
| as it was (recorded 18.6%) | 20% | 1.5% | 22.9k a second |
| all three one lower | 5.6% | 2.2% | 14.4k |
| **5 and 6, cap at 4** | 5.7% | 2.9% | 11.6k |
| Embers only | 13% | 2.3% | 10.9k |
| Inferno only | 7.8% | 1.7% | 32.2k |
| one melee out, one ranged in | 17% | 1.6% | |

471's split stays: another split does less than the thresholds.

**3. Not built: B's paladin outside, its warrior inside.** Tanks lost a minute of holding were 0.36 (warrior outside) and 0.00 (paladin inside) in B, elsewhere 0.23 (paladin outside)
and 0.12 (warrior inside), so 0.35 for 0.36. See Open questions.

**The reader.** Three lines (`left_row`): dealers turned on in the first 7 s, when they left and big ticks after it; Righteous Defense; tanks lost a minute by dragon and class.

**The analyst's report, checked.** Wrong: that the dealers dealt their 46 to 240k to Halion before a turn (much of it fell on the inside dragon), and that the cause can't be found in the traces. State's "12 holder deaths for 21" by the swap does not
come out again.

**Places:** none new. **Shared code:** none. **New probe names:** none; `hal.hold` `opener` inside is now a mage waiting for his Ignite.

**Next 60 pulls at 25H must show** (`--ahead --window`)

| Change | Figure | Round 14 | Must show | Back if |
|---|---|---|---|---|
| 1 | killed by his swings in the 20 s after 50% | 16 | 6 | 11 |
| 1 | pulls a dealer had him: first 7 s, first 20 s | 20, 30 | 8, 18 | 20, 30 |
| 1 | ticks of 45k within 4 s of leaving | 20 | 4 | 20: the Ignite wait goes |
| 1 | dealers leave, median | 3.6 s | 5 s | over 7 s |
| 1 | Righteous Defense | none | 10 casts | none: the node does not fire |
| 2 | step 7 or higher; first tank dead there | 19.9%; 10 of 41 | 7%; 5 | 10%; over 12 |
| 2 | dealers stopped for corporeality, outside | 9 s | 40 s | over 73 s |
| 2 | health an Ember took in phase three | 1.37 | 1.45 | over 1.50 |
| 2 | Infernos that killed three or more | 40 | 40 | over 50 |
| all | 25N | 30 of 30 | the same | under 28 |
| none | tank dead in one burst before 8:00 | 31 | 15 | no limit, watched |

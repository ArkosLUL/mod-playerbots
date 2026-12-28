# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Newest pulls read: `a008c11cb`, round 13, 60 at 25H and 30 at 25N: 22 kills of 60 (23 in round 12), 30 of 30 at 25N. Round 14 is built, not yet pulled.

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
| 25N A, B, C | `a008c11cb` | 10, 10, 10 | 30 kills |
| 25H A, B, C | `a008c11cb` | 20, 20, 20 | 8, 8 and 6 kills, 6, 8 and 5 clean |
| 10N, 10H | none | 0 | never pulled |

**The race at 25H.** 75% at 1:39, 50% at 3:20, kills at 7:28. Every design is fast enough until its sixth death (4:43 to 5:22), so deaths decide.

**Design C** is as fast as A and B (198, 195 and 200k a second in phase one, 193, 186 and 191k in phase two); in phase three it falls to 82k (121 and 101k)
because its dealers die: two openings broken by its other tank (24 dead), a tank dead at 2:23 (24 dead), else as the others (2.4, 2.3 and 2.7 a minute).
Halion's tanks die alike in all three (10, 11 and 10 of those dead with 20 up), so its death knight inside is no weak spot.

**Open failures, ranked by cost (25H, 60 pulls of round 13)**

1. Halion's tank goes from 60% or more to dead within 4 s: 26 before 8:00, in 23 pulls. Not one cause: 1.36 of his pool in hits (1.15 when he lives), an
   external up in 6% (19%), healing between hits 0.31 of the pool (0.70), 43, 6.6, 2.1 and 0.5% dead with 1, 2, 3 and 4 healers in the realm. What
   thins the healers is 2 to 4.
2. Cleave under a tank: 43 dead, 24 on a walk past his mouth. Round 14. The rest die as he turns, no free spot.
3. Other tanks and healers take Halion in the first 20 s of a phase, his tank's taunt is spent, dealers die: 8 and 22 pulls, 11 killed at 50%. Round 14.
4. Carriers held in their own patch by the beams: 17 dead. Round 14. 11 more in somebody else's patch.
5. Dealers outside stopped for corporeality: 73 s a pull. Round 14 (471).
6. Waves killing three or more: 17, from late Infernos no longer.
7. A dragon at step 7 or higher: 9.3% of phase three, first tank deaths there 6 of 37.
8. Tail Lash 0.35 a minute, over its old limit of 0.16: a stun, no death by it found.
9. A death knight standing in as the Ember tank dies to Embers. The heals ahead count no Ember.
10. `rs halion stand` costs the ranged 83 s of casting a pull. For `raid-positions`.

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
| 14 | other tanks and healers off a waking dragon; walks round his mouth; out of a patch under beams; a melee more inside | not pulled yet |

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
- Dealers held off longer after 50%: with the taunt ready 0 of 10 died whom he turned on; mages hit for 100 to 167k at once, no short wait covers it (round 14).
- Externals never held back while his own button is ready: saves at most 3 of 28 (round 14).

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers.** 4: tanks and healers 2 and 5
(25N), 2 and 2 (10N), 3 and 5 (25H), 2 and 3 (10H). 10: Heroism, at the pull since **464**'s proposal 5 replaced 449. 15: Death Grip, the
druids' shift and the cooldown hold. `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: **432 c**, a player a dragon
turns on after his tank died runs to the tank's place until another tank taunts him. **439**, the five changes of round
4; the bots' default talents never change; the Ember tank goes in for phase two only if the first tank there still dies with the five built (6 of 30
now, all in raids already below 20: not met). **464**, the second study's five proposals, all built. **442**: what only this boss needs stays in his folder. **458**: the raid countdown at the pull, on by default since `b2f0af436`. **Lay on Hands stays exactly as it is** ("Let's wait for now, I don't think Lay on Hands is a make or break change").

**Open questions**

- B: the paladin outside and the warrior inside? Outside warriors died 11 times in 52 min, inside paladins never. By the rates of all designs the swap
  gives 12 holder deaths in 100 min for 21. Few deaths behind it; proposed as a test of its own once round 14 is judged.

Answered: **471**, one melee more inside from 50% on, yes. Heroism later in the fight is not built: death takes the debuff off.

**Ideas, no source or not tested.** A potion before the pull through `Playerbots.RaidPrePull`: about 2 s (guess).

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save. What an Ember's health costs a real raid: a 25H log or video from an add tank.

## Round 14

**Read.** The 60 pulls of round 13 at 25H, the brief and the analyst's report. Round 13 stays whole, its table is in the history.

**1. One melee more inside from 50% on** (471). `DamageInside` 0.41 for 25H: 7 inside, 10 outside, dealt at 50%. The next by rank is a melee in every design (A,
B a rogue; C its cat or a rogue). The single melee sent in at 6:15 is gone with it.

**2. Other tanks and healers leave a waking dragon to his tank.** In the first 20 s another tank took Halion off his tank in 8 pulls at the pull (Icy Touch as the opener
ends, 2.4 s) and in 22 of 58 at 50%, a healer in 10 at 50% (the Discipline priest's shield, Renew and Penance ahead). His tank taunts him back, and is then without a taunt when
a mage crits:

| A dealer pulled him at 50% | Cases | Killed |
|---|---|---|
| taunt ready | 10 | 0 |
| taunt spent in the 8 s before | 13 | 9 |

With one of the raid killed by a swing there 2 of 10 pulls were won, else 20 of 48. C lost two pulls (24 dead) in the opening this way. Now the other tanks hold
off a dragon for 12 s after he wakes, while his tank lives, and the healers outside for 2.5 s at 50%, below 80% health excepted. Cost: 64k a spare tank, 0.2% of him at most.
Not covered: heals on a forecast hit still go, and a Renew cast up to 3 s before 50% ticks on. In 3 of the 10 pulls the priest's shield was such an answer.

**3. No walk past his mouth.** 24 of the 43 Cleave deaths under a tank were on a walk to a place. In two pulls 6 and 5 came out of the exit portal and went straight to the
ball on the other flank, 8 to 10 yd from the tank. Walks to a place, a portal or a carrier's slot now go round a 13 yd circle about the tank, or his stand-in, who holds him. Replay of 60
pulls: 4.3 s a pull in Cleave's reach before, none after, 0.9 s more walking a pull. A meteor's crossing stays straight, and inside nothing changes from 6 s before a volley.

**4. Out of the patch under beams.** A carrier drops his patch, a volley is due, and the rule "hold your own gap" held him in the fire: 29 of 304 stays of 4 ticks or more, 17
dead. Now he takes the nearest clear spot that no beam reaches on the way, not nearer the mouth. Simulated from 516 starts in a patch of 9 yd: over 3 s in the fire
in 82, 468 before, no beam within 2.9 yd. The reason to walk: 9k a tick, once a second.

**The reader.** Rows for all four. A tank dead again within 5 s of his last death counts once (28 bursts, 34 before).

**Not mended.** His tank's burst: no one thing found, see State. The rest of the Cleave deaths come as he turns.

**The analyst's report, checked.** Wrong: "he is free to others 2 s after a tank holds him" as the cause of the deaths at 50% and of C's opening (the other tanks
and the spent taunt are); "C's death knight inside is likely its shortfall" (deaths 10, 11 and 10). Right: C is not too slow.

**Places:** none new. **Shared code:** none.

**Next 60 pulls at 25H must show** (`--ahead --window`)

| Change | Figure | Round 13 | Must show | Back if |
|---|---|---|---|---|
| 1 | dealers stopped for corporeality | 73 s | 55 s | over 81 s, or over 20 s inside |
| 1 | step 7 or higher in phase three | 9.3% | 7% | over 10% |
| 1 | Tail Lash inside | 0.35 a minute | the same | over 0.6 |
| 2 | another tank took him, first 20 s: pull, 50% | 8; 22 of 58 | 2; 4 | 8 or 22 |
| 2 | killed by his swings in the 20 s after 50% | 11 | 3 | 11 |
| 2 | outside tank dead within 25 s after 50% | 2 of 58 | the same | over 1 in 10: the healers' 2.5 s go, the tanks' 12 s stay |
| 3 | Cleave deaths under a tank; on a walk | 43; 24 | 20; 5 | 43 or 20 |
| 3 | ranged casting lost to `rs halion stand` | 83 s | the same | over 95 s |
| 4 | stays of 4 ticks or more; dead there | 29; 17 | 8; 8 | 29 or 17 |
| 4 | beams hit | 0.03 a minute | the same | over 0.07 |
| all | 25N | 30 of 30 | the same | under 28 |
| none | tank dead in one burst before 8:00 | 26 | 15 | no limit, watched |

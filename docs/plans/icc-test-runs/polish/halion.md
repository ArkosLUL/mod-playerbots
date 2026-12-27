# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Newest pulls read: `b57adc3b1`, round 11, 60 at 25H and 30 at 25N (window 255, no countdown): 3 kills of 60, worse than round 10 (11 of
60). Round 12 is built and not pulled.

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

**The race at 25H.** A raid of round 10 that lost nobody would have killed him at 7:46 (A), 8:02 (B) or 8:03 (C). 75% at 1:58 and 1:59, 50% at
3:56 and 3:57 (windows 250, 251); round 11 stood at 2:16 and 3:58. The countdown before the pull (now on in every window) is worth 0.9% of his
health at 1:00 and 75% 3 to 6 s sooner.

**Open failures, ranked by cost (25H, 60 pulls of round 11)**

1. An Inferno late on Halion's tank: 41 of 205 waves, 236 of 340 Inferno deaths. Round 13, read apart. Not the raid's area damage: with
   that held back it came late as often.
2. The clock, see above. Round 12.
3. Inside tanks dead in phase three (2.77 raid deaths a minute with 20 up). Round 12, proposal 4, helps a little.
4. A dragon at step 7 or higher: 8.7% of phase three, 5 of 37 first tank deaths. Round 11's rule stays.
5. Healers with Consumption: 11% dead.
6. Cleave through the clump: 19 and 18 dead in 30 pulls (round 10).
7. Holy paladin killed by his Sacrifice: 6 of 137. Dusk Shroud 12 and 8 dead with 20 up.
8. `rs halion stand` costs the ranged 87 s of casting a pull (141). For `raid-positions`.
9. Two of 210 waves found both hunters 37 yd or more off: no Misdirected shot.
10. 25N: Halion turned on a warlock for one Cleave, eight ranged dead (724_62, 1 of 30). They stood right, 96-123° off his mouth. Most
    likely threat (guess).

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
| 11 | outside dealers balance; next tank at the portal; healer heals himself; hunters step aside | stay: step 7 or higher 8.7% (15.1), 5.9 s (8.1), 11% dead (15) |
| 11 | area spells held off a fresh Inferno; first tank stands | out in 12: 1.4M less damage by 1:45, Infernos late as often |
| 12 | melee stay on Halion, area damage on the pile; last waves left to the Ember tank, one melee more inside; Light inside | not pulled |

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
- No area spell near a fresh Inferno: 20% late (17%), he had 2% more health at 1:45 (round 11, 60 pulls).
- The first tank stands from his taunt until Halion rests: 0 of 60 off home past 12 s, 1 of 90 without it, for 0.06 to 0.09M of damage.
- Healers dispelled from 70% under Freedom: 10% of all carriers dead, 6% before (round 6).

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers.** 4: tanks and healers 2 and 5
(25N), 2 and 2 (10N), 3 and 5 (25H), 2 and 3 (10H). 10: Heroism in phase three, one per realm, 25H too again (449). 15: Death Grip, the
druids' shift and the cooldown hold. `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: **432 c**, a player a dragon
turns on after his tank died runs to the tank's place until another tank taunts him. **439**, the five changes of round
4; the bots' default talents never change; Heroism early in phase one was tried (rounds 7 and 8) and taken out; the Ember tank goes in for phase two only if the first tank there still dies with the five built (6 of 30
now, all in raids already below 20: not met). **464**, the second study's proposals 1 to 4 now, 5 (Heroism at the pull) once a window
shows 75% at about 1:47; until then 449 holds. **442**: what only this boss needs stays in his folder. **458**: the raid countdown at the pull, on by default since `b2f0af436`. **Lay on Hands stays exactly as it is** ("Let's wait for now, I don't think Lay on Hands is a make or break change").

**Open questions**

- **The clock.** His health stays at 1.3 (464). If raids that lose nobody still miss 8:00 after round 12, back to the user with the numbers.

**Ideas, no source or not tested.** Melee stop on Halion from 77% while the third meteor's Inferno lives: all go in about 12 s sooner.
A damage stop, so it needs a plan. A potion before the pull through `Playerbots.RaidPrePull`: about 2 s (guess).

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save. What an Ember's health costs a real raid: a 25H log or video from an add tank.

## Round 12

**Read.** The 60 pulls of round 11, the 90 before them with a trace, the combat logs of 180, the plan `plans/halion-r12-build.md` and the second study
(`docs/plans/halion-breakthrough-study/`).

**Verdict on round 11** (its table is in the history)

| Change | Aim | Out | Measured | Verdict |
|---|---|---|---|---|
| 1 Inferno left alone until held | 6% late | held under 85% | 20% late, held 87% | hold out, the hunters' step aside stays |
| 2 dealers balance the dragons | step 7+ 5% | 10%; 12; 60 s | 8.7%; 5 of 37; 54 s | stays |
| 3 next tank at the portal | 5.5 s | over 10 dead | 5.9 s; 8 | stays |
| 4 healer heals himself | 7% dead | 15% | 11% | stays |
| 5 first tank stands | 50% 3:56 | 3:57 | 3:58 | out |

**Part A, the lost damage** (`692f790f5`, `c355a2787`). The hold is the cause: Embers and Inferno of the first wave took 1165k a second at 0:30 to 0:40 in round
10 and 930k in 11, Seed of Corruption, Blizzard, Mind Sear, Hurricane and Consecration missing at the wave's start. It goes whole; a shorter one
had nothing to show for its cost. Soulshatter keeps its exception, the Ember tank's own multiplier reads the same list. The first tank's stand cost
0.06 to 0.09M, not 0.20M: 32 of the 120 earlier pulls had the countdown. It repaired 1 pull in 90, so it goes too.

**Part B**, one commit each, by the study's proposal numbers

- **1** *Melee stay on Halion while Embers are up* (`4ee7e7cb1`). They had him as target for 8% of a wave's life. The class's area rows count enemies round the
  target, and Embers stand 12 yd from his middle, so Halion's own rows start the class spells from three awake Embers within 8 yd of the bot. At step 4 or lower in phase
  three, or held back, they take Embers as before, so round 11's rule keeps its fillers.
- **3** *The last waves are the Ember tank's* (`a708c3c78`). A wave seen from 6:15 on, the one nearest 6:35. The study's 6:42 and 7:22 are no fixed waves: landings spread
  evenly over 5:40 to 8:00. Replay: 7 s sooner, 23 of 28 make it. One melee goes inside for good.
- **4** *One retribution paladin judges Light inside* (`7bfa17bf6`).

*Reader*: `stay_row`, seven lines at the end of `--ahead`; `hal.left`. All `src/` changes are in Halion's folder. Walks: one more melee through the portal,
in a calm gap. **Places:** none new.

**Next pulls must show** (60 at 25H, 30 at 25N, countdown on in all, `--ahead --window`). The two columns before round 11: 32 pulls with it, 58 without

| Change | Its own figure | Counted / not | Round 11 | Must show | Back if |
|---|---|---|---|---|---|
| A | his health at 1:00, 1:45, 4:00 | 86.3, 76.8, 48.4 / 87.0, 77.7, 48.1% | 87.9, 79.4, 49.5% | the counted column or less | no return: these are reverts |
| A | Halion on a healer or dealer, first 10 s | 0.0 / 0.2 s a pull | 0.2 s | 0.2 s | over 0.4 s |
| 2 countdown | health at 0:20 | 94.6 / 95.6% | 95.8% | under 95% | the same line |
| 1 | melee on Halion while Embers live | 9 / 7% | 8% | 80% | none |
| 1 | damage on Embers by those with another target, a wave | 1119 / 1247k | 1425k | no less than 1250k | under 1100k |
| 1 | an Ember over 35 s before 75%; over 8 alive at 75% | 2 of 32, 1 of 58; 0 | 6 of 60; 0 | the same | over 6 in 60; any |
| 1 | 75% | 1:56 / 1:59 | 2:16 | 1:52 | later than 1:56 |
| 3 | his pace a living dealer, 7:20 on against 6:00 to 6:40 | +4 / +4% | +9% (n 9) | +10% | none |
| 3 | Ember tank dead from 6:35 with 20 up | 2 of 32, 5 of 55 | 6 of 57 | the same | over 1 in 10 |
| 4 | Light on the inside dragon, phase three | 6 / 5% | 7% | 90% | none |
| all | living dealers stopped for corporeality | 11 s | 54 s | 54 s | over 60 s |
| all | 25N | 59 of 60, 4:30 | 29 of 30, 4:34 | the same | under 28, or after 4:40 |

**If the sum is worse**, they go out in this order: 3 when its own two figures fail (it only acts after 6:15), then 1 (health at 1:45 and 75% are its own once part A is back at
the counted column at 0:20, before the first Embers), 4 last, it costs one judgement. Part A doesn't come back.

**The Ember tank's limit is close already** (6 of 57). Judge it against that, not against zero.

**Seen, not built.** Embers stand over 15 yd from the Inferno for only 44 to 59% of their life in phase one. With 7 or fewer alive and one realm empty he heals
0.2% a second.

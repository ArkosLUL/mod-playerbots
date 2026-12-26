# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Rewritten in round 7. Newest pulls read: round 6's build `be4cc1a46`, 30 at 25H (window 234).

**Fight model.** Phase one outside to 75%, phase two in the twilight realm to 50%, then both realms at once; berserk
after 8 min. Outside a meteor every 40 s with four arms of flame, on 25H with an Inferno and up to 12 Embers. Combustion
outside and Consumption inside mark a player who carries the blast out of the raid. Inside, one beam on normal and two
on heroic turn through the middle every 29 s from 21-23 s after 75%, whoever is inside; 42-48k every 0.3 s on heroic.
**A normal raid dies in the dragon's mouth**, once he turns away from his tank. **A heroic raid dies in phase three: the nine
raiders inside lose about 1k a second more than they are healed for, and outside a loose Inferno burns the ball.** Every heroic swing, Cleave and breath is
22-39k, and two or three come within 2-4 s.

**Status per composition**

| | Newest build pulled | Valid pulls | Result |
|---|---|---|---|
| 25N A, B, C | `be4cc1a46` | 10, 10, 10 | 30 of 30 kills, 4:53 |
| 25H A, B, C | `be4cc1a46` | 10, 10, 10 | 2 kills (A, 8:00 and 8:14), best wipe 3.3% |
| 10N, 10H | none | 0 | never pulled |

**The race at 25H.** Carried on from the pace with 23 up, he would die at 8:05 to 8:10 (A, C) and 8:35 (B); the Berserk comes at 8:00. The
sixth death comes at 5:37 to 5:48 with 27 to 30% left. 3 of 30 pulls had 20 up at 7:30, with 8, 7 and 3% left.

**Open failures, ranked by cost (25H, `be4cc1a46`, deaths with 20 up)**

1. A loose Inferno in phase three: 103 dead in 13 waves. Round 7.
2. The inside bleeds out under Dusk Shroud: 60, raids break from 5:15. Round 7.
3. A dragon's mouth inside, 42, and Consumption patches, 30, many on people already low. Round 7's heals first.
4. Outside, cones, swings and Meteor together: 38.
5. B is 10 to 20 s too slow even clean (a guess). Only his health modifier would answer that, and it stays.
6. `rs halion stand` costs the ranged 133 s of casting a pull, 99% of its walks needed by nothing. For `raid-positions`.
7. Melee inside in his front half: 27 to 31% of the time (aim 20%). For `raid-positions`.
8. The inside tank went in without an external in 7 of 30 (`f7be4cbe4`). No cost measured, not traced.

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
| 7 | group heals inside, loose Inferno burned, Ember tank spares it, Innervate, Heroism at the pull | next build |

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
- Healers dispelled from 70% under Freedom: 10% of all carriers dead, 6% before (round 6).

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers.** 4: tanks and healers 2 and 5
(25N), 2 and 2 (10N), 3 and 5 (25H), 2 and 3 (10H). 10: Heroism in phase three, one per realm; on 25H 439 moves it to the pull, its condition met in round 7. 15: Death Grip, the
druids' shift and the cooldown hold. `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: **432 c**, a player a dragon
turns on after his tank died runs to the tank's place until another tank taunts him. **439**, the five changes of round
4; the bots' default talents never change; Heroism early in phase one once clean pulls run out of time, before
anything about his health; the Ember tank goes in for phase two only if the first tank there still dies with the five built (2 of 29
now). **Lay on Hands stays exactly as it is** ("Let's wait for now, I don't think Lay on Hands is a make or break change").

**No open question.** If raids live after round 7 and still miss by seconds, his 1.3 health modifier is the question after it.

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save.

## Round 7

**Read.** The 30 pulls at 25H of round 6's build `be4cc1a46` (window 234), and the plan `plans/halion-r7-tactics.md`, its counts run
again where a change stands on them. 2 kills (A, 8:00 and 8:14), best wipe 3.3%; 25N 30 of 30 at 4:53.

**Verdict on round 6**

| Change | Figure | Before | Aim | Now | Verdict |
|---|---|---|---|---|---|
| 1 swings on Halion | sets off from a standing tank, a minute | 3.5 | under 0.5 | **0.0** | stays |
| 2-4 brake, Misdirection split, lead | Halion on no tank after 50%, s a minute | 1.21 | 0.1 | **0.18** | stay |
| 2 | Infernos on the tank 80% of their time, phase 3 | 70% | 80% | **81%** | stays |
| 1, 2 | the same, phase 1 | 84% | 80%, out under 75 | **73%** | back-out met, stays: 39 waves got away there and killed 7 in all. Judged by phase three only from now on |
| 5 carriers | dead within 4 s | 6% | 4%, out over 8 | **10%** | back-out met: **the 70% goes**, change 5 |
| | held over 8 s | 11% | 4% | 7% | |
| 6, 7 | flank change under a meteor, Consumption outside | 1, 1 | none | not counted again | stay |

**Raid deaths did not rise.** The reader's 2.17 a minute (1.47) counts until the first tank dies after 75%, and tanks live longer now.
With 20 up the plan counts 1.64 a minute, 2.00 in window 231, and 4.0 in phase three, 6.6 before (the reader's new line: 1.57 and
4.03). Outside, cones, swings and Meteor fell from 116 dead to 38. Inside, Dusk Shroud rose from 12 to 60, patches from 19 to 30, the
mouth from 8 to 42.

**What breaks a raid.** Of 24 that reached phase three with 20 up, 11 bled out inside, 9 broke on a loose Inferno. **439's condition for
Heroism at the pull is met:** 3 pulls had 20 up at 7:30 (none in window 231), with 8, 7 and 3% left: a wipe at 3.3%, kills at 8:14 and
8:00.

**Changed, each its own commit. 1 and 4 run at every size (the class nodes know no realm anywhere, decision 30), 2 and 3 are
about adds only 25H has, 5 is heroic, 6 is 25H only (439)**

1. *Group heals inside in phase three* (`62d2a23a7`). Priest, shaman and druid heal less there than in phase two. The class trigger
   does open, but the class heals go to `party member to heal`, which knows no realm: while the lowest stands outside, no group heal
   can be cast and `rs halion realm heal` gives single heals. Now two nodes of Halion's own, with their own count and target. The
   shaman's sits above the class node for Mana Tide, so under 40% mana it casts the totem itself. Waiting for the class node would have
   held Chain Heal back while the other heals beat the totem: 449 s in 26 pulls with three hurt inside, up to 64 s in one.
2. *A loose Inferno burns* (`354b06c21`). 3.7 of 9.4 ranged shot at it, 8.8 of 9.6 on the tank: the brake compared them with its victim,
   and each time it left the tank the 14 s wait came back.
3. *The Ember tank spares it* (`994cda830`). Bears took it with Maul, Mangle and Swipe in 3 waves, 36 dead. `IsRaidAreaDamage` doesn't
   know Maul: its second target comes from the glyph, Mangle's from Berserk. Chain targets are now counted with the bot's own spell
   mods, which covers Heart Strike and Hammer of the Righteous too.
4. *Innervate* (`14461ec49`) to the emptiest healer of the restoration druid's realm. Moonkins and cats keep their class nodes; cats
   already gave the shaman 12.
5. *A healer is dispelled from 90% again, Freedom or not* (`4d4e4c206`).
6. *Heroism at the pull* (the round's last commit, can go out alone): one shaman, once a tank has held Halion for 5 s. None is left for
   phase three.

New walking: none.

**Next pulls must show** (25H, all in `--ahead --window`)

| Change | Figure | Now | Must show | Back if |
|---|---|---|---|---|
| 1 | Circle of Healing and Chain Heal a minute inside | 2.2 and 6.5 | 5 and 12 | |
| 1 | dead by Dusk Shroud with 20 up | 65 | 20 | |
| 1 | first to die inside after 50% is the tank | 4 of 27 | the same | over 9 of 30 |
| 2, 3 | Infernos of phase three on the tank 80% of their time | 81% | 90% | |
| 2, 3 | waves that killed three or more | 11 of 73 | 3 | |
| 2 | a loose one lives, median | 38 s | 20 s | over 30 s |
| 3 | healers killed by Embers with 20 up | 0 | 0 | more than now |
| 4 | the shaman's mana 2 min after 50% | 15% | 30% | the druid under 15% with 20 up in more than 3 pulls |
| 5 | carriers dead within 4 s; held over 8 s | 10%; 7% | 6% | over 12% held |
| 6 | 75% at a median | 2:04.5 | 1:55 | under 5 s gained, or Halion on no tank in the first minute above 0.2 s a pull |
| all | 25N | 30 of 30 | 30 of 30 | below 8 of 10 a design |

**Not in the plan, not traced:** Divine Hymn and Tranquility are mostly spent by 4:15, raids break from 5:15; no source shows when
real raids use them.

**Places.** None new.

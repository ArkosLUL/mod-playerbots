# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Rewritten in round 6. Newest pulls read: round 5's build `f7be4cbe4`, 30 at 25H (window 231).

**Fight model.** Phase one outside to 75%, phase two in the twilight realm to 50%, then both realms at once; berserk
after 8 min. Outside a meteor every 40 s with four arms of flame, on 25H with an Inferno and up to 12 Embers. Combustion
outside and Consumption inside mark a player who carries the blast out of the raid. Inside, one beam on normal and two
on heroic turn through the middle every 29 s from 21-23 s after 75%, whoever is inside; 42-48k every 0.3 s on heroic.
**A normal raid dies in the dragon's mouth**, once he turns away from his tank. **A heroic raid dies in phase three, to
his mouth on somebody who is no tank, to the Inferno and to meteors outside.** Every heroic swing, Cleave and breath is
22-39k, and two or three come within 2-4 s.

**Status per composition**

| | Newest build pulled | Valid pulls | Result |
|---|---|---|---|
| 25N A, B, C | `f7be4cbe4` | 10, 10, 10 | 30 of 30 kills, 4:43 |
| 25H A, B, C | `f7be4cbe4` | 10, 10, 10 | no kill, best 11% left (A) |
| 10N, 10H | none | 0 | never pulled |

**The race at 25H.** No phase is slow while the raid lives (`79cf53b7c`: 0.246% of his health a second in phase two, 0.248% in
the first 40 s of phase three with 23 up). At the pace before the sixth death he would die at 7:57 (A), 8:39 (B) and 8:00
(C); the berserk comes at 8:00. But no pull gets there clean: none of 30 had 20 alive at 7:30 (`f7be4cbe4`), 22 still ran with a
median 6 up. 50% is reached with 24 or 25 up in 25 pulls, at 4:03 or so.

**Open failures, ranked by cost (25H, `f7be4cbe4`, deaths with 20 up, 312 in all)**

1. His cones and swings while he is on a player who is no tank: 68. Round 6.
2. His cones after he circled his tank on the Inferno: 47, 32 in phase one. Round 6.
3. Meteor Strike: 40. 9 by a change of flank under one, about 9 after he had circled (round 6), 5 by a Tail Lash stun; 11 flame deaths in
   phase three not traced.
4. The Inferno's Blazing Aura and swings: 47. It leaves the tank in 3 of 10 waves of phase three.
5. His mouth on others while his tank has him: 26.
6. Consumption: 20 by patches, 16 of them from three near the middle. Carriers held late: round 6.
7. A loose Inferno isn't brought back: it stands over 18 yd from the tank, can't be taunted, and only Misdirection moves
   it.
8. `rs halion stand` costs the ranged 139 s of casting a pull, 98% of its walks needed by nothing. For `raid-positions`.
9. Melee inside in his front half: 28 to 30% of the time (aim 20%).
10. The inside tank goes in without an external in 7 of 30. No cost measured, not traced.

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
| 5 | tank on the Inferno | holds it (84, 70%), but his swings there made Halion circle: changed in 6 |
| 5 | hunters keep Misdirection at 50% | opened the handover: one hunter gives it again since 6 |
| 5 | carriers healed first; burn | fewer die, waits too long: changed in 6; burn never judged |
| 6 | swings on Halion, brake against the realm's tank, Misdirection split, Freedom gate, no flip under a meteor | next build |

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

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers.** 4: tanks and healers 2 and 5
(25N), 2 and 2 (10N), 3 and 5 (25H), 2 and 3 (10H). 10: Heroism in phase three, one per realm. 15: Death Grip, the
druids' shift and the cooldown hold. `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: **432 c**, a player a dragon
turns on after his tank died runs to the tank's place until another tank taunts him. **439**, the five changes of round
4; the bots' default talents never change; Heroism early in phase one waits until clean pulls run out of time and comes
before his health; the Ember tank goes in for phase two only if the first tank there still dies with the five built (1 of 30
now). **Lay on Hands stays exactly as it is** ("Let's wait for now, I don't think Lay on Hands is a make or break change").

**No open question.** 25H Heroism at the pull stays out (439): no clean pull has run out of time. Counted again each round as the pulls
with 20 alive at 7:30; if they would miss 8:00, `95040290c` holds the code. Without it for phase three little is lost: the 40 s with
it dealt no more than the next 40. If raids live and still miss by seconds, his 1.3 health modifier is the question after it.

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save.

## Round 6

**Read.** The 30 pulls at 25H of round 5's build `f7be4cbe4` (window 231) against round 4's `79cf53b7c`; an analyst's report,
its counts run again where a change stands on them.

**Verdict on round 5**

| Change | Figure | Before | Aim | Now | Verdict |
|---|---|---|---|---|---|
| 1 Inferno | on the tank 80% of their time, phase 1, 3 | 71, 49% | 80% | **84, 70%** | stays, its swings go back to Halion |
| | Halion on no tank after 50%, s a pull (a minute) | 0.1 (0.08) | under 1 | **1.4 (1.21)** | back-out met: two causes below, neither the Inferno itself |
| 2 way in | dead by his mouth within 4 s of going in, a pull | 1.4 | 0.3 | **0.1** | stays |
| 3 last moment | tank in later than 20 s | 6 of 30 | none | 3 of 30 | stays; outside dead in phase two 1 of 30 |
| 4 carriers | dead within 4 s of the dispel | 10% | 4% | 6% | stays, gate changed |
| | held over 8 s | 1% | under 10% | **11%** | back-out met: the rule's own waiting, below |
| 5 burn | alive 30 s into it, from 18 up | 6, 14, 8 | 18 | no pull began it with 18 | not judged |
| all | 25N | 30 of 30 | 24 | 30 of 30 | |

- **Outside tank dead within 25 s after 50%, 5 of 29** (0 of 26): no one rule. One pull at the Berserk, one died at +0.3 s
  still in an add fight, one was short of outside healers, two had a loose dragon.
- **Deaths by anything but a mouth, 6.1 a pull:** fewer than round 4's 7.8; the 2.6 was the reader's old text, now corrected.
  A minute of phase three has 3.43, 3.51 before.
- Per design they lose alike: 0 of 10 each, sixth death at 5:05 (A), 4:30 (B), 5:12 (C). A is named weakest by a tie.

**Heroism at the pull stays out.** None of the 30 had 20 alive at 7:30; 22 still ran, with a median 6 and at most 15 alive, at best
11% left. 439's condition, clean pulls that run out of time, isn't met.

**Picked and changed** (how each works: `docs/raids/ruby-sanctum/halion.md`)

1. *Halion circles his own tank.* The core moves a creature round its victim once something else hits that victim too, unless
   the victim's melee target is that creature. Round 5 put the tank's swings on the Inferno: with the tank standing, Halion set off
   79 times in phase one, 6.8 a minute, against 0.02 with the swings on him. Led home again, he swept his cones through
   the raid: 32 dead in phase one (none before), 47 in all with 20 up. He also slept through phase two up to 13 yd off home (2.7 at
   most before), so the tank led him in the first 3 s after 50% in 5 pulls, and he got loose in all 5. **Now the
   tank's abilities stay on the Inferno and his swings on Halion.** It costs a paladin up to a third of his damage on it.
2. *No Misdirection at 50%.* 28 casts on the outside tank in 19 pulls became 1 in 28; loose in the first 20 s went from 1.4 to 22.9 s.
   **Now one hunter keeps his for the Inferno, the other gives it to Halion's tank.**
3. *The brake let go when it was needed.* It compared with the dragon's victim only if that was a tank. In 724_2, 724_18 and
   724_26 almost every hold went to `none` within 0.2 s of him turning on a caster; he then went through three to six players until the next
   taunt, 8 s later. The same after a tank came back by Soulstone, with no threat (724_10, 724_13, 724_18). **Now it
   compares with the realm's living tank.** On every size.
4. *Raid damage opened during the lead after 50%*, when the tank makes no threat. **From 50% on, the 2 s count from its end**, 5 s after
   his first victim at the latest.
5. *Carriers held late.* Of 26, 9 (8 healers) never reached the gate alone, 8 did but each dip began the 1.5 s wait for Freedom
   anew. Freedom decides who lives: healers dispelled at 70-90%, both builds, died in 0 of 13 with it and 6 of 23 without. **Now
   the wait runs once, and a healer goes from 70% under Freedom**, still from 90% without.
6. *The ball changed sides under a falling meteor* for a late Combustion (724_12, 9 dead; 1 of 145 meteors). **It waits for the impact.**
7. *A Consumption taken outside* (724_26, 8 dead by its patch in the ball): it landed 0.1 s after the bot had used the portal, and nobody
   tracked it there. **It is now carried out like a Combustion.**

Reader: `--ahead` counts how often he circles and his loose seconds a minute; the guide's opening check passes at 0.5 s, two
snapshots, which was all that failed in 7 pulls.

New walking: none, the first change removes some.

**Next pulls must show** (25H, all in `--ahead --window`)

| Change | Figure | Now | Must show | Back if |
|---|---|---|---|---|
| 1 | Halion sets off while his tank stands, an Inferno on that tank | 3.5 a minute (0.3 in round 4) | under 0.5 | over 2: the swings don't stay on him |
| 1 | Infernos on the tank 80% of their time, phase 1, 3 | 84, 70% | 80% | under 75 or 55%: his threat there is too low |
| 1 | dead by his cones in phase one, with 20 up | 32 | under 5 | |
| 2-4 | Halion on no tank after 50%, a minute | 1.21 s | 0.1 s | over 0.8 |
| 2 | first Inferno of phase three on the tank | 70% | 80% | under 55%: give both Misdirections back to it |
| 3, 4 | his health lost a second in the first 40 s of phase three, 23 up | 0.248% (round 4) | the same | under 0.22% |
| 5 | carriers held over 8 s; dead within 4 s | 11%; 6% | 4%; 4% | dead over 8% |
| 6, 7 | flank changes under a meteor; Consumption outside untracked | 1; 1 | none | |
| all | 25N | 30 of 30 | 8 of 10 a design | below that |

**Not traced:** the inside tank went in without an external in 7 of 30 (0 before), none of them died within 15 s; 11 flame deaths in
phase three; Tail Lash stunning a crossing under a meteor (724_23, 5 dead).

**Places.** None new.

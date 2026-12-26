# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Rewritten in round 5. Newest pulls read: round 4's build `79cf53b7c`, 30 at 25H (window 228).

**Fight model.** Phase one outside to 75%, phase two in the twilight realm to 50%, then both realms at once; berserk
after 8 min. Outside a meteor every 40 s with four arms of flame, on 25H with an Inferno and up to 12 Embers. Combustion
outside and Consumption inside mark a player who carries the blast out of the raid. Inside, one beam on normal and two
on heroic turn through the middle every 29 s from 21-23 s after 75%, whoever is inside; 42-48k every 0.3 s on heroic.
**A normal raid dies in the dragon's mouth**, once he turns away from his tank. **A heroic raid with living tanks dies in
phase three, outside to a loose Inferno and inside once a healer is gone.** Every heroic swing, Cleave and breath is
22-39k, and two or three come within 2-4 s.

**Status per composition**

| | Newest build pulled | Valid pulls | Result |
|---|---|---|---|
| 25N A, B, C | `79cf53b7c` | 10, 10, 10 | 30 of 30 kills, as on round 3's build |
| 25H A, B, C | `79cf53b7c` | 10, 10, 10 | no kill, best 10-14% left |
| 10N, 10H | none | 0 | never pulled |

**The race at 25H** (`79cf53b7c`). No phase is slow while the raid lives: 227k damage a second in phase one, 187k on him in
phase two, 228k in phase three (134k on him, 94k into adds). In health lost a second with 23 up: 0.246% in phase two (0.129%
with 21 or fewer), 0.248% in the first 40 s of phase three, 0.176% after. The 13 pulls with 23 up long enough point at a kill at
8:27 (median, 7:51 to 10:16), 27 s past the berserk. But no pull gets there clean: all 30 were below 20 alive by 7:35, 11 of
them in phase two.

**Open failures, ranked by cost (25H, `79cf53b7c`)**

1. The Inferno of phase three leaves Halion's tank: 21 of 41 did, they killed 134 and broke 10 of 18 pulls. Round 5.
2. Dead by his mouth within 4 s of going in at 75%: 41 in 12 pulls, 5 to 7 at once in five. Round 5.
3. Consumption carriers dispelled too weak for their own patch: 22 of 221, 13 of them healers. Round 5.
4. The raid sits out the first volley: 6 of 30 pulls went in after 30 s, the adds done 10 to 15 s after 75%. Round 5.
5. The burn at 7:20 beside a living Inferno: 23, 21 and 19 alive became 14, 8 and 6 in 30 s. Round 5.
6. A loose Inferno isn't brought back: he stands over 18 yd from the tank, can't be taunted, and only Misdirection moves
   him. On the Ember tank in the ball he killed 64 (4 Infernos), and that tank never targeted him: area damage did it.
7. `rs halion stand` costs the ranged 116 s of casting a pull, 98% of its walks needed by nothing. For `raid-positions`.
8. Melee inside in his front half: 30% of the time (aim 20%).
9. In one pull each, not explained: the inside tank lost him to a melee, and one Cleave killed eight at 2:35.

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
| 5 | tank on the Inferno, arrival on the clump's side, last moment at 75%, carriers healed first, burn | next build |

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
- The raid's brake on an Inferno measured against Halion's tank wherever it stands: a loose one is out of his reach, so
  everybody above him would stop and it would burn the ball for longer (round 5, from the recorded places).

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers.** 4: tanks and healers 2 and 5
(25N), 2 and 2 (10N), 3 and 5 (25H), 2 and 3 (10H). 10: Heroism in phase three, one per realm. 15: Death Grip, the
druids' shift and the cooldown hold. `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: **432 c**, a player a dragon
turns on after his tank died runs to the tank's place until another tank taunts him. **439**, the five changes of round
4; the bots' default talents never change; Heroism early in phase one waits until clean pulls run out of time and comes
before his health; the Ember tank goes in for phase two only if the first tank there still dies with the five built (4 of 30
now). **Lay on Hands stays exactly as it is** ("Let's wait for now, I don't think Lay on Hands is a make or break change").

**Open question for the user.** 25H Heroism at the pull now? 439 lets it wait until clean pulls run out of time, and none has: all
30 had lost too many by 7:35. For it: at the pace of 23 alive he dies at 8:27, and it may put him under 75% before the third
meteor (1:44, he is at 78.0%) in 12 of 30 pulls if worth 20% more damage, in 19 if worth 25% (Estimate), one wave of adds fewer. Against
it: none is left for phase three, where the 40 s with it dealt no more than the next 40. Built and taken out: `95040290c` holds the code.
If raids live in round 5's pulls and still miss by seconds, his 1.3 health modifier is the question after it.

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save.

## Round 5

**Read.** The plan `plans/halion-r5-tactics.md`, its counts run again over the 30 parsed pulls of `79cf53b7c`.

**Round 4: every change stays.** By `--ahead --window` (25H; round 3's build `d7d266eda`, 29 pulls; round 4's, 30):

| Figure | Aim | Before 3 | Round 3 | Round 4 |
|---|---|---|---|---|
| a tank dead within 4 s from 60% or more, the raid up | falls | 10 of 31 | 20 of 29 | **5 of 30** |
| first tank inside dead before 50% | 1 in 10 | 12 of 30 | 12 of 29 | **4 of 30** |
| big hit finds the inside tank under 80%, phase 2, 3 | 10% | 25%, 20% | 22%, 23% | **4%, 10%** |
| outside tank dead within 25 s after 50% | 1 in 10 | 3 of 23 | 3 of 21 | **0 of 26** |
| paladin's casts a minute in phase 2 | 25 | 7 | 8 | **42** |
| Beacon, Earth Shield on the inside tank | 90, 80% | 27, 0% | 36, 0% | **95, 93%** |
| cast heal under way at a big hit | rises | 18% | 16% | **63%** |
| healer mana at +60, +120 s | over 34% | 67, 61% | 70, 65% | 73, 62% |
| melee in the front half, phase 2, 3 | 20% | 59, 63% | 68, 61% | 30, 29% |
| beam hits, Tail Lash hits a minute | no more | 0.07, 0.16 | 0.09, 0.48 | 0.03, 0.13 |
| warrior's shout outside, phase 1, 3 | 90% | 70, 20% | 73, 27% | 91, 93% |
| the same inside, phase 2, 3 | 90% | 0, 0% | 0, 0% | 94, 96% |
| raid deaths by anything but a mouth, a pull | under +2 | 2.6 | 2.1 | 7.8 |

A, B, C had 1, 0 and 4 pulls with such a tank death (6, 6, 8 on round 3's build). The last line met its back-out, but
healing isn't the cause: raids now live into phase three (698 big hits on its inside tank, 309 before), and 4.1 of the 5.2
such deaths with 20 up fall there. None of them is the berserk's, the reader stops at half the raid dead.

**Picked and changed** (how each works: `docs/raids/ruby-sanctum/halion.md`)

1. *The Inferno.* The tank hit Halion 79% of the time an Inferno was on him, at 1.1k a second on it instead of 3.2k, because he
   left Halion only when the next there was under 70% of his threat. Now he stays on the Inferno until somebody reaches
   90%, then on Halion until that is under 80%. The raid brakes at 90% of **his** threat while the Inferno is within 15 yd of
   him, its victim too. Both stand in front of him (within 90° of each other in 99% of the samples). Hunters shoot early only under Misdirection and keep it at 50%: in five pulls the first Inferno came
   22 to 27 s later without one, all five broke. Replay of 122 Infernos: lost ones 30 to 0 in phase one, 19 to 2 in three.
2. *The way in.* The raid went in from the ball, 15 yd out: 488 of 627 arrived in his front half. Now, heroic, each waits at
   the portal on the clump's bearing, and nobody but his tank goes in during a breath. Replay against his real Cleaves and
   breaths: hit 61 times as it was, 7 from 6 yd out, 1 from 11.
3. *Last moment.* With the Inferno dead and five Embers left the tank goes in the last 1.5 s before the first volley shuts the
   door. The raid waits at the portal, so 8.5 s before a volley do instead of 9.5: up to 4.5 s behind him, then 4 s to spare for
   whoever already stands at his place there. All six late pulls fit.
4. *Carriers*, heroic: dispelled from 60% health, healers from 90%, or after 8 s. Freedom first, healers first, the nearest
   healer heals him meanwhile.
5. *Burn.* Ranged finish a living Inferno first.

New walking: only the raid's way at 75% from the ball to the far side of the portal, median 25 yd (22 to 26 by role). They walk it
while the tank goes in. Replayed over the 30 pulls, healers come in 2.5 s after him (median, 1.5 before), the others
2.4 to 3.0 s as before; the clump's bearing turns by over 40° meanwhile in 16 pulls, the walk follows it.

**Where the plan was changed.** Its change 4, Heroism at the pull, is out until the user answers (§ State). Ring at 11 yd, not 6, for
the replay above; the portal works from up to 18 yd, so without a rule about the side bots clicked it from the ball on their way. The
brake falls back to the old rule for an Inferno out of the tank's reach or without threat on him. The way in and the carriers' rules run on 10H too. "The Ember tank never targets the Inferno" was already so. Its back-out for the outside in phase two stands on 1 of 30.

**Next pulls must show** (25H, all in `--ahead --window`)

| Change | Figure | Now | Must show | Back if |
|---|---|---|---|---|
| 1 | Infernos on the tank 80% of their time, phase 3 (phase 1) | 49% (71%) | 80% | Halion over 1 s a pull on a non-tank after 50% (0.1) |
| 2 | dead by his mouth within 4 s of going in | 1.4 a pull | 0.3 | |
| 3 | tank in later than 20 s after 75% | 6 of 30 | none | an outside tank or healer dead in phase two in over 2 of 30 (1) |
| 4 | carriers dead within 4 s of the dispel | 10% | 4% | over 1 in 10 held past 8 s (1%), or blasts hit others more |
| 5 | alive 30 s into the burn, from 18 up | 6, 14, 8 | 18 | he loses health slower than before it |
| all | 25N | 30 of 30 | 8 of 10 a design | below that |

**Places** (map 724, height 72.9): a ring 11 yd round the portal, (3156.04, 533.27) give or take the 6 yd Halion is off
home. No new floor needed: the room is probed flat out to 50 yd.

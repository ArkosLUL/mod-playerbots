# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Rewritten in round 4. Newest pulls read: `5f85eeacb` (round 2's build). Round 3 is merged and in no pull yet.

**Fight model.** Phase one outside to 75%, phase two in the twilight realm to 50%, then both realms at once; berserk
after 8 min. Outside a meteor every 40 s with four arms of flame, on 25H with an Inferno and up to 12 Embers. Combustion
outside and Consumption inside mark a player who carries the blast out of the raid. Inside, one beam on normal and two
on heroic turn through the middle every 29 s from 21-23 s after 75%, whoever is inside; 42-48k every 0.3 s on heroic.
**What kills a normal raid is the dragon's mouth**, his Cleave and breath on whole groups once he turns away from his
tank. **A heroic raid dies the same way, and there he gets loose far more often**: by a stray taunt or threat in phase
one, and by the first dead tank inside. Swings of 34-36k (up to 50k), Cleaves of 22-32k and breaths of 25-39k come so
close together that a full tank dies within 2-4 s. Filmed heroic kills take the same hits; their tank is full again when
the next one lands (`docs/plans/halion-video-study/halion-video-study.PLAN.md`).

**Status per composition**

| | Newest build pulled | Valid pulls | Result |
|---|---|---|---|
| 25N A, B, C | `5f85eeacb` | 8, 8, 7 | clean 8, 8, 7, median kill 4:34-4:36 |
| 25H A, B, C | `5f85eeacb` | 34 in all | no kill, best 15% left |
| 10N, 10H | none | 0 | never pulled |

**The race at 25H.** Health lost per second up to the sixth death, median: 0.218% in phase one, 0.216% in phase two,
0.191% in phase three. A kill at the berserk needs 0.208%. The study puts the kill at 8:05 with nobody dead (Estimate),
about 6 s less with the melee off the dragon's mouth. The numbers for the user only count once clean pulls exist.

**Open failures, ranked by cost (25H, `5f85eeacb`)**

1. Tanks die in one burst: median two hits, 74k together, in 1.8 s, a cast heal under way at the first in 1 of 12. First
   tank inside dead before 50% in 12 of 30 pulls. 84 of 114 dead tanks had none of their own buttons left. Round 4.
2. Area shout of the Ember tank turned Halion on the ball: 86 dead, 9 of 22 pulls lost by it. Round 3.
3. The entry at 75%: the first tank alone under a volley, no external, raid stepping out into a breath or a Cleave. In 6
   of 19 entries he was dead within 15 s. Round 3.
4. The opening: Halion on a healer in the first second, melee in his Cleave during the first lead. Round 3.
5. Melee inside stand in the dragon's front half 60% of their time. Round 4.
6. Consumption patches beside the exit portals: 6 and 4 dead in two pulls. Round 3.
7. Phase three loses 12% of the pace. Cause not known, too few pulls got there with the raid alive.
8. A Flame Breath swept over two hunters 36-44 yd out during a lead (once).

**Where the externals go (25H, up to the 6th death).** Pain Suppression 29 of 34 possible uses, Guardian Spirit 28 of 34,
Hand of Sacrifice 66 of 165. When the first tank inside died, of 100 owners of one 35 were in the other realm with it on
cooldown, 34 dead, 21 had it on cooldown after giving it to a tank, and none had it ready in reach; for the first tank
outside 7 of 86 had. 27 of the 108 given to tanks went out within 10 s of an Inferno turning on him, whatever his health.

**Fixes in place**

| Round | What | Verdict |
|---|---|---|
| before 1, `e1422c816` | damage cooldowns held before 75% and 50% | works |
| before 1, `e1422c816` | Death Grip on Embers, druids shift out of the snare | seen working on 25H, no cost found |
| 1 | twilight tank stands for the next volley from the end of the last | works; round 4 moves where |
| 1 | either dragon led home once and stopped there | works |
| 1 | HoTs 6 s and external 2 s before 75%, healers in 1 s after the tank | works on 25N; on 25H the external was missing in 8 of 19 |
| 1 | carrier slot 13 yd from others and in a dispeller's reach | works |
| 1 | Heroism waits until those leaving the realm have left | works |
| 2 | tank buttons earlier on 25H | works in B and C, not in A (round 3) |
| 2 | the lure | goal missed, but mostly by the shout's cones: stays, judge again |
| 2 | constant beam speed, short steps | works: walking inside down a third, at most 5 of about 125 volleys hit someone |
| 2 | no Killing Spree at volleys | one hit, 0.1 s after a volley: 1 s longer in round 3 |
| 2 | walks inside round patches | works for the clump; portal walks and slots followed in round 3 |
| 2 | Avenging Wrath off for tanks | works |
| 2 | the survivor goes in | failed once: with a healer alive in each realm a pull ran to 13:47 |
| 3 | no area taunt by Halion, all or nobody at the entry, first lead and healers wait, slots off the exits | not judged, no pulls yet; its table is in the history |
| 4 | predictive tank healing, paladin in and Discipline out, realm buffs, rest angle, warrior tank's shout | next build |

**Tried and rejected** (native simulation, `halion_plan_test.cpp`)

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

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers.** 4: tanks and healers 2 and 5
(25N), 2 and 2 (10N), 3 and 5 (25H), 2 and 3 (10H). 10: Heroism in phase three, one per realm. 15: Death Grip, the
druids' shift and the cooldown hold. `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: **432 c**, a player a dragon
turns on after his tank died runs to the tank's place until another tank taunts him. **439**, the five changes of round
4; the bots' default talents never change; Heroism early in phase one waits until clean pulls run out of time, the Ember
tank inside in phase two until the first tank there still dies with the five built. **Lay on Hands stays exactly as it
is** ("Let's wait for now, I don't think Lay on Hands is a make or break change").

**Open questions.** None for the user.

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save.

## Round 4

**Read.** The plan `plans/halion-r4-build.md` and the study behind it. Round 3's pulls (window 227) were not in when this
was built, so **round 3 is not judged and its values are missing below**; the figures are those of `5f85eeacb`. Get round
3's before judging this one: `python tools/botobs/bosses/halion.py --ahead --window <window 227's 25H reports>`.

**Changes** (reasons in the study, how each works in `docs/raids/ruby-sanctum/halion.md`)

1. *Beacon and Earth Shield* went to the main tank or by distance, and the realms share their coordinates: Earth Shield
   never sat on the tank inside, Beacon 27% of phase two. Halion's own row now picks the tank of the caster's realm.
   Sacred Shield too, without pulling it off the tank about to go in: in `724_17_halion_1798216473` it changed tanks
   every second for 6 s there.
2. *The paladin goes in, Discipline stays out* for phase two. He follows the tank after the adds, 20 s after 75% at the
   latest. The outside tank presses his button 2 s before 50%, one that cuts hits first.
3. *Predictive healing*, heroic from 75% on, one prediction a realm. The Cleave's time comes from a new cast script. A
   death no heal stops presses his button, then an external of his realm.
4. *Rest angle* 30 to 47°. That alone didn't hold in simulation, so his wait window (30-62°, goal 58°), the flank (90 to
   97°) and the melee columns (4° apart, was 6) moved with it. Melee time in front: 57 to about 10-19% under two beams, 33 to
   about the same under one. His walk stays 17 yd a cycle, 1-2 of them now between volleys. Nearest beam to the clump as
   before, to the tank 6.0 yd instead of 7.0. Worst angle to the tail 138° (was 137), Tail Lash starts at 139°.
5. *Demoralizing Shout* had no trigger and was the last default action. Now it is kept up on any boss, above Shield Slam,
   Revenge and Devastate. Anub'arak holds the class shout, whose threat pulls loose burrowers; his own node stays.

The new walking is only the tank's 1-2 yd between volleys, so that the clump doesn't start in the mouth. The five don't
work against each other. 1 rests on 2: without the paladin inside there is no Beacon there.

**Reader.** `--ahead` prints every figure below, `--ahead --window` sums them over a window.

**Next pulls must show, and when to go back** (25H, 20 or more valid pulls)

| Change | Figure | `5f85eeacb`, 31 pulls past 75% | Must show | Back if |
|---|---|---|---|---|
| Predictive healing | his next big hit finds the tank inside under 80%, phase 2 and 3 | 25%, 20% | 10% | deaths by anything but a mouth 2 a pull over round 3's (2.6 here) |
| | first tank inside dead before 50% | 12 of 30 pulls | 1 in 10 | |
| | a tank dead within 4 s from 60% or more | 12 deaths in 10 pulls | falls | healer mana at +60 s under half of 67% |
| | cast heal under way at a big hit | 18% | rises | |
| Paladin in | his casts a minute in phase 2 | 7 | 25 | |
| | Beacon on the tank inside, phase 2 | 27% | 90% | |
| | outside tank dead within 25 s after 50% | 3 of 23 | 1 in 10 | over 1 in 10 |
| Shout | Halion's attack power lowered under a warrior, phase 1 and 3 | 70%, 20% | 90% | he loses a dragon to threat |
| | the same inside, phase 2 and 3 | 0%, 0% | 90% | |
| Rest angle | melee in the front half, phase 2 and 3 | 59%, 63% | 20% | |
| | beam hits, Tail Lash hits a minute inside | 0.07, 0.16 | no more | either rises |
| Earth Shield | on the tank inside, phases 2 and 3 | 0% | 80% | |
| 25N | clean pulls a design | 8, 8, 7 of 8, 8, 7 | 8 of 10 | a design below that |

**Watch on other bosses:** a warrior tank's shout takes a global cooldown every 30 s and its threat reaches 10 yd.
**Places.** No new fixed ones, every stand is relative to the dragon.

**Where the study was off.** Its "45-50°, no extra walking" holds only with the changes in 4. `BeaconCopies` needs no realm
check, since each realm's `Fight` holds only its own members. Its 20 and 16% under 80% read 25 and 20% with the reader's rule.

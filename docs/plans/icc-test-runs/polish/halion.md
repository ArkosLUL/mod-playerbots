# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Newest pulls read: `3a9b15526`, rounds 7 and 8 with Heroism back in phase three (449), 30 at 25H (window 242).

**Fight model.** Phase one outside to 75%, phase two in the twilight realm to 50%, then both realms at once; berserk
after 8 min. Outside a meteor every 40 s with four arms of flame, on 25H with an Inferno and up to 12 Embers. Combustion
outside and Consumption inside mark a player who carries the blast out of the raid. Inside, one beam on normal and two
on heroic turn through the middle every 29 s from 21-23 s after 75%, whoever is inside; 42-48k every 0.3 s on heroic.
**A normal raid dies in the dragon's mouth**, once he turns away from his tank. **A heroic raid dies in phase three: a tank falls
and his dragon takes the raid, or an Inferno gets loose outside.** Every heroic swing, Cleave and breath is 22-39k, and two or three come within 2-4 s. **The third wave is marked at
1:45**; how he stands to 75% then decides the way in: the tank goes by 12 s after 75% or after the first volley, 30 s.

**Status per composition**

| | Newest build pulled | Valid pulls | Result |
|---|---|---|---|
| 25N A, B, C | `748899009` | 10, 10, 10 | 30 of 30 kills, 4:48 |
| 25H A, B, C | `3a9b15526` | 10, 10, 10 | 0 kills, best wipe 2.3%, median 18%; `be4cc1a46` 2 kills (A, 8:00 and 8:14) |
| 10N, 10H | none | 0 | never pulled |

**The race at 25H.** At the pace since the pull he would die at 8:16 (A), 8:32 (B) and 8:11 (C); the Berserk comes at 8:00 and
ended 28 of 30 pulls. The sixth death comes at 6:41 to 7:11 with 12 to 25% left (5:07 to 6:06, 28 to 38% on `748899009`): the raid now
lives long enough and deals 3 to 6% too little. 75% at 2:05, 50% at 4:01.5.

**Open failures, ranked by cost (25H, `748899009`, deaths with 20 up; 1 is solved by round 8)**

0. The race itself: next is the board's `tactics` step, not another fix.

1. The way in at 75%: 10 late, 6 under a falling meteor, 16 dead by the mouth on arrival. Round 8.
2. Phase three, adds outside: 54 dead. A loose Inferno follows a dead tank (37, 47, 55, 56), the Ember tank's Swipe (40; round 8), or
   ranged who overtake Halion's tank 8-13 s into the wave (34, 35, 36, 49: one had dealt 104 and 106k). The brake at 90% can't stop a
   cast under way; a lower one would kill the Inferno later, how much isn't known.
3. Phase three, a tank dies: 23 with 20 up, 15 of them from 60% or more, in two hits. 22 had no external, but none was ready, and 1
   had a cooldown left. In 8 pulls his dragon broke the raid next.
4. Phase two deals 10% less than before Heroism moved. Partly the threat brake and no target, the rest not traced.
5. Consumption patches: 19 dead.
6. `rs halion stand` costs the ranged 123 s of casting a pull, 98% of its walks needed by nothing. For `raid-positions`.
7. Melee inside in his front half: 26 to 29% of the time (aim 20%). For `raid-positions`.
8. Hand of Sacrifice kills its paladin: 4 (4). Cast at 50-59% of his health 4 of 10 died, above that 11 of 174; too few to give up the
   externals.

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
| 8 | falling meteor counts, last moment for the tank, mouth check, Ember tank within 14 yd | works: tank late in 2 of 30 pulls (10), none dead at the mouth on arrival (0.5 a pull) |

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
- Healers dispelled from 70% under Freedom: 10% of all carriers dead, 6% before (round 6).

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers.** 4: tanks and healers 2 and 5
(25N), 2 and 2 (10N), 3 and 5 (25H), 2 and 3 (10H). 10: Heroism in phase three, one per realm, 25H too again (449). 15: Death Grip, the
druids' shift and the cooldown hold. `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: **432 c**, a player a dragon
turns on after his tank died runs to the tank's place until another tank taunts him. **439**, the five changes of round
4; the bots' default talents never change; Heroism early in phase one was tried (rounds 7 and 8) and taken out; the Ember tank goes in for phase two only if the first tank there still dies with the five built (6 of 30
now, all in raids already below 20: not met). **Lay on Hands stays exactly as it is** ("Let's wait for now, I don't think Lay on Hands is a make or break change").

**Open question.** If raids live with Heroism in phase three and still miss by seconds: his 1.3 health modifier.

**Idea, not tested.** When the third meteor is marked with him under 77%, melee stop on Halion until its Inferno is dead: he sleeps at 75%
with no wave up, and all go in about 12 s sooner than after the volley. A damage stop, so it needs a plan.

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save.

## Round 8

**Read.** The 30 pulls at 25H of round 7's build `748899009` (window 237), 30 valid, with the analyst's report; 25N 30 of 30 at 4:48.
0 kills (2), 7 pulls under 10% (4), best 1.8%, 2.9% at 8:00.

**Verdict on round 7**

| Change | Figure | Before | Aim | Now | Verdict |
|---|---|---|---|---|---|
| 1 group heals | Circle of Healing; dead by Dusk Shroud | 2.2; 65 | 5; 20 | 6.7; 13 | stays |
| 1 | Chain Heal | 6.5 | 12 | 7.4 | aim gone: his minute is full, 14 Healing Waves for the tank, 6 Riptides, 5 totems. More would cost the tank |
| 1 | tank dies first inside | 4 of 27 | out over 9 of 30 | 6 of 24 | stays |
| 2, 3 | held four fifths, phase 3 | 81% | 90% | 82% (`--ahead` with 22 up: 87) | stay |
| 2 | loose one lives | 38 s | 20, out over 30 | 35 s | the reader's fault: it counted those that outlived the raid. Killed ones 25 s (23) |
| 2, 3 | waves that killed three | 11 | 3 | 15, 9 of them before the Berserk | reader mended |
| 3 | healers by Embers | 0 | 0 | 1 | back-out met by one death; stays, its waves cost 12 to 36 |
| 4 | shaman's mana; druid dry | 15%; 3 | 30%; out over 3 | 35%; 4 | back-out met by one pull; stays for the shaman's mana, whether a dry druid cost a raid isn't traced |
| 5 | carriers dead; held | 10; 7% | 6%; out over 12 | 6; 9% | stays |
| 6 Heroism | 75% | 2:04.5 | 1:55, out under 5 s | 1:54.9 | **stays for one more window**, below |

**Why the tank is late: Heroism put 75% onto the third wave.** It is marked at 1:45. At 75% an Inferno lived in 22 of 30 pulls (16 of
29) and in 10 it died 11.6-14.9 s later, just after the door had shut: tank and raid must fit before the first volley at 21 s, so he
goes by 12 s or after 30. The rule is as in round 6. Worse, in 6 the meteor was still falling: two raids walked into it (41, 51), three
left its wave alive outside (33, 45, 50: 6 Embers and the Inferno at 50%, 13 to 17 dead in the next minute), one was lost before (60).

**Heroism at the pull is worth 1 to 2 s once the raid is inside, not 10.** 75% is 10 s earlier, but half the damage dealers go in 16.0 s after
it, 7.8 before. 50% comes at 4:08 (3:57). Without late or falling waves it is still 3:58 against 3:50: phase two deals 187k a second (209k), not
all traced: the damage dealers have no target 8.9% of the time (5.6), the threat brake 5.3% (3.5). Phase three without it
loses 16 and 25k in its first two 40 s.

**Changed, each its own commit**

1. *The add tank spares a passing Inferno* (`73f5e180b`). The first moment on Halion's tank ended the ban, and Swipe at +4.0 and
   +6.7 s took it from 4-11 yd (40: 12 dead; 55). Now until 14 s while it is within 14 yd.
2. *A meteor falling at 75% counts as adds* (`82b2d27c5`), every size: nobody goes in until 1 s after it lands, no external before.
   Cooldowns wait the 20 s of adds only on 25H.
3. *Tank and healers ahead at the last moment* (`1edaeb724`): Inferno at 45% or less, seven Embers at most; the raid follows when it is
   dead and five live. Played over the 30 recorded pulls the raid gets in at 14.6-15.4 s in all 10 late ones (33.7-40.1), 17 being the last
   chance. A new walk: the raid waits at the portal while it shoots, a walk it had to make anyway.
4. *Nobody arrives before his mouth* (`83aaee216`), heroic: 16 died within 4 s of going in, 14 in two pulls (48, 53). In 53 the tank came from
   the ball, on the clump's side, and the healers 1 s behind him. Now they wait, 4.5 s at most, while he is led or
   faces within 60° of their place.
5. *Reader*: a line on the way in, one on adds left at 50% with its time, loose waves split, no deaths after the Berserk, the opening
   check passes at 0.6 s.

**Next pulls must show** (25H, `--ahead --window`)

| Change | Figure | Now | Must show | Back if |
|---|---|---|---|---|
| 1 | waves another tank took | 5 of 68 | 2 | healers killed by Embers over 3 |
| 2 | an add alive at 50%; outside tank or healer dead in phase two | 3 of 24; 6 of 30 | none | over 2 of 30 |
| 3 | tank later than 20 s | 10 of 30 | only under a falling meteor | |
| 3 | half the damage dealers inside, no falling meteor | 16.0 s, slowest 40.1 | 15, slowest 17 | the raid splits before a volley in over 3 |
| 4 | dead by the mouth within 4 s of going in | 0.5 a pull | 0.1 | first healer over 6 s after the tank (now 2.2) |
| 1 to 4 | first tank inside dead before 50% with 20 up | 0 of 30 | 0 | over 3 |
| 2, 3 and Heroism | 50% at a median | 4:08 | 3:50 | **over 3:57: Heroism goes back to phase three** (`dcd7ea0e0`) |
| 2 | 25N | 30 of 30, 4:48 | the same | below 8 of 10 a design |

**Places.** None new.

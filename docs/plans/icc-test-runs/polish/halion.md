# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Newest pulls read: `3a9b15526`, rounds 7 and 8 with Heroism back in phase three (449), 30 at 25H (window 242). Round 9 is
built on it and not pulled yet.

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
ended 28 of 30 pulls. The sixth death comes at 6:41 to 7:11 with 12 to 25% left. **A raid that loses nobody is too slow as
well**: with 22 or more up at 8:00 he had 2.9, 4.9, 5.2 and 7.5% left. 75% at 2:05, 50% at 4:01.5.

**Open failures, ranked by cost (25H, `3a9b15526`)**

1. The race. Round 9 gives back damage we held or lost ourselves, 2 to 4% of him by the plan.
2. Phase three, adds outside: 19 of 111 waves killed three or more with 20 up. 24 Infernos got loose and lived 27 s. Causes seen: a
   dead tank, or ranged who overtake Halion's tank 8-13 s into the wave (one had dealt 104 and 106k); the brake on the Inferno
   can't stop a cast under way. In A 16 of the first 60 deaths are melee hit by an Inferno (B and C 3 each), not traced.
3. Phase three, a tank dies from 60% or more in two or three hits: 13 in 10 pulls, 6 of those pulls B's. Externals were not ready.
4. `rs halion stand` costs the ranged 141 s of casting a pull. The table calls 99% of it needless, but didn't know the beams; over 85%
   of those inside fall into a volley (plan). For `raid-positions`, with round 9's reader.
5. Dusk Shroud 16 dead with 20 up, Consumption 7% of the carriers.
6. Melee inside in his front half: 30 to 33% of the time (aim 20%). For `raid-positions`.
7. Hand of Sacrifice kills its paladin, 4 on `748899009`. Cast at 50-59% of his health 4 of 10 died, above that 11 of 174; too few to
   give up the externals.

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
| 9 | brake 100/95% after 20 s, redirects inside to the tank, nobody stops for corporeality, Expose Armor a realm, Ember tank 3 yd out in phase three | not pulled |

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
- Healers dispelled from 70% under Freedom: 10% of all carriers dead, 6% before (round 6).

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers.** 4: tanks and healers 2 and 5
(25N), 2 and 2 (10N), 3 and 5 (25H), 2 and 3 (10H). 10: Heroism in phase three, one per realm, 25H too again (449). 15: Death Grip, the
druids' shift and the cooldown hold. `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: **432 c**, a player a dragon
turns on after his tank died runs to the tank's place until another tank taunts him. **439**, the five changes of round
4; the bots' default talents never change; Heroism early in phase one was tried (rounds 7 and 8) and taken out; the Ember tank goes in for phase two only if the first tank there still dies with the five built (6 of 30
now, all in raids already below 20: not met). **Lay on Hands stays exactly as it is** ("Let's wait for now, I don't think Lay on Hands is a make or break change").

**Open question, now due if round 9 falls short.** His 1.3 health modifier: raids with nobody dead were 15 to 28 s short before it,
0 to 16 s after it by the plan's guess.

**Ideas, no source or not tested.** Melee stop on Halion from 77% while the third meteor's Inferno lives: all go in about 12 s sooner.
A damage stop, so it needs a plan. A potion before the pull through `Playerbots.RaidPrePull`: about 2 s (guess).

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save. What an Ember's health costs a real raid: a 25H log or video from an add tank.

## Round 9

**Read.** The 30 pulls at 25H of `3a9b15526` (window 242), the plan `plans/halion-r9-tactics.md`, and its replays run again.

**Verdict on round 8.** 0 of 10 in A, B and C, 28 of 30 ended by the Berserk. All of it stays.

| Change | Figure | Before | Aim | Now |
|---|---|---|---|---|
| 1 Ember tank's ban | waves another tank took | 5 of 68 | 2 | 9 of 111, healers killed by Embers 0: aim missed, not worse |
| 2 falling meteor | an add alive at 50%; outside tank or healer dead in phase two | 3 of 24; 6 | none, out over 2 | 0 of 27; 1 |
| 3 last moment | tank later than 20 s | 10 | falling meteor only | 2, as many as had one falling |
| 3 | half the damage dealers inside; the slowest | 16.0; 40.1 s | 15; 17 | 8.1; 30.3 s |
| 4 mouth | dead on arrival; first healer after the tank | 0.5; 2.2 s | 0.1, out over 6 s | 0.0; 4.0 s |
| all | first tank inside dead before 50% | 0 | 0, out over 3 | 3: at the limit, watch |
| Heroism | 50% | 4:08 | 3:50, out over 3:57 | gone back to phase three (449): 4:01.5 |

**Changed**, the plan's four, in its order

1. *Nobody stops for corporeality.* Every second damage dealer stopped at step 3 or lower, 129 s a pull. Without: 3.6 s sooner (A 2.4,
   B 6.1, C 3.6), steps 7 and up as rare as with it (25 pulls replayed).
2. *Threat.* The brake lets go later (90/80% for 20 s after a dragon wakes, then 100/95%), and inside every ready Tricks and
   Misdirection goes to the tank: 88% went to damage dealers, who then overtook him. Replay: 4.3 s (A 6.0, B 6.9, C 0.6), crossings of
   110% from 4 to 0. All who go out at 50% save theirs from 57% on, both hunters too: the second gives his to Halion's tank as he wakes.
   Halion's tank leaves the Inferno for Halion at the same limits (`BrakeOf`): at the old 90/80% dealers now running at 90 to 100%
   would have kept him off it. Not replayed.
3. *Expose Armor for a realm without a warrior or worm*: B's inside dragon wore no armor debuff at all, C's 19% of phase three. The class
   trigger looks at the whole raid.
4. *Ember tank 3 yd past the ball's middle, phase three only*: Embers beside the Inferno 21% less of the time, a melee reach of 77% (95).
   Worth nearer 1 s than the plan's 3 to 4.
5. *Reader*: `--ahead` has five lines on the race. The walk judge knows the beams, from the new probe `hal.beam`: old traces show no
   angle. For that `Area` got `hits` (shared, `raidobs/areas.py`, `walks.py`).

**New walking.** The Ember tank's place only; he walks to the ball anyway.

**Next pulls must show** (25H, `--ahead --window`)

| Change | Figure | Now | Must show | Back if |
|---|---|---|---|---|
| all | left at 8:00 with 22 or more up | 2.9 to 7.5% | 2% or dead | |
| 1 | stopped for corporeality | 129 s | 0 | step 8 or higher over 2% of the time with 21 alive, or tanks dead at step 7 and up in 3 more pulls (`--corporeality`) |
| 2 | stopped for threat in phase two | 109 s | 30 s | a dragon on no tank over 0.3 s a minute after 50% (0.15), or one turned dragon kills three in 2 pulls: brake back to 90/80%, redirects stay |
| 2 | redirects inside on a tank | 12% of 6.3 a pull | 90% | |
| 2 | outside tank dead within 25 s after 50% | 0 of 27 | 0 | over 3 |
| 2 | Infernos held four fifths of their time in phase three, 22 up | 81% | 81% | under 73% |
| 3 | armor debuff inside, B; C in phase three | 0; 19% | 85% | B's melee in phase two gain under 3% on its casters while not stopped |
| 4 | Ember health in phase three | 1.58 | 1.45 | over 1.50, or Embers kill more |

**The plan, checked.** Wrong or missing: the edge of the ball ignores the melee's reach (4); row 29 of the tactic table did hold a stop
for corporeality, tunable and now changed there; saving Misdirection for one hunter only would have undone round 6's split; Tricks
needs 20 yd and rogues stand 23 yd from the tank by centres, but combat reach counts and it still goes out 2.6 to 3.1 times a rogue.

**Places.** Ember tank in phase three, inside the ball already probed: (3165.4, 519.0) and (3162.8, 550.0), z 72.9, 17.6 yd from
Halion. They turn with him.

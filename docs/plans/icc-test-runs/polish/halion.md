# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Newest pulls read: `ec5f27c32`, round 16, 60 at 25H and 30 at 25N: 27 kills of 60, 30 of 30 at 25N, 4:32. Round 15 with the same shared code
(`c534348a3`) also gave 27 of 60. Round 17: 27 of 60 on `41d2fb10d` (window 278), 14 of 30 on `ded1e7e6a` (window 280), 25N 30 of 30, 4:36.

**Verdict on round 16: stays.** Its figures were met, kills did not rise; table in round 17.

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
| 25N A, B, C | `ec5f27c32` | 10, 10, 10 | 30 kills |
| 25H A, B, C | `ec5f27c32` | 20, 20, 20 | 13, 7 and 7 kills |
| 10N, 10H | none | 0 | never pulled |

**The race at 25H.** 75% at 1:39, 50% at 3:19, kills at a median 7:22. Every design is fast enough until its sixth death (5:36 to 5:58, him at 20 to 25%): 30 of
33 wipes had 12 or fewer alive at 7:59, 11 of B's 13 had 6 or 7. Kills over 360 pulls: A 58, B 41, C 40 of 120 each.

**Open failures, ranked by cost (25H, 60 pulls of round 16)**

1. A tank dies in phase three before 8:00 in 40 of 60 pulls, outside 0.20 a minute held, inside 0.05. First event the 33 wipes do not recover from: outside tank with both outside healers crossing
   under a meteor 7 (answered in round 17), with a healer standing 7, with a healer already dead 4, inside tank 5, no dragon's tank first 10 (Ember swings 3, a meteor 2).
2. Outside a warrior dies 0.37 times a minute, a paladin 0.12. Hits are alike (7.7 and 7.5k a second); Ardent Defender caught the paladin 31 times, all alive 10 s
   later. Without it he would be at 0.37. That is what holds B back (Open questions). No mend within the rulings.
3. Ember swings: 59 dead with 20 up, in 31 pulls. 51 were that Ember's target 1.5 s before; why it left its tank needs a threat probe. No area taunt was cast in 60 pulls: not allowed within 30
   yd of Halion.
4. Flame Breath 38 and Cleave outside 30, nearly all after a tank died: he turns about 100° and strikes 0.1 to 2 s after the taunt. Only a living tank mends it.
5. Meteors 36 dead, 16 in two events, both answered in round 17.
6. A dealer has Halion in the first 20 s after 50%: 17 pulls (8 on `c534348a3`, 16 in round 15), 6 killed (2, 5). Watched.
7. A death knight standing in as the Ember tank dies to Embers. The heals ahead count no Ember.
8. `rs halion stand` costs the ranged 87 s of casting a pull. For `raid-positions`.

**Measured, not worth a change.** Howling Blast and Pestilence on the Embers' pile: 3% of the melee's damage to them.

**Fixes in place**

| Round | What | Verdict |
|---|---|---|
| 1 to 3 | cooldowns held before 75% and 50%; Death Grip and shift; the first lead; HoTs and external before 75%; carrier slots; the lure; constant beam speed; no area taunt by Halion; all or nobody at the entry | work, all stay |
| 4 | predictive tank healing, paladin in and Discipline out, realm buffs, rest angle, warrior tank's shout | works, all stay |
| 5, 6 | arrival on the clump's side, last moment at 75%, tank's abilities on the Inferno, one hunter keeps Misdirection, carriers first, burn, brake against the realm's tank | work, all stay |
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
| 10 | every second dealer stops at step 2 or lower | outside replaced in 11, inside in 16 |
| 11 | outside dealers balance; next tank at the portal; healer heals himself; hunters step aside | stay: step 7 or higher 8.7% (15.1), 5.9 s (8.1), 11% dead (15) |
| 11 | area spells held off a fresh Inferno; first tank stands | out in 12: he had 2% more health at 1:45, Infernos late as often |
| 12 | melee stay on Halion, area damage on the pile; last waves left to the Ember tank; Light inside | work, all stay |
| 12 | one melee more inside from 6:15 | replaced in 14: from 50% on (471) |
| 13 | Heroism at the pull | stays: 75% before the third meteor in 57 of 60 pulls (17), kills 22 of 60 (23) |
| 13 | Misdirection readied before the landing, tank's ranged pull | stays: late Infernos 2% (20), ranged pull 78% (17) |
| 14 | other tanks and healers off a waking dragon; walks round his mouth; out of a patch under beams | work, all stay: 0 of 60 (22), 7 Cleave deaths on a walk (24), 5 dead in their patch (17) |
| 14 | a melee more inside from 50% on | stays: dealers stop 9 s (73); the steps it raised are answered in 15 |
| 15 | dealers leave once the outside tank holds, mages after their Ignite; Righteous Defense; Embers left at step 5, Infernos at 6 | stay: 5 killed after 50% (16), step 7 or higher 12.8% (19.9) |
| 16 | inside dealers stop from outside step 6 on, in place of every second one at inside step 2 | stays: step 7 or higher 4.3% (11.4) |
| 16 | a warlock keeps Curse of Weakness on Halion | stays: outside 90 and 85% weakened (59, 81), 9.1 casts |
| 17 | the last outside healer stands until he must cross; crossing healers answer spikes with instants | not pulled |
| 17 | late arrivals walk round a falling meteor; the ball crosses too when its tank is marked beside it | not pulled |

**Tried and rejected** (native simulation, `halion_plan_test.cpp`, unless said)

- Pulling back to a fixed spot 20 yd past home, or leading home without the stop: the running dragon never rests there.
- `WALK_KEEP` at 3.0 yd with the dragon 3-5 yd off home: beams pass 2.4 yd from members; 3.4 keeps 2.5 yd.
- Measuring the beams' speed over 1 s samples: half of all forecasts off by 7.5° or more. A constant: 2.3°.
- The clump's tail side open to 14° with the shorter steps: a slow bot ends 138.8° off his mouth, Tail Lash starts at 139°.
- The exit portals as a hard hazard for a Consumption slot in phase two: carriers pass within 3.2 yd of a beam. Now only preferred.
- The tank's rest angle at 45-50° and nothing else: melee still 20-30% of their time in front.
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

- B: the paladin outside and the warrior inside, as a test? Built in round 15 (`a30d48ac9`) and taken out in its review: another tank on Halion is the user's
  choice. Outside a warrior loses 0.37 a minute and a paladin 0.12, inside a warrior 0.07 and a paladin 0.00 (round 16): 0.37 as it is, about 0.19 swapped. Recommended: yes.

Answered: **471**, one melee more inside from 50% on, yes. **Decision 30**: round 16's two changes run in every size and difficulty. Heroism later in the fight is not built: death takes the debuff off.

**Ideas, no source or not tested.** Power Word: Shield saved for the meteor crossing: 27 tanks saved for 14 lost earlier in 240 pulls (replay, round 16); only if round 17 falls short. A potion before the pull through `Playerbots.RaidPrePull`: about 2 s (guess).

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save. What an Ember's health costs a real raid: a 25H log or video from an add tank.

## Round 17

**Read.** The 60 pulls of round 16 (`ec5f27c32`) against 60 of round 15 with the same shared code (`c534348a3`), and an analyst's report on them, its crossing, wipe and meteor counts run again.

**Verdict on round 16: stays.**

| Figure | `c534348a3` | Round 16 | Limit |
|---|---|---|---|
| a dragon at step 7 or higher | 11.4% | 4.3% | 6%, met |
| dealers stopped inside | 3 s | 175 s | 150 s, out over 280 |
| median kill; at the Berserk with 20 up | 7:09; 1 | 7:22; 2 | 7:35, out at 3 |
| Light, armor debuff inside, phase three | 94%, 73% | 97%, 75% | met |
| outside dragon weakened, phase three, paladin and warrior | 59%, 81% | 90%, 85% | 85%, 79%, met |
| inside dragon weakened, phase two, death knight | 0% | 93% | 80%, met |
| curses a pull | none | 9.1 | 7, met |
| pulls losing a tank in phase three | 41 | 40 | 40, met |
| outside tanks lost a minute held | 0.23 | 0.20 | 0.21, met |
| Cleave under a tank, dead | 50 | 22 | 38, met |
| kills A, B, C | 8, 9, 10 | 13, 7, 7 | none |
| 25N | not pulled | 30 of 30, 4:32 | met |

**Picked: the outside tank dies while both his healers walk.** A meteor marks the ball every 40 s, and paladin and priest both cross to the other flank at once, 24 yd in 3.8 s. Phase three, 20 up, a tank holding Halion:

| Outside healers | minutes | tanks dead | a minute | healing on him a second | damage |
|---|---|---|---|---|---|
| both stand | 153 | 11 | 0.07 | 10.2k | 7.9k |
| both crossing | 12.3 | 13 | 1.06 | 3.6k | 6.5k |
| one walks | 17.4 | 3 | 0.17 | 7.5k | 5.3k |

They arrived 2.6 s before the impact, so there is time for one after the other.

**1. One healer stands while the others cross** (`DealCrossing`, `CrossTo`). At the mark the outside healer whose way is clear soonest is dealt the last crossing. He keeps casting until the seconds he needs to leave 13.5 yd and the
last arm line on his way, plus 1 s, are all that is left. The arms need this: they are 46 yd long 2.5 s after the impact and would cut off who is still on the wrong side. One healer alone goes at once. On the recorded
places of 254 meteors the time both walk falls from 1041 to 203 s. He goes earlier when a Combustion patch reaches his place (none of the 254). A real player who heals counts as one who crosses, so
the bot beside him is the one who stands (review).

**2. A crossing healer answers a spike with an instant** (`HealsWithInstantsOnly`). The forecast counted him as busy.

**3. Whoever cannot get through in time walks round.** 7 died at 3:42 in `724_43_halion_1798486414`: just out of the twilight realm, clear of the mark, their straight way led through it as it fell.

**4. The ball crosses too when the marked tank stands beside it.** 9 died at 6:20 in `724_54_halion_1798485871`: a new tank had just taken over there, the mark counted as his alone, and no place within the ball was clear.

**First verdict (window 278, 60 pulls): its cause is mended, one limit is passed.** Both outside healers cross at once in 1.1% of the time (6.3% before, aim 2%), 1 tank died then (13 before); outside about 0.14 tanks
are lost a minute held (0.20). But meteors killed 30, 11 of them healers (36 and 3 before; out at 7 healers). Open: is it the healer who stands and leaves last? Mend that or take change 1 out.

**Scoreboard.** "Too slow" counted every wipe that lasted past 8:00. Now only one whose sixth death came later (`score.py`): for B 2 of 14, not 13.

**The analyst's report, checked.** Run again and the same: crossing, wipe causes, meteors, Ardent Defender, Embers, survivors at 7:59. Of its 5 tank deaths with "both moving, other rule" two came as a crossing ended, three in the flames of one pull (`724_55_halion_1798485906`).

**Places:** none new, healers stand and walk where they did. **Shared code:** none under `src/`; `tools/raidtest/score.py`.

**Next pulls must show** (`--ahead --window`, 60 at 25H)

| Change | Figure | Round 16 | Must show | Back if |
|---|---|---|---|---|
| 1 | both outside healers crossing at once | 6.3% | under 2% | 5% or more |
| 1, 2 | tanks dead then | 13 of 40 | 5 | 10 or more |
| 1, 2 | outside tanks lost a minute held | 0.20 | 0.17 | over 0.22 |
| 1, 3, 4 | dead by a meteor or its flames, 20 up | 36 | 25 | over 45 |
| 1 | outside healers among them | 3 | 3 | 7 or more: 1 goes |
| all | pulls losing a tank in phase three before 8:00 | 40 | 34 | over 44 |
| all | 25N | 30 of 30, 4:32 | the same | under 30, or a median over 4:52 |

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
Round 16 is built on them and not pulled yet.

**Verdict on round 15: stays.** Killed by his swings in the 20 s after 50%: 5 (16; aim 6). A dealer had him in the first 7 s in 10 pulls (20), in the
first 20 s in 16 (30). Righteous Defense 19 casts. Step 7 or higher 12.8% (19.9; limit 10): missed, answered in round 16. Its joint exit did not raise the Cleave
deaths: none in the first 15 s after 50%.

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
| 25N A, B, C | `ec1f000a6` | 10, 10, 10 | 30 kills |
| 25H A, B, C | `ec1f000a6` | 20, 20, 20 | 10, 4 and 5 kills |
| 10N, 10H | none | 0 | never pulled |

**The race at 25H.** 75% at 1:39, 50% at 3:20, kills at a median 7:15, none after 7:42. Every design is fast enough until its sixth death: a tank death by 5:30 is what
wipes have (30 of 41) and kills have not (2 of 19). One dead raider hardly matters. Kills over 240 pulls: A 37, B 25, C 23 of 80 each.

**Open failures, ranked by cost (25H, 60 pulls of round 15)**

1. A tank dies in phase three before 8:00 in 47 of 60 pulls: outside 0.28 a minute held, inside 0.08. By the outside step 4 to 8: 0.02, 0.13, 0.29, 0.69, 2.59. By design outside: A
   0.11, C 0.23, B 0.37, its warrior. Answered in round 16. 38 of them went from 60% or more to dead within 4 s: 1.36 of his pool in hits (1.15 when he lives), an
   external up in 6% (19%), healing between hits 0.31 of the pool (0.70).
2. A dragon at step 7 or higher: 12.8% of phase three on round 15 (19.9), first tank deaths there 10 of 44.
3. Waves killing three or more: 40 of 239, late Infernos no longer. It gets loose after about the seventh death.
4. Cleave under a tank: 49 dead (36). 42 fell within 12 s after a tank died: he turns about 100° and strikes 0.1 to 2 s after the taunt. Only a living tank mends it.
5. A dealer has Halion in the first 20 s after 50%: 16 pulls on round 15 (30), 5 killed (16).
6. The Ember tank who steps in for Halion's tank dies at 1.42 a minute in B (druid), 0.49 in C, against 0.16 to 0.36 for the first. Not looked into.
7. A death knight standing in as the Ember tank dies to Embers. The heals ahead count no Ember.
8. A healer has him right after 50%: 5 pulls (10), three of them the Discipline priest in A at 0.5 to 1.5 s.
9. `rs halion stand` costs the ranged 83 s of casting a pull. For `raid-positions`.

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
| 11 | area spells held off a fresh Inferno; first tank stands | out in 12: 1.4M less damage by 1:45, Infernos late as often |
| 12 | melee stay on Halion, area damage on the pile; last waves left to the Ember tank; Light inside | work, all stay |
| 12 | one melee more inside from 6:15 | replaced in 14: from 50% on (471) |
| 13 | Heroism at the pull | stays: 75% before the third meteor in 57 of 60 pulls (17), kills 22 of 60 (23) |
| 13 | Misdirection readied before the landing, tank's ranged pull | stays: late Infernos 2% (20), ranged pull 78% (17) |
| 14 | other tanks and healers off a waking dragon; walks round his mouth; out of a patch under beams | work, all stay: 0 of 60 (22), 7 Cleave deaths on a walk (24), 5 dead in their patch (17) |
| 14 | a melee more inside from 50% on | stays: dealers stop 9 s (73); the steps it raised are answered in 15 |
| 15 | dealers leave once the outside tank holds, mages after their Ignite; Righteous Defense; Embers left at step 5, Infernos at 6 | stay: 5 killed after 50% (16), step 7 or higher 12.8% (19.9) |
| 16 | inside dealers stop from outside step 6 on, in place of every second one at inside step 2 | not pulled |
| 16 | a warlock keeps Curse of Weakness on Halion | not pulled |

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

- B: the paladin outside and the warrior inside, as a test? Built in round 15 (`a30d48ac9`) and taken out in its review: another tank on Halion is the user's
  choice. Warrior outside and paladin inside lose 0.39 tanks a minute. Other designs' rates for the swap add up to 0.28 over 240 pulls; round 14 alone said 0.35 for 0.36.

Answered: **471**, one melee more inside from 50% on, yes. **Decision 30**: round 16's two changes run in every size and difficulty. Heroism later in the fight is not built: death takes the debuff off.

**Ideas, no source or not tested.** Power Word: Shield saved for the meteor crossing, where the outside tank dies 0.5 times a minute and not 0.2: 27 saved for 14 lost earlier in 240 pulls (replay, round 16). A potion before the pull through `Playerbots.RaidPrePull`: about 2 s (guess).

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save. What an Ember's health costs a real raid: a 25H log or video from an add tank.

## Round 16

**Read.** The 60 pulls of round 15 at 25H with the reader's new lines, and the plan `plans/halion-r16-tactics.md` from the 240 pulls of rounds 12 to 15.

**Picked.** Tanks die in phase three, outside most, because the outside dragon stands at step 6 or higher for half of it since 471, and because he is weakened only by what the
tanks do themselves.

**1. The inside slows down when the outside dragon grows.** At outside step 6 one in three inside dealers stops, at 7 or higher two in three (2 and 5 of 7), nobody where fewer than three live
there. The burn ends it. It replaces the stop at inside step 2. Paladins and rogues stop last, or Judgement of Light and Expose Armor would end with every stop (this order is not
in the plan). Replayed with these numbers over round 15: tank deaths a minute 0.329 to 0.268, step 7 or higher 11.9 to 3.8%, damage in phase three 7% less; over round 14 0.377 to
0.315 and 20.3 to 12.5%.

**2. A warlock keeps Curse of Weakness on Halion**, one a realm, in every phase, not under a warrior tank; inside once more at 52%. It is an own action in Halion's folder: the class
action casts only at the current target, and he shoots Infernos and Embers for 20 to 30 s a wave. Three things the plan left out:

- "curse of agony on attacker" is blocked too: it picks any attacker without his Agony, the dragon included, and would throw the curse off.
- A destruction warlock is never picked. He keeps Curse of the Elements, 13% for all casters.
- The dragon counts as weakened by any aura that lowers his attack power, so the list needs no names.

*Checked first.* Spell group 1062 (Demoralizing Shout and Roar, Vindication, Curse of Weakness) has stack rule 4, the strongest stays: `Unit::IsHighestExclusiveAuraEffect` takes a weaker one off
when the stronger lands and refuses the weaker when it comes second. Shout 411, Roar 411, the curse 478, Vindication 574 at level 80. The curse's 5% armor shares a group with Faerie Fire under rule
3, so both auras stay and the larger counts. Halion's mechanics mask 1301708542 is on all eight entries, both dragons in four sizes; the curse has no mechanic, so nothing refuses it.

By round 15's gaps he casts six to nine times a pull, about five of them in phase three, each time Vindication has run out. Gaps of a median 7 to 9 s shrink to the first 1 to 2 s, which
leaves the dragon weakened about 93% of the time; aim 85% for his walks and casts.

**The plan, checked.** Its "now" figures come out of the reader (step 7 or higher 12.8%, stopped 3 s, weakened 61, 0 and 79%, outside 0.28 a minute), but 47 pulls lose a tank, not 46. Its replay
stops dealers for about 150 s a pull, not 190. It also wanted change 1 at 25H only. Decision 30 allows that only for a mechanic that exists nowhere else, and corporeality
exists in every size, so the stop runs everywhere: with 9 dealers inside at 25N three or six stop, with 3 at 10N one or two, with 2 at 10H none. Only 25H was replayed.

**Places:** none new. **Shared code:** none. **New node:** `rs halion curse`.

**Next pulls must show** (`--ahead --window`, 60 at 25H)

| Change | Figure | Round 15 | Must show | Back if |
|---|---|---|---|---|
| 1 | a dragon at step 7 or higher | 12.8% | 6% | 12% or more |
| 1 | dealers stopped inside | 3 s | 150 s | over 280 s |
| 1 | median kill | 7:15 | 7:35 | over 7:45, or 3 pulls at the Berserk with 20 up |
| 1 | Light and an armor debuff inside, phase three | 94%, 76% | the same | under 80%, 60%: another order of who stops |
| 2 | outside dragon weakened, phase three, paladin tank | 61% | 85% | under 70% |
| 2 | inside dragon weakened, phase two, death knight tank | 0% | 80% | under 50% |
| 2 | outside dragon weakened, phase three, warrior tank | 79% | 79% | under 72% |
| 2 | Curse of Weakness casts a pull | none | 7 | none: the node does not fire |
| both | pulls losing a tank in phase three before 8:00 | 47 | 40 | over 48 |
| both | outside tanks lost a minute held | 0.28 | 0.21 | over 0.30 |
| none | Cleave under a tank, dead | 49 | 38 | none, it follows the tank |
| all | 25N | 30 of 30, 4:24 | 30 of 30 | under 30, or a median over 4:44 |

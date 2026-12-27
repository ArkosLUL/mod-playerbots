# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Newest pulls read: `f293774de`, round 13, 60 at 25H and 30 at 25N (window 263): 22 kills of 60 (23 in round 12), 30 of 30 at 25N. His aims are met, but
his tank dies from 60% or more in 24 of the 60 pulls (11 of 30), so that comes next.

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
| 25N A, B, C | `cbb942fba` | 10, 10, 10 | 29 kills, 4:34 |
| 25H A, B, C | `cbb942fba` | 20, 20, 20 | 11, 7 and 5 kills |
| 10N, 10H | none | 0 | never pulled |

**The race at 25H.** 75% at 1:49 (1:58 in round 10), 50% at about 3:54. Of 14 raids with at most two dead while 20 were up, 12 killed him: a clean raid
is nearly always in time now, so deaths decide.

**Design C** has no fault of its own that shows. It is as fast as A and B (74.7% at 1:45), but 9 of the 17 pulls with a late Inferno that killed three or
more are its own, and 12 of the 25 deaths of Halion's tank (A 4, B 9). Why it gets more of both: cannot tell.

**Open failures, ranked by cost (25H, 60 pulls of round 12)**

1. An Inferno late on Halion's tank: 45 of 221 waves, 215 of 285 Inferno deaths, no kill in the 17 pulls where one killed three or more. Round 13.
2. Halion's tank dead: 25, 21 of them without an external in the 12 s before, an Inferno on him in 10 at B and C. Cause unknown.
3. Cleave, 77 deaths. Cause of the rest after round 10's clump rule unknown.
4. Fire and Consumption patches: 38 dead with 20 up, 22 walked through one, 16 carriers whose debuff had ended. Cause unknown.
5. Dealers outside stopped for corporeality: 81 s a pull, 69 at step 4. 10 or 11 of them against 6 inside. A question, below.
6. The tank inside later than 20 s after 75%: 20 of 60, 19 with a meteor falling at 75%. They won 12 of 20, the others 11 of 40: costs nothing seen.
7. A dragon at step 7 or higher: 8.2% of phase three. First tank deaths there 4 of 12 (one report).
8. A death knight standing in as the Ember tank dies to Embers: 5 of 60. The heals ahead count no Ember.
9. `rs halion stand` costs the ranged 87 s of casting a pull (141, round 10). For `raid-positions`.
10. 25N: Halion turned on a warlock for one Cleave, eight ranged dead (1 of 30, round 11). Most likely threat (guess).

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
| 12 | melee stay on Halion, area damage on the pile; last waves left to the Ember tank, one melee more inside; Light inside | work, all stay |
| 13 | Heroism at the pull | stays: 75% before the third meteor in 57 of 60 pulls (17), kills 22 of 60 (23) |
| 13 | Misdirection readied before the landing, tank's ranged pull | stays: late Infernos 2% (20), ranged pull 78% (17) |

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
- Hunters who wait after the landing until their shots at Halion have hit: 11.6% of waves never held by 6 s, 7.9% as it was (replay, round 13).
- The tank turning Halion to reach the Inferno: it lands 20 to 34 yd off, at most 51° from Halion, so his ranged pull does it (round 13).
- Healers dispelled from 70% under Freedom: 10% of all carriers dead, 6% before (round 6).

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers.** 4: tanks and healers 2 and 5
(25N), 2 and 2 (10N), 3 and 5 (25H), 2 and 3 (10H). 10: Heroism, at the pull since **464**'s proposal 5 replaced 449. 15: Death Grip, the
druids' shift and the cooldown hold. `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: **432 c**, a player a dragon
turns on after his tank died runs to the tank's place until another tank taunts him. **439**, the five changes of round
4; the bots' default talents never change; the Ember tank goes in for phase two only if the first tank there still dies with the five built (6 of 30
now, all in raids already below 20: not met). **464**, the second study's five proposals, all built. **442**: what only this boss needs stays in his folder. **458**: the raid countdown at the pull, on by default since `b2f0af436`. **Lay on Hands stays exactly as it is** ("Let's wait for now, I don't think Lay on Hands is a make or break change").

**Open questions**

- **One melee more inside from 50% on, instead of from 6:15?** Outside 10 or 11 dealers face 6 inside and stand idle 81 s a pull so that the dragons
  stay level. It changes who does which job, so it is the user's. Recommended: yes.
- **Heroism later in the fight when the raid still wears the debuff at the pull?** It lasts 10 min and a wipe doesn't take it off, so a raid that
  pulls again soon after one has no Heroism unless it runs out in phase one. Until round 12 it could still come in phase three. Test pulls
  never show it: each raid pulls once.

**Ideas, no source or not tested.** A potion before the pull through `Playerbots.RaidPrePull`: about 2 s (guess).

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save. What an Ember's health costs a real raid: a 25H log or video from an add tank.

## Round 13

**Read.** The 60 pulls of round 12 at 25H (221 waves in phase three), its three reader reports, the brief and the analyst's report. The verdict on round 12 is with it
in the history: all stays, only the dealers' stops missed.

**1. Heroism at the pull** (`3e3fda1a8`, the user's, 464). One shaman, once a tank has held Halion for 5 s, every size. The shaman who changed realms for
it stays where his job is. By round 12's times, 10 s sooner puts 75% ahead of the third mark in 46 of 60 pulls, just under the 48 asked for,
and a meteor still falls at 75% in 11 (21). So the late way in is not mended apart.

**2. Late Infernos** (`e98b91fe0`). Threat summed from the recorded hits names the holder at 6 s in 213 of 221 waves, so a late wave is one where Halion's
tank gets no lead: 0 at 4 s, 22k in a prompt one, the best other raider 10k in both. Two causes:

- *Misdirection runs out on the wrong target.* Its 4 s start with the first hostile hit of any kind.

  | Started by | Brings | Under 10k |
  |---|---|---|
  | a hit on the Inferno | 22k | 7% |
  | a shot in flight at Halion | 13k | 30% |
  | an Explosive Shot's tick on Halion | 10k | 50% |
  | a Combustion mark | 0.6k | |

  Hunter's Mark was cast in 206 of 384 windows.
- *The tank does nothing until it stands beside him.* In 99 of 149 paladin waves Avenger's Shield flew within seconds of the landing, at Halion.

Now hunters with Misdirection ready stop shooting 3 s before a landing in phase three and cast it 0.7 s before; while it runs they do only what brings the
Inferno threat. The tank pulls from afar, a death knight with Death Coil when Icy Touch is out of reach or its rune is spent. Replay, held by 5 s: 84% as it was, 88% with the pull, 94% with the hunters, 96% with both; never by 6 s 13.6
to 3.2%. Cost: about 3.7k damage a hunter a wave. Nobody walks for it, and hunters mostly stood still then (7 to 11% moving).

**Not mended**

- *Stops for corporeality*: the cause is the head count, see the open question.
- *Ember tank dead from 6:35* (9 of 59): the reader's rule. One was the real Ember tank, five melee death knights standing in, three
  dealers inside. The reader counts real tanks only now (`bf38be2b5`), with rows for Misdirection's delivery and the tank's pull.
- *`--guide`'s bars.* A first healer 6.5 s behind the tank passes now (5 s): 14 of 60 pulls missed it and 7 of them won. Embers left to their
  tank no longer count as a living wave.

**The analyst's report, checked.** "Cast Misdirection only when the Inferno is the next target": waiting after the landing is worse, the pause must lie before it. "Stand-in
Ember tanks lack heals because prediction and externals ask for a tank": externals go to whoever holds the dragon, and the prediction counts no
Ember for any tank.

**Places:** none new. **Shared code:** none.

**Next 60 pulls at 25H must show** (`--ahead --window`; 25N where named)

| Change | Figure | Round 12 | Must show | Back if |
|---|---|---|---|---|
| 1 | 75% before the third meteor's mark | 17 of 60 | 48 of 60 | under 36: back to phase three |
| 1 | Halion loose, first 10 s | 0.1 s | 0.2 s | over 0.4 s |
| 1 | 75% | 1:49 | 1:39 | the health limits |
| 1 | his health at 0:20, 1:00, 1:45, 4:00 | 94.8, 85.4, 74.9, 47.6% | 94, 84, 73.5, 47% | over 86, 76 or 48.5% at the last three |
| 2 | Infernos late; waves killing three | 20%; 23 | 6%; 10 | over 20% |
| 2 | both hunters 10k or more on it | 48% | 75% | 48% or less: the pause goes, the pull stays |
| 2 | tank's ranged pull within 3 s | hardly any | 80% | under 50%: he stops saving his throw, the pull stays |
| none | dealers stopped for corporeality | 81 s | 60 s, only with the question's yes | over 81 s: Heroism or the pause made it worse |
| none | real Ember tank dead from 6:35 | 1 of 59 | 1 in 10 | over it: round 12's last waves |
| all | 25N | 29 of 30, 4:34 | the same | under 28, or after 4:40 |

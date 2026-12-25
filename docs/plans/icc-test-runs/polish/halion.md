# Polish log: Halion (Ruby Sanctum, 25-man normal and heroic)

Trace slug `halion`, DC scenario `rs-halion`. Raid `rsn` for 25N and 10N, `rsh` for 25H and 10H; pools 1-30 of each,
design A/B/C by (n-1) mod 3. `rsn` wears the gear `icch` wears, `rsh` everything but heroic Ruby Sanctum loot. Tanks and
healers: 25N 2 and 5, 10N 2 and 2, 25H 3 and 5, 10H 2 and 3. Reader `tools/botobs/bosses/halion.py`, tests in
`tools/botobs/tests/test_halion.py`, the planner's in `tools/nativetest/halion_plan_test.cpp`. Mechanics, duties and
probes: `docs/raids/ruby-sanctum/halion.md`. Server facts and probed places: `docs/plans/rs-rebuild/facts/`; the tactic
table with its `(lane may tune)` marks: `docs/plans/rs-rebuild/tactics/halion.md`; the lane's choices and gaps:
`docs/plans/rs-rebuild/b-halion.PLAN.md`.

## State

Rewritten in round 3, on `5f85eeacb` (23 pulls at 25N, 22 valid at 25H).

**Fight model.** Phase one outside to 75%, phase two in the twilight realm to 50%, then both realms at once; berserk
after 8 min. Outside a meteor every 40 s with four arms of flame, on 25H with an Inferno and up to 12 Embers. Combustion
outside and Consumption inside mark a player who carries the blast out of the raid. Inside, one beam on normal and two
on heroic turn through the middle every 29 s from 21-23 s after 75%, whoever is inside; 42-48k every 0.3 s on heroic.
**What kills a normal raid is the dragon's mouth**, his Cleave and breath on whole groups once he turns away from his
tank. **A heroic raid dies the same way, and there he gets loose far more often**: by a stray taunt or threat in phase
one, and by the first dead tank inside. Swings of 34-36k (up to 50k), Cleaves of 22-32k and breaths of 25-39k come so
close together that a full tank dies within 2-4 s.

**Status per composition**

| | Newest build pulled | Valid pulls | Result |
|---|---|---|---|
| 25N A, B, C | `5f85eeacb` | 8, 8, 7 | clean 8, 8, 7, median kill 4:34-4:36 |
| 25H A, B, C | `5f85eeacb` | 8, 7, 7 | no kill |
| 10N, 10H | none | 0 | never pulled |

**The race at 25H.** Health lost per second up to the sixth death, median: 0.218% in phase one, 0.216% in phase two,
0.191% in phase three. A kill at the berserk needs 0.208%. Healthy pulls reach 50% at 3:53-4:30, so at phase three's pace
the kill comes at about 8:20. The raid's own 224k, 178k and 205k a second look like a slump in phase two, but phase one's
figure holds the adds. In phase two 8% of the living damage dealers' time passes before they are inside. The numbers
for the user only count once clean pulls exist.

**Open failures, ranked by cost (25H)**

1. Area shout of the Ember tank turned Halion on the ball: 86 dead, 9 of 22 pulls lost by it. Round 3.
2. The entry at 75%: the first tank alone under a volley, no external, raid stepping out into a breath or a Cleave. In 6
   of 19 entries he was dead within 15 s. Round 3.
3. Tanks out of buttons later on: 84 of 114 tank deaths with none of their own left. Question 1 and 2.
4. The opening: Halion on a healer in the first second, melee in his Cleave during the first lead. Round 3.
5. Consumption patches beside the exit portals: 6 and 4 dead in two pulls. Round 3.
6. Phase three loses 12% of the pace. Cause not known, too few pulls got there with the raid alive.
7. A Flame Breath swept over two hunters 36-44 yd out during a lead (once).

**Where the externals go (25H, up to the 6th death).** Pain Suppression 29 of 34 possible uses, Guardian Spirit 28 of 34,
Hand of Sacrifice 66 of 165; Lay on Hands went to a tank 9 times in 39. When the first tank inside died, of 100 owners of
one 35 were in the other realm with it on cooldown, 34 dead, 21 had it on cooldown after giving it to a tank, and none
had it ready in reach; for the first tank outside 7 of 86 had. 27 of the 108 given to tanks went out within 10 s of an
Inferno turning on him, whatever his health.

**Fixes in place**

| Round | What | Verdict |
|---|---|---|
| before 1, `e1422c816` | damage cooldowns held before 75% and 50% | works |
| before 1, `e1422c816` | Death Grip on Embers, druids shift out of the snare | seen working on 25H, no cost found |
| 1 | twilight tank stands for the next volley from the end of the last | works |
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
| 3 | no area taunt by Halion, all or nobody at the entry, first lead and healers wait, slots off the exits | next build |

**Tried and rejected** (native simulation, `halion_plan_test.cpp`)

- Pulling back to a fixed spot 20 yd past home from 3 yd off (the old rule): the running dragon follows the tank past
  home and never rests there. Leading home without the stop: same, he runs into the tank.
- `WALK_KEEP` at 3.0 yd with the dragon 3-5 yd off home: beams pass 2.4 yd from members; 3.4 keeps 2.5 yd.
- Measuring the beams' speed over 1 s samples: half of all forecasts for the next volley were off by 7.5° or more, the
  worst by 18.5°. A constant: 2.3° and 7.2°.
- The clump's tail side open to 14° with the shorter steps: a slow bot ends 138.8° off his mouth, Tail Lash starts at
  139°. 11° keeps it at 135.8°.
- The exit portals as a hard hazard for a Consumption slot in phase two: carriers pass within 3.2 yd of a beam. Now only
  preferred.

**User answers in force** (`docs/plans/rs-rebuild/rs-rebuild.PLAN.md`). 3: no 30% zone buff on heroic, Halion's health
unchanged. **If clean heroic pulls run out of time, go back to the user with the numbers.** 4: tanks and healers 2 and 5
(25N), 2 and 2 (10N), 3 and 5 (25H), 2 and 3 (10H). 10: Heroism in phase three, one per realm. 15: Death Grip, the
druids' shift and the cooldown hold. **432 c** (`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`): a player a dragon
turns on after his tank died runs to the tank's place until another tank taunts him.

**Open questions**

1. On heroic a tank with full health dies to two or three hits within 2-4 s, and healers react only once he is hurt.
   Other bosses of this fork have *predictive tank healing* (`RaidPredictiveHealing.h`): one or two healers start big
   heals on the tank before the next hits land. Should Halion's tanks get it on heroic? Yes: the tanks should live
   longer, the raid gets less healing. No: the tanks' lives rest on the cooldowns alone. **What it could reach at most:**
   57 of 114 tank deaths (50%), 39 of them (34%) with a single heal; before a pull's 6th death 7 of 11. For 46 no healer
   was alive in range. **Recommended: yes**, for the tank in each realm.
2. Lay on Hands went to tanks 9 times in 39, the rest to others or never. Should the paladins on 25H keep it for a tank
   who falls under a low threshold with no other save up? Yes: one more full heal a paladin for the deaths above. No: it
   stays free for anyone about to die. **Recommended: yes.**

**Figures still open.** The marker's facing against its arms, how far Combustion throws, what a health gate for the
externals at an Inferno would save.

## Round 3

**Read.** Build `5f85eeacb`. 25H: 22 valid pulls, `rsh1` to `rsh22` (A 8, B 7, C 7), named by pool below. 25N: 23 pulls,
scoreboard only. New reader section `--opening`.

**Verdict on round 2** (A, B, C). First tank inside past 4:00 in 4 of 8, 5 of 6, 4 of 5: met in B and C. Dead before
3:00 in 3 of 19, before 0:30 one (`rsh2`): no back-out. Lure: median 4.5, 5 and 5 cone deaths a pull against a goal of
2, but the shout made most of them; a dragon rested over 6 yd off home after a lure in 4 pulls, which meets the back-out by
its letter. It stays, because standing still costs more (432 c) and the pet that drags him before the entry is part of
it. The rest is in the table above.

**Causes and fixes**

1. *Area shout.* Since `decaf4036` the Ember tank casts Challenging Shout or Roar on the first wave, at 0:35-0:48 in
   22 of 22. The core adds the target's reach (18) to its 10 yd, so from the ball it always hits Halion. 11 cones with
   Halion on the shouter killed 86, 25 cones with him on another killed nobody. Now never within 30 yd of him.
2. *Alone inside.* In `rsh1`, `rsh6`, `rsh7` and `rsh22` adds held the tank until 13-16 s after 75%. The volley came at
   21 s, healers and raid could only come out 15-17 s after him, and he was dead 7-13 s after going in. The plan
   believed the clock started with him. Now he goes only when everybody fits before the volley, else after it.
   A human tank who goes in earlier is followed without that wait.
3. *External at the door.* Dealt, then dropped 0.1-0.4 s later because he had stepped through (`rsh9`, `rsh12`,
   `rsh22`). He waits for it, 1.5 s at most.
4. *Into the mouth at the portal.* `rsh19`: a pet had dragged the dragon 10-17 yd, the raid came out beside the led tank
   and a breath killed 9. `rsh15`: a Cleave killed 4 the same way. Healers and raid now wait for a breath to end,
   the raid also for the lead.
5. *Shield Wall never pressed.* A running Last Stand counted as cover, so protection warriors died with Shield Wall
   ready in `rsh1`, `rsh2`, `rsh7`, `rsh19` and `rsh22`. On 25H a button that only adds health no longer counts.
6. *Opening.* Behind a protection warrior the paladin's resistance aura and the first heals turned Halion on a healer in
   the first second in 5 of 7; a priest died at 0:01 in `rsh2` and `rsh17`. And melee ran through his mouth during the
   first lead: a Cleave at 0:05 killed 6 (`rsh17`) and 1 (`rsh14`). Both wait now, melee standing 9 s at most.
7. *Patches at the exits.* `rsh10`: a patch 8 yd from the west exit killed 6 at 4:04, `rsh5` lost 4. Slots keep 12 yd off
   them where the beams allow, portal walks go round patches.
8. *Killing Spree* held until 10 s after a volley starts, 9 s let one hit through (`rsh13`).

The waits in 2, 4 and 6 hold bots still where they stand; the only new walking is the detour round a patch.

**Reader.** Beam hits up to 0.5 s after a volley now count for it.

**Next pulls must show, and when to go back**

| Change | Must show | Back if |
|---|---|---|
| Area taunt | no "turned on him" in `--opening`; no cone deaths 0:30-1:00 (95 now) | Embers kill 3 or more a pull in phase one in 3 of 10 |
| All or nobody | first healer inside at most 5 s after the tank in every entry; tank dead within 15 s of it in at most 1 of 10 (6 of 19 now) | the raid enters over 35 s after 75%, or healthy pulls reach 50% after 4:30 |
| External at the door | missing in at most 2 of 10 (8 of 19 now) | he waits at the portal and still goes without in 3 of 10 |
| Raid waits for breath and lead | no breath or Cleave deaths in the 5 s after the raid enters | he dies in those 4.5 s in 2 of 10 |
| Shield Wall over Last Stand | never left in `--falls` | tanks without a button before 3:30 in more pulls than now |
| Opening | nobody but a tank has Halion over 0.5 s in the first 9 s, no Cleave on others there | the tank dies before 0:15 in 2 of 10, or the 25N kill takes over 5 s longer |
| Slots off the exits | no patch deaths at an exit | a carrier holds it over 12.5 s or is hit by a beam |
| 25N | 8 of 10 clean per design still | a design below that |

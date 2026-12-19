# Polish log: Professor Putricide (25N, 25H)

Trace slug `professor-putricide`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-putricide`: the lower spire, Festergut and Rotface set done,
Festergut and Rotface despawned (a pull of theirs sends him to watch), his state
set back to not started so he resets attackable; dropped in his lab at (4356.6,
3185, 389.4); DC engages him on the main tank once he is attackable; the ICC
zone buff is off, at 30% on 25H from `72e8bfe59` (decision 205). Comps: 25 2
tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/professor_putricide.py` (sections in its docstring,
`--wear` and `--bursts` are the `--summary`), tests in
`tools/botobs/tests/test_professor_putricide.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/professor-putricide.md`. Older rounds:
`history/professor-putricide.md`.

## State

### Fight model

- P1 (100-80%): an Unstable Experiment every 35-40 s, a Volatile Ooze and a
  Gas Cloud in turn; a puddle pair every 35 s from 10 s, its twin landing
  1-4.5 s after the first; the off-tank drives the abomination. P2 (80-35%)
  adds goo and gas bombs. The normal transition stuns raid and adds with
  Tear Gas and he resumes 18-29 s after 80%; on heroic he walks to his table
  and stands there passive, both oozes picking any player, and resumes 40-51
  s after 80%. `ChangePhase` delays the puddle timer with the abilities (24
  s, heroic 49), so no puddle lands in a transition. P3: Mutated Plague
  every 10 s on his victim, tanks swapped by taunt (30 yd); no abomination
  slows a cloud or eats a puddle; live adds stay. Berserk at 10 min.
- Most hits are Nature and Shadow, meeting the lower resistance; Unbound
  Plague, the bomb gas and its explosion and Mutated Plague's raid tick are
  Shadow only.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s after
  the adhesive lands; then it stands 1 s and channels the next adhesive 3 s,
  picking at the end, so a pick within 5 yd erupts within 1 s (65 of 67
  slot-healer hits, `28862ec37`). The eruption (25N 165.75k, 25H 243.75k) is
  split over every unit within 10 yd of the ooze, pets included, with a
  knockback. Blink and Demonic Circle move a rooted victim, root kept. Hand
  of Protection blocks Feign Death. Divine Sacrifice (64205, 2 min cooldown)
  covers one eruption a paladin.
- Cloud: 8.05 yd/s against the kiter's 7, reaching it at 9.4 yd; unslowed
  catches come in 5-10 s whatever the route. Nitro Boosts or Regurgitated
  Ooze (20 s, -50%) save a chase. Caught at s stacks, Expunged Gas hits the
  raid for the per-stack amount (25N 1.5k) times s(s+1)/2. The bloat's own
  ticks kill an unhealed kiter in 2-3 ticks; under a slowed cloud the kiter
  lives if it stays in heal reach. A cloud re-picks 1 s after a catch, a
  bloat run out or a kiter's death, then casts a 3 s Gaseous Bloat.
- 25H transition cloud: hit only by the Gas Variable half, it lives 46-110
  s (a P1 cloud about 15 s, a P2 one 18-50 s); its re-pick comes about 24 s
  after its first bloat, then every 6-12 s as its kiters die. The driver
  meets 80% with a median 63 energy (30-100, `9423e1ad5`; about 67 on
  `6fc91c3e1`), one spit, so the re-pick and early P2 clouds chase
  unslowed until the puddles resume 49 s after 80%; an ooze spit there at
  90+ spends the re-pick's spit too (3 of 30, `6fc91c3e1`). 25H unslowed
  chases are caught 50 of 160, slowed 4 of 131 (`6fc91c3e1`).
- Puddles: 7 stacks at spawn, +1 every 1.5 s to 50, none while Tear Gas
  holds them, radius 2.5 x (1 + 0.2 x stacks): 6 yd, 17.5 at 30, 27.5 at
  50; they box a kiter at the 36 yd rim. P3's reach 28 yd. Slime Puddle
  (25N's hit is named Mutated Slime) costs 5.4-7.2k a second. P3 opens at
  his table; a puddle fouls spot 34 (radius + 11 yd) 6-61 s after his
  first swing, or by 35% (25N, 3 of 26).
- Eat budget: a puddle grows 0.67 stacks a second, an eat takes 3 (all of
  one at 3 or fewer); the driver eats about 25 a minute, so a pair eaten
  as it lands takes 6-8 of a 35 s cycle's 14 eats. Energy leaves only by
  a 45 spit; from 96 it eats nothing (217). An overlapping twin can cover
  every eating spot (round 26).
- A bot preparing a cast runs no triggers until the cast ends; a channel
  blocks its walks. Ritual of Souls clickers (shared Base action) channel
  into the pull, a driver up to 31.5 s (3 of 60 pulls, `6fc91c3e1`).
- Gate (37% at every difficulty, 82% heroic): an add spawns about 7.6 s
  after the cast and lives a median 24-28 s, dying 0-10 s before the next
  cast; the push takes about 10-13.5 s at the add kill rate. A 45 s hold
  costs a median 1.25% on 25H (`ba5375e96`).
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); 16 yd/s; an eat gives 4 energy and costs it about
  4.85k (25N) or 6.2k (25H) of Slime Puddle; nothing heals it, and a new
  one starts at 0 energy. Slashes land within 5.2 yd of an add, 9.0 of
  him (p90).
- Tanks: a soulstoned bot tank stands up 0.2-0.6 s after dying; braked
  (`pp.brake`), one stands still.
- Healers: never under 20% mana alive, casting 93-100% of their time; moving
  about half the time under 80% raid health. A priest in Spirit of
  Redemption counts alive for 15 s.
- Mutated Plague: lasts 180 s, so P3 holds of 3+ applications pile stacks;
  removal heals him per stack whether by expiry or death. A sharer's
  health model reads 0% with no hand or Pain Suppression ready.

### Status on the newest build (`6fc91c3e1`, round 26's code)

Clean kills of 10, closest health.

| Design | 25N | 25H |
|---|---|---|
| A | 5/10, closest wipe 1.3% | 0/10, closest 31% |
| B | 1/10 (2 kills), closest wipe 0.2% | 0/10, closest 34% |
| C | 5/10 (6 kills), closest wipe 3.8% | 0/10, closest 15% |

25N median 8:05; of 17 wipes 2 in P1 (a driver stuck in a Ritual of Souls
channel), 3 in P2 (3:53-5:37), 12 in P3 (7 under 6%). 25H median 3:55, 7
pulls near or past 35%. Deaths, 25N: his melee 185, Mutated Plague 93,
Mutated Slime 81, Expunged Gas 73 (4 pulls), Transformation 34. 25H:
Expunged Gas 380, Eruption 158, his melee 97, Bloat 85, Transformation 84.

### Open failures, ranked

Pulls missed by `--guide` on `6fc91c3e1`, read by round 27's reader (60
pulls; 25N, 25H):

1. **Gas cloud kited** 31 (4, 27), **kiters healed** 14 (2, 12): 25H
   transition re-picks and early P2 clouds unslowed (question 1).
2. **Plague holders healed** 14 (11, 3), with 25N P3 tank deaths: his melee
   185 (20 pulls), Mutated Plague 93 (9); tanks take 28-34k swings and die
   walking to stands, stacks 4-6. Not root-caused.
3. **No add at a transition** 13 (6, 7): no window before the 45 s cap.
4. **242/296 no heroic ooze spit** 7 (25H; round 27). **240 Blink** 7
   (1, 6), off-tank in taunt range 6 (5, 1), Divine Sacrifice 5 (3, 2).
5. 252 4 (3, 1), 237 stacked 4, rides 3 (2, 1; the Ritual channel, round
   27), 236 3, out of puddles 3, 239 3 (2, 1), slash 2, 237 kited through
   2, table side 1, Bloodlust 1, Hand of Protection 1, healers off the
   stack 1, 237 melee off a picking cloud 1.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-19 | Bookings, cloud spits, stackers stay, the video guide (62), covers, heals, kite walks, slot healers (215), no eat past 100 (217) | hold (history) |
| 20-21 | The animated guide (235-242); slot healers dodge eruptions; Blink ±90 degrees; 252; the slash on anything in reach | hold: 252 60 to 2, slash 23 to 1 |
| 22-24 | A P3 tank off him walks back into taunt range, wading puddles; 271, 281, pets off him in the gate; 280 backed out | hold: taunt range 23 to 4 pulls |
| 25 | The driver eats from the meal spot least inside other puddles; a slowed kite ranks ends with an onward slowed leg first | meal spot holds (out of puddles 3); onward leg backed out in 27 |
| 26 | Slot healers keep 12 yd off an ooze picking its victim; 294 | holds: healers off the stack 16 to 1 |
| 27 | The driver cuts a cast blocking its drink walk; no heroic P1 ooze spit (296); the onward-leg rank backed out | pending |

### Rejected

- Waiting a booking out; spitting on any cloud once up; snares on the adds
  (set -362); Hand of Freedom on the kiter; rings at 12 and 22 yd (round
  2); stacking during the adhesive's cast (no victim until it ends).
- A smarter kite leg against an unslowed cloud: caught as fast in the sim
  (rounds 4, 13); Nitro timing for it (round 19: on cooldown in 3 of 20).
- Releasing a far staying healer to its slot (8); Fury warriors and
  ferals as sharers (guide, animated): no taunt.
- Dotting the green ooze at a transition before the Variables (guide);
  spitting past 45 yd (13); a healer on the abomination (181).
- Nitro only within 15 yd of the cloud or on long stack walks (10): too
  late. The boss as a kite hazard (10): kiters turned into the cloud.
- Healing every bloated kiter first (16): an unslowed one only lives to
  the catch.
- Vanish, Divine Shield or Ice Block on the ooze, color-only picks, the
  sunder split, Revitalize (animated).
- Gas Variable bots in reach of the 25H transition cloud (22): it still
  outlives its re-pick.
- Saving energy from 82% for the transition cloud (280): the P1 cloud
  caught 41 of 67 chases from 82% to 80% (round 24).
- Wider P3 reach rings (24): none had a point the 13 yd ring lacked.
- A slowed kite ranking ends with an onward slowed leg first (25-26):
  kiters dying with 10 or fewer dead 2 to 7, slowed catches 7, 25H boxed
  14 to 29 (round 27).

### The user's answers in force

- ICC zone buff off (decision 1), 30% on 25H (205); 25n and 25h first,
  then the 10n and 10h checks; two tanks and five healers at 25, two and
  two at 10 (decisions 7, 61).
- The loop runs without asking (decision 12).
- Stackers stay on the ooze's target until it dies (38); two healers stay
  at their slots, at every size (215, 241).
- The video guide's tactics (62): the abomination ridden all of P1-P2 at
  every difficulty.
- Each puddle pair eaten whole as it lands (252, replacing 235 and 243's
  leftover size); the first puddles land where 236 puts them (271).
- The animated guide (236-242): him tanked beside the puddle being eaten,
  the raid stacked on him near his table (236); heroic transitions stacked
  before the pick, the cloud kited through the stack, melee on a new cloud
  1.5 s (237, heroic only); Unbound Plague passed from the 8th second in
  P1-P2, bouncing in the P3 pack (238); P3 by his table with Pain
  Suppression on sharers (239; checked from his first P3 swing until a
  puddle fouls spot 34, 294); Blink away from the ooze (240); slash while
  eating, no heroic ooze spit from 82%/37% (242) nor in P1 (296), normal
  lust after Tear Gas (242). Lanes may tune (243): decision 199, the pass
  second (6-10), the 1.5 s. The 1.5 s window and the pre-stack 12 yd south
  of his table stay as built (282, 283).
- 280 backed out by its own condition (round 24): the driver spends as
  under 242 again.
- Raid covers in Putricide's own code (74); soulstones behind a setting
  (75), off (132); Mutated Plague holders healed first (76); pets on the
  stack (110); Nitro Boosts on the kites (114). Decision 107's skips stay.
- Every mechanic polished until done in every pull it applies to, worst
  first (127, 131); the stuck rule waived for the kites (165).
- A healer bot in reach heals a slowed cloud's kiter first while fewer
  than 2 direct heals are on it, never more than half the other living
  healers (199, narrowing 180).
- The driver stays out of slime puddles except its meal, never eating past
  100 energy; no healer on it (181, 217).
- The hold before each transition and its check: 82% on heroic only, 37%
  at every difficulty, adds holding it 45 s at most (182, 281).
- No done call.

### Open questions

Answered: no heroic ooze spit in P1 (decision 296, built in round 27).

1. **25H: both transition spits for its cloud?** (round 27) On `6fc91c3e1`
   the transition's unslowed chases killed 0-23 a pull (median about 5),
   its slowed ones none. A pull meeting 80% with 87 or more slowed 2
   chases only where it spat no ooze: icch4, icch9 and icch16 (95-100
   energy) spat the transition's ooze as the 90 rule allows and lost the
   re-pick's spit (16, 17, 11 dead); most pulls met 80% with about 67, one
   spit. Transition eruption deaths were 0-6 with the ooze slowed (icch4
   6) and 0-6 without. Options: (a) keep; (b) on heroic no ooze spit in
   the 80% transition until he resumes; (c) (b), and the 82% hold lasting
   until the driver has 90 energy, within its 45 s cap (about 6 eats from
   67, one pair). Recommend (c): the hold costs about 1.25% per 45 s and
   25H wipes come far before the berserk (median 3:55).

## Round 27 (build `6fc91c3e1`, round 26's code)

**Read:** window reports `w174-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide`, `--chases`, `--abom` and
`--transition` over all 60; scratch: each driver's first `icc putricide
abomination` move and its cast from the pull's first snapshot, the 25H
transition's ooze spits and energy at 80%, slowed-chase kiter deaths by
raid dead.

**Deaths** (25N, 25H): his melee 185 (20 pulls), 97; Mutated Plague 93
(9), 18 (1); Mutated Slime/Slime Puddle 81 (15), 16; Expunged Gas 73 (4),
380 (27); Transformation 34, 84; Choking Gas Explosion 26, 29; Eruption
23, 158 (24); Malleable Goo 15, 6; Bloat 11, 85; Unbound Plague 0, 19.
25N killed 13, 11 clean; wipes 2 in P1, 3 in P2, 12 in P3. 25H closest
15% (icch30, C).

**Verdict on round 26:**

- **Idle-ooze hazard for slot healers:** holds. Healers off the ooze stack
  16 to 1 pull (icch4; target 6). 25N early P2 wipes 3, inside the
  back-out. 25N clean kills 12 to 11, 2 P1 wipes coming from fix 1's bug.
- **Onward-leg rank (round 25):** its back-out met; backed out (fix 3).
- 239 3 read anew (target 2), 252 4 (3), out of puddles 3 (met), boxed
  slowed chases 18 25N (met) and 29 25H (14).

**1. A driver channelling Ritual of Souls never drinks** (abomination
rides 3: iccn30, iccn14, icch6, wiping at 88%, 85% and 82%). The druid
driver clicked the warlock's portal before the pull (shared Base
`RitualOfSoulsActions.cpp`, its trigger needing no combat), and its
channel (58887) ran from the pull's first snapshot to 30.3-31.5 s.
`IccPutricideWalkAction::WalkTo` refuses while
`IsMovementPreventedByCasting()`, so the drink walk never reached MoveTo
(no `move` row); it first rode at 0:47-0:48 against about 0:17 elsewhere,
other drivers walking by 0.2-0.6 s. Bug. Fix: the Drink walk interrupts a
non-melee cast blocking it, then walks. Every difficulty and size.
Non-driver clickers channel up to 18 s into pulls too: shared code, left
(boss doc Known gaps).

**2. No heroic ooze spit in P1 (decision 296).** `GetPpAbomPlan` holds the
ooze spit on heroic in P1, as under the gate. On `6fc91c3e1` 7 25H pulls
spat on a P1 ooze (icch1, 12, 13, 18, 22, 23, 26); icch1, 13, 18 and 23 met
80% with 30-38 energy and no slowed transition chase.

**3. Onward-leg rank backed out.** Its back-out met: slowed catches 7 (3,
4), kiters dying in a slowed chase with 10 or fewer dead 7 (iccn6 1:37,
icch6 1:19, icch13 2:45, icch11 3:11, icch28 2:24, 2:36, 6:56) against 2;
25H boxed slowed chases 14 to 29 (24 before the rank), 25N 19 to 18 (23).
The rank demotes the healer bucket: those kiters had 2 healers in reach
35-50% of their chase. `SlowedKite` ranks by bucket and score again;
`SlowedLegOpen` stays.

**4. Reader fixes.** 239's first P3 swing could be the one crossing 35%
(iccn3, iccn6, 0.0-0.1 s after): it reads his first swing 10 s or more
after 35% (`resumed_at`), 5 fails to 3. `242/296 no heroic ooze spit`
counts P1 from the pull, not from 82%, and shows the 80% transition's
ooze spits apart: 7 of 30 25H pulls fail, 3 more spat only in the
transition. `--abom` names the first drink
walk and a cast the driver held from the pull.

**Not picked:** the 25H transition ooze spit at 90+ (icch4, icch9, icch16,
16, 17 and 11 dead to the unslowed re-pick): the 90 rule allows it, so a
rule change (question 1). 25N P3 tank deaths and plague holders: tanks
take 28-34k swings and die walking to stands, stacks 4-6, no root cause
read. No add at a transition 13 (the cap); Blink 7, off-tank in taunt
range 6, 237 pre-stack 4, not root-caused.

**Reader:** the above, tests for the P1 count with the transition apart,
the swing crossing 35% and the held cast.

**Next window should show:** abomination rides failing 0 (3), every first
drink walk within 1 s of the pull, no 25N P1 wipe (2); 242/296 failing 0
(7), the 25H driver meeting 80% with a median 70+ (about 67), no 25H
eruption death before 80%; slowed-chase kiter deaths with 10 or fewer
dead under 4 (7), slowed catches under 7 (7), boxed slowed chases at most
23 (25N) and 24 (25H); healers off the stack at most 3 (1), 239 at most
3; 25N 11+ clean kills. Back-outs: the drink walk's interrupt needs none
(a bug fix); 296 is the user's. No retunes.

**Shared code:** none touched; the Ritual of Souls clickers' channel into
the pull is shared Base behaviour, flagged. **Questions:** State 1.

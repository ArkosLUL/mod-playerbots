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
  the adhesive lands (0.6-1 s if picked near it), the next adhesive 4.0 s
  later. The eruption (25N 165.75k, 25H 243.75k) is split over every unit
  within 10 yd of the ooze, pets included, with a knockback. The adhesive's
  3 s channel picks its target at its end. Blink and Demonic Circle move a
  rooted victim, root kept. Hand of Protection blocks Feign Death. Divine
  Sacrifice (64205, 2 min cooldown) covers one eruption a paladin.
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
  meets 80% with a median 63 energy (30-100, `9423e1ad5`), one spit, so
  the re-pick and early P2 clouds chase unslowed until the puddles resume
  49 s after 80%.
- Puddles: 7 stacks at spawn, +1 every 1.5 s to 50, radius 2.5 x (1 + 0.2 x
  stacks): 6 yd, 17.5 at 30, 27.5 at 50; they box a kiter at the 36 yd rim.
  P3's reach 28 yd. Slime Puddle (25N's hit is named Mutated Slime) costs
  5.4-7.2k a second.
- Eat budget: a puddle grows 0.67 stacks a second, an eat takes 3 (all of
  one at 3 or fewer); the driver eats about 25 a minute, so a pair eaten
  as it lands takes 6-8 of a 35 s cycle's 14 eats. Energy leaves only by
  a 45 spit; from 96 it eats nothing (217).
- A bot preparing a cast runs no triggers until the cast ends.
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

### Status on the newest build (`9423e1ad5`, round 24's code)

Clean kills of 10, closest health.

| Design | 25N | 25H |
|---|---|---|
| A | 3/10, closest wipe 1.1% | 0/10, closest 35% |
| B | 5/10, closest wipe 15% | 0/10, closest 36% |
| C | 6/10, closest wipe 2.5% | 0/10, closest 12% |

25N median 8:10, 2 wipes past the berserk; 25H median 3:47, his health a
median 69-73% per design, 1 pull never at 80%.
Deaths, 25N: his melee 143, Mutated Plague 118, Eruption 58, Malleable Goo
40, Mutated Slime 38, Expunged Gas 33, Choking Gas Explosion 29. 25H:
Expunged Gas 363, Eruption 154, Transformation 120, his melee 113, Bloat
79, Slime Puddle 20.

### Open failures, ranked

Pulls missed by `--guide` on `9423e1ad5` (60 pulls; 25N, 25H):

1. **Gas cloud kited** 32 (4, 28), **kiters healed** 15 (4, 11): 25H
   transition re-picks and early P2 clouds unslowed (question 2); slowed
   kites boxed in (round 25).
2. **Abomination out of puddles** 26 (9, 17): eating at the meal's centre
   inside the other puddle (round 25).
3. **239 by his table** 26 (24, 2): question 1.
4. **Healers off the ooze stack** 18 (8, 10): slot healers hit 1-10 yd off
   with no dodge walk, and a dead slot healer.
5. **No add at a transition** 14 (7, 7): no window before the 45 s cap.
6. **Plague holders healed** 10 (9, 1), **240 Blink** 9 (5, 4).
7. 242 slash 6, Divine Sacrifice 6, off-tank in taunt range 5 (4, 1), 25H
   237 stacked 5, 252 3 (1, 2), 25N lust 2, 25H 237 kited through 1.
8. 25N P2 wipes 6 at 4:30-6:17 (3), eruptions and goo on the stack:
   normal's P1-P2 code unchanged since `ba5375e96`, so watched.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-8 | Walks take over a same-priority booking; spits on a cloud chasing above 2 stacks, off Tear Gas, an ooze last; the spot moves for 2 yd more only; stackers stay (`pp.stay`) | hold; staying costs reach |
| guide | The video guide (62) | 25N 8 clean kills (`f1cd37a61`) |
| 10-13 | Covers, holder heals, soulstones, pets; dodgers clear a re-picking cloud; casts woken; forced kite walks, Nitro after, wading before turning back; the gate's lead | hold, partly; round 10's layout replaced |
| 15-18 | A riding tank waits on a pending rise; `close`; `leave`; Hand of Protection blocked; Blink off a covered landing; heal first, no Ice Block, `hold`/`reach` for a slowed cloud's kiter | hold; Feign Death 5 to 1 |
| 19 | Two slot healers (215); no eat past 100 (217); burst on both adds; the phase never falls back; slowed kites clear of other victims | slot healers fixed in 20 |
| animated | Decisions 235-242 | 235 replaced by 252 |
| 20 | Slot healers dodge eruptions; Blink at ±90 degrees | healers off the stack 48 to 22, Blink 11 to 8 |
| 21 | 252; eating, the slash takes anything in reach | holds: 252 60 to 2, slash 23 to 1 |
| 22 | A P3 bot tank off him walks back into taunt range; 271 | holds: taunt range 23 to 10 pulls |
| 23 | 280, 281; a braked bot's pets off him in the gate | 280 backed out; 281 and pets hold |
| 24 | 280 backed out; a reach-walking P3 tank wades puddles | holds: taunt range 9 to 4 pulls; 82-80% catches 41 to 1, Expunged Gas still 363 |
| 25 | The driver eats from the meal spot least inside other puddles; a slowed kite ranks ends with an onward slowed leg first | pending |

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
  Suppression on sharers (239); Blink away from the ooze (240); slash
  while eating, no heroic ooze spit from 82%/37%, normal lust after Tear
  Gas (242). Lanes may tune (243): decision 199, the pass second (6-10),
  the 1.5 s. The 1.5 s window and the pre-stack 12 yd south of his table
  stay as built (282, 283).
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

Answered: 280-283 (round 22's four).

1. **239: P3 by his table once puddles foul it?** 239 fails 24 of 25 25N
   pulls reaching P3 (`ba5375e96`). He starts P3 at his table, but nobody
   eats P3's puddles, which foul spot 34 25-60 s in, and the spot moves
   off (iccn4 on `8a026e2a0`: 12% of P3 within 30 yd). Options: (a) keep; (b) hold spot 34
   through the puddles, the tanks and melee standing in growing Slime
   Puddle; (c) the check reads P3's start only: by the table at his first
   P3 swing and until a puddle fouls spot 34. Recommend (c): standing in a
   growing puddle costs more than the table gains, and the line then reads
   what the bots can do.
2. **25H: no heroic ooze spit in P1?** On `9423e1ad5` unslowed 25H
   transition re-picks and early P2 clouds cost 321 of the 363 Expunged
   Gas deaths (Fight model). The first transition chase ran unslowed in 3
   of 29 pulls, each meeting 80% with 30-34 energy after a P1 ooze spit at
   88-96 (6 pulls spat on one); no 25H eruption killed before 80%, and 280
   showed the P1 cloud needs its spit from 82%. Options: (a) keep; (b) on
   heroic no ooze spit in P1 either (242 bars it from 82%). Recommend (b):
   no deaths seen to cost, and those pulls keep their transition spit.

## Round 25 (build `9423e1ad5`, round 24's code)

**Read:** window reports `w166-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide` and `--chases` over all 60;
scratch counts of the abomination's Slime Puddle by where it stood and a
replay of the new meal spot over its ticks, slowed chases' `pp.kite`
branches after the spit, 25H energy at 80% and each spit, the transition
cloud's life, slot healers at each eruption, P3 tanks at each taunt-range
miss.

**Deaths** (25N, 25H): his melee 143, 113; Mutated Plague 118, 19;
Eruption 58, 154; Malleable Goo 40 (6 pulls), 3; Mutated Slime/Slime
Puddle 38, 20; Expunged Gas 33, 363; Choking Gas Explosion 29, 15;
Transformation 19, 120; Bloat 10, 79; Adhesive 0, 19; Unbound Plague 0,
11. 25N killed 15, 14
clean; 6 wipes in P2 at 4:30-6:17 to eruptions and goo on the stack, 2 at
the berserk. 25H closest 12% (icch12, C), 5 pulls reaching P3.

**Verdict on round 24:**

- **Wade** (25N): holds. Off-tank in taunt range 9 to 4 pulls (1 on 25H),
  7 of 273 applications (18), 3 after a reach walk and a dodge (16);
  Mutated Plague 227 to 118, plague holders healed 12 to 9, Mutated Slime
  61 to 38, clean kills 11 to 14; berserk wipes 1 to 2 (target at most 1).
  Back-out clear.
- **280 backed out** (25H): holds. From 82% to 80% 31 chases, all slowed,
  1 caught (67, 41 caught); 252 10 to 2, Slime Puddle 48 to 20, 1 pull
  never at 80% (7), medians 69-73% (78-80%). Missed: Expunged Gas 363
  (under 300), the heroic gate 7 (at most 5), the pre-stack 5 (at most 3):
  the catches moved to the transition re-pick and early P2 (question 2).

**1. The driver eats from the meal's centre inside another puddle**
(abomination out of puddles 26: 9, 17). Its Slime Puddle: 18,783k from
meals, 2,108k from other puddles, 1,528k (72%) of that standing at a
meal's centre. iccn27: a pair landed at 0:10.8 and 0:11.0, 6.3 yd apart;
it ate the first from its centre, inside the second, ticked by both from
0:19.9 to 0:22.9. Bug: with no spot clear by 1 yd (an overlapping pair),
`GetPpAbomPlan` (`PutricideAbomination.cpp`) sent it to the meal's centre.
Fix: `LeastFouledMealSpot` takes, of the centre and rings 2 yd apart (16
bearings) within its eat reach, the point farthest out of every other
puddle that still eats the meal (nearer its centre than any other's,
inside the kite disk), staying put where it stands already eats clear of
them or within 1 yd of that point's clearance. Replay: 86 of 256 centre
ticks (504k) avoided, 146 shallower; pulls failing about 26 to 16. Every
difficulty.

**2. A slowed kite boxes itself in** (gas cloud kited 32). With its bloat
above 2 stacks, 23 of 136 25N slowed chases and 24 of 110 25H fell back to
an unslowed pass 2+ s after a spit whose slow covers the bloat; 4 of the 7
slowed catches were among them. icch27 1:20: `hold`, `reach`, `hold` to
1:25.9, then `back`, `wall`, caught 1:27.4 at 7 stacks, 19 dead; iccn23
5:32 the same, 19 dead. Bug:
`SlowedKite` (`PutricideKite.cpp`) ranks a hold or leg by its healer bucket
only, so it takes an end from which no slowed leg is left. Fix:
`OnwardLeg` checks, from each end with the cloud closed in for the time to
reach it, whether one of 18 legs still keeps the gap clear of hazards and
other victims; holds and legs leaving one rank first, the healer bucket
second. Every difficulty, the heroic transition's stack bucket too.

**Not picked:** 239 26 (question 1); 25H unslowed re-picks (question 2);
healers off the ooze stack 18 (mixed: slot healers hit 1-10 yd off with no
dodge walk, a dead slot healer); no add at a transition 14 (no window
before the cap); 25N's early P2 wipes (normal's P1-P2 code unchanged since
`ba5375e96`, watched).

**Reader:** `--chases` marks `boxed N`, the kiter's unslowed `pp.kite`
legs while its bloat is above 2 stacks, from 2 s after the first spit cast
at most 6.25 s before the bloat (an earlier one's slow ends first, so the
bot kites unslowed by design), and counts the boxed slowed chases and
their catches. Tests.

**Next window should show:** abomination out of puddles at most 16 pulls
(26), 252 at most 3 (3); boxed slowed chases under 12 25N and 12 25H (23,
24), slowed catches under 7 (7), slowed-chase kiter deaths under 30 (30),
237 kited through at most 1 (1); 25N clean kills 14+, early P2 wipes at
most 3 (6), berserk wipes at most 1. Back-outs: the meal spot if 252 fails
5+ or out of puddles 26+; the onward-leg rank if slowed catches pass 7 or
slowed-chase kiter deaths pass 30. No retunes.

**Shared code:** none. **Questions:** State 1, 2.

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
  s after 80%. P3: Mutated Plague every 10 s on his victim, tanks swapped
  by taunt (30 yd); no abomination slows a cloud or eats a puddle; live
  adds stay. Berserk at 10 min.
- Most hits are Nature and Shadow, meeting the lower resistance; Unbound
  Plague, the bomb gas and its explosion and Mutated Plague's raid tick are
  Shadow only.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s after
  the adhesive lands (0.6-1 s if picked near it), the next adhesive 4.0 s
  later. The eruption (25N 165.75k, 25H 243.75k) is split over every unit
  within 10 yd of the ooze, pets included, with a knockback; it hits 96-99%
  of stackers within 10 yd at the landing, 16-20% past 25 yd (`3a80eba9f`).
  The adhesive's 3 s channel picks its target at its end. Blink and Demonic
  Circle move a rooted victim, root kept. Hand of Protection blocks Feign
  Death.
- Divine Sacrifice (64205): a 2 min cooldown, so one eruption a paladin.
- Cloud: 8.05 yd/s against the kiter's 7, reaching it at 9.4 yd; unslowed
  catches come in 5-10 s whatever the route. Nitro Boosts or Regurgitated
  Ooze (20 s, -50%) save a chase. Caught at s stacks, Expunged Gas hits the
  raid for the per-stack amount (25N 1.5k) times s(s+1)/2. The bloat's own
  ticks kill an unhealed kiter in 2-3 ticks; under a slowed cloud the kiter
  lives if it stays in heal reach. A cloud re-picks 1 s after a catch, a
  bloat run out or a kiter's death, then casts a 3 s Gaseous Bloat.
- 25H transition cloud: hit only by the Gas Variable half, it lives 60-80 s
  (a P1 cloud about 15 s); its re-pick comes about 24 s after its first
  bloat. The abomination met 80% with a median 63 energy (34-95) on
  `7f46b4b07`: one spit.
- Puddles: 7 stacks at spawn, +1 every 1.5 s to 50, radius 2.5 x (1 + 0.2 x
  stacks): 6 yd, 17.5 at 30, 27.5 at 50; they box a kiter at the 36 yd rim.
  Slime Puddle (25N's hit is named Mutated Slime) costs 5.4-7.2k a second.
- Eat budget: a puddle grows 0.67 stacks a second, an eat takes 3 (all of
  one at 3 or fewer); the driver eats about 25 a minute (`fffd5c2d1` and
  before), so a pair eaten as it lands takes 6-8 of a 35 s cycle's 14
  eats. Energy leaves only by a 45 spit; from 96 it eats nothing (217).
- A bot preparing a cast runs no triggers until the cast ends.
- Gate (heroic only): an add spawns about 7.6 s after the cast and lives a
  median 24-28 s; the push 82% to 80% takes a median 13.5 s; a 45 s hold
  costs him about 1.3%.
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); 16 yd/s; an eat gives 4 energy and costs it about
  4.85k (25N) or 6.2k (25H) of Slime Puddle; nothing heals it, and a new
  one starts at 0 energy. Slashes land at p50 4.0 yd (p90 5.2, max 7.3) on
  an add, 5.7 (9.0, 11.8) on him.
- Tanks: warlock bots soulstone them; a soulstoned bot tank stands up 0.2-0.6
  s after dying; braked (`pp.brake`), one stands still.
- Healers: never under 20% mana alive, casting 93-100% of their time; moving
  about half the time under 80% raid health. A priest in Spirit of
  Redemption counts alive for 15 s.
- Mutated Plague: removal heals him per stack whether by expiry or death.

### Status on the newest build (`7f46b4b07`, round 21's code)

Clean kills of 10, closest health.

| Design | 25N | 25H |
|---|---|---|
| A | 0/10, closest 0.2% | 0/10, closest 30% |
| B | 2/10 (2 and 3 deaths) | 0/10, closest 70% |
| C | 0/10, closest 4.7% | 0/10, closest 30% |

25N median 8:04, boss health median 11% (A) and 17% (C), 25 pulls
reaching P3; 25H median 3:23, 71-75%, 4 reaching P3. Deaths, 25N: his
melee 301, Mutated Plague 270, Expunged Gas 81, Mutated Slime 78, Eruption
46, Choking Gas Explosion 41, Transformation 30. 25H: Expunged Gas 434,
Eruption 140, his melee 117, Transformation 97, Bloat 79, Slime Puddle 21.

### Open failures, ranked

Pulls missed by `--guide` on `7f46b4b07` (60 pulls; 25N, 25H):

1. **Gas cloud kited** 42 (14, 28), **kiters healed** 21 (4, 17): 25H
   transition clouds re-pick unslowed (question 1); 25N clouds left from
   35% chase in P3 (question 2).
2. **239 by his table** 27 (23, 4): nobody eats P3's first pair, which
   fouls spot 34 about 25 s in.
3. **Off-tank in taunt range** 24 (23, 1), **plague holders healed** 23
   (22, 1): round 22.
4. **Abomination out of puddles** 26 (14, 12), most at 10-18%.
5. **Healers off the ooze stack** 14 (5, 9): slot healers' late step.
6. **240 Blink** 8 (2, 6); 25H **gate**, **237 stacked** 3, **ride**,
   **252**, **236** 2, **237 melee** 1; 25N **Divine Sacrifice** 2, **242
   slash**, **lust** 1.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-8 | Stack, plague and kite walks take over a same-priority booking; spits only on a cloud chasing above 2 stacks, never under Tear Gas, on an ooze once every cloud's slow covers its chase; with no spot clear, the spot moves only for 2 yd more; stackers stay until the ooze dies (`pp.stay`), a staying healer in heal reach of the player he hits | hold; staying costs reach |
| guide | The video guide (decision 62) | 25N 8 clean kills on `f1cd37a61`; the gate fails most pulls |
| 10-13 | Covers, holder heals, soulstones, pets; dodgers clear a re-picking cloud; Divine Sacrifice off the adhesive's channel; the holder's stand re-aimed; casts woken; kite walks forced, Nitro after; kite legs wade before turning back; the gate's lead from the add kill rate | hold; round 10's layout replaced (`animated`), 11 and the gate partly |
| 15-18 | A riding tank waits up to 3 s on a pending rise; `close`; `leave`; the gate on heroic only; the class Hand of Protection blocked; Blink off a covered landing; heal first and no Ice Block only for a slowed cloud's kiter, which holds or takes the `reach` leg | hold; Feign Death 5 to 1 |
| 19 | Two slot healers (215); no eat past 100 energy (217); Aspect of the Wild; burst on both adds; the gate's cap keeps the experiment hold; the phase never falls back; slowed kites clear of other victims | slot healers fail 48 of 60 (round 20) |
| animated | Decisions 235-242 | 235 floods the room (now 252); spit hold passes |
| 20 | Slot healers dodge eruptions, woken from a cast; Blink turned to ±90 degrees | healers off the stack 48 to 22, Blink 11 to 8; its Eruption back-out clear (22) |
| 21 | Decision 252: each puddle eaten whole as it lands, the smallest first; eating, the slash takes anything in reach; no stack or seat in Spirit of Redemption | holds: 252 60 to 2, 236 59 to 2, slash 23 to 1, healers off the stack 22 to 14 |
| 22 | A P3 bot tank off him walks back into taunt range; the opening ignores puddles (271) | pending |

### Rejected

- Waiting a booking out; spitting on any cloud once up; snares on the adds
  (set -362); Hand of Freedom on the kiter; rings at 12 and 22 yd (round
  2); stacking during the adhesive's cast (no victim until it ends).
- A smarter kite leg against an unslowed cloud: caught as fast in the sim
  (rounds 4, 13); Nitro timing for it (round 19: on cooldown in 3 of 20).
- Releasing a far staying healer to its slot (round 8).
- Fury warriors and ferals as sharers: no Defensive Stance or Bear Form
  taunts (rounds guide, animated).
- Dotting the green ooze at a transition before the Variables (round
  guide); spitting past 45 yd (13); a healer on the abomination (181).
- Nitro only within 15 yd of the cloud or on long stack walks (round 10):
  too late. The boss as a kite hazard (10): kiters turned into the cloud.
- Healing every bloated kiter first (round 16): an unslowed one only lives
  to the catch.
- Vanish, Divine Shield or Ice Block on the ooze, color-only picks, the
  warrior sunder split, Revitalize (round animated): the server re-picks
  on none, picks any player, stacks Slash with Sunder; energy was not short.
- Gas Variable bots in reach of the 25H transition cloud (22): it still
  outlives its re-pick.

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
  leftover size); the first puddles land where 236 puts them (271,
  retiring 109).
- The animated guide (236-242): him tanked beside the puddle being eaten,
  the raid stacked on him near his table (236, replacing 9 and 122's P1-P2
  half); heroic transitions stacked before the pick, the cloud kited
  through the stack, melee on a new cloud 1.5 s (237, heroic only); Unbound
  Plague passed from the 8th second in P1-P2, bouncing in the P3 pack
  (238); P3 by his table with Pain Suppression on sharers (239, replacing
  122's P3 half); Blink away from the ooze (240, replacing 130); slash
  while eating, no heroic ooze spit from 82%/37%, normal lust after Tear
  Gas (242). Lanes may tune (243): decision 199, the pass second (6-10),
  the 1.5 s.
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
- The hold before each transition and its check run on heroic only (182).
- No done call.

### Open questions

Answered: 241, 252 (and the trimmed-pair question), 271 (109's wall).

1. **25H transitions: both spits on the cloud, energy saved from 82%?**
   Expunged Gas killed 434 on 25H: the transition cloud's re-pick ran
   unslowed in 26 of 29 transitions, caught at 4-9 stacks: one spit
   (fight model) where 242 wants 90 energy and a spit per add. Options:
   (a) keep; (b) from 82% on heroic the driver spits on nothing until the
   transition, then on its cloud only, first bloat and re-pick: a P1
   cloud alive at 82% and the transition ooze go unslowed (the stack meets
   the ooze, 237), and the gate's hold leaves a pair's 6-8 eats (24-32
   energy) to reach 90; (c) (b)'s transition half alone, which helps only
   the 2 of 29 met with 90+. Recommend (b); back out if 25H Expunged Gas
   stays over 300 or catches outside transitions double.
2. **The 37% hold on normal too (182)?** 14 of 20 25N catches came in P3
   from the cloud left over from 35%: Tear Gas stuns it through the
   transition, and in P3 no abomination slows it. Holding damage on him
   from 37% until it dies (45 s at most) removes that chase; at 82% the
   abomination still slows P2's clouds. Recommend: the 37% hold and its
   `--guide` line on normal; 82% stays heroic only.
3. **The heroic 1.5 s melee window on every pick, not only a new
   cloud's?** A re-pick is the same 3 s Gaseous Bloat cast. Recommend keep.
4. **The heroic pre-stack 12 yd south of his table, not on him?** Inside
   the probed disk, 8 yd from spot 22; fouled or over 13 yd from the spot,
   the stack takes the spot, about 20 yd from him. Recommend keep.

## Round 22 (build `7f46b4b07`, round 21's code)

**Read:** window reports `w159-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide` over all 60; scratch counts
of P3 tank distances with their `pp.brake` notes, stacks per application,
transition energy and bloat slows, cloud health over time, Gas Variable
damage by target, catches by phase.

**Deaths** (25N, 25H): his melee 301, 117; Mutated Plague 270 (25N, 15
pulls); Expunged Gas 81, 434; Mutated Slime/Slime Puddle 78, 21; Eruption
46, 140; Transformation 30, 97; Bloat 20, 79; Choking Gas Explosion 41
(25N). 25N killed twice (B: iccn2, 3 deaths; iccn11, 2), closest wipes
0.2% (A) and 4.7% (C); 25H closest 30%.

**1. The off-tank out of taunt range** (new line 24, plague holders healed
23; Mutated Plague 270 and his melee 301 on 25N). In P3 the tank not
holding him stood past 30 yd of him 20-78% of the time in nearly every
25N pull; at 69 of 277 25N applications after the first no other tank bot
was within 30 yd 1.5 s before, so `SwapTaunter`'s `CanTaunt` (`PutricideTanks.cpp`)
found no taker and stacks peaked at 4-8 (the guides: never 4). In iccn10
(631_10_…1797621676) Icnkam took him at 6:19, the share went to Icnkah at
6:38, Icnkaa took him back at 6:41.5 and held 3 to 8 stacks while Icnkam
sat braked (`pp.brake` 1, `pp.target` brake) at (4388.8, 3234.9), 34-57 yd
off: the brake blocks follow and pickers, the holder drags him to the
spot, and nothing walked the off-tank after him. Fix: `ReachSpot` in
`UpdateStand` (`PutricideStands.cpp`): in P3, not passive, a bot tank
neither holding nor waiting, 24+ yd off him, takes `STAND_REACH`: of 16
points on a 13 yd ring round him, the one nearest it within 42 yd of the
centre and 2.5 yd clear of its `HazardsFor`, held until within 16 yd. 13
yd stays inside goo's 16.3 yd exclusion.

**2. Gas cloud kited** (42; 25H 28, 25N 14). 25H: the transition cloud
lives 60-80 s with only the Gas Variable half on it; the Gas Variable
ranged put 26.3M on him and 9.9M on the cloud over 29 transitions, the
slowed kiter drifting 35-50 yd from the stack. Its first bloat is slowed
and runs out; its re-pick about 24 s on ran unslowed in 26 of 29, caught
at 4-9 stacks, the abomination having met 80% with a
median 63 energy (34-95). Every Gas Variable bot on it (about 46k a second
against 2.6M) still leaves it alive for that re-pick: question 1. icch4:
an eruption threw the slowed transition kiter 17 yd into its cloud,
caught at 9, 23 dead. 25N: 14 of 20 catches came in P3 from the cloud left
over from 35%, unslowed with no abomination and no gate (182): question 2.
iccn5: an off-tank chasing the cloud in melee was re-picked 13 yd off,
caught at 9, 23 dead.

**3. 239 by his table** (27). Spot 34 is fouled by the first P3 pair
about 25 s in, nobody eating in P3, so the spot leaves the table. Not
picked: the swap fix should shorten P3 first.

**4. Abomination out of puddles** (26): most fails at 10-18% of its puddle
damage off its meal, just past the line. Not picked.

**5. Decision 271** retires 109: `UpdateOpening` no longer ends the
opening at the first puddle, so the slots hold until P2 or 16 s; the
reader's `first puddles at a wall` line, `WALL_YD` and their tests go.

**Reader:** `off-tank in taunt range` (`guide_taunt_reach`, `unit_rows`:
each unit's own last row up to 5 s old, as snapshots can leave units out),
from the second P3 application: no swap precedes the first, and on 25N
Tear Gas frees the raid 0.1-1.5 s before it, so 17 of 25 pulls missed it
however the tanks stood (review). On `7f46b4b07`: 25N 23 of 25 pulls
fail, 69 of 277 applications; 25H 1 of 2, 1 of 4. Tests.

**Verdict on round 21** (25N, 25H): holds. 252 fails 60 to 2 (0, 2), a
median 7 to 0 puddles live at 2:00; 236 59 to 2; the heroic pre-stack 10
of 11 to 3 of 29; the abomination's puddles 60 to 26; kiters healed 41 to
21; 242 slash 23 to 1 (target 5, met); healers off the ooze stack 22 to 14
(15, met); 240 Blink 8 to 8 (5, missed). Mutated Slime 349 to 78, Slime
Puddle 339 to 21; Eruption 186 to 46 and 248 to 140, inside the eruption
dodge's back-out (160, 240). 25N reached P3 in 25 pulls (0) and killed
twice.

**Next window should show:** `off-tank in taunt range` failing at most 5
of the 25N pulls reaching P3 (23 of 25) and at most 15 of their
applications (69 of 277); 25N Mutated Plague peaks of 4 or fewer in most
pulls (4-8); Mutated Plague deaths under 270 and his melee under 301
(25N); plague holders healed failing under 22. 271 changes no line. New
numbers (lane may tune): the 24 yd trigger, 16 yd release, 13 yd ring.
Back-out: drop the reach stand if the taunt-range line still fails 15+ of
the 25N pulls reaching P3. No retunes.

**Shared code:** none. **Questions:** State 1-4.

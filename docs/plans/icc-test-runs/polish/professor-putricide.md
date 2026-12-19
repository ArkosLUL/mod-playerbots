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
  bloat, then every 6-12 s as its kiters die. The driver meets 80% with a
  median 65 energy (`8a026e2a0`), a P1 cloud spat on from 82%.
- Puddles: 7 stacks at spawn, +1 every 1.5 s to 50, radius 2.5 x (1 + 0.2 x
  stacks): 6 yd, 17.5 at 30, 27.5 at 50; they box a kiter at the 36 yd rim.
  P3's reach 28 yd. Slime Puddle (25N's hit is named Mutated Slime) costs
  5.4-7.2k a second.
- Eat budget: a puddle grows 0.67 stacks a second, an eat takes 3 (all of
  one at 3 or fewer); the driver eats about 25 a minute (`fffd5c2d1` and
  before), so a pair eaten as it lands takes 6-8 of a 35 s cycle's 14
  eats. Energy leaves only by a 45 spit; from 96 it eats nothing (217).
- A bot preparing a cast runs no triggers until the cast ends.
- Gate (37% at every difficulty, 82% heroic): an add spawns about 7.6 s
  after the cast and lives a median 24-28 s, dying 0-10 s before the next
  cast; the push takes about 10-13.5 s at the add kill rate. A 45 s hold
  costs a median 1.25% on 25H (`ba5375e96`).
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
- Mutated Plague: lasts 180 s, so P3 holds of 3+ applications pile stacks;
  removal heals him per stack whether by expiry or death. A sharer's
  health model reads 0% with no hand or Pain Suppression ready.

### Status on the newest build (`ba5375e96`, round 23's code)

Clean kills of 10, closest health.

| Design | 25N | 25H |
|---|---|---|
| A | 5/10, closest wipe 2.1% | 0/10, closest 39% |
| B | 3/10, closest wipe 0.8% | 0/10, closest 77% |
| C | 3/10, closest wipe 1.8% | 0/10, closest 73% |

25N median 8:25, one wipe past the berserk; 25H median 3:10, his health a
median 78-80% per design.
Deaths, 25N: Mutated Plague 227, his melee 127, Mutated Slime 61, Expunged
Gas 56, Eruption 40, Choking Gas Explosion 32. 25H: Expunged Gas 353,
Eruption 216, Transformation 129, his melee 83, Bloat 51, Slime Puddle 48.

### Open failures, ranked

Pulls missed by `--guide` on `ba5375e96` (60 pulls; 25N, 25H):

1. **Abomination out of puddles** 32 (14, 18), most at 10-18%.
2. **Gas cloud kited** 34 (6, 28), **kiters healed** 17 (2, 15): on 25H
   mostly the P1 cloud from 82% under 280, backed out in round 24.
3. **No add at a transition** 31 (13, 18): no window before the 45 s cap.
   25N pulls passing it killed 9 of 12, failing 2 of 13.
4. **239 by his table** 24 (25N): question 1.
5. **Healers off the ooze stack** 19 (10, 9): slot healers' late step.
6. 25H **237 stacked** 15 (13 with an add up at 80%), **252** 12 (2, 10).
7. 25N **plague holders healed** 12, **off-tank in taunt range** 9: the
   reach walk turned back by the puddle dodge (round 24).
8. 25H 237 kited through 6, melee 3; Divine Sacrifice 5; 242 slash 4;
   Blink 3; 25N lust 2; 25H stack side, pets, Nitro, Feign Death 1 each.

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
| 22 | A P3 bot tank off him walks back into taunt range; the opening ignores puddles (271) | holds: taunt range 23 of 25 to 10 of 27, applications 69 to 13; 25N clean kills 2 to 8 |
| 23 | Decisions 280, 281; a braked bot's pets off him while the gate holds | 280 backed out; 281 holds (25N clean kills 8 to 11); pets hold (2.2% to 1.25%) |
| 24 | 280 backed out; a reach-walking P3 tank wades puddles | pending |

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
  sunder split, Revitalize (animated): the server re-picks on none, picks
  any player, stacks Slash with Sunder; energy was not short.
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

## Round 24 (build `ba5375e96`, round 23's code)

**Read:** window reports `w163-professor-putricide-25n-job5.md` and
`-25h-job6.md` (30 valid pulls each); `--guide` over all 60; scratch counts
of 25H chases by stage (82-80%, transition, P2) with spits and energy
against `8a026e2a0`, the 25N gate's holds and push rates, P3 applications
with both tanks' rows and walks, and a replay of the reach stand's 13 yd
ring against the live puddles at each taunt-range miss.

**Deaths** (25N, 25H): Mutated Plague 227 (12 pulls), 0; his melee 127,
83; Mutated Slime/Slime Puddle 61, 48; Expunged Gas 56, 353 (27 pulls);
Eruption 40, 216; Choking Gas Explosion 32, 4; Transformation 25, 129;
Bloat 13, 51. 25N killed 11, all clean; 25H closest 39% (icch13, A).

**Verdict on round 23:**

- **280** (25H): its back-out condition met, so backed out. Expunged Gas
  395 to 353 (over 300). From 82% to 80% the P1 cloud chased 67 times, 1
  slowed, 41 caught, 209 deaths, no spit there (`8a026e2a0`: 31 chases,
  all slowed, 0 caught). Its aim worked: 99-100 energy at 80% in most
  pulls, the transition cloud's first 2 chases slowed in 16 of 23 pulls
  reaching 80% (re-pick 1 of 30). But a full driver eats nothing (217), so
  252 failed 10 (1); P1 deaths left adds up at 80%: the heroic gate failed
  18 (5), the pre-stack 15 (2), 13 of them with an add up. Medians 78-80%
  (71-73%), 7 pulls never at 80%.
- **281** (25N): holds. Clean kills 8 to 11 (A 3 to 5, B 1 to 3, C 4 to
  3); P3 catches 15 to 5, their deaths 60 to 26; Expunged Gas 119 to 56;
  `no add at a transition` 18 of 27 to 13 of 25 (target well under 18,
  partly); 1 berserk wipe (1). Back-out (clean kills under 8, berserk wipes
  rising) clear.
- **Pet stop** (25H): holds, a median 1.25% lost per 45 s held (0.6-1.9%;
  2.2%).

**1. Off-tank turned back from taunt range** (25N: 9 pulls, 18 later
applications with no other tank within 30 yd; plague holders healed 12,
Mutated Plague 227). iccn17: from 7:30 to 8:14 Icnraa alternated its
`icc putricide stand` walk toward (4364, 3184) with `icc putricide dodge`
(`puddle move 4`) to (4329, 3205), 36-60 yd off him, while Icnrab stacked
3 to 7 from 7:34 to 8:14 and the raid died 8:07-8:15; no share after 7:23,
the sharers' model at 0% with no hand or Pain Suppression ready. In 16 of
the 18 misses the tank had a stand walk and a dodge in the 6 s before. The
replay: P3 puddles reach 28 yd; the nearest clear 13 yd point lay across a
puddle at 14 misses, clear of all at 2, and at 2 no point was clear on
rings out to 23 yd. Bug: `GetPpHazardKind` (`PutricideDodge.cpp`) fires
the forced puddle dodge at every puddle edge, so the reach walk
(`ReachSpot`, `PutricideStands.cpp`, combat priority) never crosses one.
Fix: `IsPpReachingTank` (a held, unparked reach stand); `GetPpHazardKind`
skips puddles for it, still dodging bombs, goo and clouds. Its ring point
stays 2.5 yd clear of puddles, so it parks clear and dodges from there.
P3 only, every difficulty, bot tanks only.

**2. 280 backed out:** `GetPpAbomPlan` (`PutricideAbomination.cpp`) drops
`SavingForTransition` and `TransitionCloud`; the ooze hold under the gate
stays heroic only (`oozeHeld`), as 281 runs the gate on normal too.

**Not picked:** abomination out of puddles 32; gas cloud kited 34 and
kiters healed 17 (25H mostly 280's P1 catches); the 25N gate 13: the add
dies 0-10 s before the next cast and the push takes about 10 s, last-add
rate a median 98k/s against 96-133k/s in clean pushes, so the lead is
right and no window opens before the user's 45 s cap; healers off the ooze
stack 19; 239 24 (question 1); Divine Sacrifice 5.

**Reader:** `280 spits kept for its cloud` removed with 280; `off-tank in
taunt range` counts misses whose tank had accepted `icc putricide stand`
and `icc putricide dodge` walks in the 6 s before (16 of 18 on
`ba5375e96`). Tests.

**Next window should show:** on 25H a few catches at most from 82% to 80%
(41), Expunged Gas under 300 (353), his health a median 73% or lower, the
heroic gate failing at most 5 (18), the pre-stack at most 3 (15), 252 at
most 2 (10), Slime Puddle under 40 (48); on 25N `off-tank in taunt range`
failing at most 4 pulls (9) and 8 applications (18), next to none after a
reach walk and a dodge (16), Mutated Plague under 227, plague holders
healed under 12, Mutated Slime under 80 (61), 11 or more clean kills, P3
catches at most 5, at most 1 berserk wipe. Back-out: the wade if
`off-tank in taunt range` still fails 9+ 25N pulls or Mutated Slime deaths
pass 80. No retunes.

**Shared code:** none. **Questions:** State 1.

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
  bloat, then every 6-12 s as its kiters die. The driver met 80% with a
  median 65 energy (30-99, `8a026e2a0`), a P1 cloud spat on from 82%.
- Puddles: 7 stacks at spawn, +1 every 1.5 s to 50, radius 2.5 x (1 + 0.2 x
  stacks): 6 yd, 17.5 at 30, 27.5 at 50; they box a kiter at the 36 yd rim.
  Slime Puddle (25N's hit is named Mutated Slime) costs 5.4-7.2k a second.
- Eat budget: a puddle grows 0.67 stacks a second, an eat takes 3 (all of
  one at 3 or fewer); the driver eats about 25 a minute (`fffd5c2d1` and
  before), so a pair eaten as it lands takes 6-8 of a 35 s cycle's 14
  eats. Energy leaves only by a 45 spit; from 96 it eats nothing (217).
- A bot preparing a cast runs no triggers until the cast ends.
- Gate (37% at every difficulty, 82% heroic): an add spawns about 7.6 s
  after the cast and lives a median 24-28 s; the push 82% to 80% takes a
  median 13.5 s. In a 45 s hold he lost a median 2.2% on 25H (0.9-4.2%,
  `8a026e2a0`) to pets, Starfall, wands, damage over time and the holder.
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
  removal heals him per stack whether by expiry or death.

### Status on the newest build (`8a026e2a0`, round 22's code)

Clean kills of 10, closest health.

| Design | 25N | 25H |
|---|---|---|
| A | 3/10, closest wipe 4.6% | 0/10, closest 1.7% |
| B | 1/10, closest wipe 2.9% | 0/10, closest 33% |
| C | 4/10, closest wipe 3.3% | 0/10, closest 30% |

25N median 8:08, kills at 7:22-8:08 with 0-1 deaths, 27 pulls reaching
P3, one wipe past the berserk; 25H median 3:33, boss health median 71-73%,
5 reaching P3. Deaths, 25N: Mutated Plague 266, his melee 157, Expunged Gas
119, Mutated Slime 68, Choking Gas Explosion 24. 25H: Expunged Gas 395,
Eruption 137, Transformation 120, his melee 109, Bloat 82.

### Open failures, ranked

Pulls missed by `--guide` on `8a026e2a0` (60 pulls; 25N, 25H):

1. **Gas cloud kited** 44 (14, 30), **kiters healed** 14 (3, 11): 25H
   transition clouds re-pick unslowed (280); 25N clouds left from 35%
   chase in P3, the gate line failing 18 of 27 (281).
2. **239 by his table** 29 (24, 5): nobody eats P3's puddles, which foul
   spot 34 25-60 s in (question 1).
3. **Abomination out of puddles** 28 (14, 14), most at 10-18%.
4. **Healers off the ooze stack** 18 (6, 12): slot healers' late step.
5. **Plague holders healed** 15 (13, 2), **off-tank in taunt range** 12
   (10, 2): stacks peak at 4-7.
6. **Divine Sacrifice** 10 (6, 4); **240 Blink** 6 (2, 4); 25H **gate** 5,
   **237 kited through** 3, **237 stacked** 2, **252** 1; **242 slash** 2;
   25N **lust** 1.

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
| 23 | Decisions 280, 281; a braked bot's pets off him while the gate holds | pending |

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
  the 1.5 s. The 1.5 s window and the pre-stack 12 yd south of his table
  stay as built (282, 283).
- On heroic the driver spits on nothing from 82% in P1, then in the 80%
  transition only on its new cloud, first bloat and re-pick (280,
  replacing 242's spit per add); back out if 25H Expunged Gas stays over
  300 or catches outside transitions double.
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
  at every difficulty (182, 281).
- No done call.

### Open questions

Answered: 280-283 (round 22's four).

1. **239: P3 by his table once puddles foul it?** 239 fails 24 of 27 25N
   and 5 of 5 25H pulls reaching P3. He starts P3 at his table (iccn4:
   first swing 0 yd from it), but nobody eats P3's puddles, which foul
   spot 34 25-60 s in, and the spot moves off (iccn4: 12% of P3 within 30
   yd). Options: (a) keep; (b) hold spot 34 through the puddles, the tanks
   and melee standing in growing Slime Puddle; (c) the check reads P3's
   start only: by the table at his first P3 swing and until a puddle fouls
   spot 34. Recommend (c): standing in a growing puddle costs more than the
   table gains, and the line then reads what the bots can do.

## Round 23 (build `8a026e2a0`, round 22's code)

**Read:** window reports `w161-professor-putricide-25n-job3.md` and
`-25h-job4.md` (30 valid pulls each); `--guide` over all 60; scratch counts
of catches by segment with the driver's energy and spits, the 25H
transition cloud's first chases, the gate's holds with his health lost and
the casts on him, P3 applications per hold.

**Deaths** (25N, 25H): Mutated Plague 266 (14 pulls), 19 (1); his melee
157, 109; Expunged Gas 119, 395; Mutated Slime/Slime Puddle 68, 13;
Eruption 8, 137; Transformation 7, 120; Bloat 14, 82; Choking Gas
Explosion 24, 7. 25N killed 8, all clean; 25H closest 1.7% (icch25, A).

**1. 25H transition cloud unslowed** (gas cloud kited 30 of 30, Expunged
Gas 395). The driver spat on a P1 cloud from 82% to 80% in 29 of 30 pulls
(31 spits) and met 80% with a median 65 energy (30-99), so only the
transition cloud's first bloat was slowed: its first two chases ran
slowed then unslowed in 24 pulls, unslowed twice in 5, slowed twice in 1;
18 of 19 transition catches were unslowed. Nothing refills it there: the
puddle timer waits out the transition. icch22: a spit at 1:19, 42 energy
at 80%, both transition chases unslowed, kiters dead. Fix, decision 280 in
`GetPpAbomPlan` (`PutricideAbomination.cpp`): on heroic no spit while the
P1 gate is on (`SavingForTransition`); in the 80% transition spits only on
a cloud first seen at or after `phase2Ms` (`TransitionCloud`), none on an
ooze. The ooze hold under the gate stays heroic only.

**2. 25N cloud left from 35%** (gas cloud kited 14, Expunged Gas 119): 14
of 18 catches came in P3, all unslowed, from a cloud up at 35%; 18 of 27
pulls met 35% with an add up or an experiment cast (a cloud in 10, an
experiment in 7, an ooze in 2). Fix, decision 281: `UpdateGate`
(`PutricideTargets.cpp`) runs from 37% at every difficulty, from 82% on
heroic only; `NextExperimentMs` adds 24 s for a normal transition, 49 on
heroic.

**3. The gate's hold leaks** (25H): in its holds he lost a median 2.2% per
45 s (0.9-4.2%), more than the 2% from 82% to 80%; the heroic gate fails 5
(an add up at 80%). Casts on him in the holds: pets and guardians 735,
Starfall 364, healers' wand Shoot 131, the holder's seals and judgements,
Death and Decay, Wandering Plague, Ignite. The brake stopped a bot's own
damage but not its pets: a bug. Fix: `StopPpMinionsOnHeldBoss`
(`PutricideTargets.cpp`) sends a braked bot's controllable pets and
guardians on him to its pick, else stops them; `BrakeTrigger` also fires
while one is on him. Starfall from past 18 yd, wands, damage over time and
the holder stay (Known gaps).

**4. 239 by his table** (29): question 1.

**5. Off-tank in taunt range** (12) and **plague holders healed** (15):
stacks still peak at 4-7. In iccn7 holds ran 3+ applications and, Mutated
Plague lasting 180 s, stacks reached 6-7 and the raid tick wiped it. Not
picked: decisions 280 and 281 first.

**Not picked:** abomination out of puddles 28; healers off the ooze stack
18 (14); Divine Sacrifice 10.

**Reader:** `guide_gate` reads 35% on normal and gives his health lost
while held (`gate_hold`); new `280 spits kept for its cloud`
(`guide_transition_spits`: spits from 82% to 80%, energy at 80%, ooze
spits until he resumes, the transition cloud's first 2 chases); `births`
takes any entry. Tests.

**Verdict on round 22** (25N): holds. Off-tank in taunt range 23 of 25 to
10 of 27 P3 pulls (target 5, missed), applications 69 to 13 (15, met);
Mutated Plague deaths 270 to 266, his melee 301 to 157, plague holders
healed 22 to 13 (all met); peaks 4-7 (4 or fewer, missed). Back-out (15+
pulls) clear. Clean kills 2 to 8 (A 0 to 3, B 2 to 1, C 0 to 4). Kept
lines: 252 2 to 1, 236 2 to 0, slash 1 to 2, healers off the ooze stack 14
to 18 (15, missed), Mutated Slime 78 to 68, Slime Puddle 21 to 13, Eruption
46 to 8 and 140 to 137. 25H closest 30% to 1.7%.

**Next window should show:** on 25H `280 spits kept for its cloud` passing
most pulls (0 of 30), a median 90+ energy at 80% (65), the transition
cloud's re-pick slowed in most pulls (1 of 30), Expunged Gas under 300
(395), catches outside transitions not doubling (27: P2 24, P3 3); on 25N
`no add at a transition` failing well under 18 of 27, P3 catches under 14,
Expunged Gas under 119, 8 or more clean kills, no more than 1 berserk
wipe; 25H he loses under a median 2.2% per 45 s held, the gate failing at
most 5. Back-outs: 280's own (above); the pet stop if the 25H leak stays at
2.2%+ per 45 s; 281 (proposed) to heroic only if 25N clean kills fall
under 8 or berserk wipes rise. No retunes.

**Shared code:** none (`EncounterHelpers::IsControllableMinion` and
`CommandPetAttack` used unchanged). **Questions:** State 1.

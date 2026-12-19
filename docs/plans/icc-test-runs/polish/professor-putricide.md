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
  Gas Cloud in turn; a puddle pair every 35 s from 10 s; the off-tank drives
  the abomination. P2 (80-35%) adds goo and gas bombs. The normal transition
  stuns raid and adds with Tear Gas; on heroic he walks to his table, stands
  passive while both oozes pick any player, and resumes 40-51 s after 80%,
  turning aggressive 0.5-6 s before his first swing as he walks back.
  His `DamageTaken` reads his health before each hit, so he turns passive
  one hit after crossing 80% or 35%. P3: Mutated Plague every 10 s on his
  victim, tanks swapped by taunt (30 yd); no abomination; live adds stay.
  Berserk at 10 min.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s after
  the adhesive lands, then channels the next adhesive 3 s. The eruption
  (25N 165.75k, 25H 243.75k) is split over every unit within 10 yd of the
  ooze, pets included, so any stack point within 4 yd of the victim shares
  it; it knocks them back. Blink and Demonic Circle move a rooted victim.
  Divine Sacrifice (2 min) covers one eruption a paladin.
- Bombs and goo: a Choking Gas Bomb lands within 6 yd of him, its gas 3 yd,
  one blast at about 10 s (armed from 8 s in the code) 10 yd round, 25N
  ~20k; Malleable Goo 5 yd at 6 yd/s, 25N ~19.5k, two in 25-man. Dodges
  skip ooze stackers, so only the stack point keeps them clear.
- Cloud: 8.05 yd/s against the kiter's 7, reaching it at 9.4 yd; unslowed
  catches come in 5-10 s whatever the route. Nitro Boosts or Regurgitated
  Ooze (20 s, -50%) save a chase. Caught at s stacks, Expunged Gas hits the
  raid for the per-stack amount (25N 1.5k) times s(s+1)/2. A cloud re-picks
  1 s after a catch, a bloat run out or a kiter's death.
- 25H transition cloud: hit only by the Gas Variable half, it lives 46-110
  s; its re-pick comes about 24 s after its first bloat, and early P2
  clouds chase unslowed until the puddles resume 49 s after 80% unless the
  driver met 80% with two spits (90 energy).
- Puddles: 7 stacks at spawn, +1 every 1.5 s to 50, radius 2.5 x (1 + 0.2 x
  stacks); P3's reach 28 yd. Slime Puddle (25N: Mutated Slime) 5.4-7.2k a
  second. A puddle fouls spot 34 6-61 s after his first P3 swing.
- Eat budget: a pair eaten as it lands takes 6-8 of a 35 s cycle's 14 eats;
  energy leaves only by a 45 spit; from 96 it eats nothing (217), a bot
  rule: the core casts Eat Ooze at full energy (`Spell::CheckItems`' full
  power check covers player item casts only).
- Gate (37% at every difficulty, 84% heroic): an add lives a median 24-28
  s, dying 0-10 s before the next cast. A 45 s 25H hold leaks 1.5-2.2%,
  mostly the holder. The 37% hold leaks him to about 35.5% in 45 s, then
  the push meets 35% with an add up.
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); an eat gives 4 energy for about 4.85k (25N) or 6.2k
  (25H) of Slime Puddle; a new one starts at 0 energy.
- Tanks: a player can't dodge, parry or block a swing from behind; P3 swings
  land 25-28k. The P3 holder backs him at 4.5 yd/s to a new stand (306).
- Healers: never short of mana, moving about half the time under 80% raid
  health. Mutated Plague: 180 s, removal heals him per stack.

### Status on the newest build (`fecf2eaa0`, round 30's code)

Clean kills of 10, closest wipe.

| Design | 25N | 25H |
|---|---|---|
| A | 7/10, 3.7% | 1/10 (icch16), 24% |
| B | 6/10, 1% | 0/10, 32% |
| C | 5/10, 0.1% | 0/10, 69% |

25N median 8:03, every kill clean; 12 wipes: 3 in P1-P2 at 65-74%
(Expunged Gas), 9 in P3 losing the Mutated Plague race (P3 2:34-2:53, in
kills 1:51-2:26). 25H median 4:09; 24 wipes at 62-80%, 6 pulls reaching P3
(14 on `67d59dd12`). Deaths in Round 31.

### Open failures, ranked

Pulls missed by `--guide` on `fecf2eaa0` (60 pulls; 25N, 25H):

1. **Gas cloud kited** 27 (4, 23), **kiters healed** 24 (3, 21): the 25H
   transition re-pick unslowed in 8 pulls; eruptions throw kiters holding
   in the stack toward it (237).
2. **No add at a transition** 24 (12, 12): 11 25H pulls met 80% with an
   add up (316), 12 25N pulls 35% (question 1).
3. **Uneaten full-driver pairs** (question 3): 237 stacked before the pick
   19 (25H; mostly the pre-stack fouled, 25-69 yd from him),
   252 pairs eaten 12 (1, 11), out of puddles 6, 236 by his table 4 (25H).
4. **Plague holders healed** 11 (8, 3): 25N's P3 wipes.
5. Divine Sacrifice 9 (5, 4), 303 ooze spit 9 (25H; round 31), stack out
   of blasts and goo 8 (6, 2; question 2), Blink 7 (1, 6).
6. 242 slash 5, off-tank in taunt range 4, Bloodlust 2, healers off the
   ooze stack 2, 237 melee off a picking cloud 2 and kited through 2, P3
   covers 1.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-27 | Bookings, cloud spits, stackers stay, the video and animated guides (62, 235-242), covers, heals, kite walks, slot healers, 217, 252, the slash, a P3 tank back into taunt range, 271, 281, the meal spot, the driver's drink, 296; 280, the onward leg and round 28's look-ahead backed out | hold (history) |
| 29 | 303: the heroic 82% hold waits for the driver's 90 energy (gate `4`), no ooze spit in the 80% transition; 306: a fouled P3 spot moves to the clear one nearest it, the holder backs him | holds: 25N clean 8 to 16, kills 17, 25H's first 2 kills; see Round 30 |
| 30 | 316: the heroic gate from 84%; the ooze stack point clear of bomb gas, blasts and goo within 4 yd of the victim; the transition ooze hold from 80% itself | 316 short: 25H adds at 80% 16 to 11 (under 10), driver at 80% a median 99; stack point holds, stacker hits 181 to 63; ooze hold 5 to 9 (Round 31) |
| 31 | The heroic transition ooze hold until he is back in melee of his victim, at most 10 s after he turns aggressive | pending |

### Rejected

- Waiting a booking out; spitting on any cloud once up; snares on the adds
  (set -362); Hand of Freedom on the kiter; rings at 12 and 22 yd;
  stacking during the adhesive's cast (no victim until it ends).
- A smarter kite leg or Nitro timing against an unslowed cloud: caught as
  fast (rounds 4, 13, 19); Nitro only near the cloud (10): too late.
- Releasing a far staying healer (8); Fury warriors and ferals as sharers:
  no taunt. Dotting the green ooze before the Variables; spitting past 45
  yd (13); a healer on the abomination (181). The boss as a kite hazard
  (10): kiters turned into the cloud.
- Healing every bloated kiter first (16): an unslowed one only lives to
  the catch. Vanish, Divine Shield or Ice Block on the ooze, color-only
  picks, the sunder split, Revitalize (animated).
- Gas Variable bots in reach of the 25H transition cloud (22): it still
  outlives its re-pick.
- No spit from 82% to save energy for the transition cloud (280, backed
  out by its own condition): the P1 cloud caught 41 of 67 chases from 82%
  to 80% (round 24).
- Wider P3 reach rings (24): none had a point the 13 yd ring lacked.
- A slowed kite ranking ends with an onward slowed leg first (25-26):
  kiters dying with 10 or fewer dead 2 to 7 (round 27).
- A new spot reading each uneaten puddle at its size 15 s on (28): moves
  off 34 ran 48-81 yd and Mutated Slime deaths with a tank up rose 15 to
  39 (round 29).

### The user's answers in force

- ICC zone buff off (decision 1), 30% on 25H (205); 25n and 25h first,
  then the 10n and 10h checks; two tanks and five healers at 25, two and
  two at 10 (decisions 7, 61).
- The loop runs without asking (decision 12).
- Stackers stay on the ooze's target until it dies (38); two healers stay
  at their slots, at every size (215, 241).
- The video guide's tactics (62): the abomination ridden all of P1-P2 at
  every difficulty.
- Each puddle pair eaten whole as it lands (252); the first puddles land
  where 236 puts them (271).
- The animated guide (236-242): him tanked beside the puddle being eaten,
  the raid stacked on him near his table (236); heroic transitions stacked
  before the pick, the cloud kited through the stack, melee on a new cloud
  1.5 s (237, heroic only); Unbound Plague passed from the 8th second in
  P1-P2, bouncing in the P3 pack (238); P3 by his table with Pain
  Suppression on sharers (239; checked from his first P3 swing until a
  puddle fouls spot 34, 294); Blink away from the ooze (240); slash while
  eating, no heroic ooze spit from the hold (242), in P1 (296) nor in the
  80% transition until he resumes (303), normal lust after Tear Gas (242).
  Lanes may tune (243): decision 199, the pass second (6-10), the 1.5 s.
  The 1.5 s window and the pre-stack 12 yd south of his table stay as
  built (282, 283).
- Once a puddle fouls 34, a fouled spot moves to the clear one nearest it,
  never back toward his table; the holder faces him while dragging him to
  any new spot (306).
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
- The hold before each transition and its check: 84% on heroic only (316,
  amending 182's 82%), 37% at every difficulty, adds holding it 45 s at
  most (182, 281); on heroic the 84% hold lasts until the driver has 90
  energy, within that cap (303).
- A bot channelling Ritual of Souls stops when it enters combat (305,
  shared code).
- No done call.

### Open questions

1. **25N: open the 37% hold higher?** (round 30) 12 25N pulls met 35%
   with an add up on `fecf2eaa0` (A 5, B 3, C 4; 14): the 37% hold leaks
   him to about 35.5% in 45 s, so past the cap the push starts with the
   add up, damage dealers kill the add first, and he leaks through 35%.
   A cloud left from 35% chases unslowed in P3. Options: (a) keep 37%;
   (b) the hold from 39% at every difficulty, 316's analog for 35%; (c)
   the holder stops attacking while the gate holds. Recommend (b): one
   number, as 316 did for 80%; 25N kills end 7:13-9:07, under the 10 min
   berserk.
2. **Ooze stackers leave the victim for a blast or goo?** (round 30) The
   stack point dodges within 4 yd of the rooted victim, where the
   eruption is still shared, but decision 38 keeps stackers on the victim,
   so they stay when an armed Choking Gas blast (10 yd) or landing goo
   (5 yd) covers every point that close: 84 of the 116 25N stacker hits
   and 43 of the 65 25H on `67d59dd12`; 48 and 15 hits remain on
   `fecf2eaa0`, in 8 pulls. Options: (a) stay, as now; (b) step to the
   nearest spot clear of it, up to 30 yd off, and back once it lands (the
   blast arms 2 s before it goes off, goo lands within 2 s): an eruption
   in that window falls on the victim, melee and pets alone. Recommend
   (b): a blast costs each stacker 14-20k (25N) against one eruption share.
3. **Heroic: the full driver eats a landing pair?** (round 31) With the
   84% gate and the 90-energy hold, 25H 85% to 80% took a median ~95 s on
   `fecf2eaa0` (~65), 80% falling at 2:13-2:58 (1:37-2:17), the driver
   over 96 energy 13.5% of its snapshots (3.5%): 217 stops it eating, 296
   bars a P1 ooze spit. Pairs landing near 1:56 and 2:31 at 87-100 energy
   grew uneaten through the 40 s transition to 30-50 stacks (17-28 yd;
   icch2, 11, 14, 15, 23, 30): 252 failed 11 25H pulls (1), Slime Puddle
   killed 80 (28), the pre-stack fell on fouled ground (237 stacked 19,
   15). Options: (a) keep; (b) from 96 energy the driver still eats a new
   pair whole, the energy lost (amends 217); (c) a heroic P1 ooze spit
   from 96 (amends 296); (d) the gate back to 82% (backs 316 out).
   Recommend (b): the spit stays for the transition cloud and the pair
   goes as 252 asks, at about 6.2k of the driver's life an eat.

## Round 31 (build `fecf2eaa0`, round 30's code)

**Read:** window reports `w184-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide`, `--transition` and
`--puddles` over all 60 and over `67d59dd12`'s 60; scratch: the driver's
energy as each pair landed, the 25H gate's timeline, transition kiters
against eruptions, per-design tallies.

**Deaths** (25N, 25H; `67d59dd12` in brackets): Mutated Plague 175 in 10
pulls (72), 1; Expunged Gas 71 in 4 (51), 322 in 22 (345); his melee 65 in
19 (119), 98 (110); Eruption 6 (41), 161 (183); Mutated Slime/Slime Puddle
37 (37), 80 in 14 (28 in 8); Transformation 7, 101 (74); Bloat 6, 81 (56);
Choking Gas Explosion 10 (33), 16; Malleable Goo 10 (33); Unbound Plague
16 (25H).

**Verdict on round 30.** 316: 25H pulls meeting 80% with an add up fell
16 to 11 (A 4 to 3, B 6 to 4, C 6 to 4), short of under 10; the driver met
80% with a median 99 energy (A 99, B 98.5, C 99; B 77), the re-pick still
unslowed in 8 pulls (icch1, 3, 6, 10, 14, 27, 28, 29; target under 3).
Kept: the user's decision; question 3 asks about its cost. The stack
point holds: blast and goo hits on stackers 181 to 63 (25N A 24 to 15, B
51 to 22, C 41 to 11; 25H A 52 to 0, B 3 to 15, C 10 to 0), pulls 20 to
8; its back-outs stay clear (eruption deaths 25N 41 to 6, limit 60; 25H
183 to 161, limit 220; healers off the ooze stack 3 to 2, limit 6). The
transition ooze hold failed 5 to 9 (A 1 to 2, B 0 to 7, C 4 to 0): fix 1.

**1. The transition ooze hold until he is back in melee** (303 failing
9). Every spit came after the bots' `resumedMs` (`PutricideTick.cpp:107`,
read at `PutricideAbomination.cpp:417`), his react state turning
aggressive at the table, and 0.5-6.1 s before his first swing, the
reader's resume, as he walked back (spit against swing): icch22 2:55.7 /
3:01.8, icch2 3:08.1 / 3:11.2, icch14 3:25.5 / 3:27.4, icch17 3:02.3 /
3:03.2, icch23 3:33.7 / 3:34.2, icch26 3:10.7 / 3:12.9, icch5 2:59.4 /
3:02.7, icch7 2:57.5 / 2:58.0, icch8 3:04.0 / 3:04.5. Built:
`PpState::backInMeleeMs` latches the first scan he is aggressive with his
victim in melee reach, or 10 s after the flip, and clears while he is
passive; heroic phase 2 holds ooze spits until it is set. The cap keeps a
victim he can't reach from holding the spit for good. His swing tests the
same `IsWithinMeleeRange` (`UnitAI::DoMeleeAttackIfReady`), with his attack
timer run down on the walk, so the latch lands within one 200 ms scan of
his first swing.

**Reader:** `--puddles` shows the abomination's energy as each pair
landed (`-` unridden); test.

**Not picked:** question 3; eruptions throwing transition kiters holding
in the stack (7 thrown closer to the cloud, 7 on `67d59dd12`; decision 237
runs the cloud through the stack as the green erupts); 25N P1-P2 wipes
(iccn15's P1 bloat dropped after 0.4 s and re-picked on a stale slow,
iccn4 and iccn23 boxed slowed kiters); Divine Sacrifice 1 eruption short a
pull in 9; 6 mages with Blink free staying or finding no landing.

**Next window should show:** 25H 303 ooze spit at most 1 (9), every ooze
spit after his first swing; watch 25H `no add at a transition` (11), 252
(11) and the driver's energy at each pair (`--puddles`). Back out the
melee latch if the 25H transition re-pick runs unslowed in more than 8
pulls (8) or 25H Expunged Gas passes 360 (322).

**Shared code:** none touched. **Questions:** State 1-3.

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
  passive while both oozes pick any player, and resumes 40-51 s after 80%.
  His `DamageTaken` reads his health before each hit, so he turns passive
  one hit after crossing 80% or 35%. P3: Mutated Plague every 10 s on his
  victim, tanks swapped by taunt (30 yd); no abomination; live adds stay.
  Berserk at 10 min.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s after
  the adhesive lands, then channels the next adhesive 3 s. The eruption
  (25N 165.75k, 25H 243.75k) is split over every unit within 10 yd of the
  ooze, pets included, so any stack point within 4 yd of the victim shares
  it. Blink and Demonic Circle move a rooted victim. Divine Sacrifice (2
  min) covers one eruption a paladin.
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
  energy leaves only by a 45 spit; from 96 it eats nothing (217).
- Gate (37% at every difficulty, 84% heroic from round 30): an add lives a
  median 24-28 s, dying 0-10 s before the next cast. A 45 s 25H hold leaks
  1.5-2.2%, mostly the holder; B's 2.9% a minute, A 2.2, C 1.7. The 37%
  hold leaks him to about 35.5% in 45 s, then the push meets 35% with an
  add up.
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); an eat gives 4 energy for about 4.85k (25N) or 6.2k
  (25H) of Slime Puddle; a new one starts at 0 energy.
- Tanks: a player can't dodge, parry or block a swing from behind; P3 swings
  land 25-28k. The P3 holder backs him at 4.5 yd/s to a new stand (306).
- Healers: never short of mana, moving about half the time under 80% raid
  health. Mutated Plague: 180 s, removal heals him per stack.

### Status on the newest build (`67d59dd12`, round 29's code)

Clean kills of 10, closest wipe.

| Design | 25N | 25H |
|---|---|---|
| A | 8/10 (done rule met), 3.2% | 1/10 (icch28), 25% |
| B | 2/10, 2.8% | 0/10, 28% |
| C | 6/10 (7 kills), 4.5% | 1/10 (icch6), 26% |

25N median 8:26; 13 wipes: 5 in P2 (41-68%), 8 in P3. 25H median 5:18,
the first heroic kills, 11 wipes in P3. Deaths, 25N: his melee 119 (16
pulls), Mutated Plague 72 (9), Expunged Gas 51 (5), Eruption 41, Mutated
Slime 37, Choking Gas Explosion 33 (8), Malleable Goo 33 (10). 25H:
Expunged Gas 345 (21), Eruption 183 (24), his melee 110, Transformation
74, Bloat 56.

What keeps B behind A and C is mostly its roster: he lost a median 0.198%
a second in P1 (A 0.232, C 0.224) with equal add lives; B's P3 tanks took
13.7k (warrior) and 16.6k (bear) a second holding (A 10.0-11.1k, C
10.6-14.2k), dying 77-100 s into P3 (103-137 s); 4 B P2 pulls lost a tank
after a gas catch killed 11-15. The fixable part: bomb blasts and goo on
its ooze stackers (25N 51 hits, A 24, C 41), and its 25H holds leaking
most (2.9% a minute), driver energy at 80% a median 77 (A 93, C 99).

### Open failures, ranked

Pulls missed by `--guide` on `67d59dd12` (60 pulls; 25N, 25H):

1. **No add at a transition** 31 (14, 17): 16 25H pulls met 80% with an add
   up, the 82% hold leaking (316 built, round 30); 14 25N pulls met 35% with
   one past the 37% hold's cap (question 1).
2. **Gas cloud kited** 28 (6, 22), **kiters healed** 14 (3, 11): the 25H
   transition re-pick unslowed in 8 pulls.
3. **Plague holders healed** 17 (9, 8), his melee 119, Mutated Plague 72:
   B's P3 tanks (above).
4. **Stack out of blasts and goo** (new) 20 (13, 7): built within 4 yd,
   round 30 (question 2).
5. 237 stacked before the pick 15 (25H), Divine Sacrifice 9 (8, 1), Blink 8
   (1, 7).
6. Off-tank in taunt range 5, 242 slash 5, 303 ooze spit 5 (25H; fixed in
   part, round 30), 237 kited through 4, healers off the ooze stack 3, out of
   puddles 2.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-27 | Bookings, cloud spits, stackers stay, the video and animated guides (62, 235-242), covers, heals, kite walks, slot healers, 217, 252, the slash, a P3 tank back into taunt range, 271, 281, the meal spot, the driver's drink, 296; 280, the onward leg and round 28's look-ahead backed out | hold (history) |
| 29 | 303: the heroic 82% hold waits for the driver's 90 energy (gate `4`), no ooze spit in the 80% transition; 306: a fouled P3 spot moves to the clear one nearest it, the holder backs him | holds: 25N clean 8 to 16, kills 17, 25H's first 2 kills; see Round 30 |
| 30 | 316: the heroic gate from 84%; the ooze stack point clear of bomb gas, blasts and goo within 4 yd of the victim; the transition ooze hold from 80% itself | pending |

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

1. **25N: open the 37% hold higher?** (round 30) On `67d59dd12` 14 25N
   pulls met 35% with an add up (10 a cloud, 4 an ooze): the 37% hold
   leaks him to about 35.5% in 45 s, so past the cap the push starts with
   the add up, damage dealers kill the add first, and he leaks through 35%
   (iccn1: push at 6:39.8, 35% at 6:54.7). A cloud left from 35% chases
   unslowed in P3 (iccn5's wipe; iccn11, iccn3, iccn6). Options: (a) keep
   37%; (b) the hold from 39% at every difficulty, 316's analog for 35%;
   (c) the holder stops attacking while the gate holds. Recommend (b): one
   number, as 316 did for 80%; 25N kills end 7:49-9:21, under the 10 min
   berserk.
2. **Ooze stackers leave the victim for a blast or goo?** (round 30) The
   stack point now dodges within 4 yd of the rooted victim, where the
   eruption is still shared, but decision 38 keeps stackers on the victim,
   so they stay when an armed Choking Gas blast (10 yd) or landing goo
   (5 yd) covers every point that close: on `67d59dd12` that was 84 of the
   116 25N stacker hits and 43 of the 65 25H (iccn20: one blast, 17
   stackers, 6 dead). Options: (a) stay, as now; (b) step to the nearest
   spot clear of it, up to 30 yd off, and back once it lands (the blast
   arms 2 s before it goes off, goo lands within 2 s): an eruption in that
   window falls on the victim, melee and pets alone. Recommend (b): a blast
   costs each stacker 14-20k (25N) against one eruption share.

## Round 30 (build `67d59dd12`, round 29's code)

**Read:** window reports `w182-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide`, `--drag`, `--transition`,
`--abom`, `--chases`, `--plague` and the postmortem over all 60; scratch:
P1 damage rate and add lives per design, P3 tank damage taken holding and
tank cooldowns, the brake's time under each holder, bomb blasts and goo
against `pp.stack`, the 82% and 37% holds' leak, transition spits against
80%.

**Deaths** (25N, 25H): his melee 119 (16 pulls), 110 (29); Mutated Plague
72 (9), 0; Expunged Gas 51 (5), 345 (21); Eruption 41 (9), 183 (24);
Mutated Slime/Slime Puddle 37 (9), 28 (8); Choking Gas Explosion 33 (8), 4;
Malleable Goo 33 (10), 20 (2); Transformation 22, 74; Bloat 13, 56; Unbound
Plague 0, 20. 25N killed 17 (8), 16 clean; 25H killed 2 (icch28 A, icch6
C), the first heroic kills.

**Verdict on round 29.** 303 (energy hold): the driver met 80% with a
median 91 energy (71; A 93, B 77, C 99), 25H gas cloud kited 27 to 22
(target 20), Expunged Gas 415 to 345, Eruption 183 (back-out 200). Its
back-out condition, 25H `no add at a transition` over 15, tripped (17): 16
pulls met 80% with an add up, holds lasting 37-131 s and leaking 0.9-2.8%.
303 is the user's decision and 316 targets that leak, so kept; judge it
again on 316's build. 303's ooze spit failed 5 (6), see fix 3. 306: the
holder walked with him behind a median 12% (33%, target 10%), his melee
173 to 119, Mutated Slime 85 to 37, plague holders 9 (target 9), 25N clean
8 to 16. Spot moves rose 3.4 to 4.9 a minute, over the 4.7 back-out, but
the yards a minute fell 95 to 84 and every harm figure fell: the
nearest-the-fouled pick is the user's 306, so kept.

**1. Decision 316** (25H `no add at a transition` 17). The heroic gate
opens at 84%, not 82%, so a hold leaking up to 2.9% ends above 81%.

**2. The ooze stack point clear of bombs and goo** (25N Choking Gas
Explosion 33, Malleable Goo 33; 25N stackers 116 hits in 13 pulls, 25H 65
in 7). Root cause: `Dodges()` skips stack duty, and the stack point, 1.5 yd
toward his table, ignored every hazard: iccn20's 2:30 blast hit 17
stackers, inside the gas at 1.9 yd; iccn16's goo killed 8 (A's P2 wipe);
icch22's goo 24. Built: the point stays while nothing reaches within a yard
of it; else the ring point nearest it, 1.5, 2.75 or 4 yd off the victim
(16 bearings, in the room), clear of gas, armed blasts, goo landing within
2 s, every bomb's 10 yd blast, goo in flight and puddles; else the base
point if only blasts and goo still to come cover it; else a ring point
clear of all but those; else one clear of gas and puddles; else the base
point. A stacker inside gas, an armed blast or landing goo walks out even
within 1.5 yd of the point. Within 4 yd the eruption is still shared.
Reader: `--guide` `stack out of blasts and goo`, hits of either on a bot
whose `pp.stack` names a victim; test. Review: the lane's last resort, the
dodge's nearest clear spot up to 30 yd off, was backed out as a plan
change (decision 38, question 2); 84 of the 116 25N hits and 43 of the 65
25H came from a blast or goo covering every point within 4 yd (the
blast's bomb, the goo's landing point, at radius plus 1 yd).

**3. The transition ooze hold from 80% itself** (303 failing 5). icch12,
icch16 and icch21 spat on the P1 ooze 0-106 ms after 80%: the bots see
phase 2 one hit before he turns passive, with the gate already off. Built:
on heroic, phase 2 holds ooze spits until he has resumed once. icch9 and
icch30 spat 2.4-3.4 s before his first swing, after he turned aggressive:
the reader reads the resume off that swing; not changed.

**Not picked:** 25N 35% leak (question 1); B's roster gap (State); 25H 237
stacked 15, Blink 8, iccn8's goo at 5:12 killing 10 who dodged to one
point: not root-caused.

**Next window should show:** no Choking Gas Explosion or Malleable Goo hit
on a stacker but from a blast or goo covering every point within 4 yd of
the victim (on `67d59dd12` 25N 32 of 116, 25H 22 of 65); 25H `no add at a
transition` under 10 (17), driver energy at 80% a median 90+ in B (77);
25H 303 ooze spit at most 2 (5); 25H transition re-pick unslowed in under
3 pulls (8).
Back out the stack point if eruption deaths pass 60 on 25N (41) or 220 on
25H (183), or `healers off the ooze stack` fails over 6 (3).

**Shared code:** none touched. **Questions:** State 1 and 2.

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
  turning aggressive 0.5-6 s before his first swing as he walks back; a
  swing the tank avoids writes no `dmg` row.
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
  skip ooze stackers, so only the stack point keeps them clear: within 4
  yd of the victim, else a step out up to 30 yd off (318), also when no
  ring point lies in the room (victim past ~46 yd, by his table); walking
  in they leave or hold short of armed blasts and landing goo (round 33).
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
  energy leaves only by a 45 spit; over 96 the driver eats only the newest
  pair, the overflow lost (320): the core casts Eat Ooze at full energy
  (`Spell::CheckItems`' full power check covers player item casts only),
  on its 1 s cooldown. So the pair landing before 80% is gone by the
  transition's spits: 25H energy at 80% a median 90.5 (98.5 before 320).
- Gate (39% at every difficulty, 84% heroic): an add lives a median 24-28
  s, dying 7-16 s before the next experiment. A hold leaks 1-1.5% (25H
  1.5-2.4%), mostly the holder, so the ~3% push (~15 s at 0.2%/s) never
  fits between adds: every hold reaches the 45 s cap and pushes with the
  next experiment's add alive, which the kill order hits first (iccn13
  1.8% in 28.8 s). On `55efd424b` 39% to 35% took a median 95 s (31 s
  from 37%), 84% to 80% 94-95 s.
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); an eat gives 4 energy for about 4.85k (25N) or 6.2k
  (25H) of Slime Puddle; a new one starts at 0 energy.
- Tanks: a player can't dodge, parry or block a swing from behind; P3 swings
  land 25-28k. The P3 holder backs him at 4.5 yd/s to a new stand (306).
- Healers: never short of mana, moving about half the time under 80% raid
  health. Mutated Plague: 180 s, removal heals him per stack.

### Status on the newest build (`55efd424b`, round 32's code)

Clean kills of 10, closest wipe.

| Design | 25N | 25H |
|---|---|---|
| A | 5/10, 2.9% | 2/10 (icch4, 10), 13% |
| B | 4/10, 0% | 0/10, 26% |
| C | 6/10, 7% | 0/10, 30% |

25N median 8:59 (kills 8:54), 15 kills, all clean; 15 wipes: 3 in P1-P2
(iccn23 78%, iccn17 49%, iccn29 47%), 12 in P3, 5 past 9:30. 25H median
4:47, 2 kills (icch4 2 deaths, icch10 0); 22 wipes at 55-78%, 8 pulls
reaching P3 (5). Deaths in Round 33.

### Open failures, ranked

Pulls missed by `--guide` on `55efd424b` (60 pulls; 25N, 25H):

1. **Gas cloud kited** 37 (9, 28), kiters healed 5 (0, 5): 25H transition
   chases unslowed 67 times in 19 pulls in its first 50 s (18 in 8), the
   driver short at 80% (320); 6 of 9 25N catches by clouds left from 35%.
2. **No add at a transition** 29 (13, 16): every hold reaches the cap
   (Fight model; 317 question, 316 the same).
3. **Plague holders healed** 17 (12, 5): late 25N P3s near berserk.
4. **Stack out of blasts and goo** 11 (8, 3): round 33.
5. Blink 10 (2, 8; jumps not landing farther), Divine Sacrifice 7 (1, 6),
   off-tank in taunt range 6 (5, 1).
6. Healers off the ooze stack 3, 242 slash 3, 237 stacked before the pick
   3, P3 covers 2, Bloodlust, 237 melee off a picking cloud and 239 by his
   table 1; table side, 252, out of puddles and 303 0.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-27 | Bookings, cloud spits, stackers stay, the video and animated guides (62, 235-242), covers, heals, kite walks, slot healers, 217, 252, the slash, a P3 tank back into taunt range, 271, 281, the meal spot, the driver's drink, 296; 280, the onward leg and round 28's look-ahead backed out | hold (history) |
| 29 | 303: the heroic 82% hold waits for the driver's 90 energy (gate `4`), no ooze spit in the 80% transition; 306: a fouled P3 spot moves to the clear one nearest it, the holder backs him | holds: 25N clean 8 to 16, kills 17, 25H's first 2 kills; see Round 30 |
| 30 | 316: the heroic gate from 84%; the ooze stack point clear of bomb gas, blasts and goo within 4 yd of the victim; the transition ooze hold from 80% itself | 316 short: 25H adds at 80% 16 to 11 (under 10), driver at 80% a median 99; stack point holds, stacker hits 181 to 63; ooze hold 5 to 9 (Round 31) |
| 31 | The heroic transition ooze hold until he is back in melee of his victim, at most 10 s after he turns aggressive | holds: 303 spits 9 to 2, both with his victim in reach, 0 under the fixed reader; back-outs clear (Round 32) |
| 32 | 317: the gate from 39%; 318: ooze stackers step out of a blast or goo covering every point within 4 yd; 320: the full driver eats the newest pair | 317's back-out fired (question); 318 partial: stack out 19 to 11, hits 136 to 53; 320 holds: 252 11 to 0, 237 stacked 20 to 3, 80% energy 98.5 to 90.5 (Round 33) |
| 33 | Stack: step out with no ring point in the room; walking in, leave or hold short of armed blasts and landing goo | pending |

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
- Stackers stay on the ooze's target until it dies (38), stepping to the
  nearest clear spot up to 30 yd off while an armed blast or landing goo
  covers every point within 4 yd of the victim, back once it lands (318);
  two healers stay at their slots, at every size (215, 241).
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
- The driver stays out of slime puddles except its meal; no healer on it
  (181). From 96 energy it still eats a newly landed pair whole, the
  overflow lost, at every difficulty (320, amending 217's stop at 100).
- The hold before each transition and its check: 84% on heroic only (316,
  amending 182's 82%), 39% at every difficulty (317, amending 281's 37%),
  adds holding it 45 s at most (182, 281); on heroic the 84% hold lasts
  until the driver has 90 energy, within that cap (303).
- A bot channelling Ritual of Souls stops when it enters combat (305,
  shared code).
- No done call.

### Open questions

1. **317's back-out fired: keep 39%?** 25N median kill 8:54 (limit 8:30),
   5 wipes past 9:30 (limit 2), kills 18 to 15. Options: A back to 37%
   (recommended: the 37% hold was 26.5 s and 15 of 17 clean-35% pulls
   killed); B keep 39%, and past the cap push him with the add left to its
   victim and kiters (new tactic); C keep as is. 84% (316) has the same
   cap-then-push shape. Kept at 39% until answered.

## Round 33 (build `55efd424b`, round 32's code)

**Read:** window reports `w189-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide`, `--transition`, `--adds`
and `--puddles` over all 60, `--phases` over 25N and `--abom` over 25H
here and on `9afb6ab40`; the new `--gate` over both builds' 120 traces;
scratch: blast and goo hits on ooze stackers against the victim's distance
from the room's centre.

**Deaths** (25N, 25H; `9afb6ab40` in brackets): his melee 143 in 16 pulls
(73), 104 (103); Mutated Plague 129 in 9 (50); Expunged Gas 97 in 8 (88),
418 in 27 (256); Mutated Slime/Slime Puddle 50 (30), 12 (91); Eruption 23
(41), 92 (141); Bloat 12, 100 (56); Malleable Goo 12 (49); Transformation
8, 96 (127); Choking Gas Explosion 7, 9; Unbound Plague 12, Adhesive 11
(25H).

**Verdict on round 32.**
317 (39%): back-out fired, so it is the user's call (Open questions).
- 25N median kill 8:54 (7:52), and 5 wipes ran past 9:30: iccn4, 5, 8, 11
  and 12.
- `--gate`: the 39% hold ran a median 95 s to 35% (31 s from 37%), pp.gate
  holding 67.2 s (26.5).
- The first push came at a median 48 s and 37.9% (23 s, 35.8%), with an
  add up in all 27 holds (20 of 25); 18 of 27 pushed twice or more (4).
- 35% was met with an add up in 13 (8). P2 lasted a median 5:25 (4:30), and
  P3 wipes rose to 12 (7); 6 of 9 25N cloud catches came from clouds left
  from 35% (iccn9, 13, 24, 26, 27, 28).
- Root cause in the Fight model's gate line (`PutricideTargets.cpp:203-228`).
  The 84% hold shows the same: a median 94-95 s to 80% on both builds, the
  first push near 50 s and 82.4% with an add up, and 80% met with an add up
  in 14 of 30 (13). That root-causes 316's open gap.

318: partial.
- Stack out fails fell from 19 to 11 (8, 3; target at most 3) and stacker
  hits from 136 to 53 (target under 30).
- 25N goo deaths fell from 49 to 12 (target met).
- Back-outs clear: Eruption deaths 23 and 92, healers off the stack 3, table
  side 0.

320: holds.
- 252 failed 0 (11), 237 stacked 3 (20), 25H Slime Puddle deaths 12 (91).
- Back-outs clear: out of puddles 0, Transformation 96.
- Side effect: the 25H driver met 80% with a median 90.5 energy (98.5), 11
  under 80 (7). Transition chases ran unslowed 67 times in its first 50 s,
  over 19 pulls (18 over 8). Kept, one build being no trend; transition-window
  deaths still fell from 153 to 132.

**1. Stackers by his table** (20 of the 53 hits, 2 pulls).
- iccn19: goo cast at 6:17.4 landed at 6:20.9 on a victim 52.5 yd from the
  centre, 12 hits, 7 dead, opening the wipe.
- iccn8, 5:02.9: a blast on a victim 51 yd out, 8 hits.
- Cause: `OozeStackPoint` keeps only ring points within 42 yd of the centre
  (`PutricideStack.cpp:352-361`). Past about 46 yd the ring is empty,
  `StruckRing` of an empty ring is false (`:282-295`), and the stacker takes
  the base point inside the hazard.
- Built (`:363-368`): with an empty ring, `StepOut` runs while an armed blast
  or landing goo plus 1 yd, or a goo in flight, covers the base point; else
  the stacker keeps the base point.

**2. Stackers walking in** (the other 33 hits, mostly blasts with a full ring).
- iccn14: stackers dodged a blast at 5:10.4, then a new victim's stack at
  5:10.96 walked them back through it: 6 hits and 4 dead at 5:12.2.
- iccn19, 2:29-2:32: stackers walked 30 yd from near him through the bomb
  area, 8 hits.
- Also icch18 6:42 (6), icch21 7:57 (4), iccn30 2:30 (3).
- Cause: `GetPpStackWalk` walked straight to the point, and nothing checked
  the walk.
- Built (`:258-280`, `:461-468`), for a point clear of armed blasts and
  landing goo: a stacker within 1 yd of one walks to the nearest spot clear
  of them (2 yd rings to 30 yd, nearest the point first). One whose straight
  walk crosses one holds, and `IccPutricideStackAction` stops it there, free
  to cast (`PutricideActions.cpp:311-318`). Holds last 2 s at most: a blast
  is armed from 8 s and goes off at 10, and goo counts within 2 s of landing.

**Reader:**
- New `--gate`: each hold split by `pp.gate` state, with his health, the
  adds and the energy, plus the experiments cast and the adds at the
  crossing.
- The stack-out line now counts hits on a victim with no ring point in the
  room apart. Over this window that gives 20, all in iccn19 and iccn8.
- Tests added.

**Not picked:** gas cloud kited 37 (320's reserve, the gate); plague holders
healed 17 (late P3s); Blink 10 (jumps not landing farther, not root-caused).

**Next window should show:**
- `stack out of blasts and goo` at most 3 (11).
- Stacker hits under 20 (53), 0 of them on a victim with no ring point in
  the room (20).
- 25N Choking Gas Explosion deaths under 5 (7).

Back out round 33's walk-in hold:
- if Eruption deaths pass 60 on 25N (23) or 200 on 25H (92);
- or if `healers off the ooze stack` fails in more than 3 pulls (3).

Back out 320 (restore 217's stop at 100) if the 25H driver again meets 80%
with a median under 95 energy and `gas cloud kited` fails in more than 25
25H pulls (28).

**Shared code:** none touched. **Questions:** State 1.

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
  yd of the victim, else a step out up to 30 yd off (318).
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
  on its 1 s cooldown.
- Gate (39% at every difficulty, 84% heroic): an add lives a median 24-28
  s, dying 0-10 s before the next cast. A 45 s 25H hold leaks 1.5-2.2%,
  mostly the holder; the 84% holds ran 62-77 s on `9afb6ab40`, leaking
  1.5-2.4%. The 37% holds ran 42-66 s, leaking 0.8-1.7%, so the push met
  35% with an add up.
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); an eat gives 4 energy for about 4.85k (25N) or 6.2k
  (25H) of Slime Puddle; a new one starts at 0 energy.
- Tanks: a player can't dodge, parry or block a swing from behind; P3 swings
  land 25-28k. The P3 holder backs him at 4.5 yd/s to a new stand (306).
- Healers: never short of mana, moving about half the time under 80% raid
  health. Mutated Plague: 180 s, removal heals him per stack.

### Status on the newest build (`9afb6ab40`, round 31's code)

Clean kills of 10, closest wipe.

| Design | 25N | 25H |
|---|---|---|
| A | 4/10, 0.2% | 0/10, 10% |
| B | 6/10, 0.3% | 0/10, 48% |
| C | 7/10, 2.6% | 2/10 (icch21, 30), 45% |

25N median 7:52, 18 kills, 17 clean; 12 wipes: 4 opened by goo on the ooze
stack, 2 at 34-35% by a cloud left from 35%, 2 by P1-P2 Expunged Gas, 4 in
P3. 25H median 4:34, 3 kills (icch6 6 deaths); 21 wipes at 64-79%, 5 pulls
reaching P3 (6 on `fecf2eaa0`). Deaths in Round 32.

### Open failures, ranked

Pulls missed by `--guide` on `9afb6ab40` (60 pulls; 25N, 25H):

1. **Gas cloud kited** 23 (5, 18), **kiters healed** 20 (3, 17): the 25H
   transition re-pick unslowed in 8 pulls; eruptions throw kiters holding
   in the stack toward it (237).
2. **No add at a transition** 21 (8, 13): 13 25H pulls met 80% with an
   add up (316; not root-caused), 8 25N pulls 35% (317, round 32).
3. **Uneaten full-driver pairs** (320, round 32): 237 stacked before the
   pick 20 (25H), 252 pairs eaten 11, out of puddles 7, 236 by his table
   3 (25H).
4. **Stack out of blasts and goo** 19 (13, 6): 95 of 136 hits with every
   point within 4 yd covered (318, round 32).
5. Divine Sacrifice 10 (2, 8), Blink 10 (3, 7), plague holders healed 9
   (6, 3).
6. 237 melee off a picking cloud 5, off-tank in taunt range 3, Bloodlust 2,
   242 slash 2, 237 kited through 2, ooze stack on the table side, Feign
   Death, healers off the ooze stack and P3 covers 1; 303 0 (reader fix).

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-27 | Bookings, cloud spits, stackers stay, the video and animated guides (62, 235-242), covers, heals, kite walks, slot healers, 217, 252, the slash, a P3 tank back into taunt range, 271, 281, the meal spot, the driver's drink, 296; 280, the onward leg and round 28's look-ahead backed out | hold (history) |
| 29 | 303: the heroic 82% hold waits for the driver's 90 energy (gate `4`), no ooze spit in the 80% transition; 306: a fouled P3 spot moves to the clear one nearest it, the holder backs him | holds: 25N clean 8 to 16, kills 17, 25H's first 2 kills; see Round 30 |
| 30 | 316: the heroic gate from 84%; the ooze stack point clear of bomb gas, blasts and goo within 4 yd of the victim; the transition ooze hold from 80% itself | 316 short: 25H adds at 80% 16 to 11 (under 10), driver at 80% a median 99; stack point holds, stacker hits 181 to 63; ooze hold 5 to 9 (Round 31) |
| 31 | The heroic transition ooze hold until he is back in melee of his victim, at most 10 s after he turns aggressive | holds: 303 spits 9 to 2, both with his victim in reach, 0 under the fixed reader; back-outs clear (Round 32) |
| 32 | 317: the gate from 39%; 318: ooze stackers step out of a blast or goo covering every point within 4 yd; 320: the full driver eats the newest pair | pending |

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

None.

## Round 32 (build `9afb6ab40`, round 31's code)

**Read:** window reports `w187-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide` over all 60, `--puddles`
and `--abom` over 25H; scratch: blast and goo hits on ooze stackers
against the 4 yd ring, his victim's distance at each transition ooze spit,
Eat Ooze casts at full energy in older traces.

**Deaths** (25N, 25H; `fecf2eaa0` in brackets): Expunged Gas 88 in 4
pulls (71), 256 in 17 (322); his melee 73 in 15 (65), 103 (98); Eruption
41 in 8 (6), 141 in 24 (161); Mutated Plague 50 in 3 (175), 11; Malleable
Goo 49 in 5 (10), 6; Mutated Slime/Slime Puddle 30 (37), 91 in 13 (80);
Transformation 21 (7), 127 (101); Bloat 13 (6), 56 (81); Choking Gas
Explosion 13 (10), 10 (16); Unbound Plague 17 (16, 25H).

**Verdict on round 31.** The melee latch holds: 25H transition ooze spits
9 to 2 (A 2 to 1, B 7 to 1, C 0), both with his victim already in reach:
icch2's tank 1.0 yd off him at 3:40.4, the spit at 3:42.7, his first
landed swing at 3:43.9; icch7's victim 7.9 yd off as he turned aggressive
at 2:55.5, the spit at 2:55.7, the swing at 2:58.6. Avoided swings write no
`dmg` row, so the reader's resume lagged: reader fix below, 0 failing.
Back-outs clear: the re-pick unslowed in 8 pulls (icch1, 2, 4, 8, 9, 10,
11, 24; limit more than 8), 25H Expunged Gas 256 (limit 360).

**1. The gate from 39%** (decision 317, amends 281; 25N `no add at a
transition` 8). iccn1, 4, 5, 8, 12, 16, 26 and 27 met 35% with a cloud or
ooze up after 37% holds of 42-66 s leaking 0.8-1.7%: past the cap the push
started at 35.3-36.2% with the add alive. Built: `GATE_PHASE2_PCT` 39
(`PutricideTargets.cpp:35`).

**2. Ooze stackers step out** (decision 318, amends 38; `stack out of
blasts and goo` 19). 95 of 136 blast and goo hits on stackers came with
every point within 4 yd of the victim covered (25N goo 76, blast 13; 25H
goo 6); iccn30's two goos killed 18. Built
(`PutricideStack.cpp:257-315`, `:360`): when an armed blast or landing goo
plus 1 yd covers every ring point outside a puddle, one at least,
`StepOut` keeps the stacker's own spot if clear, else takes the nearest on
2 yd rings round it in the room and within 30 yd of the victim, a yard
clear of gas, armed blasts and landing goo and out of puddles (goo in
flight too where it can). Once it lands the ring clears and they walk
back. The other 41 hits came with the ring open, mostly stackers walking
in from afar: not changed.

**3. The full driver eats the newest pair** (decision 320, amends 217;
252 11, 237 stacked before the pick 20). Pairs landing at 99 energy got 0
eats, and at 75 the driver stopped mid-pair as it crossed 96 (icch18,
icch12, icch2 `--puddles`). Built: the scan stamps each puddle's first
sighting and the newest one's (`PutricideTick.cpp:213-225`); while an eat
would overflow, `Edible` (`PutricideAbomination.cpp:48-57`) keeps the meal
and picks only puddles first seen within 6 s of the newest, and the plan's
eat gate lets those through (`:465`). The core's 1 s cooldown paces the
eats: older eats at full energy came at least 1 s apart.

**Reader:** 303's 80% window now ends at his first swing or his first
snapshot with his victim within 8 yd (or 10 s after it first shows), each
10 s or more after 80%; the late window opens at 39%; test. All 9
`fecf2eaa0` spits still fail.

**Not picked:** 13 25H pulls meeting 80% with an add up after 62-77 s
holds (not root-caused); the 25H re-pick unslowed 8 (Known gaps); Divine
Sacrifice 10, Blink 10, plague holders healed 9.

**Next window should show:** 25N `no add at a transition` at 35% in at
most 3 pulls (8); `stack out of blasts and goo` at most 3 (19), stacker
hits under 30 (136), 25N Malleable Goo deaths under 15 (49); 25H `252
pairs eaten as they land` at most 2 (11), `237 stacked before the pick`
at most 10 (20), Slime Puddle deaths under 60 (91), `--puddles` pairs
landing over 96 energy eaten; 303 0 (2).
Back out 317 (ask the user) if the 25N median kill passes 8:30 (7:52) or
more than 2 25N wipes last past 9:30 (2); 318 if Eruption deaths pass 60
on 25N (41) or 200 on 25H (141), or `healers off the ooze stack` or `ooze
stack on the table side` fails over 3 (1, 1); 320 if `abomination out of
puddles` fails over 10 (7), Slime Puddle kills the abomination in more
than 3 25H pulls, or 25H Transformation deaths pass 160 (127).

**Shared code:** none touched. **Questions:** none.

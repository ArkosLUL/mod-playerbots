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
- 25H transition cloud (a1, `55efd424b`, pre-stack by his table): none died
  before he resumed, keeping a median 73% health; a median 3 of 12 Gas
  Variable bots within 30 yd, dealing 26% of its damage; the first kiter 36
  yd off the stack; 1-2 spits in the 52 s after 80% (videos: dead within
  40 s, four spits). Its re-pick about 24 s after its first bloat runs
  unslowed unless the driver met 80% with two spits.
- Puddles: 7 stacks at spawn, +1 every 1.5 s to 50, radius 2.5 x (1 + 0.2 x
  stacks); P3's reach 28 yd. Slime Puddle (25N: Mutated Slime) 5.4-7.2k a
  second. A puddle fouls spot 34 6-61 s after his first P3 swing.
- Eat budget: a pair eaten as it lands takes 6-8 of a 35 s cycle's 14 eats;
  energy leaves only by a 45 spit; over 96 the driver eats only the newest
  pair, the overflow lost (320); the core casts Eat Ooze at full energy on
  its 1 s cooldown. 25H energy at 80% a median 90.5 (98.5 before 320); the
  saved puddle (325) refills it in the transition.
- Gate (37% at every difficulty again, 84% heroic): an add lives a median
  24-28 s, dying 7-16 s before the next experiment. A hold leaks 1-1.5%
  (25H 1.5-2.4%), mostly the holder, so the ~3% push (~15 s at 0.2%/s)
  never fits between adds: every hold reaches the 45 s cap and pushes with
  the next experiment's add alive, which the kill order hits first. On
  `55efd424b` 39% to 35% took a median 95 s (31 s from 37%), 84% to 80%
  94-95 s.
- Add health: ours 25H 2.64M (25N 2.11M), the template's x1.337; the
  videos' 1.98-2.32M, so ours carry 1.14-1.34x theirs, him 1.24-1.30x.
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); an eat gives 4 energy for about 4.85k (25N) or 6.2k
  (25H) of Slime Puddle; a new one starts at 0 energy.
- Tanks: a player can't dodge, parry or block a swing from behind; P3 swings
  land 25-28k. The P3 holder backs him at 4.5 yd/s to a new stand (306).
- Healers: never short of mana, moving about half the time under 80% raid
  health. Mutated Plague: 180 s, removal heals him per stack.

### Status on the newest build (`55efd424b`, round 32's code)

Clean kills of 10, closest wipe. Rounds 33 (`31f80dc48`) and 34 untested.

| Design | 25N | 25H |
|---|---|---|
| A | 5/10, 2.9% | 2/10 (icch4, 10), 13% |
| B | 4/10, 0% | 0/10, 26% |
| C | 6/10, 7% | 0/10, 30% |

25N median 8:59 (kills 8:54), 15 kills, all clean; 15 wipes: 3 in P1-P2
(iccn23 78%, iccn17 49%, iccn29 47%), 12 in P3, 5 past 9:30. 25H median
4:47, 2 kills (icch4 2 deaths, icch10 0); 22 wipes at 55-78%, 8 pulls
reaching P3 (5). Deaths in Round 33 (history).

### Open failures, ranked

Pulls missed by `--guide` on `55efd424b` (60 pulls; 25N, 25H):

1. **Gas cloud kited** 37 (9, 28), kiters healed 5 (0, 5): the 25H
   transition cloud outlives the transition (a1), its chases unslowed 67
   times in 19 pulls in its first 50 s (18 in 8); 325, 330 aim here. 6 of
   9 25N catches by clouds left from 35%.
2. **No add at a transition** 29 (13, 16): every hold reaches the cap
   (Fight model); 331 back to 37%.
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
| 1-28 | Bookings, cloud spits, stackers stay, the video and animated guides (62, 235-242), covers, heals, kite walks, slot healers, 217, 252, the slash, a P3 tank back into taunt range, 271, 281, the meal spot, the driver's drink, 296; 280, the onward leg and round 28's look-ahead backed out | hold (history) |
| 29-31 | 303: the heroic hold waits for the driver's 90 energy, no ooze spit in the 80% transition until he is back in melee; 306: the P3 spot leaves a fouled one for the clear one nearest it; 316: the heroic gate from 84%; the ooze stack point clear of gas, blasts and goo | hold (history) |
| 32 | 317: the gate from 39%; 318: ooze stackers step out of a blast or goo covering every point within 4 yd; 320: the full driver eats the newest pair | 317's back-out fired, replaced by 331; 318 partial: stack out 19 to 11, hits 136 to 53; 320 holds: 252 11 to 0, 237 stacked 20 to 3, 80% energy 98.5 to 90.5 (Round 33) |
| 33 | Stack: step out with no ring point in the room; walking in, leave or hold short of armed blasts and landing goo | pending |
| 34 | 325: one saved puddle from 84%; 330: the 80% pre-stack on the disc's north-east edge; 331: the gate from 37% | pending |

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
  where 236 puts them (271). On heroic from 84% the second of each pair is
  saved, eaten once to a small radius (lane may tune), regrowing, eaten in
  the 80% transition for its spits (325).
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
  The 1.5 s window stays as built (282); the heroic 80% pre-stack is on
  the disc's north-east edge, about (67.5 deg, 12 yd) off the centre, spot
  22 kept for P1-P2 (330, amending 237 and 283); if P1 adds still live
  24-28 s after it, the next step is tanking him there in P1-P2 too.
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
  amending 182's 82%), 37% at every difficulty (331, replacing 317's 39%),
  adds holding it 45 s at most (182, 281); on heroic the 84% hold lasts
  until the driver has 90 energy, within that cap (303).
- A bot channelling Ritual of Souls stops when it enters combat (305,
  shared code).
- No done call.

### Open questions

None.

## Round 34 (no new window; builds on round 33's `31f80dc48`)

**Read:** the window reports `w189-professor-putricide-25n-job1.md` and
`-25h-job2.md` again (round 32's code on `55efd424b`, judged in Round 33);
decisions 325, 330 and 331 and the video study
(`facts/professor-putricide-video.md`); the new `--transition` cloud block
over the 30 25H traces; `unit` rows' `mhp` for a2.

**Verdict:** none. No window ran round 33's code (`31f80dc48`, merged
untested) or this round's, so Round 33's verdicts stand. Deaths as there.

**a1, the 25H transition cloud** (30 pulls, `--transition`):
- Born 0-5 s after 80%; none died before he resumed (+38-42 s), keeping a
  median 73% health (53-95). 16 died a median 52 s after spawning (42-112),
  8 despawned in a wipe at 17-93%, 6 outlived the pull.
- Spits on it in the 52 s after 80%: 1 in 14 pulls, 2 in 16 (videos: 4).
- Gas Variable bots within 30 yd until he resumed: a median 3 of 12 living
  (1-8). They dealt a median 26% of its damage; most of the rest (median
  49%) landed after the Variables dropped.
- The first, slowed bloat's kiter ran a median 36 yd off the stack's
  middle (later bloats 31): the kite and the stack sat apart.
- So the 237 kite-through never brought the cloud into the Gas Variable
  half's reach by his table, which 330 moves to the disc.

**a2:** 25H adds 2,642,640 (25N 2,114,112), the template's 1,976,450
(1,581,160) x 1.337; him 65.26M (54.39M), x1.3. Videos: adds 2.32M (A) and
1.98M (B), him 52.7M and 50.2M. Boss doc Mechanics.

**a3:** the spot numbering reworded in the boss doc and the reader: 2-9 at
8 yd from 0 degrees, 10-17 at 16 yd from 22.5, each in steps of 45.

**Built:**
1. 325 (`Jobs/PutricideAbomination.cpp` `UpdateReserve`, `MayEat`): on
   heroic from the 84% gate's opening, the newest puddle landed since is
   saved (`pp.reserve`), so each pair's second once both are down. In P1
   it is eaten at any energy until its radius is under 5.25 yd (5 stacks,
   duty `trim`), once, then left; a superseded one is eaten whole at any
   energy. From P2 it is edible like any puddle while an eat doesn't
   overflow 100. Cleared in P3.
2. 330 (`PutricideCommon.h` `ICC_PP_DISC_STACK`, `PutricideStack.cpp`
   `DiscStackPoint`): in P2's heroic transition the pre-stack is (4361.23,
   3222.87), 12 yd at 67.5 degrees off the centre, while no puddle edge plus
   a yard or bomb blast reaches within 4 yd; else the nearest clear point
   on 2-8 yd rings (16 bearings); else the spot. The 35% transition keeps
   the table point and its 13 yd reach check (the disc point lies 20.4 yd
   from spot 22). The slowed kite's leg ends follow the new point.
3. 331: `GATE_PHASE2_PCT` 39 to 37 (`PutricideTargets.cpp`).

**Reader:** `--transition` adds the saved puddle (stacks at 80%, eats until
he resumes) and the cloud block above; `--guide` adds `325 one puddle saved
for 80%`, 252 leaves saved puddles out, 237 stacked reads 80% against the
disc point (8 yd), 303 from 37%. Tests added.

**Next window should show** (25H unless noted; Round 33's targets too):
- `325` passing in most pulls reaching 80%; 252 failing at most 3 (0).
- `237 stacked before the pick` at 80% within 8 yd of the disc point,
  failing at most 5 (3).
- Transition cloud: a median under 40% health as he resumes (73%), dead
  before then in most pulls (0), Gas Variable bots within 30 yd a median
  6+ (3), 3+ spits in the 52 s after 80% (median 2).
- `gas cloud kited` under 20 (28); Expunged Gas deaths under 300 (418).
- 25N: median kill under 8:30 (8:54), at most 2 wipes past 9:30 (5),
  35% met with an add up in at most 10 pulls (13).

**Back out:**
- 325 (every puddle eaten as it lands again) if Slime Puddle deaths pass
  60 (12) or 252 fails in more than 3 pulls (0).
- 330 (the table pre-stack at 80% again) if `237 stacked before the pick`
  fails in more than 5 pulls (3) or deaths in the transition's first 50 s
  pass 132 (132).
- 331 is the user's: if 25N meets 35% with an add up in more than 12
  pulls (13 at 39%, 8-12 at 37%), ask.
- Round 33's walk-in hold and 320 back-outs stand.

**Navprobe before merge:** (4361.23, 3222.87, 389.40), the 80% pre-stack,
and its 2-8 yd rings.

**Shared code:** none touched. **Questions:** none.

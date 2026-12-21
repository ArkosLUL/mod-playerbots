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
  skip ooze stackers: the stack point keeps them out of both (318, round
  33; boss doc Ooze stack).
- Cloud: 8.05 yd/s against the kiter's 7, reaching it at 9.4 yd between
  centres (its combat reach 6.6); unslowed catches come in 5-10 s whatever
  the route. Nitro Boosts or Regurgitated Ooze (20 s, -50%) save a chase.
  Caught at s stacks, Expunged Gas hits the raid for the per-stack amount
  (25N 1.5k) times s(s+1)/2. A cloud re-picks 1 s after a catch, a bloat
  run out or a kiter's death.
- 25H transition cloud (a1): with the pre-stack on the disc (330,
  `6bfeb8f2b`) 9 of 12 Gas Variable bots stood within 30 yd (3 by his
  table), yet it kept a median 67% as he resumed (73%), 3 of 29 dead
  before; 2 spits in the 52 s after 80% (videos: dead within 40 s, four
  spits).
- Puddles: 7 stacks at spawn, +1 every 1.5 s to 50, radius 2.5 x (1 + 0.2 x
  stacks); P3's reach 28 yd. Slime Puddle (25N: Mutated Slime) 5.4-7.2k a
  second. A puddle fouls spot 34 6-61 s after his first P3 swing.
- Eat budget: a pair eaten as it lands takes 6-8 of a 35 s cycle's 14 eats;
  energy leaves only by a 45 spit; over 96 the driver eats only the newest
  pair, the overflow lost (320); the core casts Eat Ooze at full energy on
  its 1 s cooldown. 25H energy at 80% a median 100 with 325 (90.5).
  Revitalize, a Rejuvenation proc, gives it 8 (48540).
- Gate (37%, heroic 84%): an add lives a median 24-28 s, dying 7-16 s
  before the next experiment; a hold leaks 1-2.4%. The lead off the last
  add's kill rate (~130k/s, ~200k on him) ran long: every heroic hold hit
  the 45 s cap (341).
- Add health: ours 1.14-1.34x the videos', him 1.24-1.30x (boss doc).
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); an eat gives 4 energy for about 4.85k (25N) or 6.2k
  (25H) of Slime Puddle; a new one starts at 0 energy.
- Tanks: a player can't dodge, parry or block a swing from behind; P3 swings
  land 25-28k. The P3 holder backs him at 4.5 yd/s to a new stand (306).
- Healers: never short of mana, moving about half the time under 80% raid
  health. Mutated Plague: 180 s, removal heals him per stack.

### Status on the newest build (`6bfeb8f2b`, rounds 33-34's code)

Clean kills of 10, closest wipe; `9aed8c1b4`, an upstream merge, ran the
same Putricide code.

| Design | 25N | 25N `9aed8c1b4` | 25H |
|---|---|---|---|
| A | 7/10, 1.9% | 7/10, 1% | 0/10, 15% |
| B | 5/10, 0.3% | 6/10, 1.1% | 1/10 (icch2), 23% |
| C | 8/10, 1.1% | 7/10, 3.6% | 0/10, 14% |

25N median kill 7:58 (8:54), 4 wipes past 9:30 (5). 25H median 4:49, 13
pulls reaching P3 (8), 17 wiping at 72-82%, 10 in the 80% transition.
Deaths in Round 35.

### Open failures, ranked

Pulls missed by `--guide` on `6bfeb8f2b` (25N, 25H), 25N `9aed8c1b4` in
brackets; the 341-345 lines fail every pull there.

1. **No add at a transition** 33 (9 [9], 24): every heroic hold reaches
   the cap (Fight model); 341 aims here.
2. **Gas cloud kited** 31 (4 [7], 27), kiters healed 11 (2 [2], 9): the
   25H transition cloud outlives the transition (a1); boosts burnt 22-31
   yd off the cloud (343).
3. **Plague holders healed** 16 (8 [9], 8): late 25N P3s near berserk.
4. Blink 8 (345), Divine Sacrifice 7, 237 stacked 7 (25H), off-tank in
   taunt range 6, 242 slash 5; 236, 303 and 237 kited through 4 (25H);
   stack out of blasts and goo 3, healers off the ooze stack 3, 239 2;
   four lines 1; 252, 325 and seven more 0.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-28 | Bookings, cloud spits, stackers stay, the video and animated guides (62, 235-242), covers, heals, kite walks, slot healers, 217, 252, the slash, a P3 tank back into taunt range, 271, 281, the meal spot, the driver's drink, 296; 280, the onward leg and round 28's look-ahead backed out | hold (history) |
| 29-31 | 303: the heroic hold waits for the driver's 90 energy, no ooze spit in the 80% transition until he is back in melee; 306: the P3 spot leaves a fouled one for the clear one nearest it; 316: the heroic gate from 84%; the ooze stack point clear of gas, blasts and goo | hold (history) |
| 32 | 317: the gate from 39%; 318: ooze stackers step out of a blast or goo covering every point within 4 yd; 320: the full driver eats the newest pair | 317 replaced by 331; 318 and 320 hold (Round 33) |
| 33 | Stack: step out with no ring point in the room; walking in, leave or hold short of armed blasts and landing goo | holds: stack out 25N 3 (8), 25H 0 (3) (Round 35) |
| 34 | 325: one saved puddle from 84%; 330: the 80% pre-stack on the disc; 331: the gate from 37% | 325, 331 hold; 330's back-outs fired, question 1 (Round 35) |
| 35 | 341-345 (Round 35) | pending |

### Rejected

- Waiting a booking out; spitting on any cloud once up; snares on the adds
  (set -362); Hand of Freedom on the kiter; rings at 12 and 22 yd;
  stacking during the adhesive's cast (no victim until it ends).
- A smarter kite leg against an unslowed cloud: caught as fast (rounds 4,
  13, 19); Nitro Boosts within 15 yd plus on stack walks (10): 85 of 199
  kiters found it on cooldown.
- Releasing a far staying healer (8); Fury warriors and ferals as sharers:
  no taunt. Dotting the green ooze before the Variables; spitting past 45
  yd (13); a healer on the abomination (181). The boss as a kite hazard
  (10): kiters turned into the cloud.
- Healing every bloated kiter first (16): an unslowed one only lives to
  the catch. Vanish, Divine Shield or Ice Block on the ooze, color-only
  picks, the sunder split (animated).
- Gas Variable bots in reach of the 25H transition cloud (22, and 330's
  disc): it still outlives its re-pick.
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
- The animated guide (236-242): the raid stacked on him near his table
  (236); heroic transitions stacked before the pick, the cloud kited
  through the stack, melee on a new cloud 1.5 s (237, heroic only);
  Unbound Plague passed from the 8th second in P1-P2, bouncing in the P3
  pack (238); P3 by his table with Pain Suppression on sharers (239;
  checked from his first P3 swing until a puddle fouls spot 34, 294);
  Blink away from the ooze (240); slash while eating, no heroic ooze spit
  from the hold (242), in P1 (296) nor in the 80% transition until he
  resumes (303), normal lust after Tear Gas (242). Lanes may tune 199 and
  the pass second, 6-10 (243); the 1.5 s stays (282). The heroic 80%
  pre-stack is on the disc's north-east edge, (67.5 deg, 12 yd) off the
  centre, P1-P2 kept on 22 unless P1 adds still live 24-28 s (330,
  amending 237 and 283).
- P1-P2 with a driver: him tanked at the eaten puddle's edge wherever it
  lies, stepping back as it grows, melee on his far side clear of it, the
  driver eating and slashing; nothing eaten, he stays (342, assumption).
- Once a puddle fouls 34, a fouled spot moves to the clear one nearest it,
  never back toward his table; the holder faces him while dragging him to
  any new spot (306).
- Raid covers in Putricide's own code (74); soulstones behind a setting
  (75), off (132); Mutated Plague holders healed first (76); pets on the
  stack (110). Decision 107's skips stay.
- Kite boosts only with the cloud within about 8 yd, lane may tune (343,
  replacing 114); a resto druid's Rejuvenation on the ridden abomination
  under about 92 energy, lane may tune (344); warlocks' Demonic Circle
  placed before the pull, again on expiry or at his table in P3 (345).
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
  until the driver has 90 energy, within that cap (303); damage stays on
  him down to 83% while no add lives, the lead off his own loss (341;
  37% unchanged, assumption).
- A bot channelling Ritual of Souls stops when it enters combat (305,
  shared code).
- No done call.

### Open questions

1. **Back out 330 (the user's)?** Its aim moved (Gas Variable bots near
   the cloud 3 to 9), but both round 34 back-outs fired: 237 stacked 7
   (limit 5), transition deaths 273 (132). Recommended: keep through
   r35, since 341 changes how the raid reaches 80%; back out if the
   transition's first 50 s still kill over 200.
2. **The 35% lead off his own loss too?** It still reads the add kill
   rate; 25N met 35% with an add up in 9 pulls. Recommended: yes.
3. **Casters' group follow him to a far meal?** 342 takes him anywhere;
   the group keeps the spot. Recommended: wait for the window; if 236's
   ranged-to-him median passes 20 yd, anchor the group on the meal.

## Round 35 (build `6bfeb8f2b`, rounds 33-34's code; user-ordered)

**Read:** `w195-professor-putricide-25n-job1.md` and `-25h-job2.md`
(`6bfeb8f2b`, 30 + 30 pulls, 60 raids at once) and
`w199-professor-putricide.md` (25N on the upstream merge `9aed8c1b4`, 33
traces); `--guide` and `--transition` over every trace; decisions 341-346;
the user's 25H recording, trace `631_6_professor-putricide_1797795476`.

**Deaths:** 25N `6bfeb8f2b` 20 clean kills; wipes iccn19 (63%) and iccn2
(35%) to Expunged Gas after an eruption, 8 in P3 (Mutated Plague 102 in
7 pulls, his melee 87, Mutated Slime 55). 25H 1 kill (icch2, 5 deaths);
10 wipes in the 80% transition's first 50 s (Expunged Gas chains), 7 more
at 72-82%, 12 in P3 (his melee, Mutated Plague in icch1 and icch21,
eruptions in icch27 and icch30). 25N `9aed8c1b4`: 20 clean, Mutated
Plague 102, his melee 101, Mutated Slime 43, Expunged Gas 42.

**Verdict on rounds 33-34** (their first window):
- 33: stack out of blasts and goo 25N 3 of 29 (8), 25H 0 of 13 (3): holds.
- 325: 0 of 29 25H pulls fail, 252 0 (0); the driver met 80% with a
  median 100 energy (90.5): holds.
- 330: Gas Variable bots within 30 yd of the transition cloud a median 9
  (3), yet it kept 67% as he resumed (73%), dead before in 3 of 29 (0),
  2 spits (2). Both back-outs fired (237 stacked 7, transition deaths
  273); 330 is the user's, so question 1, not a back-out.
- 331: 25N `no add at a transition` 9 (13), clean 20 (15), median kill
  7:58 (8:54), 4 wipes past 9:30 (target 2): holds.
- Missed: 25H `gas cloud kited` 27 (target 20), Expunged Gas 375 (300).

**Picked:** the user's 341-345, nothing else.

1. **341.** `PushLeadMs` (`PutricideTargets.cpp:91`) read the 80% lead
   off the last add's kill rate: in the recording ~130k a second against
   ~200k on him, a 14 s lead, so a due experiment held every gap, every
   hold reached its cap and the driver idled (1:13-1:15, 1:36-1:52,
   2:16-2:29). Fix: `UpdateGateState` (`:213`) writes `5`, open, on
   heroic P1 above 83% with no ooze or cloud, which `IsPpGateHolding`
   excludes, so the brake lets go and the slash takes him;
   `TrackBossLoss` (`PutricideTick.cpp:98`) keeps his health lost over
   the last 20 s the raid was on him (no add, no hold, not passive), and
   the P1 lead reads that, 5 s of it at least, else 10 s.
2. **342.** The flank turn (`FlankOf`, old `PutricideStands.cpp:213`)
   only took puddles within 10 yd of the spot: on `6bfeb8f2b` he stood
   within 6 yd of the meal's edge at 0-13% of 25H eats, a median 13-20
   yd off. Fix: `MealHold` (`:347`) takes the driver's meal (`pp.meal`),
   picks a point 3 yd off its edge (`PickMealPoint`, `:278`: a tangent
   from afar, nearer the holder; else 32 bearings out from him), kept
   while the gap stays 1-6 yd and 3 yd off other puddles. The holder
   drags him there, then stands square to the radius, the side nearer it
   first. `UpdateMeleeStand` (`:389`) puts melee damage dealers on him at
   his far side, turned up to 90 degrees to clear puddles by growth plus
   a yard. No meal: the holder stays unless a puddle reaches it.
3. **343.** The kite action called `UseNitroBoosts` on every accepted
   walk (old `PutricideActions.cpp:279`), and class Sprint and Dash ran
   free: 25H uses a median 24-31 yd off the cloud. Fix:
   `GetPpKiteBoost` (`PutricideKite.cpp:310`), node `icc putricide kite
   boost` above the kite: Nitro Boosts, else a rogue's Sprint, else a
   cat's Dash, once the cloud's body is within 8 yd; class `sprint` and
   `dash` blocked while live.
4. **344.** `UpdateRejuver` (`PutricideHeals.cpp:98`, `pp.rejuv`): the
   lowest-guid restoration druid bot not riding, driving, kiting or an
   ooze victim, P1-P2; `GetPpRejuvTarget` (`:109`) casts on the charmed
   abomination under 92 energy within 40 yd and in sight, with no own
   Rejuvenation on it.
5. **345.** No circle was ever placed. Fix: a between-pulls node in his
   lab walks each warlock bot to (4356.64, 3232.90) and summons it there
   (`GetPpCirclePrepull`, `PutricideStands.cpp:919`); live, a warlock
   parked on its slot re-summons with none up, or in P3 on the table spot
   with its circle over 12 yd off (`IsPpCircleDue`, `:939`); `pp.circle`
   per warlock.

**Reader:** `pp.gate` `5`, five `--guide` lines (341-345, the Nitro line
replaced by 343's), tests for each. On `6bfeb8f2b` 25H: 341 fails 24 of
24 (dealers on him 0-2% of the open time), 342 30 of 30 (melee inside
the meal 0-2%), 343 30 of 30 (plus class Sprint and Dash off kites), 344
30 of 30 (no cast), 345 n/a (no key); the recording: 341 6% of 2.5 s,
342 1% of 58 eats (median 16 yd off), 343 1 of 18 uses close, 8 off a
kite.

**Retunes** (lane numbers, back-outs):
- 343's 8 yd read off the cloud's body (14.6 yd between centres; the
  catch at 9.4): raise to 12 if 25H `gas cloud kited` fails over 27
  pulls (27) or 25N over 7 (7).
- 342's point 3 yd off the edge, kept within 1-6: move to 5 if 25H Slime
  Puddle deaths pass 60 (34) or 25N Mutated Slime 80 (55).
- 341's 20 s loss window: shorten to 10 s if the 341 line passes but 25H
  `no add at a transition` fails over 15 (24).

**Next window should show:**
- 341 passing in most 25H pulls it applies to; 25H `no add at a
  transition` under 15 (24), Expunged Gas under 300 (375).
- 342 passing in most pulls; 236 by his table at most 4 (4).
- 343 passing every pull, no class Sprint or Dash off a kite.
- 344 passing in every pull with a restoration druid bot.
- 345 passing every pull with a warlock bot; Blink at most 4 (8).

**Navprobe before merge:** (4356.64, 3232.90, 389.40), the pre-pull
Demonic Circle point, 9.9 yd south of spot 22. Meal points and melee
stands are derived at run time.

**Shared code:** none. **Questions:** State 1-3.

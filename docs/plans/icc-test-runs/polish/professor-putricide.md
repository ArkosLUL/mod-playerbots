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
  the adhesive lands; then it stands 1 s and channels the next adhesive 3 s,
  picking at the end, so a pick within 5 yd erupts within 1 s. The
  eruption (25N 165.75k, 25H 243.75k) is split over every unit within 10
  yd of the ooze, pets included, with a knockback. Blink and Demonic
  Circle move a rooted victim, root kept. Hand of Protection blocks Feign
  Death. Divine Sacrifice (64205, 2 min cooldown) covers one eruption a
  paladin.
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
  meets 80% with a median 71 energy (59-99, `c65fdb234`), one spit, so the
  re-pick (unslowed 27 of 30, a median 24 energy) and early P2 clouds chase
  unslowed until the puddles resume 49 s after 80%. 25H unslowed chases
  are caught 50 of 125, slowed 7 of 125 (`c65fdb234`).
- Puddles: 7 stacks at spawn, +1 every 1.5 s to 50, none while Tear Gas
  holds them, radius 2.5 x (1 + 0.2 x stacks): 6 yd, 17.5 at 30, 27.5 at
  50; they box a kiter at the 36 yd rim. P3's reach 28 yd. Slime Puddle
  (25N's hit is named Mutated Slime) costs 5.4-7.2k a second. P3 opens at
  his table; a puddle fouls spot 34 (radius + 11 yd) 6-61 s after his
  first swing, or by 35% (25N, 3 of 26).
- Eat budget: a puddle grows 0.67 stacks a second, an eat takes 3; the
  driver eats about 25 a minute, so a pair eaten as it lands takes 6-8 of
  a 35 s cycle's 14 eats. Energy leaves only by a 45 spit; from 96 it eats
  nothing (217).
- A bot preparing a cast runs no triggers until the cast ends; a channel
  blocks its walks. Ritual of Souls clickers (shared Base) channel into
  the pull.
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
  (`pp.brake`), one stands still. A player can't dodge, parry or block a
  swing from behind; P3 swings land 25-28k. The holder's stand lies past
  the spot, so it walks him to a new one with its back turned: 25N 36% of
  the time held, 0.74 swings a second against 0.51 (`--drag`,
  `c65fdb234`).
- Healers: never under 20% mana alive, casting 93-100% of their time; moving
  about half the time under 80% raid health. A priest in Spirit of
  Redemption counts alive for 15 s.
- Mutated Plague: lasts 180 s, so P3 holds of 3+ applications pile stacks;
  removal heals him per stack whether by expiry or death. A sharer's
  health model reads 0% with no hand or Pain Suppression ready.

### Status on the newest build (`c65fdb234`, round 27's code)

Clean kills of 10, closest health.

| Design | 25N | 25H |
|---|---|---|
| A | 5/10, closest wipe 3.4% | 0/10, closest 30% |
| B | 1/10, closest wipe 0.6% | 0/10, closest 68% |
| C | 7/10, closest wipe 1.2% | 0/10, closest 27% |

25N median 8:46; of 17 wipes none in P1, 3 in P2 (2:49-5:39), 14 in P3
(6 under 6%, 3 B pulls past the berserk). 25H median 3:52, 4 pulls past
37%. Deaths, 25N: his melee 215, Mutated Plague 147, Mutated Slime 56,
Expunged Gas 54 (6 pulls), Malleable Goo 27. 25H: Expunged Gas 488 (28
pulls), Eruption 109, Transformation 96, his melee 88, Bloat 70.

### Open failures, ranked

Pulls missed by `--guide` on `c65fdb234` (60 pulls; 25N, 25H):

1. **Gas cloud kited** 36 (7, 29), **kiters healed** 18 (2, 16): the 25H
   transition re-pick unslowed (question 1); slowed catches 10 (3, 7), 5
   killing 15-23, each kiter boxed 1-4 legs, not root-caused.
2. **Plague holders healed** 17 (15, 2), his melee 215 (21 pulls) and
   Mutated Plague 147 (12): the P3 holder drags him to each new spot with
   its back turned (round 28; question 2).
3. **No add at a transition** 12 (11, 1): no window before the 45 s cap.
4. Divine Sacrifice 8 (5, 3), off-tank in taunt range 7 (25N, B 6),
   healers off the ooze stack 7 (25H, 6 in the wipe after 2:50), 240
   Blink 6 (2, 4).
5. 252 3 (1, 2), 242 slash 2, 237 stacked 2, out of puddles 1 (25H).

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-19 | Bookings, cloud spits, stackers stay, the video guide (62), covers, heals, kite walks, slot healers (215), no eat past 100 (217) | hold (history) |
| 20-21 | The animated guide (235-242); slot healers dodge eruptions; Blink ±90 degrees; 252; the slash on anything in reach | hold: 252 60 to 2, slash 23 to 1 |
| 22-24 | A P3 tank off him walks back into taunt range, wading puddles; 271, 281, pets off him in the gate; 280 backed out | hold: taunt range 23 to 4 pulls |
| 25 | The driver eats from the meal spot least inside other puddles; a slowed kite ranks ends with an onward slowed leg first | meal spot holds (out of puddles 3); onward leg backed out in 27 |
| 26 | Slot healers keep 12 yd off an ooze picking its victim; 294 | holds: healers off the stack 16 to 1 |
| 27 | The driver cuts a cast blocking its drink walk; no heroic P1 ooze spit (296); the onward-leg rank backed out | holds: rides 3 to 0, 296 7 to 0, slowed kiter deaths 7 to 3 |
| 28 | A new spot counts each puddle nobody eats at its size 15 s on, save at 34 | pending |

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
- Saving energy from 82% for the transition cloud (280, backed out by its
  own condition): the P1 cloud caught 41 of 67 chases from 82% to 80%
  (round 24); the driver spends as under 242 again.
- Wider P3 reach rings (24): none had a point the 13 yd ring lacked.
- A slowed kite ranking ends with an onward slowed leg first (25-26):
  kiters dying with 10 or fewer dead 2 to 7 (round 27).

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
  eating, no heroic ooze spit from 82%/37% (242) nor in P1 (296), normal
  lust after Tear Gas (242). Lanes may tune (243): decision 199, the pass
  second (6-10), the 1.5 s. The 1.5 s window and the pre-stack 12 yd south
  of his table stay as built (282, 283).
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

1. **25H: both transition spits for its cloud?** (round 27) On `c65fdb234`
   the driver met 80% with a median 71 energy and the re-pick ran
   unslowed in 27 of 30, the driver down to a median 24. On `6fc91c3e1`
   the transition's unslowed chases killed 0-23 a pull (median about 5),
   its slowed ones none. A pull meeting 80% with 87 or more slowed 2
   chases only where it spat no ooze: icch4, icch9 and icch16 (95-100
   energy) spat the transition's ooze as the 90 rule allows and lost the
   re-pick's spit (16, 17, 11 dead). Transition eruption deaths were 0-6
   with or without the ooze slowed. Options: (a) keep; (b) on heroic no
   ooze spit in the 80% transition until he resumes; (c) (b), and the 82%
   hold lasting until the driver has 90 energy, within its 45 s cap (about
   5 eats from 71, one pair). Recommend (c): the hold costs about 1.25%
   per 45 s and 25H wipes come far before the berserk (median 3:52).

2. **P3: a fouled spot moves to the clear one nearest it, not nearest
   his table?** (round 28) Each move drags him with the holder's back
   turned. A replay of the 25N P3 picks on `c65fdb234`'s puddles and
   bombs, both counting puddles 15 s on: nearest the table 172 moves, 72
   yd of drag a minute; nearest the fouled spot, with no move back toward
   the table, 149 moves, 55 yd a minute. It
   drifts further from decision 239's table once 34 fouls. Options: (a)
   keep; (b) nearest the fouled spot. Recommend (b): 34 is lost by then
   anyway, and it cuts the drag by another quarter.

## Round 28 (build `c65fdb234`, round 27's code)

**Read:** window reports `w177-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide`, `--chases` and
`--transition` over all 60; scratch: P3 swings on the bot tanks by their
facing and walks, the spot's moves and their causes, a replay of the P3
spot pick over each 25N trace's puddles and bombs, slowed-chase outcomes.

**Deaths** (25N, 25H): his melee 215 (21 pulls), 88; Mutated Plague 147
(12), 2; Mutated Slime/Slime Puddle 56 (11), 12; Expunged Gas 54 (6), 488
(28); Malleable Goo 27, 2; Eruption 15, 109 (26); Transformation 14, 96;
Bloat 10, 70; Unbound Plague 0, 20. 25N killed 13, all clean; wipes 3 in
P2, 14 in P3, 3 of them B past the berserk. 25H closest 27% (icch12, C).

**Verdict on round 27:**

- **Drink walk through a held cast:** holds. Rides failing 3 to 0, every
  first ride by 0:17.2, no 25N P1 wipe (2).
- **No heroic P1 ooze spit (296):** holds. 242/296 failing 7 to 0; the
  25H driver met 80% with a median 71 energy (target 70+), no 25H
  eruption death before 80%.
- **Onward-leg rank backed out:** slowed kiter deaths with 10 or fewer
  dead 7 to 3 (target under 4); slowed catches 7 to 10 (3, 7; under 7) and
  25H boxed slowed chases 29 to 34 (24) missed, but boxed ran 14-34 with
  and without the rank, so it doesn't track it.
- Kept targets met: 25N clean 13 (11+), 239 0, out of puddles 1, 252 3.
  Missed: healers off the stack 7 (3; icch11 at 0:50 the only one before
  the 25H wipe cascade), and every 25N P3 figure: his melee 215 (200),
  Mutated Plague 147 (115), plague holders 15 (11), off-tank in taunt
  range 7 (5), berserk wipes 3 (1); no add 11 (6); 25H Expunged Gas 488
  (380).

**1. The P3 holder drags him with its back turned** (plague holders 15
25N pulls, his melee 215, Mutated Plague 147). A player can't dodge,
parry or block a swing from behind, and the holder's stand lies past the
spot, so on each spot move it walks there facing away. `--drag` over the
27 25N pulls with a P3 swing: the spot moved 4.7 times a minute (median
4.9); the holder walked with him behind 36% of the time held (24-47%),
taking 0.74 swings a second at 19.1k against 0.51 at 13.3k facing him or
still (25H, 3 pulls: 26%). Of 268 P3 moves a puddle growing over the spot
made 103, a new puddle 62, bombs 41, a puddle at full size 12, the move
back and the rest 50; a spot lived a median 9.4 s, 96 of 250 under 6 s.
iccn26 went 34, 12, 20, 3, 25, 1, 14 in 45 s, its tank dying at 7:42
walking to a stand under 28k and 32k swings. The pick read puddles at
their current size with a yard to spare while each grows 0.33 yd a
second. Bug. Fix: `TableSpot` (a new spot and the move back) counts each
puddle nobody eats at its size 15 s on, at most 27.5 yd; the held spot's
own check and spot 34 read current sizes. Every difficulty and size;
puddles a driver eats are read as before. Review: read 15 s on, 34 went
unpicked at P3's start in iccn1 (either pick margin), iccn16 and iccn17
(the 3 yd move back only), his first swing 20 yd off on 22, failing 239.
Replaying the 25N P3 pick: 0 s ahead 252 moves (3.8 a minute), 93 yd of
drag a minute; 10 s 190, 76; 15 s 172 (2.6 a minute), 72; 20 s 169, 72;
30 s 140, 67: 15 s takes nearly all of 20 s's gain.

**Not picked:** the 25H transition re-pick (question 1). Slowed catches
killing 15-23 (icch3, icch5, icch15, icch20, iccn14), each kiter boxed
1-4 legs: not root-caused. iccn4's 77% wipe: after Tear Gas a bloat
landed 17.4 yd from a cat at the north rim, the driver at 34 energy,
caught in 2.4 s at 9 stacks, 23 dead: an unslowed chase. No add at a
transition 12 (the cap); Divine Sacrifice 8, off-tank in taunt range 7,
Blink 6, not root-caused.

**Reader:** `--drag` (P3 spot moves a minute; the bot tank he hits
walking with him behind against facing him or still: seconds, share,
swings, rate, damage a second), with tests. Not in the summary: it reads
a cause, not the deaths.

**Next window should show:** 25N P3 spot moves under 3.5 a minute (4.7),
the holder walking with him behind under 30% of the time held (36%);
plague holders at most 11 (15), his melee under 200 (215), Mutated Plague
under 115 (147); 25N clean 13+; 239 failing 0 (0). Back-out: P3 spot
moves not under 4.0 a minute, or Mutated Slime deaths over 80 (56).

**Shared code:** none touched. **Questions:** State 1 and 2.

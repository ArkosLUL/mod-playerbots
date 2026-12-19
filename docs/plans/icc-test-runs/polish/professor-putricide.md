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
  s; its re-pick comes about 24 s after its first bloat, then every 6-12 s
  as its kiters die. With one spit in hand at 80% the re-pick and early P2
  clouds chase unslowed until the puddles resume 49 s after 80%. On
  `6a0189be0` the driver met 80% with a median 71 energy (55-99), 6 pulls
  spat an ooze in the transition, and only 10 of 30 reached 90 energy
  before 80%: the push from 82% takes a median 33 s and P1 cloud spits
  spend it.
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
  blocks its walks. Ritual of Souls clickers stop their channel entering
  combat (305): none ran past the pull's first second on `6a0189be0`.
- Gate (37% at every difficulty, 82% heroic): an add spawns about 7.6 s
  after the cast and lives a median 24-28 s, dying 0-10 s before the next
  cast; the push takes about 10-13.5 s at the add kill rate. A 45 s hold
  costs a median 1.25% on 25H (`ba5375e96`); on `6a0189be0` holds leaked
  1.5-1.7%, mostly the holder's damage, so he crossed 80% inside a hold
  in 4 25H pulls.
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); 16 yd/s; an eat gives 4 energy and costs it about
  4.85k (25N) or 6.2k (25H) of Slime Puddle; nothing heals it, and a new
  one starts at 0 energy. Slashes land within 5.2 yd of an add, 9.0 of
  him (p90).
- Tanks: a soulstoned bot tank stands up 0.2-0.6 s after dying; braked
  (`pp.brake`), one stands still. A player can't dodge, parry or block a
  swing from behind; P3 swings land 25-28k. The holder's stand lies past
  the spot, so walking forward it drags him with its back turned (25N 33%
  of the time held on `6a0189be0`; 0.74 swings a second against 0.51 on
  `c65fdb234`). The core's `MovePointBackwards` (`MoveTo`'s `backwards`)
  walks a unit backwards, facing away from its heading, at run-back speed:
  4.5 yd/s against 7.
- Healers: never short of mana, moving about half the time under 80% raid
  health. A priest in Spirit of
  Redemption counts alive for 15 s.
- Mutated Plague: lasts 180 s, so P3 holds of 3+ applications pile stacks;
  removal heals him per stack whether by expiry or death. A sharer's
  health model reads 0% with no hand or Pain Suppression ready.

### Status on the newest build (`6a0189be0`, round 28's code)

Clean kills of 10, closest health.

| Design | 25N | 25H |
|---|---|---|
| A | 2/10, closest wipe 1.5% | 0/10, closest 30% |
| B | 3/10, closest wipe 0.7% | 0/10, closest 26% |
| C | 3/10, closest wipe 2% | 0/10, closest 33% |

25N median 8:26; of 22 wipes none in P1, 8 in P2 (35-57%), 14 in P3 (11
under 8%, 2 past the berserk). 25H median 3:36, 6 pulls under 37%.
Deaths, 25N: his melee 173 (24 pulls), Mutated Plague 173 (11), Mutated
Slime 85 (17), Expunged Gas 79 (5), Eruption 68. 25H: Expunged Gas 415 (27
pulls), Eruption 165, his melee 119, Transformation 103, Bloat 59.

### Open failures, ranked

Pulls missed by `--guide` on `6a0189be0` (60 pulls; 25N, 25H):

1. **Gas cloud kited** 32 (5, 27), **kiters healed** 17 (6, 11): the 25H
   transition re-pick unslowed (303 built, round 29); slowed catches
   killing 15-23, not root-caused.
2. **No add at a transition** 22 (10, 12): adds die 0-10 s before the next
   cast, past the 45 s cap the push meets the transition with the add up,
   and on 25H the hold leaks him into 80% (question 1).
3. **Plague holders healed** 13 (11, 2), his melee 173 (24 pulls), Mutated
   Plague 173 (11), Mutated Slime 85 (17): the back-turned drag and long
   moves off 34 (306 built, round 29).
4. Blink 9 (3, 6), off-tank in taunt range 6 (5, 1), 237 stacked 5 and
   kited through 4 (25H), healers off the ooze stack 4 (25H).
5. Feign Death 3 (1, 2), 242 slash 3 (1, 2), 239 3 (25N), 252 2 (25N), out
   of puddles 1 (25H).
6. 25N P2 wipes 8 (3), opened by Expunged Gas 3, Malleable Goo 3, bomb gas
   1, an eruption 1: not root-caused.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-26 | Bookings, cloud spits, stackers stay, the video and animated guides (62, 235-242), covers, heals, kite walks, slot healers (215, dodging, 12 yd off a picking ooze), no eat past 100 (217), 252, the slash, a P3 tank back into taunt range, 271, 281, the meal spot; 280 and the onward leg backed out | hold (history) |
| 27 | The driver cuts a cast blocking its drink walk; no heroic P1 ooze spit (296) | holds: rides 3 to 0, 296 7 to 0 |
| 28 | A new spot counts each puddle nobody eats at its size 15 s on, save at 34 | backed out in 29 by its own condition: Mutated Slime 56 to 85 |
| 29 | 303: the heroic 82% hold waits for the driver's 90 energy (gate `4`), no ooze spit in the 80% transition; 306: once a puddle fouls 34, a fouled spot moves to the clear one nearest it, never back; in P3 the holder backs him to its stand facing him | pending |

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
  eating, no heroic ooze spit from 82%/37% (242), in P1 (296) nor in the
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
- The hold before each transition and its check: 82% on heroic only, 37%
  at every difficulty, adds holding it 45 s at most (182, 281); on heroic
  the 82% hold lasts until the driver has 90 energy, within that cap
  (303).
- A bot channelling Ritual of Souls stops when it enters combat (305,
  shared code).
- No done call.

### Open questions

1. **25H: keep the 82% hold from leaking him into 80%?** (round 29) On
   `6a0189be0` 12 25H pulls failed `no add at a transition`: in 4 he
   crossed 80% inside a hold for an experiment due (icch14: push at 1:41.0,
   back to hold at 1:41.6, the experiment at 1:48.2, 80% at 1:51.2), the
   hold leaking 1.5-1.7%, mostly the holder's damage; 4 more came past the
   45 s cap; the energy hold (303) holds longer still. Options: (a) keep;
   (b) the heroic gate at 84%, not 82%, so a leaking hold ends above 82%;
   (c) the holder stops attacking him while the gate holds. Recommend (b):
   one number, and the push, roughly 30 s longer, fits 25H pulls that end
   far before the berserk (median 3:36).

## Round 29 (build `6a0189be0`, round 28's code)

**Read:** window reports `w179-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide`, `--drag`, `--transition`,
`--abom`, `--chases` and `--plague` over all 60; scratch: Ritual of Souls
channels at the pull, Mutated Slime deaths against the P3 spot moves, P3
move lengths, the 82% gate's hold against the driver's energy.

**Deaths** (25N, 25H): his melee 173 (24 pulls), 119 (29); Mutated Plague
173 (11), 0; Mutated Slime/Slime Puddle 85 (17), 10; Expunged Gas 79 (5),
415 (27); Eruption 68 (12), 165 (26); Choking Gas Explosion 35, 24;
Transformation 31, 103; Malleable Goo 25, 4; Bloat 16, 59; Unbound Plague
0, 16. 25N killed 8 (13), all clean; wipes 8 in P2 (3), 14 in P3, 2 past
the berserk. 25H closest 26% (icch2, B).

**Verdict on round 28 (puddles read 15 s on):** backed out by its own
condition, Mutated Slime deaths 56 to 85 (over 80). Spot moves fell 4.7 to
3.4 a minute (under 4.0) and 114 to 95 yd a minute, but the median move
grew 20 to 24 yd: moves off 34 ran 48-81 yd (iccn1 34 to 16, 66 yd, then
16 to 27, 8 deaths at 7:12-7:15; iccn23 34 to 29, 81 yd), and Mutated
Slime deaths with a tank up rose 15 to 39, 3-10 s after such moves. The
holder walked with him behind 36% to 33% (under 30% missed); his melee 215
to 173 (met), plague holders 15 to 11 (met), Mutated Plague 147 to 173
(missed), 239 0 to 3 (iccn3, iccn25, iccn29). 25N P2 wipes 3 to 8, not
root-caused; P2 puddles are eaten and were read as before.

**Decision 305:** 111 bots channelled Ritual of Souls before the pull, none
past the pull's first second in 60 pulls; every first ride by 0:17.25.

**1. Decision 303** (25H gas cloud kited 27, kiters healed 11, Expunged
Gas 415). The driver met 80% with a median 71 energy (55-99), 6 of 30
spat an ooze in the transition, and the re-pick ran unslowed (typically 2
unslowed chases with many dead against 1 slowed). From 82% the gate held a
median 28 s and the crossing to 80% took a median 33 s; energy at 82% a
median 80, 10 of 30 reaching 90 before 80%, P1 cloud spits spending it.
Built: the tick reads the ridden abomination's energy; on heroic P1 with a
driver the gate holds as `4` while it has under 90, after the add and
experiment holds and inside the 45 s cap; the driver spits no ooze in the
heroic transition until he resumes. Heroic only, 10 and 25. Reader: 303
fails on a transition ooze spit, gate `4` counts as held.

**2. Decision 306** (25N his melee 173, Mutated Slime 85, plague holders
11). Round 28's look-ahead is backed out. Once a puddle fouls 34 (latched
for the pull), a fouled spot moves to the clear one nearest it (within 0.5
yd, the wider), else the widest, and the move back toward the table
stops; before that, as on `c65fdb234`. The holder: the core's
`MovePointBackwards` runs an inverted-orientation spline, so the unit
moves backwards (MOVEMENTFLAG_BACKWARD) at run-back speed, 4.5 yd/s base
against 7; `MoveTo`'s `backwards` already wraps it (Anub'arak). The stand
walk backs when the bot is a holding tank he is hitting and its stand lies
over 90 degrees off its bearing to him, in P3 at every size. Cost: each
drag takes about 1.5 times as long.

**Review:** the backward walk is P3 only, as decision 306 is: P1-P2 drags
were never measured, and a slower drag off a bomb or puddle there is a new
risk. The transition ooze hold covers the 80% transition only (303), not
the 35% one, where the abomination's energy goes with it on resume. The
energy hold reads the ridden abomination whoever drives it, a human too.
A tie in the nearest-the-fouled pick is within 0.5 yd of the nearest
clear spot, whatever the scan order.

**Not picked:** the 25H gate leak (question 1). 25N P1-P2 catches after a
slow ran out (iccn22 at 1:37, its spit 17 s before the bloat), Blink 9,
P2 wipes 8: not root-caused.

**Reader:** `--drag` adds yards spot to spot a minute and the longest
move; 303 reads the 80% transition; gate `4` counts as held; tests.

**Next window should show:** 25H `303 no heroic ooze spit` failing 0 (6
with a transition spit), the driver meeting 80% with a median 90+ energy
(71), the re-pick slowed in most pulls, gas cloud kited at most 20 (27),
Expunged Gas under 415. 25N: the holder walking with him behind under 10%
of the time held (33%), spot moves under 3.5 a minute (3.4) with a median
under 22 yd (24), Mutated Slime under 60 (85) and under 20 with a tank up
(39), his melee under 173, plague holders at most 9 (11), clean 10+ (8).
Back out the energy hold if 25H `no add at a transition` fails over 15
(12) or under 27 pulls reach 80% (30); the transition spit hold if 25H
Eruption deaths pass 200 (165); the nearest-the-fouled pick if P3 spot
moves pass 4.7 a minute or Mutated Slime 85; the backward walk if his
melee passes 200.

**Shared code:** none touched (`MoveTo`'s `backwards` already existed).
**Questions:** State 1.

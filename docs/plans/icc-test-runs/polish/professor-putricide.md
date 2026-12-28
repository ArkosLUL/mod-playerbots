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

- P1 (100-80%): an Unstable Experiment every 35-40 s from 30-35 s, a Volatile
  Ooze and a Gas Cloud in turn; a puddle pair every 35 s from 10 s; the
  off-tank drives the abomination. P2 (80-35%) adds goo and gas bombs. The
  normal transition stuns raid and adds with Tear Gas; on heroic he walks to
  his table, stands passive while both oozes pick any player, and resumes
  40-52 s after crossing, turning aggressive 0.5-6 s before his first swing.
  He turns passive one hit after crossing 80% or 35%. P3: Mutated Plague
  every 10 s on his victim, at any range, tanks swapped by taunt (30 yd); his
  resuming despawns the abomination, so on heroic it can eat and spit all
  through the 35% transition; live adds stay. Berserk at 10 min.
- Pull: DC drops the raid at (4356.6, 3185), waits 30 s (up to 60 for
  blessings), then engages at once, 77 yd from his table. He runs 12 yd/s,
  about 4 s from the table to W's melee range; aggro range 23 yd.
- First 10 s: nothing hits the raid as a whole. No cleave; Slime Puddle at
  10 s, plague at 20, experiment at 30-35, goo and bombs in P2, the
  abomination's raid hit from about 0:17. Only his melee, on the tank.
- Slimes: a 12 yd/s missile from him to where each of 2 random players stood
  at the cast, any range; the first pair lands 10.3-11.5 s in. 7 stacks
  (6 yd) at spawn, +1 every 1.5 s to 50, radius 2.5 x (1 + 0.2 x stacks);
  a tick each second (25N 5.4-5.6k, 25H 6.8-7.2k). Eat Ooze reaches a slime
  only within 15 yd of its middle.
- Ooze: 9 yd/s, appearing at (4380.4, 3206.6), 10 yd in from its vessel
  (4388, 3213), standing 4 s; erupts within 5 yd of its rooted victim a median
  2.0 s after the adhesive lands, then channels the next adhesive 3 s. The
  eruption (25N 165.75k, 25H 243.75k) is split over every unit within 10 yd,
  pets included, and knocks back.
- Bombs and goo: a Choking Gas Bomb within 6 yd of him, gas 3 yd, one blast
  at about 10 s, 10 yd round, 25N ~20k; Malleable Goo 5 yd at 6 yd/s, 25N
  ~19.5k. Dodges skip ooze stackers: the stack point keeps them out (318).
- Cloud: appears at (4335.0, 3206.8), 8.05 yd/s against the kiter's 7,
  reaching it at 9.4 yd between centres; unslowed catches come in 5-10 s on
  any route. Nitro Boosts or Regurgitated Ooze (20 s, -50%) save a chase.
  Caught at s stacks, Expunged Gas hits the raid for the per-stack amount
  (25N 1.5k) times s(s+1)/2. A cloud re-picks 1 s after a catch, a bloat run
  out or a kiter's death.
- P3 floor: on 25N a pair of slimes every 35 s, 27.5 yd at most, leaves 36%
  dry 90 s into P3, 18% at 120 s, cut into parts from about 60 s in.
- Energy: an eat gives 4 for about 4.85k (25N) or 6.2k (25H) of puddle
  damage, 1.1 s a bite, a spit costs 45. A pair takes 6-8 of a cycle's 14
  eats. With no slime down nothing refills it.
- Gate (37%, heroic 84%): an add lives a median 24-28 s, a P1 cloud 13-17 s,
  dying 7-20 s before the next cast. A hold on 25H leaks 0.65% in 3 s,
  1.0-1.3% in 10, 1.5-1.7% in 20 (max 2.2), 0.3% of it the abomination's
  swings; a push from 1% above takes 4.4-5.8 s (0.2-0.26% a second), 13-19 s
  after a cloud killed far away.
- Wipes at 25H start in a transition or within 15 s after (30 of 34 on
  `18506d3c4` and `24171ceaa`, the video study's facts/ours.md).
- Add health: ours 1.14-1.34x the videos', him 1.24-1.30x (boss doc).
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); a new one starts at 0 energy.
- Tanks: no dodge, parry or block from behind; P3 swings land 25-28k. The P3
  holder backs him at 4.5 yd/s to a new stand (306).
- Healers: never short of mana. Mutated Plague: 180 s, removal heals him
  per stack.

### Status on the newest build

25H on `f7be4cbe4` (window 231, round 41's code): 28 clean kills of 30, A 10, B 9, C 9 of 10, median 6:57, 6:57, 6:16.
Every design is at its goal, so kill time is what is left. 25N in our gear: 4 of 5 on `24171ceaa`. 10-man unchecked.

### Open failures, ranked

25H on `f7be4cbe4`, 30 pulls; seconds are the damage lost as kill time.

1. **Walking**, 14-15% of the raid's damage, up to 54-63 s of a kill. Melee on him, in his reach but on the way to a
   stand, 5.8 s: round 42. Melee dodges 5.9 s, not studied. Ways to him from out of reach 10.4 s, to oozes 3.3, thrown
   2.3: forced. 361 fails 23.
2. **Holds before 80 and 35%**: melee without a target 4.9 s, ruled (316, 331, 341); 341 fails 13 of 26.
3. **Expunged Gas**: 5 of the first 6 deaths in B's one failed pull; 378 kited 2, kiters' way 3, 414 5.
4. **422.3** eruptions on 9 or fewer 14 (C 31% in P1 and P2), 422.6 he moves 18, 376 9.
5. **Lines failing in nearly every pull, bots or reader's rule not settled:** 374 raid on the wall 29, ooze stack on the
   table side 28, 364 first damage 27, 345 circle 24.
6. 240 Blink 8, 422.5 7, 344 and 362 4 each, the rest 0-2. 25N: a tank lost to his swings in 8 of 35 P3s before round 40.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-28 | Bookings, cloud spits, stackers stay, the video and animated guides (62, 235-242), covers, heals, kite walks, slot healers, 217, 252, the slash, a P3 tank back into taunt range, 271, 281, the meal spot, the driver's drink, 296; 280, the onward leg and round 28's look-ahead backed out | hold (history); 235-238's spots, pre-stack and pack replaced (37) |
| 29-33 | 303, 306, 316, the ooze stack point clear of gas, blasts and goo; 317 (replaced by 331), 318, 320; the stack's step-out and walk-in | hold (history); 320 amended by 375 |
| 34 | 325, 330: replaced by 375, 365; 331: the gate from 37% | 331 holds |
| 35 | 341-345 | 343, 345 hold; 342's meal drag replaced by 376; 344, 341 open |
| 36 | 360, 361, 362 (c), 364, 365; the pet hold | hold but 361 |
| 37 | 374-380; the pre-pull circle | 374, 375, 377, 380, 342, 362, the circle hold; 376, 377 and 361 rebuilt (39) |
| 38 | 414 (l), the kite planner, slimes closing round a bot, the walk stall, Killing Spree, the gate's last percent | hold but the gate's 1%, replaced (Round 39) |
| 39 | 422: all seven changes of the video study | hold |
| 40 | 421: heals timed before his P3 swings | holds |
| 41 | ranged keep a place up to 36 yd from him, hunters 41 | holds, short of its aim |
| 42 | damage dealers hit on a stand walk; melee stop 2, 4 or 6 yd behind him too | pending, Round 42 |

### Rejected

- Waiting a booking out; spitting on any cloud once up; snares on the adds
  (set -362); Hand of Freedom on the kiter; stacking during the adhesive's
  cast (no victim until it ends).
- A smarter route against an unslowed cloud: caught as fast (rounds 4, 13,
  19); Nitro Boosts within 15 yd plus on stack walks (10).
- Releasing a far staying healer (8); Fury warriors and ferals as sharers:
  no taunt. Dotting the green ooze before the Variables; spitting past 45
  yd (13); a healer on the abomination (181). The boss as a kite hazard
  (10): kiters turned into the cloud.
- Healing every bloated kiter first (16): an unslowed one only lives to
  the catch. Vanish, Divine Shield or Ice Block on the ooze, color-only
  picks, the sunder split (animated).
- Gas Variable bots in reach of the 25H transition cloud (22, and 330's
  disc): it still outlives its re-pick.
- No spit from 82% to save energy for the transition cloud (280).
- Wider P3 reach rings (24); a slowed kite ranking an onward slowed leg
  first (25-26); a new spot reading uneaten puddles 15 s on (28).
- Melee hitting a cloud only when near or slowed (363, the user's no).
- A wider route search in the replay (38): no gain. Opening margin 7 yd (38).
- Him tanked on the disc (362 (b)); waiting for every blessing before the
  opening (36).
- Pushing whatever is due within 1% of a crossing (38).
- Heals ahead at a 30% floor (saved fewer at 226), at 50% (overheal alone),
  from one or three healers (no gain) (40).
- From the study: crossing during a cast, slowing the ooze too, walking him
  to each add, his table all fight, clockwise in P3, a home in P1-P2.
- In replays: home kept to 20 yd, 8 sharers, places at 38 yd, healers to 37.5 (41); melee aiming at where he is being
  dragged (longer out of reach, worse in 25 of 30 pulls), near points at 4 and 6 or 3, 5 and 7 yd (less saved) (42).

### The user's answers in force

- ICC zone buff off (decision 1), 30% on 25H (205); 25n and 25h first,
  then the 10n and 10h checks; two tanks and five healers at 25, two and
  two at 10 (7, 61). The loop runs without asking (12).
- 422: "I still want to cut the unnecessary walks, I think currently bots
  move too much"; all seven changes in one round. They amend 38, 306, 341,
  342, 360, 361, 365, 375, 376 and 377 below.
- 421: predictive healing in P3, "so that even lower gear raids can beat
  these bosses"; judged at item level 226 and 245 too.
- Pull (374): the raid waits stacked tight on W by the green tank, he is
  brought there, all stay until the first pair lands; no Disengage or Blink
  off W.
- One wall slime of the first pair kept all of P1-P2 at about 5 yd, eaten
  whole in the 35% transition; other pairs whole as they land, first (375).
- P1-P2 he is held near where the green ooze appears, not strictly (376);
  melee behind him out of the slime (342).
- Heroic transitions: ranged and healers fight from (4364.6, 3225.6) (422);
  no waiting spot, at 80% (365) or 35% (377); melee on a new cloud 1.5 s
  (237).
- The kiter plans its whole route and keeps it (378), 15 yd off the group on
  the green ooze and never turning back at its cloud (414 (l)); boosts only
  with the cloud close, 12 yd now, lane may tune (343).
- Bots walk round a slime in one go (379).
- P3 by his table (239), no stack: places as in P1-P2 (380), the plague
  passed from the 8th second (6-10, lane may tune) in every phase; Pain
  Suppression on sharers (239, 294).
- Casters and healers keep a place while their target stays in reach and it
  stays clear; ranged walk into reach of a live ooze (361, 362 (c)).
- Stackers stay on the ooze's target until it dies (38), stepping off blasts
  and goo (318); two healers stay off the stack, at every size (215, 241).
- The abomination ridden all of P1-P2 (62); slash while eating, no heroic
  ooze spit in a hold, in P1 or in the transitions (242, 296, 303), normal
  lust after Tear Gas (242); it stays out of slimes but its meal (181).
- Blink away from the ooze (240). A fouled P3 spot moves to the clear one
  nearest it, never back; the holder faces him while dragging him (306).
- Raid covers in Putricide's own code (74); soulstones behind a setting (75),
  off (132); Mutated Plague holders healed first (76); pets on the stack
  (110). A slowed cloud's kiter healed first while fewer than 2 direct heals
  are on it, never more than half the other healers (199).
- A resto druid's Rejuvenation on the ridden abomination under about 92
  energy, lane may tune (344); warlocks' circle before the pull, again on
  expiry or at his table in P3 (345).
- The hold before each transition: 84% on heroic only (316), 37% everywhere
  (331); the heroic one waits for the driver's 90 energy (303), damage on
  him down to 83% while no add lives (341).
- Every mechanic polished until done in every pull it applies to, worst
  first (127, 131); the stuck rule waived for the kites (165). Melee keep
  chasing clouds (363). Ritual of Souls stops in combat (305).
- No done call.

### Open questions

None.

## Round 42 (step `positions`, on window 231's 30 pulls at 25H)

**Read:** [the plan](plans/professor-putricide-r42-positions.md): what melee walks cost and why, with a replay of every melee
stretch on him. Its two baselines, read again by the new reader lines: 0.08 and 0.01 casts a second, 143 s away from him.

**Picked:** melee walking inside his reach, 5.8 s of kill at most, the one large walk nobody needs.

- *A stand walk took every turn until it ended.* `IccPutricideStandAction` returned true with the walk already under way,
  so nothing below it ran: in his reach melee cast 0.08 times a second in the middle of a walk, 0.67 standing.
- *Only points at the rim of his reach, or at the bot's own distance, counted* (`MeleeSpot`): a bot coming from his
  front ran round or past him. Walking turned away from him it deals 4.1k a second, facing him 14.7k, standing 16.0k.

**Changes**, a commit each:

1. `102ce2721`: once under way, a damage dealer's walk to a melee, round or place stand gives its turn back. Other movers
   stay blocked, a spell with a cast time is refused on the move. Healers not: their hold keeps `ReachHeal`, a freed turn
   could start a second walk. Tanks, dodges, stack, kite and plague as before.
2. `92bc1215f`: melee points at 2, 4 and 6 yd from him too; arc, slime margins and shortest walk unchanged. Replay:
   seconds turned away in his reach 125 to 64 a pull, yards 8% fewer, less damage missed in 30 of 30 pulls.

Both run at every size and difficulty, with a player or without. Worth 4 to 6 s of a 6:57 kill, a guess: kill time cannot
show it, the designs differ by 40 s.

**Next pulls must show** (30 at 25H, `--window`):

| Line | Now | Aim | Back out |
|---|---|---|---|
| `r42 casts on a stand walk`, melee (ranged) | 0.08 (0.01) | 0.30 (0.15) | 1: under 0.15 (0.05) |
| `r42 melee steps away from him`, s a pull | 142 | 90 | 2: over 125 |
| `422.5` melee yards a minute, P2 / P3 | 181 / 122 | 167 / 112 | 2: both at or over now |
| `422.5` seconds a minute in a slime | 1.0 | same | 2: over 1.5 |
| `422.6` his yards a minute, P2 / P3 | 84 / 88 | same | 2: either over 100 |
| Unbound Plague deaths in 30 pulls | 1 | same | 2: 5 |

**Risks:** melee nearer him bring a slime at their feet nearer him, about 0.1 more moves a pull (guess); a bot that has
just cast may dodge later, as one that stands does.

**Round 41's verdict:** stays, `422.4` 53 yd (A 55, B 53, C 51), aim 50, out at 55; details in history.

**Places to check:** none, the new points hang on him and pass `StandFouled`'s floor test. **Shared code:** none.
**Reader:** two `r42` lines in `--window`, tested. **Questions:** none.

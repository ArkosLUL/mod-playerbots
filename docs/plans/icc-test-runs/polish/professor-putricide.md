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
  every 10 s on his victim, tanks swapped by taunt (30 yd); his resuming
  despawns the abomination, so on heroic it can eat and spit all through the
  35% transition; live adds stay. Berserk at 10 min.
- Pull: DC drops the raid at (4356.6, 3185), waits 30 s (up to 60 for
  blessings), then engages at once, 77 yd from his table. He runs 12 yd/s,
  about 4 s from the table to W's melee range; aggro range 23 yd.
- First 10 s: nothing hits the raid as a whole. No cleave; Slime Puddle at
  10 s, plague at 20, experiment at 30-35, goo and bombs in P2, the
  abomination's raid hit from about 0:17. Only his melee, on the tank.
- Slimes: a 12 yd/s missile from him to where each of 2 random players stood
  at the cast, any range; the first pair lands 10.3-11.5 s in. 7 stacks
  (6 yd) at spawn, +1 every 1.5 s to 50, radius 2.5 x (1 + 0.2 x stacks);
  a tick each second (25N 5.4-5.6k, 25H 6.8-7.2k).
- Ooze: 9 yd/s, spawning at the east stalker (4388, 3213); erupts within
  5 yd of its rooted victim a median 2.0 s after the adhesive lands, then
  channels the next adhesive 3 s. The eruption (25N 165.75k, 25H 243.75k)
  is split over every unit within 10 yd, pets included, and knocks back.
- Bombs and goo: a Choking Gas Bomb within 6 yd of him, gas 3 yd, one blast
  at about 10 s, 10 yd round, 25N ~20k; Malleable Goo 5 yd at 6 yd/s, 25N
  ~19.5k. Dodges skip ooze stackers: the stack point keeps them out (318).
- Cloud: from the west stalker (4324, 3215), 8.05 yd/s against the kiter's 7,
  reaching it at 9.4 yd between centres; unslowed catches come in 5-10 s on
  any route. Nitro Boosts or Regurgitated Ooze (20 s, -50%) save a chase.
  Caught at s stacks, Expunged Gas hits the raid for the per-stack amount
  (25N 1.5k) times s(s+1)/2. A cloud re-picks 1 s after a catch, a bloat run
  out or a kiter's death. On `18506d3c4` 25H caught 17 of 256 chases, 13 of
  130 slowed ones in the heroic transitions, 208 dead.
- P3 floor: on 25N a pair of slimes every 35 s, 27.5 yd at most, leaves 36% dry
  90 s into P3, 18% at 120 s, cut into parts from about 60 s in. A slime tick
  lands for a median 3.8k (25N), 5.3k (25H).
- Energy: an eat gives 4 for about 4.85k (25N) or 6.2k (25H) of puddle
  damage, 1.1 s a bite, a spit costs 45; its health never fell under 71% in
  20 traces. A pair takes 6-8 of a cycle's 14 eats. With no slime down
  nothing refills it: under 45 at 27 of 84 P2 picks and 35 of 56 after 35%.
- Gate (37%, heroic 84%): an add lives a median 24-28 s, dying 7-16 s before
  the next experiment. A hold leaks 0.25% in 3 s, then 0.03% (25N) to 0.045%
  (25H) a second. Both leads read his own loss over the last 20 s the raid
  was on him (341, 360).
- Add health: ours 1.14-1.34x the videos', him 1.24-1.30x (boss doc).
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); a new one starts at 0 energy.
- Tanks: no dodge, parry or block from behind; P3 swings land 25-28k. The P3
  holder backs him at 4.5 yd/s to a new stand (306).
- Healers: never short of mana. Mutated Plague: 180 s, removal heals him
  per stack.

### Status on the newest build (`18506d3c4`, round 37's code)

Clean kills of 10, closest wipe; `910f38ce5` in brackets.

| Design | 25N | 25H |
|---|---|---|
| A | 8/10, 7.3% (9) | 2/10, 2.3% (2) |
| B | 8/10, 5.7% (7) | 3/10, 7.9% (2) |
| C | 9/10, one kill with 8 deaths (9) | 3/10, 27.8% (4) |

25N meets the kill rule: 26 kills, median 7:45, its 4 wipes in P3; 25H 10,
median 7:46, 11 wiping at 31-34%, 3 at 72-79%, 5 in P3. 10-man unchecked.

### Open failures, ranked

Pulls missed by `--guide` on `18506d3c4` with round 38's reader (25N, 25H).

1. **361 still** 44 (14, 30): 25H 18-31% moving, 85-151 yd a minute.
2. **Kites**: 378 keep their way 40 (18, 22), 414 32 (9, 23), 378 kited 17
   (1, 16), kiters healed 11 (25H): round 38's fix.
3. **P3 race** (no line): 25H icch1, 7, 8, 15, 17 and all 25N wipes: tanks
   die or the dry floor runs out. Pockets fixed in round 38; the rest open.
   Plague holders healed 13 (5, 8).
4. 376 near the spawn 23 (11, 12), median 8-17 yd off; 344 19 (9, 10);
   379 18 (13, 5): round 38's fix.
5. 375 energy 10 (3, 7), no add at a transition 10 (2, 8), 341 8 (25H).
6. 380 Unbound Plague deaths 7 (25H), 364 7 (1, 6), 240 Blink 7 (3, 4),
   off-tank reach 7 (3, 4), 239 5, 242 slash 5; eight lines 1-4; the rest 0.
7. Eruptions killing players before a wipe: 19 of 441 (25H), most with 2-9
   sharers and the victim 30+ yd from the ranged, several with 2+ oozes up.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-28 | Bookings, cloud spits, stackers stay, the video and animated guides (62, 235-242), covers, heals, kite walks, slot healers, 217, 252, the slash, a P3 tank back into taunt range, 271, 281, the meal spot, the driver's drink, 296; 280, the onward leg and round 28's look-ahead backed out | hold (history); 235-238's spots, pre-stack and pack replaced (37) |
| 29-33 | 303, 306, 316, the ooze stack point clear of gas, blasts and goo; 317 (replaced by 331), 318, 320; the stack's step-out and walk-in | hold (history); 320 amended by 375 |
| 34 | 325: one saved puddle from 84%; 330: the 80% pre-stack on the disc; 331: the gate from 37% | 331 holds; 325 replaced by 375, 330 by 365 |
| 35 | 341-345 | 343, 345 hold; 342's meal drag replaced by 376; 344, 341 open |
| 36 | 360, 361, 362 (c), 364, 365; the pet hold | hold but 361 and 360's 25H; 364 fixed by 374 |
| 37 | 374-380; the pre-pull circle | 374, 375, 377, 380, 342, 362, the circle hold; 376 mostly; 378 and 379 fixed again (Round 38) |
| 38 | 414 (l), the kite planner, slimes closing round a bot, the walk stall, Killing Spree, the gate's last percent (Round 38) | pending |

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
- No spit from 82% to save energy for the transition cloud (280): the P1
  cloud caught 41 of 67 chases from 82% to 80% (round 24).
- Wider P3 reach rings (24); a slowed kite ranking an onward slowed leg
  first (25-26); a new spot reading uneaten puddles 15 s on (28).
- Melee hitting a cloud only when near or slowed (363, the user's no).
- A wider route search (72 routes a leg against 24) in the replay: no gain
  (38). Opening margin 5 to 7 yd (38): his first target comes from the
  engage, 52 yd off, not from standing close.
- Him tanked on the disc (362 (b)); waiting for every blessing before the
  opening (36): 29 of 60 pulls began with the raid at the entrance.

### The user's answers in force

- ICC zone buff off (decision 1), 30% on 25H (205); 25n and 25h first,
  then the 10n and 10h checks; two tanks and five healers at 25, two and
  two at 10 (7, 61). The loop runs without asking (12).
- Pull (374, replacing 364's places and 271): the raid waits stacked tight on
  W by the green tank, he is brought there, all stay until the first pair
  lands; no Disengage or Blink off W.
- One wall slime of the first pair kept all of P1-P2 at about 5 yd, up to
  about 20 before a transition, eaten whole in the 35% one; other pairs
  whole as they land, first (375, replacing 325, amending 252 and 320).
- P1-P2 he is held near the green ooze's spawn by the saved slime's edge,
  not strictly, stepping off slimes and bombs (376, replacing 236's spot 22
  and 342's drag); melee on his far side out of the slime (342).
- No waiting spot at 80% (365) or 35% (377); melee on a new cloud 1.5 s
  (237).
- The kiter plans its whole route and keeps it (378), 15 yd off the group on
  the green ooze and never turning back at its cloud, in heroic transitions
  too (414 (l), replacing 237's kite by the stack); boosts only with the
  cloud close, 12 yd now, lane may tune (343).
- Bots walk round a slime in one go (379).
- P3 by his table (239), no stack: places as in P1-P2 (380), the plague
  passed from the 8th second (6-10, lane may tune) in every phase; Pain
  Suppression on sharers (239, 294).
- Casters and healers keep a place while their target stays in reach and it
  stays clear, on heroic 4.5 yd apart; ranged walk into reach of a live
  ooze (361, 362 (c)).
- Stackers stay on the ooze's target until it dies (38), stepping off blasts
  and goo (318); two healers stay off the stack, at every size (215, 241).
- The abomination ridden all of P1-P2 (62); slash while eating, no heroic
  ooze spit in a hold, in P1 or in the transitions (242, 296, 303), normal
  lust after Tear Gas (242); it stays out of slimes but its meal (181).
- Blink away from the ooze (240). Once a puddle fouls 34, a fouled P3 spot
  moves to the clear one nearest it, never back; the holder faces him while
  dragging him (306).
- Raid covers in Putricide's own code (74); soulstones behind a setting (75),
  off (132); Mutated Plague holders healed first (76); pets on the stack
  (110). A slowed cloud's kiter healed first while fewer than 2 direct heals
  are on it, never more than half the other healers (199).
- A resto druid's Rejuvenation on the ridden abomination under about 92
  energy, lane may tune (344); warlocks' circle before the pull, again on
  expiry or at his table in P3 (345).
- The hold before each transition: 84% on heroic only (316), 37% everywhere
  (331), adds holding it 45 s at most (182, 281); the heroic one waits for
  the driver's 90 energy (303), damage on him down to 83% while no add
  lives (341); both leads off his own loss (341, 360).
- Every mechanic polished until done in every pull it applies to, worst
  first (127, 131); the stuck rule waived for the kites (165). Melee keep
  chasing clouds (363). Ritual of Souls stops in combat (305).
- No done call.

### Open questions

None: 361's places after an eruption stay (the user's look at 38's wait) and
380 dropped the P3 pack.

## Round 38 (build `18506d3c4`, round 37's code; user-ordered: 414 (l))

**Read:** `w205-professor-putricide-25h-job1.md`, `-25n-job2.md` (30 + 30
pulls); `--guide`, `--catches`, `--gate`, `--steps` over all 60 traces; the
25H recordings `631_3_professor-putricide_1798106806` (pull 1) and
`_1798107385` (pull 2).

**Deaths:** 25H Expunged Gas 256 (14 pulls), melee 100, Eruption 93 (18),
Mutated Plague 66 (5), Slime Puddle 44 (43 in P3), Transformation 36, Bloat
19, Unbound Plague 14; 25N melee 62, Mutated Slime 51 (P3), Mutated Plague 18.

**Verdict on round 37:** 374 (on W 60 of 60, first damage inside 4.5 s in 53),
375's wall slime, 377, 380, 342, 362 and the circle hold; 376 in 37 of 60; 378
halved the catches (17 of 256, 28 of 294), not in the heroic transitions; 379
holds but for P3. Fired back-outs, none taken:
- Opening margin: a healer or ranged bot first in 14 pulls, for 0.2-2 s from
  52 yd, nobody hit before the tank had him. The reader now says so.
- Saved slime cap: all but 1 of the 95 slime deaths are P3 pairs.
- Kite hold +4 yd: the slowed catches (15) have the causes below.

**Root causes and fixes** (`src/Ai/Raid/ICC/Putricide/`):
1. **Kiter thrown or led back** (13 slowed catches in the transitions).
   `ChaseFor` drew the route to the ooze stack at 0.1 a yard, up to 24 cost
   against 12 for a catch, and `DangersFor` skipped the eruption. icch28 4:36
   thrown from a 31 yd gap to 10; icch22 5:23 and icch4 5:13 thrown aside,
   then walked back into it. Now 15 yd off every other rooted victim, 4 a
   second, in every phase; a leg at a cloud under 30 yd off costs up to 6.
2. **Hopeless route kept.** One planned before the spit landed had gap 0, so
   `RouteKept` never dropped it: icch5 5:41 turned from 27 yd into the cloud.
   A route under 16 yd is planned again every 400 ms, the safer kept.
   Caught routes now score by how late.
3. **Boost** assumed for the whole route (pull 1, 8:09-8:18: turned past the
   cloud, Nitro ended, caught) and fired at 9.5-10 yd, the catch's distance.
   Now 7 yd/s once it ends; used from 12 yd (343, lane may tune).
4. **Pull 2, 4:57 of the video: Killing Spree, not an eruption.** Icijaf cast
   it 0.7 s before the bloat landed; it dragged him back every 0.5 s, then
   his kite walk was refused as a duplicate for 2.5 s: `WalkTo` restarted the
   stall clock at each refusal. Caught at 9 stacks, 22 dead. The spree is
   blocked while a cloud picks and for the kiter; the clock runs from the
   last accepted walk.
5. **P3 pockets** (all 4 25N wipes, icch1, 7, 17). Grown slimes closed round
   the raid, `PpRoundPoint` fell back to the straight line and the dodge
   turned it back: iccn4 25 alive at 8%, 5 healers and 10 ranged turning for
   38 s, then his tank died and the plague healed him to 20%. `UpdatePpFloor`
   maps the dry floor; places, and the P1-P2 hold point, leave ground about
   to close (204 of 223 still had a dry way), a bot already shut in wades once
   or stands and casts. His P3 spots don't read it.
6. **Gate.** 14 experiment holds begun within 0.9% of the crossing all leaked
   over it, 8 with an add up; pull 1 at 0.7% too, two oozes and a cloud. No
   such hold within 1%.

**Replay** (`PlanRoute` in Python over the window's 387 chases, eruptions and
slimes as traced), caught old and new: transitions slowed 23, 3 of 130; other
slowed 6, 3 of 236; unslowed 21, 15 of 21. Seconds within 15 yd of the stack
0.79, 0.36 a chase.

**Reader:** 414 replaces 237's kite line; 379 counts only turns by the dodge;
374's slimes spare one drawn by a tank or the driver; 239's first swing is
heroic only (Tear Gas); the first target passes when a tank has him before he
hits anyone; `--steps` adds `pp.wade` and `closing`.

**Next window should show** (25H, 25N; was): 414 fails 0 (23, 9); slowed
transition catches 3 at most (13); Expunged Gas under 100 (256); 379 streaks
40 s at most a pull (mean 30, 71; worst 403); no `Killing Spree` on a kiter;
transitions with an experiment up 8 at most of 60 (10); 25N clean 25+, 25H 14+.

**Back-outs** (lane numbers):
- Boost 12 yd: 8 if boosts are on cooldown for 5 unslowed chases it saved
  before, or two uses a fight are spent on slowed clouds.
- Eruption cost 4, toward cost 6: 2 and 3 if other slowed catches pass 5 (2).
- Gate 1%: 0.5 if over 8 of 60 transitions meet an experiment's add.
- Wades: if Slime Puddle and Mutated Slime deaths pass 44 and 51, the longest
  wade 4 to 2 s; if the hold point moves over 20 (25N) or 25 (25H) times a
  minute from 0:11 to 35% (`--spots`, 17 and 21 on `18506d3c4`), drop the
  closing rule from `HoldFouled`, keep it for places.

**Navprobe:** none; every new point derives at run time on `OnPpFloor`.
**Shared code:** none. **Questions:** none.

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

`5149ee4bc` (round 43's code), 30 pulls a size, window 268. 25H: 29 kills, A 10, B 9, C 10 of 10, median 6:14, 6:10, 6:18.
25N: 29 kills, A 10, B 10, C 9, median 6:31, 6:41, 6:33. 10-man unchecked.

### Open failures, ranked

25H on `1831815cc`, 30 pulls.

1. **Expunged Gas**: 3 pulls, all B, 55 deaths: a hunter thrown by an eruption into an unslowed cloud, a healer casting
   beside a gas bomb (round 43), a tank bloated 17 yd from the cloud. No cause of B's own: fatal catches 3 of 71 chases to
   0 of 123, before 1 of 69 to 1 of 127. 414 fails 12, 378 way 8.
2. **Ooze Eruption**: 11 deaths with the raid up, 9 from a melee victim (question below). 422.3 16, on 9 or fewer 105 of 365.
3. **Unbound Plague**: 9 deaths: round 43.
4. **Walking**, 12-13% of the raid's damage, up to 46-49 s of a kill, about half of it not needed by the reader: places of
   ranged and healers cost most (118 and 77 s of casting a pull). 361 fails 17.
5. **Holds before 80 and 35%**: ruled (316, 331, 341); 341 fails 12 of 28, 7 s of kill time between failing and holding.
6. Choking Gas 3 deaths in one pull, thrown beside two bombs as they went off. 422.6 20, 344 and 362 10 each (no kill
   time lost), 240 9 of 28, 364 8, 376 5, the rest 0-5.
7. `reach melee` and `reach spell` take turns in every pull: cost not measured.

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
| 42 | damage dealers hit on a stand walk; melee stop 2, 4 or 6 yd behind him too | holds, both aims met; its limit of 5 plague deaths broke (9), cause in round 43 |
| 43 | the plague receiver drops its other duties and walks in from past 12 yd; kiters leave a due blast before a cast | holds: passes over 5 s 4 of 436 (20 of 389), 1.4 s each (1.9), 4 plague deaths (9), no blast on a kiter (2), eruptions on 9 or fewer 107 of 372 (same) |

### Rejected

- Melee called to share an eruption: they come too late, 7 of 35 filled (43). A nearer receiver picked again as the
  pass is due: past 25 yd the next one was seldom much nearer (43).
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
- 27 changes to the place rules of ranged and healers in phases 1 to 3, replayed on 30 pulls: none saves a clear amount
  ([plan](plans/professor-putricide-r44-positions.md), 44).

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

- **An ooze that re-picks a melee bot erupts on few.** For 3 s it casts at nobody, then roots a bot often beside it and
  erupts within 1-2 s: 9 of the 11 eruption deaths. Ranged can't arrive in that time. May the called sharers wait within
  8 yd of the ooze while it casts? Recommended: not yet. It costs a walk at each of about 12 casts a pull, against the
  wish for fewer walks, for a death in every third pull. Ask again if 422.3 or a wipe names it after round 43.
- **May ranged stop walking home in a heroic transition once the ooze is dead, or at 10% with nobody rooted (422)?** Saves
  about 17 bot-seconds a pull, 3% of all walking. Recommended: no. 3 of 52 such oozes erupted again, and it moves no kill time.

## Round 43 (step `fix`, on 30 pulls at 25H of `1831815cc`)

**Read:** both windows' pulls at 25H on `f7be4cbe4` and `1831815cc`, `--window` over each, every pass over 4 s second by second.

**Picked:** the late plague passes, then B's gas wipes, then eruptions on few.

1. *A receiver keeps its other duties during the pass.* Once elected it still took new places and ooze stack calls, and only
   a carrier that can't walk was met. Both run 7 yd/s, so a carrier behind a walking receiver never arrives: `icch11`
   Ichlaq trailed a hunter 50 yd at 4-5 yd for 8 s and died. Of 29 passes over 5 s in the two windows the receiver walked
   away for 1.5 s or more or began over 25 yd off in 26. It was called to a stack in 10 of the 20 long passes on
   `1831815cc`, in 22 of the 369 short ones. The rule is older than round 42.
2. *A kiter started a cast it could not finish.* `icch5` 2:18: Ichfae stood 5.8 yd from a bomb with 1.9 s left. The planner
   knows the blast and saw a clean way out after 1 s of standing, but she began a 1.65 s Chain Heal, and a bot does not act
   while it casts. The blast threw her 8 yd toward the cloud: 11 dead. `icch14` on `f7be4cbe4` was hit the same way and
   lived. Three kiters of 390 were hit by a blast, two of them so. The other two B wipes are a throw and a close bloat.
3. *Eruptions on few: no fix.* On a melee victim 35 of 102 hit 9 or fewer; with every melee in running distance called 28
   still would. The open question holds what is left.
4. *`ooze stack on the table side` (26 of 30) was the reader's rule:* since `16fd02325` a sharer stops where it shares, so
   most never reach the point it measured. Removed.

**Changes:**

1. From the moment the pass is due the receiver holds no place and is called to no stack. It stands and casts while the
   carrier is within 12 yd, else, or when already walking, it walks to the carrier. Dodges still come first, a cast is
   finished first, and it never walks to a kiting carrier, his bloated tank included. The reason to walk: both
   walking halve the way. 162 of 389 receivers would, 5 a pull.
2. A kiter does not start to stand where a bomb or goo lands within 3 s plus its way out, and a cast that outlasts that is
   cut. The reason to walk: the blast throws it.

Both run at every size and difficulty, with a player or without; normal has no Unbound Plague.

**Next pulls must show** (30 at 25H, `--window`):

| Line | Now | Aim | Back out |
|---|---|---|---|
| `r43 plague passes` over 5 s | 20 of 389 | 6 | 1: 20 |
| Unbound Plague deaths | 9 | 2 | 1: over 5 |
| seconds a pass | 1.9 | 1.4 | - |
| `422.3` eruptions on 9 or fewer | 105 of 365 (29%) | same | 1: over 34% |
| `r43 kiters off the blasts` | 2 of 194 | 1 | - |
| fatal catches | 3 of 194 | 2 | 2: over 6 |
| `r42` casts on a stand walk; steps away | 0.60, 0.31; 85 s | same | - |
| clean kills | 27 | 28 | - |

**Risks:** a receiving healer makes no heal ahead in P3 for the second or two of a pass. Deaths left to the plague: a
carrier bloated, rooted or thrown.

**Places to check:** none. **Shared code:** none. **Reader:** two `r43` lines, tested; the `r42` lines now name
`1831815cc` as the build to compare with.

## Round 44 (step `positions`, planned on window 268's 30 pulls at 25H of `5149ee4bc`, not built)

**Answer:** no layout saves a clear amount of walking in phases 1 to 3 (the plan's replays). The scoreboard asked for this
step because it counted the walks home in the heroic transitions, which decision 422 orders, as not needed. The reader now
names them a job (`walk_job_of`): without them the healers lose 4.6% of their time, under the limit of 5%.

**Can ride along with another build, no night of its own:** the home place picked within 12 yd instead of 9 (8 to 9% less
walking in the transitions), and healers casting instants on a stand walk (0.10 casts a second, ranged 0.31). Places, lines
and limits are in the plan.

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

25H on `7a4835dc6` (window 220, rounds 39 and 40): 25 clean kills of 30, A 9, B 8, C 8 of 10, median 7:01-7:18. 25N in our
gear: 4 of 5 on `24171ceaa`, 30 more pulls in window 230 (its 25N pulls between were at item level 226). 10-man unchecked.

### Round 39 (422), judged on window 220: all seven changes stay

| Change | Aim | Now |
|---|---|---|
| 1 no crossing with an add | a third add at 2 of 60 | 2 of 57 |
| 2 transition place | 60%+ of the time there; 82/86, 95/89 yd a minute | 72, 71%; 153/133, 151/118: walks more than wanted |
| 3 twelve to an eruption | hits on 9 or fewer 24, 36%; under 20% of the called missing | 30, 29%; 11% |
| 4 place where a dodge ends | 3 new places a minute | 3.0; 9 Unbound Plague deaths |
| 5 melee nearest behind him | 180 yd a minute; 50%+ near the ooze | 184 in P2, 132 in P3; 97% |
| 6 he moves when forced | 90 yd a minute | 73 in P2, 105 in P3, no slime deaths |
| 7 bites within 13 yd | 90%+ reach, slime 9 yd | 96%, 6 yd |

### Open failures, ranked

Pulls missed by `--guide` on `24171ceaa` with round 39's reader (25N of 5,
25H of 23).

1. **Walks**: 361 still 26 (3, 23), 25H 25% moving, 120 yd a minute: changes
   2 to 5. 376 22 (3, 19), now to the ooze's true place: change 6.
2. **Kites**: 378 keep their way 21 (2, 19), 414 14 (25H, 22 s near the stack
   in all, 6 chases with a walk at the cloud), 378 kited 8, kiters healed 6.
3. **422.1** 11 (2, 9): change 1.
4. 344 9, 240 Blink 9 of 19, plague holders healed 9 (2, 7), 379 8 (1, 7,
   its streaks all in P3), 341 7 (25H).
5. **P3 race**: two 25H wipes at 0.2% and 1.2%; 25N lost a tank to his
   swings in 8 of 35 P3s (`--ahead`, Round 40).
6. 237 and 380 5 each, 364 4, 375 energy, stack clear, Divine Sacrifice 3,
   303, 239, off-tank reach, 242 slash (25N) 2; the rest 0-1.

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
| 39 | 422: all seven changes of the video study | hold, above |
| 40 | 421: heals timed before his P3 swings | pending |
| 41 | ranged keep a place up to 36 yd from him, hunters 41 | pending, Round 41 |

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

## Round 40 (build `24171ceaa`, round 38's code; user-ordered: 421)

**Read:** `--ahead --window` over 35 pulls at 25N and 53 at 25H on `18506d3c4`
and `24171ceaa`; a replay of all their phase 3s and those of `910f38ce5` at 25N
(64 and 47).

**The failure:** in P3 his swings land 25-28k, and at 25N 7 of 35 pulls lost a
tank from 60% health or more within 4 s, at 25H 5 of 47, no heal under way at
the first swing of any. A heal was under way at 35% of his swings.

**Fix:** the shared predictive healing on his P3 swings (`PutricidePredict.cpp`,
boss doc's Duties): two healers time their cast heal to land 0.3 s after a
swing that would leave the tank under 40%, one where the raid has 2 or 3; every
healer's instants go on a tank the next swing would kill. The tank taking him
over counts from the moment he turns to it. A healer with a kite, a plague, an
ooze walk or a dodge does neither, so round 39's changes keep their bots. One
path at every size and difficulty, with a real player or without; players'
heals count as under way.

**Replay**, tanks killed in P3, without and with it (pulls in brackets):

| | our gear | item level 245 | 226 |
|---|---|---|---|
| 25N, 64 P3s | 12 (10), 5 (4) | 21 (17), 10 (8) | 49 (37), 27 (20) |
| 25H, 47 P3s | 3 (3), 0 | 9 (8), 2 (2) | 23 (20), 12 (11) |

Scaled how: tank health x0.93 and x0.83, his swings through armor x0.97 and
x0.92 (25,000 assumed), heals and shields x0.91 and x0.82. Swings with a heal
under way go from 34 to 54% in our gear at 25N, 41 to 64, 44 to 81%. The cost:
12-28 heals ahead a minute, a quarter of it overheal, 3-8 heals on the raid a
minute not cast. The replay cannot heal the raid less and see it die: hence the
raid death back-out.

**Next window should show** (`--ahead --window`; was, 25N of 35 P3s, 25H of 21
on `24171ceaa`):

| Line | Was | Aim | Back out |
|---|---|---|---|
| tank dead within 4 s from 60%+ | 7 pulls, 3 | 3 of 30 at 25N | - |
| tanks his swings killed | 17 in 8, 6 in 4 | 8 in 30 pulls | in 12 of 30 pulls |
| heal under way at a swing | 35%, 35% | 50% | - |
| health a swing left, lowest tenth | 39%, 34% | 45% | - |
| kills of the pulls that reached P3 | 30 of 35, 9 of 21 | 27 of 30 | under 23, 6 of 30 |
| healer mana 45, 90 s into P3 | 77, 77%; 51, 58% | same | under 65%; 45% at 90 s |
| raid deaths to the first tank death | 1.23, 8.33 a pull | same | over 2, 13 |

At item level 245 and 226 the replay loses tanks in 8 and 20 of 64 P3s with
it, 17 and 37 without. Pulls of round 39's code without this round's, read with
`--ahead --window`, make a better Was.

**Apart from round 39's back-outs:** all of these read P3 alone, and 39's P3
ones (5, 6 and Unbound Plague) count slimes and the plague by name. If the raid
death line fires, take those out first. In doubt, half a window with
`Playerbots.RaidPredictiveHealing = 0`: `--ahead --window` prints both halves.
Backing out is a revert of this round's commit.

**Result** at 25H (window 220, 27 P3s, read 2026-12-27): stays. No tank dead within 4 s from 60% or more and none killed by his swings (3 in 21
and 6 in 4 pulls), 25 kills of 27 (9 of 21), the lowest tenth of a tank's health after a swing 48% (34%), a heal under way at 40% of his
swings (35, aim 50). Healer mana 46 and 55% (51, 58), under the 65% line that 25H never met before it either; raid deaths 2.19 a pull (8.33).

**Shared code**, a commit each before this one: a cast's top roll read in one
place (`bd210f754`); an absorb soaks only its own damage types, Anti-Magic
Shell and Zone by their percent (`cb627a433`); Power Word: Shield counted as an
absorb, not a heal, one at a time (`437a187bc`). The last two move every boss
with the prediction: replayed on the Lich King, Sindragosa and Thorim the share
of big hits with a heal under way fell by at most 1.1 points (Sindragosa 25H
2.5), inside the back-outs.

**Reader:** `--ahead` and its window. Tested. **Navprobe:** no new place.
**Questions:** none.

## Round 41 (step `positions` on window 220's 30 pulls at 25H)

**Read:** [the plan](plans/professor-putricide-r41-positions.md): where ranged and healers walk, why, and a replay of nine
layouts. No layout wins more than about 2 s of a 7:05 kill.

- *Half the walks back into his reach began in casting range:* our 30 yd ignored his combat reach. Now 36 yd, hunters 41;
  a live ooze keeps 30 and 35, its combat reach is 2. Replay: ranged walk 9% less, 17% in P2 and P3.
- *The ooze stack stays.* The walks reader called 88-92% of its steps not needed as it did not know that the eruption is
  shared: with sharers counted 64-78%. Without its walkers 302 of 428 eruptions hit 9 or fewer, not 114. `WALK_JOBS` names it.
- *Rejected in the replay:* home kept to 20 yd (3 s more, but hits on 9 or fewer at 80% go to 39%, past 34), 8 sharers
  (under 1 s), 38 yd, healers to 37.5 yd.

**Next pulls must show** (30 at 25H, `--window`): `422.4` yards a bot-minute in the phases, ranged and healers, 55 → 50, out at
55 or more; eruptions on 9 or fewer in P1 and P2 23%, out over 30%.

**Not studied yet:** melee walk 855 bot-seconds a pull in P2 and P3, 250 of them not needed by the reader (about 10 s of kill); the
holds before 80 and 35% last 52 s a pull.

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
  out or a kiter's death. What wiped 25H on `910f38ce5`: 28 of 294 chases
  caught, 302 dead; 19 after 35% (of 93), 5 in the 80% transition, 4 in P2.
- Energy: an eat gives 4 for about 4.85k (25N) or 6.2k (25H) of puddle
  damage, 1.1 s a bite, a spit costs 45; its health never fell under 71% in
  20 traces. A pair takes 6-8 of a cycle's 14 eats. With no slime down
  nothing refills it: under 45 at 27 of 84 P2 picks and 35 of 56 after 35%.
- Gate (37%, heroic 84%): an add lives a median 24-28 s, dying 7-16 s before
  the next experiment; a hold leaks 1-2.4%. Both leads read his own loss
  over the last 20 s the raid was on him (341, 360).
- Add health: ours 1.14-1.34x the videos', him 1.24-1.30x (boss doc).
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); a new one starts at 0 energy.
- Tanks: no dodge, parry or block from behind; P3 swings land 25-28k. The P3
  holder backs him at 4.5 yd/s to a new stand (306).
- Healers: never short of mana. Mutated Plague: 180 s, removal heals him
  per stack.

### Status on the newest build (`910f38ce5`, round 36's code)

Clean kills of 10, closest wipe; `0da797d16` in brackets.

| Design | 25N | 25H |
|---|---|---|
| A | 9/10, 51% (7) | 2/10, 18% (1) |
| B | 7/10, 1.5% (4) | 2/10, 6.3% (1) |
| C | 9/10, one kill with 9 deaths (9) | 4/10, 8.2% (0) |

25N 26 kills, median 7:44; 25H 8, median 8:12, 8 wiping at 71-78%, 1 in
P2, 13 from 35% on. 10-man unchecked.

### Open failures, ranked

Pulls missed by `--guide` on `910f38ce5` (25N, 25H). Lines 374-380 were added
in round 37 and read tactics that build doesn't have (Round 37's table).

1. **Clouds catching kiters** (25H): 378 kited 23 (2, 21), 375 energy at
   picks 31 (2, 29), 237 kited through 12, kiters healed 11: 375-378.
2. **379 round a slime** 56 (28, 28), **361 still** 56 (26, 30), 362 reach
   36 (21, 15).
3. **364 first damage** 52 (24, 28), 345 circle 47 (27, 20), tank first at
   the pull 10 (6, 4).
4. 344 Rejuvenation 36 (19, 17); 341 25 (25H); no add at a transition 23
   (6, 17).
5. 240 Blink 14 (6, 8), plague holders healed 9 (6, 3), 239 by his table 9
   (8, 1), Divine Sacrifice 9 (4, 5), 303 7 (25H), off-tank in taunt
   range 5; seven lines 1-3; 252, rides, covers, pets, hands, feign 0.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-28 | Bookings, cloud spits, stackers stay, the video and animated guides (62, 235-242), covers, heals, kite walks, slot healers, 217, 252, the slash, a P3 tank back into taunt range, 271, 281, the meal spot, the driver's drink, 296; 280, the onward leg and round 28's look-ahead backed out | hold (history); 235-238's spots, pre-stack and pack replaced (37) |
| 29-33 | 303, 306, 316, the ooze stack point clear of gas, blasts and goo; 317 (replaced by 331), 318, 320; the stack's step-out and walk-in | hold (history); 320 amended by 375 |
| 34 | 325: one saved puddle from 84%; 330: the 80% pre-stack on the disc; 331: the gate from 37% | 331 holds; 325 replaced by 375, 330 by 365 |
| 35 | 341-345 | 343 holds; 342's meal drag replaced by 376; 344, 345, 341 open |
| 36 | 360, 361, 362 (c), 364, 365; the pet hold | 365 and the pet hold hold; 360-362 moved, not done; 364 failed (Round 37) |
| 37 | 374-380; the pre-pull circle (Round 37) | pending |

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
- No waiting spot at 80% (365) or 35% (377); melee on a new cloud 1.5 s, the
  cloud kited by the stack (237).
- The kiter plans its whole route and keeps it (378); boosts only with the
  cloud within about 8 yd, lane may tune (343).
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

## Round 37 (build `910f38ce5`, round 36's code; user-ordered)

**Read:** `w204-professor-putricide-25h-job1.md`, `-25n-job2.md` (30 + 30
pulls), `--guide`, `--catches`, `--steps` over every trace; decisions
374-380; the core script.

**Deaths:** 25H Expunged Gas 301 (18 pulls), his melee 129, Eruption 101,
Mutated Plague 47, Transformation 39, Bloat 31, Unbound Plague 19, Slime
Puddle 9; 25N his melee 68, Mutated Slime 27, Mutated Plague 26, Expunged
Gas 14.

**Verdict on round 36** (`0da797d16` in brackets):
- 365: the 80% transition's first 50 s killed 186 (259): holds.
- Pet hold: first target no tank in 10 pulls (51): holds; players taking
  him over 3 pulls fired its back-out, the margin 3 to 5 yd (now 374's).
- 361: moving 18% (25N) and 29% (25H), 90 and 138 yd a minute (30, 38; 135,
  172); 362 reach 83% and 84.5% (57, 62): moved, not done.
- 360: no add at a transition 25N 6 (13), 25H 17 (19).
- 364: failed. First damage 5.6 s as before; the readiness waited for
  blessings, so the raid stood at the entrance in 29 of 60. No other
  back-out fired (Mutated Slime 27, bomb and goo deaths 18).
- Clean: 25N A 9, B 7, C 9; 25H A 2, B 2, C 4.

**From the core script:** nothing hits the raid as a whole in the first
10 s (State). Two slimes at 6 yd: the stand ends within 200 ms of the first
one's landing and 6 yd take 1-1.3 s, so about one tick of each (25H 14k,
25N 11k), fanning over the open half to places 10.75 yd off, 13.75 off the
saved one.

**Built, all seven, at every difficulty:**
1. **374** `UpdateOpeningReady` (`PutricideTick.cpp:317`): no blessing wait.
   `UpdateOpeningStand` (`PutricideStands.cpp:1133`): W for all, 0.3 yd.
   `UpdateSpot` (:889): `pp.wall` to the first slime, 16 s at most.
2. **375** `UpdateReserve` (`PutricideAbomination.cpp:266`), `Edible` (:65).
   On normal the last eats start at the 37% gate: Tear Gas stuns the rider.
   The driver keeps the ride through the heroic 35% transition.
3. **376** `UpdateHold` (`PutricideStands.cpp:339`).
4. **377** `AtPpTable` (`PutricideState.cpp:156`): to his table once he
   drinks or fights again; the pre-stack is gone.
5. **378** `PutricideKite.cpp`: `PlanRoute` (:326), `HoldsHere` (:439),
   for a slowed cloud only: an unslowed one's kiter has its casts cut. In a
   slowed catch the old code held from a 49 yd gap to 19, then `locked`.
6. **379** `PutricideRound.cpp`, `RoundHold` (`PutricideStands.cpp:465`),
   `LeavesStraight` (`PutricideDodge.cpp:79`).
7. **380** `PlagueBounces`, the group and its slots are gone; the pass line
   runs in P3 (the decision's assumption).
8. **345**: the third warlock is always the Affliction one, channelling Ritual
   of Souls: the duty asked `CanCastSpell`, false while it channels or walks
   (`GetPpCirclePrepull`, `PutricideStands.cpp:1049`). Not the pet hold.

**`--guide`, `910f38ce5` value (25H; 25N) and aim:**

| Line | Was | Aim |
|---|---|---|
| 374 on W at the pull, then to the first slime | 0 of 23; 0 of 24, 0% | all, 90%+ |
| 374 Disengage, Blink before it | 0; 0 (nobody near him) | 0 |
| 374 first slimes off W | 43.5, 50; 43, 46 yd | 8 at most |
| 364 first damage | 5.6; 5.65 s | 4.5 |
| Tank first (fails) | 4; 6 | 0 |
| 375 wall slime alive to 35% | 0 of 30; 0 of 30 | all |
| 375 picks under 45 energy, a pull | 2 of 8; 0 of 4 | 0 |
| 376 within 12 yd of (4388, 3213) | 0%, 39 yd off; 0%, 38 | 50%+ |
| 342 melee in a slime | 4%; 8% | 5% at most |
| 377 raid from his table at 35% | 12 yd | 20+ |
| 378 catches, their dead | 28, 302 (15 unslowed); 2, 17 | 0 |
| 378 chases with no turn back | 78%; 86% | 80%+ a pull |
| 379 turns; bot-seconds in streaks | 244, 121; 326, 159 | 40 s a pull |
| 380 P3 length; raid damage a second | 91 s, 117k; 102 s, 178k | shorter |
| 380 Unbound Plague deaths | 19, 3 pulls in P3 | 0 in P3 |
| 345 circle (fails) | 20; 27 | 0 |

**Next window should show** the aims above, 25H Ooze Eruption at most 101,
Expunged Gas under 150, 25H clean 12+, 25N 25+.

**Retunes and back-outs** (lane numbers):
- Saved slime bitten from 7.5 to 5 yd: bite to 9 if the energy line fails
  over 10 25H pulls with it alive; cap 20 to 15 if Slime Puddle passes 30
  (25H 9) or 25N Mutated Slime 50 (27).
- Hold gap 3.5 yd off its edge: to 6 if 342 fails over 15 pulls.
- 376: 25H Eruption over 150 with the ooze's first eruption under 10 s: hold
  him 10 yd toward the centre.
- Opening margin 5 yd: 7 if a player but a tank is first in over 3 pulls,
  with 345's circle spot 2 yd farther off: it lies 30 yd from him, and 23 of
  aggro plus 7 would pin warlocks there.
- Kite hold from 24 yd, kept to 16: both up 4 if slowed catches pass 10.
- 380: Unbound Plague deaths in P3 over 10: receivers from the 6th second.
- Kite planner cost: 12 legs, 24 routes; halve the beam if the map update
  slows.

**Navprobe before merge** (z 389.40; W done): the green spawn (4388, 3213)
with stands 9.1 yd round it; hold points on the line from W, (4394.7, 3224.2)
by a 5 yd slime, (4392.1, 3219.9) by a 10 yd one; tank and melee there
(4402.5, 3219.5), (4386.9, 3228.9); places by W, (4390, 3225), (4404, 3222),
(4390, 3240). All others derive at run time on `OnPpFloor`
(`PutricideCommon.cpp:48`): 42 yd of the centre, or 20 of W half a yard
inside its wall line.

**Not changed:** `RedirectRunning` (shared `RaidOpener.cpp`) frees a rogue
from the opener hold for Tricks on anyone, 33 of 60 pulls. **Shared code:**
none; the ICC README's key list. **Questions:** none.

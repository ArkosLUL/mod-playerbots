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

### Status on the newest build (`24171ceaa`, round 38's code)

Few valid pulls, most lost to server freezes; the lists name no design.

| Size | Kills | Clean | Closest wipes | Median kill |
|---|---|---|---|---|
| 25H | 9 of 23 | 7 | 0.2%, 1.2% | 7:27 |
| 25N | 4 of 5 | 4 | 36.8% | 7:55 |

Per design on `18506d3c4` (clean of 10): 25N A 8, B 8, C 9; 25H A 2, B 3,
C 3. 10-man unchecked.

### Open failures, ranked

Pulls missed by `--guide` on `24171ceaa` with round 39's reader (25N of 5,
25H of 23). The 422 lines read changes built after it (Round 39).

1. **Walks**: 361 still 26 (3, 23), 25H 25% moving, 120 yd a minute: changes
   2 to 5. 376 22 (3, 19), now to the ooze's true place: change 6.
2. **Kites**: 378 keep their way 21 (2, 19), 414 14 (25H, 22 s near the stack
   in all, 6 chases with a walk at the cloud), 378 kited 8, kiters healed 6.
3. **422.1** 11 (2, 9): change 1.
4. 344 9, 240 Blink 9 of 19, plague holders healed 9 (2, 7), 379 8 (1, 7,
   its streaks all in P3), 341 7 (25H).
5. **P3 race** (no line): two 25H wipes at 0.2% and 1.2%.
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
| 39 | 422: all seven changes of the video study | pending |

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
- From the study: crossing during a cast, slowing the ooze too, walking him
  to each add, his table all fight, clockwise in P3, a home in P1-P2.

### The user's answers in force

- ICC zone buff off (decision 1), 30% on 25H (205); 25n and 25h first,
  then the 10n and 10h checks; two tanks and five healers at 25, two and
  two at 10 (7, 61). The loop runs without asking (12).
- 422: "I still want to cut the unnecessary walks, I think currently bots
  move too much"; all seven changes in one round. They amend 38, 306, 341,
  342, 360, 361, 365, 375, 376 and 377 below. 421's predictive healing: a
  later round.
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

## Round 39 (build `24171ceaa`, round 38's code; user-ordered: 422)

**Read:** `window218/early/q-professor-putricide-3.md` (23 valid pulls 25H)
and `-1.md` (5 of 25N): `--guide`, `--window`, `--catches`, `--gate`,
`--steps` over all 28 traces; the video study's `facts/ours.md`, `walks.md`.

**Deaths:** 25H Expunged Gas 95, Mutated Plague 95, his melee 95, Eruption
87, Transformation 20, Slime Puddle 19, goo 18, Unbound Plague 9, Bloat 6;
25N melee 31, goo 3, blast 1.

**Verdict on round 38** (aim; found):
- Slowed transition catches 3 at most; 3, two of them killing 22 and 23
  (13 before). All catches above 2 stacks 10 of 205 chases, 0 of 22 at 25N.
- Expunged Gas under 100; 95 in 23 pulls (256 in 30). No Killing Spree on a
  kiter. Holds.
- 414 fails 0; 14 of 23 and 0 of 5, all 25 s or less: 22 s near the stack, 6
  walks at the cloud, 4 kiters hit by an eruption. Better, not done.
- 379 streaks 40 s at most; 16 of 23 and 4 of 5 pulls, worst 87 s (403).
- Experiment's add up at 8 of 60 crossings at most; 8 of 44 at 25H alone.
  **Its back-out fired**, change 1 replaces the rule.
- Clean 25H 14+ of 30, 25N 25+; 7 of 23, 4 of 5. The boost, eruption and wade
  back-outs did not fire.

**25H wipes, first cause:** an add up at a crossing 7, a caught cloud 2, his
tank dead as he returned 2, P3 too slow 2, an ooze living 60 s at 35% 1.

**The seven changes**, a commit each, at every size and difficulty but 2.
"Was" is 25H on `24171ceaa`, 25N in brackets.

| # | Now | Was | Should show |
|---|---|---|---|
| 1 `82bb470c9` | No crossing while an ooze or cloud lives, for 8.5 s from a cast, or with the next cast due before he would cross at his measured rate | a third add at 11 of 44 (2 of 5 at 35%) | 2 of 60 at most |
| 2 `6586f6f39` | Heroic transitions: ranged and healers fight within 14 yd of (4364.6, 3225.6), going back to 9 | 28, 18% of the time there; 199/125, 195/123 yd a minute | 60%+; about 82/86, 95/89 |
| 3 `16fd02325` | 12 share an eruption: who stands there, then the nearest free ones who arrive in time | 9 or fewer at 34, 46%; 39% of the called not hit | 24, 36%; under 20% |
| 4 `59fe8dd1f` | A place is wherever a dodge, throw or stack left the bot; 4.5 yd only near a plague carrier | 4.7 new places a minute (3.7) | 3 at most |
| 5 `4d8dd5c04` | Melee take the nearest clear point behind him; as he crosses on heroic, straight to where the ooze appears | 229 yd a minute P2, 222 P3 (228, 200); 10% near the ooze | 180 at most; 50%+ |
| 6 `562447986` | He stays until a slime, bomb, closing floor or lost line forces a move | 121 yd a minute P2, 139 P3 (106, 156) | 90 at most |
| 7 `126ef98bf` | Bites from within 13 yd of the slime's middle, at any energy | 47% of bites reach, slime median 16 yd (48%, 17) | 90%+, 9 yd at most |

**While change 1 holds:** the raid kills the add, the holder keeps him, the
abomination stops swinging at him. Bloodlust comes in P3 only, so it is never
due in a hold; his strategy has no potion rule, so potions follow the bots'
own. The abomination still slows clouds, spits on no ooze (303) and refills
from slimes. An add that cannot be killed stops counting at 60 s, an
experiment 10 s overdue too; the energy hold still ends at 45 s. Within 0.6%
only a live add or a cast stops him. With a cast every 35-40 s holds chain, so
from 120 s after the gate began only a cast under 8.5 s old holds him (added
in review; Estimate: from 84% a median 86 s, over two or three casts). A hold
leaks 1.0-1.3% in 10 s, so a long one can still drift over: that is what the
back-out counts.

**Changes 2 and 3 meet:** nobody waits for a victim. Bots fight from the
place; when the ooze picks a victim elsewhere, those who can be there before
the hit go: up to 28 yd off with the victim 25 yd from the ooze, 17 yd at 10.
After the hit those past 14 yd walk back to 9. For a far victim fewer than 12
come; the replay's 24 and 36% count that. The normal transition gets no
place and no waiting spot: Tear Gas stuns the raid.

**Reader:** a line per change, `422.1` to `422.7`; `--window` prints all
seven over report files; 375 and 342 count only bites that reach, 376
measures to where the ooze appears.

**Next window should also show:** about 3.4 healers within 40 yd of his tank
in the first 10 s back after 35% (2.8), 25H clean 14+ of 30.

**Back-outs** (each reverts its commit; 53 pulls of `18506d3c4` and
`24171ceaa`, then `24171ceaa` alone):
- 1: over 2 of 60 crossings with a third add (of an experiment
  just cast: 14 of 100, 8 of 44; any add: 11 of 44).
- 2 and 3, together: hits on 9 or fewer in transitions over 34 / 43% at 80 /
  35% (34 / 43; 34 / 46).
- 4: over 23 Unbound Plague deaths in 53 pulls (23; 9 in 23).
- 5: melee slime time over 1.3 s a minute, 1.4 at 25N (1.3, 1.4 on
  `24171ceaa`).
- 6: over 4 tank or melee slime deaths in P3 in 23 pulls (4, and 0 in
  5 at 25N, on `24171ceaa`).
- 7: none, a bug under 375.

**Lane numbers:** place 14 and 9 yd, sharers 9 and 8 yd from the victim,
melee arc 75 and 85 degrees, carrier 10 yd, hold point 10 yd from the ooze
(15), push 2 s of slack, 1.5 once begun, the whole hold 120 s.

**Risks taken:** from the place's far side a cloud at its spawn (35 yd) is out
of reach until it moves; 376's 12 yd may still miss, since he stays where he
was forced.

**Navprobe:** (4364.6, 3225.6, 389.4) and eight points 9 yd round it are on
floor (the plan's probe). New: `ICC_PP_OOZE_SPAWN` corrected to (4380.4,
3206.6, 389.4), read from traces, between probed rings; it only aims melee and
the hold point, whose points derive on `OnPpFloor`. **Shared code:** none.
**Questions:** none.

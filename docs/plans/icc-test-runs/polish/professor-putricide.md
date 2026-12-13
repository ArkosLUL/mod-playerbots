# Polish log: Professor Putricide (25N, 25H)

Trace slug `professor-putricide`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-putricide`: the lower spire, Festergut and Rotface set done,
Festergut and Rotface despawned (a pull of theirs sends him to watch), his state
set back to not started so he resets attackable; dropped in his lab at (4356.6,
3185, 389.4); DC engages him on the main tank once he is attackable; the ICC
zone buff is off. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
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
  Tear Gas and he resumes 18-29 s after 80%; the heroic one casts two more
  experiments and he resumes 40-51 s after 80% (`--transition`). P3:
  Mutated Plague tank swaps, abomination gone, live adds stay. Berserk at
  10 min: on `f1cd37a61` 25N kills came at 9:07-9:47; on `852104884` four
  25N wipes met it at 7.5-34%.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s after
  the adhesive lands; its next adhesive lands 4.0 s later. The eruption (25N
  165.75k, 25H 243.75k) is split over every unit within 10 yd of the ooze,
  pets included (a pet takes a tenth of its share). A stacker's distance as
  the adhesive lands decides whether it shares (`--reach`, `3a80eba9f`):
  within 10 yd 96-99% hit, past 25 yd 16-20%. The adhesive is a 3 s channel
  whose target is picked at its end; with the raid on the ooze's spawn its
  first eruption comes about 0.4 s after that. Blink and Demonic Circle move
  a rooted victim but leave the root on.
- Divine Sacrifice (64205) has a 2 min cooldown: a paladin covers at most one
  eruption in 2 min, so no rule can ask for half the eruptions covered.
- Cloud: 8.05 yd/s against the kiter's 7, reaching it at 9.4 yd; unslowed
  catches come in 5-10 s whatever the route. Nitro Boosts (5 s, +150%) or
  Regurgitated Ooze (20 s, -50%) save a chase. Caught at s stacks, Expunged
  Gas hits the raid for the per-stack amount (25N 1.5k) times s(s+1)/2: at 6
  stacks about 7 die on 25N, at 7 about 13. The bloat's own ticks kill an
  unhealed kiter in 2-3 ticks: kiters died in 213 of 361 25N chases and 153
  of 195 25H on `852104884`, a median 6 s and 4 s in. After a catch, a bloat
  run out or a kiter's death the cloud re-picks a random player within about
  4 s, and each re-pick wants another spit.
- Rim box: a puddle's radius is 2.5 x scale + 1 yd, its scale growing 20%
  every 1.5 s; the abomination's reserve puddles at a wall and bomb gas (3 yd)
  box a kiter at the 36 yd rim, where a 10 yd leg can't reach clear floor.
  Slime Puddle costs 5.4-7.2k a second and does not slow.
- A bot preparing a cast runs no triggers until the cast ends: a kiter,
  rooted hunter or dealt paladin mid-cast reacts only once woken.
- Gate timing: an add spawns about 7.6 s after the experiment cast; adds
  (25N 2.11M, boss 54.4M) lived a median 24 s (ooze) and 28 s (cloud) on
  `f12edcb70`, dying 1-8 s before the next cast, at a raid rate of 74-142k a
  second. The push from 82% to 80% takes a median 13.5 s; he loses about
  1.3% during a 45 s hold. On `852104884` 25N spent a median 35 s a pull in
  gate state 1 and 11 s in state 2.
- Mutated Transformation hits all but the driver every 2 s while the
  abomination lives (25N 2.9k, 25H 4.4k). The abomination moves at 16 yd/s;
  a spit costs 45 energy, 12 eats. Nothing heals it: puddles wear it (25N
  0.9-1.6M a ride), killing it at 4:25-7:01 in 5 of 30 25N pulls on
  `852104884`. A new abomination starts at 0 energy, so the next cloud runs
  unslowed.
- Tanks: warlock bots soulstone them, and a soulstoned bot tank stands up
  0.2-0.6 s after dying; 25H main tanks first die at 0:58-1:30. Through
  `852104884` the riding tank exited at once at such a death (54 of 66
  exits), throwing its energy away; from round 15 it waits up to 3 s.
- Healers: never under 20% mana alive, casting 93-100% of their time, mostly
  group heals; moving about half the time under 80% raid health.
- Mutated Plague: removal heals him per stack whether by expiry or death.

### Status on the newest build (`852104884`, round 13's code)

Clean kills of 10, closest boss health; five healers, the video guide's
tactics, melee wearing Berserking (decision 135).

| Design | 25N | 25H |
|---|---|---|
| A | 0/10, closest 7.5% | 0/10, closest 79% |
| B | 0/10, closest 11% | 0/10, closest 79% |
| C | 0/10, closest 30% | 0/10, closest 79% |

25N median 7:10 (6:13 on `5d8570dba`), boss health median 46-67% per
design, P3 reached in 5 pulls, four wipes at the berserk; 25H median 2:56,
wipes at 79-88%. Deaths, 25N: his melee 213, Bloat 168, Eruption 150,
Expunged Gas 137 (12 of 30 pulls), Transformation 124, Mutated Slime 89.
25H: Eruption 290, Transformation 163, Expunged Gas 126 (8 pulls), his melee
123, Bloat 115, Slime Puddle 63, Unbound Plague 26.

### Open failures, ranked

Pulls missed by `--guide` on `852104884`, 25N + 25H:

1. **No add at a transition** 24 of 38 (25N A5 B6 C7, 25H A4 B1 C1):
   holds run to the 45 s cap, the add cycle leaving no window. Question 3.
2. **Gas cloud kited** 20 of 60 (25N A3 B5 C4, 25H A3 B4 C1), 23 catches
   above 2 stacks: 17 after a riding tank's exit at a soulstoned tank's death
   and 1 a spit 7.1 s late out of range (both round 15); 1 each a rim box
   between hard hazards (631_6 8:02), the abomination killed by puddles
   (631_17 5:37), a cloud left into P3 (631_19), two clouds draining the
   energy (631_29), a slow run out.
3. **First puddles at a wall** 13 (25N A4 B4 C1, 25H A1 B1 C2), **table
   side** 12 (25H A5 B3 C2, 25N C2), **green side** 9 (25N A3 B1 C3, 25H B1
   C1).
4. **Blink** 7 of 56, **Feign Death** 6 of 40, **Divine Sacrifice** 6,
   **P3 counterclockwise** 5 of 5, **smallest puddle** 4, **plague holders
   healed** 3 of 5, **ride** 2 (iccn1: the abomination died to puddles),
   **pets** 2.
5. Deaths besides the kites: kiters to their own ticks (question 1), the
   abomination to puddles (question 2), his melee (25N 213, 25H 123), his
   opening swing killing a melee at 0:02 in 7 pulls (not root-caused).

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1 | Stack, plague and kite walks take over a same-priority booking | holds |
| 1 | Spit only on a cloud chasing above 2 stacks, never under Tear Gas | holds |
| 2 | One loose ranged group, hunters behind it at 22 yd | holds on reach |
| 3 | With no spot clear, move the spot only for 2 yd more clearance | holds |
| 5 | An ooze spit from 45 only once every cloud's slow covers its chase | holds |
| 7 | Stackers stay where they stand until the ooze dies (`pp.stay`) | holds on 25N; costs reach |
| 8 | A staying healer keeps heal reach of the player he hits | holds on its measure |
| guide | The video guide (decision 62) | 25N 8 clean kills on `f1cd37a61`; table side, green side, Hand, receivers pass; the gate fails most pulls |
| 10 | Covers, holder heals, soulstones, wall opening and reserve, wall spots, P3 wait, pets, Nitro budget, victim blink | regressed 25N 8 clean to 0 via the Nitro budget and the boss as a kite hazard (backed out in 11); wall drag and pets hold |
| 11 | Back out round 10's kite changes; every dodger clears a re-picking cloud; Divine Sacrifice dealt on the adhesive cast; the holder's stand re-aimed until he reaches the spot | partly: Expunged Gas 18.4 to 11.3 a 25N pull; re-pick catches 1; first puddles 25 to 9 |
| 12 | Divine Sacrifice off the adhesive's channel slot; kiters, feigners and blinkers woken out of a preparing cast; kite legs through a puddle to a clear end before turning back; kite walks forced, Nitro after the walk; reader: puddle twins up to 5 s | Divine Sacrifice 33 to 0 pulls, Nitro 17 to 0, smallest puddle 19 to 2, Feign Death 10 to 5: hold; kite legs failed (48 to 47 pulls, 25N catches 42/280 to 52/282) |
| 13 | Kite legs wade through puddles and bomb gas before turning back; the gate's lead from the last add's kill rate; reader: kite legs turned back per chase | kite legs hold on two builds (turned back 5+ 25N 54 to 2 and 4, 25H 27 to 0 and 0); gate partly (23 of 36, then 24 of 38) |
| 14 | None: stuck | - |
| 15 | A riding tank waits up to 3 s on a dead tank's pending soulstone or resurrection before exiting; a driver holding a spit drives at a chasing cloud past 45 yd or out of sight (`close`); reader: `--abom` names the tank death an exit followed and its rise | pending |

### Rejected

- Waiting a booking out; spitting on any cloud once up; snares on the adds
  (set -362); Hand of Freedom on the kiter (nothing slows it).
- Rings round the spot at 12 and 22 yd (replaced in round 2).
- Stacking during the adhesive's 3 s cast: no victim until it ends.
- A smarter kite leg against an unslowed cloud: caught as fast in the sim
  (rounds 4, 13).
- Releasing a far staying healer to its slot (round 8).
- Fury warriors and ferals as sharers: taunts need Defensive Stance or Bear
  Form (round guide).
- Dotting the green ooze at a transition before the Variables (round guide).
- Nitro only with the cloud within 15 yd, and on stack walks of 15 yd or
  more (round 10): 85 of 199 25N kiters reached the bloat on cooldown, and a
  use at 15 yd comes too late to open the gap.
- The boss as a kite hazard (round 10): kiters at the wall turned back into
  the cloud (24 25N chases with him within 12 yd, 14 caught).
- Spitting past 45 yd (round 13): 3 unspat chases out of range, 1 caught;
  round 15 drives into range instead.

### The user's answers in force

- ICC zone buff off in every row (decision 1); 25n and 25h first, then the
  10n and 10h checks; two tanks and five healers at 25, two and two at 10
  (decisions 7, 61).
- One loose ranged group on one side, hunters behind (decision 9).
- The loop runs without asking (decision 12).
- Stackers stay on the ooze's target until it dies, at every difficulty
  (decision 38), kept despite the lower `--reach` hit.
- The video guide's tactics (decision 62): the abomination ridden all of
  P1-P2 at every difficulty.
- Raid covers in Putricide's own code, no shared cover change (74);
  soulstones behind a setting (75), which stays off (132); Mutated Plague
  holders healed first, the shared pick unchanged (76); the rooted victim
  blinks toward its stack (108, 130); the first puddles at a wall kept as
  the abomination's reserve (109); pets on the stack once they share (110);
  Nitro Boosts on the runs that decide deaths (114), the kites; P3 far from
  the table, P1-P2 dragged along the walls (122). Decision 107's skips stay.
- Every mechanic polished until done in every pull it applies to, worst
  first (127, 131).
- The stuck rule is waived for the kites; rounds keep polishing them
  (decision 165).
- No done call.

### Open questions

1. **Heal the kiter first?** Kiters died in 213 of 361 25N chases and 153 of
   195 25H, healed a median 30% and 12% of their health pool during the
   chase (survivors 70% and 92%) though a healer stood in reach 56% and 83%
   of the time; each death re-picks the cloud and wants another spit.
   Recommended: yes, like decision 76's holders: from the bloat's landing a
   healer bot in reach heals the kiter while fewer than 2 direct heals are on
   it, at every difficulty. Answered: plan decision 180, to build.
2. **Heal the abomination?** Nothing heals it, and puddles killed it at
   4:25-7:01 in 5 of 30 25N pulls (one catch 1 s later, 13 dead; iccn1's ride
   check failed). Recommended: one healer bot heals it under 50%; the
   alternative is the driver leaving puddles under 30%, which starves the
   spits. Answered: plan decision 181, the driver stays out of puddles
   except one it is eating, no healer on it.
3. **The gate on normal?** The add cycle leaves no window: holds run to the
   45 s cap and 24 of 38 pulls reach 80% or 35% with an add up. On 25N a
   transition with an add up lost a median 0 in its first 50 s against 1
   for a clean one (Tear Gas stuns the adds), while the hold costs a median
   11 s with no add up and four 25N wipes met the berserk. Recommended: hold
   only on heroic, where the transition casts two more experiments, and the
   check reads heroic only; otherwise keep it, the check failing.
   Answered: plan decision 182, to build.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull, and every `--guide`
check passing in every pull it applies to; then the 10n and 10h checks.

## Round 15 (build `852104884`, round 13's code)

**Read:** window reports `w150-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide`, `--chases`, `--abom` and `--transition` over all
60 pulls; per exit the tank death before it and that tank's health after;
the abomination's health, damage taken and heals per ride; kiters' heals and
healer reach per chase; gate state time per 25N pull; the Blink failures;
631_9's late spit; 631_6's boxed chase (scratch).

**Deaths by mechanic:** see Status. 25N, first death a median: Bloat 1:34
(29 of 30 pulls), Transformation 3:18, Eruption 3:53, Mutated Slime 4:45,
his melee 5:32 (every pull), Expunged Gas 5:54 (12 pulls); four wipes at the
berserk (iccn2, iccn13, iccn22, iccn21). 25H: Unbound Plague 1:01, Eruption
1:08, Bloat 1:26, Expunged Gas 1:55 (8 pulls), his melee 2:01; wipes at
79-88% after 1:57-4:13.

**Stop rules:** 0 of 10 clean everywhere. The kites' stuck rule is waived
(decision 165); no other failure was picked three rounds.

**Verdict on round 13 (a second build):** kite legs hold: chases turned back
5+ times 25N 4 (1 caught), 25H 0. Catches above 2 stacks 25N 16 of 333 to
14 of 361, 25H 7 of 200 to 9 of 195; Expunged Gas 138 to 137 and 77 to 126.
Gate partly: 23 of 36 to 24 of 38. Nitro passes every pull; Divine Sacrifice
7 to 6.

**Picked, worst first:**

1. The gate, 24 of 38. Root cause unchanged: adds die 1-8 s before the next
   cast and the push needs 4-15 s, so holds meet the cap. Any fix changes
   the tactic: question 3.
2. Kites, 20 pulls. Of 66 exits, 54 came 0.0-0.3 s after a tank died with a
   soulstone and stood up 0.2-0.6 s later: 631_33 (icch2) Ichcaa dead
   1:42.708 (Soulstone Resurrection removed), the rider Ichcab exits
   1:42.906 at 100 energy, Ichcaa back 1:43.139 and takes the boss 1:43.613,
   Ichcab bloated 1:43.878 with no abomination, caught at 7, 21 dead. 17 of
   the 23 catches (164 dead) followed such an exit: icch1, 2, 5, 8 (2), 16,
   28, 30; iccn5, 8, 9, 20, 23, 28 (2), 30. Cause: `RiderExits`
   (`PutricideAbomination.cpp`) counts tanks off `MembersOnMap`, which
   drops the dead, so a tank lying dead for 0.4 s reads as none. Fix:
   `UpdateRising` keeps each dead tank with `PLAYER_SELF_RES_SPELL` or a
   resurrection request and when it was first seen; `RiderExits` waits while
   one is under 3 s old (a human may take a moment to accept). One code
   path; a tank that stays dead still gets its exit. Review: `RiderExits`
   reads the dead tanks live too, a death the 200 ms duty refresh has not
   seen yet counting as rising: 59 of the 64 exits at a tank death came
   under 200 ms after it.
3. Kites, the late spit. 631_9 (iccn11) 3:01.908: the driver drew the
   reserve and slashed with 93-100 energy while the cloud chased 46-58 yd
   off; `GetPpAbomPlan` spits only within 45 yd and in sight, else falls
   through to eating or slashing, so it spat at 3:09.020 and the catch
   killed 17. Fix:
   with the spit off cooldown and 45 energy, a cloud it would spit on that
   is farther or out of sight makes it drive at the cloud (`close`) until
   the spit is in range.

**Not fixed:** 631_6 (iccn6) 8:02.578, a kiter boxed at the rim between
hard hazards (Malleable Goo cast 8:02.061 and 8:02.885) turned back 12
times and was caught, 18 dead; one pull, more cases needed. Blink 7: in
631_54 0:52.775 the stackers' centre stood 20.4 yd off while the mage
finished a Fireball, under 20 yd 1 s later; the other six not root-caused.
First puddles, table side, green side, Feign Death, Divine Sacrifice, P3
route: not read this round.

**Shared code:** none. Reader: `--abom` names the tank death up to 2 s
before an exit and its rise within 5 s (`tank_rises`), tested.

**Next window should show:** `--abom` exits right after a tank death that
stood up within 1 s gone (54 of 66 on `852104884`), fewer rides ending
`exit`; `close` notes before spits on far clouds; catches above 2 stacks
well under 23, Expunged Gas well under 137 (25N) and 126 (25H), the kite
check failing well under 20 pulls; first rides and Nitro still passing.

**Questions:** the three in State: heal the kiter first (yes), heal the
abomination (yes, under 50%), the gate on heroic only (yes). Answered: plan
decisions 180-182.

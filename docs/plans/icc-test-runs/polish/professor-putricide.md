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
  10 min: on `f1cd37a61` 25N kills came at 9:07-9:47 and half its wipes ran
  past 10:00.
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
  stacks about 7 die on 25N, at 7 about 13. On 25H the bloat's own ticks
  (1.9k a stack) kill most kiters. After a catch or a bloat run out the cloud
  re-picks a random player within about 4 s.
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
  1.3% during a 45 s hold; while a cloud lives about 40% of the damage
  dealers' time goes to him or the brake.
- Mutated Transformation hits all but the driver every 2 s while the
  abomination lives (25N 2.9k, 25H 4.4k). The abomination moves at 16 yd/s;
  a spit costs 45 energy, 12 eats. When a tank dies (first a median 5:20 on
  25N, 2:14 on 25H on `5d8570dba`) the ride ends: the riding tank gets off
  to pick him up, or was the one who died. A new abomination starts at 0
  energy, so the next cloud runs unslowed.
- Healers: never under 20% mana alive, casting 93-100% of their time, mostly
  group heals; moving about half the time under 80% raid health.
- Mutated Plague: removal heals him per stack whether by expiry or death.

### Status on the newest build (`5d8570dba`)

Clean kills of 10, closest boss health; five healers, the video guide's
tactics, melee wearing Berserking (decision 135).

| Design | 25N | 25H |
|---|---|---|
| A | 0/10, closest 12% | 0/10, closest 79% |
| B | 0/10, closest 50% | 0/10, closest 79% |
| C | 0/10, closest 11% | 0/10, closest 78% |

25N median 6:13 (6:36 on `f12edcb70`), boss health median 60-61%, P3
reached in 4 pulls; 25H 2:45 (2:35), wipes at 78-87%, 7 pulls past 80%.
Deaths, 25N: his melee 179, Eruption 153, Bloat 149, Expunged Gas 138 (13
of 30 pulls, 4.6 a pull; 14.4 on `f12edcb70`), Transformation 132, Mutated
Slime 93, Malleable Goo 59. 25H: Eruption 265, Transformation 191, his melee
144, Bloat 125, Slime Puddle 78, Expunged Gas 77 (7 pulls; 261), Unbound
Plague 27.

### Open failures, ranked

Pulls missed by `--guide` on `5d8570dba`, 25N + 25H:

1. **No add at a transition** 23 of 36 (25N A7 B5 C6 of 29, 25H A2 B1 C2
   of 7): 34 holds ran to the 45 s cap, the add cycle leaving no window;
   the 2 that pushed early passed. Round 13.
2. **Gas cloud kited** 22 of 60 (25N A5 B6 C4, 25H A1 B4 C2): 25N 16 of
   333 chases caught above 2 stacks, 25H 7 of 200. 17 of the 23 catches
   came after the ride ended, 15 at a tank death; 1 a rim box with the
   abomination up (631_29, 23 dead). **Stuck** (rounds 11-13).
3. **First puddles at a wall** 17 (25N A3 B4 C2, 25H A3 B3 C2), **table
   side** 10 (25H A1 B3 C4, 25N A1 B1), **green side** 9 (25N A3 B1 C4, 25H
   C1).
4. **Divine Sacrifice** 7 (25N A2 B1 C2, 25H C2; 0 on `f12edcb70`).
5. **Feign Death** 5 of 42, **P3 counterclockwise** 4 of 4 (from spot 30,
   few moves counterclockwise), **smallest puddle** 3, **Blink** 3 of 56,
   **plague holders healed** 2 of 4, **ride** 2, **P3 far from the table**
   1 of 4.
6. Deaths besides the kites: Eruption 418, his melee 323, Transformation
   323, Bloat 274 (kiters escaping the cloud die before the chase ends in
   187 of 333 25N chases and 162 of 200 25H, 149 and 125 of them to their
   own ticks). Tank deaths end the ride behind most catches. His opening
   swing kills the feral druid at 2.6-2.9 s in 7 pulls (6 25H), not
   root-caused.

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
| 13 | Kite legs wade through puddles and bomb gas before turning back; the gate's lead from the last add's kill rate; reader: kite legs turned back per chase | kite legs hold: turned back 5+ 25N 54 to 2, 25H 27 to 0, kite pulls 47 to 22; gate partly: 31 of 40 to 23 of 36, 2 early pushes |
| 14 | None: stuck | - |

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
- Spitting past 45 yd (round 13): 3 unspat chases out of range, 1 caught.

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
- No stuck waiver: decision 54 set the heroic transition ride, which rounds
  9-13 misread as exempting Expunged Gas from the stuck rule.
- No done call.

### Open questions

- A waiver of the stuck rule for the kites, as decision 51 gave Council
  (while each round's fix holds for its own cause). Answered: plan
  decision 165 waives it for the kites, rounds keep polishing them. Round 12's kite legs failed (48
  to 47 pulls), which under decision 51's form would have ended the rounds,
  but round 13's wade replaced them and held (47 to 22); rounds 11 and 13
  held for their own cause, and the catches left start at tank deaths,
  which no round has touched.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull, and every `--guide`
check passing in every pull it applies to; then the 10n and 10h checks.

## Round 14 (build `5d8570dba`)

**Read:** window reports `w149-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide` and `--chases` over all 60 pulls; for each catch
above 2 stacks the rides, drivers and tank deaths round it; Slime Puddle
and Bloat deaths by whether the victim held a bloat; kite legs by branch
(scratch).

**Deaths by mechanic:** see Status. 25N: Expunged Gas in 13 of 30 pulls
(25 before), the worst catches 631_10 5:27 and 631_29 2:56 (23 dead each),
631_1 2:38 (20); his melee, Eruption, Bloat and Transformation spread over
every pull; 22 of 93 Mutated Slime deaths were kiters. 25H: first deaths to
Eruption, Transformation and Unbound Plague at 0:38-1:30, wipes at 1:40-4:01;
15 of 78 Slime Puddle deaths were kiters. His opening swing killed a melee
in 8 pulls: the feral druid at 2.6-2.9 s from full health (25H 50-59k,
631_31, 631_35, 631_42, 631_48, 631_50, 631_59; 25N 631_16, 45k) with
`feral charge - cat` vetoed by `icc opener hold`, and 631_41's warrior at
6.4 s (86k). Not root-caused.

**Stop rules:** 0 of 10 clean everywhere. The kites were picked in rounds
11, 12 and 13 and still fail 22 pulls: **stuck**, so no change this round.
State's waiver came from decision 54, the heroic transition ride, not a
stuck waiver; a waiver in decision 51's form is queued to the user.

**Verdict on round 13:**

- Kite legs (wade): hold for their cause. Chases turned back 5+ times 25N
  54 to 2, 25H 27 to 0; legs `wade` 174 and 80, `back` 69 and 36. Catches
  above 2 stacks 25N 52 of 282 to 16 of 333, 25H 24 of 195 to 7 of 200;
  kite pulls 25N A9 B7 C9 to A5 B6 C4, 25H A8 B7 C7 to A1 B4 C2; Expunged
  Gas 433 to 138 and 261 to 77. Costs watched: Bloat deaths 25N 77 to 149
  (kiters now escape the cloud but die before the chase ends, 187 of 333
  chases), Mutated Slime 26 to 93 (22 kiters), 25H Slime Puddle 61 to 78
  (15 kiters).
- Gate lead: partly. No add at a transition 31 of 40 to 23 of 36 (25N A8
  B6 C8 to A7 B5 C6, 25H A3 B4 C2 to A2 B1 C2). 2 holds pushed before the
  cap (iccn21 19.9 s, iccn27 17.3 s), both clean, as the replay's 6 of 46
  foresaw; the other 34 met the 45 s cap.
- Nitro on kites passes every pull; Divine Sacrifice 0 to 7 (one build:
  watched).

**Tried on the kites:** round 11 kept every dodger 15 yd off a re-picking
cloud (re-pick catches to 1, held) and backed out round 10's Nitro budget
and boss hazard; round 12 woke kiters from casts and pressed Nitro once the
forced walk was accepted (17 pulls to 0), both held, but its forward legs
through a puddle to a clear end failed (48 to 47 pulls); round 13 waded
into puddles and bomb gas before turning back (held, 47 to 22).

**What remains:** 23 catches, 216 dead. 17 came after the ride ended (153
dead): 15 at a tank death, its rider exiting to pick him up or dying, 2
with the driver lost. 631_1: main tank dead 2:25.203, exit 2:25.401, bloat
2:38.462 caught 4.9 s later at 8 stacks, 20 dead. 631_10: main tank dead
5:26.892, the bloat on the dismounted tank 4.2 yd from the cloud, caught at
10 stacks 2.0 s later, 23 dead. 25H 631_34, 631_44, 631_52, 631_58 the
same at 1:22-1:59. A new abomination starts at 0 energy (631_23 4:32,
631_8 6:55). The rest: 631_29 2:56.900, a bear tank bloated at the west
rim (x 4322) 19.3 yd off the cloud, `wall` legs of 2-4 yd, caught at 10
stacks after 2.0 s, 23 dead (the rim box); 631_20 5:28 spat at +2.7 s from
36 energy, turned back 6, 15 dead; 631_6 in P3; 631_41 under 45 energy;
631_12 and 631_18 killed nobody. First tank death 25N median 5:20
(2:25-10:00), 25H 2:14 (1:22-3:36). With the waiver, the next kite round
starts at those tank deaths.

**Not picked (stuck):** the gate 23, first puddles 17, table side 10,
green side 9, Divine Sacrifice 7, Feign Death 5, P3 route 4, smallest
puddle 3, Blink 3, plague holders 2, ride 2, P3 far from the table 1.

**Shared code:** none; docs only.

**Next window should show:** nothing new; the code is `5d8570dba`'s.

**Questions:** the queued kite waiver (Open questions).

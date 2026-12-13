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
  10 min (25N kills at 9:07-9:47 on `f1cd37a61`).
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s after
  the adhesive lands; its next adhesive lands 4.0 s later. An adhesive
  landing within the ooze's reach erupts in the same tick. The eruption (25N
  165.75k, 25H 243.75k) is split over every unit within 10 yd of the ooze,
  pets included (a pet takes a tenth of its share). A stacker's distance as
  the adhesive lands decides whether it shares (`--reach`, `3a80eba9f`):
  within 10 yd 96-99% hit, past 25 yd 16-20%. The adhesive is a 3 s channel
  whose target is picked at its end; with the raid on the ooze's spawn its
  first eruption comes about 0.4 s after that. Blink and Demonic Circle move
  a rooted victim but leave the root on. Hand of Protection blocks Feign
  Death.
- Divine Sacrifice (64205) has a 2 min cooldown: a paladin covers at most one
  eruption in 2 min, so no rule can ask for half the eruptions covered.
- Cloud: 8.05 yd/s against the kiter's 7, reaching it at 9.4 yd; unslowed
  catches come in 5-10 s whatever the route. Nitro Boosts (5 s, +150%) or
  Regurgitated Ooze (20 s, -50%) save a chase. Caught at s stacks, Expunged
  Gas hits the raid for the per-stack amount (25N 1.5k) times s(s+1)/2: at 6
  stacks about 7 die on 25N, at 7 about 13 (the bloat ticks every 2 s from
  10 stacks). The bloat's own ticks kill an unhealed kiter in 2-3 ticks:
  kiters died in 224 of 362 25N chases and 154 of 191 25H on `347e9b710`.
  On an unslowed cloud that death is the cheap end: healed, the kiter lives
  to the catch (`ab30657c7`: 25N catches 10 to 24, 13 caught kiters had
  taken more bloat than their health). Ice Block roots a mage kiter and the
  touch still sets off Expunged Gas. After a catch, a bloat run out or a
  kiter's death the cloud re-picks a random player within about 4 s, and
  each re-pick wants another spit.
- Rim box: a puddle's radius is 2.5 x scale + 1 yd, its scale growing 20%
  every 1.5 s; the abomination's reserve puddles at a wall and bomb gas (3 yd)
  box a kiter at the 36 yd rim, where a 10 yd leg can't reach clear floor.
  Slime Puddle costs 5.4-7.2k a second and does not slow.
- A bot preparing a cast runs no triggers until the cast ends: a kiter,
  rooted hunter or dealt paladin mid-cast reacts only once woken. The engine
  cuts a preparing single-target heal on a full-health target.
- Gate timing (heroic only from round 16): an add spawns about 7.6 s after
  the experiment cast and lived a median 24 s (ooze) and 28 s (cloud) on
  `f12edcb70` (25N 2.11M), dying 1-8 s before the next cast; the push from
  82% to 80% takes a median 13.5 s; he loses about 1.3% in a 45 s hold.
- Mutated Transformation hits all but the driver every 2 s while the
  abomination lives (25N 2.9k, 25H 4.4k). The abomination moves at 16 yd/s;
  a spit costs 45 energy, 12 eats. Nothing heals it. Off-meal puddle damage
  32% on `347e9b710`, 29% (25N) and 24% (25H) on `ab30657c7`, now mostly
  the opening pair's other puddle while drawing the reserve: the pair's
  centres lie 0-18 yd apart, one up to 40 yd out, past the 36 yd disk the
  clear-spot search keeps to, so the driver sits at that one's centre; the
  draw flips to the bigger twin each refresh. A new abomination starts at 0
  energy, so the next cloud runs unslowed.
- Tanks: warlock bots soulstone them, and a soulstoned bot tank stands up
  0.2-0.6 s after dying; 25H main tanks first die at 0:58-1:30. From round
  15 a riding tank waits up to 3 s on such a rise before exiting.
- Healers: never under 20% mana alive, casting 93-100% of their time, mostly
  group heals; moving about half the time under 80% raid health.
- Mutated Plague: removal heals him per stack whether by expiry or death.

### Status on the newest build (`ab30657c7`, round 16's code)

Clean kills of 10, closest boss health; five healers, the video guide's
tactics, melee wearing Berserking (decision 135).

| Design | 25N | 25H |
|---|---|---|
| A | 0/10, closest 27% | 0/10, closest 79% |
| B | 0/10, closest 42% | 0/10, closest 79% |
| C | 0/10, closest 35% | 0/10, closest 79% |

25N median 6:30 (6:58 on `347e9b710`), boss health median 49-63% per
design, P3 reached in 4 pulls; 25H median 2:41, boss health median 80-81%.
Deaths, 25N: Expunged Gas 259 (22 of 30 pulls; 62), his melee 171,
Eruption 145, Transformation 117, Mutated Slime 99, Bloat 97 (168). 25H:
Eruption 279, Transformation 197, his melee 163, Expunged Gas 89 (9 pulls),
Slime Puddle 87, Bloat 73, Unbound Plague 22, Adhesive 20.

### Open failures, ranked

Pulls missed by `--guide` on `ab30657c7` (round 17's reader), 25N + 25H:

1. **Gas cloud kited** 33 of 60 (25N A9 B9 C5, 25H A3 B6 C1): round 16's
   heals carried unslowed kiters to the catch and 3 Ice Blocks rooted one
   (both fixed in round 17); 6 25N catches within 3.4 s of a landing 6-24
   yd off the cloud, not read.
2. **Kiters healed** 55 of 60 on the slowed-cloud rule: 121 of 274 slowed
   25N chases and 84 of 127 25H end in the kiter's death. Not read.
3. **Abomination out of puddles** 48 of 60: the reserve twin while drawing
   (fight model). Not fixed: spots past 36 yd need navprobe.
4. **No add at a transition** on heroic 10 of 10. Not read.
5. **First puddles at a wall** 11, **table side** 8, **green side** 8,
   **ride** 8, **P3 counterclockwise** 4 of 4, **smallest puddle** 3,
   **Divine Sacrifice** 2, **Blink** 2, **Feign Death** 1, **P3 covers** 1,
   **plague holders healed** 1, **receivers** 1. Not read.
6. Deaths besides: his melee (25N 171, 25H 163), Transformation (117,
   197), eruptions (145, 279); his opening swing killing a melee at
   0:02-0:05 in 7 25N pulls (not root-caused).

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
| 10 | Covers, holder heals, soulstones, wall opening and reserve, wall spots, P3 wait, pets, Nitro budget, victim blink | regressed 25N 8 clean to 0 via the Nitro budget and the boss as a kite hazard (backed out in 11); the rest hold |
| 11 | Back out round 10's kite changes; dodgers clear a re-picking cloud; Divine Sacrifice dealt on the adhesive cast; the holder's stand re-aimed | partly: Expunged Gas 18.4 to 11.3 a 25N pull, first puddles 25 to 9 |
| 12 | Divine Sacrifice off the adhesive's channel; casts woken; kite legs through a puddle to a clear end; kite walks forced, Nitro after | Sacrifice, Nitro, smallest puddle, Feign Death hold; kite legs failed (replaced in 13) |
| 13 | Kite legs wade through puddles and gas before turning back; the gate's lead from the add kill rate | kite legs hold (turned back 5+ 25N 54 to 2-4); gate partly |
| 14 | None: stuck | - |
| 15 | A riding tank waits up to 3 s on a dead tank's pending rise before exiting; a driver holding a spit drives at a far cloud (`close`) | holds: exits at a rising tank 54 of 66 to 0, catches 23 to 19, Expunged Gas 137 to 62 (25N) and 126 to 59 (25H) |
| 16 | Kiters healed first; the driver out of every puddle but its meal (`leave`); the gate on heroic only; the class Hand of Protection blocked; Blink turned off a covered landing | kiter heals regressed 25N: catches 10 to 24, Expunged Gas 62 to 259 (narrowed in 17); driver slashing and idle off-meal 15% to 6%, drawing 10% to 17%; no normal gate; Feign Death 5 to 1, Blink 5 to 2: hold |
| 17 | Heal first only on a slowed cloud's kiter, at most half the other healers on it; the class Ice Block blocked for a kiter; reader: `--chases` marks heals first and Ice Block, the kiter check counts deaths under a slowed cloud | pending |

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
- Nitro only within 15 yd of the cloud or on long stack walks (round 10):
  kiters reached the bloat on cooldown, and 15 yd is too late.
- The boss as a kite hazard (round 10): kiters at the wall turned back into
  the cloud (24 25N chases with him within 12 yd, 14 caught).
- Spitting past 45 yd (round 13): round 15 drives into range instead.
- A healer on the abomination (decision 181 keeps it out of puddles
  instead).
- Healing every bloated kiter first (round 16): an unslowed one only lives
  to the catch.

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
- From the bloat's landing a healer bot in reach heals the kiter while
  fewer than 2 direct heals are on it, at every difficulty (180). Round 17
  narrows it to a slowed cloud's kiter and half the other healers (open
  question).
- The driver stays out of slime puddles except one it is eating for
  energy; no healer on it (181).
- The hold before each transition and its check run on heroic only (182).
- No done call.

### Open questions

1. **Decision 180 as narrowed in round 17?** Heal first only the kiter of
   a cloud carrying Regurgitated Ooze, and never more than half the other
   living healers on one kiter (at 10-man 1 of 2, never the last one).
   Recommend yes: an unslowed kiter healed only lives to the catch (fight
   model), slowed chases keep the gain (25N kiter deaths 197 to 129); at
   10-man the literal rule can put both healers on a kiter for a 20 s chase.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull, and every `--guide`
check passing in every pull it applies to; then the 10n and 10h checks.

## Round 17 (build `ab30657c7`, round 16's code)

**Read:** window reports `w152-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide` over all 60 pulls; per chase on `347e9b710` and
`ab30657c7` the end, the slow, the abomination, the gap at the landing, the
kiter's bloat damage, heals and `pp.healfirst`, immunities; the
abomination's Slime Puddle damage by duty and source puddle (scratch).

**Deaths by mechanic:** see Status. 25N wipes mostly end in one Expunged
Gas burst of 9-23 deaths (median first death 5:06), 25H in eruptions.

**Stop rules:** 0 of 10 clean everywhere. Kites waived (decision 165); no
other failure picked three rounds.

**Verdict on round 16:** see Fixes. Heal first named kiters in 255 of 274
slowed 25N chases and 32 of 48 unslowed; kiter deaths in slowed chases 197
to 129 (25N), Bloat deaths 168 to 97 (25N) and 109 to 73 (25H). The
driver's `leave` and slash spots hold; drawing the reserve does not.

**Picked, worst first:**

1. The Expunged Gas regression (kite check 33 of 60 pulls, was 18). 25N
   catches 10 to 24 (25H 10 to 10): early ones (under 4 s) 3 to 6, late
   ones 7 to 18, 15 of those from gaps of 30+ yd. Unslowed chases were
   caught 6 of 38 on `347e9b710`, 16 of 48 on `ab30657c7`. 21 of 24 caught
   kiters had a healer putting them first; 13 had taken bloat damage past
   their health. Example: 631_22 (iccn22) Icnwag 2:34.977, abomination at
   27 energy, no spit; ticks of 10.2k, 10.5k, 8.1k, 6.9k (35.7k on 26.4k
   health) healed through by Riptide, Holy Shock, Greater Heal, Holy
   Light; caught 2:43.168 at 6 stacks, 16 died; unhealed it dies at the
   third tick, 2:40.969. Cause: decision 180 as built,
   `HealFirstCandidates` taking every cloud's victim. Not the Hand of
   Protection block (1 of 64 chases with its hand on the kiter caught on
   `347e9b710`, at 4 stacks), not the driver's spots (spit share 96-97% of
   chases with the abomination on both builds), not Blink (mages rooted by an
   ooze only). Fix (`PutricideHeals.cpp:35`, `:82`): a kiter is a candidate only
   while its cloud carries Regurgitated Ooze.
2. Ice Block on a kiter: 631_20 (iccn20) Icnuat 3:28.685, slowed, Nitro,
   at 24% casts the class `ice block` (`GenericMageStrategy.cpp:146`,
   critical health) at 3:34.764, the kite walk refused (`blocked`) from
   then, caught 3:38.505 at 6 stacks, 11 died, the mage unhurt. 5 of 22
   chases with an Ice Block on both builds were caught. Fix: `icc putricide
   kiter ice block` blocks it while `IsPpKiter`
   (`PutricideDefinition.cpp:123`).
3. The 10-man reviewer note: `HEALS_ENOUGH` 2 lets both 10-man healers
   take one kiter for a 20 s slowed chase. Fix (`PutricideHeals.cpp:41`,
   `:109`): on a kiter, fewer than half the living healers but the kiter
   (rounded down, at most 2): 25-man 2 as before, 10-man 1, none when the
   kiter is one of two healers or one healer is left. Holders keep 2.

Fixes 1 and 3 narrow decision 180: Open questions.

**Not fixed:** the abomination drawing its reserve inside the twin (fight
model; a spot past the 36 yd disk wants navprobe); slowed-chase kiter
deaths (121 of 274 25N); the 6 early 25N catches; the heroic gate 10 of
10; green side, wall puddles, table side, ride, P3 route, opening swing.

**Shared code:** none. Reader: `--chases` marks `healed first` and `ice
block` per chase; `kiters healed` counts deaths with a spit on the cloud
in the 20 s before, the rest apart; tested.

**Next window should show:** `--chases` no `healed first` on an unslowed
chase (25N 32 of 48) and no `ice block`; 25N catches above 2 stacks back
toward 10 (24) and Expunged Gas well under 259; kiter deaths under a
slowed cloud no worse than 121 of 274 (25N) and 84 of 127 (25H); Bloat
deaths up a little from 97 (25N), the unslowed kiters dying again.

**Questions:** decision 180 as narrowed (State).

Answered: decision 180 as narrowed, plan decision 199 (yes).

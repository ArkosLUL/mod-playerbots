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
  stacks about 7 die on 25N, at 7 about 13. The bloat's own ticks kill an
  unhealed kiter in 2-3 ticks: kiters died in 224 of 362 25N chases and 154
  of 191 25H on `347e9b710`. After a catch, a bloat run out or a kiter's
  death the cloud re-picks a random player within about 4 s, and each
  re-pick wants another spit.
- Rim box: a puddle's radius is 2.5 x scale + 1 yd, its scale growing 20%
  every 1.5 s; the abomination's reserve puddles at a wall and bomb gas (3 yd)
  box a kiter at the 36 yd rim, where a 10 yd leg can't reach clear floor.
  Slime Puddle costs 5.4-7.2k a second and does not slow.
- A bot preparing a cast runs no triggers until the cast ends: a kiter,
  rooted hunter or dealt paladin mid-cast reacts only once woken. The engine
  cuts a preparing single-target heal on a full-health target.
- Gate timing: an add spawns about 7.6 s after the experiment cast; adds
  (25N 2.11M, boss 54.4M) lived a median 24 s (ooze) and 28 s (cloud) on
  `f12edcb70`, dying 1-8 s before the next cast, at a raid rate of 74-142k a
  second. The push from 82% to 80% takes a median 13.5 s; he loses about
  1.3% during a 45 s hold. From round 16 the gate holds on heroic only.
- Mutated Transformation hits all but the driver every 2 s while the
  abomination lives (25N 2.9k, 25H 4.4k). The abomination moves at 16 yd/s;
  a spit costs 45 energy, 12 eats. Nothing heals it. On `347e9b710` a median
  30% (17-54%) of its Slime Puddle damage came from puddles it wasn't
  eating, and it died in 9 of 60 pulls (iccn3, 13, 17, 23; icch8, 10, 19,
  23, 26). A new abomination starts at 0 energy, so the next cloud runs
  unslowed.
- Tanks: warlock bots soulstone them, and a soulstoned bot tank stands up
  0.2-0.6 s after dying; 25H main tanks first die at 0:58-1:30. From round
  15 a riding tank waits up to 3 s on such a rise before exiting.
- Healers: never under 20% mana alive, casting 93-100% of their time, mostly
  group heals; moving about half the time under 80% raid health.
- Mutated Plague: removal heals him per stack whether by expiry or death.

### Status on the newest build (`347e9b710`, round 15's code)

Clean kills of 10, closest boss health; five healers, the video guide's
tactics, melee wearing Berserking (decision 135).

| Design | 25N | 25H |
|---|---|---|
| A | 0/10, closest 3.6% | 0/10, closest 79% |
| B | 0/10, closest 47% | 0/10, closest 79% |
| C | 0/10, closest 18% | 0/10, closest 79% |

25N median 6:58 (7:10 on `852104884`), boss health median 52-60% per
design, P3 reached in 3 pulls; 25H median 2:50, boss health median 80-84%.
Deaths, 25N: his melee 214, Transformation 169, Bloat 168, Eruption 161,
Mutated Slime 94, Expunged Gas 62 (7 of 30 pulls). 25H: Eruption 263,
Transformation 225, his melee 174, Bloat 109, Expunged Gas 59 (8 pulls),
Slime Puddle 54, Adhesive 30, Unbound Plague 21.

### Open failures, ranked

Pulls missed by `--guide` on `347e9b710` (round 16's reader), 25N + 25H:

1. **Kiters healed** 60 of 60 (round 16, decision 180).
2. **Abomination out of puddles** 60 of 60 (round 16, decision 181).
3. **Gas cloud kited** 18 of 60 (25N A2 B5 C2, 25H A3 B4 C2), 19 catches
   above 2 stacks; 24 of the exits at a tank death threw a held spit away.
   Not root-caused per catch this round.
4. **No add at a transition** on heroic 7 of 9 (A3 B1 C3); normal reads
   n/a from round 16 (decision 182).
5. **Green side** 10 (25N A3 B2 C2, 25H A2 C1), **first puddles at a wall**
   9 (25H A3 B3, 25N B2 C1), **table side** 8 of 59 (25H A2 B2 C4).
6. **Feign Death** 5 of 43 and **Blink** 5 of 56 (round 16), **P3
   counterclockwise** 3 of 3, **plague holders healed** 3 of 3 (iccn28,
   iccn4, iccn6, not read), **Divine Sacrifice** 2, **smallest puddle** 2,
   **ride** 1 (iccn29).
7. Deaths besides: his melee (25N 214, 25H 174), Transformation (169,
   225), eruptions (161, 263); his opening swing killing a melee at 0:02 in
   7 pulls on `852104884` (not root-caused).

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
| 15 | A riding tank waits up to 3 s on a dead tank's pending soulstone or resurrection before exiting; a driver holding a spit drives at a far cloud (`close`); reader: `--abom` names the tank death an exit followed and its rise | holds: exits at a tank rising within 1 s 54 of 66 to 0; catches above 2 stacks 23 to 19, Expunged Gas 137 to 62 (25N) and 126 to 59 (25H), the kite check 20 to 18 pulls |
| 16 | Kiters healed first; the driver out of every puddle but its meal (`leave`); the gate on heroic only; the class Hand of Protection blocked; Blink turned off a covered landing; reader: kiter and puddle checks, Feign Death and Blink skip roots under 1 s | pending |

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
- A healer on the abomination (decision 181 keeps it out of puddles
  instead).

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
  fewer than 2 direct heals are on it, at every difficulty (180).
- The driver stays out of slime puddles except one it is eating for
  energy; no healer on it (181).
- The hold before each transition and its check run on heroic only (182).
- No done call.

### Open questions

None.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull, and every `--guide`
check passing in every pull it applies to; then the 10n and 10h checks.

## Round 16 (build `347e9b710`, round 15's code)

**Read:** window reports `w151-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide`, `--abom` and `--chases` over all 60 pulls; per
exit the tank death and rise before it; the abomination's Slime Puddle
damage by its duty and puddle; the Feign Death and Blink failures with
their roots, casts and auras (scratch).

**Deaths by mechanic:** see Status. 25N first death a median: Bloat 1:41,
Transformation 2:56, Mutated Slime 3:11, Eruption 4:00, his melee 4:45,
Expunged Gas 5:51 (7 pulls).

**Stop rules:** 0 of 10 clean everywhere. The kites' stuck rule is waived
(decision 165); no other failure was picked three rounds.

**Verdict on round 15:** holds. No exit follows a tank that rose within
1 s (54 of 66 to 0; 3 exits came 2.2-2.6 s before a rise); every exit now
comes at a real tank death, 24 of them holding a spit. `close` duties show.
Catches above 2 stacks 23 to 19 (25N 10, 25H 9), Expunged Gas 137 to 62
(25N) and 126 to 59 (25H), the kite check 20 to 18 pulls.

**Picked, worst first:**

1. Kiters, decision 180. `GetPpHolderHeal` (`PutricideHeals.cpp`) took
   only Mutated Plague holders. Fix: `GetPpHealFirst` also takes each
   cloud's victim below full health (the engine cuts a heal on a full
   target mid-cast, which would loop), lowest health first under the same
   reach, sight and 2-heal rules. Reader: `kiters healed` fails on a bloat
   ending in the kiter's death; `plague holders healed` counts only
   healers that named a holder.
2. The abomination in puddles, decision 181. A puddle hits by centre
   distance; the eat drove to its puddle's centre and the slash to the
   target's feet, neither looking at other puddles, and with nothing to do
   it parked where it stood. By duty, damage taken not eating 16% (25N) and
   12% (25H), from other puddles while eating 14% and 15%. Fix
   (`PutricideAbomination.cpp`): stay put where clear of every puddle but
   the meal (grown 1 yd), else drive to the nearest spot clear by 1 yd
   more on 2 yd rings inside the kite disk: inside the meal's edge and
   nearer its centre than any other, within melee reach less 1 yd of the
   slash target, else 16 yd of it; `leave` out of a puddle when idle.
   Reader: `--abom` splits Slime Puddle damage by the duty noted before
   each tick; `abomination out of puddles` fails at 10%+ off the meal.
3. The gate, decision 182: `UpdateGate` holds only on heroic; the reader's
   check reads n/a on normal.
4. Feign Death 12 of 43. 7 were reader misses: an adhesive landing within
   the ooze's reach erupts the same tick, before any `aura` row; the check
   now needs the hunter rooted 1 s before. The other 5 (icch2, icch21,
   iccn1, iccn7, iccn15) all followed a paladin's `hand of protection on
   party` on the rooted hunter, which blocks Feign Death. Fix: that class
   node blocked while live, as Rotface and Saurfang do; sharers get theirs
   from `icc putricide hand`.
5. Blink 8 of 56. 3 were roots under 1 s, now skipped by the check. Of the
   other 5, icch14 and iccn18 had the straight landing in a puddle. Fix
   (`PutricideStack.cpp`): try the bearing turned 0, ±22.5 and ±45 degrees,
   taking the first landing inside the room, off every hazard and 5+ yd
   nearer the stackers' centre. Not fixed: icch9 and iccn11 sat on the
   20 yd line (the reader's centre against the bot's), icch26's cast was
   refused, not root-caused.

**Not fixed:** kites 18 pulls (not read per catch); the heroic gate 7 of 9;
green side, wall puddles, table side, P3 route, holder heals, Divine
Sacrifice, smallest puddle, ride: not read this round.

**Shared code:** none. Reader and tests: the kiter and puddle checks, the
gate, Feign Death and Blink changes above.

**Next window should show:** `--guide` abomination out of puddles under 10%
off the meal in most pulls, `leave` duties, the abomination outliving
P1-P2; `pp.healfirst` naming kiters and bloats ending in the kiter's death
well under 224 of 362 (25N) and 154 of 191 (25H); no `pp.gate` hold on
normal, the heroic gate unchanged; Feign Death 0 and Blink 3 or fewer;
kites, catches and Expunged Gas no worse than above.

**Questions:** none.

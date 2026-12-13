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
  Regurgitated Ooze (20 s, -50%, the spit a 20 yd/s missile cast 0.1-0.6 s
  after the bloat) save a chase. Caught at s stacks, Expunged Gas hits the
  raid for the per-stack amount (25N 1.5k) times s(s+1)/2: at 6 stacks
  about 7 die on 25N, at 7 about 13 (the bloat ticks every 2 s from 10
  stacks). The bloat's own ticks (first tick 25N about 12k, 25H 13-18k)
  kill an unhealed kiter in 2-3 ticks (Status). On an unslowed cloud that death
  is the cheap end: healed, the kiter lives to the catch. Under a slowed
  cloud (about 4 yd/s) straight-away
  legs with Nitro carry the kiter out of heal reach: on `eb505e4c1` early
  slowed-chase kiters that died had a median 0 (25N) and 1.5 (25H) healers
  within 38.5 yd, survivors 2.25 and 4. Ice Block roots a mage kiter and the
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
- Gate (heroic only): an add spawns about 7.6 s after the cast and lived a
  median 24 s (ooze), 28 s (cloud) on `f12edcb70`, dying 1-8 s before the
  next cast; the push 82% to 80% takes a median 13.5 s; a 45 s hold costs
  him about 1.3%; on `eb505e4c1` every hold ran 42.5-45.2 s.
- Mutated Transformation hits all but the driver every 2 s while the
  abomination lives (25N 2.9k, 25H 4.4k). The abomination moves at 16 yd/s;
  a spit costs 45 energy, an eat gives 4 and costs it about 4.85k (25N) or
  6.2k (25H) of Slime Puddle. Nothing heals it: it takes about 1.41M (25N)
  and 690k (25H) before dying, and Slime Puddle killed it in 11 (25N,
  4:37-7:23) and 9 (25H, 1:58-3:15) of 30 pulls on `eb505e4c1`. Its 25N
  puddle damage: drawing 47%, eating 31%, other puddles 22%. Drawing flips
  between the opening twins about once a second, each eat costing the
  same; one twin can lie 40 yd out, past the 36 yd disk the clear-spot
  search keeps to. A new abomination starts at 0 energy.
- Tanks: warlock bots soulstone them, and a soulstoned bot tank stands up
  0.2-0.6 s after dying; 25H main tanks first die at 0:58-1:30.
- Healers: never under 20% mana alive, casting 93-100% of their time, mostly
  group heals; moving about half the time under 80% raid health.
- Mutated Plague: removal heals him per stack whether by expiry or death.

### Status on the newest build (`eb505e4c1`, round 17's code)

Clean kills of 10, closest boss health; five healers, the video guide's
tactics, melee wearing Berserking (decision 135).

| Design | 25N | 25H |
|---|---|---|
| A | 0/10, closest 35% | 0/10, closest 79% |
| B | 0/10, closest 46% | 0/10, closest 80% |
| C | 0/10, closest 5.2% | 0/10, closest 79% |

25N median 6:07, boss health median 57-63% per
design, P3 reached in 5 pulls; 25H median 2:41, boss health median 82-83%.
Deaths, 25N: his melee 205, Eruption 182, Mutated Slime 127,
Transformation 126, Expunged Gas 124 (14 of 30 pulls; 259 in 22), Bloat 106
(97). 25H: Eruption 280, Transformation 222, his melee 157, Bloat 110 (73),
Slime Puddle 71, Expunged Gas 46 (6 pulls; 89), Adhesive 24, Unbound
Plague 23. Kiters died in 119 of 242 slowed 25N chases, 107 of 138 25H.

### Open failures, ranked

Pulls missed by `--guide` on `eb505e4c1`, 25N + 25H:

1. **Kiters healed** 56 of 60 (25N A10 B10 C10, 25H A10 B6 C10): kiters
   leave heal reach under a slowed cloud (fight model). Round 18's fix.
2. **Abomination out of puddles** 50 of 60 (25N 8/8/7, 25H 7/10/10); it
   dies to Slime Puddle in a third of the pulls, eating at full energy
   (open question). Spots past 36 yd need navprobe.
3. **Gas cloud kited** 20 of 60 (25N 5/5/4, 25H 1/3/2): 25N catches above
   2 stacks 17, in P3 5, after an exit 5, after the abomination died 3.
4. **First puddles at a wall** 14, **green side** 13 (25N 11), **table
   side** 10 (25H only: plain stackers 60-107 degrees off, no carrier). Not
   root-caused.
5. **P3 counterclockwise** 5 of 5: `NextRouteSpot` takes the first clear
   ring spot counterclockwise, so with fouled neighbours it lands 7 steps
   on (one clockwise) or on the 8 yd ring. Not fixed.
6. **No add at a transition** 5 of 5 heroic: holds at the 45 s cap.
7. **Divine Sacrifice** 4, **Blink** 4, **ride** 2, **Feign Death** 2,
   **P3 covers** 2 of 3, **plague holders** 2 of 5, **smallest puddle** 1,
   **plague to ranged** 1. Not read.
8. Deaths besides: his melee (25N 205, 25H 157), eruptions (182, 280),
   Transformation (126, 222), 25N Mutated Slime 127.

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
| 10 | Covers, holder heals, soulstones, wall opening and reserve, wall spots, P3 wait, pets, Nitro budget, victim blink | 25N 8 clean to 0 via the Nitro budget and the boss as a kite hazard (backed out in 11); the rest hold |
| 11 | Back out round 10's kite changes; dodgers clear a re-picking cloud; Divine Sacrifice on the adhesive cast; the holder's stand re-aimed | partly: Expunged Gas 18.4 to 11.3 a 25N pull |
| 12 | Divine Sacrifice off the adhesive's channel; casts woken; kite legs through a puddle to a clear end; kite walks forced, Nitro after | hold but the kite legs (replaced in 13) |
| 13 | Kite legs wade through puddles and gas before turning back; the gate's lead from the add kill rate | kite legs hold; gate partly |
| 14 | None: stuck | - |
| 15 | A riding tank waits up to 3 s on a dead tank's pending rise; a driver holding a spit drives at a far cloud (`close`) | holds: Expunged Gas 137 to 62 (25N), 126 to 59 (25H) |
| 16 | Kiters healed first; the driver out of other puddles (`leave`); the gate on heroic only; the class Hand of Protection blocked; Blink off a covered landing | kiter heals regressed (narrowed in 17); `leave` holds, drawing not; Feign Death 5 to 1, Blink 5 to 2 |
| 17 | Heal first only on a slowed cloud's kiter, at most half the other healers; the class Ice Block blocked for a kiter | holds: unslowed heals first 25N 32 of 48 to 1 of 49, no Ice Block, Expunged Gas 259 to 124 (25N), 89 to 46 (25H) |
| 18 | Slowed-chase kite: `hold` while the gap stays 16+ yd, else the `reach` leg nearest the healers; the spit tracked in flight; a kiter's cast kept while it fits | pending |

### Rejected

- Waiting a booking out; spitting on any cloud once up; snares on the adds
  (set -362); Hand of Freedom on the kiter (nothing slows it); rings round
  the spot at 12 and 22 yd (round 2); stacking during the adhesive's 3 s
  cast (no victim until it ends).
- A smarter kite leg against an unslowed cloud: caught as fast in the sim
  (rounds 4, 13).
- Releasing a far staying healer to its slot (round 8).
- Fury warriors and ferals as sharers: taunts need Defensive Stance or Bear
  Form (round guide).
- Dotting the green ooze at a transition before the Variables (round guide).
- Nitro only within 15 yd of the cloud or on long stack walks (round 10):
  kiters reached the bloat on cooldown, and 15 yd is too late.
- The boss as a kite hazard (round 10): kiters at the wall turned back into
  the cloud.
- Spitting past 45 yd (round 13); a healer on the abomination (181).
- Healing every bloated kiter first (round 16): an unslowed one only lives
  to the catch.
- Pinning the reserve draw to one twin (round 18): an eat costs the same
  from either.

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
- Raid covers in Putricide's own code (74); soulstones behind a setting
  (75), off (132); Mutated Plague holders healed first (76); the rooted victim
  blinks toward its stack (108, 130); the first puddles at a wall kept as
  the abomination's reserve (109); pets on the stack once they share (110);
  Nitro Boosts on the runs that decide deaths (114), the kites; P3 far from
  the table, P1-P2 dragged along the walls (122). Decision 107's skips stay.
- Every mechanic polished until done in every pull it applies to, worst
  first (127, 131).
- The stuck rule is waived for the kites; rounds keep polishing them
  (decision 165).
- A healer bot in reach heals a slowed cloud's kiter first while fewer
  than 2 direct heals are on it, never more than half the other living
  healers (decision 199, narrowing 180).
- The driver stays out of slime puddles except one it is eating for
  energy; no healer on it (181).
- The hold before each transition and its check run on heroic only (182).
- No done call.

### Open questions

Answered: question 1 plan decision 217 (yes).

1. **No eat or reserve draw while an eat would overflow the driver's 100
   energy?** It slashes or leaves the puddle instead. Recommend yes: on
   `eb505e4c1` 1219 of 5620 25N eats came at 96+ energy (932 reserve
   draws; 25H 247 of 2392), each costing it about 4.85k of a 1.41M life,
   Slime Puddle killed it in 11 of 30 25N pulls, and the draw spends the
   reserve decision 109 keeps for later.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull, and every `--guide`
check passing in every pull it applies to; then the 10n and 10h checks.

## Round 18 (build `eb505e4c1`, round 17's code)

**Read:** window reports `w153-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide` and `--chases` over all 60 pulls; per slowed
chase the kiter's path, heals and healers within 38.5 yd; catches by the
abomination's state; its Slime Puddle damage by duty, eats by energy and
deaths; P3 route spots; stack side bearings (scratch).

**Deaths by mechanic:** see Status. 25N first deaths a median 2:33 (Bloat),
wipes ending in eruptions and his melee; 25H in eruptions and
Transformation from 1:01.

**Stop rules:** 0 of 10 clean everywhere. Kites waived (decision 165); no
other failure picked three rounds.

**Verdict on round 17:** holds at 25N and 25H, every design (Fixes).
Heal first on an unslowed chase 25N 1 of 49, 25H 0; no Ice Block. 25N
catches above 2 stacks 24 to 17 (13 unslowed, 4 whose slow ran out), 25H
6; the kite check 33 to 20 pulls. The kiters left to die under a slowed
cloud stay the worst failure: 25N 119 of 242, 25H 107 of 138; Bloat
deaths 97 to 106 and 73 to 110.

**Picked:** kiters dying under a slowed cloud (`kiters healed` 56 of 60).
In early slowed chases (3 or fewer dead) 25N kiters that died had a median
0 healers within 38.5 yd and fewer than 2 for 66% of the chase, survivors a
median 2.25; 25H 1.5 against 4. Example 631_10 (iccn11) Icnlal 2:58.813:
bloated 41 yd off its cloud with healers 9-23 yd away, its Nitro and
straight-away legs put it 35-44 yd from them within 2 s and 55-66 yd by
3:03; healed 7.4k, it died 3:04.9 with the slowed cloud 34 yd behind.
Cause: `GetPpKiteLeg` (`PutricideKite.cpp:73`) legs straight away from
every cloud, and `WakeDuties` (`PutricideTick.cpp:227`) cuts every kiter's
cast, a healer kiter's too.

Fix: while Regurgitated Ooze covers the chase, or the driver's spit at the
cloud is in flight (`NotePpSpit` from an `AllSpellScript` cast hook, any
driver, kept to its landing),
`SlowedKite` (`PutricideKite.cpp:212`) stands (`hold`: the kite action
yields, so the bot casts) while the gap stays 16+ yd for 1 s or its cast
plus 0.5 s; else it takes, of 18 headings, the 10 yd leg keeping that gap
at four samples that ends nearest the second-nearest healer (heal distance
less 8, 2 yd steps), then most away (`reach`). `PpKiterCastSlackMs` lets
a kiter's cast run while it ends 0.5 s before the gap closes to 16 yd.
Unslowed chases keep the old legs. A pursuit sim of this build's slowed
chases (400 trials): catches 25 to 25, the share with 2 healers in reach
median 36% to 100%.

**Not fixed:** the driver eating at full energy (question); the P3 route
stepping 7 spots on (Open failures 5); first puddles at a wall, green
side, table side; the heroic gate at its cap; 25N catches in P3 and after
the abomination died (no spit left).

**Shared code:** `ICCScripts.cpp` registers the spit hook (review);
it filters on the abomination's entry. Reader: `pp.kite` branches `hold` and `reach`;
`--chases` marks each chase's share with 2 healers in heal reach and
prints the slowed chases' median, overall and where the kiter died;
tested. On `eb505e4c1` 25N 47% (died 39%, others 59%), 25H 53% (died 53%,
others 50%): on 25H reach does not separate deaths, so its gain is
uncertain.

**Next window should show:** `pp.kite` `hold` and `reach` on slowed
chases; `--chases` slowed heal-reach median above 47% (25N) and 53%
(25H); kiter deaths under a slowed cloud under 119 of 242 (25N) and 107 of
138 (25H), Bloat deaths under 106 and 110; catches above 2 stacks at most
17 (25N) and 6 (25H), none from a `hold`; Expunged Gas no worse than 124
and 46.

**Questions:** the driver at full energy (State).

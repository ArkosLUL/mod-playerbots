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

- P1 (100-80%): an Unstable Experiment every 35-40 s, a Volatile Ooze and a
  Gas Cloud in turn; a puddle pair every 35 s from 10 s, its twin landing
  1-4.5 s after the first; the off-tank drives the abomination. P2 (80-35%)
  adds goo and gas bombs. The normal transition stuns raid and adds with
  Tear Gas and he resumes 18-29 s after 80%; the heroic one casts two more
  experiments and he resumes 40-51 s after 80% (`--transition`). P3:
  Mutated Plague tank swaps, abomination gone, live adds stay. Berserk at
  10 min (25N kills at 9:07-9:47 on `f1cd37a61`).
- Most hits are Nature and Shadow, meeting the lower resistance; Unbound
  Plague, the bomb gas and its explosion and Mutated Plague's raid tick are
  Shadow only.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s after
  the adhesive lands; its next adhesive lands 4.0 s later. An adhesive
  landing within the ooze's reach erupts in the same tick. The eruption (25N
  165.75k, 25H 243.75k) is split over every unit within 10 yd of the ooze,
  pets included (a pet takes a tenth of its share), and knocks them back.
  A stacker's distance as the adhesive lands decides whether it shares
  (`--reach`, `3a80eba9f`): within 10 yd 96-99% hit, past 25 yd 16-20%. The
  adhesive is a 3 s channel whose target is picked at its end; with the raid
  on the ooze's spawn its first eruption comes about 0.4 s after that. Blink
  and Demonic Circle move a rooted victim but leave the root on. Hand of
  Protection blocks Feign Death.
- Divine Sacrifice (64205) has a 2 min cooldown: a paladin covers at most one
  eruption in 2 min, so no rule can ask for half the eruptions covered.
- Cloud: 8.05 yd/s against the kiter's 7, reaching it at 9.4 yd; unslowed
  catches come in 5-10 s whatever the route. Nitro Boosts (5 s, +150%) or
  Regurgitated Ooze (20 s, -50%, the spit a 20 yd/s missile cast 0.1-0.6 s
  after the bloat) save a chase. Caught at s stacks, Expunged Gas hits the
  raid for the per-stack amount (25N 1.5k) times s(s+1)/2: at 6 stacks
  about 7 die on 25N, at 7 about 13 (the bloat ticks every 2 s from 10
  stacks). The bloat's own ticks (first tick 25N about 12k, 25H 13-18k)
  kill an unhealed kiter in 2-3 ticks. On an unslowed cloud that death is
  the cheap end: healed, the kiter lives to the catch. Under a slowed cloud
  (about 4 yd/s) the kiter lives if it stays in heal reach. After a catch,
  a bloat run out or a kiter's death the cloud re-picks a random player
  within about 4 s, and each re-pick wants another spit.
- Rim box: a puddle's radius is 2.5 x scale + 1 yd, its scale growing 20%
  every 1.5 s; the abomination's reserve puddles at a wall and bomb gas (3 yd)
  box a kiter at the 36 yd rim, where a 10 yd leg can't reach clear floor.
  Slime Puddle (25N's hit is named Mutated Slime) costs 5.4-7.2k a second
  and does not slow.
- A bot preparing a cast runs no triggers until the cast ends: a kiter,
  rooted hunter or dealt paladin mid-cast reacts only once woken. The engine
  cuts a preparing single-target heal on a full-health target.
- Gate (heroic only): an add spawns about 7.6 s after the cast and lived a
  median 24 s (ooze), 28 s (cloud) on `f12edcb70`, dying 1-8 s before the
  next cast; the push 82% to 80% takes a median 13.5 s; a 45 s hold costs
  him about 1.3%; on `eb505e4c1` every hold ran 42.5-45.2 s, and pushing at
  the cap whatever was due met 80% with three adds up in 5 25H pulls.
- Mutated Transformation hits all but the driver every 2 s while the
  abomination lives (25N 2.9k, 25H 4.4k). The abomination moves at 16 yd/s;
  a spit costs 45 energy, an eat gives 4 and costs it about 4.85k (25N) or
  6.2k (25H) of Slime Puddle. Nothing heals it: it takes about 1.41M (25N)
  and 690k (25H) before dying, and Slime Puddle killed it in 11 (25N) and 9
  (25H) of 30 pulls on `eb505e4c1`. On `72e8bfe59` 23% (25N) and 16% (25H)
  of its puddle damage came eating or drawing at 96+ energy. Drawing flips
  between the opening twins about once a second, each eat costing the
  same; one twin can lie 40 yd out, past the 36 yd disk the clear-spot
  search keeps to. A new abomination starts at 0 energy.
- Tanks: warlock bots soulstone them, and a soulstoned bot tank stands up
  0.2-0.6 s after dying; 25H main tanks first die at 0:58-1:30.
- Healers: never under 20% mana alive, casting 93-100% of their time, mostly
  group heals; moving about half the time under 80% raid health, healing
  12.2k a second standing and 5.6k moving (25H, `eb505e4c1`).
- Mutated Plague: removal heals him per stack whether by expiry or death,
  often back over 35% in P3.

### Status on the newest build (`72e8bfe59`, round 18's code)

Clean kills of 10, closest boss health; five healers, the video guide's
tactics, melee wearing Berserking (decision 135); 25H with the 30% zone
buff for the first time, so not like-for-like with `eb505e4c1`.

| Design | 25N | 25H |
|---|---|---|
| A | 0/10, closest 0.5% | 0/10, closest 33% |
| B | 0/10, closest 5% | 0/10, closest 36% |
| C | 0/10, closest 3.1% | 0/10, closest 20% |

25N median 8:38, boss health median 19-44% per design, P3 reached in 17
pulls; 25H median 4:33, boss health median 60-75%, P3 in 4. Deaths, 25N:
his melee 378, Mutated Slime 189, Eruption 92, Transformation 70, Mutated
Plague 50 (5 pulls), Expunged Gas 49, Bloat 48. 25H: Expunged Gas 254,
Eruption 202, his melee 144, Transformation 141, Slime Puddle 61, Bloat
56, Unbound Plague 31. Kiters died in 37 of 184 slowed 25N chases, 51 of
186 25H (12 more caught).

### Open failures, ranked

Pulls missed by `--guide` on `72e8bfe59`, 25N A/B/C + 25H A/B/C:

1. **Abomination out of puddles** 41 of 60 (9/8/4, 7/5/8): eating at full
   energy (decision 217, built in 19) and the reserve twin while drawing.
2. **Kiters healed** 36 (5/6/4, 7/7/7; 56): 25H slowed kiters mostly die
   at a wipe's first tick; 1 thrown into its cloud by an eruption while
   kiting (19).
3. **Gas cloud kited** 26 (2/3/2, 8/6/5; 20): 25N 9 catches above 2
   stacks, all unslowed, in P3 or after the abomination died; 25H 23.
4. **P3 counterclockwise** 21 (7/4/6, 1/0/3): the bots' P2 relapse (19),
   then three fouled spots counterclockwise step the route 4-7 on.
5. **Plague holders healed** 18 (7/3/5, 0/0/3), relapse included;
   **green side** 18 (8/2/2, 2/2/2): the spot moves along the wall once 18
   is fouled.
6. **First puddles at a wall** 11; **no add at a transition** 10 heroic
   (1/4/5): holds at the cap with an experiment up (19).
7. **Table side** 3, **smallest puddle** 3, **P3 far from the table** 3,
   **Blink** 2, **ride** 1, **P3 covers** 1, **pets** 1. Not read.
8. Deaths besides (Status): his melee, 25N Mutated Slime.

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
| guide | The video guide (decision 62) | 25N 8 clean kills on `f1cd37a61`; the gate fails most pulls |
| 10 | Covers, holder heals, soulstones, wall opening and reserve, wall spots, P3 wait, pets, victim blink | hold; its Nitro budget and kite hazard backed out in 11 |
| 11 | Dodgers clear a re-picking cloud; Divine Sacrifice on the adhesive cast; the holder's stand re-aimed | partly: Expunged Gas 18.4 to 11.3 a 25N pull |
| 12 | Divine Sacrifice off the adhesive's channel; casts woken; kite walks forced, Nitro after | holds |
| 13 | Kite legs wade through puddles and gas before turning back; the gate's lead from the add kill rate | kite legs hold; gate partly |
| 15 | A riding tank waits up to 3 s on a dead tank's pending rise; `close` on a far cloud | holds: Expunged Gas 137 to 62 (25N), 126 to 59 (25H) |
| 16 | The driver out of other puddles (`leave`); the gate on heroic only; the class Hand of Protection blocked; Blink off a covered landing | `leave` holds, drawing not; Feign Death 5 to 1, Blink 5 to 2 |
| 17 | Heal first only on a slowed cloud's kiter, at most half the other healers; the class Ice Block blocked for a kiter | holds: Expunged Gas 259 to 124 (25N), 89 to 46 (25H) |
| 18 | Slowed-chase kite: `hold` while the gap stays 16+ yd, else the `reach` leg nearest the healers; the spit tracked in flight | holds: heal reach median 47% to 85-100%, slowed kiter deaths 25N 119 of 242 to 37 of 184 |
| 19 | Two slot healers (215); no eat past 100 energy (217); Aspect of the Wild; burst on both adds; the gate's cap keeps the experiment hold; the bots' phase never falls back; slowed kites clear of other victims | pending |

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
- Nitro timing for the 25N unslowed catches (round 19): on cooldown in 1
  of 9 (25H 2 of 11).

### The user's answers in force

- ICC zone buff off (decision 1), 30% on 25H (205); 25n and 25h first,
  then the 10n and 10h checks; two tanks and five healers at 25, two and
  two at 10 (decisions 7, 61).
- One loose ranged group on one side, hunters behind (decision 9).
- The loop runs without asking (decision 12).
- Stackers stay on the ooze's target until it dies, at every difficulty
  (decision 38), but two healers stay at their slots (215).
- The video guide's tactics (decision 62): the abomination ridden all of
  P1-P2 at every difficulty.
- Raid covers in Putricide's own code (74); soulstones behind a setting
  (75), off (132); Mutated Plague holders healed first (76); the rooted victim
  blinks toward its stack (108, 130); the first puddles at a wall kept as
  the abomination's reserve (109); pets on the stack once they share (110);
  Nitro Boosts on the kites (114); P3 far from the table, P1-P2 dragged
  along the walls (122). Decision 107's skips stay.
- Every mechanic polished until done in every pull it applies to, worst
  first (127, 131).
- The stuck rule is waived for the kites (decision 165).
- A healer bot in reach heals a slowed cloud's kiter first while fewer
  than 2 direct heals are on it, never more than half the other living
  healers (decision 199, narrowing 180).
- The driver stays out of slime puddles except one it is eating for
  energy, never eating past 100 energy; no healer on it (181, 217).
- The hold before each transition and its check run on heroic only (182).
- No done call.

### Open questions

Answered: the driver at full energy, plan decision 217 (yes); healers off
the stack, 215.

1. **At 10-man, both healers off the ooze stack?** Decision 215 keeps two
   healers at their slots, and a 10-man raid has only two, so no healer
   shares an eruption there and the stack is the rest minus the kiter and
   driver. Recommend yes, as built: the measured loss is healing while
   walking (fight model), and the 10-man check will show if eruption
   deaths rise.

## Round 19 (build `72e8bfe59`, round 18's code)

**Read:** window reports `w154-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide`, `--chases`, `--abom` and `--transition` over all
60 pulls; per slowed catch the kiter's legs, eruptions and Nitro; `pp.phase`
steps against his health; the abomination's Slime Puddle damage by duty and
energy (scratch).

**Deaths by mechanic:** see Status. 25N wipes run long (median 8:38) and
end in his melee and Mutated Slime; 25H in Expunged Gas and eruptions.

**Stop rules:** 0 of 10 clean everywhere. Kites waived (decision 165); no
other failure picked three rounds.

**Verdict on round 18:** holds at 25N and 25H, every design. Slowed chases
had 2 healers in reach a median 85-100% per pull (47%, 53%); their kiters
died in 37 of 184 25N chases (119 of 242) with none caught, 51 of 186 25H
(107 of 138) with 12 caught; `kiters healed` 56 to 36 pulls; Bloat deaths
106 to 48 (25N), 110 to 56. 25N catches above 2 stacks 17 to 9, all
unslowed, Expunged Gas 124 to 49. 25H catches 23 (11 unslowed), Expunged
Gas 46 to 254 over pulls nearly twice as long under the zone buff.

**Picked:** the user's decisions 215 and 217; the agreed polish (Aspect of
the Wild, burst on the adds, no push while an experiment is due); and two
bugs.

1. Mutated Plague's removal heals him over 35%, and `Scan`
   (`PutricideTick.cpp:89`) took the phase from his health, so the bots went
   back to P2: iccn8 (631_10) phase 3 at 6:35, 2 at 8:18, 3 at 8:36, 2 at
   8:38, Icniag made driver at 8:18 (`pp.driver`), the spot back on the
   wall ring, swaps stopped (they need phase 3), and on heroic the gate
   could hold. 11 of 60 pulls (iccn8, 11, 13, 15, 17, 24, 27; icch6, 21, 25,
   27); the reader also counted those steps as 80% crossings in 4 heroic
   gate fails.
2. An eruption threw a slowed cloud's kiter into it: icch12 Ichmaj on
   `hold` at 2:13.04, 22.7 yd off its cloud, hit 2:13.30 on Ichmae's ooze,
   thrown 9 yd toward it, caught 2:14.25 at 10.6 yd. `SlowedKite`
   (`PutricideKite.cpp:226`) kept clear of puddles, gas, blasts and goo
   only. Review: the two other catches cited are not this. icch28 Icieaw
   was thrown 27 yd into the cloud by the 1:49.26 eruption, 0.1 s before
   its bloat landed (1:49.37, caught 1:51.34), so no kite rule reaches it;
   icch20 Ichvau, hit 2:25.61, moved 0.5 yd and was caught 5 s later.

**Fix:**
- 215: `UpdateSlotHealers` (`PutricideStack.cpp:66`) keeps two healer bots
  that are not busy elsewhere nor an ooze's victim, lowest guids first,
  kept while they qualify (`pp.slotheal`); `StackRole` skips them.
- 217: `GetPpAbomPlan` (`PutricideAbomination.cpp:387`) skips its eat or
  draw while 4 more energy would overflow its maximum; it slashes or leaves.
- `IccPutricideResistSchools` asks Shadow and Nature: a hunter keeps Aspect
  of the Wild.
- `AddSC_IccPutricideBotScripts` calls `AllowBurstOnAdds` for 37697 and
  37562.
- `UpdateGate` (`PutricideTargets.cpp:169`): the 45 s cap releases add
  holds only; a due experiment holds until one is cast after the cap, then
  through its 8.5 s landing.
- Bug 1: `st.phase` never falls back; `pp.phase` notes it (`NoteDuties`)
  instead of his health, and the lust window reads it.
- Bug 2: `EruptionZones` (`PutricideKite.cpp:120`), 15 yd round every other
  rooted victim: `hold` not inside one, `reach` legs neither ending in nor
  crossing one, `IsPpKiteLegSafe` refusing a slowed leg under way that
  ends in or crosses one (crossing added in review).

**Not fixed:** the reserve twin while drawing; the P3 route stepping 4-7 on
past three fouled spots; the spot leaving 18 along the wall once fouled;
iccn10's plague holder death with no relapse (Icnkaa at 5 stacks); 25N
unslowed catches in P3 or after the abomination died.

**Shared code:** `BurstCooldowns.cpp`/`.h`: the add list is a static set
with `AllowBurstOnAdds` (startup only, the Yogg-Saron entries unchanged).
Reader: `phase_rises`, so the gate line reads rises only; a `healers off
the ooze stack` guide line (each eruption missing 2 living healer bots;
iccn8 on `72e8bfe59` fails 8 of 13); `--abom` Eat Ooze casts over 96
energy (iccn8 33 of 174); tested. Docs: the boss doc, the ICC README's
resist schools, `consumables-and-burst.md`.

**Next window should show:** `healers off the ooze stack` passing and
`pp.slotheal` written; `--phases` never stepping back; P3 route and plague
holder fails under 21 and 18, Mutated Plague deaths under 50 (25N);
`--abom` next to no Eat Ooze cast over 96 energy, puddle fails under 41; no
slowed kiter thrown into its cloud by an eruption while kiting (an
icch28-like throw before the bloat stays possible); heroic gate fails under
10; Transformation
deaths under 70 and 141. Kept: slowed heal reach median 85%+, slowed kiter
deaths at most 37 of 184 (25N) and 51 of 186 (25H), 25N catches above 2
stacks at most 9, Expunged Gas at most 49 (25N).

**Questions:** 10-man slot healers (State).

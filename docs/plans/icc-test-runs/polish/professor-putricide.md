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
  Gas Cloud in turn; a puddle pair every 35 s from 10 s; the off-tank drives
  the abomination. P2 (80-35%) adds goo and gas bombs. The normal transition
  stuns raid and adds with Tear Gas and he resumes 18-29 s after 80%; the
  heroic one casts two more experiments and he resumes 40-51 s after 80%
  (`--transition`). P3: Mutated Plague tank swaps, abomination gone, live
  adds stay. Berserk at 10 min: on `f1cd37a61` 25N kills came at 9:07-9:47
  and half its wipes ran past 10:00.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s after
  the adhesive lands; its next adhesive lands 4.0 s later. The eruption (25N
  165.75k, 25H 243.75k) is split over every unit within 10 yd of the ooze,
  pets included (a pet takes a tenth of its share). A stacker's distance as
  the adhesive lands decides whether it shares (`--reach`, `3a80eba9f`):
  within 10 yd 96-99% hit, past 25 yd 16-20%. The adhesive's target is
  picked at the end of its 3 s cast; with the raid on the ooze's spawn its
  first eruption comes about 0.4 s after that. Blink and Demonic Circle move
  a rooted victim but leave the root on.
- Divine Sacrifice (64205) has a 2 min cooldown: a paladin covers at most one
  eruption in 2 min, so no rule can ask for half the eruptions covered.
- Cloud: 8.05 yd/s against the kiter's 7, reaching it at 9.4 yd; unslowed
  catches come at 7-10 s. Nitro Boosts (5 s, +150%) or Regurgitated Ooze
  (20 s, -50%) save a chase: on `f1cd37a61` 25N kites with Nitro were caught
  3 of 147, without 8 of 31. Caught at s stacks, Expunged Gas hits the raid
  for the per-stack amount (25N 1.5k) times s(s+1)/2: at 6 stacks about 7 die
  on 25N, at 7 about 13. On 25H the bloat's own ticks (1.9k a stack) kill
  most kiters. After a catch or a bloat run out the cloud re-picks a random
  player within about 4 s.
- Mutated Transformation hits all but the driver every 2 s while the
  abomination lives (25N 2.9k, 25H 4.4k). The abomination moves at 16 yd/s;
  a spit costs 45 energy, 12 eats.
- Healers: never under 20% mana alive, casting 93-100% of their time, mostly
  group heals; moving about half the time under 80% raid health.
- Mutated Plague: removal heals him per stack whether by expiry or death.

### Status on the newest build (`f094c7a60`)

Clean kills of 10, closest boss health; five healers, the video guide's
tactics.

| Design | 25N | 25H |
|---|---|---|
| A | 0/10, closest 9.7% | 0/10, closest 78% |
| B | 0/10, closest 60% | 0/10, closest 79% |
| C | 0/10, closest 43% | 0/10, closest 79% |

25N median 4:41 (9:31 on `f1cd37a61`: A 2, B 2, C 4 clean), 25H 2:37
(3:23); 25H never reached 80%. Deaths, 25N: Expunged Gas 553 (27 of 30
pulls; 142 before), his melee 135, Transformation 63, Eruption 50, Bloat
48, Mutated Slime 37. 25H: Expunged Gas 339 (25 of 30), Eruption 205,
Transformation 143, his melee 122, Bloat 62, Slime Puddle 34, Unbound
Plague 31.

### Open failures, ranked

Pulls missed by `--guide` (round 11 reader) on `f094c7a60`, 25N + 25H:

1. **Gas cloud kited** 53 of 60 (25N 53 of 199 chases caught above 2
   stacks, 25H 33 of 139; on `f1cd37a61` 11 of 178 and 31 of 199): round
   10's Nitro budget and boss hazard, backed out in round 11. Left over on
   25H `f1cd37a61`: 26 of 31 caught chases had no spit on the cloud, the
   abomination at 0-41 energy, all at 2:34-3:36 (the heroic transition's
   experiments).
2. **Nitro on kites** 60 of 60: the stack-walk uses, gone in round 11.
3. **Divine Sacrifice on eruptions** 28 of 60: round 11 deals on the
   adhesive cast.
4. **First puddles at a wall** 25 of 60 (58 on `f1cd37a61`): round 11 holder
   stand.
5. **The gate**: 23 of 30 pulls that reach a transition.
6. **Green side** 12, **stack side** 11, **smallest puddle** 9, **Feign
   Death** 6 of 28, **Blink** 5 of 53, **soulstone** 4 of 15 (setting off
   again, decision 132).
7. Deaths besides the kites: Eruption 255 (25H 205), Transformation 206
   (25H 143), his melee 257.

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
| 10 | Covers, holder heals, soulstones, wall opening and reserve, wall spots, P3 wait, pets, Nitro budget, victim blink | regressed: 25N 8 clean to 0, Expunged Gas 4.7 to 18.4 a pull, from the Nitro budget and the boss as a kite hazard (backed out in 11). Wall drag 60 to 0 pulls failing, pets 60 to 1, wall puddles 58 to 25; covers partial; P3 lines reached in 1 pull |
| 11 | Back out round 10's kite changes (Nitro on every kite, none on stack walks, no boss hazard); every dodger clears a re-picking cloud; Divine Sacrifice dealt on the adhesive cast; the holder's stand re-aimed until he reaches the spot | pending |

### Rejected

- Waiting a booking out; spitting on any cloud once up; snares on the adds
  (set -362); Hand of Freedom on the kiter (nothing slows it).
- Rings round the spot at 12 and 22 yd (replaced in round 2).
- Stacking during the adhesive's 3 s cast: no victim until it ends.
- A smarter kite leg: caught as fast in the sim (round 4).
- Releasing a far staying healer to its slot (round 8).
- Fury warriors and ferals as sharers: taunts need Defensive Stance or Bear
  Form (round guide).
- Dotting the green ooze at a transition before the Variables (round guide).
- Nitro only with the cloud within 15 yd, and on stack walks of 15 yd or
  more (round 10): 85 of 199 25N kiters reached the bloat on cooldown, and a
  use at 15 yd comes too late to open the gap.
- The boss as a kite hazard (round 10): kiters at the wall turned back into
  the cloud (24 25N chases with him within 12 yd, 14 caught).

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
- No done call.

### Open questions

None.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull, and every `--guide`
check passing in every pull it applies to; then the 10n and 10h checks.

## Round 11 (build `f094c7a60`)

**Read:** window reports `w145-professor-putricide-25n-job9.md` and
`-25h-job10.md`; `--chases` and `--guide` over all 60 pulls of `f094c7a60`
and the 60 of `f1cd37a61`; round 10's commits `a28c30dc4`, `7493c0655`.

**Deaths by mechanic per pull:** 25N: Expunged Gas in 27 of 30 pulls, 18.4
a pull, mostly one catch at 7+ stacks killing 20-23 (631_155, 631_171,
631_240); then his melee 4.5 and Transformation 2.1. 25H: every pull wipes
in P1 (closest 78%): Expunged Gas 11.3, eruptions 6.8, Transformation 4.8.

**Picked, worst first:**

1. Kites (the regression). Nitro landed on 147 of 178 25N chases on
   `f1cd37a61` (3 caught) but 28 of 199 on `f094c7a60`; bare chases were
   caught 46 of 171. The stack-walk Nitro put 85 of 199 kiters on cooldown
   at the bloat (11 before); `PpKiteWantsNitro` (round 10,
   `PutricideKite.cpp`) fired only with the cloud within 15 yd. With him as a
   kite hazard, kiters at the wall reversed into the cloud: chases with a
   reversal 6 to 70 (37 caught), e.g. 631_171 1:21, caught at 8 stacks, 23
   died. Fix: `PutricideKite.cpp/.h` back to `a28c30dc4^`; the kite action
   uses Nitro on every kite, the stack walk none.
2. Re-picks near the raid: 27 re-picks and 6 spawns within 15 yd of a 25N
   cloud, e.g. 631_155 1:37 (22 died), 631_240 3:03 (spawn 8.5 yd, 23
   died). Only melee kept clear of a re-picking cloud (`HazardsFor`,
   `PutricideDodge.cpp`). Fix: every dodger keeps 15 yd, urgent while the
   cloud has no victim.
3. Divine Sacrifice: of 248 25N eruptions 75 were covered and 58 bare with a
   ready caster: not dealt 28 (mostly an ooze's first eruption at 0:41-0:46,
   the adhesive landing 0.4 s before it; `NextEruption` saw only oozes with
   a victim), out of reach 18, caster dead 16, dealt not cast 4. Fix
   (`PutricideCovers.cpp`): deal on the adhesive cast when a third of the
   living raid is within 15 yd of the ooze, reach measured to the ooze.
4. First puddles: in failing pulls he stopped at (4379.3, 3219.7), 24 yd off
   the middle, 14 yd short of spot 20: the holder's stand was set once on
   the table-to-spot line, but he comes up from the south behind the main
   tank. Fix (`PutricideStands.cpp` `UpdateSpot`): the stand is re-aimed
   from his position until he is within 10 yd of the spot.
5. Reader: rides counted to P3 failed 25H pulls whose driver died and the
   pickup exit ended the ride by design: now counted to the first pickup
   exit. Divine Sacrifice line: no eruption bare while a Divine Guardian
   paladin bot within 26 yd, at 50%+ health, not driving, had it off
   cooldown (the 50% share can't be met). New line "gas cloud kited": no
   catch above 2 stacks. Nitro line: kites only. Tested.

Not picked: the gate, green and stack side, smallest puddle, Feign Death,
Blink; the 25H transition kites with an empty abomination.

**Next window should show:** "Nitro on kites" passing every pull; "gas cloud
kited" failing at most the 10 25N and 20 25H pulls of `f1cd37a61`, 25N
catches above 2 stacks at 6% of chases or fewer; Expunged Gas back under
5 a 25N pull and 25N clean kills back near 8; no catch right after a re-pick
within 15 yd;
"Divine Sacrifice on eruptions" failing well under 28 of 60, first
eruptions covered; "first puddles at a wall" failing under 10 of 60.

**Verdict on round 10:** see Fixes: 25N A/B/C 2/2/4 to 0/0/0 clean, 25H 0
to 0 with the median 3:23 to 2:37; the kite changes regressed every
composition and are backed out; wall drag and pets hold.

**Questions:** none.

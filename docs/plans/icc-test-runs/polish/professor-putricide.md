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
  a spit costs 45 energy, 12 eats. On 25H the main tank dies at 1:00-1:10
  and the driver gets off to pick him up, so no ride covers the next cloud.
- Healers: never under 20% mana alive, casting 93-100% of their time, mostly
  group heals; moving about half the time under 80% raid health.
- Mutated Plague: removal heals him per stack whether by expiry or death.

### Status on the newest build (`f12edcb70`)

Clean kills of 10, closest boss health; five healers, the video guide's
tactics, melee wearing Berserking (decision 135).

| Design | 25N | 25H |
|---|---|---|
| A | 0/10, closest 23% | 0/10, closest 78% |
| B | 0/10, closest 12% | 0/10, closest 78% |
| C | 0/10, closest 32% | 0/10, closest 76% |

25N median 6:36 (6:18 on `f6aff54e5`), P3 reached in 6 pulls; 25H 2:35
(2:42), every wipe in P1. Deaths, 25N: Expunged Gas 433 (25 of 30 pulls,
14.4 a pull; 338 on `f6aff54e5`, 142 on `f1cd37a61`), his melee 191, Bloat
77, Eruption 72, Transformation 57, Malleable Goo 37, Mutated Slime 26. 25H:
Expunged Gas 261, Eruption 216, Transformation 143, Bloat 118, his melee 90,
Slime Puddle 61, Unbound Plague 22.

### Open failures, ranked

Pulls missed by `--guide` on `f12edcb70`, 25N + 25H:

1. **Gas cloud kited** 47 of 60 (25N A9 B7 C9, 25H A8 B7 C7): 25N 52 of
   282 chases caught above 2 stacks, 25H 24 of 195. Rim box; round 13.
   Unspat chases: no abomination 53 (17 caught), under 45 energy 37 (11).
2. **No add at a transition** 31 of 40 (25N A8 B6 C8, 25H A3 B4 C2): every
   hold ran to the 45 s cap; round 13.
3. **First puddles at a wall** 11, **table side** 10 (25H A4 B2 C2, 25N B1
   C1), **green side** 9.
4. **P3 counterclockwise** 6 of 6 (25N 2/2/2): from spot 30, few moves
   counterclockwise.
5. **Feign Death** 5 of 38 (25N C3, 25H B1 C1), **Blink** 5 of 55,
   **plague holders healed** 5 of 6 (25N), **ride** 3 (first ride at
   0:32-0:46), **smallest puddle** 2 (25N C).
6. Deaths besides the kites: Eruption 288, his melee 281, Transformation
   200, Bloat 195; 25H's main tank at 1:00-1:10.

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
| 13 | Kite legs wade through puddles and bomb gas before turning back; the gate's lead from the last add's kill rate; reader: kite legs turned back per chase | pending |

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
  first (127, 131); Expunged Gas exempt from the stuck rule (decision 54, as
  round 9 read it).
- No done call.

### Open questions

None.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull, and every `--guide`
check passing in every pull it applies to; then the 10n and 10h checks.

## Round 13 (build `f12edcb70`)

**Read:** window reports `w148-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide` and `--chases` over all 60 pulls of `f12edcb70`
and `--chases` over the 60 of `f6aff54e5`; move, snapshot (`hz`) and note
rows round each catch; add lifetimes and `pp.gate` holds; a pure-pursuit
kite simulation with reserve puddles (scratch).

**Deaths by mechanic:** see Status. 25N Expunged Gas in 25 of 30 pulls,
first at a median 4:29, a catch at 6-9 stacks killing 15-23; 25H first
deaths at a median 1:00 (Eruption), 1:13 (Slime Puddle), wipes at 76-88%.

**Stop rules:** 0 of 10 clean everywhere. Kites picked for the third round
running (11, 12, 13), under decision 54's waiver, for a cause round 12 left.

**Verdict on round 12** (see Fixes): 25N A/B/C closest 36/34/36% to
23/12/32%; 25H 79% to 78/78/76%. Divine Sacrifice and Nitro on kites pass
every pull at both difficulties; Feign Death halved; the kite ordering
failed: 25N kite pulls A9 B10 C9 to A9 B7 C9, 25H A7 B7 C6 to A8 B7 C7,
Expunged Gas 338 to 433.

**Picked, worst first:**

1. Kites, 47 pulls. All 76 catches ended past 34 yd off the centre, 48 of
   them after 5+ legs turning back (33 of 401 uncaught chases; 31 of 64 on
   `f6aff54e5`). 631_3 1:20.160 Icngai: east rim, y 3216-3233 ping-pong
   between the reserve puddle at (4385.6, 3238.5) and a pair at (4386,
   3210), caught at 6, 15 died. 631_4 2:53.103 Icncax: held 6 s at
   (4369-4371, 3245) by the reserve puddle, caught at 6. 631_19 4:19.094
   Icnyag: bombs at (4346.7, 3182.6) and (4349.3, 3178.7) on the south rim,
   caught at 9 after 2.8 s, 23 died. 631_56 1:20.065 Icifab: reserve puddle
   east, caught at 8, 23 died. Cause: `GetPpKiteLeg`'s `puddle` pass needs a
   clear end within 10 yd, and bomb gas counted as hard; a grown puddle or a
   pair spans more, so the planner fell to `back`, which flips each 3 yd
   replan and pins the kiter. The simulation, slowed cloud: the old rule
   catches 74 of 400 boxed chases (105 flip-heavy), a leg ending in a puddle
   0, with about 0.45 s in puddles. Fix (`PutricideKite.cpp`): puddles and
   bomb gas are soft, and a third forward pass `wade` takes a leg ending in
   them before `back`. Unslowed chases (no abomination 53, under 45 energy
   37) catch in about 5 s whatever the leg: not this fix. Reader:
   `--chases` counts kite legs heading back per chase and lists those with
   5+, tested.
2. The gate, 31 of 40. Every hold ran to the 45 s cap: adds die 1-8 s
   before the next cast, inside the fixed 10 s lead, so the gate went from
   an add to the next experiment until the cap pushed with an add up. The
   push needs 4-15 s (median 13.5) at the raid's add kill rate, so a 10 s
   lead also pushed too late when he was far from 80%. Fix:
   `TrackAddKills` (`PutricideTick.cpp`) takes the last add living 5 s+ as
   its max health over its life; `PushLeadMs` (`PutricideTargets.cpp`)
   leads by the time that rate needs to bring him to 80% or 35%, plus 1 s,
   30 s at most, 10 s before any add died. Replayed on these traces, 6 of 46
   holds push before the cap, each by estimate reaching 80% before the next add
   (631_2, 631_4, 631_7, 631_11, 631_14, 631_19); the rest still meet the
   cap, the add cycle leaving no window.

**Not picked:** first puddles 11, table side 10, green side 9, the P3
route 6, Feign Death 5, Blink 5, plague holders 5, ride 3, smallest puddle
2; 25H's main tank dying at 1:00-1:10. Next round reads them worst first.

**Shared code:** none.

**Next window should show:** `pp.kite` `wade` legs where `back` ones were,
`--chases` chases turned back 5+ times well under 54 (25N) and 27 (25H),
catches above 2 stacks under 52 of 282 and 24 of 195, Expunged Gas well
under 433 on 25N, Slime Puddle deaths not rising; holds pushing before the
45 s cap in some pulls and "no add at a transition" under 31 of 40;
Divine Sacrifice and Nitro still passing every pull.

**Questions:** none.

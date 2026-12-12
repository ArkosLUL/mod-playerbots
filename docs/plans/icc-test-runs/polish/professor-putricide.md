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
  within 10 yd 96-99% hit, past 25 yd 16-20%. The adhesive's target is
  picked at the end of its 3 s cast, a channel that prepares in the ooze's
  channel slot; with the raid on the ooze's spawn its first eruption comes
  about 0.4 s after that. Blink and Demonic Circle move a rooted victim but
  leave the root on.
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
- A bot preparing a cast runs no triggers until the cast ends: a kiter,
  rooted hunter or dealt paladin mid-cast reacts only once woken.
- Gate timing: an add spawns about 7.6 s after the experiment cast and lived
  20-35 s on `f6aff54e5`; with experiments 36-38 s apart the next one's 10 s
  hold starts before the add dies, so holds run to the 45 s cap. The push
  from 82% to 80% takes about 8 s.
- Mutated Transformation hits all but the driver every 2 s while the
  abomination lives (25N 2.9k, 25H 4.4k). The abomination moves at 16 yd/s;
  a spit costs 45 energy, 12 eats.
- Healers: never under 20% mana alive, casting 93-100% of their time, mostly
  group heals; moving about half the time under 80% raid health.
- Mutated Plague: removal heals him per stack whether by expiry or death.

### Status on the newest build (`f6aff54e5`)

Clean kills of 10, closest boss health; five healers, the video guide's
tactics. Melee wore Giant Slayer there, which does nothing in ICC (decision
135).

| Design | 25N | 25H |
|---|---|---|
| A | 0/10, closest 36% | 0/10, closest 79% |
| B | 0/10, closest 34% | 0/10, closest 79% |
| C | 0/10, closest 36% | 0/10, closest 79% |

25N median 6:18 (4:41 on `f094c7a60`, 9:31 on `f1cd37a61`), 25H 2:42
(2:37); P3 reached in 1 pull. Deaths, 25N: Expunged Gas 338 (26 of 30
pulls, 11.3 a pull; 553 on `f094c7a60`, 142 on `f1cd37a61`),
Transformation 144, his melee 142, Eruption 139, Bloat 83, Mutated Slime
37, Choking Gas Explosion 29. 25H: Eruption 228, Expunged Gas 226,
Transformation 151, his melee 136, Bloat 89, Slime Puddle 52, Unbound
Plague 26.

### Open failures, ranked

Pulls missed by `--guide` on `f6aff54e5`, 25N + 25H:

1. **Gas cloud kited** 48 of 60 (25N A9 B10 C9, 25H A7 B7 C6): 25N 42 of
   280 chases caught above 2 stacks, 25H 22 of 158 (`f1cd37a61` 11 of 178,
   31 of 199). Round 12: kiters bounce at the wall, start late mid-cast.
2. **Divine Sacrifice on eruptions** 33 (25N 6/6/7, 25H 6/6/2): round 11's
   deal on the adhesive cast never fired; round 12.
3. **The gate**: 31 of 37 pulls reaching a transition. Holds hit the 45 s
   cap (Fight model); next: why adds live 20+ s.
4. **Smallest puddle** 19: mostly the reader's twin window (round 12); real
   misses 2, the latch keeping an older puddle after a newer pair lands.
5. **Nitro on kites** 17: a kite walk refused behind the kiter's own dodge;
   round 12.
6. **Feign Death** 10 of 39: 3 mid-cast (round 12), 1 mid-Volley, 1 a
   65 ms root. **Blink** 4 of 52: not mid-cast, Blink never due by the
   bot's rule (round 12 review).
7. **Table side** 9, **first puddles at a wall** 9 (25H C 5), **green side**
   5, **ride** 1.
8. Deaths besides the kites: Eruption 367, Transformation 295, his melee
   278, Bloat 172.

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
| 11 | Back out round 10's kite changes; every dodger clears a re-picking cloud; Divine Sacrifice dealt on the adhesive cast; the holder's stand re-aimed until he reaches the spot | partly: 25N Expunged Gas 18.4 to 11.3 a pull, catches above 2 stacks 53/199 to 42/280, 25H 33/139 to 22/158; Nitro failing 60 to 17 pulls; 1 catch from a start within 15 yd; first puddles 25 to 9; the cover on the cast dead (28 to 33) |
| 12 | Divine Sacrifice off the adhesive's channel slot, the dealt paladin woken; kiters, feigners and blinkers woken out of a preparing cast; kite legs keep on through a puddle before turning back; the kite walks forced, Nitro after the walk, a dodge takes over a leftover kite leg; reader: puddle twins up to 5 s | pending |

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
  first (127, 131); Expunged Gas exempt from the stuck rule (decision 54, as
  round 9 read it).
- No done call.

### Open questions

None.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull, and every `--guide`
check passing in every pull it applies to; then the 10n and 10h checks.

## Round 12 (build `f6aff54e5`)

**Read:** window reports `w147-professor-putricide-25n-job1.md` and
`-25h-job2.md`; `--guide` and `--chases` over all 60 pulls of `f6aff54e5`,
`--chases` over the 60 of `f1cd37a61`; snapshot, move, cast and note rows
round each catch, bare eruption and Feign Death miss.

**Deaths by mechanic:** see Status. 25N: Expunged Gas in 26 of 30 pulls,
a catch at 7 stacks killing 13-17; 25H wipes in P1 at 79-83%.

**Stop rules:** 0 of 10 clean everywhere. Kites are picked again under the
waiver round 9 recorded, for causes no earlier round touched.

**Verdict on round 11** (see Fixes): 25N A/B/C closest 9.7/60/43% to
36/34/36%, median 4:41 to 6:18, 0 clean; 25H 0, closest 78-79% to 79%.
Re-pick dodge holds (1 catch from within 15 yd); first puddles hold but 25H
C (5); Nitro mostly; the cast cover never fired.

**Picked, worst first:**

1. Kites, 48 pulls.
   - Rim bounce. Kiters started a median 25 yd off the centre (12 on
     `f1cd37a61`) with a median 38 yd gap (28), yet nearly every catch ends
     36 yd off, at the disk's edge; chases turning back on themselves 140,
     19 caught (124, 1 caught on `f1cd37a61`). 631_17 6:48.601: bouncing
     along the east wall between y 3201 and 3228, between reserve puddles
     at (4372.8, 3233.3) and (4388.7, 3184.3), caught at 7, 17 died. 631_10
     8:00.054: pinned by armed bombs at (4388.1, 3215.0), legs alternating
     (4392.55, 3214.35) and (4391.95, 3204.77), caught at 7, 13 died. Cause:
     `GetPpKiteLeg`'s strict pass takes any clear leg, so a puddle ahead
     turns the kiter back into the cloud's path. Fix (`PutricideKite.cpp`):
     forward clear legs (within 90 degrees of the last, away cosine above
     -0.2), then forward through puddles to a clear end (`puddle`), then
     any clear (`back`), then cross; the last direction dropped once the bot
     is no cloud's victim (`Scan`, `PutricideTick.cpp`).
   - Mid-cast start. 13 of 64 caught kiters were preparing a cast as the
     bloat landed; kites started a median 0.6-0.9 s late against 0.22 s.
     631_24 6:03.469 Starfire, 2.04 s, moved 0 yd, 6 died; 631_2 5:36.899
     Arcane Blast, 1.39 s. Fix: `WakeDuties` (`PutricideTick.cpp`)
     interrupts a cloud victim's preparing cast (`WakeFromCast`,
     `PutricideCommon.cpp`).
   - Nitro on a refused walk, 17 pulls: the kite pressed Nitro, then its
     combat-priority walk was refused behind the bot's own forced dodge of a
     re-picking cloud (631_10 1:28.983; 631_31 1:44.616, 2:46.640). Fix
     (`PutricideActions.cpp`): the kite walks forced and presses Nitro once
     the walk is accepted. Review: that forced leg outlives the bloat by up
     to 1.4 s and held off the old kiter's own dodge of the re-picking cloud;
     the dodge now takes it over.
2. Divine Sacrifice, 33 pulls. `AdhesiveCastLeft` read the ooze's generic
   slot, but the adhesive is a channel (AttributesEx 4) and prepares in the
   channel slot: no deal in 162 adhesive casts, so first eruptions at
   0:41-0:47 went bare (631_1: cast 0:39.020, eruption 0:42.093, 25 of 25
   within 15 yd). About 14 victim-path deals came 0.85 s before the eruption
   with the paladin mid-cast. Fix (`PutricideCovers.cpp`): read the channel
   slot while preparing; a dealt paladin whose preparing cast ends later
   than 0.5 s before the eruption is woken.
3. Feign Death, 10 of 39: rooted hunters preparing a cast. 631_18 Steady
   Shot from 3:42.724 (root 3:42.368, eruption 3:44.325); 631_38 Revive Pet
   (8.75 s) from 0:50.883, root 0:51.334, eruption 0:52.380; 631_5 a melee
   hunter erupted on at once. Fix: `WakeDuties` wakes a rooted hunter with
   Feign Death due, and a rooted mage or warlock with Blink or Demonic
   Circle due (Blink 4 of 52). Review: only 631_18, 631_38 and 631_43 missed
   it mid-cast. 631_31 2:49.444 was mid-Volley, a channel: `CanCastSpell`
   refuses any spell during one, so neither the trigger nor the wake fires;
   631_10 7:51.497 was a 65 ms root. The Blink misses are no cast either:
   631_16 0:59.379, 631_49 0:48.517 and 631_55 0:50.731 cast on while
   rooted, so Blink was never due by the bot's rule; `--guide` takes the
   stackers' centre at the root, the bot after they start walking in.
   Settle which is right before fixing either.
4. Smallest puddle, 19: mostly the reader, a twin landing past
   `PUDDLE_TWIN_MS` (1 s); now 5 s, tested. Real misses 631_42 3:12.9 and
   631_44 2:39.7 (after a new driver's drink): the eat latch keeps an older
   puddle once a newer pair lands. Left open.

**Not picked:** the gate, 31 of 37 (Fight model; 631_17: hold 1:13.7, push
1:58.85, 80% at 2:06.8 with an ooze up), next round reads why adds live 20+
s; table side 9, first puddles 9, green side 5, ride 1.

**Shared code:** none.

**Next window should show:** "Divine Sacrifice on eruptions" failing well
under 33, first eruptions dealt during the adhesive cast; "Nitro on kites"
passing every pull; `pp.kite` `puddle` legs and few `back`, catches above 2
stacks toward `f1cd37a61`'s 6% (25N 15%, 25H 14% now), kites starting
within 0.3 s even mid-cast; no Feign Death missed mid-cast (channels,
instant roots and Blink stay open);
"smallest puddle first" only on real misses. The enchant fix (decision 135)
lands in the same window, so damage and timings shift too.

**Questions:** none.

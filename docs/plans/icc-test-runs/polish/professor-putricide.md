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
  Tear Gas and he resumes 18-29 s after 80%; on heroic he walks to his table
  and stands there passive, both oozes picking any player, and resumes 40-51
  s after 80% (`--transition`). P3: Mutated Plague tank swaps, abomination
  gone, live adds stay. Berserk at 10 min.
- Most hits are Nature and Shadow, meeting the lower resistance; Unbound
  Plague, the bomb gas and its explosion and Mutated Plague's raid tick are
  Shadow only.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s after
  the adhesive lands; its next adhesive lands 4.0 s later. The eruption (25N
  165.75k, 25H 243.75k) is split over every unit within 10 yd of the ooze,
  pets included, and knocks them back. Within 10 yd as the adhesive lands
  96-99% of stackers are hit, past 25 yd 16-20% (`3a80eba9f`). The adhesive
  is a 3 s channel whose target is picked at its end. Blink and Demonic
  Circle move a rooted victim but leave the root on. Hand of Protection
  blocks Feign Death.
- Divine Sacrifice (64205) has a 2 min cooldown: a paladin covers at most one
  eruption in 2 min.
- Cloud: 8.05 yd/s against the kiter's 7, reaching it at 9.4 yd; unslowed
  catches come in 5-10 s whatever the route. Nitro Boosts or Regurgitated
  Ooze (20 s, -50%) save a chase. Caught at s stacks, Expunged Gas hits the
  raid for the per-stack amount (25N 1.5k) times s(s+1)/2. The bloat's own
  ticks kill an unhealed kiter in 2-3 ticks; under a slowed cloud the kiter
  lives if it stays in heal reach. A cloud re-picks 1 s after a catch, a
  bloat run out or a kiter's death, then casts a 3 s Gaseous Bloat.
- Puddles: 7 stacks at spawn, +1 every 1.5 s to 50, radius 2.5 x (1 + 0.2 x
  stacks): 6 yd, 17.5 at 30 (the next pair), 27.5 at 50; they box a kiter at
  the 36 yd rim. Slime Puddle (25N's hit is named Mutated Slime) costs
  5.4-7.2k a second.
- Eat budget: each live puddle grows 0.67 stacks a second; an eat takes 3,
  and the driver ate about 25 a minute (0.42 a second) on both `50b75b0cb`
  and `bb27ea40b`. It keeps up only with puddles eaten as they land.
- A bot preparing a cast runs no triggers until the cast ends.
- Gate (heroic only): an add spawns about 7.6 s after the cast and lives a
  median 24-28 s; the push 82% to 80% takes a median 13.5 s; a 45 s hold
  costs him about 1.3%.
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); 16 yd/s; a spit costs 45 energy, an eat gives 4 and
  costs it about 4.85k (25N) or 6.2k (25H) of Slime Puddle; nothing heals
  it. A new abomination starts at 0 energy.
- Tanks: warlock bots soulstone them; a soulstoned bot tank stands up 0.2-0.6
  s after dying.
- Healers: never under 20% mana alive, casting 93-100% of their time; moving
  about half the time under 80% raid health.
- Mutated Plague: removal heals him per stack whether by expiry or death.

### Status on the newest build (`bb27ea40b`, round animated's code)

Clean kills of 10, closest boss health.

| Design | 25N | 25H |
|---|---|---|
| A | 0/10, closest 74% | 0/10, closest 78% |
| B | 0/10, closest 72% | 0/10, closest 79% |
| C | 0/10, closest 73% | 0/10, closest 78% |

25N median 3:10 (5:58 on `50b75b0cb`), boss health median 79-83% per
design; 25H median 2:56 (6:12), 78-81%. No pull reached P3. Deaths, 25N:
Mutated Slime 337 (225), Transformation 174 (104), Eruption 136 (128), his
melee 119 (146), Expunged Gas 64 (151), Bloat 41, Adhesive 23, Malleable
Goo 21. 25H: Slime Puddle 359 (204), Eruption 204 (146), Transformation 153
(129), his melee 70 (118), Expunged Gas 43 (108), Bloat 39, Unbound Plague
31.

### Open failures, ranked

Pulls missed by `--guide` on `bb27ea40b` (60 pulls; 25N, 25H):

1. **Abomination out of puddles** 59 (29, 30), **236 by his table** 60,
   **237 stacked before the pick** 16 of 16: decision 235's hold outgrows
   the eat budget and floods the room (round 20). Question 1.
2. **Healers off the ooze stack** 48 (26, 22): slot healers' slots lie in
   eruption reach. Round 20's eruption dodge.
3. **Kiters healed** 48 (24, 24). Not root-caused.
4. **No add at a transition** 14 of 16 heroic, the gate held 36-71 s. Not
   root-caused.
5. **242 slash while eating** 13 of 52 (1-14 eats in reach a pull). Not
   root-caused.
6. **Gas cloud kited** 14, **240 Blink** 11 of 42 (round 20 widened it),
   **first puddles at a wall** 11, **ride** 8, **Divine Sacrifice** 7.
7. **237 melee off a picking cloud** 2, **237 kited through** 2 of 14,
   **table side** 2, **lust** 1 of 1.
8. Unmeasured, no P3: plague holders, 238, 239, P3 covers.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1 | Stack, plague and kite walks take over a same-priority booking | holds |
| 1 | Spit only on a cloud chasing above 2 stacks, never under Tear Gas | holds |
| 3 | With no spot clear, move the spot only for 2 yd more clearance | holds |
| 5 | An ooze spit from 45 only once every cloud's slow covers its chase | holds |
| 7 | Stackers stay where they stand until the ooze dies (`pp.stay`) | holds on 25N; costs reach |
| 8 | A staying healer keeps heal reach of the player he hits | holds on its measure |
| guide | The video guide (decision 62) | 25N 8 clean kills on `f1cd37a61`; the gate fails most pulls |
| 10 | Covers, holder heals, soulstones, pets | hold (its layout replaced in `animated`) |
| 11 | Dodgers clear a re-picking cloud; Divine Sacrifice on the adhesive cast; the holder's stand re-aimed | partly |
| 12 | Divine Sacrifice off the adhesive's channel; casts woken; kite walks forced, Nitro after | holds |
| 13 | Kite legs wade through puddles and gas before turning back; the gate's lead from the add kill rate | kite legs hold; gate partly |
| 15 | A riding tank waits up to 3 s on a dead tank's pending rise; `close` on a far cloud | holds |
| 16 | The driver out of other puddles (`leave`); the gate on heroic only; the class Hand of Protection blocked; Blink off a covered landing | holds; Feign Death 5 to 1 |
| 17 | Heal first only on a slowed cloud's kiter; Ice Block blocked for a kiter | holds |
| 18 | Slowed-chase kite: `hold` or the `reach` leg nearest the healers | holds |
| 19 | Two slot healers (215); no eat past 100 energy (217); Aspect of the Wild; burst on both adds; the gate's cap keeps the experiment hold; the phase never falls back; slowed kites clear of other victims | slot healers fail 48 of 60 (round 20) |
| animated | Decisions 235-242 | 235 held 60 of 60 but floods the room; 236 fails 60, the heroic pre-stack 16 of 16; 242 slash 39 of 52, spit hold 16 of 16; 240 11 of 42 |
| 20 | Slot healers dodge eruptions, woken from a cast; Blink turned to ±90 degrees | pending |

### Rejected

- Waiting a booking out; spitting on any cloud once up; snares on the adds
  (set -362); Hand of Freedom on the kiter (nothing slows it); rings round
  the spot at 12 and 22 yd (round 2); stacking during the adhesive's 3 s
  cast (no victim until it ends).
- A smarter kite leg against an unslowed cloud: caught as fast in the sim
  (rounds 4, 13).
- Releasing a far staying healer to its slot (round 8).
- Fury warriors and ferals as sharers: taunts need Defensive Stance or Bear
  Form (rounds guide, animated).
- Dotting the green ooze at a transition before the Variables (round guide).
- Nitro only within 15 yd of the cloud or on long stack walks (round 10):
  kiters reached the bloat on cooldown, and 15 yd is too late.
- The boss as a kite hazard (round 10): kiters at the wall turned back into
  the cloud.
- Spitting past 45 yd (round 13); a healer on the abomination (181).
- Healing every bloated kiter first (round 16): an unslowed one only lives
  to the catch.
- Nitro timing for the 25N unslowed catches (round 19): on cooldown in 1
  of 9 (25H 2 of 11).
- Vanish, Divine Shield or Ice Block on the ooze, color-only picks, the
  warrior sunder split, Revitalize (round animated): the server re-picks
  on none of them, picks any player, stacks Slash with Sunder, and energy
  is not short.
- The leftover cut to 3 yd, round animated's back-out (Mutated Slime 337
  past 225; round 20): the slime comes from held and old puddles growing
  uneaten, and a smaller leftover only adds eats.

### The user's answers in force

- ICC zone buff off (decision 1), 30% on 25H (205); 25n and 25h first,
  then the 10n and 10h checks; two tanks and five healers at 25, two and
  two at 10 (decisions 7, 61).
- The loop runs without asking (decision 12).
- Stackers stay on the ooze's target until it dies (38); two healers stay
  at their slots, at every size (215, 241).
- The video guide's tactics (62): the abomination ridden all of P1-P2 at
  every difficulty.
- The animated guide (235-242): puddle pairs held until the next, then
  trimmed to a regrowing leftover (235, replacing 109's reserve half); him
  tanked beside the puddle being eaten, the raid stacked on him near his
  table (236, replacing 9 and 122's P1-P2 half); heroic transitions stacked
  before the pick, the cloud kited through the stack, melee on a new cloud
  1.5 s (237, heroic only); Unbound Plague passed from the 8th second in
  P1-P2, bouncing in the P3 pack (238); P3 by his table with Pain
  Suppression on sharers (239, replacing 122's P3 half); Blink away from
  the ooze (240, replacing 130); slash while eating, no heroic ooze spit
  from 82%/37%, normal lust after Tear Gas (242). Lanes may tune (243):
  decision 199, the pass second (6-10), the leftover size, the 1.5 s.
- Raid covers in Putricide's own code (74); soulstones behind a setting
  (75), off (132); Mutated Plague holders healed first (76); the first
  puddles at a wall (109); pets on the stack (110); Nitro Boosts on the
  kites (114). Decision 107's skips stay.
- Every mechanic polished until done in every pull it applies to, worst
  first (127, 131); the stuck rule waived for the kites (165).
- A healer bot in reach heals a slowed cloud's kiter first while fewer
  than 2 direct heals are on it, never more than half the other living
  healers (199, narrowing 180).
- The driver stays out of slime puddles except its meal, never eating past
  100 energy; no healer on it (181, 217).
- The hold before each transition and its check run on heroic only (182).
- No done call.

### Open questions

Answered: 10-man slot healers (241).

1. **Drop decision 235's hold: eat each pair whole as it lands?** Holding
   a pair 35 s grows it to 30 stacks (17.5 yd); trimming it and its
   regrowing leftover while older pairs go whole needs about 1 eat a
   second, and the driver manages 0.42. On `bb27ea40b` 20% of puddles were
   gone by the pull's end (71% on `50b75b0cb`), 6.5-7 lived at 2:00 (2),
   the biggest 28 yd; slime deaths rose to 337 (25N) and 359 (25H), and the
   fouled spot left his table, failing 236 and the heroic pre-stack. The
   leftover size can't close that gap. Recommend: eat each pair as it
   lands, whole, keeping 217; 236 and 237 stay. If kept, questions 2-3.
2. **The heroic 1.5 s melee window on every pick, or only a new cloud?**
   Built on every heroic pick with no victim: a re-pick is the same 3 s
   Gaseous Bloat cast as a new cloud's. Recommend keep.
3. **Decision 235 as one trimmed pair?** Only the pair before the newest is
   kept as a regrowing 5 yd leftover; older pairs are eaten whole, so
   leftovers don't pile up across the room. Recommend keep.
4. **The heroic pre-stack 12 yd south of his table, not on him?** The point
   lies in the probed disk, 8 yd from spot 22; fouled or over 13 yd from
   the spot, the stack takes the spot, about 20 yd from him. Recommend
   keep.

## Round 20 (build `bb27ea40b`, round animated's code)

**Read:** window reports `w157-professor-putricide-25n-job3.md` and
`-25h-job4.md` (30 valid pulls each); `--guide` over all 60; the new
`--puddles` over them and the 60 of `50b75b0cb`; scratch counts of eats,
slime hits by puddle age, energy, slot healers' distance to victims, Blink
landings.

**Deaths** (25N, 25H): Mutated Slime/Slime Puddle 337, 359; Transformation
174, 153; Eruption 136, 204; his melee 119, 70; Expunged Gas 64, 43; Bloat
41, 39. Wipes 2:04-4:39, none under 72%.

**1. The puddle flood** (abomination out of puddles 59, 236 60, heroic
pre-stack 16 of 16). A puddle grows 0.67 stacks a second; an eat takes 3,
and the driver ate about 25 a minute on both builds (2374 25N eats in 30
pulls of median 3:10; 4718 in pulls of 5:58). A pair held 35 s reaches 30
stacks: trimming both to 5 yd takes about 16 eats, their leftovers regrow
47 stacks per 35 s (about 16 more), and older pairs still go whole: about 1
eat a second against 0.42. `--puddles`: 58 of 293 25N puddles gone by the
pull's end, 25H 43 of 273 (`50b75b0cb` 410 of 574, 398 of 536); 13903
stacks grown against 6676 eaten (25N; 15561 against 13382); live at 2:00 a
median 6.5-7 (2), the biggest at 28 yd; the abomination over 96 energy in
18-28% of its snapshots, where 217 stops eats. Player slime hits came from
puddles 50-90 s old, 27-29 yd from their centres. The spot leaves 22 as
they foul it (631_75: 22, 24, 20, 25), so 236 fails, and the heroic
pre-stack falls back to a far spot (631_95: him at (4353, 3179)). The
leftover size, the only number 243 lets the lane tune, can't close a 2.5x
gap. Question 1. Round animated's back-out (leftover to 3 yd past 225
Mutated Slime) is met at 337 but not applied: see Rejected.

**2. Healers off the ooze stack** (48). The group's slots lie 3-12 yd off
the spot, so a victim among them puts its ooze within 10 yd of a slot
healer: 631_93 0:45, the victim 4 and 8 yd from both; a healer promoted to
slot healer as one became the victim stood 4 yd from it (631_63 2:43). Fix:
a slot healer's hazards (`HazardsFor`, `EruptionHazards` in
`PutricideDodge.cpp`) gain 12 yd round the point 4 yd from each ooze's
victim toward its ooze, cutting a cast (`eruption`); `IsSlotHealer` leaves
`PutricideStack.cpp`'s anonymous namespace. The ooze erupts within 5 yd of
its victim, 10 yd round itself. A preparing cast runs no triggers, so
`WakeDuties` (`PutricideTick.cpp`) interrupts a slot healer's cast inside
one (review: 329 slot healers stood in one at the landing on `bb27ea40b`,
eruptions a median 2.9 s later).

**3. 240 Blink** (20 of 38 on the old reader). Of 21 mages staying, 10 had
no 20 yd landing in the room 5 yd farther at any bearing (at the wall, the
ooze from inside); of the other 11, 9 had every landing up to ±45 degrees
under an estimated puddle. Fix: `BLINK_OFFSETS` adds ±67.5 and ±90
(`PutricideStack.cpp`); the reader no longer fails a mage with no landing in
the room by its geometry: 11 of 42 fail.

**Reader:** `--puddles` (above); `--wear` counts Slime Puddle; 242 slash
n/a with no eat in reach (9 pulls failed on 0 of 0); 240 as above. Tests.

**Verdict on round animated** (by mechanic, both modes alike): 235 pairs
held 60 of 60 as built, but the room floods (above); 236 fails 60 (3-9% of
P1-P2 by the table before and after); 237 pre-stack 16 of 16, kited through
12 of 14, melee off a picking cloud 28 of 30; 242 slash 39 of 52 (0-2 of
7-30 before), no ooze spit 16 of 16, lust 0 of 1; 240 11 of 42; 238 and
239 unreached.

**Next window should show:** `healers off the ooze stack` failing at most
15 of 60, with slot healers' `pp.dodge` `eruption` rows; 240 at most 5
mages staying with a landing in the room, every jump landing farther. The
flood, 236 and the pre-stack stay until question 1. Back-outs: the
eruption dodge off if Eruption deaths pass 160 (25N) or 240 (25H) or the
slot healers' healing a second (`--healers`) falls by a fifth; Blink back
to ±45 degrees if a jump lands no farther from its ooze.

**Shared code:** none. **Questions:** State 1.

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
- Puddles: radius 2.5 x scale + 1 yd, the scale growing 20% every 1.5 s (6
  yd at spawn, about 17 by the next pair); they box a kiter at the 36 yd
  rim. Slime Puddle (25N's hit is named Mutated Slime) costs 5.4-7.2k a
  second.
- A bot preparing a cast runs no triggers until the cast ends.
- Gate (heroic only): an add spawns about 7.6 s after the cast and lives a
  median 24-28 s; the push 82% to 80% takes a median 13.5 s; a 45 s hold
  costs him about 1.3%.
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); 16 yd/s; a spit costs 45 energy, an eat gives 4 and
  costs it about 4.85k (25N) or 6.2k (25H) of Slime Puddle; nothing heals
  it. On `50b75b0cb` it cast Eat Ooze 212-295 times and Mutated Slash 93-143
  a pull, never both within a second. A new abomination starts at 0 energy.
- Tanks: warlock bots soulstone them; a soulstoned bot tank stands up 0.2-0.6
  s after dying.
- Healers: never under 20% mana alive, casting 93-100% of their time; moving
  about half the time under 80% raid health.
- Mutated Plague: removal heals him per stack whether by expiry or death.

### Status on the newest build (`50b75b0cb`, round 19's code)

Clean kills of 10, closest boss health; the round-19 code, before round
`animated`'s.

| Design | 25N | 25H |
|---|---|---|
| A | 0/10, closest 34% | 0/10, closest 12% |
| B | 0/10, closest 44% | 0/10, closest 36% |
| C | 0/10, closest 18% | 0/10, closest 34% |

25N median 5:58 (8:38 on `72e8bfe59`), boss health median 51-63% per
design; 25H median 6:12 (4:33), 45-51%. Deaths, 25N: Mutated Slime 225
(189), Expunged Gas 151 (49), his melee 146 (378), Eruption 128 (92),
Transformation 104 (70), Bloat 52, Choking Gas Explosion 47, Malleable Goo
40. 25H: Slime Puddle 204 (61), Eruption 146 (202), Transformation 129
(141), his melee 118 (144), Expunged Gas 108 (254), Malleable Goo 73, Bloat
64, Unbound Plague 31.

### Open failures, ranked

Pulls missed by `--guide` on `72e8bfe59` (60 pulls), then what the four
`50b75b0cb` pulls read showed:

1. **Abomination out of puddles** 41 of 60; 45-58% off its meal in 4 of 4.
   Round `animated` replaced the reserve (decision 235).
2. **Kiters healed** 36: 25H slowed kiters mostly die at a wipe's first
   tick.
3. **Gas cloud kited** 26: 25N 9 catches above 2 stacks, all unslowed;
   25H 23.
4. **Healers off the ooze stack** (round 19's 215): 4 of 4 `50b75b0cb`
   pulls, 4-6 eruptions a pull missing fewer than 2 living healer bots.
   Not root-caused.
5. **Plague holders healed** 18; **first puddles at a wall** 11; **no add
   at a transition** 10 heroic.
6. **Table side** 3, **Blink** 2 (now read as 240), **ride** 1, **P3
   covers** 1, **pets** 1.
7. Deaths besides: Mutated Slime and his melee.

The decision lines 235-242 have old-build baselines only (round below).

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
| 19 | Two slot healers (215); no eat past 100 energy (217); Aspect of the Wild; burst on both adds; the gate's cap keeps the experiment hold; the phase never falls back; slowed kites clear of other victims | not judged; slot healers fail 4 of 4 read pulls |
| animated | Decisions 235-242 (round below) | pending |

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

1. **The heroic 1.5 s melee window on every pick, or only a new cloud?**
   Built on every heroic pick with no victim: a re-pick is the same 3 s
   Gaseous Bloat cast as a new cloud's. Recommend keep.
2. **Decision 235 as one trimmed pair?** Only the pair before the newest is
   kept as a regrowing 5 yd leftover; older pairs are eaten whole, so
   leftovers don't pile up across the room. Recommend keep.
3. **The heroic pre-stack 12 yd south of his table, not on him?** The point
   lies in the probed disk, 8 yd from spot 22; fouled or over 13 yd from
   the spot, the stack takes the spot, about 20 yd from him. Recommend
   keep.

## Round animated (decisions 235-243, baseline `50b75b0cb`)

**Read:** brief round 2, `tactics/professor-putricide.md` (38 rows),
decisions 225-243; `--guide` on 631_22 and 631_17 (25N) and 631_59 and
631_51 (25H) of `50b75b0cb`; `raidtest.py report` for that build; Eat Ooze
and Mutated Slash counts, Bloodlust against Tear Gas, cloud cast rows
(scratch).

**Built:**
- 235: puddles grouped into pairs by first sight (`UpdateEating`; `RoleOf`
  in `PutricideState.cpp`): the newest pair `Held` 35 s or until
  the next shows, then its `Store` trimmed (`trim`) to a 5 yd leftover;
  `Old` pairs eaten whole; the meal is the edible puddle whose edge is
  nearest the spot (`PutricideAbomination.cpp`).
- 236: spot 22 (4356.64, 3242.78) from the pull, the clear spot nearest
  the table after a fouling (`TableSpot`, `UpdateSpot` in
  `PutricideStands.cpp`); an eaten puddle fouls only within radius + 5; the
  holder's flank stand beside an eaten puddle within 10 yd (`FlankStand`);
  group 3-12 yd round anchor 6, back row 18.
- 237 (heroic): `PreStacking`/`PreStackPoint` (`PutricideStack.cpp`) at
  (4356.30, 3250.90, 389.40), else the spot; a transition's slowed kite
  ends its legs nearest the stack, eruption zones off
  (`PutricideKite.cpp`); melee keep a victim-less cloud until 1.5 s into its
  bloat cast (`CloudHittable`, `Add::early`).
- 238: P3 `bounce`: no receivers (`UpdateReceivers`), no carrier hazard
  (`HazardsFor`), carriers keep slots and stack; the P3 pack 2.5 yd apart,
  anchor 14, 10-17 yd. The pass stays at tick 8.
- 239: spot 34 (his table) in P3 with the drink stand as tank stand;
  `icc putricide pain suppression` (`GetPpPainTarget`, `PainProtector` in
  `PutricideTanks.cpp`), its cut in `CanShare`.
- 240: `GetPpVictimBlink`: away from an ooze 15+ yd off, 20 yd, 5+ yd
  farther; the circle 10+ yd farther.
- 241 was built in round 19.
- 242: slash whenever in reach (`PpAbomPlan::slash`); no heroic ooze spit
  under the gate; normal lust once he resumes after 35%, else 30 s in
  (`IccPutricideBurstWindow`, `resumedMs`).
- Tunables (243): leftover 5 yd, pass tick 8, 1.5 s; decision 199 as is.

**Answers replaced:** 9 (236), 109's reserve half (235), 122 (236 and
239), 130 (240); the boss doc's rows cite them `(through 50b75b0cb)`.

**Skipped:** the feral stack-taker (Growl needs Bear Form), Vanish and
Divine Shield on the ooze, color-only picks, the sunder split, Revitalize
(Rejected).

**Dead code removed:** the reserve (`reserve`, `RESERVE_*`, `draw`),
`StackGroupCentre`, `HomeSpot`, `NearestClearSpot`, `NextRouteSpot`,
`SpotCandidate`, `routeStarted`, `RING_SPOTS`, `ROUTE_START`,
`WAIT_RING_BEFORE`, `PP_SPOT_GREEN`/`OPENING`/`P3_WAIT`, the old group
radii; the reader's eat order, green side, route, wall drag, P3 wait and
old Blink lines with their constants.

**Review fixes:** `CloudHittable` first let melee stay on a heroic cloud at
2 stacks with a victim; now only a victim-less one. Melee then hit every
heroic cloud's re-pick and left the pre-stack for a cloud 45 yd off: now
only a transition's first pick (`pickedClouds`) that they reach by 1.5 s
into its bloat (`FreshCloud`, also their target over the ooze). The P3
pack is heroic only; Pain Suppression's planned cut drops from the share
model inside 1.2 s until it lands. `--guide` 235 also fails with no `trim`
by pair 3, 237 counts melee within 15 yd of a new cloud never hitting it,
239 takes Penance casters as priests.

**`--guide` baselines** (631_22, 631_17 25N; 631_59, 631_51 25H):

| Line | 631_22 | 631_17 | 631_59 | 631_51 |
|---|---|---|---|---|
| 235 pairs held | 38/39 early | 27/32 | 33/33 | 22/23 |
| 236 by his table | 3%, 16 yd | 3%, 16 | 8%, 16 | 9%, 17 |
| 242 slash eating | 1/16 | 2/8 | 1/30 | 0/7 |
| 242 no spit 82/37 | n/a | n/a | pass | 2 spits |
| 237 stacked | n/a | n/a | 6 yd, 65 off | 8/66, 6/72 |
| 237 kited through | n/a | n/a | pass 1 yd | 12, 14 yd |
| 237 melee off cloud | n/a | n/a | pass | pass |
| 239 P3 by table | n/a | 64 yd | n/a | 80 yd |
| 239 Pain Suppression | n/a | n/a | n/a | pass 1/1 |
| 238 P3 bounce | n/a | n/a | n/a | 4 passes |
| 242 lust after gas | no lust | 1.1 s in | n/a | n/a |
| 240 Blink away | 1 stayed | pass | 1 stayed | 3 stayed |

**Next window should show:** every decision line passing where it applies:
no early eat and `trim` written; 50%+ of P1-P2 within 30 yd of his table,
the ranged 15 yd or less from him; 80%+ of in-reach eats slashing; no ooze
spit at 82-80% or 37-35%; the heroic stack 4 yd or less spread within 15
yd of him, the kiter within 10 yd of the victim, no melee hit 2.5-3 s into
a pick, melee near a transition's new cloud hitting it; his first P3 swing
within 10 yd of his table; Pain Suppression or a hand on every share; no
P3 pass walk; 25N lust after the gas; no mage staying. Watch: Mutated
Slime (25N 225) with the tank beside eaten puddles, eruption deaths in the
denser group, Expunged Gas on heroic melee. Back-outs: the leftover to 3
yd if Mutated Slime rises past 225 (25N); the 1.5 s to 1.0 s if a heroic
catch follows a pick within 15 yd of a melee bot.

**Shared code:** none. **Questions:** State 1-3.

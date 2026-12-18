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
  the adhesive lands (0.6-1 s for a victim picked near it); its next
  adhesive lands 4.0 s later. The eruption (25N 165.75k, 25H 243.75k) is
  split over every unit within 10 yd of the ooze, pets included, and knocks
  them back. Within 10 yd as the adhesive lands 96-99% of stackers are hit,
  past 25 yd 16-20% (`3a80eba9f`). The adhesive is a 3 s channel whose
  target is picked at its end. Blink and Demonic Circle move a rooted victim
  but leave the root on. Hand of Protection blocks Feign Death.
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
  stacks): 6 yd, 17.5 at 30, 27.5 at 50; they box a kiter at the 36 yd rim.
  Slime Puddle (25N's hit is named Mutated Slime) costs 5.4-7.2k a second.
- Eat budget: each live puddle grows 0.67 stacks a second; an eat takes 3
  (the whole puddle at 3 or fewer), and the driver ate about 25 a minute
  (0.42 a second) on `50b75b0cb`, `bb27ea40b` and `fffd5c2d1`. A pair eaten
  as it lands takes 6-8 eats of the 14 a 35 s cycle allows; held 35 s it
  reaches 30 stacks and the room floods. Energy leaves only by a 45 energy
  spit, and from 96 it eats nothing (217).
- A bot preparing a cast runs no triggers until the cast ends.
- Gate (heroic only): an add spawns about 7.6 s after the cast and lives a
  median 24-28 s; the push 82% to 80% takes a median 13.5 s; a 45 s hold
  costs him about 1.3%.
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); 16 yd/s; an eat gives 4 energy and costs it about
  4.85k (25N) or 6.2k (25H) of Slime Puddle; nothing heals it. A new
  abomination starts at 0 energy. Its slashes land at p50 4.0 yd (p90 5.2,
  max 7.3) on an add, 5.7 (9.0, 11.8) on him.
- Tanks: warlock bots soulstone them; a soulstoned bot tank stands up 0.2-0.6
  s after dying.
- Healers: never under 20% mana alive, casting 93-100% of their time; moving
  about half the time under 80% raid health. A priest in Spirit of
  Redemption counts alive for 15 s.
- Mutated Plague: removal heals him per stack whether by expiry or death.

### Status on the newest build (`fffd5c2d1`, round 20's code)

Clean kills of 10, closest boss health.

| Design | 25N | 25H |
|---|---|---|
| A | 0/10, closest 65% | 0/10, closest 79% |
| B | 0/10, closest 74% | 0/10, closest 79% |
| C | 0/10, closest 67% | 0/10, closest 78% |

25N median 2:53 (3:10 on `bb27ea40b`), boss health median 82-84% per
design; 25H median 2:54 (2:56), 80-81%. No pull reached P3. Deaths, 25N:
Mutated Slime 349 (337), Eruption 186 (136), his melee 159 (119),
Transformation 106 (174), Expunged Gas 56 (64), Bloat 34, Adhesive 27. 25H:
Slime Puddle 339 (359), Eruption 248 (204), Transformation 147 (153), his
melee 81 (70), Bloat 35, Unbound Plague 28, Expunged Gas 26 (43).

### Open failures, ranked

Pulls missed by `--guide` on `fffd5c2d1` (60 pulls; 25N, 25H):

1. **Abomination out of puddles** 60 (30, 30), **236 by his table** 59 (30,
   29), **237 stacked before the pick** 10 of 11: the held pairs flood the
   room and drive the spot off his table. Round 21's decision 252.
2. **Kiters healed** 41 (21, 20): boxed by the flood, Mutated Slime and
   Bloat the main killing blows. Expected to fall with 252.
3. **242 slash while eating** 23 (11, 12): a cloud in reach while the kill
   pick is not. Round 21.
4. **Healers off the ooze stack** 22 (12, 10): slot healers stepping out
   too late (a Known gap), a seat held in Spirit of Redemption (round 21).
5. **First puddles at a wall** 19 (9, 10). Question 1.
6. **Gas cloud kited** 9, **240 Blink** 8 (4, 4), **ride** 6 (heroic),
   **table side** 4 (25N), **237 melee off a picking cloud** 4, **no add at
   a transition** 4 of 11 (held 56-72 s), **Divine Sacrifice** 4.
7. **237 kited through** 1, **plague to the ranged** 1.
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
| animated | Decisions 235-242 | 235 floods the room (now 252); 236 and the pre-stack fail; spit hold passes |
| 20 | Slot healers dodge eruptions, woken from a cast; Blink turned to ±90 degrees | healers off the stack 48 to 22, Blink 11 to 8; kept past its Eruption back-out (round 21) |
| 21 | Decision 252: each puddle eaten whole as it lands, the smallest first; eating, the slash takes anything in reach; no stack or seat in Spirit of Redemption | pending |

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
- Each puddle pair eaten whole as it lands (252, replacing 235 and 243's
  leftover size; 235 had replaced 109's reserve half).
- The animated guide (236-242): him tanked beside the puddle being eaten,
  the raid stacked on him near his table (236, replacing 9 and 122's P1-P2
  half); heroic transitions stacked before the pick, the cloud kited
  through the stack, melee on a new cloud 1.5 s (237, heroic only); Unbound
  Plague passed from the 8th second in P1-P2, bouncing in the P3 pack
  (238); P3 by his table with Pain Suppression on sharers (239, replacing
  122's P3 half); Blink away from the ooze (240, replacing 130); slash
  while eating, no heroic ooze spit from 82%/37%, normal lust after Tear
  Gas (242). Lanes may tune (243): decision 199, the pass second (6-10),
  the 1.5 s.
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

Answered: 10-man slot healers (241); puddle pairs eaten as they land
(252, which also retires the one-trimmed-pair question).

1. **Retire decision 109's first puddles at a wall?** Under 236 the raid
   stacks on spot 22 by his table, reaching 12 yd in, so the first pair
   lands 19-28 yd off the middle and `--guide` fails 19 of 60 pulls on its
   24 yd. Keeping it needs the raid off 22 for the first 10 s or the line
   at 18 yd. With every pair eaten as it lands (252), where the first lands
   no longer matters. Recommend: retire it and drop the line.
2. **The heroic 1.5 s melee window on every pick, or only a new cloud?**
   Built on every heroic pick with no victim: a re-pick is the same 3 s
   Gaseous Bloat cast as a new cloud's. Recommend keep.
3. **The heroic pre-stack 12 yd south of his table, not on him?** The point
   lies in the probed disk, 8 yd from spot 22; fouled or over 13 yd from
   the spot, the stack takes the spot, about 20 yd from him. Recommend
   keep.

## Round 21 (build `fffd5c2d1`, round 20's code)

**Read:** window reports `w158-professor-putricide-25n-job3.md` and
`-25h-job4.md` (30 valid pulls each); `--guide` over all 60 on the old and
new reader; `--bursts` and `--healers` over them and the 60 of
`bb27ea40b`; scratch counts of slash ranges, kiter killing blows, slot
healers' seats and the pre-stack.

**Deaths** (25N, 25H): Mutated Slime/Slime Puddle 349, 339; Eruption 186,
248; his melee 159, 81; Transformation 106, 147; Expunged Gas 56, 26;
Bloat 34, 35. All wipes, closest 65% (25N A) and 78% (25H C).

**1. The puddle flood** (abomination out of puddles 60, 236 59, heroic
pre-stack 10 of 11, kiters healed 41). As round 20 found: 58 of 282 25N
puddles gone by the pull's end (25H 40 of 272), a median 7 live at 2:00;
the new 252 line fails all 60, a held pair at 30-32 stacks as the next
lands. The fouled spot leaves 22, in heroic ending on 30 (4356.6, 3180.8):
the pre-stack fell back to it, 28-82 yd from him at his table. Slowed
kiters died boxed in: Mutated Slime 54 and Bloat 47 of 129 killing blows.
Fix, decision 252: `UpdateEating` (`PutricideAbomination.cpp`) keeps its
meal while it lives, else takes the smallest puddle, the edge nearest the
spot breaking a tie; the pair tracking, `RoleOf` and `trim` go
(`PutricideState`, `PutricideTick.cpp`); `PuddlesEaten` counts every puddle
eaten in P1-P2 while someone drives, so `SpotFouled` clears each by 5 yd
and `FlankOf` sets the holder square to any within 10 yd of the spot
(`PutricideStands.cpp`).

**2. 242 slash while eating** (23; 11 under the new reach). 13 of 19
sampled misses had a cloud 3.8-6.9 yd off while the kill pick, the ooze,
stood 25-35 yd away; the rest an ooze about 6 yd off, past melee reach,
which the reader's 8 yd counted in. Fix: eating, the slash takes its kill
pick in reach, else any ooze, cloud, then him (not while passive or the
gate holds) in reach (`SlashInReach`).

**3. Healers off the ooze stack** (22). 20 hits were slot healers stepping
out too late: a victim picked near the ooze erupts 0.6-1 s after the
landing, short of the 12 yd step. 28 were stacking healers, failing only
once a seat was lost: in 631_73 priest 544107 died at 2:11.2 and held its
seat in Spirit of Redemption until 2:26.2. Fix: `BusyElsewhere`
(`PutricideStack.cpp`) counts a bot under Spirit of Redemption (27827)
busy, so it neither stacks nor holds a seat. The late dodge is a Known gap.

**4. First puddles at a wall** (19). Under 236 the group reaches 12 yd in
from spot 22, so the first pair lands 19-28 yd off the middle against the
line's 24. Not a bot fault: question 1.

**Reader:** `252 pairs eaten as they land` replaces `235 pairs held`; the
242 slash reach is 5.5 yd for an add, 8 for him. Tests.

**Verdict on round 20** (25N, 25H): healers off the ooze stack 48 to 22
(26 to 12, 22 to 10), short of 15; Blink 11 to 8 (4, 4), short of 5. The
Eruption back-out is met (186 past 160, 248 past 240) on one build only,
inside the older builds' range (25N 72-182, 25H 146-290); `--bursts`:
eruptions a pull 6.6 to 7.5 and 8.4 to 9.1, sharers each 10.3 to 9.4 and
9.1 to 8.9, deaths each 0.77 to 0.83 and 0.83 to 0.92; healers' healing a
second up to the first death 4.39k to 4.22k and 6.06k to 5.89k, not a
fifth. Kept: no trend yet, and the flood thins the stack.

**Next window should show:** 252 passing in most pulls (0 of 60),
`--puddles` a median 2 or fewer live at 2:00 (7); the abomination's
puddles, 236 and the heroic pre-stack passing in most (0, 1, 1 of 11);
Mutated Slime under 349 (25N), Slime Puddle under 339 (25H); kiters healed
under 41; 242 slash at most 5 (11); healers off the ooze stack at most 15
(22); 240 at most 5 (8). Back-out: the eruption dodge off if Eruption
deaths pass 160 (25N) or 240 (25H) again. No retunes.

**Shared code:** none. **Questions:** State 1-3.

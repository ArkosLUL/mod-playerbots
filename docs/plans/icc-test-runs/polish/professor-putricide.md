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
  s after 80%. `ChangePhase` delays the puddle timer with the abilities (24
  s, heroic 49), so no puddle lands in a transition. P3: Mutated Plague
  every 10 s on his victim, tanks swapped by taunt (30 yd); no abomination
  slows a cloud or eats a puddle; live adds stay. Berserk at 10 min.
- Most hits are Nature and Shadow, meeting the lower resistance; Unbound
  Plague, the bomb gas and its explosion and Mutated Plague's raid tick are
  Shadow only.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s after
  the adhesive lands; then it stands 1 s and channels the next adhesive 3 s,
  picking at the end, so a pick within 5 yd erupts within 1 s (65 of 67
  slot-healer hits, `28862ec37`). The eruption (25N 165.75k, 25H 243.75k) is
  split over every unit within 10 yd of the ooze, pets included, with a
  knockback. Blink and Demonic Circle move a rooted victim, root kept. Hand
  of Protection blocks Feign Death. Divine Sacrifice (64205, 2 min cooldown)
  covers one eruption a paladin.
- Cloud: 8.05 yd/s against the kiter's 7, reaching it at 9.4 yd; unslowed
  catches come in 5-10 s whatever the route. Nitro Boosts or Regurgitated
  Ooze (20 s, -50%) save a chase. Caught at s stacks, Expunged Gas hits the
  raid for the per-stack amount (25N 1.5k) times s(s+1)/2. The bloat's own
  ticks kill an unhealed kiter in 2-3 ticks; under a slowed cloud the kiter
  lives if it stays in heal reach. A cloud re-picks 1 s after a catch, a
  bloat run out or a kiter's death, then casts a 3 s Gaseous Bloat.
- 25H transition cloud: hit only by the Gas Variable half, it lives 46-110
  s (a P1 cloud about 15 s, a P2 one 18-50 s); its re-pick comes about 24 s
  after its first bloat, then every 6-12 s as its kiters die. The driver
  meets 80% with a median 63 energy (30-100, `9423e1ad5`), one spit, so
  the re-pick and early P2 clouds chase unslowed until the puddles resume
  49 s after 80%.
- Puddles: 7 stacks at spawn, +1 every 1.5 s to 50, none while Tear Gas
  holds them, radius 2.5 x (1 + 0.2 x stacks): 6 yd, 17.5 at 30, 27.5 at
  50; they box a kiter at the 36 yd rim. P3's reach 28 yd. Slime Puddle
  (25N's hit is named Mutated Slime) costs 5.4-7.2k a second. P3 opens at
  his table; a puddle fouls spot 34 (radius + 11 yd) 6-61 s after his
  first swing, or by 35% (25N, 3 of 26).
- Eat budget: a puddle grows 0.67 stacks a second, an eat takes 3 (all of
  one at 3 or fewer); the driver eats about 25 a minute, so a pair eaten
  as it lands takes 6-8 of a 35 s cycle's 14 eats. Energy leaves only by
  a 45 spit; from 96 it eats nothing (217). An overlapping twin can cover
  every eating spot (round 26).
- A bot preparing a cast runs no triggers until the cast ends.
- Gate (37% at every difficulty, 82% heroic): an add spawns about 7.6 s
  after the cast and lives a median 24-28 s, dying 0-10 s before the next
  cast; the push takes about 10-13.5 s at the add kill rate. A 45 s hold
  costs a median 1.25% on 25H (`ba5375e96`).
- Abomination: Mutated Transformation hits all but the driver every 2 s
  (25N 2.9k, 25H 4.4k); 16 yd/s; an eat gives 4 energy and costs it about
  4.85k (25N) or 6.2k (25H) of Slime Puddle; nothing heals it, and a new
  one starts at 0 energy. Slashes land within 5.2 yd of an add, 9.0 of
  him (p90).
- Tanks: a soulstoned bot tank stands up 0.2-0.6 s after dying; braked
  (`pp.brake`), one stands still.
- Healers: never under 20% mana alive, casting 93-100% of their time; moving
  about half the time under 80% raid health. A priest in Spirit of
  Redemption counts alive for 15 s.
- Mutated Plague: lasts 180 s, so P3 holds of 3+ applications pile stacks;
  removal heals him per stack whether by expiry or death. A sharer's
  health model reads 0% with no hand or Pain Suppression ready.

### Status on the newest build (`28862ec37`, round 25's code)

Clean kills of 10, closest health.

| Design | 25N | 25H |
|---|---|---|
| A | 5/10, closest wipe 1.3% | 0/10, closest 31% |
| B | 4/10, closest wipe 6.5% | 0/10, closest 41% |
| C | 3/10 (4 kills), closest wipe 6.8% | 0/10, closest 69% |

25N median 8:27; of 17 wipes 3 in P2 (3:50-6:07), 1 at the berserk, 13 in
P3 (9 under 14%). 25H median 3:32, 2 pulls reaching P3.
Deaths, 25N: his melee 176, Mutated Plague 115, Eruption 64, Malleable Goo
56, Mutated Slime 51, Expunged Gas 49. 25H: Expunged Gas 471 (every pull),
Eruption 132, Transformation 115, his melee 83, Bloat 60.

### Open failures, ranked

Pulls missed by `--guide` on `28862ec37`, read by round 26's reader (60
pulls; 25N, 25H):

1. **Gas cloud kited** 34 (4, 30), **kiters healed** 16 (5, 11; 14 in a
   wipe's tail): 25H transition re-picks and early P2 clouds unslowed
   (question 1); a slowed kiter flipping legs at the rim (3 of 5 slowed
   catches), not root-caused.
2. **Healers off the ooze stack** 16 (7, 9): picks within the idle ooze's
   reach (round 26).
3. **No add at a transition** 15 (11, 4): no window before the 45 s cap.
4. **Plague holders healed** 10 (10, 0), **240 Blink** 10 (6, 4): mostly
   jumps landing no farther from the ooze, not root-caused.
5. Divine Sacrifice 6 (4, 2), off-tank in taunt range 6 (6, 0), out of
   puddles 3 (1, 2), 239 2 (1, 1, swings at a wipe), 237 stacked 2, 252 2,
   pets 2, 237 kited through 1, slash 1, table side 1, P3 covers 1.
6. 25N P3 tank deaths: his melee 176 (22 pulls), Mutated Plague 115 (12),
   not root-caused.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1-8 | Walks take over a same-priority booking; spits on a cloud chasing above 2 stacks, off Tear Gas, an ooze last; the spot moves for 2 yd more only; stackers stay (`pp.stay`) | hold; staying costs reach |
| guide | The video guide (62) | 25N 8 clean kills (`f1cd37a61`) |
| 10-13 | Covers, holder heals, soulstones, pets; dodgers clear a re-picking cloud; casts woken; forced kite walks, Nitro after, wading before turning back; the gate's lead | hold, partly; round 10's layout replaced |
| 15-18 | A riding tank waits on a pending rise; `close`; `leave`; Hand of Protection blocked; Blink off a covered landing; heal first, no Ice Block, `hold`/`reach` for a slowed cloud's kiter | hold; Feign Death 5 to 1 |
| 19 | Two slot healers (215); no eat past 100 (217); burst on both adds; the phase never falls back; slowed kites clear of other victims | slot healers fixed in 20 |
| animated | Decisions 235-242 | 235 replaced by 252 |
| 20 | Slot healers dodge eruptions; Blink at ±90 degrees | healers off the stack 48 to 22, Blink 11 to 8 |
| 21 | 252; eating, the slash takes anything in reach | holds: 252 60 to 2, slash 23 to 1 |
| 22 | A P3 bot tank off him walks back into taunt range; 271 | holds: taunt range 23 to 10 pulls |
| 23 | 280, 281; a braked bot's pets off him in the gate | 280 backed out; 281 and pets hold |
| 24 | 280 backed out; a reach-walking P3 tank wades puddles | holds: taunt range 9 to 4 pulls; 82-80% catches 41 to 1, Expunged Gas still 363 |
| 25 | The driver eats from the meal spot least inside other puddles; a slowed kite ranks ends with an onward slowed leg first | partly: out of puddles 26 to 18 (3 read anew), boxed 23/24 to 19/14, slowed catches 7 to 5 |
| 26 | Slot healers keep 12 yd off an ooze picking its victim; 294 | pending |

### Rejected

- Waiting a booking out; spitting on any cloud once up; snares on the adds
  (set -362); Hand of Freedom on the kiter; rings at 12 and 22 yd (round
  2); stacking during the adhesive's cast (no victim until it ends).
- A smarter kite leg against an unslowed cloud: caught as fast in the sim
  (rounds 4, 13); Nitro timing for it (round 19: on cooldown in 3 of 20).
- Releasing a far staying healer to its slot (8); Fury warriors and
  ferals as sharers (guide, animated): no taunt.
- Dotting the green ooze at a transition before the Variables (guide);
  spitting past 45 yd (13); a healer on the abomination (181).
- Nitro only within 15 yd of the cloud or on long stack walks (10): too
  late. The boss as a kite hazard (10): kiters turned into the cloud.
- Healing every bloated kiter first (16): an unslowed one only lives to
  the catch.
- Vanish, Divine Shield or Ice Block on the ooze, color-only picks, the
  sunder split, Revitalize (animated).
- Gas Variable bots in reach of the 25H transition cloud (22): it still
  outlives its re-pick.
- Saving energy from 82% for the transition cloud (280): the P1 cloud
  caught 41 of 67 chases from 82% to 80% (round 24).
- Wider P3 reach rings (24): none had a point the 13 yd ring lacked.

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
  leftover size); the first puddles land where 236 puts them (271).
- The animated guide (236-242): him tanked beside the puddle being eaten,
  the raid stacked on him near his table (236); heroic transitions stacked
  before the pick, the cloud kited through the stack, melee on a new cloud
  1.5 s (237, heroic only); Unbound Plague passed from the 8th second in
  P1-P2, bouncing in the P3 pack (238); P3 by his table with Pain
  Suppression on sharers (239; checked from his first P3 swing until a
  puddle fouls spot 34, 294); Blink away from the ooze (240); slash while
  eating, no heroic ooze spit from 82%/37%, normal lust after Tear Gas
  (242). Lanes may tune (243): decision 199, the pass
  second (6-10), the 1.5 s. The 1.5 s window and the pre-stack 12 yd south
  of his table stay as built (282, 283).
- 280 backed out by its own condition (round 24): the driver spends as
  under 242 again.
- Raid covers in Putricide's own code (74); soulstones behind a setting
  (75), off (132); Mutated Plague holders healed first (76); pets on the
  stack (110); Nitro Boosts on the kites (114). Decision 107's skips stay.
- Every mechanic polished until done in every pull it applies to, worst
  first (127, 131); the stuck rule waived for the kites (165).
- A healer bot in reach heals a slowed cloud's kiter first while fewer
  than 2 direct heals are on it, never more than half the other living
  healers (199, narrowing 180).
- The driver stays out of slime puddles except its meal, never eating past
  100 energy; no healer on it (181, 217).
- The hold before each transition and its check: 82% on heroic only, 37%
  at every difficulty, adds holding it 45 s at most (182, 281).
- No done call.

### Open questions

Answered: 239's check (decision 294, built in round 26).

1. **25H: no heroic ooze spit in P1?** (round 25) On `9423e1ad5` unslowed
   25H transition re-picks and early P2 clouds cost 321 of the 363 Expunged
   Gas deaths (Fight model); on `28862ec37` 48 of 117 25H unslowed chases
   were caught, Expunged Gas 471. The first transition chase ran unslowed
   in 3 of 29 pulls on `9423e1ad5`, each meeting 80% with 30-34 energy
   after a P1 ooze spit at 88-96 (6 pulls spat on one); no 25H eruption
   killed before 80%, and 280 showed the P1 cloud needs its spit from 82%.
   Options: (a) keep; (b) on heroic no ooze spit in P1 either (242 bars it
   from 82%). Recommend (b): no deaths seen to cost, and those pulls keep
   their transition spit.

## Round 26 (build `28862ec37`, round 25's code)

**Read:** window reports `w170-professor-putricide-25n-job1.md` and
`-25h-job2.md` (30 valid pulls each); `--guide`, `--chases`, `--abom` and
`--puddles` over all 60; scratch: spot 34's estimated foul against
`pp.spot` leaving 34 (iccn3 +32.1 s against +31.9, iccn6 +36.8 against
+35.6), the driver's off-meal ticks by whether an eating spot cleared the
other puddle, slot healers at each eruption against the erupting ooze's
adhesive cast, slowed chases' kite legs and kiter deaths by raid dead.

**Deaths** (25N, 25H): his melee 176 (22 pulls), 83; Mutated Plague 115
(12), 0; Eruption 64, 132; Malleable Goo 56 (13), 1; Mutated Slime/Slime
Puddle 51, 6; Expunged Gas 49 (4), 471 (30); Choking Gas Explosion 21, 16;
Transformation 12, 115; Bloat 11, 60; Adhesive 2, 16; Unbound Plague 0, 8.
25N killed 13, 12 clean; wipes 3 in P2, 1 at the berserk, 13 in P3. 25H
closest 31% (icch19, A).

**Verdict on round 25:**

- **Meal spot:** holds, partly. Out of puddles 26 to 18 pulls (target 16);
  read as round 26 reads it, 3. 252 3 to 2. Back-out (252 5+, out of
  puddles 26+) clear.
- **Onward-leg rank:** holds, partly. Boxed slowed chases 23 to 19 (25N) and
  24 to 14 (25H), target under 12 each missed; slowed catches 7 to 5 (met).
  Slowed-chase kiter deaths 34 passed the back-out's 30, but 32 came with
  15-30 of the raid already dead; with 10 or fewer dead, 2 (iccn20; icch30
  2:45). The back-out counted wipe tails: kept, the back-out restated to
  kiter deaths with 10 or fewer dead, 6+.
- 25N clean kills 14 to 12 (target 14), early P2 wipes 6 to 3, berserk
  wipes 2 to 1, 237 kited through 1 (met).

**1. Slot healers stand in an idle ooze's eruption** (healers off the ooze
stack 16 by round 26's reading: 7, 9). Of 67 eruption hits on slot healers
65 came 3.0-4.2 s after the erupting ooze's adhesive cast row: the pick
landed within its reach and it erupted on the next 1 s search. 33 stood
within 12 yd of the ooze as the cast began, most others walked in during
it, back to a slot after the last eruption's dodge (`eruption move 12`,
`hold`). iccn2
1:02.118: Icncac (paladin, slot healer) cast Holy Light back to back 5.7 yd
off, no adhesive row (landed and erupted in one tick), no dodge. Bug:
`EruptionHazards` (`PutricideDodge.cpp`) builds the slot healers' hazard
from an ooze's victim, known only once the adhesive aura lands, at most 1 s
before such an eruption. Fix: a live ooze with no victim is a 12 yd
`eruption` hazard round itself for slot healers, so they step out, their
stand walk refuses a slot inside it, and the tick wakes them from casts.
Every difficulty and size; no other duty changes.

**2. 239's check, built (decision 294).** `guide_p3_table` reads him from
his first P3 swing until the first snapshot with a live puddle's estimated
radius within 11 yd of his table (spot 34's foul, `SpotFouled`), n/a when
that comes first. Puddle stacks no longer grow under Tear Gas (the players'
71615 auras merged, each 20 s at most; `spell_putricide_grow_stacker_aura`
skips its tick under 71618), in `--puddles` and 252 too. On `28862ec37`:
23 pass, 2 fail (iccn10, icch22: his first swing 29 yd off at a wipe), 3
n/a (fouled at 35%), against 27 fails read the old way.

**3. Reader fixes.** `healers off the ooze stack` counted a healer dead
after any death, so a resurrected one never counted (iccn21, iccn8,
icch22): it lives again once a later snapshot shows its health. Out of
puddles counted a tick from a twin covering every spot within the meal's
eating depth (radius less 1.5 yd, 1 at least) as stray; `--abom` now shows
it apart. 1,115k of 1,794k off-meal damage was such; 18 fails to 3 (iccn20
23%, icch16 15%, icch19 10%).

**Not picked:** slowed kiters flipping legs at the rim (iccn22 2:59.9
Icnwag: a `reach` leg north into the rim by the table, then legs west and
east every 200 ms as the gap fell 22 to 10 yd, caught 3:02.6, 23 dead;
icch29 4:48.4 Icifaj: `back` legs west toward the cloud, one east at
4:49.012 dropped 300 ms later, gap 18.8 to 8.8 yd in 2 s): 3 of 5 slowed
catches, but why the east leg is dropped is unread, and ranking reversing
legs last is untried. 25H unslowed re-picks (question 1); no add at a
transition 15 (the cap); Blink 10 and 25N P3 tank deaths, not root-caused.

**Reader:** the above, tests for the Tear Gas pause and spans, the foul and
its n/a, the risen healer and the twin split.

**Next window should show:** healers off the ooze stack at most 6 pulls
(16), slot-healer eruption hits under 20 (67); 239 at most 2 fails, out of
puddles at most 4 (3), 252 at most 3 (2); slowed catches under 7 (5), boxed
slowed chases at most 19 (25N) and 14 (25H); 25N 12+ clean kills, early P2
wipes at most 3. Back-outs: the idle-ooze hazard if healers off the stack
fails 12+ pulls or 25N early P2 wipes pass 3; the onward-leg rank if slowed
catches pass 7 or slowed-chase kiter deaths with 10 or fewer of the raid
dead reach 6. No retunes.

**Shared code:** none. **Questions:** State 1.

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
  picked at the end of its 3 s cast. Blink and Demonic Circle move a rooted
  victim but leave the root on (round 10 check).
- Cloud: 8.05 yd/s against the kiter's 7, reaching it at 9.4 yd; unslowed
  catches come at 7-10 s. Only Regurgitated Ooze (20 s, -50%) saves a chase.
  Caught at s stacks, Expunged Gas hits the raid for the per-stack amount
  (25N 1.5k) times s(s+1)/2: at 6 stacks about 7 die on 25N, at 7 about 13.
  On 25H the bloat's own ticks (1.9k a stack) kill most kiters.
- Mutated Transformation hits all but the driver every 2 s while the
  abomination lives (25N 2.9k, 25H 4.4k): 90%/72% uptime (25N/25H) up to
  the first death driving all of P1-P2 (`3a80eba9f`). The abomination moves
  at 16 yd/s; a spit costs 45 energy, 12 eats.
- Healers: never under 20% mana alive, casting 93-100% of their time, mostly
  group heals; with the raid under 80% they move about half the time, healing
  half as much a second moving. The shared heal pick ranks a member past
  38.5 yd 30 points healthier.
- Mutated Plague: removal heals him per stack whether by expiry or death
  (`AfterEffectRemove`, any mode).

### Status on the newest build (`f1cd37a61`)

Clean kills of 10, median duration, wipe deaths; five healers, the video
guide's tactics.

| Design | 25N | 25H |
|---|---|---|
| A | 2/10 clean, wipes 28-33 | 0/10, 30-34 |
| B | 2/10 clean, wipes 28-32 | 0/10, 29-32 |
| C | 4/10 clean, wipes 30-32 | 0/10, 29-32 |

25N median 9:31 (5:55 on `6e62e1cd2`), 25H 3:23 (2:26). Deaths by the
blow, 25N: his melee 363, Expunged Gas 142, Eruption 47, Mutated Slime 42,
Bloat 25, Mutated Plague 24 (5 pulls), Goo 18, Transformation 16. 25H:
Expunged Gas 256, Eruption 254 (28 of 30 pulls), Transformation 161, Bloat
100, his melee 99, Unbound Plague 25, Adhesive 21.

### Open failures, ranked

1. **Expunged Gas** (398; 25H 256): picked in rounds 4, 5, 8, 9 and guide.
2. **Ooze Eruption** (301; 25H 254): 25N down to 47 with the guide's stack;
   25H unmoved. Round 10's covers and pets answer it.
3. **His melee** (462; 25N 363): half the 25N wipes are the berserk, P3 tank
   deaths end the rest. Round 10's covers, holder heals and P3 wait.
4. **The gate**: an add up at 80% or 35% in 48 of 60 pulls (`--guide`).
5. **Mutated Transformation** (25H 161, from 73) and **Gaseous Bloat** (125).
6. **25N hazards** (Mutated Slime 42, Goo 18, Choking Gas 13); 25N Mutated
   Plague 24.
7. **25H Unbound Plague** (25 in 20 pulls).
8. **Eruption reach**: stackers hit 62-69%, 25-33% starting past 25 yd.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1 | Stack, plague and kite walks take over a same-priority booking | holds |
| 1 | Spit only on a cloud chasing above 2 stacks, never under Tear Gas | holds |
| 2 | One loose ranged group, hunters behind it at 22 yd | holds on reach |
| 3 | With no spot clear, move the spot only for 2 yd more clearance | holds |
| 5 | An ooze spit from 45 only once every cloud's slow covers its chase | holds (the mount rule replaced in round guide) |
| 7 | Stackers stay where they stand until the ooze dies (`pp.stay`) | holds on 25N; costs reach |
| 8 | A staying healer keeps heal reach of the player he hits | holds on its measure |
| guide | The video guide (decision 62): gate, full ride, smallest puddle first, table-side stack, green side, P3 route, receivers, Hand of Protection, Feign Death | 25N holds: 8 clean kills (A 2, B 2, C 4; 0 before), Eruption 208 to 47, Expunged Gas 200 to 142; 25H partial: no kill, wipes 57 s later, Expunged Gas 319 to 256, Transformation 73 to 161. Table side, green side, Hand and receivers pass; the gate fails 48 of 60, the P3 route 19 of 24 |
| 10 | Covers, holder heals, Unbound Plague soulstones (setting), wall opening and reserve, wall spots, P3 wait, pets on the ooze, Nitro budget | pending |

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
- Blink or Demonic Circle to free the ooze's victim: the root stays on
  (round 10, decision 108's check).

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
  soulstones beside the pass line behind a setting (75); Mutated Plague
  holders healed first, the shared pick unchanged (76); the soulstone
  setting on for one 25H window (129); the rooted victim blinks toward its
  stack (108, 130); the first puddles at a wall kept as the
  abomination's reserve (109); pets on the stack once they share (110);
  Nitro Boosts budgeted to the runs that decide deaths (114); P3 far from
  the table, P1-P2 dragged along the walls (122). Decision 107's skips stay.
- No done call.

### Open questions

None.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull; then the 10n and 10h
checks.

## Round 10 (build `f1cd37a61`)

**Read:** window reports `w144-professor-putricide-25n-job9.md` and
`-25h-job10.md`, the window's `--guide` tally, `--summary` of 631_236
(25N kill) and 631_339 (25H); decisions 74-76, 108-110, 114, 122.

**Deaths by mechanic per pull:** 25N kills lose 0-4 (a P3 tank to his
melee, a Transformation or Bloat death); wipes are an Expunged Gas catch at
1:25-7:00 (pulls 1, 2, 4, 5, 6, 9, 10: 13-24 each), an eruption chain
(pull 3: 23), a Mutated Plague spiral (pull 15: 19), or P3 tank deaths and
the berserk at 9:15-10:40 (his melee 19-30 each in 12 pulls). 25H: a median
pull loses about 8 each to Expunged Gas and the Eruption and 5 to
Transformation, wiping at 2:20-4:28.

**Picked:** the round's decisions, no other failure. Checks first:

- 108: the adhesive's root has mechanic 0 (aura 26), so Blink's stun-and-
  root immunity (aura 77, purge by mechanic, `SpellInfo.cpp:1940`) leaves
  it; `Spell::CheckCast` tests a root only for charge, leap back and jumps
  (:6460, :6863, :6876), and Demonic Circle 48020 moves in its aura handler
  (`spell_warlock.cpp:929`). Both move the victim, rooted still: nothing
  built (question b).
- 110: the eruption is `SRC_AREA_ENEMY`, 10 yd, split over every unit hit
  (`SpellEffects.cpp:345`); pets carry Avoidance 32233/65220 (-90%). Traces
  imply 1-13 non-player sharers already (25H 631_339: 21 players hit, 32-34
  units; 25N 631_236: 13 and 17). Built.

**Fix** (one code path at 10/25, normal/heroic, with or without a human):

- 74 `pp.cover`: Divine Sacrifice from a Divine Guardian paladin within 26
  yd of the victim when the ooze is due within 3 s; P3 from 3 stacks, 3
  Divine Sacrifices to 1 Aura Mastery (Shadow aura holder). The class nodes
  blocked; the ICC resist aura's Shadow row wants Aura Mastery.
- 75 `Playerbots.IccPutricideSoulstone` (default 0): a warlock bot within
  28 yd soulstones a heroic Unbound Plague carrier, which then keeps clear
  (`stoned`) and gets no receiver.
- 76 `pp.healfirst`: healers heal the lowest Mutated Plague holder under
  medium health first, at most 2 other heals in flight.
- 109/122: opening spot 20 on a 31 yd wall ring (18-33) until the first
  puddles land, those kept as the reserve (`draw` past 10 yd, 5 under 45
  energy); P1-P2 spot 18 on the wall, moving along it; P3 waits on 30
  opposite his table with the last tank (`pp.waiter`), the brake on its
  threat, then the 16 yd ring from 16.
- 110 `pp.pet`: hunter and warlock pets, not the imp, on the chasing ooze.
- 114: Nitro only on a kite with its cloud within 15 yd unslowed, and on
  stack walks of 15 yd or more (a median 5 a pull spent on every kite leg).
- Shared, additive: the Putricide row in `ICCSeams.cpp`, the setting in
  `PlayerbotAIConfig.h/.cpp` and `conf/playerbots.conf.dist`.
- Reader: `--guide` lines for the wall puddles, wall drag, P3 wait, route
  from 30, eruption covers, P3 covers, holder heals, pets, Nitro and
  soulstones, each tested.

**New coordinates** (navprobe before the merge): wall spots k = 18..33 at
(4356.64 + 31 cos θ, 3211.78 + 31 sin θ, 389.40), θ = 22.5 (k - 18) deg:
18 (4387.64, 3211.78) home, 20 (4378.56, 3233.70) opening, 30 (4356.64,
3180.78) P3 wait; holder stands to about 41 yd off the centre, on 30 about
(4356.6, 3171.5).

**Next window should show:** the new `--guide` lines passing; 25H eruption
deaths (254) and 25N P3 tank deaths down; no Mutated Plague holding ending
in a death; Transformation watched with the reserve eaten last; Nitro
uses only on kites and stacks.

**Verdict on round guide:** see Fixes.

**Questions.** (a) Decision 75 names Mutated Plague, but every guide's
soulstone way is for heroic Unbound Plague, and a Mutated Plague holder's
death heals him like an expiry. Built for Unbound Plague behind the setting
(default off). Recommended: keep it so, and turn the setting on for one
25H window. (b) Blink and Demonic Circle move the rooted victim with the
root on, so they can't free it, only move the eruption. Recommended: blink
the victim toward the stack group's side, so fewer stackers walk; else drop
108.

**Answers** (2026-12-12): both as recommended. (a) The setting goes on for
one 25H window (decision 129). (b) Built on Custom after the merge
(decision 130): `icc putricide victim blink` (emergency, under Feign Death)
blinks a rooted mage bot 20 yd toward its stackers' centre when that is
over 20 yd off and the landing is clear of hazards; a rooted warlock bot
teleports to its Demonic Circle when the circle is 10 yd or more nearer
that centre and clear. Reader: `--guide` line "Blink toward the stack",
tested.

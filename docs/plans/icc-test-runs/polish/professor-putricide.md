# Polish log: Professor Putricide (25N, 25H)

Trace slug `professor-putricide`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-putricide`: the lower spire, Festergut and Rotface set done,
Festergut and Rotface despawned (a pull of theirs sends him to watch), his state
set back to not started so he resets attackable; dropped in his lab at (4356.6,
3185, 389.4); DC engages him on the main tank once he is attackable; the ICC
zone buff is off. Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader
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
  stuns raid and adds with Tear Gas, which also drops a cloud's bloat; the
  heroic one casts two more experiments. P3: Mutated Plague tank swaps,
  abomination gone.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s
  (p25 1.0, p75 2.9) after the adhesive lands; its next adhesive lands 4.0 s
  after the eruption. The eruption (25N 165.75k, 25H 243.75k) is shared
  within 10 yd of the ooze. A stacker's distance as the adhesive lands
  decides whether it shares (`--reach`, 60 pulls on `3a80eba9f`): within
  10 yd 96-99% hit, 10-15 yd 84-88%, 15-20 yd 71-72%, 20-25 yd 45-55%, past
  25 yd 16-20%. The adhesive's target is picked at the end of its 3 s cast,
  so nobody can move early.
- Cloud: 8.05 yd/s against the kiter's 7, and it reaches its kiter at 9.4 yd
  (median snapshot gap before the Expunged Gas, 77 catches on `d98c29b4a`).
  A pure-pursuit sim of the 36 yd kite disk at that reach catches the current
  leg rule and a farthest-endpoint rule alike in a median 7.4 s (9.6 s with
  5 s of Nitro Boosts); real unslowed catches come at 7-10 s, far starts
  sooner (the kiter rounds the wall toward a cloud cutting the middle). Only
  Regurgitated Ooze (20 s, -50%) saves a chase. Caught at s stacks, Expunged
  Gas hits the whole raid for the per-stack amount (25N 1.5k) times
  s(s+1)/2: on 25N a catch at 6 stacks killed about 7, at 7 about 13, at 5
  or fewer almost none. On 25H the bloat's own ticks (1.9k a stack) kill the
  kiter in most chases (83 of 138 on `d98c29b4a`).
- Mutated Transformation (70402, an area spell on the abomination's allies)
  hits all but the driver every 2 s while the abomination lives (25N 2.9k,
  25H 4.4k). Its uptime up to the first death: 90%/72% (25N/25H) driving all
  of P1-P2 (`3a80eba9f`), 44%/40% gated on puddles (`d98c29b4a`), 61-64%/62%
  gated with the spit held (`a0320f695`).
- Healers: never under 20% mana alive, casting 93-100% of their time alive
  (`6fb528b18`), mostly group heals (Circle of Healing, Prayer of Mending,
  Wild Growth, Chain Heal; priests wand only at full raid health,
  `a0320f695`). With the raid's mean health under 80% they move 70% (25N)
  and 72% (25H) of the time (74%, 75% on `d98c29b4a`), healing about half
  as much a second as standing (25H 13k against 7k, 25N 10k against 5k);
  their walks then are the stand's back to the slot 47-52%, the stack
  44-46%, dodges 4-6%. Between an eruption and the next adhesive they move
  85-89%, 46-50% walking back to the slot (`--healers`).
- The abomination moves at 16 yd/s; a spit costs 45 energy, 12 eats; an exit
  dismisses it and a new one starts at 0. The spit is a 20 yd/s missile
  slowing 20 s; the bloat loses a stack every 2 s, so a cloud re-picking
  near the end of its slow runs its next chase unslowed. The first ride
  starts at 0:23.
- Wipe shape on `a0320f695`: 25N reaches P2 (about 1:20) in every pull and
  its first deaths come a median 2:19-2:47 per design: eruptions,
  Transformation, P2 hazards and puddles, a tank to his melee; then
  Expunged Gas or an eruption cascade. 25H dies in P1, first deaths 1:03-1:05
  (unchanged): an Unbound Plague carrier 7-15 s into its hold in 12 of 30
  pulls, else eruptions and Transformation; clouds only in the tail.

### Status on the newest build (`a0320f695`)

Every pull a wipe; median duration, deaths.

| Design | 25N | 25H |
|---|---|---|
| A | 0/10 clean, 4:22, 30-32 | 0/10 clean, 2:31, 30-33 |
| B | 0/10 clean, 4:50, 29-31 | 0/10 clean, 2:21, 29-31 |
| C | 0/10 clean, 5:22, 30-32 | 0/10 clean, 2:20, 29-32 |

Deaths by the blow, 25N: Ooze Eruption 241, Mutated Transformation 162, his
melee 148, Expunged Gas 143, Mutated Slime 87, Bloat 65, Choking Gas 32,
Adhesive 23, Malleable Goo 18. 25H: Eruption 379, Expunged Gas 128,
Transformation 126, Bloat 125, his melee 85, Adhesive 28, Unbound Plague 26,
Slime Puddle 26.

### Open failures, ranked

1. **Ooze Eruption** (620; 25N 241, 25H 379) **on players worn by
   Transformation** (288): stuck, picked in rounds 1-3. Round 6 question.
2. **Expunged Gas** (271; 25N 143, 25H 128): unslowed clouds once the
   abomination is gone; on 25H in the wipe's tail.
3. **His melee** (233): 25N tanks die in P2 (iccn8, 17, 20, 24 at
   2:34-2:58); long pulls end on him once both are dead.
4. **25N P2 hazards and puddles** (Mutated Slime 87, Choking Gas 32, Goo
   18): the first death in 10 of 30 25N pulls; 25H melee in grown puddles
   (Slime Puddle 26).
5. **Gaseous Bloat** (190; 25H 125): 25H kiters die to their own ticks.
6. **25H Unbound Plague** (26): a carrier dies 7-15 s into its hold, the
   first death in 12 of 30 25H pulls.
7. **Eruption reach**: 39-40% of stack walks start past 15 yd (`3a80eba9f`).

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1 | Stack, plague and kite walks take over a same-priority booking | holds: 3-6% of stack walks held up, every composition |
| 1 | Spit only on a cloud chasing above 2 stacks, never under Tear Gas | holds: spat chases on 25N caught 4 of 120 against 15 of 62 unslowed (`3a80eba9f`) |
| 2 | One loose ranged group behind him, hunters behind it at 22 yd | holds on reach (starts past 15 yd 62-64% to 39-40%, hit 62% to 73-74%) |
| 3 | Drive only while a puddle crowds the spot, exit once none is left | holds on the wear (uptime 90/72% to 44/40%, Transformation deaths 391 to 311), costs the spit: Expunged Gas 308 to 614, round 4 question |
| 3 | With no spot clear, move the spot only for 2 yd more clearance | holds: no A-B-A flip within 3 s (50 in 3 pulls before) |
| 5 | A rider holding 45 energy stays mounted until every live cloud's slow covers its chase above 2 stacks (decision 24); an ooze spit from 45 only then; no exit while a spit flies | holds on 25N (Expunged Gas 412 to 143, first deaths about 50 s later); 25H 202 to 128, first deaths unmoved; costs the raid hit's uptime (to 61-64%) and eruption deaths (411 to 620) |

### Rejected

- Waiting a booking out: 448 of 476 refused stack walks held 1-3 s on
  `71cd04ca2`, as long as the ooze takes.
- Spitting on any cloud once up: the slow lapsed before the chase began.
- Snares on the adds (immunity set -362); Hand of Freedom on the kiter
  (nothing slows it).
- Rings round the spot at 12 and 22 yd: a victim on one side sits 20-44 yd
  from the far side, past the ooze's 2 s (replaced in round 2).
- Stacking during the adhesive's 3 s cast: its target is only picked when
  the cast ends (`Spell::_cast` target selection), so there is no victim to
  walk to.
- A smarter kite leg: at the cloud's 9.4 yd reach a farthest-endpoint rule
  is caught as fast as the current one in the sim (round 4).

### The user's answers in force

- ICC zone buff off in every row (icc-test-runs plan, decision 1).
- 25n and 25h first, the 10n and 10h checks after.
- Two tanks, no lane proposes a third (decision 7).
- Four healers unless a fifth is shown necessary: first make the four
  perform, druids Innervate healers; here drive the abomination only while
  puddles crowd the spot (built in round 3) and check heal choice (checked
  in round 6: group heals), and ask for a fifth only with evidence both
  fall short (decision 8, round 1 question b).
- One loose ranged group on one side, hunters behind (decision 9, question
  a; built in round 2).
- The loop runs without asking (decision 12).
- The abomination is still ridden only while puddles crowd his spot, but a
  rider holding 45+ energy stays mounted until the next cloud is slowed
  (decision 24, round 4's question; built in round 5).
- No done call.

### Open questions

- **Round 6: after an eruption, should stackers stay put while the ooze
  lives instead of walking back to their slots?** The 25H raid dies in P1
  around 1:05 on every build so far, and the round 5 change that cut 25N's
  gas deaths by two thirds did not move it: there, eruptions finish players
  already worn down by the abomination's raid hit. Every drive rule tried
  (all of P1-P2, only for puddles, held for the spit) just trades that raid
  hit against unslowed clouds, and the eruption failure is stuck after
  three rounds. The
  four healers lack healing per second, and the traces show why: while the
  raid's mean health is under 80%, healers are walking 70-72% of the time,
  healing about half as much a second as when standing. Half of that is the
  walk back to their group slot after each eruption, only to walk out again
  4 s later to the ooze's next victim. Choices: (a) ranged, healers and free
  tanks stay where they stand after an eruption and walk back to their
  slots only once the ooze is dead; (b) healers no longer stack on the
  victim and heal from their slots, so fewer share the eruption (25H
  243.75k over about 11 instead of 15); (c) a fifth healer at 25
  (decision 8). Recommended: (a) for one window at 25n and 25h, backed out
  if `--reach` stackers hit fall under 70%; (c) if 25H's first deaths
  still sit at about 1:05.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull; then the 10n and 10h
checks.

## Round 6 (build `a0320f695`)

**Read:** the 25n window report (job 1, which covers only the 2-pool rerun,
regenerated over all 30 pools with `raidtest.py report --pulls 1`) and the
25h one (job 2); all 60 traces, and the 60 of `d98c29b4a`, through `--abom`,
`--chases`, `--wear`, `--plague` and the new `--healers`; healer spells and
casts up to the first death.

**Deaths by the blow** (all wipes, 25N 3:17-9:18, 25H 1:33-2:57):

- 25N A: Eruption 89, Transformation 68, melee 46, Expunged 28, Slime 27.
- 25N B: melee 63, Expunged 62, Eruption 51, Transformation 48, Bloat 26.
- 25N C: Eruption 101, Expunged 53, Transformation 46, melee 39, Slime 37.
- 25H A: Eruption 153, Bloat 46, Expunged 36, Transformation 31, melee 24.
- 25H B: Eruption 108, Transformation 57, melee 41, Bloat 40, Expunged 34.
- 25H C: Eruption 118, Expunged 58, Bloat 39, Transformation 38, melee 20.

**Stop rules:** 0 of 10 clean in every composition. Ooze Eruption, the worst
failure (620 deaths), was picked in rounds 1, 2 and 3 and is still present:
**stuck**, so no strategy change this round.

**Previous verdict (the held spit), Expunged Gas by the blow from
`d98c29b4a`:** 25N A 115 to 28, B 138 to 62, C 159 to 53, holds; 25H A 40
to 36, B 89 to 34, C 73 to 58, partly. Exits holding a spit 25N 61 to 14,
25H 36 to 7; the three read (iccn3, icch11, and iccn10's cancelled spit,
one of 4 on 25N) were each a riding tank leaving to pick him up as the
main tank died. Unslowed chases 25N 98 to 63 (no abomination up 62 to
44), 25H 77 to 84 (56 to 67): in the two 25H pulls read the only ride
ended at 1:28-1:29 with 30-42 energy and no puddle called a new driver, so
the later chases ran in the wipe. First deaths, median per design: 25N A 1:41
to 2:39, B 1:30 to 2:19, C 2:08 to 2:47, every pull now into P2 (26 of 30
before); 25H A 1:02 to 1:03, B 1:15 to 1:05, C 1:04 to 1:03. Costs as
watched: Transformation uptime to the first death 25N 42-49% to 61-64%, 25H
39-41% to 62%; eruption deaths 25N 152 to 241, 25H 259 to 379; Bloat 25H 88
to 125.

**Did the hold move the first deaths?** On 25N, by about 50 s. On 25H no,
and they never were the cloud's: 12 of 30 pulls open on an Unbound Plague
carrier dying 7-15 s into its hold (icch19 Ichtau after 7 s, icch3 Ichdad
after 9 s), the rest on eruptions and Transformation at 0:51-1:27. The plan
needs to change for the heal deficit, not the cloud: the round 6 question.

**Root cause behind the stuck failure:** eruption deaths at a median 28-34%
(25N) and 39-43% (25H) health before the blow. Up to the first death 25H
took 40-44k a second against 29-35k healed (`--wear`, the report's six).
Heal choice holds: group heals, and priests' 642 wand shots came with the
raid at a median 100% health. Movement does not: with the raid's mean
health under 80% healers moved 70% (25N) and 72% (25H) of the time,
healing 10k and 13k a second standing against 5k and 7k moving; on 25H
standing against moving, paladins 18.2k against 8.8k, priests 12.0k
against 4.7k, shamans 12.0k against 5.9k, druids 13.1k against 11.6k.
Between an eruption and the next adhesive (median 4.0 s; 160 on 25N, 81
on 25H) healers moved 89% and 85%, walking back to a slot 50% and 46%: the
stack duty ends with the adhesive (`PutricideStack.cpp:40` `StackDuty`),
so `UpdateStand` (`PutricideStands.cpp:417`) walks each stacker back until
the ooze picks again. `d98c29b4a` shows the same (74%, 75% moving under
80%).

**Classified:** a plan change (where stackers stand between eruptions, or a
fifth healer), asked, not built.

**Reader:** `--healers`: up to the first death, each healer's time with the
raid's mean health under 80% and above, the share moving and the walks
owning it, its healing a second standing and moving; then healers moving
and walking back to a slot between an eruption and the next adhesive. Not
in the `--summary`. 41 tests pass.

**Next window should show:** nothing new until the question is answered; a
re-pull of this build checks the figures above for spread. With (a):
`--healers` walking back to a slot between eruptions near 0 and moving under
80% well below 70-72%, eruption deaths' health up from 28-43%, 25H first
deaths past 1:05.

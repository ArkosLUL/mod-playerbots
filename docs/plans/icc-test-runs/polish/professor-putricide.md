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
  (p25 1.0, p75 2.9) after the adhesive lands, then re-picks; the eruption
  (25N 165.75k, 25H 243.75k) is shared within 10 yd of the ooze. A stacker's
  distance as the adhesive lands decides whether it shares (`--reach`, 60
  pulls on `3a80eba9f`): within 10 yd 96-99% hit, 10-15 yd 84-88%, 15-20 yd
  71-72%, 20-25 yd 45-55%, past 25 yd 16-20%. The adhesive's target is
  picked at the end of its 3 s cast, so nobody can move early.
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
- Mutated Transformation hits all but the driver every 2 s while the
  abomination lives (25N 2.9k, 25H 4.4k). Driving all of P1-P2
  (`3a80eba9f`) it ticked 90% (25N) and 72% (25H) of the time up to the
  first death, 67-70% of the damage taken; gated (`d98c29b4a`) 44% and 40%,
  about half. Healers on `6fb528b18`: never under 20% mana alive, casting
  93-100% of their time alive: short of healing per second, not mana.
- The abomination moves at 16 yd/s; a spit costs 45 energy, 12 eats; an exit
  dismisses it and a new one starts at 0. The spit is a 20 yd/s missile
  slowing 20 s; the bloat loses a stack every 2 s, so a cloud re-picking
  near the end of its slow runs its next chase unslowed. On `d98c29b4a` 90
  of 110 25N rides reached 45, but 61 of 110 25N and 36 of 71 25H rides
  exited holding a spit with no cloud slowed (median 72 and 64 energy); the
  first (from 0:23) exits at 0:41-1:18, before the first bloat (median
  1:22). The unslowed chases after those exits were caught 25 of 40 (157
  dead) and 13 of 27 (92 dead).
- Wipe shape on `d98c29b4a`: 25N dies to the first or second unslowed catch
  (Expunged Gas first deaths median 2:06, 6-9 stacks, 13-23 dead a catch);
  25H dies in P1 at 1:00-1:20 as eruptions finish worn players (health
  before the blow median 37%) with Transformation and catches on top. Long
  25N pulls end on his melee once both tanks are dead.

### Status on the newest build (`d98c29b4a`)

Every pull a wipe; median duration, deaths.

| Design | 25N | 25H |
|---|---|---|
| A | 0/10 clean, 4:17, 29-33 | 0/10 clean, 2:31, 29-33 |
| B | 0/10 clean, 2:58, 29-31 | 0/10 clean, 2:15, 29-31 |
| C | 0/10 clean, 3:53, 30-32 | 0/10 clean, 2:22, 29-32 |

Deaths by the blow, 25N: Expunged Gas 412, Ooze Eruption 152, Mutated
Transformation 120, his melee 96, Gaseous Bloat 52, Mutated Slime 35. 25H:
Eruption 259, Expunged Gas 202, Transformation 191, Bloat 88, his melee 84,
Slime Puddle 37, Unbound Plague 23.

### Open failures, ranked

1. **Expunged Gas** (614; 25N 412, 25H 202): unslowed clouds. The gated ride
   threw its spit energy away before the next cloud; no kite outruns an
   unslowed cloud. Round 5 holds the spit (decision 24), untested.
2. **Eruptions on worn players** (411) **and Transformation** (311): eruption
   deaths at a median 34% (25N) and 37% (25H) health. Decision 8's next steps
   are heal choice, then a fifth healer; round 5's hold keeps the raid hit
   up longer.
3. **His melee** (180): long 25N pulls once both tanks are dead; on 25H a
   tank dies to him in P1 in some pulls (icch26, icch9, icch27 at 1:12-1:25).
4. **Puddles on 25H** (Slime Puddle 4 to 37): melee following the ooze die
   in grown puddles, `pp.dodge` pinned between two (icch29 Icifag 0:53).
5. **Eruption reach**: 39-40% of stack walks start past 15 yd (`3a80eba9f`).

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1 | Stack, plague and kite walks take over a same-priority booking | holds: 3-6% of stack walks held up, every composition |
| 1 | Spit only on a cloud chasing above 2 stacks, never under Tear Gas | holds: spat chases on 25N caught 4 of 120 against 15 of 62 unslowed (`3a80eba9f`) |
| 2 | One loose ranged group behind him, hunters behind it at 22 yd | holds on reach (starts past 15 yd 62-64% to 39-40%, hit 62% to 73-74%) |
| 3 | Drive only while a puddle crowds the spot, exit once none is left | holds on the wear (uptime 90/72% to 44/40%, Transformation deaths 391 to 311), costs the spit: Expunged Gas 308 to 614, round 4 question |
| 3 | With no spot clear, move the spot only for 2 yd more clearance | holds: no A-B-A flip within 3 s (50 in 3 pulls before) |
| 5 | A rider holding 45 energy stays mounted until every live cloud's slow covers its chase above 2 stacks (decision 24); an ooze spit from 45 only then; no exit while a spit flies | untested |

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
  puddles crowd the spot (built in round 3) and check heal choice, and ask
  for a fifth only with evidence both fall short (decision 8, round 1
  question b).
- One loose ranged group on one side, hunters behind (decision 9, question
  a; built in round 2).
- The loop runs without asking (decision 12).
- The abomination is still ridden only while puddles crowd his spot, but a
  rider holding 45+ energy stays mounted until the next cloud is slowed
  (decision 24, round 4's question; built in round 5).
- No done call.

### Open questions

- None.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull; then the 10n and 10h
checks.

## Round 5 (build `d98c29b4a`)

**Read:** both window reports again (25n job 1, 25h job 2; round 4 changed
only the reader, so no newer window ran him); all 60 traces through the
merged `--chases` and `--abom`, with the new rides view below.

**Deaths by the blow,** the same 60 wipes as round 4 (25N 2:03-5:29, 25H
1:34-3:12):

- 25N A: Expunged 115, Transformation 63, Eruption 38, melee 33, Bloat 23.
- 25N B: Expunged 138, Eruption 59, melee 33, Transformation 26, Slime 16.
- 25N C: Expunged 159, Eruption 55, Transformation 31, melee 30, Bloat 17.
- 25H A: Eruption 121, Transformation 69, Expunged 40, Bloat 30, melee 18.
- 25H B: Expunged 89, Eruption 61, Transformation 57, melee 37, Bloat 28.
- 25H C: Eruption 77, Expunged 73, Transformation 65, Bloat 30, melee 29.

**Stop rules:** 0 of 10 clean in every composition. Expunged Gas is picked
for the second round (round 4 asked, this round builds), so not stuck.

**Previous verdict:** round 4 changed only the reader; with no newer build
the round 3 gate's verdict stands (holds on the wear, costs the spit).

**Picked: Expunged Gas** (614), the fix decision 24 orders. The merged
`--chases` reproduces round 4: 25N unslowed 98, caught 42 (346 dead), spat
68, caught 11 (73); 25H unslowed 77, caught 21 (179), spat 61, caught 3
(23). New `--abom` rides: 25N 110 (101 exits, 6 lost with the driver, 3 at
the pull's end), 61 exiting with 45+ energy and no cloud spat in their last
20 s (median 72); 25H 71 (65, 5, 1), 36 such (median 64). The chases that
followed those exits with no abomination up, unslowed:

| | chases | caught | dead |
|---|---|---|---|
| 25N A / B / C | 15 / 11 / 14 | 7 / 6 / 12 | 49 / 33 / 75 |
| 25H A / B / C | 6 / 12 / 9 | 5 / 5 / 3 | 11 / 60 / 21 |

A ride up with 45+ at the bloat yet no spit came 3 times in 175 unslowed
chases, so range and sight are not the loss.

Second cause, same gate: any slow on a cloud counted as spent. icch30
`631_55_…_1796660291`: Icigab spat the cloud chasing Icigat at 1:24.69; it
re-picked Icigag at 1:44.78 with its 20 s slow (a 20 yd/s missile) nearly
gone; Icigab, eating until 1:38 and at 99 energy, exited at 1:46.6 because
the old loop skipped a slowed cloud (`PutricideAbomination.cpp:213-217` on
`d98c29b4a`) and saw no unslowed one; the chase was caught at 6 stacks
after 8.8 s, 19 dead.

**Classified:** decision 24 (round 4's question), now a bug against it.

**Fix** (`src/Ai/Raid/ICC/Putricide/` only, no shared code):

- `PutricideAbomination.cpp:228`: `spitHeld` is 45+ energy while some live
  cloud is not covered or none is; with no puddle left the rider exits only
  without it (`:251`), and spits an ooze from 45 only without it (`:238`).
- `PutricideState.cpp:96` `CloudSlowCovers`: a slow covers a cloud while
  its remaining duration reaches the victim's bloat down to 2 stacks at 2 s
  a stack, 16 s for a cloud re-picking (2 stacks, the spit's and the melee's
  threshold).

**Review fix:** the exit dismisses the abomination and cancels a spit still
in flight (`Unit::CleanupBeforeRemoveFromMap`), and a held ride with no
puddle spits from 45-89, so it would exit the next tick and lose the slow. On
`d98c29b4a` and the two builds before, all 5 clouds still chasing after an
exit within their spit's flight ran on at 8 yd/s. The spit's cooldown stamp
now spans its flight (`PutricideActions.cpp` `SpitRecoveryMs`) and the exit
waits it out (`PutricideAbomination.cpp` `spitInFlight`); `--abom` marks a
spit an exit cancelled.

**Reader:** `--abom` lists each ride: first and last snapshot, peak and last
energy, how it ended (`exit` noted up to 3 s before, `died`, `phase 3`,
`pull end`, `lost`), and marks `holding a spit` an exit with 45+ and no
cloud spat in its last 20 s. Not in the `--summary`. 38 tests pass;
pb-check green.

**Next window should show:** `--abom` exits holding a spit near 0 (61 and
36), bar a riding tank leaving to pick him up, and no spit cancelled; `--chases` unslowed chases
with no abomination up well under 25N 62, 25H 56, so Expunged Gas deaths
under 412 and 202. Watched cost: Transformation uptime to the first death
above 44/40% and its deaths (120/191) and eruption deaths (152/259) up; on
25H slowed kiters die to their own bloat (47 of 61 spat chases), so Bloat
deaths (88) may rise. Judge per composition.

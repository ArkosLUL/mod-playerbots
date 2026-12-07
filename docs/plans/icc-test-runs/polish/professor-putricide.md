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
  dismisses it and a new one starts at 0. On `d98c29b4a` 90 of 110 25N rides
  reached 45, but the first (from 0:23, 60-100 energy) exits at 0:41-1:18,
  before the first bloat (median 1:22): the abomination was up at it in 10
  of 30 25N and 14 of 30 25H pulls.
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
   throws its spit energy away before the next cloud; no kite outruns an
   unslowed cloud. Waits on the round 4 question.
2. **Eruptions on worn players** (411) **and Transformation** (311): eruption
   deaths at a median 34% (25N) and 37% (25H) health. Decision 8's next steps
   are heal choice, then a fifth healer; how the round 4 question is answered
   moves the wear.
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
- No done call.

### Open questions

- Round 4: hold a ride for the cloud spit, drop the gate, or keep it (round 4
  entry).

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull; then the 10n and 10h
checks.

## Round 4 (build `d98c29b4a`)

**Read:** both window reports (25n job 1, 25h job 2); all 60 traces through
`--chases` (each bloat's start gap, spit, abomination energy, end and catch
gap; new), `--abom`, `--wear`, `--bursts`, `--spread`, the abomination's
lifetime and peak energy per ride, kite reversals and stalls per chase, and
a pure-pursuit sim of the kite disk.

**Deaths by the blow,** per composition over its 10 pulls (all wipes, 25N
2:03-5:29, 25H 1:34-3:12):

- 25N A: Expunged 115, Transformation 63, Eruption 38, melee 33, Bloat 23.
- 25N B: Expunged 138, Eruption 59, melee 33, Transformation 26, Slime 16.
- 25N C: Expunged 159, Eruption 55, Transformation 31, melee 30, Bloat 17.
- 25H A: Eruption 121, Transformation 69, Expunged 40, Bloat 30, melee 18.
- 25H B: Expunged 89, Eruption 61, Transformation 57, melee 37, Bloat 28.
- 25H C: Eruption 77, Expunged 73, Transformation 65, Bloat 30, melee 29.

**Previous verdict (the gate).** On its target it holds: Transformation
uptime up to the first death 25N A 46%, B 40%, C 46% (90% before), 25H A
40%, B 39%, C 42% (72%); its share of damage taken a median 44-52% (67-70%);
eruption deaths' health 25N A 31%, B 30%, C 39%, 25H A 42%, B 37%, C 33%
(29-33%). Transformation deaths 25N A 61 to 63, B 61 to 26, C 28 to 31, 25H
A 101 to 69, B 75 to 57, C 65 to 65; eruption deaths 25N A 68 to 38, B 43
to 59, C 39 to 55, 25H A 71 to 121, B 107 to 61, C 120 to 77. Watched cost:
Regurgitated Ooze casts 25N 131 to 71, 25H 42 to 44; Expunged Gas 25N A 27
to 115, B 46 to 138, C 102 to 159, 25H A 61 to 40, B 29 to 89, C 43 to 73;
25H Slime Puddle 4 to 37, 25N Mutated Slime 46 to 35; 25N median duration
6:02 to 3:39. One build, so no regression call, but the mechanism below is
direct. Spot fallback: 0 A-B-A flips within 3 s on either window.

**Picked: Expunged Gas** (614 deaths). Chases on 25N: 166 bloats; with no
spit on the cloud from 20 s before, 98, caught 42 (346 dead); spat 68,
caught 11 (73 dead). 25H: 138; unslowed 77, caught 21 (179 dead); spat 61,
caught 3 (23). 25N catch stacks: 6 killed 121 in 17 catches, 7 183 in 14, 8
38 in 3, 9 64 in 3, 5 or fewer 13 in 16.

Root cause, two parts. (1) The cloud reaches its kiter at 9.4 yd (median
snapshot gap before the catch; 25N 53, 25H 24, quartiles 9.0-9.7). With
that reach the sim (36 yd disk, cloud 8.05, kiter 7) catches the current
leg rule in a median 7.4 s (9.6 s with 5 s of Nitro Boosts, as the traces
show bots using), and a farthest-endpoint rule the same; real unslowed
catches median 7-10 s, d0 40-50 yd sooner (7.7 s). Kiters react in 0.22 s,
stall 3% of the chase, reverse legs 3+ times in 6 of 162 25N chases: the leg
rule is not the loss. Example iccn14 B `631_18_…_1796660211`: Icnoaj
bloated at 1:48.5 58.3 yd off, ran the wall at 17.5 yd/s, caught at 1:55.8
at 7 stacks, 20 dead. (2) Only the slow saves a chase, and the gate discards it.
`PutricideAbomination.cpp:247-252` exits once no puddle is left unless a
spit's energy is held while an unslowed cloud lives; before the first cloud
none lives. iccn5 B `631_2_…_1796660192`: ride 0:23.9-1:04.4 peaked at 92
(two spits); the 1:24.1 bloat ran unslowed, caught at 6 stacks, 4 dead; a
new ride at 1:33.9 had 0 energy at the 1:36.7 bloat, caught at 9 stacks
after 2.3 s, 18 dead. Abomination up at the first bloat: 25N 10 of 30, 25H
14 of 30.

**Classified: plan change.** Keeping the abomination up with a spit's
energy until the next cloud overrides the user's "drive only while puddles
crowd the spot". No strategy change this round.

**Question (round 4).** Putricide's cloud can't be outrun in his room: it
reaches its kiter at 9.4 yd, so an unslowed chase ends in 7-10 s at 6-7
stacks, killing 7-13 on 25N each time; only the abomination's spit saves it.
The round 3 gate (drive only while puddles crowd his spot) halved the
abomination's raid hit (uptime to the first death 90/72% to 44/40%,
Transformation deaths 391 to 311) but each ride exits with its spit unused:
the first banks 60-100 energy by 0:41-1:18 and leaves before the first cloud
at about 1:22. Expunged Gas deaths went 308 to 614, and 25N pulls end at
3:39 instead of 6:02. Options: (a) keep the gate, but a ride holding a
spit's energy stays mounted, slashing, until the next cloud's chase is spat
(likely up most of P1 again, energy still lost on other exits); (b) drop the
gate and drive all of P1-P2 as on `3a80eba9f`, then work the raid hit
through heal choice and, if needed, a fifth healer (decision 8); (c) keep
the gate and accept the catches. Recommended: (a), the smallest change that
targets the loss and keeps the gate's savings when no spit is banked;
`--chases` and `--wear` then show what the slows win against the hit.

**Reader:** `--chases` (each bloat: the gap to its cloud as it landed, the
first spit on it from 20 s before, the abomination's energy, caught / kiter
died / ran out / dropped, the gap at the catch; caught counts unslowed and
spat; a kiter revived earlier reads `died` too). Not in the `--summary`.
36 tests pass.

**Next window should show:** nothing new for Putricide until the question
is answered; a re-pull of this build checks the Expunged Gas and
`--chases` figures above for spread.

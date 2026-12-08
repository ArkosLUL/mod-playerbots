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
  heroic one casts two more experiments (an ooze and a cloud, beside any P1
  add still alive) and no puddle falls in it (about 49 s). P3: Mutated
  Plague tank swaps, abomination gone, live adds stay.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s
  (p25 1.0, p75 2.9) after the adhesive lands; it stops where it erupts and
  its next adhesive lands 4.0 s later (1 s, then the 3 s cast). The
  eruption (25N 165.75k, 25H 243.75k) is shared within 10 yd of the ooze.
  A stacker's distance as the adhesive lands decides whether it shares
  (`--reach`, `3a80eba9f`): within 10 yd 96-99% hit, 10-15 yd 84-88%, 15-20
  yd 71-72%, 20-25 yd 45-55%, past 25 yd 16-20%. The adhesive's target is
  picked at the end of its 3 s cast, so nobody can move early.
- Cloud: 8.05 yd/s against the kiter's 7, and it reaches its kiter at 9.4 yd
  (77 catches on `d98c29b4a`). A pure-pursuit sim of the 36 yd kite disk
  catches any leg rule in a median 7.4 s (9.6 s with 5 s of Nitro Boosts);
  real unslowed catches come at 7-10 s. Only Regurgitated Ooze (20 s, -50%)
  saves a chase. Caught at s stacks, Expunged Gas hits the whole raid for
  the per-stack amount (25N 1.5k) times s(s+1)/2: on 25N a catch at 6
  stacks killed about 7, at 7 about 13, at 5 or fewer almost none. On 25H
  the bloat's own ticks (1.9k a stack) kill most kiters: a worn kiter dies
  on the first tick at 10 stacks, and the cloud re-picks.
- Mutated Transformation (70402, an area spell on the abomination's allies)
  hits all but the driver every 2 s while the abomination lives (25N 2.9k,
  25H 4.4k). Its uptime up to the first death: 90%/72% (25N/25H) driving all
  of P1-P2 (`3a80eba9f`), 44%/40% gated on puddles (`d98c29b4a`), 62-68%/
  59-65% gated with the spit held (`b377e9b0b`).
- The abomination moves at 16 yd/s; a spit costs 45 energy, 12 eats; an exit
  dismisses it and a new one starts at 0. The spit is a 20 yd/s missile
  slowing 20 s; the bloat loses a stack every 2 s. The first ride starts at
  0:23, peaks at 88-92 by 0:50, spits the first ooze at about 0:52 (from 90)
  and the first cloud at about 1:20.
- Healers: never under 20% mana alive, casting 93-100% of their time alive
  (`6fb528b18`), mostly group heals (`a0320f695`). With the raid's mean
  health under 80% they move 49-55% of the time on `b377e9b0b` (70-72%
  before the stay), healing about half as much a second moving. The heal
  pick (`PartyMemberToHeal.cpp:85-92`) ranks a member past `HealDistance`
  38.5 yd 30 points healthier, so a healer that far from the tank leaves
  him to the others until he is nearly dead.
- Wipe shape on `b377e9b0b`: 25N reaches P2 at 1:12-1:45 in every pull and
  P3 (5:29-8:45) in 14; P2 wipes end on Expunged Gas, 134 of 218 within a
  minute of the first tank death as the riding tank exits to pick him up;
  P3 wipes end on his melee once both tanks die, and Mutated Slime. 25H: 23
  of 30 reach the heroic transition at 1:17-1:55 with 0-6 dead and lose a
  median 27 in its first 50 s (Eruption 246 and Expunged Gas 245 of the 640
  P2 deaths), its chases mostly with nobody riding; the other 7 wipe in P1,
  8 of 30 pulls losing a tank to his melee in P1.

### Status on the newest build (`b377e9b0b`)

Median duration, wipe deaths. The round 8 build (the healers' reach clamp)
is not pulled yet.

| Design | 25N | 25H |
|---|---|---|
| A | 1/10 clean (iccn10, 1 dead), 7:07, 30-33 | 0/10 clean, 2:39, 28-33 |
| B | 0/10 clean, 5:56, 28-32 | 0/10 clean, 2:26, 25-32 |
| C | 1/10 clean (iccn15, 0 dead), 8:05, 30-32 | 0/10 clean, 2:34, 29-32 |

Deaths by the blow, 25N: his melee 279 (197 in P3), Expunged Gas 218,
Eruption 102, Mutated Slime 94, Transformation 56, Bloat 40, Mutated Plague
25, Choking Gas 24, Malleable Goo 21. 25H: Eruption 336, Expunged Gas 271,
Bloat 105, his melee 76, Transformation 59, Unbound Plague 22, Adhesive 21,
Slime Puddle 18.

### Open failures, ranked

1. **Expunged Gas** (489; 25N 218, 25H 271): picked in rounds 4, 5 and 8.
   25H: 245 in the heroic transition, nobody riding (round 8 question).
   25N: 134 within a minute of the first tank death.
2. **Ooze Eruption** (438; 25N 102, 25H 336): stuck (rounds 1-3, 7); 25H's
   246 in the transition, where one or two new oozes join.
3. **His melee** (355): a tank dies to him in P2 in 11 of 30 25N pulls, in
   P1 in 8 of 30 25H pulls; staying healers out of his reach (round 8 fix).
   25N P3 pulls end on him once both tanks are dead.
4. **25N hazards and puddles** (Mutated Slime 94, Choking Gas 24, Goo 21):
   the first death in 7 of 30 25N pulls; 25H Slime Puddle 18.
5. **Gaseous Bloat** (145; 25H 105): 25H kiters die to their own ticks.
6. **25H Unbound Plague** (22): the first death in 10 of 30 pulls.
7. **Eruption reach**: stackers hit 64-73% (76-83% before the stay), 26-38%
   starting past 25 yd of the victim (15-25%).

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1 | Stack, plague and kite walks take over a same-priority booking | holds: 3-6% of stack walks held up, every composition |
| 1 | Spit only on a cloud chasing above 2 stacks, never under Tear Gas | holds: spat chases on 25N caught 4 of 120 against 15 of 62 unslowed (`3a80eba9f`) |
| 2 | One loose ranged group behind him, hunters behind it at 22 yd | holds on reach (starts past 15 yd 62-64% to 39-40%, hit 62% to 73-74%) |
| 3 | Drive only while a puddle crowds the spot, exit once none is left | holds on the wear (uptime 90/72% to 44/40%, Transformation deaths 391 to 311), costs the spit: Expunged Gas 308 to 614, round 4 question |
| 3 | With no spot clear, move the spot only for 2 yd more clearance | holds: no A-B-A flip within 3 s (50 in 3 pulls before) |
| 5 | A rider holding 45 energy stays mounted until every live cloud's slow covers its chase above 2 stacks (decision 24); an ooze spit from 45 only then; no exit while a spit flies | holds on 25N (Expunged Gas 412 to 143, first deaths about 50 s later); 25H 202 to 128, first deaths unmoved; costs the raid hit's uptime (to 61-64%) and eruption deaths (411 to 620) |
| 7 | Stackers, and a victim with their role, stay where they stand until the ooze dies instead of walking back to their slots (decision 38, `pp.stay`) | holds on 25N: eruption deaths A 89 to 44, B 51 to 25, C 101 to 33, first deaths 30-100 s later, two kills; 25H A 153 to 104, B 108 to 105, C 118 to 127, first deaths unmoved; costs reach (hit 76-83% to 64-73%) and healers' reach to the tank (round 8) |
| 8 | A staying healer past 34.5 yd of the player he hits stays at that range on the line to him (`StaySpot`) | pending |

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
- Releasing a far staying healer to its slot: the clamp walks it only as far
  as heal reach needs (round 8).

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
- The players stacked on the ooze's target stay there until the ooze dies,
  at every difficulty (decision 38, round 6's question; built in round 7).
- No done call.

### Open questions

Round 8's three, below: the heroic transition's ride, keeping the stay at
its reach cost, and a fifth healer on 25H.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull; then the 10n and 10h
checks.

## Round 8 (build `b377e9b0b`)

**Read:** the 25n (job 6) and 25h (job 7) window reports, all 60 traces
through `--wear`, `--healers`, `--reach`, `--chases`, `--abom`, `--bursts`
and `--plague`, the 55 of `a0320f695` through the first five; per pull the
phase steps, add spawns, deaths by phase and the first tank death; healer
positions round each first tank death.

**Deaths by the blow,** per composition (25N 2 kills, 58 wipes):

- 25N A: Expunged 80, melee 59, Eruption 44, Slime 32, Mutated Plague 25.
- 25N B: Expunged 99, melee 86, Transformation 26, Eruption 25, Bloat 20.
- 25N C: melee 134, Slime 46, Expunged 39, Eruption 33, Transformation 10.
- 25H A: Expunged 113, Eruption 104, Bloat 39, melee 17, Transformation 13.
- 25H B: Eruption 105, Expunged 72, Bloat 34, Transformation 33, melee 32.
- 25H C: Eruption 127, Expunged 86, Bloat 32, melee 27, Transformation 13.

**Stop rules:** 25N A and C 1 of 10 clean, the rest 0. Eruption stays
stuck; Expunged Gas is picked for its third round (4, 5, 8).

**Previous verdict (the stay):** walking back to a slot between eruptions
25N 48-50% to 0-2%, 25H 44-48% to 0-4%, staying 79-100%; moving with the
raid under 80% 25N 67-73% to 51-55%, 25H 64-80% to 49-54%; eruption deaths'
health 25N 28-34% to 42-57%, 25H 39-44% to 44-52%; eruption deaths as in
Fixes. First deaths 25N A 2:39 to 3:13, B 2:19 to 4:02, C 2:47 to 3:10; 25H
1:01-1:10 (1:03-1:05). Watched: `--reach` hit 64-73% (under 70% in 25N B,
C and 25H A, C), past 25 yd 26-38% of stackers (15-25%); Malleable Goo 18
to 21. Hunters' minimum range and a free tank's damage on the ooze not
checked.

**Picked: Expunged Gas** (489). 25H, 245 in the transition: in its first
50 s over the 23 transition pulls, 73 of 117 chases ran unslowed with
nobody riding, caught 20 (182 dead); 43 slowed, caught 4 (46). A ride
overlapped its start in 16 but ended in it spent: first rides exit at
1:18-1:57 with 6-42 energy, having spat the P1 ooze from 90 at about 0:52
and the first cloud at about 1:20, and the transition drops no puddle to
call a new driver. Over whole pulls, 25H chases with nobody riding 89 of
180, caught 26 (215 dead), against 67 and 12 (109) on `a0320f695`, where
more kiters died first. A plan change: the question.

25N: 134 of 218 came within 60 s of the first tank death: the riding assist
tank exits to pick him up holding a spit and the next chase runs unslowed
(iccn8 `631_128_…_1796722337`: Icniaa died 5:29.8, exit holding 84, caught
5:41 at 9 stacks, 24 dead; also iccn2, 5, 16, 20, 26). Those tank
deaths come with healers away: in the 15 s before, healer snapshots past
40 yd of the tank were 35-90% in iccn16, 8, 29, 26, 19, 30 (25H icch2, 5,
24: 75-83%), mostly under `pp.stay`. iccn8: all four healers stayed at
(4314, 3232), 56-65 yd from Icniaa at (4376, 3210), from 5:10 to 5:20; he
fell from 57% and died to three 20k swings as they walked back. Up to the
first tank death in any phase, healers past 38.5 yd of the player he hits: 25N
A 11.2%, B 10.9%, C 8.9%, 25H A 9.4%, B 12.3%, C 12.2% (`a0320f695`: 4.2-6.6%,
1.6-2.7%), 63-85% of it staying.

Root cause: `UpdateStand` gives a staying bot a stand at its own position
(`PutricideStands.cpp:436-440` before this round), wherever the ooze last
erupted; the stack drifts with victims picked inside it, and a staying
healer past `HealDistance` of the tank never picks him
(`PartyMemberToHeal.cpp:85-92`, +30 health). The doc's own rule (a healer
stand keeps its heal targets in range, raid-mechanics-lessons) is broken:
a bug in round 7's build.

**Fix:** `StaySpot` (`PutricideStands.cpp:181`): a staying healer whose
position lies past `HealDistance` - 4 (34.5 yd) of the player he hits
stands at that range on the line from him; other stackers, and healers
within it, keep their own position. Same code at 10/25, normal/heroic, a
human holder included. No shared code.

**Reader:** `--healers` ends with healers' time past 38.5 yd of the player
he hits up to the first tank death, and the share staying. 43 tests pass;
pb-check green.

**Next window should show:** that line under 5% (25N) and 3% (25H) with
staying near 0; fewer tanks dying to his melee in P2 (25N 11 of 30) and P1
(25H 8 of 30); 25N Expunged Gas within a minute of the first tank death
under 134; healers' movement with the raid under 80% not back up toward
70%. Watch `--reach` (64-73%) and eruption deaths.

**Questions.**

(a) The heroic transition. On 25H 23 of 30 pulls reach it with 0-6 dead
and lose a median 27 in 50 s to eruptions (246) and Expunged Gas (245):
one or two new oozes and a cloud join, and 73 of its 117 chases run with
nobody riding, since the ride ends in or before it under 45 energy and no
puddle falls in it to call a driver. Options: (1) on heroic, keep the ride
mounted from his 85% until P2 resumes, and spend its energy only on clouds
while P1 lasts, so it brings 45-90 into the transition; costs the raid hit
(25H 4.4k on 24 players every 2 s) through about 50 s more. (2) Keep the
gate.
Recommended: (1); `--chases` in the transition and its first 50 s deaths
judge it.

(b) The stay drops `--reach` hits under 70% in four compositions (64-73%,
from 76-83%), the State's condition to ask about backing it out; but
eruption deaths fell (25N 241 to 102) and 25N first deaths came 30-100 s
later with the first two kills. Recommended: keep it.

(c) A fifth healer on 25H (decision 8): first deaths still sit at about
1:05, but only 0-6 die before the transition, which kills the raid.
Recommended: not yet; ask again with (a)'s result.

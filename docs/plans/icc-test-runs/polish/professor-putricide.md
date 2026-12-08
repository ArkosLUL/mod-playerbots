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
  (p25 1.0, p75 2.9) after the adhesive lands; it stops where it erupts and
  its next adhesive lands 4.0 s later (1 s, then the 3 s cast). The
  eruption (25N 165.75k, 25H 243.75k) is shared within 10 yd of the ooze.
  A stacker's distance as the adhesive lands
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

Every pull a wipe; median duration, deaths. The round 7 build (the stay)
is not pulled yet.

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
   Transformation** (288): stuck, picked in rounds 1-3; the user's answer
   to the round 6 question (decision 38, the stay) built in round 7.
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
| 7 | Stackers, and a victim with their role, stay where they stand until the ooze dies instead of walking back to their slots (decision 38, `pp.stay`) | pending |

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
- The players stacked on the ooze's target stay there until the ooze dies,
  at every difficulty (decision 38, round 6's question; built in round 7).
- No done call.

### Open questions

None. Ask the user whether to back the stay out if it drops `--reach`
stackers hit under 70%, and for a fifth healer (decision 8, round 6's
option c) if 25H's first deaths still sit at about 1:05 with it.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull; then the 10n and 10h
checks.

## Round 7 (build `a0320f695`)

**Read:** the 25n (job 1) and 25h (job 2) window reports and the 25n
2-pool rerun (iccn24, iccn25), all on `a0320f695`, since round 6 changed
only the reader; `--adds` and `--healers` on icch1; the core's ooze AI.

**Deaths by the blow:** as round 6 (all 60 wipes; 25N led by Eruption 241,
Transformation 162, melee 148, Expunged Gas 143; 25H by Eruption 379,
Expunged Gas 128, Transformation 126, Bloat 125). The rerun: iccn24 (C)
4:23, 32 dead, first a healer to Transformation at 2:55 and the main tank
to his melee at 2:58, then Mutated Slime 13 and eruptions; iccn25 (A) 9:13,
32 dead, first a melee to Transformation at 4:06, the tail his melee 17
and Mutated Slime.

**Stop rules:** 0 of 10 clean in every composition. Eruption is stuck
(rounds 1-3), but the user answered round 6's question with decision 38,
so this round builds it.

**Previous verdict:** round 6 changed only the reader; round 5's verdict
stands.

**Picked:** Ooze Eruption (620) on players worn by Transformation. Root
cause (round 6): healers move 70-72% of their time with the raid under
80%, healing about half as much a second moving; between an eruption and
the next adhesive half that is the walk back to their slot, since the
stack duty ends with the adhesive and `UpdateStand` hands the slot back.
On icch1 the four gaps read moving 73%, walking back 36%. The ooze stops
where it erupts (`npc_putricide_oozeAI::SelectNewTarget`: stop, 1 s, then
the 3 s adhesive), so the stack stands at it.

**Fix (decision 38, every difficulty):** `UpdateStay`
(`PutricideStack.cpp:56`), run by the tick before `UpdateStand`, latches
`pp.stay` per bot: the ooze whose victim it stands on, or is, while it has
the stack role (`StackRole`, `:27`: alive duty bot, not the holder, a
rider, the kiter, a carrier or the driver; healer, ranged or tank). The
latch goes when that ooze dies or the bot leaves the role.
`UpdateStand` (`PutricideStands.cpp:436`) gives a staying bot a stand at
its own position (`STAND_STAY`), so it is always parked: the stand hold
owns its movement (heal reach, dodges, resurrect reach pass; reach and the
spell movers are blocked) and nothing walks it back. An in-flight stack
walk ends at the victim. The slot returns when the latch goes. A victim
with the role stays too, so the stack holds together.

**Reader:** `--healers`' eruption line adds `staying N%`, the gap time
healers held `pp.stay`. 41 tests pass.

**Next window should show,** per composition against round 6:
`--healers` walking back to a slot between eruptions near 0 (from 50% 25N,
46% 25H) and staying most of the gap; moving with the raid under 80% well
below 70-72% and more healing a second; `--wear` eruption deaths' health
above 28-34% (25N) and 39-43% (25H); 25H first deaths past 1:05;
Eruption deaths per pull down from 8.0 (25N) and 12.6 (25H). Watch:
`--reach` stackers hit at 70% or more (73-74% on `3a80eba9f`); Malleable
Goo deaths on 25N (stayers can sit outside the 16.3 yd goo exclusion);
hunters staying inside their minimum range of the ooze; a free tank's
damage on the ooze, since the stand hold keeps it from reaching melee.

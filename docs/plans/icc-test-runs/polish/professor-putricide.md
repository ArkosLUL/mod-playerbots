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
  stuns raid and adds with Tear Gas, which also drops a cloud's bloat, and he
  resumes 18-29 s after 80%; the heroic one casts two more experiments (an
  ooze and a cloud, beside any P1 add still alive), no puddle falls in it, and
  he resumes 40-51 s after 80% (`--transition`), which 25H reaches 14-54 s
  after 85%. P3: Mutated Plague tank swaps, abomination gone, live adds stay.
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
  0:23, peaks at 88-100 by 0:50, spits the first ooze at about 0:52 (from 90)
  and the first cloud at about 1:20 (through `6e62e1cd2`).
- Healers: never under 20% mana alive, casting 93-100% of their time alive
  (`6fb528b18`), mostly group heals (`a0320f695`). With the raid's mean
  health under 80% they move 54-61% (25N) and 48-57% (25H) of the time on
  `6e62e1cd2` (70-72% before the stay), healing about half as much a second
  moving. The heal pick (`PartyMemberToHeal.cpp:85-92`) ranks a member past
  `HealDistance` 38.5 yd 30 points healthier, so a healer that far from the
  tank leaves him to the others until he is nearly dead.
- Wipe shape on `6e62e1cd2`: 25N reaches P2 at 1:15-1:39 in every pull and
  P3 in 7 (14 on `b377e9b0b`); the first tank death is to his melee in P2 in
  21 pulls (11), all four healers dead before it in 12; 5 pulls lose 83 to
  Expunged Gas in the minute after the normal transition. 25H: 22 of 30 reach
  the heroic transition at 1:18-1:54 with 0-10 dead and lose a median 25 in
  its first 50 s (Expunged Gas 246, Eruption 166, Bloat 59); the other 8 wipe
  in P1, 10 of 30 pulls losing a tank to his melee in P1.

### Status on the newest build (`6e62e1cd2`)

Median duration, wipe deaths. The round 9 build (decision 54) is not pulled
yet.

| Design | 25N | 25H |
|---|---|---|
| A | 0/10 clean, 5:36, 28-34 | 0/10 clean, 2:32, 30-32 |
| B | 0/10 clean, 5:44, 30-31 | 0/10 clean, 2:20, 28-30 |
| C | 0/10 clean, 6:06, 28-32 | 0/10 clean, 2:28, 29-32 |

Deaths by the blow, 25N: Eruption 208, Expunged Gas 200, his melee 191,
Transformation 100, Mutated Slime 79, Bloat 70, Malleable Goo 23, Mutated
Plague 22, Choking Gas 21. 25H: Expunged Gas 319, Eruption 274, Bloat 107,
his melee 86, Transformation 73, Unbound Plague 22, Slime Puddle 16,
Adhesive 13.

### Open failures, ranked

1. **Expunged Gas** (519; 25N 200, 25H 319): picked in rounds 4, 5, 8 and 9,
   the stuck rule waived this round by decision 54. 25H: 246 in the heroic
   transition's first 50 s (round 9 fix). 25N: 83 in the minute after the
   normal transition in 5 pulls (round 9 question); 61 within a minute of
   the first tank death (134 on `b377e9b0b`).
2. **Ooze Eruption** (482; 25N 208, 25H 274): stuck (rounds 1-3, 7). 25N up
   from 102 on one build, healers' 15 to 48, mostly while staying (watch
   round 8's clamp); 25H 166 in the transition's first 50 s.
3. **His melee** (277): the first tank death in P2 in 21 of 30 25N pulls,
   mostly after the healers; in P1 in 10 of 30 25H pulls.
4. **Gaseous Bloat** (177; 25H 107): 25H kiters die to their own ticks.
5. **Mutated Transformation** (173; 25N 100, from 56).
6. **25N hazards and puddles** (Mutated Slime 79, Goo 23, Choking Gas 21);
   25H Slime Puddle 16.
7. **25H Unbound Plague** (22).
8. **Eruption reach**: stackers hit 62-69%, 25-33% starting past 25 yd.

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
| 8 | A staying healer past 34.5 yd of the player he hits stays at that range on the line to him (`StaySpot`) | holds on its measure: healers past 38.5 yd of him up to the first tank death 25N 10-12% to 5.5-6.2%, 25H 10-13% to 3.4-7.1%, 57-93% of it still staying; tank deaths to his melee not down; watch 25N eruption deaths (102 to 208, one build) |
| 9 | On heroic the rider stays mounted from his 85% until P2 resumes and spits no ooze in P1 (decision 54) | pending |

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
- Calling a fresh driver in the heroic hold: a new abomination starts at 0
  energy, so it would add only the raid hit (round 9).

### The user's answers in force

- ICC zone buff off in every row (icc-test-runs plan, decision 1).
- 25n and 25h first, the 10n and 10h checks after.
- Two tanks, no lane proposes a third (decision 7).
- Four healers unless a fifth is shown necessary: first make the four
  perform, druids Innervate healers; here drive the abomination only while
  puddles crowd the spot (built in round 3) and check heal choice (checked
  in round 6: group heals), and ask for a fifth only with evidence both
  fall short (decision 8, round 1 question b). No fifth 25H healer until
  decision 54 has a result (round 8 question c).
- One loose ranged group on one side, hunters behind (decision 9, question
  a; built in round 2).
- The loop runs without asking (decision 12).
- The abomination is still ridden only while puddles crowd his spot, but a
  rider holding 45+ energy stays mounted until the next cloud is slowed
  (decision 24, round 4's question; built in round 5).
- The players stacked on the ooze's target stay there until the ooze dies,
  at every difficulty (decision 38, round 6's question; built in round 7),
  kept despite the lower `--reach` hit (round 8 question b).
- On heroic the rider stays mounted from his 85% until P2 resumes and
  spends its P1 energy only on clouds; decision 24 still holds on normal
  (decision 54, round 8 question a; built in round 9).
- No done call.

### Open questions

Round 9's: decision 54 on normal.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull; then the 10n and 10h
checks.

## Round 9 (build `6e62e1cd2`)

**Read:** the 25n (job 8) and 25h (job 9) window reports; all 60 traces
through `--healers`, `--abom`, `--chases`, `--phases`, `--bursts`, `--reach`
and the new `--transition`; the 60 of `b377e9b0b` through the same for the
verdict; per pull deaths by the blow and phase, the first tank and healer
deaths, healers alive and within heal distance of the tank in the 15 s
before it.

**Deaths by the blow,** per composition (60 wipes):

- 25N A: Eruption 81, melee 51, Transformation 51, Expunged 41, Slime 33.
- 25N B: melee 86, Eruption 83, Slime 34, Expunged 29, Transformation 27.
- 25N C: Expunged 130, melee 54, Eruption 44, Bloat 29, Transformation 22.
- 25H A: Expunged 118, Eruption 103, Bloat 37, Transformation 19, melee 18.
- 25H B: Expunged 115, Eruption 72, Bloat 35, melee 27, Transformation 24.
- 25H C: Eruption 99, Expunged 86, melee 41, Bloat 35, Transformation 30.

**Stop rules:** 0 of 10 clean everywhere. Eruption stays stuck; Expunged
Gas is picked a fourth time, which decision 54 waives.

**Previous verdict (the clamp):** healers past 38.5 yd of the player he
hits, up to the first tank death, 25N A 12.1% to 5.5%, B 10.5% to 6.2%, C
10.1% to 6.1%; 25H A 9.7% to 3.4%, B 12.0% to 7.1%, C 13.1% to 7.1%, still
57-93% staying (target under 5% and 3%, staying near 0). Tank deaths to
his melee did not drop: 25N first tank death in P2 to his melee 21 of 30
pulls (11), and in 12 of them all four healers were already dead (3 of 11
on `b377e9b0b`, where the living healers spent 33-81% of the 15 s before it
past heal distance in 5); 25H in P1 10 of 30 (8). Healers die earlier
(first healer death 25N A 4:25 to 3:56, B 4:15 to 3:50) and more to
eruptions (25N 15 to 48), mostly while staying. 25N eruption deaths 102 to
208 and P3 reached 14 to 7, from one build: watched, not called. 25N
Expunged Gas within a minute of the first tank death 134 to 61. Moving with
the raid under 80% 25N 52-56% to 54-61%, 25H 49-55% to 48-57%.

**Picked: Expunged Gas** (519), its 25H transition part, by decision 54.
Over the 22 transition pulls, its first 50 s killed a median 25: Expunged
Gas 246, Eruption 166, Bloat 59. Of its 100 chases, 67 ran unslowed and
were caught 20 times (194 dead), 33 slowed and caught 4 (41). A ride was
mounted at 85% in all 22, still at 80% in 14 with 0-100 energy, and every
one exited 2-45 s after 80%, all but one before he resumed 40-51 s after
it; each had spat the P1 ooze from 90 (22 spits before 80%).

Root cause: `GetPpAbomPlan` spits the ooze from 90 at any phase
(`PutricideAbomination.cpp` ooze pick, before this round) and exits once no
puddle is left and no spit held, and the heroic transition drops no puddle
to call a driver back.

**Fix (decision 54):** `HeroicRideHeld` (`PutricideAbomination.cpp`): on
heroic, from his 85% through P1 and, in P2, while he is passive, the rider
never takes the no-puddle exit; `cloudsOnly` drops the ooze spit on heroic
P1. The pickup exit (no tank holding him) still runs inside the hold, and
the hold calls no fresh driver: a new abomination starts at 0. In the
transition the old rule holds: cloud first, ooze from 90. Same code at 10H
and 25H; normal unchanged. No shared code. Review: P2's first 2 s count as
passive (`phase2Ms`), since he turns passive only on the first damage past
80% and a scan between could drop the hold.

**Reader:** `--transition` (his 85%, 80% and resuming, the ride at 85% and
80% with its energy and end, P1 ooze spits, the first 50 s of chases and
deaths). 48 tests pass; pb-check green.

**Next window should show:** 25H `--transition` with a ride mounted from
85% through his resuming in every transition pull, no ooze spit before 80%,
45+ energy at 80% in most; more of the transition's chases slowed (33 of
100) and fewer dead to unslowed catches (194); its first 50 s deaths under
a median 25 and Expunged Gas there under 246. Watch 25H P1 eruption deaths
(71: 18, 22, 31), the P1 ooze now unslowed, and Transformation deaths (73)
with the ride up about 40 s longer. Also watch the clamp: 25N eruption
deaths (208) and healers' eruption deaths while staying.

**Question.** (a) Decision 54 on normal. On 25N 5 of 30 pulls lost 83 to
Expunged Gas in the minute after the normal transition (iccn12, 6, 25, 21,
24): the first ride spends 45 on the P1 ooze and 45 on the first P2 cloud
(in iccn12 and 24 just before Tear Gas froze that chase), then exits under
45 with no puddle, and the cloud's next chase runs unslowed (iccn12, 25,
24) or with a new ride's spit 7.6 s late (iccn21). Options: (1) run
decision 54 on normal too (hold from 85% until he resumes, about 20 s
after 80%; no P1 ooze spit, which killed 1-2 on 25N in P1); (2) keep
decision 24 on normal. Recommended: (1), by decision 30, since the
mechanic exists on normal; `--transition` on 25N judges it.

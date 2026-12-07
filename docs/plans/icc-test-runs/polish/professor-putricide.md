# Polish log: Professor Putricide (25N, 25H)

Trace slug `professor-putricide`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-putricide`: the lower spire, Festergut and Rotface set done,
Festergut and Rotface despawned (a pull of theirs sends him to watch), his state
set back to not started so he resets attackable; dropped in his lab at (4356.6,
3185, 389.4); DC engages him on the main tank once he is attackable; the ICC
zone buff is off. Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/professor_putricide.py` (sections in its docstring,
`--bursts` is the `--summary`), tests in
`tools/botobs/tests/test_professor_putricide.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/professor-putricide.md`.

## State

### Fight model

- P1 (100-80%): an Unstable Experiment every 35-40 s, a Volatile Ooze and a
  Gas Cloud in turn; a puddle pair every 35 s; the off-tank drives the
  abomination. P2 (80-35%) adds goo and gas bombs. The normal transition
  stuns raid and adds with Tear Gas; the heroic one casts two more
  experiments. P3: Mutated Plague tank swaps, abomination gone.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim, usually 1-4 s after
  the adhesive lands; the eruption is shared within 10 yd of the ooze, so
  the stack must reach the victim inside that time. Before 1:05, eruptions
  with 6 or more sharers killed nobody (3-14k each). From 1:30 on, with the
  raid worn down, 10-18 sharers lost up to half; 1-5 sharers lost 23 of 31
  (12-61k each).
- Cloud: 8.05 yd/s against the kiter's 7; only Regurgitated Ooze (20 s,
  -50%) slows it. Caught at s stacks, Expunged Gas hits the whole raid for
  the per-stack amount times s(s+1)/2: 25N at 6 stacks, 22-31k on 24
  players, 8 dead; 25H at 7-10 stacks, up to 98k. On 25H the bloat's own
  ticks (1.9k a stack) kill kiters too.
- Mutated Transformation hits all but the driver every 2 s while the
  abomination lives: 57-71% of the raid's damage taken (25N 20-26k a second
  against 25-32k healed, 25H 36k against 38-39k). Four healers just cover
  it, so every eruption or Expunged Gas on top kills.
- Wipe shape on `71cd04ca2`: P1 holds. After the P1-P2 transition the
  eruptions start killing, and the first P2 cloud's Expunged Gas (25N A
  1:46, 25H A and C 1:56-1:58) or a run of small eruptions takes most of the
  rest within 30 s. 25N B and C lasted 6-7 min and died to his melee once
  both tanks were dead.

### Status on the newest build (`71cd04ca2`)

| Design | 25N | 25H |
|---|---|---|
| A | wipe 2:55, 32 deaths | wipe 2:38, 30 |
| B | wipe 7:08, 31 | wipe 2:23, 30 |
| C | wipe 6:08, 32 | wipe 2:10, 30 |

Deaths by the blow over the six: Ooze Eruption 58, his melee 40,
Mutated Transformation 36, Expunged Gas 30, Gaseous Bloat 11, Adhesive 6.

### Open failures, ranked

1. **Ooze Eruption** (58, every pull). Stackers held behind the stand's walk
   back (fixed round 1); the 12 and 22 yd rings leave the far side 24-44 yd
   from a victim, more than the ooze's 1-4 s at 7 yd/s (question a).
2. **Mutated Transformation** (36, every pull): the healers break even on
   it (question b).
3. **Expunged Gas and Gaseous Bloat** (41). The spit was spent on clouds
   with no victim (fixed round 1); an unslowed cloud outruns the kiter,
   faster along the wall. On 25H it caught kiters at 7-10 stacks, 0-6 s
   into the bloat (cause unread), others died to the ticks, and the second
   cloud took no damage.
4. **His melee on 25N** (34 of the 40 in B and C): after both tanks die
   (B 6:41, C 5:17) he walks through the raid. Cause unread.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1 | Stack, plague and kite walks take over a same-priority booking | pending |
| 1 | Spit only on a cloud chasing above 2 stacks, never under Tear Gas | pending |

### Rejected

- Waiting a booking out: 448 of 476 refused stack walks held 1-3 s on
  `71cd04ca2`, as long as the ooze takes.
- Spitting on any cloud once up: the slow lapsed before the chase began.
- Snares on the adds (immunity set -362); Hand of Freedom on the kiter
  (nothing slows it).

### The user's answers in force

- ICC zone buff off in every row (icc-test-runs plan, decision 1).
- 25n and 25h first, the 10n and 10h checks after.
- No done call.

### Open questions

- **(a) One loose ranged group?** Casters and healers on one side of the
  spot at 12 yd, 4.5 yd apart, hunters behind them at 22 yd, instead of
  rings all round him, so any ooze victim among them is within about 2 s of
  the rest. Recommended: the eruption is the top killer and the ring
  geometry, not the walk, decides who arrives. Cost: goo and Unbound Plague
  spacing must be rechecked on the new slots.
- **(b) The abomination tax.** A fifth healer at 25 (a DC comp change), or
  drive only while puddles crowd the spot. Recommended: five healers; the
  drive keeps puddles off a room that P3 needs.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull; then the 10n and 10h
checks.

## Round 1 (build `71cd04ca2`)

**Read:** both window reports (25n job 3, 25h job 4) and all six traces:
iccn1 A `631_3_professor-putricide_1796636680`, iccn2 B `631_4_…_1796636688`,
iccn3 C `631_11_…_1796590507`, icch1 A `631_22_…_1796591696`, icch2 B
`631_1_…_1796636672`, icch3 C `631_2_…_1796636666`.

**Deaths by the blow:**

- 25N A 2:55: Eruption 13, Expunged Gas 8, Transformation 8, melee 2.
- 25N B 7:08: melee 20, Eruption 7, one each Expunged, Transformation,
  Adhesive, Bloat.
- 25N C 6:08: melee 14, Eruption 10, Transformation 4, Slime 2, Goo 1.
- 25H A 2:38: Expunged Gas 11, Transformation 8, Eruption 8, melee 2.
- 25H B 2:23: Eruption 13, Transformation 9, Bloat 4, melee 2, Plague 1.
- 25H C 2:10: Expunged Gas 10, Eruption 7, Transformation 6, Bloat 5.

**Picked: Ooze Eruption, the stack arriving late.** A stack walk is a
combat walk; the stand's walk back books the same priority, and
`IsWaitingForLastMove` refuses an equal priority until the booking lapses.
`IccPutricideWalkAction::WalkTo` (`PutricideActions.cpp:62-85`) lowered a
booking only for the bot's own walk spot, so a stacker coming off its slot
waited. `--walks` over the six: 448 of 476 refused stack walks held 1-3 s,
almost all behind the stand. 25N A, victim Icnbap at 0:48.0: 13 walking, 13
held up. 25H C, Ichdar at 0:50.2: 12 walking, 11 held up; healer Ichdac's
stack moves were `r=wait`, `hpr` combat, from `hms` 2711 at 0:50.35 until
0:53.07, the eruption at 0:54.28.

**Fix:** `WalkTo` takes `takeOver`; with it, a booking of the walk's own
priority is lowered a step for the call and restored if the move fails.
Kite, plague and stack pass it (`PutricideActions.cpp:199, 224, 240`);
stand, dodge and abomination don't.

**Second, independent and small: the spit.** `PutricideAbomination.cpp:199-210`
spat on the first unslowed cloud in range. 25N A spat at 1:17.59 on a cloud
0.1 s old with no victim; the transition's Tear Gas landed at 1:18.31 and
held it, so Icnbal's bloat began at 1:37.34 unslowed, and Expunged Gas at 1:46.29 caught Icnbal at 6 stacks,
24 hit, 8 died. 25H C spat at 1:17.85 on no victim and at 1:39.38 on a
chase at 2 stacks. Fix: a cloud qualifies only with a victim above 2 stacks
(`CloudRepicking` false) and without Tear Gas 71618
(`SPELL_PP_TEAR_GAS_CREATURE`, `PutricideCommon.h`).

**Reader:** `--bursts` (the `--summary`) lists each eruption and Expunged Gas
with hits, deaths, damage range, victim and stacks; `--walks` counts refused
encounter walks by the walk holding them and stackers held up per victim;
`--abom` lists each spit cast with its cloud's chase. 26 tests pass.

**Next window should show:** `--walks` stack walks "held up" near 0 and few
stack, plague or kite rows held by the stand; `--bursts` more sharers per
eruption and fewer deaths from them in P1-P2; `--abom` every cloud spit
"chasing … at" 3 or more stacks, none "no victim"; on 25N no Expunged Gas
above 3 stacks on the first P2 kite.

**Previous verdict:** none, first round.

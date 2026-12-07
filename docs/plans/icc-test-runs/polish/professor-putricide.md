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
  stuns raid and adds with Tear Gas; the heroic one casts two more
  experiments. P3: Mutated Plague tank swaps, abomination gone.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s
  (p25 1.0, p75 2.9) after the adhesive lands, then re-picks; the eruption
  (25N 165.75k, 25H 243.75k) is shared within 10 yd of the ooze. A stacker's
  distance as the adhesive lands decides whether it shares (`--reach`, 60
  pulls on `3a80eba9f`): within 10 yd 96-99% hit, 10-15 yd 84-88%, 15-20 yd
  71-72%, 20-25 yd 45-55%, past 25 yd 16-20%. The adhesive's target is
  picked at the end of its 3 s cast, so nobody can move early.
- Cloud: 8.05 yd/s against the kiter's 7; only Regurgitated Ooze (20 s,
  -50%) slows it. Caught at s stacks, Expunged Gas hits the whole raid for
  the per-stack amount times s(s+1)/2; on 25H the bloat's own ticks (1.9k a
  stack) kill the kiter in most chases. On `3a80eba9f`, 25N: an unslowed
  chase ended caught 15 of 62 times, a spat one 4 of 120; 25H: kiter died 87
  of 144 chases, caught 17.
- Mutated Transformation hits all but the driver every 2 s while the
  abomination lives (25N 2.9k, 25H 4.4k). On `3a80eba9f`, up to the first
  death: 70% (25N, 22.8k/s) and 67% (25H, 29.6k/s) of the damage taken,
  against 27.0k and 33.7k healed a second; it ticked 90% (25N) and 72%
  (25H) of that time, 46% (25N) and 30% (25H) with no puddle and no cloud
  up. Healers on `6fb528b18`: never under 20% mana alive, casting 93-100%
  of their time alive: short of healing per second, not mana.
- The abomination moves at 16 yd/s; a spit costs 45 energy, 12 eats, and a
  new abomination starts at 0.
- Wipe shape on `3a80eba9f`: 25H dies in P1 at 1:00-1:10 as eruptions finish
  players worn down by Transformation (eruption deaths at a median 33%
  health before the blow, 80% under half). 25N holds P1 (no P1 eruption
  death); in P2 eruptions (median 29% health before the blow), Transformation
  and Expunged Gas kill, and long pulls end on his melee once both tanks are
  dead.

### Status on the newest build (`3a80eba9f`)

Every pull a wipe; median duration, deaths.

| Design | 25N | 25H |
|---|---|---|
| A | 0/10 clean, 6:28, 31-33 | 0/10 clean, 2:47, 29-32 |
| B | 0/10 clean, 5:04, 29-32 | 0/10 clean, 2:19, 29-32 |
| C | 0/10 clean, 6:26, 28-32 | 0/10 clean, 2:34, 29-32 |

Deaths by the blow, 25N: his melee 285, Expunged Gas 175, Mutated
Transformation 150, Ooze Eruption 150, Gaseous Bloat 54, Mutated Slime 46.
25H: Eruption 298, Transformation 241, Expunged Gas 133, his melee 103,
Bloat 84, Volatile Ooze Adhesive 28, Unbound Plague 23.

### Open failures, ranked

1. **Transformation wear** (Eruption 448 deaths, 80-84% of them under half
   health; Transformation 391). Round 3: drive only while puddles crowd the
   spot (decision 8). If it holds and the four healers still fall short,
   decision 8's next steps are heal choice, then a fifth healer.
2. **His melee** (388; 25N 285 in 30 pulls, first a median 4:12): he walks
   through the raid once both tanks are dead. Cause unread; with the drive
   gated the off-tank stands on foot between puddle pairs.
3. **Expunged Gas and Gaseous Bloat** (446). Unslowed chases on 25N end
   caught 24% of the time. Some are caught within 5 s of the bloat (icch22
   A: 4.4 s in, 8 stacks), so that kiter started close to the cloud; unread
   past that. The gated drive earns fewer spits (fight model), so watch it.
4. **Eruption reach**: 39-40% of stack walks still start past 15 yd.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1 | Stack, plague and kite walks take over a same-priority booking | holds: 3-6% of stack walks held up, every composition |
| 1 | Spit only on a cloud chasing above 2 stacks, never under Tear Gas | holds: spat chases on 25N caught 4 of 120 against 15 of 62 unslowed |
| 2 | One loose ranged group behind him, hunters behind it at 22 yd | holds on reach (starts past 15 yd 62-64% to 39-40%, hit 62% to 73-74%); eruption deaths 25N down, 25H B and C up from wear |
| 3 | Drive only while a puddle crowds the spot, exit once none is left | pending |
| 3 | With no spot clear, move the spot only for 2 yd more clearance | pending |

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

None.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull; then the 10n and 10h
checks.

## Round 3 (build `3a80eba9f`)

**Read:** both window reports (25n job 1, 25h job 2); all 60 traces through
`--reach`, `--bursts`, `--spread`, `--abom`, `--adds`, the damage taken by
source up to the first death and each eruption death's health (now
`--wear`), and the abomination, puddles and clouds present per snapshot.

**Deaths by the blow,** per composition over its 10 pulls (all wipes, 25N
2:42-8:29, 25H 1:40-3:02):

- 25N A: melee 98, Eruption 68, Transformation 61, Expunged 27, Mutated
  Plague 19, Bloat 17.
- 25N B: melee 115, Transformation 61, Expunged 46, Eruption 43, Bloat 20.
- 25N C: Expunged 102, melee 72, Eruption 39, Mutated Slime 35,
  Transformation 28, Bloat 17.
- 25H A: Transformation 101, Eruption 71, Expunged 61, melee 26, Bloat 26.
- 25H B: Eruption 107, Transformation 75, melee 50, Expunged 29, Bloat 22.
- 25H C: Eruption 120, Transformation 65, Expunged 43, Bloat 36, melee 27.

**Previous verdict (the group).** Reach holds everywhere: stack starts past
15 yd 25N 1534 of 3947 (39%, rings 62%), 25H 654 of 1635 (40%, rings 64%);
stackers hit 73% and 74% (rings 62%). Median stacker distance 25N A 11.9, B
12.5, C 11.3 yd; 25H A 10.8, B 13.9, C 12.6 (iccn5 B on the rings 21.0). P1
eruptions median 15 hit on both (target 17 missed). Eruption deaths 25N A
83 to 68, B 105 to 43, C 91 to 39; 25N P1 eruptions killed 0 of 113. 25H A
105 to 71, but B 94 to 107 and C 82 to 120; 25H P1 eruption bursts killed
162 (rings 214). 25H Unbound Plague deaths 23 (25 before): not up.
`--spread`: spot spans a median 18 (25N) and 6 (25H) a pull against 26 and
7 bearings.

**Picked: Ooze Eruption, root cause the Transformation's wear** (Eruption
448 deaths, Transformation 391). With the stack fixed the victims no longer
die for lack of sharers: 25N P1 eruptions at a median 15 hit killed nobody,
while 25H ones at the same 15 killed 162. The eruption's own `dmg` row
gives the health before the blow: median 29% (25N, 152 deaths) and 33%
(25H, 314), 84% and 80% under half. Up to the first death Transformation
was 70% (25N) and 67% (25H) of the damage taken, 22.8k and 29.6k a second
against 27.0k and 33.7k healed. Example icch28 A
`631_58_…_1796653672`: Transformation ticked 46 of the first 63 s; the
1:03.3 and 1:07.3 eruptions hit 16 and 15 for 6.1-14.6k and killed 7, all
at 19-39% health before the blow.
The abomination is driven from the first tank hold to P3
(`PutricideAbomination.cpp:65-118` on `3a80eba9f`) and slashes once no
puddle is left (`:251-265`): 46% (25N) and 30% (25H) of the time up to the
first death it lived with no puddle and no cloud up. Classified: the
user's answer to round 1 question (b), decision 8.

**Fix:** `PutricideAbomination.cpp`. A driver is elected only while a
puddle's edge lies within 22 yd of the spot (`PuddleCrowds`, the back row's
reach); otherwise `st.driver` is empty and the bot plays its role (a tank
stacks and melees the adds). Riding, after the spit check, it exits once
no puddle is left at all, unless it holds a spit's energy while an
unslowed cloud lives; while any puddle is up it eats as before, the most
crowding first. Same path at 10 and 25, normal and heroic; a human
driver's abomination still holds the bots off the table.

**Second, small and independent: spot flapping.** In 3 of 60 pulls (iccn5
B, iccn13 A, iccn24 C) the spot swung between two spots every 0.5-1.5 s,
11-27 times, the group bearing with it (iccn24 at 6:22-6:42 between 11 and
12, the bearing 180 degrees each time). With no spot clear,
`UpdateSpot`'s fallback took the widest every scan, and two puddles growing
0.5 yd in turn swapped the ranking (iccn5 at 0:10.5: puddles 15.3 yd from
spot 10 and 15.1 from 14, both fouled). Fix: `PutricideStands.cpp`, the
fallback moves only when the widest beats the current by 2 yd.

**Reader:** `--wear` (up to the first death: damage taken a second by
source, healing, Transformation's uptime; eruption deaths' health before
the blow), in the `--summary` with `--bursts`. 32 tests pass.

**Next window should show:** `--wear` Transformation uptime up to the first
death well under 90% (25N) and 72% (25H), its share of damage taken under
67-70%, eruption deaths' median health up from 29-33%; Transformation
deaths under 150 (25N) and 241 (25H), eruption deaths under 150 and 298;
`--abom` an `exit` and a new `drink` per puddle pair. Watch: Regurgitated
Ooze casts (25N 131, 25H 42 in 30 pulls each) and Expunged Gas (175, 133)
for a rise from the lost energy, Slime Puddle and Mutated Slime deaths (4, 46) for puddles left
longer; `--spread` no A-B-A spot flip within 3 s (50 in 3 pulls).

**Previous verdict:** the group holds on reach; eruption deaths fell on 25N
and on 25H A, rose on 25H B and C, where the wear decides (above).

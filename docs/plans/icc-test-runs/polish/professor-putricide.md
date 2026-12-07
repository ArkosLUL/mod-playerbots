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
`docs/raids/icecrown-citadel/professor-putricide.md`. Older rounds:
`history/professor-putricide.md`.

## State

### Fight model

- P1 (100-80%): an Unstable Experiment every 35-40 s, a Volatile Ooze and a
  Gas Cloud in turn; a puddle pair every 35 s; the off-tank drives the
  abomination. P2 (80-35%) adds goo and gas bombs. The normal transition
  stuns raid and adds with Tear Gas; the heroic one casts two more
  experiments. P3: Mutated Plague tank swaps, abomination gone.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s
  (p25 1.0, p75 2.9) after the adhesive lands, then re-picks; the eruption
  is shared within 10 yd of the ooze. A stacker's distance as the adhesive
  lands decides whether it shares (`--reach`, all 60 pulls on `6fb528b18`):
  within 10 yd 96-98% hit, 10-15 yd 88-91%, 15-20 yd 66-74%, 20-25 yd
  57-58%, past 25 yd 6-41%.
- Cloud: 8.05 yd/s against the kiter's 7; only Regurgitated Ooze (20 s,
  -50%) slows it. Caught at s stacks, Expunged Gas hits the whole raid for
  the per-stack amount times s(s+1)/2; on 25H the bloat's own ticks (1.9k a
  stack) kill kiters too.
- Mutated Transformation hits all but the driver every 2 s while the
  abomination lives (25H 4.4-4.6k): 57-71% of the raid's damage taken on
  `71cd04ca2`. Healers on `6fb528b18` (all 30 pulls per raid): never under
  20% mana alive, casting a median 93% (25N) and 100% (25H) of their time
  alive, overheal 28-32%, Innervate 0.2-0.3 casts a pull: short of healing
  per second, not mana. Effective `heal` rows a second alive: druids 7.2k
  (25H 8.5k), paladins 6.1k (8.2k), shamans 5.4k (7.3k), priests 3.5k
  (4.1k); priest shields are `abs` rows left out, so whether priests really
  heal less is unchecked.
- Wipe shape on `6fb528b18`: 25N holds P1 (P1 eruptions killed 4 in 30
  pulls); after the transition eruptions and Transformation kill, Expunged
  Gas in a third of pulls, and the long pulls end on his melee once both
  tanks are dead. 25H dies in P1 or just past 80%: eruptions with 7-14
  sharers kill whoever Transformation has worn down (214 P1 eruption deaths
  in 30 pulls).

### Status on the newest build (`6fb528b18`)

Every pull a wipe; median duration, deaths.

| Design | 25N | 25H |
|---|---|---|
| A | 0/10 clean, 4:46, 31-33 | 0/10 clean, 1:56, 29-32 |
| B | 0/10 clean, 4:36, 30-31 | 0/10 clean, 2:07, 28-31 |
| C | 0/10 clean, 6:01, 29-32 | 0/10 clean, 2:18, 30-32 |

Deaths by the blow, 25N: Ooze Eruption 279, Mutated Transformation 207, his
melee 185, Expunged Gas 105, Gaseous Bloat 65, bomb blast 33. 25H: Eruption
281, Transformation 281, Bloat 103, his melee 101, Expunged Gas 77, Unbound
Plague 25.

### Open failures, ranked

1. **Ooze Eruption** (560, 58 of 60 pulls). Stackers start too far from the
   victim: on the rings 62-64% of stack starts were past 15 yd, and 42-44%
   of those arrived (round 2: the group).
2. **Mutated Transformation** (488, 59 of 60): four healers short of
   healing per second while the abomination lives (decision 8: drive only
   while puddles crowd the spot, better heal choice, before any fifth
   healer). Not taken in round 2: not small, and it would blur the group's
   verdict. Check first what gating does to the spit's 45 energy, which only
   Eat Ooze earns.
3. **His melee** (286; 25N 185 in 30 pulls, median first 4:04): on 25N he
   walks through the raid once both tanks are dead. Cause unread.
4. **Expunged Gas and Gaseous Bloat** (350). Every cloud spit now lands on a
   chase at 7-10 stacks (about 1-3.5 a pull), yet kiters are still caught
   at 4-10 stacks. Cause unread.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1 | Stack, plague and kite walks take over a same-priority booking | holds: 3-6% of stack walks held up, every composition |
| 1 | Spit only on a cloud chasing above 2 stacks, never under Tear Gas | holds: all 121 cloud spits on chases at 7-10 stacks, none on no victim |
| 2 | One loose ranged group behind him, hunters behind it at 22 yd | pending |

### Rejected

- Waiting a booking out: 448 of 476 refused stack walks held 1-3 s on
  `71cd04ca2`, as long as the ooze takes.
- Spitting on any cloud once up: the slow lapsed before the chase began.
- Snares on the adds (immunity set -362); Hand of Freedom on the kiter
  (nothing slows it).
- Rings round the spot at 12 and 22 yd: a victim on one side sits 20-44 yd
  from the far side, past the ooze's 2 s (replaced in round 2).

### The user's answers in force

- ICC zone buff off in every row (icc-test-runs plan, decision 1).
- 25n and 25h first, the 10n and 10h checks after.
- Two tanks, no lane proposes a third (decision 7).
- Four healers unless a fifth is shown necessary: first make the four
  perform, druids Innervate healers; here drive the abomination only while
  puddles crowd the spot and check heal choice first, and ask for a fifth
  only with evidence both fall short (decision 8, round 1 question b).
- One loose ranged group on one side, hunters behind (decision 9, question
  a; built in round 2).
- No done call.

### Open questions

None.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull; then the 10n and 10h
checks.

## Round 2 (build `6fb528b18`)

**Read:** both window reports (25n job 1, 25h job 2), all 60 traces through
`--walks`, `--abom`, `--bursts` and two scratch measures now in the reader as
`--reach`, plus where melee stand.

**Deaths by the blow,** per composition over its 10 pulls (all wipes, 25N
2:39-8:21, 25H 1:27-3:23):

- 25N A: Transformation 89, Eruption 83, melee 60, Expunged 40, Bloat 16.
- 25N B: Eruption 105, melee 64, Transformation 57, Expunged 30, Bloat 22.
- 25N C: Eruption 91, Transformation 61, melee 61, Expunged 35, Bloat 27,
  bomb blast 14.
- 25H A: Transformation 110, Eruption 105, melee 34, Bloat 30.
- 25H B: Eruption 94, Transformation 85, Bloat 34, melee 31, Expunged 26.
- 25H C: Transformation 86, Eruption 82, Expunged 44, Bloat 39, melee 36.

**Previous verdicts.** Walk takeover holds: stack walks first refused 25N A
44 of 1461, B 38 of 1112, C 46 of 1488; 25H A 25 of 538, B 46 of 589, C 38
of 553 (round 1: 448 of 476 refused walks held 1-3 s). P1 eruptions on 25N
killed 4 in 30 pulls (A 1, B 3, C 0), but 25H P1 eruptions still killed 214
(A 82, B 72, C 60) at a median 12-14 hit: walks start at once, yet start too
far. Spit holds: cloud spits 25N A 35, B 21, C 34, 25H A 10, B 9, C 12, all
on chases at 7-10 stacks, none on no victim. Expunged Gas still 13 bursts on
25N (105 deaths) and 15 on 25H (77); that is failure 4.

**Picked: Ooze Eruption, stackers too far** (560 deaths). The rings
(`PutricideStands.cpp:58-64` on `6fb528b18`) put healers and casters 12 yd
round the spot, hunters and overflow at 22: a victim on one side is 20-44
yd from the far side. `--reach` over all 60, stackers by distance to the
victim as the adhesive landed, hit:

| yd | 25N | 25H |
|---|---|---|
| 0-10 | 701/714 98% | 249/258 97% |
| 10-15 | 544/597 91% | 209/237 88% |
| 15-20 | 362/488 74% | 133/201 66% |
| 20-25 | 313/545 57% | 132/229 58% |
| 25+ | 218/1092 20% | 125/452 28% |

25N: 2125 of 3436 stack starts past 15 yd, 42% hit; 25H 882 of 1377, 44%.
The ooze takes a median 2.0 s. Example: iccn5 B `631_3_…_1796643938`,
Icnfay (melee) rooted at 0:52.16, eruption at 0:54.16: its 14 stackers
started 18.9-37.0 yd off, one arrived, 8 hit in all. Victims: 25N ranged
134, melee 127, healers 76, tanks 5; median hit 15 on ranged and healer
victims, 12 on melee.

**Fix (decision 9):** `PutricideStands.cpp`. Healers and casters take a hex
lattice 4.5 yd apart round an anchor 10 yd from the spot, kept 6.5-16 yd
from it (inside goo's exclusion): 19 slots, nearest the anchor first
(`GroupOffsets`); twelve fill a cluster 16.2 yd across at most, 8.2 yd
between two on average. Hunters and the overflow take a back row of 7 at 22
yd, 16 degrees apart. The core is the usable group slots nearest the
anchor, one per healer and caster (`AssignSlots`). The bearing, one of 16
(`pp.group`), is re-picked on a spot move or once the core reaches more than
2 slots past its size, counting bombs armed and puddles 2 yd wider
(`GroupCost`, `UpdateGroup`): nearest behind him among those within that
bound, else the tightest, on an unmoved spot only if more than 2 slots
tighter than the current (review: without that, a room full of puddles in
P3 would swing the whole group on every 1-slot change). Behind, because 83%
of melee within 12 yd of him stood 90-180 degrees off his tank (14 pulls
sampled), so melee victims sit near the group. The slots lie inside the probed 42 yd disk (at most 38 yd
from the centre), unprobed themselves: no Docker in this lane. Watch on
25H: a plague carrier's lattice neighbours (4.5 yd) sit inside the dodge's
5 yd trigger and step off until it leaves.

**Second, (b): not taken.** Gating the drink adds an exit and a 54 yd walk
back per puddle pair, and the spit's energy only comes from eating; taking
it now would also blur this fix's verdict, since eruption deaths fall with
health too. Next round's pick unless eruptions still lead.

**Reader:** `--reach` (stackers by distance to the victim as the adhesive
landed, and the share hit), `--spread` shows `pp.group`, slots read
`group`/`back`. 30 tests pass.

**Next window should show:** `--reach` median stacker distance under 12 yd
(iccn5 B on `6fb528b18`: 21.0) and 85%+ hit; `--bursts` median 17+ hit on
P1 eruptions (12-15 now); 25H P1 eruption deaths well under 214 in 30
pulls, 25N P2 eruption deaths under 286; `--spread` bearing changes about as
often as the spot moves; 25H Unbound Plague deaths (25) and `--dodges`
carrier rows not up much.

**Previous verdict:** walk takeover and spit both hold (above).

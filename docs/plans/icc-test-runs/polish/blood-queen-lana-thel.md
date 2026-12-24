# Polish log: Blood-Queen Lana'thel (25N, 25H)

Trace slug `blood-queen-lana-thel`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-queen`: the lower spire and the council set done, the
princes and the intro NPC despawned (an evading prince would undo the council's
kill); dropped in her bowl at (4575, 2769, 400.14); DC engages her on the main
tank; she respawns 20 s after a wipe; the ICC zone buff is off but at 25H,
where from `72e8bfe59` every member and pet carries 30% (decision 205). Comps:
25 2 tanks, 5 healers (decision 61); 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_queen_lana_thel.py` (`--summary` is `--pace`,
`--mirror` and `--whirl`; `--guide` the video guide's tactics), tests in
`tools/botobs/tests/test_blood_queen_lana_thel.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/blood-queen-lana-thel.md`.

## State

**Fight model.** Her melee hits a tank for about 20k from the front at 25N
(25k at 25H), 25-35k from behind. Every 2.5 s from 2.5 s while she has a
victim, Blood Mirror links it to the nearest other living player (70838),
who takes each hit again after the victim's mitigation (70821): the bot
mirror (A blood DK, B and C bear) must be that player, so a walker passing
nearer her victim than the mirror takes it, at a landing too while the mirror
walks back; at 25H one mirrored hit takes 40-50% of a bear's health. Main
tanks: A and C protection paladin, B warrior. She stops at the room centre
about 4 s in; the main tank drags her 35 yd east to the tank spot by 8 s. An
immune victim loses her. Shroud of Sorrow ticks the raid every 2 s (25H
4889, about 30% resisted), raised by her damage done (Presence; Berserk at
5:30 ×6); healers run dry at 2:10-4:50. Air phase at 2:07, then 100 s after
she reaches the centre (her walk 2.6-3.7 s, Incite Terror at its end,
Bloodbolt Whirl about 7 s later: 3 ticks 2 s apart, each bolt landing 850 ms
after its tick, the last up to 2.5 s after the channel; she lands 11.8 s
after the cast on her top threat). Whirl bolts are shadow and arcane, resist
on the lower (arcane, so Aura Mastery does nothing) and skip her damage
done. Whirls at 25 at 2:17 and 3:59-4:00 (under the 2 min cooldown of
Divine Sacrifice and Anti-Magic Zone), at 10 at 2:14 and 4:17. Pacts at
0:20, then every 30 s, 2:34 after the first landing. On 25-man the last
Swarming Shadows warning (about 2 s) comes 7.9-9.9 s before the first fear
and 1.6-3.1 s before the second; shadows 38163 live 80 s, so a lane's near
arc stays fouled, and the 2:00 trail can end boxed between the 1:30 trail
and the wall 0.1-1.9 s before the fear with its carrier in its last shadow.
Incite Terror's flee runs a victim within 28 yd of her outward, one 28-43 yd
off a random 9-18 yd. Each air phase stalls her health about 20 s (~4%).
Before her first bite at 15 s she latches at x 4621.6-4625.7; melee group
spots hang off that latch. The bite takes her top threat but her victim and
vampires (the mirror can be bitten), and charges her to that player; out of
the main tank's reach she walks back to 9.2 yd short of it. A bite 4.0-8.7
yd toward the centre from her ends her on the ramp spot. The brakes hold
casts, not DoTs or shots under way, a running Misdirection (35079),
Bladestorm's 6 s or Killing Spree's 2 s. Bot bites go to the most damage
done. Essence lasts 60 s at 25 (75 s at 10), Frenzy 10 s (15 s), its pacify
(72649, 72650) a magic debuff friendly dispels lift, freeing little but the
bite. Boss health ×1.3 here. Twilight Bloodbolt (4 at 25, 2 at 10) splashes
6 yd, never its target; the first volley after a landing (4.9-5.8 s on)
splashes about twice another's, melee on their spots. Force of Nature's
treants appear within 5 yd of the druid's target; the floor ends 38.4-39.3
yd from the centre on the dais (37-39 round the room but the entrance), and
one fell to the Crimson Hall floor with her 38 yd out. The movement gate
refuses only a lower-priority move while a bot moves (since `9f98a5838`); a
bot mid-cast runs no trigger, so a walk due then waits for the cast unless
another bot's tick breaks it. A Pact ticks every 0.5 s: at 0.5 s and each
second after it hits everybody outside it within 10 yd of a member (0.6k at
25N, 0.9k at 25H), then ends if all members are within 5 yd.

**Why 25N meets Berserk.** Median 25N kill 5:17-5:32 from `041dcf02a`, 5:19
on `50b75b0cb`: five healers for four (decision 61), about 5%; the ground
bite hold, about 2% (dropped r15); core fixes (decision 136), 1-2%.

**Compositions on `9aed8c1b4`** (r21 code): A, B and C 10 of 10 clean at
25N (median kill 5:20) and at 25H (4:49). Her 25N 5:00 health (means) A
11.8%, B 11.6, C 10.8 (11.4, 11.5, 10.3 on `50b75b0cb`). No 10-man jobs: 10N
passed on `42a171ef9`; 10H 0 of 30 on `6e62e1cd2` (no buff).

**Open failures, ranked** by pulls missed (61 pulls of `9aed8c1b4`; 10H on
`6e62e1cd2`):

1. Every bite late: 945 bot bites 2.7 s (25N) and 3.1 s (25H) after the
   Frenzy, the biter pacified and walking 19-20 yd. Fixed r22 (417a).
2. Every Pact long: 560 lasting 3.3 s with 19 hits on others each, the
   farthest member 28 yd off. Fixed r22 (417b).
3. `pact cover`, 4 pulls: no Divine Sacrifice at the 3:59 Whirl with a second
   holder's ready (Divine Hymn or Tranquility dealt, or nothing); no death.
   Whirl deal, not picked.
4. Landing link, 1 pull (iccn25 A, its one death): a mage dealt dais node 28
   stood 11.7 yd from the main tank with the mirror 16.5 yd off, held Blood
   Mirror 2.3 s and died to Delirious Slash at 4:16. New cause; not picked.
5. `first vampire`, 1 pull (Misdirection on Ichrax, she bit the planned
   Ichrak), and `walk back`, 1. Not picked.
6. Swarming Shadows at the second fear and damage at Berserk: no death on
   this build. Picked r1, r2, r4-r6, r8, r10-r13, r15. Stuck.

**Fixes in place:**

- r1-r9, decisions 21, 27, 34, 35, 44-46, 55: opening hold, mirror beside
  the tank spot, tank stance, Innervate on healers; carrier fear guards,
  Mass Dispel on a feared carrier first, air nodes held 3 s past the Whirl,
  Fear Ward keeper, Tremor per shaman party; five melee groups, Whirl covers
  held (`bql.coversave`), bites to the most damage done, heal spread,
  redirects on the main tank, mirror healer and beacon. Work, the keeper
  partial at 25H.
- guide and r10-r13, decisions 81, 89, 114: air bite hold, no bite on an
  immune player, lust after the last Whirl, Whirl personals, saved buttons,
  shadow detours; Pact cover, Nitro Boosts, first-vampire Misdirection,
  Wrath and save holds, Charge blocked aloft. Work.
- r14-r17, decisions 156, 160, 189: bite targets pause; lane entries weigh
  every clear point and trailing past her; no ground bite hold; carrier
  casts broken from the warning; the planned first vampire behind her toward
  the centre; the tank stand off shadows. Work.
- r14-r15, r18-r20, decisions 155, 224: the first vampire planned on threat,
  the others braked at 85% of it, released at 80%; the Misdirecting hunter
  held from its 35079's end; no Bladestorm or Killing Spree before the bite.
  Works: 60 of 60 on `50b75b0cb` (57 before), no 25N health cost.
- r18: healer nodes off the main tank's held stand; bite walks aimed past a
  target by her victim. Work.
- r19-r20: walks detour round her victim, the ring the mirror's distance
  plus 1 yd. Works: no landing link in 121 landings (2 before).
- r20: nodes dealt for a shadow-clear walk; a stand walk a shadow blocks
  stops. Works: no `--loops` run in 60 (51 of 60 pulls before).
- r21: Aura Mastery off the Whirl cover (single-school `ResistAuraOf`); the
  Whirl hit as bolts at base plus Shroud times her damage done; Frenzy
  pacify on `dispel_whitelist`; `icc bql treant hold` past 32 yd; reader
  `--dispels`, `--treants`. Works.
- r22, decision 417: the bite's target walks to its biter just before the
  Frenzy; the Pact meets where its longest walk is shortest; casts broken for
  both; Pact boots from 10 yd; reader `--meets`. Pending.

**Tried and rejected:**

- Ice Block or Will of the Forsaken as a carrier guard (roots it on its
  trail; 100 ms immunity); a keeper ward with no trail margin (carriers with
  0.04-0.11 s left spent the second fear's ward).
- A healer hold on topped-up targets for 25H mana: loses more than it saves.
- Both tanks together over the air phase (each takes the other's splash); a
  Beacon of Light per tank (no design has two holy paladins).
- The video sheet's spread rings, Pact marker, class bite order and
  clock-timed cover stagger: held by the lattice, the picked Pact place,
  damage ranking and predicted hit.
- Lane entries barred when their trail passes her (58-67 yd walks across the
  centre), or weighed without the cost for trailing past her (79 walks
  within 8 yd of her, from 56; r14 replays).
- The ground bite hold: about 2% of her health by Berserk for fewer
  bite-pair splashes at the first Whirl (decision 160).
- For the boxed 2:00 carrier (r18 replay of icch30): a dodge refusing paths
  through shadows (every other exit lay in the wall); Mass Dispel ranking a
  feared player in shadows (both priests 37-41 yd off).
- Timing the first-vampire Misdirection to cover the bite: its hunter idles
  as long before it, and the planned player's lead comes later.
- The mirror healer breaking a cast to walk into reach: its seconds out of
  reach are urgent heals on the mirror that land.
- Melee held off the first volley after a landing (r21): no death from it,
  and the hold costs about 5 s of melee damage a landing.
- A Pact place among the stand nodes only (0.1-0.2 s longer) or on a 3 yd
  lattice (0.06 s shorter; r22 replays).

**User answers in force** (`icc-test-runs.PLAN.md`): zone buff off; 7, two
tanks; 61, five healers at 25, two at 10; 8, druids Innervate healers; 21,
34, one priest's Fear Ward kept for the first unwarded carrier; 27, Tremor
per shaman party; 30, every difficulty unless heroic-only or a window shows
normal loses; 35, five melee groups; 40, 25H 8 kills of 10 per design,
deaths not counted; 44, bites to the most damage done in reach; 45, heal
spread here only; 46, 89, redirects on the main tank, one hunter's first on
the planned first vampire; 55, one healer puts the mirror first; 62, the
video guide; 81, Pact covers; 114, Nitro Boosts where the run decides a
death; 135, the enchant fix; 136, core fixes are normal; 155, the first
vampire is the eligible damage dealer with the most threat at 8 s; 156, a
bite target over 3 yd off pauses its stand walk; 160, no ground bite hold,
the air hold kept; 189, the planned first vampire behind her toward the
centre from 8 s, at 10-man too; 198, the stuck rule waived for `first
vampire` and `walk back` while each round's fix holds for its own cause;
205, 25H with the 30% zone buff; 224, damage dealers braked at 85% of the
planned first vampire's threat, released at 80%; 255, keep polishing past
the done rule, the first-vampire question closed; 259, druids hold Force of
Nature while she stands past the probed dais edge; 260, decisions 155, 189,
156, 224, 114, 35 and 40 lane may tune; 261, Aura Mastery covers the Pacts
only, the Whirls keep their other raid cooldowns; 265, fix the Whirl
estimate and the Frenzy dispels; 417, the bite's target walks to its biter
(when it leaves: lane may tune), a Pact meets where the longest walk is
shortest with no more hits than the fixed spot; every mechanic polished until
bots do it in every pull. Done call: 25N 8 of 10 clean per design (met on 12
builds from `98994c87b`, last `9aed8c1b4`; missed on 6, last `490b0daf0`),
25H 8 kills of 10 per design (met on the last four builds, `72e8bfe59` to
`9aed8c1b4`), then the 10N (passed on `42a171ef9`) and 10H checks.

**Open questions:** none.

## Round 22 (build `9aed8c1b4`)

Read: both window reports; all 61 traces (60 of the build, one later 25H
pull) through `--guide`, `--loops`, `--treants`, `--dispels`, `--landings`
and the new `--meets`; replays of 920 Frenzies and 560 Pacts from the
snapshots; iccn25's landing row by row. Order: decision 417, both points.

**Deaths by mechanic.** 25N: iccn25 A mage Icnzak, Delirious Slash 4:16. 25H:
none.

**Root causes:**

- Bite: a target was handed only at the Frenzy and stood still, by damage
  done and so 20.7 / 22.0 yd off (25N / 25H, mean). In reach, a bite took 0.3
  s: the rest is the walk. Within 6 s before 460 Frenzies a mode the target
  was in a Pact 21-30 times, feared 12-19, in shadows 2; the biter in a Pact
  24-27.
- Pact: the fixed spot lay 28 yd (median) from the farthest member, their own
  best place 15. A quarter of the ranged members started 1 s or later, up to
  2.3 s: mid-cast they run no trigger.

**Fix** (the same at 10/25, normal/heroic; a human target or Pact member is
walked to as before, a human biter's target walks to him; Blood-Queen files
only, no shared code):

- `BloodQueenBites.cpp`: targets handed from 8 s before the Essence ends
  (`BitesSoon`); biters trade uncalled targets for 2 yd or more
  (`SwapFarTargets`: 14 yd in the replay, 16 by the Frenzy); `CallTargets`
  calls a target at its run plus 1 s before the Frenzy, `BreakMeetCasts` breaks
  its cast at the run plus 0.5 s if it can walk; `GetBqlBiteMeet` gives its
  goal. Target dead, linked by the Pact, feared or a carrier: boss doc, Duties.
- `icc bql bite meet` (emergency +1, under the Pact and Tremor), its hold
  passing the dodge, the lane, the Pact and the keeper's walk; the stand waits.
  A shadow across every way stops it, so no stand-and-dodge loop.
- `BloodQueenPact.cpp`: `PickPactPlace`, once per Pact; `BreakPactCasts`.
- `BloodQueenActions.cpp`: the four copies of the leg walk folded into
  `WalkLeg` and `StopWalk`; `IsWalkOpen` shared from `BloodQueenState`.
- Reader: `--meets`, `bql.bitecall`, picks held from before the Frenzy,
  `bql.pact` as coordinates; `--guide` unchanged on all 61; tests.

**Retunes:** call lead 1 s (0 if targets wait beside their biter over 1.5 s;
2 if bites come over 1 s after the Frenzy); cast broken at 0.5 s; hand-out 8
s; trade gain 2 yd; Pact boots 20 to 10 yd (back to 20 if fewer than half the
walks over 20 yd get them); Pact lattice 4 yd within 28 yd (back to
`FixedPactSpot` if a member stands still on its way or hits on others rise
over 19).

**To navprobe:** the lattice (4595.709 + 4i, 2769.419 + 4j), i and j -7 to 7,
within 28 yd of (4595.709, 2769.419): 149 points, z by `GetMapHeight` within
2.5 yd of 400.14.

**Next window should show** (`--meets`, old figures beside it): Frenzy to
bite p50 near 0.5 s at 25N (2.7) and 25H (3.1), p90 under 2.5 (5.4, 5.5);
the biter walking under 5 yd (19.0, 20.1), the target 1.5-2.5 s (0); most
targets called; Pacts 2.3 s mean (3.3, 3.3), hits on others at most 19 a Pact
(19.5, 19.3). No mind control, no link off the mirror by a meet walk, no
`--loops` run, 25N 5:00 health lower. At 25N the fifth Frenzy wave comes about
5 s earlier (5:20 here) with 8-9 players left for 16 vampires: a wipe or mind
controls after 5:15 mean the hand-out has to spare that wave.

**Previous verdict** (r21, per composition; dispels on a frenzied player, of
all): 25N A 0 of 95, B 0 of 73, C 0 of 77; 25H A 0 of 101, B 0 of 84, C 0 of 85
(808 of 1314 before): works. Aura Mastery at a Whirl 0 in A, B, C at both;
with Divine Sacrifice it covered 134 of 291 Pacts at 25N, 126 of 270 at 25H:
works. Second-Whirl
deaths 0 (25H 3 before): the estimate works. Treants: 40 casts at 25N, 42 at
25H (A and B; C has no such druid), none fell, 8 vetoed, all 25H A: works, under
the 20% back-out.

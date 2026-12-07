# Polish log: Blood-Queen Lana'thel (25N, 25H)

Trace slug `blood-queen-lana-thel`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-queen`: the lower spire and the council set done, the
princes and the intro NPC despawned (an evading prince would undo the council's
kill); dropped in her bowl at (4575, 2769, 400.14); DC engages her on the main
tank; she respawns 20 s after a wipe; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_queen_lana_thel.py` (`--summary` is `--pace`,
`--mirror` and `--whirl`), tests in
`tools/botobs/tests/test_blood_queen_lana_thel.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/blood-queen-lana-thel.md`.

## State

**Fight model.** Her melee lands about 20k on a tank from the front at 25N
(25k at 25H), 25-35k from behind. From 2.5 s, every 2.5 s, Blood Mirror links
her victim to the nearest other alive player (70838), who takes each hit again
after the victim's mitigation (70821): the bot mirror tank (A: blood DK, B and
C: bear druid) must be that player all fight. Shroud of Sorrow ticks every 2 s
on the whole raid (25H 4889); at 25H healing keeps pace with it until about
2:30 (`--heal`), then healers run dry (2:26-3:50) and the raid dies to Shroud;
once the mirror dies, a damage-dealer mirror takes over, dies, and the link
walks through the raid. Air phase at 2:07, then 100 s after she reaches the
centre (her walk 2.6-3.7 s, Incite Terror at its end, then Bloodbolt Whirl at
the top about 7 s later: 3 ticks 2 s apart, each bolt landing 1.3 s or more
after its tick, the last third up to 2.5 s after the channel ends; she lands
about 11.8 s after the cast). On 25-man the last Swarming Shadows warning comes
7.9-9.9 s before the first fear (a carrier mid-trail in 2 of 60 pulls, under
0.11 s left) and 1.6-3.1 s before the second (a carrier in nearly every pull).
Each air phase stalls her health about 20 s (~4%). Bites from 0:15, Berserk
cast at 5:30; 25N kills land at 5:03-5:32, so a few seconds of damage decide
25N. Twilight Bloodbolt (4 at 25) splashes 6 yd, never its own target.

**Compositions on `6e1e78f04`** (10 pulls per design): 25N clean A 10, B 10,
C 9 (iccn27: two shadows deaths at 3:55, then Shroud, Berserk at 1.3%, kill at
5:45): 25N meets the done rule again. 25H 0 of 30 (icch1 and icch22 wiped to
Crimson Hall trash by 1:27). 25N B over four builds: 9, 7, 9, 10 clean.

**Open failures, ranked** (deaths across the 60 pulls on `6e1e78f04`):

1. Shroud of Sorrow 340 (25N 26, 23 in iccn27; 25H 314): healer throughput.
   Class healer code is shared. Decision 20: no fifth healer.
2. Blood Mirror 208 (25N 4, 25H 204): mostly after the mirror's death, at 25H
   also after a main tank's death (icch2, icch20). A mirror alive lost the
   link after 4 of 60 25N landings (from 6), 3 takers dead; `631_121`: a melee
   whose air node lay among shadows dodged (`clear`) 19 yd onto the main
   tank's spot again and again through the air phase and stood nearest it at
   the landing. Candidate for round 6.
3. Twilight Bloodbolt at 25H: Whirl bolt 60 (none after the air nodes let
   go), regular bolt 53, Splash 52 (38 outside the Whirls, 31 of those melee).
   With three melee groups a bolt on a melee splashed 2.1-2.2 others while she
   stood still, 4.4-5.5 while she walked. Decision 35 built in r5.
4. Her melee 25H 100, Delirious Slash 53: tanks and mirrors with healers dry;
   twice a main tank dead about 11 s after the first landing.
5. Swarming Shadows 35 (25N 4, 25H 31): second-fear carriers dead within
   12 s 25N 1, 25H 3 (two of those warded, not feared). Picked r2 and r4;
   r3 and r5 built plan answers. A third failing pick makes it stuck.
6. Singles: Crimson Hall trash (25H icch1, icch22 on `6e1e78f04`); Bite 17,
   Pact 10 at 25H.

**Fixes in place:**

- r1: opening hold (`bql.hold`), mirror walks beside the tank spot, tank
  stance node, druid Innervate on the driest healer. Works.
- r2: the shadows carrier spends its own fear guard on her walk; Mass Dispel
  takes a feared carrier first, never from a priest on side duty. Partial:
  carrier deaths fell only with r3's Tremor Totem and r4's keeper fix.
- r3: air nodes held until 3 s after the Whirl aura is gone
  (`WHIRL_BOLT_TAIL_MS`, `BloodQueenTick.cpp`). Works on `6e1e78f04` too.
- r3, decisions 21 and 27: Fear Ward keeper (`bql.wardkeeper`); Tremor Totem
  per shaman party (`bql.tremor`, `bql.tremorparty`). Tremor works.
- r4: the class `fear ward on main tank` blocked for the fight. Works: keeper
  wards on the main tank 0 of 42 (from 56 of 60 pulls); second-fear carriers
  dead within 12 s 25N 1, 25H 3 (from 2, 15).
- r4: the shadow dodge keeps a target only on the ground, the mirror within
  5 yd of the main tank. Partial: link losses after a landing 6 → 4 of 60 at
  25N; the remaining ones come from other bots near the main tank.
- r5, decision 34: the keeper wards, at any fear, the nearest other carrier
  with no guard whose trail outlasts the fear by 0.5 s; its own Fear Ward is
  a carrier guard like any other. Verdict pending.
- r5, decision 35: five melee groups (0, ±60, ±120 off her back); group
  spacing tested with 0.01 yd slack; ground nodes within 7.49 yd of a live
  group spot given up; a group with no spot joins the nearest. Reader
  `--splash`. Verdict pending.

**Tried and rejected:**

- Ice Block as a carrier guard: it roots the carrier on its own trail.
- Will of the Forsaken as a guard: its fear immunity lasts 100 ms.
- A keeper ward with no trail margin: on `6e1e78f04` the 25-man first fear
  caught carriers with 0.04-0.11 s of trail left, and a walk ran up to 1 s
  past the 2.7 s guess, either spending the second fear's ward.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss, no third; 8, four healers at 25 unless
a fifth is shown necessary, druids Innervate healers, not DPS. Done call: 8 of
10 clean per roster design at 25N and 25H, then the 10N and 10H checks; 25N
met on `98994c87b` and `6e1e78f04`. 20, no fifth healer: rounds 4 and 5 pick
her 25H deaths; if no design reaches 8 of 10 clean at 25H on round 5's build,
her 25H done rule is waived (25N and the 10-man checks still apply). 21, one
priest keeps its Fear Ward for the shadows carrier. 27, each shaman bot drops
Tremor Totem where its party stands, a pulse just after each Incite Terror.
30, a change runs at every difficulty unless its mechanic is heroic-only or a
window shows normal loses by it. 34, at every fear the keeper wards the first
fear target without a ward. 35, melee in five small groups (behind her, ±60,
±120) at every difficulty.

**Open questions:** none.

## Round 5 (build `6e1e78f04`)

Read: `w135-blood-queen-lana-thel-25n-job5.md`,
`w135-blood-queen-lana-thel-25h-job6.md`; all 60 traces by scratch scans
(`--fear` per wave and every keeper ward, mirror links after each landing,
splash hits per regular volley, first-fear walk and warning timing, group stand
angles off her back in 4 pulls), then row by row `631_121` (iccn6 C, the
landing link loss) and `631_141` (icch5 B, `--fear`, `--splash`).

**r4 verdict, per design:**

- Keeper off the main tank: works. Keeper wards on the main tank 0 of 42.
  Second-fear carriers with the keeper's ward 25N A 6/9, B 5/7, C 7/8; 25H A
  3/6, B 8/9, C 6/9; dead within 12 s 25N A 0, B 0, C 1 (from 1, 0, 1), 25H A
  0, B 0, C 3 (from 4/8, 6/8, 5/10; icch12 and icch9 warded, not feared).
  Swarming Shadows deaths 25N 6 → 4, 25H 47 → 31.
- Mirror dodge keep: partial. `mirror` dodges on the ground (25N A 51, C 69);
  a mirror alive lost the link within 15 s of a landing at 25N A 2, B 0, C 2
  of 20 landings each (from 6 of 60), 3 takers dead. `631_121`: Icngaj
  (enhancement shaman) on air node 33 dodged `clear` to (4631, 2773), 19 yd
  off, 10+ times from 3:56 and stood 0.3-1.8 yd from the main tank when she
  landed at 4:11.9; the mirror was 9-12 yd away on its air node; the link went
  to Icngaj at 4:13.969, who died. 25H losses with the mirror alive follow a
  main tank's death (icch2 2:42, icch20 2:40).

**Deaths by mechanic:** 25N Shroud 26, Splash 7, Whirl bolt 4, Blood Mirror 4,
Swarming Shadows 4, her melee 3, Delirious Slash 1; not clean iccn27 C only.
25H Shroud 314, Blood Mirror 204, her melee 100, Whirl bolt 60, regular bolt
53, Delirious Slash 53, Splash 52, Swarming Shadows 31, Bite 17, Pact 10,
Crimson Hall trash (icch1, icch22).

**Built: decisions 34 and 35.** Shroud and Blood Mirror rank above, but Shroud
is healer throughput (decision 20) and the round carries the user's answers.

- Decision 34. `GetBqlKeeperWardTarget` (`BloodQueenFear.cpp`) waited for the
  first fear (`fearsLanded`). Its ground estimate is the predicted walk plus
  2.7 s; the 25-man walks took 2.6-3.7 s. First fears: last warning 7.87-9.9 s
  before, so a carrier is mid-trail at most 0.11 s (iccn7, icch16); with no
  margin iccn28 (walk 3.2 s, trail ending 0.4 s before the fear) would also
  qualify. Hence `KEEPER_TRAIL_MIN_MS` 500, about one pool: none of the 60
  first fears qualifies, every second fear (1.6-3.1 s warning, 4.9-6.4 s of
  trail left) does. `KeepsWard` and `fearsLanded` are gone: the keeper as a
  carrier spends its Fear Ward on itself at any fear.
- Decision 35. `GROUP_MAX` 3 → 5 (`BloodQueenState.h`); `DefaultGroupOffset`
  0, +60, −60, +120, −120 (two groups ±45, as before). Bug found on the way:
  60-degree neighbours on the 7.5 yd ring are exactly `BQL_NODE_SPACING`
  apart, and the float test failed: group 2 stood at 90 degrees in `631_149`,
  `631_158` and half of `631_169`. Now `GROUP_SPACING` 7.49, a static_assert
  below `GROUP_RADIUS`. With her latch at (4622-4626, 2772-2775), the 120 spots
  lie 3.7-8 yd from ground nodes 28 and 29 (held in 40 and 32 of 60 pulls) and
  the back spot 6.9 yd from node 1: `GroundNodeUsable` now gives up a node
  within 7.49 yd of a live group spot. Five spots fill the ±120 ring, so a
  fouled one has nowhere to step: its members join the nearest valid group
  (`GroupSpotFor`) instead of chasing her.
- Reader `--splash` (not in `--summary`): per regular volley, her moving or
  still, each bolt's target, group and players its splash hit; means on melee
  and the rest; bolt and splash deaths outside the Whirls. Tests.
- Same code at 10/25, normal/heroic, with or without a player. Shared code:
  none.

**Risk to 25N:** the ±120 groups stand in her front arc, where the core lets
a world boss parry (13.4% + 0.6, before expertise): 3-4 of 9-10 melee there,
about 2% raid damage by estimate, some 6 s on a 5:14 kill; four 25N kills
landed at 5:24-5:32. Her entries carry `NO_PARRY_HASTEN`: no parry haste.
The −120 group lies 5-7.5 yd from the mirror at the latches seen on
`6e1e78f04` (per-pull medians 5.3-7.3 yd), often within a 6 yd splash.

**Next window should show:** `--splash` bolts on melee with her still
splashing about 1 other (25H 2.09, 25N 2.22 on `6e1e78f04`), 25H Splash deaths
on melee outside the Whirls under 31, few splash hits on the main tank or
mirror (25N 15 of 2401, 25H 51 of 1823 on `6e1e78f04`); `--spread` groups 1-5;
`--pace` 25N kills no later (median 5:14, none past Berserk) and 25N still 8 of
10 clean per design, else decision 30 puts the five groups on heroic only; `--fear` at
25-man no keeper ward at the first fear, its ward on the second fear's carrier,
second-fear carriers dead within 12 s 25N ≤ 1, 25H ≤ 3. This is round 5's
build: no design at 8 of 10 clean at 25H waives her 25H done rule (decision
20); the 10-man checks then decide, the keeper warding the first fear's
carrier there.

Previous verdict: r4 keeper fix works, mirror keep partial (above).

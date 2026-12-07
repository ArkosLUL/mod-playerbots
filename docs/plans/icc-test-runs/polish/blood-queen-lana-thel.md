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
centre (Incite Terror there, then Bloodbolt Whirl at the top about 7 s later:
3 ticks 2 s apart, each bolt landing 1.3 s or more after its tick, the last
third up to 2.5 s after the channel ends; she lands about 11.8 s after the
cast). On 25-man the Swarming Shadows 20 s after landing open about 1.5 s
before the next fear, so every later fear lands on its carrier as the trail
starts. Each air phase stalls her health about 20 s (~4%). Bites from 0:15,
Berserk cast at 5:30; 25N kills land at 5:04-5:31, so a few seconds of damage
decide 25N.

**Compositions on `98994c87b`** (10 pulls per design): 25N clean A 10, B 9
(iccn29 wipe: the mirror lost the link after the first landing, the link
walked through the raid, Berserk at 6.3%), C 9 (iccn27: Crimson Hall trash at
1:18): 25N meets the done rule. 25H 0 of 30. 25N B over four builds: 6, 9, 7,
9 clean.

**Open failures, ranked** (deaths across the 60 pulls on `98994c87b`):

1. Shroud of Sorrow 405 (25N 11, 25H 394): healer throughput. 25H deaths by
   window: before the first fear 18, first air 14, 2:33-3:50 107, second air
   157, after 649. Class healer code is shared. Decision 20: no fifth healer.
2. Blood Mirror 169 (25N 16, 25H 153): mostly after the mirror's death. A
   mirror late back after a landing lost the link in 7 of 98 landings (25N 6,
   25H 1; 5 takers died), each after shadow dodges, 6 of them toward her
   above the centre. Fix in r4; icch19's dodges by its air node stay open.
3. Twilight Bloodbolt at 25H: Whirl bolt 59 (none after the air nodes let go),
   Splash 58 (43 melee), her regular bolt 57. Question 2.
4. Her melee 25H 77 (+13 killing blows on others), Delirious Slash 36: tanks
   and mirrors with healers dry.
5. Swarming Shadows 53 (25N 6, 25H 47): the second Incite Terror's carrier.
   The keeper's Fear Ward went to the main tank first in 56 of 60 pulls, so
   carriers dead within 12 s: 25N A 1, B 0, C 1; 25H A 4 of 8, B 6 of 8, C 5
   of 10. Fix in r4. Picked r2 and r4 (r3's keeper came as a plan answer): a
   third pick that fails makes it stuck.
6. Singles: Crimson Hall trash iccn27 at 1:18 (2 of 60 on `fbd076c73`, 1 on
   `98994c87b`); Pact 11, Bite 10 at 25H.

**Fixes in place:**

- r1: opening hold (`bql.hold`), mirror walks beside the tank spot, tank
  stance node, druid Innervate on the driest healer. Works: opening Blood
  Mirror deaths 58 → 2 → 0, bear form at 0:00, Innervates only on healers.
- r2: the shadows carrier spends its own fear guard on her walk; Mass Dispel
  takes a feared carrier first, never from a priest on side duty. Partial:
  every warrior carrier free; carrier deaths fell only with r3's Tremor Totem.
- r3: air nodes held until 3 s after the Whirl aura is gone
  (`WHIRL_BOLT_TAIL_MS`, `BloodQueenTick.cpp`). Works on `98994c87b`.
- r3, decisions 21 and 27: a Fear Ward keeper priest (`bql.wardkeeper`);
  Tremor Totem per shaman party, pulsing just after Incite Terror
  (`bql.tremor`, `bql.tremorparty`). Tremor works; the keeper failed to the
  class main-tank ward.
- r4: the class `fear ward on main tank` blocked for the fight (`icc bql tank
  ward hold`); the shadow dodge keeps a target only on the ground, the mirror
  within 5 yd of the main tank (`bql.dodge` `mirror`). Reader `--heal`, keeper
  wards in `--fear`. Verdict pending.

**Tried and rejected:**

- Ice Block as a carrier guard: it roots the carrier on its own trail.
- Will of the Forsaken as a guard: its fear immunity lasts 100 ms.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss, no third; 8, four healers at 25 unless
a fifth is shown necessary, druids Innervate healers, not DPS. Done call: 8 of
10 clean per roster design at 25N and 25H, then the 10N and 10H checks; 25N
met on `98994c87b`. 20, no fifth healer: rounds 4 and 5 pick her 25H deaths;
if no design reaches 8 of 10 clean at 25H on round 5's build, her 25H done
rule is waived (25N and the 10-man checks still apply). 21, one priest keeps
its Fear Ward through the first Incite Terror for the second one's shadows
carrier. 27, each shaman bot drops Tremor Totem where its party stands, a
pulse just after each Incite Terror, the party within 30 yd of it through the
fear, its earth totem back after.

**Open questions:**

1. The ward keeper at 10-man (decision 21). On `0f8518b8e` (25-man) the last
   Swarming Shadows warning came 8.1-9.7 s before the first Incite Terror (no
   carrier mid-trail, 0 of 60) and 0.5-3.4 s before the second (59 of 59). At
   10-man her first walk starts 3 s earlier on the same shadows timer and the
   next comes 120 s after, not 100 s, so the first fear should land on a
   carrier with 1-2.5 s of trail left and the second on none (projected from
   the core timers, no 10-man trace yet): the keeper skips its own first-fear
   ward and never spends it. Options: a keeper at 25-man only; or the keeper
   wards the first unguarded carrier at any fear (25-man unchanged).
   Recommended: the second.
2. Melee groups at 25H. Each of up to three melee groups takes a regular
   Twilight Bloodbolt's 6 yd Splash together: about 1M Splash damage per 25H
   pull, 43 of its 58 deaths on melee. Options: keep three groups; or at 25H
   only, five smaller groups at 0, ±60 and ±120 degrees off her back (7.5 yd
   from her and from each other, in her 10 yd reach). Recommended: five
   groups at 25H only, so 25N, done, stays untouched.

## Round 4 (build `98994c87b`)

Read: `w132-blood-queen-lana-thel-25n-job5.md`,
`w132-blood-queen-lana-thel-25h-job6.md`; all 60 traces by scratch scans
(deaths by mechanic and time window, healing against damage per 30 s, `--fear`
per wave, every Fear Ward the keeper cast, the mirror's shadow dodges and the
link after each landing, the main tank's moves under fear), then row by row
`631_128` (iccn4 A, the mirror after the first landing) and `631_152` (icch5
B, `--heal` and `--fear`).

**r3 verdict, per design:**

- Whirl hold: works. Splashes after the release 0 (25N 59 Whirls, 25H 63),
  Whirl deaths after it 0 (from 25N 9, 25H 86); Splash deaths 25N 17 → 2, 25H
  96 → 58.
- Tremor Totem: works. Drop median -2.1 s, first pulse median +0.9 s; feared
  party members freed by the pulse at the first fear 25N A 50/90, B 60/90, C
  59/75, at the second 78/89, 88/88, 79/84.
- Keeper ward: fails. Second-fear carriers dead within 12 s 25N A 1, B 0, C 1
  (from 3, 4, 0); 25H A 4 of 8, B 6 of 8, C 5 of 10. Swarming Shadows deaths
  25N 16 → 6 (Tremor), 25H 50 → 47.

**Deaths by mechanic:** 25N Blood Mirror 16, Shroud 11; not clean iccn29 B
(the mirror lost the link after the first landing, Berserk at 6.3%), iccn27 C
(Crimson Hall trash at 1:18). 25H Shroud 394, Blood Mirror 153, her melee 77,
Whirl bolt 59, Splash 58, Twilight Bloodbolt 57, Swarming Shadows 47,
Delirious Slash 36, Pact 11, Bite 10.

**Picked: Blood Mirror after a landing, and the keeper's ward.** Shroud ranks
first but is healer throughput (decision 20; `--heal` on `631_152`: healers'
effective healing 1.0-1.35M per 30 s to 2:30, 0.69M at 3:00, 0.16M at 3:30
against 1.6-1.9M taken). Blood Mirror is next, and its late-mirror share is a
bot bug; the keeper ward is independent and small.

- Mirror late: `FindBqlDodgeSpot` (`BloodQueenShadows.cpp:180`) kept a melee
  bot's current target within reach + 3 yd in every phase. The mirror's target
  is her, in the air above the centre, so a shadow dodge on its air node or
  walk back went toward the centre. `631_128`: at 2:27.141 an `icc bql dodge`
  moved the mirror to (4603.76, 2766.50), 9 yd from the centre; the forced
  dodge walk (`IccBqlDodgeAction`) held its stand walk 1.8 s; the link went to
  Icneav at 2:30.89, who died. All pulls: 13 landings with a mirror dodge, 7
  lost the link, 6 of them after dodges toward the centre (9-24 yd from it),
  icch19 after 12 dodges by its air node 38 yd out; 85 landings without a
  dodge kept it.
- Keeper ward: `GenericPriestStrategy.cpp:28` wards the main tank at
  `ACTION_HIGH + 0.7` whenever it lacks Fear Ward, and the fight never blocked
  it. The keeper's first ward went to the main tank in 25N 26 of 30, 25H 30 of
  30 pulls (0:02-2:34), again at 3:05-4:14; so at the second fear
  `GetBqlKeeperWardTarget` (`BloodQueenFear.cpp:276`, Fear Ward on cooldown)
  had nothing to cast. `631_152`: Ichfao warded the main tank Ichfaa at 0:02.475
  and 3:14.854.
- Also checked, since the block leaves the main tank unwarded: feared at 19 of
  114 fears, it stayed within 3.3 yd of its spot in 18 and drifted 16.9 yd
  once (icch10), back on the spot by +6.3 s in every case.

**Fix** (BQL files only):

- `icc bql tank ward hold` blocks `fear ward on main tank` for every bot while
  she is live (`BloodQueenDefinition.cpp:82`).
- `FindBqlDodgeSpot`: a keep only on the ground; the mirror keeps within 5 yd
  of the main tank (`MIRROR_KEEP`, `bql.dodge` `mirror`), other melee their
  target within reach + 3; in her walk and the air the nearest clear spot
  (`clear`).
- Reader: `--heal` (per 30 s, damage the players took against effective
  healing from healers and everyone else, absorbs, overhealing; not in
  `--summary`); the `--fear` header lists every Fear Ward each keeper cast.
  Tests.
- Same code at 10/25, normal/heroic, with or without a player. Shared code:
  none.

**Next window should show:** `--fear` keeper wards with no main tank and its
ward on the second fear's carrier before the fear, that carrier
`not feared`; second-fear carriers dead within 12 s under 25N 2, 25H 15;
Swarming Shadows deaths under 25N 6, 25H 47. `--spread` `mirror` dodges on
the mirror tanks and `--mirror` no damage dealer on the link after a landing
(from 7 of 98). 25N still 8 of 10 clean per design.

Previous verdict: r3 Whirl hold and Tremor Totem work, keeper ward fails
(above).

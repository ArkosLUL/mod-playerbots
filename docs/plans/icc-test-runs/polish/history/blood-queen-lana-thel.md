# Polish history: Blood-Queen Lana'thel

Older rounds of [the polish log](../blood-queen-lana-thel.md), oldest first.

## Round 1 (build `e01f91cf8`)

Read: `w126-blood-queen-lana-thel-25n-job5.md`, `w126-…-25h-job6.md`; all 60
traces `631_<instance>_blood-queen-lana-thel_17966*` by scratch scans (deaths
by last hit, 70838 carriers, healer mana, Innervate casts, druid forms), then
`631_161` (iccn29, B wipe), `631_118` (iccn10, A), `631_115` (iccn2, B),
`631_117` (iccn3, C), `631_182` (icch18, C) row by row.

Deaths by mechanic: 25N Shroud 84 (12/30 pulls, median first 3:20), Blood
Mirror 47 (21/30, 0:04), Splash 19, her melee 13, Twilight Bloodbolt 11; not
clean iccn5, 26, 29 (B wipes), iccn20 (B kill, 24 deaths), iccn9 (C wipe).
25H Shroud 286 (30/30, 3:43), Blood Mirror 235 (30/30, 0:04), Twilight
Bloodbolt 125, her melee 80, Splash 70, Delirious Slash 59, Swarming Shadows
54; every pull a wipe.

**Picked: Shroud of Sorrow** (370, the worst) through healer mana, and as an
independent small second **the mirror's opening** (Blood Mirror in 48 of 60
pulls, 58 deaths, plus a bear mirror in caster form).

- Healer mana: healers under 5% in 25N A 15, B 33, C 20 of 40 (B median
  3:36), 25H A 27, B 33, C 31 of 40 (median 2:45-3:21); Shroud deaths follow
  in the same pulls. Innervate casts on healers 25N A 10, B 0, C 13 (25H A
  11, B 0, C 10); B's balance druid only self-casts on "medium mana"
  (`BalanceDruidStrategy.cpp:203`), as do resto druids
  (`RestoDruidStrategy.cpp:82`, 25N 15 self-casts). Decision 8 sends it to
  healers. The rest of the 25H gap is throughput, not a bot bug.
- Opening: `631_161`, 70838 on Icofag (melee) at 0:02.370, dead at 0:04.023
  to a 34,744 mirror of a hit from behind on the main tank; the mirror Icofab
  was 19 yd back after the warrior main tank's Charge at 0:01.435.
  `631_118`: links on Icnkaf (melee) at 0:02.411 and Icnkak (ranged) at
  0:04.907, dead at 0:06 (17.4k); the DK mirror carried it from 0:07.505,
  having trailed 6-14 yd while damage dealers ran to within 1-3 yd of the
  main tank. `631_115`: three melee carriers before the mirror at 0:10.093.
  Cause: nothing kept the raid off the main tank before the first link, and
  the mirror's spot moved to the tank spot only once the main tank was parked
  there (`StandParkedOnTankSpot`, `BloodQueenStands.cpp:82`, used at :369),
  so it trailed him across the room.
- Bear mirror: Dire Bear Form 9634 only at 0:15.569 (`631_161`), 0:15.517
  (`631_117`), 0:16.302 (`631_182`), Rejuvenation cast meanwhile. Braked until
  the first vampire or 20 s (`UpdateBrake`, `BloodQueenTargets.cpp:74`), it
  has no target, runs the non-combat engine, and its class "bear form" node
  never fires.

**Fix** (BQL files only): `bql.hold` holds every bot but the main and mirror
tanks where it stands (`icc bql opening hold` OwnMovement, attacks and
dodge only; `icc bql opening movers` blocks Charge and Blink) until the
mirror, or a human off-tank doing its job, carries 70838 (`mirrorLinked`,
set in the tick) or 5.5 s pass; the
mirror walks beside the tank spot as soon as the main tank holds that stand,
parked or walking (`StandHeadedForTankSpot`); `icc bql tank stance`
(ACTION_RAID + 13) puts a duty tank in Defensive Stance or (Dire) Bear Form,
targetless too; `icc bql innervate` (ACTION_RAID + 3.5, `BloodQueenMana.cpp`)
has each non-tank druid on no side duty Innervate the driest healer under
60% in range and sight, itself included, leaving cat form first, and
`icc bql innervate hold` blocks the class Innervates. Reader: `--mirror`
(carriers, role, mirrored damage, death, hold release; the `--summary`),
`--mana` (healer mana per minute, dry time, Innervates), tests. Same code at
10/25, normal/heroic, with or without a player. Shared code: none.

**Next window should show:** `--mirror` with the mirror tank as the first
carrier and no Blood Mirror death before 0:10 in any design; the hold
released near 2.5 s; Dire Bear Form within about a second of the pull on a
bear mirror; `--mana` an Innervate on a healer per druid every 3 min, B
included, none on a damage dealer, and fewer dry healers in 25N B. Then pick
the 25H healing gap or the post-mirror chain.

Previous verdict: none (round 1).

## Round 2 (build `fbd076c73`)

Read: `w128-blood-queen-lana-thel-25n-job5.md`, `w128-…-25h-job6.md`; all 60
traces by scratch scans (deaths by mechanic and time window through
`pulls.death_mechanic`, healer mana and casts, Innervates, druid forms, her
health per minute, casts on her in the air, carriers at each fear), then with
the reader `631_137` (iccn21 C), `631_140` (iccn15 C), `631_138` (iccn25 A),
`631_128` (iccn8 B), `631_139` (iccn19 A), `631_119` (iccn2 B kill),
`631_147` (icch6 C).

**r1 verdict, per design.** Opening: the mirror tank carried 70838 first in
all 60 pulls (2.3-2.8 s), hold released 2.5-2.8 s; opening Blood Mirror deaths
58 → 2, both B bears; Dire Bear Form at 0:00 in B and C. Innervate: only on
healers in every design, B's balance druid twice a fight. Healers under 5%:
25N A 15 → 9, B 33 → 29, C 20 → 12 of 40; 25H A 27 → 35, B 33 → 37, C 31 →
33 (pulls run longer). Works at 25N; the 25H healing gap stands.

Deaths by mechanic: 25N Shroud 94, Blood Mirror 20, Swarming Shadows 16,
Splash 15; not clean iccn8 B, iccn15 C, iccn16 A, iccn25 A (wipes at Berserk),
iccn19 A (trash at 1:18). 25H Shroud 310, Blood Mirror 193, Splash 83, her
melee 81, Twilight Bloodbolt 78 + Whirl bolt 40, Delirious Slash 46, Swarming
Shadows 44. By window at 25H: 0-2:00 27, first air 52, 2:30-3:45 154, second
air 222, 4:15-5:30 329, after Berserk 156; at 25N second air 31 (shadows 10).

**Picked: Swarming Shadows at the second Incite Terror.** Shroud and Blood
Mirror rank higher, but at 25N they fall after Berserk and at 25H they follow
healer throughput, a plan question (1). The carrier is the worst bot failure
left and feeds the Berserk wipes: losing a damage dealer or healer at 3:52
costs about the 2.5-4% the 25N wipes miss by.

- Timing (`boss_blood_queen_lana_thel.cpp:305` next air 100 s after reaching
  the centre at 25-man, `:321` shadows 20 s after landing): `631_119` centre
  3:49.732, shadows 3:50.778, fear 3:52.367.
- `--fear` carrier line over all pulls: first fear 2 carriers mid-trail, none
  died; second fear 25N 29 of 29 mid-trail, all feared, 10 dead within 12 s;
  25H 28 of 29, 25 feared, 14 dead. `631_137` Icnvav feared 4.0 s, died;
  `631_140` Icnpau 3.3 s, died, Berserk at 3.1%; `631_138` Icnzac (healer)
  1.9 s, died, Berserk at 2.5% with 25 alive.
- Cause: nothing guards the carrier. Priests ward themselves at the first fear
  and the 3 min cooldown still runs at the second (`IsBqlSelfWardDue`,
  `BloodQueenFear.cpp`); Mass Dispel wants 3 feared within 15 yd
  (`UpdateMassDispel`), never the lone carrier; the lane walk
  (ACTION_EMERGENCY + 4) outranks `icc bql anti fear` (ACTION_RAID + 8). A
  feared carrier walks about 7 yd, then stands in its fresh pools (one every
  0.5 s).
- Carrier classes at the second fear (57): priest 13, warlock 10, mage 6,
  hunter 6, DK 5, shaman 5, druid 5, warrior 4, paladin 2, rogue 1.

**Fix** (BQL files only): `icc bql carrier fear guard` (ACTION_EMERGENCY +
4.5, `GetBqlCarrierFearGuard` in `BloodQueenFear.cpp`): a duty carrier in her
walk, before she arrives, whose shadows outlast her spline's time left, casts
the first ready of Berserker Rage, Anti-Magic Shell, Lichborne, Cloak of
Shadows, Fear Ward, Divine Shield unless one is up; a plain cast, so the
shadows hold lets it through. `UpdateMassDispel` ranks a feared carrier first,
without the 3-feared floor; a priest on side duty (a warded carrier, whose
pick would hold the area from free priests while it walks) takes no centre.
Reader: `--fear` carrier line (feared, guard,
death), `--pace` (her health and alive each minute and at Berserk, in
`--summary`), tests. Same code at 10/25, normal/heroic, with or without a
player; 10-man rarely meets the collision (120 s gap). Shared code: none. It
covers warrior, DK, rogue and paladin carriers (12 of 57) and a priest with
its ward ready; the rest need a free priest in reach (question 2).

**Next window should show:** `--fear` at the second Incite Terror warrior,
DK, rogue and paladin carriers `not feared` with a guard cast on her walk, a
feared carrier first in a free priest's `bql.massdispel` with a cast, fewer
carrier deaths within 12 s than 25N 10 and 25H 14; `--pace` fewer 25N
Berserk wipes, A at 8 clean. Shroud and the 25H gap unchanged until
question 1 is answered.

**Questions:**

1. 25H. Four healers run dry at 1:46-2:54 even with every Innervate on a
   healer, then Shroud kills the raid; yet the best 25H pull still reached
   Berserk with her at 3.0%, so a fifth healer (one fewer damage dealer) likely
   trades Shroud deaths for Berserk. Options: a fifth healer (decision 8), the
   zone buff for 25H, or waiving the 25H done rule for her. Recommended: no
   fifth healer now; two more rounds on 25H deaths (the carrier, the mirror
   chain), then waive 25H for her if no pull is clean. The class healers'
   mana use (disc Power Word: Shield spam, one Divine Plea) is shared code
   worth its own task.
2. Fear Ward for the carrier. 45 of 57 second-fear carriers have no guard
   then (13 priests with the ward spent on the first fear, 10 warlocks, 6
   mages, 6 hunters, 5 shamans, 5 druids), and the priests are mostly feared
   themselves. One priest keeping its ward and
   putting it on the second fear's carrier (known 1.5 s ahead, 30 yd) would
   cover every class; it changes the decision "priests ward themselves".
   Recommended: yes, one priest per raid.

Previous verdict: r1 works (above).

## Round 3 (build `0f8518b8e`)

Read: `w130-blood-queen-lana-thel-25n-job5.md`, `w130-…-25h-job6.md`; all 60
traces by scratch scans (deaths by mechanic and time window, `--fear` second
waves, her melee on the main tank by facing after each landing, Whirl bolt and
splash hits against the air node release, the mirror's return after each
landing), then row by row `631_145` (iccn17 B, first Whirl), `631_142`
(iccn20 B, the mirror after the first landing), `631_133` (iccn1 A), `631_154`
(icch4 A), `631_140` (iccn26 B), `631_130` (iccn11 B).

**r2 verdict, per design** (second Incite Terror: carrier mid-trail / not
feared / dead within 12 s): 25N A 8/1/3, B 9/1/4, C 7/0/0; 25H A 7/2/6, B
9/1/8, C 8/2/3. Every warrior carrier cast Berserker Rage 1.2-2.7 s before the
fear and stayed free, but 3 of 7 died in their own pools at 8% health under
Shroud (`631_133` Icnbay). A free priest centred on the feared carrier first in
10 of 22 25N fears: held 0.3-2.2 s, 1 died; without one, held 1.7-4.0 s, 6
died. Shadows deaths 25N 16 → 16, 25H 44 → 50. Works where it reaches, no net
drop; the rest waits on question 2.

Deaths by mechanic: 25N Shroud 49, Splash 17, Swarming Shadows 16, Blood
Mirror 13, her melee 11, Twilight Bloodbolt 10; not clean iccn11 B (mirror dead
4:50, 15 alive at 5:00, wipe 5:22), iccn20 B (Splash 2:24, Blood Mirror on a
ranged 2:31, Berserk at 3.8%), iccn26 B (healer carrier dead 1:16, a healer
dry 1:53, main tank dead 3:05, wipe 3:26). 25H Shroud 358, Blood Mirror 148,
Splash 96, her melee 87, Twilight Bloodbolt 73 (Whirl) + 46, Swarming Shadows
50, Delirious Slash 29. By window at 25H: 0-2:00 11, first air 55, 2:30-3:50
93, second air 209, 4:15-5:30 462, after Berserk 89.

**Picked: the Whirl's last third.** Shroud and Blood Mirror rank higher but
follow healer throughput (question 1); the Whirl's bolt and splash deaths are
next (25N 13, 25H 123) and a bot bug.

- Timing (`boss_blood_queen_lana_thel.cpp:310` Whirl at the top, `:312` down
  7 s later): over 119 Whirls the air nodes let go 6.0-6.4 s after the cast,
  the tick the 71772 aura is gone (`whirlDone`, `BloodQueenTick.cpp:96-99`,
  `AirSpread`, `BloodQueenStands.cpp:56`); the last bolt lands up to 2.47 s
  later (median 1.99 s); she lands 5.4-5.85 s after the release.
- `631_145`: Whirl 2:17.291, air nodes `0` at 2:23.461, last-tick bolts cast
  2:24.096-2:24.615, splashes 2:24.615-2:25.570 on melee walking in (`air0`,
  groups 1-3): Icnrak's bolt splashed 7 within 6.2 yd; Icnran and Icnras died
  to Splash.
- All pools (`--whirl`): splashes before the release 25N 59, 25H 51, after it
  575 and 436 (two thirds on melee); Whirl deaths after it 25N 9 of 13, 25H
  86 of 123.
- Ruled out: her melee from behind after a landing (none in 120 landings, only
  at the opening).

**Fix** (BQL files only): `whirlDone` waits `WHIRL_BOLT_TAIL_MS` (3 s) after
the last duty tick that saw the aura (`whirlLastMs`, `BloodQueenState.h`), so
melee, spares and the mirror keep their air nodes until the last bolts have
landed and let go about 2.5 s before she lands, when none can reach her
anyway. Reader `--whirl`: per Whirl the release and last bolt from the cast,
splashes before and after the release, players hit twice, bolt and splash
deaths before and after; in `--summary`; tests. Same code at 10/25,
normal/heroic, with or without a player. Shared code: none.

**Next window should show:** `--whirl` air nodes let go about +9.2 s, after
the last bolt (+7.6-8.7 s); splashes after the release near the before-count
(25N ~1 per Whirl, from ~10), players hit twice near 0, no Whirl death after
the release; 25H Splash deaths 96 → under 50. `--mirror`: no more damage
dealers on the link after a landing than 9 of 115 (the mirror walks back 3 s
later and had about 6 s spare).

**Answers after the pick** (plan decisions 20, 21 and 27), on top of
`519777c8d`. Evidence on `0f8518b8e` (all 60 traces, scratch scans): shamans
dropped Tremor Totem through `RaidAntiFear` 8.5-11.5 s before Incite Terror,
so its first pulse after the fear came at a random 0-3 s; her walk to the
centre takes 2.55-3.17 s; at each fear 263 of 1500 shaman party members stood
over 30 yd from their shaman; a second fear's carrier got its warning 0.3-3.4 s
before the fear, and the shadow priest stood within 30 yd of it in 43 of 58.

- 21: with two or more priest bots, one keeper (a non-healer first, then the
  lowest guid: the shadow priest in every design) keeps Fear Ward through the
  first Incite Terror; in later windows it wards the nearest carrier with no
  guard up or ready whose trail outlasts the fear, walking within 28 yd and
  sight at forced priority (`icc bql keeper ward`, `bql.wardkeeper`). A lone
  priest keeps its first-fear ward for Mass Dispel.
- 27: from 8 s before her walk each shaman bot not on side duty holds a
  lattice node within 22.5 yd of its party's stands (tanks and side duty left
  out) and drops Tremor Totem once her walk has 2.5 s left, cutting a cast:
  first pulse about +0.5 s. Its spell casts wait from her walk until the drop,
  its earth totems until 4.5 s after she arrives, then Strength of Earth goes
  back. Over the air spread its party takes air nodes within 21 yd of the
  shaman's node (`icc bql tremor totem`, `bql.tremor`, `bql.tremorparty`).
- 20: recorded, no code.
- Reader `--fear`: per shaman its drop and first pulse against the fear and
  its party feared and freed by that pulse; a carrier's Fear Ward from another
  player; the keeper. Tests. Same code at 10/25, normal/heroic, with or
  without a player. Shared code: none (`RaidAntiFear` untouched; the BQL
  multiplier subclass holds a shaman's casts).

**Next window should also show:** `--fear` each shaman's drop 2-3 s before
the fear and its pulse at +0.2 to +1.0 s, freeing most of its feared party;
the keeper's ward on the second fear's carrier before the fear, that carrier
`not feared`; carriers dead within 12 s under 25N 7, 25H 17, and Swarming
Shadows deaths under 25N 16, 25H 50.

Previous verdict: r2 partial (above).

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

## Round 6 (build `71b843665`)

Read: `w138-blood-queen-lana-thel-25n-job3.md`, `-25h-job4.md`,
`-10n-job5.md`, `-10h-job6.md`; all 60 25-man traces by scratch scans (raid
cooldown casts against the Whirls, deaths and players under 25% per Whirl,
direct-heal overheal by the target's health before it, healer casts in the
first 10 s, brake time, a heal-hold replay, 10-man Whirl gaps) and `--splash`,
`--fear` through the reader; row by row `631_111` (icch13), `631_96`
(icch22), `631_92` (icch2).

**r5 verdict, per design:** decision 34 works at the first fear (no keeper
ward there, 0 of 60) and at 25N (second-fear carriers dead within 12 s 1 of
25); at 25H 13 of 25, 8 in the Whirl collapse (Shroud, bolt, splash), 5
feared with no ward, the keeper alive and unspent. Decision 35 partial
(State); 25N kills 5:04-5:25, median 5:14, unchanged.

**Deaths by mechanic:** 25N Shroud 50, her melee 9, Twilight Bloodbolt 7,
Swarming Shadows 5, Blood Mirror 3, Bite 2, Splash 1, Consecration from a
mind-controlled paladin 1. 25H Shroud 362, Blood Mirror 156, Twilight
Bloodbolt 142 (Whirl 89, regular 53), her melee 102, Splash 56, Swarming
Shadows 49, Delirious Slash 32, Bite 18, Pact 16, vampires' spells 9.

**Guides against the code** (WT = Warcraft Tavern 10/25, WH = Wowhead; paths
under `src/Ai/Raid/ICC/BloodQueen/`; core = `boss_blood_queen_lana_thel.cpp`):

| Tactic | Guide | Strategy (file:line) | Verdict |
|---|---|---|---|
| Pact | pre-picked spot near the middle (WT) | spot 1, 6 yd south of the centre (`Jobs/BloodQueenCommon.h:46`, `Jobs/BloodQueenPact.cpp:31`) | matches |
| Spread | 6 yd always; melee in 2-3 small stacks (WT) | 7.5 yd lattice (`Jobs/BloodQueenCommon.h:69`); five groups (`Jobs/BloodQueenStands.cpp:145`) | matches (five by decision 35) |
| Swarming Shadows | to a room edge, away from the Pact spot (WT, WH) | wall lanes (`Jobs/BloodQueenShadows.cpp:60`) | matches |
| Incite Terror | Tremor; priests Fear Ward self, then Mass Dispel; racials (WT, WH) | `Jobs/BloodQueenStands.cpp:367`; `Jobs/BloodQueenFear.cpp:244`, `:340`, keeper `:127`; racials `src/Ai/Base/Strategy/RacialsStrategy.cpp:66,72` | matches |
| Re-spread for the Whirl | back to 6 yd after the fear (WT, WH) | air nodes until 3 s after the Whirl (`Jobs/BloodQueenStands.cpp:436`) | matches |
| Raid cooldowns | save them for the Whirl (WT); Divine Guardian, Aura Mastery + Shadow Resistance Aura, Divine Hymn (WH) | class nodes held only over the Whirl's lead-in (`BloodQueenDefinition.cpp:84`); 25H Divine Hymn 49 casts outside a Whirl, 1 at one | bug, fixed this round |
| Personal cooldowns | over the Whirl (WH) | `Classes/BloodQueenActions.cpp:186` | matches |
| Shadow resistance | Mark of the Wild (WH) | a druid per design; Shadow Resistance Aura (`Jobs/BloodQueenCommon.cpp:124`) | matches |
| Heroism | at 16 vampires, about 4:30 (WH) | 16 (10-man 8) or 4:40 (`Jobs/BloodQueenCommon.cpp:108`) | matches |
| First bite | highest threat but the tanks (WH); tanks top two on threat (WT) | core skips only her victim and the 70821 holder (core:130); tanks and mirror braked until the first vampire (`Jobs/BloodQueenTargets.cpp:84`) | matches |
| Bite order | top single-target DPS first, descending; ranged slightly ahead; stay near your next biter (WH); never a healer (WT) | damage dealers, then tanks and mirror, then healers, nearest first (`Jobs/BloodQueenBites.cpp:25`, `:83`) | differs, question |
| Tanks in the air phase | stay put (WT, WH) | main tank on the tank spot (`Jobs/BloodQueenStands.cpp:540`); the mirror takes an air node (`:553`) | differs, question |
| Mirror at the landing | nearest the main tank (WH) | mirror stand on the main tank (`Jobs/BloodQueenStands.cpp:558`) | matches |
| Delirious Slash | on the off-tank (WT, WH) | core takes the off-tank within 10 yd (core:410); the mirror stands on the main tank | matches |
| Tank defensives | for the end (WH) | under 40% or the last minute (`Jobs/BloodQueenDefensives.cpp:169`) | matches |
| Beacon of Light | two holy paladins beacon each tank (WH) | the class beacon on a tank (`src/Ai/Class/Paladin/Strategy/HealPaladinStrategy.cpp:29`); at most one holy paladin per design | differs, question |
| Healers | 4-6 at 25, 1-3 at 10 (WT, WH) | 4 and 2 | matches |

**Failure picked: Shroud of Sorrow, the 25H collapse after the second
Whirl.** Per 25H pull, means: deaths within 12 s of the first Whirl 0.70,
players under 25% at its worst snapshot 1.8; at the second 4.47 and 4.1. Raid
cooldowns cast at 25H, outside a Whirl/at one: Divine Hymn 49/1 (two priests
at 0:06-0:14 in most pulls), Divine Sacrifice 70/25, Aura Mastery 40/36, Tranquility 0/21;
at the second Whirl nearly none, e.g. `631_92`: Divine Sacrifice and Aura
Mastery at 2:12-2:13, Aura Mastery alone at the first Whirl, nothing at the
second. Root cause: `IsBqlWhirlCoverHeld` (`Jobs/BloodQueenDefensives.cpp`)
blocked the class cover nodes only between the Whirl aura and its first bolt
(`RaidHitLeadIn`), so the generic healer and paladin nodes spent every cover
on any group damage; and the deal (`RaidDefensive.cpp` `Deal`) hands out
every ready cover at the first Whirl, where a 2 min one cannot come back for
the second 103 s later.

**Fix** (BQL files only):

- `IsBqlClassCoverHeld` blocks the class cover nodes while she is live and a
  Whirl before Berserk is ahead (this one until 3 s after it, or a next one
  estimated before Berserk); after the last one they run free.
- `GetBqlWhirlCover`: a dealt cover waits (`bql.coversave` `1`) when its
  cooldown (talents applied) outlasts the time to the next Whirl
  (`nextWhirlMs`, the Whirl's first sight plus the next air timer plus the
  3 s walk, `BloodQueenTick.cpp`) and that Whirl comes before Berserk, unless
  it is a channel or another living bot holds a ready one of its kind (Divine
  Guardian talent, own Shadow Resistance Aura for Aura Mastery): the deal
  hands out one of each kind per Whirl. At 25 the first Whirl gets the Hymn
  and Tranquility, the second Aura Mastery, Divine Sacrifice, Anti-Magic Zone
  and a second priest's Hymn; at 10 every 2 min cover reaches both.
- Reader `--covers` with tests. Same code at 10/25, normal/heroic, with or
  without a player (a human's covers were never dealt). Shared code: none.

**Next window should show:** `--covers` no raid cooldown outside a Whirl
before the last one, at 25 Aura Mastery and Divine Sacrifice at the second
Whirl with `bql.coversave` at the first; at 10 the 2 min covers at both;
25H deaths within 12 s of the second Whirl under 4.5 per pull and of the
first no worse than 0.7; 25H players alive at 4:30 up (`--pace`); 25N still 8
of 10 clean per design. A first Whirl at 25H much worse without the 2 min
covers argues for splitting them instead.

Previous verdict: r5 keeper fix works except at 25H's second fear; five
melee groups partial (above).

## Round 7 (build `b377e9b0b`)

Read: `w140-blood-queen-lana-thel-25n-job3.md`, `-25h-job4.md`,
`-10h-job5.md`; all 90 traces by scratch scans (deaths by mechanic and around
each Whirl, players under 25%, alive per minute, healer mana and casts by
target, overheal by spell, damage taken by source before 4:00, her victim
after each tank death, the main tank's immunity buttons) and `--covers`,
`--defensives`, `--loose` through the reader; row by row `631_113`
(icch13), `631_80` (iccn15), `631_104` (icch27).

**r6 verdict, per design: works.** 25H deaths within 12 s of the second
Whirl per pull A 4.1 to 1.3, B 6.1 to 2.3, C 3.2 to 1.2, of the first 0.7 to
0.4; players under 25% at the second 4.1 to 3.1. Alive at 4:30 A 15.8 to
21.6, B 7.6 to 12.2, C 9.7 to 14.5; at 5:00 A 10.7 to 17.0, B 1.8 to 0.4, C
5.5 to 9.2. `--covers` as designed, e.g. icch1: Divine Hymn, Tranquility and
Divine Sacrifice at the first Whirl, Aura Mastery and Divine Sacrifice at
the second, the saves held. 25N clean 9, 9, 9.

**Deaths by mechanic:**

| Mechanic | 25N | 25H | 10H |
|---|---|---|---|
| Shroud of Sorrow | 50 | 372 | 151 |
| Blood Mirror | 18 | 197 | 32 |
| Her melee | 10 | 106 | 34 |
| Twilight Bloodbolt, regular / Whirl | 3 / 2 | 61 / 32 | 25 / 25 |
| Bloodbolt Splash | 7 | 58 | 9 |
| Swarming Shadows | 10 | 45 | 43 |
| Delirious Slash | 2 | 43 | 11 |
| Vampiric Bite | 1 | 12 | - |
| Pact of the Darkfallen | - | 5+ | 18 |

**The 25H collapse now** comes at 4:00-5:30. Before 4:00 the raid takes
Shroud 68.7% of its damage, Blood Mirror 9.8%, tank melee 7.5%, Bloodbolt
6.3%, Splash 2.9%. The mirror tank dies first (see Open failures 2), with
Beacon of Light on it overhealing 47-62% while the other healers keep off it:
question 4.

**Failure picked: the main tank's Divine Shield.** icch13 (A) row by row:
at 2:34.843 the main tank Ichnaa, a paladin, takes a 25.0k melee hit at
56.9%; at 2:34.970 `bql.defensive` offers Divine Protection, but the generic
critical-health `divine shield` (`GenericPaladinStrategy.cpp:25`,
`ACTION_EMERGENCY`, over the BQL ladder at `ACTION_RAID + 9`) casts first,
Lay on Hands on cooldown; at 2:34.971 Blood Mirror leaves the mirror tank;
from 2:35.686 her victim is the mage Ichnaq, then Ichnak, Ichnar and Ichnao,
the BQL taunt at 2:35.838 holding her about 3 s. `--loose`: four stretches
over 11 s, 3 melee and 3 Blood Mirror deaths. The same at icch27 2:38.9,
iccn15 2:37.8, icch18 2:55 and icch15 2:49; most other bubbles fell at about
10% health at 4:30-5:39. Over the window, under the main tank's Divine
Shield: 25H 22 stretches in 9 pulls, 55.5 s, 19 melee and 11 Blood Mirror
deaths; 25N 3 in iccn15 (C, a wipe), 1 melee death; 10H none. Root cause:
the core suppresses an immune victim's threat, so she turns on the next on
threat until the bubble ends; nothing in the fight held the bubble back.
Precedent: `sartharion main tank bubble hold` (`SartharionDefinition.cpp:116`).

**Fix** (BQL files only): `icc bql main tank bubble hold`
(`BloodQueenDefinition.cpp:84`) blocks the `divine shield` action for the bot
whose `bql.tank` is main (`IsBqlMainTankBubbleHeld`,
`Jobs/BloodQueenTanks.cpp`), a mirror promoted at the main tank's death
included, on the ground and in the air once her Whirl starts (review: a
bubble before the Whirl is about over when she lands 11.8 s after it, and
one 10H main tank bubbled there, at 2:11); Lay on Hands and the
ladder's Divine Protection stay. A shadows carrier's Divine Shield is its own
action (`icc bql carrier fear guard`), cast while she walks passive. Reader
`--loose` with tests. Same code at 10/25, normal/heroic, with or without a
player (a human main tank holds no `bql.tank` role). Shared code: none.

**Next window should show:** `--loose` no stretch under the main tank's
Divine Shield; 25H deaths to her melee and Blood Mirror down (30 inside such
stretches here); `--defensives` Divine Protection or Lay on Hands where the
bubble went; a paladin main tank may now die there instead, the mirror tank
then holding her, so judge by the raid's deaths in the 15 s after; 25N still
8 of 10 clean per design.

Previous verdict: r6 works (above).

## Round 8 (build `b377e9b0b`)

Read: `w140-blood-queen-lana-thel-25n-job3.md`, `-25h-job4.md`,
`-10h-job5.md`, round 7's window (r7 merged after it); all 90 traces by a
scratch scan for the baselines of decisions 44-46 (per bite the handed damage
dealer's rank by the snapshot's damage done; per cast-time direct heal from a
healer whether another player's cast was on the same target at its start,
its overhealing and the target's health band; each Misdirection and Tricks
target; `bql.brake` time after 0:20; her health at 5:00); row by row
`631_113` (icch13) through the new `--collisions` and `--redirects`.

**r7 verdict: untested** (merged after this window).

**Deaths per pull** (30 pulls each, 25N / 25H / 10H): Shroud 1.7 / 12.4 /
5.0, Blood Mirror 0.6 / 6.6 / 1.1, her melee 0.3 / 3.5 / 1.1, Twilight
Bloodbolt regular and Whirl 0.2 / 3.1 / 1.7, Splash 0.2 / 1.9 / 0.3, Swarming
Shadows 0.3 / 1.5 / 1.4, Delirious Slash 0.1 / 1.4 / 0.4.

**No failure picked** (the brief): the change set is decisions 44, 45, 46.
Same code at 10/25, normal/heroic, with or without a player.

**44, bite order.** `AssignBites` (`Jobs/BloodQueenBites.cpp`) handed the
nearest damage dealer: its median rank by damage done 25N A 9, B 10, C 10 of
14.0-15.4, 25H A 8, B 9, C 7 of 11.4-14.3; top 3 in 8-16 of 175-203 bites at
25N, 15-21 of 134-168 at 25H; 10H 3-4 of 3.2-3.8. Her health at 5:00, median:
25H A 23.1%, B 29.4%, C 30.0%; 25N 10.2, 6.4, 6.3%. Fix:
`IccBqlDamageScript` (`Jobs/BloodQueenDamage.cpp`, `UNITHOOK_ON_DAMAGE`,
after absorbs, pets and charms on their owner) adds each player's damage on
her to `BqlState::damage` through `AddBqlDamage`, reset with the state;
`RankBite` puts those the biter reaches first (3 yd at run speed with 1.5 s
of Frenzy to spare), then the old tier, then damage done (damage dealers
only), then distance. Reader `--bites` ranks each handed damage dealer.

**45, heal collisions.** `PartyMemberToHeal.cpp:85` skips a member under
another heal only outside raids, and the value is recomputed on every read
with no per-raid context, so the fix is a BQL node. Cast-time heals from
healers started on a target another player's was still on, per pull: 25H A
106, B 53, C 75 (31, 24, 28% of them), 25N 93, 63, 65, 10H 1.3-4.3;
overhealing on them at 25H 56, 58, 38% against 44, 43, 29% for the rest. 25H
by spell: Chain Heal 394, 242, 273, Holy Light 346, 209, -, Nourish 186, -,
223; by target: tanks 256, 118, 264, others under 65% 635, 316, 458, others
at or over 65% 172, 98, 25. icch13: 355 such heals, 120 colliding, 61%
against 47% overhealing. Fix: `icc bql heal spread` at `ACTION_MEDIUM_HEAL +
7.45` (over disc's penance on party, +7.4; under group heals, +8): when a
bot healer's shared pick is no tank, holds no `bql.tank` role, is at or over
25% and another player is casting a heal on it, it heals the member under 65%
in heal reach and sight with the least health plus 1% per 10 yd, by the same
test skipping others under such a cast (`bql.healskip`, `SPREAD_HEALS`);
not on side duty, mind controlled, or a shaman owing Tremor Totem. Reader
`--collisions`.

**46, redirects.** The generic `tricks of the trade` node goes to its
`tricks of the trade target`, a melee: per 25H pull Tricks on a melee A 10.7,
B 7.4, C 8.2 (25N 8.8-10.5, 10H 0.8-2.1), on the main tank 8.2-8.9,
Misdirection on the main tank 9.4-12.2; non-hunter ranged braked after 0:20,
summed per 25H pull, A 79, B 42, C 85 s. Fix: `icc bql redirect`
(`IccBqlRedirectAction` on `RaidRedirectThreatAction`, `ACTION_RAID + 2`) on
the BQL roster's main tank, human or bot, a rogue within 20 yd; the generic
redirect nodes blocked (`icc bql generic redirects`), the brake multiplier
exempts it, as at Festergut. Reader `--redirects`.

**Shared code:** `src/Ai/Raid/ICC/Shared/ICCScripts.cpp` registers the damage
hook (one declaration, one call); the hook sees every damage event server-wide
and returns at once unless the victim is her.

**Review fixes:** `AssignBites` hands a held bite again once the biter can no
longer reach it in the Frenzy left (a fear or a dodge on a long walk); the
spread casts Circle of Healing, Wild Growth and Prayer of Mending ahead of its
direct heals (the node outranks them in the holy priest's and druid's health
bands) and tries the next spell when a cast fails (a dry healer's Holy Light).

**Next window should show:** r7's `--loose` items (State); `--bites` handed
damage dealers mostly top 3 by damage at 25 (from a median 7-10th), no more
`frenzy` endings; `--pace` her health at 5:00 lower than 23-30% at 25H;
`--collisions` colliding heals per 25H pull well under 53-106 with
`bql.healskip` handoffs, 25H Shroud deaths under 12.4 per pull, `--mana`
healers dry later; `--redirects` every cast on the main tank near the 30 s
cap, none on a melee; non-hunter ranged braked under 42-85 s per 25H pull;
25N still 8 of 10 clean per design.

Previous verdict: r7 untested.

## Round 9 (build `6e62e1cd2`)

Read: `w142-blood-queen-lana-thel-25n-job3.md`, `-25h-job4.md`,
`-10h-job5.md` (r7's build; r8 merged after it); all 90 traces through
`--loose` and the new `--mirrorheal`, a scratch scan of the main and mirror
tanks' death times and `--pace` at 4:00 and 5:00; `631_100` (icch20) and
`631_88` (icch26) from 0 to 8 s row by row.

**r7 verdict: works.** `--loose`: no stretch she struck a non-tank fell under
the main tank's Divine Shield, Hand of Protection or Ice Block, in A, B or C,
at any difficulty (25H 22 stretches in 9 pulls with 19 melee and 11 Blood
Mirror deaths on `b377e9b0b`). With the main tank alive only her first swing
at 0:01 on a healer (25H 8 pulls, 10H 13, about 0.5 s, no death) and two
0.1-0.2 s stretches; the rest after the main tank died. 25H her melee 3.3
per pull (3.5).

**Deaths per pull** (30 pulls each, 25N / 25H / 10H): Shroud 1.6 / 13.0 /
4.3, Blood Mirror 0.7 / 5.2 / 1.9, her melee 0.3 / 3.3 / 1.4, Twilight
Bloodbolt regular 0.2 / 2.3 / 1.1 and Whirl 0.2 / 1.9 / 0.6, Splash 0.4 / 2.0
/ 0.3, Swarming Shadows 0.4 / 1.2 / 1.1, Delirious Slash - / 1.2 / 0.6.

**Picked:** the change set is decision 55 (Blood Mirror, ranked second).
Shroud, ranked first, is r8's heal spread, untested and in the same code: no
second fix.

**Evidence** (`--mirrorheal`). 25H: the mirror died in 30 of 30 pulls,
before the main tank in 25 (10H 21). Healers' casts on a player in its last
10 s on it: A 54 of 430, B 44 of 416, C 74 of 597. The holy paladin (A, B) put
24-33% of its effective healing on the mirror, mostly as beacon copies:
Beacon of Light sat on the mirror a median 96% (A) and 82% (B) of its life,
`PaladinTankToBeaconValue` keeping it on the lower tank; a heal on the
beacon target itself is not copied. C's four healers 10-20% each. 10H mirror
medians A 3:56, B 3:18, C 3:35; last 10 s 14 of 45, 26 of 85, 31 of 126;
beacon on it 89-91% (A, B). Openings: icch20 (B) the bear mirror died at
0:07.1 to two mirrored hits (28.5k at 4.7 s, from 91% to about 50%; 33.2k at
7.1 s) with no heal on it; icch26 (B) both tanks died at 0:07, the warrior to
a 35.4k hit. Between 2.2 and 5.5 s the healers walked from 13 yd to 21-37 yd
of the main tank (`icc bql stand` at `ACTION_RAID + 3`, a mover, over every
heal), casting instants only (Seal of Wisdom, Sacred Shield on the mirror,
Prayer of Mending on others).

**Fix** (`Jobs/BloodQueenHeals.cpp`, decision 55, same code at 10/25,
normal/heroic, with or without a player; a human healer is never assigned, a
human main tank still gets the beacon):

- `AssignMirrorHealer` (tick): one bot healer, latched, the first of holy
  paladin, holy priest (`AiFactory::GetPlayerSpecTab`), restoration shaman,
  restoration druid, lowest guid on a tie, as at Saurfang's marks; no
  discipline priest. 25-man A and B the holy paladin, C the holy priest;
  10-man (the first two healers by roster order) A and B the holy paladin, C
  the restoration shaman. Probe `bql.mirrorhealer`.
- `icc bql mirror heal urgent` at `ACTION_RAID + 3.2` (over the stand walk):
  the mirror (`bql.tank` 2) under `MediumHealth` (65%) on the ground, in heal
  reach and sight; `CastRaidThroughputHeal`, stopping a walk for a cast-time
  heal once no instant lands.
- `icc bql mirror heal` at `ACTION_RAID + 2.5` (under the stand walk, over the
  class heals and r8's spread): the same under `AlmostFullHealth` (92% here);
  first, a paladin's Beacon of Light on the main tank, recast under 5 s left,
  any phase. Neither on side duty, mind controlled, under `LowMana` (15%, so
  the class mana buttons run) or a shaman owing Tremor Totem.
- `icc bql mirror beacon hold`: the class `beacon of light on tank` and `on
  main tank` blocked for the mirror healer.
- Reader `--mirrorheal` with tests.

**Shared code:** none (`CastRaidThroughputHeal` called, unchanged).

**Next window should show** (r8 rides the same window; judge 55 by these):
`--mirrorheal` the marked healer's casts in the mirror's last 10 s mostly on
it (all healers 11-13% now), a paladin's beacon mostly on the main tank (82-96%
on the mirror now); the 25H mirror dying later (medians above) and first in
fewer than 25 of 30, no mirror death in the first 10 s, Blood Mirror deaths
under 5.2 (25H) and 1.9 (10H) per pull; the main tank no sooner (25H medians
A 5:30, B 3:44, C 4:28); 25H Shroud deaths no higher with one healer on the
mirror; 25N still 8 of 10 clean per design.

Previous verdict: r7 works (above).

## Round guide (base `af3983128`, traces on `6e62e1cd2`)

Read: `_guides/text/blood-queen-lana-thel.video.md` with its sheet maps, the
"On our server" evidence in `video-guides-review.md`; the newest traces
through the new `--guide`: 25N `631_210` and `631_203`, 25H `631_173` (wipe
at 4:42) and `631_170`, 10H `631_209`; `--coverage` over them for dead nodes.

**Tactics changed** (`--guide` baseline per line; same code at 10/25,
normal/heroic, with or without a player):

- Bite timing (missing): a frenzied bot with no shadows or Pact holds its
  bite while it can still bite in its Frenzy with 1 s spare (`HoldFor`,
  `Jobs/BloodQueenBites.cpp`): in an air spread until it ends (`1`), on the
  ground when biting now would put the pair's next Frenzy in the next spread
  and biting later would not (`2`); probe `bql.bitehold`, `IsBiteDue`
  everywhere a frenzied bot acted. Baseline: 2 of 15, 2 of 19, 2 of 8, 2 of
  23 bot bites landed in an air spread (10H 0 of 3); hold n/a (no probe).
- Bite targets: no pick on a player immune to physical (Vampiric Bite is
  physical, a miss leaves the biter frenzied), for a paladin's Divine Shield
  below. Baseline 0 of 15, 24, 13, 23 picks (10H 0 of 4), a pick counting
  if handed or kept over 0.5 s on a player under an immunity.
- Lust: at the vampire peak only once no Whirl before Berserk is ahead
  (`IsWhirlAhead`), else 280 s. Baseline PASS: Heroism 4:27.8 (Whirls let go
  2:26.8, 4:09.2), 4:40.1, 4:31.6; 25H `631_173` none.
- Whirl personals (different): every bot that is no tank presses a personal
  button from 1 s before the first bolt, a non-vampire paladin Divine Shield
  first (`GetBqlWhirlPersonal`), not only under the 25% floor. Baseline at the
  first Whirl 1 of 8, 2 of 9, 5 of 8, 6 of 9 eligible with one up
  (`631_210` Divine Shield 0 of 2 paladins); 10H 0 of 3.
- Saved buttons (different): Barkskin, Anti-Magic Shell, Icebound Fortitude,
  Cloak of Shadows and Divine Protection held above 25% when the next Whirl
  is closer than their cooldown (`IsBqlPersonalHeld<>`, five `e.Block` rows).
  Baseline 7, 5, 7, 8 spent too close (10H 0).
- Walk back (different): stand walks take `NextLeg` like bite and Pact walks
  (`bql.detour`). Baseline shadow ticks per trail after it ended 1/9, 10/9,
  6/7, 1/10 (10H 7/7).

As the guide already: two tanks stacked for Blood Mirror, bites by damage
done (44), shadows to the walls, Pact meeting, bolt spread, Whirl spots held
to the last wave, Fear Ward then Mass Dispel, the main tank dragging her
back, raid covers at the Whirls with Divine Sacrifice rotated (r6),
Innervates, threat brake. Not applicable: the bite macro (bots bite by id).

**Answers replaced:** none; 35 and 44 stay, 46 amended by decision 89.

**Dead code removed:** none reachable-dead in the folder: every node
`--coverage` saw idle handles a real mechanic. Gone: two unused `ICCSeams.h`
includes; local `AirSpread`, `WhirlAhead`, `BERSERK_MS` and
`WHIRL_BOLT_TAIL_MS` folded into `IsAirSpread`, `IsWhirlAhead`,
`BQL_BERSERK_MS` and `BQL_WHIRL_TAIL_MS`. The unused BQL leftovers in shared
`ICCScripts.h` and `ICCData.h` stay (shared files).

**Shared code:** none. **New coordinates:** none.

**Next window's `--guide` should show** every line PASS on 25N and 25H: no
bot bite in an air spread, `bql.bitehold` holds with no held Frenzy ending in
a mind control, no pick on an immune player, lust after the last Whirl, 75%
of eligible bots with a personal up at the first Whirl (paladins' Divine
Shield), no saved button spent too close to a Whirl, at most one shadow tick
per trail on the walk back. At 10, B and C lack a non-tank druid and C a
non-tank paladin, so their buttons stay unpressed.

Previous verdict: r9 untested (r8, r9 and this round share the next window).

## Round 10 (build `f1cd37a61`)

Read: window reports `w144-blood-queen-lana-thel-25n-job13.md` and
`-25h-job14.md`; all 60 traces through `--guide`, `--pace`, `--bites`,
`--redirects`, `--mirror`, `--covers`, `--fear`; the 54861 casts, keeper
distances at the warning, and first-bite damage ranks read off the traces.

**Deaths by mechanic** (30 pulls each). 25N: Shroud 54 (3 pulls: the iccn1
kill after Berserk, two wipes), Blood Mirror 6 (5 pulls), Delirious Slash 2,
Swarming Shadows 2, Twilight Bloodbolt 2. 25H: Shroud 795 (every pull, median
5:31, Berserk), Blood Mirror 33 (25 pulls, median 5:31), her melee 23,
Bloodbolt Splash 20 (12 pulls, median 2:34), Swarming Shadows 19 (13 pulls,
mostly 3:54-3:58), Twilight Bloodbolt 8; icch21 wiped to Crimson Hall trash.

**Picked:** the user fixed the change set: decisions 81, 89 and Blood-Queen's
part of 114, no other failure.

**Root causes:**

- 81: `--guide` `pact cover` saw 0-2 of 10 Pacts per pull get Aura Mastery or
  Divine Sacrifice, the class nodes' after the last Whirl (4:17-4:38), which
  `IsBqlClassCoverHeld` frees once no Whirl is ahead.
- 89: both hunters cast Misdirection on the main tank at 0:00.1-0:00.3
  (`--redirects`), so nothing steered her 15 s bite (top threat,
  `VampiricBiteTargetSelector`): she bit the #1-#8 by damage done, mostly
  #2-#3. Only the mirror is braked by 15 s, so damage dealers sit well under
  90% of the tank's threat.
- 114: every 54861 cast was a Pact walk past 12 yd (`IccBqlPactAction`),
  16-22 a pull. Walks that decided a death at 25H: `631_417` a vampire chased
  a walker 34 yd for 10 s, mind controlled at 4:43, dead to Death and Decay at
  5:16; `631_457` frenzied in the first spread, handed twice; 8 of 50
  second-fear carriers unwarded, the keeper 30-47 yd off at the warning with
  1.7-2.6 s to the fear in 6 (`631_405`, `369`, `395`, `360`, `333`, `365`;
  `369` a shadows death); mirrors 33-42 yd off at a landing in `631_344`,
  `384`, `362` (one re-link) and `356` (three, a death).

**Fix** (Blood-Queen files only; same code at 10/25, normal/heroic, with or
without a player):

- Pact cover: `AssignPactCover` (`Jobs/BloodQueenDefensives.cpp`) deals per
  Pact one paladin bot's Aura Mastery, else Divine Sacrifice, lowest guid,
  only where `KeepsWhirlCover` (holders' cooldowns matched greedily against
  the Whirls before Berserk, `BQL_NEXT_AIR_MS_*` plus `BQL_CENTER_WALK_MS`
  apart, now in `BloodQueenCommon.h`) keeps the kind's Whirl count; none while
  a cover runs or off the ground. Node `icc bql pact cover` (RAID+10.5) casts
  it; class Aura Mastery and Divine Sacrifice blocked all fight.
  `AnotherReady` counts a holder back by the next Whirl, so a Pact cover
  makes no Whirl holder save. At 25 that should cover the first Pact (Aura
  Mastery, saved for the second Whirl anyway), the second (Divine Sacrifice)
  and one after the last Whirl; Whirls as before (first Divine Sacrifice,
  second both).
- First vampire: `PlanFirstVampire` (`Jobs/BloodQueenTanks.cpp`) names the
  lowest-guid hunter bot and from 8 s latches the top damage dealer
  (`bql.firstvampire`); `GetBqlRedirectTank` gives that hunter the planned
  player until a vampire exists, nothing before 8 s, then the main tank.
- Nitro: `RushAfter` (`Classes/BloodQueenActions.cpp`) on the Pact walk past
  20 yd (the lane took it off; the user put it back: a fast stack ends the
  Pact's damage), the bite walk (`IsBqlBiteRush`: the Frenzy no longer outlasts the run by
  2.5 s), the keeper walk (`IsBqlKeeperRush`: run to 28 yd plus 1 s misses the
  fear), the stand walk (`IsBqlMirrorRush`: the linked mirror over 15 yd off
  its stand and the main tank; review: off the stand alone, every mirror would
  spend them at 2.5 s, 40 yd from the tank spot at its main tank's side, and
  outrun him there).
- Reader: `--guide` `pact cover`, `first vampire`, `nitro`, with tests; lust
  and saved buttons skip Whirls cast after Berserk. The guide round's 25H lust
  and saved-button FAILs were that Whirl (5:40): now lust 28 of 29, saved
  A 10, B 9, C 8.

Baseline of the new lines: `pact cover` FAIL 59 of 60, `first vampire` FAIL
60 of 60 (no Misdirection on a damage dealer), `nitro` FAIL 60 of 60.

**Next window should show:** `pact cover` PASS, about three Pacts covered at
25 with the second Whirl still getting Aura Mastery and Divine Sacrifice;
`first vampire` PASS, her bite on the `bql.firstvampire` player; `nitro` PASS,
Pact uses plus a handful of bite, keeper and mirror uses; fewer unwarded second-fear carriers
and 25H shadows deaths at 3:54-3:58; no Blood Mirror re-link at a landing;
her health at Berserk under 5.5-9.6%, more 25H kills; 25N still 8 of 10 clean
per design.

**Previous verdict** (per composition, on `f1cd37a61`): r8 bites and
redirects work in every design, heal spread partial; r9 mirror healer works
(25H mirror medians A 5:32, B 5:30, C 5:34); guide round works but the Whirl
personals (25H C 1 of 10).

## Round 11 (build `f094c7a60`)

Read: window reports `w145-blood-queen-lana-thel-25n-job17.md` and
`-25h-job18.md`; all 60 traces through `--guide` (before and after the reader
fix), `--pace`, `--bites`, `--redirects`; casts of the personal buttons and
Avenging Wrath against each Whirl's ticks, Misdirection casts with their
acting node, snapshot health around saved-button casts, bite-hold spans and
biter positions in the three mind-controlled pulls, shadow ticks after each
carrier's trail.

**Deaths by mechanic** (30 pulls each). 25N: Shroud 215 (9 pulls, median
5:32, Berserk), her melee 14 (8), Blood Mirror 11 (9), Swarming Shadows 3,
Twilight Bloodbolt 2, Vampiric Bite 2; all but the bolts at 5:30 or later.
25H: Shroud 781 (29 pulls, median 5:31), Blood Mirror 33 (21), Bloodbolt
Splash 25 (11, median 2:34), her melee 16 (14), Twilight Bloodbolt 13,
Swarming Shadows 10 (median 4:39), Delirious Slash 8. No trash pull.

**Picked** (every `--guide` line missed in a pull, ranked by pulls missed):
first vampire 60, whirl personals 32, saved buttons 14 and bite timing 7
(reader), walk back 5 (left open), bite hold 3.

**Root causes:**

- First vampire: the shared ICC opener (`icc opener redirect`,
  `GetBqlOpenerBosses` names her) casts the planned hunter's Misdirection on
  the main tank at 0:00.17-0:00.3 (e.g. `631_365`), so with the 30 s
  cooldown nothing is left at 8 s. `IsBqlRedirecter` blocked only the generic
  nodes.
- Whirl personals, press window: `GetBqlWhirlPersonal` gates on
  `toFirst <= 1000`, but `GetBqlWhirlHit` sets the hit at the aura's
  periodic timer plus 850 ms, so the gate opens only in the 150 ms before
  each tick; presses cluster at 1850-2100 ms of each 2 s tick, and a bot whose
  update misses that slice presses nothing. Holy paladins' Divine Shield
  failed on the GCD after Divine Sacrifice and had no second slice.
- Whirl personals, retribution paladins: 73 of 77 misses had cast Avenging
  Wrath in the 31 s before the Whirl (it comes back about 2:06); its 61988
  marker forbids Divine Shield and Divine Protection 30 s.
- Saved buttons (reader): 12 of 14 were feral Barkskin at 3:07-3:12, a 48 s
  cooldown back before the 3:59 Whirl; the rest were last-resort presses the
  hits took under 25% (29% to about 9%, 44% to 21.9%, 25% to 11.5%) read off
  the snapshot before the cast.
- Bite timing (reader): all 11 air-spread bites landed after Berserk (5:30+).
- Bite hold, 25H A: `631_362` the target, a cat druid, Feral Charged onto her
  while she levitated (z 412), out of reach; `631_385` the ground hold flipped
  2, 0, 2 mid-walk at 1:15 and the Frenzy ran out; `631_383` a hunter biter
  mid Steady Shot at release while its target walked back to its stand.
- Walk back: in 4 of the 5 pulls a carrier's trail ended at 2:09 under the
  first Incite Terror, the feared bot standing in it (`bql.dodge` `blocked`,
  3-10 ticks); 3-11 more at trails ending 2:57-2:59 and 4:40, not traced.

**Fix** (Blood-Queen files only; same code at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `icc bql first vampire redirect hold` blocks `icc opener redirect` for the
  first-vampire hunter until a vampire is seen (`IsBqlFirstVampireHunter`).
- `GetBqlWhirlPersonal` presses once the Whirl aura has ticked
  (`WhirlTicked`), the 1 s lead kept for the first bolt.
- `icc bql wrath hold` blocks `avenging wrath` for a paladin on Whirl
  personal duty while the next Whirl before Berserk is under the 61987
  marker's 30 s and Divine Shield or Divine Protection would be ready by it
  (`IsBqlWrathHeld`, `BubbleReadyBy`: Forbearance gone and cooldown back).
- `icc bql off ground leaps` blocks `Family::Charge` while she is off the
  ground (`IsBqlQueenOffGround`).
- `UpdateBiteHold` latches the ground (chain) hold off once a biter with a
  target may bite, until its Frenzy ends (`BqlState::biteChainOff`).
- Reader: saved buttons take a player's shortest own cast gap as its
  cooldown and its lower health of the snapshots either side of the cast
  (review: 1 s after also took hits after the press; same 60 of 60); bite
  timing counts spreads before Berserk only. Tests added; now 60 of 60 each.

**Next window should show:** `first vampire` PASS in every design at 25, the
hunter's Misdirection at about 8 s on the `bql.firstvampire` player and her
15 s bite on it; `whirl personals` PASS (75% at the first Whirl) in every
design, presses spread over the channel, paladins' Divine Shield up and
Avenging Wrath cast after the first Whirl; `bite hold` no mind control, no
Feral Charge while she is aloft, no 2-0-2 flip; saved buttons, bite timing,
pact cover, nitro, lust PASS 60; her health at Berserk lower than on
`f094c7a60`, more 25H kills; 25N back to 8 of 10 clean only once the merge's
slowdown is answered.

**Previous verdict** (r10, per composition, on `f094c7a60`): Pact cover
works in A, B and C at 25N and 25H (PASS 60; covered 25N A 3, B 2-3, C 3-4,
25H A 2-4, B 2, C 3-4); Nitro Boosts work in every design (PASS 60, medians
14-17 a pull); the first-vampire Misdirection failed in every design (0 of 60,
spent by the ICC opener at the pull), fixed above.

## Round 12 (build `f6aff54e5`)

Read: window reports `w147-blood-queen-lana-thel-25n-job17.md` and
`-25h-job18.md`; the 51 valid traces (9 25N `mapgone` pulls left out)
through `--guide`, `--redirects`, `--bites`, `--fear`; per pull the
first-vampire hunter's casts, the damage done and redirect windows at
8-15 s; move refusals (`"r":"wait"`, `"hpr":"forced"`) after each trail end;
`dmg`/`heal` health around saved-button casts; the icch8 shaman's acts and
vetoes; the iccn26 biter's chase.

**Deaths by mechanic.** 25N (21 pulls): Shroud 221 (at Berserk), Blood
Mirror 12, her melee 6, Swarming Shadows 5, Delirious Slash 2, Twilight
Bloodbolt 1, Waterbolt 1 (iccn26, 3:17). 25H (30): Shroud 807 (every pull,
median 5:32), Blood Mirror 36, her melee 24, Swarming Shadows 17 (12 pulls,
median 3:55), Bloodbolt Splash 17 (9, median 2:34), Twilight Bloodbolt 12,
Vampiric Bite 2, Pact 1, Delirious Slash 1. No trash pull.

**Picked** (every `--guide` line missed, ranked by pulls): first vampire 9,
walk back 4, saved buttons 2 (one the reader's), lust 1, bite hold 1.

**Root causes:**

- First vampire, icch15 C: the lowest-guid hunter's Misdirection was cast
  about 6 s before the pull (its `icc bql redirect` casts at 0:23.9, 0:55.7,
  1:27.4 keep the 30 s cooldown), so it had none at 8-15 s; the other hunter
  spent its own on the main tank at 0:00.2. `FirstVampireHunter` went by
  guid only. Bug.
- First vampire, the other 8 (iccn1, 15, 25; icch1, 6, 13, 18, 25): the
  Misdirection landed on the planned player, but the bite went to her top
  threat: a rogue 3 times (each #1 by damage), a warrior 3, a retribution
  paladin (#6), a cat. In 7 of 8 the planned player's own opener redirect had
  handed its first 4-6 s to the main tank (a second hunter's Misdirection
  1.9-6.2 s, a rogue's Tricks 3.6-10.1 s); pets count in damage done; in 5
  of 8 the bitten player passed the planned on damage after 8 s. No damage
  dealer was braked before 15 s. Plan change: question 1.
- Walk back (icch11 B, icch27 C, icch9 C, iccn28 A): at a trail's end the
  last forced lane walk keeps its booking for its time, so the dodge
  (forced) and stand walk (combat) are refused (icch11 Ichlar: trail end
  2:08.562, dodge refused `hms` 1742 at 2:08.715; icch27 `hms` 4457, icch9
  1164, iccn28 3196 and 4020) and the bot walks on into older shadows; the
  first fear at 2:09.7-2:10.3 then holds the ended carrier there 8-11
  ticks. iccn28's trails ended at 2:58.4 and 4:40.2, no fear. Bug.
- Saved buttons, icch7 A: a cat druid frenzied at 3:26.393 cast Barkskin at
  3:26.490; `IsBqlPersonalSaved` used `OnWhirlPersonalDuty`, which leaves out
  a bot due to bite. Bug. icch1 A: a frost DK's Icebound Fortitude at
  1:52.153 was a last resort (heal rows at 1:52.129 show 23.3% after a bolt
  and its splash), between snapshots. Reader.
- Lust, icch8 B: the elemental shaman died at 2:25.467 and Reincarnated at
  2:25.708, out of combat; `RaidBurstWindowMultiplier` passes an
  out-of-combat bot, so Heroism went at 2:32.835 before the second Whirl;
  its Bloodlust try 9 ms later, in combat after the cast, was vetoed. Bug in
  shared code, held at her fight.
- Bite hold, iccn26 B: a hunter frenzied at 2:23.195, held to the air
  spread's end (2:26.125), then chased a target walking back to its stand
  (moved 7.5 yd at 2:29.4 by a slot reshuffle), was handed on at 2:31.854 to
  another player walking to its stand, and its Frenzy ended at 2:33.198 3.7
  yd short. Plan change: question 2.

**Fix** (Blood-Queen files only; same code at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `FirstVampireHunter` latches from the pull the duty hunter whose
  Misdirection is back soonest after 8 s (`MisdirectionLateMs`), lowest guid
  on a tie.
- `UpdateLane` (now on the bot AI) clears `last movement` once the bot's
  trail is over or it frenzies, when it books a forced walk to a lane point
  (`BookedOnLanePoint`), so the next dodge or stand walk goes out.
- `OnWhirlSaveDuty`: the save and Wrath holds count frenzied bots; Whirl
  personals still skip them.
- `icc bql lust hold` blocks `heroism` and `bloodlust` while
  `IccBloodQueenBurstWindow` holds lust (`IsBqlLustHeld`).
- Reader: saved buttons also take the lowest `hp` of the player's own `dmg`
  and `heal` rows in the 1 s up to the cast; test added; saved buttons now
  fail only icch7.

**Next window should show** (with the enchant fix): `first vampire` PASS in
42 of 51 or more, no hunter with a cooling Misdirection planned; `walk back`
PASS 51, no `hpr` `forced` refusal after a trail end; `saved buttons` and
`lust` PASS 51; `bite hold` still open to a chase (question 2); whirl
personals, pact cover, nitro, bite timing, immune PASS; her health at
Berserk under 3.4-9.2%, 25H kills; 25N 8 of 10 clean per design.

**Previous verdict** (r11, per composition, on `f6aff54e5`): first-vampire
opener hold works in every design: 25N A 5 of 7, B 9 of 9, C 4 of 5; 25H A
7, B 10, C 7 of 10 (0 of 60 before), the misses one cooling Misdirection
and 8 on threat. Whirl personals work in A, B, C at 25N and 25H (51 of 51).
Avenging Wrath hold partial: a paladin's Divine Shield at the first Whirl in
46 of 51 pulls. Charge aloft and the chain-hold latch work: no Charge, no
flip; the one bite-hold mind control (25N B) was a chase. Reader saved
buttons and bite timing work, one more reader miss fixed above.

## Round 13 (builds `2ecfc013c` 25N, `f12edcb70` 25H)

Read: window reports `w148b-blood-queen-lana-thel.md` (25N) and
`w148-blood-queen-lana-thel-25h-job18.md`; all 60 traces through `--guide`,
`--pace`, `--bites`, `--mirror`; per pull damage dealt by 5:00 and base
damage rates per design slot over 25N `041dcf02a`, `f1cd37a61`, `f094c7a60`,
`f6aff54e5`, `2ecfc013c`; bite delays after each Frenzy; first-Whirl splash
hits on bite pairs; move rows around each trail end and fear; the iccn6 and
iccn19 mirrors' opening rows; iccn10's pets.

**Deaths by mechanic.** 25N (30 pulls): Shroud 352 (15 pulls, median 5:32),
Blood Mirror 17, her melee 16, Twilight Bloodbolt 8, Bloodbolt Splash 3,
iccn10's Crimson Hall trash about 23, a few singles. 25H (30): Shroud 827
(every pull, median 5:31), Blood Mirror 30, her melee 18, Twilight Bloodbolt
19, Swarming Shadows 13 (11 pulls, 3:54-3:56), Bloodbolt Splash 13, Delirious
Slash 4, Vampiric Bite 2, Pact 1.

**Picked:** 25N at Berserk (the prompt's ask), `--guide` walk back 1 (iccn7
A), first vampire 5, the opening mirror link lost (iccn6 C, iccn19 A).

**Root causes:**

- 25N at Berserk: State, "Why 25N meets Berserk". The ground hold's share is
  a plan change (question 3); the healer count is decision 61's, the core
  fixes decision 136's.
- Walk back, iccn7 A: the 2:01 carrier Icnhau's trail ended at 2:09.545, its
  dodge went out at 2:09.716, Incite Terror landed at 2:09.855 with it about
  28 yd off her, and the random flee took it back into its shadows for 8
  ticks. The keeper wards no carrier with under 0.5 s of trail left
  (decision 34, its margin rejected without), a hunter has no guard. Across
  both windows the 2:01 trail ends 0.1-1.9 s before the fear in nearly every
  pull. Reader: a tick under her fear is the flee's, not the walk's.
- First vampire, 5 pulls (iccn16 A, icch7 A, icch12 C, icch17 B, icch27 C):
  the Misdirection landed on the planned player, she bit a melee with more
  threat. Question 1, not built.
- Opening mirror, iccn6 C: the bear's stand walk at 0:02.075 was booked
  toward the main tank's spot then (4590.33, 2769.11); the main headed for
  the tank spot, the stand moved there, and the movement gate refused that
  walk at 0:02.231 (`hpr` combat, `hms` 2034) and 0:03.233 (1032); it went at
  0:04.365, the link moved to a melee at 0:04.907, and Icngat died to it at
  0:06.177. `WalkTo` lowered only a forced booking of its own. Bug.
- Opening mirror, iccn19 A: the DK stood at the drop point until 0:02.103
  (braked), then walked 55 yd to the tank spot 15-19 yd behind the main, the
  released melee nearer; no refusal. A plan matter (where the mirror waits),
  one pull a build; not asked yet.
- Trash, iccn10 A: pets (Feral Spirit, hunter pets, a Treant) pathed out of
  the bowl to z 361-385 from 14 s and pulled Crimson Hall at 0:28. Logistics,
  1 of 30.
- Swarming Shadows 25H at 3:54-3:56: feared players at air nodes (r 25 or
  less) flee outward into the lane band (r 30-35) the 3:50 carrier walks; in
  icch14 the warded carrier died walking its lane at 18% after a lane
  reversal. Not picked: needs a lane or node plan, no option tested yet.

**Fix** (Blood-Queen files only; same code at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `IccBqlWalkAction::WalkTo` lowers its own in-flight booking one priority
  step for any request at that priority (forced as before; a stand walk's
  combat once the new spot is over 3 yd, `WALK_REAIM`, from the old), so a
  stand that moved re-aims at once. A refused re-aim keeps the booked spot and
  issue time (review): before, one of 3 yd or less voided the lowering and the
  stall clear until that booking ran out.
- Reader: `--guide` walk back counts a tick under an Incite Terror the player
  was not already taking ticks 600 ms before apart (`feared`), passing on the
  walk's own; new `--vampires` (vampires, Essence and Frenzy seconds summed
  each minute; per Frenzy wave the bite delays, players not biting and
  `bql.bitehold` hold seconds); tests added. Walk back now PASSes 60 of 60
  here (24 with ticks under her fear); on `f6aff54e5` it still FAILs 3 of the
  4 booking pulls r12 fixed.

**Next window should show:** `--mirror` the mirror keeping the first link
past 10 s in every pull with no stand refusal `hms` after its first walk;
`walk back` PASS; `first vampire` misses only on threat; `--vampires` the
1:15 wave biting after 6-9 s while question 3 waits; `--pace` 25N kills
before 5:30; the other `--guide` lines PASS.

**Previous verdict** (r12, per composition): the first-vampire latch works in
A, B and C (no hunter with a cooling Misdirection planned; 25N A 9 of 10, B
10, C 10; 25H A 9, B 9, C 8, every miss on threat). Lane bookings cleared:
works in every design, no forced refusal after a trail end; the one walk back
miss (iccn7 A) was her fear, now read apart. Saved buttons 60 of 60, lust 59
of 59 (iccn10 n/a): work. Bite hold 60 of 60, no chase this window.

## Round 14 (build `5d8570dba`)

Read: window reports `w149-blood-queen-lana-thel-25n-job17.md` and
`w149-blood-queen-lana-thel-25h-job18.md`; all 60 traces through `--guide`,
`--mirror`, `--bites`, `--splash`, `--whirl`, `--pace` and the new
`--shadows` legs; move rows of every lane walk against her position; a
replay of the window's 810 lane plans under old and new scoring; icch9's
bite chase; icch26's opening mirror.

**Deaths by mechanic.** 25N: Shroud 219 (9 pulls, median 5:32), Blood Mirror
7, her melee 6, Vampiric Bite 4, singles. 25H: Shroud 770 (30 pulls, 5:29),
Blood Mirror 43 (23), Bloodbolt Splash 37 (13, median 2:34), her melee 24
(16), Twilight Bloodbolt 16 (11) + 6 at the Whirls, Swarming Shadows 16
(10), Delirious Slash 5, Pact 1.

**Picked:** decisions 155 and 156 (the prompt), `--guide` first vampire 5
and bite hold 1, and lane walks past her before the 25H splash deaths.

**Root causes:**

- First vampire (iccn13, icch10, icch13, icch16, icch22, all A): the
  Misdirection landed on the planned player, she bit a melee ranked #3-#6
  by damage with more threat. Decision 155.
- Bite hold, icch9 C: Ichjau frenzied 2:22.175, held over the spread to
  2:26.402, walked 2:27.512; its target Ichjah got a new `bql.slot` at
  2:29.496 and walked to it at 2:29.619, the biter 3.0-4.0 yd behind until
  Uncontrollable Frenzy at 2:32.187. Decision 156.
- Lane walks past her: `PlanLane` took only each lane's nearest clear
  point. With the near arc fouled by older shadows, the first plan took a
  lane end with 5 yd of run, and the re-plan 2.5-3.5 s later walked 40-53 yd
  past her back with the trail on (icch22 Ichxal: 1:00.495 to outer point 0,
  1:03.837 to outer 34 at (4620.5, 2744.0), passing 4 yd from her; the trail
  lay along x 4620, y 2762-2793). Melee pushed off fouled group spots
  clumped: icch22 all 8 on (4629.2, 2780.3) at 1:32.8, one volley's splash
  hitting 19; icch10, icch18, icch28, iccn8, iccn19 and iccn20 clumped 5-75 s
  after one. 30 walks in 24 pulls (11 25N, 13 25H); pulls without
  one (icch7, icch21) splashed 0.8-0.9 others per melee bolt against 2.2-3.0
  in icch1, icch10, icch22, icch28. Bug.

**Fix** (Blood-Queen files only, the same at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `PlanFirstVampire` picks the eligible player with the most threat on her
  (lowest guid on a tie), latched while it fits.
- `IsBiteTargetWaiting`: a bot handed to a frenzied, unheld biter over 3 yd
  off sets `Stand::waits`; `GetBqlStandWalk` yields nothing then, and the
  stand action stops a stand walk in flight (`IsBqlStandPaused`). Probe
  `bql.bitewait`.
- `PlanLane` weighs every clear lane point as an entry; the run wanted is
  the trail left at run speed less the walk past the warning
  (`TrailYards`), and an entry walk whose trailed part passes within 8 yd of
  her costs 40 yd more. Replay: none within 8 yd (56 before), median walk 24
  yd (20).
- Reader: `--shadows` flags lane walks of 20 yd or more whose trailed
  stretch passes within 5 yd of her (`lane_legs`); `--bites` sums the
  target's `bql.bitewait` pause; tests added.

**Next window should show:** `--shadows` no lane walk past her (30 in 24
pulls here); `--splash` melee bolts splashing about 1 other, 25H Bloodbolt
Splash deaths before 3:00 down from 37; `--guide` first vampire PASS in
every pull with a hunter, bite hold PASS, `--bites` pauses on the chased
windows; the other `--guide` lines PASS; `--mirror` first link past 10 s.

**Previous verdict** (r13, per composition): the stand walk re-aim works in
A, B and C. After the first walk the only mirror refusals were 1.5 yd combat
re-aims at 1.3-1.8 s (icch8, iccn17, iccn8 B; icch18, iccn15 C), each
re-aimed 0.2 s later; the first link held past 10 s in 58 of 60 pulls
(icch26 B: the bear died at 0:11 to 93k mirrored in 8.6 s while its holy
paladin mirror healer cast 4 of 12 heals on it; iccn18 C: the link moved to
a melee at 0:15.185 for 2.5 s). Walk back PASS 60 of 60.

## Round 15 (build `852104884`)

Read: window reports `w150-blood-queen-lana-thel-25n-job17.md` and
`w150-blood-queen-lana-thel-25h-job18.md`; all 60 traces through `--guide`,
`--splash`, `--shadows`, `--bites`, `--vampires`, `--whirl`, `--mirror`;
reconstructed group spots per melee bolt; her position before and after the
first bite; each carrier's warning against its first lane walk and its
casts; icch24's carrier, iccn8's Cloak, iccn20's walk back.

**Deaths by mechanic.** 25N: Shroud 67 (iccn1, iccn16 wipes at Berserk;
iccn15 12 deaths), Blood Mirror 4, her melee 2, Swarming Shadows 2 (iccn27
healer 3:56). 25H: Shroud 815, Blood Mirror 35 (27 pulls, at Berserk),
Bloodbolt Splash 21 (10 pulls, median 5:12; early in icch16 0:16, icch25
0:19, icch30 1:36), Twilight Bloodbolt 17 + 4 at the Whirls, her melee 15,
Swarming Shadows 4, Delirious Slash 1, Vampiric Bite 1.

**Picked:** decision 160 and decision 155's brake (the prompt), melee
splash (51 pulls), late carriers, `--guide` first vampire 3 and saved
buttons 1.

**Root causes:**

- Melee splash: 653 of 1785 melee bolts fell with groups short of a spot,
  splashing 2.03 others against 0.97 with every group placed. Before her
  15 s bite she stands about 5.0 yd from the tank spot on the dais; the bite
  walks her to the bitten player, and only a player directly behind her
  (x -7.5) ends her on the ramp spot (7 pulls, mostly B). In 53 pulls she
  latched on a dais side, groups rejected off her height or the room
  joining the nearest (`GroupSpotFor`). Plan change: question 4.
- Lane trails near her: 85 lane walks of 20 yd or more trailed within 13.5
  yd of her (2 under 5, 20 at 5-8, 63 at 8-13.5), inside a group spot's 7.5
  plus 5.75 clear; half the culprits under 8 yd were already charged and
  still chosen. Not changed: no replay of new weights this round.
- Late carriers: a cast in progress held 127 of 557 carriers 0.5 s or more
  into their warning (97 a second or more), so the trail began on their
  stand. icch24 Ichzaq, casting Fireball, walked 48 yd at 2:03.3 with the
  trail on, 7.25 yd behind her, fouling her group arc until about 3:28. Bug.
- First vampire: iccn1 and iccn7, she bit the Misdirecting hunter itself
  (never planned, top threat); icch22, the melee Ichxax overtook the plan.
  Decision 155's brake.
- Saved buttons, iccn8 B: carrier Icniar's Cloak of Shadows at 3:49.826
  removed its own warning 71264 at 3:49.825, so the cast fell 1 ms after
  the carrier's window in `guide_saved`. Reader bug.
- Walk back, iccn20 B: Icnuax took 10 ticks 5:17-5:19.9 after its 5:02
  trail, its stand walk's detour blocked in a dense field, dodging back and
  forth before walking the Pact through it. Known gap (one-waypoint detour),
  not fixed.

**Fix** (Blood-Queen files only, the same at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `BloodQueenBites.cpp`: `HoldFor` holds only in an air spread; the ground
  hold (`BiteHold::Chain`, `biteChainOff`) is gone (decision 160).
- `UpdateBrake` (`BloodQueenTargets.cpp`): until a vampire exists, a non-tank
  damage dealer that is not the planned first vampire is braked at 95% of
  that player's threat until under 90% (`vampireBrake`), beside the holder
  brake (`holderBrake`); `bql.brake` is either. `PlannedFirstVampire` moved
  to `BloodQueenTanks.h`.
- `BreakCarrierCasts` (`BloodQueenShadows.cpp`), each duty refresh: a duty
  carrier (warning or trail, not frenzied) whose cast stops its movement
  gets `RequestSpellInterrupt`.
- Probe `bql.groupspot` (`UpdateStand`): `own`, `shared`, `none` per group
  holder.
- Reader: `guide_saved` excuses a carrier's guard up to 250 ms after its
  window; `--shadows` gives each carrier's delay to its first lane walk and
  counts those 0.5 s or later; `--splash` splits melee bolts by
  `bql.groupspot`; tests added.

**Next window should show:** `--guide` first vampire PASS in every pull,
saved buttons PASS; `--whirl` bite-pair splash at the first Whirl near 20
(25N) and 17 (25H), `--vampires` the 1:15 pair biting soon after its
Frenzy; `--shadows` no carrier 0.5 s late (135 of 557 here); `--splash` the
`own` / `shared` split for question 4; 25N 8 of 10 clean per design.

**Previous verdict** (r14, per composition): decision 155 first vampire A 17
of 20 (iccn1, iccn7, icch22), B and C 20 of 20; decision 156 bite hold PASS
in all 60 (A, B, C 20 each), `--bites` showing the target's pause; lane
walks past her 2 (icch23 B, icch30 C) from 30 in 24 pulls, 25H Bloodbolt
Splash deaths 37 to 21 and later (median 2:34 to 5:12). Melee bolts still
splash 0.9-1.6 others (25H A 1.39, B 0.88, C 1.50; 25N A 1.27, B 1.40, C
1.59): the dais latch, not the lanes.

## Round 16 (build `347e9b710`)

Read: window reports `w151-blood-queen-lana-thel-25n-job17.md` and
`w151-blood-queen-lana-thel-25h-job18.md`; all 60 traces through `--guide`,
`--splash`, `--shadows`, `--vampires`, `--whirl`, `--pace`; her place before
and after the first bite against the bitten player's; the casts of the
planned first vampire and the braked players from 8 s to the bite; the
Vampiric Bite spell rows; carriers late on their warning.

**Deaths by mechanic.** 25N: Shroud 94 (the 4 wipes at Berserk), Blood
Mirror 6, her melee 6, Bloodbolt Splash 4, Thunderstorm 2, Twilight
Bloodbolt 2, Swarming Shadows 1, Flame Shock 1. 25H: Shroud 745, Blood
Mirror 57 (27 pulls), her melee 42 (20), Bloodbolt Splash 21 (12, median
4:17, earliest 1:15), Twilight Bloodbolt 19 + 3 at the Whirls, Swarming
Shadows 14 (13, median 3:56), Delirious Slash 11 (8, median 5:21; one
mirror at 0:11 in icch14), Vampiric Bite 8 (6, median 5:29).

**Picked:** decision 189 (the user's answer), `--guide` first vampire 3,
`--guide` bite timing 54 (reader).

**Root causes:**

- Her latch: before the bite she stood at x 4621.6-4625.7 in 56 pulls, at
  4633.7 (east of the tank spot) in 4. The bite charges her (effect 96) to
  the bitten player; out of the main tank's reach she walks back to 9.2 yd
  short of it. The 7 pulls ending on the ramp spot (0.1 yd) all bit a player
  about 7.5 yd straight behind her; at 5.7 yd she never moved (icch19, 4.0
  yd off). Before her first walk a
  melee bolt splashed 0.81 others on the ramp latch (73 bolts, none 4+),
  1.70 on a side (650, 65 hitting 4+).
- icch20 B: planned frost mage Ichvat cast Mirror Image at 0:10.687 (aura
  103, -90M threat); the rogue Ichvag led and was bitten. icch24 C: planned
  DK Ichzai channeled Army of the Dead at 0:12.275; the braked hunter Ichzak
  overtook on running DoTs and traps. icch14 B: the mirror died at 0:11 and
  the planned melee became the damage-dealer mirror for 0.3 s, so the plan
  hopped after the Misdirection landed (Known gap).
- Bite timing: decision 160 lets the 1:15 pair bite at once, so its next
  Frenzy (10 s at 25) lands at 2:15-2:25, inside the first spread with too
  little to wait it out; the reader counted those as early (53 pulls 2).
- A hunter on group 1's 7.5 yd spot is inside its shots' minimum range
  (5 + melee reach, about 15 yd centre to centre).

**Fix** (Blood-Queen files only, the same at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `BloodQueenStands.cpp`: `UpdateGroupSpots` puts `vampireSpot` 7.5 yd
  behind her latch on `back` (17 yd for a hunter) while it passes the group
  spots' floor test (`SpotOffHer`); `UpdateStand` sends the planned first
  vampire there until a vampire exists.
- `BloodQueenTanks.cpp`: `PlanFirstVampire` plans from 8 s at every size,
  not only with a hunter; `IsBqlPlannedFirstVampire`.
- `BloodQueenDefinition.cpp`: `icc bql first vampire threat hold` blocks
  Mirror Image, Army of the Dead, Feign Death, Fade, Invisibility, Vanish,
  Feint, Soulshatter and Cower on the planned player.
- Reader: `--guide` bite timing counts a bite early only with Frenzy to wait
  the spread out (its end past the spread's by the run to the first pick
  and 2.5 s), the rest apart; first vampire reads the plan with no bot
  hunter; `--splash` prints her first bite (the bitten player's distance and
  angle off her line to the centre, her distance from the ramp spot where
  she stops, the melee splash before her first walk); tests added.

**Next window should show:** `--splash` her first bite on a player about
7.5 yd (a hunter 17) behind her within a few degrees of her line to the
centre and her stopping on the ramp spot in nearly every pull (7 of 60),
the melee splash before her first walk near 0.8 (1.70 on a side), fewer
`shared` `bql.groupspot` bolts (162 of 1688), fewer 25H Bloodbolt Splash
deaths; `--guide` first vampire PASS in every pull, no threat drop from the
planned player before the bite; bite timing PASS; 25N 8 of 10 clean per
design.

**Previous verdict** (r15, per composition): decision 160, her 5:00 health
25N A 14.4 to 12.6%, B 13.6 to 11.3%, C 13.8 to 10.1%; 25H A 21.7 to 20.5%,
B 21.5 to 21.2%, C 22.0 to 18.6%; first-Whirl bite-pair splash hits 25N 60
to 98, 25H 80 to 103. Decision 155's brake: A 20 of 20 (from 17), B 18
(icch14, icch20), C 19 (icch24). `BreakCarrierCasts`: late carriers 47 of
551 (135 of 557), at 1 s or more 9 (97). Saved buttons PASS 60 of 60 (iccn8
B fixed).

## Round 17 (build `ab30657c7`)

Read: window reports `w152-blood-queen-lana-thel-25n-job17.md` and
`w152-blood-queen-lana-thel-25h-job18.md`; all 60 traces through `--guide`,
`--splash`, `--loose`, `--shadows`, `--bites`, `--mirror`, `--fear`,
`--whirl`, `--pace`; her latch, the bitten player and the vampire spot at
each first bite; the main tank, its leaps and the live shadows at all 120
landings (and the 120 of `347e9b710`); threat and casts from 8 s to the bite
in the two first-vampire misses; the walk-back carrier's lane legs; player
heights at the tank stand's shift points over both windows.

**Deaths by mechanic.** 25N: Shroud 27 (iccn27 C, Berserk at 0.2%),
Delirious Slash 1, Twilight Bloodbolt 1, her melee 1, Swarming Shadows 1.
25H: Shroud 815, Blood Mirror 33 (26 pulls), Swarming Shadows 17 (11, median
3:54), Bloodbolt Splash 17 (10), her melee 14 (10), Twilight Bloodbolt 10
(7) + 7 at the Whirls (3; icch14 B lost 8 at 3:59), Vampiric Bite 7 (5),
Delirious Slash 4, Pact 1.

**Picked:** her first bite off the ramp spot (icch24 C; iccn16 A is the
first-vampire miss), the mirror lost at a landing (iccn14 B, icch20 B),
`--guide` first vampire 2 and walk back 1 (stuck: no change, questions 1-2).

**Root causes:**

- icch24 C: Ichzaa held the tank spot and she stood on it at 0:07.75, then
  stepped 3 yd east to x 4633.68 at 0:11.4. `back` (victim to latch) then
  pointed east, off the room (`ROOM_RADIUS`), so `vampireSpotValid` fell and
  the planned Ichzao took a group spot south of her. Bitten 60 degrees off
  her line, she ended 10.5 yd off the ramp spot; the melee splash before her
  walk was 4.0.
- iccn14 B, icch20 B (warrior main tanks): the 3:50 carrier walked from the
  dais node (4627.46, 2784.16) to the lane end (4620.54, 2744.04), passing
  the tank spot at 5.70 yd and leaving shadows 5.71-5.73 yd off it, inside
  `SHADOW_CLEAR` 5.75, so `UpdateStand` dropped the main tank's stand. It
  reach-meleed and dodged, then Charged her at the centre on landing
  (4:11.38, 4:11.53). Tanked there, she linked damage dealers: icch20 Ichvao
  died to Blood Mirror, Ichvax to Delirious Slash, Ichvar linked; iccn14
  Icnoaw linked. These are the only 2 of 120 landings with a shadow inside
  5.75 yd (iccn28's 6.55 held; none on `347e9b710`). The dais node
  (4627.46, 2758.18) to the north lane end (4622.90, 2792.24) passes 4.71 yd
  off it.
- First vampire, iccn16 A: the planned DK Icnqal re-walked as her latch
  moved; the destruction warlock Icnqas, braked at 0:14.088 after a 25.7k
  Chaos Bolt at 0:13.7, climbed on its DoTs and was bitten at 18.9 yd, 26
  degrees off her line, 3.2 yd off the ramp spot (r16's icch24 cause, the
  hunter's DoTs). icch2 B: hunter Ichcaj's Misdirection at 0:08.70 ran onto
  the planned DK Ichcai (35079 0:08.93-0:12.94, Piercing Shots 0:12.935);
  holder-braked at 0:11.97, it still passed the main tank, she turned to it
  at 0:13.065 and one 53.8k hit killed it; Ichcag, planned next, was bitten
  on the ramp. `IccBqlBrakeStopAction` holds casts, not threat under way.
- Walk back, iccn12 C: carrier Icnmat's last lane leg reversed at 2:07.81,
  as her centre walk began, back over its own trail; the trail ended at
  2:08.62, it took 3 ticks dodging, then the 2:09.73 fear held it: 10 ticks.

**Fix** (Blood-Queen files only, the same at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `BloodQueenStands.cpp` `UpdateGroupSpots`: `vampireSpot` on her line to
  the room centre at `VampireBehind`: 7.5 yd (a hunter 17), or farther to
  stay `VAMPIRE_TANK_CLEAR` 12.5 yd off the tank spot. Latches at x
  4621.6-4625.7 keep 7.5 yd; a 4633.7 latch's spot lies 15.5 yd west, out of
  the main tank's reach, so she walks back onto the ramp spot.
- `UpdateStand`: the main tank stands on `TankStandSpot`, the tank spot
  unless a shadow lies within `TANK_SHADOW_REACH` 5.25 yd (trigger 4.5 plus
  park) of it or of the mirror's spot 1.5 yd up y; then the first of y +2,
  -2, +4, -4, +6, -6 with both clear on floor within 0.5 yd of 401.75, else
  no stand. The mirror stands 1.5 yd beside the main tank's held spot
  (`TankStandOf`); neither takes the generic 5.75 drop. Players stood still
  on all six points at z 401.75 in both windows (no navprobe: no Docker in
  a lane). Probe `bql.tankstand`: `spot`, `shift`, `fouled`, `none`.
- Reader `--landings` (`landing_rows`): per landing her and the main tank's
  distance off the tank spot 6 s on, its `bql.tankstand` and leaps, Blood
  Mirror carriers off the mirror tank within 15 s; tests added, the banner
  fixture notes `bql.tankstand`.

**Next window should show:** `--splash` her on the ramp spot in every pull
but a first-vampire miss, an east latch included; `--landings` no main tank
leap and no link off the mirror tank, `bql.tankstand` never `fouled`,
`shift` only with a trail near the spot; no Blood Mirror or Delirious Slash
death on a damage dealer after a landing; 25N 8 of 10 clean per design.

**Previous verdict** (r16, decision 189, per composition): her ramp stop A
19 of 20 (iccn16, the first-vampire miss), B 20, C 19 (icch24), from 7 of
60; bites 4.0-8.7 yd behind her and a hunter's at 17 (iccn27) ended there.
Melee splash before her first walk 25N 0.92, 25H 1.07 (1.70 on a side);
`shared` group spot bolts 48 of 1668 (162 of 1688); 25H Bloodbolt Splash
deaths 17 in 10 pulls (21 in 12). `--guide` first vampire A 19, B 19, C 20
(3 misses before), no Mirror Image or Army of the Dead miss; bite timing
PASS 60 of 60. Her 5:00 health 25N A 11.4% (12.6), B 11.9 (11.3), C 10.8
(10.1); 25H A 20.6 (20.5), B 19.9 (21.2), C 18.6 (18.6): unchanged.

## Round 18 (build `eb505e4c1`)

Read: window reports `w153-blood-queen-lana-thel-25n-job17.md` and
`w153-blood-queen-lana-thel-25h-job18.md`; all 60 traces through `--guide`,
`--splash`, `--landings`, `--mirror`, `--mirrorheal`, `--loose`, `--shadows`,
`--bites`, `--fear`, `--whirl`, `--redirects`, `--pace`; healer slots and
positions over the first 20 s; Misdirection casts, 35079 and brakes from 7 to
16 s in every pull; the icch16 biter's walk; the shadows round the icch30
carrier at its trail end.

**Deaths by mechanic.** 25N: Shroud 91, killed by her 7, Blood Mirror 6, her
melee 5, Twilight Bloodbolt 3, Bloodbolt Splash 1, Swarming Shadows 1. 25H:
Shroud 795 (30 pulls), Blood Mirror 34 (26), Twilight Bloodbolt 24 (12) + 9
at the Whirls (6), her melee 18 (12), Bloodbolt Splash 10 (6), Swarming
Shadows 10 (8, median 3:56), Vampiric Bite 6 (5), Delirious Slash 4, killed
by her 3. Nearly all at or near Berserk.

**Picked:** the mirror healer out of reach in the opening (60 of 60 pulls;
one mirror death, iccn5 B), `--guide` first vampire 2 and walk back 1
(waived, decision 198), the bite walk onto the mirror (icch16 A), `--guide`
nitro 1 and saved buttons 1.

**Root causes:**

- Mirror healer: healers re-slot when she stops at the centre about 4 s in
  (`TankAnchor` was the main tank's position, beside her then), the nodes
  by her barred by the melee group spots, so they take nodes 17-21 yd west
  of the centre (20, 23, 25); the slots then freeze while
  she moves, until she settles at the tank spot at 7.2-8.8 s. The
  `bql.mirrorhealer` holder stood 43-60 yd off the mirror (heal reach 38.5)
  for a median 2.9-4.3 s per composition, at most 7.6 s, in every pull. iccn5
  B: holy paladin Icnfac on node 20, 49.8 yd off, healed a mage at 64% while
  mirror bear Icnfab took mirrored 31k hits at 6.0 s and 8.5 s and died to a
  22k one at 0:10.96 (battle-rezzed), her latch then 6.8 yd off the ramp.
- First vampire, iccn22 A: the Misdirecting hunter Icnwaj was braked on 95%
  of the planned hunter's threat from 8.05 s, so its Misdirection (cast
  9.745 s) found no attack until 15.86 s, after the bite at 14.997 s. The
  planned hunter Icnwau, whose spot lay 17 yd west of her latch on the tank
  spot, walked back toward its node at 10.98 s as she stepped 4.8 yd west
  (`vampireSpotValid` falls while she is over 1.5 yd off her latch) and shot
  nothing until about 14.25 s. Holy priest Icnwba led threat and was bitten.
  Across the window the A design's Misdirecting hunter was braked from
  8.1-8.7 s in most pulls, its transfer late (iccn13 13.28 s); B and C
  rarely. icch16 A: the group-1 DK Ichqah shared the planned DK's spot
  (4618.2, 2769.4) and passed its threat; she still stopped 0.1 yd off the
  ramp spot.
- Bite walk, icch16 A 4:21.8: frenzied boomkin Ichqaw, handed the mirror
  bear Ichqam, walked to its exact position (the walk's goal), overrunning
  the 3 yd bite reach between AI ticks, and stood 1.31 yd from the main tank
  against the mirror's 1.5: it took the link at 4:26.1 and died. Likely the
  same in icch15 at 5:27.5.
- Walk back, icch30 C: 2:00 carrier Icigah's trail ended at 2:08.87 at
  (4593.5, 2802.4), boxed by its own trail, the 1:30 carrier's diagonal trail
  and the wall: of the dodge sweep's clear points, every one reached without
  crossing a shadow lies 38.9 yd or more from the centre (players reach
  37.0), so it crossed three toward (4586.0, 2795.4), ticks at 2:09.18 and
  2:09.63; the 2:09.73 fear held it in shadows to 2:13. Both priests stood
  37-41 yd off, beyond Mass Dispel's 30 yd. 14 ticks over 9 trails.
- Nitro, iccn1 A: ward keeper Icnbao boosted at 5:32.3 toward the coming
  fear and she died at 5:32.6: the reader wanted a fear within 8 s.
- Saved buttons, iccn30 C: cat druid Icogas cast Barkskin at 1:20.22, 56.8 s
  before the Whirl, and again at 2:19.16 for it: its real cooldown is under
  58.9 s, the reader's estimate from the gap.

**Fix** (Blood-Queen files only, the same at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `BloodQueenStands.cpp` `TankAnchor`: the main tank's held Tank stand
  (`TankStandOf`), else its position, so healers slot within 36 yd of the
  tank spot (nodes 1-11, 28-30 against a centre stop) from the opening. A
  human main tank holds no stand and anchors as before.
- `UpdateGroupSpots`: `vampireSpotValid` is kept while she is off her latch,
  dropped when the plan changes (`vampireSpotFor`), out of the ground phase
  or unlatched.
- `BloodQueenTargets.cpp` `UpdateBrake`: the first-vampire hunter with
  34477 or 35079 up (`IsFirstVampireMisdirect`, `BloodQueenTanks.cpp`) gets
  no first-vampire hold; it is holder-held on its own share or while the
  planned player is past 90% of the holder's threat (80% release), so its
  transfer never lifts the planned player past the main tank (r17's icch2).
- `BloodQueenBites.cpp` `GetBqlBiteAim`, used by `IccBqlBiteAction`: a
  target within 5 yd of her victim is approached at 2 yd past it, away from
  the victim, on floor within 2.5 yd of its height, else at the target.
- Reader: `--mirrorheal` prints the mirror's first 20 s with no
  `bql.mirrorhealer` holder within 38.5 yd and its largest gap
  (`opening_reach`); `nitro` counts a keeper boost 8 s before the pull's end
  as `keeper`; `saved buttons` skips a cast the player cast again at the
  next Whirl. Tests added. Both reader misses PASS on these traces.
- Not fixed: walk back (a lane run ending with an exit is the next lever).

**Next window should show:** `--mirrorheal` 0 s out of reach in the opening
in most pulls (medians 2.9-4.3 s); no Blood Mirror death before 0:20;
`--guide` first vampire PASS, the first-vampire 35079 before the bite in
every A pull, no `--landings` or `--loose` link onto a biter; nitro and
saved buttons PASS; `--splash` her ramp stop 58 of 60 or better; her 5:00
health no higher; 25N 8 of 10 clean per design.

**Previous verdict** (r17, per composition): her first-bite stop on the ramp
spot A 18 of 20 (icch22 the vampire bitten 6.2 yd off, iccn22 a healer
bitten), B 19 (iccn5, after the mirror's death), C 20, the east latches
iccn27 and iccn30 bitten at 15.5 yd and ending 0.0-0.1 yd off it: works.
`bql.tankstand` over 60 traces: `spot` 135, `none` 78 (the first 1-2 s and
deaths), `shift` 1 (icch21 C after Berserk), `fouled` 0; no main tank leap
at a landing; one link off the mirror within 15 s (icch16 A, a bite walk):
holds. Her 5:00 health 25N A 13.4% (11.4), B 12.7 (11.9), C 11.0 (10.8);
25H A 19.1 (20.6), B 19.6 (19.9), C 20.6 (18.6): within noise.

## Round 19 (build `72e8bfe59`)

Read: window reports `w154-blood-queen-lana-thel-25n-job17.md` and
`w154-blood-queen-lana-thel-25h-job18.md`; all 60 traces through `--guide`,
`--splash`, `--landings`, `--mirror`, `--mirrorheal`, `--loose`,
`--shadows`, `--fear`, `--whirl`, `--bites`, `--redirects`, `--pace`; the
first-vampire Misdirection, 35079 and brakes, damage dealt and casts from 7
to 15.3 s in the 5 misses and the 35079 window in all 60; Bladestorm casts
before the bite in all 60; positions round the icch6 link and the iccn7
mirror healer; the iccn29 carrier's trail end; the icch3 second Whirl.

**Deaths by mechanic.** 25N: Shroud 55 (iccn4 and iccn16 at Berserk, iccn3
one at 3:27), Swarming Shadows 4 (iccn16 two, iccn24, iccn29; 3:23-3:56),
killed by her 2, Blood Mirror 1 and her melee 1 (iccn4 at Berserk). 25H:
Swarming Shadows 3 (icch8 two, icch25; 3:55-4:27), Blood Mirror 1 and her
melee 1 (icch11 at 0:17), Shroud 1 (icch9 at 2:12).

**Picked:** `--guide` first vampire 5 (waived, decision 198) and the Blood
Mirror link taken by a stand walk (icch6). Not fixed: walk back 1 (iccn29),
the second-Whirl splash (4 25H pulls, no death).

**Root causes:**

- iccn1, iccn25, icch1 (A): the Misdirecting hunter (Icnbaj, Icnzaj,
  Ichbaj) was the one bitten. Its 35079 ran 8.97-12.96, 8.89-12.88,
  8.82-12.82 s; from its end it was held only at 95% of the planned
  player's threat (`UpdateBrake`, `BloodQueenTargets.cpp`). iccn1: never
  braked again; its dealt went 78k at 13.0 s to 141k at 15.03 s, 29k of it
  in the last 0.4 s (two trinket procs, Explosive Shot, Auto Shot), bitten
  at 15.05. iccn25 and icch1: braked at 14.49 and 14.58 s, still bitten.
  Every other A pull whose transfer ended before 13.2 s passed (icch7,
  icch10, icch16, icch19, icch22, icch25, iccn4, iccn16, iccn22).
- icch11 B: planned arms warrior Ichlax cast Bladestorm at 10.38 s; the
  Misdirecting hunter's 35079 (9.55-13.54) landed on it. Both were
  holder-braked at 11.42-11.47 s, but Bladestorm and shots under way kept
  hitting: she struck Ichlax at 12.24 s for 0.3 s and from 14.24 s, the plan
  hopped to the other hunter Ichlau at 14.43 (Ichlax now her victim), she
  bit Ichlau, the melee Ichlam took Blood Mirror at 15.30 and died at 0:17
  with Ichlax. 39 of 60 pulls had a Bladestorm before the bite, at
  10.4-15.1 s.
- icch9 C: the other hunter Ichjau (BM, Misdirecting the main tank) was
  braked at 14.16 s against shadow priest Ichjap, the plan, with an Auto
  Shot cast at 14.02 and Serpent Sting ticking; bitten at 15.09. Plan
  question 1.
- icch6 C: melee Ichgam walked its stand from (4633.0, 2763.1) to its group
  spot (4629.9, 2775.9), the line passing 1.0 yd from the main tank at
  (4630.7, 2769.4) against the mirror bear's 1.5 yd: Blood Mirror linked it
  12.51-15.10 s, 27.5k mirrored, down to 51%. `GetBqlWalkVia`
  (`BloodQueenShadows.cpp`) detoured round shadows only.
- iccn29 B, walk back: the 2:00 carrier Icofae's trail ended at 2:09.24 at
  (4595.8, 2802.4); its dodge walked at 2:09.34, a tick at 2:09.52 and the
  fear at 2:09.55 held it there, 11 ticks to 2:13.95. A carrier stopped in
  its own last shadow cannot clear 4 yd in 0.3 s.
- Mirror healer residual (15 of 60, 0.6-3.4 s): iccn7 Icnhab stopped its
  walk for urgent heals on the mirror at 5.9 and 7.1 s (Holy Light landed at
  8.6 s), 37-45 yd off. Intended (decision 55).

**Fix** (Blood-Queen files only, the same at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `FirstVampireTransferDone` (`BloodQueenTanks.cpp`), state
  `firstVampireTransferBy`: once the first-vampire hunter has carried 35079
  and neither 34477 nor 35079 is up, `UpdateBrake` holds it outright until a
  vampire exists.
- `BloodQueenDefinition.cpp`: block `icc bql opening bladestorm hold`
  (`IsBqlFirstBiteAhead`) on `bladestorm` until a vampire exists.
- `GetBqlWalkVia`: for a bot that is neither her victim nor the mirror, her
  victim (a player) is a 3 yd circle the walk's legs and via point keep
  clear of, unless the bot or its goal stands within it.
- Reader: `--firstbite`, each plan, the Misdirection's transfer, the
  hunter's brake from its end to the bite, Bladestorm before it, the bitten
  player; tests added.

**Next window should show:** `--firstbite` the Misdirecting hunter braked
from its transfer's end to the bite and no Bladestorm before it in every
pull; `--guide` first vampire PASS but for shots in flight (55 of 60 here);
`--splash` her ramp stop 59 of 60 or better; `--mirror` no link off the
mirror while she holds the main tank; her 25N 5:00 health no higher; 25N 8
of 10 clean per design, 25H 8 kills of 10.

**Previous verdict** (r18, per composition): healer nodes: the mirror healer
in reach all its first 20 s in A 14, B 14, C 18 of 20 (0 of 60 before), the
rest 0.6-3.4 s; no mirror death before 0:20 but icch11's stand-in: works.
Kept vampire spot: every planned player bitten (A 17, B 19, C 19) stood on
it: works. Misdirecting hunter's brake: 35079 before the bite in A, B, C 20
of 20: works for its cause; its free shots after the transfer cost A 3
pulls (fixed r19). Bite aim: no link onto a biter at any landing: works.
Reader: nitro and saved buttons PASS 60 of 60. Her 25N 5:00 health A 13.1%,
B 11.7, C 11.4 (13.4, 12.7, 11.0): within noise.

## Round 20 (build `490b0daf0`)

Read: window reports `w155-blood-queen-lana-thel-25n-job5.md` and
`w155-blood-queen-lana-thel-25h-job6.md`; all 60 traces through `--guide`,
`--firstbite`, `--pace`, `--landings`, `--whirl`, `--fear`, `--loops` (and
the 60 of `72e8bfe59`); damage dealt, threat, positions and casts from 7 to
15 s in the 3 misses and every planned player; burst casts before the bite;
every Force of Nature cast and its treants; the stand and dodge moves with
`bql.detour` in all 120.

**Deaths by mechanic.** 25N: Shroud 128 (iccn1, iccn4, iccn27 at Berserk
from 5:31; iccn26 from 4:07; iccn7 from 5:31; iccn15 one at 3:55), Blood
Mirror 6 (5 at Berserk, iccn19 4:14), her melee 5, Swarming Shadows 4
(iccn26 4:00, iccn7 two and iccn27 one at Berserk), Vampiric Bite 2,
Twilight Bloodbolt 2 (iccn19 2:21, iccn27), Bloodbolt Splash 1 (iccn26
2:20). 25H: icch14 B 32 from 0:50, Crimson Hall trash 20 then the raid;
icch3 C Swarming Shadows 1 (ward keeper, 3:54); icch24 C Bloodbolt Splash 1
(2:22).

**Picked:** decision 224; the Killing Spree; iccn19's landing links; the
stand and dodge turns (new, found here). Not fixed: the ranged plan
(question 1), the treant (question 2), Shroud and Swarming Shadows (stuck).

**Root causes:**

- iccn1 A: planned arcane mage Icnbag (9.8k dealt at 8 s) walked 39.7 yd
  from x 4575 to the vampire spot 8.05-14.26 s, dealing nothing; the
  Misdirecting hunter Icnbaj (26.9k own before its redirect) was held from
  13.35 s, but Explosive Shot ticks landed at 13.53 and 14.48: bitten.
  icch8 B: planned mage Ichiah walked 43.3 yd 9.5-14.3 s, stuck at 33.3k;
  the Misdirection came late (10.67 s, transfer 11.70-15.65); priest Ichiaf
  (186.7k healing, about 93k threat) was bitten.
- icch14 B: combat rogue Ichoag's Tricks ended 12.74 s; its Killing Spree
  from 12.58 s ran to 14.58 (59k to 166k dealt), braked only at 14.65,
  bitten at 14.98; the planned warrior Ichoax had walked 19.2 yd (25.3k).
  Killing Spree came before the bite in 55 of 60 pulls.
- icch14 B wipe: druid Ichoas cast Force of Nature at 14.62 s on her at
  (4633.7, 2769.4); a treant appeared at (4635.4, 2770.1, z 361.2), on the
  hall floor, and its first target was trash at 14.66 s. Of 159 casts in
  120 pulls, 3 had her east of x 4628 (1 fell), 156 west of it (none).
- iccn19 A: at both landings (2:30.9, 4:13.7) a caster re-dealt node 29 to
  28 (29 shadow-fouled) walked x 4627.46 past the main tank at 3.25-3.4 yd,
  outside the 3 yd ring, while the mirror DK came back 7-19 yd off: Blood
  Mirror linked it, the second time to death (Icntau, 27.9k). Only pull of
  120 with a landing link.
- Stand and dodge turns: `AssignSlots` and `AssignAirSlots`
  (`BloodQueenStands.cpp`) dealt the nearest node by straight distance; a
  trail between bot and node left `GetBqlWalkVia` (`BloodQueenShadows.cpp`)
  no via in 16 yd and +8 yd, so `IccBqlStandAction` walked straight
  (`blocked`), the dodge (forced) stepped it out, and the two took turns
  until the node changed or the trail ended. Seen: iccn13 warlock Icnnav
  at 0:36, 177 turns toward node 15 32 yd behind a trail, its damage rate
  about halved; icch24 Ichzaj looped beside Ichzam after a bite and died to
  its splash at the first Whirl. Turns cut casts in 51 of 60 pulls.
- Holds' damage cost (the brief's ask): her 25N health at 15 s A 98.49%
  (98.47 on `72e8bfe59`), at 60 s A 85.67, B 85.16, C 85.10 (85.57, 85.13,
  85.03), at 5:00 A 14.0, B 12.6, C 11.5 (13.4, 12.1, 11.6): none seen.

**Fix** (Blood-Queen files only, the same at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `BloodQueenTargets.cpp`: `FIRST_VAMPIRE_CAP` 0.85, release 0.8 (224).
- `BloodQueenDefinition.cpp`: `icc bql opening burst hold` blocks
  `bladestorm` and `killing spree` until a vampire exists.
- `GetBqlWalkVia`: the victim ring is the mirror tank's distance from her
  victim plus 1 yd, at least 3, at most the walk's nearer end less 0.5 yd,
  none under 3; `MirrorTank` moved to `BloodQueenState`. A `blocked` out
  flag says a shadow lies across the straight walk.
- `IccBqlStandAction`: a Node, Air, Group or Tremor stand walk blocked by a
  shadow stops (an in-flight walk stopped) and lets the bot cast.
- `AssignSlots`, `AssignAirSlots` (`WalkOpen`): a node whose straight walk
  crosses no shadow's 4.5 yd goes before a nearer one (air: after the
  Tremor reach); a held node whose walk a shadow cuts is traded for such a
  node no other bot holds as ground or air node (review: a replay put half
  the trades on a held node), frozen or not, else kept.
- Reader: `--loops` (runs of 5 or more stand and dodge turns, each within
  0.7 s, with `bql.detour`; bot-seconds by value); `--firstbite` lists
  Bladestorm and Killing Spree; docstring brake 85/80; tests.

**Next window should show:** `--loops` few runs, none `blocked` (51 of 60
pulls, 25N mean 74 s, 25H 50 s here); `--firstbite` no Bladestorm or
Killing Spree before the bite; `--targets` more `brake` from 8 s with her
25N health at 15 s and 60 s within noise of A 98.5% and 85.7%; `--guide`
first vampire PASS but a planned ranged's walk (57 of 60 here); `--landings`
no link off the mirror tank (2 in iccn19; review replay of iccn19's walks: the
ring left no via within 8 yd extra until 6 yd from the main tank, so they still
walk straight, and a clean landing proves nothing); her 25N 5:00 health
lower; 25N 8 of 10 clean per design, 25H 8 kills of 10.

**Previous verdict** (r19, per composition): the hunter's hold from its
35079's end: held to the bite in A, B, C wherever the transfer ended first;
bitten once (iccn1 A) behind a walking mage, another cause: works. No
Bladestorm before the bite in A, B, C 20 of 20 (39 of 60 before): works;
Killing Spree still ran (icch14 B). The 3 yd victim ring: no ground link off
the mirror while it stood on the main tank in A, B, C: works for its cause;
iccn19 A's landing links passed outside it with the mirror away: partial.
Reader `--firstbite`: works. The holds cost no 25N health at 15 s, 60 s or
5:00 in any composition.

## Round 21 (build `50b75b0cb`)

Read: window reports `w156-blood-queen-lana-thel-25n-job17.md` and
`w156-blood-queen-lana-thel-25h-job18.md`; facts file Gaps 1-6; all 60
traces through `--guide`, `--loops`, `--firstbite`, `--landings`, `--pace`,
`--covers`, `--dispels` and `--treants`; the first volley after each landing
in 8 pulls; the orchestrator's dais probe.

**Deaths by mechanic.** 25N: iccn4 A 31 at Berserk (Shroud 21 from 5:31,
her melee 5, Twilight Bloodbolt 2, Blood Mirror, Vampiric Bite and a
vampire's melee 1 each); iccn22 A healer Icnwba Swarming Shadows 3:54. 25H:
icch1 A Ichbas Shroud 3:56 (feared into shadows), icch19 A Ichtaq Shroud
3:58, icch14 B Ichoau Swarming Shadows 3:56.

**Picked:** Frenzy dispels, Aura Mastery at a Whirl, the Whirl estimate
(all 60 pulls), the treant hold (decision 259). Not fixed: second-fear
shadows and Shroud at Berserk (stuck), the landing volley (cost).

**Root causes:**

- Dispels: 72649/72650 is MOD_PACIFY_SILENCE, dispel magic, harmful, and
  `PlayerbotAI::dispel_whitelist` (`PlayerbotAI.cpp`:83) lacked it. 25N 415
  of 653 dispels on a frenzied player, 403 lifting the pacify, 232 by
  healers; 25H 393 of 661, 378, 241; Cleanse 420, Dispel Magic 388.
- Aura Mastery: `ResistAuraOf` (`RaidDefensive.cpp`:173) took any shadow
  bit, and `GetBqlWhirlHit` (`BloodQueenDefensives.cpp`:328) marked the hit
  shadow, so the deal handed Aura Mastery to every Whirl (`--covers`: 1-2
  Whirls a pull, `bql.coversave` holding it at the first); the bolts are
  shadow|arcane and `Unit::GetResistance(mask)` takes the lowest.
- Estimate: `GetBqlWhirlHit` raised bolt and Shroud by 5% a Presence stack;
  the bolts carry IGNORE_CASTER_MODIFIERS, Shroud takes Presence and
  Berserk. Second Whirl per player: 25H about 31k to 29.4k, 25N 21.1k to
  22.9k (resisted on arcane).
- Treant: `PlayerbotAI.cpp`:3892 aims Force of Nature at the target's
  position; the core summons each treant within 5 yd of it. On `490b0daf0`
  the fall had her 38.0 yd out; on `50b75b0cb` 78 casts had her 23.9-30.9
  yd out, none fell.
- Landing volley (facts Gap 6): 4.9-5.8 s after touchdown, her on the ramp
  spot 25.9 yd out, splashing melee on `own` spots or walking in at 9-12 yd;
  no death in the 8 pulls; a hold costs about 5 s of melee a landing.

**Fix** (the same at 10/25, normal/heroic, with or without a player):

- `BloodQueenDefensives.cpp`: the Whirl hit is bolts at base plus Shroud
  times `GetTotalAuraMultiplierByMiscMask(MOD_DAMAGE_PERCENT_DONE)`, in the
  bolt's school mask; `KeepsWhirlCover` passes Aura Mastery and counts every
  Divine Guardian paladin for Divine Sacrifice; `AnotherReady`'s Aura
  Mastery branch and `SPELL_BQL_PRESENCE` dropped.
- `BloodQueenCommon.cpp`, `BloodQueenDefinition.cpp`: `icc bql treant hold`
  blocks `force of nature` while she or the bot's target stands over 32 yd
  from the room centre (37 yd rim less the 5 yd spread).
- Shared: `RaidDefensive.cpp` `ResistAuraOf` matches a single fire, frost or
  shadow mask only (every other `GetRaidCover` caller passes one school:
  only this Whirl changes); `PlayerbotAI.cpp` `dispel_whitelist` gains
  `frenzied bloodthirst` (only 70877, 71474, 72151, 72648, 72649 and 72650
  carry the name).
- Reader: `--dispels`, `--treants`; `pact cover` fails on Aura Mastery at a
  Whirl, and wants Divine Sacrifice at the last Whirl before Berserk only in
  a pull casting any (review: of the newest 40 10H pulls, 20 cast none, 13
  of them passing the last Whirl on Aura Mastery alone); tests.

Retune: the 32 yd treant hold; lower it to 30 if a treant lands under z 395,
look again if it holds Force of Nature in over 20% of casts.

**Next window should show:** `--dispels` none on a frenzied player (808
here); `--covers` no Aura Mastery at a Whirl, each holder's on about 3 Pacts
a pull, the other Whirl cooldowns as here; `--guide` `pact cover` PASS;
`--treants` no `FELL`, holds only past 32 yd; `--loops`, `--firstbite`,
`--landings` still clean; second-Whirl deaths not up (25H 3 here); 25N 8 of
10 clean per design, 25H 8 kills.

**Previous verdict** (r20, per composition): stand walks stopping and
shadow-clear nodes: no `--loops` run in A, B, C (51 of 60 pulls before):
works. Killing Spree held: no burst before the bite in A, B, C, the planned
player bitten 60 of 60: works. Brake at 85/80: 25N 60 s health A 85.25%, B
85.0, C 84.98 (85.67, 85.16, 85.10), 5:00 A 11.4, B 11.5, C 10.3 (14.0,
12.6, 11.5): no cost. Scaled victim ring: no link off the mirror in 121
landings in A, B, C: works.

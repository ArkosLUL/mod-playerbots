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

# Polish log: Blood-Queen Lana'thel (25N, 25H)

Trace slug `blood-queen-lana-thel`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-queen`: the lower spire and the council set done, the
princes and the intro NPC despawned (an evading prince would undo the council's
kill); dropped in her bowl at (4575, 2769, 400.14); DC engages her on the main
tank; she respawns 20 s after a wipe; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_queen_lana_thel.py` (`--summary` is `--pace` and
`--mirror`), tests in `tools/botobs/tests/test_blood_queen_lana_thel.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/blood-queen-lana-thel.md`.

## State

**Fight model.** Her melee lands about 20k on a tank from the front at 25N
(25k at 25H), 25-35k from behind. From 2.5 s, every 2.5 s, Blood Mirror links
her victim to the nearest other alive player (70838), who takes each hit again
after the victim's mitigation (70821): the bot mirror tank (A: blood DK, B and
C: bear druid) must be that player all fight. Shroud of Sorrow ticks every 2 s
on the whole raid (25H 4889), so healers run dry (25H 1:46-2:54) and the raid
dies to Shroud; once the mirror dies, a damage-dealer mirror takes over, dies,
and the link walks through the raid. Air phase at 2:07, then 100 s after she
reaches the centre (Incite Terror there, Bloodbolt Whirl); on 25-man the
Swarming Shadows 20 s after landing open about 1.5 s before the next fear, so
every later fear lands on its carrier as the trail starts. Each air phase
stalls her health about 20 s (~4%). Bites from 0:15, Berserk cast at 5:30;
25N kills land at 5:02-5:27 and 25N Berserk wipes leave her at 2.5-11%, so a
few seconds of damage decide 25N.

**Compositions on `fbd076c73`** (10 pulls per design): 25N clean A 7 (one
short), B 9, C 9 (B and C pass the rule); 25H 0 of 30, every pull a wipe.

**Open failures, ranked** (deaths across the 60 pulls on `fbd076c73`):

1. Shroud of Sorrow 404 (25N 94, 79 after Berserk; 25H 310): 25H healers dry
   in A 35, B 37, C 33 of 40 at 1:46-2:54 with every Innervate on a healer.
   Class healer mana use is shared code: a disc priest casts Power Word:
   Shield about 90 times in 160 s, a holy paladin one Divine Plea, one Hymn of
   Hope, one Mana Tide. Question 1.
2. Blood Mirror 213 (25N 20, 25H 193): mostly after the mirror's death; 25H
   bear mirrors (51-55k health) die at 1:42-2:38 in 9 of 20 B and C pulls to
   mirrored 22-27k hits plus Delirious Slash 16k with healers dry, Survival
   Instincts already spent at 0:30-0:36.
3. Berserk: 25N iccn8 B 3.8%, iccn15 C 3.1%, iccn16 A 11.0%, iccn25 A 2.5% at
   the cast; 25H best icch4 3.0% (18 alive), icch18 6.4%.
4. Swarming Shadows at the second Incite Terror (shadows deaths 25N 16, 25H
   44): carrier mid-trail in 57 of the 58 pulls reaching it, feared in 54,
   dead within 12 s in 24, others dying in its pools. Fix in r2.
5. 25H Twilight Bloodbolt 78 + Whirl bolt 40, Splash 83, her melee 81,
   Delirious Slash 46: mostly in the collapse after the second Whirl.
6. Crimson Hall trash (iccn19 wipe at 1:18, icch13): she ended on the dais
   edge past the main tank (x 4633.7) and an enhancement shaman's Feral Spirit,
   summoned on the floor below, pulled the Darkfallen; icch1 a feared hunter
   pet off the bowl at 3:11. Two pulls in 60, unread in code.
7. Opening Blood Mirror 2 (iccn23, icch17: B bear mirrors at 0:07, three
   mirrored back-hits of 25-27k on 51k).

**Fixes in place:**

- r1: opening hold (`bql.hold`), mirror walks beside the tank spot, tank
  stance node, druid Innervate on the driest healer. Works: mirror first
  carrier in 60 of 60, opening Blood Mirror deaths 58 → 2, bear form at 0:00,
  Innervates only on healers; 25H healers still dry.
- r2: the shadows carrier spends its own fear guard on her walk; Mass Dispel
  takes a feared carrier first, never from a priest on side duty. Verdict
  pending.

**Tried and rejected:**

- Ice Block as a carrier guard: it roots the carrier on its own trail.
- Will of the Forsaken as a guard: its fear immunity lasts 100 ms.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss, no third; 8, four healers at 25 unless
a fifth is shown necessary, druids Innervate healers, not DPS. Done call: 8 of
10 clean per roster design at 25N and 25H, then the 10N and 10H checks; not
reached on `fbd076c73`.

**Open questions** (both in Round 2 with the evidence):

1. 25H: a fifth healer, or waive the 25H done rule for her? Recommended: no
   fifth healer; polish 25H deaths two more rounds, then waive 25H for her if
   no pull is clean.
2. One priest keeps its Fear Ward through the first Incite Terror for the
   second one's shadows carrier (changes "priests ward themselves")?
   Recommended: yes.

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

# Polish log: Blood-Queen Lana'thel (25N, 25H)

Trace slug `blood-queen-lana-thel`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-queen`: the lower spire and the council set done, the
princes and the intro NPC despawned (an evading prince would undo the council's
kill); dropped in her bowl at (4575, 2769, 400.14); DC engages her on the main
tank; she respawns 20 s after a wipe; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_queen_lana_thel.py` (`--summary` is `--mirror`),
tests in `tools/botobs/tests/test_blood_queen_lana_thel.py`. Mechanics and
decisions: `docs/raids/icecrown-citadel/blood-queen-lana-thel.md`.

## State

**Fight model.** Her melee lands about 20k on a tank from the front at 25N
(25k at 25H), 25-35k from behind. From 2.5 s, every 2.5 s, Blood Mirror links
her victim to the nearest other alive player (70838), who takes each hit again
after the victim's mitigation (70821): the bot mirror tank (A: blood DK, B and
C: bear druid) must be that player all fight. Shroud of Sorrow ticks every 2 s
on the whole raid (25H 4889), so healers run dry at about 2:30-4:00 and the
raid dies to Shroud; once the mirror dies, a damage-dealer mirror takes over,
dies, and the link walks through the raid. Air phase at 2:07 (Incite Terror,
Bloodbolt Whirl), bites from 0:15, Berserk at 5:30; 25N kills take 5:07-5:17.

**Compositions on `e01f91cf8`** (10 pulls per design): 25N clean A 10, B 6,
C 9 (A and C pass the rule); 25H 0 of 30, every pull a wipe (30-33 deaths).

**Open failures, ranked** (deaths across the 60 pulls):

1. Shroud of Sorrow 370 (25N 84, 25H 286): healers dry (under 5% mana) in
   25N B 33 of 40 (median 3:36), 25H 27-33 of 40 per design (2:45-3:21). B
   never Innervated a healer (balance druid self only). Fix in r1, unjudged.
   25H likely needs more healing than four healers give (see questions).
2. Blood Mirror after the mirror's death 219 (25H 196, median mirror death
   2:46-4:26; 25N B 23): a consequence of 1 so far.
3. Blood Mirror at the opening 58 (25N 22 in 20 pulls, 25H 36 in 28): first
   links at 2.4-5 s on a melee or ranged bot nearer the main tank than the
   trailing mirror. Fix in r1, unjudged.
4. 25H Twilight Bloodbolt 125, Splash 70, Delirious Slash 59, Swarming
   Shadows 54; 25N Splash 19: mostly in the collapse, not read yet.
5. Bear mirror in caster form until about 15.5 s (braked, targetless). Fix in
   r1, unjudged.
6. Berserk at 5:30: iccn20 (B, a 24-death kill at 5:41), iccn9 (C, wipe).

**Fixes in place:**

- r1: opening hold (`bql.hold`), the mirror walks to the tank spot side while
  the main tank heads there, tank stance node, druid Innervate on the driest
  healer. Verdict pending.

**Tried and rejected:** none yet.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss, no third; 8, four healers at 25 unless
a fifth is shown necessary, druids Innervate healers, not DPS. Done call: 8 of
10 clean per roster design at 25N and 25H, then the 10N and 10H checks; not
reached.

**Open questions:** none. If 25H healers still run dry with Innervate on
healers, ask whether a fifth healer is shown necessary (decision 8).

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

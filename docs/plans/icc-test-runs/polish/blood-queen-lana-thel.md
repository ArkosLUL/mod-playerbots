# Polish log: Blood-Queen Lana'thel (25N, 25H)

Trace slug `blood-queen-lana-thel`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-queen`: the lower spire and the council set done, the
princes and the intro NPC despawned (an evading prince would undo the council's
kill); dropped in her bowl at (4575, 2769, 400.14); DC engages her on the main
tank; she respawns 20 s after a wipe; the ICC zone buff is off. Comps: 25 2
tanks, 5 healers (decision 61); 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_queen_lana_thel.py` (`--summary` is `--pace`,
`--mirror` and `--whirl`; `--guide` the video guide's tactics), tests in
`tools/botobs/tests/test_blood_queen_lana_thel.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/blood-queen-lana-thel.md`.

## State

**Fight model.** Her melee lands about 20k on a tank from the front at 25N
(25k at 25H, 28-35k seen in the opening), 25-35k from behind. From 2.5 s,
every 2.5 s, Blood Mirror links her victim to the nearest other alive player
(70838), who takes each hit again after the victim's mitigation (70821): the
bot mirror tank (A: blood DK, B and C: bear druid) must be that player all
fight; at 25H one mirrored hit takes 40-50% of a bear's health. Main tanks: A
and C protection paladin, B warrior. An immune victim loses her (core threat
suppression), so the main tank's Divine Shield is blocked (r7). Shroud of
Sorrow ticks every 2 s on the whole raid (25H 4889, about 30% resisted), 69%
of the damage the 25H raid took before 4:00 on `6e62e1cd2`, its healers dry at
2:10-4:50 (B first), Divine Plea late (first about 2:02). Direct heals
collide (24-31% of 25H cast-time heals on `b377e9b0b`, about 26% on
`f1cd37a61`). From the link at 2.5 s the healers walk to their nodes and cast
only instants until about 5.5 s. Air phase at 2:07, then 100 s after she
reaches the centre (her walk 2.6-3.7 s, Incite Terror at its end, Bloodbolt
Whirl at the top about 7 s later: 3 ticks 2 s apart, bolts landing up to 2.5 s
after the channel; she lands about 11.8 s after the cast). Whirls at 25 come
at 2:17 and 3:59-4:00 (102-103 s apart, under the 2 min cooldown of Aura
Mastery, Divine Sacrifice and Anti-Magic Zone), at 10 at 2:14 and 4:17
(122.5 s); a third after Berserk (5:40 at 25H). Pacts at 0:20, then every
30 s, 2:34 after the first landing, each 1.5-7 s. On 25-man the last Swarming
Shadows warning comes 7.9-9.9 s before the first fear and 1.6-3.1 s before the
second. Each air phase stalls her health about 20 s (~4%). Her first bite at
0:15 takes her top threat but her victim; bot bites go to the most damage done
(r8). Essence of the Blood Queen lasts 60 s at 25 (75 s at 10), Frenzied
Bloodthirst 10 s at 25 (15 s at 10), a bite on an immune target misses and
leaves the biter frenzied. Berserk at 5:30; 25N kills land at 5:06-5:32
(median 5:15). Boss health is ×1.3 on this server (`configurationOverrides`
`AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_*BOSS_HEALTH`). Twilight Bloodbolt (4 at
25, 2 at 10) goes to random players but her victim, the off-tank and Pact
members, and splashes 6 yd, never its own target. Bots carry Nitro Boosts
(3 min); until r10 they spent them on Pact walks, 16-22 a pull.

**Compositions on `f1cd37a61`** (r10; 10 pulls per design, five healers at
25): 25N clean A 8, B 10, C 10 (A iccn1 a 29-death kill after Berserk, iccn16
a wipe at Berserk, her at 5.4%): 25N meets its rule a sixth build running. 25H
1 kill of 30 (icch10 A, 5:32, 21 deaths); every other pull a wipe at Berserk
with 25 alive at 5:00, but icch21 (Crimson Hall trash at 0:53); her health at
5:00 median A 19.8%, B 22.5%, C 24.5% (21-23% on `6e62e1cd2`), at Berserk
5.5%, 8.2%, 9.6%. No 10-man jobs: 10N check passed on `42a171ef9`; 10H 0 of
30 on `6e62e1cd2`, median wipe 4:01. 25N B over eight builds: 9, 7, 9, 10, 9,
9, 8, 10 clean.

**Open failures, ranked** (deaths across the 60 pulls on `f1cd37a61`, 25N /
25H; 10H on `6e62e1cd2`):

1. 25H damage: the raid lives to Berserk and wipes there, her 5.5-9.6% short;
   Shroud of Sorrow 849 (54 / 795, 10H 130) kills after it. Picked r1 (mana),
   r6 (covers), r8 (heal spread, bites, redirects); r10 first-vampire
   Misdirection (decision 89).
2. Blood Mirror 39 (6 / 33, 10H 57) and her melee (25H 23): at Berserk now;
   a 25N B mirror died at 0:06 once. Picked r1, r4, r9.
3. Swarming Shadows 21 (2 / 19, 10H 32): 25H in 13 pulls, mostly 3:54-3:58,
   feared players running into trails on the lanes after the second fear; 8 of
   50 second-fear carriers unwarded, the keeper over 28 yd off in 6. At 10H the
   first fear catches a carrier with no guard, the lone priest keeps no ward.
   Picked r2, r4 and r5 (partial); a third failing pick makes it stuck. r10's
   keeper Nitro Boosts ride decision 114.
4. Twilight Bloodbolt: 25H Bloodbolt Splash 20 (12 pulls, median 2:34),
   regular 2 / 8.
5. Singles: Delirious Slash 25N 2; one trash pull.

**Fixes in place:**

- r1: opening hold (`bql.hold`), mirror walks beside the tank spot, tank
  stance node, druid Innervate on the driest healer. Works.
- r2: the shadows carrier spends its own fear guard on her walk; Mass Dispel
  takes a feared carrier first. Partial, carried by r3 and r4.
- r3: air nodes held until 3 s after the Whirl aura is gone
  (`BQL_WHIRL_TAIL_MS`). Works.
- r3, decisions 21 and 27: Fear Ward keeper (`bql.wardkeeper`); Tremor Totem
  per shaman party. Tremor works.
- r4: the class `fear ward on main tank` blocked for the fight. Works.
- r4: the shadow dodge keeps a target only on the ground, the mirror within
  5 yd of the main tank. Partial.
- r5, decision 34: the keeper wards, at any fear, the nearest other carrier
  with no guard whose trail outlasts the fear by 0.5 s. Works at the first
  fear and at 25N; partial at 25H.
- r5, decision 35: five melee groups, `GROUP_SPACING` 7.49, ground nodes
  near a group spot given up. Partial: a bolt on a still melee splashes 1.42
  others at 25N, 1.51 at 25H (from 2.22, 2.09).
- r6: class raid-cover nodes held while a Whirl before Berserk is ahead; a
  dealt cover that would not be back for the next Whirl waits for it unless
  another bot's of its kind is ready or it is a channel (`bql.coversave`);
  reader `--covers`. Works: deaths within 12 s of the second Whirl per 25H
  pull A 4.1 to 1.3, B 6.1 to 2.3, C 3.2 to 1.2.
- r7: the main tank's Divine Shield blocked on the ground and once her Whirl
  starts (`icc bql main tank bubble hold`); reader `--loose`. Works.
- r8, decision 44: a bite goes to the most damage done on her
  (`IccBqlDamageScript`) among those the biter reaches in its Frenzy. Works:
  median pick #2 by damage done (25N 456 picks, 25H 430).
- r8, decision 45: `icc bql heal spread` (`bql.healskip`), reader
  `--collisions`. Partial: collisions about unchanged (a 25H A pull 87 of 337
  heals, 135 handoffs), the 25H raid alive to Berserk.
- r8, decision 46: `icc bql redirect` on the main tank, generic redirects
  blocked, reader `--redirects`. Works: 10-12 casts a pull against a cap of
  12, all on the main tank.
- r9, decision 55: mirror healer (`bql.mirrorhealer`, `icc bql mirror heal`
  and `urgent`), a paladin's beacon on the main tank; reader `--mirrorheal`.
  Works: 25H mirror deaths median A 5:32, B 5:30, C 5:34 (from 5:25, 3:27,
  4:05).
- guide: bite hold (`bql.bitehold`), no bite pick on a player immune to
  physical, lust after the last Whirl, Whirl personals with a paladin's
  Divine Shield, saved personal buttons, stand walks detouring round shadows;
  reader `--guide`. Works but the personals: PASS per 30 pulls with Whirls
  after Berserk left out (r10 reader): bite timing 25N 28, 25H 25 of 29; bite
  hold 59 of 60; immune picks 60; lust 25N 30, 25H 28 of 29; walk back 60;
  saved 25N A 7, B 9, C 4, 25H A 10, B 9, C 8; personals 25N A 5, B 6, C 2,
  25H A 9, B 5, C 1.
- r10, decisions 81, 89, 114: Pact cover (`bql.pactcover`), first-vampire
  Misdirection (`bql.firstvampire`), Nitro Boosts on Pact walks past 12 yd
  (the user's call) and on bite, keeper and mirror walks that decide a death; `--guide` `pact cover`,
  `first vampire`, `nitro`. Verdict pending.

**Tried and rejected:**

- Ice Block as a carrier guard: it roots the carrier on its own trail.
- Will of the Forsaken as a guard: its fear immunity lasts 100 ms.
- A keeper ward with no trail margin: carriers with 0.04-0.11 s of trail
  left at the first fear spent the second fear's ward.
- A healer hold on topped-up targets (raid 85%, tank 90%) for 25H mana: by
  replay it holds few casts and loses more effective healing than it saves.
- Both tanks put over the air phase (the guides): on the main tank each
  would take the other's bolt splash; the mirror keeps an air node, back on
  the main tank for the landing.
- A Beacon of Light per tank from two holy paladins (Wowhead): no design has
  two.
- The video sheet's spread rings, Pact marker, class bite order and
  clock-timed cover stagger: the lattice, Pact spot and damage-done ranking
  hold the same, and covers go by the predicted hit.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks; 61 (replaces 8's four), five healers at 25, two at 10;
8's druids Innervate healers, not DPS; 21, one priest keeps its Fear Ward for
the shadows carrier; 27, Tremor Totem per shaman party just after each Incite
Terror; 30, a change runs at every difficulty unless its mechanic is
heroic-only or a window shows normal loses by it; 34, at every fear the keeper
wards the first fear target without a ward; 35, five melee groups at every
difficulty; 40 (replaces 20's waiver), her 25H target stays 8 kills of 10 per
design, deaths not counted; check the strategy against the guides; 44, a bite
to the most damage done that the biter reaches, nearest on a tie; 45, at her
fight only, raid healers skip a member another healer's direct heal is on, the
shared heal pick unchanged; 46, Misdirection and Tricks on the main tank on
cooldown, amended by 89, one hunter's first Misdirection on the planned first
vampire; 44 and 46 at every difficulty; 55, one direct healer per design, no
discipline priest, puts the mirror tank first, at every difficulty; 62, the
video guide folded in; 81, Aura Mastery or Divine Sacrifice on each Pact; 114,
Nitro Boosts only where the run decides a death. Done call: 25N 8 of 10 clean
per design (met on `98994c87b`, `6e1e78f04`, `71b843665`, `b377e9b0b`,
`6e62e1cd2`, `f1cd37a61`), 25H 8 kills of 10 per design, then the 10N (passed
on `42a171ef9`) and 10H checks (clean kills).

**Open questions:** none.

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
  12 yd (the lane took it off; the user put it back: a fast stack ends the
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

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
of the damage the 25H raid takes before 4:00; 25H healers run dry at
2:10-4:50 (B first), Divine Plea comes late (first about 2:02), and direct
heals collide (24-31% of 25H cast-time heals on `b377e9b0b`; r8 spreads
them). From the link at 2.5 s the healers walk to their nodes and cast only
instants until about 5.5 s. Air phase at 2:07, then 100 s after she reaches
the centre (her walk 2.6-3.7 s, Incite Terror at its end, Bloodbolt Whirl at
the top about 7 s later: 3 ticks 2 s apart, bolts landing up to 2.5 s after
the channel; she lands about 11.8 s after the cast). Whirls at 25 come at
2:17 and 3:59-4:00 (102-103 s apart, under the 2 min cooldown of Aura
Mastery, Divine Sacrifice and Anti-Magic Zone), at 10 at 2:14 and 4:17
(122.5 s). On 25-man the last Swarming Shadows warning comes 7.9-9.9 s before
the first fear and 1.6-3.1 s before the second. Each air phase stalls her
health about 20 s (~4%). Bites from 0:15 (r8: to the most damage done):
Essence of the Blood Queen lasts 60 s at 25 (75 s at 10), Frenzied
Bloodthirst 10 s at 25 (15 s at 10), a bite on an immune target misses and
leaves the biter frenzied. Berserk at 5:30; 25N kills land at 5:06-5:32
(median 5:15). Boss health is ×1.3 on this server (`configurationOverrides`
`AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_*BOSS_HEALTH`). Twilight Bloodbolt (4 at
25, 2 at 10) goes to random players but her victim, the off-tank and Pact
members, and splashes 6 yd, never its own target.

**Compositions on `6e62e1cd2`** (r7; 10 pulls per design, four healers at
25): 25N clean A 8, B 8, C 9 (A iccn7, B iccn8, C iccn18 wipes, A iccn25 and
B iccn26 6-death kills): 25N meets its rule a fifth build running. 25H 1 kill
of 30 (icch10 A, after Berserk at 1.2%, 27 deaths), wipes 2:40-5:58, the best
8-9% short at Berserk; her health at 5:00 median A 21%, B 23%, C 23% where
alive. 10N check passed on `42a171ef9`; 10H 0 of 30, median wipe 4:01 (3:58
on `b377e9b0b`). 25N B over seven builds: 9, 7, 9, 10, 9, 9, 8 clean. The
next window is the first with five healers at 25 (decision 61): C now
carries a holy paladin, so the 25-man mirror healer is a holy paladin in
every design (C's was the holy priest). r8, r9 and the guide round all ride
it.

**Open failures, ranked** (deaths across the 90 pulls on `6e62e1cd2`, 25N /
25H / 10H):

1. Shroud of Sorrow 568 (49 / 389 / 130): the 25H collapse at 4:00-5:30,
   healers dry. Picked r1 (mana) and r6 (covers); r8 heal spread (decision
   45) and the guide round's Whirl personals untested.
2. Blood Mirror 232 (20 / 155 / 57): at 25H the mirror dies first in 25 of 30
   pulls (medians A 5:25, B 3:27, C 4:05; main tank A 5:30, B 3:44, C 4:28),
   two B mirrors at 0:07; healers spent 11-13% of their casts in its last 10 s
   on it. Picked r1, r4; r9 mirror healer (decision 55).
3. Her melee 148 (8 / 99 / 41), Delirious Slash (25H 36, 10H 17): now once the
   main tank is dead. Picked r7.
4. Twilight Bloodbolt regular 109 (7 / 68 / 34), Whirl 81 (6 / 56 / 19; 25H
   32 on `b377e9b0b`, one build); Splash 80 (11 / 61 / 8).
5. Swarming Shadows 82 (13 / 37 / 32): at 10H the first fear catches a carrier
   with no guard, and a 10-man roster's one priest keeps no ward. Picked r2
   and r4; a third failing pick makes it stuck.
6. 25H damage: the best wipes end 8-9% short at Berserk. r8 bites by damage
   done (decision 44) and redirects on the main tank (46), untested.
7. Singles: Pact 10H 14, 25H 6; Bite 25H 10, 10H 2.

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
  another bot holds a ready one of its kind or it is a channel
  (`bql.coversave`); reader `--covers`. Works: deaths within 12 s of the
  second Whirl per 25H pull A 4.1 to 1.3, B 6.1 to 2.3, C 3.2 to 1.2.
- r7: the main tank's Divine Shield blocked on the ground and once her Whirl
  starts (`icc bql main tank bubble hold`); reader `--loose`. Works on
  `6e62e1cd2`: no stretch under an immunity in any design (25H 22 in 9
  pulls before).
- r8, decision 44: a bite goes to the most damage done on her
  (`IccBqlDamageScript`) among those the biter reaches in its Frenzy, nearest
  on a tie. Verdict pending.
- r8, decision 45: `icc bql heal spread` (`bql.healskip`), reader
  `--collisions`. Verdict pending.
- r8, decision 46: `icc bql redirect` on the main tank, generic redirects
  blocked, reader `--redirects`. Verdict pending.
- r9, decision 55: mirror healer (`bql.mirrorhealer`, `icc bql mirror heal`
  and `urgent`), a paladin's beacon on the main tank, class beacon nodes
  blocked for it; reader `--mirrorheal`. Verdict pending.
- guide: bite hold (`bql.bitehold`), no bite pick on a player immune to
  physical, lust after the last Whirl, Whirl personals with a paladin's
  Divine Shield, saved personal buttons, stand walks detouring round shadows;
  reader `--guide`. Verdict pending.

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
cooldown; 44 and 46 at every difficulty; 55, one direct healer per design, no
discipline priest, puts the mirror tank first, at every difficulty; 62, the
video guide folded in, then one window for kill data and no polish round after
it until the user says. Done call: 25N 8 of 10 clean per design (met on
`98994c87b`, `6e1e78f04`, `71b843665`, `b377e9b0b`, `6e62e1cd2`), 25H 8 kills
of 10 per design, then the 10N (passed on `42a171ef9`) and 10H checks (clean
kills).

**Open questions:**

- (a) Aura Mastery or Divine Sacrifice on the Pact, as the video guide
  suggests? It saves little (Pact ticks are short) and at 10 spends a cover
  the next Whirl needs. Recommend no.
- (b) Misdirection onto the planned first vampire for one cast, replacing
  decision 46's main tank? The guide says any first bite works, and the first
  vampire already is about the third-highest damage dealer. Recommend keeping
  46.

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

**Answers replaced:** none; 35, 44 and 46 stay (questions (a), (b) above).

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

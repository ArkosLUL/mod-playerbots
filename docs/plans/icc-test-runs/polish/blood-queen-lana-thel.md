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
2:10-4:50. Air phase at 2:07, then 100 s after she
reaches the centre (her walk 2.6-3.7 s, Incite Terror at its end, Bloodbolt
Whirl at the top about 7 s later: 3 ticks 2 s apart, each bolt landing about
850 ms after its tick, the last up to 2.5 s after the channel; she lands about
11.8 s after the cast). Whirls at 25 come at 2:17 and 3:59-4:00 (102-103 s
apart, under the 2 min cooldown of Aura Mastery, Divine Sacrifice and
Anti-Magic Zone), at 10 at 2:14 and 4:17 (122.5 s); a third after Berserk
(5:40 at 25H). Pacts at 0:20, then every 30 s, 2:34 after the first landing,
each 1.5-7 s. On 25-man the last Swarming Shadows warning comes 7.9-9.9 s
before the first fear and 1.6-3.1 s before the second. Incite Terror's flee
(core `FleeingMovementGenerator`) runs a victim under 28 yd from her outward,
one 28-43 yd off a random 9-18 yd, so a carrier whose trail ended just before
the fear can flee back into it. Each air phase stalls her health about 20 s
(~4%). Her first bite at 0:15 takes her top threat but her victim, the mirror
and vampires; bot bites go to the most damage done (r8). Damage done
(`st.damage`) counts pets, which make their owner no threat, and the 4-6 s an
opener redirect hands the main tank; a rogue makes 0.71 threat per damage.
Essence of the Blood Queen lasts 60 s at 25 (75 s at 10), Frenzied
Bloodthirst 10 s at 25 (15 s at 10), a bite on an immune target misses and
leaves the biter frenzied. Berserk at 5:30. Boss health is ×1.3 on this
server. Twilight Bloodbolt (4 at 25, 2 at 10) goes to random players but her
victim, the off-tank and Pact members, and splashes 6 yd, never its own
target. Avenging Wrath locks Divine Shield and Divine Protection 30 s. The
movement gate refuses a move of equal priority until the last one's time runs
out.

**Why 25N meets Berserk** (r13). Median 25N kill 5:17 on `041dcf02a`, 5:24
`f1cd37a61`, 5:30 `f094c7a60`, 5:31 `f6aff54e5`, 5:32 `2ecfc013c`; her health
at 5:00 9.9%, 13.9%, 15.9%, 17.2%, 16.6%; damage dealt by 5:00 67.8M to 62.2M.
Causes: five healers for four (`f1cd37a61`, decision 61), about 5%; the
guide's ground bite hold (`98d455c39`, in `f1cd37a61`), which bites the 1:15
pair 6.3-9.2 s after its Frenzy (0-7 s, median 2, before), every later wave
about 10 s late, Essence by 5:00 1463 to about 1305 player-seconds, about 2%
of her health or 6 s (`--vampires`); the upstream core fixes (`f094c7a60`,
decision 136), 1-2%. B and C deal on `2ecfc013c` as on `f094c7a60`, A 3% less
(base rate; no single cause, mages about 6% down in every design). Of the 18
25N pulls at Berserk on `2ecfc013c`, 7 had her at 2% or less.

**Compositions on `2ecfc013c` (25N) and `f12edcb70` (25H)** (r12 code, the
enchant fix in): 25N clean A 2, B 7, C 6 of 10, 19 kills of 30; every miss at
Berserk (her at 0.1-9.5% then) but iccn10 A, Crimson Hall trash at 0:28. 25H 0
kills of 30, all wipes at Berserk; her health then best A 2.4%, B 3.3%, C
1.7%, medians 8.0%, 8.8%, 7.1% (6.8%, 7.1%, 9.2% on `f6aff54e5`). No 10-man
jobs: 10N check passed on `42a171ef9`; 10H 0 of 30 on `6e62e1cd2`, median
wipe 4:01.

**Open failures, ranked** (deaths across the 60 pulls, 25N / 25H; 10H on
`6e62e1cd2`):

1. Damage: the raid lives to Berserk and wipes there, 25N 0.1-9.5% short
   (14 of 15 misses), 25H 1.7-18.8%; Shroud of Sorrow 1179 (352 / 827, 10H
   130) kills after it. Picked r1 (mana), r6 (covers), r8 (heal spread, bites,
   redirects), r10, r11 and r12 (first-vampire Misdirection, decision 89); r13
   found the causes above (question 3).
2. Blood Mirror 47 (17 / 30, 10H 57) and her melee 34 (16 / 18): at Berserk,
   but for an opening link lost to a melee (25N 2 pulls, one dead at 0:06).
   Picked r1, r4, r9, r13 (opening walk).
3. Swarming Shadows 25H 13 (11 pulls, 3:54-3:56, 10H 32): at the second fear
   the 3:50 carrier's fresh trail runs where feared players at air nodes flee
   to, the lane band. Picked r2, r4, r5 (partial), r12 (walk back).
4. Twilight Bloodbolt 8 / 19, Bloodbolt Splash 3 / 13 (9 pulls, median 4:31).
5. Singles: Delirious Slash 25H 4, Vampiric Bite 25H 2, Pact 25H 1.
6. Crimson Hall trash (iccn10): pets walked out of the bowl from 14 s.

**`--guide` misses on these builds** (r13 reader): first vampire 5 (25N A 1;
25H A 1, B 1, C 2), every one the threat case of question 1: picked r10-r12
and present a fourth window, so stuck unless question 1 is answered. Every
other line PASS 60 of 60 (lust and whirl personals n/a in iccn10).

**Fixes in place:**

- r1: opening hold (`bql.hold`), mirror walks beside the tank spot, tank
  stance node, druid Innervate on the driest healer. Works.
- r2: the shadows carrier spends its own fear guard on her walk; Mass Dispel
  takes a feared carrier first. Partial, carried by r3 and r4.
- r3: air nodes held until 3 s after the Whirl aura is gone (works); Fear
  Ward keeper (`bql.wardkeeper`), Tremor Totem per shaman party (decisions 21,
  27; Tremor works).
- r4: the class `fear ward on main tank` blocked (works); the shadow dodge
  keeps a target only on the ground, the mirror within 5 yd of the main tank
  (partial).
- r5, decision 34: the keeper wards, at any fear, the nearest other carrier
  with no guard whose trail outlasts the fear by 0.5 s. Works at the first
  fear and at 25N; partial at 25H.
- r5, decision 35: five melee groups. Partial: a bolt on a still melee
  splashes about 1.5 others (from 2.1-2.2).
- r6: raid covers held for the Whirls (`bql.coversave`). Works.
- r7: the main tank's Divine Shield blocked. Works.
- r8, decisions 44-46: bites to the most damage done the biter reaches
  (`IccBqlDamageScript`), `icc bql heal spread` (`bql.healskip`, partial:
  collisions about unchanged), `icc bql redirect` on the main tank. Work.
- r9, decision 55: mirror healer (`bql.mirrorhealer`), a paladin's beacon on
  the main tank. Works.
- guide: bite hold (`bql.bitehold`), no bite pick on a player immune to
  physical, lust after the last Whirl, Whirl personals with a paladin's
  Divine Shield, saved personal buttons, stand walks detouring round shadows;
  work; the ground hold costs damage (question 3).
- r10, decisions 81 and 114: Pact cover (`bql.pactcover`); Nitro Boosts where
  the walk decides a death. Work: PASS 60 of 60.
- r10, decision 89: first-vampire Misdirection (`bql.firstvampire`); r11
  blocks the hunter's ICC opener redirect. Works: 55 of 60 (0 of 60 before),
  the 5 misses on threat (question 1).
- r11: Whirl personals once the Whirl has ticked (works); Avenging Wrath held
  for a Whirl its bubble would be ready for (partial); Charge blocked aloft
  and the ground bite hold latched off once let go (work).
- r12: the first-vampire hunter latched by Misdirection readiness; a lane
  walk's forced booking cleared at the trail's end or a Frenzy; save and
  Wrath holds count frenzied bots; `icc bql lust hold`. Work: no cooling
  Misdirection planned, walk back, saved buttons and lust PASS every pull.
- r13: a stand walk re-aims at once when its stand moves over 3 yd (`WalkTo`
  lowers its own equal-priority booking); reader walk back counts ticks under
  her fear apart, `--vampires`. Verdict pending.

**Tried and rejected:**

- Ice Block as a carrier guard: it roots the carrier on its own trail.
- Will of the Forsaken as a guard: its fear immunity lasts 100 ms.
- A keeper ward with no trail margin: carriers with 0.04-0.11 s of trail
  left at the first fear spent the second fear's ward.
- A healer hold on topped-up targets for 25H mana: by replay it loses more
  effective healing than it saves.
- Both tanks together over the air phase (the guides): each would take the
  other's bolt splash.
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
Nitro Boosts only where the run decides a death; 135, the enchant fix; 136,
core fixes are the new normal; every mechanic polished until bots do it in
every pull, not some. Done call: 25N 8 of 10 clean per design (met on
`98994c87b`, `6e1e78f04`, `71b843665`, `b377e9b0b`, `6e62e1cd2`, `f1cd37a61`;
missed on `f094c7a60`, `f6aff54e5`, `2ecfc013c`), 25H 8 kills of 10 per
design, then the 10N (passed on `42a171ef9`) and 10H checks (clean kills).

**Open questions:**

1. First vampire by threat (r12): she bites her top threat, the plan picks
   the top damage done at 8 s, and in 13 of 111 pulls on `f6aff54e5`,
   `2ecfc013c` and `f12edcb70` she bit another, always a melee (rogues,
   warriors, a retribution paladin, a cat). Options: (a) plan the eligible
   damage dealer with the most threat on her at 8 s instead (no damage cost;
   the first vampire is then a top, not the top, damage dealer); (b) brake
   every other eligible damage dealer at 95% of the planned player's threat
   until the bite (certain; up to 7 s of their damage); (c) both.
   Recommended: (a), adding (b) only if a window still misses.
2. Bite target waits (r12): a bite target walks on to its stand while its
   biter chases it (iccn26 on `f6aff54e5`: a 6.8 s chase, the Frenzy ending
   3.7 yd short, a mind control). Option: a player handed to a frenzied bot,
   not held, over 3 yd off, pauses its stand walk until bitten or handed on;
   dodges, the Pact and shadows still win. Recommended: yes, at every
   difficulty.
3. Ground bite hold (r13): the guide's ground hold (`bql.bitehold` `2`)
   keeps the 1:15 pair from biting until its next Frenzy misses the first
   air spread. It costs about 2% of her health by Berserk (above), and 7 of
   18 25N pulls at Berserk missed by 2% or less. What it buys: at the first
   Whirl, splash hits on bite pairs fell from 53 (25N, 4 pair deaths) and 77
   (25H, 11) on `041dcf02a` to 20 (0) and 17 (1), though the air hold came
   with it. Options: (a) keep it; (b) drop it at every difficulty, keeping
   the air hold; (c) drop it at 25N only. Recommended: (b), judged by
   `--vampires` waves at 2:15-2:17 and `--whirl` pair splashes; (c) if 25H
   loses pairs at the first Whirl.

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

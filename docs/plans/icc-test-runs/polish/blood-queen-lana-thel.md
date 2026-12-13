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
Sorrow ticks every 2 s on the whole raid (25H 4889, about 30% resisted), its
healers dry at 2:10-4:50. Air phase at 2:07, then 100 s after she reaches the
centre (her walk 2.6-3.7 s, Incite Terror at its end, Bloodbolt Whirl about
7 s later: 3 ticks 2 s apart, each bolt landing about 850 ms after its tick,
the last up to 2.5 s after the channel; she lands about 11.8 s after the
cast). Whirls at 25 at 2:17 and 3:59-4:00 (under the 2 min cooldown of Aura
Mastery, Divine Sacrifice and Anti-Magic Zone), at 10 at 2:14 and 4:17; a
third after Berserk. Pacts at 0:20, then every 30 s, 2:34 after the first
landing. On 25-man the last Swarming Shadows warning (about 2 s) comes
7.9-9.9 s before the first fear and 1.6-3.1 s before the second; its shadows
38163 live 80 s, so a lane's near arc stays fouled by older trails. Incite
Terror's flee runs a victim under 28 yd from her outward, one 28-43 yd off a
random 9-18 yd. Each air phase stalls her health about 20 s (~4%). Her first
bite at 0:15 takes her top threat but her victim, the mirror and vampires,
and walks her to that player: before it she stands about 5 yd from the tank
spot on the dais, after it she stays put while the main tank is in reach, on
the ramp spot only if the bitten player stood behind her toward the centre;
melee group spots hang off that latch. Bot bites go to the most damage done
(r8), which counts pets and the 4-6 s an opener redirect hands the main tank.
Essence lasts 60 s at 25 (75 s at 10), Frenzied Bloodthirst 10 s at 25 (15 s
at 10). Berserk at 5:30. Boss health ×1.3 on this server. Twilight Bloodbolt
(4 at 25, 2 at 10) splashes 6 yd, never its own target. The movement gate
refuses a move of equal priority until the last one's time runs out.

**Why 25N meets Berserk** (r13). Median 25N kill 5:17 on `041dcf02a`, 5:24
`f1cd37a61`, 5:30 `f094c7a60`, 5:32 `2ecfc013c`. Causes: five healers for
four (decision 61), about 5%; the guide's ground bite hold (`98d455c39`,
dropped r15, decision 160), about 2%; the upstream core fixes (decision 136),
1-2%. On `852104884` 28 of 30 25N pulls still killed her, the 2 wipes 0.4%
and 0.8% short.

**Compositions on `852104884`** (r14 code): 25N clean A 8, B 10, C 9 of 10,
28 kills of 30; A's wipes iccn1 and iccn16 at Berserk (0.4%, 0.8%), C's
iccn15 a 5:35 kill with 12 deaths. 25H 1 kill of 30 (icch6 C, 5:37, 29
deaths), the rest wipes at Berserk; closest A 1.5% (icch10), B 1.6% (icch14),
medians A 5.1%, B 5.5%. No 10-man jobs: 10N check passed on `42a171ef9`; 10H
0 of 30 on `6e62e1cd2`.

**Open failures, ranked** by pulls missed (deaths on `852104884`, 25N / 25H;
10H on `6e62e1cd2`):

1. Melee splash, 51 of 60 pulls with melee groups short of spots: her
   dais-side latch after the first bite (question 4); trails 8-13.5 yd from
   her (63 lane walks). Bloodbolt Splash 25H 21 (10 pulls, median 5:12; from
   37, median 2:34), Twilight Bloodbolt 17 + 4 at the Whirls.
2. Carriers walking 0.5 s or more after the warning: 135 of 557, 127 held by
   a cast in progress. Broken at the warning r15.
3. Damage: wipes at Berserk; Shroud of Sorrow 67 / 815 (10H 130) after it.
   Picked r1, r6, r8, r10-r13, r15 (ground hold dropped).
4. Swarming Shadows 25N 2, 25H 4 (10H 32), and Shroud-credited deaths at the
   second fear in about 7 25H pulls: feared players flee into the 3:50
   carrier's trail. Picked r2, r4, r5, r12.
5. Blood Mirror 4 / 35 (27 pulls) and her melee 2 / 15: at Berserk.
6. `--guide`: first vampire 3 (A), walk back 1 (iccn20 B: a stand walk with
   its detour blocked, through a dense field), saved buttons 1 (iccn8 B,
   reader). Singles: Delirious Slash 25H 1, Vampiric Bite 25H 1.

**`--guide` on `852104884`:** first vampire FAIL 3 (iccn1, iccn7, icch22,
all A), saved buttons FAIL 1 (iccn8 B, a reader miss), walk back FAIL 1
(iccn20 B); every other line PASS 60 of 60, bite hold included.

**Fixes in place:**

- r1: opening hold (`bql.hold`), mirror walks beside the tank spot, tank
  stance node, druid Innervate on the driest healer. Works.
- r2-r5: carrier spends its own fear guard; Mass Dispel takes a feared
  carrier first; air nodes held 3 s past the Whirl; Fear Ward keeper
  (decisions 21, 34) and Tremor per shaman party (27); class `fear ward on
  main tank` blocked; dodges keep a target on the ground only. Work, the
  keeper partial at 25H.
- r5, decision 35: five melee groups. Partial (melee bolts splash 0.9-1.6
  others; groups short of spots at her dais latch).
- r6: raid covers held for the Whirls (`bql.coversave`). Works.
- r7: the main tank's Divine Shield blocked. Works.
- r8, decisions 44-46: bites to the most damage done, `icc bql heal spread`
  (partial), `icc bql redirect` on the main tank. Work.
- r9, decision 55: mirror healer, a paladin's beacon on the main tank. Works.
- guide: air bite hold, no bite on an immune player, lust after the last
  Whirl, Whirl personals, saved buttons, stand walks detouring round shadows.
  Work.
- r10, decisions 81, 114: Pact cover, Nitro Boosts. Work.
- r10-r12, decision 89: first-vampire Misdirection, the hunter latched by
  readiness, its opener redirect blocked. Works.
- r11-r12: Whirl personals once ticked, Wrath and save holds, Charge blocked
  aloft, lane bookings cleared at a trail's end, `icc bql lust hold`. Work.
- r13: a stand walk re-aims at once when its stand moves over 3 yd. Works.
- r14, decision 155: the first vampire planned on threat. Partial: 57 of 60
  (misses A, two of them the Misdirecting hunter itself).
- r14, decision 156: a bite target pauses its stand walk (`bql.bitewait`).
  Works: bite hold 60 of 60.
- r14: lane entries weigh every clear point, the trail actually laid and a
  40 yd cost for trailing within 8 yd of her. Works: walks past her 30 to 2.
- r15, decision 155: the others braked at 95% of the planned first
  vampire's threat until under 90%. Verdict pending.
- r15, decision 160: ground bite hold dropped, air hold kept. Verdict
  pending.
- r15: a carrier's cast broken from its warning on (`BreakCarrierCasts`).
  Verdict pending.

**Tried and rejected:**

- Ice Block or Will of the Forsaken as a carrier guard (roots it on its
  trail; 100 ms immunity).
- A keeper ward with no trail margin: carriers with 0.04-0.11 s of trail
  left spent the second fear's ward.
- A healer hold on topped-up targets for 25H mana: loses more healing than
  it saves.
- Both tanks together over the air phase: each takes the other's splash.
- A Beacon of Light per tank: no design has two holy paladins.
- The video sheet's spread rings, Pact marker, class bite order and
  clock-timed cover stagger: held by the lattice, Pact spot, damage ranking
  and predicted hit.
- Lane entries barred when their trail passes her: 58-67 yd walks across the
  room's centre (r14 replay).
- Every lane entry weighed without the cost for trailing past her: more such
  walks in the r14 replay (79 within 8 yd of her, from 56).
- The guide's ground bite hold: about 2% of her health by Berserk for fewer
  bite-pair splashes at the first Whirl (decision 160).

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks; 61, five healers at 25, two at 10; 8's druids
Innervate healers; 21 and 34, one priest keeps its Fear Ward for the first
unwarded carrier at any fear; 27, Tremor Totem per shaman party; 30, a change
runs at every difficulty unless its mechanic is heroic-only or a window shows
normal loses by it; 35, five melee groups; 40, 25H target 8 kills of 10 per
design, deaths not counted; 44, a bite to the most damage done the biter
reaches; 45, heal spread at her fight only; 46 and 89, Misdirection and
Tricks on the main tank, one hunter's first on the planned first vampire; 55,
one direct healer puts the mirror first; 62, the video guide folded in; 81,
Pact covers; 114, Nitro Boosts where the run decides a death; 135, the
enchant fix; 136, core fixes are the new normal; 155, the first vampire is
the eligible damage dealer with the most threat on her at 8 s, a 95% brake
if a window still misses; 156, a bite target not held for and over 3 yd off
pauses its stand walk; 160, no ground bite hold at any difficulty, the air
hold kept; every mechanic polished until bots do it in every pull. Done
call: 25N 8 of 10 clean per design (met on `98994c87b`, `6e1e78f04`,
`71b843665`, `b377e9b0b`, `6e62e1cd2`, `f1cd37a61`, `852104884`; missed on
`f094c7a60`, `f6aff54e5`, `2ecfc013c`, `5d8570dba`), 25H 8 kills of 10 per
design, then the 10N (passed on `42a171ef9`) and 10H checks.

**Open questions:**

1. to 3. Answered as plan decisions 155, 156 and 160, built r14-r15.
4. Where the first vampire stands (r15). Her first bite walks her to the
   bitten player and she latches there. Only when that player stood directly
   behind her toward the centre did she end on the ramp spot (7 of 60 pulls
   on `852104884`); otherwise she stayed on a dais side, where group spots
   fail her height or the room and the groups pile onto shared spots. Until
   the first air phase a melee bolt splashed 0.70 others on the ramp latch
   (76 bolts, none hitting 4) and 1.74 on a side latch (608 bolts, 59
   hitting 4 or more). Options: (a) from 8 s the planned first vampire
   stands on group 1's spot, behind her toward the centre, so the bite pulls
   her onto the ramp spot, and the first vampire is planned at 10-man too
   (no Misdirection there); (b) move the tank spot off the dais onto the
   bowl floor, so any latch keeps room for the groups; (c) leave it.
   Recommended: (a), judged by `--splash` before 2:07 and `bql.groupspot`
   `shared` falling. Answered: plan decision 189, (a).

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

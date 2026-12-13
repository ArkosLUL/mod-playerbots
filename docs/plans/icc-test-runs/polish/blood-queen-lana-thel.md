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
random 9-18 yd. Each air phase stalls her health about 20 s (~4%). Before
her first bite at 0:15 she stands about 5 yd from the tank spot on the dais;
the bite takes her top threat but her victim, the mirror and vampires, and
charges her to that player (effect 96); out of the main tank's reach there
she walks back to 9.2 yd short of it. Only a player 7.5 yd directly behind
her toward the centre ends her on the ramp spot; bitten 5.7-6.2 yd behind,
she never moves; elsewhere she latches on a dais side. Melee group spots
hang off that latch. Bot bites go to the most damage done (r8), which counts
pets and the 4-6 s an opener redirect hands the main tank. Essence lasts
60 s at 25 (75 s at 10), Frenzied Bloodthirst 10 s at 25 (15 s at 10): the
1:15 pair's next Frenzy falls in the first air spread with too little left
to wait it out. Berserk at 5:30. Boss health ×1.3 on this server. Twilight
Bloodbolt (4 at 25, 2 at 10) splashes 6 yd, never its own target. A hunter's
shots fail within about 15 yd of her centre. The movement gate refuses a
move of equal priority until the last one's time runs out.

**Why 25N meets Berserk** (r13). Median 25N kill 5:17 on `041dcf02a`, 5:24
`f1cd37a61`, 5:30 `f094c7a60`, 5:32 `2ecfc013c`. Causes: five healers for
four (decision 61), about 5%; the ground bite hold, about 2% (dropped r15,
decision 160: her 5:00 health 1.2-3.7% lower in every 25N composition); the
upstream core fixes (decision 136), 1-2%.

**Compositions on `347e9b710`** (r15 code): 25N clean A 8, B 8, C 10 of 10,
26 kills of 30; the wipes iccn16, iccn19 (A), iccn5, iccn29 (B) at Berserk,
0.8-2.7% short. 25H 0 kills of 30, all wipes at Berserk; closest A 1.3%
(icch25), B 1.9%, C 1.5%, medians A 8.9%, B 7.1%, C 4.5%. No 10-man jobs:
10N check passed on `42a171ef9`; 10H 0 of 30 on `6e62e1cd2`.

**Open failures, ranked** by pulls missed (deaths on `347e9b710`, 25N / 25H;
10H on `6e62e1cd2`):

1. Melee splash: her dais-side latch after the first bite in 53 of 60 pulls,
   melee groups short of spots (decision 189, built r16); trails 8-13.5 yd
   from her. Bloodbolt Splash 4 / 21 (12 pulls, median 4:17, earliest 1:15),
   Twilight Bloodbolt 2 / 19 + 3 at the Whirls.
2. Damage: wipes at Berserk; Shroud of Sorrow 94 / 745 (10H 130) after it.
   Picked r1, r6, r8, r10-r13, r15.
3. Swarming Shadows 1 / 14 (13 pulls, median 3:56; 10H 32), and Shroud
   deaths at the second fear: feared players flee into the 3:50 carrier's
   trail. Picked r2, r4, r5, r12.
4. Blood Mirror 6 / 57 (27 pulls), her melee 6 / 42 (20), Delirious Slash
   25H 11 (8, median 5:21), Vampiric Bite 25H 8 (6, median 5:29): at Berserk.
5. `--guide` first vampire 3 (icch14, icch20 B, icch24 C): fixed r16.
6. Carriers walking 0.5 s or more after the warning: 47 of 551, 7 of the 9
   at 1 s or more frenzied and biting first (by design), 2 at Berserk.

**`--guide` on `347e9b710`** (r16 reader): first vampire FAIL 3; every other
line PASS 60 of 60, bite timing too (the r15 reader failed 54: it counted
the 1:15 pair's forced bites as early).

**Fixes in place:**

- r1: opening hold (`bql.hold`), mirror walks beside the tank spot, tank
  stance node, druid Innervate on the driest healer. Works.
- r2-r5: carrier spends its own fear guard; Mass Dispel takes a feared
  carrier first; air nodes held 3 s past the Whirl; Fear Ward keeper
  (decisions 21, 34) and Tremor per shaman party (27); class `fear ward on
  main tank` blocked; dodges keep a target on the ground only. Work, the
  keeper partial at 25H.
- r5, decision 35: five melee groups. Partial (her dais-side latch).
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
- r14, decision 156: a bite target pauses its stand walk (`bql.bitewait`).
  Works.
- r14: lane entries weigh every clear point, the trail actually laid and a
  40 yd cost for trailing within 8 yd of her. Works.
- r14-r15, decision 155: the first vampire planned on threat, the others
  braked at 95% of its threat. Partial: 57 of 60.
- r15, decision 160: ground bite hold dropped. Works: 5:00 health lower in
  all six compositions.
- r15: a carrier's cast broken from its warning (`BreakCarrierCasts`).
  Works: 47 late of 551, from 135 of 557.
- r15: probe `bql.groupspot`. Melee bolts on `own` splash 1.20 / 1.08,
  on `shared` 3.64 / 2.96.
- r16, decision 189: the planned first vampire stands 7.5 yd behind her
  latch (a hunter 17), planned at 10-man too, and holds its threat drops.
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
the eligible damage dealer with the most threat on her at 8 s, the others
braked at 95% of it; 156, a bite target not held for and over 3 yd off
pauses its stand walk; 160, no ground bite hold at any difficulty, the air
hold kept; 189, from 8 s the planned first vampire stands on group 1's spot,
behind her toward the centre, planned at 10-man too; every mechanic polished
until bots do it in every pull. Done call: 25N 8 of 10 clean per design (met
on `98994c87b`, `6e1e78f04`, `71b843665`, `b377e9b0b`, `6e62e1cd2`,
`f1cd37a61`, `852104884`, `347e9b710`; missed on `f094c7a60`, `f6aff54e5`,
`2ecfc013c`, `5d8570dba`), 25H 8 kills of 10 per design, then the 10N
(passed on `42a171ef9`) and 10H checks.

**Open questions:** none. 1 to 4 answered as plan decisions 155, 156, 160
and 189, built r14-r16.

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

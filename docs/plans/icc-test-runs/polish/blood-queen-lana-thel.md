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
cast and runs to her top threat). Whirls at 25 at 2:17 and 3:59-4:00 (under
the 2 min cooldown of Aura Mastery, Divine Sacrifice and Anti-Magic Zone), at
10 at 2:14 and 4:17; a third after Berserk. Pacts at 0:20, then every 30 s,
2:34 after the first landing. On 25-man the last Swarming Shadows warning
(about 2 s) comes 7.9-9.9 s before the first fear and 1.6-3.1 s before the
second; its shadows 38163 live 80 s, so a lane's near arc stays fouled by
older trails, and a 3:50 trail from a dais node to a lane end can pass
4.7-5.7 yd from the tank spot. Incite Terror's flee runs a victim under 28 yd
from her outward, one 28-43 yd off a random 9-18 yd. Each air phase stalls
her health about 20 s (~4%). Before her first bite at 0:15 she latches at x
4621.6-4625.7, now and then 3 yd east of the tank spot (4 of 60 on
`347e9b710`); the bite takes her top threat but her victim, the mirror and
vampires, and charges her to that player (effect 96); out of the main tank's
reach there she walks back to 9.2 yd short of it. A bite 4.0-8.7 yd toward
the centre from her, or a hunter's at 17, ends her on the ramp spot (58 of
60 on `ab30657c7`); one off that line leaves her on a dais side, melee
groups short of spots. Melee group spots hang off that latch. The brakes
hold casts, not DoTs already ticking or a running Misdirection (35079). Bot
bites go to the most damage done (r8), which counts pets and the 4-6 s an
opener redirect hands the main tank. Essence lasts 60 s at 25 (75 s at 10),
Frenzied Bloodthirst 10 s at 25 (15 s at 10): the 1:15 pair's next Frenzy
falls in the first air spread with too little left to wait it out. Berserk
at 5:30. Boss health ×1.3 on this server. Twilight Bloodbolt (4 at 25, 2 at
10) splashes 6 yd, never its own target. A hunter's shots fail within about
15 yd of her centre. The movement gate refuses a move of equal priority
until the last one's time runs out.

**Why 25N meets Berserk** (r13). Median 25N kill 5:17 on `041dcf02a`, 5:24
`f1cd37a61`, 5:30 `f094c7a60`, 5:32 `2ecfc013c`. Causes: five healers for
four (decision 61), about 5%; the ground bite hold, about 2% (dropped r15,
decision 160: her 5:00 health 1.2-3.7% lower in every 25N composition); the
upstream core fixes (decision 136), 1-2%.

**Compositions on `ab30657c7`** (r16 code): 25N clean A 10, B 10, C 9 of 10,
29 kills of 30; the wipe iccn27 (C) at Berserk, 0.2% short. 25H 0 kills of
30, all wipes at Berserk but icch14 (B: 8 deaths at the 3:59 Whirl, wiped at
4:36 with her at 38%); closest A 0.7% (icch10), B 1.9%, C 0.9%, medians A
7.8%, B 6.2%, C 5.5%. Her 5:00 health as on `347e9b710`. No 10-man jobs: 10N
check passed on `42a171ef9`; 10H 0 of 30 on `6e62e1cd2`.

**Open failures, ranked** by pulls missed (deaths on `ab30657c7`, 25N / 25H;
10H on `6e62e1cd2`):

1. Damage: wipes at Berserk; Shroud of Sorrow 27 / 815 (10H 130) after it.
   Picked r1, r6, r8, r10-r13, r15. Stuck.
2. Blood Mirror 0 / 33 (26 pulls), her melee 1 / 14 (10), Delirious Slash
   1 / 4, Vampiric Bite 25H 7 (5): at Berserk. The mirror lost at the 4:11
   landing to a fouled tank spot in iccn14 and icch20 (B): fixed r17.
3. Melee splash: her latch off the ramp spot in 2 of 60 (icch24 C fixed
   r17; iccn16 A the first-vampire miss); trails 8-13.5 yd from her.
   Bloodbolt Splash 0 / 17 (10 pulls), Twilight Bloodbolt 1 / 10 (7) + 7 at
   the Whirls (3). Ramp latch picked r16, r17.
4. Swarming Shadows 1 / 17 (11 pulls, median 3:54; 10H 32), and Shroud
   deaths at the second fear: feared players flee into the 3:50 carrier's
   trail. Picked r2, r4, r5, r12. Stuck.
5. `--guide` first vampire 2 (iccn16 A, icch2 B), both on threat already
   running. Changed r10-r16 (3 misses on `347e9b710`). Stuck: question 1.
6. `--guide` walk back 1 (iccn12 C). Changed in the guide round, r12, r13;
   one pull on `852104884`, none on `347e9b710`. Stuck: question 2.
7. Carriers walking 0.5 s or more after the warning: 35 of 542, the 8 at
   1 s or more mostly frenzied and biting first in the 3:16-3:19 and 4:19
   waves (by design); 2 lane walks past her.

**`--guide` on `ab30657c7`**: first vampire FAIL 2, walk back FAIL 1; every
other line PASS 60 of 60 (lust n/a in icch14, wiped before it).

**Fixes in place:**

- r1: opening hold (`bql.hold`), mirror walks beside the tank spot, tank
  stance node, druid Innervate on the driest healer. Works.
- r2-r5: carrier spends its own fear guard; Mass Dispel takes a feared
  carrier first; air nodes held 3 s past the Whirl; Fear Ward keeper
  (decisions 21, 34) and Tremor per shaman party (27); class `fear ward on
  main tank` blocked; dodges keep a target on the ground only. Work, the
  keeper partial at 25H.
- r5, decision 35: five melee groups. Works with her on the ramp spot.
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
  braked at 95% of its threat. Partial: 58 of 60.
- r15, decision 160: ground bite hold dropped. Works: 5:00 health lower in
  all six compositions.
- r15: a carrier's cast broken from its warning (`BreakCarrierCasts`).
  Works: 35 late of 542, from 135 of 557.
- r15: probe `bql.groupspot`. Melee bolts on `own` splash 0.97 / 1.00, on
  `shared` 2.38 / 2.71 on `ab30657c7`.
- r16, decision 189: the planned first vampire stands behind her toward the
  centre (a hunter 17 yd), planned at 10-man too, and holds its threat drops.
  Works: her ramp stop 58 of 60, from 7.
- r17: that spot runs on her line to the room centre, 12.5 yd or more off
  the tank spot. Verdict pending.
- r17: the main tank's stand keeps it and the mirror's spot 5.25 yd off
  shadows, shifting 2-6 yd along y (`bql.tankstand`); `--landings`. Verdict
  pending.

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
`f1cd37a61`, `852104884`, `347e9b710`, `ab30657c7`; missed on `f094c7a60`,
`f6aff54e5`, `2ecfc013c`, `5d8570dba`), 25H 8 kills of 10 per design, then
the 10N (passed on `42a171ef9`) and 10H checks.

**Open questions:**

1. Waive the stuck rule for `first vampire` in decision 177's form? Each
   round's fix held for its own cause (no Mirror Image or Army of the Dead
   miss on `ab30657c7`, the hunter at 17 yd bitten on the ramp); the two
   left are threat already running past the brake. Next levers: the
   Misdirecting hunter holds its shots while its transfer runs onto a
   holder-braked planned player; a lower brake for DoT classes.
   Recommendation: yes, each cause cost one pull of 60.
2. Waive it for `walk back` in the same form? One pull a window, each a new
   cause (a blocked detour on `852104884`, a lane re-plan at her centre walk
   on `ab30657c7`). Recommendation: yes.

Answered: questions 1 and 2 plan decision 198 (yes to both).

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

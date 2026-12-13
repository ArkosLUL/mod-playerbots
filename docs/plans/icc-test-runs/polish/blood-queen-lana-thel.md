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
and C protection paladin, B warrior. In the opening she stops at the room
centre about 4 s in, then the main tank drags her 35 yd east to the tank spot
by about 8 s. An immune victim loses her (core threat suppression), so the
main tank's Divine Shield is blocked (r7). Shroud of Sorrow ticks every 2 s
on the whole raid (25H 4889, about 30% resisted), its healers dry at
2:10-4:50. Air phase at 2:07, then 100 s after she reaches the centre (her
walk 2.6-3.7 s, Incite Terror at its end, Bloodbolt Whirl about 7 s later: 3
ticks 2 s apart, each bolt landing about 850 ms after its tick, the last up to
2.5 s after the channel; she lands about 11.8 s after the cast and runs to her
top threat). Whirls at 25 at 2:17 and 3:59-4:00 (under the 2 min cooldown of
Aura Mastery, Divine Sacrifice and Anti-Magic Zone), at 10 at 2:14 and 4:17;
a third after Berserk. Pacts at 0:20, then every 30 s, 2:34 after the first
landing. On 25-man the last Swarming Shadows warning (about 2 s) comes
7.9-9.9 s before the first fear and 1.6-3.1 s before the second; its shadows
38163 live 80 s, so a lane's near arc stays fouled by older trails, the 2:00
trail can end boxed between the 1:30 trail and the wall, and a 3:50 trail
from a dais node to a lane end can pass 4.7-5.7 yd from the tank spot. Incite
Terror's flee runs a victim under 28 yd from her outward, one 28-43 yd off a
random 9-18 yd. Each air phase stalls her health about 20 s (~4%). Before her
first bite at 0:15 she latches at x 4621.6-4625.7, now and then 3 yd east of
the tank spot, and steps off the latch now and then; the bite takes her top
threat but her victim, the mirror and vampires, and charges her to that
player (effect 96); out of the main tank's reach there she walks back to 9.2
yd short of it. A bite 4.0-8.7 yd toward the centre from her, or a hunter's at
17, ends her on the ramp spot (57 of 60 on `eb505e4c1`); one off that line
leaves her on a dais side, melee groups short of spots. Melee group spots hang
off that latch. The brakes hold casts, not DoTs already ticking or a running
Misdirection (35079, which lands the hunter's threat on its target). Bot bites
go to the most damage done (r8), which counts pets and the 4-6 s an opener
redirect hands the main tank. Essence lasts 60 s at 25 (75 s at 10),
Frenzied Bloodthirst 10 s at 25 (15 s at 10): the 1:15 pair's next Frenzy
falls in the first air spread with too little left to wait it out. Berserk at
5:30. Boss health ×1.3 on this server. Twilight Bloodbolt (4 at 25, 2 at 10)
splashes 6 yd, never its own target. A hunter's shots fail within about 15 yd
of her centre. The movement gate refuses a move of equal priority until the
last one's time runs out; a walk ends past a reach checked between AI ticks.

**Why 25N meets Berserk** (r13). Median 25N kill 5:17 on `041dcf02a`, 5:24
`f1cd37a61`, 5:30 `f094c7a60`, 5:32 `2ecfc013c`. Causes: five healers for
four (decision 61), about 5%; the ground bite hold, about 2% (dropped r15,
decision 160: her 5:00 health 1.2-3.7% lower in every 25N composition); the
upstream core fixes (decision 136), 1-2%.

**Compositions on `eb505e4c1`** (r17 code): 25N clean A 7, B 9, C 10, 27
kills of 30; misses iccn7 A and iccn22 A wipes at 0.2% and 1%, iccn16 A a kill
with 19 deaths, iccn5 B a wipe at 0.4% after the mirror died at 0:11. 25H 2
kills of 30 (icch25 A, icch6 C, 28 deaths each), every wipe at Berserk;
closest B and C 1.6% (icch11, icch21). Her 5:00 health within noise of
`ab30657c7`. No 10-man jobs: 10N check passed on `42a171ef9`; 10H 0 of 30 on
`6e62e1cd2`.

**Open failures, ranked** by pulls missed (deaths on `eb505e4c1`, 25N / 25H;
10H on `6e62e1cd2`):

1. Damage: wipes at Berserk; Shroud of Sorrow 91 / 795 (10H 130) after it.
   Picked r1, r6, r8, r10-r13, r15. Stuck.
2. Blood Mirror 6 / 34 (26 pulls), her melee 5 / 18 (12), Delirious Slash
   25H 4, Vampiric Bite 25H 6 (5): at Berserk, but for an opening mirror death
   (iccn5 B) and a biter taking the link off the mirror (icch16 A), both
   fixed r18; the mirror healer out of reach in the opening in all 60 pulls
   (fixed r18).
3. Melee splash: her latch off the ramp spot in 3 of 60 (iccn5 B after the
   mirror's death, iccn22 A a healer bitten, icch22 A 3.5 yd); trails
   8-13.5 yd from her. Bloodbolt Splash 1 / 10 (6 pulls), Twilight Bloodbolt
   3 / 24 (12) + 9 at the Whirls (6). Ramp latch picked r16, r17.
4. Swarming Shadows 1 / 10 (median 3:56; 10H 32), and Shroud
   deaths at the second fear: feared players flee into the 3:50 carrier's
   trail. Picked r2, r4, r5, r12. Stuck.
5. `--guide` first vampire 2 (iccn22 A: Misdirecting hunter braked, fixed
   r18; icch16 A: a DK beside the planned one, harmless). Stuck rule waived
   (decision 198).
6. `--guide` walk back 1 (icch30 C: the 2:00 carrier boxed, no exit crossing
   no shadow; no fix yet). Stuck rule waived (decision 198).
7. Carriers walking 0.5 s or more after the warning: 49 of 551, the 10 at
   1 s or more all in the 3:19 wave; 3 lane walks past her.

**`--guide` on `eb505e4c1`**: first vampire FAIL 2, walk back FAIL 1, nitro
FAIL 1 and saved buttons FAIL 1 (both reader misses, fixed r18); every other
line PASS 60 of 60 (bite hold n/a in 58).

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
- r9, decision 55: mirror healer, a paladin's beacon on the main tank. Works
  but in the opening (r18).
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
- r15, decision 160: ground bite hold dropped. Works.
- r15: a carrier's cast broken from its warning (`BreakCarrierCasts`).
  Works: 49 late of 551, from 135 of 557.
- r15: probe `bql.groupspot`. Melee bolts on `own` splash about 1.0, on
  `shared` 2.4-2.7.
- r16, decision 189: the planned first vampire stands behind her toward the
  centre (a hunter 17 yd), planned at 10-man too, and holds its threat drops.
  Works.
- r17: that spot runs on her line to the room centre, 12.5 yd or more off
  the tank spot. Works: her ramp stop 57 of 60, both east latches included.
- r17: the main tank's stand keeps it and the mirror's spot 5.25 yd off
  shadows, shifting 2-6 yd along y (`bql.tankstand`); `--landings`. Holds:
  never `fouled`, one shift (after Berserk), no main tank leap at a landing.
- r18: healer nodes measure from the main tank's held stand. Verdict
  pending.
- r18: the planned first vampire keeps its spot while she stands off her
  latch. Verdict pending.
- r18: the Misdirecting first-vampire hunter, while 34477 or 35079 is up,
  braked on the planned player's share of the holder's threat, not on its
  own share of the planned player's. Verdict pending.
- r18: a bite walk aims 2 yd past a target within 5 yd of her victim, away
  from the victim. Verdict pending.
- r18 reader: `--mirrorheal` opening reach; `nitro` keeper at the pull's
  end; `saved buttons` skips a button cast again at that Whirl.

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
- For the boxed 2:00 carrier (r18 replay of icch30): a dodge that refuses a
  path through shadows (every exit but through them lay in the wall); Mass
  Dispel ranking a feared player in shadows (both priests 37-41 yd off).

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
behind her toward the centre, planned at 10-man too; 198, the stuck rule
waived for `first vampire` and `walk back` while each round's fix holds for
its own cause, the rounds stopping once one fails (decision 177's form);
every mechanic polished until bots do it in every pull. Done call: 25N 8 of
10 clean per design (met on `98994c87b`, `6e1e78f04`, `71b843665`,
`b377e9b0b`, `6e62e1cd2`, `f1cd37a61`, `852104884`, `347e9b710`,
`ab30657c7`; missed on `f094c7a60`, `f6aff54e5`, `2ecfc013c`, `5d8570dba`,
`eb505e4c1`), 25H 8 kills of 10 per design, then the 10N (passed on
`42a171ef9`) and 10H checks.

**Open questions:** none.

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

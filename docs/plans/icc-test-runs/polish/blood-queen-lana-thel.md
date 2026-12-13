# Polish log: Blood-Queen Lana'thel (25N, 25H)

Trace slug `blood-queen-lana-thel`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-queen`: the lower spire and the council set done, the
princes and the intro NPC despawned (an evading prince would undo the council's
kill); dropped in her bowl at (4575, 2769, 400.14); DC engages her on the main
tank; she respawns 20 s after a wipe; the ICC zone buff is off but at 25H,
where from `72e8bfe59` every member and pet carries 30% (decision 205). Comps:
25 2 tanks, 5 healers (decision 61); 10 2 tanks, 2 healers. Reader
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
fight, so a walker crossing the main tank takes it; at 25H one mirrored hit
takes 40-50% of a bear's health. Main tanks: A and C protection paladin, B
warrior. In the opening she stops at the room centre about 4 s in, then the
main tank drags her 35 yd east to the tank spot by about 8 s. An immune
victim loses her (core threat suppression). Shroud of Sorrow ticks every 2 s
on the whole raid (25H 4889, about 30% resisted), its healers dry at
2:10-4:50. Air phase at 2:07,
then 100 s after she reaches the centre (her walk 2.6-3.7 s, Incite Terror at
its end, Bloodbolt Whirl about 7 s later: 3 ticks 2 s apart, each bolt
landing about 850 ms after its tick, the last up to 2.5 s after the channel;
she lands about 11.8 s after the cast and runs to her top threat). Whirls at
25 at 2:17 and 3:59-4:00 (under the 2 min cooldown of Aura Mastery, Divine
Sacrifice and Anti-Magic Zone), at 10 at 2:14 and 4:17; a third after
Berserk. Pacts at 0:20, then every 30 s, 2:34 after the first landing. On
25-man the last Swarming Shadows warning (about 2 s) comes 7.9-9.9 s before
the first fear and 1.6-3.1 s before the second; its shadows 38163 live 80 s,
so a lane's near arc stays fouled by older trails, the 2:00 trail can end
boxed between the 1:30 trail and the wall, 0.1-1.9 s before the fear with
its carrier in its own last shadow, and a 3:50 trail from a dais node can
pass 4.7-5.7 yd from the tank spot. Incite Terror's flee runs a victim under
28 yd from her outward, one 28-43 yd off a random 9-18 yd. Each air phase
stalls her health about 20 s (~4%). Before her first bite at 15 s she
latches at x 4621.6-4625.7, at times 3 yd east of the tank spot, and at
times steps off it; melee group spots hang off that latch. The bite
takes her top threat but her victim, the mirror and vampires, and charges
her to that player (effect 96); out of the main tank's reach there she
walks back to 9.2 yd short of it. A bite 4.0-8.7 yd toward the centre from
her, or a hunter's at 17, ends her on the ramp spot; one off that line
leaves her on a dais side, melee groups short of spots. The brakes hold
casts, not DoTs or shots under way, a running Misdirection (35079 lands the
hunter's threat on its target) or Bladestorm's 6 s. The first-vampire
hunter Misdirects at 8.1-10.4 s, its 4 s transfer ending 12.6-15.7 s; its
own shots can burst 29k in 0.4 s. Bot bites go to the most damage done
(r8), pets and an opener redirect's 4-6 s counted. Essence lasts 60 s at 25
(75 s at 10), Frenzy 10 s at 25 (15 s at 10): the 1:15 pair's next Frenzy
falls in the first air spread with too little left to wait it out. Berserk
at 5:30. Boss health ×1.3 on this server. Twilight Bloodbolt (4 at 25, 2 at
10) splashes 6 yd, never its own target. A hunter's shots fail within about
15 yd of her centre. The movement gate refuses a move of equal priority
until the last one's time runs out; a walk ends past a reach checked
between AI ticks.

**Why 25N meets Berserk** (r13). Median 25N kill 5:17-5:32 from `041dcf02a`,
5:21 on `72e8bfe59`. Causes:
five healers for four (decision 61), about 5%; the ground bite hold, about 2%
(dropped r15, decision 160: her 5:00 health 1.2-3.7% lower in every 25N
composition); the upstream core fixes (decision 136), 1-2%.

**Compositions on `72e8bfe59`** (r18 code): 25N clean A 8, B 10, C 10, 28
kills of 30; misses iccn4 A and iccn16 A, wipes at Berserk at 0.5% and 1.6%.
Her 25N 5:00 health A 13.1%, B 11.7, C 11.4 (13.4, 12.7, 11.0 before). 25H
30 clean kills of 30 (4:41-5:08), the first with the buff. No 10-man jobs:
10N passed on `42a171ef9`; 10H 0 of 30 on `6e62e1cd2` (no buff).

**Open failures, ranked** by pulls missed (deaths on `72e8bfe59`, 25N /
25H; 10H on `6e62e1cd2`); every other `--guide` line passed 60 of 60:

1. `--guide` first vampire 5 of 60, her latch off the ramp spot in the same
   5: the Misdirecting hunter outrunning the plan after its transfer (iccn1,
   iccn25, icch1, all A) and a planned warrior's Bladestorm (icch11 B),
   fixed r19; a hunter's shot in flight past the 95% brake (icch9 C),
   question 1. Waived (decision 198).
2. Damage: 25N wipes at Berserk (2 A); Shroud of Sorrow 55 / 1 (10H 130)
   after it. Picked r1, r6, r8, r10-r13, r15. Stuck.
3. Swarming Shadows 4 / 3 in 5 pulls (median 3:55; 10H 32): feared players
   flee into the 3:50 carrier's trail. Picked r2, r4, r5, r12. Stuck.
4. Second-Whirl splash: 19-34 hits in 4 25H pulls, melee crowded on
   shadow-fouled south-west air nodes; no death. Not picked.
5. Blood Mirror and her melee 1 / 1 each: 25N at Berserk, 25H after the
   Bladestorm; a stand walk across the main tank took the link 2.6 s (icch6
   C), fixed r19.
6. `--guide` walk back 1 (iccn29 B: the 2:00 carrier ticked in its own last
   shadow 0.3 s before the fear). Waived (decision 198).
7. Carriers 0.5 s or more late: 50 of 513 (9 by 1 s or more); no lane walk
   past her.

**Fixes in place:**

- r1: opening hold (`bql.hold`), mirror walks beside the tank spot, tank
  stance node, druid Innervate on the driest healer. Works.
- r2-r5: carrier spends its own fear guard; Mass Dispel takes a feared
  carrier first; air nodes held 3 s past the Whirl; Fear Ward keeper
  (decisions 21, 34) and Tremor per shaman party (27); class `fear ward on
  main tank` blocked; dodges keep a target on the ground only. Work, the
  keeper partial at 25H.
- r5-r9, decisions 35, 44-46, 55: five melee groups; Whirl raid covers held
  (`bql.coversave`); the main tank's Divine Shield blocked; bites to the most
  damage done, `icc bql heal spread` (partial), `icc bql redirect` on the
  main tank; mirror healer, a paladin's beacon on the main tank. Work.
- guide: air bite hold, no bite on an immune player, lust after the last
  Whirl, Whirl personals, saved buttons, stand walks detouring round shadows.
  Work.
- r10-r13, decisions 81, 89, 114: Pact cover, Nitro Boosts; first-vampire
  Misdirection, its hunter latched by readiness, its opener redirect
  blocked; Whirl personals once ticked, Wrath and save holds, Charge blocked
  aloft, lane bookings cleared at a trail's end, `icc bql lust hold`; a stand
  walk re-aims once its stand moves over 3 yd. Work.
- r14-r15, decisions 156, 160: a bite target pauses its stand walk
  (`bql.bitewait`); lane entries weigh every clear point, the trail laid and
  40 yd for trailing within 8 yd of her; ground bite hold dropped; a
  carrier's cast broken from its warning (`BreakCarrierCasts`); probe
  `bql.groupspot` (melee bolts on `own` splash about 1.0, `shared` 2.4-2.7).
  Work.
- r14-r15, decision 155: the first vampire planned on threat, the others
  braked at 95% of its threat. Partial: 55 of 60 on `72e8bfe59`.
- r16-r17, decision 189: the planned first vampire stands behind her on her
  line to the room centre, 12.5 yd or more off the tank spot, planned at
  10-man too, and holds its threat drops; the main tank's stand keeps it and
  the mirror's spot 5.25 yd off shadows (`bql.tankstand`). Work.
- r18: healer nodes off the main tank's held stand. Works: the mirror
  healer in reach all the opening in 45 of 60 (0 before).
- r18: the planned first vampire keeps its spot while she stands off her
  latch. Works: each planned player bitten stood on it, bar a hop 0.6 s
  before the bite.
- r18: the Misdirecting hunter braked on the planned player's share of the
  holder's threat while 34477 or 35079 is up. Works: 35079 before the bite
  in 60 of 60; its free shots after the transfer fixed r19.
- r18: a bite walk aims 2 yd past a target within 5 yd of her victim. Works:
  no link onto a biter.
- r18 reader: `--mirrorheal` opening reach, `nitro` and `saved buttons`
  fixes. Work.
- r19: the Misdirecting hunter held outright from its 35079's end to the
  bite. Verdict pending.
- r19: no Bladestorm before the first bite (`icc bql opening bladestorm
  hold`). Verdict pending.
- r19: bite, Pact and stand walks detour 3 yd round her victim, the mirror
  excepted. Verdict pending.
- r19 reader: `--firstbite`.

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
- Lane entries barred when their trail passes her (58-67 yd walks across the
  room's centre), or all weighed without the cost for trailing past her (79
  walks within 8 yd of her, from 56; both r14 replays).
- The guide's ground bite hold: about 2% of her health by Berserk for fewer
  bite-pair splashes at the first Whirl (decision 160).
- For the boxed 2:00 carrier (r18 replay of icch30): a dodge that refuses a
  path through shadows (every exit but through them lay in the wall); Mass
  Dispel ranking a feared player in shadows (both priests 37-41 yd off).
- Timing the first-vampire Misdirection to cover the bite: its hunter idles
  as long before it, and the planned player's lead comes later.
- The mirror healer breaking a cast to walk into reach: its seconds out of
  reach are urgent heals on the mirror that land.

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
its own cause, the rounds stopping once one fails (decision 177's form); 205,
25H with the 30% zone buff on every member and pet; every mechanic polished
until bots do it in every pull. Done call: 25N 8 of 10 clean per design (met
on 10 builds from `98994c87b`, last `72e8bfe59`; missed on 5, last
`eb505e4c1`), 25H 8 kills of 10 per design (met on `72e8bfe59`), then the 10N
(passed on `42a171ef9`) and 10H checks.

**Open questions:**

Answered: question 1 plan decision 224 (yes).

1. Lower decision 155's first-vampire brake from 95% (release 90%) to 85%
   (release 80%) of the planned player's threat? A shot, spell or DoT tick
   under way when the brake engages still lands, and 5% of the planned
   player's threat is less than one such hit: on `72e8bfe59` a hunter braked
   0.9 s before her bite passed the planned player and was bitten (icch9 C).
   Cost: damage dealers near that threat idle a little more from 8 to 15 s.
   Recommended: yes, for every damage dealer.

## Round 19 (build `72e8bfe59`)

Read: window reports `w154-blood-queen-lana-thel-25n-job17.md` and
`w154-blood-queen-lana-thel-25h-job18.md`; all 60 traces through `--guide`,
`--splash`, `--landings`, `--mirror`, `--mirrorheal`, `--loose`,
`--shadows`, `--fear`, `--whirl`, `--bites`, `--redirects`, `--pace`; the
first-vampire Misdirection, 35079 and brakes, damage dealt and casts from 7
to 15.3 s in the 5 misses and the 35079 window in all 60; Bladestorm casts
before the bite in all 60; positions round the icch6 link and the iccn7
mirror healer; the iccn29 carrier's trail end; the icch3 second Whirl.

**Deaths by mechanic.** 25N: Shroud 55 (iccn4 and iccn16 at Berserk, iccn3
one at 3:27), Swarming Shadows 4 (iccn16 two, iccn24, iccn29; 3:23-3:56),
killed by her 2, Blood Mirror 1 and her melee 1 (iccn4 at Berserk). 25H:
Swarming Shadows 3 (icch8 two, icch25; 3:55-4:27), Blood Mirror 1 and her
melee 1 (icch11 at 0:17), Shroud 1 (icch9 at 2:12).

**Picked:** `--guide` first vampire 5 (waived, decision 198) and the Blood
Mirror link taken by a stand walk (icch6). Not fixed: walk back 1 (iccn29),
the second-Whirl splash (4 25H pulls, no death).

**Root causes:**

- iccn1, iccn25, icch1 (A): the Misdirecting hunter (Icnbaj, Icnzaj,
  Ichbaj) was the one bitten. Its 35079 ran 8.97-12.96, 8.89-12.88,
  8.82-12.82 s; from its end it was held only at 95% of the planned
  player's threat (`UpdateBrake`, `BloodQueenTargets.cpp`). iccn1: never
  braked again; its dealt went 78k at 13.0 s to 141k at 15.03 s, 29k of it
  in the last 0.4 s (two trinket procs, Explosive Shot, Auto Shot), bitten
  at 15.05. iccn25 and icch1: braked at 14.49 and 14.58 s, still bitten.
  Every other A pull whose transfer ended before 13.2 s passed (icch7,
  icch10, icch16, icch19, icch22, icch25, iccn4, iccn16, iccn22).
- icch11 B: planned arms warrior Ichlax cast Bladestorm at 10.38 s; the
  Misdirecting hunter's 35079 (9.55-13.54) landed on it. Both were
  holder-braked at 11.42-11.47 s, but Bladestorm and shots under way kept
  hitting: she struck Ichlax at 12.24 s for 0.3 s and from 14.24 s, the plan
  hopped to the other hunter Ichlau at 14.43 (Ichlax now her victim), she
  bit Ichlau, the melee Ichlam took Blood Mirror at 15.30 and died at 0:17
  with Ichlax. 39 of 60 pulls had a Bladestorm before the bite, at
  10.4-15.1 s.
- icch9 C: the other hunter Ichjau (BM, Misdirecting the main tank) was
  braked at 14.16 s against shadow priest Ichjap, the plan, with an Auto
  Shot cast at 14.02 and Serpent Sting ticking; bitten at 15.09. Plan
  question 1.
- icch6 C: melee Ichgam walked its stand from (4633.0, 2763.1) to its group
  spot (4629.9, 2775.9), the line passing 1.0 yd from the main tank at
  (4630.7, 2769.4) against the mirror bear's 1.5 yd: Blood Mirror linked it
  12.51-15.10 s, 27.5k mirrored, down to 51%. `GetBqlWalkVia`
  (`BloodQueenShadows.cpp`) detoured round shadows only.
- iccn29 B, walk back: the 2:00 carrier Icofae's trail ended at 2:09.24 at
  (4595.8, 2802.4); its dodge walked at 2:09.34, a tick at 2:09.52 and the
  fear at 2:09.55 held it there, 11 ticks to 2:13.95. A carrier stopped in
  its own last shadow cannot clear 4 yd in 0.3 s.
- Mirror healer residual (15 of 60, 0.6-3.4 s): iccn7 Icnhab stopped its
  walk for urgent heals on the mirror at 5.9 and 7.1 s (Holy Light landed at
  8.6 s), 37-45 yd off. Intended (decision 55).

**Fix** (Blood-Queen files only, the same at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `FirstVampireTransferDone` (`BloodQueenTanks.cpp`), state
  `firstVampireTransferBy`: once the first-vampire hunter has carried 35079
  and neither 34477 nor 35079 is up, `UpdateBrake` holds it outright until a
  vampire exists.
- `BloodQueenDefinition.cpp`: block `icc bql opening bladestorm hold`
  (`IsBqlFirstBiteAhead`) on `bladestorm` until a vampire exists.
- `GetBqlWalkVia`: for a bot that is neither her victim nor the mirror, her
  victim (a player) is a 3 yd circle the walk's legs and via point keep
  clear of, unless the bot or its goal stands within it.
- Reader: `--firstbite`, each plan, the Misdirection's transfer, the
  hunter's brake from its end to the bite, Bladestorm before it, the bitten
  player; tests added.

**Next window should show:** `--firstbite` the Misdirecting hunter braked
from its transfer's end to the bite and no Bladestorm before it in every
pull; `--guide` first vampire PASS but for shots in flight (55 of 60 here);
`--splash` her ramp stop 59 of 60 or better; `--mirror` no link off the
mirror while she holds the main tank; her 25N 5:00 health no higher; 25N 8
of 10 clean per design, 25H 8 kills of 10.

**Previous verdict** (r18, per composition): healer nodes: the mirror healer
in reach all its first 20 s in A 14, B 14, C 18 of 20 (0 of 60 before), the
rest 0.6-3.4 s; no mirror death before 0:20 but icch11's stand-in: works.
Kept vampire spot: every planned player bitten (A 17, B 19, C 19) stood on
it: works. Misdirecting hunter's brake: 35079 before the bite in A, B, C 20
of 20: works for its cause; its free shots after the transfer cost A 3
pulls (fixed r19). Bite aim: no link onto a biter at any landing: works.
Reader: nitro and saved buttons PASS 60 of 60. Her 25N 5:00 health A 13.1%,
B 11.7, C 11.4 (13.4, 12.7, 11.0): within noise.

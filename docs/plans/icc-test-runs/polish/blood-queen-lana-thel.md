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
landing. On 25-man the last Swarming Shadows warning comes 7.9-9.9 s before
the first fear and 1.6-3.1 s before the second; its shadows 38163 live 80 s,
so a lane's near arc stays fouled by older trails. Incite Terror's flee runs a
victim under 28 yd from her outward, one 28-43 yd off a random 9-18 yd. Each
air phase stalls her health about 20 s (~4%). Her first bite at 0:15 takes
her top threat but her victim, the mirror and vampires; bot bites go to the
most damage done (r8), which counts pets and the 4-6 s an opener redirect
hands the main tank. Essence lasts 60 s at 25 (75 s at 10), Frenzied
Bloodthirst 10 s at 25 (15 s at 10). Berserk at 5:30. Boss health ×1.3 on
this server. Twilight Bloodbolt (4 at 25, 2 at 10) splashes 6 yd, never its
own target. The movement gate refuses a move of equal priority until the
last one's time runs out.

**Why 25N meets Berserk** (r13). Median 25N kill 5:17 on `041dcf02a`, 5:24
`f1cd37a61`, 5:30 `f094c7a60`, 5:32 `2ecfc013c`; her health at 5:00 9.9% to
16.6%, 17-20% in the 5 wipes on `5d8570dba`. Causes: five healers for four
(decision 61), about 5%; the guide's ground bite hold (`98d455c39`), about 2%
(question 3); the upstream core fixes (decision 136), 1-2%.

**Compositions on `5d8570dba`** (r13 code): 25N clean A 5, B 8, C 8 of 10,
25 kills of 30; the 5 wipes (iccn1, iccn7 A, iccn26 B, iccn12, iccn30 C) at
Berserk with 25 alive and her at 2.1-3.3%; A's other misses kills with 17-26
deaths. 25H 1 kill of 30 (icch6 C, 5:32, 18 deaths), the rest wipes at
Berserk; her lowest best A 1.1%, B 0.2%, medians A 9.4%, B 6.9%. No 10-man
jobs: 10N check passed on `42a171ef9`; 10H 0 of 30 on `6e62e1cd2`.

**Open failures, ranked** (deaths on `5d8570dba`, 25N / 25H; 10H on
`6e62e1cd2`):

1. Damage: wipes at Berserk, 25N 2.1-3.3% short; Shroud of Sorrow 219 /
   770 (10H 130) after it. Picked r1, r6, r8, r10-r13; the ground hold is
   question 3.
2. Blood Mirror 7 / 43 (23 pulls) and her melee 6 / 24: at Berserk, but for
   icch26 B (mirror dead at 0:11, the mirror healer's heals elsewhere).
   Picked r1, r4, r9, r13.
3. Bloodbolt Splash 25H 37 (13 pulls, median 2:34), Twilight Bloodbolt 16 +
   6 at the Whirls: melee clumped off group spots fouled by lane walks past
   her (r14).
4. Swarming Shadows 25H 16 (10 pulls, about 3:58; 10H 32): feared players
   flee from air nodes into the second-fear carrier's lane. Picked r2, r4,
   r5, r12.
5. First vampire 5 of 60 (all A, on threat), bite hold 1 (icch9 C): r14.
6. Singles: Vampiric Bite 25N 4, Delirious Slash 25H 5, Pact 25H 1.

**`--guide` on `5d8570dba`:** first vampire FAIL 5 (iccn13, icch10, icch13,
icch16, icch22, all A), bite hold FAIL 1 (icch9 C); every other line PASS 60
of 60.

**Fixes in place:**

- r1: opening hold (`bql.hold`), mirror walks beside the tank spot, tank
  stance node, druid Innervate on the driest healer. Works.
- r2-r5: carrier spends its own fear guard; Mass Dispel takes a feared
  carrier first; air nodes held 3 s past the Whirl; Fear Ward keeper
  (decisions 21, 34) and Tremor per shaman party (27); class `fear ward on
  main tank` blocked; dodges keep a target on the ground only. Work, the
  keeper partial at 25H.
- r5, decision 35: five melee groups. Partial (a still melee bolt splashes
  about 1.5 others).
- r6: raid covers held for the Whirls (`bql.coversave`). Works.
- r7: the main tank's Divine Shield blocked. Works.
- r8, decisions 44-46: bites to the most damage done, `icc bql heal spread`
  (partial), `icc bql redirect` on the main tank. Work.
- r9, decision 55: mirror healer, a paladin's beacon on the main tank. Works.
- guide: bite hold, no bite on an immune player, lust after the last Whirl,
  Whirl personals, saved buttons, stand walks detouring round shadows. Work;
  the ground hold costs damage (question 3).
- r10, decisions 81, 114: Pact cover, Nitro Boosts. Work.
- r10-r12, decision 89: first-vampire Misdirection, the hunter latched by
  readiness, its opener redirect blocked. Works, misses on threat.
- r11-r12: Whirl personals once ticked, Wrath and save holds, Charge blocked
  aloft, lane bookings cleared at a trail's end, `icc bql lust hold`. Work.
- r13: a stand walk re-aims at once when its stand moves over 3 yd. Works in
  A, B and C (r14).
- r14, decision 155: the first vampire planned on threat. Verdict pending.
- r14, decision 156: a bite target pauses its stand walk (`bql.bitewait`).
  Verdict pending.
- r14: lane entries weigh every clear point, the trail actually laid and a
  40 yd cost for trailing within 8 yd of her. Verdict pending.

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
only if a window still misses; 156, a bite target not held for and over 3 yd
off pauses its stand walk; every mechanic polished until bots do it in every
pull. Done call: 25N 8 of 10 clean per design (met on `98994c87b`,
`6e1e78f04`, `71b843665`, `b377e9b0b`, `6e62e1cd2`, `f1cd37a61`; missed on
`f094c7a60`, `f6aff54e5`, `2ecfc013c`, `5d8570dba`), 25H 8 kills of 10 per
design, then the 10N (passed on `42a171ef9`) and 10H checks.

**Open questions:**

1. and 2. Answered as plan decisions 155 and 156, built r14.
3. Ground bite hold (r13; answered: plan decision 160, (b), to build): the
   guide's ground hold (`bql.bitehold` `2`) keeps the 1:15 pair from biting until
   its next Frenzy misses the first air spread, about 2% of her health by
   Berserk; every 25N wipe on `5d8570dba` missed by 2.1-3.3%. It bought: at
   the first Whirl, splash hits on bite pairs fell from 53 (25N) and 77
   (25H) on `041dcf02a` to 20 and 17, with the air hold. Options: (a) keep
   it; (b) drop it at every difficulty, keeping the air hold; (c) drop it at
   25N only. Recommended: (b), judged by `--vampires` waves at 2:15-2:17 and
   `--whirl` pair splashes; (c) if 25H loses pairs at the first Whirl.

## Round 14 (build `5d8570dba`)

Read: window reports `w149-blood-queen-lana-thel-25n-job17.md` and
`w149-blood-queen-lana-thel-25h-job18.md`; all 60 traces through `--guide`,
`--mirror`, `--bites`, `--splash`, `--whirl`, `--pace` and the new
`--shadows` legs; move rows of every lane walk against her position; a
replay of the window's 810 lane plans under old and new scoring; icch9's
bite chase; icch26's opening mirror.

**Deaths by mechanic.** 25N: Shroud 219 (9 pulls, median 5:32), Blood Mirror
7, her melee 6, Vampiric Bite 4, singles. 25H: Shroud 770 (30 pulls, 5:29),
Blood Mirror 43 (23), Bloodbolt Splash 37 (13, median 2:34), her melee 24
(16), Twilight Bloodbolt 16 (11) + 6 at the Whirls, Swarming Shadows 16
(10), Delirious Slash 5, Pact 1.

**Picked:** decisions 155 and 156 (the prompt), `--guide` first vampire 5
and bite hold 1, and lane walks past her before the 25H splash deaths.

**Root causes:**

- First vampire (iccn13, icch10, icch13, icch16, icch22, all A): the
  Misdirection landed on the planned player, she bit a melee ranked #3-#6
  by damage with more threat. Decision 155.
- Bite hold, icch9 C: Ichjau frenzied 2:22.175, held over the spread to
  2:26.402, walked 2:27.512; its target Ichjah got a new `bql.slot` at
  2:29.496 and walked to it at 2:29.619, the biter 3.0-4.0 yd behind until
  Uncontrollable Frenzy at 2:32.187. Decision 156.
- Lane walks past her: `PlanLane` took only each lane's nearest clear
  point. With the near arc fouled by older shadows, the first plan took a
  lane end with 5 yd of run, and the re-plan 2.5-3.5 s later walked 40-53 yd
  past her back with the trail on (icch22 Ichxal: 1:00.495 to outer point 0,
  1:03.837 to outer 34 at (4620.5, 2744.0), passing 4 yd from her; the trail
  lay along x 4620, y 2762-2793). Melee pushed off fouled group spots
  clumped: icch22 all 8 on (4629.2, 2780.3) at 1:32.8, one volley's splash
  hitting 19; icch10, icch18, icch28, iccn8, iccn19 and iccn20 clumped 5-75 s
  after one. 30 walks in 24 pulls (11 25N, 13 25H); pulls without
  one (icch7, icch21) splashed 0.8-0.9 others per melee bolt against 2.2-3.0
  in icch1, icch10, icch22, icch28. Bug.

**Fix** (Blood-Queen files only, the same at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `PlanFirstVampire` picks the eligible player with the most threat on her
  (lowest guid on a tie), latched while it fits.
- `IsBiteTargetWaiting`: a bot handed to a frenzied, unheld biter over 3 yd
  off sets `Stand::waits`; `GetBqlStandWalk` yields nothing then, and the
  stand action stops a stand walk in flight (`IsBqlStandPaused`). Probe
  `bql.bitewait`.
- `PlanLane` weighs every clear lane point as an entry; the run wanted is
  the trail left at run speed less the walk past the warning
  (`TrailYards`), and an entry walk whose trailed part passes within 8 yd of
  her costs 40 yd more. Replay: none within 8 yd (56 before), median walk 24
  yd (20).
- Reader: `--shadows` flags lane walks of 20 yd or more whose trailed
  stretch passes within 5 yd of her (`lane_legs`); `--bites` sums the
  target's `bql.bitewait` pause; tests added.

**Next window should show:** `--shadows` no lane walk past her (30 in 24
pulls here); `--splash` melee bolts splashing about 1 other, 25H Bloodbolt
Splash deaths before 3:00 down from 37; `--guide` first vampire PASS in
every pull with a hunter, bite hold PASS, `--bites` pauses on the chased
windows; the other `--guide` lines PASS; `--mirror` first link past 10 s.

**Previous verdict** (r13, per composition): the stand walk re-aim works in
A, B and C. After the first walk the only mirror refusals were 1.5 yd combat
re-aims at 1.3-1.8 s (icch8, iccn17, iccn8 B; icch18, iccn15 C), each
re-aimed 0.2 s later; the first link held past 10 s in 58 of 60 pulls
(icch26 B: the bear died at 0:11 to 93k mirrored in 8.6 s while its holy
paladin mirror healer cast 4 of 12 heals on it; iccn18 C: the link moved to
a melee at 0:15.185 for 2.5 s). Walk back PASS 60 of 60.

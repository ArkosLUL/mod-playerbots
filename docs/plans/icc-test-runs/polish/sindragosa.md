# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid waits on the balcony outside lair trigger
5604, then is set 35 yd south of L (4419.19, 2484.57, 203.38) inside it,
which flies her in; her landing about 4 s later pulls. Comps: 25 2 tanks, 5
healers; 10 2 tanks, 2 healers. Reader `tools/botobs/bosses/sindragosa.py`
(`--guide` for the guide's and the plan's tactics, `--air`, `--cold`,
`--last`, `--unchained`, `--tanks`), tests in
`tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
`docs/raids/icecrown-citadel/sindragosa.md`. Older rounds:
[history](history/sindragosa.md).

## State

**Fight model.** Ground phase, then an air phase 50 s in and every 110 s
while above 35%; at 35% the last phase (Mystic Buffet, last-phase beacons
every 18-22 s), no more air phases. Air phase: she rises where she stands,
flies to the beacon point (4476.0, 2484.4, 247.9), casts 2/5/2/6 beacons,
hangs at the far station for all four bombs (blast 5.5 s after each marker,
sight-blocked by tombs), and lands at L 5.5 s after the 4th. Air damage only
as she rises, beacons and lands. Ice Tombs 652,626 in 25-man traces; they
land about 17 s before the 3rd blast, the 4th marker drops about 0.5 s after
the 3rd blast, the release comes about 6 s after it, and Asphyxiation (8% max
health per s) starts about 1.4 s before the release. At touchdown she faces
her holder on the drag spot and stops at x 4426-4431 within about 1 s; the
x 4426 tomb column and the H tomb then lie in her back half, the x 4439
column 45-59° off her facing, its middle tomb on her breath line. Blistering
Cold: Icy Grip (33.5 s after the pull, 32-37 s after she touches down) pulls
everyone onto her, then a 5 s cast, 25 yd. What kills raids: a tank lost to
her melee (25H at the opening or after the first Cold), then Frost Aura,
Frost Breath and Cleave on the raid; Asphyxiation in air tombs still standing
after touchdown; Frost Aura on Mystic Buffet stacks in the last phase; 25H
Backlash.

**Her chase (core `ChaseMovementGenerator`).** She stops 20.75 yd off a
still victim (both combat reaches 20.25 plus 0.5). A victim that moves while
she chase-moves, or stands 20.75-21.6 yd off (her melee range) when she
re-paths (after every cast), pulls her to contact; the r2 holder waits for
her (`sg.stand` `hold`).

**Layout (decision 120)**, unprobed: hold spot H (4426.0, 2484.57), her
facing north; drag spot (4446.75) while she lies over 2 yd south of H and for
every tank after the air release. Stands polar from her latched spot (latched
while she stands still, 2 yd drift; round L through the fly-in): T 0°/18,
M 257°/17, S 270°/30, Tout 0°/27, escapes 270°/30, 250°/30, 230°/31,
A 310°/31, B 235°/31. Air: stage (4453.0, 2484.57), tomb columns x 4426 and
4439 at y 2471.57, 2484.57, 2497.57 (10-man (4432.5, 2478.07),
(4432.5, 2491.07)).

**Status on ab30657c7** (30 pulls per difficulty, one per pool; 0 clean),
closest and median:

- A: 25N 24%, 31%; 25H 75%, 84%.
- B: 25N 23%, 31%; 25H 79%, 88%.
- C: 25N 23%, 27%; 25H 77%, 83%.

**Open failures**, ranked by pulls missed (`--guide` fails of graded pulls):

1. `asphyxiation` 60/60: at touchdown 25N 3.6 prisoners still tombed a
   landing (25H 2.8), 1.5 (1.2) in her back half 2 s later; 25N 6.2
   Asphyxiation deaths a pull (4.7). r8 builds decision 196.
2. `spare tombs` 40/60 (25N A7 B9 C6, 25H A7 B5 C6): mostly one of three
   spares unfired, none dead by the release.
3. `melee flank` 30/60 (25H 30/30, 10-71% in front): after a holder dies.
   25H holders die at 0:03 in 4 pulls, three 34-36k swings while all five
   healers still walk to S (question 2), else at 0:40-0:47 after the first
   Cold.
4. 25N `tomb pace` 20/22, `buffet peak` 20/29.
5. `cold drift` 18/60 (25H 15); `backlash` 17/60 (25H A6 B6 C5): 102
   non-carrier hits, 58 walking to a re-picked node, 34 at or toward a node,
   6 on stage walkers, 4 in the air; 9-18 at once in 5 pulls (r8).
6. `cold hits` 14/60, `opening button` 9/60 (25N A4 C4, 25H C1), 25N
   `healer hide` 6/26, `cold step` 5/58, 25N `last covers` 5/25, `far side`
   5/60, `air covers` 4/59, 25N `chilled last` and `swap stacks` 3/29,
   `first swing` 2/60 (25N healers at 0:00.1), `cover deals` 2/59; `opening`,
   `chilled ground`, `chilled reset`, `unchained hold`, `heroism`, `last
   beacons` 1. Not looked at: the Cold lines, `tomb pace`.

**Fixes in place** (verdicts on ab30657c7)

- r1 far side (120) 55/60; air tombs (117), heal split (85), Nitro (114),
  spare AM (118) pass; Instability hold (83, 84) `unchained hold` 59/60.
- r2 holder (wait, T 18, latch while still, drag spot): 25N `melee flank`
  30/30; pets off a floored held tomb hold; reader lines: `air damage`
  passes.
- r3 tank stance from her fly-in: `opening` 59/60; heroic grip stop (141)
  and its cast cut: `unchained grip` passes; last-phase cast cut with the r4
  reader grace: `unchained last` passes.
- r4 bomb hide spread (142) spreads; hide spots raycast from the tomb; heroic
  crowded cast cut holds.
- r5 heroic carriers keep their node into the air while unstable (149);
  held-tomb wear line (floor plus 25 points); heal split beacon-first fails
  its aim.
- r6 spare air tombs from the 3rd blast (171): 2-3 kept, spares fired on,
  almost none dead by the release; fly-in HoTs and shields (172) `fly-in
  hots` 60/60; opening tank buttons (172) `opening button` 51/60.
- r7 DPS bots get no target through the ICC opener: 25H `first swing` 25/30
  to 30/30; heroic stage walk waits clear of Instability: stage walk hits
  70 to 6. Pass.
- r8 melee DPS break air tombs in her back half after touchdown (196); a
  carrier holding Instability takes the nearest node at any distance and,
  clear of everyone, waits while its walk would splash; boss walks turn at
  once when their spot moves. Not yet judged.

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor at
  H, and a holder south of her can't drag her north.
- Holding her on the balcony itself (x 4450): S lands on its edge, no room for
  her drift.
- Re-dragging her south in the last phase: the holder would walk round her,
  sweeping breath and tail over the raid.
- A `sg.tombhp` probe: snapshots already carry every tomb's health.
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): every bot
  reads the same health, so all pile onto one tomb.
- Back to one hide tomb per bomb: against 142, and on f12edcb70 it left the
  last tomb untouched; the raid needs more damage on tombs, not less spread.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every
difficulty and size, a design without the class skips the job (30);
Instability hold (83); healer carriers stop in the last phase (84); healer
split (85); Nitro budget (114); air tombs (117); spare Aura Mastery (118);
damage-dealer carriers on the free node nearest the raid (119); far side
(120, 124: kept, judged on air damage); every mechanic in every pull (131);
heroic grip stop (141); bomb hides over every held tomb (142); a heroic
carrier keeps its ground node into the air until Instability drops (149);
two or three held tombs kept for the 4th bomb, the rest broken (171); HoTs
and shields on both tanks through her fly-in and a tank button on her first
hits (172); the stuck rule waived for `backlash` until it passes (187) and
for `asphyxiation` while each round's fix holds for its own cause (188);
melee DPS keep breaking air tombs after she lands until every prisoner is
out, skipping her front half, the tanks on her (196).
Done call: not done; baseline f6aff54e5, ab30657c7 0 clean of 60.

**Open questions**

2. At every pull all five healer bots are still walking to S for the first
   3-4 s: the scenario sets the raid 35 yd south of L, about 46 yd from S,
   and her fly-in lasts about 4 s. So only instant HoTs land, and in 4 of 30
   25H pulls the holder died at 0:03 to three 34-36k swings. Should a healer
   bot within heal reach of a tank under 50% stop its walk to its stand and
   cast heals until the tank is back above 50%? Only the stand walk yields;
   Cold runs, splash dodges and hides still go first. Recommend yes: it
   covers every time a healer is walking while a tank drops (the stands also
   move after each Cold), where moving the scenario's start covers only the
   test.

Answered: question 2 plan decision 197 (yes).

## Round 8 (build ab30657c7, first window)

**Read:** `w152-sindragosa-25n-job7.md`, `w152-sindragosa-25h-job8.md`;
`--guide --air --unchained --tanks` on all 60 traces, tallied per
composition; per touchdown her spot, facing and victim and each air tomb's
angle off her facing (scratch); each 25H Backlash of 3 or more with its
carrier's node notes, moves and casts; the 25H openings: the holder's hits
and the healers' casts and movement.

**Deaths** (25N / 25H): Frost Aura 344/249, her melee 152/268, Asphyxiation
186/81, Frost Breath 101/125, Cleave 60/107, Chilled 39/46, Ice Tomb 33/21;
25N Blistering Cold 25; 25H Frost Bomb 12, Tail Smash 12, Backlash 9. A pull:
25N Frost Aura 11.5, Asphyxiation 6.2 (4.7), her melee 5.1; 25H her melee
8.9, Frost Aura 8.3, Frost Breath 4.2.

**Picked:** decision 196 (`asphyxiation`); 25H Backlash splashing 9-18 at
once (decision 187).

**Causes**

- Asphyxiation: at touchdown melee DPS take her at once (`631_270`: 6 of 8 on
  her at +2 s) while 3.6 prisoners a 25N landing are still tombed. Of 137
  landings 117 had an air tomb in her back half 2 s after touchdown, 1.4 a
  landing: the x 4426 column at 90-112° off her facing once she stops at x
  4426-4431, and the H tomb behind her. She touched down facing south in 1 of
  4 `631_270` landings and turned to her victim within 1 s.
- Backlash, 63 of 102 hits in 5 pulls:
  - Instability before the first pick: an Arcane Blast finished 95 ms after
    Unchained Magic landed (`631_191` Ichcah 0:11.895; `631_161`, `631_181`,
    `631_198`, `631_199` alike). The pick for a carrier holding it is the
    clear node nearest itself but, for damage dealers, within 46 yd of her
    (`PickUnchainedNode`); S and the escapes keep the near ring, so it lies
    across her: node 466 57 yd off (`631_161`, walk ends by T), node 316
    across L (`631_198`, 9 hits on M at 0:15.1).
  - Re-picks walked the old way: her drift fouls the node, the new one lies
    across the raid (`631_191` 376, 505, 315; `631_162` 375, 314, 225), and
    `WalkTo`'s new COMBAT move is refused by the move gate
    (`IsWaitingForLastMove`, `move` `r wait`, `hms` up to 4.5 s), so it keeps
    to the old node: 18 and 15 hits.
  - Heals cast once clear: `631_184` Ichfae, re-picked across S while clear,
    healed three times walking (0:16.0-0:18.5); its Instability ran out at
    0:23.45 inside S: 17 hits.
- 25H opening (question 2): in every pull all five healers walk to S for the
  first 3-4 s, casting only HoTs; `631_184` Ichfaa took 35k, 36k and 34k at
  0:00.1, 0:01.7 and 0:03.1 with one 10k heal.
- Spare tombs, not picked: ranged focus the lowest spare, so one of three
  goes unfired and none dies by the release; 196 adds melee after touchdown.

**Fix**

- `SindragosaTick.cpp` `UpdateRearTombs`: on the ground, air tombs 90° or
  more off her line to her victim (else her facing) go in
  `SgState::rearTombs`. `SindragosaTargets.cpp` `RearTombPick`: melee DPS
  bots not hiding, braked or chilled too, take the nearest after danger and
  prisoner role (`sg.target` `rear`); `SindragosaWalks.cpp` `StandFor`: no M
  stand while their pick is one (review: a human skull on her keeps M).
- `SindragosaUnchained.cpp` `PickUnchainedNode`: a carrier holding
  Instability takes the nearest clear node at any distance from her.
  `SindragosaWalks.cpp` `UpdateWalks`: heroic, one holding Instability with
  nobody within 23 yd stops while its straight walk passes within 23 yd of a
  non-carrier (`sg.unchained` ` wait`, halted by the stand action).
- `SindragosaActions.cpp` `WalkTo`: a walk whose spot moves clears its own
  last move, so the new one goes out at once (every Sindragosa walk).
- Reader: `--guide` `rear tombs`, an `--air` landing line; tests.

**Shared code:** none (`IccSindragosaBossWalkAction` is hers).

**Next window should show:** `rear tombs` passing in every pull, `--air`
landing lines with melee DPS on the rear tombs and those prisoners out
sooner, 25N Asphyxiation deaths under 6.2 a pull; 25H no Backlash of 9 or
more at once, re-picked hits well under 58, `backlash` under 17/30; `far
side` and `cold step` no worse from walks turning at once.

**Verdict on r7:** on aim. The opener hold: 25H `first swing` 25/30 to
30/30, no melee dead at 0:00 (25N 28/30, two healers took her first swing at
0:00.1). The stage walk wait: Backlash on stage walkers 70 to 6, 25H
non-carrier hits 129 to 102, `backlash` 21 to 17 of 30.
